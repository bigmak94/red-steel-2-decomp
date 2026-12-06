// COB navigation layer setup, dynamic wall/data updates, layer destruction and link lookup, engine functions
// 0x8013A7C0-0x8013E1C4 (packet D0299).
#include "LyN/lyn.h"

extern "C" void* memset(void* p, int c, unsigned long n);

struct OBJ {                           // OBJ members used here (lyn.h keeps OBJ opaque)
    char* pt_GetMatrixOld();
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long index);
    char p00[0x2C];
    void** p2C;                        // +0x2C modifier table
    unsigned long u30;                 // +0x30 table stride
};

struct COB_tt_NavRec_ { char p0[0x20]; unsigned long f20; };     // 0x24-byte record of COB_tt_Layer +0x94
struct COB_tt_Blk_ { unsigned short u0; char p2[2]; void* p4; }; // COB +0x64
struct COB_tt_Grp_ { unsigned short count; char p2[2]; void* p4; }; // COB +0x78, p4 = 0xE4-byte records
struct COB_tt_Mat_ { unsigned short id; char p2[0xE4 - 2]; };
struct COB_tt_Vector3 { float x, y, z; };
struct COB_tt_NavNode_ {                 // 0x40-byte silhouette node (COB_tt_Layer +0x7C)
    COB_tt_Vector3* p0;
    char p4[0x0A - 0x04];
    unsigned short u0A;
    unsigned short u0C;
    char p0E[0x18 - 0x0E];
    unsigned long u18;
    char p1C[0x40 - 0x1C];
};

struct COB_tt_NavLinkE_ {              // 0x28 bytes
    unsigned short u0;                 // +0x00 node index A
    unsigned short u2;                 // +0x02 node index B
    char p4[0x24];
};

struct COB_tt_Ent_ {                   // element of a layer entry list
    char p0[0x0C];
    void* p0C;
    void* p10;
    void* p14;
};

// 8-byte record of COB_tt_Layer +0x78: a list of element records, freed by NavLayerDestroy.
struct COB_tt_EntList_ {
    unsigned long count;
    COB_tt_Ent_** list;
};

// COB_tt_Layer (navigation layer), 0x9C bytes. Offsets as used by this range.
struct COB_tt_Layer {
    unsigned short u00;                // +0x00 (set by NavLayerLoad)
    unsigned short u02;                // +0x02 wall/entry count (0 = nothing to free)
    char p04[0x08 - 0x04];
    unsigned short u08;                // +0x08 wall count (loop bound of NavDynWallUpdate)
    unsigned short u0A;                // +0x0A (set to 0xFFFF by NavLayerInit)
    unsigned short u0C;                // +0x0C node count
    char p0E[0x14 - 0x0E];
    unsigned short u14;                // +0x14 (0xFFFF)
    char p16[0x1A - 0x16];
    unsigned short u1A;                // +0x1A (0xFFFF)
    unsigned short u1C;                // +0x1C static link count
    char p1E[0x24 - 0x1E];
    unsigned short u24;                // +0x24 (0xFFFF)
    char p26[0x2A - 0x26];
    unsigned short u2A;                // +0x2A (0xFFFF)
    unsigned long u2C[8];              // +0x2C
    unsigned long u4C[8];              // +0x4C
    float f6C;                         // +0x6C
    float f70;                         // +0x70
    unsigned long u74;                 // +0x74 entry count
    COB_tt_EntList_* p78;              // +0x78 entry table (8-byte records)
    COB_tt_NavNode_* p7C;              // +0x7C node records (0x40 bytes)
    char p80[0x88 - 0x80];
    COB_tt_NavLinkE_* p88;             // +0x88 static link array
    COB_tt_NavLinkE_* p8C;             // +0x8C dyn link array
    char p90[0x94 - 0x90];
    COB_tt_NavRec_* p94;               // +0x94 records (0x24 bytes), count = u02
    char p98[0x9C - 0x98];
};

