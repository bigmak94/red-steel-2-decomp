// TXT dialog item tables and dialog contexts, 0x800FC3E8-0x800FDF50 (packet D0521).
// Layouts (raw offsets, from the asm):
//   TXT (this): +0x28 TXT_Group_* array, +0x2C group count, +0x30 lookup map, +0x4C lookup map.
//   TXT_Group_: +0x4 record count, +0x8 TXT_tt_DialogItem_ records (stride 0xA0), +0xC kid count,
//        +0x10 kid pointers (stride 4), +0x1C group id.
//   TXT_tt_DialogItem_ (0xA0): +0x0 key, +0x4 flags, +0x8 default time (float), +0xC data (memcpy by
//        fn_800FC5D4, arg*8 bytes; 8-byte pairs read at +0x10), +0x2C/+0x30/+0x34/+0x38 pointer lists
//        (counts +0x9B/+0x99/+0x9A/+0x9C), +0x40/+0x44 u32 masks, +0x48/+0x68 u32[8] key lists,
//        +0x8C trigger, +0x90 flag, +0x98 u8 type.
//   TXT_Map (lbl_804B297C, lbl_804B2954): +0x0 base, +0x4 stride, +0xC count for flat scans;
//        fn_80025A9C(map, key, 0) finds the value for a key (NULL when absent).
//   TXT_State (value of lbl_804B2954 entries): +0 float time, +4 u32 flags, +8 u8 mode (12 bytes).
//   TXT_DialogCtx: +0x1C current group key, +0x20 owner TXT*, +0x24 TXT_Group_* list, +0x28 count, +0x2C flag.
#include "LyN/lyn.h"

#define NULL 0
extern "C" void* memset(void*, int, unsigned long);
extern "C" void* memcpy(void*, const void*, unsigned long);

struct TXT_tt_DialogItem_;
struct TXT_Group_;
struct TXT;
struct TXT_DialogCtx;

struct TXT_Map { char* base; unsigned long stride; unsigned long u8; unsigned long count; };

struct TXT_State { float time; unsigned long flags; unsigned char mode; };

struct TXT_StateNode { unsigned long key; TXT_State st; };

struct TXT_tt_DialogItem_ {
    unsigned long key;               // 0x00
    unsigned long flags;             // 0x04
    float defTime;                   // 0x08
    char data[0x20];                 // 0x0C
    void** l2C;                      // 0x2C
    void** l30;                      // 0x30
    void** l34;                      // 0x34
    void** l38;                      // 0x38
    char p3C[4];                     // 0x3C
    unsigned long m40;               // 0x40
    unsigned long m44;               // 0x44
    unsigned long k48[8];            // 0x48
    unsigned long k68[8];            // 0x68
    char p88[4];                     // 0x88
    void* hook8C;                    // 0x8C
    unsigned long u90;               // 0x90
    char p94[4];                     // 0x94
    unsigned char type98;            // 0x98
    unsigned char c99;               // 0x99
    unsigned char c9A;               // 0x9A
    unsigned char c9B;               // 0x9B
    unsigned char c9C;               // 0x9C
    char p9D[3];                     // 0x9D
};

struct TXT_Group_ {
    unsigned long u0;                // 0x00
    unsigned long count;             // 0x04
    TXT_tt_DialogItem_* recs;        // 0x08
    unsigned long kcount;            // 0x0C
    TXT_tt_DialogItem_** kids;       // 0x10
    char p14[8];                     // 0x14
    unsigned long id;                // 0x1C
};

struct TXT_DialogCtx {
    char p0[0x1C];
    unsigned long cur1C;             // 0x1C
    TXT* owner;                      // 0x20
    TXT_Group_** items;              // 0x24
    unsigned long count;             // 0x28
    unsigned long flag;              // 0x2C
};

struct TXT_Ref { unsigned long key; unsigned long groupId; };

struct TXT {
    char p0[0x28];
    TXT_Group_** groups;             // 0x28
    unsigned long gcount;            // 0x2C
    char map30[0x1C];                // 0x30 lookup map
    char map4C[0x10];                // 0x4C lookup map
    void UpdateItemPointerTable();
    TXT_tt_DialogItem_* ItemGetPointer(unsigned long id);
    static void GlobalResetDialogItem(TXT_tt_DialogItem_* item);
    static void HistoryResetItem(unsigned long key);
    static TXT_DialogCtx* CreateDialogContext(TXT* src, unsigned long* ids, unsigned long n);
};

