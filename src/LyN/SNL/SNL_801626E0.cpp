// Flexi engine 0x801626E0-0x80165140 (packet D0516): FlexArr (kind 2 / 5 record array, 0x14-byte records) resize
// and stream loader, the Flexi record (stride 0x94) initialisers and the matrix / ponderation helpers.
// Layouts (raw offsets, from the asm; the Flexi_Base header is shared with SNL_80161948.cpp):
//   Flexi_Base: +0x0A u16 type, +0x20 kind, +0x24 n (record count), +0x28 FlexRec* recs (stride 0x94), +0x2C aux.
//   aux (FlexArr, 0x14 bytes): +0x00 u32 count, +0x04 record array, +0x08 u32, +0x0C u8.
//   FlexArr record (0x14 bytes): +0x00 u8, +0x08 / +0x0C / +0x10 float.
#include "LyN/lyn.h"

struct MDF;
struct MTH_tt_TrMatrix { char m[0x90]; };
struct OBJ_Link { char p0[4]; char* p4; char p8[4]; MTH_tt_TrMatrix* mC; };
// OBJ (the FlexRec link X): +0x00 base pointer (matrix block at +0x80), +0x08 OBJ_Link* link8, +0x14 / +0x18 flags.
struct OBJ {
    char* p0;
    char p4[4];
    OBJ_Link* link8;
    char p0c[8];
    unsigned long f14;
    unsigned long f18;
    void SetMatrix(const MTH_tt_TrMatrix*, unsigned long, unsigned long);
    void RestoreMatrixFromInit();
};
// FlexRec (stride 0x94): +0x00 matrix, +0x90 OBJ* link X.

extern char lbl_804A807C[0x480];                         // engine heap
extern float lbl_8054F060;                               // 0.0f
extern float lbl_8054F078;                               // 1.0f

extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void* fn_800404E8(void*, void*, unsigned long);
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);
extern "C" unsigned char fn_8002C964(void*, long, long);
extern "C" float fn_8002CE54(void*, long, long);
extern "C" unsigned short fn_8002CC1C(void*, long, long);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void* memcpy(void*, const void*, unsigned long);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
int MTH_b_Vec3Null(const MTH_tt_Vector3* v);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3NormalizeEqual(MTH_tt_Vector3* v);
extern "C" void fn_80015FD4(void*, void*, float);
extern "C" void fn_80017540(void*, float, float, float);
extern "C" float fn_80016250(float);
extern "C" void fn_80036CC0(void*, void*);
extern "C" void fn_8003A818(void*, void*);
extern float lbl_8054F238;
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* d, const MTH_tt_Matrix44* m);
void MTH_Matrix44Mul33(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
extern "C" void* fn_8006D108(void*, long, long);
extern "C" void fn_8001594C(void*);
extern "C" void fn_8002CE84(void*, void*, long, long);
extern "C" void fn_801109FC(void*, long, long);
extern "C" void fn_80010CE0(void*, void*, void*);
extern "C" float PSVECMag(const void*);
extern float lbl_8054DBB8;
extern float lbl_8054F1F4;
extern float lbl_8054F0DC;
extern float lbl_8054F060;
extern float lbl_8054F078;
extern float lbl_8054F238;
extern "C" float fn_80085FD0(float, float, float);
extern "C" void fn_800381D8(void*, float, void*);
extern "C" void fn_80038654(void*, const void*, const void*);
void MTH_Matrix44MakeRotUsingX(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44MakeRotUsingZ(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44RotateAroundLocalZAxis(MTH_tt_Matrix44* m, float a);
void MTH_Matrix44RotateAroundLocalXAxis(MTH_tt_Matrix44* m, float a);
extern float lbl_8054F34C;
void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);
void MTH_Vec3BlendRotate(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float t);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80033584(void*, const void*);
void MTH_Matrix44Blend(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b, float t);
void MTH_TrMatrixOrientTo(MTH_tt_TrMatrix* d, const MTH_tt_Vector3* v, unsigned long mode);
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m);

struct Flexi_Base {
    void* vptr;                                          // +0x00
    char p4[6];
    unsigned short type;                                 // +0x0A
    char p0c[0x0C];
    OBJ* root;                                           // +0x18
    char p1c[4];
    unsigned long kind;                                  // +0x20
    unsigned long n;                                     // +0x24
    char* recs;                                          // +0x28
    char* aux;                                           // +0x2C
};

struct FlexArr {
    unsigned long count;                                 // +0x00
    char* data;                                          // +0x04
    unsigned long u8;                                    // +0x08
    unsigned char u12;                                   // +0x0C
};

struct FlexArrRec {
    unsigned char b0;                                    // +0x00
    char p1[7];
    float f8;                                            // +0x08
    float fC;                                            // +0x0C
    float f10;                                           // +0x10
};

// Paired-single vector copies (*d = *s) through register variables, the engine's inline copy macros: FLEXI_VCOPY loads
// both halves before storing (two f registers), FLEXI_VCOPY1 goes through one register. MTH_M_VecCopy names f0, which
// keeps the compiler's own floats out of f0 in the whole function.
#define FLEXI_VCOPY(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _z, _xy; \
    asm { psq_l _xy, 0(_s), 0, 0; psq_l _z, 8(_s), 1, 0; psq_st _xy, 0(_d), 0, 0; psq_st _z, 8(_d), 1, 0 } }
#define FLEXI_VCOPY1(d, s) { register MTH_tt_Vector3* _d; register const MTH_tt_Vector3* _s = (s); register float _v; _d = (d); \
    asm { psq_l _v, 0(_s), 0, 0; psq_st _v, 0(_d), 0, 0; psq_l _v, 8(_s), 1, 0; psq_st _v, 8(_d), 1, 0 } }

// Resizes the FlexArr record array to n entries (n == 0 frees it); new records from n_old get b0 = 7, floats 1.
extern "C" void fn_801626E0(Flexi_Base* self, long n) {
    if (n == 0) {
        fn_800403C4(lbl_804A807C, ((FlexArr*)self->aux)->data);
        ((FlexArr*)self->aux)->data = 0;
        return;
    }
    if (((FlexArr*)self->aux)->count == (unsigned long)n) return;
    ((FlexArr*)self->aux)->count = n;
    ((FlexArr*)self->aux)->data = (char*)fn_800404E8(lbl_804A807C, ((FlexArr*)self->aux)->data,
                                                    ((FlexArr*)self->aux)->count * 0x14);
    for (unsigned long i = self->n; i < ((FlexArr*)self->aux)->count; i++) {
        ((FlexArrRec*)((FlexArr*)self->aux)->data)[i].b0 = 7;
        ((FlexArrRec*)((FlexArr*)self->aux)->data)[i].f8 = 1.0f;
        ((FlexArrRec*)((FlexArr*)self->aux)->data)[i].fC = 1.0f;
        ((FlexArrRec*)((FlexArr*)self->aux)->data)[i].f10 = 1.0f;
    }
}

struct FLEXI_Mat_ { char p0[0x80]; MTH_tt_Vector3 pos; };
inline MTH_tt_Vector3* FLEXI_WorldPos(char* o) { return &((FLEXI_Mat_*)fn_8006D108(o, 1, 1))->pos; }
inline MTH_tt_Vector3* FLEXI_CurPos(char* o) { return &((FLEXI_Mat_*)fn_8006D108(o, 1, 0))->pos; }
#define FA ((FlexArr*)self->aux)
#define FREC(i) (((FlexArrRec*)FA->data)[i])
#define RECX(i) (*(char**)(self->recs + (i) * 0x94 + 0x90))

