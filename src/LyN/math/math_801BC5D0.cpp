// SLib (sound library) routing / volume / memory helpers and SLib_codec, engine functions 0x801BC5D0-0x801BCF08.
// SLib: +0x9A8 master volume (long, clamped -10000..600), +0x9E8 project options (7 bits), +0x9FC/+0xA00 stream
// flag/max, +0xA3C mixer block (+0x1404 group table, +0x1704 record table stride 0xEC, +0x2604 count, +0x2608 index
// table, +0xF00 routing table), +0xA64/+0xA68 memory sizes.
// SLib_codec: +0 vtable word (lbl_8044F1A8), +4 wave, +8 flags.
#include "LyN/lyn.h"

class SLib_wave;
class SLib_io_file;
class SLib_codec;

extern float maf_InvLog10__4SLib[512];
extern float maf_Log10__4SLib[512];
extern long mai_Percent__4SLib[256];
extern long mai_decibel__4SLib[256];
extern long mai_LpfGain__4SLib[56];
extern long mau_LpfFc__4SLib[56];
extern long lbl_8054D170;
extern float lbl_8054F0DC;

extern "C" float fn_801BC674(float x);

class SLib {
public:
    char* GetNextActiveMicro(long& idx);
    unsigned long GetOutputFromRouting(unsigned long n);
    long GetGroupInsert(unsigned long n, long k);
    long iGetiVolFromfVol(float x);
    float fGetfVolFromiVol(long a);
    long LPF_ConvertGainToFc(long a);
    void PrivSetMasterVolume(long v);
    void SetProjectOptions(unsigned long v);
    void SetStreamMax(unsigned long v);
    unsigned long u_GetMemorySize(unsigned long k) const;
    void SetMemorySize(unsigned long k, unsigned long v);

    char pad0[0x9A8];
    long masterVol;             // 0x9A8
    char pad1[0x3C];            // 0x9AC
    unsigned long projOpts;     // 0x9E8
    char pad2[0x10];            // 0x9EC
    long streamFlag;            // 0x9FC
    unsigned long streamMax;    // 0xA00
    char pad3[0x38];            // 0xA04
    char* mixer;                // 0xA3C
    char pad4[0x24];            // 0xA40
    unsigned long memSize;      // 0xA64
    char* memRec;               // 0xA68
};

// Returns the next active record of the mixer block (idx is advanced); 0 when none is left.
char* SLib::GetNextActiveMicro(long& idx) {
    long i;
    char* p = mixer;
    char* ret = 0;
    if (p != 0) {
        i = idx;
        if (i >= 0 && i < *(long*)(p + 0x2604)) {
            idx = i + 1;
            unsigned long k = *(unsigned long*)(p + 0x2608 + i * 4);
            ret = p + k * 0xEC + 0x1704;
        }
    }
    return ret;
}

unsigned long SLib::GetOutputFromRouting(unsigned long n) {
    if (n & 0x80000000UL) return n;
    return *(unsigned long*)(mixer + 0xF00 + n * 4);
}

// NONMATCHING: 97% logic exact; register allocation of n*12 and the mixer base differs
long SLib::GetGroupInsert(unsigned long n, long k) {
    if (n & 0x80000000UL) return 0;
    char* base = mixer;
    unsigned long off = n * 12;
    return *(long*)(base + off + k * 4 + 0x1404);
}

// Engine functions 0x801BC674 (inverse of mai table): log10 of x by binary search on maf_InvLog10.
// NONMATCHING: 89% logic exact; one unexplained extra blr/b pair in the target and register order of the table loads
extern "C" float fn_801BC674(float x) {
    long lo = 0;
    long hi = 0x1FF;
    if (maf_InvLog10__4SLib[0] <= x) return 0.0f;
    if (x <= maf_InvLog10__4SLib[511]) return -1000.0f;
    while (hi - lo > 1) {
        long mid = (lo + hi) / 2;
        if (maf_InvLog10__4SLib[mid] < x) hi = mid;
        else lo = mid;
    }
    float dLog = maf_Log10__4SLib[lo] - maf_Log10__4SLib[hi];
    float dInv = maf_InvLog10__4SLib[lo] - maf_InvLog10__4SLib[hi];
    float d = x - maf_InvLog10__4SLib[lo];
    return d * (dLog / dInv) + maf_Log10__4SLib[lo];
}

// Percent to decibel-index conversion: binary search on mai_Percent, interpolation with the decibel table.
// NONMATCHING: 87% logic exact; register allocation of the search bounds and float temporaries differs
long SLib::iGetiVolFromfVol(float x) {
    long v = (long)(100000.0f * x + 0.5f);
    if (mai_Percent__4SLib[255] <= v) return 600;
    if (v <= mai_Percent__4SLib[0]) return -10000;
    long hi = 255;
    long lo = 0;
    long mid;
    long m;
    do {
        mid = (hi + lo) >> 1;
        m = (mai_Percent__4SLib[mid] - v) >> 31;
        long nlo = (mid & m) | (lo & ~m);
        hi = (hi & m) | (mid & ~m);
        lo = nlo;
    } while (hi - lo > 1);
    float pHi = 0.00001f * (float)mai_Percent__4SLib[hi];
    float pLo = 0.00001f * (float)mai_Percent__4SLib[lo];
    float dLo = 0.001f * (float)mai_decibel__4SLib[lo];
    float dHi = 0.001f * (float)mai_decibel__4SLib[hi];
    float slope = (dLo - dHi) / (pLo - pHi);
    return (long)(0.5f + ((x - pLo) * slope + dLo));
}

