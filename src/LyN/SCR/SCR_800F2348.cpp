// Script API: SCR triggers / signals / string natives (0x800F2348-0x800F2930).
#include "LyN/lyn.h"

struct ViD_tt_Stock_ { char pad[0x8C]; };
struct SCR_tt_Trigger_ {
    long f00;                    // 0x00 count / valid flag
    char pad04[0x40];
    unsigned long f44;           // 0x44 key for LOA_pt_KeySearchRealAddress
    char pad48[4];
    long f4c;                    // 0x4C
    long f50;                    // 0x50
    ViD_tt_Stock_ stock;         // 0x54 stock (0x8C bytes)
};
struct SCR_tt_Signal_ { char pad[0x50]; long f50; };   // 0x50 flag, 0x54-byte header

extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_8007E434(long v);                          // VM push (long)
extern "C" long fn_8007E2C0();                                // VM pop (long)
extern "C" long fn_8007E2EC();                                // VM pop (long), pointer argument
extern "C" long fn_8003C0FC(const char* s);                   // strlen
extern "C" char* fn_8003C164(char* d, const char* s, long n); // strncpy
extern "C" void* fn_800CC538(unsigned long size);             // heap alloc
extern "C" SCR_tt_Signal_* fn_800F0FC8();                     // VM pop of a signal pointer
extern "C" long fn_80165678(void* p);
unsigned long LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long x);
unsigned long STD_HashString(char* s);
SCR_tt_Trigger_* SCR_Pop_triggerptr();
long SCR_IsValidSignal_C(SCR_tt_Signal_* s);

extern char* lbl_8054DE18;        // stock store base
extern long lbl_8054DE20;         // stock store offset
extern char** lbl_8054DE1C;       // stock pointer table
extern long lbl_8054DE24;         // stock pointer count

unsigned long SCR_GetObjFromTrigger_C(SCR_tt_Trigger_* t) {
    return LOA_pt_KeySearchRealAddress(t->f44, 0);
}

extern "C" char* fn_800F2354(char* pc) {
    SCR_tt_Trigger_* t = SCR_Pop_triggerptr();
    fn_8007E434(SCR_GetObjFromTrigger_C(t));
    return pc + 4;
}

extern "C" char* fn_800F2394(char* pc) {
    SCR_tt_Signal_* src = fn_800F0FC8();
    SCR_tt_Trigger_* dst = SCR_Pop_triggerptr();
    memcpy(dst, src, 0x54);
    return pc + 4;
}

void SCR_TriggerGetStock_C(SCR_tt_Trigger_* t, ViD_tt_Stock_* s) {
    memcpy(s, &t->stock, 0x8C);
}

// NONMATCHING: 92% register allocation of the stock-stack pointer/count (logic verified)
extern "C" char* fn_800F23EC(char* pc) {
    SCR_tt_Trigger_* t = SCR_Pop_triggerptr();
    ViD_tt_Stock_ tmp;
    memcpy(&tmp, &t->stock, 0x8C);
    memcpy(lbl_8054DE18 + lbl_8054DE20, &tmp, 0x8C);
    long n = lbl_8054DE24;
    lbl_8054DE1C[n] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE24 = n + 1;
    lbl_8054DE20 = lbl_8054DE20 + 0x8C;
    return pc + 4;
}

void SCR_TriggerSetStock_C(SCR_tt_Trigger_* t, ViD_tt_Stock_* s) {
    memcpy(&t->stock, s, 0x8C);
}

extern "C" char* fn_800F2484(char* pc) {
    ViD_tt_Stock_* mem = (ViD_tt_Stock_*)fn_800CC538(0x8C);
    SCR_tt_Trigger_* t = SCR_Pop_triggerptr();
    memcpy(&t->stock, mem, 0x8C);
    return pc + 4;
}

long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t) {
    if (fn_80165678(t)) return t->f50 != 0;
    long r = 0;
    if (t->f00 != 0 && t->f50 != 0) {
        if (t->f44 == 0 || t->f4c != 0) r = 1;
    }
    return r;
}