extern TXT_Map lbl_804B297C;                 // dialog item map (flat records: key + inline item at +4)
extern TXT_Map lbl_804B2954;                 // per-item state map (TXT_StateNode)
extern char lbl_804A807C[];                  // engine heap
extern float lbl_8054F060;                   // 0.0f
extern float lbl_8054F080;                   // default time for flagged items
extern float lbl_8054F270;                   // threshold
extern TXT_DialogCtx** lbl_8054DE50;         // dialog context list
extern long lbl_8054DE54;                    // dialog context count
extern unsigned long lbl_8054DE58;           // dialog context capacity

extern "C" void fn_80025170(void* list);
extern "C" void fn_80025B18(void* map, unsigned long key, void* value);
extern "C" void* fn_80025A9C(void* map, unsigned long key, unsigned long zero);
extern "C" void fn_80025C5C(void* map, unsigned long key);
extern "C" void* fn_80040290(char* heap, unsigned long size);
extern "C" void fn_80040488(char* heap, void* p);
extern "C" void fn_800403C4(char* heap, void* p);
extern "C" void* fn_800404E8(char* heap, void* p, unsigned long size);
extern "C" void* fn_8001CBD8(char* heap, unsigned long size);
extern "C" long fn_80035C10(long lo, unsigned long hi);
extern "C" void* __ct__Q23TXT12DIAL_ContextFv(void* self);
extern "C" void __dt__Q23TXT12DIAL_ContextFv(void* self, long flags);
extern "C" unsigned long CallTrigger__3SCRFP15SCR_tt_Trigger_Ul(void* trig, unsigned long flag);
extern "C" void fn_800F50C4();
extern "C" void fn_800F50D0();
extern "C" long fn_800F50DC();
extern "C" long fn_800FC36C(void* ctx, unsigned long key);
extern "C" void fn_800FC7DC(unsigned long key, unsigned long flags, unsigned char mode, float time);
extern "C" float __fabsf(float);
extern "C" long fn_800FD238(void* unused, TXT_tt_DialogItem_* it, unsigned long* out);
extern "C" unsigned long fn_800FD4D0(TXT* self, void* ctx, unsigned long mode, unsigned long* out, unsigned long max);
extern "C" long fn_800FD9F0(TXT* self, void* ctx, TXT_tt_DialogItem_* it, long flag);
extern "C" unsigned char fn_800FC878(unsigned long key);
extern "C" long fn_800FCD54(TXT* self, void* ctx, TXT_tt_DialogItem_* it, unsigned long arg3, unsigned long* out);

#define FIRST_WORD(p) (*(unsigned long*)(p))

// fn_800FC3E8: does the context list contain a group with this id?
extern "C" long fn_800FC3E8(TXT_DialogCtx* ctx, unsigned long id) {
    if (ctx->flag) return 1;
    unsigned long n = ctx->count;
    for (unsigned long i = 0; i < n; i++) {
        if (id == ctx->items[i]->id) return 1;
    }
    return 0;
}

void TXT::GlobalResetDialogItem(TXT_tt_DialogItem_* item) {
    unsigned long key = FIRST_WORD(item);
    fn_80025C5C(&lbl_804B297C, key);
}

void TXT::UpdateItemPointerTable() {
    fn_80025170(map4C);
    fn_80025170(map30);
    for (unsigned long i = 0; i < gcount; i++) {
        TXT_Group_* g = groups[i];
        if (g != NULL && g->count != 0) {
            for (unsigned long j = 0; j < groups[i]->count; j++) {
                void* v = (char*)groups[i]->recs + j * 0xA0;
                fn_80025B18(map4C, FIRST_WORD((char*)groups[i]->recs + j * 0xA0), &v);
                fn_80025B18(map30, FIRST_WORD((char*)groups[i]->recs + j * 0xA0), (char*)groups[i] + 0x1C);
            }
        }
    }
}

