// Save data (SAV_b slot records): slot table lbl_804A0EB8[], per-slot words lbl_804A0ED0[], save object lbl_804A1380.

extern "C" int fn_8003C590(char* buf, const char* fmt, ...);        // sprintf
extern "C" int fn_800068C0(const char* fmt, ...);                    // varargs error print
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" long fn_8001CBD8(void* heap, unsigned long size);         // allocator
extern "C" long fn_8002121C(long slot);
extern "C" void fn_80020820(long v);
extern "C" unsigned char fn_8003DDF0(void);                          // RTC: current second
extern "C" unsigned char fn_8003DE20(void);                          // RTC: minute
extern "C" unsigned char fn_8003DE50(void);                          // RTC: hour
extern "C" unsigned char fn_8003DE80(void);                          // RTC: day of month
extern "C" unsigned char fn_8003DEB0(void);                          // RTC: month
extern "C" unsigned short fn_8003DEE0(void);                         // RTC: year
extern "C" void fn_8038ADF4(void* obj, long v);                      // obj+0x80
extern "C" void fn_8038AE04(void* obj, long v);                      // obj+0x84
extern "C" void fn_8038AE24(void* obj);                         // allocate transfer buffer if needed
extern "C" void fn_8038AA64(void* obj, long v);
extern "C" void fn_8038A898(void* obj);                         // sets current save object global
extern "C" long fn_8038ADD4(void* obj);                              // obj+0x5C
extern "C" long fn_8038AFD8(void* obj, long idx, long slot);
extern "C" void fn_8038AF1C(void* obj, long a, long b);
extern "C" void fn_8038AED4(void* obj, const void* src, unsigned long n);
extern "C" void fn_8038B01C(void* obj, long v);                      // obj+0x89 byte
extern "C" void fn_8038B058(void* obj, long v);                      // obj+0x8A byte
extern "C" void fn_8038B068(void* obj, long idx, long slot, void* rec);
extern "C" void fn_8038B444(void* obj, long code);
extern "C" struct SAV_Rec* fn_8038B03C(void* obj, long idx, long slot);

struct SAV_Rec {                 // one slot record, 0xE0 bytes
    unsigned short f00;
    char pad02[0x02];
    unsigned long f04;
    unsigned char f08;           // save timestamp: second
    unsigned char f09;           // minute
    unsigned char f0A;           // hour
    unsigned char f0B;           // day of month
    unsigned char f0C;           // month
    char pad0D[0x01];
    unsigned short f0E;          // year
    char pad10[0xA8];
    unsigned long fB8;
    unsigned long fBC;
    char padC0[0x20];
};

extern SAV_Rec* lbl_804A0EB8[6];         // per-slot record table base
extern unsigned long lbl_804A0ED0[40];   // per-slot words: [i+1] count, [i+7] scale, [i+13] stored, [i+27] capacity, [i+33] flag
extern unsigned long lbl_804A0E98[8];    // current save parameters: [0] buffer, [2] size, [6] index
extern unsigned char lbl_804A1380[0xA4]; // save object
extern unsigned char lbl_804A1424[0xD0];
extern unsigned char lbl_804A14F4[0xB0];
extern unsigned char lbl_804A15A4[];
extern unsigned char lbl_804A1654[];
extern unsigned char lbl_804A807C[];     // heap
extern char lbl_80423EB0[];              // "slt_%d_%d.sav"
extern char lbl_80423EC0[];              // "slt_xx_%d.sav"
extern char lbl_80423ED0[];              // "[SAV] SAV_b_WriteSlot: user buffer enabled but not set. Save skipped.\n"
extern unsigned char* lbl_8054DB70;      // report object (vtable pointer at +0x88)

// Current I/O operation object (lbl_804A1424/14F4/15A4/1654): vptr at +0x88 (after an 0x88-byte base).
struct SAV_ReportBase { char pad[0x88]; };
struct SAV_Report : SAV_ReportBase {
    virtual void Start(const char* name, long mode);              // 0x08
    virtual void StartIdx(const char* name, long idx, long mode); // 0x0C
    virtual long IsBusy(void);                                    // 0x10
    virtual void Finish(void);                                    // 0x14
    virtual long vf4(long a);                                     // 0x18
};

