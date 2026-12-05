// SLib sequence / smp functions of packet D0327: engine 0x801D9728-0x801DB19C (SLib_set_instance sequence
// control SeqRandom_* / SeqSorted_*, SLib_smp data load and mode alloc, SLib_smp_instance ctor/dtor).
// Layouts (raw offsets, see the U32F/U16F macros):
//   SLib_set_instance: +0x0 vptr, +0xC smp pointer (SLib_smp*), +0x230 sound handle, +0x2B8 current index (-1 none),
//                      +0x2BC/+0x2C0 params, +0x2D4 u16 state (1 random-start, 2 sorted-start, 3 running).
//   SLib_smp:          +0x4 u16 mode (3 = sequence), +0x6 u16 flags (bit 0x2 loaded, 0x1 released, 0x40 read),
//                      +0x10 count, +0x14 entry ptr array, +0x18 u8 random param, +0x1C mode (1 random, 2 switch),
//                      +0x20 short array, +0x2C u16/u32 params (0x20/0x40 bits), +0x30 byte array, +0x34 index.
//   Secondary vtable at +0xC of the 0x38-byte sequence object (fn_801DA710 / fn_801DA784 / fn_801DAE48).
#include "LyN/lyn.h"

#define U8F(p, o)  (*(unsigned char*)((char*)(p) + (o)))
#define U16F(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U32F(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PF(p, o)   (*(void**)((char*)(p) + (o)))
#define VSLOT(vt, off) (*(void**)((char*)(vt) + (off)))

extern char lbl_804A807C[0x480];                 // engine heap
extern void* lbl_8054E004;                       // sound manager pointer (sda21)
extern char __vt__17SLib_smp_instance[];         // vtable of SLib_smp_instance
extern char lbl_8044FC20[];                      // secondary vtable of the 0x38-byte sequence object

extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void* fn_800404E8(void*, void*, unsigned long);
extern "C" void fn_80040488(void*, void*);
extern "C" void* fn_80040290(void*, unsigned long);
extern "C" void* fn_8003101C(void*, unsigned long*, unsigned long, unsigned long, long);
extern "C" void fn_800312A4(void*, void*, void (*)(), void*, unsigned long);
extern "C" void fn_801E9864();
extern "C" void fn_801E98B0();
extern "C" void fn_801E9C3C(void*, void*);
extern "C" void LOA_AddRefToAddress__FPvl(void*, long);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" unsigned long fn_8002CCDC(void**, unsigned long, unsigned long, unsigned long);
extern "C" unsigned long fn_8002CC1C(void**, unsigned long, unsigned long);
extern "C" unsigned long fn_8002C964(void**, unsigned long, unsigned long);
extern "C" unsigned long fn_801BD388(void*);
extern "C" void fn_801BCF10(void*, long);
extern "C" void fn_801BCF34(void*, long);
extern "C" void fn_801C4968(void*);
extern "C" void fn_801C4B94(void*, short);
extern "C" void fn_801C6FE8(void*, long);
extern "C" void fn_801CB754(void*);
extern "C" void* fn_801DA984(void*, void*);
extern "C" void fn_801DAB54(void*, void*);
extern "C" unsigned long fn_801CD610(void*, unsigned long, unsigned long, unsigned long);
extern "C" void fn_801CDBCC(void*, void*, unsigned long, unsigned long*, unsigned long);
extern "C" void* fn_801D8D84(unsigned long);
extern "C" void* __construct_new_array(void*, void*, void*, unsigned long, unsigned long);
extern "C" void* fn_800400DC(void*, unsigned long, void*);
extern "C" void* fn_802CC540(unsigned long);
extern "C" void SetInstChance__17SLib_set_instanceCFUlf(void*, unsigned long, float);
extern "C" void QueueReset__13SLib_instanceFUl(void*, unsigned long);

class SLib_smp {
public:
    unsigned long u_SortMode_GetInd();
    unsigned long b_PrivLoadBinData();
    void RandomMode_Alloc();
    void RandomMode_Free();
    void RandomHistoryAlloc();
    void RandomHistoryFree();
    void SwitchMode_Free();
    void SwitchMode_AssignVariable(unsigned long);
};

class SLib_set_instance {
public:
    void SeqRandom_Update();
    void SeqRandom_StopImmediate();
    void SeqRandom_StopDeferred();
    void SeqSorted_Initialize();
    void SeqSorted_Update();
    void SeqSorted_StopImmediate();
    void SeqSorted_StopDeferred();
    void* po_PlayFileRq(unsigned long);
};

