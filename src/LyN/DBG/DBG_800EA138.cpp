// Script API: DBG (debug trace / raster) natives, 0x800EA138-0x800EAA1C. The *_C trace functions are empty
// in this build (blr); their natives pop the script arguments (last argument first) and discard them. The
// natives that take a slot pair use the same DBG_SLOT_TAKE block as DBG_800EB6A8.cpp.
#include "LyN/lyn.h"

struct SCR;
struct DBG_Universe_ { char pad[0x0c]; void* x0c; };
extern DBG_Universe_* lbl_8054DD84;                                // universe (pool owner)
extern void* lbl_8054DDF0;                                         // engine state pointer; slots at +0x20000
extern "C" void* fn_80076DE4(DBG_Universe_* u, void* pool, unsigned long index, unsigned short gen);
extern "C" long fn_8007E2C0();                                     // pop long
extern "C" MTH_tt_Vector3* fn_8007E678();                          // pop vector
extern "C" float fn_8007F238();                                    // pop float
extern "C" OBJ* fn_80090490();                                     // pop OBJ*

// Takes the current slot value (bit 0: resolve a handle through one of two pools, bit 16 selects the
// universe pool), then the pending slot at +0x23810 becomes current.
#define DBG_SLOT_TAKE() { \
    char* ep = (char*)lbl_8054DDF0 + 0x20000; \
    unsigned long v = *(unsigned long*)(ep + 0x380c); \
    if (v & 1) { \
        if (v & 0x10000) { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, (char*)lbl_8054DD84->x0c + 0x18, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1); \
        } else { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(ep + 0x3804) + 0x2c, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1); \
        } \
    } \
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); \
}

extern "C" char* fn_800EA138(char* pc) {
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_800EA168(char* pc) {
    fn_8007E2C0();
    return pc + 4;
}

void DBG_TraceEOL_C(SCR* scr, long id) {
}

// NONMATCHING: 85.7% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EA19C(char* pc) {
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

void DBG_TraceHexa_C(SCR* scr, long id, long value) {
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EA268(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

void DBG_TraceInt_C(SCR* scr, long id, long value) {
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EA338(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

void DBG_TraceKey_C(SCR* scr, long id, long value) {
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EA408(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

void DBG_TraceKeyName_C(SCR* scr, long id, long value) {
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EA4D8(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

void DBG_TraceFloat_C(SCR* scr, long id, float value) {
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EA5A8(char* pc) {
    fn_8007F238();
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

void DBG_TraceVector_C(SCR* scr, long id, MTH_tt_Vector3* v) {
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EA678(char* pc) {
    fn_8007E678();
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

extern "C" char* fn_800EA744(char* pc) {
    fn_8007E2C0();
    return pc + 4;
}

void DBG_TraceString_C(SCR* scr, long id, char* text) {
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EA778(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

void DBG_TraceWString_C(SCR* scr, long id, unsigned short* text) {
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EA848(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

void DBG_TraceError_C(SCR* scr, long id, char* text) {
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EA918(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

extern "C" char* fn_800EA9E4(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

void DBG_TraceObj_C(SCR* scr, long id, OBJ* obj) {
}
