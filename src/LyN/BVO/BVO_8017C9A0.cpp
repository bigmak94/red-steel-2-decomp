// BVO: WOL reference iterators, WOL child lists and their iterators (0x8017C9A0-0x8017CFE8), then the TRG
// XMen trail (0x8017D12C-0x8017DF88). Packet D0322, part of a larger TU (BVO_8017C1E4.cpp has the rest).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // engine heap (fn_8001CBD8 / fn_800403C4)
extern void* lbl_8054DD80;                       // world loader (fn_8003101C)
extern void* lbl_8054E194;                       // basic camera (K3D_BasicCamera*)
extern float lbl_8054DBB8;                       // frame step (time delta)
extern char MTH_gt_Matrix44Identity[0x40];
extern char lbl_8044E200[0x20];                  // vtable of the WOL child list (0x14 bytes)
extern char lbl_8044E218[0x20];                  // vtable of the WOL iterator (0x1C bytes)
extern char lbl_8044E1F0[0x10];                  // load callback per reference kind (kinds 2 and 3 used)

extern "C" {
void* fn_8001CBD8(void* heap, unsigned long size);
void fn_800403C4(void* heap, void* p);
void* fn_800404E8(void* heap, void* p, unsigned long size);
long fn_80031E0C(void* p);
unsigned long fn_8003101C(void* loader, void* ref, unsigned long* out, long a, long b, long c);
void fn_800312A4(unsigned long id, void** slot, void* cb, unsigned long ctx, unsigned long flags);
int fn_800068C0(const char* fmt, ...);
void* memset(void* d, int c, unsigned long n);
void* memcpy(void* d, const void* s, unsigned long n);
void memset_generic(void* d, int c, unsigned long n);
char* fn_8006D108(void* desc, long a, long b);
void* fn_802A2B1C(void* p);
void fn_8001594C(MTH_tt_Vector3* v);
void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
void fn_80033584(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);                          // dst = normalised src
void fn_800EC5CC(MTH_tt_Vector3* dst, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float t);
void* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(void* d, const void* s);                   // Vector3 operator=
void* fn_8017C9CC(void* self);
void* fn_8017CCB0(void* self, void* arg);
long fn_8017CFE8(void* self);
}
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScale(MTH_tt_Vector3* dst, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);

#define VEC_AS(d, s) __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((void*)(d), (const void*)(s))

// TOOvector {data, count, maxSize}: 12 bytes. Defined in CFG_800317FC.cpp.
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U maxSize;
    ~TOOvector();
    int SetMaxSize(U n);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// WOL (0x10 bytes, vtable lbl_8044E230): x4 = reference, x8 = entry count, handle = 12-byte entries.
class WOL {
public:
    virtual ~WOL();
    class RefIterator {
    public:
        virtual ~RefIterator();
        static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
        RefIterator& operator++();
        operator int() const;
        WOL* w;                      // +0x04
        unsigned long idx;           // +0x08
    };
    unsigned long x4;
    unsigned long x8;
    void* handle;
};

// Virtual slots used by the WOL list and iterator code: v0 is vtable +0x8, slot k is at +0x8 + 4k.
struct BVOV {
    virtual void v0(long flag);
    virtual void* v1();
    virtual void* v2();
    virtual void* v3();
};

// WOL child list (0x14 bytes, vtable lbl_8044E200): a WOL whose children are loaded into arr.
struct BVOList {
    void* vt;                        // 0x00
    unsigned long x4;                // 0x04 reference copied from the LOA ref
    unsigned long count;             // 0x08
    unsigned long* handle;           // 0x0C 12-byte entries {key, _, kind}
    void** arr;                      // 0x10 loaded children (count slots)
};

struct BVOEntry {
    unsigned long key;               // 0x00
    unsigned long unk04;             // 0x04
    unsigned long kind;              // 0x08 reference kind: 1 none, 2 WOL, 3 WOL child list
};

