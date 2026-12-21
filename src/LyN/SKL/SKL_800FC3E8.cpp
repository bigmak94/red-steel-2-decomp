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

// TOOsarray (0x1C bytes): data +0, stride +4, count +0xC (ctor fn_80025884, dtor __dt__9TOOsarrayFv).
class TOOsarray {
public:
    TOOsarray();
    ~TOOsarray();
    char* base;                      // 0x00
    unsigned long stride;            // 0x04
    unsigned long u8;                // 0x08
    unsigned long count;             // 0x0C
    char p10[0xC];                   // 0x10
};
typedef TOOsarray TXT_Map;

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
extern "C" void fn_800F50C4(long a);
extern "C" void fn_800F50D0(long a);
extern "C" long fn_800F50DC(long a);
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
extern "C" long fn_800FC5D4(TXT* self, unsigned long id, void* out, long n) {
    TXT_tt_DialogItem_* it;
    unsigned long idx;
    unsigned long mode;
    unsigned long bit;
    long r28;
    unsigned long size;
    unsigned long key;
    long k;
    size = n * 8;
    memset(out, 0, size);
    r28 = 0;
    it = self->ItemGetPointer(id);
    if (it != NULL) {
        mode = 0;
        if (it->flags & 0x1000) {
            if (it->c9C == 0) {
                r28 = 0;
            } else {
                fn_800FD238(self, it, &key);
                for (bit = 1, idx = 0; idx < it->c9C; idx++, bit *= 2) {
                    void* e = it->l38[idx];
                    if (key == FIRST_WORD(e)) {
                        memcpy(out, (char*)e + 0xC, size);
                        unsigned long fl = it->flags;
                        if (fl & 0x10000) {
                            mode = bit;
                        } else if (fl & 0x20000) {
                            TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
                            mode = (st != NULL) ? st->flags : (unsigned long)-1;
                            if (mode == (unsigned long)-1) mode = 0;
                            if (mode == (unsigned long)((1 << it->c9C) - 1)) mode = 0;
                            mode |= bit;
                        } else if (fl & 0x4000) {
                            mode = idx;
                        }
                        TXT_State* st2 = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
                        float f1 = (st2 != NULL) ? st2->time : 0.0f;
                        fn_800FC7DC(it->key, mode, idx, f1);
                        break;
                    }
                }
                r28 = 1;
            }
        } else {
            memcpy(out, (char*)it + 0xC, size);
            r28 = 0;
            for (k = 0; k < 4; k++) {
                if (*(unsigned long*)((char*)it + 0x10 + k * 8) == 0) break;
                r28 += 1;
            }
        }
    }
    return r28;
}

// fn_800FC818: count every state time down by dt (clamped at zero).
extern "C" void fn_800FC818(float dt) {
    for (unsigned long i = 0; i < lbl_804B2954.count; i++) {
        TXT_StateNode* n = (TXT_StateNode*)(lbl_804B2954.base + i * lbl_804B2954.stride);
        if (n->st.time > 0.0f) {
            n->st.time = n->st.time - dt;
            if (n->st.time <= 0.0f) n->st.time = 0.0f;
        }
    }
}

// fn_800FC878: the mode byte of the state for key, or 0xFF when none.
extern "C" unsigned char fn_800FC878(unsigned long key) {
    TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, key, 0);
    long r;
    if (st != NULL) {
        r = st->mode;
    } else {
        r = -1;
    }
    return r;
}

void TXT::HistoryResetItem(unsigned long key) {
    TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, key, 0);
    if (st != NULL) {
        st->flags = (unsigned long)-1;
        st->mode = 0xFF;
        st->time = 0.0f;
    }
}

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
            TXT_Group_* g;
            lbl_8054DE50[lbl_8054DE54]->items = (TXT_Group_**)fn_8001CBD8(lbl_804A807C, n * 4);
            for (unsigned long i = 0; i < n; i++) {
                for (unsigned long j = 0; j < src->gcount; j++) {
                    g = src->groups[j];
                    if (g->id == ids[i]) {
                        lbl_8054DE50[lbl_8054DE54]->items[m++] = g;
                        break;
                    }
                }
            }
            lbl_8054DE50[lbl_8054DE54]->count = m;
        }
    }
    return lbl_8054DE50[lbl_8054DE54++];
}

