// Sound library (SLib) instance and soundbank helpers of the LyN engine, functions 0x801D0554-0x801D11C0.
// Packet D0438. The soundbank functions (801D0AE4-801D0FE0) are SLib_tt_SoundBank members; the SLib_wave
// block (801D0FE0-801D1130) is written with the object's real offsets as a local struct.
#include "LyN/lyn.h"

class SLib;
class SLib_smx;
class SLib_smx_instance;
class SLib_instance;
class SLib_aux;
class SLib_aux_slot;
class SLib_aux_user_instance;
class SLib_tt_SoundBank;
class SLib_wave;
class SLib_wave_obj;
class SLib_file;
class SLib_ssi_file;
struct SLib_container;
struct SLib_elem;

extern char lbl_804A807C[0x480];          // engine heap (K3D heap manager)
extern void* lbl_8054E004;                // SLib manager object (virtual)

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" long fn_80031E0C(void* p);
extern "C" void fn_801C50C4(SLib_smx_instance* self, const SLib* s);
extern "C" void fn_801C9E50(void* mixer, SLib_container* c, float f, unsigned long n, SLib_smx_instance* self);
extern "C" void* fn_8003101C(void* h, void* self, unsigned long* cnt, long a, long b, long c);
extern "C" void fn_800312A4(void* a, void** out, void* cb, void* ctx, long flags);
extern "C" void fn_801E98B0();            // callback passed to fn_800312A4
extern "C" void fn_801E9C3C(void* mgr, void* item);
extern "C" void fn_8002CCDC(void* p, long a, long b, long c);
extern "C" void fn_8002D720(long a, void* p, long b, long c, long d);
extern "C" void fn_801D23E8(void* w);
extern "C" void fn_801D2450(void* w, long a);
extern "C" void fn_801D0F34(SLib_tt_SoundBank* b);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void LOA_AddRefToAddress(void* p, long n);

// Layout notes: smx instance +0x0C smp, +0x14 state kind, +0x44/+0x78 volume ints, +0x230 state,
// +0x234 fade time, +0x238 volume int, +0x23C volume float, +0x240 countdown, +0x244 + 12*k: per-kind
// { count, item array, aux object }.
struct SLib_ent {
    unsigned long n;                       // +0x00
    void** arr;                            // +0x04 aux user instances
    SLib_aux* aux;                         // +0x08
};

class SLib_instance {
public:
    static void CalcVolume(long* out, long a, long b);
    void Stop();
};

class SLib_smx_instance : public SLib_instance {
public:
    bool u_PrivIsRunning() const;
    void UpdateCurrData(const SLib* s);
    float f_GetTotalTime();
    void ActivateInsert(unsigned long a, unsigned long b);
    void NotifyAuxInsert(unsigned long a) const;
    SLib_aux* po_GetAuxSettings(long k) const;

    char p0[0x0C];
    SLib_smx* smp;                         // +0x0C
    char p1[0x14 - 0x10];
    long k14;                              // +0x14
    char p2[0x44 - 0x18];
    long i44;                              // +0x44
    char p3[0x78 - 0x48];
    long i78;                              // +0x78
    char p4[0x230 - 0x7C];
    long state;                            // +0x230
    float f234;                            // +0x234
    long i238;                             // +0x238
    float f23c;                            // +0x23C
    float f240;                            // +0x240
    SLib_ent ent[4];                       // +0x244, stride 12
};

class SLib_smx {
public:
    long i_GetFadeInVolume(float f, unsigned long* flags) const;
    long i_GetFadeOutVolume(float f, unsigned long* flags) const;
    float f_GetMorphIn(float f) const;
    float f_GetMorphOut(float f) const;

    char p0[4];
    unsigned short type;                   // +0x04
    char p1[0x10 - 0x06];
    long n10;                              // +0x10
    SLib_container** arr14;                // +0x14
    char p2[0x24 - 0x18];
    unsigned long n24;                     // +0x24
    float f28;                             // +0x28
    char p3[0x34 - 0x2C];
    SLib_aux* a34[4];                      // +0x34
};

struct SLib_elem {
    char p0[8];
    float f08;                             // +0x08
};

struct SLib_container {
    char p0[0x0C];
    long n0c;                              // +0x0C
    char p1[0x24 - 0x10];
    SLib_elem** arr24;                     // +0x24
};

class SLib_ssi_file {
public:
    void Copy(const SLib_file* f);
};

class SLib {
public:
    static float fGetfVolFromiVol(long i);
    void SoundBankDestroy(SLib_tt_SoundBank* b);

    char p0[0x9D0];
    float dt;                              // +0x9D0 frame time
    char p1[0xA3C - 0x9D4];
    void* mixer;                           // +0xA3C
    char p2[0xA54 - 0xA40];
    SLib_aux_slot* slot[4];                // +0xA54
};

