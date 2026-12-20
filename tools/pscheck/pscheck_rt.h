// Runtime of the tools/pscheck harness: builds the inputs, runs the translated assembly (REF) and the plain C
// version (PORT) on identical copies of them, compares every output and prints the verdict that pscheck.py
// reads. The generated C++ file of a unit only supplies the descriptors (parameters, layouts, tolerance)
// and two thunks that unpack the arguments and call ref::f / port::f.
#ifndef PSCHECK_RT_H
#define PSCHECK_RT_H

#include <cfloat>
#include <cmath>
#include <csignal>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "gekko.h"

namespace pscheck {

enum { MAX_PARAMS = 16, GUARD = 256 };

// ---------------------------------------------------------------------------------------------------
// Descriptors filled in by the generated file
// ---------------------------------------------------------------------------------------------------

struct Leaf {
    size_t offset;      // host offset inside one element
    char kind;          // f float, d double, b/h/i/q integer, p pointer
    size_t size;        // host size
    int group;          // floats of one vector / matrix share a group
    size_t wii_offset;  // offset the asm assumes
};

struct Layout {
    const char* type_name;
    size_t host_size;
    size_t wii_size;
    const Leaf* leaves;
    int nleaves;
};

struct ParamDesc {
    const char* name;
    char kind;              // 'p' pointer / reference, 'f' float, 'd' double, 'i' integer
    const Layout* layout;   // pointers only
    int count;              // elements behind a pointer
    bool has_domain;
    double lo, hi;          // scalar domain (floats: uniform in [lo, hi]; integers: lo..hi inclusive)
};

struct Args {
    void* ptr[MAX_PARAMS];
    float f[MAX_PARAMS];
    long long i[MAX_PARAMS];
};

struct Ret {
    char kind;          // 'v' void, 'f' float, 'i' integer, '2' pair of floats
    double ps0, ps1;
    long long i;
    Ret() : kind('v'), ps0(0), ps1(0), i(0) {}
};

inline void ret_set(Ret& r, float v) { r.kind = 'f'; r.ps0 = v; }
inline void ret_set(Ret& r, double v) { r.kind = 'f'; r.ps0 = v; }
inline void ret_set_int(Ret& r, long long v) { r.kind = 'i'; r.i = v; }
// The translated asm returns the whole register; ps1 only matters for functions documented to return a pair.
inline void ret_set_reg(Ret& r, const gekko::PS& p, bool pair) {
    if (p.u0 || (pair && p.u1)) gekko::consumed_undefined(p.u0 ? "ps0 of the returned f1" : "ps1 of the returned f1");
    r.kind = pair ? '2' : 'f';
    r.ps0 = p.ps0;
    r.ps1 = p.ps1;
}
// The C side of a pair-returning function returns a struct of two floats.
template <class T> inline void ret_set_pair(Ret& r, const T& v) {
    float two[2] = {0, 0};
    std::memcpy(two, &v, sizeof(T) < 8 ? sizeof(T) : 8);
    r.kind = sizeof(T) == 8 ? '2' : 'x';
    r.ps0 = two[0];
    r.ps1 = two[1];
}

typedef void (*CallFn)(const Args&, Ret&);

// A writable global object both versions use. It is put back to its first contents before each run and
// compared afterwards like an output parameter (layout 0: the type is not known, any difference in bytes
// makes the unit NOT CHECKED, because floats cannot be told from other data).
struct GlobalDesc {
    const char* name;
    void* addr;
    size_t size;
    const Layout* layout;
    int count;
};

struct UnitDesc {
    const char* name;
    const ParamDesc* params;
    int nparams;
    const int* alias;       // nalias rows of nparams entries: param k uses the buffer of param alias[k]
    int nalias;
    double tolerance;       // allowed error in units of FLT_EPSILON * operand magnitude
    int cases;
    unsigned seed;
    bool assume_ps1_copy;   // override: ps1 = ps0 after a C-level float assignment to a register variable
    const char** notes;
    int nnotes;
    const GlobalDesc* globals;
    int nglobals;
};

// ---------------------------------------------------------------------------------------------------
// Deterministic random numbers
// ---------------------------------------------------------------------------------------------------

struct Rng {
    uint64_t s;
    explicit Rng(uint64_t seed) : s(seed * 0x9E3779B97F4A7C15ULL + 0x632BE59BD9B4E019ULL) {}
    uint64_t next() {
        s += 0x9E3779B97F4A7C15ULL;
        uint64_t z = s;
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
        return z ^ (z >> 31);
    }
    double uniform() { return (double)(next() >> 11) * (1.0 / 9007199254740992.0); }       // [0, 1)
    double uniform(double lo, double hi) { return lo + (hi - lo) * uniform(); }
    int below(int n) { return (int)(next() % (uint64_t)n); }
    // magnitude log-uniform in [lo, hi), random sign
    float magnitude(double lo, double hi) {
        double v = std::exp(uniform(std::log(lo), std::log(hi)));
        return (float)(below(2) ? -v : v);
    }
};

inline uint64_t hash_name(const char* s) {
    uint64_t h = 1469598103934665603ULL;
    for (; *s; ++s) h = (h ^ (unsigned char)*s) * 1099511628211ULL;
    return h;
}

// ---------------------------------------------------------------------------------------------------
// Input classes
// ---------------------------------------------------------------------------------------------------

enum Mode { ZERO, NEGZERO, UNIT, ROTATION, SCALED, RANGE_A, RANGE_B, RANGE_C, RANGE_D, MIXED, NMODES };
static const char* const MODE_NAMES[NMODES] = {
    "zeros", "negative zeros", "unit axes / identity", "unit vectors / rotation matrices",
    "scaled rotation matrices", "random 0.1..10", "random 0.001..0.1", "random 10..1000",
    "random 1e3..1e5", "random mixed magnitudes"};
static const Mode SCHEDULE[16] = {ZERO, NEGZERO, UNIT, ROTATION, SCALED, RANGE_A, RANGE_A, RANGE_B,
                                  RANGE_C, RANGE_D, MIXED, RANGE_A, ROTATION, UNIT, RANGE_A, MIXED};

inline float range_value(Rng& rng, Mode m) {
    switch (m) {
    case RANGE_B: return rng.magnitude(1e-3, 1e-1);
    case RANGE_C: return rng.magnitude(10.0, 1e3);
    case RANGE_D: return rng.magnitude(1e3, 1e5);
    case MIXED: {
        static const Mode pick[4] = {RANGE_A, RANGE_B, RANGE_C, RANGE_D};
        return range_value(rng, pick[rng.below(4)]);
    }
    default: return rng.magnitude(0.1, 10.0);
    }
}

// 3x3 rotation from a random unit quaternion, row-major into r[9].
inline void random_rotation(Rng& rng, double r[9]) {
    double q[4], n = 0;
    for (int i = 0; i < 4; ++i) { q[i] = rng.uniform(-1, 1); n += q[i] * q[i]; }
    n = std::sqrt(n > 1e-12 ? n : 1.0);
    for (int i = 0; i < 4; ++i) q[i] /= n;
    double x = q[0], y = q[1], z = q[2], w = q[3];
    r[0] = 1 - 2 * (y * y + z * z); r[1] = 2 * (x * y + w * z);     r[2] = 2 * (x * z - w * y);
    r[3] = 2 * (x * y - w * z);     r[4] = 1 - 2 * (x * x + z * z); r[5] = 2 * (y * z + w * x);
    r[6] = 2 * (x * z + w * y);     r[7] = 2 * (y * z - w * x);     r[8] = 1 - 2 * (x * x + y * y);
}

// Fill one group of n floats (a vector, a quaternion, a matrix, or loose floats) for an input class.
inline void fill_group(float* v, int n, Rng& rng, Mode m) {
    switch (m) {
    case ZERO:
        for (int i = 0; i < n; ++i) v[i] = 0.0f;
        return;
    case NEGZERO:
        for (int i = 0; i < n; ++i) v[i] = -0.0f;
        return;
    case UNIT:
        for (int i = 0; i < n; ++i) v[i] = 0.0f;
        if (n == 16) { v[0] = v[5] = v[10] = v[15] = 1.0f; }
        else if (n == 12) { v[0] = v[5] = v[10] = 1.0f; }
        else if (n == 9) { v[0] = v[4] = v[8] = 1.0f; }
        else if (n == 4) { v[3] = 1.0f; }                           // identity quaternion
        else v[rng.below(n)] = rng.below(2) ? 1.0f : -1.0f;
        return;
    case ROTATION:
    case SCALED:
        if (n == 16 || n == 12 || n == 9) {
            double r[9];
            random_rotation(rng, r);
            int stride = n == 9 ? 3 : 4;
            for (int i = 0; i < n; ++i) v[i] = 0.0f;
            for (int row = 0; row < 3; ++row) {
                double s = m == SCALED ? rng.uniform(0.25, 4.0) : 1.0;
                for (int col = 0; col < 3; ++col) v[row * stride + col] = (float)(r[row * 3 + col] * s);
            }
            if (n == 16) {
                for (int col = 0; col < 3; ++col) v[12 + col] = (float)rng.uniform(-10, 10);
                v[15] = 1.0f;
            }
        } else if (n >= 2 && n <= 4) {
            double len = 0, t[4];
            for (int i = 0; i < n; ++i) { t[i] = rng.uniform(-1, 1); len += t[i] * t[i]; }
            len = std::sqrt(len > 1e-12 ? len : 1.0);
            double s = m == SCALED ? rng.uniform(0.25, 4.0) : 1.0;
            for (int i = 0; i < n; ++i) v[i] = (float)(t[i] / len * s);
        } else {
            for (int i = 0; i < n; ++i) v[i] = (float)rng.uniform(-1, 1);
        }
        return;
    default:
        for (int i = 0; i < n; ++i) v[i] = range_value(rng, m);
        return;
    }
}

inline float scalar_float(Rng& rng, Mode m, const ParamDesc& p) {
    if (p.has_domain) {
        switch (m) {
        case ZERO: return (float)p.lo;
        case NEGZERO: return (float)p.hi;
        case UNIT: return (float)(0.5 * (p.lo + p.hi));
        default: return (float)rng.uniform(p.lo, p.hi);
        }
    }
    switch (m) {
    case ZERO: return 0.0f;
    case NEGZERO: return -0.0f;
    case UNIT: { static const float e[6] = {1.0f, -1.0f, 0.5f, 2.0f, 0.0f, -0.5f}; return e[rng.below(6)]; }
    case ROTATION: return (float)rng.uniform(-6.2831853, 6.2831853);       // an angle
    case SCALED: return (float)rng.uniform(0.0, 1.0);                      // a blend factor
    default: return range_value(rng, m);
    }
}

// ---------------------------------------------------------------------------------------------------
// Buffers with guard zones
// ---------------------------------------------------------------------------------------------------

const uint32_t GUARD_WORD = 0x7FE5CA7Au;     // a quiet NaN: a stray read shows up in the result

struct Buf {
    std::vector<unsigned char> mem;
    size_t payload;
    Buf() : payload(0) {}
    void init(size_t n) {
        payload = (n + 7) & ~(size_t)7;
        mem.assign(GUARD + payload + GUARD, 0);
        for (size_t i = 0; i + 4 <= GUARD; i += 4) {
            std::memcpy(&mem[i], &GUARD_WORD, 4);
            std::memcpy(&mem[GUARD + payload + i], &GUARD_WORD, 4);
        }
    }
    unsigned char* p() { return mem.data() + GUARD; }
    // offset (relative to the payload start) of the first changed guard byte, or 0 when intact
    long guard_damage() const {
        for (size_t i = 0; i + 4 <= GUARD; i += 4) {
            if (std::memcmp(&mem[i], &GUARD_WORD, 4)) return (long)i - (long)GUARD;
            if (std::memcmp(&mem[GUARD + payload + i], &GUARD_WORD, 4)) return (long)(payload + i);
        }
        return 0;
    }
};

// ---------------------------------------------------------------------------------------------------
// Stand-ins for functions the unit calls
// ---------------------------------------------------------------------------------------------------

// A stand-in computes every output as a fixed linear combination of all its inputs. It has no state, so the
// order of calls does not matter, and it is continuous, so a last-bit difference between the inputs the
// two versions pass does not turn into a large difference of the outputs.
struct Stub {
    uint64_t id;
    double in[96];
    int nin;
    int nout;
    explicit Stub(const char* name) : id(hash_name(name)), nin(0), nout(0) {}
    void in_value(double v) {
        if (nin < 96) in[nin++] = (v == v && std::fabs(v) < 1e30) ? v : 0.0;
    }
    void in_object(const void* p, const Layout& l, int count = 1) {
        if (!p) return;
        for (int e = 0; e < count; ++e)
            for (int k = 0; k < l.nleaves; ++k)
                if (l.leaves[k].kind == 'f') {
                    float f;
                    std::memcpy(&f, (const char*)p + e * l.host_size + l.leaves[k].offset, 4);
                    in_value(f);
                }
    }
    double out_value() {
        Rng w(id * 1315423911ULL + (uint64_t)(nout++));
        double v = w.uniform(-1, 1);
        for (int i = 0; i < nin; ++i) v += w.uniform(-0.5, 0.5) * in[i];
        gekko::note_mag(v);
        return v;
    }
    void out_object(void* p, const Layout& l, int count = 1) {
        if (!p) return;
        for (int e = 0; e < count; ++e)
            for (int k = 0; k < l.nleaves; ++k)
                if (l.leaves[k].kind == 'f') {
                    float f = (float)out_value();
                    std::memcpy((char*)p + e * l.host_size + l.leaves[k].offset, &f, 4);
                }
    }
};

// ---------------------------------------------------------------------------------------------------
// The run
// ---------------------------------------------------------------------------------------------------

struct Progress {
    const char* phase;
    int case_index;
};
inline Progress& progress() { static Progress p = {"setup", -1}; return p; }

inline void crash_handler(int sig) {
    std::printf("CRASH %s case %d signal %d\n", progress().phase, progress().case_index, sig);
    std::fflush(stdout);
    std::_Exit(3);
}

inline std::string fmt_float(double v) {
    char b[64];
    float f = (float)v;
    uint32_t u;
    std::memcpy(&u, &f, 4);
    std::snprintf(b, sizeof b, "%.9g (0x%08X)", v, (unsigned)u);
    return b;
}

struct Verdict {
    int cases, failures;
    long zero_signs;        // outputs that are +0 in one version and -0 in the other (counted, not failed)
    double max_abs, max_rel, max_units;
    std::string first_failure;
    std::string not_checked;
    Verdict() : cases(0), failures(0), zero_signs(0), max_abs(0), max_rel(0), max_units(0) {}
};

// Compare two floats. Returns true when they agree within `tol` units of FLT_EPSILON * scale.
// Two NaNs agree; +0 and -0 agree but are counted.
inline bool close_enough(double a, double b, double scale, double tol, Verdict& v) {
    if (a == b) {
        if (a == 0.0 && std::signbit(a) != std::signbit(b)) ++v.zero_signs;
        return true;
    }
    if (a != a && b != b) return true;          // both NaN
    if (a != a || b != b || std::isinf(a) || std::isinf(b)) {
        v.max_units = INFINITY;
        return false;
    }
    double diff = std::fabs(a - b);
    double mag = std::fabs(a) > std::fabs(b) ? std::fabs(a) : std::fabs(b);
    double s = scale > mag ? scale : mag;
    double units = diff / (FLT_EPSILON * (s > 1e-30 ? s : 1e-30));
    if (diff > v.max_abs) v.max_abs = diff;
    if (mag > 0 && diff / mag > v.max_rel) v.max_rel = diff / mag;
    if (units > v.max_units) v.max_units = units;
    return units <= tol;
}

// Compare the bytes two versions left in one object (`count` elements laid out as `l`): floats within the
// tolerance, everything else exactly. `what` names the object in the message. Empty when they agree.
inline std::string compare_object(const char* what, const unsigned char* x, const unsigned char* y, size_t bytes,
                                  const Layout& l, int count, double scale, double tol, Verdict& v) {
    char msg[512];
    std::string why;
    std::vector<unsigned char> is_float(bytes, 0);
    for (int e = 0; e < count; ++e)
        for (int i = 0; i < l.nleaves; ++i) {
            const Leaf& leaf = l.leaves[i];
            if (leaf.kind != 'f') continue;
            size_t off = e * l.host_size + leaf.offset;
            if (off + 4 > bytes) continue;
            for (int j = 0; j < 4; ++j) is_float[off + j] = 1;
            float fx, fy;
            std::memcpy(&fx, x + off, 4);
            std::memcpy(&fy, y + off, 4);
            if (!close_enough(fx, fy, scale, tol, v) && why.empty()) {
                std::snprintf(msg, sizeof msg, "%s, float at offset 0x%X: expected %s, got %s", what, (unsigned)off,
                              fmt_float(fx).c_str(), fmt_float(fy).c_str());
                why = msg;
            }
        }
    for (size_t off = 0; off < bytes && why.empty(); ++off)
        if (!is_float[off] && x[off] != y[off]) {
            std::snprintf(msg, sizeof msg, "%s, byte at offset 0x%X (not a float): expected 0x%02X, got 0x%02X", what,
                          (unsigned)off, x[off], y[off]);
            why = msg;
        }
    return why;
}

// Remember which bytes of an object either version changed: `seen` collects them over all cases.
inline void note_changes(std::vector<unsigned char>& seen, const unsigned char* before, const unsigned char* x,
                         const unsigned char* y, size_t bytes) {
    if (seen.size() < bytes) seen.resize(bytes, 0);
    for (size_t i = 0; i < bytes; ++i)
        if (before[i] != x[i] || before[i] != y[i]) seen[i] = 1;
}

inline long count_outputs(const std::vector<unsigned char>& seen) {
    long n = 0;
    for (size_t i = 0; i < seen.size(); i += 4) {
        bool any = false;
        for (size_t j = i; j < i + 4 && j < seen.size(); ++j) any = any || seen[j];
        n += any;
    }
    return n;
}

inline std::string describe_inputs(const UnitDesc& u, const Args& a, const int* alias,
                                   std::vector<Buf>& pristine) {
    std::string s;
    char b[96];
    for (int k = 0; k < u.nparams; ++k) {
        const ParamDesc& p = u.params[k];
        s += "    ";
        s += p.name;
        s += " = ";
        if (p.kind == 'f' || p.kind == 'd') s += fmt_float(a.f[k]);
        else if (p.kind == 'i') { std::snprintf(b, sizeof b, "%lld", a.i[k]); s += b; }
        else if (alias[k] != k) { s += "(same object as "; s += u.params[alias[k]].name; s += ")"; }
        else {
            s += "{";
            int shown = 0;
            for (int e = 0; e < p.count && shown < 24; ++e)
                for (int l = 0; l < p.layout->nleaves && shown < 24; ++l) {
                    const Leaf& leaf = p.layout->leaves[l];
                    const unsigned char* at = pristine[k].p() + e * p.layout->host_size + leaf.offset;
                    if (leaf.kind == 'f') { float f; std::memcpy(&f, at, 4); std::snprintf(b, sizeof b, "%s%.9g", shown ? ", " : "", f); }
                    else { long long iv = 0; std::memcpy(&iv, at, leaf.size < 8 ? leaf.size : 8); std::snprintf(b, sizeof b, "%s%lld", shown ? ", " : "", iv); }
                    s += b;
                    ++shown;
                }
            s += shown >= 24 ? ", ...}" : "}";
        }
        s += "\n";
    }
    return s;
}

// Empty when the host lays the type out as the Wii does, else the explanation.
inline std::string layout_mismatch(const Layout& l) {
    char b[320];
    if (l.host_size != l.wii_size) {
        std::snprintf(b, sizeof b, "host layout of %s differs from the Wii layout (size 0x%X here, 0x%X on the Wii): "
                      "the offsets in the asm would be wrong", l.type_name, (unsigned)l.host_size, (unsigned)l.wii_size);
        return b;
    }
    for (int i = 0; i < l.nleaves; ++i)
        if (l.leaves[i].offset != l.leaves[i].wii_offset) {
            std::snprintf(b, sizeof b, "host layout of %s differs from the Wii layout (a member at 0x%X on the Wii is "
                          "at 0x%X here): the offsets in the asm would be wrong", l.type_name,
                          (unsigned)l.leaves[i].wii_offset, (unsigned)l.leaves[i].offset);
            return b;
        }
    return "";
}

// For types the asm reaches through a register variable: prints the verdict and returns true on a mismatch.
inline bool layout_problem(const Layout& l) {
    std::string why = layout_mismatch(l);
    if (why.empty()) return false;
    std::printf("STATUS NOTCHECKED\nREASON %s\n", why.c_str());
    return true;
}

inline int run_unit(const UnitDesc& u, CallFn ref, CallFn port) {
    std::signal(SIGSEGV, crash_handler);
    std::signal(SIGFPE, crash_handler);
    std::signal(SIGILL, crash_handler);
    std::signal(SIGABRT, crash_handler);
    Verdict v;
    gekko::st().c_assign_defines_ps1 = u.assume_ps1_copy ? 1 : 0;
    char msg[640];

    if (!gekko::host_fma_ok())
        v.not_checked = "std::fma of this host is not a correctly rounded fused multiply-add; the model of the "
                        "fused instructions (ps_madd, fmadds, ...) needs one";

    // The asm offsets are Wii offsets; the C code of both versions uses the host layout.
    for (int k = 0; k < u.nparams && v.not_checked.empty(); ++k)
        if (u.params[k].kind == 'p') v.not_checked = layout_mismatch(*u.params[k].layout);

    // Writable globals: first contents, and what each version leaves in them.
    std::vector<std::vector<unsigned char> > G0(u.nglobals), GA(u.nglobals);
    for (int g = 0; g < u.nglobals; ++g) {
        const unsigned char* at = (const unsigned char*)u.globals[g].addr;
        G0[g].assign(at, at + u.globals[g].size);
    }

    std::vector<Buf> A(u.nparams), B(u.nparams), P(u.nparams);
    std::vector<std::vector<unsigned char> > seen(u.nparams + u.nglobals);
    int returns_value = 0;      // number of floats / integers returned (2 for a pair)
    int asm_cases = 0;          // cases in which at least one translated instruction ran
    for (int c = 0; c < u.cases && v.not_checked.empty(); ++c) {
        progress().case_index = c;
        progress().phase = "setup";
        Mode mode = SCHEDULE[c % 16];
        const int* alias = u.alias + (size_t)u.nparams * ((c % 4 == 3 && u.nalias > 1) ? 1 + (c / 4) % (u.nalias - 1) : 0);
        Rng rng((hash_name(u.name) ^ u.seed) + (uint64_t)c * 0x100000001B3ULL);
        Args a, b;
        double input_mag = 0;
        for (int k = 0; k < u.nparams; ++k) {
            const ParamDesc& p = u.params[k];
            a.ptr[k] = b.ptr[k] = 0;
            a.f[k] = b.f[k] = 0;
            a.i[k] = b.i[k] = 0;
            if (p.kind == 'p') {
                const Layout& l = *p.layout;
                A[k].init(l.host_size * p.count);
                for (int e = 0; e < p.count; ++e) {
                    unsigned char* base = A[k].p() + e * l.host_size;
                    int i = 0;
                    while (i < l.nleaves) {
                        const Leaf& leaf = l.leaves[i];
                        if (leaf.kind == 'f') {
                            float tmp[64];
                            int n = 0;
                            while (i + n < l.nleaves && n < 64 && l.leaves[i + n].kind == 'f' &&
                                   l.leaves[i + n].group == leaf.group) ++n;
                            fill_group(tmp, n, rng, mode);
                            for (int j = 0; j < n; ++j) {
                                std::memcpy(base + l.leaves[i + j].offset, &tmp[j], 4);
                                if (std::fabs(tmp[j]) > input_mag) input_mag = std::fabs(tmp[j]);
                            }
                            i += n;
                        } else {
                            if (leaf.kind == 'd') { double d = range_value(rng, mode == ZERO ? RANGE_A : mode); std::memcpy(base + leaf.offset, &d, 8); }
                            else if (leaf.kind != 'p') {
                                // integers (flags, modes, counts): small values
                                unsigned long long small = (unsigned long long)rng.below(4);
                                if (leaf.size == 1) { uint8_t x = (uint8_t)small; std::memcpy(base + leaf.offset, &x, 1); }
                                else if (leaf.size == 2) { uint16_t x = (uint16_t)small; std::memcpy(base + leaf.offset, &x, 2); }
                                else if (leaf.size == 4) { uint32_t x = (uint32_t)small; std::memcpy(base + leaf.offset, &x, 4); }
                                else if (leaf.size == 8) { uint64_t x = small; std::memcpy(base + leaf.offset, &x, 8); }
                            }
                            ++i;
                        }
                    }
                }
            } else if (p.kind == 'i') {
                a.i[k] = p.has_domain ? (long long)p.lo + rng.below((int)(p.hi - p.lo) + 1) : rng.below(4);
            } else {
                a.f[k] = scalar_float(rng, mode, p);
                if (std::fabs(a.f[k]) > input_mag) input_mag = std::fabs(a.f[k]);
            }
            b.f[k] = a.f[k];
            b.i[k] = a.i[k];
        }
        gekko::st().nzones = 0;
        for (int k = 0; k < u.nparams; ++k) {
            if (u.params[k].kind != 'p') continue;
            B[k] = A[k];
            P[k] = A[k];
            a.ptr[k] = A[alias[k]].p();
            b.ptr[k] = B[alias[k]].p();
            gekko::Zone lo = {(gekko::uptr)A[k].mem.data(), (gekko::uptr)A[k].p()};
            gekko::Zone hi = {(gekko::uptr)A[k].p() + A[k].payload, (gekko::uptr)A[k].p() + A[k].payload + GUARD};
            if (gekko::st().nzones + 2 <= 64) {
                gekko::st().zones[gekko::st().nzones++] = lo;
                gekko::st().zones[gekko::st().nzones++] = hi;
            }
        }

        Ret ra, rb;
        gekko::begin_case();
        progress().phase = "REF (translated asm)";
        ref(a, ra);
        if (gekko::st().steps > 0) ++asm_cases;
        double scale = gekko::st().maxmag > input_mag ? gekko::st().maxmag : input_mag;
        if (gekko::st().undef_site) {
            std::snprintf(msg, sizeof msg, "the result depends on a register half the asm never defined (%s) at %s; "
                          "it is either ps1 of a float that C code assigned or a register the compiler set",
                          gekko::st().undef_what, gekko::st().undef_site);
            v.not_checked = msg;
            break;
        }
        if (gekko::st().zone_site) {
            std::snprintf(msg, sizeof msg, "the asm accesses memory outside the object it was given (%s); "
                          "an array parameter needs an `array` override", gekko::st().zone_site);
            v.not_checked = msg;
            break;
        }
        for (int k = 0; k < u.nparams; ++k)
            if (u.params[k].kind == 'p' && A[k].guard_damage()) {
                std::snprintf(msg, sizeof msg, "the reference version writes outside the object passed as '%s' (offset %ld); "
                              "an array parameter needs an `array` override", u.params[k].name, A[k].guard_damage());
                v.not_checked = msg;
            }
        if (!v.not_checked.empty()) break;
        for (int g = 0; g < u.nglobals; ++g) {
            unsigned char* at = (unsigned char*)u.globals[g].addr;
            GA[g].assign(at, at + u.globals[g].size);
            std::memcpy(at, G0[g].data(), u.globals[g].size);
        }
        gekko::st().nzones = 0;
        progress().phase = "PORT (plain C)";
        port(b, rb);
        progress().phase = "compare";
        ++v.cases;

        std::string why;
        if (ra.kind != rb.kind) {
            why = rb.kind == 'x' ? "the C version must return a struct of exactly two floats for a pair"
                                 : "the two versions return different kinds of value";
        } else if (ra.kind == 'i') {
            returns_value = 1;
            if (ra.i != rb.i) {
                std::snprintf(msg, sizeof msg, "return value: expected %lld, got %lld", ra.i, rb.i);
                why = msg;
            }
        } else if (ra.kind == 'f' || ra.kind == '2') {
            returns_value = ra.kind == '2' ? 2 : 1;
            if (!close_enough(ra.ps0, rb.ps0, scale, u.tolerance, v))
                why = "return value" + std::string(ra.kind == '2' ? " (ps0)" : "") + ": expected " + fmt_float(ra.ps0) + ", got " + fmt_float(rb.ps0);
            else if (ra.kind == '2' && !close_enough(ra.ps1, rb.ps1, scale, u.tolerance, v))
                why = "return value (ps1): expected " + fmt_float(ra.ps1) + ", got " + fmt_float(rb.ps1);
        }
        for (int k = 0; k < u.nparams; ++k) {
            const ParamDesc& p = u.params[k];
            if (p.kind != 'p') continue;
            note_changes(seen[k], P[k].p(), A[k].p(), B[k].p(), A[k].payload);
            if (!why.empty()) continue;
            if (B[k].guard_damage()) {
                std::snprintf(msg, sizeof msg, "the C version writes outside the object passed as '%s' (offset %ld from its start)",
                              p.name, B[k].guard_damage());
                why = msg;
                continue;
            }
            why = compare_object(p.name, A[k].p(), B[k].p(), A[k].payload, *p.layout, p.count, scale, u.tolerance, v);
        }
        for (int g = 0; g < u.nglobals; ++g) {
            const GlobalDesc& gd = u.globals[g];
            unsigned char* at = (unsigned char*)gd.addr;
            note_changes(seen[u.nparams + g], G0[g].data(), GA[g].data(), at, gd.size);
            if (why.empty()) {
                std::string name = std::string("global ") + gd.name;
                if (gd.layout) {
                    why = compare_object(name.c_str(), GA[g].data(), at, gd.size, *gd.layout, gd.count, scale, u.tolerance, v);
                } else if (std::memcmp(GA[g].data(), at, gd.size)) {
                    std::snprintf(msg, sizeof msg, "the two versions leave different bytes in the global '%s', whose type the "
                                  "harness cannot lay out, so it cannot tell floats (compared with a tolerance) from "
                                  "other data", gd.name);
                    v.not_checked = msg;
                }
            }
            std::memcpy(at, G0[g].data(), gd.size);
        }
        if (!why.empty()) {
            ++v.failures;
            if (v.first_failure.empty()) {
                std::snprintf(msg, sizeof msg, "case %d (%s%s): ", c, MODE_NAMES[mode], alias != u.alias ? ", aliased pointers" : "");
                v.first_failure = msg + why + "\n  inputs:\n" + describe_inputs(u, a, alias, P);
            }
        }
    }

    // What was actually compared. A check that compared nothing is not a check.
    long outputs = 0;
    for (size_t k = 0; k < seen.size(); ++k) outputs += count_outputs(seen[k]);
    if (v.not_checked.empty() && v.cases == 0)
        v.not_checked = "no input case was run";
    if (v.not_checked.empty() && !v.failures && asm_cases == 0)
        v.not_checked = "the asm was not executed on any input case: the C code around it never reached it with the "
                        "inputs and stand-in callees of the harness, so nothing was compared with it";
    if (v.not_checked.empty() && !v.failures && !returns_value && outputs == 0)
        v.not_checked = "nothing to compare: the function returns no value and neither version changed a byte of the "
                        "objects passed to it or of a global the harness knows (its result goes somewhere the "
                        "harness does not look)";

    progress().phase = "report";
    for (int i = 0; i < u.nnotes; ++i) std::printf("NOTE %s\n", u.notes[i]);
    if (v.zero_signs)
        std::printf("NOTE %ld output values are +0 in one version and -0 in the other (accepted)\n", v.zero_signs);
    std::printf("CASES %d\n", v.cases);
    std::printf("ASMCASES %d\n", asm_cases);
    std::printf("OUTPUTS %ld\n", outputs + returns_value);
    std::printf("MAXABS %.3g\n", v.max_abs);
    std::printf("MAXREL %.3g\n", v.max_rel);
    std::printf("MAXUNITS %.3g\n", v.max_units);
    std::printf("TOLERANCE %.3g\n", u.tolerance);
    if (!v.not_checked.empty()) {
        std::printf("STATUS NOTCHECKED\nREASON %s\n", v.not_checked.c_str());
    } else if (v.failures) {
        std::printf("STATUS FAIL\nFAILURES %d\nDETAIL<<\n%sDETAIL>>\n", v.failures, v.first_failure.c_str());
    } else {
        std::printf("STATUS PASS\n");
    }
    std::fflush(stdout);
    return 0;
}

}  // namespace pscheck

#endif
