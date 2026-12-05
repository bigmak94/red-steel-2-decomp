// SLib routing group table, SLib 0x144-byte instance helpers and SLib_set_instance child / timeline management
// (sound library, LyN engine), functions 0x801CAC80-0x801CBE84 (packet D0231).
// SLib_routing (mixer block SLib+0xA3C): u16 current usage +0x00 (64), u16 usage counters +0x80 (64), group output
// table (long, 64) +0xF00, group array (SLib_group, stride 0x2C) pointer +0x1100, per-group record table (stride 0xEC)
// at +0x1704 (+0x170C accumulated long, +0x1710 / +0x1714 / +0x1718 / +0x171C floats, +0x1720 / +0x1724 words),
// per-group float volume +0x25C4, group descriptor pointer +0x2648 (count +0x10, items +0x14).
// SLib 0x144-byte object: vptr +0x0C (lbl_8044F768), type u16 +0x06, owned object +0x08, kind +0x10, count +0x14,
// id array +0x18, record array (stride 0x18) +0x1C, float array +0x3C, insert objects (vptr +0) +0x4C (32),
// aux sends +0xCC (4), float +0xDC, shorts +0xE0..+0xE6, words +0xE8..+0xF0, child reference +0xF4.
// SLib_set_instance (vptr +0): data +0x0C, child +0x230, children +0x234, users +0x238 (32), childIndex +0x2B8,
// chance arrays +0x2C0 / +0x2C4, timeline +0x2CC, calc +0x2E0 / user +0x2E4.
#include "LyN/lyn.h"

#define RD(T, p, o) (*(T*)((char*)(p) + (o)))

// Virtual slot read through the object's vptr at byte offset vo; so is the byte offset in the vtable.
inline void* VSLOT(void* obj, unsigned long vo, unsigned long so) {
    void** vt = *(void** volatile*)((char*)obj + vo);
    return vt[so / 4];
}

extern char lbl_804A807C[0x480];                 // engine heap (K3D heap manager)
extern char lbl_8044F768[0x38];                  // vtable of the 0x144-byte SLib object (vptr +0x0C)
extern char __vt__17SLib_set_instance[0x90];     // vtable of SLib_set_instance
extern void* lbl_8054E004;                       // global SLib object pointer
extern void* lbl_8054E020;                       // free list of time stamps
extern const long lbl_8054FCA0;                  // read-only long (8)
extern float lbl_8054F060;                       // 0.0f
extern float lbl_8054F078;                       // 1.0f
extern float lbl_8054F0DC;                       // 0.5f
extern float lbl_8054F1F4;                       // 1e-7f (lower clamp of a micro balance)
extern float lbl_8054F8E0;                       // 1e6f (upper clamp of a micro balance)

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_801BCF10(void* self, unsigned short type);
extern "C" void* fn_801BCF34(void* self, short flag);
extern "C" void* fn_801C4968(void* self);
extern "C" void fn_801C4B94(void* self, short flag);
extern "C" void fn_801E9C3C(void* self, void* p);
extern "C" void fn_801DC434(void* self);
extern "C" void fn_801CCDFC(void* self, void* child);
extern "C" unsigned long fn_801CF12C(const void* self);
extern "C" long fn_801CD610(void* self, void* arr, long zero, unsigned long n);
extern "C" void fn_801CBED0(void* self, long zero, const void* s);
extern "C" void* fn_801BE098(unsigned short t);
extern "C" void* po_Duplicate__13SLib_aux_sendCFv(const void* self);
extern "C" void __dt__13SLib_aux_sendFv(void* self, short flag);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void AllocateChannelTable__13SLib_instanceFUl(void* self, unsigned long n);
extern "C" void ResolveRqState__13SLib_instanceFv(void* self);
extern "C" void DetachOneChild__13SLib_instanceFP13SLib_instance(void* self, void* child);
extern "C" void Copy__10SLib_groupFPC10SLib_group(void* self, const void* src);
extern "C" float fGetfVolFromiVol__4SLibFl(long v);
template <class T> void SLib_Clamp(T& v, T lo, T hi);

