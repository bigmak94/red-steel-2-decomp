// SLib aux-user / aux-user-instance / insert (dirmic) / micro-insert functions of packet D0342:
// engine 0x801DDD6C-0x801DFAC4 (sound library, R4 names SLib_aux_user, SLib_aux_user_instance,
// SLib_insert_dirmic, SLib_insert_instance_dirmic).
// Layouts (raw offsets, verified against the asm):
//   SLib_aux_user (0x1C bytes): +0x00 word, +0x04 flags (low byte = mode, 0xF000 = store type,
//       0x80000000/0x40000000/0x20000000/0x10000000 = clamp/wrap/stop/loop, see ConvertYMode),
//       +0x08 MTH_tt_Curve*, +0x0C/+0x10/+0x14 floats, +0x18 store offset.
//   SLib_aux_user_instance (0x10 bytes): +0x00 user, +0x04 float time, +0x08 float value, +0x0C state
//       (0 idle, 1 playing, 2 ramping, 3 done, 4 stopped by flag).
//   SLib_insert_dirmic (0x0C): vptr, short +4 = 1, short +6 = 0x1B, +8 word.
//   SLib_insert_instance_dirmic (0x0C): vptr, +4 = 2, +8 SLib_insert*.
//   SLib_instance: +0x04 SLib*, +0x08 flags (|= 0x100), +0x78 accumulator, +0x7C cap, +0xD8 position
//       (3 floats), +0x19C routing word.
//   SLib_active_micro (list node): +0x04 bit index, +0x20 SLib_tt_MicroInsert*.
//   SLib_tt_MicroInsert: +0x00 curve (volume A), +0x04 curve (filter A), +0x08 curve (volume B),
//       +0x0C curve (filter B). A curve's first two floats are its [lo, hi] range.
#include "LyN/lyn.h"

class SLib;
class SLib_aux;
class SLib_smx_instance;
class SLib_insert;
class SLib_insert_instance;
struct SLib_instance;
struct SLib_tt_MicroInsert;
struct LOA_tt_Ref;

extern char lbl_804A807C[0x480];       // engine heap
extern void* lbl_8054E004;             // sound manager (+0x9D0 = frame time)
extern void* lbl_8054DD80;             // curve loader object
extern char lbl_804BF0D0[0x80];        // float table, read at (base - 0x44) + 4 * mode

extern "C" unsigned long fn_8002CCDC(void* cur, long kind, long flags, long pad);
extern "C" float fn_8002CE54(void* cur, long kind, long flags);
extern "C" void fn_8002D720(long a, void* cur, long b, long c, long d);
extern "C" long fn_800312A4(unsigned long id, void** out, void* cb, void* obj, long z);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_802CC540(long idx);
extern "C" void fn_801BDF08(void* self);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" float sqrtf(float x);

void MTH_CurveDestroyFile(MTH_tt_Curve* c);
void LOA_AddRefToAddress(void* p, long n);
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);
float MTH_f32_Vec3Angle(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* c);
void MTH_p_Callback_CurveLoad(LOA_tt_Ref* r);
template <class T> void SLib_Clamp(T& v, T lo, T hi);

struct CRange_ { float lo; float hi; };                 // curve: first two floats
struct SLib_tt_MicroInsert_ { void* c0; void* c4; void* c8; void* cC; };
struct SLib_active_micro_ { char p0[4]; unsigned long index; char p8[0x18]; SLib_tt_MicroInsert* ins; };
struct SLib_instance_ {
    char p0[4];
    SLib* sl;                 // +0x04
    unsigned long flags8;     // +0x08
    char p0c[0x6C];
    unsigned long acc78;      // +0x78
    unsigned long cap7c;      // +0x7C
    char p80[0x58];
    MTH_tt_Vector3 pos;       // +0xD8
    char pe4[0xB8];
    unsigned long routing;    // +0x19C
};

class SLib {
public:
    void* GetNextActiveMicro(long& cursor);
    unsigned long GetOutputFromRouting(unsigned long routing);
    void* pt_GetMicroOrientation(long index);
    void* pt_GetMicroOwner(long index);
};

// aux element: the virtual at slot 10 (offset 0x30) returns the output block for a user record
class SLib_aux {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void* f10(const void* user);
};

