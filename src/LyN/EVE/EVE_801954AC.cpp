// EVE track and signal loading (LOA/loader side of the event system), packet D0465: 0x801954AC-0x80196478.
// Layouts from the asm (raw offsets):
//   EVE_tt_ListTracks (0x2C): +0x0 EVE_tt_Track* tracks (stride 0x20, count +0x4), +0x8 flags (0x1 after-loaded,
//     0x2 signal tracks present, 0x8, 0x10, 0x20 specific-loaded, 0x80 rejected), +0x10 EVE_tt_ListSignalTracks*,
//     +0x14 load result (0xFFFFFFFF = failed), +0x28 EVE_tt_ObjArray*.
//   EVE_tt_Track (0x20): +0xC u8 kind (switch in AfterLoadingTrl).
//   EVE_tt_ListSignalTracks (0xC): +0x0 u16, +0x4 count, +0x8 EVE_tt_SignalTrack items.
//   EVE_tt_SignalTrack (0x20): +0x0 u32, +0x4 count, +0x8 EVE_tt_Signal items (stride 8), +0xC count, +0x10 triggers
//     (stride 0xE8), +0x14 count, +0x18 callbacks (stride 0x98), +0x1C u32.
//   EVE_tt_Signal (8): u16 +0 (or +2 first read), +2 start, +4 length, +6 flags.
//   EVE_tt_SignalInterval (0x14): +0x4 prev signal, +0xC next signal.
#include "LyN/lyn.h"

struct EVE_tt_ObjArray;
struct EVE_tt_ListSignalTracks;
struct EVE_tt_SignalTrack;
struct EVE_tt_Trigger;
struct EVE_tt_Callback;
struct EVE_tt_Signal;
struct EVE_tt_ListTracks;
struct LOA_tt_Ref { char pad0[4]; unsigned long n4; struct OBJ* obj8; };

#define U16AT(p, o) (*(unsigned short*)((char*)(p) + (o)))

struct EVE_tt_Track { char pad0[0xc]; unsigned char kindC; char pad1[0x13]; };

struct EVE_tt_ListTracks {
    EVE_tt_Track* tracks;                   // +0x00
    unsigned long count4;                   // +0x04
    unsigned long flags8;                   // +0x08
    char pad0c[4];
    EVE_tt_ListSignalTracks* sig10;         // +0x10
    unsigned long u14;                      // +0x14
    char pad18[0x10];
    EVE_tt_ObjArray* p28;                   // +0x28
};

struct EVE_tt_ObjArray {
    unsigned long count;                    // +0x00
    void* items;                            // +0x04 (4-byte entries)
    unsigned short u16_AddAndGetObjId(OBJ* o, unsigned long n);
};

struct EVE_tt_ListSignalTracks {
    unsigned short u0;                      // +0x00
    unsigned long count4;                   // +0x04
    EVE_tt_SignalTrack* items8;             // +0x08
};

struct EVE_tt_Signal {
    unsigned short u0, u2, u4, u6;
    EVE_tt_Signal& operator=(const EVE_tt_Signal& o);
};

struct EVE_tt_SignalInterval {
    unsigned long pad0;
    EVE_tt_Signal prev;                     // +0x04
    EVE_tt_Signal next;                     // +0x0C
};

struct EVE_tt_SignalTrack {
    unsigned long u0;                       // +0x00
    unsigned long count4;                   // +0x04
    EVE_tt_Signal* items8;                  // +0x08
    unsigned long count12;                  // +0x0C
    EVE_tt_Trigger* items10;                // +0x10
    unsigned long count14;                  // +0x14
    EVE_tt_Callback* items18;               // +0x18
    unsigned long u1c;                      // +0x1C
};

struct EVE_tt_Trigger { char pad0[0xe0]; unsigned short ue0; unsigned short ue2; unsigned short ue4; };
struct EVE_tt_Callback { char pad0[0x8c]; unsigned long u8c; unsigned short u90; unsigned short u92; unsigned short u94; };

