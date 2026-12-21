// K3D_material_WiiBrush 2-layer helpers: layer view setup, texture buffer copies (GX copy path and the
// memcpy path), the 2D transform setup of a span primitive, and the WiiMultiTex record reinit / cache flags.
// Also the span drawers (DrawerR2L::DrawTriangleFlat and Drawer::DoDrawTriangleFlat), 0x80223EBC-0x80224B34 (packet D0149).
// Brush layout (K3D_material_WiiBrush, the object the 0x80223EBC-0x80224644 functions take):
//   +0x20 BrushSub* (texture at +0x48), +0x34 texel buffer array, +0x38 buffer count, +0x44 position holder,
//   +0x5C K3D_Layer (views v00 at +0x5C, v14 at +0x70, v28 at +0x84 (flag +0x98), tint at +0xA0, pointer at +0xB8),
//   +0xEC / +0x12C 4x4 matrices, +0x178 uv holder, +0x17C..+0x190 floats.
#include "LyN/lyn.h"

extern float lbl_8054F060;                   // 0.0f
extern float lbl_8054F078;                   // 1.0f
extern float lbl_8054F1B0;
extern float lbl_8054F368;
extern double lbl_8054F058;                  // 2^52 (u32 -> float conversion magic)
extern char lbl_804A807C[0x480];             // K3D heap manager
extern void* lbl_8054E178;                   // K3D renderer root

extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);
extern "C" void* fn_800401B0(void* heap, unsigned long count, unsigned long align, unsigned long zero);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_802966F8(void* root);
extern "C" void fn_8022C5A0(void* s);
extern "C" void fn_80223A54(void* self, float* a, void* s, unsigned short* w, unsigned short* h);
extern "C" void fn_802242CC(void* self, float* out, void* src);
extern "C" void fn_802241EC(void* self, MTH_tt_Matrix44* a, MTH_tt_Matrix44* b, float* m3, MTH_tt_Vector3** pts);
extern "C" void fn_8022406C(void* self, const MTH_tt_Matrix44* src, const MTH_tt_Matrix44* b, MTH_tt_Matrix44* out);
extern "C" void fn_802244C4(void* self);
extern "C" void fn_8021F5F0(void* view, void* tex);
extern "C" int fn_8021DE18(void* self);
extern "C" void fn_8021DEB0(void* self, void* p);
extern "C" void fn_8021E8E4(void* self);
extern "C" void fn_802206C8(void* a, void* b);
extern "C" bool fn_8021F620(void* view, void* root, unsigned long flag);
extern "C" bool fn_8021FA40(void* view, void* root, unsigned long flag);
extern "C" void fn_8021F6BC(void* view, void* root);
extern "C" void fn_8021FB6C(void* view, void* root);
extern "C" void GXInitTexObj(void* obj, void* data, unsigned short w, unsigned short h, unsigned char fmt,
                             unsigned char wrapS, unsigned char wrapT, unsigned char mipmap);