TXT_tt_DialogItem_* TXT::ItemGetPointer(unsigned long id) {
    void** f = (void**)fn_80025A9C((char*)this + 0x4C, id, 0);
    if (f == NULL) {
        f = (void**)fn_80025A9C(&lbl_804B297C, id, 0);
    }
    if (f != NULL && FIRST_WORD(*f) != id) {
        return NULL;
    }
    if (f != NULL) {
        return (TXT_tt_DialogItem_*)*f;
    }
    return NULL;
}

extern "C" TXT_Group_* fn_800FC5B0(TXT* self, unsigned long idx) {
    if (idx >= self->gcount) return NULL;
    return self->groups[idx];
}

// fn_800FC5D4: fills `out` (n pairs of 8 bytes) from the item and returns the number of entries.
// NONMATCHING: 92% pair-copy loop and mode temporaries differ
extern "C" long fn_800FC5D4(TXT* self, unsigned long id, void* out, long n) {
    long r28 = 0;
    memset(out, 0, n * 8);
    TXT_tt_DialogItem_* it = self->ItemGetPointer(id);
    if (it != NULL) {
        unsigned char r29 = 0;
        if (it->flags & 0x1000) {
            if (it->c9C == 0) {
                r28 = 0;
            } else {
                unsigned long sp8;
                fn_800FD238(self, it, &sp8);
                unsigned long r28_2 = 1;
                unsigned char r30 = 0;
                for (unsigned long k = 0; k < it->c9C; k++) {
                    void* e = it->l38[k];
                    if (sp8 == FIRST_WORD(e)) {
                        memcpy(out, (char*)e + 0xC, n * 8);
                        unsigned long fl = it->flags;
                        if (fl & 0x10000) {
                            r29 = (unsigned char)r28_2;
                        } else if (fl & 0x20000) {
                            TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
                            unsigned long v = (st != NULL) ? st->flags : (unsigned long)-1;
                            if ((unsigned long)(v + 0x10000) == (unsigned long)-1) v = 0;
                            if (v == (unsigned long)((1 << it->c9C) - 1)) v = 0;
                            r29 = (unsigned char)(v | r28_2);
                        } else if (fl & 0x4000) {
                            r29 = r30;
                        }
                        TXT_State* st2 = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
                        float f1 = (st2 != NULL) ? st2->time : lbl_8054F060;
                        fn_800FC7DC(it->key, r29, r30, f1);
                        break;
                    }
                    r30 += 1;
                    r28_2 *= 2;
                }
                r28 = 1;
            }
        } else {
            memcpy(out, (char*)it + 0xC, n * 8);
            r28 = 0;
            for (long k = 0; k < 4; k++) {
                if (*(unsigned long*)((char*)it + 0x10 + k * 8) == 0) break;
                r28 += 1;
            }
        }
    }
    return r28;
}

// fn_800FC818: count every state time down by dt (clamped at zero).
// NONMATCHING: 92% clamp loop: target hoists the zero constant before the state load
extern "C" void fn_800FC818(float dt) {
    for (unsigned long i = 0; i < lbl_804B2954.count; i++) {
        TXT_StateNode* n = (TXT_StateNode*)(lbl_804B2954.base + i * lbl_804B2954.stride);
        float zero = lbl_8054F060;
        if (n->st.time > zero) {
            n->st.time = n->st.time - dt;
            if (n->st.time <= zero) n->st.time = zero;
        }
    }
}

// fn_800FC878: the mode byte of the state for key, or 0xFF when none.
// NONMATCHING: 94% return-value register choice (li r0,-1 / clrlwi)
extern "C" unsigned char fn_800FC878(unsigned long key) {
    TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, key, 0);
    unsigned char r;
    if (st != NULL) {
        r = st->mode;
    } else {
        r = (unsigned char)-1;
    }
    return r;
}

// NONMATCHING: 90% store order of the state fields
void TXT::HistoryResetItem(unsigned long key) {
    TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, key, 0);
    if (st != NULL) {
        st->flags = (unsigned long)-1;
        st->mode = 0xFF;
        st->time = lbl_8054F060;
    }
}

