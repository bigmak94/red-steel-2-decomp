// SLib sound variable manager, SLib_smp random / switch modes and two SLib set-instance helpers, engine 0x801EAA3C-0x801EB940 (packet D0331).
// Layouts (raw offsets, from the asm):
//   SLib_sound_variable_manager: +0x00 defs (lookup table for fn_801EA790), global set: +0x04 u8 values, +0x08 u16 keys,
//                                +0x0C u16 count; local set: +0x10 owner pointers, +0x14 u8 values, +0x18 u16 keys, +0x1C u32 count.
//   SLib_sound_variable:         +0x00 u16 key, +0x04 u8 list, +0x08 u8 list count, +0x0C u32 global flag.
//   SLib_smp:                    +0x10 u32 count, +0x18 u32 random param (1 random, 2 random with history),
//                                +0x1C u32 mode, +0x20 u16 cumulative chance array, +0x24 u16 history array,
//                                +0x28 s32 last pick, +0x2C u16 assigned variable, +0x30 u8 switch map, +0x230 SLib instance handle.
#include "LyN/lyn.h"

#define U8F(p, o)  (*(unsigned char*)((char*)(p) + (o)))
#define U16F(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U32F(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PF(p, o)   (*(void**)((char*)(p) + (o)))

extern char lbl_804A807C[0x480];                 // engine heap (fn_800403C4 = free)
extern void* lbl_8054E004;                       // SLib instance pointer (sda21)

extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void* fn_800404E8(void*, void*, unsigned long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void* fn_800400DC(void*, unsigned long, unsigned long);
extern "C" void* fn_80040290(void*, unsigned long);
extern "C" void fn_80040488(void*, void*);
extern "C" void* memset(void*, int, unsigned long);
extern "C" unsigned long fn_801EA2D0(void*);
extern "C" void* __construct_new_array(void*, void*, void*, unsigned long, unsigned long);
extern "C" unsigned long* fn_802CC540(long);
extern "C" long fn_80035C10(long, unsigned long);
extern "C" void fn_801C6FE8(void*, long);
extern "C" void ClearTimeLine__17SLib_set_instanceFv(void*);
extern "C" void QueueReset__13SLib_instanceFUl(void*, unsigned long);
extern "C" void fn_801CDBCC(void*, void*, unsigned long, void*, unsigned long);

class SLib_sound_variable {
public:
    unsigned short key;                  // 0x00
    char pad2[2];
    unsigned char* vals;                 // 0x04
    unsigned char n8;                    // 0x08
    char pad9[3];
    unsigned long global;                // 0x0C
};

extern "C" SLib_sound_variable* fn_801EA790(void*, unsigned long);

class SLib_sound_variable_manager {
public:
    long u_Global_GetIndex(unsigned long key) const;
    long u_Local_GetIndex(const void* owner, unsigned long key) const;
    void Global_RefVariable(SLib_sound_variable* var);
    void Global_SetValue(unsigned long key, unsigned long value);
    unsigned long u_Global_GetValueKey(unsigned long key);
    void Local_RefVariable(const void* owner, SLib_sound_variable* var);
    void Local_SetValue(void* owner, unsigned long key, unsigned long value);
    unsigned long u_Local_GetValueKey(const void* owner, unsigned long key);
    unsigned long u_GetValueKey(const void* owner, unsigned long key);

    void* defs;                          // 0x00
    unsigned char* gvals;                // 0x04
    unsigned short* gkeys;               // 0x08
    unsigned short gcount;               // 0x0C
    char pad0e[2];
    const void** lowners;                // 0x10
    unsigned char* lvals;                // 0x14
    unsigned short* lkeys;               // 0x18
    unsigned long lcount;                // 0x1C
};

// Handle of an SLib instance: virtual slots at 8 + 4 * index. Only the slots used by this packet are typed.
class SLib_handle_vt {
public:
#define SLIB_VF(i) virtual void f##i();
    SLIB_VF(0) SLIB_VF(1) SLIB_VF(2) SLIB_VF(3) SLIB_VF(4) SLIB_VF(5)
    virtual unsigned long f6(long);
    SLIB_VF(7) SLIB_VF(8) SLIB_VF(9) SLIB_VF(10) SLIB_VF(11) SLIB_VF(12) SLIB_VF(13) SLIB_VF(14)
    SLIB_VF(15) SLIB_VF(16) SLIB_VF(17) SLIB_VF(18) SLIB_VF(19) SLIB_VF(20) SLIB_VF(21) SLIB_VF(22)
    SLIB_VF(23) SLIB_VF(24) SLIB_VF(25) SLIB_VF(26) SLIB_VF(27) SLIB_VF(28)
    virtual void f29(unsigned long, unsigned long, void*);
#undef SLIB_VF
};

class SLib_smp {
public:
    unsigned long u_RandomMode_GetTotal() const;
    void RandomMode_Alloc();
    void RandomMode_Free();
    void RandomHistoryAlloc();
    void RandomHistoryFree();
    void RandomHistoryReset();
    long i_RandomPickChild();
    long i_PrivRandomPickChild() const;
    void SetChance(unsigned long index, unsigned short value);
    unsigned short u_GetChance(unsigned long index) const;
    void SwitchMode_AssignVariable(unsigned long key);
    void SwitchMode_Free();
    long u_SwitchMode_GetAssociatedFileIndex(unsigned long key) const;

    char p0[0x10];
    unsigned long count;                 // 0x10
    char p14[4];
    unsigned long randomParam;           // 0x18
    long mode;                           // 0x1C
    unsigned short* chance;              // 0x20
    unsigned short* hist;                // 0x24
    long last;                           // 0x28
    unsigned short assign;               // 0x2C
    char p2e[2];
    unsigned char* switchmap;            // 0x30
    char p34[0x1FC];
    void* handle;                        // 0x230
};

// ---- 0x801EAA3C
unsigned long SLib_sound_variable_manager::u_GetValueKey(const void* owner, unsigned long key) {
    if (defs == 0) return 0;
    SLib_sound_variable* rec = fn_801EA790(defs, key);
    if (rec == 0) return 0;
    if (rec->global != 0) return u_Global_GetValueKey(key);
    if (owner != 0) return u_Local_GetValueKey(owner, key);
    return fn_801EA2D0(rec);
}

// ---- 0x801EAAD8
long SLib_sound_variable_manager::u_Global_GetIndex(unsigned long key) const {
    if (gkeys != 0) {
        for (unsigned long i = 0; i < gcount; i++) {
            if (key == gkeys[i]) return i;
        }
    }
    return -1;
}

// ---- 0x801EAB28
long SLib_sound_variable_manager::u_Local_GetIndex(const void* owner, unsigned long key) const {
    if (lkeys != 0 && lowners != 0) {
        for (unsigned long i = 0; i < lcount; i++) {
            if (lowners[i] == owner && key == lkeys[i]) return i;
        }
    }
    return -1;
}

// ---- 0x801EAB9C
void SLib_sound_variable_manager::Global_RefVariable(SLib_sound_variable* var) {
    unsigned long idx = u_Global_GetIndex(var->key);
    if (idx == 0xFFFFFFFF) {
        if (gcount == 0) gvals = (unsigned char*)fn_8001CBD8(lbl_804A807C, 1);
        else gvals = (unsigned char*)fn_800404E8(lbl_804A807C, gvals, gcount + 1);
        gcount++;
        unsigned long v = fn_801EA2D0(var);
        gvals[gcount - 1] = (unsigned char)v;
    }
}

// ---- 0x801EAC40
void SLib_sound_variable_manager::Global_SetValue(unsigned long key, unsigned long value) {
    if (defs == 0) return;
    unsigned long idx = u_Global_GetIndex(key);
    if (idx == 0xFFFFFFFF) {
        SLib_sound_variable* rec = fn_801EA790(defs, key);
        if (rec == 0) return;
        Global_RefVariable(rec);
        idx = u_Global_GetIndex(key);
    }
    gvals[idx] = (unsigned char)value;
}

// ---- 0x801EACC4
unsigned long SLib_sound_variable_manager::u_Global_GetValueKey(unsigned long key) {
    unsigned long idx = u_Global_GetIndex(key);
    if (idx == 0xFFFFFFFF) {
        SLib_sound_variable* rec = fn_801EA790(defs, key);
        if (rec == 0) return 0;
        Global_RefVariable(rec);
        idx = u_Global_GetIndex(key);
    }
    return gvals[idx];
}

// ---- 0x801EAD3C
void SLib_sound_variable_manager::Local_RefVariable(const void* owner, SLib_sound_variable* var) {
    unsigned long idx = u_Local_GetIndex(owner, var->key);
    if (idx == 0xFFFFFFFF) {
        lcount = lcount + 1;
        if (lcount > 1) {
            lowners = (const void**)fn_800404E8(lbl_804A807C, (void*)lowners, lcount * 4);
            lkeys = (unsigned short*)fn_800404E8(lbl_804A807C, (void*)lkeys, lcount * 2);
            lvals = (unsigned char*)fn_800404E8(lbl_804A807C, lvals, lcount);
        } else {
            lowners = (const void**)fn_8001CBD8(lbl_804A807C, 4);
            lkeys = (unsigned short*)fn_8001CBD8(lbl_804A807C, 2);
            lvals = (unsigned char*)fn_8001CBD8(lbl_804A807C, 1);
        }
        lowners[lcount - 1] = owner;
        lkeys[lcount - 1] = var->key;
        unsigned long v = fn_801EA2D0(var);
        lvals[lcount - 1] = (unsigned char)v;
    }
}

// ---- 0x801EAE58
void SLib_sound_variable_manager::Local_SetValue(void* owner, unsigned long key, unsigned long value) {
    unsigned long idx = u_Local_GetIndex(owner, key);
    if (idx == 0xFFFFFFFF || idx >= lcount) {
        SLib_sound_variable* rec = fn_801EA790(defs, key);
        if (rec == 0) return;
        Local_RefVariable(owner, rec);
        idx = u_Local_GetIndex(owner, key);
    }
    lvals[idx] = (unsigned char)value;
}

// ---- 0x801EAEE8
unsigned long SLib_sound_variable_manager::u_Local_GetValueKey(const void* owner, unsigned long key) {
    unsigned long idx = u_Local_GetIndex(owner, key);
    if (idx == 0xFFFFFFFF) {
        SLib_sound_variable* rec = fn_801EA790(defs, key);
        if (rec == 0) return 0;
        Local_RefVariable(owner, rec);
        idx = u_Local_GetIndex(owner, key);
    }
    return lvals[idx];
}

// ---- 0x801EAF6C
void SLib_smp::RandomMode_Alloc() {
    if (chance != 0) chance = (unsigned short*)fn_800404E8(lbl_804A807C, chance, count * 2);
    else chance = (unsigned short*)fn_8001CBD8(lbl_804A807C, count * 2);
}

// ---- 0x801EAFD4
void SLib_smp::RandomMode_Free() {
    if (chance != 0) {
        fn_800403C4(lbl_804A807C, chance);
        chance = 0;
    }
}

// ---- 0x801EB01C
unsigned long SLib_smp::u_RandomMode_GetTotal() const {
    if (count != 0 && mode == 1) return chance[count - 1];
    return 0;
}

// ---- 0x801EB050
void SLib_smp::RandomHistoryAlloc() {
    RandomHistoryFree();
    if (randomParam == 2) {
        hist = (unsigned short*)fn_8001CBD8(lbl_804A807C, count * 2);
        memset(hist, 0, count * 2);
    }
    last = -1;
}

// ---- 0x801EB0B8
void SLib_smp::RandomHistoryFree() {
    last = -1;
    if (hist != 0) fn_800403C4(lbl_804A807C, hist);
    hist = 0;
}

// ---- 0x801EB108
void SLib_smp::RandomHistoryReset() {
    if (hist != 0) memset(hist, 0, count * 2);
}

// ---- 0x801EB12C
// NONMATCHING: 99% register allocation of the loop counters differs; logic verified
long SLib_smp::i_RandomPickChild() {
    long pick;
    if (randomParam == 2) {
        for (unsigned long i = 0; i < count; i++) {
            if (hist[i] != 0) hist[i] = u_GetChance(i);
        }
        for (unsigned long i = 0; i < count; i++) {
            if (hist[i] != 0) SetChance(i, 0);
        }
        pick = i_PrivRandomPickChild();
        for (unsigned long i = 0; i < count; i++) {
            unsigned short h = hist[i];
            if (h != 0) {
                SetChance(i, h);
                hist[i] = 1;
            }
        }
        if (pick < 0) {
            RandomHistoryReset();
            pick = i_PrivRandomPickChild();
            if (last == pick) pick = i_PrivRandomPickChild();
            if (last == pick) pick = (long)(((unsigned long)pick + 1) % count);
        }
        if (pick >= 0) hist[pick] = 1;
        last = pick;
        return pick;
    }
    if (randomParam == 1) {
        pick = i_PrivRandomPickChild();
        if (last == pick) {
            for (unsigned long j = 0; j < count; j++) {
                pick = i_PrivRandomPickChild();
                if (last != pick) break;
            }
            if (last == pick) pick = (long)(((unsigned long)pick + 1) % count);
        }
        last = pick;
        return pick;
    }
    return i_PrivRandomPickChild();
}

// ---- 0x801EB31C
long SLib_smp::i_PrivRandomPickChild() const {
    long r;
    if ((unsigned short)u_RandomMode_GetTotal() != 0) {
        r = fn_80035C10(0, (unsigned short)u_RandomMode_GetTotal());
    } else {
        return -1;
    }
    long i;
    for (i = 0; i < (long)count; i++) {
        if (r < (long)chance[i]) return i;
    }
    return i;
}

// ---- 0x801EB3B4
void SLib_smp::SetChance(unsigned long index, unsigned short value) {
    unsigned short carry = 0;
    unsigned short v = value;
    for (unsigned long i = index; i < count; i++) {
        if (i < count - 1) carry = (unsigned short)(chance[i + 1] - chance[i]);
        if (i != 0) chance[i] = (unsigned short)(v + chance[i - 1]);
        else chance[i] = v;
        v = carry;
    }
}

// ---- 0x801EB42C
unsigned short SLib_smp::u_GetChance(unsigned long index) const {
    if (index == 0) return chance[index];
    return (unsigned short)(chance[index] - chance[index - 1]);
}

// ---- 0x801EB464
void SLib_smp::SwitchMode_AssignVariable(unsigned long key) {
    SLib_sound_variable* rec;
    void* defs_ = PF(lbl_8054E004, 0x9C8);
    if (defs_ != 0) rec = fn_801EA790(defs_, key);
    else rec = 0;
    if (switchmap == 0) {
        unsigned long n = count;
        unsigned long* tbl = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx;
        if (tbl != 0) idx = tbl[U32F(heap, 0x388)];
        else idx = 0;
        unsigned long align = *(unsigned long*)(heap + 0x3c + idx * 0x2c);
        switchmap = (unsigned char*)fn_800400DC(heap, n, align);
    } else {
        switchmap = (unsigned char*)fn_800404E8(lbl_804A807C, switchmap, count);
    }
    for (unsigned long i = 0; i < count; i++) {
        if (rec != 0 && i < rec->n8) switchmap[i] = rec->vals[i];
        else switchmap[i] = 0xFF;
    }
    assign = (unsigned short)key;
}

// ---- 0x801EB574
void SLib_smp::SwitchMode_Free() {
    assign = 0xFFFF;
    if (switchmap != 0) fn_800403C4(lbl_804A807C, switchmap);
    switchmap = 0;
}

// ---- 0x801EB5C8
long SLib_smp::u_SwitchMode_GetAssociatedFileIndex(unsigned long key) const {
    for (unsigned long i = 0; i < count; i++) {
        if (key == switchmap[i]) return i;
    }
    return -1;
}

// ---- 0x801EB604 (SLib_smp constructor; a void function with the ctor symbol)
extern "C" void __ct__8SLib_smpFv(char* self) {
    fn_801C6FE8(self, 3);
    if (PF(self, 0x230) != 0) {
        ((SLib_handle_vt*)PF(self, 0x230))->f4();
        QueueReset__13SLib_instanceFUl(PF(self, 0x230), 0);
        QueueReset__13SLib_instanceFUl(PF(self, 0x230), 1);
        ClearTimeLine__17SLib_set_instanceFv(self);
    }
}

// ---- 0x801EB670 (set instance sequence update; unnamed)
// NONMATCHING: 97% stack slots of local8/local12 are swapped; logic verified
extern "C" void fn_801EB670(char* self) {
    if (PF(self, 0x230) == 0) return;
    char* smp = (char*)PF(self, 0x0C);
    smp = (U16F(smp, 4) == 3) ? smp : 0;
    if (U32F(PF(self, 0x230), 0x20C) == U32F(self, 0x20C)) return;
    long st = U32F(self, 0x2F8);
    if (st == 1 && PF(self, 0x2FC) != 0) {
        char* buf = (char*)fn_80040290(lbl_804A807C, U32F(self, 0x300) * 8);
        unsigned long local8 = 0;
        ClearTimeLine__17SLib_set_instanceFv(self);
        U32F(self, 0x2D0) = ((SLib_handle_vt*)PF(self, 0x230))->f6(1);
        for (unsigned long i = 0; i < U32F(self, 0x300); i++) {
            void* obj = PF(smp, 0x18);
            unsigned long vfn = U32F(*(void**)obj, 8);
            fn_801CDBCC(self, buf, ((unsigned long*)PF(self, 0x2FC))[i], &local8, vfn);
        }
        unsigned long nf = 1 - U32F(self, 0x20C);
        U32F(self, 0x20C) = nf;
        ((SLib_handle_vt*)PF(self, 0x230))->f29(nf, U32F(self, 0x300), buf);
        U32F(self, 0x308) = U32F(self, 0x20C);
        fn_80040488(lbl_804A807C, buf);
        if (PF(self, 0x2FC) != 0) fn_800403C4(lbl_804A807C, PF(self, 0x2FC));
        U32F(self, 0x2FC) = 0;
        U32F(self, 0x300) = 0;
        U32F(self, 0x304) = 0;
        U32F(self, 0x2F8) = 2;
    } else if (st == 2) {
        U32F(self, 0x2F8) = 3;
        U32F(self, 0x20C) = 1 - U32F(self, 0x20C);
    } else if (st == 3) {
        void* arr;
        unsigned long k;
        unsigned long vfn;
        unsigned long local12 = 0;
        vfn = U32F(*(void**)PF(smp, 0x18), 8);
        char* blk = (char*)fn_8001CBD8(lbl_804A807C, 0x20);
        arr = __construct_new_array(blk, 0, 0, 8, 2);
        k = 1;
        do {
            fn_801CDBCC(self, arr, 0, &local12, vfn);
        } while (k-- != 0);
        unsigned long nf = 1 - U32F(self, 0x20C);
        U32F(self, 0x20C) = nf;
        ((SLib_handle_vt*)PF(self, 0x230))->f29(nf, local12, arr);
        if (arr != 0) fn_800403C4(lbl_804A807C, (char*)arr - 0x10);
        U32F(self, 0x308) = 0xFFFFFFFF;
        U32F(self, 0x2F8) = 0;
    }
}

// ---- 0x801EB8B0 (unnamed; looks up the entry of a sorted list at +0x2CC for the value returned by obj->f6(1))
extern "C" void fn_801EB8B0(char* self, void* obj) {
    unsigned long t = ((SLib_handle_vt*)obj)->f6(1);
    char* node = (char*)PF(self, 0x2CC);
    while (node != 0 && t < U32F(node, 0)) node = (char*)PF(node, 0x0C);
    if (node != 0 && t >= U32F(node, 0)) {
        U16F(self, 0x2D6) = (unsigned short)U32F(node, 8);
        U32F(self, 0x2D8) = U32F(node, 0);
        U32F(self, 0x2DC) = U32F(node, 4);
    }
}
