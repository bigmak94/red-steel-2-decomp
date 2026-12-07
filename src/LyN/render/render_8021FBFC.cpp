// K3D object render buffers and vertex-weight solver (packet D0156), 0x8021FBFC-0x80221D30.
// RdrObj ("self", K3D object): +0x00 u16* row table (u32 per row), +0x04 vec2 float array, +0x08 u32 node table
// (parent << 16 | payload, root = high half 0xFFFF), +0x0C/+0x10 u32 counts, +0x20 context (+0x48 / +0x50 cfg),
// +0x34 u32 table, +0x44 source (RdrSrc), +0x48 aux (RdrAux), +0x4C RdrEnt*[], +0x50 RdrRec[] (12 bytes: ptr, count,
// cap), +0x54 records in use, +0x58 record capacity, +0x5C/+0x70 sub-objects, +0x84 RdrCfg, +0xB4/+0xB8 ints,
// +0x16C/+0x170 buffers, +0x174 RdrSub[] (0x24 each), +0x178 second RdrObj (the node tables).
// RdrEnt (0x60 bytes): +0x00 flags (0x08 skip, 0x40, 0x04, 0x10, 0x20 ...), +0x08/+0x18/+0x28 heap pointers,
// +0x34 u16* row (3 indices), +0x58 u16[3].
// RdrSolve (solver scratch): v0 (+0x00), v1 (+0x14), v2 (+0x28, u16 list of pending vertices), +0x3C/+0x40 float
// cost buffers (A, tie-break B), +0x44 selected v2 index (-1 = none).
#include "LyN/lyn.h"

struct MTH_tt_Vector2 { float x, y; };

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern void* lbl_8054E178;                       // K3D renderer root
extern float lbl_8054F060;                       // 0.0f
extern float lbl_8054F078;                       // 1.0f
extern float lbl_8054F07C;                       // 2.0f
extern float lbl_8054F080;                       // -1.0f
extern float lbl_8054F158;                       // large sentinel float
extern float lbl_8054F188;                       // 0.25f
extern float lbl_8054F27C;                       // 0.02f
extern float lbl_8054F34C;                       // pi
extern float lbl_8054F360;                       // 1/1024: s16 -> float scale for vec2 data
extern float lbl_8054FE2C;                       // 1/64: s8 -> float scale for packed normals
extern unsigned char lbl_8054FE28[4];            // triangle edge table A
extern unsigned char lbl_8054FE24[4];            // triangle edge table B

extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_802A5A10(void* p);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void fn_80025028(void* v);
extern "C" void fn_80025094(void* v, unsigned long elem, unsigned long cap, unsigned long zero);
extern "C" void fn_80025120(void* v);
extern "C" void fn_80025044(void* v, long flags);
extern "C" unsigned long fn_80025230(void* v, const void* item);
extern "C" void fn_80025548(void* v, unsigned long idx);   // remove element idx (last one moved in)
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void fn_80017540(void* v, float x, float y, float z);
extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);
extern "C" void fn_8003BBF0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* c);
extern "C" void fn_8021F018(MTH_tt_Vector3* v, const void* n);
extern "C" float fn_80038438(float f);
extern "C" float fn_8003834C(float f);
extern "C" double fn_802B8440(double x);
extern "C" float fn_80221908(const float* v);
extern "C" float f32_Sqrt__Ff(float x);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" float MTH_f32_Vec3Cos__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void MTH_Vec3AddEqual__FP14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void MTH_Vec2NormalizeEqual__FP14MTH_tt_Vector2(MTH_tt_Vector2* v);
extern "C" void MTH_Vec2Add__FP14MTH_tt_Vector2PC14MTH_tt_Vector2PC14MTH_tt_Vector2(MTH_tt_Vector2* d, const MTH_tt_Vector2* a, const MTH_tt_Vector2* b);
extern "C" float MTH_f32_Vec3Angle__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* c);
extern "C" void MTH_Matrix44InvertReal__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* s);
extern "C" void MTH_Matrix44RealMul__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44PC15MTH_tt_Matrix44(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);

extern "C" void fn_8021F5F0(void* sub, void* arg);
extern "C" long fn_8021DE18(void* self);
extern "C" long fn_8021FBD0(void* self, void* src);
extern "C" void fn_8021E3C0(void* self);
extern "C" void fn_8021E8E4(void* self);
extern "C" void fn_802966F8(void* root);
extern "C" void fn_8021FAF0(void* sub);
extern "C" void fn_80223428(void* self, void* p);
extern "C" void fn_802239AC(void* self);
extern "C" void fn_80223EBC(void* self, void* b);
extern "C" void fn_80223B54(void* self, float* a, void* e, float* v, float* w);
extern "C" void fn_80223FB8(void* self, void* e, void* b, float* a);
extern "C" void fn_80221E84(void* self, void* t, void* e, float* w);
extern "C" void fn_8022271C(void* self, void* e);
extern "C" void fn_802232B4(void* self, void* e);
extern "C" void fn_80222330(void* self, void* t, unsigned long v, float* w);
extern "C" void fn_8021EFB0(float* out, const float* px, const float* py, const float* m);

// ---- layouts ----------------------------------------------------------------------------------------------------
struct RdrObj;
struct RdrSolve;
struct RdrEnt;
struct RdrSub;

struct RdrSrcEl { unsigned long count; char pad04[0x08 - 0x04]; unsigned long base; char pad0C[0x18 - 0x0C]; };

// source record (the object at +0x44 of RdrObj)
struct RdrSrc {
    char pad00[0x20];
    unsigned long n20;                           // bit 0x800: packed s8 normals instead of vec3
    unsigned long n24;
    MTH_tt_Vector3* pos28;                       // vec3 positions
    char pad2C[0x34 - 0x2C];
    void* p34;                                   // vec3 array, or 3 s8 per entry when n20 & 0x800
    char pad38[0x4C - 0x38];
    unsigned long n4C;
    short* p50;                                  // pairs of s16 (x, y)
    char pad54[0x5C - 0x54];
    unsigned long n5C;
    RdrSrcEl* p60;
};

// auxiliary record (the object at +0x48 of RdrObj; the B argument of 0x8022027C)
struct RdrAuxPt { char pad00[0x10]; float f10; float f14; };
struct RdrAux {
    void* p00;
    char pad04[0x18 - 0x04];
    unsigned long n18;
    unsigned long n1C;
    float f20;
    float f24;
    char pad28[0x30 - 0x28];
    RdrAuxPt* p30;
    char pad34[0x4C - 0x34];
    unsigned long n4C;
};

