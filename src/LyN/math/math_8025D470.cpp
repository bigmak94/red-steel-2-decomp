// K3D_MeshList (mesh-list instances: element table, vertex format, geometry upload, render) and the
// K3D_PARticule constructor, destructor and accessors at 0x8025D470-0x8025E6AC. Packet D0238.
// K3D_MeshList layout: +0x0C vertex format flags, +0x14 BV, +0x20 element count, +0x24 second count,
//   +0x28 element table (0x34 each: three MTH_Vec4 rows + int -1 at +0x30), +0x2C record table (0x0C each:
//   type, dirty word, flag), +0x30 K3D_VertexFormat*, +0x34 K3D_geometric source, +0x38 usage, +0x40 byte.
// K3D_PARticule: +0x14 BV, +0x20 K3D_GraphicInstance, +0x30 word, +0x34 flags, +0xD8 self, +0xE0 block (0x18),
//   +0xED/+0xEE/+0xF2 bytes, +0x168 vertex format, +0x1A0/+0x1A4/+0x1A8 vertex formats, +0x1B4 count,
//   +0x1BC pointer table of elements (element +0x08 flag, +0x0C K3D_material, +0x2C sub-system).
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

struct MTH_tt_Vector4;
struct MTH_tt_TrMatrix;
class K3D_VisualInstance;
class K3D_renderer;
struct K3D_material;
class K3D_VertexFormatManager;
class K3D_VertexBufferManager_WII;
class BV_BoundingVolume;
struct K3D_VertexBuffer;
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
extern "C" int fn_80031E0C();
extern "C" void* fn_800B8378(unsigned long size);
extern "C" void* __ct__8BV_OOBoxFv(void* p);
extern "C" void fn_8022A7F8(void* p);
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
    char p0[0xC0];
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
    char p4[0x5C - 4];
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

class K3D_VertexBufferManager_WII {
public:
    void LockStorage(unsigned long size, unsigned long off, K3D_VertexBuffer* vb, void** out, bool lock);
};

struct K3D_VBuf {                           // object at root+0x8E4
    char p0[8];
    unsigned long w8;
    char p0C[0xC];
    unsigned long w14;                      // size
    unsigned long w18;                      // count
    char p1C[0x28 - 0x1C];
    void* p28;                              // data
};

class K3D_GraphicInstance {
public:
    void SetBV(BV_BoundingVolume* bv);
    void SetMatrix(const MTH_tt_TrMatrix& m);
};

// --- K3D_MeshList ---------------------------------------------------------------------------------

struct K3D_MeshRec { unsigned long type; unsigned long dirty; unsigned long flag; };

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
    if (fn_80031E0C()) {
        ReleaseContent();
        bv14->Release();
        if (this) vf0(1);
    }
}

