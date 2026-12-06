// Ubisoft Wii system layer: NAND/save state machine (unnamed). Packet D0554, 0x80389FF8-0x8038ADFC.
// Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

// raw field access at the offsets of the save-state object (the layout is not named yet)
#define WL(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define WB(p, o) (*(unsigned char*)((char*)(p) + (o)))

extern "C" {
void fn_80388454(void*);
void fn_80389658(void*);
void fn_803893F4(void*, long);
void fn_800403C4(void*, void*);
void* fn_800401B0(void*, unsigned long, long, long);
void fn_80073E84(long);
long fn_8038B710(void*);
void fn_8038B708(void*, long);
void fn_8038D6BC(long);
void fn_802A5A10(void*);
long fn_8038B1DC(void*, char*);
long fn_8038B43C(void*);
void* memset(void*, int, unsigned long);
int sprintf(char*, const char*, ...);
long fn_803896A0(void*);
long fn_803897B4(void*);
long fn_80389AB0(void*);
void fn_80389AC4(void*);
long fn_8038B700(void*);
void fn_8038B614(void*, char*);
void fn_8038B6D0(void*, long);
void fn_8038B738(void*, void*);
void fn_8038B748(void*, long);
void fn_8038B5CC(void*, char*, unsigned long, unsigned long, long);
void fn_8038B4FC(void*, char*, unsigned long, unsigned long, long);
unsigned long fn_8038AFC8(void*);
unsigned long fn_8038AFD0(void*);
void fn_80024D20(void*);
void fn_80024D24(void*);
void fn_8038A9D8(void*);
void fn_8038AA24(void*);
void* memset_generic(void*, long, unsigned long);
double ceil(double);
}
extern char lbl_804A807C[];                           // engine heap
extern char lbl_80446D08[];                           // save-path format strings (offsets below)
extern void* lbl_8054EAF8;
extern void* lbl_8054EAFC;
extern char lbl_804A0ED0[0xa0];                       // six-entry size tables (see fn_8038AA64)
extern unsigned long lbl_804A8028[18];               // 0x48-byte block (first word read here)
extern char ncdMutex[];
extern unsigned long lbl_8054EA8C;
#define TBL(o) (*(unsigned long*)(lbl_804A0ED0 + (o)))

class RVL_Tpl {
public:
    void* pal;                                        // 0x0
    unsigned char owned;                              // 0x4
    RVL_Tpl();
    long Init(char*, bool);
};

class RVL_Reset {
public:
    static void QuitToDataManager();
};

