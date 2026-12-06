// ACT (animation / signal) engine functions 0x80084158-0x80085FD0 (packet D0526).
// Layouts (raw offsets, from the asm):
//   ACT: +0x18 OBJ*, +0x20 record table (P->0 base, P->4 stride), +0x24 OBJ* table (stride +0x28),
//        +0x28 ViD-side object, +0x30 slot count and slot pointers, +0x48 u32 (set to 1 at the end of a slot update),
//        +0x90..+0x94 (fn_80085FBC copies into +0x80), +0x120 u8 flags, +0xE8 signal hash (TOOhash, 0x1C bytes).
//   EVE group list (fn_80084158 r4): +0x8 u32 flags (bit 2 enables), +0xC u8 divisor, +0x10 element vector
//        (+4 count, +8 data, 0x20 bytes per element).
//   element: +0 key, +4 signal count, +8 signal records (8 bytes: u16 start at +2, u16 len at +4),
//        +0xC trigger count, +0x10 trigger records (0xE8 bytes: SCR_tt_Trigger_ then u16 start +0xE0,
//        len +0xE2, flags +0xE4), +0x14 callback count, +0x18 callback records (0x98 bytes: u32 at +0x8C,
//        u16 start +0x90, len +0x92, flags +0x94).
//   slot: +0x0 EVE list, +0x4 EVE params, +0x40 owner ACT-like, +0x44 track, +0x4A u8, +0x4C float rate,
//        +0x50 and +0xE0 matrix records (0x90 bytes), +0x170 u32 bit 0 / bit 1, +0x174 u16, +0x1C0 float,
//        +0x1C4 u16 pending item, +0x1C8 float, +0x1CC u32, +0x1D0 u16, +0x1D4 float.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                                  // engine heap (fn_8001CBD8 / fn_800403C4)
extern void* lbl_8054DD84;                                        // ViD singleton
extern void* lbl_8054E178;                                        // K3D render root
extern float lbl_8054DBAC;                                        // current time
extern float lbl_8054DDC4;                                        // scale saved by fn_80084158 callers
extern unsigned long lbl_8054DDBC;                                // trigger mode (0 = idle)
extern long lbl_8054D13C;                                         // pending range start (-1 = none)
extern long lbl_8054D140;                                         // pending range last (-1 = none)
extern float lbl_8054DDC0;                                        // start / divisor
extern float lbl_8054DDC8;                                        // last / divisor
extern void* lbl_8054DDCC;                                        // owner OBJ of the pending range
extern unsigned char lbl_8054DDB4[8];                             // byte counters (slot balancing)
extern long lbl_8054DE78;                                         // HIE update enable
extern float lbl_8054F060;                                        // 0.0f
extern float lbl_8054F078;                                        // 1.0f
extern float lbl_8054F238;                                        // 0.0001f
extern float lbl_8054F1F4;                                        // 1e-7f
extern float lbl_8054F270;                                        // 0.001f
extern float lbl_8054F288;                                        // 60.0f
extern float lbl_8054F3CC;                                        // 0.999f

#define U8AT(p, o)  (*(unsigned char*)((char*)(p) + (o)))
#define U16AT(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U32AT(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTRAT(p, o) (*(char**)((char*)(p) + (o)))
#define FLTAT(p, o) (*(float*)((char*)(p) + (o)))

// ---- types ------------------------------------------------------------------------------------------------
struct EVE_tt_Signal;
struct EVE_tt_ListTracks;
struct EVE_tt_ListParams;
struct MTH_tt_Box;
struct SCR_tt_Trigger_;
struct MTH_tt_TrMatrix { char pad[0x90]; };

struct OBJ {
    void CallCallback(unsigned long, void*);
    void SetLocalMatrix(const MTH_tt_TrMatrix*);
    void HieComputeGlobalWithLocal();
    void ReinitTranslation();
    void ReinitRotation();
    void ReinitScale();
};
struct MDF {
    void CallCallback(unsigned long, void*);
};
struct SCR {
    static void CallTrigger(SCR_tt_Trigger_*, unsigned long);
};
struct EVE {
    static void SetCurTimeTrl(const EVE_tt_ListTracks*, EVE_tt_ListParams*, float, unsigned long, unsigned long,
                              unsigned long, unsigned long, unsigned long);
};
struct ViD {
    signed char u8_GetBoxRenderMaxRatio(MTH_tt_TrMatrix*, MTH_tt_Box*);
};

void MTH_TrMatrixInvert(MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*);
void MTH_TrMatrixMul(MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix*, const MTH_tt_Matrix44*);
void MTH_Matrix44Blend(MTH_tt_Matrix44*, const MTH_tt_Matrix44*, const MTH_tt_Matrix44*, float);

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);     // alloc
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // realloc
extern "C" void fn_800403C4(void* heap, void* p);                 // free
extern "C" void fn_80031C30(unsigned long* a, unsigned long* b);  // swap two words
extern "C" void fn_80036CC0(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* src);
extern "C" void fn_8003A818(float* out, void* src);
extern "C" void fn_8003A6C4(void* out, void* a, void* b);
extern "C" float fn_80085FD0(float a, float b, float t);
extern "C" void fn_80085FF8(void* dst, float* m);
extern "C" void fn_80085FBC(void* dst, const void* vec);
extern "C" void* fn_8006D108(void* key, long a, long b);
extern "C" unsigned long fn_800F9960(void*, void*, void*, void*);  // (u16 result)
extern "C" long fn_800FA8AC(void* a, unsigned long idx, long bit, long zero);
extern "C" void fn_800FA750(void* p);
extern "C" void fn_800FA860(void* obj, long mode);
extern "C" long fn_800865D8(void* a, long idx);
extern "C" void fn_80087FAC(void* a, long idx, unsigned char v);
extern "C" void fn_80083074(void* a, long idx, void* track);
extern "C" void fn_80083738(long* out, long v);
extern "C" void fn_800837F8(void* a, long idx, float v);
extern "C" void fn_80083814(void* a, long idx, long v);
extern "C" void fn_80083A44(void* a, unsigned long kind, unsigned long x, unsigned long y);
extern "C" void fn_80083FCC(void* a, long idx);
extern "C" float fn_80196C68(void* p, long n);
extern "C" unsigned short fn_80196E1C(void* a, void* b, long n);
extern "C" float fn_80188C50(void* a, void* b, unsigned char f, void* c, void* d, long e, float g);
extern "C" void* fn_8008517C(void* p);
extern "C" void fn_80085184(void* p);
extern "C" void fn_800851DC(void* a, long idx);
extern "C" void* fn_800851F8(void* a);
extern "C" long fn_80085200(unsigned short v, long mode, float s);
extern "C" void fn_800852C4(void* dst, void* src);
extern "C" unsigned char fn_800852D8(void* a, long idx);
extern "C" void* fn_800852EC(void* a, long idx);
extern "C" long fn_800832F4(long a, unsigned short b);
extern "C" void fn_80084158(void* a, void* list, unsigned short lo, unsigned short cur);
extern "C" unsigned long fn_80084848(void* hash, unsigned long key);
extern "C" long fn_80084890(void* hash, unsigned long key, void* value, unsigned long* outIdx);
extern "C" long fn_80084A70(void* vec, unsigned long n);
extern "C" unsigned long fn_800858BC(void* a);
extern "C" unsigned long fn_800858D8(void* a);
extern "C" void fn_80085D18(void* dst, void* a, void* b, long m1, long m2, long m3, float t);