// ---- 0x801D9728: random-sequence start. po_PlayFileRq(0), then fill the index queues and flush them
// through the handle's slot 0x7C (two queues when smp->0x28 == -1, one queue otherwise)
// NONMATCHING: 94% register allocation of the loop counters and the placement of the sp8 zero store differ; calls and arguments verified
extern "C" void fn_801D9728(void* self) {
    PF(self, 0x230) = ((SLib_set_instance*)self)->po_PlayFileRq(0);
    if (PF(self, 0x230) == 0) return;
    U16F(self, 0x2D4) = 0;
    U16F(self, 0x2D6) = 0xFFFF;
    U32F(self, 0x2D8) = 0;
    U32F(self, 0x2DC) = 0;
    void* smp = PF(self, 0xC);
    if (U16F(smp, 4) != 3) smp = 0;
    unsigned long wave = 0;
    for (unsigned long i = 0; i < U32F(smp, 0x14); i++) {
        void* e = ((void**)PF(smp, 0x18))[i];
        if (e) {
            wave = U32F(e, 8);
            break;
        }
    }
    if (wave == 0) {
        void* h = PF(self, 0x230);
        if (h) ((void (*)(void*))VSLOT(*(void**)h, 0x18))(h);
        return;
    }
    QueueReset__13SLib_instanceFUl(PF(self, 0x230), 0);
    QueueReset__13SLib_instanceFUl(PF(self, 0x230), 1);
    unsigned long sp8 = 0;
    if (U32F(smp, 0x28) == 0xFFFFFFFF) {
        long t = ((unsigned short)U32F(smp, 0x14)) << 1;
        unsigned long v = (t > 0x14) ? (unsigned long)t : 0x14;
        U16F(self, 0x2CA) = (unsigned short)v;
        unsigned long n = (((unsigned long)(unsigned short)v) + 1) << 1;
        void* arr = __construct_new_array(fn_801D8D84(n * 8 + 0x10), 0, 0, 8, n);
        U32F(self, 0x20C) = 0;
        unsigned long j = U32F(smp, 0x20);
        for (unsigned long i = 0; i <= U32F(smp, 0x24); i++) {
            if (sp8 >= U16F(self, 0x2CA)) break;
            fn_801CDBCC(self, arr, i, &sp8, wave);
        }
        for (;;) {
            if (sp8 >= U16F(self, 0x2CA)) {
                void* h = PF(self, 0x230);
                ((void (*)(void*, unsigned long, unsigned long, void*))VSLOT(*(void**)h, 0x7C))(h, U32F(self, 0x20C), sp8, arr);
                U32F(self, 0x20C) = U32F(self, 0x20C) + 1;
                sp8 = 0;
                if (U32F(self, 0x20C) > 1) {
                    if (arr) fn_800403C4(lbl_804A807C, (char*)arr - 0x10);
                    U32F(self, 0x20C) = 0;
                    return;
                }
            } else {
                j = U32F(smp, 0x20);
            }
            while (j <= U32F(smp, 0x24)) {
                fn_801CDBCC(self, arr, j, &sp8, wave);
                j++;
                if (sp8 >= U16F(self, 0x2CA)) break;
            }
        }
    } else {
        unsigned long n2 = (U32F(smp, 0x28) + 1) * (U32F(smp, 0x24) - U32F(smp, 0x20) + 1) + U32F(smp, 0x14);
        unsigned long n = (((n2 << 1) + 1) << 1);
        void* arr = __construct_new_array(fn_801D8D84(n * 8 + 0x10), 0, 0, 8, n);
        unsigned long last;
        if (U32F(smp, 0x28) != 0) {
            for (unsigned long k = 0; k <= U32F(smp, 0x24); k++) fn_801CDBCC(self, arr, k, &sp8, wave);
            for (unsigned long m = 0; m < U32F(smp, 0x28); m++) {
                for (unsigned long q = U32F(smp, 0x20); q <= U32F(smp, 0x24); q++) fn_801CDBCC(self, arr, q, &sp8, wave);
            }
            last = U32F(smp, 0x24) + 1;
            for (; last < U32F(smp, 0x14); last++) fn_801CDBCC(self, arr, last, &sp8, wave);
        } else {
            for (last = 0; last < U32F(smp, 0x14); last++) fn_801CDBCC(self, arr, last, &sp8, wave);
        }
        fn_801CDBCC(self, arr, last, &sp8, 0);
        void* h = PF(self, 0x230);
        ((void (*)(void*, unsigned long, unsigned long, void*))VSLOT(*(void**)h, 0x7C))(h, 0, sp8, arr);
        if (arr) fn_800403C4(lbl_804A807C, (char*)arr - 0x10);
    }
}

