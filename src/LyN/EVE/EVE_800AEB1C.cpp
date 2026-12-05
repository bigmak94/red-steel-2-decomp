// Script API: EVE (event / cut-scene tracks), packet D0424: EVE_tt_ObjArray::CopyContent, EVE::ChangeReference,
// the callback registration at 0x800AEC6C, and the script natives / apply helpers 0x800AF0A8-0x800AF9A4.
#include "LyN/lyn.h"

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_801944E0(void* owner, void* sub, void* ptr, long flag);
extern "C" void* fn_80076DE4(char* universe, char* pool, unsigned long index, unsigned short gen);
extern "C" long fn_8007E2C0();                       // VM pop long
extern "C" float fn_8007F238();                      // VM pop float
extern "C" void fn_8007E434(long v);                 // VM push long
extern "C" void fn_80025B18(void* table, unsigned long id, void* rec);   // callback registry
extern "C" void fn_80196B88(void* data, unsigned long i);
extern "C" void fn_80196F4C(void* data, void* sub, unsigned long i, long a, long b);
typedef void (*EVE_Fn6)(void*, void*, unsigned long, long, long, float);   // fn_80196F4C with a float tail
#define EVE_CALL_F6 ((EVE_Fn6)fn_80196F4C)

extern char lbl_804A807C[0x480];           // engine heap (free fn_800403C4, realloc fn_800404E8)
extern char lbl_804B2904[0x28];            // callback registry object
extern char* lbl_8054DD84;                 // ViD singleton (+0x0c = pool base)
extern char* lbl_8054DDF0;                 // engine state pointer; slot pair at +0x2380C

struct EVE_tt_ListTracks; struct EVE_tt_ListParams;
struct EVE_LabelRec { float fl0; unsigned long label4; };

class EVE_tt_ObjArray {
public:
    void CopyContent(EVE_tt_ObjArray* src);
    unsigned long count;                   // 0
    void* items;                           // 4 (4-byte entries)
};

class EVE {
public:
    void ChangeReference(OBJ* a, OBJ* b);
    static void ChangeReferenceTrl(EVE_tt_ListParams* p, EVE_tt_ListTracks* t, OBJ* a, OBJ* b);
    EVE_LabelRec* pt_SearchLabel(unsigned long label);
    char pad0[8];
    unsigned short u08;                    // 0x08
    unsigned short u0a;                    // 0x0A
    char pad0c[0xc];
    void* owner18;                         // 0x18
    char pad1c[4];
    EVE_tt_ObjArray* f20;                  // 0x20
    void* f24;                             // 0x24 (ListTracks)
    char pad28[0x24];                      // 0x28..0x4B (sub-object)
    EVE_LabelRec* f4c;                     // 0x4C
    unsigned long f50;                     // 0x50 (count of f4c)
};

// 0x24-byte apply slot / track list (EVE+0x24 data, EVE+0x34 tracks, stride 0x1C).
struct EVE_Track { char pad[6]; unsigned short flags; char pad2[0x1c - 8]; };
struct EVE_Data { long x0; unsigned long trackCount; };
struct EVE_ { char pad[0x24]; EVE_Data* data; char x28[0x34 - 0x28]; EVE_Track* tracks; };

// Callback record handed to fn_80025B18: function, key (u16 0x0A + N<<16), zero word.
typedef char* (*EVE_Fn)(char*);
struct EVE_Rec { EVE_Fn fn; unsigned long val; unsigned long zero; };

// Script natives defined in this packet (or later ones) and used by the registry.
extern "C" char* fn_800AF0E4(char* pc);
extern "C" char* fn_800AF1F0(char* pc);
extern "C" char* fn_800AF2D4(char* pc);
extern "C" char* fn_800AF440(char* pc);
extern "C" char* fn_800AF5A8(char* pc);
extern "C" char* fn_800AF724(char* pc);
extern "C" char* fn_800AF8C0(char* pc);
extern "C" char* fn_800AF9A4(char* pc);
extern "C" char* fn_800AFA74(char* pc);
extern "C" char* fn_800AFB54(char* pc);
extern "C" char* fn_800AFC70(char* pc);
extern "C" char* fn_800AFD54(char* pc);
extern "C" char* fn_800AFE60(char* pc);
extern "C" char* fn_800AFF50(char* pc);
extern "C" char* fn_800B0068(char* pc);
extern "C" char* fn_800B01A4(char* pc);
extern "C" char* fn_800B02AC(char* pc);
extern "C" char* fn_800B0398(char* pc);
extern "C" char* fn_800B03EC(char* pc);
extern "C" char* fn_800B0458(char* pc);

// ---- EVE_tt_ObjArray::CopyContent ---------------------------------------------------------------
void EVE_tt_ObjArray::CopyContent(EVE_tt_ObjArray* src) {
    if (src == 0) {
        count = 0;
        fn_800403C4(lbl_804A807C, items);
        count = 0;
        items = 0;
        return;
    }
    unsigned long n = src->count;
    if (n != count) {
        count = n;
        items = fn_800404E8(lbl_804A807C, items, n * 4);
    }
    memcpy(items, src->items, n * 4);
}

