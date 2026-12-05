// PAR_subsystem generation, speed init and visual-instance helpers, 0x8019E318-0x801A3B6C (packet D0532).
// Live particle elements are 0x154 bytes (heap list at this+0x1E4, free list head +0x1E0, live list head +0x1E2);
// generation copies are 0x160 bytes (this+0x1F8 buffer, this+0x1FC count). Subsystem config block at this+0x214.
#include "LyN/lyn.h"

class PAR_subsystem;
struct K3D_tt_Particule;
struct K3D_tt_ParBlend;
struct PAR_tt_Phase;
struct PAR_tt_Transfert;
struct K3D_material;
struct K3D_VisualInstance;
struct PAR_SHAPETYPE;
struct PAR_ORIENTSHAPE;
struct K3D_PArticleModel {
    void Destroy(unsigned long flags);
    void Reinit(K3D_VisualInstance* vi);
    void SetAutoStopCount(unsigned long n);
    void SetAutoStopLoop(float f);
    static void patch_ConvertOldSpawnShapeType(unsigned char t, PAR_SHAPETYPE* a, PAR_ORIENTSHAPE* b);
};
class CMetaballs {
public:
    void Reinit();
};
class TOOarray;
class ViD {
public:
    void* po_ModifierFindByID(TOOarray* a, unsigned short b, unsigned long c);
};
extern ViD* lbl_8054DD84;                   // ViD universe
class PAR {
public:
    PAR_subsystem* po_SubSystem_GetByID(unsigned char id);
};
// Generic virtual object: slot k is at 8 + 4*k (vf9 at +0x2C).
class PAR_VObj {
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
    virtual void vf9(void* gi, long flag);
};
struct MTH_tt_TrMatrix { char p000[0x90]; };      // 4x4 matrix + extra vectors (0x80.. used as a vector)

extern char lbl_804A807C[0x480];            // K3D heap
extern float lbl_8054F060;                  // 0.0f
extern float lbl_8054F078;                  // 1.0f

extern "C" char* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8019A04C(void* self, void* inst, void* ph);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_8019E704(void* self, void* tr);     // generation body (PAR_subsystem::Generate)
extern "C" void fn_8001594C(MTH_tt_Vector3* v);      // v = 0
extern "C" unsigned long fn_80026B40(unsigned long v);
extern "C" void fn_8003A7FC(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);
extern MTH_tt_TrMatrix MTH_gt_TrMatrixIdentity;
extern float lbl_8054F238;                  // 1e-4 (null epsilon)
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
long MTH_b_Vec3NullEpsilon(const MTH_tt_Vector3* v, float eps);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* in);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// Live particle element (stride 0x154), offsets from the asm
struct K3D_tt_Particule {
    unsigned short u00;                     // +0x00: 0xFFFF = dead / free
    unsigned short u02;                     // +0x02: instance flags, free-list link when freed
    unsigned short u04;                     // +0x04: previous live index
    unsigned short u06;                     // +0x06: next live index
    char p08[0x12C - 0x08];
    void* p12C;                             // +0x12C: owned sub-allocation (freed with the element)
    char p130[0x150 - 0x130];
    float f150;                             // +0x150: time / lifetime value
};

// Generation copy (stride 0x160)
struct PAR_GenRec {
    char p000[0x12C];
    void* p12C;                             // +0x12C
    char p130[0x150 - 0x130];
    float f150;                             // +0x150
    char p154[0x160 - 0x154];
};

// Phase-driven generation config (this+0x214)
struct PAR_cfg_ {
    char p00[0x48];
    unsigned long mode48;                   // +0x48: centre source selector (0..4 use +0x9C)
    char p4c[0x50 - 0x4c];
    unsigned long mode50;                   // +0x50: speed-axis source selector (0..5)
    char p54[0x6c - 0x54];
    unsigned long mode6c;                  // +0x6C: 0 / 1 / 2 selects the generation path
    char p70[0x240 - 0x70];
    unsigned long flags240;                 // +0x240: bit 0x8 = generation skipped without new items
    unsigned long max244;                   // +0x244: live-count cap
    char p248[0x24C - 0x248];
    char* table24c;                         // +0x24C: phase records (stride 0xE4 from +0xE4)
    char p250[0x254 - 0x250];
};

// Embedded particle-element helper at this+0x218
class K3D_PARticule_Elem {
public:
    ~K3D_PARticule_Elem();
    void Reinit();
};

