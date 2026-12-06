// Magma widget packet D0623 (speed mode = default "magma" profile, no mode header).
// Shapes used here: a counted slot array (pointer at +4, count at +8, flag byte at +0x14, extra pointer at +0x10);
// a vector-like buffer (data at +0, count at +4, capacity at +8); ref-counted handles (vtable at +0, count at +4,
// release = vtable slot 0 with delete flag 1 when the count is 0 or below).

// slot tree: array at +4, count at +8, flag byte at +0x14, extra pointer at +0x10
struct Tree {
    long unk0;
    void** unk4;
    unsigned long unk8;
    void* unk10;
    unsigned char unk14;
};

// vector-like buffer: data at +0, count at +4, capacity at +8
struct Vec {
    void** data;
    unsigned long count;
    unsigned long cap;
};

extern "C" {
void fn_803A12E0();                                        // length_error path (fprintf + abort)
void* fn_803F3404(void** out, long kind, void* type);      // makes a handle into *out
long fn_803A98B8(void* obj, void** handle);
long fn_803D9310(void* obj, void** handle);
long fn_803C9F28(void* obj, void** handle);
void* fn_803E36D0(void* obj, void** handle);
void** fn_803AA4A8(long type, void*** out);
void** fn_803AE11C(void* obj, void*** out);
long fn_8040132C(void* obj, long id);
void fn_803AB42C(Tree* self, unsigned long from);
long fn_803AB7DC(Tree* self, unsigned long* a1, unsigned long* a2);
long fn_803AB458(Tree* self, unsigned long* a1, unsigned long* a2);
long fn_803ABB94(Tree* self);
unsigned long fn_803AC158(Vec* self, unsigned long n);
void* fn_803AC230(Vec* self, short del);
void fn_803AC2B0(Vec* self, unsigned long n);
void fn_803ABEE4(Vec* self, unsigned long n, void** val);
void* fn_804008CC(void* self, long del);
void fn_8040085C(void* self, long size, long count, long a, long b);
void fn_804012AC(void* self);
void fn_80402030(void* self);
void fn_804012E8(void* self, long del);
void fn_802A5A10(void* p);
void* __register_global_object(void* obj, void* dtor, void* chain);
int fprintf(void* stream, const char* fmt, ...);
void abort();
void* fn_803AC43C(void* self, short del);
void* fn_803AC4A8(void* self, short del);
}

extern void (*lbl_8054DA1C)(void*);                       // delete hook (called through the pointer)
extern void* (*lbl_8054DA18)(unsigned long, void*);       // new hook
extern char lbl_80544948[0x10];                           // allocator object word (address taken, loaded)
extern char lbl_80498EF0[];                               // rodata: vtable area (+0x14) and message string
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_80498ED8[], lbl_80498EC8[];
extern char lbl_8053FDB8[], lbl_8053FDC4[], lbl_8054D888, lbl_8054EC78;
extern void* lbl_8054EC7C;                                // registrar object (vptr word)
extern char lbl_8053FDD0[0x18];                          // second static object (vptr word first)
extern char lbl_8054EE20[];                               // handle type descriptor
extern long lbl_8054EE70;                                 // shared zero word
extern long lbl_8054EB10;                                 // word holding a table pointer, +0x80 used
extern long lbl_80550FD8;
extern char __files[];

// ref-counted handle: vtable at +0 (slot 0 = deleting dtor), count at +4
struct RefObj {
    void** vt;
    long refs;
};

#define REF_ACQ(p) do { if (p) (p)->refs = (p)->refs + 1; } while (0)
#define REF_REL(p) do { \
        if (p) { \
            if ((p)->refs > 1) (p)->refs = (p)->refs - 1; \
            else if ((p)->refs != 1) ((void (*)(void*, long))((p)->vt[2]))((p), 1); \
        } \
    } while (0)

// virtual call through an object pointer: VCALL(obj, 0x38) = object->vt[0x38]
#define VPTR(o) (*(void***)(o))

// static class object (0x15 bytes): vptr, name-ish word, zero word, id word, five flag bytes
struct ClassObj {
    void* vptr;
    void* p4;
    long p8;
    void* pC;
    unsigned char b10, b11, b12, b13, b14;
};
extern ClassObj lbl_8053FDA0;