// ---- 0x801D9B08: random-sequence (re)init: allocate and copy the index table, pick the first entry
// NONMATCHING: 97% register allocation and the null-guard branch layout differ; logic verified
extern "C" void fn_801D9B08(void* self) {
    void* smp = PF(self, 0xC);
    if (U16F(smp, 4) != 3) smp = 0;
    if (U32F(self, 0x2C0) == 0) {
        unsigned long size = U32F(smp, 0x14) << 2;
        void* t = fn_802CC540(0);
        unsigned long idx = t ? ((unsigned long*)t)[U32F(lbl_804A807C, 0x388)] : 0;
        void* ctx = *(void**)((char*)lbl_804A807C + idx * 0x2C + 0x3C);
        PF(self, 0x2C0) = fn_800400DC(lbl_804A807C, size, ctx);
    }
    memcpy(PF(self, 0x2C0), PF(smp, 0x3C), U32F(smp, 0x14) << 2);
    U32F(self, 0x2BC) = 0;
    U32F(self, 0x2B8) = 0;
    U16F(self, 0x2D4) = 0;
    if (U32F(smp, 0x28) != 0) {
        if (U32F(smp, 0x20) != 0) {
            U32F(self, 0x2B8) = fn_801CD610(self, U32F(self, 0x2C0), 0, U32F(smp, 0x20));
            U16F(self, 0x2D4) = 1;
        } else {
            U32F(self, 0x2B8) = fn_801CD610(self, U32F(self, 0x2C0), U32F(smp, 0x20), U32F(smp, 0x24) + 1);
            U16F(self, 0x2D4) = 2;
        }
    } else {
        U32F(self, 0x2BC) = 1;
        U32F(self, 0x2B8) = fn_801CD610(self, U32F(self, 0x2C0), 0, U32F(smp, 0x14));
    }
    if (U32F(self, 0x2B8) != 0xFFFFFFFF) {
        if (U32F(smp, 0x2C) & 6) SetInstChance__17SLib_set_instanceCFUlf(self, U32F(self, 0x2B8), 0.0f);
        PF(self, 0x230) = ((SLib_set_instance*)self)->po_PlayFileRq(U32F(self, 0x2B8));
    }
}

// ---- 0x801D9C8C: SeqRandom_Update, per-frame random-sequence state machine
// NONMATCHING: 96% register allocation of the vtable loads and the state-switch layout differ; logic verified
void SLib_set_instance::SeqRandom_Update() {
    void* smp = PF(this, 0xC);
    if (U16F(smp, 4) != 3) smp = 0;
    unsigned long orig = U32F(this, 0x2B8);
    void* h = PF(this, 0x230);
    if (h) {
        long r;
        if (U32F(h, 0x1C) != 0) r = 4;
        else if (*(float*)((char*)h + 0x194) != 0.0f) r = 1;
        else if (U32F(h, 0x18) == 1) r = 1;
        else r = ((long (*)(void*))VSLOT(*(void**)h, 0x5C))(h);
        if (r != 0) return;
    }
    ((void (*)(void*, void*))VSLOT(*(void**)this, 0x3C))(this, PF(this, 0x230));
    long mode = U32F(this, 0x14);
    PF(this, 0x230) = 0;
    if (mode == 3) {
        SeqRandom_StopDeferred();
        return;
    }
    if ((long)U32F(this, 0x14) != 1) return;
    if (U32F(this, 0x2B8) == 0xFFFFFFFF) return;
    switch (U16F(this, 0x2D4)) {
    case 1:
        U16F(this, 0x2D4) = 2;
        U32F(this, 0x2B8) = fn_801CD610(this, U32F(this, 0x2C0), U32F(smp, 0x20), U32F(smp, 0x24) + 1);
        break;
    case 2:
        if (U32F(smp, 0x28) == 0xFFFFFFFF) {
            U32F(this, 0x2B8) = fn_801CD610(this, U32F(this, 0x2C0), U32F(smp, 0x20), U32F(smp, 0x24) + 1);
            if (U32F(this, 0x2B8) == 0xFFFFFFFF) {
                memcpy(PF(this, 0x2C0), PF(smp, 0x3C), U32F(smp, 0x14) << 2);
                if (U32F(smp, 0x20) != U32F(smp, 0x24) && (U32F(smp, 0x2C) & 6)) SetInstChance__17SLib_set_instanceCFUlf(this, orig, 0.0f);
                U32F(this, 0x2B8) = fn_801CD610(this, U32F(this, 0x2C0), U32F(smp, 0x20), U32F(smp, 0x24) + 1);
            }
        } else {
            U32F(this, 0x2BC) = U32F(this, 0x2BC) + 1;
            if (U32F(this, 0x2BC) >= U32F(smp, 0x28)) {
                unsigned long a = U32F(smp, 0x24) + 1;
                if (a == U32F(smp, 0x14)) {
                    U32F(this, 0x2B8) = 0xFFFFFFFF;
                } else {
                    U32F(this, 0x2B8) = fn_801CD610(this, U32F(this, 0x2C0), a, U32F(smp, 0x14));
                    U16F(this, 0x2D4) = 3;
                }
            } else {
                U32F(this, 0x2B8) = fn_801CD610(this, U32F(this, 0x2C0), U32F(smp, 0x20), U32F(smp, 0x24) + 1);
                if (U32F(this, 0x2B8) == 0xFFFFFFFF) {
                    memcpy(PF(this, 0x2C0), PF(smp, 0x3C), U32F(smp, 0x14) << 2);
                    if (U32F(smp, 0x20) != U32F(smp, 0x24) && (U32F(smp, 0x2C) & 6)) SetInstChance__17SLib_set_instanceCFUlf(this, orig, 0.0f);
                    U32F(this, 0x2B8) = fn_801CD610(this, U32F(this, 0x2C0), U32F(smp, 0x20), U32F(smp, 0x24) + 1);
                }
            }
        }
        break;
    case 3:
        U32F(this, 0x2B8) = 0xFFFFFFFF;
        break;
    case 0:
        U32F(this, 0x2BC) = U32F(this, 0x2BC) + 1;
        U32F(this, 0x2B8) = fn_801CD610(this, U32F(this, 0x2C0), 0, U32F(smp, 0x14));
        if (U32F(this, 0x2BC) > U32F(smp, 0x14)) U32F(this, 0x2B8) = 0xFFFFFFFF;
        break;
    }
    if (U32F(this, 0x2B8) != 0xFFFFFFFF) {
        if (U32F(smp, 0x2C) & 6) SetInstChance__17SLib_set_instanceCFUlf(this, U32F(this, 0x2B8), 0.0f);
        PF(this, 0x230) = po_PlayFileRq(U32F(this, 0x2B8));
        fn_801CB754(this);
    }
}

