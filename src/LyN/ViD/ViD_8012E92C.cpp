// Engine: TRG rectangles (mode 1 trails): link setup/update/create/kill, quad mesh build, render, load path,
// IFV accessors, render-state update, and the TRG script native registration (fn_8012F94C, 16 natives).
// Rect data block at TRG+0x244 (TRG_Rect_, 0x64 bytes); link records stride 0x48 at TRG_Rect_.p5c.
#include "LyN/lyn.h"

#define AT(T, p, off) (*(T*)((char*)(p) + (off)))
#define SK(t) ((TRG_Rect_*)AT(void*, (t), 0x244))

struct BV_BoundingVolume;
struct MTH_tt_TrMatrix { float m[3][4]; };
struct K3D_geometric { void SynchroniseITindex(); };
struct K3D_GI_V {                                            // K3D graphic instance at TRG+0x6C (slot 1 = +0x0C)
    virtual void s0();
    virtual void s1(BV_BoundingVolume* bv);
};
struct TRG_Pad4 { long pad; };
struct TRG_GIView : TRG_Pad4 {                               // graphic instance with its vptr at +4 (slot 2 = +0x10)
    virtual void s0(); virtual void s1(); virtual void s2(void* box);
};
struct K3D_geometric_V {                                     // same object, virtual view (slot 6 = +0x20)
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual unsigned long s6();
};
struct K3D_Elem_ { unsigned long count; unsigned short a04; char pad06[2]; unsigned short* tris; };
struct OBJ_ { unsigned long w00; char pad04[0x14]; unsigned long flags18; };   // OBJ+0x00 = transform, +0x18 flags

extern char lbl_804A807C[0x480];                 // trail heap descriptor table
extern void* lbl_8054E090;                       // K3D scene owner (scene at +0x10)
extern void* lbl_8054E178;                       // K3D render root
extern float lbl_8054DBB8;                       // per-link age step
extern MTH_tt_Vector3 lbl_80424200;             // world up (0, 0, 1)
extern char lbl_804B2904[0x28];                  // script native registry

extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_80033584(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);     // d = normalize(s), zero if |s| == 0
extern "C" void fn_8003A7FC(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);     // d = normalize(s)
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);   // out = in * s
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // d = a - b
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void MTH_TrMatrixInvert__FP15MTH_tt_TrMatrixPC15MTH_tt_TrMatrix(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
extern "C" void MTH_TrMatrixVec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_TrMatrixPC14MTH_tt_Vector3(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* in);
extern "C" unsigned long fn_80026B40(unsigned long v);
extern "C" unsigned long fn_8002CCDC(char** s, long kind, long a, long b);
extern "C" float fn_8002CE54(char** s, long kind, long a);
extern "C" void fn_801109FC(void* obj, long, long);
extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" unsigned long fn_80282558(void* k3d);
extern "C" void fn_8028006C(void* k, void* a);
extern "C" void fn_80025B18(void*, unsigned long, void*);
extern "C" void fn_8013119C(void* t);
extern "C" void DO_NeedGeom__3K3DFP14K3D_tt_DumObj_UlUlUl(void* k3d, void* d, unsigned long a, unsigned long b, unsigned long c);
extern "C" void DO_NeedElem__3K3DFP14K3D_tt_DumObj_UlUl(void* k3d, void* d, unsigned long a, unsigned long b);
extern "C" void DrawInitForSprites__3K3DFP18K3D_VisualInstance(void* k3d, void* vi);
extern "C" unsigned long GetVertexFormat__23K3D_VertexFormatManagerFUl(void* mgr, unsigned long fmt);
extern "C" void RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(void* scene, void* inst, const unsigned short* ids, unsigned short count);

// Script natives registered by fn_8012F94C (defined in other engine files).
extern "C" void fn_8012FE90();
extern "C" void fn_80130184();
extern "C" void fn_8012FCCC();
extern "C" void fn_80130464();
extern "C" void fn_8012FDB8();
extern "C" void fn_8012FF68();
extern "C" void fn_80130058();
extern "C" void fn_80130274();
extern "C" void fn_80130384();
extern "C" void fn_80130584();
extern "C" void fn_801306B0();
extern "C" void fn_801307C4();
extern "C" void fn_80130918();
extern "C" void fn_80130A30();
extern "C" void fn_80130B3C();
extern "C" void fn_80130C54();

// Rectangles data block at TRG+0x244 (0x64 bytes). a0c = capacity, a10 = links in use, a14 = live links,
// a18 = free-list head (-1 empty), a20 = dirty flag, p5c = link table, a60 = owner OBJ (its w00 is the transform).
struct TRG_Rect_ {
    unsigned char b00;              // 0x00 (non-zero = create pending)
    char pad01[3];
    float f04, f08;                 // 0x04, 0x08 half width, half length
    unsigned long a0c;              // 0x0C capacity
    unsigned long a10;              // 0x10 links in use
    unsigned long a14;              // 0x14 live links
    long a18;                       // 0x18 free-list head
    unsigned long a1c;              // 0x1C flags (bit 1 set by IFVSeti 0xC)
    unsigned long a20;              // 0x20 dirty
    long a24;                       // 0x24 (-1)
    MTH_tt_Vector3 v28;             // 0x28
    MTH_tt_Vector3 v34;             // 0x34
    MTH_tt_Vector3 v40;             // 0x40
    char pad4c[4];
    float f50, f54;                 // 0x50, 0x54
    long a58;                       // 0x58 id (-1)
    void* p5c;                      // 0x5C link table
    unsigned long a60;              // 0x60 owner OBJ*
};

// Rectangle link (stride 0x48): one quad of the trail. Free links hold -1 at +0x00 and the next index at +0x04.
struct TRG_tt_Rectangle_Link_ {
    MTH_tt_Vector3 p00;             // 0x00 position (copy of v28)
    MTH_tt_Vector3 p0c;             // 0x0C (copy of v40)
    MTH_tt_Vector3 p18;             // 0x18 (copy of v34)
    float f24, f28;                 // 0x24 half width, 0x28 half length
    unsigned long a2c;              // 0x2C flags (1 active, 2 / 4 per-frame bits)
    float f30;                      // 0x30 age
    float f34;                      // 0x34 fade distance
    long a38;                       // 0x38 colour (0x80808080 once built)
    unsigned long a3c;              // 0x3C id
    unsigned long a40;              // 0x40 owner value
    MTH_tt_TrMatrix* m44;           // 0x44 owner transform
};

struct TRG_NatRec_ { void (*fn)(); unsigned long val; unsigned long zero; };   // 12-byte record for fn_80025B18

struct TRG {
    virtual ~TRG();                                  // slot 0 (0x08)
    virtual void vfill01() = 0; virtual void vfill02() = 0; virtual void vfill03() = 0;
    virtual void vfill04() = 0; virtual void vfill05() = 0; virtual void vfill06() = 0;
    virtual void vfill07() = 0; virtual void vfill08() = 0; virtual void vfill09() = 0;
    virtual void vfill10() = 0; virtual void vfill11() = 0; virtual void vfill12() = 0;
    virtual void vfill13() = 0; virtual void vfill14() = 0; virtual void vfill15() = 0;
    virtual void vfill16() = 0; virtual void vfill17() = 0; virtual void vfill18() = 0;
    virtual void vfill19() = 0; virtual void vfill20() = 0; virtual void vfill21() = 0;   // slot 21 (0x5C)
    virtual void vfill22() = 0; virtual void vfill23() = 0; virtual void vfill24() = 0;
    virtual TRG* po_GetNewInstance(OBJ* o, MDF* m); // slot 25 (0x6C)

    unsigned long f04;              // 0x04 flags (bit 0x40 / 0x08 read by UpdateRenderState)
    char pad08[0x10];
    OBJ* obj;                       // 0x18

    void Rectangles_SetParams(TRG_tt_Rectangle_Link_* L);
    void Rectangles_Update();
    void Rectangles_Kill(TRG_tt_Rectangle_Link_* L);
    void Rectangles_Create();
    K3D_geometric* Rectangles_CreateMesh();
    void Rectangles_Render();
    void Rectangles_Duplicate(TRG* other);
    unsigned long* Rectangles_LoadFromBuffer(unsigned long* buf, unsigned long count);
    void Rectangles_AllocLink();
    void Rectangles_IFVSeti(long id, long v);
    long Rectangles_IFVGeti(long id);
    void Rectangles_IFVSetf(long id, float v);
    float Rectangles_IFVGetf(long id);
    void Rectangles_IFVSetv(long id, MTH_tt_Vector3* v);
    void* Rectangles_IFVGetv(long id);
    void ApplyAlways();
    void UpdateRenderState(unsigned char);
    long po_UpdateBVChange(BV_BoundingVolume* bv);
    void Skidmarks_Render();
    void Profiler_Render();
    void XMen_Render();
};

// Vector copy through a compiler-allocated float register (MTH_M_VecCopy hard-codes f0, which keeps the other floats out of f0).
#define TRG_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t; \
    asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }

// ---- link setup / per-frame update ----

// The add at SP+0xB0 reads a temp the original never fills (fr.tr is uninitialised there too; the 0x50 scratch bytes only reproduce
// the original frame: two more unused locals). &b/&c as pointer locals declared at the top give `o` the target's register.
void TRG::Rectangles_SetParams(TRG_tt_Rectangle_Link_* L) {
    MTH_tt_Vector3* pb;
    MTH_tt_Vector3* pc;
    L->f24 = SK(this)->f04;
    L->f28 = SK(this)->f08;
    L->a38 = SK(this)->a24;
    TRG_VecCopy(&L->p00, &SK(this)->v28);
    TRG_VecCopy(&L->p18, &SK(this)->v34);
    TRG_VecCopy(&L->p0c, &SK(this)->v40);
    L->a2c = SK(this)->a1c | 1;
    L->f30 = SK(this)->f50;
    L->f34 = SK(this)->f54;
    L->a3c = SK(this)->a58;
    L->a40 = SK(this)->a60;
    OBJ_* o = (OBJ_*)SK(this)->a60;
    if (o != 0) {
        if (o->flags18 & 0x08000000) fn_801109FC(o, 1, 1);
        L->m44 = (MTH_tt_TrMatrix*)o->w00;
        struct TRG_SPFrame { MTH_tt_TrMatrix inv; char scratch[0x50]; MTH_tt_Vector3 tr; } __attribute__((aligned(8)));
        TRG_SPFrame fr;   // frame layout of the original
        MTH_TrMatrixInvert__FP15MTH_tt_TrMatrixPC15MTH_tt_TrMatrix(&fr.inv, L->m44);
        MTH_tt_Vector3 a, b, c;
        pb = &b;
        pc = &c;
        TRG_VecCopy(&a, &L->p00);
        TRG_VecCopy(pb, &L->p18);
        TRG_VecCopy(pc, &L->p0c);
        MTH_TrMatrixVec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_TrMatrixPC14MTH_tt_Vector3(&L->p00, &fr.inv, &a);
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&L->p00, &L->p00, &fr.tr);
        MTH_TrMatrixVec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_TrMatrixPC14MTH_tt_Vector3(&L->p18, &fr.inv, pb);
        MTH_TrMatrixVec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_TrMatrixPC14MTH_tt_Vector3(&L->p0c, &fr.inv, pc);
    } else {
        L->m44 = 0;
    }
}

void TRG::Rectangles_Update() {
    if (lbl_8054DBB8 != 0.0f) {
        if (SK(this)->b00 != 0) Rectangles_Create();
        for (unsigned long i = 0; i < SK(this)->a10; i++) {
            TRG_tt_Rectangle_Link_* L = (TRG_tt_Rectangle_Link_*)((char*)SK(this)->p5c + i * 0x48);
            if (L->a2c & 1) {
                float step = lbl_8054DBB8;
                if (L->f30 <= 0.0f) {
                    if (L->f34) {
                        L->a2c |= 4;
                        if (L->f30 < -L->f34) Rectangles_Kill(L);
                    } else {
                        Rectangles_Kill(L);
                    }
                }
                L->f30 = L->f30 - step;
            }
        }
    }
}

