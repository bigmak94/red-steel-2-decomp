// Script API: SCR string IDs (vector -> ID, ID compare / validity, ID stack pops) (0x800F48A0-0x800F4A9C).
#include "LyN/lyn.h"

struct SCR_tt_StringID_ { long id; long id2; };   // 8 bytes (verified: MSGLIB_IsValidID tests both words)

extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" long fn_8007E2C0();                          // pop long
extern "C" void fn_8007E434(long v);                    // push long
extern "C" MTH_tt_Vector3* fn_8007E678();               // pop vector pointer
extern "C" SCR_tt_StringID_* fn_800F48FC();             // pop StringID pointer (table at lbl_8054DE1C)

extern long lbl_8054DDFC;                               // 4-byte scratch global (last popped long)
extern long lbl_8054DE20;                               // stack store offset (8 bytes per StringID)
extern char** lbl_8054DE1C;                             // stack pointer table
extern long lbl_8054DE24;                               // stack pointer count

void SCR_vector2stringID_C(MTH_tt_Vector3* v, SCR_tt_StringID_& id) {
    memcpy(&id, v, 8);
}

extern "C" char* fn_800F48B4(char* pc) {
    SCR_tt_StringID_* dst = fn_800F48FC();
    MTH_tt_Vector3* src = fn_8007E678();
    SCR_vector2stringID_C(src, *dst);
    return pc + 4;
}

extern "C" SCR_tt_StringID_* fn_800F48FC() {
    lbl_8054DE20 -= 8;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    return (SCR_tt_StringID_*)lbl_8054DE1C[n];
}

long SCR_StringIDIsEqual_C(SCR_tt_StringID_& a, SCR_tt_StringID_& b) {
    long r = 0;
    if (a.id2 == b.id2 && a.id == b.id) r = 1;
    return r;
}

extern "C" char* fn_800F4954(char* pc) {
    SCR_tt_StringID_* b = fn_800F48FC();
    SCR_tt_StringID_* a = fn_800F48FC();
    fn_8007E434(SCR_StringIDIsEqual_C(*a, *b));
    return pc + 4;
}

long SCR_StringIDIsValid_C(SCR_tt_StringID_& s) {
    long r = 0;
    if (s.id2 != 0 || s.id != 0) r = 1;
    return r;
}

// SCR_StringIDIsValid_C written in place (the target inlines it here).
extern "C" char* fn_800F49C0(char* pc) {
    SCR_tt_StringID_* s = fn_800F48FC();
    long r = 0;
    if (s->id2 != 0 || s->id != 0) r = 1;
    fn_8007E434(r);
    return pc + 4;
}

extern "C" char* fn_800F4A18(char* pc) {
    lbl_8054DDFC = fn_8007E2C0();
    return pc + 4;
}

long SCR_IsUnivActive_C() {
    return 1;
}

extern "C" char* fn_800F4A54(char* pc) {
    fn_8007E434(SCR_IsUnivActive_C());
    return pc + 4;
}

long SCR_IntToPortal_C(long p) {
    return p;
}

extern "C" char* fn_800F4A8C(char* pc) {
    fn_8007E434(SCR_IntToPortal_C(fn_8007E2C0()));
    return pc + 4;
}
