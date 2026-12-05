// GRID (grid object) script natives and grid queries, engine 0x80171344-0x80171EBC (packet D0485).
// The natives pop their arguments with fn_8007E2C0 (long), fn_8007F238 (float), fn_8007E678 (vector*) and the
// grid object with the lazy GRI_POP_CURRENT (see GRID_80171EBC.cpp), push results with fn_8007E434 (long) or
// fn_8007F080 (vector) and return pc + 4.
#include "LyN/lyn.h"

struct GRI {
    char pad00[0x40];
    float cellSize;              // 0x40 (lfs)
    char pad44[0x54 - 0x44];
    MTH_tt_Vector3* startPos;    // 0x54
};

extern char* lbl_8054DD84;                                     // universe
extern char* lbl_8054DDF0;                                     // grid context
extern void** lbl_8054DE1C;                                    // VM pointer stack base
extern unsigned long lbl_8054DE20;                             // VM pointer stack top (bytes)
extern long lbl_8054DE24;                                      // VM pointer stack count
extern "C" void* fn_80076DE4(char*, char*, unsigned long, unsigned long);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" long fn_8007E2C0();                                 // pop long
extern "C" float fn_8007F238();                                // pop float
extern "C" MTH_tt_Vector3* fn_8007E678();                      // pop vector*
extern "C" void* fn_800817F0();                                // pop OBJ*
extern "C" void fn_8007E434(long);                             // push long
extern "C" void fn_8007F080(MTH_tt_Vector3*);                  // push vector

// Resolves the pending lazy request in the context slot if any, then pops the slot into cur.
#define GRI_POP_CURRENT(cur)                                                                             \
    {                                                                                                    \
        char* ctx_ = lbl_8054DDF0;                                                                       \
        unsigned long s_ = *(unsigned long*)(ctx_ + 0x2380C);                                            \
        if (s_ & 1) {                                                                                    \
            if (s_ & 0x10000) {                                                                          \
                *(void**)(lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84,                            \
                    *(char**)(lbl_8054DD84 + 0xC) + 0x18, (s_ & 0xFFFF0000) >> 17,                       \
                    (unsigned short)((s_ & 0xFFFF) >> 1));                                               \
            } else {                                                                                     \
                *(void**)(lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84,                            \
                    *(char**)(ctx_ + 0x23804) + 0x2C, (s_ & 0xFFFF0000) >> 17,                           \
                    (unsigned short)((s_ & 0xFFFF) >> 1));                                               \
            }                                                                                            \
        }                                                                                                \
        cur = (GRI*)*(void**)(lbl_8054DDF0 + 0x2380C);                                                   \
        *(void**)(lbl_8054DDF0 + 0x2380C) = *(void**)(lbl_8054DDF0 + 0x23810);                           \
    }

extern "C" long fn_8016C154();
extern "C" void fn_8016FA34(long, MTH_tt_Vector3*, signed char);

// ---- 0x80171344: error-checked dispatch to fn_8016FA34 (prints ERR0008 when no grid is found)
extern "C" void fn_80171344(MTH_tt_Vector3* p, long c) {
    long r = fn_8016C154();
    if (r == 0) {
        fn_8006D598("[GRI]ERR0008: No GRID found on specified position \n");
    } else {
        fn_8016FA34(r, p, (signed char)c);
    }
}

// ---- 0x8017139C: native, pops a long and a vector and calls fn_80171344
extern "C" char* fn_8017139C(char* self) {
    long c = fn_8007E2C0();
    MTH_tt_Vector3* p = fn_8007E678();
    fn_80171344(p, c);
    return self + 4;
}

extern "C" long fn_8016FADC(GRI* g, MTH_tt_Vector3* v);

// ---- 0x801713DC: native, pops a grid and a vector, pushes fn_8016FADC(grid, vector)
// NONMATCHING: 91% lazy-pop macro register allocation differs
extern "C" char* fn_801713DC(char* self) {
    GRI* g;
    GRI_POP_CURRENT(g);
    MTH_tt_Vector3* v = fn_8007E678();
    fn_8007E434(fn_8016FADC(g, v));
    return self + 4;
}

extern "C" long fn_8016C534(GRI* g, float f, MTH_tt_Vector3* a, MTH_tt_Vector3* b, void* p, long n);

