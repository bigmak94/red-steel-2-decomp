// K3D_MeshList (mesh-list instances: element table, vertex format, geometry upload, render) and the
// K3D_PARticule constructor, destructor and accessors at 0x8025D470-0x8025E6AC. Packet D0238.
// K3D_MeshList layout: +0x0C vertex format flags, +0x14 BV, +0x20 element count, +0x24 second count,
//   +0x28 element table (0x34 each: three MTH_Vec4 rows + int -1 at +0x30), +0x2C record table (0x0C each:
//   type, dirty word, flag), +0x30 K3D_VertexFormat*, +0x34 K3D_geometric source, +0x38 usage, +0x40 byte.
// K3D_PARticule: +0x14 BV, +0x20 embedded K3D_VisualInstance (its +0x10/+0x14/+0xCD/+0xCE are the words/bytes below), +0x30 word, +0x34 flags, +0xD8 self, +0xE0 block (0x18),
//   +0xED/+0xEE/+0xF2 bytes, +0x168 vertex format, +0x1A0/+0x1A4/+0x1A8 vertex formats, +0x1B4 count,
//   +0x1BC pointer table of elements (element +0x08 flag, +0x0C K3D_material, +0x2C sub-system).
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

struct MTH_tt_Vector4;
struct MTH_tt_TrMatrix { char d[0x30]; };
class K3D_VisualInstance;
class K3D_renderer;
struct K3D_material;
class K3D_VertexFormatManager;
class K3D_VertexBufferManager_WII;
class BV_BoundingVolume;
struct K3D_VertexFormat { unsigned long w0; };

extern char lbl_804A807C[0x480];            // K3D heap
extern char* lbl_8054E178;                  // K3D root (char view, offsets from the asm)
extern float lbl_8054F060;                  // 0.0f
extern float lbl_8054F078;                  // 1.0f
extern float lbl_8054F080;                  // -1.0f
extern MTH_tt_TrMatrix MTH_gt_TrMatrixIdentity;
extern char __vt__13K3D_PARticule[];

#define R_PTR(off) (*(char**)(lbl_8054E178 + (off)))
#define R_U32(off) (*(unsigned long*)(lbl_8054E178 + (off)))
#define R_F32(off) (*(float*)(lbl_8054E178 + (off)))
// K3D_VertexFormatManager is reached through root+0x20000-0x61A8.
#define K3D_VFMGR (*(K3D_VertexFormatManager**)(lbl_8054E178 + 0x19E58))

