// Magma "Handler" TU, packet D0732 (speed mode = default "magma" profile, no include).
// 0x803FBDA8-0x803FD5BC: handler record serialisers. arg0 = handler (vptr, reader at +0x20), arg1 = record.
// Reader calls go through slot k at 8+4k of the vtable; the classes below only declare the slots used here.
struct Rd; struct Hn; struct Wr; struct Ob; struct Gn;

// Handler object (arg0): slot k at 8+4k; reader pointer at +0x20
struct Hn {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21();
    virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26();
    virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36();
    virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46();
    virtual void s47(); virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55(); virtual void s56(void*);
};

// reader object (Hn+0x20)
struct Rd {
    virtual long s0(); virtual Rd* s1(void*); virtual Rd* s2(void*); virtual Rd* s3(void*); virtual void s4();
    virtual void s5(); virtual Rd* s6(void*); virtual void s7(); virtual Rd* s8(void*); virtual void s9();
    virtual void s10(void*, long);
};

// writer object (arg1)
struct Wr {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual void s17(); virtual void s18(void*); virtual void s19(); virtual void s20(); virtual void s21();
    virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26();
    virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36();
    virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40(void*, long); virtual void s41();
    virtual void s42(long); virtual void s43();
};

// small object: item / sub-object
struct Ob {
    virtual long s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(void*);
    virtual void s5(); virtual void s6(); virtual void s7(void*); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15();
};

// forwarding object (tail calls)
struct Gn {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21();
    virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26();
    virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36();
};

// ---- helpers ----
#define FLD(p, t, o) (*(t*)((char*)(p) + (o)))
#define RD(h) (*(Rd**)((char*)(h) + 0x20))          // reader object of a handler (+0x20)

struct Pair2s { short a, b; };
struct B8 { unsigned char b7 : 1, b6 : 1, b5 : 1, b4 : 1, b3 : 1, b2 : 1, b1 : 1, b0 : 1; };
struct W2C { unsigned long hi : 12; unsigned long m : 3; unsigned long lo : 17; };
struct Top8 { unsigned long a : 8; unsigned long rest : 24; };
struct GlobCb { char pad[0x9c]; void (*fn)(); };   // global manager: callback at +0x9C
struct MgmStr { char buf[12]; };                   // MSL string (12 bytes)

extern "C" {
extern void* lbl_8054EB10;
extern void (*lbl_8054DA1C)(void*);
extern void* (*lbl_8054DA18)(long, long);
void* fn_80402018(unsigned char i);                // table entry (HANDLER_80400974)
void* fn_803FBFC4(unsigned char i);
void fn_803F9974(void*, void*);
void fn_803F9978(void*);
void fn_803F997C();
void fn_803F9980(void*);
void fn_803A01E0(void*, void*);
unsigned char fn_803C9874(void*, long, long, long);
void fn_803CA050(void*, long);
void fn_803CA0DC(void*, short*);
void* fn_803EA0CC();
void* fn_803EA6CC(void*, unsigned long);
Ob* fn_803EBCD8(long);
void fn_803B30B0(void*, void*);
void fn_803E13AC(void*, void*);
void fn_8039A7C4(void*, long);
void fn_803BCB04(void*, long, long);
long fn_803FF0C4(void*);
void fn_803C5BD0(void*, long, long);
void fn_803B114C(void*, void*, long);
long fn_803FF2C0(void*);
void fn_8041B0E0(long, long);
void fn_8041B0F4(long, long);
void fn_8041B110(long, long);
void fn_8041B12C(long, long);
void fn_8041B148(long, long);
void fn_8041B164(long, long);
void fn_8041A910(long, long);
long fn_8041C720(void*, long);
void fn_803D4DA8(long, unsigned char*, long*);
void fn_803D613C(long, long);
void fn_803E1E30(long);
void fn_803B7608(long, unsigned char*, unsigned char, long*);
void fn_803DC740(long, unsigned char*);
void fn_803DC798(long, unsigned char*, unsigned char, long*);
void fn_803D93E0(void*, long);
void fn_803D93C0(void*, long);
void fn_803D91D8(void*, Ob*);
void fn_803FCB24(void*, long);
void fn_803FC9EC(void*, long);
}

