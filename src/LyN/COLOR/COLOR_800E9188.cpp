// Script API: COLOR (part 1). Universe record table at lbl_8054DD84 (+0x4C40 table pointer, +0x4C44 stride);
// each record is a pointer found at table + id*stride. Natives pop their arguments last first and push the result.
#include "LyN/lyn.h"

// script VM stack (other files)
extern "C" long fn_8007E2C0();                                 // pop long
extern "C" float fn_8007F238();                                // pop float
extern "C" void fn_8007E434(long v);                           // push long
extern "C" void fn_8008059C(MTH_tt_Vector3* out);              // pop vector into out
extern "C" OBJ* fn_80090490();                                 // pop OBJ*

// container helpers (IO buffer at the table field)
extern "C" long fn_80025230(void* buf, void* elem);            // append element, returns its index
extern "C" void fn_80025548(void* buf, long idx);              // remove element at idx

extern void* lbl_8054DD84;                                     // universe

struct COL_Uni_ { char pad0[0x4c40]; char* tab; long stride; };

// record lookup (a macro: a helper function is not inlined by the compiler here)
#define COL_RecAt(id) (*(char**)(((COL_Uni_*)lbl_8054DD84)->tab + (id) * ((COL_Uni_*)lbl_8054DD84)->stride))

// record object: virtual slots start at +0x8 (index = (offset - 8) / 4)
struct COL_Obj_ {
    virtual void vf0(long);                                    // +0x08
    virtual void vf1(long, long);                              // +0x0C
    virtual void vf2(long, long, unsigned short, float, float); // +0x10
    virtual void vf3();                                        // +0x14
    virtual void vf4();                                        // +0x18
    virtual void vf5();                                        // +0x1C
    virtual void vf6();                                        // +0x20
    virtual void vf7();                                        // +0x24
};

// CameraOrderEvent class (static factory, returns a COL_Obj_ record)
struct EVE { static COL_Obj_* CameraOrderEvent_CreateOrder(unsigned long kind); };

extern "C" long fn_800E9188(long kind) {
    COL_Obj_* p = EVE::CameraOrderEvent_CreateOrder(kind);
    p->vf1(1, 1);
    return fn_80025230(&((COL_Uni_*)lbl_8054DD84)->tab, &p);
}

extern "C" void fn_800E91D4(COL_Obj_* self, long a, long b) {
    if (a) self->vf6();
    if (b) self->vf7();
}

extern "C" void fn_800E9234(long id) {
    COL_Obj_* r = (COL_Obj_*)COL_RecAt(id);
    if (r) r->vf0(1);
    fn_80025548(&((COL_Uni_*)lbl_8054DD84)->tab, id);
}

extern "C" char* fn_800E92CC(char* pc) {
    fn_8007E434(fn_800E9188(1));
    return pc + 4;
}

extern "C" char* fn_800E9304(char* pc) {
    fn_800E9234(fn_8007E2C0());
    return pc + 4;
}

extern "C" void fn_800E9338(long id, void* v) {
    *(void**)(COL_RecAt(id) + 4) = v;
}

extern "C" char* fn_800E9354(char* pc) {
    OBJ* o = fn_80090490();
    long id = fn_8007E2C0();
    fn_800E9338(id, o);
    return pc + 4;
}

extern "C" void fn_800E9394(long id, long v, MTH_tt_Vector3* vec) {
    char* r = COL_RecAt(id);
    *(long*)(r + 0xC) = v;
    MTH_M_VecCopy((MTH_tt_Vector3*)(r + 0x10), vec);
}

extern "C" char* fn_800E93C0(char* pc) {
    MTH_tt_Vector3 vec;
    fn_8008059C(&vec);
    long v = fn_8007E2C0();
    long id = fn_8007E2C0();
    fn_800E9394(id, v, &vec);
    return pc + 4;
}

extern "C" void fn_800E940C(long id, long v) {
    *(unsigned char*)(COL_RecAt(id) + 0x1C) = (unsigned char)v;
}

extern "C" char* fn_800E942C(char* pc) {
    unsigned char v = (unsigned char)fn_8007E2C0();
    long id = fn_8007E2C0();
    fn_800E940C(id, v);
    return pc + 4;
}

extern "C" void fn_800E929C(long id, unsigned short idx, float a, float b);

extern "C" char* fn_800E946C(char* pc) {
    unsigned short idx = (unsigned short)fn_8007E2C0();
    float a, b;
    b = fn_8007F238();
    a = fn_8007F238();
    long id = fn_8007E2C0();
    fn_800E929C(id, idx, a, b);
    return pc + 4;
}

// defined after its caller fn_800E946C: the target calls it out of line (it would be inlined otherwise)
extern "C" void fn_800E929C(long id, unsigned short idx, float a, float b) {
    ((COL_Obj_*)COL_RecAt(id))->vf2(0, 0, idx, a, b);
}

extern "C" char* fn_800E94D4(char* pc) {
    fn_8007E434(fn_800E9188(2));
    return pc + 4;
}

extern "C" char* fn_800E950C(char* pc) {
    fn_800E9234(fn_8007E2C0());
    return pc + 4;
}

extern "C" void fn_800E9540(long id, float a, float b, float c) {
    char* r = COL_RecAt(id);
    *(float*)(r + 0xC) = a;
    *(float*)(r + 0x10) = b;
    *(float*)(r + 0x14) = c;
}

extern "C" char* fn_800E9564(char* pc) {
    float a, b, c;
    c = fn_8007F238();
    b = fn_8007F238();
    a = fn_8007F238();
    long id = fn_8007E2C0();
    fn_800E9540(id, a, b, c);
    return pc + 4;
}

extern "C" void fn_800E95CC(long id, float a, float b, float c) {
    char* r = COL_RecAt(id);
    *(float*)(r + 0x18) = a;
    *(float*)(r + 0x1C) = b;
    *(float*)(r + 0x20) = c;
}

extern "C" char* fn_800E95F0(char* pc) {
    float a, b, c;
    c = fn_8007F238();
    b = fn_8007F238();
    a = fn_8007F238();
    long id = fn_8007E2C0();
    fn_800E95CC(id, a, b, c);
    return pc + 4;
}

// two values clamped to 100 (signed) at +4 and +8
extern "C" void fn_800E9658(long id, long a, long b) {
    char* r = COL_RecAt(id);
    long t;
    t = a > 100 ? 100 : a;
    *(long*)(r + 4) = t;
    t = b > 100 ? 100 : b;
    *(long*)(r + 8) = t;
}
