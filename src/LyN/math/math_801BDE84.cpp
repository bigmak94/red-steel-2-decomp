// SLib (sound library): file registration, instance lists, insert / insert-instance factories and the 3dVolume insert,
// engine functions 0x801BDE84-0x801BF61C (packet D0285, part of a larger TU).
// Layouts (from the asm):
//   SLib: InstanceList<SLib_mic_instance,32> at +0x918 (count +0x84 from the list), InstanceList<SLib_smx_instance,64> at +0x810,
//     InstanceList<SLib_smp_instance,128> at +0x08, SLib_file list handle at +0x9AC.
//   SLib_insert base (0x0C..): vptr (lbl_8044F3F8), u16 +0x04 (type), u16 +0x06 (param), word +0x08 (0).
//   SLib_insert_3dVolume (0x68): base, word +0x0C (1), float rng[3][3] +0x10, MTH_tt_Curve* crv[3] +0x34, float a40 +0x40,
//     float k44[3] +0x44, k50[3] +0x50, k5c[3] +0x5C.
//   SLib_insert_instance_3dVolume (0x58): vptr, flags +0x04 (0xB), SLib_insert* +0x08, sub-object +0x0C, float a[5][3] +0x1C.
// Virtual slot i sits at object vptr + 8 + 4*i (slot 0 = dtor, 1 = v1, 2 = Copy, 3 = po_Duplicate).

extern char lbl_804A807C[0x480];                 // engine heap (K3D heap manager)
extern char lbl_8044F3F8[];                      // vtable of the base SLib_insert
extern char lbl_8044F42C[];                      // vtable of SLib_insert_3dVolume
extern char __vt__29SLib_insert_instance_3dVolume[];

extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void* fn_80076B78(unsigned long size);
extern "C" char* fn_802CC540(long idx);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void MTH_CurveDestroyFile__FP12MTH_tt_Curve(void* curve);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" unsigned long fn_801D3548(void* curve, long n);
extern "C" unsigned long fn_8002CCDC(void* pp, long a, long b, long c);
extern "C" float fn_8002CE54(void* pp, long a, long b);
extern "C" void fn_80025B18(void* list, void* key, const void* ptr);
extern "C" void fn_80025C5C(void* list, void* key);
extern "C" void fn_8001594C(void* sub);
extern "C" void fn_801BE9B0(void* self, void* set, void* slib);
extern "C" void SetCalcOffsetFunction__17SLib_set_instanceFPFP14MTH_tt_Vector3P13SLib_instanceUllPv_vPv(void* set, void* fn, void* arg);

class SLib_file;
class SLib_insert;
class SLib_insert_instance;
class SLib_instance;
class SLib_set_instance;
class SLib_mic_instance;
class SLib_smx_instance;
class SLib_smp_instance;
struct MTH_tt_Curve;
struct MTH_tt_Vector3;

// ---- 0x801BDE84: SLib::RegisterOneFile(const SLib_file*)
// ---- 0x801BDEB4: SLib::UnregisterOneFile(const SLib_file*)
template <class T> struct SLib_ListSlot { enum { size = 4 }; };
template <> struct SLib_ListSlot<SLib_smp_instance> { enum { size = 0x10 }; };

class SLib {
public:
    // vptr, N slots (pointers at +4 + 4*i, stride SLib_ListSlot<T>::size), count after the slot array
    template <class T, int N> class InstanceList {
    public:
        virtual ~InstanceList() {}
        T* po_GetInstance(unsigned long i) const;
        char slots[N * SLib_ListSlot<T>::size];
        unsigned long count;
    };
    void RegisterOneFile(const SLib_file* file);
    void UnregisterOneFile(const SLib_file* file);
    char pad[0x9AC];
};

void SLib::RegisterOneFile(const SLib_file* file) {
    const SLib_file* local = file;
    fn_80025B18((char*)this + 0x9AC, *(void**)file, &local);
}

void SLib::UnregisterOneFile(const SLib_file* file) {
    fn_80025C5C((char*)this + 0x9AC, *(void**)file);
}

// The engine's list accessors read the pointer at slot base +4 + 4*i (all three lists).
template <> SLib_mic_instance* SLib::InstanceList<SLib_mic_instance, 32>::po_GetInstance(unsigned long i) const {
    return *(SLib_mic_instance**)((const char*)this + 4 + i * 4);
}
template <> SLib_smx_instance* SLib::InstanceList<SLib_smx_instance, 64>::po_GetInstance(unsigned long i) const {
    return *(SLib_smx_instance**)((const char*)this + 4 + i * 4);
}
template <> SLib_smp_instance* SLib::InstanceList<SLib_smp_instance, 128>::po_GetInstance(unsigned long i) const {
    return *(SLib_smp_instance**)((const char*)this + 4 + i * 4);
}

// u_GetInstancesCount of the three lists: the count word sits after the slot array.
extern "C" unsigned long fn_801BDEC0(const char* list) { return *(const unsigned long*)(list + 0x84); }
extern "C" unsigned long fn_801BDED8(const char* list) { return *(const unsigned long*)(list + 0x104); }
extern "C" unsigned long fn_801BDEF0(const char* list) { return *(const unsigned long*)(list + 0x804); }

