// ViD engine core (LyN): sector list helpers, per-object sector apply passes and the render sector update. Packet D0170,
// main.dol 8006D3F0-8006E830. Sector table: 0x100 WOR_tt_OneSecto records (stride 0x2C8) at K3D sector pointers +0x8600.
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

class OBJ;
class K3D_Scene;
class ViD;
struct K3D_Portal_Desc;
struct WOR_tt_OnePortal;
struct K3D_Sector_Grid_Desc;
struct K3D_Sector_KDTree_Desc;

#define VFLD(T, p, off) (*(T*)((char*)(p) + (off)))

// K3D engine root: scene pointer at +0x10
struct K3D_Engine_ { char p00[0x10]; K3D_Scene* scene; };
extern K3D_Engine_* lbl_8054E090;
extern ViD* lbl_8054DD84;                 // ViD manager (object list at +0x40C8)
extern char* lbl_8054E178;                // K3D render root

class K3D_Scene {
public:
    void SetNbrSectors(unsigned long n);
    void SetSectorInvisible(unsigned long s, unsigned long v);
    void SetSectorVis(unsigned long s, const unsigned long* buf, unsigned long n);
    void SetSectorTypeSimple(unsigned long s);
    void SetSectorTypeGrid(unsigned long s, const K3D_Sector_Grid_Desc& d);
    void SetSectorTypeKDTree(unsigned long s, const K3D_Sector_KDTree_Desc& d);
    void SetSectorBV_AABox(unsigned long s, const MTH_tt_Vector3& a, const MTH_tt_Vector3& b);
    void SetSectorBV_Convex(unsigned long s, unsigned short n, const MTH_tt_Vector3* p);
    void SetSectorBV_OOBox(unsigned long s, const MTH_tt_Matrix44& m, const MTH_tt_Vector3& a, const MTH_tt_Vector3& b);
    void SetSectorMask(unsigned long s, unsigned char m);
    void SetSectorOcclPerInst(unsigned long s, unsigned long v);
    void SetSectorBVUsage(unsigned long s, unsigned long a, unsigned long b);
    unsigned long u16_AddPortal(const K3D_Portal_Desc& d);
    void DoSectoPreprocess();
    unsigned long ComputeSectorListFromPoint(unsigned char mask, const MTH_tt_Vector3& p, unsigned long max,
                                             unsigned short* out, unsigned long& n);
};

class OBJ {
public:
    void UpdateSecto();
    void UpdateRenderState(unsigned char s);
    void CallCallback(unsigned long id, void* p);
};

class WOR_tt_OneSecto_ {
public:
    unsigned long u32_AddCptActif(long v);
    void ResetCptActifAndInactivatedValues(unsigned long v);
};

// virtual service object at lbl_8054E004: slot +0x28 is called with (mode, OBJ*)
class IO_Snd_ {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(long mode, void* p);     // vtable slot +0x28
};
extern IO_Snd_* lbl_8054E004;

// element of the ViD sector list (ViD +0x18 array, count at +0x10)
struct ViD_tt_SectoX_ {
    char p00[0x18];
    void* p18;                       // +0x18
    char p1C[0x8];
    unsigned long p24;               // +0x24 (id passed to the scene)
};

struct ViD_tt_Secto_ {
    char p00[0x4C];
    char* recs;                      // +0x4C records of 0x84 bytes
    unsigned long nrecs;             // +0x50
    ViD_tt_SectoX_* x54;             // +0x54
};

// ViD data seen by the sector code. Real members (not offset casts): the compiler then computes the
// 0x8600 sector-table address the way the target does (addis/subi + lwzx) and re-reads lists[i].
struct ViD_SectoData_ {
    char p00[0x10];
    unsigned long nlists;                        // +0x10
    char p14[0x4];
    ViD_tt_Secto_* lists[(0x8600 - 0x18) / 4];   // +0x18 sector lists (WOR objects)
    char* sectors[0x100];                        // +0x8600 per-sector owner (+0x48 = WOR_tt_OneSecto array)
    char p8A00[0xC];
    unsigned long sectoForce;                    // +0x8A0C force a sector re-apply on the next UpdateSectorApply
};

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_8011F374(void* sector, unsigned char flag);
extern "C" void fn_8021D220(K3D_Scene* scene, unsigned short id, unsigned long flag);
extern "C" void fn_8021DB64(K3D_Scene* scene, unsigned long id, void* bv);
extern "C" void* fn_8006D108(void* sector, long a, long b);
extern "C" void fn_8006D598(...);                 // empty variadic (the target stores its varargs and returns)
extern "C" void* fn_8006DC70(void* self, unsigned long key);
extern "C" OBJ* fn_80006A9C(ViD* mgr, unsigned long i);
extern "C" long fn_80026B40(void* p);
extern "C" void fn_80079BBC(ViD* self);
void IO_JOystickStopRumble();

