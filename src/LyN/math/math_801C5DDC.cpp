// SLib_instance (sound instance) pan / volume / channel-table / marker functions, engine 0x801C5DDC-0x801C7104.
// Instance layout (SLib_instance): +0x08 flags (0x200000 = dynamic params pending, 0xC0 = marker mode,
// 0x04000002 = attached child), +0x14 state, +0x1E0 u16 mode (1 = virtual path), +0x1E4 volume, +0x1E8 freq,
// +0x1EC last marker time, +0x1F0/+0x1F2 u16 current/priority marker, +0x1F4 marker count, +0x1F8 marker list,
// +0x220 channel count, +0x224 channel table (stride 0xB8), +0x194 play delay (float), +0x19A priority (short).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                    // engine heap (K3D heap manager)
extern float lbl_8054F060;                          // 0.0f (shared constant, read via sda21)
extern float lbl_8054F078;                          // 1.0f
extern float lbl_8054F080;                          // -1.0f
extern float lbl_8054F0DC;                          // 0.5f
extern float lbl_8054F258;                          // 100.0f
extern float lbl_8054F270;                          // 0.001f
extern float lbl_8054F360;                          // 1/1024 (average data rate scale)
extern double lbl_8054DBD0;                         // seconds per time-base tick
extern unsigned long long lbl_8054DBA0;             // time base stamp (OSGetTime ticks)
extern long lbl_8054E010;                           // set to 1 by SetPriority

extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_800403C4(void* heap, void* p);                       // free
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);  // realloc
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);           // alloc
extern "C" unsigned long long OSGetTime();
extern "C" double fn_802A67C8(unsigned long long v);
extern "C" void fn_80036CC0(void* dst, void* src);
extern "C" void fn_801C6FE8(void* self, long state);

template <class T> void SLib_Clamp(T& v, T lo, T hi);   // SLib_Clamp<float>(float&, float, float)

// Marker container returned by the virtual getter at slot 0x4C of SLib_instance.
struct SLib_marker_table_ {
    char pad00[0x44];
    unsigned long length;                 // 0x44
    char pad48[0x04];
    unsigned long count;                  // 0x4C
    char* entries;                        // 0x50 (stride 0x14)
    unsigned short* indices;              // 0x54
    unsigned long field58;                // 0x58
    char pad5C[0x08];
    unsigned long endTime;                // 0x64
};

struct SLib_marker_entry_ {
    char pad00[0x04];
    unsigned long time;                   // 0x04
    char pad08[0x04];
    unsigned long start;                  // 0x0C
    unsigned long end;                    // 0x10
};

// Paired-single vector copy with a compiler-allocated temporary (MTH_M_VecCopy pins f0).
#define SLIB_VEC_COPY(d, s) {                                                                   \
    register MTH_tt_Vector3* _d = (d);                                                     \
    register const MTH_tt_Vector3* _s = (s);                                               \
    register float _t;                                                                     \
    asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } \
}

// Append marker index idx to the marker list of self (grown by one item); also records it as current marker.
// A macro: the target inlines it in all three loops (an inline function with if/else stays out of line).
#define SLIB_APPEND_MARKER(self, idx) {                                                          \
    (self)->m_CurMarker = (idx);                                                           \
    if ((self)->m_MarkerList != 0) {                                                       \
        (self)->m_MarkerList = (unsigned long*)fn_800404E8(lbl_804A807C, (self)->m_MarkerList, \
                                                           ((self)->m_MarkerCount + 1) * 4); \
    } else {                                                                               \
        (self)->m_MarkerList = (unsigned long*)fn_8001CBD8(lbl_804A807C, ((self)->m_MarkerCount + 1) * 4); \
    }                                                                                      \
    (self)->m_MarkerList[(self)->m_MarkerCount] = (idx);                                   \
    (self)->m_MarkerCount++;                                                               \
}

#define SLF(T, o) (*(T*)((char*)this + (o)))