extern char lbl_804A807C[0x480];            // engine heap (alloc fn_800400DC, free fn_800403C4)
extern void* lbl_8054DD80;                  // loader
extern void* lbl_8054DD84;                  // loader universe

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" char* fn_80007368(void* heap);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_8003101C(void* loader, void* ref, unsigned long* out, long a, long b, long c);
extern "C" unsigned short fn_8002CC1C(unsigned long** cur, long kind, long flags);
extern "C" unsigned long fn_8002CCDC(unsigned long** cur, long kind, long a, long b);
extern "C" void fn_8002D720(void* dst, unsigned long** cur, long size, long kind, long flags);
extern "C" void fn_80137B4C(void* a, void* b, void* c, long d, long e);
extern "C" void* LoadStock__3ViDFP13ViD_tt_Stock_Pv(void* stock, void* cur);
extern "C" void* LoadTrigger__3SCRFP15SCR_tt_Trigger_Pv(void* trig, void* cur);
extern "C" void ResolveTrigger__3SCRFP15SCR_tt_Trigger_UlPc(void* trig, unsigned long a, char* b);
extern "C" void ResolveStock__3SCRFP13ViD_tt_Stock_UlPc(void* stock, unsigned long a, char* b);
extern "C" void fn_801920D4(void* lt, void* tr);
extern "C" void fn_801B0A74(void* lt, void* tr);
extern "C" unsigned long* fn_80195DE8(unsigned long* cur, EVE_tt_Signal* s, unsigned long mode);
extern "C" long fn_80196410(EVE_tt_SignalTrack* track, unsigned short a, unsigned short b);

// Heap helpers (straight-line, so they inline like the original).
static inline void* EVE_Alloc(unsigned long size) {
    char* h = fn_80007368(lbl_804A807C);
    return fn_800400DC(lbl_804A807C, size, *(void**)(h + 0x24));
}
static inline void EVE_Free(void* p) { fn_800403C4(lbl_804A807C, p); }

class EVE {
public:
    static void SetSpecific(EVE_tt_ListTracks* lt);
    static unsigned long* pu32_LoadSpecific(EVE_tt_ListTracks* lt, unsigned long* pu);
    static unsigned long* pu32_LoadSpecific_Cinematic(EVE_tt_ListTracks* lt, unsigned long* pu);
    static EVE_tt_ListTracks* pt_LoadTrl(unsigned long unused, unsigned long* pu);
    static void* p_Callback_LoadTrl(LOA_tt_Ref* arg0);
    static void LoadTrl(EVE_tt_ListTracks* lt, unsigned long* pu);
    static void ScriptTrack_Resolve(EVE_tt_ListTracks* lt, EVE_tt_Track* tr);
    static void ResolveEventTrl_camera(EVE_tt_ListTracks* lt, EVE_tt_Track* tr);
    static void AnimSnapTrack_Resolve(EVE_tt_ListTracks* lt, EVE_tt_Track* tr);
    static void SnapTrack_Resolve(EVE_tt_ListTracks* lt, EVE_tt_Track* tr);
    static void DialogTrack_Resolve(EVE_tt_ListTracks* lt, EVE_tt_Track* tr);
    static void AfterLoadingTrl(EVE_tt_ListTracks* lt);
    static void AfterLoadingSpecific(EVE_tt_ListTracks* lt);
    static void AfterLoadingSpecific_Cinematic(EVE_tt_ListTracks* lt);
    static unsigned long* pu32_LoadListSignalTracks(unsigned long* cur, EVE_tt_ListSignalTracks& l);
    static unsigned long* pu32_LoadSignalTrack(unsigned long* cur, EVE_tt_SignalTrack& t);
    static unsigned long* pu32_LoadTrigger(unsigned long* cur, EVE_tt_Trigger& t, unsigned long mode);
    static unsigned long* pu32_LoadCallback(unsigned long* cur, EVE_tt_Callback& c, unsigned long mode);
    static void InitListSignalTracks(EVE_tt_ListSignalTracks& l);
    static void DestroyListSignalTracks(EVE_tt_ListSignalTracks& l);
    static void RemoveListSignalTracks(EVE_tt_ListTracks* lt);
    static void InitSignalTrack(EVE_tt_SignalTrack& t);
    static void DestroySignalTrack(EVE_tt_SignalTrack& t);
    static EVE_tt_SignalTrack* pt_FindSignalTrack(const EVE_tt_ListSignalTracks& l, unsigned long key);
    static unsigned long u32_FindSignal(const EVE_tt_SignalTrack& t, unsigned short key, unsigned long idx);
    static long b_GetSignalsAroundFrame(const EVE_tt_SignalTrack& t, unsigned short frame, EVE_tt_SignalInterval& iv);
    static long b_GetSignalAtFrame(const EVE_tt_SignalTrack& t, unsigned short frame, EVE_tt_Signal*& out);
};