// TOOvector {data, count (slots), maxSize}: 12 bytes
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U maxSize;
    ~TOOvector();
    int SetMaxSize(U n);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// TOOhash<K, V, N>: 0x1C bytes. Element = {V value, K key}. Open addressing, linear probing.
template <class K, class V, int N>
struct TOOhash {
    struct Element {
        V value;                                    // +0x00
        K key;                                      // +0x04
    };
    K emptyKey;                                     // +0x00
    TOOvector<Element, unsigned long, 0> vec;       // +0x04
    unsigned long count;                            // +0x10 used elements
    unsigned long bits;                             // +0x14
    unsigned long mask;                             // +0x18
    ~TOOhash();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

typedef TOOvector<EVE_tt_Signal*, unsigned long, 0> ActSigVec;
typedef TOOhash<unsigned long, ActSigVec*, 4> ActSigHash;

// 8-byte signal record (EVE_tt_Signal) and the element/list layouts used by fn_80084158
struct ActSignal_ { unsigned long pad0; unsigned short start; unsigned short len; };
struct ActSigElem_ {
    unsigned long key;
    unsigned long nSig;
    ActSignal_* sig;
    unsigned long nTrig;
    char* trig;
    unsigned long nCb;
    char* cb;
    unsigned long pad1C;
};
struct ActElemVec_ { unsigned long pad0; unsigned long count; ActSigElem_* data; };
struct ActEveList_ {
    char pad0[8];
    unsigned long flags;                            // +0x08
    unsigned char divisor;                          // +0x0C
    char pad1[3];
    ActElemVec_* elems;                             // +0x10
};

// ---- TOOvector<T, U, N>::~TOOvector (deleting when the flag is > 0) ----------------------------------------
template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

// ---- TOOvector<T, U, N>::SetMaxSize: realloc to n slots (n * sizeof(T)), clamp the count ----------------------
template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != maxSize) {
        if (count > n) {
            count = n;
        }
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) {
            return 0;
        }
        data = p;
        maxSize = n;
    }
    return 1;
}

// ---- TOOhash<K, V, N>::~TOOhash: the vector member is destroyed after this body ------------------------------
template <class K, class V, int N>
TOOhash<K, V, N>::~TOOhash() {
}