extern "C" void GXSetCopyFilter(unsigned char a, void* pattern, unsigned char vf, void* sample);
extern "C" void GXSetTexCopyDst(unsigned short w, unsigned short h, unsigned char fmt, unsigned char mipmap);
extern "C" void GXSetTexCopySrc(unsigned short left, unsigned short top, unsigned short w, unsigned short h);
extern "C" void GXCopyTex(void* dest, unsigned char clear);
extern "C" void GXPixModeSync();
extern "C" void GXInvalidateTexAll();
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
void WGL_SetDither(unsigned char on);
void MTH_Matrix44RealMul(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
void MTH_Matrix44Invert33(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* s);
void MTH_Matrix44Mul33(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);

// K3D renderer root (lbl_8054E178): the first virtual sits at vtable offset 0x08, so 25 fillers reach 0x6C.
class K3D_Root {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void* vf6c(void* tex, void* out, unsigned long flag);
    virtual void vf70(void* tex);
};

class K3D_texture {
public:
    unsigned long u32_GetMemNeeded(unsigned long size, unsigned long count);
    unsigned long u32_GetMemNeededMipMapLevel(unsigned long size, unsigned long count);
    char p00[0x08];
    unsigned short w08;                      // +0x08
    unsigned short h0A;                      // +0x0A
    char p0C[0x24 - 0x0C];
    unsigned short h24;                      // +0x24
};

struct K3D_View {                            // 0x14 bytes
    K3D_texture* tex;                        // +0x00
    void* data;                              // +0x04
    long f08;                                // +0x08
    unsigned short blocks;                   // +0x0C
    unsigned short w1;                       // +0x0E (width - 1)
    unsigned short h1;                       // +0x10 (height - 1)
};

struct K3D_ViewF {                           // 0x18 bytes: view plus a flag word at +0x14
    K3D_View v;
    unsigned long flag14;
};

struct K3D_Layer {                           // 0x60 bytes
    K3D_View v00;                            // +0x00
    K3D_View v14;                            // +0x14
    K3D_ViewF v28;                           // +0x28 (flag at +0x3C)
    char p40[4];
    float tint[3];                           // +0x44 colour scale (brush +0xA0)
    char p50[4];
    void* bits54;                            // +0x54
    void* data58;                            // +0x58
    void* p5C;                               // +0x5C (zero = no GX path)
};

struct BSub_ {                               // brush sub-object
    char p00[0x48];
    K3D_texture* tex48;                      // +0x48
};

struct PosHolder_ {
    char p00[0x28];
    MTH_tt_Vector3* pos28;                   // +0x28 vertex positions
};

struct UVHolder_ {
    char p00[4];
    unsigned char* uv4;                      // +0x04 uv pairs (8 bytes each)
};

struct WB_ {                                 // K3D_material_WiiBrush (fields used here)
    char p00[0x20];
    BSub_* sub20;                            // +0x20
    char p24[0x10];
    void** bufs;                             // +0x34
    unsigned long nbufs;                     // +0x38
    char p3C[0x8];
    PosHolder_* p44;                         // +0x44
    char p48[0x14];
    K3D_Layer layer;                         // +0x5C
    char pBC[0xEC - 0xBC];
    MTH_tt_Matrix44 mEC;                     // +0xEC
    MTH_tt_Matrix44 m12C;                    // +0x12C
    char p16C[0x178 - 0x16C];
    UVHolder_* p178;                         // +0x178
    float f17C, f180, f184, f188, f18C, f190;
};

struct Src28_ {                              // source record of fn_80223EBC / fn_80223FB8
    char p00[6];
    unsigned char b6, b7, b8;
    char p09[0x28 - 0x09];
    unsigned char b28;
    char p29[3];
    unsigned long w2C[0x20];
};

struct SB_ {                                 // local record (0x3C bytes, built by fn_8022C5A0): count at +7, words from +8
    unsigned long w00;                       // +0x00 (1)
    unsigned char b4, b5, b6;
    unsigned char cnt;                       // +0x07
    unsigned long arr[8];                    // +0x08
    unsigned long w28, w2C, w30;
    float f34, f38;
};

struct Prim_ {                               // span primitive: vertex index triples at +0x34, 2D out at +0x38
    char p00[0x34];
    unsigned short* idx34;
    float out38[6];
};

// 0x80223EBC: copy the primitive's word list into a record, derive the tint from the three bytes at +6..+8.
// NONMATCHING: 98.5% register allocation of the tint conversions (logic verified; temp/zero registers r3-r6 permuted)
extern "C" void fn_80223EBC(WB_* self, Src28_* src) {
    SB_ s;
    fn_8022C5A0(&s);
    s.cnt = src->b28;
    for (unsigned char i = 0; i < src->b28; i++) {
        s.arr[i] = src->w2C[i];
    }
    fn_80223A54(self, &self->f17C, &s, &self->layer.v14.w1, &self->layer.v14.h1);
    float k = lbl_8054F368;
    float t2, t1, t0;
    t0 = (float)src->b6 * k;
    t1 = (float)src->b7 * k;
    t2 = (float)src->b8 * k;
    s.cnt = 0;
    self->layer.tint[0] = t0;
    self->layer.tint[1] = t1;
    self->layer.tint[2] = t2;
}

// 0x80223FB8: 2D affine matrix from the brush floats, multiplied by m, then the vertex setup of p.
extern "C" void fn_80223FB8(WB_* self, Prim_* p, void* unused, MTH_tt_Matrix44* m) {
    MTH_tt_Matrix44 t;
    t.m[0][0] = self->f17C;
    t.m[0][1] = self->f188;
    t.m[0][2] = 0.0f;
    t.m[1][0] = self->f180;
    t.m[1][1] = self->f18C;
    t.m[1][2] = 0.0f;
    t.m[2][0] = self->f184;
    t.m[2][1] = self->f190;
    t.m[2][2] = 1.0f;
    t.m[0][3] = 0.0f;
    t.m[1][3] = 0.0f;
    t.m[2][3] = 0.0f;
    t.m[3][0] = 0.0f;
    t.m[3][1] = 0.0f;
    t.m[3][2] = 0.0f;
    t.m[3][3] = 1.0f;
    MTH_Matrix44RealMul(&self->mEC, m, &t);
    fn_802242CC(self, p->out38, p);
}

// 0x8022406C: out = transpose-style product of the inverse 3x3 of src with b (row/column order as in the target).
extern "C" void fn_8022406C(void* self, const MTH_tt_Matrix44* src, const MTH_tt_Matrix44* b, MTH_tt_Matrix44* out) {
    MTH_tt_Matrix44 T;
    MTH_Matrix44Invert33(&T, src);
    out->m[0][0] = T.m[0][0] * b->m[0][0] + T.m[1][0] * b->m[0][1] + T.m[2][0] * b->m[0][2];
    out->m[1][0] = T.m[0][1] * b->m[0][0] + T.m[1][1] * b->m[0][1] + T.m[2][1] * b->m[0][2];
    out->m[2][0] = T.m[0][2] * b->m[0][0] + T.m[1][2] * b->m[0][1] + T.m[2][2] * b->m[0][2];
    out->m[0][3] = 0.0f;
    out->m[3][0] = 0.0f;
    out->m[0][1] = T.m[0][0] * b->m[1][0] + T.m[1][0] * b->m[1][1] + T.m[2][0] * b->m[1][2];
    out->m[1][1] = T.m[0][1] * b->m[1][0] + T.m[1][1] * b->m[1][1] + T.m[2][1] * b->m[1][2];
    out->m[2][1] = T.m[0][2] * b->m[1][0] + T.m[1][2] * b->m[1][1] + T.m[2][2] * b->m[1][2];
    out->m[1][3] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[0][2] = T.m[0][0] * b->m[2][0] + T.m[1][0] * b->m[2][1] + T.m[2][0] * b->m[2][2];
    out->m[1][2] = T.m[0][1] * b->m[2][0] + T.m[1][1] * b->m[2][1] + T.m[2][1] * b->m[2][2];
    out->m[2][2] = T.m[0][2] * b->m[2][0] + T.m[1][2] * b->m[2][1] + T.m[2][2] * b->m[2][2];
    out->m[2][3] = 0.0f;
    out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
}

// 0x802241EC: a = transposed 3x3 m (4x4 with a unit corner), b = the three vertices as rows (x, y, 1).
extern "C" void fn_802241EC(void* self, MTH_tt_Matrix44* a, MTH_tt_Matrix44* b, float* m, MTH_tt_Vector3** pts) {
    a->m[0][0] = m[0];
    a->m[1][0] = m[1];
    a->m[2][0] = m[2];
    a->m[0][1] = m[3];
    a->m[1][1] = m[4];
    a->m[2][1] = m[5];
    a->m[0][2] = m[6];
    a->m[1][2] = m[7];
    a->m[2][2] = m[8];
    a->m[0][3] = 0.0f;
    a->m[1][3] = 0.0f;
    a->m[2][3] = 0.0f;
    a->m[3][0] = 0.0f;
    a->m[3][1] = 0.0f;
    a->m[3][2] = 0.0f;
    a->m[3][3] = 1.0f;
    b->m[0][0] = pts[0]->x;
    b->m[0][1] = pts[1]->x;
    b->m[0][2] = pts[2]->x;
    b->m[1][0] = pts[0]->y;
    b->m[1][1] = pts[1]->y;
    b->m[1][2] = pts[2]->y;
    b->m[2][0] = 1.0f;
    b->m[2][1] = 1.0f;
    b->m[2][2] = 1.0f;
    b->m[0][3] = 0.0f;
    b->m[1][3] = 0.0f;
    b->m[2][3] = 0.0f;
    b->m[3][0] = 0.0f;
    b->m[3][1] = 0.0f;
    b->m[3][2] = 0.0f;
    b->m[3][3] = 1.0f;
}

// 0x802242CC: fetch the three vertices (index triple at +0x34) and their uv pairs, build the 2D transform and
// write the six resulting floats to out.
extern "C" void fn_802242CC(void* selfp, float* out, void* srcp) {
    WB_* self = (WB_*)selfp;
    Prim_* src = (Prim_*)srcp;
    MTH_tt_Matrix44 t138;
    MTH_tt_Matrix44 tf8;
    MTH_tt_Matrix44 tb8;
    MTH_tt_Matrix44 b;
    MTH_tt_Matrix44 a;
    MTH_tt_Vector3 t14[3];
    unsigned char* uvp[3];
    for (unsigned char i = 0; i < 3; i++) {
        unsigned long off = i * 2;
        unsigned short pos = *(unsigned short*)((char*)src->idx34 + off);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&t14[i], &self->p44->pos28[pos]);
        unsigned short uv = *(unsigned short*)((char*)src->idx34 + off + 6);
        uvp[i] = self->p178->uv4 + uv * 8;
    }
    fn_802241EC(self, &a, &b, (float*)t14, (MTH_tt_Vector3**)uvp);
    fn_8022406C(self, &b, &a, &t138);
    MTH_Matrix44Mul33(&tb8, &self->m12C, &t138);
    MTH_Matrix44Mul33(&tf8, &tb8, &self->mEC);
    tf8.m[2][0] += self->mEC.m[3][0];
    tf8.m[2][1] += self->mEC.m[3][1];
    tf8.m[2][2] += self->mEC.m[3][2];
    out[0] = tf8.m[0][0];
    out[1] = tf8.m[1][0];
    out[2] = tf8.m[2][0];
    out[3] = tf8.m[0][1];
    out[4] = tf8.m[1][1];
    out[5] = tf8.m[2][1];
}

