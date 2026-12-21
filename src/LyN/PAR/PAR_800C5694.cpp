// PAR (particle systems) owner class: Destroy, destructor, visual instances, subsystem table, bounding box,
// subsystem create/duplicate and file loading at 0x800C5694-0x800C7ED8 (packet D0541).
// PAR layout (size 0x244, same as PAR_800C4B18.cpp): +0x00 vptr, +0x0A u16, +0x18 owner (OBJ*), +0x20 element count,
// +0x24 element table (void**), +0x28 word, +0x2C MTH_tt_Box, +0x50 current subsystem, +0x54 float, +0x58 int,
// +0x5C MTH_tt_Vector3, +0x68 embedded K3D_PARticule (ctor fn_8025E0AC), +0x224 element array (void**), +0x228..+0x240 words.
// PAR_subsystem layout: +0x1B0 object (virtual, used by CleanIfOld/AfterLoading), +0x1B4 u8 id, +0x1B8 word,
// +0x1BC owner PAR*, +0x214 K3D_PArticleModel*, +0x218 K3D_PARticule_Elem, +0x22C/+0x23C words, +0x3F8 word,
// +0x414 long, subsystem size 0x418.
#include "LyN/lyn.h"

struct MTH_tt_Box;
struct MTH_tt_TrMatrix;
struct BV_OOBox;
struct K3D_Scene;
struct K3D_GraphicInstance;
struct K3D_PArticleModel;
struct LOA_tt_Ref;
struct BIG_S;
struct PAR;
class PAR_subsystem;

extern char lbl_804A807C[0x480];        // K3D heap (alloc fn_80076B78 / fn_8001CBD8, free fn_800403C4)
extern void* lbl_8054DD84;              // universe
extern void* lbl_8054DD80;              // global (BIG_S / loader data)
extern void* lbl_8054E090;              // K3D scene holder (scene = *(lbl + 0x10))

extern "C" void* fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // heap realloc
extern "C" void* fn_80076B78(unsigned long size);                       // heap alloc
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);     // base Destroy
extern "C" void fn_80120F20(void* self);                                       // base constructor
extern "C" void fn_8025E0AC(void* self);                                       // embedded object constructor
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void fn_8029C1D4(void* dst, void* src);
extern "C" void fn_801109FC(void* obj, long, long);
extern "C" void fn_80137B4C(void* universe, void* a, unsigned long* v, unsigned long b, long c);
extern "C" unsigned long fn_8002CCDC(char** cur, long kind, long a, long b);   // read u32 from stream
extern "C" unsigned char fn_8002C964(char** cur, long kind, long flags);       // read u8 from stream
extern "C" void fn_8002D1D0(void* dst, char** cur, long kind, long flags);     // read bytes from stream
extern "C" void fn_800312A4(unsigned long size, void* slot, void (*cb)(LOA_tt_Ref*), void* owner, long flags);
extern "C" void* __ct__3PARFv(void* self);
extern "C" void __ct__8BV_OOBoxFv(void* box);
extern "C" void __dt__8BV_OOBoxFv(void* box, long flags);
extern "C" void Build__8BV_OOBoxFRC10MTH_tt_Box(void* box, const MTH_tt_Box* b);
extern "C" void ToAABox__8BV_OOBoxCFRC15MTH_tt_TrMatrixR10MTH_tt_Box(void* box, const MTH_tt_TrMatrix* m, MTH_tt_Box* out);
void MTH_SetDefaultBox(MTH_tt_Box* b);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void MTH_Vec3Min__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void MTH_Vec3Max__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void FullUpdateGraphicInstances__3MDFFv(void* self);
extern "C" void RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(void* scene, void* inst, const unsigned short* a, unsigned short b);
extern "C" void __dt__13K3D_PARticuleFv(void* self, short flags);
extern "C" void p_Callback_LoadParticleModel__17K3D_PArticleModelFP10LOA_tt_Ref(LOA_tt_Ref* r);
extern "C" void AfterLoading__17K3D_PArticleModelFP5BIG_S(void* model, void* big);
extern "C" void LinkParticleModel__13PAR_subsystemFP17K3D_PArticleModel(void* self, void* m);
extern "C" void Destroy__13PAR_subsystemFUl(void* self, unsigned long flags);
extern "C" void InitGeomVisualInstance__13PAR_subsystemFv(void* self);
extern "C" void InitVisualInstance__13K3D_PARticuleFv(void* self);
extern "C" void ReleaseContent__13K3D_PARticuleFv(void* self);
extern "C" void SetNumberSubSystemElement__13K3D_PARticuleFUl(void* self, unsigned long n);
extern "C" void fn_8002D81C(void* dst, char** cur, unsigned long n, long kind, long flags);
extern "C" unsigned long fn_8002CD98(char** cur, long kind, long flags);
extern "C" float fn_8002CE54(char** cur, long kind, long flags);
extern "C" void* __ct__13PAR_subsystemFP3PAR(void* self, void* owner);
extern "C" void Duplicate__13K3D_PARticuleFP13K3D_PARticule(void* self, void* other);

// Dummy polymorphic view used for the virtual calls of this file (slot N at vtable + 8 + 4*N).
class PAR_V_ {
public:
    virtual void Release(long flags);                  // +0x08 deleting destructor
    virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28();
    virtual void Use(long a, long b);                  // +0x2C (K3D_visual::UseIt)
    virtual void v30(); virtual void v34(); virtual void v38();
    virtual void CleanIfOld(unsigned long a);          // +0x3C
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50();
    virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60();
    virtual void v64();                                // +0x64
    virtual void v68();
    virtual PAR* po_Duplicate(OBJ* o, MDF* m);         // +0x6C
};

class K3D_PARticule {
public:
    void InitVisualInstance();
    void ReleaseContent();
    void SetNumberSubSystemElement(unsigned long n);
    char pad[0x1C0];
};

class PAR_subsystem {
public:
    void Destroy(unsigned long flags);
    void InitGeomVisualInstance();
    void LinkParticleModel(K3D_PArticleModel* m);
    void AfterLoading(PAR* p);
    unsigned long* pu32_LoadFromBuffer(unsigned long* buf);

    char a000[0x1B0];
    void* p1B0;                         // +0x1B0 (virtual object, slot 0x2C in AfterLoading)
    unsigned char id1B4;                // +0x1B4 subsystem id
    char a1B5[0x03];
    unsigned long w1B8;                 // +0x1B8
    void* p1BC;                         // +0x1BC owner PAR* (fields +0x155, +0x156, +0x9C written by the loader)
    char a1C0[0x54];
    K3D_PArticleModel* model214;        // +0x214
    char a218[0x3F8 - 0x218];           // +0x218 K3D_PARticule_Elem
    long f3F8;                          // +0x3F8
    char a3FC[0x414 - 0x3FC];
    long f414;                          // +0x414
};

