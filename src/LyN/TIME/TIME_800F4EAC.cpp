// Script API: TIME (calendar getters: seconds, minute, hour, day, month, year) and their script-VM natives,
// followed by the SAV_Dst helpers (lbl_8054DE08) and the SCR_SFCreate wrapper, 0x800F4EAC-0x800F5260.
#include "LyN/lyn.h"

extern "C" long fn_8007E2C0();                        // VM pop (long)
extern "C" void fn_8007E434(long v);                  // VM push (long)

// OS calendar getters (the low bits of each result are the field value)
extern "C" long fn_8003DDF0();                        // seconds
extern "C" long fn_8003DE20();                        // minute
extern "C" long fn_8003DE50();                        // hour
extern "C" long fn_8003DE80();                        // day
extern "C" long fn_8003DEB0();                        // month
extern "C" long fn_8003DEE0();                        // year

// script-VM natives: read the field, push it, return pc + 4 (pc is kept in r31 across the calls)
extern "C" char* fn_800F4EAC(char* pc) {
    fn_8007E434((unsigned char)fn_8003DDF0());
    return pc + 4;
}

unsigned char TIME_MinuteGet_C() { return (unsigned char)fn_8003DE20(); }

extern "C" char* fn_800F4F08(char* pc) {
    fn_8007E434(TIME_MinuteGet_C());
    return pc + 4;
}

unsigned char TIME_HourGet_C() { return (unsigned char)fn_8003DE50(); }

extern "C" char* fn_800F4F64(char* pc) {
    fn_8007E434(TIME_HourGet_C());
    return pc + 4;
}

unsigned char TIME_DayGet_C() { return (unsigned char)fn_8003DE80(); }

extern "C" char* fn_800F4FC0(char* pc) {
    fn_8007E434(TIME_DayGet_C());
    return pc + 4;
}

unsigned char TIME_MonthGet_C() { return (unsigned char)fn_8003DEB0(); }

extern "C" char* fn_800F501C(char* pc) {
    fn_8007E434(TIME_MonthGet_C());
    return pc + 4;
}

unsigned short TIME_YearGet_C() { return (unsigned short)fn_8003DEE0(); }

extern "C" char* fn_800F5078(char* pc) {
    fn_8007E434(TIME_YearGet_C());
    return pc + 4;
}

// SAV_Dst: the script special-flag bitfield at lbl_8054DE08 (same layout as in SAV_800EF254.cpp; R4: TOObitfield,
// {data, stride}). fn_8002570C is its out-of-line constructor (R4 __ct__11TOObitfieldFv: zeroes both words).
extern "C" void fn_8002570C(void* d);
struct SAV_Dst {
    char* base;
    unsigned long cap;
    SAV_Dst() { fn_8002570C(this); }
};
extern SAV_Dst lbl_8054DE08;

extern "C" void fn_8002571C(SAV_Dst* d, long cap);
extern "C" void fn_800257B8(SAV_Dst* d);
extern "C" void fn_800257D8(SAV_Dst* d, long a);
extern "C" void fn_8002580C(SAV_Dst* d, long a);
extern "C" long fn_80025844(SAV_Dst* d, long a);

void SCR_SFCreate() { fn_8002571C(&lbl_8054DE08, 10000); }

extern "C" void fn_800F50BC() { fn_800257B8(&lbl_8054DE08); }

extern "C" void fn_800F50C4(long a) { fn_800257D8(&lbl_8054DE08, a); }

extern "C" void fn_800F50D0(long a) { fn_8002580C(&lbl_8054DE08, a); }

extern "C" long fn_800F50DC(long a) { return fn_80025844(&lbl_8054DE08, a); }

extern "C" char* fn_800F50E8(char* pc) {
    fn_800257D8(&lbl_8054DE08, fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_800F5124(char* pc) {
    fn_8002580C(&lbl_8054DE08, fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_800F5160(char* pc) {
    long v = fn_8007E2C0();
    if (fn_80025844(&lbl_8054DE08, v) != 0) fn_8002580C(&lbl_8054DE08, v);
    else fn_800257D8(&lbl_8054DE08, v);
    return pc + 4;
}

extern "C" char* fn_800F51C4(char* pc) {
    long v = fn_8007E2C0();
    fn_8007E434(fn_80025844(&lbl_8054DE08, v));
    return pc + 4;
}

// v == 0 || v == -1 (unsigned compare: the target's addis/cmplwi form)
extern "C" char* fn_800F5204(char* pc) {
    unsigned long v = fn_8007E2C0();
    long r = 0;
    if (v == 0) goto set;
    if (v != -1) goto done;
set:
    r = 1;
done:
    fn_8007E434(r);
    return pc + 4;
}

// The unit's global (original unit SCR_specflag.cpp). Its construction is the static initializer
// __sinit_\SCR_specflag_cpp (0x800F5258: li r3,lbl_8054DE08; b fn_8002570C, no destructor registered).
// The constructor is inline here, so the initializer calls a generated __ct__7SAV_DstFv (a tail call to it)
// instead of fn_8002570C directly. The compiler also names the initializer after this file
// (__sinit_\TIME_800F4EAC_cpp); `check` scores it against __sinit_\SCR_specflag_cpp through tools/sinit_map.json.
// NONMATCHING: 97.5% (sinit) logic verified: the two instructions are identical; only the callee NAME differs (__ct__7SAV_DstFv here,
// fn_8002570C in config/symbols.txt until it is renamed). With that name applied to the target it is 100% exact.
SAV_Dst lbl_8054DE08;