// fn_800FCB38: release the context that is this pointer (swap-remove from the list).
extern "C" void fn_800FCB38(TXT_DialogCtx* ctx) {
    if (ctx->owner != NULL) {
        TXT_DialogCtx* t;
        TXT_DialogCtx** list = lbl_8054DE50;
        for (unsigned long i = 0; i < (unsigned long)lbl_8054DE54; i++) {
            t = list[i];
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
extern "C" unsigned long fn_800FCCA4(TXT* self, void* a1, unsigned long a2, unsigned long* out, unsigned long max) {
    unsigned long* e;
    unsigned long k;
    unsigned long* v;
    unsigned long n;
    n = fn_800FD4D0(self, a1, a2, out, max);
    for (unsigned long k1 = 0; k1 < n; k1++) {
        unsigned long idx = n - 1 - k1;
        out[idx * 2] = out[idx];
    }
    for (k = 0; k < n; k++) {
        e = out + k * 2;
        v = (unsigned long*)fn_80025A9C((char*)self + 0x30, e[0], 0);
        e[1] = (v != NULL) ? *v : 0;
    }
    return n;
}

// fn_800FCD54: choose one of the item's candidate entries (by mode bits) and return its key via out.
// NONMATCHING: 99.9% register allocation only: the target keeps each branch's loop variables in their own registers (one
// variable per branch below, found by search); in the 0x400 branch the shared constant 1 and the list count are swapped
extern "C" long fn_800FCD54(TXT* self, void* ctx, TXT_tt_DialogItem_* it, unsigned long arg3, unsigned long* out) {
    unsigned long fl;
    unsigned long i2;
    long cnt2;
    TXT_State* st5;
    unsigned long i1;
    TXT_State* st4;
    TXT_State* st3;
    unsigned long cur5;
    unsigned long i3;
    unsigned long i4;
    long cnt1;
    unsigned char type6;
    long cnt4;
    long cnt3;
    unsigned long next5;
    unsigned long cur2;
    unsigned long i6;
    unsigned long cur3;
    TXT_State* st2;
    unsigned long bit2;
    unsigned long cur4;
    void** list;
    long r27;
    list = NULL;
    r27 = 0;
    fl = it->flags;
    if (fl & 0x20) {
        list = (void**)fn_80040290(lbl_804A807C, it->c9B * 4);
        for (i1 = 0, cnt1 = 0; i1 < it->c9B; i1++) {
            if (fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i1], 1) != 0) {
                list[cnt1++] = it->l2C[i1];
            }
        }
        *out = FIRST_WORD(list[fn_80035C10(0, cnt1)]);
        r27 = 1;
    } else if (fl & 0x40) {
        list = (void**)fn_80040290(lbl_804A807C, it->c9B * 4);
        st2 = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
        cur2 = (st2 != NULL) ? st2->flags : (unsigned long)-1;
        for (i2 = 0, cnt2 = 0, bit2 = 1; i2 < it->c9B; i2++, bit2 *= 2) {
            if (cur2 != bit2 && fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i2], 1) != 0) {
                list[cnt2++] = it->l2C[i2];
            }
        }
        *out = FIRST_WORD(list[fn_80035C10(0, cnt2)]);
        r27 = 1;
    } else if (fl & 0x80) {
        list = (void**)fn_80040290(lbl_804A807C, it->c9B * 4);
        st3 = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
        cur3 = (st3 != NULL) ? st3->flags : (unsigned long)-1;
        if (cur3 == (unsigned long)-1) cur3 = 0;
        if (cur3 == (unsigned long)((1 << it->c9B) - 1)) cur3 = 0;
        for (i3 = 0, cnt3 = 0; i3 < it->c9B; i3++) {
            if (((cur3 & (1 << i3)) == 0) && fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i3], 1) != 0) {
                list[cnt3++] = it->l2C[i3];
            }
        }
        *out = FIRST_WORD(list[fn_80035C10(0, cnt3)]);
        r27 = 1;
    } else if (fl & 0x400) {
        list = (void**)fn_80040290(lbl_804A807C, it->c9B * 4);
        st4 = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
        cur4 = (st4 != NULL) ? st4->flags : (unsigned long)-1;
        if (cur4 == (unsigned long)-1) cur4 = 0;
        if (cur4 == (unsigned long)((1 << it->c9B) - 1)) return 0;
        for (i4 = 0, cnt4 = 0; i4 < it->c9B; i4++) {
            if (((cur4 & (1 << i4)) == 0) && fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i4], 1) != 0) {
                list[cnt4++] = it->l2C[i4];
            }
        }
        *out = FIRST_WORD(list[fn_80035C10(0, cnt4)]);
        r27 = 1;
    } else if (fl & 0x10) {
        st5 = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
        cur5 = (st5 != NULL) ? st5->flags : (unsigned long)-1;
        next5 = (cur5 + 1) % it->c9B;
        if (fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[next5], 1) != 0) {
            r27 = 1;
            *out = FIRST_WORD(it->l2C[next5]);
        }
    } else {
        type6 = (unsigned char)arg3;
        for (i6 = 0; i6 < it->c9B; i6++) {
            if ((arg3 == (unsigned long)-1 || type6 == ((TXT_tt_DialogItem_*)it->l2C[i6])->type98) &&
                fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i6], 1) != 0) {
                out[r27++] = FIRST_WORD(it->l2C[i6]);
            }
        }
    }
    if (list != NULL) {
        fn_80040488(lbl_804A807C, list);
    }
    return r27;
}

