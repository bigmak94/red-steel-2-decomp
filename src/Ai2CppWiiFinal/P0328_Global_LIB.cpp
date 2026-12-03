#include "ai2cpp/scr2cpp.h"

void* SCR_go_GetUniverseInit();
void* SCR_go_GetGlobalLibVars(unsigned long);
extern void* _Global_LIB_vars;
long MTH_IntModulo_C(long a, long b);
long SCR_string2unichar_C(long* buf, char* s, long n);
void SCR_strappend_s_C(long* buf, long n, char* s);
void SCR_strappend_i_C(long* buf, long n, long v);
char* SCR_unichar2string_C(long* buf);
char* SCR_string2wstring_C(char* s);
#define UNIV_L(off) (*(long*)((char*)SCR_go_GetUniverseInit() + (off)))
#define UNIV_P(off) (*(void**)((char*)SCR_go_GetUniverseInit() + (off)))
#define UP(off) ((char*)SCR_go_GetUniverseInit() + (off))

static const char lbl_1_rodata_B2C8[0xb8] = {
    91,76,111,97,100,105,110,103,93,32,67,97,110,39,116,32,
    70,105,110,100,32,83,112,97,119,110,101,114,44,32,68,117,
    112,108,105,99,97,116,101,100,32,111,98,106,101,99,116,115,
    32,97,116,116,97,99,104,101,100,32,116,111,32,82,83,50,
    95,66,97,115,101,32,33,33,10,0,0,0,91,75,51,68,
    95,83,112,108,97,115,104,84,101,120,116,117,114,101,95,68,
    105,115,112,108,97,121,93,32,84,105,112,115,32,35,0,0,
    84,105,112,115,0,0,0,0,191,128,0,0,64,160,0,0,
    91,75,51,68,95,83,112,108,97,115,104,84,101,120,116,117,
    114,101,95,72,105,100,101,93,32,84,105,112,115,32,35,0,
    67,48,0,0,128,0,0,0,0,0,0,0,36,0,0,0,
    48,0,0,0,46,0,0,0
};

long Global_IsTransitingChapters(SCR* scr, object o) {
    return UNIV_L(0x13c8c);
}

void Global_SetIsTransitingChapters(SCR* scr, object o, long v) {
    UNIV_L(0x13c8c) = v;
}

void Global_SetLastLoadedGroup(SCR* scr, object o, unsigned long v) {
    *(unsigned long*)((char*)SCR_go_GetUniverseInit() + 0x13c5c) = v;
    *(unsigned long*)((char*)SCR_go_GetUniverseInit() + 0x13c60) = v;
}

long Global_IsSaveEnabled(SCR* scr, object o) {
    return UNIV_L(0x1390c);
}

void Global_EnableSave(SCR* scr, object o, long v) {
    UNIV_L(0x1390c) = v;
    if (v == 0) {
        UNIV_L(0x13904) = 2;
        UNIV_L(0x13c90) = 1;
        UNIV_L(0x13cc4) = 1;
    }
}

long Global_IsInChallenge(SCR* scr, object o) {
    return UNIV_L(0x1391c);
}

long Global_GetEnemyMainType(SCR* scr, object o, long v) {
    switch (v - 0x18) {
    case 0: case 1: case 2: return 4;
    case 3: case 4: case 5: return 5;
    case 6: case 7: case 8: return 7;
    case 9: case 10: case 11: return 8;
    case 12: case 13: case 14: return 6;
    case 15: case 16: case 17: return 10;
    case 18: case 19: case 20: return 11;
    case 21: case 22: case 23: return 14;
    case 24: case 25: case 26: return 13;
    case 27: case 28: case 29: return 12;
    case 30: case 31: case 32: return 16;
    case 33: case 34: case 35: return 17;
    case 36: case 37: case 38: return 20;
    case 39: case 40: case 41: return 19;
    case 42: case 43: case 44: return 18;
    case 45: return 15;
    }
    return v;
}

// NONMATCHING: 94.5% digit loop register allocation
char* Global_GetMoneyName(SCR* scr, object o, long money) {
    long buf[12];
    long digits[5];
    char* r28 = (char*)lbl_1_rodata_B2C8;
    long m = money;
    for (long i = 0; i < 5; i++) {
        digits[i] = MTH_IntModulo_C(m, 1000);
        m = m / 1000;
    }
    SCR_string2unichar_C(buf, r28 + 0xa8, 3);
    SCR_strappend_s_C(buf, 3, (char*)r28 + 0xac);
    long flag = 0;
    for (long g = 4; g >= 0; g--) {
        long v = digits[g];
        if (v == 0 && flag == 0) continue;
        long pad = 2;
        long p = 10;
        for (long k = 0; k < 2; k++) {
            if (v / p != 0) pad--;
            p = p * 10;
        }
        if (flag != 0) {
            flag = 0;
            for (long k = 0; k < pad; k++) SCR_strappend_s_C(buf, 3, r28 + 0xb0);
        }
        SCR_strappend_i_C(buf, 3, v);
        if (g != 0) SCR_strappend_s_C(buf, 3, r28 + 0xb4);
        flag = 1;
    }
    if (flag == 0) SCR_strappend_s_C(buf, 3, r28 + 0xb0);
    return SCR_string2wstring_C(SCR_unichar2string_C(buf));
}

// NONMATCHING: 96.7% digit loop register allocation
char* Global_GetNumberName(SCR* scr, object o, long money) {
    long buf[12];
    long digits[5];
    char* r28 = (char*)lbl_1_rodata_B2C8;
    long m = money;
    for (long i = 0; i < 5; i++) {
        digits[i] = MTH_IntModulo_C(m, 1000);
        m = m / 1000;
    }
    SCR_string2unichar_C(buf, r28 + 0xa8, 3);
    long flag = 0;
    for (long g = 4; g >= 0; g--) {
        long v = digits[g];
        if (v == 0 && flag == 0) continue;
        long pad = 2;
        long p = 10;
        for (long k = 0; k < 2; k++) {
            if (v / p != 0) pad--;
            p = p * 10;
        }
        if (flag != 0) {
            flag = 0;
            for (long k = 0; k < pad; k++) SCR_strappend_s_C(buf, 3, r28 + 0xb0);
        }
        SCR_strappend_i_C(buf, 3, v);
        if (g != 0) SCR_strappend_s_C(buf, 3, r28 + 0xb4);
        flag = 1;
    }
    if (flag == 0) SCR_strappend_s_C(buf, 3, r28 + 0xb0);
    return SCR_string2wstring_C(SCR_unichar2string_C(buf));
}

void Global_LIB_StaticInit() {}

void Global_LIB_Init() {
    _Global_LIB_vars = SCR_go_GetGlobalLibVars(0x4d311ddf);
}
