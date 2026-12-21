// K3D 2D renderer, 0x8027B918-0x8027D688: render-group lookup by material, group reset, the double-buffer swap,
// the splash-texture state machine (SplashTexture_*) and its loader. Layout of K3D_2DRenderer follows
// render_80279ABC.cpp; the splash fields at 0x00-0x28 and the state at 0x128 are shared with render_8027D688.cpp.
#include "LyN/lyn.h"

extern void* lbl_8054E178;                     // K3D state object
extern char lbl_804A807C[0x480];               // K3D heap manager
extern void* lbl_8054E1C8;                     // object reset by StartObject
extern float lbl_8054DBB8;                     // per-frame splash time step (runtime value)
extern float lbl_8054DBBC;                     // frame timer (runtime value)
extern float lbl_8054F8B0;                     // 0.005f

#define SPLASH_BUSY (*(unsigned long*)((char*)lbl_8054E178 + 0x1AABC))

extern "C" void fn_800D196C(const char* fmt, ...);             // error report
extern "C" void fn_800068C0(const char* fmt, ...);             // print
extern "C" const char* fn_80229E98();                           // class name of the SimpleSprite family
extern "C" void fn_800403C4(void* heap, void* p);               // heap free
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long flags);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* fn_8003C164(char* d, const char* s, unsigned long n);
extern "C" int fn_8003C908(char* d, unsigned long n, const char* fmt, ...);
extern "C" void* fn_8003D048(char* name, unsigned long flags);
struct DDA_R_ { void* a; unsigned long b; };
extern "C" DDA_R_ fn_8003DDA4(void* p);
struct i64_ { unsigned long hi; unsigned long lo; };             // 64-bit file position, passed by value
extern "C" void fn_8003DA60(void* obj, i64_ pos, void* buf, unsigned long size, void* cb, void* user);
extern "C" long fn_8027368C(long a, unsigned long b, void* cb, void* user);
extern "C" void fn_80273738();
extern "C" void fn_80006778(long a, float f1, float f2, float f3, float f4);
extern "C" void fn_8033D240(long a);
extern "C" void fn_80017540(MTH_tt_Vector3* out, float x, float y, float z);
extern "C" void fn_8027D568(void* a, unsigned long* p);
extern "C" void fn_8027D688(void* self);
extern "C" void fn_8027D718(void* self);
extern "C" void fn_8027D788(void* self, unsigned char alpha);
void WGL_WaitDrawSync();
struct K3D_2DRenderer;
extern "C" long fn_8027D574(K3D_2DRenderer* self, const char* name);
extern "C" void* fn_8027CEC8(K3D_2DRenderer* self, unsigned long size);
extern "C" void fn_8027CBA4(K3D_2DRenderer* self);
extern "C" void fn_8027CB30(K3D_2DRenderer* self);
extern "C" void fn_8027CEA8(K3D_2DRenderer* self);
extern "C" void* fn_8027D680(K3D_2DRenderer* self);
extern "C" void fn_8027C93C(K3D_2DRenderer* self, unsigned long unused, long a, long b);
extern "C" void fn_8027B684(K3D_2DRenderer* self, unsigned short flags);
int STD_strncmp(const char* a, const char* b, int n);

// K3D root object (lbl_8054E178) virtuals: slot 0x24 (vf7) and slot 0xD4 (vertex streams: format, index owner,
// buffer array, count).
#define VF4_(a, b, c, d) virtual void a(); virtual void b(); virtual void c(); virtual void d();
struct K3D_VidRoot_ {
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7(long a, long b);
    VF4_(vf8, vf9, vf10, vf11) VF4_(vf12, vf13, vf14, vf15) VF4_(vf16, vf17, vf18, vf19)
    VF4_(vf20, vf21, vf22, vf23) VF4_(vf24, vf25, vf26, vf27) VF4_(vf28, vf29, vf30, vf31)
    VF4_(vf32, vf33, vf34, vf35) VF4_(vf36, vf37, vf38, vf39) VF4_(vf40, vf41, vf42, vf43)
    VF4_(vf44, vf45, vf46, vf47) virtual void vf48(); virtual void vf49(); virtual void vf50();
    virtual void SetVertexStreams(void* fmt, void* dum, void** bufs, long n);   // 0xD4
};
// K3D_2DRenderer virtuals: slot 0x0C (flush of the sprite list), slot 0x10 (SetMask).
struct K3D_2DRendererV_ {
    virtual void v0();
    virtual void Flush();
    virtual void SetMaskV(unsigned short mode, unsigned long flag);
};
// The 2D renderer's K3D_material_SimpleSprite: per-group state fields, slot 0x1C begins / 0x20 ends the draw.
struct K3D_2DMat_ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Begin();        // 0x1C
    virtual void End();          // 0x20
    char p04[0x3c - 4];
    unsigned long u3c;           // 0x3C
    char p40[0x16c - 0x40];
    unsigned long u16c;          // 0x16C texture
    unsigned long u170;          // 0x170 second texture
    unsigned long u174;          // 0x174 has texture
    unsigned long u178;          // 0x178 has second texture
    char p17c[0x190 - 0x17c];
    unsigned long u190;          // 0x190
    unsigned char b194;          // 0x194
    unsigned char b195;          // 0x195
};
// Draw range record of the index-buffer owner (+0x08 table, 0x10 bytes each).
struct K3D_2DRange_ { char p0[4]; unsigned short start; unsigned short count; char p8[8]; };
#define K3D_M_Matrix44Identity(mat) { register float* _m = (float*)(mat); register float _t, _z, _o; _o = 1.0f; _z = 0.0f;     asm { psq_st _z, 0x8(_m), 0, 0; ps_merge00 _t, _z, _o; ps_merge00 _o, _o, _z; psq_st _z, 0x18(_m), 0, 0;           psq_st _o, 0x0(_m), 0, 0; psq_st _t, 0x10(_m), 0, 0; psq_st _z, 0x20(_m), 0, 0; psq_st _o, 0x28(_m), 0, 0;           psq_st _z, 0x30(_m), 0, 0; psq_st _t, 0x38(_m), 0, 0 } }

