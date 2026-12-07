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

// Virtual slot access: vptr + off (off is the byte offset used by the original `lwz r12,off(r12)`).
static inline void* PAR_VSlot(void* obj, unsigned long off) { return ((void**)(*(void**)obj))[off / 4]; }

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

// NONMATCHING: 96.6% register allocation and instruction order differ; logic verified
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
        ((void (*)(void*, long))PAR_VSlot(this, 0x8))(this, 1);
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

// NONMATCHING: 99.9% vtable load uses r7 instead of r12 (lwz r7,0(r3) / lwz r12,0x6c(r7)); logic verified
// ---- 0x800C57E8: PAR::po_Duplicate(OBJ*, unsigned long, MDF*) (unnamed): copies this into a new instance
extern "C" PAR* fn_800C57E8(PAR* self, OBJ* o, unsigned long flags, MDF* mdf) {
    PAR* n = (PAR*)((PAR* (*)(void*, OBJ*, MDF*))PAR_VSlot(self, 0x6C))(self, o, mdf);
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

// NONMATCHING: 0% (positional score) frame layout and paired-single corner transform (ps_muls0/ps_madds chain, dead element-matrix copy at r1+0x38) not reproduced; table-based logic verified against the asm
// ---- 0x800C5990: PAR::ComputeGlobalBV()
// Global box = union over the element subsystems with a model: the 8 corners of the model box (vectors model+0x28
// and model+0x34) are mapped by the element's basis rows (element+0x4 / +0x14 / +0x24, 3x3 part only, as in the asm).
void PAR::ComputeGlobalBV() {
    if (f230 == 0) {
        return;
    }
    if (table != 0) {
        memset(box2C, 0, 0x24);
        MTH_tt_Vector3* bmin = (MTH_tt_Vector3*)(box2C + 0x0C);
        MTH_tt_Vector3* bmax = (MTH_tt_Vector3*)(box2C + 0x18);
        fn_80017540(bmin, 340282346638528859811704183484516925440.0f, 340282346638528859811704183484516925440.0f, 340282346638528859811704183484516925440.0f);
        fn_80017540(bmax, -340282346638528859811704183484516925440.0f, -340282346638528859811704183484516925440.0f, -340282346638528859811704183484516925440.0f);
        MTH_tt_Vector3 b;
        MTH_tt_Vector3 a;
        MTH_tt_Vector3 hi;
        MTH_tt_Vector3 lo;
        MTH_tt_Vector3 w[8];
        MTH_tt_Vector3 corner[8];
        for (void** p = table; p < table + count; p++) {
            PAR_subsystem* s = (PAR_subsystem*)*p;
            if (s == 0 || s->model214 == 0) {
                continue;
            }
            a = *(MTH_tt_Vector3*)((char*)s->model214 + 0x28);
            b = *(MTH_tt_Vector3*)((char*)s->model214 + 0x34);
            fn_80017540(&corner[0], a.x, a.y, a.z);
            fn_80017540(&corner[1], a.x, b.y, a.z);
            fn_80017540(&corner[2], b.x, b.y, a.z);
            fn_80017540(&corner[3], b.x, a.y, a.z);
            fn_80017540(&corner[4], a.x, a.y, b.z);
            fn_80017540(&corner[5], a.x, b.y, b.z);
            fn_80017540(&corner[6], b.x, b.y, b.z);
            fn_80017540(&corner[7], b.x, a.y, b.z);
            fn_80017540(&lo, 340282346638528859811704183484516925440.0f, 340282346638528859811704183484516925440.0f, 340282346638528859811704183484516925440.0f);
            fn_80017540(&hi, -340282346638528859811704183484516925440.0f, -340282346638528859811704183484516925440.0f, -340282346638528859811704183484516925440.0f);
            char* e = (char*)s;
            for (int k = 0; k < 8; k++) {
                float cx = corner[k].x, cy = corner[k].y, cz = corner[k].z;
                w[k].x = *(float*)(e + 0x04) * cx + *(float*)(e + 0x14) * cy + *(float*)(e + 0x24) * cz;
                w[k].y = *(float*)(e + 0x08) * cx + *(float*)(e + 0x18) * cy + *(float*)(e + 0x28) * cz;
                w[k].z = *(float*)(e + 0x0C) * cx + *(float*)(e + 0x1C) * cy + *(float*)(e + 0x2C) * cz;
                MTH_Vec3Min__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&lo, &lo, &w[k]);
                MTH_Vec3Max__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&hi, &hi, &w[k]);
            }
            MTH_Vec3Min__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(bmin, bmin, &lo);
            MTH_Vec3Max__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(bmax, bmax, &hi);
        }
    } else {
        MTH_SetDefaultBox((MTH_tt_Box*)box2C);
    }
    f230 = 0;
}

