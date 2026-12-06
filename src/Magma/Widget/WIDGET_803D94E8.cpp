// Magma widget group, packet D0689 (0x803D94E8-0x803D9E38), speed mode (default "magma" profile, no include).
// Two getters of one object, two refcounted 12-byte object factories (pool or hook allocation; one stores a
// signed 3-bit field, the other a byte), a vtable-slot-8 driven flag update, a holder release loop, deleting
// destructors, a member-pointer test pair, pmf dispatch and the static initialiser of the TU.

struct Tri { unsigned long a, b, c; };               // 12-byte block copied by the initialiser
struct Ent28 {                                       // 0x28-byte entry (vtable, two words, two Tri, a byte)
    void* vt; long w4; long w8; Tri ta; Tri tb; unsigned char b24; char pad[3];
};
struct StaticObj12 { void* vt; unsigned long w4; unsigned char b8; char pad[3]; };   // 0x1C-byte pool object
struct Big { void* vt; void* f4; unsigned long w8; unsigned long wC; unsigned long rest[0x1D0 / 4];
             unsigned char b1E0, b1E1, b1E2; };
struct Obj18 { void* vt; void* f4; long f8; void* fC; unsigned char b10, b11, b12, b13, b14; };
struct RcObj { void* vt; unsigned long rc; };       // 0xC-byte refcounted object (kind word/byte at +8)

// slot k is the word at byte offset 8 + 4k (CodeWarrior vtables have two header words)
struct VSlot8 {
    virtual void k0(); virtual void k1(); virtual void k2(); virtual void k3();
    virtual void k4(); virtual void k5(); virtual void k6(); virtual void k7();
    virtual void* k8();
};
struct RelSub { virtual void release(long del); long refs; };   // refcounted subobject at +4 of an element

struct PMF_Target { void method(long, long); };
typedef void (PMF_Target::*PMF)(long, long);
struct Ret12 { unsigned long a, b, c; };
struct PMF_Ret { Ret12 method(long); };
typedef Ret12 (PMF_Ret::*PMFR)(long);

extern "C" {
void* fn_80400B98(void* pool);                       // pool allocation from a 0x1C-byte pool object
void* fn_804008CC(void* self, long del);             // base destructor of the 0x10-byte object
void fn_802A5A10(void* p);                           // operator delete
void fn_804012AC(void* p);                           // registrar base constructor
void fn_80402030(void* p);                           // per-level registration step
void fn_8040085C(void* obj, long size, long a, long b, void* c);
void fn_803F0E08(void* a, void* b);
long __ptmf_test(void* p);
void* __register_global_object(void* obj, void* dtor, void* chain);
void fn_803D81F4();
void fn_8039C75C();
void fn_8039C54C();
void fn_8039D274();
void fn_8039D0AC();
void* fn_803D9CE4(void* self, short del);
}

extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma new hook (size, flags)
extern void (*lbl_8054DA1C)(void*);                  // Magma delete hook (called through a pointer)

extern Obj18 lbl_80543F68;
extern char lbl_8049B678[], lbl_8049B648[], lbl_8049B658[], lbl_8049B600[], lbl_8049B1A8[];
extern Tri lbl_8049B624, lbl_8049B618, lbl_8049B63C, lbl_8049B630, lbl_8042DF28;
extern char lbl_8054D960, lbl_8054EDA8;
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_80497E88[], lbl_80497F70[];
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497364[], lbl_80497400[], lbl_8049752C[];
extern char lbl_80497720[], lbl_80497468[], lbl_804977A0[], lbl_80497730[], lbl_8049CAC8[];
extern char lbl_80543F80[], lbl_80543F8C[], lbl_80543F98[], lbl_80544214[], lbl_80544220[], lbl_8054422C[], lbl_80544238[];
extern void* lbl_8054EDAC;
extern void* lbl_8054EB84;
extern void* lbl_8054EB78;
extern signed char lbl_8054EB9C, lbl_8054EB99, lbl_8054EBAE, lbl_8054EBAB;
extern unsigned char lbl_8055128C;                   // byte constant (sdata2)
extern const unsigned long lbl_8055127C;             // word constant (sdata2)
extern StaticObj12 lbl_8053F3D4, lbl_8053F428;
extern Ent28 lbl_80543FB8[3];
extern Big lbl_80544030;

