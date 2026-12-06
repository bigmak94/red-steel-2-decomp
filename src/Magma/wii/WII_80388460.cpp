// Ubisoft Wii system layer: NAND save/banner state machine and NCD request handling. Packet D0553, 0x80388460-0x80389FF8.
// Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

struct TPLHeader { unsigned short height, width; unsigned long format; char* data; };
struct TPLDescriptor { TPLHeader* textureHeader; void* CLUTHeader; };
struct TPLPalette { unsigned long versionNumber, numDescriptors; TPLDescriptor* descriptorArray; };

struct BnrBuf { char pad0[8]; unsigned short flags8; char rest[0xF0A0 - 0x0A]; };   // lbl_8052FDA0 (0xF0A0 bytes)

extern "C" {
void fn_803886E4(long, long, long, long);
long fn_80388720(long, long, long, long);
TPLDescriptor* TPLGet(TPLPalette*, unsigned long);
long NANDInitBanner(void*, long, long, long);
long sprintf(char*, const char*, ...);
void* memcpy(void*, const void*, unsigned long);
long fn_8038874C();
long NANDClose(void*);
long fn_802BE190(void*, unsigned long, unsigned long, void*, void*);
long fn_802BE800(void*, void*, unsigned long, void*, void*);
long fn_802BE710(void*, void*, unsigned long, void*, void*);
long fn_802BE500(long, void*, void*);
long fn_802C0850(long, long, long*, void*, void*);
long fn_802BE9D0(long, long, long*, void*, void*);
long fn_802BEAB0(long, long, long, void*, void*);
long NANDGetLengthAsync(void*, unsigned long*, void*, void*);
long NANDSeekAsync(void*, long, long, void*, void*);
extern "C" {
}
long NANDOpenAsync(const char*, void*, unsigned long, void*, void*);
long NANDCloseAsync(void*, void*, void*);
}
extern BnrBuf lbl_8052FDA0;
extern char lbl_80446CF8[];
extern char lbl_8052FC00[];
extern char lbl_8052FC40[];
extern char lbl_8052FCFC[];
extern unsigned char lbl_8054EACC;
extern long lbl_8054EAD0;
extern void (*lbl_8054EAD4)(long);
extern "C" void fn_803893E4(long);
extern "C" long fn_802C02F0();
extern long lbl_8054D7C8;
extern char lbl_8052FCFC[];
extern long lbl_8054EAE4, lbl_8054EAE8, lbl_8054EAEC, lbl_8054EAF0, lbl_8054EAF4;













// NCD request object (fields used by this layer)
struct NcdReq {
    char pad0[0x80];
    long unk80, unk84;
    void* unk88;
    long unk8C, unk90, unk94, unk98;
    unsigned char unk9C;
    char pad9D[3];
    long unkA0, unkA4, unkA8, unkAC;
    unsigned char unkB0;
    char padB1[3];
    long unkB4, unkB8, unkBC;
    unsigned char unkC0, unkC1;
};
extern "C" {
void fn_80024D20(void*);
void fn_80024D24(void*);
long fn_8038B43C(long);
long fn_8038B230(long, long, long);
long fn_8038B2E8(long, long);
void fn_802A5A10();
void fn_803893F4(NcdReq*, long);
void fn_80389658();
long fn_80389AC4(NcdReq*);
}
extern char ncdMutex[];
extern long lbl_8054EA8C;
extern long lbl_8054EAFC;
extern long lbl_804A8028;
extern void* lbl_80495D18[];






// NCD table (lbl_804A0ED0): a header word and four arrays of six words (fields 0x4, 0x1C, 0x34, 0x4C)
struct NcdTable { long h; long f4[6]; long f1C[6]; long f34[6]; long f4C[6]; };
extern NcdTable lbl_804A0ED0;

// NCD command block (lbl_8053EE40) and the callback that consumes it (lbl_8054EAF8)
struct NcdCmd { long type, f4, f8, fC, f10; };
extern NcdCmd lbl_8053EE40;
extern void (*lbl_8054EAF8)(void*);
extern "C" {
void fn_8038B748(long, long);
void fn_80073E84(long);
}




// NCD request setup: sizes and the table of frame counts (lbl_804A0ED0, 4-byte entries)
extern "C" double ceil(double);
extern "C" unsigned long fn_802A61DC(float);
extern "C" {
void fn_8038A8A0(NcdReq*, long);
long fn_8038AC58(long, long);
long fn_8038B13C(long, long);
long fn_8038AFC8(long);
long fn_8038ADDC(long);
long fn_8038B134(long);
long fn_8038B18C(long, long);
}