// ---- 0x801BDF08: SLib_insert base constructor (out of line)
extern "C" void fn_801BDF08(char* self) {
    *(void**)self = lbl_8044F3F8;
    *(unsigned short*)(self + 0x04) = 0;
    *(unsigned short*)(self + 0x06) = 0;
    *(unsigned long*)(self + 0x08) = 0;
}

// ---- constructors of insert classes not in this file (out-of-line, returns this)
extern "C" void* fn_801C1C2C(void* self);
extern "C" void* __ct__15SLib_insert_lfeFv(void* self);
extern "C" void* __ct__19SLib_insert_dopplerFv(void* self);
extern "C" void* fn_801C01D0(void* self);
extern "C" void* __ct__18SLib_insert_fadeinFv(void* self);
extern "C" void* __ct__16SLib_insert_userFl(void* self, long type);
extern "C" void* fn_801C0ED4(void* self);
extern "C" void* __ct__19SLib_insert_fadeoutFv(void* self);
extern "C" void* fn_801D6524(void* self);
extern "C" void* __ct__18SLib_insert_dirmicFv(void* self);
extern "C" void* __ct__16SLib_insert_gainFv(void* self);

// ---- 0x801BDF28: SLib_insert factory by type (case 8..23 are user inserts, others 0)
extern "C" void* __ct__20SLib_insert_3dVolumeFv(void* self);

// NONMATCHING: 96.9% case blocks in a different order; the 8..23 user range is merged
extern "C" void* fn_801BDF28(long type) {
    void* p;
    switch (type) {
    case 1:
        p = fn_80076B78(0x18);
        if (p) p = __ct__15SLib_insert_lfeFv(p);
        return p;
    case 2:
        p = fn_80076B78(0x20);
        if (p) p = __ct__19SLib_insert_dopplerFv(p);
        return p;
    case 3:
        p = fn_80076B78(0x14);
        if (p) p = fn_801C01D0(p);
        return p;
    case 4:
        p = fn_80076B78(0x14);
        if (p) p = __ct__18SLib_insert_fadeinFv(p);
        return p;
    case 5:
        p = fn_80076B78(0x138);
        if (p) p = fn_801C1C2C(p);
        return p;
    case 6:
        p = fn_80076B78(0x68);
        if (p) p = __ct__20SLib_insert_3dVolumeFv(p);
        return p;
    case 7:
        p = fn_80076B78(0x10);
        if (p) p = __ct__16SLib_insert_gainFv(p);
        return p;
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
        p = fn_80076B78(0x1C);
        if (p) p = __ct__16SLib_insert_userFl(p, type);
        return p;
    case 24:
        p = fn_80076B78(0x18);
        if (p) p = fn_801C0ED4(p);
        return p;
    case 25:
        p = fn_80076B78(0x18);
        if (p) p = __ct__19SLib_insert_fadeoutFv(p);
        return p;
    case 26:
        p = fn_80076B78(0x30);
        if (p) p = fn_801D6524(p);
        return p;
    case 27:
        p = fn_80076B78(0x0C);
        if (p) p = __ct__18SLib_insert_dirmicFv(p);
        return p;
    default:
        return 0;
    }
}

// ---- insert-instance constructors (out of line)
extern "C" void* __ct__26SLib_insert_instance_pitchFP11SLib_insert(void* self, SLib_insert* ins);
extern "C" void* __ct__28SLib_insert_instance_dopplerFP11SLib_insert(void* self, SLib_insert* ins);
extern "C" void* __ct__27SLib_insert_instance_fadeinFP11SLib_insert(void* self, SLib_insert* ins);
extern "C" void* fn_801C09FC(void* self, SLib_insert* ins);
extern "C" void* __ct__24SLib_insert_instance_panFP11SLib_insert(void* self, SLib_insert* ins);
extern "C" void* fn_801C17B0(void* self, SLib_insert* ins);
extern "C" void* __ct__27SLib_insert_instance_filterFP11SLib_insert(void* self, SLib_insert* ins);
extern "C" void* fn_801C1AF8(void* self, SLib_insert* ins);
extern "C" void* b_IsEqual__21SLib_aux_vocalmorpherCFPC8SLib_aux(void* self, SLib_insert* ins);
extern "C" void* __ct__27SLib_insert_instance_dirmicFP11SLib_insert(void* self, SLib_insert* ins);
extern "C" void* __ct__25SLib_insert_instance_userFP11SLib_insert(void* self, SLib_insert* ins);
extern "C" void* __ct__29SLib_insert_instance_3dVolumeFP11SLib_insert(void* self, SLib_insert* ins);

