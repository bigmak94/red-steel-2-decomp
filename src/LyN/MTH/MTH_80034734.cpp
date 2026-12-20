// MTH TOOvector instances and curve functions (main.dol 0x80034734-0x8003578C): the TOOvector<T,Ul,0> element
// lists (SetMaxSize / dtor / x_Add / RemoveAtOrdered / SetCount helpers) and the MTH_tt_Curve keyframe curves
// (duplicate, load from the stream, destroy, interpolate, colour interpolate, cubic P3 evaluation).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // engine heap
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);                 // alloc
extern "C" void fn_800403C4(void* heap, void* p);                             // free
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);        // realloc
extern "C" void fn_802AB9F8(char* d, const char* s, unsigned long n);         // memmove
extern "C" double floor(double x);

struct MTH_PolyEdge { unsigned long w0, w1, w2, w3, w4, w5, w6, w7; };    // 32-byte element, copied as 8 words
struct MTH_PolyFace;
float MTH_f32_CurveInterpolateTime(unsigned long count, float* table, float x);

// TOOvector<T,U,N>: data, count, max (12 bytes). Deleting destructor = operator delete through the K3D heap.
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U max;
    bool SetMaxSize(U n);
    long x_Add(const T& v);
    ~TOOvector();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// 0x80034734 (instance PolyEdge) / 0x80034818 (Vector3) / 0x800348FC (PolyFace*) / 0x80034B80 (float) /
// 0x80034C00 (Ul) : same template body, element size taken from sizeof(T)
template <class T, class U, int N>
bool TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != max) {
        if (count > n) {
            count = n;
        }
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) {
            return false;
        }
        data = p;
        max = n;
    }
    return true;
}

// 0x800347B4 (Vector3) / 0x80034898 (PolyFace*) / 0x80034B1C (float): SetMaxSize(0), then clear data
template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

// explicit member instantiations: these two members are only referenced from outside this packet
template bool TOOvector<MTH_tt_Vector3, unsigned long, 0>::SetMaxSize(unsigned long);
template TOOvector<MTH_tt_Vector3, unsigned long, 0>::~TOOvector();
template TOOvector<MTH_PolyFace*, unsigned long, 0>::~TOOvector();

// SetCount helpers (unnamed in the map): count = n, growing first when n is above max
extern "C" void fn_80034A78(TOOvector<MTH_PolyEdge, unsigned long, 0>* v, unsigned long n);
extern "C" void fn_80034D88(TOOvector<float, unsigned long, 0>* self, unsigned long n);
extern "C" void fn_8002C0E4(TOOvector<unsigned long, unsigned long, 0>* v, unsigned long n);

// 0x8003497C: PolyEdge append (grow, copy the 32-byte element, count+1 through fn_80034A78)
template <>
long TOOvector<MTH_PolyEdge, unsigned long, 0>::x_Add(const MTH_PolyEdge& v) {
    bool ok;
    if (data == 0 || count == max) {
        unsigned long n = (max * 3) / 2 + 4;
        if (n > max * 2) {
            n = max * 2;
        }
        if (n < 4) {
            n = 4;
        }
        ok = SetMaxSize(n);
    } else {
        ok = true;
    }
    if (!ok) {
        return -1;
    }
    MTH_PolyEdge* d = &data[count];
    d->w0 = v.w0;
    d->w1 = v.w1;
    d->w2 = v.w2;
    d->w3 = v.w3;
    d->w4 = v.w4;
    d->w5 = v.w5;
    d->w6 = v.w6;
    d->w7 = v.w7;
    fn_80034A78(this, count + 1);
    return count - 1;
}

// 0x80034AB8: remove element i keeping order (memmove the tail down by one, then SetCount(count - 1))
extern "C" void fn_80034AB8(TOOvector<MTH_PolyEdge, unsigned long, 0>* v, unsigned long i) {
    unsigned long cnt = v->count;
    if (i < cnt) {
        char* d = (char*)v->data + i * 32;
        unsigned long rest = cnt - (i + 1);
        fn_802AB9F8(d, d + 0x20, rest * 32);
        fn_80034A78(v, v->count - 1);
    }
}

// 0x80034A78 (SetCount for PolyEdge): count = n, growing first when n is above max
extern "C" void fn_80034A78(TOOvector<MTH_PolyEdge, unsigned long, 0>* v, unsigned long n) {
    if (n > v->max) {
        v->SetMaxSize(n);
    }
    v->count = n;
}