// ---- 0x801954AC ----
// NONMATCHING: 96.9% branch layout around the 0x10 test (one instruction short)
unsigned long* EVE::pu32_LoadSpecific(EVE_tt_ListTracks* lt, unsigned long* pu) {
    if (!(lt->flags8 & 0x20)) return pu;
    lt->flags8 &= ~0x20;
    SetSpecific(lt);
    if (lt->flags8 & 8) return pu;
    if (lt->flags8 & 0x10) {
    } else {
        pu = pu32_LoadSpecific_Cinematic(lt, pu);
    }
    return pu;
}

// ---- 0x80195538 ----
unsigned long* EVE::pu32_LoadSpecific_Cinematic(EVE_tt_ListTracks* lt, unsigned long* pu) {
    unsigned long* cur = pu;
    unsigned long n = fn_8002CCDC(&cur, 2, 0, 0);
    if (n != 0) {
        EVE_tt_ObjArray* arr = (EVE_tt_ObjArray*)EVE_Alloc(8);
        lt->p28 = arr;
        arr->count = 0;
        arr->items = 0;
        for (unsigned long i = 0; i < n; i++) {
            unsigned long id = fn_8002CCDC(&cur, 2, 0, 0);
            lt->p28->u16_AddAndGetObjId((OBJ*)id, 1);
        }
    } else {
        lt->p28 = 0;
    }
    return cur;
}

// ---- 0x801955FC ----
EVE_tt_ListTracks* EVE::pt_LoadTrl(unsigned long unused, unsigned long* pu) {
    EVE_tt_ListTracks* lt = (EVE_tt_ListTracks*)EVE_Alloc(0x2c);
    memset(lt, 0, 0x2c);
    LoadTrl(lt, pu);
    if (lt->u14 == 0xFFFFFFFF) {
        EVE_Free(lt);
        return 0;
    }
    if (lt->flags8 & 0x80) return 0;
    return lt;
}

// ---- 0x801956A0 ----
void* EVE::p_Callback_LoadTrl(LOA_tt_Ref* arg0) {
    unsigned long out;
    unsigned long* p = (unsigned long*)fn_8003101C(lbl_8054DD80, arg0, &out, 0, 0, -1);
    if (p != 0) return pt_LoadTrl(arg0->n4, p);
    return 0;
}

// ---- 0x80195700 ----
void EVE::SetSpecific(EVE_tt_ListTracks* lt) {
    if (lt->flags8 & 0x20) return;
    lt->flags8 |= 0x20;
    memset(&lt->p28, 0, 4);
}