class SLib_aux_slot {
public:
    void PostRequest(SLib_smx_instance* inst);
};

class SLib_aux_user_instance {
public:
    enum te_Notification { te_NOTIFICATION_0 };
    void Activate(unsigned long b);
    void Notify(te_Notification n, const SLib_smx_instance* smx, SLib_aux* aux);
};

class SLib_tt_SoundBank {
public:
    void Init();
    void Reinit();
    void Destroy();
    unsigned long n0;                      // +0x00 count
    void** arr4;                           // +0x04
    void** arr8;                           // +0x08 previous array
    unsigned long f0c;                     // +0x0C flags
};

struct SLib_tt_Entry {                     // 12-byte entry
    void* a;                               // +0x00
    unsigned long flags;                   // +0x04 (0x10000000 = skip)
    void* c;                               // +0x08
};

struct SLib_tt_Src {
    unsigned long n;                       // +0x00
    void** items;                          // +0x04
};

class SLib_mgr_ {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void* item);
};

class SLib_wave_obj {
public:
    virtual void d0(long deleting);
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual long d10(long a);
    long f4;
    unsigned long flags8;                  // +0x08 bit 0x8 selects the extra size
};

class SLib_wave {
public:
    void ReleaseDataBuffer();
    char p0[0x38];
    long f38;                              // +0x38
    SLib_wave_obj* f3c;                    // +0x3C
    short h40;                             // +0x40
    short h42;                             // +0x42
    long f44;                              // +0x44
    long f48;                              // +0x48
    long f4c;                              // +0x4C count
    void* f50;                             // +0x50
    void* f54;                             // +0x54
    long f58;
    long f5c;
    long f60;
    long f64;
    long f68;
    long f6c;
};

class SLib_bridge {
public:
    class LOA {
    public:
        class tt_File;
    };
};
struct SLib_aux_agccompressor_eax;
template<class T> class SLib_aux_type_supported {
public:
    long b_Load(SLib_bridge::LOA::tt_File& f);
};

// ---------------------------------------------------------------------------------------------------------------
// 801D0554
bool SLib_smx_instance::u_PrivIsRunning() const {
    long s = this->state;
    if (s == 1) return true;
    if (s == 2) return true;
    return s == 3;
}

// NONMATCHING: 97.4% the target stores f23c right after the morph call in the fade-in and fade-out cases (ours schedules
// the two f234 reads first, f2 instead of f1); logic verified, ~8 variants (compound +=, volatile, const casts) unchanged
// 801D0588
void SLib_smx_instance::UpdateCurrData(const SLib* s) {
    SLib_smx* smp = (this->smp->type == 5) ? this->smp : 0;
    fn_801C50C4(this, s);
    // the target reads the kind word again for the second compare (volatile forces the reload)
    if (this->k14 != 1 && *(volatile long*)&this->k14 != 3) return;
    if (this->f240) {
        this->f240 = this->f240 - s->dt;
        if (this->f240 <= 0.0f) {
            this->f240 = 0.0f;
            ((SLib_ssi_file*)s)->Copy((const SLib_file*)this);
        }
    }
    unsigned long flags = 0;
    switch (this->state) {
    case 0:
        this->f234 = 0.0f;
        this->i238 = smp->i_GetFadeInVolume(0.0f, &flags);
        this->f23c = 0.0f;
        break;
    case 1:
        this->i238 = smp->i_GetFadeInVolume(this->f234, &flags);
        this->f23c = smp->f_GetMorphIn(this->f234);
        this->f234 = this->f234 + s->dt;
        if (flags != 0) this->state = 2;
        break;
    case 2:
        this->f234 = 0.0f;
        this->i238 = 0;
        this->f23c = 1.0f;
        break;
    case 3:
        this->i238 = smp->i_GetFadeOutVolume(this->f234, &flags);
        this->f23c = smp->f_GetMorphOut(this->f234);
        this->f234 = this->f234 + s->dt;
        if (flags != 0) {
            this->Stop();
            this->state = 0;
        }
        break;
    }
    long v1;
    SLib_instance::CalcVolume(&v1, this->i78, this->i44);
    float f1 = SLib::fGetfVolFromiVol(v1);
    float f0 = this->f23c * f1;
    long vol = this->i78 + this->i238;
    this->f23c = f0;
    this->i78 = vol;
    long v2;
    SLib_instance::CalcVolume(&v2, vol, this->i44);
    float f31 = SLib::fGetfVolFromiVol(v2);

    for (long j = 0; j < smp->n10; j++) {
        SLib_container* c = smp->arr14[j];
        for (long i = 0; i < c->n0c; i++) c->arr24[i]->f08 = f31;
        fn_801C9E50(s->mixer, c, f31, smp->n24, this);
    }
    this->NotifyAuxInsert(3);
    for (long k = 0; k < 4; k++) {
        if (smp->a34[k] != 0) s->slot[k]->PostRequest(this);
    }
}