// Blends the record matrices into one TrMatrix. Three passes over the records whose link X is set, each selected by
// one flag bit of the FlexArr record byte (1: position lerp into v14, 2: Matrix44 Blend into mE0, 4: 3x3 lerp into
// m60); the first matching record seeds each pass. The result gets the translation at +0x80, the flags word at +0x8C
// (bit 0 = blended rotation) and, when flag 0x10000 is set, an orientation at record aux+8 (mode aux+0xC).
// Paired-single blocks (engine vector macros): copy M.pos into v14; in pass 1 v8 = M.pos - v14, v14 += v8 * t (xy in
// the asm block, z as plain C). Each pass is a weighted running average: t = wj / (w + wj), w += wj.
extern "C" void fn_801627D0(Flexi_Base* self) {
    MTH_tt_TrMatrix T;
    MTH_tt_Matrix44 mE0;
    MTH_tt_Matrix44 mA0;
    MTH_tt_Matrix44 m60;
    MTH_tt_Matrix44 m20;
    MTH_tt_Vector3 v14;
    MTH_tt_Vector3 v8;
    register float wj, w, t;
    register float v, a, m, d, z14, z8;
    unsigned long sel, idx;
    if (self->n < 2) return;
    if (self->recs == 0 || RECX(0) == 0 || RECX(1) == 0) return;
    memset(&T, 0, 0x90);
    ((float*)(T.m + 0x40))[0] = ((float*)(T.m + 0x40))[5] = ((float*)(T.m + 0x40))[10] = ((float*)(T.m + 0x40))[15] = 1.0f;
    ((float*)T.m)[0] = ((float*)T.m)[5] = ((float*)T.m)[10] = ((float*)T.m)[15] = 1.0f;
    v14.x = v14.y = v14.z = 0.0f;
    MTH_Matrix44SetIdentity(&mE0);
    MTH_Matrix44SetIdentity(&m60);

    // pass 1: positions (flag 1)
    sel = (unsigned long)-1;
    for (idx = 0; idx < FA->count && sel == (unsigned long)-1; idx++) {
        if (RECX(idx) != 0 && (FREC(idx).b0 & 1)) sel = idx;
    }
    if (sel != (unsigned long)-1) {
        register float w1, wj1;
        w1 = FREC(sel).f8;
        {
            register char* M = (char*)fn_8006D108(RECX(sel), 1, 1);
            register MTH_tt_Vector3* pv = &v14;
            register float z, xy;
            asm {
                psq_l xy, 0x80(M), 0, 0
                psq_l z, 0x88(M), 1, 0
                psq_st xy, 0(pv), 0, 0
                psq_st z, 8(pv), 1, 0
            }
        }
        for (; idx < FA->count; idx++) {
            char* X = RECX(idx);
            if (X != 0 && (FREC(idx).b0 & 1)) {
                wj1 = FREC(idx).f8;
                t = wj1 / (wj1 + w1);
                register char* mj = (char*)fn_8006D108(X, 1, 1);
                w1 = w1 + wj1;
                register MTH_tt_Vector3* pv = &v14;
                register MTH_tt_Vector3* pd = &v8;
                asm {
                    psq_l a, 0x88(mj), 1, 0
                    psq_l v, 0x8(pv), 1, 0
                    psq_l m, 0x80(mj), 0, 0
                    ps_sub d, a, v
                    psq_l v, 0x0(pv), 0, 0
                    ps_sub a, m, v
                    psq_st d, 0x8(pd), 1, 0
                    psq_st a, 0x0(pd), 0, 0
                    ps_madds0 v, a, t, v
                    psq_st v, 0x0(pv), 0, 0
                }
                z14 = v14.z;
                z8 = v8.z;
                z14 += z8 * t;
                v14.z = z14;
            }
        }
    }

    // pass 2: matrices (flag 2)
    sel = (unsigned long)-1;
    for (idx = 0; idx < FA->count && sel == (unsigned long)-1; idx++) {
        if (RECX(idx) != 0 && (FREC(idx).b0 & 2)) sel = idx;
    }
    if (sel != (unsigned long)-1) {
        w = FREC(sel).fC;
        fn_80036CC0(&mE0, (char*)fn_8006D108(RECX(sel), 1, 1) + 0x40);
        for (; idx < FA->count; idx++) {
            if (RECX(idx) != 0 && (FREC(idx).b0 & 2)) {
                fn_80036CC0(&mA0, &mE0);
                wj = FREC(idx).fC;
                t = wj / (wj + w);
                MTH_Matrix44Blend(&mE0, &mA0, (MTH_tt_Matrix44*)((char*)fn_8006D108(RECX(idx), 1, 1) + 0x40), t);
                w = w + wj;
            }
        }
    }

    // pass 3: 3x3 rotation lerp (flag 4)
    sel = (unsigned long)-1;
    for (idx = 0; idx < FA->count && sel == (unsigned long)-1; idx++) {
        if (RECX(idx) != 0 && (FREC(idx).b0 & 4)) sel = idx;
    }
    if (sel != (unsigned long)-1) {
        w = FREC(sel).f10;
        fn_8003A818(&m60, fn_8006D108(RECX(sel), 1, 1));
        for (; idx < FA->count; idx++) {
            char* X = RECX(idx);
            if (X != 0 && (FREC(idx).b0 & 4)) {
                fn_8003A818(&m20, fn_8006D108(X, 1, 1));
                wj = FREC(idx).f10;
                t = wj / (wj + w);
                m60.m[0][0] = fn_80085FD0(m60.m[0][0], m20.m[0][0], t);
                m60.m[0][1] = fn_80085FD0(m60.m[0][1], m20.m[0][1], t);
                m60.m[0][2] = fn_80085FD0(m60.m[0][2], m20.m[0][2], t);
                m60.m[1][0] = fn_80085FD0(m60.m[1][0], m20.m[1][0], t);
                m60.m[1][1] = fn_80085FD0(m60.m[1][1], m20.m[1][1], t);
                m60.m[1][2] = fn_80085FD0(m60.m[1][2], m20.m[1][2], t);
                m60.m[2][0] = fn_80085FD0(m60.m[2][0], m20.m[2][0], t);
                m60.m[2][1] = fn_80085FD0(m60.m[2][1], m20.m[2][1], t);
                m60.m[2][2] = fn_80085FD0(m60.m[2][2], m20.m[2][2], t);
                w = w + wj;
            }
        }
    }

    {
        register MTH_tt_Vector3* s = &v14;
        register MTH_tt_Vector3* d = (MTH_tt_Vector3*)(T.m + 0x80);
        register float xy, z;
        asm {
            psq_l xy, 0(s), 0, 0
            psq_l z, 8(s), 1, 0
            psq_st xy, 0(d), 0, 0
            psq_st z, 8(d), 1, 0
        }
    }
    MTH_TrMatrixSetRotation(&T, &mE0);
    if (fn_80016250(m60.m[0][0] - lbl_8054F078) < lbl_8054F238 &&
        fn_80016250(m60.m[1][1] - lbl_8054F078) < lbl_8054F238 &&
        fn_80016250(m60.m[2][2] - lbl_8054F078) < lbl_8054F238 &&
        fn_80016250(m60.m[0][1]) < lbl_8054F238 && fn_80016250(m60.m[0][2]) < lbl_8054F238 &&
        fn_80016250(m60.m[1][0]) < lbl_8054F238 && fn_80016250(m60.m[1][2]) < lbl_8054F238 &&
        fn_80016250(m60.m[2][0]) < lbl_8054F238 && fn_80016250(m60.m[2][1]) < lbl_8054F238) {
        fn_80036CC0(&T, T.m + 0x40);
        *(unsigned long*)(T.m + 0x8C) &= 0xFFFFFFFE;
    } else {
        MTH_Matrix44Mul33((MTH_tt_Matrix44*)&T, &m60, (MTH_tt_Matrix44*)(T.m + 0x40));
        *(unsigned long*)(T.m + 0x8C) |= 1;
    }

    if (*(unsigned long*)((char*)self + 4) & 0x10000) {
        if (FA->u8 < self->n) {
            char* X = RECX(FA->u8);
            if (X != 0) {
                switch (FA->u12) {
                case 0:
                    MTH_TrMatrixOrientTo(&T, FLEXI_WorldPos(X), 0);
                    break;
                case 1:
                    MTH_TrMatrixOrientTo(&T, FLEXI_WorldPos(X), 1);
                    break;
                case 2:
                    MTH_TrMatrixOrientTo(&T, FLEXI_WorldPos(X), 2);
                    break;
                }
            }
        }
    }
    self->root->SetMatrix(&T, 1, 1);
}
#undef FA
#undef FREC
#undef RECX

