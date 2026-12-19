// TXT (text module): module open, item duplication, language-table loading. Packet D0300.
#include "LyN/lyn.h"

struct LOA_tt_Ref;
struct TXL_Item_ { unsigned long a; unsigned long b; void* p8; void* pC; void* p10; float f14; void* p18; };  // 0x1C stride
struct TXL_Rec_ { TXL_Item_* items; unsigned long count; unsigned short* p8; unsigned long count2; };       // 0x10 bytes
struct TXG_Ent_ { unsigned long a; unsigned long b; unsigned long c; unsigned char c0, c1, c2, c3; };    // 0x10 stride
struct TXG_Rec_ { unsigned long w0; TXG_Ent_* ents; unsigned long n; short sC; short sE; unsigned long h10; unsigned long out14; };
extern void* lbl_8054DD80;
extern "C" unsigned long fn_8003101C(void* universe, void* ref, unsigned long* out, unsigned long a, unsigned long b, long c);
extern "C" unsigned long fn_8002CCDC(unsigned long* h, long a, long b, long c);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void memset_generic(void* p, int c, unsigned long n);
extern "C" unsigned char fn_8002C964(void* h, long size, long z);
extern "C" short fn_8002CC1C(void* h, long size, long z);
extern "C" float fn_8002CE54(void* h, long size, long z);
extern "C" void fn_8002D720(void* buf, void* h, unsigned long n, long sz, long z);
extern "C" void fn_8002D8E4(void* buf, void* h, unsigned long n, long sz, long z);
extern "C" void fn_8002DD9C(void* a, void* h, long n, long z);
extern "C" void fn_801E9864(LOA_tt_Ref*);
struct EVE { static void p_Callback_LoadTrl(LOA_tt_Ref*); };
void TYPE_text(unsigned long*);
void TYPE_dialog(unsigned long*);
extern "C" void fn_801013E4(void);
extern "C" void fn_8010141C(void);
extern "C" void fn_80101540(void);
extern "C" void fn_80101584(void);
extern "C" void fn_801015C0(void);
extern "C" void fn_801015FC(void);
extern "C" void fn_80101638(void);
extern "C" void fn_80101674(void);
extern "C" void fn_801016D0(void);
extern "C" void fn_80101710(void);
extern "C" void fn_801017AC(void);
extern "C" void fn_801018E4(void);
extern "C" void fn_80101A1C(void);
extern "C" void fn_80101AFC(void);
extern "C" void fn_80101B7C(void);
extern "C" void fn_80101BF8(void);
extern "C" void fn_80101C38(void);
extern "C" void fn_80101C78(void);
extern "C" void fn_80101CC8(void);
extern "C" void fn_80101DDC(void);
extern "C" void fn_80101E20(void);
extern "C" void fn_80101F18(void);
extern "C" void fn_80101FE8(void);
extern "C" void fn_801020D0(void);
extern "C" void fn_801021E0(void);
extern "C" void fn_80102260(void);
extern "C" void fn_801023FC(void);
extern "C" void fn_801025A0(void);
extern "C" void fn_80102610(void);
extern "C" void fn_801026B0(void);
extern "C" void fn_80102718(void);
extern "C" void fn_80102778(void);
extern "C" void fn_801027C4(void);
extern "C" void fn_80102800(void);
extern "C" void fn_80102844(void);
extern "C" void fn_80102878(void);
extern "C" void fn_80102924(void);
extern "C" void fn_801029D8(void);
extern "C" void fn_80102A70(void);
extern "C" void fn_80102B08(void);
extern "C" void fn_80102BA0(void);
extern "C" void fn_80102C70(void);
extern "C" void fn_80102CFC(void);
struct TXT_tt_Text_;
struct TXT_tt_DialogItem_ { char p0[4]; unsigned long flags; char p8[0x84]; void* trig8c; void* trig90; char p94[0x0c]; };  // 0xA0 stride
struct TXT_tt_DialogDescriptor_ {
    unsigned long flags;                                       // 0x00 (0x10000 = pending)
    unsigned long nItems;                                      // 0x04
    char* items;                                               // 0x08 (0xA0-byte items)
    unsigned long nAlloc;                                      // 0x0C
    void** out;                                                // 0x10 filtered item list
    unsigned long cnt;                                         // 0x14
    void** list;                                               // 0x18
    unsigned long w1c;                                         // 0x1C (ref word, set by p_Callback_LoadTxd)
};
struct SCR_tt_Trigger_ { char p[0x50]; unsigned long rc; };
struct TXT_Key { unsigned long id; unsigned long key; };      // record: 0 = text id, 4 = key for LOA search
extern void* lbl_8054DDF0;                                    // text state
extern void* lbl_8054DD84;                                    // universe
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" void fn_8007E434(long v);
struct TXT_Ent { void* ref; unsigned long flags; unsigned long id; }; // 12-byte entry of a TextLang
struct TXT_tt_TextLang_ { char pad[0x10]; TXT_Ent* ent; unsigned long n; unsigned long pending; void* ptr1c; };
struct TXT_tt_Text_ { void* ent; unsigned long n; };         // 0x1C-byte entries, w8 = value

