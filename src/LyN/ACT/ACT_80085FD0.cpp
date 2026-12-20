// ACT engine functions 0x80085FD0-0x80087AA4 (packet D0528).
// Layouts (raw offsets, from the asm):
//   ACT: +0x18 OBJ*, +0x24 OBJ* table / count, +0x28 owner ACT* (0 = none), +0x30 + 4*i slot pointers,
//        +0x4 u32 flags (bit 15 = 0x10000 set by fn_800865F8), +0x118 / +0x11C u32 (slot count / last index),
//        +0x118 u32 pending count, +0xE4 MorphContext*.
//   slot: +0x40 matrix (3x4 block), +0x8C u32 (bit 0 = matrix dirty), +0x44 OBJ*, +0x118 u8 (blend mode),
//         +0x120 u8 (mode), +0x170 u32 (bit 1 = active, bit 2 = pending), +0x1B0 u32 (transition),
//         +0x1B7 u8 (morph time), +0x1BC / +0x1C0 float (morph time state), +0x1B8 float.
//   MorphContext (ACT +0xE4): +0x400 u32 count, +0x0 u32 list, +0x200 float list, +0x404 float, +0x820 u32 count,
//        +0x824 index into the owner table at +0x24+0x10C, +0xA24 float; entry kind 0 / 1 = morph target kind.
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_tt_Matrix44, MTH_M_VecCopy

#define U8AT(p, o)  (*(unsigned char*)((char*)(p) + (o)))
#define U16AT(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U32AT(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define S32AT(p, o) (*(long*)((char*)(p) + (o)))
#define PTRAT(p, o) (*(char**)((char*)(p) + (o)))
#define FLTAT(p, o) (*(float*)((char*)(p) + (o)))

extern char lbl_804A807C[0x480];            // engine heap
extern char* lbl_8054DD84;                  // ViD singleton
extern char lbl_8044A530[];                 // ACT vtable
extern char* lbl_8054DDA0;                  // engine-wide pooled block (freed when the count reaches 1)
extern unsigned long lbl_8054DDA4;
extern long lbl_8054DDA8;                   // ACT instance count
extern float lbl_8054F080;                  // -1.0f (morph time "unset")
extern char* lbl_8054E178;                  // K3D render root
extern float lbl_8054F060;                  // 0.0f
extern float lbl_8054F078;                  // 1.0f
extern float lbl_8054F238;                  // 0.0001f
extern float lbl_8054F288;                  // 60.0f

struct MDF;

struct MorphContext {
    void ApplyExpressions(float t);
    void ApplyTargetBlend(float t);
};
struct MTH_tt_TrMatrix;
struct OBJ {
    void SetLocalMatrix(const MTH_tt_TrMatrix* m);
    void* pt_GetMatrixInit();
    void ReinitTranslation();
    void ReinitRotation();
    void ReinitScale();
    void HieComputeGlobalWithLocal();
    void HieSetFather(OBJ* father);
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long idx);
    void* SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
};
struct ACT_tt_Kit;
struct EVE_tt_Signal;
struct MDF {
    long po_GetGeometric(long v);
};
struct TOOarray;
struct ViD {
    void* po_ModifierFindByID(TOOarray* table, unsigned short type, unsigned long id);
};
enum GOM_Type { GOM_Type_3 = 3 };
struct K3D_VisualInstance;
struct MTH_tt_TrMatrix { char pad[0x90]; };
extern MTH_tt_Matrix44 MTH_gt_Matrix44Identity;
struct GOM_morph {
    char* pt_SearchInstance(K3D_VisualInstance* inst, unsigned long* idx);
};
struct K3D_geometric {
    void* po_GetGOM(GOM_Type t, unsigned long idx);
};
// TOOvector / TOOhash declarations (the same instantiations as in ACT_80084158.cpp).
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U maxSize;
    int SetMaxSize(U n);
};
template <class K, class V, int N>
struct TOOhash {
    struct Element {
        V value;
        K key;
    };
    ~TOOhash();
};
struct ACT {
    void* po_GetNewInstance(OBJ* o, MDF* m);
    static void MergeAck(ACT_tt_Kit* dst, ACT_tt_Kit* src, unsigned long ul, ACT* act);
};

extern "C" float fn_80016250(float);
extern "C" float fn_80196B88(long a, long b);
extern "C" float fn_800872F0(char* a);
extern "C" void fn_80085184(char* p);
extern "C" void fn_800FA7F4(char* skel);
extern "C" void* fn_800858A8(char* a, unsigned long idx);
extern "C" float fn_800855CC(char* s, char* a, char* dst, char* prev, float f1, float f2);
extern "C" void fn_800858F4(char* dst, unsigned long count, char* list, unsigned char flags, char* skel, unsigned long g0,
                            char* g4, long apply, float w, long sp8, char* act);
extern "C" void fn_80083A1C(char* a, unsigned long kind, float x);
extern char MTH_gt_TrMatrixIdentity[0x90];
extern long lbl_8054DE78;
extern float lbl_8054F270;
extern float lbl_8054DBB8;                  // default morph time
extern "C" void fn_80087DB8(char* a);
extern "C" void fn_80189494(void* out, void* owner, void* mat, long f1, long f2, long f4);
extern "C" void* fn_8006D108(void* key, long a, long b);
extern "C" void fn_8003A818(float* out, void* src);
extern "C" void fn_8003A6C4(void* out, void* a, void* b);
extern "C" unsigned short fn_800F9960(void* a, void* b, void* c, void* d);
extern "C" long fn_800FA8AC(void* a, unsigned long idx, long bit, long zero);
extern "C" long fn_800832F4(char* a, unsigned short b);
extern "C" unsigned long fn_800858BC(void* a);
extern "C" unsigned long fn_800858D8(void* a);
extern "C" void* fn_8006D108(void* key, long a, long b);
extern "C" void fn_80085FBC(void* dst, const void* vec);
extern "C" void fn_800865BC(MTH_tt_Vector3* v, float s);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* d, const MTH_tt_Matrix44* m);
void MTH_Matrix44Blend(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b, float t);
extern "C" void fn_80120F20(char* a);
extern "C" void fn_801612E4(char* skel);   // takes the owner (skeleton): lwz r0,0x38(r3)
extern "C" char* fn_800852EC(char* a, long idx);
extern "C" void fn_80087830(char* a);
extern "C" void fn_80087920(char* a);
extern "C" void fn_800403C4(void* heap, void* p);

