// EVE track destruction, signal lookup and script natives (packet D0525): 0x8019647C-0x801985FC (part of a larger TU).
// Layouts from the asm (raw offsets):
//   EVE_tt_Track (0x20): +0x0 items (stride per kind), +0x4 specific-data pointer (freed for kind 0x15), +0x8 u16 count,
//     +0xA u16 flags, +0xC u8 kind, +0x14 u32, +0x18 u32 flags (0x20000 / sign bit pick the item stride), +0x1C u16 (+0x1E u16).
//   EVE_tt_ListTracks: +0x0 tracks (stride 0x20), +0x4 u32 count, +0xC u8 kind.
//   EVE_tt_ListParams: +0x4 u32 flags, +0xC params (stride 0x1C), +0x1C object array.
//   EVE_tt_Specific (kind 0x15): +0xE4 pointer released through fn_8022A8A8 before the heap free.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                   // engine heap (free fn_800403C4)
extern char* lbl_8054DD84;                         // ViD singleton (universe)
extern char* lbl_8054DD80;
extern char* lbl_8054DDF0;                         // script-VM globals (pending request state at +0x2380C)
extern long lbl_8054DDD8;                          // engine flag word

extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8022A8A8(void* p);
extern "C" void fn_8018DAE0(void* tr, unsigned short idx);
extern "C" void fn_8018A50C(void* tr, unsigned short idx);
extern "C" void fn_801980EC(void* tr, unsigned long idx);
extern "C" void fn_801A7254(void* tr, unsigned short idx);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_80193E28(void* d, void* p, void* tr);
extern "C" double __fabs(double);
extern "C" void* fn_80076DE4(char* universe, char* pool, unsigned short type, unsigned long index);   // ViD::po_ModifierGetByType in R4
extern "C" void fn_80137B4C(char* a, char* b, char* c, long d, long e);
extern "C" long fn_8007E2C0();                     // VM pop long
extern "C" void fn_8007E434(long v);               // VM push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);    // VM push vector

struct MTH_tt_TrMatrix { MTH_tt_Matrix44 m; MTH_tt_Matrix44 rot; MTH_tt_Vector3 trans; unsigned long flags; };   // 0x90: +0x40 rotation, +0x80 translation

struct EVE_tt_Track {
    char* items;                                   // +0x00
    char* specific;                                // +0x04
    unsigned short count8;                         // +0x08
    unsigned short flagsA;                         // +0x0A
    unsigned char kindC;                           // +0x0C
    char pad0d[0x7];
    unsigned long u14;                             // +0x14
    unsigned long flags18;                         // +0x18 (bit 0x20000 / sign bit select the item stride)
    unsigned short u1c;                            // +0x1C
    unsigned short u1e;                            // +0x1E
};

struct EVE_tt_ListTracks {
    EVE_tt_Track* tracks;                          // +0x00 (stride 0x20)
    unsigned long count4;                          // +0x04
    char pad08[4];
    unsigned char kindC;                           // +0x0C
    char pad0d[0x2c - 0x0d];
};

struct EVE_tt_Specific { char pad0[0xe4]; void* p; };
struct EVE_tt_Param { float f0; unsigned short u4; unsigned short u6; char pad8[0x14]; };     // stride 0x1C
struct OBJ {
    MTH_tt_TrMatrix* pt_GetMatrixInit();
    void SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
};
struct EVE_tt_ObjArray { OBJ* po_GetObjById(unsigned long id); };
struct EVE_tt_ListParams { char pad0[4]; unsigned long u4; char pad8[4]; EVE_tt_Param* params; char pad10[0xc]; EVE_tt_ObjArray* objs1c; };
struct EVE_tt_Sig { unsigned short u0, u2, u4, u6; };   // signal: +0 key, +2 start, +4 length, +6 flags
struct EVE_tt_SigInterval { unsigned long pad0; EVE_tt_Sig prev; EVE_tt_Sig next; };   // prev +0x4, next +0xC
struct EVE_tt_SignalTrack { unsigned long u0; unsigned long count4; EVE_tt_Sig* items8; };

extern "C" unsigned long fn_8018A448(EVE_tt_Track* tr, void* item);
extern "C" unsigned long fn_80196D7C(EVE_tt_ListTracks* lt, unsigned long idx);
extern "C" unsigned short fn_801880C8(EVE_tt_Track* tr, unsigned short idx);
extern "C" void* fn_80196688(EVE_tt_Track* tr, unsigned short idx);
extern "C" float fn_80196B88(EVE_tt_ListTracks* lt, unsigned long idx);
extern "C" void fn_801975C4(void* out, EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p,
                            unsigned short idx, unsigned long flagA, unsigned long flagB, float t);
extern "C" unsigned long fn_80197474(char* self, unsigned long idx);
extern "C" char* fn_8018A2FC(EVE_tt_Track* tr, unsigned long idx, unsigned long* a, unsigned short* b);
extern "C" unsigned long fn_8002CCDC(char** cur, unsigned long n, unsigned long a, unsigned long b);
extern "C" unsigned short fn_8002CC1C(char** cur, unsigned long n, unsigned long a);
extern "C" char* fn_802CC540(unsigned long z);
extern "C" void* fn_800400DC(char* heap, unsigned long size, unsigned long val);
extern "C" void fn_8002D1D0(void* dst, char** cur, unsigned long n, unsigned long a);
struct EVE_tt_Item { char pad0[4]; unsigned long u4; unsigned short u8; unsigned short uA; unsigned long uC; void* p10; };