extern char lbl_804A807C[0x480];                                      // heap (fn_8001CBD8 allocator), 0x480 bytes
extern char lbl_804B297C[16];                                      // OpenModule table descriptors
extern char lbl_804B2954[16];
extern unsigned long lbl_8054DE50;
extern unsigned long lbl_8054DE54;
extern unsigned long lbl_8054DE58;
extern volatile unsigned long lbl_8054D170;                   // 8-byte global copied onto itself in po_Duplicate
extern volatile unsigned long lbl_8054D174;
extern float lbl_8054DBB8;

extern "C" void fn_800258C0(void* table, long a, long b, long c);
extern "C" void fn_80025230(void* vec, void* elem);
extern "C" void fn_800FC818(float f);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_801BD388(unsigned long v);
extern "C" void fn_8012107C(void* self, void* obj, void* dup, unsigned long flags);
extern "C" void fn_800312A4(unsigned long ul, void** pp, void (*cb)(LOA_tt_Ref*), void* obj, long zero);
void LOA_AddRefToAddress(void* p, long n);
void* LOA_pt_KeySearchAddress(unsigned long key, unsigned long zero);

struct SCR {
    static void ResolveTrigger(SCR_tt_Trigger_*, unsigned long, char*);
    static unsigned long LoadTrigger(SCR_tt_Trigger_*, void*);
};

struct TXT {
    void** vt;                                                 // 0x00 (virtual slot 0x6C = po_Duplicate factory)
    char pad4[0x1c];
    unsigned long n1;                                          // 0x20 table 1 count
    void** t1;                                                 // 0x24 table 1 (TXT_tt_TextLang_*)
    void** t2;                                                 // 0x28 table 2 (TXT_tt_DialogDescriptor_*)
    unsigned long n2;                                          // 0x2C table 2 count

    static void OpenModule();
    static void CreateDialogContext(TXT*, unsigned long*, unsigned long);
    static long pt_IDToTextID(unsigned long, TXT_tt_TextLang_*);
    static long pt_IDToTextIDSpec(unsigned long, TXT_tt_TextLang_*);
    static void GlobalSetDialogItem(TXT_tt_DialogItem_*);
    static void AfterLoadingTxd(TXT_tt_DialogDescriptor_* d);
    TXT* po_Duplicate(OBJ* obj, unsigned long flags, MDF* mdf);
    void UpdateItemPointerTable();
    void* ItemGetPointer(unsigned long id);
    void AfterLoading();
    long Load(OBJ* obj, unsigned long lang, void** pp);
    static TXL_Rec_* p_Callback_LoadTxl(LOA_tt_Ref*);
    static TXT* p_Callback_LoadTXT(LOA_tt_Ref*);
    static TXG_Rec_* p_Callback_LoadTxg(LOA_tt_Ref*);
    static TXT_tt_DialogDescriptor_* p_Callback_LoadTxd(LOA_tt_Ref*);
    static TXT* spo_GetNewTXTInstance(OBJ*, MDF*);
    long TXT_LoadLangData(unsigned long lang);
    void TXT_LoadLangData2(unsigned long lang);
    void TXT_AfterLoadingLangData();
    static void TXD_AfterLoadingLangData(TXT_tt_DialogDescriptor_* d);
    static void TXG_AfterLoadingLangData(TXT_tt_TextLang_* g, unsigned long);
    static long TXG_LoadLangData(TXT_tt_TextLang_* g, unsigned long id);
    static void TXG_LoadLangData2(TXT_tt_TextLang_* g, unsigned long id);
    static void TXL_LoadLangData2(TXT_tt_Text_* t);
};

void TXT::OpenModule() {
    lbl_8054DE50 = 0;
    lbl_8054DE54 = 0;
    lbl_8054DE58 = 0;
    fn_800258C0(&lbl_804B297C[0], 4, 10, 0);
    fn_800258C0(&lbl_804B2954[0], 12, 10, 0);
    TXT::CreateDialogContext(0, 0, 0);
}

extern "C" void fn_800FEC14() {
    fn_800FC818(lbl_8054DBB8);
}


// virtual factory used by po_Duplicate (the object's own class creates the new instance)
struct TXT_VT_ {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
    virtual TXT* NewInstance(OBJ* obj, MDF* mdf);                // slot 25 (vtable +0x6C)
};
TXT* TXT::po_Duplicate(OBJ* obj, unsigned long flags, MDF* mdf) {
    unsigned long i;
    TXT* dup = ((TXT_VT_*)this)->NewInstance(obj, mdf);
    fn_8012107C(this, obj, dup, flags);
    dup->n1 = this->n1;
    {
        unsigned long a0, a4;
        a4 = lbl_8054D170;
        a0 = lbl_8054D174;
        lbl_8054D170 = a4;
        lbl_8054D174 = a0;
    }
    dup->t1 = (void**)fn_8001CBD8(&lbl_804A807C[0], this->n1 * 4);
    for (i = 0; i < this->n1; i++) {
        if (this->t1[i]) {
            LOA_AddRefToAddress(this->t1[i], 1);
            dup->t1[i] = this->t1[i];
        }
    }
    dup->n2 = this->n2;
    dup->t2 = (void**)fn_8001CBD8(&lbl_804A807C[0], this->n2 * 4);
    for (i = 0; i < this->n2; i++) {
        if (this->t2[i]) {
            LOA_AddRefToAddress(this->t2[i], 1);
            dup->t2[i] = this->t2[i];
        }
    }
    dup->UpdateItemPointerTable();
    return dup;
}

