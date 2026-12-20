// Script API: CAM (camera views) _C functions and their script-VM natives.
// A "view" is fetched from the universe (lbl_8054DD84) by index: fn_800829C0(universe, id) = universe + 0x77B4 + id*0xA4.
// The view's camera object answers position / sight / banking / focal through small accessors (fn_802A2Bxx).
#include "LyN/lyn.h"

struct CAM_View { char pad[0x9c]; unsigned long flags; };
struct OBJ_ { char x0[4]; char pad[0x18 - 4]; unsigned long flags; };
struct CAM_Basis { MTH_tt_Vector3 a; char pad0[4]; MTH_tt_Vector3 b; char pad1[4]; MTH_tt_Vector3 c; char pad2[0x14]; };   // 0x40 bytes: the original local is a full 4x4 matrix (row 3 unused)

extern void* lbl_8054DD84;                                   // universe
extern "C" CAM_View* fn_800829C0(void* universe, long id);   // view by index
extern "C" void fn_801109FC(OBJ* obj, long, long);
extern "C" void fn_802A2920(CAM_View* view, long);
extern "C" MTH_tt_Vector3* fn_802A2B20(CAM_View* view);      // position
extern "C" MTH_tt_Vector3* fn_802A2B28(CAM_View* view);
extern "C" MTH_tt_Vector3* fn_802A2B2C(CAM_View* view);      // banking (needs a conversion)
extern "C" MTH_tt_Vector3* fn_802A2B34(CAM_View* view);      // sight
extern "C" float fn_802A2B3C(CAM_View* view);                // focal
extern "C" void fn_802A2B44(CAM_View* view, float focal);    // focal (clamped)
extern "C" void fn_8003A7FC(MTH_tt_Vector3* out, MTH_tt_Vector3* in);
extern "C" void fn_800E8A24(long id, MTH_tt_Vector3* in, MTH_tt_Vector3* out);

// script VM stack
extern "C" long fn_8007E2C0();
extern "C" float fn_8007F238();
extern "C" MTH_tt_Vector3* fn_8007E678();
extern "C" OBJ* fn_80090490();
extern "C" void fn_8007F080(MTH_tt_Vector3* v);
extern "C" void fn_8007F298(float f);

inline CAM_View* CAM_ViewGet(long id) { return fn_800829C0(lbl_8054DD84, id); }

void CAM_ViewMatrixSet_C(long id, OBJ* obj) {
    if (((OBJ_*)obj)->flags & 0x08000000) fn_801109FC(obj, 1, 1);
    fn_802A2920(CAM_ViewGet(id), *(long*)obj);
    CAM_ViewGet(id)->flags |= 0x800;
}

extern "C" char* fn_800E87A4(char* pc) {
    OBJ* obj = fn_80090490();
    CAM_ViewMatrixSet_C(fn_8007E2C0(), obj);
    return pc + 4;
}

void CAM_ViewPosGet_C(long id, MTH_tt_Vector3* out) { MTH_M_VecCopy(out, fn_802A2B20(CAM_ViewGet(id))); }

extern "C" char* fn_800E8830(char* pc) {
    MTH_tt_Vector3 v;
    CAM_ViewPosGet_C(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_800E8870(long id, MTH_tt_Vector3* out) { MTH_M_VecCopy(out, fn_802A2B28(CAM_ViewGet(id))); }

extern "C" char* fn_800E88BC(char* pc) {
    MTH_tt_Vector3 v;
    fn_800E8870(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

void CAM_ViewSightGet_C(long id, MTH_tt_Vector3* out) { MTH_M_VecCopy(out, fn_802A2B34(CAM_ViewGet(id))); }

extern "C" char* fn_800E8948(char* pc) {
    MTH_tt_Vector3 v;
    CAM_ViewSightGet_C(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

void CAM_ViewBankingGet_C(long id, MTH_tt_Vector3* out) { fn_8003A7FC(out, fn_802A2B2C(CAM_ViewGet(id))); }

extern "C" char* fn_800E89D0(char* pc) {
    MTH_tt_Vector3 v;
    CAM_ViewBankingGet_C(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

// view-space transform: out = in.x*A + in.y*B + in.z*C, where A = view position, B = view sight, C = banking basis
// NONMATCHING: 98.9% view/basis register swap (r30/r31) only; frame, logic and all asm ops match
extern "C" void fn_800E8A24(long id, MTH_tt_Vector3* in, MTH_tt_Vector3* out) {
    register const MTH_tt_Vector3* _in = in;
    register MTH_tt_Vector3* _out = out;
    CAM_View* view = CAM_ViewGet(id);
    CAM_Basis m;                                  // vectors at 0x0 / 0x10 / 0x20 (16-byte stride)
    MTH_tt_Vector3* s0 = fn_802A2B28(view);
    MTH_M_VecCopy(&m.a, s0);
    MTH_tt_Vector3* s1 = fn_802A2B34(view);
    MTH_M_VecCopy(&m.b, s1);
    MTH_tt_Vector3* s2 = fn_802A2B2C(view);
    fn_8003A7FC(&m.c, s2);
    register const CAM_Basis* _a = &m;
    asm {
        psq_l f4, 0(_in), 0, 0
        psq_l f1, 0(_a), 0, 0
        psq_l f3, 8(_in), 1, 0
        ps_muls0 f0, f1, f4
        psq_l f1, 0x10(_a), 0, 0
        ps_madds1 f2, f1, f4, f0
        psq_l f1, 0x20(_a), 0, 0
        ps_madds0 f0, f1, f3, f2
        psq_st f0, 0(_out), 0, 0
        psq_l f2, 0x8(_a), 1, 0
        psq_l f0, 0x18(_a), 1, 0
        ps_merge00 f1, f2, f0
        psq_l f0, 0x28(_a), 1, 0
        ps_mul f2, f4, f1
        ps_mul f1, f3, f0
        ps_sum0 f0, f2, f0, f2
        ps_add f0, f1, f0
        psq_st f0, 8(_out), 1, 0
    }
}

extern "C" char* fn_800E8AFC(char* pc) {
    MTH_tt_Vector3 out;
    MTH_tt_Vector3* in = fn_8007E678();
    fn_800E8A24(fn_8007E2C0(), in, &out);
    fn_8007F080(&out);
    return pc + 4;
}

void CAM_ViewFocalSet_C(long id, float focal) { fn_802A2B44(CAM_ViewGet(id), focal); }

extern "C" char* fn_800E8B84(char* pc) {
    float focal = fn_8007F238();
    CAM_ViewFocalSet_C(fn_8007E2C0(), focal);
    return pc + 4;
}

float CAM_ViewFocalGet_C(long id) { return fn_802A2B3C(CAM_ViewGet(id)); }

extern "C" char* fn_800E8C04(char* pc) {
    fn_8007F298(CAM_ViewFocalGet_C(fn_8007E2C0()));
    return pc + 4;
}
