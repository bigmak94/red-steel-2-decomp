// K3D material modifier "coloradjust" at 0x802A39D4-0x802A4650: UniqueNormalArray lookup, the coloradjust
// object (ctor/dtor/Apply/Unapply/AddColor/Destroy/InvalidateAll/po_Duplicate) and its colour table
// TOOhash<K3D_VisualInstance*, tt_OneTemplateColors, 4> (open addressing, mask = bucket count - 1).
// Object layout: +0x00 vptr, +0x04..+0x0F base words, +0x0C ColorSource_* src, +0x10 ColorHash,
// +0x2C applied flag, +0x30 ABGR_ colors[4] (saved originals). Size 0x40.
#include "LyN/lyn.h"

// ---- externs -----------------------------------------------------------------------------------------
extern char lbl_804A807C[0x480];                // K3D heap manager
extern MTH_tt_Vector3 lbl_8042D2C0[];           // unique normal table (255 entries)
extern char lbl_80471590[];                     // base-class vtable of the modifier
extern void* lbl_8054E178;                      // K3D state object (small data)

extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);    // realloc
extern "C" void fn_800403C4(void* heap, void* p);                         // free
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool); // K3D alloc from a pool
extern "C" unsigned long* fn_802CC540(long);
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void fn_80031C30(void* a, void* b);                            // exchange two words
extern "C" void* fn_8022AAD8(void* list, unsigned long index, unsigned long kind, void* ctx);
extern "C" long fn_802A4DC4(void* self, void* inst, unsigned long flags);
extern "C" void* fn_802A3A94(void* p, short del);
extern "C" void SetWorldMatrix__5K3D_SFPC15MTH_tt_TrMatrix(void* k3d, const void* m);
extern "C" void fn_802A3A74(void* self);
extern "C" void fn_802A3B50(void* hash);
extern "C" void* __ct__33K3D_material_modifier_coloradjustFv(void* p);     // the coloradjust ctor (below)
extern "C" void fn_802A4570(char* self, char* obj, char* list, struct IRenderSink_* sink);

// ---- ABGR colour (4 bytes); assignment is an out-of-line operator --------------------------------
struct ABGR_ {
    unsigned long v;
    ABGR_& operator=(const ABGR_& o);
};

// ---- K3D_VisualInstance: only the flags word at +8 is touched here --------------------------------
struct K3D_VisualInstance {
    char pad00[0x08];
    unsigned long f08;
};

// ---- colour source: its 33rd virtual (slot 0x88 = 8 + 4*32) returns a colour pointer ----------------
struct ColorSource_ {
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();  virtual void vf9();  virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual ABGR_* GetColor(unsigned long index, unsigned long mode);       // slot 32 (0x88)
};

// ---- render sink: slot 0x2c = index 9, 0x30 = 10, 0x34 = 11 ---------------------------------------
struct IRenderSink_ {
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void vf8();  virtual void vf9();  virtual void vf10();
    virtual void Visit(unsigned long index, char* item);                    // slot 11 (0x34)
};

// ---- modifier owner: slot 0x20 = index 6 ----------------------------------------------------------
struct IModifier_ {
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();
    virtual void Reinit();                                                  // slot 6 (0x20)
};

// ---- UniqueNormalArray: only the lookup is in this packet ---------------------------------------------
class UniqueNormalArray {
public:
    void* GetCmpNormalArray() const;
    unsigned long GetBestNormalsApproximationIndex(const MTH_tt_Vector3* v) const;
};