// ---- 0x80084158: ACT signal/trigger pass over one EVE group list -----------------------------------------------
// NONMATCHING: 74.5% three per-element loops (signal hash, trigger and callback modes) follow the asm; register allocation differs
extern "C" void fn_80084158(void* a, void* listp, unsigned short lo, unsigned short cur) {
    ActEveList_* list = (ActEveList_*)listp;
    if (!(list->flags & 2)) {
        return;
    }
    char* A = (char*)a;
    ActSigHash& H = *(ActSigHash*)(A + 0xE8);

    for (unsigned long i = 0; i < list->elems->count; i++) {
        ActSigElem_* e = &list->elems->data[i];

        // loop 1: signal records whose range overlaps [lo, cur] are collected under e->key
        for (unsigned long j = 0; j < e->nSig; j++) {
            ActSignal_* s = &e->sig[j];
            if (s->start > cur) {
                continue;
            }
            unsigned short last = (unsigned short)(s->start + s->len - 1);
            if (last <= lo) {
                continue;
            }
            unsigned long key = e->key;
            unsigned long idx = fn_80084848(&H, key);
            ActSigHash::Element* ent = &H.vec.data[idx];
            while (ent->key != H.emptyKey && ent->key != key) {
                idx = (idx + 1) & H.mask;
                ent = &H.vec.data[idx];
            }
            ActSigVec* vec;
            if (ent->key != H.emptyKey) {
                vec = ent->value;
            } else {
                vec = (ActSigVec*)fn_8001CBD8(lbl_804A807C, 0xC);
                if (vec) {
                    vec->data = 0;
                    vec->count = 0;
                    vec->maxSize = 0;
                }
                if (H.vec.count * 3 < H.count * 4) {
                    // grow the hash: rebuild into a temporary with bits + 1 (at least 3)
                    ActSigHash tmp;
                    unsigned long bits = H.bits + 1;
                    if (bits <= 3) {
                        bits = 3;
                    }
                    unsigned long slots = 1UL << bits;
                    tmp.emptyKey = H.emptyKey;
                    tmp.vec.data = 0;
                    tmp.vec.count = 0;
                    tmp.vec.maxSize = 0;
                    tmp.count = 0;
                    tmp.bits = bits;
                    tmp.mask = slots - 1;
                    if (slots > tmp.vec.maxSize) {
                        tmp.vec.SetMaxSize(slots);
                    }
                    tmp.vec.count = slots;
                    for (unsigned long k = 0; k < slots; k++) {
                        tmp.vec.data[k].key = tmp.emptyKey;
                    }
                    unsigned long oldSlots = H.vec.count;
                    for (unsigned long k = 0; k < oldSlots; k++) {
                        ActSigHash::Element* oe = &H.vec.data[k];
                        if (oe->key != H.emptyKey) {
                            unsigned long ix;
                            fn_80084890(&tmp, oe->key, oe->value, &ix);
                            tmp.count++;
                        }
                    }
                    ActSigHash::Element* td = H.vec.data;
                    H.vec.data = tmp.vec.data;
                    tmp.vec.data = td;
                    fn_80031C30(&H.vec.count, &tmp.vec.count);
                    fn_80031C30(&H.vec.maxSize, &tmp.vec.maxSize);
                    fn_80031C30(&H.count, &tmp.count);
                    fn_80031C30(&H.bits, &tmp.bits);
                    fn_80031C30(&H.mask, &tmp.mask);
                }
                unsigned long ix;
                if (fn_80084890(&H, key, vec, &ix)) {
                    H.count++;
                }
            }
            // append the record to the list of the key
            if (vec->data == 0 || vec->count == vec->maxSize) {
                unsigned long mx = vec->maxSize;
                unsigned long nc = (mx * 3) / 2 + 4;
                if (nc > mx * 2) {
                    nc = mx * 2;
                }
                if (nc < 4) {
                    nc = 4;
                }
                if (fn_80084A70(vec, nc)) {
                    vec->data[vec->count] = (EVE_tt_Signal*)(void*)s;
                    unsigned long nn = vec->count + 1;
                    if (nn > vec->maxSize) {
                        fn_80084A70(vec, nn);
                    }
                    vec->count = nn;
                }
            } else {
                vec->data[vec->count] = (EVE_tt_Signal*)(void*)s;
                unsigned long nn = vec->count + 1;
                if (nn > vec->maxSize) {
                    fn_80084A70(vec, nn);
                }
                vec->count = nn;
            }
        }

        // loop 2: trigger records (SCR_tt_Trigger_ + range + flags)
        unsigned long mode = lbl_8054DDBC;
        for (unsigned long j = 0; j < e->nTrig; j++) {
            char* r = e->trig + j * 0xE8;
            unsigned short start = U16AT(r, 0xE0);
            unsigned short last = (unsigned short)(start + U16AT(r, 0xE2) - 1);
            if (start > cur) {
                continue;
            }
            if (last < lo) {
                continue;
            }
            unsigned short flags = U16AT(r, 0xE4);
            if (flags & 2) {
                if (!(flags & 4)) {
                    U16AT(r, 0xE4) = flags | 4;
                    lbl_8054DDBC = 0x17;
                    mode = 0x17;
                }
            } else {
                if (flags & 0x100) {
                    if (start >= lo && !(flags & 4)) {
                        U16AT(r, 0xE4) = flags | 4;
                        lbl_8054DDBC = 1;
                        mode = 1;
                    }
                }
                flags = U16AT(r, 0xE4);
                if (flags & 0x200) {
                    if (last <= cur && !(flags & 8)) {
                        U16AT(r, 0xE4) = flags | 8;
                        lbl_8054DDBC = 4;
                        mode = 4;
                    }
                }
                flags = U16AT(r, 0xE4);
                if (flags & 0x400) {
                    lbl_8054DDBC = 2;
                    mode = 2;
                }
            }
            if (mode != 0) {
                float div = (float)list->divisor;
                lbl_8054D13C = start;
                lbl_8054D140 = last;
                lbl_8054DDC0 = (float)start / div;
                lbl_8054DDC8 = (float)last / div;
                lbl_8054DDCC = PTRAT(A, 0x18);
                SCR::CallTrigger((SCR_tt_Trigger_*)r, 1);
                lbl_8054DDBC = 0;
                mode = 0;
                lbl_8054D13C = -1;
                lbl_8054D140 = -1;
                lbl_8054DDC0 = lbl_8054F060;
                lbl_8054DDC8 = lbl_8054F060;
                lbl_8054DDCC = 0;
            }
        }

        // loop 3: callback records (u32 payload at +0x8C)
        mode = lbl_8054DDBC;
        for (unsigned long j = 0; j < e->nCb; j++) {
            char* r = e->cb + j * 0x98;
            unsigned short start = U16AT(r, 0x90);
            unsigned short last = (unsigned short)(start + U16AT(r, 0x92) - 1);
            if (start > cur) {
                continue;
            }
            if (last < lo) {
                continue;
            }
            unsigned short flags = U16AT(r, 0x94);
            if (flags & 2) {
                if (!(flags & 4)) {
                    U16AT(r, 0x94) = flags | 4;
                    lbl_8054DDBC = 0x17;
                    mode = 0x17;
                }
            } else {
                if (flags & 0x100) {
                    if (start >= lo && !(flags & 4)) {
                        U16AT(r, 0x94) = flags | 4;
                        lbl_8054DDBC = 1;
                        mode = 1;
                    }
                }
                flags = U16AT(r, 0x94);
                if (flags & 0x200) {
                    if (last <= cur && !(flags & 8)) {
                        U16AT(r, 0x94) = flags | 8;
                        lbl_8054DDBC = 4;
                        mode = 4;
                    }
                }
                flags = U16AT(r, 0x94);
                if (flags & 0x400) {
                    lbl_8054DDBC = 2;
                    mode = 2;
                }
            }
            if (mode != 0) {
                float div = (float)list->divisor;
                lbl_8054D13C = start;
                lbl_8054D140 = last;
                lbl_8054DDC0 = (float)start / div;
                lbl_8054DDC8 = (float)last / div;
                ((OBJ*)PTRAT(A, 0x18))->CallCallback(U32AT(r, 0x8C), r);
                lbl_8054DDBC = 0;
                mode = 0;
                lbl_8054D13C = -1;
                lbl_8054D140 = -1;
                lbl_8054DDC0 = lbl_8054F060;
                lbl_8054DDC8 = lbl_8054F060;
            }
        }
    }
}

