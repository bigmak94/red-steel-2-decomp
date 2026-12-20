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
    unsigned char u8_GetBoxRenderMaxRatio(MTH_tt_TrMatrix*, MTH_tt_Box*);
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
extern "C" unsigned long fn_800F9960(void* act, void* obj);   // index of obj in the ACT object table (u16; 0xFF if absent)
extern "C" long fn_800FA8AC(void* a, unsigned long idx, long bit, long zero);
extern "C" void fn_800FA750(void* vid, void* p);
extern "C" void fn_800FA860(void* skl);              // SKL: set every bit of the three byte arrays
extern "C" long fn_800865D8(void* a, long idx);
extern "C" void fn_80087FAC(void* a, long idx);
extern "C" void fn_80083074(void* a, long idx, void* track);
extern "C" void fn_80083738(void* p, unsigned long n);       // memset(p, 0, n)
extern "C" void fn_800837F8(void* a, long idx, float v);
extern "C" void fn_80083814(void* a, long idx, unsigned short t, long flag);
extern "C" void fn_80083A44(void* a, unsigned long idx, unsigned short item, unsigned long flags);
extern "C" void fn_80083FCC(void* a, long idx);
extern "C" float fn_80196C68(void* list, void* params, long n);
extern "C" unsigned short fn_80196E1C(void* a, void* b, long n);
extern "C" float fn_80188C50(void* lt, void* lp, float t, unsigned char flags, void* skl, void* out, void* in);   // EVE f32_PlayTrlAni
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
    inline __attribute__((always_inline)) void Create(unsigned long bitCount, K key) {
        unsigned long b = bitCount > 3 ? bitCount : 3;
        unsigned long slots = 1UL << b;
        bits = b;
        mask = slots - 1;
        emptyKey = key;
        if (slots > vec.maxSize) {
            vec.SetMaxSize(slots);
        }
        vec.count = slots;
        for (unsigned long i = 0; i < slots; i++) {
            vec.data[i].key = emptyKey;
        }
        count = 0;
    }
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

typedef TOOvector<EVE_tt_Signal*, unsigned long, 0> ActSigVec;
typedef TOOhash<unsigned long, ActSigVec*, 4> ActSigHash;

