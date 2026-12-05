// Render node (K3D-side object), 0x801ABEE8-0x801AD198: delete/copy helpers, sub-object pools.
// Script natives (0x801AC838-0x801AD0B0) take the current object from the VM context (lbl_8054DDF0+0x2380C, next at
// +0x23810). A head with bit 0 set is a packed modifier handle resolved by fn_80076DE4 = ViD::po_ModifierGetByType
// (TOOarray*, unsigned short type, unsigned long index): the exact parameter types plus the (unsigned short) cast of the
// index and the context+0x20000 local are what make the prologue match byte for byte.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern char lbl_804A807C[0x480];                 // render heap manager
extern void* lbl_8054DD80;                       // resource loader
extern void* lbl_8054DD84;                       // universe
extern void* lbl_8054DDF0;                       // context (pool head at +0x2380C)
extern void* lbl_8054DE18;                       // pointer stack base
extern void* lbl_8054DE1C;                       // pointer stack array
extern unsigned long lbl_8054DE20;               // pointer stack byte counter
extern unsigned long lbl_8054DE24;               // pointer stack count

extern "C" void fn_800403C4(void* heap, void* p);                        // free
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);            // alloc
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80120F5C(void* self, long a, long b);
extern "C" void fn_801AD90C(void* p, long a);
extern "C" void fn_802A511C(void* p, long a);
extern "C" void fn_801AE370(void* p);
extern "C" void fn_801ADA88(void* p);
extern "C" void fn_801ABFCC(void* self);
extern "C" void fn_8012107C(void* self, void* a, void* dst, void* b);
extern "C" void* fn_801ADF38(void* self, void* p, long flag);
struct RND_Rec14_ { unsigned long a, b, c, d; float e; };
extern "C" void fn_801AC338(RND_Rec14_& dst, const RND_Rec14_& src);
extern "C" long fn_8003101C(void* loader, void* src, long* out, long x, long y, long z);
extern "C" void fn_800312A4(void* a, void* b, void* fn, void* c, long d);
extern "C" long fn_801216E8(void* node, long h, void* cur);
extern "C" void fn_801217E8(void* node, void* cur);
extern "C" void fn_801ABE98(void* x);
extern "C" void* fn_801ABE1C(void* a, long b);
extern "C" void fn_801AD6D0(void* dst, void* src, long n);
extern "C" void* fn_80090490();
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);  // ViD::po_ModifierGetByType(TOOarray*, Us, Ul) in R4
extern "C" long fn_8007E2C0();
extern "C" float fn_8007F238();
extern "C" void fn_801ADC34(void* p, float* f);
extern "C" void fn_801ADC70(void* p, void* h, float* f);
extern "C" void fn_801ADD04(void* p, long* v);
extern "C" void* fn_801ADD10(void* p);
extern "C" void fn_801ADD18(void* p, void* h, float* f);
extern "C" void fn_801ADD8C(void* p, void* h, long* v);
extern "C" void fn_801AE174(void* p, void* h);
extern "C" void fn_801AF634(void* p);
extern "C" void fn_801ACEB0(void* v);
extern "C" void fn_801109FC(void* self, long a, long b);
extern char lbl_804B2904[0x28];                  // script native table
extern "C" void fn_80025B18(void* table, unsigned long key, void* rec);   // register native
extern "C" void* fn_801AC838(void* self);
extern "C" void* fn_801AC950(void* self);
extern "C" void* fn_801ACA2C(void* self);
extern "C" void* fn_801ACB08(void* self);
extern "C" void* fn_801ACC10(void* self);
extern "C" void* fn_801ACD00(void* self);
extern "C" void* fn_801ACDDC(void* self);
extern "C" void* fn_801ACEF0(void* self);
extern "C" void* fn_801ACFE0(void* self);
extern "C" void* fn_801AD0B0(void* self);
extern "C" char* fn_801AD198(char* self);         // render_801AD198.cpp
extern "C" char* fn_801AD27C(char* self);
extern "C" char* fn_801AD364(char* self);
extern "C" char* fn_801AD4C0(char* self);
extern "C" char* fn_801AD5E8(char* self);