// Save/load state machine: switch on the state word at 0xA0 (jump table jumptable_80495C7C, 39 entries).
// Case blocks are in address order, as in the original.
// NONMATCHING: 94.9% self/ret swapped in registers (r31/r30 in the original); logic of all 39 table entries follows the asm
extern "C" long fn_80389FF8(void* p0) {
    void* s = p0;
    long ret = 0;
    unsigned long st;
    char buf[0x40];
    char* fmt = lbl_80446D08;
    st = WL(s, 0xa0);
    switch (st) {
    case 0:
        WL(s, 0xa4) = st;
        WL(s, 0xa0) = 1;
        ret = 1;
        break;
    case 1: {
        long r;
        memset(buf, 0, 0x40);
        sprintf(buf, fmt, (char*)s);
        r = fn_8038B1DC(lbl_8054EAFC, buf);
        if (fn_803896A0(s)) {
            if (r != 0) {
                WL(s, 0xa4) = WL(s, 0xa0);
                WL(s, 0xa0) = 3;
            } else {
                WL(s, 0xa4) = WL(s, 0xa0);
                WL(s, 0xa0) = 0x10;
            }
        }
        ret = 1;
        break;
    }
    case 3: {
        unsigned long a, b;
        memset(buf, 0, 0x40);
        sprintf(buf, fmt + 0x10, (char*)s);
        a = fn_8038AFC8(lbl_8054EAFC);
        b = fn_8038AFD0(lbl_8054EAFC);
        fn_8038B5CC(lbl_8054EAFC, buf, b, a, 0);
        if (fn_803896A0(s)) {
            if (fn_8038B43C(lbl_8054EAFC) == 2) {
                WL(s, 0xa4) = WL(s, 0xa0);
                WL(s, 0xa0) = 0x10;
            } else {
                WB(s, 0xc0) = 1;
                WL(s, 0xa4) = WL(s, 0xa0);
                WL(s, 0xa0) = 0x25;
            }
        }
        ret = 1;
        break;
    }
    case 16:
        fn_8038A9D8(lbl_8054EAFC);
        fn_80024D20(ncdMutex);
        lbl_8054EA8C = lbl_8054EA8C + 1;
        fn_80024D24(ncdMutex);
        fn_80073E84(1);
        WL(s, 0x98) = WL(s, 0x8c) << 14;
        WB(s, 0xc1) = 1;
        WL(s, 0xa4) = WL(s, 0xa0);
        WL(s, 0xa0) = 0x12;
        ret = 1;
        break;
    case 18: {
        unsigned long i, j;
        if (WB(s, 0xc0) != 0) {
            memset(buf, 0, 0x40);
            sprintf(buf, fmt, (char*)s);
            fn_8038B614(lbl_8054EAFC, buf);
            if (!fn_803896A0(s)) {
                ret = 1;
                break;
            }
        }
        memset(buf, 0, 0x40);
        sprintf(buf, fmt + 0x10, (char*)s);
        fn_8038B614(lbl_8054EAFC, buf);
        if (!fn_803896A0(s)) {
            ret = 1;
            break;
        }
        for (i = 0; i < 6; i++) {
            memset(buf, 0, 0x40);
            sprintf(buf, fmt + 0x2c, (char*)s, i);
            fn_8038B614(lbl_8054EAFC, buf);
            if (!fn_803896A0(s)) break;
            for (j = 0; j < TBL(4 + 4 * i); ) {
                memset(buf, 0, 0x40);
                sprintf(buf, fmt + 0x40, (char*)s, j, i);
                fn_8038B614(lbl_8054EAFC, buf);
                if (!fn_803896A0(s)) break;
                j++;
            }
        }
        memset(buf, 0, 0x40);
        sprintf(buf, fmt + 0x20, (char*)s);
        fn_8038B614(lbl_8054EAFC, buf);
        if (!fn_803896A0(s)) {
            ret = 1;
            break;
        }
        WL(s, 0xa4) = WL(s, 0xa0);
        WL(s, 0xa0) = 0xe;
        ret = 1;
        break;
    }
    case 14:
        fn_8038B738(lbl_8054EAFC, s);
        if (!fn_803897B4(s)) {
            ret = 1;
            break;
        }
        if (!fn_803896A0(s)) {
            ret = 1;
            break;
        }
        if (fn_8038B700(lbl_8054EAFC)) {
            if (!fn_8038B710(lbl_8054EAFC)) fn_803893F4(s, 8);
        } else {
            if ((long)WL(s, 0x98) > 0x100000) fn_803893F4(s, 8);
        }
        ret = 1;
        if (fn_80389AB0(s)) {
            WL(s, 0xa4) = WL(s, 0xa0);
            WL(s, 0xa0) = 0xf;
        }
        break;
    case 15:
        if ((long)WL(s, 0xac) == 8) fn_8038B708(lbl_8054EAFC, 1);
        fn_8038B748(lbl_8054EAFC, 1);
        if ((long)WL(s, 0xb4) == 7) {
            WL(s, 0xa4) = WL(s, 0xa0);
            WL(s, 0xa0) = 0x11;
        } else {
            fn_80389AC4(s);
        }
        ret = 1;
        break;
    case 17: {
        unsigned long z;
        fn_8038B6D0(lbl_8054EAFC, 1);
        z = fn_8038B700(lbl_8054EAFC);
        if (z == 0) {
            fn_80389658((void*)z);
            fn_80073E84(0);
            fn_803893F4(s, 0xb);
            WB(s, 0xc1) = 0;
        }
        fn_8038AA24(lbl_8054EAFC);
        WL(s, 0xa4) = WL(s, 0xa0);
        WL(s, 0xa0) = 0x25;
        ret = 1;
        break;
    }
    case 26: {
        long r;
        unsigned long a;
        fn_80024D20(ncdMutex);
        lbl_8054EA8C = lbl_8054EA8C + 1;
        fn_80024D24(ncdMutex);
        fn_80073E84(1);
        WB(s, 0xc1) = 1;
        a = fn_8038AFC8(lbl_8054EAFC);
        memset_generic((void*)fn_8038AFD0(lbl_8054EAFC), 0, a);
        memset(buf, 0, 0x40);
        sprintf(buf, fmt + 0x10, (char*)s);
        a = fn_8038AFC8(lbl_8054EAFC);
        fn_8038B4FC(lbl_8054EAFC, buf, fn_8038AFD0(lbl_8054EAFC), a, 0);
        r = fn_803896A0(s);
        if (r == 0) return 0;
        fn_80389658((void*)r);
        fn_80073E84(0);
        WB(s, 0xc1) = 0;
        WL(s, 0xa4) = WL(s, 0xa0);
        WL(s, 0xa0) = 0x1d;
        fn_803893F4(s, 0xc);
        ret = 1;
        break;
    }
    case 4:
    case 5:
    case 31:
    case 32:
    case 33:
    case 34:
        if (WB(s, 0xc1) != 0) {
            fn_80389658(s);
            fn_80073E84(0);
            WB(s, 0xc1) = 0;
        }
        ret = 1;
        break;
    case 36:
        ret = 1;
        break;
    case 37:
        WL(s, 0xa4) = st;
        WL(s, 0xa0) = 0x26;
        ret = 1;
        break;
    case 29:
    case 38:
        WB(s, 0xb0) = 1;
        ret = 0;
        if (WB(s, 0xc1) != 0) {
            fn_80389658(s);
            fn_80073E84(0);
            WB(s, 0xc1) = 0;
        }
        break;
    default:
        break;
    }
    return ret;
}