// Group record (0x28 bytes) of the 2D renderer render-state table.
struct K3D_2DGroup {
    unsigned long used;          // 0x00
    long id;                     // 0x04
    unsigned long u8;            // 0x08
    unsigned long ulC;           // 0x0C material
    unsigned short h10;          // 0x10 font / sprite index
    char p12[2];
    unsigned long a14;           // 0x14
    unsigned long b18;           // 0x18
    unsigned long c1c;           // 0x1C
    unsigned short d20;          // 0x20 mode bits (0x101 for a new group)
    unsigned short e22;          // 0x22
    unsigned short f24;          // 0x24 flags (fl)
    char p26[2];
};

struct K3D_HW_ { char pad[0x178]; unsigned long flags; };
struct K3D_VertexFormat;
struct K3D_VertexFormatManager { K3D_VertexFormat* GetVertexFormat(unsigned long kind); };
struct K3D_RenderContext { void SetView(const MTH_tt_Matrix44& m); void SetProj(const MTH_tt_Matrix44& a, const MTH_tt_Matrix44& b); };
extern MTH_tt_Matrix44 MTH_gt_Matrix44Identity;
extern "C" K3D_RenderContext* fn_802831A8(void* k3d);
extern "C" void fn_80282BE8(void* k3d, MTH_tt_Matrix44* a, MTH_tt_Matrix44* b, long c);
extern "C" void fn_8028329C(void* k3d);
extern "C" void fn_80298524(void* k3d, const MTH_tt_Matrix44* m);
extern "C" void fn_80283304(void* k3d);
extern "C" void fn_80283260(void* k3d);
struct K3D_texture;
struct K3D_material;
struct MTH_tt_Vector4 { float x, y, z, w; };
struct K3D_geometric_tt_UV_ { float u, v; K3D_geometric_tt_UV_& operator=(const K3D_geometric_tt_UV_& o); };
// Sprite / quad record of the 2D renderer (0x34 bytes).
struct K3D_2DQuad_ { float x, y, z; unsigned long col; unsigned long u10; float w14; float h18; float f1c; float f20; float f24; float f28; unsigned long u2c; unsigned short fl30; unsigned short line32; };
extern "C" long fn_8027B768(K3D_2DRenderer* self, unsigned long a, unsigned long b, unsigned long c, unsigned short d, unsigned short e, unsigned short f);
extern "C" void* fn_8001CBD8(void* heap, unsigned long n);

// K3D root: pending z state (flushed by fn_8020A740 when dirty).
struct K3D_S {
    char p0[0x1ae28];
    unsigned long depthDirty;    // 0x1AE28
    unsigned long depthCompare;  // 0x1AE2C
    unsigned long depthWrite;    // 0x1AE30
    unsigned long depthFunc;     // 0x1AE34
    void RSZWriteSet(unsigned long v) { depthWrite = v; depthDirty = 1; }
    void RSZCompareSet(unsigned long v) { depthCompare = v; depthDirty = 1; }
    void RSDepthFunc(long mode);
};
void WGL_SetColorUpdate(unsigned char on);
void WGL_SetAlphaUpdate(unsigned char on);
extern "C" void fn_8020A740(unsigned char a, unsigned long b, unsigned char c);
extern "C" void fn_8020B190(long a, long b, long c, long d, long e);
extern "C" void fn_8020B248(long a);
extern "C" void fn_8029B41C(void* k3d, unsigned long k);
#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define K3D_HW() (*(K3D_HW_**)((char*)lbl_8054E178 + 0x19E74))