// COB object: only the fields and methods used by this range.
struct LOA_tt_Ref;
class COB;
struct K3D_geometric {
    char p0[0x20];
    unsigned long flags20;             // +0x20
    char p24[0x28 - 0x24];
    unsigned long f28;                 // +0x28
    char p2C[0x5C - 0x2C];
    unsigned long u5C;                 // +0x5C record count
    void* p60;                         // +0x60 records of 0x18 bytes, count at +0
    char p64[0x6C - 0x64];
    unsigned long u6C;                 // +0x6C pointer to 8-byte records (0 = proximity not computed yet)
    void ProximityComputeFast();
    unsigned long GMatID(unsigned long a, unsigned long b, unsigned long c);
};

struct COB_tt_Ref_ { char p0[0x20]; unsigned long flags20; };   // +0x20 flags of the l28 record
struct COB_tt_Owner_ { char p0[0x54]; void* p54; };             // OBJ +0x80 record, +0x54 owning COB
struct COB_tt_ObjCob_ { char p0[0x80]; COB_tt_Owner_* p80; };

extern OBJ* lbl_8054DD84;             // universe (ViD singleton)
extern char lbl_804A807C[0x480];       // engine heap

extern "C" void fn_801109FC(void* obj, long a, long b);

struct SnP_Reference {
    void* p0;                          // +0x00 owning OBJ
    void* p4;                          // +0x04 owning COB
    void SetPosOffset(const MTH_tt_Vector3* v);
    void SetOldPosOffset(const MTH_tt_Vector3* v);
};
struct SnP {
    SnP_Reference* po_GetFreeReference();
    void DestroyRef(SnP_Reference* ref, unsigned long flag);
};
struct SnP_Manager {
    static SnP_Manager* po_GetManager();
    SnP* po_GetSnP(unsigned long idx) const;
};
struct ViD {
    static long b_OBJCanApply(OBJ* universe, unsigned char* obj);
};
struct MDF;
struct K3D_visual { static void* p_Callback_LoadVisual(LOA_tt_Ref* ref); };
struct COB_virt_ { virtual void vDelete(unsigned long flag); };   // slot 0 (vtable +8)