// Kills the links of id (flag != 0 stops after the first match).
extern "C" void fn_8012EBD4(TRG* t, long id, long flag) {
    if (AT(unsigned long, t, 0x23C) != 1) return;
    if (SK(t)->a0c == 0) return;
    if (SK(t)->p5c == 0) return;
    for (unsigned long i = 0; i < SK(t)->a10; i++) {
        TRG_tt_Rectangle_Link_* L = (TRG_tt_Rectangle_Link_*)((char*)SK(t)->p5c + i * 0x48);
        if ((L->a2c & 1) && (long)L->a3c == id) {
            t->Rectangles_Kill(L);
            if (flag != 0) return;
        }
    }
}

void TRG::Rectangles_Kill(TRG_tt_Rectangle_Link_* L) {
    long idx = ((long)L - (long)SK(this)->p5c) / 0x48;
    if ((unsigned long)idx == SK(this)->a10 - 1) {
        SK(this)->a10 = SK(this)->a10 - 1;
        SK(this)->a14 = SK(this)->a14 - 1;
        SK(this)->a20 = 1;
    } else {
        AT(long, L, 0x00) = -1;
        AT(long, L, 0x04) = SK(this)->a18;
        SK(this)->a18 = ((long)L - (long)SK(this)->p5c) / 0x48;
        SK(this)->a14 = SK(this)->a14 - 1;
        SK(this)->a20 = 1;
    }
    L->a2c = L->a2c & ~4UL;
    L->a2c = (L->a2c >> 1) << 1;
}

void TRG::Rectangles_Create() {
    if (AT(unsigned long, this, 0x23C) != 1) return;
    if (SK(this)->a0c == 0) return;
    if (SK(this)->p5c == 0) return;
    if (SK(this)->a14 >= SK(this)->a0c) return;
    TRG_tt_Rectangle_Link_* L;
    if (((unsigned long)SK(this)->a18 + 0x10000UL) != 0xFFFFUL) {
        L = (TRG_tt_Rectangle_Link_*)((char*)SK(this)->p5c + SK(this)->a18 * 0x48);
        SK(this)->a18 = AT(long, L, 0x04);
    } else {
        L = (TRG_tt_Rectangle_Link_*)((char*)SK(this)->p5c + SK(this)->a10 * 0x48);
        SK(this)->a10 = SK(this)->a10 + 1;
    }
    SK(this)->a14 = SK(this)->a14 + 1;
    memset(L, 0, 0x48);
    Rectangles_SetParams(L);
    SK(this)->b00 = 0;
    SK(this)->a20 = 1;
}

// ---- orientation and mesh ----

// Builds the link frame: identity 4x4, then rows 0..2 from the link (row0 = across, row1 = up, row2 = along).
inline MTH_tt_Vector3* RECT_ROW_(MTH_tt_Matrix44* m, unsigned long k) { return (MTH_tt_Vector3*)&m->m[k][0]; }
#define RECT_ROW(k) RECT_ROW_(m_, k)
void ComputeRectanglesOrientation(TRG_tt_Rectangle_Link_* L, MTH_tt_Matrix44* out) {
    register MTH_tt_Matrix44* m_ = out;
    register float t0_;
    register float z_ = 0.0f;
    register float o_ = 1.0f;
    register float t2_;
    asm {
        psq_st z_, 0x8(m_), 0, 0
        ps_merge00 t0_, z_, o_
        ps_merge00 t2_, o_, z_
        psq_st z_, 0x18(m_), 0, 0
        psq_st t2_, 0x0(m_), 0, 0
        psq_st t0_, 0x10(m_), 0, 0
        psq_st z_, 0x20(m_), 0, 0
        psq_st t2_, 0x28(m_), 0, 0
        psq_st z_, 0x30(m_), 0, 0
        psq_st t0_, 0x38(m_), 0, 0
    }
    if (L->a2c & 2) {
        fn_80033584(RECT_ROW(2), &L->p18);
        fn_80033584(RECT_ROW(1), &lbl_80424200);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(RECT_ROW(0), RECT_ROW(1), RECT_ROW(2));
        fn_80033584(RECT_ROW(0), RECT_ROW(0));
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(RECT_ROW(1), RECT_ROW(2), RECT_ROW(0));
        fn_80033584(RECT_ROW(1), RECT_ROW(1));
        fn_8003A7FC(RECT_ROW(2), RECT_ROW(2));
    } else {
        fn_80033584(RECT_ROW(2), &L->p18);
        fn_80033584(RECT_ROW(1), &L->p0c);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(RECT_ROW(0), RECT_ROW(1), RECT_ROW(2));
        fn_80033584(RECT_ROW(0), RECT_ROW(0));
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(RECT_ROW(2), RECT_ROW(1), RECT_ROW(0));
        fn_80033584(RECT_ROW(2), RECT_ROW(2));
    }
}
#undef RECT_ROW

