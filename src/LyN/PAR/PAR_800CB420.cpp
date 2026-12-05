// SP (save list / script save object) AfterLoading, engine 0x800CB420 (packet D0369).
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

struct LOA_ResMap { char pad[0x4C]; unsigned short count; char pad2[2]; unsigned long* table; };

void LOA_ResolveKey(BIG*, unsigned long*, unsigned long, char*);
extern "C" void fn_80137B4C(void*, void*, void*, long, long);
extern BIG* lbl_8054DD80;
extern void* lbl_8054DD84;

// ---- 0x800CB420: SP::AfterLoading()
// NONMATCHING: 99.6% register allocation only (loop counters and index registers swapped); logic verified
void SP::AfterLoading() {
    unsigned long sp8;
    flags = flags | 0x80;
    if (key != 0) {
        sp8 = key;
        LOA_ResolveKey(lbl_8054DD80, &sp8, 0, 0);
        if (sp8 != 0) {
            for (unsigned long i = 0; i < count24; i++) {
                unsigned long v = remap[i];
                if (v < ((LOA_ResMap*)sp8)->count) {
                    remap[i] = ((LOA_ResMap*)sp8)->table[v];
                } else {
                    remap[i] = 0;
                }
            }
            for (unsigned long j = 0; j < count2C; j++) {
                for (unsigned long k = 0; k < recs[j].count; k++) {
                    unsigned long v = recs[j].entries[k].key;
                    if (v < ((LOA_ResMap*)sp8)->count) {
                        recs[j].entries[k].key = ((LOA_ResMap*)sp8)->table[v];
                    } else {
                        recs[j].entries[k].key = 0;
                    }
                }
            }
            return;
        }
        for (unsigned long i = 0; i < count24; i++) {
            remap[i] = 0;
        }
        for (unsigned long j = 0; j < count2C; j++) {
            for (unsigned long k = 0; k < recs[j].count; k++) {
                recs[j].entries[k].key = 0;
            }
        }
        return;
    }
    for (unsigned long i = 0; i < count24; i++) {
        fn_80137B4C(lbl_8054DD84, lbl_8054DD80, &remap[i], 0, 0);
    }
    for (unsigned long j = 0; j < count2C; j++) {
        for (unsigned long k = 0; k < recs[j].count; k++) {
            fn_80137B4C(lbl_8054DD84, lbl_8054DD80, &recs[j].entries[k], 0, 0);
        }
    }
}
