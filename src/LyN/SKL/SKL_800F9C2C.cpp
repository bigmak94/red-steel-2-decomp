// SKL (skeleton) engine functions, 0x800F9C2C-0x800FB588 (packet D0428).
#include "LyN/lyn.h"

struct K3D_GizmosArray;
struct MDF;
struct LOA_tt_Ref;
struct ViD_tt_RayCast;
struct MTH_tt_TrMatrix { char m[0x90]; };
struct K3D_ShadowInstance {
    virtual void vdel(long del);         // slot 0x08
    virtual void vf1(long a);            // slot 0x0C
    char p04[0xC8 - 0x04];
    unsigned long c8;                    // 0xC8: nonzero = shadow resource present
    char pCC[0x04];
    unsigned long d0;                    // 0xD0: bit 0x10000000 = matrix dirty, 0x02000000 = pending
    unsigned long d4;                    // 0xD4: nonzero = has a source
    void SetMatrix(const MTH_tt_TrMatrix* m);
    void DuplicateShadow(const K3D_ShadowInstance& src);
    long b_IsMergeable(const K3D_ShadowInstance* o) const;
};
struct OBJ_Hdr { char p00[0x18]; unsigned long f18; };   // header at OBJ+0x18: flags word at +0x18
struct OBJ {
    virtual void vdel(long del);         // slot 0x08
    virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();  virtual void vf5();
    virtual void vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();  virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(long a);   // slot 0x4C
    unsigned long u4;                    // 0x04: flags (0x08 = wanted)
    void* p8;                            // 0x08: link record (first word tested in fn_800FAA08)
    char pC[0x08];
    unsigned long flags14;               // 0x14: bit 0x00400000 gates ApplyAlways
    OBJ_Hdr* hdr18;                      // 0x18
    char p1C[0x10];
    void* p2c;                           // 0x2C: modifier record array (stride u30)
    unsigned long u30;                   // 0x30: stride of the p2c records
    char p34[0x50];
    void* p84;                           // 0x84: pointer to a record whose first word receives SKL::u18
    char p88[0x1A8 - 0x88];
    K3D_ShadowInstance* sh1A8;           // 0x1A8: shadow instance of this object
    void SetGizmo(K3D_GizmosArray* g, MDF* m);
    long b_RayCast(MTH_tt_Vector3* a, MTH_tt_Vector3* b, ViD_tt_RayCast* rc, float f);
    void SetMatrixInit(const MTH_tt_TrMatrix* m);
    void RestoreMatrixFromInit();
    void ApplyAlways();
    void CleanIfOld(unsigned long t);
    void ReinitPass();
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long start);
};

struct SKL_List { char* base; unsigned long stride; char p8[4]; unsigned long count; };   // list at SKL+0x20
struct SKL_Pool { unsigned long head; unsigned long u4; long count; char* base; };        // record pool
struct SKL_Buf { void* p0; unsigned long u4; unsigned long u8; };
struct SKL_Ent { unsigned short h0; unsigned short h2; void* p4; };                       // 8-byte entry
struct SKL_Arr { char p0[0x0C]; SKL_Ent* base; unsigned long count; };
struct SKL_Ref { char p0[0x28]; struct SKL* c28; };
struct LOA_Ref_ { char p0[4]; unsigned long u4; OBJ* p8; };      // LOA_tt_Ref: +4 u4, +8 object
struct SKL_SubBase { long w0; };
class SKL_Sub : public SKL_SubBase {     // graphic instance bounding volume: vptr at +4, flags at +8; slot 2 (vtable +0x10) takes the box
public:
    virtual void vf0();
    virtual void vf1();
    virtual void SetBox(void* box);
    unsigned long u8;
};
struct SKL_Wrap { char p0[4]; SKL_Sub* x4; };
struct MTH_tt_Box;
struct SKL_PoolSet { SKL_Pool** p0; unsigned long u4; unsigned long u8; unsigned long uC; unsigned long u10; };
template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long capacity;   // 0x04
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
        inline PoolHeader(T* buf, unsigned long cnt);       // builds the free list 0, 1, .., cnt-1, -1
        static void* operator new(unsigned long, void* p) { return p; }
        inline bool b_FreeItem(T* p);                       // false when p is not in this page
    };
    PoolHeader** pages;       // 0x00
    unsigned long count;      // 0x04
    unsigned long capacity;   // 0x08
    unsigned long perPage;    // 0x0C
    unsigned long align;      // 0x10
    inline T* po_Alloc();     // operator new of the pooled class
    inline void FreeItem(T* p);   // operator delete of the pooled class
};