extern char lbl_80446D08[];
extern char lbl_80550DA8[];
extern char lbl_80550DAC[];
extern char lbl_8053EE60[];
extern "C" {
long fn_8038ADE4(long);
void fn_8038AE24(long);
void fn_8038AE8C(long);
long fn_8038AFC8(long);
long fn_8038AFD0(long);
long fn_8038B4E8(long);
void fn_8038B548(long, char*, long, unsigned long, long);
void fn_8038B594(long);
void fn_8038B614(long, char*);
void fn_8038B650(long, char*);
long fn_8038B6D8(long, long);
long fn_8038B44C(long);
char* STD_strcat__FPcPCc(char*, const char*);
void* memset(void*, long, unsigned long);
}


// (remaining functions follow)


// NAND banner load: TPL palette -> banner buffer (banner image + up to 8 extra frames with 2-bit flags)
// NONMATCHING: 98.2% register allocation (pal, loop counter, banner base pointer in other registers)
extern "C" void fn_80388460(TPLPalette* pal, long arg1, long arg2, long arg3) {
    char name[256];
    long flag = 0;
    if (arg3 != 0) {
        flag |= 1;
    }
    NANDInitBanner(&lbl_8052FDA0, flag, arg1, arg2);
    memcpy((char*)&lbl_8052FDA0 + 0xA0, TPLGet(pal, 0)->textureHeader->data, 0x6000);
    for (unsigned long i = 1; i < pal->numDescriptors && (long)i < 9; i++) {
        memcpy((char*)&lbl_8052FDA0 + 0x60A0 + (i - 1) * 0x1200, TPLGet(pal, i)->textureHeader->data, 0x1200);
        unsigned long sh = (i - 1) * 2;
        unsigned short f = lbl_8052FDA0.flags8;
        unsigned long t = f & ~(3 << sh);
        t = t | (2 << sh);
        lbl_8052FDA0.flags8 = (unsigned short)t;
    }
    sprintf(name, lbl_80446CF8, lbl_8052FC00);
    fn_803886E4((long)name, (long)&lbl_8052FDA0, 0xF0A0, 0);
}

// NAND open of a file (retry on busy), async completion through fn_803893E4; *outFlag = 1 if the file exists
// NONMATCHING: 96.7% layout of the case blocks (target falls through to the return)
extern "C" long fn_80388584(const char* path, long* outFlag) {
    char info[0x94];
    long r;
    long v;
    lbl_8054EACC = 0;
    do {
        r = NANDOpenAsync(path, info, 1, (void*)fn_803893E4, lbl_8052FC40);
    } while (r == -3);
    if (r != 0 && r != -12) {
        return 3;
    }
    do {
        if (lbl_8054EAD4 != 0) {
            lbl_8054EAD4(0);
        }
    } while (lbl_8054EACC == 0);
    switch (lbl_8054EAD0) {
    case 0:
        *outFlag = 1;
        break;
    case -12:
        *outFlag = 0;
        break;
    default:
        return 3;
    }
    if (lbl_8054EAD0 == 0) {
        lbl_8054EACC = 0;
        do {
            r = NANDCloseAsync(info, (void*)fn_803893E4, lbl_8052FC40);
        } while (r == -3);
        if (r != 0) {
            v = 3;
            if (r == -4) {
                v = 4;
            }
            return v;
        }
        do {
            if (lbl_8054EAD4 != 0) {
                lbl_8054EAD4(0);
            }
        } while (lbl_8054EACC == 0);
        if (lbl_8054EAD0 != 0) {
            v = 3;
            if (lbl_8054EAD0 == -4) {
                v = 4;
            }
            return v;
        }
    }
    return 0;
}

// run the state machine until it reports done (r3 != 0) or reaches state 10
extern "C" void fn_803886E4(long a, long b, long c, long d) {
    long r = fn_80388720(a, b, c, d);
    while (r == 0 && lbl_8054D7C8 != 0xA) {
        r = fn_8038874C();
    }
}

// state machine: queue a request (state 10 = idle), then run the state machine
// NONMATCHING: 99.5% self-branch of the wait loop to the function start (symbol form differs)
extern "C" long fn_80388720(long a, long b, long c, long d) {
    while (lbl_8054D7C8 != 0xA) {
    }
    lbl_8054D7C8 = 0;
    lbl_8054EAE4 = a;
    lbl_8054EAE8 = b;
    lbl_8054EAEC = c;
    lbl_8054EAF0 = d;
    lbl_8054EAF4 = 0;
    return fn_8038874C();
}