// 0x803AADDC: tree->slot[idx] = *val
extern "C" void fn_803AADDC(Tree* t, unsigned long idx, void** val) {
    t->unk4[idx] = *val;
}

// 0x803AADF0: NONMATCHING: 61% (slot search and insert follow the asm; handle temporaries and the fn_803AA4A8 key path are approximated)
extern "C" long fn_803AADF0(Tree* t, void** arg1) {
    if (t->unk8 == 0) {
        t->unk14 = 1;
        return 1;
    }
    void* v28;
    if (t->unk14 != 0) {
        long r29 = 0;
        long r28 = t->unk4[0] != 0;
        if (r28) {
            void* sp50 = 0;
            void* spC = 0;
            fn_803F3404((void**)&spC, 2, lbl_8054EE20);
            sp50 = spC;
            REF_ACQ((RefObj*)spC);
            REF_REL((RefObj*)spC);
            r29 = 1;
            r28 = fn_803A98B8(t->unk4[0], (void**)&sp50) & 1;
            if (r29) REF_REL((RefObj*)sp50);
            if (r28) {
                void* sp60 = 0;
                void* sp10 = 0;
                fn_803F3404((void**)&sp10, 2, lbl_8054EE20);
                sp60 = sp10;
                REF_ACQ((RefObj*)sp10);
                REF_REL((RefObj*)sp10);
                void* obj = t->unk4[0];
                void* sp1C = 0;
                ((void (*)(void*, void*, void*))VPTR(obj)[0x38 / 4])(&sp1C, obj, &sp60);
                long* p = (long*)((void* (*)(void*))VPTR(sp1C)[0x28 / 4])(sp1C);
                if (p == 0) p = &lbl_8054EE70;
                v28 = (void*)*p;
                REF_REL((RefObj*)sp1C);
                REF_REL((RefObj*)sp60);
            } else {
                v28 = 0;
            }
        } else {
            v28 = 0;
        }
    } else {
        v28 = t->unk4[0];
    }
    if (v28 != 0) {
        if (v28 == arg1[2]) {
            t->unk4[0] = (void*)arg1;
        } else {
            void** key = (void**)v28;
            t->unk4[0] = (void*)fn_803AA4A8(lbl_8054EB10 + 0x80, &key);
        }
        if (t->unk4[0] != 0) {
            unsigned long sp2C = 0;
            unsigned long sp28 = 0;
            void* v4;
            if (t->unk14 != 0) {
                long r29b = 0;
                long r28b = t->unk4[1] != 0;
                void* sp30 = 0;
                if (r28b) {
                    void* spC2 = 0;
                    fn_803F3404((void**)&spC2, 2, lbl_8054EE20);
                    sp30 = spC2;
                    REF_ACQ((RefObj*)spC2);
                    REF_REL((RefObj*)spC2);
                    r29b = 1;
                    r28b = fn_803A98B8(t->unk4[1], (void**)&sp30) & 1;
                }
                if (r29b) REF_REL((RefObj*)sp30);
                if (r28b) {
                    void* sp40 = 0;
                    void* sp8 = 0;
                    fn_803F3404((void**)&sp8, 2, lbl_8054EE20);
                    sp40 = sp8;
                    REF_ACQ((RefObj*)sp8);
                    REF_REL((RefObj*)sp8);
                    void* obj = t->unk4[1];
                    void* sp18 = 0;
                    ((void (*)(void*, void*, void*))VPTR(obj)[0x38 / 4])(&sp18, obj, &sp40);
                    long* p = (long*)((void* (*)(void*))VPTR(sp18)[0x28 / 4])(sp18);
                    if (p == 0) p = &lbl_8054EE70;
                    v4 = (void*)*p;
                    REF_REL((RefObj*)sp18);
                    REF_REL((RefObj*)sp40);
                } else {
                    v4 = 0;
                }
            } else {
                v4 = t->unk4[1];
            }
            if (v4 != 0) {
                void** key = (void**)v4;
                void** ins = fn_803AE11C(t->unk4[0], (void***)&key);
                if (ins != 0) {
                    t->unk4[1] = (void*)ins;
                    sp2C += 1;
                    long r = 1;
                    if (t->unk8 > 2U) {
                        r = fn_803AB7DC(t, &sp2C, &sp28);
                    }
                    t->unk14 = 1;
                    return r;
                }
            }
        }
    }
    fn_803AB42C(t, 0);
    t->unk14 = 1;
    return 0;
}