// ---- 0x801714B8: native, pops a grid, a pointer-stack entry, two vectors, a float and a long
// NONMATCHING: 92% lazy-pop macro register allocation differs
extern "C" char* fn_801714B8(char* self) {
    GRI* g;
    GRI_POP_CURRENT(g);
    long n = fn_8007E2C0();
    unsigned long top = lbl_8054DE20;
    long cnt = lbl_8054DE24;
    lbl_8054DE20 = top - 4;
    cnt = cnt - 1;
    void** base = lbl_8054DE1C;
    lbl_8054DE24 = cnt;
    void* p = base[cnt];
    MTH_tt_Vector3* b = fn_8007E678();
    MTH_tt_Vector3* a = fn_8007E678();
    float f = fn_8007F238();
    fn_8007E434(fn_8016C534(g, f, a, b, p, n));
    return self + 4;
}

extern "C" long fn_8017057C(GRI* g, MTH_tt_Vector3* v, long x, long y);

// ---- 0x801715DC: GRI tag (tail call into fn_8017057C)
long GRID_Tag_C(GRI* g, MTH_tt_Vector3* v, long x, long y) {
    return fn_8017057C(g, v, x, y);
}

// ---- 0x801715E0: native, pops a grid, two longs and a vector, pushes fn_8017057C(...)
// NONMATCHING: 91% lazy-pop macro register allocation differs
extern "C" char* fn_801715E0(char* self) {
    GRI* g;
    GRI_POP_CURRENT(g);
    long y = fn_8007E2C0();
    long x = fn_8007E2C0();
    MTH_tt_Vector3* v = fn_8007E678();
    fn_8007E434(fn_8017057C(g, v, x, y));
    return self + 4;
}

extern "C" long fn_801704C4(GRI* g, MTH_tt_Vector3* a, long b, long c, MTH_tt_Vector3* d);

// ---- 0x801716D4: native, pops a grid, two vectors and two longs, pushes fn_801704C4(...)
// NONMATCHING: 92% lazy-pop macro register allocation differs
extern "C" char* fn_801716D4(char* self) {
    GRI* g;
    GRI_POP_CURRENT(g);
    MTH_tt_Vector3* d = fn_8007E678();
    long c = fn_8007E2C0();
    long b = fn_8007E2C0();
    MTH_tt_Vector3* a = fn_8007E678();
    fn_8007E434(fn_801704C4(g, a, b, c, d));
    return self + 4;
}

extern "C" long fn_80170414(GRI* g, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long n, float f);

// ---- 0x801717D4: native, pops a grid, a long, a float and two vectors, pushes fn_80170414(...)
// NONMATCHING: 92% lazy-pop macro register allocation differs
extern "C" char* fn_801717D4(char* self) {
    GRI* g;
    GRI_POP_CURRENT(g);
    long n = fn_8007E2C0();
    float f = fn_8007F238();
    MTH_tt_Vector3* b = fn_8007E678();
    MTH_tt_Vector3* a = fn_8007E678();
    fn_8007E434(fn_80170414(g, a, b, n, f));
    return self + 4;
}

extern "C" long fn_80170634(GRI* g, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c);

// ---- 0x801718DC: GRI tag box (tail call into fn_80170634)
long GRID_TagBox_C(GRI* g, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c) {
    return fn_80170634(g, a, b, c);
}

// ---- 0x801718E0: native, pops a grid, two vectors and a long, pushes fn_80170634(...)
// NONMATCHING: 91% lazy-pop macro register allocation differs
extern "C" char* fn_801718E0(char* self) {
    GRI* g;
    GRI_POP_CURRENT(g);
    long c = fn_8007E2C0();
    MTH_tt_Vector3* b = fn_8007E678();
    MTH_tt_Vector3* a = fn_8007E678();
    fn_8007E434(fn_80170634(g, a, b, c));
    return self + 4;
}

extern "C" long fn_8016B480(GRI* g, MTH_tt_Vector3* v, long* a, long* b);

// ---- 0x801719D4: true when the grid query fn_8016B480 finds a cell
long GRID_IsIn_C(GRI* g, MTH_tt_Vector3* v) {
    long a, b;
    return fn_8016B480(g, v, &a, &b) != 0;
}