class PAR_subsystem {
public:
    ~PAR_subsystem();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void GenerateFast();
    void BigGenerate();
    void BigGenerateFast();
    void SetPBlend(K3D_tt_ParBlend* out, PAR_tt_Phase* ph, K3D_tt_ParBlend* src, unsigned short flags);
    long KillParticule(K3D_tt_Particule* p);
    void GetGenCenter(MTH_tt_TrMatrix* m, MTH_tt_Vector3* out);
    void SpeedGetAxis(MTH_tt_TrMatrix* m, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
    void SetInitSpeed(K3D_tt_Particule* p, MTH_tt_TrMatrix* m0, MTH_tt_TrMatrix* m1, MTH_tt_Vector3* v,
                      unsigned long n);
    void SetInitSpeedFast(K3D_tt_Particule* p, MTH_tt_TrMatrix* m0, MTH_tt_TrMatrix* m1, MTH_tt_Vector3* v,
                          unsigned long n);
    void CheckGeomVisualInstance();
    void IFVSetmat(long i, K3D_material* m);
    void Destroy(unsigned long flags);
    void UnlinkParticleModel();
    void RenderSet(unsigned long on);
    void UpdateSet(unsigned long on);
    void GenerateSet(unsigned long on);
    void SetMaxPart(unsigned long a, unsigned long b) const;
    void SetNumPhase(unsigned long n, unsigned long fill);
    void SetConstraintId(unsigned long id, unsigned long flag);
    char p000[0x1B8];
    unsigned long f1B8;                     // +0x1B8: set flags (4 = generate, 0x200 = use the cached matrix)
    void* p1BC;                             // +0x1BC: graphic object (vtable)
    char p1C0[0x1D0 - 0x1C0];
    float f1D0;                             // +0x1D0
    unsigned long n1D4;                     // +0x1D4
    unsigned long n1D8;                     // +0x1D8: next never-used element index
    unsigned long n1DC;                     // +0x1DC: live count
    unsigned short freeHead1E0;             // +0x1E0: free-list head (0xFFFF = empty)
    unsigned short liveHead1E2;             // +0x1E2: live-list head (0xFFFF = empty)
    char* live1E4;                          // +0x1E4: element buffer (stride 0x154)
    unsigned long n1E8;                     // +0x1E8
    unsigned long n1EC;                     // +0x1EC
    char p1F0[0x1F8 - 0x1F0];
    char* gen1F8;                           // +0x1F8: generation copies (stride 0x160)
    unsigned long n1FC;                     // +0x1FC: pending generation copies
    char p200[0x204 - 0x200];
    PAR_subsystem* child204[4];             // +0x204
    PAR_cfg_* cfg214;                       // +0x214
    char p218[0x224 - 0x218];               // +0x218: embedded K3D_PARticule_Elem
    void* p224;                             // +0x224: material
    char p228[0x244 - 0x228];
    void* p244;                             // +0x244
    void* p248;                             // +0x248
    char p24C[0x254 - 0x24C];
    float f254;                             // +0x254: last generated value
    char p258[0x25C - 0x258];
    unsigned long n25C;                     // +0x25C
    char p260[0x280 - 0x260];
    void* p280;                             // +0x280
    char p284[0x3F8 - 0x284];
    void* p3F8;                             // +0x3F8: graphic instance
    char p3FC[0x40C - 0x3FC];
    void* p40C;                             // +0x40C
    void* p410;                             // +0x410: CMetaballs
};

// ---- 0x8019E318: KillParticule(K3D_tt_Particule*)
long PAR_subsystem::KillParticule(K3D_tt_Particule* p) {
    if (cfg214 == 0) {
        return 0;
    }
    if (p->u04 != 0xffff) {
        K3D_tt_Particule* prev = (K3D_tt_Particule*)(live1E4 + p->u04 * 0x154);
        prev->u06 = p->u06;
    } else {
        liveHead1E2 = p->u06;
    }
    if (p->u06 != 0xffff) {
        K3D_tt_Particule* next = (K3D_tt_Particule*)(live1E4 + p->u06 * 0x154);
        next->u04 = p->u04;
    }
    n1DC = n1DC - 1;
    fn_800403C4(lbl_804A807C, p->p12C);
    p->p12C = 0;
    if (n1D8 - 1 == (unsigned long)(((char*)p - live1E4) / 0x154)) {
        n1D8 = n1D8 - 1;
        p->u00 = 0xffff;
        return 1;
    }
    p->u00 = 0xffff;
    p->u02 = freeHead1E0;
    freeHead1E0 = (unsigned short)(((char*)p - live1E4) / 0x154);
    return 0;
}

// NONMATCHING: 86.5% register allocation and one extra saved register differ (logic verified)
// ---- 0x8019E42C: BigGenerate()
void PAR_subsystem::BigGenerate() {
    if (cfg214 == 0) {
        return;
    }
    if (!(f1B8 & 4)) {
        return;
    }
    unsigned long n28 = 0;
    char* buf29 = 0;
    if (n1FC != 0) {
        buf29 = (char*)fn_800400DC(lbl_804A807C, n1FC * 0x160,
                                   *(void**)(fn_80007368(lbl_804A807C) + 0x24));
        memcpy(buf29, gen1F8, n1FC * 0x160);
        n28 = n1FC;
        n1FC = 0;
    }
    PAR_cfg_* cfg = cfg214;
    if ((cfg->flags240 & 0x8) && n28 == 0) {
        return;
    }
    if (cfg->mode6c == 0 || n28 == 0) {
        fn_8019E704(this, 0);
    } else if (cfg->mode6c == 1) {
        unsigned long off = n28 * 0x160;
        while (n28 != 0) {
            cfg = cfg214;
            if (n1DC == cfg->max244 || cfg->table24c == 0) {
                break;
            }
            n28 = n28 - 1;
            off = off - 0x160;
            K3D_tt_Particule* e;
            if (freeHead1E0 != 0xffff) {
                e = (K3D_tt_Particule*)(live1E4 + freeHead1E0 * 0x154);
                freeHead1E0 = e->u02;
            } else {
                unsigned long k = n1D8;
                e = (K3D_tt_Particule*)(live1E4 + k * 0x154);
                n1D8 = k + 1;
            }
            memcpy(e, buf29 + off, 0x154);
            e->u04 = 0xffff;
            e->u06 = liveHead1E2;
            unsigned short idx = (unsigned short)(((char*)e - live1E4) / 0x154);
            if (liveHead1E2 != 0xffff) {
                K3D_tt_Particule* h = (K3D_tt_Particule*)(live1E4 + liveHead1E2 * 0x154);
                h->u04 = idx;
            }
            liveHead1E2 = idx;
            n1DC = n1DC + 1;
            e->u00 = 0;
            e->f150 = lbl_8054F060;
            fn_8019A04C(this, e, cfg->table24c);
            SetPBlend((K3D_tt_ParBlend*)((char*)e + 0xC8), (PAR_tt_Phase*)(cfg->table24c + 0xE4),
                      (K3D_tt_ParBlend*)((char*)e + 0xA8), e->u02);
            memcpy((char*)e + 0xA8, (char*)e + 0x88, 0x20);
        }
    } else if (cfg->mode6c == 2) {
        unsigned long i = 0;
        unsigned long off = 0;
        while (i < n28) {
            cfg = cfg214;
            if (n1DC == cfg->max244) {
                break;
            }
            f254 = ((PAR_GenRec*)(buf29 + off))->f150;
            fn_8019E704(this, buf29 + off);
            i = i + 1;
            off = off + 0x160;
        }
    }
    unsigned long j = 0;
    unsigned long off2 = 0;
    while (j < n28) {
        fn_800403C4(lbl_804A807C, ((PAR_GenRec*)(buf29 + off2))->p12C);
        j = j + 1;
        off2 = off2 + 0x160;
    }
    fn_800403C4(lbl_804A807C, buf29);
}

// ---- 0x8019E6E0: BigGenerateFast()
void PAR_subsystem::BigGenerateFast() {
    if (cfg214 == 0) {
        return;
    }
    if (!(f1B8 & 4)) {
        return;
    }
    GenerateFast();
}

// ---- 0x8019FF64: pt_GetParticleMatrixAndInvertMatrix(MTH_tt_TrMatrix*)
extern "C" MTH_tt_TrMatrix* fn_8019FF64(PAR_subsystem* self, MTH_tt_TrMatrix* m) {
    if (((PAR_subsystem*)self)->f1B8 & 0x200) {
        if (m != &MTH_gt_TrMatrixIdentity) {
            memcpy(m, &MTH_gt_TrMatrixIdentity, 0x90);
        }
        return (MTH_tt_TrMatrix*)((char*)self + 0x124);
    }
    MTH_TrMatrixInvert(m, (const MTH_tt_TrMatrix*)((char*)self + 0x94));
    return (MTH_tt_TrMatrix*)((char*)self + 0x94);
}

// NONMATCHING: 86.6% block order of the mode selector differs (logic verified)
// ---- 0x801A15B4: GetGenCenter(MTH_tt_TrMatrix*, MTH_tt_Vector3*)
void PAR_subsystem::GetGenCenter(MTH_tt_TrMatrix* m, MTH_tt_Vector3* out) {
    PAR_cfg_* cfg = cfg214;
    MTH_tt_Vector3* v;
    unsigned long sel = cfg->mode48;
    if (sel - 2 <= 2) {
        v = (MTH_tt_Vector3*)((char*)cfg + 0x9c);
    } else if (sel == 0) {
        v = (MTH_tt_Vector3*)((char*)cfg + 0x9c);
    } else if (sel == 1) {
        v = (MTH_tt_Vector3*)((char*)cfg + 0x9c);
    } else {
        if (f1B8 & 0x200) {
            fn_8001594C(out);
        } else {
            MTH_M_VecCopy(out, (MTH_tt_Vector3*)((char*)m + 0x80));
        }
        return;
    }
    if (f1B8 & 0x200) {
        MTH_M_VecCopy(out, v);
        return;
    }
    if (MTH_b_Vec3NullEpsilon(v, lbl_8054F238)) {
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)((char*)m + 0x80));
    } else {
        MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)m, v);
        MTH_Vec3Add(out, out, (MTH_tt_Vector3*)((char*)m + 0x80));
    }
}