// 801D0840
extern "C" void* fn_801D0840(void*) {
    return 0;
}

// 801D0848
extern "C" long fn_801D0848(void*, unsigned long) {
    return 0;
}

// 801D0850
extern "C" void fn_801D0850(void*, float) {
}

// 801D0854
float SLib_smx_instance::f_GetTotalTime() {
    SLib_smx* p = (this->smp->type == 5) ? this->smp : 0;
    if (p == 0) return 0.0f;
    float t = p->f28;
    if (t) return t;
    return -1.0f;
}

// 801D0894
void SLib_smx_instance::ActivateInsert(unsigned long a, unsigned long b) {
    SLib_smx* smp = (this->smp->type == 5) ? this->smp : 0;
    if (smp == 0) return;
    for (unsigned long k = 0; k < 4; k++) {
        SLib_ent* e = &this->ent[k];
        if (e->n == 0) continue;
        for (unsigned long j = 0; j < e->n; j++) {
            void* item = e->arr[j];
            void* vt = *(void**)item;
            if (a == *(unsigned long*)vt) ((SLib_aux_user_instance*)item)->Activate(b);
        }
    }
}

// 801D094C
void SLib_smx_instance::NotifyAuxInsert(unsigned long a) const {
    for (unsigned long k = 0; k < 4; k++) {
        for (unsigned long j = 0; j < this->ent[k].n; j++) {
            ((SLib_aux_user_instance*)this->ent[k].arr[j])->Notify(
                (SLib_aux_user_instance::te_Notification)a, this, this->ent[k].aux);
        }
    }
}

// 801D09CC
SLib_aux* SLib_smx_instance::po_GetAuxSettings(long k) const {
    const SLib_ent* e = &this->ent[k];
    if (e->n != 0) return e->aux;
    SLib_smx* p = (this->smp->type == 5) ? this->smp : 0;
    return p->a34[k];
}

// 801D0A10
extern "C" void fn_801D0A10(void*, unsigned long) {
}

// 801D0A14
extern "C" void fn_801D0A14(void*, unsigned long) {
}

// 801D0A18
extern "C" unsigned long fn_801D0C7C(SLib_tt_SoundBank* b, SLib_tt_Entry* e, unsigned long n);
extern "C" SLib_tt_SoundBank* fn_801D0A18(void* self) {
    unsigned long cnt;
    void* entries = fn_8003101C(*(void**)self, self, &cnt, 1, 0, -1);
    if (entries != 0 && cnt != 0) {
        SLib_tt_SoundBank* bank = (SLib_tt_SoundBank*)fn_8001CBD8(lbl_804A807C, 0x10);
        bank->Init();
        fn_801D0C7C(bank, (SLib_tt_Entry*)entries, cnt);
        entries = fn_8003101C(*(void**)self, self, &cnt, 0, 0, -1);
        if (entries != 0 && cnt != 0) {
            ((SLib_aux_type_supported<SLib_aux_agccompressor_eax>*)bank)->b_Load(*(SLib_bridge::LOA::tt_File*)entries);
        }
        return bank;
    }
    return 0;
}

// 801D0AE4
void SLib::SoundBankDestroy(SLib_tt_SoundBank* b) {
    if (b == 0) return;
    if (fn_80031E0C(b) == 0) return;
    b->Destroy();
    fn_800403C4(lbl_804A807C, b);
}

// 801D0B3C
void SLib_tt_SoundBank::Init() {
    this->n0 = 0;
    this->arr4 = 0;
    this->arr8 = 0;
    this->f0c = 0;
}

// 801D0B54
void SLib_tt_SoundBank::Reinit() {
    if (this->f0c & 4) return;
    if (this->arr8 != 0) fn_801D0F34(this);
}

// 801D0B78
void SLib_tt_SoundBank::Destroy() {
    if (this->arr8 != 0) fn_801D0F34(this);
    for (unsigned long i = 0; i < this->n0; i++) {
        if (this->arr4[i] != 0) fn_801E9C3C(lbl_8054E004, this->arr4[i]);
    }
    if (this->arr4 != 0) fn_800403C4(lbl_804A807C, this->arr4);
    this->arr4 = 0;
}

// 801D0C08
template<> long SLib_aux_type_supported<SLib_aux_agccompressor_eax>::b_Load(SLib_bridge::LOA::tt_File& f) {
    unsigned long local = (unsigned long)&f;
    fn_8002CCDC(&local, 2, 0, 0);
    for (unsigned long i = 0; i < *(unsigned long*)this; i++) {
        fn_8002D720(0, &local, 0x80, 1, 0);
    }
    return (long)local;
}