// 0x8022441C: free the old buffers and allocate one zeroed texel buffer per level of the brush texture.
extern "C" void fn_8022441C(WB_* self, unsigned long n) {
    if (self->nbufs != 0) {
        fn_802244C4(self);
    }
    self->nbufs = n;
    self->bufs = (void**)fn_800400DC(lbl_804A807C, n * 4, 1);
    for (unsigned long i = 0; i < self->nbufs; i++) {
        K3D_texture* t = self->sub20->tex48;
        unsigned long size = (unsigned long)(t->w08 * t->h0A) * 4;
        self->bufs[i] = fn_800401B0(lbl_804A807C, size, 0x20, 1);
    }
}

// 0x802244C4: free the buffers and the buffer array.
extern "C" void fn_802244C4(void* selfp) {
    WB_* self = (WB_*)selfp;
    for (unsigned long i = 0; i < self->nbufs; i++) {
        fn_800403C4(lbl_804A807C, self->bufs[i]);
    }
    self->nbufs = 0;
    fn_800403C4(lbl_804A807C, self->bufs);
}

// 0x80224538: upload buffer idx to the brush texture (GX texture object when p5C is set, else copy into the view).
extern "C" void fn_80224538(WB_* self, unsigned long idx) {
    K3D_texture* tex = self->sub20->tex48;
    if (tex != 0) {
        fn_8021F5F0(&self->layer.v00, tex);
        fn_8021DE18(self);
        if (self->layer.p5C != 0) {
            char obj[0x20];
            GXInitTexObj(obj, self->bufs[idx], tex->w08, tex->h0A, 6, 0, 0, 0);
            fn_8021DEB0(self, obj);
            fn_8021E8E4(self);
        } else {
            void* t = ((K3D_Root*)lbl_8054E178)->vf6c(tex, 0, 0);
            if (t != 0) {
                unsigned long n = tex->u32_GetMemNeeded(tex->h24, 1);
                memcpy(t, self->bufs[idx], n);
                ((K3D_Root*)lbl_8054E178)->vf70(tex);
            }
        }
    }
}

