// SCR communication links (SCR_com), engine 0x800CB680-0x800CC730 (packet D0410).
// Two link channel tables of 0x80 records each: lbl_804AEF48 (table A, stamps have the MSB set) and
// lbl_804B0B58 (table B). A channel holds an array of links (stride 0x2C), an active list, a free list and
// a TOOsarray of pairs sorted by their float key. A link is referenced by a ComLinkID (channel, slot, stamp).
#include "LyN/lyn.h"

struct SCR_tt_ComLinkID_ {
    unsigned short head;           // +0x00: high byte = dead marker (0xff), low byte = channel index (< 0x80)
    unsigned short index;          // +0x02: slot in the channel's link array
    unsigned long stamp;           // +0x04: generation stamp; MSB set = table A
};

struct SCR_tt_ComPair_ {
    SCR_tt_ComLinkID_ idB;         // +0x00: ID of the link B (GetComLinkP(this))
    SCR_tt_ComLinkID_ idA;         // +0x08: ID of the link A
    SCR_tt_ComPair_* next;         // +0x10: next pair in a link's pending list
    float f14;                     // +0x14: timer of link B
    float f18;                     // +0x18: attenuation (1 / (0.01 + d^2)) or -1 as an int
};

struct MDF;
struct OBJ { MTH_tt_Vector3* pt_GetTranslation(unsigned long); };
struct MDF { void CallCallback(unsigned long, void*); };

struct SCR_tt_ComLink_ {
    SCR_tt_ComLinkID_ id;          // +0x00 (copied by SCR_InitLinkID)
    void* p8;                      // +0x08: MDF* / OBJ-holding object (callback target)
    unsigned long tag;             // +0x0C
    unsigned long p10;             // +0x10
    SCR_tt_ComPair_* pair;         // +0x14
    SCR_tt_ComPair_* sub;          // +0x18: pending pair list
    SCR_tt_ComLink_* next;         // +0x1C: active or free list
    unsigned short limit;          // +0x20
    unsigned short flags;          // +0x22: bit 0 = seen this update, bit 1 = dead
    float timer;                   // +0x24
    unsigned long value;           // +0x28
};

class TOOsarray {
public:
    void SetFastMode(unsigned long mode);
    void* data;                    // +0x00
    unsigned long stride;          // +0x04
    char pad08[4];
    unsigned long count;           // +0x0C
    char pad10[4];
    unsigned long fastMode;        // +0x14
    unsigned long isFloat;         // +0x18
    unsigned long limit;           // +0x1C
};

struct SCR_tt_ComChannel_ {
    unsigned short count;          // +0x00
    unsigned short cap;            // +0x02
    unsigned short grow;           // +0x04
    unsigned short flags;          // +0x06: bit 0 = updated this frame
    SCR_tt_ComLink_* links;        // +0x08
    SCR_tt_ComLink_* active;       // +0x0C
    SCR_tt_ComLink_* freeList;     // +0x10
    unsigned long stamp;           // +0x14
    TOOsarray sarr;                // +0x18
};

struct SCR_tt_ComSortEntry_ { unsigned long key; SCR_tt_ComPair_* pair; };

struct SCR_ComCbInfo_ {
    unsigned long result;          // +0x00
    unsigned long value;           // +0x04
    unsigned long chan;            // +0x08
    char pad0C[8];
    float f14;                     // +0x14
    char pad18[0x24];
    unsigned long owner;           // +0x3C
    char pad40[0x4C];
};                                 // 0x8C bytes

extern SCR_tt_ComChannel_ lbl_804AEF48[0x80];
extern SCR_tt_ComChannel_ lbl_804B0B58[0x80];
extern char lbl_804A807C[0x480];                  // engine heap
extern SCR_ComCbInfo_ lbl_804AEEB0;
extern float lbl_8054DBB8;                        // frame dt

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_800403C4(void* heap, void* p);                    // heap free
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size); // heap realloc
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void fn_80025120(void* p);
extern "C" void fn_800258C0(void* p, unsigned long size, unsigned long count, unsigned long zero);
extern "C" void fn_80025170(void* p);
extern "C" void fn_80025B18(void* table, long key, void* entry);
extern "C" long fn_8007E2C0();
extern "C" float fn_8007F238();
extern "C" unsigned long fn_80076DE4(void* universe, void* list, unsigned long v, unsigned short n);
extern void* lbl_8054DDF0;
extern void* lbl_8054DD84;
extern unsigned long lbl_8054DE20;
extern unsigned long lbl_8054DE24;
extern unsigned long* lbl_8054DE1C;