// 0x803D94E8 / 0x803D94F4: address of the Big object
extern "C" void* fn_803D94E8() { return (void*)&lbl_80544030; }
extern "C" void* fn_803D94F4() { return (void*)&lbl_80544030; }

// 0x803D9500: refcounted 12-byte object from the pool at lbl_8053F3D4 (or the hook); +8 = signed 3-bit field
// of the source word at +0x2C; the holder gets the object and its count goes up
extern "C" void fn_803D9500(RcObj** out, unsigned long* src) {
    RcObj* r;
    if (lbl_8053F3D4.b8 != 0) r = (RcObj*)fn_80400B98(&lbl_8053F3D4);
    else r = (RcObj*)lbl_8054DA18(0xc, 0);
    if (r) {
        unsigned long x = src[0xB];
        long kind = (long)((x << 0xC) & 0xF0000000) >> 0x1D;
        r->vt = lbl_80497488;
        r->rc = 0;
        r->vt = lbl_8049C9E0;
        r->vt = lbl_80497364;
        ((long*)r)[2] = kind;
    }
    *out = r;
    if (r) r->rc++;
}

// 0x803D95C0: the same factory on the pool at lbl_8053F428, with a byte kind (bit 0 of the byte at +0x2D)
extern "C" void fn_803D95C0(RcObj** out, unsigned char* src) {
    RcObj* r;
    if (lbl_8053F428.b8 != 0) r = (RcObj*)fn_80400B98(&lbl_8053F428);
    else r = (RcObj*)lbl_8054DA18(0xc, 0);
    if (r) {
        unsigned char v = src[0x2D] & 1;
        r->vt = lbl_80497488;
        r->rc = 0;
        r->vt = lbl_8049C9E0;
        r->vt = lbl_80497400;
        ((unsigned char*)r)[8] = v;
    }
    *out = r;
    if (r) r->rc++;
}

// 0x803D967C: bit 0 of the byte at +0x2D = bit 0 of the byte read through the object's slot-8 result
// (or the constant lbl_8055128C when the result is null); a one-bit field store
struct BitLo { unsigned char hi7 : 7; unsigned char lo : 1; };
extern "C" void fn_803D967C(unsigned char* self, VSlot8* o) {
    unsigned char* r = (unsigned char*)o->k8();
    unsigned char b;
    if (r == 0) b = lbl_8055128C;
    else b = *r;
    ((BitLo*)(self + 0x2D))->lo = b;
}

// 0x803D96D8: bits 17..19 of the word at +0x2C = bits 0..2 of the word read through slot 8 (or lbl_8055127C)
struct BitMid { unsigned long a : 12; unsigned long b : 3; unsigned long c : 17; };
extern "C" void fn_803D96D8(unsigned long* self, VSlot8* o) {
    unsigned char* r = (unsigned char*)o->k8();
    unsigned long x;
    if (r == 0) x = lbl_8055127C;
    else x = *(unsigned long*)r;
    ((BitMid*)((char*)self + 0x2C))->b = x;
}

// 0x803D9734: word at +0x14
extern "C" void* fn_803D9734(void* self) { return *(void**)((char*)self + 0x14); }