inline SLib_marker_entry_* MarkerEntry(SLib_marker_table_* m, unsigned long i) {
    return (SLib_marker_entry_*)(m->entries + i * 0x14);
}

// Virtual interface of the sound instances: slot k sits at vtable offset 8 + 4k (0x18 = f4 ... 0x70 = f26).
class SLib_vbase {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();                                            // 0x18 (DetachOneChild: called first)
    virtual void f5();
    virtual unsigned long f6(unsigned long mode);                 // 0x20 playback position (0xFFFFFFFF = none)
    virtual void f7();
    virtual void f8(const MTH_tt_Vector3* pos);                   // 0x28 position (virtual-path instances)
    virtual void f9();
    virtual void f10(const void* owner, unsigned long a, unsigned long b);   // 0x30 attach to owner
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual SLib_marker_table_* f17();                            // 0x4C marker container (may be null)
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();                                           // 0x70 destroy (I_Destroy)
};

class SLib_instance : public SLib_vbase {
public:
    enum te_InstanceState { te_Idle = 0, te_Playing = 1 };

    struct tt_ChannelItem {               // stride 0xB8
        unsigned long id;                 // 0x00
        unsigned long flags;              // 0x04 (1 volume, 2 span, 4 volume-int, 0x20 position)
        char pad08[0x04];
        long acc0c;                       // 0x0C
        char pad10[0x04];
        float pan14;                      // 0x14
        float f18;                        // 0x18 (zeroed by InitDynParams)
        float f1c;                        // 0x1C (zeroed by InitDynParams)
        char pad20[0x04];
        float span24;                     // 0x24
        float f28;                        // 0x28 (zeroed by InitDynParams)
        float f2c;                        // 0x2C (zeroed by InitDynParams)
        long tbl30[5];                    // 0x30
        long tbl44[5];                    // 0x44 (zeroed by InitDynParams)
        char pad58[0x14];
        long tbl6c[7];                    // 0x6C
        char pad88[0x18];
        MTH_tt_Vector3 pos;               // 0xA0
        char padAC[0x0C];
    };

    char pad004[0x1E8];
    unsigned long m_LastMarkerTime;       // 0x1EC
    unsigned short m_CurMarker;           // 0x1F0
    unsigned short m_PrioMarker;          // 0x1F2
    unsigned long m_MarkerCount;          // 0x1F4
    unsigned long* m_MarkerList;          // 0x1F8 (indices into the marker container)
    void* m_Lists[2];                     // 0x1FC (8-byte items, copied by Copy)
    unsigned long m_ListCounts[2];        // 0x204
    char pad20C[0x14];
    unsigned long m_ChannelCount;         // 0x220
    tt_ChannelItem* m_ChannelTable;       // 0x224

    static void CalcPan(float* out, float pan, float a, float b);
    static void CalcVolume(long* out, long a, long b);
    void InitDynParams();
    long u_GetCurrFreq() const;
    tt_ChannelItem* pt_GetChannelItem(unsigned long id);
    void AllocateChannelTable(unsigned long count);
    void CopyChannelTable(const tt_ChannelItem* src, unsigned long count);
    void SetChannelPosition(unsigned long id, const MTH_tt_Vector3* pos);
    void SetChannelVolume(unsigned long id, long vol);
    void SetChannelPan(unsigned long id, float pan);
    void SetChannelSPan(unsigned long id, float span);
    void Copy(SLib_instance* src);
    void AttachOneChild(SLib_instance* child) const;
    void DetachOneChild(SLib_instance* child);
    void ScanMarkers(unsigned long a, unsigned long b);
    void UpdateMarkers();
    float f_GetTimeSeek();
    float f_GetTotalTime();
    long u_GetLfeRank() const;
    void SetPriority(unsigned short p);
    void I_Destroy();
    long u_GetAverageDataRate() const;
    long i_GetCurrVolume() const;
    void RqState(te_InstanceState s);
};