// NONMATCHING: 99% register allocation of the global context reloads
TXT_DialogCtx* TXT::CreateDialogContext(TXT* src, unsigned long* ids, unsigned long n) {
    if (src == NULL && lbl_8054DE54 != 0) {
        return lbl_8054DE50[0];
    }
    if ((unsigned long)lbl_8054DE54 >= lbl_8054DE58) {
        if (lbl_8054DE58 != 0) {
            lbl_8054DE58 = lbl_8054DE58 + 4;
            lbl_8054DE50 = (TXT_DialogCtx**)fn_800404E8(lbl_804A807C, lbl_8054DE50, lbl_8054DE58 * 4);
        } else {
            lbl_8054DE58 = 4;
            lbl_8054DE50 = (TXT_DialogCtx**)fn_8001CBD8(lbl_804A807C, 0x10);
        }
        memset(&lbl_8054DE50[lbl_8054DE58 - 4], 0, 0x10);
    }
    TXT_DialogCtx* c = (TXT_DialogCtx*)fn_8001CBD8(lbl_804A807C, 0x30);
    if (c != NULL) {
        c = (TXT_DialogCtx*)__ct__Q23TXT12DIAL_ContextFv(c);
    }
    lbl_8054DE50[lbl_8054DE54] = c;
    lbl_8054DE50[lbl_8054DE54]->owner = src;
    if (src != NULL) {
        if (ids == NULL) {
            lbl_8054DE50[lbl_8054DE54]->items = src->groups;
            lbl_8054DE50[lbl_8054DE54]->count = src->gcount;
            lbl_8054DE50[lbl_8054DE54]->flag = 1;
        } else {
            unsigned long m = 0;
            lbl_8054DE50[lbl_8054DE54]->items = (TXT_Group_**)fn_8001CBD8(lbl_804A807C, n * 4);
            for (unsigned long i = 0; i < n; i++) {
                for (unsigned long j = 0; j < src->gcount; j++) {
                    TXT_Group_* g = src->groups[j];
                    if (g->id == ids[i]) {
                        lbl_8054DE50[lbl_8054DE54]->items[m++] = g;
                        break;
                    }
                }
            }
            lbl_8054DE50[lbl_8054DE54]->count = m;
        }
    }
    long idx = lbl_8054DE54;
    lbl_8054DE54 = idx + 1;
    return lbl_8054DE50[idx];
}

// fn_800FCB38: release the context that is this pointer (swap-remove from the list).
// NONMATCHING: 99% list-slot and loop register allocation
extern "C" void fn_800FCB38(TXT_DialogCtx* ctx) {
    if (ctx->owner != NULL) {
        for (unsigned long i = 0; i < (unsigned long)lbl_8054DE54; i++) {
            TXT_DialogCtx* t = lbl_8054DE50[i];
            if (t == ctx) {
                if (t->flag == 0) {
                    fn_800403C4(lbl_804A807C, t->items);
                }
                lbl_8054DE50[i]->items = NULL;
                __dt__Q23TXT12DIAL_ContextFv(lbl_8054DE50[i], 1);
                lbl_8054DE54 = lbl_8054DE54 - 1;
                lbl_8054DE50[i] = lbl_8054DE50[lbl_8054DE54];
                lbl_8054DE50[lbl_8054DE54] = NULL;
                return;
            }
        }
    }
}

// fn_800FCC00: release the context at list index idx (owner-set contexts only).
extern "C" void fn_800FCC00(long idx) {
    TXT_DialogCtx* t = lbl_8054DE50[idx];
    if (t->owner != NULL) {
        if (t->flag == 0) {
            fn_800403C4(lbl_804A807C, t->items);
        }
        lbl_8054DE50[idx]->items = NULL;
        __dt__Q23TXT12DIAL_ContextFv(lbl_8054DE50[idx], 1);
        lbl_8054DE54 = lbl_8054DE54 - 1;
        lbl_8054DE50[idx] = lbl_8054DE50[lbl_8054DE54];
        lbl_8054DE50[lbl_8054DE54] = NULL;
    }
}

