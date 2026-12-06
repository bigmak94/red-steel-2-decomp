// Magma widget group, packet D0685 (0x803D7168-0x803D7D30), speed mode (default "magma" profile, no include).
// Cursor copy, index walks over an owner's item table (virtual test per item), class-id checks, a 16-byte
// slot vector (clear / pop / allocate), deleting destructor, pmf dispatch, a keyed search over a list and the
// static initialiser of the TU (class descriptor, registrars, a 0x3A-pair zero loop, a 3-entry table, guards).
#pragma use_lmw_stmw off

struct PMF_Target { void method(long, long); };
typedef void (PMF_Target::*PMF)(long, long);

struct ClassDesc {                                  // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
struct Tri { unsigned long a, b, c; };               // 12-byte block copied by the initialiser
struct Ent28 {                                       // 0x28-byte entry of lbl_80543A38
    void* vt; long w4; long w8; Tri ta; Tri tb; unsigned char b24; char pad[3];
};
struct StaticObj12 { void* vt; unsigned long w4; unsigned char b8; char pad[3]; };
struct Big { void* vt; void* f4; unsigned long w8; unsigned long wC; unsigned long rest[0x1D0 / 4];
             unsigned char b1E0, b1E1, b1E2; };

// Virtual view of a list item: the call offset 8 + 4n is virtual function n.
struct Item {
    virtual void v0(); virtual long v1(void* ev); virtual long v2(void* ev);
};
struct Owner { char pad[0x24]; Item** items; long count; };   // items at +0x24, count at +0x28
struct Iter { Owner* owner; long index; };                    // index walk over owner->items
struct Cur { void* node; long val; };                         // cursor: node pointer and its value at +8

struct Slot16 { char b[16]; };
struct Vec16 { Slot16* base; long size; long cap; char pad[4]; long head; };   // 16-byte elements

extern ClassDesc lbl_805439E8;
extern char lbl_8054D950, lbl_8054ED98;
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[];
extern char lbl_80497F70[], lbl_8049A988[], lbl_8049B368[], lbl_80543A00[], lbl_80543A0C[], lbl_8049B3B0[];
extern char lbl_80543A18[], lbl_8049B3C0[], lbl_8049CAC8[], lbl_80540388[], lbl_80499158[], lbl_80543C94[];
extern char lbl_8049752C[], lbl_80543CA0[], lbl_80497468[], lbl_80499168[], lbl_804977A0[], lbl_80543CAC[];
extern char lbl_80543CB8[], lbl_8049B3E0[], __files[];
extern Ent28 lbl_80543A38[3];
extern Tri lbl_8042DF28, lbl_8049B38C, lbl_8049B380, lbl_8049B3A4, lbl_8049B398;
extern Big lbl_80543AB0;
extern StaticObj12 lbl_8053F428;
extern void* lbl_8054ED9C;
extern void* lbl_8054EC94;
extern void* lbl_8054EB84;
extern signed char lbl_8054EC9C, lbl_8054EB9C, lbl_8054EC9E, lbl_8054EBAE;
extern unsigned long lbl_80551178, lbl_80550F28, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
extern void* lbl_80551190;                            // event pointer passed to the item tests
extern void* lbl_80544948[];
extern void* (*lbl_8054DA18)(unsigned long, void*);   // Magma new hook (size, flags)
extern void (*lbl_8054DA1C)(void*);                   // Magma delete hook

extern "C" {
void fn_804012AC(void*);                              // registrar base constructor
void fn_80402030(void*);                              // per-level registration step
void fn_804008CC(void* self, long del);               // base destructor of the 0x10-byte object
void fn_802A5A10(void* p);                            // operator delete
void fn_8040085C(void* obj, long size, long a, long b, void* c);
void fn_803F0E08(void* a, void* b);
void fn_803D3D4C(void* p, long del);                  // element destructor
void* fn_803DC74C(void* p, unsigned char* k, long c);
int fn_803DCA44(void* p, unsigned char* k);
unsigned long fn_803DC734(void* p);
long __ptmf_test(void* p);
void* __register_global_object(void* obj, void* dtor, void* chain);
void fn_803AFC68();
void fn_8039C75C();
void fn_803AFB9C();
void fn_8039D274();
void fn_803D679C(void*);
void* fn_803D7A8C(void* self, short del);
void fn_803D75B4(Vec16* self, long n, unsigned char* unused);
int fn_803D7C98(void* p, unsigned char* key);
int fprintf(void* stream, const char* fmt, ...);
void abort(void);
}

// 0x803D7168: copies the node pointer and the value at its +8 (nothing when the node is null)
extern "C" void fn_803D7168(Cur* self, void** src) {
    void* n = *src;
    self->node = n;
    if (n) self->val = *(long*)((char*)n + 8);
}

// NONMATCHING: 96.9% the original loads the count before the event pointer (the compare and the item call match)
// 0x803D7184: index walk from the current index, first item whose v1 accepts lbl_80551190; index -1 when none
extern "C" void fn_803D7184(Iter* self) {
    void* ev = lbl_80551190;
    long n = self->owner->count;
    while (self->index < n) {
        Item* it = self->owner->items[self->index];
        long r = it ? it->v1(ev) : 0;
        if (r != 0) return;
        self->index++;
    }
    self->index = -1;
}

// NONMATCHING: 96.8% same load order as fn_803D7184 (the original loads the count before the event pointer)
// 0x803D7228: as fn_803D7184 but the walk starts at index 0
extern "C" void fn_803D7228(Iter* self) {
    self->index = 0;
    void* ev = lbl_80551190;
    long n = self->owner->count;
    while (self->index < n) {
        Item* it = self->owner->items[self->index];
        long r = it ? it->v1(ev) : 0;
        if (r != 0) return;
        self->index++;
    }
    self->index = -1;
}

// 0x803D72D4: backward walk from the current index with v2; index -1 when none
extern "C" void fn_803D72D4(Iter* self) {
    void* ev = lbl_80551190;
    while (self->index >= 0) {
        Item* it = self->owner->items[self->index];
        long r = it ? it->v2(ev) : 0;
        if (r != 0) return;
        self->index--;
    }
}

// 0x803D7360: returns self when the id is one of six Magma class ids, else 0
extern "C" void* fn_803D7360(void* self, unsigned long id) {
    if (id == lbl_80551178) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// NONMATCHING: 96.9% same load order as fn_803D7184 (the original loads the count before the event pointer)
// 0x803D73B0: forward walk from the current index with v2; index -1 when none
extern "C" void fn_803D73B0(Iter* self) {
    void* ev = lbl_80551190;
    long n = self->owner->count;
    while (self->index < n) {
        Item* it = self->owner->items[self->index];
        long r = it ? it->v2(ev) : 0;
        if (r != 0) return;
        self->index++;
    }
    self->index = -1;
}

// 0x803D7454: deleting destructor of the 16-byte vector (destroy the live range, clear, free through the hook)
extern "C" void* fn_803D7454(Vec16* self, short del) {
    if (self) {
        Slot16* lo = self->base + self->head;
        Slot16* hi = lo + self->size;
        while (hi > lo) {
            --hi;
            fn_803D3D4C(hi, -1);
        }
        self->size = 0;
        if (self && self->base) {
            unsigned char flag = 0;
            fn_803D75B4(self, 0, &flag);
            lbl_8054DA1C(self->base);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803D75B4: drops n elements from the end (the third argument is not used)
extern "C" void fn_803D75B4(Vec16* self, long n, unsigned char* unused) {
    Slot16* end = self->base + self->size;
    self->size = self->size - n;
    while (n != 0) {
        --end;
        fn_803D3D4C(end, -1);
        --n;
    }
}

// NONMATCHING: 91.4% the original evaluates the format literal before the stream address in fprintf (the same code otherwise)
// 0x803D7530: allocates n elements (n must be below 0x10000000) and stores the capacity
extern "C" void fn_803D7530(Vec16* self, unsigned long n) {
    if (n > 0x0FFFFFFFul) {
        const char* msg = lbl_8049B3E0;
        fprintf((void*)(__files + 0xA0), msg);
        abort();
    }
    self->base = (Slot16*)lbl_8054DA18(n << 4, lbl_80544948[0]);
    self->cap = n;
}

// 0x803D7A8C: deleting destructor (base destructor, delete through the Magma hook when del > 0)
extern "C" void* fn_803D7A8C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803D7AF8: word at +4
extern "C" long fn_803D7AF8(void* self) { return *(long*)((char*)self + 4); }

// NONMATCHING: 92.6% the original loads the word at +8 after the +0xC mask; speed mode keeps the load first in every form tried
// 0x803D7B00: word at +8 | 0x10 if the pmf at +0x18 is set | 0x08 if the pmf at +0xC is set
extern "C" unsigned long fn_803D7B00(void* self) {
    long m1 = (__ptmf_test((char*)self + 0x18) != 0 ? -1 : 0) & 0x10;
    long t2 = (__ptmf_test((char*)self + 0xC) != 0 ? -1 : 0);
    long m2 = t2 & 0x08;
    unsigned long w = *(unsigned long*)((char*)self + 8);
    return w | (m2 | m1);
}

// 0x803D7B6C: byte at +0x24
extern "C" unsigned char fn_803D7B6C(void* self) { return *(unsigned char*)((char*)self + 0x24); }

// NONMATCHING: 99.6% the original calls fn_802A61B4 (__ptmf_scall4 for the 4-byte pmf at +0xC); this build calls __ptmf_scall
// 0x803D7B74: calls the pmf stored at holder+0xC on self with (a, b)
extern "C" void fn_803D7B74(PMF_Target* self, void* holder, long a, long b) {
    (self->*(*(PMF*)((char*)holder + 0xC)))(a, b);
}

// 0x803D7BA8: calls the pmf stored at self+0x18 on obj with (a, b)
extern "C" void fn_803D7BA8(void* self, PMF_Target* obj, long a, long b) {
    (obj->*(*(PMF*)((char*)self + 0x18)))(a, b);
}

// 0x803D7BE0: first entry of the list at b (keyed by the byte at a) that fn_803D7C98 accepts; 0 when none
struct Key4 { unsigned char b; char pad[3]; };
extern "C" void* fn_803D7BE0(unsigned char* a, void* b, long c) {
    Key4 k0; k0.b = *a;
    void* r31 = ((void* (*)(void*, unsigned char*))fn_803DC74C)(b, &k0.b);
    void* r30 = r31;
    while (r30 != 0) {
        Key4 k12; k12.b = *a;
        if (fn_803D7C98(r30, &k12.b)) break;
        Key4 k8; k8.b = *a;
        r30 = fn_803DC74C(r30, &k8.b, c);
        if (r30 == r31) return 0;
    }
    return r30;
}

// 0x803D7C98: 1 when the entry p accepts the key byte (fn_803DCA44), else 0
extern "C" int fn_803D7C98(void* p, unsigned char* key) {
    int r = 0;
    if (p) {
        unsigned char k = *key;
        if (fn_803DCA44(p, &k)) r = 1;
    }
    return r;
}

// 0x803D7CE8: 1 when the top byte of fn_803DC734(p) is 0xFF, else 0
extern "C" int fn_803D7CE8(void* p) {
    int r = 0;
    if (p) {
        if ((fn_803DC734(p) >> 24) == 0xFFul) r = 1;
    }
    return r;
}

static inline void copy_tri_split(Tri* d, const Tri* s) {
    unsigned long a = s->a;
    unsigned long b = s->b;
    d->a = a;
    d->b = b;
    unsigned long c = s->c;
    d->c = c;
}

// NONMATCHING: 86.6% register allocation of the 12-byte table copies (the original keeps the source
// base in a separate register) and the CTR zero loop (bdnz; a pointer loop is not turned into CTR here)
// 0x803D761C: static initialiser of the TU (class descriptor, registrars, the 0x3A-pair object, the 3-entry table,
// flag-guarded registrations)
extern "C" void fn_803D761C() {
    lbl_805439E8.name = lbl_8049B3E0 + 0x2E;
    lbl_805439E8.idptr = &lbl_8054D950;
    lbl_805439E8.p8 = 0;
    lbl_805439E8.pC = &lbl_8054ED98;
    lbl_805439E8.b10 = 1; lbl_805439E8.b11 = 0; lbl_805439E8.b12 = 0; lbl_805439E8.b13 = 0; lbl_805439E8.b14 = 0;
    fn_804012AC(&lbl_8054ED9C);
    lbl_8054ED9C = lbl_80497EA0; fn_80402030(&lbl_8054ED9C);
    lbl_8054ED9C = lbl_80498DE8; fn_80402030(&lbl_8054ED9C);
    lbl_8054ED9C = lbl_8049B1A8; fn_80402030(&lbl_8054ED9C);
    lbl_8054ED9C = lbl_80497E88; fn_80402030(&lbl_8054ED9C);
    lbl_8054ED9C = lbl_80497F70; fn_80402030(&lbl_8054ED9C);
    lbl_8054ED9C = lbl_8049A988; fn_80402030(&lbl_8054ED9C);
    lbl_8054ED9C = lbl_8049B368; fn_80402030(&lbl_8054ED9C);
    __register_global_object(&lbl_8054ED9C, (void*)fn_803D679C, lbl_80543A00);

    fn_8040085C(lbl_80543A18, 0x254, 1, 0, 0);
    *(void**)lbl_80543A18 = lbl_8049B3B0;
    __register_global_object(lbl_80543A18, (void*)fn_803D7A8C, lbl_80543A0C);

    Ent28* e = lbl_80543A38;
    void* vt = lbl_8049B3C0;
    e->vt = vt;
    e->w4 = 0;
    e->w8 = 0;
    {
        const Tri* s0 = &lbl_8042DF28;
        unsigned long a = s0->a;
        unsigned long b = s0->b;
        e->ta.a = a;
        e->ta.b = b;
        unsigned long c = s0->c;
        e->ta.c = c;
        e->tb.a = a; e->tb.b = b; e->tb.c = c;
    }
    e->b24 = 0;
    e[1].vt = vt;
    e[1].w4 = 0x4F;
    e[1].w8 = 0;
    copy_tri_split(&e[1].ta, &lbl_8049B38C);
    copy_tri_split(&e[1].tb, &lbl_8049B380);
    e[1].b24 = 0;
    e[2].vt = vt;
    e[2].w4 = 0x50;
    e[2].w8 = 0;
    copy_tri_split(&e[2].ta, &lbl_8049B3A4);
    copy_tri_split(&e[2].tb, &lbl_8049B398);
    e[2].b24 = 0;

    Big* bp = &lbl_80543AB0;
    bp->f4 = 0;
    bp->w8 = 0;
    bp->wC = 0;
    bp->vt = lbl_8049CAC8;
    {
        unsigned long* q = &bp->wC;
        unsigned long* end = q + 0x3A * 2;
        while (q != end) {
            q[1] = 0;
            *(q += 2) = 0;
        }
    }
    lbl_80543AB0.b1E0 = 0;
    lbl_80543AB0.b1E1 = 0;
    lbl_80543AB0.b1E2 = 0;
    {
        unsigned long i = 0;
        Ent28* a2 = lbl_80543A38;
        Ent28* b2 = a2;
        do {
            if (a2->w4 != 0) fn_803F0E08(bp, b2);
            a2++;
            b2++;
            i++;
        } while (i < 3);
    }
    if (lbl_8054EC9C == 0) {
        char* msg = lbl_8049B3E0 + 0x33;
        char* o = lbl_80540388;
        fn_8040085C(o, 0xC, 0, 0x20, msg);
        *(void**)o = lbl_80499158;
        __register_global_object(o, (void*)fn_803AFC68, lbl_80543C94);
        lbl_8054EC9C = 1;
    }
    if (lbl_8054EB9C == 0) {
        char* msg = lbl_8049B3E0 + 0x33;
        StaticObj12* o = &lbl_8053F428;
        fn_8040085C(o, 0xC, 0, 0x20, msg);
        o->vt = lbl_8049752C;
        __register_global_object(o, (void*)fn_8039C75C, lbl_80543CA0);
        lbl_8054EB9C = 1;
    }
    if (lbl_8054EC9E == 0) {
        fn_804012AC(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80497468; fn_80402030(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80499168; fn_80402030(&lbl_8054EC94);
        __register_global_object(&lbl_8054EC94, (void*)fn_803AFB9C, lbl_80543CAC);
        lbl_8054EC9E = 1;
    }
    if (lbl_8054EBAE == 0) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = lbl_80497468; fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = lbl_804977A0; fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_80543CB8);
        lbl_8054EBAE = 1;
    }
}
