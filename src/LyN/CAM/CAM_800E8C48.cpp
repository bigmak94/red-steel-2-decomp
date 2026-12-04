// Script API: CAM view-matrix/focal and 2D<->3D view-space natives (CAM_800E8C48 .. CAM_800E913C).
// A view is fetched from the universe by index (fn_800829C0). Floats at view+0x8C..0x98, flags at view+0x9C.
#include "LyN/lyn.h"

struct CAM_View { char pad[0x8c]; float fa[4]; unsigned long flags; };

extern void* lbl_8054DD84;                                   // universe
extern "C" CAM_View* fn_800829C0(void* universe, long id);   // view by index
inline CAM_View* CAM_ViewGet(long id) { return fn_800829C0(lbl_8054DD84, id); }

// script VM stack
extern "C" long fn_8007E2C0();
extern "C" float fn_8007F238();
extern "C" MTH_tt_Vector3* fn_8007E678();
extern "C" void fn_8007E434(long v);
extern "C" void fn_8007F080(MTH_tt_Vector3* v);
extern "C" void fn_8007F298(float f);
extern "C" void fn_8008059C(MTH_tt_Vector3* out);

extern "C" float fn_802A2B70(CAM_View* view);
extern "C" void fn_802A2B78(CAM_View* view, float f);
extern "C" void fn_802A2F68(CAM_View* view, MTH_tt_Vector3* out, MTH_tt_Vector3* in, float a, float b, float c, float d);
extern "C" void fn_802A2B94(CAM_View* view, MTH_tt_Vector3* out, MTH_tt_Vector3* in, long flag, float a, float b, float c, float d);

extern "C" char* fn_800E8C48(char* pc) {
    fn_8007F238();
    return pc + 4;
}

extern "C" char* fn_800E8C78(char* pc) {
    float f = fn_8007F238();
    long id = fn_8007E2C0();
    fn_802A2B78(CAM_ViewGet(id), f);
    return pc + 4;
}

extern "C" char* fn_800E8CCC(char* pc) {
    long id = fn_8007E2C0();
    fn_8007F298(fn_802A2B70(CAM_ViewGet(id)));
    return pc + 4;
}

extern "C" void fn_800E8D10(long id, float a, float b, float c, float d) {
    CAM_ViewGet(id)->fa[0] = a;
    CAM_ViewGet(id)->fa[1] = b;
    CAM_ViewGet(id)->fa[2] = c;
    CAM_ViewGet(id)->fa[3] = d;
}

extern "C" char* fn_800E8D98(char* pc) {
    float d, c, b, a;
    a = fn_8007F238();
    b = fn_8007F238();
    c = fn_8007F238();
    d = fn_8007F238();
    long id = fn_8007E2C0();
    fn_800E8D10(id, d, c, b, a);
    return pc + 4;
}

// fn_800E8E0C is defined after its caller fn_800E8E70: the target calls it (bl), and defined first it would be inlined.
extern "C" void fn_800E8E0C(long id, unsigned long set, unsigned long clear);

extern "C" char* fn_800E8E70(char* pc) {
    long id, set, clear;
    clear = fn_8007E2C0();
    set = fn_8007E2C0();
    id = fn_8007E2C0();
    fn_800E8E0C(id, set, clear);
    return pc + 4;
}

// NONMATCHING: 93% target keeps the flag load before the nor of ~clear (andc here); logic verified
// flags = (flags & ~clear) | set
extern "C" void fn_800E8E0C(long id, unsigned long set, unsigned long clear) {
    CAM_View* view = CAM_ViewGet(id);
    view->flags = view->flags & ~clear;
    CAM_ViewGet(id)->flags |= set;
}

extern "C" char* fn_800E8EBC(char* pc) {
    long id = fn_8007E2C0();
    fn_8007E434(CAM_ViewGet(id)->flags);
    return pc + 4;
}

extern "C" char* fn_800E8F00(char* pc) {
    long id = fn_8007E2C0();
    fn_8007E434(CAM_ViewGet(id)->flags);
    return pc + 4;
}

void CAM_View2Dto3D_C(long id, MTH_tt_Vector3* in, MTH_tt_Vector3* out) {
    CAM_View* view = CAM_ViewGet(id);
    if (*(long*)((char*)lbl_8054DD84 + 0x85E4) != 0)
        fn_802A2F68(view, out, in, view->fa[0], view->fa[1], view->fa[2], view->fa[3]);
}

extern "C" char* fn_800E8FB8(char* pc) {
    MTH_tt_Vector3 in;
    MTH_tt_Vector3 out;
    fn_8008059C(&in);
    long id = fn_8007E2C0();
    CAM_View2Dto3D_C(id, &in, &out);
    fn_8007F080(&out);
    return pc + 4;
}

extern "C" void fn_800E9004(long id, MTH_tt_Vector3* in, MTH_tt_Vector3* out) {
    CAM_View* view = CAM_ViewGet(id);
    if (*(long*)((char*)lbl_8054DD84 + 0x85E4) != 0)
        fn_802A2F68(view, out, in, view->fa[0], view->fa[1], view->fa[2], view->fa[3]);
}

extern "C" char* fn_800E9078(char* pc) {
    MTH_tt_Vector3 in;
    MTH_tt_Vector3 out;
    fn_8008059C(&in);
    long id = fn_8007E2C0();
    fn_800E9004(id, &in, &out);
    fn_8007F080(&out);
    return pc + 4;
}

void CAM_View3Dto2D_C(long id, MTH_tt_Vector3* in, MTH_tt_Vector3* out) {
    CAM_View* view = CAM_ViewGet(id);
    if (*(long*)((char*)lbl_8054DD84 + 0x85E4) != 0)
        fn_802A2B94(view, out, in, 1, view->fa[0], view->fa[1], view->fa[2], view->fa[3]);
}

extern "C" char* fn_800E913C(char* pc) {
    MTH_tt_Vector3* in = fn_8007E678();
    long id = fn_8007E2C0();
    MTH_tt_Vector3 out;
    CAM_View3Dto2D_C(id, in, &out);
    fn_8007F080(&out);
    return pc + 4;
}