// The loop-invariant addresses of the stack locals (&vA, &vC, &M row 2, &vB, &M row 1) get r30..r26, above the mesh pointers, only when
// they are pointer locals declared uninitialised at function scope (in that order) and assigned inside the loop (hoisted by the compiler).
K3D_geometric* TRG::Rectangles_CreateMesh() {
    if (SK(this)->a14 == 0) return 0;
    MTH_tt_Vector3 vN, vC, vB, vA;
    MTH_tt_Matrix44 M;
    MTH_tt_Vector3* pA;
    MTH_tt_Vector3* pC;
    const MTH_tt_Vector3* pM2;
    MTH_tt_Vector3* pB;
    const MTH_tt_Vector3* pM1;
    char* dum = (char*)this + 0x228;
    DO_NeedGeom__3K3DFP14K3D_tt_DumObj_UlUlUl(lbl_8054E178, dum, 1, SK(this)->a14 * 4, SK(this)->a14 * 4);
    DO_NeedElem__3K3DFP14K3D_tt_DumObj_UlUl(lbl_8054E178, dum, 0, SK(this)->a14 * 2);
    K3D_geometric* g = AT(K3D_geometric*, dum, 0x10);
    AT(K3D_Elem_*, g, 0x60)->a04 = 0;
    AT(K3D_Elem_*, g, 0x60)->count = 0;
    AT(unsigned long, g, 0x24) = SK(this)->a14 * 4;
    AT(unsigned long, g, 0x4C) = SK(this)->a14 * 4;
    AT(unsigned long, g, 0x5C) = 1;
    AT(unsigned long, g, 0x44) = 1;
    MTH_tt_Vector3* pos = AT(MTH_tt_Vector3*, g, 0x28);
    MTH_tt_Vector3* nrm = AT(MTH_tt_Vector3*, g, 0x34);
    unsigned long* col = AT(unsigned long*, AT(void*, g, 0x48), 0x0C);
    float* uv = AT(float*, g, 0x50);
    unsigned short* tris;
    K3D_Elem_* el = AT(K3D_Elem_*, g, 0x60);
    tris = (unsigned short*)((char*)el->tris + el->count * 12);
    unsigned short v = 0;
    for (unsigned long i = 0; i < SK(this)->a10; i++) {
        TRG_tt_Rectangle_Link_* L = (TRG_tt_Rectangle_Link_*)((char*)SK(this)->p5c + i * 0x48);
        if (!(L->a2c & 1)) continue;
        pA = &vA;
        pM2 = (const MTH_tt_Vector3*)&M.m[2][0];
        pC = &vC;
        pM1 = (const MTH_tt_Vector3*)&M.m[1][0];
        pB = &vB;
        unsigned short v3, v2, v1;
        v1 = v + 1; v2 = v + 2; v3 = v + 3;
        tris[0] = v;  tris[1] = v1; tris[2] = v2; tris[3] = v;  tris[4] = v1; tris[5] = v2;
        tris[6] = v2; tris[7] = v3; tris[8] = v;  tris[9] = v2; tris[10] = v3; tris[11] = v;
        tris += 12;
        v = v + 4;
        TRG_VecCopy(pA, &L->p00);
        ComputeRectanglesOrientation(L, &M);
        fn_8003A7FC(&vN, (MTH_tt_Vector3*)&M.m[0][0]);
        {
            register const MTH_tt_Vector3* c_ = pM2;
            register MTH_tt_Vector3* d_ = pC;
            register float c1_, c0_;
            asm { psq_l c0_, 0(c_), 0, 0; psq_l c1_, 8(c_), 1, 0; psq_st c0_, 0(d_), 0, 0; psq_st c1_, 8(d_), 1, 0 }
        }
        {   // vB and the four normals are copies of the same row: load it once, store five times
            register const MTH_tt_Vector3* row1_ = pM1;
            register float r1_, r0_;
            asm { psq_l r0_, 0(row1_), 0, 0; psq_l r1_, 8(row1_), 1, 0 }
#define RECT_NRM_STORE(d) { register MTH_tt_Vector3* _d = (d); asm { psq_st r0_, 0(_d), 0, 0; psq_st r1_, 8(_d), 1, 0 } }
            RECT_NRM_STORE(nrm++);
            RECT_NRM_STORE(nrm++);
            RECT_NRM_STORE(nrm++);
            RECT_NRM_STORE(nrm++);
            RECT_NRM_STORE(pB);
#undef RECT_NRM_STORE
        }
        float s24 = L->f24;
        fn_80015FD4(&vN, &vN, s24);
        fn_80015FD4(&vC, &vC, L->f28);
        fn_80010CE0(&pos[0], &vA, &vN);
        fn_80010CE0(&pos[0], &pos[0], &vC);
        fn_80010CE0(&pos[1], &vA, &vN);
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&pos[1], &pos[1], &vC);
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&pos[2], &vA, &vN);
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&pos[2], &pos[2], &vC);
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&pos[3], &vA, &vN);
        fn_80010CE0(&pos[3], &pos[3], &vC);
        pos += 4;
        uv[0] = 0.0f; uv[1] = 1.0f; uv[2] = 0.0f; uv[3] = 0.0f;
        uv[4] = 1.0f; uv[5] = 0.0f; uv[6] = 1.0f; uv[7] = 1.0f;
        uv += 8;
        L->a38 = (long)0x80808080UL;
        col[0] = (unsigned long)L->a38;
        col[1] = (unsigned long)L->a38;
        col[2] = (unsigned long)L->a38;
        col[3] = (unsigned long)L->a38;
        col += 4;
        el->count = el->count + 2;
    }
    g->SynchroniseITindex();
    SK(this)->a20 = 0;
    return g;
}

