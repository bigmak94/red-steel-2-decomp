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
extern float lbl_8054F080;                  // 1.0f (blend default)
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
extern "C" void fn_800FA7F4();
extern "C" void* fn_800858A8(char* a, unsigned long idx);
extern "C" float fn_800855CC(char* s, char* a, char* dst, char* prev, float f1, float f2);
extern "C" void fn_800858F4(long a, unsigned long b, char* c, char* d, char* e, char* f, char* g, float h, float i);
extern "C" void fn_80083A1C(char* a, unsigned long kind, float x, float y);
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
extern "C" long fn_800832F4(long a, unsigned short b);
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
extern "C" void fn_80120F20();
extern "C" void fn_801612E4();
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
// NONMATCHING: 94.5% fsel lerp: register order of the (1-t)*a + b*t terms differs
extern "C" float fn_80085FD0(float a, float b, float t) {
    float bt = b * t;
    float omt = lbl_8054F078 - t;
    float lerp = omt * a + bt;
    float r = (float)__fsel(t - lbl_8054F078, b, lerp);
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

// 0x80086130: per-bone pose update of an EVE group (0x90-byte matrices, one per entry of the group list).
// NONMATCHING: 93.1% stack matrix temporaries are placed differently; the flag word after sp198 is approximated
#define TM_(x) ((MTH_tt_TrMatrix*)(x))
#define M44_(x) ((MTH_tt_Matrix44*)(x))
#define V3_(x) ((MTH_tt_Vector3*)(x))
#define FP_(x) ((float*)(x))
extern "C" void fn_80086130(char* arg0, long arg2, unsigned char arg3, char* arg4, long arg7, float farg0, char* act) {
    char sp238[0x90], sp1A8[0x90], sp88[0x90], sp118[0x90];
    char sp158[0x40], sp48[0x40], sp278[0x40], sp2B8[0x40], sp8[0x40], sp18[0x40], sp28[0x40];
    char sp198[0x0C];
    fn_80085184(sp238);
    unsigned long count = U32AT(arg4, 0x30);
    long off = 0;
    for (unsigned long i = 0; i < count; i++) {
        char* list20 = PTRAT(arg4, 0x20);
        char* list24 = PTRAT(arg4, 0x24);
        char* obj = ((char**)list24)[i * U32AT(arg4, 0x28) / 4];
        char* rec = *(char**)list20 + i * U32AT(list20, 0x4);
        unsigned short rec4 = U16AT(rec, 0x4);
        unsigned short lo = fn_800F9960(arg4, obj, rec, list24);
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
                if (fn_800858BC(obj) != h) {
                    fn_800858D8(obj);
                    MTH_TrMatrixMul(TM_(sp238), TM_(arg0 + off), TM_(fn_8006D108((void*)1, 1, 0)));
                    fn_800858BC(obj);
                    MTH_TrMatrixInvert(TM_(sp1A8), TM_(fn_8006D108((void*)1, 1, 0)));
                    MTH_TrMatrixMul(TM_(sp88), TM_(sp238), TM_(sp1A8));
                    ((OBJ*)obj)->SetLocalMatrix(TM_(sp88));
                } else {
                    ((OBJ*)obj)->SetLocalMatrix(TM_(arg0 + off));
                }
            }
        } else {
            unsigned long h = fn_800858D8(obj);
            if (fn_800858BC(obj) != h) {
                fn_800858D8(obj);
                MTH_TrMatrixInvert(TM_(sp1A8), TM_(fn_8006D108((void*)1, 1, 0)));
                MTH_TrMatrixMul(TM_(sp88), TM_(fn_8006D108(obj, 1, 1)), TM_(sp1A8));
            } else {
                char* p8 = PTRAT(obj, 0x8);
                char* src = p8 != 0 ? PTRAT(p8, 0xC) : 0;
                if (sp88 != src) {
                    memcpy(sp88, src, 0x90);
                }
            }
            MTH_TrMatrixInvert(TM_(sp1A8), TM_(((OBJ*)obj)->pt_GetMatrixInit()));
            MTH_TrMatrixMul(TM_(sp118), TM_(sp88), TM_(sp1A8));
            fn_800865BC(V3_(sp198), farg0);
            MTH_Matrix44Blend(M44_(sp48), &MTH_gt_Matrix44Identity, M44_(sp158), farg0);
            fn_80036CC0(sp158, sp48);
            // m2c reads this flag from the stack word after sp198 (approximate).
            if ((U32AT(sp198, 0xC) & 1) != 0) {
                fn_8003A818(FP_(sp8), sp118);
                fn_800865BC(V3_(sp8), farg0);
                fn_800865BC(V3_(sp18), farg0);
                fn_800865BC(V3_(sp28), farg0);
                fn_80085FF8(sp118, FP_(sp8));
            }
            fn_8003A6C4(sp238, sp118, arg0 + off);
            fn_80085184(sp88);
            if ((arg3 & 0x10) == 0) {
                fn_80085FBC(sp88, sp2B8);
            } else {
                fn_80085FBC(sp88, arg0 + off + 0x80);
            }
            if ((arg3 & 0x20) == 0) {
                MTH_TrMatrixSetRotation(TM_(sp88), M44_(sp278));
            } else {
                MTH_TrMatrixSetRotation(TM_(sp88), M44_(arg0 + off + 0x40));
            }
            if ((U32AT(arg0 + off, 0x8C) & 1) != 0) {
                fn_8003A818(FP_(sp8), sp88);
                fn_80085FF8(sp88, FP_(sp8));
            }
            unsigned long h2 = fn_800858D8(obj);
            if (fn_800858BC(obj) != h2) {
                fn_800858D8(obj);
                MTH_TrMatrixMul(TM_(sp238), TM_(sp88), TM_(fn_8006D108((void*)1, 1, 0)));
                fn_800858BC(obj);
                MTH_TrMatrixInvert(TM_(sp1A8), TM_(fn_8006D108((void*)1, 1, 0)));
                MTH_TrMatrixMul(TM_(sp88), TM_(sp238), TM_(sp1A8));
                ((OBJ*)obj)->SetLocalMatrix(TM_(sp88));
            } else {
                ((OBJ*)obj)->SetLocalMatrix(TM_(sp88));
            }
        }
        ((OBJ*)obj)->HieComputeGlobalWithLocal();
        off += 0x90;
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

// 0x80086684: the pose pass of an ACT: rebuild the per-slot matrices (lbl_8054DDA0 block), then the slot updates.
// NONMATCHING: 76.0% calls into fn_800858F4 / fn_80083A1C / fn_80086130 use approximated arguments; second matrix loop reconstructed
extern "C" void fn_80086684(char* a, float t) {
    char* b28 = PTRAT(a, 0x28);
    char* grp = PTRAT(a, 0x30);
    unsigned long n = b28 != 0 ? U32AT(b28, 0x30) : 0;
    if ((U32AT(grp, 0x30) & 4) != 0) {
        if (U32AT(grp, 0x28) == 0) {
            char* p = PTRAT(PTRAT(grp, 0x2C), 0x28);
            if (p != 0) {
                char* q = PTRAT(p, 0x58);
                if (q == 0) {
                    return;
                }
                for (unsigned long r = 1; r < n; r++) {
                    ((OBJ*)fn_800858A8(b28, r))->SetLocalMatrix((MTH_tt_TrMatrix*)q);
                    q += 0x90;
                }
                return;
            }
        }
        return;
    }
    long saved = lbl_8054DE78;
    lbl_8054DE78 = 1;
    if (b28 != 0) {
        fn_800FA7F4();
    }
    char* var30 = 0;
    if (b28 != 0) {
        var30 = fn_800852EC(0, 0);
    }
    if (var30 != 0) {
        ((OBJ*)var30)->SetLocalMatrix((MTH_tt_TrMatrix*)MTH_gt_TrMatrixIdentity);
    }
    fn_80084AF0(a, 0, 0, t);
    if (lbl_8054DDA4 < n) {
        lbl_8054DDA4 = n;
        fn_800403C4(lbl_804A807C, lbl_8054DDA0);
        lbl_8054DDA0 = (char*)fn_8001CBD8(lbl_804A807C, lbl_8054DDA4 * 0x90);
        memset(lbl_8054DDA0, 0, lbl_8054DDA4 * 0x90);
    }
    unsigned long s = 1;
    do {
        char* slot = PTRAT(a, 0x30 + s * 4);
        char* sub = slot + 0x178;
        if ((U8AT(sub, 0x6) & 1) != 0) {
            float r = fn_800855CC(sub, b28, lbl_8054DDA0, a, FLTAT(slot, 0x1C0), t);
            if (r != lbl_8054F270) {
                if (b28 != 0) {
                    fn_800FA7F4();
                }
                fn_80084AF0(a, s, 0, t);
                if ((U8AT(sub, 0x6) & 8) != 0) {
                    fn_80086130(lbl_8054DDA0, lbl_8054DDA4, (unsigned char)1, sub + 0x10, U32AT(grp, 0x0), t, a);
                } else {
                    fn_800858F4(0, lbl_8054DDA4, sub + 0x10, b28, 0, 0, 0, 0.0f, r);
                }
            }
        }
        s++;
    } while (s < 5);
    if (var30 != 0) {
        char* m = PTRAT(var30, 0x8);
        char* src = m != 0 ? PTRAT(m, 0xC) : 0;
        if (a + 0x48 != src) {
            memcpy(a + 0x48, src, 0x90);
        }
    }
    if (U8AT(grp, 0x1B7) != 0) {
        float f0 = FLTAT(grp, 0x1C0);
        float fv = t;
        if (lbl_8054F060 != f0) {
            fv = f0;
        }
        float f2 = (float)(U8AT(grp, 0x1B7) + 1);
        float f29 = f2 / lbl_8054F288;
        fn_80083A1C(a, 0, FLTAT(grp, 0x1B8) + fv, f2);
        float f0b = FLTAT(grp, 0x1BC);
        if (f0b == f29) {
            U8AT(grp, 0x1B7) = 0;
            fn_80083A1C(a, 0, lbl_8054F060, 0.0f);
        } else {
            fn_800858F4((long)U32AT(a, 0x104), U32AT(a, 0x108), 0, 0, PTRAT(a, 0x28), 0, 0, 1.0f, (f29 - f0b) / (f29 - FLTAT(grp, 0x1B8)));
        }
    }
    char* b = PTRAT(a, 0x28);
    if ((b != 0 && (U32AT(b, 0x4) & 0x10000) != 0) || U32AT(grp, 0x38) != 0) {
        if (PTRAT(b, 0x58) == 0) {
            U32AT(b, 0x5C) = n;
            PTRAT(PTRAT(a, 0x28), 0x58) = (char*)fn_8001CBD8(lbl_804A807C, (U32AT(PTRAT(a, 0x28), 0x5C) - 1) * 0x90);
        }
        for (unsigned long q = 1; q < n; q++) {
            char* o = (char*)fn_800858A8(PTRAT(a, 0x28), q);
            char* ac = PTRAT(a, 0x28);
            char* lst = PTRAT(ac, 0x20);
            if (U32AT(ac, 0x48) == 0 && (U32AT(PTRAT(o, 0x84), 0x4) & 1) == 0 &&
                (U32AT(*(char**)lst + q * U32AT(lst, 0x4), 0x4) & 1) != 0) {
                unsigned long h = fn_800858D8(o);
                if (fn_800858BC(o) == h) {
                    if (fn_800FA8AC(PTRAT(a, 0x28), q, 1, 0) == 0 && S32AT(a, 0x114) == 1) {
                        ((OBJ*)o)->ReinitTranslation();
                    }
                    if (fn_800FA8AC(PTRAT(a, 0x28), q, 2, 0) == 0 && S32AT(a, 0x114) == 1) {
                        ((OBJ*)o)->ReinitRotation();
                    }
                    if (fn_800FA8AC(PTRAT(a, 0x28), q, 4, 0) == 0 && S32AT(a, 0x114) == 1) {
                        ((OBJ*)o)->ReinitScale();
                    }
                }
            }
            unsigned long h2 = fn_800858D8(o);
            if (fn_800858BC(o) != h2) {
                fn_800858D8(o);
                char* dst = PTRAT(PTRAT(a, 0x28), 0x58) + (q - 1) * 0x90;
                char sp10[0x90];
                MTH_TrMatrixInvert((MTH_tt_TrMatrix*)sp10, (const MTH_tt_TrMatrix*)fn_8006D108((void*)1, 1, 0));
                MTH_TrMatrixMul((MTH_tt_TrMatrix*)dst, (const MTH_tt_TrMatrix*)fn_8006D108(o, 1, 1), (const MTH_tt_TrMatrix*)sp10);
            } else {
                char* m = PTRAT(o, 0x8);
                char* src = m != 0 ? PTRAT(m, 0xC) : 0;
                char* dst = PTRAT(PTRAT(a, 0x28), 0x58) + (q - 1) * 0x90;
                if (dst != src) {
                    memcpy(dst, src, 0x90);
                }
            }
        }
        U32AT(PTRAT(a, 0x28), 0x48) = 1;
    }
    if (PTRAT(a, 0x28) != 0) {
        for (unsigned long q = 1; q < n; q++) {
            char* o = (char*)fn_800858A8(PTRAT(a, 0x28), q);
            char* ac = PTRAT(a, 0x28);
            char* lst = PTRAT(ac, 0x20);
            if (U32AT(ac, 0x48) == 0 && (U32AT(PTRAT(o, 0x84), 0x4) & 1) == 0 &&
                (U32AT(*(char**)lst + q * U32AT(lst, 0x4), 0x4) & 1) != 0) {
                unsigned long h = fn_800858D8(o);
                if (fn_800858BC(o) == h) {
                    if (fn_800FA8AC(PTRAT(a, 0x28), q, 1, 0) == 0 && S32AT(a, 0x114) == 1) {
                        ((OBJ*)o)->ReinitTranslation();
                    }
                    if (fn_800FA8AC(PTRAT(a, 0x28), q, 2, 0) == 0 && S32AT(a, 0x114) == 1) {
                        ((OBJ*)o)->ReinitRotation();
                    }
                    if (fn_800FA8AC(PTRAT(a, 0x28), q, 4, 0) == 0 && S32AT(a, 0x114) == 1) {
                        ((OBJ*)o)->ReinitScale();
                    }
                }
            }
            if ((U32AT(o, 0x18) & 8) != 0) {
                unsigned long h4 = fn_800858D8(o);
                if (fn_800858BC(o) != h4) {
                    ((OBJ*)o)->HieSetFather((OBJ*)fn_800858D8(o));
                }
            }
        }
        U32AT(PTRAT(a, 0x28), 0x48) = 1;
    }
    lbl_8054DE78 = saved;
}

// 0x80086DD0: per-frame morph step: expressions, then the target blend while the morph time is running.
// NONMATCHING: 97.0% float register allocation of the blend terms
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
                if (f3 <= lbl_8054F060) {
                    f3 = FLTAT(b, 0x1BC) + t;
                }
                float f2 = (float)U8AT(b, 0x1B7) / lbl_8054F288;
                if (f3 < f2) {
                    FLTAT(b, 0x1BC) = f3;
                    float num = f2 - f3;
                    float den = f2 - FLTAT(b, 0x1B8);
                    ((MorphContext*)e)->ApplyTargetBlend(num / den);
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
// NONMATCHING: 98.6% register assignment of the loop index and the byte offset
extern "C" void fn_80086F18(char* a) {
    fn_80087138(a);
    if (PTRAT(a, 0x28) == 0) {
        return;
    }
    char* e = PTRAT(a, 0xE4);
    unsigned long n = U32AT(e, 0x820);
    if (n == 0) {
        return;
    }
    unsigned long i = 0;
    unsigned long off = 0;
    for (; i < n; i++) {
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
        off += 4;
    }
    U32AT(e, 0x4) = 1;
}

// 0x80086FD8: morph-target record (12-byte entries at owner+0x930) -> visual instance list (+0x404 count).
// NONMATCHING: 93.5% register allocation of the record loads
extern "C" void fn_80086FD8(char* a, char* ent, float f) {
    char* ownerTbl = PTRAT(a, 0x24);
    unsigned long off = U32AT(ent, 0x4) * 12;
    char* rec12 = PTRAT(ownerTbl, 0x930) + off;
    unsigned long v31 = U32AT(rec12, 0x8);
    char* k = ((char**)PTRAT(ownerTbl, 0x118))[U32AT(rec12, 0x0)];
    unsigned short* idp = ((unsigned short**)PTRAT(k, 0xC))[U32AT(rec12, 0x4)];
    long v = (long)fn_800852EC(PTRAT(a, 0x28), U16AT(k, 0));
    if (v != 0) {
        char* t = (char*)((ViD*)lbl_8054DD84)->po_ModifierFindByID((TOOarray*)(v + 0x2C), 3, *idp);
        if (t != 0) {
            char* geo = (char*)((MDF*)t)->po_GetGeometric(-1);
            if (geo != 0) {
                char* g2 = (char*)((K3D_geometric*)geo)->po_GetGOM(GOM_Type_3, 0);
                if (g2 != 0) {
                    void* r = ((void* (*)(void*))(*(void***)t)[0x68 / 4])(t);
                    char* inst = (char*)((GOM_morph*)g2)->pt_SearchInstance((K3D_VisualInstance*)r, 0);
                    U32AT(inst, U32AT(inst, 0x404) * 4 + 0x4) = v31;
                    FLTAT(inst, U32AT(inst, 0x404) * 4 + 0x204) = f;
                    U32AT(inst, 0x404) = U32AT(inst, 0x404) + 1;
                }
            }
        }
    }
}

// 0x800870F0: address of the embedded list header.
extern "C" char* fn_800870F0(char* a) {
    return a + 0x20;
}

// 0x800870F8: append a (record key, float) pair to the MorphContext list and reset the float at +0x404.
// NONMATCHING: 87.5% load order of the list header and the float constant
extern "C" void fn_800870F8(char* a, char* rec, float f) {
    char* mc = PTRAT(PTRAT(a, 0x28), 0x38);
    U32AT(mc, U32AT(mc, 0x400) * 4) = U32AT(rec, 0x4);
    FLTAT(mc + U32AT(mc, 0x400) * 4, 0x200) = f;
    FLTAT(mc, 0x404) = lbl_8054F078;
    U32AT(mc, 0x400) = U32AT(mc, 0x400) + 1;
}

// 0x80087138: flush the pending modifier writes of the morph list (count +0x110 of the owner table at +0x24).
// NONMATCHING: 93.5% register use in the flush loop; the virtual calls are written as raw vtable calls
extern "C" void fn_80087138(char* a) {
    char* e = PTRAT(a, 0xE4);
    if (U32AT(e, 0x4) == 0) {
        return;
    }
    if (PTRAT(a, 0x28) != 0) {
        fn_801612E4();
    }
    for (unsigned long i = 0; i < U32AT(PTRAT(a, 0x24), 0x110); i++) {
        char* g = ((char**)PTRAT(PTRAT(a, 0x24), 0x118))[i];
        for (unsigned long j = 0; j < U32AT(g, 0x4); j++) {
            char* rec = ((char**)PTRAT(g, 0xC))[j];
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
                            void* r = ((void* (*)(void*))(*(void***)t)[0x68 / 4])(t);
                            ((void (*)(void*, void*))(*(void***)g2)[0x1C / 4])(g2, r);
                        }
                    }
                }
            }
        }
    }
    U32AT(e, 0x4) = 0;
}