// 0x80034C00: unsigned long append (SetCount through fn_8002C0E4)
template <>
long TOOvector<unsigned long, unsigned long, 0>::x_Add(const unsigned long& v) {
    bool ok;
    if (data == 0 || count == max) {
        unsigned long n = (max * 3) / 2 + 4;
        if (n > max * 2) {
            n = max * 2;
        }
        if (n < 4) {
            n = 4;
        }
        ok = SetMaxSize(n);
    } else {
        ok = true;
    }
    if (!ok) {
        return -1;
    }
    data[count] = v;
    fn_8002C0E4(this, count + 1);
    return count - 1;
}

// 0x80034CC0: float append (unnamed in the map; same growth as PolyEdge)
extern "C" long fn_80034CC0(TOOvector<float, unsigned long, 0>* self, const float& v) {
    bool ok;
    if (self->data == 0 || self->count == self->max) {
        unsigned long n = (self->max * 3) / 2 + 4;
        if (n > self->max * 2) {
            n = self->max * 2;
        }
        if (n < 4) {
            n = 4;
        }
        ok = self->SetMaxSize(n);
    } else {
        ok = true;
    }
    if (!ok) {
        return -1;
    }
    self->data[self->count] = v;
    fn_80034D88(self, self->count + 1);
    return self->count - 1;
}

// 0x80034D88: SetCount for float
extern "C" void fn_80034D88(TOOvector<float, unsigned long, 0>* self, unsigned long n) {
    if (n > self->max) {
        self->SetMaxSize(n);
    }
    self->count = n;
}

// 0x80034DC8: MTH_PolyFace owns two lists: unsigned long list at +0x00 and float list at +0x0C
struct MTH_PolyFace {
    TOOvector<unsigned long, unsigned long, 0> ids;     // +0x00
    TOOvector<float, unsigned long, 0> vals;            // +0x0C
    ~MTH_PolyFace();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

MTH_PolyFace::~MTH_PolyFace() {}

// 0x80034E34: SetCount for the MTH_PolyFace* list
extern "C" void fn_80034E34(TOOvector<MTH_PolyFace*, unsigned long, 0>* self, unsigned long n) {
    if (n > self->max) {
        self->SetMaxSize(n);
    }
    self->count = n;
}

// 0x80034E74: MTH_tt_Curve (0x20 bytes): time/value endpoints, key count, key table, flags, colour table
struct MTH_tt_Curve {
    float t0;                       // +0x00 start time
    float t1;                       // +0x04 end time
    float v0;                       // +0x08 start value
    float v1;                       // +0x0C end value
    unsigned long count;            // +0x10 number of words in the key table
    float* table;                   // +0x14 keys: 0x14-byte records (time, value, a, b, type)
    unsigned long flags;            // +0x18 bit 0 = wrap the time, bit 1 = colour table present
    unsigned long* colors;          // +0x1C count / 5 colours
};

struct MTH_CurveKey {
    float t;                        // +0x00
    float v;                        // +0x04
    float a;                        // +0x08 outgoing tangent (prev key)
    float b;                        // +0x0C incoming tangent
    unsigned long type;             // +0x10 interpolation type (low 16 bits)
};

// 0x80034E74
MTH_tt_Curve* MTH_pt_CurveDuplicate(const MTH_tt_Curve* c) {
    if (c == 0) {
        return 0;
    }
    MTH_tt_Curve* d = (MTH_tt_Curve*)fn_8001CBD8(lbl_804A807C, 0x20);
    memcpy(d, c, 0x20);
    if (d->count != 0) {
        d->table = (float*)fn_8001CBD8(lbl_804A807C, d->count * 4);
        memcpy(d->table, c->table, d->count * 4);
    }
    if (d->colors != 0) {
        d->colors = (unsigned long*)fn_8001CBD8(lbl_804A807C, (d->count / 5) * 4);
        memcpy(d->colors, c->colors, (d->count / 5) * 4);
    }
    return d;
}

// stream readers (cursor = pointer to the read position)
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" float fn_8002CE54(void* cursor, long kind, long flags);
extern "C" void fn_8002DA90(void* dst, void* cursor, unsigned long n, long kind, long flags);
extern "C" void fn_8002D9B8(void* dst, void* cursor, unsigned long n, long kind, long flags);
extern "C" void Priv_ReadDOEf32__FPfPPvUcPCc(float* out, void** cursor, unsigned char kind, const char* name);
extern "C" unsigned long fn_802A61DC(float f);                                   // float -> unsigned

// 0x80034F44: loads one curve from the stream at *p and advances *p
MTH_tt_Curve* MTH_CurveLoadBuffer(unsigned long** p) {
    MTH_tt_Curve* c = (MTH_tt_Curve*)fn_8001CBD8(lbl_804A807C, 0x20);
    void* cur = *p;
    unsigned long kind = fn_8002CCDC(&cur, 2, 0, 0);
    c->t0 = fn_8002CE54(&cur, 2, 0);
    c->v0 = fn_8002CE54(&cur, 2, 0);
    c->t1 = fn_8002CE54(&cur, 2, 0);
    c->v1 = fn_8002CE54(&cur, 2, 0);
    c->count = fn_8002CCDC(&cur, 2, 0, 0);
    c->flags = 0;
    if (kind > 2) {
        c->flags = fn_8002CCDC(&cur, 2, 0, 0);
    }
    if (kind != 0) {
        Priv_ReadDOEf32__FPfPPvUcPCc(0, &cur, 1, 0);
        Priv_ReadDOEf32__FPfPPvUcPCc(0, &cur, 1, 0);
    }
    c->table = 0;
    if (c->count != 0) {
        c->table = (float*)fn_8001CBD8(lbl_804A807C, c->count * 4);
        fn_8002DA90(c->table, &cur, c->count, 2, 0);
    }
    if (kind < 2 && c->table != 0) {
        char* r = (char*)c->table;
        while ((long)*(float*)(r + 0x10) != 0) {
            *(unsigned long*)(r + 0x10) = fn_802A61DC(*(float*)(r + 0x10));
            r += 0x14;
        }
        *(unsigned long*)(r + 0x10) = fn_802A61DC(*(float*)(r + 0x10));
    }
    c->colors = 0;
    if (kind > 3 && c->count != 0 && (c->flags & 2)) {
        c->colors = (unsigned long*)fn_8001CBD8(lbl_804A807C, (c->count / 5) * 4);
        fn_8002D9B8(c->colors, &cur, c->count / 5, 2, 0);
    }
    *p = (unsigned long*)cur;
    return c;
}

// stream loader callback (ref->f0 is the loader, ref itself the source)
struct LOA_tt_Ref {
    void* f0;
};

extern "C" void* fn_8003101C(void* loader, void* src, unsigned long* out, long x, long y, long z);

// 0x80035160
MTH_tt_Curve* MTH_p_Callback_CurveLoad(LOA_tt_Ref* ref) {
    unsigned long* cur;
    unsigned long size;
    cur = (unsigned long*)fn_8003101C(ref->f0, ref, &size, 0, 0, -1);
    if (cur == 0) {
        return 0;
    }
    return MTH_CurveLoadBuffer(&cur);
}

extern "C" long fn_80031E0C(void* curve);

// 0x800351B4
void MTH_CurveDestroy(MTH_tt_Curve* c);

void MTH_CurveDestroyFile(MTH_tt_Curve* c) {
    if (c != 0) {
        if (fn_80031E0C(c)) {
            MTH_CurveDestroy(c);
        }
    }
}

// 0x800351F8
void MTH_CurveDestroy(MTH_tt_Curve* c) {
    if (c == 0) {
        return;
    }
    if (c->table != 0) {
        fn_800403C4(lbl_804A807C, c->table);
    }
    if (c->colors != 0) {
        fn_800403C4(lbl_804A807C, c->colors);
    }
    fn_800403C4(lbl_804A807C, c);
}

// 0x80035268: value of the curve at x (time remapped to the key-table parameter, then scaled to v0..v1)
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float x) {
    float t = x - c->t0;
    t /= (c->t1 - c->t0);
    if (t > 1.0f && (c->flags & 1)) {
        t -= (float)floor(t);
    }
    float r = MTH_f32_CurveInterpolateTime(c->count, c->table, t);
    float v1 = c->v1;
    float v0 = c->v0;
    float span = v1 - v0;
    r *= span;
    r += v0;
    return r;
}