// Iterator over a BVOList (0x1C bytes, vtable lbl_8044E218). sub = iterator of the current child list.
struct BVOIter {
    void* vt;                                          // 0x00
    BVOList* w;                                        // 0x04
    unsigned long idx;                                 // 0x08
    BVOIter* sub;                                      // 0x0C
    TOOvector<unsigned long, unsigned long, 0> keys;   // 0x10 keys already visited
};

// ---------------------------------------------------------------------------------------------
// WOL::RefIterator (an iterator over the 12-byte entries of a WOL)

WOL::RefIterator& WOL::RefIterator::operator++() {
    idx++;
    return *this;
}

WOL::RefIterator::operator int() const {
    return idx < w->x8;
}

WOL::RefIterator::~RefIterator() {
}

// ---------------------------------------------------------------------------------------------
// WOL child list: loader callback (kind table lbl_8044E1F0) and the list methods

// Loads a WOL child list: header, handle, one child per entry (kinds 2 and 3 load; others report ERR4025).
// NONMATCHING: 95% loop register allocation and the ERR branch layout differ (logic verified)
extern "C" BVOList* fn_8017CB14(void* ref) {
    unsigned long tmp;
    BVOList* obj = (BVOList*)fn_8001CBD8(lbl_804A807C, 0x14);
    if (obj != 0) {
        obj = (BVOList*)fn_8017C9CC(obj);
    }
    obj->x4 = ((unsigned long*)ref)[1];
    fn_8003101C(lbl_8054DD80, ref, &tmp, 0, 0, -1);
    obj->handle = (unsigned long*)fn_8003101C(lbl_8054DD80, ref, &obj->count, 1, 1, -1);
    obj->arr = (void**)fn_8001CBD8(lbl_804A807C, obj->count << 2);
    BVOEntry* e;
    void* cb;
    unsigned long i;
    for (i = 0; i < obj->count; i++) {
        e = (BVOEntry*)((char*)obj->handle + i * 12);
        cb = 0;
        if (e->kind >= 1 && e->kind <= 3) {
            cb = *(void**)(lbl_8044E1F0 + e->kind * 4);
        } else {
            fn_800068C0("[ViD]ERR4025: Key $k%x in world list %x is a reference of an unkown kind.\n", e->key, obj->x4);
        }
        if (cb != 0) {
            fn_800312A4(e->key, &obj->arr[i], cb, 0, 0);
        } else {
            obj->arr[i] = 0;
        }
    }
    return obj;
}

// Constructor of the WOL child list (vtable lbl_8044E200).
extern "C" void* fn_8017C9CC(void* self) {
    BVOList* l = (BVOList*)self;
    l->x4 = 0;
    l->vt = (void*)lbl_8044E200;
    l->count = 0;
    l->handle = 0;
    return self;
}

// b_IsValid: the list has entries.
extern "C" long fn_8017C9EC(void* self) {
    return ((BVOList*)self)->handle != 0;
}

// Destroy: destroys the children (their slot 2), frees the child array and the handle, then deletes self.
// NONMATCHING: 96% register allocation of the child loop differs (logic verified)
extern "C" void fn_8017C9FC(void* self) {
    BVOList* l = (BVOList*)self;
    if (fn_80031E0C(self)) {
        if (l->arr != 0) {
            for (unsigned long i = 0; i < l->count; i++) {
                void* item = l->arr[i];
                if (item != 0) {
                    ((void (*)(void*))(*(void***)item)[4])(item);
                }
            }
            fn_800403C4(lbl_804A807C, l->arr);
        }
        if (l->handle != 0) {
            fn_800403C4(lbl_804A807C, l->handle);
        }
        if (self != 0) {
            ((void (*)(void*, long))(*(void***)self)[2])(self, 1);
        }
    }
}