// The copied members are `mutable`: Copy(const SLib_aux_user*) in the target loads each field right before its
// store (one f0 temp); with plain members CW assumes stores to *this cannot change the const *src and hoists the loads.
class SLib_aux_user {
public:
    mutable unsigned long w0;  // +0x00
    unsigned long flags;       // +0x04
    void* curve;               // +0x08 MTH_tt_Curve*
    mutable float f0c;         // +0x0C
    mutable float f10;         // +0x10
    mutable float f14;         // +0x14
    mutable unsigned long mode18;  // +0x18
    void ConvertYMode(unsigned long);
    bool b_IsSupported() const;
    void Copy(const SLib_aux_user* src);
    SLib_aux_user* po_Duplicate() const;
};

class SLib_aux_user_instance {
public:
    enum te_Notification { te_NOTIFICATION_0, te_NOTIFICATION_PLAY, te_NOTIFICATION_STOP, te_NOTIFICATION_UPDATE };
    SLib_aux_user_instance(const SLib_aux_user* u);
    void Activate(unsigned long b);
    void Notify(te_Notification n, const SLib_smx_instance* smx, SLib_aux* aux);
    void NotifyUpdate(const SLib_smx_instance* smx, SLib_aux* aux);
    void NotifyPlay();
    void NotifyStop();
    const SLib_aux_user* user; // +0x00 (const, as in the ctor: gives the target's reload pattern in NotifyUpdate)
    float f4;                  // +0x04
    float f8;                  // +0x08
    long state;               // +0x0C
};

class SLib_insert_dirmic {
public:
    virtual void v0() {}                 // slots 0 and 1 are the dtor pair (deleting dtor is fn_801DF508)
    virtual void v1() {}
    virtual void Copy(SLib_insert* src);
    void* po_Duplicate();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    short a4;                  // +0x04
    short a6;                  // +0x06
    unsigned long p8;          // +0x08
};

class SLib_insert_instance {
public:
    enum te_Notification { te_NOTIFICATION_0, te_NOTIFICATION_PROCESS };
};

class SLib_insert_instance_dirmic {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void Notify(SLib_insert_instance::te_Notification n, void* p, unsigned long v);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    long iComputeVol(SLib_tt_MicroInsert* mi, float dist, float angle);
    float fComputeFilter(SLib_tt_MicroInsert* mi, float dist, float angle);
    void ProcessMicroInsert(SLib_instance* inst, unsigned long id);
};

// SLib::GetNextActiveMicro etc. are members of SLib; SLib_tt_MicroInsert and SLib_instance are plain layouts
// (see the header comment). The volume/filter helpers take the micro-insert record.

// ---- SLib_aux_user record (fn_801DDD6C) ----
extern "C" void* fn_801DDD6C(void* p) {
    SLib_aux_user* u = (SLib_aux_user*)p;
    u->w0 = 0;
    u->flags = 0;
    u->curve = 0;
    u->f0c = 0.0f;
    u->f10 = 0.0f;
    u->f14 = 0.0f;
    u->mode18 = 0;
    return p;
}