// 0x80224644: the reverse of fn_80224538: copy the view into buffer idx (GX copy when p5C is set, else memcpy).
extern "C" void fn_80224644(WB_* self, unsigned long idx) {
    K3D_texture* tex = self->sub20->tex48;
    if (tex != 0) {
        fn_8021F5F0(&self->layer.v00, tex);
        fn_8021DE18(self);
        if (self->layer.p5C != 0) {
            fn_8021DEB0(self, 0);
            GXSetCopyFilter(0, 0, 0, 0);
            GXSetTexCopyDst(tex->w08, tex->h0A, 6, 0);
            GXSetTexCopySrc(0, 0, tex->w08, tex->h0A);
            WGL_SetDither(0);
            GXCopyTex(self->bufs[idx], 1);
            GXPixModeSync();
            GXInvalidateTexAll();
        } else {
            void* t = ((K3D_Root*)lbl_8054E178)->vf6c(tex, 0, 1);
            if (t != 0) {
                unsigned long n = tex->u32_GetMemNeededMipMapLevel(0, 0);
                memcpy(self->bufs[idx], t, n);
                ((K3D_Root*)lbl_8054E178)->vf70(tex);
            }
        }
    }
}

// 0x8022477C: copy buffer a over buffer b (both texel buffers of the brush texture).
extern "C" void fn_8022477C(WB_* self, unsigned long a, unsigned long b) {
    fn_802966F8(lbl_8054E178);
    memcpy(self->bufs[b], self->bufs[a], (unsigned long)(self->sub20->tex48->w08 * self->sub20->tex48->h0A) * 4);
}

