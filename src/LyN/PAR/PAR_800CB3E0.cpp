// SP (save list / script save object) Load entry, engine 0x800CB3E0 (packet D0369).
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

extern "C" void fn_800312A4(unsigned long, void**, void (*)(LOA_tt_Ref*), OBJ*, long);

// ---- 0x800CB3E0: SP::Load(OBJ*, unsigned long, void**), this unused
long SP::Load(OBJ* obj, unsigned long ul, void** pp) {
    fn_800312A4(ul, pp, (void (*)(LOA_tt_Ref*))&SP::p_Callback_LoadSP, obj, 0);
    return 1;
}