// ---- 0x801BE098: SLib_insert_instance factory by type
// NONMATCHING: 95.4% case block layout differs (user range and default)
extern "C" void* fn_801BE098(long type, SLib_insert* ins) {
    void* p;
    switch (type) {
    case 1:
        p = fn_80076B78(0x10);
        if (p) p = __ct__26SLib_insert_instance_pitchFP11SLib_insert(p, ins);
        return p;
    case 2:
        p = fn_80076B78(0x10);
        if (p) p = __ct__28SLib_insert_instance_dopplerFP11SLib_insert(p, ins);
        return p;
    case 3:
        p = fn_80076B78(0x18);
        if (p) p = __ct__27SLib_insert_instance_fadeinFP11SLib_insert(p, ins);
        return p;
    case 4:
        p = fn_80076B78(0x18);
        if (p) p = fn_801C09FC(p, ins);
        return p;
    case 5:
        p = fn_80076B78(0x64);
        if (p) p = __ct__24SLib_insert_instance_panFP11SLib_insert(p, ins);
        return p;
    case 6:
        p = fn_80076B78(0x58);
        if (p) p = __ct__29SLib_insert_instance_3dVolumeFP11SLib_insert(p, ins);
        return p;
    case 7:
        p = fn_80076B78(0x0C);
        if (p) p = fn_801C17B0(p, ins);
        return p;
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
        p = fn_80076B78(0x18);
        if (p) p = __ct__25SLib_insert_instance_userFP11SLib_insert(p, ins);
        return p;
    case 24:
        p = fn_80076B78(0x0C);
        if (p) p = __ct__27SLib_insert_instance_filterFP11SLib_insert(p, ins);
        return p;
    case 25:
        p = fn_80076B78(0x0C);
        if (p) p = fn_801C1AF8(p, ins);
        return p;
    case 26:
        p = fn_80076B78(0x18);
        if (p) p = b_IsEqual__21SLib_aux_vocalmorpherCFPC8SLib_aux(p, ins);
        return p;
    case 27:
        p = fn_80076B78(0x0C);
        if (p) p = __ct__27SLib_insert_instance_dirmicFP11SLib_insert(p, ins);
        return p;
    default:
        return 0;
    }
}

// ---- 0x801BE244: delete helper (frees when flag > 0), returns the pointer
extern "C" void* fn_801BE244(void* p, short flag) {
    if (p && flag > 0) fn_800403C4(lbl_804A807C, p);
    return p;
}

// ---- SLib_insert_3dVolume (layout in the header comment). Constructors are out-of-line functions with the engine symbols.
class SLib_insert_3dVolume {
public:
    virtual ~SLib_insert_3dVolume();
    virtual void v1();
    virtual void Copy(SLib_insert* src);
    virtual SLib_insert_3dVolume* po_Duplicate();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    unsigned long u_GetRAMSize(unsigned long ul) const;
    unsigned short type;                          // +0x04
    unsigned short param;                         // +0x06
    unsigned long w08;                            // +0x08
    unsigned long n0C;                            // +0x0C
    float rng[3][3];                              // +0x10
    MTH_tt_Curve* crv[3];                         // +0x34
    float a40;                                    // +0x40
    float k44[3];                                 // +0x44
    float k50[3];                                 // +0x50
    float k5c[3];                                 // +0x5C
};

// ---- 0x801BE294: SLib_insert_3dVolume::SLib_insert_3dVolume() (out of line, returns this)
extern "C" void* __ct__20SLib_insert_3dVolumeFv(void* self) {
    SLib_insert_3dVolume* o = (SLib_insert_3dVolume*)self;
    fn_801BDF08((char*)self);
    *(void**)self = lbl_8044F42C;
    o->param = 6;
    o->type = 3;
    o->n0C = 1;
    o->a40 = 0.0f;
    o->rng[0][0] = 20.0f;
    o->rng[0][1] = 168.0f;
    o->rng[0][2] = 500.0f;
    o->k44[0] = 2.8205557f;
    o->k50[0] = 0.00014975155f;
    o->k5c[0] = 0.049717516f;
    o->rng[1][0] = 20.0f;
    o->rng[1][1] = 168.0f;
    o->rng[1][2] = 500.0f;
    o->rng[2][0] = 20.0f;
    o->rng[2][1] = 168.0f;
    o->rng[2][2] = 500.0f;
    o->k44[1] = 2.8205557f;
    o->k44[2] = 2.8205557f;
    o->k50[1] = 0.00014975155f;
    o->k50[2] = 0.00014975155f;
    o->k5c[1] = 0.049717516f;
    o->k5c[2] = 0.049717516f;
    for (unsigned long i = 0; i < 3; i++) o->crv[i] = 0;
    return self;
}

// ---- 0x801BE370: SLib_insert_3dVolume::~SLib_insert_3dVolume()
// The clear goes through a raw offset: indexing crv[i] twice lets the compiler keep this+4*i across the call.
SLib_insert_3dVolume::~SLib_insert_3dVolume() {
    for (unsigned long i = 0; i < 3; i++) {
        if (crv[i]) MTH_CurveDestroyFile__FP12MTH_tt_Curve(crv[i]);
        *(MTH_tt_Curve**)((char*)this + 0x34 + i * 4) = 0;
    }
}

// ---- 0x801BE408: SLib_insert_3dVolume::u_GetRAMSize(unsigned long) const
unsigned long SLib_insert_3dVolume::u_GetRAMSize(unsigned long ul) const {
    unsigned long size = 0x68;
    if (ul) {
        for (unsigned long i = 0; i < 3; i++) {
            if (crv[i]) size += fn_801D3548(crv[i], 1);
        }
    }
    return size;
}

