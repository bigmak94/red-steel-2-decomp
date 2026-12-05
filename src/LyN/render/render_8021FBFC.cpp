// K3D object render buffers and vertex-weight solver (packet D0156), 0x8021FBFC-0x80221D30.
// RdrObj ("self", K3D object): +0x00 u16* row table (u32 per row), +0x04 vec2 float array, +0x08 u32 node table
// (parent << 16 | payload, root = high half 0xFFFF), +0x0C/+0x10 u32 counts, +0x20 context (+0x48 / +0x50 cfg),
// +0x34 u32 table, +0x44 source (RdrSrc), +0x48 aux (RdrAux), +0x4C RdrEnt*[], +0x50 RdrRec[] (12 bytes: ptr, count,
// cap), +0x54 records in use, +0x58 record capacity, +0x5C/+0x70 sub-objects, +0x84 RdrCfg, +0xB4/+0xB8 ints,
// +0x16C/+0x170 buffers, +0x174 RdrSub[] (0x24 each), +0x178 second RdrObj (the node tables).
// RdrEnt (0x60 bytes): +0x00 flags (0x08 skip, 0x40, 0x04, 0x10, 0x20 ...), +0x08/+0x18/+0x28 heap pointers,
// +0x34 u16* row (3 indices), +0x58 u16[3].
// RdrSolve (solver scratch): v0 (+0x00), v1 (+0x14), v2 (+0x28, u16 list), +0x3C/+0x40 float buffers.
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
extern "C" void fn_80025548(void* v, unsigned long idx, void* base, unsigned long val);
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
};

// RdrCfg (object at +0x84): flags word at src+0x04, record at src+0x48 (u16 +0x08/+0x0A, u8 +0x10)
struct RdrCfg { void* p00; void* p04; char pad08[0x0E - 0x08]; short s0E; short s10; char pad12[0x14 - 0x12]; unsigned long n14; unsigned long n18; };
struct RdrCfgRef { char pad00[0x08]; unsigned short u08; unsigned short u0A; char pad0C[0x10 - 0x0C]; unsigned char b10; };
struct RdrCfgSrc { unsigned long flags; char pad04[0x48 - 0x04]; RdrCfgRef* p48; };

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