// ---- 0x801D9FEC
// NONMATCHING: 92% register allocation of this/handle differs; logic verified
void SLib_set_instance::SeqRandom_StopImmediate() {
    fn_801C6FE8(this, 3);
    void* h = PF(this, 0x230);
    if (h) {
        ((void (*)(void*))VSLOT(*(void**)h, 0x18))(h);
        ((void (*)(void*, void*))VSLOT(*(void**)this, 0x3C))(this, PF(this, 0x230));
        PF(this, 0x230) = 0;
    }
    SeqRandom_StopDeferred();
}

// ---- 0x801DA060
// NONMATCHING: 92% state-machine blocks laid out differently, one register/size difference
void SLib_set_instance::SeqRandom_StopDeferred() {
    void* s = PF(this, 0xC);
    if (U16F(s, 4) != 3) s = 0;
    fn_801C6FE8(this, 3);
    if (PF(this, 0x230) == 0 && U32F(this, 0x2B8) != 0xFFFFFFFF) {
        unsigned short st = U16F(this, 0x2D4);
        U32F(this, 0x2B8) = 0xFFFFFFFF;
        if (st == 1) {
            if (U32F(s, 0x2C) & 0x20) {
                U16F(this, 0x2D4) = 2;
                U32F(this, 0x2B8) = fn_801CD610(this, U32F(this, 0x2C0), U32F(s, 0x20), U32F(s, 0x24) + 1);
            }
            if (U32F(this, 0x2B8) == 0xFFFFFFFF && (U32F(s, 0x2C) & 0x40) && U32F(s, 0x24) + 1 != U32F(s, 0x14)) {
                U32F(this, 0x2B8) = fn_801CD610(this, U32F(this, 0x2C0), U32F(s, 0x24) + 1, U32F(s, 0x14));
                U16F(this, 0x2D4) = 3;
            }
        } else if (st == 2) {
            if ((U32F(s, 0x2C) & 0x40) && U32F(s, 0x24) + 1 != U32F(s, 0x14)) {
                U32F(this, 0x2B8) = fn_801CD610(this, U32F(this, 0x2C0), U32F(s, 0x24) + 1, U32F(s, 0x14));
                U16F(this, 0x2D4) = 3;
            }
        }
        if (U32F(this, 0x2B8) != 0xFFFFFFFF) {
            PF(this, 0x230) = po_PlayFileRq(U32F(this, 0x2B8));
            fn_801CB754(this);
        }
    }
}

// ---- 0x801DA1CC
// NONMATCHING: 97% block order of the state selection differs
void SLib_set_instance::SeqSorted_Initialize() {
    void* smp = PF(this, 0xC);
    if (U16F(smp, 4) != 3) smp = 0;
    U32F(this, 0x2BC) = 0;
    U32F(this, 0x2B8) = 0;
    PF(this, 0x230) = po_PlayFileRq(0);
    U16F(this, 0x2D4) = 0;
    if (PF(smp, 0x28) != 0) {
        if (PF(smp, 0x20) != 0) {
            U16F(this, 0x2D4) = 1;
        } else {
            U16F(this, 0x2D4) = 2;
        }
    }
}