// ---- render ----

void TRG::Rectangles_Render() {
    if (SK(this)->p5c == 0) Rectangles_AllocLink();
    if (SK(this)->a0c == 0) return;
    Rectangles_Update();
    if (SK(this)->a14 == 0) return;
    if (AT(unsigned long, this, 0x224) != 0) return;
    K3D_geometric* g;
    if (SK(this)->a20 != 0) {
        g = Rectangles_CreateMesh();
    } else {
        g = AT(K3D_geometric*, this, 0x238);
    }
    DrawInitForSprites__3K3DFP18K3D_VisualInstance(lbl_8054E178, (char*)this + 0x6C);
    fn_8028006C(lbl_8054E178, AT(void*, this, 0x12C));
    if (AT(unsigned long, this, 0x1B4) == 0) {
        unsigned long fmt = ((K3D_geometric_V*)g)->s6();
        void* mgr = *(void**)((char*)lbl_8054E178 + 0x19E58);
        AT(unsigned long, this, 0x1B4) = GetVertexFormat__23K3D_VertexFormatManagerFUl(mgr, fmt | 0x1000);
    }
    AT(K3D_geometric*, this, 0x124) = g;
    AT(unsigned long, this, 0x7C) = 0x2002;
    void* mat = AT(void*, this, 0x12C);
    if (mat != 0) {
        void* b = *(void**)(*(char**)((char*)mat + 4));
        if (b != 0) AT(unsigned long, this, 0x7C) = *(unsigned long*)((char*)b + 0x18);
    }
}