void MTH_TrMatrixInvert(MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*);
void MTH_TrMatrixMul(MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*);
struct MTH_tt_Quaternion { float q[4]; };
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44*);
void MTH_Matrix44ToQuaternion(MTH_tt_Quaternion*, const MTH_tt_Matrix44*);
void MTH_QuaternionBlend(MTH_tt_Matrix44*, const MTH_tt_Quaternion*, const MTH_tt_Quaternion*, float);
void MTH_QuaternionToMatrix44(MTH_tt_Matrix44*, const MTH_tt_Quaternion*);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix*, const MTH_tt_Matrix44*);
void MTH_TrMatrixOrthonormalize(MTH_tt_TrMatrix*);
extern "C" unsigned short fn_80188144(void* tr, unsigned short idx);
extern "C" void fn_8003A818(void* dst, void* src);
extern "C" void fn_80085FBC(void* out, void* src);
extern "C" void fn_80085FF8(void* out, void* src);
extern "C" float fn_80085FD0(float a, float b, float t);
extern float lbl_8054F158;                         // FLT_MAX sentinel of the blend search
extern "C" MTH_tt_TrMatrix* fn_8006D108(void* obj, long a, long b);

class EVE {
public:
    static unsigned long u32_FindSignal(const EVE_tt_SignalTrack& t, unsigned short key, unsigned long idx);
    static void DestroyEventTrl(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx);
    static void DestroyTrackSpecific(EVE_tt_Track* tr);
    static void DestroyTrackTrl(EVE_tt_Track* tr, EVE_tt_ListTracks* lt);
    static void ScriptEvent_Destroy(EVE_tt_Track* tr, unsigned short idx);
    static void InterpEvent_Destroy(EVE_tt_Track* tr, unsigned short idx);
    static void CameraEvent_Destroy(EVE_tt_Track* tr, unsigned short idx);
    static void MorphingEvent_Destroy(EVE_tt_Track* tr, unsigned short idx);
    static void SoundEvent_Destroy(EVE_tt_Track* tr, unsigned short idx);
    static void ValueEvent_Destroy(EVE_tt_Track* tr, unsigned short idx);
    static void AnimationEvent_Destroy(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx);
    static void AFXEvent_Destroy(EVE_tt_Track* tr, unsigned short idx);
    static void SnapTrack_Resolve(EVE_tt_ListTracks* lt, EVE_tt_Track* tr);
    static char* SnapEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx, unsigned long* a, unsigned short* b);
    static void SnapEvent_BeforePlay(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_ListParams* lp, EVE_tt_Param* p);
};

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))

// Resolve the pending request packed in the state word, then dequeue it (statement block, inlined in every native).
#define EVE_RESOLVE_DEQUEUE() {         char* s_ = lbl_8054DDF0 + 0x20000;         unsigned long v_ = U32(s_, 0x380C);         if (v_ & 1) {             if (v_ & 0x10000) {                 U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(lbl_8054DD84, PTR(lbl_8054DD84, 0xc) + 0x18,                     (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));             } else {                 U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(lbl_8054DD84, PTR(s_, 0x3804) + 0x2c,                     (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));             }         }         U32(lbl_8054DDF0, 0x2380C) = U32(lbl_8054DDF0, 0x23810);     }

// ---- 0x8019647C ----
// NONMATCHING: 94.8% register allocation of the signal search locals and float tail (logic verified; the target re-reads kindC per division)
// Interpolated position inside the signal interval iv (time = f1); 0.0 when no signal matches.
extern "C" float fn_8019647C(EVE_tt_Track* tr, EVE_tt_SignalTrack* t, EVE_tt_SigInterval* iv, float time) {
    unsigned long i;
    unsigned long j = 0;
    long found = 0;
    unsigned short key = iv->prev.u0;
    i = EVE::u32_FindSignal(*t, key, 0);
    while (i < t->count4 && !found) {
        if (iv->prev.u2 == iv->next.u2) {
            j = i;
            found = 1;
        } else {
            if (i < t->count4 - 1) {
                j = i + 1;
                found = t->items8[j].u0 == iv->next.u0;
            } else if (iv->prev.u0 == iv->next.u0) {
                j = i;
                found = 1;
            }
        }
        if (!found) i = EVE::u32_FindSignal(*t, iv->prev.u0, i);
    }
    if (found) {
        if (t->items8[i].u2 != t->items8[j].u2) {
            float a = time - (float)iv->prev.u2 / (float)tr->kindC;
            float b = (float)(unsigned short)(iv->next.u2 - iv->prev.u2) / (float)tr->kindC;
            float c = (float)(unsigned short)(t->items8[j].u2 - t->items8[i].u2) / (float)tr->kindC;
            float d = a / b;
            float e = d * c;
            return e + (float)t->items8[i].u2 / (float)tr->kindC;
        }
        return (float)t->items8[i].u2 / (float)tr->kindC;
    }
    return 0.0f;
}