long SCR_ComLinkIDIsValid(SCR_tt_ComLinkID_* id, unsigned long checkChannel);
SCR_tt_ComLink_* SCR_GetComLinkP(SCR_tt_ComLinkID_* id);
SCR_tt_ComLink_* SCR_GetComLinkP_nochannel(SCR_tt_ComLinkID_* id);
long SCR_b_LinkIsValid(SCR_tt_ComLink_* l);
void SCR_InitLinkID(SCR_tt_ComLink_* l, SCR_tt_ComLinkID_* id);
void SCR_ComKillLink(SCR_tt_ComLink_* l);
void SCR_ComUpdateDecide(unsigned long chan);
void SCR_ComReinit();
extern "C" SCR_tt_ComLink_* fn_800CBAFC(float timer, void* owner, SCR_tt_ComChannel_* table, SCR_tt_ComLinkID_* id,
                                        unsigned long chan, unsigned long limit, unsigned long value);
extern "C" void* fn_800CC538(long n);

// ---- 0x800CB680: SCR_ComFirstInit()
void SCR_ComFirstInit() {
    memset(lbl_804AEF48, 0, 0x1C00);
    memset(lbl_804B0B58, 0, 0x1C00);
    SCR_ComReinit();
}

// ---- 0x800CB6C8: SCR_ComReinit()
// NONMATCHING: 90.0% register allocation of the loop counters and base pointers (control flow and calls match)
void SCR_ComReinit() {
    for (unsigned long i = 0; i < 0x80; i++) {
        SCR_tt_ComChannel_* b = &lbl_804B0B58[i];
        for (unsigned long k = 0; k < b->count; k++) {
            fn_800403C4(lbl_804A807C, b->links[k].pair);
        }
        for (unsigned long k = 0; k < lbl_804AEF48[i].count; k++) {
            SCR_tt_ComPair_* p = lbl_804AEF48[i].links[k].sub;
            while (p != 0) {
                SCR_tt_ComPair_* nx = p->next;
                fn_800403C4(lbl_804A807C, p);
                p = nx;
            }
        }
        SCR_tt_ComChannel_* a = &lbl_804AEF48[i];
        fn_800403C4(lbl_804A807C, a->links);
        fn_800403C4(lbl_804A807C, b->links);
        TOOsarray* s = &a->sarr;
        fn_80025120(s);
        memset(a, 0, 0x38);
        memset(b, 0, 0x38);
        fn_800258C0(s, 4, 0x64, 0);
        s->SetFastMode(1);
        a->sarr.isFloat = 1;
        a->grow = 200;
        b->grow = 200;
    }
}

// ---- 0x800CB81C: SCR_ComLinkIDIsValid(id, checkChannel)
// NONMATCHING: 98.5% the first table's stamp test is laid out as a shared-tail branch (one extra b)
long SCR_ComLinkIDIsValid(SCR_tt_ComLinkID_* id, unsigned long checkChannel) {
    if (id == 0) return 0;
    if (id->head == 0) return 0;
    if (checkChannel != 0 && (id->head & 0xFF) >= 0x80) return 0;
    SCR_tt_ComLink_* l;
    if (id->stamp & 0x80000000) {
        if (id->index >= lbl_804AEF48[id->head & 0xFF].count) return 0;
        l = &lbl_804AEF48[id->head & 0xFF].links[id->index];
        if (id->stamp != l->id.stamp) return 0;
    } else {
        if (id->index >= lbl_804B0B58[id->head & 0xFF].count) return 0;
        l = &lbl_804B0B58[id->head & 0xFF].links[id->index];
        if (id->stamp != l->id.stamp) return 0;
    }
    if (l->flags & 2) return 0;
    return 1;
}

// ---- 0x800CB9CC: SCR_GetComLinkP(id)
SCR_tt_ComLink_* SCR_GetComLinkP(SCR_tt_ComLinkID_* id) {
    if (SCR_ComLinkIDIsValid(id, 1) == 0) return 0;
    if (id->stamp & 0x80000000) {
        return &lbl_804AEF48[id->head & 0xFF].links[id->index];
    }
    return &lbl_804B0B58[id->head & 0xFF].links[id->index];
}