// Reads a FlexArr from the stream (passed by address to the reader); returns the advanced stream position.
extern "C" long fn_80162F44(Flexi_Base* self, long stream) {
    long sp8 = stream;
    self->aux = (char*)fn_8001CBD8(lbl_804A807C, 0x14);
    ((FlexArr*)self->aux)->count = fn_8002CCDC(&sp8, 2, 0, 0);
    if (((FlexArr*)self->aux)->count != 0) {
        ((FlexArr*)self->aux)->data = (char*)fn_8001CBD8(lbl_804A807C, ((FlexArr*)self->aux)->count * 0x14);
        for (unsigned long i = 0; i < ((FlexArr*)self->aux)->count; i++) {
            FlexArrRec* r = &((FlexArrRec*)((FlexArr*)self->aux)->data)[i];
            r->b0 = fn_8002C964(&sp8, 2, 0);
            r->f8 = fn_8002CE54(&sp8, 2, 0);
            r->fC = fn_8002CE54(&sp8, 2, 0);
            r->f10 = fn_8002CE54(&sp8, 2, 0);
        }
    } else {
        ((FlexArr*)self->aux)->data = 0;
    }
    ((FlexArr*)self->aux)->u8 = fn_8002CCDC(&sp8, 2, 0, 0);
    ((FlexArr*)self->aux)->u12 = fn_8002C964(&sp8, 2, 0);
    return sp8;
}

// Frees the five optional pointer blocks of aux (+0x34, +0x38, +0x40, +0x3C, +0x54) and then the aux block itself.
extern "C" void fn_80163084(Flexi_Base* self) {
    if (*(char**)(self->aux + 0x34) != 0) fn_800403C4(lbl_804A807C, *(char**)(self->aux + 0x34));
    if (*(char**)(self->aux + 0x38) != 0) fn_800403C4(lbl_804A807C, *(char**)(self->aux + 0x38));
    if (*(char**)(self->aux + 0x40) != 0) fn_800403C4(lbl_804A807C, *(char**)(self->aux + 0x40));
    if (*(char**)(self->aux + 0x3C) != 0) fn_800403C4(lbl_804A807C, *(char**)(self->aux + 0x3C));
    if (*(char**)(self->aux + 0x54) != 0) fn_800403C4(lbl_804A807C, *(char**)(self->aux + 0x54));
    fn_800403C4(lbl_804A807C, self->aux);
}

// Clones the aux block of self into dst: the 0x60-byte block, then fresh 0xC / 0xC / 0xC / 0x90 / n-byte blocks at
// +0x34 / +0x38 / +0x3C / +0x40 / +0x54 with their contents copied.
extern "C" void fn_80163148(Flexi_Base* self, Flexi_Base* dst) {
    dst->aux = (char*)fn_8001CBD8(lbl_804A807C, 0x60);
    memcpy(dst->aux, self->aux, 0x60);
    *(char**)(dst->aux + 0x34) = (char*)fn_8001CBD8(lbl_804A807C, 0xC);
    *(char**)(dst->aux + 0x38) = (char*)fn_8001CBD8(lbl_804A807C, 0xC);
    *(char**)(dst->aux + 0x3C) = (char*)fn_8001CBD8(lbl_804A807C, 0xC);
    *(char**)(dst->aux + 0x40) = (char*)fn_8001CBD8(lbl_804A807C, 0x90);
    *(char**)(dst->aux + 0x54) = (char*)fn_8001CBD8(lbl_804A807C, self->n);
    memcpy(*(char**)(dst->aux + 0x54), *(char**)(self->aux + 0x54), self->n);
    memcpy(*(char**)(dst->aux + 0x34), *(char**)(self->aux + 0x34), 0xC);
    memcpy(*(char**)(dst->aux + 0x38), *(char**)(self->aux + 0x38), 0xC);
    memcpy(*(char**)(dst->aux + 0x3C), *(char**)(self->aux + 0x3C), 0xC);
    memcpy(*(char**)(dst->aux + 0x40), *(char**)(self->aux + 0x40), 0x90);
}

// Resizes the aux arrays to n entries: +0x34 / +0x38 / +0x3C hold 0xC-byte records, +0x40 holds 0x90-byte records,
// +0x54 a byte array sized by the count at +0x58. n == 0 frees them all; the grown tails are zeroed.
extern "C" void fn_80163270(Flexi_Base* self, long n) {
    if (n == 0) {
        fn_800403C4(lbl_804A807C, *(char**)(self->aux + 0x34));
        fn_800403C4(lbl_804A807C, *(char**)(self->aux + 0x38));
        fn_800403C4(lbl_804A807C, *(char**)(self->aux + 0x40));
        fn_800403C4(lbl_804A807C, *(char**)(self->aux + 0x3C));
        fn_800403C4(lbl_804A807C, *(char**)(self->aux + 0x54));
        *(char**)(self->aux + 0x54) = 0;
        *(char**)(self->aux + 0x34) = 0;
        *(char**)(self->aux + 0x38) = 0;
        *(char**)(self->aux + 0x40) = 0;
        *(char**)(self->aux + 0x3C) = 0;
        return;
    }
    long r28 = n * 0xC;
    *(char**)(self->aux + 0x34) = (char*)fn_800404E8(lbl_804A807C, *(char**)(self->aux + 0x34), r28);
    *(char**)(self->aux + 0x38) = (char*)fn_800404E8(lbl_804A807C, *(char**)(self->aux + 0x38), r28);
    *(char**)(self->aux + 0x40) = (char*)fn_800404E8(lbl_804A807C, *(char**)(self->aux + 0x40), n * 0x90);
    *(char**)(self->aux + 0x3C) = (char*)fn_800404E8(lbl_804A807C, *(char**)(self->aux + 0x3C), r28);
    if ((unsigned long)n != *(unsigned long*)(self->aux + 0x58)) {
        *(char**)(self->aux + 0x54) = (char*)fn_800404E8(lbl_804A807C, *(char**)(self->aux + 0x54), n);
    }
    if ((unsigned long)n > self->n) {
        memset(*(char**)(self->aux + 0x34) + self->n * 0xC, 0, ((unsigned long)n - self->n) * 0xC);
        memset(*(char**)(self->aux + 0x38) + self->n * 0xC, 0, ((unsigned long)n - self->n) * 0xC);
        memset(*(char**)(self->aux + 0x40) + self->n * 0x90, 0, ((unsigned long)n - self->n) * 0x90);
        memset(*(char**)(self->aux + 0x3C) + self->n * 0xC, 0, ((unsigned long)n - self->n) * 0xC);
        if ((unsigned long)n != *(unsigned long*)(self->aux + 0x58)) {
            memset(*(char**)(self->aux + 0x54) + self->n, 0, (unsigned long)n - self->n);
        }
    }
}