// ---- 0x8019572C ----
void EVE::AfterLoadingTrl(EVE_tt_ListTracks* lt) {
    if (lt->flags8 & 1) return;
    lt->flags8 |= 1;
    for (unsigned long i = 0; i < lt->count4; i++) {
        EVE_tt_Track* tr = (EVE_tt_Track*)((char*)lt->tracks + i * 0x20);
        switch (tr->kindC) {
        case 1:
            ScriptTrack_Resolve(lt, tr);
            break;
        case 12:
            ResolveEventTrl_camera(lt, tr);
            break;
        case 16:
            AnimSnapTrack_Resolve(lt, tr);
            break;
        case 17:
        case 19:
            fn_801920D4(lt, tr);
            break;
        case 20:
            SnapTrack_Resolve(lt, tr);
            break;
        case 21:
            DialogTrack_Resolve(lt, tr);
            break;
        case 22:
            fn_801B0A74(lt, tr);
            break;
        default:
            break;
        }
    }
    AfterLoadingSpecific(lt);
}

// ---- 0x80195810 ----
// NONMATCHING: 99.0% register allocation in the group loops
void EVE::AfterLoadingSpecific(EVE_tt_ListTracks* lt) {
    if (lt->flags8 & 2) {
        for (unsigned long i = 0; i < lt->sig10->count4; i++) {
            EVE_tt_SignalTrack* st = (EVE_tt_SignalTrack*)((char*)lt->sig10->items8 + i * 0x20);
            for (unsigned long j = 0; j < st->count12; j++) {
                ResolveTrigger__3SCRFP15SCR_tt_Trigger_UlPc((char*)st->items10 + j * 0xe8, 0, 0);
            }
            for (unsigned long k = 0; k < st->count14; k++) {
                ResolveStock__3SCRFP13ViD_tt_Stock_UlPc((char*)st->items18 + k * 0x98, 0, 0);
            }
        }
    }
    if ((lt->flags8 & 0x20) && !(lt->flags8 & 8) && !(lt->flags8 & 0x10)) {
        AfterLoadingSpecific_Cinematic(lt);
    }
}

// ---- 0x8019590C ----
void EVE::AfterLoadingSpecific_Cinematic(EVE_tt_ListTracks* lt) {
    if (lt->p28 != 0) {
        for (unsigned long i = 0; i < lt->p28->count; i++) {
            fn_80137B4C(lbl_8054DD84, lbl_8054DD80, (char*)lt->p28->items + i * 4, 0, 0);
        }
    }
}

// ---- 0x80195980 ----
unsigned long* EVE::pu32_LoadListSignalTracks(unsigned long* cur, EVE_tt_ListSignalTracks& l) {
    l.u0 = fn_8002CC1C(&cur, 2, 0);
    unsigned long n = fn_8002CCDC(&cur, 2, 0, 0);
    l.count4 = n;
    if (n != 0) {
        l.items8 = (EVE_tt_SignalTrack*)EVE_Alloc(n << 5);
        for (unsigned long i = 0; i < l.count4; i++) {
            cur = pu32_LoadSignalTrack(cur, *(EVE_tt_SignalTrack*)((char*)l.items8 + i * 0x20));
        }
    } else {
        l.items8 = 0;
    }
    return cur;
}