// fn_800FCCA4: expand n u32 keys (packed at stride 4) into {key, value} pairs (stride 8).
// NONMATCHING: 99% expansion loop register allocation
extern "C" unsigned long fn_800FCCA4(TXT* self, void* a1, unsigned long a2, unsigned long* out, unsigned long max) {
    unsigned long n = fn_800FD4D0(self, a1, a2, out, max);
    for (unsigned long k = 0; k < n; k++) {
        unsigned long idx = n - 1 - k;
        out[idx * 2] = out[idx];
    }
    for (unsigned long k = 0; k < n; k++) {
        unsigned long* e = out + k * 2;
        unsigned long* v = (unsigned long*)fn_80025A9C((char*)self + 0x30, e[0], 0);
        e[1] = (v != NULL) ? *v : 0;
    }
    return n;
}

// fn_800FCD54: choose one of the item's candidate entries (by mode bits) and return its key via out.
// NONMATCHING: 89% candidate-list loops and r27/r29 allocation (logic verified)
extern "C" long fn_800FCD54(TXT* self, void* ctx, TXT_tt_DialogItem_* it, unsigned long arg3, unsigned long* out) {
    long r27 = 0;
    unsigned long fl = it->flags;
    void** list = NULL;
    if (fl & 0x20) {
        list = (void**)fn_80040290(lbl_804A807C, it->c9B * 4);
        long cnt = 0;
        for (unsigned long i = 0; i < it->c9B; i++) {
            if (fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 1) != 0) {
                list[cnt] = it->l2C[i];
                cnt += 1;
            }
        }
        r27 = 1;
        *out = FIRST_WORD(list[fn_80035C10(0, cnt)]);
    } else if (fl & 0x40) {
        list = (void**)fn_80040290(lbl_804A807C, it->c9B * 4);
        TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
        unsigned long cur = (st != NULL) ? st->flags : (unsigned long)-1;
        long cnt = 0;
        unsigned long bit = 1;
        for (unsigned long i = 0; i < it->c9B; i++) {
            if (cur != bit && fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 1) != 0) {
                list[cnt] = it->l2C[i];
                cnt += 1;
            }
            bit *= 2;
        }
        r27 = 1;
        *out = FIRST_WORD(list[fn_80035C10(0, cnt)]);
    } else if (fl & 0x80) {
        list = (void**)fn_80040290(lbl_804A807C, it->c9B * 4);
        TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
        unsigned long cur = (st != NULL) ? st->flags : (unsigned long)-1;
        if (cur == (unsigned long)-1) cur = 0;
        if (cur == (unsigned long)((1 << it->c9B) - 1)) cur = 0;
        long cnt = 0;
        for (unsigned long i = 0; i < it->c9B; i++) {
            if (((cur & (1 << i)) == 0) && fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 1) != 0) {
                list[cnt] = it->l2C[i];
                cnt += 1;
            }
        }
        r27 = 1;
        *out = FIRST_WORD(list[fn_80035C10(0, cnt)]);
    } else if (fl & 0x400) {
        list = (void**)fn_80040290(lbl_804A807C, it->c9B * 4);
        TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
        unsigned long cur = (st != NULL) ? st->flags : (unsigned long)-1;
        if (cur == (unsigned long)-1) cur = 0;
        if (cur == (unsigned long)((1 << it->c9B) - 1)) return 0;
        long cnt = 0;
        for (unsigned long i = 0; i < it->c9B; i++) {
            if (((cur & (1 << i)) == 0) && fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 1) != 0) {
                list[cnt] = it->l2C[i];
                cnt += 1;
            }
        }
        r27 = 1;
        *out = FIRST_WORD(list[fn_80035C10(0, cnt)]);
    } else if (fl & 0x10) {
        TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
        unsigned long cur = (st != NULL) ? st->flags : (unsigned long)-1;
        unsigned long next = (cur + 1) % it->c9B;
        if (fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[next], 1) != 0) {
            r27 = 1;
            *out = FIRST_WORD(it->l2C[next]);
        }
    } else {
        for (unsigned long i = 0; i < it->c9B; i++) {
            if ((arg3 == (unsigned long)-1 || (unsigned char)arg3 == ((TXT_tt_DialogItem_*)it->l2C[i])->type98) &&
                fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 1) != 0) {
                out[r27] = FIRST_WORD(it->l2C[i]);
                r27 += 1;
            }
        }
    }
    if (list != NULL) {
        fn_80040488(lbl_804A807C, list);
    }
    return r27;
}

