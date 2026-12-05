// LOO module (script "look at" modifier objects): main.dol 0x800BA918-0x800BB88C (packet D0239).
//
// LOO_Obj (0x74 bytes, vtable at 0x8044B448): +0x0A s16 kind (0x10), +0x18 owner OBJ*, +0x20..+0x23 u8 flags
//   (flag20 == 1 is the default), +0x24 pointer (compared with owner in the update), +0x28 ulong (1),
//   +0x2C u8, +0x30/+0x34/+0x38 float, +0x3C float (1.0), +0x40 vec3 (zero), +0x4C vec3 (1,1,1),
//   +0x58 vec3 (zero), +0x64 vec3, +0x70 ulong.
// Vtable slot of virtual index i is at vptr + 8 + 4*i: vf0 at +0x08, vf25 at +0x6C.
#include "LyN/lyn.h"

struct OBJ { void SetLocalMatrixRotation(const MTH_tt_Matrix44* m); };
struct MTH_tt_TrMatrix {                                    // 0x90 bytes (same layout as math_802572BC.cpp)
    float m[4][4];
    float m2[4][4];
    MTH_tt_Vector3 pos;
    unsigned long flags;
};

struct LOO_Obj {
    virtual void vf0(long on);                          // slot +0x08
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual LOO_Obj* vf25(void* b, unsigned long d);    // slot +0x6C
    char p04[0x0A - 4];
    short kind;                                         // +0x0A
    char p0C[0x18 - 0x0C];
    OBJ* owner;                                         // +0x18
    char p1C[0x20 - 0x1C];
    unsigned char b20, b21, b22, b23;                   // +0x20..+0x23
    void* p24;                                          // +0x24
    unsigned long w28;                                  // +0x28
    unsigned char b2C;                                  // +0x2C
    float f30, f34, f38, f3C;                           // +0x30..+0x3C
    MTH_tt_Vector3 v40;                                 // +0x40
    MTH_tt_Vector3 v4C;                                 // +0x4C
    MTH_tt_Vector3 v58;                                 // +0x58
    MTH_tt_Vector3 v64;                                 // +0x64
    unsigned long w70;                                  // +0x70
};

struct LOO_Loader { char p0[4]; void* p4; OBJ* owner; };   // +0x04 data pointer, +0x08 owner

extern char lbl_8044B448[0xF8];                             // LOO_Obj vtable
extern char lbl_804A807C[0x480];                            // K3D heap
extern void* lbl_8054DD80;                                  // loader universe
extern float lbl_8054F060;                                  // 0.0f
extern float lbl_8054F078;                                  // 1.0f

