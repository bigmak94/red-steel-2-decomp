// Script API: CAM (camera views) _C functions and their script-VM natives.
// A "view" is fetched from the universe (lbl_8054DD84) by index: fn_800829C0(universe, id) = universe + 0x77B4 + id*0xA4.
// The view's camera object answers position / sight / banking / focal through small accessors (fn_802A2Bxx).
#include "LyN/lyn.h"

struct CAM_View { char pad[0x9c]; unsigned long flags; };
struct OBJ_ { char x0[4]; char pad[0x18 - 4]; unsigned long flags; };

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

// fn_800E8A24 (view-space transform with paired-single asm, _savegpr_28): not attempted yet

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
