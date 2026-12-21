// K3D_EFFects render path, vertex-buffer lock/unlock and line geometry at 0x80242500-0x80244C90 (packet D0162).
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
struct K3D_IndexBuffer;
struct K3D_VertexBufferManager_WII {
    void LockStorage(unsigned long a, unsigned long b, K3D_VertexBuffer* vb, void** data, bool flag);
    unsigned long u_LockIndexBufferShared(unsigned long n, unsigned long fmt, K3D_IndexBuffer* ib, void** out);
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
extern "C" void* fn_8024420C(void* p);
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

#define EFF_M_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t; \
    asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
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
// NONMATCHING: 99.7% only the first two scratch registers differ (root pointer r6 / world matrix r5 swapped); logic verified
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
void K3D_EFFects::DrawElements(K3D_VisualInstance* vi, K3D_material* mat, K3D_renderer* rend) {
    unsigned long off;
    long n = 0;
    off = 0;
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
// NONMATCHING: 99.4% register numbering only (mode/b/cur sit one register higher in the target), logic verified; the volatile read
// reproduces the target's reload of the just-stored descriptor word +0x8 (CodeWarrior would forward it)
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
        if (b == 0) busy = false;
        else {
            unsigned long cur = EF_U32(mgr, 0);   // loaded before the lock-word test (same block in the target)
            if (EF_U32(b, 0x20) != 0) busy = false;
            else busy = (EF_U32(b, 0x1c) & 0x3FFFFFFF) == (cur & 0xFFFFFF);
        }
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
    *(long*)((char*)v + 0x8) = n1e4 * 12;
    EF_U32(v, 0x0) = *(volatile unsigned long*)((char*)v + 0x8) + (n1e4 << 2);   // the target reloads the word it just stored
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
// NONMATCHING: 99.5% stack layout / register allocation; logic verified block by block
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
        EFF_M_VecCopyR(&sp14, p0);
    } else if (t > 1.0f) {
        EFF_M_VecCopyR(&sp14, p1);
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
    EFF_M_VecCopyR((MTH_tt_Vector3*)data.pos, &sp58);
    ((K3D_geometric_tt_UV_*)data.uv)[0] = uv0;
    *(unsigned long*)data.col = col;
    EFF_M_VecCopyR((MTH_tt_Vector3*)((char*)data.pos + 0xc), &sp64);
    ((K3D_geometric_tt_UV_*)data.uv)[1] = uv1;
    *(unsigned long*)((char*)data.col + 4) = col;
    EFF_M_VecCopyR((MTH_tt_Vector3*)((char*)data.pos + 0x18), &sp70);
    ((K3D_geometric_tt_UV_*)data.uv)[2] = uv2;
    *(unsigned long*)((char*)data.col + 8) = col;
    EFF_M_VecCopyR((MTH_tt_Vector3*)((char*)data.pos + 0x24), &sp7C);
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
    fn_80033584((MTH_tt_Vector3*)m->m[2], &d);
    fn_80033584((MTH_tt_Vector3*)m->m[1], c);
    MTH_Vec3CrossProduct((MTH_tt_Vector3*)m->m[0], (MTH_tt_Vector3*)m->m[1], (MTH_tt_Vector3*)m->m[2]);
    fn_80033584((MTH_tt_Vector3*)m->m[0], (MTH_tt_Vector3*)m->m[0]);
}

// Lasso description (K3D_EFFects::seg1d4 for primitive kind 6).
struct EFLasso {
    char p0[0x8];
    MTH_tt_Vector3* pts;              // 0x08 intermediate points (n10 of them)
    unsigned short side;              // 0x0c 1 = two-sided (two passes), 2 = up44, 3 = up50, else camera facing
    char p0e[2];
    unsigned long n10;                // 0x10 intermediate point count
    unsigned long col;                // 0x14 color word
    unsigned long flags;              // 0x18 bit 0: v coordinate is 1 per link instead of length / (n + 1)
    char p1c[0x24 - 0x1c];
    float width;                      // 0x24 half width
    float vlen;                       // 0x28 total v length
    MTH_tt_Vector3 start;             // 0x2c
    MTH_tt_Vector3 end;               // 0x38
    MTH_tt_Vector3 up44;              // 0x44
    MTH_tt_Vector3 up50;              // 0x50
};

#define EFF_M_Matrix44Copy(d, s) {                                                                              register MTH_tt_Matrix44* _d = (d); register const MTH_tt_Matrix44* _s = (s); register float _b, _a;       asm {                                                                                                           psq_l _a, 0x00(_s), 0, 0; psq_l _b, 0x08(_s), 0, 0; psq_st _b, 0x08(_d), 0, 0; psq_st _a, 0x00(_d), 0, 0;         psq_l _a, 0x10(_s), 0, 0; psq_l _b, 0x18(_s), 0, 0; psq_st _b, 0x18(_d), 0, 0; psq_st _a, 0x10(_d), 0, 0;         psq_l _a, 0x20(_s), 0, 0; psq_l _b, 0x28(_s), 0, 0; psq_st _b, 0x28(_d), 0, 0; psq_st _a, 0x20(_d), 0, 0;         psq_l _a, 0x30(_s), 0, 0; psq_l _b, 0x38(_s), 0, 0; psq_st _b, 0x38(_d), 0, 0; psq_st _a, 0x30(_d), 0, 0      } }
#define EFF_M_VecCopy2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _b; register float _a;     asm { psq_l _a, 0(_s), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _a, 0(_d), 0, 0; psq_st _b, 8(_d), 1, 0 } }
extern "C" void fn_8003A7FC(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);   // MTH_Vec3Neg

// 0x80242D98 Lasso_FillVertexBuffer: walk start -> points[] -> end, build each link frame (Lasso_ComputeLink) and
// emit a strip of quads offset by +-width along the link's side axis; v grows with the link index. Two-sided lassos
// (side == 1) emit a second strip with the up50 vector.
// NONMATCHING: 98.0% logic verified block by block; register allocation (the hoisted local addresses sit below the scalars here, above them in the target) and one reload position
bool K3D_EFFects::Lasso_FillVertexBuffer(EFF_p_VBdata& data) {
    EFLasso* s = (EFLasso*)seg1d4;
    char* root = (char*)lbl_8054E178;
    MTH_tt_Vector3 q[4];
    MTH_tt_Matrix44 m;
    K3D_geometric_tt_UV_ uv[4];
    MTH_tt_Vector3 up, cur, nxt, neg, sp14, side;
    float vs;
    unsigned long col;
    unsigned long pass;
    unsigned long i;
    bool first;
    unsigned long passes;
    MTH_tt_Vector3* b;
    if (s->pts == 0) return false;
    switch (s->side) {
    default:
        EFF_M_Matrix44Copy(&m, (MTH_tt_Matrix44*)(root + 0x250));
        fn_8003A7FC(&up, (MTH_tt_Vector3*)m.m[2]);
        passes = 1;
        break;
    case 2:
        EFF_M_VecCopyR(&up, &s->up44);
        passes = 1;
        break;
    case 3:
        EFF_M_VecCopyR(&up, &s->up50);
        passes = 1;
        break;
    case 1:
        EFF_M_VecCopyR(&up, &s->up44);
        passes = 2;
        break;
    }
    col = ((EFLasso*)seg1d4)->col;
    for (pass = 0; pass < passes; pass++) {
        s = (EFLasso*)seg1d4;
        MTH_tt_Vector3* a = &s->start;
        first = true;
        if (s->flags & 1) vs = 1.0f;
        else vs = s->vlen / (float)(s->n10 + 1);
        for (i = 0; i < s->n10 + 1; i++, s = (EFLasso*)seg1d4) {
            EFF_M_VecCopyR(&cur, a);
            if (i < s->n10) b = &s->pts[i];
            else b = &s->end;
            if (s->side == 1 && pass != 0) EFF_M_VecCopyR(&up, &s->up50);
            Lasso_ComputeLink(a, b, &m, &up);
            fn_8003A7FC(&neg, (MTH_tt_Vector3*)m.m[0]);
            EFF_M_VecCopy2(&sp14, (MTH_tt_Vector3*)m.m[1]);
            EFF_M_VecCopy2(&side, &neg);
            fn_80015FD4(&side, &side, ((EFLasso*)seg1d4)->width);
            EFF_M_VecCopyR(&nxt, b);
            if (first) {
                MTH_Vec3Add(&q[0], &cur, &side);
                fn_80010CE0(&q[1], &cur, &side);
                MTH_Vec3Add(&q[2], &nxt, &side);
                fn_80010CE0(&q[3], &nxt, &side);
                uv[0].u = 1.0f; uv[0].v = 0.0f;
                uv[1].u = 0.0f; uv[1].v = 0.0f;
                uv[2].u = 1.0f; uv[2].v = vs * (float)(i + 1);
                uv[3].u = 0.0f; uv[3].v = vs * (float)(i + 1);
                EFF_M_VecCopyR((MTH_tt_Vector3*)data.pos, &q[0]);
                ((K3D_geometric_tt_UV_*)data.uv)[0] = uv[0];
                ((unsigned long*)data.col)[0] = col;
                EFF_M_VecCopyR((MTH_tt_Vector3*)data.pos + 1, &q[1]);
                ((K3D_geometric_tt_UV_*)data.uv)[1] = uv[1];
                ((unsigned long*)data.col)[1] = col;
                EFF_M_VecCopyR((MTH_tt_Vector3*)data.pos + 2, &q[2]);
                ((K3D_geometric_tt_UV_*)data.uv)[2] = uv[2];
                ((unsigned long*)data.col)[2] = col;
                EFF_M_VecCopyR((MTH_tt_Vector3*)data.pos + 3, &q[3]);
                ((K3D_geometric_tt_UV_*)data.uv)[3] = uv[3];
                ((unsigned long*)data.col)[3] = col;
                first = false;
                data.pos = (char*)data.pos + 0x30;
                data.uv = (char*)data.uv + 0x20;
                data.col = (char*)data.col + 0x10;
            } else {
                MTH_Vec3Add(&q[0], &nxt, &side);
                fn_80010CE0(&q[1], &nxt, &side);
                uv[0].u = 1.0f; uv[0].v = vs * (float)(i + 1);
                uv[1].u = 0.0f; uv[1].v = vs * (float)(i + 1);
                EFF_M_VecCopyR((MTH_tt_Vector3*)data.pos, &q[0]);
                ((K3D_geometric_tt_UV_*)data.uv)[0] = uv[0];
                ((unsigned long*)data.col)[0] = col;
                EFF_M_VecCopyR((MTH_tt_Vector3*)data.pos + 1, &q[1]);
                ((K3D_geometric_tt_UV_*)data.uv)[1] = uv[1];
                ((unsigned long*)data.col)[1] = col;
                data.pos = (char*)data.pos + 0x18;
                data.uv = (char*)data.uv + 0x10;
                data.col = (char*)data.col + 0x8;
            }
            a = b;
        }
    }
    return true;
}

// Flare description (K3D_EFFects::seg1d4 for primitive kind 4).
struct EFFlare {
    MTH_tt_Vector3 pos;               // 0x00 flare center
    MTH_tt_Vector3 axis;              // 0x0c flare normal (oriented flares)
    float size;                       // 0x18 half size
    float kmax;                       // 0x1c clamp of 1 + dot(axis, view dir)
    float dist;                       // 0x20 offset along the axis / toward the camera
    float stretch;                    // 0x24
    float bend;                       // 0x28
    float arc;                        // 0x2c half angle of the fan (radians)
    unsigned char flags;              // 0x30 bit 0 stretch, bit 1 back-face fix, bit 3 axis from the owner matrix
    unsigned char oriented;           // 0x31
    unsigned char count;              // 0x32 fan segment count
    char p33[0x38 - 0x33];
    unsigned long col;                // 0x38 color word
};
struct K3D_IndexBuffer { char p0[0xc]; unsigned long size; };   // 0x0c index size in bytes (1, 2, 4)
extern char lbl_8054E0C0;               // one-time init flag of the flare vertex-buffer descriptor
extern char lbl_804C15E8[0x34];         // static K3D_VertexBuffer_S descriptor of the flares
extern "C" void fn_8001594C(MTH_tt_Vector3* v);     // MTH_Vec3Zero

// f32_OptCos / f32_OptSin: quadrant-folded polynomial approximations on [0, 2pi), inlined in the target (written
// as macros here: the check compiler does not expand the branchy inline functions).
#define EFF_OPTCOS(r, x) {                                                                                  \
    float _t; float _pi = 3.1415927f; float _one = 1.0f; float _d = 0.4967f; float _c = 0.03705f;           \
    if ((x) <= _pi) {                                                                                       \
        if ((x) <= 1.5707964f) {                                                                            \
            _t = (x) * (x);                                                                                 \
            r = ((_c * _t) - _d) * _t + _one;                                                               \
        } else {                                                                                            \
            _t = 1.5707964f - ((x) - 1.5707964f);                                                           \
            _t = _t * _t;                                                                                   \
            r = ((_c * _t) - _d) * _t + _one;                                                               \
            r = -r;                                                                                         \
        }                                                                                                   \
    } else if ((x) < 4.712389f) {                                                                           \
        _t = (x) - _pi;                                                                                     \
        _t = _t * _t;                                                                                       \
        r = ((_c * _t) - _d) * _t + _one;                                                                   \
        r = -r;                                                                                             \
    } else {                                                                                                \
        _t = 1.5707964f - ((x) - 4.712389f);                                                                \
        _t = _t * _t;                                                                                       \
        r = ((_c * _t) - _d) * _t + _one;                                                                   \
    } }
