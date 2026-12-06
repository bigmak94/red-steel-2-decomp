// SAV: save-slot tables. 6 slots; each slot row (lbl_804A0EB8[slot]) holds 0xE0-byte records with a name at +0x38,
// a block pointer at +0xBC (0x2020-byte block: w0 = -1, w4 = -1, size 0x2014, data at +0xC); the per-slot
// words of lbl_804A0ED0 hold the sizes/counts ([slot+1] p, [slot+7] q, [slot+19] flag, [slot+27] count, [slot+33] size).
// lbl_804A0E98 is the save stream: base (+0xC), capacity (+0x10), used (+0x14), guard flag (+0x18).

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_8001CBD8(void*, unsigned long);          // heap alloc
extern "C" void* fn_800404E8(void*, void*, unsigned long);   // heap realloc
extern "C" void fn_800403C4(void*, void*);                    // heap free
extern "C" void fn_802AB9F8(void* dst, const void* src, unsigned long n);   // move bytes
extern "C" int fn_8003C590(char* buf, const char* fmt, ...); // sprintf
extern "C" void fn_800213EC(char* buf, long a, long b);
extern "C" void fn_80021470(char* buf, long a, long b);
unsigned short* STD_wcsncpy(unsigned short* d, const unsigned short* s, unsigned long n);

extern char lbl_804A807C[0x480];                   // heap object

struct SAV_Stream {
    unsigned long w00, w04, w08;
    char* base;          // +0x0C
    unsigned long cap;   // +0x10
    unsigned long used;  // +0x14
    unsigned long flag;  // +0x18
    unsigned long w1C;
};
extern SAV_Stream lbl_804A0E98;
extern char* lbl_804A0EB8[6];
extern unsigned long lbl_804A0ED0[40];

struct SAV_Blk {
    unsigned long w0, w4, size;   // data at +0xC
};

inline char* SAV_Rec(long rec, long row) { return lbl_804A0EB8[row] + rec * 0xE0; }

extern "C" char* fn_80020AC4(unsigned long used) {
    lbl_804A0E98.used = used;
    if (used <= lbl_804A0E98.cap) return lbl_804A0E98.base;
    lbl_804A0E98.cap = used + 0x400;
    char* nb = (char*)fn_800404E8(lbl_804A807C, lbl_804A0E98.base, lbl_804A0E98.cap);
    lbl_804A0E98.base = nb;
    return nb;
}

extern "C" char* fn_80020B24(SAV_Blk* a, unsigned long pos) {
    unsigned long oldUsed = lbl_804A0E98.used;
    lbl_804A0E98.used = oldUsed + (pos - a->size);
    if (pos > lbl_804A0E98.cap) {
        lbl_804A0E98.cap = lbl_804A0E98.used + 0x400;
        lbl_804A0E98.base = (char*)fn_800404E8(lbl_804A807C, lbl_804A0E98.base, lbl_804A0E98.cap);
    }
    fn_802AB9F8((char*)a + pos + 0xC, (char*)a + a->size + 0xC, oldUsed - a->size);
    return lbl_804A0E98.base;
}

extern "C" char* fn_80020BBC(unsigned long* out) {
    *out = lbl_804A0E98.used;
    return lbl_804A0E98.base;
}

extern "C" void fn_80020BD4() {
    lbl_804A0E98.used = 0;
}

extern "C" unsigned long fn_80020BE8(long rec, long row, long code) {
    if (code == 4) goto c4;
    if (code < 4) {
        if (code == 1) goto c1;
        if (code >= 2) {
            if (code >= 3) goto c3;
            goto c2;
        }
        if (code >= 0) goto c0;
        goto dflt;
    }
    if (code == 6) goto c6;
    if (code < 6) goto c5;
    if (code < 100) goto zero;
dflt:
    {
        unsigned long i = code - 100;
        if (i >= 10) return 0;
        return *(unsigned long*)(SAV_Rec(rec, row) + 0x10 + i * 4);
    }
c0:
    return *(unsigned long*)(SAV_Rec(rec, row) + 0x4);
c1:
    return *(unsigned char*)(SAV_Rec(rec, row) + 0x8);
c2:
    return *(unsigned char*)(SAV_Rec(rec, row) + 0x9);
c3:
    return *(unsigned char*)(SAV_Rec(rec, row) + 0xA);
c4:
    return *(unsigned char*)(SAV_Rec(rec, row) + 0xB);
c5:
    return *(unsigned char*)(SAV_Rec(rec, row) + 0xC);
c6:
    return *(unsigned short*)(SAV_Rec(rec, row) + 0xE);
zero:
    return 0;
}

extern "C" void fn_80020D54(long rec, long row, long code, unsigned long value) {
    unsigned long i = code - 100;
    if (i >= 10) return;
    *(unsigned long*)(SAV_Rec(rec, row) + 0x10 + i * 4) = value;
}

extern "C" unsigned short* fn_80020D88(long rec, long row, const unsigned short* src) {
    return STD_wcsncpy((unsigned short*)(SAV_Rec(rec, row) + 0x38), src, 0x80);
}

// NONMATCHING: 98.6% add operand order (r0/r3) in the record address
extern "C" unsigned short* fn_80020DB4(long rec, long row) {
    char* p = (unsigned long)lbl_804A0EB8[row] + (char*)(rec * 0xE0);
    if (*(unsigned long*)(p + 4) != 0) return (unsigned short*)(p + 0x38);
    return (unsigned short*)L"Empty";
}

#define SAV_BLK(rec, row) (*(char**)(SAV_Rec(rec, row) + 0xBC))

