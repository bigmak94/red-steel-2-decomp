// PAR_subsystem generation, speed init and visual-instance helpers, 0x8019E318-0x801A3B6C (packet D0532).
// Live particle elements are 0x154 bytes (heap list at this+0x1E4, free list head +0x1E0, live list head +0x1E2);
// generation copies are 0x160 bytes (this+0x1F8 buffer, this+0x1FC count). Subsystem config block at this+0x214.
#include "LyN/lyn.h"

class PAR_subsystem;
struct K3D_tt_Particule;
struct K3D_tt_ParBlend { char p00[0x14]; float f14; float f18; float f1C; };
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
extern float lbl_8054F080;                  // -1.0f

extern "C" char* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8019A04C(void* self, void* inst, void* ph);
extern "C" void fn_8019A128(void* self, void* inst, void* ph);
extern "C" MTH_tt_Matrix44* fn_802A2B8C(void* cam);   // camera matrix
extern void* lbl_8054E178;                  // K3D render root
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" MTH_tt_TrMatrix* fn_8019FF64(PAR_subsystem* self, MTH_tt_TrMatrix* m);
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
extern "C" float fn_800ECD38(float x, float period);
extern "C" float f32_RandInter__Fff(float lo, float hi);
extern "C" void fn_80015FD4(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src, float k);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80033584(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);
extern "C" MTH_tt_Vector3* fn_802A2B20(void* view);
extern "C" void* fn_8006D108(void* key, long a, long b);
extern "C" long fn_80035C10(long, unsigned long);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" float MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(char*, float);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScale(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);
void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
long MTH_b_Vec3Null(const MTH_tt_Vector3* v);
void OptCosSin_0_2pi(float angle, float* c, float* s);
extern void* lbl_8054E194;                  // basic camera
extern float lbl_8054DBB8;                  // frame step (dt)
extern float lbl_8054F270;                  // 0.001f
extern float lbl_8054F350;                  // 2*pi
extern MTH_tt_Vector3 lbl_80424200;         // reference axis (0, 0, 1)
extern MTH_tt_Vector3 lbl_804241F4;         // up axis (0, 1, 0)
extern MTH_tt_Vector3 lbl_804241E8;         // x axis (1, 0, 0)
extern "C" float fn_80016250(float x);      // fabsf
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" int fn_802AE468();               // rand
extern "C" MTH_tt_Vector3* fn_802A2B1C(void* view);   // camera direction
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void CosSin(float a, float* c, float* s);
enum GOM_Type { GOM_Type_9 = 9 };
class K3D_geometric {
public:
    void* po_GetGOM(GOM_Type t, unsigned long idx);
};

// Paired-single 12-byte copy through a compiler-allocated register (the generators use f0 as a scratch
// register too, so the fixed-f0 MTH_M_VecCopy shifts their float allocation).
#define PAR_M_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
inline void* PAR_HeapAlloc(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, *(void**)(fn_80007368(lbl_804A807C) + 0x24));
}
struct PAR_ObjMat_ { char p00[0x80]; MTH_tt_Vector3 pos; };
inline MTH_tt_Vector3* PAR_ObjPos(void* o) { return &((PAR_ObjMat_*)fn_8006D108(o, 1, 1))->pos; }

// Live particle element (stride 0x154), offsets from the asm
struct K3D_tt_Particule {
    unsigned short u00;                     // +0x00: 0xFFFF = dead / free
    unsigned short u02;                     // +0x02: instance flags, free-list link when freed
    unsigned short u04;                     // +0x04: previous live index
    unsigned short u06;                     // +0x06: next live index
    MTH_tt_Vector3 pos;                     // +0x08: position (world)
    MTH_tt_Vector3 speed;                   // +0x14: speed
    char p20[0x2C - 0x20];
    MTH_tt_Vector3 v2C;                     // +0x2C: random unit axis (cfg+0x58 == 0x10)
    MTH_tt_Vector3 v38;                     // +0x38: random unit axis (cfg+0x58 == 0x10)
    MTH_tt_Vector3 v44;                     // +0x44: direction from the generation centre
    char p50[0x5C - 0x50];
    MTH_tt_Vector3 v5C;                     // +0x5C: speed in the emitter frame
    float f68;                              // +0x68: speed magnitude
    MTH_tt_Vector3 v6C;                     // +0x6C: size / scale
    char p78[0x88 - 0x78];
    K3D_tt_ParBlend b88;                    // +0x88: current blend (+0x14 / +0x1C swapped on mirrored rotation)
    K3D_tt_ParBlend bA8;                    // +0xA8: blend of phase 0
    K3D_tt_ParBlend bC8;                    // +0xC8: blend of phase 1
    float fE8;                              // +0xE8..+0xF0: random factors
    float fEC;
    float fF0;
    float fF4;                              // +0xF4..+0xFC: rotation speeds
    float fF8;
    float fFC;
    MTH_tt_Vector3 v100;                    // +0x100: position relative to the owner, local frame
    char p10C[0x12C - 0x10C];
    void* p12C;                             // +0x12C: owned sub-allocation (freed with the element)
    char p130[0x14C - 0x130];
    unsigned long w14C;                     // +0x14C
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
    void* w00;                              // +0x00: copied into the graphic instance (+0xC0)
    char p04[0x14 - 0x04];
    void* src14;                            // +0x14: source mesh list (vf2 / vf6 / vf17)
    char p18[0x48 - 0x18];
    unsigned long mode48;                   // +0x48: centre source selector (0..4 use +0x9C)
    char p4c[0x50 - 0x4c];
    unsigned long mode50;                   // +0x50: speed-axis source selector (0..5)
    long f54;                               // +0x54: 2 = mesh list is kept in sync with the source
    char p58[0x6c - 0x58];
    unsigned long mode6c;                  // +0x6C: 0 / 1 / 2 selects the generation path
    char p70[0x240 - 0x70];
    unsigned long flags240;                 // +0x240: bit 0x8 = generation skipped without new items
    unsigned long max244;                   // +0x244: live-count cap
    char p248[0x24C - 0x248];
    char* table24c;                         // +0x24C: phase records (stride 0xE4 from +0xE4)
    char p250[0x254 - 0x250];
};

// Graphic instance (the +0x3F8 object): slot 0 is the deleting destructor (called as vf0(1)).
class K3D_GraphicInstance {
public:
    virtual ~K3D_GraphicInstance();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    char p04[0x10 - 0x04];
    void* p10;                              // +0x10: result of the mesh list vf17
    unsigned long w14;                      // +0x14
    char p18[0xB8 - 0x18];
    void* p0B8;                             // +0xB8: owning mesh list
    char pBC[0xC0 - 0xBC];
    void* pC0;                              // +0xC0
    char pC4[0xCD - 0xC4];
    unsigned char bCD;                      // +0xCD
    char pCE[0xD2 - 0xCE];
    unsigned char bD2;                      // +0xD2
};

class K3D_Scene {
public:
    void RegisterInstanceVisibility(K3D_GraphicInstance* inst, const unsigned short* ids, unsigned short count);
};
struct K3D_Engine_ { char p00[0x10]; K3D_Scene* scene; };
extern K3D_Engine_* lbl_8054E090;           // engine root

class K3D_visual {
public:
    virtual ~K3D_visual();
};
// Mesh list (0x44 bytes). vptr at +0, slot k at 8 + 4*k.
class K3D_MeshList : public K3D_visual {
public:
    virtual ~K3D_MeshList();                // slot 0
    virtual void vf1();
    virtual void* vf2(long a);              // 0x10 (called on the source mesh, result -> +0x34)
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();                     // 0x20
    virtual void vf7();
    virtual void vf8();
    virtual void vf9(void* inst, long ref); // 0x2C
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void* vf17(long a, void* b);    // 0x4C
    char pad04[0x1c];
    unsigned long cap;                      // +0x20
    unsigned long count;                    // +0x24
    char* matrices;                         // +0x28
    char pad2c[8];
    void* unk34;                            // +0x34
    char pad38[0xc];
    K3D_MeshList();
    void* operator new(unsigned long size);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};
inline void* K3D_MeshList::operator new(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, *(void**)(fn_80007368(lbl_804A807C) + 0x24));
}

// Embedded particle-element helper at this+0x218
class K3D_PARticule_Elem {
public:
    ~K3D_PARticule_Elem();
    void Reinit();
};