// ---- 0x80196688 ----
// Pointer to item idx of a track: stride depends on the track kind; kinds 2, 3, 4 switch on the flags word.
extern "C" void* fn_80196688(EVE_tt_Track* tr, unsigned short idx) {
    if (idx >= tr->count8) return 0;
    switch (tr->kindC) {
    case 15: return tr->items + idx * 0xc;
    case 16: return tr->items + idx * 0x10;
    case 1: return tr->items + idx * 8;
    case 2:
        if (tr->flags18 & 0x20000) {
            if (!(tr->flags18 & 0x80000000)) return tr->items + idx * 8;
            return tr->items + idx;
        }
        return tr->items + idx * 0x14;
    case 3:
        if (tr->flags18 & 0x20000) {
            if (!(tr->flags18 & 0x80000000)) return tr->items + idx * 8;
            return tr->items + idx;
        }
        return tr->items + idx * 0x18;
    case 4:
        if (tr->flags18 & 0x20000) {
            if (!(tr->flags18 & 0x80000000)) return tr->items + idx * 8;
            return tr->items + idx;
        }
        return tr->items + idx * 0x2c;
    case 12: return tr->items + idx * 0xc;
    case 5: return tr->items + idx * 0x40;
    case 10: return tr->items + idx * 0x10;
    case 11: return tr->items + idx * 0x8c;
    case 7: case 8: case 9: return tr->items + idx * 0x14;
    case 13: return tr->items + idx * 0x38;
    case 17: case 19: return tr->items + idx * 0x18;
    case 18: return tr->items + idx * 0xac;
    case 20: return tr->items + idx * 0x14;
    case 21: return tr->items + idx * 0x10;
    case 22: return tr->items + idx * 0xc;
    }
    return 0;
}

// ---- 0x80196884 ----
void EVE::DestroyEventTrl(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx) {
    switch (tr->kindC) {
    case 1: ScriptEvent_Destroy(tr, idx); break;
    case 2: InterpEvent_Destroy(tr, idx); break;
    case 3: InterpEvent_Destroy(tr, idx); break;
    case 4: InterpEvent_Destroy(tr, idx); break;
    case 12: CameraEvent_Destroy(tr, idx); break;
    case 5: MorphingEvent_Destroy(tr, idx); break;
    case 10: SoundEvent_Destroy(tr, idx); break;
    case 11: fn_8018DAE0(tr, idx); break;
    case 7: case 8: case 9: ValueEvent_Destroy(tr, idx); break;
    case 13: fn_8018A50C(tr, idx); break;
    case 17: case 19: AnimationEvent_Destroy(lt, tr, idx); break;
    case 20: fn_801980EC(tr, idx); break;
    case 21: fn_801A7254(tr, idx); break;
    case 22: AFXEvent_Destroy(tr, idx); break;
    }
}

// ---- 0x80196950 ----
void EVE::DestroyTrackSpecific(EVE_tt_Track* tr) {
    if (tr->specific && (int)tr->kindC == 0x15) {
        EVE_tt_Specific* s = (EVE_tt_Specific*)tr->specific;
        if (s->p) fn_8022A8A8(s->p);
        fn_800403C4(lbl_804A807C, tr->specific);
        tr->specific = 0;
    }
}

// ---- 0x801969B8 ----
void EVE::DestroyTrackTrl(EVE_tt_Track* tr, EVE_tt_ListTracks* lt) {
    DestroyTrackSpecific(tr);
    if (tr->items) {
        for (unsigned short i = 0; i < tr->count8; i++) DestroyEventTrl(lt, tr, i);
        fn_800403C4(lbl_804A807C, tr->items);
        if (tr->specific) {
            fn_800403C4(lbl_804A807C, tr->specific);
            tr->specific = 0;
        }
        tr->items = 0;
        tr->specific = 0;
        tr->count8 = 0;
    }
}

// ---- 0x80196A5C ----
// Item size of a track kind (the stride used by fn_80196688); flag kinds 2, 3, 4 test the flags word.
extern "C" unsigned long fn_80196A5C(EVE_tt_Track* tr) {
    switch (tr->kindC) {
    case 15: return 0xc;
    case 16: return 0x10;
    case 1: return 8;
    case 2:
        if (tr->flags18 & 0x80000000) return 1;
        if (!(tr->flags18 & 0x20000)) return 0x14;
        return 8;
    case 3:
        if (tr->flags18 & 0x80000000) return 1;
        if (!(tr->flags18 & 0x20000)) return 0x18;
        return 8;
    case 4:
        if (tr->flags18 & 0x80000000) return 1;
        if (!(tr->flags18 & 0x20000)) return 0x2c;
        return 8;
    case 12: return 0xc;
    case 5: return 0x40;
    case 10: return 0x10;
    case 11: return 0x8c;
    case 7: case 8: case 9: return 0x14;
    case 13: return 0x38;
    case 17: case 19: return 0x18;
    case 18: return 0xac;
    case 20: return 0x14;
    case 21: return 0x10;
    case 22: return 0xc;
    }
    return 0;
}

// ---- 0x80196B88 ----
// Float ratio of the last item of track idx: fn_8018A448(track, last item) / list kind byte; 0.0 when no such track.
extern "C" float fn_80196B88(EVE_tt_ListTracks* lt, unsigned long idx) {
    if (!lt) return 0.0f;
    if (lt->count4 == 0) return 0.0f;
    if (lt->kindC == 0 || idx >= lt->count4) return 0.0f;
    EVE_tt_Track* tr = lt->tracks + idx;
    if (tr->count8 == 0) return 0.0f;
    void* last = fn_80196688(tr, tr->count8 - 1);
    return (float)(unsigned short)fn_8018A448(tr, last) / (float)lt->kindC;
}