struct SKL {
    virtual void vdel(long del);         // slot 0x08
    virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();  virtual void vf5();
    virtual void vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();  virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(long a);   // slot 0x4C
    unsigned long u4;                    // 0x04: flags (0x20000 set by p_Callback_LoadSKL, 0x3 when h0E < 2)
    unsigned short h8;                   // 0x08: level count (LOA callback)
    unsigned short hA;                   // 0x0A
    char pC[0x02];
    unsigned short hE;                   // 0x0E
    char p10[0x08];
    void* p18;                           // 0x18: object handle passed to fn_8006D108
    char p1c[0x04];
    SKL_List* p20;                       // 0x20: list of OBJ slots (nonzero = present)
    char* p24;                           // 0x24: OBJ* slots, byte stride u28
    unsigned long u28;                   // 0x28: stride in bytes
    char p2c[0x04];
    unsigned long u30;                   // 0x30: slot count
    char p34[0x04];
    unsigned long u38;                   // 0x38: flag, calls fn_80161398 when set
    void* p3c;                           // 0x3C: byte arrays, set to 0xFF by fn_800FA860
    void* p40;
    void* p44;
    unsigned long u48;                   // 0x48: flag, reset by fn_800FA7F4 / set by fn_800FA860
    unsigned short u4c;                  // 0x4C: channel count (highest channel + 1)
    char p4e[0x02];
    void* p50;                           // 0x50: channel table (OBJ* per channel)
    void* p54;                           // 0x54: channel table (slot index per channel)
    char p58[0x14];
    unsigned long u6C;                   // 0x6C
    unsigned long u70;                   // 0x70: result of fn_800FA6C4 / fn_800FA750
    unsigned char b74[5];                // 0x74: per-level bytes (indexed 1..4)
    char p79[0x03];
    void* p7c[5];                        // 0x7C: per-level pointers (indexed 0..4)
    unsigned char b90;                   // 0x90
    char p91[0x03];
    void* p94;                           // 0x94: wrapper with the box loader hook (see p_Callback_LoadSKL)
    void* p98;                           // 0x98: K3D_ShadowInstance* (see fn_800FA548)
    void* p9c;                           // 0x9C: per-skeleton data block (matrices)

    void AfterLoading();
    long Load(OBJ* o, unsigned long u, void** pp);
    static void* p_Callback_LoadSKL(LOA_tt_Ref* r);
};

extern char lbl_804A807C[0x480];         // engine heap
extern long lbl_8054DE40;                // enable flag
extern "C" void* fn_80040610(void* heap, void* p, unsigned long size, unsigned long align);
extern "C" void fn_800F9C2C(SKL* s);
extern "C" void fn_80161398(SKL* s);
extern "C" OBJ* fn_800F9134(SKL* s);
extern "C" void fn_801208C0(void* p);
extern "C" void fn_800312A4(unsigned long, void**, void* (*)(LOA_tt_Ref*), OBJ*, long);
extern "C" void memset_generic(void* p, int c, unsigned long n);
void MEM_M_PushExt(unsigned long);
void MEM_M_PopExt();

void MTH_TrMatrixInvert(MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*);
void MTH_TrMatrixMul(MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*);
long i32_Limit(long, long, long);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_8006D108(void* key, long a, long b);
extern long lbl_8054DD80;
extern "C" unsigned char* fn_8003101C(void* loader, void* ref, void* out, long b, long c, long d);
extern "C" SKL* fn_800F8644(OBJ* o, long k);
extern "C" long fn_801216E8(SKL* s, unsigned char* cur, unsigned long u4);
extern "C" void fn_801217E8(SKL* s, unsigned long u4);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long a, long b);
extern "C" void* fn_801201B4(LOA_tt_Ref* r);
extern "C" void* fn_800400DC(void* heap, unsigned long size, long flag);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80025B18(void* reg, unsigned long key, void* cb);
extern char lbl_804B2904[];
extern "C" void fn_800FB870();
extern "C" void fn_800FB954();
extern "C" void fn_800FBA24();
extern "C" void fn_800FBCF4();
extern "C" void fn_800FBE18();
extern "C" void fn_800FBBD0();
extern "C" void fn_800FC198();
extern "C" void fn_800FBEF0();
extern "C" void fn_800FBFC0();
extern "C" void fn_800FC08C();
extern "C" void fn_800FBDDC();
extern "C" void fn_800FB76C();
extern "C" void fn_800FB60C();
unsigned char* MTH_pu8_LoadBoxFromBuffer(MTH_tt_Box* b, unsigned char* p);
extern float lbl_8054F060;               // 0.0f
extern float lbl_8054F078;               // 1.0f
extern "C" void fn_80025170(void* p);
extern "C" void fn_800F8FA0(SKL* s);
extern "C" void fn_800FA17C(SKL* s, OBJ* o, long a);
extern "C" char* fn_800FA484(SKL_Pool* p);
extern "C" long fn_800FA4C4(SKL_Buf* b, unsigned long n);
extern "C" char* fn_80007368(void* heap);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long off);
extern "C" void fn_80025230(void* p, void** pp);
extern "C" void* fn_802656CC(void* p, long flag);
extern SKL_PoolSet* lbl_8054DE44;        // shadow pool set
extern SKL_PoolSet* lbl_8054DE48;        // K3D_BasicGraphicInstance pool set (records of 0xB8)
extern char lbl_8044CBB8[];
extern "C" void* __dt__19K3D_GraphicInstanceFv(void* self, short flag);
extern "C" void fn_800068C0(char* msg, ...);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_800F8B4C(void* pool, long idx);
struct K3D_BasicGraphicInstance { virtual void vdel(long del); };   // 0xB8 pool record; vptr at +0 while live

