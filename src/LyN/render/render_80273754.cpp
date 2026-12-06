// Bink texture set-up and swizzle helpers, 0x80273754-0x80274DBC (part of the render TU).
// Bink player texture block (self): +0x00 count, +0x04/+0x08/+0x0c/+0x10 plane sizes, +0x18/+0x24/+0x3c plane gates,
// +0x178 allocation, +0x17c slot size, +0x180..+0x18c swizzle outputs, +0x190/+0x1b0 swizzle texobjs, +0x1d8 lock flag.
// Per entry i: record at +0x30*i (+0x18 flag, +0x1c ptr, +0x20 w, ...), GXTexObj x4 at +0x80*i + {0x78, 0x98, 0xb8, 0xd8}.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct _GXTexObj;

class AFX_S_Buffers {
public:
    void FB_Unlock();
    unsigned char* FB_pu8_Lock(unsigned long size);
};

extern void* lbl_8054E178;               // render root; +0x1AFA8 = AFX_S_Buffers object
extern float lbl_8054F060;               // 0.0f
extern float lbl_8054FFA0;               // sort vector weight (float)

extern "C" void radfree(void* p);
extern "C" void* radmalloc(unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void DCFlushRange(void* p, unsigned long n);
extern "C" void GXInitTexObj(void* obj, void* image, unsigned short w, unsigned short h, int fmt, int s, int t, int mip);
extern "C" void GXInitTexObjLOD(void* obj, int a, int b, int c, int d, int e, float f1, float f2, float f3);
extern "C" void Free_Bink_textures(void* list);

// Frees the Bink texture block: the lock-owned buffer (flag +0x1d8) or the radmalloc block (+0x178).
extern "C" void Free_Bink_textures(void* list) {
    char* self = (char*)list;
    if (FLD(void*, self, 0x178) != 0) {
        if (FLD(unsigned long, self, 0x1d8) != 0) {
            AFX_S_Buffers* afx = *(AFX_S_Buffers**)((char*)lbl_8054E178 + 0x1AFA8);
            afx->FB_Unlock();
            FLD(unsigned long, self, 0x1d8) = 0;
        } else {
            radfree(FLD(void*, self, 0x178));
        }
        FLD(void*, self, 0x178) = 0;
    }
}

// Smallest power of two >= (w / 8) rounded up to a multiple of 4 (0 stays 0).
unsigned int swizz_div(unsigned int w) {
    register unsigned int x = ((w >> 3) + 3) & ~3u;
    if ((x & (x - 1)) == 0) return x;
    register unsigned int n;
    asm {
        cntlzw n, x
    }
    return 1u << (32 - n);
}

// NONMATCHING: 88% register allocation differs (frame and loop bodies follow the asm)
// Builds the swizzled 4-bit-pair index table and copies it into the 32-byte texel blocks at buf; returns the size.
unsigned int make_swizzler(void* buf, _GXTexObj* obj, unsigned int* out1, unsigned int* out2, unsigned int width) {
    unsigned char tbl[0x810];
    unsigned int w = swizz_div(width);
    *out1 = w;
    *out2 = 4;
    unsigned int size = ((w * 8) + 0x7F) & ~0x7Fu;
    unsigned int n = width >> 3;
    unsigned int r9 = 0, r10 = 0;
    for (unsigned int r7 = 0; r7 < 4; r7++) {
        for (unsigned int r8 = 0; r8 < n; r8++) {
            unsigned char b0 = (unsigned char)((r10 - r8) + 0x80);
            unsigned char b1 = (unsigned char)((r9 - r7) + 0x80);
            unsigned char* p = tbl + ((r8 + r7 * w) * 2);
            p[0] = b0;
            p[1] = b1;
            r9 += 1;
            if (r9 == 4) {
                r9 = 0;
                r10 += 1;
            }
        }
    }
    unsigned int r12 = w * 2;
    unsigned int r11 = r12 >> 3;
    unsigned int dst = 0;
    unsigned int blk = 0;
    for (unsigned int k = 0; k < r11; k++) {
        unsigned char* src = tbl + blk;
        for (unsigned int row = 0; row < 4; row++) {
            unsigned long* s = (unsigned long*)(src + row * r12);
            unsigned long* d = (unsigned long*)((char*)buf + dst + row * 8);
            d[0] = s[0];
            d[1] = s[1];
        }
        dst += 0x20;
        blk += 8;
    }
    DCFlushRange(buf, size);
    GXInitTexObj(obj, buf, (unsigned short)width, 4, 3, 1, 1, 0);
    GXInitTexObjLOD(obj, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    return size;
}

extern "C" void fn_802739A8(void* p) {
    memset(p, 0, 0x1dc);
}

// NONMATCHING: 78% register allocation and statement order differ; logic follows the asm
// Allocates and sets up the Bink texture block: per entry four planes (GXTexObj each) in one buffer,
// then two swizzle tables appended after the planes. Returns 1 on success, 0 on failure.
extern "C" long Create_Bink_textures(void* selfp, long flag) {
    char* self = (char*)selfp;
    unsigned long g23 = FLD(unsigned long, self, 0x18) ? FLD(unsigned long, self, 0x04) : 0;
    unsigned long g24 = FLD(unsigned long, self, 0x3c) ? FLD(unsigned long, self, 0x04) : 0;
    unsigned long g31 = FLD(unsigned long, self, 0x24) ? FLD(unsigned long, self, 0x0c) : 0;
    unsigned long w = FLD(unsigned long, self, 0x08);
    unsigned long a1 = (g23 * w + 0x7F) & ~0x7Fu;
    unsigned long c = (g31 * FLD(unsigned long, self, 0x10) + 0x7F) & ~0x7Fu;
    unsigned long r20 = swizz_div(FLD(unsigned int, self, 0x0c)) << 3;
    unsigned long r3v = swizz_div(FLD(unsigned int, self, 0x04)) << 3;
    unsigned long a2 = (g24 * w + 0x7F) & ~0x7Fu;
    unsigned long r23 = g23 | g24;
    if (r23 > 0x400) return 0;
    unsigned long r3s = (r20 + 0x7F) & ~0x7Fu;
    unsigned long r5s = (r3v + 0x7F) & ~0x7Fu;
    unsigned long extra = r5s + r3s;
    unsigned long a12 = a1 + a2;
    unsigned long slot = a12 + 2 * c;
    unsigned long c25 = c + a12;
    unsigned long n = FLD(unsigned long, self, 0x00);
    unsigned long total = extra + n * slot + 0x7F;
    void* buf;
    if (flag != 0) {
        AFX_S_Buffers* afx = *(AFX_S_Buffers**)((char*)lbl_8054E178 + 0x1AFA8);
        buf = afx->FB_pu8_Lock(total);
        if (buf != 0) {
            FLD(unsigned long, self, 0x1d8) = 1;
        } else {
            buf = radmalloc(total);
        }
    } else {
        buf = radmalloc(total);
    }
    if (buf == 0) {
        Free_Bink_textures(self);
        return 0;
    }
    FLD(void*, self, 0x178) = buf;
    char* base = (char*)(((unsigned long)buf + 0x7F) & ~0x7Fu);
    long r26 = 0;
    long r21 = 0;
    long r20o = 0;
    for (; r26 < (long)FLD(unsigned long, self, 0x00); r26++) {
        char* rec = self + r20o;
        if (FLD(unsigned long, rec, 0x18) != 0) {
            FLD(char*, rec, 0x1c) = base;
            FLD(unsigned long, rec, 0x20) = r23;
            GXInitTexObj(self + r21 + 0x78, base, (unsigned short)r23, (unsigned short)FLD(unsigned long, self, 0x08), 1, 0, 0, 0);
            GXInitTexObjLOD(self + r21 + 0x78, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        }
        if (FLD(unsigned long, rec, 0x24) != 0) {
            FLD(char*, rec, 0x28) = base + a12;
            FLD(unsigned long, rec, 0x2c) = g31;
            GXInitTexObj(self + r21 + 0x98, base + a12, (unsigned short)g31, (unsigned short)FLD(unsigned long, self, 0x10), 1, 0, 0, 0);
            GXInitTexObjLOD(self + r21 + 0x98, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        }
        if (FLD(unsigned long, rec, 0x30) != 0) {
            FLD(char*, rec, 0x34) = base + c25;
            FLD(unsigned long, rec, 0x38) = g31;
            GXInitTexObj(self + r21 + 0xb8, base + c25, (unsigned short)g31, (unsigned short)FLD(unsigned long, self, 0x10), 1, 0, 0, 0);
            GXInitTexObjLOD(self + r21 + 0xb8, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        }
        if (FLD(unsigned long, rec, 0x3c) != 0) {
            FLD(char*, rec, 0x40) = base + a1;
            FLD(unsigned long, rec, 0x44) = r23;
            GXInitTexObj(self + r21 + 0xd8, base + a1, (unsigned short)r23, (unsigned short)FLD(unsigned long, self, 0x08), 1, 0, 0, 0);
            GXInitTexObjLOD(self + r21 + 0xd8, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        }
        base += slot;
        r21 += 0x80;
        r20o += 0x30;
    }
    FLD(unsigned long, self, 0x17c) = slot;
    unsigned long sz1 = make_swizzler(base, (_GXTexObj*)(self + 0x190), (unsigned int*)(self + 0x180), (unsigned int*)(self + 0x184), FLD(unsigned int, self, 0x04));
    make_swizzler(base + sz1, (_GXTexObj*)(self + 0x1b0), (unsigned int*)(self + 0x188), (unsigned int*)(self + 0x18c), FLD(unsigned int, self, 0x0c));
    return 1;
}

// Bink pipeline: TEV/indirect stage setup for three stages (four with the flag at +0x40), the colour registers and the
// four indirect texture matrices computed from the Bink block's size fields.
extern "C" void GXLoadTexObj(void* obj, long id);
extern "C" void GXSetIndTexOrder(long coord, long map, long mapOrder);
extern "C" void GXSetTevIndirect(long stage, long ind, long fmt, long bias, long mtx, long wrapS, long wrapT, long addPrev, long utcLod, long alphaSel);
extern "C" void GXSetTevKColorSel(long stage, long sel);
extern "C" void GXSetTevKAlphaSel(long stage, long sel);
extern "C" void GXSetTevColorS10(long reg, void* color);
extern "C" void GXSetTevKColor(long reg, void* color);
extern "C" void GXSetIndTexMtx(long id, const float* m, long scaleExp);
extern "C" void GXSetTexCoordGen2(long coord, long fn, long src, long mtx, long norm, long postMtx);
extern "C" void GXLoadTexMtxImm(void* m, unsigned long id, unsigned long type);
extern "C" void WGL_SetNumChans__FUc(unsigned char n);
extern "C" void WGL_SetNumIndStages__FUc(unsigned char n);
extern "C" void WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(long mode, long src, long dst, long op);
extern "C" void fn_8033C280(long a);
extern "C" void fn_8021814C(long a);
extern "C" void fn_8033FCC0(long a, long b, long c, long d);
extern "C" void fn_8033F820(long a, long b, long c, long d, long e);
extern "C" void fn_8033F860(long a, long b, long c, long d, long e);
extern "C" void fn_8033F8A0(long a, long b, long c, long d, long e, long f);
extern "C" void fn_8033F900(long a, long b, long c, long d, long e, long f);
extern "C" void fn_80231C6C(long a, long b, long c);
extern double lbl_8054F058;
extern void* lbl_8054E1C8;
extern float lbl_80470B60[32];
extern float lbl_8042CA88[6];
extern unsigned long lbl_8054FF70;
extern unsigned long lbl_8054FF74;
extern unsigned long lbl_8054FF78;
extern unsigned long lbl_8054FF7C;
extern unsigned long lbl_8054FF80;
extern unsigned long lbl_8054FF84;

// NONMATCHING: 91% the flag and the slot offsets are reloaded per call as in the target; register allocation and the frame differ
extern "C" void SetRenderStatesForBinkTexture(void* selfp) {
    char* self = (char*)selfp;
    long has5 = FLD(unsigned long, self, 0x40) ? 1 : 0;
    char* tb = (char*)lbl_80470B60;
    GXLoadTexObj(self + (FLD(unsigned long, self, 0x14) << 7) + 0x78, 0);
    GXLoadTexObj(self + 0x190, 1);
    GXLoadTexObj(self + 0x1b0, 2);
    GXLoadTexObj(self + (FLD(unsigned long, self, 0x14) << 7) + 0x98, 3);
    GXLoadTexObj(self + (FLD(unsigned long, self, 0x14) << 7) + 0xb8, 4);
    if (has5) GXLoadTexObj(self + (FLD(unsigned long, self, 0x14) << 7) + 0xd8, 5);
    WGL_SetNumChans__FUc(1);
    FLD(unsigned char, lbl_8054E1C8, 0xa9) = 4;
    fn_8033C280(4);
    fn_8021814C(4);
    WGL_SetNumIndStages__FUc(2);
    GXSetIndTexOrder(0, 1, 1);
    GXSetIndTexOrder(1, 2, 2);
    if (has5) WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 4, 5, 0);
    else WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 1, 0, 0);

    GXSetTevIndirect(0, 1, 0, 7, 1, 0, 0, 0, 0, 0);
    fn_8033FCC0(0, 0, 4, 0xff);
    fn_8033F820(0, 0xf, 8, 0xe, 2);
    fn_8033F8A0(0, 0, 0, 0, 0, 0);
    fn_8033F860(0, 7, 4, 6, 1);
    fn_8033F900(0, 1, 0, 0, 0, 0);
    GXSetTevKColorSel(0, 0xc);
    GXSetTevKAlphaSel(0, 0x1c);
    fn_80231C6C(0, 0, 0);

    GXSetTevIndirect(1, 1, 0, 7, 1, 0, 0, 0, 0, 0);
    fn_8033FCC0(1, 0, 3, 0xff);
    fn_8033F820(1, 0xf, 8, 0xe, 0);
    fn_8033F8A0(1, 0, 0, 0, 0, 0);
    fn_8033F860(1, 7, 4, 6, 0);
    fn_8033F900(1, 1, 0, 0, 0, 0);
    GXSetTevKColorSel(1, 0xd);
    GXSetTevKAlphaSel(1, 0x1d);
    fn_80231C6C(1, 0, 0);

    GXSetTevIndirect(2, 0, 0, 7, 1, 0, 0, 0, 0, 0);
    fn_8033FCC0(2, 3, 0, 0xff);
    fn_8033F820(2, 0xf, 8, 0xe, 0);
    fn_8033F8A0(2, 0, 0, 1, 1, 0);
    fn_8033F860(2, 7, 4, 6, 0);
    fn_8033F900(2, 0, 0, 1, 1, 0);
    GXSetTevKColorSel(2, 0xf);
    GXSetTevKAlphaSel(2, 0x1f);
    fn_80231C6C(2, 0, 0);

    if (has5) {
        GXSetTevIndirect(3, 0, 0, 7, 1, 0, 0, 0, 0, 0);
        fn_8033FCC0(3, 3, 5, 4);
        fn_8033F820(3, 1, 0, 0xe, 0xf);
        fn_8033F8A0(3, 0, 0, 0, 1, 0);
        fn_8033F860(3, 7, 7, 7, 4);
        fn_8033F900(3, 0, 0, 0, 1, 0);
        GXSetTevKColorSel(3, 0xe);
        fn_80231C6C(3, 0, 0);
    } else {
        fn_8033FCC0(3, 0xff, 0xff, 4);
        fn_8033F820(3, 1, 0, 0xe, 0xf);
        fn_8033F8A0(3, 0, 0, 0, 1, 0);
        fn_8033F860(3, 7, 7, 7, 5);
        fn_8033F900(3, 0, 0, 0, 1, 0);
        GXSetTevKColorSel(3, 0xe);
        fn_80231C6C(3, 0, 0);
    }

    unsigned long s1[2] = { lbl_8054FF70, lbl_8054FF74 };
    GXSetTevColorS10(1, s1);
    unsigned long k0 = lbl_8054FF78;
    GXSetTevKColor(0, &k0);
    unsigned long k1 = lbl_8054FF7C;
    GXSetTevKColor(1, &k1);
    unsigned long k2 = lbl_8054FF80;
    GXSetTevKColor(2, &k2);
    unsigned long k3 = lbl_8054FF84;
    GXSetTevKColor(3, &k3);
    GXSetIndTexMtx(1, lbl_8042CA88, 4);

    float A = (float)(FLD(unsigned long, self, 0x04) >> 3);
    float B = (float)FLD(unsigned long, self, 0x08);
    float C = (float)FLD(unsigned long, self, 0x184);
    float D = (float)FLD(unsigned long, self, 0x180);
    float E = (float)(FLD(unsigned long, self, 0x0c) >> 3);
    float F = (float)FLD(unsigned long, self, 0x188);
    float G = (float)FLD(unsigned long, self, 0x10);
    float H = (float)FLD(unsigned long, self, 0x18c);
    *(float*)(tb + 0x20) = A / D;
    *(float*)(tb + 0x34) = -(B / C);
    *(float*)(tb + 0x40) = E / F;
    *(float*)(tb + 0x54) = -(G / H);

    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
    GXSetTexCoordGen2(1, 1, 4, 0x21, 0, 0x7d);
    GXSetTexCoordGen2(2, 1, 4, 0x24, 0, 0x7d);
    GXSetTexCoordGen2(3, 1, 4, 0x27, 0, 0x7d);
    GXLoadTexMtxImm(tb + 0x00, 0x1e, 1);
    GXLoadTexMtxImm(tb + 0x20, 0x21, 1);
    GXLoadTexMtxImm(tb + 0x40, 0x24, 1);
    GXLoadTexMtxImm(tb + 0x00, 0x27, 1);
}

// NONMATCHING: 81% register allocation and frame differ (saved FPRs, the matrix expressions are scheduled differently); logic follows the asm
// Draws one Bink quad: the TEV/indirect setup of SetRenderStatesForBinkTexture with the texture matrices of the
// frame (texture-space scale from the Bink block sizes, offset from the quad corners), then four GX FIFO vertices.
extern "C" void GXClearVtxDesc();
extern "C" void GXBegin(long prim, long vtxFmt, long nVerts);
extern "C" void WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(long attr, long type);
extern "C" void fn_8033C280(long a);
extern float lbl_8054F078;
extern float lbl_8054F0DC;
extern float lbl_8054F060;
extern float lbl_804C1980[8];
extern float lbl_804C19A0[8];
extern float lbl_80470BE0[8];
extern float lbl_80470BC0[8];
extern float lbl_8042CAA0[12];
extern unsigned long lbl_8054FF88;
extern unsigned long lbl_8054FF8C;
extern unsigned long lbl_8054FF90;
extern unsigned long lbl_8054FF94;
extern unsigned long lbl_8054FF98;
void WGL_Position2f32(float x, float y);

extern "C" void Draw_Bink_textures(void* selfp, const float* q, float fx, float fy) {
    char* self = (char*)selfp;
    long has5 = FLD(unsigned long, self, 0x40) ? 1 : 0;
    memset((char*)lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(9, 1);
    WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(0xd, 1);
    WGL_SetVtxDesc__F7_GXAttr11_GXAttrType(0xe, 1);
    GXLoadTexObj(self + (FLD(unsigned long, self, 0x14) << 7) + 0x78, 0);
    GXLoadTexObj(self + 0x190, 1);
    GXLoadTexObj(self + 0x1b0, 2);
    GXLoadTexObj(self + (FLD(unsigned long, self, 0x14) << 7) + 0x98, 3);
    GXLoadTexObj(self + (FLD(unsigned long, self, 0x14) << 7) + 0xb8, 4);
    if (has5) GXLoadTexObj(self + (FLD(unsigned long, self, 0x14) << 7) + 0xd8, 5);
    WGL_SetNumChans__FUc(0);
    FLD(unsigned char, lbl_8054E1C8, 0xa9) = 4;
    fn_8033C280(4);
    fn_8021814C(4);
    WGL_SetNumIndStages__FUc(3);
    GXSetIndTexOrder(0, 1, 1);
    GXSetIndTexOrder(1, 2, 2);
    if (has5) WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 4, 5, 0);
    else WGL_SetBlendMode__F12_GXBlendMode14_GXBlendFactor14_GXBlendFactor10_GXLogicOp(1, 1, 0, 0);

    GXSetTevIndirect(0, 1, 0, 7, 1, 0, 0, 0, 0, 0);
    fn_8033FCC0(0, 0, 4, 0xff);
    fn_8033F820(0, 0xf, 8, 0xe, 2);
    fn_8033F8A0(0, 0, 0, 0, 0, 0);
    fn_8033F860(0, 7, 4, 6, 1);
    fn_8033F900(0, 1, 0, 0, 0, 0);
    GXSetTevKColorSel(0, 0xc);
    GXSetTevKAlphaSel(0, 0x1c);
    fn_80231C6C(0, 0, 0);

    GXSetTevIndirect(1, 1, 0, 7, 1, 0, 0, 0, 0, 0);
    fn_8033FCC0(1, 0, 3, 0xff);
    fn_8033F820(1, 0xf, 8, 0xe, 0);
    fn_8033F8A0(1, 0, 0, 1, 0, 0);
    fn_8033F860(1, 7, 4, 6, 0);
    fn_8033F900(1, 1, 0, 0, 0, 0);
    GXSetTevKColorSel(1, 0xd);
    GXSetTevKAlphaSel(1, 0x1d);
    fn_80231C6C(1, 0, 0);

    GXSetTevIndirect(2, 0, 0, 7, 1, 0, 0, 0, 0, 0);
    fn_8033FCC0(2, 3, 0, 0xff);
    fn_8033F820(2, 0xf, 8, 0xc, 0);
    fn_8033F8A0(2, 0, 0, 0, 1, 0);
    fn_8033F860(2, 4, 7, 7, 0);
    fn_8033F900(2, 0, 0, 0, 1, 0);
    fn_80231C6C(2, 0, 0);

    if (has5) {
        GXSetTevIndirect(3, 0, 0, 7, 1, 0, 0, 0, 0, 0);
        fn_8033FCC0(3, 3, 5, 0xff);
        fn_8033F820(3, 1, 0, 0xe, 0xf);
        fn_8033F8A0(3, 0, 0, 0, 1, 0);
        fn_8033F860(3, 7, 4, 6, 7);
        fn_8033F900(3, 0, 0, 0, 1, 0);
        GXSetTevKColorSel(3, 0xe);
        GXSetTevKAlphaSel(3, 0x1e);
        fn_80231C6C(3, 0, 0);
    } else {
        fn_8033FCC0(3, 0xff, 0xff, 0xff);
        fn_8033F820(3, 1, 0, 0xe, 0xf);
        fn_8033F8A0(3, 0, 0, 0, 1, 0);
        fn_8033F860(3, 7, 6, 6, 7);
        fn_8033F900(3, 0, 0, 0, 1, 0);
        GXSetTevKColorSel(3, 0xe);
        GXSetTevKAlphaSel(3, 0x1e);
        fn_80231C6C(3, 0, 0);
    }

    unsigned long s1[2] = { lbl_8054FF88, lbl_8054FF8C };
    GXSetTevColorS10(1, s1);
    unsigned long k0 = lbl_8054FF90;
    GXSetTevKColor(0, &k0);
    unsigned long k1 = lbl_8054FF94;
    GXSetTevKColor(1, &k1);
    unsigned long k2 = lbl_8054FF98;
    GXSetTevKColor(2, &k2);
    GXSetIndTexMtx(1, lbl_8042CAA0, 4);

    unsigned long S4 = FLD(unsigned long, self, 0x04);
    unsigned long S8 = FLD(unsigned long, self, 0x08);
    unsigned long C = FLD(unsigned long, self, 0x0c);
    unsigned long G = FLD(unsigned long, self, 0x10);
    lbl_804C1980[0] = ((float)(S4 >> 3) / (float)FLD(unsigned long, self, 0x180)) + ((fx - (float)S4) / (float)FLD(unsigned long, self, 0x180));
    lbl_804C1980[5] = (((float)S8 / (float)FLD(unsigned long, self, 0x184)) + ((fy - (float)S8) / (float)FLD(unsigned long, self, 0x184)));
    lbl_804C19A0[0] = (((float)(C >> 3) / (float)FLD(unsigned long, self, 0x188)) + (((fx * lbl_8054F0DC) - (float)C) / (float)FLD(unsigned long, self, 0x188)));
    lbl_804C19A0[5] = (((float)G / (float)FLD(unsigned long, self, 0x18c)) + (((fy * lbl_8054F0DC) - (float)G) / (float)FLD(unsigned long, self, 0x18c)));
    lbl_80470BE0[0] = lbl_8054F078 + (((fx * lbl_8054F0DC) - (float)C) / (float)C);
    lbl_80470BE0[5] = lbl_8054F078 + (((fy * lbl_8054F0DC) - (float)G) / (float)G);
    lbl_80470BC0[0] = lbl_8054F078 + ((fx - (float)S4) / (float)S4);
    lbl_80470BC0[5] = lbl_8054F078 + ((fy - (float)S8) / (float)S8);

    GXLoadTexMtxImm(lbl_80470BE0, 0x1e, 1);
    GXLoadTexMtxImm(lbl_804C1980, 0x21, 1);
    GXLoadTexMtxImm(lbl_804C19A0, 0x24, 1);
    GXLoadTexMtxImm(lbl_80470BC0, 0x27, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1e, 0, 0x7d);
    GXSetTexCoordGen2(1, 1, 4, 0x21, 0, 0x7d);
    GXSetTexCoordGen2(2, 1, 4, 0x24, 0, 0x7d);
    GXSetTexCoordGen2(3, 1, 5, 0x27, 0, 0x7d);

    GXBegin(0x80, 4, 4);
    WGL_Position2f32(q[0], q[1]);
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    WGL_Position2f32(q[0], q[3]);
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = lbl_8054F078;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = lbl_8054F078;
    WGL_Position2f32(q[2], q[3]);
    *(volatile float*)0xCC008000 = lbl_8054F078;
    *(volatile float*)0xCC008000 = lbl_8054F078;
    *(volatile float*)0xCC008000 = lbl_8054F078;
    *(volatile float*)0xCC008000 = lbl_8054F078;
    WGL_Position2f32(q[2], q[1]);
    *(volatile float*)0xCC008000 = lbl_8054F078;
    *(volatile float*)0xCC008000 = lbl_8054F060;
    *(volatile float*)0xCC008000 = lbl_8054F078;
    *(volatile float*)0xCC008000 = lbl_8054F060;
}

// Writes X and Y to the GX FIFO (0xCC008000).
void WGL_Position2f32(float x, float y) {
    *(volatile float*)0xCC008000 = x;
    *(volatile float*)0xCC008000 = y;
}

// Index buffer set: a vertex-format style object with a count, two pool arrays (+0x0c handles, +0x34 values) and +0x2c.
extern char lbl_804A807C[0x480];          // TOO dynpool
extern "C" void* fn_8001CBD8(void* pool, unsigned long size);
extern "C" void fn_800403C4(void* pool, void* p);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_80275D18(void* self, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_80275DD8(void* self, long flag);
extern "C" void fn_80276264(void* self);
extern "C" void fn_80276DE8(void* self, unsigned long idx, unsigned long v);
extern "C" void* fn_802774B4(void* obj, unsigned long a, unsigned long b, unsigned long c, unsigned long d);

struct K3D_VertexFormat;
struct K3D_IndexBufferElementParam { char p0[4]; unsigned short v4; };

class K3D_SortedIndexBufferSet {
public:
    virtual void vf0();                             // +0x08
    virtual void SetElementNb(unsigned long n);     // +0x0c
    K3D_SortedIndexBufferSet(unsigned long n);
    virtual ~K3D_SortedIndexBufferSet();
    void SetIBElementParam(unsigned long idx, K3D_IndexBufferElementParam& p);
    virtual void AddIndexBuffer(unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e);   // +0x14 (after the dtor slot at +0x10)
    void FillIndexBuffer(unsigned long idx, unsigned short* src, unsigned long n);
    void SortIndexBuffers();
    unsigned long m04;                              // +0x04 element count
    void* m08;                                      // +0x08 16-byte entries
    void** m0c;                                     // +0x0c handle array
    char p10[0x1c - 0x10];
    long m1c;                                       // +0x1c (-1 after SetElementNb)
    char p20[0x2c - 0x20];
    void* m2c;                                      // +0x2c
    unsigned long m30;                              // +0x30 count
    unsigned long* m34;                             // +0x34 index values
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// NONMATCHING: 90% the compiler also emits the implicit vptr store at entry; the target has only the store after the base ctor call (no base class modelled); logic identical
extern char __vt__24K3D_SortedIndexBufferSet[];
K3D_SortedIndexBufferSet::K3D_SortedIndexBufferSet(unsigned long n) {
    fn_80275D18(this, 0, 1, 0);
    *(void**)this = __vt__24K3D_SortedIndexBufferSet;
    m2c = 0;
    m30 = 0;
    m34 = 0;
    if (n != 0) SetElementNb(n);
}

K3D_SortedIndexBufferSet::~K3D_SortedIndexBufferSet() {
    fn_800403C4(lbl_804A807C, m34);
    fn_800403C4(lbl_804A807C, m2c);
    fn_80275DD8(this, 0);
}

void K3D_SortedIndexBufferSet::SetIBElementParam(unsigned long idx, K3D_IndexBufferElementParam& p) {
    fn_80276264(this);
    m34[idx] = p.v4;
}

void K3D_SortedIndexBufferSet::SetElementNb(unsigned long n) {
    m04 = n;
    m08 = fn_8001CBD8(lbl_804A807C, n << 4);
    memset_generic(m08, 0, m04 << 4);
    m34 = (unsigned long*)fn_8001CBD8(lbl_804A807C, n << 2);
    m1c = -1;
}

void K3D_SortedIndexBufferSet::AddIndexBuffer(unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e) {
    m30 = b;
    m2c = fn_8001CBD8(lbl_804A807C, b << 1);
    void* obj = fn_8001CBD8(lbl_804A807C, 0x1c);
    if (obj != 0) obj = fn_802774B4(obj, b, c, d, 0);
    m0c[a] = obj;
    fn_80276DE8(this, a, d);
}

void K3D_SortedIndexBufferSet::FillIndexBuffer(unsigned long idx, unsigned short* src, unsigned long n) {
    memcpy(m2c, src, m30 * 2);
    *(unsigned long*)m0c[0] = n;
}

// Sort callback: ascending by the float at the start of each record (1 when a < b, else -1).
int i_TriangleSortCallback(const void* a, const void* b) {
    if (*(const float*)a < *(const float*)b) return 1;
    return -1;
}

// Index buffer sort: a per-entry triangle list is built (centroid + c * sort vector, squared length as key),
// qsorted by key and written into the locked index buffer; entries without the sort flags are copied.
// NONMATCHING: 72% the paired-single transform of the sort vector is written as scalar float math (logic follows the asm); register allocation and the frame differ
struct MTH_tt_TrMatrix { float m[12]; };
extern "C" void MTH_TrMatrixInvert__FP15MTH_tt_TrMatrixPC15MTH_tt_TrMatrix(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float PSVECSquareMag(const MTH_tt_Vector3* v);
extern "C" void* fn_8022AAD8(void* filt, unsigned long i, unsigned short idx, void* vi);
extern "C" void fn_8003DF10(void* base, unsigned long count, unsigned long size, int (*cmp)(const void*, const void*));
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_80040488(void* heap, void* p);

class K3D_IndexBuffer;
struct K3D_VertexBuffer;
class K3D_VertexBufferManager_WII {
public:
    K3D_VertexBuffer* CreateStatic(unsigned long size, unsigned long kind);
    void DestroyStatic(K3D_VertexBuffer* vb);
    unsigned long u_LockIndexBufferShared(unsigned long a, unsigned long b, K3D_IndexBuffer* ib, void** out);
};

struct SIBRec { float key; unsigned short a, b, c; };          // 12-byte sort record
struct SIBEntry { unsigned long w0; unsigned short base; unsigned short count; char p8[8]; };   // 16-byte entry

void K3D_SortedIndexBufferSet::SortIndexBuffers() {
    char* root = (char*)lbl_8054E178;
    void* objA = FLD(void*, root, 0x430);
    void* objB = FLD(void*, root, 0x104);
    unsigned long mask = FLD(unsigned long, objB, 0x14);
    void* filt = FLD(void*, objA, 0xC0);
    void* objC = FLD(void*, objA, 0xB8);
    MTH_tt_TrMatrix inv;
    MTH_tt_Vector3 q;
    MTH_tt_Vector3 spC;
    MTH_tt_Vector3 spA8;
    MTH_TrMatrixInvert__FP15MTH_tt_TrMatrixPC15MTH_tt_TrMatrix(&inv, (const MTH_tt_TrMatrix*)((char*)objA + 0x28));
    float Vx = FLD(float, root, 0x280);
    float Vy = FLD(float, root, 0x284);
    float Vz = FLD(float, root, 0x288);
    const float* M = inv.m;
    q.x = M[0] * Vx + M[4] * Vy + M[8] * Vz;
    q.y = M[1] * Vx + M[5] * Vy + M[9] * Vz;
    q.z = M[2] * Vx + M[6] * Vy + M[10] * Vz;
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&q, &q, &spA8);
    MTH_tt_Vector3* vert = (MTH_tt_Vector3*)FLD(char*, objC, 0x28);
    unsigned short* remap = (unsigned short*)FLD(char*, objC, 0xA0);
    void* sp8 = 0;
    unsigned long spBC = ((K3D_VertexBufferManager_WII*)FLD(void*, root, 0x8E0))->u_LockIndexBufferShared(m30, 2, (K3D_IndexBuffer*)m0c[0], &sp8);
    void* tmpBuf = 0;
    void* rec = 0;
    const float c = lbl_8054FFA0;
    for (unsigned long i = 0; i < m04; i++) {
        SIBEntry* e = (SIBEntry*)((char*)m08 + i * 16);
        if (filt != 0) rec = fn_8022AAD8(filt, i, (unsigned short)e->w0, objA);
        if (rec == 0) continue;
        unsigned long flags = FLD(unsigned long, rec, 0x18) & mask;
        if (flags == 0) continue;
        unsigned long base = m34[i];
        unsigned long spB8 = base + spBC;
        if (flags & 0x1208) {
            unsigned long tris = e->count / 3;
            if (tmpBuf == 0) tmpBuf = fn_80040290(lbl_804A807C, (m30 / 3) * 0xC);
            unsigned long r27 = base * 2;
            SIBRec* w = (SIBRec*)tmpBuf;
            SIBRec* end = (SIBRec*)((char*)tmpBuf + tris * 12);
            unsigned short* src = (unsigned short*)((char*)m2c + r27);
            while (w < end) {
                w->a = src[0];
                w->b = src[1];
                w->c = src[2];
                if (remap != 0) {
                    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&spC, &vert[remap[src[0]]], &vert[remap[src[1]]]);
                    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&spC, &spC, &vert[remap[src[2]]]);
                } else {
                    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&spC, &vert[src[0]], &vert[src[1]]);
                    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&spC, &spC, &vert[src[2]]);
                }
                spC.x = q.x * c + spC.x;
                spC.y = q.y * c + spC.y;
                spC.z = q.z * c + spC.z;
                w->key = PSVECSquareMag(&spC);
                src += 3;
                w = (SIBRec*)((char*)w + 12);
            }
            fn_8003DF10(tmpBuf, tris, 12, i_TriangleSortCallback);
            SIBRec* r = (SIBRec*)tmpBuf;
            unsigned short* dst = (unsigned short*)((char*)sp8 + r27);
            for (unsigned long k = 0; k < tris; k++) {
                dst[0] = r->a;
                dst[1] = r->b;
                dst[2] = r->c;
                dst += 3;
                r++;
            }
        } else {
            memcpy((char*)sp8 + base * 2, (char*)m2c + base * 2, e->count * 2);
        }
        e->base = (unsigned short)spB8;
    }
    if (tmpBuf != 0) fn_80040488(lbl_804A807C, tmpBuf);
}

// ---- K3D_VertexBufferManager_Base (managers of 0x34-byte vertex buffers and 0x1c index buffers) ----
struct K3D_VertexBuffer {
    unsigned long f0;
    unsigned long f4;
    unsigned long f8;
    char pc[4];
    unsigned long f10;
    unsigned long f14;
    char p18[4];
    unsigned long f1c;        // +0x1c flags: top bits select static (0x4000_0000) / shared (0x8000_0000)
    unsigned long f20;
    char p24[4];
    void* f28;
    char p2c[8];
};

extern "C" void fn_80277034(void* mgr, void* vb);
extern "C" void fn_80245AD0(void* mgr, void* vb, void** out, long flag);
extern "C" void fn_80245BF4(void* mgr, void* vb, long flag);

// Base manager constructor: clears the first word.
extern "C" void fn_80275408(void* self) {
    *(unsigned long*)self = 0;
}

// Deleting destructor: frees the object when the flag is positive (short), returns this.
extern "C" void* fn_80275414(void* p, long flag) {
    if (p != 0 && (short)flag > 0) fn_800403C4(lbl_804A807C, p);
    return p;
}

// NONMATCHING: 84% the two tail-call blocks are laid out in the other order
// Frees a vertex buffer: static (0x40000000 kind) through the WII manager, shared (0x80000000 kind) through fn_80277034.
extern "C" void fn_80275464(void* mgr, K3D_VertexBuffer* vb) {
    if (vb == 0) return;
    unsigned long kind = vb->f1c & 0xC0000000u;
    if (kind != 0x40000000) {
        if (kind == 0x80000000) return fn_80277034(mgr, vb);
        return;
    }
    return ((K3D_VertexBufferManager_WII*)mgr)->DestroyStatic(vb);
}


class K3D_VertexBufferManager_Base {
public:
    K3D_VertexBuffer* LoadStaticFromBuffer(unsigned long** pbuf, unsigned long n);
    void* LoadIndexBufferSetFromBuffer(unsigned long** pbuf);
    void BigEndianReorderMeshVertices(K3D_VertexBuffer* vb, K3D_VertexFormat* vf, unsigned long a, unsigned long b, unsigned long c, unsigned long d);
};

extern "C" unsigned long fn_8002CCDC(unsigned long** s, long kind, long a, long b);
extern "C" void fn_8002DA90(void* dst, unsigned long** src, unsigned long count, long kind, long z);
extern "C" short fn_8002CC1C(unsigned long** s, long kind, long a, void* extra = 0);
extern "C" void* __ct__24K3D_SortedIndexBufferSetFUl(void* self, unsigned long n);

// Reads a static vertex buffer record: magic (0xC0DE0001 / 0xC0DE0002 gate the extra words), size, the words, then the data.
K3D_VertexBuffer* K3D_VertexBufferManager_Base::LoadStaticFromBuffer(unsigned long** pbuf, unsigned long n) {
    unsigned long magic = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long size = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long w0 = 0, w4 = 0, w8 = 0, w10 = 0;
    if (magic >= 0xC0DE0001) {
        w0 = fn_8002CCDC(pbuf, 2, 0, 0);
        w4 = fn_8002CCDC(pbuf, 2, 0, 0);
        w10 = fn_8002CCDC(pbuf, 2, 0, 0);
    }
    if (magic >= 0xC0DE0002) {
        w8 = fn_8002CCDC(pbuf, 2, 0, 0);
    }
    K3D_VertexBuffer* vb = ((K3D_VertexBufferManager_WII*)this)->CreateStatic(size, n);
    vb->f0 = w0;
    vb->f4 = w4;
    vb->f8 = w8;
    vb->f10 = w10;
    void* data;
    fn_80245AD0(this, vb, &data, 0);
    fn_8002DA90(data, pbuf, size >> 2, 2, 0);
    fn_80245BF4(this, vb, 0);
    return vb;
}

extern "C" void fn_8002D720(void* dst, unsigned long** src, unsigned long count, long kind, long z);
extern "C" void fn_8002D8E4(void* dst, unsigned long** src, unsigned long count, long kind, long z);
extern "C" void fn_8002D9B8(void* dst, unsigned long** src, unsigned long count, long kind, long z);

// Index buffer set object: vtable slot +0x14 is the setup call (index 3 after the vptr header).
class K3D_IndexBufferSet_V {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void Setup(unsigned long idx, unsigned long a, unsigned long b, unsigned long c, unsigned long d);
};

// Reads an index buffer record from the stream and hands it to the index buffer set (ibs) and its slot idx.
extern "C" void fn_802755F0(void* mgr, void* ibsp, unsigned long idx, unsigned long** pbuf) {
    K3D_IndexBufferSet_V* ibs = (K3D_IndexBufferSet_V*)ibsp;
    unsigned long magic = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long b = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long c = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long d = -1;
    if (magic >= 0xC0DE0001) {
        d = fn_8002CCDC(pbuf, 2, 0, 0);
    }
    unsigned long e = fn_8002CCDC(pbuf, 2, 0, 0);
    ibs->Setup(idx, b, c, d, 0);
    *(unsigned long*)(((void**)*(void***)((char*)ibsp + 0xc))[idx]) = e;
    void* ptr = ((void**)*(void***)((char*)ibsp + 0xc))[idx];
    void* f14 = *(void**)((char*)ptr + 0x14);
    if (c == 1) {
        fn_8002D720(f14, pbuf, b, 2, 0);
        return;
    }
    if (c == 2) {
        fn_8002D8E4(f14, pbuf, b, 2, 0);
        return;
    }
    fn_8002D9B8(f14, pbuf, b, 2, 0);
}

struct IBEntry {                  // 0x10-byte entry of an index buffer set
    unsigned long u0;
    unsigned short u4;
    unsigned short u6;
    unsigned short u8;
    char pa[2];
    void* uC;
};
struct IBPair { unsigned short a; unsigned short b; };

extern "C" void fn_802755F0(void* mgr, void* ibs, unsigned long idx, unsigned long** pbuf);

// NONMATCHING: 93% the 3-argument fn_8002CC1C calls get a zeroed fourth argument register (one prototype for both call forms)
// Reads an index buffer set: a 0x1000-flag record builds a K3D_SortedIndexBufferSet, other records a 0x2C set.
void* K3D_VertexBufferManager_Base::LoadIndexBufferSetFromBuffer(unsigned long** pbuf) {
    unsigned long hdr = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long flags = hdr & 0xFFF;
    if ((hdr & 0xF000) == 0x1000) {
        unsigned long n0 = fn_8002CCDC(pbuf, 2, 0, 0);
        K3D_SortedIndexBufferSet* obj = (K3D_SortedIndexBufferSet*)fn_8001CBD8(lbl_804A807C, 0x38);
        if (obj != 0) obj = (K3D_SortedIndexBufferSet*)__ct__24K3D_SortedIndexBufferSetFUl(obj, n0);
        obj->AddIndexBuffer(0, fn_8002CCDC(pbuf, 2, 0, 0), 2, 0, 0);
        if (flags >= 5) {
            *(unsigned long*)obj->m0c[0] = fn_8002CCDC(pbuf, 2, 0, 0);
        }
        unsigned long i;
        unsigned long off16 = 0;
        unsigned long off4 = 0;
        for (i = 0; i < obj->m04; i++) {
            IBEntry* e = (IBEntry*)((char*)obj->m08 + off16);
            e->u6 = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
            obj->m34[i] = fn_8002CCDC(pbuf, 2, 0, 0);
            e->u4 = (unsigned short)obj->m34[i];
            fn_8002CCDC(pbuf, 2, 0, 0);
            e->u0 = fn_8002CCDC(pbuf, 2, 0, 0);
            if (flags >= 3) {
                e->u8 = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
                e->uC = fn_8001CBD8(lbl_804A807C, e->u8 * 4);
                unsigned long j;
                unsigned long offj = 0;
                for (j = 0; j < (unsigned short)e->u8; j++) {
                    if (flags < 4) {
                        unsigned short va = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
                        ((IBPair*)((char*)e->uC + offj))->a = va;
                        unsigned short vb = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
                        ((IBPair*)((char*)e->uC + offj))->b = vb;
                    } else {
                        unsigned short va = (unsigned short)fn_8002CC1C(pbuf, 2, 0);
                        ((IBPair*)((char*)e->uC + offj))->a = va;
                        unsigned short vb = (unsigned short)fn_8002CC1C(pbuf, 2, 0, e->uC);
                        ((IBPair*)((char*)e->uC + offj))->b = vb;
                    }
                    offj += 4;
                }
            }
            off16 += 0x10;
            off4 += 4;
        }
        unsigned long k;
        unsigned long off2 = 0;
        for (k = 0; k < obj->m30; k++) {
            *(unsigned short*)((char*)obj->m2c + off2) = (unsigned short)fn_8002CC1C(pbuf, 2, 0);
            off2 += 2;
        }
        return obj;
    }
    unsigned long cnt = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long a = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long b = fn_8002CCDC(pbuf, 2, 0, 0);
    void* obj2 = fn_8001CBD8(lbl_804A807C, 0x2C);
    if (obj2 != 0) obj2 = fn_80275D18(obj2, cnt, a, b);
    unsigned long q;
    unsigned long off16b = 0;
    for (q = 0; q < cnt; q++) {
        IBEntry* e = (IBEntry*)((char*)*(void**)((char*)obj2 + 8) + off16b);
        e->u6 = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
        e->u4 = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
        if (flags >= 1) {
            fn_8002CCDC(pbuf, 2, 0, 0);
        }
        unsigned long v3;
        if (flags >= 2) {
            v3 = fn_8002CCDC(pbuf, 2, 0, 0);
        } else {
            v3 = -1;
        }
        e->u0 = v3;
        if (flags >= 3) {
            e->u8 = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
            e->uC = fn_8001CBD8(lbl_804A807C, e->u8 * 4);
            unsigned long j2;
            unsigned long offj2 = 0;
            for (j2 = 0; j2 < (unsigned short)e->u8; j2++) {
                if (flags < 4) {
                    unsigned short va = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
                    ((IBPair*)((char*)e->uC + offj2))->a = va;
                    unsigned short vb = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
                    ((IBPair*)((char*)e->uC + offj2))->b = vb;
                } else {
                    unsigned short va = (unsigned short)fn_8002CC1C(pbuf, 2, 0);
                    ((IBPair*)((char*)e->uC + offj2))->a = va;
                    unsigned short vb = (unsigned short)fn_8002CC1C(pbuf, 2, 0, e->uC);
                    ((IBPair*)((char*)e->uC + offj2))->b = vb;
                }
                offj2 += 4;
            }
        }
        off16b += 0x10;
    }
    unsigned long r;
    for (r = 0; r < a; r++) {
        fn_802755F0(this, obj2, r, pbuf);
    }
    return obj2;
}

typedef void (*VFBigEndianFn)(void* self, void* data, K3D_VertexBuffer* vb, unsigned long a, unsigned long b, unsigned long c, unsigned long d);

// NONMATCHING: 87% the vtable pointer is loaded before the argument moves in the target
// Locks the vertex buffer, reorders its mesh vertices through the vertex format's virtual slot 1, unlocks.
void K3D_VertexBufferManager_Base::BigEndianReorderMeshVertices(K3D_VertexBuffer* vb, K3D_VertexFormat* vf, unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
    void* data;
    fn_80245AD0(this, vb, &data, 0);
    void* vt = *(void**)((char*)vf + 0x10);
    (*(VFBigEndianFn*)((char*)vt + 0xc))(vf, data, vb, a, b, c, d);
    fn_80245BF4(this, vb, 0);
}

// Base manager: default vertex format function (empty; the vertex format's virtual slot 1).
extern "C" void fn_80275CA8(void* self, void* data, K3D_VertexBuffer* vb, unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
}
