// NOX (D0192): destructor (deleting form: frees the object with the K3D heap when the flag is > 0).
#include "LyN/lyn.h"

extern "C" void fn_800403C4(void* heap, void* p);
extern char lbl_804A807C[0x480];

class NOX {
public:
    NOX();
    virtual ~NOX();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    char pad4[6];
    short u0a;                              // 0x0A
};

NOX::~NOX() {
}