extern "C" void fn_80083A44(char* a, unsigned long kind, unsigned long x, unsigned long y);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80036CC0(void* dst, const void* src);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_80085310(char* a);
extern "C" void fn_80084AF0(char* a, long idx, unsigned char flags, float f);
extern "C" void fn_80086684(char* a, float t);
extern "C" void fn_80086DD0(char* a, float t);
extern "C" void fn_80086F18(char* a);
extern "C" void fn_80086FD8(char* a, char* rec, float t);
extern "C" void fn_800870F8(char* a, char* rec, float f);
extern "C" void fn_80087138(char* a);
extern "C" char* fn_80087698(char* mem);
void MTH_Matrix44Mul33(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);

// 0x80085FD0: lerp (a, b, t) with the t >= 0 / t - 1 >= 0 clamps as selects.
// NONMATCHING: 97.0% fsel lerp: same instructions; the target numbers the temporaries f0/f4/f5 (1.0 in f5), we get 1.0 in f0, b*t in f6
extern "C" float fn_80085FD0(float a, float b, float t) {
    float omt, lerp, d, bt, r;
    bt = b * t;
    omt = 1.0f - t;
    d = t - 1.0f;
    lerp = omt * a + bt;
    r = (float)__fsel(d, b, lerp);
    return (float)__fsel(t, r, a);
}

// 0x80085FF8: copy the matrix into dst+0x40 ... (identity test on the 3x3 part) and set / clear the dirty bit 0.
extern "C" void fn_80085FF8(char* dst, float* m) {
    if ((fn_80016250(m[0] - lbl_8054F078) < lbl_8054F238) && (fn_80016250(m[5] - lbl_8054F078) < lbl_8054F238) &&
        (fn_80016250(m[10] - lbl_8054F078) < lbl_8054F238) && (fn_80016250(m[1]) < lbl_8054F238) &&
        (fn_80016250(m[2]) < lbl_8054F238) && (fn_80016250(m[4]) < lbl_8054F238) &&
        (fn_80016250(m[6]) < lbl_8054F238) && (fn_80016250(m[8]) < lbl_8054F238) &&
        (fn_80016250(m[9]) < lbl_8054F238)) {
        fn_80036CC0(dst, dst + 0x40);
        U32AT(dst, 0x8C) &= ~1UL;
        return;
    }
    MTH_Matrix44Mul33((MTH_tt_Matrix44*)dst, (const MTH_tt_Matrix44*)m, (const MTH_tt_Matrix44*)(dst + 0x40));
    U32AT(dst, 0x8C) |= 1UL;
}