// Relaxes the aux point chain: for each of aux+0x45 passes, rebuilds the first-stage vectors of records 1..n-1,
// offsets the points at +0x34 along the segment directions and accumulates them into the 0x90-byte blocks at +0x40.
extern "C" void fn_80163488(Flexi_Base* self) {
    MTH_tt_Vector3 sp14;
    MTH_tt_Vector3 sp8;
    char* m;
    unsigned long j;
    unsigned long cnt;
    unsigned long i;
    char* a;
    float d;
    m = (char*)fn_8006D108(*(char**)(self->recs + 0x90), 1, 1) + 0x80;
    cnt = *(unsigned char*)(self->aux + 0x45);
    while (cnt-- != 0) {
        for (i = 1; i < self->n; i++) {
            fn_8001594C(*(char**)(self->aux + 0x34) + i * 0xC);
        }
        a = m;
        for (j = 1; j < self->n; j++) {
            fn_80010CE0(&sp8, a, *(char**)(self->aux + 0x40) + j * 0x90 + 0x80);
            d = PSVECMag(&sp8) - *(float*)(self->aux + 0xC);
            if (j != 1) {
                if (MTH_b_Vec3Null(&sp8) == 0) MTH_Vec3NormalizeEqual(&sp8);
                fn_80015FD4(&sp14, &sp8, 0.5f * -d);
                MTH_Vec3AddEqual((MTH_tt_Vector3*)(*(char**)(self->aux + 0x34) + (j - 1) * 0xC), &sp14);
                if (MTH_b_Vec3Null(&sp8) == 0) MTH_Vec3NormalizeEqual(&sp8);
                fn_80015FD4(&sp14, &sp8, 0.5f * d);
                MTH_Vec3AddEqual((MTH_tt_Vector3*)(*(char**)(self->aux + 0x34) + j * 0xC), &sp14);
            } else {
                if (MTH_b_Vec3Null(&sp8) == 0) MTH_Vec3NormalizeEqual(&sp8);
                fn_80015FD4(&sp14, &sp8, d);
                MTH_Vec3AddEqual((MTH_tt_Vector3*)(*(char**)(self->aux + 0x34) + j * 0xC), &sp14);
            }
            a = *(char**)(self->aux + 0x40) + j * 0x90 + 0x80;
        }
        for (i = 1; i < self->n; i++) {
            MTH_Vec3AddEqual((MTH_tt_Vector3*)(*(char**)(self->aux + 0x40) + i * 0x90 + 0x80),
                             (const MTH_tt_Vector3*)(*(char**)(self->aux + 0x34) + i * 0xC));
        }
    }
}