// ---- duplicate / load / link allocation ----

void TRG::Rectangles_Duplicate(TRG* other) {
    SK(this)->p5c = 0;
    AT(void*, this, 0x220) = AT(void*, this, 0x244);
}

unsigned long* TRG::Rectangles_LoadFromBuffer(unsigned long* buf, unsigned long count) {
    char* p = (char*)buf;
    SK(this)->a0c = fn_8002CCDC(&p, 2, 0, 0);
    SK(this)->f04 = fn_8002CE54(&p, 2, 0);
    SK(this)->f08 = fn_8002CE54(&p, 2, 0);
    if (count > 2) SK(this)->a1c = fn_8002CCDC(&p, 2, 0, 0);
    if (count > 5) {
        SK(this)->f54 = fn_8002CE54(&p, 2, 0);
        SK(this)->f50 = fn_8002CE54(&p, 2, 0);
        SK(this)->a24 = fn_80026B40(fn_8002CCDC(&p, 2, 0, 0));
    }
    return (unsigned long*)p;
}

void TRG::Rectangles_AllocLink() {
    if (SK(this)->a0c == 0) {
        if (SK(this)->p5c != 0) fn_800403C4(lbl_804A807C, SK(this)->p5c);
        SK(this)->p5c = 0;
    } else {
        SK(this)->p5c = fn_800404E8(lbl_804A807C, SK(this)->p5c, SK(this)->a0c * 0x48);
    }
}

// ---- IFV accessors (ids 0x0A..0x0D are the rectangle fields, 0x04 the a24 id, 0x0B/0x0C ...) ----

void TRG::Rectangles_IFVSeti(long id, long v) {
    switch (id) {
    case 0xA:
        SK(this)->b00 = (unsigned char)v;
        return;
    case 0xC:
        if (v != 0) SK(this)->a1c = SK(this)->a1c | 2;
        else SK(this)->a1c = SK(this)->a1c & ~2UL;
        return;
    case 0xD:
        SK(this)->a58 = v;
        return;
    case 0x4:
        SK(this)->a24 = fn_80026B40((unsigned long)v);
        return;
    }
}

long TRG::Rectangles_IFVGeti(long id) {
    switch (id) {
    case 0xB:
        return SK(this)->a0c;
    case 0x4:
        return fn_80026B40(SK(this)->a24);
    }
    return 0;
}

void TRG::Rectangles_IFVSetf(long id, float v) {
    switch (id) {
    case 0xA: SK(this)->f04 = v; return;
    case 0xB: SK(this)->f08 = v; return;
    case 0xC: SK(this)->f54 = v; return;
    case 0xD: SK(this)->f50 = v; return;
    }
}

float TRG::Rectangles_IFVGetf(long id) {
    switch (id) {
    case 0xA: return SK(this)->f04;
    case 0xB: return SK(this)->f08;
    case 0xC: return SK(this)->f54;
    case 0xD: return SK(this)->f50;
    }
    return 0.0f;
}

void TRG::Rectangles_IFVSetv(long id, MTH_tt_Vector3* v) {
    switch (id) {
    case 0xA: MTH_M_VecCopy(&SK(this)->v28, v); return;
    case 0xB: MTH_M_VecCopy(&SK(this)->v40, v); return;
    case 0xC: MTH_M_VecCopy(&SK(this)->v34, v); return;
    }
}

void* TRG::Rectangles_IFVGetv(long id) {
    switch (id) {
    case 0xA: return &SK(this)->v28;
    case 0xB: return &SK(this)->v40;
    }
    return 0;
}

// ---- per-frame apply / render state ----