// 0x802247E4: blend the layer's 4x4 texel pairs toward the colour col (4 bytes) by the mask byte of the
// destination view; both views are set up and released around the loop. Written in place into the layer data.
// col is const: loads through a const pointer may move above the byte stores (the target reads all four colour
// bytes before the first store); the (1.0f - dn) factor is written out in each statement (no named temp).
extern "C" void fn_802247E4(WB_* self, const unsigned char* col) {
    K3D_texture* tex = self->sub20->tex48;
    fn_8021F5F0(&self->layer.v00, tex);
    fn_802206C8(&self->layer.v28, (char*)self->sub20 + 0x50);
    unsigned long w = self->layer.v28.v.w1 + 1;
    unsigned long h = self->layer.v28.v.h1 + 1;
    fn_8021F620(&self->layer.v00, lbl_8054E178, 1);
    fn_8021FA40(&self->layer.v28, lbl_8054E178, 1);
    unsigned char* src = (unsigned char*)self->layer.v00.data;
    unsigned char* dst = (unsigned char*)self->layer.v28.v.data;
    for (unsigned long k = 0; k < h * w; k += 0x20, dst += 0x20) {
        unsigned long o = 0;
        for (unsigned long j = 0; j < 2; src += 0x40, o += 4, j++) {
            for (unsigned long i = 0; i < 16; i++) {
                float dn = (float)(dst + o + (i >> 2) * 8)[i & 3] / 255.0f;
                src[2 * i] = (1.0f - dn) * (float)src[2 * i] + (float)col[0] * dn;
                src[2 * i + 1] = (1.0f - dn) * (float)src[2 * i + 1] + (float)col[3] * dn;
                src[2 * i + 0x20] = (1.0f - dn) * (float)src[2 * i + 0x20] + (float)col[2] * dn;
                src[2 * i + 0x21] = (1.0f - dn) * (float)src[2 * i + 0x21] + (float)col[1] * dn;
            }
        }
    }
    fn_8021FB6C(&self->layer.v28, lbl_8054E178);
    fn_8021F6BC(&self->layer.v00, lbl_8054E178);
}

// 0x80224A08: the base material reports no unwanted render mask.
extern "C" long fn_80224A08(void* self) {
    return 0;
}

// K3D_material_WiiMultiTex (records of 0x50 bytes at +0x20, count at +0x1C).
struct MTObjBase_ {                          // 0x0C bytes of data before the vtable pointer
    char p00[0x0c];
};

