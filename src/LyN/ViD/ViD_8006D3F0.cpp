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
#define VID_SECTOR(p, i) (*(char**)((char*)(p) + 0x8600 + (i) * 4))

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

class ViD {
public:
    void Reinit();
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
    unsigned long j;
    unsigned long n;
    unsigned long buf[0x40];
    lbl_8054E090->scene->SetNbrSectors(0x100);
    for (i = 0; i < 0x100; i++) {
        char* sp = VID_SECTOR(this, i);
        if (sp != 0) {
            char* s = *(char**)(sp + 0x48) + i * 0x2C8;
            unsigned char t = VFLD(unsigned char, s, 0x2B1);
            if (t == 1) {
                lbl_8054E090->scene->SetSectorTypeGrid(i, *(K3D_Sector_Grid_Desc*)(s + 0x2B8));
            } else if (t == 2) {
                lbl_8054E090->scene->SetSectorTypeKDTree(i, *(K3D_Sector_KDTree_Desc*)(s + 0x2C4));
            } else {
                lbl_8054E090->scene->SetSectorTypeSimple(i);
            }
        }
    }
    for (i = 0; i < 0x100; i++) {
        char* sp = VID_SECTOR(this, i);
        if (sp != 0) {
            char* s = *(char**)(sp + 0x48) + i * 0x2C8;
            n = 0;
            for (k = 0; k < 0x40; k++) {
                unsigned long v = VFLD(unsigned long, s, 0x44 + k * 4);
                if (v != 0) {
                    buf[n] = v;
                    n++;
                }
            }
            lbl_8054E090->scene->SetSectorVis(i, buf, n);
            unsigned char bt = VFLD(unsigned char, s, 0x2B2);
            if (bt == 1) {
                lbl_8054E090->scene->SetSectorBV_Convex(i, 8, (MTH_tt_Vector3*)(s + 0x24C));
            } else if (bt == 2) {
                lbl_8054E090->scene->SetSectorBV_OOBox(i, *(MTH_tt_Matrix44*)(s + 0x270), *(MTH_tt_Vector3*)(s + 0x258),
                                                       *(MTH_tt_Vector3*)(s + 0x264));
            } else {
                lbl_8054E090->scene->SetSectorBV_AABox(i, *(MTH_tt_Vector3*)(s + 0x258), *(MTH_tt_Vector3*)(s + 0x264));
            }
            unsigned char sh = VFLD(unsigned char, s, 0x2B0);
            lbl_8054E090->scene->SetSectorMask(i, (unsigned char)(1 << sh));
            unsigned long f = VFLD(unsigned long, s, 0x40);
            lbl_8054E090->scene->SetSectorOcclPerInst(i, (f & 0x20) == 0);
            lbl_8054E090->scene->SetSectorBVUsage(i, (f & 0x40) != 0, (f & 0x80) != 0);
            lbl_8054E090->scene->SetSectorInvisible(i, 0);
        }
    }
    for (j = 0; j < VFLD(unsigned long, this, 0x10); j++) {
        ViD_tt_Secto_* list = *(ViD_tt_Secto_**)((char*)this + 0x18 + j * 4);
        if (list != 0) {
            ViD_tt_SectoX_* x = list->x54;
            if (x != 0 && x->p24 != 0) {
                void* bv = fn_8006D108(x->p18, 1, 1);
                fn_8021DB64(lbl_8054E090->scene, x->p24, bv);
            }
        }
    }
    lbl_8054E090->scene->DoSectoPreprocess();
    for (j = 0; j < VFLD(unsigned long, this, 0x10); j++) {
        ViD_tt_Secto_* list = *(ViD_tt_Secto_**)((char*)this + 0x18 + j * 4);
        if (list != 0) {
            for (k = 0; k < list->nrecs; k++) {
                char* rec = list->recs + k * 0x84;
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
            char* sp = VID_SECTOR(this, k);
            if (sp != 0) {
                WOR_tt_OneSecto_* s = (WOR_tt_OneSecto_*)(*(char**)(sp + 0x48) + k * 0x2C8);
                if (flag == 1 || VFLD(unsigned long, s, 0x244) != 0) {
                    s->u32_AddCptActif(flag);
                }
            }
        }
    } else {
        char* sp = VID_SECTOR(this, sec);
        if (sp != 0) {
            WOR_tt_OneSecto_* s = (WOR_tt_OneSecto_*)(*(char**)(sp + 0x48) + sec * 0x2C8);
            s->u32_AddCptActif(flag);
            for (k = 0; k < 0x40; k++) {
                unsigned long nb = VFLD(unsigned long, s, 0x144 + k * 4);
                char* np = VID_SECTOR(this, nb);
                if (np != 0) {
                    WOR_tt_OneSecto_* ns = (WOR_tt_OneSecto_*)(*(char**)(np + 0x48) + nb * 0x2C8);
                    ns->u32_AddCptActif(flag);
                }
            }
        }
    }
}

// ---- 8006DB04 (unnamed): set the invisible flag of sectors [idx, idx+1) (or all 256 when idx == 0x100) ----
extern "C" void fn_8006DB04(void* self, unsigned long idx, unsigned long flag) {
    unsigned long off;
    unsigned long rec;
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
    off = i * 0x2C8;
    rec = i * 4;
    for (; i < end; i++) {
        char* sec = *(char**)(base + rec + 0x8600);
        if (sec != 0) {
            fn_8011F374(*(char**)(sec + 0x48) + off, (unsigned char)flag);
        }
        lbl_8054E090->scene->SetSectorInvisible(i, flag);
        off += 0x2C8;
        rec += 4;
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
    char* base = (char*)self;
    unsigned long n = *(unsigned long*)(base + 0x10);
    char* found = 0;
    unsigned long i = 0;
    unsigned long k = 0;
    for (; i < n; i++, k += 4) {
        ViD_tt_Secto_* s = *(ViD_tt_Secto_**)(base + 0x18 + k);
        if (s != 0) {
            unsigned long off = 0;
            unsigned long j;
            for (j = 0; j < s->nrecs; j++) {
                if (*(unsigned long*)(s->recs + off + 0x40) == key) {
                    found = s->recs + off;
                    break;
                }
                off += 0x84;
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
    if (VFLD(unsigned long, this, 0x8A0C) != 0 || sec != *cur) {
        VFLD(unsigned long, this, 0x8A0C) = 0;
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
        char* sp = VID_SECTOR(this, i);
        if (sp != 0) {
            WOR_tt_OneSecto_* s = (WOR_tt_OneSecto_*)(*(char**)(sp + 0x48) + i * 0x2C8);
            s->ResetCptActifAndInactivatedValues(0);
        }
    }
    for (j = 0; j < VFLD(unsigned long, this, 0x10); j++) {
        ViD_tt_Secto_* list = *(ViD_tt_Secto_**)((char*)this + 0x18 + j * 4);
        if (list != 0) {
            for (k = 0; k < list->nrecs; k++) {
                VFLD(unsigned long, list->recs + k * 0x84, 0x7C) |= 8;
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