// Rebuilds the per-skeleton matrix block (s->p9c): header shorts, copy of the object matrix, its inverse,
// then one 4x4 transform per visible level (object matrix x inverse, translation row, 0/1 last column).
// NONMATCHING: 99% saved registers of the block pointer (dv) and the loop bound (n) are swapped (logic verified)
extern "C" void fn_800F9C2C(SKL* s) {
    ((unsigned short*)s->p9c)[0] = 3;
    ((unsigned short*)s->p9c)[1] = 3;
    void* mat = fn_8006D108(s->p18, 1, 1);
    if ((char*)s->p9c + 8 != mat) memcpy((char*)s->p9c + 8, mat, 0x90);
    MTH_TrMatrixInvert((MTH_tt_TrMatrix*)((char*)s->p9c + 0x98), (const MTH_tt_TrMatrix*)((char*)s->p9c + 8));
    float* dv;
    unsigned long n;
    float* x;
    unsigned long i;
    n = i32_Limit(s->u30 - 1, 0, 0x100);
    dv = (float*)s->p9c;
    for (i = 0; i < n; i++) {
        void* o = *(void**)(s->p24 + (i + 1) * s->u28);
        if (o) {
            unsigned char* a = *(unsigned char**)((char*)s->p9c + 0x228);
            char* b = *(char**)((char*)s->p9c + 0x22C);
            x = (float*)(b + (a[i] << 6));
            float* m = (float*)fn_8006D108(o, 1, 1);
            x[0] = m[2] * dv[0x2E] + (m[0] * dv[0x26] + m[1] * dv[0x2A]);
            x[1] = m[2] * dv[0x2F] + (m[0] * dv[0x27] + m[1] * dv[0x2B]);
            x[2] = m[2] * dv[0x30] + (m[0] * dv[0x28] + m[1] * dv[0x2C]);
            x[4] = m[6] * dv[0x2E] + (m[4] * dv[0x26] + m[5] * dv[0x2A]);
            x[5] = m[6] * dv[0x2F] + (m[4] * dv[0x27] + m[5] * dv[0x2B]);
            x[6] = m[6] * dv[0x30] + (m[4] * dv[0x28] + m[5] * dv[0x2C]);
            x[8] = m[10] * dv[0x2E] + (m[8] * dv[0x26] + m[9] * dv[0x2A]);
            x[9] = m[10] * dv[0x2F] + (m[8] * dv[0x27] + m[9] * dv[0x2B]);
            x[10] = m[10] * dv[0x30] + (m[8] * dv[0x28] + m[9] * dv[0x2C]);
            x[12] = dv[0x46] + (dv[0x2E] * m[0x22] + (dv[0x26] * m[0x20] + dv[0x2A] * m[0x21]));
            x[13] = dv[0x47] + (dv[0x2F] * m[0x22] + (dv[0x27] * m[0x20] + dv[0x2B] * m[0x21]));
            x[14] = dv[0x48] + (dv[0x30] * m[0x22] + (dv[0x28] * m[0x20] + dv[0x2C] * m[0x21]));
            x[3] = 0.0f;
            x[7] = 0.0f;
            x[11] = 0.0f;
            x[15] = 1.0f;
        }
    }
}

extern "C" void fn_800F9F58(SKL* s) {
    unsigned long n = s->u30;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* o = *(OBJ**)(s->p24 + i * s->u28);
        if (o) o->SetGizmo((K3D_GizmosArray*)s->p9c, 0);
    }
}

extern "C" void fn_800F9FBC(SKL* s) {
    if (!s->p20) return;
    if (s->p20) {
        if (s->u38) fn_80161398(s);
        fn_800F9C2C(s);
        unsigned long i = 0;
        unsigned long n = s->u30;
        for (; i < n; i++) {
            OBJ* o = *(OBJ**)(s->p24 + i * s->u28);
            if (o && (o->flags14 & 0x00400000)) o->ApplyAlways();
        }
    }
}