// NAND save state machine (10 states, jump table jumptable_80495C08); returns 0 while busy, else the result code
// NONMATCHING: 66.8% switch lowering and single-exit layout of the 10-state machine
extern "C" long fn_8038874C() {
    long r;
    switch (lbl_8054D7C8) {
    case 0:
        lbl_8054EACC = 0;
        r = NANDOpenAsync((const char*)lbl_8054EAE4, lbl_8052FCFC, 2, (void*)fn_803893E4, lbl_8052FC40);
        if (r == -3) {
            return 0;
        }
        if (r == 0) {
            lbl_8054D7C8 = 1;
            return 0;
        }
        if (lbl_8054EAF4 == 0 && r == -12) {
            lbl_8054D7C8 = 1;
            return 0;
        }
        lbl_8054D7C8 = 10;
        return 3;
    case 1:
        if (lbl_8054EAD4 != 0) {
            lbl_8054EAD4(0);
        }
        if (lbl_8054EACC == 0) {
            return 0;
        }
        r = lbl_8054EAD0;
        if (r != 0 && (lbl_8054EAF4 != 0 || r != -12)) {
            lbl_8054D7C8 = 10;
            return 3;
        }
        if (r == -12) {
            lbl_8054D7C8 = 2;
            return 0;
        }
        if (lbl_8054EAF0 > 0) {
            lbl_8054D7C8 = 4;
        } else {
            lbl_8054D7C8 = 6;
        }
        return 0;
    case 2:
        lbl_8054EACC = 0;
        r = fn_802BE190((void*)lbl_8054EAE4, 0x30, 0, (void*)fn_803893E4, lbl_8052FC40);
        if (r == -3) {
            return 0;
        }
        if (r == 0 || r == -6) {
            lbl_8054D7C8 = 3;
            return 0;
        }
        lbl_8054D7C8 = 10;
        if (r == -4) {
            return 4;
        }
        if (r == -11) {
            return 6;
        }
        return 3;
    case 3:
        if (lbl_8054EAD4 != 0) {
            lbl_8054EAD4(0);
        }
        if (lbl_8054EACC == 0) {
            return 0;
        }
        r = lbl_8054EAD0;
        if (r == 0 || r == -6) {
            lbl_8054EAF4 = lbl_8054EAF4 + 1;
            lbl_8054D7C8 = 0;
            return 0;
        }
        lbl_8054D7C8 = 10;
        if (r == -4) {
            return 4;
        }
        if (r == -11) {
            return 6;
        }
        return 3;
    case 4:
        lbl_8054EACC = 0;
        r = NANDSeekAsync(lbl_8052FCFC, lbl_8054EAF0, 0, (void*)fn_803893E4, lbl_8052FC40);
        if (r == -3) {
            return 0;
        }
        if (r == 0) {
            lbl_8054D7C8 = 5;
            return 0;
        }
        lbl_8054D7C8 = 10;
        return 3;
    case 5:
        if (lbl_8054EAD4 != 0) {
            lbl_8054EAD4(0);
        }
        if (lbl_8054EACC == 0) {
            return 0;
        }
        r = lbl_8054EAD0;
        if (r == -12) {
            lbl_8054D7C8 = 10;
            return 2;
        }
        if (r == lbl_8054EAF0) {
            lbl_8054D7C8 = 6;
            return 0;
        }
        lbl_8054D7C8 = 10;
        return 3;
    case 6:
        lbl_8054EACC = 0;
        r = fn_802BE800(lbl_8052FCFC, (void*)lbl_8054EAE8, (unsigned long)lbl_8054EAEC, (void*)fn_803893E4, lbl_8052FC40);
        if (r == -3) {
            return 0;
        }
        if (r >= 0) {
            lbl_8054D7C8 = 7;
            return 0;
        }
        lbl_8054D7C8 = 10;
        NANDClose(lbl_8052FCFC);
        if (r == -9) {
            return 7;
        }
        if (r == -15) {
            return 5;
        }
        if (r == -4) {
            return 4;
        }
        return 3;
    case 7:
        if (lbl_8054EAD4 != 0) {
            lbl_8054EAD4(1);
        }
        if (lbl_8054EACC == 0) {
            return 0;
        }
        r = lbl_8054EAD0;
        if (r >= 0) {
            lbl_8054D7C8 = 8;
            return 0;
        }
        lbl_8054D7C8 = 10;
        NANDClose(lbl_8052FCFC);
        if (r == -9) {
            return 7;
        }
        if (r == -15) {
            return 5;
        }
        if (r == -4) {
            return 4;
        }
        return 3;
    case 8:
        lbl_8054EACC = 0;
        r = NANDCloseAsync(lbl_8052FCFC, (void*)fn_803893E4, lbl_8052FC40);
        if (r == -3) {
            return 0;
        }
        if (r == 0) {
            lbl_8054D7C8 = 9;
            return 0;
        }
        lbl_8054D7C8 = 10;
        if (r == -4) {
            return 4;
        }
        return 3;
    case 9:
        if (lbl_8054EAD4 != 0) {
            lbl_8054EAD4(0);
        }
        if (lbl_8054EACC == 0) {
            return 0;
        }
        r = lbl_8054EAD0;
        lbl_8054D7C8 = 10;
        if (r == 0) {
            return 0;
        }
        if (r == -4) {
            return 4;
        }
        return 3;
    default:
        lbl_8054D7C8 = 10;
        return 0;
    }
}

