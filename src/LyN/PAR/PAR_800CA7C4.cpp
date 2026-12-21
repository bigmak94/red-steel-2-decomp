// ACT action loading and SP (save list) object, engine 0x800CA7C4-0x800CB158 (packet D0439).
// Layouts (raw offsets, from the asm):
//   ACT_tt_Action (0x144): see PAR_800CA4A0.cpp; +0x140 item count, +0x143 kind.
//   SP (save list object): +0x00 vptr (lbl_8044C998), +0x04 flags (ctor |= 0x80), +0x0A u16 0x25,
//     +0x18 owner OBJ*, +0x24 count24, +0x28 remap (u32 x count24), +0x2C count of save lists, +0x30 SP_Rec array.
//   SP_Rec (0x48): +0x00 name (0x40, "Save List %d"), +0x40 count, +0x44 entries (0x94 each).
//   Virtual slots are at vtable + 8 + 4*index: slot 0 (offset 8) = dtor-like Destroy(1), offset 0x6C = po_GetNewInstance.
#include "LyN/lyn.h"

struct BIG;
struct LOA_tt_Ref;
struct EVE { static void p_Callback_LoadTrl(LOA_tt_Ref* r); };
struct ACT_tt_Transition { unsigned short t0; unsigned short t2; unsigned char b4; unsigned char b5; unsigned short t6; };
struct ACT_tt_Item {
    void* p0;
    ACT_tt_Transition* p4;
    unsigned short n8;
    unsigned short nA;
    unsigned char bC;
    unsigned char bD;
    unsigned char bE;
    float f10;
};
struct ACT_tt_Action {
    ACT_tt_Item items[16];
    unsigned char count140;
    unsigned char b141;
    unsigned char b142;
    unsigned char b143;
};
struct ACT_tt_Kit {
    ACT_tt_Action* slots[0x200];
    unsigned long sub800;
    char pad804[4];
};

struct ACT {
    static ACT_tt_Action* p_Callback_LoadACT(LOA_tt_Ref* ref);
    static ACT_tt_Kit* p_Callback_LoadAck(LOA_tt_Ref* ref);
    static unsigned long* pu32_LoadACT(ACT_tt_Action* a, unsigned long* pu);
    static unsigned long* pu32_LoadItemTransition(ACT_tt_Action* a, ACT_tt_Transition* t, unsigned long* pu);
};

extern char lbl_804A807C[0x480];       // engine heap
extern "C" void fn_800403C4(void*, void*);

struct SP_Rec_ { char name[0x40]; unsigned long count; void* entries; };      // 0x48
// The deleting destructor is the first virtual (vtable + 8); only used to call it through the vptr.
struct SP_VDtor { virtual void d0(long deleting); };
struct SP;
// The vtable slot at +0x6C (index 25: d0, v1..v24, then this) is po_GetNewInstance.
struct SP_VDup { virtual void d0(long deleting); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual SP* po_GetNewInstance(OBJ* obj, MDF* mdf); };
struct SP {
    char* vptr;                    // +0x00
    unsigned long flags;           // +0x04
    unsigned short u08;            // +0x08
    unsigned short u0A;            // +0x0A
    char pad0C[0xC];
    OBJ* owner;                    // +0x18
    char pad1C[8];
    unsigned long count24;         // +0x24
    unsigned long* remap;          // +0x28
    unsigned long count2C;         // +0x2C
    SP_Rec_* recs;                 // +0x30

    SP();
    ~SP();
    static SP* spo_GetNewSPInstance(OBJ* obj, MDF* mdf);
    SP* po_GetNewInstance(OBJ* obj, MDF* mdf);
    void Destroy(unsigned long a, unsigned long b);
    void FreeContent();
    SP* po_Duplicate(OBJ* obj, unsigned long ul, MDF* mdf);
    void SetSaveListNumber(unsigned long n);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

extern BIG* lbl_8054DD80;
extern char lbl_8044C998[];            // SP vtable
extern float lbl_8054F258;             // 100.0f

extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void* fn_800404E8(void*, void*, unsigned long);
extern "C" void* fn_8003101C(BIG*, LOA_tt_Ref*, unsigned long*, long, long, long);
extern "C" void fn_800312A4(unsigned long, void**, void (*)(LOA_tt_Ref*), OBJ*, long);
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);
extern "C" unsigned short fn_8002CC1C(void*, long, long);
extern "C" unsigned char fn_8002C964(void*, long, long);
extern "C" float fn_8002CE54(void*, long, long);
extern "C" void fn_8002DD9C(void*, void*, unsigned char, const char*);
extern "C" void fn_8002570C(void*);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" int sprintf(char*, const char*, ...);
extern "C" void fn_80120F20(void*);
extern "C" void fn_80120F5C(void*, long);
extern "C" void fn_8012107C(void*, void*, void*, unsigned long);
extern "C" void* __ct__2SPFv(void*);