// 0x80086130: per-bone pose update of an EVE group (0x90-byte TrMatrix per entry of the group list; ACT_TrM below is
// the layout: two 4x4 float blocks, a position vector at +0x80 and a flag word at +0x8C, bit 0 = scaled / dirty).
// Arguments (from the caller fn_80086684 and the prologue): r3 pose buffer, r4 count (unused), r5 list (fn_800832F4),
// r6 slot flags (0x10 = take the position from the pose, 0x20 = take the rotation), r7 skeleton, r8/r9 slot-0 words
// (unused), r10 apply-local flag, f1 weight, stack ACT.
// Locals: four TrMatrix on the stack (A = 0x238, B = 0x1A8, C = 0x118, D = 0x88) and two Matrix44 (m48, m8); the loop
// variables are declared explicitly (lo, obj, rec4, the two flag masks, i, count) in the target's register order.
// The pose address is written in two syntactic forms (`arg0 + i * 0x90` for the fn_8003A6C4 argument, struct-array
// elements everywhere else): written one way throughout, the compiler keeps `arg0 + i * 0x90` in a saved register
// (96-97%), the target recomputes it at each use.
#define TM_(x) ((MTH_tt_TrMatrix*)(x))
#define M44_(x) ((MTH_tt_Matrix44*)(x))
#define V3_(x) ((MTH_tt_Vector3*)(x))
#define FP_(x) ((float*)(x))
struct ACT_TrM { float m0[16]; float m1[16]; float pos[3]; unsigned long flags; };   // MTH_tt_TrMatrix, 0x90 bytes
extern "C" void fn_80086130(char* arg0, unsigned long count_, char* arg2, unsigned char arg3, char* arg4, unsigned long g0,
                            char* g4, long arg7, float farg0, char* act) {
    ACT_TrM A, B, C, D;
    MTH_tt_Matrix44 m48, m8;
    unsigned short lo;
    char* obj;
    unsigned short rec4;
    unsigned long m10, m20, i, count;
    fn_80085184((char*)&A);
    count = U32AT(arg4, 0x30);
    m10 = arg3 & 0x10;
    m20 = arg3 & 0x20;
    for (i = 0; i < count; i++) {
        char* list20 = PTRAT(arg4, 0x20);
        char* list24 = PTRAT(arg4, 0x24);
        obj = *(char**)(list24 + i * U32AT(arg4, 0x28));
        char* rec = *(char**)list20 + i * U32AT(list20, 0x4);
        rec4 = U16AT(rec, 0x4);
        lo = fn_800F9960(arg4, obj, rec, list24);
        if (U32AT(arg4, 0x48) == 0 && (U32AT(PTRAT(obj, 0x84), 0x4) & 1) == 0 && (rec4 & 1) != 0) {
            char* p8 = PTRAT(obj, 0x8);
            if (U32AT(p8, 0x4) == U32AT(p8, 0x0)) {
                if (fn_800FA8AC(arg4, i, 1, 0) == 0 && S32AT(act, 0x114) == 1) {
                    ((OBJ*)obj)->ReinitTranslation();
                }
                if (fn_800FA8AC(arg4, i, 2, 0) == 0 && S32AT(act, 0x114) == 1) {
                    ((OBJ*)obj)->ReinitRotation();
                }
                if (fn_800FA8AC(arg4, i, 4, 0) == 0 && S32AT(act, 0x114) == 1) {
                    ((OBJ*)obj)->ReinitScale();
                }
            }
        }
        if (fn_800832F4(arg2, lo) == 0) {
            if (arg7 != 0) {
                unsigned long h = fn_800858D8(obj);
                unsigned long bc = fn_800858BC(obj);
                if (bc != h) {
                    MTH_TrMatrixMul(TM_(&A), TM_((char*)&((ACT_TrM*)arg0)[i]), TM_(fn_8006D108((void*)fn_800858D8(obj), 1, 1)));
                    MTH_TrMatrixInvert(TM_(&B), TM_(fn_8006D108((void*)fn_800858BC(obj), 1, 1)));
                    MTH_TrMatrixMul(TM_(&D), TM_(&A), TM_(&B));
                    ((OBJ*)obj)->SetLocalMatrix(TM_(&D));
                } else {
                    ((OBJ*)obj)->SetLocalMatrix(TM_((char*)&((ACT_TrM*)arg0)[i]));
                }
            }
        } else {
            unsigned long h = fn_800858D8(obj);
            unsigned long bc = fn_800858BC(obj);
                if (bc != h) {
                MTH_TrMatrixInvert(TM_(&B), TM_(fn_8006D108((void*)fn_800858D8(obj), 1, 1)));
                MTH_TrMatrixMul(TM_(&D), TM_(fn_8006D108(obj, 1, 1)), TM_(&B));
            } else {
                char* p8 = PTRAT(obj, 0x8);
                char* src = p8 != 0 ? PTRAT(p8, 0xC) : 0;
                if ((char*)&D != src) {
                    memcpy(&D, src, 0x90);
                }
            }
            MTH_TrMatrixInvert(TM_(&B), TM_(((OBJ*)obj)->pt_GetMatrixInit()));
            MTH_TrMatrixMul(TM_(&C), TM_(&D), TM_(&B));
            fn_800865BC(V3_(C.pos), farg0);
            MTH_Matrix44Blend(&m48, &MTH_gt_Matrix44Identity, M44_(C.m1), farg0);
            fn_80036CC0(C.m1, &m48);
            if ((C.flags & 1) != 0) {
                fn_8003A818(FP_(&m8), &C);
                fn_800865BC(V3_(m8.m[0]), farg0);
                fn_800865BC(V3_(m8.m[1]), farg0);
                fn_800865BC(V3_(m8.m[2]), farg0);
                fn_80085FF8((char*)&C, FP_(&m8));
            }
            fn_8003A6C4(&A, &C, arg0 + i * 0x90);
            fn_80085184((char*)&D);
            if (m10 == 0) {
                fn_80085FBC(&D, A.pos);
            } else {
                fn_80085FBC(&D, (char*)((ACT_TrM*)arg0)[i].pos);
            }
            if (m20 == 0) {
                MTH_TrMatrixSetRotation(TM_(&D), M44_(A.m1));
            } else {
                MTH_TrMatrixSetRotation(TM_(&D), M44_((char*)((ACT_TrM*)arg0)[i].m1));
            }
            if ((((ACT_TrM*)arg0)[i].flags & 1) != 0) {
                fn_8003A818(FP_(&m8), (char*)&((ACT_TrM*)arg0)[i]);
                fn_80085FF8((char*)&D, FP_(&m8));
            }
            unsigned long h2 = fn_800858D8(obj);
            unsigned long bc2 = fn_800858BC(obj);
            if (bc2 != h2) {
                MTH_TrMatrixMul(TM_(&A), TM_(&D), TM_(fn_8006D108((void*)fn_800858D8(obj), 1, 1)));
                MTH_TrMatrixInvert(TM_(&B), TM_(fn_8006D108((void*)fn_800858BC(obj), 1, 1)));
                MTH_TrMatrixMul(TM_(&D), TM_(&A), TM_(&B));
                ((OBJ*)obj)->SetLocalMatrix(TM_(&D));
            } else {
                ((OBJ*)obj)->SetLocalMatrix(TM_(&D));
            }
        }
        ((OBJ*)obj)->HieComputeGlobalWithLocal();
    }
    U32AT(arg4, 0x48) = 1;
}

// 0x800865BC: scale a vector in place (ps_muls0 on the paired-single pairs).
extern "C" void fn_800865BC(MTH_tt_Vector3* v, float s) {
    register MTH_tt_Vector3* _p = v;
    register float _s = s;
    register float _b;
    register float _a;
    asm {
        psq_l _a, 0(_p), 0, 0
        psq_l _b, 8(_p), 1, 0
        ps_muls0 _a, _a, _s
        ps_muls0 _b, _b, _s
        psq_st _a, 0(_p), 0, 0
        psq_st _b, 8(_p), 1, 0
    }
}

// 0x800865D8: slot idx of ACT a has bit 1 set in +0x170.
extern "C" long fn_800865D8(char* a, long idx) {
    char* slot = *(char**)(a + idx * 4 + 0x30);
    return (U32AT(slot, 0x170) & 2) != 0;
}

// 0x800865F8: if the owner is absent or has a non-zero +0x20, refresh the transform and clear flag 0x10000.
extern "C" void fn_800865F8(char* a, float t) {
    char* owner = PTRAT(a, 0x28);
    if (owner == 0 || S32AT(owner, 0x20) != 0) {
        if ((U32AT(a, 0x4) & 0x10000) == 0) {
            fn_80086684(a, t);
        }
        U32AT(a, 0x4) &= ~0x10000UL;
        if (S32AT(a, 0x24) != 0) {
            fn_80086DD0(a, t);
        }
    }
}

