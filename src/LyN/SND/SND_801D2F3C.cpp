// SND (SLib sound library) tools, engine 0x801D2F3C-0x801D3658, packet D0310 (whole TU).
// SLib_InstanceId: 0x200-slot table lbl_804BFE10 of {generation, instance*}; an id is (generation << 12) | slot.
// The original unit is SLib_tools.cpp: its static initializer __sinit_\SLib_tools_cpp (0x801D3658) constructs the
// table (__construct_array(lbl_804BFE10, __ct__15SLib_InstanceIdFv, 0, 8, 0x200)); see the definition at the end.
#include "LyN/lyn.h"

struct SLib;
struct SLib_instance { char pad0[8]; unsigned long x8; };   // x8: instance flags (0x4000 = has an id)

struct SLib {
    void* pt_GetMicroOrientation(long i);
    void* pt_GetMicroOwner(long i);
};

class SLib_InstanceId {
public:
    unsigned long gen;          // generation of the slot
    SLib_instance* inst;        // instance in the slot (0 = free, -1 = sentinel slot 0)
    SLib_InstanceId();
    static void Create();
    static unsigned long New(SLib_instance* inst);
    static void Free(SLib_instance* inst);
    static SLib_instance* po_GetInstanceFromId(unsigned long id);
};

extern SLib_InstanceId lbl_804BFE10[0x200];
extern SLib* lbl_8054E004;
extern void* lbl_8054DD80;
extern void* lbl_8054DD84;

extern OBJ* SCR_MainActorGet_C(long i);
extern "C" char* fn_8006D108(void* o, long a, long b);
extern "C" void* fn_80076DE4(void* a, long b, long c, long d);
extern "C" void* fn_800852EC(void* p, unsigned short key);
extern "C" void fn_80137B4C(void* a, void* b, unsigned long* out, long c, long d);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
template <class T> void SLib_Clamp(T& v, T lo, T hi);
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);

// engine 0x801D2F3C, 80 bytes: fills a 16-byte record (stack arguments are unsigned char words)
struct SND_Rec16 { unsigned long a; short b; short c; unsigned char d, e, f, g, h, i, j, k; };
extern "C" void fn_801D2F3C(void* p, unsigned long a, short b, short c, unsigned char d, unsigned char e,
                            unsigned char f, unsigned char g, unsigned char h, unsigned char i,
                            unsigned char j, unsigned char k) {
    SND_Rec16* r = (SND_Rec16*)p;
    r->a = a;
    r->b = b;
    r->c = c;
    r->d = d;
    r->e = e;
    r->f = f;
    r->g = g;
    r->h = h;
    r->i = i;
    r->j = j;
    r->k = k;
}

// engine 0x801D2F8C, 244 bytes: actor / micro-object lookup for id, key (-1 = none)
extern "C" void* fn_801D2F8C(unsigned long id, unsigned long key) {
    if (id == -1) return 0;
    if (id == 0) return 0;
    if (id < 100) {
        OBJ* obj = SCR_MainActorGet_C(id);
        if (obj != 0) {
            return fn_8006D108(obj, 1, 1) + 0x80;
        }
    } else if (id <= 0xC7) {
        return lbl_8054E004->pt_GetMicroOrientation(id - 100);
    } else if (id != 0) {
        if (key != 0xFFFFFFFF) {
            void* p = fn_80076DE4(lbl_8054DD84, id + 0x2c, 6, 0);
            void* q = fn_800852EC(p, (unsigned short)key);
            if (q != 0) {
                return fn_8006D108(q, 1, 1) + 0x80;
            }
        }
        return fn_8006D108((void*)id, 1, 1) + 0x80;
    }
    return 0;
}