// ---- 0x80196C68 ----
// Current time of track idx: parameter f0 plus (last-item value / list kind byte); fn_80196D7C when no item.
extern "C" float fn_80196C68(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned long idx) {
    if (!lt || !lp) return 0.0f;
    if (lt->count4 == 0) return 0.0f;
    if (lt->kindC == 0 || idx >= lt->count4) return 0.0f;
    EVE_tt_Track* tr = lt->tracks + idx;
    EVE_tt_Param* p = lp->params + idx;
    if (tr->count8 == 0) return 0.0f;
    void* item = fn_80196688(tr, p->u4);
    unsigned long v;
    if (item) v = fn_8018A448(tr, item);
    else v = fn_80196D7C(lt, idx);
    return p->f0 + (float)(unsigned short)v / (float)lt->kindC;
}

// ---- 0x80196D7C ----
// Value of the last item of track idx (fn_8018A448 of the track and its last item); 0 when no such track.
extern "C" unsigned long fn_80196D7C(EVE_tt_ListTracks* lt, unsigned long idx) {
    if (!lt) return 0;
    if (lt->count4 == 0) return 0;
    if (lt->kindC == 0 || idx >= lt->count4) return 0;
    EVE_tt_Track* tr = lt->tracks + idx;
    if (tr->count8 == 0) return 0;
    void* last = fn_80196688(tr, tr->count8 - 1);
    return fn_8018A448(tr, last);
}

// ---- 0x80196E1C ----
// Frame index of track idx: fn_8018A448 value plus the rounded parameter time (f0 * kind), as an unsigned short.
extern "C" unsigned short fn_80196E1C(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned long idx) {
    if (!lt || !lp) return 0;
    if (lt->count4 == 0) return 0;
    if (lt->kindC == 0 || idx >= lt->count4) return 0;
    EVE_tt_Track* tr = lt->tracks + idx;
    EVE_tt_Param* p = lp->params + idx;
    unsigned long v = fn_8018A448(tr, fn_80196688(tr, p->u4));
    float x = p->f0;
    unsigned char kind = lt->kindC;
    long t;
    if (x > 0.0f) t = (long)(x * (float)kind + 0.5f - 0.0001f);
    else t = (long)(0.0001f + (x * (float)kind - 0.5f));
    return (unsigned short)(v + t);
}

// ---- 0x80196F4C ----
// NONMATCHING: 98.7% float register allocation only (eps/total/conversion constant swap f29/f30); logic and block layout verified
extern "C" void fn_80196F4C(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned long idx, long a, long b, float time) {
    EVE_tt_Track* tr = lt->tracks + idx;
    EVE_tt_Param* p = lp->params + idx;
    float eps;
    float acc;
    float total = fn_80196B88(lt, idx);
    while (time < 0.0f) time = total + time;
    if (tr->flagsA & 0x200) {
        while (time > total) time -= total;
    } else if (time > total) {
        time = total;
    }
    if (time < total && (tr->flagsA & 0x100)) p->u6 |= 1;
    unsigned short last = p->u4;
    while (last != 0 && fn_801880C8(tr, last - 1) == 0) last--;
    p->u4 = 0;
    p->f0 = acc = 0.0f;
    if (tr->count8 != 1 && total != 0.0f) {
        eps = 0.001f;
        for (;;) {
            float w = (float)fn_801880C8(tr, p->u4) / (float)lt->kindC;
            if (acc + w > eps + time) {
                p->f0 = time - acc;
                break;
            }
            if (__fabs(acc + w - time) < eps) {
                if (lbl_8054DDD8 == 0 && (time != 0.0f || a != 0) && p->u4 < tr->count8 - 2) {
                    if (a != 0 || acc + w > 0.001f + time) {
                        do {
                            p->u4++;
                            if (fn_801880C8(tr, p->u4) != 0) break;
                        } while (p->u4 < tr->count8 - 2);
                    } else {
                        p->u4++;
                    }
                    p->f0 = 0.0f;
                } else {
                    p->f0 = w;
                }
                break;
            } else {
                acc += w;
                p->u4++;
            }
        }
        if (last != p->u4) p->u6 = p->u6 & ~4;
        if (tr->kindC == 0xf) {
            if (p->f0 > 0.0000001f) p->u6 |= 4;
            else p->u6 = p->u6 & ~4;
        }
        if (b) {
            float Q = (float)(1.0 / (double)lt->kindC);
            int n = (int)(Q / 2.0f + p->f0 / Q);
            p->f0 = Q * (float)n;
        }
    }
}

// ---- 0x801972C4 ----
// Resets parameter record idx: u4 = last item index (count - 2), f0 = 0.
extern "C" void fn_801972C4(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned long idx) {
    EVE_tt_Track* tr = lt->tracks + idx;
    EVE_tt_Param* p = lp->params + idx;
    p->u4 = (unsigned short)(tr->count8 - 2);
    p->f0 = 0.0f;
}