class COB {
public:
    long RegisterToSnPIfApplyable();
    void AfterLoading();
    void ProcessGeom();
    void NavAfterLoading();
    void NavDataDestroy(unsigned long a, unsigned long b);
    void NavPonderationSet(unsigned short a, unsigned long b);
    long NavNodeInSilhouetteZone(COB_tt_Layer* layer, COB_tt_NavNode_* node, COB_tt_Vector3* v);
    long NavWallRayCast(COB_tt_Layer* layer, COB_tt_Vector3* a, unsigned long b, unsigned short c, unsigned short d,
                        COB_tt_Vector3* e, unsigned long f, unsigned short g, unsigned short h,
                        unsigned short i, unsigned short j, unsigned long k);
    void NavNodeBuildSilhouette(COB_tt_Layer* layer, unsigned short idx);
    void NavLayerLoad(unsigned char** s, COB_tt_Layer*& layer);
    void ElemDataLoad(unsigned char** s, COB_tt_Layer* layer);
    void NavWallLoad(unsigned char** s, COB_tt_Layer* layer);
    void NavNodeLoad(unsigned char** s, COB_tt_Layer* layer);
    void NavLinkLoad(unsigned char** s, COB_tt_Layer* layer);
    void NavRoutingDataCompute(unsigned long a);
    long Load(OBJ* obj, unsigned long id, void** pp);
    static void* p_Callback_LoadCOB(LOA_tt_Ref* ref);
    static COB* spo_GetNewCOBInstance(OBJ* obj, MDF* mdf);
    void SetCobType(unsigned short type, unsigned long flag);
    void NavDataLoad(unsigned char** s);
    void NavLayerInit(COB_tt_Layer* layer);
    void NavDynWallUpdate(unsigned short idx);
    void NavDynWallUpdate();
    void NavDynWallUpdate(COB_tt_Layer* layer, unsigned short idx);
    void NavDynDataDel(unsigned long flag);
    void NavLayerDestroy(unsigned short idx, unsigned long flag);
    void NavZoneFlagReset();
    static void NavPathDel(COB* self);
    void NavPathInvalidate();
    void NavDynWallDel(COB_tt_Layer* layer);
    void NavDynWallInvalidate(COB_tt_Layer* layer);
    void NavNodeExternalDel(COB_tt_Layer* layer);
    void NavNodeExternalInvalidate(COB_tt_Layer* layer);
    void NavLinkExternalDel(COB_tt_Layer* layer);
    void NavNodeDynDel(COB_tt_Layer* layer);
    void NavLinkDynDel(COB_tt_Layer* layer);
    void NavWallDel(COB_tt_Layer* layer);
    void NavLinkStaticDel(COB_tt_Layer* layer);
    void NavNodeStaticDel(COB_tt_Layer* layer);
    COB_tt_NavLinkE_* NavLinkGet(COB_tt_Layer* layer, unsigned short idx);
    char p00[0x04];
    unsigned long f04;                 // +0x04 flags (0x700000 set by p_Callback_LoadCOB)
    unsigned short u08;                // +0x08 loaded field count
    unsigned short u0A;                // +0x0A
    char p0C[0x18 - 0x0C];
    OBJ* obj;                          // +0x18
    char p1C[0x4];
    SnP_Reference* ref;               // +0x20
    K3D_geometric* shape;              // +0x24
    void* l28;                         // +0x28
    char p2C[0x34 - 0x2C];
    void* p34;                         // +0x34 resource slot
    void* p38;                         // +0x38 resource slot
    unsigned short u3C;                // +0x3C
    unsigned short u3E;                // +0x3E
    char p40[0x44 - 0x40];
    unsigned long p44;                 // +0x44
    unsigned long p48;                 // +0x48
    float f4C;                         // +0x4C
    float f50;                         // +0x50
    MTH_tt_Vector3 v54;                // +0x54
    unsigned long p60;                 // +0x60
    COB_tt_Blk_* p64;                  // +0x64
    char p68[0x6C - 0x68];
    unsigned short u6C;                // +0x6C layer count
    COB_tt_Layer** p70;                // +0x70 layer table
    char p74[0x78 - 0x74];
    COB_tt_Grp_* p78;                  // +0x78
};

extern "C" long fn_800312A4(unsigned long id, void** pp, void* (*cb)(LOA_tt_Ref*), OBJ* obj, long flag);
extern "C" void* fn_8003101C(void* loader, LOA_tt_Ref* ref, unsigned long* size, long a, long b, long c);
extern "C" void* fn_801216E8(void* self, void* cur, unsigned long p);
extern "C" void fn_801217E8(void* self, unsigned long size);
extern "C" unsigned long fn_8002CCDC(void* cur, long kind, long flags, long extra);
extern "C" float fn_8002CE54(void* cur, long kind, long flags);
extern "C" void fn_8002CE84(void* dst, void* cur, long kind, long flags);
extern "C" unsigned long fn_8002CD98(void* cur, long kind, long flags);
extern "C" unsigned short fn_8002CC1C(void* cur, long kind, long flags);
extern "C" void fn_8002DD9C(void* obj, void* cur, long kind, long flags);
extern "C" void* fn_801396AC(LOA_tt_Ref* ref);
extern "C" unsigned long* fn_802CC540(long);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800279B0();
extern "C" void fn_8013E99C(COB* self, COB_tt_Layer* layer, unsigned short i, unsigned short j, unsigned long flags, unsigned long a, unsigned long b, float f);
extern void* lbl_8054DD80;             // resource loader

extern "C" void fn_80033584(MTH_tt_Vector3* dst, MTH_tt_Vector3* src);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern float lbl_8054F060;

