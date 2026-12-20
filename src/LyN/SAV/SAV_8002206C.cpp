// Save data (SAV_b slot records): 0xE0-byte slot records per slot, copied into the save buffer object lbl_804A1380.

extern "C" int fn_8003C590(char* buf, const char* fmt, ...);        // sprintf
extern "C" int fn_800068C0(const char* fmt, ...);                    // varargs error print
extern "C" unsigned char fn_8003DDF0(void);                          // random byte (OSGetTime based, no arguments)
extern "C" unsigned char fn_8003DE20(void);
extern "C" unsigned char fn_8003DE50(void);
extern "C" unsigned char fn_8003DE80(void);
extern "C" unsigned char fn_8003DEB0(void);
extern "C" unsigned short fn_8003DEE0(void);
extern "C" long fn_80021270(void);                                   // returns lbl_804A0E98[6]
extern "C" void fn_80021160(void);
extern "C" long fn_8038ADD4(void* obj);                              // obj+0x5C
extern "C" void fn_8038ADF4(void* obj, long v);                     // obj+0x80
extern "C" void fn_8038AE04(void* obj, long v);                     // obj+0x84
extern "C" void fn_8038AE24(void* obj);
extern "C" void fn_8038AED4(void* obj, const void* src, unsigned long n);
extern "C" void fn_8038B01C(void* obj, long v);                     // obj+0x89 byte
extern "C" void fn_8038B058(void* obj, long v);                     // obj+0x8A byte
extern "C" void fn_8038B068(void* obj, long a, long b, void* rec);  // memcpy rec into slot table
extern "C" unsigned char fn_8038B6C8(void* obj);                    // obj+0x88 byte
extern "C" void fn_8038B08C(void* obj);
extern "C" void fn_8038B6F8(void* obj, long v);                     // obj+0x90 byte
extern "C" void fn_8038B718(void* obj);                             // obj+0x94 object virtual call
extern "C" long fn_8038A854(void* obj);
extern "C" long fn_8038C54C(void* obj);
extern "C" long fn_8038BD64(void* obj);
extern "C" long fn_8038B700(void* obj);
extern "C" long fn_8038B710(void* obj);
extern "C" long fn_8038A7E8(void* obj);
extern "C" void fn_8038A8DC(void* obj);
extern "C" void fn_8038A924(void* obj);
extern "C" void fn_803898BC(void* obj);
extern "C" void fn_80389908(void* obj);
extern "C" void fn_8038BEC4(void* obj);
extern "C" void fn_8038BEEC(void* obj);
extern "C" void fn_8038C7F8(void* obj);
extern "C" void fn_8038C820(void* obj);
extern "C" void fn_8038B890(void* obj);
extern "C" void fn_8038B8B8(void* obj);
extern "C" void __register_global_object(void* obj, void (*dtor)(void*), void* handle);

struct SAV_Rec {                 // one slot record, 0xE0 bytes
    unsigned short f00;
    char pad02[0x02];
    unsigned long f04;
    unsigned char f08;
    unsigned char f09;
    unsigned char f0A;
    unsigned char f0B;
    unsigned char f0C;
    char pad0D[0x01];
    unsigned short f0E;
    char pad10[0xA8];
    unsigned long fB8;
    unsigned long fBC;
    char padC0[0x20];
};

extern SAV_Rec* lbl_804A0EB8[6];         // per-index record table base
extern unsigned long lbl_804A0ED0[40];   // per-index words: [i+7] = scale, [i+13] = stored value, [i+33] = flag
extern unsigned long lbl_804A0E98[8];    // current save parameters: [0] buffer, [2] size, [6] index
extern unsigned char lbl_804A1370[0x10];
extern unsigned char lbl_804A1380[];       // defined (split at its real object boundaries) before fn_80022550 below
extern unsigned char lbl_804A1424[];
extern unsigned char lbl_804A14F4[];
extern unsigned char* lbl_8054DB70;       // report object (vtable pointer at +0x88)