// NONMATCHING: 94% operand order of the s16 -> float scale and register choice in the table fill
extern "C" void* fn_8021FF4C(RdrObj* self, RdrSrc* src);
// NONMATCHING: 87% stack frame and register allocation of the node-chain walk
extern "C" void fn_802201A0(RdrObj* self);
// NONMATCHING: 93% branch layout of the cfg checks
extern "C" void fn_802206C8(RdrCfg* self, RdrCfgSrc* src);
// NONMATCHING: 81% record growth and entry init order differ; register allocation
extern "C" RdrEnt* fn_80220754(RdrObj* self, unsigned long* arg);
extern "C" void* fn_802208A0(void* self, short flags);
// NONMATCHING: 76% loop shape and register allocation of the frame fill
extern "C" void fn_80220940(RdrObj* self, unsigned short* ids);
extern "C" unsigned long fn_802209E0(RdrObj* self, unsigned long n, unsigned long acc);
extern "C" unsigned char fn_80220A8C(RdrObj* self, RdrEnt* e, unsigned long key);
extern "C" RdrEnt* fn_80220BF4(RdrObj* self, unsigned long* idx);
// NONMATCHING: 83% loop shape and register allocation of the chain walk
extern "C" RdrEnt* fn_80220DD8(RdrObj* self, RdrEnt* e, unsigned long i, unsigned long v);
// NONMATCHING: 53% packed-single vector math written as scalar; loop and register layout differ
extern "C" void fn_80221918(RdrObj* self, unsigned long key, float* in);
// NONMATCHING: 45% matrix assembly and packed math written as scalar; logic partially verified
extern "C" void fn_802215C4(RdrObj* self, unsigned long key, const float* in);
extern "C" float fn_80221528(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" unsigned char fn_80221580(RdrObj* self, RdrEnt* e, unsigned long key1, unsigned long key2);

// ---- 0x8021FBFC: allocate the buffers of an object --------------------------------------------------------------
// NONMATCHING: 91% loop shape and register allocation of the table fill differ (4 instructions short)
extern "C" void fn_8021FBFC(RdrObj* self) {
    RdrSrc* src = self->src44;
    unsigned long n = src->n4C;
    self->p16C = fn_800400DC(lbl_804A807C, n * 4, 1);
    memset(self->p16C, 0, n * 4);

    self->p174 = (RdrSub*)fn_800400DC(lbl_804A807C, self->p178->n10 * 0x6C, 1);
    float init = lbl_8054F158;
    for (unsigned long i = 0; i < self->p178->n10; i++) {
        for (unsigned char j = 0; j < 3; j++) {
            RdrSub* s = (RdrSub*)((char*)self->p174 + (i * 0x6C + j * 0x24));
            s->s1C = ((unsigned short*)((void**)self->p178->p00)[i])[j];
            s->f18 = init;
            s->u20 = 0;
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
        out[0] = lbl_8054F360 * (float)in[0];
        out[1] = lbl_8054F360 * (float)in[1];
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
extern "C" void fn_802201A0(RdrObj* self) {
    unsigned long counter = self->n0C;
    for (unsigned long i = 0; i < self->n10; i++) {
        unsigned short* row = (unsigned short*)((void**)self->p00)[i];
        for (unsigned char k = 0; k < 3; k++) {
            unsigned long idx = row[k];
            if (((unsigned long*)self->p08)[idx] == 0xFFFFFFFF) {
                ((unsigned long*)self->p08)[idx] = i | 0xFFFF0000;
                continue;
            }
            unsigned long j = idx;
            unsigned long w = ((unsigned long*)self->p08)[j];
            while ((w & 0xFFFF0000) != 0xFFFF0000) {
                j = w >> 16;
                w = ((unsigned long*)self->p08)[j];
            }
            ((unsigned long*)self->p08)[j] = w & 0xFFFF;
            ((unsigned long*)self->p08)[j] = ((unsigned long*)self->p08)[j] | (counter << 16);
            ((unsigned long*)self->p08)[counter] = i | 0xFFFF0000;
            counter++;
        }
    }
}

// ---- 0x8022027C: set up an object (solver scratch on the stack) from a source A and a record B -------------------
// NONMATCHING: 72% solver scratch layout and register allocation; helper prototypes guessed (fn_80025548 4th argument)
extern "C" void fn_8022027C(RdrObj* self, RdrSrc* a, RdrAux* b) {
    if (a->n5C == 0) return;
    self->src44 = a;
    self->p48 = b;
    char* ctx = (char*)self->p20;
    fn_8021F5F0((char*)self + 0x5C, *(void**)(ctx + 0x48));
    fn_8021F5F0((char*)self + 0x70, b->p00);
    fn_802206C8(&self->p84, (RdrCfgSrc*)(ctx + 0x50));
    if ((int)b->n4C == -1) self->nB4 = 0;
    else self->nB4 = self->p34[b->n4C];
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
        if (self->nB8 == 0) fn_802966F8(lbl_8054E178);
        else fn_8021E3C0(self);

        RdrSolve t;
        unsigned long n3 = self->p178->n10 * 3;
        fn_80025028(&t.v0);
        fn_80025028(&t.v1);
        fn_80025028(&t.v2);
        fn_80025094(&t.v1, 4, 0x32, 0);
        fn_80025094(&t.v0, 4, 0x19, 0);
        fn_80025094(&t.v2, 2, 0x32, 0);
        t.bufA = (float*)fn_80040290(lbl_804A807C, n3 * 4);
        t.bufB = (float*)fn_80040290(lbl_804A807C, n3 * 4);

        float c = b->f20;
        float d = b->f24;
        float x = b->p30->f10;
        float y = b->p30->f14;
        float K = lbl_8054F188;
        float w31 = K / (x * x) + K / (y * y);
        float V[3];
        V[0] = (lbl_8054F078 - c) - d;
        V[1] = c;
        V[2] = d;
        float wv[2];
        float a28[4];

        fn_802239AC(self);
        fn_80223EBC(self, b);
        fn_80223B54(self, a28, e, V, wv);
        fn_80220940(self, (unsigned short*)((char*)e->p34 + 6));
        fn_80223FB8(self, e, b, a28);
        fn_80221E84(self, &t, e, wv);
        fn_8022271C(self, e);
        unsigned short f24 = *(unsigned short*)((char*)e + 0x24);
        unsigned short f26 = *(unsigned short*)((char*)e + 0x26);
        if (f24 != f26) {
            fn_802232B4(self, e);
            if (self->nB8 == 0 && (e->b00 & 0x04)) {
                void* tmp = e;
                fn_80025230(&t.v0, &tmp);
            }
        }

        // element list in t.v2: take the best (lowest A, then lowest B) while its A is below w31
        for (;;) {
            if (t.v2.count == 0) break;
            unsigned long best = 0;
            unsigned short v0 = ((unsigned short*)t.v2.base)[0];
            float bA = t.bufA[v0];
            float bB = t.bufB[v0];
            for (unsigned long k = 1; k < t.v2.count; k++) {
                unsigned short vk = *(unsigned short*)(t.v2.base + k * t.v2.stride);
                float av = t.bufA[vk];
                if (av < bA || (av == bA && t.bufB[vk] < bB)) {
                    best = k;
                    bA = av;
                    bB = t.bufB[vk];
                }
            }
            if (!(bA < w31)) break;
            unsigned short vs = *(unsigned short*)(t.v2.base + best * t.v2.stride);
            fn_80025548(&t.v2, best, t.v2.base, 0);
            fn_80221918(self, vs, wv);
            fn_80222330(self, &t, vs, wv);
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
    fn_8021FAF0((char*)self + 0x5C);
}

// ---- 0x802206C8: copy the cfg flags and record of a source ----------------------------------------------------------
extern "C" void fn_802206C8(RdrCfg* self, RdrCfgSrc* src) {
    self->p04 = 0;
    self->n14 = 0;
    self->n18 = 0;
    unsigned long f = src->flags;
    if (!(f & 0x80000000)) return;
    if (!(f & 0x40000000)) return;
    if (f & 0x01000000) return;
    RdrCfgRef* r = src->p48;
    if (!r) return;
    if (r->b10 != 0x11) return;
    self->p00 = r;
    self->n14 = 1;
    self->n18 = (src->flags >> 27) & 1;
    self->s0E = (short)(r->u08 - 1);
    self->s10 = (short)(r->u0A - 1);
}

// ---- 0x80220754: append an entry to the record list; returns the entry ----------------------------------------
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
    unsigned short w = (unsigned short)(v * 3);
    e->p34 = ((unsigned short**)self->p178->p00)[v];
    e->b00 = 0x18;
    e->b10 = 2;
    e->b30 = 2;
    e->b20 = 2;
    e->u58[0] = w;
    e->u58[1] = (unsigned short)(w + 1);
    e->u58[2] = (unsigned short)(w + 2);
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
        unsigned long idx = ids[i];
        if (((void**)self->p16C)[idx] == 0) {
            ((void**)self->p16C)[idx] = fn_8001CBD8(lbl_804A807C, 8);
            unsigned long k = ids[i];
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
// NONMATCHING: 85% loop shape of the owner list scan
extern "C" void fn_80220AC4(RdrObj* self, RdrSolve* a, unsigned short key, unsigned long val) {
    RdrSub* sub = (RdrSub*)((char*)self->p174 + key * 0x24);
    unsigned short row = sub->s1C;
    unsigned long nd = row;
    unsigned long cur = ((unsigned long*)self->p178->p08)[nd] & 0xFFFF;
    while (cur != 0xFFFF) {
        RdrEnt* e = fn_80220BF4(self, &cur);
        unsigned char idx = fn_80220A8C(self, e, row);
        if (!(e->b00 & 0x08) && key == e->u58[idx]) e->u58[idx] = (unsigned short)val;
        unsigned long hi = ((unsigned long*)self->p178->p08)[nd] >> 16;
        if (hi == 0xFFFF) break;
        nd = hi;
        cur = ((unsigned long*)self->p178->p08)[nd] & 0xFFFF;
    }
    for (unsigned long i = 0; i < a->v2.count; i++) {
        if (*(unsigned short*)(a->v2.base + i * a->v2.stride) == key) {
            fn_80025548(&a->v2, i, a->v2.base, val);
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
// NONMATCHING: 82% loop shape and register allocation
extern "C" void fn_80220C4C(RdrObj* self, RdrSolve* a, RdrEnt* e) {
    unsigned char lb[2];
    for (unsigned long i = 0; i < 3; i++) {
        RdrSub* s0 = (RdrSub*)((char*)self->p174 + e->u58[i] * 0x24);
        if (s0->u20 != 0) continue;
        lb[0] = lbl_8054FE28[i];
        lb[1] = lbl_8054FE24[i];
        unsigned long rowKey = e->p34[i];
        for (unsigned long j = 0; j < 2; j++) {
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
extern "C" RdrEnt* fn_80220DD8(RdrObj* self, RdrEnt* e, unsigned long i, unsigned long v) {
    unsigned short key1 = e->p34[(unsigned char)i];
    unsigned short key2 = e->p34[(unsigned char)v];
    unsigned long nd = key1;
    unsigned long cur = ((unsigned long*)self->p178->p08)[nd] & 0xFFFF;
    while (cur != 0xFFFF) {
        RdrEnt* ent = fn_80220BF4(self, &cur);
        if (ent && ent != e) {
            for (unsigned char k = 0; k < 3; k++) {
                if (ent->p34[k] == key2) return ent;
            }
        }
        unsigned long hi = ((unsigned long*)self->p178->p08)[nd] >> 16;
        if (hi == 0xFFFF) return 0;
        nd = hi;
        cur = ((unsigned long*)self->p178->p08)[nd] & 0xFFFF;
    }
    return 0;
}

// ---- 0x80220EC4: load the normal of a sub-entry from the source (packed s8 or vec3) ---------------------------------
// NONMATCHING: 61% packed s8 conversion and vec3 copy order differ; vec3 assignment via the struct operator
extern "C" void fn_80220EC4(RdrObj* self, unsigned long key) {
    RdrSrc* P = self->src44;
    RdrSub* s = (RdrSub*)((char*)self->p174 + (unsigned short)key * 0x24);
    if (P->n20 & 0x800) {
        signed char* d = (signed char*)P->p34 + s->s1C * 3;
        s->f0C = lbl_8054FE2C * (float)d[0];
        s->f10 = lbl_8054FE2C * (float)d[1];
        s->f14 = lbl_8054FE2C * (float)d[2];
    } else {
        *(MTH_tt_Vector3*)&s->f0C = ((MTH_tt_Vector3*)P->p34)[s->s1C];
    }
}

// ---- 0x80220FB8: weight of key from the distances to its neighbours --------------------------------------------------
// NONMATCHING: 14% first draft from asm: neighbour blocks and stack layout do not match, logic not fully verified
extern "C" void fn_80220FB8(RdrObj* self, RdrSolve* a, unsigned long key) {
    float f31 = lbl_8054F060;
    float f26 = lbl_8054F158;
    float f27 = lbl_8054F158;
    float f28 = lbl_8054F07C;
    float f29 = lbl_8054F158;
    unsigned short k16 = (unsigned short)key;
    RdrSub* sk0 = (RdrSub*)((char*)self->p174 + k16 * 0x24);
    unsigned long row18 = sk0->s1C;
    unsigned long nd = row18;
    unsigned long cur = ((unsigned long*)self->p178->p08)[nd] & 0xFFFF;
    RdrSrc* P = self->src44;
    MTH_tt_Vector3* pos = P->pos28;
    while (cur != 0xFFFF) {
        RdrEnt* ent = fn_80220BF4(self, &cur);
        unsigned char idx = fn_80220A8C(self, ent, row18);
        unsigned char lb[2];
        lb[0] = lbl_8054FE28[idx];
        lb[1] = lbl_8054FE24[idx];
        if (!(ent->b00 & 0x08) && k16 == ent->u58[idx]) {
            for (unsigned long j = 0; j < 2; j++) {
                unsigned long rr = lb[j];
                RdrSub* sj = (RdrSub*)((char*)self->p174 + ent->u58[rr] * 0x24);
                if (sj->u20 == 0) continue;
                if (f27 == sj->f00) continue;
                unsigned long vr = ent->p34[rr];
                MTH_tt_Vector3 d1, d2, d3;
                fn_80010CE0(&d1, &pos[row18], &pos[vr]);
                fn_80010CE0(&d2, (const MTH_tt_Vector3*)sj, &pos[vr]);
                fn_8021F018(&d1, &sj->f0C);
                fn_8021F018(&d2, &sj->f0C);
                float a1 = fn_80221528(&d1, &d2);
                float w = sj->f18;
                fn_80010CE0(&d3, &pos[vr], &pos[row18]);
                float len = PSVECMag(&d3);
                float cs = fn_80038438(a1);
                float dist2 = (w * w + len * len) - 2.0f * w * len * cs;
                float dist = f32_Sqrt__Ff(dist2);
                if (w < f26) f26 = w;
                if (dist >= f31) f31 = dist;
            }
        }
        // second neighbour (the entry that shares a row slot with this one)
        if (!(ent->b00 & 0x08) && k16 == ent->u58[idx]) {
            RdrEnt* e2 = fn_80220DD8(self, ent, lb[0], lb[1]);
            unsigned char i2 = fn_80221580(self, e2, ent->p34[lb[0]], ent->p34[lb[1]]);
            unsigned short kk = e2->u58[i2];
            RdrSub* sk = (RdrSub*)((char*)self->p174 + kk * 0x24);
            if (sk->u20 != 0 && f29 != sk->f00) {
                unsigned long vr2 = e2->p34[i2];
                MTH_tt_Vector3 d1b, d2b, d3b;
                fn_80010CE0(&d1b, &pos[row18], &pos[vr2]);
                fn_80010CE0(&d2b, (const MTH_tt_Vector3*)sk, &pos[vr2]);
                fn_8021F018(&d1b, &sk->f0C);
                fn_8021F018(&d2b, &sk->f0C);
                float a2 = fn_80221528(&d1b, &d2b);
                float w2 = sk->f18;
                fn_80010CE0(&d3b, &pos[vr2], &pos[row18]);
                float len2 = PSVECMag(&d3b);
                float cs2 = fn_80038438(a2);
                float dist3 = (w2 * w2 + len2 * len2) - 2.0f * w2 * len2 * cs2;
                float dist4 = f32_Sqrt__Ff(dist3);
                if (dist4 >= f31) f31 = dist4;
            }
        }
        unsigned long hi = ((unsigned long*)self->p178->p08)[nd] >> 16;
        if (hi == 0xFFFF) break;
        nd = hi;
        cur = ((unsigned long*)self->p178->p08)[nd] & 0xFFFF;
    }
    if (!(f31 >= f26)) f31 = f26;
    if (sk0->f18 == lbl_8054F158) {
        fn_80025230(&a->v2, &k16);
        a->bufA[k16] = lbl_8054F158;
        a->bufB[k16] = lbl_8054F078;
        fn_80220EC4(self, k16);
    }
    sk0->f18 = f31;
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
extern "C" void fn_802215C4(RdrObj* self, unsigned long key, const float* in) {
    float dv[2];
    float* q = (float*)((char*)self->p170 + (key & 0xFFFF) * 8);
    dv[0] = in[0] - q[0];
    dv[1] = in[1] - q[1];
    MTH_Vec2NormalizeEqual__FP14MTH_tt_Vector2((MTH_tt_Vector2*)dv);
    MTH_tt_Vector3 V;
    fn_80017540(&V, dv[0], dv[1], lbl_8054F060);

    RdrSub* sub = (RdrSub*)((char*)self->p174 + (key & 0xFFFF) * 0x24);
    unsigned long row = sub->s1C;
    unsigned long nd = row;
    unsigned long cur = ((unsigned long*)self->p178->p08)[nd] & 0xFFFF;
    RdrSrc* P = self->src44;
    while (cur != 0xFFFF) {
        RdrEnt* e = fn_80220BF4(self, &cur);
        unsigned char idx = fn_80220A8C(self, e, row);
        if (!(e->b00 & 0x08) && (unsigned short)key == e->u58[idx]) {
            MTH_tt_Vector3* Vp[3];
            float* Vq[3];
            for (unsigned char k = 0; k < 3; k++) {
                Vp[k] = &P->pos28[e->p34[k]];
                Vq[k] = (float*)((char*)self->p170 + e->u58[k] * 8);
            }
            MTH_tt_Vector3 N;
            fn_8003BBF0(&N, Vp[0], Vp[1], Vp[2]);
            MTH_Vec3AddEqual__FP14MTH_tt_Vector3PC14MTH_tt_Vector3(&N, Vp[0]);

            float M2[4][4];
            float M1[4][4];
            for (int r = 0; r < 3; r++) {
                M2[r][0] = Vq[r][0];
                M2[r][1] = Vq[r][1];
                M2[r][2] = lbl_8054F078;
                M2[r][3] = lbl_8054F078;
                M1[r][0] = ((float*)Vp[r])[0];
                M1[r][1] = ((float*)Vp[r])[1];
                M1[r][2] = ((float*)Vp[r])[2];
                M1[r][3] = lbl_8054F078;
            }
            M2[3][0] = Vq[0][0];
            M2[3][1] = lbl_8054F078 + Vq[0][1];
            M2[3][2] = lbl_8054F060;
            M2[3][3] = lbl_8054F078;
            M1[3][0] = N.x;
            M1[3][1] = N.y;
            M1[3][2] = N.z;
            M1[3][3] = lbl_8054F078;

            MTH_tt_Matrix44 inv, R;
            MTH_Matrix44InvertReal__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44(&inv, (const MTH_tt_Matrix44*)M2);
            MTH_Matrix44RealMul__FP15MTH_tt_Matrix44PC15MTH_tt_Matrix44PC15MTH_tt_Matrix44(&R, &inv, (const MTH_tt_Matrix44*)M1);

            RdrSub* sk = (RdrSub*)((char*)self->p174 + (key & 0xFFFF) * 0x24);
            float* out = &sk->f00;
            out[0] = V.x * R.m[0][0] + V.y * R.m[1][0] + V.z * R.m[2][0];
            out[1] = V.x * R.m[0][1] + V.y * R.m[1][1] + V.z * R.m[2][1];
            out[2] = V.x * R.m[0][2] + V.y * R.m[1][2] + V.z * R.m[2][2];
            fn_80033584((MTH_tt_Vector3*)out, (const MTH_tt_Vector3*)out);
            fn_80015FD4((MTH_tt_Vector3*)out, (const MTH_tt_Vector3*)out, lbl_8054F27C);
            MTH_Vec3AddEqual__FP14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)out, &P->pos28[row]);
            break;
        }
        unsigned long hi = ((unsigned long*)self->p178->p08)[nd] >> 16;
        if (hi == 0xFFFF) break;
        nd = hi;
        cur = ((unsigned long*)self->p178->p08)[nd] & 0xFFFF;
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
extern "C" void fn_80221918(RdrObj* self, unsigned long key, float* in) {
    unsigned short k16 = (unsigned short)key;
    RdrSub* skey = (RdrSub*)((char*)self->p174 + k16 * 0x24);
    unsigned long row20 = skey->s1C;
    unsigned long nd = row20;
    unsigned long cur = ((unsigned long*)self->p178->p08)[nd] & 0xFFFF;
    RdrSrc* P = self->src44;
    MTH_tt_Vector3* pos = P->pos28;
    float acc[2] = { lbl_8054F060, lbl_8054F060 };
    unsigned long count = 0;
    while (cur != 0xFFFF) {
        RdrEnt* ent = fn_80220BF4(self, &cur);
        unsigned char idx = fn_80220A8C(self, ent, row20);
        unsigned char lb[2];
        lb[0] = lbl_8054FE28[idx];
        lb[1] = lbl_8054FE24[idx];
        if (!(ent->b00 & 0x08) && k16 == ent->u58[idx]) {
            for (unsigned long j = 0; j < 2; j++) {
                unsigned long rr = lb[j];
                unsigned short kj = ent->u58[rr];
                RdrSub* sj = (RdrSub*)((char*)self->p174 + kj * 0x24);
                if (sj->u20 == 0) continue;
                MTH_tt_Vector3 d1, d2, d3;
                fn_80010CE0(&d1, &pos[sj->s1C], (const MTH_tt_Vector3*)sj);
                fn_8021F018(&d1, &sj->f0C);
                fn_80033584(&d1, &d1);
                fn_80015FD4(&d1, &d1, sj->f18);
                fn_80010CE0(&d2, &pos[row20], &pos[sj->s1C]);
                float len = PSVECMag(&d2);
                fn_8021F018(&d2, &sj->f0C);
                fn_80033584(&d2, &d2);
                fn_80015FD4(&d2, &d2, len);
                MTH_Vec3AddEqual__FP14MTH_tt_Vector3PC14MTH_tt_Vector3(&d2, &d1);
                float ang = MTH_f32_Vec3Angle__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&d1, &d2, (const MTH_tt_Vector3*)&sj->f0C);
                MTH_tt_Vector2 diff;
                MTH_tt_Vector2* q = (MTH_tt_Vector2*)((char*)self->p170 + kj * 8);
                diff.x = q->x - in[0];
                diff.y = q->y - in[1];
                MTH_Vec2NormalizeEqual__FP14MTH_tt_Vector2(&diff);
                MTH_tt_Vector2 perp;
                perp.x = -diff.y;
                perp.y = diff.x;
                float s = fn_80038438(ang);
                diff.x *= s;
                diff.y *= s;
                float tsin = (ang >= 0.0f) ? fn_8003834C(ang) : -fn_8003834C(-ang);
                perp.x *= tsin;
                perp.y *= tsin;
                MTH_tt_Vector2 sum;
                MTH_Vec2Add__FP14MTH_tt_Vector2PC14MTH_tt_Vector2PC14MTH_tt_Vector2(&sum, &diff, &perp);
                sum.x *= sj->f18;
                sum.y *= sj->f18;
                MTH_tt_Vector2 res;
                MTH_Vec2Add__FP14MTH_tt_Vector2PC14MTH_tt_Vector2PC14MTH_tt_Vector2(&res, (const MTH_tt_Vector2*)in, &sum);
                acc[0] = acc[0] + res.x;
                acc[1] = acc[1] + res.y;
                count++;
            }
        }
        unsigned long hi = ((unsigned long*)self->p178->p08)[nd] >> 16;
        if (hi == 0xFFFF) break;
        nd = hi;
        cur = ((unsigned long*)self->p178->p08)[nd] & 0xFFFF;
    }

    float inv = lbl_8054F078 / ((float)count);
    float outv[2];
    outv[0] = acc[0] * inv - in[0];
    outv[1] = acc[1] * inv - in[1];
    float len = f32_Sqrt__Ff(fn_80221908(outv));
    float scale = skey->f18 / len;
    outv[0] *= scale;
    outv[1] *= scale;
    float* dst = (float*)((char*)self->p170 + k16 * 8);
    dst[0] = in[0] + outv[0];
    dst[1] = in[1] + outv[1];
    fn_80017540(&skey->f00, lbl_8054F158, lbl_8054F158, lbl_8054F158);
    fn_802215C4(self, k16, in);
    skey->u20 = 1;
}

// ---- 0x80221D0C: a += b for 2D vectors ---------------------------------------------------------------------------------
extern "C" void fn_80221D0C(float* a, const float* b) {
    a[0] = a[0] + b[0];
    a[1] = a[1] + b[1];
}
