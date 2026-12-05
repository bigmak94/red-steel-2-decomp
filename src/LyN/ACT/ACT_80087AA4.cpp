// ACT engine 0x80087AA4-0x80088D68 (packet D0426): slot lists of an ACT (6 slots at +0x30, 5 more at +0x30..),
// morph / blend bookkeeping, the 512-entry owner table at +0x20, and small accessors.
// Layouts (raw offsets, from the asm):
//   ACT: +0x20 table of 512 owner pointers, +0x24 ACT_MorphKit*, +0x28 u32 (fn_80088398), +0x2C u32,
//        +0x30 + 4*i slot pointers, +0xE4 MorphContext*, +0x104/+0x108 heap pointers, +0x18 object with +0x2C.
//   slot S: +0x0 owner pointer, +0x28 u16, +0x2A u16 (index into owner), +0x2C owner ACT*, +0x30 flags
//           (0x4 = pending, 0x1 / 0x2 checked by callers), +0x34 entry array (8-byte entries), +0x38 entry count,
//           +0x3C curve (MTH_tt_Curve*), +0x40/+0x44 pointers, +0x48 u16 index, +0x4A u8, +0x1AC / +0x1B0 / +0x1B4.
//   entry (8 bytes): u16 kind (+0), u16 index (+2), ACT* (+4).
//   The entry array is compacted by swapping the last element into the removed slot.
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_tt_Matrix44, MTH_M_VecCopy

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define U16(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U8(p, o)  (*(unsigned char*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))
#define FLT(p, o) (*(float*)((char*)(p) + (o)))
#define ACT_ENDE(slot) ((char*)U32(slot, 0x34) + (U32(slot, 0x38) << 3))

extern char lbl_804A807C[0x480];            // engine heap
extern unsigned long lbl_8054DDB0;          // ACT nesting counter
extern char* lbl_8054DD84;                  // ViD singleton
extern unsigned long lbl_8054D138;          // limit for the nesting counter
extern float lbl_8054DBAC;                  // current time
extern float lbl_8054F060;                  // 0.0f
extern float lbl_8054F078;                  // 1.0f
extern float lbl_8054F8D8;                  // default blend threshold

extern "C" void fn_80193D5C(char*, unsigned long, long);
extern "C" void fn_80193734(char*, char*);
extern "C" void fn_80120F5C();
extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void* fn_800404E8(void*, void*, unsigned long);
extern "C" void* fn_80076DE4(char*, char*, unsigned long, unsigned long);
extern "C" void fn_80087830(char*);
extern "C" void fn_80087920(char*);
extern "C" void fn_800886E0(char*, unsigned long);
extern "C" void fn_80088604(char*, char*, unsigned long);
extern "C" void fn_800886B4(char*, unsigned long);
extern "C" void fn_8008851C(char*, char*, unsigned long, unsigned long);
extern "C" void fn_801210A4(char*);
extern "C" void fn_80088398(char*);
extern "C" void fn_80083A44(char*, unsigned long, unsigned long, unsigned long);
extern "C" void fn_8008929C(char*);
extern "C" void fn_8012107C(char*, char*, char*, unsigned long);
extern "C" void fn_80087DB8(char*);
extern "C" long fn_80087E78(char*, unsigned long);
extern "C" long fn_80031E0C(char*);
extern "C" long fn_800865D8(char*);
extern "C" void* fn_800CA5F4(char*, unsigned short, unsigned short);
extern "C" char* fn_80196688(char*, unsigned long);
extern "C" float fn_80196C68(char*, char*, unsigned long);
extern "C" void fn_8009B704(char*, char*, char*, char*, unsigned long);
extern "C" float MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(char*, float);
extern "C" void MTH_QuaternionToMatrix44__FP15MTH_tt_Matrix44PC17MTH_tt_Quaternion(char*, char*);
extern "C" void SetCurTimeTrl__3EVEFPC17EVE_tt_ListTracksP17EVE_tt_ListParamsfUlUlUlUlUl(
    char*, char*, char*, float, unsigned long, unsigned long, unsigned long, unsigned long);
extern "C" void SetBlend__12MorphContextFUlUl(char*, unsigned long, unsigned long);
extern "C" void __ct__12MorphContextFv(char*);
extern "C" void __dt__12ACT_MorphKitFv(char*, long);
extern "C" void DestroyAck__3ACTFP10ACT_tt_KitP3ACT(char*, char*);
extern "C" void MergeKill__3ACTFP10ACT_tt_KitP3ACT(char*, char*);
extern "C" void FlashMorph__3ACTFv(char*);
extern "C" void AskForReinit__3OBJFv(char*);
extern "C" void LOA_AddRefToAddress__FPvl(char*, long);
extern "C" void* memset(void*, int, unsigned long);
extern "C" double __fabs(double);
extern "C" unsigned short fn_80088C34(char*, char*);

// Only the vtable layout is used (slot i at 8 + 4*i).
struct ACT_VT {
    virtual void vf0(long);
    virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5();
    virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual char* vf25(char*, unsigned long);      // 0x6C: duplicate of the object
};

// ---- 0x80087AA4: remove key from the slot pointers, the 512-entry owner table and the morph contexts
// NONMATCHING: 91% register allocation in the slot and table loops
extern "C" void fn_80087AA4(char* self, unsigned long key) {
    unsigned long i;
    unsigned long j;
    unsigned long off;
    char* S;
    char* X;
    if (self + 0x30 != 0) {
        for (i = 0; i < 6; i++) {
            S = PTR(self, 0x30 + 4 * i);
            if (S != 0) {
                if (U32(S, 0) == key) {
                    fn_80193D5C(S + 4, U32(S, 0), 1);
                    S = PTR(self, 0x30 + 4 * i);
                    U32(S, 0) = 0;
                }
                S = PTR(self, 0x30 + 4 * i);
                if (U32(S, 0x1AC) == key) U32(S, 0x1AC) = 0;
            }
        }
        for (i = 0; i < 0x200; i++) {
            X = ((char**)PTR(self, 0x20))[i];
            if (X != 0) {
                j = 0;
                off = 0;
                while (j < U8(X, 0x140)) {
                    if (U32(X, off) == key) U32(X, off) = 0;
                    j++;
                    off += 0x14;
                }
            }
        }
    }
}

// ---- 0x80087BA0: destroy the ACT (slot entries, owner table, morph kit, contexts)
// NONMATCHING: 93% size +4 bytes (extra guard), register allocation
extern "C" void fn_80087BA0(char* self, unsigned long freeSelf, unsigned long skip) {
    unsigned long i;
    unsigned long k;
    char* S;
    char* E;
    if (skip == 0) {
        fn_80120F5C();
        for (i = 0; i < 5; i++) {
            S = PTR(self, 0x30 + 4 * i);
            if (U32(S, 0x34) != 0) {
                k = 0;
                while (k < U32(S, 0x38)) {
                    E = (char*)U32(S, 0x34) + 8 * k;
                    if (U16(E, 0) == 0) {
                        fn_800886E0(PTR(E, 4), U16(E, 2));
                        lbl_8054DDB0++;
                    } else {
                        k++;
                    }
                }
                fn_800403C4(lbl_804A807C, (void*)U32(S, 0x34));
                U32(S, 0x34) = 0;
            }
        }
        for (i = 0; i < 5; i++) {
            S = PTR(self, 0x30 + 4 * i);
            if (U32(S, 0x30) & 4) {
                if (U16(S, 0x28) == 0) fn_80088604(PTR(S, 0x2C), self, U16(S, 0x2A));
                U32(S, 0x30) &= ~4UL;
            } else {
                if (U32(S, 0) != 0) lbl_8054DDB0--;
            }
        }
        for (i = 0; i < 6; i++) {
            S = PTR(self, 0x30 + 4 * i);
            fn_80193D5C(S + 4, U32(S, 0), 1);
            fn_80193734((char*)U32(S, 0), self);
            fn_80087830(S);
        }
        fn_80087DB8(self);
        if (PTR(self, 0x20) != 0) DestroyAck__3ACTFP10ACT_tt_KitP3ACT(PTR(self, 0x20), self);
        {
            char* kit = PTR(self, 0x24);
            if (kit != 0) {
                if (fn_80031E0C(kit)) __dt__12ACT_MorphKitFv(kit, 1);
            }
        }
        fn_800403C4(lbl_804A807C, PTR(self, 0xE4));
        U32(self, 0xE4) = 0;
        fn_800403C4(lbl_804A807C, PTR(self, 0x104));
        U32(self, 0x104) = 0;
        U32(self, 0x108) = 0;
        if (freeSelf != 0) {
            if (self != 0) ((ACT_VT*)self)->vf0(1);
        }
    }
}

// ---- 0x80087DB8: free the entries of the list at self+0xE8
// NONMATCHING: 95% register allocation
extern "C" void fn_80087DB8(char* self) {
    long idx;
    char* P;
    idx = fn_80087E78(self + 0xE8, (unsigned long)-1);
    while (idx != -1) {
        P = (char*)U32(PTR(self, 0xEC), 8 * idx);
        if (P != 0) {
            if (U32(P, 8) != 0) {
                if (U32(P, 4) != 0) U32(P, 4) = 0;
                U32(P, 0) = (unsigned long)fn_800404E8(lbl_804A807C, (void*)U32(P, 0), 0);
                U32(P, 8) = 0;
            }
            U32(P, 0) = 0;
            fn_800403C4(lbl_804A807C, P);
        }
        idx = fn_80087E78(self + 0xE8, idx);
    }
    fn_80087920(self + 0xE8);
}

// ---- 0x80087E78: next index after idx whose entry value differs from T->m0 (-1 if none)
extern "C" long fn_80087E78(char* T, unsigned long idx) {
    unsigned long k;
    k = idx + 1;
    while (k < U32(T, 8)) {
        if (U32(T, 0) != U32((char*)U32(T, 4) + 8 * k, 4)) return k;
        k++;
    }
    return -1;
}

// ---- 0x80087EC8: clear bits 0x8 and 0x4 of the u16 flags of every curve / record of the owners
// NONMATCHING: 91% loop shape of the flag clears, register allocation
extern "C" void fn_80087EC8(char* self) {
    unsigned long i;
    unsigned long j;
    unsigned long c;
    char* S;
    char* O;
    char* X;
    char* E;
    for (i = 0; i < 5; i++) {
        S = PTR(self, 0x30 + 4 * i);
        if (S != 0) {
            O = PTR(S, 0);
            if (O != 0) {
                if (U32(O, 8) & 2) {
                    j = 0;
                    while (j < U32(PTR(O, 0x10), 4)) {
                        X = PTR(O, 0x10);
                        E = (char*)U32(X, 8) + 0x20 * j;
                        c = 0;
                        while (c < U32(E, 0x0C)) {
                            U16(PTR(E, 0x10) + 0xE8 * c, 0xE4) &= ~0xCUL;
                            c++;
                        }
                        c = 0;
                        while (c < U32(E, 0x14)) {
                            U16(PTR(E, 0x18) + 0x98 * c, 0x94) &= ~0xCUL;
                            c++;
                        }
                        j++;
                    }
                }
            }
        }
    }
}

// ---- 0x80087FAC: resolve the two pointers of slot idx from the owner table
// NONMATCHING: 99% register allocation
extern "C" void fn_80087FAC(char* self, unsigned long idx) {
    char* S;
    unsigned long* arr;
    unsigned long v;
    unsigned long flag;
    S = PTR(self, 0x30 + 4 * idx);
    arr = (unsigned long*)U32(self, 0x20);
    flag = 0;
    if (arr != 0) {
        if (U16(S, 0x48) != 0xFFFF) flag = 1;
    }
    if (flag != 0) {
        v = arr[U16(S, 0x48)];
    } else {
        v = 0;
    }
    U32(S, 0x40) = v;
    flag = 0;
    if (U32(self, 0x20) != 0) {
        if (U8(S, 0x4A) != 0xFF) flag = 1;
    }
    if (flag != 0) {
        v = U32(S, 0x40) + 0x14 * U8(S, 0x4A);
    } else {
        v = 0;
    }
    U32(S, 0x44) = v;
}

// ---- 0x80088040: the ACT teardown variant (merge kill, entry removal, morph contexts)
// NONMATCHING: 93% size +4 bytes, register allocation
extern "C" void fn_80088040(char* self) {
    unsigned long i;
    unsigned long k;
    char* S;
    char* E;
    fn_801210A4(self);
    fn_80088398(self);
    MergeKill__3ACTFP10ACT_tt_KitP3ACT(PTR(self, 0x20), self);
    for (i = 0; i < 5; i++) {
        S = PTR(self, 0x30 + 4 * i);
        if (U32(S, 0x34) != 0) {
            k = 0;
            while (k < U32(S, 0x38)) {
                E = (char*)U32(S, 0x34) + 8 * k;
                if (U16(E, 0) == 0) {
                    fn_800886E0(PTR(E, 4), U16(E, 2));
                    lbl_8054DDB0++;
                } else {
                    k++;
                }
            }
            fn_800403C4(lbl_804A807C, (void*)U32(S, 0x34));
            U32(S, 0x34) = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        S = PTR(self, 0x30 + 4 * i);
        if (U32(S, 0x30) & 4) {
            if (U16(S, 0x28) == 0) {
                fn_80088604(PTR(S, 0x2C), self, U16(S, 0x2A));
                lbl_8054DDB0++;
            }
            U32(S, 0x30) &= ~4UL;
        }
    }
    for (i = 0; i < 6; i++) {
        S = PTR(self, 0x30 + 4 * i);
        if (U32(S, 0) != 0) {
            fn_80193734((char*)U32(S, 0), self);
            fn_80193D5C(S + 4, U32(S, 0), 1);
            lbl_8054DDB0--;
        }
        fn_80087830(S);
    }
    if (U32(self, 4) & 2) {
        if (PTR(self, 0x20) != 0) {
            if (U32(PTR(self, 0x20), 0) != 0) fn_80083A44(self, 0, 0, 0);
        }
    }
    {
        char* ctx = PTR(self, 0xE4);
        if (ctx != 0) {
            for (k = 0; k < 2; k++) {
                U32(ctx + 0x40C * k, 0x10) = 0;
                U32(ctx, 4) = 1;
                SetBlend__12MorphContextFUlUl(ctx, k, 0);
            }
            U32(ctx, 0xC24) = 0;
        }
        fn_8008929C(self);
        if (ctx != 0) FlashMorph__3ACTFv(self);
    }
}

// ---- 0x80088270: duplicate the ACT (virtual 0x6C), copy slots, add references
// NONMATCHING: 90% register allocation of the copy loop
extern "C" char* fn_80088270(char* self, char* obj, unsigned long a3, unsigned long a4) {
    char* result;
    unsigned long k;
    char* m;
    result = ((ACT_VT*)self)->vf25(obj, a4);
    fn_8012107C(self, obj, result, a3);
    U32(result, 0x20) = U32(self, 0x20);
    U32(result, 0x24) = U32(self, 0x24);
    if (U32(self, 0x24) != 0) {
        if (U32(result, 0xE4) == 0) {
            m = (char*)fn_8001CBD8(lbl_804A807C, 0x1028);
            if (m != 0) __ct__12MorphContextFv(m);
            U32(result, 0xE4) = (unsigned long)m;
        }
        U32(U32(result, 0xE4), 0) = (unsigned long)result;
    }
    U32(result, 0x28) = 0;
    U32(result, 0x2C) = U32(self, 0x2C);
    for (k = 0; k < 5; k++) {
        if (U32(PTR(self, 0x30 + 4 * k), 0x3C) != 0) {
            LOA_AddRefToAddress__FPvl((char*)U32(PTR(self, 0x30 + 4 * k), 0x3C), 1);
            U32(PTR(result, 0x30 + 4 * k), 0x3C) = U32(PTR(self, 0x30 + 4 * k), 0x3C);
        }
    }
    LOA_AddRefToAddress__FPvl((char*)U32(self, 0x20), 1);
    LOA_AddRefToAddress__FPvl((char*)U32(self, 0x24), 1);
    AskForReinit__3OBJFv(obj);
    return result;
}

// ---- 0x80088398: the ViD lookup for the slot at +0x28
extern "C" void fn_80088398(char* self) {
    U32(self, 0x28) = (unsigned long)fn_80076DE4(lbl_8054DD84, PTR(self, 0x18) + 0x2C, 6, U32(self, 0x2C));
}

// ---- 0x800883DC: find the matching record for slot idx (returns a pointer or 0)
// NONMATCHING: 86% early-exit branch polarity (target: bne to the zero exit) and register allocation
extern "C" char* fn_800883DC(char* self, unsigned long idx, unsigned long c, unsigned long mask) {
    char* S;
    char* K;
    char* M;
    char* r;
    if (mask & 4) {
        r = 0;
        goto END;
    }
    S = PTR(self, 0x30 + 4 * idx);
    if (U16(S, 0x48) == 0xFFFF) {
        r = 0;
        goto END;
    }
    K = ((char**)PTR(self, 0x20))[U16(S, 0x48)];
    M = PTR(S, 0x1B0);
    if (fn_800865D8(self)) {
        U8(S, 0x4A) = (unsigned char)(U8(K, 0x140) - 1);
    }
    r = (char*)fn_800CA5F4(K, U8(S, 0x4A), (unsigned short)c);
    if (r != 0) goto END;
    if (M != 0 && U16(S, 0x1B4) == 0xFFFF && (U8(M, 5) & 0x10) == 0) goto END;
    r = (char*)fn_800CA5F4(((char**)PTR(self, 0x20))[U16(S, 0x48)], U8(S, 0x4A), 0xFFFE);
    if (r != 0) goto END;
    r = (char*)fn_800CA5F4(((char**)PTR(self, 0x20))[(unsigned short)c], 0, 0xFFFF);
    if (r != 0 && r == M) r = 0;
    if (r != 0) goto END;
    r = 0;
    if (U8(self, 0xE0) != 0) r = self + 0xDC;
END:
    return r;
}

// ---- 0x8008851C: append (b, c, d) to the entry list of slot c (grows by 5 entries)
// NONMATCHING: 82% register allocation of the append path
extern "C" void fn_8008851C(char* a, char* b, unsigned long c, unsigned long d) {
    char* S;
    if (b == 0) return;
    S = PTR(a, 0x30 + 4 * c);
    if (U32(S, 0x34) == 0) {
        U32(S, 0x34) = (unsigned long)fn_8001CBD8(lbl_804A807C, 0x28);
        U32(S, 0x38) = 0;
    } else if (U32(S, 0x38) % 5 == 0) {
        U32(S, 0x34) = (unsigned long)fn_800404E8(lbl_804A807C, (void*)U32(S, 0x34), (U32(S, 0x38) + 5) << 3);
    }
    U32(ACT_ENDE(S), 4) = (unsigned long)b;
    U16(ACT_ENDE(S), 2) = (unsigned short)c;
    U16(ACT_ENDE(S), 0) = (unsigned short)d;
    U32(S, 0x38) = U32(S, 0x38) + 1;
}

// ---- 0x80088604: remove the first entry of slot idx of owner whose pointer is key (swap-with-last)
// NONMATCHING: 93% register allocation in the swap copy
extern "C" void fn_80088604(char* owner, char* key, unsigned long idx) {
    char* slot;
    unsigned long count;
    unsigned long k;
    char* e;
    slot = PTR(owner, 0x30 + 4 * idx);
    count = U32(slot, 0x38);
    if (count == 0) return;
    for (k = 0; k < count; k++) {
        e = (char*)U32(slot, 0x34) + 8 * k;
        if (U32(e, 4) == (unsigned long)key) {
            if (k != count - 1) {
                U32(e, 4) = U32(ACT_ENDE(slot), -4);
                U16(e, 0) = U16(ACT_ENDE(slot), -8);
                U16(e, 2) = U16(ACT_ENDE(slot), -6);
            }
            U32(slot, 0x38) = U32(slot, 0x38) - 1;
            return;
        }
    }
}

// ---- 0x800886B4: flag slot idx and append it to the owner's list
// NONMATCHING: 99% register allocation
extern "C" void fn_800886B4(char* a, unsigned long idx) {
    char* S;
    S = PTR(a, 0x30 + 4 * idx);
    U32(S, 0x30) |= 4;
    fn_8008851C(PTR(S, 0x2C), a, idx, 0);
}

// ---- 0x800886E0: resolve a pending slot (evaluate the event on the owner and clear the flag)
// NONMATCHING: 94% register allocation of the saved registers
extern "C" void fn_800886E0(char* a, unsigned long idx) {
    char* sl;
    char* S;
    char* T;
    char* T2;
    char* ev;
    float f;
    sl = a + 4 * idx;
    S = PTR(sl, 0x30);
    if (U32(S, 0x30) & 4) {
        if (U16(S, 0x28) == 0) {
            T = PTR(PTR(S, 0x2C), 0x30 + 4 * U16(S, 0x2A));
            f = fn_80196C68((char*)U32(T, 0), T + 4, 0);
            T2 = PTR(a, 0x30 + 4 * U16(S, 0x2A));
            fn_8009B704(PTR(a, 0x18), (char*)U32(T, 0), T2, T2 + 4, U32(a, 0x28));
            ev = (char*)U32(T2, 0);
            SetCurTimeTrl__3EVEFPC17EVE_tt_ListTracksP17EVE_tt_ListParamsfUlUlUlUlUl(ev, T2 + 4, 0, f, 0, 0, 1, 1);
            fn_80088604(PTR(S, 0x2C), a, U16(S, 0x2A));
        }
        U32(PTR(sl, 0x30), 0x30) &= ~4UL;
    }
}

// ---- 0x800887D0: replay the pending entries of slot idx
// NONMATCHING: 98% register allocation
extern "C" void fn_800887D0(char* self, unsigned long idx) {
    struct {
        unsigned short a;
        unsigned short b;
        char* p;
    } loc;
    char* sl;
    char* e;
    char* P;
    unsigned long k;
    long flag;
    memset(&loc, 0, 8);
    flag = 0;
    sl = self + 4 * idx;
    for (k = 0; k < U32(PTR(sl, 0x30), 0x38); k++) {
        e = (char*)U32(PTR(sl, 0x30), 0x34) + 8 * k;
        if (U16(e, 0) == 0) {
            P = PTR(e, 4);
            if (flag == 0) {
                if (U32(P, 4) & 2) {
                    if (PTR(P, 0x18) != 0) {
                        if (U32(PTR(P, 0x18), 0x14) & 0x400) {
                            loc.p = P;
                            loc.b = U16(e, 2);
                            loc.a = U16(e, 0);
                            flag = 1;
                        }
                    }
                }
            }
            fn_800886E0(P, U16(e, 2));
            lbl_8054DDB0++;
            if (flag != 0) {
                if (P != loc.p) {
                    U32(PTR(P, 0x30 + 4 * U16(e, 2)), 0x2C) = (unsigned long)loc.p;
                    U16(PTR(P, 0x30 + 4 * U16(e, 2)), 0x2A) = loc.b;
                    U16(PTR(P, 0x30 + 4 * U16(e, 2)), 0x28) = loc.a;
                    fn_800886B4(P, U16(e, 2));
                    lbl_8054DDB0--;
                }
            }
            k--;
        }
    }
}

// ---- 0x80088928: find the closest matching entry of owner for slot idx (returns index or -1)
// NONMATCHING: 91% single-precision fabs and register allocation
extern "C" long fn_80088928(char* self, unsigned long idx, char* owner, float t) {
    long best;
    unsigned long k;
    char* E;
    char* P;
    char* T;
    float d;
    float thr;
    float dd;
    int c;
    best = -1;
    for (k = 0; k < U32(owner, 0x20); k++) {
        E = (char*)U32(owner, 0x1C) + 8 * k;
        if (U16(E, 0) != 0) continue;
        P = PTR(E, 4);
        if (P == self) continue;
        T = PTR(P, 0x30 + 4 * U16(E, 2));
        if (U32(T, 0x30) & 4) continue;
        if (!(U32(T, 0x30) & 1)) continue;
        if (!(U32(P, 4) & 2)) continue;
        if (PTR(P, 0x18) != 0) {
            if (!(U32(PTR(P, 0x18), 0x14) & 0x400)) continue;
        }
        if (FLT(T, 0x4C) != FLT(PTR(self, 0x30 + 4 * idx), 0x4C)) continue;
        d = fn_80196C68(owner, T + 4, 0);
        if (PTR(PTR(self, 0x30 + 4 * idx), 0x3C) != 0) {
            thr = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(PTR(PTR(self, 0x30 + 4 * idx), 0x3C), (float)U8(PTR(self, 0x28), 0x90));
        } else {
            thr = lbl_8054F8D8;
        }
        dd = __fabs(d - t);
        c = dd < thr;
        if (!c) {
            if (lbl_8054DDB0 > lbl_8054D138) {
                if (lbl_8054DBAC - FLT(PTR(PTR(self, 0x28), 0x94), 0x24) < lbl_8054F078) {
                    c = 1;
                } else if (U8(PTR(self, 0x28), 0x90) < U8(PTR(self, 0x28), 0x75)) {
                    c = 1;
                }
            }
        }
        if (c) best = (long)k;
        if (best != -1) return best;
    }
    return best;
}

// ---- 0x80088B44: write the transform of record idx of obj into out (12-byte vector copy)
// NONMATCHING: 95% size +8 bytes on the copy paths, register allocation
extern "C" void fn_80088B44(char* out, char* obj, unsigned long idx) {
    char* r31;
    unsigned long m18;
    FLT(out, 8) = lbl_8054F060;
    FLT(out, 4) = lbl_8054F060;
    FLT(out, 0) = lbl_8054F060;
    r31 = fn_80196688(obj, (unsigned short)idx);
    if (r31 != 0) {
        if (!(fn_80088C34(obj, r31) & 2)) {
            m18 = U32(obj, 0x18);
            if (m18 & 0x04000000) {
                MTH_M_VecCopy((MTH_tt_Vector3*)out, (MTH_tt_Vector3*)(U32(obj, 4) + 6 * (unsigned short)idx));
            } else if (m18 & 0x20000) {
                MTH_M_VecCopy((MTH_tt_Vector3*)out, (MTH_tt_Vector3*)(U32(obj, 4) + 12 * (unsigned short)idx));
            } else {
                MTH_M_VecCopy((MTH_tt_Vector3*)out, (MTH_tt_Vector3*)(r31 + 8));
            }
        }
    }
}

// ---- 0x80088C54: write the matrix of record idx of obj into out (identity, then a quaternion conversion)
// NONMATCHING: 98% the clrlwi of idx is scheduled before the identity block in the target
extern "C" void fn_80088C54(char* out, char* obj, unsigned long idx) {
    char* r31;
    unsigned long m18;
    register float* _m = (float*)out;
    register float _t;
    register float _z;
    register float _o;
    _z = 0.0f;
    _o = 1.0f;
    asm {
        psq_st _z, 0x8(_m), 0, 0
        ps_merge00 _t, _z, _o
        ps_merge00 _o, _o, _z
        psq_st _z, 0x18(_m), 0, 0
        psq_st _o, 0x0(_m), 0, 0
        psq_st _t, 0x10(_m), 0, 0
        psq_st _z, 0x20(_m), 0, 0
        psq_st _o, 0x28(_m), 0, 0
        psq_st _z, 0x30(_m), 0, 0
        psq_st _t, 0x38(_m), 0, 0
    }
    r31 = fn_80196688(obj, (unsigned short)idx);
    if (r31 != 0) {
        if (!(fn_80088C34(obj, r31) & 2)) {
            m18 = U32(obj, 0x18);
            if (m18 & 0x04000000) {
                MTH_QuaternionToMatrix44__FP15MTH_tt_Matrix44PC17MTH_tt_Quaternion(out, (char*)(U32(obj, 4) + 6 * (unsigned short)idx));
            } else if (m18 & 0x20000) {
                MTH_QuaternionToMatrix44__FP15MTH_tt_Matrix44PC17MTH_tt_Quaternion(out, (char*)(U32(obj, 4) + 16 * (unsigned short)idx));
            } else {
                MTH_QuaternionToMatrix44__FP15MTH_tt_Matrix44PC17MTH_tt_Quaternion(out, r31 + 8);
            }
        }
    }
}

// ---- 0x80088D50 .. 0x80088D64: empty MDF accessors (blr)
extern "C" void fn_80088D50() {}
extern "C" void fn_80088D54() {}
extern "C" void fn_80088D58() {}
extern "C" void fn_80088D5C() {}
extern "C" void fn_80088D60() {}
extern "C" void fn_80088D64() {}

// ---- 0x80088C34: u16 selected from the record (defined after its callers, which are bl'd, not inlined)
extern "C" unsigned short fn_80088C34(char* obj, char* p) {
    if (U32(obj, 0x18) & 0x80000000UL) return U16(obj, 0x1C);
    return U16(p, 2);
}