long TXT::Load(OBJ* obj, unsigned long lang, void** pp) {
    fn_800312A4(lang, pp, (void (*)(LOA_tt_Ref*))&TXT::p_Callback_LoadTXT, obj, 0);
    return 1;
}

long TXT::TXT_LoadLangData(unsigned long lang) {
    long ret = 0;
    for (unsigned long i = 0; i < this->n1; i++) {
        if (this->t1[i]) {
            if (TXT::TXG_LoadLangData((TXT_tt_TextLang_*)this->t1[i], lang)) ret = 1;
        }
    }
    for (unsigned long i = 0; i < this->n2; i++) {
        if (this->t2[i]) {
            for (unsigned long j = 0; j < ((TXT_tt_DialogDescriptor_*)this->t2[i])->cnt; j++) {
                if (((TXT_tt_DialogDescriptor_*)this->t2[i])->list[j]) {
                    if (TXT::TXG_LoadLangData((TXT_tt_TextLang_*)((TXT_tt_DialogDescriptor_*)this->t2[i])->list[j], lang)) ret = 1;
                }
            }
        }
    }
    return ret;
}

void TXT::TXT_LoadLangData2(unsigned long lang) {
    for (unsigned long i = 0; i < this->n1; i++) {
        if (this->t1[i]) TXT::TXG_LoadLangData2((TXT_tt_TextLang_*)this->t1[i], lang);
    }
    for (unsigned long i = 0; i < this->n2; i++) {
        if (this->t2[i]) {
            for (unsigned long j = 0; j < ((TXT_tt_DialogDescriptor_*)this->t2[i])->cnt; j++) {
                if (((TXT_tt_DialogDescriptor_*)this->t2[i])->list[j])
                    TXT::TXG_LoadLangData2((TXT_tt_TextLang_*)((TXT_tt_DialogDescriptor_*)this->t2[i])->list[j], lang);
            }
        }
    }
}

void TXT::TXT_AfterLoadingLangData() {
    for (unsigned long i = 0; i < this->n1; i++) {
        TXT::TXG_AfterLoadingLangData((TXT_tt_TextLang_*)this->t1[i], 0);
    }
    for (unsigned long i = 0; i < this->n2; i++) {
        TXT::TXD_AfterLoadingLangData((TXT_tt_DialogDescriptor_*)this->t2[i]);
    }
}

void TXT::TXD_AfterLoadingLangData(TXT_tt_DialogDescriptor_* d) {
    if (d) {
        for (unsigned long j = 0; j < d->cnt; j++) {
            TXT::TXG_AfterLoadingLangData((TXT_tt_TextLang_*)d->list[j], 0);
        }
    }
}

// frees the entry table (+0x10) and clears it with its count (+0x14)
void TXT::TXG_AfterLoadingLangData(TXT_tt_TextLang_* g, unsigned long) {
    if (g && g->ent) {
        fn_800403C4(&lbl_804A807C[0], g->ent);
        g->ent = 0;
        g->n = 0;
    }
}

long TXT::TXG_LoadLangData(TXT_tt_TextLang_* g, unsigned long id) {
    if (id >= 0x20) return 0;
    if (!g->ent) return 0;
    for (unsigned long i = 0; i < g->n; i++) {
        TXT_Ent* e = &g->ent[i];
        if (e->ref && !(e->flags & 0x10000000) && e->id == id) {
            g->pending = g->pending + 1;
            fn_800312A4((unsigned long)g->ent[i].ref, (void**)&g->ptr1c, (void (*)(LOA_tt_Ref*))&TXT::p_Callback_LoadTxl, 0, 0);
            return 1;
        }
    }
    return 0;
}

void TXT::TXG_LoadLangData2(TXT_tt_TextLang_* g, unsigned long id) {
    if (id >= 0x20) return;
    if (!g->ent) return;
    for (unsigned long i = 0; i < g->n; i++) {
        TXT_Ent* e = &g->ent[i];
        if (e->ref && !(e->flags & 0x10000000) && e->id == id) {
            TXT::TXL_LoadLangData2((TXT_tt_Text_*)g->ptr1c);
            return;
        }
    }
}

// key validity test: an inline helper taking the key by const reference (reloads the key for the call)
struct TXL_E_ { unsigned long a, b, key; char p[0x10]; };
inline __attribute__((always_inline)) long TXL_KeyValid_(const unsigned long& k) { long ok = 0; if (k != 0 && k != 0xFFFFFFFF) ok = 1; return ok; }
void TXT::TXL_LoadLangData2(TXT_tt_Text_* t) {
    if (t) {
        for (unsigned long i = 0; i < t->n; i++) {
            TXL_E_* e = &((TXL_E_*)t->ent)[i];
            if (TXL_KeyValid_(e->key)) fn_801BD388(e->key);
        }
    }
}

extern "C" void fn_800FED64(TXT_Key* k, unsigned long* outId, unsigned long* outRec) {
    *outId = 0;
    *outRec = 0;
    if (k->key) {
        unsigned long* p = (unsigned long*)LOA_pt_KeySearchAddress(k->key, 0);
        if (p) {
            unsigned long g = *p;
            *outRec = g;
            *outId = TXT::pt_IDToTextID(k->id, (TXT_tt_TextLang_*)g);
        }
    }
}