// 0x803AB42C: NONMATCHING: 91% (loop body exact; the original places the loop entry branch without the alignment nop)
// clear slots from `from` up to the count
extern "C" void fn_803AB42C(Tree* t, unsigned long from) {
    for (unsigned long i = from; i < t->unk8; i++) {
        t->unk4[i] = 0;
    }
}

// 0x803AB458: NONMATCHING: 65% (handle temporaries and the virtual calls are approximated; logic follows the asm)
extern "C" long fn_803AB458(Tree* t, unsigned long* a1, unsigned long* a2) {
    unsigned long idx = (*a1 * 2) + 1;
    long r25;
    void* v;
    if (t->unk14 != 0) {
        long r26 = 0;
        void* sp18 = 0;
        r25 = t->unk4[idx] != 0;
        if (r25) {
            void* spC = 0;
            fn_803F3404((void**)&spC, 2, lbl_8054EE20);
            sp18 = spC;
            REF_ACQ((RefObj*)spC);
            REF_REL((RefObj*)spC);
            r26 = 1;
            r25 = fn_803A98B8(t->unk4[idx], (void**)&sp18) & 1;
        }
        if (r26) REF_REL((RefObj*)sp18);
        if (r25) {
            void* sp8 = 0;
            fn_803F3404((void**)&sp8, 2, lbl_8054EE20);
            void* sp28 = sp8;
            REF_ACQ((RefObj*)sp8);
            REF_REL((RefObj*)sp8);
            void* obj = t->unk4[idx];
            void* sp10 = 0;
            ((void (*)(void*, void*, void*))VPTR(obj)[0x38 / 4])(&sp10, obj, &sp28);
            long* p = (long*)((void* (*)(void*))VPTR(sp10)[0x28 / 4])(sp10);
            if (p == 0) p = &lbl_8054EE70;
            v = (void*)*p;
            REF_REL((RefObj*)sp10);
            REF_REL((RefObj*)sp28);
        } else {
            v = 0;
        }
    } else {
        v = t->unk4[idx];
    }
    if (v == 0) {
        return 0;
    }
    void* sp14 = v;
    void* r3 = fn_803E36D0(t->unk4[(*a2 - 1) * 2 + 2], (void**)&sp14);
    if (r3 != 0) {
        t->unk4[idx] = r3;
        *a1 += 1;
        if ((*a2 * 2) + 2 < t->unk8) {
            return fn_803AB7DC(t, a1, a2);
        }
        return 1;
    }
    unsigned long i = idx;
    while (i < t->unk8) {
        t->unk4[i] = 0;
        i++;
    }
    return 0;
}

// 0x803AB7DC: NONMATCHING: 66% (mirror of fn_803AB458 with the other child slot)
extern "C" long fn_803AB7DC(Tree* t, unsigned long* a1, unsigned long* a2) {
    unsigned long idx = (*a2 * 2) + 2;
    long r29 = 0;
    void* v;
    if (t->unk14 != 0) {
        long r24 = t->unk4[idx] != 0;
        void* sp18 = 0;
        if (r24) {
            void* spC = 0;
            fn_803F3404((void**)&spC, 2, lbl_8054EE20);
            sp18 = spC;
            REF_ACQ((RefObj*)spC);
            REF_REL((RefObj*)spC);
            r24 = fn_803A98B8(t->unk4[idx], (void**)&sp18) & 1;
        }
        if (r24) REF_REL((RefObj*)sp18);
        if (r24) {
            void* sp8 = 0;
            fn_803F3404((void**)&sp8, 2, lbl_8054EE20);
            void* sp28 = sp8;
            REF_ACQ((RefObj*)sp8);
            REF_REL((RefObj*)sp8);
            void* obj = t->unk4[idx];
            void* sp10 = 0;
            ((void (*)(void*, void*, void*))VPTR(obj)[0x38 / 4])(&sp10, obj, &sp28);
            long* p = (long*)((void* (*)(void*))VPTR(sp10)[0x28 / 4])(sp10);
            if (p == 0) p = &lbl_8054EE70;
            v = (void*)*p;
            REF_REL((RefObj*)sp10);
            REF_REL((RefObj*)sp28);
        } else {
            v = 0;
        }
    } else {
        v = t->unk4[idx];
    }
    if (v != 0) {
        void* sp14 = v;
        r29 = fn_803C9F28(t->unk4[(*a1 - 1) * 2 + 1], (void**)&sp14);
    }
    if (r29 != 0) {
        t->unk4[idx] = (void*)r29;
        *a2 += 1;
        if (idx + 1 == t->unk8 - 1 && fn_8040132C(t->unk10, lbl_80550FD8) != 0) {
            return fn_803ABB94(t);
        }
        if ((*a1 * 2) + 1 < t->unk8) {
            return fn_803AB458(t, a1, a2);
        }
        return 1;
    }
    unsigned long i = idx;
    while (i < t->unk8) {
        t->unk4[i] = 0;
        i++;
    }
    return 0;
}