// Re-solves the record chain: copies the link matrices into the 0x90 blocks, builds the point chain in aux+0x38 (pass
// B / C from the root block and aux+0x14..0x30 limits), clamps each point against the per-axis limits (flags 0x10000 /
// 0x20000 / 0x40000 pick >= or > compares), runs fn_80163488, then orients every block from the chain differences and
// installs the rotations through the link objects.
#define FLEXI_FLAGS(s) (*(unsigned long*)((char*)(s) + 4))
inline char* FLEXI_BLKRAW(Flexi_Base* s, unsigned long i) { return *(char**)(s->aux + 0x40) + i * 0x90; }
inline float* FLEXI_BLK(Flexi_Base* s, unsigned long i) { return (float*)(FLEXI_BLKRAW(s, i) + 0x80); }
inline float* FLEXI_V38(Flexi_Base* s, unsigned long i) { return (float*)(*(char**)(s->aux + 0x38) + i * 0xC); }
// NONMATCHING: 98.8% logic verified block by block; register allocation only (refvec / loop counters and two clamp address temporaries)
extern "C" void fn_801636BC(Flexi_Base* self) {
    if (self->n == 0) return;
    if (self->recs == 0) return;
    if (*(char**)(self->recs + 0x90) == 0) return;
    if (lbl_8054DBB8 < lbl_8054F1F4) return;
    MTH_tt_Vector3 sp14;
    MTH_tt_Vector3 sp8;
    MTH_tt_Matrix44 sp20;
    char* r27;

    // A: copy each linked record's matrix into its block.
    for (unsigned long i = 1; i < self->n; i++) {
        char* X = *(char**)(self->recs + i * 0x94 + 0x90);
        if (X != 0) {
            char* M = (char*)fn_8006D108(X, 1, 1);
            char* dst = *(char**)(self->aux + 0x40) + i * 0x90;
            if (dst != M) memcpy(dst, M, 0x90);
        }
    }

    // B: running offset sp14 = aux pos * DBB8, added into aux+0x38 and the blocks' vectors copied to aux+0x3C.
    fn_80015FD4(&sp14, self->aux, lbl_8054DBB8);
    for (unsigned long i = 1; i < self->n; i++) {
        MTH_Vec3AddEqual((MTH_tt_Vector3*)(*(char**)(self->aux + 0x38) + i * 0xC), &sp14);
        FLEXI_VCOPY1((MTH_tt_Vector3*)(*(char**)(self->aux + 0x3C) + i * 0xC),
                      (MTH_tt_Vector3*)(*(char**)(self->aux + 0x40) + i * 0x90 + 0x80));
    }

    // C: reference vector from the mode byte at aux+0x44 (root block +0x40 / +0x50 / +0x60, else aux+0x48).
    switch (*(unsigned char*)(self->aux + 0x44)) {
    case 0:
        r27 = (char*)fn_8006D108(*(char**)(self->recs + 0x90), 1, 1) + 0x40;
        break;
    case 1:
        r27 = (char*)fn_8006D108(*(char**)(self->recs + 0x90), 1, 1) + 0x50;
        break;
    case 2:
        r27 = (char*)fn_8006D108(*(char**)(self->recs + 0x90), 1, 1) + 0x60;
        break;
    default:
        r27 = self->aux + 0x48;
        break;
    }
    fn_80015FD4(&sp14, r27, *(float*)(self->aux + 0xC));
    float f31 = *(float*)(self->aux + 0x14);
    float f30 = (f31 * *(float*)(self->aux + 0x10)) / (float)self->n;
    for (unsigned long i = 1; i < self->n; i++) {
        FLEXI_VCOPY1(&sp8, (MTH_tt_Vector3*)r27);
        fn_80015FD4(&sp8, &sp8, -f31);
        MTH_Vec3AddEqual((MTH_tt_Vector3*)(*(char**)(self->aux + 0x38) + i * 0xC), &sp8);
        f31 = f31 - f30;
    }

    // D: clamp each point against the limits and accumulate into the blocks. The flags word is re-read at every test.
    for (unsigned long i = 1; i < self->n; i++) {
        if (((FLEXI_FLAGS(self) & 0x10000) != 0 && FLEXI_BLK(self, i)[0] >= *(float*)(self->aux + 0x1C)) ||
            ((FLEXI_FLAGS(self) & 0x10000) == 0 && FLEXI_BLK(self, i)[0] <= *(float*)(self->aux + 0x1C))) {
            FLEXI_BLK(self, i)[0] = *(float*)(self->aux + 0x1C);
            FLEXI_V38(self, i)[0] = 0.0f;
            FLEXI_V38(self, i)[1] *= *(float*)(self->aux + 0x20);
            FLEXI_V38(self, i)[2] *= *(float*)(self->aux + 0x20);
        }
        if (((FLEXI_FLAGS(self) & 0x20000) != 0 && FLEXI_BLK(self, i)[1] >= *(float*)(self->aux + 0x24)) ||
            ((FLEXI_FLAGS(self) & 0x20000) == 0 && FLEXI_BLK(self, i)[1] <= *(float*)(self->aux + 0x24))) {
            FLEXI_BLK(self, i)[1] = *(float*)(self->aux + 0x24);
            FLEXI_V38(self, i)[0] *= *(float*)(self->aux + 0x28);
            FLEXI_V38(self, i)[1] = 0.0f;
            FLEXI_V38(self, i)[2] *= *(float*)(self->aux + 0x28);
        }
        if (((FLEXI_FLAGS(self) & 0x40000) != 0 && FLEXI_BLK(self, i)[2] >= *(float*)(self->aux + 0x2C)) ||
            ((FLEXI_FLAGS(self) & 0x40000) == 0 && FLEXI_BLK(self, i)[2] <= *(float*)(self->aux + 0x2C))) {
            FLEXI_BLK(self, i)[2] = *(float*)(self->aux + 0x2C);
            FLEXI_V38(self, i)[0] *= *(float*)(self->aux + 0x30);
            FLEXI_V38(self, i)[1] *= *(float*)(self->aux + 0x30);
            FLEXI_V38(self, i)[2] = 0.0f;
        }
        fn_80015FD4(&sp14, FLEXI_V38(self, i), lbl_8054DBB8);
        MTH_Vec3AddEqual((MTH_tt_Vector3*)FLEXI_BLK(self, i), &sp14);
    }

    fn_80163488(self);

    // F: point differences against the blocks' vectors, scaled by 1/DBB8 and aux+0x18.
    for (unsigned long i = 1; i < self->n; i++) {
        fn_80010CE0(FLEXI_V38(self, i), *(char**)(self->aux + 0x40) + i * 0x90 + 0x80, *(char**)(self->aux + 0x3C) + i * 0xC);
        fn_80015FD4(FLEXI_V38(self, i), FLEXI_V38(self, i), 1.0f / lbl_8054DBB8);
        fn_80015FD4(FLEXI_V38(self, i), FLEXI_V38(self, i), *(float*)(self->aux + 0x18));
    }

    // G: orient each block from the chain: a = X0 matrix + 0x80 (first call), prev = X0 matrix (second call).
    char* a = (char*)fn_8006D108(*(char**)(self->recs + 0x90), 1, 1) + 0x80;
    char* prev = (char*)fn_8006D108(*(char**)(self->recs + 0x90), 1, 1);
    for (unsigned long i = 1; i < self->n; i++) {
        fn_80010CE0(&sp14, a, FLEXI_BLKRAW(self, i) + 0x80);
        switch (*(unsigned char*)(self->aux + 0x44)) {
        case 0:
            MTH_Matrix44MakeRotUsingX(&sp20, &sp14, (MTH_tt_Vector3*)(prev + 0x60));
            break;
        case 1:
            fn_80038654(&sp20, &sp14, prev + 0x60);
            break;
        case 2:
            MTH_Matrix44MakeRotUsingZ(&sp20, &sp14, (MTH_tt_Vector3*)(prev + 0x50));
            switch (*(unsigned char*)(*(char**)(self->aux + 0x54) + i)) {
            case 1:
                MTH_Matrix44RotateAroundLocalZAxis(&sp20, lbl_8054F34C);
                MTH_Matrix44RotateAroundLocalXAxis(&sp20, lbl_8054F34C);
                break;
            }
            break;
        case 3:
            fn_800381D8(&sp20, lbl_8054F060, self->aux + 0x48);
            break;
        }
        MTH_TrMatrixSetRotation((MTH_tt_TrMatrix*)FLEXI_BLKRAW(self, i), &sp20);
        prev = FLEXI_BLKRAW(self, i);
        a = prev + 0x80;
    }

    // I: install each linked record's block on its link object.
    for (unsigned long i = 1; i < self->n; i++) {
        OBJ* X = *(OBJ**)(self->recs + i * 0x94 + 0x90);
        if (X != 0) {
            X->SetMatrix((MTH_tt_TrMatrix*)(*(char**)(self->aux + 0x40) + i * 0x90), 1, 1);
        }
    }
}
#undef FLEXI_FLAGS

// Rebuilds the per-record matrices: for records 1..n-1 whose link X has a Y, invert Y's source matrix and
// multiply it into the destination (Y+0xC) with aux+0x40; otherwise set aux+0x40 to identity.
extern "C" void fn_80163DD4(Flexi_Base* self) {
    MTH_tt_TrMatrix sp8;
    if (self->n != 0) {
        if (self->recs != 0 && *(char**)(self->recs + 0x90) != 0 && !(lbl_8054DBB8 < lbl_8054F1F4)) {
            for (unsigned long i = 1; i < self->n; i++) {
                if (((OBJ*)*(char**)(self->recs + i * 0x94 + 0x90))->link8 != 0) {
                    MTH_TrMatrixInvert(&sp8, (MTH_tt_TrMatrix*)fn_8006D108(((OBJ*)*(char**)(self->recs + i * 0x94 + 0x90))->link8->p4, 1, 1));
                    MTH_TrMatrixMul(((OBJ*)*(char**)(self->recs + i * 0x94 + 0x90))->link8->mC,
                                    (MTH_tt_TrMatrix*)(*(char**)(self->aux + 0x40) + i * 0x90), &sp8);
                } else {
                    (*(OBJ**)(self->recs + i * 0x94 + 0x90))->SetMatrix((MTH_tt_TrMatrix*)(*(char**)(self->aux + 0x40) + i * 0x90), 1, 1);
                }
            }
        }
    }
}

// Links the record chain: record 0's link X takes the root; records 1..n-1 call the two aux-block fixups; when the
// chain is complete and aux+0x5C is set, the root link gets flags |= 0x400001.
extern "C" void fn_80163ED8(Flexi_Base* self) {
    if (self->n != 0) {
        *(char**)(self->recs + 0x90) = (char*)self->root;
        for (unsigned long i = 1; i < self->n; i++) {
            if (*(char**)(self->recs + i * 0x94 + 0x90) == 0) return;
            fn_8001594C(*(char**)(self->aux + 0x34) + i * 0xC);
            fn_8001594C(*(char**)(self->aux + 0x38) + i * 0xC);
        }
        if (*(unsigned long*)(self->aux + 0x5C) != 0) {
            *(unsigned long*)(*(char**)(self->recs + 0x90) + 0x14) |= 0x400001;
        }
    }
}