extern "C" char* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
// K3D heap free for every delete (the deleting destructor calls this).
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
extern "C" int fn_80031E0C(void* ptr);
extern "C" void* fn_800B8378(unsigned long size);
extern "C" void* __ct__8BV_OOBoxFv(void* p);
extern "C" void* fn_8022A7F8(void* p);
extern "C" void fn_8022A8A8(void* p);
extern "C" void fn_8022AC14(void* p);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void DCStoreRangeNoSync(void* p, unsigned long n);
extern "C" void fn_80038654(MTH_tt_Matrix44* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" unsigned long fn_8002CCDC(unsigned long** cur, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_8002CF88(void* dst, unsigned long** cur, unsigned long a, unsigned long b);
extern "C" void fn_8002CE84(void* dst, unsigned long** cur, unsigned long a, unsigned long b);
extern "C" void __ct__10K3D_visualFv(void* p);
extern "C" void __ct__18K3D_VisualInstanceFv(void* p);
extern "C" void __dt__10K3D_visualFv(void* p, short del);
extern "C" void __dt__18K3D_VisualInstanceFv(void* p, short del);
void MTH_Vec4Set(MTH_tt_Vector4* v, float a, float b, float c, float d);
void MTH_Matrix44MakeRotUsingX(MTH_tt_Matrix44* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44MakeRotUsingZ(MTH_tt_Matrix44* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix33MulTrNoExtra(MTH_tt_Matrix44* out, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* v, const MTH_tt_Matrix44* b);

// K3D_VisualInstance (only the offsets read in this file)
class K3D_VisualInstance {
public:
    void ForceUseFirstRLI();
    char p0[0x28];
    MTH_tt_TrMatrix mat28;                  // +0x28 world matrix (a real member: its address is CSE'd like the original)
    char p0b[0xC0 - 0x28 - 0x30];
    unsigned long w0C0;                     // +0xC0
    unsigned long w0C4;                     // +0xC4
    char p0C8[4];
    unsigned char bCC;                      // +0xCC
    char pCD;
    unsigned char bCE;                      // +0xCE
    char pCF[0x104 - 0xCF];
    long w104;                              // +0x104 (signed)
    long w108;                              // +0x108
};

struct K3D_GeomElem {                       // 0x18 bytes
    char p0[4];
    unsigned short s4;
    char p6[0x16 - 6];
    unsigned short s16;
};

// K3D_geometric: the element-table source (virtual slots used: 6, 12, 13, 21, 22).
class K3D_geometric {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();                     // +0x20 (UpdateVertexFormat)
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();                    // +0x38 (CleanGeometricData)
    virtual int vf13(unsigned long a);      // +0x3C (CleanIfOld)
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual unsigned long vf21();           // +0x5C (element count)
    virtual void* vf22(unsigned long i);    // +0x60 (element at index)
    void DrawElements(K3D_VisualInstance* vi, K3D_material* mat, K3D_renderer* rnd);
    void* po_GetColorVertexBuffer(unsigned long idx, K3D_VisualInstance* vi);
    char p4[0xC - 4];
    unsigned long w0C;                      // +0x0C vertex format flags (low 12 bits merged into the list's)
    char p10[0x5C - 0x10];
    unsigned long count5C;                  // +0x5C
    K3D_GeomElem* elems60;                  // +0x60
    char p64[0x94 - 0x64];
    unsigned long w94;                      // +0x94
    unsigned long w98;                      // +0x98
};

struct K3D_material {
    char p0[2];
    unsigned short n2;                      // +0x02
    K3D_material** arr4;                    // +0x04
    char p8[4];
    void* p0C;                              // +0x0C
    char p10[8];
    unsigned long m18;                      // +0x18
    K3D_material* po_GetSubMin(unsigned short i) const;
};

class K3D_renderer {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();                     // +0x2C
    virtual void vf10();                    // +0x30
};

class BV_BoundingVolume {
public:
    unsigned long w0;                       // +0x00 (the vtable pointer follows at +0x04)
    virtual BV_BoundingVolume* Clone();     // vtable +0x08
    void Release();
};

class K3D_S {
public:
    void SetWorldMatrix(const MTH_tt_TrMatrix* m);
};

class K3D_VertexFormatManager {
public:
    K3D_VertexFormat* GetVertexFormat(unsigned long id);
    void SetVertexFormat(K3D_VertexFormat** pp, unsigned long fmt);
    void ReleaseVertexFormat(K3D_VertexFormat* f);
};

struct K3D_VertexBuffer {                   // object at root+0x8E4
    char p0[8];
    unsigned long w8;
    char p0C[0x14 - 0xC];
    unsigned long w14;                      // size
    unsigned long w18;                      // count
    char p1C[0x28 - 0x1C];
    void* p28;                              // data
};

class K3D_VertexBufferManager_WII {
public:
    void LockStorage(unsigned long size, unsigned long off, K3D_VertexBuffer* vb, void** out, bool lock);
    char p0[0x1C];
    unsigned long w1C;                      // +0x1C
};


class K3D_GraphicInstance {
public:
    void SetBV(BV_BoundingVolume* bv);
    void SetMatrix(const MTH_tt_TrMatrix& m);
};

// The K3D render root (lbl_8054E178) with the virtual slot +0xD4 = index 51 (bind vertex streams).
class K3D_Root {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
    virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28(); virtual void f29();
    virtual void f30(); virtual void f31(); virtual void f32(); virtual void f33(); virtual void f34();
    virtual void f35(); virtual void f36(); virtual void f37(); virtual void f38(); virtual void f39();
    virtual void f40(); virtual void f41(); virtual void f42(); virtual void f43(); virtual void f44();
    virtual void f45(); virtual void f46(); virtual void f47(); virtual void f48(); virtual void f49();
    virtual void f50();
    virtual void f51(K3D_VertexFormat* fmt, unsigned long a, void** streams, unsigned long n);
    char p4[0xE4 - 4];
    void* pE4;                              // +0xE4 default colour stream
    char pE8[0x8E0 - 0xE8];
    K3D_VertexBufferManager_WII* vbm8E0;    // +0x8E0
    K3D_VertexBuffer* vb8E4;                // +0x8E4 shared element buffer
};

// --- K3D_MeshList ---------------------------------------------------------------------------------

struct K3D_MeshElem { char r0[0x10]; char r1[0x10]; char r2[0x10]; long id; };   // 0x34 bytes
struct K3D_MeshRec { long type; unsigned long dirty; unsigned long flag; };

class K3D_MeshList {
public:
    enum eInstanceColorUsage { eICU_0 = 0, eICU_1 = 1, eICU_2 = 2 };
    virtual void vf0(unsigned long del);    // deleting destructor slot
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();

    void ReleaseContent();
    void Destroy();
    unsigned long GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat);
    unsigned long UpdateVertexFormat();
    void Init(unsigned long n, eInstanceColorUsage usage, unsigned long a6, unsigned long a7);
    void Enlarge(unsigned long n);
    unsigned long u32_GetElementCount() const;
    void* pt_GetElement(unsigned long i);
    void CleanGeometricData();
    int CleanIfOld(unsigned long a);
    unsigned long* pu32_LoadFromBuffer(unsigned long* buf);
    void Render(K3D_VisualInstance* vi);
    void SetGeometry(K3D_VisualInstance* vi);

    char p0[0x08];                          // vptr (+0) and pad to +0x0C
    unsigned long w0C;                      // +0x0C flags
    char p10[0x14 - 0x10];
    BV_BoundingVolume* bv14;                // +0x14
    char p18[0x20 - 0x18];
    unsigned long n20;                      // +0x20
    unsigned long n24;                      // +0x24
    char* elems28;                          // +0x28
    K3D_MeshRec* recs2C;                    // +0x2C
    K3D_VertexFormat* vf30;                 // +0x30
    K3D_geometric* src34;                   // +0x34
    unsigned long usage38;                  // +0x38
    char p3C[0x40 - 0x3C];
    unsigned char b40;                      // +0x40
};

// K3D heap allocation (size evaluated before the heap-entry call, as in the target)
inline void* K3D_MeshAlloc(unsigned long size) {
    unsigned long sz1 = size;
    return fn_800400DC(lbl_804A807C, sz1, *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24));
}

// K3D_MeshList::ReleaseContent
void K3D_MeshList::ReleaseContent() {
    void* b = elems28;
    n20 = 0;
    n24 = 0;
    if (b) {
        fn_800403C4(lbl_804A807C, b);
        elems28 = 0;
    }
    if (recs2C) {
        fn_800403C4(lbl_804A807C, recs2C);
        recs2C = 0;
    }
    K3D_VFMGR->ReleaseVertexFormat(vf30);
    vf30 = 0;
}

// K3D_MeshList::Destroy
void K3D_MeshList::Destroy() {
    if (fn_80031E0C(this)) {
        ReleaseContent();
        bv14->Release();
        if (this) vf0(1);
    }
}

// K3D_MeshList::GetRenderMask
unsigned long K3D_MeshList::GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat) {
    unsigned long mask = 0;
    if (mat == 0 || mat->n2 == 0 || src34 == 0) return 0x2002;
    if (mat->p0C) fn_8022AC14(mat);
    K3D_GeomElem* e;
    for (unsigned long i = 0; i < src34->count5C; i++) {
        e = &src34->elems60[i];
        K3D_material* s1 = mat->po_GetSubMin(e->s4);
        if (s1) mask |= s1->m18;
        K3D_material* s2 = mat->po_GetSubMin(e->s16);
        if (s2) mask |= s2->m18;
    }
    return mask;
}

