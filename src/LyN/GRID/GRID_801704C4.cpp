// GRID cell walks, grid loader and script natives, engine 0x801704C4-0x8017130C (packet D0542).
// The walks fill 12-byte cell points around a segment and test them with fn_8016FA34 (one cell, one direction).
// The natives pop their arguments with fn_8007E2C0 (long), fn_8007F238 (float), fn_8007E678 (vector*),
// fn_800817F0 (OBJ*), push results with fn_8007E434 (long) or fn_8007F080 (vector) and return pc + 4.
#include "LyN/lyn.h"

struct GRI {
    void* vptr;                      // 0x00
    unsigned long flags04;           // 0x04 (0x20 = added by the loader, 0x40 = start vector is inline)
    unsigned short n08;              // 0x08
    unsigned short id0A;             // 0x0A
    char pad0c[0x18 - 0x0C];
    void* owner18;                   // 0x18 (owner object, GRI_Owner)
    char pad1c[0x24 - 0x1C];
    unsigned long* f24;              // 0x24 (one long per unit cell)
    void** f28;                      // 0x28 (one pointer per unit cell)
    unsigned char* f2c;              // 0x2C (cell byte stream)
    unsigned char* f30;              // 0x30 (cell flag bytes)
    unsigned short width;            // 0x34
    unsigned short length;           // 0x36
    float curPosX;                   // 0x38
    float curPosY;                   // 0x3C
    float cellSize;                  // 0x40
    char* entries;                   // 0x44 (12-byte records)
    MTH_tt_Vector3 start48;          // 0x48
    MTH_tt_Vector3* startPos;        // 0x54
    unsigned short unitX;            // 0x58
    unsigned short unitY;            // 0x5A
    unsigned short offX;             // 0x5C
    unsigned short offY;             // 0x5E
    unsigned char scaleX;            // 0x60
    unsigned char scaleY;            // 0x61
    unsigned char b62;               // 0x62
};

// Owner object reached through GRI::owner18.
struct GRI_Owner {
    char* base;                      // 0x00
    char pad04[0x18 - 0x04];
    unsigned long flags18;           // 0x18
};

// Loader record handed to fn_8017084C by the resource manager.
struct GRI_Load {
    char pad0[4];
    long unk4;                       // 0x04
    long unk8;                       // 0x08 (grid id)
};

extern char* lbl_8054DD84;                                     // universe (ViD: count at +0x10, table at +0x18)
extern long lbl_8054DD80;                                      // loader manager handle
extern char lbl_804A807C[0x480];                               // engine heap

extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" long fn_8007E2C0();                                 // pop long
extern "C" float fn_8007F238();                                // pop float
extern "C" MTH_tt_Vector3* fn_8007E678();                      // pop vector*
extern "C" void* fn_800817F0();                                // pop OBJ*
extern "C" void fn_8007E434(long);                             // push long
extern "C" void fn_8007F080(MTH_tt_Vector3*);                  // push vector
extern "C" void fn_800312A4(unsigned long, void**, void*, unsigned long, unsigned long);
extern "C" void fn_801109FC(void*, long, long);
extern "C" void* fn_800404E8(char* heap, void* p, long size);  // heap realloc
extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" MTH_tt_Vector3* pt_GetTranslation__3OBJFUl(void* obj, unsigned long flag);
extern "C" unsigned long u32_ModifierFindByType__3ViDFP8TOOarrayUsUl(void* vid, void* arr, unsigned short type,
                                                                      unsigned long start);
extern "C" long fn_8016C154(MTH_tt_Vector3* p);
extern "C" long fn_8016B05C(GRI* g, MTH_tt_Vector3* p, unsigned long* ix, unsigned long* iy);
extern "C" long fn_8016B1F4(GRI* g, MTH_tt_Vector3* p);
extern "C" long fn_8016FA34(GRI* g, MTH_tt_Vector3* p, signed char dir);
extern "C" long fn_8016FEA4(GRI* g, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long dir, long c, MTH_tt_Vector3* buf);
extern "C" long fn_80170088(GRI* g, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long dir, MTH_tt_Vector3* buf);
extern "C" long fn_8016D3E4(OBJ* o, long ia, long ib, float fa, float fb, MTH_tt_Vector3* a, MTH_tt_Vector3* b,
                            MTH_tt_Vector3* v1, signed char c1, long c2, long c3, long c4, long c5);