extern "C" void fn_8038A66C() {}

// Event handler: switch on the event code at 0xAC, the argument selects the transition (state 0xA0 -> 0xA4 prev).
extern "C" void fn_8038A670(void* s, long ev) {
    switch ((long)WL(s, 0xac)) {
    case 0x12:
    case 0x18:
        if (ev == 1) { WL(s, 0xa4) = WL(s, 0xa0); WL(s, 0xa0) = 0x26; }
        if (ev == 3) RVL_Reset::QuitToDataManager();
        break;
    case 0x13:
        if (ev == 2) { WL(s, 0xa4) = WL(s, 0xa0); WL(s, 0xa0) = 0x26; }
        if (ev == 4) { WL(s, 0xa4) = WL(s, 0xa0); WL(s, 0xa0) = 0x10; fn_803893F4(s, 9); }
        break;
    case 0x16:
        if (ev == 1) { WL(s, 0xa4) = WL(s, 0xa0); WL(s, 0xa0) = 0x26; }
        if (ev == 3) RVL_Reset::QuitToDataManager();
        break;
    case 0x17:
        if (ev == 0) { WL(s, 0xa4) = WL(s, 0xa0); WL(s, 0xa0) = 0x26; }
        break;
    case 0x06:
        if (ev == 5) { WL(s, 0xa4) = WL(s, 0xa0); WL(s, 0xa0) = 0x10; fn_803893F4(s, 9); }
        if (ev == 6) { WL(s, 0xa4) = WL(s, 0xa0); WL(s, 0xa0) = 0x1f; fn_803893F4(s, 0x13); }
        break;
    case 0x0c:
        if (ev == 0) { WL(s, 0xa4) = WL(s, 0xa0); WL(s, 0xa0) = 0x25; }
        break;
    }
}

extern "C" unsigned char fn_8038A7E8(void* s) { return WB(s, 0xb0); }

extern "C" void fn_8038A7F0(void* s) {
    long r = fn_8038B710(lbl_8054EAFC);
    if (r != 0) {
        fn_80389658((void*)r);
        fn_80073E84(0);
        WB(s, 0xc1) = 0;
        fn_803893F4(s, 0xb);
        fn_8038B708(lbl_8054EAFC, 0);
    }
}

extern "C" long fn_8038A854(void* s) {
    long r = 0;
    unsigned long v = WL(s, 0xa0) - 0xf;
    if (v <= 0xb) {
        if ((1UL << v) & 0x80d) r = 1;
    }
    return r;
}

extern "C" long fn_8038A884() { return 0; }
extern "C" void fn_8038A88C() {}
extern "C" void fn_8038A890(void* p) { lbl_8054EAF8 = p; }
extern "C" void fn_8038A898(void* p) { lbl_8054EAFC = p; }

extern "C" void fn_8038A8A0(void* s, unsigned long v) {
    fn_80388454(s);
    WL(s, 0x80) = v;
    WB(s, 0x84) = 0;
}

extern "C" void fn_8038A8DC(void* s) {
    WL(s, 0x54) = 0;
    WL(s, 0x58) = 0;
    WL(s, 0x60) = 0;
    WL(s, 0x5c) = 0;
    WL(s, 0x64) = 0;
    WL(s, 0x44) = 0;
    WL(s, 0x4c) = 0;
    WL(s, 0x80) = 0;
    WL(s, 0x84) = 0;
    WB(s, 0x88) = 0;
    WL(s, 0x8c) = 0;
    WB(s, 0x89) = 1;
    WB(s, 0x8a) = 0;
    WB(s, 0x90) = 0;
    WB(s, 0x91) = 0;
}

extern "C" void* fn_8038A924(void* s, short n) {
    if (s) {
        if (WL(s, 0x44)) {
            fn_800403C4(lbl_804A807C, (void*)WL(s, 0x44));
            WL(s, 0x44) = 0;
        }
        if (WL(s, 0x4c)) {
            fn_800403C4(lbl_804A807C, (void*)WL(s, 0x4c));
            WL(s, 0x4c) = 0;
        }
        if (WL(s, 0x8c)) {
            fn_800403C4(lbl_804A807C, (void*)WL(s, 0x8c));
            WL(s, 0x8c) = 0;
        }
        fn_8038D6BC(1);
        if (n > 0) fn_802A5A10(s);
    }
    return s;
}

