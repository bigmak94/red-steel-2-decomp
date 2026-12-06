// K3D render object, 0x80281728-0x802825D4: default sub-material set-up, K3D template-kind lists, the
// per-frame hooks (BeforeEngine / BeforeApplyAlways / BeforeFrame), Reinit, the draw mask accessors and Destroy.
// Globals: lbl_804A807C = engine heap; lbl_8054E178 = K3D render object (K3D_S); lbl_8054E17C = async-template flag.
#include "LyN/lyn.h"

extern "C" void* memset(void* p, int c, unsigned long n);

class K3D;
class K3D_template_kind;
class K3D_tt_DumObj_;

// TOOvector-style list used by the template-kind registers: data @0, stride @4, count @0xC.
struct K3D_TList_ {
    void* data;                     // 0x00
    unsigned long stride;           // 0x04
    unsigned long u08;              // 0x08
    unsigned long count;            // 0x0C
    unsigned long u10;              // 0x10
};

// Pool of fixed-size records (lbl_8054DE48 and friends): free-list head, count, used flag and the record array.
struct K3D_Pool_ {
    unsigned long freeHead;         // 0x00 index of the first free record (0xFFFFFFFF = none)
    long count;                     // 0x04
    long used;                      // 0x08
    char* items;                    // 0x0C
};

// Array of pointers to pools: items @0, count @4, capacity @8.
struct K3D_PoolList_ {
    K3D_Pool_** items;              // 0x00
    long count;                     // 0x04
    unsigned long cap;              // 0x08
};

// Default sub-material (K3D::po_GetDefaultSubMaterial): the material object and its sub-structure at 0x0C.
class K3D_material_atomic {
public:
    unsigned short s00;             // 0x00
    char p02[0x2];
    long f04;                       // 0x04
    float f08;                      // 0x08
    void* p0C;                      // 0x0C
    unsigned long f10;              // 0x10
    char p14[0x4];
    void* p18;                      // 0x18
    unsigned long f1C;              // 0x1C
    unsigned long f20;              // 0x20
    unsigned long f24;              // 0x24
    void AllocTemplate(unsigned short n);
};

class K3D_texturelist {
public:
    void ReinitProcedural();
    void UpdateProcedural();
    void Close();
};

class K3D_HLSLlist {
public:
    void Close();
};

class K3D_SymmetryData {
public:
    static void ClearSymmetryInstances();
    static void InitSymmetryInstances();
};

class K3D_RenderParamsManager {
public:
    void Reset();
};

class K3D_GOM {
public:
    static void UnRegisterAll();
};

class UniqueNormalArray {
public:
    static void DestroyInstance();
};

extern "C" void __dt__23K3D_RenderParamsManagerFv(void* p, long flags);

// Engine heap and globals.
extern char lbl_804A807C[0x480];
extern void* lbl_8054E178;          // K3D render object (its texture list is at +0x498)
extern long lbl_8054E17C;           // async template flag
extern void* lbl_8054E194;          // camera record: matrices at +0x8C and +0xCC
extern void* lbl_8054E090;          // template object (released in Destroy)
extern void* lbl_8054E0F0;          // pool lists
extern void* lbl_8054DE44;
extern void* lbl_8054DE48;
extern void* lbl_8054DF60;
extern float lbl_8054E0E8;
extern float lbl_8054DBAC;
extern float lbl_8054DBB8;
extern float lbl_8054F060;          // 0.0f
extern float lbl_8054F078;          // 1.0f