class MTObj_ : public MTObjBase_ {           // record object: vptr at +0x0C, Reinit in the slot at +0x1C
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void Reinit();
};

struct MTRec_ {                              // record (at +0x08 of each 0x50-byte entry)
    char p00[7];
    unsigned char n;                         // +0x07 object count
    MTObj_* objs[1];                         // +0x08
};
class K3D_material_WiiMultiTex {
public:
    void Reinit();
    void EmptyCache();
    char p00[0x1c];
    unsigned long count;                     // +0x1c
    char* records;                           // +0x20
};

// 0x80224A10: every record's object is reinitialised (virtual call through the vtable at object +0x0C, slot 0x1C).
void K3D_material_WiiMultiTex::Reinit() {
    MTRec_* r;
    unsigned char k;
    unsigned long i;
    for (i = 0; i < count; i++) {
        r = (MTRec_*)(records + i * 0x50 + 0x08);
        for (k = 0; k < r->n; k++) {
            r->objs[k]->Reinit();
        }
    }
}

// 0x80224AA0: set bit 0 of the flags word of every record.
void K3D_material_WiiMultiTex::EmptyCache() {
    for (unsigned long i = 0; i < count; i++) {
        unsigned long* w = (unsigned long*)(records + i * 0x50 + 0x08);
        *w = *w | 1;
    }
}

extern unsigned long lbl_8054FE88[2];                                              // channel keep masks [odd, even]

struct ABGRf_ {
    float c0;
    float c1;
    float c2;
    float c3;
};

struct UV_ {                                 // texture coordinate pair of the span walk (kept in memory)
    float u;
    float v;
};

class K3D_material_WiiBrush {
public:
    class Drawer {
    public:
        virtual ~Drawer();
        K3D_Layer* owner;                    // +0x04
        short mode;                          // +0x08
        static const unsigned long TXL_SHIFT[2][2];   // [odd, even x] -> byte shifts {0, 8} / {0x10, 0x18}
        void ItemTexelsForInterpo(ABGRf_* out, const long& x, const long& y) const;
        void MulColor(ABGRf_& dst, const ABGRf_& src, const float& s) const;
        void AddMulColor(ABGRf_& dst, const ABGRf_& src, const float& s) const;
        unsigned long BlendA(const float& a, const float& b) const;
        unsigned long BlendC(const unsigned long& w, const float& a, const float& b, const float& c, const float& d,
                             const unsigned long& sh) const;
        unsigned char u8_GetTexMaskAlpha(const unsigned short& x, const unsigned short& y) const;
        void DoDrawTriangleFlat(const unsigned short* a, unsigned short& b, unsigned long c, const unsigned short* d,
                                unsigned short& e, unsigned long f, const unsigned short& g, const unsigned short& h,
                                const float (&m)[6]) const;
    };
    class DrawerR2L : public Drawer {
    public:
        void DrawTriangleFlat(const unsigned short* a, unsigned short& b, unsigned long c, const unsigned short* d,
                              unsigned short& e, unsigned long f, const unsigned short& g, const unsigned short& h,
                              const float (&m)[6]) const;
    };
};

// 0x80224AD8: the right-to-left span drawer forwards to DoDrawTriangleFlat with the two sides swapped.
void K3D_material_WiiBrush::DrawerR2L::DrawTriangleFlat(const unsigned short* a, unsigned short& b, unsigned long c,
                                                       const unsigned short* d, unsigned short& e, unsigned long f,
                                                       const unsigned short& g, const unsigned short& h,
                                                       const float (&m)[6]) const {
    DoDrawTriangleFlat(d, e, f, a, b, c, g, h, m);
}