// K3D_material::po_GetSubMin (after MeshList::GetRenderMask in address order: the MeshList call is out of line)
K3D_material* K3D_material::po_GetSubMin(unsigned short i) const {
    if (i >= n2) return arr4[n2 - 1];
    return arr4[i];
}

// K3D_MeshList::UpdateVertexFormat
unsigned long K3D_MeshList::UpdateVertexFormat() {
    switch ((long)usage38) {
        case 0: w0C = 0x40000; break;
        case 1: w0C = 0x83000; break;
        case 2: w0C = 0x41000; break;
    }
    if (src34) {
        src34->vf6();
        w0C = w0C | (src34->w0C & 0xFFF);
    }
    if (vf30 == 0 || vf30->w0 != w0C) {
        K3D_VFMGR->SetVertexFormat(&vf30, w0C);
    }
    return w0C;
}

// K3D_MeshList::Init
void K3D_MeshList::Init(unsigned long n, eInstanceColorUsage usage, unsigned long a6, unsigned long a7) {
    ReleaseContent();
    usage38 = usage;
    n20 = n;
    elems28 = (char*)K3D_MeshAlloc(n20 * 0x34);
    if (a7) {
        for (unsigned long i = 0; i < n20; i++) {
            MTH_Vec4Set((MTH_tt_Vector4*)((K3D_MeshElem*)elems28)[i].r0, lbl_8054F078, lbl_8054F060, lbl_8054F060, lbl_8054F060);
            MTH_Vec4Set((MTH_tt_Vector4*)((K3D_MeshElem*)elems28)[i].r1, lbl_8054F060, lbl_8054F078, lbl_8054F060, lbl_8054F060);
            MTH_Vec4Set((MTH_tt_Vector4*)((K3D_MeshElem*)elems28)[i].r2, lbl_8054F060, lbl_8054F060, lbl_8054F078, lbl_8054F060);
            ((K3D_MeshElem*)elems28)[i].id = -1;
        }
    }
    if (a6) {
        recs2C = (K3D_MeshRec*)K3D_MeshAlloc(n20 * 12);
        for (unsigned long i = 0; i < n20; i++) {
            recs2C[i].type = 0x1b;
            recs2C[i].dirty = 0;
            recs2C[i].flag = 0;
        }
    }
}