// ---- 0x800CB928: SCR_GetComLinkP_nochannel(id)
SCR_tt_ComLink_* SCR_GetComLinkP_nochannel(SCR_tt_ComLinkID_* id) {
    if (SCR_ComLinkIDIsValid(id, 0) == 0) return 0;
    if (id->stamp & 0x80000000) {
        return &lbl_804AEF48[id->head & 0xFF].links[id->index];
    }
    return &lbl_804B0B58[id->head & 0xFF].links[id->index];
}

// ---- 0x800CBA70: SCR_b_LinkIsValid(link)
long SCR_b_LinkIsValid(SCR_tt_ComLink_* l) {
    if (l == 0) return 0;
    SCR_tt_ComPair_* p = l->pair;
    if (p == 0) return 0;
    if (p->f14 > 0.0f) return 1;
    SCR_tt_ComLink_* other = SCR_GetComLinkP((SCR_tt_ComLinkID_*)p);
    float t = other->timer;
    return t == 0.0f;
}

// ---- 0x800CBAE0: SCR_InitLinkID(link, id)
void SCR_InitLinkID(SCR_tt_ComLink_* l, SCR_tt_ComLinkID_* id) {
    id->head = l->id.head;
    id->index = l->id.index;
    id->stamp = l->id.stamp;
}

// ---- 0x800CBAFC: append or reuse a link in a channel (returns the link)
// NONMATCHING: 92.0% the target keeps a dead l = 0 init and orders the free-list load differently; logic matches
extern "C" SCR_tt_ComLink_* fn_800CBAFC(float timer, void* owner, SCR_tt_ComChannel_* table, SCR_tt_ComLinkID_* id,
                                        unsigned long chan, unsigned long limit, unsigned long value) {
    if (SCR_ComLinkIDIsValid(id, 1)) {
        SCR_tt_ComLink_* l = SCR_GetComLinkP(id);
        l->flags = l->flags & ~1;
        l->value = value;
        return l;
    }
    SCR_tt_ComLink_* l = 0;
    SCR_tt_ComChannel_* ch = &table[chan];
    if (ch->freeList != 0) {
        l = ch->freeList;
        ch->freeList = l->next;
    } else if (ch->count == ch->cap && ch->count == 0) {
        ch->cap = (unsigned short)(ch->cap + ch->grow);
        ch->links = (SCR_tt_ComLink_*)fn_800404E8(lbl_804A807C, ch->links, ch->cap * 0x2C);
        memset(&ch->links[ch->count], 0, (ch->cap - ch->count) * 0x2C);
        // the target repeats the append tail after the realloc (tail duplicated by the compiler)
        unsigned short old = ch->count;
        ch->count = (unsigned short)(old + 1);
        l = &ch->links[old];
        l->id.index = (unsigned short)(ch->count - 1);
    } else {
        unsigned short old = ch->count;
        ch->count = (unsigned short)(old + 1);
        l = &ch->links[old];
        l->id.index = (unsigned short)(ch->count - 1);
    }
    unsigned long st = ch->stamp;
    l->id.stamp = st;
    ch->stamp = st + 1;
    if (table == lbl_804AEF48) {
        l->id.stamp = l->id.stamp | 0x80000000;
    }
    l->id.head = (unsigned short)chan;
    l->next = ch->active;
    l->limit = (unsigned short)limit;
    l->timer = timer;
    l->p8 = owner;
    l->flags = 0;
    l->value = value;
    l->tag = 0;
    ch->active = l;
    SCR_InitLinkID(l, id);
    return l;
}

// ---- 0x800CBCC8: SCR_ComKillLink(link)
void SCR_ComKillLink(SCR_tt_ComLink_* l) {
    if (l->pair != 0) {
        SCR_tt_ComLink_* a = SCR_GetComLinkP((SCR_tt_ComLinkID_*)((char*)l->pair + 8));
        SCR_tt_ComLink_* b = SCR_GetComLinkP((SCR_tt_ComLinkID_*)l->pair);
        fn_800403C4(lbl_804A807C, a->pair);
        a->pair = 0;
        b->pair = 0;
    }
}