class PAR {
public:
    void Destroy(unsigned long a, unsigned long b);
    void InitVisualInstance();
    void K3D_LinkElementSubsystem();
    void SubSystem_SetNumber(unsigned long n);
    PAR_subsystem* po_SubSystem_GetByID(unsigned char id);
    PAR_subsystem* po_SubSystem_Create(unsigned long idx, unsigned char id);
    void CleanIfOld(unsigned long a);
    long b_GetAABox(MTH_tt_Box* out, unsigned long flags);
    K3D_material* po_GetMaterial(unsigned long id);
    long Load(OBJ* obj, unsigned long flags, void** slot);
    static void* p_Callback_LoadPAR(LOA_tt_Ref* ref);
    void ComputeGlobalBV();

    void* vt;                           // +0x00
    char pad04[0x04];
    unsigned short ver08;               // +0x08 file version
    unsigned short u0A;                 // +0x0A
    char pad0C[0x0C];
    void* owner;                        // +0x18
    char pad1C[0x04];
    unsigned long count;                // +0x20
    void** table;                       // +0x24
    unsigned long z28;                  // +0x28
    char box2C[0x24];                   // +0x2C MTH_tt_Box
    PAR_subsystem* sub50;               // +0x50
    float f54;                          // +0x54
    long i58;                           // +0x58
    MTH_tt_Vector3 v5C;                 // +0x5C
    K3D_PARticule pt68;                 // +0x68
    unsigned long f228;                 // +0x228
    long f22C;                          // +0x22C
    long f230;                          // +0x230
    long f234;                          // +0x234
    long f238;                          // +0x238
    long f23C;                          // +0x23C
    long f240;                          // +0x240
};

// ---- 0x800C5694: PAR::Destroy(unsigned long, unsigned long)
void PAR::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) {
        return;
    }
    if (table != 0) {
        for (unsigned long i = 0; i < count; i++) {
            if (table[i] != 0) {
                ((PAR_subsystem*)table[i])->Destroy(1);
            }
        }
        fn_800403C4(lbl_804A807C, table);
    }
    table = 0;
    sub50 = 0;
    count = 0;
    fn_80120F5C(this, a, b);
    void* scene = *(void**)((char*)lbl_8054E090 + 0x10);
    RegisterInstanceVisibility__9K3D_SceneFP19K3D_GraphicInstancePCUsUs(scene, (char*)this + 0x88, 0, 0);
    pt68.ReleaseContent();
    if (a != 0 && this != 0) {
        ((PAR_V_*)this)->Release(1);
    }
}