// Unnamed engine functions called from this file.
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long tag);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_8022F27C(void* p);
extern "C" void* fn_80229D64(void* p);
extern "C" void* fn_8022F514(void* p);
extern "C" void fn_80025230(void* list, void* item);
extern "C" void fn_80025170(void* list);
extern "C" void fn_80025120(void* list);
extern "C" void fn_8026F0B0();
extern "C" void fn_80271D90();
extern "C" void fn_80276ED0(void* p, long flag);
extern "C" void fn_800F8AC8(void* list, unsigned long n);
extern "C" void fn_80168958(void* list, unsigned long n);
extern "C" void fn_800FA4C4(void* list, unsigned long n);
extern "C" void fn_802816A4(void* list, unsigned long n);
extern "C" void fn_80281514(void* list, long flag);
extern "C" void fn_80281578(void* list, long flag);
extern "C" void fn_802815DC(void* list, long flag);
extern "C" void fn_80281640(void* list, long flag);
extern "C" void* fn_802A2B1C(void* m);
extern "C" void* fn_802A2B8C(void* m);
extern "C" void fn_80282A6C(class K3D* k);
extern "C" void fn_80283260(class K3D* k);
extern "C" void fn_80282494(void* dst, const void* src);

// Virtual calls by byte offset into the vtable (the asm uses the offsets directly).
typedef void (*K3D_FnVoid)(void*);
typedef void (*K3D_FnVoidLong)(void*, long);
static inline void K3D_VCall(void* o, unsigned long off) { ((K3D_FnVoid)((*(void***)o)[off / 4]))(o); }
static inline void K3D_VCallI(void* o, unsigned long off, long a) { ((K3D_FnVoidLong)((*(void***)o)[off / 4]))(o, a); }

// Render object (only the fields these functions touch; the rest is padding).
class K3D {
public:
    void* vptr;                     // 0x000
    K3D_TList_ listA;               // 0x004 template kinds (flag clear)
    K3D_TList_ listB;               // 0x018 template kinds (flag set / async)
    char p02C[0x06C - 0x02C];
    float f06C;                     // 0x06C
    char p070[0x0B0 - 0x070];
    void* pB0;                      // 0x0B0
    void* pB4;                      // 0x0B4
    char p0B8[0x104 - 0x0B8];
    unsigned long f104;             // 0x104
    char p108[0x10C - 0x108];
    void* p10C;                     // 0x10C
    void* p110;                     // 0x110
    void* p114;                     // 0x114
    void* p118;                     // 0x118
    void* p11C;                     // 0x11C
    void* p120;                     // 0x120
    void* p124;                     // 0x124
    void* p128;                     // 0x128
    void* p12C;                     // 0x12C
    char p130[0x414 - 0x130];
    unsigned long drawGlobalMask;   // 0x414
    unsigned long drawCurrentMask;  // 0x418
    unsigned long drawInfosMask;    // 0x41C
    char p420[0x490 - 0x420];
    unsigned long renderMode;       // 0x490
    char p494[0x498 - 0x494];
    char texlist[0x4D0 - 0x498];    // 0x498 K3D_texturelist (used through texList())
    char hlsllist[0x4DC - 0x4D0];   // 0x4D0 K3D_HLSLlist (used through hlslList())
    float f04DC;                    // 0x4DC
    char p4E0[0x898 - 0x4E0];
    void* p898;                     // 0x898
    void* p89C;                     // 0x89C
    char p8A0[0x8A8 - 0x8A0];
    void* p8A8;                     // 0x8A8
    void* p8AC;                     // 0x8AC
    void* p8B0;                     // 0x8B0
    char p8B4[0x8E0 - 0x8B4];
    void* p8E0;                     // 0x8E0
    unsigned long f08E4;            // 0x8E4
    char p8E8[0xD2C - 0x8E8];
    unsigned long fD2C;             // 0xD2C
    char pD30[0xD34 - 0xD30];
    K3D_material_atomic* pD34;      // 0xD34 default sub-material
    char pD38[0xD40 - 0xD38];
    char dumObj[0x19D54 - 0xD40];   // 0xD40 K3D_tt_DumObj_ (passed by address)
    char clearBlock[0x80];          // 0x19D54 cleared in BeforeEngine / Reinit
    char p19DD4[0x19E40 - 0x19DD4];
    unsigned long f19E40;           // 0x19E40
    char p19E44[0x19E48 - 0x19E44];
    unsigned char b19E48;           // 0x19E48
    char p19E49[0x19E50 - 0x19E49];
    unsigned long f19E50;           // 0x19E50
    void* p19E54;                   // 0x19E54
    void* p19E58;                   // 0x19E58
    char p19E5C[0x19E60 - 0x19E5C];
    void* p19E60;                   // 0x19E60
    char p19E64[0x19E74 - 0x19E64];
    void* p19E74;                   // 0x19E74
    char p19E78[0x1AABC - 0x19E78];
    unsigned long f1AABC;           // 0x1AABC
    char p1AAC0[0x1AAC4 - 0x1AAC0];
    void* pRenderParams;            // 0x1AAC4