// 0x803FBDA8: serialise a handler's properties into its runtime record (reads the reader, writes arg1)
// NONMATCHING: 93.5% register allocation of arg0/arg1 and the loop counter (r28/r29 in the original)
extern "C" void fn_803FBDA8(void* arg0, void* arg1) {
    GlobCb* g = (GlobCb*)lbl_8054EB10;
    if (g->fn) g->fn();
    fn_803F9974(arg0, arg1);
    ((Hn*)arg0)->s56(arg1);
    FLD(arg1, unsigned long, 0x30) = FLD(arg1, unsigned long, 8);
    fn_803A01E0(arg1, arg1);
    long sp14, sp10, spC;
    RD(arg0)->s1(&sp14)->s1(&sp10)->s1(&spC);
    FLD(arg1, short, 0x18) = (short)(1000 / sp14);
    fn_803C9874(arg1, (long)(unsigned short)(1000 / sp14) * sp10, 0, 0);
    fn_803CA050(arg1, spC);
    for (long i = 0; i < spC; i++) {
        unsigned char sp8;
        RD(arg0)->s6(&sp8);
        long temp31 = (long)fn_803FBFC4(FLD(arg0, unsigned char, sp8 + 0x34));
        Ob* it = (Ob*)fn_803EA6CC(fn_803EA0CC(), (unsigned long)temp31);
        it->s4(arg0);
        ((Wr*)arg1)->s18(it);
        fn_803C9874(arg1, 0, 0, 0);
    }
    short sp18 = 0, sp1A = 0, sp1C = 0, sp1E = 0;
    RD(arg0)->s3(&sp18)->s3(&sp1A)->s3(&sp1C)->s3(&sp1E);
    fn_803CA0DC(arg1, &sp18);
    fn_803F9978(arg0);
}

// 0x803FBFC4: table entry for a byte index (tail call)
extern "C" void* fn_803FBFC4(unsigned char i) { return fn_80402018(i); }