extern "C" long fn_8016E680(GRI* g1, GRI* g2, MTH_tt_Vector3* pts, long n, long c);
extern "C" long fn_8016FADC(GRI* g, MTH_tt_Vector3* p);
extern "C" void fn_8016F994(GRI* g, MTH_tt_Vector3* p, signed char c);
extern "C" void fn_8016E7A0(GRI* g, unsigned long ix, unsigned long iy);
extern "C" unsigned long fn_8016B758(GRI* g);
extern "C" GRI* fn_8016F3C0(long id, long flag);
extern "C" long fn_8003101C(long loader, void* src, unsigned long* out, long a, long b, long c);
extern "C" long fn_801216E8(void* node, long h);
extern "C" void fn_801217E8(void* node, long h);
extern "C" void fn_8002CE84(MTH_tt_Vector3* dst, void* cur, long a, long b);
extern "C" float fn_8002CE54(void* cur, long a, long b);
extern "C" unsigned short fn_8002CC1C(void* cur, long a, long b);
extern "C" long fn_8002CCDC(void* cur, long a, long b, long c);
extern "C" unsigned char fn_8002C964(void* cur, long a, long b);
extern "C" void fn_8002D720(void* dst, void* cur, long n, long a, long b);

// Cell-point message strings (grid lookup failures)
#define GRI_WAR_START "[GRI]WAR0005: No GRID found on starting position \n"
#define GRI_WAR_DEST  "[GRI]WAR0004: No GRID found on destination position \n"
#define GRI_ERR_POS   "[GRI]ERR0008: No GRID found on specified position \n"
#define GRI_ERR_OBJ   "[GRI]ERR0007: No GRID found on object's position \n"

// ---- 0x801704C4: fills the cells of a segment (up to 20), tests each with fn_8016FA34 in direction dir,
//      then the opposite direction for the cells already passed; returns 1 when every cell passed
// NONMATCHING: 98.6% loop counter and negated direction take the other registers (logic verified)
extern "C" long fn_801704C4(GRI* g, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long dir, long c) {
    MTH_tt_Vector3 buf[20];
    long k;
    long n = fn_8016FEA4(g, a, b, dir, c, buf);
    k = 0;
    while (k < n) {
        if (fn_8016FA34(g, &buf[k], (signed char)dir) == 0) {
            break;
        }
        k++;
    }
    if (k != n) {
        long j;
        for (j = 0; j < k; j++) {
            fn_8016FA34(g, &buf[j], (signed char)-dir);
        }
        return 0;
    }
    return 1;
}

// ---- 0x8017057C: same walk as fn_801704C4 with the segment cells from fn_80170088
// NONMATCHING: 98.6% loop counter and negated direction take the other registers (logic verified)
extern "C" long fn_8017057C(GRI* g, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long dir) {
    MTH_tt_Vector3 buf[20];
    long n = fn_80170088(g, a, b, dir, buf);
    long k = 0;
    while (k < n) {
        if (fn_8016FA34(g, &buf[k], (signed char)dir) == 0) {
            break;
        }
        k++;
    }
    if (k != n) {
        for (long j = 0; j < k; j++) {
            fn_8016FA34(g, &buf[j], (signed char)-dir);
        }
        return 0;
    }
    return 1;
}

// ---- 0x80170634: every cell of the rectangle spanned by a and b (at most 200 cells), tested with fn_8016FA34
// NONMATCHING: 73.1% corner floats marked volatile to force the stack spills of the target (reloads and frame differ); logic verified
extern "C" long fn_80170634(GRI* g, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long dir) {
    MTH_tt_Vector3 ent[200];
    unsigned long ix0 = 0;
    unsigned long iy0 = 0;
    unsigned long ix1 = 0;
    unsigned long iy1 = 0;
    unsigned long n = 0;
    unsigned long k = 0;
    unsigned long j = 0;
    volatile float minX;
    volatile float maxX;
    volatile float minY;
    volatile float maxY;
    float x;
    float y;

    fn_8016B05C(g, a, &ix0, &iy0);
    minX = (float)ix0 + g->startPos->x;
    minY = (float)iy0 + g->startPos->y;
    fn_8016B05C(g, b, &ix1, &iy1);
    maxX = (float)ix1 + g->startPos->x;
    maxY = (float)iy1 + g->startPos->y;

    if (minX > maxX) {
        float t = minX;
        minX = maxX;
        maxX = t;
    }
    if (minY > maxY) {
        float t = minY;
        minY = maxY;
        maxY = t;
    }

    for (x = minX; x <= maxX; x += g->cellSize) {
        for (y = minY; y <= maxY; y += g->cellSize) {
            ent[n].x = x;
            ent[n].y = y;
            ent[n].z = a->z;
            n++;
            if (n == 200) {
                return 0;
            }
        }
    }

    while (k < n) {
        if (fn_8016FA34(g, &ent[k], (signed char)dir) == 0) {
            break;
        }
        k++;
    }
    if (k == n) {
        return 1;
    }
    dir = -dir;
    for (j = 0; j < k; j++) {
        fn_8016FA34(g, &ent[j], (signed char)dir);
    }
    return 0;
}