// 0x80224B34: the span rasteriser. For each scanline y in [g, h] the x range comes from a[b] (left) and d[e] (right);
// every texel is drawn once (bit in layer.bits54). Two variants by the layer's data58 texel buffer:
// with data58 the four bilinear texels are blended into the v00 texel words; without it the (tinted) colour is
// blended into the v00 words and the blend ratio goes to the alpha channel.
// NONMATCHING: 91.8% logic verified block by block (both variants); register allocation of the span bounds (xl r3 / xr r0
// in the target) and scheduling of the texel address computation and of sa/da differ
void K3D_material_WiiBrush::Drawer::DoDrawTriangleFlat(const unsigned short* a, unsigned short& b, unsigned long c,
                                                       const unsigned short* d, unsigned short& e, unsigned long f,
                                                       const unsigned short& g, const unsigned short& h,
                                                       const float (&m)[6]) const {
    if (owner->data58 != 0) {
        unsigned short x;
        unsigned short y;
        for (y = g; y <= h; y++, b++, e++) {
            unsigned short xl;
            unsigned short xr;
            if (c != 0) {
                xl = a[b];
            } else {
                unsigned short t = a[b];
                if (owner->v00.w1 == t) {
                    continue;
                }
                xl = t + 1;
            }
            if (f != 0) {
                xr = d[e];
            } else {
                unsigned short t = d[e];
                if (t == 0) {
                    continue;
                }
                xr = t - 1;
            }
            if (xl > xr) {
                continue;
            }
            UV_ uv;
            uv.u = m[2] + (m[0] * (float)xl + m[1] * (float)y);
            uv.v = m[5] + (m[3] * (float)xl + m[4] * (float)y);
            unsigned long idx = xl + y * (owner->v00.w1 + 1);
            unsigned char* bp = (unsigned char*)owner->bits54 + (idx >> 3);
            unsigned char mask = 1 << (idx & 7);
            for (x = xl; x <= xr; x++) {
                if ((*bp & mask) == 0) {
                    *bp |= mask;
                    const long ui = uv.u;
                    if (ui >= -1 && ui <= owner->v14.w1) {
                        const long vi = uv.v;
                        if (vi >= -1 && vi <= owner->v14.h1) {
                            ABGRf_ t[4];
                            ItemTexelsForInterpo(t, ui, vi);
                            float fu = uv.u - (float)ui;
                            float ofu = 1.0f - fu;
                            float fv = uv.v - (float)vi;
                            float ofv = 1.0f - fv;
                            ABGRf_ col;
                            float w0 = ofu * ofv;
                            MulColor(col, t[0], w0);
                            float w1 = fu * ofv;
                            AddMulColor(col, t[1], w1);
                            float w2 = ofu * fv;
                            AddMulColor(col, t[2], w2);
                            float w3 = fu * fv;
                            AddMulColor(col, t[3], w3);
                            if (owner->v28.flag14 != 0) {
                                col.c3 *= (float)u8_GetTexMaskAlpha(x, y) / 255.0f;
                            }
                            long even = (x % 2) == 0;
                            long blk = ((x >> 2) + (y >> 2) * owner->v00.blocks) * 16;
                            long cx = (x % 4) >> 1;
                            long ry = (y % 4) * 2;
                            unsigned long* src = (unsigned long*)owner->data58 + blk + cx + ry;
                            ABGRf_ s;
                            s.c3 = (unsigned char)(src[0] >> TXL_SHIFT[even][1]);
                            s.c0 = (unsigned char)(src[0] >> TXL_SHIFT[even][0]);
                            s.c1 = (unsigned char)(src[8] >> TXL_SHIFT[even][1]);
                            s.c2 = (unsigned char)(src[8] >> TXL_SHIFT[even][0]);
                            unsigned long* dst = (unsigned long*)owner->v00.data + (((x >> 2) + (y >> 2) * owner->v00.blocks) << 4) + ((y % 4) << 1) + ((x % 4) >> 1);
                            float inv;
                            float sa;
                            float da;
                            da = 0.003921569f * (float)(unsigned char)(dst[0] >> TXL_SHIFT[even][1]);
                            sa = col.c3;
                            sa *= 0.003921569f;
                            unsigned long ra = BlendA(da, sa);
                            inv = (ra == 0) ? 0.0f : 255.0f / (float)ra;
                            unsigned long keep = lbl_8054FE88[even];
                            dst[0] = (dst[0] & keep) | BlendC(dst[0], da, s.c3, sa, inv, TXL_SHIFT[even][1]) |
                                     BlendC(dst[0], da, s.c0, sa, inv, TXL_SHIFT[even][0]);
                            dst[8] = (dst[8] & keep) | BlendC(dst[8], da, s.c1, sa, inv, TXL_SHIFT[even][1]) |
                                     BlendC(dst[8], da, s.c2, sa, inv, TXL_SHIFT[even][0]);
                        }
                    }
                }
                if (mask == 0x80) {
                    bp++;
                    mask = 1;
                } else {
                    mask <<= 1;
                }
                uv.u += m[0];
                uv.v += m[3];
            }
        }
    } else {
        unsigned short x;
        unsigned short y;
        for (y = g; y <= h; y++, b++, e++) {
            unsigned short xl;
            unsigned short xr;
            if (c != 0) {
                xl = a[b];
            } else {
                unsigned short t = a[b];
                if (owner->v00.w1 == t) {
                    continue;
                }
                xl = t + 1;
            }
            if (f != 0) {
                xr = d[e];
            } else {
                unsigned short t = d[e];
                if (t == 0) {
                    continue;
                }
                xr = t - 1;
            }
            if (xl > xr) {
                continue;
            }
            UV_ uv;
            uv.u = m[2] + (m[0] * (float)xl + m[1] * (float)y);
            uv.v = m[5] + (m[3] * (float)xl + m[4] * (float)y);
            unsigned long idx = xl + y * (owner->v00.w1 + 1);
            unsigned char* bp = (unsigned char*)owner->bits54 + (idx >> 3);
            unsigned char mask = 1 << (idx & 7);
            for (x = xl; x <= xr; x++) {
                if ((*bp & mask) == 0) {
                    *bp |= mask;
                    const long ui = uv.u;
                    if (ui >= -1 && ui <= owner->v14.w1) {
                        const long vi = uv.v;
                        if (vi >= -1 && vi <= owner->v14.h1) {
                            ABGRf_ t[4];
                            ItemTexelsForInterpo(t, ui, vi);
                            float fu = uv.u - (float)ui;
                            float ofu = 1.0f - fu;
                            float fv = uv.v - (float)vi;
                            float ofv = 1.0f - fv;
                            ABGRf_ col;
                            float w0 = ofu * ofv;
                            MulColor(col, t[0], w0);
                            float w1 = fu * ofv;
                            AddMulColor(col, t[1], w1);
                            float w2 = ofu * fv;
                            AddMulColor(col, t[2], w2);
                            float w3 = fu * fv;
                            AddMulColor(col, t[3], w3);
                            col.c2 *= owner->tint[2];
                            col.c1 *= owner->tint[1];
                            col.c0 *= owner->tint[0];
                            if (owner->v28.flag14 != 0) {
                                col.c3 *= (float)u8_GetTexMaskAlpha(x, y) / 255.0f;
                            }
                            unsigned long even = (x % 2) == 0;
                            unsigned long* dst = (unsigned long*)owner->v00.data + (((x >> 2) + (y >> 2) * owner->v00.blocks) << 4) + ((y % 4) << 1) + ((x % 4) >> 1);
                            float inv;
                            float sa;
                            float da;
                            sa = col.c3;
                            sa *= 0.003921569f;
                            da = 0.003921569f * (float)(unsigned char)(dst[0] >> TXL_SHIFT[even][1]);
                            unsigned long ra = BlendA(da, sa);
                            inv = (ra == 0) ? 0.0f : 255.0f / (float)ra;
                            unsigned long keep = lbl_8054FE88[even];
                            dst[0] = (dst[0] & keep) | (ra << TXL_SHIFT[even][1]) |
                                     BlendC(dst[0], da, col.c0, sa, inv, TXL_SHIFT[even][0]);
                            dst[8] = (dst[8] & keep) | BlendC(dst[8], da, col.c1, sa, inv, TXL_SHIFT[even][1]) |
                                     BlendC(dst[8], da, col.c2, sa, inv, TXL_SHIFT[even][0]);
                        }
                    }
                }
                if (mask == 0x80) {
                    bp++;
                    mask = 1;
                } else {
                    mask <<= 1;
                }
                uv.u += m[0];
                uv.v += m[3];
            }
        }
    }
}