// ---- 0x800C5788: PAR::~PAR(short flags)
extern "C" PAR* __dt__3PARFv(PAR* self, short flags) {
    if (self != 0) {
        __dt__13K3D_PARticuleFv(&self->pt68, -1);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// ---- 0x800C57E8: PAR::po_Duplicate(OBJ*, unsigned long, MDF*) (unnamed): copies this into a new instance
extern "C" PAR* fn_800C57E8(PAR* self, OBJ* o, unsigned long flags, MDF* mdf) {
    PAR* n = ((PAR_V_*)self)->po_Duplicate(o, mdf);
    fn_8012107C(self, o, n, flags);
    n->f22C = self->f22C;
    n->f23C = self->f23C;
    if (self->count != 0) {
        n->SubSystem_SetNumber(self->count);
        for (unsigned long i = 0; i < self->count; i++) {
            if (self->table[i] != 0) {
                PAR_subsystem* d = n->po_SubSystem_Create(i, ((PAR_subsystem*)self->table[i])->id1B4);
                fn_8029C1D4((char*)self->table[i] + 0x218, (char*)d + 0x218);
                d->LinkParticleModel(((PAR_subsystem*)self->table[i])->model214);
                d->f414 = ((PAR_subsystem*)self->table[i])->f414;
                if ((char*)d + 4 != (char*)self->table[i] + 4) {
                    memcpy((char*)d + 4, (char*)self->table[i] + 4, 0x90);
                }
                d->w1B8 = ((PAR_subsystem*)self->table[i])->w1B8;
            }
        }
    }
    Duplicate__13K3D_PARticuleFP13K3D_PARticule(&self->pt68, &n->pt68);
    self->K3D_LinkElementSubsystem();
    return n;
}

// ---- 0x800C592C: PAR::InitVisualInstance()
void PAR::InitVisualInstance() {
    for (unsigned long i = 0; i < count; i++) {
        if (table[i] != 0) {
            ((PAR_subsystem*)table[i])->InitGeomVisualInstance();
        }
    }
    pt68.InitVisualInstance();
}

// Paired-single copies of the inlined MTH_TrMatrixExtractMatrix44 (the 0x30 row is overwritten by the translation).
inline __attribute__((always_inline)) void PAR_Mat44Copy12(MTH_tt_Matrix44* out, const char* in) {
    register float* d = (float*)out;
    register const char* s = in;
    asm {
        psq_l f0, 0x38(s), 0, 0
        psq_st f0, 0x38(d), 0, 0
        psq_l f5, 0x0(s), 0, 0
        psq_l f4, 0x8(s), 0, 0
        psq_l f3, 0x10(s), 0, 0
        psq_l f2, 0x18(s), 0, 0
        psq_l f1, 0x20(s), 0, 0
        psq_l f0, 0x28(s), 0, 0
        psq_st f5, 0x0(d), 0, 0
        psq_st f4, 0x8(d), 0, 0
        psq_st f3, 0x10(d), 0, 0
        psq_st f2, 0x18(d), 0, 0
        psq_st f1, 0x20(d), 0, 0
        psq_st f0, 0x28(d), 0, 0
    }
}
inline __attribute__((always_inline)) void PAR_Vec3Copy(MTH_tt_Vector3* out, const char* in) {
    register float* d = (float*)out;
    register const char* s = in;
    asm {
        psq_l f7, 0x0(s), 0, 0
        psq_l f6, 0x8(s), 1, 0
        psq_st f7, 0x0(d), 0, 0
        psq_st f6, 0x8(d), 1, 0
    }
}

// ---- 0x800C5990: PAR::ComputeGlobalBV()
// Global box = union over the subsystems with a model of the model box (model+0x28 / +0x34) transformed by the
// subsystem's TrMatrix (subsystem+0x04: 3x3 rows at +0x00/+0x10/+0x20, translation at +0x80). The original also
// extracts the TrMatrix's +0x40 matrix into a local Matrix44 that is never read (kept for the match).
void PAR::ComputeGlobalBV() {
    if (f230 != 0) {
        if (table != 0) {
            MTH_tt_Vector3 corner[8];
            MTH_tt_Vector3 w[8];
            MTH_tt_Matrix44 m;
            MTH_tt_Vector3 lo;
            MTH_tt_Vector3 hi;
            MTH_tt_Vector3 a;
            MTH_tt_Vector3 b;
            void** p;
            void** end;
            memset(box2C, 0, 0x24);
            fn_80017540((MTH_tt_Vector3*)(box2C + 0x0C), 3.402822e38f, 3.402822e38f, 3.402822e38f);
            fn_80017540((MTH_tt_Vector3*)(box2C + 0x18), -3.402822e38f, -3.402822e38f, -3.402822e38f);
            for (p = table, end = p + count; p < end; p++) {
                if (*p == 0 || ((PAR_subsystem*)*p)->model214 == 0) {
                    continue;
                }
                // MTH_TrMatrixExtractMatrix44 of the subsystem TrMatrix (rotation part at +0x40, translation at +0x80)
                PAR_Mat44Copy12(&m, (const char*)*p + 0x44);
                PAR_Vec3Copy((MTH_tt_Vector3*)&m.m[3][0], (const char*)*p + 0x84);
                a = *(MTH_tt_Vector3*)((char*)((PAR_subsystem*)*p)->model214 + 0x28);
                b = *(MTH_tt_Vector3*)((char*)((PAR_subsystem*)*p)->model214 + 0x34);
                fn_80017540(&corner[0], a.x, a.y, a.z);
                fn_80017540(&corner[1], a.x, b.y, a.z);
                fn_80017540(&corner[2], b.x, b.y, a.z);
                fn_80017540(&corner[3], b.x, a.y, a.z);
                fn_80017540(&corner[4], a.x, a.y, b.z);
                fn_80017540(&corner[5], a.x, b.y, b.z);
                fn_80017540(&corner[6], b.x, b.y, b.z);
                fn_80017540(&corner[7], b.x, a.y, b.z);
                fn_80017540(&lo, 3.402822e38f, 3.402822e38f, 3.402822e38f);
                fn_80017540(&hi, -3.402822e38f, -3.402822e38f, -3.402822e38f);
                for (unsigned long i = 0; i < 8; i++) {
                    {
                        // w[i] = rotation(TrMatrix) * corner[i] (MTH_TrMatrixVec3Transform 3x3 part)
                        register float* o = &w[i].x;
                        register const char* mt = (const char*)*p + 0x4;
                        register const float* v = &corner[i].x;
                        asm {
                            psq_l f4, 0(v), 0, 0
                            psq_l f1, 0(mt), 0, 0
                            psq_l f3, 8(v), 1, 0
                            ps_muls0 f0, f1, f4
                            psq_l f1, 0x10(mt), 0, 0
                            ps_madds1 f2, f1, f4, f0
                            psq_l f1, 0x20(mt), 0, 0
                            ps_madds0 f0, f1, f3, f2
                            psq_st f0, 0(o), 0, 0
                            psq_l f2, 0x8(mt), 1, 0
                            psq_l f0, 0x18(mt), 1, 0
                            ps_merge00 f1, f2, f0
                            psq_l f0, 0x28(mt), 1, 0
                            ps_mul f2, f4, f1
                            ps_mul f1, f3, f0
                            ps_sum0 f0, f2, f0, f2
                            ps_add f0, f1, f0
                            psq_st f0, 8(o), 1, 0
                        }
                        // w[i] += translation (TrMatrix +0x80)
                        asm {
                            psq_l f1, 0(o), 0, 0
                            psq_l f0, 0x80(mt), 0, 0
                            ps_add f0, f1, f0
                            psq_st f0, 0(o), 0, 0
                            psq_l f1, 8(o), 1, 0
                            psq_l f0, 0x88(mt), 1, 0
                            ps_add f0, f1, f0
                            psq_st f0, 8(o), 1, 0
                        }
                    }
                    MTH_Vec3Min__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&lo, &lo, &w[i]);
                    MTH_Vec3Max__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&hi, &hi, &w[i]);
                }
                MTH_Vec3Min__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)(box2C + 0x0C), (MTH_tt_Vector3*)(box2C + 0x0C), &lo);
                MTH_Vec3Max__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)(box2C + 0x18), (MTH_tt_Vector3*)(box2C + 0x18), &hi);
            }
        } else {
            MTH_SetDefaultBox((MTH_tt_Box*)box2C);
        }
        f230 = 0;
    }
}

// ---- 0x800C5C70: PAR::SubSystem_SetNumber(unsigned long)
void PAR::SubSystem_SetNumber(unsigned long n) {
    if (count == n) {
        return;
    }
    if (n > count) {
        table = (void**)fn_800404E8(lbl_804A807C, table, n * 4);
        while (count < n) {
            table[count++] = 0;
        }
    } else {
        while (count > n) {
            count--;
            PAR_subsystem* p = (PAR_subsystem*)table[count];
            if (p != 0) {
                p->Destroy(1);
                table[count] = 0;
            }
        }
        if (count == 0) {
            fn_800403C4(lbl_804A807C, table);
            table = 0;
        }
    }
}

// ---- 0x800C5D64: PAR::po_SubSystem_GetByID(unsigned char)
PAR_subsystem* PAR::po_SubSystem_GetByID(unsigned char id) {
    for (unsigned long i = 0; i < count; i++) {
        PAR_subsystem* s = (PAR_subsystem*)table[i];
        if (s != 0 && id == s->id1B4) {
            return s;
        }
    }
    return 0;
}

// ---- 0x800C5DB0: PAR::K3D_LinkElementSubsystem()
void PAR::K3D_LinkElementSubsystem() {
    unsigned long n = count;
    pt68.SetNumberSubSystemElement(n);
    for (unsigned long i = 0; i < n; i++) {
        PAR_subsystem* s = (PAR_subsystem*)table[i];
        if (s != 0 && s->model214 != 0) {
            ((void**)(*(void***)((char*)this + 0x224)))[i] = (char*)s + 0x218;
        } else {
            ((void**)(*(void***)((char*)this + 0x224)))[i] = 0;
        }
    }
}