// ---- 0x80084848: hash of a key, masked with the table mask (TOOhash::KeyToIndex) -----------------------------
extern "C" unsigned long fn_80084848(void* hash, unsigned long key) {
    unsigned long h = ~key;
    h += key << 15;
    h ^= h >> 12;
    h += h << 2;
    h ^= h >> 4;
    unsigned long b = h << 3;
    unsigned long a = h << 11;
    a += h;
    b += a;
    b ^= b >> 16;
    return U32AT(hash, 0x18) & b;
}

// ---- 0x80084890: TOOhash insert (1 = new key, 0 = overwrite; *outIdx = slot) --------------------------------------
// NONMATCHING: 97.8% register allocation of the probe loop differs
extern "C" long fn_80084890(void* hash, unsigned long key, void* value, unsigned long* outIdx) {
    ActSigHash* h = (ActSigHash*)hash;
    unsigned long idx = fn_80084848(hash, key);
    ActSigHash::Element* e = &h->vec.data[idx];
    unsigned long empty = h->emptyKey;
    for (;;) {
        if (e->key == empty) {
            e->key = key;
            e->value = (ActSigVec*)value;
            *outIdx = idx;
            return 1;
        }
        if (e->key == key) {
            e->value = (ActSigVec*)value;
            *outIdx = idx;
            return 0;
        }
        idx = (idx + 1) & h->mask;
        e = &h->vec.data[idx];
    }
}

// ---- 0x8008492C: TOOvector<TOOhash::Element>::~TOOvector (template body, see the top of the file) ---------------

// ---- 0x80084990: TOOvector<TOOhash::Element>::SetMaxSize (template body, see the top of the file) -------------

// ---- 0x80084A10: TOOhash<Ul, ActSigVec*, 4>::~TOOhash (template body) ---------------------------------------

// ---- 0x80084A70: SetMaxSize of an ActSigVec (4-byte slots) -------------------------------------------------------
extern "C" long fn_80084A70(void* vecp, unsigned long n) {
    ActSigVec* v = (ActSigVec*)vecp;
    if (n != v->maxSize) {
        if (v->count > n) {
            v->count = n;
        }
        void* p = fn_800404E8(lbl_804A807C, v->data, n * 4);
        if (n != 0 && p == 0) {
            return 0;
        }
        v->data = (EVE_tt_Signal**)p;
        v->maxSize = n;
    }
    return 1;
}

