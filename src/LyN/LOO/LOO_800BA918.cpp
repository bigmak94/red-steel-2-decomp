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
extern "C" void fn_80120F5C(LOO_Obj* self, long flag);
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
extern "C" LOO_Obj* fn_800BA918(LOO_Obj* self) {
    fn_80120F20(self);
    *(char**)self = lbl_8044B448;
    self->kind = 0x10;
    self->b20 = 1;
    self->b21 = 0;
    self->b22 = 0;
    self->b23 = 0;
    self->p24 = 0;
    self->w28 = 1;
    self->b2C = 0;
    self->f30 = 0.0f;
    self->f34 = 0.0f;
    self->f38 = 0.0f;
    self->f3C = 1.0f;
    fn_8001594C(&self->v40);
    self->v4C.x = 1.0f;
    self->v4C.y = 1.0f;
    self->v4C.z = 1.0f;
    fn_8001594C(&self->v58);
    self->w70 = 0;
    return self;
}

// Returns obj, creating it from the K3D heap when obj is null; stores owner in obj->owner
// (same shape as GZ::spo_GetNewGZInstance).
extern "C" LOO_Obj* fn_800BA9C4(OBJ* owner, LOO_Obj* obj) {
    LOO_Obj* p;
    if (obj != 0) {
        p = obj;
    } else {
        unsigned long* tab = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx = tab ? tab[*(unsigned long*)(heap + 0x388)] : 0;
        void* user = *(void**)(heap + idx * 0x2c + 0x3c);
        p = (LOO_Obj*)fn_800400DC(heap, 0x74, user);
        if (p) p = fn_800BA918(p);
    }
    p->owner = owner;
    return p;
}

extern "C" LOO_Obj* fn_800BAA58(void* x, OBJ* owner, LOO_Obj* obj) {
    return fn_800BA9C4(owner, obj);
}