// ---- 0x801A16C4: SpeedGetAxis(MTH_tt_TrMatrix*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*)
void PAR_subsystem::SpeedGetAxis(MTH_tt_TrMatrix* m, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c) {
    PAR_cfg_* cfg = cfg214;
    char* mm = (char*)m;
    switch (cfg->mode50) {
    case 3:
        fn_8003A7FC(b, (MTH_tt_Vector3*)(mm + 0x40));
        MTH_M_VecCopy(a, (MTH_tt_Vector3*)(mm + 0x50));
        fn_8003A7FC(c, (MTH_tt_Vector3*)(mm + 0x60));
        break;
    case 4:
        MTH_M_VecCopy(a, (MTH_tt_Vector3*)(mm + 0x40));
        fn_8003A7FC(b, (MTH_tt_Vector3*)(mm + 0x50));
        fn_8003A7FC(c, (MTH_tt_Vector3*)(mm + 0x60));
        break;
    case 5:
        fn_8003A7FC(b, (MTH_tt_Vector3*)(mm + 0x60));
        MTH_M_VecCopy(a, (MTH_tt_Vector3*)(mm + 0x40));
        fn_8003A7FC(c, (MTH_tt_Vector3*)(mm + 0x50));
        break;
    case 0:
        MTH_M_VecCopy(b, (MTH_tt_Vector3*)(mm + 0x40));
        MTH_M_VecCopy(a, (MTH_tt_Vector3*)(mm + 0x50));
        MTH_M_VecCopy(c, (MTH_tt_Vector3*)(mm + 0x60));
        break;
    case 1:
        MTH_M_VecCopy(a, (MTH_tt_Vector3*)(mm + 0x40));
        MTH_M_VecCopy(b, (MTH_tt_Vector3*)(mm + 0x50));
        MTH_M_VecCopy(c, (MTH_tt_Vector3*)(mm + 0x60));
        break;
    case 2:
        MTH_M_VecCopy(b, (MTH_tt_Vector3*)(mm + 0x60));
        MTH_M_VecCopy(a, (MTH_tt_Vector3*)(mm + 0x40));
        MTH_M_VecCopy(c, (MTH_tt_Vector3*)(mm + 0x50));
        break;
    default:
        break;
    }
}