// Pool/context take (0x2380C head, 0x23810 next). Bit 0 set: refill the head from a universe table
// (fn_80076DE4); the POP variant also advances the head to 0x23810.
#define RND_TAKE_BODY(CUR) {     char* s_ = (char*)lbl_8054DDF0 + 0x20000;     unsigned long v_ = *(unsigned long*)(s_ + 0x380c);     if (v_ & 1) {         if (v_ & 0x10000) {             *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));         } else {             *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));         }     }     CUR = *(void**)((char*)lbl_8054DDF0 + 0x2380c); }
#define RND_TAKE_POP(CUR) { RND_TAKE_BODY(CUR) *(void**)((char*)lbl_8054DDF0 + 0x2380c) = *(void**)((char*)lbl_8054DDF0 + 0x23810); }

// Pointer stack push (lbl_8054DE18 data base, DE20 byte counter, DE1C pointer array, DE24 count)
#define RND_PUSH_PTR(V) {     *(void**)((char*)lbl_8054DE18 + lbl_8054DE20) = (void*)(V);     ((void**)lbl_8054DE1C)[lbl_8054DE24++] = (char*)lbl_8054DE18 + lbl_8054DE20;     lbl_8054DE20 += 4; }
#define RND_PUSH_F(V) {     *(float*)((char*)lbl_8054DE18 + lbl_8054DE20) = (V);     ((void**)lbl_8054DE1C)[lbl_8054DE24++] = (char*)lbl_8054DE18 + lbl_8054DE20;     lbl_8054DE20 += 4; }

struct LOA_tt_Ref;
class K3D_material {
public:
    static K3D_material* p_Callback_LoadMaterial(LOA_tt_Ref* ref);
};


struct RND_Elem_ { char pad[0x20]; RND_Elem_* next; };
struct RND_Track_ { char pad[0x14]; RND_Elem_* first; char pad2[0x20]; };
struct RND_Slot_ { void* a; void* b; unsigned long n; };
struct RND_Obj18_ { void* x0; char pad[0x14]; unsigned long flags; };
struct RND_Sub20_ { virtual void f0(); virtual void Set(void*); };
struct RND_Node3_ {
    char pad0[0x18];
    RND_Obj18_* p18;      // 0x18
    char pad1c[4];
    RND_Sub20_ sub20;     // 0x20
    char pad24[0x6c - 0x24];
    char x6c[0x124 - 0x6c];
    void* p124;           // 0x124
    char pad128[0x1f4 - 0x128];
    RND_Rec14_ cur;       // 0x1f4
    char pad208[4];
    void* p20c;           // 0x20c
    char pad210[0x224 - 0x210];
    unsigned short s224;  // 0x224
    char pad226[0x280 - 0x226];
    RND_Track_ tracks[16];  // 0x280
    long count600;        // 0x600
    char pad604[0x61c - 0x604];
    long x61c;            // 0x61c
    char pad620[0x66c - 0x620];
    unsigned short s66c;  // 0x66c
    char pad66e[2];
    RND_Slot_* slots;     // 0x670
    unsigned long nslots; // 0x674
    long x678;            // 0x678
    long x67c;            // 0x67c
    float x680;           // 0x680
};

// Node layout: vtable at +0x0 (slot 0 = deleting destructor), sub-object at +0x22c.
struct RND_Sub_ { char x[4]; };
struct RND_Node_ { char pad[0x22c]; RND_Sub_ sub; };
struct RND_VObj_ { virtual void Delete(long); };

extern "C" void fn_801ABEE8(void* selfv, long flag, long b) {
    RND_Node_* self = (RND_Node_*)selfv;
    if (b == 0) {
        fn_80120F5C(self, flag, b);
        fn_801ABFCC(self);
        if (flag != 0) {
            fn_801AE370(&self->sub);
            fn_801ADA88(&self->sub);
            if (self != 0) ((RND_VObj_*)self)->Delete(1);
        }
    }
}