// Queue a user buffer for the next read / write of the save object, then set its position (obj+0x80).
static inline void SAV_ReadUser(long dst, long n, long pos) {
    fn_8038AE24(lbl_804A1380);
    fn_8038AF1C(lbl_804A1380, dst, n);
    fn_8038ADF4(lbl_804A1380, pos);
}

static inline void SAV_WriteUser(long src, long n, long pos) {
    fn_8038AE24(lbl_804A1380);
    fn_8038AED4(lbl_804A1380, (void*)src, n);
    fn_8038ADF4(lbl_804A1380, pos);
}

extern "C" void fn_800212E4(long slot) {
    for (unsigned long i = 0; i < lbl_804A0ED0[slot + 1]; i++) {
        unsigned long flag = lbl_804A0ED0[slot + 33];
        unsigned long keep = lbl_804A0EB8[slot][i].fBC;
        memcpy((char*)lbl_804A0EB8[slot] + i * 0xE0, fn_8038B03C(lbl_804A1380, i, slot), 0xE0);
        lbl_804A0ED0[slot + 33] = flag;
        lbl_804A0EB8[slot][i].fBC = keep;
    }
}

extern "C" void fn_8002138C(long idx, long slot) {
    lbl_804A0EB8[slot][idx].f04 = fn_8038B03C(lbl_804A1380, idx, slot)->f04;
}

extern "C" long fn_800213EC(long a, long idx, long slot) {
    lbl_8054DB70 = lbl_804A1654;
    fn_8038AE24(lbl_804A1380);
    fn_8038AE04(lbl_804A1380, (idx + slot * fn_8038ADD4(lbl_804A1380)) * 0xE0);
    ((SAV_Report*)lbl_8054DB70)->Start((const char*)a, 1);
    return 1;
}

extern "C" long fn_80021470(long a, long idx, long slot) {
    lbl_8054DB70 = lbl_804A1654;
    fn_8038AE24(lbl_804A1380);
    fn_8038AE04(lbl_804A1380, (idx + slot * fn_8038ADD4(lbl_804A1380)) * 0xE0);
    ((SAV_Report*)lbl_8054DB70)->StartIdx((const char*)a, idx, 1);
    return 1;
}

extern "C" long fn_800214F8(long arg0) {
    for (long s = 0; s < 6; s++) {
        if (lbl_804A0EB8[s] == 0) {
            lbl_804A0EB8[s] = (SAV_Rec*)fn_8001CBD8(lbl_804A807C, lbl_804A0ED0[s + 27] * 0xE0);
            memset(lbl_804A0EB8[s], 0, lbl_804A0ED0[s + 27] * 0xE0);
            for (unsigned long j = 0; j < lbl_804A0ED0[s + 27]; j++) {
                lbl_804A0EB8[s][j].f00 = 0x6A;
            }
        }
        lbl_804A0ED0[s + 13] = 0;
    }
    lbl_804A0ED0[0] = arg0;
    fn_8038AA64(lbl_804A1380, 1);
    lbl_8054DB70 = lbl_804A1424;
    fn_8038A898(lbl_804A1380);
    ((SAV_Report*)lbl_8054DB70)->Start(0, 1);
    lbl_804A0E98[6] = 1;
    return 1;
}

extern "C" long fn_80021618(void) {
    if (lbl_8054DB70 != 0) {
        if (((SAV_Report*)lbl_8054DB70)->IsBusy() == 0) {
            ((SAV_Report*)lbl_8054DB70)->Finish();
            lbl_8054DB70 = 0;
            return 1;
        }
        return 0;
    }
    return 1;
}

extern "C" long fn_80021688(long a) {
    SAV_Report* o = (SAV_Report*)lbl_8054DB70;
    if (o) {
        return o->vf4(a);
    }
    return a;
}

extern "C" long fn_80021884(long unused, long idx, long slot);
extern "C" long fn_80021BDC(long unused, long idx, long slot, long* out);

