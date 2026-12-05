// PAR::po_UpdateBVChange(BV_BoundingVolume*) at 0x800C9CD4 (packet D0454).
// Forwards to a virtual slot (index 1, vtable offset 0xC) of the embedded object at PAR+0x88; returns 0.
#include "LyN/lyn.h"

class BV_BoundingVolume;

class PAR_BVInst {
public:
    virtual void f0();
    virtual long f1(BV_BoundingVolume* bv);
};

class PAR {
public:
    long po_UpdateBVChange(BV_BoundingVolume* bv);
};

// ---- 0x800C9CD4: PAR::po_UpdateBVChange(BV_BoundingVolume*)
long PAR::po_UpdateBVChange(BV_BoundingVolume* bv) {
    ((PAR_BVInst*)((char*)this + 0x88))->f1(bv);
    return 0;
}