// ---- 0x801A2864: __dt__12K3D_MeshListFv (deleting destructor)
extern "C" void fn_8022A8A8(void* p);
void LOA_AddRefToAddress(void* p, long n);
class K3D_visual {
public:
    virtual ~K3D_visual();
};
class K3D_MeshList : public K3D_visual {
public:
    virtual ~K3D_MeshList();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};
K3D_MeshList::~K3D_MeshList() {
}

// ---- 0x801A36D0: IFVSetmat(long, K3D_material*)
void PAR_subsystem::IFVSetmat(long i, K3D_material* m) {
    if (cfg214 != 0) {
        char* old = *(char**)((char*)this + 0x224);
        if (old != 0) {
            fn_8022A8A8(old);
        }
    }
    *(K3D_material**)((char*)this + 0x224) = m;
    if (m != 0) {
        LOA_AddRefToAddress(m, 1);
    }
}

// ---- 0x801A3AA0: __dt__13PAR_subsystemFv (deleting destructor)
PAR_subsystem::~PAR_subsystem() {
    ((K3D_PARticule_Elem*)((char*)this + 0x218))->~K3D_PARticule_Elem();
}

// ---- 0x801A3B00: UnlinkParticleModel()
void PAR_subsystem::UnlinkParticleModel() {
    if (cfg214 != 0) {
        PAR_VObj* obj = *(PAR_VObj**)((char*)cfg214 + 0x1b0);
        if (obj != 0) {
            obj->vf9(*(void**)((char*)this + 0x3f8), 0);
        }
        ((K3D_PArticleModel*)cfg214)->Destroy(1);
        cfg214 = 0;
    }
}