// record in RdrObj +0x50 (12 bytes)
struct RdrRec { void* ptr; unsigned long count; unsigned long cap; };

// 0x60-byte entry of RdrRec.ptr
struct RdrEnt {
    unsigned char b00; char p01[0x08 - 0x01]; void* p08; char p0C[0x10 - 0x0C];
    unsigned char b10; char p11[0x18 - 0x11]; void* p18; char p1C[0x20 - 0x1C];
    unsigned char b20; char p21[0x28 - 0x21]; void* p28; char p2C[0x30 - 0x2C];
    unsigned char b30; char p31[0x34 - 0x31]; unsigned short* p34;
    char p38[0x58 - 0x38];
    unsigned short u58[3];
    char p5E[0x60 - 0x5E];
};

// 0x24-byte sub-entry of the RdrObj +0x174 table
struct RdrSub {
    float f00, f04, f08;                         // position (vec3)
    float f0C, f10, f14;                         // packed normal / direction
    float f18;                                   // weight
    unsigned short s1C;                          // row index
    unsigned short pad1E;
    unsigned long u20;                           // valid flag
};

// vector list (base, element stride, capacity, count)
struct RdrVec { unsigned char* base; unsigned long stride; unsigned long cap; unsigned long count; };

// RdrSolve: solver scratch of 0x8022027C; v2 at +0x28, buffers at +0x3C / +0x40
struct RdrSolve {
    RdrVec v0;
    char p10[0x14 - 0x10];
    RdrVec v1;
    char p24[0x28 - 0x24];
    RdrVec v2;
    char p38[0x3C - 0x38];
    float* bufA;
    float* bufB;
    unsigned long sel;                           // index of the selected v2 element (-1 = none)
};

// RdrCfg (object at +0x84): flags word at src+0x04 (bits 31/30 set, 24 clear = valid; bit 27 -> n18), record at
// src+0x48 (u16 +0x08/+0x0A, u8 +0x10 == 0x11)
struct RdrCfg { void* p00; void* p04; char pad08[0x0E - 0x08]; unsigned short s0E; unsigned short s10; char pad12[0x14 - 0x12]; unsigned long n14; unsigned long n18; };
struct RdrCfgRef { char pad00[0x08]; unsigned short u08; unsigned short u0A; char pad0C[0x10 - 0x0C]; unsigned char b10; };
// flags word at +0x04 (first field = MSB)
struct RdrCfgFlags {
    unsigned long b31 : 1;
    unsigned long b30 : 1;
    unsigned long b29_28 : 2;
    unsigned long b27 : 1;                       // copied to RdrCfg.n18
    unsigned long b26_25 : 2;
    unsigned long b24 : 1;                       // set: no cfg
    unsigned long rest : 24;
};
struct RdrCfgSrc { char pad00[0x04]; RdrCfgFlags flags; char pad08[0x48 - 0x08]; RdrCfgRef* p48; };

struct RdrObj {
    void* p00; void* p04; void* p08; unsigned long n0C; unsigned long n10;
    char p14[0x20 - 0x14];
    void* p20;
    char p24[0x34 - 0x24];
    unsigned long* p34;
    char p38[0x44 - 0x38];
    RdrSrc* src44;
    RdrAux* p48;
    RdrEnt** p4C;
    RdrRec* p50;
    unsigned long n54;
    unsigned long n58;
    char p5C[0x70 - 0x5C];
    char p70[0x84 - 0x70];
    RdrCfg p84;
    char pA0[0xB4 - 0xA0];
    unsigned long nB4;
    unsigned long nB8;
    char pBC[0x16C - 0xBC];
    void* p16C;
    void* p170;
    RdrSub* p174;
    RdrObj* p178;
};

