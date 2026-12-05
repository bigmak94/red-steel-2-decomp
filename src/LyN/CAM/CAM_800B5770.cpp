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
struct CAM_Rec {                       // 0x64 bytes, first record of id at state + 0xD54 + id * 0xC80
    long type;                         // +0x00 (state +0xD54): 0 = point, 1 = direction
    float f04;                         // +0x04
    float f08;                         // +0x08
    long mark;                         // +0x0C (-1 when none)
    MTH_tt_Vector3 dir;                // +0x10 normalized direction
    MTH_tt_Vector3 pos;                // +0x1C position
    char p28[0x30];
    char payload[12];                  // +0x58
};
// Record (id, slot): the base is re-read for every access, as in the target.
inline CAM_Rec* CAM_RecGet(void* base, unsigned long id, long slot) {
    return (CAM_Rec*)((char*)base + id * 0xC80 + 0xD54) + slot;
}
#define CAM_REC(id, slot) CAM_RecGet(lbl_8054E178, id, slot)

extern "C" long fn_800B5848(void* base, unsigned long id);
extern "C" void fn_800B586C(void* base, unsigned long id, long slot, MTH_tt_Vector3* v);
extern "C" void* fn_800B5894(void* base, unsigned long id, long slot, const void* src);
extern "C" void fn_800B5950(unsigned long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c, float f1, float f2);

extern "C" void fn_800B5770(unsigned long id, MTH_tt_Vector3* v, long mark, float f) {
    long slot = fn_800B5848(lbl_8054E178, id);
    CAM_REC(id, slot)->type = 0;
    CAM_REC(id, slot)->f04 = f;
    if (mark == 0) {
        mark = -1;
    }
    CAM_REC(id, slot)->mark = mark;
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
        return memcpy(CAM_RecGet(base, id, slot)->payload, src, 12);
    }
    return memset(CAM_RecGet(base, id, slot)->payload, 0, 12);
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
extern "C" void fn_800B5950(unsigned long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c, float f1, float f2) {
    long slot = fn_800B5848(lbl_8054E178, id);
    CAM_REC(id, slot)->type = 1;
    CAM_REC(id, slot)->f04 = f1;
    CAM_REC(id, slot)->f08 = f2;
    if (c == 0) {
        c = -1;
    }
    CAM_REC(id, slot)->mark = c;
    fn_800B586C(lbl_8054E178, id, slot, a);

    register MTH_tt_Vector3* d = &CAM_REC(id, slot)->dir;
    register const MTH_tt_Vector3* _b = b;
    register float l2;
    register float sq;
    asm {
        psq_l sq, 0(_b), 0, 0
        ps_mul sq, sq, sq
        lfs l2, 8(_b)
        ps_madd l2, l2, l2, sq
        ps_sum0 l2, l2, sq, sq
    }
    if (0.0f != l2) {
        register float inv;
        register float c3 = 3.0f;
        register float c05 = 0.5f;
        register float t;
        register float h;
        register float est;
        register float va, ra, vb, rb;
        asm {
            frsqrte est, l2
            fmuls t, est, est
            fmuls h, est, c05
            fnmsubs t, t, l2, c3
            fmuls inv, t, h
            psq_l va, 0(_b), 0, 0
            ps_muls0 ra, va, inv
            psq_st ra, 0(d), 0, 0
            psq_l vb, 8(_b), 1, 0
            ps_muls0 rb, vb, inv
            psq_st rb, 8(d), 1, 0
        }
    } else {
        d->z = 0.0f;
        d->y = 0.0f;
        d->x = 0.0f;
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