struct K3D_2DRenderer {
    unsigned long vptr;          // 0x00
    unsigned long u04;           // 0x04 splash: 0 = ready, 1 = not found
    void* p08;                   // 0x08 splash texture (fn_8027D680)
    unsigned long u0c;           // 0x0C splash active
    void* p10;                   // 0x10 splash buffer (heap block, freed by fn_8027CEC8 / fn_8027CF6C)
    void* p14;                   // 0x14 splash texture object (fn_8003D048)
    unsigned long u18;           // 0x18 fade-out phase
    float f1c;                   // 0x1C alpha / fade value
    float f20;                   // 0x20 timer
    float f24;                   // 0x24 hold time
    char name[0x100];            // 0x28 splash name
    long state;                  // 0x128 0 idle, 1 loading, 2 named, 3 running
    char p12c[0x15c - 0x12c];
    void* m_quads;               // 0x15C sprite quad pool (0x34 bytes per quad, 0x400 quads)
    MTH_tt_Vector3 vec160;       // 0x160
    float f16c;                  // 0x16C
    unsigned long m_nSprites;    // 0x170
    float f174;                  // 0x174
    unsigned long m_flags;       // 0x178
    unsigned long m_nGroups;     // 0x17C
    K3D_2DGroup m_groups[200];   // 0x180
    K3D_2DGroup* m_cur;          // 0x20C0
    unsigned long u20c4;         // 0x20C4
    MTH_tt_Matrix44 m_2dMat;     // 0x20C8 2D (world-space sprite) matrix
    char p2108[0x216c - 0x2108];
    void* m_vb[2];               // 0x216C vertex buffers (flags 0x10 selects [1])
    void* m_dum;                 // 0x2174 DumObj (index buffer owner)
    void* m_vfmt;                // 0x2178 vertex format
    MTH_tt_Vector3* m_base;      // 0x217C vertex buffer (4 per quad)
    K3D_geometric_tt_UV_* m_2180; // 0x2180 UV buffer (4 per quad)
    unsigned long* m_2184;       // 0x2184 colour buffer (4 per quad)
    K3D_2DMat_* m_mat;           // 0x2188 K3D_material_SimpleSprite
    MTH_tt_Vector3* m_218c;      // 0x218C current quad (vertex) record
    K3D_geometric_tt_UV_* m_2190; // 0x2190 current UV record
    unsigned long* m_2194;       // 0x2194 current colour record
    char p2198[0x21a0 - 0x2198];
    unsigned long u21a0;         // 0x21A0
    unsigned long u21a4;         // 0x21A4
    unsigned long u21a8;         // 0x21A8
    unsigned long u21ac;         // 0x21AC
    unsigned long u21b0;         // 0x21B0
    unsigned long m_nQuads[2];   // 0x21B4 quad count per buffer (group flag 0x10 selects [1])
    void SplashTexture_End();
    void StartObject();
    void SetMask(unsigned short mode, unsigned long flag);
    void Lock(unsigned short flags);
    void AddDirectQuad(MTH_tt_Vector3* p, float f1, float f2, float f3, float f4, float f5, unsigned long a, unsigned long b, unsigned long c, unsigned long d, K3D_texture* t1, K3D_texture* t2, unsigned long u, unsigned short s1, unsigned short s2, unsigned short s3);
    void AddDirectQuad(MTH_tt_Vector3* p, float f1, float f2, float f3, float f4, float f5, unsigned long a, unsigned long b, unsigned long c, unsigned long d, K3D_material* mat, unsigned short s);
    void AddSpriteToList(float f1, float f2, float f3, float f4, unsigned long col, float f5, MTH_tt_Vector4* uv, K3D_material* mat, unsigned short s, unsigned long* outId, unsigned short line);
};

struct K3D_material_SimpleSprite { static const char* spstr_GetClassName(); };

// Material entry table: K3D_material +0x04 -> table of entries; entry +0x02 u16 (0 = empty), +0x0C -> holder.
struct K3D_MatHolder_;
struct K3D_MatEntry_ { char p0[2]; unsigned short u2; char p4[8]; K3D_MatHolder_* holder; };
struct K3D_material { char p0[4]; K3D_MatEntry_** table; };
struct K3D_MatHolder_ { void* obj; };

// Side record of a material (0x20 pointer of the sprite material).
struct K3D_MatSub_ {
    char p0[4];
    unsigned long fl4;           // 0x04 bit 0x800000 selects u4C
    char p8[0x3c];
    unsigned char b44;           // 0x44
    char p45[3];
    unsigned long u48;           // 0x48
    unsigned long u4c;           // 0x4C
};

// Sprite material object: the vtable slot 0x48 (17th virtual, index 16) is spstr_GetClassName.
struct K3D_MatSpr_ {
    virtual void f0();   virtual void f1();   virtual void f2();   virtual void f3();
    virtual void f4();   virtual void f5();   virtual void f6();   virtual void f7();
    virtual void f8();   virtual void f9();   virtual void f10();  virtual void f11();
    virtual void f12();  virtual void f13();  virtual void f14();  virtual void f15();
    virtual const char* spstr_GetClassName();    // 0x48
    char p04[0x20 - 4];
    K3D_MatSub_* sub;            // 0x20
    char p24[0x16c - 0x24];
    unsigned long u16c;          // 0x16C
    unsigned long u170;          // 0x170
    char p174[4];
    unsigned long u178;          // 0x178
    char p17c[0x190 - 0x17c];
    unsigned long u190;          // 0x190
};

// Render-group lookup keyed by material: returns the id of the current group when its keys match, else opens a
// new group (max 200). The material entry f of mat (mat->table[f]) fills the group's colour/size fields.
// NONMATCHING: 99.6% the target keeps `ori r0,r0,2` where the folded `fl = fl | 2` gives `li r0,2` (the compound form
// `fl |= 2` is not folded but adds a clrlwi after the |= 4); logic verified
extern "C" long fn_8027B918(K3D_2DRenderer* self, K3D_material* mat, unsigned short f) {
    unsigned short fl = 0;
    if (K3D_HW()->flags & 1) {
        fl |= 1;
        self->m_flags |= 0x100;
    } else {
        fl = fl | 2;
        self->m_flags |= 0x200;
        if (K3D_HW()->flags & 4) fl |= 4;
    }
    if (self->u21a8 != 0) fl |= 0x10;
    K3D_2DGroup* cur = self->m_cur;
    if (cur && cur->ulC == (unsigned long)mat && cur->h10 == f && cur->f24 == fl && cur->used != 0)
        return cur->id;
    if (self->m_nGroups >= 200) {
        fn_800D196C("[K3D]ERR0602: Max group reached in 2DRender ! Extra group won't be displayed. Add More groups !\n");
        return -1;
    }
    self->m_cur = &self->m_groups[self->m_nGroups];
    self->m_cur->used = 1;
    self->m_cur->id = self->m_nGroups;
    self->m_cur->f24 = fl;
    self->m_cur->d20 = 0x101;
    self->m_cur->ulC = (unsigned long)mat;
    self->m_cur->h10 = f;
    self->m_cur->a14 = 0;
    self->m_nGroups++;

    K3D_MatEntry_* e = mat->table[f];
    if (e->u2 != 0) {
        K3D_MatSpr_* o = (K3D_MatSpr_*)e->holder->obj;
        if (o != 0) {
            if (K3D_material_SimpleSprite::spstr_GetClassName() == o->spstr_GetClassName()) {
                self->m_cur->a14 = o->u16c;
                if (o->u178 != 0) self->m_cur->b18 = o->u170;
                else self->m_cur->b18 = 0;
                self->m_cur->c1c = o->u190;
            } else if (fn_80229E98() == o->spstr_GetClassName()) {
                self->m_cur->a14 = o->sub->u48;
                if ((o->sub->fl4 >> 23) & 1) self->m_cur->b18 = o->sub->u4c;
                else self->m_cur->b18 = 0;
                self->m_cur->c1c = o->sub->b44;
            }
        }
    }
    return self->m_cur->id;
}