// ---- 0x80195A4C ----
// NONMATCHING: 98.4% register allocation in the compaction loop
unsigned long* EVE::pu32_LoadSignalTrack(unsigned long* cur, EVE_tt_SignalTrack& t) {
    unsigned long mode;
    unsigned long kept = 0;
    t.u0 = fn_8002CCDC(&cur, 2, 0, 0);
    mode = fn_8002CCDC(&cur, 2, 0, 0);
    if (mode >= 1000) {
        t.count4 = fn_8002CCDC(&cur, 2, 0, 0);
    } else {
        t.count4 = mode;
    }
    if (t.count4 != 0) {
        t.items8 = (EVE_tt_Signal*)EVE_Alloc(t.count4 << 3);
        for (unsigned long i = 0; i < t.count4; i++) {
            cur = fn_80195DE8(cur, (EVE_tt_Signal*)((char*)t.items8 + i * 8), mode);
        }
        if (mode < 1000) {
            // Compaction: flagged entries are counted, the first `kept` entries are copied to a new block.
            // The asm reads offsets +0x8, +0xA and +0xE, past the 8-byte element: raw accessors.
            unsigned long off = 0;
            for (unsigned long i = 0; i < t.count4; i++, off += 8) {
                char* p = (char*)t.items8 + off;
                if (U16AT(p, 6) != 0xFFFF) {
                    if (U16AT(p, 6) & 1) {
                        U16AT(p, 4) = 1;
                        unsigned long v6 = U16AT((char*)t.items8 + off, 6) & ~1UL;
                        U16AT((char*)t.items8 + off, 6) = (unsigned short)v6;
                    } else if (i == t.count4 - 1) {
                        U16AT(p, 4) = 1;
                    } else if (U16AT(p, 0) == U16AT(p, 8) && (U16AT(p, 0xE) & 1)) {
                        U16AT(p, 4) = (unsigned short)(U16AT(p, 0xA) - U16AT(p, 2) + 1);
                        U16AT((char*)t.items8 + off, 0xE) = 0xFFFF;
                    } else {
                        U16AT(p, 4) = (unsigned short)(U16AT(p, 0xA) - U16AT(p, 2));
                    }
                    kept++;
                }
            }
            EVE_tt_Signal* old = t.items8;
            EVE_tt_Signal* fresh = (EVE_tt_Signal*)EVE_Alloc(kept << 3);
            memcpy(fresh, old, kept << 3);
            t.items8 = fresh;
            t.count4 = kept;
            EVE_Free(old);
        }
    } else {
        t.items8 = 0;
    }
    if (mode >= 1000) {
        t.count14 = fn_8002CCDC(&cur, 2, 0, 0);
        if (t.count14 != 0) {
            t.items18 = (EVE_tt_Callback*)EVE_Alloc(t.count14 * 0x98);
            for (unsigned long k = 0; k < t.count14; k++) {
                cur = pu32_LoadCallback(cur, *(EVE_tt_Callback*)((char*)t.items18 + k * 0x98), mode);
            }
        } else {
            t.items18 = 0;
        }
        t.count12 = fn_8002CCDC(&cur, 2, 0, 0);
        if (t.count12 != 0) {
            t.items10 = (EVE_tt_Trigger*)EVE_Alloc(t.count12 * 0xe8);
            for (unsigned long j = 0; j < t.count12; j++) {
                cur = pu32_LoadTrigger(cur, *(EVE_tt_Trigger*)((char*)t.items10 + j * 0xe8), mode);
            }
        } else {
            t.items10 = 0;
        }
        t.u1c = fn_8002CCDC(&cur, 2, 0, 0);
    } else {
        t.count14 = 0;
        t.items18 = 0;
        t.count12 = 0;
        t.items10 = 0;
        t.u1c = 0;
    }
    fn_8002D720(0, &cur, 0x18, 3, 0);
    return cur;
}

// ---- 0x80195DE8 ----
// One signal (8 bytes): the first u16 read goes to +2, the second to +0; mode >= 1000 reads +4 and +6 as u16,
// otherwise +4 = 1 and +6 = low half of a u32 read.
extern "C" unsigned long* fn_80195DE8(unsigned long* cur, EVE_tt_Signal* s, unsigned long mode) {
    U16AT(s, 2) = fn_8002CC1C(&cur, 2, 0);
    U16AT(s, 0) = fn_8002CC1C(&cur, 2, 0);
    if (mode >= 1000) {
        U16AT(s, 4) = fn_8002CC1C(&cur, 2, 0);
        U16AT(s, 6) = fn_8002CC1C(&cur, 2, 0);
    } else {
        unsigned long v = fn_8002CCDC(&cur, 2, 0, 0);
        U16AT(s, 4) = 1;
        U16AT(s, 6) = (unsigned short)v;
    }
    return cur;
}