// fn_800FD238: pick a value of the item's candidate list (random or by mode) into *out.
extern "C" long fn_800FD238(void* unused, TXT_tt_DialogItem_* it, unsigned long* out) {
    unsigned long fl = it->flags;
    void** list = NULL;
    if (fl & 0x8000) {
        *out = FIRST_WORD(it->l38[fn_80035C10(0, it->c9C)]);
    } else if (fl & 0x10000) {
        list = (void**)fn_80040290(lbl_804A807C, it->c9C * 4);
        unsigned long i;
        long cnt;
        unsigned long v7;
        unsigned long v8;
        TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
        v7 = (st != NULL) ? st->flags : (unsigned long)-1;
        for (i = 0, cnt = 0, v8 = 1; i < it->c9C; i++, v8 *= 2) {
            if (it->c9C <= 1 || v7 != v8) {
                list[cnt++] = it->l38[i];
            }
        }
        *out = FIRST_WORD(list[fn_80035C10(0, cnt)]);
    } else if (fl & 0x20000) {
        list = (void**)fn_80040290(lbl_804A807C, it->c9C * 4);
        TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
        unsigned long v28 = (st != NULL) ? st->flags : (unsigned long)-1;
        unsigned char m = fn_800FC878(it->key);
        if (v28 == (unsigned long)-1) v28 = 0;
        if (v28 == (unsigned long)((1 << it->c9C) - 1)) {
            if (it->c9C > 1 && m != 0xFF) {
                v28 = 1 << m;
            } else {
                v28 = 0;
            }
        }
        unsigned long i;
        long cnt;
        unsigned long bit;
        for (i = 0, cnt = 0, bit = 1; i < it->c9C; i++, bit *= 2) {
            if ((v28 & bit) == 0) {
                list[cnt++] = it->l38[i];
            }
        }
        *out = FIRST_WORD(list[fn_80035C10(0, cnt)]);
    } else if (fl & 0x4000) {
        TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
        unsigned long cur = (st != NULL) ? st->flags : (unsigned long)-1;
        *out = FIRST_WORD(it->l38[(cur + 1) % it->c9C]);
    }
    if (list != NULL) {
        fn_80040488(lbl_804A807C, list);
    }
    return 1;
}

