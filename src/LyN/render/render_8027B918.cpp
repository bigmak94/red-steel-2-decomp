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
extern "C" void fn_8003DA60(void* obj, void* z, void* buf, unsigned long size, void* cb, void* user);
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
// NONMATCHING: 93.0% loop codegen (bdnz and pointer stride)
extern "C" void fn_8027CBA4(K3D_2DRenderer* self);
extern "C" void fn_8027CB30(K3D_2DRenderer* self);
extern "C" void fn_8027CEA8(K3D_2DRenderer* self);
extern "C" void* fn_8027D680(K3D_2DRenderer* self);
extern "C" void fn_8027C93C(K3D_2DRenderer* self, unsigned long unused, long a, long b);
extern "C" void fn_8027B684(K3D_2DRenderer* self, unsigned short flags);
int STD_strncmp(const char* a, const char* b, int n);

struct K3D_VidRoot_ {
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7(long a, long b);
};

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

struct K3D_S { void RSDepthFunc(long mode); };
extern "C" void WGL_SetColorUpdate(unsigned char on);
extern "C" void WGL_SetAlphaUpdate(unsigned char on);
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
    char p20c8[0x216c - 0x20c8];
    void* m_vb[2];               // 0x216C vertex buffers (flags 0x10 selects [1])
    void* m_dum;                 // 0x2174 DumObj (index buffer owner)
    void* m_vfmt;                // 0x2178 vertex format
    unsigned long m_base;        // 0x217C
    unsigned long m_2180;        // 0x2180
    unsigned long m_2184;        // 0x2184
    void* m_mat;                 // 0x2188 K3D_material_SimpleSprite
    void* m_218c;               // 0x218C current quad (vertex) record
    void* m_2190;               // 0x2190 current UV record
    void* m_2194;               // 0x2194 current colour record
    char p2198[0x21a0 - 0x2198];
    unsigned long u21a0;         // 0x21A0
    unsigned long u21a4;         // 0x21A4
    unsigned long u21a8;         // 0x21A8
    unsigned long u21ac;         // 0x21AC
    unsigned long u21b0;         // 0x21B0
    unsigned long u21b4;         // 0x21B4
    unsigned long u21b8;         // 0x21B8
    void SplashTexture_End();
    void StartObject();
    void SetMask(unsigned short mode, unsigned long flag);
    void Lock(unsigned short flags);
    void AddDirectQuad(MTH_tt_Vector3* p, float f1, float f2, float f3, float f4, float f5, unsigned long a, unsigned long b, unsigned long c, unsigned long d, K3D_texture* t1, K3D_texture* t2, unsigned long u, unsigned short s1, unsigned short s2, unsigned short s3);
    void AddDirectQuad(MTH_tt_Vector3* p, float f1, float f2, float f3, float f4, float f5, unsigned long a, unsigned long b, unsigned long c, unsigned long d, K3D_material* mat, unsigned short s);
    void AddSpriteToList(float f1, float f2, float f3, float f4, unsigned long col, float f5, MTH_tt_Vector4* uv, K3D_material* mat, unsigned short s, unsigned long* outId, unsigned short line);
};