class WOR {
public:
    void Reinit();
    void AfterReinitPass();
};
class K3D {
public:
    void Reinit();
};

class ViD {
public:
    // vtable (lbl_8044A410): slot k is at 8 + 4*k, slot 0 = virtual dtor; slot 6 (+0x20) returns float
    ViD();
    virtual ~ViD();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual float v6();
    void InitVersionInfo();
    void Reinit();
    long b_LoadList_HasAsync();
    void LoadList_Cancel(unsigned long id);
    void ReinitRayCastOptim();
    void ClearListDirty();
    void DelAllCallback();
    void ClearCamFXLists();
    void SectoUpdateOneObj(OBJ* o);
    void SectoK3DPortal(K3D_Portal_Desc& d, WOR_tt_OnePortal* p);
    void AddRemoveSectorApply(unsigned long sec, long flag);
    void UpdateSectorApply(unsigned long* cur, MTH_tt_Vector3* pt);
    void SectoReinit();
    void PauseAll(OBJ* except);
    void PauseApply(long flag);
    void CallCallbackOnObjects(unsigned long id);
    void UpdateRenderSecto();
    void OBJAllWarnSectoChanged();
    void* pt_GetActiverRenderParams(unsigned long i);
    void UpdateObjectsSecto();
};

// ---- 8006D3F0 (unnamed; R4 ViD::Reinit): reset the pause counters, cancel a pending async load, then re-init
// the sector lists, the engine services and the K3D render root ----
extern "C" void fn_800D0AC0();
extern "C" void fn_80024D8C();
extern "C" void fn_80082A28(void* universe);
extern "C" void fn_8006C02C(void* universe);
extern "C" void fn_801BDDA4(void* self);
extern "C" void* fn_8038FAE0();
extern "C" void fn_80020684();
extern "C" void fn_80025170(void* p);
extern "C" void fn_8006D154(void* self);
extern "C" void fn_800AE634();
struct Svc801B_Base_ { char p00[0x10]; };
class Svc801B_ : public Svc801B_Base_ {   // vptr at +0x10 (after the non-virtual base data)
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();                     // vtable +0x10
};
extern "C" Svc801B_* fn_801B0F9C();
void SCR_ComReinit();
void IO_Reinit();
extern char gs_MeshReaper[0x48];

extern "C" void fn_8006D3F0(ViD* self) {
    unsigned long j;
    VFLD(unsigned long, self, 0x9CC4) = 0;
    VFLD(unsigned long, self, 0x9CC8) = 0;
    VFLD(unsigned long, self, 0x9CCC) = 0;
    if (self->b_LoadList_HasAsync()) {
        if (VFLD(unsigned long, self, 0x202C) != 0) {
            self->LoadList_Cancel(0);
        } else {
            fn_8006D598("[ViD]ERR4013: Request cancelling an asynchronous loading that is not a preloading: ignored.\n");
            return;
        }
    }
    self->SectoReinit();
    fn_800D0AC0();
    SCR_ComReinit();
    fn_80024D8C();
    IO_Reinit();
    fn_80082A28(self);
    fn_8006C02C(self);
    fn_801BDDA4(lbl_8054E004);
    ((IO_Snd_*)fn_8038FAE0())->v3();
    self->ReinitRayCastOptim();
    fn_80020684();
    self->ClearListDirty();
    self->DelAllCallback();
    fn_80025170((char*)self + 0x40D0);
    fn_8006D154(self);
    self->ClearCamFXLists();
    fn_800AE634();
    *(unsigned long*)(gs_MeshReaper + 0x44) = 0;
    VFLD(unsigned long, self, 0x9A14) = 0;
    VFLD(unsigned long, self, 0x779C) = 0;
    VFLD(unsigned long, self, 0x9C18) = 0;
    VFLD(unsigned long, self, 0x40B4) = 0;
    VFLD(unsigned char, self, 0x40B8) = 0;
    VFLD(unsigned long, self, 0x77A8) = 0;
    VFLD(unsigned long, self, 0x77A4) = 0;
    VFLD(float, self, 0x41C8) = 0.0f;
    VFLD(float, self, 0x2058) = self->v6();
    VFLD(unsigned long, self, 0x205C) = 1;
    for (j = 0; j < VFLD(unsigned long, self, 0x10); j++) {
        if (*(WOR**)((char*)self + j * 4 + 0x18) != 0) {
            (*(WOR**)((char*)self + j * 4 + 0x18))->Reinit();
            (*(WOR**)((char*)self + j * 4 + 0x18))->AfterReinitPass();
        }
    }
    ((K3D*)lbl_8054E178)->Reinit();
    fn_801B0F9C()->v2();
}

// ---- 8006D598: empty variadic function (only the vararg register save prologue) ----
extern "C" void fn_8006D598(...) {}