// 0x80086684: the pose pass of an ACT. With slot-0 flag 4 (frozen) it only copies the cached local matrices
// (skeleton +0x58, one 0x90 matrix per bone 1..n-1) back to the bones. Otherwise: reset the skeleton, put the root at
// identity, evaluate slot 0 (fn_80084AF0), grow the shared pose buffer lbl_8054DDA0 (n matrices), blend slots 1-4
// whose weight is above 0.001 (flag 8: fn_80086130 additive, else fn_800858F4 with 1 - w), copy the root matrix to
// ACT+0x48, run the slot-0 morph transition (frames +0x1B7 at 60 fps), cache the local bone matrices when the skeleton
// asks for it (+0x4 bit 0x10000 or slot-0 +0x38), then re-parent bones whose father changed.
// NONMATCHING: 99.9% only the register of the early-exit loop's pointer differs (target r24 = the slot pointer's register, ours r28);
// the `p == 0 || (m = ...) == 0` form gives the target's `bne L; b END` layout, and the counter is the function-level `i`
extern "C" void fn_80086684(char* a, float t) {
    unsigned long n;
    char* root;
    char* grp;
    char* o;
    long saved;
    unsigned long i;
    grp = PTRAT(a, 0x30);
    n = PTRAT(a, 0x28) != 0 ? U32AT(PTRAT(a, 0x28), 0x30) : 0;
    if ((U32AT(grp, 0x30) & 4) != 0) {
        if (U16AT(grp, 0x28) == 0) {
            char* p = PTRAT(PTRAT(grp, 0x2C), 0x28);
            char* m;
            if (p == 0 || (m = PTRAT(p, 0x58)) == 0) {
                return;
            }
            for (i = 1; i < n; i++, m += 0x90) {
                ((OBJ*)fn_800858A8(PTRAT(a, 0x28), i))->SetLocalMatrix((MTH_tt_TrMatrix*)m);
            }
        }
        return;
    }
    saved = lbl_8054DE78;
    lbl_8054DE78 = 1;
    if (PTRAT(a, 0x28) != 0) {
        fn_800FA7F4(PTRAT(a, 0x28));
    }
    root = PTRAT(a, 0x28) != 0 ? fn_800852EC(PTRAT(a, 0x28), 0) : 0;
    if (root != 0) {
        ((OBJ*)root)->SetLocalMatrix((MTH_tt_TrMatrix*)MTH_gt_TrMatrixIdentity);
    }
    fn_80084AF0(a, 0, 0, t);
    if (lbl_8054DDA4 < n) {
        lbl_8054DDA4 = n;
        fn_800403C4(lbl_804A807C, lbl_8054DDA0);
        lbl_8054DDA0 = (char*)fn_8001CBD8(lbl_804A807C, lbl_8054DDA4 * 0x90);
        memset(lbl_8054DDA0, 0, lbl_8054DDA4 * 0x90);
    }
    for (unsigned char s = 1; s < 5; s++) {
        char* slot = ((char**)(a + 0x30))[s];
        char* sub = slot + 0x178;
        if ((U8AT(sub, 0x6) & 1) != 0) {
            float w = fn_800855CC(sub, PTRAT(a, 0x28), lbl_8054DDA0, a, FLTAT(slot, 0x1C0), t);
            if (!(w <= 0.001f)) {
                if (PTRAT(a, 0x28) != 0) {
                    fn_800FA7F4(PTRAT(a, 0x28));
                }
                fn_80084AF0(a, s, 0, t);
                if ((U8AT(sub, 0x6) & 8) != 0) {
                    fn_80086130(lbl_8054DDA0, lbl_8054DDA4, sub + 0x10, U8AT(sub, 0x6), PTRAT(a, 0x28), U32AT(grp, 0x0), grp + 4, 1, w, a);
                } else {
                    fn_800858F4(lbl_8054DDA0, lbl_8054DDA4, sub + 0x10, U8AT(sub, 0x6), PTRAT(a, 0x28), U32AT(grp, 0x0), grp + 4, 1, 1.0f - w, 0, 0);
                }
            }
        }
    }
    if (root != 0) {
        char* m = PTRAT(root, 0x8);
        char* src = m != 0 ? PTRAT(m, 0xC) : 0;
        if (a + 0x48 != src) {
            memcpy(a + 0x48, src, 0x90);
        }
    }
    if (U8AT(grp, 0x1B7) != 0) {
        t = (0.0f == FLTAT(grp, 0x1C0)) ? t : FLTAT(grp, 0x1C0);
        float lim = (float)(U8AT(grp, 0x1B7) + 1) / 60.0f;
        fn_80083A1C(a, 0, FLTAT(grp, 0x1B8) + t);
        float cur = FLTAT(grp, 0x1BC);
        if (cur >= lim) {
            U8AT(PTRAT(a, 0x30), 0x1B7) = 0;
            fn_80083A1C(a, 0, 0.0f);
        } else {
            float d = lim - FLTAT(grp, 0x1B8);
            fn_800858F4(PTRAT(a, 0x104), U32AT(a, 0x108), 0, 0, PTRAT(a, 0x28), U32AT(grp, 0x0), grp + 4, 1, (lim - cur) / d, 1, a);
        }
    }
    if ((PTRAT(a, 0x28) != 0 && (U32AT(PTRAT(a, 0x28), 0x4) & 0x10000) != 0) || U32AT(grp, 0x38) != 0) {
        if (PTRAT(PTRAT(a, 0x28), 0x58) == 0) {
            U32AT(PTRAT(a, 0x28), 0x5C) = n;
            PTRAT(PTRAT(a, 0x28), 0x58) = (char*)fn_8001CBD8(lbl_804A807C, (U32AT(PTRAT(a, 0x28), 0x5C) - 1) * 0x90);
        }
        for (i = 1; i < n; i++) {
            o = (char*)fn_800858A8(PTRAT(a, 0x28), i);
            char* lst = PTRAT(PTRAT(a, 0x28), 0x20);
            unsigned short rf = U16AT(*(char**)lst + i * U32AT(lst, 0x4), 0x4);
            if (U32AT(PTRAT(a, 0x28), 0x48) == 0 && (U32AT(PTRAT(o, 0x84), 0x4) & 1) == 0 && (rf & 1) != 0) {
                if (fn_800858BC(o) == fn_800858D8(o)) {
                    if (fn_800FA8AC(PTRAT(a, 0x28), i, 1, 0) == 0 && S32AT(a, 0x114) == 1) {
                        ((OBJ*)o)->ReinitTranslation();
                    }
                    if (fn_800FA8AC(PTRAT(a, 0x28), i, 2, 0) == 0 && S32AT(a, 0x114) == 1) {
                        ((OBJ*)o)->ReinitRotation();
                    }
                    if (fn_800FA8AC(PTRAT(a, 0x28), i, 4, 0) == 0 && S32AT(a, 0x114) == 1) {
                        ((OBJ*)o)->ReinitScale();
                    }
                }
            }
            if (fn_800858BC(o) != fn_800858D8(o)) {
                MTH_tt_TrMatrix inv;
                MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)fn_8006D108((void*)fn_800858D8(o), 1, 1));
                MTH_TrMatrixMul((MTH_tt_TrMatrix*)(PTRAT(PTRAT(a, 0x28), 0x58) + (i - 1) * 0x90),
                                (const MTH_tt_TrMatrix*)fn_8006D108(o, 1, 1), &inv);
            } else {
                char* m = PTRAT(o, 0x8);
                char* src = m != 0 ? PTRAT(m, 0xC) : 0;
                char* dst = PTRAT(PTRAT(a, 0x28), 0x58) + (i - 1) * 0x90;
                if (dst != src) {
                    memcpy(dst, src, 0x90);
                }
            }
        }
        U32AT(PTRAT(a, 0x28), 0x48) = 1;
    }
    if (PTRAT(a, 0x28) != 0) {
        for (i = 1; i < n; i++) {
            o = (char*)fn_800858A8(PTRAT(a, 0x28), i);
            char* lst = PTRAT(PTRAT(a, 0x28), 0x20);
            unsigned short rf = U16AT(*(char**)lst + i * U32AT(lst, 0x4), 0x4);
            if (U32AT(PTRAT(a, 0x28), 0x48) == 0 && (U32AT(PTRAT(o, 0x84), 0x4) & 1) == 0 && (rf & 1) != 0) {
                if (fn_800858BC(o) == fn_800858D8(o)) {
                    if (fn_800FA8AC(PTRAT(a, 0x28), i, 1, 0) == 0 && S32AT(a, 0x114) == 1) {
                        ((OBJ*)o)->ReinitTranslation();
                    }
                    if (fn_800FA8AC(PTRAT(a, 0x28), i, 2, 0) == 0 && S32AT(a, 0x114) == 1) {
                        ((OBJ*)o)->ReinitRotation();
                    }
                    if (fn_800FA8AC(PTRAT(a, 0x28), i, 4, 0) == 0 && S32AT(a, 0x114) == 1) {
                        ((OBJ*)o)->ReinitScale();
                    }
                }
            }
            if ((U32AT(o, 0x18) & 8) != 0) {
                if (fn_800858BC(o) != fn_800858D8(o)) {
                    ((OBJ*)o)->HieSetFather((OBJ*)fn_800858D8(o));
                }
            }
        }
        U32AT(PTRAT(a, 0x28), 0x48) = 1;
    }
    lbl_8054DE78 = saved;
}