// ---- 0x801972F8 ----
// NONMATCHING: 97.7% the flag store reuses a zero register (ori r0,r3,1) in the target
// Initialises parameter record p for track tr: f0 = 0, u6 = 1 when the track flags 0x100 are set (fn_80193E28 when u6 bit 8).
extern "C" void fn_801972F8(void* d, EVE_tt_Track* tr, EVE_tt_Param* p) {
    unsigned short u6 = p->u6;
    p->f0 = 0.0f;
    p->u4 = 0;
    if (u6 & 8) fn_80193E28(d, p, tr);
    p->u6 = 0;
    if (tr->flagsA & 0x100) p->u6 = 1;
}

// ---- 0x80197378 ----
// NONMATCHING: 96% register allocation of the search loop (logic verified)
// Index of the first item of track tr whose value is >= key (0xFFFF when none); *out receives the distance
// (key - value of the previous item) or 0 on an exact hit, and 0xFFFF when *out is given and nothing matched.
extern "C" unsigned long fn_80197378(EVE_tt_Track* tr, unsigned long key, unsigned short* out) {
    if (out) *out = 0xFFFF;
    unsigned long i = 0;
    unsigned short k = (unsigned short)key;
    for (; (unsigned short)i < tr->count8; i++) {
        unsigned long v = (unsigned short)fn_8018A448(tr, fn_80196688(tr, (unsigned short)i));
        if (v == k) {
            if (out) *out = 0;
            return i;
        }
        if (v > k) {
            if ((unsigned short)i == 0) return 0xFFFF;
            unsigned long j = (unsigned short)i - 1;
            unsigned long v2 = fn_8018A448(tr, fn_80196688(tr, (unsigned short)j));
            if (out) *out = (unsigned short)(key - v2);
            return (unsigned short)j;
        }
    }
    return 0xFFFF;
}

// ---- 0x80197474 ----
// Pool entry idx of the object at self+0x2C (count u16 at +0x4C, table at +0x50); self itself for idx 0xFFFF.
extern "C" unsigned long fn_80197474(char* self, unsigned long idx) {
    unsigned long r = (unsigned long)self;
    if ((unsigned short)idx != 0xffff) {
        char* p = (char*)fn_80076DE4(lbl_8054DD84, self + 0x2c, 6, 0);
        if (p) {
            if ((unsigned short)idx >= *(unsigned short*)(p + 0x4c)) r = 0;
            else r = ((unsigned long*)*(char**)(p + 0x50))[(unsigned short)idx];
        } else {
            r = 0;
        }
    }
    return r;
}

// ---- 0x801974F8 ----
// Output matrix out = (parent * inverse(obj)) * src when the object has a parent (obj+0x84 -> first word); else copy.
extern "C" void fn_801974F8(MTH_tt_TrMatrix* out, char* obj, MTH_tt_TrMatrix* src) {
    char* q = *(char**)(obj + 0x84);
    if (!(q ? *(char**)q : 0)) {
        if (out != src) memcpy(out, src, 0x90);
        return;
    }
    MTH_tt_TrMatrix inv;
    MTH_tt_TrMatrix t8;
    MTH_TrMatrixInvert(&inv, fn_8006D108(obj, 1, 1));
    char* q2 = *(char**)(obj + 0x84);
    MTH_TrMatrixMul(&t8, fn_8006D108(q2 ? *(char**)q2 : 0, 1, 1), &inv);
    MTH_TrMatrixMul(out, &t8, src);
}

// ---- 0x801975C4 ----
// NONMATCHING: 98.6% register allocation only (idx gets r16 instead of r30, shifting the saved GPRs; lerp asm temps f0-f5 permuted); every instruction otherwise identical, logic verified block by block
// Track/event transform blend: builds the TrMatrix of item idx into out. Simple path (flagA == 0) takes the
// object or pool matrix; blend path (flagA != 0) looks for the keys carrying each channel flag (4 translation,
// 8 rotation, 0x10 scale) from idx on and after idx, recurses for their transforms (flagA = 0, t = 0), and
// interpolates translation (lerp), rotation (quaternion blend) and the 3x3 scale part (fn_80085FD0 per element).
#define EVE_C_NOKEY 3.402822e38f                   // "no key found" sentinel (0x7F7FFFF8)
#define EVE_TR_COPY(d, s) { void* s_ = (void*)(s); void* d_ = (void*)(d); if (d_ != s_) memcpy(d_, s_, 0x90); }
#define EVE_M_VecCopy(d, s) { register MTH_tt_Vector3* d_ = (d); register const MTH_tt_Vector3* s_ = (s); \
    register float z_, xy_; \
    asm { psq_l xy_, 0(s_), 0, 0; psq_l z_, 8(s_), 1, 0; psq_st xy_, 0(d_), 0, 0; psq_st z_, 8(d_), 1, 0 } }
#define EVE_M_VecScale(d, s, k) { register MTH_tt_Vector3* d_ = (d); register const MTH_tt_Vector3* s_ = (s); \
    register float k_ = (k); register float xy_, z_; \
    asm { psq_l z_, 8(s_), 1, 0; psq_l xy_, 0(s_), 0, 0; ps_muls0 z_, z_, k_; ps_muls0 xy_, xy_, k_; \
          psq_st z_, 8(d_), 1, 0; psq_st xy_, 0(d_), 0, 0 } }