// ---- TOOvector {data, count, maxSize} ----------------------------------------------------------------
template <class T, class U, int N>
struct TOOvector {
    T* data;
    unsigned long count;
    unsigned long maxSize;
    ~TOOvector();
    int SetMaxSize(U n);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// ---- TOOhash<K, V, N>: open addressing, 0x1C bytes ---------------------------------------------------
// +0x00 empty key, +0x04 vector of Element (data/count/maxSize), +0x10 element count, +0x14 bits, +0x18 mask.
template <class K, class V, int N>
struct TOOhash {
    struct Element {
        V value;                        // +0x00 (16 bytes)
        K key;                          // +0x10
    };
    K emptyKey;                         // +0x00
    TOOvector<Element, unsigned long, 0> vec;   // +0x04
    unsigned long count;                // +0x10
    unsigned long bits;                 // +0x14
    unsigned long mask;                 // +0x18
    ~TOOhash();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void Create(unsigned long bitCount, K key);
    void Empty();
    template <class KK> unsigned long KeyToIndex(KK key) const;
    template <class KK, class VV> unsigned long bAddElement(KK key, VV value, unsigned long& idx);
    unsigned long GetNextIterator(unsigned long i) const;
};

// ---- modifier base (0x10 bytes): its ctor fn_802A3A74 and dtor fn_802A3A94 are unnamed, so the base
// is a plain struct whose inline ctor calls fn_802A3A74 out of line (the vptr is an explicit member;
// the deleting dtor below calls fn_802A3A94 by hand).
extern char __vt__33K3D_material_modifier_coloradjust[];
struct K3D_material_modifier_base_ {
    void* vptr;                             // +0x00
    unsigned long base04, base08;           // +0x04, +0x08
    K3D_material_modifier_base_() { fn_802A3A74(this); }
};

// ---- the coloradjust modifier -------------------------------------------------------------------------
class K3D_material_modifier_coloradjust : public K3D_material_modifier_base_ {
public:
    struct tt_OneTemplateColors {       // 16 bytes: four colours as raw words
        unsigned long w[4];
    };
    typedef TOOhash<K3D_VisualInstance*, tt_OneTemplateColors, 4> ColorHash;

    K3D_material_modifier_coloradjust();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void Destroy();
    void Apply();
    void Unapply();
    void AddColor(K3D_VisualInstance* inst, ABGR_* colors, unsigned long mode);
    void InvalidateAll();
    K3D_material_modifier_coloradjust* po_Duplicate();

    ColorSource_* src;                      // +0x0C
    ColorHash hash;                         // +0x10
    unsigned long applied;                  // +0x2C
    ABGR_ colors[4];                        // +0x30
};

// ---- 1. GetCmpNormalArray: first word of the object ---------------------------------------------------
extern "C" void* fn_802A39D4(void* self) {
    return *(void**)self;
}

// ---- 2. UniqueNormalArray::GetBestNormalsApproximationIndex ------------------------------------------
unsigned long UniqueNormalArray::GetBestNormalsApproximationIndex(const MTH_tt_Vector3* v) const {
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, v, &lbl_8042D2C0[0]);
    float bestMag = PSVECMag(&d);
    unsigned long best = 0;
    for (unsigned long i = 1; i < 0xff; i++) {
        fn_80010CE0(&d, v, &lbl_8042D2C0[i]);
        float m = PSVECMag(&d);
        if (m < bestMag) {
            bestMag = m;
            best = i;
        }
    }
    return best;
}

// ---- 5. coloradjust constructor (base ctor fn_802A3A74 first, then the vptr) ---------------------------
K3D_material_modifier_coloradjust::K3D_material_modifier_coloradjust() {
    vptr = __vt__33K3D_material_modifier_coloradjust;
    fn_802A3B50(&hash);
    applied = 0;
    hash.Create(4, 0);
    memset(colors, 0, 0x10);
}

// ---- 6. zero the hash words (+4..+0x18) -------------------------------------------------------------
extern "C" void fn_802A3B50(void* p) {
    unsigned long* w = (unsigned long*)p;
    w[1] = 0;
    w[2] = 0;
    w[3] = 0;
    w[4] = 0;
    w[5] = 0;
    w[6] = 0;
}

// ---- 7. TOOvector<Element>::~TOOvector ---------------------------------------------------------------
template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

// ---- 8. TOOvector<Element>::SetMaxSize (elements are 0x14 bytes) ------------------------------------
template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != maxSize) {
        if (count > n) count = n;
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) return 0;
        data = p;
        maxSize = n;
    }
    return 1;
}

// ---- 9. TOOhash::~TOOhash ---------------------------------------------------------------------------
template <class K, class V, int N>
TOOhash<K, V, N>::~TOOhash() {
}   // the member vector is destroyed by the compiler after this body