// 8-byte signal record (EVE_tt_Signal) and the element/list layouts used by fn_80084158
struct ActSignal_ { unsigned short pad0; unsigned short start; unsigned short len; unsigned short pad6; };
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
// The trigger mode lives in the global lbl_8054DDBC (the compiler keeps it in a register inside the loops).
struct ActSigOwner_ {
    char pad0[0x18];
    void* obj;                                      // +0x18 OBJ
    char pad1[0xE8 - 0x1C];
    ActSigHash hash;                                // +0xE8 signal lists by key
};
extern "C" void fn_80084158(void* a, void* listp, unsigned short lo, unsigned short cur) {
    ActSigOwner_* A = (ActSigOwner_*)a;
    ActEveList_* list = (ActEveList_*)listp;
    unsigned long cap;
    unsigned long k;
    ActSigVec* vec;
    ActSigElem_* e;
    ActSignal_* s;
    unsigned long i;
    unsigned long j;
    if (!(list->flags & 2)) {
        return;
    }

    for (i = 0; i < list->elems->count; i++) {
        e = &list->elems->data[i];

        // loop 1: signal records whose range overlaps [lo, cur] are collected under e->key
        for (j = 0; j < e->nSig; j++) {
            s = &e->sig[j];
            unsigned short last = (unsigned short)(s->start + s->len - 1);
            if (s->start > cur || last <= lo) {
                continue;
            }
            // TOOhash::bGetValue(key, vec)
            int found;
            unsigned long key;
            {
                key = e->key;
                ActSigHash::Element* p;
                ActSigHash::Element* d;
                unsigned long empty;
                unsigned long idx = fn_80084848(&A->hash, key);
                empty = A->hash.emptyKey;
                d = A->hash.vec.data;
                p = &d[idx];
                while (p->key != empty && p->key != key) {
                    idx = (idx + 1) & A->hash.mask;
                    p = &d[idx];
                }
                p = (p->key != empty) ? p : 0;
                if (p) {
                    vec = p->value;
                    found = 1;
                } else {
                    found = 0;
                }
            }
            if (!found) {
                vec = (ActSigVec*)fn_8001CBD8(lbl_804A807C, 0xC);
                if (vec) {
                    vec->data = 0;
                    vec->count = 0;
                    vec->maxSize = 0;
                }
                // TOOhash::Add(key, vec): grow (rehash into a temporary) when 3/4 full
                key = e->key;
                if (A->hash.vec.count * 3 < A->hash.count * 4) {
                    ActSigHash tmp;
                    tmp.vec.data = 0;
                    tmp.vec.count = 0;
                    tmp.vec.maxSize = 0;
                    tmp.count = 0;
                    tmp.bits = 0;
                    tmp.mask = 0;
                    tmp.Create(A->hash.bits + 1, A->hash.emptyKey);
                    cap = A->hash.vec.count;
                    for (k = 0; k < cap; k++) {
                        ActSigHash::Element* oe = &A->hash.vec.data[k];
                        if (oe->key != A->hash.emptyKey) {
                            unsigned long ix;
                            fn_80084890(&tmp, oe->key, oe->value, &ix);
                            tmp.count++;
                        }
                    }
                    ActSigHash::Element* td = A->hash.vec.data;
                    A->hash.vec.data = tmp.vec.data;
                    tmp.vec.data = td;
                    fn_80031C30(&A->hash.vec.count, &tmp.vec.count);
                    fn_80031C30(&A->hash.vec.maxSize, &tmp.vec.maxSize);
                    fn_80031C30(&A->hash.count, &tmp.count);
                    fn_80031C30(&A->hash.bits, &tmp.bits);
                    fn_80031C30(&A->hash.mask, &tmp.mask);
                }
                unsigned long ix;
                if (fn_80084890(&A->hash, key, vec, &ix)) {
                    A->hash.count++;
                }
            }
            // TOOvector::PushBack(s): grow by 1.5 (+4, at most x2, at least 4) when full
            long ok;
            if (vec->data == 0 || vec->count == vec->maxSize) {
                unsigned long mx = vec->maxSize;
                unsigned long nc = (mx * 3) / 2 + 4;
                if (nc > mx * 2) {
                    nc = mx * 2;
                }
                if (nc < 4) {
                    nc = 4;
                }
                ok = fn_80084A70(vec, nc);
            } else {
                ok = 1;
            }
            if (ok) {
                vec->data[vec->count] = (EVE_tt_Signal*)(void*)s;
                unsigned long nn = vec->count + 1;
                if (nn > vec->maxSize) {
                    fn_80084A70(vec, nn);
                }
                vec->count = nn;
            }
        }

        // loop 2: trigger records (SCR_tt_Trigger_ + range + flags)
        for (j = 0; j < e->nTrig; j++) {
            char* r = e->trig + j * 0xE8;
            unsigned short start = U16AT(r, 0xE0);
            unsigned short last = (unsigned short)(start + U16AT(r, 0xE2) - 1);
            if (start > cur || last < lo) {
                continue;
            }
            unsigned short flags = U16AT(r, 0xE4);
            if (flags & 2) {
                if (!(flags & 4)) {
                    U16AT(r, 0xE4) = flags | 4;
                    lbl_8054DDBC = 0x17;
                }
            } else {
                if ((flags & 0x100) && start >= lo && !(flags & 4)) {
                    U16AT(r, 0xE4) = flags | 4;
                    lbl_8054DDBC = 1;
                }
                flags = U16AT(r, 0xE4);
                if ((flags & 0x200) && last <= cur && !(flags & 8)) {
                    U16AT(r, 0xE4) = flags | 8;
                    lbl_8054DDBC = 4;
                }
                if (U16AT(r, 0xE4) & 0x400) {
                    lbl_8054DDBC = 2;
                }
            }
            if (lbl_8054DDBC != 0) {
                lbl_8054D13C = start;
                lbl_8054D140 = last;
                lbl_8054DDC0 = (float)start / (float)list->divisor;
                lbl_8054DDC8 = (float)last / (float)list->divisor;
                lbl_8054DDCC = A->obj;
                SCR::CallTrigger((SCR_tt_Trigger_*)r, 1);
                lbl_8054DDBC = 0;
                lbl_8054D13C = -1;
                lbl_8054D140 = -1;
                lbl_8054DDC0 = 0.0f;
                lbl_8054DDC8 = 0.0f;
                lbl_8054DDCC = 0;
            }
        }

        // loop 3: callback records (u32 payload at +0x8C)
        for (j = 0; j < e->nCb; j++) {
            char* r = e->cb + j * 0x98;
            unsigned short start = U16AT(r, 0x90);
            unsigned short last = (unsigned short)(start + U16AT(r, 0x92) - 1);
            if (start > cur || last < lo) {
                continue;
            }
            unsigned short flags = U16AT(r, 0x94);
            if (flags & 2) {
                if (!(flags & 4)) {
                    U16AT(r, 0x94) = flags | 4;
                    lbl_8054DDBC = 0x17;
                }
            } else {
                if ((flags & 0x100) && start >= lo && !(flags & 4)) {
                    U16AT(r, 0x94) = flags | 4;
                    lbl_8054DDBC = 1;
                }
                flags = U16AT(r, 0x94);
                if ((flags & 0x200) && last <= cur && !(flags & 8)) {
                    U16AT(r, 0x94) = flags | 8;
                    lbl_8054DDBC = 4;
                }
                if (U16AT(r, 0x94) & 0x400) {
                    lbl_8054DDBC = 2;
                }
            }
            if (lbl_8054DDBC != 0) {
                lbl_8054D13C = start;
                lbl_8054D140 = last;
                lbl_8054DDC0 = (float)start / (float)list->divisor;
                lbl_8054DDC8 = (float)last / (float)list->divisor;
                ((OBJ*)A->obj)->CallCallback(U32AT(r, 0x8C), r);
                lbl_8054DDBC = 0;
                lbl_8054D13C = -1;
                lbl_8054D140 = -1;
                lbl_8054DDC0 = 0.0f;
                lbl_8054DDC8 = 0.0f;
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
// The empty key is read inside the loop (the compiler hoists it; a local copy changes the registers).
extern "C" long fn_80084890(void* hash, unsigned long key, void* value, unsigned long* outIdx) {
    ActSigHash* h = (ActSigHash*)hash;
    unsigned long idx = fn_80084848(hash, key);
    ActSigHash::Element* e = &h->vec.data[idx];
    for (;;) {
        if (e->key == h->emptyKey) {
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
// Object returned by fn_8008517C: one data word, then the vtable pointer at +4; slot 11 (+0x34) fills a box.
struct ActBoxSrcBase_ { unsigned long w0; };
struct ActBoxSrc_ : ActBoxSrcBase_ {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5();
    virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10();
    virtual void GetBox(void* box);
};
// Message passed to the MDF callback 0x03E8000F (0x8C bytes, cleared first): +0 new item (-1 = none), +0x14 time.
struct ActCbMsg_ {
    long item;                                      // +0x00
    char pad4[0x10];
    float time;                                     // +0x14
    char pad18[0x8C - 0x18];
};
struct ActBox_ { char pad[0x24]; };
// NONMATCHING: 99.8% logic verified; only the step dt before the rate multiply lives in f2 (target f28)
extern "C" void fn_80084AF0(char* A, long idx, unsigned char flags, float t) {
    char* slot = *(char**)(A + idx * 4 + 0x30);
    long hasNew = U16AT(slot, 0x1C4) != 0xFFFF;
    if (PTRAT(slot, 0x40) == 0 && !hasNew) {
        return;
    }
    if (U32AT(slot, 0x170) & 1) {
        U32AT(slot, 0x170) &= ~1UL;
        t = 0.0f;
    }
    if (PTRAT(A, 0x28) != 0) {
        ActBox_ box;
        ActBoxSrc_* vo = (ActBoxSrc_*)fn_8008517C(PTRAT(PTRAT(A, 0x28), 0x94));
        vo->GetBox(&box);
        U8AT(PTRAT(A, 0x28), 0x90) = ((ViD*)lbl_8054DD84)->u8_GetBoxRenderMaxRatio(
            (MTH_tt_TrMatrix*)fn_8006D108(PTRAT(A, 0x18), 1, 1), (MTH_tt_Box*)&box);
        char* o2 = PTRAT(A, 0x28);
        if ((lbl_8054DBAC - FLTAT(PTRAT(o2, 0x94), 0x24)) > 1.0f) {
            U8AT(o2, 0x90) = 0;
        }
    }
    if (PTRAT(slot, 0) == 0 && !hasNew) {
        return;
    }
    MTH_tt_TrMatrix delta;
    MTH_tt_TrMatrix tmp;
    ActCbMsg_ msg;
    if (PTRAT(A, 0x28) != 0) {
        fn_800FA750(PTRAT(A, 0x28), slot + 0x28);
    }
    long anyCur = 0;
    if (PTRAT(slot, 0x40) != 0 && fn_800865D8(A, idx) != 0) {
        anyCur = 1;
    }
    if (anyCur) {
        U8AT(slot, 0x4A) = (unsigned char)(U8AT(PTRAT(slot, 0x40), 0x140) - 1);
        fn_80087FAC(A, idx);
        char* tr = PTRAT(slot, 0x44);
        if (tr != 0) {
            fn_80083074(A, idx, *(void**)tr);
        }
        EVE::SetCurTimeTrl((const EVE_tt_ListTracks*)PTRAT(slot, 0), (EVE_tt_ListParams*)(slot + 4), 0.0f,
                           0, 1, 0, 1, 1);
        if (!hasNew) {
            t = 0.0f;
        }
    }
    if (PTRAT(slot, 0x40) != 0 && !(U8AT(PTRAT(slot, 0x40), 0x142) & 4)) {
        fn_80085184(slot + 0x50);
        fn_80085184(slot + 0xE0);
    }
    if (PTRAT(slot, 0x40) != 0 && (U8AT(PTRAT(slot, 0x40), 0x142) & 2)) {
        flags |= 0x80;
    }
    if (hasNew) {
        U16AT(slot, 0x174) = 0xFFFF;
    }
    float t0 = t;
    unsigned char savedFlags = U8AT(A, 0x120);
    while (hasNew || PTRAT(slot, 0x44) != 0 || fn_800865D8(A, idx) == 0) {
        char* tr = PTRAT(slot, 0x44);
        if (tr != 0) {
            float dt;
            if (hasNew) {
                dt = FLTAT(slot, 0x1C8);
                if (0.0f == dt) {
                    goto next;
                }
            } else {
                dt = t;
            }
            {
                float pos;
                float rate = FLTAT(tr, 0x10) * FLTAT(slot, 0x4C);
                dt = dt * rate;
                if (PTRAT(slot, 0) != 0) {
                    pos = fn_80196C68(PTRAT(slot, 0), slot + 4, 0);
                    if (PTRAT(slot, 0x40) != 0 && !(U8AT(PTRAT(slot, 0x40), 0x142) & 4) &&
                        pos + dt > 0.0001f + FLTAT(PTRAT(slot, 0), 0x18)) {
                        U8AT(A, 0x120) |= 2;
                    }
                    if (PTRAT(slot, 0x40) != 0 && (U8AT(PTRAT(slot, 0x40), 0x142) & 4)) {
                        fn_800851DC(fn_800851F8(A), 0);
                    }
                    dt = fn_80188C50(PTRAT(slot, 0), slot + 4, dt, U8AT(A, 0x120), PTRAT(A, 0x28), &delta, 0);
                    if (U32AT(PTRAT(slot, 0), 0x8) & 2) {
                        long lo = fn_80085200(U8AT(PTRAT(slot, 0), 0xC), 1, pos);
                        unsigned short cur = fn_80196E1C(PTRAT(slot, 0), slot + 4, 0);
                        lbl_8054DDC4 = pos;
                        fn_80084158(A, PTRAT(slot, 0), (unsigned short)lo, cur);
                        lbl_8054DDC4 = 0.0f;
                    }
                    U8AT(A, 0x120) |= 2;
                    if (PTRAT(slot, 0x40) != 0 && !(U8AT(PTRAT(slot, 0x40), 0x142) & 4)) {
                        fn_8003A6C4(&tmp, slot + 0x50, &delta);
                        fn_800852C4(slot + 0x50, &tmp);
                    }
                    U8AT(A, 0x120) = savedFlags;
                }
                if (0.0f != rate) {
                    t = dt / rate;
                    if (t < 0.0001f) {
                        t = 0.0f;
                    }
                } else {
                    t = 0.0f;
                }
            }
        }
    next:
        if (hasNew) {
            fn_80083A44(A, idx, U16AT(slot, 0x1C4), U32AT(slot, 0x1CC) | 2);
            if (U16AT(slot, 0x1D0) != 0xFFFF) {
                fn_80083814(A, idx, U16AT(slot, 0x1D0), 0);
                U32AT(slot, 0x170) &= ~1UL;
            }
            fn_800837F8(A, idx, FLTAT(slot, 0x1D4));
            t = t0 - FLTAT(slot, 0x1C8);
            U16AT(slot, 0x1C4) = 0xFFFF;
            FLTAT(slot, 0x1C8) = 0.0f;
            fn_80084AF0(A, idx, flags, t);
            return;
        }
        if (t > 1e-7f) {
            fn_80083FCC(A, idx);
            if (PTRAT(slot, 0) == 0) {
                break;
            }
            if (fn_800852D8(A, idx)) {
                FLTAT(slot, 0x1C0) = t;
            }
            if (fn_800865D8(A, idx) != 0) {
                fn_80188C50(PTRAT(slot, 0), slot + 4, 0.0f, U8AT(A, 0x120), PTRAT(A, 0x28), 0, 0);
                if (idx == 0 && PTRAT(slot, 0x40) != 0 && (U8AT(PTRAT(slot, 0x40), 0x142) & 1)) {
                    fn_80083738(&msg, sizeof(msg));
                    msg.item = -1;
                    msg.time = t;
                    ((MDF*)A)->CallCallback(0x03E8000F, &msg);
                    if (msg.item != -1) {
                        fn_80083A44(A, idx, (unsigned short)msg.item, 2);
                        t = msg.time;
                    } else {
                        t = 0.0f;
                    }
                } else {
                    t = 0.0f;
                }
            }
        }
        if (t < 1e-7f) {
            break;
        }
    }
    if (anyCur) {
        U32AT(slot, 0x170) |= 2;
    }
    if (PTRAT(slot, 0x40) != 0 && !(U8AT(PTRAT(slot, 0x40), 0x142) & 4)) {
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
extern "C" unsigned char fn_800852D8(void* a, long idx) {
    return U8AT(*(char**)((char*)a + idx * 4 + 0x30), 0x1B7);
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
        U32AT(r, 0x114) = 0;
        U8AT(r, 0x120) = (unsigned char)(U8AT(r, 0x120) | 2);
        fn_800FA860(PTRAT(r, 0x28));
        return;
    }
    U32AT(r, 0x110) = 0;
    U32AT(r, 0x114) = 1;
    U8AT(r, 0x120) = (unsigned char)(U8AT(r, 0x120) & ~2);
}

// ---- 0x800855CC: apply the transform of each record of ACT a into the 0x90-byte array dst ----------------------
struct ActFade_ {
    float scale;                                    // +0x00
    unsigned char frames;                           // +0x04
    char pad5;
    unsigned char flags;                            // +0x06 bit 0 active, bit 1 fading in
    char pad7;
    float cur;                                      // +0x08
    float start;                                    // +0x0C
    char pad10[0x30 - 0x10];
    float speed;                                    // +0x30
};
extern "C" float fn_800855CC(void* s, char* A, MTH_tt_TrMatrix* D, void* prev, float f1, float f2) {
    char* ob;
    unsigned long i;
    unsigned long mode;
    mode = prev == 0 ? 1 : U32AT(prev, 0x114);
    i = 0;
    while (i < U32AT(A, 0x30)) {
        ob = *(char**)(PTRAT(A, 0x24) + i * U32AT(A, 0x28));
        char* rec = PTRAT(PTRAT(A, 0x20), 0) + i * U32AT(PTRAT(A, 0x20), 4);
        unsigned short recFlags = U16AT(rec, 4);
        fn_800F9960(A, ob);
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
        if (fn_800858BC(ob) != fn_800858D8(ob)) {
            MTH_tt_TrMatrix inv;
            MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)fn_8006D108((void*)fn_800858D8(ob), 1, 1));
            MTH_TrMatrixMul(&D[i], (const MTH_tt_TrMatrix*)fn_8006D108(ob, 1, 1), &inv);
        } else {
            char* P = PTRAT(ob, 0x8);
            void* src = P != 0 ? PTRAT(P, 0xC) : 0;
            if (&D[i] != src) {
                memcpy(&D[i], src, 0x90);
            }
        }
        i++;
    }
    float t = (0.0f == f1) ? f2 : f1;
    ActFade_* F = (ActFade_*)s;
    float tf = (float)(F->frames + 1) / 60.0f;
    if (F->flags & 2) {
        F->cur = t * F->speed + F->start;
        if (F->cur >= tf) {
            F->cur = tf;
        }
    } else {
        F->cur = F->start - t * F->speed;
        if (F->cur <= 0.0f) {
            F->cur = 0.0f;
            F->flags = (unsigned char)(F->flags & ~1);
        }
    }
    float r = F->scale * (F->cur / tf);
    U32AT(A, 0x48) = 1;
    return r;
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
inline __attribute__((always_inline)) char* ActRecAt(char* A, unsigned long i) { return PTRAT(PTRAT(A, 0x20), 0) + i * U32AT(PTRAT(A, 0x20), 4); }
extern "C" void fn_800858F4(void* dst, long count, long arg2, unsigned char arg3, void* arg4, long arg5, long arg6,
                            long arg7, float farg0, long sp8, void* spC) {
    MTH_tt_TrMatrix tmp;
    MTH_tt_TrMatrix res;
    MTH_tt_TrMatrix blend;
    MTH_tt_TrMatrix inv;
    if (dst == 0 || count == 0) {
        return;
    }
    unsigned long rv;
    char* ob;
    unsigned short recFlags;
    long m3, m2, m1;
    unsigned long i;
    long mode;
    MTH_tt_TrMatrix* D = (MTH_tt_TrMatrix*)dst;
    char* A = (char*)arg4;
    mode = spC == 0 ? -1 : (long)U32AT(spC, 0x114);
    i = 0;
    m3 = (arg3 & 0x40) == 0;
    m2 = (arg3 & 0x20) == 0;
    m1 = (arg3 & 0x10) == 0;
    while (i < U32AT(A, 0x30) && count != 0) {
        ob = *(char**)(PTRAT(A, 0x24) + i * U32AT(A, 0x28));
        char* rec = ActRecAt(A, i);
        recFlags = U16AT(rec, 4);
        rv = fn_800F9960(A, ob);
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
            if (arg7 != 0 || sp8 == 0 || !(U16AT(ActRecAt(A, i), 4) & 8)) {
                if (fn_800858BC(ob) != fn_800858D8(ob)) {
                    MTH_TrMatrixMul(&tmp, &D[i], (const MTH_tt_TrMatrix*)fn_8006D108((void*)fn_800858D8(ob), 1, 1));
                    MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)fn_8006D108((void*)fn_800858BC(ob), 1, 1));
                    MTH_TrMatrixMul(&res, &tmp, &inv);
                    ((OBJ*)ob)->SetLocalMatrix(&res);
                } else {
                    ((OBJ*)ob)->SetLocalMatrix(&D[i]);
                }
            }
        } else if (sp8 == 0 || !(U16AT(ActRecAt(A, i), 4) & 8)) {
            if (fn_800858BC(ob) != fn_800858D8(ob)) {
                MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)fn_8006D108((void*)fn_800858D8(ob), 1, 1));
                MTH_TrMatrixMul(&res, (const MTH_tt_TrMatrix*)fn_8006D108(ob, 1, 1), &inv);
            } else {
                char* P = PTRAT(ob, 8);
                void* src = P != 0 ? PTRAT(P, 0xC) : 0;
                if (&res != src) {
                    memcpy(&res, src, 0x90);
                }
            }
            fn_80085184(&blend);
            fn_80085D18(&blend, &res, &D[i], m1, m2, m3, farg0);
            if (fn_800858BC(ob) != fn_800858D8(ob)) {
                MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)fn_8006D108((void*)fn_800858BC(ob), 1, 1));
                MTH_TrMatrixMul(&tmp, &blend, (const MTH_tt_TrMatrix*)fn_8006D108((void*)fn_800858D8(ob), 1, 1));
                MTH_TrMatrixMul(&res, &tmp, &inv);
                ((OBJ*)ob)->SetLocalMatrix(&res);
            } else {
                ((OBJ*)ob)->SetLocalMatrix(&blend);
            }
        }
        if (lbl_8054DE78 != 0) {
            ((OBJ*)ob)->HieComputeGlobalWithLocal();
        }
        i++;
    }
    U32AT(A, 0x48) = 1;
}