// ---- 0x80195E9C ----
unsigned long* EVE::pu32_LoadTrigger(unsigned long* cur, EVE_tt_Trigger& t, unsigned long mode) {
    t.ue0 = fn_8002CC1C(&cur, 2, 0);
    cur = (unsigned long*)LoadTrigger__3SCRFP15SCR_tt_Trigger_Pv(&t, cur);
    t.ue2 = fn_8002CC1C(&cur, 2, 0);
    t.ue4 = fn_8002CC1C(&cur, 2, 0);
    if (mode < 0x3ea) {
        if (t.ue2 == 1) {
            t.ue4 = 0x702;
        } else {
            t.ue4 = 0xF00;
        }
    }
    t.ue4 = (unsigned short)(t.ue4 & ~0x0C);
    return cur;
}

// ---- 0x80195F54 ----
unsigned long* EVE::pu32_LoadCallback(unsigned long* cur, EVE_tt_Callback& c, unsigned long mode) {
    c.u90 = fn_8002CC1C(&cur, 2, 0);
    c.u8c = fn_8002CCDC(&cur, 2, 0, 0);
    cur = (unsigned long*)LoadStock__3ViDFP13ViD_tt_Stock_Pv(&c, cur);
    c.u92 = fn_8002CC1C(&cur, 2, 0);
    c.u94 = fn_8002CC1C(&cur, 2, 0);
    if (mode < 0x3ea) {
        if (c.u92 == 1) {
            c.u94 = 0x702;
        } else {
            c.u94 = 0xF00;
        }
    }
    c.u94 = (unsigned short)(c.u94 & ~0x0C);
    return cur;
}

// ---- 0x80196024 ----
void EVE::InitListSignalTracks(EVE_tt_ListSignalTracks& l) {
    l.u0 = 0;
    l.count4 = 0;
    l.items8 = 0;
}

// ---- 0x80196038 ----
void EVE::DestroyListSignalTracks(EVE_tt_ListSignalTracks& l) {
    for (unsigned long i = 0; i < l.count4; i++) {
        DestroySignalTrack(*(EVE_tt_SignalTrack*)((char*)l.items8 + i * 0x20));
    }
    if (l.count4 != 0) {
        EVE_Free(l.items8);
    }
    InitListSignalTracks(l);
}

// ---- 0x801960AC ----
void EVE::RemoveListSignalTracks(EVE_tt_ListTracks* lt) {
    if (lt->flags8 & 2) {
        lt->flags8 &= ~2;
        DestroyListSignalTracks(*lt->sig10);
        EVE_Free(lt->sig10);
        lt->sig10 = 0;
    }
}

// ---- 0x8019610C ----
void EVE::InitSignalTrack(EVE_tt_SignalTrack& t) {
    t.u0 = 0;
    t.count4 = 0;
    t.items8 = 0;
    t.count12 = 0;
    t.items10 = 0;
    t.count14 = 0;
    t.items18 = 0;
    t.u1c = 0;
}

// ---- 0x80196134 ----
void EVE::DestroySignalTrack(EVE_tt_SignalTrack& t) {
    if (t.count4 != 0) {
        EVE_Free(t.items8);
    }
    if (t.count12 != 0) {
        EVE_Free(t.items10);
    }
    if (t.count14 != 0) {
        EVE_Free(t.items18);
    }
    InitSignalTrack(t);
}

// ---- 0x801961B8 ----
// NONMATCHING: 96.0% loop register allocation
EVE_tt_SignalTrack* EVE::pt_FindSignalTrack(const EVE_tt_ListSignalTracks& l, unsigned long key) {
    unsigned long i;
    unsigned long off = 0;
    EVE_tt_SignalTrack* r = 0;
    i = 0;
    while (i < l.count4 && key != *(unsigned long*)((char*)l.items8 + off)) {
        i++;
        off += 0x20;
    }
    if (i < l.count4) {
        r = (EVE_tt_SignalTrack*)((char*)l.items8 + (i << 5));
    }
    return r;
}