// ---- 0x800C5E38: PAR::po_SubSystem_Create(unsigned long, unsigned char)
// id 0xFF = pick the lowest free id (1..0xFE) among the existing subsystems. The (redundant looking) masked copy of
// the parameter into `v` on both paths is what gives the target's `clrlwi r29,r5,24` + beq/b block layout.
PAR_subsystem* PAR::po_SubSystem_Create(unsigned long idx, unsigned char id) {
    unsigned char v;
    v = id & 0xff;
    if (v != 0xff) {
        v = id & 0xff;
    } else {
        char used[0x100];
        memset(used, 0, 0x100);
        for (unsigned long i = 0; i < count; i++) {
            if (table[i] != 0) {
                used[((PAR_subsystem*)table[i])->id1B4] = 1;
            }
        }
        for (v = 1; v < 0xff; v++) {
            if (used[v] == 0) {
                break;
            }
        }
    }
    PAR_subsystem* s = (PAR_subsystem*)fn_80076B78(0x418);
    if (s != 0) {
        s = (PAR_subsystem*)__ct__13PAR_subsystemFP3PAR(s, this);
    }
    table[idx] = s;
    ((PAR_subsystem*)table[idx])->id1B4 = v;
    ((PAR_V_*)this)->v64();
    FullUpdateGraphicInstances__3MDFFv(this);
    return (PAR_subsystem*)table[idx];
}

// ---- 0x800C5F4C: PAR::CleanIfOld(unsigned long)
void PAR::CleanIfOld(unsigned long a) {
    PAR_subsystem* s;
    unsigned long i;
    for (i = 0; i < count; i++) {
        s = (PAR_subsystem*)table[i];
        if (s == 0 || s->model214 == 0) {
            continue;
        }
        if (*(PAR_V_**)((char*)s->model214 + 0x14) != 0) {
            (*(PAR_V_**)((char*)s->model214 + 0x14))->CleanIfOld(a);        // K3D_visual
        }
        if (*(PAR_V_**)((char*)s->model214 + 0x1B0) != 0) {
            (*(PAR_V_**)((char*)s->model214 + 0x1B0))->CleanIfOld(a);
        }
    }
}

// ---- 0x800C5FF8: unnamed (R4: K3D_visual::CleanIfOld), returns 0
extern "C" long fn_800C5FF8() {
    return 0;
}

// ---- 0x800C6000: PAR::b_GetAABox(MTH_tt_Box*, unsigned long)
long PAR::b_GetAABox(MTH_tt_Box* out, unsigned long flags) {
    char box[0x30];
    __ct__8BV_OOBoxFv(box);
    f230 = 1;
    ComputeGlobalBV();
    Build__8BV_OOBoxFRC10MTH_tt_Box(box, (const MTH_tt_Box*)box2C);
    OBJ* o = (OBJ*)owner;
    if (*(unsigned long*)((char*)o + 0x18) & 0x08000000) {
        fn_801109FC(o, 1, 1);
    }
    ToAABox__8BV_OOBoxCFRC15MTH_tt_TrMatrixR10MTH_tt_Box(box, *(const MTH_tt_TrMatrix**)o, out);
    __dt__8BV_OOBoxFv(box, -1);
    return 1;
}

// ---- 0x800C6094: PAR::po_GetMaterial(unsigned long)
K3D_material* PAR::po_GetMaterial(unsigned long id) {
    if (id < count) {
        PAR_subsystem* s = (PAR_subsystem*)table[id];
        if (s != 0) {
            if (s->model214 != 0) {
                return *(K3D_material**)s->model214;
            }
            return 0;
        }
    }
    return 0;
}

// ---- 0x800C60D8: unnamed (R4: PAR::u32_GetAbleFlags()), returns 0xB0
extern "C" unsigned long fn_800C60D8() {
    return 0xb0;
}

// ---- 0x800C60E0: PAR_subsystem::pu32_LoadFromBuffer(unsigned long*)
unsigned long* PAR_subsystem::pu32_LoadFromBuffer(unsigned long* buf) {
    char* cur = (char*)buf;
    unsigned long n = fn_8002CCDC(&cur, 2, 0, 0);
    w1B8 = fn_8002CCDC(&cur, 2, 0, 0);
    if (n >= 2) {
        id1B4 = fn_8002C964(&cur, 2, 0);
    }
    if (n >= 1) {
        fn_8002D1D0((char*)this + 4, &cur, 2, 0);
    }
    if (n < 3) {
        *((unsigned char*)p1BC + 0x155) = fn_8002C964(&cur, 2, 0);
        *((unsigned char*)p1BC + 0x156) = fn_8002C964(&cur, 2, 0);
        *(unsigned long*)((char*)p1BC + 0x9c) = fn_8002CCDC(&cur, 2, 0, 0);
    }
    f414 = fn_8002CCDC(&cur, 2, 0, 0);
    long flag = fn_8002CCDC(&cur, 2, 0, 0);
    if (flag != 0) {
        fn_800312A4(flag, (void**)&model214, p_Callback_LoadParticleModel__17K3D_PArticleModelFP10LOA_tt_Ref, 0, 0);
    }
    return (unsigned long*)cur;
}

// ---- 0x800C6218: PAR_subsystem::AfterLoading(PAR*)
void PAR_subsystem::AfterLoading(PAR* p) {
    p1BC = p;
    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (unsigned long*)&f414, 0, 0);
    if (model214 != 0) {
        AfterLoading__17K3D_PArticleModelFP5BIG_S(model214, lbl_8054DD80);
        if (*(void**)((char*)model214 + 0x1B0) != 0) {
            void* o = *(void**)((char*)model214 + 0x1B0);
            ((PAR_V_*)o)->Use(f3F8, 1);
        }
        LinkParticleModel(model214);
    }
}