// ---- 0x800CA7C4: unnamed (R4 hint: ACT::pu32_LoadItemACT); loads one action item, returns the advanced cursor
extern "C" unsigned long* fn_800CA7C4(ACT_tt_Action* a, ACT_tt_Item* item, unsigned long* pu) {
    unsigned long* cur = pu;
    item->p0 = 0;
    unsigned long id = fn_8002CCDC(&cur, 2, 0, 0);
    if (id) {
        fn_800312A4(id, (void**)item, &EVE::p_Callback_LoadTrl, 0, 0);
    }
    unsigned short n = fn_8002CC1C(&cur, 2, 0);
    unsigned long off, i;
    item->n8 = n;
    item->p4 = (ACT_tt_Transition*)(off = 0);
    if (n) {
        item->p4 = (ACT_tt_Transition*)fn_8001CBD8(lbl_804A807C, n * 8);
        for (i = 0; i < item->n8; i++, off += 8) {
            cur = ACT::pu32_LoadItemTransition(a, (ACT_tt_Transition*)((char*)item->p4 + off), cur);
        }
    }
    item->nA = fn_8002CC1C(&cur, 2, 0);
    item->bC = fn_8002C964(&cur, 2, 0);
    item->bD = fn_8002C964(&cur, 2, 0);
    if (a->b143 == 0) {
        unsigned long v = fn_8002C964(&cur, 2, 0);
        item->f10 = (float)v / lbl_8054F258;
        item->bE = fn_8002C964(&cur, 2, 0);
    } else {
        item->bE = fn_8002C964(&cur, 2, 0);
        item->f10 = fn_8002CE54(&cur, 2, 0);
    }
    return cur;
}

// ---- 0x800CA96C: ACT::pu32_LoadItemTransition(ACT_tt_Action*, ACT_tt_Transition*, unsigned long*) (static)
unsigned long* ACT::pu32_LoadItemTransition(ACT_tt_Action* a, ACT_tt_Transition* t, unsigned long* pu) {
    unsigned long* cur = pu;
    t->t0 = fn_8002CC1C(&cur, 2, 0);
    t->t2 = fn_8002CC1C(&cur, 2, 0);
    t->b4 = fn_8002C964(&cur, 2, 0);
    t->b5 = fn_8002C964(&cur, 2, 0);
    if (a->b143 == 0) {
        t->t6 = fn_8002CC1C(&cur, 2, 0);
    }
    return cur;
}

// ---- 0x800CAA10: ACT::p_Callback_LoadACT(LOA_tt_Ref*) (static, LOA resource callback)
ACT_tt_Action* ACT::p_Callback_LoadACT(LOA_tt_Ref* ref) {
    unsigned long size;
    unsigned long* data = (unsigned long*)fn_8003101C(lbl_8054DD80, ref, &size, 0, 0, -1);
    if (!data) {
        return 0;
    }
    ACT_tt_Action* a = (ACT_tt_Action*)fn_8001CBD8(lbl_804A807C, 0x144);
    ACT::pu32_LoadACT(a, data);
    return a;
}

// ---- 0x800CAA84: ACT::p_Callback_LoadAck(LOA_tt_Ref*) (static, LOA resource callback)
ACT_tt_Kit* ACT::p_Callback_LoadAck(LOA_tt_Ref* ref) {
    unsigned long size;
    unsigned long* data = (unsigned long*)fn_8003101C(lbl_8054DD80, ref, &size, 1, 0, -1);
    if (!data) {
        return 0;
    }
    ACT_tt_Kit* kit = (ACT_tt_Kit*)fn_8001CBD8(lbl_804A807C, 0x808);
    if (kit) {
        fn_8002570C(&kit->sub800);
    }
    for (unsigned long i = 0; i < 0x200; i++) {
        kit->slots[i] = 0;
        if (data[i * 3]) {
            fn_800312A4(data[i * 3], (void**)&kit->slots[i], (void (*)(LOA_tt_Ref*)) & ACT::p_Callback_LoadACT, 0, 0);
        }
    }
    return kit;
}