#define EVE_M_VecAddScale(d, s, k) { register MTH_tt_Vector3* d_ = (d); register const MTH_tt_Vector3* s_ = (s); \
    register float k_ = (k); register float sxy_, sz_, dxy_, dz_; \
    asm { psq_l dxy_, 0(d_), 0, 0; psq_l sxy_, 0(s_), 0, 0; lfs sz_, 8(s_); lfs dz_, 8(d_); \
          ps_madds0 dxy_, sxy_, k_, dxy_; fmadds dz_, sz_, k_, dz_; psq_st dxy_, 0(d_), 0, 0; stfs dz_, 8(d_) } }
extern "C" void fn_801975C4(void* out, EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, EVE_tt_Track* tr, EVE_tt_Param* p,
                            unsigned short idx, unsigned long flagA, unsigned long flagB, float t) {
    MTH_tt_TrMatrix m;                             // 0x330
    MTH_tt_TrMatrix src;                           // 0x2a0
    MTH_tt_TrMatrix loc;                           // 0x210
    MTH_tt_Matrix44 scl0;                          // 0x1d0
    MTH_tt_Matrix44 scl1;                          // 0x190
    MTH_tt_Matrix44 rotBlend;                      // 0x150
    MTH_tt_Matrix44 rotKey;                        // 0x110
    MTH_tt_Matrix44 sclBlend;                      // 0xd0
    MTH_tt_Matrix44 scl90;                         // 0x90
    MTH_tt_Matrix44 scl50;                         // 0x50
    MTH_tt_Vector3 pos0;                           // 0x44
    MTH_tt_Vector3 pos1;                           // 0x38
    MTH_tt_Quaternion q0;                          // 0x28
    MTH_tt_Quaternion q1;                          // 0x18
    MTH_tt_Vector3 pos;                            // 0x08
    EVE_tt_Item* item = (EVE_tt_Item*)fn_80196688(tr, idx);
    OBJ* objA = lp->objs1c->po_GetObjById(tr->u1e);
    unsigned long x = fn_80197474((char*)item->u4, item->u8);
    unsigned long y = fn_80197474((char*)objA, item->uA);
    if (x == 0 || y == 0) return;
    if (flagA != 0) {
        unsigned char kind = lt->kindC;
        float tk = (float)fn_80188144(tr, idx) / (float)kind;
        float tcur = tk + p->f0;
        MTH_Matrix44SetIdentity(&scl0);
        MTH_Matrix44SetIdentity(&scl1);
        float posT0 = EVE_C_NOKEY, posT1 = EVE_C_NOKEY, rotT0 = EVE_C_NOKEY, rotT1 = EVE_C_NOKEY;
        float sclT0 = EVE_C_NOKEY, sclT1 = EVE_C_NOKEY;
        EVE_tt_Item* posKey = 0;
        EVE_tt_Item* rotKey0 = 0;
        EVE_tt_Item* sclKey = 0;
        long i;
        // keys from idx on (note: the counter goes UP while i >= 0, as in the original)
        for (i = (unsigned short)idx; i >= 0 && (posT0 == EVE_C_NOKEY || rotT0 == EVE_C_NOKEY || sclT0 == EVE_C_NOKEY); i++) {
            long done = 0;
            EVE_tt_Item* it = (EVE_tt_Item*)fn_80196688(tr, i);
            if (posT0 == EVE_C_NOKEY && (it->uC & 4)) {
                unsigned char k = lt->kindC;
                posT0 = (float)fn_80188144(tr, i) / (float)k;
                posKey = it;
                fn_801975C4(&m, lt, lp, tr, p, (unsigned short)i, 0, flagB, 0.0f);
                done = 1;
                EVE_M_VecCopy(&pos0, &m.trans);
            }
            if (rotT0 == EVE_C_NOKEY && (it->uC & 8)) {
                unsigned char k = lt->kindC;
                rotT0 = (float)fn_80188144(tr, i) / (float)k;
                rotKey0 = it;
                if (!done) {
                    fn_801975C4(&m, lt, lp, tr, p, (unsigned short)i, 0, flagB, 0.0f);
                    done = 1;
                }
                MTH_Matrix44ToQuaternion(&q0, &m.rot);
            }
            if (sclT0 == EVE_C_NOKEY && (it->uC & 0x10)) {
                unsigned char k = lt->kindC;
                sclT0 = (float)fn_80188144(tr, i) / (float)k;
                sclKey = it;
                if (!done) {
                    fn_801975C4(&m, lt, lp, tr, p, (unsigned short)i, 0, flagB, 0.0f);
                }
                fn_8003A818(&scl0, &m);
            }
        }
        // keys after idx (the loop test checks rotT0, not rotT1, as in the original)
        for (i = (unsigned short)idx + 1; i < tr->count8 - 1 && (posT1 == EVE_C_NOKEY || rotT0 == EVE_C_NOKEY || sclT1 == EVE_C_NOKEY); i++) {
            long done = 0;
            EVE_tt_Item* it = (EVE_tt_Item*)fn_80196688(tr, i);
            if (posT1 == EVE_C_NOKEY && (it->uC & 4)) {
                unsigned char k = lt->kindC;
                posT1 = (float)fn_80188144(tr, i) / (float)k;
                if (posT1 != posT0) {
                    fn_801975C4(&m, lt, lp, tr, p, (unsigned short)i, 0, flagB, 0.0f);
                    done = 1;
                }
                EVE_M_VecCopy(&pos1, &m.trans);
            }
            if (rotT1 == EVE_C_NOKEY && (it->uC & 8)) {
                unsigned char k = lt->kindC;
                rotT1 = (float)fn_80188144(tr, i) / (float)k;
                if (!done && rotT1 != rotT0) {
                    fn_801975C4(&m, lt, lp, tr, p, (unsigned short)i, 0, flagB, 0.0f);
                    done = 1;
                }
                MTH_Matrix44ToQuaternion(&q1, &m.rot);
            }
            if (sclT1 == EVE_C_NOKEY && (it->uC & 0x10)) {
                unsigned char k = lt->kindC;
                sclT1 = (float)fn_80188144(tr, i) / (float)k;
                if (!done && sclT1 != sclT0) {
                    fn_801975C4(&m, lt, lp, tr, p, (unsigned short)i, 0, flagB, 0.0f);
                }
                fn_8003A818(&scl1, &m);
            }
        }
        EVE_TR_COPY(&m, fn_8006D108(objA, 1, 1));
        if (posT0 != EVE_C_NOKEY) {
            if ((posKey->uC & 0x40) && flagB == 0) posT0 = tcur - t;
            if (posT1 != EVE_C_NOKEY && posT1 != posT0) {
                float r;
                if ((posKey->uC & 0x40) && flagB == 0) r = t / (posT1 - posT0);
                else r = (tcur - posT0) / (posT1 - posT0);
                EVE_M_VecScale(&pos, &pos0, 1.0f - r);
                EVE_M_VecAddScale(&pos, &pos1, r);
                fn_80085FBC(&m, &pos);
            } else {
                fn_80085FBC(&m, &pos0);
            }
        }
        if (rotT0 != EVE_C_NOKEY) {
            if ((rotKey0->uC & 0x40) && flagB == 0) rotT0 = tcur - t;
            if (rotT1 != EVE_C_NOKEY && rotT1 != rotT0) {
                float r;
                if ((rotKey0->uC & 0x40) && flagB == 0) r = t / (rotT1 - rotT0);
                else r = (tcur - rotT0) / (rotT1 - rotT0);
                MTH_QuaternionBlend(&rotBlend, &q0, &q1, r);
                MTH_TrMatrixSetRotation(&m, &rotBlend);
            } else {
                MTH_QuaternionToMatrix44(&rotKey, &q0);
                MTH_TrMatrixSetRotation(&m, &rotKey);
            }
        }
        if (sclT0 != EVE_C_NOKEY) {
            if ((sclKey->uC & 0x40) && flagB == 0) sclT0 = tcur - t;
            if (sclT1 != EVE_C_NOKEY && sclT1 != sclT0) {
                float r;
                if ((sclKey->uC & 0x40) && flagB == 0) r = t / (sclT1 - sclT0);
                else r = (tcur - sclT0) / (sclT1 - sclT0);
                sclBlend.m[0][0] = fn_80085FD0(scl0.m[0][0], scl1.m[0][0], r);
                sclBlend.m[0][1] = fn_80085FD0(scl0.m[0][1], scl1.m[0][1], r);
                sclBlend.m[0][2] = fn_80085FD0(scl0.m[0][2], scl1.m[0][2], r);
                sclBlend.m[1][0] = fn_80085FD0(scl0.m[1][0], scl1.m[1][0], r);
                sclBlend.m[1][1] = fn_80085FD0(scl0.m[1][1], scl1.m[1][1], r);
                sclBlend.m[1][2] = fn_80085FD0(scl0.m[1][2], scl1.m[1][2], r);
                sclBlend.m[2][0] = fn_80085FD0(scl0.m[2][0], scl1.m[2][0], r);
                sclBlend.m[2][1] = fn_80085FD0(scl0.m[2][1], scl1.m[2][1], r);
                sclBlend.m[2][2] = fn_80085FD0(scl0.m[2][2], scl1.m[2][2], r);
                fn_80085FF8(&m, &sclBlend);
            } else {
                fn_80085FF8(&m, &scl0);
            }
        }
    } else if (item->uC & 0x40) {
        if (item->uC & 2) {
            EVE_TR_COPY(&m, fn_8006D108((void*)y, 1, 1));
        } else {
            EVE_TR_COPY(&m, fn_8006D108(objA, 1, 1));
        }
    } else {
        if (item->uC & 1) {
            MTH_TrMatrixMul(&src, (MTH_tt_TrMatrix*)item->p10, fn_8006D108((void*)x, 1, 1));
        } else {
            EVE_TR_COPY(&src, fn_8006D108((void*)x, 1, 1));
        }
        if ((item->uC & 2) || item->uA == 0xffff) {
            EVE_TR_COPY(&m, fn_8006D108((void*)y, 1, 1));
            if (item->uC & 4) fn_80085FBC(&m, &src.trans);
            if (item->uC & 8) MTH_TrMatrixSetRotation(&m, &src.rot);
            if (item->uC & 0x10) {
                fn_8003A818(&scl90, &src);
                fn_80085FF8(&m, &scl90);
            }
        } else {
            fn_801974F8(&loc, (char*)y, &src);
            MTH_TrMatrixOrthonormalize(&loc);
            EVE_TR_COPY(&m, fn_8006D108(objA, 1, 1));
            if (item->uC & 4) fn_80085FBC(&m, &loc.trans);
            if (item->uC & 8) MTH_TrMatrixSetRotation(&m, &loc.rot);
            if (item->uC & 0x10) {
                fn_8003A818(&scl50, &loc);
                fn_80085FF8(&m, &scl50);
            }
        }
    }
    EVE_TR_COPY(out, &m);
}