extern "C" void fn_8002CE84(void* dst, char** cur, long kind, long flags);
extern "C" void fn_8002DA90(void* dst, char** cur, unsigned long n, long kind, long flags);
extern "C" unsigned short fn_8002CC1C(char** cur, long kind, long flags);
extern "C" unsigned long fn_80026B40(unsigned long v);
extern "C" char* fn_8003101C(void* universe, LOA_tt_Ref* ref, unsigned long* size, long a, long b, long c);
extern "C" long fn_801216E8(void* p, char* cur, unsigned long size);
extern "C" void fn_801217E8(void* p, unsigned long size);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" void SetNumPhase__17K3D_PArticleModelFUlUl(void* m, unsigned long n, unsigned long z);
extern "C" void patch_ConvertOldSpawnShapeType__17K3D_PArticleModelFUcP13PAR_SHAPETYPEP15PAR_ORIENTSHAPE(unsigned char t, void* a, void* b);
extern "C" void patch_ConvertOldOrientationType__17K3D_PArticleModelFUcP14PAR_ORIENTTYPEP8PAR_TYPE(unsigned char t, void* a, void* b);
extern "C" void* __ct__17K3D_PArticleModelFv(void* self);
extern "C" char* MTH_pu8_LoadBoxFromBuffer__FP10MTH_tt_BoxPUc(void* b, char* cur);
extern "C" char* MTH_pu8_LoadSphereFromBuffer__FP13MTH_tt_SpherePUc(void* b, char* cur);
extern "C" char* MTH_pu8_LoadCylinderFromBuffer__FP15MTH_tt_CylinderPUc(void* b, char* cur);
extern "C" void MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref(LOA_tt_Ref* r);
extern "C" void p_Callback_LoadVisual__10K3D_visualFP10LOA_tt_Ref(LOA_tt_Ref* r);
extern "C" void p_Callback_LoadMaterial__12K3D_materialFP10LOA_tt_Ref(LOA_tt_Ref* r);
extern void* lbl_8054E178;
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

// ---- 0x800C62A4: unnamed, empty (R4: K3D_visual::UseIt(K3D_VisualInstance*, unsigned long))
extern "C" void fn_800C62A4(void* a, unsigned long b) {
}