// Decibel to percent: binary search on mai_decibel, interpolation with the percent table.
// NONMATCHING: 90% logic exact; register allocation and float temporary order differ
float SLib::fGetfVolFromiVol(long a) {
    long a1000 = a * 1000;
    if (mai_decibel__4SLib[255] <= a1000) return 2.0f;
    if (a1000 <= mai_decibel__4SLib[0]) return 0.0f;
    long hi = 255;
    long lo = 0;
    long mid;
    long m;
    do {
        mid = (hi + lo) >> 1;
        m = (mai_decibel__4SLib[mid] - a1000) >> 31;
        long nlo = (mid & m) | (lo & ~m);
        hi = (hi & m) | (mid & ~m);
        lo = nlo;
    } while (hi - lo > 1);
    float pHi = 0.00001f * (float)mai_Percent__4SLib[hi];
    float pLo = 0.00001f * (float)mai_Percent__4SLib[lo];
    float dLo = 0.001f * (float)mai_decibel__4SLib[lo];
    float dHi = 0.001f * (float)mai_decibel__4SLib[hi];
    float slope = (pLo - pHi) / (dLo - dHi);
    return ((float)a - dLo) * slope + pLo;
}

// Linear interpolation helper for the LPF table. Defined after its caller (LPF_ConvertGainToFc) so the caller
// keeps the bl instead of inlining it.
long SLib_Interpolate(long a, long b, long c, long d, long e);

// NONMATCHING: 92% logic exact; loop bound and index register allocation differ
long SLib::LPF_ConvertGainToFc(long a) {
    long hi = 0x37;
    long lo = 0;
    if (mai_LpfGain__4SLib[55] <= a) return 0x4E20;
    if (a <= mai_LpfGain__4SLib[0]) return 0x32;
    while (hi - lo > 1) {
        long mid = (hi + lo) / 2;
        if (mai_LpfGain__4SLib[mid] < a) lo = mid;
        if (mai_LpfGain__4SLib[mid] >= a) hi = mid;
    }
    return (long)(lbl_8054F0DC + (float)SLib_Interpolate(a, mai_LpfGain__4SLib[lo], mau_LpfFc__4SLib[lo],
                                                          mai_LpfGain__4SLib[hi], mau_LpfFc__4SLib[hi]));
}

// NONMATCHING: 98% logic exact; float temporary register allocation differs
long SLib_Interpolate(long a, long b, long c, long d, long e) {
    float p = (float)(a - b);
    float q = (float)(c - e);
    float s = (float)(b - d);
    float r = p * (q / s) + (float)c;
    return (long)(0.5f + r);
}

void SLib::PrivSetMasterVolume(long v) {
    long m1 = (v + 10000) >> 31;
    long lo = (-10000 & m1) | (v & ~m1);
    long m2 = (600 - lo) >> 31;
    long c = (600 & m2) | (lo & ~m2);
    if (c != masterVol) masterVol = c;
}

void SLib::SetProjectOptions(unsigned long v) {
    projOpts = v & 0x7F;
}

void SLib::SetStreamMax(unsigned long v) {
    if (streamMax == v) return;
    streamMax = v;
    streamFlag = 1;
}

unsigned long SLib::u_GetMemorySize(unsigned long k) const {
    if (k == 0) return memSize;
    if (k == 1) return *(unsigned long*)(memRec + 8);
    if (k == 2) return *(unsigned long*)(memRec + 0xC);
    if (k == 3) return memSize - *(unsigned long*)(memRec + 8);
    return 0;
}

void SLib::SetMemorySize(unsigned long k, unsigned long v) {
    if (k == 0) {
        memSize = v;
        return;
    }
    if (k != 1) return;
    *(unsigned long*)(memRec + 8) = v;
}

extern "C" long fn_801BCC30() {
    return lbl_8054D170;
}

// SLib_codec: a sound codec bound to one wave.
extern char lbl_8044F1A8[0x20];      // vtable of SLib_codec
extern char lbl_804A807C[0x480];     // engine heap (K3D heap manager)
extern void* lbl_8054DFF0;           // temp buffer pool base
extern unsigned long lbl_8054DFF8[2]; // temp buffer owners
extern char lbl_804BF0B8[0x20];      // temp buffer lock