extern "C" void fn_800BAA64(LOO_Obj* self, void* p, unsigned long flag) {
    if (flag == 0) {
        fn_80120F5C(self, (long)p);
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

// Orients the owner towards the target object p24: builds a rotation from the owner->target direction
// (b22 = aimed axis 0/1/2 = X/Y/Z, 3..5 = same axis negated) and either re-orthonormalises the current
// rotation (b21 == 0) or rebuilds it with the target's Z row as reference (b21 == 1). With a parent node
// (owner+8) the direction and reference are brought into the parent space first.
inline MTH_tt_Vector3* LOO_WorldPos(void* o) { return &fn_8006D108(o, 1, 1)->pos; }

// Row i of a MTH_tt_Matrix44 as a vector (rows 0/1/2 = X/Y/Z axes); a macro, a local pointer changes the code.
#define LOO_M_Row(mat, i) ((MTH_tt_Vector3*)(mat).m[i])

extern "C" void fn_800BAC20(LOO_Obj* self) {
    if (self->w28 == 0) return;
    char* node = *(char**)((char*)self->owner + 8);
    long hasNode = node != 0;
    MTH_tt_TrMatrix inv;
    MTH_tt_Matrix44 m;
    MTH_tt_Vector3 dir, up;
    MTH_tt_TrMatrix* mat;
    if (hasNode) {
        mat = *(MTH_tt_TrMatrix**)(node + 0xc);
        MTH_TrMatrixInvert(&inv, fn_8006D108(*(void**)(node + 4), 1, 1));
    } else {
        mat = fn_8006D108(self->owner, 1, 1);
    }
    fn_80036CC0(&m, mat->m2);
    mat = fn_8006D108(self->owner, 1, 1);
    // (nested if/else-returns reproduce the target's dead "b end" blocks)
    if (self->b20 <= 1) {
        if (self->p24 == 0 || self->p24 == (void*)self->owner) {
            return;
        } else {
            MTH_tt_TrMatrix* tgt = fn_8006D108(self->p24, 1, 1);
            fn_80010CE0(&dir, LOO_WorldPos(self->p24), &mat->pos);  // owner -> target
            MTH_M_VecCopy(&up, (MTH_tt_Vector3*)tgt->m2[2]);        // target's Z row
        }
    } else {
        return;
    }
    if (hasNode) {
        fn_800BAEF0(&dir, (const MTH_tt_Matrix44*)&inv);
        fn_800BAEF0(&up, (const MTH_tt_Matrix44*)&inv);
    }
    if ((unsigned long)(self->b22 - 3) <= 2) fn_800BAF3C(&dir);
    switch (self->b21) {
    case 0:
        switch (self->b22) {
        case 0: case 3:
            MTH_Vec3CrossProduct(LOO_M_Row(m, 1), LOO_M_Row(m, 2), &dir);
            fn_80033584(LOO_M_Row(m, 1), LOO_M_Row(m, 1));
            MTH_Vec3CrossProduct(LOO_M_Row(m, 0), LOO_M_Row(m, 1), LOO_M_Row(m, 2));
            break;
        case 1: case 4:
            MTH_Vec3CrossProduct(LOO_M_Row(m, 0), &dir, LOO_M_Row(m, 2));
            fn_80033584(LOO_M_Row(m, 0), LOO_M_Row(m, 0));
            MTH_Vec3CrossProduct(LOO_M_Row(m, 1), LOO_M_Row(m, 2), LOO_M_Row(m, 0));
            break;
        case 2: case 5:
            MTH_Vec3CrossProduct(LOO_M_Row(m, 0), LOO_M_Row(m, 1), &dir);
            fn_80033584(LOO_M_Row(m, 0), LOO_M_Row(m, 0));
            MTH_Vec3CrossProduct(LOO_M_Row(m, 2), LOO_M_Row(m, 0), LOO_M_Row(m, 1));
            break;
        }
        break;
    case 1:
        switch (self->b22) {
        case 0: case 3:
            MTH_Matrix44MakeRotUsingX(&m, &dir, &up);
            break;
        case 1: case 4:
            fn_80038654(&m, &dir, &up);
            break;
        case 2: case 5:
            MTH_Matrix44MakeRotUsingZ(&m, &dir, &up);
            break;
        }
        break;
    }
    if (hasNode) self->owner->SetLocalMatrixRotation(&m);
    else fn_8010FF28(self->owner, &m, 1, 1);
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

// Vector helpers of the smooth look-at below (paired-single copies/adds in the target).
inline void LOO_VecCopy(register MTH_tt_Vector3* d, register const MTH_tt_Vector3* s) {
    register float xy, z;
    asm {
        psq_l xy, 0(s), 0, 0
        psq_l z, 8(s), 1, 0
        psq_st xy, 0(d), 0, 0
        psq_st z, 8(d), 1, 0
    }
}
// Asm operands must be register variables: an explicit f0/f1 in an asm block reserves that register for the
// whole function and moves every compiler float temporary to f2/f3. Declaration order picks f0/f1.
#define LOO_M_VecAdd(d, a, b) {                                                                                    \
    register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _a = (a);                                    \
    register const MTH_tt_Vector3* _b = (b); register float _y, _x;                                                \
    asm { psq_l _x, 0(_a), 0, 0; psq_l _y, 0(_b), 0, 0; ps_add _y, _x, _y; psq_st _y, 0(_d), 0, 0;                \
          psq_l _x, 8(_a), 1, 0; psq_l _y, 8(_b), 1, 0; ps_add _y, _x, _y; psq_st _y, 8(_d), 1, 0 } }
#define LOO_M_VecCopy(d, s) {                                                                                      \
    register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _v;                 \
    asm { psq_l _v, 0(_s), 0, 0; psq_st _v, 0(_d), 0, 0; psq_l _v, 8(_s), 1, 0; psq_st _v, 8(_d), 1, 0 } }

extern const MTH_tt_Vector3 lbl_804241E8;                   // (1, 0, 0)
extern const MTH_tt_Vector3 lbl_804241F4;                   // (0, 1, 0)
extern const MTH_tt_Vector3 lbl_80424200;                   // (0, 0, 1)
extern "C" void fn_8003A7FC(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);     // out = -in
unsigned long MTH_b_Vec3Null(const MTH_tt_Vector3* v);
long MTH_b_Vec3NullEpsilon(const MTH_tt_Vector3* v, float eps);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3Rotate(MTH_tt_Vector3* out, const MTH_tt_Vector3* v, float angle, const MTH_tt_Vector3* axis);
void MTH_Vec3BlendRotate(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float t);

// Smooth look-at (mode w28 == 0): aims axis b22 of the owner at target p24 (+ offset v40). v4C.x/y/z = fn_80038438
// (presumably cos) of the angles f30/f34/f38 (loader). With a parent node and f30 or f38 set, the aim is measured
// against the parent axis b2C (0..2 = -X/-Y/-Z, 3..5 = +X/+Y/+Z): f30 = cone (outside: stop tracking this frame),
// f34 = max angle (the aim is rotated back by f34 towards the axis), f38 = lock angle (w70: keep the last direction
// v58 while the aim stays within it). f3C in ]0,1[ blends from the last direction towards the new one
// (MTH_Vec3BlendRotate); without a target it keeps easing until the change is < 0.01. v64 = target's Z row,
// the up reference for b21 == 1; v58 = last applied direction.
extern "C" void fn_800BAF58(LOO_Obj* self) {
    if (self->w28 != 0) return;
    if (self->p24 == 0 && MTH_b_Vec3Null(&self->v58)) return;
    long hasTarget = self->p24 != 0;
    MTH_tt_TrMatrix* mat = fn_8006D108(self->owner, 1, 1);
    char* node = *(char**)((char*)self->owner + 8);
    long hasNode = node != 0;
    MTH_tt_TrMatrix inv;
    MTH_tt_Matrix44 m;
    MTH_tt_Vector3 dir, cur, sum, ref, ndir, diff, nlock, side, from;
    if (hasNode) {
        mat = node ? *(MTH_tt_TrMatrix**)(node + 0xc) : 0;
        MTH_TrMatrixInvert(&inv, fn_8006D108(*(void**)(node + 4), 1, 1));
    }
    fn_80036CC0(&m, mat->m2);
    switch (self->b22) {
    case 0: case 3:
        LOO_VecCopy(&cur, LOO_M_Row(m, 0));
        break;
    case 1: case 4:
        LOO_VecCopy(&cur, LOO_M_Row(m, 1));
        break;
    case 2: case 5:
        LOO_VecCopy(&cur, LOO_M_Row(m, 2));
        break;
    }
    if (!hasTarget) {
        fn_8001594C(&dir);
    } else {
        MTH_tt_TrMatrix* tgt = fn_8006D108(self->p24, 1, 1);
        LOO_M_VecAdd(&sum, &self->v40, &tgt->pos);
        fn_80010CE0(&dir, &sum, &fn_8006D108(self->owner, 1, 1)->pos);
        LOO_M_VecCopy(&self->v64, (MTH_tt_Vector3*)fn_8006D108(self->p24, 1, 1)->m2[2]);
        if (hasNode) {
            fn_800BAEF0(&dir, (const MTH_tt_Matrix44*)&inv);
            fn_800BAEF0(&self->v64, (const MTH_tt_Matrix44*)&inv);
        }
        if ((unsigned long)(self->b22 - 3) <= 2) fn_800BAF3C(&dir);
        float dot = 1.0f;
        if (hasNode && (self->f30 != 0.0f || self->f38 != 0.0f)) {
            switch (self->b2C) {
            case 0: fn_8003A7FC(&ref, &lbl_804241E8); break;
            case 3: LOO_VecCopy(&ref, &lbl_804241E8); break;
            case 1: fn_8003A7FC(&ref, &lbl_804241F4); break;
            case 4: LOO_VecCopy(&ref, &lbl_804241F4); break;
            case 2: fn_8003A7FC(&ref, &lbl_80424200); break;
            case 5: LOO_VecCopy(&ref, &lbl_80424200); break;
            }
            fn_80033584(&ndir, &dir);
            dot = MTH_f32_Vec3DotProduct(&ref, &ndir);
            if (self->f30 != 0.0f && dot < self->v4C.x) hasTarget = 0;
        }
        if (hasTarget && self->f38 != 0.0f) {
            long test;
            if (MTH_b_Vec3Null(&self->v58) == 1) {
                test = 1;
                if (hasNode) {
                    LOO_M_VecCopy(&self->v58, &ref);
                } else {
                    LOO_M_VecCopy(&self->v58, &cur);
                }
            } else if (self->w70 != 0) {
                test = 1;
            } else {
                fn_80010CE0(&diff, &dir, &self->v58);
                test = MTH_b_Vec3NullEpsilon(&diff, 0.05f) == 1;
            }
            if (test) {
                fn_80033584(&nlock, &self->v58);
                self->w70 = MTH_f32_Vec3DotProduct(&nlock, &ndir) >= self->v4C.z;
            }
            if (self->w70) {
                LOO_M_VecCopy(&dir, &self->v58);
            } else if (self->f34 != 0.0f && dot < self->v4C.y) {
                MTH_Vec3CrossProduct(&side, &ref, &dir);
                MTH_Vec3Rotate(&dir, &ref, -self->f34, &side);
            }
        }
    }
    if (self->f3C > 0.0f && self->f3C < 1.0f) {
        if (!hasTarget || MTH_b_Vec3Null(&dir)) {
            LOO_VecCopy(&from, &cur);
        } else {
            LOO_VecCopy(&from, &dir);
        }
        if (!MTH_b_Vec3Null(&self->v58)) LOO_M_VecCopy(&cur, &self->v58);
        MTH_Vec3BlendRotate(&dir, &cur, &from, self->f3C);
        if (!hasTarget) {
            fn_80010CE0(&cur, &dir, &from);
            if (MTH_b_Vec3NullEpsilon(&cur, 0.01f) == 0) {
                hasTarget = 1;
            } else {
                fn_8001594C(&self->v58);
            }
        }
    }
    if (hasTarget) {
        switch (self->b21) {
        case 0:
            switch (self->b22) {
            case 0: case 3:
                MTH_Vec3CrossProduct(LOO_M_Row(m, 1), LOO_M_Row(m, 2), &dir);
                fn_80033584(LOO_M_Row(m, 1), LOO_M_Row(m, 1));
                MTH_Vec3CrossProduct(LOO_M_Row(m, 0), LOO_M_Row(m, 1), LOO_M_Row(m, 2));
                break;
            case 1: case 4:
                MTH_Vec3CrossProduct(LOO_M_Row(m, 0), &dir, LOO_M_Row(m, 2));
                fn_80033584(LOO_M_Row(m, 0), LOO_M_Row(m, 0));
                MTH_Vec3CrossProduct(LOO_M_Row(m, 1), LOO_M_Row(m, 2), LOO_M_Row(m, 0));
                break;
            case 2: case 5:
                MTH_Vec3CrossProduct(LOO_M_Row(m, 0), LOO_M_Row(m, 1), &dir);
                fn_80033584(LOO_M_Row(m, 0), LOO_M_Row(m, 0));
                MTH_Vec3CrossProduct(LOO_M_Row(m, 2), LOO_M_Row(m, 0), LOO_M_Row(m, 1));
                break;
            }
            break;
        case 1:
            switch (self->b22) {
            case 0: case 3:
                MTH_Matrix44MakeRotUsingX(&m, &dir, &self->v64);
                break;
            case 1: case 4:
                fn_80038654(&m, &dir, &self->v64);
                break;
            case 2: case 5:
                MTH_Matrix44MakeRotUsingZ(&m, &dir, &self->v64);
                break;
            }
            break;
        }
        if (hasNode) self->owner->SetLocalMatrixRotation(&m);
        else fn_8010FF28(self->owner, &m, 1, 1);
        fn_8006D108(self->owner, 1, 1);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&self->v58, &dir);
    }
}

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