// ---- 0x801BE740: SLib_insert_3dVolume::po_Duplicate()
SLib_insert_3dVolume* SLib_insert_3dVolume::po_Duplicate() {
    char* tbl = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long idx = tbl ? *(unsigned long*)(tbl + (*(unsigned long*)(heap + 0x388) << 2)) : 0;
    void* o = fn_800400DC(heap, 0x68, *(unsigned long*)(heap + idx * 0x2C + 0x3C));
    if (o) o = __ct__20SLib_insert_3dVolumeFv(o);
    ((SLib_insert_3dVolume*)o)->Copy((SLib_insert*)this);
    return (SLib_insert_3dVolume*)o;
}

// ---- 0x801BE7DC: SLib_insert_3dVolume::Copy(SLib_insert*)
void SLib_insert_3dVolume::Copy(SLib_insert* src) {
    SLib_insert_3dVolume* s = (SLib_insert_3dVolume*)src;
    n0C = s->n0C;
    rng[0][0] = s->rng[0][0]; rng[0][1] = s->rng[0][1]; rng[0][2] = s->rng[0][2];
    rng[1][0] = s->rng[1][0]; rng[1][1] = s->rng[1][1]; rng[1][2] = s->rng[1][2];
    rng[2][0] = s->rng[2][0]; rng[2][1] = s->rng[2][1]; rng[2][2] = s->rng[2][2];
    a40 = s->a40;
    k44[0] = s->k44[0]; k44[1] = s->k44[1]; k44[2] = s->k44[2];
    k50[0] = s->k50[0]; k50[1] = s->k50[1]; k50[2] = s->k50[2];
    k5c[0] = s->k5c[0]; k5c[1] = s->k5c[1]; k5c[2] = s->k5c[2];
    w08 = s->w08;
    for (unsigned long i = 0; i < 3; i++) {
        if (crv[i]) MTH_CurveDestroyFile__FP12MTH_tt_Curve(crv[i]);
        crv[i] = s->crv[i];
        if (crv[i]) LOA_AddRefToAddress__FPvl(crv[i], 1);
    }
}

