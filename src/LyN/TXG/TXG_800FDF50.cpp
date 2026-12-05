// Engine: TXT (text system) object, text-group / text-id tables and language lookup, 0x800FDF50-0x800FEBA8.
// TXT object (0x68 bytes, heap lbl_804A807C): +0x00 vtbl, +0x04 flags (bit 0x40 selects the owner list),
//   +0x0A short (8 at construction), +0x18 owner OBJ*, +0x20/+0x24 TXG (lang) count/array,
//   +0x28/+0x2C TXD (dialog descriptor) array/count, +0x30 and +0x4C containers (0x1C bytes each).
// Lang record (TXT_tt_TextLang_): +0x04 entries (16-byte records, first word = text id), +0x08 count,
//   +0x10 freed block, +0x18 reference count, +0x1C text table (TXT_tt_Text_*).
// Text table: +0x00 id specs (0x1C each, first word = id), +0x04 count, +0x08 wide-string block.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                         // heap manager
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80193BA8(void* p);                    // free (no heap)
extern "C" long fn_80031E0C(void* p);                    // true when the block is alive / owned
extern "C" void fn_80120F20(void* self);                 // base constructor
extern "C" void fn_801210A4(void* self);                 // base reset
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);  // base destroy
extern "C" void fn_80025884(void* p);                    // container init
extern "C" void fn_800258C0(void* p, unsigned long size, unsigned long count, unsigned long zero);
extern "C" void fn_80025044(void* p, long zero);         // container destroy
extern "C" void fn_80025120(void* p);                    // container release
extern "C" void fn_80025548(void* p, unsigned long idx); // container remove at index
extern "C" void fn_800FCC00(unsigned long idx);          // DIAL context release
extern "C" void __dt__Q23TXT12DIAL_ContextFv(void* p, short del);
extern "C" long SCGetLanguage();
int STD_strncmpi(const char* a, const char* b, int n);
void LOA_SubRefToAddress(void* p, unsigned long n);
extern "C" void fn_800FE984(unsigned long v);

struct LOA_Rec_;
LOA_Rec_* LOA_pt_KeySearchAddress(unsigned long key, unsigned long zero);

extern char lbl_8044CD88[];                              // TXT vtable
extern void* lbl_8054E004;                               // object whose virtual slot 8 releases a spec id
extern void* lbl_8054DD84;                               // universe
extern void** lbl_8054DE50;                              // DIAL context array
extern unsigned long lbl_8054DE54;                       // DIAL context count
extern unsigned long lbl_8054DE60;                       // search cursors
extern unsigned long lbl_8054DE64;
extern unsigned long lbl_8054DE68;
extern long lbl_8054D170;                                // current language index
extern long lbl_8054D174;                                // language value
extern wchar_t lbl_8054FA38;                             // empty wide string
extern const char* lbl_8044CCE0[];                       // language name table

struct TXT_tt_TextIDSpec_ {                              // 0x1C bytes
    unsigned long id;                                    // +0
    long wIndex;                                         // +4
    unsigned long h8;                                    // +8 handle, 0 / -1 = none
    void* p0c;                                           // +0xC
    void* p10;                                           // +0x10
    char pad14[0x1c - 0x14];
};
struct TXT_tt_Text_ {                                    // text table
    TXT_tt_TextIDSpec_* specs;                           // +0
    unsigned long count;                                 // +4
    unsigned short* wstr;                                // +8 wide characters
};
struct TXT_tt_LangEntry_ { unsigned long id; char rest[12]; };   // 16-byte language record
struct TXT_tt_TextLang_ {                                // language record
    char p0[4];
    TXT_tt_LangEntry_* entries;                          // +4
    unsigned long count;                                 // +8
    char pc[4];
    void* p10;                                           // +0x10
    long f14;                                            // +0x14
    unsigned long refs;                                  // +0x18
    TXT_tt_Text_* txl;                                   // +0x1C
};
struct TXT_tt_DialogItem_ {                              // 0xA0 bytes
    unsigned long id;                                    // +0
    unsigned long flags;                                 // +4
    char pad8[0x2c - 8];
    void* p2c;
    void* p30;
    void* p34;
    void* p38;
    void* p3c;
    char rest[0xa0 - 0x40];
};
struct TXT_tt_DialogDescriptor_ {
    char p0[4];
    unsigned long count4;                                // +4 items
    TXT_tt_DialogItem_* items;                           // +8
    char p0c[4];
    void* p10;                                           // +0x10
    unsigned long count14;                               // +0x14 lang count
    TXT_tt_TextLang_** txgs;                             // +0x18
};
struct TXT_tt_TextEval_ { unsigned long id; unsigned long key; };
struct LOA_Rec_ { TXT_tt_TextLang_* lang; };
struct UNI_ { char pad[0x10]; unsigned long f10; };
struct TXT_List_ {                                       // list owned by an object (+0x80 of the owner)
    char p0[0x2c];
    char* arr;                                           // +0x2c
    unsigned long stride;                                // +0x30
    unsigned long p34;
    unsigned long count;                                 // +0x38
};