// ---- 0x800CAB4C: ACT::pu32_LoadACT(ACT_tt_Action*, unsigned long*) (static)
unsigned long* ACT::pu32_LoadACT(ACT_tt_Action* a, unsigned long* pu) {
    unsigned long* cur = pu;
    a->b141 = fn_8002C964(&cur, 2, 0);
    a->count140 = fn_8002C964(&cur, 2, 0);
    a->b143 = 0;
    if (a->b141 == 0xC0 && a->count140 == 0xDE) {
        a->b143 = (unsigned char)fn_8002CCDC(&cur, 2, 0, 0);
        a->b141 = fn_8002C964(&cur, 2, 0);
        a->count140 = fn_8002C964(&cur, 2, 0);
    }
    if (a->b143 == 0) {
        fn_8002CC1C(&cur, 2, 0);
    }
    if (a->b143 >= 2) {
        a->b142 = fn_8002C964(&cur, 2, 0);
    } else {
        a->b142 = 0;
    }
    if (a->b143 >= 3) {
        fn_8002DD9C(0, &cur, 1, 0);
    }
    for (unsigned long i = 0; i < a->count140; i++) {
        cur = fn_800CA7C4(a, &a->items[i], cur);
    }
    unsigned long n = a->count140;
    memset((char*)a + n * 0x14, 0, (0x10 - n) * 0x14);
    return cur;
}

// ---- 0x800CACBC: SP::SP()
SP::SP() {
    fn_80120F20(this);
    unsigned long f = flags;
    f |= 0x80;
    *(char**)this = lbl_8044C998;
    u0A = 0x25;
    count24 = 0;
    remap = 0;
    flags = f;
    count2C = 0;
    recs = 0;
    SetSaveListNumber(0x20);
}

// ---- 0x800CAD2C: SP::~SP() (deleting form: flag > 0 frees the object through operator delete)
SP::~SP() {
    *(char**)this = lbl_8044C998;
    FreeContent();
}

// ---- 0x800CAD90: SP::spo_GetNewSPInstance(OBJ*, MDF*) (static)
SP* SP::spo_GetNewSPInstance(OBJ* obj, MDF* mdf) {
    SP* sp;
    if (mdf != 0) {
        sp = (SP*)mdf;
    } else {
        sp = (SP*)fn_8001CBD8(lbl_804A807C, 0x34);
        if (sp) {
            sp = (SP*)__ct__2SPFv(sp);
        }
    }
    sp->owner = obj;
    return sp;
}

// ---- 0x800CADF0: SP::po_GetNewInstance(OBJ*, MDF*)
SP* SP::po_GetNewInstance(OBJ* obj, MDF* mdf) {
    return spo_GetNewSPInstance(obj, mdf);
}

// ---- 0x800CADFC: SP::Destroy(unsigned long, unsigned long)
void SP::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        fn_80120F5C(this, a);
        FreeContent();
        if (a && this) {
            ((SP_VDtor*)this)->d0(1);
        }
    }
}

// ---- 0x800CAE64: SP::FreeContent()
void SP::FreeContent() {
    fn_800403C4(lbl_804A807C, remap);
    remap = 0;
    for (unsigned long i = 0; i < count2C; i++) {
        fn_800403C4(lbl_804A807C, recs[i].entries);
    }
    fn_800403C4(lbl_804A807C, recs);
    count2C = 0;
    recs = 0;
}

// ---- 0x800CAEF0: SP::po_Duplicate(OBJ*, unsigned long, MDF*)
SP* SP::po_Duplicate(OBJ* obj, unsigned long ul, MDF* mdf) {
    SP* dup = ((SP_VDup*)this)->po_GetNewInstance(obj, mdf);
    dup->FreeContent();
    fn_8012107C(this, obj, dup, ul);
    dup->count24 = count24;
    unsigned long n = count24 * 4;
    dup->remap = (unsigned long*)fn_8001CBD8(lbl_804A807C, n);
    memcpy(dup->remap, remap, n);
    dup->count2C = count2C;
    n = count2C * 0x48;
    dup->recs = (SP_Rec_*)fn_8001CBD8(lbl_804A807C, n);
    memcpy(dup->recs, recs, n);
    for (unsigned long i = 0; i < count2C; i++) {
        memcpy(dup->recs[i].name, recs[i].name, 0x40);
        if (recs[i].entries) {
            n = recs[i].count * 0x94;
            dup->recs[i].entries = fn_8001CBD8(lbl_804A807C, n);
            memcpy(dup->recs[i].entries, recs[i].entries, n);
        }
    }
    return dup;
}

// ---- 0x800CB044: SP::SetSaveListNumber(unsigned long)
void SP::SetSaveListNumber(unsigned long n) {
    unsigned long i;
    if (n != count2C) {
        if (n < count2C) {
            if (recs) {
                for (i = n; i < count2C; i++) {
                    fn_800403C4(lbl_804A807C, recs[i].entries);
                }
                if (n == 0) {
                    fn_800403C4(lbl_804A807C, recs);
                    recs = 0;
                }
            }
        } else {
            recs = (SP_Rec_*)fn_800404E8(lbl_804A807C, recs, n * 0x48);
            for (i = count2C; i < n; i++) {
                sprintf(recs[i].name, "Save List %d", i);
                recs[i].count = 0;
                recs[i].entries = 0;
            }
        }
        count2C = n;
    }
}