void SLib_instance::CalcPan(float* out, float pan, float a, float b) {
    *out = (1.0f - pan) * b + pan * a;
    SLib_Clamp<float>(*out, -1.0f, 1.0f);
}

void SLib_instance::CalcVolume(long* out, long a, long b) {
    *out = a + b;
}

void SLib_instance::InitDynParams() {
    if (SLF(unsigned long, 0x08) & 0x200000) {
        SLF(long, 0x1E4) = i_GetCurrVolume();
        SLF(long, 0x1E8) = u_GetCurrFreq();
    }
    SLF(unsigned long, 0x08) &= ~0x200000UL;
    SLF(long, 0x7C) = 0;
    SLF(long, 0x78) = 0;
    SLF(float, 0xA4) = 1.0f;
    SLF(float, 0xA8) = 0.0f;
    SLF(float, 0xAC) = 0.0f;
    SLF(float, 0xB0) = 0.0f;
    SLF(float, 0xB4) = 0.0f;
    memset((char*)this + 0x80, 0, 0x14);
    memset((char*)this + 0x94, 0, 0x10);
    for (unsigned long i = 0; i < SLF(unsigned long, 0x220); i++) {
        ((tt_ChannelItem*)SLF(void*, 0x224))[i].f18 = 0.0f;
        ((tt_ChannelItem*)SLF(void*, 0x224))[i].f1c = 0.0f;
        ((tt_ChannelItem*)SLF(void*, 0x224))[i].f28 = 0.0f;
        ((tt_ChannelItem*)SLF(void*, 0x224))[i].f2c = 0.0f;
        ((tt_ChannelItem*)SLF(void*, 0x224))[i].acc0c = 0;
        memset(((tt_ChannelItem*)SLF(void*, 0x224))[i].tbl44, 0, 0x14);
    }
}

// NONMATCHING: 98% register allocation in the float-to-int tail (logic verified)
long SLib_instance::u_GetCurrFreq() const {
    float f = SLF(float, 0x6C) * SLF(float, 0xA4);
    SLib_Clamp<float>(f, lbl_8054F270, lbl_8054F258);
    return (long)((float)(unsigned long)SLF(unsigned long, 0xD4) * f + lbl_8054F0DC);
}

// Find the channel with this id; when missing, append one (table grows by one item).
SLib_instance::tt_ChannelItem* SLib_instance::pt_GetChannelItem(unsigned long id) {
    unsigned long n = m_ChannelCount;
    if (n != 0) {
        for (unsigned long i = 0; i < n; i++) {
            tt_ChannelItem* it = &m_ChannelTable[i];
            if (id == it->id) {
                return it;
            }
        }
        m_ChannelTable = (tt_ChannelItem*)fn_800404E8(lbl_804A807C, m_ChannelTable, (n + 1) * sizeof(tt_ChannelItem));
    } else {
        m_ChannelTable = (tt_ChannelItem*)fn_8001CBD8(lbl_804A807C, sizeof(tt_ChannelItem));
    }
    memset(&m_ChannelTable[m_ChannelCount], 0, sizeof(tt_ChannelItem));
    for (int k = 0; k < 7; k++) {
        m_ChannelTable[m_ChannelCount].tbl6c[k] = -10000;
    }
    for (int k = 0; k < 5; k++) {
        m_ChannelTable[m_ChannelCount].tbl30[k] = -10000;
    }
    m_ChannelTable[m_ChannelCount].id = id;
    m_ChannelCount++;
    return &m_ChannelTable[m_ChannelCount - 1];
}

// Resize the table to count items (only when the count changes): every item is reset, gets its index as id
// and the default -10000 values.
void SLib_instance::AllocateChannelTable(unsigned long count) {
    if (m_ChannelCount != count) {
        m_ChannelCount = count;
        m_ChannelTable = (tt_ChannelItem*)fn_800404E8(lbl_804A807C, m_ChannelTable, count * sizeof(tt_ChannelItem));
        memset(m_ChannelTable, 0, m_ChannelCount * sizeof(tt_ChannelItem));
        for (unsigned long i = 0; i < m_ChannelCount; i++) {
            for (int k = 0; k < 7; k++) {
                m_ChannelTable[i].tbl6c[k] = -10000;
            }
            for (int k = 0; k < 5; k++) {
                m_ChannelTable[i].tbl30[k] = -10000;
            }
            m_ChannelTable[i].id = i;
        }
    }
}