// 801D0C7C
extern "C" unsigned long fn_801D0C7C(SLib_tt_SoundBank* b, SLib_tt_Entry* e, unsigned long n) {
    b->arr8 = 0;
    b->n0 = 0;
    b->arr4 = 0;
    for (unsigned long i = 0; i < n; i++) {
        if (!(e[i].flags & 0x10000000)) b->n0++;
    }
    if (b->n0 != 0) {
        b->arr4 = (void**)fn_8001CBD8(lbl_804A807C, b->n0 << 2);
        for (unsigned long i = 0; i < n; i++) {
            if (e[i].flags & 0x10000000) continue;
            if (e[i].a != 0) {
                fn_800312A4(e[i].a, &b->arr4[i], (void*)fn_801E98B0, e[i].c, 0);
            } else {
                b->arr4[i] = 0;
            }
        }
    }
    return b->n0;
}

// 801D0D84
extern "C" long fn_801D0D84(SLib_tt_SoundBank* b, SLib_tt_Src* src, unsigned long flags) {
    if (b->n0 >= src->n) {
        if (b->arr8 != 0) fn_801D0F34(b);
        b->arr8 = b->arr4;
        b->arr4 = (void**)fn_8001CBD8(lbl_804A807C, b->n0 << 2);
        memcpy(b->arr4, b->arr8, b->n0 << 2);
        b->f0c = b->f0c | (flags & 7);
        unsigned long i;
        if (flags & 1) {
            for (i = 0; i < src->n; i++) {
                void** it = src->items;
                if (it[i] != 0) {
                    b->arr4[i] = it[i];
                    LOA_AddRefToAddress(it[i], 1);
                } else if (b->arr8[i] != 0) {
                    LOA_AddRefToAddress(b->arr8[i], 1);
                }
            }
        } else {
            for (i = 0; i < src->n; i++) {
                if (b->arr4[i] == 0 && src->items[i] != 0) {
                    b->arr4[i] = src->items[i];
                    LOA_AddRefToAddress(b->arr4[i], 1);
                } else if (b->arr8[i] != 0) {
                    LOA_AddRefToAddress(b->arr8[i], 1);
                }
            }
        }
        for (unsigned long j = i; j < b->n0; j++) {
            if (b->arr8[j] != 0) LOA_AddRefToAddress(b->arr8[j], 1);
        }
        return 1;
    }
    return 0;
}

// 801D0F34
extern "C" void fn_801D0F34(SLib_tt_SoundBank* b) {
    if (b->arr8 == 0) return;
    for (unsigned long i = 0; i < b->n0; i++) {
        if (b->arr4[i] != 0) ((SLib_mgr_*)lbl_8054E004)->v6(b->arr4[i]);
    }
    fn_800403C4(lbl_804A807C, b->arr4);
    b->arr4 = b->arr8;
    b->arr8 = 0;
    b->f0c = b->f0c & ~7u;
}

// 801D0FD8
extern "C" void fn_801D0FD8(void*) {
}

// 801D0FDC
extern "C" void fn_801D0FDC(void*) {
}

// 801D0FE0
extern "C" SLib_wave* fn_801D0FE0(SLib_wave* w) {
    fn_801D23E8(w);
    w->f3c = 0;
    w->h40 = 0;
    w->h42 = 0;
    w->f44 = 0;
    w->f48 = 0;
    w->f58 = 0;
    w->f5c = 0;
    w->f60 = 0;
    w->f64 = 0;
    w->f68 = 0;
    w->f6c = 0;
    memset(&w->f4c, 0, 0xC);
    return w;
}

// The nested repeated null tests are what the target has (the inlined delete of the 0x50 buffer and of the 0x3C object
// each test their pointer again).
// 801D1050
extern "C" SLib_wave* fn_801D1050(SLib_wave* w, short flags) {
    if (w != 0) {
        if (w->f50 != 0) { void* b50 = w->f50; if (b50 != 0) fn_800403C4(lbl_804A807C, (char*)b50 - 0x10); }
        void* p54 = w->f54;
        w->f50 = 0;
        w->f4c = 0;
        if (p54 != 0) fn_800403C4(lbl_804A807C, p54);
        w->f54 = 0;
        w->ReleaseDataBuffer();
        if (w->f3c != 0) { if (w->f3c != 0) w->f3c->d0(1); }
        w->f3c = 0;
        fn_801D2450(w, -1);
        if (flags > 0) fn_800403C4(lbl_804A807C, w);
    }
    return w;
}

// 801D1130
extern "C" long fn_801D1130(SLib_wave* w) {
    long x = w->f4c;
    long a = x * 0x14;
    long b = x << 1;
    long r = a + 0x70;
    r = r + b;
    if (w->f38 != 0) r += 0xC;
    if (w->f3c != 0) {
        r += w->f3c->d10(1);
        if (w->f3c->flags8 & 8) r += w->f68;
    }
    return r;
}