inline SAV_Rec* SAV_RecAt(long a, long b) { return lbl_804A0EB8[b] + a; }

struct SAV_ReportBase { char pad[0x88]; };
struct SAV_Reporter : SAV_ReportBase {     // vptr at +0x88; slot 0xC = second virtual
    virtual void Filler0();
    virtual void Report(char* buf, long idx, long flag);
};
inline void SAV_Report(char* buf, long idx, long flag) {
    ((SAV_Reporter*)lbl_8054DB70)->Report(buf, idx, flag);
}

// NONMATCHING: 99.5% only register numbers: the user-buffer pointer and the two locals of the last block get r24/r25/r24 in the
// target (r23 = n stays unused), ours reuse r23/r24/r23
extern "C" long fn_8002206C(long a, long b) {
    char buf[0x3F4];
    lbl_8054DB70 = lbl_804A14F4;
    fn_8003C590(buf, "slt_xx_%d.sav", b);
    SAV_Report(buf, a, 1);
    SAV_RecAt(a, b)->f00 = 0x6A;
    SAV_RecAt(a, b)->f04 = 1;
    unsigned char v08 = fn_8003DDF0();
    SAV_RecAt(a, b)->f08 = v08;
    unsigned char v09 = fn_8003DE20();
    SAV_RecAt(a, b)->f09 = v09;
    unsigned char v0A = fn_8003DE50();
    SAV_RecAt(a, b)->f0A = v0A;
    unsigned char v0B = fn_8003DE80();
    SAV_RecAt(a, b)->f0B = v0B;
    unsigned char v0C = fn_8003DEB0();
    SAV_RecAt(a, b)->f0C = v0C;
    unsigned short v0E = fn_8003DEE0();
    SAV_RecAt(a, b)->f0E = v0E;
    SAV_RecAt(a, b)->fB8 = lbl_804A0E98[2];
    unsigned long p, y, z;
    unsigned long f1C = a * lbl_804A0ED0[b + 7];
    long n = (a + b * fn_8038ADD4(lbl_804A1380)) * 0xE0;
    fn_8038B01C(lbl_804A1380, 1);
    fn_8038AE04(lbl_804A1380, n);
    fn_8038B068(lbl_804A1380, a, b, SAV_RecAt(a, b));
    if (lbl_804A0ED0[b + 33] != 0) {
        p = SAV_RecAt(a, b)->fBC;
        if (p == 0) {
            fn_800068C0("[SAV] SAV_b_WriteSlot: user buffer enabled but not set. Save skipped.\n");
            return 0;
        }
        fn_8038AE24(lbl_804A1380);
        fn_8038AED4(lbl_804A1380, (const void*)p, 0x2020);
        fn_8038ADF4(lbl_804A1380, f1C);
    }
    y = lbl_804A0E98[0];
    if (y != 0) {
        z = lbl_804A0E98[2];
        fn_8038AE24(lbl_804A1380);
        fn_8038AED4(lbl_804A1380, (const void*)y, z);
        fn_8038ADF4(lbl_804A1380, f1C);
    }
    return 1;
}

// NONMATCHING: 99.8% only the register of the user-buffer pointer p (target r28, the dead ED0 base; ours reuses n's r26)
extern "C" long fn_80022280(long a, long b) {
    char buf[0x408];
    lbl_8054DB70 = lbl_804A14F4;
    fn_8003C590(buf, "slt_xx_%d.sav", b);
    SAV_Report(buf, a, 1);
    long n;
    unsigned long f1C = a * lbl_804A0ED0[b + 7];
    n = (a + b * fn_8038ADD4(lbl_804A1380)) * 0xE0;
    fn_8038B01C(lbl_804A1380, 0);
    fn_8038B058(lbl_804A1380, 1);
    fn_8038AE04(lbl_804A1380, n);
    fn_8038B068(lbl_804A1380, a, b, SAV_RecAt(a, b));
    if (lbl_804A0ED0[b + 33] != 0) {
        if (SAV_RecAt(a, b)->fBC != 0) {
            fn_8038B058(lbl_804A1380, 0);
            unsigned long p = SAV_RecAt(a, b)->fBC;
            fn_8038AE24(lbl_804A1380);
            fn_8038AED4(lbl_804A1380, (const void*)p, 0x2020);
            fn_8038ADF4(lbl_804A1380, f1C);
        }
    }
    return 1;
}