// ---- deleting dtor of the aux-user record (fn_801DDD94) ----
extern "C" void* fn_801DDD94(SLib_aux_user* self, short flag) {
    if (self) {
        if (self->curve) MTH_CurveDestroyFile((MTH_tt_Curve*)self->curve);
        self->curve = 0;
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- stream loader of an aux-user record (fn_801DDE00): returns the cursor after the record ----
extern "C" unsigned long fn_801DDE00(SLib_aux_user* self, unsigned long cur) {
    unsigned long c = cur;
    unsigned long n = fn_8002CCDC(&c, 2, 0, 0);
    if (n > 2) return 0;
    self->flags = fn_8002CCDC(&c, 2, 0, 0);
    self->f0c = fn_8002CE54(&c, 2, 0);
    self->f10 = fn_8002CE54(&c, 2, 0);
    self->f14 = fn_8002CE54(&c, 2, 0);
    self->w0 = fn_8002CCDC(&c, 2, 0, 0);
    unsigned long id = fn_8002CCDC(&c, 2, 0, 0);
    if (id != 0) {
        fn_800312A4(id, (void**)((char*)self + 8), (void*)MTH_p_Callback_CurveLoad, lbl_8054DD80, 0);
    }
    fn_8002D720(0, &c, 0x100, 1, 0);
    if (n < 2) {
        self->ConvertYMode(self->flags);
    } else {
        self->mode18 = fn_8002CCDC(&c, 2, 0, 0);
    }
    return c;
}

// ---- SLib_aux_user::po_Duplicate() const ----
SLib_aux_user* SLib_aux_user::po_Duplicate() const {
    void* h = fn_802CC540(0);
    char* base = lbl_804A807C;
    unsigned long idx;
    if (h) idx = *(unsigned long*)((char*)h + 4 * *(unsigned long*)(base + 0x388));
    else idx = 0;
    void* pool = *(void**)(base + idx * 0x2C + 0x3C);
    SLib_aux_user* p = (SLib_aux_user*)fn_800400DC(base, 0x1C, pool);
    if (p) p = (SLib_aux_user*)fn_801DDD6C(p);
    p->Copy(this);
    return p;
}

// ---- SLib_aux_user::Copy(const SLib_aux_user*) ----
void SLib_aux_user::Copy(const SLib_aux_user* src) {
    if (!src) return;
    flags = src->flags;
    if (curve) MTH_CurveDestroyFile((MTH_tt_Curve*)curve);
    curve = src->curve;
    if (curve) LOA_AddRefToAddress(curve, 1);
    f0c = src->f0c;
    f10 = src->f10;
    f14 = src->f14;
    w0 = src->w0;
    mode18 = src->mode18;
}

// ---- SLib_aux_user::ConvertYMode(unsigned long): maps the low mode word to the store offset and flags ----
// (each case: flags &= ~bits; flags |= 0x100; flags |= type; then the offset - matches as separate statements)
void SLib_aux_user::ConvertYMode(unsigned long) {
    switch (flags & 0xFFF00) {
    case 0x2700:
        flags &= ~0x2700;
        flags |= 0x100;
        flags |= 0x4000;
        mode18 = 0;
        return;
    case 0x2800:
        flags &= ~0x2700;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 4;
        return;
    case 0x2900:
        flags &= ~0x2900;
        flags |= 0x100;
        flags |= 0x4000;
        mode18 = 0;
        return;
    case 0x2A00:
        flags &= ~0x2A00;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 4;
        return;
    case 0x2B00:
        flags &= ~0x2B00;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 8;
        return;
    case 0x2C00:
        flags &= ~0x2C00;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0x10;
        return;
    case 0x2D00:
        flags &= ~0x2D00;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0xC;
        return;
    case 0x100:
        flags &= 0xFFFFFEFF;
        flags |= 0x100;
        flags |= 0x4000;
        mode18 = 0;
        return;
    case 0x200:
        flags &= 0xFFFFFDFF;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x18;
        return;
    case 0x300:
        flags &= 0xFFFFFCFF;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x10;
        return;
    case 0x400:
        flags &= 0xFFFFFBFF;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x14;
        return;
    case 0x500:
        flags &= ~0x500;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0xC;
        return;
    case 0x600:
        flags &= 0xFFFFF9FF;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 4;
        return;
    case 0x2E00:
        flags &= ~0x2E00;
        flags |= 0x100;
        flags |= 0x4000;
        mode18 = 0;
        return;
    case 0x2F00:
        flags &= ~0x2F00;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 4;
        return;
    case 0x3000:
        flags &= 0xFFFFCFFF;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x14;
        return;
    case 0x3100:
        flags &= ~0x3100;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x10;
        return;
    case 0x3200:
        flags &= ~0x3200;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0xC;
        return;
    case 0x3300:
        flags &= ~0x3200;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 8;
        return;
    case 0x2100:
        flags &= ~0x2100;
        flags |= 0x100;
        flags |= 0x4000;
        mode18 = 0;
        return;
    case 0x2200:
        flags &= ~0x2200;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 4;
        return;
    case 0x2300:
        flags &= ~0x2300;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0xC;
        return;
    case 0x2400:
        flags &= ~0x2400;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x10;
        return;
    case 0x2500:
        flags &= ~0x2500;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 8;
        return;
    case 0x2600:
        flags &= ~0x2600;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x14;
        return;
    case 0x4D00:
        flags &= ~0x4D00;
        flags |= 0x100;
        flags |= 0x4000;
        mode18 = 0;
        return;
    case 0x4E00:
        flags &= ~0x4E00;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 4;
        return;
    case 0x4F00:
        flags &= ~0x4F00;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 8;
        // fallthrough
    case 0x5000:
        flags &= ~0x5000;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0xC;
        return;
    case 0x5100:
        flags &= ~0x5100;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x10;
        return;
    case 0x5200:
        flags &= ~0x5200;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x14;
        return;
    case 0x5300:
        flags &= ~0x5300;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0x18;
        return;
    case 0x5400:
        flags &= ~0x5400;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x1C;
        return;
    case 0x5500:
        flags &= ~0x5500;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x20;
        return;
    case 0x5600:
        flags &= ~0x5600;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0x24;
        return;
    case 0x5700:
        flags &= ~0x5700;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x28;
        return;
    case 0x3400:
        flags &= ~0x3400;
        flags |= 0x100;
        flags |= 0x4000;
        mode18 = 0;
        return;
    case 0x3500:
        flags &= ~0x3500;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x18;
        return;
    case 0x3600:
        flags &= ~0x3600;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x10;
        return;
    case 0x5800:
        flags &= ~0x5800;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 8;
        return;
    case 0x3700:
        flags &= ~0x3700;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x14;
        return;
    case 0x3800:
        flags &= 0xFFFFC7FF;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0xC;
        return;
    case 0x3A00:
        flags &= ~0x3A00;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 4;
        return;
    case 0x3B00:
        flags &= ~0x3B00;
        flags |= 0x100;
        flags |= 0x4000;
        mode18 = 0;
        // fallthrough
    case 0x3C00:
        flags &= 0xFFFFC3FF;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 4;
        return;
    case 0x3D00:
        flags &= ~0x3D00;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 8;
        return;
    case 0x3E00:
        flags &= 0xFFFFC1FF;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0xC;
        return;
    case 0x4600:
        flags &= ~0x4600;
        flags |= 0x100;
        flags |= 0x4000;
        mode18 = 0;
        return;
    case 0x4700:
        flags &= ~0x4700;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 4;
        return;
    case 0x4800:
        flags &= ~0x4800;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 8;
        return;
    case 0x1F00:
        flags &= 0xFFFFE0FF;
        flags |= 0x100;
        flags |= 0x4000;
        mode18 = 0;
        return;
    case 0x2000:
        flags &= 0xFFFFDFFF;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0x10;
        return;
    case 0x900:
        flags &= ~0x900;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0x14;
        return;
    case 0xA00:
        flags &= ~0xA00;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0x18;
        return;
    case 0xB00:
        flags &= ~0xB00;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x2C;
        return;
    case 0xC00:
        flags &= 0xFFFFF3FF;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x40;
        return;
    case 0xD00:
        flags &= ~0xD00;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x1C;
        return;
    case 0xE00:
        flags &= 0xFFFFF1FF;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x20;
        return;
    case 0xF00:
        flags &= 0xFFFFF0FF;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x24;
        return;
    case 0x1000:
        flags &= 0xFFFFEFFF;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0x28;
        return;
    case 0x1200:
        flags &= ~0x1200;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x30;
        return;
    case 0x1300:
        flags &= ~0x1300;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x34;
        return;
    case 0x1400:
        flags &= ~0x1400;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x38;
        return;
    case 0x1500:
        flags &= ~0x1500;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x44;
        return;
    case 0x1600:
        flags &= ~0x1600;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x48;
        return;
    case 0x1700:
        flags &= ~0x1700;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x4C;
        return;
    case 0x1800:
        flags &= 0xFFFFE7FF;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x50;
        return;
    case 0x1900:
        flags &= ~0x1900;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x54;
        return;
    case 0x1A00:
        flags &= ~0x1A00;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x58;
        return;
    case 0x1B00:
        flags &= ~0x1B00;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x5C;
        return;
    case 0x1C00:
        flags &= 0xFFFFE3FF;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x60;
        return;
    case 0x1D00:
        flags &= ~0x1D00;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x64;
        return;
    case 0x1E00:
        flags &= 0xFFFFE1FF;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x68;
        return;
    case 0x1100:
        flags &= 0xFFFFE1FF;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0x3C;
        return;
    case 0x4900:
        flags &= ~0x4900;
        flags |= 0x100;
        flags |= 0x4000;
        mode18 = 0;
        return;
    case 0x4A00:
        flags &= ~0x4A00;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 4;
        return;
    case 0x4B00:
        flags &= ~0x4B00;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 8;
        return;
    case 0x4C00:
        flags &= ~0x4C00;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0xC;
        return;
    case 0x3F00:
        flags &= 0xFFFFC0FF;
        flags |= 0x100;
        flags |= 0x4000;
        mode18 = 0;
        return;
    case 0x4000:
        flags &= 0xFFFFBFFF;
        flags |= 0x100;
        flags |= 0x3000;
        mode18 = 0x18;
        return;
    case 0x4100:
        flags &= ~0x4100;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 8;
        return;
    case 0x4200:
        flags &= ~0x4200;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0x10;
        return;
    case 0x4300:
        flags &= ~0x4300;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 4;
        return;
    case 0x4400:
        flags &= ~0x4400;
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0xC;
        return;
    case 0x4500:
        flags |= 0x100;
        flags |= 0x2000;
        mode18 = 0x14;
        return;
    }
}

// ---- SLib_aux_user::b_IsSupported() const ----
bool SLib_aux_user::b_IsSupported() const {
    return (flags & 0xF00) == 0x200;
}

// ---- SLib_aux_user_instance ctor (__ct__22SLib_aux_user_instanceFPC13SLib_aux_user) ----
SLib_aux_user_instance::SLib_aux_user_instance(const SLib_aux_user* u) {
    user = u;
    f4 = 0.0f;
    f8 = 0.0f;
    state = 0;
}

// ---- SLib_aux_user_instance::Notify ----
void SLib_aux_user_instance::Notify(te_Notification n, const SLib_smx_instance* smx, SLib_aux* aux) {
    if (n == te_NOTIFICATION_UPDATE) {
        NotifyUpdate(smx, aux);
    } else if (n == te_NOTIFICATION_PLAY) {
        NotifyPlay();
    } else if (n == te_NOTIFICATION_STOP) {
        NotifyStop();
    } else if (n == te_NOTIFICATION_0) {
        state = 0;
    }
}


// ---- SLib_aux_user_instance::NotifyUpdate: advances the time/value of one aux user and writes the output ----
// (register allocation of the curve-range part: a local `u` for the reloaded user pointer, declared after hi and c;
// the ramp / clamp floats as named locals declared in the order of their registers)
void SLib_aux_user_instance::NotifyUpdate(const SLib_smx_instance* smx, SLib_aux* aux) {
    if (user->curve != 0) {
        long s = state;
        if (s == 4) return;
        if (s == 0) return;
        unsigned long mb = user->flags & 0xFF;
        if (s == 1) {
            if (mb >= 1 && 0x10 >= mb) {
                if (user->f14) f4 = ((const float*)((const char*)smx + 0x19C))[mb] / user->f14;
                else f4 = ((const float*)((const char*)smx + 0x19C))[mb];
            } else if (mb >= 0x11 && 0x30 >= mb) {
                if (user->f14) f4 = ((float*)(lbl_804BF0D0 - 0x44))[mb] / user->f14;
                else f4 = ((float*)(lbl_804BF0D0 - 0x44))[mb];
            } else if (mb == 0x31) {
                if (user->f14) f4 = f4 + *(float*)((char*)lbl_8054E004 + 0x9D0) / user->f14;
                else f4 = f4 + *(float*)((char*)lbl_8054E004 + 0x9D0);
            }
            // range handling against the curve bounds
            unsigned long hi;
            CRange_* c;
            const SLib_aux_user* u = user;
            float t = f4;
            c = (CRange_*)u->curve;
            hi = u->flags & 0xFFF00000;
            if (t > c->hi) {
                if (hi & 0x80000000u) {
                    f4 = c->hi;
                    f8 = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)u->curve, f4);
                } else if (hi & 0x20000000u) {
                    f4 = c->hi;
                    f8 = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)u->curve, f4);
                    state = 3;
                } else if (hi & 0x40000000u) {
                    { float cur, tgt, d; tgt = u->f10; cur = f8; d = u->f0c; f4 = (tgt - cur) / d; }
                    state = 2;
                } else if (hi & 0x10000000u) {
                    while (f4 > ((CRange_*)user->curve)->hi)
                        f4 = f4 - (((float*)user->curve)[1] - ((float*)user->curve)[0]);
                    f8 = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)user->curve, f4);
                }
            } else if (t < c->lo) {
                if (hi & 0x80000000u) {
                    f4 = c->lo;
                    f8 = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)u->curve, f4);
                } else if (hi & 0x20000000u) {
                    f4 = c->lo;
                    f8 = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)u->curve, f4);
                    state = 3;
                } else if (hi & 0x40000000u) {
                    { float cur, tgt, d; tgt = u->f10; cur = f8; d = u->f0c; f4 = (tgt - cur) / d; }
                    state = 2;
                } else if (hi & 0x10000000u) {
                    while (f4 < ((CRange_*)user->curve)->lo)
                        f4 = f4 + (((float*)user->curve)[1] - ((float*)user->curve)[0]);
                    f8 = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)user->curve, f4);
                }
            } else {
                f8 = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)c, t);
            }
        } else if (s == 2) {
            float t = f4;
            f8 = t * *(float*)((char*)lbl_8054E004 + 0x9D0) + f8;
            if (t > 0.0f && f8 >= user->f10) {
                f8 = user->f10;
                state = 3;
            } else if (f4 < 0.0f) {
                float cur, lim;
                cur = f8;
                lim = user->f10;
                if (cur <= lim) {
                    f8 = lim;
                    state = 3;
                }
            }
        }
    }
    // output: the aux block returned by the virtual at slot 10 gets f8 in the stored type
    unsigned long off;
    long mode;
    mode = user->flags & 0xF000;
    off = user->mode18;
    char* base = (char*)aux->f10(user);
    long iv = (long)(0.5f + f8);
    switch (mode) {
    case 0x1000:
        *(long*)(base + off) = iv;
        break;
    case 0x2000:
        *(long*)(base + off) = iv;
        break;
    case 0x3000:
        *(float*)(base + off) = f8;
        break;
    case 0x4000:
        *(long*)(base + off) = (long)(100.0f * f8 + 0.5f);
        break;
    case 0x6000:
        *(unsigned short*)(base + off) = (unsigned short)iv;
        break;
    case 0x5000:
        *(short*)(base + off) = (short)iv;
        break;
    case 0x8000:
        *(unsigned char*)(base + off) = (unsigned char)iv;
        break;
    case 0x7000:
        *(signed char*)(base + off) = (signed char)iv;
        break;
    }
}