// 0x803ABB94: NONMATCHING: 58% (last-slot variant of the same handle pattern, uses fn_803D9310)
extern "C" long fn_803ABB94(Tree* t) {
    long r30 = 0;
    unsigned long last = t->unk8 - 1;
    void* v;
    if (t->unk14 != 0) {
        long r27 = 0;
        long r26 = t->unk4[last] != 0;
        void* sp18 = 0;
        if (r26) {
            void* spC = 0;
            fn_803F3404((void**)&spC, 2, lbl_8054EE20);
            sp18 = spC;
            REF_ACQ((RefObj*)spC);
            REF_REL((RefObj*)spC);
            r27 = 1;
            r26 = fn_803A98B8(t->unk4[last], (void**)&sp18) & 1;
        }
        if (r27) REF_REL((RefObj*)sp18);
        if (r26) {
            void* sp8 = 0;
            fn_803F3404((void**)&sp8, 2, lbl_8054EE20);
            void* sp28 = sp8;
            REF_ACQ((RefObj*)sp8);
            REF_REL((RefObj*)sp8);
            void* obj = t->unk4[last];
            void* sp10 = 0;
            ((void (*)(void*, void*, void*))VPTR(obj)[0x38 / 4])(&sp10, obj, &sp28);
            long* p = (long*)((void* (*)(void*))VPTR(sp10)[0x28 / 4])(sp10);
            if (p == 0) p = &lbl_8054EE70;
            v = (void*)*p;
            REF_REL((RefObj*)sp10);
            REF_REL((RefObj*)sp28);
        } else {
            v = 0;
        }
    } else {
        v = t->unk4[last];
    }
    if (v != 0) {
        void* sp14 = v;
        r30 = fn_803D9310(t->unk4[last - 1], (void**)&sp14);
    }
    t->unk4[last] = (void*)r30;
    return r30 != 0;
}

// 0x803ABE98: append one value (reserve one slot, then fill one copy)
extern "C" void fn_803ABE98(Vec* self, void** val) {
    fn_803AC158(self, 1);
    fn_803ABEE4(self, 1, val);
}

// 0x803ABEE4: realloc + append n copies of *val (old elements copied backward, then swap and destroy the old buffer)
// NONMATCHING: 67% (the original keeps a fourth temporary word and unrolls the fill differently)
extern "C" void fn_803ABEE4(Vec* self, unsigned long n, void** val) {
    Vec tmp;
    void* aux = &self->cap;
    tmp.data = 0;
    tmp.count = 0;
    tmp.cap = 0;
    unsigned long extra = self->count + n - self->cap;
    if (extra > 0x3FFFFFFFUL - self->cap) {
        fn_803A12E0();
    }
    unsigned long cap = self->cap;
    unsigned long newcap;
    if (cap < 0x15555555UL) {
        unsigned long t = (3 * (cap + 1)) / 5;
        unsigned long* m = (t >= extra) ? &t : &extra;
        newcap = cap + *m;
    } else if (cap < 0x2AAAAAAAUL) {
        unsigned long t = (cap + 1) >> 1;
        unsigned long* m = (t >= extra) ? &t : &extra;
        newcap = cap + *m;
    } else {
        newcap = 0x3FFFFFFFUL;
    }
    fn_803AC2B0(&tmp, newcap);
    unsigned long old = self->count;
    void** dst = tmp.data + old;
    for (unsigned long i = 0; i < n; i++) {
        dst[i] = *val;
    }
    tmp.count = n;
    void** src = self->data + old;
    dst = tmp.data + old;
    for (unsigned long k = old; k != 0; k--) {
        src--;
        dst--;
        if (dst != 0) {
            *dst = *src;
        }
        tmp.count++;
    }
    self->count = 0;
    unsigned long ocap = self->cap;
    self->cap = tmp.cap;
    tmp.cap = ocap;
    void** odata = self->data;
    self->data = tmp.data;
    tmp.data = odata;
    self->count = tmp.count;
    tmp.count = 0;
    fn_803AC230(&tmp, -1);
    (void)aux;
}