// 0x80086DD0: per-frame morph step: expressions, then the target blend while the morph time is running.
// (`f3 = (f3 > 0) ? f3 : cur + t` is the target's branch shape: ble to the then-block without the cror of `f3 <= 0`)
extern "C" void fn_80086DD0(char* a, float t) {
    if (PTRAT(a, 0x24) != 0 &&
        (S32AT(a, 0x118) == 1 ||
         (unsigned long)(long)(signed char)U8AT(a, 0x121) ==
             U32AT(lbl_8054E178, 0xD28) % (U32AT(a, 0x11C) + 1))) {
        char* e = PTRAT(a, 0xE4);
        fn_80084AF0(a, 5, 0, t);
        ((MorphContext*)e)->ApplyExpressions(t);
        if (U32AT(e, 0x820) != 0) {
            char* b = PTRAT(a, 0x44);
            if (U8AT(b, 0x1B7) != 0) {
                float f3 = FLTAT(b, 0x1C0);
                f3 = (f3 > lbl_8054F060) ? f3 : FLTAT(b, 0x1BC) + t;
                float f2 = (float)U8AT(b, 0x1B7) / lbl_8054F288;
                if (f3 < f2) {
                    FLTAT(b, 0x1BC) = f3;
                    ((MorphContext*)e)->ApplyTargetBlend((f2 - f3) / (f2 - FLTAT(b, 0x1B8)));
                } else {
                    FLTAT(b, 0x1BC) = lbl_8054F060;
                    U8AT(b, 0x1B7) = 0;
                }
            }
        }
        fn_80086F18(a);
    }
}

// 0x80086F18: apply the MorphContext entries (kind 0 -> fn_80086FD8, kind 1 -> fn_800870F8), then mark it done.
extern "C" void fn_80086F18(char* a) {
    fn_80087138(a);
    if (PTRAT(a, 0x28) == 0) {
        return;
    }
    unsigned long off;
    char* e = PTRAT(a, 0xE4);
    unsigned long n = U32AT(e, 0x820);
    unsigned long i;
    if (n == 0) {
        return;
    }
    for (i = 0, off = 0; i < n; i++, off += 4) {
        char* rec = e + off;
        char** tbl = (char**)PTRAT(PTRAT(a, 0x24), 0x10C);
        char* ent = tbl[U32AT(rec, 0x824)];
        switch (S32AT(ent, 0)) {
        case 0:
            fn_80086FD8(a, ent, FLTAT(rec, 0xA24));
            break;
        case 1:
            fn_800870F8(a, ent, FLTAT(rec, 0xA24));
            break;
        }
    }
    U32AT(e, 0x4) = 1;
}

