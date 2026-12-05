// GRID (grid object) accessors and the lazy grid-pop natives, engine 0x80171EBC-0x801720B0 (packet D0429).
// lbl_8054DDF0 is the grid context. Its word at +0x2380C is either a resolved GRI* or a packed lazy request
// (bit 0 set: hi16 >> 1 = kind, lo16 >> 1 = index, resolved through fn_80076DE4 on the universe). The next
// slot at +0x23810 is moved into +0x2380C after each pop.
#include "LyN/lyn.h"

struct GRI {
    char pad00[0x34];
    unsigned short width;        // 0x34 (lhz)
    unsigned short length;       // 0x36 (lhz)
    char pad38[0x54 - 0x38];
    MTH_tt_Vector3* startPos;    // 0x54
    char pad58[0x60 - 0x58];
    unsigned char widthCells;    // 0x60 (lbz)
    unsigned char lengthCells;   // 0x61 (lbz)
};

extern char* lbl_8054DD84;                                     // universe
extern char* lbl_8054DDF0;                                     // grid context
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);  // ViD::po_ModifierGetByType in R4
extern "C" void fn_8007E434(long);                             // push long
extern "C" void fn_8007F080(MTH_tt_Vector3*);                  // push vector

// ---- 0x80171EBC: GRI start position (copied out of the grid)
void GRID_StartPosGet_C(GRI* g, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, g->startPos);
}

// Resolves the pending lazy request in the context slot if any, then pops the slot into cur.
#define GRI_POP_CURRENT(cur)                                                                              \
    {                                                                                                     \
        char* s_ = lbl_8054DDF0 + 0x20000;                                                                \
        unsigned long v_ = *(unsigned long*)(s_ + 0x380C);                                                \
        if (v_ & 1) {                                                                                     \
            if (v_ & 0x10000) {                                                                           \
                *(void**)(lbl_8054DDF0 + 0x2380C) = (void*)fn_80076DE4(lbl_8054DD84,                      \
                    *(char**)(lbl_8054DD84 + 0xC) + 0x18, (v_ & 0xFFFF0000) >> 17,                        \
                    (unsigned short)((v_ & 0xFFFF) >> 1));                                                \
            } else {                                                                                      \
                *(void**)(lbl_8054DDF0 + 0x2380C) = (void*)fn_80076DE4(lbl_8054DD84,                      \
                    *(char**)(s_ + 0x3804) + 0x2C, (v_ & 0xFFFF0000) >> 17,                               \
                    (unsigned short)((v_ & 0xFFFF) >> 1));                                                \
            }                                                                                             \
        }                                                                                                 \
        cur = (GRI*)*(void**)(lbl_8054DDF0 + 0x2380C);                                                    \
        *(void**)(lbl_8054DDF0 + 0x2380C) = *(void**)(lbl_8054DDF0 + 0x23810);                            \
    }

// ---- 0x80171ED4: native, pops a grid and pushes its start position
extern "C" char* fn_80171ED4(char* self) {
    GRI* cur;
    GRI_POP_CURRENT(cur);
    MTH_tt_Vector3 v;
    GRID_StartPosGet_C(cur, &v);
    fn_8007F080(&v);
    return self + 4;
}

// ---- 0x80171FAC: GRI width in cells (width * cells per unit)
long GRID_WidthGet_C(GRI* g) {
    return g->width * g->widthCells;
}

// ---- 0x80171FBC: native, pops a grid and pushes its width
extern "C" char* fn_80171FBC(char* self) {
    GRI* cur;
    GRI_POP_CURRENT(cur);
    fn_8007E434(GRID_WidthGet_C(cur));
    return self + 4;
}

// ---- 0x80172094: GRI length in cells
long GRID_LengthGet_C(GRI* g) {
    return g->length * g->lengthCells;
}

// ---- 0x801720A4: native, pops a grid and pushes its length
extern "C" char* fn_801720A4(char* self) {
    GRI* cur;
    GRI_POP_CURRENT(cur);
    fn_8007E434(GRID_LengthGet_C(cur));
    return self + 4;
}
