// SLib_instance (sound instance) members and helpers, engine functions 0x801C4630-0x801C5DDC.
// Note: fn_801C4630 is a two-output pan blend helper (not SLib_insert_filter::Load as the R4 hint suggests).
// Layout (from the asm): vptr +0x00, flags +0x08 (0x20 / 0x40000 / 0x2000000 bits used), SLib_file* +0x0C,
// play argument +0x10, state +0x14, rq state +0x18, pause flags +0x1C (low 9 bits), volume part +0x44,
// volume sum +0x78, remaining time float +0x194, u16 counter +0x1E2, pan/vector blocks +0xAC..0x154,
// records of 0xB8 bytes at +0x224 (count u32 at +0x220), queues: ptr[0..1] at +0x1FC, count[0..1] at +0x204.
// Vtable slots: call offset 8 + 4*k is virtual number k in declaration order below.

#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_tt_Matrix44, MTH_M_VecCopy

struct SLib;
struct SLib_file;
class SLib_instance;
extern "C" void fn_801C4EA4(void* p, const void* snd);

extern char lbl_804A807C[0x480];                       // engine heap (K3D heap manager)
extern char lbl_8044F5F8[];                            // vtable of SLib_instance
extern const long lbl_8042AA20[];                            // SLib_Blend tables
extern const long lbl_8042A620[];
extern const long lbl_8042A220[];
extern char* lbl_8054E004;                             // global SLib object pointer

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" char* fn_8006D108(void* p, long a, long b);
extern "C" void fn_80036CC0(void* dst, const void* src);
extern "C" void fn_80010CE0(void* out, const void* a, const void* b);
extern "C" void fn_800865BC(void* v, float s);
extern "C" void fn_801B7764(void* a, void* b);
extern "C" void fn_801B76C4(void* a, void* b);
extern "C" void fn_801C6FE8(void* self, long state);
extern "C" void Free__15SLib_InstanceIdFP13SLib_instance(void* self);
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m);
template <class T> T SLib_Blend(T a, T b, float f);

#define SLI(T, off) (*(T*)((char*)this + (off)))
#define SLP(T, p, off) (*(T*)((char*)(p) + (off)))

// Vector copies with register-variable asm (MTH_M_VecCopy names f0 physically, which keeps the compiler off f0
// for the whole function; these let it allocate f0/f1 as the original did). Copy2: xy and z in two registers.
#define SLI_VecCopy2(d, s) { register char* _d = (d); register char* _s = (s); register float _b; register float _a; asm { psq_l _a, 0(_s), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _a, 0(_d), 0, 0; psq_st _b, 8(_d), 1, 0 } }
#define SLI_VecCopy1(d, s) { register char* _d = (char*)(d); register char* _s = (char*)(s); register float _t; asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }

struct SLib {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual long s16() const;                           // 0x48: channel count
};

class SLib_instance {
public:
    struct tt_QueueItem { unsigned long w0; unsigned long w1; };
    enum te_InstanceState { IS_0, IS_1, IS_2, IS_3, IS_4 };

    virtual void v00(long);                             // 0x08
    virtual long v01();                                 // 0x0C
    virtual void v02();                                 // 0x10
    virtual void v03(long);                             // 0x14
    virtual void v04();                                 // 0x18
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(const SLib* snd);                  // 0x38
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual long v21(const SLib* snd);                  // 0x5C
    virtual void v22();
    virtual void v23(unsigned long);                    // 0x64
    virtual void v24();                                 // 0x68
    virtual long v25(SLib* slib, const SLib_file* f);   // 0x6C
    virtual void v26();                                 // 0x70
    virtual void v27();                                 // 0x74
    virtual void v28();                                 // 0x78
    virtual void v29();                                 // 0x7C
    virtual void v30();                                 // 0x80
    virtual void v31();                                 // 0x84
    virtual void v32(long);                             // 0x88

    long b_Create(SLib* slib, const SLib_file* file);
    void Play(unsigned long n);
    void Stop();
    unsigned long u_GetPauseSensitivity(unsigned long p) const;
    void Pause(unsigned long);
    void Unpause(unsigned long p);
    void Update(const SLib* snd);
    void UpdateState(const SLib* snd);
    void UpdateOutput(const SLib* snd);
    float f_GetCurrPan() const;
    float f_GetCurrSPan() const;
    long i_GetCurrVolume() const;
    static void CalcOutput(long* out, const SLib* snd, float pan, float span);
    void RqState(te_InstanceState s);
    void ResolveRqState();
    void QueueSet(unsigned long a, unsigned long b, tt_QueueItem* items);
    void QueueReset(unsigned long a);
    void QueueReplace(unsigned long a, tt_QueueItem* items, unsigned long flag);
    void InitDynParams();
    static void CalcPan(float* out, float a, float b, float c);