// 0x80035308: colour of the curve at x (blend of the two colours around the key)
extern "C" unsigned long ABGR_u32_Interpol2Colors__FUlUlf(unsigned long c1, unsigned long c2, float t);

extern "C" unsigned long fn_80035308(MTH_tt_Curve* c, float x) {
    if ((c->flags & 2) == 0) {
        return 0;
    }
    float t = x - c->t0;
    t /= (c->t1 - c->t0);
    if (t > 1.0f && (c->flags & 1)) {
        t -= (float)floor(t);
    }
    float tt = MTH_f32_CurveInterpolateTime(c->count, c->table, t);
    unsigned long i = 0;
    MTH_CurveKey* k;
    MTH_CurveKey* first = (MTH_CurveKey*)c->table;
    k = first;
    while ((unsigned short)k->type != 0) {
        if (k->v > tt) {
            break;
        }
        k++;
        i++;
    }
    if (k != first) {
        i -= 1;
    }
    MTH_CurveKey* cur = first + i;
    float v0 = cur->v;
    float frac = (tt - v0) / (cur[1].v - v0);
    unsigned long* cols = c->colors;
    return ABGR_u32_Interpol2Colors__FUlUlf(cols[i], cols[i + 1], frac);
}

// 0x8003541C: cubic Hermite segment, p = {t0, v0, a0, b0, ?, t1, v1} (x is the local parameter 0..1)
// defined after MTH_f32_CurveInterpolateTime (its only caller) so the call stays out of line
float MTH_f32_CurveP3Get(float x, float* p);