#define EFF_OPTSIN(r, x) {                                                                                  \
    float _t; float _pi = 3.1415927f; float _one = 1.0f; float _d = 0.16605f; float _c = 0.00761f;          \
    if ((x) <= _pi) {                                                                                       \
        if ((x) <= 1.5707964f) {                                                                            \
            _t = (x) * (x);                                                                                 \
            r = ((((_c * _t) - _d) * _t) + _one) * (x);                                                     \
        } else {                                                                                            \
            _t = 1.5707964f - ((x) - 1.5707964f);                                                           \
            r = ((((_c * (_t * _t)) - _d) * (_t * _t)) + _one) * _t;                                        \
        }                                                                                                   \
    } else if ((x) < 4.712389f) {                                                                           \
        _t = (x) - _pi;                                                                                     \
        r = ((((_c * (_t * _t)) - _d) * (_t * _t)) + _one) * _t;                                            \
        r = -r;                                                                                             \
    } else {                                                                                                \
        _t = 1.5707964f - ((x) - 4.712389f);                                                                \
        r = ((((_c * (_t * _t)) - _d) * (_t * _t)) + _one) * _t;                                            \
        r = -r;                                                                                             \
    } }

// 0x802432BC Flare_FillVertexBuffer: camera-facing (or axis-oriented) flare quad. Oriented flares with count > 1
// add a fan of count arc vertices (cos/sin of -arc .. +arc) and optionally a back vertex; stretched flares
// (flags bit 0) split the quad into 6 vertices. Writes its own index buffer (1/2/4-byte indices).
// NONMATCHING: 96.1% logic verified block by block; the two sin/cos x^4 coefficients are hoisted out of the fan loop
// here (target reloads them per iteration), register allocation
bool K3D_EFFects::Flare_FillVertexBuffer() {
    K3D_geometric_tt_UV_ uv[4];
    MTH_tt_Vector3 tmp, dir, sp6c, center, up, down, sp3c, side, sp24, sp18;
    EFF_p_VBdata data;
    void* ip;
    float k = 0.0f;
    if (!lbl_8054E0C0) {
        fn_8024420C(lbl_804C15E8);
        lbl_8054E0C0 = 1;
    }
    EFFlare* s = (EFFlare*)seg1d4;
    char* cam = (char*)lbl_8054E178 + 0x250;
    if (s->flags & 8) EFF_M_VecCopyR(&s->axis, (MTH_tt_Vector3*)((char*)EF_PTR(this, 0x1dc) + 0x50));
    unsigned long col = s->col;
    float size = s->size;
    if (s->count == 0) s->count = 1;
    fn_80010CE0(&sp6c, &((EFFlare*)seg1d4)->pos, (MTH_tt_Vector3*)(cam + 0x30));
    long extra = 0;
    fn_80033584(&dir, &sp6c);
    s = (EFFlare*)seg1d4;
    if (s->oriented == 0) {
        fn_80015FD4(&center, &dir, -s->dist);
        fn_80015FD4(&side, (MTH_tt_Vector3*)(cam + 0x10), size);
        fn_80015FD4(&up, (MTH_tt_Vector3*)cam, size);
        fn_8003A7FC(&down, &up);
    } else {
        MTH_Vec3CrossProduct(&sp6c, &s->axis, &dir);
        fn_80033584(&sp6c, &sp6c);
        fn_80015FD4(&side, &sp6c, size);
        MTH_Vec3CrossProduct(&up, &((EFFlare*)seg1d4)->axis, &side);
        fn_8003A7FC(&down, &up);
        s = (EFFlare*)seg1d4;
        fn_80015FD4(&center, &s->axis, s->dist);
        k = 1.0f + MTH_f32_Vec3DotProduct(&((EFFlare*)seg1d4)->axis, &dir);
        s = (EFFlare*)seg1d4;
        float k0 = k;
        if (k > s->kmax) k = s->kmax;
        if (s->flags & 1) {
            fn_80015FD4(&center, &s->axis, k);
            MTH_Vec3AddScale(&up, &up, &center, -((EFFlare*)seg1d4)->stretch);
            s = (EFFlare*)seg1d4;
            fn_80015FD4(&center, &s->axis, s->dist);
        } else {
            fn_80015FD4(&center, &s->axis, k * s->dist);
            MTH_Vec3AddScale(&up, &up, &center, -((EFFlare*)seg1d4)->stretch);
        }
        s = (EFFlare*)seg1d4;
        MTH_Vec3AddScale(&down, &down, &s->axis, s->bend * (k * size));
        if (MTH_f32_Vec3DotProduct(&up, &dir) > 0.0f) {
            register MTH_tt_Vector3* _v = &side;
            register float _t;
            side.z = -side.z;
            asm {
                psq_l _t, 0(_v), 0, 0
                ps_neg _t, _t
                psq_st _t, 0(_v), 0, 0
            }
        }
        s = (EFFlare*)seg1d4;
        if ((s->flags & 2) && k0 > 1.0f) {
            MTH_Vec3CrossProduct(&sp3c, &sp6c, &s->axis);
            fn_80015FD4(&sp3c, &sp3c, size);
            fn_80010CE0(&sp24, &sp3c, &up);
            MTH_Vec3CrossProduct(&sp18, &side, &sp24);
            if (MTH_f32_Vec3DotProduct(&sp18, &dir) < 0.0f) {
                extra = 1;
                fn_80010CE0(&sp24, &up, &down);
                MTH_Vec3CrossProduct(&sp18, &side, &sp24);
                if (MTH_f32_Vec3DotProduct(&sp18, &dir) < 0.0f) fn_8001594C(&up);
                else fn_8001594C(&down);
            }
        }
    }
    MTH_Vec3Add(&center, &center, &((EFFlare*)seg1d4)->pos);
    K3D_IndexBuffer* ib = *(K3D_IndexBuffer**)EF_PTR(ib1cc, 0xc);
    idx1d0->idx = h1f4;
    uv[0].u = 0.0f; uv[0].v = 0.0f;
    uv[1].u = 1.0f; uv[1].v = 0.0f;
    uv[2].u = 1.0f; uv[2].v = 1.0f;
    uv[3].u = 0.0f; uv[3].v = 1.0f;
    s = (EFFlare*)seg1d4;
    unsigned long fmt = n1e8 < 0x100 ? 1 : 2;
    if (s->oriented != 0 && s->count > 1) {
        n1e4 = extra + s->count + 3;
        long tri = extra + 2;
        n1e0 = 1;
        n1ec = tri * s->count;
        n1e8 = s->count * (tri * 3);
        if (!LockVertexBuffer((K3D_VertexBuffer_S*)lbl_804C15E8, &data)) return false;
        SetIndexInfo(((K3D_VertexBufferManager_WII*)EF_PTR(lbl_8054E178, 0x8e0))->u_LockIndexBufferShared(n1e8, fmt, ib, &ip));
        s = (EFFlare*)seg1d4;
        float step = (2.0f * s->arc) / (float)(s->count - 1);
        float a = -s->arc;
        fn_80015FD4(&sp6c, &sp6c, s->bend * (k * size));
        long i;
        for (i = 0; i < ((EFFlare*)seg1d4)->count; i++) {
            float c;
            EFF_OPTCOS(c, a);
            MTH_Vec3AddScale(&tmp, &center, &down, c);
            EFF_OPTSIN(c, a);
            MTH_Vec3AddScale((MTH_tt_Vector3*)data.pos + (i + 3), &tmp, &sp6c, c);
            ((unsigned long*)data.col)[i + 3] = col;
            ((K3D_geometric_tt_UV_*)data.uv)[i + 3] = uv[3];
            switch (ib->size) {
            case 1:
                ((unsigned char*)ip)[i * 6 + 0] = 0;
                ((unsigned char*)ip)[i * 6 + 1] = 1;
                ((unsigned char*)ip)[i * 6 + 2] = 2;
                ((unsigned char*)ip)[i * 6 + 3] = 2;
                ((unsigned char*)ip)[i * 6 + 4] = (unsigned char)(i + 3);
                ((unsigned char*)ip)[i * 6 + 5] = 0;
                break;
            case 2:
                ((unsigned short*)ip)[i * 6 + 0] = 0;
                ((unsigned short*)ip)[i * 6 + 1] = 1;
                ((unsigned short*)ip)[i * 6 + 2] = 2;
                ((unsigned short*)ip)[i * 6 + 3] = 2;
                ((unsigned short*)ip)[i * 6 + 4] = (unsigned short)(i + 3);
                ((unsigned short*)ip)[i * 6 + 5] = 0;
                break;
            case 4:
                ((unsigned long*)ip)[i * 6 + 0] = 0;
                ((unsigned long*)ip)[i * 6 + 1] = 1;
                ((unsigned long*)ip)[i * 6 + 2] = 2;
                ((unsigned long*)ip)[i * 6 + 3] = 2;
                ((unsigned long*)ip)[i * 6 + 4] = i + 3;
                ((unsigned long*)ip)[i * 6 + 5] = 0;
                break;
            }
            a += step;
        }
        if (extra) {
            MTH_Vec3Add((MTH_tt_Vector3*)data.pos + (((EFFlare*)seg1d4)->count + 3), &center, &sp3c);
            ((unsigned long*)data.col)[((EFFlare*)seg1d4)->count + 3] = col;
            ((K3D_geometric_tt_UV_*)data.uv)[((EFFlare*)seg1d4)->count + 3] = uv[3];
            switch (ib->size) {
            case 1:
                for (i = 0; i < ((EFFlare*)seg1d4)->count; i++) {
                    ((unsigned char*)ip)[(i + ((EFFlare*)seg1d4)->count * 2) * 3 + 0] = 2;
                    ((unsigned char*)ip)[(i + ((EFFlare*)seg1d4)->count * 2) * 3 + 1] = (unsigned char)(((EFFlare*)seg1d4)->count + 3);
                    ((unsigned char*)ip)[(i + ((EFFlare*)seg1d4)->count * 2) * 3 + 2] = 0;
                }
                break;
            case 2:
                for (i = 0; i < ((EFFlare*)seg1d4)->count; i++) {
                    ((unsigned short*)ip)[(i + ((EFFlare*)seg1d4)->count * 2) * 3 + 0] = 2;
                    ((unsigned short*)ip)[(i + ((EFFlare*)seg1d4)->count * 2) * 3 + 1] = (unsigned short)(((EFFlare*)seg1d4)->count + 3);
                    ((unsigned short*)ip)[(i + ((EFFlare*)seg1d4)->count * 2) * 3 + 2] = 0;
                }
                break;
            case 4:
                for (i = 0; i < ((EFFlare*)seg1d4)->count; i++) {
                    ((unsigned long*)ip)[(i + ((EFFlare*)seg1d4)->count * 2) * 3 + 0] = 2;
                    ((unsigned long*)ip)[(i + ((EFFlare*)seg1d4)->count * 2) * 3 + 1] = ((EFFlare*)seg1d4)->count + 3;
                    ((unsigned long*)ip)[(i + ((EFFlare*)seg1d4)->count * 2) * 3 + 2] = 0;
                }
                break;
            }
        }
    } else if ((s->flags & 1) && k * s->stretch > s->dist) {
        n1e4 = 6;
        n1ec = 4;
        n1e0 = 1;
        n1e8 = 12;
        if (!LockVertexBuffer((K3D_VertexBuffer_S*)lbl_804C15E8, &data)) return false;
        SetIndexInfo(((K3D_VertexBufferManager_WII*)EF_PTR(lbl_8054E178, 0x8e0))->u_LockIndexBufferShared(n1e8, fmt, ib, &ip));
        s = (EFFlare*)seg1d4;
        float t = s->dist / (k * s->stretch);
        fn_80015FD4(&dir, &side, 1.0f - t);
        MTH_Vec3Add((MTH_tt_Vector3*)data.pos + 3, &center, &down);
        MTH_Vec3AddScale(&tmp, &center, &up, t);
        EFF_M_VecCopyR((MTH_tt_Vector3*)data.pos + 4, &tmp);
        fn_80010CE0((MTH_tt_Vector3*)data.pos + 5, &tmp, &dir);
        MTH_Vec3Add((MTH_tt_Vector3*)data.pos + 4, (MTH_tt_Vector3*)data.pos + 4, &dir);
        s = (EFFlare*)seg1d4;
        fn_80015FD4(&dir, &s->axis, k * s->stretch - s->dist);
        MTH_Vec3Add(&up, &up, &dir);
        ((unsigned long*)data.col)[3] = col;
        ((unsigned long*)data.col)[4] = col;
        ((K3D_geometric_tt_UV_*)data.uv)[4].u = t;
        ((K3D_geometric_tt_UV_*)data.uv)[4].v = 0.0f;
        ((K3D_geometric_tt_UV_*)data.uv)[5].u = 1.0f;
        ((K3D_geometric_tt_UV_*)data.uv)[5].v = 1.0f - t;
        switch (ib->size) {
        case 1:
            ((unsigned char*)ip)[0] = 0;
            ((unsigned char*)ip)[1] = 4;
            ((unsigned char*)ip)[2] = 2;
            ((unsigned char*)ip)[3] = 4;
            ((unsigned char*)ip)[4] = 5;
            ((unsigned char*)ip)[5] = 2;
            ((unsigned char*)ip)[6] = 4;
            ((unsigned char*)ip)[7] = 1;
            ((unsigned char*)ip)[8] = 5;
            ((unsigned char*)ip)[9] = 2;
            ((unsigned char*)ip)[10] = 3;
            ((unsigned char*)ip)[11] = 0;
            break;
        case 2:
            ((unsigned short*)ip)[0] = 0;
            ((unsigned short*)ip)[1] = 4;
            ((unsigned short*)ip)[2] = 2;
            ((unsigned short*)ip)[3] = 4;
            ((unsigned short*)ip)[4] = 5;
            ((unsigned short*)ip)[5] = 2;
            ((unsigned short*)ip)[6] = 4;
            ((unsigned short*)ip)[7] = 1;
            ((unsigned short*)ip)[8] = 5;
            ((unsigned short*)ip)[9] = 2;
            ((unsigned short*)ip)[10] = 3;
            ((unsigned short*)ip)[11] = 0;
            break;
        case 4:
            ((unsigned long*)ip)[0] = 0;
            ((unsigned long*)ip)[1] = 4;
            ((unsigned long*)ip)[2] = 2;
            ((unsigned long*)ip)[3] = 4;
            ((unsigned long*)ip)[4] = 5;
            ((unsigned long*)ip)[5] = 2;
            ((unsigned long*)ip)[6] = 4;
            ((unsigned long*)ip)[7] = 1;
            ((unsigned long*)ip)[8] = 5;
            ((unsigned long*)ip)[9] = 2;
            ((unsigned long*)ip)[10] = 3;
            ((unsigned long*)ip)[11] = 0;
            break;
        }
    } else {
        n1e4 = 4;
        n1ec = 2;
        n1e0 = 1;
        n1e8 = 6;
        if (!LockVertexBuffer((K3D_VertexBuffer_S*)lbl_804C15E8, &data)) return false;
        SetIndexInfo(((K3D_VertexBufferManager_WII*)EF_PTR(lbl_8054E178, 0x8e0))->u_LockIndexBufferShared(n1e8, fmt, ib, &ip));
        MTH_Vec3Add((MTH_tt_Vector3*)data.pos + 3, &center, &down);
        ((unsigned long*)data.col)[3] = col;
        switch (ib->size) {
        case 1:
            ((unsigned char*)ip)[0] = 0;
            ((unsigned char*)ip)[1] = 1;
            ((unsigned char*)ip)[2] = 2;
            ((unsigned char*)ip)[3] = 2;
            ((unsigned char*)ip)[4] = 3;
            ((unsigned char*)ip)[5] = 0;
            ((unsigned char*)ip)[6] = 2;
            ((unsigned char*)ip)[7] = 4;
            ((unsigned char*)ip)[8] = 0;
            break;
        case 2:
            ((unsigned short*)ip)[0] = 0;
            ((unsigned short*)ip)[1] = 1;
            ((unsigned short*)ip)[2] = 2;
            ((unsigned short*)ip)[3] = 2;
            ((unsigned short*)ip)[4] = 3;
            ((unsigned short*)ip)[5] = 0;
            ((unsigned short*)ip)[6] = 2;
            ((unsigned short*)ip)[7] = 4;
            ((unsigned short*)ip)[8] = 0;
            break;
        case 4:
            ((unsigned long*)ip)[0] = 0;
            ((unsigned long*)ip)[1] = 1;
            ((unsigned long*)ip)[2] = 2;
            ((unsigned long*)ip)[3] = 2;
            ((unsigned long*)ip)[4] = 3;
            ((unsigned long*)ip)[5] = 0;
            ((unsigned long*)ip)[6] = 2;
            ((unsigned long*)ip)[7] = 4;
            ((unsigned long*)ip)[8] = 0;
            break;
        }
    }
    ((K3D_geometric_tt_UV_*)data.uv)[0] = uv[0];
    ((K3D_geometric_tt_UV_*)data.uv)[1] = uv[1];
    ((K3D_geometric_tt_UV_*)data.uv)[2] = uv[2];
    ((K3D_geometric_tt_UV_*)data.uv)[3] = uv[3];
    MTH_Vec3Add((MTH_tt_Vector3*)data.pos, &center, &side);
    MTH_Vec3Add((MTH_tt_Vector3*)data.pos + 1, &center, &up);
    fn_80010CE0((MTH_tt_Vector3*)data.pos + 2, &center, &side);
    ((unsigned long*)data.col)[0] = col;
    ((unsigned long*)data.col)[1] = col;
    ((unsigned long*)data.col)[2] = col;
    fn_80242958(this, (K3D_VertexBuffer_S*)lbl_804C15E8);
    return true;
}

