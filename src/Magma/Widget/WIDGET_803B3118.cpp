// Magma widget TU (packet D0634, speed mode = default "magma" profile).
// Class kit of the widget class at 0x803B3118 (class-id getters, QueryInterface casts, deleting destructor), a
// wide-string helper set (SSO string: word0 bit 31 = heap flag, inline data at +2, heap length at +4 and pointer
// at +8), the table-driven member-pointer helpers, a 16-bit memmove, and the TU's static initialiser.

struct T3 { unsigned long a, b, c; };
struct Ent { void* vp; unsigned long f4; unsigned long f8; T3 t1; T3 t2; unsigned char c; unsigned char pad[3]; };
struct Obj0 { void* vp; void* p4; unsigned long z8; void* p0c; unsigned char b10, b11, b12, b13, b14; };
extern Obj0 lbl_805406F8;

extern "C" {
void fn_804012AC(void*);                          // registrar base constructor
void fn_80402030(void*);                          // per-level registration step
void fn_804012E8(void* self, long del);           // registrar base destructor
void fn_804008CC(void* self, long del);           // base-class destructor
void fn_8040085C(void*, long, long, long, long);  // array / pool constructor
void fn_8039A828(void* self, unsigned long n);    // string reserve
void fn_8039A9F0(void* self, long a, long b, const unsigned short* first, const unsigned short* last, unsigned char* tag);
void fn_803F0E08(void* obj, void* entry);
void* __register_global_object(void* obj, void* dtor, void* chain);
void fn_803B2FB8(void*);                          // dtor of the registrar object (another packet)
void fn_8039BD0C(void*);
void fn_8039C49C(void*);
void fn_803AFC68(void*);
void fn_8039C98C(void*);
void fn_8039D014(void*);
void fn_803AFB9C(void*);
}
extern void (*lbl_8054DA1C)(void*);               // Magma operator delete hook (called through a pointer)
extern unsigned short lbl_8054D8AC;               // terminator of the wide string scan
extern unsigned long lbl_80550FF8, lbl_805510E0, lbl_80550FC0, lbl_80550FA8;   // class ids
extern unsigned long lbl_8054ECA8;
extern unsigned long lbl_8054D8A8;
extern void* lbl_8054ECAC;                        // registrar object of this TU (vptr only)
extern char lbl_80499520[], lbl_80497EA0[], lbl_80498DE8[], lbl_8049A838[], lbl_80499458[];
extern char lbl_80540710[], lbl_80540A1C[], lbl_80540A28[], lbl_80540A34[], lbl_80540A40[], lbl_80540A4C[], lbl_80540A58[];
extern char lbl_804994F4[], lbl_8054071C[], lbl_80499500[], lbl_80499488[], lbl_8049947C[], lbl_804994A0[];
extern char lbl_80499494[], lbl_804994B8[], lbl_804994AC[], lbl_804994D0[], lbl_804994C4[], lbl_804994E8[];
extern char lbl_804994DC[], lbl_8042DF28[], lbl_8049CAC8[];
extern char lbl_804974C0[], lbl_804976F0[], lbl_80499158[], lbl_80497468[], lbl_804974D0[], lbl_80497700[];
extern char lbl_80499168[];
extern signed char lbl_8054EB8D, lbl_8054EB98, lbl_8054EC9C, lbl_8054EB9F, lbl_8054EBAA, lbl_8054EC9E;
extern void* lbl_8054EB48;                        // registrar objects of the other class kits
extern void* lbl_8054EB74;
extern void* lbl_8054EC94;
extern char lbl_8053F284[], lbl_8053F3B8[], lbl_80540388[], lbl_80540728[], lbl_80540838[], lbl_80540748[];

// 0x803B3118: empty function (blr)
extern "C" void fn_803B3118() {}

extern "C" unsigned long fn_803B3284(const unsigned short* s);
// 0x803B311C: assigns a wide string (length by scan) to a 12-byte string object, returns self
// NONMATCHING: 97% the original reads an uninitialised stack byte (lbz 0x8(r1) copied to 0xc); the compiler drops that read
extern "C" unsigned long* fn_803B311C(unsigned long* self, const unsigned short* p) {
    self[0] = 0; self[1] = 0; self[2] = 0;
    unsigned long n = fn_803B3284(p);
    fn_8039A828(self, n);
    unsigned char tag;
    unsigned char tag2 = tag;
    fn_8039A9F0(self, 0, 0, p, p + n, &tag2);
    return self;
}

