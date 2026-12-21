// Magma widget group, packet D0632 (0x803B08E4-0x803B2118), speed mode (default "magma" profile, no include).
// Class getters, widget constructor and destructor shapes, copy helpers, virtual dispatch, registrars.
#pragma use_lmw_stmw off

// Vtable view: slot k is the word at byte offset 8 + 4k (CodeWarrior vtables have two header words).
struct VW {
    virtual void k0(); virtual void k1(); virtual void k2(); virtual void k3();
    virtual void k4(void*, void*); virtual void k5(); virtual void k6(); virtual void k7();
    virtual void k8(); virtual void k9(void*); virtual void k10(); virtual void k11();
    virtual void k12(); virtual void k13(void*); virtual void k14(); virtual void k15();
    virtual void k16(); virtual void k17(); virtual void k18();
};

// Virtual slots of the widget classes: sN is at byte offset 8 + 4N of the vtable (slot N).
struct VB {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual long s5(void*, long, long, long);
    virtual long s6(void*, long, long, long);
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual long s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
};

// Object layout of the widget class of this packet (fields as far as the packet uses them).
struct WD {
    void* vt0;                  // 0x00
    char p04[0x10];             // 0x04..0x13
    void* vt14;                 // 0x14
    unsigned long w18, w1c, w20;// 0x18, 0x1c, 0x20
    void* vt24;                 // 0x24: first sub-object (constructed by fn_803A8E98)
    void* p28;                  // 0x28
    void* p2c;                  // 0x2c
    char p30[0x10];             // 0x30..0x3f
    unsigned long w40;          // 0x40
    short s44, s46, s48;        // 0x44, 0x46, 0x48
    char p4a[2];
    unsigned long w4c, w50, w54, w58, w5c, w60, w64;   // 0x4c..0x64
};

extern char lbl_804993A0[], lbl_80499470[];
extern void* lbl_805510E0;
extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma new hook (size, flags)
extern void (*lbl_8054DA1C)(void*);                  // Magma delete hook

extern "C" {
void fn_803C7B8C(void* self);                        // base constructor
void fn_803A8E98(void* self);                        // sub-object constructor
void fn_8039A7C4(void* self, short del);             // base destructor
void fn_803C811C(void* self, void* src);             // base copy helper
void fn_803B30B0(void* dst, void* src);              // member copy
long fn_803CA178(void* o);                           // tail-called virtual helper
}

// 0x803B08E4: global pointer getter
extern "C" void* fn_803B08E4() { return lbl_805510E0; }

// 0x803B08EC: widget constructor (base, two vtables, sub-object, defaults; returns this)
extern "C" void* fn_803B08EC(WD* self) {
    fn_803C7B8C(self);
    self->vt0 = lbl_804993A0;
    self->vt14 = lbl_80499470;
    self->w18 = 0;
    self->w1c = 0;
    self->w20 = 0;
    fn_803A8E98(&self->vt24);
    self->w40 = 0;
    self->s44 = -1;
    self->s46 = -1;
    self->s48 = -1;
    self->w4c = 0;
    self->w58 = 0;
    self->w5c = 0;
    self->w60 = 0;
    self->w64 = 0;
    self->w54 = 0;
    self->w50 = 0;
    ((VW*)&self->vt24)->k9(self);
    return self;
}