// 0x80086FD8: morph-target record (12-byte entries at owner+0x930) -> visual instance list (+0x404 count).
struct ACT_MorphRec { unsigned long grp; unsigned long ent; unsigned long v; };   // 12-byte record at owner+0x930
struct ACT_MorphInst { char pad0[4]; unsigned long id[128]; float w[128]; unsigned long n; };   // visual instance list
struct ACT_MdfVt {                                                                // modifier: virtual +0x68
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23();
    virtual void* GetVisualInstance();                                            // vtable +0x68
};
extern "C" void fn_80086FD8(char* a, char* ent, float f) {
    char* ownerTbl = PTRAT(a, 0x24);
    ACT_MorphRec* recs = *(ACT_MorphRec**)(ownerTbl + 0x930);
    unsigned long i = U32AT(ent, 0x4);
    unsigned long v31 = recs[i].v;
    char* k = ((char**)PTRAT(ownerTbl, 0x118))[recs[i].grp];
    unsigned short* idp = ((unsigned short**)PTRAT(k, 0xC))[recs[i].ent];
    long v = (long)fn_800852EC(PTRAT(a, 0x28), U16AT(k, 0));
    if (v != 0) {
        char* t = (char*)((ViD*)lbl_8054DD84)->po_ModifierFindByID((TOOarray*)(v + 0x2C), 3, *idp);
        if (t != 0) {
            char* geo = (char*)((MDF*)t)->po_GetGeometric(-1);
            if (geo != 0) {
                char* g2 = (char*)((K3D_geometric*)geo)->po_GetGOM(GOM_Type_3, 0);
                if (g2 != 0) {
                    void* r = ((ACT_MdfVt*)t)->GetVisualInstance();
                    ACT_MorphInst* inst = (ACT_MorphInst*)((GOM_morph*)g2)->pt_SearchInstance((K3D_VisualInstance*)r, 0);
                    inst->id[inst->n] = v31;
                    inst->w[inst->n] = f;
                    inst->n = inst->n + 1;
                }
            }
        }
    }
}

// 0x800870F0: address of the embedded list header.
extern "C" char* fn_800870F0(char* a) {
    return a + 0x20;
}

// 0x800870F8: append a (record key, weight) pair to the owner's MorphContext list and reset its blend to 1.
struct ACT_MorphList { unsigned long key[128]; float val[128]; unsigned long n; float w; };
extern "C" void fn_800870F8(char* a, char* rec, float f) {
    ACT_MorphList* mc = (ACT_MorphList*)PTRAT(PTRAT(a, 0x28), 0x38);
    mc->key[mc->n] = U32AT(rec, 0x4);
    mc->val[mc->n] = f;
    mc->w = 1.0f;
    mc->n++;
}

// 0x80087138: flush the pending modifier writes of the morph list (count +0x110 of the owner table at +0x24).
struct ACT_GomVt {                                                                // GOM_morph: virtual +0x1C
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void SetVisualInstance(void* inst);                                  // vtable +0x1C
};
extern "C" void fn_80087138(char* a) {
    char* e = PTRAT(a, 0xE4);
    char* rec;
    if (U32AT(e, 0x4) == 0) {
        return;
    }
    if (PTRAT(a, 0x28) != 0) {
        fn_801612E4(PTRAT(a, 0x28));
    }
    for (unsigned long i = 0; i < U32AT(PTRAT(a, 0x24), 0x110); i++) {
        char* g = ((char**)PTRAT(PTRAT(a, 0x24), 0x118))[i];
        for (unsigned long j = 0; j < U32AT(g, 0x4); j++) {
            rec = ((char**)PTRAT(g, 0xC))[j];
            long v;
            if (PTRAT(a, 0x28) != 0) {
                v = (long)fn_800852EC(PTRAT(a, 0x28), U16AT(g, 0));
            } else {
                v = 0;
            }
            if (v != 0) {
                char* t = (char*)((ViD*)lbl_8054DD84)->po_ModifierFindByID((TOOarray*)(v + 0x2C), 3, U16AT(rec, 0));
                if (t != 0) {
                    char* geo = (char*)((MDF*)t)->po_GetGeometric(-1);
                    if (geo != 0) {
                        char* g2 = (char*)((K3D_geometric*)geo)->po_GetGOM(GOM_Type_3, 0);
                        if (g2 != 0) {
                            void* r = ((ACT_MdfVt*)t)->GetVisualInstance();
                            ((ACT_GomVt*)g2)->SetVisualInstance(r);
                        }
                    }
                }
            }
        }
    }
    U32AT(e, 0x4) = 0;
}

// 0x80087278: sum of the 0x14-byte entries (count at +0x140) through fn_800872F0.
extern "C" float fn_80087278(char* a) {
    float f = lbl_8054F060;
    unsigned long off, i;
    for (i = 0, off = 0; i < U8AT(a, 0x140); i++, off += 0x14) {
        f += fn_800872F0(a + off);
    }
    return f;
}

// 0x800872F0: scaled term fn_80196B88(a->0) * a->0xC / a->0x10 when a->0 is set and a->0x10 > 0, else 0.
extern "C" float fn_800872F0(char* a) {
float r = 0.0f;
    if (S32AT(a, 0) != 0) {
        r = fn_80196B88(S32AT(a, 0), 0); r *= U8AT(a, 0xC);
        if (FLTAT(a, 0x10) > 0.0f) { r /= FLTAT(a, 0x10); } else { r = 0.0f; }
    }
    return r;
}

// 0x80087370: bit 0x1B0 of slot idx is set.
extern "C" long fn_80087370(char* a, long idx) {
    char* slot = *(char**)(a + idx * 4 + 0x30);
    return U32AT(slot, 0x1B0) != 0;
}

// 0x8008738C: merge the ACT list, then request the slot update when the first slot is idle and listed.
extern "C" void fn_8008738C(char* a, char* b, long c) {
    ACT::MergeAck((ACT_tt_Kit*)PTRAT(a, 0x20), (ACT_tt_Kit*)b, (unsigned long)c, (ACT*)a);
    char* slot = PTRAT(a, 0x30);
    if (U32AT(slot, 0x40) == 0) {
        unsigned short idx = U16AT(slot, 0x48);
        if (U32AT(PTRAT(a, 0x20), idx * 4) != 0) {
            fn_80083A44(a, 0, idx, 1);
        }
    }
}

