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
extern unsigned long lbl_8054DBA0;                  // time base stamp (hi / lo words)
extern unsigned long lbl_8054DBA4;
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

// Virtual slot: vptr read at obj+0, entry at byte offset so (volatile vptr so a stored vptr is reloaded).
inline void* VSLOT(void* obj, unsigned long so) {
    void** volatile* vp = (void** volatile*)obj;
    void** vt = *vp;
    return vt[so / 4];
}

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
    long start;                           // 0x0C
    long end;                             // 0x10
};

#define SLF(T, o) (*(T*)((char*)this + (o)))

// Marker container: virtual getter at slot 0x4C of the instance (may be null).
inline SLib_marker_table_* MarkerTable(void* self) {
    return (SLib_marker_table_*)((void* (*)(void*))VSLOT(self, 0x4C))(self);
}

inline SLib_marker_entry_* MarkerEntry(SLib_marker_table_* m, unsigned long i) {
    return (SLib_marker_entry_*)(m->entries + i * 0x14);
}

// Append marker index idx to the instance list (+0x1F8, count +0x1F4); also records it as current (+0x1F0).
inline void AppendMarker(char* self, unsigned long idx) {
    *(unsigned short*)(self + 0x1F0) = (unsigned short)idx;
    unsigned long n = *(unsigned long*)(self + 0x1F4);
    unsigned long* list = *(unsigned long**)(self + 0x1F8);
    if (list != 0) {
        list = (unsigned long*)fn_800404E8(lbl_804A807C, list, (n + 1) * 4);
    } else {
        list = (unsigned long*)fn_8001CBD8(lbl_804A807C, (n + 1) * 4);
    }
    *(unsigned long**)(self + 0x1F8) = list;
    list[n] = idx;
    *(unsigned long*)(self + 0x1F4) = n + 1;
}

class SLib_instance {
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
        char pad44[0x28];
        long tbl6c[7];                    // 0x6C
        char pad88[0x18];
        MTH_tt_Vector3 pos;               // 0xA0
        char padAC[0x0C];
    };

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

// NONMATCHING: 71% operand order of the fmadds and the 1.0 constant reload (logic verified)
void SLib_instance::CalcPan(float* out, float pan, float a, float b) {
    float hi = lbl_8054F078;
    *out = b * (hi - pan) + pan * a;
    SLib_Clamp<float>(*out, lbl_8054F080, hi);
}

void SLib_instance::CalcVolume(long* out, long a, long b) {
    *out = a + b;
}

// NONMATCHING: 56% loop and frame layout differ; logic verified
void SLib_instance::InitDynParams() {
    if (SLF(unsigned long, 0x08) & 0x200000) {
        SLF(long, 0x1E4) = i_GetCurrVolume();
        SLF(long, 0x1E8) = u_GetCurrFreq();
    }
    SLF(unsigned long, 0x08) &= ~0x200000UL;
    SLF(long, 0x78) = 0;
    SLF(long, 0x7C) = 0;
    SLF(float, 0xA4) = lbl_8054F078;
    SLF(float, 0xA8) = lbl_8054F060;
    SLF(float, 0xAC) = lbl_8054F060;
    SLF(float, 0xB0) = lbl_8054F060;
    SLF(float, 0xB4) = lbl_8054F060;
    memset((char*)this + 0x80, 0, 0x14);
    memset((char*)this + 0x94, 0, 0x10);
    unsigned long n = SLF(unsigned long, 0x220);
    for (unsigned long i = 0; i < n; i++) {
        tt_ChannelItem* it = (tt_ChannelItem*)((char*)SLF(void*, 0x224) + i * 0xB8);
        it->acc0c = 0;
        it->f18 = lbl_8054F060;
        it->f1c = lbl_8054F060;
        it->f28 = lbl_8054F060;
        it->f2c = lbl_8054F060;
        memset((char*)it + 0x44, 0, 0x14);
    }
}

// NONMATCHING: 98% register allocation in the float-to-int tail (logic verified)
long SLib_instance::u_GetCurrFreq() const {
    float f = SLF(float, 0x6C) * SLF(float, 0xA4);
    SLib_Clamp<float>(f, lbl_8054F270, lbl_8054F258);
    return (long)((float)(unsigned long)SLF(unsigned long, 0xD4) * f + lbl_8054F0DC);
}