// 0x803FBFCC: read the handler's text/layout (fields +0x24..+0x2C) and push the record into arg1
// NONMATCHING: 92.4% stack-slot layout of the locals (sp20/sp24, sp30) and two byte stores
extern "C" void fn_803FBFCC(void* arg0, void* arg1) {
    ((Hn*)arg0)->s5();
    unsigned char spD;
    RD(arg0)->s8(&spD);
    if ((signed char)spD == 1) {
        long sp28 = 0, sp2C = 0;
        long sp24, sp20;
        RD(arg0)->s2(&sp24);
        RD(arg0)->s2(&sp20);
        sp28 = sp24;
        sp2C = sp20;
        ((Wr*)arg1)->s40(&sp28, 0);
    } else {
        long sp1C;
        RD(arg0)->s2(&sp1C);
        long var_r31 = (sp1C + 1) * 2;
        if (var_r31 < 0x400) var_r31 = 0x400;
        if (var_r31 > (long)FLD(arg0, long, 0x28)) {
            if (FLD(arg0, long, 0x24) != 0) lbl_8054DA1C((void*)FLD(arg0, long, 0x24));
            FLD(arg0, void*, 0x24) = lbl_8054DA18(var_r31, 0);
            FLD(arg0, long, 0x28) = var_r31;
        }
        FLD(arg0, long, 0x2C) = 0;
        long temp_r31 = FLD(arg0, long, 0x24);
        *(short*)(temp_r31 + sp1C * 2) = 0;
        RD(arg0)->s10((void*)temp_r31, sp1C);
        MgmStr sp30;
        fn_803E13AC(&sp30, (void*)temp_r31);
        fn_803B30B0((char*)arg1 + 0x18, &sp30);
        ((Wr*)arg1)->s43();
        FLD(arg1, short, 0x3A) = -1;
        FLD(arg1, short, 0x3C) = -1;
        FLD(arg1, short, 0x3E) = -1;
        fn_803C5BD0(arg1, 0, 1);
        fn_8039A7C4(&sp30, 0);
        FLD(arg0, long, 0x2C) = 1;
    }
    long sp18, sp14;
    RD(arg0)->s1(&sp18)->s1(&sp14);
    FLD(arg1, long, 0x24) = sp18;
    FLD(arg1, short, 0x3A) = -1;
    FLD(arg1, short, 0x3C) = -1;
    FLD(arg1, short, 0x3E) = -1;
    FLD(arg1, long, 0x28) = sp14;
    unsigned char spB, spA, sp9, spC;
    RD(arg0)->s8(&spB)->s8(&spA)->s8(&sp9)->s8(&spC);
    unsigned char t38 = FLD(arg1, unsigned char, 0x38);
    t38 = (t38 & ~0x80) | ((((signed char)spB - 1) == 0) << 7);
    FLD(arg1, unsigned char, 0x38) = t38;
    FLD(arg1, short, 0x3A) = -1;
    FLD(arg1, short, 0x3C) = -1;
    FLD(arg1, short, 0x3E) = -1;
    t38 = (t38 & ~0x40) | ((((signed char)spA - 1) == 0) << 6);
    FLD(arg1, unsigned char, 0x38) = t38;
    FLD(arg1, short, 0x3A) = -1;
    FLD(arg1, short, 0x3C) = -1;
    FLD(arg1, short, 0x3E) = -1;
    t38 = (t38 & ~0x20) | ((((signed char)sp9 - 1) == 0) << 5);
    FLD(arg1, unsigned char, 0x38) = t38;
    FLD(arg1, short, 0x3A) = -1;
    FLD(arg1, short, 0x3C) = -1;
    FLD(arg1, short, 0x3E) = -1;
    FLD(arg1, unsigned char, 0x38) = (unsigned char)((t38 & ~0x10) | ((((signed char)spC - 1) == 0) << 4));
    FLD(arg1, short, 0x3A) = -1;
    FLD(arg1, short, 0x3C) = -1;
    FLD(arg1, short, 0x3E) = -1;
    fn_803C5BD0(arg1, 0, 1);
    unsigned char sp8;
    RD(arg0)->s8(&sp8);
    if ((signed char)sp8 != 0) {
        long sp10;
        RD(arg0)->s2(&sp10);
    }
}

// 0x803FC350: copy the flags of a handler record (arg0) into arg1
// NONMATCHING: 96.5% per-bit read-modify-write of the flag byte (original keeps the byte in one register)
extern "C" void fn_803FC350(void* arg0, void* arg1) {
    ((Hn*)arg0)->s6();
    FLD(arg1, long, 0x40) = fn_803FF0C4(arg0);
    FLD(arg1, short, 0x3A) = -1;
    FLD(arg1, short, 0x3C) = -1;
    FLD(arg1, short, 0x3E) = -1;
    fn_803C5BD0(arg1, 0, 1);
    unsigned char spB, spA, sp9, sp8;
    long spC;
    RD(arg0)->s8(&spB)->s8(&spA)->s8(&sp9);
    B8* f48 = (B8*)((char*)arg1 + 0x48);
    f48->b7 = ((signed char)spB == 1);
    f48->b5 = ((signed char)spA == 1);
    f48->b6 = ((signed char)sp9 == 1);
    RD(arg0)->s1(&spC);
    ((Top8*)((char*)arg1 + 0x50))->a = spC;
    RD(arg0)->s8(&sp8);
    ((B8*)((char*)arg1 + 0x51))->b7 = ((signed char)sp8 != 0);
}