    K3D_texturelist* texList() { return (K3D_texturelist*)texlist; }
    K3D_HLSLlist* hlslList() { return (K3D_HLSLlist*)hlsllist; }

    void RegisterTemplateKind(K3D_template_kind* k);
    void RegisterAsyncTemplateKind();
    void ReleaseAllTemplateKind();
    void LinkAllTemplateKind();
    void BeforeEngine();
    void BeforeApplyAlways();
    void Reinit();
    void DrawCurrentMaskOr(unsigned long m);
    void Destroy();
    void DO_Destroy(K3D_tt_DumObj_* d, unsigned long flag);
    void Renderer_Destroy();
    void SetViewportRenderContext();
};

// Drains one pool list: frees every live record of each pool, then the pools and the list itself.
#define K3D_DRAIN_POOL(GLOBAL, STRIDE, SHRINK, LISTDTOR)                                   \
    {                                                                                      \
        K3D_PoolList_* L_ = (K3D_PoolList_*)(GLOBAL);                                      \
        if (L_ != 0) {                                                                     \
            while (L_->count != 0) {                                                       \
                K3D_Pool_* p_ = L_->items[0];                                              \
                if (p_ != 0 && p_->used != 0) {                                            \
                    unsigned long head_ = p_->freeHead;                                    \
                    unsigned long i_ = 0;                                                  \
                    long off_ = 0;                                                         \
                    while (i_ < (unsigned long)p_->count) {                                \
                        if (head_ == 0xFFFFFFFFu || i_ < head_) {                          \
                            K3D_VCallI(p_->items + off_, 8, -1);                           \
                        } else {                                                           \
                            head_ = *(unsigned long*)(p_->items + head_ * (STRIDE));       \
                        }                                                                  \
                        i_++;                                                              \
                        off_ += (STRIDE);                                                  \
                    }                                                                      \
                    p_->freeHead = 0;                                                      \
                    p_->used = 0;                                                          \
                }                                                                          \
                fn_800403C4(lbl_804A807C, L_->items[0]);                                   \
                long n_ = L_->count - 1;                                                   \
                if (n_ != 0) {                                                             \
                    L_->items[0] = L_->items[n_];                                          \
                }                                                                          \
                unsigned long m_ = (unsigned long)(L_->count - 1);                         \
                if (m_ > L_->cap) {                                                        \
                    SHRINK(L_, m_);                                                        \
                }                                                                          \
                L_->count = (long)m_;                                                      \
            }                                                                              \
            LISTDTOR(L_, -1);                                                              \
            fn_800403C4(lbl_804A807C, L_);                                                 \
        }                                                                                  \
    }

// ---- 0x80281728: default sub-material set-up (creates the material and its sub-structure at 0x0C).
// NONMATCHING: 91% constant loads (li r0,-1 / li r4,1) scheduled earlier than the target; logic checked block by block
extern "C" void fn_80281728(K3D* self) {
    void* info = fn_80007368(lbl_804A807C);
    void* p = fn_800400DC(lbl_804A807C, 0x28, *(unsigned long*)((char*)info + 0x24));
    if (p != 0) {
        p = fn_8022F27C(p);
    }
    self->pD34 = (K3D_material_atomic*)p;
    self->pD34->f08 = lbl_8054F078;
    self->pD34->f10 = 0;
    self->pD34->s00 = 0;
    self->pD34->f04 = -1;
    self->pD34->f1C = 0;
    self->pD34->f20 = 0;
    self->pD34->f24 = 0;
    self->pD34->AllocTemplate(1);
    self->pD34->p18 = 0;
}