// ---- 10. TOOhash::Create(bitCount, emptyKey) ----------------------------------------------------------
template <class K, class V, int N>
void TOOhash<K, V, N>::Create(unsigned long bitCount, K key) {
    unsigned long b = 3;
    if (bitCount > 3) b = bitCount;
    unsigned long cap = 1UL << b;
    bits = b;
    mask = cap - 1;
    emptyKey = key;
    if (cap > vec.maxSize) vec.SetMaxSize(cap);
    vec.count = cap;
    Empty();
}

// ---- 11. TOOhash::Empty -----------------------------------------------------------------------------
template <class K, class V, int N>
void TOOhash<K, V, N>::Empty() {
    unsigned long n = vec.count;
    for (unsigned long i = 0; i < n; i++) {
        vec.data[i].key = emptyKey;
    }
    count = 0;
}

// ---- 12. Destroy --------------------------------------------------------------------------------------
void K3D_material_modifier_coloradjust::Destroy() {
    hash.vec.SetMaxSize(0);
    hash.vec.data = 0;
    hash.bits = 0;
    hash.mask = 0;
    hash.count = 0;
}

// ---- 13. Reinit (fn_802A3DA8): clear the hash -----------------------------------------------------------
extern "C" void fn_802A3DA8(K3D_material_modifier_coloradjust* self) {
    self->hash.Empty();
}

// ---- 14. Apply: take the colours of the table entry for the current instance ------------------------
// opt_common_subs off reproduces the target's reload of vec.data inside the probe loop and of e->key after it;
// `ok` declared first gives its register order
#pragma push
#pragma opt_common_subs off
void K3D_material_modifier_coloradjust::Apply() {
    applied = 1;
    K3D_VisualInstance* key = *(K3D_VisualInstance**)((char*)lbl_8054E178 + 0x430);
    unsigned long i = hash.KeyToIndex(key);
    int ok;
    ColorHash::Element* found;
    ColorHash::Element* e = &hash.vec.data[i];
    K3D_VisualInstance* empty = hash.emptyKey;
    while (e->key != empty && e->key != key) {
        i = (i + 1) & hash.mask;
        e = &hash.vec.data[i];
    }
    if (e->key != empty) found = e; else found = 0;
    tt_OneTemplateColors tmp;
    if (found) {
        tmp = found->value;
        ok = 1;
    } else {
        ok = 0;
    }
    if (!ok) {
        applied = 0;
        return;
    }
    for (unsigned long k = 0; k < 4; k++) {
        ABGR_* r = src->GetColor(k, 0xA0001);
        if (r) {
            colors[k] = *r;
            *r = ((ABGR_*)&tmp)[k];
        }
    }
}
#pragma pop

// ---- 15. TOOhash::KeyToIndex (pointer-key hash, masked) -----------------------------------------------
template <class K, class V, int N>
template <class KK>
unsigned long TOOhash<K, V, N>::KeyToIndex(KK key) const {
    unsigned long h = (unsigned long)key;
    h = ~h + (h << 15);
    h ^= h >> 12;
    h += h << 2;
    h ^= h >> 4;
    h = h + (h << 3) + (h << 11);   // = h * 2057
    h ^= h >> 16;
    return mask & h;
}

// ---- 16. Unapply: write the saved colours back into the table entries -------------------------------
void K3D_material_modifier_coloradjust::Unapply() {
    if (applied == 0) return;
    for (unsigned long k = 0; k < 4; k++) {
        ABGR_* r = src->GetColor(k, 0xA0001);
        if (r) {
            *r = colors[k];
        }
    }
}

// ---- 17. AddColor: insert a set of 1..4 colours for an instance (rehash when over 3/4 full) ---------
void K3D_material_modifier_coloradjust::AddColor(K3D_VisualInstance* inst, ABGR_* in, unsigned long mode) {
    if (mode > 4) return;
    tt_OneTemplateColors buf;
    memcpy(&buf, in, mode * 4);
    tt_OneTemplateColors v = buf;
    if (hash.vec.count * 3 < hash.count * 4) {
        ColorHash tmp;
        fn_802A3B50(&tmp);
        tmp.Create(hash.bits + 1, hash.emptyKey);
        unsigned long n = hash.vec.count;
        for (unsigned long i = 0; i < n; i++) {
            ColorHash::Element* e = &hash.vec.data[i];
            if (e->key != hash.emptyKey) {
                unsigned long idx;
                tt_OneTemplateColors val = e->value;
                tmp.bAddElement(e->key, val, idx);
                tmp.count++;
            }
        }
        ColorHash::Element* swp = hash.vec.data;
        hash.vec.data = tmp.vec.data;
        tmp.vec.data = swp;
        fn_80031C30(&hash.vec.count, &tmp.vec.count);
        fn_80031C30(&hash.vec.maxSize, &tmp.vec.maxSize);
        fn_80031C30(&hash.count, &tmp.count);
        fn_80031C30(&hash.bits, &tmp.bits);
        fn_80031C30(&hash.mask, &tmp.mask);
    }
    unsigned long idx;
    if (hash.bAddElement(inst, v, idx)) {
        hash.count++;
    }
}