class PAR_subsystem {
public:
    PAR_subsystem(PAR* par);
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
    MTH_tt_Matrix44* pt_GetParticleMatrix();
    void IFVSetmat(long i, K3D_material* m);
    void Destroy(unsigned long flags);
    void UnlinkParticleModel();
    void InitGeomVisualInstance();
    void UpdateRenderState(unsigned long flag, unsigned char unused);
    void RenderSet(unsigned long on);
    void UpdateSet(unsigned long on);
    void GenerateSet(unsigned long on);
    void SetMaxPart(unsigned long a, unsigned long b) const;
    void SetNumPhase(unsigned long n, unsigned long fill);
    void SetConstraintId(unsigned long id, unsigned long flag);
    void AllocParticles(K3D_PArticleModel* model);
    void SetInstFlags(K3D_tt_Particule* inst, PAR_tt_Phase* ph);
    char p000[0x4];                         // +0x000: vtable
    float mat04[0x24];                      // +0x004: owner matrix block (0x90 bytes, identity at init)
    char p094[0x1B8 - 0x94];
    unsigned long f1B8;                     // +0x1B8: set flags (4 = generate, 0x200 = use the cached matrix)
    void* p1BC;                             // +0x1BC: graphic object (vtable)
    K3D_MeshList* p1C0;                     // +0x1C0: mesh list of the visual
    char p1C4[0x1D0 - 0x1C4];
    float f1D0;                             // +0x1D0
    unsigned long n1D4;                     // +0x1D4
    unsigned long n1D8;                     // +0x1D8: next never-used element index
    unsigned long n1DC;                     // +0x1DC: live count
    unsigned short freeHead1E0;             // +0x1E0: free-list head (0xFFFF = empty)
    unsigned short liveHead1E2;             // +0x1E2: live-list head (0xFFFF = empty)
    char* live1E4;                          // +0x1E4: element buffer (stride 0x154)
    unsigned long n1E8;                     // +0x1E8
    unsigned long n1EC;                     // +0x1EC
    MTH_tt_Vector3* p1F0;                   // +0x1F0: recorded spawn positions (cfg+0x4C entries)
    unsigned long n1F4;                     // +0x1F4: size of p1F0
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
    float f254;                             // +0x254: time since start
    float f258;                             // +0x258: time in the current emission cycle
    unsigned long n25C;                     // +0x25C: particles generated so far
    char p260[0x268 - 0x260];
    float f268;                             // +0x268: distance value for the cfg+0x274..0x27C fade
    char p26C[0x280 - 0x26C];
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

// NONMATCHING: 98.1% register allocation only (target: this r27 / loop offset r26, ours the reverse; order of the two hoisted constants r24/r31; logic verified)
// ---- 0x8019E42C: BigGenerate()
void PAR_subsystem::BigGenerate() {
    if (cfg214 == 0) {
        return;
    }
    if (!(f1B8 & 4)) {
        return;
    }
    K3D_tt_Particule* e;
    char* buf;
    unsigned long n;
    n = 0;
    buf = 0;
    if (n1FC != 0) {
        // take the pending transfer records (stride 0x160) queued by other sub-systems
        buf = (char*)PAR_HeapAlloc(n1FC * 0x160);
        memcpy(buf, gen1F8, n1FC * 0x160);
        n = n1FC;
        n1FC = 0;
    }
    if ((cfg214->flags240 & 0x8) && n == 0) {
        return;
    }
    if (cfg214->mode6c == 0 || n == 0) {
        fn_8019E704(this, 0);
    } else if (cfg214->mode6c == 1) {
        // records are copied as-is into live particles (newest first)
        unsigned long off = n * 0x160;
        while (n != 0) {
            if (n1DC == cfg214->max244 || cfg214->table24c == 0) {
                break;
            }
            n--;
            off -= 0x160;
            if (freeHead1E0 != 0xffff) {
                e = (K3D_tt_Particule*)(live1E4 + freeHead1E0 * 0x154);
                freeHead1E0 = e->u02;
            } else {
                e = (K3D_tt_Particule*)(live1E4 + n1D8 * 0x154);
                n1D8++;
            }
            memcpy(e, buf + off, 0x154);
            e->u04 = 0xffff;
            e->u06 = liveHead1E2;
            unsigned short idx = (unsigned short)(((char*)e - live1E4) / 0x154);
            if (liveHead1E2 != 0xffff) {
                ((K3D_tt_Particule*)live1E4)[liveHead1E2].u04 = idx;
            }
            liveHead1E2 = idx;
            n1DC++;
            e->u00 = 0;
            e->f150 = 0.0f;
            fn_8019A04C(this, e, cfg214->table24c);
            SetPBlend(&e->bC8, (PAR_tt_Phase*)(cfg214->table24c + 0xE4), &e->bA8, e->u02);
            memcpy(&e->bA8, &e->b88, 0x20);
        }
    } else if (cfg214->mode6c == 2) {
        // one generation pass per record, the record time drives the curves
        unsigned long i = 0;
        unsigned long off = 0;
        while (i < n) {
            if (n1DC == cfg214->max244) {
                break;
            }
            f254 = ((K3D_tt_Particule*)(buf + off))->f150;
            fn_8019E704(this, buf + off);
            i++;
            off += 0x160;
        }
    }
    unsigned long j = 0;
    unsigned long off2 = 0;
    while (j < n) {
        fn_800403C4(lbl_804A807C, ((K3D_tt_Particule*)(buf + off2))->p12C);
        j++;
        off2 += 0x160;
    }
    fn_800403C4(lbl_804A807C, buf);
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

// NONMATCHING: 99.8% the fade block (cfg+0x274/0x278) keeps the distance in f2 / range start in f1, ours the reverse (variants of the compare operand order and named floats tried; logic verified)
// ---- 0x8019E704: generation body (R4: PAR_subsystem::Generate(PAR_tt_Transfert*)).
// tr != 0: one particle spawned from a transfer record (position / speed / rotation inherited by cfg flags).
// cfg+0x48 spawn shape: 0 point, 1 box (cfg+0x44 = face axis, 0 = volume), 2 circle, 3/4 half spheres,
// 5 cylinder, 6 mesh vertices. Centre cfg+0x9C, box min cfg+0xA8 / max cfg+0xB4 (radius = +0xA8, inner
// radius +0xCC), inner box scale cfg+0x98 (inner box written back to cfg+0xC0..0xE0).
#define PMF(o) (*(float*)((char*)self->cfg214 + (o)))
#define PMW(o) (*(unsigned long*)((char*)self->cfg214 + (o)))
#define PML(o) (*(long*)((char*)self->cfg214 + (o)))
#define PMP(o) (*(char**)((char*)self->cfg214 + (o)))
#define PMV(o) ((MTH_tt_Vector3*)((char*)self->cfg214 + (o)))
#define PRND(lo, c, hi) f32_RandInter__Fff(PMF(lo) + PMF(c), PMF(hi) + PMF(c))
#define PAR_M_VecCopy2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _b; register float _a;     asm { psq_l _a, 0(_s), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _a, 0(_d), 0, 0; psq_st _b, 8(_d), 1, 0 } }
extern "C" void fn_8019E704(void* self0, void* tr0) {
    PAR_subsystem* self = (PAR_subsystem*)self0;
    K3D_tt_Particule* tr = (K3D_tt_Particule*)tr0;
    long count;
    long vtx = -1;
    K3D_tt_Particule* e;
    MTH_tt_TrMatrix* m;
    float dt;
    float rate;
    float a;
    float b;
    MTH_tt_TrMatrix inv;
    MTH_tt_Vector3 v;
    MTH_tt_Vector3 d;
    float c1, s1, c2, s2;
    if (self->live1E4 == 0 || self->n1D4 != self->cfg214->max244) {
        self->AllocParticles((K3D_PArticleModel*)self->cfg214);
    }
    PAR_cfg_* cfg = self->cfg214;
    if (cfg == 0 || cfg->table24c == 0 || self->live1E4 == 0) {
        return;
    }
    dt = lbl_8054DBB8;
    self->f254 += dt;
    if (self->f254 < *(float*)((char*)cfg + 0xEC)) {
        return;
    }
    self->f258 += dt;
    if (*(void**)((char*)cfg + 0x1CC) != 0) {
        switch (*(long*)((char*)cfg + 0x250)) {
        case 1:
            if (self->f258 > *(float*)((char*)cfg + 0xE4)) {
                if (self->f258 < *(float*)((char*)cfg + 0xF0) + *(float*)((char*)cfg + 0xE4)) {
                    return;
                }
                self->f258 = 0.0f;
            }
            break;
        case 2:
            if (self->f258 > *(float*)((char*)cfg + 0xE4)) {
                return;
            }
            break;
        }
    }
    rate = PMF(0xF8);
    if (PMP(0x1CC) != 0) {
        rate *= MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(PMP(0x1CC), self->f258);
    }
    if (PMP(0x1D4) != 0) {
        char* gobj = (char*)self->p1BC;
        fn_80010CE0(&d, PAR_ObjPos(*(void**)(gobj + 0x18)),
                    (MTH_tt_Vector3*)(gobj + 0x5C));
        rate *= MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(PMP(0x1D4), PSVECMag(&d) / dt);
    }
    if (PMW(0x240) & 0x80000) {
        if (PML(0x54) == 0 || PML(0x54) == 4 || PML(0x54) == 2) {
            float k = 100.0f;
            if (self->f268 > PMF(0x274) && self->f268 < PMF(0x278)) {
                k = k - (float)(100 - PMW(0x27C)) * ((self->f268 - PMF(0x274)) / (PMF(0x278) - PMF(0x274)));
            } else if (self->f268 > PMF(0x278)) {
                k = (float)PMW(0x27C);
            } else if (self->f268 < PMF(0x278)) {
                k = 100.0f;
            }
            rate *= 0.01f * k;
        }
    }
    if (PMW(0x240) & 1) {
        count = PML(0x144);
        if (count > PML(0x244)) {
            count = PML(0x244);
        }
        if (count == 0) {
            count = PML(0x244);
        }
    } else if (tr != 0) {
        count = 1;
    } else {
        count = 0;
        if (fn_80016250(rate) > 1e-7f) {
            float acc = self->f1D0 + dt;
            count = (long)(rate * acc);
            self->f1D0 = acc - (float)count / rate;
        }
    }
    if (count + self->n1DC > PMW(0x244)) {
        count = PMW(0x244) - self->n1DC;
    }
    if (PMW(0x68) != 0) {
        if (count + self->n25C > PMW(0x68)) {
            count = PMW(0x68) - self->n25C;
        }
    }
    if (PMF(0x60)) {
        if (self->f254 >= PMF(0x60)) {
            count = 0;
        }
    }
    if (count <= 0) {
        return;
    }
    m = fn_8019FF64(self, &inv);
    unsigned long nPos = PMW(0x4C);
    if (nPos != self->n1F4) {
        self->p1F0 = (MTH_tt_Vector3*)fn_800400DC(lbl_804A807C, nPos * 0xC,
                                                  *(void**)(fn_80007368(lbl_804A807C) + 0x24));
        self->n1F4 = PMW(0x4C);
    }
    while (count-- != 0) {
        if (self->freeHead1E0 != 0xffff) {
            e = (K3D_tt_Particule*)(self->live1E4 + self->freeHead1E0 * 0x154);
            self->freeHead1E0 = e->u02;
        } else {
            e = (K3D_tt_Particule*)(self->live1E4 + self->n1D8 * 0x154);
            self->n1D8++;
        }
        self->n1DC++;
        memset(e, 0, 0x154);
        e->u04 = 0xffff;
        e->u06 = self->liveHead1E2;
        unsigned short idx = (unsigned short)(((char*)e - self->live1E4) / 0x154);
        if (self->liveHead1E2 != 0xffff) {
            ((K3D_tt_Particule*)self->live1E4)[self->liveHead1E2].u04 = idx;
        }
        self->liveHead1E2 = idx;
        self->n25C++;
        e->w14C = 0;
        self->SetInstFlags(e, (PAR_tt_Phase*)PMP(0x24C));
        fn_8019A04C(self, e, PMP(0x24C));
        self->SetPBlend(&e->bA8, (PAR_tt_Phase*)PMP(0x24C), 0, e->u02);
        self->SetPBlend(&e->bC8, (PAR_tt_Phase*)(PMP(0x24C) + 0xE4), &e->bA8, e->u02);
        memcpy(&e->b88, &e->bA8, 0x20);
        if (tr != 0 && (PMW(0x240) & 0x4000)) {
            PAR_M_VecCopy(&e->pos, &tr->pos);
        } else if (PMW(0x4C) != 0 && self->n1E8 != 0 && PML(0x48) != 0) {
            PAR_M_VecCopy(&e->pos, &self->p1F0[self->n1EC]);
        } else {
            int r = fn_802AE468();
            switch (PML(0x48)) {
            case 0:
                MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, PMV(0x9C));
                MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                break;
            case 1:
                switch (PML(0x44)) {
                case 1:
                    if (PMW(0x240) & 0x10000) {
                        if (r & 1) {
                            v.y = PRND(0xAC, 0xA0, 0xB8);
                            v.z = PMF(0xA4) + ((r & 2) ? PMF(0xB0) : PMF(0xBC));
                        } else {
                            v.y = PMF(0xA0) + ((r & 2) ? PMF(0xAC) : PMF(0xB8));
                            v.z = PRND(0xB0, 0xA4, 0xBC);
                        }
                    } else {
                        v.y = PRND(0xAC, 0xA0, 0xB8);
                        v.z = PRND(0xB0, 0xA4, 0xBC);
                    }
                    v.x = PMF(0x9C);
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                    break;
                case 2:
                    if (PMW(0x240) & 0x10000) {
                        if (r & 1) {
                            v.x = PRND(0xA8, 0x9C, 0xB4);
                            v.z = PMF(0xA4) + ((r & 2) ? PMF(0xB0) : PMF(0xBC));
                        } else {
                            v.x = PMF(0x9C) + ((r & 2) ? PMF(0xA8) : PMF(0xB4));
                            v.z = PRND(0xB0, 0xA4, 0xBC);
                        }
                    } else {
                        v.x = PRND(0xA8, 0x9C, 0xB4);
                        v.z = PRND(0xB0, 0xA4, 0xBC);
                    }
                    v.y = PMF(0xA0);
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                    break;
                case 3:
                    if (PMW(0x240) & 0x10000) {
                        if (r & 1) {
                            v.x = PRND(0xA8, 0x9C, 0xB4);
                            v.y = PMF(0xA0) + ((r & 2) ? PMF(0xAC) : PMF(0xB8));
                        } else {
                            v.x = PMF(0x9C) + ((r & 2) ? PMF(0xA8) : PMF(0xB4));
                            v.y = PRND(0xAC, 0xA0, 0xB8);
                        }
                    } else {
                        v.x = PRND(0xA8, 0x9C, 0xB4);
                        v.y = PRND(0xAC, 0xA0, 0xB8);
                    }
                    v.z = PMF(0xA4);
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                    break;
                case 0:
                    if (PMW(0x240) & 0x10000) {
                        if (r & 1) {
                            v.x = PRND(0xA8, 0x9C, 0xB4);
                            v.y = PRND(0xAC, 0xA0, 0xB8);
                            v.z = PMF(0xA4) + ((r & 2) ? PMF(0xB0) : PMF(0xBC));
                        } else if (r & 2) {
                            v.x = PRND(0xA8, 0x9C, 0xB4);
                            v.y = PMF(0xA0) + ((r & 4) ? PMF(0xAC) : PMF(0xB8));
                            v.z = PRND(0xB0, 0xA4, 0xBC);
                        } else {
                            v.x = PMF(0x9C) + ((r & 8) ? PMF(0xA8) : PMF(0xB4));
                            v.y = PRND(0xAC, 0xA0, 0xB8);
                            v.z = PRND(0xB0, 0xA4, 0xBC);
                        }
                    } else {
                        // shell between the box and the inner box (scale cfg+0x98); the inner bounds
                        // are mixed with the x centre below exactly as in the original code
                        PMF(0xC0) = PMF(0x9C);
                        PMF(0xC4) = PMF(0xA0);
                        PMF(0xC8) = PMF(0xA4);
                        PMF(0xD8) = PMF(0x98) * PMF(0xB4);
                        PMF(0xDC) = PMF(0x98) * PMF(0xB8);
                        PMF(0xE0) = PMF(0x98) * PMF(0xBC);
                        PMF(0xCC) = PMF(0x98) * PMF(0xA8);
                        PMF(0xD0) = PMF(0x98) * PMF(0xAC);
                        PMF(0xD4) = PMF(0x98) * PMF(0xB0);
                        if (r & 1) {
                            a = PRND(0xE0, 0xA4, 0xBC);
                            b = PRND(0xD4, 0xA4, 0xB0);
                            v.x = PRND(0xA8, 0x9C, 0xB4);
                            v.y = PRND(0xAC, 0xA0, 0xB8);
                            b = (r & 2) ? b : a;
                            v.z = PMF(0x9C) + b;
                        } else if (r & 2) {
                            a = PRND(0xDC, 0xA0, 0xB8);
                            b = PRND(0xD0, 0xA0, 0xAC);
                            v.x = PRND(0xA8, 0x9C, 0xB4);
                            b = (r & 4) ? b : a;
                            v.y = PMF(0x9C) + b;
                            v.z = PRND(0xB0, 0xA4, 0xBC);
                        } else {
                            a = PRND(0xD8, 0x9C, 0xB8);
                            b = PRND(0xCC, 0x9C, 0xAC);
                            v.x = PMF(0x9C) + ((r & 8) ? PMF(0xA8) : PMF(0xB4));
                            v.y = PRND(0xAC, 0xA0, 0xB8);
                            v.z = PRND(0xB0, 0xA4, 0xBC);
                        }
                    }
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                    break;
                }
                break;
            case 2:
                switch (PML(0x44)) {
                case 1:
                    CosSin(f32_RandInter__Fff(0.0f, 6.2831855f), &c1, &s1);
                    a = (PMW(0x240) & 0x10000) ? PMF(0xA8) : f32_RandInter__Fff(PMF(0xCC), PMF(0xA8));
                    fn_80015FD4(&v, &lbl_804241F4, a * c1);
                    MTH_Vec3AddScale(&v, &v, &lbl_80424200, a * s1);
                    MTH_Vec3Add(&v, &v, PMV(0x9C));
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                    break;
                case 2:
                    CosSin(f32_RandInter__Fff(0.0f, 6.2831855f), &c1, &s1);
                    a = (PMW(0x240) & 0x10000) ? PMF(0xA8) : f32_RandInter__Fff(PMF(0xCC), PMF(0xA8));
                    fn_80015FD4(&v, &lbl_804241E8, a * c1);
                    MTH_Vec3AddScale(&v, &v, &lbl_80424200, a * s1);
                    MTH_Vec3Add(&v, &v, PMV(0x9C));
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                    break;
                case 3:
                    CosSin(f32_RandInter__Fff(0.0f, 6.2831855f), &c1, &s1);
                    a = (PMW(0x240) & 0x10000) ? PMF(0xA8) : f32_RandInter__Fff(PMF(0xCC), PMF(0xA8));
                    fn_80015FD4(&v, &lbl_804241E8, a * c1);
                    MTH_Vec3AddScale(&v, &v, &lbl_804241F4, a * s1);
                    MTH_Vec3Add(&v, &v, PMV(0x9C));
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                    break;
                }
                break;
            case 4:
                a = f32_RandInter__Fff(0.0f, 3.1415927f);
                b = f32_RandInter__Fff(1.5707964f, -1.5707964f);
                CosSin(a, &c1, &s1);
                CosSin(b, &c2, &s2);
                a = (PMW(0x240) & 0x10000) ? PMF(0xA8) : f32_RandInter__Fff(PMF(0xCC), PMF(0xA8));
                fn_80015FD4(&v, &lbl_804241E8, c2 * (a * c1));
                MTH_Vec3AddScale(&v, &v, &lbl_80424200, c2 * (a * s1));
                MTH_Vec3AddScale(&v, &v, &lbl_804241F4, a * s2);
                MTH_Vec3Add(&v, &v, PMV(0x9C));
                MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                break;
            case 3:
                a = f32_RandInter__Fff(0.0f, 6.2831855f);
                b = f32_RandInter__Fff(-1.5707964f, 1.5707964f);
                CosSin(a, &c1, &s1);
                CosSin(b, &c2, &s2);
                a = (PMW(0x240) & 0x10000) ? PMF(0xA8) : f32_RandInter__Fff(PMF(0xCC), PMF(0xA8));
                fn_80015FD4(&v, &lbl_804241E8, c2 * (a * c1));
                MTH_Vec3AddScale(&v, &v, &lbl_804241F4, c2 * (a * s1));
                MTH_Vec3AddScale(&v, &v, &lbl_80424200, a * s2);
                MTH_Vec3Add(&v, &v, PMV(0x9C));
                MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                break;
            case 5:
                CosSin(f32_RandInter__Fff(0.0f, 6.2831855f), &c1, &s1);
                a = (PMW(0x240) & 0x10000) ? PMF(0xA8) : f32_RandInter__Fff(PMF(0xCC), PMF(0xA8));
                fn_80015FD4(&v, &lbl_804241E8, a * c1);
                MTH_Vec3AddScale(&v, &v, &lbl_804241F4, a * s1);
                MTH_Vec3Add(&v, &v, PMV(0x9C));
                v.z += f32_RandInter__Fff(0.5f * -PMF(0xAC), 0.5f * PMF(0xAC));
                MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                break;
            case 6:
                if (PMP(0x1B0) != 0) {
                    char* geo = (char*)((K3D_MeshList*)PMP(0x1B0))->vf2(0);
                    switch (PMW(0x1B4)) {
                    case 0:
                        vtx = self->n25C % *(unsigned long*)(geo + 0x24);
                        break;
                    case 1:
                        vtx = fn_80035C10(0, *(unsigned long*)(geo + 0x24));
                        break;
                    }
                    char* gom = (char*)((K3D_geometric*)geo)->po_GetGOM(GOM_Type_9, 0);
                    char* lod;
                    if (gom != 0 && (lod = *(char**)(gom + 0x10)) != 0) {
                        while (*(char**)(lod + 0xA8) != 0) {
                            lod = *(char**)(lod + 0xA8);
                        }
                        if (*(char**)(lod + 4) != 0) {
                            MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m,
                                                      (MTH_tt_Vector3*)(*(char**)(lod + 4) + vtx * 0xC));
                        } else {
                            MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m,
                                                      (MTH_tt_Vector3*)(*(char**)(geo + 0x28) + vtx * 0xC));
                        }
                    } else {
                        MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m,
                                                  (MTH_tt_Vector3*)(*(char**)(geo + 0x28) + vtx * 0xC));
                    }
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                } else {
                    fn_8001594C(&e->pos);
                }
                break;
            }
        }
        if (PML(0x58) == 0x10) {
            fn_80017540(&e->v38, f32_RandInter__Fff(-1.0f, 1.0f), f32_RandInter__Fff(-1.0f, 1.0f), f32_RandInter__Fff(-1.0f, 1.0f));
            fn_80017540(&e->v2C, f32_RandInter__Fff(-1.0f, 1.0f), f32_RandInter__Fff(-1.0f, 1.0f), f32_RandInter__Fff(-1.0f, 1.0f));
            fn_80033584(&e->v38, &e->v38);
            fn_80033584(&e->v2C, &e->v2C);
        }
        if (PMW(0x4C) != 0 && PML(0x48) != 0) {
            if (self->n1E8 == 0) {
                PAR_M_VecCopy(&self->p1F0[self->n1EC], &e->pos);
            }
            self->n1EC++;
            if (self->n1EC == PMW(0x4C)) {
                self->n1E8 = 1;
            }
            self->n1EC = self->n1EC % PMW(0x4C);
        }
        fn_80010CE0(&e->v100, &e->pos,
                    PAR_ObjPos(*(void**)((char*)self->p1BC + 0x18)));
        MTH_Matrix44Vec3Transform(&e->v100, (const MTH_tt_Matrix44*)&inv, &e->v100);
        if (tr != 0 && PML(0x50) == 10) {
            PAR_M_VecCopy(&e->speed, &tr->speed);
        } else if (tr != 0 && PML(0x50) == 9) {
            PAR_M_VecCopy(&e->speed, (MTH_tt_Vector3*)((char*)tr + 0x154));
            float s = PSVECMag(&tr->speed);
            fn_80033584(&e->speed, &e->speed);
            fn_80015FD4(&e->speed, &e->speed, s);
        } else if (tr != 0 && PML(0x50) == 12) {
            self->SetInitSpeed(e, m, &inv, &tr->speed, vtx);
        } else if (tr != 0 && PML(0x50) == 11) {
            self->SetInitSpeed(e, m, &inv, (MTH_tt_Vector3*)((char*)tr + 0x154), vtx);
        } else {
            self->SetInitSpeed(e, m, &inv, 0, vtx);
        }
        if (tr != 0 && (PMW(0x240) & 0x80)) {
            e->fF4 = tr->fF4;
        } else if (PMW(0x240) & 0x8000) {
            float dp = MTH_f32_Vec3DotProduct(&e->speed, fn_802A2B1C(lbl_8054E194));
            e->fF4 = f32_RandInter__Fff(PMF(0x10C), PMF(0x110));
            if (dp < 0.0f) {
                e->fF4 = -e->fF4;
                if (PMW(0x240) & 0x20000) {
                    float t = e->b88.f14;
                    e->b88.f14 = e->b88.f1C;
                    e->b88.f1C = t;
                }
            }
        } else {
            e->fF4 = f32_RandInter__Fff(PMF(0x10C), PMF(0x110));
            e->fF8 = f32_RandInter__Fff(PMF(0x114), PMF(0x118));
            e->fFC = f32_RandInter__Fff(PMF(0x11C), PMF(0x120));
        }
        e->fE8 = f32_RandInter__Fff(PMF(0x124), PMF(0x128));
        e->fEC = f32_RandInter__Fff(PMF(0x124), PMF(0x128));
        e->fF0 = f32_RandInter__Fff(PMF(0x124), PMF(0x128));
        if (PMP(0x1DC) != 0) {
            e->fF4 = e->fF4 * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(PMP(0x1DC), self->f254);
        }
        if (PML(0x50) == 14) {
            e->v6C.x = f32_RandInter__Fff(PMF(0x214) - PMF(0x220), PMF(0x214) + PMF(0x220));
            e->v6C.y = f32_RandInter__Fff(PMF(0x218) - PMF(0x224), PMF(0x218) + PMF(0x224));
            e->v6C.z = f32_RandInter__Fff(PMF(0x21C) - PMF(0x228), PMF(0x21C) + PMF(0x228));
            MTH_Vec3AddScaleEqual(&e->v6C, &e->v44, f32_RandInter__Fff(PMF(0x22C) - PMF(0x230), PMF(0x22C) + PMF(0x230)));
        } else if (tr != 0 && (PMW(0x240) & 0x100)) {
            PAR_M_VecCopy(&e->v6C, &tr->v6C);
        } else {
            e->v6C.x = f32_RandInter__Fff(PMF(0x12C), PMF(0x138));
            e->v6C.y = f32_RandInter__Fff(PMF(0x130), PMF(0x13C));
            e->v6C.z = f32_RandInter__Fff(PMF(0x134), PMF(0x140));
        }
        if (PMP(0x1E0) != 0) {
            fn_80015FD4(&e->v6C, &e->v6C, MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(PMP(0x1E0), self->f254));
        }
    }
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