extern "C" void* fn_8021FF4C(RdrObj* self, RdrSrc* src);
extern "C" void fn_802201A0(RdrObj* self);
extern "C" void fn_802206C8(RdrCfg* self, RdrCfgSrc* src);
extern "C" RdrEnt* fn_80220754(RdrObj* self, unsigned long* arg);
extern "C" void* fn_802208A0(void* self, short flags);
extern "C" void fn_80220940(RdrObj* self, unsigned short* ids);
extern "C" unsigned long fn_802209E0(RdrObj* self, unsigned long n, unsigned long acc);
extern "C" unsigned char fn_80220A8C(RdrObj* self, RdrEnt* e, unsigned long key);
extern "C" RdrEnt* fn_80220BF4(RdrObj* self, unsigned long* idx);
extern "C" RdrEnt* fn_80220DD8(RdrObj* self, RdrEnt* e, unsigned long i, unsigned long v);
extern "C" void fn_80221918(RdrObj* self, unsigned short key, float* in);
extern "C" void fn_802215C4(RdrObj* self, unsigned short key, const float* in);
extern "C" float fn_80221528(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" unsigned char fn_80221580(RdrObj* self, RdrEnt* e, unsigned long key1, unsigned long key2);

#define RDR_SUB(k) ((RdrSub*)((char*)self->p174 + (k) * 0x24))
#define RDR_POS(k) (&self->src44->pos28[k])
// next node of the chain: high half of the node word, 0xFFFF ends the chain (breaks the enclosing loop)
#define RDR_STEP()                                                                         \
    {                                                                                      \
        unsigned long hi = (((unsigned long*)self->p178->p08)[nd] & 0xFFFF0000) >> 16;     \
        if (hi == 0xFFFF) break;                                                           \
        nd = hi;                                                                           \
        cur = (unsigned short)((unsigned long*)self->p178->p08)[nd];                       \
    }
inline float RdrDist(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    MTH_tt_Vector3 t;
    fn_80010CE0(&t, a, b);
    return PSVECMag(&t);
}

// ---- 0x8021FBFC: allocate the buffers of an object --------------------------------------------------------------
extern "C" void fn_8021FBFC(RdrObj* self) {
    RdrSrc* src = self->src44;
    unsigned long n = src->n4C;
    self->p16C = fn_800400DC(lbl_804A807C, n * 4, 1);
    memset(self->p16C, 0, n * 4);

    self->p174 = (RdrSub*)fn_800400DC(lbl_804A807C, self->p178->n10 * 0x6C, 1);
    float init = lbl_8054F158;
    for (unsigned long i = 0; i < self->p178->n10; i++) {
        for (unsigned char j = 0; j < 3; j++) {
            self->p174[i * 3 + j].s1C = ((unsigned short*)((void**)self->p178->p00)[i])[j];
            self->p174[i * 3 + j].f18 = init;
            self->p174[i * 3 + j].u20 = 0;
        }
    }

    unsigned long sz = self->p178->n10 * 0x18;
    self->p170 = fn_800400DC(lbl_804A807C, sz, 1);
    memset(self->p170, 0, sz);
    sz = self->p178->n10 * 4;
    self->p4C = (RdrEnt**)fn_800400DC(lbl_804A807C, sz, 1);
    memset(self->p4C, 0, sz);

    self->p50 = (RdrRec*)fn_8001CBD8(lbl_804A807C, 0x180);
    self->p50->ptr = fn_800400DC(lbl_804A807C, 0x3000, 1);
    memset(self->p50->ptr, 0, 0x3000);
    self->p50->cap = 0x80;
    self->p50->count = 0;
    self->n58 = 0x20;
    self->n54 = 1;
}

// ---- 0x8021FDBC: release the buffers of an object -----------------------------------------------------------------
extern "C" void fn_8021FDBC(RdrObj* self) {
    for (unsigned long j = 0; j < self->src44->n4C; j++) {
        if (((void**)self->p16C)[j]) fn_800403C4(lbl_804A807C, ((void**)self->p16C)[j]);
    }
    fn_800403C4(lbl_804A807C, self->p16C);
    self->p16C = 0;
    fn_800403C4(lbl_804A807C, self->p170);
    self->p170 = 0;
    fn_800403C4(lbl_804A807C, self->p174);
    self->p174 = 0;
    fn_800403C4(lbl_804A807C, self->p4C);
    self->p4C = 0;

    for (unsigned long j = 0; j < self->n54; j++) {
        if (self->nB8 == 0) {
            for (unsigned long k = 0; k < self->p50[j].count; k++) {
                if (((RdrEnt*)((char*)self->p50[j].ptr + k * 0x60))->p08)
                    fn_800403C4(lbl_804A807C, ((RdrEnt*)((char*)self->p50[j].ptr + k * 0x60))->p08);
                if (((RdrEnt*)((char*)self->p50[j].ptr + k * 0x60))->p28)
                    fn_800403C4(lbl_804A807C, ((RdrEnt*)((char*)self->p50[j].ptr + k * 0x60))->p28);
                if (((RdrEnt*)((char*)self->p50[j].ptr + k * 0x60))->p18)
                    fn_800403C4(lbl_804A807C, ((RdrEnt*)((char*)self->p50[j].ptr + k * 0x60))->p18);
            }
        }
        fn_800403C4(lbl_804A807C, self->p50[j].ptr);
    }
    fn_800403C4(lbl_804A807C, self->p50);
    self->p50 = 0;
    self->n54 = 0;
    self->n58 = 0;
}

// ---- 0x8021FF4C: build the index tables from a source record; returns the object -------------------------------
// NONMATCHING: 99.5% fmuls operand order of the s16 -> float scale (1/1024) and loop register choice; logic verified
extern "C" void* fn_8021FF4C(RdrObj* self, RdrSrc* src) {
    self->p00 = 0;
    self->p04 = 0;
    self->n0C = src->n24;
    self->n10 = 0;
    for (unsigned long k = 0; k < src->n5C; k++) {
        self->n10 += src->p60[k].count;
    }

    unsigned long size = self->n0C + self->n10 * 12;
    self->p08 = fn_800400DC(lbl_804A807C, size, 1);
    memset_generic(self->p08, -1, size);

    self->p04 = fn_800400DC(lbl_804A807C, src->n4C * 8, 1);
    for (unsigned long i = 0; i < src->n4C; i++) {
        float* out = (float*)((char*)self->p04 + i * 8);
        short* in = src->p50 + i * 2;
        out[0] = (float)in[0] * 0.0009765625f;
        out[1] = (float)in[1] * 0.0009765625f;
    }

    self->p00 = fn_800400DC(lbl_804A807C, self->n10 * 4, 1);
    unsigned long idx = 0;
    for (unsigned long i = 0; i < src->n5C; i++) {
        for (unsigned long j = 0; j < src->p60[i].count; j++) {
            ((unsigned long*)self->p00)[idx] = src->p60[i].base + j * 12;
            idx++;
        }
    }

    fn_802201A0(self);
    return self;
}

// ---- 0x80220128: release an object's tables (flags > 0 also frees the object) -----------------------------------
extern "C" void* fn_80220128(RdrObj* self, short flags) {
    if (self) {
        fn_800403C4(lbl_804A807C, self->p04);
        fn_800403C4(lbl_804A807C, self->p08);
        fn_800403C4(lbl_804A807C, self->p00);
        if (flags > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 0x802201A0: union-find style node table: a node is (parent << 16 | payload), a root has high half 0xFFFF ----
// Slots 0..n0C-1 are the vertex heads; every triangle corner (row i, corner k) adds a node: a free vertex head takes
// (0xFFFF << 16 | i) directly, otherwise the end of the vertex chain is linked to a new node at `counter`.
#define RDR_P08 ((unsigned long*)self->p08)
extern "C" void fn_802201A0(RdrObj* self) {
    unsigned long j;
    unsigned long counter = self->n0C;
    for (unsigned long i = 0; i < self->n10; i++) {
        unsigned short* row = ((unsigned short**)self->p00)[i];
        for (unsigned char k = 0; k < 3; k++) {
            j = row[k];
            if (RDR_P08[j] == 0xFFFFFFFF) {
                RDR_P08[j] = i | 0xFFFF0000;
                continue;
            }
            while ((RDR_P08[j] & 0xFFFF0000) != 0xFFFF0000) j = (RDR_P08[j] & 0xFFFF0000) >> 16;
            RDR_P08[j] = RDR_P08[j] & 0xFFFF;
            RDR_P08[j] |= counter << 16;
            RDR_P08[counter] = i | 0xFFFF0000;
            counter++;
        }
    }
}

// ---- 0x8022027C: set up an object (solver scratch on the stack) from a source A and a record B -------------------
// Unfolds the mesh of A into the 2D frame of B: the first triangle (element n18 of group n1C) is placed, then the
// pending vertex with the lowest cost (bufA, ties broken by bufB) is solved while its cost stays below w31.
// NONMATCHING: 99.4% register order only (scratch pointer / selection-loop counter); logic verified
extern "C" void fn_8022027C(RdrObj* self, RdrSrc* a, RdrAux* b) {
    if (a->n5C == 0) return;
    self->src44 = a;
    self->p48 = b;
    fn_8021F5F0(self->p5C, *(void**)((char*)self->p20 + 0x48));
    fn_8021F5F0((char*)self + 0x70, b->p00);
    fn_802206C8(&self->p84, (RdrCfgSrc*)((char*)self->p20 + 0x50));
    self->nB4 = ((long)b->n4C != -1) ? self->p34[b->n4C] : 0;
    self->nB8 = fn_8021DE18(self);
    if (!fn_8021FBD0(self, a)) return;

    void* obj = fn_8001CBD8(lbl_804A807C, 0x14);
    if (obj) obj = fn_8021FF4C((RdrObj*)obj, a);
    self->p178 = (RdrObj*)obj;
    fn_8021FBFC(self);

    unsigned long L = fn_802209E0(self, b->n18, b->n1C);
    RdrEnt* e = fn_80220754(self, &L);
    unsigned long flag = 0;
    if (e && !(e->b00 & 0x40)) flag = 1;

    if (flag) {
        if (self->nB8 != 0) fn_8021E3C0(self);
        else fn_802966F8(lbl_8054E178);

        RdrSolve t;
        MTH_tt_Matrix44 M;
        float V[3];
        float wv[2];
        RdrSolve* ts = &t;
        unsigned long n3 = self->p178->n10 * 3;
        fn_80025028(&ts->v0);
        fn_80025028(&ts->v1);
        fn_80025028(&ts->v2);
        ts->sel = -1;
        fn_80025094(&ts->v1, 4, 0x32, 0);
        fn_80025094(&ts->v0, 4, 0x19, 0);
        fn_80025094(&ts->v2, 2, 0x32, 0);
        ts->bufA = (float*)fn_80040290(lbl_804A807C, n3 * 4);
        ts->bufB = (float*)fn_80040290(lbl_804A807C, n3 * 4);

        float x = b->p30->f10;
        float y = b->p30->f14;
        float w31 = 0.25f / (x * x) + 0.25f / (y * y);
        V[1] = b->f20;
        V[2] = b->f24;
        V[0] = (1.0f - b->f20) - b->f24;

        fn_802239AC(self);
        fn_80223EBC(self, b);
        fn_80223B54(self, (float*)&M, e, V, wv);
        fn_80220940(self, e->p34 + 3);
        fn_80223FB8(self, e, b, (float*)&M);
        fn_80221E84(self, ts, e, wv);
        fn_8022271C(self, e);
        if (*(unsigned short*)((char*)e + 0x24) != *(unsigned short*)((char*)e + 0x26)) {
            fn_802232B4(self, e);
            if (self->nB8 == 0 && (e->b00 & 0x04)) {
                RdrEnt* tmp = e;
                fn_80025230(&ts->v0, &tmp);
            }
        }

        // while (pending vertices && cheapest pending cost < w31): solve the cheapest one
        goto select;
    solve: {
            unsigned short vs = *(unsigned short*)(t.v2.base + t.sel * t.v2.stride);
            fn_80025548(&t.v2, t.sel);
            t.sel = -1;
            fn_80221918(self, vs, wv);
            fn_80222330(self, &t, vs, wv);
        }
    select:
        if (t.v2.count != 0) {
            t.sel = 0;
            float bB;
            float bA;
            bA = t.bufA[*(unsigned short*)t.v2.base];
            bB = t.bufB[*(unsigned short*)t.v2.base];
            for (unsigned long k = 1; k < t.v2.count; k++) {
                unsigned short vk = *(unsigned short*)(t.v2.base + k * t.v2.stride);
                if (t.bufA[vk] < bA || (bA == t.bufA[vk] && t.bufB[vk] < bB)) {
                    t.sel = k;
                    bA = t.bufA[vk];
                    bB = t.bufB[vk];
                }
            }
            if (bA < w31) goto solve;
        }

        if (self->nB8 != 0) {
            fn_8021E8E4(self);
        } else {
            for (unsigned long k = 0; k < t.v0.count; k++) {
                fn_80223428(self, *(void**)(t.v0.base + k * t.v0.stride));
            }
        }
        fn_802208A0(&t, -1);
    }
    fn_8021FDBC(self);
    fn_80220128(self->p178, 1);
    fn_8021FAF0(self->p5C);
}

// ---- 0x802206C8: copy the cfg flags and record of a source ----------------------------------------------------------
extern "C" void fn_802206C8(RdrCfg* self, RdrCfgSrc* src) {
    self->p04 = 0;
    self->n14 = 0;
    self->n18 = 0;
    if (!src->flags.b31) return;
    if (!src->flags.b30) return;
    if (src->flags.b24) return;
    RdrCfgRef* r = src->p48;
    if (!r) return;
    if (r->b10 != 0x11) return;
    self->p00 = r;
    self->n14 = 1;
    self->n18 = src->flags.b27;
    self->s0E = r->u08 - 1;
    self->s10 = r->u0A - 1;
}

// ---- 0x80220754: append an entry to the record list; returns the entry ----------------------------------------
// NONMATCHING: 94.6% record growth and entry init order; register allocation of the arg load
extern "C" RdrEnt* fn_80220754(RdrObj* self, unsigned long* arg) {
    RdrRec* rec = &self->p50[self->n54 - 1];
    if (rec->count == rec->cap) {
        unsigned long cnt = self->n54 + 1;
        self->n54 = cnt;
        if (cnt == self->n58) {
            self->n58 = self->n58 + 1;
            self->p50 = (RdrRec*)fn_800404E8(lbl_804A807C, self->p50, self->n58 * 12);
        }
        rec = &self->p50[self->n54 - 1];
        rec->ptr = fn_800400DC(lbl_804A807C, 0x3000, 1);
        memset(rec->ptr, 0, 0x3000);
        rec->cap = 0x80;
        rec->count = 0;
    }
    unsigned long cnt = rec->count;
    RdrEnt* e = (RdrEnt*)((char*)rec->ptr + cnt * 0x60);
    rec->count = cnt + 1;
    unsigned long v = arg[0];
    self->p4C[v] = e;
    e->p34 = ((unsigned short**)self->p178->p00)[v];
    e->b00 = 0x18;
    e->b10 = 2;
    e->b30 = 2;
    e->b20 = 2;
    e->u58[0] = (unsigned short)(v * 3);
    e->u58[1] = (unsigned short)(e->u58[0] + 1);
    e->u58[2] = (unsigned short)(e->u58[0] + 2);
    return e;
}

// ---- 0x802208A0: release a solver scratch (flag > 0 also frees it) -------------------------------------------------
extern "C" void* fn_802208A0(void* self, short flags) {
    if (self) {
        char* p = (char*)self;
        fn_80025120(p);
        fn_80025120(p + 0x14);
        fn_80025120(p + 0x28);
        fn_80040488(lbl_804A807C, *(void**)(p + 0x3C));
        fn_80040488(lbl_804A807C, *(void**)(p + 0x40));
        fn_80025044(p + 0x28, -1);
        fn_80025044(p + 0x14, -1);
        fn_80025044(p, -1);
        if (flags > 0) fn_802A5A10(p);
    }
    return self;
}

// ---- 0x80220940: fill the 2D frame of three vertices --------------------------------------------------------------
extern "C" void fn_80220940(RdrObj* self, unsigned short* ids) {
    for (unsigned char i = 0; i < 3; i++) {
        if (((void**)self->p16C)[ids[i]] == 0) {
            void* m = fn_8001CBD8(lbl_804A807C, 8);
            unsigned long k = ids[i];
            ((void**)self->p16C)[k] = m;
            float* base = (float*)((char*)self->p178->p04 + k * 8);
            fn_8021EFB0((float*)((void**)self->p16C)[k], base, base + 1, (const float*)((char*)self + 0xD4));
        }
    }
}

// ---- 0x802209E0: sum of the first n element counts of the source plus acc -----------------------------------------
extern "C" unsigned long fn_802209E0(RdrObj* self, unsigned long n, unsigned long acc) {
    for (unsigned long k = 0; k < n; k++) {
        acc += self->src44->p60[k].count;
    }
    return acc;
}

// ---- 0x80220A10: copy the matching u16 values of b into a ------------------------------------------------------------
extern "C" void fn_80220A10(RdrObj* self, RdrEnt* a, RdrEnt* b) {
    for (unsigned char i = 0; i < 3; i++) {
        unsigned char idx = fn_80220A8C(self, b, a->p34[i]);
        if (idx != 0xFF) a->u58[i] = b->u58[idx];
    }
}

// ---- 0x80220A8C: index of key in the row of e (0xFF if absent) ------------------------------------------------------
extern "C" unsigned char fn_80220A8C(RdrObj* self, RdrEnt* e, unsigned long key) {
    for (unsigned char i = 0; i < 3; i++) {
        if ((unsigned short)key == e->p34[i]) return i;
    }
    return 0xFF;
}

// ---- 0x80220AC4: walk the node chain of key and update the matching entries; then the owner's list ----------------
// Every entry of the chain that still maps row slot `row` to key gets val instead; key is then removed from the
// pending list (a->v2).
extern "C" void fn_80220AC4(RdrObj* self, RdrSolve* a, unsigned short key, unsigned short val) {
    unsigned short row = RDR_SUB(key)->s1C;
    int nd = row;
    unsigned long cur = (unsigned short)((unsigned long*)self->p178->p08)[nd];
    while ((unsigned short)cur != 0xFFFF) {
        unsigned long c = (unsigned short)cur;
        RdrEnt* e = fn_80220BF4(self, &c);
        unsigned char idx = fn_80220A8C(self, e, row);
        if (!(e->b00 & 0x08) && key == e->u58[idx]) e->u58[idx] = val;
        RDR_STEP();
    }
    for (unsigned long i = 0; i < a->v2.count; i++) {
        unsigned short* p = (unsigned short*)(a->v2.base + i * a->v2.stride);
        if (*p == key) {
            fn_80025548(&a->v2, i);
            break;
        }
    }
}

// ---- 0x80220BF4: entry for *idx (appended first when missing) ----------------------------------------------------------
extern "C" RdrEnt* fn_80220BF4(RdrObj* self, unsigned long* idx) {
    if (self->p4C[*idx] == 0) fn_80220754(self, idx);
    return self->p4C[*idx];
}

// ---- 0x80220C4C: update the edges of a solver entry -----------------------------------------------------------------------
// NONMATCHING: 99.1% register allocation of the loop indices and row pointers
extern "C" void fn_80220C4C(RdrObj* self, RdrSolve* a, RdrEnt* e) {
    unsigned char lb[2];
    for (unsigned char i = 0; i < 3; i++) {
        RdrSub* s0 = (RdrSub*)((char*)self->p174 + e->u58[i] * 0x24);
        if (s0->u20 != 0) continue;
        lb[0] = lbl_8054FE28[i];
        lb[1] = lbl_8054FE24[i];
        unsigned long rowKey = e->p34[i];
        for (unsigned char j = 0; j < 2; j++) {
            unsigned char lbj = lb[j];
            RdrEnt* r = fn_80220DD8(self, e, i, lbj);
            if (!r) continue;
            if (r->b00 & 0x08) continue;
            unsigned char k2 = fn_80220A8C(self, r, e->p34[lbj]);
            if (r->u58[k2] != e->u58[lbj]) continue;
            unsigned char k3 = fn_80220A8C(self, r, rowKey);
            unsigned short key6 = e->u58[i];
            RdrSub* s2 = (RdrSub*)((char*)self->p174 + key6 * 0x24);
            if (s2->u20 == 0) {
                fn_80220AC4(self, a, key6, r->u58[k3]);
            } else {
                RdrSub* s3 = (RdrSub*)((char*)self->p174 + r->u58[k3] * 0x24);
                if (s3->u20 == 0) fn_80220AC4(self, a, r->u58[k3], key6);
            }
        }
    }
}

// ---- 0x80220DD8: find an entry in the chain of row key e->p34[i] that holds key e->p34[v] ------------------------------
#define RDR_NODE(n) (((unsigned long*)self->p178->p08)[n])
// NONMATCHING: 99.2% register order only (key2 / loop counter / self / e); logic verified
extern "C" RdrEnt* fn_80220DD8(RdrObj* self, RdrEnt* e, unsigned long i, unsigned long v) {
    unsigned short key1 = e->p34[(unsigned char)i];
    unsigned short key2 = e->p34[(unsigned char)v];
    int nd = key1;
    unsigned long cur = (unsigned short)RDR_NODE(nd);
    while ((unsigned short)cur != 0xFFFF) {
        unsigned long c_ent = (unsigned short)cur;
        RdrEnt* ent = fn_80220BF4(self, &c_ent);
        if (ent && ent != e) {
            for (unsigned char k = 0; k < 3; k++) {
                if (key2 == ent->p34[k]) return ent;
            }
        }
        unsigned long hi = (RDR_NODE(nd) & 0xFFFF0000) >> 16;
        if (hi == 0xFFFF) break;
        nd = hi;
        cur = (unsigned short)RDR_NODE(nd);
    }
    return 0;
}

// ---- 0x80220EC4: load the normal of a sub-entry from the source (packed s8 or vec3) ---------------------------------
// NONMATCHING: 98.4% register order only (source / sub-entry pointers); logic verified
extern "C" void fn_80220EC4(RdrObj* self, unsigned long key) {
    RdrSrc* P = self->src44;
    if (P->n20 & 0x800) {
        RdrSub* s = (RdrSub*)((char*)self->p174 + (unsigned short)key * 0x24);
        signed char* d = (signed char*)P->p34 + s->s1C * 3;
        s->f0C = (float)d[0] / 64.0f;
        s->f10 = (float)d[1] / 64.0f;
        s->f14 = (float)d[2] / 64.0f;
    } else {
        RdrSub* s = (RdrSub*)((char*)self->p174 + (unsigned short)key * 0x24);
        *(MTH_tt_Vector3*)&s->f0C = ((MTH_tt_Vector3*)P->p34)[s->s1C];
    }
}

// ---- 0x80220FB8: weight of key from the distances to its neighbours --------------------------------------------------
// NONMATCHING: 99.0% register order only (row / entry / lb values / &lb); logic verified
extern "C" void fn_80220FB8(RdrObj* self, RdrSolve* a, unsigned short key) {
    float maxd = 0.0f;
    float minw = 3.40282205e+38f;
    unsigned short row = RDR_SUB(key)->s1C;
    int nd = row;
    unsigned long cur = (unsigned short)((unsigned long*)self->p178->p08)[nd];
    while ((unsigned short)cur != 0xFFFF) {
        unsigned long c = (unsigned short)cur;
        RdrEnt* ent = fn_80220BF4(self, &c);
        unsigned char idx = fn_80220A8C(self, ent, row);
        unsigned char lb[2];
        unsigned char l0 = lbl_8054FE28[idx];
        unsigned char l1 = lbl_8054FE24[idx];
        lb[0] = l0;
        lb[1] = l1;
        if (!(ent->b00 & 0x08) && key == ent->u58[idx]) {
            for (unsigned char j = 0; j < 2; j++) {
                unsigned char rr = lb[j];
                RdrSub* sj = RDR_SUB(ent->u58[rr]);
                if (sj->u20 != 0 && 3.40282205e+38f != sj->f00) {
                    MTH_tt_Vector3 d2, d1;
                    fn_80010CE0(&d1, RDR_POS(row), RDR_POS(ent->p34[rr]));
                    fn_80010CE0(&d2, (const MTH_tt_Vector3*)RDR_SUB(ent->u58[rr]), RDR_POS(ent->p34[rr]));
                    fn_8021F018(&d1, &RDR_SUB(ent->u58[rr])->f0C);
                    fn_8021F018(&d2, &RDR_SUB(ent->u58[rr])->f0C);
                    float ang = fn_80221528(&d1, &d2);
                    float w = RDR_SUB(ent->u58[rr])->f18;
                    float len = RdrDist(RDR_POS(ent->p34[rr]), RDR_POS(row));
                    float d = f32_Sqrt__Ff(w * w + len * len - 2.0f * w * len * fn_80038438(ang));
                    if (w < minw) minw = w;
                    if (!(d < maxd)) maxd = d;
                }
            }
            RdrEnt* e2 = fn_80220DD8(self, ent, l0, l1);
            unsigned char i2 = fn_80221580(self, e2, ent->p34[l0], ent->p34[l1]);
            RdrSub* sk = RDR_SUB(e2->u58[i2]);
            if (sk->u20 != 0) {
                if (3.40282205e+38f == sk->f00) {
                    RDR_STEP();
                    continue;
                }
                MTH_tt_Vector3 d2, d1;
                fn_80010CE0(&d1, RDR_POS(row), RDR_POS(e2->p34[i2]));
                fn_80010CE0(&d2, (const MTH_tt_Vector3*)RDR_SUB(e2->u58[i2]), RDR_POS(e2->p34[i2]));
                fn_8021F018(&d1, &RDR_SUB(e2->u58[i2])->f0C);
                fn_8021F018(&d2, &RDR_SUB(e2->u58[i2])->f0C);
                float ang = fn_80221528(&d1, &d2);
                float w = RDR_SUB(e2->u58[i2])->f18;
                float len = RdrDist(RDR_POS(e2->p34[i2]), RDR_POS(row));
                float d = f32_Sqrt__Ff(w * w + len * len - 2.0f * w * len * fn_80038438(ang));
                if (d < maxd) {
                    RDR_STEP();
                    continue;
                }
                maxd = d;
            }
        }
        RDR_STEP();
    }
    if (maxd < minw) maxd = minw;
    if (3.40282205e+38f == RDR_SUB(key)->f18) {
        unsigned short k = key;
        fn_80025230(&a->v2, &k);
        a->bufA[k] = 3.40282205e+38f;
        a->bufB[k] = 1.0f;
        fn_80220EC4(self, key);
    }
    RDR_SUB(key)->f18 = maxd;
}

// ---- 0x80221528: angle between two vectors (acos of their cosine, clamped) -------------------------------------------
extern "C" float fn_80221528(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    float c = MTH_f32_Vec3Cos__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(a, b);
    if (c >= lbl_8054F078) return lbl_8054F060;
    if (c <= lbl_8054F080) return lbl_8054F34C;
    return (float)fn_802B8440((double)c);
}

// ---- 0x80221580: index of the first row slot of e that holds neither key1 nor key2 (0xFF if none) --------------------
extern "C" unsigned char fn_80221580(RdrObj* self, RdrEnt* e, unsigned long key1, unsigned long key2) {
    for (unsigned char i = 0; i < 3; i++) {
        unsigned short v = e->p34[i];
        if ((unsigned short)key1 == v) continue;
        if ((unsigned short)key2 != v) return i;
    }
    return 0xFF;
}

// ---- 0x802215C4: place the output frame of key from the input vector (matrix solve) -------------------------------------
// The 2D frame of the triangle (Vq, with a fourth point one unit along +y) is mapped onto its 3D vertices (Vp, with the
// normal point N): R = inverse(M2) * M1; the 2D direction (in - q[key]) is transformed by R, normalised, scaled by 0.02
// and placed at the vertex position.
extern "C" void fn_802215C4(RdrObj* self, unsigned short key, const float* in) {
    MTH_tt_Matrix44 M1;
    MTH_tt_Matrix44 M2;
    MTH_tt_Matrix44 R;
    MTH_tt_Matrix44 inv;
    MTH_tt_Vector3 V;
    MTH_tt_Vector3* Vp[3];
    float* Vq[3];
    MTH_tt_Vector3 N;
    MTH_tt_Vector2 dv;
    {
        register const float* _in = in;
        register float* _q = (float*)self->p170;
        register unsigned long _o = key * 8;
        register MTH_tt_Vector2* _d = &dv;
        register float b, a;
        asm {
            psq_l a, 0(_in), 0, 0
            psq_lx b, _q, _o, 0, 0
            ps_sub a, a, b
            psq_st a, 0(_d), 0, 0
        }
    }
    MTH_Vec2NormalizeEqual__FP14MTH_tt_Vector2(&dv);
    fn_80017540(&V, dv.x, dv.y, 0.0f);

    unsigned short row = RDR_SUB(key)->s1C;
    int nd = row;
    unsigned long cur = (unsigned short)((unsigned long*)self->p178->p08)[nd];
    while ((unsigned short)cur != 0xFFFF) {
        unsigned long c = (unsigned short)cur;
        RdrEnt* e = fn_80220BF4(self, &c);
        unsigned char idx = fn_80220A8C(self, e, row);
        if (!(e->b00 & 0x08) && key == e->u58[idx]) {
            for (unsigned char k = 0; k < 3; k++) {
                Vp[k] = &self->src44->pos28[e->p34[k]];
                Vq[k] = (float*)((char*)self->p170 + e->u58[k] * 8);
            }
            fn_8003BBF0(&N, Vp[0], Vp[1], Vp[2]);
            MTH_Vec3AddEqual__FP14MTH_tt_Vector3PC14MTH_tt_Vector3(&N, Vp[0]);

            M1.m[0][0] = Vp[0]->x;
            M1.m[1][0] = Vp[1]->x;
            M1.m[2][0] = Vp[2]->x;
            M1.m[3][0] = N.x;
            M1.m[0][1] = Vp[0]->y;
            M1.m[1][1] = Vp[1]->y;
            M1.m[2][1] = Vp[2]->y;
            M1.m[3][1] = N.y;
            M1.m[0][2] = Vp[0]->z;
            M1.m[1][2] = Vp[1]->z;
            M1.m[2][2] = Vp[2]->z;
            M1.m[3][2] = N.z;
            M1.m[0][3] = 1.0f;
            M1.m[1][3] = 1.0f;
            M1.m[2][3] = 1.0f;
            M1.m[3][3] = 1.0f;

            M2.m[0][0] = Vq[0][0];
            M2.m[0][1] = Vq[0][1];
            M2.m[0][2] = 1.0f;
            M2.m[0][3] = 1.0f;
            M2.m[1][0] = Vq[1][0];
            M2.m[1][1] = Vq[1][1];
            M2.m[1][2] = 1.0f;
            M2.m[1][3] = 1.0f;
            M2.m[2][0] = Vq[2][0];
            M2.m[2][1] = Vq[2][1];
            M2.m[2][2] = 1.0f;
            M2.m[2][3] = 1.0f;
            M2.m[3][0] = Vq[0][0];
            M2.m[3][1] = 1.0f + Vq[0][1];
            M2.m[3][2] = 0.0f;
            M2.m[3][3] = 1.0f;

            MTH_Matrix44InvertReal__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(&inv, &M2);
            MTH_Matrix44RealMul__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44PC15MTH_tt_Matrix44(&R, &inv, &M1);
            {
                register const MTH_tt_Vector3* _v = &V;
                register const MTH_tt_Matrix44* _m = &R;
                register MTH_tt_Vector3* _out = (MTH_tt_Vector3*)RDR_SUB(key);
                register float A, B, C, D, E;
                asm {
                    psq_l E, 0(_v), 0, 0
                    psq_l B, 0(_m), 0, 0
                    psq_l D, 8(_v), 1, 0
                    ps_muls0 A, B, E
                    psq_l B, 0x10(_m), 0, 0
                    ps_madds1 C, B, E, A
                    psq_l B, 0x20(_m), 0, 0
                    ps_madds0 A, B, D, C
                    psq_st A, 0(_out), 0, 0
                    psq_l C, 0x8(_m), 1, 0
                    psq_l A, 0x18(_m), 1, 0
                    ps_merge00 B, C, A
                    psq_l A, 0x28(_m), 1, 0
                    ps_mul C, E, B
                    ps_mul B, D, A
                    ps_sum0 A, C, A, C
                    ps_add A, B, A
                    psq_st A, 8(_out), 1, 0
                }
                fn_80033584(_out, _out);
            }
            fn_80015FD4((MTH_tt_Vector3*)RDR_SUB(key), (MTH_tt_Vector3*)RDR_SUB(key), 0.02f);
            MTH_Vec3AddEqual__FP14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)RDR_SUB(key), RDR_POS(row));
            return;
        }
        RDR_STEP();
    }
}

// ---- 0x80221908: squared length of a 2D vector ---------------------------------------------------------------------
extern "C" float fn_80221908(const float* v) {
    register float r;
    register const float* p = v;
    asm {
        psq_l f0, 0(p), 0, 0
        ps_mul f0, f0, f0
        ps_sum0 r, f0, f0, f0
    }
    return r;
}

// ---- 0x80221918: accumulate the weighted 2D offsets of key's neighbours and store its frame ---------------------------
// For every solved neighbour j of key: rotate the 2D direction (q[j] - in) by the 3D angle between the neighbour's
// predicted and actual edge, scale by the key weight and add to in; the average of these points (minus in), rescaled to
// the key weight, gives the new 2D position q[key] = in + offset.
// NONMATCHING: 98.9% register order only (&diff/&perp/&sum and kj colored lower than in the target); logic verified
extern "C" void fn_80221918(RdrObj* self, unsigned short key, float* in) {
    MTH_tt_Vector3 d2;
    MTH_tt_Vector3 d1;
    float acc[2];
    MTH_tt_Vector2 diff;
    MTH_tt_Vector2 perp;
    MTH_tt_Vector2 sum;
    MTH_tt_Vector2 res;
    MTH_tt_Vector2 out;
    acc[0] = 0.0f;
    acc[1] = 0.0f;
    unsigned long count = 0;
    unsigned short row = RDR_SUB(key)->s1C;
    int nd = row;
    unsigned long cur = (unsigned short)((unsigned long*)self->p178->p08)[nd];
    while ((unsigned short)cur != 0xFFFF) {
        unsigned long c = (unsigned short)cur;
        RdrEnt* ent = fn_80220BF4(self, &c);
        unsigned char idx = fn_80220A8C(self, ent, row);
        unsigned char lb[2];
        lb[0] = lbl_8054FE28[idx];
        lb[1] = lbl_8054FE24[idx];
        if (!(ent->b00 & 0x08) && key == ent->u58[idx]) {
            for (unsigned char j = 0; j < 2; j++) {
                unsigned short kj = ent->u58[lb[j]];
                if (RDR_SUB(kj)->u20 == 0) continue;
                fn_80010CE0(&d1, RDR_POS(RDR_SUB(kj)->s1C), (const MTH_tt_Vector3*)RDR_SUB(kj));
                fn_8021F018(&d1, &RDR_SUB(kj)->f0C);
                fn_80033584(&d1, &d1);
                fn_80015FD4(&d1, &d1, RDR_SUB(kj)->f18);
                fn_80010CE0(&d2, RDR_POS(row), RDR_POS(RDR_SUB(kj)->s1C));
                float len = PSVECMag(&d2);
                fn_8021F018(&d2, &RDR_SUB(kj)->f0C);
                fn_80033584(&d2, &d2);
                fn_80015FD4(&d2, &d2, len);
                MTH_Vec3AddEqual__FP14MTH_tt_Vector3PC14MTH_tt_Vector3(&d2, &d1);
                float ang = MTH_f32_Vec3Angle__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&d1, &d2, (const MTH_tt_Vector3*)&RDR_SUB(kj)->f0C);
                {
                    register const float* _in = in;
                    register float* _q = (float*)self->p170;
                    register unsigned long _o = kj * 8;
                    register MTH_tt_Vector2* _d = &diff;
                    register float a, b;
                    asm {
                        psq_l a, 0(_in), 0, 0
                        psq_lx b, _q, _o, 0, 0
                        ps_sub b, b, a
                        psq_st b, 0(_d), 0, 0
                    }
                }
                MTH_Vec2NormalizeEqual__FP14MTH_tt_Vector2(&diff);
                perp.x = -diff.y;
                perp.y = diff.x;
                {
                    register float cs = fn_80038438(ang);
                    register MTH_tt_Vector2* _d = &diff;
                    register float t;
                    asm {
                        psq_l t, 0(_d), 0, 0
                        ps_muls0 t, t, cs
                        psq_st t, 0(_d), 0, 0
                    }
                }
                {
                    register float sn = (ang < 0.0f) ? -fn_8003834C(-ang) : fn_8003834C(ang);
                    register MTH_tt_Vector2* _p = &perp;
                    register float t;
                    asm {
                        psq_l t, 0(_p), 0, 0
                        ps_muls0 t, t, sn
                        psq_st t, 0(_p), 0, 0
                    }
                }
                MTH_Vec2Add__FP14MTH_tt_Vector2PC14MTH_tt_Vector2PC14MTH_tt_Vector2(&sum, &diff, &perp);
                {
                    register MTH_tt_Vector2* _s = &sum;
                    register float w = (&self->p174[key])->f18;
                    register float t;
                    asm {
                        psq_l t, 0(_s), 0, 0
                        ps_muls0 t, t, w
                        psq_st t, 0(_s), 0, 0
                    }
                }
                MTH_Vec2Add__FP14MTH_tt_Vector2PC14MTH_tt_Vector2PC14MTH_tt_Vector2(&res, (const MTH_tt_Vector2*)in, &sum);
                acc[0] = acc[0] + res.x;
                acc[1] = acc[1] + res.y;
                count++;
            }
        }
        RDR_STEP();
    }

    {
        register float inv = 1.0f / (float)count;
        register const float* _in = in;
        register float* _a = acc;
        register MTH_tt_Vector2* _o = &out;
        register float x, y;
        asm {
            psq_l y, 0(_in), 0, 0
            psq_l x, 0(_a), 0, 0
            ps_muls0 x, x, inv
            ps_sub inv, x, y
            psq_st inv, 0(_o), 0, 0
        }
    }
    float len = f32_Sqrt__Ff(fn_80221908(&out.x));
    {
        register MTH_tt_Vector2* _o = &out;
        register float sc = RDR_SUB(key)->f18 / len;
        register float t;
        asm {
            psq_l t, 0(_o), 0, 0
            ps_muls0 t, t, sc
            psq_st t, 0(_o), 0, 0
        }
    }
    MTH_Vec2Add__FP14MTH_tt_Vector2PC14MTH_tt_Vector2PC14MTH_tt_Vector2((MTH_tt_Vector2*)((char*)self->p170 + key * 8), (const MTH_tt_Vector2*)in, &out);
    fn_80017540(RDR_SUB(key), 3.40282205e+38f, 3.40282205e+38f, 3.40282205e+38f);
    fn_802215C4(self, key, in);
    RDR_SUB(key)->u20 = 1;
}

// ---- 0x80221D0C: a += b for 2D vectors ---------------------------------------------------------------------------------
extern "C" void fn_80221D0C(float* a, const float* b) {
    a[0] = a[0] + b[0];
    a[1] = a[1] + b[1];
}