// 0x8024420C K3D_VertexBuffer_S::K3D_VertexBuffer_S (inferred): zero the 0x34-byte descriptor.
extern "C" void* fn_8024420C(void* p) {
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
    return p;
}

// Curve description (K3D_EFFects::seg1d4 for primitive kind 3).
struct EFCurvePt { float ang; float rad; float t; };   // twist angle, twist radius, position along start -> end
struct EFCurve {
    char p0[0x8];
    EFCurvePt* pts;                   // 0x08 n0c intermediate points
    unsigned long n0c;                // 0x0c
    unsigned long col;                // 0x10 color word
    unsigned long flags;              // 0x14 bit 0: u = point t instead of the point index
    char p18[0x1c - 0x18];
    float width;                      // 0x1c half width
    MTH_tt_Vector3 start;             // 0x20
    MTH_tt_Vector3 end;               // 0x2c
    MTH_tt_Vector3 up;                // 0x38
};

// OptCosSin_0_2pi constants (paired-single sin/cos on [0, 2pi)).
static const float sEF_Sgn1[2] = {1.0f, -1.0f};
static const float sEF_Sgn2[2] = {-1.0f, 1.0f};
static const float sEF_Lim[2] = {3.1415927f, 1.5707964f};
static const float sEF_Hi[2] = {0.00761f, 0.03705f};
static const float sEF_Lo[2] = {0.16605f, 0.4967f};
static const float sEF_One = 1.0f;
static const float sEF_MOne = -1.0f;
static const float sEF_Pi = 3.1415927f;
static const float sEF_HalfPi = 1.5707964f;
static const float sEF_3HalfPi[2] = {4.712389f, 0.0f};

