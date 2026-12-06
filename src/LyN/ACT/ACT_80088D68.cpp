// Actor (MDF) accessor stubs: most return 0 or do nothing, UpdateRenderState forwards to a virtual slot.
#include "LyN/lyn.h"                        // MTH_tt_Vector3, OBJ, K3D_material

struct MTH_tt_Box;
struct MTH_tt_TrMatrix;
struct K3D_GizmosArray;
struct BV_BoundingVolume;

// Local class with the real vtable layout: first virtual at vptr+8, slot index = (offset - 8) / 4.
// UpdateRenderState calls the virtual at offset 0x5C (index 21).
struct MDF {
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();
    virtual void vf5();  virtual void vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void vf21();             // 0x5C: no-arg virtual (same slot EFF::UpdateRenderState calls)
    void UpdateRenderState(unsigned char c);
};

extern "C" long fn_80088D68() { return 0; }
extern "C" long fn_80088D70(MTH_tt_Box*, unsigned long) { return 0; }
extern "C" void fn_80088D78(MTH_tt_Box*) {}
extern "C" void fn_80088D7C(OBJ*, OBJ*) {}
extern "C" void fn_80088D80(unsigned long) {}
extern "C" void fn_80088D84(unsigned long, unsigned long) {}
extern "C" long fn_80088D88(long) { return 0; }
extern "C" void fn_80088D90(long, K3D_material*) {}
extern "C" long fn_80088D94(long) { return 0; }
extern "C" void fn_80088D9C() {}
extern "C" void fn_80088DA0() {}
extern "C" void fn_80088DA4(long, MTH_tt_Vector3*) {}
extern "C" void fn_80088DA8(long, long) {}
extern "C" long fn_80088DAC(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*) { return 0; }
extern "C" long fn_80088DB4(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_TrMatrix*) { return 0; }
extern "C" long fn_80088DBC(MTH_tt_Vector3*, float, MTH_tt_TrMatrix*) { return 0; }
extern "C" long fn_80088DC4(MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_TrMatrix*) { return 0; }
extern "C" void* fn_80088DCC() { return 0; }
extern "C" void fn_80088DD4() {}
extern "C" void fn_80088DD8() {}
extern "C" void fn_80088DDC(unsigned short*, unsigned char) {}
extern "C" long fn_80088DE0(unsigned long, unsigned long) { return 0; }
extern "C" long fn_80088DE8(BV_BoundingVolume*) { return 0; }

// The argument is unused: the tail call leaves r4 untouched.
void MDF::UpdateRenderState(unsigned char) { this->vf21(); }

extern "C" void fn_80088E00(K3D_GizmosArray*) {}