// 0x803AC158: growth helper (returns the new element count, or throws length_error)
// NONMATCHING: 99.7% (one stack-slot ordering difference)
extern "C" unsigned long fn_803AC158(Vec* self, unsigned long n) {
    unsigned long cap = self->cap;
    if (n > 0x3FFFFFFFUL - cap) {
        fn_803A12E0();
    }
    if (cap < 0x15555555UL) {
        unsigned long t = (3 * (cap + 1)) / 5;
        unsigned long* m = (t >= n) ? &t : &n;
        return cap + *m;
    }
    if (cap < 0x2AAAAAAAUL) {
        unsigned long t = (cap + 1) >> 1;
        unsigned long* m = (t >= n) ? &t : &n;
        return cap + *m;
    }
    return 0x3FFFFFFFUL;
}

// 0x803AC230: vector destructor body (clear count, free data through the hook, delete when del > 0)
extern "C" void* fn_803AC230(Vec* self, short del) {
    if (self) {
        self->count = 0;
        if (self) {
            if (self->data) {
                self->count = 0;
                lbl_8054DA1C(self->data);
            }
        }
        if (del > 0) {
            fn_802A5A10(self);
        }
    }
    return self;
}

// 0x803AC2B0: allocate n element slots through the new hook; sets data and capacity
// NONMATCHING: 91% (the original loads the allocator object before the stderr address for fprintf)
extern "C" void fn_803AC2B0(Vec* self, unsigned long n) {
    if (n > 0x3FFFFFFFUL) {
        fprintf((void*)(__files + 0xa0), (const char*)lbl_80498EF0);
        abort();
    }
    void* p = lbl_8054DA18(n * 4, *(void**)lbl_80544948);
    self->data = (void**)p;
    self->cap = n;
}

// 0x803AC334: static initialiser of the TU (two class objects and their registrations)
extern "C" void fn_803AC334() {
    lbl_8053FDA0.vptr = lbl_80498EF0 + 0x14;
    lbl_8053FDA0.p4 = (void*)&lbl_8054D888;
    lbl_8053FDA0.p8 = 0;
    lbl_8053FDA0.pC = (void*)&lbl_8054EC78;
    lbl_8053FDA0.b10 = 1;
    lbl_8053FDA0.b11 = 0;
    lbl_8053FDA0.b12 = 0;
    lbl_8053FDA0.b13 = 0;
    lbl_8053FDA0.b14 = 0;
    fn_804012AC(&lbl_8054EC7C);
    lbl_8054EC7C = (void*)lbl_80497EA0;
    fn_80402030(&lbl_8054EC7C);
    lbl_8054EC7C = (void*)lbl_80498DE8;
    fn_80402030(&lbl_8054EC7C);
    lbl_8054EC7C = (void*)lbl_80498ED8;
    fn_80402030(&lbl_8054EC7C);
    __register_global_object(&lbl_8054EC7C, (void*)fn_803AC4A8, lbl_8053FDB8);
    fn_8040085C(lbl_8053FDD0, 0x18, 1, 0, 0);
    *(void**)lbl_8053FDD0 = (void*)lbl_80498EC8;
    __register_global_object(lbl_8053FDD0, (void*)fn_803AC43C, lbl_8053FDC4);
}

// 0x803AC43C: deleting destructor (base destructor, then delete when del > 0)
extern "C" void* fn_803AC43C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) {
            lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803AC4A8: destructor of the registrar object (nested checks, base destructor, then delete when del > 0)
extern "C" void* fn_803AC4A8(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                fn_804012E8(self, 0);
            }
        }
        if (del > 0) {
            fn_802A5A10(self);
        }
    }
    return self;
}

// 0x803AC50C / 0x803AC518: address of the static class object
extern "C" void* fn_803AC50C() { return &lbl_8053FDA0; }
extern "C" void* fn_803AC518() { return &lbl_8053FDA0; }