// ---- 0x801980EC ----
// Frees the item's side buffer (item+0x10) when its flags word (+0xC) has bit 0 set.
extern "C" void fn_801980EC(void* tr, unsigned long idx) {
    char* item = (char*)fn_80196688((EVE_tt_Track*)tr, (unsigned short)idx);
    if (*(unsigned long*)(item + 0xc) & 1) fn_800403C4(lbl_804A807C, *(void**)(item + 0x10));
}

extern "C" char* fn_8018A2FC(EVE_tt_Track* tr, unsigned long idx, unsigned long* a, unsigned short* b);
extern "C" unsigned long fn_8002CCDC(char** cur, unsigned long n, unsigned long a, unsigned long b);
extern "C" unsigned short fn_8002CC1C(char** cur, unsigned long n, unsigned long a);
extern "C" char* fn_802CC540(unsigned long z);
extern "C" void* fn_800400DC(char* heap, unsigned long size, unsigned long val);
extern "C" void fn_8002D1D0(void* dst, char** cur, unsigned long n, unsigned long a);

// ---- 0x80198130 ----
// NONMATCHING: 95.8% the target spills the a argument to the cursor slot and reuses a register for the heap index
// Loads the item idx of the track (u32 +4, u16 +8, u16 +A, u32 +C) from the stream, and its side buffer when +C bit 0 is set.
char* EVE::SnapEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx, unsigned long* a, unsigned short* b) {
    char* cur = fn_8018A2FC(tr, idx, a, b);
    EVE_tt_Item* item = (EVE_tt_Item*)fn_80196688(tr, idx);
    item->u4 = fn_8002CCDC(&cur, 2, 0, 0);
    item->u8 = fn_8002CC1C(&cur, 2, 0);
    item->uA = fn_8002CC1C(&cur, 2, 0);
    item->uC = fn_8002CCDC(&cur, 2, 0, 0);
    if (item->uC & 1) {
        char* t = fn_802CC540(0);
        unsigned long r0 = t ? *(unsigned long*)(t + *(unsigned long*)(lbl_804A807C + 0x388) * 4) : 0;
        item->p10 = fn_800400DC(lbl_804A807C, 0x90, *(unsigned long*)(lbl_804A807C + r0 * 0x2c + 0x3c));
        fn_8002D1D0(item->p10, &cur, 2, 0);
    } else {
        item->p10 = 0;
    }
    return cur;
}