// Mesh reaper state (gs_MeshReaper, lbl_804AC478 as the mode-0 instance), 0x5C bytes.
struct MeshReaper_ {
    MTH_tt_Vector3 v0;
    char p0C[0x28 - 0x0C];
    long i28;
    char p2C[0x30 - 0x2C];
    unsigned long u30;
    unsigned long u34;
    char p38[0x44 - 0x38];
    COB* p44;                          // +0x44 hit COB
    char p48[0x5C - 0x48];
};
struct MeshReaperParams_ { char p0[0x2C]; float f2C; char p30[0x50 - 0x30]; unsigned long u50; char p54[0x58 - 0x54]; };
extern MeshReaper_ gs_MeshReaper;
extern MeshReaperParams_ gs_MeshReaperParams;
extern char lbl_804AC478[0x5C];
extern float lbl_8054F080;
extern float lbl_8054F0DC;

struct DYN_Report_ { COB* p0; MTH_tt_Vector3 v4; char p10[0xC8 - 0x10]; unsigned long uC8; unsigned long uCC; };
struct DYN { char p0[0x2C4]; float f2C4; DYN_Report_* pt_GetReport(unsigned long a, unsigned long b); };

extern "C" long fn_8013B44C(void* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);

// NONMATCHING: 90% andc/register layout of the report length argument
// Finds the mesh-reaper modifier of the object, updates the reaper parameters and starts a COB query.
extern "C" long fn_8013BD20(OBJ* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, unsigned long mode) {
    DYN* mod;
    DYN_Report_* rec;
    COB* cob;
    OBJ* owner;
    K3D_geometric* shape;
    unsigned long uC8;
    unsigned long uCC;
    unsigned long idx;
    unsigned long u;
    float f;
    if (mode != 1 && mode != 2) {
        return 0;
    }
    idx = obj->u32_ModifierFindByType(0x15, -1);
    if (idx == -1) {
        mod = 0;
    } else {
        mod = (DYN*)*(void**)((char*)obj->p2C + idx * obj->u30);
    }
    if (mod == 0) {
        return 0;
    }
    f = gs_MeshReaperParams.f2C;
    if (lbl_8054F080 == f) {
        if (mod == 0) {
            f = lbl_8054F0DC;
        } else {
            f = mod->f2C4;
        }
    }
    gs_MeshReaperParams.f2C = f;
    u = gs_MeshReaperParams.u50;
    if (mode == 1) {
        rec = mod->pt_GetReport(u, 2);
    } else {
        rec = mod->pt_GetReport(u, 1);
    }
    if (rec == 0 || rec->p0 == 0) {
        return 0;
    }
    MTH_M_VecCopy(a, &rec->v4);
    cob = rec->p0;
    owner = cob->obj;
    uC8 = rec->uC8;
    uCC = rec->uCC;
    shape = cob->shape;
    gs_MeshReaper.p44 = cob;
    gs_MeshReaper.i28 = -1;
    if (owner == 0) {
        return 0;
    }
    if (shape == 0 || uCC >= shape->u5C || uC8 >= *(unsigned long*)((char*)shape->p60 + uCC * 0x18)) {
        return 0;
    }
    return fn_8013B44C(owner, a, b, c);
}