extern "C" long fn_800216B0(long idx, long slot) {
    char buf[0x400];
    lbl_8054DB70 = lbl_804A15A4;
    if (fn_8038AFD8(lbl_804A1380, idx, slot) == 0) {
        return 0;
    }
    fn_8038AE04(lbl_804A1380, (idx + slot * fn_8038ADD4(lbl_804A1380)) * 0xE0);
    fn_8003C590(buf, lbl_80423EB0, idx, slot);
    ((SAV_Report*)lbl_8054DB70)->Start(buf, 1);
    if (fn_80021884(1, idx, slot) == 0) {
        return 0;
    }
    fn_80020820(lbl_804A0ED0[slot + 7] - fn_8002121C(slot));
    if (lbl_804A0E98[0] != 0) {
        SAV_ReadUser(lbl_804A0E98[0], lbl_804A0E98[2], 0);
    }
    return 1;
}

extern "C" void fn_800217E4(long idx, long slot) {
    char buf[0x400];
    lbl_8054DB70 = lbl_804A15A4;
    fn_8038AE04(lbl_804A1380, (idx + slot * fn_8038ADD4(lbl_804A1380)) * 0xE0);
    fn_8003C590(buf, lbl_80423EB0, idx, slot);
    ((SAV_Report*)lbl_8054DB70)->Start(buf, 1);
    fn_80021884(1, idx, slot);
}

extern "C" long fn_80021884(long unused, long idx, long slot) {
    unsigned long keep = 0;
    if (lbl_804A0ED0[slot + 33] != 0) {
        keep = lbl_804A0EB8[slot][idx].fBC;
    }
    memcpy((char*)lbl_804A0EB8[slot] + idx * 0xE0, fn_8038B03C(lbl_804A1380, idx, slot), 0xE0);
    if (lbl_804A0EB8[slot][idx].f00 != 0x6A) {
        lbl_804A0EB8[slot][idx].f04 = 0;
        fn_8038B444(lbl_804A1380, 5);
        return 0;
    }
    if (lbl_804A0EB8[slot][idx].f04 != 0 && lbl_804A0ED0[slot + 33] != 0) {
        lbl_804A0EB8[slot][idx].fBC = keep;
        if (lbl_804A0EB8[slot][idx].fBC == 0) {
            lbl_804A0EB8[slot][idx].fBC = fn_8001CBD8(lbl_804A807C, 0x2020);
        }
        SAV_ReadUser(lbl_804A0EB8[slot][idx].fBC, 0x2020, 0);
    }
    return 1;
}

extern "C" long fn_800219C4(long idx, long slot) {
    long sp8 = 0;
    char buf[0x400];
    lbl_8054DB70 = lbl_804A15A4;
    if (fn_8038AFD8(lbl_804A1380, idx, slot) == 0) {
        return 0;
    }
    fn_8038AE04(lbl_804A1380, (idx + slot * fn_8038ADD4(lbl_804A1380)) * 0xE0);
    fn_8003C590(buf, lbl_80423EC0, slot);
    ((SAV_Report*)lbl_8054DB70)->StartIdx(buf, idx, 1);
    sp8 = idx * lbl_804A0ED0[slot + 7];
    if (fn_80021BDC(1, idx, slot, &sp8) == 0) {
        return 0;
    }
    fn_80020820(lbl_804A0ED0[slot + 7] - fn_8002121C(slot));
    if (lbl_804A0E98[0] != 0) {
        SAV_ReadUser(lbl_804A0E98[0], lbl_804A0E98[2], sp8);
    }
    return 1;
}

extern "C" void fn_80021B14(long idx, long slot) {
    char buf[0x400];
    long sp8 = 0;
    lbl_8054DB70 = lbl_804A15A4;
    fn_8038AE04(lbl_804A1380, (idx + slot * fn_8038ADD4(lbl_804A1380)) * 0xE0);
    fn_8003C590(buf, lbl_80423EC0, slot);
    ((SAV_Report*)lbl_8054DB70)->StartIdx(buf, idx, 1);
    sp8 = idx * lbl_804A0ED0[slot + 7];
    fn_80021BDC(1, idx, slot, &sp8);
}