// box (a, b) is the volume passed to slot 2 of the graphic instance (vptr at +4); c follows it in the frame
void TRG::ApplyAlways() {
    if (fn_80282558(lbl_8054E178) == 1) return;
    struct { MTH_tt_Vector3 a; MTH_tt_Vector3 b; MTH_tt_Vector3 c; } box;
    char* m = fn_8006D108(AT(void*, this, 0x18), 1, 1);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&box.b, (MTH_tt_Vector3*)(m + 0x80), (MTH_tt_Vector3*)((char*)this + 0x50));
    m = fn_8006D108(AT(void*, this, 0x18), 1, 1);
    MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&box.c, (MTH_tt_Vector3*)(m + 0x80), (MTH_tt_Vector3*)((char*)this + 0x5C));
    ((TRG_GIView*)AT(void*, this, 0x70))->s2(&box);
    if (AT(unsigned long, this, 0x224) != 0) AT(unsigned short, this, 0x214) = AT(unsigned short, this, 0x240);
    switch (AT(unsigned long, this, 0x23C)) {
    case 1: Rectangles_Render(); break;
    case 2: Skidmarks_Render(); break;
    case 3: Profiler_Render(); break;
    case 4: XMen_Render(); break;
    }
}

void TRG::UpdateRenderState(unsigned char) {
    unsigned long vis = 0;
    long en = 1;
    unsigned long fl = f04;
    if (!(fl & 0x40)) {
        if (!(((OBJ_*)obj)->flags18 & 0x800)) en = 0;
    }
    if (en != 0) {
        if (fl & 0x08) vis = 1;
    }
    vfill21();
    if (vis) {
        char* o = (char*)obj;
        RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(*(void**)((char*)lbl_8054E090 + 0x10), (char*)this + 0x6C, (const unsigned short*)(o + 0x64), (unsigned short)*(unsigned char*)(o + 0x74));
    } else {
        RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(*(void**)((char*)lbl_8054E090 + 0x10), (char*)this + 0x6C, 0, 0);
    }
}

long TRG::po_UpdateBVChange(BV_BoundingVolume* bv) {
    ((K3D_GI_V*)((char*)this + 0x6C))->s1(bv);
    return 0;
}

extern "C" void fn_8012F948() {
}

// Registers the 16 TRG script natives on lbl_804B2904, keyed by (u16 at +0x0A + N<<16).
extern "C" void fn_8012F94C(char* self) {
#define TRG_REG_NATIVE(FN, N)                                                   \
    {                                                                           \
        TRG_NatRec_ r;                                                          \
        memset(&r, 0, 0xC);                                                     \
        r.fn = FN;                                                              \
        unsigned long v = (unsigned long)*(unsigned short*)(self + 0xA) + ((N) << 16); \
        r.val = v;                                                              \
        fn_80025B18(lbl_804B2904, v, &r);                                       \
    }
    TRG_REG_NATIVE(fn_8012FE90, 1)
    TRG_REG_NATIVE(fn_80130184, 2)
    TRG_REG_NATIVE(fn_8012FCCC, 3)
    TRG_REG_NATIVE(fn_80130464, 4)
    TRG_REG_NATIVE(fn_8012FDB8, 5)
    TRG_REG_NATIVE(fn_8012FF68, 6)
    TRG_REG_NATIVE(fn_80130058, 7)
    TRG_REG_NATIVE(fn_80130274, 8)
    TRG_REG_NATIVE(fn_80130384, 9)
    TRG_REG_NATIVE(fn_80130584, 0xA)
    TRG_REG_NATIVE(fn_801306B0, 0xB)
    TRG_REG_NATIVE(fn_801307C4, 0xC)
    TRG_REG_NATIVE(fn_80130918, 0xD)
    TRG_REG_NATIVE(fn_80130A30, 0xE)
    TRG_REG_NATIVE(fn_80130B3C, 0xF)
    TRG_REG_NATIVE(fn_80130C54, 0x10)
#undef TRG_REG_NATIVE
}

void TRG_Skid_Update_C(TRG* t) {
    if (AT(unsigned long, t, 0x23C) == 2) fn_8013119C(t);
}