// K3D_MeshList::Enlarge
void K3D_MeshList::Enlarge(unsigned long n) {
    if (n < n20) return;
    elems28 = (char*)fn_800404E8(lbl_804A807C, elems28, n * 0x34);
    while (n20 < n) {
        MTH_Vec4Set((MTH_tt_Vector4*)(elems28 + n20 * 0x34), lbl_8054F078, lbl_8054F060, lbl_8054F060, lbl_8054F060);
        MTH_Vec4Set((MTH_tt_Vector4*)(elems28 + n20 * 0x34 + 0x10), lbl_8054F060, lbl_8054F078, lbl_8054F060, lbl_8054F060);
        MTH_Vec4Set((MTH_tt_Vector4*)(elems28 + n20 * 0x34 + 0x20), lbl_8054F060, lbl_8054F060, lbl_8054F078, lbl_8054F060);
        *(long*)(elems28 + n20 * 0x34 + 0x30) = -1;
        n20++;
    }
}

// K3D_MeshList::u32_GetElementCount
unsigned long K3D_MeshList::u32_GetElementCount() const {
    return src34->vf21();
}

// K3D_MeshList::pt_GetElement
void* K3D_MeshList::pt_GetElement(unsigned long i) {
    return src34->vf22(i);
}

// K3D_MeshList::CleanGeometricData
void K3D_MeshList::CleanGeometricData() {
    if (src34 == 0) return;
    src34->vf12();
}

// K3D_MeshList::CleanIfOld
int K3D_MeshList::CleanIfOld(unsigned long a) {
    if (src34) return src34->vf13(a);
    return 0;
}

// fn_8025DA28 / fn_8025DA30: K3D_MeshList::GetGeometric / GetCurGeometric (return the source object)
extern "C" void* fn_8025DA28(K3D_MeshList* self) {
    return self->src34;
}

extern "C" void* fn_8025DA30(K3D_MeshList* self) {
    return self->src34;
}

// K3D_MeshList::pu32_LoadFromBuffer
unsigned long* K3D_MeshList::pu32_LoadFromBuffer(unsigned long* buf) {
    unsigned long* cur = buf;
    fn_8002CCDC(&cur, 2, 0, 0);
    n20 = fn_8002CCDC(&cur, 2, 0, 0);
    n24 = fn_8002CCDC(&cur, 2, 0, 0);
    Init(n20, eICU_0, 0, 1);
    for (unsigned long i = 0; i < n24; i++) {
        fn_8002CF88(((K3D_MeshElem*)elems28)[i].r0, &cur, 2, 0);
        fn_8002CF88(((K3D_MeshElem*)elems28)[i].r1, &cur, 2, 0);
        fn_8002CF88(((K3D_MeshElem*)elems28)[i].r2, &cur, 2, 0);
        ((K3D_MeshElem*)elems28)[i].id = fn_8002CCDC(&cur, 2, 0, 0);
        fn_8002CE84(0, &cur, 2, 0);
    }
    return cur;
}