// NONMATCHING: 63% compare order and tail-call layout; the logic follows the asm
// Mesh-reaper query for mode 0 (lbl_804AC478) or 4 (gs_MeshReaper); other modes return 0.
extern "C" long fn_8013BEC4(void* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, long mode) {
    MeshReaper_* r;
    COB* cob;
    OBJ* owner;
    K3D_geometric* shape;
    float f;
    switch (mode) {
    case 0:
        r = (MeshReaper_*)lbl_804AC478;
        break;
    case 4:
        r = &gs_MeshReaper;
        break;
    default:
        return 0;
    }
    if (r->p44 == 0) {
        return 0;
    }
    f = gs_MeshReaperParams.f2C;
    if (f == lbl_8054F080) {
        f = lbl_8054F0DC;
    }
    gs_MeshReaperParams.f2C = f;
    MTH_M_VecCopy(a, &r->v0);
    cob = r->p44;
    gs_MeshReaper.p44 = cob;
    shape = 0;
    if ((short)cob->u0A == 0x14) {
        gs_MeshReaper.i28 = -1;
        shape = cob->shape;
    }
    owner = cob->obj;
    if (owner == 0) {
        return 0;
    }
    if (shape == 0 || r->u30 >= shape->u5C) {
        return 0;
    }
    if (r->u34 < *(unsigned long*)((char*)shape->p60 + r->u30 * 0x18)) {
        return fn_8013B44C(cob->obj, a, b, c);
    }
    return 0;
}

// NONMATCHING: 84% switch/return layout; the target keeps a 0 result in r3 across the first compare
extern "C" long fn_8013BFBC(OBJ* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, long mode) {
    MTH_tt_Vector3 sp14;
    MTH_tt_Vector3 sp8;
    fn_80033584(&sp14, b);
    fn_80033584(&sp8, c);
    fn_80017540(a, lbl_8054F060, lbl_8054F060, lbl_8054F060);
    if ((unsigned long)(mode - 1) > 1) {
        switch (mode) {
        case 0:
        case 4:
            return fn_8013BEC4(obj, a, &sp14, &sp8, mode);
        case 3:
            return 0;
        default:
            return 0;
        }
    }
    return fn_8013BD20(obj, a, &sp14, &sp8, mode);
}

extern "C" long fn_8013C08C() { return 1; }
extern "C" unsigned long fn_8013C094() { return 0x4050; }

// Load callback (LOA): reads the COB record stream of a loaded resource into a new COB instance.
void* COB::p_Callback_LoadCOB(LOA_tt_Ref* ref) {
    unsigned char* cur;
    unsigned long size;
    COB* self;
    unsigned long id;
    cur = (unsigned char*)fn_8003101C(lbl_8054DD80, ref, &size, 0, 0, -1);
    if (cur == 0) {
        return 0;
    }
    self = spo_GetNewCOBInstance((OBJ*)((unsigned long*)ref)[2], 0);
    cur = (unsigned char*)fn_801216E8(self, cur, ((unsigned long*)ref)[1]);
    if (cur == 0) {
        if (self != 0) {
            ((COB_virt_*)self)->vDelete(1);
        }
        return 0;
    }
    if (self->u08 >= 1) {
        fn_8002CCDC(&cur, 2, 0, 0);
    }
    id = fn_8002CCDC(&cur, 2, 0, 0);
    self->shape = 0;
    if (id != 0) {
        fn_800312A4(id, (void**)&self->shape, K3D_visual::p_Callback_LoadVisual, 0, 0);
    }
    if (self->u08 >= 0x19) {
        self->p60 = fn_8002CCDC(&cur, 2, 0, 0);
        if (self->p60 != 0) {
            self->f4C = fn_8002CE54(&cur, 2, 0);
            self->f50 = fn_8002CE54(&cur, 2, 0);
            fn_8002CE84(&self->v54, &cur, 2, 0);
            self->p44 = fn_8002CD98(&cur, 2, 0);
            self->p48 = fn_8002CD98(&cur, 2, 0);
        }
    }
    if (self->u08 >= 0x1a) {
        fn_8002DD9C(0, &cur, 1, 0);
    } else {
        self->l28 = 0;
    }
    if (self->u08 < 0x1b) {
        self->f04 |= 0x100000;
        self->f04 |= 0x200000;
        self->f04 |= 0x400000;
    }
    id = fn_8002CCDC(&cur, 2, 0, 0);
    if (id != 0) {
        fn_800312A4(id, &self->p34, fn_801396AC, 0, 0);
    }
    if (self->u08 >= 3) {
        id = fn_8002CCDC(&cur, 2, 0, 0);
        if (id != 0) {
            fn_800312A4(id, &self->p38, fn_801396AC, 0, 0);
        }
    }
    if (self->u08 >= 2) {
        self->u3C = fn_8002CC1C(&cur, 2, 0);
        self->u3E = fn_8002CC1C(&cur, 2, 0);
    } else {
        self->u3C = 0;
        self->u3E = 0;
    }
    self->SetCobType(self->u3C, 0);
    if (self->u08 >= 4) {
        self->NavDataLoad(&cur);
    }
    fn_801217E8(self, ((unsigned long*)ref)[1]);
    return self;
}