// K3D_MeshList::GetRenderMask
// NONMATCHING: 99% register allocation in the material loop (logic matches)
unsigned long K3D_MeshList::GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat) {
    unsigned long mask = 0;
    if (mat == 0 || mat->n2 == 0 || src34 == 0) return 0x2002;
    if (mat->p0C) fn_8022AC14(mat);
    for (unsigned long i = 0; i < src34->count5C; i++) {
        K3D_GeomElem* e = &src34->elems60[i];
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
// NONMATCHING: 98% call/compare scheduling around SetVertexFormat (logic matches)
unsigned long K3D_MeshList::UpdateVertexFormat() {
    switch (usage38) {
        case 0: w0C = 0x40000; break;
        case 1: w0C = 0x83000; break;
        case 2: w0C = 0x41000; break;
    }
    if (src34) {
        src34->vf6();
        w0C = w0C | (src34->w94 & 0xFFF);
    }
    if (vf30 == 0 || vf30->w0 != w0C) {
        K3D_VFMGR->SetVertexFormat(&vf30, w0C);
    }
    return w0C;
}

// K3D_MeshList::Init
// NONMATCHING: 88% parameter register assignment and element loop scheduling (logic matches)
void K3D_MeshList::Init(unsigned long n, eInstanceColorUsage usage, unsigned long a6, unsigned long a7) {
    ReleaseContent();
    unsigned long sz = n * 0x34;
    usage38 = usage;
    n20 = n;
    elems28 = (char*)fn_800400DC(lbl_804A807C, sz, *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24));
    if (a7) {
        for (unsigned long i = 0, off = 0; i < n20; i++, off += 0x34) {
            MTH_Vec4Set((MTH_tt_Vector4*)(elems28 + off), lbl_8054F078, lbl_8054F060, lbl_8054F060, lbl_8054F060);
            MTH_Vec4Set((MTH_tt_Vector4*)(elems28 + off + 0x10), lbl_8054F060, lbl_8054F078, lbl_8054F060, lbl_8054F060);
            MTH_Vec4Set((MTH_tt_Vector4*)(elems28 + off + 0x20), lbl_8054F060, lbl_8054F060, lbl_8054F078, lbl_8054F060);
            *(long*)(elems28 + off + 0x30) = -1;
        }
    }
    if (a6) {
        recs2C = (K3D_MeshRec*)fn_800400DC(lbl_804A807C, n20 * 12, *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24));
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
// NONMATCHING: 99% register use across the stream reads (logic matches)
unsigned long* K3D_MeshList::pu32_LoadFromBuffer(unsigned long* buf) {
    unsigned long* cur = buf;
    fn_8002CCDC(&cur, 2, 0, 0);
    n20 = fn_8002CCDC(&cur, 2, 0, 0);
    n24 = fn_8002CCDC(&cur, 2, 0, 0);
    Init(n20, eICU_0, 0, 1);
    for (unsigned long i = 0, off = 0; i < n24; i++, off += 0x34) {
        fn_8002CF88(elems28 + off, &cur, 2, 0);
        fn_8002CF88(elems28 + off + 0x10, &cur, 2, 0);
        fn_8002CF88(elems28 + off + 0x20, &cur, 2, 0);
        *(unsigned long*)(elems28 + off + 0x30) = fn_8002CCDC(&cur, 2, 0, 0);
        fn_8002CE84(0, &cur, 2, 0);
    }
    return cur;
}

// K3D_MeshList::Render
// NONMATCHING: 93% root reloads and register use around the renderer calls (logic matches)
void K3D_MeshList::Render(K3D_VisualInstance* vi) {
    if (n24 == 0) return;
    R_U32(0x454) = vi->w0C0;
    *(K3D_MeshList**)(lbl_8054E178 + 0x42c) = this;
    R_U32(0x418) = vi->w0C4;
    *(char**)(lbl_8054E178 + 0x440) = (char*)vi + 0x28;
    ((K3D_S*)lbl_8054E178)->SetWorldMatrix((const MTH_tt_TrMatrix*)((char*)vi + 0x28));
    *(K3D_VisualInstance**)(lbl_8054E178 + 0x430) = vi;
    {
        K3D_VisualInstance* cur = *(K3D_VisualInstance**)(lbl_8054E178 + 0x430);
        R_U32(0x428) = cur ? cur->bCC : 0;
    }
    SetGeometry(vi);
    ((K3D_renderer*)R_PTR(0x104))->vf9();
    if (usage38 == 0) {
        R_U32(0x424) &= ~0x18UL;
        R_U32(0x420) = R_U32(0x424);
    } else if (usage38 == 2) {
        R_U32(0x424) &= ~0x10UL;
        R_U32(0x420) = R_U32(0x424);
    }
    vi->bCE = b40;
    src34->DrawElements(vi, (K3D_material*)R_PTR(0x454), (K3D_renderer*)R_PTR(0x104));
    ((K3D_renderer*)R_PTR(0x104))->vf10();
    ((K3D_VBuf*)R_PTR(0x8e4))->w18 = 0;
    *(K3D_VisualInstance**)(lbl_8054E178 + 0x430) = 0;
}

// K3D_MeshList::SetGeometry
// NONMATCHING: 43% original uses paired-single psq_l/ps_* math and different register use; C logic follows the asm
void K3D_MeshList::SetGeometry(K3D_VisualInstance* vi) {
    K3D_geometric* g = src34;
    unsigned long fl = vf30->w0;
    void* ptrs[4];
    unsigned long cnt = 1;
    ptrs[0] = (void*)g->w94;
    if (fl & 0x1000) {
        void* c = 0;
        if (vi->w104 >= 0) c = g->po_GetColorVertexBuffer((unsigned long)vi->w104, 0);
        if (!c) c = R_PTR(0xE4);
        ptrs[cnt++] = c;
    }
    if (fl & 0x2000) {
        void* c = 0;
        if (vi->w108 >= 0) c = g->po_GetColorVertexBuffer((unsigned long)vi->w108, 0);
        if (!c) c = R_PTR(0xE4);
        ptrs[cnt++] = c;
    }
    ptrs[cnt++] = R_PTR(0x8e4);

    if (recs2C) {
        for (unsigned long i = 0; i < n24; i++) {
            K3D_MeshRec* rec = &recs2C[i];
            if (rec->dirty == 0) continue;
            char* e = elems28 + i * 0x34;
            float* p = (float*)e;
            if (rec->type - 7 <= 2) {
                MTH_tt_Vector3 pos, scale;
                pos.x = R_F32(0x698) - p[3];
                pos.y = R_F32(0x69C) - p[7];
                pos.z = R_F32(0x6A0) - p[11];
                if (rec->flag) {
                    pos.x = -pos.x;
                    pos.y = -pos.y;
                    pos.z = -pos.z;
                }
                scale.x = R_F32(0x678) * lbl_8054F080;
                scale.y = R_F32(0x67C) * lbl_8054F080;
                scale.z = R_F32(0x680) * lbl_8054F080;
                MTH_tt_Matrix44 b0, m70, cm;
                if (rec->type == 8) fn_80038654(&b0, &pos, &scale);
                else if (rec->type == 9) MTH_Matrix44MakeRotUsingZ(&b0, &pos, &scale);
                else MTH_Matrix44MakeRotUsingX(&b0, &pos, &scale);
                float t;
                t = b0.m[0][1]; b0.m[0][1] = b0.m[1][0]; b0.m[1][0] = t;
                t = b0.m[0][2]; b0.m[0][2] = b0.m[2][0]; b0.m[2][0] = t;
                t = b0.m[1][2]; b0.m[1][2] = b0.m[2][1]; b0.m[2][1] = t;
                MTH_tt_Vector3 tr;
                tr.x = b0.m[3][0];
                tr.y = b0.m[3][1];
                tr.z = b0.m[3][2];
                for (int r = 0; r < 3; r++)
                    for (int c = 0; c < 3; c++)
                        cm.m[r][c] = p[r * 4 + c];
                MTH_Matrix33MulTrNoExtra(&m70, &b0, &tr, &cm);
                for (int r = 0; r < 3; r++)
                    for (int c = 0; c < 3; c++)
                        p[r * 4 + c] = m70.m[r][c];
            }
            rec->dirty = 0;
        }
    }

    K3D_VertexBufferManager_WII* vbm = (K3D_VertexBufferManager_WII*)R_PTR(0x8e0);
    K3D_VBuf* vb = (K3D_VBuf*)R_PTR(0x8e4);
    void* out = 0;
    vbm->LockStorage(n24 * 0x34, 0, (K3D_VertexBuffer*)vb, &out, true);
    memcpy(out, elems28, n24 * 0x34);
    DCStoreRangeNoSync(vb->p28, vb->w14);
    *(unsigned long*)((char*)vbm + 0x1c) = 1;
    vb->w18 = n24;
    vb->w8 = 0x30;
    typedef void (*VFn)(void* self, K3D_VertexFormat* f, unsigned long a, void** p, unsigned long n);
    void** vt = *(void***)lbl_8054E178;
    ((VFn)vt[0xd4 / 4])(lbl_8054E178, vf30, g->w98, ptrs, cnt);
}

// --- K3D_PARticule ---------------------------------------------------------------------------------

struct PAR_Tbl { unsigned short idx; char pad[0xE4 - 2]; };
struct PAR_Sub {
    char p0[4];
    unsigned long w4;
    char p8[0x54 - 8];
    unsigned long w54;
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
    char gi20[0x30 - 0x20];                 // +0x20 K3D_GraphicInstance (embedded)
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

// Duplicate's BV clone: the object's vtable pointer sits at +4 and slot 2 is the clone.
typedef void* (*BVClone_fn)(void* o);
inline void* BV_Clone(void* o) {
    void** vt = *(void***)((char*)o + 4);
    return ((BVClone_fn)vt[2])(o);
}

// fn_8025E0AC: K3D_PARticule constructor body
// NONMATCHING: 88% ctor register use and flag-word scheduling (logic matches)
extern "C" K3D_PARticule* fn_8025E0AC(K3D_PARticule* self) {
    __ct__10K3D_visualFv(self);
    *(void**)self = (void*)__vt__13K3D_PARticule;
    __ct__18K3D_VisualInstanceFv((char*)self + 0x20);
    self->vf1A0 = 0;
    self->vf1A4 = 0;
    self->vf1A8 = 0;
    self->pd8 = self;
    self->pe0 = 0;
    void* p = fn_800B8378(0x28);
    if (p) p = __ct__8BV_OOBoxFv(p);
    self->bv14 = (BV_BoundingVolume*)p;
    ((K3D_GraphicInstance*)((char*)self + 0x20))->SetBV(self->bv14);
    unsigned long f = 0xC0000;
    f += 0x42F5;
    f &= ~4UL;
    f &= ~0x80UL;
    f |= 0x1000000;
    self->bEE = 1;
    self->w34 = f;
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
    __dt__18K3D_VisualInstanceFv((char*)this + 0x20, -1);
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
// NONMATCHING: 94% store ordering in the release sequence (logic matches)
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
    if (bv14) bv14->Release();
    bv14 = 0;
    if (pe0) fn_8022A8A8(pe0);
    pe0 = 0;
    ((K3D_GraphicInstance*)((char*)this + 0x20))->SetBV(0);
}

// K3D_PARticule::Destroy
void K3D_PARticule::Destroy() {
    if (fn_80031E0C()) {
        ReleaseContent();
        delete this;
    }
}

// K3D_PARticule::GetRenderMask (the material argument is not read)
// NONMATCHING: 87% counted loop register allocation (ctr loop, logic matches)
unsigned long K3D_PARticule::GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat) {
    unsigned long mask = 0;
    if (n1B4 == 0) return 0x2002;
    for (unsigned long i = 0; i < n1B4; i++) {
        PAR_Elem* e = (PAR_Elem*)buf1BC[i];
        if (e == 0 || e->w8 == 0) continue;
        PAR_Sub* sub = e->sub2C;
        if (sub == 0) continue;
        if (sub->w54 == 4) {
            if (sub->w4 == 0) mask |= 0x2002;
            else mask = ((mask | 8) & ~0x2000UL) | 0x60000000UL;
            continue;
        }
        K3D_material* m = e->mat0C;
        if (m == 0) {
            mask |= 0x2002;
            continue;
        }
        if (m->p0C) fn_8022AC14(m);
        for (unsigned long j = 0, cnt = sub->n248; j < cnt; j++) {
            unsigned short idx = sub->tbl24C[j].idx;
            K3D_material* s;
            if (idx >= m->n2) s = m->arr4[m->n2 - 1];
            else s = m->arr4[idx];
            if (s) mask |= s->m18;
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
// NONMATCHING: 99% register allocation (logic matches)
void K3D_PARticule::Duplicate(K3D_PARticule* d) {
    if (d->bv14) d->bv14->Release();
    d->bv14 = (BV_BoundingVolume*)BV_Clone(bv14);
    d->InitVisualInstance();
    d->bED = bED;
    d->bF2 = bF2;
    d->w30 = w30;
}

// K3D_PARticule::InitVisualInstance
// NONMATCHING: 91% this+0x20 is recomputed per call in the original, the compiler keeps one copy
void K3D_PARticule::InitVisualInstance() {
    if (pe0 == 0) {
        void* p = fn_800400DC(lbl_804A807C, 0x18, *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24));
        if (p) fn_8022A7F8(p);
        pe0 = p;
    }
    ((K3D_VisualInstance*)((char*)this + 0x20))->ForceUseFirstRLI();
    ((K3D_GraphicInstance*)((char*)this + 0x20))->SetMatrix(MTH_gt_TrMatrixIdentity);
    if (bv14 == 0) {
        void* p = fn_800B8378(0x28);
        if (p) p = __ct__8BV_OOBoxFv(p);
        bv14 = (BV_BoundingVolume*)p;
    }
    ((K3D_GraphicInstance*)((char*)this + 0x20))->SetBV(bv14);
    if (vf168 == 0) vf168 = K3D_VFMGR->GetVertexFormat(0x1b);
}