void SLib_instance::CopyChannelTable(const tt_ChannelItem* src, unsigned long count) {
    if (m_ChannelCount < count) {
        m_ChannelTable = (tt_ChannelItem*)fn_800404E8(lbl_804A807C, m_ChannelTable, count * sizeof(tt_ChannelItem));
    }
    m_ChannelCount = count;
    memcpy(m_ChannelTable, src, count * sizeof(tt_ChannelItem));
}

void SLib_instance::SetChannelPosition(unsigned long id, const MTH_tt_Vector3* pos) {
    if (SLF(unsigned short, 0x1E0) == 1) {
        f8(pos);
    } else {
        tt_ChannelItem* it = pt_GetChannelItem(id);
        MTH_M_VecCopy(&it->pos, pos);
        it->flags |= 0x20;
    }
}

void SLib_instance::SetChannelVolume(unsigned long id, long vol) {
    // branch-free clamp of vol to [-10000, 600] (the target computes it with sign masks)
    long m = (vol + 10000) >> 31;
    long lo = (m & -10000) | (vol & ~m);
    long m2 = (600 - lo) >> 31;
    vol = (m2 & 600) | (lo & ~m2);
    if (SLF(unsigned short, 0x1E0) == 1) {
        SLF(long, 0x78) += vol;
    } else {
        tt_ChannelItem* it = pt_GetChannelItem(id);
        it->acc0c += vol;
        it->flags |= 0x4;
    }
}

void SLib_instance::SetChannelPan(unsigned long id, float pan) {
    SLib_Clamp<float>(pan, lbl_8054F080, lbl_8054F078);
    if (SLF(unsigned short, 0x1E0) == 1) {
        SLF(float, 0x70) = pan;
    } else {
        tt_ChannelItem* it = pt_GetChannelItem(id);
        it->pan14 = pan;
        it->flags |= 0x1;
    }
}

void SLib_instance::SetChannelSPan(unsigned long id, float span) {
    SLib_Clamp<float>(span, lbl_8054F080, lbl_8054F078);
    if (SLF(unsigned short, 0x1E0) == 1) {
        SLF(float, 0x74) = span;
    } else {
        tt_ChannelItem* it = pt_GetChannelItem(id);
        it->span24 = span;
        it->flags |= 0x2;
    }
}