    // Output record (0xB8 bytes) of the array at +0x224 (count at +0x220).
    struct tt_Rec {
        char pad00[0x4];
        unsigned long flags;                            // 0x04: 1 own pan, 2 own span, 4 own volume, 8 sends, 0x10 mute
        long vol;                                       // 0x08
        long volOfs;                                    // 0x0C
        float pan;                                      // 0x10: result of CalcPan(panC, panB, panA)
        float panA, panB, panC;                         // 0x14
        float span;                                     // 0x20: result of CalcPan(spanC, spanB, spanA)
        float spanA, spanB, spanC;                      // 0x24
        long a30[5];                                    // 0x30
        long a44[5];                                    // 0x44
        long sends[5];                                  // 0x58
        long out[7];                                    // 0x6C
        char pad88[0x30];
    };

    char pad04[0x1c];
    long m_sends[5];                                    // 0x20
    long m_out34[4];                                    // 0x34
    long m_vol44;                                       // 0x44
    long m_a48[5];                                      // 0x48
    long m_a5c[4];                                      // 0x5C
    char pad6c[0x14];
    long m_a80[5];                                      // 0x80
    long m_a94[4];                                      // 0x94
    char padA4[0x14];
    long m_out[7];                                      // 0xB8
    char padD4[0x1fc - 0xd4];
    tt_QueueItem* m_queue[2];                           // 0x1FC: double-buffered queues
    unsigned long m_queueLen[2];                        // 0x204
    unsigned long m_queueCur;                           // 0x20C: active queue index (0/1)
    long m_queueOn;                                     // 0x210
    long m_queueDirty;                                  // 0x214
    unsigned long m_queuePos;                           // 0x218
    long m_21c;                                         // 0x21C
    unsigned long m_nRec;                               // 0x220
    tt_Rec* m_recs;                                     // 0x224
};

// ---------------------------------------------------------------------------------------------
// Pan / volume blend of two table entries (2 outputs, table lbl_8042AA20)
// t in [-1, 1] -> table index 255*(t+1)/2; out0 = left (tab[a..b]), out1 = right (mirrored tab[255-b..255-a]).
extern "C" void fn_801C4630(long* out0, long* out1, float t) {
    float y = 255.0f * ((t + 1.0f) / 2.0f);
    float z = 0.5f + y;
    long a = (long)z;
    long b = (long)(0.5f + z);
    if (a >= b) {
        a = a - 1;
    }
    if (a < 0) {
        *out0 = 0;
        *out1 = -10000;
        return;
    }
    if (b >= 0x100) {
        *out0 = -10000;
        *out1 = 0;
        return;
    }
    float f = y - (float)a;
    if (f < 0.0f) {
        f += 1.0f;
    }
    *out0 = SLib_Blend<long>(lbl_8042AA20[a], lbl_8042AA20[b], f);
    long ia = 255 - a;
    long ib = 255 - b;
    float g = (255.0f - y) - (float)ib;
    if (g < 0.0f) {
        g += 1.0f;
    }
    *out1 = SLib_Blend<long>(lbl_8042AA20[ib], lbl_8042AA20[ia], g);
}

// Same, 3 outputs (tables lbl_8042A620 / lbl_8042A220)
// out0/out2 mirror each other through lbl_8042A620, out1 (centre) uses lbl_8042A220.
extern "C" void fn_801C47AC(long* out0, long* out1, long* out2, float t) {
    float y = 255.0f * ((t + 1.0f) / 2.0f);
    float z = 0.5f + y;
    long a = (long)z;
    long b = (long)(0.5f + z);
    if (a >= b) {
        a = a - 1;
    }
    if (a < 0) {
        *out0 = 0;
        *out1 = -10000;
        *out2 = -10000;
        return;
    }
    if (b >= 0x100) {
        *out0 = -10000;
        *out1 = -10000;
        *out2 = 0;
        return;
    }
    float f = y - (float)a;
    if (f < 0.0f) {
        f += 1.0f;
    }
    long v0 = SLib_Blend<long>(lbl_8042A620[a], lbl_8042A620[b], f);
    *out0 = v0;
    *out1 = SLib_Blend<long>(lbl_8042A220[a], lbl_8042A220[b], f);
    long ia = 255 - a;
    long ib = 255 - b;
    float g = (255.0f - y) - (float)ib;
    if (g < 0.0f) {
        g += 1.0f;
    }
    *out2 = SLib_Blend<long>(lbl_8042A620[ib], lbl_8042A620[ia], g);
}

