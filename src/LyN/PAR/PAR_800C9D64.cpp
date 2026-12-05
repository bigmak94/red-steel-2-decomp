// PAR::ComputeVertexFormat() at 0x800C9D64 (packet D0454).
#include "LyN/lyn.h"

class PAR_subsystem {
public:
    void ComputeVertexFormat();
};

class PAR {
public:
    void ComputeVertexFormat();

    void* vt;                           // +0x00
    char p04[0x1C];
    unsigned long count;                // +0x20
    void** table;                       // +0x24
};

// ---- 0x800C9D64: PAR::ComputeVertexFormat()
void PAR::ComputeVertexFormat() {
    if (this->table != 0) {
        void** p = this->table;
        void** end = p + this->count;
        for (; p < end; p++) {
            if (*p != 0) {
                ((PAR_subsystem*)*p)->ComputeVertexFormat();
            }
        }
    }
}