// ---- 0x8017084C: grid loader callback (read from the stream into a new GRI; m2c-derived, NONMATCHING)
// NONMATCHING: 94.5% register allocation and one extra instruction in the record setup (logic verified)
extern "C" void* fn_8017084C(void* arg0) {
    GRI_Load* ld = (GRI_Load*)arg0;
    unsigned long spC = 0;
    GRI* g = fn_8016F3C0(ld->unk8, 0);
    if (fn_8003101C(lbl_8054DD80, ld, &spC, 0, 0, -1) == 0) {
        return 0;
    }
    long st = fn_801216E8(g, ld->unk4);
    if (st == 0) {
        if (g != 0) {
            void (*vf)(GRI*, long) = *(void (**)(GRI*, long))((char*)g->vptr + 8);
            vf(g, 1);
        }
        return 0;
    }
    fn_8002CE84(&g->start48, &st, 2, 0);
    g->curPosX = fn_8002CE54(&st, 2, 0);
    g->curPosY = fn_8002CE54(&st, 2, 0);
    g->cellSize = fn_8002CE54(&st, 2, 0);
    g->unitX = fn_8002CC1C(&st, 2, 0);
    g->unitY = fn_8002CC1C(&st, 2, 0);
    g->width = fn_8002CC1C(&st, 2, 0);
    g->length = fn_8002CC1C(&st, 2, 0);
    g->offX = fn_8002CC1C(&st, 2, 0);
    g->offY = fn_8002CC1C(&st, 2, 0);
    g->scaleX = fn_8002C964(&st, 2, 0);
    g->scaleY = fn_8002C964(&st, 2, 0);
    if (g->n08 >= 1) {
        g->b62 = fn_8002C964(&st, 2, 0);
        if ((g->b62 & 1) == 0) {
            g->flags04 |= 0x20;
        }
    }
    long bytes = g->unitX * g->unitY * 4;
    g->f24 = (unsigned long*)fn_800404E8(lbl_804A807C, g->f24, bytes);
    g->f28 = (void**)fn_800404E8(lbl_804A807C, g->f28, bytes);
    memset(g->f28, 0, bytes);
    unsigned long cells = g->unitX * g->unitY;
    for (unsigned long i = 0; i < cells; i++) {
        g->f24[i] = fn_8002CCDC(&st, 2, 0, 0);
    }
    long nb = fn_8002CCDC(&st, 2, 0, 0);
    if (nb == 0) {
        g->f2c = (unsigned char*)fn_800404E8(lbl_804A807C, g->f2c, 4);
        *g->f2c = 0;
    } else {
        g->f2c = (unsigned char*)fn_800404E8(lbl_804A807C, g->f2c, nb);
        fn_8002D720(g->f2c, &st, nb, 2, 0);
    }
    g->f30 = (unsigned char*)fn_800404E8(lbl_804A807C, g->f30, fn_8016B758(g));
    long sz = fn_8016B758(g) * 0xC;
    g->entries = (char*)fn_800404E8(lbl_804A807C, g->entries, sz);
    memset(g->entries, 0, sz);
    fn_801217E8(g, ld->unk4);
    return g;
}

// ---- 0x80170B88: queues the grid load of a resource through fn_8017084C
extern "C" long fn_80170B88(void* unused, unsigned long ctx, unsigned long id, void** slot) {
    fn_800312A4(id, slot, (void*)fn_8017084C, ctx, 0);
    return 1;
}

// ---- 0x80170BC8: points the grid start vector at the inline vector or at the owner's translation
extern "C" void fn_80170BC8(GRI* o) {
    if (o->flags04 & 0x40) {
        o->startPos = &o->start48;
    } else {
        GRI_Owner* ow = (GRI_Owner*)o->owner18;
        if (ow->flags18 & 0x08000000) {
            fn_801109FC(ow, 1, 1);
        }
        o->startPos = (MTH_tt_Vector3*)(ow->base + 0x80);
    }
}

// ---- 0x80170C3C: size of a grid record
extern "C" long fn_80170C3C() {
    return 0x10;
}

