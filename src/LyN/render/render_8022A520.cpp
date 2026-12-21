// K3D water material (object K3D_material_WiiWater, 0x118 bytes): binding, sub-table helpers, pools.
// Pool arrays and objects come from the K3D heap lbl_804A807C (fn_8001CBD8 alloc, fn_800403C4 free).
#include "LyN/lyn.h"

extern void* lbl_8054E178;            // K3D video/render root
extern char lbl_804A807C[0x480];      // K3D heap manager

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_800403C4(void* heap, void* p);                           // free
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);               // alloc
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);
extern "C" unsigned long* fn_802CC540(long);
extern "C" void* fn_80229FE4(void* obj);                                    // constructor, returns the object
extern "C" long fn_8022BA84(void* self, void* arg, unsigned long flags);
extern "C" void fn_8022CA10(void* dst, void* src);
extern "C" void fn_8027D944(void* obj, void* arg, void* handle);
extern "C" void fn_80025230(void* ctx, void* slot);                         // release a handle slot
extern "C" void fn_8022F37C(void* p);
extern "C" long fn_80031E0C(void* p);
extern "C" void fn_8022ACD8(void* p, long v);
extern "C" void* fn_8022F27C(void* p);
extern "C" void fn_8022F498(void* p);
extern "C" unsigned long fn_8022F514(void* p);
extern "C" void fn_8022AD44(void* sub, void* self);
extern "C" void* fn_8022C26C(void* p);

struct K3D_Water_ {                    // K3D_material_WiiWater, 0x118 bytes
    void** vtbl;                       // 0x00
    char pad1[0x94 - 4];
    void* h94;                         // 0x94 handles, released by fn_8022A598
    void* h98;                         // 0x98
    char pad2[0xe4 - 0x9c];
    void* he4;                         // 0xe4
    void* he8;                         // 0xe8
};
struct K3D_Tab8_ {                     // sub-table at water+0x1c / +0x58 / +0xa4
    char pad[7];
    unsigned char count;               // +7
    void* items[1];                    // +8, 4-byte entries
};
struct K3D_NodeBase_ { long a, b, c; };   // non-polymorphic 12-byte base puts the vptr at +0xc
struct K3D_Node_ : K3D_NodeBase_ {     // item of K3D_Tab8_: its vtable pointer is at +0xc
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};
struct K3D_Pool_ {                     // growable array header (0x18 bytes)
    unsigned short a0;                 // 0x00
    unsigned short count;              // 0x02
    void** items;                      // 0x04
    unsigned long gen;                 // 0x08 generation, bumped on each resize
    unsigned long flag;                // 0x0c 1 = valid
    unsigned long w10;                 // 0x10
    unsigned long w14;                 // 0x14
};
struct K3D_Flag_ {                     // header word 0 and flags word at 0x18
    unsigned short h0;
    char pad[0x16];
    unsigned long w18;
};
struct K3D_Pair_ { unsigned long a; unsigned long b; };
struct K3D_VObj_ {                  // vptr at 0x00; slot 15 (0x3c) = 14th declared method (2 implicit dtor slots)
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void call2(void* a, void* b);
};

extern "C" void fn_8022A520(K3D_Water_* self, void* arg) {
    fn_8027D944((char*)lbl_8054E178 + 0x498, arg, self->h94);
    fn_8027D944((char*)lbl_8054E178 + 0x498, arg, self->h98);
    fn_8027D944((char*)lbl_8054E178 + 0x498, arg, self->he4);
    fn_8027D944((char*)lbl_8054E178 + 0x498, arg, self->he8);
}

extern "C" void fn_8022A598(K3D_Water_* self, void* arg) {
    if (self->h94) fn_80025230(arg, &self->h94);
    if (self->h98) fn_80025230(arg, &self->h98);
    if (self->he4) fn_80025230(arg, &self->he4);
    if (self->he8) fn_80025230(arg, &self->he8);
}

extern "C" void fn_8022A624() {
}

extern "C" void fn_8022A668(K3D_Tab8_* t) {
    for (unsigned char i = 0; i < t->count; i++) {
        K3D_Node_* n = (K3D_Node_*)t->items[i];
        n->s5();
    }
}

extern "C" void fn_8022A628(K3D_Water_* self) {
    fn_8022A668((K3D_Tab8_*)((char*)self + 0x1c));
    fn_8022A668((K3D_Tab8_*)((char*)self + 0x58));
    fn_8022A668((K3D_Tab8_*)((char*)self + 0xa4));
}

extern "C" const char* fn_8022A6CC() { return "K3D_material_WiiWater"; }
extern "C" const char* fn_8022A6D8() { return "K3D_material_WiiWater"; }
extern "C" long fn_8022A6E4() { return 0x118; }

extern "C" void* fn_8022A6EC(K3D_Water_* self, void* arg) {
    unsigned long* tab = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long idx = tab ? tab[*(unsigned long*)(heap + 0x388)] : 0;
    unsigned long user = *(unsigned long*)(heap + idx * 0x2c + 0x3c);
    void* o = fn_800400DC(heap, 0x118, user);
    if (o) o = fn_80229FE4(o);
    ((K3D_VObj_*)o)->call2(self, arg);
    return o;
}