// ---- 0x800CBD30: SCR_ComUpdateDecide(chan)
// NONMATCHING: 87.9% kill blocks and pair update order match; register allocation and tail layout differ
void SCR_ComUpdateDecide(unsigned long chan) {
    SCR_tt_ComChannel_* a = &lbl_804AEF48[chan];
    if (a->sarr.count == 0) return;
    a->sarr.SetFastMode(0);
    long i = (long)a->sarr.count - 1;
    for (; i >= 0; i--) {
        SCR_tt_ComSortEntry_* e = (SCR_tt_ComSortEntry_*)((char*)a->sarr.data + i * a->sarr.stride);
        SCR_tt_ComPair_* pr = e->pair;
        if ((pr->idB.head & 0xFF00) != 0) {
            fn_800403C4(lbl_804A807C, pr);
            continue;
        }
        SCR_tt_ComLink_* la = SCR_GetComLinkP(&pr->idA);
        if (la == 0 || la->sub == 0) {
            fn_800403C4(lbl_804A807C, pr);
            continue;
        }
        SCR_tt_ComLink_* lb = SCR_GetComLinkP(&pr->idB);
        if (lb == 0) {
            fn_800403C4(lbl_804A807C, pr);
            continue;
        }
        if (SCR_b_LinkIsValid(lb) || SCR_b_LinkIsValid(la)) {
            fn_800403C4(lbl_804A807C, pr);
            continue;
        }
        SCR_tt_ComPair_* keep = pr;
        if (la->pair != 0 && SCR_GetComLinkP((SCR_tt_ComLinkID_*)((char*)la->pair + 8)) == lb) {
            keep = la->pair;
        } else {
            SCR_ComKillLink(la);
            SCR_ComKillLink(lb);
            la->pair = pr;
            lb->pair = pr;
        }
        la->pair->f14 = lb->timer;
        la->pair->f18 = keep->f18;
    }
    for (SCR_tt_ComLink_* l = lbl_804AEF48[chan].active; l != 0; l = l->next) {
        l->sub = 0;
    }
    fn_80025170(&lbl_804AEF48[chan].sarr);
    lbl_804AEF48[chan].sarr.SetFastMode(1);
}