class SLib;
class SLib_file;
class SLib_instance;

// Group descriptor list referenced from SLib_routing +0x2648.
struct SLib_routing_desc {
    char p0[0x10];
    long count;                                  // +0x10
    void** items;                                // +0x14 (each item: u32 group index at +0)
};

class SLib_routing {
public:
    void BuildGroupConfigLookupTable();
    void* po_GetGroup(long id) const;
    void RegisterGroupUsage(long id);
    unsigned long u_GetGroupUsage(long id) const;
    unsigned long u_GetCurrGroupUsage(long id) const;
    long i_GetGroupOutput(long id) const;

    unsigned short curr[0x40];                   // +0x00
    unsigned short usage[0x40];                  // +0x80
    char p100[0xF00 - 0x100];
    long groupOut[0x40];                         // +0xF00
    char p1000[0x1100 - 0x1000];
    char* groups;                                // +0x1100 (SLib_group, stride 0x2C)
    char p1104[0x2648 - 0x1104];
    SLib_routing_desc* desc;                     // +0x2648
};

// SLib_tt_Micro: id at +0x08 (volume index).
struct SLib_tt_Micro {
    char p0[8];
    long ivol;                                   // +0x08
};

// 0x801CAC80: group lookup table build (copies the configured groups, then the output table).
void SLib_routing::BuildGroupConfigLookupTable() {
    if (desc) {
        for (long i = 0; i < desc->count; i++) {
            long idx = *(long*)desc->items[i];
            Copy__10SLib_groupFPC10SLib_group(groups + idx * 0x2C, desc->items[i]);
        }
    }
    for (long i = 0; i < 0x40; i++) {
        groupOut[i] = i_GetGroupOutput(i);
    }
}

// 0x801CAD20: group pointer for an id (the sign bit is ignored; ids >= 0x40 give NULL).
void* SLib_routing::po_GetGroup(long id) const {
    long i = id & 0x7FFFFFFF;
    if (i >= 0x40) return 0;
    return groups + i * 0x2C;
}

// NONMATCHING: 97.8% float scheduling in the record update, logic verified
// 0x801CAD44: accumulates one contribution record (id, count, 4 gains) into the routing record of group p[0].
extern "C" void fn_801CAD44(SLib_routing* self, const long* p, unsigned long stamp, float scale) {
    const float* fp = (const float*)p;
    long n = (long)(scale * (float)p[1] + lbl_8054F0DC);
    long c = n > 0x258 ? 0x258 : n;
    long d = c < -10000 ? -10000 : c;
    char* base = (char*)self;
    char* rec = base + p[0] * 0xEC;
    RD(long, rec, 0x170C) += d;
    if (RD(unsigned long, rec, 0x1704) < stamp) {
        RD(unsigned long, rec, 0x1704) = stamp;
        RD(float, rec, 0x1710) = scale * fp[2];
        RD(float, rec, 0x1714) = scale * fp[3];
        RD(float, rec, 0x1718) = scale * fp[4];
        RD(float, rec, 0x171C) = scale * fp[5];
        RD(unsigned long, rec, 0x1720) = (unsigned long)p[6];
        RD(unsigned long, rec, 0x1724) = (unsigned long)p[7];
        RD(float, base, 0x25C4 + p[0] * 4) = scale;
    } else if (stamp == RD(unsigned long, rec, 0x1704)) {
        RD(float, rec, 0x1710) += scale * fp[2];
        RD(float, rec, 0x1714) += scale * fp[3];
        RD(float, rec, 0x1718) += scale * fp[4];
        RD(float, rec, 0x171C) += scale * fp[5];
        RD(float, base, 0x25C4 + p[0] * 4) += scale;
    }
}

// NONMATCHING: 91.6% float register choice for the balance clamp
// 0x801CAE78: scales a micro's balance weight by its volume (clamped to [1e-7, 1e6]).
void SLib_ApplyMicroBalance(SLib_tt_Micro* m, float& w) {
    float r = fGetfVolFromiVol__4SLibFl(m->ivol);
    float v = w * r;
    w = v;
    if (w < lbl_8054F1F4) {
        w = lbl_8054F060;
    }
    if (w > lbl_8054F8E0) {
        w = lbl_8054F8E0;
    }
}