// ---- 0x80171A04: native, pops a grid and a vector, pushes GRID_IsIn_C(grid, vector)
// NONMATCHING: 91% lazy-pop macro register allocation differs
extern "C" char* fn_80171A04(char* self) {
    GRI* g;
    GRI_POP_CURRENT(g);
    MTH_tt_Vector3* v = fn_8007E678();
    fn_8007E434(GRID_IsIn_C(g, v));
    return self + 4;
}

extern "C" void fn_8016B05C(GRI* g, MTH_tt_Vector3* p, unsigned long* ix, unsigned long* iy);

// ---- 0x80171AF0: grid position of the vector a (cell centre), written to out
// NONMATCHING: 94% float constant and fmadds operand register allocation differ
void GRID_PosGet_C(GRI* g, MTH_tt_Vector3* a, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, a);
    unsigned long ix, iy;
    fn_8016B05C(g, out, &ix, &iy);
    out->x = g->startPos->x + (g->cellSize * 0.5f + (float)ix);
    out->y = g->startPos->y + (g->cellSize * 0.5f + (float)iy);
    out->z = g->startPos->z;
}

// ---- 0x80171BB4: native, pops a grid and a vector, pushes GRID_PosGet_C(grid, vector)
// NONMATCHING: 91% lazy-pop macro register allocation differs
extern "C" char* fn_80171BB4(char* self) {
    GRI* g;
    GRI_POP_CURRENT(g);
    MTH_tt_Vector3* p = fn_8007E678();
    MTH_tt_Vector3 out;
    GRID_PosGet_C(g, p, &out);
    fn_8007F080(&out);
    return self + 4;
}

extern "C" MTH_tt_Vector3* pt_GetTranslation__3OBJFUl(void* obj, unsigned long flag);
extern "C" void OBJ_SightGet_C(OBJ* obj, MTH_tt_Vector3* out);
extern "C" long fn_8016E8D4(long r, MTH_tt_Vector3* p, MTH_tt_Vector3* s);

// ---- 0x80171C98: object-based grid lookup (ERR0007 when the object has no grid)
// NONMATCHING: 99% float/register allocation differs
extern "C" long fn_80171C98(OBJ* o) {
    pt_GetTranslation__3OBJFUl(o, 1);
    long r = fn_8016C154();
    if (r == 0) {
        fn_8006D598("[GRI]ERR0007: No GRID found on object's position \n");
        return 0;
    }
    MTH_tt_Vector3 sight;
    OBJ_SightGet_C(o, &sight);
    MTH_tt_Vector3* p = pt_GetTranslation__3OBJFUl(o, 1);
    return fn_8016E8D4(r, p, &sight);
}

// ---- 0x80171D18: native, pushes fn_80171C98 of the current object
extern "C" char* fn_80171D18(char* self) {
    OBJ* o = (OBJ*)fn_800817F0();
    fn_8007E434(fn_80171C98(o));
    return self + 4;
}

extern "C" void fn_8016C860(GRI* g, long n, MTH_tt_Vector3* v, MTH_tt_Vector3* out, float f);

// ---- 0x80171D50: native, pops a grid, a vector, a long and a float, pushes the result vector
// NONMATCHING: 91% lazy-pop macro register allocation differs
extern "C" char* fn_80171D50(char* self) {
    GRI* g;
    GRI_POP_CURRENT(g);
    MTH_tt_Vector3* v = fn_8007E678();
    long n = fn_8007E2C0();
    float f = fn_8007F238();
    MTH_tt_Vector3 out;
    fn_8016C860(g, n, v, &out, f);
    fn_8007F080(&out);
    return self + 4;
}

extern "C" void fn_8016AF30();
extern "C" void fn_8016AF48(unsigned char);

// ---- 0x80171E48: clears the capacity filters
void GRID_ResetCapacityFilters_C() {
    fn_8016AF30();
}

// ---- 0x80171E4C: native, clears the capacity filters
extern "C" char* fn_80171E4C(char* self) {
    GRID_ResetCapacityFilters_C();
    return self + 4;
}

// ---- 0x80171E7C: adds a capacity filter (byte value)
void GRID_AddCapacityFilter_C(long x) {
    fn_8016AF48((unsigned char)x);
}

// ---- 0x80171E84: native, pops a long and adds it as a capacity filter
extern "C" char* fn_80171E84(char* self) {
    GRID_AddCapacityFilter_C(fn_8007E2C0());
    return self + 4;
}