// fn_800FD4D0: collect the keys of the items that pass fn_800FD9F0 (up to max) into out.
extern "C" unsigned long fn_800FD4D0(TXT* self, void* ctx, unsigned long mode, unsigned long* out, unsigned long max) {
    unsigned char type = (unsigned char)mode;
    unsigned long i;
    unsigned long r27 = 0;
    TXT_tt_DialogItem_* it;
    unsigned long gid = *(unsigned long*)((char*)ctx + 0x1C);
    if (gid != 0) {
        TXT_tt_DialogItem_* t = self->ItemGetPointer(gid);
        if (t == NULL) return 0;
        r27 = fn_800FCD54(self, ctx, t, mode, out);
    } else {
        for (i = 0; i < lbl_804B297C.count; i++) {
            char* node = lbl_804B297C.base + i * lbl_804B297C.stride;
            it = (TXT_tt_DialogItem_*)(node + 4);
            if (fn_800FC36C(ctx, it->key) != 0 &&
                (mode == (unsigned long)-1 || it->type98 == type) &&
                fn_800FD9F0(self, ctx, it, 1) != 0) {
                out[r27++] = it->key;
                if (r27 >= max) return r27;
            }
        }
        for (unsigned long gi = 0; gi < self->gcount; gi++) {
            TXT_Group_* g = self->groups[gi];
            if (g != NULL && fn_800FC3E8((TXT_DialogCtx*)ctx, g->id) != 0) {
                for (unsigned long k = 0; k < self->groups[gi]->kcount; k++) {
                    it = self->groups[gi]->kids[k];
                    if ((mode == (unsigned long)-1 || it->type98 == type) &&
                        fn_800FD9F0(self, ctx, it, 1) != 0) {
                        out[r27++] = it->key;
                        if (r27 >= max) return r27;
                    }
                }
            }
        }
    }
    return r27;
}

// fn_800FD6C4: apply a ref (key, group) to the dialog context; returns 1 when the item was applied.
extern "C" long fn_800FD6C4(TXT* self, TXT_DialogCtx* ctx, TXT_Ref* ref) {
    unsigned long k;
    TXT_tt_DialogItem_* it;
    unsigned long sel;
    TXT_tt_DialogItem_* prev;
    unsigned long key;
    unsigned long i;
    unsigned long val;
    float tf;
    prev = NULL;
    if (fn_800FC3E8(ctx, ref->groupId) == 0) return 0;
    key = ref->key;
    it = self->ItemGetPointer(key);
    if (it == NULL) return 0;
    if (it->flags & 0x2000) return 0;
    sel = 0;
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
                        sel = (st != NULL) ? st->flags : (unsigned long)-1;
                        if (sel == (unsigned long)-1) sel = 0;
                        if (sel == (unsigned long)((1 << prev->c9B) - 1)) sel = 0;
                        sel |= 1 << k;
                    } else if (pf & 0x10) {
                        sel = k;
                    }
                    break;
                }
            }
            TXT_State* st2 = (TXT_State*)fn_80025A9C(&lbl_804B2954, prev->key, 0);
            float f1 = (st2 != NULL) ? st2->time : 0.0f;
            fn_800FC7DC(prev->key, sel, k, f1);
        }
    }
    unsigned long ik = it->key;     // read before the time select (the target loads it ahead of the flags test)
    tf = (it->flags & 2) ? lbl_8054F080 : it->defTime;
    fn_800FC7DC(ik, 0, 0xFF, tf);
    for (i = 0; i < 8; i++) {
        if (it->k48[i] == (unsigned long)-1) break;
        fn_800F50D0(it->k48[i]);
    }
    for (i = 0; i < 8; i++) {
        if (it->k68[i] == (unsigned long)-1) break;
        fn_800F50C4(it->k68[i]);
    }
    if (it->u90 != 0) CallTrigger__3SCRFP15SCR_tt_Trigger_Ul((void*)it->u90, 0);
    val = 1;
    for (i = 0; i < it->c99; i++) {
        fn_80025B18(ctx, FIRST_WORD(it->l30[i]), &val);
    }
    val = 0;
    for (i = 0; i < it->c9A; i++) {
        fn_80025B18(ctx, FIRST_WORD(it->l34[i]), &val);
    }
    // The original does not null-check prev here (prev is NULL when cur1C names a missing item).
    if (ctx->cur1C == 0 || (prev->flags & 0x800) == 0) {
        if (it->c9B != 0) {
            ctx->cur1C = key;
        } else {
            ctx->cur1C = 0;
        }
    }
    return 1;
}