// load a save file: open, seek to offset, check length, read `size` bytes, close. Returns 0 or an error code
// NONMATCHING: 89.7% frame size and branch order of the error returns
extern "C" long fn_80388C2C(const char* path, void* buf, unsigned long size, long offset) {
    unsigned long len;
    char info[0x8C];
    long r;
    lbl_8054EACC = 0;
    do {
        r = NANDOpenAsync(path, info, 1, (void*)fn_803893E4, lbl_8052FC40);
    } while (r == -3);
    if (r != 0) {
        long v5 = 3;
        if (r == -12) {
            v5 = 2;
        }
        return v5;
    }
    do {
        if (lbl_8054EAD4 != 0) {
            lbl_8054EAD4(0);
        }
    } while (lbl_8054EACC == 0);
    if (lbl_8054EAD0 == -12) {
        return 2;
    }
    if (lbl_8054EAD0 != 0) {
        return 3;
    }
    if (offset > 0) {
        lbl_8054EACC = 0;
        do {
            r = NANDSeekAsync(info, offset, 0, (void*)fn_803893E4, lbl_8052FC40);
        } while (r == -3);
        if (r != 0) {
            return 3;
        }
        do {
            if (lbl_8054EAD4 != 0) {
                lbl_8054EAD4(0);
            }
        } while (lbl_8054EACC == 0);
        if (lbl_8054EAD0 == -12) {
            return 2;
        }
        if (lbl_8054EAD0 != offset) {
            return 3;
        }
    }
    lbl_8054EACC = 0;
    do {
        r = NANDGetLengthAsync(info, &len, (void*)fn_803893E4, lbl_8052FC40);
    } while (r == -3);
    if (r != 0) {
        return 3;
    }
    do {
        if (lbl_8054EAD4 != 0) {
            lbl_8054EAD4(0);
        }
    } while (lbl_8054EACC == 0);
    if (lbl_8054EAD0 != 0) {
        return 3;
    }
    if (len != size) {
        NANDClose(info);
        return 5;
    }
    lbl_8054EACC = 0;
    do {
        r = fn_802BE710(info, buf, size, (void*)fn_803893E4, lbl_8052FC40);
    } while (r == -3);
    if (r < 0) {
        NANDClose(info);
        if (r == -15 || r == -5) {
            return 5;
        }
        if (r == -4) {
            return 4;
        }
        return 3;
    }
    do {
        if (lbl_8054EAD4 != 0) {
            lbl_8054EAD4(1);
        }
    } while (lbl_8054EACC == 0);
    if (lbl_8054EAD0 != (long)size) {
        NANDClose(info);
        r = lbl_8054EAD0;
        if (r + 2 <= 1) {
            return 3;
        }
        if (r == -4) {
            return 4;
        }
        if (r == -12 || r == -8 || r == -64 || r == -128) {
            return 3;
        }
        return 5;
    }
    lbl_8054EACC = 0;
    do {
        r = NANDCloseAsync(info, (void*)fn_803893E4, lbl_8052FC40);
    } while (r == -3);
    if (r != 0) {
        if (r == -4) {
            return 4;
        }
        return 3;
    }
    do {
        if (lbl_8054EAD4 != 0) {
            lbl_8054EAD4(0);
        }
    } while (lbl_8054EACC == 0);
    if (lbl_8054EAD0 == 0) {
        return 0;
    }
    if (lbl_8054EAD0 == -4) {
        return 4;
    }
    return 3;
}

