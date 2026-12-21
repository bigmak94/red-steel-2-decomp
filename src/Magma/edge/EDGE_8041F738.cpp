#include "mgm_mode_edge.h"
#pragma fp_contract off

namespace SIMD {
struct Quaternion { float x, y, z, w; };
}

extern double lbl_8054F068;  // 2^52 + 2^31 (unsigned-to-float magic)
extern float lbl_8054F078;   // 1.0
extern float lbl_8054F0DC;   // 0.5
extern float lbl_8054F1D8;   // 3.0
extern float lbl_8054F418;   // 1/sqrt(2) (component offset)
extern float lbl_8054F420;   // sqrt(2)/32767 (component scale)

// NONMATCHING: 81% register allocation and load/op scheduling of the three component conversions
// Unpacks a rotation quaternion from 6 bytes: three 15-bit components and a 2-bit index of the dropped
// (largest) component, which is recomputed as sqrt(1 - x^2 - y^2 - z^2).
void _edgeAnimDecompressRotation(SIMD::Quaternion* q, const unsigned char* p) {
    unsigned short h = *(const unsigned short*)p;
    unsigned long w = *(const unsigned long*)(p + 2);
    long a1 = h & 0x7FFF;
    long a2 = w >> 17;
    long a3 = (w >> 2) & 0x7FFF;
    long mode = w & 3;
    float c1 = lbl_8054F420 * (float)a1 - lbl_8054F418;
    float c2 = lbl_8054F420 * (float)a2 - lbl_8054F418;
    float c3 = lbl_8054F420 * (float)a3 - lbl_8054F418;
    float x = ((lbl_8054F078 - c1 * c1) - c2 * c2) - c3 * c3;
    // The square root is the engine's inline one (frsqrte + one Newton step), register variables in this order.
    register float wv;
    register float xr = x;
    register float y;
    register float yy;
    register float half = lbl_8054F0DC;
    register float three = lbl_8054F1D8;
    asm {
        frsqrte y, xr
        fmuls yy, y, y
        fmuls y, y, half
        fnmsubs yy, yy, xr, three
        fmuls y, yy, y
        fmuls wv, xr, y
    }
    switch (mode) {
    case 0:
        q->x = wv; q->y = c1; q->z = c2; q->w = c3;
        break;
    case 1:
        q->x = c1; q->y = wv; q->z = c2; q->w = c3;
        break;
    case 2:
        q->x = c1; q->y = c2; q->z = wv; q->w = c3;
        break;
    default:
        q->x = c1; q->y = c2; q->z = c3; q->w = wv;
        break;
    }
}

// Layout of the SPU job state (fields at the offsets the code writes).
struct EdgeAnimSpuState {
    unsigned long n;             // 0x00
    unsigned long d0;            // 0x04
    unsigned long d1;            // 0x08
    unsigned long d2;            // 0x0c
    unsigned long bufferBytes;   // 0x10
    unsigned long extraBytes;    // 0x14
    unsigned long d3;            // 0x18
    unsigned long slotCount;     // 0x1c
    unsigned long t20;           // 0x20
    unsigned long t24;           // 0x24
    unsigned long slotBytes;     // 0x28
    unsigned long matrixBytes;   // 0x2c
    unsigned long scalarBytes;   // 0x30
    unsigned long alignedF;      // 0x34
    unsigned long c38;           // 0x38
    unsigned long z3c;           // 0x3c
    unsigned long lastSlot;      // 0x40
};
struct EdgeAnimSpuPair { unsigned long a, b; };

// NONMATCHING: 80.5% scheduling and register allocation for aligned sizes and buffer addresses.
extern "C" void edgeAnimSpuInitialize(EdgeAnimSpuState* s, const EdgeAnimSpuPair* tab, unsigned long n,
                                      unsigned long base, unsigned long remaining, unsigned long f, unsigned long g,
                                      unsigned long h, unsigned long i) {
    unsigned long bufferBytes = ((h + 15) & ~15UL) + 0x100;
    unsigned long extraBytes = (i + 15) & ~15UL;
    unsigned long stride = bufferBytes + extraBytes;
    unsigned long matrixSize = ((f + 4) & ~3UL) * 0x30;
    unsigned long scalarSize = ((g + 4) << 2) & ~15UL;
    unsigned long matrixBytes = (matrixSize + 15) & ~15UL;
    unsigned long scalarBytes = (scalarSize + 15) & ~15UL;
    unsigned long alignedF = (f + 3) & ~3UL;
    unsigned long alignedG = (g + 3) & ~3UL;
    unsigned long slotBytes = matrixBytes + scalarBytes + ((alignedF + alignedG + 15) & ~15UL) + 16;

    // Reserve three equal buffers before dividing the remaining space into slots.
    s->d0 = base;
    base += stride;
    remaining -= stride;
    s->d1 = base;
    base += stride;
    remaining -= stride;
    s->d2 = base;
    base += stride;
    remaining -= stride;

    unsigned long slotCount = remaining / slotBytes;
    s->bufferBytes = bufferBytes;
    s->extraBytes = extraBytes;
    s->slotBytes = slotBytes;
    s->c38 = 16;
    s->matrixBytes = matrixBytes;
    s->scalarBytes = scalarBytes;
    s->alignedF = alignedF;
    s->d3 = base;
    s->slotCount = slotCount;
    s->n = n;
    if (n < 6) {
        s->t20 = tab[n].b;
        s->t24 = tab[n].a / slotBytes;
    } else {
        s->t20 = 0;
        s->t24 = 0;
    }
    s->z3c = 0;
    s->lastSlot = s->slotCount - 1;
}