// NONMATCHING: 99.8% same fade-block float register pair as fn_8019E704 (logic verified)
// ---- 0x8019FFD8: GenerateFast() (Generate without transfer records, curves or rotation-sign logic)
void PAR_subsystem::GenerateFast() {
    PAR_subsystem* self = this;
    long count;
    long vtx = -1;
    K3D_tt_Particule* e;
    MTH_tt_TrMatrix* m;
    float dt;
    float rate;
    float a;
    float b;
    MTH_tt_TrMatrix inv;
    MTH_tt_Vector3 v;
    float c1, s1, c2, s2;
    if (self->live1E4 == 0 || self->n1D4 != self->cfg214->max244) {
        self->AllocParticles((K3D_PArticleModel*)self->cfg214);
    }
    PAR_cfg_* cfg = self->cfg214;
    if (cfg == 0 || cfg->table24c == 0 || self->live1E4 == 0) {
        return;
    }
    dt = lbl_8054DBB8;
    self->f254 += dt;
    if (self->f254 < *(float*)((char*)cfg + 0xEC)) {
        return;
    }
    self->f258 += dt;
    if (*(void**)((char*)cfg + 0x1CC) != 0) {
        switch (*(long*)((char*)cfg + 0x250)) {
        case 1:
            if (self->f258 > *(float*)((char*)cfg + 0xE4)) {
                if (self->f258 < *(float*)((char*)cfg + 0xF0) + *(float*)((char*)cfg + 0xE4)) {
                    return;
                }
                self->f258 = 0.0f;
            }
            break;
        case 2:
            if (self->f258 > *(float*)((char*)cfg + 0xE4)) {
                return;
            }
            break;
        }
    }
    rate = PMF(0xF8);
    if (PMW(0x240) & 0x80000) {
        if (PML(0x54) == 0 || PML(0x54) == 4 || PML(0x54) == 2) {
            float k = 100.0f;
            if (self->f268 > PMF(0x274) && self->f268 < PMF(0x278)) {
                k = k - (float)(100 - PMW(0x27C)) * ((self->f268 - PMF(0x274)) / (PMF(0x278) - PMF(0x274)));
            } else if (self->f268 > PMF(0x278)) {
                k = (float)PMW(0x27C);
            } else if (self->f268 < PMF(0x278)) {
                k = 100.0f;
            }
            rate *= 0.01f * k;
        }
    }
    if (PMW(0x240) & 1) {
        count = PML(0x144);
        if (count > PML(0x244)) {
            count = PML(0x244);
        }
        if (count == 0) {
            count = PML(0x244);
        }
    } else {
        count = 0;
        if (fn_80016250(rate) > 1e-7f) {
            float acc = self->f1D0 + dt;
            count = (long)(rate * acc);
            self->f1D0 = acc - (float)count / rate;
        }
    }
    if (count + self->n1DC > PMW(0x244)) {
        count = PMW(0x244) - self->n1DC;
    }
    if (PMW(0x68) != 0) {
        if (count + self->n25C > PMW(0x68)) {
            count = PMW(0x68) - self->n25C;
        }
    }
    if (PMF(0x60)) {
        if (self->f254 >= PMF(0x60)) {
            count = 0;
        }
    }
    if (count <= 0) {
        return;
    }
    m = fn_8019FF64(self, &inv);
    unsigned long nPos = PMW(0x4C);
    if (nPos != self->n1F4) {
        self->p1F0 = (MTH_tt_Vector3*)fn_800400DC(lbl_804A807C, nPos * 0xC,
                                                  *(void**)(fn_80007368(lbl_804A807C) + 0x24));
        self->n1F4 = PMW(0x4C);
    }
    while (count-- != 0) {
        if (self->freeHead1E0 != 0xffff) {
            e = (K3D_tt_Particule*)(self->live1E4 + self->freeHead1E0 * 0x154);
            self->freeHead1E0 = e->u02;
        } else {
            e = (K3D_tt_Particule*)(self->live1E4 + self->n1D8 * 0x154);
            self->n1D8++;
        }
        self->n1DC++;
        memset(e, 0, 0x154);
        self->n25C++;
        e->u04 = 0xffff;
        e->u06 = self->liveHead1E2;
        unsigned short idx = (unsigned short)(((char*)e - self->live1E4) / 0x154);
        if (self->liveHead1E2 != 0xffff) {
            ((K3D_tt_Particule*)self->live1E4)[self->liveHead1E2].u04 = idx;
        }
        self->liveHead1E2 = idx;
        e->w14C = 0;
        self->SetInstFlags(e, (PAR_tt_Phase*)PMP(0x24C));
        fn_8019A128(self, e, PMP(0x24C));
        self->SetPBlend(&e->bA8, (PAR_tt_Phase*)PMP(0x24C), 0, e->u02);
        self->SetPBlend(&e->bC8, (PAR_tt_Phase*)(PMP(0x24C) + 0xE4), &e->bA8, e->u02);
        memcpy(&e->b88, &e->bA8, 0x20);
        if (PMW(0x4C) != 0 && self->n1E8 != 0 && PML(0x48) != 0) {
            PAR_M_VecCopy(&e->pos, &self->p1F0[self->n1EC]);
        } else {
            int r = fn_802AE468();
            switch (PML(0x48)) {
            case 0:
                MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, PMV(0x9C));
                MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                if (PML(0x58) == 0x1A) {
                    // camera-attached emitter: position re-expressed in the main camera frame
                    fn_80010CE0(&e->pos, &e->pos, fn_802A2B20((char*)lbl_8054E178 + 0x5DC));
                    MTH_Matrix44Vec3Transform(&e->pos, fn_802A2B8C((char*)lbl_8054E178 + 0x5DC), &e->pos);
                }
                break;
            case 1:
                switch (PML(0x44)) {
                case 1:
                    if (PMW(0x240) & 0x10000) {
                        if (r & 1) {
                            v.y = PRND(0xAC, 0xA0, 0xB8);
                            v.z = PMF(0xA4) + ((r & 2) ? PMF(0xB0) : PMF(0xBC));
                        } else {
                            v.y = PMF(0xA0) + ((r & 2) ? PMF(0xAC) : PMF(0xB8));
                            v.z = PRND(0xB0, 0xA4, 0xBC);
                        }
                    } else {
                        v.y = PRND(0xAC, 0xA0, 0xB8);
                        v.z = PRND(0xB0, 0xA4, 0xBC);
                    }
                    v.x = PMF(0x9C);
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                    break;
                case 2:
                    if (PMW(0x240) & 0x10000) {
                        if (r & 1) {
                            v.x = PRND(0xA8, 0x9C, 0xB4);
                            v.z = PMF(0xA4) + ((r & 2) ? PMF(0xB0) : PMF(0xBC));
                        } else {
                            v.x = PMF(0x9C) + ((r & 2) ? PMF(0xA8) : PMF(0xB4));
                            v.z = PRND(0xB0, 0xA4, 0xBC);
                        }
                    } else {
                        v.x = PRND(0xA8, 0x9C, 0xB4);
                        v.z = PRND(0xB0, 0xA4, 0xBC);
                    }
                    v.y = PMF(0xA0);
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                    break;
                case 3:
                    if (PMW(0x240) & 0x10000) {
                        if (r & 1) {
                            v.x = PRND(0xA8, 0x9C, 0xB4);
                            v.y = PMF(0xA0) + ((r & 2) ? PMF(0xAC) : PMF(0xB8));
                        } else {
                            v.x = PMF(0x9C) + ((r & 2) ? PMF(0xA8) : PMF(0xB4));
                            v.y = PRND(0xAC, 0xA0, 0xB8);
                        }
                    } else {
                        v.x = PRND(0xA8, 0x9C, 0xB4);
                        v.y = PRND(0xAC, 0xA0, 0xB8);
                    }
                    v.z = PMF(0xA4);
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                    break;
                case 0:
                    if (PMW(0x240) & 0x10000) {
                        if (r & 1) {
                            v.x = PRND(0xA8, 0x9C, 0xB4);
                            v.y = PRND(0xAC, 0xA0, 0xB8);
                            v.z = PMF(0xA4) + ((r & 2) ? PMF(0xB0) : PMF(0xBC));
                        } else if (r & 2) {
                            v.x = PRND(0xA8, 0x9C, 0xB4);
                            v.y = PMF(0xA0) + ((r & 4) ? PMF(0xAC) : PMF(0xB8));
                            v.z = PRND(0xB0, 0xA4, 0xBC);
                        } else {
                            v.x = PMF(0x9C) + ((r & 8) ? PMF(0xA8) : PMF(0xB4));
                            v.y = PRND(0xAC, 0xA0, 0xB8);
                            v.z = PRND(0xB0, 0xA4, 0xBC);
                        }
                    } else {
                        // shell between the box and the inner box (scale cfg+0x98); the inner bounds
                        // are mixed with the x centre below exactly as in the original code
                        PMF(0xC0) = PMF(0x9C);
                        PMF(0xC4) = PMF(0xA0);
                        PMF(0xC8) = PMF(0xA4);
                        PMF(0xD8) = PMF(0x98) * PMF(0xB4);
                        PMF(0xDC) = PMF(0x98) * PMF(0xB8);
                        PMF(0xE0) = PMF(0x98) * PMF(0xBC);
                        PMF(0xCC) = PMF(0x98) * PMF(0xA8);
                        PMF(0xD0) = PMF(0x98) * PMF(0xAC);
                        PMF(0xD4) = PMF(0x98) * PMF(0xB0);
                        if (r & 1) {
                            a = PRND(0xE0, 0xA4, 0xBC);
                            b = PRND(0xD4, 0xA4, 0xB0);
                            v.x = PRND(0xA8, 0x9C, 0xB4);
                            v.y = PRND(0xAC, 0xA0, 0xB8);
                            b = (r & 2) ? b : a;
                            v.z = PMF(0x9C) + b;
                        } else if (r & 2) {
                            a = PRND(0xDC, 0xA0, 0xB8);
                            b = PRND(0xD0, 0xA0, 0xAC);
                            v.x = PRND(0xA8, 0x9C, 0xB4);
                            b = (r & 4) ? b : a;
                            v.y = PMF(0x9C) + b;
                            v.z = PRND(0xB0, 0xA4, 0xBC);
                        } else {
                            a = PRND(0xD8, 0x9C, 0xB8);
                            b = PRND(0xCC, 0x9C, 0xAC);
                            v.x = PMF(0x9C) + ((r & 8) ? PMF(0xA8) : PMF(0xB4));
                            v.y = PRND(0xAC, 0xA0, 0xB8);
                            v.z = PRND(0xB0, 0xA4, 0xBC);
                        }
                    }
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                    break;
                }
                break;
            case 2:
                switch (PML(0x44)) {
                case 1:
                    CosSin(f32_RandInter__Fff(0.0f, 6.2831855f), &c1, &s1);
                    a = (PMW(0x240) & 0x10000) ? PMF(0xA8) : f32_RandInter__Fff(PMF(0xCC), PMF(0xA8));
                    fn_80015FD4(&v, &lbl_804241F4, a * c1);
                    MTH_Vec3AddScale(&v, &v, &lbl_80424200, a * s1);
                    MTH_Vec3Add(&v, &v, PMV(0x9C));
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                    break;
                case 2:
                    CosSin(f32_RandInter__Fff(0.0f, 6.2831855f), &c1, &s1);
                    a = (PMW(0x240) & 0x10000) ? PMF(0xA8) : f32_RandInter__Fff(PMF(0xCC), PMF(0xA8));
                    fn_80015FD4(&v, &lbl_804241E8, a * c1);
                    MTH_Vec3AddScale(&v, &v, &lbl_80424200, a * s1);
                    MTH_Vec3Add(&v, &v, PMV(0x9C));
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                    break;
                case 3:
                    CosSin(f32_RandInter__Fff(0.0f, 6.2831855f), &c1, &s1);
                    a = (PMW(0x240) & 0x10000) ? PMF(0xA8) : f32_RandInter__Fff(PMF(0xCC), PMF(0xA8));
                    fn_80015FD4(&v, &lbl_804241E8, a * c1);
                    MTH_Vec3AddScale(&v, &v, &lbl_804241F4, a * s1);
                    MTH_Vec3Add(&v, &v, PMV(0x9C));
                    MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                    break;
                }
                break;
            case 4:
                a = f32_RandInter__Fff(0.0f, 3.1415927f);
                b = f32_RandInter__Fff(1.5707964f, -1.5707964f);
                CosSin(a, &c1, &s1);
                CosSin(b, &c2, &s2);
                a = (PMW(0x240) & 0x10000) ? PMF(0xA8) : f32_RandInter__Fff(PMF(0xCC), PMF(0xA8));
                fn_80015FD4(&v, &lbl_804241E8, c2 * (a * c1));
                MTH_Vec3AddScale(&v, &v, &lbl_80424200, c2 * (a * s1));
                MTH_Vec3AddScale(&v, &v, &lbl_804241F4, a * s2);
                MTH_Vec3Add(&v, &v, PMV(0x9C));
                MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                break;
            case 3:
                a = f32_RandInter__Fff(0.0f, 6.2831855f);
                b = f32_RandInter__Fff(-1.5707964f, 1.5707964f);
                CosSin(a, &c1, &s1);
                CosSin(b, &c2, &s2);
                a = (PMW(0x240) & 0x10000) ? PMF(0xA8) : f32_RandInter__Fff(PMF(0xCC), PMF(0xA8));
                fn_80015FD4(&v, &lbl_804241E8, c2 * (a * c1));
                MTH_Vec3AddScale(&v, &v, &lbl_804241F4, c2 * (a * s1));
                MTH_Vec3AddScale(&v, &v, &lbl_80424200, a * s2);
                MTH_Vec3Add(&v, &v, PMV(0x9C));
                MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                break;
            case 5:
                CosSin(f32_RandInter__Fff(0.0f, 6.2831855f), &c1, &s1);
                a = (PMW(0x240) & 0x10000) ? PMF(0xA8) : f32_RandInter__Fff(PMF(0xCC), PMF(0xA8));
                fn_80015FD4(&v, &lbl_804241E8, a * c1);
                MTH_Vec3AddScale(&v, &v, &lbl_804241F4, a * s1);
                MTH_Vec3Add(&v, &v, PMV(0x9C));
                v.z += f32_RandInter__Fff(0.5f * -PMF(0xAC), 0.5f * PMF(0xAC));
                MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m, &v);
                MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                break;
            case 6:
                if (PMP(0x1B0) != 0) {
                    char* geo = (char*)((K3D_MeshList*)PMP(0x1B0))->vf2(0);
                    switch (PMW(0x1B4)) {
                    case 0:
                        vtx = self->n25C % *(unsigned long*)(geo + 0x24);
                        break;
                    case 1:
                        vtx = fn_80035C10(0, *(unsigned long*)(geo + 0x24));
                        break;
                    }
                    char* gom = (char*)((K3D_geometric*)geo)->po_GetGOM(GOM_Type_9, 0);
                    char* lod;
                    if (gom != 0 && (lod = *(char**)(gom + 0x10)) != 0) {
                        while (*(char**)(lod + 0xA8) != 0) {
                            lod = *(char**)(lod + 0xA8);
                        }
                        if (*(char**)(lod + 4) != 0) {
                            MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m,
                                                      (MTH_tt_Vector3*)(*(char**)(lod + 4) + vtx * 0xC));
                        } else {
                            MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m,
                                                      (MTH_tt_Vector3*)(*(char**)(geo + 0x28) + vtx * 0xC));
                        }
                    } else {
                        MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)m,
                                                  (MTH_tt_Vector3*)(*(char**)(geo + 0x28) + vtx * 0xC));
                    }
                    MTH_Vec3Add(&e->pos, &v, (MTH_tt_Vector3*)((char*)m + 0x80));
                } else {
                    fn_8001594C(&e->pos);
                }
                break;
            }
        }
        if (PML(0x58) == 0x10) {
            fn_80017540(&e->v38, f32_RandInter__Fff(-1.0f, 1.0f), f32_RandInter__Fff(-1.0f, 1.0f), f32_RandInter__Fff(-1.0f, 1.0f));
            fn_80017540(&e->v2C, f32_RandInter__Fff(-1.0f, 1.0f), f32_RandInter__Fff(-1.0f, 1.0f), f32_RandInter__Fff(-1.0f, 1.0f));
            fn_80033584(&e->v38, &e->v38);
            fn_80033584(&e->v2C, &e->v2C);
        }
        if (PMW(0x4C) != 0 && PML(0x48) != 0) {
            if (self->n1E8 == 0) {
                PAR_M_VecCopy(&self->p1F0[self->n1EC], &e->pos);
            }
            self->n1EC++;
            if (self->n1EC == PMW(0x4C)) {
                self->n1E8 = 1;
            }
            self->n1EC = self->n1EC % PMW(0x4C);
        }
        fn_80010CE0(&e->v100, &e->pos,
                    PAR_ObjPos(*(void**)((char*)self->p1BC + 0x18)));
        MTH_Matrix44Vec3Transform(&e->v100, (const MTH_tt_Matrix44*)&inv, &e->v100);
        self->SetInitSpeedFast(e, m, &inv, 0, vtx);
        e->fF4 = f32_RandInter__Fff(PMF(0x10C), PMF(0x110));
        e->fF8 = f32_RandInter__Fff(PMF(0x114), PMF(0x118));
        e->fFC = f32_RandInter__Fff(PMF(0x11C), PMF(0x120));
        e->fE8 = f32_RandInter__Fff(PMF(0x124), PMF(0x128));
        e->fEC = f32_RandInter__Fff(PMF(0x124), PMF(0x128));
        e->fF0 = f32_RandInter__Fff(PMF(0x124), PMF(0x128));
        if (PML(0x50) == 14) {
            e->v6C.x = f32_RandInter__Fff(PMF(0x214) - PMF(0x220), PMF(0x214) + PMF(0x220));
            e->v6C.y = f32_RandInter__Fff(PMF(0x218) - PMF(0x224), PMF(0x218) + PMF(0x224));
            e->v6C.z = f32_RandInter__Fff(PMF(0x21C) - PMF(0x228), PMF(0x21C) + PMF(0x228));
            MTH_Vec3AddScaleEqual(&e->v6C, &e->v44, f32_RandInter__Fff(PMF(0x22C) - PMF(0x230), PMF(0x22C) + PMF(0x230)));
        } else {
            e->v6C.x = f32_RandInter__Fff(PMF(0x12C), PMF(0x138));
            e->v6C.y = f32_RandInter__Fff(PMF(0x130), PMF(0x13C));
            e->v6C.z = f32_RandInter__Fff(PMF(0x134), PMF(0x140));
        }
    }
}