struct K3D_material_SimpleSprite { const char* spstr_GetClassName(); };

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
// NONMATCHING: 93.2% register allocation of the new-group path (fields via self->m_cur)
extern "C" long fn_8027B918(K3D_2DRenderer* self, K3D_material* mat, unsigned short f) {
    unsigned long fl = 0;
    if (K3D_HW()->flags & 1) {
        fl |= 1;
        self->m_flags |= 0x100;
    } else {
        fl |= 2;
        self->m_flags |= 0x200;
        if (K3D_HW()->flags & 4) fl |= 4;
    }
    if (self->u21a8 != 0) fl = (unsigned short)(fl | 0x10);
    K3D_2DGroup* cur = self->m_cur;
    if (cur && cur->ulC == (unsigned long)mat && cur->h10 == f && cur->f24 == (unsigned short)fl && cur->used != 0)
        return cur->id;
    if (self->m_nGroups >= 200) {
        fn_800D196C("[K3D]ERR0602: Max group reached in 2DRender ! Extra group won't be displayed. Add More groups !\n");
        return -1;
    }
    self->m_cur = &self->m_groups[self->m_nGroups];
    self->m_cur->used = 1;
    self->m_cur->id = self->m_nGroups;
    self->m_cur->f24 = (unsigned short)fl;
    self->m_cur->d20 = 0x101;
    self->m_cur->ulC = (unsigned long)mat;
    self->m_cur->h10 = f;
    self->m_cur->a14 = 0;
    self->m_nGroups++;

    K3D_MatEntry_* e = mat->table[f];
    if (e->u2 != 0) {
        K3D_MatHolder_* h = e->holder;
        K3D_MatSpr_* o = (K3D_MatSpr_*)h->obj;
        if (o != 0) {
            const char* nm = o->spstr_GetClassName();
            if (((K3D_material_SimpleSprite*)nm)->spstr_GetClassName() == nm) {
                self->m_cur->a14 = o->u16c;
                if (o->u178 != 0) self->m_cur->b18 = o->u170;
                else self->m_cur->b18 = 0;
                self->m_cur->c1c = o->u190;
            } else if (fn_80229E98() == o->spstr_GetClassName()) {
                K3D_MatSub_* s = o->sub;
                self->m_cur->a14 = s->u48;
                if ((s->fl4 >> 23) & 1) self->m_cur->b18 = s->u4c;
                else self->m_cur->b18 = 0;
                self->m_cur->c1c = s->b44;
            }
        }
    }
    return self->m_cur->id;
}

// 0x8027BB90: textured quad (two K3D_texture sources and the Us state words) into the group's vertex / UV / colour
// buffers. Quads are 4 vertices (0x0C each), 4 UV pairs (0x08 each) and 4 colours (0x04 each); u21b4/u21b8 count them.
// NONMATCHING: 80.2% vertex copy scheduling and stack UV temporaries
void K3D_2DRenderer::AddDirectQuad(MTH_tt_Vector3* p, float f1, float f2, float f3, float f4, float f5,
                                   unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                                   K3D_texture* t1, K3D_texture* t2, unsigned long u,
                                   unsigned short s1, unsigned short s2, unsigned short s3) {
    if (u20c4 + 1 >= 0x600) {
        fn_800D196C("[K3D]ERR0601: Too many sprites added ! Extra sprites won't be displayed.\n");
        return;
    }
    if (u21a0 != 0 && (s3 & 8)) return;
    if ((a & 0xff) == 0 && (b & 0xff) == 0 && (c & 0xff) == 0 && (d & 0xff) == 0) return;
    long id = fn_8027B768(this, (unsigned long)t1, (unsigned long)t2, u, s1, s2, s3);
    if (id == -1) return;
    K3D_2DGroup* g = &m_groups[id];
    if (u20c4 == 0) Lock(g->f24);
    K3D_geometric_tt_UV_ uvA, uvB, uvC, uvD;
    uvA.u = f2; uvA.v = f5;
    uvB.u = f2; uvB.v = f3;
    uvC.u = f4; uvC.v = f3;
    uvD.u = f4; uvD.v = f5;
    unsigned long idx = (g->f24 & 0x10) ? 1 : 0;
    unsigned long* cnt = idx ? &u21b8 : &u21b4;
    unsigned long n = *cnt;
    char* vtx = (char*)m_base + n * 48;
    char* uvp = (char*)m_2180 + n * 32;
    unsigned long* col = (unsigned long*)((char*)m_2184 + n * 16);
    m_218c = vtx;
    m_2190 = uvp;
    m_2194 = col;
    MTH_M_VecCopy((MTH_tt_Vector3*)vtx, p + 0);
    MTH_M_VecCopy((MTH_tt_Vector3*)(vtx + 12), p + 1);
    *(K3D_geometric_tt_UV_*)uvp = uvA;
    col[0] = a;
    MTH_M_VecCopy((MTH_tt_Vector3*)(vtx + 24), p + 2);
    *(K3D_geometric_tt_UV_*)(uvp + 8) = uvB;
    col[1] = d;
    MTH_M_VecCopy((MTH_tt_Vector3*)(vtx + 36), p + 3);
    *(K3D_geometric_tt_UV_*)(uvp + 16) = uvC;
    col[2] = c;
    *(K3D_geometric_tt_UV_*)(uvp + 24) = uvD;
    col[3] = b;
    g->u8 += 1;
    u20c4 += 1;
    *cnt += 1;
}

