#include "mgm_mode_core.h"
// Magma core, packet D0560 (0x8038DCE4-0x8038F524), flags mode core (-O4,s + peephole + scheduling).

#define AT(T, p, off) (*(T*)((char*)(p) + (off)))
#define SUB(p, off) ((char*)(p) + (off))
#define VSLOT(o, off) (*(void**)(*(char**)(o) + (off)))

extern char lbl_804A807C[];
extern void* lbl_8054DD80;
extern void* lbl_8054DD84;
extern void* lbl_8054EB10;
extern void* lbl_8054E178;
extern long lbl_8054D170;
extern void* lbl_8054DA18;
extern char lbl_80495F88[];
extern char lbl_80495FA0[];
extern char lbl_80495FAC[];
extern char lbl_80495FB8[];
extern char lbl_80496034[];
extern char lbl_80446FF8[];
extern void* lbl_8044CCE0[];

extern "C" void* fn_80040290(void* heap, long n);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_8001CBD8(void* heap, long n);
extern "C" long fn_80031E0C(void* p);
extern "C" long fn_8003101C(void* a, void* b, unsigned long* c, long d, long e, long f);
extern "C" void* fn_802CC540(long);
extern "C" void* fn_800400DC(void* heap, long n, void* p);
extern "C" void fn_8002D720(void* p, long* h, unsigned long n, long a, long b);
extern "C" unsigned long fn_8002CC1C(long* h, long a, long b);
extern "C" unsigned long fn_8002CCDC(long* h, long a, long b, long c);
extern "C" unsigned long fn_8002CD98(long* h, long a, long b);
extern "C" void fn_80025028(void* p);
extern "C" void fn_80025044(void* p, long n);
extern "C" void fn_80025094(void* p, long a, long b, long c);
extern "C" void fn_80025120(void* p);
extern "C" void fn_8003C164(void* d, const void* s, unsigned long n);
extern "C" unsigned long fn_8003C0FC(const char* s);
extern "C" char* fn_8003C0BC(char* s, long c);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" void fn_8003C590(char* d, const char* fmt, ...);
extern "C" void fn_800068C0(char* s, ...);
extern "C" void fn_8027D944(void* a, void* b, void* c);
extern "C" void fn_8027DA78(void* a, void* b);
extern "C" void* fn_8038FAE0(void);
extern "C" void* fn_8038FAE4(void* self);
extern "C" void* fn_8038F638(void* p);
extern "C" void* fn_803924BC(void* p);
extern "C" void* fn_8039215C(void* p);
extern "C" void fn_802A5A10(void* p);
extern "C" long b_LoadList_HasAsync__3ViDFv(void* p);
extern "C" void LOA_Resolve__FP3BIGUl(void* p, unsigned long n);
extern "C" void fn_8002C4E8(void* a, long b, long c);
extern "C" void fn_8002C690(void* a);
extern "C" void fn_800312A4(void* a, void* b, void* c, long d, long e);

struct Elem {        // 0x18-byte class: name record (0x14) + vtable at 0x14
    long f0;
    long f4;
    unsigned long w8;
    unsigned long wc;
    unsigned short h10;
    unsigned char flag;
    void* vt;
};

extern "C" void fn_8026EA58(void);
extern "C" void fn_8038E150(void* self, long a4, long a5);
extern "C" void fn_8038E208(void* self);
extern "C" void fn_8038E288(void);
extern "C" void fn_8038F2C8(Elem* d, const Elem* s);
extern "C" void fn_8038EEA4(void* self);
extern "C" void* fn_8038E500(void* self);
extern "C" void* fn_8038EB94(void* self, long a4, long a5, const char* name);
extern "C" void fn_8038EC20(void* self);
extern "C" void* fn_8038EC44(void* self, long a4, const char* name);
extern "C" long fn_8038F25C(void* self, long a4, long a5);
extern "C" long fn_8038F308(void* self, long key);
extern "C" long fn_8038F37C(void* self, long key);

struct BufferManager {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23(void* data);
};

struct AsyncCallback {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7(long value);
};

struct Buf {
    long a;
    void* p;
    long n;
    long pad;
    long owned;
};

// ---- Buffer on the Magma heap (VERIFIED in core_buffer example) ----
extern "C" Buf* fn_8038DCE4(Buf* self, long a, long n) {
    self->a = a;
    self->owned = 1;
    self->n = n;
    self->p = fn_80040290(lbl_804A807C, n);
    return self;
}