// ---- 0x800C62A8: ZapSCRTrigger(void*): skips one SCR trigger record of the stream and returns the new cursor
void* ZapSCRTrigger(void* p) {
    char* cur = (char*)p;
    unsigned long n = 0;
    char buf[0x40];
    fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002D81C(buf, &cur, 0x40, 2, 0);
    fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002CCDC(&cur, 2, 0, 0);
    unsigned long magic = fn_8002CD98(&cur, 2, 0);
    if (magic + 0x3F220000UL == 0xC0DEUL) {
        n = fn_8002CD98(&cur, 2, 0);
        fn_8002CD98(&cur, 2, 0);
    }
    fn_8002CD98(&cur, 2, 0);
    fn_8002CD98(&cur, 2, 0);
    fn_8002CD98(&cur, 2, 0);
    fn_8002CD98(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002CCDC(&cur, 2, 0, 0);
    if (n != 0) {
        fn_8002CCDC(&cur, 2, 0, 0);
        fn_8002CCDC(&cur, 2, 0, 0);
        fn_8002CCDC(&cur, 2, 0, 0);
        fn_8002CCDC(&cur, 2, 0, 0);
        fn_8002CCDC(&cur, 2, 0, 0);
    }
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    return cur;
}

// ---- 0x800C65BC: PAR::p_Callback_LoadPAR(LOA_tt_Ref*) (static loader callback)
// Version (+0x8 u16) selects the record layout: < 0x2A refused, 0x2A-0x32 old per-model layout, >= 0x33 subsystem list.
struct LOA_ref_ { char pad0[4]; unsigned long size; void* obj; };

// K3D_PArticleModel phase record (stride 0xE4, table at model+0x24C, count model+0x248).
struct PAR_Phase_ {
    unsigned short u00;                 // +0x00
    unsigned short u02;                 // +0x02
    float f04;                          // +0x04
    float f08;                          // +0x08
    unsigned long c0C[8];               // +0x0C (fn_80026B40 of a stream value)
    unsigned long c2C[8];               // +0x2C
    float f4C;                          // +0x4C
    float f50;                          // +0x50
    char p54[4];
    float f58;                          // +0x58
    float f5C;                          // +0x5C
    char p60[4];
    void* curve64;                      // +0x64 (MTH curves loaded by reference)
    void* curve68;
    void* curve6C;
    void* curve70;
    void* curve74;
    void* curve78[17];                  // +0x78..+0xB8
    unsigned short sBC[8];              // +0xBC..+0xCA
    char pCC[2];
    unsigned short sCE;                 // +0xCE
    unsigned short sD0;                 // +0xD0
    char pD2[2];
    void* curveD4[4];                   // +0xD4
};

// K3D_PArticleModel (size 0x4D4), only the fields the old-format loader writes.
struct PAR_Model_ {
    char p000[0x14];
    void* vis14;                        // +0x14 K3D_visual (loaded by reference)
    char p018[4];
    char box1C[0x24];                   // +0x1C MTH_tt_Box
    unsigned char b40;                  // +0x40 old spawn shape type
    char p041[3];
    unsigned long n44;                  // +0x44 PAR_ORIENTSHAPE
    long shape48;                       // +0x48 PAR_SHAPETYPE
    char p04C[4];
    unsigned long n50;                  // +0x50
    unsigned long n54;                  // +0x54 PAR_TYPE
    unsigned long n58;                  // +0x58 PAR_ORIENTTYPE
    char p05C[4];
    float f60;                          // +0x60
    float f64;                          // +0x64
    unsigned long n68;                  // +0x68
    unsigned long n6C;                  // +0x6C
    unsigned long a70[4];               // +0x70
    unsigned long a80[4];               // +0x80
    unsigned char b90[4];               // +0x90
    char p094[8];
    float shp9C[9];                     // +0x9C spawn shape (box / sphere / cylinder)
    float shpC0[9];                     // +0xC0 scaled copy
    char p0E4[0x10];
    float fF4[8];                       // +0xF4..+0x110
    char p114[0x10];
    float f124;                         // +0x124
    float f128;                         // +0x128
    MTH_tt_Vector3 v12C;                // +0x12C
    MTH_tt_Vector3 v138;                // +0x138
    unsigned long n144;                 // +0x144
    char p148[4];
    unsigned long n14C;                 // +0x14C
    float f150;                         // +0x150
    unsigned short s154;                // +0x154
    char p156[2];
    unsigned long n158;                 // +0x158
    float f15C;                         // +0x15C
    float f160;                         // +0x160
    float f164;                         // +0x164
    char p168[0xC];
    unsigned long n174;                 // +0x174
    char p178[0x30];
    float f1A8;                         // +0x1A8
    float f1AC;                         // +0x1AC
    void* vis1B0;                       // +0x1B0 K3D_visual
    unsigned long n1B4;                 // +0x1B4
    float f1B8;                         // +0x1B8
    float f1BC;                         // +0x1BC
    float f1C0;                         // +0x1C0
    float f1C4;                         // +0x1C4
    char p1C8[4];
    void* curve1CC[12];                 // +0x1CC..+0x1F8
    char p1FC[0x40];
    float f23C;                         // +0x23C
    unsigned long n240;                 // +0x240
    unsigned long n244;                 // +0x244
    unsigned long nPhase;               // +0x248
    PAR_Phase_* phases;                 // +0x24C
    char p250[0x14];
    unsigned long n264;                 // +0x264
    float f268;                         // +0x268
    float f26C;                         // +0x26C
    float f270;                         // +0x270
    char p274[0x3C];
    struct { unsigned long id; float v[16]; } emit[8];   // +0x2B0, stride 0x44
    char p4D0[4];
};

#define PAR_MDL ((PAR_Model_*)sub->model214)
#define PAR_PH (PAR_MDL->phases[k])
#define PAR_CURVE(slot) \
    if ((v = fn_8002CCDC(&cur, 2, 0, 0)) != 0) { \
        fn_800312A4(v, &(slot), MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0); \
    }

inline __attribute__((always_inline)) PAR_subsystem* PAR_SubNew(PAR* owner) {
    PAR_subsystem* n = (PAR_subsystem*)fn_80076B78(0x418);
    if (n != 0) {
        n = (PAR_subsystem*)__ct__13PAR_subsystemFP3PAR(n, owner);
    }
    return n;
}

inline __attribute__((always_inline)) PAR* PAR_New() {
    PAR* n = (PAR*)fn_80076B78(0x244);
    if (n != 0) {
        n = (PAR*)__ct__3PARFv(n);
    }
    return n;
}

void* PAR::p_Callback_LoadPAR(LOA_tt_Ref* ref_) {
    LOA_ref_* ref = (LOA_ref_*)ref_;
    char* cur;
    unsigned long sz;
    PAR* p;
    PAR_subsystem* sub;
    unsigned long v;
    unsigned long i;
    unsigned long k;
    unsigned long j;
    unsigned long n;
    float scale;

    cur = fn_8003101C(lbl_8054DD80, ref_, &sz, 0, 0, -1);
    if (cur == 0) {
        return 0;
    }
    p = PAR_New();
    p->owner = ref->obj;
    p->InitVisualInstance();
    cur = (char*)fn_801216E8(p, cur, ref->size);
    if (cur == 0) {
        if (p != 0) {
            ((PAR_V_*)p)->Release(1);      // vtable slot +0x8: deleting destructor
        }
        return 0;
    }
    if (p->ver08 < 0x2A) {
        fn_801217E8(p, ref->size);
        fn_8006D598("[PAR]WAR5100: Can't load PAR $k%x. Version is too old\n");
        return p;
    }
    if (p->ver08 >= 0x33) {
        // subsystem list (new format)
        p->SubSystem_SetNumber(fn_8002CCDC(&cur, 2, 0, 0));
        if (p->count != 0) {
            for (i = 0; i < p->count; i++) {
                if (fn_8002CCDC(&cur, 2, 0, 0) == 0) {
                    p->table[i] = 0;
                } else {
                    p->table[i] = PAR_SubNew(p);
                    cur = (char*)((PAR_subsystem*)p->table[i])->pu32_LoadFromBuffer((unsigned long*)cur);
                }
            }
        }
        if (p->ver08 >= 0x34) {
            *((unsigned char*)p + 0x155) = fn_8002C964(&cur, 2, 0);
            *((unsigned long*)((char*)p + 0x9C)) = fn_8002CCDC(&cur, 2, 0, 0);
        }
        if (p->ver08 >= 0x35) {
            p->i58 = fn_8002CCDC(&cur, 2, 0, 0);
            p->f54 = fn_8002CE54(&cur, 2, 0);
        }
        if (p->ver08 >= 0x36) {
            p->f22C = fn_8002CCDC(&cur, 2, 0, 0);
        } else {
            p->f22C = 0;
        }
        if (p->ver08 >= 0x37) {
            p->f23C = fn_8002CCDC(&cur, 2, 0, 0);
        } else {
            p->f23C = 0;
        }
        if (p->ver08 >= 0x38) {
            if (*((unsigned char*)lbl_8054E178 + 0xd24) > 1) {
                *((unsigned char*)p + 0x15A) = 1;
            } else {
                *((unsigned char*)p + 0x15A) = 0;
            }
        } else {
            *((unsigned char*)p + 0x15A) = 1;
        }
        fn_801217E8(p, ref->size);
        return p;
    }

    // ---- old format (ver 0x2A..0x32): one subsystem
    p->f22C = 0;
    p->f23C = 0;
    p->SubSystem_SetNumber(1);
    p->table[0] = PAR_SubNew(p);
    sub = (PAR_subsystem*)p->table[0];
    if (p->ver08 >= 0x32) {
        *((unsigned char*)p + 0x155) = fn_8002C964(&cur, 2, 0);
        *((unsigned char*)p + 0x156) = fn_8002C964(&cur, 2, 0);
        *((unsigned long*)((char*)p + 0x9C)) = fn_8002CCDC(&cur, 2, 0, 0);
        sub->f414 = fn_8002CCDC(&cur, 2, 0, 0);
        if ((v = fn_8002CCDC(&cur, 2, 0, 0)) != 0) {
            fn_800312A4(v, (void*)&sub->model214, p_Callback_LoadParticleModel__17K3D_PArticleModelFP10LOA_tt_Ref, 0, 0);
        }
        fn_801217E8(p, ref->size);
        return p;
    }

    {
        PAR_Model_* m = (PAR_Model_*)fn_80076B78(0x4d4);
        if (m != 0) {
            m = (PAR_Model_*)__ct__17K3D_PArticleModelFv(m);
        }
        sub->model214 = (K3D_PArticleModel*)m;
    }
    fn_8002CCDC(&cur, 2, 0, 0);
    if ((v = fn_8002CCDC(&cur, 2, 0, 0)) != 0) {
        fn_800312A4(v, PAR_MDL, p_Callback_LoadMaterial__12K3D_materialFP10LOA_tt_Ref, 0, 0);
    }
    PAR_MDL->n240 = fn_8002CCDC(&cur, 2, 0, 0);
    PAR_MDL->n244 = fn_8002CCDC(&cur, 2, 0, 0);
    PAR_MDL->fF4[0] = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->fF4[1] = PAR_MDL->fF4[0];
    PAR_MDL->fF4[2] = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->fF4[3] = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->fF4[4] = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->fF4[5] = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->fF4[6] = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->fF4[7] = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->f124 = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->f128 = fn_8002CE54(&cur, 2, 0);
    scale = fn_8002CE54(&cur, 2, 0);
    fn_8002CE84(&PAR_MDL->v12C, &cur, 2, 0);
    fn_8002CE84(&PAR_MDL->v138, &cur, 2, 0);
    PAR_MDL->b40 = fn_8002C964(&cur, 2, 0);
    patch_ConvertOldSpawnShapeType__17K3D_PArticleModelFUcP13PAR_SHAPETYPEP15PAR_ORIENTSHAPE(PAR_MDL->b40, &PAR_MDL->shape48, &PAR_MDL->n44);
    PAR_MDL->n50 = fn_8002C964(&cur, 2, 0);
    *((unsigned char*)p + 0x155) = fn_8002C964(&cur, 2, 0);
    PAR_MDL->n58 = fn_8002C964(&cur, 2, 0);
    patch_ConvertOldOrientationType__17K3D_PArticleModelFUcP14PAR_ORIENTTYPEP8PAR_TYPE((unsigned char)PAR_MDL->n58, &PAR_MDL->n58, &PAR_MDL->n54);
    PAR_MDL->f23C = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->n144 = fn_8002CCDC(&cur, 2, 0, 0);
    if ((v = fn_8002CCDC(&cur, 2, 0, 0)) != 0) {
        fn_800312A4(v, &PAR_MDL->vis14, p_Callback_LoadVisual__10K3D_visualFP10LOA_tt_Ref, 0, 0);
    }
    PAR_MDL->n264 = fn_8002CCDC(&cur, 2, 0, 0);
    PAR_MDL->f268 = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->f26C = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->n14C = fn_8002CCDC(&cur, 2, 0, 0);
    PAR_MDL->f150 = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->n174 = fn_8002CC1C(&cur, 2, 0);
    PAR_MDL->s154 = fn_8002CC1C(&cur, 2, 0);
    if (p->ver08 >= 0x2E) {
        PAR_MDL->n158 = fn_8002CCDC(&cur, 2, 0, 0);
    }
    PAR_MDL->f1A8 = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->f1AC = fn_8002CE54(&cur, 2, 0);
    if ((v = fn_8002CCDC(&cur, 2, 0, 0)) != 0) {
        fn_800312A4(v, &PAR_MDL->vis1B0, p_Callback_LoadVisual__10K3D_visualFP10LOA_tt_Ref, 0, 0);
    }
    PAR_MDL->n1B4 = fn_8002CCDC(&cur, 2, 0, 0);
    PAR_MDL->f60 = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->n68 = fn_8002CCDC(&cur, 2, 0, 0);
    PAR_MDL->f64 = PAR_MDL->n68;
    if (PAR_MDL->n244 != 0) {
        PAR_MDL->f64 = PAR_MDL->f64 / PAR_MDL->n244;
    }
    PAR_MDL->f15C = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->f160 = fn_8002CE54(&cur, 2, 0);
    PAR_MDL->f164 = fn_8002CE54(&cur, 2, 0);
    *((unsigned char*)p + 0x156) = fn_8002C964(&cur, 2, 0);
    if (p->ver08 >= 0x2D) {
        *((unsigned long*)((char*)p + 0x9C)) = fn_8002CCDC(&cur, 2, 0, 0);
    }
    PAR_MDL->f1B8 = fn_8002CE54(&cur, 2, 0);
    if (p->ver08 > 0x2B) {
        PAR_MDL->f1BC = fn_8002CE54(&cur, 2, 0);
        PAR_MDL->f1C0 = fn_8002CE54(&cur, 2, 0);
        PAR_MDL->f1C4 = 0.0f;
    }
    PAR_CURVE(PAR_MDL->curve1CC[6]);       // +0x1E4
    PAR_CURVE(PAR_MDL->curve1CC[7]);       // +0x1E8
    PAR_CURVE(PAR_MDL->curve1CC[8]);       // +0x1EC
    PAR_CURVE(PAR_MDL->curve1CC[0]);       // +0x1CC
    PAR_CURVE(PAR_MDL->curve1CC[1]);       // +0x1D0
    PAR_CURVE(PAR_MDL->curve1CC[5]);       // +0x1E0
    PAR_CURVE(PAR_MDL->curve1CC[3]);       // +0x1D8
    PAR_CURVE(PAR_MDL->curve1CC[4]);       // +0x1DC
    PAR_CURVE(PAR_MDL->curve1CC[2]);       // +0x1D4
    PAR_CURVE(PAR_MDL->curve1CC[9]);       // +0x1F0
    PAR_CURVE(PAR_MDL->curve1CC[10]);      // +0x1F4
    PAR_CURVE(PAR_MDL->curve1CC[11]);      // +0x1F8
    for (k = 0; k < 4; k++) {
        PAR_MDL->a70[k] = fn_8002CCDC(&cur, 2, 0, 0);
    }
    PAR_MDL->n6C = fn_8002CCDC(&cur, 2, 0, 0);
    for (j = 0; j < 4; j++) {
        PAR_MDL->a80[j] = fn_8002CCDC(&cur, 2, 0, 0);
        *(unsigned char*)((char*)sub->model214 + j + 0x90) = 0;    // PAR_MDL->b90[j] (byte address form matches)
    }
    PAR_MDL->f270 = fn_8002CE54(&cur, 2, 0);
    switch (PAR_MDL->shape48) {
    case 0:
        fn_8002CE84(PAR_MDL->shp9C, &cur, 2, 0);
        break;
    case 1:
        cur = MTH_pu8_LoadBoxFromBuffer__FP10MTH_tt_BoxPUc(PAR_MDL->shp9C, cur);
        memcpy(PAR_MDL->shpC0, PAR_MDL->shp9C, 0x24);
        PAR_MDL->shpC0[3] = PAR_MDL->shp9C[3] * scale;
        PAR_MDL->shpC0[4] = PAR_MDL->shp9C[4] * scale;
        PAR_MDL->shpC0[5] = PAR_MDL->shp9C[5] * scale;
        PAR_MDL->shpC0[6] = PAR_MDL->shp9C[6] * scale;
        PAR_MDL->shpC0[7] = PAR_MDL->shp9C[7] * scale;
        PAR_MDL->shpC0[8] = PAR_MDL->shp9C[8] * scale;
        break;
    case 2:
    case 3:
    case 4:
        cur = MTH_pu8_LoadSphereFromBuffer__FP13MTH_tt_SpherePUc(PAR_MDL->shp9C, cur);
        memcpy(PAR_MDL->shpC0, PAR_MDL->shp9C, 0x10);
        PAR_MDL->shpC0[3] = scale;
        break;
    case 5:
        cur = MTH_pu8_LoadCylinderFromBuffer__FP15MTH_tt_CylinderPUc(PAR_MDL->shp9C, cur);
        memcpy(PAR_MDL->shpC0, PAR_MDL->shp9C, 0x14);
        PAR_MDL->shpC0[3] = scale;
        break;
    }
    for (k = 0; k < 8; k++) {
        PAR_MDL->emit[k].id = fn_8002CCDC(&cur, 2, 0, 0);
        fn_8002DA90(PAR_MDL->emit[k].v, &cur, 0x10, 2, 0);
    }
    PAR_MDL->nPhase = fn_8002CCDC(&cur, 2, 0, 0);
    if (PAR_MDL->nPhase != 0) {
        SetNumPhase__17K3D_PArticleModelFUlUl(PAR_MDL, PAR_MDL->nPhase, 0);
    }
    for (k = 0; k < PAR_MDL->nPhase; k++) {
        cur = (char*)ZapSCRTrigger(cur);
        PAR_PH.u00 = fn_8002CC1C(&cur, 2, 0);
        PAR_PH.u02 = fn_8002CC1C(&cur, 2, 0);
        PAR_PH.f04 = fn_8002CE54(&cur, 2, 0);
        PAR_PH.f08 = fn_8002CE54(&cur, 2, 0);
        PAR_PH.curve70 = 0;
        PAR_PH.curve74 = 0;
        for (n = 0; n < 8; n++) {
            PAR_PH.c0C[n] = fn_80026B40(fn_8002CCDC(&cur, 2, 0, 0));
            PAR_PH.c2C[n] = fn_80026B40(fn_8002CCDC(&cur, 2, 0, 0));
        }
        PAR_CURVE(PAR_PH.curve70);
        PAR_CURVE(PAR_PH.curve74);
        PAR_PH.f4C = fn_8002CE54(&cur, 2, 0);
        PAR_PH.f50 = fn_8002CE54(&cur, 2, 0);
        PAR_PH.f58 = fn_8002CE54(&cur, 2, 0);
        PAR_PH.f5C = fn_8002CE54(&cur, 2, 0);
        PAR_PH.curve64 = 0;
        PAR_PH.curve6C = 0;
        PAR_PH.curve68 = 0;
        PAR_PH.curve78[0] = 0;
        PAR_PH.curve78[1] = 0;
        PAR_PH.curve78[2] = 0;
        PAR_PH.curve78[3] = 0;
        PAR_PH.curve78[4] = 0;
        PAR_PH.curve78[5] = 0;
        PAR_PH.curve78[6] = 0;
        PAR_PH.curve78[7] = 0;
        PAR_PH.curve78[8] = 0;
        PAR_PH.curve78[9] = 0;
        PAR_PH.curve78[10] = 0;
        PAR_PH.curve78[11] = 0;
        PAR_PH.curve78[12] = 0;
        PAR_PH.curve78[13] = 0;
        PAR_PH.curve78[14] = 0;
        PAR_PH.curve78[15] = 0;
        PAR_PH.curve78[16] = 0;
        for (n = 0; n < 4; n++) {
            PAR_PH.curveD4[n] = 0;
        }
        PAR_CURVE(PAR_PH.curve64);
        PAR_CURVE(PAR_PH.curve6C);
        PAR_CURVE(PAR_PH.curve68);
        PAR_CURVE(PAR_PH.curve78[0]);       // +0x78
        PAR_CURVE(PAR_PH.curve78[1]);       // +0x7C
        PAR_CURVE(PAR_PH.curve78[3]);       // +0x84
        PAR_CURVE(PAR_PH.curve78[4]);       // +0x88
        PAR_CURVE(PAR_PH.curve78[5]);       // +0x8C
        PAR_CURVE(PAR_PH.curve78[6]);       // +0x90
        PAR_CURVE(PAR_PH.curve78[7]);       // +0x94
        PAR_CURVE(PAR_PH.curve78[8]);       // +0x98
        PAR_CURVE(PAR_PH.curve78[9]);       // +0x9C
        PAR_CURVE(PAR_PH.curve78[10]);      // +0xA0
        PAR_CURVE(PAR_PH.curve78[11]);      // +0xA4
        PAR_CURVE(PAR_PH.curve78[12]);      // +0xA8
        PAR_CURVE(PAR_PH.curve78[13]);      // +0xAC
        PAR_CURVE(PAR_PH.curve78[14]);      // +0xB0
        PAR_CURVE(PAR_PH.curve78[15]);      // +0xB4
        PAR_CURVE(PAR_PH.curve78[16]);      // +0xB8
        for (n = 0; n < 4; n++) {
            PAR_CURVE(PAR_PH.curveD4[n]);
        }
        if (p->ver08 > 0x2A) {
            PAR_PH.sBC[0] = fn_8002CC1C(&cur, 2, 0);
            PAR_PH.sBC[1] = fn_8002CC1C(&cur, 2, 0);
            PAR_PH.sBC[2] = fn_8002CC1C(&cur, 2, 0);
            PAR_PH.sBC[3] = fn_8002CC1C(&cur, 2, 0);
            PAR_PH.sBC[4] = fn_8002CC1C(&cur, 2, 0);
            PAR_PH.sBC[5] = fn_8002CC1C(&cur, 2, 0);
            PAR_PH.sBC[6] = fn_8002CC1C(&cur, 2, 0);
            PAR_PH.sBC[7] = fn_8002CC1C(&cur, 2, 0);
        } else {
            PAR_PH.sBC[0] = 0;
            PAR_PH.sBC[7] = 0;
            PAR_PH.sBC[1] = 1;
            PAR_PH.sBC[2] = 1;
            PAR_PH.sBC[3] = 0;
            PAR_PH.sBC[4] = 0;
            PAR_PH.sBC[5] = 0;
            PAR_PH.sBC[6] = 0;
        }
        PAR_PH.sCE = fn_8002CC1C(&cur, 2, 0);
        PAR_PH.sD0 = fn_8002CC1C(&cur, 2, 0);
    }
    cur = MTH_pu8_LoadBoxFromBuffer__FP10MTH_tt_BoxPUc(PAR_MDL->box1C, cur);
    sub->f414 = fn_8002CCDC(&cur, 2, 0, 0);
    fn_801217E8(p, ref->size);
    return p;
}

#undef PAR_CURVE
#undef PAR_PH
#undef PAR_MDL

// ---- 0x800C7E98: PAR::Load(OBJ*, unsigned long, void**)
long PAR::Load(OBJ* obj, unsigned long ul, void** pp) {
    fn_800312A4(ul, pp, (void (*)(LOA_tt_Ref*))p_Callback_LoadPAR, obj, 0);
    return 1;
}