// Find the channel with this id; when missing, append one (table grows by one item).
// NONMATCHING: 56% search/append loop layout and register choice (logic verified)
SLib_instance::tt_ChannelItem* SLib_instance::pt_GetChannelItem(unsigned long id) {
    unsigned long n = SLF(unsigned long, 0x220);
    tt_ChannelItem* table = (tt_ChannelItem*)SLF(void*, 0x224);
    for (unsigned long i = 0; i < n; i++) {
        if (table[i].id == id) {
            return &table[i];
        }
    }
    if (n == 0) {
        SLF(void*, 0x224) = fn_8001CBD8(lbl_804A807C, 0xB8);
    } else {
        SLF(void*, 0x224) = fn_800404E8(lbl_804A807C, table, (n + 1) * 0xB8);
    }
    table = (tt_ChannelItem*)SLF(void*, 0x224);
    memset((char*)table + n * 0xB8, 0, 0xB8);
    tt_ChannelItem* it = (tt_ChannelItem*)((char*)table + n * 0xB8);
    for (int k = 0; k < 7; k++) {
        it->tbl6c[k] = -10000;
    }
    for (int k = 0; k < 5; k++) {
        it->tbl30[k] = -10000;
    }
    it->id = id;
    SLF(unsigned long, 0x220) = n + 1;
    return it;
}

// Resize the table to count items; new items get their index as id and the default -10000 values.
// NONMATCHING: 67% loop structure and register choice (logic verified)
void SLib_instance::AllocateChannelTable(unsigned long count) {
    if (SLF(unsigned long, 0x220) < count) {
        SLF(void*, 0x224) = fn_800404E8(lbl_804A807C, SLF(void*, 0x224), count * 0xB8);
    }
    SLF(unsigned long, 0x220) = count;
    tt_ChannelItem* table = (tt_ChannelItem*)SLF(void*, 0x224);
    memset(table, 0, count * 0xB8);
    for (unsigned long i = 0; i < count; i++) {
        tt_ChannelItem* it = &table[i];
        for (int k = 0; k < 7; k++) {
            it->tbl6c[k] = -10000;
        }
        for (int k = 0; k < 5; k++) {
            it->tbl30[k] = -10000;
        }
        it->id = i;
    }
}

// NONMATCHING: 96% register allocation around memcpy (logic verified)
void SLib_instance::CopyChannelTable(const tt_ChannelItem* src, unsigned long count) {
    if (SLF(unsigned long, 0x220) < count) {
        SLF(void*, 0x224) = fn_8001CBD8(lbl_804A807C, count * 0xB8);
    }
    SLF(unsigned long, 0x220) = count;
    memcpy(SLF(void*, 0x224), src, count * 0xB8);
}