// 0x803FC4C0: copy the flags and the packed fields of a handler record into arg1
struct Bits18 { unsigned long a : 8; unsigned long b : 4; unsigned long c : 4; unsigned long rest : 16; };
struct Bits1A { unsigned char f : 1; unsigned char rest : 7; };
// NONMATCHING: 94.0% order of the two rlwimi into the packed word
extern "C" void fn_803FC4C0(void* arg0, void* arg1) {
    FLD(arg1, long, 0x1C) = fn_803FF2C0(arg0);
    long sp14;
    RD(arg0)->s1(&sp14);
    ((Bits18*)((char*)arg1 + 0x18))->a = sp14;
    unsigned char sp8;
    RD(arg0)->s8(&sp8);
    ((Bits1A*)((char*)arg1 + 0x1A))->f = (signed char)sp8 != 0;
    long sp10, spC;
    RD(arg0)->s1(&sp10)->s1(&spC);
    ((Bits18*)((char*)arg1 + 0x18))->b = sp10;
    ((Bits18*)((char*)arg1 + 0x18))->c = spC;
}

// 0x803FC5A0: two flags (bits 7 and 6 of +0x19) and a byte (+0x18)
extern "C" void fn_803FC5A0(void* arg0, void* arg1) {
    unsigned char sp9, sp8;
    long spC;
    RD(arg0)->s8(&sp9)->s8(&sp8);
    ((B8*)((char*)arg1 + 0x19))->b7 = ((signed char)sp9 != 0);
    ((B8*)((char*)arg1 + 0x19))->b6 = ((signed char)sp8 != 0);
    RD(arg0)->s1(&spC);
    ((Top8*)((char*)arg1 + 0x18))->a = spC;
}

// 0x803FC668: copy the reader values into arg1 and forward to the four sub-objects
// NONMATCHING: 99.2% one clrlwi in the flag byte
extern "C" void fn_803FC668(void* arg0, void* arg1) {
    ((Hn*)arg0)->s5();
    long sp20, sp1C, sp18, sp14, sp10;
    unsigned char spC;
    RD(arg0)->s1(&sp20)->s1(&sp1C)->s1(&sp18)->s1(&sp14)->s1(&sp10)->s8(&spC);
    fn_803BCB04(arg1, sp20, sp1C);
    FLD(arg1, long, 0x20) = sp18;
    FLD(arg1, long, 0x10C) = sp14;
    FLD(arg1, long, 0x18) = sp10;
    ((B8*)((char*)arg1 + 0x1C))->b7 = ((signed char)spC == 1);
    unsigned char spB, spA, sp9, sp8;
    RD(arg0)->s8(&spB);
    if ((signed char)spB != 0) ((Ob*)((char*)arg1 + 0x54))->s4(arg0);
    RD(arg0)->s8(&spA);
    if ((signed char)spA != 0) ((Ob*)((char*)arg1 + 0x70))->s4(arg0);
    RD(arg0)->s8(&sp9);
    if ((signed char)sp9 != 0) ((Ob*)((char*)arg1 + 0x8C))->s4(arg0);
    RD(arg0)->s8(&sp8);
    if ((signed char)sp8 != 0) ((Ob*)((char*)arg1 + 0xA8))->s4(arg0);
}

