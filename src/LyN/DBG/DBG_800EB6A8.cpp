// Script API: DBG (debug trace / raster) natives. Most natives take the BVO-style slot pair at
// lbl_8054DDF0 + 0x2380C (see BVO_SLOT_TAKE in BVO/BVO_8017DF88.cpp) and then pop their script arguments;
// the taken value is discarded here. The *_C trace functions are empty in this build (blr).
#include "LyN/lyn.h"

struct SCR;
struct SCR_tt_StringID_;
extern void* lbl_8054DD84;                                         // universe (pool owner)
extern void* lbl_8054DDF0;                                         // engine state pointer; slots at +0x20000
extern "C" unsigned long fn_80076DE4(void* universe, void* pool, unsigned short type, unsigned long index);  // ViD::po_ModifierGetByType
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" long fn_8007E2C0();                                     // pop long
extern "C" MTH_tt_Vector3* fn_8007E678();                          // pop vector
extern "C" float fn_8007F238();                                    // pop float
extern "C" OBJ* fn_80090490();                                     // pop OBJ*
extern "C" void fn_8007E434(long v);                               // push long

extern long lbl_8054DE00;                                          // trace enable flag
extern long lbl_8054DE20;                                          // record stack pointer (bytes)
extern long lbl_8054DE24;                                          // record stack count
extern void** lbl_8054DE1C;                                        // record stack entries

// Takes the current slot value (bit 0: resolve a handle through one of two pools, bit 16 selects the
// universe pool), then the pending slot at +0x23810 becomes current.
#define DBG_SLOT_TAKE() {     char* s_ = (char*)lbl_8054DDF0 + 0x20000;     unsigned long v_ = *(unsigned long*)(s_ + 0x380c);     if (v_ & 1) {         if (v_ & 0x10000) {             *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));         } else {             *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));         }     }     *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); }

extern "C" char* fn_800EB6A8(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007E678();
    fn_8007E678();
    fn_80090490();
    return pc + 4;
}

extern "C" void* fn_800EB850();

extern "C" char* fn_800EB77C(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007E678();
    fn_8007E678();
    fn_800EB850();
    return pc + 4;
}

extern "C" char* fn_800EB878(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007E678();
    fn_8007E678();
    return pc + 4;
}

extern "C" char* fn_800EB948(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E678();
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    fn_8007E434(-1);
    return pc + 4;
}

extern "C" char* fn_800EBA24(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_800EBA58(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_800EBA8C(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_800EBAC0(char* pc) {
    fn_8007E2C0();
    fn_8007F238();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_800EBAF8(char* pc) {
    fn_8007E678();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_800EBB2C(char* pc) {
    fn_80090490();
    fn_8007E2C0();
    return pc + 4;
}

void DBG_RasterStart_C(SCR* self, char* name) {}

extern "C" char* fn_800EBB64(char* pc) {
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

void DBG_RasterStop_C(SCR* self, char* name) {}

extern "C" char* fn_800EBC30(char* pc) {
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

extern "C" long fn_800EBCF8(void* a, long b);

extern "C" char* fn_800EBD0C(char* pc) {
    long n = fn_8007E2C0();
    lbl_8054DE20 = lbl_8054DE20 - 4;
    long c = lbl_8054DE24 - 1;
    lbl_8054DE24 = c;
    fn_8007E434(fn_800EBCF8(lbl_8054DE1C[c], n));
    return pc + 4;
}

extern "C" char* fn_800EBD6C(char* pc) {
    DBG_SLOT_TAKE();
    fn_8007E2C0();
    fn_8007E678();
    fn_8007E678();
    fn_8007E678();
    fn_8007E678();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_800EBE48(char* pc) {
    fn_800EB850();
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

void DBG_TraceStringID_C(SCR* self, long id, SCR_tt_StringID_& sid) {}

struct DBG_Id8_ { char b[8]; };

extern "C" char* fn_800EBF18(char* pc) {
    DBG_Id8_ tmp;
    long sp = lbl_8054DE20 - 8;
    lbl_8054DE20 = sp;
    long c = lbl_8054DE24 - 1;
    lbl_8054DE24 = c;
    memcpy(&tmp, lbl_8054DE1C[c], 8);
    fn_8007E2C0();
    DBG_SLOT_TAKE();
    return pc + 4;
}

void DBG_EnableDebugTraceInFinal_C(long on) { lbl_8054DE00 = (on != 0); }

extern "C" char* fn_800EC020(char* pc) {
    DBG_EnableDebugTraceInFinal_C(fn_8007E2C0());
    return pc + 4;
}

// Defined after its callers (small leaf calls must not be inlined into them; the target uses bl).
// Always 0 in the target (the compiler emits and-with-zero); the (b & 0) form reproduces its subic/subfe/andc.
extern "C" long fn_800EBCF8(void* a, long b) { return (b == 0) ? (b & 0) : 0; }

// Defined after its callers (fn_800EB77C, fn_800EBE48 call it with bl in the target).
extern "C" void* fn_800EB850() {
    long sp = lbl_8054DE20 - 0x40;
    lbl_8054DE20 = sp;
    long c = lbl_8054DE24 - 1;
    lbl_8054DE24 = c;
    return lbl_8054DE1C[c];
}