// Walks every slot's type-3 modifier records (calls fn_800FA17C for each), then the shadow bookkeeping:
// fn_800F8FA0 when the shadow has no resource, else shadow->vf1(0), and s->vf17(0) when the shadow was new.
extern "C" void fn_800FA050(SKL* s, long arg1) {
    void* sh0 = s->p98;
    unsigned long wasNull = (sh0 == 0);
    OBJ* o;
    unsigned long i, idx;
    unsigned long n = s->u30;
    if (sh0 != 0) fn_80025170((char*)sh0 + 0xBC);
    for (i = 0; i < n; i++) {
        o = *(OBJ**)(s->p24 + i * s->u28);
        if (o) {
            idx = o->u32_ModifierFindByType(3, 0xFFFFFFFF);
            while (idx != 0xFFFFFFFF) {
                fn_800FA17C(s, *(OBJ**)((char*)o->p2c + idx * o->u30), arg1);
                idx = o->u32_ModifierFindByType(3, idx);
            }
        }
    }
    K3D_ShadowInstance* x = (K3D_ShadowInstance*)s->p98;
    if (x) {
        if (x->c8 == 0) {
            fn_800F8FA0(s);
            return;
        }
        x->vf1(0);
        if (wasNull && arg1 != 0) s->vf17(0);
    }
}

// TOOdynpool<T>::po_Alloc (the pooled class's operator new): an item from the first page with a free one, otherwise
// a new page (header padded to the pool alignment + perPage items) on the K3D heap, its PoolHeader constructed in
// place (free list 0, 1, .., n-1, -1) and appended to the page vector (grow x1.5+4, at most x2, at least 4).
// The original nests inline functions (heap wrapper, PoolHeader constructor in po_Alloc, po_Alloc in operator new);
// CodeWarrior inlines nested functions with branches/loops only inside an always_inline region, which covers the
// helpers and their caller. Locals are declared up front in the order the allocator needs; the constructor's
// first argument is the named local `buf` (an argument held in a named local of po_Alloc gives the original
// argument registers, r4 = buf / r5 = n). Same text in every unit (math_8025C6F0.cpp form): shared-header material.
#pragma push
#pragma always_inline on
inline void* K3D_HeapAlloc(void* heap, unsigned long size, unsigned long align) {
    return fn_800401B0(heap, size, align, *(unsigned long*)((char*)fn_80007368(heap) + 0x24));
}
template <> inline TOOdynpool<K3D_ShadowInstance>::PoolHeader::PoolHeader(K3D_ShadowInstance* buf, unsigned long cnt) {
    unsigned long k;
    char* it;
    freeHead = 0;
    capacity = cnt;
    used = 0;
    if (buf != 0) {
        items = (char*)buf;
    } else {
        items = (char*)(this + 1);
    }
    it = items;
    for (k = 0; k < cnt - 1; k++) {
        *(unsigned long*)it = k + 1;
        it += 0x158;
    }
    *(long*)it = -1;
}
template <> inline K3D_ShadowInstance* TOOdynpool<K3D_ShadowInstance>::po_Alloc() {
    unsigned long al;
    unsigned long hdr;
    void* page;
    unsigned long size;
    unsigned long c;
    unsigned long i;
    unsigned long rem;
    K3D_ShadowInstance* buf;
    PoolHeader* ph;
    unsigned long last;
    for (i = 0; i < count; i++) {
        K3D_ShadowInstance* p = (K3D_ShadowInstance*)fn_800FA484((SKL_Pool*)pages[i]);
        if (p != 0) {
            return p;
        }
    }
    al = align;
    rem = 0x10 % al;
    hdr = ((rem != 0) ? al - rem : 0) + 0x10;
    size = hdr + perPage * 0x158;
    page = K3D_HeapAlloc(lbl_804A807C, size, al);
    ph = new (page) PoolHeader(buf = (K3D_ShadowInstance*)((char*)page + hdr), perPage);
    long ok;
    if (pages == 0 || count == capacity) {
        unsigned long want = (capacity * 3) / 2 + 4;
        if (want > capacity * 2) {
            want = capacity * 2;
        }
        if (want < 4) {
            want = 4;
        }
        ok = fn_800FA4C4((SKL_Buf*)this, want);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pages[count] = ph;
        c = count + 1;
        if (c > capacity) {
            fn_800FA4C4((SKL_Buf*)this, c);
        }
        count = c;
    }
    last = count - 1;
    return (K3D_ShadowInstance*)fn_800FA484((SKL_Pool*)pages[last]);
}
// K3D_ShadowInstance::operator new: the shadow pool at lbl_8054DE44 (0x158-byte records).
inline char* K3D_NewShadowInstance() {
    return (char*)((TOOdynpool<K3D_ShadowInstance>*)lbl_8054DE44)->po_Alloc();
}

// Shadow attach for one object (its sh1A8 shadow): reuses or allocates the skeleton's shadow from the pool set,
// then sets or clears the pending bit 0x02000000 on the object shadow and notifies the object (vf17) when asked.
extern "C" void fn_800FA17C(SKL* s, OBJ* o, long arg2) {
    K3D_ShadowInstance* sh = o->sh1A8;
    if (sh == 0) return;
    unsigned long r28 = 0;
    if ((o->hdr18->f18 & 0x800) && (o->u4 & 8) && (sh->d0 & 0x40000) && (sh->d4 != 0)) {
        K3D_ShadowInstance* cur = (K3D_ShadowInstance*)s->p98;
        if (cur != 0) {
            r28 = 0;
            if (cur->c8 == 0 || cur->b_IsMergeable(sh)) r28 = 1;
        } else {
            r28 = 1;
            char* got = K3D_NewShadowInstance();
            if (got != 0) got = (char*)fn_802656CC(got, 0);
            s->p98 = got;
        }
    }
    if (r28 != 0) {
        void* sp8 = sh;
        if (((K3D_ShadowInstance*)s->p98)->c8 == 0) ((K3D_ShadowInstance*)s->p98)->DuplicateShadow(*sh);
        fn_80025230((char*)s->p98 + 0xBC, &sp8);
        sh->d0 &= ~0x02000000;
        if (arg2 != 0) o->vf17(0);
    } else {
        sh->d0 |= 0x02000000;
        if (arg2 != 0) o->vf17(0);
    }
}
#pragma pop