// ---- 0x80084AF0: per-slot update of the ACT (recursive for the re-run) ---------------------------------------------
// NONMATCHING: 82.1% control flow follows the asm; register use and the sp148 buffer size (guessed) differ
extern "C" void fn_80084AF0(void* a, long idx, unsigned char flagsIn, float farg0) {
    char* A = (char*)a;
    char* slot = PTRAT(A, 0x30 + idx * 4);
    float t = farg0;
    unsigned char flags = flagsIn;
    long hasNew = U16AT(slot, 0x1C4) != 0xFFFF;
    if (PTRAT(slot, 0x40) == 0 && !hasNew) {
        return;
    }
    if (U32AT(slot, 0x170) & 1) {
        U32AT(slot, 0x170) &= ~1UL;
        t = lbl_8054F060;
    }
    if (PTRAT(A, 0x28) != 0) {
        char* vo = (char*)fn_8008517C(PTRAT(PTRAT(A, 0x28), 0x94));
        char sp8[0x30];
        void** vt = *(void***)(vo + 4);
        ((void (*)(void*, void*))vt[13])(vo, sp8);
        U8AT(PTRAT(A, 0x28), 0x90) = (unsigned char)((ViD*)lbl_8054DD84)->u8_GetBoxRenderMaxRatio(
            (MTH_tt_TrMatrix*)fn_8006D108(PTRAT(A, 0x18), 1, 1), (MTH_tt_Box*)sp8);
        char* o2 = PTRAT(A, 0x28);
        if ((lbl_8054DBAC - FLTAT(PTRAT(o2, 0x94), 0x24)) > lbl_8054F078) {
            U8AT(o2, 0x90) = 0;
        }
    }
    if (PTRAT(slot, 0) == 0 && !hasNew) {
        return;
    }
    char sp148[0x90];
    if (PTRAT(A, 0x28) != 0) {
        fn_800FA750(slot + 0x28);
    }
    long anyCur = 0;
    if (PTRAT(slot, 0x40) != 0 && fn_800865D8(A, idx) != 0) {
        anyCur = 1;
    }
    if (anyCur) {
        unsigned char v = U8AT(PTRAT(slot, 0x40), 0x140);
        U8AT(slot, 0x4A) = (unsigned char)(v - 1);
        fn_80087FAC(A, idx, v);
        char* tr = PTRAT(slot, 0x44);
        if (tr != 0) {
            fn_80083074(A, idx, *(void**)tr);
        }
        EVE::SetCurTimeTrl((const EVE_tt_ListTracks*)PTRAT(slot, 0), (EVE_tt_ListParams*)(slot + 4), lbl_8054F060,
                           0, 1, 0, 1, 1);
        if (!hasNew) {
            t = lbl_8054F060;
        }
    }
    if (PTRAT(slot, 0x40) != 0 && !(U32AT(PTRAT(slot, 0x40), 0x142) & 4)) {
        fn_80085184(slot + 0x50);
        fn_80085184(slot + 0xE0);
    }
    if (PTRAT(slot, 0x40) != 0 && (U32AT(PTRAT(slot, 0x40), 0x142) & 2)) {
        flags |= 0x80;
    }
    if (hasNew) {
        U16AT(slot, 0x174) = 0xFFFF;
    }
    float f27 = t;
    unsigned char savedFlags = U8AT(A, 0x120);
    float f30 = lbl_8054F060;
    float f29 = lbl_8054F238;
    float f31 = lbl_8054F1F4;
    for (;;) {
        if (!hasNew && PTRAT(slot, 0x44) == 0 && fn_800865D8(A, idx) != 0) {
            break;
        }
        char* tr = PTRAT(slot, 0x44);
        if (tr != 0) {
            float f28 = t;
            int run = 1;
            if (hasNew) {
                f28 = FLTAT(slot, 0x1C8);
                if (f30 == f28) {
                    run = 0;
                }
            }
            if (run) {
                float f25 = FLTAT(tr, 0x10) * FLTAT(slot, 0x4C);
                float f28b = f28 * f25;
                if (PTRAT(slot, 0) != 0) {
                    float f1 = fn_80196C68(slot + 4, 0);
                    char* ow = PTRAT(slot, 0x40);
                    if (ow != 0 && !(U32AT(ow, 0x142) & 4) &&
                        (f1 + f28b) > (f29 + FLTAT(PTRAT(slot, 0), 0x18))) {
                        U8AT(A, 0x120) = (unsigned char)(U8AT(A, 0x120) | 2);
                    }
                    ow = PTRAT(slot, 0x40);
                    if (ow != 0 && (U32AT(ow, 0x142) & 4)) {
                        fn_800851DC(fn_800851F8(A), 0);
                    }
                    char* rec = PTRAT(slot, 0);
                    f28b = fn_80188C50(rec, slot + 4, U8AT(A, 0x120), PTRAT(A, 0x28), sp148, 0, f28b);
                    if (U32AT(rec, 0x8) & 2) {
                        unsigned short lo = (unsigned short)fn_80085200(U16AT(rec, 0xC), 1, f1);
                        unsigned short cur = (unsigned short)fn_80196E1C(rec, slot + 4, 0);
                        lbl_8054DDC4 = f1;
                        fn_80084158(A, rec, lo, cur);
                        lbl_8054DDC4 = f30;
                    }
                    U8AT(A, 0x120) = (unsigned char)(U8AT(A, 0x120) | 2);
                    ow = PTRAT(slot, 0x40);
                    if (ow != 0 && !(U32AT(ow, 0x142) & 4)) {
                        char sp[0x90];
                        fn_8003A6C4(sp, slot + 0x50, sp148);
                        fn_800852C4(slot + 0x50, sp);
                    }
                    U8AT(A, 0x120) = savedFlags;
                }
                if (f30 != f25) {
                    t = f28b / f25;
                    if (t < f29) {
                        t = f30;
                    }
                } else {
                    t = f30;
                }
            }
        }
        if (hasNew) {
            fn_80083A44(A, idx, U16AT(slot, 0x1C4), U32AT(slot, 0x1CC) | 2);
            if (U16AT(slot, 0x1D0) != 0xFFFF) {
                fn_80083814(A, idx, 0);
                U32AT(slot, 0x170) &= ~1UL;
            }
            fn_800837F8(A, idx, FLTAT(slot, 0x1D4));
            float rest = f27 - FLTAT(slot, 0x1C8);
            U16AT(slot, 0x1C4) = 0xFFFF;
            FLTAT(slot, 0x1C8) = lbl_8054F060;
            fn_80084AF0(A, idx, flags, rest);
            return;
        }
        if (t > f31) {
            fn_80083FCC(A, idx);
            if (PTRAT(slot, 0) == 0) {
                break;
            }
            if (fn_800852D8(A, idx) != 0) {
                FLTAT(slot, 0x1C0) = t;
            }
            if (fn_800865D8(A, idx) != 0) {
                fn_80188C50(PTRAT(slot, 0), slot + 4, U8AT(A, 0x120), PTRAT(A, 0x28), 0, 0, lbl_8054F060);
                char* ow = PTRAT(slot, 0x40);
                if (idx == 0 && ow != 0 && (U32AT(ow, 0x142) & 1)) {
                    long out = -1;
                    fn_80083738(&out, 0x8C);
                    out = -1;
                    float keep = t;
                    ((MDF*)A)->CallCallback(0x03E8000F, &out);
                    if (out != -1) {
                        fn_80083A44(A, idx, (unsigned short)out, 2);
                        t = keep;
                    } else {
                        t = lbl_8054F060;
                    }
                } else {
                    t = lbl_8054F060;
                }
            }
            if (!(t < f31)) {
                continue;
            }
            break;
        }
        if (!(t < f31)) {
            continue;
        }
        break;
    }
    if (anyCur) {
        U32AT(slot, 0x170) |= 2;
    }
    char* owner = PTRAT(slot, 0x40);
    if (owner != 0 && !(U32AT(owner, 0x142) & 4)) {
        char* o = PTRAT(A, 0x28) != 0 ? (char*)fn_800852EC(PTRAT(A, 0x28), 0) : 0;
        if (o != 0) {
            ((OBJ*)o)->SetLocalMatrix((const MTH_tt_TrMatrix*)(slot + 0x50));
        }
    }
}

// ---- 0x8008517C: the record at +4 of a sub-object ----------------------------------------------------------------
extern "C" void* fn_8008517C(void* p) {
    return PTRAT(p, 4);
}

// ---- 0x80085184: reset a 0x90-byte record to zero with the unit scale floats ---------------------------------
extern "C" void fn_80085184(void* p) {
    char* r = (char*)p;
    memset(r, 0, 0x90);
    float one = lbl_8054F078;
    FLTAT(r, 0x7C) = one;
    FLTAT(r, 0x68) = one;
    FLTAT(r, 0x54) = one;
    FLTAT(r, 0x40) = one;
    FLTAT(r, 0x3C) = one;
    FLTAT(r, 0x28) = one;
    FLTAT(r, 0x14) = one;
    FLTAT(r, 0x00) = one;
}

// ---- 0x800851DC: clear the element idx (stride 0x40C) and set the dirty flag -----------------------------------
extern "C" void fn_800851DC(void* a, long idx) {
    char* r = (char*)a;
    U32AT(r + idx * 0x40C, 0x10) = 0;
    U32AT(r, 4) = 1;
}

// ---- 0x800851F8: pointer at +0xE4 ---------------------------------------------------------------------------------
extern "C" void* fn_800851F8(void* a) {
    return PTRAT(a, 0xE4);
}