// ---- 8006D5E8 SectoUpdateOneObj ----
void ViD::SectoUpdateOneObj(OBJ* o) {
    o->UpdateSecto();
    o->UpdateRenderState(2);
}

// ---- 8006D624 SectoK3DPortal: fills a K3D_Portal_Desc (0x10 bytes) from a WOR portal ----
struct K3D_Portal_Desc {
    short type;                      // +0x0 = 4
    char p02[2];
    char* data;                      // +0x4 = portal + 0x4C
    unsigned short a;                // +0x8 = portal +0x44 (low half)
    unsigned short b;                // +0xA = portal +0x48 (low half)
    long c;                          // +0xC = (portal +0x7C & 8) != 0
};

void ViD::SectoK3DPortal(K3D_Portal_Desc& d, WOR_tt_OnePortal* p) {
    char* pp = (char*)p;
    memset(&d, 0, 0x10);
    d.type = 4;
    d.data = pp + 0x4C;
    d.c = (*(unsigned long*)(pp + 0x7C) & 8) != 0;
    d.a = (unsigned short)*(unsigned long*)(pp + 0x44);
    d.b = (unsigned short)*(unsigned long*)(pp + 0x48);
}

// ---- 8006D69C UpdateRenderSecto: push every sector's type, object list, bounding volume and flags to the scene ----
void ViD::UpdateRenderSecto() {
    unsigned long i;
    unsigned long k;
    unsigned long n;
    unsigned long buf[0x40];
    ViD_SectoData_* d_ = (ViD_SectoData_*)this;
    lbl_8054E090->scene->SetNbrSectors(0x100);
    for (i = 0; i < 0x100; i++) {
        char* sp = d_->sectors[i];
        if (sp != 0) {
            char* s = *(char**)(sp + 0x48) + i * 0x2C8;
            switch (VFLD(unsigned char, s, 0x2B1)) {
            default:
                lbl_8054E090->scene->SetSectorTypeSimple(i);
                break;
            case 1:
                lbl_8054E090->scene->SetSectorTypeGrid(i, *(K3D_Sector_Grid_Desc*)(s + 0x2B8));
                break;
            case 2:
                lbl_8054E090->scene->SetSectorTypeKDTree(i, *(K3D_Sector_KDTree_Desc*)(s + 0x2C4));
                break;
            }
        }
    }
    for (i = 0; i < 0x100; i++) {
        char* sp = d_->sectors[i];
        if (sp != 0) {
            char* s = *(char**)(sp + 0x48) + i * 0x2C8;
            n = 0;
            for (k = 0; k < 0x40; k++) {
                unsigned long v = ((unsigned long*)(s + 0x44))[k];
                if (v != 0) {
                    buf[n++] = v;
                }
            }
            lbl_8054E090->scene->SetSectorVis(i, buf, n);
            switch (VFLD(unsigned char, s, 0x2B2)) {
            default:
                lbl_8054E090->scene->SetSectorBV_AABox(i, *(MTH_tt_Vector3*)(s + 0x258), *(MTH_tt_Vector3*)(s + 0x264));
                break;
            case 1:
                lbl_8054E090->scene->SetSectorBV_Convex(i, 8, (MTH_tt_Vector3*)(s + 0x24C));
                break;
            case 2:
                lbl_8054E090->scene->SetSectorBV_OOBox(i, *(MTH_tt_Matrix44*)(s + 0x270), *(MTH_tt_Vector3*)(s + 0x258),
                                                       *(MTH_tt_Vector3*)(s + 0x264));
                break;
            }
            lbl_8054E090->scene->SetSectorMask(i, (unsigned char)(1 << VFLD(unsigned char, s, 0x2B0)));
            lbl_8054E090->scene->SetSectorOcclPerInst(i, (VFLD(unsigned long, s, 0x40) & 0x20) == 0);
            lbl_8054E090->scene->SetSectorBVUsage(i, (VFLD(unsigned long, s, 0x40) & 0x40) != 0,
                                                  (VFLD(unsigned long, s, 0x40) & 0x80) != 0);
            lbl_8054E090->scene->SetSectorInvisible(i, 0);
        }
    }
    for (i = 0; i < d_->nlists; i++) {
        if (d_->lists[i] != 0 && d_->lists[i]->x54 != 0 && d_->lists[i]->x54->p24 != 0) {
            ViD_tt_SectoX_* x = d_->lists[i]->x54;
            fn_8021DB64(lbl_8054E090->scene, x->p24, fn_8006D108(x->p18, 1, 1));
        }
    }
    lbl_8054E090->scene->DoSectoPreprocess();
    for (i = 0; i < d_->nlists; i++) {
        if (d_->lists[i] != 0) {
            for (k = 0; k < d_->lists[i]->nrecs; k++) {
                char* rec = d_->lists[i]->recs + k * 0x84;
                K3D_Portal_Desc d;
                SectoK3DPortal(d, (WOR_tt_OnePortal*)rec);
                VFLD(unsigned long, rec, 0x80) = (unsigned short)lbl_8054E090->scene->u16_AddPortal(d);
            }
        }
    }
    UpdateObjectsSecto();
    fn_80079BBC(this);
}