// 0x8027BE40: material quad (group keyed by K3D_material and its Us state); colours are stored as (d, a, b, c).
// NONMATCHING: 76.9% vertex copy scheduling and colour order
void K3D_2DRenderer::AddDirectQuad(MTH_tt_Vector3* p, float f1, float f2, float f3, float f4, float f5,
                                   unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                                   K3D_material* mat, unsigned short s) {
    if (u20c4 >= 0x600) {
        fn_800D196C("[K3D]ERR0601: Too many sprites added ! Extra sprites won't be displayed.\n");
        return;
    }
    long id = fn_8027B918(this, mat, s);
    if (id == -1) return;
    K3D_2DGroup* g = &m_groups[id];
    if (g->a14 == 0) return;
    if (u20c4 == 0) Lock(g->f24);
    K3D_geometric_tt_UV_ uvA, uvB, uvC, uvD;
    uvA.u = f2; uvA.v = f5;
    uvB.u = f2; uvB.v = f3;
    uvC.u = f4; uvC.v = f3;
    uvD.u = f4; uvD.v = f5;
    unsigned long idx = (g->f24 & 0x10) ? 1 : 0;
    unsigned long* cnt = idx ? &u21b8 : &u21b4;
    unsigned long n = *cnt;
    char* vtx = (char*)m_base + n * 48;
    char* uvp = (char*)m_2180 + n * 32;
    unsigned long* col = (unsigned long*)((char*)m_2184 + n * 16);
    m_218c = vtx;
    m_2190 = uvp;
    m_2194 = col;
    MTH_M_VecCopy((MTH_tt_Vector3*)vtx, p + 0);
    MTH_M_VecCopy((MTH_tt_Vector3*)(vtx + 12), p + 1);
    *(K3D_geometric_tt_UV_*)uvp = uvA;
    col[0] = d;
    MTH_M_VecCopy((MTH_tt_Vector3*)(vtx + 24), p + 2);
    *(K3D_geometric_tt_UV_*)(uvp + 8) = uvB;
    col[1] = a;
    MTH_M_VecCopy((MTH_tt_Vector3*)(vtx + 36), p + 3);
    *(K3D_geometric_tt_UV_*)(uvp + 16) = uvC;
    col[2] = b;
    *(K3D_geometric_tt_UV_*)(uvp + 24) = uvD;
    col[3] = c;
    g->u8 += 1;
    u20c4 += 1;
    *cnt += 1;
}

// 0x8027C08C: appends a sprite quad (0x34 bytes) to the sprite list and binds it to a render group.
// NONMATCHING: 87.2% register allocation in the position copies
void K3D_2DRenderer::AddSpriteToList(float f1, float f2, float f3, float f4, unsigned long col, float f5,
                                     MTH_tt_Vector4* uv, K3D_material* mat, unsigned short s, unsigned long* outId,
                                     unsigned short line) {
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
    unsigned short flags = (K3D_HW()->flags & 1) ? 1 : 2;
    if (outId == 0 || *outId == 0xffffffffUL || m_groups[*outId].h10 != s) *outId = fn_8027B918(this, mat, s);
    if (*outId == 0xffffffffUL) return;
    K3D_2DGroup* g = &m_groups[*outId];
    if (u21a8 != 0) g->f24 = (unsigned short)(g->f24 | 0x10);
    if (g->a14 == 0) return;
    Lock(g->f24);
    unsigned long idx = (g->f24 & 0x10) ? 1 : 0;
    unsigned long* cnt = idx ? &u21b8 : &u21b4;
    fn_80017540((MTH_tt_Vector3*)q, f1, f2, f5);
    q->col = col;
    q->u10 = 0;
    q->w14 = f3;
    q->h18 = f4;
    q->f1c = uv->x;
    q->f20 = uv->z;
    q->f24 = uv->y;
    q->f28 = uv->w;
    q->u2c = *cnt << 2;
    q->fl30 = flags;
    q->line32 = line;
    u20c4 += 1;
    m_nSprites += 1;
    g->u8 += 1;
    *cnt += 1;
}