// ---- 0x80085200: scale a u16 by a float; mode 0 truncates, otherwise rounds away from zero -------------------------
extern "C" long fn_80085200(unsigned short v, long mode, float s) {
    if (mode != 0) {
        if (s > lbl_8054F060) {
            return (long)(s * (float)v + 0.5f - lbl_8054F238);
        }
        return (long)(s * (float)v - 0.5f + lbl_8054F238);
    }
    return (long)(s * (float)v);
}

// ---- 0x800852C4: copy a 0x90-byte record unless it is the same record ---------------------------------------------
extern "C" void fn_800852C4(void* dst, void* src) {
    if (dst != src) {
        memcpy(dst, src, 0x90);
    }
}

// ---- 0x800852D8: byte +0x1B7 of the record in slot idx of a ----------------------------------------------------------
// NONMATCHING: 98.0% operand order of the slot index add differs
extern "C" unsigned char fn_800852D8(void* a, long idx) {
    return U8AT(PTRAT(a, 0x30 + idx * 4), 0x1B7);
}

// ---- 0x800852EC: record idx of the table at +0x50 (u16 count at +0x4C) --------------------------------------------
extern "C" void* fn_800852EC(void* a, long idx) {
    if ((unsigned long)idx >= U16AT(a, 0x4C)) {
        return 0;
    }
    return ((void**)PTRAT(a, 0x50))[idx];
}

// ---- 0x80085310: round-robin choice between the byte counters (mode 0, 1 or 2) ------------------------------------
#define DDB(k) ((signed char)lbl_8054DDB4[k])
extern "C" void fn_80085310(void* a) {
    char* r = (char*)a;
    long mode = U32AT(r, 0x11C);
    switch (mode) {
    case 2:
        if (DDB(2) < DDB(3)) {
            if (DDB(2) < DDB(4)) {
                U8AT(r, 0x121) = 0;
                lbl_8054DDB4[2]++;
                return;
            }
        }
        if (DDB(3) < DDB(2)) {
            if (DDB(3) < DDB(4)) {
                U8AT(r, 0x121) = 1;
                lbl_8054DDB4[3]++;
                return;
            }
        }
        if (DDB(4) < DDB(2)) {
            if (DDB(4) < DDB(3)) {
                U8AT(r, 0x121) = 2;
                lbl_8054DDB4[4]++;
                return;
            }
        }
        if (DDB(2) == DDB(3) && DDB(3) == DDB(4)) {
            U8AT(r, 0x121) = 1;
            lbl_8054DDB4[3]++;
            return;
        }
        if (DDB(2) == DDB(3) && DDB(2) < DDB(4)) {
            U8AT(r, 0x121) = 1;
            lbl_8054DDB4[3]++;
            return;
        }
        if (DDB(2) == DDB(4) && DDB(2) < DDB(3)) {
            U8AT(r, 0x121) = 0;
            lbl_8054DDB4[2]++;
            return;
        }
        if (DDB(3) == DDB(4) && DDB(3) < DDB(2)) {
            U8AT(r, 0x121) = 2;
            lbl_8054DDB4[4]++;
            return;
        }
        break;
    case 1:
        if (DDB(0) < DDB(1)) {
            U8AT(r, 0x121) = 0;
            lbl_8054DDB4[0]++;
            return;
        }
        U8AT(r, 0x121) = 1;
        lbl_8054DDB4[1]++;
        return;
    case 0:
        U8AT(r, 0x121) = 0;
        return;
    }
}

// ---- 0x80085524: advance the per-object frame counter and the state of record a ------------------------------
// NONMATCHING: 90.4% the not-equal path reuses the zero register differently (one extra li)
extern "C" void fn_80085524(void* a) {
    char* r = (char*)a;
    if ((long)U32AT(r, 0x118) == 1) {
        unsigned char f = U8AT(r, 0x120);
        U32AT(r, 0x110) = 0;
        U8AT(r, 0x120) = (unsigned char)(f & ~2);
        U32AT(r, 0x114) = 1;
        return;
    }
    unsigned long frame = U32AT(lbl_8054E178, 0xD28);
    unsigned long div = U32AT(r, 0x11C) + 1;
    unsigned long rem = frame % div;
    if ((unsigned long)(long)(signed char)U8AT(r, 0x121) != rem) {
        U32AT(r, 0x110) = U32AT(r, 0x110) + 1;
        unsigned char g = U8AT(r, 0x120);
        U32AT(r, 0x114) = 0;
        U8AT(r, 0x120) = (unsigned char)(g | 2);
        fn_800FA860(PTRAT(r, 0x28), 0);
        return;
    }
    unsigned char f = U8AT(r, 0x120);
    U32AT(r, 0x110) = 0;
    U32AT(r, 0x114) = 1;
    U8AT(r, 0x120) = (unsigned char)(f & ~2);
}