// 0x803B31AC / 0x803B31B8: address of the 0x18-byte static object
extern "C" void* fn_803B31AC() { return (void*)&lbl_805406F8; }
extern "C" void* fn_803B31B8() { return (void*)&lbl_805406F8; }

// 0x803B31C4: class id value
extern "C" unsigned long fn_803B31C4() { return lbl_80550FF8; }

// 0x803B31CC / 0x803B3204: QueryInterface by class id (this or 0)
extern "C" void* fn_803B31CC(void* self, unsigned long id) {
    if (id == lbl_80550FF8) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803B3204(void* self, unsigned long id) {
    if (id == lbl_80550FF8) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803B323C / 0x803B3244: field at +0x64
extern "C" void fn_803B323C(char* self, unsigned long v) { *(unsigned long*)(self + 0x64) = v; }
extern "C" unsigned long fn_803B3244(char* self) { return *(unsigned long*)(self + 0x64); }

// 0x803B324C: constant 1
extern "C" long fn_803B324C() { return 1; }

// 0x803B3254 / 0x803B326C: address of the +0x24 field when the flag is 0, else 0
extern "C" void* fn_803B3254(char* self, long flag) {
    if (flag == 0) return self + 0x24;
    return 0;
}
extern "C" void* fn_803B326C(char* self, long flag) {
    if (flag == 0) return self + 0x24;
    return 0;
}

// 0x803B3284: length of a zero-terminated wide string
// NONMATCHING: 90% the original's loop has no stray nop after the entry branch
extern "C" unsigned long fn_803B3284(const unsigned short* s) {
    unsigned long n;
    for (n = 0; *s != lbl_8054D8AC; n++) s++;
    return n;
}

// 0x803B32AC: assigns a wide string range (length by scan) with the tag byte
// NONMATCHING: 90% the original reads an uninitialised stack byte (lbz 0x8(r1) copied to 0xc); the compiler drops that read
extern "C" void fn_803B32AC(void* self, long a, long b, const unsigned short* s) {
    unsigned long n = fn_803B3284(s);
    unsigned char tag;
    unsigned char tag2 = tag;
    fn_8039A9F0(self, a, b, s, s + n, &tag2);
}

// 0x803B3304: assigns the content of a wide string object (inline or heap representation)
// NONMATCHING: 95% the original reads an uninitialised stack byte (lbz 0x8(r1) copied to 0xc); the compiler drops that read
extern "C" void fn_803B3304(void* self, long a, long b, unsigned char* s) {
    const unsigned short* begin;
    unsigned long count;
    if (!(*(unsigned long*)s >> 31)) {
        begin = (const unsigned short*)(s + 2);
        count = s[0] & 0x7f;
    } else {
        begin = *(const unsigned short**)(s + 8);
        count = *(unsigned long*)(s + 4);
    }
    unsigned char tag;
    unsigned char tag2 = tag;
    fn_8039A9F0(self, a, b, begin, begin + count, &tag2);
}

// 0x803B3364: 16-bit memmove (forward when dst < src, else backward)
// NONMATCHING: 55% logic verified (forward copy, backward copy from the end, same as the asm); the original's 8x unrolled copies use per-copy pointer increments that the plain loops here do not reproduce
extern "C" unsigned short* fn_803B3364(unsigned short* dst, const unsigned short* src, unsigned long n) {
    unsigned short* d0 = dst;
    if (dst < src) {
        while (n--) *dst++ = *src++;
    } else if (src < dst) {
        unsigned short* de = dst + n;
        const unsigned short* se = src + n;
        while (n--) *--de = *--se;
    }
    return d0;
}

extern "C" void* fn_803B3B28(void* self, short del);

// 0x803B3534: static initialiser of the TU (class descriptors, registrar objects, the 6-entry table, guards)

static inline void Cp3(void* d, const void* src) {
    const unsigned long* s = (const unsigned long*)src;
    unsigned long a = s[0];
    unsigned long b = s[1];
    unsigned long* o = (unsigned long*)d;
    o[0] = a; o[1] = b; o[2] = s[2];
}

// NONMATCHING: 89% register allocation of the table fill (base registers r3/r4 vs r30) and the zero loop (bne instead of bdnz)
extern "C" void fn_803B3534() {
    lbl_805406F8.vp = (char*)lbl_80499520 + 0x87;
    lbl_805406F8.p4 = &lbl_8054D8A8;
    lbl_805406F8.z8 = 0;
    lbl_805406F8.p0c = &lbl_8054ECA8;
    lbl_805406F8.b10 = 1; lbl_805406F8.b11 = 0; lbl_805406F8.b12 = 0; lbl_805406F8.b13 = 0; lbl_805406F8.b14 = 0;
    fn_804012AC(&lbl_8054ECAC);
    lbl_8054ECAC = lbl_80497EA0; fn_80402030(&lbl_8054ECAC);
    lbl_8054ECAC = lbl_80498DE8; fn_80402030(&lbl_8054ECAC);
    lbl_8054ECAC = lbl_8049A838; fn_80402030(&lbl_8054ECAC);
    lbl_8054ECAC = lbl_80499458; fn_80402030(&lbl_8054ECAC);
    __register_global_object(&lbl_8054ECAC, (void*)fn_803B2FB8, lbl_80540710);

    fn_8040085C(lbl_80540728, 0x68, 1, 0, 0);
    *(void**)lbl_80540728 = lbl_804994F4;
    __register_global_object(lbl_80540728, (void*)fn_803B3B28, lbl_8054071C);

    Ent* e = (Ent*)lbl_80540748;
    e[0].vp = lbl_80499500;
    e[0].f4 = 0; e[0].f8 = 0;
    {
        const unsigned long* s0 = (const unsigned long*)lbl_8042DF28;
        unsigned long a = s0[0], b = s0[1];
        unsigned long* d = (unsigned long*)&e[0].t1;
        d[0] = a; d[1] = b; d[2] = s0[2];
        d = (unsigned long*)&e[0].t2;
        d[0] = a; d[1] = b; d[2] = s0[2];
    }
    e[0].c = 0;
    e[1].vp = lbl_80499500;
    e[1].f4 = 0x55; e[1].f8 = 0;
    Cp3(&e[1].t1, lbl_80499488); Cp3(&e[1].t2, lbl_8049947C);
    e[1].c = 0;
    e[2].vp = lbl_80499500;
    e[2].f4 = 0x56; e[2].f8 = 0;
    Cp3(&e[2].t1, lbl_804994A0); Cp3(&e[2].t2, lbl_80499494);
    e[2].c = 0;
    e[3].vp = lbl_80499500;
    e[3].f4 = 0x15; e[3].f8 = 2;
    Cp3(&e[3].t1, lbl_804994B8); Cp3(&e[3].t2, lbl_804994AC);
    e[3].c = 0;
    e[4].vp = lbl_80499500;
    e[4].f4 = 0x16; e[4].f8 = 0;
    Cp3(&e[4].t1, lbl_804994D0); Cp3(&e[4].t2, lbl_804994C4);
    e[4].c = 0;
    e[5].vp = lbl_80499500;
    e[5].f4 = 0x52; e[5].f8 = 0;
    Cp3(&e[5].t1, lbl_804994E8); Cp3(&e[5].t2, lbl_804994DC);
    e[5].c = 0;

    char* obj = lbl_80540838;
    *(unsigned long*)(obj + 4) = 0;
    *(unsigned long*)(obj + 8) = 0;
    *(unsigned long*)(obj + 0xc) = 0;
    *(void**)obj = lbl_8049CAC8;
    {
        unsigned long* r = (unsigned long*)(obj + 0xc);
        unsigned long i = 0x3a;
        do {
            r[1] = 0;
            r += 2;
            *r = 0;
        } while (--i);
    }
    obj[0x1e0] = 0; obj[0x1e1] = 0; obj[0x1e2] = 0;
    {
        Ent* p = e;
        Ent* q = e;
        for (unsigned long i = 0; i < 6; i++) {
            if (p->f4 != 0) fn_803F0E08(obj, q);
            p++; q++;
        }
    }

    if (lbl_8054EB8D == 0) {
        fn_8040085C(lbl_8053F284, 0x14, 0, 0x20, (long)(lbl_80499520 + 0x94));
        *(void**)lbl_8053F284 = lbl_804974C0;
        __register_global_object(lbl_8053F284, (void*)fn_8039BD0C, lbl_80540A1C);
        lbl_8054EB8D = 1;
    }
    if (lbl_8054EB98 == 0) {
        fn_8040085C(lbl_8053F3B8, 0xc, 0, 0x20, (long)(lbl_80499520 + 0x94));
        *(void**)lbl_8053F3B8 = lbl_804976F0;
        __register_global_object(lbl_8053F3B8, (void*)fn_8039C49C, lbl_80540A28);
        lbl_8054EB98 = 1;
    }
    if (lbl_8054EC9C == 0) {
        fn_8040085C(lbl_80540388, 0xc, 0, 0x20, (long)(lbl_80499520 + 0x94));
        *(void**)lbl_80540388 = lbl_80499158;
        __register_global_object(lbl_80540388, (void*)fn_803AFC68, lbl_80540A34);
        lbl_8054EC9C = 1;
    }
    if (lbl_8054EB9F == 0) {
        fn_804012AC(&lbl_8054EB48);
        lbl_8054EB48 = lbl_80497468; fn_80402030(&lbl_8054EB48);
        lbl_8054EB48 = lbl_804974D0; fn_80402030(&lbl_8054EB48);
        __register_global_object(&lbl_8054EB48, (void*)fn_8039C98C, lbl_80540A40);
        lbl_8054EB9F = 1;
    }
    if (lbl_8054EBAA == 0) {
        fn_804012AC(&lbl_8054EB74);
        lbl_8054EB74 = lbl_80497468; fn_80402030(&lbl_8054EB74);
        lbl_8054EB74 = lbl_80497700; fn_80402030(&lbl_8054EB74);
        __register_global_object(&lbl_8054EB74, (void*)fn_8039D014, lbl_80540A4C);
        lbl_8054EBAA = 1;
    }
    if (lbl_8054EC9E == 0) {
        fn_804012AC(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80497468; fn_80402030(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80499168; fn_80402030(&lbl_8054EC94);
        __register_global_object(&lbl_8054EC94, (void*)fn_803AFB9C, lbl_80540A58);
        lbl_8054EC9E = 1;
    }
}

// 0x803B3B28: scalar deleting destructor (base fn_804008CC, delete through the Magma hook)
extern "C" void* fn_803B3B28(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803B3B94: field at +4
extern "C" unsigned long fn_803B3B94(char* self) { return *(unsigned long*)(self + 4); }

// 0x803B3B9C: self->f8 | (ptmf(self+0x18) ? 0x10 : 0) | (ptmf(self+0xc) ? 8 : 0)
extern "C" int __ptmf_test(void* p);
extern "C" long fn_803B3B9C(char* self) {
    long a = __ptmf_test(self + 0x18) != 0 ? 0x10 : 0;
    long b = __ptmf_test(self + 0xc) != 0 ? 0x8 : 0;
    return *(long*)(self + 8) | (b | a);
}

// 0x803B3C08: byte at +0x24
extern "C" unsigned long fn_803B3C08(void* self) { return ((unsigned char*)self)[0x24]; }

// 0x803B3C10 / 0x803B3C44: calls through the member-function pointers stored in the holder object
// NONMATCHING: 99% the original calls the runtime thunk fn_802A61B4 for fn_803B3C10 (the call here uses __ptmf_scall)
class PMVClass { public: virtual void vf(); };
typedef void (PMVClass::*PMFV)(long, long);
class PMClass;
typedef void (PMClass::*PMF)(long, long);
extern "C" void fn_803B3C10(PMVClass* a, char* self, long x, long y) { (a->*(*(PMFV*)(self + 0xc)))(x, y); }
extern "C" void fn_803B3C44(char* self, PMClass* a, long x, long y) { (a->*(*(PMF*)(self + 0x18)))(x, y); }

// 0x803B3C7C: class id value
extern "C" unsigned long fn_803B3C7C() { return lbl_80550FF8; }