// NONMATCHING: 93.1% register allocation in the grow/shrink loops; logic verified
// ---- 0x800C5C70: PAR::SubSystem_SetNumber(unsigned long)
void PAR::SubSystem_SetNumber(unsigned long n) {
    if (count == n) {
        return;
    }
    if (n > count) {
        table = (void**)fn_800404E8(lbl_804A807C, table, n * 4);
        while (count < n) {
            table[count] = 0;
            count++;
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

// NONMATCHING: 98.2% register allocation of the loop; logic verified
// ---- 0x800C5D64: PAR::po_SubSystem_GetByID(unsigned char)
PAR_subsystem* PAR::po_SubSystem_GetByID(unsigned char id) {
    for (unsigned long i = 0; i < count; i++) {
        PAR_subsystem* s = (PAR_subsystem*)table[i];
        if (s != 0 && s->id1B4 == id) {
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

// NONMATCHING: 94.1% register allocation and instruction order differ (size 272 vs 276); logic verified
// ---- 0x800C5E38: PAR::po_SubSystem_Create(unsigned long, unsigned char)
PAR_subsystem* PAR::po_SubSystem_Create(unsigned long idx, unsigned char id) {
    if (id == 0xff) {
        unsigned char used[0x100];
        memset(used, 0, 0x100);
        for (unsigned long i = 0; i < count; i++) {
            if (table[i] != 0) {
                used[((PAR_subsystem*)table[i])->id1B4] = 1;
            }
        }
        unsigned char cand = 1;
        for (unsigned long k = 0; k < 0xfe; k++) {
            if (used[cand] == 0) {
                break;
            }
            cand++;
        }
        id = cand;
    }
    PAR_subsystem* s = (PAR_subsystem*)fn_80076B78(0x418);
    if (s != 0) {
        s = (PAR_subsystem*)__ct__13PAR_subsystemFP3PAR(s, this);
    }
    table[idx] = s;
    ((PAR_subsystem*)table[idx])->id1B4 = id;
    ((void (*)(void*))PAR_VSlot(this, 0x64))(this);
    FullUpdateGraphicInstances__3MDFFv(this);
    return (PAR_subsystem*)table[idx];
}

// NONMATCHING: 96.5% register allocation of the virtual calls (size 168 vs 172); logic verified
// ---- 0x800C5F4C: PAR::CleanIfOld(unsigned long)
void PAR::CleanIfOld(unsigned long a) {
    for (unsigned long i = 0; i < count; i++) {
        PAR_subsystem* s = (PAR_subsystem*)table[i];
        if (s == 0 || s->model214 == 0) {
            continue;
        }
        char* m = (char*)s->model214;
        if (*(void**)(m + 0x14) != 0) {
            ((void (*)(void*, unsigned long))PAR_VSlot(*(void**)(m + 0x14), 0x3C))(*(void**)(m + 0x14), a);
        }
        if (*(void**)(m + 0x1B0) != 0) {
            ((void (*)(void*, unsigned long))PAR_VSlot(*(void**)(m + 0x1B0), 0x3C))(*(void**)(m + 0x1B0), a);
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

// NONMATCHING: 91.3% register allocation and instruction order differ (size 320 vs 312); logic verified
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
        unsigned char b155 = fn_8002C964(&cur, 2, 0);
        ((char*)p1BC)[0x155] = b155;
        unsigned char b156 = fn_8002C964(&cur, 2, 0);
        ((char*)p1BC)[0x156] = b156;
        *(unsigned long*)((char*)p1BC + 0x9c) = fn_8002CCDC(&cur, 2, 0, 0);
    }
    f414 = fn_8002CCDC(&cur, 2, 0, 0);
    long flag = fn_8002CCDC(&cur, 2, 0, 0);
    if (flag != 0) {
        fn_800312A4(flag, (void**)&model214, p_Callback_LoadParticleModel__17K3D_PArticleModelFP10LOA_tt_Ref, 0, 0);
    }
    return (unsigned long*)cur;
}

// NONMATCHING: 99.7% instruction order of the argument setup; logic verified
// ---- 0x800C6218: PAR_subsystem::AfterLoading(PAR*)
void PAR_subsystem::AfterLoading(PAR* p) {
    p1BC = p;
    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (unsigned long*)&f414, 0, 0);
    if (model214 != 0) {
        AfterLoading__17K3D_PArticleModelFP5BIG_S(model214, lbl_8054DD80);
        if (*(void**)((char*)model214 + 0x1B0) != 0) {
            void* o = *(void**)((char*)model214 + 0x1B0);
            ((void (*)(void*, long, long))PAR_VSlot(o, 0x2C))(o, f3F8, 1);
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

// NONMATCHING: 68.5% record-by-record transcription of the loader (size 5288 vs 6364); call sequence and field stores follow the asm, register allocation (r14-r31 vs r21-r31 saves), reloads of model/record pointers and unrolled loops differ
// ---- 0x800C65BC: PAR::p_Callback_LoadPAR(LOA_tt_Ref*) (static loader callback)
// Version (+0x8 u16) selects the record layout: < 0x2A refused, 0x2A-0x32 old per-model layout, >= 0x33 subsystem list.
struct LOA_ref_ { char pad0[4]; unsigned long size; void* obj; };

static inline unsigned long LD_RD32(char** c) { return fn_8002CCDC(c, 2, 0, 0); }
static inline unsigned short LD_RD16(char** c) { return fn_8002CC1C(c, 2, 0); }
static inline unsigned char LD_RD8(char** c) { return fn_8002C964(c, 2, 0); }
static inline float LD_RDF(char** c) { return fn_8002CE54(c, 2, 0); }

void* PAR::p_Callback_LoadPAR(LOA_tt_Ref* ref_) {
    LOA_ref_* ref = (LOA_ref_*)ref_;
    char* cur;
    unsigned long sz;
    PAR* p;
    PAR_subsystem* sub;
    unsigned long v;
    unsigned short ver;
    char* M;
    unsigned long i;
    unsigned long k;
    unsigned long j;

    cur = fn_8003101C(lbl_8054DD80, ref_, &sz, 0, 0, -1);
    if (cur == 0) {
        return 0;
    }
    p = (PAR*)fn_80076B78(0x244);
    if (p != 0) {
        p = (PAR*)__ct__3PARFv(p);
    }
    p->owner = ref->obj;
    p->InitVisualInstance();
    cur = (char*)fn_801216E8(p, cur, ref->size);
    if (cur == 0) {
        if (p != 0) {
            ((void (*)(void*, long))PAR_VSlot(p, 0x8))(p, 1);
        }
        return 0;
    }
    ver = p->ver08;
    if (ver < 0x2A) {
        fn_801217E8(p, ref->size);
        fn_8006D598("[PAR]WAR5100: Can't load PAR $k%x. Version is too old\n");
        return p;
    }
    if (ver >= 0x33) {
        // subsystem list (new format)
        p->SubSystem_SetNumber(LD_RD32(&cur));
        for (i = 0; i < p->count; i++) {
            v = LD_RD32(&cur);
            if (v == 0) {
                p->table[i] = 0;
            } else {
                sub = (PAR_subsystem*)fn_80076B78(0x418);
                if (sub != 0) {
                    sub = (PAR_subsystem*)__ct__13PAR_subsystemFP3PAR(sub, p);
                }
                p->table[i] = sub;
                cur = (char*)((PAR_subsystem*)p->table[i])->pu32_LoadFromBuffer((unsigned long*)cur);
            }
        }
        ver = p->ver08;
        if (ver >= 0x34) {
            *((unsigned char*)p + 0x155) = LD_RD8(&cur);
            *((unsigned long*)((char*)p + 0x9C)) = LD_RD32(&cur);
        }
        if (ver >= 0x35) {
            p->i58 = LD_RD32(&cur);
            p->f54 = LD_RDF(&cur);
        }
        if (ver >= 0x36) {
            p->f22C = LD_RD32(&cur);
        } else {
            p->f22C = 0;
        }
        if (ver >= 0x37) {
            p->f23C = LD_RD32(&cur);
        } else {
            p->f23C = 0;
        }
        if (ver >= 0x38) {
            char* rs = (char*)lbl_8054E178;
            if ((unsigned char)*(rs + 0xd24) > 1) {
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
    sub = (PAR_subsystem*)fn_80076B78(0x418);
    if (sub != 0) {
        sub = (PAR_subsystem*)__ct__13PAR_subsystemFP3PAR(sub, p);
    }
    p->table[0] = sub;
    ver = p->ver08;
    sub = (PAR_subsystem*)p->table[0];
    if (ver >= 0x32) {
        *((unsigned char*)p + 0x155) = LD_RD8(&cur);
        *((unsigned char*)p + 0x156) = LD_RD8(&cur);
        *((unsigned long*)((char*)p + 0x9C)) = LD_RD32(&cur);
        sub->f414 = LD_RD32(&cur);
        v = LD_RD32(&cur);
        if (v != 0) {
            fn_800312A4(v, (void*)&sub->model214, p_Callback_LoadParticleModel__17K3D_PArticleModelFP10LOA_tt_Ref, 0, 0);
        }
        fn_801217E8(p, ref->size);
        return p;
    }

    M = (char*)fn_80076B78(0x4d4);
    if (M != 0) {
        M = (char*)__ct__17K3D_PArticleModelFv(M);
    }
    sub->model214 = (K3D_PArticleModel*)M;
    LD_RD32(&cur);
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M, p_Callback_LoadMaterial__12K3D_materialFP10LOA_tt_Ref, 0, 0);
    }
    *(unsigned long*)(M + 0x240) = LD_RD32(&cur);
    *(unsigned long*)(M + 0x244) = LD_RD32(&cur);
    *(float*)(M + 0xF4) = LD_RDF(&cur);
    *(float*)(M + 0xF8) = *(float*)(M + 0xF4);
    *(float*)(M + 0xFC) = LD_RDF(&cur);
    *(float*)(M + 0x100) = LD_RDF(&cur);
    *(float*)(M + 0x104) = LD_RDF(&cur);
    *(float*)(M + 0x108) = LD_RDF(&cur);
    *(float*)(M + 0x10C) = LD_RDF(&cur);
    *(float*)(M + 0x110) = LD_RDF(&cur);
    *(float*)(M + 0x124) = LD_RDF(&cur);
    *(float*)(M + 0x128) = LD_RDF(&cur);
    float f31 = LD_RDF(&cur);
    fn_8002CE84(M + 0x12C, &cur, 2, 0);
    fn_8002CE84(M + 0x138, &cur, 2, 0);
    *(unsigned char*)(M + 0x40) = LD_RD8(&cur);
    patch_ConvertOldSpawnShapeType__17K3D_PArticleModelFUcP13PAR_SHAPETYPEP15PAR_ORIENTSHAPE(*(unsigned char*)(M + 0x40), M + 0x48, M + 0x44);
    *(unsigned long*)(M + 0x50) = LD_RD8(&cur);
    *((unsigned char*)p + 0x155) = LD_RD8(&cur);
    *(unsigned long*)(M + 0x58) = LD_RD8(&cur);
    patch_ConvertOldOrientationType__17K3D_PArticleModelFUcP14PAR_ORIENTTYPEP8PAR_TYPE(
        (unsigned char)*(unsigned long*)(M + 0x58), M + 0x58, M + 0x54);
    *(float*)(M + 0x23C) = LD_RDF(&cur);
    *(unsigned long*)(M + 0x144) = LD_RD32(&cur);
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M + 0x14, p_Callback_LoadVisual__10K3D_visualFP10LOA_tt_Ref, 0, 0);
    }
    *(unsigned long*)(M + 0x264) = LD_RD32(&cur);
    *(float*)(M + 0x268) = LD_RDF(&cur);
    *(float*)(M + 0x26C) = LD_RDF(&cur);
    *(unsigned long*)(M + 0x14C) = LD_RD32(&cur);
    *(float*)(M + 0x150) = LD_RDF(&cur);
    *(unsigned long*)(M + 0x174) = (unsigned short)LD_RD16(&cur);
    *(unsigned short*)(M + 0x154) = LD_RD16(&cur);
    if (ver >= 0x2E) {
        *(unsigned long*)(M + 0x158) = LD_RD32(&cur);
    }
    *(float*)(M + 0x1A8) = LD_RDF(&cur);
    *(float*)(M + 0x1AC) = LD_RDF(&cur);
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M + 0x1B0, p_Callback_LoadVisual__10K3D_visualFP10LOA_tt_Ref, 0, 0);
    }
    *(unsigned long*)(M + 0x1B4) = LD_RD32(&cur);
    *(float*)(M + 0x60) = LD_RDF(&cur);
    *(unsigned long*)(M + 0x68) = LD_RD32(&cur);
    *(float*)(M + 0x64) = (float)*(unsigned long*)(M + 0x68);
    if (*(unsigned long*)(M + 0x244) != 0) {
        *(float*)(M + 0x64) = *(float*)(M + 0x64) / (float)*(unsigned long*)(M + 0x244);
    }
    *(float*)(M + 0x15C) = LD_RDF(&cur);
    *(float*)(M + 0x160) = LD_RDF(&cur);
    *(float*)(M + 0x164) = LD_RDF(&cur);
    *((unsigned char*)p + 0x156) = LD_RD8(&cur);
    if (ver >= 0x2D) {
        *((unsigned long*)((char*)p + 0x9C)) = LD_RD32(&cur);
    }
    *(float*)(M + 0x1B8) = LD_RDF(&cur);
    if (ver > 0x2B) {
        *(float*)(M + 0x1BC) = LD_RDF(&cur);
        *(float*)(M + 0x1C0) = LD_RDF(&cur);
        *(float*)(M + 0x1C4) = 0.0f;
    }
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M + 0x1E4, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M + 0x1E8, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M + 0x1EC, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M + 0x1CC, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M + 0x1D0, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M + 0x1E0, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M + 0x1D8, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M + 0x1DC, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M + 0x1D4, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M + 0x1F0, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M + 0x1F4, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
    v = LD_RD32(&cur);
    if (v != 0) {
        fn_800312A4(v, M + 0x1F8, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
    for (k = 0; k < 4; k++) {
        *(unsigned long*)(M + 0x70 + 4 * k) = LD_RD32(&cur);
    }
    *(unsigned long*)(M + 0x6C) = LD_RD32(&cur);
    for (j = 0; j < 4; j++) {
        *(unsigned long*)(M + 0x80 + 4 * j) = LD_RD32(&cur);
        *(unsigned char*)(M + 0x90 + j) = 0;
    }
    *(float*)(M + 0x270) = LD_RDF(&cur);
    {
        switch (*(unsigned long*)(M + 0x48)) {
        case 0:
            fn_8002CE84(M + 0x9C, &cur, 2, 0);
            break;
        case 1:
            cur = MTH_pu8_LoadBoxFromBuffer__FP10MTH_tt_BoxPUc(M + 0x9C, cur);
            memcpy(M + 0xC0, M + 0x9C, 0x24);
            *(float*)(M + 0xCC) = *(float*)(M + 0xA8) * f31;
            *(float*)(M + 0xD0) = *(float*)(M + 0xAC) * f31;
            *(float*)(M + 0xD4) = *(float*)(M + 0xB0) * f31;
            *(float*)(M + 0xD8) = *(float*)(M + 0xB4) * f31;
            *(float*)(M + 0xDC) = *(float*)(M + 0xB8) * f31;
            *(float*)(M + 0xE0) = *(float*)(M + 0xBC) * f31;
            break;
        case 2:
        case 3:
        case 4:
            cur = MTH_pu8_LoadSphereFromBuffer__FP13MTH_tt_SpherePUc(M + 0x9C, cur);
            memcpy(M + 0xC0, M + 0x9C, 0x10);
            *(float*)(M + 0xCC) = f31;
            break;
        case 5:
            cur = MTH_pu8_LoadCylinderFromBuffer__FP15MTH_tt_CylinderPUc(M + 0x9C, cur);
            memcpy(M + 0xC0, M + 0x9C, 0x14);
            *(float*)(M + 0xCC) = f31;
            break;
        }
    }
    for (k = 0; k < 8; k++) {
        *(unsigned long*)(M + 0x2B0 + 0x44 * k) = LD_RD32(&cur);
        fn_8002DA90(M + 0x2B4 + 0x44 * k, &cur, 0x10, 2, 0);
    }
    *(unsigned long*)(M + 0x248) = LD_RD32(&cur);
    if (*(unsigned long*)(M + 0x248) != 0) {
        SetNumPhase__17K3D_PArticleModelFUlUl(M, *(unsigned long*)(M + 0x248), 0);
    }
    for (k = 0; k < *(unsigned long*)(M + 0x248); k++) {
        unsigned long o = k * 0xE4;
        char* R = *(char**)(M + 0x24C);
        cur = (char*)ZapSCRTrigger(cur);
        *(unsigned short*)(R + o) = LD_RD16(&cur);
        *(unsigned short*)(R + o + 2) = LD_RD16(&cur);
        *(float*)(R + o + 4) = LD_RDF(&cur);
        *(float*)(R + o + 8) = LD_RDF(&cur);
        *(unsigned long*)(R + o + 0x70) = 0;
        *(unsigned long*)(R + o + 0x74) = 0;
        for (j = 0; j < 8; j++) {
            *(unsigned long*)(R + o + 0xC + 4 * j) = fn_80026B40(LD_RD32(&cur));
            *(unsigned long*)(R + o + 0x2C + 4 * j) = fn_80026B40(LD_RD32(&cur));
        }
        v = LD_RD32(&cur);
        if (v != 0) {
            fn_800312A4(v, R + o + 0x70, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        }
        v = LD_RD32(&cur);
        if (v != 0) {
            fn_800312A4(v, R + o + 0x74, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        }
        *(float*)(R + o + 0x4C) = LD_RDF(&cur);
        *(float*)(R + o + 0x50) = LD_RDF(&cur);
        *(float*)(R + o + 0x58) = LD_RDF(&cur);
        *(float*)(R + o + 0x5C) = LD_RDF(&cur);
        *(unsigned long*)(R + o + 0x64) = 0;
        *(unsigned long*)(R + o + 0x6C) = 0;
        *(unsigned long*)(R + o + 0x68) = 0;
        *(unsigned long*)(R + o + 0x78) = 0;
        *(unsigned long*)(R + o + 0x7C) = 0;
        *(unsigned long*)(R + o + 0x80) = 0;
        *(unsigned long*)(R + o + 0x84) = 0;
        *(unsigned long*)(R + o + 0x88) = 0;
        *(unsigned long*)(R + o + 0x8C) = 0;
        *(unsigned long*)(R + o + 0x90) = 0;
        *(unsigned long*)(R + o + 0x94) = 0;
        *(unsigned long*)(R + o + 0x98) = 0;
        *(unsigned long*)(R + o + 0x9C) = 0;
        *(unsigned long*)(R + o + 0xA0) = 0;
        *(unsigned long*)(R + o + 0xA4) = 0;
        *(unsigned long*)(R + o + 0xA8) = 0;
        *(unsigned long*)(R + o + 0xAC) = 0;
        *(unsigned long*)(R + o + 0xB0) = 0;
        *(unsigned long*)(R + o + 0xB4) = 0;
        *(unsigned long*)(R + o + 0xB8) = 0;
        for (j = 0; j < 4; j++) {
            *(unsigned long*)(R + o + 0xD4 + 4 * j) = 0;
        }
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0x64, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0x6C, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0x68, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0x78, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0x7C, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0x84, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0x88, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0x8C, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0x90, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0x94, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0x98, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0x9C, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0xA0, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0xA4, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0xA8, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0xAC, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0xB0, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0xB4, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        v = LD_RD32(&cur);
        if (v != 0) fn_800312A4(v, R + o + 0xB8, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        for (j = 0; j < 4; j++) {
            v = LD_RD32(&cur);
            if (v != 0) fn_800312A4(v, R + o + 0xD4 + 4 * j, MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        }
        if (ver > 0x2A) {
            *(unsigned short*)(R + o + 0xBC) = LD_RD16(&cur);
            *(unsigned short*)(R + o + 0xBE) = LD_RD16(&cur);
            *(unsigned short*)(R + o + 0xC0) = LD_RD16(&cur);
            *(unsigned short*)(R + o + 0xC2) = LD_RD16(&cur);
            *(unsigned short*)(R + o + 0xC4) = LD_RD16(&cur);
            *(unsigned short*)(R + o + 0xC6) = LD_RD16(&cur);
            *(unsigned short*)(R + o + 0xC8) = LD_RD16(&cur);
            *(unsigned short*)(R + o + 0xCA) = LD_RD16(&cur);
        } else {
            *(unsigned short*)(R + o + 0xBC) = 0;
            *(unsigned short*)(R + o + 0xBE) = 1;
            *(unsigned short*)(R + o + 0xC0) = 1;
            *(unsigned short*)(R + o + 0xC2) = 0;
            *(unsigned short*)(R + o + 0xC4) = 0;
            *(unsigned short*)(R + o + 0xC6) = 0;
            *(unsigned short*)(R + o + 0xC8) = 0;
            *(unsigned short*)(R + o + 0xCA) = 0;
        }
        *(unsigned short*)(R + o + 0xCE) = LD_RD16(&cur);
        *(unsigned short*)(R + o + 0xD0) = LD_RD16(&cur);
    }
    cur = MTH_pu8_LoadBoxFromBuffer__FP10MTH_tt_BoxPUc(M + 0x1C, cur);
    sub->f414 = LD_RD32(&cur);
    fn_801217E8(p, ref->size);
    return p;
}

// ---- 0x800C7E98: PAR::Load(OBJ*, unsigned long, void**)
long PAR::Load(OBJ* obj, unsigned long ul, void** pp) {
    fn_800312A4(ul, pp, (void (*)(LOA_tt_Ref*))p_Callback_LoadPAR, obj, 0);
    return 1;
}