extern "C" Buf* fn_8038DD34(Buf* self, long d) {
    if (self) {
        if (self->owned) fn_80040488(lbl_804A807C, self->p);
        if (d > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void fn_8038DDA0(Buf* self) {
    if (self->owned) {
        fn_80040488(lbl_804A807C, self->p);
        self->p = 0;
        self->owned = 0;
    }
}

extern "C" void fn_8038DDF0(Buf* self) {
    if (fn_80031E0C(self)) {
        if ((unsigned long)self->pad == 2) {
            void* o = fn_8038FAE0();
            ((BufferManager*)o)->slot23((void*)self->a);
        }
        fn_8038DD34(self, 1);
    }
}

// NONMATCHING: 92.4% factory result stored in different order (size 272 vs 260)
extern "C" Buf* fn_8038DE54(void* self) {
    unsigned long out;
    long ok = fn_8003101C(lbl_8054DD80, self, &out, 0, 0, -1);
    if (!ok) return 0;
    void* q = fn_802CC540(0);
    long idx = q ? AT(long, q, ((long*)lbl_804A807C)[0x388 / 4] * 4) : 0;
    void* p = AT(void*, lbl_804A807C, idx * 0x2c + 0x3c);
    Buf* o = (Buf*)fn_800400DC(lbl_804A807C, 0x14, p);
    if (o) o = fn_8038DCE4(o, AT(long, self, 4), out);
    fn_8002D720(o->p, &ok, out, 2, 0);
    o->a = AT(long, self, 4);
    o->pad = AT(long, self, 8);
    if (AT(long, self, 8) == 2) {
        void* v = fn_8038FAE0();
        ((void (*)(void*, long, void*))VSLOT(v, 0x60))(v, AT(long, self, 4), o);
    }
    return o;
}

// NONMATCHING: 97.9% param/local register assignment (self r31 vs r29 in target)
extern "C" void* fn_8038DF58(void* self, long a2, long a3) {
    char* s = (char*)self;
    AT(void*, s, 0) = lbl_80495F88;
    fn_80025028((s + 0x10));
    fn_80025028((s + 0x24));
    fn_80025028((s + 0x3c));
    fn_80025028((s + 0x50));
    fn_80025028((s + 0x64));
    fn_80025028((s + 0x78));
    fn_80025094((s + 0x10), 0x18, a3, 1);
    fn_80025094((s + 0x24), 0x18, a2, 1);
    fn_80025094((s + 0x3c), 0x50, 1, 1);
    fn_80025094((s + 0x50), 0x50, 1, 1);
    fn_80025094((s + 0x64), 0x50, 1, 1);
    fn_80025094((s + 0x78), 0x50, 1, 1);
    AT(long, s, 0x90) = 0;
    AT(long, s, 0x8c) = -1;
    AT(long, s, 0x94) = 0;
    AT(long, s, 0x38) = 0;
    AT(long, s, 4) = 0;
    AT(long, s, 0xd8) = 0;
    AT(char, s, 0x98) = 0;
    fn_8038E150(s, a2, a3);
    return s;
}

extern "C" void fn_8038E150(void* self, long a4, long a5) {
    fn_8038E208(self);
    AT(unsigned short, self, 0xc) = (unsigned short)a5;
    AT(unsigned short, self, 0xe) = (unsigned short)a4;
    AT(void*, self, 0x38) = fn_8001CBD8(lbl_804A807C, (long)((unsigned long)(unsigned short)a4 << 2));
    for (long i = 0; i < AT(unsigned short, self, 0xe); i++) {
        AT(void**, self, 0x38)[i] = fn_8001CBD8(lbl_804A807C, (long)AT(unsigned short, self, 0xc) << 2);
        for (long j = 0; j < AT(unsigned short, self, 0xc); j++) {
            ((unsigned long*)AT(void**, self, 0x38)[i])[j] = 0;
        }
    }
}

extern "C" void fn_8038E208(void* self) {
    if (AT(void*, self, 0x38)) {
        for (long i = 0; i < AT(unsigned short, self, 0xe); i++) {
            fn_800403C4(lbl_804A807C, AT(void**, self, 0x38)[i]);
        }
        fn_800403C4(lbl_804A807C, AT(void*, self, 0x38));
        AT(void*, self, 0x38) = 0;
    }
}

extern "C" void* fn_8038E074(void* self, long del) {
    if (self) {
        char* s = (char*)self;
        AT(void*, self, 0) = lbl_80495F88;
        fn_80025120((s + 0x10));
        fn_80025120((s + 0x24));
        fn_80025120((s + 0x50));
        fn_80025120((s + 0x3c));
        fn_80025120((s + 0x64));
        fn_80025120((s + 0x78));
        fn_8038E208(s);
        fn_80025044((s + 0x78), -1);
        fn_80025044((s + 0x64), -1);
        fn_80025044((s + 0x50), -1);
        fn_80025044((s + 0x3c), -1);
        fn_80025044((s + 0x24), -1);
        fn_80025044((s + 0x10), -1);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Tail call through the virtual slot 0x24 of lbl_8054DD84 (HasAsync callback)
extern "C" void fn_8038E288(void) {
    void* o = lbl_8054DD84;
    ((AsyncCallback*)o)->slot7(0);
}

// NONMATCHING: 98.0% register assignment in the loops; logic verified
extern "C" void fn_8038E2A0(void* self) {
    if (!fn_80031E0C(self)) return;
    void* o = fn_8038FAE0();
    void* r28 = ((void* (*)(void*))VSLOT(o, 0x2c))(o);
    o = fn_8038FAE0();
    ((void (*)(void*, long))VSLOT(o, 0x20))(o, 0);
    if (b_LoadList_HasAsync__3ViDFv(lbl_8054DD84)) AT(void*, lbl_8054EB10, 0x9c) = (void*)fn_8038E288;
    void* e = AT(void*, self, 4);
    if (e) {
        o = fn_8038FAE0();
        ((void (*)(void*, void*))VSLOT(o, 0x4c))(o, AT(void*, e, 0));
        fn_8038DDF0((Buf*)AT(void*, self, 4));
    }
    o = fn_8038FAE0();
    ((void (*)(void*, void*))VSLOT(o, 0x20))(o, r28);
    if (b_LoadList_HasAsync__3ViDFv(lbl_8054DD84)) AT(void*, lbl_8054EB10, 0x9c) = 0;
    long n70 = AT(long, self, 0x70);
    for (long i = 0; i < n70; i++) {
        void* p = AT(void*, AT(char*, self, 0x64) + i * AT(long, self, 0x68), 4);
        ((void (*)(void*))VSLOT(p, 0xc))(p);
    }
    long n84 = AT(long, self, 0x84);
    for (long i = 0; i < n84; i++) {
        void* p = AT(void*, AT(char*, self, 0x78) + i * AT(long, self, 0x7c), 4);
        if (p) fn_8038DDF0((Buf*)p);
    }
    long n5c = AT(long, self, 0x5c);
    for (long i = 0; i < n5c; i++) {
        char* el = AT(char*, self, 0x50) + i * AT(long, self, 0x54);
        char* fl = AT(char*, self, 0x3c) + i * AT(long, self, 0x40);    // read before the calls
        void* p = AT(void*, el, 4);
        long key = AT(long, el, 0);
        if (p) {
            if (AT(void*, p, 0)) fn_8027DA78((char*)lbl_8054E178 + 0x498, AT(void*, p, 0));
            if (AT(long, fl, 0) == 0) {
                o = fn_8038FAE0();
                ((void (*)(void*, long))VSLOT(o, 0x54))(o, key);
            }
        }
    }
    long n48 = AT(long, self, 0x48);
    for (long i = 0; i < n48; i++) {
        char* el = AT(char*, self, 0x3c) + i * AT(long, self, 0x40);
        void* p = AT(void*, el, 4);
        long key = AT(long, el, 0);
        if (p) {
            if (AT(void*, p, 0)) fn_8027DA78((char*)lbl_8054E178 + 0x498, AT(void*, p, 0));
            o = fn_8038FAE0();
            ((void (*)(void*, long))VSLOT(o, 0x54))(o, key);
        }
    }
    if (self) ((void (*)(void*, long))VSLOT(self, 8))(self, 1);
}

// NONMATCHING: 92.4% container member addresses kept in registers, register choice; logic verified
extern "C" void* fn_8038E500(void* self) {
    unsigned long hu;
    char buf[0x40];
    long h = fn_8003101C(lbl_8054DD80, self, &hu, 0, 0, -1);
    if (!h) return 0;
    unsigned long ver = fn_8002CC1C(&h, 2, 0);
    long r29 = fn_8002CCDC(&h, 2, 0, 0);
    long r28 = fn_8002CCDC(&h, 2, 0, 0);
    void* q = fn_802CC540(0);
    long idx = q ? AT(long, q, ((long*)lbl_804A807C)[0x388 / 4] * 4) : 0;
    void* p = AT(void*, lbl_804A807C, idx * 0x2c + 0x3c);
    void* n = fn_800400DC(lbl_804A807C, 0xe0, p);
    if (n) n = fn_8038DF58(n, r29, r28);
    AT(unsigned short, n, 0xdc) = (unsigned short)ver;
    AT(long, n, 0xd8) = AT(long, self, 4);
    if ((unsigned short)ver > 1) fn_8002D720(SUB(n, 0x98), &h, 0x40, 2, 0);
    fn_80025120(SUB(n, 0x24));
    fn_80025120(SUB(n, 0x10));
    fn_80025094(SUB(n, 0x24), 0x18, r29, 1);
    fn_80025094(SUB(n, 0x10), 0x18, r28, 1);
    for (long i = 0; i < r29; i++) {
        AT(long, n, 0x30) = AT(long, n, 0x30) + 1;
        char* el = AT(char*, n, 0x24) + i * AT(long, n, 0x28);
        unsigned long r26 = fn_8002CD98(&h, 2, 0);
        unsigned long r4v = fn_8002CCDC(&h, 2, 0, 0);
        if (el) fn_8038EB94(el, r4v, r26, 0);
    }
    for (long i = 0; i < r28; i++) {
        AT(long, n, 0x1c) = AT(long, n, 0x1c) + 1;
        char* el = AT(char*, n, 0x10) + i * AT(long, n, 0x14);
        unsigned long r27 = fn_8002CD98(&h, 2, 0);
        unsigned long r4v = fn_8002CCDC(&h, 2, 0, 0);
        if (el) fn_8038EB94(el, r4v, r27, 0);
    }
    for (long i = 0; i < r29; i++) {
        for (long j = 0; j < r28; j++) {
            unsigned long v = fn_8002CCDC(&h, 2, 0, 0);
            ((unsigned long*)AT(void**, n, 0x38)[i])[j] = v;
        }
    }
    long r28b = fn_8002CCDC(&h, 2, 0, 0);
    fn_80025120(SUB(n, 0x3c));
    fn_80025094(SUB(n, 0x3c), 0x50, r28b, 1);
    for (long i = 0; i < r28b; i++) {
        AT(long, n, 0x48) = AT(long, n, 0x48) + 1;
        char* el = AT(char*, n, 0x3c) + i * AT(long, n, 0x40);
        unsigned long r29b = fn_8002CCDC(&h, 2, 0, 0);
        fn_8002D720(buf, &h, 0x40, 2, 0);
        if (el) fn_8038EC20(el);
        AT(unsigned long, el, 0) = r29b;
        AT(long, el, 4) = 0;
        fn_8003C164(el + 8, buf, 0x40);
        if (r29b) {
            void* o = fn_8038FAE0();
            void* v = ((void* (*)(void*, unsigned long, long))VSLOT(o, 0x50))(o, r29b, 0);
            AT(void*, el, 4) = v;
            fn_800312A4((void*)r29b, v, (void*)fn_8026EA58, 0, 0);
        }
    }
    long r27c = fn_8002CCDC(&h, 2, 0, 0);
    fn_80025120(SUB(n, 0x78));
    fn_80025094(SUB(n, 0x78), 0x50, r27c, 1);
    for (long i = 0; i < r27c; i++) {
        AT(long, n, 0x84) = AT(long, n, 0x84) + 1;
        char* el = AT(char*, n, 0x78) + i * AT(long, n, 0x7c);
        unsigned long r25 = fn_8002CCDC(&h, 2, 0, 0);
        fn_8002D720(buf, &h, 0x40, 2, 0);
        if (el) fn_8038EC44(el, r25, buf);
    }
    long r26c = fn_8002CCDC(&h, 2, 0, 0);
    fn_80025120(SUB(n, 0x64));
    fn_80025094(SUB(n, 0x64), 0x50, r26c, 1);
    for (long i = 0; i < r26c; i++) {
        AT(long, n, 0x70) = AT(long, n, 0x70) + 1;
        char* el = AT(char*, n, 0x64) + i * AT(long, n, 0x68);
        unsigned long r25 = fn_8002CCDC(&h, 2, 0, 0);
        fn_8002D720(buf, &h, 0x40, 2, 0);
        if (el) fn_8038EC44(el, r25, buf);
        fn_800312A4((void*)r25, el + 4, (void*)fn_8038E500, 0, 0);
    }
    if ((unsigned short)ver > 2) {
        long r28c = fn_8002CCDC(&h, 2, 0, 0);
        fn_80025120(SUB(n, 0x50));
        fn_80025094(SUB(n, 0x50), 0x50, r28c, 1);
        for (long i = 0; i < r28c; i++) {
            AT(long, n, 0x5c) = AT(long, n, 0x5c) + 1;
            char* el = AT(char*, n, 0x50) + i * AT(long, n, 0x54);
            unsigned long r25 = fn_8002CCDC(&h, 2, 0, 0);
                fn_8002D720(buf, &h, 0x40, 2, 0);
            if (el) fn_8038EC20(el);
            AT(unsigned long, el, 0) = r25;
            fn_8003C164(el + 8, buf, 0x40);
            if (r25) {
                long r23 = AT(long, AT(char*, n, 0x3c) + i * AT(long, n, 0x40), 0);
                void* o;
                void* v;
                if (r23) {
                    o = fn_8038FAE0();
                    v = ((void* (*)(void*, long))VSLOT(o, 0x5c))(o, r23);
                } else {
                    o = fn_8038FAE0();
                    v = ((void* (*)(void*, unsigned long, long))VSLOT(o, 0x50))(o, r25, 1);
                }
                AT(void*, el, 4) = v;
                fn_800312A4(AT(void*, el, 0), v, (void*)fn_8026EA58, 0, 0);
            } else {
                AT(long, el, 4) = 0;
            }
        }
    }
    if ((unsigned short)ver > 3) {
        AT(unsigned long, n, 8) = fn_8002CCDC(&h, 2, 0, 0);
    } else {
        AT(long, n, 8) = 1;
    }
    return n;
}

extern "C" void* fn_8038F1C4(void* self, long del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

extern "C" void* fn_8038F210(void* self, long del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

extern "C" void* fn_8038F4E4(void* self, long del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

#pragma push
#pragma opt_propagation off
extern "C" void fn_8038F2C8(Elem* d, const Elem* s) {
    unsigned char z;
    unsigned short h;
    unsigned long e;
    unsigned long c;
    long b;
    long a;
    void* vt;
    vt = lbl_80495FAC;
    a = s->f0;
    b = s->f4;
    c = s->w8;
    e = s->wc;
    h = s->h10;
    z = s->flag;
    d->vt = vt;
    d->f0 = a;
    d->f4 = b;
    d->w8 = c;
    d->wc = e;
    d->h10 = h;
    d->flag = z;
}
#pragma pop

extern "C" long fn_8038F308(void* self, long key) {
    long n = AT(long, self, 0x1c);
    for (long i = 0; i < n; i++) {
        Elem tmp;
        fn_8038F2C8(&tmp, (const Elem*)(AT(char*, self, 0x10) + i * AT(long, self, 0x14)));
        if ((unsigned long)tmp.f0 == (unsigned long)key) return tmp.f4;
    }
    return -1;
}

extern "C" long fn_8038F37C(void* self, long key) {
    long n = AT(long, self, 0x30);
    for (long i = 0; i < n; i++) {
        Elem tmp;
        fn_8038F2C8(&tmp, (const Elem*)(AT(char*, self, 0x24) + i * AT(long, self, 0x28)));
        if ((unsigned long)tmp.f0 == (unsigned long)key) return tmp.f4;
    }
    return -1;
}

extern "C" long fn_8038F25C(void* self, long a4, long a5) {
    long i = fn_8038F37C(self, a4);
    long j = fn_8038F308(self, a5);
    if (j == -1 || i == -1) return 0;
    return ((long*)((long**)AT(void*, self, 0x38))[i])[j];
}

extern "C" void fn_8038F3F0(void* unused, void** a, void** b, void** c, void** d) {
    if (!*a) {
        void* m = ((void* (*)(long, long))lbl_8054DA18)(4, 0);
        if (m) m = fn_8038F638(m);
        *a = m;
    }
    if (!*b) {
        void* m = ((void* (*)(long, long))lbl_8054DA18)(0xa8, 0);
        if (m) m = fn_803924BC(m);
        *b = m;
    }
    if (!*c) {
        void* m = ((void* (*)(long, long))lbl_8054DA18)(0x308, 0);
        if (m) m = fn_8039215C(m);
        *c = m;
    }
    if (!*d) {
        void* m = ((void* (*)(long, long))lbl_8054DA18)(4, 0);
        if (m) m = fn_8038FAE4(m);
        *d = m;
    }
}

// Constructor of the 0x18-byte name class (name up to 10 bytes); vtable lbl_80495FAC at 0x14
#pragma push
#pragma opt_common_subs off
extern "C" void* fn_8038EB94(void* self, long a4, long a5, const char* name) {
    AT(long, self, 0) = a4;
    AT(void*, self, 0x14) = lbl_80495FAC;
    AT(long, self, 4) = a5;
    AT(char, self, 8) = 0;
    AT(char, self, 0x12) = 0;
    if (name) {
        if (fn_8003C0FC(name) > 10) fn_8006D598(lbl_80495FB8, 10);
        fn_8003C164((char*)self + 8, name, 10);
    }
    return self;
}
#pragma pop

extern "C" void fn_8038EC20(void* self) {
    AT(void*, self, 0x4c) = lbl_80495FA0;
    AT(long, self, 0) = 0;
    AT(long, self, 4) = 0;
    AT(char, self, 8) = 0;
    AT(char, self, 0x48) = 0;
}

#pragma push
#pragma opt_common_subs off
extern "C" void* fn_8038EC44(void* self, long a4, const char* name) {
    AT(long, self, 0) = a4;
    AT(void*, self, 0x4c) = lbl_80495FA0;
    AT(long, self, 4) = 0;
    AT(char, self, 8) = 0;
    AT(char, self, 0x48) = 0;
    if (name) {
        if (fn_8003C0FC(name) > 0x40) fn_8006D598(lbl_80496034, 0x40);
        fn_8003C164((char*)self + 8, name, 0x40);
    }
    return self;
}
#pragma pop

// NONMATCHING: 98.5% register choice; logic verified
extern "C" void fn_8038ECD0(void* self) {
    if (AT(long, self, 0x90) != 0) return;
    AT(long, self, 0x90) = 1;
    char buf[0x40];
    long n1 = AT(long, self, 0x48);
    for (long i = 0; i < n1; i++) {
        char* e = AT(char*, self, 0x3c) + i * AT(long, self, 0x40);
        void* v = AT(void*, e, 4);
        long key = AT(long, e, 0);
        if (v) {
            void* d = AT(void*, v, 0);
            fn_8003C164(buf, e + 8, 0x40);
            char* dot = fn_8003C0BC(buf, 0x2e);
            if (dot) *dot = 0;
            void* o = fn_8038FAE0();
            ((void (*)(void*, long, char*))VSLOT(o, 0x58))(o, key, buf);
            if (d) fn_8027D944((char*)lbl_8054E178 + 0x498, lbl_8054DD80, d);
        }
    }
    long n2 = AT(long, self, 0x5c);
    for (long i = 0; i < n2; i++) {
        char* el = AT(char*, self, 0x50) + i * AT(long, self, 0x54);
        void* e = AT(void*, el, 4);
        long key = AT(long, el, 0);
        if (e) {
            void* d = AT(void*, e, 0);
            char* fl = AT(char*, self, 0x3c) + i * AT(long, self, 0x40);
            if (AT(long, fl, 4) == 0) {
                fn_8003C164(buf, fl + 8, 0x40);
                char* dot = fn_8003C0BC(buf, 0x2e);
                if (dot) *dot = 0;
                void* o = fn_8038FAE0();
                ((void (*)(void*, long, char*))VSLOT(o, 0x58))(o, key, buf);
            }
            if (d) fn_8027D944((char*)lbl_8054E178 + 0x498, lbl_8054DD80, d);
        }
    }
    long n3 = AT(long, self, 0x70);
    for (long i = 0; i < n3; i++) {
        void* p = AT(void*, AT(char*, self, 0x64) + i * AT(long, self, 0x68), 4);
        ((void (*)(void*))VSLOT(p, 0x10))(p);
    }
}

// NONMATCHING: 96.3% &self->resource kept in a register, register choice; logic verified
extern "C" void fn_8038EEA4(void* self) {
    char* fmt = (char*)lbl_80446FF8;
    if (AT(long, self, 0x94) != 0) return;
    AT(long, self, 0x94) = 1;
    long n70 = AT(long, self, 0x70);
    for (long i = 0; i < n70; i++) {
        fn_8038EEA4(AT(void*, AT(char*, self, 0x64) + i * AT(long, self, 0x68), 4));
    }
    void* o = fn_8038FAE0();
    void* r30 = ((void* (*)(void*))VSLOT(o, 0x2c))(o);
    o = fn_8038FAE0();
    ((void (*)(void*, long))VSLOT(o, 0x20))(o, 0);
    if (b_LoadList_HasAsync__3ViDFv(lbl_8054DD84)) AT(void*, lbl_8054EB10, 0x9c) = (void*)fn_8038E288;
    long r29 = AT(long, self, 8) ? lbl_8054D170 : 1;
    for (;;) {
        long r24 = fn_8038F25C(self, 1, r29);
        if (r24 == 0) {
            char buf[0x100];
            fn_8003C590(buf, fmt, (char*)self + 0x98, AT(long, self, 0xd8), 1, lbl_8044CCE0[r29]);
            fn_800068C0(buf);
            break;
        }
        fn_8002C4E8(lbl_8054DD80, r24, 5);
        for (unsigned long j = 0; j < AT(unsigned long, self, 0x84); j++) {
            char* el = AT(char*, self, 0x78) + j * AT(long, self, 0x7c);
            fn_800312A4(AT(void*, el, 0), el + 4, (void*)fn_8038DE54, 2, 0);
            LOA_Resolve__FP3BIGUl(lbl_8054DD80, 0);
            o = fn_8038FAE0();
            ((void (*)(void*, void*, char*))VSLOT(o, 0x68))(o, AT(void*, el, 0), el + 8);
        }
        fn_800312A4((void*)r24, SUB(self, 4), (void*)fn_8038DE54, 1, 0);
        LOA_Resolve__FP3BIGUl(lbl_8054DD80, 0);
        fn_8002C690(lbl_8054DD80);
        void* r25 = AT(void*, self, 4);
        if (r25 == 0) {
            for (unsigned long j = 0; j < AT(unsigned long, self, 0x84); j++) {
                char* el = AT(char*, self, 0x78) + j * AT(long, self, 0x7c);
                fn_8038DDF0((Buf*)AT(void*, el, 4));
                AT(long, el, 4) = 0;
            }
            if (r29 != 1) {
                fn_8006D598(fmt + 0xe0, (char*)self + 0x98, r29, 1);
                r29 = 1;
                continue;
            }
            fn_8006D598(fmt + 0x16c, (char*)self + 0x98, r29);
            break;
        }
        o = fn_8038FAE0();
        ((void (*)(void*, long, void*))VSLOT(o, 0x44))(o, r24, r25);
        o = fn_8038FAE0();
        ((void (*)(void*, void*, char*))VSLOT(o, 0x48))(o, AT(void*, AT(void*, self, 4), 0), (char*)self + 0x98);
        o = fn_8038FAE0();
        ((void (*)(void*, void*))VSLOT(o, 0x40))(o, AT(void*, AT(void*, self, 4), 0));
        fn_8038DDA0((Buf*)AT(void*, self, 4));
        break;
    }
    for (unsigned long j = 0; j < AT(unsigned long, self, 0x84); j++) {
        fn_8038DDA0((Buf*)AT(void*, AT(char*, self, 0x78) + j * AT(long, self, 0x7c), 4));
    }
    o = fn_8038FAE0();
    ((void (*)(void*, void*))VSLOT(o, 0x20))(o, r30);
    if (b_LoadList_HasAsync__3ViDFv(lbl_8054DD84)) AT(void*, lbl_8054EB10, 0x9c) = 0;
}
