// Engine: ViD::ViewContextOut (view-context switch: sets the basic camera from the view, then K3D state).
#include "LyN/lyn.h"

class K3D_BasicCamera {
public:
    void Set(const K3D_BasicCamera* cam);
};

// The view starts with its camera (passed as a K3D_BasicCamera*); +0xA0 is handed to the K3D state.
struct ViD_tt_View : K3D_BasicCamera { char pad[0xA0]; void* f0A0; };

extern K3D_BasicCamera* lbl_8054E194;                        // basic camera
extern void* lbl_8054E178;                                   // K3D state object
extern "C" void fn_802825A4(void* state, void* value);

class ViD {
public:
    void ViewContextOut(ViD_tt_View* view);
};

void ViD::ViewContextOut(ViD_tt_View* view) {
    lbl_8054E194->Set(view);
    // The target keeps a never-taken self-compare (cmplw r31,r31): the view camera is only re-set from the
    // basic camera when it is not the view itself, which is always false. Kept for the byte match.
    K3D_BasicCamera* cam = view;
    if (cam != view) {
        cam->Set(lbl_8054E194);
    }
    fn_802825A4(lbl_8054E178, view->f0A0);
}