extern "C" long fn_800223CC(void) {
    long r = 0;
    if (fn_80021270() != 0) {
        if (fn_8038A7E8(lbl_804A1424) != 0) {
            r = 1;
        }
    }
    return r;
}

extern "C" void fn_8002241C(void) {
}

extern "C" long fn_80022420(void) {
    return 0;
}

extern "C" long fn_80022428(void) {
    return 0;
}

extern "C" unsigned char fn_80022430(void) {
    return fn_8038B6C8(lbl_804A1380);
}

extern "C" void fn_8002243C(void) {
    fn_8038B08C(lbl_804A1380);
}

extern "C" void fn_80022448(long a, unsigned long v) {
    lbl_804A0ED0[a + 13] = v;
}

extern "C" unsigned long fn_80022460(long a) {
    return lbl_804A0ED0[a + 13];
}

extern "C" void fn_80022478(void) {
    fn_80021160();
}

extern "C" void fn_8002247C(void) {
    fn_8038B6F8(lbl_804A1380, 1);
}

extern "C" void fn_8002248C(void) {
    fn_8038B6F8(lbl_804A1380, 0);
    fn_8038B718(lbl_804A1380);
}

extern "C" long fn_800224C8(void) {
    unsigned char* o = lbl_804A1370;
    if (fn_8038A854(o + 0xB4) != 0 || fn_8038C54C(o + 0x184) != 0 || fn_8038BD64(o + 0x2E4) != 0
        || (fn_8038B700(o + 0x10) != 0 && fn_8038B710(o + 0x10) != 0)) return 1;
    return 0;
}

// Static-object registration of the five SAV_b I/O objects. The original reaches all of the unit's own .bss through one
// pooled base register, which needs the objects defined here (split at their real boundaries: each registered object is
// followed by its 0xC-byte registration handle) with pool_data on; the dtk labels 0x804A1380/1424/14F4/15A4 each span an
// object plus the next handle. The earlier functions of the file keep their extern declarations (incomplete arrays).
#pragma push
#pragma pool_data on
unsigned char lbl_804A1370[0x10];
unsigned char lbl_804A1380[0x98];
unsigned char lbl_804A1418[0xC];
unsigned char lbl_804A1424[0xC4];
unsigned char lbl_804A14E8[0xC];
unsigned char lbl_804A14F4[0xA4];
unsigned char lbl_804A1598[0xC];
unsigned char lbl_804A15A4[0xA4];
unsigned char lbl_804A1648[0xC];
unsigned char lbl_804A1654[0xA4];
extern "C" void fn_80022550(void) {
    fn_8038A8DC(lbl_804A1380);
    __register_global_object(lbl_804A1380, fn_8038A924, lbl_804A1370);
    fn_803898BC(lbl_804A1424);
    __register_global_object(lbl_804A1424, fn_80389908, lbl_804A1418);
    fn_8038BEC4(lbl_804A14F4);
    __register_global_object(lbl_804A14F4, fn_8038BEEC, lbl_804A14E8);
    fn_8038C7F8(lbl_804A15A4);
    __register_global_object(lbl_804A15A4, fn_8038C820, lbl_804A1598);
    fn_8038B890(lbl_804A1654);
    __register_global_object(lbl_804A1654, fn_8038B8B8, lbl_804A1648);
}
#pragma pop
