// K3D_EFFects render path, vertex-buffer lock/unlock and line geometry at 0x80242500-0x80244C90 (packet D0162).
// Not written yet: Lasso_FillVertexBuffer 0x80242D98, Flare_FillVertexBuffer 0x802432BC, fn_80244248 0x80244248.
// The K3D_EFFects class layout is the one used by render_80241508.cpp.
#include "LyN/lyn.h"

#define EF_U8(p, off) (*(unsigned char*)((char*)(p) + (off)))
#define EF_U16(p, off) (*(unsigned short*)((char*)(p) + (off)))
#define EF_U32(p, off) (*(unsigned long*)((char*)(p) + (off)))
#define EF_PTR(p, off) (*(void**)((char*)(p) + (off)))

extern void* lbl_8054E178;              // K3D video/render root (+0x104 renderer, +0x410 material table, +0x8e0 VB manager)

struct MTH_tt_TrMatrix { char pad[0x40]; };
struct K3D_S { void SetWorldMatrix(const MTH_tt_TrMatrix* m); };
struct K3D_VisualInstance;
struct K3D_material;
struct K3D_renderer;
struct K3D_VertexFormat;
struct K3D_VertexBuffer;
struct K3D_VertexBuffer_S;
struct EFF_p_VBdata { void* pos; void* uv; void* col; };
struct K3D_geometric_tt_UV_;
struct BV_BoundingVolume { void Release(); };
struct BV_OOBox;
struct MTH_tt_Box;
struct K3D_VertexBufferManager_WII {
    void LockStorage(unsigned long a, unsigned long b, K3D_VertexBuffer* vb, void** data, bool flag);
};

struct EFFmt;
struct EFStream;
struct EFIdx { unsigned short hi; unsigned short idx; };
struct EFSeg {                        // 0x1d4 effect description
    char p0[0xc];
    union { unsigned long n0c; unsigned short h0c; };   // 0x0c count (mode 3) / two-sided flag (mode 6)
    unsigned long n10;                // 0x10
    char p14[0x24 - 0x14];
    unsigned long c24;                // 0x24 color word
    float f28;                        // 0x28 line half width
    char p2c[0x32 - 0x2c];
    unsigned char b32;                // 0x32 segment count (kind 4)
};
struct EFTab;

class EFVis_vt {                      // K3D_EFFects vtable view: slot = 8 + 4 * index
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16();
    virtual long f17(unsigned long a, unsigned long b);
};

class K3D_EFFects {
public:
    void* vptr;                       // 0x00
    char p04[0x10];
    BV_BoundingVolume* bv14;          // 0x14
    char p18[0x08];
    void* vb20;                       // 0x20 vertex buffer
    char box24[0x24];                 // 0x24 MTH_tt_Box
    K3D_VertexFormat* fmt48;          // 0x48
    char vi4c[0x14];                  // 0x4c K3D_VisualInstance
    unsigned long w60;                // 0x60
    char p64[0x104 - 0x64];
    void* self104;                    // 0x104
    char p108[4];
    void* tab10c;                     // 0x10c
    char p110[0x119 - 0x110];
    unsigned char b119;               // 0x119
    unsigned char b11a;               // 0x11a
    char p11b[3];
    unsigned char b11e;               // 0x11e
    char p11f[0x194 - 0x11f];
    K3D_VertexFormat* fmt194;         // 0x194
    char p198[0x1cc - 0x198];
    EFFmt* ib1cc;                     // 0x1cc
    EFIdx* idx1d0;                    // 0x1d0
    EFSeg* seg1d4;                    // 0x1d4
    unsigned char mode1d8;            // 0x1d8 1 = static, 2 = dynamic vertex buffer, 3 = lock with the arg buffer
    char p1d9[3];
    unsigned long n1dc;               // 0x1dc
    unsigned long n1e0;               // 0x1e0 material index count
    unsigned long n1e4;               // 0x1e4 vertex count
    unsigned long n1e8;               // 0x1e8 index count
    unsigned long n1ec;               // 0x1ec
    char p1f0[0x1f4 - 0x1f0];
    unsigned short h1f4;              // 0x1f4 material index
    unsigned short prim1f6;           // 0x1f6 primitive layout (2, 3, 4, 6)
    unsigned long c1f8;               // 0x1f8 copy of seg b32 (kind 4)
    unsigned long c1fc;               // 0x1fc copy of seg n0c (kind 3)
    unsigned long c200;               // 0x200 copy of seg n10 (kind 6)
    unsigned long f204;               // 0x204 kind-4 flag

