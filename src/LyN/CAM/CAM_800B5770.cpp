// CAM view-slot table (K3D state lbl_8054E178). Per id: a slot counter at +0x19D54 + id*4 and
// records of stride 0x64 inside a 0xC80 block per id: +0xD54 type, +0xD58/+0xD5C floats, +0xD60 mark,
// +0xD64 normalized direction, +0xD70 position, +0xDAC 12-byte payload (memset or memcpy).
#include "LyN/lyn.h"

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" long fn_8007E2C0();                                 // VM pop (long)
extern "C" float fn_8007F238();                                // VM pop (float)
extern "C" MTH_tt_Vector3* fn_8007E678();                      // VM pop (vector pointer)
extern void* lbl_8054E178;                                     // K3D state object
#define CAM_SLOT_REC(id, slot, off) ((char*)lbl_8054E178 + (id) * 0xC80 + (slot) * 0x64 + (off))

extern "C" long fn_800B5848(void* base, unsigned long id);
extern "C" void fn_800B586C(void* base, unsigned long id, long slot, MTH_tt_Vector3* v);
// NONMATCHING: 97% register allocation of the two address computations
extern "C" void* fn_800B5894(void* base, unsigned long id, long slot, const void* src);
extern "C" void fn_800B5950(unsigned long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c, float f1, float f2);

// NONMATCHING: 89% element address computed in a different order (base + slot*0x64 scheduling)
extern "C" void fn_800B5770(unsigned long id, MTH_tt_Vector3* v, long mark, float f) {
    long slot = fn_800B5848(lbl_8054E178, id);
    *(long*)CAM_SLOT_REC(id, slot, 0xD54) = 0;
    *(float*)CAM_SLOT_REC(id, slot, 0xD58) = f;
    if (mark == 0) {
        mark = -1;
    }
    *(long*)CAM_SLOT_REC(id, slot, 0xD60) = mark;
    fn_800B586C(lbl_8054E178, id, slot, v);
    fn_800B5894(lbl_8054E178, id, slot, 0);
    *(long*)((char*)lbl_8054E178 + 0x19D54 + id * 4) += 1;
}

extern "C" long fn_800B5848(void* base, unsigned long id) {
    if (id >= 0x20) {
        return 0;
    }
    return *(long*)((char*)base + 0x19D54 + id * 4);
}

extern "C" void fn_800B586C(void* base, unsigned long id, long slot, MTH_tt_Vector3* v) {
    char* p = (char*)base + id * 0xC80;
    p = p + slot * 0x64 + 0xD70;
    MTH_M_VecCopy((MTH_tt_Vector3*)p, v);
}

extern "C" void* fn_800B5894(void* base, unsigned long id, long slot, const void* src) {
    if (src != 0) {
        char* p = (char*)base + id * 0xC80;
        return memcpy(p + slot * 0x64 + 0xDAC, src, 12);
    }
    char* p = (char*)base + id * 0xC80;
    return memset(p + slot * 0x64 + 0xDAC, 0, 12);
}

// Script native: pops (id, vec, mark, f) and calls fn_800B5770, then returns pc + 4.
extern "C" char* fn_800B58DC(char* pc) {
    long mark = fn_8007E2C0();
    float f = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    long id = fn_8007E2C0();
    fn_800B5848(lbl_8054E178, id);
    fn_800B5770(id, v, mark, f);
    return pc + 4;
}

// Fills the record of id as a normalized direction (b) with position (a) and two floats (f1, f2).
// NONMATCHING: 65% target normalizes with paired-single ps_mul/ps_muls0 and orders the length sum differently; logic matches
extern "C" void fn_800B5950(unsigned long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c, float f1, float f2) {
    long slot = fn_800B5848(lbl_8054E178, id);
    *(long*)CAM_SLOT_REC(id, slot, 0xD54) = 1;
    *(float*)CAM_SLOT_REC(id, slot, 0xD58) = f1;
    *(float*)CAM_SLOT_REC(id, slot, 0xD5C) = f2;
    if (c == 0) {
        c = -1;
    }
    *(long*)CAM_SLOT_REC(id, slot, 0xD60) = c;
    fn_800B586C(lbl_8054E178, id, slot, a);

    float len2 = (b->z * b->z + b->x * b->x) + b->y * b->y;
    if (len2 != 0.0f) {
        register float x = len2;
        register float est;
        asm {
            frsqrte est, x
        }
        float t = est * est;
        float u = 3.0f - len2 * t;
        float h = est * 0.5f;
        float inv = u * h;
        *(float*)CAM_SLOT_REC(id, slot, 0xD64) = b->x * inv;
        *(float*)CAM_SLOT_REC(id, slot, 0xD68) = b->y * inv;
        *(float*)CAM_SLOT_REC(id, slot, 0xD6C) = b->z * inv;
    } else {
        *(float*)CAM_SLOT_REC(id, slot, 0xD6C) = 0.0f;
        *(float*)CAM_SLOT_REC(id, slot, 0xD68) = 0.0f;
        *(float*)CAM_SLOT_REC(id, slot, 0xD64) = 0.0f;
    }
    fn_800B5894(lbl_8054E178, id, slot, 0);
    *(long*)((char*)lbl_8054E178 + 0x19D54 + id * 4) += 1;
}

// Script native: pops (c, f1, f2, b, a, id), calls fn_800B5950, then returns pc + 4.
extern "C" char* fn_800B5ADC(char* pc) {
    long c = fn_8007E2C0();
    float f1 = fn_8007F238();
    float f2 = fn_8007F238();
    MTH_tt_Vector3* b = fn_8007E678();
    MTH_tt_Vector3* a = fn_8007E678();
    long id = fn_8007E2C0();
    fn_800B5848(lbl_8054E178, id);
    fn_800B5950(id, a, b, c, f1, f2);
    return pc + 4;
}