extern "C" void fn_8038A9D8(void* s) {
    RVL_Tpl t;
    t.Init("nand/nand.tpl", false);
    WL(s, 0x8c) = (unsigned long)t.pal;
}

extern "C" void fn_8038AA24(void* s) {
    fn_800403C4(lbl_804A807C, (void*)WL(s, 0x8c));
    WL(s, 0x8c) = 0;
}

// Size table pass: sums and maxima of the six table rows into the object; allocates the 16 KB-unit buffer.
// NONMATCHING: 88.8% register allocation of the loop counters, the mulli 6*0xe0 folded to 0x540 (target keeps two mulli), clrlwi on the flag byte; all branch layouts and the row sums match the asm
extern "C" void fn_8038AA64(void* s, void* p) {
    unsigned long off;
    if (p != 0) {
        off = 0;
        unsigned long flag = TBL(0);
        WL(s, 0x60) = off;
        WB(s, 0x68) = flag ? 1 : 0;
        for (off = 0; off < 24; off += 4) {
            unsigned long v;
            if (TBL(0x4c + off) != 0) v = 1;
            else v = TBL(4 + off);
            WL(s, 0x60) += v;
        }
        WL(s, 0x58) = 0;
        for (off = 0; off < 24; off += 4) {
            if (TBL(0x1c + off) > WL(s, 0x58)) WL(s, 0x58) = TBL(0x1c + off);
        }
        WL(s, 0x5c) = 0;
        for (off = 0; off < 24; off += 4) {
            if (TBL(4 + off) > WL(s, 0x5c)) WL(s, 0x5c) = TBL(4 + off);
        }
        WL(s, 0x54) = 0;
        for (off = 0; off < 24; off += 4) {
            WL(s, 0x54) += TBL(0x1c + off) * TBL(4 + off);
        }
        if (WL(s, 0x44) == 0) {
            WL(s, 0x48) = 0;
            WL(s, 0x58) = (WL(s, 0x58) + 31) & ~31UL;
        }
        if (WL(s, 0x4c) == 0) {
            unsigned long t = WL(s, 0x5c) * 6;
            unsigned long u = t * 0xe0;
            WL(s, 0x64) = (u + 31) & ~31UL;
            WL(s, 0x4c) = (unsigned long)fn_800401B0(lbl_804A807C, WL(s, 0x64), 32, 2);
            memset_generic((void*)WL(s, 0x4c), 0, WL(s, 0x64));
        }
        WL(s, 0x80) = 0;
        WL(s, 0x84) = 0;
    } else {
        WB(s, 0x68) = 0;
        WL(s, 0x54) = lbl_804A8028[0];
        if (WL(s, 0x44) == 0) {
            WL(s, 0x48) = 0;
            WL(s, 0x58) = (lbl_804A8028[0] + 31) & ~31UL;
        }
    }
    WL(s, 0x7c) = 0;
}

// NONMATCHING: 92% register allocation (target keeps 6 saved registers, row pointer in r26)
extern "C" long fn_8038AC58(void* s, void* p) {
    unsigned long off;
    long n;
    char* row;
    off = 0;
    WL(s, 0x50) = off;
    if (p != 0) {
        n = 0;
        do {
            row = lbl_804A0ED0 + off;
            if (*(unsigned long*)(row + 0x4c) != 0) {
                unsigned long m = ((*(unsigned long*)(row + 0x1c) + 31) & ~31UL) * *(unsigned long*)(row + 4);
                WL(s, 0x50) += (long)(float)ceil((float)m / 16384.0f);
            } else {
                long c = (long)(float)ceil((float)((*(unsigned long*)(row + 0x1c) + 31) & ~31UL) / 16384.0f);
                WL(s, 0x50) += *(unsigned long*)(row + 4) * c;
            }
            n += 1;
            off += 4;
        } while (n < 6);
    } else {
        WL(s, 0x50) = (long)(float)ceil((float)lbl_804A8028[0] / 16384.0f);
    }
    return (long)WL(s, 0x50);
}

extern "C" unsigned long fn_8038ADD4(void* s) { return WL(s, 0x5c); }
extern "C" unsigned long fn_8038ADDC(void* s) { return WL(s, 0x60); }
extern "C" unsigned long fn_8038ADE4(void* s) { return WL(s, 0x44); }
extern "C" unsigned long fn_8038ADEC(void* s) { return WL(s, 0x80); }
extern "C" void fn_8038ADF4(void* s, unsigned long v) { WL(s, 0x80) = v; }