// K3D_MeshList::Render
void K3D_MeshList::Render(K3D_VisualInstance* vi) {
    if (n24 == 0) return;
    R_U32(0x454) = vi->w0C0;
    *(K3D_MeshList**)(lbl_8054E178 + 0x42c) = this;
    R_U32(0x418) = vi->w0C4;
    *(const MTH_tt_TrMatrix**)(lbl_8054E178 + 0x440) = &vi->mat28;
    ((K3D_S*)lbl_8054E178)->SetWorldMatrix(&vi->mat28);
    *(K3D_VisualInstance**)(lbl_8054E178 + 0x430) = vi;
    R_U32(0x428) = (*(K3D_VisualInstance**)(lbl_8054E178 + 0x430)) ? (*(K3D_VisualInstance**)(lbl_8054E178 + 0x430))->bCC : 0;
    SetGeometry(vi);
    ((K3D_renderer*)R_PTR(0x104))->vf9();
    switch ((long)usage38) {
        case 0:
            R_U32(0x424) &= ~0x18UL;
            R_U32(0x420) = R_U32(0x424);
            break;
        case 2:
            R_U32(0x424) &= ~0x10UL;
            R_U32(0x420) = R_U32(0x424);
            break;
    }
    vi->bCE = b40;
    src34->DrawElements(vi, (K3D_material*)R_PTR(0x454), (K3D_renderer*)R_PTR(0x104));
    ((K3D_renderer*)R_PTR(0x104))->vf10();
    ((K3D_VertexBuffer*)R_PTR(0x8e4))->w18 = 0;
    *(K3D_VisualInstance**)(lbl_8054E178 + 0x430) = 0;
}

