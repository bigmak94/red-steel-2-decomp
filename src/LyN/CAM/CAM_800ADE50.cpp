#include "LyN/lyn.h"

struct MTH_tt_TrMatrix;
struct BV_BoundingVolume;

class K3D_GraphicInstance {
public:
    virtual void fv0();
    virtual void fv1();
    void SetMatrix(const MTH_tt_TrMatrix& m);
};
class K3D_Scene {
public:
    void RegisterInstanceVisibility(K3D_GraphicInstance* inst, const unsigned short* ids, unsigned short count);
};
struct K3D_Engine_ { char pad[0x10]; K3D_Scene* scene; };
extern K3D_Engine_* lbl_8054E090;
extern MTH_tt_TrMatrix MTH_gt_TrMatrixIdentity;
extern "C" void fn_801109FC(void* obj, long, long);

struct EFF_Desc {
    MTH_tt_TrMatrix* matrix;     // 0x00
    char pad04[0x14];            // 0x04..0x17
    unsigned long flags;         // 0x18
    char pad1c[0x48];            // 0x1C..0x63
    unsigned short ids[8];       // 0x64..0x73
    unsigned char count;         // 0x74
};

class EFF {
public:
    virtual void fv0();  virtual void fv1();  virtual void fv2();  virtual void fv3();  virtual void fv4();
    virtual void fv5();  virtual void fv6();  virtual void fv7();  virtual void fv8();  virtual void fv9();
    virtual void fv10(); virtual void fv11(); virtual void fv12(); virtual void fv13(); virtual void fv14();
    virtual void fv15(); virtual void fv16(); virtual void fv17(); virtual void fv18(); virtual void fv19();
    virtual void fv20(); virtual void fv21();
    void UpdateRenderState(unsigned char);
    void* po_UpdateBVChange(BV_BoundingVolume*);
    void UpdateDisplayMatrix();

    unsigned long flags;         // 0x04
    char pad08[0x10];            // 0x08..0x17
    EFF_Desc* desc;              // 0x18
    char pad1c[0x70 - 0x1c];     // 0x1C..0x6F (0x6C: K3D_GraphicInstance, used by cast)
    void* field70;               // 0x70
    char pad74[0x22c - 0x74];    // 0x74..0x22B
    unsigned short f22c;         // 0x22C
};

void EFF::UpdateRenderState(unsigned char) {
    long show = 0;
    long want = 1;
    unsigned long f = flags;
    if (((f & 0x40) == 0) && ((desc->flags & 0x800) == 0)) want = 0;
    if (want != 0 && (f & 8)) show = 1;
    fv21();
    if (show != 0) {
        lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)((char*)this + 0x6c), desc->ids, (unsigned short)desc->count);
        return;
    }
    lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)((char*)this + 0x6c), 0, 0);
}