// ---- 8006D9E4 AddRemoveSectorApply: add/remove (flag) the sector and its 0x40 neighbour sectors ----
// The "all sectors" branch (sec == 0x100) is dead code in the original too: the bge test returns first.
void ViD::AddRemoveSectorApply(unsigned long sec, long flag) {
    unsigned long k;
    if (sec == 0) {
        return;
    }
    if (sec >= 0x100) {
        return;
    }
    if (sec == 0x100) {
        for (k = 0; k < 0x100; k++) {
            char* sp = ((ViD_SectoData_*)this)->sectors[k];
            if (sp != 0) {
                if (flag == 1 || VFLD(unsigned long, *(char**)(sp + 0x48) + k * 0x2C8, 0x244) != 0) {
                    WOR_tt_OneSecto_* s = (WOR_tt_OneSecto_*)(*(char**)(sp + 0x48) + k * 0x2C8);
                    s->u32_AddCptActif(flag);
                }
            }
        }
    } else {
        char* sp = ((char**)((char*)this + 0x8600))[sec];
        if (sp != 0) {
            WOR_tt_OneSecto_* s = (WOR_tt_OneSecto_*)(*(char**)(sp + 0x48) + sec * 0x2C8);
            s->u32_AddCptActif(flag);
            for (k = 0; k < 0x40; k++) {
                unsigned long nb = ((unsigned long*)((char*)s + 0x144))[k];
                char* np = ((ViD_SectoData_*)this)->sectors[nb];
                if (np != 0) {
                    WOR_tt_OneSecto_* ns = (WOR_tt_OneSecto_*)(*(char**)(np + 0x48) + nb * 0x2C8);
                    ns->u32_AddCptActif(flag);
                }
            }
        }
    }
}

// ---- 8006DB04 (unnamed): set the invisible flag of sectors [idx, idx+1) (or all 256 when idx == 0x100);
// sectors that are not loaded are skipped (no scene call either) ----
extern "C" void fn_8006DB04(void* self, unsigned long idx, unsigned long flag) {
    unsigned long i;
    unsigned long end;
    char* base = (char*)self;
    if (idx == 0x100) {
        i = 0;
        end = 0x100;
    } else {
        i = idx;
        end = idx + 1;
    }
    for (; i < end; i++) {
        char* sec = ((ViD_SectoData_*)base)->sectors[i];
        if (sec != 0) {
            fn_8011F374(*(char**)(sec + 0x48) + i * 0x2C8, (unsigned char)flag);
            lbl_8054E090->scene->SetSectorInvisible(i, flag);
        }
    }
}

// ---- 8006DBA4 (unnamed): set/clear bit 0x8 of a sector record found by key, then the scene call ----
extern "C" void fn_8006DBA4(void* self, unsigned long key, unsigned long flag) {
    char* r = (char*)fn_8006DC70(self, key);
    if (r != 0) {
        if (flag != 0) {
            *(unsigned long*)(r + 0x7C) |= 8;
        } else {
            *(unsigned long*)(r + 0x7C) &= ~8UL;
        }
        unsigned long id = *(unsigned long*)(r + 0x80);
        fn_8021D220(lbl_8054E090->scene, (unsigned short)id, flag);
    }
}

// ---- 8006DC14 (unnamed): returns 0 ----
extern "C" long fn_8006DC14(void* a, void* b, void* c, float d) { return 0; }

// ---- 8006DC1C (unnamed): first sector id covering a point, or 0x100 ----
extern "C" long fn_8006DC1C(void* self, MTH_tt_Vector3* pt) {
    unsigned short out[10];
    unsigned long n;
    lbl_8054E090->scene->ComputeSectorListFromPoint(0xFF, *pt, 10, out, n);
    if (n != 0) {
        return out[0];
    }
    return 0x100;
}

// ---- 8006DC70 (unnamed): last record with key == key among all sector lists (0 if none) ----
extern "C" void* fn_8006DC70(void* self, unsigned long key) {
    ViD_SectoData_* d_ = (ViD_SectoData_*)self;
    unsigned long i;
    char* found = 0;
    unsigned long j;
    for (i = 0; i < d_->nlists; i++) {
        if (d_->lists[i] != 0) {
            for (j = 0; j < d_->lists[i]->nrecs; j++) {
                char* r = d_->lists[i]->recs + j * 0x84;
                if (*(unsigned long*)(r + 0x40) == key) {
                    found = r;
                    break;
                }
            }
        }
    }
    return found;
}