    void Clear();
    void ReleaseContent();
    bool DestroyBuffers();
    void Destroy();
    unsigned long GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat);
    unsigned long UpdateVertexFormat();
    bool CreateBuffers();
    void Duplicate(K3D_EFFects* dst);
    void InitVisualInstance();
    void Reinit(K3D_VisualInstance* vi);
    void Render(K3D_VisualInstance* vi);
    void DrawElements(K3D_VisualInstance* vi, K3D_material* mat, K3D_renderer* rend);
    void SetIndexInfo(unsigned long a);
    bool LockVertexBuffer(K3D_VertexBuffer_S* vb, EFF_p_VBdata* data);
    bool Line_FillVertexBuffer(EFF_p_VBdata& data);
    bool Lasso_FillVertexBuffer(EFF_p_VBdata& data);
    bool Flare_FillVertexBuffer();
    bool SetEFFectsGeometry(K3D_VisualInstance* vi, K3D_VertexFormat* fmt);
};

struct K3D { void DrawCurrentMaskOr(unsigned long m); };
struct K3D_geometric_tt_UV_ {
    float u, v;
    K3D_geometric_tt_UV_& operator=(const K3D_geometric_tt_UV_& s);
};
extern "C" void fn_802448A4(K3D_EFFects* self);
extern "C" bool fn_80244A7C(K3D_EFFects* self);
extern "C" bool fn_80244248(K3D_EFFects* self, EFF_p_VBdata* data);