// Constructor body: sets the vptr and every default field. Returns self.
// NONMATCHING: 98% scheduling of the flags init (oris placed one store later); all fields verified
extern "C" void* fn_801C4968(void* p) {
    char* self = (char*)p;
    *(void**)self = (void*)lbl_8044F5F8;
    SLP(long, self, 0x1c) = 0;
    SLP(unsigned long, self, 0x1e4) = 0;
    SLP(unsigned long, self, 0x1e8) = 0;
    SLP(long, self, 0x7c) = 0;
    SLP(long, self, 0x78) = 0;
    SLP(float, self, 0xa4) = 1.0f;
    SLP(float, self, 0xa8) = 0.0f;
    SLP(float, self, 0xac) = 0.0f;
    SLP(float, self, 0xb0) = 0.0f;
    SLP(float, self, 0xb4) = 0.0f;
    memset(self + 0x80, 0, 0x14);
    memset(self + 0x94, 0, 0x10);
    SLP(long, self, 0x14) = 0;
    SLP(short, self, 0x1e0) = 0;
    SLP(long, self, 0x18) = 0;
    SLP(long, self, 0xc) = 0;
    SLP(long, self, 0x10) = 0;
    SLP(unsigned long, self, 0x8) = 0;
    SLP(unsigned long, self, 0x8) |= 0x10000000;
    SLP(long, self, 0xd4) = 0;
    memset(self + 0xd8, 0, 0xc);
    MTH_Matrix44SetIdentity((MTH_tt_Matrix44*)(self + 0xe4));
    memset(self + 0x124, 0, 0xc);
    memset(self + 0x130, 0, 0xc);
    SLP(long, self, 0x13c) = 0;
    SLP(long, self, 0x140) = 0;
    SLP(long, self, 0x144) = 0;
    memset(self + 0x148, 0, 0xc);
    MTH_Matrix44SetIdentity((MTH_tt_Matrix44*)(self + 0x154));
    SLP(float, self, 0x194) = 0.0f;
    SLP(long, self, 0x19c) = 0;
    for (int i = 0; i < 7; i++) {
        ((SLib_instance*)self)->m_out[i] = -10000;
    }
    SLP(short, self, 0x198) = 0x80;
    SLP(short, self, 0x19a) = -1;
    SLP(long, self, 0x44) = 0;
    SLP(float, self, 0x6c) = 1.0f;
    SLP(float, self, 0x70) = 0.0f;
    SLP(float, self, 0x74) = 0.0f;
    for (int i = 0; i < 4; i++) {
        ((SLib_instance*)self)->m_a5c[i] = -10000;
    }
    SLP(unsigned long, self, 0x8) |= 0x40000;
    SLP(unsigned long, self, 0x8) |= 0x20000;
    SLP(unsigned long, self, 0x8) |= 0x10000;
    SLP(unsigned long, self, 0x8) |= 0x8000;
    SLP(unsigned long, self, 0x8) |= 0x200000;
    for (int i = 0; i < 5; i++) {
        ((SLib_instance*)self)->m_a48[i] = -10000;
    }
    SLP(long, self, 0x4) = 0;
    memset(self + 0x1a0, 0, 0x40);
    SLP(long, self, 0x214) = 1;
    SLP(long, self, 0x218) = 0;
    SLP(long, self, 0x1fc) = 0;
    SLP(long, self, 0x200) = 0;
    SLP(long, self, 0x204) = 0;
    SLP(long, self, 0x208) = 0;
    SLP(long, self, 0x20c) = 0;
    SLP(long, self, 0x210) = 0;
    SLP(long, self, 0x21c) = 0;
    SLP(long, self, 0x220) = 0;
    SLP(long, self, 0x224) = 0;
    SLP(long, self, 0x1ec) = 0;
    SLP(unsigned short, self, 0x1f0) = 0xffff;
    SLP(unsigned short, self, 0x1f2) = 0xffff;
    SLP(long, self, 0x1f8) = 0;
    SLP(long, self, 0x1f4) = 0;
    SLP(short, self, 0x1e2) = 0;
    SLP(long, self, 0x228) = 0;
    return self;
}