// ---- 8006DCE8 UpdateSectorApply: move the cached sector (*cur) to the sector under pt ----
void ViD::UpdateSectorApply(unsigned long* cur, MTH_tt_Vector3* pt) {
    unsigned long n;
    unsigned short out[10];
    lbl_8054E090->scene->ComputeSectorListFromPoint(0xFF, *pt, 10, out, n);
    unsigned long sec = (n != 0) ? out[0] : 0x100;
    if (((ViD_SectoData_*)this)->sectoForce != 0 || sec != *cur) {
        VFLD(unsigned long, this, 0x8A0C) = 0;      // same field; the second access form makes the addis repeat
        AddRemoveSectorApply(*cur, -1);
        AddRemoveSectorApply(sec, 1);
        *cur = sec;
    }
}

// ---- 8006DD94 SectoReinit ----
void ViD::SectoReinit() {
    unsigned long i;
    unsigned long j;
    unsigned long k;
    for (i = 0; i < 0x100; i++) {
        char* sp = ((ViD_SectoData_*)this)->sectors[i];
        if (sp != 0) {
            WOR_tt_OneSecto_* s = (WOR_tt_OneSecto_*)(*(char**)(sp + 0x48) + i * 0x2C8);
            s->ResetCptActifAndInactivatedValues(0);
        }
    }
    for (j = 0; j < ((ViD_SectoData_*)this)->nlists; j++) {
        if (((ViD_SectoData_*)this)->lists[j] != 0) {
            for (k = 0; k < ((ViD_SectoData_*)this)->lists[j]->nrecs; k++) {
                VFLD(unsigned long, ((ViD_SectoData_*)this)->lists[j]->recs + k * 0x84, 0x7C) |= 8;
            }
        }
    }
    lbl_8054DD84->OBJAllWarnSectoChanged();
    UpdateRenderSecto();
}

// ---- 8006DE78 PauseAll: flag every object except 'except' as paused, then the service call ----
void ViD::PauseAll(OBJ* except) {
    unsigned long i;
    unsigned long n = VFLD(unsigned long, lbl_8054DD84, 0x40C8);
    for (i = 0; i < n; i++) {
        OBJ* o = fn_80006A9C(lbl_8054DD84, i);
        if (o != 0 && o != except) {
            VFLD(unsigned long, o, 0x18) |= 0x100;
        }
    }
    lbl_8054E004->v8(6, except);
    VFLD(unsigned long, lbl_8054DD84, 0x9CCC) = 1;
    IO_JOystickStopRumble();
}

// ---- 8006DF14 (unnamed): UnPauseAll ----
extern "C" void fn_8006DF14(void* self) {
    unsigned long i;
    unsigned long n = VFLD(unsigned long, lbl_8054DD84, 0x40C8);
    for (i = 0; i < n; i++) {
        OBJ* o = fn_80006A9C(lbl_8054DD84, i);
        if (o != 0) {
            VFLD(unsigned long, o, 0x18) &= ~0x100UL;
        }
    }
    lbl_8054E004->v8(7, 0);
    VFLD(unsigned long, lbl_8054DD84, 0x9CCC) = 0;
}

// ---- 8006DFA0 PauseApply(flag): set the 0x100000 / 0x200000 pause bits on objects with the matching flag clear ----
void ViD::PauseApply(long flag) {
    unsigned long i;
    unsigned long n = VFLD(unsigned long, lbl_8054DD84, 0x40C8);
    for (i = 0; i < n; i++) {
        OBJ* o = fn_80006A9C(lbl_8054DD84, i);
        if (o != 0) {
            if (flag == 0) {
                if ((VFLD(unsigned long, o, 0x14) & 0x4000) == 0) {
                    VFLD(unsigned long, o, 0x18) |= 0x100000;
                }
            } else {
                if ((VFLD(unsigned long, o, 0x14) & 0x8000) == 0) {
                    VFLD(unsigned long, o, 0x18) |= 0x200000;
                }
            }
        }
    }
    IO_Snd_* snd = lbl_8054E004;
    long mode = 0;
    if (flag != 0) {
        mode = 2;
    }
    snd->v8(mode, 0);
    *(unsigned long*)(lbl_8054E178 + 0x20000 - 0x5540) = 1;
    *(unsigned long*)((char*)lbl_8054DD84 + 0x10000 - 0x633C + flag * 4) = 1;
    IO_JOystickStopRumble();
}

// ---- 8006E08C (unnamed): UnPauseApply(flag): clear the pause bits set by PauseApply ----
extern "C" void fn_8006E08C(void* self, long flag) {
    unsigned long i;
    unsigned long n = VFLD(unsigned long, lbl_8054DD84, 0x40C8);
    for (i = 0; i < n; i++) {
        OBJ* o = fn_80006A9C(lbl_8054DD84, i);
        if (o != 0) {
            if (flag == 0) {
                VFLD(unsigned long, o, 0x18) &= ~0x100000UL;
            } else {
                VFLD(unsigned long, o, 0x18) &= ~0x200000UL;
            }
        }
    }
    IO_Snd_* snd = lbl_8054E004;
    long mode = 1;
    if (flag != 0) {
        mode = 3;
    }
    snd->v8(mode, 0);
    *(unsigned long*)((char*)lbl_8054DD84 + 0x10000 - 0x633C + flag * 4) = 0;
    *(unsigned long*)(lbl_8054E178 + 0x20000 - 0x5540) = 0;
}