// NONMATCHING: 87.2% register allocation in the child-link loop (logic verified)
// ---- 0x801A28C0: fn_801A28C0 (subsystem reset / re-link of the child sub-systems)
extern "C" void fn_801A28C0(void* self0) {
    PAR_subsystem* self = (PAR_subsystem*)self0;
    if (self->live1E4 != 0) {
        unsigned long i = 0;
        while (i < self->n1D8) {
            fn_800403C4(lbl_804A807C, ((K3D_tt_Particule*)(self->live1E4 + i * 0x154))->p12C);
            i = i + 1;
        }
        fn_800403C4(lbl_804A807C, self->live1E4);
        self->live1E4 = 0;
        self->n1D4 = 0;
    }
    self->p244 = self->cfg214;
    self->p248 = self->live1E4;
    self->p280 = (char*)self + 0x94;
    self->CheckGeomVisualInstance();
    if (self->cfg214 == 0) {
        ((K3D_PARticule_Elem*)((char*)self + 0x218))->Reinit();
        if (self->p410 != 0) {
            ((CMetaballs*)self->p410)->Reinit();
        }
        return;
    }
    ((K3D_PArticleModel*)self->cfg214)->Reinit((K3D_VisualInstance*)self->p3F8);
    ((K3D_PARticule_Elem*)((char*)self + 0x218))->Reinit();
    void* meta = self->p40C;
    self->n1D8 = 0;
    self->n1DC = 0;
    self->freeHead1E0 = 0xffff;
    self->liveHead1E2 = 0xffff;
    self->f1D0 = lbl_8054F060;
    self->n1FC = 0;
    self->n1EC = 0;
    self->n1E8 = 0;
    if (meta != 0) {
        *(unsigned long*)((char*)meta + 0x24) = 0;
    }
    for (unsigned long i = 0; i < 4; i++) {
        unsigned long id = *(unsigned long*)((char*)self->cfg214 + 0x80 + i * 4);
        char* gobj = (char*)self->p1BC;
        void* arr = *(char**)(gobj + 0x18) + 0x2c;
        void* mod = lbl_8054DD84->po_ModifierFindByID((TOOarray*)arr, 10, id);
        if (mod == 0) {
            self->child204[i] = 0;
        } else {
            unsigned char sid = *((unsigned char*)self->cfg214 + 0x90 + i);
            self->child204[i] = ((PAR*)mod)->po_SubSystem_GetByID(sid);
        }
    }
    if (self->p410 != 0) {
        ((CMetaballs*)self->p410)->Reinit();
    }
}

// NONMATCHING: 78.7% switch lowered to a different compare tree (logic verified)
// ---- 0x801A35C8: fn_801A35C8 (child-record lookup by id; ids 0x12C..0x139 index a per-slot table)
extern "C" char* fn_801A35C8(void* self0, unsigned short id, unsigned char idx) {
    char* cfg = *(char**)((char*)self0 + 0x214);
    if (cfg == 0) {
        return 0;
    }
    switch (id) {
    case 0x1: return cfg + 0x12c;
    case 0x2: return cfg + 0x138;
    case 0x1e: return cfg + 0x28;
    case 0x1f: return cfg + 0x34;
    case 0x32: return cfg + 0xa8;
    case 0x33: return cfg + 0xb4;
    case 0x34: return cfg + 0x9c;
    case 0x64: return cfg + 0x9c;
    case 0xc8: return cfg + 0x9c;
    default:
        break;
    }
    if (id >= 0x12c && id < 0x13a) {
        return cfg + (unsigned long)(idx - 1) * 0x44 + (id - 0x12c) * 4 + 0x2b4;
    }
    return 0;
}