// 0x8027BB90: textured quad (two K3D_texture sources and the Us state words) into the group's vertex / UV / colour
// buffers. Quads are 4 vertices (0x0C each), 4 UV pairs (0x08 each) and 4 colours (0x04 each); m_nQuads counts
// them per buffer. Quads whose four colours have a zero low byte (alpha) are skipped.
void K3D_2DRenderer::AddDirectQuad(MTH_tt_Vector3* p, float f1, float f2, float f3, float f4, float f5,
                                   unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                                   K3D_texture* t1, K3D_texture* t2, unsigned long u,
                                   unsigned short s1, unsigned short s2, unsigned short s3) {
    unsigned long idx = 0;
    if (u20c4 + 1 >= 0x600) {
        fn_800D196C("[K3D]ERR0601: Too many sprites added ! Extra sprites won't be displayed.\n");
        return;
    }
    if (u21a0 != 0 && (s3 & 8)) return;
    if ((unsigned char)a == 0 && (unsigned char)b == 0 && (unsigned char)c == 0 && (unsigned char)d == 0) return;
    unsigned long id = fn_8027B768(this, (unsigned long)t1, (unsigned long)t2, u, s1, s2, s3);
    if (id == 0xffffffffUL) return;
    K3D_2DGroup* g = &m_groups[id];
    if (u20c4 == 0) Lock(g->f24);
    K3D_geometric_tt_UV_ uvD, uvC, uvB, uvA;
    uvA.u = uvB.u = f2;
    uvC.u = uvD.u = f4;
    uvB.v = uvC.v = f3;
    uvA.v = uvD.v = f5;
    if (g->f24 & 0x10) idx = 1;
    unsigned long n = m_nQuads[idx] << 2;
    m_218c = &m_base[n];
    m_2190 = &m_2180[n];
    m_2194 = &m_2184[n];
    MTH_M_VecCopy(&m_218c[0], &p[0]);
    m_2190[0] = uvA;
    m_2194[0] = a;
    MTH_M_VecCopy(&m_218c[1], &p[1]);
    m_2190[1] = uvB;
    m_2194[1] = d;
    MTH_M_VecCopy(&m_218c[2], &p[2]);
    m_2190[2] = uvC;
    m_2194[2] = c;
    MTH_M_VecCopy(&m_218c[3], &p[3]);
    m_2190[3] = uvD;
    m_2194[3] = b;
    g->u8 += 1;
    u20c4 += 1;
    m_nQuads[idx] += 1;
}

// 0x8027BE40: material quad (group keyed by K3D_material and its Us state); colours are stored as (d, a, b, c).
void K3D_2DRenderer::AddDirectQuad(MTH_tt_Vector3* p, float f1, float f2, float f3, float f4, float f5,
                                   unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                                   K3D_material* mat, unsigned short s) {
    unsigned long idx = 0;
    if (u20c4 >= 0x600) {
        fn_800D196C("[K3D]ERR0601: Too many sprites added ! Extra sprites won't be displayed.\n");
        return;
    }
    unsigned long id = fn_8027B918(this, mat, s);
    if (id == 0xffffffffUL) return;
    K3D_2DGroup* g = &m_groups[id];
    if (g->a14 == 0) return;
    if (u20c4 == 0) Lock(g->f24);
    K3D_geometric_tt_UV_ uvD, uvC, uvB, uvA;
    uvA.u = uvB.u = f2;
    uvC.u = uvD.u = f4;
    uvB.v = uvC.v = f3;
    uvA.v = uvD.v = f5;
    if (g->f24 & 0x10) idx = 1;
    unsigned long n = m_nQuads[idx] << 2;
    m_218c = &m_base[n];
    m_2190 = &m_2180[n];
    m_2194 = &m_2184[n];
    MTH_M_VecCopy(&m_218c[0], &p[0]);
    m_2190[0] = uvA;
    m_2194[0] = d;
    MTH_M_VecCopy(&m_218c[1], &p[1]);
    m_2190[1] = uvB;
    m_2194[1] = a;
    MTH_M_VecCopy(&m_218c[2], &p[2]);
    m_2190[2] = uvC;
    m_2194[2] = b;
    MTH_M_VecCopy(&m_218c[3], &p[3]);
    m_2190[3] = uvD;
    m_2194[3] = c;
    g->u8 += 1;
    u20c4 += 1;
    m_nQuads[idx] += 1;
}