extern "C" char* fn_800F254C(char* pc) {
    SCR_tt_Trigger_* t = SCR_Pop_triggerptr();
    fn_8007E434(SCR_IsValidTrigger_C(t));
    return pc + 4;
}

extern "C" char* fn_800F2594(char* pc) {
    fn_8007E434(SCR_IsValidSignal_C(fn_800F0FC8()));
    return pc + 4;
}

// SCR_IsValidSignal_C is called out of line by fn_800F2594 in the target, so it is defined after its caller.
long SCR_IsValidSignal_C(SCR_tt_Signal_* s) {
    return s->f50 != 0;
}

extern "C" char* fn_800F25CC(char* pc) {
    memset(fn_800F0FC8(), 0, 0x54);
    return pc + 4;
}

extern "C" char* fn_800F2608(char* pc) {
    fn_8007E434(fn_8007E2EC());
    return pc + 4;
}

// NONMATCHING: 82% CodeWarrior folds the two range tests into one unsigned compare (target keeps cmpwi pairs), zero loop uses stwu, register order differs (logic verified)
// lowercases the ASCII letters of the first n characters of src (stops at the first other character),
// packs the result into a long (first 4 bytes)
extern "C" long fn_800F263C(const char* src, long n) {
    long sp8;
    char sp10[0x40];
    long* z = (long*)((char*)&sp8 + 4);
    for (long i = 8; i != 0; i--) {
        z[1] = 0;
        z += 2;
        *z = 0;
    }
    memset(sp10, 0, 0x40);
    fn_8003C164(sp10, src, n + 1);
    unsigned char* out = (unsigned char*)&sp8;
    char* p = sp10;
    for (long i = n; i > 0; i--) {
        long c = *(unsigned char*)p;
        if (c >= 'A' && c <= 'Z') {
            *out++ = (unsigned char)(c + 0x20);
        } else if (c >= 'a' && c <= 'z') {
            *out++ = c;
        } else {
            break;
        }
        p++;
    }
    return sp8;
}

extern "C" char* fn_800F2704(char* pc) {
    long n = fn_8007E2C0();
    long s = fn_8007E2C0();
    fn_8007E434(fn_800F263C((const char*)s, n));
    return pc + 4;
}

extern "C" char* fn_800F2748(char* pc) {
    fn_8007E434(fn_8007E2EC());
    return pc + 4;
}

extern "C" char* fn_800F277C(char* pc) {
    fn_8007E434(STD_HashString((char*)fn_8007E2C0()));
    return pc + 4;
}

void SCR_string2unichar_C(long* dst, char* src, long n) {
    fn_8003C164((char*)dst, src, n * 4);
}

extern "C" char* fn_800F27BC(char* pc) {
    long n = fn_8007E2C0();
    long src = fn_8007E2C0();
    long dst = fn_8007E2EC();
    SCR_string2unichar_C((long*)dst, (char*)src, n);
    return pc + 4;
}

void SCR_strcpy_C(long* dst, long* src, long n) {
    fn_8003C164((char*)dst, (const char*)src, n * 4);
}

extern "C" char* fn_800F2810(char* pc) {
    long n = fn_8007E2C0();
    long src = fn_8007E2EC();
    long dst = fn_8007E2EC();
    SCR_strcpy_C((long*)dst, (long*)src, n);
    return pc + 4;
}

extern "C" char* fn_800F285C(char* pc) {
    fn_8007E434(fn_8003C0FC((const char*)fn_8007E2EC()));
    return pc + 4;
}

// Script API: SCR strings. Pilot: only some functions done.
void SCR_strcat_C(long* dst, long* src, long max) {
    long n = fn_8003C0FC((char*)dst);
    long rem = max * 4 - n;
    if (rem >= 0) fn_8003C164((char*)dst + n, (char*)src, rem);
}

extern "C" char* fn_800F28E4(char* pc) {
    long src;
    long max = fn_8007E2C0();
    src = fn_8007E2EC();
    long dst = fn_8007E2EC();
    SCR_strcat_C((long*)dst, (long*)src, max);
    return pc + 4;
}