// ---- 0x802817DC: returns the default sub-material, creating its sub-structure on first use.
// NONMATCHING: 95% register allocation / scheduling differs, logic checked against the asm
extern "C" K3D_material_atomic* fn_802817DC(K3D* self) {
    K3D_material_atomic* m = self->pD34;
    if (*(void**)m->p0C == 0) {
        void* heap = lbl_804A807C;
        void* info = fn_80007368(heap);
        void* p = fn_800400DC(heap, 0x30, *(unsigned long*)((char*)info + 0x24));
        if (p != 0) {
            p = fn_80229D64(p);
        }
        *(void**)self->pD34->p0C = p;
        self->pD34->p18 = fn_8022F514(self->pD34);
        K3D_VCall(self, 0x34);
        return self->pD34;
    }
    return m;
}

// ---- 0x80281880: K3D::Destroy (shuts the render object down and frees its lists).
// NONMATCHING: 94% register allocation / scheduling differs, logic checked against the asm
void K3D::Destroy() {
    if (p89C != 0) {
        fn_800403C4(lbl_804A807C, p89C);
    }
    if (p898 != 0) {
        fn_800403C4(lbl_804A807C, p898);
    }
    if (p8A8 != 0) {
        fn_800403C4(lbl_804A807C, p8A8);
    }
    if (p8B0 != 0) {
        fn_800403C4(lbl_804A807C, p8B0);
    }
    if (p8AC != 0) {
        fn_800403C4(lbl_804A807C, p8AC);
    }
    p8B0 = 0;
    p8AC = 0;
    p8A8 = 0;
    p89C = 0;
    p898 = 0;
    K3D_SymmetryData::ClearSymmetryInstances();
    K3D_VCall(this, 0x30);
    texList()->Close();
    hlslList()->Close();
    fn_8026F0B0();
    DO_Destroy((K3D_tt_DumObj_*)dumObj, 1);
    Renderer_Destroy();
    if (p19E60 != 0) {
        K3D_VCallI(p19E60, 8, 1);
        p19E60 = 0;
    }
    if (p19E54 != 0) {
        K3D_VCallI(p19E54, 8, 1);
        p19E54 = 0;
    }
    if (p19E74 != 0) {
        K3D_VCallI(p19E74, 8, 1);
        p19E74 = 0;
    }
    if (p19E58 != 0) {
        K3D_VCallI(p19E58, 8, 1);
        p19E58 = 0;
    }
    if (lbl_8054E090 != 0) {
        K3D_VCallI(lbl_8054E090, 8, 1);
        lbl_8054E090 = 0;
    }
    fn_80025120(&listA);
    fn_80025120(&listB);
    if (pRenderParams != 0) {
        __dt__23K3D_RenderParamsManagerFv(pRenderParams, 1);
        pRenderParams = 0;
    }
    pD34->AllocTemplate(0);
    fn_800403C4(lbl_804A807C, pD34);
    if (pB0 != 0) {
        fn_800403C4(lbl_804A807C, pB0);
    }
    if (pB4 != 0) {
        fn_800403C4(lbl_804A807C, pB4);
    }
    if (p8E0 != 0) {
        fn_80276ED0(p8E0, 0);
        fn_800403C4(lbl_804A807C, p8E0);
        p8E0 = 0;
    }
    if (f08E4 != 0) {
        fn_800403C4(lbl_804A807C, (void*)f08E4);
        f08E4 = 0;
    }
    fn_80271D90();
    // The four record pools: drain each global list, then clear the global.
    K3D_DRAIN_POOL(lbl_8054DE48, 0xB8, fn_800F8AC8, fn_80281514);
    lbl_8054DE48 = 0;
    K3D_DRAIN_POOL(lbl_8054DF60, 0x180, fn_80168958, fn_80281578);
    lbl_8054DF60 = 0;
    K3D_DRAIN_POOL(lbl_8054DE44, 0x158, fn_800FA4C4, fn_802815DC);
    lbl_8054DE44 = 0;
    K3D_DRAIN_POOL(lbl_8054E0F0, 0xE0, fn_802816A4, fn_80281640);
    lbl_8054E0F0 = 0;
    K3D_GOM::UnRegisterAll();
    UniqueNormalArray::DestroyInstance();
}