// 0x8027C320: flushes the sprite list: quads with bit 0 set are placed in screen space (scaled by the viewport
// size), the others are transformed by the 2D matrix; every quad is then copied into the vertex, UV and colour
// buffers at the current quad count (u2C), and the list is emptied.
extern "C" void fn_800B4364(MTH_tt_Vector3* v, void* mat);
// NONMATCHING: 67.0% four-corner transform: float operand order and loop register allocation
extern "C" void fn_8027C320(K3D_2DRenderer* self) {
    char* L = (char*)lbl_8054E178;
    float W = (float)U32(L, 0x5c0);
    float H = (float)U32(L, 0x5c4);
    if (self->m_nSprites == 0) return;
    unsigned long k = 0;
    unsigned long off = 0;
    while (k < self->m_nSprites) {
        K3D_2DQuad_* q = (K3D_2DQuad_*)((char*)self->m_quads + off);
        MTH_tt_Vector3 v0, v1, v2, v3;
        if (q->fl30 & 1) {
            float x0 = self->vec160.x + q->x;
            float y0 = self->vec160.y + q->y;
            float x1 = x0 + q->w14;
            float y1 = q->h18 + y0;
            fn_80017540(&v0, x0, y0, q->z);
            fn_80017540(&v1, x0, y1, q->z);
            fn_80017540(&v2, x1, y1, q->z);
            fn_80017540(&v3, x1, y0, q->z);
        } else {
            q->w14 = q->w14 * self->f16c;
            q->h18 = q->h18 * self->f16c;
            float y0 = q->y / H;
            float y1 = (q->y + q->h18) / H;
            float x0 = q->x / W;
            float x1 = (q->x + q->w14) / W;
            fn_80017540(&v0, -x0, 0.0f, -y0);
            fn_80017540(&v1, -x0, 0.0f, -y1);
            fn_80017540(&v2, -x1, 0.0f, -y1);
            fn_80017540(&v3, -x1, 0.0f, -y0);
            fn_800B4364(&v0, (char*)self + 0x20c8);
            fn_800B4364(&v1, (char*)self + 0x20c8);
            fn_800B4364(&v2, (char*)self + 0x20c8);
            fn_800B4364(&v3, (char*)self + 0x20c8);
        }
        unsigned long n4 = q->u2c;
        unsigned long c2 = (q->u10 != 0) ? q->u10 : q->col;
        MTH_tt_Vector3* vb = (MTH_tt_Vector3*)((char*)self->m_base + n4 * 12);
        float* uvb = (float*)((char*)self->m_2180 + n4 * 8);
        unsigned long* cb = (unsigned long*)((char*)self->m_2184 + n4 * 4);
        MTH_M_VecCopy(vb, &v0);
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)vb + 12), &v1);
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)vb + 24), &v2);
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)vb + 36), &v3);
        uvb[0] = q->f1c;
        uvb[1] = q->f28;
        uvb[2] = q->f1c;
        uvb[3] = q->f20;
        uvb[4] = q->f24;
        uvb[5] = q->f20;
        uvb[6] = q->f24;
        uvb[7] = q->f28;
        cb[0] = q->col;
        cb[1] = c2;
        cb[2] = c2;
        cb[3] = q->col;
        k++;
        off += 0x34;
    }
    self->m_nSprites = 0;
}