extern "C" void fn_80120F20(LOO_Obj* self);
extern "C" void fn_80120F5C(LOO_Obj* self);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);
extern "C" unsigned long* fn_802CC540(long);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void* fn_8003101C(void* universe, LOO_Loader* ld, unsigned long* len, long a, long b, long c);
extern "C" void* fn_801216E8(LOO_Obj* o, void* rd, void* p4);
extern "C" void fn_801217E8(LOO_Obj* o, void* p4);
extern "C" unsigned char fn_8002C964(void** cur, long mode, long idx);
extern "C" long fn_8002CCDC(void** cur, long mode, long idx, long x);
extern "C" float fn_8002CE54(void** cur, long mode, long idx);
extern "C" void fn_8002CE84(MTH_tt_Vector3* v, void** cur, long mode, long idx);
extern "C" float fn_80038438(float f);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" MTH_tt_TrMatrix* fn_8006D108(void* o, long a, long b);
extern "C" void fn_80036CC0(void* dst, const void* src);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);
extern "C" void fn_80038654(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_8010FF28(OBJ* o, const MTH_tt_Matrix44* m, long a, long b);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44MakeRotUsingX(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44MakeRotUsingZ(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// The class's own constructor: base init, vtable, default fields.
// NONMATCHING: 82% register allocation and store order in the constructor (logic verified)
extern "C" LOO_Obj* fn_800BA918(LOO_Obj* self) {
    fn_80120F20(self);
    float zero = lbl_8054F060;
    *(char**)self = lbl_8044B448;
    self->kind = 0x10;
    self->b20 = 1;
    self->b21 = 0;
    self->b22 = 0;
    self->b23 = 0;
    self->p24 = 0;
    self->w28 = 1;
    self->b2C = 0;
    self->f30 = zero;
    self->f34 = zero;
    self->f38 = zero;
    float one = lbl_8054F078;
    self->f3C = one;
    fn_8001594C(&self->v40);
    self->v4C.x = lbl_8054F078;
    self->v4C.y = lbl_8054F078;
    self->v4C.z = lbl_8054F078;
    fn_8001594C(&self->v58);
    self->w70 = 0;
    return self;
}

// Returns obj, creating it from the K3D heap when obj is null; stores owner in obj->owner.
// NONMATCHING: 67% block layout of the allocation branch and saved registers (logic verified)
extern "C" LOO_Obj* fn_800BA9C4(OBJ* owner, LOO_Obj* obj) {
    if (obj == 0) {
        char* heap = lbl_804A807C;
        unsigned long* t = fn_802CC540(0);
        unsigned long idx = t ? t[*(unsigned long*)(heap + 0x388)] : 0;
        void* pool = *(void**)(heap + idx * 0x2c + 0x3c);
        obj = (LOO_Obj*)fn_800400DC(heap, 0x74, pool);
        if (obj) obj = fn_800BA918(obj);
    }
    obj->owner = owner;
    return obj;
}

extern "C" LOO_Obj* fn_800BAA58(void* x, OBJ* owner, LOO_Obj* obj) {
    return fn_800BA9C4(owner, obj);
}

extern "C" void fn_800BAA64(LOO_Obj* self, void* p, unsigned long flag) {
    if (flag == 0) {
        fn_80120F5C(self);
        if (p && self) self->vf0(1);
    }
}

extern "C" LOO_Obj* fn_800BAAC4(LOO_Obj* self, long del) {
    if (self && (short)del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// Clone: virtual factory (slot 25) + fn_8012107C + field copy.
extern "C" LOO_Obj* fn_800BAB14(LOO_Obj* a, void* b, unsigned long c, unsigned long d) {
    LOO_Obj* dst = a->vf25(b, d);
    fn_8012107C(a, b, dst, c);
    dst->b20 = a->b20;
    dst->b21 = a->b21;
    dst->b22 = a->b22;
    dst->b23 = a->b23;
    dst->p24 = a->p24;
    dst->w28 = a->w28;
    dst->b2C = a->b2C;
    dst->f30 = a->f30;
    dst->f34 = a->f34;
    dst->f38 = a->f38;
    dst->f3C = a->f3C;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&dst->v40, &a->v40);
    dst->v4C.x = a->v4C.x;
    dst->v4C.y = a->v4C.y;
    dst->v4C.z = a->v4C.z;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&dst->v58, &a->v58);
    dst->w70 = a->w70;
    return dst;
}

extern "C" void fn_800BAC0C(LOO_Obj* self, void* expected, void* val) {
    if (self->p24 == expected) self->p24 = val;
}

extern "C" void fn_800BAEF0(MTH_tt_Vector3* v, const MTH_tt_Matrix44* m);
extern "C" void fn_800BAF3C(MTH_tt_Vector3* v);

// Attaches the local matrix of obj from its owner/parent chain and axis mode (best-effort: logic follows the asm,
// register and stack allocation differ).
// NONMATCHING: 64% logic follows the asm; paired-single and stack layout not matched (best effort)
extern "C" void fn_800BAC20(LOO_Obj* self) {
    if (self->w28 == 0) return;
    OBJ* owner = self->owner;
    char* node = *(char**)((char*)owner + 8);
    bool hasNode = node != 0;
    MTH_tt_TrMatrix inv;
    MTH_tt_Matrix44 m20;
    MTH_tt_Vector3 v8, v14, v30, v40;
    MTH_tt_TrMatrix* parent;
    if (hasNode) {
        parent = *(MTH_tt_TrMatrix**)(node + 0xc);
        MTH_TrMatrixInvert(&inv, fn_8006D108(*(void**)(node + 4), 1, 1));
    } else {
        parent = fn_8006D108(owner, 1, 1);
    }
    fn_80036CC0(&m20, (char*)parent + 0x40);
    MTH_tt_TrMatrix* ownerM = fn_8006D108(owner, 1, 1);
    if (self->b20 > 1) return;
    void* p24 = self->p24;
    if (p24 == 0 || p24 == (void*)owner) return;
    MTH_tt_TrMatrix* tgt = fn_8006D108(p24, 1, 1);
    v8 = *(MTH_tt_Vector3*)((char*)tgt + 0x60);
    fn_80010CE0(&v14, (MTH_tt_Vector3*)((char*)fn_8006D108(p24, 1, 1) + 0x80), (MTH_tt_Vector3*)((char*)ownerM + 0x80));
    if (hasNode) {
        fn_800BAEF0(&v14, (const MTH_tt_Matrix44*)&inv);
        fn_800BAEF0((MTH_tt_Vector3*)ownerM, (const MTH_tt_Matrix44*)&inv);
    }
    unsigned char k = self->b22;
    if (k - 3 <= 2u) fn_800BAF3C(&v14);
    if (self->b21 == 0) {
        if (k == 0 || k == 3) {
            MTH_Vec3CrossProduct(&v30, &v40, &v14);
            fn_80033584(&v30, &v30);
            MTH_Vec3CrossProduct((MTH_tt_Vector3*)&m20, &v30, &v40);
        } else if (k == 1 || k == 4) {
            MTH_Vec3CrossProduct((MTH_tt_Vector3*)&m20, &v14, &v40);
            fn_80033584((MTH_tt_Vector3*)&m20, (MTH_tt_Vector3*)&m20);
            MTH_Vec3CrossProduct(&v30, &v40, (MTH_tt_Vector3*)&m20);
        } else if (k == 2 || k == 5) {
            MTH_Vec3CrossProduct((MTH_tt_Vector3*)&m20, &v30, &v14);
            fn_80033584((MTH_tt_Vector3*)&m20, (MTH_tt_Vector3*)&m20);
            MTH_Vec3CrossProduct(&v40, (MTH_tt_Vector3*)&m20, &v30);
        }
    } else if (self->b21 == 1) {
        if (k == 0 || k == 3) MTH_Matrix44MakeRotUsingX(&m20, &v14, &v8);
        else if (k == 1 || k == 4) fn_80038654(&m20, &v14, &v8);
        else if (k == 2 || k == 5) MTH_Matrix44MakeRotUsingZ(&m20, &v14, &v8);
    }
    if (hasNode) owner->SetLocalMatrixRotation(&m20);
    else fn_8010FF28(owner, &m20, 1, 1);
}

// Row-vector times 3x3 part of a matrix, in place: out.c = v.x*m[0][c] + v.y*m[1][c] + v.z*m[2][c].
// The target uses paired-single ops (psq/ps_madd); this is the logic only.
extern "C" void fn_800BAEF0(MTH_tt_Vector3* v, const MTH_tt_Matrix44* m) {
    register MTH_tt_Vector3* _v = v;
    register const MTH_tt_Matrix44* _m = m;
    register float a0, a1, a2, a3, a4, a5;
    asm {
        psq_l a0, 0(_v), 0, 0
        psq_l a2, 0(_m), 0, 0
        psq_l a1, 8(_v), 1, 0
        ps_muls0 a3, a2, a0
        psq_l a2, 16(_m), 0, 0
        psq_l a5, 24(_m), 1, 0
        ps_madds1 a4, a2, a0, a3
        psq_l a2, 32(_m), 0, 0
        ps_madds0 a3, a2, a1, a4
        psq_l a4, 8(_m), 1, 0
        ps_merge00 a2, a4, a5
        psq_l a5, 40(_m), 1, 0
        psq_st a3, 0(_v), 0, 0
        ps_mul a4, a0, a2
        ps_mul a2, a1, a5
        ps_sum0 a0, a4, a5, a4
        ps_add a0, a2, a0
        psq_st a0, 8(_v), 1, 0
    }
}

// Negates a vec3 in place.
extern "C" void fn_800BAF3C(MTH_tt_Vector3* v) {
    register MTH_tt_Vector3* _v = v;
    register float b, a;
    asm {
        psq_l a, 0(_v), 0, 0
        lfs b, 8(_v)
        ps_neg a, a
        fneg b, b
        psq_st a, 0(_v), 0, 0
        stfs b, 8(_v)
    }
}

// fn_800BAF58 (0x71C bytes) not attempted in this packet.
extern "C" long fn_800BB674() { return 0x90; }

// Loads a LOO object from the stream of a loader (data pointer ld->p4, owner ld->owner).
extern "C" LOO_Obj* fn_800BB67C(LOO_Loader* ld) {
    void* rd;
    unsigned long len;
    rd = fn_8003101C(lbl_8054DD80, ld, &len, 0, 0, -1);
    if (!rd) return 0;
    LOO_Obj* o = fn_800BA9C4(ld->owner, 0);
    rd = fn_801216E8(o, rd, ld->p4);
    if (!rd) {
        if (o) o->vf0(1);
        return 0;
    }
    o->b20 = fn_8002C964(&rd, 2, 0);
    o->b21 = fn_8002C964(&rd, 2, 0);
    o->b22 = fn_8002C964(&rd, 2, 0);
    o->b23 = fn_8002C964(&rd, 2, 0);
    o->p24 = (void*)fn_8002CCDC(&rd, 2, 0, 0);
    o->w28 = fn_8002CCDC(&rd, 2, 0, 0);
    o->b2C = fn_8002C964(&rd, 2, 0);
    o->f30 = fn_8002CE54(&rd, 2, 0);
    o->f34 = fn_8002CE54(&rd, 2, 0);
    o->f38 = fn_8002CE54(&rd, 2, 0);
    o->f3C = fn_8002CE54(&rd, 2, 0);
    fn_8002CE84(&o->v40, &rd, 2, 0);
    o->v4C.x = fn_80038438(o->f30);
    o->v4C.y = fn_80038438(o->f34);
    o->v4C.z = fn_80038438(o->f38);
    float zero = lbl_8054F060;
    o->v58.z = zero;
    o->v58.y = zero;
    o->v58.x = zero;
    o->w70 = 0;
    if (o->b20 != 1) fn_8006D598("[LOO]WAR0000 : Look at modifier with bad mode [$k%x], See Look at modifier help for more information\n");
    fn_801217E8(o, ld->p4);
    return o;
}