// NONMATCHING: 99.1% one compare emitted signed in the target (cmpwi 1 vs cmplwi; unsigned/signed/enum/short switch subjects and an if chain tried; logic verified)
// ---- 0x801A15B4: GetGenCenter(MTH_tt_TrMatrix*, MTH_tt_Vector3*)
void PAR_subsystem::GetGenCenter(MTH_tt_TrMatrix* m, MTH_tt_Vector3* out) {
    PAR_cfg_* cfg = cfg214;
    MTH_tt_Vector3* v;
    switch (cfg->mode48) {
    case 0:
        v = (MTH_tt_Vector3*)((char*)cfg + 0x9c);
        break;
    case 1:
        v = (MTH_tt_Vector3*)((char*)cfg + 0x9c);
        break;
    case 2:
    case 3:
    case 4:
        v = (MTH_tt_Vector3*)((char*)cfg + 0x9c);
        break;
    default:
        if (f1B8 & 0x200) {
            fn_8001594C(out);
        } else {
            PAR_M_VecCopy(out, (MTH_tt_Vector3*)((char*)m + 0x80));
        }
        return;
    }
    if (f1B8 & 0x200) {
        PAR_M_VecCopy(out, v);
        return;
    }
    if (MTH_b_Vec3NullEpsilon(v, lbl_8054F238)) {
        PAR_M_VecCopy(out, (MTH_tt_Vector3*)((char*)m + 0x80));
    } else {
        MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)m, v);
        MTH_Vec3Add(out, out, (MTH_tt_Vector3*)((char*)m + 0x80));
    }
}