// NAND status query with a completion wait (fn_802BE500)
// NONMATCHING: 92.9% block order of the nested switch
extern "C" long fn_80388FA4(long a) {
    long r;
    lbl_8054EACC = 0;
    do {
        r = fn_802BE500(a, (void*)fn_803893E4, lbl_8052FC40);
    } while (r == -3);
    switch (r) {
    case -12:
        return 2;
    case -14:
        return 8;
    case -4:
        return 4;
    case 0:
        do {
            if (lbl_8054EAD4 != 0) {
                lbl_8054EAD4(0);
            }
        } while (lbl_8054EACC == 0);
        switch (lbl_8054EAD0) {
        case 0:
            return 0;
        case -12:
            return 2;
        case -14:
            return 8;
        case -4:
            return 4;
        default:
            return 3;
        }
    default:
        return 3;
    }
}

// NAND attribute query: *outIsDir = 1 for a directory, 0 otherwise; returns 7/6 for a read-only / no-access flag set
extern "C" long fn_803890A8(long a, long b, long* outFlag) {
    long info;
    long r;
    lbl_8054EACC = 0;
    do {
        r = fn_802C0850(a, b, &info, (void*)fn_803893E4, lbl_8052FC40);
    } while (r == -3);
    if (r != 0) {
        return 3;
    }
    do {
        if (lbl_8054EAD4 != 0) {
            lbl_8054EAD4(0);
        }
    } while (lbl_8054EACC == 0);
    if (lbl_8054EAD0 != 0) {
        return 3;
    }
    if (info == 0) {
        *outFlag = 1;
        return 0;
    }
    *outFlag = 0;
    if ((info & 1) != 0 || (info & 4) != 0) {
        return 7;
    }
    if ((info & 2) != 0 || (info & 8) != 0) {
        return 6;
    }
    return 3;
}

// NAND status query (fn_802C02F0): 3 if it fails
// NONMATCHING: 76.7% frame of the call (the target keeps a 16-byte frame)
extern "C" long fn_803891BC() {
    if (fn_802C02F0() != 0) {
        return 3;
    }
    return 0;
}

// NAND query (fn_802BE9D0): *outFlag = 1 / 0 for "exists" / "does not exist" (-12)
// NONMATCHING: 94.4% switch block order and frame
extern "C" long fn_803891EC(long a, long* outFlag) {
    long info;
    long r;
    lbl_8054EACC = 0;
    do {
        r = fn_802BE9D0(a, 0, &info, (void*)fn_803893E4, lbl_8052FC40);
    } while (r == -3);
    if (r != 0 && r != -12) {
        return 3;
    }
    do {
        if (lbl_8054EAD4 != 0) {
            lbl_8054EAD4(0);
        }
    } while (lbl_8054EACC == 0);
    switch (lbl_8054EAD0) {
    case 0:
        *outFlag = 1;
        break;
    case -12:
        *outFlag = 0;
        break;
    default:
        return 3;
    }
    return 0;
}

// NAND query (fn_802BEAB0, 0x30): result code of the wait, mapped to 0..6
// NONMATCHING: 93.7% block order of the nested switch
extern "C" long fn_803892B8(long a) {
    long r;
    lbl_8054EACC = 0;
    do {
        r = fn_802BEAB0(a, 0x30, 0, (void*)fn_803893E4, lbl_8052FC40);
    } while (r == -3);
    switch (r) {
    case -4:
        return 4;
    case -11:
        return 6;
    case -6:
        return 1;
    case -12:
        return 2;
    case 0:
        do {
            if (lbl_8054EAD4 != 0) {
                lbl_8054EAD4(0);
            }
        } while (lbl_8054EACC == 0);
        switch (lbl_8054EAD0) {
        case -4:
            return 4;
        case -11:
            return 6;
        case -6:
            return 1;
        case -12:
            return 2;
        case 0:
            return 0;
        default:
            return 3;
        }
    default:
        return 3;
    }
}

// completion callback of every NAND async call: stores the result and raises the done flag
extern "C" void fn_803893E4(long result) {
    lbl_8054EAD0 = result;
    lbl_8054EACC = 1;
}