// 0x803B099C: deleting destructor (base destructor, delete hook)
extern "C" void* fn_803B099C(void* self, short del) {
    if (self) {
        if ((char*)self + 4) fn_8039A7C4((char*)self + 4, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803B0CF4: copy helper (base copy, member copy, two words)
extern "C" void fn_803B0CF4(WD* self, WD* o) {
    fn_803C811C(self, o);
    fn_803B30B0(&self->w18, &o->w18);
    self->w40 = o->w40;
    self->w64 = o->w64;
}

// 0x803B0D48 / 0x803B0D68: tail-called virtual slot 13 of the second argument
extern "C" void fn_803B0D48(void* a, VW* b) { b->k13(a); }
extern "C" void fn_803B0D64() {}
extern "C" void fn_803B0D68(void* a, VW* b) { b->k13(a); }

// 0x803B0D84: forward to the pointer at +0x28 when +0x2c is set (virtual slot 4)
extern "C" void fn_803B0D84(WD* self, void* arg) {
    if (self->p2c) ((VW*)self->p28)->k4(self->p2c, arg);
}

// 0x803B0DAC: empty
extern "C" void fn_803B0DAC() {}

// 0x803B0DB0: returns the result of fn_803CA178 on +0x2c, else 1
extern "C" long fn_803B0DB0(WD* self) {
    if (self->p2c) return fn_803CA178(self->p2c);
    return 1;
}

// virtual function at byte offset off from the vptr of obj
#define VOFF(obj, off) (*(void**)((char*)(*(void**)(obj)) + (off)))

// 0x803B0DC8: dispatch on the pointer at +0x28 with +0x2c, the first argument clamped by slot 41 of self (slot 5 call)
extern "C" long fn_803B0DC8(WD* self, long a1, long a2, long a3) {
    long r = 0;
    long v = 0;
    if (self->p2c) {
        v = ((VB*)self)->s41();
        if (v != 0) {
            if (v > 0 || (unsigned long)a1 >= (unsigned long)(-v)) a1 += v;
        }
        r = ((VB*)self->p28)->s5(self->p2c, a1, a2, a3);
    }
    return r;
}

// 0x803B0E7C: returns 0
extern "C" long fn_803B0E7C(void*) { return 0; }

// 0x803B0E84: as fn_803B0DC8 with slot 6 of the +0x28 object
extern "C" long fn_803B0E84(WD* self, long a1, long a2, long a3) {
    long r = 0;
    long v = 0;
    if (self->p2c) {
        v = ((VB*)self)->s41();
        if (v != 0) {
            if (v > 0 || (unsigned long)a1 >= (unsigned long)(-v)) a1 += v;
        }
        r = ((VB*)self->p28)->s6(self->p2c, a1, a2, a3);
    }
    return r;
}

// 0x803B0F38: returns 0
extern "C" long fn_803B0F38(void*) { return 0; }

extern void* lbl_8054ECB0;
extern "C" long fn_803EA060(void* a, void* b);

// 0x803B10CC: copies the pair at p to +0x58/+0x5c, then +0x54 from fn_803EA060 (or 0), +0x44..+0x48 = -1
extern "C" void fn_803B10CC(WD* self, unsigned long* p) {
    long z;
    unsigned long b;
    unsigned long a;
    a = p[0];
    self->w58 = a;
    b = p[1];
    self->w5c = b;
    z = 0;
    if (a == 0 || b == 0) z = 1;
    if (z == 0) self->w54 = fn_803EA060(lbl_8054ECB0, p);
    else self->w54 = 0;
    self->s44 = -1;
    self->s46 = -1;
    self->s48 = -1;
}

// 0x803B114C: as fn_803B10CC, but only when flag != 0; the pair is taken from the caller
extern "C" void fn_803B114C(WD* self, unsigned long* p, long flag) {
    long z;
    unsigned long a;
    unsigned long b;
    a = p[0];
    self->w58 = a;
    b = p[1];
    self->w5c = b;
    if (flag) {
        self->w58 = a;
        self->w5c = b;
        z = 0;
        if (a == 0 || b == 0) z = 1;
        if (z == 0) self->w54 = fn_803EA060(lbl_8054ECB0, &self->w58);
        else self->w54 = 0;
        self->s44 = -1;
        self->s46 = -1;
        self->s48 = -1;
    }
}

// Pointer vector kept at +0x4c (MSL-style {data, size, capacity}) and its 0x18-byte entry.
struct PVec { void** data; unsigned long size; unsigned long cap; };
struct PEnt { unsigned long key; char sub4[0xc]; short s10, s12, s14; char pad16[2]; };

extern "C" {
void fn_803A1D40(void* obj);
void fn_803A0C0C(void* vec, void** item, unsigned char* flag);
void fn_803B3084(void* self, long v);
void fn_803B311C(void* self, long v);
void fn_803B22A0(void* self, unsigned long* key);
}

// 0x803B0F40: find the entry with key *arg1 in the pointer vector at +0x4c (create the vector and the entry
// if missing, store the value, then notify fn_803B22A0). Not exact: register and vector-insert shape.
#pragma push
#pragma optimization_level 2
extern "C" void fn_803B0F40(WD* self, unsigned long* key, long val) {
    if (self->w4c == 0) {
        void* v = lbl_8054DA18(0xc, 0);
        if (v) fn_803A1D40(v);
        self->w4c = (unsigned long)v;
    }
    PVec* vec = (PVec*)self->w4c;
    void** it = vec->data;
    void** end = vec->data + vec->size;
    while (it != end) {
        if (((PEnt*)*it)->key == *key) break;
        it++;
    }
    if (it != end) {
        fn_803B3084((char*)*it + 4, val);
        PEnt* n = (PEnt*)*it;
        n->s10 = -1;
        n->s12 = -1;
        n->s14 = -1;
    } else {
        PEnt* n = (PEnt*)lbl_8054DA18(0x18, 0);
        if (n) {
            n->key = *key;
            fn_803B311C((char*)n + 4, val);
            n->s10 = -1;
            n->s12 = -1;
            n->s14 = -1;
        }
        void* node = n;
        PVec* c = (PVec*)self->w4c;
        if (c->size < c->cap) {
            c->size = c->size + 1;
            void** slot = c->data + (c->size - 1);
            *slot = node;
        } else {
            unsigned char flag = 0;
            fn_803A0C0C(c, &node, &flag);
        }
    }
    unsigned long k = *key;
    fn_803B22A0(self, &k);
}
#pragma pop

struct PPair { long a, b; };                 // 8-byte result pair
struct PEnt2 { unsigned long key; char sub4[4]; long v8; long vC; };   // entry of the +0x50 vector

extern "C" {
void* fn_803B213C(void* self, void* src, void* b);
void fn_803B2194(void* self, void* src);
void fn_803B21D8(void* self, unsigned long* key);
}

// 0x803B1364: result pair = (entry.v8, entry.vC) of the entry with key *key in the +0x50 vector, else (0, 0);
// key 0 gives the pair (+0x58, +0x5c)
extern "C" void fn_803B1364(PPair* out, WD* self, unsigned long* key) {
    unsigned long k;
    PVec* vec;
    void** end;
    PEnt2* e;
    void** it;
    k = *key;
    if (k == 0) {
        out->a = self->w58;
        out->b = self->w5c;
        return;
    }
    vec = (PVec*)self->w50;
    if (vec) {
        it = vec->data;
        end = vec->data + vec->size;
        while (it != end) {
            e = (PEnt2*)*it;
            if (e->key == k) {
                out->a = e->v8;
                out->b = e->vC;
                return;
            }
            it++;
        }
    }
    out->a = 0;
    out->b = 0;
}

// 0x803B11E0: as fn_803B0F40 on the +0x50 vector (existing entry: fn_803B2194 + flags, else a new entry from fn_803B213C)
// NONMATCHING: 98.9% vector search and insert shape
extern "C" void fn_803B11E0(WD* self, unsigned long* key, long val) {
    if (self->w50 == 0) {
        void* v = lbl_8054DA18(0xc, 0);
        if (v) fn_803A1D40(v);
        self->w50 = (unsigned long)v;
    }
    void** it = ((PVec*)self->w50)->data;
    void** end = ((PVec*)self->w50)->data + ((PVec*)self->w50)->size;
    while (it != end) {
        if (((PEnt*)*it)->key == *key) {
            fn_803B2194(*it, (void*)val);
            PEnt* e = (PEnt*)*it;
            e->s10 = -1;
            e->s12 = -1;
            e->s14 = -1;
            break;
        }
        it++;
    }
    if (it == ((PVec*)self->w50)->data + ((PVec*)self->w50)->size) {
        void* node = lbl_8054DA18(0x18, 0);
        if (node) {
            unsigned long k10 = *key;
            node = fn_803B213C(node, &k10, (void*)val);
        }
        void* ent = node;
        PVec* c = (PVec*)self->w50;
        if (c->size < c->cap) {
            c->size = c->size + 1;
            void** slot = c->data + (c->size - 1);
            *slot = ent;
        } else {
            unsigned char flag = 0;
            fn_803A0C0C(c, &ent, &flag);
        }
    }
    unsigned long k = *key;
    fn_803B21D8(self, &k);
}

struct PKV { unsigned long key; long val; };             // 8-byte entry of the +0x60 vector
struct PEnt3 { unsigned long key; void* p4; char pad[0x10]; };   // entry of the +0x50 vector (0x18 bytes)

// 0x803B13E4: set the value of the entry with key *arg1 in the +0x60 vector, else create the entry and push it
#pragma push
#pragma optimization_level 2
extern "C" void fn_803B13E4(WD* self, unsigned long* key, long val) {
    if (self->w60 == 0) {
        void* v = lbl_8054DA18(0xc, 0);
        if (v) fn_803A1D40(v);
        self->w60 = (unsigned long)v;
    }
    void** it = ((PVec*)self->w60)->data;
    void** end = ((PVec*)self->w60)->data + ((PVec*)self->w60)->size;
    while (it != end) {
        if (((PKV*)*it)->key == *key) break;
        it++;
    }
    if (it != end) {
        ((PKV*)*it)->val = val;
        return;
    }
    PKV* n = (PKV*)lbl_8054DA18(8, 0);
    if (n) {
        n->key = *key;
        n->val = val;
    }
    void* ent = n;
    PVec* c = (PVec*)self->w60;
    if (c->size < c->cap) {
        c->size = c->size + 1;
        void** slot = c->data + (c->size - 1);
        *slot = ent;
        return;
    }
    unsigned char flag = 0;
    fn_803A0C0C(c, &ent, &flag);
}
#pragma pop

// 0x803B1524: find the entry with key *arg1 in the +0x50 vector (returns entry->p4 + 0x10) or in the +0x4c
// vector (returns entry + 4); *arg2 = entry + 0x10 for both. 0 when absent.
// NONMATCHING: 90.8% branch layout of the two lookups
extern "C" void* fn_803B1524(WD* self, unsigned long* key, void** out) {
    PVec* v50 = (PVec*)self->w50;
    if (v50) {
        void** it = v50->data;
        void** end = v50->data + v50->size;
        while (it != end) {
            PEnt3* e = (PEnt3*)*it;
            if (e->key == *key) {
                *out = (char*)e + 0x10;
                return (char*)e->p4 + 0x10;
            }
            it++;
        }
    }
    PVec* v4c = (PVec*)self->w4c;
    if (v4c) {
        void** it = v4c->data;
        void** end = v4c->data + v4c->size;
        while (it != end) {
            PEnt* e = (PEnt*)*it;
            if (e->key == *key) {
                *out = (char*)e + 0x10;
                return (char*)e + 4;
            }
            it++;
        }
    }
    return 0;
}

struct WKey { char pad[8]; unsigned long key; };         // arg1 of fn_803B1F64: key at +8
extern unsigned char* lbl_8054EB28;                       // global stack block (pointer): count at +4, arrays at +8, +0x38, count2 at +0x68, array +0x6c

// 0x803B1F64: push an entry on the two global stacks (copies of the previous top), look up the key in the +0x60
// vector and store the result at the new top (or the default at +0x40)
// NONMATCHING: 94.7% global stack indices and lookup shape approximated
extern "C" void fn_803B1F64(WD* self, WKey* arg1) {
    unsigned char* G = lbl_8054EB28;
    G[4] = G[4] + 1;
    unsigned long n = G[4];
    *(unsigned long*)(G + n * 4 + 8) = *(unsigned long*)(G + (n - 1) * 4 + 8);
    G = lbl_8054EB28;
    G[0x68] = G[0x68] + 1;
    unsigned long m = G[0x68];
    *(unsigned long*)(G + m * 4 + 0x6c) = *(unsigned long*)(G + (m - 1) * 4 + 0x6c);

    void* spC = 0;
    unsigned long sp8 = arg1->key;
    void* var3 = fn_803B1524(self, &sp8, (void**)&spC);
    if (var3 == 0) {
        if (self->w54 != 0) {
            var3 = (char*)self->w54 + 0x10;
        } else {
            long var0;
            if ((self->w18 >> 31) == 0) var0 = ((unsigned char*)&self->w18)[0] & 0x7f;
            else var0 = self->w1c;
            if (var0 != 0) var3 = (char*)self + 0x18;
        }
        if (var3 != 0) spC = (char*)self + 0x44;
    }
    void* spv = spC;
    G = lbl_8054EB28;
    *(void**)(G + G[4] * 4 + 8) = var3;
    *(void**)(G + G[4] * 4 + 0x38) = spv;

    unsigned long ak = arg1->key;
    long var4 = 0;
    PVec* v60 = (PVec*)self->w60;
    if (v60) {
        void** it = v60->data;
        void** end = v60->data + v60->size;
        while (it != end) {
            PKV* e = (PKV*)*it;
            if (e->key == ak) {
                var4 = e->val;
                break;
            }
            it++;
        }
    }
    if (var4 != 0) {
        G = lbl_8054EB28;
        *(long*)(G + G[0x68] * 4 + 0x6c) = var4;
    } else {
        unsigned long w40 = self->w40;
        G = lbl_8054EB28;
        *(unsigned long*)(G + G[0x68] * 4 + 0x6c) = w40;
    }
}

extern char lbl_80498CC8[];
extern char lbl_80540728[];                               // registry of live objects (delete through it)
extern "C" {
void fn_803A0DE0(void* vec, short del);                   // pointer vector destructor
void fn_803A969C(void* self, short del);                  // sub-object destructor
void fn_803C7BBC(void* self, short del);                  // first base destructor
long fn_80400FC8(void* reg, void* obj);                   // registry lookup
void fn_80400E64(void* reg, void* obj);                   // registry remove
}

// 0x803B0A14: destructor of the widget class (vtable store, the three pointer vectors +0x4c/+0x60/+0x50 with their
// entries, the sub-object at +0x24, the string at +0x18, the base destructor; registry or delete hook when del > 0)
struct PIter {                                   // vector iterator view
    static void** Begin(PVec* v) { return v->data; }
    static void** End(PVec* v) { return v->data + v->size; }
};
inline PVec* Vec4c(WD* w) { return (PVec*)w->w4c; }
inline PVec* Vec60(WD* w) { return (PVec*)w->w60; }
inline PVec* Vec50(WD* w) { return (PVec*)w->w50; }
inline void** Sub(WD* w) { return &w->vt24; }
struct VDel { virtual void v0(long del); };
// inlined delete of a pointer vector: one null test per class level of the vector
#define PVEC_DELETE(v) if (v) { if (v) { if (v) { if (v) { if (v) fn_803A0DE0(v, 0); } } } if (v) lbl_8054DA1C(v); }
extern "C" void* fn_803B0A14(WD* self, short del) {
    if (self) {
        self->vt0 = lbl_804993A0;
        if (self->w4c) {
            PVec* v;
            void** it;
            for (it = PIter::Begin((PVec*)self->w4c); v = Vec4c(self), it != PIter::End(v); it++) {
                void* e = *it;
                if (e) {
                    if ((char*)e + 4) fn_8039A7C4((char*)e + 4, 0);
                    if (e) lbl_8054DA1C(e);
                }
            }
            PVEC_DELETE(v)
        }
        if (self->w60) {
            PVec* v;
            void** it;
            for (it = PIter::Begin((PVec*)self->w60); v = Vec60(self), it != PIter::End(v); it++) {
                void* e = *it;
                if (e) { if (e) lbl_8054DA1C(e); }
            }
            PVEC_DELETE(v)
        }
        if (self->w50) {
            PVec* v;
            void** it;
            for (it = PIter::Begin((PVec*)self->w50); v = Vec50(self), it != PIter::End(v); it++) {
                void* e = *it;
                if (e) { if (e) lbl_8054DA1C(e); }
            }
            PVEC_DELETE(v)
        }
        void** sub = Sub(self);
        if (sub) {
            sub[0] = lbl_80498CC8;
            if (sub[5]) ((VDel*)sub[5])->v0(1);
            sub[5] = 0;
            fn_803A969C(sub, 0);
        }
        char* text = (char*)&self->vt14;
        if (text) {
            text += 4;
            if (text) fn_8039A7C4(text, 0);
        }
        fn_803C7BBC(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80540728, self) != 0) fn_80400E64(lbl_80540728, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803B15D8: draws the widget. Pushes a matrix on the draw object (lbl_8054EB38) when the offset, rotation or scale
// of the placement (+0x08) is not the identity, multiplies the current colour by the placement colour, draws the
// container at +0x2c (fn_803C93B4) and pops both.
struct MgmPoint { short x, y; MgmPoint() : x(0), y(0) {} MgmPoint(short a, short b) : x(a), y(b) {} };
union MgmColor { unsigned int v;  unsigned char c[4]; };          // c[0] = alpha
struct DrawNode {                                               // placement of a widget
    char p00[0x10];
    MgmColor color;                                             // 0x10: 0xFFFFFFFF = no colour change
    char p14[4];
    float angle;                                                // 0x18
    MgmPoint pivot;                                             // 0x1c
    char p20[4];
    MgmPoint pos;                                               // 0x24
    char p28[4];
    float scaleX, scaleY;                                       // 0x2c, 0x30
    MgmColor Color() const { return color; }
    MgmPoint Pivot() const { return pivot; }
    float Angle() const { return angle; }
    float ScaleX() const { return scaleX; }
    float ScaleY() const { return scaleY; }
};
struct DrawTr { char p00[8]; DrawNode* node; char p0c[0x20]; void* cont; DrawNode* Node() const { return node; } };
struct DrawState {                                              // global draw state (lbl_8054EB28)
    char p00[0xa4];
    unsigned char colorTop;                                     // 0xa4
    char pa5[3];
    MgmColor colors[12];                                        // 0xa8
    char pd8[0xb4];
    unsigned char drawHidden;                                   // 0x18c: draw widgets with alpha 0 too
    void Tint(const MgmColor& t) {
        MgmColor* top = &colors[colorTop];
        top->c[3] = (unsigned long)(top->c[3] * t.c[3]) / 255;
        top->c[2] = (unsigned long)(top->c[2] * t.c[2]) / 255;
        top->c[1] = (unsigned long)(top->c[1] * t.c[1]) / 255;
        top->c[0] = (unsigned long)(top->c[0] * t.c[0]) / 255;
    }
    void PushColor() { colorTop++; colors[colorTop] = colors[colorTop - 1]; }
};
#define gDraw ((DrawState*)lbl_8054EB28)
struct MatrixStack {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void Push();                                        // 0x14
    virtual void Pop();                                         // 0x18
    virtual void Translate(float x, float y, float z);          // 0x1c
    virtual void Scale(float x, float y, float z);              // 0x20
    virtual void Rotate(float px, float py, float pz, float a); // 0x24
};
extern MatrixStack* lbl_8054EB38;
extern "C" {
void fn_803C93B4(void* cont, void* owner);
void fn_803E3CE0(void* g);
void fn_803E3DBC(void* g);
}
extern __declspec(section ".sdata2") const float lbl_80551008[3];   // constant pool: 2^-23 (tolerance), 1.0, 0.0
#define MGM_ONE lbl_80551008[1]
#define MGM_ZERO lbl_80551008[2]
inline float Eps() { return lbl_80551008[0]; }

extern "C" void fn_803B15D8(DrawTr* self) {
    bool visible = (self->cont && self->Node()->Color().c[0]) || gDraw->drawHidden;
    if (!visible) return;

    DrawNode* nd = self->Node();
    float x = nd->pos.x;
    float y = nd->pos.y;
    bool moved = x > Eps() || x < -Eps() || y > Eps() || y < -Eps();
    bool turned = nd->Angle() > Eps() || nd->Angle() < -Eps();
    bool scaled = nd->ScaleX() > MGM_ONE + Eps() || nd->ScaleX() < MGM_ONE - Eps()
               || nd->ScaleY() > MGM_ONE + Eps() || nd->ScaleY() < MGM_ONE - Eps();
    bool any = moved || turned || scaled;
    if (any) {
        lbl_8054EB38->Push();
        if (moved) lbl_8054EB38->Translate(x, y, MGM_ZERO);
        if (turned) lbl_8054EB38->Rotate(nd->Pivot().x, nd->Pivot().y, MGM_ZERO, nd->Angle());
        if (scaled) lbl_8054EB38->Scale(nd->ScaleX(), nd->ScaleY(), MGM_ONE);
    }
    fn_803E3CE0(gDraw);
    bool tinted = self->Node()->color.v != 0xffffffff;
    if (tinted) {
        gDraw->PushColor();
        gDraw->Tint(self->Node()->Color());
    }
    fn_803C93B4(self->cont, self);
    if (tinted) gDraw->colorTop--;
    fn_803E3DBC(gDraw);
    if (any) lbl_8054EB38->Pop();
}

// 0x803B1A48: bounding rectangle {x0, x1, y0, y1} of the widget's text container (+0x2c). A container with an empty
// rectangle of its own gives the union of the origin and of the rectangles of its visible children (property 47,
// TEXT_FIT_BBOX "Fit Bounding Box To Text", set -> laid out by fn_803C58D0, else the bounds of the child's four
// corners), with x1/y1 increased by |x0|/|y0| and x0/y0 = 0 when those are negative; otherwise the container's
// rectangle moved to the origin.
struct RRect {
    short x0, x1, y0, y1;
    RRect() { x0 = 0; x1 = 0; y0 = 0; y1 = 0; }
    MgmPoint Origin() const { return MgmPoint(x0, y0); }
    void Merge(const RRect& r) {
        x0 = x0 < r.x0 ? x0 : r.x0;
        x1 = x1 > r.x1 ? x1 : r.x1;
        y0 = y0 < r.y0 ? y0 : r.y0;
        y1 = y1 > r.y1 ? y1 : r.y1;
    }
    void Move(short dx, short dy) { x0 = x0 + dx; x1 = x1 + dx; y0 = y0 + dy; y1 = y1 + dy; }
};
struct RQuad { MgmPoint a, b, c, d; };                               // corners of a (rotated) rectangle
// ref-counted value: vtable slot 0 = deleting destructor, slot 8 = address of the value
struct RValue {
    virtual void dtor(long del);
    long refs;
    virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7();
    virtual const bool* Flag();
};
struct RRef {
    RValue* p;
    ~RRef() { if (p) { if (p->refs <= 1) { if (p) p->dtor(1); } else p->refs = p->refs - 1; } }
};
extern char lbl_8054EE20;
extern "C" void fn_803F3404(RRef* out, long id, void* defaults);      // default value of a property
struct RQuery {                                                       // query for one property
    RRef value; long id; long index; unsigned char flag;
    RQuery(long i) {
        {
            RRef a;
            fn_803F3404(&a, i, &lbl_8054EE20);
            value.p = a.p;
            if (value.p) value.p->refs = value.p->refs + 1;
        }
        id = i;
        index = -1;
        flag = 0;
    }
};
struct RShape {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void Corners(RQuad* out);                                   // 0x4c
};
struct RChild {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual RRef Property(const RQuery& q);                           // 0x38
    char p04[0x10];
    RShape* shape;                                                    // 0x14
    char p18[0x15];
    unsigned char flags;                                              // 0x2d: bit 0 = visible
};
struct RCont { char p00[0x24]; RChild** items; long count; RChild* Item(unsigned long i) const { return items[i]; } };
extern "C" {
int fn_802AAD6C(int v);                                               // abs
long fn_803A98B8(void* child, const RQuery& q);                       // bit 0 = the child has the property
void fn_803B2118(void* self);
void fn_803C58D0(void* shape, RRect* out, void* arg);
long fn_803CA070(void* cont);                                         // 1 when the container's rectangle is empty
void fn_803CA0B0(void* cont, RRect* out);
void fn_80403580(short* in, short* out);
}
extern __declspec(section ".sdata2") const bool lbl_8055128C;   // 0: value of an unset flag property
inline bool RFlag(const RRef& r) { const bool* v = r.p->Flag(); return !v ? lbl_8055128C : *v; }
inline RCont* Cont(WD* w) { return (RCont*)w->p2c; }
extern "C" RRect* fn_803B1A48(WD* self, RRect* out) {
    RCont* cont = Cont(self);
    if (cont) {
        if (fn_803CA070(cont)) {
            out->x0 = 0;
            out->x1 = 0;
            out->y0 = 0;
            out->y1 = 0;
            RQuad quad;
            RRect r;
            long n = cont->count;
            for (long i = 0; i < n; i++) {
                RChild* ch = cont->Item(i);
                if (ch->flags & 1) {
                    fn_803B1F64(self, (WKey*)ch);
                    bool fit = (fn_803A98B8(ch, RQuery(47)) & 1) && RFlag(ch->Property(RQuery(47)));
                    if (fit) {
                        fn_803C58D0(ch->shape, &r, 0);
                        out->Merge(r);
                    } else {
                        ch->shape->Corners(&quad);
                        fn_80403580((short*)&quad, (short*)&r);
                        out->Merge(r);
                    }
                    fn_803B2118(self);
                }
            }
            if (out->x0 < 0) {
                out->x1 = out->x1 + (short)fn_802AAD6C(out->x0);
                out->x0 = 0;
            }
            if (out->y0 < 0) {
                out->y1 = out->y1 + (short)fn_802AAD6C(out->y0);
                out->y0 = 0;
            }
        } else {
            fn_803CA0B0(cont, out);
            out->Move(-out->Origin().x, -out->Origin().y);
        }
    }
    return out;
}