// ---- 0x801A16C4: SpeedGetAxis(MTH_tt_TrMatrix*, MTH_tt_Vector3*, MTH_tt_Vector3*, MTH_tt_Vector3*)
void PAR_subsystem::SpeedGetAxis(MTH_tt_TrMatrix* m, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c) {
    PAR_cfg_* cfg = cfg214;
    char* mm = (char*)m;
    switch ((long)cfg->mode50) {
    case 3:
        fn_8003A7FC(b, (MTH_tt_Vector3*)(mm + 0x40));
        PAR_M_VecCopy(a, (MTH_tt_Vector3*)(mm + 0x50));
        fn_8003A7FC(c, (MTH_tt_Vector3*)(mm + 0x60));
        break;
    case 4:
        PAR_M_VecCopy(a, (MTH_tt_Vector3*)(mm + 0x40));
        fn_8003A7FC(b, (MTH_tt_Vector3*)(mm + 0x50));
        fn_8003A7FC(c, (MTH_tt_Vector3*)(mm + 0x60));
        break;
    case 5:
        fn_8003A7FC(b, (MTH_tt_Vector3*)(mm + 0x60));
        PAR_M_VecCopy(a, (MTH_tt_Vector3*)(mm + 0x40));
        fn_8003A7FC(c, (MTH_tt_Vector3*)(mm + 0x50));
        break;
    case 0:
        PAR_M_VecCopy(b, (MTH_tt_Vector3*)(mm + 0x40));
        PAR_M_VecCopy(a, (MTH_tt_Vector3*)(mm + 0x50));
        PAR_M_VecCopy(c, (MTH_tt_Vector3*)(mm + 0x60));
        break;
    case 1:
        PAR_M_VecCopy(a, (MTH_tt_Vector3*)(mm + 0x40));
        PAR_M_VecCopy(b, (MTH_tt_Vector3*)(mm + 0x50));
        PAR_M_VecCopy(c, (MTH_tt_Vector3*)(mm + 0x60));
        break;
    case 2:
        PAR_M_VecCopy(b, (MTH_tt_Vector3*)(mm + 0x60));
        PAR_M_VecCopy(a, (MTH_tt_Vector3*)(mm + 0x40));
        PAR_M_VecCopy(c, (MTH_tt_Vector3*)(mm + 0x50));
        break;
    default:
        break;
    }
}

// NONMATCHING: 99.7% scratch pointer of the case-14 vector copy is r26 (target r27); SetInitSpeedFast with the same code is [OK] (logic verified)
// ---- 0x801A1854: SetInitSpeed(K3D_tt_Particule*, MTH_tt_TrMatrix*, MTH_tt_TrMatrix*, MTH_tt_Vector3*, unsigned long)
// Mode cfg->mode50 selects the source frame (jump table): 0-5 SpeedGetAxis, 6 random, 7/13 GetGenCenter, 8 object vertex, 9/10 view, 14 matrix.