extern "C" char* fn_800FA484(SKL_Pool* p) {
    if (p->head == 0xFFFFFFFF) return 0;
    char* e = p->base + p->head * 0x158;
    p->head = *(unsigned long*)e;
    p->count = p->count + 1;
    return e;
}

extern "C" long fn_800FA4C4(SKL_Buf* b, unsigned long n) {
    if (n != b->u8) {
        if (b->u4 > n) b->u4 = n;
        void* r = fn_80040610(lbl_804A807C, b->p0, n * 4, 0x10);
        if (n != 0 && r == 0) return 0;
        b->p0 = r;
        b->u8 = n;
    }
    return 1;
}

extern "C" void* fn_8006D108(void* o, long a, long b);

extern "C" void fn_800FA548(SKL* s, long flag) {
    if (s->p98) {
        K3D_ShadowInstance* x = (K3D_ShadowInstance*)s->p98;
        if (flag != 0) {
            if (!(x->d0 & 0x10000000)) {
                x->d0 |= 0x10000000;
                ((K3D_ShadowInstance*)s->p98)->SetMatrix((const MTH_tt_TrMatrix*)fn_8006D108(s->p18, 1, 1));
                return;
            }
        }
        if (flag == 0) {
            if (x->d0 & 0x10000000) {
                x->d0 &= ~0x10000000;
                ((K3D_ShadowInstance*)s->p98)->SetMatrix((const MTH_tt_TrMatrix*)fn_8006D108(s->p18, 1, 1));
            }
        }
    }
}

extern "C" void fn_800FA5F8(SKL* s, unsigned long t) {
    if (s->p20) {
        for (unsigned long i = 0; i < s->p20->count; i++) {
            char* e = s->p20->base + i * s->p20->stride;
            if (e && *(OBJ**)e) (*(OBJ**)e)->CleanIfOld(t);
        }
    }
}

extern "C" void fn_800FA678(SKL* s) {
    unsigned long n = s->u30;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* o = *(OBJ**)(s->p24 + i * s->u28);
        if (o && o->p84) *(void**)o->p84 = s->p18;
    }
}

// Walks the level bytes b74[] downward while b90 < b74[r], flagging p7c[r] with bit 0x80000000 when p7c[0] is set.
extern "C" unsigned long fn_800FA6C4(SKL* s) {
    unsigned long r = 4;
    if (lbl_8054DE40 != 0) {
        if (s->p7c[0] != 0) {
            while (r != 0 && s->b90 < s->b74[r]) {
                unsigned long* q = (unsigned long*)s->p7c[r];
                q[1] |= 0x80000000;
                r--;
            }
        } else {
            while (r != 0 && s->b90 < s->b74[r]) r--;
        }
    }
    return r;
}

extern "C" void fn_800FA750(SKL* s, SKL_Arr* p) {
    s->u70 = fn_800FA6C4(s);
    if (s->u70 == 4) return;
    if (p == 0) return;
    for (unsigned long i = 0; i < p->count; i++) {
        SKL_Ent* e = p->base + i;
        if (e->h0 == 0) {
            SKL* c = ((SKL_Ref*)e->p4)->c28;
            if (c) {
                unsigned long r = fn_800FA6C4(c);
                if (r > s->u70) {
                    s->u70 = r;
                    if (r == 4) return;
                }
            }
        }
    }
}

extern "C" void fn_800FA7F4(SKL* s) {
    unsigned long n = (s->u30 >> 3) + 1;
    memset_generic(s->p3c, 0, n);
    memset_generic(s->p40, 0, n);
    memset_generic(s->p44, 0, n);
    s->u48 = 0;
}

// NONMATCHING: 96% operand order of the stbx stores (base/index registers)
extern "C" void fn_800FA860(SKL* s) {
    unsigned long n = (s->u30 >> 3) + 1;
    for (unsigned long i = 0; i < n; i++) {
        ((unsigned char*)s->p3c)[i] = 0xFF;
        ((unsigned char*)s->p40)[i] = 0xFF;
        ((unsigned char*)s->p44)[i] = 0xFF;
    }
    s->u48 = 1;
}

