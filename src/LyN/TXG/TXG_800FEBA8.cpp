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
extern unsigned long lbl_8054D170;
extern unsigned long lbl_8054D174;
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


// NONMATCHING: 94.0% register allocation of this/obj/dup differs; logic verified
TXT* TXT::po_Duplicate(OBJ* obj, unsigned long flags, MDF* mdf) {
    TXT* dup = (TXT*)((TXT* (*)(void*, void*, void*))(this->vt[0x6c / 4]))(this, obj, mdf);
    fn_8012107C(this, obj, dup, flags);
    dup->n1 = this->n1;
    {
        unsigned long a4 = lbl_8054D170;
        unsigned long a0 = lbl_8054D174;
        lbl_8054D170 = a4;
        lbl_8054D174 = a0;
    }
    dup->t1 = (void**)fn_8001CBD8(&lbl_804A807C[0], this->n1 * 4);
    unsigned long off = 0;
    for (unsigned long i = 0; i < this->n1; i++, off += 4) {
        if (*(void**)((char*)this->t1 + off)) {
            LOA_AddRefToAddress(*(void**)((char*)this->t1 + off), 1);
            *(void**)((char*)dup->t1 + off) = *(void**)((char*)this->t1 + off);
        }
    }
    dup->n2 = this->n2;
    dup->t2 = (void**)fn_8001CBD8(&lbl_804A807C[0], this->n2 * 4);
    off = 0;
    for (unsigned long i = 0; i < this->n2; i++, off += 4) {
        if (*(void**)((char*)this->t2 + off)) {
            LOA_AddRefToAddress(*(void**)((char*)this->t2 + off), 1);
            *(void**)((char*)dup->t2 + off) = *(void**)((char*)this->t2 + off);
        }
    }
    dup->UpdateItemPointerTable();
    return dup;
}

long TXT::Load(OBJ* obj, unsigned long lang, void** pp) {
    fn_800312A4(lang, pp, (void (*)(LOA_tt_Ref*))&TXT::p_Callback_LoadTXT, obj, 0);
    return 1;
}

// NONMATCHING: 93.2% register allocation differs in the nested loops
long TXT::TXT_LoadLangData(unsigned long lang) {
    long ret = 0;
    unsigned long off = 0;
    for (unsigned long i = 0; i < this->n1; i++, off += 4) {
        if (*(void**)((char*)this->t1 + off)) {
            if (TXT::TXG_LoadLangData((TXT_tt_TextLang_*)*(void**)((char*)this->t1 + off), lang)) ret = 1;
        }
    }
    off = 0;
    for (unsigned long i = 0; i < this->n2; i++, off += 4) {
        TXT_tt_DialogDescriptor_* x = *(TXT_tt_DialogDescriptor_**)((char*)this->t2 + off);
        if (x) {
            for (unsigned long j = 0; j < x->cnt; j++) {
                if (x->list[j]) {
                    if (TXT::TXG_LoadLangData((TXT_tt_TextLang_*)x->list[j], lang)) ret = 1;
                }
            }
        }
    }
    return ret;
}

// NONMATCHING: 93.4% register allocation differs in the nested loops
void TXT::TXT_LoadLangData2(unsigned long lang) {
    unsigned long off = 0;
    for (unsigned long i = 0; i < this->n1; i++, off += 4) {
        if (*(void**)((char*)this->t1 + off)) {
            TXT::TXG_LoadLangData2((TXT_tt_TextLang_*)*(void**)((char*)this->t1 + off), lang);
        }
    }
    off = 0;
    for (unsigned long i = 0; i < this->n2; i++, off += 4) {
        TXT_tt_DialogDescriptor_* x = *(TXT_tt_DialogDescriptor_**)((char*)this->t2 + off);
        if (x) {
            for (unsigned long j = 0; j < x->cnt; j++) {
                if (x->list[j]) TXT::TXG_LoadLangData2((TXT_tt_TextLang_*)x->list[j], lang);
            }
        }
    }
}