// Deleting destructor of the list (slot 0).
extern "C" void* fn_8017CAC4(void* self, short flag) {
    if (self != 0 && flag > 0) {
        fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Creates the iterator of a list (slot 3 of the list vtable).
extern "C" void* fn_8017CC68(void* arg) {
    void* p = fn_8001CBD8(lbl_804A807C, 0x1c);
    if (p != 0) {
        p = fn_8017CCB0(p, arg);
    }
    return p;
}

// Constructor of the iterator (vtable lbl_8044E218), positioned on the first valid element.
extern "C" void* fn_8017CCB0(void* self, void* arg) {
    BVOIter* it = (BVOIter*)self;
    it->w = (BVOList*)arg;
    it->idx = 0;
    it->vt = (void*)lbl_8044E218;
    it->sub = 0;
    it->keys.data = 0;
    it->keys.count = 0;
    it->keys.maxSize = 0;
    fn_8017CFE8(self);
    return self;
}

// Deleting destructor of the iterator (slot 0).
// NONMATCHING: 95% register use in the sub-iterator delete differs (logic verified)
extern "C" void* fn_8017CD08(void* self, short flag) {
    BVOIter* it = (BVOIter*)self;
    if (it != 0) {
        BVOIter* sub = it->sub;
        it->vt = (void*)lbl_8044E218;
        if (sub != 0) {
            ((void (*)(void*, long))(*(void***)sub)[2])(sub, 1);
        }
        it->keys.~TOOvector();
        if (flag > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// Current item (slot 1): the sub-iterator's item, or the entry at idx.
extern "C" void* fn_8017CD9C(void* self) {
    BVOIter* it = (BVOIter*)self;
    BVOList* w = it->w;
    void* sub = it->sub;
    if (sub != 0) {
        return ((BVOV*)sub)->v1();
    }
    return (char*)w->handle + it->idx * 12;
}

// Update (slot 2): advances until a child key not yet visited is found, or the list ends.
// NONMATCHING: 97% the found index is kept in a different register and the sub-iterator reload order differs (logic verified)
extern "C" void* fn_8017CDD4(void* self) {
    BVOIter* it = (BVOIter*)self;
    long r30;
    long found = 0;
    unsigned long zero = 0;
    do {
        long r28 = 1;
        if (it->sub != 0) {
            void* a = ((BVOV*)it->sub)->v2();
            void* b = ((BVOV*)a)->v3();
            if (b != 0) {
                r28 = 0;
            } else {
                if (it->sub != 0) {
                    ((BVOV*)it->sub)->v0(1);
                }
                it->sub = (BVOIter*)zero;
            }
        }
        if (r28 != 0) {
            it->idx = it->idx + 1;
            r30 = fn_8017CFE8(self);
        } else {
            r30 = 0;
        }
        if (r30 == 0) {
            void* cur = ((BVOV*)it)->v1();
            unsigned long key = *(unsigned long*)cur;
            unsigned long count = it->keys.count;
            unsigned long* data = it->keys.data;
            unsigned long* end = data + count;
            long idx = -1;
            for (unsigned long* p = data; p < end; p++) {
                if (*p == key) {
                    idx = p - data;
                    break;
                }
            }
            found = (idx != -1);
            if (found == 0) {
                long ok;
                if (it->keys.data == 0 || it->keys.count == it->keys.maxSize) {
                    unsigned long cap = it->keys.maxSize;
                    unsigned long nc = ((cap * 3) >> 1) + 4;
                    if (nc > cap * 2) {
                        nc = cap * 2;
                    }
                    if (nc < 4) {
                        nc = 4;
                    }
                    ok = it->keys.SetMaxSize(nc);
                } else {
                    ok = 1;
                }
                if (ok != 0) {
                    it->keys.data[it->keys.count] = key;
                    unsigned long n = it->keys.count + 1;
                    if (n > it->keys.maxSize) {
                        it->keys.SetMaxSize(n);
                    }
                    it->keys.count = n;
                }
            }
        }
    } while (r30 == 0 && found != 0);
    return self;
}

// HasMore (slot 3): a sub-iterator is active, or idx is inside the list.
extern "C" long fn_8017CFB8(void* self) {
    BVOIter* it = (BVOIter*)self;
    BVOList* w = it->w;
    long r4 = 0;
    if (it->sub != 0 || it->idx < w->count) {
        r4 = 1;
    }
    return r4;
}

// Advances the iterator over the list entries (recursive). Returns 1 at the end of the list, 0 when a
// child iterator is active.
extern "C" long fn_8017CFE8(void* self) {
    BVOIter* it = (BVOIter*)self;
    BVOList* w = it->w;
    long ret;
    if (it->idx < w->count) {
        BVOEntry* e = (BVOEntry*)((char*)w->handle + it->idx * 12);
        unsigned long kind = e->kind;
        ret = 0;
        if (kind == 2 || kind == 3) {
            void* obj = w->arr[it->idx];
            it->sub = (BVOIter*)((BVOV*)obj)->v3();
            if (((BVOV*)it->sub)->v3() == 0) {
                if (it->sub != 0) {
                    ((BVOV*)it->sub)->v0(1);
                }
                it->sub = 0;
                it->idx = it->idx + 1;
                return fn_8017CFE8(self);
            }
        } else if (kind != 1) {
            it->idx = it->idx + 1;
            return fn_8017CFE8(self);
        }
    } else {
        ret = 1;
    }
    return ret;
}

// ---------------------------------------------------------------------------------------------
// TRG XMen trail

// One trail point (memory entry): two vectors, stored in a ring per trail.
struct TRG_tt_XMen_Trail_Memory_ {
    MTH_tt_Vector3 v0;               // 0x00
    MTH_tt_Vector3 v1;               // 0x0C
};

// Trail header, 0x40 bytes per trail.
struct TRG_tt_XMen_Trail_ {
    unsigned long a00;               // 0x00
    float w04;                       // 0x04 width
    MTH_tt_Vector3 p08;              // 0x08 offset added to the bone position
    MTH_tt_Vector3 d14;              // 0x14 direction (normalised by GetBonePosFromNum)
    unsigned long state20;           // 0x20 0 idle, 1 fresh, 2 ready, 3 sampled
    MTH_tt_Vector3 c24;              // 0x24 current point
    MTH_tt_Vector3 c30;              // 0x30 current second point
    unsigned long ring3c;            // 0x3C ring index of the last sample
};

// XMen data block (0xC44 bytes), TRG+0x244.
struct TRG_XMen_ {
    unsigned long a00;               // 0x00 (zeroed by SetDefault)
    unsigned long flags04;           // 0x04 bit 0x10: smoothed / two-sided trail
    unsigned long count;             // 0x08 trail count
    unsigned long cur;               // 0x0C ring index (shared by all trails)
    char pad10[4];
    unsigned long mode;              // 0x14 bone axis mode (0..7), 3..6 use the cross-product frame
    unsigned long* u18;              // 0x18 u32 per slot, cleared by Reinit
    float thr1c;                     // 0x1C minimum sample interval (0.0005)
    float timer20;                   // 0x20 accumulated time since the last sample
    unsigned long a24;               // 0x24
    unsigned long last28;            // 0x28 frame of the last render
    unsigned long frame2c;           // 0x2C frame counter
    unsigned long shift30;           // 0x30 log2 of the ring length per trail (1..4)
    long neg34;                      // 0x34 (-1 by SetDefault)
    char pad38[4];
    TRG_tt_XMen_Trail_* hdr3c;       // 0x3C trail headers (count * 0x40)
    TRG_tt_XMen_Trail_Memory_* mem40;// 0x40 ring entries (count << shift) * 0x18
    char rest44[0xC44 - 0x44];
};

struct TRG {
    char pad00[0x18];
    OBJ* obj;                        // 0x18
    char pad1c[0x204];
    void* p220;                      // 0x220 cached XMen pointer
    char pad224[0x20];
    TRG_XMen_* xm;                   // 0x244

    void XMen_Destroy();
    void XMen_Clear();
    void XMen_Reinit();
    void XMen_SetDefault();
    void XMen_CreateTrail();
    void XMen_Duplicate(TRG* other);
    void XMen_Render();
    void XMen_GetBonePosFromNum(TRG_tt_XMen_Trail_* h, MTH_tt_Vector3* out0, MTH_tt_Vector3* out1, MTH_tt_Vector3* out2);
};

// Smoothing of three consecutive trail points: the middle one is averaged with its neighbours (position and
// second vector).
void XMen_Smooth3Coords(TRG_tt_XMen_Trail_Memory_* p1, TRG_tt_XMen_Trail_Memory_* p2, TRG_tt_XMen_Trail_Memory_* p3) {
    MTH_tt_Vector3 tmp;
    fn_800EC5CC(&tmp, &p2->v0, &p3->v0, 0.5f);
    fn_800EC5CC(&p1->v0, &p1->v0, &tmp, 0.5f);
    fn_800EC5CC(&tmp, &p2->v1, &p3->v1, 0.5f);
    fn_800EC5CC(&p1->v1, &p1->v1, &tmp, 0.5f);
}

// NONMATCHING: 99.8% register allocation of the store sequence (logic verified)
void TRG::XMen_SetDefault() {
    p220 = xm;
    xm->flags04 = 0;
    xm->a00 = 0;
    xm->shift30 = 3;
    xm->thr1c = 0.0005f;
    xm->neg34 = -1;
    xm->mode = 0;
    xm->last28 = 0;
    xm->hdr3c = 0;
    xm->mem40 = 0;
    xm->u18 = 0;
    xm->hdr3c = 0;
    xm->count = 0;
}

// NONMATCHING: 88% the store of the hoisted (1.0, 0.0) pair is an asm psq_st; the hdr3c store is scheduled after the pair setup and the saved register set differs (logic verified)
void TRG::XMen_CreateTrail() {
    if (xm->hdr3c != 0) {
        fn_800403C4(lbl_804A807C, xm->hdr3c);
        xm->hdr3c = 0;
    }
    xm->hdr3c = (TRG_tt_XMen_Trail_*)fn_8001CBD8(lbl_804A807C, xm->count << 6);
    float one = 1.0f;
    float zero = 0.0f;
    register float fone = 1.0f;
    register float fzero = 0.0f;
    register double pr;
    asm { ps_merge00 pr, fone, fzero }     // pr = (one, zero), hoisted out of the loop
    unsigned long i = 0;
    unsigned long off = 0;
    while (i < xm->count) {
        ((TRG_tt_XMen_Trail_*)((char*)xm->hdr3c + off))->a00 = 0;
        ((TRG_tt_XMen_Trail_*)((char*)xm->hdr3c + off))->w04 = one;
        ((TRG_tt_XMen_Trail_*)((char*)xm->hdr3c + off))->ring3c = 0;
        ((TRG_tt_XMen_Trail_*)((char*)xm->hdr3c + off))->state20 = 1;
        {
            register char* dp = (char*)xm->hdr3c + off + 0x14;
            asm { psq_st pr, 0(dp), 0, 0 }     // d14.x = one, d14.y = zero as one paired store
            ((TRG_tt_XMen_Trail_*)((char*)xm->hdr3c + off))->d14.z = zero;
        }
        fn_8001594C((MTH_tt_Vector3*)((char*)xm->hdr3c + off + 0x08));
        fn_8001594C((MTH_tt_Vector3*)((char*)xm->hdr3c + off + 0x24));
        fn_8001594C((MTH_tt_Vector3*)((char*)xm->hdr3c + off + 0x30));
        i++;
        off += 0x40;
    }
}

void TRG::XMen_Destroy() {
    if (xm == 0) {
        return;
    }
    if (xm->hdr3c != 0) {
        fn_800403C4(lbl_804A807C, xm->hdr3c);
        xm->hdr3c = 0;
    }
    XMen_Clear();
    fn_800403C4(lbl_804A807C, xm);
    xm = 0;
}

void TRG::XMen_Clear() {
    if (xm->mem40 != 0) {
        fn_800403C4(lbl_804A807C, xm->mem40);
        xm->mem40 = 0;
    }
    if (xm->u18 != 0) {
        fn_800403C4(lbl_804A807C, xm->u18);
        xm->u18 = 0;
    }
}

// NONMATCHING: 98% register allocation (one extra saved register) differs (logic verified)
void TRG::XMen_Duplicate(TRG* other) {
    TRG_tt_XMen_Trail_* oldHdr = xm->hdr3c;
    memcpy(xm, other->xm, 0xc44);
    xm->hdr3c = oldHdr;
    xm->mem40 = 0;
    xm->u18 = 0;
    if (other->xm->hdr3c != 0) {
        xm->hdr3c = (TRG_tt_XMen_Trail_*)fn_800404E8(lbl_804A807C, xm->hdr3c, xm->count << 6);
        memset(xm->hdr3c, 0, xm->count << 6);
        unsigned long i = 0;
        unsigned long off = 0;
        while (i < xm->count) {
            ((TRG_tt_XMen_Trail_*)((char*)xm->hdr3c + off))->a00 = ((TRG_tt_XMen_Trail_*)((char*)other->xm->hdr3c + off))->a00;
            ((TRG_tt_XMen_Trail_*)((char*)xm->hdr3c + off))->w04 = ((TRG_tt_XMen_Trail_*)((char*)other->xm->hdr3c + off))->w04;
            VEC_AS((char*)xm->hdr3c + off + 0x08, (char*)other->xm->hdr3c + off + 0x08);
            VEC_AS((char*)xm->hdr3c + off + 0x14, (char*)other->xm->hdr3c + off + 0x14);
            i++;
            off += 0x40;
        }
    }
}

// NONMATCHING: 95% register allocation and loop shape differ (logic verified)
void TRG::XMen_Reinit() {
    p220 = xm;
    unsigned long c = 1;
    if (xm->count > 1) {
        c = xm->count;
    }
    xm->count = c;
    unsigned long sh = 1;
    if (xm->shift30 > 1) {
        sh = xm->shift30;
    }
    xm->shift30 = sh;
    unsigned long sh4 = 4;
    if (xm->shift30 <= 4) {
        sh4 = xm->shift30;
    }
    xm->shift30 = sh4;
    unsigned long slots = xm->count << xm->shift30;
    if (xm->mem40 == 0) {
        xm->mem40 = (TRG_tt_XMen_Trail_Memory_*)fn_8001CBD8(lbl_804A807C, slots * 0x18);
        xm->u18 = (unsigned long*)fn_8001CBD8(lbl_804A807C, slots << 2);
    }
    TRG_tt_XMen_Trail_Memory_* mem = xm->mem40;
    unsigned long i = 0;
    unsigned long off = 0;
    while (i < xm->count) {
        TRG_tt_XMen_Trail_* h = (TRG_tt_XMen_Trail_*)((char*)xm->hdr3c + off);
        char* m = fn_8006D108(obj, 1, 1);
        MTH_tt_Vector3 tmp;
        MTH_Matrix44Vec3Transform(&tmp, (const MTH_tt_Matrix44*)m, &h->p08);
        MTH_Vec3AddEqual(&tmp, (const MTH_tt_Vector3*)(m + 0x80));
        for (unsigned long k = 0; k < (1UL << xm->shift30); k++) {
            VEC_AS(&mem->v0, &tmp);
            VEC_AS(&mem->v1, &tmp);
            mem++;
        }
        ((TRG_tt_XMen_Trail_*)((char*)xm->hdr3c + off))->state20 = 1;
        i++;
        off += 0x40;
    }
    memset_generic(xm->u18, 0, slots << 2);
}

// Bone position for trail header h: an axis chosen by xm->mode, offset by the header p08 and the object matrix.
// NONMATCHING: 99% register allocation differs (logic verified)
void TRG::XMen_GetBonePosFromNum(TRG_tt_XMen_Trail_* h, MTH_tt_Vector3* out0, MTH_tt_Vector3* out1, MTH_tt_Vector3* out2) {
    char* ident = (char*)MTH_gt_Matrix44Identity;
    VEC_AS(out0, ident + 0x30);
    switch (xm->mode) {
    case 0:
    case 6:
        VEC_AS(out1, ident + 0x20);
        break;
    case 1:
    case 5:
        VEC_AS(out1, ident + 0x10);
        break;
    case 2:
    case 4:
        VEC_AS(out1, ident + 0x00);
        break;
    case 3: {
        char* cam = (char*)fn_802A2B1C(lbl_8054E194);
        out1->x = *(float*)(cam + 0x08);
        out1->y = *(float*)(cam + 0x18);
        out1->z = *(float*)(cam + 0x28);
        break;
    }
    case 7:
        fn_80033584(&h->d14, &h->d14);
        VEC_AS(out1, &h->d14);
        break;
    }
    MTH_Vec3AddEqual(out0, &h->p08);
    char* m = fn_8006D108(obj, 1, 1);
    MTH_Matrix44Vec3Transform(out0, (const MTH_tt_Matrix44*)m, out0);
    MTH_Vec3AddEqual(out0, (const MTH_tt_Vector3*)(m + 0x80));
    if (xm->mode != 3) {
        char* m2 = fn_8006D108(obj, 1, 1);
        MTH_Matrix44Vec3Transform(out1, (const MTH_tt_Matrix44*)m2, out1);
    }
    if (xm->mode - 3 <= 3) {
        MTH_tt_Vector3 t14;
        MTH_tt_Vector3 t8;
        fn_80010CE0(&t14, out0, out2);
        MTH_Vec3CrossProduct(&t8, out1, &t14);
        fn_80033584(out1, &t8);
    }
}

// NONMATCHING: 76% register allocation and scheduling differ; the three passes, the state machine and the fill loop were checked block by block against the asm (logic verified)
void TRG::XMen_Render() {
    if (xm->count == 0) {
        return;
    }
    xm->frame2c = xm->frame2c + 1;
    if (xm->last28 != xm->frame2c - 1) {
        xm->cur = 0;
        xm->timer20 = 1e13f;
    }
    if (xm->thr1c < 0.0005f) {
        xm->thr1c = 0.0005f;
    }
    xm->timer20 = xm->timer20 + lbl_8054DBB8;
    if (xm->timer20 < xm->thr1c) {
        unsigned long size = 1UL << xm->shift30;
        xm->cur = xm->cur + size - 1;
        xm->cur = xm->cur & (size - 1);
    } else {
        xm->timer20 = 0.0f;
    }

    unsigned long size = 1UL << xm->shift30;
    TRG_tt_XMen_Trail_Memory_* r25 = xm->mem40 + ((xm->count << xm->shift30) + xm->cur);
    TRG_tt_XMen_Trail_Memory_* r27 = r25 - 1;
    if (xm->cur == 0) {
        r27 = r27 + size;
    }
    MTH_tt_Vector3 tmp;
    MTH_tt_Vector3 out0;
    MTH_tt_Vector3 out1;

    TRG_tt_XMen_Trail_* h = (TRG_tt_XMen_Trail_*)((char*)xm->hdr3c + (xm->count << 6));
    do {
        h = (TRG_tt_XMen_Trail_*)((char*)h - 0x40);
        r25 = r25 - size;
        r27 = r27 - size;
        if (h->state20 == 3) {
            TRG_tt_XMen_Trail_Memory_* e = xm->mem40 + h->ring3c;
            if (h->c24.x == e->v0.x && h->c24.y == e->v0.y && h->c24.z == e->v0.z) {
                h->state20 = 0;
            }
            MTH_M_VecCopy(&r25->v0, &h->c24);
            MTH_M_VecCopy(&r25->v1, &h->c30);
        } else {
            if (xm->mode == 3) {
                fn_800EC5CC(&tmp, &r27->v0, &r27->v1, 0.5f);
                XMen_GetBonePosFromNum(h, &out0, &out1, &tmp);
                MTH_Vec3AddScale(&r25->v0, &out0, &out1, 0.0f);
                MTH_Vec3AddScale(&r25->v1, &out0, &out1, 0.0f);
            } else if (xm->flags04 & 0x10) {
                fn_800EC5CC(&tmp, &r27->v0, &r27->v1, 0.5f);
                XMen_GetBonePosFromNum(h, &out0, &out1, &tmp);
                MTH_Vec3AddScale(&r25->v0, &out0, &out1, 0.5f * -h->w04);
                MTH_Vec3AddScale(&r25->v1, &out0, &out1, 0.5f * h->w04);
            } else {
                MTH_M_VecCopy(&tmp, &r27->v0);
                XMen_GetBonePosFromNum(h, &out0, &out1, &tmp);
                MTH_Vec3AddScale(&r25->v0, &out0, &out1, 0.0f);
                MTH_Vec3AddScale(&r25->v1, &out0, &out1, h->w04);
            }
            if (h->state20 == 2) {
                MTH_M_VecCopy(&h->c24, &r25->v0);
                MTH_M_VecCopy(&h->c30, &r25->v1);
                h->ring3c = (xm->cur - 1) & (size - 1);
                h->state20 = 3;
            }
        }
    } while (h > xm->hdr3c);

    xm->cur = (xm->cur + 1) & (size - 1);
    if (xm->last28 != xm->frame2c - 1) {
        xm->cur = 0;
        xm->timer20 = 1e13f;
        TRG_tt_XMen_Trail_Memory_* fillEnd = xm->mem40 + ((xm->count << xm->shift30));
        for (TRG_tt_XMen_Trail_Memory_* p = xm->mem40; p < fillEnd; p++) {
            unsigned long* d = (unsigned long*)p;
            unsigned long* s = (unsigned long*)xm->mem40;
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            d[3] = s[3];
            d[4] = s[4];
            d[5] = s[5];
        }
    }
    xm->last28 = xm->frame2c;

    if (xm->mode == 3) {
        unsigned long m = xm->count;
        do {
            m--;
            TRG_tt_XMen_Trail_* hm = (TRG_tt_XMen_Trail_*)((char*)xm->hdr3c + (m << 6));
            TRG_tt_XMen_Trail_Memory_* base = xm->mem40 + (m << xm->shift30);
            TRG_tt_XMen_Trail_Memory_* head = base + xm->cur;
            // pass A: average the two vectors of every entry of this trail (flags 0x10)
            unsigned long cnt = 1UL << xm->shift30;
            TRG_tt_XMen_Trail_Memory_* e = base;
            while (cnt != 0) {
                cnt--;
                if (xm->flags04 & 0x10) {
                    fn_800EC5CC(&e->v0, &e->v0, &e->v1, 0.5f);
                }
                e++;
            }
            char* cam = (char*)fn_802A2B1C(lbl_8054E194);
            MTH_tt_Vector3 t14;
            MTH_M_VecCopy(&t14, (MTH_tt_Vector3*)(cam + 0x20));
            // pass B: second vector = normalised cross(camera axis, tangent)
            cnt = 1UL << xm->shift30;
            TRG_tt_XMen_Trail_Memory_* prev = base + ((1UL << xm->shift30) - 1);
            e = base;
            while (cnt != 0) {
                cnt--;
                MTH_tt_Vector3 t2;
                if (e == head) {
                    TRG_tt_XMen_Trail_Memory_* next = (cnt == 0) ? base : e + 1;
                    fn_80010CE0(&t2, &next->v0, &e->v0);
                } else {
                    fn_80010CE0(&t2, &e->v0, &prev->v0);
                }
                MTH_Vec3CrossProduct(&e->v1, &t14, &t2);
                fn_80033584(&e->v1, &e->v1);
                prev = e;
                e++;
            }
            // pass C: offset the second vector to the trail sides
            cnt = 1UL << xm->shift30;
            e = base;
            while (cnt != 0) {
                cnt--;
                if (xm->flags04 & 0x10) {
                    MTH_tt_Vector3 t20;
                    MTH_M_VecCopy(&t20, &e->v0);
                    MTH_Vec3AddScale(&e->v0, &t20, &e->v1, 0.5f * -hm->w04);
                    MTH_Vec3AddScale(&e->v1, &t20, &e->v1, 0.5f * hm->w04);
                } else {
                    MTH_Vec3AddScale(&e->v1, &e->v0, &e->v1, hm->w04);
                }
                e++;
            }
        } while (m != 0);
    }
}