struct TXT_ItemP_ {                                          // item fields used by AfterLoading (0xA0 stride)
    char p0[4];
    unsigned long flags;                                     // 0x04 (0x8 = already resolved)
    char p8[0x24];
    void** a2c;                                              // 0x2C array, count byte 0x9B
    void** a30;                                              // 0x30 array, count byte 0x99
    void** a34;                                              // 0x34 array, count byte 0x9A
    void** a38;                                              // 0x38 array, count byte 0x9C
    void** p3c;                                              // 0x3C single pointer slot
    char p40[0x59];
    unsigned char n99, n9a, n9b, n9c;                        // 0x99..0x9C
};
// the target re-reads t2[i] and d->items after every call: array-indexing macros (k, j, i declared in that order)
#define AD_(i_) ((TXT_tt_DialogDescriptor_*)this->t2[i_])
#define AI_(i_, j_) (((TXT_ItemP_*)AD_(i_)->items)[j_])
void TXT::AfterLoading() {
    unsigned long k, j, i;
    this->UpdateItemPointerTable();
    for (i = 0; i < this->n2; i++) {
        if (AD_(i)) {
            for (j = 0; j < AD_(i)->nItems; j++) {
                if (!(AI_(i, j).flags & 8)) {
                    for (k = 0; k < AI_(i, j).n99; k++) AI_(i, j).a30[k] = this->ItemGetPointer((unsigned long)AI_(i, j).a30[k]);
                    for (k = 0; k < AI_(i, j).n9a; k++) AI_(i, j).a34[k] = this->ItemGetPointer((unsigned long)AI_(i, j).a34[k]);
                    for (k = 0; k < AI_(i, j).n9b; k++) AI_(i, j).a2c[k] = this->ItemGetPointer((unsigned long)AI_(i, j).a2c[k]);
                    for (k = 0; k < AI_(i, j).n9c; k++) AI_(i, j).a38[k] = this->ItemGetPointer((unsigned long)AI_(i, j).a38[k]);
                    if (AI_(i, j).p3c) *AI_(i, j).p3c = this->ItemGetPointer((unsigned long)*AI_(i, j).p3c);
                    AI_(i, j).flags |= 8;
                }
            }
            TXT::AfterLoadingTxd(AD_(i));
        }
    }
    void* o;
    if (*(unsigned long*)((char*)this + 0x04) & 0x40) o = *(void**)((char*)this + 0x18);
    else o = *(void**)((char*)*(void**)((char*)this + 0x18) + 0x80);
    if (o) {
        void* sp8 = this;
        fn_80025230((char*)o + 0x2C, &sp8);
    }
}

// d->items[i] is re-read after every call (the target reloads the field each time); array indexing (not a byte
// offset) and the `else return` (dead branch pair in the target) are what make this match
#define IT_(d_, i_) (((TXT_tt_DialogItem_*)(d_)->items)[i_])
void TXT::AfterLoadingTxd(TXT_tt_DialogDescriptor_* d) {
    unsigned long i;
    unsigned long n = 0;                                       // entries written to d->out
    if (d->flags & 0x10000) {
        d->flags = d->flags & ~0x10000u;
    } else {
        return;
    }
    if (!d->out) d->out = (void**)fn_8001CBD8(&lbl_804A807C[0], d->nAlloc * 4);
    for (i = 0; i < d->nItems; i++) {
        if (!(IT_(d, i).flags & 0x100) && IT_(d, i).trig8c) {
            SCR::ResolveTrigger((SCR_tt_Trigger_*)IT_(d, i).trig8c, 0, 0);
            IT_(d, i).flags |= 0x100;
            if (((SCR_tt_Trigger_*)IT_(d, i).trig8c)->rc == 0) {
                fn_800403C4(&lbl_804A807C[0], IT_(d, i).trig8c);
                IT_(d, i).trig8c = 0;
            }
        }
        if (!(IT_(d, i).flags & 0x200) && IT_(d, i).trig90) {
            SCR::ResolveTrigger((SCR_tt_Trigger_*)IT_(d, i).trig90, 0, 0);
            IT_(d, i).flags |= 0x200;
            if (((SCR_tt_Trigger_*)IT_(d, i).trig90)->rc == 0) {
                fn_800403C4(&lbl_804A807C[0], IT_(d, i).trig90);
                IT_(d, i).trig90 = 0;
            }
        }
        if (IT_(d, i).flags & 1) TXT::GlobalSetDialogItem(&IT_(d, i));
        if (d->out && !(IT_(d, i).flags & 0x2000)) {
            d->out[n++] = &IT_(d, i);
        }
    }
}

