// TXT (text module): module open, item duplication, language-table loading. Packet D0300.
#include "LyN/lyn.h"

struct LOA_tt_Ref;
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
    long Load(OBJ* obj, unsigned long lang, void** pp);
    static void p_Callback_LoadTxl(LOA_tt_Ref*);
    static TXT* p_Callback_LoadTXT(LOA_tt_Ref*);
    static void p_Callback_LoadTxg(LOA_tt_Ref*);
    static void p_Callback_LoadTxd(LOA_tt_Ref*);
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

// NONMATCHING: 89.9% register allocation of the scan loop differs
long TXT::TXG_LoadLangData(TXT_tt_TextLang_* g, unsigned long id) {
    if (id >= 0x20) return 0;
    if (!g->ent) return 0;
    for (unsigned long i = 0; i < g->n; i++) {
        TXT_Ent* e = &g->ent[i];
        if (e->ref && !(e->flags & 0x10000000) && e->id == id) {
            g->pending = g->pending + 1;
            fn_800312A4((unsigned long)e->ref, (void**)&g->ptr1c, &TXT::p_Callback_LoadTxl, 0, 0);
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

// NONMATCHING: 72.8% trigger/item branch layout differs, logic partly unverified
void TXT::AfterLoadingTxd(TXT_tt_DialogDescriptor_* d) {
    if (d->flags & 0x10000) {
        d->flags = d->flags & ~0x10000u;
        if (!d->out) d->out = (void**)fn_8001CBD8(&lbl_804A807C[0], d->nAlloc * 4);
        unsigned long r27 = 0;
        unsigned long off = 0;
        for (unsigned long i = 0; i < d->nItems; i++, off += 0xa0) {
            TXT_tt_DialogItem_* it = (TXT_tt_DialogItem_*)(d->items + off);
            if (!(it->flags & 0x100) && it->trig8c) {
                SCR::ResolveTrigger((SCR_tt_Trigger_*)it->trig8c, 0, 0);
                it->flags |= 0x100;
                if (((SCR_tt_Trigger_*)it->trig8c)->rc == 0) {
                    fn_800403C4(&lbl_804A807C[0], it->trig8c);
                    it->trig8c = 0;
                }
            }
            if (!(it->flags & 0x200) && it->trig90) {
                SCR::ResolveTrigger((SCR_tt_Trigger_*)it->trig90, 0, 0);
                it->flags |= 0x200;
                if (((SCR_tt_Trigger_*)it->trig90)->rc == 0) {
                    fn_800403C4(&lbl_804A807C[0], it->trig90);
                    it->trig90 = 0;
                }
            }
            if (it->flags & 1) TXT::GlobalSetDialogItem(it);
            if (d->out && !(it->flags & 0x2000)) {
                d->out[r27] = it;
                r27++;
            }
        }
    }
}

// NONMATCHING: 80.5% register allocation of the key lookup differs
extern "C" long fn_8010128C(TXT_Key* k) {
    unsigned long* p = (unsigned long*)LOA_pt_KeySearchAddress(k->key, 0);
    if (!p) return 0;
    return TXT::pt_IDToTextIDSpec(k->id, (TXT_tt_TextLang_*)*p);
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

// NONMATCHING: 89.7% register allocation of the cursor macro differs
extern "C" char* fn_801012E0(char* pc) {
    TXG_CURSOR_RESOLVE();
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

// NONMATCHING: 88.8% 1 extra instruction; register allocation differs
TXT* TXT::p_Callback_LoadTXT(LOA_tt_Ref* ref) {
    unsigned long* rf = (unsigned long*)ref;
    unsigned long tmp;
    unsigned long h = fn_8003101C(lbl_8054DD80, ref, &tmp, 0, 0, -1);
    if (!h) return 0;
    TXT* inst = TXT::spo_GetNewTXTInstance((OBJ*)rf[2], 0);
    unsigned long h2 = fn_801216E8(inst, h, rf[1]);
    if (!h2) {
        if (inst) ((void (*)(TXT*, long))((void**)*(void**)inst)[2])(inst, 1);
        return 0;
    }
    if (*(unsigned short*)((char*)inst + 8) == 0) fn_8002CCDC(&h2, 2, 0, 0);
    unsigned long c1 = fn_8002CCDC(&h2, 2, 0, 0);
    unsigned long c2 = fn_8002CCDC(&h2, 2, 0, 0);
    fn_801217E8(inst, rf[1]);
    inst->n1 = 0;
    inst->t1 = 0;
    inst->t2 = 0;
    inst->n2 = 0;
    unsigned long buf = fn_8003101C(lbl_8054DD80, ref, &tmp, 1, 0, -1);
    if (!buf) return inst;
    inst->t1 = (void**)fn_8001CBD8(&lbl_804A807C[0], c1 * 4);
    memset(inst->t1, 0, c1 * 4);
    inst->t2 = (void**)fn_8001CBD8(&lbl_804A807C[0], c2 * 4);
    memset(inst->t2, 0, c2 * 4);
    unsigned long off = 0;
    for (unsigned long i = 0; i < c1; i++, off += 0xc) {
        fn_800312A4(*(unsigned long*)(buf + off), (void**)((char*)inst->t1 + inst->n1 * 4), (void (*)(LOA_tt_Ref*))&TXT::p_Callback_LoadTxg, 0, 0);
        inst->n1 = inst->n1 + 1;
    }
    for (unsigned long j = 0; j < c2; j++, off += 0xc) {
        fn_800312A4(*(unsigned long*)(buf + off), (void**)((char*)inst->t2 + inst->n2 * 4), (void (*)(LOA_tt_Ref*))&TXT::p_Callback_LoadTxd, 0, 0);
        inst->n2 = inst->n2 + 1;
    }
    return inst;
}

// Not written (packet D0300, out of budget this pass): p_Callback_LoadTxl, p_Callback_LoadTxg, p_Callback_LoadTxd, AfterLoading, fn_801008FC.