void PAR_subsystem::SetInitSpeed(K3D_tt_Particule* p, MTH_tt_TrMatrix* m0, MTH_tt_TrMatrix* m1, MTH_tt_Vector3* v, unsigned long n) {
    PAR_subsystem* self = this;
    MTH_tt_Vector3 vA;
    MTH_tt_Vector3 vB;
    MTH_tt_Vector3 vC;
    MTH_tt_Vector3 v60;
    MTH_tt_Vector3 v54;
    MTH_tt_Vector3 v48;
    MTH_tt_Vector3 v3C;
    MTH_tt_Vector3 v30;
    MTH_tt_Vector3 v24;
    MTH_tt_Vector3 t18;
    float c1, s1, c2, s2;
    MTH_tt_Vector3* A;
    MTH_tt_Vector3* B;
    MTH_tt_Vector3* C;
    float b;
    float t;
    float a;
    float f;
    float u;
    float k;
    switch (PMW(0x50)) {
    case 8:
        if (PMP(0x1B0) != 0) {
            char* geo = (char*)((K3D_MeshList*)PMP(0x1B0))->vf2(0);
            if (*(char**)(geo + 0x2C) != 0) {
                if (n == 0xFFFFFFFF) {
                    n = fn_80035C10(0, *(unsigned long*)(geo + 0x24));
                }
                PAR_M_VecCopy(&v54, (MTH_tt_Vector3*)(*(char**)(geo + 0x2C) + n * 0xC));
                MTH_Vec3CrossProduct(&v60, &lbl_80424200, &v54);
                if (MTH_b_Vec3Null(&v60)) {
                    PAR_M_VecCopy2(&v60, &lbl_804241F4);
                }
                MTH_Vec3CrossProduct(&v48, &v60, &v54);
                A = &v60;
                B = &v54;
                C = &v48;
                goto common;
            } else {
                fn_8001594C(&p->speed);
                goto end;
            }
        } else {
            fn_8001594C(&p->speed);
            goto end;
        }
    case 0: case 1: case 2: case 3: case 4: case 5:
        SpeedGetAxis(m0, &vA, &vB, &vC);
        A = &vA;
        B = &vB;
        C = &vC;
        goto common;
    case 9: case 10:
        if (v == 0) {
            B = (MTH_tt_Vector3*)((char*)m0 + 0x60);
            A = (MTH_tt_Vector3*)((char*)m0 + 0x40);
            C = (MTH_tt_Vector3*)((char*)m0 + 0x50);
        } else {
            fn_80010CE0(&v48, &p->pos, fn_802A2B20(lbl_8054E194));
            fn_80033584(&v48, &v48);
            MTH_Vec3CrossProduct(&v60, v, &v48);
            A = &v60;
            B = v;
            C = &v48;
        }
        goto common;
    default:
        A = (MTH_tt_Vector3*)((char*)m0 + 0x40);
        B = (MTH_tt_Vector3*)((char*)m0 + 0x50);
        C = (MTH_tt_Vector3*)((char*)m0 + 0x60);
    common: {
        // optional per-axis curve offsets of the main direction (copied into vB first)
        long flag = 0;
        if (PMP(0x1E4) != 0) {
            PAR_M_VecCopy(&vB, B);
            B = &vB;
            vB.x += MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(PMP(0x1E4), self->f254);
            flag = 1;
        }
        if (PMP(0x1E8) != 0) {
            PAR_M_VecCopy(&vB, B);
            B = &vB;
            vB.y += MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(PMP(0x1E8), self->f254);
            flag = 1;
        }
        if (PMP(0x1EC) != 0) {
            PAR_M_VecCopy(&vB, B);
            B = &vB;
            vB.z += MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(PMP(0x1EC), self->f254);
            flag = 1;
        }
        if (flag != 0) {
            fn_80033584(B, B);
        }
        k = 1.0f;
        if (PMP(0x1D8) != 0) {
            k = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(PMP(0x1D8), self->f254);
        }
        f = f32_RandInter__Fff(PMF(0xFC), PMF(0x100));
        if (!PMF(0x104) && !PMF(0x108)) {
            fn_80015FD4(&p->speed, B, f);
        } else {
            a = k * f32_RandInter__Fff(-PMF(0x104), PMF(0x104));
            u = k * f32_RandInter__Fff(-PMF(0x108), PMF(0x108));
            b = fn_800ECD38(a, 6.2831855f);
            t = fn_800ECD38(u, 6.2831855f);
            OptCosSin_0_2pi(b, &c1, &s1);
            OptCosSin_0_2pi(t, &c2, &s2);
            fn_80015FD4(&p->speed, B, c2 * (f * c1));
            MTH_Vec3AddScale(&p->speed, &p->speed, A, c2 * (f * s1));
            MTH_Vec3AddScale(&p->speed, &p->speed, C, f * s2);
        }
        break;
    }
    case 6:
        p->speed.x = f32_RandInter__Fff(-1.0f, 1.0f);
        p->speed.y = f32_RandInter__Fff(-1.0f, 1.0f);
        p->speed.z = f32_RandInter__Fff(-1.0f, 1.0f);
        fn_80033584(&p->speed, &p->speed);
        fn_80015FD4(&p->speed, &p->speed, f32_RandInter__Fff(PMF(0xFC), PMF(0x100)));
        break;
    case 7: case 13:
        GetGenCenter((MTH_tt_TrMatrix*)((char*)this + 0x94), &v3C);
        fn_80010CE0(&p->speed, &p->pos, &v3C);
        f = PSVECMag(&p->speed);
        k = f;
        if (k) {
            k = f32_RandInter__Fff(PMF(0xFC), PMF(0x100)) / f;
        }
        if (PML(0x50) == 13) {
            k = -k;
        }
        fn_80015FD4(&p->speed, &p->speed, k);
        break;
    case 14: {
        MTH_tt_Matrix44* pm = pt_GetParticleMatrix();
        GetGenCenter((MTH_tt_TrMatrix*)((char*)this + 0x94), &v3C);
        fn_80010CE0(&p->v44, &p->pos, &v3C);
        fn_80033584(&p->v44, &p->v44);
        PAR_M_VecCopy(&v24, (MTH_tt_Vector3*)((char*)pm + 0x20));
        MTH_Vec3CrossProduct(&v30, &v24, &p->v44);
        MTH_Vec3AddScaleEqual(&p->speed, &v24, f32_RandInter__Fff(PMF(0x1FC) - PMF(0x200), PMF(0x1FC) + PMF(0x200)));
        MTH_Vec3AddScaleEqual(&p->speed, &v30, f32_RandInter__Fff(PMF(0x20C) - PMF(0x210), PMF(0x20C) + PMF(0x210)));
        MTH_Vec3AddScaleEqual(&p->speed, &p->v44, f32_RandInter__Fff(PMF(0x204) - PMF(0x208), PMF(0x204) + PMF(0x208)));
        break;
    }
    }
end:
    if (MTH_b_Vec3NullEpsilon(&p->speed, 1e-4f)) {
        p->speed.x = f32_RandInter__Fff(-1.0f, 1.0f);
        p->speed.y = f32_RandInter__Fff(-1.0f, 1.0f);
        p->speed.z = f32_RandInter__Fff(-1.0f, 1.0f);
        fn_80033584(&p->speed, &p->speed);
        fn_80015FD4(&p->speed, &p->speed, f32_RandInter__Fff(PMF(0xFC), PMF(0x100)));
    }
    if (PMP(0x1D0) != 0) {
        fn_80015FD4(&p->speed, &p->speed, MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(PMP(0x1D0), self->f254));
    }
    if ((PMW(0x240) & 0x40000) && lbl_8054DBB8 > 0.001f) {
        // inherit the owner's displacement this frame (cfg+0x270 = inheritance factor)
        fn_80010CE0(&t18, PAR_ObjPos(*(void**)((char*)self->p1BC + 0x18)), (MTH_tt_Vector3*)((char*)self->p1BC + 0x5C));
        MTH_Vec3AddScaleEqual(&p->speed, &t18, PMF(0x270) / lbl_8054DBB8);
    }
    MTH_Matrix44Vec3Transform(&p->v5C, (const MTH_tt_Matrix44*)m1, &p->speed);
    p->f68 = PSVECMag(&p->speed);
}

// ---- 0x801A1F0C: SetInitSpeedFast (SetInitSpeed without the curve offsets, the speed curve and the owner-motion inheritance)
void PAR_subsystem::SetInitSpeedFast(K3D_tt_Particule* p, MTH_tt_TrMatrix* m0, MTH_tt_TrMatrix* m1, MTH_tt_Vector3* v, unsigned long n) {
    PAR_subsystem* self = this;
    MTH_tt_Vector3 vA;
    MTH_tt_Vector3 vB;
    MTH_tt_Vector3 vC;
    MTH_tt_Vector3 v60;
    MTH_tt_Vector3 v54;
    MTH_tt_Vector3 v48;
    MTH_tt_Vector3 v3C;
    MTH_tt_Vector3 v30;
    MTH_tt_Vector3 v24;
    float c1, s1, c2, s2;
    MTH_tt_Vector3* C;
    MTH_tt_Vector3* B;
    MTH_tt_Vector3* A;
    float b;
    float t;
    float a;
    float f;
    float u;
    float k;
    switch (PMW(0x50)) {
    case 8:
        if (PMP(0x1B0) != 0) {
            char* geo = (char*)((K3D_MeshList*)PMP(0x1B0))->vf2(0);
            if (*(char**)(geo + 0x2C) != 0) {
                if (n == 0xFFFFFFFF) {
                    n = fn_80035C10(0, *(unsigned long*)(geo + 0x24));
                }
                PAR_M_VecCopy(&v54, (MTH_tt_Vector3*)(*(char**)(geo + 0x2C) + n * 0xC));
                MTH_Vec3CrossProduct(&v60, &lbl_80424200, &v54);
                if (MTH_b_Vec3Null(&v60)) {
                    PAR_M_VecCopy2(&v60, &lbl_804241F4);
                }
                MTH_Vec3CrossProduct(&v48, &v60, &v54);
                A = &v60;
                B = &v54;
                C = &v48;
                goto common;
            } else {
                fn_8001594C(&p->speed);
                goto end;
            }
        } else {
            fn_8001594C(&p->speed);
            goto end;
        }
    case 0: case 1: case 2: case 3: case 4: case 5:
        SpeedGetAxis(m0, &vA, &vB, &vC);
        A = &vA;
        B = &vB;
        C = &vC;
        goto common;
    case 9: case 10:
        if (v == 0) {
            B = (MTH_tt_Vector3*)((char*)m0 + 0x60);
            A = (MTH_tt_Vector3*)((char*)m0 + 0x40);
            C = (MTH_tt_Vector3*)((char*)m0 + 0x50);
        } else {
            fn_80010CE0(&v48, &p->pos, fn_802A2B20(lbl_8054E194));
            fn_80033584(&v48, &v48);
            MTH_Vec3CrossProduct(&v60, v, &v48);
            A = &v60;
            B = v;
            C = &v48;
        }
        goto common;
    default:
        A = (MTH_tt_Vector3*)((char*)m0 + 0x40);
        B = (MTH_tt_Vector3*)((char*)m0 + 0x50);
        C = (MTH_tt_Vector3*)((char*)m0 + 0x60);
    common: {
        k = 1.0f;
        if (PMP(0x1D8) != 0) {
            k = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(PMP(0x1D8), self->f254);
        }
        f = f32_RandInter__Fff(PMF(0xFC), PMF(0x100));
        if (!PMF(0x104) && !PMF(0x108)) {
            fn_80015FD4(&p->speed, B, f);
        } else {
            a = k * f32_RandInter__Fff(-PMF(0x104), PMF(0x104));
            u = k * f32_RandInter__Fff(-PMF(0x108), PMF(0x108));
            b = fn_800ECD38(a, 6.2831855f);
            t = fn_800ECD38(u, 6.2831855f);
            OptCosSin_0_2pi(b, &c1, &s1);
            OptCosSin_0_2pi(t, &c2, &s2);
            fn_80015FD4(&p->speed, B, c2 * (f * c1));
            MTH_Vec3AddScale(&p->speed, &p->speed, A, c2 * (f * s1));
            MTH_Vec3AddScale(&p->speed, &p->speed, C, f * s2);
        }
        break;
    }
    case 6:
        p->speed.x = f32_RandInter__Fff(-1.0f, 1.0f);
        p->speed.y = f32_RandInter__Fff(-1.0f, 1.0f);
        p->speed.z = f32_RandInter__Fff(-1.0f, 1.0f);
        fn_80033584(&p->speed, &p->speed);
        fn_80015FD4(&p->speed, &p->speed, f32_RandInter__Fff(PMF(0xFC), PMF(0x100)));
        break;
    case 7: case 13:
        GetGenCenter((MTH_tt_TrMatrix*)((char*)this + 0x94), &v3C);
        fn_80010CE0(&p->speed, &p->pos, &v3C);
        f = PSVECMag(&p->speed);
        k = f;
        if (k) {
            k = f32_RandInter__Fff(PMF(0xFC), PMF(0x100)) / f;
        }
        if (PML(0x50) == 13) {
            k = -k;
        }
        fn_80015FD4(&p->speed, &p->speed, k);
        break;
    case 14: {
        MTH_tt_Matrix44* pm = pt_GetParticleMatrix();
        GetGenCenter((MTH_tt_TrMatrix*)((char*)this + 0x94), &v3C);
        fn_80010CE0(&p->v44, &p->pos, &v3C);
        fn_80033584(&p->v44, &p->v44);
        PAR_M_VecCopy(&v24, (MTH_tt_Vector3*)((char*)pm + 0x20));
        MTH_Vec3CrossProduct(&v30, &v24, &p->v44);
        MTH_Vec3AddScaleEqual(&p->speed, &v24, f32_RandInter__Fff(PMF(0x1FC) - PMF(0x200), PMF(0x1FC) + PMF(0x200)));
        MTH_Vec3AddScaleEqual(&p->speed, &v30, f32_RandInter__Fff(PMF(0x20C) - PMF(0x210), PMF(0x20C) + PMF(0x210)));
        MTH_Vec3AddScaleEqual(&p->speed, &p->v44, f32_RandInter__Fff(PMF(0x204) - PMF(0x208), PMF(0x204) + PMF(0x208)));
        break;
    }
    }
end:
    if (MTH_b_Vec3NullEpsilon(&p->speed, 1e-4f)) {
        p->speed.x = f32_RandInter__Fff(-1.0f, 1.0f);
        p->speed.y = f32_RandInter__Fff(-1.0f, 1.0f);
        p->speed.z = f32_RandInter__Fff(-1.0f, 1.0f);
        fn_80033584(&p->speed, &p->speed);
        fn_80015FD4(&p->speed, &p->speed, f32_RandInter__Fff(PMF(0xFC), PMF(0x100)));
    }
    MTH_Matrix44Vec3Transform(&p->v5C, (const MTH_tt_Matrix44*)m1, &p->speed);
    p->f68 = PSVECMag(&p->speed);
}