// ---- EVE::ChangeReference -----------------------------------------------------------------------
void EVE::ChangeReference(OBJ* a, OBJ* b) {
    unsigned long i = 0;
    long changed = 0;
    for (i = 0; i < f20->count; i++) {
        unsigned long v = (i >= f20->count) ? 0 : ((unsigned long*)f20->items)[i];
        if (v == (unsigned long)a) {
            if (i < f20->count) ((unsigned long*)f20->items)[i] = (unsigned long)b;
            changed = 1;
        }
    }
    if (changed) fn_801944E0(owner18, (char*)this + 0x28, f24, 1);
    ChangeReferenceTrl((EVE_tt_ListParams*)((char*)this + 0x28), (EVE_tt_ListTracks*)f24, a, b);
}

// ---- fn_800AEC6C: registers the 20 script natives of this packet on lbl_804B2904 (key = u16 0x0A + k<<16)
extern "C" void fn_800AEC6C(EVE* self) {
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800AF0E4;
        unsigned long v = (unsigned long)self->u0a + 0x10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800AF1F0;
        unsigned long v = (unsigned long)self->u0a + 0x20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800AF2D4;
        unsigned long v = (unsigned long)self->u0a + 0x30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800AFC70;
        unsigned long v = (unsigned long)self->u0a + 0x40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800AFD54;
        unsigned long v = (unsigned long)self->u0a + 0x50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800AFE60;
        unsigned long v = (unsigned long)self->u0a + 0x60000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800AFF50;
        unsigned long v = (unsigned long)self->u0a + 0x70000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800B0068;
        unsigned long v = (unsigned long)self->u0a + 0x80000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800B01A4;
        unsigned long v = (unsigned long)self->u0a + 0x90000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800B02AC;
        unsigned long v = (unsigned long)self->u0a + 0xA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800AF440;
        unsigned long v = (unsigned long)self->u0a + 0xB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800AF5A8;
        unsigned long v = (unsigned long)self->u0a + 0xC0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800AF724;
        unsigned long v = (unsigned long)self->u0a + 0xD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800AF8C0;
        unsigned long v = (unsigned long)self->u0a + 0xE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800B0398;
        unsigned long v = (unsigned long)self->u0a + 0xF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800B03EC;
        unsigned long v = (unsigned long)self->u0a + 0x100000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800B0458;
        unsigned long v = (unsigned long)self->u0a + 0x110000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800AF9A4;
        unsigned long v = (unsigned long)self->u0a + 0x120000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800AFA74;
        unsigned long v = (unsigned long)self->u0a + 0x130000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        EVE_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800AFB54;
        unsigned long v = (unsigned long)self->u0a + 0x140000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
}

// ---- EVE_PlayAll_C / script native fn_800AF0E4 (shared slot-pair shuffle, then PlayAll) ---------
void EVE_PlayAll_C(EVE* eve) {
    EVE_* e = (EVE_*)eve;
    for (unsigned long i = 0; i < e->data->trackCount; i++) e->tracks[i].flags |= 1;
}

// NONMATCHING: 86% register allocation (base pointer kept in r3 instead of r4, arg order of the 2nd call)
extern "C" char* fn_800AF0E4(char* pc) {
    unsigned long flags = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c);
    if (flags & 1) {
        if (flags & 0x10000) {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DD84 + 0x0c) + 0x18, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        } else {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        }
    }
    EVE* cur = *(EVE**)((char*)lbl_8054DDF0 + 0x2380c);
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    EVE_PlayAll_C(cur);
    return pc + 4;
}

// ---- EVE_StopAll_C
void EVE_StopAll_C(EVE* eve) {
    EVE_* e = (EVE_*)eve;
    for (unsigned long i = 0; i < e->data->trackCount; i++) e->tracks[i].flags = (unsigned short)(e->tracks[i].flags & ~1);
}

// NONMATCHING: 86% register allocation (same as fn_800AF0E4)
extern "C" char* fn_800AF1F0(char* pc) {
    unsigned long flags = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c);
    if (flags & 1) {
        if (flags & 0x10000) {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DD84 + 0x0c) + 0x18, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        } else {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        }
    }
    EVE* cur = *(EVE**)((char*)lbl_8054DDF0 + 0x2380c);
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    EVE_StopAll_C(cur);
    return pc + 4;
}

// ---- EVE_ReinitAll_C
void EVE_ReinitAll_C(EVE* eve) {
    fn_801944E0(eve->owner18, (char*)eve + 0x28, eve->f24, 1);
}

// ---- fn_800AF2D4: native, shuffles the slot pair then ReinitAll (inlined in the original)
// NONMATCHING: 87% base pointer register and arg order; ReinitAll inlined
extern "C" char* fn_800AF2D4(char* pc) {
    unsigned long flags = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c);
    if (flags & 1) {
        if (flags & 0x10000) {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DD84 + 0x0c) + 0x18, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        } else {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        }
    }
    EVE* cur = *(EVE**)((char*)lbl_8054DDF0 + 0x2380c);
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    fn_801944E0(cur->owner18, (char*)cur + 0x28, cur->f24, 1);
    return pc + 4;
}