extern "C" long fn_80021BDC(long unused, long idx, long slot, long* out) {
    unsigned long keep = 0;
    if (lbl_804A0ED0[slot + 33] != 0) {
        keep = lbl_804A0EB8[slot][idx].fBC;
    }
    memcpy((char*)lbl_804A0EB8[slot] + idx * 0xE0, fn_8038B03C(lbl_804A1380, idx, slot), 0xE0);
    if (lbl_804A0EB8[slot][idx].f00 != 0x6A) {
        lbl_804A0EB8[slot][idx].f04 = 0;
        fn_8038B444(lbl_804A1380, 5);
        return 0;
    }
    if (lbl_804A0EB8[slot][idx].f04 != 0 && lbl_804A0ED0[slot + 33] != 0) {
        lbl_804A0EB8[slot][idx].fBC = keep;
        if (lbl_804A0EB8[slot][idx].fBC == 0) {
            lbl_804A0EB8[slot][idx].fBC = fn_8001CBD8(lbl_804A807C, 0x2020);
        }
        SAV_ReadUser(lbl_804A0EB8[slot][idx].fBC, 0x2020, *out);
    }
    return 1;
}

extern "C" long fn_80021D24(long idx, long slot) {
    char buf[0x400];
    lbl_8054DB70 = lbl_804A14F4;
    fn_8003C590(buf, lbl_80423EB0, idx, slot);
    ((SAV_Report*)lbl_8054DB70)->Start(buf, 1);
    lbl_804A0EB8[slot][idx].f00 = 0x6A;
    lbl_804A0EB8[slot][idx].f04 = 1;
    lbl_804A0EB8[slot][idx].f08 = fn_8003DDF0();
    lbl_804A0EB8[slot][idx].f09 = fn_8003DE20();
    lbl_804A0EB8[slot][idx].f0A = fn_8003DE50();
    lbl_804A0EB8[slot][idx].f0B = fn_8003DE80();
    lbl_804A0EB8[slot][idx].f0C = fn_8003DEB0();
    lbl_804A0EB8[slot][idx].f0E = fn_8003DEE0();
    lbl_804A0EB8[slot][idx].fB8 = lbl_804A0E98[2];
    long pos = (idx + slot * fn_8038ADD4(lbl_804A1380)) * 0xE0;
    fn_8038B01C(lbl_804A1380, 1);
    fn_8038AE04(lbl_804A1380, pos);
    fn_8038B068(lbl_804A1380, idx, slot, lbl_804A0EB8[slot] + idx);
    if (lbl_804A0ED0[slot + 33] != 0) {
        if (lbl_804A0EB8[slot][idx].fBC == 0) {
            fn_800068C0(lbl_80423ED0);
            return 0;
        }
        SAV_WriteUser(lbl_804A0EB8[slot][idx].fBC, 0x2020, 0);
    }
    if (lbl_804A0E98[0] != 0) {
        SAV_WriteUser(lbl_804A0E98[0], lbl_804A0E98[2], 0);
    }
    return 1;
}

extern "C" long fn_80021F2C(long idx, long slot) {
    char buf[0x400];
    lbl_8054DB70 = lbl_804A14F4;
    fn_8003C590(buf, lbl_80423EB0, idx, slot);
    ((SAV_Report*)lbl_8054DB70)->Start(buf, 1);
    long pos = (idx + slot * fn_8038ADD4(lbl_804A1380)) * 0xE0;
    fn_8038B01C(lbl_804A1380, 0);
    fn_8038B058(lbl_804A1380, 1);
    fn_8038AE04(lbl_804A1380, pos);
    fn_8038B068(lbl_804A1380, idx, slot, lbl_804A0EB8[slot] + idx);
    if (lbl_804A0ED0[slot + 33] != 0 && lbl_804A0EB8[slot][idx].fBC != 0) {
        fn_8038B058(lbl_804A1380, 0);
        SAV_WriteUser(lbl_804A0EB8[slot][idx].fBC, 0x2020, 0);
    }
    return 1;
}