// ---- 0x80085D18: blend two 0x90-byte records a and b by t into dst (matrix, position and extra terms) --------------
// The position blend is the inlined paired-single vector blend (same body as fn_800EC5CC):
// t < 0 -> a, t > 1 -> b, else a * (1 - t) + b * t.
extern "C" void fn_80085D18(void* dst, void* aa, void* bb, long m1, long m2, long m3, float t) {
    MTH_tt_Matrix44 rot;
    MTH_tt_Matrix44 out;
    MTH_tt_Matrix44 ma;
    MTH_tt_Matrix44 mb;
    MTH_tt_Vector3 pos;
    if (t <= 0.001f) {
        if (dst != aa) {
            memcpy(dst, aa, 0x90);
        }
        return;
    }
    if (t >= 0.999f) {
        if (dst != bb) {
            memcpy(dst, bb, 0x90);
        }
        return;
    }
    if (m1 != 0) {
        register float* pd = (float*)&pos;
        if (t < 0.0f) {
            register const float* ps = (const float*)((char*)aa + 0x80);
            register float c0, c1;
            asm {
                psq_l c0, 0(ps), 0, 0
                psq_st c0, 0(pd), 0, 0
                psq_l c1, 8(ps), 1, 0
                psq_st c1, 8(pd), 1, 0
            }
        } else if (t > 1.0f) {
            register const float* ps = (const float*)((char*)bb + 0x80);
            register float c0, c1;
            asm {
                psq_l c0, 0(ps), 0, 0
                psq_st c0, 0(pd), 0, 0
                psq_l c1, 8(ps), 1, 0
                psq_st c1, 8(pd), 1, 0
            }
        } else {
            register const float* pa = (const float*)((char*)aa + 0x80);
            register const float* pb = (const float*)((char*)bb + 0x80);
            register float rt = t;
            register float one = 1.0f;
            register float ru, xa, pxa, pxb, zb, sa, za, pr, z;
            asm {
                fsubs ru, one, rt
                psq_l pxa, 0(pa), 0, 0
                lfs xa, 8(pa)
                psq_l pxb, 0(pb), 0, 0
                ps_muls0 sa, pxa, ru
                lfs zb, 8(pb)
                fmuls za, xa, ru
                ps_madds0 pr, pxb, rt, sa
                fmadds z, zb, rt, za
                psq_st pr, 0(pd), 0, 0
            }
            pos.z = z;
        }
    } else {
        register float* pd = (float*)&pos;
        register const float* ps = (const float*)((char*)bb + 0x80);
        register float c0, c1;
        asm {
            psq_l c0, 0(ps), 0, 0
            psq_st c0, 0(pd), 0, 0
            psq_l c1, 8(ps), 1, 0
            psq_st c1, 8(pd), 1, 0
        }
    }
    fn_80085FBC(dst, &pos);

    if (m2 != 0) {
        MTH_Matrix44Blend(&rot, (const MTH_tt_Matrix44*)((char*)aa + 0x40), (const MTH_tt_Matrix44*)((char*)bb + 0x40), t);
    } else {
        fn_80036CC0(&rot, (const MTH_tt_Matrix44*)((char*)bb + 0x40));
    }
    MTH_TrMatrixSetRotation((MTH_tt_TrMatrix*)dst, &rot);

    if (m3 != 0) {
        if ((U32AT(aa, 0x8C) & 1) || (U32AT(bb, 0x8C) & 1)) {
            fn_8003A818(&ma.m[0][0], aa);
            fn_8003A818(&mb.m[0][0], bb);
            out.m[0][0] = fn_80085FD0(ma.m[0][0], mb.m[0][0], t);
            out.m[0][1] = fn_80085FD0(ma.m[0][1], mb.m[0][1], t);
            out.m[0][2] = fn_80085FD0(ma.m[0][2], mb.m[0][2], t);
            out.m[1][0] = fn_80085FD0(ma.m[1][0], mb.m[1][0], t);
            out.m[1][1] = fn_80085FD0(ma.m[1][1], mb.m[1][1], t);
            out.m[1][2] = fn_80085FD0(ma.m[1][2], mb.m[1][2], t);
            out.m[2][0] = fn_80085FD0(ma.m[2][0], mb.m[2][0], t);
            out.m[2][1] = fn_80085FD0(ma.m[2][1], mb.m[2][1], t);
            out.m[2][2] = fn_80085FD0(ma.m[2][2], mb.m[2][2], t);
            fn_80085FF8(dst, &out.m[0][0]);
        }
    } else {
        if (U32AT(bb, 0x8C) & 1) {
            fn_8003A818(&out.m[0][0], bb);
            fn_80085FF8(dst, &out.m[0][0]);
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