class TXT {
public:
    void* vt;                                            // +0x00
    unsigned long flags;                                 // +0x04
    char p08[2];
    short s0a;                                           // +0x0A
    char p0c[0x18 - 0x0c];
    void* owner;                                         // +0x18
    char p1c[4];
    unsigned long txgCount;                              // +0x20
    TXT_tt_TextLang_** txgs;                             // +0x24
    TXT_tt_DialogDescriptor_** txds;                     // +0x28
    unsigned long txdCount;                              // +0x2C
    char c30[0x1c];                                      // container
    char c4c[0x1c];                                      // container

    void Destroy(unsigned long a, unsigned long b);
    static TXT* spo_GetNewTXTInstance(OBJ* owner, MDF* mdf);
    TXT* po_GetNewInstance(OBJ* owner, MDF* mdf);
    static void DestroySpecId(TXT_tt_TextIDSpec_* s);
    static void DestroyTxl(TXT_tt_Text_* t);
    static void DestroyTxg(TXT_tt_TextLang_* g);
    static void DestroyTxd(TXT_tt_DialogDescriptor_* d);
    static long u32_SearchID(TXT_tt_TextLang_* lang, unsigned long id);
    static long u32_SearchIDSpec(const TXT_tt_Text_* t, unsigned long id);
    static TXT_tt_TextIDSpec_* pt_IDToTextIDSpec(unsigned long id, TXT_tt_TextLang_* lang);
    static TXT_tt_LangEntry_* pt_IDToTextID(unsigned long id, TXT_tt_TextLang_* lang);
    static wchar_t* pwz_EvalToWString(TXT_tt_TextEval_* ev);
    static void GetEvalByRank(TXT_tt_TextEval_* out, unsigned long key, unsigned long rank);
    static void SetCurrentLang(char* name);
    static void ForceCurrentLang(unsigned long lang);
    static void HistoryResetItem(unsigned long id);
    static void GlobalResetDialogItem(TXT_tt_DialogItem_* it);
    void Reinit();
};

// ---- construction / destruction ----

// NONMATCHING: 99.9% register allocation of the container init; logic matches
extern "C" TXT* __ct__3TXTFv(TXT* self) {
    fn_80120F20(self);
    self->vt = lbl_8044CD88;
    fn_80025884(&self->c30);
    fn_80025884(&self->c4c);
    self->s0a = 8;
    self->txgCount = 0;
    self->txgs = 0;
    self->txds = 0;
    self->txdCount = 0;
    fn_800258C0(&self->c4c, 4, 10, 0);
    fn_800258C0(&self->c30, 4, 10, 0);
    return self;
}

TXT* TXT::spo_GetNewTXTInstance(OBJ* owner, MDF* mdf) {
    TXT* p;
    if (mdf != 0) {
        p = (TXT*)mdf;
    } else {
        p = (TXT*)fn_8001CBD8(lbl_804A807C, 0x68);
        if (p) p = __ct__3TXTFv(p);
    }
    p->owner = owner;
    return p;
}

TXT* TXT::po_GetNewInstance(OBJ* owner, MDF* mdf) {
    return spo_GetNewTXTInstance(owner, mdf);
}

// virtual slot 8 of the object at lbl_8054E004
static inline void TXT_VCall8(void* obj, unsigned long arg) {
    ((void (*)(void*, unsigned long))((void**)(*(void**)obj))[8])(obj, arg);
}

// NONMATCHING: 97.1% the handle is reloaded after the vtable load in the target; logic matches
void TXT::DestroySpecId(TXT_tt_TextIDSpec_* s) {
    long ok = 0;
    if (s->h8 != 0 && s->h8 != 0xFFFFFFFF) ok = 1;
    if (ok) TXT_VCall8(lbl_8054E004, s->h8);
    void* a = s->p0c;
    s->h8 = 0;
    if (a) fn_80193BA8(a);
    void* b = s->p10;
    s->p0c = 0;
    if (b) fn_80193BA8(b);
    s->p10 = 0;
}

void TXT::DestroyTxl(TXT_tt_Text_* t) {
    if (t && fn_80031E0C(t)) {
        if (t->specs) {
            for (unsigned long i = 0; i < t->count; i++) {
                DestroySpecId((TXT_tt_TextIDSpec_*)((char*)t->specs + i * 0x1c));
            }
            fn_800403C4(lbl_804A807C, t->specs);
        }
        if (t->wstr) fn_800403C4(lbl_804A807C, t->wstr);
        fn_800403C4(lbl_804A807C, t);
    }
}

