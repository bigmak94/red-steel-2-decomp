// ACT action / ack kits, engine 0x800CA4A0-0x800CA7C4 (packet D0439).
// Layouts (raw offsets, from the asm):
//   ACT_tt_Action (0x144): +0x000 16 items (0x14 each), +0x140 u8 item count, +0x141 u8 (0xC0 0xDE = extended header),
//     +0x142 u8, +0x143 u8 kind (0 = transitions carry a u16 at +6).
//   ACT_tt_Item (0x14): +0x0 void* (fn_80193BA8 releases it), +0x4 ACT_tt_Transition array (heap), +0x8 u16 count,
//     +0xA u16, +0xC u8, +0xD u8, +0xE u8, +0x10 float (byte / 100 when the action kind is 0).
//   ACT_tt_Transition (8): +0 u16, +2 u16, +4 u8, +5 u8, +6 u16.
//   ACT_tt_Kit (0x808): +0x000 512 ACT_tt_Action* slots, +0x800 sub-object (fn_8002570C / fn_8002571C / fn_800257D8 ...).
#include "LyN/lyn.h"

struct LOA_tt_Ref;
struct ACT_tt_Transition { unsigned short t0; unsigned short t2; unsigned char b4; unsigned char b5; unsigned short t6; };
struct ACT_tt_Item {
    void* p0;                          // +0x0
    ACT_tt_Transition* p4;             // +0x4
    unsigned short n8;                 // +0x8
    unsigned short nA;                 // +0xA
    unsigned char bC;                  // +0xC
    unsigned char bD;                  // +0xD
    unsigned char bE;                  // +0xE
    float f10;                         // +0x10
};
struct ACT_tt_Action {
    ACT_tt_Item items[16];             // +0x000
    unsigned char count140;            // +0x140
    unsigned char b141;                // +0x141
    unsigned char b142;                // +0x142
    unsigned char b143;                // +0x143
};
struct ACT_tt_Kit {
    ACT_tt_Action* slots[0x200];       // +0x000
    unsigned long sub800;              // +0x800
    char pad804[4];
};

struct ACT {
    static void DestroyActionAck(ACT_tt_Action* a);
    static void DestroyAck(ACT_tt_Kit* kit, ACT* act);
    static void MergeAck(ACT_tt_Kit* dst, ACT_tt_Kit* src, unsigned long ul, ACT* act);
    static void MergeKill(ACT_tt_Kit* kit, ACT* act);
};

extern char lbl_804A807C[0x480];       // engine heap

extern "C" long fn_80031E0C(void*);
extern "C" void fn_80193BA8(void*);
extern "C" void fn_800403C4(void*, void*);
extern "C" void fn_8002571C(void*, unsigned long);
extern "C" void fn_80025774(void*);
extern "C" void fn_800257D8(void*, unsigned long);
extern "C" void fn_8002580C(void*, unsigned long);
extern "C" long fn_80025844(void*, unsigned long);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);

// ---- 0x800CA4A0: unnamed (R4 hint: ACT::f32_GetItemDuration); frees the item arrays of an action
extern "C" void fn_800CA4A0(ACT_tt_Action* a) {
    if (a) {
        unsigned long i = 0;
        for (; i < a->count140; i++) {
            if (a->items[i].p0) {
                fn_80193BA8(a->items[i].p0);
            }
            if (a->items[i].p4) {
                fn_800403C4(lbl_804A807C, a->items[i].p4);
            }
        }
    }
}

// ---- 0x800CA51C: ACT::DestroyActionAck(ACT_tt_Action*) (static)
void ACT::DestroyActionAck(ACT_tt_Action* a) {
    if (a) {
        if (fn_80031E0C(a)) {
            fn_800CA4A0(a);
            fn_800403C4(lbl_804A807C, a);
        }
    }
}

// ---- 0x800CA570: ACT::DestroyAck(ACT_tt_Kit*, ACT*) (static)
void ACT::DestroyAck(ACT_tt_Kit* kit, ACT* act) {
    if (fn_80031E0C(kit)) {
        MergeKill(kit, act);
        for (unsigned long i = 0; i < 0x200; i++) {
            if (kit->slots[i]) {
                DestroyActionAck(kit->slots[i]);
                kit->slots[i] = 0;
            }
        }
        fn_800403C4(lbl_804A807C, kit);
    }
}

// ---- 0x800CA5F4: unnamed (R4 hint: ACT::pt_FindTransitionAck); finds the transition with key in item idx
// NONMATCHING: 99.1% register numbering only (count and the j*8 offset temp swap r6/r9); logic verified
extern "C" ACT_tt_Transition* fn_800CA5F4(ACT_tt_Action* a, unsigned short idx, unsigned short key) {
    if (!a) {
        return 0;
    }
    ACT_tt_Item* it;
    unsigned short n;
    it = &a->items[idx];
    n = it->n8;
    for (unsigned short j = 0; j < n; j++) {
        if (key == it->p4[j].t0) {
            return a->items[idx].p4 + j;
        }
    }
    return 0;
}

// ---- 0x800CA660: ACT::MergeAck(ACT_tt_Kit*, ACT_tt_Kit*, unsigned long, ACT*) (static), act unused
void ACT::MergeAck(ACT_tt_Kit* dst, ACT_tt_Kit* src, unsigned long ul, ACT* act) {
    if (src != dst) {
        if (!dst->sub800) {
            fn_8002571C(&dst->sub800, 0x200);
        }
        unsigned long flag = ul & 1;
        for (unsigned long i = 0; i < 0x200; i++) {
            if (flag && dst->slots[i]) {
                continue;
            }
            if (!src->slots[i]) {
                continue;
            }
            if (src->slots[i] == dst->slots[i]) {
                continue;
            }
            if (dst->slots[i]) {
                DestroyActionAck(dst->slots[i]);
                dst->slots[i] = 0;
            }
            LOA_AddRefToAddress__FPvl(src->slots[i], 1);
            dst->slots[i] = src->slots[i];
            fn_800257D8(&dst->sub800, i);
        }
    }
}

// ---- 0x800CA72C: ACT::MergeKill(ACT_tt_Kit*, ACT*) (static), act unused
void ACT::MergeKill(ACT_tt_Kit* kit, ACT* act) {
    if (kit) {
        for (unsigned long i = 0; i < 0x200; i++) {
            long d = fn_80025844(&kit->sub800, i);
            if (d) {
                fn_8002580C(&kit->sub800, i);
            }
            if (d) {
                if (kit->slots[i]) {
                    if (kit->slots[i]) {   // the target tests the slot twice (two beq on one compare)
                        DestroyActionAck(kit->slots[i]);
                        kit->slots[i] = 0;
                    }
                }
            }
        }
        fn_80025774(&kit->sub800);
    }
}