// ---- SLib_aux_user_instance::NotifyPlay ----
void SLib_aux_user_instance::NotifyPlay() {
    if (!(user->flags & 0x01000000)) return;
    if (state == 1) return;
    if ((user->flags & 0xFF) == 0x31) f4 = 0.0f;
    state = 1;
}

// ---- SLib_aux_user_instance::NotifyStop ----
void SLib_aux_user_instance::NotifyStop() {
    unsigned long hi;
    unsigned long f = user->flags;
    hi = f & 0xFFF00000;
    if (hi & 0x02000000) {
        state = 4;
        return;
    }
    if (!(hi & 0x00100000)) return;
    if ((f & 0xFF) == 0x31) f4 = 0.0f;
    state = 1;
}

// ---- SLib_aux_user_instance::Activate ----
void SLib_aux_user_instance::Activate(unsigned long b) {
    if (b != 0) {
        long s = state;
        if ((unsigned long)(s - 2) <= 1 || s == 0) {
            state = 1;
        }
    } else {
        state = 0;
        if (user->flags & 0x02000000) state = 4;
    }
}

// ---- SLib_insert_dirmic ctor (__ct__18SLib_insert_dirmicFv) ----
extern "C" char __vt__18SLib_insert_dirmic[];
extern "C" void* __ct__18SLib_insert_dirmicFv(void* self) {
    fn_801BDF08(self);
    *(void**)self = (void*)__vt__18SLib_insert_dirmic;
    SLib_insert_dirmic* o = (SLib_insert_dirmic*)self;
    o->a6 = 0x1B;
    o->a4 = 1;
    return self;
}