// Reads the aux block of a Flexi record from the stream: 0x60 bytes of floats / flags, the version-dependent
// extension fields (self+0x08 u16 version: >= 2 byte at +0x45, >= 5 float at +0x18, >= 6 vector at +0x48, >= 8 counted
// byte array at +0x54). Returns the advanced stream position.
extern "C" long fn_80163F9C(Flexi_Base* self, long stream) {
    long sp8 = stream;
    self->aux = (char*)fn_8001CBD8(lbl_804A807C, 0x60);
    memset(self->aux, 0, 0x60);
    fn_8002CE84(self->aux, &sp8, 2, 0);
    *(float*)(self->aux + 0xC) = fn_8002CE54(&sp8, 2, 0);
    *(float*)(self->aux + 0x10) = fn_8002CE54(&sp8, 2, 0);
    *(float*)(self->aux + 0x14) = fn_8002CE54(&sp8, 2, 0);
    if (*(unsigned short*)((char*)self + 8) >= 5) {
        *(float*)(self->aux + 0x18) = fn_8002CE54(&sp8, 2, 0);
    }
    *(float*)(self->aux + 0x1C) = fn_8002CE54(&sp8, 2, 0);
    *(float*)(self->aux + 0x24) = fn_8002CE54(&sp8, 2, 0);
    *(float*)(self->aux + 0x2C) = fn_8002CE54(&sp8, 2, 0);
    *(float*)(self->aux + 0x20) = fn_8002CE54(&sp8, 2, 0);
    *(float*)(self->aux + 0x28) = fn_8002CE54(&sp8, 2, 0);
    *(float*)(self->aux + 0x30) = fn_8002CE54(&sp8, 2, 0);
    *(unsigned char*)(self->aux + 0x44) = fn_8002C964(&sp8, 2, 0);
    *(unsigned char*)(self->aux + 0x45) = 0xA;
    if (*(unsigned short*)((char*)self + 8) >= 2) {
        *(unsigned char*)(self->aux + 0x45) = fn_8002C964(&sp8, 2, 0);
    }
    if (*(unsigned short*)((char*)self + 8) >= 6) {
        fn_8002CE84(self->aux + 0x48, &sp8, 2, 0);
    } else {
        fn_80017540(self->aux + 0x48, lbl_8054F060, lbl_8054F060, lbl_8054F078);
    }
    if (*(unsigned short*)((char*)self + 8) >= 8) {
        *(unsigned long*)(self->aux + 0x5C) = fn_8002CCDC(&sp8, 2, 0, 0);
        *(unsigned long*)(self->aux + 0x58) = fn_8002CCDC(&sp8, 2, 0, 0);
        if (*(unsigned long*)(self->aux + 0x58) != 0) {
            *(char**)(self->aux + 0x54) = (char*)fn_8001CBD8(lbl_804A807C, *(unsigned long*)(self->aux + 0x58));
            unsigned long k = 0;
            while (k < *(unsigned long*)(self->aux + 0x58)) {
                *(unsigned char*)(*(char**)(self->aux + 0x54) + k) = fn_8002C964(&sp8, 2, 0);
                k++;
            }
        }
    }
    return sp8;
}

// Empty hook (blr).
extern "C" void fn_8016422C() {}

// Frees the aux block; the first free passes the word at aux+0 (as the asm does).
extern "C" void fn_80164230(Flexi_Base* self) {
    if (*(unsigned long*)self->aux != 0) {
        fn_800403C4(lbl_804A807C, (void*)*(unsigned long*)self->aux);
    }
    fn_800403C4(lbl_804A807C, self->aux);
}

// Copies the aux block (0x38 bytes) of src into dst and, when its first word is set, the n-entry word array.
extern "C" void fn_80164284(Flexi_Base* src, Flexi_Base* dst) {
    dst->aux = (char*)fn_8001CBD8(lbl_804A807C, 0x38);
    memcpy(dst->aux, src->aux, 0x38);
    if (*(char**)dst->aux != 0) {
        *(char**)dst->aux = (char*)fn_8001CBD8(lbl_804A807C, src->n * 4);
        memcpy(*(char**)dst->aux, *(char**)src->aux, src->n * 4);
    }
}