// fn_800FD238: pick a value of the item's candidate list (random or by mode) into *out.
// NONMATCHING: 92% list-building loop register allocation differs
extern "C" long fn_800FD238(void* unused, TXT_tt_DialogItem_* it, unsigned long* out) {
    unsigned long fl = it->flags;
    void** list = NULL;
    if (fl & 0x8000) {
        *out = FIRST_WORD(it->l38[fn_80035C10(0, it->c9C)]);
    } else if (fl & 0x10000) {
        list = (void**)fn_80040290(lbl_804A807C, it->c9C * 4);
        TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
        unsigned long v7 = (st != NULL) ? st->flags : (unsigned long)-1;
        unsigned long v8 = 1;
        long cnt = 0;
        for (unsigned long i = 0; i < it->c9C; i++) {
            if (it->c9C <= 1 || v7 != v8) {
                list[cnt] = it->l38[i];
                cnt += 1;
            }
            v8 *= 2;
        }
        *out = FIRST_WORD(list[fn_80035C10(0, cnt)]);
    } else if (fl & 0x20000) {
        list = (void**)fn_80040290(lbl_804A807C, it->c9C * 4);
        TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
        unsigned long v28 = (st != NULL) ? st->flags : (unsigned long)-1;
        unsigned char m = fn_800FC878(it->key);
        if ((unsigned long)(v28 + 0x10000) == (unsigned long)-1) v28 = 0;
        if (v28 == (unsigned long)((1 << it->c9C) - 1)) {
            if (it->c9C > 1 && m != 0xFF) {
                v28 = 1 << m;
            } else {
                v28 = 0;
            }
        }
        long cnt = 0;
        unsigned long bit = 1;
        for (unsigned long i = 0; i < it->c9C; i++) {
            if ((v28 & bit) == 0) {
                list[cnt] = it->l38[i];
                cnt += 1;
            }
            bit *= 2;
        }
        *out = FIRST_WORD(list[fn_80035C10(0, cnt)]);
    } else if (fl & 0x4000) {
        TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
        long cur = (st != NULL) ? (long)st->flags : -1;
        *out = FIRST_WORD(it->l38[(cur + 1) % it->c9C]);
    }
    if (list != NULL) {
        fn_80040488(lbl_804A807C, list);
    }
    return 1;
}

// fn_800FD4D0: collect the keys of the items that pass fn_800FD9F0 (up to max) into out.
// NONMATCHING: 94% flat-scan and group-scan loop register allocation
extern "C" unsigned long fn_800FD4D0(TXT* self, void* ctx, unsigned long mode, unsigned long* out, unsigned long max) {
    unsigned long r27 = 0;
    unsigned long gid = *(unsigned long*)((char*)ctx + 0x1C);
    if (gid != 0) {
        TXT_tt_DialogItem_* t = self->ItemGetPointer(gid);
        if (t == NULL) return 0;
        r27 = fn_800FCD54(self, ctx, t, mode, out);
        return r27;
    }
    for (unsigned long i = 0; i < lbl_804B297C.count; i++) {
        char* node = lbl_804B297C.base + i * lbl_804B297C.stride;
        TXT_tt_DialogItem_* it = (TXT_tt_DialogItem_*)(node + 4);
        if (fn_800FC36C(ctx, it->key) != 0 &&
            (mode == (unsigned long)-1 || (unsigned char)mode == it->type98) &&
            fn_800FD9F0(self, ctx, it, 1) != 0) {
            out[r27++] = it->key;
            if (r27 >= max) return r27;
        }
    }
    for (unsigned long gi = 0; gi < self->gcount; gi++) {
        TXT_Group_* g = self->groups[gi];
        if (g != NULL && fn_800FC3E8((TXT_DialogCtx*)ctx, g->id) != 0) {
            for (unsigned long k = 0; k < self->groups[gi]->kcount; k++) {
                TXT_tt_DialogItem_* kid = self->groups[gi]->kids[k];
                if ((mode == (unsigned long)-1 || (unsigned char)mode == kid->type98) &&
                    fn_800FD9F0(self, ctx, kid, 1) != 0) {
                    out[r27++] = kid->key;
                    if (r27 >= max) return r27;
                }
            }
        }
    }
    return r27;
}