// K3D_MeshList::SetGeometry: gathers the vertex streams (geometry, optional instance colour streams 1/2,
// element buffer), rebuilds the dirty camera-facing elements (record types 7/8/9: billboard rotation from
// the camera position at root+0x698 and the camera axis at root+0x678), uploads the element table to the
// shared element vertex buffer and binds everything through the root's virtual slot 51.
// The paired-single parts are asm blocks on register floats (x/y/z reused as in the original); the address
// registers and the -1.0f are set inside the loop so the compiler hoists them like the original.
// The stream array has 10 entries (only 4 are ever used): CodeWarrior sorts stack locals by size, and the original
// array sits above the three 0x40-byte matrices, which a 0x20-byte array would not (9 or 10 entries give the same code).
void K3D_MeshList::SetGeometry(K3D_VisualInstance* vi) {
    register MTH_tt_Vector3* _t;
    register MTH_tt_Vector3* _pos;
    register MTH_tt_Vector3* _sc;
    MTH_tt_Vector3 pos;
    MTH_tt_Vector3 scale;
    MTH_tt_Vector3 t;
    void* out;
    void* ptrs[10];
    unsigned long fl = vf30->w0;
    unsigned long cnt = 1;
    K3D_Root* root;
    ptrs[0] = (void*)src34->w94;
    root = (K3D_Root*)lbl_8054E178;
    if (fl & 0x1000) {
        void* c;
        if (vi->w104 >= 0) {
            c = src34->po_GetColorVertexBuffer((unsigned long)vi->w104, 0);
            if (c == 0) c = root->pE4;
        } else {
            c = root->pE4;
        }
        ptrs[cnt++] = c;
    }
    if (fl & 0x2000) {
        void* c;
        if (vi->w108 >= 0) {
            c = src34->po_GetColorVertexBuffer((unsigned long)vi->w108, 0);
            if (c == 0) c = root->pE4;
        } else {
            c = root->pE4;
        }
        ptrs[cnt++] = c;
    }
    ptrs[cnt++] = root->vb8E4;

    if (recs2C) {
        for (unsigned long i = 0; i < n24; i++) {
            register char* r;
            K3D_MeshRec* rec = &recs2C[i];
            if (rec->dirty == 0) continue;
            register float m1 = -1.0f;
            _t = &t;
            _pos = &pos;
            _sc = &scale;
            r = lbl_8054E178;
            if ((unsigned long)(rec->type - 7) <= 2) {
                MTH_tt_Matrix44 b0;
                MTH_tt_Matrix44 m70;
                MTH_tt_Matrix44 cm;
                cm.m[0][0] = ((float*)((K3D_MeshElem*)elems28)[i].r0)[0];
                cm.m[1][0] = ((float*)((K3D_MeshElem*)elems28)[i].r0)[4];
                cm.m[2][0] = ((float*)((K3D_MeshElem*)elems28)[i].r0)[8];
                cm.m[0][1] = ((float*)((K3D_MeshElem*)elems28)[i].r0)[1];
                cm.m[1][1] = ((float*)((K3D_MeshElem*)elems28)[i].r0)[5];
                cm.m[2][1] = ((float*)((K3D_MeshElem*)elems28)[i].r0)[9];
                cm.m[0][2] = ((float*)((K3D_MeshElem*)elems28)[i].r0)[2];
                cm.m[1][2] = ((float*)((K3D_MeshElem*)elems28)[i].r0)[6];
                cm.m[2][2] = ((float*)((K3D_MeshElem*)elems28)[i].r0)[10];
                {
                    register float x, y, z, w;
                    y = ((float*)((K3D_MeshElem*)elems28)[i].r0)[7];
                    x = ((float*)((K3D_MeshElem*)elems28)[i].r0)[3];
                    z = ((float*)((K3D_MeshElem*)elems28)[i].r0)[11];
                    asm {
                        ps_merge00 x, x, y
                        psq_st x, 0(_t), 0, 0
                    }
                    t.z = z;
                    asm {
                        psq_l y, 0x698(r), 0, 0
                        ps_sub z, y, x
                        psq_st z, 0(_pos), 0, 0
                        psq_l y, 8(_t), 1, 0
                        psq_l w, 0x6a0(r), 1, 0
                        ps_sub w, w, y
                        psq_st w, 8(_pos), 1, 0
                    }
                    if (rec->flag) {
                        asm {
                            ps_neg y, z
                            psq_st y, 0(_pos), 0, 0
                        }
                        pos.z = -pos.z;
                    }
                }
                {
                    register float s;
                    asm {
                        psq_l s, 0x678(r), 0, 0
                        ps_muls0 s, s, m1
                        psq_st s, 0(_sc), 0, 0
                        psq_l s, 0x680(r), 1, 0
                        ps_muls0 s, s, m1
                        psq_st s, 8(_sc), 1, 0
                    }
                }
                if (recs2C[i].type == 8) fn_80038654(&b0, &pos, _sc);
                else if (recs2C[i].type == 9) MTH_Matrix44MakeRotUsingZ(&b0, &pos, _sc);
                else MTH_Matrix44MakeRotUsingX(&b0, &pos, _sc);
                float f;
                f = b0.m[0][1]; b0.m[0][1] = b0.m[1][0]; b0.m[1][0] = f;
                f = b0.m[0][2]; b0.m[0][2] = b0.m[2][0]; b0.m[2][0] = f;
                f = b0.m[1][2]; b0.m[1][2] = b0.m[2][1]; b0.m[2][1] = f;
                MTH_Matrix33MulTrNoExtra(&m70, &b0, (MTH_tt_Vector3*)b0.m[3], &cm);
                ((float*)((K3D_MeshElem*)elems28)[i].r0)[0] = m70.m[0][0];
                ((float*)((K3D_MeshElem*)elems28)[i].r0)[4] = m70.m[1][0];
                ((float*)((K3D_MeshElem*)elems28)[i].r0)[8] = m70.m[2][0];
                ((float*)((K3D_MeshElem*)elems28)[i].r0)[1] = m70.m[0][1];
                ((float*)((K3D_MeshElem*)elems28)[i].r0)[5] = m70.m[1][1];
                ((float*)((K3D_MeshElem*)elems28)[i].r0)[9] = m70.m[2][1];
                ((float*)((K3D_MeshElem*)elems28)[i].r0)[2] = m70.m[0][2];
                ((float*)((K3D_MeshElem*)elems28)[i].r0)[6] = m70.m[1][2];
                ((float*)((K3D_MeshElem*)elems28)[i].r0)[10] = m70.m[2][2];
            }
            recs2C[i].dirty = 0;
        }
    }

    root->vbm8E0->LockStorage(n24 * 0x34, 0, root->vb8E4, &out, true);
    memcpy(out, elems28, n24 * 0x34);
    {
        K3D_VertexBuffer* vb = root->vb8E4;
        K3D_VertexBufferManager_WII* vbm = root->vbm8E0;
        DCStoreRangeNoSync(vb->p28, vb->w14);
        vbm->w1C = 1;
    }
    root->vb8E4->w18 = n24;
    root->vb8E4->w8 = 0x30;
    root->f51(vf30, src34->w98, ptrs, cnt);
}