// 0x801CAEDC: counts a use of group id (ids < 0 or > 0x3F are ignored).
void SLib_routing::RegisterGroupUsage(long id) {
    if (id & 0x80000000UL) return;
    if ((unsigned long)id > 0x3F) return;
    usage[id]++;
}

// 0x801CAF08: usage of group id including its parent chain.
unsigned long SLib_routing::u_GetGroupUsage(long id) const {
    if (!(id & 0x80000000UL) && (unsigned long)id <= 0x3F) {
        long next = *(long*)(groups + id * 0x2C + 4);
        return usage[id] + u_GetGroupUsage(next);
    }
    return 0;
}

// 0x801CAF74: current usage of group id.
unsigned long SLib_routing::u_GetCurrGroupUsage(long id) const {
    if (!(id & 0x80000000UL) && (unsigned long)id <= 0x3F) {
        return curr[id];
    }
    return 0;
}

// NONMATCHING: 96.0% store/memset scheduling in the constructor
// 0x801CAF9C: constructor body of the 0x144-byte SLib object (base ctor fn_801BCF10, type 3).
extern "C" void* fn_801CAF9C(char* self) {
    fn_801BCF10(self, 3);
    RD(void*, self, 0x0C) = (void*)lbl_8044F768;
    RD(long, self, 0xF4) = 0;
    RD(long, self, 0xF8) = 0;
    RD(unsigned short, self, 0x13C) = 0;
    RD(unsigned short, self, 0x13E) = 0;
    memset(self + 0x11C, 0, 0x20);
    memset(self + 0xFC, 0, 0x20);
    RD(long, self, 0x10) = 0;
    RD(long, self, 0x14) = 0;
    RD(long, self, 0x18) = 0;
    RD(long, self, 0x34) = 0;
    RD(long, self, 0x28) = 0;
    RD(long, self, 0x30) = 0;
    RD(long, self, 0x3C) = 0;
    RD(long, self, 0x1C) = 0;
    RD(long, self, 0x20) = 0;
    RD(long, self, 0x24) = 0;
    RD(unsigned long, self, 0x2C) = 0x80000000UL;
    RD(long, self, 0x40) = 0;
    RD(long, self, 0x44) = 0;
    RD(long, self, 0x48) = 0;
    memset(self + 0x4C, 0, 0x80);
    memset(self + 0xCC, 0, 0x10);
    RD(float, self, 0xDC) = lbl_8054F060;
    RD(unsigned short, self, 0xE0) = 0x80;
    RD(unsigned short, self, 0xE2) = 0;
    RD(long, self, 0xE8) = 0;
    RD(unsigned short, self, 0xE4) = 0;
    RD(unsigned short, self, 0xE6) = 0;
    RD(long, self, 0xEC) = 0;
    RD(long, self, 0xF0) = 0;
    RD(float, self, 0x38) = lbl_8054F078;
    RD(long, self, 0x140) = 0;
    return self;
}