// ---- 0x8019825C ----
// Calls fn_80137B4C for every item of the track (stride 0x14, the item's +4 field).
void EVE::SnapTrack_Resolve(EVE_tt_ListTracks* lt, EVE_tt_Track* tr) {
    char* item = tr->items;
    for (unsigned short i = 0; i < tr->count8; i++) {
        fn_80137B4C(lbl_8054DD84, lbl_8054DD80, item + 4, 0, 0);
        item += 0x14;
    }
}

// ---- 0x801982C0 ----
// NONMATCHING: 97.3% register allocation (logic verified; fn_801975C4 takes idx as unsigned short)
// Plays the event at idx: matrix of the object (or of the second pool entry when item+0xC bit 1 is set) from fn_801975C4.
extern "C" void fn_801982C0(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned long idx, EVE_tt_ListParams* lp, EVE_tt_Param* p, float time) {
    EVE_tt_Item* item = (EVE_tt_Item*)fn_80196688(tr, (unsigned short)idx);
    if (!lp->objs1c) return;
    OBJ* o = lp->objs1c->po_GetObjById(tr->u1e);
    if (!o) return;
    if (item->u4) {
        unsigned long x = fn_80197474((char*)item->u4, item->u8);
        OBJ* y = (OBJ*)fn_80197474((char*)o, item->uA);
        if (x) {
            if (y) {
                MTH_tt_TrMatrix m;
                float t = (float)__fsel(p->f0 - time, time, p->f0);
                fn_801975C4(&m, lt, lp, tr, p, (unsigned short)idx, item->uC & 0x20, lp->u4 & 4, t);
                if (item->uC & 2) y->SetMatrix(&m, 1, 1);
                else o->SetMatrix(&m, 1, 1);
            }
        }
    }
}

// ---- 0x80198404 ----
// Sets the matrix of the object with id tr->u1e (from the list's object array) to its own init matrix.
void EVE::SnapEvent_BeforePlay(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_ListParams* lp, EVE_tt_Param* p) {
    if (lp->objs1c) {
        OBJ* o = lp->objs1c->po_GetObjById(tr->u1e);
        if (o) o->SetMatrix(o->pt_GetMatrixInit(), 1, 1);
    }
}


// ---- 0x80198460 ----
extern "C" char* fn_80198460(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    fn_8007E434(0);
    return pc + 4;
}

// ---- 0x8019852C ----
extern "C" char* fn_8019852C(char* pc) {
    EVE_RESOLVE_DEQUEUE();
    fn_8007E2C0();
    MTH_tt_Vector3 v;
    fn_8007F080(&v);
    return pc + 4;
}
