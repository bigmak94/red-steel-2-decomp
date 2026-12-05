// NOX (D0192): constructor. Calls the base constructor fn_80120F20, stores the NOX vtable lbl_8044B730 and sets +0x0A to 0x19.
// The vtable is stored by hand (lbl_8044B730 is the NOX vtable in main.dol); the class is not polymorphic here so the
// compiler does not add its own vptr store at the top of the constructor.
#include "LyN/lyn.h"

extern "C" void fn_80120F20(void* self);
extern char lbl_8044B730[0xF8];

class NOX {
public:
    NOX();
    char pad0[4];                           // 0x00 vptr (stored by hand)
    char pad4[6];
    short u0a;                              // 0x0A
};

NOX::NOX() {
    fn_80120F20(this);
    *(void**)this = lbl_8044B730;
    u0a = 0x19;
}