// ---- 0x801DA258: SeqSorted_Update, per-frame sorted-sequence state machine
// NONMATCHING: 96% register allocation of the vtable loads and the null-guard layout differ; logic verified
void SLib_set_instance::SeqSorted_Update() {
    void* smp = PF(this, 0xC);
    if (U16F(smp, 4) != 3) {
        smp = 0;
    }
    void* h = PF(this, 0x230);
    if (h) {
        long r;
        if (U32F(h, 0x1C) != 0) r = 4;
        else if (*(float*)((char*)h + 0x194) != 0.0f) r = 1;
        else if (U32F(h, 0x18) == 1) r = 1;
        else r = ((long (*)(void*))(*(void**)(*(char**)h + 0x5C)))(h);
        if (r != 0) return;
    }
    ((void (*)(void*, void*))VSLOT(*(void**)this, 0x3C))(this, PF(this, 0x230));
    long mode = U32F(this, 0x14);
    PF(this, 0x230) = 0;
    if (mode == 3) {
        SeqSorted_StopDeferred();
        return;
    }
    if (U32F(this, 0x14) != 1) return;
    if (U32F(smp, 0x28) == 0xFFFFFFFF) {
        U32F(this, 0x2B8) = U32F(this, 0x2B8) + 1;
        if (U32F(this, 0x2B8) > U32F(smp, 0x24)) U32F(this, 0x2B8) = U32F(smp, 0x20);
        if (U32F(smp, 0x20) != 0 && U32F(this, 0x2B8) >= U32F(smp, 0x20)) U16F(this, 0x2D4) = 2;
    } else if (U32F(smp, 0x28) != 0) {
        switch (U16F(this, 0x2D4)) {
        case 1:
            U32F(this, 0x2B8) = U32F(this, 0x2B8) + 1;
            if (U32F(this, 0x2B8) >= U32F(smp, 0x20)) U16F(this, 0x2D4) = 2;
            break;
        case 2:
            U32F(this, 0x2B8) = U32F(this, 0x2B8) + 1;
            if (U32F(this, 0x2B8) > U32F(smp, 0x24)) {
                U32F(this, 0x2B8) = U32F(smp, 0x20);
                U32F(this, 0x2BC) = U32F(this, 0x2BC) + 1;
            }
            if (U32F(this, 0x2BC) > U32F(smp, 0x28)) {
                U32F(this, 0x2B8) = U32F(smp, 0x24) + 1;
                U16F(this, 0x2D4) = 3;
                if (U32F(this, 0x2B8) >= U32F(smp, 0x14)) {
                    U32F(this, 0x2B8) = 0xFFFFFFFF;
                    return;
                }
            }
            break;
        case 3:
            U32F(this, 0x2B8) = U32F(this, 0x2B8) + 1;
            if (U32F(this, 0x2B8) >= U32F(smp, 0x14)) {
                U32F(this, 0x2B8) = 0xFFFFFFFF;
                return;
            }
            break;
        }
    } else {
        U32F(this, 0x2B8) = U32F(this, 0x2B8) + 1;
        if (U32F(this, 0x2B8) >= U32F(smp, 0x14)) {
            U32F(this, 0x2B8) = 0xFFFFFFFF;
            return;
        }
    }
    PF(this, 0x230) = po_PlayFileRq(U32F(this, 0x2B8));
    fn_801CB754(this);
}

// ---- 0x801DA4B0
// NONMATCHING: 92% register allocation of this/handle differs; logic verified
void SLib_set_instance::SeqSorted_StopImmediate() {
    fn_801C6FE8(this, 3);
    void* h = PF(this, 0x230);
    if (h) {
        ((void (*)(void*))VSLOT(*(void**)h, 0x18))(h);
        ((void (*)(void*, void*))VSLOT(*(void**)this, 0x3C))(this, PF(this, 0x230));
        PF(this, 0x230) = 0;
    }
    SeqSorted_StopDeferred();
}