// NONMATCHING: 98.4% block-pointer reloads and a trailing branch layout differ
extern "C" void fn_80020DEC(long rec, long row, const void* src, unsigned long size) {
    if (size > 0x2014) return;
    if (lbl_804A0ED0[row + 33] == 0) return;
    if (size == lbl_804A0ED0[row + 33]) {
        if (SAV_BLK(rec, row) == 0) {
            char* nb = (char*)fn_8001CBD8(lbl_804A807C, 0x2020);
            SAV_BLK(rec, row) = nb;
        }
        *(unsigned long*)(SAV_BLK(rec, row) + 0) = 0xFFFFFFFF;
        *(unsigned long*)(SAV_BLK(rec, row) + 4) = 0xFFFFFFFF;
        *(unsigned long*)(SAV_BLK(rec, row) + 8) = 0x2014;
        memset(SAV_BLK(rec, row) + 0xC, 0, 0x2014);
        if (src != 0) memcpy(SAV_BLK(rec, row) + 0xC, src, size);
    }
}

extern "C" void fn_80020F04(long rec, long row, char** buf, unsigned long* pos, char** end) {
    if (*(unsigned long*)(SAV_Rec(rec, row) + 4) == 0) goto reset;
    if (lbl_804A0ED0[row + 33] == 0) goto reset;
    if (*pos >= lbl_804A0ED0[row + 33]) goto good;
reset:
    *pos = 0;
    if (*buf != 0) {
        fn_800403C4(lbl_804A807C, *buf);
        *buf = 0;
    }
    return;
good:
    if (*buf == 0) *buf = (char*)fn_8001CBD8(lbl_804A807C, *pos);
    memcpy(*buf, *(char**)(SAV_Rec(rec, row) + 0xBC) + 0xC, lbl_804A0ED0[row + 33]);
    *end = *buf + lbl_804A0ED0[row + 33];
}

extern "C" void fn_80020FF4(long a, long b) {
    char buf[0x400];
    fn_8003C590(buf, "slt_%d_%d.sav", a, b);
    fn_800213EC(buf, a, b);
}

extern "C" void fn_8002104C(long a, long b) {
    char buf[0x400];
    fn_8003C590(buf, "slt_xx_%d.sav", b);
    fn_80021470(buf, a, b);
}

extern "C" long fn_800210A0(long a, long b) {
    if (a == 0) return 0;
    lbl_804A0ED0[25] = a;
    lbl_804A0ED0[11] = b;
    return 1;
}

extern "C" long fn_800210C8(unsigned long slot, unsigned long p, unsigned long q) {
    if (slot >= 6) return 0;
    lbl_804A0ED0[slot + 1] = p;
    if (slot != 4) lbl_804A0ED0[slot + 7] = q;
    if (lbl_804A0ED0[slot + 19] != 0) {
        lbl_804A0ED0[slot + 27] = p;
    } else if (p <= 0x20) {
        lbl_804A0ED0[slot + 27] = p;
    }
    return 1;
}

extern "C" long fn_8002112C(unsigned long slot, unsigned long v) {
    if (slot >= 6) return 0;
    if (slot != 4) lbl_804A0ED0[slot + 7] = v;
    return 1;
}

extern "C" void fn_80021160() {
    for (unsigned long slot = 0; slot < 6; slot++) {
        if (lbl_804A0EB8[slot] == 0) continue;
        for (unsigned long j = 0; j < lbl_804A0ED0[slot + 27]; j++) {
            if (lbl_804A0ED0[slot + 33] != 0) {
                if (*(unsigned long*)(SAV_Rec(j, slot) + 4) != 0) {
                    fn_800403C4(lbl_804A807C, *(char**)(SAV_Rec(j, slot) + 0xBC));
                    *(char**)(SAV_Rec(j, slot) + 0xBC) = 0;
                }
            }
        }
    }
}

extern "C" unsigned long fn_8002121C(unsigned long slot) {
    unsigned long r = 0;
    if (lbl_804A0ED0[slot + 33] != 0) r = 0x2020;
    return r;
}

extern "C" void fn_80021244(unsigned long slot, unsigned long v) {
    if (lbl_804A0E98.flag != 0) return;
    lbl_804A0ED0[slot + 33] = v;
}

extern "C" unsigned long fn_80021270() {
    return lbl_804A0E98.flag;
}

extern "C" void fn_80021280(unsigned long slot) {
    lbl_804A0ED0[slot + 19] = 1;
}

extern "C" unsigned long fn_8002129C(unsigned long slot) {
    return lbl_804A0ED0[slot + 19];
}

// NONMATCHING: 76.2% not a plain function: 0x800212B4 is this unit's static initializer (it is in .ctors).
// Its 12 bytes `lis/addi r3,&lbl_804A0E98; b 0x800212C0` tail-call the out-of-line inline ctor
// SAV_Stream::SAV_Stream() (36 bytes at 0x800212C0, no symbol of its own, so dtk merged it into this one).
// Real source form (verified in scratch: the sinit compiles to exactly `lis; addi; b __ct__10SAV_StreamFv`):
//   struct SAV_Stream { ...; SAV_Stream() { w00 = 0; w04 = 0; w08 = 0; base = 0; cap = 0; used = 0; flag = 0; } };
//   SAV_Stream lbl_804A0E98;     // defined in this unit
// Using that form needs a tools/sinit_map.json entry and the object defined here (a lead task), and fmatch would
// still split the symbol at 0x800212C0. Logic: 7 word stores, w1C untouched.
extern "C" void fn_800212B4() {
    lbl_804A0E98.w00 = 0;
    lbl_804A0E98.w04 = 0;
    lbl_804A0E98.w08 = 0;
    lbl_804A0E98.base = 0;
    lbl_804A0E98.cap = 0;
    lbl_804A0E98.used = 0;
    lbl_804A0E98.flag = 0;
}