// Starts loading the COB data of an object: the callback is COB::p_Callback_LoadCOB.
long COB::Load(OBJ* obj, unsigned long id, void** pp) {
    fn_800312A4(id, pp, p_Callback_LoadCOB, obj, 0);
    return 1;
}


// NONMATCHING: 96% register/stack allocation (target saves r28-r31 and keeps this in r28); logic verified
// Registers the object with the SnP sweep-and-prune manager when it is applyable, otherwise releases its reference.
long COB::RegisterToSnPIfApplyable() {
    long can;
    OBJ* o;
    unsigned long result;
    result = 0;
    can = ViD::b_OBJCanApply(lbl_8054DD84, (unsigned char*)obj);
    if (can != 0 && ref == 0) {
        ref = SnP_Manager::po_GetManager()->po_GetSnP(0)->po_GetFreeReference();
        o = obj;
        if (*(unsigned long*)((char*)o + 0x18) & 0x08000000) {
            fn_801109FC(o, 1, 1);
        }
        ref->SetPosOffset((const MTH_tt_Vector3*)(*(char**)o + 0x80));
        ref->SetOldPosOffset((const MTH_tt_Vector3*)(obj->pt_GetMatrixOld() + 0x80));
        ref->p0 = obj;
        ref->p4 = this;
        result = 1;
    }
    if (can == 0 && ref != 0) {
        SnP_Manager::po_GetManager()->po_GetSnP(0)->DestroyRef(ref, 0);
        ref = 0;
    }
    return result;
}

// Finishes loading: registration, geometry processing and navigation setup.
void COB::AfterLoading() {
    RegisterToSnPIfApplyable();
    if (u3C == 1) {
        COB_tt_Owner_* owner = ((COB_tt_ObjCob_*)obj)->p80;
        if (owner->p54 == 0 || owner->p54 == this) {
            owner->p54 = this;
        }
    }
    if (u3C == 0) {
        if (shape != 0 && shape->u6C == 0) {
            shape->ProximityComputeFast();
        }
    }
    ProcessGeom();
    if (shape != 0) {
        shape->flags20 |= 0x10;
    }
    if (l28 != 0) {
        ((COB_tt_Ref_*)l28)->flags20 |= 0x10;
    }
    NavAfterLoading();
}