// 0x80244248 (unnamed, K3D_EFFects curve fill): camera-facing ribbon from start to end through the n0c points; each
// point sits at start + t * (end - start), displaced by rad * (cos(ang) * side + sin(ang) * up) (paired-single
// OptCosSin_0_2pi). Emits two vertices per point (+-width along the camera-facing side vector).
// NONMATCHING: 97.9% logic verified block by block; register allocation of the loop pointers / hoisted addresses
extern "C" bool fn_80244248(K3D_EFFects* self, EFF_p_VBdata* data) {
    register const float* pa;
    register const float* pb;
    register const float* pc;
    EFCurve* s = (EFCurve*)self->seg1d4;
    char* root = (char*)lbl_8054E178;
    K3D_geometric_tt_UV_ uv[4];
    MTH_tt_Vector3 q[2];
    MTH_tt_Vector3 side, dir, sp20, sp14, sp8;
    if (s->pts == 0) return false;
    fn_80010CE0(&dir, &s->end, &s->start);
    MTH_Vec3CrossProduct(&sp20, &((EFCurve*)self->seg1d4)->up, &dir);
    fn_80033584(&sp20, &sp20);
    fn_80010CE0(&sp14, (MTH_tt_Vector3*)(root + 0x280), &((EFCurve*)self->seg1d4)->start);
    s = (EFCurve*)self->seg1d4;
    fn_80010CE0(&sp8, &s->end, &s->start);
    float den = MTH_f32_Vec3DotProduct(&sp8, &sp8);
    float t = MTH_f32_Vec3DotProduct(&sp14, &sp8) / den;
    if (t < 0.0f) {
        EFF_M_VecCopyR(&sp14, &((EFCurve*)self->seg1d4)->start);
    } else if (t > 1.0f) {
        EFF_M_VecCopyR(&sp14, &((EFCurve*)self->seg1d4)->end);
    } else {
        MTH_Vec3AddScale(&sp14, &((EFCurve*)self->seg1d4)->start, &sp8, t);
    }
    fn_80010CE0(&sp14, &sp14, (MTH_tt_Vector3*)(root + 0x280));
    MTH_Vec3CrossProduct(&side, &dir, &sp14);
    if (MTH_b_Vec3Null(&side)) {
        s = (EFCurve*)self->seg1d4;
        fn_80015FD4(&side, &s->up, s->width);
    } else {
        fn_80033584(&side, &side);
        s = (EFCurve*)self->seg1d4;
        fn_80015FD4(&side, &side, s->width);
    }
    MTH_tt_Vector3* cur = &sp14;
    MTH_tt_Vector3* other = &sp8;
    MTH_tt_Vector3* prev = &((EFCurve*)self->seg1d4)->start;
    unsigned long col;
    pa = sEF_Lim;
    pb = sEF_Hi;
    pc = sEF_Lo;
    unsigned long n;
    for (unsigned long i = 0; i <= (n = (s = (EFCurve*)self->seg1d4)->n0c); i++) {
        if (i < n) {
            MTH_Vec3AddScale(cur, &s->start, &dir, s->pts[i].t);
            EFCurvePt* p = &((EFCurve*)self->seg1d4)->pts[i];
            float ang = p->ang;
            long n = (long)(ang / 6.2831855f);
            n = ang >= 0.0f ? n : n - 1;
            register float x = ang - 6.2831855f * (float)n;
            if (x <= 0.0f || x >= 6.2831855f) x = 0.0f;
            register double pr, hi, lo, xx;
            asm {
                ps_merge00 xx, x, x
                psq_l pr, 0(pa), 0, 0
                psq_l hi, 0(pb), 0, 0
                psq_l lo, 0(pc), 0, 0
                ps_cmpu0 cr0, xx, pr
                lfs f30, sEF_One
                bgt gt_pi
                ps_cmpu1 cr1, xx, pr
                bgt cr1, gt_halfpi
                ps_mul pr, xx, xx
                ps_msub hi, hi, pr, lo
                ps_madd pr, hi, pr, f30
                ps_mul hi, pr, xx
                ps_merge01 hi, hi, pr
                b done
            gt_halfpi:
                lfs pr, sEF_HalfPi
                la r7, sEF_Sgn1
                ps_sub xx, xx, pr
                ps_sub xx, pr, xx
                ps_mul pr, xx, xx
                ps_msub hi, hi, pr, lo
                psq_l lo, 0(r7), 0, 0
                ps_madd pr, hi, pr, f30
                ps_mul hi, pr, xx
                ps_merge01 hi, hi, pr
                ps_mul hi, hi, lo
                b done
            gt_pi:
                lfs pr, sEF_3HalfPi
                ps_cmpu0 cr0, xx, pr
                bgt gt_3halfpi
                lfs pr, sEF_Pi
                ps_sub xx, xx, pr
                ps_mul pr, xx, xx
                ps_msub hi, hi, pr, lo
                lfs lo, sEF_MOne
                ps_madd pr, hi, pr, f30
                ps_mul hi, pr, xx
                ps_merge01 hi, hi, pr
                ps_mul hi, hi, lo
                b done
            gt_3halfpi:
                ps_sub xx, xx, pr
                lfs pr, sEF_HalfPi
                la r7, sEF_Sgn2
                ps_sub xx, pr, xx
                ps_mul pr, xx, xx
                ps_msub hi, hi, pr, lo
                psq_l lo, 0(r7), 0, 0
                ps_madd pr, hi, pr, f30
                ps_mul hi, pr, xx
                ps_merge01 hi, hi, pr
                ps_mul hi, hi, lo
            done:
                ps_merge10 xx, hi, hi
            }
            MTH_Vec3AddScale(cur, cur, &sp20, (float)xx * p->rad);
            s = (EFCurve*)self->seg1d4;
            MTH_Vec3AddScale(cur, cur, &s->up, (float)hi * s->pts[i].rad);
        } else {
            cur = &s->end;
        }
        MTH_Vec3Add(&q[0], prev, &side);
        fn_80010CE0(&q[1], prev, &side);
        if (i == 0) {
            uv[0].u = 0.0f; uv[0].v = 0.0f;
            col = 0;
            uv[1].u = 0.0f; uv[1].v = 1.0f;
        } else {
            s = (EFCurve*)self->seg1d4;
            if (s->flags & 1) {
                uv[0].u = s->pts[i - 1].t; uv[0].v = 0.0f;
                uv[1].u = s->pts[i - 1].t; uv[1].v = 1.0f;
            } else {
                uv[0].u = (float)i; uv[0].v = 0.0f;
                uv[1].u = (float)i; uv[1].v = 1.0f;
            }
            col = ((EFCurve*)self->seg1d4)->col;
        }
        prev = cur;
        cur = other;
        other = prev;
        EFF_M_VecCopyR((MTH_tt_Vector3*)data->pos, &q[0]);
        ((K3D_geometric_tt_UV_*)data->uv)[0] = uv[0];
        ((unsigned long*)data->col)[0] = col;
        EFF_M_VecCopyR((MTH_tt_Vector3*)data->pos + 1, &q[1]);
        ((K3D_geometric_tt_UV_*)data->uv)[1] = uv[1];
        ((unsigned long*)data->col)[1] = col;
        data->pos = (char*)data->pos + 0x18;
        data->uv = (char*)data->uv + 0x10;
        data->col = (char*)data->col + 0x8;
    }
    MTH_Vec3Add(&q[0], prev, &side);
    fn_80010CE0(&q[1], prev, &side);
    s = (EFCurve*)self->seg1d4;
    if (s->flags & 1) {
        uv[0].u = 1.0f; uv[0].v = 0.0f;
        uv[1].u = 1.0f; uv[1].v = 1.0f;
    } else {
        uv[0].u = 1.0f + (float)s->n0c; uv[0].v = 0.0f;
        uv[1].u = 1.0f + (float)s->n0c; uv[1].v = 1.0f;
    }
    EFF_M_VecCopyR((MTH_tt_Vector3*)data->pos, &q[0]);
    ((K3D_geometric_tt_UV_*)data->uv)[0] = uv[0];
    ((unsigned long*)data->col)[0] = 0;
    EFF_M_VecCopyR((MTH_tt_Vector3*)data->pos + 1, &q[1]);
    ((K3D_geometric_tt_UV_*)data->uv)[1] = uv[1];
    ((unsigned long*)data->col)[1] = 0;
    return true;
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
extern "C" bool fn_80244A7C(K3D_EFFects* self) {
    EFF_p_VBdata data;
    bool r;
    if (!lbl_8054E0C1) {
        fn_8024420C(lbl_804C161C);
        lbl_8054E0C1 = 1;
    }
    r = false;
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

#define EFV4_(a, b, c, d) virtual void a(); virtual void b(); virtual void c(); virtual void d();
class EFRoot_vt {                     // K3D root vtable view: slot 0xD4 = index 51 (SetVertexStreams)
public:
    EFV4_(f0, f1, f2, f3) EFV4_(f4, f5, f6, f7) EFV4_(f8, f9, f10, f11) EFV4_(f12, f13, f14, f15)
    EFV4_(f16, f17, f18, f19) EFV4_(f20, f21, f22, f23) EFV4_(f24, f25, f26, f27) EFV4_(f28, f29, f30, f31)
    EFV4_(f32, f33, f34, f35) EFV4_(f36, f37, f38, f39) EFV4_(f40, f41, f42, f43) EFV4_(f44, f45, f46, f47)
    virtual void f48(); virtual void f49(); virtual void f50();
    virtual void SetVertexStreams(void* fmt, void* ib, void** bufs, long n);
};

// 0x80244B88 SetEFFectsGeometry: reset the geometry counters, rebuild the element list and hand the buffer to the
// render root's virtual slot 0xd4.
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
    ((EFRoot_vt*)lbl_8054E178)->SetVertexStreams(fmt, ib1cc, &tmp, 1);
    return true;
}