// fn_800FD6C4: apply a ref (key, group) to the dialog context; returns 1 when the item was applied.
// NONMATCHING: 94% register allocation in the trigger and flag loops; the target does not null-check prev
extern "C" long fn_800FD6C4(TXT* self, TXT_DialogCtx* ctx, TXT_Ref* ref) {
    if (fn_800FC3E8(ctx, ref->groupId) == 0) return 0;
    TXT_tt_DialogItem_* it = self->ItemGetPointer(ref->key);
    if (it == NULL) return 0;
    if (it->flags & 0x2000) return 0;
    unsigned long sel = 0;
    unsigned long k = 0;
    TXT_tt_DialogItem_* prev = NULL;
    if (ctx->cur1C != 0) {
        prev = self->ItemGetPointer(ctx->cur1C);
        if (prev != NULL) {
            for (k = 0; k < prev->c9B; k++) {
                if (prev->l2C[k] == it) {
                    unsigned long pf = prev->flags;
                    if (pf & 0x40) {
                        sel = 1 << k;
                    } else if ((pf & 0x80) || (pf & 0x400)) {
                        TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, prev->key, 0);
                        unsigned long v = (st != NULL) ? st->flags : (unsigned long)-1;
                        if (v == (unsigned long)-1) v = 0;
                        if (v == (unsigned long)((1 << prev->c9B) - 1)) v = 0;
                        sel = v | (1 << k);
                    } else if (pf & 0x10) {
                        sel = k;
                    }
                    break;
                }
            }
            TXT_State* st2 = (TXT_State*)fn_80025A9C(&lbl_804B2954, prev->key, 0);
            float f1 = (st2 != NULL) ? st2->time : lbl_8054F060;
            fn_800FC7DC(prev->key, sel, k, f1);
        }
    }
    float tf = (it->flags & 2) ? lbl_8054F080 : it->defTime;
    fn_800FC7DC(it->key, 0, 0xFF, tf);
    for (unsigned long i = 0; i < 8; i++) {
        if (it->k48[i] == (unsigned long)-1) break;
        fn_800F50D0();
    }
    for (unsigned long i = 0; i < 8; i++) {
        if (it->k68[i] == (unsigned long)-1) break;
        fn_800F50C4();
    }
    if (it->u90 != 0) CallTrigger__3SCRFP15SCR_tt_Trigger_Ul((void*)it->u90, 0);
    unsigned long one = 1;
    for (unsigned long i = 0; i < it->c99; i++) {
        fn_80025B18(ctx, FIRST_WORD(it->l30[i]), &one);
    }
    unsigned long zero = 0;
    for (unsigned long i = 0; i < it->c9A; i++) {
        fn_80025B18(ctx, FIRST_WORD(it->l34[i]), &zero);
    }
    if (ctx->cur1C == 0 || (prev != NULL && (prev->flags & 0x800) == 0)) {
        if (it->c9B != 0) {
            ctx->cur1C = ref->key;
        } else {
            ctx->cur1C = 0;
        }
    }
    return 1;
}

