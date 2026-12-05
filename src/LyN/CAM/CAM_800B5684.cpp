// CAM record copy (0x800B5684): copies a 12-byte vector into the record at +0x8C.
// fn_800B5698 is the script native that pops a vector and moves the collision context's cur/next slot.
#include "LyN/lyn.h"

struct UNI_ { char pad0[0xc]; char* p0c; };
struct CTX_ { char pad0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };

extern void* lbl_8054DD84;                                     // universe
extern void* lbl_8054DDF0;                                     // collision context
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" MTH_tt_Vector3* fn_8007E678();                      // VM pop (vector pointer)

extern "C" void fn_800B5684(void* rec, MTH_tt_Vector3* src) {
    MTH_M_VecCopy((MTH_tt_Vector3*)((char*)rec + 0x8c), src);
}

extern "C" char* fn_800B5698(char* pc) {
    unsigned long v = ((CTX_*)lbl_8054DDF0)->cur;
    if (v & 1) {
        if (v & 0x10000) {
            UNI_* u = (UNI_*)lbl_8054DD84;
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(u, u->p0c + 0x18, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        } else {
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84, ((CTX_*)lbl_8054DDF0)->p23804 + 0x2c, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        }
    }
    unsigned long rec = ((CTX_*)lbl_8054DDF0)->cur;
    ((CTX_*)lbl_8054DDF0)->cur = ((CTX_*)lbl_8054DDF0)->next;
    fn_800B5684((void*)rec, fn_8007E678());
    return pc + 4;
}