// NONMATCHING: 99% register allocation in the position copy (logic verified)
void SLib_instance::SetChannelPosition(unsigned long id, const MTH_tt_Vector3* pos) {
    if (SLF(unsigned short, 0x1E0) == 1) {
        ((void (*)(void*, const MTH_tt_Vector3*))VSLOT(this, 0x28))(this, pos);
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
// NONMATCHING: 79% field copy order and register use; sub-objects copied via fn_80036CC0 and 12/24-byte memcpy instead of paired-single moves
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
    memcpy(d + 0xD8, s + 0xD8, 0x0C);
    fn_80036CC0(d + 0xE4, s + 0xE4);
    memcpy(d + 0x124, s + 0x124, 0x18);
    *(unsigned long*)(d + 0x13C) = *(unsigned long*)(s + 0x13C);
    *(unsigned long*)(d + 0x140) = *(unsigned long*)(s + 0x140);
    *(unsigned long*)(d + 0x144) = *(unsigned long*)(s + 0x144);
    memcpy(d + 0x148, s + 0x148, 0x0C);
    fn_80036CC0(d + 0x154, s + 0x154);
    *(float*)(d + 0x194) = *(float*)(s + 0x194);
    *(short*)(d + 0x198) = *(short*)(s + 0x198);
    *(short*)(d + 0x19A) = *(short*)(s + 0x19A);
    *(unsigned long*)(d + 0x19C) = *(unsigned long*)(s + 0x19C);
    memcpy(d + 0x1A0, s + 0x1A0, 0x40);
    for (int i = 0; i < 2; i++) {
        void** dl = (void**)(d + 0x1FC + i * 4);
        unsigned long* dc = (unsigned long*)(d + 0x204 + i * 4);
        unsigned long n = *(unsigned long*)(s + 0x204 + i * 4);
        if (*dl != 0) {
            fn_800403C4(lbl_804A807C, *dl);
        }
        *dl = 0;
        if (n != 0) {
            *dl = fn_8001CBD8(lbl_804A807C, n << 3);
            memcpy(*dl, *(void**)(s + 0x1FC + i * 4), n << 3);
        }
        *dc = n;
    }
    *(unsigned long*)(d + 0x20C) = *(unsigned long*)(s + 0x20C);
    CopyChannelTable((const tt_ChannelItem*)*(void**)(s + 0x224), *(unsigned long*)(s + 0x220));
}

// NONMATCHING: 90% register allocation (logic verified)
void SLib_instance::AttachOneChild(SLib_instance* child) const {
    if (child != 0) {
        *(unsigned long*)((char*)child + 0x08) |= 0x04000002UL;
        ((void (*)(void*, const void*, long, long))VSLOT(child, 0x30))(child, this, 0, 0);
        *(unsigned long*)((char*)child + 0x1C) = *(unsigned long*)((char*)this + 0x1C);
    }
}

// NONMATCHING: 90% register allocation (logic verified)
void SLib_instance::DetachOneChild(SLib_instance* child) {
    if (child != 0) {
        ((void (*)(void*))VSLOT(child, 0x18))(child);
        *(unsigned long*)((char*)child + 0x08) = (*(unsigned long*)((char*)child + 0x08) & 0xFBFFFFFDUL) | 0x10000000UL;
        ((void (*)(void*, void*, long, long))VSLOT(child, 0x30))(child, SLF(void*, 0x13C), 0, 0);
        *(unsigned long*)((char*)child + 0x228) = 0;
        *(unsigned long*)((char*)child + 0x22C) = 0;
    }
}

// Count the markers of the instance that start at *a / end at *b; fills whichever of *a / *b is -1 (returns count).
// NONMATCHING: 59% duplicated loop bodies of the target not reproduced; logic verified
extern "C" long fn_801C67A8(char* self, long* a, long* b) {
    if ((*(unsigned long*)(self + 0x08) & 0xC0) == 0) return 0;
    if (*(unsigned long*)(self + 0x1F4) == 0) return 0;
    SLib_marker_table_* m = MarkerTable(self);
    if (m == 0) return 0;
    unsigned long n = *(unsigned long*)(self + 0x1F4);
    unsigned long* list = *(unsigned long**)(self + 0x1F8);
    long cnt = 0;
    if (*a == -1 && *b == -1) {
        SLib_marker_entry_* e = MarkerEntry(m, list[0]);
        *a = e->start;
        *b = e->end;
        return (long)n;
    }
    if (*a != -1) {
        for (unsigned long i = 0; i < n; i++) {
            SLib_marker_entry_* e = MarkerEntry(m, list[i]);
            if (e->start == *a) {
                cnt++;
                if (*b == -1) *b = e->end;
            }
        }
    } else {
        for (unsigned long i = 0; i < n; i++) {
            SLib_marker_entry_* e = MarkerEntry(m, list[i]);
            if (e->end == *b) {
                cnt++;
                if (*a == -1) *a = e->start;
            }
        }
    }
    return cnt;
}

// NONMATCHING: 71% register allocation and branch layout (logic verified)
void SLib_instance::ScanMarkers(unsigned long a, unsigned long b) {
    unsigned long bit = (a != 0) ? 0x80UL : 0x40UL;
    if ((SLF(unsigned long, 0x08) & 0xC0) == 0) {
        SLF(unsigned long, 0x1EC) = ((unsigned long (*)(void*, long))VSLOT(this, 0x20))(this, 1);
    }
    if (b != 0) {
        SLF(unsigned long, 0x08) |= bit;
    } else {
        if (SLF(void*, 0x1F8) != 0) {
            fn_800403C4(lbl_804A807C, SLF(void*, 0x1F8));
        }
        SLF(unsigned long, 0x08) &= ~bit;
        SLF(unsigned long, 0x1F4) = 0;
    }
    if ((SLF(unsigned long, 0x08) & 0xC0) == 0) {
        SLF(unsigned short, 0x1F0) = 0xFFFF;
        SLF(unsigned short, 0x1F2) = 0xFFFF;
    }
}

// Rebuild the list of markers passed since the last update (cur = playback position, prev = +0x1EC).
// NONMATCHING: 54% target inlines the marker append in four loop copies; written as one helper (logic verified)
void SLib_instance::UpdateMarkers() {
    if ((SLF(unsigned long, 0x08) & 0xC0) == 0) return;
    SLF(unsigned short, 0x1F0) = 0xFFFF;
    SLF(unsigned short, 0x1F2) = 0xFFFF;
    SLib_marker_table_* m = MarkerTable(this);
    if (m == 0 || m->count == 0) return;
    unsigned long cur = ((unsigned long (*)(void*, long))VSLOT(this, 0x20))(this, 0);
    if (cur == 0xFFFFFFFFUL) return;
    if (SLF(void*, 0x1F8) != 0) {
        fn_800403C4(lbl_804A807C, SLF(void*, 0x1F8));
    }
    unsigned long prev = SLF(unsigned long, 0x1EC);
    SLF(void*, 0x1F8) = 0;
    SLF(unsigned long, 0x1F4) = 0;
    if (cur >= prev) {
        for (unsigned long i = 0; i < m->count; i++) {
            if (MarkerEntry(m, m->indices[i])->time >= prev) {
                for (unsigned long j = i; j < m->count; j++) {
                    if (MarkerEntry(m, m->indices[j])->time > cur) break;
                    AppendMarker((char*)this, m->indices[j]);
                }
                break;
            }
        }
    } else {
        unsigned long k = 0;
        while (k < m->count && MarkerEntry(m, m->indices[k])->time <= cur) {
            AppendMarker((char*)this, m->indices[k]);
            k++;
        }
        for (unsigned long j = k; j < m->count; j++) {
            if (MarkerEntry(m, m->indices[j])->time >= prev) {
                for (; j < m->count; j++) {
                    AppendMarker((char*)this, m->indices[j]);
                }
                break;
            }
        }
    }
    SLF(unsigned long, 0x1EC) = cur;
}

// Playback position / length of the marker container (0 when there is none).
// NONMATCHING: 94% register allocation in the float division (logic verified)
float SLib_instance::f_GetTimeSeek() {
    SLib_marker_table_* m = MarkerTable(this);
    if (m == 0 || m->length == 0) return lbl_8054F060;
    unsigned long pos = ((unsigned long (*)(void*, long))VSLOT(this, 0x20))(this, 1);
    return (float)pos / (float)m->length;
}

// NONMATCHING: 94% register allocation in the float division (logic verified)
float SLib_instance::f_GetTotalTime() {
    if (SLF(unsigned long, 0x10) != 0) return lbl_8054F080;
    if (MarkerTable(this) == 0) return lbl_8054F060;
    SLib_marker_table_* m = MarkerTable(this);
    return (float)m->endTime / (float)m->length;
}

// NONMATCHING: 81% branch layout of the flag test (logic verified)
long SLib_instance::u_GetLfeRank() const {
    char* c = *(char**)((char*)this + 0x0C);
    char* o = *(char**)(c + 0x08);
    if (o == 0) return -1;
    if (*(unsigned short*)(o + 0x42) < 3) return -1;
    unsigned long f = *(unsigned long*)(o + 0x48);
    if ((f & 0x08) == 0) return -1;
    return 2 + ((f & 0x04) != 0);
}

// Sets the play delay: 0.0 clears it (leaving the RqState(1) path), otherwise delay + time since the time base stamp.
// NONMATCHING: 82% register allocation around the time-base subtraction (logic verified)
extern "C" void fn_801C6F48(char* self, float delay) {
    if (delay == lbl_8054F060) {
        if (*(float*)(self + 0x194) != lbl_8054F060) {
            ((SLib_instance*)self)->RqState(SLib_instance::te_Playing);
        }
        *(float*)(self + 0x194) = lbl_8054F060;
    } else {
        unsigned long long now = OSGetTime();
        unsigned long long base = ((unsigned long long)lbl_8054DBA0 << 32) | lbl_8054DBA4;
        double t = fn_802A67C8(now - base);
        *(float*)(self + 0x194) = delay + (float)(lbl_8054DBD0 * t);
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

// NONMATCHING: 97% tail call register allocation (logic verified)
void SLib_instance::I_Destroy() {
    ((void (*)(void*))VSLOT(this, 0x70))(this);
}

// NONMATCHING: 49% stack layout and float conversions via unsigned bias (logic verified)
long SLib_instance::u_GetAverageDataRate() const {
    unsigned long prod = (unsigned long)*(unsigned short*)((char*)this + 0x1E0) * (unsigned long)u_GetCurrFreq();
    SLib_marker_table_* m = MarkerTable((void*)this);
    if (m == 0) return 0;
    float rate = (float)prod;
    float v = lbl_8054F0DC + rate * ((float)m->field58 / (float)m->endTime) * lbl_8054F360;
    return (long)v;
}