// NONMATCHING: 73.1% switch compare tree differs from the target (logic verified)
// ---- 0x801A2A64: fn_801A2A64 (script property setter: id selects the field, k = value >> 8 is the phase index)
extern "C" void fn_801A2A64(void* self0, long id, long k0, unsigned long v) {
    PAR_subsystem* self = (PAR_subsystem*)self0;
    char* cfg = (char*)self->cfg214;
    if (cfg == 0) {
        return;
    }
    long kk = k0 >> 8;
    switch (id) {
    case 0x1:
        *(unsigned char*)(cfg + 0x40) = (unsigned char)v;
        K3D_PArticleModel::patch_ConvertOldSpawnShapeType(*(unsigned char*)(cfg + 0x40),
                                                          (PAR_SHAPETYPE*)(cfg + 0x48),
                                                          (PAR_ORIENTSHAPE*)(cfg + 0x44));
        break;
    case 0x2:
        *(unsigned long*)(cfg + 0x50) = v;
        break;
    case 0x3:
        *(unsigned char*)((char*)self->p1BC + 0x155) = (unsigned char)v;
        break;
    case 0x4:
        *(unsigned long*)(cfg + 0x240) |= v;
        break;
    case 0x5:
        *(unsigned long*)(cfg + 0x240) &= ~v;
        break;
    case 0x6:
        self->SetMaxPart(v, 1);
        break;
    case 0x7:
        self->SetNumPhase(v, 1);
        break;
    case 0x8:
        *(unsigned long*)(cfg + 0x58) = v;
        break;
    case 0x9:
        ((K3D_PArticleModel*)cfg)->SetAutoStopCount(v);
        break;
    case 0xa:
        *(unsigned long*)(cfg + 0x54) = v;
        break;
    case 0x38:
        self->RenderSet(v);
        break;
    case 0x39:
        self->UpdateSet(v);
        break;
    case 0x3a:
        self->GenerateSet(v);
        break;
    case 0x3c:
        fn_801A28C0(self);
        break;
    case 0x65:
        *(unsigned short*)(*(char**)(cfg + 0x24c) + kk * 0xe4 - 0xe4) = (unsigned short)v;
        break;
    case 0x66:
        *(unsigned short*)(*(char**)(cfg + 0x24c) + kk * 0xe4 - 0xe2) |= (unsigned short)v;
        break;
    case 0x67:
        *(unsigned short*)(*(char**)(cfg + 0x24c) + kk * 0xe4 - 0xe2) &= (unsigned short)~v;
        break;
    case 0x68:
        *(unsigned long*)(*(char**)(cfg + 0x24c) + kk * 0xe4 - 0xd8) = fn_80026B40(v);
        break;
    case 0x69:
        *(unsigned long*)(*(char**)(cfg + 0x24c) + kk * 0xe4 - 0xb8) = fn_80026B40(v);
        break;
    case 0xc9:
        self->SetConstraintId((unsigned long)((unsigned char)k0 - 1), v);
        break;
    default:
        break;
    }
}