extern "C" void* fn_8022AAD8(K3D_material* mat, long n, unsigned short idx, K3D_VisualInstance* vi);
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80015FD4(MTH_tt_Vector3* d, const MTH_tt_Vector3* s, float f);
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScale(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float f);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
bool MTH_b_Vec3Null(const MTH_tt_Vector3* v);
extern "C" void fn_80033584(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern char lbl_8054E0C1;               // one-time init flag of the static lasso/flare vertex-buffer descriptor
extern char lbl_804C161C[0x34];         // static K3D_VertexBuffer_S descriptor (0x34 bytes)
extern "C" void DCStoreRangeNoSync(void* p, unsigned long n);
extern "C" void DCFlushRangeNoSync(void* p, unsigned long n);

class EFRend_vt {                     // K3D renderer vtable view: slot 0x34 = index 11
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(long n, void* item);
};

// 0x80242500-0x80242524: K3D_visual virtual stubs (inferred names: DynInst_AddInstance, DynInst_ResetInstanceList,
// Prerender, pu32_LoadFromBuffer, u32_GetEditorDrawFlags, K3D_EFFects::Type).
extern "C" void fn_80242500() { }
extern "C" void fn_80242504() { }
extern "C" void fn_80242508() { }
extern "C" long fn_8024250C() { return 0; }
extern "C" long fn_80242514() { return 0; }
extern "C" long fn_8024251C() { return 9; }

// 0x80242524 Render: store the visual instance fields into the render root, set the world matrix, draw the elements.
// NONMATCHING: 99.7% register allocation of the virtual-call temporaries
void K3D_EFFects::Render(K3D_VisualInstance* vi) {
    EF_U32(lbl_8054E178, 0x454) = EF_U32(vi, 0xc0);
    EF_U32(lbl_8054E178, 0x42c) = EF_U32(vi, 0xbc);
    EF_U32(lbl_8054E178, 0x440) = (unsigned long)((char*)vi + 0x28);
    EF_U32(lbl_8054E178, 0x418) = EF_U32(vi, 0xc4);
    ((K3D_S*)lbl_8054E178)->SetWorldMatrix((const MTH_tt_TrMatrix*)((char*)vi + 0x28));
    if (fmt48 == 0) ((EFVis_vt*)this)->f6();
    if (vi != 0 && EF_U32(vi, 0x148) == 0) vi = 0;
    EF_U32(lbl_8054E178, 0x430) = (unsigned long)vi;
    EF_U32(lbl_8054E178, 0x428) = EF_PTR(lbl_8054E178, 0x430) ? EF_U8(EF_PTR(lbl_8054E178, 0x430), 0xcc) : 0;
    EF_U32(lbl_8054E178, 0x41c) = EF_U32(lbl_8054E178, 0x41c) & 0xF3F9F7E3;
    K3D_VertexFormat* fmt = vi ? (K3D_VertexFormat*)EF_PTR(vi, 0x148) : fmt48;
    if (SetEFFectsGeometry(vi, fmt48)) {
        EF_PTR(lbl_8054E178, 0x19E5C) = fmt;
        EF_U32(lbl_8054E178, 0x420) = EF_U32(lbl_8054E178, 0x424);
        ((EFVis_vt*)EF_PTR(lbl_8054E178, 0x104))->f9();
        DrawElements(vi, (K3D_material*)EF_PTR(lbl_8054E178, 0x454), (K3D_renderer*)EF_PTR(lbl_8054E178, 0x104));
        ((EFVis_vt*)EF_PTR(lbl_8054E178, 0x104))->f10();
    }
    EF_U32(lbl_8054E178, 0x430) = 0;
}

// 0x8024269C DrawElements: for each material index entry, ask the material for its element and draw it through the
// renderer's virtual slot 0x34.
// NONMATCHING: 99.2% loop block layout / register allocation
void K3D_EFFects::DrawElements(K3D_VisualInstance* vi, K3D_material* mat, K3D_renderer* rend) {
    long n = 0;
    unsigned long off = 0;
    if (mat == 0 || EF_U16(mat, 2) == 0) return;
    EFIdx* e = idx1d0;
    EFIdx* end = (EFIdx*)((char*)idx1d0 + (n1e0 << 2));
    while (e < end) {
        void* temp = fn_8022AAD8(mat, n, e->idx, vi);
        if (temp != 0 && (EF_U32(temp, 0x18) & EF_U32(rend, 0x14)) != 0 &&
            EF_U16((char*)EF_PTR(EF_PTR(lbl_8054E178, 0x410), 8) + off, 6) != 0) {
            ((EFRend_vt*)rend)->f11(n, temp);
        }
        n += 1;
        off += 0x10;
        e += 1;
    }
}

// 0x8024277C SetIndexInfo: write the index count / first index into the index object and its stream.
void K3D_EFFects::SetIndexInfo(unsigned long a) {
    void* f = EF_PTR(ib1cc, 8);
    EF_U16(f, 6) = (unsigned short)n1e8;
    EF_U16(f, 4) = (unsigned short)a;
    EF_U32(EF_PTR(EF_PTR(ib1cc, 0xc), 0), 0) = n1e4;
}

// 0x802427B0 LockVertexBuffer: pick the lock path by mode (1 = static, 2 = dynamic, 3 = arg buffer) and fill the
// vertex-buffer descriptor and the lock result (data + 0/4/8 pointers).
// NONMATCHING: 91.9% mode 1/2/3 block layout and the reload of the vertex-count word (CodeWarrior keeps it in a register)
bool K3D_EFFects::LockVertexBuffer(K3D_VertexBuffer_S* vb, EFF_p_VBdata* data) {
    unsigned long off = 0;
    unsigned char mode = mode1d8;
    void* mgr;
    void* v;
    if (mode != 3) {
        void* b = vb20;
        if (b == 0) return false;
        mgr = EF_PTR(lbl_8054E178, 0x8e0);
        bool busy;
        if (EF_U32(b, 0x20) != 0) busy = false;
        else busy = (EF_U32(mgr, 0) & 0xFFFFFF) == (EF_U32(b, 0x1c) & 0x3FFFFFFF);
        if (busy) return false;
    }
    if (mode == 2 || mode == 3) off = n1e4 * 24;
    if (mode == 2) {
        mgr = EF_PTR(lbl_8054E178, 0x8e0);
        v = vb20;
        ((K3D_VertexBufferManager_WII*)mgr)->LockStorage(off, 0, (K3D_VertexBuffer*)vb20, (void**)data, false);
    } else if (mode == 1) {
        mgr = EF_PTR(lbl_8054E178, 0x8e0);
        v = vb20;
        EF_U32(data, 0) = EF_U32(v, 0x28);
        EF_U32(v, 0x2c) = 0;
        EF_U32(v, 0x30) = EF_U32(v, 0x14);
        EF_U32(v, 0x1c) = (EF_U32(v, 0x1c) & 0xC0000000) | (EF_U32(mgr, 0) & 0xFFFFFF);
        EF_U32(v, 0x20) = 0;
    } else if (mode == 3) {
        mgr = EF_PTR(lbl_8054E178, 0x8e0);
        v = vb;
        ((K3D_VertexBufferManager_WII*)mgr)->LockStorage(off, 0, (K3D_VertexBuffer*)vb, (void**)data, true);
    } else {
        return false;
    }
    EF_U32(v, 0x8) = n1e4 * 12;
    EF_U32(v, 0x0) = EF_U32(v, 0x8) + (n1e4 << 2);
    EF_U32(data, 0x8) = EF_U32(data, 0) + EF_U32(v, 0x8);
    EF_U32(data, 0x4) = EF_U32(data, 0) + EF_U32(v, 0x0);
    return true;
}

// 0x80242958 UnLockVertexBuffer (inferred name K3D_EFFects::UnLockVertexBuffer): flush the written range.
extern "C" void fn_80242958(K3D_EFFects* self, K3D_VertexBuffer_S* vb) {
    long mode = self->mode1d8;
    switch (mode) {
    case 2: {
        void* v = self->vb20;
        void* mgr = EF_PTR(lbl_8054E178, 0x8e0);
        DCStoreRangeNoSync(EF_PTR(v, 0x28), EF_U32(v, 0x14));
        EF_U32(mgr, 0x1c) = 1;
        break;
    }
    case 1: {
        void* mgr = EF_PTR(lbl_8054E178, 0x8e0);
        void* v = self->vb20;
        EF_U32(mgr, 0x1c) = 1;
        DCFlushRangeNoSync((char*)EF_PTR(v, 0x28) + EF_U32(v, 0x2c), EF_U32(v, 0x30));
        EF_U32(v, 0x30) = 0;
        break;
    }
    case 3: {
        void* mgr = EF_PTR(lbl_8054E178, 0x8e0);
        DCStoreRangeNoSync(EF_PTR(vb, 0x28), EF_U32(vb, 0x14));
        EF_U32(mgr, 0x1c) = 1;
        self->vb20 = vb;
        break;
    }
    }
}

// 0x80242A1C Line_FillVertexBuffer: clamp the camera direction onto the segment (seg+0x0 .. seg+0xc, up vector seg+0x18),
// offset the quad by the half width seg+0x28 and write four positions, UVs and the color word.
// NONMATCHING: 99.1% stack layout / register allocation; logic verified block by block
bool K3D_EFFects::Line_FillVertexBuffer(EFF_p_VBdata& data) {
    K3D_geometric_tt_UV_ uv0, uv1, uv2, uv3;
    uv0.u = 0.0f; uv0.v = 0.0f;
    uv1.u = 0.0f; uv1.v = 1.0f;
    uv2.u = 1.0f; uv2.v = 1.0f;
    uv3.u = 1.0f; uv3.v = 0.0f;
    char* root = (char*)lbl_8054E178;
    MTH_tt_Vector3* p0 = (MTH_tt_Vector3*)seg1d4;
    MTH_tt_Vector3* p1 = (MTH_tt_Vector3*)((char*)seg1d4 + 0xc);
    MTH_tt_Vector3* up = (MTH_tt_Vector3*)((char*)seg1d4 + 0x18);
    MTH_tt_Vector3 sp2C, sp20, sp14, sp8, sp58, sp64, sp70, sp7C;
    fn_80010CE0(&sp2C, p1, p0);
    MTH_Vec3CrossProduct(&sp20, up, &sp2C);
    fn_80033584(&sp20, &sp20);
    fn_80010CE0(&sp14, (MTH_tt_Vector3*)(root + 0x280), p0);
    fn_80010CE0(&sp8, p1, p0);
    float den = MTH_f32_Vec3DotProduct(&sp8, &sp8);
    float t = MTH_f32_Vec3DotProduct(&sp14, &sp8) / den;
    if (t < 0.0f) {
        MTH_M_VecCopy(&sp14, p0);
    } else if (t > 1.0f) {
        MTH_M_VecCopy(&sp14, p1);
    } else {
        MTH_Vec3AddScale(&sp14, p0, &sp8, t);
    }
    fn_80010CE0(&sp14, &sp14, (MTH_tt_Vector3*)(root + 0x280));
    MTH_Vec3CrossProduct(&sp20, &sp2C, &sp14);
    if (MTH_b_Vec3Null(&sp20)) {
        fn_80015FD4(&sp20, up, seg1d4->f28);
    } else {
        fn_80033584(&sp20, &sp20);
        fn_80015FD4(&sp20, &sp20, seg1d4->f28);
    }
    MTH_Vec3Add(&sp58, p0, &sp20);
    fn_80010CE0(&sp64, p0, &sp20);
    fn_80010CE0(&sp70, p1, &sp20);
    MTH_Vec3Add(&sp7C, p1, &sp20);
    unsigned long col = seg1d4->c24;
    MTH_M_VecCopy((MTH_tt_Vector3*)data.pos, &sp58);
    ((K3D_geometric_tt_UV_*)data.uv)[0] = uv0;
    *(unsigned long*)data.col = col;
    MTH_M_VecCopy((MTH_tt_Vector3*)((char*)data.pos + 0xc), &sp64);
    ((K3D_geometric_tt_UV_*)data.uv)[1] = uv1;
    *(unsigned long*)((char*)data.col + 4) = col;
    MTH_M_VecCopy((MTH_tt_Vector3*)((char*)data.pos + 0x18), &sp70);
    ((K3D_geometric_tt_UV_*)data.uv)[2] = uv2;
    *(unsigned long*)((char*)data.col + 8) = col;
    MTH_M_VecCopy((MTH_tt_Vector3*)((char*)data.pos + 0x24), &sp7C);
    ((K3D_geometric_tt_UV_*)data.uv)[3] = uv3;
    *(unsigned long*)((char*)data.col + 0xc) = col;
    return true;
}

// 0x80242CD0 K3D_geometric_tt_UV_::operator= (copy of the two floats).
K3D_geometric_tt_UV_& K3D_geometric_tt_UV_::operator=(const K3D_geometric_tt_UV_& s) {
    u = s.u;
    v = s.v;
    return *this;
}

// 0x80242CE4 Lasso_ComputeLink: build the link frame matrix from the segment a->b and the up vector c
// (rows: cross(c, dir), c, dir, origin-w = 1 scaled).
// NONMATCHING: 81.7% identity init is exact (paired-single asm); the saved registers differ (CSE of m+0x10/m+0x20)
void Lasso_ComputeLink(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Matrix44* m, MTH_tt_Vector3* c) {
    MTH_tt_Vector3 d;
    register float* _m = (float*)m;
    register float _t;
    register float _z;
    register float _o;
    _z = 0.0f;
    _o = 1.0f;
    asm {
        psq_st _z, 0x8(_m), 0, 0
        ps_merge00 _t, _z, _o
        ps_merge00 _o, _o, _z
        psq_st _z, 0x18(_m), 0, 0
        psq_st _o, 0x0(_m), 0, 0
        psq_st _t, 0x10(_m), 0, 0
        psq_st _z, 0x20(_m), 0, 0
        psq_st _o, 0x28(_m), 0, 0
        psq_st _z, 0x30(_m), 0, 0
        psq_st _t, 0x38(_m), 0, 0
    }
    fn_80010CE0(&d, b, a);
    fn_80033584(&d, &d);
    fn_80033584((MTH_tt_Vector3*)((char*)m + 0x20), &d);
    fn_80033584((MTH_tt_Vector3*)((char*)m + 0x10), c);
    MTH_Vec3CrossProduct((MTH_tt_Vector3*)m, (MTH_tt_Vector3*)((char*)m + 0x10), (MTH_tt_Vector3*)((char*)m + 0x20));
    fn_80033584((MTH_tt_Vector3*)m, (MTH_tt_Vector3*)m);
}

// 0x8024420C K3D_VertexBuffer_S::K3D_VertexBuffer_S (inferred): zero the 0x34-byte descriptor.
extern "C" void fn_8024420C(void* p) {
    EF_U32(p, 0x0) = 0;
    EF_U32(p, 0x4) = 0;
    EF_U32(p, 0x8) = 0;
    EF_U32(p, 0xc) = 0;
    EF_U32(p, 0x10) = 0;
    EF_U32(p, 0x14) = 0;
    EF_U32(p, 0x18) = 0;
    EF_U32(p, 0x1c) = 0;
    EF_U32(p, 0x20) = 0;
    EF_U8(p, 0x24) = 0;
    EF_U32(p, 0x28) = 0;
    EF_U32(p, 0x2c) = 0;
    EF_U32(p, 0x30) = 0;
}

// 0x802448A4 (unnamed): recompute the element, vertex and index counts from the primitive kind (1f6) and the segment
// description (1d4); rebuild the buffers when the count-of-record changed.
extern "C" void fn_802448A4(K3D_EFFects* self) {
    unsigned short prim = self->prim1f6;
    self->n1e4 = 0;
    self->n1e0 = 1;
    self->n1e8 = 0;
    self->n1ec = 0;
    self->f204 = 0;
    switch (prim) {
    case 2:
        self->n1e4 = 4;
        self->n1e8 = 6;
        self->n1ec = 2;
        break;
    case 3: {
        EFSeg* s = self->seg1d4;
        self->n1e4 = (s->n0c << 1) + 4;
        self->n1e8 = (s->n0c + 1) * 6;
        if (self->c1fc != s->n0c) {
            self->Clear();
            self->DestroyBuffers();
            self->CreateBuffers();
            self->c1fc = self->seg1d4->n0c;
        }
        break;
    }
    case 6: {
        EFSeg* s = self->seg1d4;
        unsigned long m = (unsigned long)(s->h0c - 1 == 0) + 1;
        self->n1e4 = m * ((s->n10 << 1) + 4);
        self->n1ec = m * ((s->n10 + 1) << 1);
        self->n1e8 = self->n1ec * 3;
        if (self->c200 != s->n10) {
            self->Clear();
            self->DestroyBuffers();
            self->CreateBuffers();
            self->c200 = self->seg1d4->n10;
        }
        break;
    }
    case 4: {
        self->f204 = 1;
        EFSeg* s = self->seg1d4;
        if (s->b32 > 1) {
            self->n1e4 = s->b32 + 4;
            self->n1ec = s->b32 * 3;
            self->n1e8 = self->n1ec * 3;
            if (self->c1f8 != s->b32) {
                self->Clear();
                self->DestroyBuffers();
                self->CreateBuffers();
                self->c1f8 = self->seg1d4->b32;
            }
        } else {
            self->n1e4 = 6;
            self->n1ec = 4;
            self->n1e8 = 12;
        }
        break;
    }
    }
}

// 0x80244A7C (unnamed): fill the static descriptor for the current primitive kind (2 line, 3 fn_80244248, 6 lasso,
// the rest produces nothing), then unlock it.
// NONMATCHING: 97.0% register allocation around the lock and switch
extern "C" bool fn_80244A7C(K3D_EFFects* self) {
    EFF_p_VBdata data;
    bool r = false;
    if (!lbl_8054E0C1) {
        fn_8024420C(lbl_804C161C);
        lbl_8054E0C1 = 1;
    }
    if (self->n1e4 == 0) return false;
    self->idx1d0->idx = self->h1f4;
    self->SetIndexInfo(0);
    if (!self->LockVertexBuffer((K3D_VertexBuffer_S*)lbl_804C161C, &data)) return false;
    switch (self->prim1f6) {
    case 2:
        r = self->Line_FillVertexBuffer(data);
        break;
    case 3:
        r = fn_80244248(self, &data);
        break;
    case 6:
        r = self->Lasso_FillVertexBuffer(data);
        break;
    }
    fn_80242958(self, (K3D_VertexBuffer_S*)lbl_804C161C);
    return r;
}

// 0x80244B88 SetEFFectsGeometry: reset the geometry counters, rebuild the element list and hand the buffer to the
// render root's virtual slot 0xd4.
// NONMATCHING: 99.8% register allocation
bool K3D_EFFects::SetEFFectsGeometry(K3D_VisualInstance* vi, K3D_VertexFormat* fmt) {
    EF_U32(lbl_8054E178, 0x434) = 0;
    EF_U32(lbl_8054E178, 0x444) = 0;
    EF_U32(lbl_8054E178, 0x438) = 0;
    EF_U32(lbl_8054E178, 0x448) = 0;
    EF_U32(lbl_8054E178, 0x43c) = 0;
    EF_U32(lbl_8054E178, 0x44c) = 0;
    EF_U32(lbl_8054E178, 0x45c) = 0;
    EF_U32(lbl_8054E178, 0x460) = 0;
    EF_U32(lbl_8054E178, 0x464) = 0;
    ((K3D*)lbl_8054E178)->DrawCurrentMaskOr(0x800);
    fn_802448A4(this);
    if (n1e4 == 0) return false;
    bool filled;
    if (prim1f6 == 4) filled = Flare_FillVertexBuffer();
    else filled = fn_80244A7C(this);
    if (vb20 == 0 || !filled) return false;
    void* tmp = vb20;
    (*(void (**)(void*, void*, void*, void*, long))(*(char**)lbl_8054E178 + 0xd4))(lbl_8054E178, fmt, ib1cc, &tmp, 1);
    return true;
}