// ---- 8006E154 CallCallbackOnObjects(id): OBJ::CallCallback(id, 0) on every object ----
void ViD::CallCallbackOnObjects(unsigned long id) {
    unsigned long i;
    unsigned long n = VFLD(unsigned long, lbl_8054DD84, 0x40C8);
    for (i = 0; i < n; i++) {
        OBJ* o = fn_80006A9C(lbl_8054DD84, i);
        if (o != 0) {
            o->CallCallback(id, 0);
        }
    }
}

// ---- 8006E1B8 (unnamed): store a 32-bit value into the active render params (code 0x64/0x65/0x66/0x6E) ----
extern "C" void fn_8006E1B8(void* self, long code, void* p) {
    long v = fn_80026B40(p);
    switch (code) {
    case 0x64:
        VFLD(long, lbl_8054DD84->pt_GetActiverRenderParams(1), 0x4) = v;
        break;
    case 0x65:
        VFLD(long, lbl_8054DD84->pt_GetActiverRenderParams(1), 0x8) = v;
        break;
    case 0x66:
        VFLD(long, lbl_8054DD84->pt_GetActiverRenderParams(1), 0xC) = v;
        break;
    case 0x6E:
        VFLD(long, lbl_8054DD84->pt_GetActiverRenderParams(1), 0x44) = v;
        break;
    }
}

// ---- 8006E25C (unnamed): store a float into the active render params (code 0x64/0x65/0x66) ----
extern "C" void fn_8006E25C(void* self, long code, float v) {
    switch (code) {
    case 0x64:
        VFLD(float, lbl_8054DD84->pt_GetActiverRenderParams(1), 0x3C) = v;
        break;
    case 0x65:
        VFLD(float, lbl_8054DD84->pt_GetActiverRenderParams(1), 0x40) = v;
        break;
    case 0x66:
        VFLD(float, lbl_8054DD84->pt_GetActiverRenderParams(1), 0x48) = v;
        break;
    }
}

// ---- 8006E2D8 (unnamed): empty ----
extern "C" void fn_8006E2D8() {}

// ---- 8006E2DC __ct__3ViDFv: ViD constructor (vptr store, then zero/construct every member in address order) ----
extern "C" void fn_80025028(void* p);
extern "C" void fn_80025044(void* p);
extern "C" void __construct_array(void* p, void (*ctor)(void*), void (*dtor)(void*), unsigned long size, unsigned long count);
extern "C" void __ct__11ViD_tt_ViewFv(void* p);
extern "C" void __dt__11ViD_tt_ViewFv(void* p);
extern "C" void __ct__5BIG_SFv(void* p);
extern "C" void fn_801ABCB4(void* p);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long tag);
void TOO_VecSet(MTH_tt_Vector3* v, float f);
struct ViD_Flags24 { unsigned long hi : 24; unsigned long lo : 8; };
struct ViD_Init3 { unsigned long v[3]; };     // copied inline as one struct (lwz/stw interleaved)
extern ViD_Init3 lbl_8042DF28;
extern char lbl_80449B18[0x10];
extern unsigned long lbl_8054DD8C;
extern unsigned long lbl_8054DD90;
extern float lbl_8054F178;
extern float lbl_8054F570;
extern void* lbl_8054DD80;
extern char lbl_804A807C[0x100];
static void TOO_ctor_thunk(void* p);
static void TOO_dtor_thunk(void* p);