// 0x8027C08C: appends a sprite quad (0x34 bytes) to the sprite list and binds it to a render group.
void K3D_2DRenderer::AddSpriteToList(float f1, float f2, float f3, float f4, unsigned long col, float f5,
                                     MTH_tt_Vector4* uv, K3D_material* mat, unsigned short s, unsigned long* outId,
                                     unsigned short line) {
    unsigned short flags = 0;
    unsigned long idx = 0;
    if (u20c4 >= 0x600) {
        fn_800D196C("[K3D]ERR0601: Too many sprites added ! Extra sprites won't be displayed.\n");
        return;
    }
    if (m_nSprites >= 0x400) {
        fn_800D196C("[K3D]ERR0603: Too many sprites list added ! Extra sprites in list won't be displayed.\n");
        return;
    }
    if (m_quads == 0) m_quads = fn_8001CBD8(lbl_804A807C, 0xD000);
    K3D_2DQuad_* q = (K3D_2DQuad_*)((char*)m_quads + m_nSprites * 0x34);
    if (K3D_HW()->flags & 1) flags |= 1;
    else flags |= 2;
    if (outId == 0 || *outId == 0xffffffffUL || m_groups[*outId].h10 != s) *outId = fn_8027B918(this, mat, s);
    if (*outId == 0xffffffffUL) return;
    K3D_2DGroup* g = &m_groups[*outId];
    if (u21a8 != 0) g->f24 |= 0x10;
    if (g->a14 == 0) return;
    Lock(g->f24);
    if (g->f24 & 0x10) idx = 1;
    q->u2c = m_nQuads[idx] << 2;
    fn_80017540((MTH_tt_Vector3*)q, f1, f2, f5);
    q->w14 = f3;
    q->h18 = f4;
    q->col = col;
    q->u10 = 0;
    q->f1c = uv->x;
    q->f24 = uv->y;
    q->f20 = uv->z;
    q->f28 = uv->w;
    q->fl30 = flags;
    q->line32 = line;
    u20c4 += 1;
    m_nSprites += 1;
    g->u8 += 1;
    m_nQuads[idx] += 1;
}

// 0x8027C320: flushes the sprite list. Quads flagged 1 (added while K3D_HW flag 1 was set) are offset by vec160
// and kept as (x, y, z); the others are scaled by f16c, divided by the viewport size (K3D root +0x5C0 width,
// +0x5C4 height), negated into (-x, 0, -y) and transformed by the 2D matrix at 0x20C8. Each quad's 4 corners,
// UVs (f1c/f24 u, f28/f20 v) and colours (col, alt colour u10 or col) go to the buffers at its slot (u2C), and the
// list is emptied.
extern "C" void fn_800B4364(MTH_tt_Vector3* v, MTH_tt_Matrix44* mat);
// Vector copy through a compiler-allocated paired-single register (the target uses f0 for it and elsewhere).
#define K3D_M_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
// NONMATCHING: 98.6% register allocation only (self/k and quad/offset GPRs rotated, scratch FPRs of the divisions); logic verified
extern "C" void fn_8027C320(K3D_2DRenderer* self) {
    float W = (float)U32(lbl_8054E178, 0x5c0);
    float H = (float)U32(lbl_8054E178, 0x5c4);
    if (self->m_nSprites == 0) return;
    for (unsigned long k = 0; k < self->m_nSprites; k++) {
        K3D_2DQuad_* q = &((K3D_2DQuad_*)self->m_quads)[k];
        MTH_tt_Vector3 v0, v1, v2, v3;
        if (q->fl30 & 1) {
            float x1, x0, y1, y0;
            y0 = self->vec160.y + q->y;
            y1 = q->h18 + y0;
            x0 = self->vec160.x + q->x;
            x1 = q->w14 + x0;
            fn_80017540(&v0, x0, y0, q->z);
            fn_80017540(&v1, x0, y1, q->z);
            fn_80017540(&v2, x1, y1, q->z);
            fn_80017540(&v3, x1, y0, q->z);
        } else {
            q->w14 = q->w14 * self->f16c;
            q->h18 = q->h18 * self->f16c;
            float sx0 = q->x / W;
            float sx1 = (q->x + q->w14) / W;
            float x1, x0, y1, y0;
            x0 = -sx0;
            y0 = -(q->y / H);
            x1 = -sx1;
            y1 = -((q->y + q->h18) / H);
            fn_80017540(&v0, x0, 0.0f, y0);
            fn_80017540(&v1, x0, 0.0f, y1);
            fn_80017540(&v2, x1, 0.0f, y1);
            fn_80017540(&v3, x1, 0.0f, y0);
            fn_800B4364(&v0, &self->m_2dMat);
            fn_800B4364(&v1, &self->m_2dMat);
            fn_800B4364(&v2, &self->m_2dMat);
            fn_800B4364(&v3, &self->m_2dMat);
        }
        unsigned long c1;
        unsigned long c2;
        c2 = q->u10;
        c1 = q->col;
        if (c2 == 0) c2 = c1;
        unsigned long n = q->u2c;
        MTH_tt_Vector3* vb = &self->m_base[n];
        K3D_geometric_tt_UV_* uvb = &self->m_2180[n];
        unsigned long* cb = &self->m_2184[n];
        K3D_M_VecCopyR(&vb[0], &v0);
        uvb[0].u = q->f1c;
        uvb[0].v = q->f28;
        cb[0] = c1;
        K3D_M_VecCopyR(&vb[1], &v1);
        uvb[1].u = q->f1c;
        uvb[1].v = q->f20;
        cb[1] = c2;
        K3D_M_VecCopyR(&vb[2], &v2);
        uvb[2].u = q->f24;
        uvb[2].v = q->f20;
        cb[2] = c2;
        K3D_M_VecCopyR(&vb[3], &v3);
        uvb[3].u = q->f24;
        uvb[3].v = q->f28;
        cb[3] = c1;
    }
    self->m_nSprites = 0;
}