// NONMATCHING: 98% heap-index ternary and loop register allocation (616 bytes vs 608)
// Builds the navigation layer records from the shape and the COB block/group tables.
void COB::NavAfterLoading() {
    unsigned long size;
    unsigned long k;
    unsigned long j;
    unsigned long i;
    unsigned short acc;
    if (shape == 0) {
        return;
    }
    if (shape->u6C == 0) {
        shape->ProximityComputeFast();
    }
    if (u3C != 2) {
        NavDataDestroy(1, 1);
        return;
    }
    for (k = 0; k < u6C; k++) {
        for (j = 0; j < p70[k]->u02; j++) {
            p70[k]->p94[j].f20 = shape->f28;
        }
    }
    if (p64 != 0) {
        unsigned long* tbl;
        unsigned long idx;
        acc = 0;
        size = shape->u5C << 1;
        tbl = fn_802CC540(0);
        idx = (tbl != 0) ? tbl[*(unsigned long*)(lbl_804A807C + 0x388)] : 0;
        p64->p4 = fn_800400DC(lbl_804A807C, size, *(void**)(lbl_804A807C + idx * 0x2c + 0x3c));
        for (k = 0; k < shape->u5C; k++) {
            *(unsigned short*)((char*)p64->p4 + k * 2) = acc;
            acc = (unsigned short)(acc + *(unsigned long*)((char*)shape->p60 + k * 0x18));
        }
        if (p64->u0 != acc) {
            NavRoutingDataCompute(1);
        }
    }
    if (p78 != 0) {
        for (i = 0; i < shape->u5C; i++) {
            for (j = 0; j < *(unsigned long*)((char*)shape->p60 + i * 0x18); j++) {
                for (k = 0; k < p78->count; k++) {
                    if (((COB_tt_Mat_*)p78->p4 + k)->id == (unsigned short)shape->GMatID(1, i, j)) {
                        ((unsigned short*)((char*)*(void**)((char*)shape->u6C + i * 8 + 4) + j * 0x1c))[9] = (unsigned short)k;
                    }
                }
            }
        }
    }
}

// Clears a navigation layer and sets its index fields to 0xFFFF (no entry).
void COB::NavLayerInit(COB_tt_Layer* layer) {
    memset(layer, 0, 0x9c);
    unsigned short none = 0xFFFF;
    layer->u0A = none;
    layer->u14 = none;
    layer->u1A = none;
    layer->u24 = none;
    layer->u2A = none;
}

extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8013EE88(COB* self, COB_tt_Layer* layer);
extern unsigned long lbl_8054DEA4;
extern unsigned long lbl_8054DEA8;
extern unsigned long lbl_8054DEAC;

// Deletes all dynamic navigation data of every layer. flag != 0 deletes, otherwise invalidates.
void COB::NavDynDataDel(unsigned long flag) {
    unsigned short i;
    COB_tt_Layer* layer;
    NavZoneFlagReset();
    if (flag != 0) {
        NavPathDel(this);
    } else {
        NavPathInvalidate();
    }
    lbl_8054DEA4 = 0;
    i = 0;
    lbl_8054DEA8 = 0;
    lbl_8054DEAC = 0;
    while (i < u6C) {
        layer = p70[i];
        if (flag != 0) {
            NavDynWallDel(layer);
            NavNodeExternalDel(layer);
            NavLinkExternalDel(layer);
        } else {
            NavDynWallInvalidate(layer);
            NavNodeExternalInvalidate(layer);
            fn_8013EE88(this, layer);
        }
        NavNodeDynDel(layer);
        NavLinkDynDel(layer);
        i++;
    }
}

// Frees one navigation layer: wall, static links and nodes, then its entry lists; frees the record if flag != 0.
void COB::NavLayerDestroy(unsigned short idx, unsigned long flag) {
    unsigned long i;
    unsigned long j;
    COB_tt_Layer* layer;
    layer = p70[idx];
    if (layer->u02 != 0) {
        NavWallDel(layer);
        NavLinkStaticDel(layer);
        NavNodeStaticDel(layer);
        for (i = 0; i < layer->u74; i++) {
            for (j = 0; j < layer->p78[i].count; j++) {
                COB_tt_Ent_* e = layer->p78[i].list[j];
                if (e != 0) {
                    if (e->p0C != 0) {
                        fn_800403C4(lbl_804A807C, e->p0C);
                    }
                    if (layer->p78[i].list[j]->p10 != 0) {
                        fn_800403C4(lbl_804A807C, layer->p78[i].list[j]->p10);
                    }
                    if (layer->p78[i].list[j]->p14 != 0) {
                        fn_800403C4(lbl_804A807C, layer->p78[i].list[j]->p14);
                    }
                    fn_800403C4(lbl_804A807C, layer->p78[i].list[j]);
                }
            }
            fn_800403C4(lbl_804A807C, layer->p78[i].list);
        }
        fn_800403C4(lbl_804A807C, layer->p78);
        layer->p78 = 0;
        layer->u74 = 0;
        if (flag != 0) {
            fn_800403C4(lbl_804A807C, layer);
        }
    }
}