// 0x800873F8: per-frame ACT refresh. Counts the slots with an object (and those whose object +0x142 bit 3 is set and
// whose anim id, transition and morph frames are unchanged); if anything changed: clear +0x10C, flush the pending
// signals, run the pose pass fn_800865F8 with the morph time +0xD8 (or the frame time lbl_8054DBB8 when unset, -1),
// latch the slot times, then apply root motion: the slot-0 object flags (+0xE) bit 0 move the 0x15 modifier's
// velocity (+0x310) = (ACT+0xC8 delta * object rotation) / frame time; bits 0-2 otherwise go to the OBJ matrix.
extern "C" void fn_800873F8(char* a) {
    if (PTRAT(a, 0x20) != 0 || PTRAT(a, 0x24) != 0) {
        char* slot;
        unsigned long used;
        unsigned long same;
        same = 0;
        used = 0;
        for (unsigned long i = 0; i < 6; i++) {
            slot = ((char**)(a + 0x30))[i];
            char* obj = PTRAT(slot, 0x40);
            if (obj != 0) {
                used++;
                if ((U8AT(obj, 0x142) & 8) != 0) {
                    if (U16AT(slot, 0x174) == U16AT(slot, 0x48) && S32AT(slot, 0x1B0) == 0 && U8AT(slot, 0x1B7) == 0) {
                        same++;
                    } else {
                        U16AT(slot, 0x174) = U16AT(slot, 0x48);
                    }
                }
            }
        }
        if (used == 0 || used != same) {
            U32AT(a, 0x10C) = 0;
            if (S32AT(a, 0xF8) != 0) {
                fn_80087DB8(a);
            }
            float t = FLTAT(a, 0xD8);
            if (t < 0.0f) {
                t = lbl_8054DBB8;
            }
            FLTAT(a, 0xD8) = -1.0f;
            fn_800865F8(a, t);
            for (unsigned long i = 0; i < 6; i++) {
                char* s = ((char**)(a + 0x30))[i];
                FLTAT(s, 0x1C0) = 0.0f;
                FLTAT(s, 0x1B8) = FLTAT(s, 0x1BC);
                if (i < 5) {
                    FLTAT(s, 0x184) = FLTAT(s, 0x180);
                }
            }
            char* o = PTRAT(PTRAT(a, 0x30), 0x44);
            unsigned long f = o != 0 ? U8AT(o, 0xE) : 0;
            if ((f & 7) != 0) {
                if ((f & 1) != 0) {
                    unsigned long idx = ((OBJ*)PTRAT(a, 0x18))->u32_ModifierFindByType(0x15, 0xFFFFFFFF);
                    if (idx != 0xFFFFFFFF) {
                        char* obj = PTRAT(a, 0x18);
                        char* ent = *(char**)(PTRAT(obj, 0x2C) + idx * U32AT(obj, 0x30));
                        if (ent != 0) {
                            MTH_tt_Vector3 out;
                            register char* _m = (char*)fn_8006D108(obj, 1, 1);
                            register char* _a = a;
                            register MTH_tt_Vector3* _o = &out;
                            register float vxy, vz, row, acc, mrg;
                            asm {
                                psq_l vxy, 0xc8(_a), 0, 0
                                psq_l row, 0x40(_m), 0, 0
                                psq_l vz, 0xd0(_a), 1, 0
                                ps_muls0 acc, row, vxy
                                psq_l row, 0x50(_m), 0, 0
                                ps_madds1 acc, row, vxy, acc
                                psq_l row, 0x60(_m), 0, 0
                                ps_madds0 acc, row, vz, acc
                                psq_st acc, 0(_o), 0, 0
                                psq_l acc, 0x48(_m), 1, 0
                                psq_l row, 0x58(_m), 1, 0
                                ps_merge00 mrg, acc, row
                                psq_l row, 0x68(_m), 1, 0
                                ps_mul acc, vxy, mrg
                                ps_mul mrg, vz, row
                                ps_sum0 vxy, acc, row, acc
                                ps_add vxy, mrg, vxy
                                psq_st vxy, 8(_o), 1, 0
                            }
                            float dt = lbl_8054DBB8;
 fn_800865BC(&out, (0.0f == dt) ? 0.0f : (float)__fres(dt));
                            out.z = FLTAT(ent, 0x318);
                            register char* _e = ent;
                            register MTH_tt_Vector3* _s = &out;
                            register float cp;
                            asm {
                                psq_l cp, 0(_s), 0, 0
                                psq_st cp, 0x310(_e), 0, 0
                                psq_l cp, 8(_s), 1, 0
                                psq_st cp, 0x318(_e), 1, 0
                            }
                            U32AT(ent, 0x31C) |= 0x100;
                            f &= ~1;
                        }
                    }
                }
                if (f != 0) {
                    MTH_tt_TrMatrix m;
                    fn_80189494(&m, PTRAT(a, 0x18), a + 0x48, f & 1, f & 2, f & 4);
                    ((OBJ*)PTRAT(a, 0x18))->SetMatrix(&m, 1, 1);
                }
            }
        }
    }
}