// Spring-chain update of the records (n > 1): per record i, the rest/blend vectors come from the previous record's
// matrix (P = link X(i-1)->base) and the aux mode byte at +0x28; the bond length against the rest length gives the
// stiffness factor; the rotation is rebuilt from the blended frame and installed through the link object.
#define AUXF(o) (*(float*)(self->aux + (o)))
#define AUXB(o) (*(unsigned char*)(self->aux + (o)))
// The paired-single blocks are the engine's inline vector macros: FLEXI_VCOPY / FLEXI_VCOPY1 = *d = *s; the last block
// is sp5C += P->pos; T.pos = sp5C. len = (t5 >= 0) ? ((t5 - 1 >= 0) ? kk : (1 - t5) * L + kk * t5) : L.
// NONMATCHING: 99.1% logic verified block by block; only the loop counter / record pointer registers (r21 / r22 in the target) are allocated above the hoisted vector addresses
extern "C" void fn_80164314(Flexi_Base* self) {
    MTH_tt_TrMatrix T;
    MTH_tt_Matrix44 sp68;
    MTH_tt_Vector3 sp5C;
    MTH_tt_Vector3 sp50;
    MTH_tt_Vector3 sp44;
    MTH_tt_Vector3 sp38;
    MTH_tt_Vector3 sp2C;
    MTH_tt_Vector3 sp20;
    MTH_tt_Vector3 sp14;
    MTH_tt_Vector3 sp8;
    register char* P;
    float len, dt, acc4, acc8, k;
    char* ri;
    unsigned long i;
    unsigned long n = self->n;
    if (n == 0) return;
    char* recs = self->recs;
    if (recs == 0) return;
    for (unsigned long j = 0; j < n; j++) {
        if (*(char**)(recs + j * 0x94 + 0x90) == 0) return;
    }
    dt = lbl_8054DBB8;
    if (dt < lbl_8054F1F4) return;
    acc8 = 0.0f;
    k = 1.0f;
    acc4 = 0.0f;
    for (i = 1; i < self->n; i++) {
        ri = self->recs + i * 0x94;
        P = ((OBJ*)*(char**)(ri - 4))->p0;
        if (AUXB(0x28) == 0) {
            FLEXI_VCOPY1(&sp50, (MTH_tt_Vector3*)(P + 0x60));
            FLEXI_VCOPY1(&sp44, (MTH_tt_Vector3*)(ri + 0x60));
        } else if (AUXB(0x28) == 1) {
            FLEXI_VCOPY1(&sp50, (MTH_tt_Vector3*)(P + 0x60));
            FLEXI_VCOPY1(&sp44, (MTH_tt_Vector3*)(ri + 0x60));
        } else if (AUXB(0x28) == 2) {
            FLEXI_VCOPY1(&sp50, (MTH_tt_Vector3*)(P + 0x50));
            FLEXI_VCOPY1(&sp44, (MTH_tt_Vector3*)(ri + 0x50));
        } else {
            fn_80015FD4(&sp20, ri + 0x40, AUXF(0x2C));
            MTH_Vec3AddScaleEqual(&sp20, (MTH_tt_Vector3*)(ri + 0x50), AUXF(0x30));
            MTH_Vec3AddScaleEqual(&sp20, (MTH_tt_Vector3*)(ri + 0x60), AUXF(0x34));
            fn_80033584(&sp20, &sp20);
            fn_80017540(&sp8, lbl_8054F060, lbl_8054F060, lbl_8054F078);
            MTH_Vec3CrossProduct(&sp14, &sp8, &sp20);
            if (MTH_b_Vec3Null(&sp14) != 0) {
                fn_80017540(&sp8, lbl_8054F060, lbl_8054F078, lbl_8054F060);
                MTH_Vec3CrossProduct(&sp14, &sp8, &sp20);
            }
            fn_80033584(&sp14, &sp14);
            MTH_Vec3CrossProduct(&sp8, &sp20, &sp14);
            FLEXI_VCOPY(&sp44, &sp8);
            fn_80015FD4(&sp20, P + 0x40, AUXF(0x2C));
            MTH_Vec3AddScaleEqual(&sp20, (MTH_tt_Vector3*)(P + 0x50), AUXF(0x30));
            MTH_Vec3AddScaleEqual(&sp20, (MTH_tt_Vector3*)(P + 0x60), AUXF(0x34));
            fn_80033584(&sp20, &sp20);
            fn_80017540(&sp8, lbl_8054F060, lbl_8054F060, lbl_8054F078);
            MTH_Vec3CrossProduct(&sp14, &sp8, &sp20);
            if (MTH_b_Vec3Null(&sp14) != 0) {
                fn_80017540(&sp8, lbl_8054F060, lbl_8054F078, lbl_8054F060);
                MTH_Vec3CrossProduct(&sp14, &sp8, &sp20);
            }
            fn_80033584(&sp14, &sp14);
            MTH_Vec3CrossProduct(&sp8, &sp20, &sp14);
            FLEXI_VCOPY(&sp50, &sp8);
        }
        MTH_Vec3BlendRotate(&sp38, &sp44, &sp50, dt * (AUXF(0x8) + acc8));
        FLEXI_VCOPY(&sp50, &sp38);
        fn_80010CE0(&sp5C, ri + 0x80, P + 0x80);
        float L = PSVECMag(&sp5C);
        float kk, t5;
        t5 = AUXF(0xC) * dt;
        kk = AUXF(0x18) * (*(float**)self->aux)[i];
        len = (float)__fsel(t5, (float)__fsel(t5 - 1.0f, kk, (1.0f - t5) * L + kk * t5), L);
        if (i >= 2) {
            fn_80010CE0(&sp44, P + 0x80, FLEXI_CurPos(*(char**)(self->recs + i * 0x94 - 0x98)));
        } else if (AUXB(0x28) == 0) {
            FLEXI_VCOPY1(&sp44, (MTH_tt_Vector3*)(P + 0x40));
        } else if (AUXB(0x28) == 1) {
            FLEXI_VCOPY1(&sp44, (MTH_tt_Vector3*)(P + 0x50));
        } else if (AUXB(0x28) == 2) {
            FLEXI_VCOPY1(&sp44, (MTH_tt_Vector3*)(P + 0x60));
        } else {
            FLEXI_VCOPY(&sp44, &sp20);
        }
        if (i == 1) {
            k = lbl_8054F078;
        } else if (i == 2) {
            k = lbl_8054F060;
        }
        if (AUXB(0x28) == 0) {
            MTH_Vec3AddScaleEqual(&sp44, (MTH_tt_Vector3*)(P + 0x50), AUXF(0x1C) * k);
            MTH_Vec3AddScaleEqual(&sp44, (MTH_tt_Vector3*)(P + 0x60), AUXF(0x20) * k);
        } else if (AUXB(0x28) == 1) {
            MTH_Vec3AddScaleEqual(&sp44, (MTH_tt_Vector3*)(P + 0x60), AUXF(0x1C) * k);
            MTH_Vec3AddScaleEqual(&sp44, (MTH_tt_Vector3*)(P + 0x60), AUXF(0x20) * k);
        } else if (AUXB(0x28) == 2) {
            MTH_Vec3AddScaleEqual(&sp44, (MTH_tt_Vector3*)(P + 0x40), AUXF(0x1C) * k);
            MTH_Vec3AddScaleEqual(&sp44, (MTH_tt_Vector3*)(P + 0x50), AUXF(0x20) * k);
        } else {
            MTH_Vec3AddScaleEqual(&sp44, &sp14, AUXF(0x1C) * k);
            MTH_Vec3AddScaleEqual(&sp44, &sp8, AUXF(0x20) * k);
        }
        k = k + AUXF(0x24);
        fn_80033584(&sp38, &sp44);
        fn_80015FD4(&sp38, &sp38, len);
        FLEXI_VCOPY(&sp44, &sp38);
        MTH_Vec3BlendRotate(&sp38, &sp5C, &sp44, dt * (AUXF(0x4) + acc4));
        FLEXI_VCOPY(&sp5C, &sp38);
        acc8 = acc8 + AUXF(0x14);
        if (AUXF(0x8) + acc8 < 0.0f) acc8 = -AUXF(0x8);
        acc4 = acc4 + AUXF(0x10);
        if (AUXF(0x4) + acc4 < 0.0f) acc4 = -AUXF(0x4);
        fn_80033584(&sp38, &sp5C);
        fn_80015FD4(&sp38, &sp38, len);
        FLEXI_VCOPY(&sp5C, &sp38);
        if ((char*)&T != ri) memcpy(&T, ri, 0x90);
        fn_80033584(&sp38, &sp5C);
        fn_80033584(&sp2C, &sp50);
        if (AUXB(0x28) == 0) {
            MTH_Matrix44MakeRotUsingX(&sp68, &sp38, &sp2C);
        } else if (AUXB(0x28) == 1) {
            fn_80038654(&sp68, &sp38, &sp2C);
        } else {
            MTH_Matrix44MakeRotUsingZ(&sp68, &sp38, &sp2C);
        }
        MTH_TrMatrixSetRotation(&T, &sp68);
        {
            register char* pS = (char*)&sp5C;
            register char* pP = P;
            register char* pT = T.m + 0x80;
            register float a, b, c;
            asm {
                psq_l a, 0(pS), 0, 0
                psq_l b, 0x80(pP), 0, 0
                psq_l c, 0x8(pS), 1, 0
                ps_add b, a, b
                psq_st b, 0(pS), 0, 0
                psq_l a, 0x88(pP), 1, 0
                ps_add a, c, a
                psq_st b, 0(pT), 0, 0
                psq_st a, 0x8(pS), 1, 0
                psq_st a, 0x8(pT), 1, 0
            }
        }
        (*(OBJ**)(self->recs + i * 0x94 + 0x90))->SetMatrix(&T, 1, 1);
        if (self->recs + i * 0x94 != (char*)&T) memcpy(self->recs + i * 0x94, &T, 0x90);
    }
}
#undef AUXF
#undef AUXB

// Resizes the word array at aux+0 to n entries (n == 0 frees it); the grown tail is zeroed.
extern "C" void fn_80164AA0(Flexi_Base* self, long n) {
    if (n == 0) {
        fn_800403C4(lbl_804A807C, *(char**)self->aux);
        *(char**)self->aux = 0;
        return;
    }
    *(char**)self->aux = (char*)fn_800404E8(lbl_804A807C, *(char**)self->aux, n * 4);
    if ((unsigned long)n > self->n) {
        memset(*(char**)self->aux + self->n * 4, 0, ((unsigned long)n - self->n) * 4);
    }
}

// Restores the matrices of records 1..n-1 (each link X must be set), then for each record copies the link's base block
// into the record when they differ and, for records 1..n-1, stores the length of the offset vector into aux[i].
// NONMATCHING: 98.7% register allocation only (self / second-loop counter swapped, first-loop counter)
extern "C" void fn_80164B44(Flexi_Base* self) {
    MTH_tt_Vector3 sp8;
    unsigned long j;
    unsigned long i;
    if (self->n != 0) {
        *(char**)(self->recs + 0x90) = (char*)self->root;
        for (i = 1; i < self->n; i++) {
            if (*(OBJ**)(self->recs + i * 0x94 + 0x90) == 0) return;
            (*(OBJ**)(self->recs + i * 0x94 + 0x90))->RestoreMatrixFromInit();
        }
        j = 0;
        long roff = 0;
        long koff = 0;
        while (j < self->n) {
            char* rec = self->recs + roff;
            if (rec != (*(OBJ**)(rec + 0x90))->p0) {
                memcpy(rec, (*(OBJ**)(rec + 0x90))->p0, 0x90);
            }
            if (j != 0) {
                OBJ* x = *(OBJ**)(self->recs + roff + 0x90);
                if (x->f18 & 0x08000000) {
                    fn_801109FC(x, 1, 1);
                }
                char* a = x->p0 + 0x80;
                fn_80010CE0(&sp8, a, FLEXI_WorldPos(*(char**)(self->recs + roff - 4)));
                *(float*)(*(char**)self->aux + koff) = PSVECMag(&sp8);
            }
            j++;
            roff += 0x94;
            koff += 4;
        }
    }
}

