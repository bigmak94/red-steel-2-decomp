// SP (save list / script save object) load callbacks, engine 0x800CB158 (packet D0369).
#include "LyN/lyn.h"

struct OBJ; struct MDF; struct BIG;
struct LOA_tt_Ref { char pad0[4]; unsigned long unk4; OBJ* unk8; };
struct SP_Entry { unsigned long key; char body[0x90]; };                 // 0x94 bytes
struct SP_Rec { char name[0x40]; unsigned long count; SP_Entry* entries; };  // 0x48 bytes
struct SP {
    virtual void vfn0(long);                 // vtable +0x8 (called with 1 when the instance is dropped)
    unsigned long flags;                     // +0x04 (AfterLoading sets 0x80)
    unsigned short version;                  // +0x08
    char pad0A[0x16];
    unsigned long key;                       // +0x20 LOA key (0 = none)
    unsigned long count24;                   // +0x24
    unsigned long* remap;                    // +0x28
    unsigned long count2C;                   // +0x2C
    SP_Rec* recs;                            // +0x30
    static SP* spo_GetNewSPInstance(OBJ*, MDF*);
    static SP* p_Callback_LoadSP(LOA_tt_Ref*);
    long Load(OBJ*, unsigned long, void**);
    void AfterLoading();
    void SetSaveListNumber(unsigned long);
};

extern "C" void* fn_8003101C(BIG*, LOA_tt_Ref*, unsigned long*, long, long, long);
extern "C" void* fn_801216E8(SP*, void*, unsigned long);
extern "C" void fn_801217E8(SP*, unsigned long);
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);
extern "C" void fn_8002D81C(void*, void*, long, long, long);
extern "C" void fn_8002D1D0(void*, void*, long, long, void*);
extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" int sprintf(char*, const char*, ...);
extern char lbl_804A807C[0x480];                 // engine heap
extern BIG* lbl_8054DD80;

extern "C" long fn_800CB158() { return 0; }

// ---- 0x800CB160: SP::p_Callback_LoadSP(LOA_tt_Ref*) (static, LOA resource callback)
// NONMATCHING: 98% register allocation only (ref/instance saved regs and loop counters swapped); logic verified
SP* SP::p_Callback_LoadSP(LOA_tt_Ref* ref) {
    void* cur;
    unsigned long sp8;
    cur = fn_8003101C(lbl_8054DD80, ref, &sp8, 0, 0, -1);
    if (cur == 0) {
        return 0;
    }
    SP* inst = spo_GetNewSPInstance(ref->unk8, 0);
    cur = fn_801216E8(inst, cur, ref->unk4);
    if (cur == 0) {
        if (inst != 0) {
            inst->vfn0(1);
        }
        return 0;
    }
    unsigned long v26 = inst->version;
    if (v26 == 0) {
        v26 = fn_8002CCDC(&cur, 2, 0, 0);
    }
    if (v26 >= 2) {
        inst->key = fn_8002CCDC(&cur, 2, 0, 0);
    } else {
        inst->key = 0;
    }
    inst->count24 = fn_8002CCDC(&cur, 2, 0, 0);
    if (inst->count24 != 0) {
        inst->remap = (unsigned long*)fn_8001CBD8(lbl_804A807C, inst->count24 * 4);
        for (unsigned long i = 0; i < inst->count24; i++) {
            inst->remap[i] = fn_8002CCDC(&cur, 2, 0, 0);
        }
    }
    inst->SetSaveListNumber(fn_8002CCDC(&cur, 2, 0, 0));
    SP_Rec* rec = inst->recs;
    for (unsigned long j = 0; j < inst->count2C; j++) {
        if (v26 != 0) {
            fn_8002D81C(rec, &cur, 0x40, 2, 0);
        } else {
            sprintf(rec->name, "Save List %d", j);
        }
        rec->count = fn_8002CCDC(&cur, 2, 0, 0);
        rec->entries = (SP_Entry*)fn_8001CBD8(lbl_804A807C, rec->count * 0x94);
        for (unsigned long k = 0; k < rec->count; k++) {
            rec->entries[k].key = fn_8002CCDC(&cur, 2, 0, 0);
            fn_8002D1D0(rec->entries[k].body, &cur, 2, 0, rec->entries);
        }
        rec++;
    }
    fn_801217E8(inst, ref->unk4);
    return inst;
}