// Bit test/set/clear for slot idx in the three per-skeleton byte arrays (flags 1: p3c, 2: p40, 4: p44):
// mode 1 sets, mode 2 clears, other modes only read. Returns the OR of the tested bits.
extern "C" long fn_800FA8AC(SKL* s, unsigned long idx, long flags, unsigned long mode) {
    if (idx == 0xFFFFFFFF) return 0;
    long r = 0;
    unsigned long bit = idx & 7;
    unsigned long byte = idx >> 3;
    if (flags & 1) {
        unsigned char* a = (unsigned char*)s->p3c;
        if (mode == 1) { unsigned char c = a[byte]; a[byte] = (unsigned char)(c | (1 << bit)); }
        else if (mode == 2) a[byte] = (unsigned char)(a[byte] & ~(1 << bit));
        { unsigned char c = a[byte]; r = c & (1 << bit); }
    }
    if (flags & 2) {
        unsigned char* a = (unsigned char*)s->p40;
        if (mode == 1) { unsigned char c = a[byte]; a[byte] = (unsigned char)(c | (1 << bit)); }
        else if (mode == 2) a[byte] = (unsigned char)(a[byte] & ~(1 << bit));
        { unsigned char c = a[byte]; r |= c & (1 << bit); }
    }
    if (flags & 4) {
        unsigned char* a = (unsigned char*)s->p44;
        if (mode == 1) { unsigned char c = a[byte]; a[byte] = (unsigned char)(c | (1 << bit)); }
        else if (mode == 2) a[byte] = (unsigned char)(a[byte] & ~(1 << bit));
        { unsigned char c = a[byte]; r |= c & (1 << bit); }
    }
    return r;
}


// Recomputes each slot's matrix relative to the key object (key, or the first list entry when 0) and pushes it
// into the slot with SetMatrixInit / RestoreMatrixFromInit. Entries that carry a link record get the composed matrix.
// NONMATCHING: 98% saved registers of n/i/key/m are rotated against the target (logic verified)
extern "C" void fn_800FAA08(SKL* s, MTH_tt_TrMatrix* m, void* key, OBJ* o) {
    unsigned long n = s->u30;
    if (n == 0) return;
    OBJ* r26 = o;
    if (o == 0) r26 = *(OBJ**)s->p24;
    if (r26 != 0) {
        r26->SetMatrixInit(m);
        r26->RestoreMatrixFromInit();
        if (n == 1) return;
    }
    if (key == 0) key = *(void**)s->p20->base;
    MTH_tt_TrMatrix inv;
    MTH_tt_TrMatrix t1;
    MTH_tt_TrMatrix t2;
    MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)fn_8006D108(key, 1, 1));
    for (unsigned long i = 0; i < n; i++) {
        SKL_List* L = s->p20;
        OBJ* e = *(OBJ**)(L->base + i * L->stride);
        if (e != 0 && (void*)e != key) {
            void* q = e->p8;
            if (q == 0 || *(unsigned long*)q == 0) {
                MTH_TrMatrixMul(&t1, (const MTH_tt_TrMatrix*)fn_8006D108(e, 1, 1), &inv);
                MTH_TrMatrixMul(&t2, &t1, m);
                OBJ* slot = *(OBJ**)(s->p24 + i * s->u28);
                if (slot != 0) {
                    slot->SetMatrixInit(&t2);
                    slot->RestoreMatrixFromInit();
                }
            } else {
                OBJ* slot = *(OBJ**)(s->p24 + i * s->u28);
                if (slot != 0) slot->RestoreMatrixFromInit();
            }
        }
    }
}

extern "C" void fn_800FAB74() {}

extern "C" void fn_800FAB78() {}