// Renders the 2D pass: resets the buffers when nothing was added, builds the sprite list and the render groups,
// sets the view / projection of the render context (a selects the z-flipped 2D view) and submits the groups.
// NONMATCHING: 99.8% scratch registers of the draw-range loop: the stack-array address and the range record swap (r9/r10); logic verified
extern "C" void fn_8027C67C(K3D_2DRenderer* self, long a, long b) {
    MTH_tt_Matrix44 proj;
    MTH_tt_Matrix44 view;
    MTH_tt_Matrix44 z;
    unsigned long cnt[2];
    void* vb;
    cnt[0] = 0;
    cnt[1] = 0;
    U32(lbl_8054E178, 0x41c) &= 0xf3f9f7e3;
    if (self->m_vb == 0 || self->u20c4 == 0) {
        fn_8027CB30(self);
        return;
    }
    fn_8027B684(self, 0);
    fn_8027B684(self, 0x10);
    if (a != 0 && (self->m_flags & 0x100) == 0) return;
    if (a == 0 && (self->m_flags & 0x200) == 0) return;
    K3D_2DRange_* rec;
    unsigned long i;
    for (i = 0; i < self->m_nGroups; i++) {
        K3D_2DGroup* g = &self->m_groups[i];
        unsigned long idx = (g->f24 & 0x10) != 0;
        rec = &((K3D_2DRange_*)U32(self->m_dum, 0x8))[i];
        rec->count = (unsigned short)((unsigned short)g->u8 * 6);
        rec->start = (unsigned short)cnt[idx];
        cnt[idx] = cnt[idx] + g->u8 * 6;
    }
    ***(unsigned long***)((char*)self->m_dum + 0xc) = self->u20c4 << 2;
    if (self->m_vfmt == 0) {
        self->m_vfmt = ((K3D_VertexFormatManager*)U32(lbl_8054E178, 0x19e58))->GetVertexFormat(0xb);
    }
    U32(lbl_8054E178, 0x19e5c) = (unsigned long)self->m_vfmt;
    vb = self->m_vb[self->u21a8];
    ((K3D_VidRoot_*)lbl_8054E178)->SetVertexStreams(self->m_vfmt, self->m_dum, &vb, 1);
    K3D_RenderContext* rc = fn_802831A8(lbl_8054E178);
    *(unsigned char*)((char*)rc + 0x30) = 0;
    if (a != 0) {
        rc->SetView(MTH_gt_Matrix44Identity);
        fn_80282BE8(lbl_8054E178, &proj, &view, 1);
        rc->SetProj(proj, view);
    }
    fn_8028329C(lbl_8054E178);
    if (a != 0) {
        K3D_M_Matrix44Identity(&z);
        z.m[2][2] = -z.m[2][2];
        fn_80298524(lbl_8054E178, &z);
    } else {
        fn_80298524(lbl_8054E178, &MTH_gt_Matrix44Identity);
    }
    ((K3D_2DRendererV_*)self)->Flush();
    fn_8027C93C(self, 0, a, b);
    fn_80283304(lbl_8054E178);
    fn_80283260(lbl_8054E178);
    fn_8028329C(lbl_8054E178);
}
// Submits the render groups: per group, loads the material state from the group record and draws it.
extern "C" void fn_8027C93C(K3D_2DRenderer* self, unsigned long unused, long a, long b) {
    self->m_mat->u3c = (unsigned long)-1;
    unsigned long k = 0;
    K3D_2DGroup* g = &self->m_groups[0];
    K3D_2DGroup* end = &self->m_groups[self->m_nGroups];
    for (; g < end; k++, g++) {
        if (g->used == 0) continue;
        if ((g->f24 & 1) && a == 0) continue;
        if ((g->f24 & 2) && (g->f24 & 4) && b == 0) continue;
        if (self->u21a4 != 0) {
            void* buf = (g->f24 & 0x10) ? self->m_vb[1] : self->m_vb[0];
            ((K3D_VidRoot_*)lbl_8054E178)->SetVertexStreams(self->m_vfmt, self->m_dum, &buf, 1);
        }
        self->m_mat->u16c = g->a14;
        if (g->b18 != 0) {
            self->m_mat->u170 = g->b18;
            self->m_mat->u178 = 1;
        } else {
            self->m_mat->u170 = 0;
            self->m_mat->u178 = 0;
        }
        self->m_mat->u190 = g->c1c;
        self->m_mat->b194 = (unsigned char)((g->d20 & 0xff00) >> 8);
        self->m_mat->b195 = (unsigned char)(g->d20 & 0xff);
        U32(lbl_8054E178, 0x424) = U32(lbl_8054E178, 0x420);
        self->m_mat->u174 = (self->m_mat->u16c != 0);
        self->m_mat->Begin();
        ((K3D_2DRendererV_*)self)->SetMaskV(g->e22, g->c1c);
        fn_8029B41C(lbl_8054E178, k);
        self->m_mat->End();
    }
    self->m_mat->u16c = 0;
    self->m_mat->u170 = 0;
}

// ---- render-group reset and double-buffer swap ------------------------------------------------------------

// Resets the 200-entry group table and the default vector (ClearAll).
extern "C" void fn_8027CB30(K3D_2DRenderer* self) {
    memset((char*)self + 0x180, 0, 0x1f40);
    self->m_nGroups = 0;
    self->u20c4 = 0;
    self->f16c = 1.0f;
    fn_80017540(&self->vec160, 0.0f, 0.0f, 0.0f);
    self->m_cur = 0;
    self->m_nQuads[0] = 0;
    self->m_nQuads[1] = 0;
}