extern "C" void* __ct__18K3D_VisualInstanceFv(void* p);
extern "C" void* fn_80168918(void* blk);
extern "C" long fn_80168958(void* pool, unsigned long newcap);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* pool);
extern "C" void Init__12K3D_MeshListFUlQ212K3D_MeshList19eInstanceColorUsageUlUl(void* list, unsigned long n, long usage, unsigned long a, unsigned long b);
template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long capacity;   // 0x04
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
        inline PoolHeader(T* buf, unsigned long cnt);       // builds the free list 0, 1, .., cnt-1, -1
        static void* operator new(unsigned long, void* p) { return p; }
        inline bool b_FreeItem(T* p);                       // false when p is not in this page
    };
    PoolHeader** pages;       // 0x00
    unsigned long count;      // 0x04
    unsigned long capacity;   // 0x08
    unsigned long perPage;    // 0x0C
    unsigned long align;      // 0x10
    inline T* po_Alloc();     // operator new of the pooled class
    inline void FreeItem(T* p);   // operator delete of the pooled class
};
extern void* lbl_8054DF60;                  // K3D_VisualInstance pool (TOOdynpool<K3D_VisualInstance>, 0x180-byte items)
// TOOdynpool<T>::po_Alloc (the pooled class's operator new): an item from the first page with a free one, otherwise
// a new page (header padded to the pool alignment + perPage items) on the K3D heap, its PoolHeader constructed in
// place (free list 0, 1, .., n-1, -1) and appended to the page vector (grow x1.5+4, at most x2, at least 4).
// The original nests inline functions (heap wrapper, PoolHeader constructor in po_Alloc, po_Alloc in operator new);
// CodeWarrior inlines nested functions with branches/loops only inside an always_inline region, which covers the
// helpers and their caller. Locals are declared up front in the order the allocator needs; the constructor's
// first argument is the named local `buf` (an argument held in a named local of po_Alloc gives the original
// argument registers, r4 = buf / r5 = n). Same text in every unit (math_8025C6F0.cpp form): shared-header material.
#pragma push
#pragma always_inline on
inline void* K3D_HeapAlloc(void* heap, unsigned long size, unsigned long align) {
    return fn_800401B0(heap, size, align, *(void**)((char*)fn_80007368(heap) + 0x24));
}
template <> inline TOOdynpool<K3D_VisualInstance>::PoolHeader::PoolHeader(K3D_VisualInstance* buf, unsigned long cnt) {
    unsigned long k;
    char* it;
    freeHead = 0;
    capacity = cnt;
    used = 0;
    if (buf != 0) {
        items = (char*)buf;
    } else {
        items = (char*)(this + 1);
    }
    it = items;
    for (k = 0; k < cnt - 1; k++) {
        *(unsigned long*)it = k + 1;
        it += 0x180;
    }
    *(long*)it = -1;
}
template <> inline K3D_VisualInstance* TOOdynpool<K3D_VisualInstance>::po_Alloc() {
    unsigned long al;
    unsigned long hdr;
    void* page;
    unsigned long size;
    unsigned long c;
    unsigned long i;
    unsigned long rem;
    K3D_VisualInstance* buf;
    PoolHeader* ph;
    unsigned long last;
    for (i = 0; i < count; i++) {
        K3D_VisualInstance* p = (K3D_VisualInstance*)fn_80168918(pages[i]);
        if (p != 0) {
            return p;
        }
    }
    al = align;
    rem = 0x10 % al;
    hdr = ((rem != 0) ? al - rem : 0) + 0x10;
    size = hdr + perPage * 0x180;
    page = K3D_HeapAlloc(lbl_804A807C, size, al);
    ph = new (page) PoolHeader(buf = (K3D_VisualInstance*)((char*)page + hdr), perPage);
    long ok;
    if (pages == 0 || count == capacity) {
        unsigned long want = (capacity * 3) / 2 + 4;
        if (want > capacity * 2) {
            want = capacity * 2;
        }
        if (want < 4) {
            want = 4;
        }
        ok = fn_80168958(this, want);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pages[count] = ph;
        c = count + 1;
        if (c > capacity) {
            fn_80168958(this, c);
        }
        count = c;
    }
    last = count - 1;
    return (K3D_VisualInstance*)fn_80168918(pages[last]);
}
// K3D_VisualInstance::operator new: the visual-instance pool at lbl_8054DF60.
inline void* K3D_NewVisualInstance() {
    return ((TOOdynpool<K3D_VisualInstance>*)lbl_8054DF60)->po_Alloc();
}

// ---- 0x801A2460: CheckGeomVisualInstance()
void PAR_subsystem::CheckGeomVisualInstance() {
    if (!(cfg214 != 0 && cfg214->src14 != 0) || (cfg214 != 0 && cfg214->f54 != 2 && p3F8 != 0)) {
        // no source mesh any more (or a non-mesh mode with an instance): drop the instance and the list
        if (p3F8 != 0) {
            lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)p3F8, 0, 0);
            delete (K3D_GraphicInstance*)p3F8;
            p3F8 = 0;
        }
        if (p1C0 != 0) {
            delete p1C0;
            p1C0 = 0;
        }
    } else if (cfg214->f54 == 2) {
        K3D_MeshList* ml = p1C0;
        if (ml != 0 && ml->cap != cfg214->max244) {
            delete ml;
            p1C0 = 0;
        }
        if (p1C0 == 0) {
            p1C0 = new K3D_MeshList;
            Init__12K3D_MeshListFUlQ212K3D_MeshList19eInstanceColorUsageUlUl(p1C0, cfg214->max244, 0, 1, 1);
        }
        void* x = ((K3D_MeshList*)cfg214->src14)->vf2(0);
        K3D_MeshList* list = p1C0;
        list->unk34 = x;
        list->vf6();
        if (p3F8 == 0) {
            void* item = K3D_NewVisualInstance();
            if (item != 0) {
                item = __ct__18K3D_VisualInstanceFv(item);
            }
            p3F8 = item;
            InitGeomVisualInstance();
            UpdateRenderState(1, 0);
        }
        ((K3D_GraphicInstance*)p3F8)->p0B8 = p1C0;
    }
    if (p3F8 != 0) {
        ((K3D_GraphicInstance*)p3F8)->bCD = *(unsigned char*)((char*)p1BC + 0x155);
        ((K3D_GraphicInstance*)p3F8)->bD2 = *(unsigned char*)((char*)p1BC + 0x15A);
        ((K3D_GraphicInstance*)p3F8)->w14 = *(unsigned long*)((char*)p1BC + 0x9C);
        ((K3D_GraphicInstance*)p3F8)->pC0 = cfg214->w00;
        ((K3D_GraphicInstance*)p3F8)->p10 = p1C0->vf17(0, cfg214->w00);
    }
}
#pragma pop

// ---- 0x801A2864: __dt__12K3D_MeshListFv (deleting destructor)
extern "C" void fn_8022A8A8(void* p);
void LOA_AddRefToAddress(void* p, long n);
K3D_MeshList::~K3D_MeshList() {
}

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
    char* meta = (char*)self->p40C;
    self->n1D8 = 0;
    self->n1DC = 0;
    self->freeHead1E0 = 0xffff;
    self->liveHead1E2 = 0xffff;
    self->f1D0 = 0.0f;
    self->n1FC = 0;
    self->n1EC = 0;
    self->n1E8 = 0;
    if (meta != 0) {
        *(unsigned long*)(meta + 0x24) = 0;
    }
    for (unsigned long i = 0; i < 4; i++) {
        unsigned long id = *(unsigned long*)((char*)self->cfg214 + 0x80 + i * 4);
        char* gobj = (char*)self->p1BC;
        void* arr = *(char**)(gobj + 0x18) + 0x2c;
        void* mod = lbl_8054DD84->po_ModifierFindByID((TOOarray*)arr, 10, id);
        if (mod == 0) {
            self->child204[i] = 0;
        } else {
            unsigned char sid = *(unsigned char*)((char*)self->cfg214 + i + 0x90);
            self->child204[i] = ((PAR*)mod)->po_SubSystem_GetByID(sid);
        }
    }
    if (self->p410 != 0) {
        ((CMetaballs*)self->p410)->Reinit();
    }
}

// ---- 0x801A2A64: fn_801A2A64 (script property setter: id selects the field, k = value >> 8 is the phase index)
extern "C" void fn_801A2A64(void* self0, long id, long k0, unsigned long v) {
    PAR_subsystem* self = (PAR_subsystem*)self0;
    char* cfg = (char*)self->cfg214;
    if (cfg == 0) {
        return;
    }
    switch (id) {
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
    case 0x1:
        *(unsigned char*)(cfg + 0x40) = (unsigned char)v;
        K3D_PArticleModel::patch_ConvertOldSpawnShapeType(*(unsigned char*)((char*)self->cfg214 + 0x40),
                                                          (PAR_SHAPETYPE*)((char*)self->cfg214 + 0x48),
                                                          (PAR_ORIENTSHAPE*)((char*)self->cfg214 + 0x44));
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
        *(unsigned long*)(cfg + 0x240) &= ~(long)v;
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
    case 0xa:
        *(unsigned long*)(cfg + 0x54) = v;
        break;
    case 0x9:
        ((K3D_PArticleModel*)cfg)->SetAutoStopCount(v);
        break;
    case 0x65:
        *(unsigned short*)(*(char**)(cfg + 0x24c) + (k0 >> 8) * 0xe4 - 0xe4) = (unsigned short)v;
        break;
    case 0x66:
        *(unsigned short*)(*(char**)(cfg + 0x24c) + (k0 >> 8) * 0xe4 - 0xe2) |= (unsigned short)v;
        break;
    case 0x67:
        *(unsigned short*)(*(char**)(cfg + 0x24c) + (k0 >> 8) * 0xe4 - 0xe2) &= (unsigned short)~v;
        break;
    case 0x68:
        *(unsigned long*)(*(char**)((char*)self->cfg214 + 0x24c) + (k0 >> 8) * 0xe4 - 0xd8) = fn_80026B40(v);
        break;
    case 0x69:
        *(unsigned long*)(*(char**)((char*)self->cfg214 + 0x24c) + (k0 >> 8) * 0xe4 - 0xb8) = fn_80026B40(v);
        break;
    case 0xc9:
        self->SetConstraintId((unsigned char)k0 - 1, v);
        break;
    }
}

// ---- 0x801A2CDC: fn_801A2CDC (script property getter, counterpart of fn_801A2A64)
extern "C" unsigned long fn_801A2CDC(void* self0, unsigned short id, long k0) {
    PAR_subsystem* self = (PAR_subsystem*)self0;
    char* cfg = (char*)self->cfg214;
    if (cfg == 0) {
        return 0;
    }
#define PAR_PH() (*(char**)(cfg + 0x24c) + (k0 >> 8) * 0xe4)
    switch (id) {
    case 0x38: return (self->f1B8 & 0x1) != 0;
    case 0x39: return (self->f1B8 & 0x2) != 0;
    case 0x3a: return (self->f1B8 & 0x4) != 0;
    case 0x1: return *(unsigned char*)(cfg + 0x40);
    case 0x2: return (unsigned char)*(unsigned long*)(cfg + 0x50);
    case 0x3: return *(unsigned char*)((char*)self->p1BC + 0x155);
    case 0x4: return *(unsigned long*)(cfg + 0x240);
    case 0x5: return *(unsigned long*)(cfg + 0x240);
    case 0x6: return *(unsigned long*)(cfg + 0x244);
    case 0x7: return *(unsigned long*)(cfg + 0x248);
    case 0x8: return (unsigned char)*(unsigned long*)(cfg + 0x58);
    case 0xa: return (unsigned char)*(unsigned long*)(cfg + 0x54);
    case 0x9: return *(unsigned long*)(cfg + 0x68);
    case 0x3b:
        // finished: no live particle and the count (cfg+0x68) or time (cfg+0x60) limit is reached
        if (self->n1DC == 0) {
            if (*(unsigned long*)(cfg + 0x68) != 0 && self->n25C >= *(unsigned long*)(cfg + 0x68)) {
                return 1;
            }
            if (*(float*)(cfg + 0x60) && self->f254 >= *(float*)(cfg + 0x60)) {
                return 1;
            }
        }
        return 0;
    case 0x65: return *(unsigned short*)(PAR_PH() - 0xe4);
    case 0x66: return *(unsigned short*)(PAR_PH() - 0xe2);
    case 0x67: return *(unsigned short*)(PAR_PH() - 0xe2);
    case 0x68: return fn_80026B40(*(unsigned long*)(PAR_PH() - 0xd8));
    case 0x69: return fn_80026B40(*(unsigned long*)(PAR_PH() - 0xb8));
    case 0xc9: return *(unsigned long*)(cfg + (unsigned char)k0 * 0x44 + 0x26c);
    }
#undef PAR_PH
    return 0;
}