// ---- 18. TOOhash::bAddElement (insert or overwrite; 1 = new key) ---------------------------------------
template <class K, class V, int N>
template <class KK, class VV>
unsigned long TOOhash<K, V, N>::bAddElement(KK key, VV value, unsigned long& idx) {
    unsigned long i = KeyToIndex(key);
    Element* e = &vec.data[i];
    for (;;) {
        if (e->key == emptyKey) {
            e->key = key;
            e->value.w[0] = value.w[0];
            e->value.w[1] = value.w[1];
            e->value.w[2] = value.w[2];
            e->value.w[3] = value.w[3];
            idx = i;
            return 1;
        }
        if (e->key == key) {
            e->value.w[0] = value.w[0];
            e->value.w[1] = value.w[1];
            e->value.w[2] = value.w[2];
            e->value.w[3] = value.w[3];
            idx = i;
            return 0;
        }
        i = (i + 1) & mask;
        e = &vec.data[i];
    }
}

// ---- 19. InvalidateAll: clear bit 0x00100000 of the flags of every key ------------------------------
void K3D_material_modifier_coloradjust::InvalidateAll() {
    for (unsigned long i = hash.GetNextIterator(0xFFFFFFFF); i != 0xFFFFFFFF; i = hash.GetNextIterator(i)) {
        K3D_VisualInstance* k = hash.vec.data[i].key;
        k->f08 &= 0xFFEFFFFF;
    }
}

// ---- 20. TOOhash::GetNextIterator (next used slot after i, or -1) ------------------------------------
template <class K, class V, int N>
unsigned long TOOhash<K, V, N>::GetNextIterator(unsigned long i) const {
    for (unsigned long j = i + 1; j < vec.count; j++) {
        if (vec.data[j].key != emptyKey) return j;
    }
    return 0xFFFFFFFF;
}

// ---- 21. po_Duplicate: a fresh modifier allocated from the pool of the current heap slot -------------
// (= new K3D_material_modifier_coloradjust with a class operator new; the ctor is called by its symbol
// because an operator new with a branch is not inlined)
K3D_material_modifier_coloradjust* K3D_material_modifier_coloradjust::po_Duplicate() {
    unsigned long* tab = fn_802CC540(0);
    char* heap = lbl_804A807C;
    void* mem = fn_800400DC(heap, 0x40,
        *(void**)(heap + (tab ? tab[*(unsigned long*)(heap + 0x388)] : 0) * 0x2c + 0x3c));
    K3D_material_modifier_coloradjust* p = (K3D_material_modifier_coloradjust*)mem;
    if (mem != 0) p = (K3D_material_modifier_coloradjust*)__ct__33K3D_material_modifier_coloradjustFv(mem);
    p->hash.Empty();
    return p;
}

// ---- 22. u32_GetType: always 1 ----------------------------------------------------------------------
extern "C" unsigned long fn_802A4384() {
    return 1;
}

// ---- 23. coloradjust destructor (deleting when del > 0): member hash, then the base dtor fn_802A3A94 ---
// Written as the raw deleting-dtor symbol: the base dtor fn_802A3A94 is unnamed and must run after the
// member hash; an inline base dtor would add a second this != 0 test.
extern "C" void* __dt__33K3D_material_modifier_coloradjustFv(K3D_material_modifier_coloradjust* self, short del) {
    if (self != 0) {
        self->hash.~TOOhash();
        fn_802A3A94(self, 0);
        if (del > 0) K3D_material_modifier_coloradjust::operator delete(self);
    }
    return self;
}