// ---- 0x80281FE8: K3D::RegisterTemplateKind (adds to the async list while the flag is set).
// NONMATCHING: 99% register allocation / scheduling differs, logic checked against the asm
void K3D::RegisterTemplateKind(K3D_template_kind* k) {
    void* kk = k;
    if (lbl_8054E17C == 0) {
        fn_80025230(&listA, &kk);
    } else {
        fn_80025230(&listB, &kk);
    }
}

// ---- 0x80282030: K3D::RegisterAsyncTemplateKind (moves the async list into the main list).
// NONMATCHING: 98% register allocation / scheduling differs, logic checked against the asm
void K3D::RegisterAsyncTemplateKind() {
    unsigned long n = listB.count;
    unsigned long i = 0;
    while (i < n) {
        void* e = *(void**)((char*)listB.data + i * listB.stride);
        fn_80025230(&listA, &e);
        i++;
    }
    fn_80025170(&listB);
}

// ---- 0x80282098: K3D::ReleaseAllTemplateKind.
// NONMATCHING: 98% register allocation / scheduling differs, logic checked against the asm
void K3D::ReleaseAllTemplateKind() {
    unsigned long n = listA.count;
    unsigned long i = 0;
    while (i < n) {
        void* e = *(void**)((char*)listA.data + i * listA.stride);
        if (e != 0) {
            K3D_VCallI(e, 8, 1);
        }
        i++;
    }
    fn_80025170(&listA);
}

// ---- 0x8028210C: K3D::LinkAllTemplateKind (links the entries whose state byte is 0xFF).
// NONMATCHING: 98% register allocation / scheduling differs, logic checked against the asm
void K3D::LinkAllTemplateKind() {
    unsigned long n = listA.count;
    unsigned long i = 0;
    while (i < n) {
        void* e = *(void**)((char*)listA.data + i * listA.stride);
        if (((unsigned char*)e)[4] == 0xFF) {
            K3D_VCall(e, 0xC);
        }
        i++;
    }
}

// ---- 0x80282178: K3D::BeforeEngine (clears the 0x80-byte block when the float is non-zero).
void K3D::BeforeEngine() {
    if (lbl_8054DBB8 == lbl_8054F060) {
        return;
    }
    memset(clearBlock, 0, 0x80);
}

// ---- 0x802821A0: K3D::BeforeApplyAlways.
void K3D::BeforeApplyAlways() {
    f19E40 = 0;
    ((K3D_RenderParamsManager*)pRenderParams)->Reset();
    f19E50 = 0;
    b19E48 = 0xFF;
}

// ---- 0x802821EC: empty.
extern "C" void fn_802821EC(K3D* self) {
}

// Per-object tick: call the 0x10 hook when the object's flag is clear, then the 0x14 hook (macro: an inline
// helper with an if is not inlined by the compiler).
#define K3D_TICK(f) { void* t_ = (f); if (*(long*)((char*)t_ + 4) == 0) { K3D_VCall(t_, 0x10); } t_ = (f); K3D_VCall(t_, 0x14); }

// ---- 0x802821F0: per-frame set-up of the render sub-objects.
// NONMATCHING: 97% register allocation / scheduling differs, logic checked against the asm
extern "C" void fn_802821F0(K3D* self) {
    K3D_TICK(self->p110);
    K3D_TICK(self->p114);
    K3D_TICK(self->p12C);
    K3D_TICK(self->p10C);
    K3D_TICK(self->p118);
    K3D_TICK(self->p120);
    K3D_TICK(self->p124);
    K3D_TICK(self->p11C);
    K3D_TICK(self->p128);
    self->fD2C = self->fD2C + 1;
    void* cam = lbl_8054E194;
    fn_80282494((char*)cam + 0x8C, fn_802A2B1C(cam));
    fn_80282494((char*)cam + 0xCC, fn_802A2B8C(cam));
    self->f04DC = lbl_8054DBAC;
    lbl_8054E0E8 = lbl_8054DBAC;
    self->texList()->UpdateProcedural();
    self->f104 = 0;
    if (self->renderMode == 1) {
        fn_80282A6C(self);
    } else {
        self->SetViewportRenderContext();
    }
    self->f06C = lbl_8054F060;
    K3D_SymmetryData::InitSymmetryInstances();
    K3D_VCall(self->p19E60, 0x14);
}