// ---- 0x800855CC: apply the transform of each record of ACT a into the 0x90-byte array dst ----------------------
// NONMATCHING: 92.5% register allocation of the loop differs (logic verified against the asm)
extern "C" float fn_800855CC(void* s, void* a, void* dst, void* prev, float f1, float f2) {
    char* S = (char*)s;
    char* A = (char*)a;
    char* D = (char*)dst;
    unsigned long mode = prev == 0 ? 1 : U32AT(prev, 0x114);
    unsigned long i = 0;
    unsigned long off = 0;
    while (i < U32AT(A, 0x30)) {
        char* rec = PTRAT(PTRAT(A, 0x20), 0) + i * U32AT(PTRAT(A, 0x20), 4);
        char* ob = *(char**)(PTRAT(A, 0x24) + i * U32AT(A, 0x28));
        unsigned short recFlags = U16AT(rec, 4);
        fn_800F9960(A, ob, rec, PTRAT(A, 0x24));
        if (U32AT(A, 0x48) == 0 && !(U32AT(PTRAT(ob, 0x84), 4) & 1) && (recFlags & 1)) {
            char* P = PTRAT(ob, 0x8);
            if (U32AT(P, 4) == U32AT(P, 0)) {
                if (fn_800FA8AC(A, i, 1, 0) == 0 && mode == 1) {
                    ((OBJ*)ob)->ReinitTranslation();
                }
                if (fn_800FA8AC(A, i, 2, 0) == 0 && mode == 1) {
                    ((OBJ*)ob)->ReinitRotation();
                }
                if (fn_800FA8AC(A, i, 4, 0) == 0 && mode == 1) {
                    ((OBJ*)ob)->ReinitScale();
                }
            }
        }
        unsigned long cur = fn_800858D8(ob);
        if (fn_800858BC(ob) != cur) {
            MTH_tt_TrMatrix inv;
            MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)fn_8006D108((void*)fn_800858D8(ob), 1, 1));
            MTH_TrMatrixMul((MTH_tt_TrMatrix*)(D + off), (const MTH_tt_TrMatrix*)fn_8006D108(ob, 1, 1), &inv);
        } else {
            char* P = PTRAT(ob, 0x8);
            void* src = P != 0 ? PTRAT(P, 0xC) : 0;
            if ((D + off) != src) {
                memcpy(D + off, src, 0x90);
            }
        }
        i++;
        off += 0x90;
    }
    float t = f2;
    if (lbl_8054F060 != f1) {
        t = f1;
    }
    unsigned char fl = U8AT(S, 6);
    float tf = (float)(U8AT(S, 4) + 1) / lbl_8054F288;
    if (fl & 2) {
        float v = t * FLTAT(S, 0x30) + FLTAT(S, 0xC);
        FLTAT(S, 8) = v;
        if (!(v >= tf)) {
        } else {
            FLTAT(S, 8) = tf;
        }
    } else {
        float v = FLTAT(S, 0xC) - t * FLTAT(S, 0x30);
        FLTAT(S, 8) = v;
        if (v <= lbl_8054F060) {
            FLTAT(S, 8) = lbl_8054F060;
            U8AT(S, 6) = (unsigned char)(fl & ~1);
        }
    }
    U32AT(A, 0x48) = 1;
    return FLTAT(S, 0) * (FLTAT(S, 8) / tf);
}

// ---- 0x800858A8: element (idx * stride) of the table at +0x24 ------------------------------------------------------
extern "C" unsigned long fn_800858A8(void* a, unsigned long idx) {
    return *(unsigned long*)(PTRAT(a, 0x24) + idx * U32AT(a, 0x28));
}

// ---- 0x800858BC: +4 of the sub-object at +8 (0 when absent) ----------------------------------------------------------
extern "C" unsigned long fn_800858BC(void* a) {
    char* p = PTRAT(a, 8);
    if (p != 0) {
        return U32AT(p, 4);
    }
    return 0;
}

// ---- 0x800858D8: +0 of the sub-object at +8 (0 when absent) ----------------------------------------------------------
extern "C" unsigned long fn_800858D8(void* a) {
    char* p = PTRAT(a, 8);
    if (p != 0) {
        return U32AT(p, 0);
    }
    return 0;
}

// ---- 0x800858F4: apply the transforms of the ACT slots to the matrix array dst ---------------------------------
// NONMATCHING: 92.5% logic follows the asm (discarded accessor calls, reloaded record flags); stack layout and the else-if register use differ
extern "C" void fn_800858F4(void* dst, long count, long arg2, unsigned char arg3, void* arg4, long arg5, long arg6,
                            long arg7, float farg0, long sp8, void* spC) {
    if (dst == 0) {
        return;
    }
    if (count != 0) {
    char* D = (char*)dst;
    char* A = (char*)arg4;
    long mode = spC == 0 ? -1 : (long)U32AT(spC, 0x114);
    unsigned long off = 0;
    unsigned long i = 0;
    long m3 = (arg3 & 0x40) == 0;
    long m2 = (arg3 & 0x20) == 0;
    long m1 = (arg3 & 0x10) == 0;
    MTH_tt_TrMatrix sp8m;
    MTH_tt_TrMatrix sp98;
    MTH_tt_TrMatrix sp128;
    MTH_tt_TrMatrix sp1b8;
    while (i < U32AT(A, 0x30) && count != 0) {
        char* rec = PTRAT(PTRAT(A, 0x20), 0) + i * U32AT(PTRAT(A, 0x20), 4);
        char* ob = *(char**)(PTRAT(A, 0x24) + i * U32AT(A, 0x28));
        unsigned short recFlags = U16AT(rec, 4);
        unsigned short rv = (unsigned short)fn_800F9960(A, ob, rec, PTRAT(A, 0x24));
        if (U32AT(A, 0x48) == 0 && !(U32AT(PTRAT(ob, 0x84), 4) & 1) && (recFlags & 1)) {
            char* P = PTRAT(ob, 0x8);
            if (U32AT(P, 4) == U32AT(P, 0)) {
                if (fn_800FA8AC(A, i, 1, 0) == 0 && mode == 1) {
                    ((OBJ*)ob)->ReinitTranslation();
                }
                if (fn_800FA8AC(A, i, 2, 0) == 0 && mode == 1) {
                    ((OBJ*)ob)->ReinitRotation();
                }
                if (fn_800FA8AC(A, i, 4, 0) == 0 && mode == 1) {
                    ((OBJ*)ob)->ReinitScale();
                }
            }
        }
        if (fn_800832F4(arg2, rv) == 0) {
            if (arg7 != 0 || sp8 == 0 || !(recFlags & 8)) {
                if (fn_800858BC(ob) != fn_800858D8(ob)) {
                    fn_800858D8(ob);
                    MTH_TrMatrixMul(&sp1b8, (const MTH_tt_TrMatrix*)(D + off), (const MTH_tt_TrMatrix*)fn_8006D108(ob, 1, 1));
                    fn_800858BC(ob);
                    MTH_TrMatrixInvert(&sp8m, (const MTH_tt_TrMatrix*)fn_8006D108(ob, 1, 1));
                    MTH_TrMatrixMul(&sp128, &sp1b8, &sp8m);
                    ((OBJ*)ob)->SetLocalMatrix(&sp128);
                } else {
                    ((OBJ*)ob)->SetLocalMatrix((const MTH_tt_TrMatrix*)(D + off));
                }
            }
        } else if (sp8 == 0 || !(U16AT(PTRAT(PTRAT(A, 0x20), 0) + i * U32AT(PTRAT(A, 0x20), 4), 4) & 8)) {
            if (fn_800858BC(ob) != fn_800858D8(ob)) {
                fn_800858D8(ob);
                MTH_TrMatrixInvert(&sp8m, (const MTH_tt_TrMatrix*)fn_8006D108(ob, 1, 1));
                MTH_TrMatrixMul(&sp128, (const MTH_tt_TrMatrix*)fn_8006D108(ob, 1, 1), &sp8m);
            } else {
                char* P = PTRAT(ob, 8);
                void* src = P != 0 ? PTRAT(P, 0xC) : 0;
                if (&sp128 != src) {
                    memcpy(&sp128, src, 0x90);
                }
            }
            fn_80085184(&sp98);
            fn_80085D18(&sp98, &sp128, D + off, m1, m2, m3, farg0);
            if (fn_800858BC(ob) != fn_800858D8(ob)) {
                fn_800858BC(ob);
                MTH_TrMatrixInvert(&sp8m, (const MTH_tt_TrMatrix*)fn_8006D108(ob, 1, 1));
                fn_800858D8(ob);
                MTH_TrMatrixMul(&sp1b8, &sp98, (const MTH_tt_TrMatrix*)fn_8006D108(ob, 1, 1));
                MTH_TrMatrixMul(&sp128, &sp1b8, &sp8m);
                ((OBJ*)ob)->SetLocalMatrix(&sp128);
            } else {
                ((OBJ*)ob)->SetLocalMatrix(&sp98);
            }
        }
        if (lbl_8054DE78 != 0) {
            ((OBJ*)ob)->HieComputeGlobalWithLocal();
        }
        i++;
        off += 0x90;
    }
        U32AT(A, 0x48) = 1;
    }
}