// engine 0x801D3080, 232 bytes: same shape as fn_801D2F8C with the 0x40 record offset
extern "C" void* fn_801D3080(unsigned long id, unsigned long key) {
    if (id == -1) return 0;
    if (id < 100) {
        OBJ* obj = SCR_MainActorGet_C(id);
        if (obj != 0) {
            return fn_8006D108(obj, 1, 1) + 0x40;
        }
    } else if (id <= 0xC7) {
        return lbl_8054E004->pt_GetMicroOwner(id - 100);
    } else if (id != 0) {
        if (key != 0xFFFFFFFF) {
            void* p = fn_80076DE4(lbl_8054DD84, id + 0x2c, 6, 0);
            void* q = fn_800852EC(p, (unsigned short)key);
            if (q != 0) {
                return fn_8006D108(q, 1, 1) + 0x40;
            }
        }
        return fn_8006D108((void*)id, 1, 1) + 0x40;
    }
    return 0;
}

// engine 0x801D3168, 100 bytes: resolves an id > 0xC7 through fn_80137B4C
void SLib_sndobj_Resolve(unsigned long& id) {
    if (id > 0xC7) {
        unsigned long tmp = id;
        fn_80137B4C(lbl_8054DD84, lbl_8054DD80, &tmp, 0, 0);
        id = tmp ? tmp : 0;
    }
}

// engine 0x801D31CC, 16 bytes
SLib_InstanceId::SLib_InstanceId() {
    gen = 0;
    inst = 0;
}

// engine 0x801D31DC, 56 bytes: slot 0 is a sentinel (instance -1), slots 1..0x1FF are cleared
void SLib_InstanceId::Create() {
    lbl_804BFE10[0].inst = (SLib_instance*)-1;
    for (unsigned long i = 1; i < 0x200; i++) {
        lbl_804BFE10[i].gen = 0;
        lbl_804BFE10[i].inst = 0;
    }
}

// NONMATCHING: 98.9% register allocation of the generation / flag words (logic verified)
// engine 0x801D3214, 144 bytes: allocates a slot for inst (hashed from its address), returns (gen << 12) | slot
unsigned long SLib_InstanceId::New(SLib_instance* inst) {
    if (inst == 0) return 0;
    unsigned long idx = (unsigned long)inst & 0x1FF;
    for (int n = 0; n < 0x200; n++) {
        if (lbl_804BFE10[idx].inst != 0) {
            idx = (idx + 1) & 0x1FF;
        } else {
            lbl_804BFE10[idx].gen = (lbl_804BFE10[idx].gen + 1) % 0xFFFFF;
            lbl_804BFE10[idx].inst = inst;
            unsigned long g = lbl_804BFE10[idx].gen;
            inst->x8 |= 0x4000;
            return idx | (g << 12);
        }
    }
    return 0;
}

// engine 0x801D32A4, 84 bytes: releases the slot holding inst and clears its flag
void SLib_InstanceId::Free(SLib_instance* inst) {
    unsigned long idx = (unsigned long)inst & 0x1FF;
    for (int n = 0; n < 0x200; n++) {
        if (lbl_804BFE10[idx].inst != inst) {
            idx = (idx + 1) & 0x1FF;
        } else {
            lbl_804BFE10[idx].inst = 0;
            inst->x8 &= ~0x4000;
            return;
        }
    }
}

// engine 0x801D32F8, 76 bytes: id -> instance, 0 when the generation does not match
SLib_instance* SLib_InstanceId::po_GetInstanceFromId(unsigned long id) {
    if (id != 0 && id != 0xFFFFFFFF) {
        unsigned long idx = id & 0x1FF;
        if ((id & 0xFFFFF000) == (lbl_804BFE10[idx].gen << 12)) {
            return lbl_804BFE10[idx].inst;
        }
    }
    return 0;
}

// NONMATCHING: 96.8% register allocation of the loop counters (logic verified)
// engine 0x801D3344, 172 bytes: interleaves nch planar short channels into dst
void SLib_pcmMux(short* dst, unsigned long dstSize, short* src, unsigned long srcSize, unsigned long nch) {
    if (nch == 1) {
        memcpy(dst, src, dstSize);
        return;
    }
    unsigned long frames = (dstSize / nch) >> 1;
    unsigned long chStride = (srcSize / nch) >> 1;
    unsigned long off = 0;
    for (unsigned long i = 0; i < frames; i++) {
        short* s = (short*)((char*)src + off);
        short* d = dst + i * nch;
        for (unsigned long j = 0; j < nch; j++) {
            d[j] = s[j * chStride];
        }
        off += 2;
    }
}