// 0x80035474: value (0..1) of the key table at time x (0..1): find the first key after x, interpolate from the key before
// it by its type: 1 linear, 2 quadratic ease-in, 3 sine ease (polynomial sine of a 2pi-wrapped phase, a = frequency),
// 4 square wave (a = frequency), 5 cubic Hermite (MTH_f32_CurveP3Get); the result is clamped to 0..1 with fsel.
// NONMATCHING: 99.1% case-1 load order only (the target loads k[-1].v before k->v); logic verified block by block
// opt_lifetimes off keeps the sine polynomial accumulator in one register like the original.
#define MTH_M_Clamp01(x) ((float)__fsel(1.0f - (x), (float)__fsel((x), (x), 0.0), 1.0))
#define MTH_M_SinArg(u, a) ((u) * (6.2831855f * (a) + 3.1415927f) + 4.712389f)
#pragma push
#pragma opt_lifetimes off
float MTH_f32_CurveInterpolateTime(unsigned long count, float* table, float x) {
    if (table == 0) {
        return 0.0f;
    }
    float t = MTH_M_Clamp01(x);
    MTH_CurveKey* first = (MTH_CurveKey*)table;
    MTH_CurveKey* k = first;
    while ((unsigned short)k->type != 0) {
        if (k->t > t) {
            break;
        }
        k++;
    }
    if (k == first) {
        return 0.0f;
    }
    unsigned long type = (unsigned short)k[-1].type;
    float res = 0.0f;
    float a = k[-1].a;
    t -= k[-1].t;
    switch (type) {
    case 1:
        res = t * ((k->v - k[-1].v) / (k->t - k[-1].t));
        break;
    case 5: {
        t /= k->t - k[-1].t;
        float r = MTH_f32_CurveP3Get(t, (float*)&k[-1]);
        return MTH_M_Clamp01(r);
    }
    case 2: {
        float dt = k->t - k[-1].t;
        float dv = k->v - k[-1].v;
        t /= dt;
        res = t * t;
        res *= dv;
        break;
    }
    case 3: {
        float dt = k->t - k[-1].t;
        t /= dt;
        long n = (long)(MTH_M_SinArg(t, a) / 6.2831855f);
        n = (MTH_M_SinArg(t, a) >= 0.0f) ? n : n - 1;
        float r = MTH_M_SinArg(t, a) - 6.2831855f * (float)n;
        if (r <= 0.0f || r >= 6.2831855f) {
            r = 0.0f;
        }
        float c1 = 0.16605f;
        float c2 = 1.0f;
        float s = 0.00761f;
        if (r <= 3.1415927f) {
            if (r <= 1.5707964f) {
                float vv = r * r;
                s = s * vv - c1;
                s = s * vv + c2;
                s *= r;
            } else {
                float vv;
                float v = 1.5707964f - (r - 1.5707964f);
                vv = v * v;
                s = s * vv - c1;
                s = s * vv + c2;
                s *= v;
            }
        } else {
            if (r < 4.712389f) {
                float vv;
                float v = r - 3.1415927f;
                vv = v * v;
                s = s * vv - c1;
                s = s * vv + c2;
                s *= v;
                s = -s;
            } else {
                float vv;
                float v = 1.5707964f - (r - 4.712389f);
                vv = v * v;
                s = s * vv - c1;
                s = s * vv + c2;
                s *= v;
                s = -s;
            }
        }
        res = 0.5f * s + 0.5f;
        res *= k->v - k[-1].v;
        break;
    }
    case 4: {
        t /= k->t - k[-1].t;
        t *= 2.0f * a + 1.0f;
        long n = (long)(0.5f + t);
        float f4 = ((n & 1) != 0) ? 1.0f : 0.0f;
        res = f4 * (k->v - k[-1].v);
        break;
    }
    }
    float v = res + k[-1].v;
    return MTH_M_Clamp01(v);
}
#pragma pop

// 0x8003541C: cubic Hermite evaluation (x in 0..1) from the key pair stored at p (time at p[5], value at p[6])
// NONMATCHING: 97.5% register numbering of the first loads (p[5] / p[2]) differs (logic verified)
float MTH_f32_CurveP3Get(float x, float* p) {
    float d = p[5] - p[0];
    float m0 = p[2] * d;
    float m1 = p[3] * d;
    float y0 = p[1];
    float y1 = p[6];
    float c3 = 2.0f * (y0 - y1) + (m0 + m1);
    float c2 = (3.0f * (y1 - y0) - 2.0f * m0) - m1;
    return y0 + x * (m0 + x * (c2 + x * c3));
}