// ---- 0x8019620C ----
// NONMATCHING: 95.7% register allocation in the search loop
unsigned long EVE::u32_FindSignal(const EVE_tt_SignalTrack& t, unsigned short key, unsigned long idx) {
    unsigned long n = t.count4;
    if (idx >= n) return -1;
    unsigned short k = key;
    unsigned long off = idx << 3;
    do {
        idx++;
        off += 8;
        if (idx >= n) break;
    } while (k != *(unsigned short*)((char*)t.items8 + off));
    if (idx == n) return -1;
    return idx;
}

// ---- 0x80196260 ----
// NONMATCHING: 87.8% init store order and register allocation (frame size matches)
long EVE::b_GetSignalsAroundFrame(const EVE_tt_SignalTrack& t, unsigned short frame, EVE_tt_SignalInterval& iv) {
    unsigned short prevStart = 0;
    unsigned short nextBest = 0xFFFF;
    iv.prev.u2 = 0;
    iv.prev.u0 = 0xFFFF;
    iv.next.u0 = 0xFFFF;
    iv.next.u2 = 0;
    iv.next.u4 = 1;
    iv.prev.u4 = 1;
    if (t.count4 == 0) return 0;
    unsigned long i = 0;
    unsigned long off = 0;
    for (; i < t.count4; i++, off += 8) {
        EVE_tt_Signal* s = (EVE_tt_Signal*)((char*)t.items8 + off);
        unsigned short start = s->u2;
        unsigned short end = (unsigned short)(start + s->u4 - 1);
        if (end < frame) continue;
        if (start <= frame) {
            if (start >= prevStart) {
                prevStart = start;
                iv.prev = *s;
            }
            if (end <= nextBest) {
                nextBest = end;
                iv.next = *(EVE_tt_Signal*)((char*)t.items8 + off);
                iv.next.u2 = end;
                iv.next.u4 = 1;
            }
        } else {
            if (start <= nextBest) {
                nextBest = start;
                iv.next = *s;
                iv.next.u2 = start;
                iv.next.u4 = 1;
            }
        }
    }
    return 1;
}

// ---- 0x80196380 ----
EVE_tt_Signal& EVE_tt_Signal::operator=(const EVE_tt_Signal& o) {
    u0 = o.u0;
    u2 = o.u2;
    u4 = o.u4;
    u6 = o.u6;
    return *this;
}

// ---- 0x801963A4 ----
// NONMATCHING: 97.2% register allocation
long EVE::b_GetSignalAtFrame(const EVE_tt_SignalTrack& t, unsigned short frame, EVE_tt_Signal*& out) {
    unsigned long n = t.count4;
    if (n == 0) return 0;
    unsigned long off = 0;
    for (unsigned long i = 0; i < n; i++, off += 8) {
        EVE_tt_Signal* s = (EVE_tt_Signal*)((char*)t.items8 + off);
        unsigned long end = (unsigned long)s->u2 + s->u4 - 1;
        if (end < frame) continue;
        if (s->u2 > frame) continue;
        out = s;
        return 1;
    }
    return 0;
}

// ---- 0x80196410 ----
// NONMATCHING: 98.0% register allocation
long fn_80196410(EVE_tt_SignalTrack* track, unsigned short a, unsigned short b) {
    unsigned long n = track->count4;
    if (n == 0) return 0;
    unsigned long off = 0;
    for (unsigned long i = 0; i < n; i++, off += 8) {
        EVE_tt_Signal* s = (EVE_tt_Signal*)((char*)track->items8 + off);
        unsigned long end = (unsigned long)s->u2 + s->u4 - 1;
        if (end < a) continue;
        if (s->u2 > b) continue;
        return 1;
    }
    return 0;
}