extern "C" char* fn_801ABF60(char* self, short flag) {
    if (self != 0) {
        fn_801AD90C(self + 0x22c, -1);
        fn_802A511C(self + 0x20, -1);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void fn_801ABFCC(void* selfv) {
    RND_Node3_* self = (RND_Node3_*)selfv;
    if (self->slots != 0) {
        for (unsigned long i = 0; i < self->nslots; i++) {
            fn_800403C4(lbl_804A807C, self->slots[i].a);
            fn_800403C4(lbl_804A807C, self->slots[i].b);
            self->slots[i].a = 0;
            self->slots[i].b = 0;
        }
        fn_800403C4(lbl_804A807C, self->slots);
        self->slots = 0;
    }
    self->nslots = 0;
    self->x678 = 0;
}

// Clone: virtual Create (slot 0x6c), base copy fn_8012107C, then the render fields 0x630-0x66c.
// The 8-byte field at 0x640 is copied as a struct with an array member (inline copy: loads +4 first).
struct RND_Pair_ { unsigned long w[2]; };
struct RND_Clone_ {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual RND_Clone_* Create(void* a, void* c);   // slot 0x6c
    char pad4[0x630 - 4];
    float f630, f634; unsigned long x638; float f63c;
    RND_Pair_ p640;
    unsigned long x648, x64c, x650; float f654;
    unsigned long x658, x65c, x660, x664, x668; unsigned short s66c;
};
extern "C" RND_Clone_* fn_801AC088(RND_Clone_* self, void* a, void* b, void* c) {
    RND_Clone_* n = self->Create(a, c);
    fn_8012107C(self, a, n, b);
    n->f630 = self->f630;
    n->f634 = self->f634;
    n->x638 = self->x638;
    n->f63c = self->f63c;
    n->p640 = self->p640;
    n->x648 = self->x648;
    n->x64c = self->x64c;
    n->x650 = self->x650;
    n->f654 = self->f654;
    n->x658 = self->x658;
    n->x65c = self->x65c;
    n->x660 = self->x660;
    n->x664 = self->x664;
    n->x668 = self->x668;
    n->s66c = self->s66c;
    return n;
}

extern "C" void fn_801AC170() {}

// Per-track slot setup: one 12-byte slot per track (track count = 0x600 - 1), each slot gets two arrays of
// (element count * 12) bytes, element count = length of the track's linked list (+0x14 head, +0x20 next).
extern "C" void fn_801AC174(RND_Node3_* self) {
    fn_801ABFCC(self);
    RND_Obj18_* o; long m; long n;
    n = self->count600 - 1;
    m = self->x61c;
    self->nslots = n;
    self->x678 = m;
    if (n == 0 || m == 0) return;
    {
        self->x680 = 0.2f;
        self->x67c = -1;
        self->slots = (RND_Slot_*)fn_8001CBD8(lbl_804A807C, n * sizeof(RND_Slot_));
        memset(self->slots, 0, self->nslots * sizeof(RND_Slot_));
        unsigned long i;
        for (i = 0; i < self->nslots; i++) {
            RND_Track_ t = self->tracks[i];
            unsigned long cnt = 0;
            for (RND_Elem_* e = t.first; e != 0; e = e->next) cnt++;
            unsigned long size; size = cnt * sizeof(RND_Slot_);
            self->slots[i].n = cnt;
            self->slots[i].a = fn_8001CBD8(lbl_804A807C, size);
            memset(self->slots[i].a, 0, size);
            self->slots[i].b = fn_8001CBD8(lbl_804A807C, size);
            memset(self->slots[i].b, 0, size);
        }
        fn_801AC338(self->cur, *(RND_Rec14_*)&self->slots);
        self->p124 = &self->sub20;
        o = self->p18;
        if (o->flags & 0x08000000) fn_801109FC(o, 1, 1);
        self->p20c = o->x0;
        self->s224 = self->s66c;
        self->sub20.Set(self->x6c);
    }
}

// 0x14-byte record copy (references: all loads are scheduled before the stores)
extern "C" void fn_801AC338(RND_Rec14_& dst, const RND_Rec14_& src) {
    dst.a = src.a;
    dst.b = src.b;
    dst.c = src.c;
    dst.d = src.d;
    dst.e = src.e;
}

extern "C" void fn_801AC364(void* self) {
    fn_801ABFCC(self);
    fn_801AC338(*(RND_Rec14_*)((char*)self + 0x1f4), *(RND_Rec14_*)((char*)self + 0x670));
    ((RND_Node3_*)self)->sub20.Set(((RND_Node3_*)self)->x6c);
}

extern "C" void* fn_801AC3B4(void* self, long flag) {
    if (flag != 0) return 0;
    return FLD(void*, self, 0x12c);
}

extern "C" void* fn_801AC3CC(void* self) {
    long out;
    void* r31;
    long h = fn_8003101C(lbl_8054DD80, self, &out, 0, 0, -1);
    if (h == 0) return 0;
    r31 = fn_801ABE1C(FLD(void*, self, 0x8), 0);
    long res = fn_801216E8(r31, h, FLD(void*, self, 0x4));
    if (res == 0) {
        if (r31 != 0) ((RND_VObj_*)r31)->Delete(1);
        return 0;
    }
    fn_801AD6D0((char*)r31 + 0x630, (void*)res, 7);
    if (FLD(void*, r31, 0x660) != 0)
        fn_800312A4(FLD(void*, r31, 0x660), (char*)r31 + 0x12c, (void*)K3D_material::p_Callback_LoadMaterial, 0, 0);
    fn_801ABE98(r31);
    fn_801217E8(r31, FLD(void*, self, 0x4));
    return r31;
}

extern "C" long fn_801AC4BC(void* a, void* b, void* c, void* d) {
    fn_800312A4(c, d, (void*)fn_801AC3CC, b, 0);
    return 1;
}

extern "C" void fn_801AC4FC() {}

// Native registration: 15 script natives keyed by (module id at +0xA) + (N << 16) in the native table lbl_804B2904.
struct RND_Module_ { char pad[0xA]; unsigned short id; };
typedef void* (*RND_NativeFn)(void*);
struct RND_NativeRec_ { RND_NativeFn fn; unsigned long key; unsigned long zero; };   // 12-byte stack record
#define RND_REG_NATIVE(F, N) {     RND_NativeRec_ r;     memset(&r, 0, 0xC);     r.fn = (RND_NativeFn)(F);     unsigned long v = (unsigned long)self->id + ((unsigned long)(N) << 16);     r.key = v;     fn_80025B18(lbl_804B2904, v, &r); }

extern "C" void fn_801AC500(RND_Module_* self) {
    RND_REG_NATIVE(fn_801AC838, 0x1);
    RND_REG_NATIVE(fn_801AC950, 0x2);
    RND_REG_NATIVE(fn_801ACA2C, 0x3);
    RND_REG_NATIVE(fn_801ACD00, 0x4);
    RND_REG_NATIVE(fn_801ACEF0, 0x5);
    RND_REG_NATIVE(fn_801ACDDC, 0x6);
    RND_REG_NATIVE(fn_801ACFE0, 0x7);
    RND_REG_NATIVE(fn_801AD0B0, 0x8);
    RND_REG_NATIVE(fn_801AD198, 0x9);
    RND_REG_NATIVE(fn_801AD27C, 0xA);
    RND_REG_NATIVE(fn_801AD364, 0xB);
    RND_REG_NATIVE(fn_801AD4C0, 0xC);
    RND_REG_NATIVE(fn_801AD5E8, 0xD);
    RND_REG_NATIVE(fn_801ACC10, 0xE);
    RND_REG_NATIVE(fn_801ACB08, 0xF);
}

extern "C" void* fn_801AC838(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    void* p = fn_801ADF38((char*)cur + 0x22c, fn_80090490(), 0);
    RND_PUSH_PTR(p);
    return (char*)self + 4;
}

extern "C" void* fn_801AC950(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    fn_801AE174((char*)cur + 0x22c, *(void**)fn_80090490());
    return (char*)self + 4;
}

extern "C" void* fn_801ACA2C(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    float f = fn_8007F238();
    fn_801ADC34((char*)cur + 0x22c, &f);
    return (char*)self + 4;
}

extern "C" void* fn_801ACB08(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    float v = FLD(float, cur, 0x23c);
    RND_PUSH_F(v);
    return (char*)self + 4;
}

extern "C" void* fn_801ACC10(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    float f = fn_8007F238();
    void* p = fn_80090490();
    float t = f;
    fn_801ADC70((char*)cur + 0x22c, p, &t);
    return (char*)self + 4;
}

extern "C" void* fn_801ACD00(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    long v = fn_8007E2C0();
    fn_801ADD04((char*)cur + 0x22c, &v);
    return (char*)self + 4;
}

extern "C" void* fn_801ACDDC(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    fn_801ACEB0(fn_801ADD10((char*)cur + 0x22c));
    return (char*)self + 4;
}

extern "C" void fn_801ACEB0(void* v) {
    RND_PUSH_PTR(v);
}

extern "C" void* fn_801ACEF0(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    float f = fn_8007F238();
    void* p = fn_80090490();
    float t = f;
    fn_801ADD18((char*)cur + 0x22c, p, &t);
    return (char*)self + 4;
}

extern "C" void* fn_801ACFE0(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    fn_801AF634((char*)cur + 0x22c);
    return (char*)self + 4;
}

extern "C" void* fn_801AD0B0(void* self) {
    void* cur;
    RND_TAKE_POP(cur);
    long v = fn_8007E2C0();
    void* p = fn_80090490();
    long t = v;
    fn_801ADD8C((char*)cur + 0x22c, p, &t);
    return (char*)self + 4;
}