// Renders the 2D pass: resets the buffers when nothing was added, builds the sprite list and the render groups,
// sets the view / projection of the render context (a selects the z-flipped 2D view) and submits the groups.
// NONMATCHING: 73.1% stack layout of the cnt/record pass; unrolled identity-matrix loop
extern "C" void fn_8027C67C(K3D_2DRenderer* self, long a, long b) {
    char* L = (char*)lbl_8054E178;
    U32(L, 0x41c) = U32(L, 0x41c) & 0xf3f9f7e3;
    unsigned long cnt[2];
    cnt[0] = 0;
    cnt[1] = 0;
    if ((char*)self + 0x216c == 0 || self->u20c4 == 0) {
        fn_8027CB30(self);
        return;
    }
    fn_8027B684(self, 0);
    fn_8027B684(self, 0x10);
    if (a != 0) {
        if ((self->m_flags & 0x100) == 0) return;
    } else {
        if ((self->m_flags & 0x200) == 0) return;
    }
    unsigned long i = 0;
    for (; i < self->m_nGroups; i++) {
        K3D_2DGroup* g = &self->m_groups[i];
        unsigned long idx = (g->f24 & 0x10) ? 1 : 0;
        char* rec = (char*)U32(self->m_dum, 0x8) + i * 0x10;
        unsigned long base = cnt[idx];
        *(unsigned short*)(rec + 0x6) = (unsigned short)((g->u8 & 0xffff) * 6);
        *(unsigned short*)(rec + 0x4) = (unsigned short)base;
        cnt[idx] = base + g->u8 * 6;
    }
    *(unsigned long*)(*(char**)((char*)self->m_dum + 0xc)) = self->u20c4 << 2;
    if (self->m_vfmt == 0) {
        self->m_vfmt = ((K3D_VertexFormatManager*)U32(L, 0x19e58))->GetVertexFormat(0xb);
    }
    U32(L, 0x19e5c) = (unsigned long)self->m_vfmt;
    void* tmp = self->m_vb[self->u21a8];
    void** lvt = *(void***)L;
    ((void (*)(void*, void*, void*, void*, long))lvt[53])(L, self->m_vfmt, self->m_dum, &tmp, 1);
    K3D_RenderContext* rc = fn_802831A8(L);
    *(unsigned char*)((char*)rc + 0x30) = 0;
    MTH_tt_Matrix44 m98, m58;
    if (a != 0) {
        rc->SetView(MTH_gt_Matrix44Identity);
        fn_80282BE8(L, &m98, &m58, 1);
        rc->SetProj(m98, m58);
    }
    fn_8028329C(L);
    if (a != 0) {
        MTH_tt_Matrix44 z;
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++) z.m[r][c] = (r == c) ? 1.0f : 0.0f;
        z.m[2][2] = -1.0f;
        fn_80298524(L, &z);
    } else {
        fn_80298524(L, &MTH_gt_Matrix44Identity);
    }
    void** svt = *(void***)self;
    ((void (*)(void*))svt[3])(self);
    fn_8027C93C(self, 0, a, b);
    fn_80283304(L);
    fn_80283260(L);
    fn_8028329C(L);
}
// Submits the render groups: per group, loads the material state from the group record and draws it.
// NONMATCHING: 94.7% loop register allocation; extsb on the d20 byte
extern "C" void fn_8027C93C(K3D_2DRenderer* self, unsigned long unused, long a, long b) {
    U32((char*)self->m_mat, 0x3c) = (unsigned long)-1;
    K3D_2DGroup* end = &self->m_groups[self->m_nGroups];
    unsigned long k = 0;
    for (K3D_2DGroup* g = &self->m_groups[0]; g < end; g++, k++) {
        if (g->used == 0) continue;
        unsigned short f = g->f24;
        if ((f & 1) && a == 0) continue;
        if ((f & 2) && (f & 4) && b == 0) continue;
        if (self->u21a4 != 0) {
            void* buf = (f & 0x10) ? self->m_vb[1] : self->m_vb[0];
            void** vt = *(void***)lbl_8054E178;
            ((void (*)(void*, void*, void*, void*, long))vt[53])(lbl_8054E178, self->m_vfmt, self->m_dum, &buf, 1);
        }
        U32((char*)self->m_mat, 0x16c) = g->a14;
        if (g->b18 != 0) {
            U32((char*)self->m_mat, 0x170) = g->b18;
            U32((char*)self->m_mat, 0x178) = 1;
        } else {
            U32((char*)self->m_mat, 0x170) = 0;
            U32((char*)self->m_mat, 0x178) = 0;
        }
        U32((char*)self->m_mat, 0x190) = g->c1c;
        *((char*)self->m_mat + 0x194) = (unsigned char)((g->d20 & 0xff00) >> 8);
        *((char*)self->m_mat + 0x195) = (unsigned char)(g->d20 & 0xff);
        U32(lbl_8054E178, 0x424) = U32(lbl_8054E178, 0x420);
        U32((char*)self->m_mat, 0x174) = (U32((char*)self->m_mat, 0x16c) != 0);
        void** mvt = *(void***)self->m_mat;
        ((void (*)(void*))mvt[7])(self->m_mat);
        void** svt = *(void***)self;
        ((void (*)(void*, unsigned short, unsigned long))svt[4])(self, g->e22, g->c1c);
        fn_8029B41C(lbl_8054E178, k);
        ((void (*)(void*))mvt[8])(self->m_mat);
    }
    U32((char*)self->m_mat, 0x16c) = 0;
    U32((char*)self->m_mat, 0x170) = 0;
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
    self->u21b4 = 0;
    self->u21b8 = 0;
}