// ---- deleting dtor (__dt__18SLib_insert_dirmicFv) ----
extern "C" void* __dt__18SLib_insert_dirmicFv(void* self, short flag) {
    if (self && flag > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// unnamed stubs of the class (blr in the binary)
extern "C" void fn_801DF558() {}
extern "C" unsigned long fn_801DF55C(const void* self, unsigned long n) { return 12; }

// ---- SLib_insert_dirmic::po_Duplicate() ----
void* SLib_insert_dirmic::po_Duplicate() {
    void* h = fn_802CC540(0);
    char* base = lbl_804A807C;
    unsigned long idx;
    if (h) idx = *(unsigned long*)((char*)h + 4 * *(unsigned long*)(base + 0x388));
    else idx = 0;
    void* pool = *(void**)(base + idx * 0x2C + 0x3C);
    SLib_insert_dirmic* p = (SLib_insert_dirmic*)fn_800400DC(base, 0xC, pool);
    if (p) p = (SLib_insert_dirmic*)__ct__18SLib_insert_dirmicFv(p);
    p->Copy((SLib_insert*)this);
    return p;
}

// ---- SLib_insert_dirmic::Copy(SLib_insert*) ----
void SLib_insert_dirmic::Copy(SLib_insert* src) {
    p8 = *(unsigned long*)((char*)src + 8);
}

// ---- SLib_insert_instance_dirmic ctor (__ct__27SLib_insert_instance_dirmicFP11SLib_insert) ----
extern "C" char __vt__27SLib_insert_instance_dirmic[];
extern "C" void* __ct__27SLib_insert_instance_dirmicFP11SLib_insert(void* self, SLib_insert* ins) {
    *(void**)self = (void*)__vt__27SLib_insert_instance_dirmic;
    SLib_insert_instance_dirmic* o = (SLib_insert_instance_dirmic*)self;
    *(SLib_insert**)((char*)o + 8) = ins;
    *(long*)((char*)o + 4) = 2;
    return self;
}

// ---- SLib_insert_instance_dirmic::iComputeVol: volume in percent from the curves of one micro insert ----
long SLib_insert_instance_dirmic::iComputeVol(SLib_tt_MicroInsert* mi, float d, float a) {
    long r = 0;
    SLib_tt_MicroInsert_* m = (SLib_tt_MicroInsert_*)mi;
    if (m->c0) {
        CRange_* c = (CRange_*)m->c0;
        SLib_Clamp<float>(a, c->lo, c->hi);
        r = (long)(100.0f * MTH_f32_CurveInterpolate((const MTH_tt_Curve*)m->c0, a) + 0.5f);
    }
    if (m->c8) {
        CRange_* c = (CRange_*)m->c8;
        SLib_Clamp<float>(d, c->lo, c->hi);
        r += (long)(100.0f * MTH_f32_CurveInterpolate((const MTH_tt_Curve*)m->c8, d) + 0.5f);
    }
    return r;
}

// ---- SLib_insert_instance_dirmic::fComputeFilter: frequency limit from the two filter curves ----
float SLib_insert_instance_dirmic::fComputeFilter(SLib_tt_MicroInsert* mi, float d, float a) {
    float r = 20000.0f;
    SLib_tt_MicroInsert_* m = (SLib_tt_MicroInsert_*)mi;
    if (m->c4) {
        CRange_* c = (CRange_*)m->c4;
        SLib_Clamp<float>(a, c->lo, c->hi);
        r = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)m->c4, a);
    }
    if (m->cC) {
        CRange_* c = (CRange_*)m->cC;
        SLib_Clamp<float>(d, c->lo, c->hi);
        float t = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)m->cC, d);
        r = (float)__fsel(r - t, t, r);
    }
    return r;
}