// ---- 0x801BE474: SLib_insert_3dVolume::Load(loader, version) (unnamed in the packet)
extern "C" unsigned long fn_8002CC1C(void* pp, long a, long b);
extern "C" void MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref(void* p);
extern "C" void fn_800312A4(unsigned long a, void* b, void (*cb)(void*), void* c, long d);
extern "C" void* lbl_8054DD80;
extern "C" void fn_801BE474(SLib_insert_3dVolume* self, void* pp, unsigned long ver) {
    self->n0C = fn_8002CCDC(pp, 2, 0, 0);
    self->rng[0][0] = fn_8002CE54(pp, 2, 0);
    self->rng[0][1] = fn_8002CE54(pp, 2, 0);
    self->rng[0][2] = fn_8002CE54(pp, 2, 0);
    self->rng[1][0] = fn_8002CE54(pp, 2, 0);
    self->rng[1][1] = fn_8002CE54(pp, 2, 0);
    self->rng[1][2] = fn_8002CE54(pp, 2, 0);
    self->rng[2][0] = fn_8002CE54(pp, 2, 0);
    self->rng[2][1] = fn_8002CE54(pp, 2, 0);
    self->rng[2][2] = fn_8002CE54(pp, 2, 0);
    self->a40 = fn_8002CE54(pp, 2, 0);
    self->k44[0] = fn_8002CE54(pp, 2, 0);
    self->k44[1] = fn_8002CE54(pp, 2, 0);
    self->k44[2] = fn_8002CE54(pp, 2, 0);
    self->k50[0] = fn_8002CE54(pp, 2, 0);
    self->k50[1] = fn_8002CE54(pp, 2, 0);
    self->k50[2] = fn_8002CE54(pp, 2, 0);
    self->k5c[0] = fn_8002CE54(pp, 2, 0);
    self->k5c[1] = fn_8002CE54(pp, 2, 0);
    self->k5c[2] = fn_8002CE54(pp, 2, 0);
    if (ver < 1) return;
    if (ver < 2) {
        self->w08 = 0;
        if (self->n0C & 0x10) self->w08 |= 0x100;
        self->n0C &= ~0x10ul;
        self->n0C &= ~0x20ul;
        unsigned long a = fn_8002CC1C(pp, 2, 0);
        unsigned long b = fn_8002CC1C(pp, 2, 0);
        if ((a & 0xffff) != 0xffff) self->w08 |= 1ul << (a & 0xffff);
        if ((b & 0xffff) != 0xffff) self->w08 |= 0x100;
    } else {
        self->w08 = fn_8002CCDC(pp, 2, 0, 0);
    }
    if (ver < 3) return;
    for (unsigned long i = 0; i < 3; i++) {
        fn_800312A4(fn_8002CCDC(pp, 2, 0, 0), &self->crv[i], MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
    }
}

// ---- SLib_insert_instance_3dVolume
class SLib_insert_instance {
public:
    enum te_Notification { te_Notification_0, te_Notification_1 };
};

class SLib_insert_instance_3dVolume {
public:
    virtual void Notify(SLib_insert_instance::te_Notification n, void* data, unsigned long ul);
    static void CalcOffset(MTH_tt_Vector3* out, SLib_instance* inst, unsigned long ul, long l, void* p);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    unsigned long flags;                          // +0x04
    SLib_insert* ins;                             // +0x08
    char sub[0xC];                                // +0x0C
    float f18;                                    // +0x18
    float a[5][3];                                // +0x1C
};

// ---- 0x801BE908: SLib_insert_instance_3dVolume::SLib_insert_instance_3dVolume(SLib_insert*) (out of line, returns this)
extern "C" void* __ct__29SLib_insert_instance_3dVolumeFP11SLib_insert(void* self, SLib_insert* src) {
    SLib_insert_instance_3dVolume* o = (SLib_insert_instance_3dVolume*)self;
    o->flags = 0;
    *(void**)self = __vt__29SLib_insert_instance_3dVolume;
    *(SLib_insert**)((char*)self + 8) = src;
    fn_8001594C((char*)self + 0x0C);
    o->flags = 1;
    o->flags |= 2;
    o->flags |= 8;
    memset((char*)self + 0x18, 0, 0x40);
    return self;
}

// ---- 0x801BE974: SLib_insert_instance_3dVolume::Notify(te_Notification, void*, unsigned long)
void SLib_insert_instance_3dVolume::Notify(SLib_insert_instance::te_Notification n, void* data, unsigned long ul) {
    switch (n) {
    case 0:
        SetCalcOffsetFunction__17SLib_set_instanceFPFP14MTH_tt_Vector3P13SLib_instanceUllPv_vPv(data, (void*)&CalcOffset, this);
        break;
    case 1:
        fn_801BE9B0(this, data, (void*)ul);
        break;
    }
}

// ---- 0x801BE9B0: per-update routing / curve pass (unnamed; called from Notify(1, set, slib))
extern "C" unsigned long GetOutputFromRouting__4SLibFUl(void* slib, unsigned long mask);
extern "C" void* GetNextActiveMicro__4SLibFRl(void* slib, long* idx);
extern "C" void SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(void* micro, float& f);
extern "C" void fn_801BF1A0(void* self, float* a, float* b, float* c, float* d, void* set, void* micro);
extern "C" long u_GetLfeRank__13SLib_instanceCFv(void* set);
// NONMATCHING (fn_801BE9B0 below): 99.3% logic verified; register allocation of the loop-invariant array pointers and two fcmpu operand orders differ
struct SLib_Channel { unsigned long idx; unsigned long flags; char pad08[4]; long vol; char pad10[0xB8 - 0x10]; };
inline SLib_Channel& SLib_Ch(char* set, unsigned long k) { return (*(SLib_Channel**)(set + 0x224))[k]; }
extern "C" void fn_801BE9B0(void* selfv, void* setv, void* slib) {
    char* self = (char*)selfv;
    char* set = (char*)setv;
    float num = 0.0f;
    float den = num;
    float c78[8];
    float b58[8];
    float a38[8];
    float d18[8];
    unsigned long n = *(unsigned short*)(set + 0x1E0);
    memset(c78, 0, 0x20);
    memset(b58, 0, 0x20);
    unsigned long mask = GetOutputFromRouting__4SLibFUl(slib, *(unsigned long*)(set + 0x19C));
    long idx = 0;
    char* micro = (char*)GetNextActiveMicro__4SLibFRl(slib, &idx);
    while (micro) {
        if (mask & (1ul << *(unsigned long*)(micro + 4))) {
            float out12, out8;
            fn_801BF1A0(self, &out12, &out8, a38, d18, set, micro);
            SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(micro, out8);
            num = out12 * out8 + num;
            den += out8;
            for (unsigned long i = 0; i < n; i++) {
                SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(micro, d18[i]);
                b58[i] = a38[i] * d18[i] + b58[i];
                c78[i] = c78[i] + d18[i];
            }
        }
        micro = (char*)GetNextActiveMicro__4SLibFRl(slib, &idx);
    }
    long vol = 0;
    if (den != 0.0f) {
        vol = (long)(0.5f + num / den);
        *(long*)(set + 0x78) += vol;
    }
    if (*(unsigned long*)(set + 0x220) > 1) {
        unsigned long others = 0;
        if (*(unsigned long*)(*(char**)(self + 8) + 8) & 0x1FF) {
            unsigned long rank = (*(unsigned long*)(*(char**)(self + 8) + 8) & 0x100) ? (unsigned long)u_GetLfeRank__13SLib_instanceCFv(set) : (unsigned long)-1;
            unsigned long j;
            unsigned long m = 0;
            for (j = 0; j < n; j++) {
                if (j != rank && (*(unsigned long*)(*(char**)(self + 8) + 8) & (1ul << j))) m |= 1ul << j;
            }
            others = ~m;
        }
        for (unsigned long k = 0; k < *(unsigned long*)(set + 0x220); k++) {
            if (others & (1ul << SLib_Ch(set, k).idx)) {
                SLib_Ch(set, k).vol -= vol;
                SLib_Ch(set, k).flags |= 4;
            } else if (SLib_Ch(set, k).flags & 0x20) {
                unsigned long c = SLib_Ch(set, k).idx;
                if (c78[c] != 0.0f) {
                    b58[c] = b58[c] / c78[c];
                    SLib_Ch(set, k).vol += (long)(0.5f + b58[c]);
                }
                SLib_Ch(set, k).vol -= vol;
                SLib_Ch(set, k).flags |= 4;
            }
        }
    }
}

// ---- 0x801BECD4: SLib_insert_instance_3dVolume::CalcOffset(MTH_tt_Vector3*, SLib_instance*, unsigned long, long, void*)
extern "C" void* pt_GetChannelItem__13SLib_instanceFUl(void* inst, unsigned long ch);
extern "C" void* pt_GetMicroOrientation__4SLibFl(void* slib, long ch);
extern "C" void fn_80010CE0(void* out, const void* in, const void* m);
extern "C" float MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(const void* a, const void* b);
// Paired-single 3-float copy (same asm as MTH_M_VecCopy in lyn.h, which this file does not include)
#define SLib_VecCopy(d, s) { register float* _d = (d); register const float* _s = (s); asm { psq_l f0, 0(_s), 0, 0; psq_st f0, 0(_d), 0, 0; psq_l f0, 8(_s), 1, 0; psq_st f0, 8(_d), 1, 0 } }
#define SLib_VecCopyF1(d, s) { register float* _d = (d); register const float* _s = (s); asm { psq_l f1, 0(_s), 0, 0; psq_st f1, 0(_d), 0, 0; psq_l f0, 8(_s), 1, 0; psq_st f0, 8(_d), 1, 0 } }
// NONMATCHING: 96.7% logic verified block by block; the target keeps the second copy in f0 and a few reloads differ in register choice
void SLib_insert_instance_3dVolume::CalcOffset(MTH_tt_Vector3* out, SLib_instance* inst, unsigned long ul, long l, void* p) {
    char* I = (char*)inst;
    char* m26 = I + 0xD8;
    if (ul != 0xFFFFFFFFul) {
        char* item = (char*)pt_GetChannelItem__13SLib_instanceFUl(inst, ul);
        if (*(unsigned long*)(item + 0x04) & 0x20) m26 = item + 0x88;
    }
    fn_8001594C(out);
    float* o = (float*)out;
    float vA[3];
    float tmp[3];
    float t[3];
    unsigned long n = *(unsigned long*)(*(char**)((char*)p + 0x08) + 0x0C);
    if (n & 1) {
        float a40 = *(float*)(*(char**)((char*)p + 0x08) + 0x40);
        if (a40 == 0.0f) return;
        if (n & 2) { SLib_VecCopyF1(vA, (const float*)(I + 0xE4)); }
        else if (n & 4) { SLib_VecCopyF1(vA, (const float*)(I + 0xF4)); }
        else if (n & 8) { SLib_VecCopyF1(vA, (const float*)(I + 0x104)); }
        else return;
        SLib_VecCopyF1(tmp, vA);
        fn_80010CE0(t, pt_GetMicroOrientation__4SLibFl(*(void**)(I + 0x04), l), m26);
        float d = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(t, tmp);
        float f;
        if (d >= 0.0f) {
            float A = *(float*)(*(char**)((char*)p + 0x08) + 0x40);
            f = (float)__fsel(0.5f * A - d, d, 0.5f * A);
        } else {
            float na = -*(float*)(*(char**)((char*)p + 0x08) + 0x40);
            f = (float)__fsel(-(0.5f * na - d), d, 0.5f * na);
        }
        o[0] = tmp[0] * f;
        o[1] = tmp[1] * f;
        o[2] = tmp[2] * f;
    } else {
        fn_80010CE0(t, pt_GetMicroOrientation__4SLibFl(*(void**)(I + 0x04), l), m26);
        if (!(*(unsigned long*)(*(char**)((char*)p + 0x08) + 0x0C) & 2)) {
            SLib_VecCopy(tmp, (const float*)(I + 0xE4));
            float d = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(t, tmp);
            float f;
            if (d >= 0.0f) {
                float r = *(float*)(*(char**)((char*)p + 0x08) + 0x10);
                f = (float)__fsel(r - d, d, r);
            } else {
                float nr = -*(float*)(*(char**)((char*)p + 0x08) + 0x10);
                f = (float)__fsel(d - nr, d, nr);
            }
            o[0] = tmp[0] * f;
        }
        if (!(*(unsigned long*)(*(char**)((char*)p + 0x08) + 0x0C) & 4)) {
            SLib_VecCopy(tmp, (const float*)(I + 0xF4));
            float d = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(t, tmp);
            float f;
            if (d >= 0.0f) {
                float r = *(float*)(*(char**)((char*)p + 0x08) + 0x1C);
                f = (float)__fsel(r - d, d, r);
            } else {
                float nr = -*(float*)(*(char**)((char*)p + 0x08) + 0x1C);
                f = (float)__fsel(d - nr, d, nr);
            }
            o[1] = tmp[1] * f;
        }
        if (!(*(unsigned long*)(*(char**)((char*)p + 0x08) + 0x0C) & 8)) {
            SLib_VecCopy(tmp, (const float*)(I + 0x104));
            float d = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(t, tmp);
            float f;
            if (d >= 0.0f) {
                float r = *(float*)(*(char**)((char*)p + 0x08) + 0x28);
                f = (float)__fsel(r - d, d, r);
            } else {
                float nr = -*(float*)(*(char**)((char*)p + 0x08) + 0x28);
                f = (float)__fsel(d - nr, d, nr);
            }
            o[2] = tmp[2] * f;
        }
    }
}

// ---- 0x801BF024: SLib_insert_instance_3dVolume::i_CalcVolume-style pass (unnamed); writes a scale to *pf
extern "C" void* pt_GetMicroOrientation__4SLibFl(void* slib, long ch);
extern "C" long i_SphericComputing__29SLib_insert_instance_3dVolumeFP13SLib_instancePC14MTH_tt_Vector3PC14MTH_tt_Vector3(void* self, void* inst, const void* vec, const void* orient);
extern "C" long i_AxisComputing__29SLib_insert_instance_3dVolumeFP13SLib_instancePC14MTH_tt_Vector3PC14MTH_tt_Vector3l(void* self, void* inst, const void* vec, const void* orient, long axis);
extern "C" float PSVECMag(const void* v);   // SDK: f32 PSVECMag(const Vec*)
// NONMATCHING: 99.7% logic verified; the final tmp[] sum loads its three slots in a different order
extern "C" long fn_801BF024(void* self, float* pf, void* inst, const float* vec, void* micro) {
    float off[3];
    float sum[3];
    long tmp[3];
    float t[3];
    void* orient = pt_GetMicroOrientation__4SLibFl(*(void**)((char*)inst + 0x04), *(long*)((char*)micro + 0x04));
    SLib_insert_instance_3dVolume::CalcOffset((MTH_tt_Vector3*)off, (SLib_instance*)inst, 0xFFFFFFFFul, *(long*)((char*)micro + 0x04), self);
    {
        register const float* _v = vec;
        register const float* _o = off;
        register float* _s = sum;
        register float vb, va, ob, oa;
        asm { psq_l va, 0(_v), 0, 0; psq_l oa, 0(_o), 0, 0; psq_l ob, 8(_o), 1, 0; psq_l vb, 8(_v), 1, 0; ps_add va, oa, va; ps_add vb, ob, vb; psq_st va, 0(_s), 0, 0; psq_st vb, 8(_s), 1, 0 }
    }
    fn_80010CE0(t, orient, sum);
    // the target rounds the result with frsp as if PSVECMag returned double: call it through a double-returning cast
    float mag = (float)((double (*)(const void*))PSVECMag)(t);
    *pf = mag;
    *pf = (mag < 0.00001f) ? 100000.0f : 1.0f / mag;
    long ret = 0;
    char* ins = *(char**)((char*)self + 0x08);
    unsigned long n = *(unsigned long*)(ins + 0x0C);
    if (n & 1) {
        return i_SphericComputing__29SLib_insert_instance_3dVolumeFP13SLib_instancePC14MTH_tt_Vector3PC14MTH_tt_Vector3(self, inst, sum, orient);
    }
    if (n & 0xE) {
        for (long i = 0; i < 3; i++) {
            if (*(unsigned long*)(*(char**)((char*)self + 0x08) + 0x0C) & (2ul << i)) tmp[i] = i_AxisComputing__29SLib_insert_instance_3dVolumeFP13SLib_instancePC14MTH_tt_Vector3PC14MTH_tt_Vector3l(self, inst, vec, orient, i);
            else tmp[i] = 0;
        }
        ret = tmp[1] + (tmp[2] + tmp[0]);
    }
    return ret;
}

// ---- 0x801BF1A0: per-micro sub-pass (unnamed); fills out12, out8 and the d18 / a38 arrays
extern "C" long fn_801BF024(void* self, float* pf, void* inst, const float* vec, void* micro);
// NONMATCHING: 99.6% register allocation of the loop pointers differs
extern "C" void fn_801BF1A0(void* self, float* out12, float* out8, float* a38, float* d18, void* setv, void* micro) {
    char* set = (char*)setv;
    *out8 = 0.0f;
    memset(d18, 0, 0x20);
    void* orient = pt_GetMicroOrientation__4SLibFl(*(void**)(set + 0x04), *(long*)((char*)micro + 0x04));
    if (!orient) return;
    long ret = fn_801BF024(self, out8, set, (const float*)(set + 0xD8), micro);
    *out12 = (float)ret;
    unsigned long n = *(unsigned long*)(set + 0x220);
    unsigned long mask = 0;
    for (unsigned long i = 0; i < n; i++) mask |= *(unsigned long*)(*(char**)(set + 0x224) + i * 0xB8 + 0x04);
    if (mask & 0x20) {
        for (unsigned long i = 0; i < *(unsigned long*)(set + 0x220); i++) {
            char* e = *(char**)(set + 0x224) + i * 0xB8;
            if (*(unsigned long*)(e + 0x04) & 0x20) {
                unsigned long idx = *(unsigned long*)e;
                long r = fn_801BF024(self, &d18[idx], set, (const float*)(e + 0x88), micro);
                a38[idx] = (float)r;
            }
        }
    }
}

// ---- 0x801BECD4 area: i_SphericComputing(SLib_instance*, const MTH_tt_Vector3*, const MTH_tt_Vector3*) (0x801BF314)
extern "C" void* GetGroupInsert__4SLibFUll(void* slib, unsigned long n, long k);
extern "C" float fn_801BC674(float x);
extern "C" double fn_802B845C(float base, float exponent);
extern "C" float fn_80016250(float x);
extern "C" long iGetiVolFromfVol__4SLibFf(float f);   // static SLib::iGetiVolFromfVol(float)
extern "C" float MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(const void* curve, float f);
template <class T> void SLib_Clamp(T& v, T lo, T hi);
template <class T> T SLib_Blend(T a, T b, float f);
extern "C" long i_SphericComputing__29SLib_insert_instance_3dVolumeFP13SLib_instancePC14MTH_tt_Vector3PC14MTH_tt_Vector3(void* selfv, void* inst, const void* vec, const void* orient) {
    char* self = (char*)selfv;
    char* slib = (char*)inst;
    float t[3];
    fn_80010CE0(t, orient, vec);
    float dist = PSVECMag(t);
    float* crv = *(float**)(*(char**)(self + 0x08) + 0x34);
    if (!crv) {
        float f31 = *(float*)(*(char**)(self + 0x08) + 0x10);
        float f30 = *(float*)(*(char**)(self + 0x08) + 0x14);
        float f29 = *(float*)(*(char**)(self + 0x08) + 0x18);
        float f28 = 1.0f;
        float* g = (float*)GetGroupInsert__4SLibFUll(*(void**)(slib + 0x04), *(unsigned long*)(slib + 0x19C), 2);
        if (g) {
            f31 = SLib_Blend<float>(*(float*)(*(char**)(self + 0x08) + 0x10), *(float*)(*(char**)(self + 0x08) + 0x10) * g[3], g[2]);
            f30 = SLib_Blend<float>(*(float*)(*(char**)(self + 0x08) + 0x14), *(float*)(*(char**)(self + 0x08) + 0x14) * g[4], g[2]);
            f29 = SLib_Blend<float>(*(float*)(*(char**)(self + 0x08) + 0x18), *(float*)(*(char**)(self + 0x08) + 0x18) * g[5], g[2]);
            if (f30 < f31 || f29 < f30) {
                f31 = *(float*)(*(char**)(self + 0x08) + 0x10);
                f30 = *(float*)(*(char**)(self + 0x08) + 0x14);
                f29 = *(float*)(*(char**)(self + 0x08) + 0x18);
            }
            f28 = g[6];
        }
        if (dist <= f31) return 0;
        if (dist <= f30) {
            float q = 1000.0f * fn_801BC674(f31 / dist);
            q *= *(float*)(*(char**)(slib + 0x04) + 0x9DC);
            q *= *(float*)(*(char**)(self + 0x08) + 0x44);
            q *= f28;
            return (long)(0.5f + q);
        }
        if (f29 > 0.0f) {
            float v;
            f28 *= *(float*)(*(char**)(slib + 0x04) + 0x9DC);
            if (!(fn_80016250(f28 - 1.0f) < 0.0000001f)) {
                f28 *= *(float*)(*(char**)(self + 0x08) + 0x44);
                if (!(fn_80016250(*(float*)(self + 0x18) - f28) < 0.0000001f)
                    || !(fn_80016250(*(float*)(self + 0x1C) - f31) < 0.0000001f)
                    || !(fn_80016250(*(float*)(self + 0x34) - f30) < 0.0000001f)
                    || !(fn_80016250(*(float*)(self + 0x28) - f29) < 0.0000001f)) {
                    float p = (float)fn_802B845C(f31 / f30, 0.5f * f28);
                    *(float*)(self + 0x18) = f28;
                    *(float*)(self + 0x1C) = f31;
                    *(float*)(self + 0x28) = f29;
                    *(float*)(self + 0x34) = f30;
                    *(float*)(self + 0x4C) = p;
                    *(float*)(self + 0x40) = p / (f29 - f30);
                }
                v = *(float*)(self + 0x40) * (f30 - dist) + *(float*)(self + 0x4C);
            } else {
                v = *(float*)(*(char**)(self + 0x08) + 0x50) * (f30 - dist) + *(float*)(*(char**)(self + 0x08) + 0x5C);
            }
            return iGetiVolFromfVol__4SLibFf(v);
        }
        return iGetiVolFromfVol__4SLibFf(*(float*)(*(char**)(self + 0x08) + 0x5C));
    } else {
        SLib_Clamp<float>(dist, crv[0], crv[1]);
        return (long)(100.0f * MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(*(void**)(*(char**)(self + 0x08) + 0x34), dist) + 0.5f);
    }
}