void TXT::DestroyTxg(TXT_tt_TextLang_* g) {
    if (g && fn_80031E0C(g)) {
        if (g->entries) {
            fn_800403C4(lbl_804A807C, g->entries);
            g->entries = 0;
        }
        LOA_SubRefToAddress(g->txl, g->refs - 1);
        DestroyTxl(g->txl);
        if (g->p10) {
            fn_800403C4(lbl_804A807C, g->p10);
            g->p10 = 0;
            g->f14 = 0;
        }
        fn_800403C4(lbl_804A807C, g);
    }
}

void TXT::DestroyTxd(TXT_tt_DialogDescriptor_* d) {
    if (d && fn_80031E0C(d)) {
        for (unsigned long i = 0; i < d->count14; i++) {
            DestroyTxg(d->txgs[i]);
        }
        if (d->txgs) fn_800403C4(lbl_804A807C, d->txgs);
        for (unsigned long k = 0; k < d->count4; k++) {
            if (d->items[k].flags & 1) GlobalResetDialogItem(&d->items[k]);
            if (d->items[k].p34) fn_800403C4(lbl_804A807C, d->items[k].p34);
            if (d->items[k].p30) fn_800403C4(lbl_804A807C, d->items[k].p30);
            if (d->items[k].p2c) fn_800403C4(lbl_804A807C, d->items[k].p2c);
            if (d->items[k].p38) fn_800403C4(lbl_804A807C, d->items[k].p38);
            if (d->items[k].p3c) fn_800403C4(lbl_804A807C, d->items[k].p3c);
        }
        if (d->items) fn_800403C4(lbl_804A807C, d->items);
        if (d->p10) fn_800403C4(lbl_804A807C, d->p10);
        fn_800403C4(lbl_804A807C, d);
    }
}

// NONMATCHING: 98.3% register allocation in the list-removal loop; logic matches
void TXT::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        if (this->txgs) {
            for (unsigned long i = 0; i < this->txgCount; i++) DestroyTxg(this->txgs[i]);
            fn_800403C4(lbl_804A807C, this->txgs);
        }
        if (this->txds) {
            for (unsigned long i = 0; i < this->txdCount; i++) DestroyTxd(this->txds[i]);
            fn_800403C4(lbl_804A807C, this->txds);
        }
        if (lbl_8054DE50) {
            for (unsigned long i = 0; i < lbl_8054DE54; i++) {
                void* p = lbl_8054DE50[i];
                if (p && *(TXT**)((char*)p + 0x20) == this) fn_800FCC00(i);
            }
        }
        fn_80025120(&this->c4c);
        fn_80025120(&this->c30);
        TXT_List_* list;
        if (this->flags & 0x40) {
            list = (TXT_List_*)this->owner;
        } else {
            list = *(TXT_List_**)((char*)this->owner + 0x80);
        }
        if (list && ((UNI_*)lbl_8054DD84)->f10) {
            for (unsigned long i = 0; i < list->count; i++) {
                if (*(TXT**)(list->arr + i * list->stride) == this) {
                    fn_80025548(&list->arr, i);
                    break;
                }
            }
        }
        fn_80120F5C(this, a, b);
        if (a != 0 && this != 0) {
            ((void (*)(void*, short))((void**)(*(void**)this))[2])(this, 1);
        }
    }
}