// NCD request state machine step: writes the command block for `code` and calls the consumer (r31 == 1)
// NONMATCHING: 60.5% block order of the jump-table cases
extern "C" void fn_803893F4(NcdReq* p, long code) {
    long call;
    p->unkA8 = p->unkAC;
    p->unkAC = code;
    fn_8038B748(lbl_8054EAFC, 0);
    if (lbl_8054EAF8 == 0) {
        return;
    }
    call = 1;
    switch (p->unkAC) {
    case 6:
        lbl_8053EE40.type = 8;
        lbl_8053EE40.f4 = 2;
        lbl_8053EE40.f8 = 6;
        lbl_8053EE40.fC = 5;
        break;
    case 8:
        lbl_8053EE40.type = 0xC;
        lbl_8053EE40.f4 = 0;
        break;
    case 9:
        call = 0;
        break;
    case 11:
        lbl_8053EE40.type = 0xA;
        lbl_8053EE40.f4 = 1;
        lbl_8053EE40.f8 = 0;
        break;
    case 12:
        lbl_8053EE40.type = 9;
        lbl_8053EE40.f4 = 1;
        lbl_8053EE40.f8 = 0;
        break;
    case 18:
        lbl_8053EE40.type = 1;
        lbl_8053EE40.f4 = 2;
        lbl_8053EE40.f8 = 1;
        lbl_8053EE40.fC = 3;
        lbl_8053EE40.f10 = p->unk90;
        break;
    case 19:
        lbl_8053EE40.type = 3;
        lbl_8053EE40.f4 = 2;
        lbl_8053EE40.f8 = 2;
        lbl_8053EE40.fC = 4;
        break;
    case 20:
        fn_80389658();
        fn_80073E84(0);
        p->unkC1 = 0;
        lbl_8053EE40.type = 4;
        lbl_8053EE40.f4 = 0;
        break;
    case 21:
        fn_80024D20(ncdMutex);
        lbl_8054EA8C = lbl_8054EA8C + 1;
        fn_80024D24(ncdMutex);
        fn_80073E84(1);
        p->unkC1 = 1;
        lbl_8053EE40.type = 5;
        lbl_8053EE40.f4 = 0;
        break;
    case 22:
        lbl_8053EE40.type = 6;
        lbl_8053EE40.f4 = 2;
        lbl_8053EE40.f8 = 1;
        lbl_8053EE40.fC = 3;
        break;
    case 23:
        lbl_8053EE40.type = 7;
        lbl_8053EE40.f4 = 1;
        lbl_8053EE40.f8 = 1;
        break;
    case 24:
        lbl_8053EE40.type = 2;
        lbl_8053EE40.f4 = 1;
        lbl_8053EE40.f8 = 1;
        break;
    default:
        break;
    }
    if (call != 0) {
        lbl_8054EAF8(&lbl_8053EE40);
    }
}

// NCD mutex release: decrements the lock counter
extern "C" void fn_80389658() {
    fn_80024D20(ncdMutex);
    if (lbl_8054EA8C != 0) {
        lbl_8054EA8C = lbl_8054EA8C - 1;
    }
    fn_80024D24(ncdMutex);
}

// NCD state dispatch on the status of the current request (returns 0 when the request was started, 1 otherwise)
extern "C" long fn_803896A0(NcdReq* p) {
    long st = fn_8038B43C(lbl_8054EAFC);
    switch (st) {
    case 4:
        p->unkA4 = p->unkA0;
        p->unkA0 = 0x20;
        fn_803893F4(p, 0x14);
        return 0;
    case 3:
        p->unkA4 = p->unkA0;
        p->unkA0 = 0x24;
        fn_803893F4(p, 0x15);
        return 0;
    case 5:
        p->unkA4 = p->unkA0;
        p->unkA0 = 0x1F;
        fn_803893F4(p, 0x13);
        return 0;
    case 7:
        p->unkA4 = p->unkA0;
        p->unkA0 = 0x22;
        fn_803893F4(p, 0x18);
        return 0;
    case 6:
        p->unkA4 = p->unkA0;
        p->unkA0 = 0x21;
        fn_803893F4(p, 0x17);
        return 0;
    default:
        return 1;
    }
}

// NCD request dispatch by the status of the current request (returns 0 when a command was issued)
// NONMATCHING: 97.6% lis/addi scheduling of lbl_804A8028 in the else branch
extern "C" long fn_803897B4(NcdReq* p) {
    long var = 0;
    if (p->unk80 != 0) {
        if (fn_8038B230(lbl_8054EAFC, p->unk8C, p->unk94) == 0) {
            var = 1;
        }
    } else if (fn_8038B2E8(lbl_8054EAFC, lbl_804A8028) == 0) {
        var = 1;
    }
    if (fn_8038B43C(lbl_8054EAFC) == 3) {
        p->unkA4 = p->unkA0;
        p->unkA0 = 0x24;
        fn_803893F4(p, 0x15);
        return 0;
    }
    if (var == 0) {
        if (fn_8038B43C(lbl_8054EAFC) == 7) {
            p->unkA4 = p->unkA0;
            p->unkA0 = 4;
            fn_803893F4(p, 0x12);
        } else {
            p->unkA4 = p->unkA0;
            p->unkA0 = 5;
            fn_803893F4(p, 0x16);
        }
        return 0;
    }
    return 1;
}