// ---- SLib_insert_instance_dirmic::ProcessMicroInsert: per active micro insert, volume/filter/cap update ----
// The vector math is inline paired-single asm (VecSub, CrossProduct n = vd x a, SquareMag, Normalize) written with
// register-variable operands so the compiler allocates f0-f6; constants/pointers are function-scope register locals
// (declaration order = callee-saved register order) assigned inside the loop and hoisted by the compiler.
void SLib_insert_instance_dirmic::ProcessMicroInsert(SLib_instance* inst_, unsigned long id) {
    SLib_instance_* inst = (SLib_instance_*)inst_;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 n;
    MTH_tt_Vector3 vd;
    register MTH_tt_Vector3* pa;
    register MTH_tt_Vector3* pvd;
    register MTH_tt_Vector3* pn;
    register float three;
    register float half;
    float dist;
    register float k57;
    register float zero;
    float angle;
    unsigned long acc;
    SLib_active_micro_* m;
    SLib* sl_id;
    long vol;
    vol = 0;
    acc = 20000;
    if (inst) {
        long cursor = 0;
        sl_id = (SLib*)id;
        unsigned long mask = sl_id->GetOutputFromRouting(inst->routing);
        m = (SLib_active_micro_*)sl_id->GetNextActiveMicro(cursor);
        while (m) {
            if ((mask & (1u << m->index)) && m->ins) {
                float* orient = (float*)inst->sl->pt_GetMicroOrientation(m->index);
                float* owner = (float*)inst->sl->pt_GetMicroOwner(m->index);
                MTH_tt_Vector3* pos = &inst->pos;
                if (orient && pos) {
                    zero = 0.0f;
                    half = 0.5f;
                    three = 3.0f;
                    k57 = 57.29578f;
                    pa = &a;
                    pvd = &vd;
                    pn = &n;
                    if (owner) {
                        register const MTH_tt_Vector3* src = (const MTH_tt_Vector3*)((char*)owner + 0x10);
                        register float c;
                        asm {
                            psq_l c, 0(src), 0, 0
                            psq_st c, 0(pa), 0, 0
                            psq_l c, 8(src), 1, 0
                            psq_st c, 8(pa), 1, 0
                        }
                    }
                    register MTH_tt_Vector3* pp = pos;
                    register float* po = orient;
                    {
                        register float o_xy, p_xy, o_z, p_z;
                        asm {
                            psq_l p_xy, 0(pp), 0, 0
                            psq_l o_xy, 0(po), 0, 0
                            ps_sub o_xy, p_xy, o_xy
                            psq_st o_xy, 0(pvd), 0, 0
                            psq_l p_z, 8(pp), 1, 0
                            psq_l o_z, 8(po), 1, 0
                            ps_sub o_z, p_z, o_z
                            psq_st o_z, 8(pvd), 1, 0
                        }
                    }
                    dist = PSVECMag(pvd);
                    {
                        register float bz, a_yx, t0, a_z, axy, bxy;
                        asm {
                            psq_l axy, 0(pa), 0, 0
                            lfs bz, 8(pvd)
                            psq_l bxy, 0(pvd), 0, 0
                            ps_merge10 a_yx, axy, axy
                            ps_mul t0, axy, bz
                            lfs a_z, 8(pa)
                            ps_muls0 bz, axy, bxy
                            ps_msub t0, bxy, a_z, t0
                            ps_msub bz, bxy, a_yx, bz
                            ps_merge11 axy, t0, t0
                            ps_merge01 bxy, t0, bz
                            psq_st axy, 0(pn), 1, 0
                            ps_neg bxy, bxy
                            psq_st bxy, 4(pn), 0, 0
                        }
                    }
                    register float s_r;
                    {
                        register float v_xy, v_z;
                        asm {
                            psq_l v_xy, 0(pn), 0, 0
                            lfs v_z, 8(pn)
                            ps_mul v_xy, v_xy, v_xy
                            ps_madd s_r, v_z, v_z, v_xy
                            ps_sum0 s_r, s_r, v_xy, v_xy
                        }
                    }
                    if (zero != s_r) {
                        register float r, rxy, rs, w0, w1, n_z, n_xy;
                        asm {
                            frsqrte rs, s_r
                            psq_l n_xy, 0(pn), 0, 0
                            psq_l n_z, 8(pn), 1, 0
                            fmuls w0, rs, rs
                            fmuls w1, rs, half
                            fnmsubs w0, w0, s_r, three
                            fmuls r, w0, w1
                            ps_muls0 rxy, n_xy, r
                            ps_muls0 r, n_z, r
                            psq_st rxy, 0(pn), 0, 0
                            psq_st r, 8(pn), 1, 0
                        }
                    } else {
                        n.z = zero;
                        n.y = zero;
                        n.x = zero;
                    }
                    angle = k57 * MTH_f32_Vec3Angle(&a, &vd, &n);
                    if (((SLib_tt_MicroInsert_*)m->ins)->c0) vol = iComputeVol(m->ins, dist, angle);
                    if (((SLib_tt_MicroInsert_*)m->ins)->c4) {
                        inst->flags8 |= 0x100;
                        long v = (long)(half + fComputeFilter(m->ins, dist, angle));
                        long mk = (v - 50) >> 31;
                        long lo = (mk & 50) | (v & ~mk);
                        mk = (20000 - lo) >> 31;
                        acc = (mk & 20000) | (lo & ~mk);
                    }
                }
            }
            m = (SLib_active_micro_*)sl_id->GetNextActiveMicro(cursor);
        }
        if (inst->cap7c != 0) {
            if (inst->cap7c <= acc) acc = inst->cap7c;
            inst->cap7c = acc;
        } else {
            inst->cap7c = acc;
        }
        inst->acc78 += vol;
    }
}

// ---- SLib_insert_instance_dirmic::Notify: only notification 1 drives the micro-insert pass ----
void SLib_insert_instance_dirmic::Notify(SLib_insert_instance::te_Notification n, void* p, unsigned long v) {
    if (n == SLib_insert_instance::te_NOTIFICATION_PROCESS) {
        ProcessMicroInsert((SLib_instance*)p, v);
    }
}

// ---- deleting dtor of the micro-insert object (__dt__27SLib_insert_instance_dirmicFv) ----
extern "C" void* __dt__27SLib_insert_instance_dirmicFv(void* self, short flag) {
    if (self && flag > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}
