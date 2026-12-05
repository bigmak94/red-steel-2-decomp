// Engine: SKL (skeleton) script natives and the SKL instance allocator, 0x800F7FE4-0x800F8B98 (packet D0469).
// Script natives: SCR_eval_TYPE_* push the argument block of one VM type on the pointer stacks (lbl_8054DE18 /
// lbl_8054DE1C, count lbl_8054DE24, byte offset lbl_8054DE20) and return the end of that block.
// Instances: a 0xA0-byte SKL record from the engine heap; the K3D graphic instance (stride 0xB8, pool lbl_8054DE48)
// and the BV_OOBox (stride 0x28, pool lbl_8054DB48) are taken from BVPool_ pages.
#include "LyN/lyn.h"

struct BV_BoundingVolume;
struct BV_OOBox;
struct MTH_tt_Box;
struct K3D_GraphicInstance { void SetBV(BV_BoundingVolume* bv); };

// Pool types (same layout as ACT_801852A0.cpp): BVPool_ is a TOOvector of pages; PoolHeader is one page.
template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long n;          // 0x04 items in the page
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
    };
};
struct BVPool_ {
    void** data;                  // 0x00
    unsigned long count;          // 0x04
    unsigned long max;            // 0x08
    unsigned long n;              // 0x0C items per new page
    unsigned long align;          // 0x10
};
struct SKL_PoolHdr_ { unsigned long head; unsigned long n; unsigned long used; char* items; };

extern void* lbl_8054DD84;                       // universe
extern void* lbl_8054DDF0;                       // script context
extern char lbl_804A807C[0x480];                 // engine heap
extern char lbl_8044CBE8[];                      // SKL vtable
extern char lbl_8044CB98[];                      // K3D graphic instance vtable
extern BVPool_* lbl_8054DB48;                    // BV_OOBox pool
extern BVPool_* lbl_8054DE48;                    // K3D graphic instance pool
extern char* lbl_8054DE18;                       // VM pointer stack: byte base
extern char** lbl_8054DE1C;                      // VM pointer stack: slot array
extern long lbl_8054DE20;                        // VM stack: byte offset of the top
extern long lbl_8054DE24;                        // VM stack: slot count

void SCR_PushE(void* p, unsigned long size);
extern "C" long fn_8007E2C0();                   // VM pop long
extern "C" void fn_8007E434(long v);             // VM push long
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" char* fn_80007368(void* heap);        // heap entry lookup; +0x24 = user word
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* user);
extern "C" void* fn_80040610(void* heap, void* p, unsigned long size, unsigned long align);
extern "C" void fn_80120F20(void* self);
extern "C" void fn_80025028(void* self);
extern "C" void fn_80264780(void* inst, unsigned long v);
extern "C" long fn_800179D0(void* pool, unsigned long n);
extern "C" MTH_tt_Vector3* fn_80017540(void* v, float x, float y, float z);
extern "C" void* __ct__8BV_OOBoxFRC10MTH_tt_Box(void* self, const MTH_tt_Box* b);

struct SKL {
    void* vt;                    // 0x00 (lbl_8044CBE8)
    char p04[0x06];
    unsigned short u0A;          // 0x0A (6)
    char p0C[0x0C];
    void* o18;                   // 0x18: owner object
    unsigned long u1C;
    unsigned long u20;           // 0x20
    char arr24[0x28];            // 0x24: TOOarr (fn_80025028)
    unsigned short u4C;          // 0x4C
    char p4E[0x02];
    unsigned long u50;
    unsigned long u54;
    unsigned long u58;
    unsigned long u5C;
    unsigned long u60;
    unsigned long u64;
    unsigned long u68;
    unsigned long u6C;
    unsigned long u70;
    unsigned char b74[5];        // 0x74: per-level bytes
    char p79[0x03];
    unsigned long p7C[5];        // 0x7C: per-level words
    unsigned char b90;           // 0x90
    char p91[0x03];
    void* inst94;                // 0x94: K3D graphic instance
    void* u98;                   // 0x98
    unsigned long u9C;           // 0x9C

    void* po_GetNewInstance(OBJ* o, MDF* m);
};

struct SKL_Ctx_ { char p0[0x23804]; char* p23804; char p23808[4]; unsigned long cur; unsigned long next; };
struct SKL_Uni_ { char p0[0x0C]; char* p0c; };
struct SKL_Tab_ { char p0[0x124]; long* p124; };
struct SKL_HeapEnt_ { char p0[0x20]; unsigned long n20; unsigned long n24; };
struct SKL_Box_ { char p0[0x0C]; MTH_tt_Vector3 min; MTH_tt_Vector3 max; };