// Copy every field of src into this instance: scalars, sub-objects, channel table and marker lists.
void SLib_instance::Copy(SLib_instance* src) {
    char* d = (char*)this;
    char* s = (char*)src;
    *(unsigned long*)(d + 0x04) = *(unsigned long*)(s + 0x04);
    *(unsigned long*)(d + 0x08) = *(unsigned long*)(s + 0x08);
    *(unsigned long*)(d + 0x0C) = *(unsigned long*)(s + 0x0C);
    *(unsigned long*)(d + 0x10) = *(unsigned long*)(s + 0x10);
    fn_801C6FE8(d, *(long*)(s + 0x14));
    *(unsigned long*)(d + 0x18) = *(unsigned long*)(s + 0x18);
    *(unsigned long*)(d + 0x1C) = *(unsigned long*)(s + 0x1C);
    memcpy(d + 0x20, s + 0x20, 0x14);
    memcpy(d + 0x34, s + 0x34, 0x10);
    *(unsigned long*)(d + 0x44) = *(unsigned long*)(s + 0x44);
    memcpy(d + 0x48, s + 0x48, 0x14);
    memcpy(d + 0x5C, s + 0x5C, 0x10);
    *(float*)(d + 0x6C) = *(float*)(s + 0x6C);
    *(float*)(d + 0x70) = *(float*)(s + 0x70);
    *(float*)(d + 0x74) = *(float*)(s + 0x74);
    *(long*)(d + 0x1E4) = *(long*)(s + 0x1E4);
    *(long*)(d + 0x1E8) = *(long*)(s + 0x1E8);
    *(unsigned long*)(d + 0x78) = *(unsigned long*)(s + 0x78);
    *(unsigned long*)(d + 0x7C) = *(unsigned long*)(s + 0x7C);
    memcpy(d + 0x80, s + 0x80, 0x14);
    memcpy(d + 0x94, s + 0x94, 0x10);
    *(float*)(d + 0xA4) = *(float*)(s + 0xA4);
    *(float*)(d + 0xA8) = *(float*)(s + 0xA8);
    *(float*)(d + 0xAC) = *(float*)(s + 0xAC);
    *(float*)(d + 0xB0) = *(float*)(s + 0xB0);
    *(float*)(d + 0xB4) = *(float*)(s + 0xB4);
    memcpy(d + 0xB8, s + 0xB8, 0x1C);
    *(unsigned long*)(d + 0xD4) = *(unsigned long*)(s + 0xD4);
    SLIB_VEC_COPY((MTH_tt_Vector3*)(d + 0xD8), (MTH_tt_Vector3*)(s + 0xD8));
    fn_80036CC0(d + 0xE4, s + 0xE4);
    SLIB_VEC_COPY((MTH_tt_Vector3*)(d + 0x124), (MTH_tt_Vector3*)(s + 0x124));
    SLIB_VEC_COPY((MTH_tt_Vector3*)(d + 0x130), (MTH_tt_Vector3*)(s + 0x130));
    *(unsigned long*)(d + 0x13C) = *(unsigned long*)(s + 0x13C);
    *(unsigned long*)(d + 0x140) = *(unsigned long*)(s + 0x140);
    *(unsigned long*)(d + 0x144) = *(unsigned long*)(s + 0x144);
    SLIB_VEC_COPY((MTH_tt_Vector3*)(d + 0x148), (MTH_tt_Vector3*)(s + 0x148));
    fn_80036CC0(d + 0x154, s + 0x154);
    *(float*)(d + 0x194) = *(float*)(s + 0x194);
    *(short*)(d + 0x198) = *(short*)(s + 0x198);
    *(short*)(d + 0x19A) = *(short*)(s + 0x19A);
    *(unsigned long*)(d + 0x19C) = *(unsigned long*)(s + 0x19C);
    memcpy(d + 0x1A0, s + 0x1A0, 0x40);
    for (int i = 0; i < 2; i++) {
        if (m_Lists[i] != 0) {
            fn_800403C4(lbl_804A807C, m_Lists[i]);
        }
        m_Lists[i] = 0;
        if (src->m_ListCounts[i] != 0) {
            m_Lists[i] = fn_8001CBD8(lbl_804A807C, src->m_ListCounts[i] << 3);
            memcpy(m_Lists[i], src->m_Lists[i], src->m_ListCounts[i] << 3);
        }
        m_ListCounts[i] = src->m_ListCounts[i];
    }
    *(unsigned long*)(d + 0x20C) = *(unsigned long*)(s + 0x20C);
    CopyChannelTable((const tt_ChannelItem*)*(void**)(s + 0x224), *(unsigned long*)(s + 0x220));
}

void SLib_instance::AttachOneChild(SLib_instance* child) const {
    if (child != 0) {
        *(unsigned long*)((char*)child + 0x08) |= 0x04000002UL;
        child->f10(this, 0, 0);
        *(unsigned long*)((char*)child + 0x1C) = *(unsigned long*)((char*)this + 0x1C);
    }
}