// Reads the 0x38-byte aux block (floats, a byte at +0x28, and version-dependent fields: version > 2 reads the
// second and fourth floats, > 3 the three at +0x1C / +0x20 / +0x24; otherwise they copy their predecessors).
extern "C" long fn_80164C7C(Flexi_Base* self, long stream) {
    long sp8 = stream;
    self->aux = (char*)fn_8001CBD8(lbl_804A807C, 0x38);
    memset(self->aux, 0, 0x38);
    *(float*)(self->aux + 0x4) = fn_8002CE54(&sp8, 2, 0);
    if (*(unsigned short*)((char*)self + 8) > 2) {
        *(float*)(self->aux + 0x8) = fn_8002CE54(&sp8, 2, 0);
    } else {
        *(float*)(self->aux + 0x8) = *(float*)(self->aux + 0x4);
    }
    *(float*)(self->aux + 0xC) = fn_8002CE54(&sp8, 2, 0);
    *(float*)(self->aux + 0x10) = fn_8002CE54(&sp8, 2, 0);
    if (*(unsigned short*)((char*)self + 8) > 2) {
        *(float*)(self->aux + 0x14) = fn_8002CE54(&sp8, 2, 0);
    } else {
        *(float*)(self->aux + 0x14) = *(float*)(self->aux + 0x10);
    }
    *(float*)(self->aux + 0x18) = fn_8002CE54(&sp8, 2, 0);
    *(unsigned char*)(self->aux + 0x28) = fn_8002C964(&sp8, 2, 0);
    if (*(unsigned short*)((char*)self + 8) > 3) {
        *(float*)(self->aux + 0x1C) = fn_8002CE54(&sp8, 2, 0);
        *(float*)(self->aux + 0x20) = fn_8002CE54(&sp8, 2, 0);
        *(float*)(self->aux + 0x24) = fn_8002CE54(&sp8, 2, 0);
    }
    return sp8;
}

// Frees the aux block (tail call).
extern "C" void fn_80164E00(Flexi_Base* self) {
    fn_800403C4(lbl_804A807C, self->aux);
}

// Allocates a 0xC-byte aux block for dst and copies the 0xC bytes of src's aux block into it.
extern "C" void fn_80164E10(Flexi_Base* src, Flexi_Base* dst) {
    dst->aux = (char*)fn_8001CBD8(lbl_804A807C, 0xC);
    memcpy(dst->aux, src->aux, 0xC);
}

// Empty hook (blr).
extern "C" void fn_80164E5C() {}

// Builds the record's rotation matrix in an MTH_tt_TrMatrix: the 3x3 part from the root or link-X matrix (chosen by the
// flags word at +4), the translation at +0x80 copied from the root block, the flags word at +0x8C. When the rotation is
// the identity (checked on sp18) the +0x40 matrix is copied to the front; otherwise it is multiplied in and flag bit 0 set.
extern "C" void fn_80164E60(Flexi_Base* self) {
    MTH_tt_Matrix44 sp58;
    MTH_tt_Matrix44 sp18;
    MTH_tt_TrMatrix sp98;
    MTH_tt_Vector3 sp8;
    if (self->recs == 0 || self->n == 0 || *(char**)(self->recs + 0x90) == 0) return;
    char* r30 = (char*)fn_8006D108(self->root, 1, 1);
    char* r29 = (char*)fn_8006D108(*(char**)(self->recs + 0x90), 1, 1);
    {
        register char* s = ((*(unsigned long*)((char*)self + 4)) & 0x10000 ? r29 : r30) + 0x80;
        register char* d = (char*)&sp8;
        register float f0v, f1v;
        asm {
            psq_l f1v, 0(s), 0, 0
            psq_st f1v, 0(d), 0, 0
            psq_l f0v, 8(s), 1, 0
            psq_st f0v, 8(d), 1, 0
        }
    }
    fn_80036CC0(&sp58, ((*(unsigned long*)((char*)self + 4)) & 0x20000 ? r29 : r30) + 0x40);
    fn_8003A818(&sp18, (*(unsigned long*)((char*)self + 4)) & 0x40000 ? r29 : r30);
    if (*(unsigned long*)((char*)self + 4) & 0x80000) {
        register char* d = (char*)&sp8;
        register char* ax = self->aux;
        register float a, b, c, e, z;
        asm {
            psq_l a, 0(d), 0, 0
            psq_l b, 0(ax), 0, 0
            psq_l c, 8(d), 1, 0
            ps_add b, a, b
            psq_l e, 8(ax), 1, 0
            ps_add z, c, e
            psq_st b, 0(d), 0, 0
            psq_st z, 8(d), 1, 0
        }
    }
    memset(&sp98, 0, 0x90);
    {
        register char* s = (char*)&sp8;
        register char* d = sp98.m + 0x80;
        register float f0v, f1v;
        asm {
            psq_l f0v, 0(s), 0, 0
            psq_l f1v, 8(s), 1, 0
            psq_st f0v, 0(d), 0, 0
            psq_st f1v, 8(d), 1, 0
        }
    }
    MTH_TrMatrixSetRotation(&sp98, &sp58);
    if (fn_80016250(sp18.m[0][0] - lbl_8054F078) < lbl_8054F238 &&
        fn_80016250(sp18.m[1][1] - lbl_8054F078) < lbl_8054F238 &&
        fn_80016250(sp18.m[2][2] - lbl_8054F078) < lbl_8054F238 &&
        fn_80016250(sp18.m[0][1]) < lbl_8054F238 && fn_80016250(sp18.m[0][2]) < lbl_8054F238 &&
        fn_80016250(sp18.m[1][0]) < lbl_8054F238 && fn_80016250(sp18.m[1][2]) < lbl_8054F238 &&
        fn_80016250(sp18.m[2][0]) < lbl_8054F238 && fn_80016250(sp18.m[2][1]) < lbl_8054F238) {
        fn_80036CC0(&sp98, sp98.m + 0x40);
        *(unsigned long*)(sp98.m + 0x8C) &= 0xFFFFFFFE;
    } else {
        MTH_Matrix44Mul33((MTH_tt_Matrix44*)&sp98, &sp18, (MTH_tt_Matrix44*)(sp98.m + 0x40));
        *(unsigned long*)(sp98.m + 0x8C) |= 1;
    }
    self->root->SetMatrix(&sp98, 1, 1);
}

// Allocates the 0xC-byte aux block; when flag bit 0x80000 of the header word at +4 is set, reads 2 more values from
// the stream. Returns the advanced stream position.
extern "C" long fn_801650DC(Flexi_Base* self, long stream) {
    long sp8 = stream;
    self->aux = (char*)fn_8001CBD8(lbl_804A807C, 0xC);
    if (*(unsigned long*)((char*)self + 4) & 0x80000) {
        fn_8002CE84(self->aux, &sp8, 2, 0);
    }
    return sp8;
}
