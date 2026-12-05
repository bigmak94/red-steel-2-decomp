// Script API: DBG (debug trace / raster / render) natives, 0x800EAA1C-0x800EB6A8 range of the packet (D0499).
// The *_C render and trace functions are empty in this build (blr). Their natives pop the script arguments
// (last argument first) and discard them; the natives that take a slot pair use the DBG_SLOT_TAKE block
// shared with DBG_800EA138.cpp and DBG_800EB6A8.cpp.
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

extern long lbl_8054DE20;                                          // record stack pointer (bytes)
extern long lbl_8054DE24;                                          // record stack count
extern void** lbl_8054DE1C;                                        // record stack entries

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

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EAA1C(char* pc) {
    fn_80090490();
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

void DBG_TraceMdf_C(SCR* scr, long id, MDF* mdf) {
}

// NONMATCHING: 86.0% record-stack touch and take-block register allocation; logic verified
extern "C" char* fn_800EAAEC(char* pc) {
    long sp = lbl_8054DE20 - 4;
    lbl_8054DE20 = sp;
    long c = lbl_8054DE24 - 1;
    lbl_8054DE24 = c;
    unsigned long v = *(unsigned long*)lbl_8054DE1C[c];
    if (v & 1) {
        if (v & 0x10000) {
            fn_80076DE4(lbl_8054DD84, (char*)lbl_8054DD84->x0c + 0x18, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1);
        } else {
            char* ep = (char*)lbl_8054DDF0 + 0x20000;
            fn_80076DE4(lbl_8054DD84, *(char**)(ep + 0x3804) + 0x2c, (v & 0xFFFF0000) >> 17, (v & 0xFFFF) >> 1);
        }
    }
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

void DBG_Error_C(char* text) {
}

extern "C" char* fn_800EAC4C(char* pc) {
    fn_8007E2C0();
    return pc + 4;
}

void DBG_Assert_C(long cond, char* text) {
}

extern "C" char* fn_800EAC80(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_800EACB4(char* pc) {
    return pc + 4;
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EACBC(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007E678();
    fn_8007E678();
    return pc + 4;
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EAD8C(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007E678();
    fn_8007E678();
    fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EAE64(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007E678();
    fn_8007E678();
    return pc + 4;
}

void DBG_RenderVector_C(SCR* scr, MTH_tt_Vector3* a, MTH_tt_Vector3* b, unsigned long color) {
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EAF34(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007E678();
    fn_8007E678();
    return pc + 4;
}

void DBG_RenderCircle_C(SCR* scr, MTH_tt_Vector3* a, MTH_tt_Vector3* b, float radius, unsigned long color) {
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EB008(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007F238();
    fn_8007E678();
    fn_8007E678();
    return pc + 4;
}

void DBG_RenderDisc_C(SCR* scr, MTH_tt_Vector3* a, MTH_tt_Vector3* b, float radius, unsigned long color) {
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EB0E0(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007F238();
    fn_8007E678();
    fn_8007E678();
    return pc + 4;
}

void DBG_RenderSphere_C(SCR* scr, MTH_tt_Vector3* center, float radius, unsigned long color) {
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EB1B8(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007F238();
    fn_8007E678();
    return pc + 4;
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EB288(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007F238();
    fn_8007E678();
    fn_8007E678();
    return pc + 4;
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EB360(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007F238();
    fn_8007E678();
    fn_8007E678();
    return pc + 4;
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EB434(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007F238();
    fn_8007E678();
    fn_8007E678();
    return pc + 4;
}

void DBG_RenderTriangle_C(SCR* scr, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, unsigned long color) {
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EB50C(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007E678();
    fn_8007E678();
    fn_8007E678();
    return pc + 4;
}

// NONMATCHING: 86.0% take-block register allocation (slot base r3/r4, gen/index order); logic verified
extern "C" char* fn_800EB5E0(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    return pc + 4;
}