// 0x803FC870: copy two flags and forward nine slots to the setters
extern "C" void fn_803FC870(void* arg0, void* arg1) {
    ((Hn*)arg0)->s5();
    unsigned char sp9, sp8;
    RD(arg0)->s8(&sp9);
    FLD(arg1, unsigned char, 0x100) = (unsigned char)((signed char)sp9 != 0);
    RD(arg0)->s8(&sp8);
    FLD(arg1, unsigned char, 0x101) = (unsigned char)((signed char)sp8 != 0);
    fn_803FCB24(arg0, fn_8041C720(arg1, 0));
    fn_803FC9EC(arg0, fn_8041C720(arg1, 1));
    fn_803FC9EC(arg0, fn_8041C720(arg1, 2));
    fn_803FC9EC(arg0, fn_8041C720(arg1, 3));
    fn_803FC9EC(arg0, fn_8041C720(arg1, 4));
    fn_803FCB24(arg0, fn_8041C720(arg1, 5));
    fn_803FCB24(arg0, fn_8041C720(arg1, 6));
    fn_803FCB24(arg0, fn_8041C720(arg1, 7));
    fn_803FCB24(arg0, fn_8041C720(arg1, 8));
}

// 0x803FC9EC: write the reader's flags for one index (fn_8041B0xx setters)
extern "C" void fn_803FC9EC(void* arg0, long arg1) {
    fn_8041B0E0(arg1, fn_803FF2C0(arg0));
    long spC;
    unsigned char spB, spA, sp9, sp8;
    RD(arg0)->s1(&spC);
    fn_8041B0F4(arg1, spC);
    RD(arg0)->s8(&spB);
    fn_8041B110(arg1, (signed char)spB != 0);
    RD(arg0)->s8(&spA);
    fn_8041B12C(arg1, (signed char)spA != 0);
    RD(arg0)->s8(&sp9);
    fn_8041B148(arg1, (signed char)sp9 != 0);
    RD(arg0)->s8(&sp8);
    fn_8041B164(arg1, (signed char)sp8 != 0);
}

// 0x803FCB24: as 803FC9EC with a different field order and a final value (fn_8041A910)
extern "C" void fn_803FCB24(void* arg0, long arg1) {
    fn_8041B0E0(arg1, fn_803FF2C0(arg0));
    long sp10;
    long spC;
    unsigned char spB, spA, sp9, sp8;
    RD(arg0)->s1(&spC);
    fn_8041B0F4(arg1, spC);
    RD(arg0)->s8(&sp8);
    fn_8041B110(arg1, (signed char)sp8 != 0);
    RD(arg0)->s8(&sp9);
    fn_8041B12C(arg1, (signed char)sp9 != 0);
    RD(arg0)->s8(&spA);
    fn_8041B148(arg1, (signed char)spA != 0);
    RD(arg0)->s8(&spB);
    fn_8041B164(arg1, (signed char)spB != 0);
    RD(arg0)->s1(&sp10);
    fn_8041A910(arg1, sp10);
}

// 0x803FCC80: string/list record: either two pointers or a counted array built from the reader
// NONMATCHING: 96.9% frame size 0x50 in the original (extra locals)
extern "C" void fn_803FCC80(void* arg0, void* arg1) {
    ((Hn*)arg0)->s5();
    unsigned char sp9;
    RD(arg0)->s8(&sp9);
    if ((signed char)sp9 == 1) {
        long sp20 = 0, sp24 = 0;
        long sp18, sp14;
        RD(arg0)->s2(&sp18);
        RD(arg0)->s2(&sp14);
        sp20 = sp18;
        sp24 = sp14;
        fn_803B114C(arg1, &sp20, 0);
    } else {
        long sp10;
        RD(arg0)->s2(&sp10);
        long var_r29 = (sp10 + 1) * 2;
        if (var_r29 < 0x400) var_r29 = 0x400;
        if (var_r29 > (long)FLD(arg0, long, 0x28)) {
            if (FLD(arg0, long, 0x24) != 0) lbl_8054DA1C((void*)FLD(arg0, long, 0x24));
            FLD(arg0, void*, 0x24) = lbl_8054DA18(var_r29, 0);
            FLD(arg0, long, 0x28) = var_r29;
        }
        FLD(arg0, long, 0x2C) = 0;
        long temp_r28 = FLD(arg0, long, 0x24);
        *(short*)(temp_r28 + sp10 * 2) = 0;
        RD(arg0)->s10((void*)temp_r28, sp10);
        MgmStr sp28;
        fn_803E13AC(&sp28, (void*)temp_r28);
        fn_803B30B0((char*)arg1 + 0x18, &sp28);
        FLD(arg1, short, 0x44) = -1;
        FLD(arg1, short, 0x46) = -1;
        FLD(arg1, short, 0x48) = -1;
        FLD(arg1, long, 0x54) = 0;
        fn_8039A7C4(&sp28, 0);
        FLD(arg0, long, 0x2C) = 1;
    }
    FLD(arg1, long, 0x40) = fn_803FF2C0(arg0);
    unsigned char sp8;
    RD(arg0)->s8(&sp8);
    if ((signed char)sp8 != 0) ((Ob*)((char*)arg1 + 0x24))->s4(arg0);
    long spC;
    RD(arg0)->s2(&spC);
    ((Wr*)arg1)->s42(spC);
}