// ---- 0x800CBEE8: SCR_ComUpdate()
// NONMATCHING: 86.3% control flow and all calls match the asm; register allocation, one extra block layout and the reload of dz differ
void SCR_ComUpdate() {
    memset(&lbl_804AEEB0, 0, 0x8C);
    for (unsigned long chan = 0; chan < 0x80; chan++) {
        SCR_tt_ComChannel_* b = &lbl_804B0B58[chan];
        SCR_tt_ComChannel_* a = &lbl_804AEF48[chan];
        SCR_tt_ComLink_* prev = 0;
        SCR_tt_ComLink_* link = b->active;
        while (link != 0) {
            SCR_tt_ComLink_* next = link->next;
            if (link->flags & 1) {
                SCR_ComKillLink(link);
                if (prev != 0) {
                    prev->next = link->next;
                } else {
                    b->active = link->next;
                }
                link->next = b->freeList;
                link->flags = (unsigned short)(link->flags | 2);
                b->freeList = link;
                link = next;
                continue;
            }
            link->flags = (unsigned short)(link->flags | 1);
            prev = link;
            SCR_tt_ComPair_* pair = link->pair;
            int skip = 0;
            if (pair != 0) {
                if (link->timer <= 0.0f) {
                    skip = 1;
                } else if (pair->f14 > 0.0f) {
                    pair->f14 = pair->f14 - lbl_8054DBB8;
                    if (pair->f14 > 0.0f) skip = 1;
                }
            }
            if (!skip) {
                SCR_tt_ComLink_* aLink = a->active;
                unsigned long counter = 0;
                while (aLink != 0) {
                    SCR_tt_ComLink_* nextA = aLink->next;
                    if (link->tag != 0 && (unsigned long)aLink->p8 != link->tag) {
                        aLink = nextA;
                        continue;
                    }
                    if (aLink->pair != 0 && SCR_b_LinkIsValid(
                            SCR_GetComLinkP((SCR_tt_ComLinkID_*)aLink->pair))) {
                        link->p10 = (unsigned long)SCR_GetComLinkP(
                            (SCR_tt_ComLinkID_*)aLink->pair)->p8;
                        aLink = nextA;
                        continue;
                    }
                    SCR_tt_ComPair_* node = aLink->sub;
                    int found = 0;
                    while (node != 0) {
                        if (SCR_GetComLinkP_nochannel((SCR_tt_ComLinkID_*)node) == link) {
                            found = 1;
                            break;
                        }
                        node = node->next;
                    }
                    int go = 1;
                    if (found) {
                        if (*(unsigned long*)&node->f18 != 0xFFFFFFFF) go = 0;
                    } else {
                        unsigned long* t = fn_802CC540(0);
                        unsigned long idx = 0;
                        if (t != 0) idx = t[*(unsigned long*)(lbl_804A807C + 0x388)];
                        void* user = *(void**)(lbl_804A807C + idx * 0x2C + 0x3C);
                        node = (SCR_tt_ComPair_*)fn_800400DC(lbl_804A807C, 0x1C, user);
                        SCR_InitLinkID(aLink, (SCR_tt_ComLinkID_*)((char*)node + 8));
                        SCR_InitLinkID(link, (SCR_tt_ComLinkID_*)node);
                    }
                    if (go) {
                        counter++;
                        node->f14 = link->timer;
                        MTH_tt_Vector3* v1 = ((OBJ*)*(void**)((char*)aLink->p8 + 0x18))->pt_GetTranslation(1);
                        MTH_tt_Vector3* v2 = ((OBJ*)*(void**)((char*)link->p8 + 0x18))->pt_GetTranslation(1);
                        MTH_tt_Vector3 diff;
                        register const MTH_tt_Vector3* _v1 = v1;
                        register const MTH_tt_Vector3* _v2 = v2;
                        register MTH_tt_Vector3* _d = &diff;
                        register float p0;
                        register float p1;
                        register float p2;
                        register float sq;
                        asm {
                            psq_l p0, 0(_v2), 0, 0
                            psq_l p1, 0(_v1), 0, 0
                            ps_sub p0, p0, p1
                            psq_st p0, 0(_d), 0, 0
                            psq_l p2, 8(_v2), 1, 0
                            psq_l p1, 8(_v1), 1, 0
                            ps_sub p2, p2, p1
                            psq_st p2, 8(_d), 1, 0
                            ps_mul sq, p0, p0
                            ps_madd p2, p2, p2, sq
                            ps_sum0 sq, p2, sq, sq
                        }
                        node->f18 = 1.0f / (0.01f + sq);
                        SCR_ComCbInfo_* info = &lbl_804AEEB0;
                        info->f14 = node->f18;
                        info->result = 1;
                        info->value = aLink->value;
                        info->chan = aLink->id.head & 0xFF;
                        info->owner = (unsigned long)link->p8;
                        ((MDF*)aLink->p8)->CallCallback(0x3E80000, info);
                        if (info->result == 0) {
                            node->idB.head = (unsigned short)(node->idB.head | 0xFF00);
                        } else {
                            info->result = 1;
                            info->value = link->value;
                            info->chan = link->id.head & 0xFF;
                            info->owner = (unsigned long)aLink->p8;
                            ((MDF*)link->p8)->CallCallback(0x3E90000, info);
                            if (info->result == 0) {
                                node->idB.head = (unsigned short)(node->idB.head | 0xFF00);
                            }
                        }
                        if (info->result == 2) {
                            *(unsigned long*)&node->f18 = 0xFFFFFFFF;
                        } else {
                            node->f18 = info->f14;
                        }
                        a->flags = a->flags & ~1;
                        if (!found) {
                            node->next = aLink->sub;
                            aLink->sub = node;
                            fn_80025B18(&a->sarr, (long)*(unsigned long*)&node->f18, &node);
                        }
                        if ((node->idB.head & 0xFF00) != 0) {
                            SCR_ComKillLink(aLink);
                            SCR_ComKillLink(link);
                        }
                        if (counter >= link->limit) break;
                    }
                    aLink = nextA;
                }
            }
            link = next;
        }
        // second pass: the A channel's active links
        SCR_tt_ComLink_* cur = a->active;
        SCR_tt_ComLink_* prevA = 0;
        while (cur != 0) {
            SCR_tt_ComLink_* nx = cur->next;
            if (cur->flags & 1) {
                SCR_ComKillLink(cur);
                if (prevA != 0) {
                    prevA->next = cur->next;
                } else {
                    a->active = cur->next;
                }
                cur->next = a->freeList;
                cur->flags = (unsigned short)(cur->flags | 2);
                a->freeList = cur;
                for (SCR_tt_ComPair_* p = cur->sub; p != 0; p = p->next) {
                    p->idB.head = (unsigned short)(p->idB.head | 0xFF00);
                }
                cur->sub = 0;
            } else {
                cur->flags = (unsigned short)(cur->flags | 1);
                prevA = cur;
            }
            cur = nx;
        }
        if ((a->flags & 1) != 0 || (a->sarr.limit != 0 && a->sarr.count >= a->sarr.limit)) {
            SCR_ComUpdateDecide(chan);
        }
        a->flags = (unsigned short)(a->flags | 1);
    }
}