// NONMATCHING: 60.7% switch compare tree and the 0x3B branch layout differ (logic verified)
// ---- 0x801A2CDC: fn_801A2CDC (script property getter, counterpart of fn_801A2A64)
extern "C" unsigned long fn_801A2CDC(void* self0, unsigned short id, long k0) {
    PAR_subsystem* self = (PAR_subsystem*)self0;
    char* cfg = (char*)self->cfg214;
    if (cfg == 0) {
        return 0;
    }
    long kk = k0 >> 8;
    char* ph = *(char**)(cfg + 0x24c) + kk * 0xe4;
    switch (id) {
    case 0x1: return *(unsigned char*)(cfg + 0x40);
    case 0x2: return (unsigned char)*(unsigned long*)(cfg + 0x50);
    case 0x3: return *(unsigned char*)((char*)self->p1BC + 0x155);
    case 0x4:
    case 0x5: return *(unsigned long*)(cfg + 0x240);
    case 0x6: return *(unsigned long*)(cfg + 0x244);
    case 0x7: return *(unsigned long*)(cfg + 0x248);
    case 0x8: return (unsigned char)*(unsigned long*)(cfg + 0x58);
    case 0x9: return *(unsigned long*)(cfg + 0x68);
    case 0xa: return (unsigned char)*(unsigned long*)(cfg + 0x54);
    case 0x38: return (self->f1B8 & 0x1) != 0;
    case 0x39: return (self->f1B8 & 0x2) != 0;
    case 0x3a: return (self->f1B8 & 0x4) != 0;
    case 0x3b: {
        if (self->n1DC != 0) {
            return 0;
        }
        unsigned long u = *(unsigned long*)(cfg + 0x68);
        if (u != 0) {
            if (self->n25C >= u) {
                return 1;
            }
        }
        float f1 = *(float*)(cfg + 0x60);
        if (f1 == 0.0f) {
            return 0;
        }
        if (self->f254 >= f1) {
            return 0;
        }
        return 1;
    }
    case 0x65: return *(unsigned short*)(ph - 0xe4);
    case 0x66:
    case 0x67: return *(unsigned short*)(ph - 0xe2);
    case 0x68: return fn_80026B40(*(unsigned long*)(ph - 0xd8));
    case 0x69: return fn_80026B40(*(unsigned long*)(ph - 0xb8));
    case 0xc9: return *(unsigned long*)(cfg + (unsigned char)k0 * 0x44 + 0x26c);
    default:
        break;
    }
    return 0;
}

// NONMATCHING: 34.7% target has a much larger compare tree; cases are the same (logic verified)
// ---- 0x801A2F34: fn_801A2F34 (script float property setter; id selects the field, k = value >> 8 the phase)
extern "C" void fn_801A2F34(void* self0, unsigned short id, long k0, float v) {
    PAR_subsystem* self = (PAR_subsystem*)self0;
    char* cfg = (char*)self->cfg214;
    if (cfg == 0) {
        return;
    }
    char* ph = *(char**)(cfg + 0x24c) + (k0 >> 8) * 0xe4;
    switch (id) {
    case 0x1: *(float*)(cfg + 0xf8) = v; break;
    case 0x2: *(float*)(cfg + 0xfc) = v; break;
    case 0x3: *(float*)(cfg + 0x100) = v; break;
    case 0x4: *(float*)(cfg + 0x104) = v; break;
    case 0x5: *(float*)(cfg + 0x108) = v; break;
    case 0x6: *(float*)(cfg + 0x10c) = v; break;
    case 0x7: *(float*)(cfg + 0x110) = v; break;
    case 0x8: *(float*)(cfg + 0x114) = v; break;
    case 0x9: *(float*)(cfg + 0x118) = v; break;
    case 0xa: *(float*)(cfg + 0x11c) = v; break;
    case 0xb: *(float*)(cfg + 0x120) = v; break;
    case 0x32: *(float*)(cfg + 0xa8) = v; break;
    case 0x33: *(float*)(cfg + 0xcc) = v; break;
    case 0x3c: *(float*)(cfg + 0xa8) = v; break;
    case 0x3d: *(float*)(cfg + 0xac) = v; break;
    case 0x3e: *(float*)(cfg + 0xcc) = v; break;
    case 0x50: *(float*)(cfg + 0x60) = v; break;
    case 0x51: ((K3D_PArticleModel*)cfg)->SetAutoStopLoop(v); break;
    case 0x64: *(float*)(ph - 0xe0) = v; break;
    case 0x65: *(float*)(ph - 0xdc) = v; break;
    case 0x66: *(float*)(ph - 0x98) = v; break;
    case 0x67: *(float*)(ph - 0x94) = v; break;
    case 0x68: *(float*)(ph - 0x8c) = v; break;
    case 0x69: *(float*)(ph - 0x88) = v; break;
    case 0x6a: *(float*)(ph - 0x90) = v; break;
    case 0x6b: *(float*)(ph - 0x84) = v; break;
    default:
        if (id >= 0xc8 && id < 0xd8) {
            *(float*)(cfg + (unsigned char)k0 * 0x44 + id * 4 - 0xb0) = v;
        }
        break;
    }
}