// ---- 0x80170C44: short way between two points through the grids (warns when a point is outside every grid)
long GRID_ShortWay_C(
    OBJ* o, MTH_tt_Vector3* v1, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c1, long c2, float fa, long c3,
    long c4, float fb, long c5) {
    long ia = fn_8016C154(a);
    long ib = fn_8016C154(b);
    if (ia == 0) {
        fn_8006D598(GRI_WAR_START);
        return 0;
    }
    if (ib == 0) {
        fn_8006D598(GRI_WAR_DEST);
        return 0;
    }
    return fn_8016D3E4(o, ia, ib, fa, fb, a, b, v1, (signed char)c1, c2, c3, c4, c5);
}

// ---- 0x80170D30: native, pops the ShortWay arguments and pushes its result
extern "C" char* fn_80170D30(char* self) {
    OBJ* o;
    MTH_tt_Vector3* v1;
    MTH_tt_Vector3* v2;
    MTH_tt_Vector3* v3;
    long c1;
    long c2;
    long c3;
    long c4;
    long c5;
    float fa;
    float fb;
    o = (OBJ*)fn_800817F0();
    c5 = fn_8007E2C0();
    fb = fn_8007F238();
    c4 = fn_8007E2C0();
    c3 = fn_8007E2C0();
    fa = fn_8007F238();
    c2 = fn_8007E2C0();
    c1 = fn_8007E2C0();
    v3 = fn_8007E678();
    v2 = fn_8007E678();
    v1 = fn_8007E678();
    fn_8007E434(GRID_ShortWay_C(
        o, v1, v2, v3, c1, c2, fa, c3, c4, fb, c5));
    return self + 4;
}

// ---- 0x80170DF4: smooth way over the cells of a point list (first and last point must be inside a grid)
long GRID_SmoothWay_C(MTH_tt_Vector3* a, long b, long c) {
    long ia = fn_8016C154(a);
    long ib = fn_8016C154(a + (b - 1));
    if (ia == 0) {
        fn_8006D598(GRI_WAR_START);
        return 0;
    }
    if (ib == 0) {
        fn_8006D598(GRI_WAR_DEST);
        return 0;
    }
    return fn_8016E680((GRI*)ib, (GRI*)ia, a, b, c);
}

// ---- 0x80170E90: native, pops the SmoothWay arguments and pushes its result
// NONMATCHING: 99.0% argument pop order register use (logic verified)
extern "C" char* fn_80170E90(char* self) {
    long c = fn_8007E2C0();
    long b = fn_8007E2C0();
    MTH_tt_Vector3* v = fn_8007E678();
    fn_8007E434(GRID_SmoothWay_C(v, b, c));
    return self + 4;
}

// ---- 0x80170EE0: offset of a position from the object's translation, clamped to maxLen, normalised,
//      then moved back to the object's translation and kept only when a grid contains it
// NONMATCHING: 91.7% paired-single vector ops and the frsqrte Newton step follow CAM_800B4938 (GZone_DirNormalize);
//      register binding of the operands differs (logic verified)
extern "C" void fn_80170EE0(OBJ* o, MTH_tt_Vector3* p, float maxLen, MTH_tt_Vector3* out) {
    long g = fn_8016C154(p);
    if (g == 0) {
        fn_8006D598(GRI_ERR_OBJ);
        return;
    }
    MTH_tt_Vector3* t = pt_GetTranslation__3OBJFUl(o, 1);
    {
        register MTH_tt_Vector3* _p = p;
        register MTH_tt_Vector3* _t = t;
        register MTH_tt_Vector3* _o = out;
        asm {
            psq_l f1, 0(_p), 0, 0
            psq_l f0, 0(_t), 0, 0
            ps_sub f0, f1, f0
            psq_st f0, 0(_o), 0, 0
            psq_l f0, 8(_t), 1, 0
            psq_l f1, 8(_p), 1, 0
            ps_sub f0, f1, f0
            psq_st f0, 8(_o), 1, 0
        }
    }
    float mag = PSVECMag(out);
    if (mag == 0.0f) {
        return;
    }
    if (mag < maxLen) {
        maxLen = mag;
    }
    if (maxLen == 0.0f) {
        maxLen = 1.0f;
    }
    {
        register MTH_tt_Vector3* _o = out;
        register float sq;
        asm {
            psq_l f1, 0(_o), 0, 0
            ps_mul f1, f1, f1
            lfs f2, 8(_o)
            ps_madd f2, f2, f2, f1
            ps_sum0 sq, f2, f1, f1
        }
        if (0.0f != sq) {
            register float r;
            register float c05 = 0.5f;
            register float c3 = 3.0f;
            register float s;
            asm {
                frsqrte r, sq
                fmuls f2, r, r
                fmuls f1, r, c05
                fnmsubs f2, f2, sq, c3
                fmuls s, f2, f1
            }
            fn_80015FD4(out, out, s);
        } else {
            out->z = 0.0f;
            out->y = 0.0f;
            out->x = 0.0f;
        }
    }
    fn_80015FD4(out, out, maxLen);
    t = pt_GetTranslation__3OBJFUl(o, 1);
    {
        register MTH_tt_Vector3* _o = out;
        register MTH_tt_Vector3* _t = t;
        asm {
            psq_l f2, 0(_o), 0, 0
            psq_l f0, 0(_t), 0, 0
            ps_add f0, f2, f0
            psq_st f0, 0(_o), 0, 0
            psq_l f1, 8(_o), 1, 0
            psq_l f0, 8(_t), 1, 0
            ps_add f0, f1, f0
            psq_st f0, 8(_o), 1, 0
        }
    }
    if (fn_8016B1F4((GRI*)g, out) == 0) {
        out->z = 0.0f;
        out->y = 0.0f;
        out->x = 0.0f;
    }
}

