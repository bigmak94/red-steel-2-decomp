// Engine: ViD::ViewContextOut (view-context switch: sets the basic camera from the view, then K3D state).
#include "LyN/lyn.h"

struct ViD_tt_View { char pad[0xA0]; void* f0A0; };

class K3D_BasicCamera {
public:
    void Set(const K3D_BasicCamera* cam);
};

extern K3D_BasicCamera* lbl_8054E194;                        // basic camera
extern void* lbl_8054E178;                                   // K3D state object
extern "C" void fn_802825A4(void* state, void* value);

class ViD {
public:
    void ViewContextOut(ViD_tt_View* view);
};

// NONMATCHING: 75% the target keeps a dead "view != view" branch (cmplw r31,r31 / beq); the compiler folds it away
void ViD::ViewContextOut(ViD_tt_View* view) {
    lbl_8054E194->Set((const K3D_BasicCamera*)view);
    if (view != view) {
        ((K3D_BasicCamera*)view)->Set(lbl_8054E194);
    }
    fn_802825A4(lbl_8054E178, view->f0A0);
}