// 0x80087698: constructor of an ACT (base ctor, vtable, six 0x1D8-byte slot blocks, the signal hash at +0xE8 with
// 2^5 buckets, the trigger list). The bucket count is written through the field (+0xFC) so the shift stays a slw.
typedef TOOvector<TOOhash<unsigned long, TOOvector<EVE_tt_Signal*, unsigned long, 0>*, 4>::Element, unsigned long, 0> ACT_SigVec;
extern "C" char* fn_80087698(char* a) {
    unsigned long n;
    fn_80120F20(a);
    *(char**)a = lbl_8044A530;
    U32AT(a, 0xEC) = 0;
    U32AT(a, 0xF0) = 0;
    U32AT(a, 0xF4) = 0;
    U32AT(a, 0xF8) = 0;
    U32AT(a, 0xFC) = 0;
    U32AT(a, 0x100) = 0;
    U16AT(a, 0xA) = 0xF;
    U32AT(a, 0x20) = 0;
    U32AT(a, 0x24) = 0;
    U32AT(a, 0x2C) = 0;
    U32AT(a, 0x28) = 0;
    U32AT(a, 0xE4) = 0;
    for (unsigned long i = 0; i < 6; i++) {
        char* m = (char*)fn_8001CBD8(lbl_804A807C, 0x1D8);
        if (m != 0) {
            fn_80087830(m);
        }
        ((char**)(a + 0x30))[i] = m;
    }
    fn_80085184(a + 0x48);
    FLTAT(a, 0xD8) = -1.0f;
    for (unsigned long i = 0; i < 5; i++) {
        U32AT(((char**)(a + 0x30))[i], 0x30) |= 3;
        U32AT(((char**)(a + 0x30))[i], 0x3C) = 0;
    }
    memset(a + 0xDC, 0, 8);
    U16AT(a, 0xDC) = 0xFFFF;
    U16AT(a, 0xDE) = 0xFFFF;
    U32AT(a, 0xFC) = 5;
    n = 1 << U32AT(a, 0xFC);
    U32AT(a, 0x100) = n - 1;
    S32AT(a, 0xE8) = -1;
    if (n > U32AT(a, 0xF4)) {
        ((ACT_SigVec*)(a + 0xEC))->SetMaxSize(n);
    }
    U32AT(a, 0xF0) = n;
    fn_80087920(a + 0xE8);
    U32AT(a, 0x104) = 0;
    U32AT(a, 0x108) = 0;
    U32AT(a, 0x10C) = 0;
    U32AT(a, 0x110) = 0;
    U32AT(a, 0x114) = 0;
    U8AT(a, 0x120) = 0;
    U32AT(a, 0x118) = 1;
    *(signed char*)(a + 0x121) = -1;
    lbl_8054DDA8++;
    return a;
}

// 0x80087830: reset an ACT slot (fields at +0x0..+0x1D4, lists at +0x4 / +0x28 / +0x50 / +0xE0 / +0x178).
extern "C" void fn_80087830(char* a) {
    U32AT(a, 0) = 0;
    U32AT(a, 0x1AC) = 0;
    U32AT(a, 0x1B0) = 0;
    U16AT(a, 0x1B4) = 0xFFFF;
    U8AT(a, 0x1B6) = 0;
    U8AT(a, 0x1B7) = 0;
    FLTAT(a, 0x1B8) = 0.0f;
    FLTAT(a, 0x1BC) = 0.0f;
    FLTAT(a, 0x1C0) = 0.0f;
    U16AT(a, 0x1C4) = 0xFFFF;
    FLTAT(a, 0x1C8) = 0.0f;
    U32AT(a, 0x1CC) = 0;
    U16AT(a, 0x1D0) = 0xFFFF;
    FLTAT(a, 0x1D4) = 1.0f;
    memset(a + 4, 0, 0x24);
    memset(a + 0x28, 0, 0x18);
    memset(a + 0x178, 0, 0x34);
    U32AT(a, 0x40) = 0;
    U32AT(a, 0x44) = 0;
    U16AT(a, 0x48) = 0xFFFF;
    U8AT(a, 0x4A) = 0xFF;
    U8AT(a, 0x4B) = 1;
    FLTAT(a, 0x4C) = 1.0f;
    fn_80085184(a + 0x50);
    fn_80085184(a + 0xE0);
    U32AT(a, 0x170) = 0;
    U16AT(a, 0x174) = 0xFFFF;
}

// 0x80087920: fill the list entries (+0x4, stride 8) with the header word at +0x0, then reset the count at +0x10.
// (array of 8-byte entries: the indexed form gives the target registers)
extern "C" void fn_80087920(char* a) {
    unsigned long n = U32AT(a, 0x8);
    struct E_ { unsigned long w[2]; };
    for (unsigned long i = 0; i < n; i++) {
        ((E_*)PTRAT(a, 0x4))[i].w[1] = U32AT(a, 0x0);
    }
    U32AT(a, 0x10) = 0;
}

// 0x80087958: destructor (vtable reset, instance count, six slot blocks, the signal hash, optional delete).
extern "C" char* fn_80087958(char* a, short flags) {
    if (a != 0) {
        *(char**)a = lbl_8044A530;
        unsigned long cnt = lbl_8054DDA8 - 1;
        lbl_8054DDA8 = cnt;
        if (cnt == 1) {
            if (lbl_8054DDA0 != 0) {
                fn_800403C4(lbl_804A807C, lbl_8054DDA0);
            }
            lbl_8054DDA0 = 0;
            lbl_8054DDA4 = 0;
        }
        for (unsigned long i = 0; i < 6; i++) {
            fn_800403C4(lbl_804A807C, *(char**)(a + i * 4 + 0x30));
        }
        ((TOOhash<unsigned long, TOOvector<EVE_tt_Signal*, unsigned long, 0>*, 4>*)(a + 0xE8))->~TOOhash();
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, a);
        }
    }
    return a;
}

// 0x80087A28: take the given instance or allocate one (0x124 bytes) and set its owner at +0x18.
// (the nested ternary with the comma gives the target's `beq L; b M; L:` layout)
extern "C" char* fn_80087A28(char* owner, char* p) {
    p = (p != 0) ? p : ((p = (char*)fn_8001CBD8(lbl_804A807C, 0x124)), ((p != 0) ? (void)(p = fn_80087698(p)) : (void)0), p);
    PTRAT(p, 0x18) = owner;
    return p;
}

// 0x80087A88: ACT::po_GetNewInstance(OBJ*, MDF*) (member; the this pointer is unused) forwards to fn_80087A28.
void* ACT::po_GetNewInstance(OBJ* o, MDF* m) {
    return fn_80087A28((char*)o, (char*)m);
}

// 0x80087A94: set the slot count and the last index, then refresh the slot list.
extern "C" void fn_80087A94(char* a, long n) {
    S32AT(a, 0x118) = n;
    S32AT(a, 0x11C) = n - 1;
    fn_80085310(a);
}