// ---- 0x80171084: native, pops object, point and max length; pushes the offset vector
extern "C" char* fn_80171084(char* self) {
    OBJ* o = (OBJ*)fn_800817F0();
    MTH_tt_Vector3* p = fn_8007E678();
    float f = fn_8007F238();
    MTH_tt_Vector3 out;
    fn_80170EE0(o, p, f, &out);
    fn_8007F080(&out);
    return self + 4;
}

// ---- 0x801710DC: marks the grids of every universe entry that contain the point (fn_8016E7A0 per cell)
// NONMATCHING: 90.2% loop and branch layout differ by a few instructions (logic verified)
extern "C" void fn_801710DC(MTH_tt_Vector3* p) {
    unsigned long i = 0;
    while (i < *(unsigned long*)(lbl_8054DD84 + 0x10)) {
        char* ent = *(char**)(lbl_8054DD84 + 0x18 + 4 * i);
        if (ent != 0) {
            unsigned long idx = u32_ModifierFindByType__3ViDFP8TOOarrayUsUl(lbl_8054DD84, ent + 0x18, 0x2c, 0xFFFFFFFF);
            while (idx != 0xFFFFFFFF) {
                GRI* g = *(GRI**)(*(char**)(ent + 0x18) + idx * *(unsigned long*)(ent + 0x1c));
                if (g != 0) {
                    unsigned long ix = 0;
                    unsigned long iy = 0;
                    fn_8016B05C(g, p, &ix, &iy);
                    fn_8016E7A0(g, ix, iy);
                }
                idx = u32_ModifierFindByType__3ViDFP8TOOarrayUsUl(lbl_8054DD84, ent + 0x18, 0x2c, idx);
            }
        }
        i++;
    }
}

// ---- 0x801711B0: native, marks the grids around the popped point
extern "C" char* fn_801711B0(char* self) {
    fn_801710DC(fn_8007E678());
    return self + 4;
}

// ---- 0x801711E4: best grid of a point (the grid lookup itself)
GRI* GRID_GetBestGrid_C(MTH_tt_Vector3* p) {
    return (GRI*)fn_8016C154(p);
}

// ---- 0x801711E8: native, pushes the grid id of the popped point
extern "C" char* fn_801711E8(char* self) {
    fn_8007E434(fn_8016C154(fn_8007E678()));
    return self + 4;
}

// ---- 0x80171220: flags the cells of the grid under a point (fn_8016F994 with the flag byte)
extern "C" void fn_80171220(MTH_tt_Vector3* p, long c) {
    long g = fn_8016C154(p);
    if (g == 0) {
        fn_8006D598(GRI_ERR_POS);
    } else {
        fn_8016F994((GRI*)g, p, (signed char)c);
    }
}

// ---- 0x80171278: native, pops the point and the flag, pushes nothing
extern "C" char* fn_80171278(char* self) {
    long c = fn_8007E2C0();
    MTH_tt_Vector3* p = fn_8007E678();
    fn_80171220(p, c);
    return self + 4;
}

// ---- 0x801712B8: capacity of the grid under a point
long GRID_CapaGet_C(MTH_tt_Vector3* p) {
    long g = fn_8016C154(p);
    if (g == 0) {
        fn_8006D598(GRI_ERR_POS);
        return 0;
    }
    return fn_8016FADC((GRI*)g, p);
}

// ---- 0x8017130C: native, pops the point and pushes the grid capacity
extern "C" char* fn_8017130C(char* self) {
    fn_8007E434(GRID_CapaGet_C(fn_8007E678()));
    return self + 4;
}