// ---- 0x801A2F34: fn_801A2F34 (script float property setter; id selects the field, k = value >> 8 the phase)
extern "C" void fn_801A2F34(void* self0, unsigned short id, long k0, float v) {
    PAR_subsystem* self = (PAR_subsystem*)self0;
    char* cfg = (char*)self->cfg214;
    if (cfg == 0) {
        return;
    }
#define PAR_PHF(o) (*(float*)(*(char**)(cfg + 0x24c) + (k0 >> 8) * 0xe4 - (o)))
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
    case 0x33:
    case 0x3e:
        *(float*)(cfg + 0xcc) = v;
        *(float*)((char*)self->cfg214 + 0xcc) = v;
        break;
    case 0x3c: *(float*)(cfg + 0xa8) = v; break;
    case 0x3d: *(float*)(cfg + 0xac) = v; break;
    case 0x51: ((K3D_PArticleModel*)cfg)->SetAutoStopLoop(v); break;
    case 0x50: *(float*)(cfg + 0x60) = v; break;
    case 0x64: PAR_PHF(0xe0) = v; break;
    case 0x65: PAR_PHF(0xdc) = v; break;
    case 0x66: PAR_PHF(0x98) = v; break;
    case 0x67: PAR_PHF(0x94) = v; break;
    case 0x6a: PAR_PHF(0x90) = v; break;
    case 0x68: PAR_PHF(0x8c) = v; break;
    case 0x69: PAR_PHF(0x88) = v; break;
    case 0x6b: PAR_PHF(0x84) = v; break;
    case 0xc8: case 0xc9: case 0xca: case 0xcb: case 0xcc: case 0xcd: case 0xce: case 0xcf:
    case 0xd0: case 0xd1: case 0xd2: case 0xd3: case 0xd4: case 0xd5: case 0xd6: case 0xd7:
        // per-constraint records (stride 0x44, index = low byte of k0)
        *(float*)(cfg - 0xb0 + (unsigned char)k0 * 0x44 + id * 4) = v;
        break;
    }
#undef PAR_PHF
}

// ---- 0x801A31A8: fn_801A31A8 (script float property getter, counterpart of fn_801A2F34; k = value >> 8 the phase)
extern "C" float fn_801A31A8(void* self0, unsigned short id, long k0) {
    PAR_subsystem* self = (PAR_subsystem*)self0;
    char* cfg = (char*)self->cfg214;
    if (cfg == 0) {
        return -1.0f;
    }
#define PAR_PHF(o) (*(float*)(*(char**)(cfg + 0x24c) + (k0 >> 8) * 0xe4 - (o)))
    switch (id) {
    case 0x1: return *(float*)(cfg + 0xf8);
    case 0x2: return *(float*)(cfg + 0xfc);
    case 0x3: return *(float*)(cfg + 0x100);
    case 0x4: return *(float*)(cfg + 0x104);
    case 0x5: return *(float*)(cfg + 0x108);
    case 0x6: return *(float*)(cfg + 0x10c);
    case 0x7: return *(float*)(cfg + 0x110);
    case 0x9: return *(float*)(cfg + 0x118);
    case 0xb: return *(float*)(cfg + 0x120);
    case 0x32: return *(float*)(cfg + 0xa8);
    case 0x33: return *(float*)(cfg + 0xcc);
    case 0x3e: return *(float*)(cfg + 0xcc);
    case 0x3c: return *(float*)(cfg + 0xa8);
    case 0x3d: return *(float*)(cfg + 0xac);
    case 0x51: return *(float*)(cfg + 0x64);
    case 0x50: return *(float*)(cfg + 0x60);
    case 0x64: return PAR_PHF(0xe0);
    case 0x65: return PAR_PHF(0xdc);
    case 0x66: return PAR_PHF(0x98);
    case 0x67: return PAR_PHF(0x94);
    case 0x6a: return PAR_PHF(0x90);
    case 0x68: return PAR_PHF(0x8c);
    case 0x69: return PAR_PHF(0x88);
    case 0x6b: return PAR_PHF(0x84);
    case 0xc8: case 0xc9: case 0xca: case 0xcb: case 0xcc: case 0xcd: case 0xce: case 0xcf:
    case 0xd0: case 0xd1: case 0xd2: case 0xd3: case 0xd4: case 0xd5: case 0xd6: case 0xd7:
        return *(float*)(cfg - 0xb0 + (unsigned char)k0 * 0x44 + id * 4);
    }
#undef PAR_PHF
    return 0.0f;
}

// ---- 0x801A341C: fn_801A341C (script vector property setter; id selects the field, k0 the record index)
extern "C" void fn_801A341C(void* self0, unsigned short id, long k0, MTH_tt_Vector3* v) {
    PAR_subsystem* self = (PAR_subsystem*)self0;
    char* cfg = (char*)self->cfg214;
    if (cfg == 0) {
        return;
    }
    switch (id) {
    case 0x1: PAR_M_VecCopy((MTH_tt_Vector3*)(cfg + 0x12c), v); break;
    case 0x2: PAR_M_VecCopy((MTH_tt_Vector3*)(cfg + 0x138), v); break;
    case 0x1e:
        PAR_M_VecCopy((MTH_tt_Vector3*)(cfg + 0x28), v);
        *(unsigned long*)((char*)self->p1BC + 0x230) = 1;
        break;
    case 0x1f:
        PAR_M_VecCopy((MTH_tt_Vector3*)(cfg + 0x34), v);
        *(unsigned long*)((char*)self->p1BC + 0x230) = 1;
        break;
    case 0x32:
        PAR_M_VecCopy((MTH_tt_Vector3*)(cfg + 0xa8), v);
        *(unsigned long*)((char*)self->p1BC + 0x230) = 1;
        break;
    case 0x33:
        PAR_M_VecCopy((MTH_tt_Vector3*)(cfg + 0xb4), v);
        *(unsigned long*)((char*)self->p1BC + 0x230) = 1;
        break;
    case 0x34:
        PAR_M_VecCopy((MTH_tt_Vector3*)(cfg + 0x9c), v);
        *(unsigned long*)((char*)self->p1BC + 0x230) = 1;
        break;
    case 0x64: PAR_M_VecCopy((MTH_tt_Vector3*)(cfg + 0x9c), v); break;
    case 0xc8: PAR_M_VecCopy((MTH_tt_Vector3*)(cfg + 0x9c), v); break;
    case 0x12c: case 0x12d: case 0x12e: case 0x12f: case 0x130: case 0x131: case 0x132:
    case 0x133: case 0x134: case 0x135: case 0x136: case 0x137: case 0x138: case 0x139:
        // per-constraint vectors (stride 0x44, record = low byte of k0, 1-based)
        PAR_M_VecCopy((MTH_tt_Vector3*)(cfg + 0x2b4 + ((unsigned char)k0 - 1) * 0x44 + (id - 0x12c) * 4), v);
        break;
    }
}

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
    case 0x12c: case 0x12d: case 0x12e: case 0x12f: case 0x130: case 0x131: case 0x132:
    case 0x133: case 0x134: case 0x135: case 0x136: case 0x137: case 0x138: case 0x139:
        return cfg + 0x2b4 + (idx - 1) * 0x44 + (id - 0x12c) * 4;
    }
    return 0;
}

// ---- 0x801A36D0: IFVSetmat(long, K3D_material*)
void PAR_subsystem::IFVSetmat(long i, K3D_material* m) {
    if (cfg214 == 0) {
        return;
    }
    char* old = *(char**)((char*)this + 0x224);
    if (old != 0) {
        fn_8022A8A8(old);
    }
    *(K3D_material**)((char*)this + 0x224) = m;
    if (m != 0) {
        LOA_AddRefToAddress(m, 1);
    }
}

// ---- 0x801A3730: PAR_subsystem(PAR*)
extern "C" void fn_8029BBB8(void* p);                  // K3D_PARticule_Elem constructor (not named yet)
extern void* __vt__13PAR_subsystem[];
PAR_subsystem::PAR_subsystem(PAR* par) {
    *(void**)this = __vt__13PAR_subsystem;
    fn_8029BBB8((char*)this + 0x218);
    *(unsigned char*)((char*)this + 0x1B4) = 1;
    f1B8 = 7;
    p1BC = par;
    memset(mat04, 0, 0x90);
    mat04[0x00] = mat04[0x05] = mat04[0x0A] = mat04[0x0F] = mat04[0x10] = mat04[0x15] = mat04[0x1A] = mat04[0x1F] = 1.0f;
    p1C0 = 0;
    p3F8 = 0;
    *(unsigned long*)((char*)this + 0x1C8) = 0;
    *(unsigned long*)((char*)this + 0x1C4) = 0;
    cfg214 = 0;
    n1D8 = 0;
    n1DC = 0;
    n1D4 = 0;
    freeHead1E0 = 0xffff;
    liveHead1E2 = 0xffff;
    live1E4 = 0;
    *(void**)((char*)this + 0x414) = 0;
    *(unsigned long*)((char*)this + 0x1F0) = 0;
    *(unsigned long*)((char*)this + 0x1F4) = 0;
    n1EC = 0;
    n1E8 = 0;
    f1D0 = 0.0f;
    p410 = 0;
    memset((char*)this + 0x204, 0, 0x10);
    memset((char*)this + 0x3FC, 0, 0x14);
    gen1F8 = 0;
    n1FC = 0;
    *(unsigned long*)((char*)this + 0x200) = 0;
    *(unsigned long*)((char*)this + 0x1CC) = 0;
    if ((char*)this + 0x124 != (char*)&MTH_gt_TrMatrixIdentity) {
        memcpy((char*)this + 0x124, &MTH_gt_TrMatrixIdentity, 0x90);
    }
}

// ---- 0x801A3868: Destroy(unsigned long flags)
extern "C" void fn_8029BD30(void* p);                   // K3D_PARticule_Elem reset helper (not named yet)
extern "C" void __dt__10CMetaballsFv(void* p, long flag);
struct K3D_tt_DumObj_;
class K3D {
public:
    void DO_Destroy(K3D_tt_DumObj_* d, unsigned long del);
};
// view of the subsystem through its virtual deleting destructor (vtable slot 0)
class PAR_VDel_ {
public:
    virtual ~PAR_VDel_();
};
void PAR_subsystem::Destroy(unsigned long flags) {
    if (p3F8 != 0) {
        lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)p3F8, 0, 0);
        delete (K3D_GraphicInstance*)p3F8;
        p3F8 = 0;
    }
    if (p1C0 != 0) {
        p1C0->vf7();
    }
    p1C0 = 0;
    fn_8029BD30((char*)this + 0x218);
    if (live1E4 != 0) {
        for (unsigned long i = 0; i < n1D8; i++) {
            fn_800403C4(lbl_804A807C, ((K3D_tt_Particule*)(live1E4 + i * 0x154))->p12C);
        }
        fn_800403C4(lbl_804A807C, live1E4);
        live1E4 = 0;
    }
    if (gen1F8 != 0) {
        for (unsigned long i = 0; i < n1FC; i++) {
            fn_800403C4(lbl_804A807C, ((PAR_GenRec*)(gen1F8 + i * 0x160))->p12C);
        }
        fn_800403C4(lbl_804A807C, gen1F8);
        gen1F8 = 0;
    }
    n1FC = 0;
    *(unsigned long*)((char*)this + 0x200) = 0;
    ((K3D*)lbl_8054E178)->DO_Destroy((K3D_tt_DumObj_*)((char*)this + 0x3FC), 1);
    if (cfg214 != 0) {
        PAR_VObj* obj = *(PAR_VObj**)((char*)cfg214 + 0x1b0);
        if (obj != 0) {
            obj->vf9(p3F8, 0);
        }
        ((K3D_PArticleModel*)cfg214)->Destroy(1);
        cfg214 = 0;
    }
    if (p410 != 0) {
        __dt__10CMetaballsFv(p410, 1);
        p410 = 0;
    }
    void* p1f0 = *(void**)((char*)this + 0x1F0);
    n1D8 = 0;
    n1DC = 0;
    n1D4 = 0;
    freeHead1E0 = 0xffff;
    liveHead1E2 = 0xffff;
    *(void**)((char*)this + 0x414) = 0;
    if (p1f0 != 0) {
        fn_800403C4(lbl_804A807C, p1f0);
    }
    if (flags != 0) {
        // delete this: slot 0 of the vtable (deleting destructor), called with flag 1
        delete (PAR_VDel_*)this;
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
