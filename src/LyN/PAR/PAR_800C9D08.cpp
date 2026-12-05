// PAR::UpdateDisplayMatrix() at 0x800C9D08 (packet D0454).
#include "LyN/lyn.h"

class PAR {
public:
    void UpdateDisplayMatrix();

    void* vt;                           // +0x00
    char p04[0x1C];
    unsigned long count;                // +0x20
    void** table;                       // +0x24
};

extern "C" void fn_801A5134(void* element);

// ---- 0x800C9D08: PAR::UpdateDisplayMatrix()
void PAR::UpdateDisplayMatrix() {
    if (this->table != 0) {
        void** p = this->table;
        void** end = p + this->count;
        for (; p < end; p++) {
            if (*p != 0) {
                fn_801A5134(*p);
            }
        }
    }
}