extern "C" long fn_8022A790(K3D_Water_* self, K3D_Water_* arg, unsigned long flags) {
    if (fn_8022BA84(self, arg, flags) == 0) return 0;
    fn_8022CA10((char*)self + 0x1c, (char*)arg + 0x1c);
    fn_8022CA10((char*)self + 0x58, (char*)arg + 0x58);
    fn_8022CA10((char*)self + 0xa4, (char*)arg + 0xa4);
    return 1;
}

extern "C" K3D_Pool_* fn_8022A7F8(K3D_Pool_* p) {
    p->w10 = 0;
    p->w14 = 0;
    p->a0 = 0;
    p->count = 0;
    p->items = 0;
    p->gen = 1;
    p->flag = 1;
    return p;
}

extern "C" void fn_8022A820(K3D_Pool_* p) {
    if (p->items) {
        for (unsigned short i = 0; i < p->count; i++) {
            if (p->items[i]) fn_8022F37C(p->items[i]);
        }
        fn_800403C4(lbl_804A807C, p->items);
    }
    p->items = 0;
    p->count = 0;
}

extern "C" void fn_8022A8A8(K3D_Pool_* self) {
    if (fn_80031E0C(self)) {
        fn_8022A820(self);
        if (self) {
            fn_8022ACD8(&self->w10, -1);
            fn_800403C4(lbl_804A807C, self);
        }
    }
}

extern "C" void fn_8022A908(K3D_Pool_* self, unsigned long n) {
    void** list;
    if (n) list = (void**)fn_8001CBD8(lbl_804A807C, n * 4);
    else list = 0;
    if (list) memset(list, 0, n * 4);
    if (self->count) {
        unsigned long m = self->count;
        if (n < m) m = n;
        if (m) memcpy(list, self->items, m * 4);
        fn_800403C4(lbl_804A807C, self->items);
    }
    for (unsigned short i = self->count; i < n; i++) {
        void* o = fn_8001CBD8(lbl_804A807C, 0x28);
        if (o) o = fn_8022F27C(o);
        list[i] = o;
    }
    self->items = list;
    self->count = (unsigned short)n;
    self->gen = self->gen + 1;
    self->flag = 1;
}

extern "C" void fn_8022AA10(K3D_Pool_* self, unsigned long n) {
    void** list;
    if (n) list = (void**)fn_8001CBD8(lbl_804A807C, n * 4);
    else list = 0;
    if (list) memset(list, 0, n * 4);
    if (self->count) {
        unsigned long m = self->count;
        if (n < m) m = n;
        if (m) memcpy(list, self->items, m * 4);
        fn_800403C4(lbl_804A807C, self->items);
    }
    self->items = list;
    self->count = (unsigned short)n;
    self->gen = self->gen + 1;
    self->flag = 1;
}

extern "C" K3D_Pool_* fn_80267530(K3D_Pool_* p, unsigned long idx);
extern "C" K3D_Pool_* fn_802817DC(void* universe, K3D_Pool_* extra);

extern "C" K3D_Pool_* fn_8022AAD8(K3D_Pool_* self, long unused, unsigned short idx, K3D_Pool_* extra) {
    K3D_Pool_* r = 0;
    if (extra && (extra->w10 & 0x80000000UL)) {
        if (idx >= self->count) r = fn_80267530(extra, self->count - 1);
        else r = fn_80267530(extra, idx);
    }
    if (!r && self->items) {
        if (idx >= self->count) r = (K3D_Pool_*)self->items[self->count - 1];
        else r = (K3D_Pool_*)self->items[idx];
    }
    if (!r || r->count == 0) r = fn_802817DC(lbl_8054E178, extra);
    return r;
}

extern "C" void fn_8022ABB4(K3D_Pool_* self) {
    for (unsigned short i = 0; i < self->count; i++) {
        if (self->items[i]) fn_8022F498(self->items[i]);
    }
}

extern "C" unsigned long fn_8022AC14(K3D_Pool_* self) {
    unsigned long acc = 0;
    for (unsigned long i = 0; i < self->count; i++) {
        if (self->items[i]) acc |= fn_8022F514(self->items[i]);
    }
    fn_8022AD44((char*)self + 0x10, self);
    self->flag = 0;
    return acc;
}

extern "C" void* fn_8022AC90(void* p) { return fn_8022C26C(p); }

extern "C" long fn_8022AC94(K3D_Flag_* o) {
    long r = 0;
    unsigned long w = o->w18;
    if (((w & 1) | (w & 0x10000000UL)) == 0) {
        if ((o->h0 & 0x80) == 0) r = 1;
    }
    return r;
}

extern "C" void fn_8022ACC8(K3D_Pair_* p) {
    p->a = 0;
    p->b = 0;
}