// Deleting-destructor body: frees the object when flag > 0.
extern "C" void* fn_801C4B94(void* self, short flag) {
    if (self != 0 && flag > 0) {
        fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

long SLib_instance::b_Create(SLib* slib, const SLib_file* file) {
    SLI(const SLib_file*, 0xc) = file;
    if (file != 0) {
        char* f8 = *(char**)((char*)file + 8);
        if (f8 != 0) {
            SLI(long, 0xd4) = *(long*)(f8 + 0x44);
            SLI(unsigned short, 0x1e0) = *(unsigned short*)(*(char**)((char*)file + 8) + 0x42);
        }
    }
    InitDynParams();
    fn_801C6FE8(this, 0);
    if (SLP(unsigned short, SLI(char*, 0xc), 0x6) & 0x8) {
        SLI(unsigned long, 0x8) |= 0x1;
    }
    if (SLP(unsigned short, SLI(char*, 0xc), 0x6) & 0x10) {
        SLI(unsigned long, 0x8) |= 0x100000;
    }
    long r = v25(slib, file);
    if (r == 0 && this != 0) {
        v00(1);
    }
    return r;
}

void SLib_instance::Play(unsigned long n) {
    SLI(unsigned long, 0x10) = n;
    fn_801C6FE8(this, 1);
}

void SLib_instance::Stop() {
    SLI(float, 0x194) = 0.0f;
    fn_801C6FE8(this, 2);
    SLI(unsigned long, 0x1c) &= ~0x1ffUL;
}

unsigned long SLib_instance::u_GetPauseSensitivity(unsigned long p) const {
    unsigned long f = SLI(unsigned long, 0x8);
    if (f & 1) {
        p &= ~4UL;
    }
    if (f & 0x100000) {
        p &= ~8UL;
    }
    if (p == 2) {
        if (SLI(unsigned long, 0x13c) == *(unsigned long*)((char*)lbl_8054E004 + 0x9a4)) {
            p = 0;
        }
    }
    return p;
}

void SLib_instance::Pause(unsigned long) {
    long s = v01();
    if (SLI(long, 0x1c) == 0 && s != 0) {
        v23((unsigned long)s);
    }
    SLI(unsigned long, 0x1c) |= ((unsigned long)s & 0x1ff);
}

void SLib_instance::Unpause(unsigned long p) {
    unsigned long old = SLI(unsigned long, 0x1c);
    unsigned long nw = old & ~(p & 0x1ff);
    SLI(unsigned long, 0x1c) = nw;
    if (old == 0) {
        return;
    }
    if (nw != 0) {
        return;
    }
    if (SLI(long, 0x14) == 1) {
        v24();
        return;
    }
    if (SLI(volatile long, 0x14) == 3) {
        v24();
    }
}

void SLib_instance::Update(const SLib* snd) {
    fn_801C4EA4(this, snd);
    v12(snd);
    UpdateState(snd);
}

// UpdatePosition: refreshes the position vectors from the bound objects and the record table.
// +0xD8 position, +0x124 previous position, +0x130 velocity = (pos - prev) / snd->dt (+0x9D0), zeroed on the first
// update (flag 0x2000000). The flag word is reloaded before the |= in the target: a volatile access reproduces it.
inline char* SLib_ObjMatrix(void* o) { return fn_8006D108(o, 1, 1) + 0x40; }

extern "C" void fn_801C4EA4(void* p, const void* snd) {
    char* self = (char*)p;
    char* o140 = SLP(char*, self, 0x140);
    if (o140 != 0 && (SLP(unsigned long, o140, 0x18) & 2)) {
        fn_801B7764(lbl_8054E004, o140);
    }
    char* o144 = SLP(char*, self, 0x144);
    if (o144 != 0 && (SLP(unsigned long, o144, 0x18) & 2)) {
        fn_801B7764(lbl_8054E004, o144);
    }
    if (SLP(char*, self, 0x140) != 0) {
        fn_80036CC0(self + 0xe4, SLib_ObjMatrix(SLP(void*, self, 0x140)));
    } else {
        fn_80036CC0(self + 0xe4, self + 0x154);
    }
    if (SLP(char*, self, 0x144) != 0) {
        char* r = fn_8006D108(SLP(void*, self, 0x144), 1, 1);
        SLI_VecCopy1(self + 0xd8, r + 0x80);
    } else {
        SLI_VecCopy2(self + 0xd8, self + 0x148);
    }
    if (SLP(unsigned long, self, 0x8) & 0x2000000) {
        fn_80010CE0(self + 0x130, self + 0xd8, self + 0x124);
        if (SLP(float, snd, 0x9d0)) {
            fn_800865BC(self + 0x130, 1.0f / SLP(float, snd, 0x9d0));
        }
    } else {
        { register char* _d = self + 0x130; register float _z = 0.0f; register float _p;
          asm { ps_merge00 _p, _z, _z; stfs _z, 8(_d) }
          SLP(volatile unsigned long, self, 0x8) |= 0x2000000;
          asm { psq_st _p, 0(_d), 0, 0 } }
    }
    SLI_VecCopy2(self + 0x124, self + 0xd8);
    unsigned long off, j;
    for (j = 0, off = 0; j < SLP(unsigned long, self, 0x220); j++, off += 0xb8) {
        char* rec = SLP(char*, self, 0x224) + off;
        if (SLP(unsigned long, rec, 0x4) & 0x20) {
            SLI_VecCopy1(rec + 0x88, rec + 0xa0);
            fn_80010CE0(rec + 0xac, rec + 0x88, rec + 0x94);
            if (SLP(float, snd, 0x9d0)) {
                fn_800865BC(SLP(char*, self, 0x224) + off + 0xac, 1.0f / SLP(float, snd, 0x9d0));
            }
            rec = SLP(char*, self, 0x224) + off;
            SLI_VecCopy1(rec + 0x94, rec + 0x88);
        }
    }
}

// UpdateCurrData: accumulates the volume offsets into the record table (once per update).
extern "C" void fn_801C50C4(SLib_instance* self, const SLib* snd) {
    unsigned long fl = SLP(unsigned long, self, 0x8);
    if (fl & 0x200000) {
        return;
    }
    if (fl & 0x4) {
        SLP(long, self, 0x78) += SLP(long, snd, 0xa28);
    }
    if (SLP(unsigned long, self, 0x8) & 0x8) {
        SLP(long, self, 0x78) += SLP(long, snd, 0xa2c);
    }
    if (SLP(unsigned long, self, 0x8) & 0x10) {
        SLP(long, self, 0x78) += SLP(long, snd, 0xa30);
    }
    SLP(unsigned long, self, 0x8) |= 0x200000;
    for (unsigned long i = 0; i < self->m_nRec; i++) {
        if (self->m_recs[i].flags == 0) {
            continue;
        }
        if (self->m_recs[i].flags & 0x4) {
            self->m_recs[i].vol = SLP(long, self, 0x78) + self->m_vol44;
            self->m_recs[i].vol = self->m_recs[i].vol + self->m_recs[i].volOfs;
        }
        if (self->m_recs[i].flags & 0x1) {
            SLib_instance::CalcPan(&self->m_recs[i].pan, self->m_recs[i].panC, self->m_recs[i].panB, self->m_recs[i].panA);
        }
        if (self->m_recs[i].flags & 0x2) {
            SLib_instance::CalcPan(&self->m_recs[i].span, self->m_recs[i].spanC, self->m_recs[i].spanB, self->m_recs[i].spanA);
        }
    }
    self->v28();
}

void SLib_instance::UpdateState(const SLib* snd) {
    unsigned long m = SLI(unsigned long, 0x8) & 0x20;
    long r3;
    if (SLI(long, 0x1c) != 0) {
        r3 = 4;
    } else if (SLI(float, 0x194)) {
        r3 = 1;
    } else if ((unsigned long)SLI(long, 0x18) == 1) {
        r3 = 1;
    } else {
        r3 = v21(snd);
    }
    unsigned long busy = SLP(unsigned long, snd, 0x9d8) & 0x40000000;
    unsigned long bit = r3 & 1;
    long ok = (m != 0 && bit != 0 && SLI(unsigned short, 0x1e2) != 0 && busy == 0);
    if (ok) {
        if (--SLI(unsigned short, 0x1e2) == 0) {
            v04();
        }
    }
}

void SLib_instance::UpdateOutput(const SLib* snd) {
    long n = snd->s16();
    unsigned long i;
    long lfe;
    if ((unsigned long)(n - 4) > 1 && n != 2) {
        lfe = 0;
    } else {
        lfe = 1;
    }
    if (SLI(unsigned long, 0x8) & 0x80000) {
        for (int i = 0; i < 7; i++) {
            m_out[i] = -10000;
        }
    } else {
        CalcOutput(m_out, snd, f_GetCurrPan(), f_GetCurrSPan());
    }
    long vol = i_GetCurrVolume();
    for (int j = 0; j < 4; j++) {
        m_out34[j] = m_a94[j] + m_a5c[j];
        if ((SLI(unsigned long, 0x8) & (0x40000 >> j)) == 0) {
            m_out34[j] += vol;
        }
    }
    for (int k = 0; k < 5; k++) {
        m_sends[k] = m_a80[k] + m_a48[k];
        m_sends[k] += vol;
    }
    if (lfe == 0) {
        m_sends[0] = -10000;
    }
    float pan = f_GetCurrPan();
    float span = f_GetCurrSPan();
    for (i = 0; i < m_nRec; i++) {
        if (m_recs[i].flags == 0) {
            continue;
        }
        if (m_recs[i].flags & 0x10) {
            for (int j = 0; j < 7; j++) {
                m_recs[i].out[j] = -10000;
            }
        } else {
            CalcOutput(m_recs[i].out, snd, (m_recs[i].flags & 1) ? m_recs[i].pan : pan,
                       (m_recs[i].flags & 2) ? m_recs[i].span : span);
        }
        if (m_recs[i].flags & 8) {
            for (int k = 0; k < 5; k++) {
                m_recs[i].sends[k] = m_recs[i].a44[k] + m_recs[i].a30[k];
                m_recs[i].sends[k] += (m_recs[i].flags & 4) ? m_recs[i].vol : vol;
            }
            if (lfe == 0) {
                m_recs[i].sends[0] = -10000;
            }
        }
    }
}

float SLib_instance::f_GetCurrPan() const {
    float out;
    CalcPan(&out, SLI(float, 0xac), SLI(float, 0xa8), SLI(float, 0x70));
    return out;
}

float SLib_instance::f_GetCurrSPan() const {
    float out;
    CalcPan(&out, SLI(float, 0xb4), SLI(float, 0xb0), SLI(float, 0x74));
    return out;
}

long SLib_instance::i_GetCurrVolume() const {
    return SLI(long, 0x78) + SLI(long, 0x44);
}

// Static: out[0..6] = per-speaker volumes (mB, -10000 = silent) for the channel count of snd (0 / 3 / 4 / 5 / other).
void SLib_instance::CalcOutput(long* out, const SLib* snd, float pan, float span) {
    long l, r, front, back, c, mid;
    for (int i = 0; i < 7; i++) {
        out[i] = -10000;
    }
    switch (snd->s16()) {
    case 0:
        out[0] = 0;
        break;
    default:
        fn_801C4630(out, out + 1, pan);
        break;
    case 3:
        fn_801C4630(&l, &r, pan);
        fn_801C4630(&back, &front, span);
        out[0] = l + front;
        out[1] = r + front;
        out[3] = l + back;
        out[4] = r + back;
        break;
    case 4:
        fn_801C4630(&l, &r, pan);
        fn_801C4630(&back, &front, span);
        out[3] = l + back;
        out[4] = r + back;
        fn_801C47AC(&l, &c, &r, pan);
        out[0] = l + front;
        out[2] = c + front;
        out[1] = r + front;
        break;
    case 5:
        fn_801C47AC(&l, &c, &r, pan);
        fn_801C47AC(&back, &mid, &front, span);
        out[0] = l + front;
        out[2] = c + front;
        out[1] = r + front;
        fn_801C4630(&l, &r, pan);
        out[5] = l + mid;
        out[6] = r + mid;
        out[3] = l + back;
        out[4] = r + back;
        break;
    }
}

void SLib_instance::RqState(te_InstanceState s) {
    switch (s) {
    case IS_2:
        SLI(float, 0x194) = 0.0f;
        break;
    case IS_3:
        SLI(float, 0x194) = 0.0f;
        break;
    case IS_4:
        SLI(float, 0x194) = 0.0f;
        break;
    default:
        break;
    }
    SLI(long, 0x18) = (long)s;
    if (s == IS_4) {
        v26();
    }
}

extern "C" void fn_801C5938(void* p) {
    SLib_instance* self = (SLib_instance*)p;
    typedef void (*cb_t)(void*, void*);
    cb_t cb = SLP(cb_t, p, 0x228);
    if (cb != 0) {
        cb(p, SLP(void*, p, 0x22c));
    }
    Free__15SLib_InstanceIdFP13SLib_instance(p);
    self->QueueReset(0);
    self->QueueReset(1);
    if (SLP(void*, p, 0x224) != 0) {
        fn_800403C4(lbl_804A807C, SLP(void*, p, 0x224));
    }
    void* q = SLP(void*, p, 0x1f8);
    SLP(long, p, 0x224) = 0;
    SLP(long, p, 0x220) = 0;
    if (q != 0) {
        fn_800403C4(lbl_804A807C, q);
    }
    SLP(long, p, 0x1f4) = 0;
    SLP(long, p, 0x18) = 4;
    fn_801B76C4(SLP(void*, p, 0x4), p);
}

void SLib_instance::ResolveRqState() {
    long st = SLI(long, 0x18);
    SLI(long, 0x18) = 0;
    switch (st) {
    case 1:
        if (SLI(float, 0x194)) {
            return;
        }
        if (SLI(long, 0x14) == 1) {
            return;
        }
        v03(SLI(long, 0x10));
        break;
    case 2:
        if (SLI(long, 0x14) == 2) {
            return;
        }
        if (SLI(volatile long, 0x14) == 3) {
            return;
        }
        v04();
        break;
    case 4:
        SLI(unsigned long, 0x8) |= 0x10000000;
        v04();
        break;
    }
}

void SLib_instance::QueueSet(unsigned long a, unsigned long b, tt_QueueItem* items) {
    v30();
    if (m_queue[a] != 0) {
        if (m_queueLen[a] != b) {
            m_queue[a] = (tt_QueueItem*)fn_800404E8(lbl_804A807C, m_queue[a], b * 8);
        }
    } else {
        m_queue[a] = (tt_QueueItem*)fn_8001CBD8(lbl_804A807C, b * 8);
    }
    memcpy(m_queue[a], items, b * 8);
    m_queueLen[a] = b;
    v31();
    if (m_queueOn == 0) {
        m_queueOn = 1;
        m_queueDirty = 1;
    }
    if (m_queueDirty != 0) {
        m_queueDirty = 0;
        v32(1);
    }
}

void SLib_instance::QueueReset(unsigned long a) {
    v30();
    if (m_queue[a] != 0) {
        fn_800403C4(lbl_804A807C, m_queue[a]);
    }
    m_queue[a] = 0;
    m_queueLen[a] = 0;
    v31();
    if (m_queueLen[0] + m_queueLen[1] == 0) {
        m_queueDirty = 1;
    }
}

// NONMATCHING: 96% load order of m_queuePos / m_queueCur in the realloc arguments (logic verified)
void SLib_instance::QueueReplace(unsigned long a, tt_QueueItem* items, unsigned long flag) {
    if (m_queueOn == 0) {
        return;
    }
    v30();
    if (flag != 0) {
        m_queue[m_queueCur] = (tt_QueueItem*)fn_800404E8(lbl_804A807C, m_queue[m_queueCur], (a + m_queuePos + 1) * 8);
        memcpy(m_queue[m_queueCur] + (m_queuePos + 1), items, a * 8);
        m_queueLen[m_queueCur] = a + m_queuePos + 1;
    } else {
        m_queuePos = 0;
        m_queueCur = 0;
        m_21c = 0;
        m_queue[m_queueCur] = (tt_QueueItem*)fn_800404E8(lbl_804A807C, m_queue[m_queueCur], a * 8);
        memcpy(m_queue[m_queueCur], items, a * 8);
        m_queueLen[m_queueCur] = a;
    }
    if (m_queue[1 - m_queueCur] != 0) {
        fn_800403C4(lbl_804A807C, m_queue[1 - m_queueCur]);
    }
    m_queue[1 - m_queueCur] = 0;
    m_queueLen[1 - m_queueCur] = 0;
    v31();
}