// ---- 0x80085D18: blend two 0x90-byte records a and b by t into dst (matrix, position and extra terms) --------------
extern "C" void fn_80085D18(void* dst, void* aa, void* bb, long m1, long m2, long m3, float t) {
    char* D = (char*)dst;
    char* A = (char*)aa;
    char* B = (char*)bb;
    if (t <= lbl_8054F270) {
        if (D != A) {
            memcpy(D, A, 0x90);
        }
        return;
    }
    if (t >= lbl_8054F3CC) {
        if (D != B) {
            memcpy(D, B, 0x90);
        }
        return;
    }
    MTH_tt_Vector3 tmp;
    if (m1 != 0) {
        if (t < lbl_8054F060) {
            MTH_M_VecCopy(&tmp, (MTH_tt_Vector3*)(A + 0x80));
        } else if (t > lbl_8054F078) {
            MTH_M_VecCopy(&tmp, (MTH_tt_Vector3*)(B + 0x80));
        } else {
            register const float* pa = (const float*)(A + 0x80);
            register const float* pb = (const float*)(B + 0x80);
            register float* pt = (float*)&tmp;
            register float rt = t;
            register float ru = lbl_8054F078 - t;
            asm {
                psq_l f3, 0(pa), 0, 0
                psq_l f4, 0(pb), 0, 0
                ps_muls0 f5, f3, ru
                ps_madds0 f2, f4, rt, f5
                psq_st f2, 0(pt), 0, 0
                lfs f2, 8(pa)
                lfs f3, 8(pb)
                fmuls f0, f2, ru
                fmadds f0, f3, rt, f0
                stfs f0, 8(pt)
            }
        }
    } else {
        MTH_M_VecCopy(&tmp, (MTH_tt_Vector3*)(B + 0x80));
    }
    fn_80085FBC(D, &tmp);

    MTH_tt_Matrix44 m44;
    if (m2 != 0) {
        MTH_Matrix44Blend(&m44, (const MTH_tt_Matrix44*)(A + 0x40), (const MTH_tt_Matrix44*)(B + 0x40), t);
    } else {
        fn_80036CC0(&m44, (const MTH_tt_Matrix44*)(B + 0x40));
    }
    MTH_TrMatrixSetRotation((MTH_tt_TrMatrix*)D, &m44);

    float out[12];
    if (m3 != 0) {
        if ((U32AT(A, 0x8C) & 1) || (U32AT(B, 0x8C) & 1)) {
            float va[12];
            float vb[12];
            fn_8003A818(va, A);
            fn_8003A818(vb, B);
            out[0] = fn_80085FD0(va[0], vb[0], t);
            out[1] = fn_80085FD0(va[1], vb[1], t);
            out[2] = fn_80085FD0(va[2], vb[2], t);
            out[4] = fn_80085FD0(va[4], vb[4], t);
            out[5] = fn_80085FD0(va[5], vb[5], t);
            out[6] = fn_80085FD0(va[6], vb[6], t);
            out[8] = fn_80085FD0(va[8], vb[8], t);
            out[9] = fn_80085FD0(va[9], vb[9], t);
            out[10] = fn_80085FD0(va[10], vb[10], t);
            fn_80085FF8(D, out);
        }
    } else {
        if (U32AT(B, 0x8C) & 1) {
            fn_8003A818(out, B);
            fn_80085FF8(D, out);
        }
    }
}

// ---- 0x80085FBC: copy a 3-float vector into record dst at +0x80 ---------------------------------------------------
extern "C" void fn_80085FBC(void* dst, const void* vec) {
    register const MTH_tt_Vector3* s = (const MTH_tt_Vector3*)vec;
    register MTH_tt_Vector3* d = (MTH_tt_Vector3*)((char*)dst + 0x80);
    asm {
        psq_l f1, 0(s), 0, 0
        psq_l f0, 8(s), 1, 0
        psq_st f1, 0(d), 0, 0
        psq_st f0, 8(d), 1, 0
    }
}