// fn_801008FC: registers the 46 text-module callbacks (12-byte entries: fn, id, size) with lbl_804B2904.
struct TXD_RegEnt_ { void* fn; unsigned long id; unsigned long size; };
struct TXD_RegSrc_ { char p0[0xa]; unsigned short base; };      // arg0 + 0x0A: id base
extern char lbl_804B2904[];
extern "C" void fn_80025B18(void* tab, unsigned long id, void* ent);
extern "C" char* fn_801012E0(char* pc);
extern "C" void fn_801008FC(void* arg0) {
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&TYPE_text;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x10000;
        e.id = id;
        e.size = 0x10;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&TYPE_dialog;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x20000;
        e.id = id;
        e.size = 0x10;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80102718;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x640000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80102778;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x650000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80102800;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x660000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80102844;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x670000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80102878;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x680000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101DDC;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x6A0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101C38;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x6B0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101CC8;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x6C0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_801025A0;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x6D0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101C78;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x6E0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101E20;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x6F0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101AFC;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x700000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101710;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x710000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_801017AC;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x720000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_801018E4;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x730000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101A1C;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x740000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101584;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x750000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_801015C0;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x760000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_801015FC;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x770000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_801016D0;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x780000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101674;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x790000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101638;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x7A0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80102610;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x7B0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_801012E0;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x820000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_8010141C;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x830000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_801013E4;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x840000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101540;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x850000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101B7C;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x960000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101BF8;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x970000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101F18;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x980000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80101FE8;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x990000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_801023FC;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x9A0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_801020D0;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x9B0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_801021E0;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x9C0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80102260;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0x9D0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_801026B0;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0xA00000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80102924;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0xC80000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_801029D8;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0xC90000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80102A70;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0xCA0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80102B08;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0xCB0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80102BA0;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0xCC0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80102C70;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0xCD0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_801027C4;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0xCE0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
    {
        TXD_RegEnt_ e;
        memset(&e, 0, 0xc);
        e.fn = (void*)&fn_80102CFC;
        unsigned long id = ((TXD_RegSrc_*)arg0)->base + 0xCF0000;
        e.id = id;
        fn_80025B18(lbl_804B2904, id, &e);
    }
}

extern "C" long fn_8010128C(TXT_Key* k) {
    unsigned long* p = (unsigned long*)LOA_pt_KeySearchAddress(k->key, 0);
    if (p == 0) return 0;
    else return TXT::pt_IDToTextIDSpec(k->id, (TXT_tt_TextLang_*)*p);   // the explicit else gives the target layout
}

struct UNI_ { char pad0[0xc]; char* p0c; };
struct CTX_ { char pad0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };

extern "C" char* fn_801012E0(char* pc) {
    char* s_ = (char*)lbl_8054DDF0 + 0x20000;
    unsigned long v_ = *(unsigned long*)(s_ + 0x380c);
    if (v_ & 1) {
        if (v_ & 0x10000) {
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));
        } else {
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));
        }
    }
    char* rec = (char*)((CTX_*)lbl_8054DDF0)->cur;
    ((CTX_*)lbl_8054DDF0)->cur = ((CTX_*)lbl_8054DDF0)->next;
    fn_8007E434(*(long*)(rec + 0x20));
    return pc + 4;
}

extern void* lbl_8054DD80;
extern "C" unsigned long fn_8003101C(void* universe, void* ref, unsigned long* out, unsigned long a, unsigned long b, long c);
extern "C" unsigned long fn_801216E8(TXT* inst, unsigned long h, unsigned long x);
extern "C" unsigned long fn_8002CCDC(unsigned long* h, long a, long b, long c);
extern "C" void fn_801217E8(TXT* inst, unsigned long x);
extern "C" void* memset(void* p, int c, unsigned long n);

struct TXT_VD_ { virtual void Destroy(long del); };              // slot 0 (vtable +0x08): destructor
struct TXT_Rec12_ { unsigned long key; unsigned long w4; unsigned long w8; };
TXT* TXT::p_Callback_LoadTXT(LOA_tt_Ref* ref) {
    unsigned long* rf = (unsigned long*)ref;
    unsigned long tmp;
    unsigned long c1, c2, i, j;
    TXT_Rec12_* buf;
    TXT_Rec12_* bp;
    unsigned long h = fn_8003101C(lbl_8054DD80, ref, &tmp, 0, 0, -1);
    if (!h) return 0;
    TXT* inst = TXT::spo_GetNewTXTInstance((OBJ*)rf[2], 0);
    h = fn_801216E8(inst, h, rf[1]);
    if (!h) {
        if (inst) ((TXT_VD_*)inst)->Destroy(1);
        return 0;
    }
    if (*(unsigned short*)((char*)inst + 8) == 0) fn_8002CCDC(&h, 2, 0, 0);
    c1 = fn_8002CCDC(&h, 2, 0, 0);
    c2 = fn_8002CCDC(&h, 2, 0, 0);
    fn_801217E8(inst, rf[1]);
    inst->n1 = 0;
    inst->n2 = 0;
    inst->t1 = 0;
    inst->t2 = 0;
    buf = (TXT_Rec12_*)fn_8003101C(lbl_8054DD80, ref, &tmp, 1, 0, -1);
    if (!buf) return inst;
    inst->t1 = (void**)fn_8001CBD8(&lbl_804A807C[0], c1 * 4);
    memset(inst->t1, 0, c1 * 4);
    inst->t2 = (void**)fn_8001CBD8(&lbl_804A807C[0], c2 * 4);
    memset(inst->t2, 0, c2 * 4);
    for (i = 0; i < c1; i++) {
        fn_800312A4(buf[i].key, &inst->t1[i], (void (*)(LOA_tt_Ref*))&TXT::p_Callback_LoadTxg, 0, 0);
        inst->n1 = inst->n1 + 1;
    }
    bp = &buf[c1];
    for (j = 0; j < c2; j++) {
        fn_800312A4(bp[j].key, &inst->t2[j], (void (*)(LOA_tt_Ref*))&TXT::p_Callback_LoadTxd, 0, 0);
        inst->n2 = inst->n2 + 1;
    }
    return inst;
}