// 0x803FCEBC: forward to a fixed slot (tail call)
extern "C" void fn_803FCEBC(Gn* self) { self->s13(); }

// 0x803FCECC: counted list of (kind, flag, value) entries read from the reader
// NONMATCHING: 99.8% stack-slot layout of the loop locals
extern "C" void fn_803FCECC(void* arg0, long arg1) {
    ((Hn*)arg0)->s13();
    long sp18;
    RD(arg0)->s2(&sp18);
    for (unsigned long var_r31 = 0; var_r31 < (unsigned long)sp18; var_r31++) {
        unsigned char spD;
        unsigned char spC;
        long sp14;
        RD(arg0)->s6(&spD)->s6(&spC)->s2(&sp14);
        long sp10 = sp14;
        unsigned char sp8 = spD;
        fn_803B7608(arg1, &sp8, spC, &sp10);
    }
}

// 0x803FCFAC / 0x803FCFBC / 0x803FCFCC: forward to a fixed slot (tail calls)
extern "C" void fn_803FCFAC(Gn* self) { self->s14(); }
extern "C" void fn_803FCFBC(Gn* self) { self->s15(); }
extern "C" void fn_803FCFCC(Gn* self) { self->s16(); }

// 0x803FCFDC: list of entries from the reader, then one flag
// NONMATCHING: 99.8% stack-slot layout of the loop locals
extern "C" void fn_803FCFDC(void* arg0, long arg1) {
    ((Hn*)arg0)->s19();
    long sp18;
    RD(arg0)->s2(&sp18);
    for (unsigned long var_r31 = 0; var_r31 < (unsigned long)sp18; var_r31++) {
        unsigned char spD;
        long sp14;
        RD(arg0)->s6(&spD)->s2(&sp14);
        long sp10 = sp14;
        unsigned char sp8 = spD;
        fn_803D4DA8(arg1, &sp8, &sp10);
    }
    unsigned char spC;
    RD(arg0)->s8(&spC);
    fn_803D613C(arg1, (signed char)spC != 0);
    fn_803E1E30(arg1);
}


// 0x803FD0E0: read six 32-bit values into arg1's table at +0x54
// NONMATCHING: 98.9% loop counter register order (r30/r31)
extern "C" void fn_803FD0E0(void* arg0, void* arg1) {
    ((Hn*)arg0)->s19();
    long var_r30 = 0;
    long var_r31 = 0;
    do {
        long sp8;
        RD(arg0)->s1(&sp8);
        *(long*)((char*)FLD(arg1, void*, 0x54) + var_r31) = sp8;
        var_r30 += 1;
        var_r31 += 4;
    } while (var_r30 < 6);
}

// 0x803FD170: read twelve 32-bit values into arg1's table at +0x54
// NONMATCHING: 98.9% loop counter register order (r30/r31)
extern "C" void fn_803FD170(void* arg0, void* arg1) {
    ((Hn*)arg0)->s19();
    long var_r30 = 0;
    long var_r31 = 0;
    do {
        long sp8;
        RD(arg0)->s1(&sp8);
        *(long*)((char*)FLD(arg1, void*, 0x54) + var_r31) = sp8;
        var_r30 += 1;
        var_r31 += 4;
    } while (var_r30 < 0xC);
}