// Frees the used groups' share of the 0x20C4 counter, clears the unused ones, then resets the default vector.
extern "C" void fn_8027CBA4(K3D_2DRenderer* self) {
    for (unsigned long k = 0; k < self->m_nGroups; k++) {
        if ((self->m_groups[k].f24 & 8) == 0) {
            self->u20c4 -= self->m_groups[k].u8;
            memset(&self->m_groups[k], 0, 0x28);
        }
    }
    self->f16c = 1.0f;
    fn_80017540(&self->vec160, 0.0f, 0.0f, 0.0f);
}

extern "C" void fn_8027CC44(K3D_2DRenderer* self, unsigned long v) {
    self->u21a4 = v;
    self->u21a0 = 0;
    fn_8027CB30(self);
    self->u21a8 = 0;
    self->u21ac = 0;
    self->u21b0 = 0;
}

// Frame swap of the two render buffers, keyed by the K3D frame counter (lbl_8054E178 +0xD28).
extern "C" void fn_8027CC88(K3D_2DRenderer* self) {
    if (self->u21a4 != 0) {
        unsigned long fr = *(unsigned long*)((char*)lbl_8054E178 + 0xd28);
        if (self->u21b0 != fr) {
            if ((fr & 1) == 0) {
                self->u21a8 = 1;
                self->u21a0 = 1;
                fn_8027CBA4(self);
                self->m_flags &= ~0x200UL;
            } else {
                self->u21a8 = 0;
                self->u21a0 = 0;
                fn_8027CB30(self);
                self->m_flags = 0;
                self->u21ac = (self->u21ac + 1) & 1;
            }
        }
        self->u21b0 = *(unsigned long*)((char*)lbl_8054E178 + 0xd28);
    } else {
        self->m_flags = 0;
        self->u21a8 = (self->u21a8 + 1) & 1;
        self->u21ac = (self->u21ac + 1) & 1;
        fn_8027CB30(self);
    }
    if (lbl_8054DBBC < lbl_8054F8B0) WGL_WaitDrawSync();
}

// ---- splash texture state machine -------------------------------------------------------------------------

// Starts the splash named 'name' with hold time t (state 0 idle, 1 loading, 2 named, 3 running).
extern "C" void fn_8027CD78(K3D_2DRenderer* self, const char* name, float t) {
    self->state = 1;
    if (STD_strncmp(self->name, name, 0x100) != 0) {
        fn_8003C164(self->name, name, 0x100);
        if (fn_8027D574(self, name) == 0) {
            char buf[0x100];
            fn_8003C908(buf, 0x100, "[SplashTexture] Couldn't load '%s'\n", name);
            fn_800068C0(buf);
            self->state = 0;
            return;
        }
    } else {
        self->state = 2;
    }
    self->u0c = 1;
    self->u18 = 0;
    self->f1c = 0.0f;
    self->f20 = -0.5f;
    if (t > 0.0f) {
        if (t > 1.0f) self->f24 = t - 1.0f;
        else self->f24 = 1.0f;
    } else {
        self->f24 = -1.0f;
    }
}

extern "C" void fn_8027CE90(K3D_2DRenderer* self, long x) {
    if (x != 0) self->SplashTexture_End();
    else self->u18 = 1;
}

extern "C" void fn_8027CEA8(K3D_2DRenderer* self) {
    if (self->state == 0) return;
    if (self->u04 == 0) return;
    self->SplashTexture_End();
}

// Allocates the splash buffer (size bytes, 0x20 aligned) and registers the load callback; returns the buffer.
extern "C" void* fn_8027CEC8(K3D_2DRenderer* self, unsigned long size) {
    if (self->p10 != 0 && self->u04 == 0) fn_800403C4(lbl_804A807C, self->p10);
    long r = fn_8027368C(0, size, (void*)fn_8027CEA8, self);
    if (r == 0) {
        void* p = fn_800401B0(lbl_804A807C, size, 0x20, 2);
        self->p10 = p;
        self->u04 = 0;
        return p;
    }
    self->u04 = 1;
    return (void*)r;
}

extern "C" void fn_8027CF6C(K3D_2DRenderer* self) {
    if (self->u04 != 0) {
        self->u04 = 0;
        fn_80273738();
        self->p10 = 0;
    } else if (self->p10 != 0) {
        fn_800403C4(lbl_804A807C, self->p10);
        self->p10 = 0;
    }
}

// Per-frame splash update; returns 1 while the splash is still visible (alpha 255 at the end).
extern "C" long fn_8027CFD4(K3D_2DRenderer* self) {
    if (self->state == 0) return 1;
    long alpha = 0xff;
    switch (self->state) {
    case 1:
        if (fn_8027D680(self) == 0) break;
        self->state = 2;
    case 2:
        fn_8027D688(self);
        self->state = 3;
        SPLASH_BUSY = 0;
    case 3:
        self->f20 = self->f20 + lbl_8054DBB8;
        if (self->u18 != 0) self->f1c = self->f1c + lbl_8054DBB8;
        if (self->u18 == 0 && self->f24 > 0.0f && self->f20 > self->f24) {
            self->u18 = 1;
            self->f1c = 0.0f;
        }
        if (self->u18 != 0 && self->f1c >= 0.5f) {
            self->SplashTexture_End();
            return 1;
        }
        if (self->u18 != 0) {
            if (SPLASH_BUSY == 0) SPLASH_BUSY = 1;
            alpha = (long)(255.0f * (1.0f - self->f1c / 0.5f));
        } else if (self->f20 < 0.0f) {
            alpha = (long)(255.0f * ((0.5f + self->f20) / 0.5f));
        } else {
            if (SPLASH_BUSY != 0) SPLASH_BUSY = 0;
        }
        break;
    }
    if (self->state != 3) {
        ((K3D_VidRoot_*)lbl_8054E178)->vf7(0x10, 0);
        return 0;
    }
    fn_8027D788(self, (unsigned char)alpha);
    return ((unsigned char)alpha == 0xff);
}