// ---- 0x801DA524
// NONMATCHING: 98% register allocation of this/index differs; logic verified
void SLib_set_instance::SeqSorted_StopDeferred() {
    void* smp;
    unsigned long idx;
    SLib_set_instance* self;
    self = this;
    idx = U32F(self, 0x2B8);
    smp = PF(self, 0xC);
    if (U16F(smp, 4) != 3) smp = 0;
    fn_801C6FE8(self, 3);
    if (PF(self, 0x230) == 0 && U32F(self, 0x2B8) != 0xFFFFFFFF) {
        long st = U16F(self, 0x2D4);
        U32F(self, 0x2B8) = 0xFFFFFFFF;
        switch (st) {
        case 1:
            if (U32F(smp, 0x2C) & 0x10) {
                if (idx + 1 < U32F(smp, 0x20)) U32F(self, 0x2B8) = idx + 1;
            }
            if (U32F(self, 0x2B8) == 0xFFFFFFFF && (U32F(smp, 0x2C) & 0x20)) {
                U32F(self, 0x2B8) = U32F(smp, 0x20);
                U16F(self, 0x2D4) = 2;
            }
            if (U32F(self, 0x2B8) == 0xFFFFFFFF && (U32F(smp, 0x2C) & 0x40)) {
                unsigned long n = U32F(smp, 0x24) + 1;
                U32F(self, 0x2B8) = n;
                U16F(self, 0x2D4) = 3;
                if (n >= U32F(smp, 0x14)) U32F(self, 0x2B8) = 0xFFFFFFFF;
            }
            break;
        case 2:
            if ((U32F(smp, 0x2C) & 0x30) && idx + 1 <= U32F(smp, 0x24)) U32F(self, 0x2B8) = idx + 1;
            if (U32F(self, 0x2B8) == 0xFFFFFFFF && (U32F(smp, 0x2C) & 0x40)) {
                unsigned long n = U32F(smp, 0x24) + 1;
                U32F(self, 0x2B8) = n;
                U16F(self, 0x2D4) = 3;
                if (n >= U32F(smp, 0x14)) U32F(self, 0x2B8) = 0xFFFFFFFF;
            }
            break;
        case 3:
            if ((U32F(smp, 0x2C) & 0x50) && idx + 1 < U32F(smp, 0x14)) U32F(self, 0x2B8) = idx + 1;
            break;
        }
        if (U32F(self, 0x2B8) != 0xFFFFFFFF) {
            PF(self, 0x230) = po_PlayFileRq(U32F(self, 0x2B8));
            fn_801CB754(self);
        }
    }
}

// ---- 0x801DA710: init of the 0x38-byte sequence object (returns self)
extern "C" void* fn_801DA710(void* self) {
    fn_801BCF10(self, 7);
    PF(self, 0xC) = lbl_8044FC20;
    U32F(self, 0x10) = 0;
    U32F(self, 0x14) = 0;
    U32F(self, 0x18) = 0;
    U32F(self, 0x1C) = 0;
    U32F(self, 0x20) = 0;
    U32F(self, 0x24) = 0;
    U32F(self, 0x28) = 0xFFFFFFFF;
    U16F(self, 0x2C) = 0xFFFF;
    U32F(self, 0x30) = 0;
    return self;
}