// NONMATCHING: 99.7% logic and order verified; the TOOvector element ctor/dtor passed to __construct_array (and called
// at +0x7120/+0x7130) are the thunks TOO_ctor_thunk/TOO_dtor_thunk instead of __ct__/__dt__21TOOvector<P3OBJ,Ul,0> (no way
// to name a template ctor without the real ViD member layout); two stores before the memset are scheduled in swapped order
ViD::ViD() {
    fn_801ABCB4((char*)this + 0x4074);
    fn_80025028((char*)this + 0x40BC);
    fn_80025028((char*)this + 0x40D0);
    fn_80025028((char*)this + 0x40E4);
    fn_80025028((char*)this + 0x40F8);
    fn_80025028((char*)this + 0x4110);
    fn_80025028((char*)this + 0x4124);
    fn_80025028((char*)this + 0x4138);
    fn_80025028((char*)this + 0x414C);
    fn_80025028((char*)this + 0x4160);
    fn_80025028((char*)this + 0x4174);
    fn_80025028((char*)this + 0x4188);
    fn_80025028((char*)this + 0x419C);
    fn_80025028((char*)this + 0x41B0);
    fn_80025028((char*)this + 0x41D0);
    __construct_array((char*)this + 0x41E4, fn_80025028, fn_80025044, 0x14, 0x40);
    __construct_array((char*)this + 0x46E4, fn_80025028, fn_80025044, 0x14, 0x40);
    VFLD(unsigned long, this, 0x4BE4) = 0;
    VFLD(unsigned long, this, 0x4BE8) = 0;
    VFLD(unsigned long, this, 0x4BEC) = 0;
    fn_80025028((char*)this + 0x4C04);
    fn_80025028((char*)this + 0x4C18);
    fn_80025028((char*)this + 0x4C2C);
    fn_80025028((char*)this + 0x4C40);
    __construct_array((char*)this + 0x4C54, TOO_ctor_thunk, TOO_dtor_thunk, 0xC, 0x10);
    VFLD(unsigned long, this, 0x6D28) = 0;
    VFLD(unsigned long, this, 0x6D2C) = 0;
    VFLD(unsigned long, this, 0x6D30) = 0;
    {
        ViD_Flags24* w = (ViD_Flags24*)((char*)this + 0x6D60);
        do {
            w->hi = 0;
            w->lo = 0;
            w++;
        } while (w < (ViD_Flags24*)((char*)this + 0x6DD8));
    }
    VFLD(unsigned long, this, 0x6D50) = 4;
    VFLD(unsigned long, this, 0x6D54) = 0;
    VFLD(float, this, 0x6D58) = 0.0f;
    TOO_VecSet((MTH_tt_Vector3*)((char*)this + 0x6D38), -3.4028235e38f);
    TOO_VecSet((MTH_tt_Vector3*)((char*)this + 0x6D44), 3.4028235e38f);
    TOO_ctor_thunk((char*)this + 0x7120);
    VFLD(long, this, 0x712C) = -1;
    TOO_ctor_thunk((char*)this + 0x7130);
    __construct_array((char*)this + 0x77B4, __ct__11ViD_tt_ViewFv, __dt__11ViD_tt_ViewFv, 0xA4, 5);
    VFLD(unsigned long, this, 0x2028) = 0;
    VFLD(unsigned long, this, 0x2030) = 0;
    VFLD(float, this, 0x2058) = 0.0f;
    VFLD(unsigned long, this, 0x4060) = 0;
    VFLD(unsigned long, this, 0x85FC) = 0;
    VFLD(unsigned long, this, 0x85F8) = 0;
    VFLD(unsigned long, this, 0x85E4) = 0;
    VFLD(unsigned long, this, 0x85E0) = 0;
    VFLD(unsigned long, this, 0x77B0) = 0;
    VFLD(unsigned long, this, 0x6D20) = 0;
    VFLD(unsigned long, this, 0x4BF0) = 0;
    VFLD(unsigned char, this, 0x40B9) = 0;
    VFLD(unsigned long, this, 0x4064) = 0;
    VFLD(unsigned long, this, 0x410C) = 0;
    VFLD(unsigned long, this, 0x409C) = 0;
    VFLD(unsigned long, this, 0x4098) = 0;
    VFLD(unsigned long, this, 0x4094) = 0;
    VFLD(unsigned long, this, 0x4070) = 0;
    VFLD(unsigned long, this, 0x406C) = 0;
    VFLD(unsigned long, this, 0x4068) = 0;
    VFLD(unsigned long, this, 0x203C) = 0;
    VFLD(unsigned long, this, 0x2034) = 0;
    VFLD(unsigned long, this, 0x2024) = 0;
    VFLD(unsigned long, this, 0x2020) = 0;
    VFLD(float, this, 0x201C) = 0.0f;
    memset((char*)this + 0x2060, 0, 0x2000);
    memset((char*)this + 0x7148, 0, 0x640);
    memset((char*)this + 0x8A14, 0, 0x1000);
    memset((char*)this + 0x9B18, 0, 0x100);
    VFLD(unsigned long, this, 0x4) = 3;
    VFLD(unsigned long, this, 0x8A0C) = 0;
    VFLD(float, this, 0x41C4) = 0.0f;
    VFLD(float, this, 0x41C8) = 0.0f;
    VFLD(unsigned long, this, 0x41CC) = 4;
    VFLD(unsigned long, this, 0x77A0) = 0;
    VFLD(unsigned long, this, 0x779C) = 0;
    VFLD(unsigned long, this, 0x8) = 0;
    VFLD(unsigned long, this, 0x7140) = 1;
    VFLD(unsigned long, this, 0x7144) = 1;
    VFLD(unsigned long, this, 0x8A10) = 0;
    VFLD(unsigned long, this, 0x40AC) = 0;
    VFLD(unsigned long, this, 0x40B0) = 0;
    fn_8006C02C(this);
    memset((char*)this + 0x9A18, 0, 0x100);
    VFLD(unsigned long, this, 0x40B4) = 0;
    VFLD(unsigned long, this, 0x9C18) = 0;
    VFLD(unsigned char, this, 0x40B8) = 0;
    VFLD(unsigned long, this, 0x77A8) = 0;
    VFLD(unsigned long, this, 0x77A4) = 0;
    memset((char*)this + 0x4D14, 0, 0x200C);
    VFLD(unsigned long, this, 0x6D18) = 1;
    *(unsigned long*)(gs_MeshReaper + 0x44) = 0;
    VFLD(unsigned long, this, 0x2018) = 0;
    VFLD(unsigned long, this, 0x2040) = 0x32;
    VFLD(unsigned long, this, 0x202C) = 0;
    VFLD(unsigned long, this, 0x2038) = 0;
    VFLD(unsigned long, this, 0x2044) = 1;
    VFLD(unsigned long, this, 0x2048) = 2;
    *(ViD_Init3*)((char*)this + 0x204C) = lbl_8042DF28;
    VFLD(unsigned long, this, 0x77AC) = 0;
    VFLD(unsigned long, this, 0x85E8) = 0;
    VFLD(unsigned long, this, 0x85EC) = 0;
    VFLD(unsigned long, this, 0x85F0) = 0;
    VFLD(unsigned long, this, 0x85F4) = 0;
    lbl_8054DD8C = 0;
    lbl_8054DD90 = 0;
    VFLD(unsigned long, this, 0xC) = 0;
    VFLD(unsigned long, this, 0x10) = 0;
    VFLD(unsigned long, this, 0x14) = 0;
    VFLD(unsigned long, this, 0x40A4) = 0;
    memset((char*)this + 0x18, 0, 0x2000);
    memset((char*)this + 0x8600, 0, 0x400);
    VFLD(unsigned long, this, 0x8A00) = 0;
    VFLD(unsigned long, this, 0x8A04) = 0;
    VFLD(unsigned long, this, 0x8A08) = 0;
    fn_80082A28(this);
    VFLD(unsigned long, this, 0x6D24) = 0;
    VFLD(unsigned long, this, 0x9CBC) = 0;
    VFLD(unsigned long, this, 0x9A14) = 0;
    InitVersionInfo();
    VFLD(unsigned long, this, 0x9CB4) = 0;
    VFLD(unsigned long, this, 0x9CB8) = 0;
    VFLD(unsigned long, this, 0x4BF4) = 0;
    VFLD(float, this, 0x4C00) = 0.0f;
    VFLD(float, this, 0x4BFC) = 0.0f;
    VFLD(float, this, 0x4BF8) = 0.0f;
    {
        char* temp;
        temp = (char*)fn_800400DC(lbl_804A807C, 0x1A44, VFLD(unsigned long, fn_80007368(lbl_804A807C), 0x24));
        if (temp != 0) {
            __ct__5BIG_SFv(temp);
            *(void**)temp = lbl_80449B18;
            VFLD(unsigned long, temp, 0x1A40) = 0;
            memset(temp + 0x1978, 0, 0xC8);
        }
        lbl_8054DD80 = temp;
    }
    VFLD(unsigned long, this, 0x9CC4) = 0;
    VFLD(unsigned long, this, 0x9CC8) = 0;
    VFLD(unsigned long, this, 0x9CCC) = 0;
}