// fn_800FD9F0: can this item be offered (state, key lists, and triggers)?
// NONMATCHING: 92% recursive-check loop register allocation (logic verified)
extern "C" long fn_800FD9F0(TXT* self, void* ctx, TXT_tt_DialogItem_* it, long flag) {
    TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
    float v = (st != NULL) ? st->time : lbl_8054F060;
    if (__fabsf(v) > lbl_8054F270) return 0;
    void* hit = fn_80025A9C(ctx, it->key, 0);
    if (hit != NULL) {
        if (FIRST_WORD(hit) == 0) return 0;
    } else {
        if ((it->flags & 4) == 0) return 0;
    }
    if ((unsigned long)(it->m44 + 0x10000) != (unsigned long)-1 && fn_800F50DC() == 0) return 0;
    if ((unsigned long)(it->m40 + 0x10000) != (unsigned long)-1 && fn_800F50DC() != 0) return 0;
    if (it->hook8C != NULL && CallTrigger__3SCRFP15SCR_tt_Trigger_Ul(it->hook8C, 0) == 0) return 0;
    if (it->c9B != 0 && flag != 0) {
        unsigned long fl = it->flags;
        if (fl & 0x20) {
            unsigned long i = 0;
            for (; i < it->c9B; i++) {
                if (fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 0) != 0) break;
            }
            if (i == it->c9B) return 0;
            return 1;
        }
        if (fl & 0x40) {
            TXT_State* s2 = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
            unsigned long cur = (s2 != NULL) ? s2->flags : (unsigned long)-1;
            unsigned long i = 0;
            unsigned long bit = 1;
            for (; i < it->c9B; i++) {
                if (cur == bit || fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 0) == 0) {
                    bit *= 2;
                    continue;
                }
                break;
            }
            if (i == it->c9B) return 0;
            return 1;
        }
        if (fl & 0x80) {
            TXT_State* s3 = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
            unsigned long cur = (s3 != NULL) ? s3->flags : (unsigned long)-1;
            if ((unsigned long)(cur + 0x10000) == (unsigned long)-1) cur = 0;
            unsigned long i = 0;
            unsigned long bit = 1;
            for (; i < it->c9B; i++) {
                if ((cur & bit) != 0 || fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 0) == 0) {
                    bit *= 2;
                    continue;
                }
                break;
            }
            if (i == it->c9B) return 0;
            return 1;
        }
        if (fl & 0x400) {
            TXT_State* s4 = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
            unsigned long cur = (s4 != NULL) ? s4->flags : (unsigned long)-1;
            if ((unsigned long)(cur + 0x10000) == (unsigned long)-1) cur = 0;
            unsigned long i = 0;
            unsigned long bit = 1;
            for (; i < it->c9B; i++) {
                if ((cur & bit) != 0 || fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 0) == 0) {
                    bit *= 2;
                    continue;
                }
                break;
            }
            if (i == it->c9B) return 0;
            return 1;
        }
        if (fl & 0x10) {
            TXT_State* s5 = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
            unsigned long cur = (s5 != NULL) ? s5->flags : (unsigned long)-1;
            unsigned long next = (cur + 1) % it->c9B;
            if (fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[next], 0) == 0) return 0;
            return 1;
        }
        unsigned long i = 0;
        for (; i < it->c9B; i++) {
            if (fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 0) != 0) break;
        }
        if (i == it->c9B) return 0;
    }
    return 1;
}

// fn_800FDE54: refresh the state of the ref's item when its group is in the context.
extern "C" void fn_800FDE54(TXT* self, TXT_DialogCtx* ctx, TXT_Ref* ref) {
    if (fn_800FC3E8(ctx, ref->groupId) != 0) {
        TXT_tt_DialogItem_* it = self->ItemGetPointer(ref->key);
        if (it != NULL) {
            TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
            float v = (st != NULL) ? st->time : lbl_8054F060;
            fn_800FC7DC(it->key, 0, 0xFF, v);
        }
    }
}

// fn_800FC7DC is defined after its callers so they call it out of line (as the target does).
// fn_800FC7DC: store a state record {time, flags, mode} for key in lbl_804B2954.
extern "C" void fn_800FC7DC(unsigned long key, unsigned long flags, unsigned char mode, float time) {
    TXT_State s;
    s.mode = mode;
    s.flags = flags;
    s.time = time;
    fn_80025B18(&lbl_804B2954, key, &s);
}

// fn_800FDEF0: static initializer of this unit (__sinit_\TXT_dialog_cpp, scored on a copy named TXT_dialog.cpp).
// Constructs the two TOOsarray-based globals lbl_804B2954 and lbl_804B297C and registers their destructors.
extern "C" void __dt__9TOOsarrayFv(void*);
extern "C" void fn_80025884(void*);
extern "C" void __register_global_object(void* obj, void (*dtor)(void*), void* handle);
extern char lbl_804B2948[0xC];               // dso handle of the unit (static initializer base)
#pragma pool_data on
// NONMATCHING: 92% handle argument of the first registration (addi r5,r30,0 base form)
extern "C" void fn_800FDEF0() {
    char* b = lbl_804B2948;
    fn_80025884(b + 0xC);
    __register_global_object(b + 0xC, __dt__9TOOsarrayFv, lbl_804B2948);
    fn_80025884(b + 0x34);
    __register_global_object(b + 0x34, __dt__9TOOsarrayFv, lbl_804B2948 + 0x28);
}
#pragma pool_data off