// Script native: pops value, index and a table owner; owner->p124[index] = value. Takes the NET-style handle first.
extern "C" char* fn_800F7FE4(char* pc) {
#define SKL_CTX ((SKL_Ctx_*)lbl_8054DDF0)
    unsigned long v = SKL_CTX->cur;
    if (v & 1) {
        if (v & 0x10000) {
            SKL_Uni_* u = (SKL_Uni_*)lbl_8054DD84;
            SKL_CTX->cur = fn_80076DE4(u, u->p0c + 0x18, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        } else {
            SKL_CTX->cur = fn_80076DE4(lbl_8054DD84, SKL_CTX->p23804 + 0x2c, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        }
    }
    SKL_CTX->cur = SKL_CTX->next;
#undef SKL_CTX
    long index;
    long value;
    value = fn_8007E2C0();
    index = fn_8007E2C0();
    SKL_Tab_* t = (SKL_Tab_*)fn_8007E2C0();
    t->p124[index] = value;
    return pc + 4;
}

// Script native eval for the string type: stores the data pointer on the pointer stacks.
// NONMATCHING: 87.6% stack-slot stores and reloads scheduled differently (logic verified)
char* SCR_eval_TYPE_string(unsigned long* p) {
    *(char**)(lbl_8054DE18 + lbl_8054DE20) = (char*)p + 8;
    long count = lbl_8054DE24;
    char* slot = lbl_8054DE18 + lbl_8054DE20;
    long next = count + 1;
    lbl_8054DE1C[count] = slot;
    lbl_8054DE24 = next;
    lbl_8054DE20 = lbl_8054DE20 + 4;
    char* end = (char*)p + p[1] * 4;
    return end + 8;
}

char* SCR_eval_TYPE_4(unsigned long* p) {
    SCR_PushE((char*)p + 4, 4);
    return (char*)p + 8;
}

char* SCR_eval_TYPE_4X2(unsigned long* p) {
    SCR_PushE((char*)p + 4, 4);
    SCR_PushE((char*)p + 8, 4);
    return (char*)p + 0xc;
}

char* SCR_eval_TYPE_4X3(unsigned long* p) {
    SCR_PushE((char*)p + 4, 4);
    SCR_PushE((char*)p + 8, 4);
    SCR_PushE((char*)p + 0xc, 4);
    return (char*)p + 0x10;
}

char* SCR_eval_TYPE_4X4(unsigned long* p) {
    SCR_PushE((char*)p + 4, 4);
    SCR_PushE((char*)p + 8, 4);
    SCR_PushE((char*)p + 0xc, 4);
    SCR_PushE((char*)p + 0x10, 4);
    return (char*)p + 0x14;
}

char* SCR_eval_TYPE_matrix44(unsigned long* p) {
    SCR_PushE((char*)p + 4, 0x40);
    return (char*)p + 0x44;
}

char* SCR_eval_TYPE_dynarray(unsigned long* p) {
    SCR_PushE((char*)p + 4, 0x14);
    return (char*)p + 0x18;
}

char* SCR_eval_TYPE_vector(unsigned long* p) {
    SCR_PushE((char*)p + 4, 0xc);
    return (char*)p + 0x10;
}

char* SCR_eval_TYPE_vector4(unsigned long* p) {
    SCR_PushE((char*)p + 4, 0x10);
    return (char*)p + 0x14;
}

char* SCR_eval_TYPE_stock(unsigned long* p) {
    SCR_PushE((char*)p + 4, 0x8c);
    return (char*)p + 0x90;
}

char* SCR_eval_TYPE_gmat(unsigned long* p) {
    SCR_PushE((char*)p + 4, 0x48);
    return (char*)p + 0x4c;
}

char* SCR_eval_TYPE_trigger(unsigned long* p) {
    SCR_PushE((char*)p + 4, 0xe0);
    return (char*)p + 0xe4;
}

char* SCR_eval_TYPE_signal(unsigned long* p) {
    SCR_PushE((char*)p + 4, 0x54);
    return (char*)p + 0x58;
}

char* SCR_eval_TYPE_datasetref(unsigned long* p) {
    SCR_PushE((char*)p + 4, 0x40);
    return (char*)p + 0x44;
}

char* SCR_eval_TYPE_rule(unsigned long* p) {
    SCR_PushE((char*)p + 4, 0x44);
    return (char*)p + 0x48;
}

char* SCR_eval_TYPE_comlinkid(unsigned long* p) {
    SCR_PushE((char*)p + 4, 8);
    return (char*)p + 0xc;
}

char* SCR_eval_TYPE_Buffer(unsigned long* p) {
    SCR_PushE((char*)p + 4, 8);
    return (char*)p + 0xc;
}

char* SCR_eval_TYPE_FixedBuffer(unsigned long* p) {
    SCR_PushE((char*)p + 4, 0xc);
    return (char*)p + 0x10;
}

extern "C" void fn_800F8B98(SKL* self, unsigned long idx, unsigned long flag);
extern "C" void* fn_800F8A88(SKL_PoolHdr_* p);
extern "C" long fn_800F8AC8(BVPool_* v, unsigned long n);
extern "C" void fn_800F8B4C(BVPool_* v, unsigned long n);

// SKL constructor: base init, vtable, heap index stacks, zeroed per-level state.
// NONMATCHING: 98.4% heap index-stack store order (logic verified)
extern "C" SKL* fn_800F851C(SKL* self) {
    fn_80120F20(self);
    self->vt = lbl_8044CBE8;
    fn_80025028(self->arr24);
    self->u0A = 6;
    SKL_HeapEnt_* h = (SKL_HeapEnt_*)fn_80007368(lbl_804A807C);
    unsigned long one = 1;
    h->n24 = one;
    unsigned long n = h->n20;
    unsigned long k = n + 1;
    h->n20 = k;
    *(unsigned long*)((char*)h + k * 4) = one;
    self->u9C = 0;
    self->u4C = 0;
    self->u50 = 0;
    self->u54 = 0;
    self->u20 = 0;
    self->u5C = 0;
    self->u58 = 0;
    fn_800F8B98(self, n, 1);
    h = (SKL_HeapEnt_*)fn_80007368(lbl_804A807C);
    unsigned long c = h->n20;
    if (c == 0) {
        h->n24 = 0;
        h->n20 = -1;
    } else {
        unsigned long t = c - 1;
        h->n20 = t;
        h->n24 = ((unsigned long*)h)[t];
    }
    self->u98 = 0;
    unsigned long i;
    self->u60 = 0;
    self->u64 = 0;
    self->u68 = 0;
    self->u6C = 0;
    self->u70 = 0;
    self->b90 = 0;
    for (i = 0; i < 5; i++) {
        self->b74[i] = 0;
        self->p7C[i] = 0;
    }
    self->inst94 = 0;
    return self;
}

// Allocates or reuses an SKL record for owner o and attaches a K3D graphic instance plus a BV_OOBox to it.
// NONMATCHING: 86.8% pool-loop register allocation and page init layout (logic follows the asm)
extern "C" SKL* fn_800F8644(OBJ* o, SKL* reuse) {
    SKL* s;
    if (reuse != 0) {
        s = reuse;
    } else {
        char* e = fn_80007368(lbl_804A807C);
        s = (SKL*)fn_800400DC(lbl_804A807C, 0xA0, *(void**)(e + 0x24));
        if (s != 0) {
            s = fn_800F851C(s);
        }
    }
    s->o18 = o;
    SKL_Box_ box;
    fn_80017540(&box.min, -1.0f, -1.0f, -1.0f);
    fn_80017540(&box.max, 1.0f, 1.0f, 1.0f);

    // K3D graphic instance: a free slot of pool lbl_8054DE48, else a new page.
    BVPool_* pool = lbl_8054DE48;
    void* inst;
    unsigned long i;
    for (i = 0; i < pool->count; i++) {
        inst = fn_800F8A88((SKL_PoolHdr_*)pool->data[i]);
        if (inst != 0) {
            goto have_inst;
        }
    }
    {
        unsigned long a = pool->align;
        unsigned long rem = 0x10 - (0x10 / a) * a;
        unsigned long off = 0x10 + (rem != 0 ? a - rem : 0);
        unsigned long total = off + pool->n * 0xb8;
        char* e = fn_80007368(lbl_804A807C);
        char* page = (char*)fn_800401B0(lbl_804A807C, total, a, *(void**)(e + 0x24));
        if (page != 0) {
            SKL_PoolHdr_* pg = (SKL_PoolHdr_*)page;
            pg->head = 0;
            pg->n = pool->n;
            pg->used = 0;
            char* items = page + off;
            if (items != 0) {
                pg->items = items;
            } else {
                pg->items = page + 0x10;
            }
            char* it = pg->items;
            unsigned long m = pool->n - 1;
            long j = 0;
            if (m != 0) {
                do {
                    ((long*)it)[0] = j + 1;
                    it += 0xb8;
                    j++;
                } while (--m != 0);
            }
            ((long*)it)[0] = -1;
        }
        long ok = 1;
        if (pool->data == 0 || pool->count == pool->max) {
            unsigned long mx = pool->max;
            unsigned long nm = (mx * 3) / 2 + 4;
            if (nm > mx * 2) {
                nm = mx * 2;
            }
            if (nm < 4) {
                nm = 4;
            }
            ok = fn_800F8AC8(pool, nm);
        }
        if (ok) {
            pool->data[pool->count] = page;
            fn_800F8B4C(pool, pool->count + 1);
        }
        inst = fn_800F8A88((SKL_PoolHdr_*)pool->data[pool->count - 1]);
    }
have_inst:
    if (inst != 0) {
        fn_80264780(inst, 0x100);
        ((unsigned long*)inst)[0] = (unsigned long)lbl_8044CB98;
    }
    s->inst94 = inst;

    // BV_OOBox: a free slot of pool lbl_8054DB48 (po_AllocItem), else a new page.
    BVPool_* bpool = lbl_8054DB48;
    BV_OOBox* item;
    for (i = 0; i < bpool->count; i++) {
        item = ((TOOdynpool<BV_OOBox>::PoolHeader*)bpool->data[i])->po_AllocItem();
        if (item != 0) {
            goto have_item;
        }
    }
    {
        unsigned long a = bpool->align;
        unsigned long rem = 0x10 - (0x10 / a) * a;
        unsigned long off = 0x10 + (rem != 0 ? a - rem : 0);
        unsigned long total = off + bpool->n * 0x28;
        char* e = fn_80007368(lbl_804A807C);
        char* page = (char*)fn_800401B0(lbl_804A807C, total, a, *(void**)(e + 0x24));
        if (page != 0) {
            SKL_PoolHdr_* pg = (SKL_PoolHdr_*)page;
            pg->head = 0;
            pg->n = bpool->n;
            pg->used = 0;
            char* items = page + off;
            if (items != 0) {
                pg->items = items;
            } else {
                pg->items = page + 0x10;
            }
            char* it = pg->items;
            unsigned long m = bpool->n - 1;
            long j = 0;
            if (m != 0) {
                do {
                    ((long*)it)[0] = j + 1;
                    it += 0x28;
                    j++;
                } while (--m != 0);
            }
            ((long*)it)[0] = -1;
        }
        long ok = 1;
        if (bpool->data == 0 || bpool->count == bpool->max) {
            unsigned long mx = bpool->max;
            unsigned long nm = (mx * 3) / 2 + 4;
            if (nm > mx * 2) {
                nm = mx * 2;
            }
            if (nm < 4) {
                nm = 4;
            }
            ok = fn_800179D0(bpool, nm);
        }
        if (ok) {
            bpool->data[bpool->count] = page;
            unsigned long cnt = bpool->count + 1;
            if (cnt > bpool->max) {
                fn_800179D0(bpool, cnt);
            }
            bpool->count = cnt;
        }
        item = ((TOOdynpool<BV_OOBox>::PoolHeader*)bpool->data[bpool->count - 1])->po_AllocItem();
    }
have_item:
    BV_OOBox* bv = item;
    if (item != 0) {
        bv = (BV_OOBox*)__ct__8BV_OOBoxFRC10MTH_tt_Box(item, (const MTH_tt_Box*)&box);
    }
    ((K3D_GraphicInstance*)s->inst94)->SetBV((BV_BoundingVolume*)bv);
    unsigned long* bvw = (unsigned long*)bv;
    bvw[3] = bvw[3] - 1;
    return s;
}

// Free-list allocator of pool items (stride 0xB8): pops the head index, returns the item.
// NONMATCHING: 98.8% load order of the item fields
extern "C" void* fn_800F8A88(SKL_PoolHdr_* p) {
    unsigned long head = p->head;
    if (head == 0xFFFFFFFF) {
        return 0;
    }
    unsigned long off = head * 0xb8;
    char* items = p->items;
    unsigned long used = p->used;
    char* e = items + off;
    unsigned long nu = used + 1;
    p->head = ((long*)e)[0];
    p->used = nu;
    return e;
}

// Grows a pointer/index array (BVPool_ layout): clamps count, reallocates to n entries.
extern "C" long fn_800F8AC8(BVPool_* v, unsigned long n) {
    if (n != v->max) {
        if (v->count > n) {
            v->count = n;
        }
        void* d = fn_80040610(lbl_804A807C, v->data, n * 4, 0x10);
        if (n != 0 && d == 0) {
            return 0;
        }
        v->data = (void**)d;
        v->max = n;
    }
    return 1;
}

// Sets the element count of a BVPool_, growing its capacity first when needed.
extern "C" void fn_800F8B4C(BVPool_* v, unsigned long n) {
    if (n > v->max) {
        fn_800F8AC8(v, n);
    }
    v->count = n;
}

// SKL::po_GetNewInstance(OBJ*, MDF*): forwards to the allocator (the this pointer is not used).
void* SKL::po_GetNewInstance(OBJ* o, MDF* m) {
    return fn_800F8644(o, (SKL*)m);
}
