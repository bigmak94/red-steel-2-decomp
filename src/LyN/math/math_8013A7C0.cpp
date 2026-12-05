// COB navigation layer setup, dynamic wall/data updates, layer destruction and link lookup, engine functions
// 0x8013A7C0-0x8013E1C4 (packet D0299).
#include "LyN/lyn.h"

extern "C" void* memset(void* p, int c, unsigned long n);

struct OBJ { char* pt_GetMatrixOld(); };          // OBJ members used here (lyn.h keeps OBJ opaque)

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
    char p00[0x02];
    unsigned short u02;                // +0x02 wall/entry count (0 = nothing to free)
    char p04[0x08 - 0x04];
    unsigned short u08;                // +0x08 wall count (loop bound of NavDynWallUpdate)
    unsigned short u0A;                // +0x0A (set to 0xFFFF by NavLayerInit)
    char p0C[0x14 - 0x0C];
    unsigned short u14;                // +0x14 (0xFFFF)
    char p16[0x1A - 0x16];
    unsigned short u1A;                // +0x1A (0xFFFF)
    unsigned short u1C;                // +0x1C static link count
    char p1E[0x24 - 0x1E];
    unsigned short u24;                // +0x24 (0xFFFF)
    char p26[0x2A - 0x26];
    unsigned short u2A;                // +0x2A (0xFFFF)
    char p2C[0x74 - 0x2C];
    unsigned long u74;                 // +0x74 entry count
    COB_tt_EntList_* p78;              // +0x78 entry table (8-byte records)
    char p7C[0x88 - 0x7C];
    COB_tt_NavLinkE_* p88;             // +0x88 static link array
    COB_tt_NavLinkE_* p8C;             // +0x8C dyn link array
    char p90[0x9C - 0x90];
};

// COB object: only the fields and methods used by this range.
struct LOA_tt_Ref;
class COB;
struct K3D_geometric {
    char p0[0x20];
    unsigned long flags20;             // +0x20
    char p24[0x6C - 0x24];
    unsigned long u6C;                 // +0x6C (0 = proximity not computed yet)
    void ProximityComputeFast();
};
struct COB_tt_Ref_ { char p0[0x20]; unsigned long flags20; };   // +0x20 flags of the l28 record
struct COB_tt_Owner_ { char p0[0x54]; void* p54; };             // OBJ +0x80 record, +0x54 owning COB
struct COB_tt_ObjCob_ { char p0[0x80]; COB_tt_Owner_* p80; };

extern OBJ* lbl_8054DD84;             // universe (ViD singleton)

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
class COB {
public:
    long RegisterToSnPIfApplyable();
    void AfterLoading();
    void ProcessGeom();
    void NavAfterLoading();
    long Load(OBJ* obj, unsigned long id, void** pp);
    static void p_Callback_LoadCOB(LOA_tt_Ref* ref);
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
    char p00[0x18];
    OBJ* obj;                          // +0x18
    char p1C[0x4];
    SnP_Reference* ref;               // +0x20
    K3D_geometric* shape;              // +0x24
    void* l28;                         // +0x28
    char p2C[0x3C - 0x2C];
    unsigned short u3C;                // +0x3C
    char p3E[0x6C - 0x3E];
    unsigned short u6C;                // +0x6C layer count
    COB_tt_Layer** p70;                // +0x70 layer table
};

extern "C" long fn_800312A4(unsigned long id, void** pp, void (*cb)(LOA_tt_Ref*), OBJ* obj, long flag);

extern "C" long fn_8013C08C() { return 1; }
extern "C" unsigned long fn_8013C094() { return 0x4050; }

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

extern char lbl_804A807C[0x480];       // engine heap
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

// Static link lookup: index below u1C is a static link, the rest are dynamic links.
COB_tt_NavLinkE_* COB::NavLinkGet(COB_tt_Layer* layer, unsigned short idx) {
    if (idx < layer->u1C) {
        return &layer->p88[idx];
    }
    return &layer->p8C[idx - layer->u1C];
}