void SLib_instance::DetachOneChild(SLib_instance* child) {
    if (child != 0) {
        child->f4();
        *(unsigned long*)((char*)child + 0x08) = (*(unsigned long*)((char*)child + 0x08) & 0xFBFFFFFDUL) | 0x10000000UL;
        child->f10(SLF(void*, 0x13C), 0, 0);
        *(unsigned long*)((char*)child + 0x228) = 0;
        *(unsigned long*)((char*)child + 0x22C) = 0;
    }
}

// Count the markers of the instance that start at *a / end at *b; fills whichever of *a / *b is -1 (returns count).
// The last loop is unreachable (both *a and *b are -1 only in the first branch); the target still re-reads *a / *b
// in every iteration, which the volatile reads reproduce (no effect on the live paths).
extern "C" long fn_801C67A8(SLib_instance* self, long* a, long* b) {
    long cnt = 0;
    if ((*(unsigned long*)((char*)self + 0x08) & 0xC0) == 0) return 0;
    if (self->m_MarkerCount == 0) return 0;
    SLib_marker_table_* m = self->f17();
    if (m == 0) return 0;
    if (*a == -1 && *b == -1) {
        cnt = self->m_MarkerCount;
        *a = MarkerEntry(m, self->m_MarkerList[0])->start;
        *b = MarkerEntry(m, self->m_MarkerList[0])->end;
    } else if (*a != -1) {
        for (unsigned long i = 0; i < self->m_MarkerCount; i++) {
            SLib_marker_entry_* e = MarkerEntry(m, self->m_MarkerList[i]);
            if (*a == e->start) {
                cnt++;
                if (*b == -1) *b = e->end;
            }
        }
    } else if (*b != -1) {
        for (unsigned long i = 0; i < self->m_MarkerCount; i++) {
            SLib_marker_entry_* e = MarkerEntry(m, self->m_MarkerList[i]);
            if (*b == e->end) {
                cnt++;
                if (*a == -1) *a = e->start;
            }
        }
    } else {
        for (unsigned long i = 0; i < self->m_MarkerCount; i++) {
            SLib_marker_entry_* e = MarkerEntry(m, self->m_MarkerList[i]);
            if (*(volatile long*)b == e->end && *(volatile long*)a == e->start) {
                cnt++;
            }
        }
    }
    return cnt;
}

// Enables (b != 0) or disables marker scanning for one direction bit (a != 0: 0x80, else 0x40). Disabling frees
// the marker list but does not clear the pointer at +0x1F8 (UpdateMarkers / AppendMarker later reuse it).
void SLib_instance::ScanMarkers(unsigned long a, unsigned long b) {
    unsigned long bit = 0x40;
    if (a != 0) bit = 0x80;
    if ((SLF(unsigned long, 0x08) & 0xC0) == 0) {
        m_LastMarkerTime = f6(1);
    }
    if (b != 0) {
        SLF(unsigned long, 0x08) |= bit;
    } else {
        SLF(unsigned long, 0x08) &= ~bit;
        if (m_MarkerList != 0) {
            fn_800403C4(lbl_804A807C, m_MarkerList);
        }
        m_MarkerCount = 0;
    }
    if ((SLF(unsigned long, 0x08) & 0xC0) == 0) {
        m_CurMarker = 0xFFFF;
        m_PrioMarker = 0xFFFF;
    }
}