extern "C" TXT* __dt__3TXTFv(TXT* self, short del) {
    if (self) {
        if (&self->c4c) fn_80025044(&self->c4c, 0);
        if (&self->c30) fn_80025044(&self->c30, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- lookups ----

// NONMATCHING: 93.1% loop index copy scheduled differently; logic matches
extern "C" long fn_800FE620(TXT_tt_TextLang_* g, unsigned long index) {
    unsigned long i = 0;
    lbl_8054DE60 = i;
    while (i < g->count) {
        if (i == index) return g->entries[i].id;
        i++;
        lbl_8054DE60 = i;
    }
    return -1;
}

// NONMATCHING: 88.2% compiler strength-reduces the entry index into a second pointer induction (target indexes with slwi every iteration)
long TXT::u32_SearchID(TXT_tt_TextLang_* lang, unsigned long id) {
    unsigned long i = lbl_8054DE64;
    if (i < lang->count && lang->entries[i].id == id) return (long)i;
    lbl_8054DE64 = 0;
    i = 0;
    while (i < lang->count) {
        if (lang->entries[i].id == id) return (long)i;
        i++;
        lbl_8054DE64 = i;
    }
    return -1;
}

// NONMATCHING: 88.2% compiler strength-reduces the entry index into a second pointer induction (target indexes with mulli every iteration)
long TXT::u32_SearchIDSpec(const TXT_tt_Text_* t, unsigned long id) {
    unsigned long i = lbl_8054DE68;
    if (i < t->count && t->specs[i].id == id) return (long)i;
    lbl_8054DE68 = 0;
    i = 0;
    while (i < t->count) {
        if (t->specs[i].id == id) return (long)i;
        i++;
        lbl_8054DE68 = i;
    }
    return -1;
}

TXT_tt_TextIDSpec_* TXT::pt_IDToTextIDSpec(unsigned long id, TXT_tt_TextLang_* lang) {
    if (lang == 0) return 0;
    TXT_tt_Text_* t = lang->txl;
    if (t == 0) return 0;
    unsigned long idx = (unsigned long)u32_SearchIDSpec(t, id);
    if (idx != 0xFFFFFFFF) return &t->specs[idx];
    return 0;
}

TXT_tt_LangEntry_* TXT::pt_IDToTextID(unsigned long id, TXT_tt_TextLang_* lang) {
    if (lang == 0) return 0;
    if (lang->txl == 0) return 0;
    unsigned long idx = (unsigned long)u32_SearchID(lang, id);
    if (idx != 0xFFFFFFFF) return (TXT_tt_LangEntry_*)&lang->entries[idx];
    return 0;
}

// NONMATCHING: 95.6% wide-string address and empty-string branch order differ slightly
wchar_t* TXT::pwz_EvalToWString(TXT_tt_TextEval_* ev) {
    LOA_Rec_* rec = LOA_pt_KeySearchAddress(ev->key, 0);
    if (rec == 0) return 0;
    TXT_tt_TextLang_* lang = rec->lang;
    TXT_tt_TextIDSpec_* spec = pt_IDToTextIDSpec(ev->id, lang);
    if (spec == 0) return 0;
    long idx = spec->wIndex;
    if (idx == -1) return &lbl_8054FA38;
    if (lang->txl) return (wchar_t*)(lang->txl->wstr + idx);
    return &lbl_8054FA38;
}

void TXT::GetEvalByRank(TXT_tt_TextEval_* out, unsigned long key, unsigned long rank) {
    out->id = 0;
    out->key = key;
    LOA_Rec_* rec = LOA_pt_KeySearchAddress(key, 0);
    if (rec) {
        TXT_tt_TextLang_* lang = rec->lang;
        if (lang->txl && rank < lang->txl->count) {
            out->id = lang->entries[rank].id;
        }
    }
}

extern "C" TXT_tt_TextLang_* fn_800FE94C(long id) {
    LOA_Rec_* rec = LOA_pt_KeySearchAddress(id, 0);
    if (rec) return rec->lang;
    return 0;
}

// Scripted language selection; stored after the language helpers so SetCurrentLang calls it out of line.
extern "C" void fn_800FE984(unsigned long v) {
    if (v >= 0x20) return;
    if (!(v - 5 <= 2 || v <= 1 || v == 0xc || v == 0x13)) v = 1;
    lbl_8054D174 = v;
}

// Language code mapping for the SCGetLanguage() value (jump table at jumptable_8044CD60).
extern "C" long fn_800FE9BC() {
    switch ((unsigned char)SCGetLanguage()) {
    case 0: return 0xC;
    case 1: return 1;
    case 2: return 5;
    case 3: return 0;
    case 4: return 7;
    case 5: return 6;
    case 9: return 0x13;
    case 7:
    case 8: return 0xD;
    case 6: return 3;
    default: return 1;
    }
}

// NONMATCHING: 97.8% loop counter register and branch layout; logic matches
void TXT::SetCurrentLang(char* name) {
    long i = 0;
    while (i < 0x20) {
        if (STD_strncmpi(lbl_8044CCE0[i], name, 2) == 0) {
            fn_800FE984(i);
            break;
        }
        i++;
    }
}

void TXT::ForceCurrentLang(unsigned long lang) {
    if (lang >= 0x20) return;
    lbl_8054D170 = lang;
}

// NONMATCHING: 99.1% register allocation in the item loops; logic matches
void TXT::Reinit() {
    fn_801210A4(this);
    for (unsigned long i = 0; i < lbl_8054DE54; i++) {
        __dt__Q23TXT12DIAL_ContextFv(lbl_8054DE50[i], 1);
    }
    for (unsigned long i = 0; i < this->txdCount; i++) {
        TXT_tt_DialogDescriptor_* d = this->txds[i];
        if (d) {
            for (unsigned long j = 0; j < d->count4; j++) {
                TXT_tt_DialogItem_* it = &d->items[j];
                if ((it->flags & 0x1000) && (it->flags & 0x80000)) HistoryResetItem(it->id);
            }
        }
    }
    lbl_8054DE54 = 0;
}
