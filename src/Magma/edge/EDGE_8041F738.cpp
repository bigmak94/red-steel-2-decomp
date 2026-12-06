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

// NONMATCHING: 48% stack/register allocation (target keeps only r29-r31 live; the job-state stores are reordered)
// Layout of the SPU job state (fields at the offsets the code writes).
struct EdgeAnimSpuState {
    unsigned long n;      // 0x00
    unsigned long d0;     // 0x04
    unsigned long d1;     // 0x08
    unsigned long d2;     // 0x0c
    unsigned long p;      // 0x10
    unsigned long ri;     // 0x14
    unsigned long d3;     // 0x18
    unsigned long quot;   // 0x1c
    unsigned long t20;    // 0x20
    unsigned long t24;    // 0x24
    unsigned long div;    // 0x28
    unsigned long xr;     // 0x2c
    unsigned long gr;     // 0x30
    unsigned long f3;     // 0x34
    unsigned long c38;    // 0x38
    unsigned long z3c;    // 0x3c
    unsigned long qm1;    // 0x40
};
struct EdgeAnimSpuPair { unsigned long a, b; };

extern "C" void edgeAnimSpuInitialize(EdgeAnimSpuState* s, const EdgeAnimSpuPair* tab, unsigned long n,
                                      unsigned long d, unsigned long e, unsigned long f, unsigned long g,
                                      unsigned long h, unsigned long i) {
    unsigned long xm = ((f + 4) & ~3UL) * 0x30;
    unsigned long ri = (i + 15) & ~15UL;
    unsigned long p = (((h + 15) & ~15UL) + 0x100);
    unsigned long pp = p + ri;
    unsigned long xr = (xm + 15) & ~15UL;
    unsigned long gr = (((g + 4) << 2) & ~15UL) + 15 & ~15UL;
    unsigned long f3 = (f + 3) & ~3UL;
    unsigned long g3 = (g + 3) & ~3UL;
    unsigned long div = xr + gr + ((f3 + g3 + 15) & ~15UL) + 16;
    unsigned long quot = (e - pp - pp - pp) / div;
    unsigned long d1 = d + pp;
    unsigned long d2 = d1 + pp;
    s->d0 = d;
    s->d1 = d1;
    s->d2 = d2;
    s->p = p;
    s->ri = ri;
    s->div = div;
    s->c38 = 16;
    s->xr = xr;
    s->gr = gr;
    s->f3 = f3;
    s->d3 = d2 + pp;
    s->quot = quot;
    s->n = n;
    if (n < 6) {
        s->t20 = tab[n].b;
        s->t24 = tab[n].a / div;
    } else {
        s->t20 = 0;
        s->t24 = 0;
    }
    s->z3c = 0;
    s->qm1 = s->quot - 1;
}