// --- K3D_PARticule ---------------------------------------------------------------------------------

struct PAR_Tbl { unsigned short idx; char pad[0xE4 - 2]; };
struct PAR_Sub {
    char p0[4];
    unsigned long w4;
    char p8[0x54 - 8];
    long w54;
    char p58[0x248 - 0x58];
    long n248;
    PAR_Tbl* tbl24C;
};
struct PAR_Elem {
    char p0[8];
    unsigned long w8;
    K3D_material* mat0C;
    char p10[0x2C - 0x10];
    PAR_Sub* sub2C;
};

// Head of the K3D_VisualInstance embedded at +0x20 (the object continues over the following fields).
struct K3D_VIBody { char p[0x10]; };

class K3D_PARticule {
public:
    virtual ~K3D_PARticule();
    void ReleaseContent();
    void Destroy();
    unsigned long GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat);
    void SetNumberSubSystemElement(unsigned long n);
    unsigned long UpdateVertexFormat();
    void Duplicate(K3D_PARticule* d);
    void InitVisualInstance();

    char p4[0x14 - 4];
    BV_BoundingVolume* bv14;                // +0x14
    char p18[0x20 - 0x18];
    K3D_VIBody vi20;                        // +0x20 embedded K3D_VisualInstance (a K3D_GraphicInstance)
    unsigned long w30;                      // +0x30
    unsigned long w34;                      // +0x34
    char p38[0xD8 - 0x38];
    void* pd8;                              // +0xD8
    char pDC[4];
    void* pe0;                              // +0xE0
    char pE4[0xED - 0xE4];
    unsigned char bED;                      // +0xED
    unsigned char bEE;                      // +0xEE
    char pEF[0xF2 - 0xEF];
    unsigned char bF2;                      // +0xF2
    char pF3[0x168 - 0xF3];
    K3D_VertexFormat* vf168;                // +0x168
    char p16C[0x1A0 - 0x16C];
    K3D_VertexFormat* vf1A0;                // +0x1A0
    K3D_VertexFormat* vf1A4;                // +0x1A4
    K3D_VertexFormat* vf1A8;                // +0x1A8
    unsigned long w1AC;                     // +0x1AC
    unsigned long w1B0;                     // +0x1B0
    unsigned long n1B4;                     // +0x1B4
    unsigned long w1B8;                     // +0x1B8
    void** buf1BC;                          // +0x1BC
};


// fn_8025E0AC: K3D_PARticule constructor body
extern "C" K3D_PARticule* fn_8025E0AC(K3D_PARticule* self) {
    __ct__10K3D_visualFv(self);
    *(void**)self = (void*)__vt__13K3D_PARticule;
    __ct__18K3D_VisualInstanceFv(&self->vi20);
    self->vf1A0 = 0;
    self->vf1A4 = 0;
    self->vf1A8 = 0;
    self->pd8 = self;
    self->pe0 = 0;
    void* p = fn_800B8378(0x28);
    if (p) p = __ct__8BV_OOBoxFv(p);
    self->bv14 = (BV_BoundingVolume*)p;
    ((K3D_GraphicInstance*)(&self->vi20))->SetBV(self->bv14);
    self->w34 = 0xC42F5;
    self->w34 &= ~4UL;
    self->w34 &= ~0x80UL;
    self->w34 |= 0x1000000;
    self->bEE = 1;
    self->bED = 3;
    if (*(unsigned char*)(lbl_8054E178 + 0xd24) > 1) self->bF2 = 1;
    else self->bF2 = 0;
    self->n1B4 = 0;
    self->w1B8 = 0;
    self->buf1BC = 0;
    self->w1AC = 0;
    self->w1B0 = 0;
    return self;
}

// K3D_PARticule::~K3D_PARticule (the deleting variant is generated from this body and operator delete)
K3D_PARticule::~K3D_PARticule() {
    ReleaseContent();
    __dt__18K3D_VisualInstanceFv(&vi20, -1);
    __dt__10K3D_visualFv(this, 0);
}

