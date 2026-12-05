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
    virtual void* f10(void* user);
};

class SLib_aux_user {
public:
    unsigned long w0;          // +0x00
    unsigned long flags;       // +0x04
    void* curve;               // +0x08 MTH_tt_Curve*
    float f0c;                 // +0x0C
    float f10;                 // +0x10
    float f14;                 // +0x14
    unsigned long mode18;      // +0x18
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
    SLib_aux_user* user;       // +0x00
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
// NONMATCHING: 70.0% pool lookup and Copy call order right, register allocation differs
SLib_aux_user* SLib_aux_user::po_Duplicate() const {
    void* h = fn_802CC540(0);
    unsigned long idx = 0;
    if (h) idx = *(unsigned long*)((char*)h + 4 * *(unsigned long*)(lbl_804A807C + 0x388));
    void* pool = *(void**)(lbl_804A807C + idx * 0x2C + 0x3C);
    SLib_aux_user* p = (SLib_aux_user*)fn_800400DC(lbl_804A807C, 0x1C, pool);
    if (p) p = (SLib_aux_user*)fn_801DDD6C(p);
    p->Copy(this);
    return p;
}

// ---- SLib_aux_user::Copy(const SLib_aux_user*) ----
// NONMATCHING: 78.4% field copies scheduled differently; logic verified against the asm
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
// NONMATCHING: 88.7% switch lowered as a compare tree in the target; case bodies verified against the asm
void SLib_aux_user::ConvertYMode(unsigned long) {
    unsigned long f0v = flags;
    switch (f0v & 0xFFF00) {
    case 0x2700:
        mode18 = 0;
        flags = ((f0v & ~0x2700) | 0x100 | 0x4000);
        return;
    case 0x2800:
        mode18 = 4;
        flags = ((f0v & ~0x2700) | 0x100 | 0x2000);
        return;
    case 0x2900:
        mode18 = 0;
        flags = ((f0v & ~0x2900) | 0x100 | 0x4000);
        return;
    case 0x2A00:
        mode18 = 4;
        flags = ((f0v & ~0x2A00) | 0x100 | 0x3000);
        return;
    case 0x2B00:
        mode18 = 8;
        flags = ((f0v & ~0x2B00) | 0x100 | 0x3000);
        return;
    case 0x2C00:
        mode18 = 0x10;
        flags = ((f0v & ~0x2C00) | 0x100 | 0x2000);
        return;
    case 0x2D00:
        mode18 = 0xC;
        flags = ((f0v & ~0x2D00) | 0x100 | 0x2000);
        return;
    case 0x100:
        mode18 = 0;
        flags = ((f0v & 0xFFFFFEFF) | 0x100 | 0x4000);
        return;
    case 0x200:
        mode18 = 0x18;
        flags = ((f0v & 0xFFFFFDFF) | 0x100 | 0x3000);
        return;
    case 0x300:
        mode18 = 0x10;
        flags = ((f0v & 0xFFFFFCFF) | 0x100 | 0x3000);
        return;
    case 0x400:
        mode18 = 0x14;
        flags = ((f0v & 0xFFFFFBFF) | 0x100 | 0x3000);
        return;
    case 0x500:
        mode18 = 0xC;
        flags = ((f0v & ~0x500) | 0x100 | 0x3000);
        return;
    case 0x600:
        mode18 = 4;
        flags = ((f0v & 0xFFFFF9FF) | 0x100 | 0x2000);
        return;
    case 0x2E00:
        mode18 = 0;
        flags = ((f0v & ~0x2E00) | 0x100 | 0x4000);
        return;
    case 0x2F00:
        mode18 = 4;
        flags = ((f0v & ~0x2F00) | 0x100 | 0x3000);
        return;
    case 0x3000:
        mode18 = 0x14;
        flags = ((f0v & 0xFFFFCFFF) | 0x100 | 0x3000);
        return;
    case 0x3100:
        mode18 = 0x10;
        flags = ((f0v & ~0x3100) | 0x100 | 0x3000);
        return;
    case 0x3200:
        mode18 = 0xC;
        flags = ((f0v & ~0x3200) | 0x100 | 0x3000);
        return;
    case 0x3300:
        mode18 = 8;
        flags = ((f0v & ~0x3200) | 0x100 | 0x2000);
        return;
    case 0x2100:
        mode18 = 0;
        flags = ((f0v & ~0x2100) | 0x100 | 0x4000);
        return;
    case 0x2200:
        mode18 = 4;
        flags = ((f0v & ~0x2200) | 0x100 | 0x3000);
        return;
    case 0x2300:
        mode18 = 0xC;
        flags = ((f0v & ~0x2300) | 0x100 | 0x3000);
        return;
    case 0x2400:
        mode18 = 0x10;
        flags = ((f0v & ~0x2400) | 0x100 | 0x3000);
        return;
    case 0x2500:
        mode18 = 8;
        flags = ((f0v & ~0x2500) | 0x100 | 0x3000);
        return;
    case 0x2600:
        mode18 = 0x14;
        flags = ((f0v & ~0x2600) | 0x100 | 0x3000);
        return;
    case 0x4D00:
        mode18 = 0;
        flags = ((f0v & ~0x4D00) | 0x100 | 0x4000);
        return;
    case 0x4E00:
        mode18 = 4;
        flags = ((f0v & ~0x4E00) | 0x100 | 0x2000);
        return;
    case 0x4F00:
        mode18 = 8;
        flags = ((f0v & ~0x4F00) | 0x100 | 0x3000);
        // fallthrough
    case 0x5000:
        mode18 = 0xC;
        flags = ((flags & ~0x5000) | 0x100 | 0x2000);
        return;
    case 0x5100:
        mode18 = 0x10;
        flags = ((f0v & ~0x5100) | 0x100 | 0x3000);
        return;
    case 0x5200:
        mode18 = 0x14;
        flags = ((f0v & ~0x5200) | 0x100 | 0x3000);
        return;
    case 0x5300:
        mode18 = 0x18;
        flags = ((f0v & ~0x5300) | 0x100 | 0x2000);
        return;
    case 0x5400:
        mode18 = 0x1C;
        flags = ((f0v & ~0x5400) | 0x100 | 0x3000);
        return;
    case 0x5500:
        mode18 = 0x20;
        flags = ((f0v & ~0x5500) | 0x100 | 0x3000);
        return;
    case 0x5600:
        mode18 = 0x24;
        flags = ((f0v & ~0x5600) | 0x100 | 0x2000);
        return;
    case 0x5700:
        mode18 = 0x28;
        flags = ((f0v & ~0x5700) | 0x100 | 0x3000);
        return;
    case 0x3400:
        mode18 = 0;
        flags = ((f0v & ~0x3400) | 0x100 | 0x4000);
        return;
    case 0x3500:
        mode18 = 0x18;
        flags = ((f0v & ~0x3500) | 0x100 | 0x3000);
        return;
    case 0x3600:
        mode18 = 0x10;
        flags = ((f0v & ~0x3600) | 0x100 | 0x3000);
        return;
    case 0x5800:
        mode18 = 8;
        flags = ((f0v & ~0x5800) | 0x100 | 0x2000);
        return;
    case 0x3700:
        mode18 = 0x14;
        flags = ((f0v & ~0x3700) | 0x100 | 0x3000);
        return;
    case 0x3800:
        mode18 = 0xC;
        flags = ((f0v & 0xFFFFC7FF) | 0x100 | 0x3000);
        return;
    case 0x3A00:
        mode18 = 4;
        flags = ((f0v & ~0x3A00) | 0x100 | 0x2000);
        return;
    case 0x3B00:
        mode18 = 0;
        flags = ((f0v & ~0x3B00) | 0x100 | 0x4000);
        // fallthrough
    case 0x3C00:
        mode18 = 4;
        flags = ((flags & 0xFFFFC3FF) | 0x100 | 0x3000);
        return;
    case 0x3D00:
        mode18 = 8;
        flags = ((f0v & ~0x3D00) | 0x100 | 0x2000);
        return;
    case 0x3E00:
        mode18 = 0xC;
        flags = ((f0v & 0xFFFFC1FF) | 0x100 | 0x2000);
        return;
    case 0x4600:
        mode18 = 0;
        flags = ((f0v & ~0x4600) | 0x100 | 0x4000);
        return;
    case 0x4700:
        mode18 = 4;
        flags = ((f0v & ~0x4700) | 0x100 | 0x2000);
        return;
    case 0x4800:
        mode18 = 8;
        flags = ((f0v & ~0x4800) | 0x100 | 0x2000);
        return;
    case 0x1F00:
        mode18 = 0;
        flags = ((f0v & 0xFFFFE0FF) | 0x100 | 0x4000);
        return;
    case 0x2000:
        mode18 = 0x10;
        flags = ((f0v & 0xFFFFDFFF) | 0x100 | 0x2000);
        return;
    case 0x900:
        mode18 = 0x14;
        flags = ((f0v & ~0x900) | 0x100 | 0x2000);
        return;
    case 0xA00:
        mode18 = 0x18;
        flags = ((f0v & ~0xA00) | 0x100 | 0x2000);
        return;
    case 0xB00:
        mode18 = 0x2C;
        flags = ((f0v & ~0xB00) | 0x100 | 0x3000);
        return;
    case 0xC00:
        mode18 = 0x40;
        flags = ((f0v & 0xFFFFF3FF) | 0x100 | 0x3000);
        return;
    case 0xD00:
        mode18 = 0x1C;
        flags = ((f0v & ~0xD00) | 0x100 | 0x3000);
        return;
    case 0xE00:
        mode18 = 0x20;
        flags = ((f0v & 0xFFFFF1FF) | 0x100 | 0x3000);
        return;
    case 0xF00:
        mode18 = 0x24;
        flags = ((f0v & 0xFFFFF0FF) | 0x100 | 0x3000);
        return;
    case 0x1000:
        mode18 = 0x28;
        flags = ((f0v & 0xFFFFEFFF) | 0x100 | 0x2000);
        return;
    case 0x1200:
        mode18 = 0x30;
        flags = ((f0v & ~0x1200) | 0x100 | 0x3000);
        return;
    case 0x1300:
        mode18 = 0x34;
        flags = ((f0v & ~0x1300) | 0x100 | 0x3000);
        return;
    case 0x1400:
        mode18 = 0x38;
        flags = ((f0v & ~0x1400) | 0x100 | 0x3000);
        return;
    case 0x1500:
        mode18 = 0x44;
        flags = ((f0v & ~0x1500) | 0x100 | 0x3000);
        return;
    case 0x1600:
        mode18 = 0x48;
        flags = ((f0v & ~0x1600) | 0x100 | 0x3000);
        return;
    case 0x1700:
        mode18 = 0x4C;
        flags = ((f0v & ~0x1700) | 0x100 | 0x3000);
        return;
    case 0x1800:
        mode18 = 0x50;
        flags = ((f0v & 0xFFFFE7FF) | 0x100 | 0x3000);
        return;
    case 0x1900:
        mode18 = 0x54;
        flags = ((f0v & ~0x1900) | 0x100 | 0x3000);
        return;
    case 0x1A00:
        mode18 = 0x58;
        flags = ((f0v & ~0x1A00) | 0x100 | 0x3000);
        return;
    case 0x1B00:
        mode18 = 0x5C;
        flags = ((f0v & ~0x1B00) | 0x100 | 0x3000);
        return;
    case 0x1C00:
        mode18 = 0x60;
        flags = ((f0v & 0xFFFFE3FF) | 0x100 | 0x3000);
        return;
    case 0x1D00:
        mode18 = 0x64;
        flags = ((f0v & ~0x1D00) | 0x100 | 0x3000);
        return;
    case 0x1E00:
        mode18 = 0x68;
        flags = ((f0v & 0xFFFFE1FF) | 0x100 | 0x3000);
        return;
    case 0x1100:
        mode18 = 0x3C;
        flags = ((f0v & 0xFFFFE1FF) | 0x100 | 0x2000);
        return;
    case 0x4900:
        mode18 = 0;
        flags = ((f0v & ~0x4900) | 0x100 | 0x4000);
        return;
    case 0x4A00:
        mode18 = 4;
        flags = ((f0v & ~0x4A00) | 0x100 | 0x3000);
        return;
    case 0x4B00:
        mode18 = 8;
        flags = ((f0v & ~0x4B00) | 0x100 | 0x3000);
        return;
    case 0x4C00:
        mode18 = 0xC;
        flags = ((f0v & ~0x4C00) | 0x100 | 0x2000);
        return;
    case 0x3F00:
        mode18 = 0;
        flags = ((f0v & 0xFFFFC0FF) | 0x100 | 0x4000);
        return;
    case 0x4000:
        mode18 = 0x18;
        flags = ((f0v & 0xFFFFBFFF) | 0x100 | 0x3000);
        return;
    case 0x4100:
        mode18 = 8;
        flags = ((f0v & ~0x4100) | 0x100 | 0x2000);
        return;
    case 0x4200:
        mode18 = 0x10;
        flags = ((f0v & ~0x4200) | 0x100 | 0x2000);
        return;
    case 0x4300:
        mode18 = 4;
        flags = ((f0v & ~0x4300) | 0x100 | 0x2000);
        return;
    case 0x4400:
        mode18 = 0xC;
        flags = ((f0v & ~0x4400) | 0x100 | 0x2000);
        return;
    case 0x4500:
        flags = (f0v | 0x100 | 0x2000);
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
    user = (SLib_aux_user*)u;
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
// NONMATCHING: 70.2% branch layout and scheduling of the curve/wrap paths differ; logic verified
void SLib_aux_user_instance::NotifyUpdate(const SLib_smx_instance* smx, SLib_aux* aux) {
    SLib_aux_user* u = user;
    if (u->curve != 0) {
        if (state == 4 || state == 0) return;
        if (state == 1) {
            unsigned long mb = u->flags & 0xFF;
            if (mb >= 1 && mb <= 0x10) {
                float f = *(const float*)((const char*)smx + 0x19C + mb * 4);
                f4 = (u->f14 == 0.0f) ? f : f / u->f14;
            } else if (mb >= 0x11 && mb <= 0x30) {
                float f = *(const float*)(lbl_804BF0D0 + mb * 4 - 0x44);
                f4 = (u->f14 == 0.0f) ? f : f / u->f14;
            } else if (mb == 0x31) {
                float dt = *(float*)((char*)lbl_8054E004 + 0x9D0);
                f4 = (u->f14 == 0.0f) ? f4 + dt : f4 + dt / u->f14;
            }
            // range handling against the curve bounds
            CRange_* c = (CRange_*)u->curve;
            unsigned long hi = u->flags & 0xFFF00000;
            float t = f4;
            if (t > c->hi) {
                if (hi & 0x80000000u) {
                    f4 = c->hi;
                    f8 = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)u->curve, c->hi);
                } else if (hi & 0x20000000u) {
                    f4 = c->hi;
                    f8 = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)u->curve, c->hi);
                    state = 3;
                } else if (hi & 0x40000000u) {
                    f4 = (u->f10 - f8) / u->f0c;
                    state = 2;
                } else if (hi & 0x10000000u) {
                    while (f4 > c->hi) f4 -= (c->hi - c->lo);
                    f8 = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)u->curve, f4);
                }
            } else if (t >= c->lo) {
                f8 = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)u->curve, t);
            } else {
                if (hi & 0x80000000u) {
                    f4 = c->lo;
                    f8 = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)u->curve, c->lo);
                } else if (hi & 0x20000000u) {
                    f4 = c->lo;
                    f8 = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)u->curve, c->lo);
                    state = 3;
                } else if (hi & 0x40000000u) {
                    f4 = (u->f10 - f8) / u->f0c;
                    state = 2;
                } else if (hi & 0x10000000u) {
                    while (f4 < c->lo) f4 += (c->hi - c->lo);
                    f8 = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)u->curve, f4);
                }
            }
        } else if (state == 2) {
            float dt = *(float*)((char*)lbl_8054E004 + 0x9D0);
            float t = f4;
            f8 = t * dt + f8;
            if (t > 0.0f) {
                if (f8 >= u->f10) {
                    f8 = u->f10;
                    state = 3;
                }
            }
            if (t < 0.0f) {
                if (f8 <= u->f10) {
                    f8 = u->f10;
                    state = 3;
                }
            }
        }
    }
    // output: the aux block returned by the virtual at slot 10 gets f8 in the stored type
    unsigned long mode = u->flags & 0xF000;
    unsigned long off = u->mode18;
    char* base = (char*)aux->f10(u);
    long iv = (long)(0.5f + f8);
    switch (mode) {
    case 0x1000:
    case 0x2000:
        *(long*)(base + off) = iv;
        break;
    case 0x3000:
        *(float*)(base + off) = f8;
        break;
    case 0x4000:
        *(long*)(base + off) = (long)(100.0f * f8 + 0.5f);
        break;
    case 0x5000:
        *(short*)(base + off) = (short)iv;
        break;
    case 0x6000:
        *(unsigned short*)(base + off) = (unsigned short)iv;
        break;
    case 0x7000:
        *(signed char*)(base + off) = (signed char)iv;
        break;
    case 0x8000:
        *(unsigned char*)(base + off) = (unsigned char)iv;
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
// NONMATCHING: 98.2% branch layout of the final mode test
void SLib_aux_user_instance::NotifyStop() {
    unsigned long hi = user->flags & 0xFFF00000;
    if (hi & 0x02000000) {
        state = 4;
        return;
    }
    if (!(hi & 0x00100000)) return;
    if ((user->flags & 0xFF) == 0x31) f4 = 0.0f;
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
// NONMATCHING: 72.3% ctor call and virtual Copy call order; vtable slot layout not verified
void* SLib_insert_dirmic::po_Duplicate() {
    void* h = fn_802CC540(0);
    unsigned long idx = 0;
    if (h) idx = *(unsigned long*)((char*)h + 4 * *(unsigned long*)(lbl_804A807C + 0x388));
    void* pool = *(void**)(lbl_804A807C + idx * 0x2C + 0x3C);
    SLib_insert_dirmic* p = (SLib_insert_dirmic*)fn_800400DC(lbl_804A807C, 0xC, pool);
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
// NONMATCHING: 75.0% clamp and sum order differs from the target scheduling
long SLib_insert_instance_dirmic::iComputeVol(SLib_tt_MicroInsert* mi, float dist, float angle) {
    long r = 0;
    SLib_tt_MicroInsert_* m = (SLib_tt_MicroInsert_*)mi;
    if (m->c0) {
        float a = angle;
        CRange_* c = (CRange_*)m->c0;
        SLib_Clamp<float>(a, c->lo, c->hi);
        r = (long)(100.0f * MTH_f32_CurveInterpolate((const MTH_tt_Curve*)m->c0, a) + 0.5f);
    }
    if (m->c8) {
        float d = dist;
        CRange_* c = (CRange_*)m->c8;
        SLib_Clamp<float>(d, c->lo, c->hi);
        r += (long)(100.0f * MTH_f32_CurveInterpolate((const MTH_tt_Curve*)m->c8, d) + 0.5f);
    }
    return r;
}

// ---- SLib_insert_instance_dirmic::fComputeFilter: frequency limit from the two filter curves ----
// NONMATCHING: 56.1% min of the two curves compiled with a branch, target uses fsel
float SLib_insert_instance_dirmic::fComputeFilter(SLib_tt_MicroInsert* mi, float dist, float angle) {
    float r = 20000.0f;
    SLib_tt_MicroInsert_* m = (SLib_tt_MicroInsert_*)mi;
    if (m->c4) {
        float a = angle;
        CRange_* c = (CRange_*)m->c4;
        SLib_Clamp<float>(a, c->lo, c->hi);
        r = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)m->c4, a);
    }
    if (m->cC) {
        float d = dist;
        CRange_* c = (CRange_*)m->cC;
        SLib_Clamp<float>(d, c->lo, c->hi);
        float t = MTH_f32_CurveInterpolate((const MTH_tt_Curve*)m->cC, d);
        if (r >= t) r = t;
    }
    return r;
}

// ---- SLib_insert_instance_dirmic::ProcessMicroInsert: per active micro insert, volume/filter/cap update ----
// NONMATCHING: 63.7% paired-single vector math written as plain float math; normal uses sqrtf, not frsqrte
void SLib_insert_instance_dirmic::ProcessMicroInsert(SLib_instance* inst_, unsigned long id) {
    SLib_instance_* inst = (SLib_instance_*)inst_;
    long var23 = 0;
    unsigned long acc = 20000;
    if (inst) {
        long cursor = 0;
        SLib* sl_id = (SLib*)id;
        unsigned long mask = sl_id->GetOutputFromRouting(inst->routing);
        SLib_active_micro_* m = (SLib_active_micro_*)sl_id->GetNextActiveMicro(cursor);
        while (m) {
            if ((mask & (1u << m->index)) && m->ins) {
                float* orient = (float*)inst->sl->pt_GetMicroOrientation(m->index);
                float* owner = (float*)inst->sl->pt_GetMicroOwner(m->index);
                if (orient) {
                    float a[3];
                    if (owner) {
                        a[0] = owner[4];
                        a[1] = owner[5];
                        a[2] = owner[6];
                    }
                    MTH_tt_Vector3 vd;
                    vd.x = inst->pos.x - orient[0];
                    vd.y = inst->pos.y - orient[1];
                    vd.z = inst->pos.z - orient[2];
                    float dist = PSVECMag(&vd);
                    // normal n = vd x a, normalized (zero stays zero)
                    MTH_tt_Vector3 n;
                    n.x = vd.y * a[2] - a[1] * vd.z;
                    n.y = a[0] * vd.z - vd.x * a[2];
                    n.z = a[1] * vd.x - a[0] * vd.y;
                    float s = (n.z * n.z + n.x * n.x) + n.y * n.y;
                    if (s != 0.0f) {
                        float inv = 1.0f / sqrtf(s);
                        n.x *= inv;
                        n.y *= inv;
                        n.z *= inv;
                    } else {
                        n.x = 0.0f;
                        n.y = 0.0f;
                        n.z = 0.0f;
                    }
                    MTH_tt_Vector3 av;
                    av.x = a[0];
                    av.y = a[1];
                    av.z = a[2];
                    float angle = 57.29578f * MTH_f32_Vec3Angle(&av, &vd, &n);
                    SLib_tt_MicroInsert_* ins = (SLib_tt_MicroInsert_*)m->ins;
                    if (ins->c0) var23 = iComputeVol((SLib_tt_MicroInsert*)ins, dist, angle);
                    if (ins->c4) {
                        inst->flags8 |= 0x100;
                        float fv = fComputeFilter((SLib_tt_MicroInsert*)ins, dist, angle);
                        long v = (long)(0.5f + fv);
                        long lo = (v - 50 < 0) ? 50 : v;
                        acc = (20000 - lo < 0) ? 20000 : lo;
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
        inst->acc78 += var23;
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