// ---- 0x801DA784: deleting dtor of the 0x38-byte sequence object
// NONMATCHING: 94% epilogue and null-check layout differs; logic verified
extern "C" void* fn_801DA784(void* self, short flags) {
    if (self) {
        PF(self, 0xC) = lbl_8044FC20;
        ((void (*)(void*))VSLOT(PF(self, 0xC), 0x10))(self);
        fn_801BCF34(self, 0);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// ---- 0x801DA800: forwarder through the secondary vtable slot 0x14
// NONMATCHING: 97% tail-call layout differs; logic verified
extern "C" void fn_801DA800(void* self) {
    ((void (*)(void*))VSLOT(PF(self, 0xC), 0x14))(self);
}

// ---- 0x801DA810
extern "C" void fn_801DA810(void* self) {
    for (unsigned long i = 0; i < U32F(self, 0x10); i++) {
        void* p = ((void**)PF(self, 0x14))[i];
        if (p) {
            fn_801E9C3C(lbl_8054E004, p);
        }
    }
    if (PF(self, 0x14) != 0) {
        fn_800403C4(lbl_804A807C, PF(self, 0x14));
    }
    long m = (long)U32F(self, 0x1C);
    PF(self, 0x14) = 0;
    if (m == 1) {
        ((SLib_smp*)self)->RandomMode_Free();
    } else if (m == 2) {
        ((SLib_smp*)self)->SwitchMode_Free();
    }
    ((SLib_smp*)self)->RandomHistoryFree();
}

// ---- 0x801DA8C0
extern "C" long fn_801DA8C0(void* self, void* arg) {
    U32F(self, 0) = U32F(arg, 4);
    long local;
    void* r = ((void* (*)(void*, void*, long*, long, long, long))fn_8003101C)(*(void**)arg, arg, &local, 0, 0, -1);
    if (r == 0 || local == 0) return 1;
    if (fn_801DA984(self, r) != 0) {
        if (U32F(self, 0x10) != 0) {
            PF(self, 0x14) = fn_8001CBD8(lbl_804A807C, U32F(self, 0x10) << 2);
            memset(PF(self, 0x14), 0, U32F(self, 0x10) << 2);
            fn_801DAB54(self, arg);
        }
        return 1;
    }
    return 0;
}

// ---- 0x801DA984
// NONMATCHING: 92% register allocation and block layout differ; logic verified
extern "C" void* fn_801DA984(void* self, void* cur) {
    unsigned long ver = fn_8002CCDC(&cur, 2, 0, 0);
    if (ver > 5) return 0;
    U32F(self, 0x10) = fn_8002CCDC(&cur, 2, 0, 0);
    if (ver >= 1) {
        unsigned long v = fn_8002CC1C(&cur, 2, 0);
        U16F(self, 6) = (unsigned short)((U16F(self, 6) & 0xFE63) | (v & 0x19C));
    }
    if (ver < 2) {
        U32F(self, 0x1C) = 0;
    } else {
        unsigned long mode = fn_8002CCDC(&cur, 2, 0, 0);
        U32F(self, 0x1C) = mode;
        if (mode == 1) {
            ((SLib_smp*)self)->RandomMode_Alloc();
            for (unsigned long i = 0; i < U32F(self, 0x10); i++) {
                short v = (short)fn_8002CC1C(&cur, 2, 0);
                ((short*)PF(self, 0x20))[i] = v;
            }
            if (ver >= 3) {
                U32F(self, 0x18) = (unsigned char)fn_8002C964(&cur, 2, 0);
            }
            ((SLib_smp*)self)->RandomHistoryAlloc();
        } else {
            ((SLib_smp*)self)->RandomMode_Free();
        }
        if (U32F(self, 0x1C) == 2) {
            unsigned short v = (unsigned short)fn_8002CC1C(&cur, 2, 0);
            U16F(self, 0x2C) = v;
            ((SLib_smp*)self)->SwitchMode_AssignVariable(v);
            for (unsigned long i = 0; i < U32F(self, 0x10); i++) {
                ((unsigned char*)PF(self, 0x30))[i] = (unsigned char)fn_8002C964(&cur, 2, 0);
            }
        } else {
            ((SLib_smp*)self)->SwitchMode_Free();
        }
    }
    if (ver < 5) {
        U16F(self, 6) = (unsigned short)(U16F(self, 6) | 0x40);
    }
    return cur;
}

// ---- 0x801DAB54
// NONMATCHING: 97% register allocation of the loop differs; logic verified
extern "C" void fn_801DAB54(void* self, void* arg) {
    unsigned long local;
    void* rec = fn_8003101C(*(void**)arg, &local, 1, 0, -1);
    unsigned long isnull = (rec == 0);
    unsigned long i = 0;
    unsigned long off = 0;
    unsigned long off4 = 0;
    while (!isnull && i < U32F(self, 0x10)) {
        char* r = (char*)rec + off;
        if ((U32F(r, 4) & 0x10000000) == 0 && PF(r, 0) != 0) {
            if ((U32F(lbl_8054E004, 0x9D8) & ~31u) != 0) {
                fn_800312A4(PF(r, 0), (char*)PF(self, 0x14) + off4, (void (*)())fn_801E9864, PF(r, 8), 0);
            } else {
                fn_800312A4(PF(r, 0), (char*)PF(self, 0x14) + off4, (void (*)())fn_801E98B0, PF(r, 8), 0);
            }
        }
        i++;
        off += 0xC;
        off4 += 4;
    }
}

// ---- 0x801DAC40
extern "C" void fn_801DAC40(void* self) {
    unsigned short f = U16F(self, 6);
    if (f & 1) return;
    U16F(self, 6) = (unsigned short)((f | 1) & ~0x18u);
    unsigned long n = U32F(self, 0x10);
    for (unsigned long i = 0; i < n; i++) {
        void* e = ((void**)PF(self, 0x14))[i];
        if (e) {
            U16F(self, 6) = (unsigned short)(U16F(self, 6) | (U16F(e, 6) & 0x18));
            return;
        }
    }
}

// ---- 0x801DACAC
// NONMATCHING: 99% register assignment of the two header words differs; logic verified
extern "C" void fn_801DACAC(void* self, void* src) {
    unsigned long k = U32F(src, 0x10);
    if (U32F(self, 0x10) != k) {
        if (k < U32F(self, 0x10)) {
            for (unsigned long i = k; i < U32F(self, 0x10); i++) {
                void* p = ((void**)PF(self, 0x14))[i];
                if (p) {
                    fn_801E9C3C(lbl_8054E004, p);
                }
            }
        }
        void* np = fn_800404E8(lbl_804A807C, PF(self, 0x14), U32F(src, 0x10) << 2);
        unsigned long n2 = U32F(src, 0x10);
        unsigned long old = U32F(self, 0x10);
        PF(self, 0x14) = np;
        if (n2 > old) {
            memset((char*)PF(self, 0x14) + (old << 2), 0, (n2 - old) << 2);
        }
    }
    long m = (long)U32F(src, 0x1C);
    unsigned long t = U32F(src, 0x18);
    unsigned long c = U32F(src, 0x10);
    U32F(self, 0x10) = c;
    U32F(self, 0x1C) = m;
    U32F(self, 0x18) = t;
    if (m == 1) {
        ((SLib_smp*)self)->RandomMode_Alloc();
        memcpy(PF(self, 0x20), PF(src, 0x20), U32F(src, 0x10) << 1);
        ((SLib_smp*)self)->RandomHistoryAlloc();
    } else {
        ((SLib_smp*)self)->RandomMode_Free();
        ((SLib_smp*)self)->RandomHistoryFree();
    }
    if ((long)U32F(self, 0x1C) == 2) {
        U16F(self, 0x2C) = U16F(src, 0x2C);
    } else {
        ((SLib_smp*)self)->SwitchMode_Free();
    }
    for (unsigned long i = 0; i < U32F(self, 0x10); i++) {
        void* a = ((void**)PF(self, 0x14))[i];
        if (a != ((void**)PF(src, 0x14))[i]) {
            fn_801E9C3C(lbl_8054E004, a);
            ((void**)PF(self, 0x14))[i] = ((void**)PF(src, 0x14))[i];
            if (((void**)PF(self, 0x14))[i] != 0) {
                LOA_AddRefToAddress__FPvl(((void**)PF(self, 0x14))[i], 1);
            }
        }
    }
}

// ---- 0x801DAE48: allocate a sequence object, init, call its slot 0x18 with the argument
// NONMATCHING: 92% register allocation differs; logic verified
extern "C" void* fn_801DAE48(void* arg) {
    void* p = fn_8001CBD8(lbl_804A807C, 0x38);
    if (p) {
        p = fn_801DA710(p);
    }
    ((void (*)(void*, void*))VSLOT(PF(p, 0xC), 0x18))(p, arg);
    return p;
}

// ---- 0x801DAEB0
// NONMATCHING: 91% search loop layout and frame size differ; logic verified
extern "C" unsigned long fn_801DAEB0(void* self, long flag) {
    unsigned long sz = U32F(self, 0x10) * 4 + 0x38;
    long mode = (long)U32F(self, 0x1C);
    if (mode == 1) {
        unsigned long k = U32F(self, 0x18);
        sz += U32F(self, 0x10) * 2;
        if (k == 2) {
            sz += U32F(self, 0x10);
        } else if (k == 1) {
            sz += 1;
        }
    } else if (mode == 2) {
        sz += U32F(self, 0x10);
    }
    if (flag != 0) {
        void* tmp = fn_80040290(lbl_804A807C, U32F(self, 0x10) * 4);
        memset(tmp, 0, U32F(self, 0x10) * 4);
        unsigned long uniq = 0;
        for (unsigned long i = 0; i < U32F(self, 0x10); i++) {
            void* e = ((void**)PF(self, 0x14))[i];
            if (e) {
                unsigned long j = 0;
                for (; j < uniq; j++) {
                    if (((void**)tmp)[j] == e) break;
                }
                if (j == uniq) {
                    ((void**)tmp)[uniq] = e;
                    uniq++;
                    sz += ((unsigned long (*)(void*, long))VSLOT(PF(e, 0xC), 0x2C))(e, 1);
                }
            }
        }
        fn_80040488(lbl_804A807C, tmp);
    }
    return sz;
}

// ---- 0x801DB000
unsigned long SLib_smp::b_PrivLoadBinData() {
    if (U16F(this, 6) & 2) return 0;
    unsigned long r = 0;
    for (unsigned long i = 0; i < U32F(this, 0x10); i++) {
        void* p = ((void**)PF(this, 0x14))[i];
        if (p) {
            r |= fn_801BD388(p);
        }
    }
    U16F(this, 6) = (unsigned short)(U16F(this, 6) | 2);
    return r;
}

// ---- 0x801DB08C
unsigned long SLib_smp::u_SortMode_GetInd() {
    unsigned long ind = (U32F(this, 0x34) + 1) % U32F(this, 0x10);
    U32F(this, 0x34) = ind;
    return ind;
}

// ---- 0x801DB0B0: constant getter (R4 unknown)
extern "C" long fn_801DB0B0() { return 5; }

// ---- 0x801DB0B8: SLib_smp_instance ctor
extern "C" void* __ct__17SLib_smp_instanceFv(void* self) {
    fn_801C4968(self);
    *(void**)self = __vt__17SLib_smp_instance;
    U32F(self, 0x234) = 0;
    U32F(self, 0x238) = 0;
    return self;
}

// ---- 0x801DB100: SLib_smp_instance deleting dtor
// NONMATCHING: 96% register allocation differs; logic verified
extern "C" void* __dt__17SLib_smp_instanceFv(void* self, short flags) {
    if (self) {
        *(void**)self = __vt__17SLib_smp_instance;
        ((void (*)(void*))VSLOT(*(void**)self, 0x40))(self);
        if (U32F(self, 0x234) != 0) {
            fn_800403C4(lbl_804A807C, (void*)U32F(self, 0x234));
        }
        U32F(self, 0x234) = 0;
        fn_801C4B94(self, 0);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}