// NCD request reset
extern "C" void fn_803898BC(NcdReq* p) {
    p->unk88 = lbl_80495D18;
    p->unk94 = 0;
    p->unk8C = 0;
    p->unk98 = 0;
    p->unk9C = 0;
    p->unkA4 = 0x26;
    p->unkA0 = 0x26;
    p->unkA8 = 0;
    p->unkAC = 0;
    p->unkB4 = 7;
    p->unkC0 = 0;
    p->unkB0 = 0;
    p->unkC1 = 0;
}

// (flag, length) guard: calls fn_802A5A10 when the pointer is set and the length is positive
extern "C" long fn_80389908(long a, short b) {
    if (a != 0 && b > 0) {
        fn_802A5A10();
    }
    return a;
}

// NONMATCHING: 92.0% float conversion sequence before ceil
extern "C" void fn_8038994C(NcdReq* p, long a, long c) {
    long i;
    fn_8038A8A0(p, c);
    p->unk8C = fn_8038AC58(lbl_8054EAFC, p->unk80);
    i = 0;
    while (i < 6 && p->unk9C == 0) {
        long* t = (long*)((char*)&lbl_804A0ED0 + i * 4 + 0x34);
        i = i + 1;
        p->unk9C = (unsigned char)((p->unk9C | *t) != 0);
    }
    if (p->unk80 != 0) {
        p->unk8C = p->unk8C + fn_8038B13C(lbl_8054EAFC, 0xF0A0);
        p->unk8C = p->unk8C + fn_8038B13C(lbl_8054EAFC, fn_8038AFC8(lbl_8054EAFC));
        p->unk94 = fn_8038ADDC(lbl_8054EAFC) + 2;
        if (p->unk9C != 0) {
            p->unk94 = p->unk94 + 1;
        }
    } else {
        p->unk94 = 1;
    }
    {
        unsigned long prod = (unsigned long)(p->unk8C * fn_8038B134(lbl_8054EAFC));
        float f = (float)prod;
        float c2 = (float)ceil((double)f);
        p->unk90 = fn_8038B18C(lbl_8054EAFC, (long)fn_802A61DC(c2));
    }
    p->unkA0 = 0;
}

// NCD request: virtual dispatch (slot 2 of the table at p->unk88), tail call
// NONMATCHING: 98.0% register use of the tail call
extern "C" void fn_80389A9C(NcdReq* p, long a, long b, long c) {
    ((void (*)(NcdReq*, long, long))((void**)p->unk88)[2])(p, a, c);
}

// NCD request clear of the three counters, then the state step
extern "C" void fn_80389AB0(NcdReq* p) {
    p->unkB4 = 0;
    p->unkB8 = 0;
    p->unkBC = 0;
    fn_80389AC4(p);
}