// K3D_PARticule::SetNumberSubSystemElement
void K3D_PARticule::SetNumberSubSystemElement(unsigned long n) {
    if (n1B4 != n || buf1BC == 0) {
        buf1BC = (void**)fn_800404E8(lbl_804A807C, buf1BC, n * 4);
        n1B4 = n;
    }
}

// K3D_PARticule::ReleaseContent
void K3D_PARticule::ReleaseContent() {
    if (buf1BC) fn_800403C4(lbl_804A807C, buf1BC);
    buf1BC = 0;
    n1B4 = 0;
    K3D_VFMGR->ReleaseVertexFormat(vf1A0);
    vf1A0 = 0;
    K3D_VFMGR->ReleaseVertexFormat(vf1A4);
    vf1A4 = 0;
    K3D_VFMGR->ReleaseVertexFormat(vf1A8);
    vf1A8 = 0;
    if (bv14) {
        bv14->Release();
        bv14 = 0;
    }
    if (pe0) {
        fn_8022A8A8(pe0);
        pe0 = 0;
    }
    ((K3D_GraphicInstance*)(&vi20))->SetBV(0);
}

// K3D_PARticule::Destroy
void K3D_PARticule::Destroy() {
    if (fn_80031E0C(this)) {
        ReleaseContent();
        delete this;
    }
}

// K3D_PARticule::GetRenderMask (the material argument is not read; po_GetSubMin is written out in place)
unsigned long K3D_PARticule::GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat) {
    unsigned long mask = 0;
    if (n1B4 == 0) return 0x2002;
    for (unsigned long i = 0; i < n1B4; i++) {
        PAR_Elem* e = (PAR_Elem*)buf1BC[i];
        if (e == 0 || e->w8 == 0 || e->sub2C == 0) continue;
        if (e->sub2C->w54 == 4) {
            if (e->sub2C->w4) {
                mask |= 8;
                mask &= ~0x2000UL;
                mask |= 0x60000000;
            } else {
                mask |= 0x2002;
            }
            continue;
        }
        if (e->mat0C == 0) {
            mask |= 0x2002;
            continue;
        }
        if (e->mat0C->p0C) fn_8022AC14(e->mat0C);
        {
            K3D_material* m;
            PAR_Sub* sub = e->sub2C;
            for (unsigned long j = 0; j < sub->n248; j++) {
                K3D_material* s;
                m = e->mat0C;
                unsigned short n = m->n2;
                if (sub->tbl24C[j].idx >= n) s = m->arr4[n - 1];
                else s = m->arr4[sub->tbl24C[j].idx];
                if (s) mask |= s->m18;
            }
        }
    }
    if (mask == 0) mask = 0x2002;
    return mask;
}

// K3D_PARticule::UpdateVertexFormat
unsigned long K3D_PARticule::UpdateVertexFormat() {
    vf1A0 = K3D_VFMGR->GetVertexFormat(0x1b);
    vf1A4 = K3D_VFMGR->GetVertexFormat(0x2f);
    vf1A8 = K3D_VFMGR->GetVertexFormat(0xb);
    return 0x1b;
}

// K3D_PARticule::Duplicate (this is the source, d the copy)
void K3D_PARticule::Duplicate(K3D_PARticule* d) {
    if (d->bv14) d->bv14->Release();
    d->bv14 = bv14->Clone();
    d->InitVisualInstance();
    d->bED = bED;
    d->bF2 = bF2;
    d->w30 = w30;
}

// K3D_PARticule::InitVisualInstance
void K3D_PARticule::InitVisualInstance() {
    if (pe0 == 0) {
        void* p = fn_800400DC(lbl_804A807C, 0x18, *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24));
        if (p) p = fn_8022A7F8(p);
        pe0 = p;
    }
    ((K3D_VisualInstance*)(&vi20))->ForceUseFirstRLI();
    ((K3D_GraphicInstance*)(&vi20))->SetMatrix(MTH_gt_TrMatrixIdentity);
    if (bv14 == 0) {
        void* p = fn_800B8378(0x28);
        if (p) p = __ct__8BV_OOBoxFv(p);
        bv14 = (BV_BoundingVolume*)p;
    }
    ((K3D_GraphicInstance*)(&vi20))->SetBV(bv14);
    if (vf168 == 0) vf168 = K3D_VFMGR->GetVertexFormat(0x1b);
}