extern "C" char* fn_80007368(void* heap);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, long flags);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80024D18(void* lock);
extern "C" void fn_80024D1C(void* lock);
extern "C" void fn_80024D20(void* lock);
extern "C" void fn_80024D24(void* lock);
extern "C" unsigned long fn_80024D34();
extern "C" void fn_801D2914(void* w, void* a, unsigned long b, unsigned long c);
extern "C" void fn_801D2788(void* w, void* a, unsigned long b, unsigned long c);
extern void SLib_pcmDemuxChannel(short* a, short* b, unsigned long c, unsigned long d, unsigned long e);
extern void SLib_pcmMux(short* a, unsigned long b, short* c, unsigned long d, unsigned long e);

class SLib_io_file {
public:
    void uReadAsyncWait(void* p, unsigned long a, unsigned long b);
};

class SLib_codec {
public:
    SLib_codec(SLib_wave* w);
    void SetMode(unsigned long a, unsigned long b);
    static void InitTemp();
    static void DestroyTemp();
    static char* pGetTempBuffer();
    void DemuxChannel(unsigned char* a, unsigned char* b, unsigned long c, unsigned long d);
    void Mux(unsigned char* a, unsigned long b, unsigned char* c);
    void UpdateWavOwner();

    void* vptr;
    SLib_wave* wave;
    unsigned long flags;
};

SLib_codec::SLib_codec(SLib_wave* w) {
    vptr = lbl_8044F1A8;
    wave = w;
    flags = 0;
}

extern "C" void* __dt__10SLib_codecFv(void* self, short del) {
    if (self != 0 && (long)del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

void SLib_codec::SetMode(unsigned long a, unsigned long b) {
    flags = (flags | a) & ~b;
}

// NONMATCHING: 99% logic exact; register choice for the stack count and value differs
void SLib_codec::InitTemp() {
    char* p = fn_80007368(lbl_804A807C);
    *(long*)(p + 0x24) = 1;
    long n = *(long*)(p + 0x20);
    *(long*)(p + 0x20) = n + 1;
    *(long*)(p + (n + 1) * 4) = 1;
    char* q = fn_80007368(lbl_804A807C);
    lbl_8054DFF0 = fn_800401B0(lbl_804A807C, 0xC00, 0x20, *(long*)(q + 0x24));
    char* s = fn_80007368(lbl_804A807C);
    long m = *(long*)(s + 0x20);
    if (m == 0) {
        *(long*)(s + 0x24) = 0;
        *(long*)(s + 0x20) = -1;
    } else {
        *(long*)(s + 0x20) = m - 1;
        *(long*)(s + 0x24) = *(long*)(s + (m - 1) * 4);
    }
    fn_80024D18(lbl_804BF0B8);
    pGetTempBuffer();
}

void SLib_codec::DestroyTemp() {
    fn_80024D1C(lbl_804BF0B8);
    void* p = lbl_8054DFF0;
    if (p != 0) fn_800403C4(lbl_804A807C, p);
    lbl_8054DFF0 = 0;
}

extern "C" char* fn_801BCDBC() {
    return SLib_codec::pGetTempBuffer();
}

// Returns the temp buffer slot for the calling thread (or the spare slot).
char* SLib_codec::pGetTempBuffer() {
    fn_80024D20(lbl_804BF0B8);
    unsigned long owner = fn_80024D34();
    unsigned long i = 0;
    do {
        unsigned long v = lbl_8054DFF8[i];
        if (v == 0 || v == owner) {
            fn_80024D24(lbl_804BF0B8);
            return (char*)lbl_8054DFF0 + (i << 10);
        }
        i++;
    } while (i < 2);
    fn_80024D24(lbl_804BF0B8);
    return (char*)lbl_8054DFF0 + 0x800;
}

void SLib_codec::DemuxChannel(unsigned char* a, unsigned char* b, unsigned long c, unsigned long d) {
    SLib_pcmDemuxChannel((short*)a, (short*)b, c, d, *(unsigned short*)((char*)wave + 0x42));
}

void SLib_codec::Mux(unsigned char* a, unsigned long b, unsigned char* c) {
    SLib_pcmMux((short*)a, b, (short*)c, *(unsigned long*)((char*)wave + 0x68), *(unsigned short*)((char*)wave + 0x42));
}

// Read dispatch on the codec flags: bit 4 -> fn_801D2914, bit 2 -> async wait, else fn_801D2788.
extern "C" void fn_801BCE94(SLib_codec* self, void* a, unsigned long b, unsigned long c) {
    unsigned long f = self->flags;
    if (f & 4) return fn_801D2914(self->wave, a, b, c);
    if (f & 2) return ((SLib_io_file*)self->wave)->uReadAsyncWait(a, b, c);
    return fn_801D2788(self->wave, a, b, c);
}

// NONMATCHING: 99% logic exact; the vtable pointer load uses a different register
void SLib_codec::UpdateWavOwner() {
    void* v = ((void* (*)(SLib_codec*))(*(void***)this)[4])(this);
    *(void**)((char*)wave + 0x64) = v;
}