// Frees the used groups' share of the 0x20C4 counter, clears the unused ones, then resets the default vector.
extern "C" void fn_8027CBA4(K3D_2DRenderer* self) {
    for (unsigned long k = 0; k < self->m_nGroups; k++) {
        K3D_2DGroup* g = &self->m_groups[k];
        if ((g->f24 & 8) == 0) {
            self->u20c4 -= g->u8;
            memset(g, 0, 0x28);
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
// NONMATCHING: 96.3% register allocation around the frame-swap branch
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
        unsigned long a = self->u21a8;
        unsigned long b = self->u21ac;
        self->m_flags = 0;
        self->u21a8 = (a + 1) & 1;
        self->u21ac = (b + 1) & 1;
        fn_8027CB30(self);
    }
    if (lbl_8054DBBC < lbl_8054F8B0) WGL_WaitDrawSync();
}

// ---- splash texture state machine -------------------------------------------------------------------------

// Starts the splash named 'name' with hold time t (state 0 idle, 1 loading, 2 named, 3 running).
// NONMATCHING: 92.3% stack frame and branch order of the name compare
extern "C" void fn_8027CD78(K3D_2DRenderer* self, const char* name, float t) {
    self->state = 1;
    if (STD_strncmp(self->name, name, 0x100) == 0) {
        self->state = 2;
    } else {
        fn_8003C164(self->name, name, 0x100);
        if (fn_8027D574(self, name) == 0) {
            char buf[0x100];
            fn_8003C908(buf, 0x100, "[SplashTexture] Couldn't load '%s'\n", name);
            fn_800068C0(buf);
            self->state = 0;
            return;
        }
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
// NONMATCHING: 90.4% state dispatch as compare chain, register of self/alpha swapped
extern "C" long fn_8027CFD4(K3D_2DRenderer* self) {
    if (self->state == 0) return 1;
    long alpha = 0xff;
    if (self->state == 1) {
        if (fn_8027D680(self) == 0) goto L184;
        self->state = 2;
    }
    if (self->state == 2) {
        fn_8027D688(self);
        self->state = 3;
        SPLASH_BUSY = 0;
    }
    if (self->state == 3) {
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
    }
L184:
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

// Mask state for the 2D pass (mode 1..5 pick colour/alpha/depth writes; flag 1 selects the second GX mode).
// NONMATCHING: 81.7% GX state writes order; tail register allocation
void K3D_2DRenderer::SetMask(unsigned short mode, unsigned long flag) {
    switch (mode) {
    case 1:
        U32(lbl_8054E178, -0x51d4) = 1; U32(lbl_8054E178, -0x51d8) = 1;
        ((K3D_S*)lbl_8054E178)->RSDepthFunc(2);
        U32(lbl_8054E178, -0x51d0) = 0; U32(lbl_8054E178, -0x51d8) = 1;
        WGL_SetColorUpdate(1); WGL_SetAlphaUpdate(1);
        break;
    case 2:
        U32(lbl_8054E178, -0x51d4) = 1; U32(lbl_8054E178, -0x51d8) = 1;
        ((K3D_S*)lbl_8054E178)->RSDepthFunc(4);
        U32(lbl_8054E178, -0x51d0) = 0; U32(lbl_8054E178, -0x51d8) = 1;
        WGL_SetColorUpdate(1); WGL_SetAlphaUpdate(1);
        break;
    case 3:
        U32(lbl_8054E178, -0x51d4) = 1; U32(lbl_8054E178, -0x51d8) = 1;
        ((K3D_S*)lbl_8054E178)->RSDepthFunc(0);
        U32(lbl_8054E178, -0x51d0) = 1; U32(lbl_8054E178, -0x51d8) = 1;
        WGL_SetColorUpdate(1); WGL_SetAlphaUpdate(1);
        break;
    case 4:
        U32(lbl_8054E178, -0x51d4) = 1; U32(lbl_8054E178, -0x51d8) = 1;
        ((K3D_S*)lbl_8054E178)->RSDepthFunc(2);
        U32(lbl_8054E178, -0x51d0) = 1; U32(lbl_8054E178, -0x51d8) = 1;
        WGL_SetColorUpdate(0); WGL_SetAlphaUpdate(0);
        break;
    case 5:
        U32(lbl_8054E178, -0x51d4) = 1; U32(lbl_8054E178, -0x51d8) = 1;
        ((K3D_S*)lbl_8054E178)->RSDepthFunc(0);
        U32(lbl_8054E178, -0x51d0) = 1; U32(lbl_8054E178, -0x51d8) = 1;
        WGL_SetColorUpdate(1); WGL_SetAlphaUpdate(1);
        break;
    default:
        U32(lbl_8054E178, -0x51d4) = 0; U32(lbl_8054E178, -0x51d8) = 1;
        ((K3D_S*)lbl_8054E178)->RSDepthFunc(0);
        U32(lbl_8054E178, -0x51d0) = 0; U32(lbl_8054E178, -0x51d8) = 1;
        WGL_SetColorUpdate(1); WGL_SetAlphaUpdate(1);
        break;
    }
    char* L = (char*)lbl_8054E178;
    if (U32(L, -0x51d8) != 0) {
        unsigned long A = U32(L, -0x51d4);
        unsigned long C = U32(L, -0x51d0);
        if (A == 0 && C != 0) fn_8020A740(1, 7, 1);
        else fn_8020A740((unsigned char)(A != 0), U32(L, -0x51cc), (unsigned char)(C != 0));
        U32(L, -0x51d8) = 0;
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
// NONMATCHING: 80.3% stack layout (zeroed z pair at 0x18) and reload after the store
extern "C" long fn_8027D574(K3D_2DRenderer* self, const char* name) {
    char buf[0x400];
    fn_8003C908(buf, 0x400, "/logos/Splash%s.tpl", name);
    self->p14 = fn_8003D048(buf, 0);
    if (self->p14 == 0) {
        fn_8003C164(buf, "/logos/Splash/default.tpl", 0x400);
        self->p14 = fn_8003D048(buf, 0);
        if (self->p14 == 0) return 0;
    }
    self->p08 = 0;
    DDA_R_ r = fn_8003DDA4(self->p14);
    unsigned long size = (r.b + 0x1f) & ~0x1fUL;
    unsigned long z[2];
    z[0] = 0;
    z[1] = 0;
    self->p10 = fn_8027CEC8(self, size);
    fn_8003DA60(self->p14, z, self->p10, size, (void*)fn_8027D568, self);
    self->state = 1;
    return 1;
}

extern "C" void* fn_8027D680(K3D_2DRenderer* self) {
    return self->p08;
}