// NONMATCHING: 94.7% vptr and register scheduling in the destructor
// 0x801CB0A8: destructor body of the 0x144-byte SLib object (flag > 0 frees the storage).
extern "C" void* fn_801CB0A8(char* self, short flags) {
    if (self) {
        void* old = RD(void*, self, 0xF4);
        RD(void*, self, 0x0C) = (void*)lbl_8044F768;
        if (old) {
            fn_801E9C3C(lbl_8054E004, old);
        }
        RD(void*, self, 0xF4) = 0;
        ((void (*)(void*))VSLOT(self, 0x0C, 0x14))(self);
        fn_801BCF34(self, 0);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// NONMATCHING: 92.1% vptr reload register before the virtual call
// 0x801CB144: allocates and constructs a new 0x144-byte SLib object, then copies from src (virtual slot 0x18).
extern "C" void* fn_801CB144(void* src) {
    void* o = fn_8001CBD8(lbl_804A807C, 0x144);
    if (o) {
        o = fn_801CAF9C((char*)o);
    }
    ((void (*)(void*, void*))VSLOT(o, 0x0C, 0x18))(o, src);
    return o;
}

// 0x801CB1AC: makes sure the id, record, float and (for some kinds) pointer arrays exist for the current count.
extern "C" void fn_801CB1AC(char* self) {
    if (RD(unsigned long, self, 0x14) == 0) return;
    if (RD(void*, self, 0x18) == 0) {
        RD(void*, self, 0x18) = fn_8001CBD8(lbl_804A807C, RD(unsigned long, self, 0x14) * 4);
        memset(RD(void*, self, 0x18), 0, RD(unsigned long, self, 0x14) * 4);
    }
    if (RD(void*, self, 0x1C) == 0) {
        RD(void*, self, 0x1C) = fn_8001CBD8(lbl_804A807C, RD(unsigned long, self, 0x14) * 0x18);
        memset(RD(void*, self, 0x1C), 0, RD(unsigned long, self, 0x14) * 0x18);
    }
    unsigned long kind = RD(unsigned long, self, 0x10);
    if (kind == 1 || kind == 3 || kind == 6 || kind == 4) {
        if (RD(void*, self, 0x3C) == 0) {
            RD(void*, self, 0x3C) = fn_8001CBD8(lbl_804A807C, RD(unsigned long, self, 0x14) * 4);
            memset(RD(void*, self, 0x3C), 0, RD(unsigned long, self, 0x14) * 4);
        }
    }
}

// NONMATCHING: 95.5% register allocation of the release loops
// 0x801CB29C: releases every owned reference and array of the 0x144-byte SLib object.
extern "C" void fn_801CB29C(char* self) {
    for (unsigned long i = 0; i < 0x20; i++) {
        void* o = RD(void*, self, 0x4C + i * 4);
        if (o) {
            ((void (*)(void*, long))VSLOT(o, 0x00, 0x08))(o, 1);
        }
        RD(void*, self, 0x4C + i * 4) = 0;
    }
    for (unsigned long i = 0; i < 4; i++) {
        void* a = RD(void*, self, 0xCC + i * 4);
        if (a) {
            __dt__13SLib_aux_sendFv(a, 1);
        }
        RD(void*, self, 0xCC + i * 4) = 0;
    }
    unsigned long count = RD(unsigned long, self, 0x14);
    for (unsigned long i = 0; i < count; i++) {
        void* c = ((void**)RD(void*, self, 0x18))[i];
        if (c) {
            fn_801E9C3C(lbl_8054E004, c);
        }
    }
    if (RD(void*, self, 0x18)) {
        fn_800403C4(lbl_804A807C, RD(void*, self, 0x18));
    }
    RD(void*, self, 0x18) = 0;
    if (RD(void*, self, 0x3C)) {
        fn_800403C4(lbl_804A807C, RD(void*, self, 0x3C));
    }
    RD(void*, self, 0x3C) = 0;
    if (RD(void*, self, 0x1C)) {
        fn_800403C4(lbl_804A807C, RD(void*, self, 0x1C));
    }
    RD(void*, self, 0x1C) = 0;
}

// Object with its vptr at +0x0C (vtable slot 3 = +0x14 resets it, slot 6 = +0x20 returns a long).
struct SLib_ObjVt0C {
    char hdr[0x6];
    unsigned short type;            // +0x06
    void* owned;                    // +0x08
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual long v6();
};

// Insert object (vptr +0x00, slot 1 = +0x0C duplicates it).
struct SLib_InsertVt {
    virtual void* v0(); virtual SLib_InsertVt* Duplicate();
};
// The 0x144-byte SLib object (vptr at +0x0C).
struct SLib_Obj144 : SLib_ObjVt0C {
    unsigned long kind;             // +0x10
    unsigned long count;            // +0x14
    void** ids;                     // +0x18
    char* recs;                     // +0x1C (stride 0x18, float at +4)
    unsigned long w20, w24, w28, w2C, w30, w34;
    float sum;                      // +0x38
    float* weights;                 // +0x3C
    unsigned long w40, w44, w48;
    SLib_InsertVt* inserts[0x20];   // +0x4C
    void* aux[4];                   // +0xCC
    float fDC;                      // +0xDC
    short sE0, sE2, sE4, sE6;       // +0xE0
    unsigned long wE8, wEC, wF0;    // +0xE8
    void* ref;                      // +0xF4
};

// 0x801CB3DC: copies the 0x144-byte SLib object src into dst (dst is first reset by its virtual slot 0x14).
// src is a const reference: CodeWarrior then schedules every block of field copies as all loads before all stores
// (likely the original is a member `Copy(const T&)` / operator=-like function; the C symbol ignores parameter types).
extern "C" void fn_801CB3DC(SLib_Obj144* dst, const SLib_Obj144& src) {
    unsigned long i;
    dst->v3();
    dst->kind = src.kind;
    dst->count = src.count;
    if (dst->count != 0) {
        dst->ids = (void**)fn_8001CBD8(lbl_804A807C, dst->count * 4);
        for (i = 0; i < dst->count; i++) {
            dst->ids[i] = src.ids[i];
            if (dst->ids[i]) {
                LOA_AddRefToAddress__FPvl(dst->ids[i], 1);
            }
        }
        dst->recs = (char*)fn_8001CBD8(lbl_804A807C, dst->count * 0x18);
        memcpy(dst->recs, src.recs, dst->count * 0x18);
        if (src.kind == 1 || src.kind == 3 || src.kind == 6 || src.kind == 4) {
            dst->weights = (float*)fn_8001CBD8(lbl_804A807C, dst->count * 4);
            memset(dst->weights, 0, dst->count * 4);
        }
        if (dst->weights) {
            dst->sum = lbl_8054F060;
            for (i = 0; i < dst->count; i++) {
                dst->sum = dst->sum + RD(float, dst->recs + i * 0x18, 4);
                dst->weights[i] = RD(float, dst->recs + i * 0x18, 4);
            }
        }
    }
    dst->w20 = src.w20;
    dst->w24 = src.w24;
    dst->w28 = src.w28;
    dst->w2C = src.w2C;
    dst->w30 = src.w30;
    dst->w34 = src.w34;
    dst->sum = src.sum;
    dst->w40 = src.w40;
    dst->w44 = src.w44;
    dst->w48 = src.w48;
    for (i = 0; i < 0x20; i++) {
        if (src.inserts[i]) {
            dst->inserts[i] = src.inserts[i]->Duplicate();
        } else {
            dst->inserts[i] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (src.aux[i]) {
            dst->aux[i] = po_Duplicate__13SLib_aux_sendCFv(src.aux[i]);
        } else {
            dst->aux[i] = 0;
        }
    }
    dst->fDC = src.fDC;
    dst->sE0 = src.sE0;
    dst->sE2 = src.sE2;
    dst->sE4 = src.sE4;
    dst->sE6 = src.sE6;
    dst->wE8 = src.wE8;
    dst->wEC = src.wEC;
    dst->wF0 = src.wF0;
    dst->type = src.type;
    if (dst->ref) {
        fn_801E9C3C(lbl_8054E004, dst->ref);
    }
    dst->ref = src.ref;
    if (dst->ref) {
        LOA_AddRefToAddress__FPvl(dst->ref, 1);
    }
    fn_801DC434(dst);
}

// NONMATCHING: 99.1% loop register layout
// 0x801CB6C4: finds the insert object with type key in the 32-slot insert table.
extern "C" void* fn_801CB6C4(char* self, long key) {
    for (unsigned long i = 0; i < 0x20; i++) {
        void* o = RD(void*, self, 0x4C + i * 4);
        if (o && key == (long)RD(unsigned short, o, 0x6)) {
            return o;
        }
    }
    return 0;
}

// 0x801CB704: returns the result of virtual slot 0x20 of the first non-NULL child (0 if none).
extern "C" long fn_801CB704(char* self) {
    unsigned long n = RD(unsigned long, self, 0x14);
    for (unsigned long i = 0; i < n; i++) {
        SLib_ObjVt0C* c = ((SLib_ObjVt0C**)RD(void*, self, 0x18))[i];
        if (c) {
            return c->v6();
        }
    }
    return 0;
}

// 0x801CB74C: returns the global constant lbl_8054FCA0.
extern "C" long fn_801CB74C() {
    return lbl_8054FCA0;
}

// SLib instance with its vptr at +0x00 (vtable slot 0x38 = virtual 12, takes the owner data pointer).
struct SLib_InstVt {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(void* p);
};
struct SLib_set_instance_ {
    char pad0[0x4];
    void* data;                 // +0x04
    char pad8[0x8];
    unsigned long state;        // +0x10
    char pad14[0x230 - 0x14];
    SLib_InstVt* child;         // +0x230
    SLib_InstVt** children;     // +0x234
    char pad238[0x2B8 - 0x238];
    long childIndex;            // +0x2B8
};

// 0x801CB754: propagates the children's state (child / children array at the SLib_set_instance +0x230 / +0x234).
extern "C" void fn_801CB754(SLib_set_instance_* self) {
    if (self->child) {
        fn_801CCDFC(self, self->child);
        self->child->v12(self->data);
        ResolveRqState__13SLib_instanceFv(self->child);
    } else if (self->children) {
        self->state = 0;
        for (unsigned long i = 0; i < fn_801CF12C(self); i++) {
            if (self->children[i]) {
                self->childIndex = (long)i;
                fn_801CCDFC(self, self->children[i]);
                self->children[i]->v12(self->data);
                ResolveRqState__13SLib_instanceFv(self->children[i]);
                self->state |= RD(unsigned long, self->children[i], 0x10);
            }
        }
    }
}

// NONMATCHING: 97.9% extra register copy of this, store order
// 0x801CB844: constructor body of SLib_set_instance (after the base constructor fn_801C4968).
extern "C" void fn_801CB844(char* self) {
    fn_801C4968(self);
    RD(void*, self, 0x00) = (void*)__vt__17SLib_set_instance;
    RD(long, self, 0x2B8) = 0;
    RD(long, self, 0x230) = 0;
    RD(long, self, 0x234) = 0;
    RD(long, self, 0x2C0) = 0;
    RD(long, self, 0x2C4) = 0;
    RD(short, self, 0x2C8) = 0;
    RD(short, self, 0x2CA) = 0;
    memset(self + 0x238, 0, 0x80);
    float z = lbl_8054F060;
    RD(unsigned short, self, 0x2D6) = 0xFFFF;
    long k = -0x2328;
    RD(long, self, 0x2CC) = 0;
    RD(long, self, 0x2D0) = 0;
    RD(short, self, 0x2D4) = 0;
    RD(long, self, 0x2D8) = 0;
    RD(long, self, 0x2DC) = 0;
    RD(long, self, 0x2E0) = 0;
    RD(long, self, 0x2E4) = 0;
    RD(float, self, 0x2E8) = z;
    RD(long, self, 0x2EC) = k;
    RD(long, self, 0x2F0) = 0;
    RD(long, self, 0x2F4) = 0;
    RD(long, self, 0x2F8) = 0;
    RD(long, self, 0x2FC) = 0;
    RD(long, self, 0x300) = 0;
    RD(long, self, 0x304) = 0;
    RD(long, self, 0x30C) = 0;
}

extern "C" void fn_801CB97C(char* self);

// 0x801CB90C: destructor of SLib_set_instance (flag > 0 frees the storage).
extern "C" void* __dt__17SLib_set_instanceFv(char* self, short flag) {
    if (self) {
        RD(void*, self, 0x00) = (void*)__vt__17SLib_set_instance;
        fn_801CB97C(self);
        fn_801C4B94(self, 0);
        if (flag > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

class SLib_set_instance {
public:
    struct tt_TimeStamp { unsigned long start; unsigned long w4; unsigned long w8; tt_TimeStamp* next; };

    void ClearTimeLine();
    void DestroyAllTimeStamps();
    void DetachOneChild(SLib_instance* c);
    void DetachAllChildren();
    bool b_PrivCreate(SLib* s, const SLib_file* f);
    void DeleteTimeStamp(tt_TimeStamp* ts);
};

// NONMATCHING: 97.6% store/free ordering around the timeline
// 0x801CB97C: releases the timeline, the chance arrays and the users of SLib_set_instance.
extern "C" void fn_801CB97C(char* self) {
    ((void (*)(void*))VSLOT(self, 0x00, 0x40))(self);
    ((SLib_set_instance*)self)->ClearTimeLine();
    if (RD(void*, self, 0x2F0)) {
        fn_800403C4(lbl_804A807C, RD(void*, self, 0x2F0));
    }
    void* p = RD(void*, self, 0x2FC);
    RD(void*, self, 0x2F0) = 0;
    RD(void*, self, 0x2F4) = 0;
    if (p) {
        fn_800403C4(lbl_804A807C, p);
    }
    p = RD(void*, self, 0x2C0);
    RD(void*, self, 0x2FC) = 0;
    RD(void*, self, 0x300) = 0;
    if (p) {
        fn_800403C4(lbl_804A807C, p);
    }
    p = RD(void*, self, 0x2C4);
    RD(void*, self, 0x2C0) = 0;
    if (p) {
        fn_800403C4(lbl_804A807C, p);
    }
    RD(void*, self, 0x2C4) = 0;
    for (unsigned long i = 0; i < 0x20; i++) {
        void* u = RD(void*, self, 0x238 + i * 4);
        if (u) {
            ((void (*)(void*, long))VSLOT(u, 0x00, 0x08))(u, 1);
        }
        RD(void*, self, 0x238 + i * 4) = 0;
    }
    RD(void*, self, 0x2E0) = 0;
    RD(void*, self, 0x2E4) = 0;
}

// 0x801CBA94: frees every time stamp of the timeline (+0x2CC) and clears its tail (+0x2D0).
void SLib_set_instance::ClearTimeLine() {
    char* self = (char*)this;
    while (RD(void*, self, 0x2CC)) {
        SLib_set_instance::tt_TimeStamp* ts = (SLib_set_instance::tt_TimeStamp*)RD(void*, self, 0x2CC);
        RD(void*, self, 0x2CC) = ts->next;
        DeleteTimeStamp(ts);
    }
    RD(void*, self, 0x2D0) = 0;
}

// 0x801CBAE4: returns all time stamps of the global free list to the heap.
void SLib_set_instance::DestroyAllTimeStamps() {
    while (lbl_8054E020) {
        void* p = lbl_8054E020;
        lbl_8054E020 = ((void**)p)[3];
        fn_800403C4(lbl_804A807C, p);
    }
}

// NONMATCHING: 96.1% register allocation in the detach loop
// 0x801CBB30: detaches child c from this set (the single child at +0x230 or the matching slot of the array).
void SLib_set_instance::DetachOneChild(SLib_instance* c) {
    char* self = (char*)this;
    void* first = RD(void*, self, 0x230);
    if (first && first == (void*)c) {
        DetachOneChild__13SLib_instanceFP13SLib_instance(self, first);
        RD(void*, self, 0x230) = 0;
        return;
    }
    if (RD(void*, self, 0x234)) {
        unsigned long k = 0;
        for (unsigned long i = 0; i < fn_801CF12C(self); i++) {
            void* x = ((void**)RD(void*, self, 0x234))[k / 4];
            if (x && x == (void*)c) {
                DetachOneChild__13SLib_instanceFP13SLib_instance(self, x);
                ((void**)RD(void*, self, 0x234))[k / 4] = 0;
                return;
            }
            k += 4;
        }
    }
}

// NONMATCHING: 94.3% register allocation in the detach-all loop
// 0x801CBBE4: detaches every child and frees the children array.
void SLib_set_instance::DetachAllChildren() {
    char* self = (char*)this;
    if (RD(void*, self, 0x230)) {
        DetachOneChild__13SLib_instanceFP13SLib_instance(self, RD(void*, self, 0x230));
        RD(void*, self, 0x230) = 0;
    } else if (RD(void*, self, 0x234)) {
        unsigned long k = 0;
        for (unsigned long i = 0; i < fn_801CF12C(self); i++) {
            void* x = ((void**)RD(void*, self, 0x234))[k / 4];
            if (x) {
                DetachOneChild__13SLib_instanceFP13SLib_instance(self, x);
                ((void**)RD(void*, self, 0x234))[k / 4] = 0;
            }
            k += 4;
        }
        fn_800403C4(lbl_804A807C, RD(void*, self, 0x234));
        RD(void*, self, 0x234) = 0;
    }
}

// NONMATCHING: 96.6% load scheduling in the create path
// 0x801CBC94: private create of the set from the SLib file data (data type 3 is required).
bool SLib_set_instance::b_PrivCreate(SLib* s, const SLib_file* f) {
    char* self = (char*)this;
    char* d = (char*)RD(void*, self, 0x0C);
    if (RD(unsigned short, d, 0x4) != 3) {
        d = 0;
    }
    if (RD(void*, d, 0x18) == 0) {
        return false;
    }
    RD(short, self, 0x198) = RD(short, d, 0xE0);
    SLib_Clamp<short>(*(short*)(self + 0x198), (short)0, (short)0x100);
    RD(short, self, 0x19A) = -1;
    unsigned long m = 0;
    unsigned long count = RD(unsigned long, d, 0x14);
    for (unsigned long i = 0; i < count; i++) {
        char* c = (char*)((void**)RD(void*, d, 0x18))[i];
        if (c) {
            char* q = (char*)RD(void*, c, 0x8);
            if (q) {
                RD(unsigned long, self, 0xD4) = RD(unsigned long, q, 0x44);
                char* c2 = (char*)((void**)RD(void*, d, 0x18))[i];
                RD(unsigned short, self, 0x1E0) = RD(unsigned short, RD(void*, c2, 0x8), 0x42);
                RD(unsigned long, self, 0x1E8) = RD(unsigned long, q, 0x44);
                break;
            }
        }
        m++;
    }
    if (m == count) {
        return false;
    }
    unsigned long flags = RD(unsigned long, d, 0x2C);
    if (flags & 0x80000000UL) {
        RD(unsigned long, d, 0x2C) = flags & 0x7FFFFFFFUL;
        if (RD(unsigned long, d, 0x10) == 1) {
            RD(long, d, 0x34) = fn_801CD610(self, RD(void*, d, 0x3C), 0, RD(unsigned long, d, 0x14));
        }
    }
    if (RD(void*, self, 0x2C0)) {
        memcpy(RD(void*, self, 0x2C0), RD(void*, d, 0x3C), RD(unsigned long, d, 0x14) * 4);
    }
    if (RD(void*, self, 0x2C4)) {
        memcpy(RD(void*, self, 0x2C4), RD(void*, d, 0x3C), RD(unsigned long, d, 0x14) * 4);
    }
    if (RD(unsigned long, d, 0x2C) & 0x80) {
        RD(unsigned long, self, 0x8) &= ~0x10000000UL;
    } else {
        RD(unsigned long, self, 0x8) |= 0x10000000UL;
    }
    for (unsigned long i = 0; i < 0x20; i++) {
        void* ins = RD(void*, d, 0x4C + i * 4);
        if (!ins) break;
        RD(void*, self, 0x238 + i * 4) = fn_801BE098(RD(unsigned short, ins, 0x6));
    }
    if (RD(unsigned short, self, 0x1E0) > 1) {
        AllocateChannelTable__13SLib_instanceFUl(self, RD(unsigned short, self, 0x1E0));
    }
    fn_801CBED0(self, 0, s);
    return true;
}