// ---- 0x800CC42C: script native (pops tag, value, chan; appends a link to table A)
// NONMATCHING: 89.3% register allocation of the pops/NET cursor loads
extern "C" char* fn_800CC42C(char* pc) {
    char* ctx = (char*)lbl_8054DDF0;
    unsigned long v = *(unsigned long*)(ctx + 0x2380C);
    if (v & 1) {
        if (v & 0x10000) {
            char* u = (char*)lbl_8054DD84;
            unsigned long c = fn_80076DE4(u, *(char**)(u + 0xC) + 0x18, (v & 0xFFFF0000) >> 17,
                                          (unsigned short)((v & 0xFFFF) >> 1));
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = c;
        } else {
            unsigned long c = fn_80076DE4(lbl_8054DD84, *(char**)(ctx + 0x23804) + 0x2C,
                                          (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = c;
        }
    }
    void* rec = (void*)*(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C);
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    long value = fn_8007E2C0();
    long chan = fn_8007E2C0();
    void* id = fn_800CC538(8);
    fn_800CBAFC(0.0f, rec, lbl_804AEF48, (SCR_tt_ComLinkID_*)id, chan, 0, value);
    return pc + 4;
}

// ---- 0x800CC538: pop a pointer from the VM pointer stack (n = bytes to drop)
extern "C" void* fn_800CC538(long n) {
    lbl_8054DE20 = lbl_8054DE20 - n;
    unsigned long c = lbl_8054DE24 - 1;
    lbl_8054DE24 = c;
    return (void*)lbl_8054DE1C[c];
}

// ---- 0x800CC560: script native (as fn_800CC42C but with a float timer, table B)
// NONMATCHING: 89.6% register allocation of the pops/NET cursor loads
extern "C" char* fn_800CC560(char* pc) {
    char* ctx = (char*)lbl_8054DDF0;
    unsigned long v = *(unsigned long*)(ctx + 0x2380C);
    if (v & 1) {
        if (v & 0x10000) {
            char* u = (char*)lbl_8054DD84;
            unsigned long c = fn_80076DE4(u, *(char**)(u + 0xC) + 0x18, (v & 0xFFFF0000) >> 17,
                                          (unsigned short)((v & 0xFFFF) >> 1));
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = c;
        } else {
            unsigned long c = fn_80076DE4(lbl_8054DD84, *(char**)(ctx + 0x23804) + 0x2C,
                                          (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = c;
        }
    }
    void* rec = (void*)*(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C);
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    long a = fn_8007E2C0();
    float timer = fn_8007F238();
    long b = fn_8007E2C0();
    long c = fn_8007E2C0();
    void* id = fn_800CC538(8);
    fn_800CBAFC(timer, rec, lbl_804B0B58, (SCR_tt_ComLinkID_*)id, c, b, a);
    return pc + 4;
}

// ---- 0x800CC67C: set the tag of a link (table B), killing it when another owner holds the tag
extern "C" void fn_800CC67C(void* owner, unsigned long tag, SCR_tt_ComLinkID_* id, unsigned long chan,
                            unsigned long limit, unsigned long value, float timer) {
    SCR_tt_ComLink_* l = fn_800CBAFC(timer, owner, lbl_804B0B58, id, chan, limit, value);
    if (l == 0) return;
    if (l->tag != 0) {
        int kill = 0;
        if (l->tag != tag) {
            kill = 1;
            SCR_ComKillLink(l);
            l->p10 = 0;
        } else {
            SCR_tt_ComPair_* p = l->pair;
            if (p != 0) {
                SCR_tt_ComLink_* o = SCR_GetComLinkP((SCR_tt_ComLinkID_*)((char*)p + 8));
                if (o != 0 && (unsigned long)o->p8 != tag) kill = 1;
            }
        }
        if (kill) {
            SCR_ComKillLink(l);
            l->p10 = 0;
        }
    }
    l->tag = tag;
}