// 0x803D973C: holder (data pointer, count) release, the data block is freed with the hook; del > 0 frees self
extern "C" void fn_803D97D8(void* holder, long n, unsigned char* unused);
extern "C" void* fn_803D973C(void* self, short del) {
    unsigned char flag;
    if (self != 0) {
        if (*(void**)self != 0) {
            long cnt = *((long*)self + 1);
            flag = 0;
            fn_803D97D8(self, cnt, &flag);
            lbl_8054DA1C(*(void**)self);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803D97C0 / 0x803D97CC: address of lbl_80543F68
extern "C" void* fn_803D97C0() { return (void*)&lbl_80543F68; }
extern "C" void* fn_803D97CC() { return (void*)&lbl_80543F68; }

// NONMATCHING: 99.6% register allocation of the data/count loads (the original loads the data word into r6 first)
// 0x803D97D8: release the last n entries of the holder (each entry's subobject at +4 is released when its count is 1)
extern "C" void fn_803D97D8(void* holder, long n, unsigned char* unused) {
    void** p;
    long i = n;
    void** data = *(void***)holder;
    long count = *((long*)holder + 1);
    p = (void**)((char*)data + count * 4);
    *((long*)holder + 1) = count - n;
    while (i != 0) {
        p--;
        if (p != 0) {
            void* e = *p;
            if (e != 0) {
                RelSub* s = (RelSub*)((char*)e + 4);
                if (s->refs <= 1) {
                    if (s != 0) s->release(1);
                } else {
                    s->refs = s->refs - 1;
                }
            }
        }
        i--;
    }
}

static inline void copy_tri_split(Tri* d, const Tri* s) {
    unsigned long a = s->a;
    unsigned long b = s->b;
    d->a = a;
    d->b = b;
    unsigned long c = s->c;
    d->c = c;
}

// NONMATCHING: 88% register allocation and statement order in the table and Tri copies (the original keeps the
// table address in r4 and copies lbl_8042DF28 through one pointer register); the zero loop is a do-while with
// cmpwi/bne here (the original uses mtctr/bdnz, a counted loop that speed mode would unroll)
// 0x803D9880: static initialiser of the widget TU (the Obj18 object, the registrar objects, the 0x78-byte
// table of three Ent28, the 0x1E4-byte Big object, flag-guarded pool and registrar objects)
extern "C" void fn_803D9880() {
    lbl_80543F68.vt = (char*)lbl_8049B678 + 0x14;
    lbl_80543F68.f4 = (void*)&lbl_8054D960;
    lbl_80543F68.f8 = 0;
    lbl_80543F68.fC = (void*)&lbl_8054EDA8;
    lbl_80543F68.b10 = 1; lbl_80543F68.b11 = 0; lbl_80543F68.b12 = 0; lbl_80543F68.b13 = 0; lbl_80543F68.b14 = 0;

    fn_804012AC(&lbl_8054EDAC);
    lbl_8054EDAC = lbl_80497EA0; fn_80402030(&lbl_8054EDAC);
    lbl_8054EDAC = lbl_80498DE8; fn_80402030(&lbl_8054EDAC);
    lbl_8054EDAC = lbl_8049B1A8; fn_80402030(&lbl_8054EDAC);
    lbl_8054EDAC = lbl_80497E88; fn_80402030(&lbl_8054EDAC);
    lbl_8054EDAC = lbl_80497F70; fn_80402030(&lbl_8054EDAC);
    lbl_8054EDAC = lbl_8049B600; fn_80402030(&lbl_8054EDAC);
    __register_global_object(&lbl_8054EDAC, (void*)fn_803D81F4, lbl_80543F80);

    fn_8040085C(lbl_80543F98, 0x30, 1, 0, 0);
    *(void**)lbl_80543F98 = lbl_8049B648;
    __register_global_object(lbl_80543F98, (void*)fn_803D9CE4, lbl_80543F8C);

    void* vt = lbl_8049B658;
    Ent28* e = lbl_80543FB8;
    e->vt = vt;
    e->w4 = 0;
    e->w8 = 0;
    Tri* t0 = &lbl_8042DF28;
    unsigned long a = t0->a;
    unsigned long b = t0->b;
    unsigned long c = t0->c;
    e->ta.a = a; e->ta.b = b; e->ta.c = c;
    e->tb.a = a; e->tb.b = b; e->tb.c = c;
    e->b24 = 0;
    e[1].vt = vt;
    e[1].w4 = 0x73;
    e[1].w8 = 0;
    Tri* s1 = &lbl_8049B624;
    copy_tri_split(&e[1].ta, s1);
    copy_tri_split(&e[1].tb, &lbl_8049B618);
    e[1].b24 = 0;
    e[2].vt = vt;
    e[2].w4 = 0x6E;
    e[2].w8 = 0;
    copy_tri_split(&e[2].ta, &lbl_8049B63C);
    copy_tri_split(&e[2].tb, &lbl_8049B630);
    e[2].b24 = 0;

    Big* bp = &lbl_80544030;
    bp->f4 = (void*)fn_803D9734;
    bp->w8 = 0;
    bp->wC = 0;
    bp->vt = lbl_8049CAC8;
    {
        char* p = (char*)bp + 0xC;
        unsigned long n = 0x3A;
        do {
            *(unsigned long*)(p + 4) = 0;
            p += 8;
            *(unsigned long*)p = 0;
        } while (--n != 0);
    }
    lbl_80544030.b1E0 = 0;
    lbl_80544030.b1E1 = 0;
    lbl_80544030.b1E2 = 0;
    {
        unsigned long i = 0;
        Ent28* a2 = lbl_80543FB8;
        Ent28* b2 = a2;
        do {
            if (a2->w4 != 0) fn_803F0E08(bp, b2);
            a2++;
            b2++;
            i++;
        } while (i < 3);
    }

    if (lbl_8054EB9C == 0) {
        fn_8040085C(&lbl_8053F428, 0xC, 0, 0x20, lbl_8049B678 + 0x1C);
        lbl_8053F428.vt = lbl_8049752C;
        __register_global_object(&lbl_8053F428, (void*)fn_8039C75C, lbl_80544214);
        lbl_8054EB9C = 1;
    }
    if (lbl_8054EB99 == 0) {
        fn_8040085C(&lbl_8053F3D4, 0xC, 0, 0x20, lbl_8049B678 + 0x1C);
        lbl_8053F3D4.vt = lbl_80497720;
        __register_global_object(&lbl_8053F3D4, (void*)fn_8039C54C, lbl_80544220);
        lbl_8054EB99 = 1;
    }
    if (lbl_8054EBAE == 0) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = lbl_80497468; fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = lbl_804977A0; fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_8054422C);
        lbl_8054EBAE = 1;
    }
    if (lbl_8054EBAB == 0) {
        fn_804012AC(&lbl_8054EB78);
        lbl_8054EB78 = lbl_80497468; fn_80402030(&lbl_8054EB78);
        lbl_8054EB78 = lbl_80497730; fn_80402030(&lbl_8054EB78);
        __register_global_object(&lbl_8054EB78, (void*)fn_8039D0AC, lbl_80544238);
        lbl_8054EBAB = 1;
    }
}

// 0x803D9CE4: scalar deleting destructor of the 0x10-byte object
extern "C" void* fn_803D9CE4(void* self, short del) {
    if (self != 0) {
        fn_804008CC(self, 0);
        if (del > 0 && self != 0) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803D9D50: word at +4
extern "C" void* fn_803D9D50(void* self) { return *(void**)((char*)self + 4); }

// 0x803D9D58: word at +8 | 0x10 if the member pointer at +0x18 is set | 8 if the one at +0xC is set
extern "C" long fn_803D9D58(char* self) {
    long r31 = (__ptmf_test(self + 0x18) != 0) ? 0x10 : 0;
    long r0 = (__ptmf_test(self + 0xC) != 0) ? 8 : 0;
    return *(long*)(self + 8) | (r0 | r31);
}

// 0x803D9DC4: byte at +0x24
extern "C" unsigned char fn_803D9DC4(void* self) { return *(unsigned char*)((char*)self + 0x24); }

// NONMATCHING: 99.6% the original calls fn_802A61B4 (the pmf thunk with the object in r4 and the struct return
// pointer in r3); this build calls __ptmf_scall4
// 0x803D9DCC: calls the pmf stored at self+0xC on obj with a, the result returned through the hidden pointer
extern "C" Ret12 fn_803D9DCC(char* self, PMF_Ret* obj, long a) {
    return (obj->*(*(PMFR*)(self + 0xC)))(a);
}

// 0x803D9E00: calls the pmf stored at self+0x18 on obj with (a, b)
extern "C" void fn_803D9E00(void* self, PMF_Target* obj, long a, long b) {
    (obj->*(*(PMF*)((char*)self + 0x18)))(a, b);
}