// NONMATCHING: 99.4% register allocation of the two loops differs
void TXT::TXT_AfterLoadingLangData() {
    unsigned long off = 0;
    for (unsigned long i = 0; i < this->n1; i++, off += 4) {
        TXT::TXG_AfterLoadingLangData(*(TXT_tt_TextLang_**)((char*)this->t1 + off), 0);
    }
    off = 0;
    for (unsigned long i = 0; i < this->n2; i++, off += 4) {
        TXT::TXD_AfterLoadingLangData(*(TXT_tt_DialogDescriptor_**)((char*)this->t2 + off));
    }
}

void TXT::TXD_AfterLoadingLangData(TXT_tt_DialogDescriptor_* d) {
    if (d) {
        for (unsigned long j = 0; j < d->cnt; j++) {
            TXT::TXG_AfterLoadingLangData((TXT_tt_TextLang_*)d->list[j], 0);
        }
    }
}

// NONMATCHING: 99.9% one register/schedule difference in the free branch
void TXT::TXG_AfterLoadingLangData(TXT_tt_TextLang_* g, unsigned long) {
    if (g && g->ptr1c) {
        fn_800403C4(&lbl_804A807C[0], g->ptr1c);
        g->ptr1c = 0;
        g->pending = 0;
    }
}

// NONMATCHING: 99.3% register allocation of the scan loop differs
long TXT::TXG_LoadLangData(TXT_tt_TextLang_* g, unsigned long id) {
    if (id >= 0x20) return 0;
    if (!g->ent) return 0;
    unsigned long off = 0;
    for (unsigned long i = 0; i < g->n; i++, off += 12) {
        TXT_Ent* e = (TXT_Ent*)((char*)g->ent + off);
        if (e->ref && !(e->flags & 0x10000000) && e->id == id) {
            g->pending = g->pending + 1;
            fn_800312A4((unsigned long)((TXT_Ent*)((char*)g->ent + off))->ref, (void**)&g->ptr1c, (void (*)(LOA_tt_Ref*))&TXT::p_Callback_LoadTxl, 0, 0);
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

// NONMATCHING: 95.9% flag/value register swap in the loop
void TXT::TXL_LoadLangData2(TXT_tt_Text_* t) {
    if (t) {
        for (unsigned long i = 0; i < t->n; i++) {
            char* e = (char*)t->ent + i * 0x1c;
            long ok;
            unsigned long v;
            ok = 0;
            v = *(unsigned long*)(e + 8);
            if (v != 0 && v != 0xFFFFFFFF) ok = 1;
            if (ok) fn_801BD388(*(unsigned long*)(e + 8));
        }
    }
}

// NONMATCHING: 92.2% one extra instruction in the output store order
extern "C" void fn_800FED64(TXT_Key* k, unsigned long* outId, unsigned long* outRec) {
    *outId = 0;
    *outRec = 0;
    if (k->key) {
        unsigned long* p = (unsigned long*)LOA_pt_KeySearchAddress(k->key, 0);
        if (p) {
            *outRec = *p;
            *outId = TXT::pt_IDToTextID(k->id, (TXT_tt_TextLang_*)*p);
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
// the target re-reads t2[i] and d->items after every call: keep these as macros
#define AL_D_(off4_) ((TXT_tt_DialogDescriptor_*)*(void**)((char*)this->t2 + (off4_)))
#define AL_IT_(d_, off_) ((TXT_ItemP_*)((d_)->items + (off_)))

// NONMATCHING: 95.4% register allocation of the four item loops differs; logic verified
void TXT::AfterLoading() {
    this->UpdateItemPointerTable();
    unsigned long i = 0;
    unsigned long off4 = 0;
    for (; i < this->n2; i++, off4 += 4) {
        if (AL_D_(off4)) {
            unsigned long off = 0;
            for (unsigned long j = 0; j < AL_D_(off4)->nItems; j++, off += 0xa0) {
                if (!(AL_IT_(AL_D_(off4), off)->flags & 8)) {
                    for (unsigned long k = 0, k4 = 0; k < AL_IT_(AL_D_(off4), off)->n99; k++, k4 += 4) {
                        void* v = this->ItemGetPointer((unsigned long)*(void**)((char*)AL_IT_(AL_D_(off4), off)->a30 + k4));
                        *(void**)((char*)AL_IT_(AL_D_(off4), off)->a30 + k4) = v;
                    }
                    for (unsigned long k = 0, k4 = 0; k < AL_IT_(AL_D_(off4), off)->n9a; k++, k4 += 4) {
                        void* v = this->ItemGetPointer((unsigned long)*(void**)((char*)AL_IT_(AL_D_(off4), off)->a34 + k4));
                        *(void**)((char*)AL_IT_(AL_D_(off4), off)->a34 + k4) = v;
                    }
                    for (unsigned long k = 0, k4 = 0; k < AL_IT_(AL_D_(off4), off)->n9b; k++, k4 += 4) {
                        void* v = this->ItemGetPointer((unsigned long)*(void**)((char*)AL_IT_(AL_D_(off4), off)->a2c + k4));
                        *(void**)((char*)AL_IT_(AL_D_(off4), off)->a2c + k4) = v;
                    }
                    for (unsigned long k = 0, k4 = 0; k < AL_IT_(AL_D_(off4), off)->n9c; k++, k4 += 4) {
                        void* v = this->ItemGetPointer((unsigned long)*(void**)((char*)AL_IT_(AL_D_(off4), off)->a38 + k4));
                        *(void**)((char*)AL_IT_(AL_D_(off4), off)->a38 + k4) = v;
                    }
                    if (AL_IT_(AL_D_(off4), off)->p3c) {
                        void* v = this->ItemGetPointer((unsigned long)*AL_IT_(AL_D_(off4), off)->p3c);
                        *AL_IT_(AL_D_(off4), off)->p3c = v;
                    }
                    AL_IT_(AL_D_(off4), off)->flags |= 8;
                }
            }
            TXT::AfterLoadingTxd(AL_D_(off4));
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

// item address is re-derived from d->items after every call (the target reloads the field each time)
#define TXT_ITEM_(d_, off_) ((TXT_tt_DialogItem_*)((d_)->items + (off_)))
// NONMATCHING: 88.5% register allocation (frame of 6 instead of 7 saved regs) and a dead branch differ; logic verified
void TXT::AfterLoadingTxd(TXT_tt_DialogDescriptor_* d) {
    unsigned long r27 = 0;
    if (d->flags & 0x10000) {
        d->flags = d->flags & ~0x10000u;
        if (!d->out) d->out = (void**)fn_8001CBD8(&lbl_804A807C[0], d->nAlloc * 4);
        unsigned long off = 0;
        for (unsigned long i = 0; i < d->nItems; i++, off += 0xa0) {
            if (!(TXT_ITEM_(d, off)->flags & 0x100) && TXT_ITEM_(d, off)->trig8c) {
                SCR::ResolveTrigger((SCR_tt_Trigger_*)TXT_ITEM_(d, off)->trig8c, 0, 0);
                TXT_ITEM_(d, off)->flags |= 0x100;
                void* t = TXT_ITEM_(d, off)->trig8c;
                if (((SCR_tt_Trigger_*)t)->rc == 0) {
                    fn_800403C4(&lbl_804A807C[0], t);
                    TXT_ITEM_(d, off)->trig8c = 0;
                }
            }
            if (!(TXT_ITEM_(d, off)->flags & 0x200) && TXT_ITEM_(d, off)->trig90) {
                SCR::ResolveTrigger((SCR_tt_Trigger_*)TXT_ITEM_(d, off)->trig90, 0, 0);
                TXT_ITEM_(d, off)->flags |= 0x200;
                void* t = TXT_ITEM_(d, off)->trig90;
                if (((SCR_tt_Trigger_*)t)->rc == 0) {
                    fn_800403C4(&lbl_804A807C[0], t);
                    TXT_ITEM_(d, off)->trig90 = 0;
                }
            }
            if (TXT_ITEM_(d, off)->flags & 1) TXT::GlobalSetDialogItem(TXT_ITEM_(d, off));
            if (d->out && !(TXT_ITEM_(d, off)->flags & 0x2000)) {
                d->out[r27] = TXT_ITEM_(d, off);
                r27++;
            }
        }
    }
}

// NONMATCHING: 85.2% branch layout of the key lookup differs (zero path placed first in the target)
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
    long r = 0;
    if (p) r = TXT::pt_IDToTextIDSpec(k->id, (TXT_tt_TextLang_*)*p);
    return r;
}

struct UNI_ { char pad0[0xc]; char* p0c; };
struct CTX_ { char pad0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };
#define TXG_CURSOR_RESOLVE() \
    { unsigned long v_ = ((CTX_*)lbl_8054DDF0)->cur; \
      if (v_ & 1) { \
        if (v_ & 0x10000) { \
            UNI_* u_ = (UNI_*)lbl_8054DD84; \
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(u_, u_->p0c + 0x18, (unsigned short)((v_ & 0xFFFF0000) >> 17), (unsigned long)((v_ & 0xFFFF) >> 1)); \
        } else { \
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84, ((CTX_*)lbl_8054DDF0)->p23804 + 0x2c, (unsigned short)((v_ & 0xFFFF0000) >> 17), (unsigned long)((v_ & 0xFFFF) >> 1)); \
        } \
      } }

// NONMATCHING: 99.0% register allocation of the cursor base differs
extern "C" char* fn_801012E0(char* pc) {
    unsigned long v_;
    char* s_ = (char*)lbl_8054DDF0 + 0x20000;
    v_ = *(unsigned long*)(s_ + 0x380c);
    if (v_ & 1) {
        if (v_ & 0x10000) {
            UNI_* u_ = (UNI_*)lbl_8054DD84;
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(u_, u_->p0c + 0x18, ((v_ & 0xFFFF0000) >> 17), (unsigned short)((v_ & 0xFFFF) >> 1));
        } else {
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, ((v_ & 0xFFFF0000) >> 17), (unsigned short)((v_ & 0xFFFF) >> 1));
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

// NONMATCHING: 94.9% register allocation of the two copy loops and the vcall differs
TXT* TXT::p_Callback_LoadTXT(LOA_tt_Ref* ref) {
    unsigned long* rf = (unsigned long*)ref;
    unsigned long tmp;
    unsigned long h = fn_8003101C(lbl_8054DD80, ref, &tmp, 0, 0, -1);
    if (!h) return 0;
    TXT* inst = TXT::spo_GetNewTXTInstance((OBJ*)rf[2], 0);
    h = fn_801216E8(inst, h, rf[1]);
    if (!h) {
        if (inst) ((void (*)(TXT*, long))inst->vt[2])(inst, 1);
        return 0;
    }
    if (*(unsigned short*)((char*)inst + 8) == 0) fn_8002CCDC(&h, 2, 0, 0);
    unsigned long c1 = fn_8002CCDC(&h, 2, 0, 0);
    unsigned long c2 = fn_8002CCDC(&h, 2, 0, 0);
    fn_801217E8(inst, rf[1]);
    inst->n1 = 0;
    inst->n2 = 0;
    inst->t1 = 0;
    inst->t2 = 0;
    unsigned long buf = fn_8003101C(lbl_8054DD80, ref, &tmp, 1, 0, -1);
    if (!buf) return inst;
    inst->t1 = (void**)fn_8001CBD8(&lbl_804A807C[0], c1 * 4);
    memset(inst->t1, 0, c1 * 4);
    inst->t2 = (void**)fn_8001CBD8(&lbl_804A807C[0], c2 * 4);
    memset(inst->t2, 0, c2 * 4);
    unsigned long boff = 0;
    unsigned long toff = 0;
    for (unsigned long i = 0; i < c1; i++, boff += 0xc, toff += 4) {
        fn_800312A4(*(unsigned long*)(buf + boff), (void**)((char*)inst->t1 + toff), (void (*)(LOA_tt_Ref*))&TXT::p_Callback_LoadTxg, 0, 0);
        inst->n1 = inst->n1 + 1;
    }
    char* bp = (char*)buf + c1 * 0xc;
    boff = 0;
    toff = 0;
    for (unsigned long j = 0; j < c2; j++, boff += 0xc, toff += 4) {
        fn_800312A4(*(unsigned long*)(bp + boff), (void**)((char*)inst->t2 + toff), (void (*)(LOA_tt_Ref*))&TXT::p_Callback_LoadTxd, 0, 0);
        inst->n2 = inst->n2 + 1;
    }
    return inst;
}

// p_Callback_LoadTxl: list of 0x1C-byte items (fields read in stream order), stored per record.
// NONMATCHING: 96.9% register allocation differs
TXL_Rec_* TXT::p_Callback_LoadTxl(LOA_tt_Ref* ref) {
    unsigned long spC;
    unsigned long sp8 = fn_8003101C(lbl_8054DD80, ref, &spC, 0, 0, -1);
    if (sp8 == 0) return 0;
    unsigned long ver = fn_8002CCDC(&sp8, 2, 0, 0);
    TXL_Rec_* rec = (TXL_Rec_*)fn_8001CBD8(&lbl_804A807C[0], 0x10);
    memset(rec, 0, 0x10);
    rec->count = fn_8002CCDC(&sp8, 2, 0, 0);
    if (rec->count != 0) {
        rec->items = (TXL_Item_*)fn_8001CBD8(&lbl_804A807C[0], rec->count * 0x1c);
        float zero = 0.0f;
        unsigned long off = 0;
        for (unsigned long i = 0; i < rec->count; i++, off += 0x1c) {
            ((TXL_Item_*)((char*)rec->items + off))->a = fn_8002CCDC(&sp8, 2, 0, 0);
            ((TXL_Item_*)((char*)rec->items + off))->b = fn_8002CCDC(&sp8, 2, 0, 0);
            if (ver > 1) ((TXL_Item_*)((char*)rec->items + off))->f14 = fn_8002CE54(&sp8, 2, 0);
            else ((TXL_Item_*)((char*)rec->items + off))->f14 = zero;
            if (ver > 2) ((TXL_Item_*)((char*)rec->items + off))->p18 = (void*)fn_8002CCDC(&sp8, 2, 0, 0);
            else ((TXL_Item_*)((char*)rec->items + off))->p18 = (void*)2;
            unsigned long v4 = fn_8002CCDC(&sp8, 2, 0, 0);
            if (v4 == 0xFFFFFFFF) ((TXL_Item_*)((char*)rec->items + off))->p8 = (void*)-1;
            else fn_800312A4(v4, (void**)&((TXL_Item_*)((char*)rec->items + off))->p8, fn_801E9864,
                             ((TXL_Item_*)((char*)rec->items + off))->p18, 0);
            unsigned long v5 = fn_8002CCDC(&sp8, 2, 0, 0);
            fn_800312A4(v5, (void**)&((TXL_Item_*)((char*)rec->items + off))->pC, (void (*)(LOA_tt_Ref*))&EVE::p_Callback_LoadTrl, 0, 0);
            unsigned long v6 = fn_8002CCDC(&sp8, 2, 0, 0);
            fn_800312A4(v6, (void**)&((TXL_Item_*)((char*)rec->items + off))->p10, (void (*)(LOA_tt_Ref*))&EVE::p_Callback_LoadTrl, 0, 0);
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
            char* q = buf;
            unsigned long idx = 0;
            for (unsigned long i = 0; i < rec->count2; i++, idx += 2) {
                *(short*)((char*)rec->p8 + idx) = (short)(signed char)*q++;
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
#define TXD_IT_(d_, off_) ((TXD_Item_*)((d_)->items + (off_)))
// NONMATCHING: 98.4% register allocation differs
TXT_tt_DialogDescriptor_* TXT::p_Callback_LoadTxd(LOA_tt_Ref* ref) {
    unsigned long spC;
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
    unsigned long off = 0;
    for (unsigned long i = 0; i < d->nItems; i++, off += 0xa0) {
        TXD_IT_(d, off)->w0 = fn_8002CCDC(&sp8, 2, 0, 0);
        TXD_IT_(d, off)->flags = fn_8002CCDC(&sp8, 2, 0, 0);
        if (ver < 7) TXD_IT_(d, off)->flags |= 0x80000;
        TXD_IT_(d, off)->b98 = fn_8002C964(&sp8, 2, 0);
        TXD_IT_(d, off)->b99 = fn_8002C964(&sp8, 2, 0);
        TXD_IT_(d, off)->b9a = fn_8002C964(&sp8, 2, 0);
        TXD_IT_(d, off)->b9b = fn_8002C964(&sp8, 2, 0);
        if (ver >= 6) TXD_IT_(d, off)->b9c = fn_8002C964(&sp8, 2, 0);
        TXD_IT_(d, off)->f8 = fn_8002CE54(&sp8, 2, 0);
        TXD_IT_(d, off)->flags &= ~0x8u;
        TXD_IT_(d, off)->flags &= ~0x200u;
        TXD_IT_(d, off)->flags &= ~0x100u;
        for (unsigned long j = 0; j < 4; j++) {
            TXD_IT_(d, off)->pr[2 * j + 1] = fn_8002CCDC(&sp8, 2, 0, 0);
            TXD_IT_(d, off)->pr[2 * j] = fn_8002CCDC(&sp8, 2, 0, 0);
        }
        if (TXD_IT_(d, off)->b99) TXD_IT_(d, off)->a30 = (void**)fn_8001CBD8(&lbl_804A807C[0], TXD_IT_(d, off)->b99 * 4);
        if (TXD_IT_(d, off)->b9a) TXD_IT_(d, off)->a34 = (void**)fn_8001CBD8(&lbl_804A807C[0], TXD_IT_(d, off)->b9a * 4);
        if (TXD_IT_(d, off)->b9b) TXD_IT_(d, off)->a2c = (void**)fn_8001CBD8(&lbl_804A807C[0], TXD_IT_(d, off)->b9b * 4);
        for (unsigned long k = 0; k < TXD_IT_(d, off)->b99; k++) TXD_IT_(d, off)->a30[k] = (void*)fn_8002CCDC(&sp8, 2, 0, 0);
        for (unsigned long k = 0; k < TXD_IT_(d, off)->b9a; k++) TXD_IT_(d, off)->a34[k] = (void*)fn_8002CCDC(&sp8, 2, 0, 0);
        for (unsigned long k = 0; k < TXD_IT_(d, off)->b9b; k++) TXD_IT_(d, off)->a2c[k] = (void*)fn_8002CCDC(&sp8, 2, 0, 0);
        if (ver >= 6) {
            if (TXD_IT_(d, off)->b9c) TXD_IT_(d, off)->a38 = (void**)fn_8001CBD8(&lbl_804A807C[0], TXD_IT_(d, off)->b9c * 4);
            for (unsigned long k = 0; k < TXD_IT_(d, off)->b9c; k++) TXD_IT_(d, off)->a38[k] = (void*)fn_8002CCDC(&sp8, 2, 0, 0);
            if (TXD_IT_(d, off)->flags & 0x2000) {
                TXD_IT_(d, off)->p3c = (void**)fn_8001CBD8(&lbl_804A807C[0], 4);
                *TXD_IT_(d, off)->p3c = (void*)fn_8002CCDC(&sp8, 2, 0, 0);
            }
            if (!(TXD_IT_(d, off)->flags & 0x2000)) d->nAlloc += 1;
        }
        fn_8002D720(0, &sp8, 0x40, 3, 0);
        if (ver >= 6) {
            fn_8002DD9C(0, &sp8, 3, 0);
            fn_8002DD9C(0, &sp8, 3, 0);
        }
        TXD_IT_(d, off)->w40 = fn_8002CCDC(&sp8, 2, 0, 0);
        TXD_IT_(d, off)->w44 = fn_8002CCDC(&sp8, 2, 0, 0);
        if (ver <= 4) {
            memset_generic(TXD_IT_(d, off)->u48, -1, 0x20);
            memset_generic(TXD_IT_(d, off)->u68, -1, 0x20);
            TXD_IT_(d, off)->u48[0] = fn_8002CCDC(&sp8, 2, 0, 0);
            TXD_IT_(d, off)->u68[0] = fn_8002CCDC(&sp8, 2, 0, 0);
        } else {
            for (unsigned long k = 0; k < 8; k++) TXD_IT_(d, off)->u48[k] = fn_8002CCDC(&sp8, 2, 0, 0);
            for (unsigned long k = 0; k < 8; k++) TXD_IT_(d, off)->u68[k] = fn_8002CCDC(&sp8, 2, 0, 0);
        }
        TXD_IT_(d, off)->w88 = fn_8002CCDC(&sp8, 2, 0, 0);
        if ((ver - 2) <= 1) sp8 += 0x44;
        if (ver == 3) sp8 += 0x44;
        if (ver > 7) {
            unsigned char b = fn_8002C964(&sp8, 2, 0);
            if (b & 1) {
                TXD_IT_(d, off)->p8c = fn_8001CBD8(&lbl_804A807C[0], 0xe0);
                sp8 = SCR::LoadTrigger((SCR_tt_Trigger_*)TXD_IT_(d, off)->p8c, (void*)sp8);
            }
            if (b & 2) {
                TXD_IT_(d, off)->p90 = fn_8001CBD8(&lbl_804A807C[0], 0xe0);
                sp8 = SCR::LoadTrigger((SCR_tt_Trigger_*)TXD_IT_(d, off)->p90, (void*)sp8);
            }
        } else if (ver > 3) {
            TXD_IT_(d, off)->p8c = fn_8001CBD8(&lbl_804A807C[0], 0xe0);
            sp8 = SCR::LoadTrigger((SCR_tt_Trigger_*)TXD_IT_(d, off)->p8c, (void*)sp8);
            TXD_IT_(d, off)->p90 = fn_8001CBD8(&lbl_804A807C[0], 0xe0);
            sp8 = SCR::LoadTrigger((SCR_tt_Trigger_*)TXD_IT_(d, off)->p90, (void*)sp8);
        } else {
            TXD_IT_(d, off)->p8c = 0;
            TXD_IT_(d, off)->p90 = 0;
        }
        TXD_IT_(d, off)->s94 = 0;
        TXD_IT_(d, off)->s96 = 0;
        if (ver > 4) {
            TXD_IT_(d, off)->s94 = fn_8002CC1C(&sp8, 2, 0);
            TXD_IT_(d, off)->s96 = fn_8002CC1C(&sp8, 2, 0);
        }
    }
    if ((ver - 2) <= 1) fn_8002CCDC(&sp8, 2, 0, 0);
    off = 0;
    for (unsigned long k = 0; k < d->cnt; k++, off += 4) {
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