// ---- fn_800AF3B0: SetEndAll with a zero time (fn_80196F4C tail call with f1 = 0.0)
extern "C" void fn_800AF3B0(EVE* eve, long all) {
    EVE_* e = (EVE_*)eve;
    for (unsigned long i = 0; i < e->data->trackCount; i++) {
        if (!all || (e->tracks[i].flags & 1)) EVE_CALL_F6(e->data, e->x28, i, 1, 0, 0.0f);
    }
}

// ---- fn_800AF440: native, shuffles the slot pair, then SetEndAll with the popped long
// NONMATCHING: 87% base pointer register and arg order; pop placement
extern "C" char* fn_800AF440(char* pc) {
    unsigned long flags = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c);
    if (flags & 1) {
        if (flags & 0x10000) {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DD84 + 0x0c) + 0x18, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        } else {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        }
    }
    EVE* cur = *(EVE**)((char*)lbl_8054DDF0 + 0x2380c);
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    fn_800AF3B0(cur, fn_8007E2C0());
    return pc + 4;
}

// ---- EVE_SetEndAll_C
void EVE_SetEndAll_C(EVE* eve, long all) {
    EVE_* e = (EVE_*)eve;
    for (unsigned long i = 0; i < e->data->trackCount; i++) {
        if (!all || (e->tracks[i].flags & 1)) {
            fn_80196B88(e->data, i);
            fn_80196F4C(e->data, e->x28, i, 1, 0);
        }
    }
}

// ---- fn_800AF5A8: native, shuffles the slot pair, then SetEndAll with the popped long
// NONMATCHING: 87% base pointer register and arg order; pop placement
extern "C" char* fn_800AF5A8(char* pc) {
    unsigned long flags = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c);
    if (flags & 1) {
        if (flags & 0x10000) {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DD84 + 0x0c) + 0x18, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        } else {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        }
    }
    EVE* cur = *(EVE**)((char*)lbl_8054DDF0 + 0x2380c);
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    EVE_SetEndAll_C(cur, fn_8007E2C0());
    return pc + 4;
}

// ---- fn_800AF680: SetEndAll with a float time; marks each track (flags |= 2) before the call
extern "C" void fn_800AF680(EVE* eve, long all, float t) {
    EVE_* e = (EVE_*)eve;
    for (unsigned long i = 0; i < e->data->trackCount; i++) {
        EVE_Track* tr = &e->tracks[i];
        if (!all || (tr->flags & 1)) {
            tr->flags |= 2;
            EVE_CALL_F6(e->data, e->x28, i, 1, 0, t);
        }
    }
}

// ---- fn_800AF724: native, pops long then float, then fn_800AF680
// NONMATCHING: 87% base pointer register and arg order; float pop kept in f1
extern "C" char* fn_800AF724(char* pc) {
    unsigned long flags = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c);
    if (flags & 1) {
        if (flags & 0x10000) {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DD84 + 0x0c) + 0x18, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        } else {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        }
    }
    EVE* cur = *(EVE**)((char*)lbl_8054DDF0 + 0x2380c);
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    long all = fn_8007E2C0();
    float t = fn_8007F238();
    fn_800AF680(cur, all, t);
    return pc + 4;
}

// ---- fn_800AF804: marks tracks by a label's time (pt_SearchLabel(label)->fl0), then SetEndAll-like loop
extern "C" void fn_800AF804(EVE* eve, unsigned long label, long all) {
    EVE_* e = (EVE_*)eve;
    float t = eve->pt_SearchLabel(label)->fl0;
    for (unsigned long i = 0; i < e->data->trackCount; i++) {
        EVE_Track* tr = &e->tracks[i];
        if (!all || (tr->flags & 1)) {
            tr->flags |= 2;
            EVE_CALL_F6(e->data, e->x28, i, 1, 0, t);
        }
    }
}

// ---- fn_800AF8C0: native, pops long (all) then long (label), then fn_800AF804
// NONMATCHING: 87% base pointer register and arg order; two pops
extern "C" char* fn_800AF8C0(char* pc) {
    unsigned long flags = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c);
    if (flags & 1) {
        if (flags & 0x10000) {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DD84 + 0x0c) + 0x18, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        } else {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        }
    }
    EVE* cur = *(EVE**)((char*)lbl_8054DDF0 + 0x2380c);
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    long all = fn_8007E2C0();
    long label = fn_8007E2C0();
    fn_800AF804(cur, label, all);
    return pc + 4;
}

// ---- fn_800AF9A4: native, pushes the label count (EVE+0x50)
// NONMATCHING: 86% base pointer register and arg order
extern "C" char* fn_800AF9A4(char* pc) {
    unsigned long flags = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c);
    if (flags & 1) {
        if (flags & 0x10000) {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DD84 + 0x0c) + 0x18, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        } else {
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2c, (flags & 0xFFFF0000) >> 17, (unsigned short)((flags & 0xFFFF) >> 1));
        }
    }
    EVE* cur = *(EVE**)((char*)lbl_8054DDF0 + 0x2380c);
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    fn_8007E434((long)cur->f50);
    return pc + 4;
}