// p_Callback_LoadTxl: list of 0x1C-byte items (fields read in stream order), stored per record.
TXL_Rec_* TXT::p_Callback_LoadTxl(LOA_tt_Ref* ref) {
    unsigned long spC;
    unsigned long sp8 = fn_8003101C(lbl_8054DD80, ref, &spC, 0, 0, -1);
    if (sp8 == 0) return 0;
    unsigned long i;
    unsigned long ver = fn_8002CCDC(&sp8, 2, 0, 0);
    TXL_Rec_* rec = (TXL_Rec_*)fn_8001CBD8(&lbl_804A807C[0], 0x10);
    memset(rec, 0, 0x10);
    rec->count = fn_8002CCDC(&sp8, 2, 0, 0);
    if (rec->count != 0) {
        rec->items = (TXL_Item_*)fn_8001CBD8(&lbl_804A807C[0], rec->count * 0x1c);
        for (i = 0; i < rec->count; i++) {
            rec->items[i].a = fn_8002CCDC(&sp8, 2, 0, 0);
            rec->items[i].b = fn_8002CCDC(&sp8, 2, 0, 0);
            if (ver > 1) rec->items[i].f14 = fn_8002CE54(&sp8, 2, 0);
            else rec->items[i].f14 = 0.0f;
            if (ver > 2) rec->items[i].p18 = (void*)fn_8002CCDC(&sp8, 2, 0, 0);
            else rec->items[i].p18 = (void*)2;
            unsigned long v4 = fn_8002CCDC(&sp8, 2, 0, 0);
            if (v4 == 0xFFFFFFFF) rec->items[i].p8 = (void*)-1;
            else fn_800312A4(v4, (void**)&rec->items[i].p8, fn_801E9864, rec->items[i].p18, 0);
            unsigned long v5 = fn_8002CCDC(&sp8, 2, 0, 0);
            fn_800312A4(v5, (void**)&rec->items[i].pC, (void (*)(LOA_tt_Ref*))&EVE::p_Callback_LoadTrl, 0, 0);
            unsigned long v6 = fn_8002CCDC(&sp8, 2, 0, 0);
            fn_800312A4(v6, (void**)&rec->items[i].p10, (void (*)(LOA_tt_Ref*))&EVE::p_Callback_LoadTrl, 0, 0);
            fn_8002DD9C(0, &sp8, 3, 0);
            fn_8002DD9C(0, &sp8, 3, 0);
        }
    }
    rec->count2 = fn_8002CCDC(&sp8, 2, 0, 0);
    if (rec->count2 != 0) {
        rec->p8 = (unsigned short*)fn_8001CBD8(&lbl_804A807C[0], rec->count2 * 2);
        if (ver > 3) {
            fn_8002D8E4(rec->p8, &sp8, rec->count2, 2, 0);
        } else {
            memset_generic(rec->p8, 0, rec->count2 * 2);
            char* buf = (char*)fn_8001CBD8(&lbl_804A807C[0], rec->count2);
            fn_8002D720(buf, &sp8, rec->count2, 2, 0);
            for (i = 0; i < rec->count2; i++) {
                rec->p8[i] = (signed char)buf[i];
            }
            fn_800403C4(&lbl_804A807C[0], buf);
        }
    }
    return rec;
}

// p_Callback_LoadTxg: record of 0x20 bytes with a table of 0x10-byte entries.
TXG_Rec_* TXT::p_Callback_LoadTxg(LOA_tt_Ref* ref) {
    unsigned long spC;
    unsigned long sp8 = fn_8003101C(lbl_8054DD80, ref, &spC, 0, 0, -1);
    if (sp8 == 0) return 0;
    TXG_Rec_* rec = (TXG_Rec_*)fn_8001CBD8(&lbl_804A807C[0], 0x20);
    memset(rec, 0, 0x20);
    unsigned long ver = fn_8002CCDC(&sp8, 2, 0, 0);
    rec->w0 = *(unsigned long*)((char*)ref + 4);
    rec->n = fn_8002CCDC(&sp8, 2, 0, 0);
    rec->sC = fn_8002CC1C(&sp8, 2, 0);
    rec->sE = fn_8002CC1C(&sp8, 2, 0);
    if (rec->n != 0) {
        rec->ents = (TXG_Ent_*)fn_8001CBD8(&lbl_804A807C[0], rec->n * 0x10);
        memset(rec->ents, 0, rec->n * 0x10);
        TXG_Ent_* e = rec->ents;
        for (unsigned long i = 0; i < rec->n; i++, e++) {
            e->a = fn_8002CCDC(&sp8, 2, 0, 0);
            e->b = fn_8002CCDC(&sp8, 2, 0, 0);
            e->c = fn_8002CCDC(&sp8, 2, 0, 0);
            e->c0 = fn_8002C964(&sp8, 2, 0);
            e->c1 = fn_8002C964(&sp8, 2, 0);
            e->c2 = fn_8002C964(&sp8, 2, 0);
            e->c3 = fn_8002C964(&sp8, 2, 0);
            if (ver < 2 && e->c0 == 0) e->c0 = 3;
            fn_8002D720(0, &sp8, 0x40, 3, 0);
            fn_8002DD9C(0, &sp8, 3, 0);
            fn_8002DD9C(0, &sp8, 3, 0);
            fn_8002DD9C(0, &sp8, 3, 0);
            fn_8002DD9C(0, &sp8, 3, 0);
            for (unsigned long k = 0; k < 0x14; k++) {
                spC = 0;
                fn_8002DD9C(0, &sp8, 3, 0);
                if (spC != 0) fn_8002D720(0, &sp8, spC, 3, 0);
            }
            if (ver >= 3) {
                fn_8002DD9C(0, &sp8, 3, 0);
                fn_8002DD9C(0, &sp8, 3, 0);
                fn_8002D720(0, &sp8, 0x40, 3, 0);
            }
            if (ver >= 4) fn_8002DD9C(0, &sp8, 1, 0);
            if (ver >= 5) fn_8002DD9C(0, &sp8, 1, 0);
        }
    }
    rec->h10 = fn_8003101C(lbl_8054DD80, ref, &rec->out14, 1, 1, -1);
    return rec;
}

