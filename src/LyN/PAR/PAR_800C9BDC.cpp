// PAR::UpdateRenderState(unsigned char) at 0x800C9BDC (packet D0454).
// PAR layout used here: +0x04 flags word (0x40 = use owner visibility, 0x8 = register with scene), +0x0A u16,
//   +0x18 owner (OBJ: word +0x18 flags with 0x800, +0x64 u16 array, +0x74 byte), +0x20 count, +0x24 subsystem table,
//   +0x88 embedded K3D graphic instance. Global lbl_8054E090 -> (+0x10) K3D scene.
#include "LyN/lyn.h"

class K3D_GraphicInstance;
class K3D_Scene {
public:
    void RegisterInstanceVisibility(K3D_GraphicInstance* inst, const unsigned short* pcus, unsigned short flags);
};

class PAR_subsystem {
public:
    void UpdateRenderState(unsigned long on, unsigned char c);
};

class PAR {
public:
    void UpdateRenderState(unsigned char c);

    void* vt;                           // +0x00
    unsigned long u04;                  // +0x04 flags
    char p08[2];
    unsigned short u0A;                 // +0x0A
    char p0C[0x0C];
    void* owner;                        // +0x18
    char p1C[4];
    unsigned long count;                // +0x20
    void** table;                       // +0x24
};

extern char* lbl_8054E090;              // global pointer: (*lbl + 0x10) = K3D scene

// ---- 0x800C9BDC: PAR::UpdateRenderState(unsigned char)
// NONMATCHING: 97.1% loop iterator/end and 'on' register allocation swapped; visibility test branch polarity; logic verified
void PAR::UpdateRenderState(unsigned char c) {
    unsigned long on = 0;
    unsigned long flags = this->u04;
    long vis = 1;
    if (!(flags & 0x40) && !(*(unsigned long*)((char*)this->owner + 0x18) & 0x800)) {
        vis = 0;
    }
    if (vis && (flags & 0x8)) {
        on = 1;
    }
    if (this->table != 0) {
        void** p = this->table;
        void** end = p + this->count;
        for (; p < end; p++) {
            if (*p != 0) {
                ((PAR_subsystem*)*p)->UpdateRenderState(on, c);
            }
        }
        if (on != 0) {
            char* owner = (char*)this->owner;
            K3D_Scene* scene = *(K3D_Scene**)(lbl_8054E090 + 0x10);
            scene->RegisterInstanceVisibility((K3D_GraphicInstance*)((char*)this + 0x88),
                                              (const unsigned short*)(owner + 0x64),
                                              (unsigned short)(unsigned char)owner[0x74]);
        } else {
            K3D_Scene* scene = *(K3D_Scene**)(lbl_8054E090 + 0x10);
            scene->RegisterInstanceVisibility((K3D_GraphicInstance*)((char*)this + 0x88), 0, 0);
        }
    }
}