// ---- TOOvector<OBJ*, unsigned long, 0> (8006E754 ctor, 8006E768 dtor, 8006E7C0 Destroy) ----
extern char lbl_804A807C[0x100];                 // engine heap
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);

template <class T, class U, int N>
class TOOvector {
public:
    T* data;                                    // +0x00
    U count;                                    // +0x04
    U max;                                      // +0x08
    TOOvector();
    ~TOOvector();
    void Destroy();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

template <> TOOvector<OBJ*, unsigned long, 0>::TOOvector() {
    data = 0;
    count = 0;
    max = 0;
}

template <> TOOvector<OBJ*, unsigned long, 0>::~TOOvector() {
    Destroy();
}

template <> void TOOvector<OBJ*, unsigned long, 0>::Destroy() {
    if (max != 0) {
        if (count != 0) {
            count = 0;
        }
        data = (OBJ**)fn_800404E8(lbl_804A807C, data, 0);
        max = 0;
    }
    data = 0;
}

static void TOO_ctor_thunk(void* p) {
    TOOvector<OBJ*, unsigned long, 0>* t = (TOOvector<OBJ*, unsigned long, 0>*)p;
    t->data = 0;
    t->count = 0;
    t->max = 0;
}

static void TOO_dtor_thunk(void* p) {
    ((TOOvector<OBJ*, unsigned long, 0>*)p)->Destroy();
}