// p_Callback_LoadTxd: dialog descriptor with 0xA0-byte items (layout in TXD_Item_).
struct TXD_Item_ {
    unsigned long w0;                                          // 0x00
    unsigned long flags;                                       // 0x04
    float f8;                                                  // 0x08
    unsigned long pr[8];                                       // 0x0C..0x2B: pair j = pr[2j] (0x0C+8j), pr[2j+1] (0x10+8j)
    void** a2c;                                                // 0x2C (count byte 0x9B)
    void** a30;                                                // 0x30 (count byte 0x99)
    void** a34;                                                // 0x34 (count byte 0x9A)
    void** a38;                                                // 0x38 (count byte 0x9C)
    void** p3c;                                                // 0x3C
    unsigned long w40, w44;                                    // 0x40, 0x44
    unsigned long u48[8];                                      // 0x48..0x67
    unsigned long u68[8];                                      // 0x68..0x87
    unsigned long w88;                                         // 0x88
    void* p8c;                                                 // 0x8C trigger
    void* p90;                                                 // 0x90 trigger
    short s94, s96;                                            // 0x94, 0x96
    unsigned char b98, b99, b9a, b9b, b9c;                     // 0x98..0x9C
    char pad9d[3];
};
#define TXD_IX_(d_, i_) (&((TXD_Item_*)(d_)->items)[i_])
TXT_tt_DialogDescriptor_* TXT::p_Callback_LoadTxd(LOA_tt_Ref* ref) {
    unsigned long spC;
    unsigned long i, j, k;
    unsigned long sp8 = fn_8003101C(lbl_8054DD80, ref, &spC, 0, 0, -1);
    if (sp8 == 0) return 0;
    unsigned long ver = fn_8002CCDC(&sp8, 2, 0, 0);
    TXT_tt_DialogDescriptor_* d = (TXT_tt_DialogDescriptor_*)fn_8001CBD8(&lbl_804A807C[0], 0x20);
    memset(d, 0, 0x20);
    d->w1c = *(unsigned long*)((char*)ref + 4);
    d->nItems = fn_8002CCDC(&sp8, 2, 0, 0);
    d->cnt = fn_8002CCDC(&sp8, 2, 0, 0);
    d->items = (char*)fn_8001CBD8(&lbl_804A807C[0], d->nItems * 0xa0);
    memset(d->items, 0, d->nItems * 0xa0);
    d->list = (void**)fn_8001CBD8(&lbl_804A807C[0], d->cnt * 4);
    memset(d->list, 0, d->cnt * 4);
    for (i = 0; i < d->nItems; i++) {
        TXD_IX_(d, i)->w0 = fn_8002CCDC(&sp8, 2, 0, 0);
        TXD_IX_(d, i)->flags = fn_8002CCDC(&sp8, 2, 0, 0);
        if (ver < 7) TXD_IX_(d, i)->flags |= 0x80000;
        TXD_IX_(d, i)->b98 = fn_8002C964(&sp8, 2, 0);
        TXD_IX_(d, i)->b99 = fn_8002C964(&sp8, 2, 0);
        TXD_IX_(d, i)->b9a = fn_8002C964(&sp8, 2, 0);
        TXD_IX_(d, i)->b9b = fn_8002C964(&sp8, 2, 0);
        if (ver >= 6) TXD_IX_(d, i)->b9c = fn_8002C964(&sp8, 2, 0);
        TXD_IX_(d, i)->f8 = fn_8002CE54(&sp8, 2, 0);
        TXD_IX_(d, i)->flags &= ~0x8u;
        TXD_IX_(d, i)->flags &= ~0x200u;
        TXD_IX_(d, i)->flags &= ~0x100u;
        for (j = 0; j < 4; j++) {
            TXD_IX_(d, i)->pr[2 * j + 1] = fn_8002CCDC(&sp8, 2, 0, 0);
            TXD_IX_(d, i)->pr[2 * j] = fn_8002CCDC(&sp8, 2, 0, 0);
        }
        if (TXD_IX_(d, i)->b99) TXD_IX_(d, i)->a30 = (void**)fn_8001CBD8(&lbl_804A807C[0], TXD_IX_(d, i)->b99 * 4);
        if (TXD_IX_(d, i)->b9a) TXD_IX_(d, i)->a34 = (void**)fn_8001CBD8(&lbl_804A807C[0], TXD_IX_(d, i)->b9a * 4);
        if (TXD_IX_(d, i)->b9b) TXD_IX_(d, i)->a2c = (void**)fn_8001CBD8(&lbl_804A807C[0], TXD_IX_(d, i)->b9b * 4);
        for (k = 0; k < TXD_IX_(d, i)->b99; k++) TXD_IX_(d, i)->a30[k] = (void*)fn_8002CCDC(&sp8, 2, 0, 0);
        for (k = 0; k < TXD_IX_(d, i)->b9a; k++) TXD_IX_(d, i)->a34[k] = (void*)fn_8002CCDC(&sp8, 2, 0, 0);
        for (k = 0; k < TXD_IX_(d, i)->b9b; k++) TXD_IX_(d, i)->a2c[k] = (void*)fn_8002CCDC(&sp8, 2, 0, 0);
        if (ver >= 6) {
            if (TXD_IX_(d, i)->b9c) TXD_IX_(d, i)->a38 = (void**)fn_8001CBD8(&lbl_804A807C[0], TXD_IX_(d, i)->b9c * 4);
            for (k = 0; k < TXD_IX_(d, i)->b9c; k++) TXD_IX_(d, i)->a38[k] = (void*)fn_8002CCDC(&sp8, 2, 0, 0);
            if (TXD_IX_(d, i)->flags & 0x2000) {
                TXD_IX_(d, i)->p3c = (void**)fn_8001CBD8(&lbl_804A807C[0], 4);
                *TXD_IX_(d, i)->p3c = (void*)fn_8002CCDC(&sp8, 2, 0, 0);
            }
            if (!(TXD_IX_(d, i)->flags & 0x2000)) d->nAlloc += 1;
        }
        fn_8002D720(0, &sp8, 0x40, 3, 0);
        if (ver >= 6) {
            fn_8002DD9C(0, &sp8, 3, 0);
            fn_8002DD9C(0, &sp8, 3, 0);
        }
        TXD_IX_(d, i)->w40 = fn_8002CCDC(&sp8, 2, 0, 0);
        TXD_IX_(d, i)->w44 = fn_8002CCDC(&sp8, 2, 0, 0);
        if (ver <= 4) {
            memset_generic(TXD_IX_(d, i)->u48, -1, 0x20);
            memset_generic(TXD_IX_(d, i)->u68, -1, 0x20);
            TXD_IX_(d, i)->u48[0] = fn_8002CCDC(&sp8, 2, 0, 0);
            TXD_IX_(d, i)->u68[0] = fn_8002CCDC(&sp8, 2, 0, 0);
        } else {
            for (k = 0; k < 8; k++) TXD_IX_(d, i)->u48[k] = fn_8002CCDC(&sp8, 2, 0, 0);
            for (k = 0; k < 8; k++) TXD_IX_(d, i)->u68[k] = fn_8002CCDC(&sp8, 2, 0, 0);
        }
        TXD_IX_(d, i)->w88 = fn_8002CCDC(&sp8, 2, 0, 0);
        if ((ver - 2) <= 1) sp8 += 0x44;
        if (ver == 3) sp8 += 0x44;
        if (ver > 7) {
            unsigned char b = fn_8002C964(&sp8, 2, 0);
            if (b & 1) {
                TXD_IX_(d, i)->p8c = fn_8001CBD8(&lbl_804A807C[0], 0xe0);
                sp8 = SCR::LoadTrigger((SCR_tt_Trigger_*)TXD_IX_(d, i)->p8c, (void*)sp8);
            }
            if (b & 2) {
                TXD_IX_(d, i)->p90 = fn_8001CBD8(&lbl_804A807C[0], 0xe0);
                sp8 = SCR::LoadTrigger((SCR_tt_Trigger_*)TXD_IX_(d, i)->p90, (void*)sp8);
            }
        } else if (ver > 3) {
            TXD_IX_(d, i)->p8c = fn_8001CBD8(&lbl_804A807C[0], 0xe0);
            sp8 = SCR::LoadTrigger((SCR_tt_Trigger_*)TXD_IX_(d, i)->p8c, (void*)sp8);
            TXD_IX_(d, i)->p90 = fn_8001CBD8(&lbl_804A807C[0], 0xe0);
            sp8 = SCR::LoadTrigger((SCR_tt_Trigger_*)TXD_IX_(d, i)->p90, (void*)sp8);
        } else {
            TXD_IX_(d, i)->p8c = 0;
            TXD_IX_(d, i)->p90 = 0;
        }
        TXD_IX_(d, i)->s94 = 0;
        TXD_IX_(d, i)->s96 = 0;
        if (ver > 4) {
            TXD_IX_(d, i)->s94 = fn_8002CC1C(&sp8, 2, 0);
            TXD_IX_(d, i)->s96 = fn_8002CC1C(&sp8, 2, 0);
        }
    }
    if ((ver - 2) <= 1) fn_8002CCDC(&sp8, 2, 0, 0);
    for (k = 0; k < d->cnt; k++) {
        unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
        if (v == 0) {
            d->list[k] = 0;
        } else {
            fn_800312A4(v, &d->list[k], (void (*)(LOA_tt_Ref*))&TXT::p_Callback_LoadTxg, 0, 0);
        }
    }
    d->flags |= 0x10000;
    return d;
}