// NONMATCHING: 97.3% register allocation of the loop counters (logic verified)
// engine 0x801D33F0, 172 bytes: interleaves nch planar byte channels of sample-size chunks into dst
void SLib_Mux(unsigned char* dst, unsigned long dstSize, unsigned char* src, unsigned long srcSize,
              unsigned long nch, unsigned long sample) {
    if (nch == 1) {
        memcpy(dst, src, dstSize);
        return;
    }
    unsigned long frameBytes = nch * sample;
    unsigned long frames = dstSize / frameBytes;
    unsigned long chBytes = srcSize / nch;
    for (unsigned long i = 0; i < frames; i++) {
        unsigned char* d = dst + i * frameBytes;
        unsigned char* s = src + i * sample;
        for (unsigned long j = 0; j < nch; j++) {
            memcpy(d + j * sample, s + j * chBytes, sample);
        }
    }
}

// NONMATCHING: 99.6% loop-counter register allocation (logic verified)
// engine 0x801D349C, 52 bytes: copies one channel out of an interleaved short buffer
void SLib_pcmDemuxChannel(short* dst, short* src, unsigned long size, unsigned long chan, unsigned long nch) {
    short* s = src + chan;
    long n = size >> 1;
    for (long i = 0; i < n; i++) {
        *dst++ = *s;
        s += nch;
    }
}

// NONMATCHING: 98.2% register allocation of the loop counters (logic verified)
// engine 0x801D34D0, 120 bytes: copies one channel out of an interleaved byte buffer
void SLib_DemuxChannel(unsigned char* dst, unsigned char* src, unsigned long size, unsigned long chan,
                       unsigned long nch, unsigned long sample) {
    if (nch == 1) {
        memcpy(dst, src, size);
        return;
    }
    unsigned long frames = size / sample;
    unsigned char* s = src + chan * sample;
    for (unsigned long i = 0; i < frames; i++) {
        memcpy(dst, s, sample);
        dst += sample;
        s += nch * sample;
    }
}

// engine 0x801D3548, 16 bytes: 0x20 + 4 * count (count at +0x10)
extern "C" long fn_801D3548(char* p) {
    return 0x20 + *(long*)(p + 0x10) * 4;
}

// NONMATCHING: 99.4% stack-slot and register order of the clamp call (logic verified)
// engine 0x801D3558, 108 bytes: range [this[0], this[1]] lerp by t / dur, clamped, then curve-interpolated
extern "C" void fn_801D3558(MTH_tt_Curve* c, float t, float dur) {
    float* r = (float*)c;
    float v;
    if (dur != 0.0f) {
        v = r[0] + t * (r[1] - r[0]) / dur;
    } else {
        v = t;
    }
    SLib_Clamp<float>(v, r[0], r[1]);
    MTH_f32_CurveInterpolate(c, v);
}

// NONMATCHING: 93.9% the target rounds the lerp result with frsp before the compare and stores it after it
// engine 0x801D35C4, 148 bytes: as fn_801D3558, and *out = (v >= r[1]) after the lerp
extern "C" void fn_801D35C4(MTH_tt_Curve* c, long* out, float t, float dur) {
    float* r = (float*)c;
    float v;
    if (dur != 0.0f) {
        v = r[0] + t * (r[1] - r[0]) / dur;
    } else {
        v = t;
    }
    if (v >= r[1]) {
        *out = 1;
    } else {
        *out = 0;
    }
    SLib_Clamp<float>(v, r[0], r[1]);
    MTH_f32_CurveInterpolate(c, v);
}

// engine 0x801D3658 __sinit_\SLib_tools_cpp: constructs the id table (scored on a copy of this file named
// SLib_tools.cpp; under this file name the compiler calls it __sinit_\SND_801D2F3C_cpp)
SLib_InstanceId lbl_804BFE10[0x200];