// Deleting destructor of K3D_BasicGraphicInstance: returns the record to its pool (lbl_8054DE48, 0xB8 records):
// K3D_BasicGraphicInstance::operator delete = TOOdynpool<K3D_BasicGraphicInstance>::FreeItem.
// TOOdynpool<T>::FreeItem (the pool's free, "[TOOdynpool]ERR1002" when the pointer is in no page) calls the page's
// own free (PoolHeader::b_FreeItem: sorted index free-list insert): two nested inline member functions, inlined only
// inside an always_inline region (as in TOO_80265660.cpp). Locals are declared up front in the allocator's order.
#pragma push
#pragma always_inline on
template <> inline bool TOOdynpool<K3D_BasicGraphicInstance>::PoolHeader::b_FreeItem(K3D_BasicGraphicInstance* p) {
    unsigned long head;
    unsigned long prev;
    unsigned long cur;
    unsigned long idx;
    idx = (unsigned long)((char*)p - items) / 0xB8u;
    if (idx < capacity) {
        head = freeHead;
        if (head == -1UL || idx < head) {
            *(unsigned long*)(items + idx * 0xB8) = head;
            freeHead = idx;
        } else {
            prev = head;
            cur = *(unsigned long*)(items + head * 0xB8);
            while (cur != -1UL && cur < idx) {
                prev = cur;
                cur = *(unsigned long*)(items + cur * 0xB8);
            }
            *(unsigned long*)(items + prev * 0xB8) = idx;
            *(unsigned long*)(items + idx * 0xB8) = cur;
        }
        used = used - 1;
        return true;
    }
    return false;
}
template <> inline void TOOdynpool<K3D_BasicGraphicInstance>::FreeItem(K3D_BasicGraphicInstance* p) {
    TOOdynpool<K3D_BasicGraphicInstance>* list;
    unsigned long i;
    PoolHeader* pg2;
    unsigned long fh;
    unsigned long j;
    unsigned long off;
    unsigned long last;
    PoolHeader* pg;
    bool freed;
    i = 0;
    list = this;
    while (i < list->count) {
        pg = list->pages[i];
        freed = pg->b_FreeItem(p);
        if (freed) {
            if (pg->used != 0) {
                return;
            }
            pg2 = list->pages[i];
            if (pg2 != 0 && pg2->used != 0) {
                fh = pg2->freeHead;
                j = 0;
                off = 0;
                while (j < pg2->capacity) {
                    if (fh == -1UL || j < fh) {
                        ((K3D_BasicGraphicInstance*)(pg2->items + off))->vdel(-1);
                    } else {
                        fh = *(unsigned long*)(pg2->items + fh * 0xB8);
                    }
                    j++;
                    off += 0xB8;
                }
                pg2->freeHead = 0;
                pg2->used = 0;
            }
            fn_800403C4(lbl_804A807C, list->pages[i]);
            last = list->count - 1;
            if (i != last) {
                memcpy(&list->pages[i], &list->pages[last], 4);
            }
            fn_800F8B4C(list, list->count - 1);
            return;
        } else {
            i++;
        }
    }
    fn_800068C0(lbl_8044CBB8);
}
extern "C" void* __dt__24K3D_BasicGraphicInstanceFv(void* self, short del) {
    if (self != 0) {
        __dt__19K3D_GraphicInstanceFv(self, 0);
        if (del > 0) {
            TOOdynpool<K3D_BasicGraphicInstance>* pool = (TOOdynpool<K3D_BasicGraphicInstance>*)lbl_8054DE48;
            pool->FreeItem((K3D_BasicGraphicInstance*)self);
        }
    }
    return self;
}
#pragma pop

// LOA callback for a skeleton load: reads the skeleton block from the loader cursor, fills the header fields,
// the box and the per-level bytes; returns the skeleton, or 0 when the load fails.
void* SKL::p_Callback_LoadSKL(LOA_tt_Ref* r) {
    LOA_Ref_* ref = (LOA_Ref_*)r;
    MEM_M_PushExt(1);
    unsigned char* spC;
    unsigned long sp8;
    spC = fn_8003101C((void*)lbl_8054DD80, r, &sp8, 0, 0, -1);
    if (spC == 0) {
        MEM_M_PopExt();
        return 0;
    }
    SKL* r31 = fn_800F8644(ref->p8, 0);
    spC = (unsigned char*)fn_801216E8(r31, spC, ref->u4);
    if (spC == 0) {
        if (r31 != 0) r31->vdel(1);
        return 0;
    }
    if (r31->hE < 2) r31->u4 |= 3;
    unsigned long u4o = r31->u4;
    r31->u4 = (u4o & 0xFFFF & ~0x80000) | (u4o & 0x80000);
    r31->u4 |= 0x20000;
    unsigned long h = fn_8002CCDC(&spC, 2, 0, 0);
    if (h != 0) {
        OBJ* p = ref->p8;
        void* v6 = p != 0 ? *(void**)((char*)p + 0x80) : 0;
        fn_800312A4(h, (void**)((char*)r31 + 0x20), &fn_801201B4, (OBJ*)v6, 0);
    }
    if (r31->h8 > 1) {
        char sp10[0x24];
        SKL_Wrap* w = (SKL_Wrap*)r31->p94;
        SKL_Sub* r27 = w->x4;
        spC = MTH_pu8_LoadBoxFromBuffer((MTH_tt_Box*)sp10, spC);
        r27->u8 |= 0x10000;
        r27->SetBox(sp10);
    }
    if (r31->h8 > 2) {
        r31->u6C = fn_8002CCDC(&spC, 2, 0, 0);
        unsigned long cnt = fn_8002CCDC(&spC, 2, 0, 0);
        for (unsigned long i = 0; i < cnt; i++) {
            r31->b74[i] = (unsigned char)fn_8002CCDC(&spC, 2, 0, 0);
            r31->p7c[i] = 0;
        }
    }
    fn_801217E8(r31, ref->u4);
    MEM_M_PopExt();
    return r31;
}

long SKL::Load(OBJ* o, unsigned long u, void** pp) {
    MEM_M_PushExt(1);
    fn_800312A4(u, pp, &SKL::p_Callback_LoadSKL, o, 0);
    MEM_M_PopExt();
    return 1;
}