// Updates every dynamic wall of every layer. Defined before the ushort overload on purpose: the target
// calls it out of line from the ushort version and this one is the caller.
void COB::NavDynWallUpdate() {
    for (unsigned short i = 0; i < u6C; i++) {
        NavDynWallUpdate(i);
    }
}

void COB::NavDynWallUpdate(unsigned short idx) {
    unsigned short i;
    COB_tt_Layer* layer;
    layer = p70[idx];
    for (i = 0; i < layer->u08; i++) {
        NavDynWallUpdate(layer, i);
    }
}

// NONMATCHING: 88% register allocation of the loop counters and the 0xFFFF constants; logic follows the asm
// Builds the silhouette pairs of every node of a layer (two-node tests, wall ray casts).
extern "C" void fn_8013CB4C(COB* self, COB_tt_Layer* layer) {
    unsigned short i;
    unsigned short j;
    unsigned long bits;
    long c;
    COB_tt_NavNode_* ni;
    COB_tt_NavNode_* nj;
    fn_800279B0();
    self->NavPonderationSet(layer->u00, 1);
    for (i = 0; i < layer->u0C; i++) {
        ni = &layer->p7C[i];
        for (j = i + 1; j < layer->u0C; j++) {
            nj = &layer->p7C[j];
            bits = 0;
            c = self->NavNodeInSilhouetteZone(layer, ni, nj->p0);
            if (c == 0) {
            } else if (c == 2) {
                bits |= 1;
            }
            c = self->NavNodeInSilhouetteZone(layer, nj, ni->p0);
            if (c == 0) {
            } else if (c == 2) {
                bits |= 2;
            }
            if (self->NavWallRayCast(layer, ni->p0, ni->u18, ni->u0A, ni->u0C,
                                     nj->p0, nj->u18, nj->u0A, nj->u0C, 0xFFFF, 0xFFFF, 0x80) == 0) {
                fn_8013E99C(self, layer, i, j, bits, 0, 0, 0.0f);
            }
        }
        self->NavNodeBuildSilhouette(layer, i);
    }
}

// Reads one navigation layer record from the COB stream into a newly allocated layer.
void COB::NavLayerLoad(unsigned char** s, COB_tt_Layer*& layer) {
    unsigned long k;
    unsigned long k2;
    layer = (COB_tt_Layer*)fn_8001CBD8(lbl_804A807C, 0x9c);
    NavLayerInit(layer);
    layer->u00 = fn_8002CC1C(s, 2, 0);
    for (k = 0; k < 8; k++) {
        layer->u2C[k] = fn_8002CCDC(s, 2, 0, 0);
        layer->u4C[k] = 0;
    }
    if (u08 > 4) {
        for (k2 = 0; k2 < 8; k2++) {
            layer->u4C[k2] = fn_8002CCDC(s, 2, 0, 0);
            if (u08 < 6) {
                layer->u4C[k2] = 0;
            }
        }
    }
    layer->f6C = fn_8002CE54(s, 2, 0);
    if (layer->f6C < 0.017f) {
        layer->f6C = 0.017f;
    }
    layer->f70 = fn_8002CE54(s, 2, 0);
    ElemDataLoad(s, layer);
    NavWallLoad(s, layer);
    NavNodeLoad(s, layer);
    NavLinkLoad(s, layer);
}

// Static link lookup: index below u1C is a static link, the rest are dynamic links.
COB_tt_NavLinkE_* COB::NavLinkGet(COB_tt_Layer* layer, unsigned short idx) {
    if (idx < layer->u1C) {
        return &layer->p88[idx];
    }
    return &layer->p8C[idx - layer->u1C];
}