// fn_800FD9F0: can this item be offered (state, key lists, and triggers)?
extern "C" long fn_800FD9F0(TXT* self, void* ctx, TXT_tt_DialogItem_* it, long flag) {
    unsigned long i;
    unsigned long cur;
    unsigned long bit;
    TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
    float v = (st != NULL) ? st->time : 0.0f;
    if (__fabsf(v) > lbl_8054F270) return 0;
    void* hit = fn_80025A9C(ctx, it->key, 0);
    if (hit != NULL) {
        if (FIRST_WORD(hit) == 0) return 0;
    } else {
        if ((it->flags & 4) == 0) return 0;
    }
    if (it->m44 != (unsigned long)-1 && fn_800F50DC(it->m44) == 0) return 0;
    if (it->m40 != (unsigned long)-1 && fn_800F50DC(it->m40) != 0) return 0;
    if (it->hook8C != NULL && CallTrigger__3SCRFP15SCR_tt_Trigger_Ul(it->hook8C, 0) == 0) return 0;
    if (it->c9B != 0 && flag != 0) {
        unsigned long fl = it->flags;
        if (fl & 0x20) {
            for (i = 0; i < it->c9B; i++) {
                if (fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 0) != 0) break;
            }
            if (i == it->c9B) return 0;
        } else if (fl & 0x40) {
            TXT_State* s2 = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
            cur = (s2 != NULL) ? s2->flags : (unsigned long)-1;
            for (i = 0, bit = 1; i < it->c9B; i++, bit *= 2) {
                if (cur != bit && fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 0) != 0) break;
            }
            if (i == it->c9B) return 0;
        } else if (fl & 0x80) {
            TXT_State* s3 = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
            cur = (s3 != NULL) ? s3->flags : (unsigned long)-1;
            if (cur == (unsigned long)-1) cur = 0;
            for (i = 0, bit = 1; i < it->c9B; i++, bit *= 2) {
                if ((cur & bit) == 0 && fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 0) != 0) break;
            }
            if (i == it->c9B) return 0;
        } else if (fl & 0x400) {
            TXT_State* s4 = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
            cur = (s4 != NULL) ? s4->flags : (unsigned long)-1;
            if (cur == (unsigned long)-1) cur = 0;
            for (i = 0, bit = 1; i < it->c9B; i++, bit *= 2) {
                if ((cur & bit) == 0 && fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 0) != 0) break;
            }
            if (i == it->c9B) return 0;
        } else if (fl & 0x10) {
            TXT_State* s5 = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
            cur = (s5 != NULL) ? s5->flags : (unsigned long)-1;
            if (fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[(cur + 1) % it->c9B], 0) == 0) return 0;
        } else {
            for (i = 0; i < it->c9B; i++) {
                if (fn_800FD9F0(self, ctx, (TXT_tt_DialogItem_*)it->l2C[i], 0) != 0) break;
            }
            if (i == it->c9B) return 0;
        }
    }
    return 1;
}

// fn_800FDE54: refresh the state of the ref's item when its group is in the context.
extern "C" void fn_800FDE54(TXT* self, TXT_DialogCtx* ctx, TXT_Ref* ref) {
    if (fn_800FC3E8(ctx, ref->groupId) != 0) {
        TXT_tt_DialogItem_* it = self->ItemGetPointer(ref->key);
        if (it != NULL) {
            TXT_State* st = (TXT_State*)fn_80025A9C(&lbl_804B2954, it->key, 0);
            float v = (st != NULL) ? st->time : 0.0f;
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

// ---- The unit's globals (original unit TXT_dialog.cpp). Their construction is the static initializer
// __sinit_\TXT_dialog_cpp (0x800FDEF0): TOOsarray::TOOsarray() (still unnamed fn_80025884 in the target) on each
// map, registered with __dt__9TOOsarrayFv. The original pools the unit's .bss (one base lbl_804B2948:
// chain +0x0, state map +0xC, chain +0x28, item map +0x34).
// NOTE: the compiler names the initializer after this file (__sinit_\SKL_800FC3E8_cpp); `check` scores it against
// __sinit_\TXT_dialog_cpp through tools/sinit_map.json.
// NONMATCHING: 97.9% (sinit) logic verified, code identical; only symbol NAMES differ: the TOOsarray ctor (__ct__9TOOsarrayFv here,
// fn_80025884 in the target) and the pooled .bss base (section symbol here, lbl_804B2948 in the target).
#pragma pool_data on
TOOsarray lbl_804B2954;                      // per-item state map (TXT_StateNode)
TOOsarray lbl_804B297C;                      // dialog item map
// (pool_data stays on to the end of the unit: the initializer is generated there.)