// Rebuilds the channel tables from the list (p20): p50[channel] = entry object, p54[channel] = matching slot index.
extern "C" void fn_800FAFFC(SKL* s) {
    fn_800403C4(lbl_804A807C, s->p50);
    s->u4c = 0;
    s->p50 = 0;
    fn_800403C4(lbl_804A807C, s->p54);
    s->p54 = 0;
    unsigned long n = s->p20->count;
    if (n != 0) {
        s->u4c = 1;
        for (unsigned long i = 0; i < n; i++) {
            unsigned short idx = *(unsigned short*)(s->p20->base + i * s->p20->stride + 8);
            if (idx >= s->u4c) s->u4c = idx + 1;
        }
        s->p50 = fn_800400DC(lbl_804A807C, s->u4c * 4, 1);
        memset(s->p50, 0, s->u4c * 4);
        for (unsigned long i = 0; i < n; i++) {
            char* e = s->p20->base + i * s->p20->stride;
            ((void**)s->p50)[*(unsigned short*)(e + 8)] = *(void**)e;
        }
        s->p54 = fn_800400DC(lbl_804A807C, s->u4c * 4, 1);
        memset_generic(s->p54, -1, s->u4c * 4);
        for (unsigned long i = 0; i < s->u4c; i++) {
            unsigned long k;
            void* r8 = ((void**)s->p50)[i];
            if (r8 != 0) {
                k = 0;
                for (; k < n; k++) {
                    void* o = *(void**)(s->p20->base + k * s->p20->stride);
                    if (o != 0 && o == r8) break;
                }
                ((void**)s->p50)[i] = *(void**)(s->p24 + k * s->u28);
            }
        }
    }
}

// Ray test against every live slot (skipping flag 0x10000 objects): returns 1 on a hit, stopping early when the
// ray record's bit 1 (+0x2C) is set. The R4 signature carries a trailing float, but in RS2 neither this function
// nor OBJ::b_RayCast reads it: f1 is never set or saved (OBJ_8011341C forwards it the same way), so the call goes
// through the R4-mangled symbol declared without the float.
extern "C" long b_RayCast__3OBJFP14MTH_tt_Vector3P14MTH_tt_Vector3P14ViD_tt_RayCastf(OBJ* o, MTH_tt_Vector3* a,
                                                                                    MTH_tt_Vector3* b, ViD_tt_RayCast* rc);
extern "C" long fn_800FB210(SKL* s, MTH_tt_Vector3* a, MTH_tt_Vector3* b, ViD_tt_RayCast* rc) {
    unsigned long i;
    unsigned long n = s->u30;
    long hit = 0;
    for (i = 0; i < n; i++) {
        OBJ* o = *(OBJ**)(s->p24 + i * s->u28);
        if (o != 0 && (o->flags14 & 0x10000) == 0) {
            if (b_RayCast__3OBJFP14MTH_tt_Vector3P14MTH_tt_Vector3P14ViD_tt_RayCastf(o, a, b, rc)) {
                hit = 1;
                if ((*(unsigned long*)((char*)rc + 0x2C) & 1) != 0) break;
            }
        }
    }
    return hit;
}

void SKL::AfterLoading() {
    if (p20) {
        fn_801208C0(p20);
        fn_800F9134(this)->ReinitPass();
    }
}

// Registers the thirteen SKL callbacks with lbl_804B2904: each registration is a 3-word record {handler, key, 0}
// where key = the skeleton's u16 at +0x0A plus a per-handler high-half offset (1, 0xC .. 0x17).
#define SKL_REG_CB(T, FN, K) do { \
        memset(T, 0, 0xC); \
        T[0] = (unsigned long)FN; \
        unsigned long v_ = (unsigned long)s->hA + ((K) << 16); \
        T[1] = v_; \
        fn_80025B18(lbl_804B2904, v_, T); \
    } while (0)
extern "C" void fn_800FB2B8(SKL* s) {
    unsigned long t0[3], t1[3], t2[3], t3[3], t4[3], t5[3], t6[3];
    unsigned long t7[3], t8[3], t9[3], ta[3], tb[3], tc[3], td[3];
    SKL_REG_CB(t0, fn_800FB870, 0x1);
    SKL_REG_CB(t1, fn_800FB954, 0xc);
    SKL_REG_CB(t2, fn_800FBA24, 0xd);
    SKL_REG_CB(t3, fn_800FBCF4, 0xe);
    SKL_REG_CB(t4, fn_800FBE18, 0xf);
    SKL_REG_CB(t5, fn_800FBBD0, 0x10);
    SKL_REG_CB(t6, fn_800FC198, 0x11);
    SKL_REG_CB(t7, fn_800FBEF0, 0x12);
    SKL_REG_CB(t8, fn_800FBFC0, 0x13);
    SKL_REG_CB(t9, fn_800FC08C, 0x14);
    SKL_REG_CB(ta, fn_800FBDDC, 0x15);
    SKL_REG_CB(tb, fn_800FB76C, 0x16);
    SKL_REG_CB(tc, fn_800FB60C, 0x17);
}