// ---- 3. base-class constructor: vptr + three zero words (after its caller: called out of line) -------
extern "C" void fn_802A3A74(void* self) {
    *(void**)self = lbl_80471590;
    ((unsigned long*)self)[1] = 0;
    ((unsigned long*)self)[2] = 0;
    ((unsigned long*)self)[3] = 0;
}

// ---- 4. base-class destructor (after its caller: called out of line) ----------------------------------
extern "C" void* fn_802A3A94(void* p, short del) {
    if (p && del > 0) fn_800403C4(lbl_804A807C, p);
    return p;
}

// ---- 24. fn_802A43F8: bind an instance to the K3D state and run the render callbacks ---------------
// (the volatile read of the root pointer reproduces the target's second load of lbl_8054E178)
extern "C" void fn_802A43F8(char* self, char* obj) {
    if (*(unsigned long*)(self + 0x1d8) == 0) return;
    if (*(unsigned long*)(self + 0x1dc) == 0) return;
    char* m = obj + 0x28;
    *(unsigned long*)((char*)lbl_8054E178 + 0x454) = *(unsigned long*)(obj + 0xc0);
    *(unsigned long*)((char*)lbl_8054E178 + 0x42c) = *(unsigned long*)(obj + 0xbc);
    *(char**)((char*)lbl_8054E178 + 0x440) = m;
    *(unsigned long*)((char*)lbl_8054E178 + 0x418) = *(unsigned long*)(obj + 0xc4);
    SetWorldMatrix__5K3D_SFPC15MTH_tt_TrMatrix(lbl_8054E178, m);
    if (*(unsigned long*)(self + 0x48) == 0) {
        ((IModifier_*)self)->Reinit();
    }
    *(char**)((char*)lbl_8054E178 + 0x430) = obj;
    char* cur;
    char* root2 = *(char* volatile*)&lbl_8054E178;
    cur = *(char**)(root2 + 0x430);
    *(unsigned long*)(root2 + 0x428) = cur ? *(unsigned char*)(cur + 0xcc) : 0;
    *(unsigned long*)((char*)lbl_8054E178 + 0x41c) &= 0xF3F9F7E3;
    unsigned long r29 = obj ? *(unsigned long*)(obj + 0x148) : *(unsigned long*)(self + 0x48);
    if (fn_802A4DC4(self, obj, *(unsigned long*)(self + 0x48)) == 0) return;
    *(unsigned long*)((char*)lbl_8054E178 + 0x19e5c) = r29;
    *(unsigned long*)((char*)lbl_8054E178 + 0x420) = *(unsigned long*)((char*)lbl_8054E178 + 0x424);
    (*(IRenderSink_**)((char*)lbl_8054E178 + 0x104))->vf9();
    fn_802A4570(self, obj, *(char**)((char*)lbl_8054E178 + 0x454), *(IRenderSink_**)((char*)lbl_8054E178 + 0x104));
    (*(IRenderSink_**)((char*)lbl_8054E178 + 0x104))->vf10();
    *(unsigned long*)((char*)lbl_8054E178 + 0x430) = 0;
}

// ---- 25. fn_802A4570: visit the sector-owned entries of a list and notify the sink ------------------
// Visit takes the item as second argument (r5 survives to the vcall); the || return shape gives the target's bne/b END.
extern "C" void fn_802A4570(char* self, char* obj, char* list, IRenderSink_* sink) {
    unsigned long off;
    unsigned long i;
    i = 0;
    off = 0;
    if (list == 0 || *(unsigned short*)(list + 2) == 0) return;
    char* p = *(char**)(self + 0x1d0);
    char* end = *(char**)(self + 0x1d0) + *(unsigned long*)(self + 0x1f0) * 4;
    for (; p < end; i++, off += 0x10, p += 4) {
        unsigned long kind = *(unsigned short*)(p + 2);
        char* item = (char*)fn_8022AAD8(list, i, kind, obj);
        if (item && (*(unsigned long*)(item + 0x18) & *(unsigned long*)((char*)sink + 0x14))) {
            char* tab = *(char**)(*(char**)((char*)lbl_8054E178 + 0x410) + 8);
            if (*(unsigned short*)(tab + off + 6)) {
                sink->Visit(i, item);
            }
        }
    }
}