// 0x803FD200: two negated shorts from the reader into arg1 (+0x58, +0x5A)
// NONMATCHING: 99.8% stack-slot layout of the pair temporaries
extern "C" void fn_803FD200(void* arg0, void* arg1) {
    ((Hn*)arg0)->s19();
    short sp10 = 0, sp12 = 0;
    RD(arg0)->s3(&sp10)->s3(&sp12);
    Pair2s p;
    p.a = -sp10;
    p.b = -sp12;
    Pair2s q = p;
    FLD(arg1, short, 0x58) = q.a;
    FLD(arg1, short, 0x5A) = q.b;
}

// 0x803FD2B4: load an object record: flags, a counted list of items, then close it (fn_803F9980)
// NONMATCHING: 98.6% loop counter register and reader reload order
extern "C" void fn_803FD2B4(void* arg0, void* arg1) {
    fn_803F997C();
    ((Hn*)arg0)->s56(arg1);
    fn_803A01E0(arg1, arg1);
    unsigned char sp9, sp8;
    long sp10;
    RD(arg0)->s8(&sp9)->s8(&sp8)->s1(&sp10);
    ((B8*)((char*)arg1 + 0x2E))->b7 = ((signed char)sp8 != 0);
    fn_803D93E0(arg1, (signed char)sp9 == 0);
    ((W2C*)((char*)arg1 + 0x2C))->m = sp10;
    long spC;
    RD(arg0)->s1(&spC);
    fn_803D93C0(arg1, spC);
    for (long var_r28 = 0; var_r28 < spC; var_r28++) {
        Ob* temp_r3_3 = FLD(arg1, Ob*, 0x14);
        long temp_r29 = temp_r3_3->s0();
        fn_803EA0CC();
        Ob* temp_r3_4 = fn_803EBCD8(temp_r29);
        temp_r3_4->s4(arg0);
        fn_803D91D8(arg1, temp_r3_4);
    }
    Ob* temp_r3_5 = FLD(FLD(arg1, Ob*, 0x14), Ob*, 0x8);
    temp_r3_5->s7((void*)*(long*)(*(char**)((char*)arg1 + 0x18) + 0x14));
    Ob* temp_r3_6 = FLD(FLD(arg1, Ob*, 0x14), Ob*, 0x8);
    temp_r3_6->s15();
    Ob* temp_r3_7 = FLD(arg1, Ob*, 0x14);
    temp_r3_7->s4(arg0);
    fn_803F9980(arg0);
}

// 0x803FD488: counted list of (key, value) pairs then one byte (fn_803DC740)
// NONMATCHING: 98.9% stack-slot layout of the locals
extern "C" void fn_803FD488(void* arg0, long arg1) {
    ((Hn*)arg0)->s25();
    long sp1C;
    RD(arg0)->s2(&sp1C);
    for (unsigned long var_r31 = 0; var_r31 < (unsigned long)sp1C; var_r31++) {
        unsigned char sp12, sp11;
        long sp18;
        RD(arg0)->s6(&sp12)->s6(&sp11)->s2(&sp18);
        long sp14 = sp18;
        unsigned char spC = sp12;
        fn_803DC798(arg1, &spC, sp11, &sp14);
    }
    long sp10;
    RD(arg0)->s8(&sp10);
    unsigned char sp8 = (unsigned char)(signed char)sp10;
    fn_803DC740(arg1, &sp8);
}

// 0x803FD59C / 0x803FD5AC: forward to a fixed slot (tail calls)
extern "C" void fn_803FD59C(Gn* self) { self->s36(); }
extern "C" void fn_803FD5AC(Gn* self) { self->s36(); }