// 0x80087278: sum of the 0x14-byte entries (count at +0x140) through fn_800872F0.
// NONMATCHING: 91.6% register allocation of the accumulator loop
extern "C" float fn_80087278(char* a) {
    float f = lbl_8054F060;
    unsigned long n = U8AT(a, 0x140);
    long off = 0;
    for (unsigned long i = 0; i < n; i++) {
        f += fn_800872F0(a + off);
        off += 0x14;
    }
    return f;
}

// 0x800872F0: scaled term (fn_80196B88(a->0) * a->0xC) / a->0x10 when a->0x10 > 0, else 0.
// NONMATCHING: 88.6% float conversion and branch order of the scale term
extern "C" float fn_800872F0(char* a) {
    if (U32AT(a, 0) == 0) {
        return lbl_8054F060;
    }
    float v = fn_80196B88(U32AT(a, 0), 0) * (float)U8AT(a, 0xC);
    float d = FLTAT(a, 0x10);
    if (d > lbl_8054F060) {
        return v / d;
    }
    return lbl_8054F060;
}

// 0x80087370: bit 0x1B0 of slot idx is set.
// NONMATCHING: 98.6% operand order of the slot address
extern "C" long fn_80087370(char* a, long idx) {
    return U32AT(PTRAT(a, 0x30 + idx * 4), 0x1B0) != 0;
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

// 0x800873F8: refresh the slot flags of the ACT and the morph time, then apply the owner matrix when it is set.
// NONMATCHING: 89.7% register allocation of the paired-single temporaries and the flag/branch layout around the modifier path
extern "C" char* fn_800873F8(char* a) {
    char* ret = a;
    if (PTRAT(a, 0x20) != 0 || PTRAT(a, 0x24) != 0) {
        unsigned long cnt8 = 0;
        unsigned long cnt7 = 0;
        for (unsigned long i = 0; i < 6; i++) {
            char* slot = PTRAT(a, 0x30 + i * 4);
            char* obj = PTRAT(slot, 0x40);
            if (obj != 0) {
                cnt7++;
                if ((U32AT(obj, 0x142) & 8) != 0) {
                    unsigned short v = U16AT(slot, 0x48);
                    if (U16AT(slot, 0x174) == v && S32AT(slot, 0x1B0) == 0 && U8AT(slot, 0x1B7) == 0) {
                        cnt8++;
                    } else {
                        U16AT(slot, 0x174) = v;
                    }
                }
            }
        }
        if (cnt7 == 0 || cnt7 != cnt8) {
            U32AT(a, 0x10C) = 0;
            if (S32AT(a, 0xF8) != 0) {
                fn_80087DB8(a);
            }
            float v1 = FLTAT(a, 0xD8);
            if (v1 < lbl_8054F060) {
                v1 = lbl_8054DBB8;
                FLTAT(a, 0xD8) = lbl_8054F080;
                fn_800865F8(a, v1);
            }
            float zf = lbl_8054F060;
            for (unsigned long i = 0; i < 6; i++) {
                char* s = PTRAT(a, 0x30 + i * 4);
                FLTAT(s, 0x1C0) = zf;
                FLTAT(s, 0x1B8) = FLTAT(s, 0x1BC);
                if (i < 5) {
                    FLTAT(s, 0x184) = FLTAT(s, 0x180);
                }
            }
            char* o = PTRAT(PTRAT(a, 0x30), 0x44);
            unsigned long f = o != 0 ? U8AT(o, 0xE) : 0;
            if ((f & 7) != 0) {
                if ((f & 1) != 0) {
                    char* obj = PTRAT(a, 0x18);
                    unsigned long idx = ((OBJ*)obj)->u32_ModifierFindByType(0x15, 0xFFFFFFFF);
                    if (idx != 0xFFFFFFFF) {
                        char* ent = *(char**)(PTRAT(obj, 0x2C) + idx * U32AT(obj, 0x30));
                        if (ent != 0) {
                            char* mtx = (char*)fn_8006D108(obj, 1, 1);
                            float out[3];
                            register char* _m = mtx;
                            register char* _a = a;
                            register char* _o = (char*)out;
                            register float _x, _y, _z, _t, _u, _v, _w;
                            asm {
                                psq_l _x, 0xc8(_a), 0, 0
                                psq_l _w, 0x40(_m), 0, 0
                                psq_l _z, 0xd0(_a), 1, 0
                                ps_muls0 _v, _w, _x
                                psq_l _w, 0x50(_m), 0, 0
                                ps_madds1 _v, _w, _x, _v
                                psq_l _w, 0x60(_m), 0, 0
                                ps_madds0 _v, _w, _z, _v
                                psq_st _v, 0(_o), 0, 0
                                psq_l _v, 0x48(_m), 1, 0
                                psq_l _w, 0x58(_m), 1, 0
                                ps_merge00 _u, _v, _w
                                psq_l _w, 0x68(_m), 1, 0
                                ps_mul _v, _x, _u
                                ps_mul _u, _z, _w
                                ps_sum0 _x, _v, _w, _v
                                ps_add _x, _u, _x
                                psq_st _x, 8(_o), 1, 0
                            }
                            float sc = lbl_8054F060;
                            if (lbl_8054DBB8 != lbl_8054F060) {
                                register float d = lbl_8054DBB8;
                                asm {
                                    fres d, d
                                }
                                sc = d;
                            }
                            fn_800865BC((MTH_tt_Vector3*)out, sc);
                            out[2] = FLTAT(ent, 0x318);
                            register char* _e = ent;
                            asm {
                                psq_l _x, 0(_o), 0, 0
                                psq_st _x, 0x310(_e), 0, 0
                                psq_l _x, 8(_o), 1, 0
                                psq_st _x, 0x318(_e), 1, 0
                            }
                            U32AT(ent, 0x31C) = U32AT(ent, 0x31C) | 0x100;
                            f &= ~1UL;
                        }
                    }
                }
                if (f != 0) {
                    char sp18[0x90];
                    fn_80189494(sp18, PTRAT(a, 0x18), a + 0x48, f & 1, f & 2, f & 4);
                    ret = (char*)((OBJ*)PTRAT(a, 0x18))->SetMatrix((const MTH_tt_TrMatrix*)sp18, 1, 1);
                }
            }
        }
    }
    return ret;
}

// 0x80087698: constructor of an ACT (vtable, six 0x1D8-byte slot blocks, the signal hash and the trigger list).
// NONMATCHING: 88.6% store order and scheduling of the constructor fields; the shift constant is folded
extern "C" char* fn_80087698(char* a) {
    fn_80120F20();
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
        PTRAT(a, 0x30 + i * 4) = m;
    }
    fn_80085184(a + 0x48);
    FLTAT(a, 0xD8) = lbl_8054F080;
    for (unsigned long i = 0; i < 5; i++) {
        char* s = PTRAT(a, 0x30 + i * 4);
        U32AT(s, 0x30) |= 3;
        U32AT(s, 0x3C) = 0;
    }
    memset(a + 0xDC, 0, 8);
    unsigned long shift = 5;
    unsigned long n = 1;
    n <<= shift;
    U32AT(a, 0xFC) = shift;
    U16AT(a, 0xDC) = 0xFFFF;
    U16AT(a, 0xDE) = 0xFFFF;
    U32AT(a, 0x100) = n - 1;
    S32AT(a, 0xE8) = -1;
    if (n > U32AT(a, 0xF4)) {
        ((TOOvector<TOOhash<unsigned long, TOOvector<EVE_tt_Signal*, unsigned long, 0>*, 4>::Element, unsigned long, 0>*)(a + 0xEC))->SetMaxSize(n);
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
    U8AT(a, 0x121) = 0xFF;
    lbl_8054DDA8 = lbl_8054DDA8 + 1;
    return a;
}

// 0x80087830: reset an ACT slot (fields at +0x0..+0x1D4, lists at +0x4 / +0x28 / +0x50 / +0xE0 / +0x178).
// NONMATCHING: 84.7% store order of the slot reset and memset calls
extern "C" void fn_80087830(char* a) {
    U32AT(a, 0) = 0;
    U32AT(a, 0x1AC) = 0;
    U32AT(a, 0x1B0) = 0;
    U16AT(a, 0x1B4) = 0xFFFF;
    U8AT(a, 0x1B6) = 0;
    U8AT(a, 0x1B7) = 0;
    FLTAT(a, 0x1B8) = lbl_8054F060;
    FLTAT(a, 0x1BC) = lbl_8054F060;
    FLTAT(a, 0x1C0) = lbl_8054F060;
    U16AT(a, 0x1C4) = 0xFFFF;
    FLTAT(a, 0x1C8) = lbl_8054F060;
    U32AT(a, 0x1CC) = 0;
    U16AT(a, 0x1D0) = 0xFFFF;
    FLTAT(a, 0x1D4) = lbl_8054F078;
    memset(a + 4, 0, 0x24);
    memset(a + 0x28, 0, 0x18);
    memset(a + 0x178, 0, 0x34);
    U32AT(a, 0x40) = 0;
    U32AT(a, 0x44) = 0;
    U16AT(a, 0x48) = 0xFFFF;
    U8AT(a, 0x4A) = 0xFF;
    U8AT(a, 0x4B) = 1;
    FLTAT(a, 0x4C) = lbl_8054F078;
    fn_80085184(a + 0x50);
    fn_80085184(a + 0xE0);
    U32AT(a, 0x170) = 0;
    U16AT(a, 0x174) = 0xFFFF;
}

// 0x80087920: fill the list entries (+0x4, stride 8) with the header word at +0x0, then reset the count at +0x10.
// NONMATCHING: 97.1% register assignment of the list pointer and the running offset
extern "C" void fn_80087920(char* a) {
    unsigned long n = U32AT(a, 0x8);
    unsigned long off = 0;
    for (unsigned long i = 0; i < n; i++) {
        U32AT(PTRAT(a, 0x4) + off, 0x4) = U32AT(a, 0x0);
        off += 8;
    }
    U32AT(a, 0x10) = 0;
}

// 0x80087958: destructor (vtable reset, instance count, six slot blocks, the signal hash, optional delete).
// NONMATCHING: 94.6% destructor call shape (TOOhash __dt flags) and the flag test
extern "C" char* fn_80087958(char* a, short flags) {
    if (a == 0) {
        return 0;
    }
    *(char**)a = lbl_8044A530;
    long cnt = lbl_8054DDA8 - 1;
    lbl_8054DDA8 = cnt;
    if (cnt == 1) {
        if (lbl_8054DDA0 != 0) {
            fn_800403C4(lbl_804A807C, lbl_8054DDA0);
        }
        lbl_8054DDA0 = 0;
        lbl_8054DDA4 = 0;
    }
    for (unsigned long i = 0; i < 6; i++) {
        fn_800403C4(lbl_804A807C, PTRAT(a, 0x30 + i * 4));
    }
    ((TOOhash<unsigned long, TOOvector<EVE_tt_Signal*, unsigned long, 0>*, 4>*)(a + 0xE8))->~TOOhash();
    if (flags > 0) {
        fn_800403C4(lbl_804A807C, a);
    }
    return a;
}

// 0x80087A28: take the given instance or allocate one (0x124 bytes) and set its owner at +0x18.
// NONMATCHING: 95.4% branch layout of the allocation fallback
extern "C" char* fn_80087A28(char* owner, char* p) {
    if (p != 0) {
    } else {
        p = (char*)fn_8001CBD8(lbl_804A807C, 0x124);
        if (p != 0) {
            p = (char*)fn_80087698(p);
        }
    }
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