// ---- 0x80282494: copies a 4x4 float matrix (64 bytes, paired singles) from src to dst.
extern "C" void fn_80282494(void* dst, const void* src) {
    register void* _d = dst;
    register const void* _s = src;
    asm {
        psq_l f0, 0x0(_s), 0, 0
        psq_l f1, 0x8(_s), 0, 0
        psq_l f2, 0x10(_s), 0, 0
        psq_l f3, 0x18(_s), 0, 0
        psq_l f4, 0x20(_s), 0, 0
        psq_l f5, 0x28(_s), 0, 0
        psq_l f6, 0x30(_s), 0, 0
        psq_l f7, 0x38(_s), 0, 0
        psq_st f0, 0x0(_d), 0, 0
        psq_st f1, 0x8(_d), 0, 0
        psq_st f2, 0x10(_d), 0, 0
        psq_st f3, 0x18(_d), 0, 0
        psq_st f4, 0x20(_d), 0, 0
        psq_st f5, 0x28(_d), 0, 0
        psq_st f6, 0x30(_d), 0, 0
        psq_st f7, 0x38(_d), 0, 0
    }
}

// ---- 0x802824D8: tail call into the next render stage.
extern "C" void fn_802824D8(K3D* self) {
    fn_80283260(self);
}

// ---- 0x802824DC: K3D::Reinit.
// NONMATCHING: 93% register allocation / scheduling differs, logic checked against the asm
void K3D::Reinit() {
    f1AABC = 1;
    K3D_VCall(this, 0x4C);
    K3D_VCallI(this, 0x44, 0);
    ((K3D_texturelist*)((char*)lbl_8054E178 + 0x498))->ReinitProcedural();
    memset(clearBlock, 0, 0x80);
}

// ---- 0x80282558 .. 0x802825BC: render mode, mask and snapshot accessors.
extern "C" unsigned long fn_80282558(K3D* self) {
    return self->renderMode;
}

extern "C" void fn_80282560(K3D* self, unsigned long mode) {
    self->renderMode = mode;
}

extern "C" void fn_80282568(K3D* self, long a, long b, long c, long d, void* viewPoint, void* callback) {
    *(long*)((char*)self + 0x8B4) = a;
    *(long*)((char*)self + 0x8B8) = b;
    *(long*)((char*)self + 0x8BC) = c;
    *(long*)((char*)self + 0x8C0) = d;
    *(long*)((char*)self + 0x8C4) = 0;
    *(void**)((char*)self + 0x8C8) = viewPoint;
    *(void**)((char*)self + 0x8CC) = callback;
}

extern "C" void fn_8028258C(K3D* self, unsigned long a, unsigned long b, unsigned long c) {
    *(unsigned long*)((char*)self + 0x8D0) = a;
    *(unsigned long*)((char*)self + 0x8D4) = b;
    *(unsigned long*)((char*)self + 0x8D8) = c;
}

extern "C" unsigned long fn_8028259C(K3D* self) {
    return self->drawGlobalMask;
}

extern "C" void fn_802825A4(K3D* self, unsigned long m) {
    self->drawGlobalMask = m;
}

extern "C" unsigned long fn_802825AC(K3D* self) {
    return self->drawInfosMask;
}

extern "C" void fn_802825B4(K3D* self, unsigned long m) {
    self->drawInfosMask = m;
}

extern "C" void fn_802825BC(K3D* self, unsigned long m) {
    self->drawCurrentMask = m;
}

// ---- 0x802825C4: K3D::DrawCurrentMaskOr.
void K3D::DrawCurrentMaskOr(unsigned long m) {
    drawCurrentMask |= m;
}