// NCD request command processor: runs the step of p->unkB4 (0..6) and returns 1 while busy, 0 when done or failed
// NONMATCHING: 87.3% case body layout (frame 104 bytes larger than the target)
extern "C" long fn_80389AC4(NcdReq* p) {
    switch (p->unkB4) {
    case 0:
        memset(lbl_8053EE60, 0, 0x40);
        sprintf(lbl_8053EE60, lbl_80446D08, p);
        fn_8038B614(lbl_8054EAFC, lbl_8053EE60);
        if (fn_803896A0(p) == 0) {
            p->unkB4 = 7;
            return 0;
        }
        p->unkB4 = 1;
        return 1;
    case 1:
        {
            long sz = fn_8038AFC8(lbl_8054EAFC);
            memset((void*)fn_8038AFD0(lbl_8054EAFC), 0, sz);
        }
        memset(lbl_8053EE60, 0, 0x40);
        sprintf(lbl_8053EE60, lbl_80446D08 + 0x10, p);
        {
            long sz2 = fn_8038AFC8(lbl_8054EAFC);
            long ptr = fn_8038AFD0(lbl_8054EAFC);
            fn_8038B548(lbl_8054EAFC, lbl_8053EE60, ptr, sz2, 0);
        }
        if (fn_803896A0(p) == 0) {
            p->unkB4 = 7;
            return 0;
        }
        p->unkB4 = 2;
        return 1;
    case 2:
        if (fn_8038B4E8(lbl_8054EAFC) != 0) {
            long st = 4;
            if (p->unk9C != 0) {
                st = 3;
            }
            p->unkB4 = st;
            return 1;
        }
        fn_8038B594(lbl_8054EAFC);
        if (fn_803896A0(p) == 0) {
            p->unkB4 = 7;
            fn_8038AE8C(lbl_8054EAFC);
            return 0;
        }
        return 1;
    case 3:
        memset(lbl_8053EE60, 0, 0x40);
        sprintf(lbl_8053EE60, lbl_80446D08 + 0x20, p);
        fn_8038B650(lbl_8054EAFC, lbl_8053EE60);
        if (fn_803896A0(p) == 0) {
            p->unkB4 = 7;
            return 0;
        }
        p->unkB4 = 4;
        return 1;
    case 4:
        if (fn_8038ADE4(lbl_8054EAFC) == 0) {
            fn_8038AE24(lbl_8054EAFC);
        }
        if (p->unkB8 < 6) {
            long t = p->unkB8;
            if (lbl_804A0ED0.f4C[t] != 0) {
                unsigned long sz = lbl_804A0ED0.f4[t] * ((lbl_804A0ED0.f1C[t] + 0x1F) & 0xFFFFFFE0);
                memset(lbl_8053EE60, 0, 0x40);
                sprintf(lbl_8053EE60, lbl_80550DA8, p);
                if (fn_8038B6D8(lbl_8054EAFC, p->unkB8) != 0) {
                    STD_strcat__FPcPCc(lbl_8053EE60, lbl_80550DAC);
                }
                sprintf(lbl_8053EE60, lbl_80446D08 + 0x2C, lbl_8053EE60, p->unkB8);
                fn_8038B548(lbl_8054EAFC, lbl_8053EE60, fn_8038ADE4(lbl_8054EAFC), sz, 0);
                if (fn_803896A0(p) == 0) {
                    p->unkB4 = 7;
                    fn_8038AE8C(lbl_8054EAFC);
                    return 0;
                }
                p->unkB4 = 5;
                return 1;
            }
            if (lbl_804A0ED0.f1C[t] != 0 && (unsigned long)p->unkBC < (unsigned long)lbl_804A0ED0.f4[t]) {
                memset(lbl_8053EE60, 0, 0x40);
                sprintf(lbl_8053EE60, lbl_80550DA8, p);
                if (fn_8038B6D8(lbl_8054EAFC, p->unkB8) != 0) {
                    STD_strcat__FPcPCc(lbl_8053EE60, lbl_80550DAC);
                }
                sprintf(lbl_8053EE60, lbl_80446D08 + 0x40, lbl_8053EE60, p->unkBC, p->unkB8);
                fn_8038B548(lbl_8054EAFC, lbl_8053EE60, fn_8038ADE4(lbl_8054EAFC), (lbl_804A0ED0.f1C[p->unkB8] + 0x1F) & 0xFFFFFFE0, 0);
                if (fn_803896A0(p) == 0) {
                    p->unkB4 = 7;
                    fn_8038AE8C(lbl_8054EAFC);
                    return 0;
                }
                p->unkB4 = 5;
                return 1;
            }
            p->unkBC = 0;
            p->unkB8 = p->unkB8 + 1;
            return 1;
        }
        fn_8038AE8C(lbl_8054EAFC);
        p->unkB4 = 6;
        return 1;
    case 5:
        if (fn_8038B4E8(lbl_8054EAFC) != 0) {
            long t = p->unkB8;
            if (lbl_804A0ED0.f4C[t] != 0) {
                p->unkB8 = t + 1;
            } else {
                unsigned long n = p->unkBC + 1;
                p->unkBC = n;
                if (n == (unsigned long)lbl_804A0ED0.f4[t]) {
                    p->unkBC = 0;
                    p->unkB8 = t + 1;
                }
            }
            p->unkB4 = 4;
            return 1;
        }
        fn_8038B594(lbl_8054EAFC);
        if (fn_803896A0(p) == 0) {
            p->unkB4 = 7;
            fn_8038AE8C(lbl_8054EAFC);
            return 0;
        }
        return 1;
    case 6:
        p->unkB4 = 7;
        if (fn_8038B44C(lbl_8054EAFC) == 0 && fn_803896A0(p) == 0) {
            return 0;
        }
        return 1;
    default:
        p->unkB4 = 7;
        return 1;
    }
}