// Rebuild the list of markers passed since the last update (cur = playback position, prev = +0x1EC).
void SLib_instance::UpdateMarkers() {
    if ((SLF(unsigned long, 0x08) & 0xC0) == 0) return;
    m_CurMarker = 0xFFFF;
    m_PrioMarker = 0xFFFF;
    SLib_marker_table_* m = f17();
    if (m == 0) return;
    if (m->count == 0) return;
    unsigned long cur = f6(0);
    if (cur == 0xFFFFFFFFUL) return;
    if (m_MarkerList != 0) {
        fn_800403C4(lbl_804A807C, m_MarkerList);
    }
    m_MarkerList = 0;
    m_MarkerCount = 0;
    unsigned long i;
    unsigned short idx;
    if (cur >= m_LastMarkerTime) {
        // markers in ]prev, cur]: skip to the first one at or after prev, then take them up to cur
        for (i = 0; i < m->count; i++) {
            if (MarkerEntry(m, m->indices[i])->time >= m_LastMarkerTime) {
                for (; i < m->count; i++) {
                    idx = m->indices[i];
                    if (MarkerEntry(m, idx)->time > cur) break;
                    SLIB_APPEND_MARKER(this, idx);
                }
                break;
            }
        }
    } else {
        // playback wrapped: markers up to cur, then every marker from prev to the end
        for (i = 0; i < m->count; i++) {
            idx = m->indices[i];
            if (MarkerEntry(m, idx)->time > cur) break;
            SLIB_APPEND_MARKER(this, idx);
        }
        for (; i < m->count; i++) {
            if (MarkerEntry(m, m->indices[i])->time >= m_LastMarkerTime) {
                for (; i < m->count; i++) {
                    idx = m->indices[i];
                    SLIB_APPEND_MARKER(this, idx);
                }
                break;
            }
        }
    }
    m_LastMarkerTime = cur;
}

// Playback position / length of the marker container (0 when there is none).
float SLib_instance::f_GetTimeSeek() {
    SLib_marker_table_* m = f17();
    if (m == 0 || m->length == 0) return lbl_8054F060;
    float pos = f6(1);
    return pos / (float)m->length;
}

float SLib_instance::f_GetTotalTime() {
    if (SLF(unsigned long, 0x10) != 0) return lbl_8054F080;
    if (f17() == 0) return lbl_8054F060;
    SLib_marker_table_* m = f17();
    float t = m->endTime;
    return t / (float)m->length;
}

long SLib_instance::u_GetLfeRank() const {
    char* c = *(char**)((char*)this + 0x0C);
    char* o = *(char**)(c + 0x08);
    if (o == 0) return -1;
    if (*(unsigned short*)(o + 0x42) < 3) return -1;
    unsigned long f = *(unsigned long*)(o + 0x48);
    if (f & 0x08) return 2 + ((f & 0x04) != 0);
    return -1;
}

// Sets the play delay: 0.0 clears it (leaving the RqState(1) path), otherwise delay + time since the time base stamp.
// NONMATCHING: 99.9% byte-identical; only the relocation name differs (lbl_8054DBA4 vs lbl_8054DBA0+4 of the u64 stamp)
extern "C" void fn_801C6F48(char* self, float delay) {
    if (delay == lbl_8054F060) {
        if (*(float*)(self + 0x194) != lbl_8054F060) {
            ((SLib_instance*)self)->RqState(SLib_instance::te_Playing);
        }
        *(float*)(self + 0x194) = lbl_8054F060;
    } else {
        unsigned long long base = lbl_8054DBA0;
        *(float*)(self + 0x194) = delay + (float)(lbl_8054DBD0 * fn_802A67C8(OSGetTime() - base));
    }
}

// Stores the instance state at +0x14 (called by Copy and the state machine).
extern "C" void fn_801C6FE8(void* self, long state) {
    *(long*)((char*)self + 0x14) = state;
}

void SLib_instance::SetPriority(unsigned short p) {
    SLF(short, 0x19A) = (short)p;
    lbl_8054E010 = 1;
}

void SLib_instance::I_Destroy() {
    f26();
}

// Average data rate of the stream: channels (+0x1E0) * current frequency * (data size / length) / 1024, rounded.
long SLib_instance::u_GetAverageDataRate() const {
    long rate = 0;
    unsigned long n = SLF(unsigned short, 0x1E0);
    unsigned long fr = u_GetCurrFreq();
    float f = (float)(fr * n);
    SLib_marker_table_* m = ((SLib_instance*)this)->f17();
    if (m != 0) {
        float a = m->field58;
        float r = f * (a / (float)m->endTime) / 1024.0f;
        rate = (long)(0.5f + r);
    }
    return rate;
}