extern "C" long fn_8027D1E8(K3D_2DRenderer* self) {
    return self->state != 0;
}

// Ends the splash: marks the busy flag, releases the texture, clears the name and the state.
void K3D_2DRenderer::SplashTexture_End() {
    if (SPLASH_BUSY == 0) SPLASH_BUSY = 1;
    fn_8027D718(this);
    name[0] = 0;
    state = 0;
}

void K3D_2DRenderer::StartObject() {
    fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    void* o = lbl_8054E1C8;
    if (*(unsigned long*)((char*)o + 0xac) != 0 || *(unsigned long*)o != 0) {
        *(unsigned long*)((char*)o + 0xac) = 0;
        fn_8033D240(0);
    }
}

// Mask state for the 2D pass (mode 1..5 pick z-compare / z-func / z-write and colour/alpha writes; flag 1 selects
// the second GX mode). The pending z state lives in the K3D root at 0x1AE28 (dirty), 0x1AE2C (compare), 0x1AE30
// (write), 0x1AE34 (func) and is flushed right away.
void K3D_2DRenderer::SetMask(unsigned short mode, unsigned long flag) {
    switch (mode) {
    case 1:
        ((K3D_S*)lbl_8054E178)->RSZCompareSet(1);
        ((K3D_S*)lbl_8054E178)->RSDepthFunc(2);
        ((K3D_S*)lbl_8054E178)->RSZWriteSet(0);
        WGL_SetColorUpdate(1); WGL_SetAlphaUpdate(1);
        break;
    case 2:
        ((K3D_S*)lbl_8054E178)->RSZCompareSet(1);
        ((K3D_S*)lbl_8054E178)->RSDepthFunc(4);
        ((K3D_S*)lbl_8054E178)->RSZWriteSet(0);
        WGL_SetColorUpdate(1); WGL_SetAlphaUpdate(1);
        break;
    case 3:
        ((K3D_S*)lbl_8054E178)->RSZCompareSet(1);
        ((K3D_S*)lbl_8054E178)->RSDepthFunc(0);
        ((K3D_S*)lbl_8054E178)->RSZWriteSet(1);
        WGL_SetColorUpdate(1); WGL_SetAlphaUpdate(1);
        break;
    case 4:
        ((K3D_S*)lbl_8054E178)->RSZCompareSet(1);
        ((K3D_S*)lbl_8054E178)->RSDepthFunc(2);
        ((K3D_S*)lbl_8054E178)->RSZWriteSet(1);
        WGL_SetColorUpdate(0); WGL_SetAlphaUpdate(0);
        break;
    case 5:
        ((K3D_S*)lbl_8054E178)->RSZCompareSet(1);
        ((K3D_S*)lbl_8054E178)->RSDepthFunc(0);
        ((K3D_S*)lbl_8054E178)->RSZWriteSet(1);
        WGL_SetColorUpdate(1); WGL_SetAlphaUpdate(1);
        break;
    default:
        ((K3D_S*)lbl_8054E178)->RSZCompareSet(0);
        ((K3D_S*)lbl_8054E178)->RSDepthFunc(0);
        ((K3D_S*)lbl_8054E178)->RSZWriteSet(0);
        WGL_SetColorUpdate(1); WGL_SetAlphaUpdate(1);
        break;
    }
    K3D_S* k = (K3D_S*)lbl_8054E178;
    if (k->depthDirty != 0) {
        if (k->depthCompare == 0 && k->depthWrite != 0) fn_8020A740(1, 7, 1);
        else fn_8020A740(k->depthCompare ? (unsigned char)1 : (unsigned char)0, k->depthFunc,
                         k->depthWrite ? (unsigned char)1 : (unsigned char)0);
        k->depthDirty = 0;
    }
    if (flag == 1) {
        fn_8020B190(4, 0, 0, 7, 0);
        fn_8020B248(0);
    } else {
        fn_8020B190(7, 0, 1, 7, 0);
        fn_8020B248(1);
    }
}

extern "C" void fn_8027D568(void* a, unsigned long* p) {
    p[2] = 1;
}

// Loads the splash texture '/logos/Splash<name>.tpl' (or the default one) and starts its load.
extern "C" long fn_8027D574(K3D_2DRenderer* self, const char* name) {
    char buf[0x400];
    i64_ z;
    DDA_R_ r;
    fn_8003C908(buf, 0x400, "/logos/Splash%s.tpl", name);
    self->p14 = fn_8003D048(buf, 0);
    if (*(void* volatile*)&self->p14 == 0) {
        fn_8003C164(buf, "/logos/Splash/default.tpl", 0x400);
        self->p14 = fn_8003D048(buf, 0);
        if (*(void* volatile*)&self->p14 == 0) return 0;
    }
    self->p08 = 0;
    r = fn_8003DDA4(self->p14);
    unsigned long size = (r.b + 0x1f) & ~0x1fUL;
    z.lo = 0;
    z.hi = 0;
    self->p10 = fn_8027CEC8(self, size);
    fn_8003DA60(self->p14, z, self->p10, size, (void*)fn_8027D568, self);
    self->state = 1;
    return 1;
}

extern "C" void* fn_8027D680(K3D_2DRenderer* self) {
    return self->p08;
}

