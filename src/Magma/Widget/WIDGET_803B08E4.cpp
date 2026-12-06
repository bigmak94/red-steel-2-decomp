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
    virtual long s41(long);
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
void fn_803C811C(void* self);                        // base copy helper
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
    fn_803C811C(self);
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
// NONMATCHING: 97.8% extra constant load (li r4,0) hoisted above the p2c test; clamp shape
extern "C" long fn_803B0DC8(WD* self, long a1, long a2, long a3) {
    long r = 0;
    long v = 0;
    if (self->p2c) {
        v = ((VB*)self)->s41(0);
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
// NONMATCHING: 97.8% extra constant load (li r4,0) hoisted above the p2c test; clamp shape
extern "C" long fn_803B0E84(WD* self, long a1, long a2, long a3) {
    long r = 0;
    long v = 0;
    if (self->p2c) {
        v = ((VB*)self)->s41(0);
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
// NONMATCHING: 99.1% register allocation of the pair values
extern "C" void fn_803B10CC(WD* self, unsigned long* p) {
    unsigned long a = p[0];
    self->w58 = a;
    unsigned long b = p[1];
    self->w5c = b;
    long z = 0;
    if (a == 0 || b == 0) z = 1;
    if (z == 0) self->w54 = fn_803EA060(lbl_8054ECB0, p);
    else self->w54 = 0;
    self->s44 = -1;
    self->s46 = -1;
    self->s48 = -1;
}

// 0x803B114C: as fn_803B10CC, but only when flag != 0; the pair is taken from the caller
// NONMATCHING: 99.1% register allocation of the pair values
extern "C" void fn_803B114C(WD* self, unsigned long* p, long flag) {
    unsigned long a = p[0];
    self->w58 = a;
    unsigned long b = p[1];
    self->w5c = b;
    if (flag) {
        self->w58 = a;
        self->w5c = b;
        long z = 0;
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
// NONMATCHING: 99.0% vector search loop and push-back shape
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

struct PPair { long a, b; };                 // 8-byte result pair
struct PEnt2 { unsigned long key; char sub4[4]; long v8; long vC; };   // entry of the +0x50 vector

extern "C" {
void* fn_803B213C(void* self, void* src, void* b);
void fn_803B2194(void* self, void* src);
void fn_803B21D8(void* self, unsigned long* key);
}

// 0x803B1364: result pair = (entry.v8, entry.vC) of the entry with key *key in the +0x50 vector, else (0, 0);
// key 0 gives the pair (+0x58, +0x5c)
// NONMATCHING: 98.4% branch layout of the lookup loop
extern "C" void fn_803B1364(PPair* out, WD* self, unsigned long* key) {
    unsigned long k = *key;
    if (k == 0) {
        out->a = self->w58;
        out->b = self->w5c;
        return;
    }
    PVec* vec = (PVec*)self->w50;
    if (vec) {
        void** it = vec->data;
        void** end = vec->data + vec->size;
        while (it != end) {
            PEnt2* e = (PEnt2*)*it;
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
// NONMATCHING: 98.8% vector search and insert shape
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

// 0x803B0A14: destructor of the widget class (vtable store, the three pointer vectors +0x4c/+0x50/+0x60,
// the sub-object at +0x24, the first base at +0x14, the base destructor; registry or delete hook when del > 0)
// NONMATCHING: 90.5% destructor vector loops and sub-object tail approximated
extern "C" void* fn_803B0A14(WD* self, short del) {
    if (self) {
        self->vt0 = lbl_804993A0;
        PVec* v4c = (PVec*)self->w4c;
        if (v4c) {
            for (void** it = v4c->data; it != ((PVec*)self->w4c)->data + ((PVec*)self->w4c)->size; it++) {
                void* e = *it;
                if (e) {
                    if ((char*)e + 4) fn_8039A7C4((char*)e + 4, 0);
                    if (e) lbl_8054DA1C(e);
                }
            }
            v4c = (PVec*)self->w4c;
            if (v4c) {
                fn_803A0DE0(v4c, 0);
                if (v4c) lbl_8054DA1C(v4c);
            }
        }
        PVec* v60 = (PVec*)self->w60;
        if (v60) {
            for (void** it = v60->data; it != ((PVec*)self->w60)->data + ((PVec*)self->w60)->size; it++) {
                void* e = *it;
                if (e) lbl_8054DA1C(e);
            }
            v60 = (PVec*)self->w60;
            if (v60) {
                fn_803A0DE0(v60, 0);
                if (v60) lbl_8054DA1C(v60);
            }
        }
        PVec* v50 = (PVec*)self->w50;
        if (v50) {
            for (void** it = v50->data; it != ((PVec*)self->w50)->data + ((PVec*)self->w50)->size; it++) {
                void* e = *it;
                if (e) lbl_8054DA1C(e);
            }
            v50 = (PVec*)self->w50;
            if (v50) {
                fn_803A0DE0(v50, 0);
                if (v50) lbl_8054DA1C(v50);
            }
        }
        void* sub = (char*)self + 0x24;
        if (sub) {
            self->vt24 = lbl_80498CC8;
            void* p38 = *(void**)((char*)self + 0x38);
            if (p38) ((void (*)(void*, long))VOFF(p38, 8))(p38, 1);
            *(void**)((char*)self + 0x38) = 0;
            fn_803A969C(sub, 0);
        }
        if ((char*)self + 0x14) fn_8039A7C4((char*)self + 0x14, 0);
        fn_803C7BBC(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80540728, self) != 0) fn_80400E64(lbl_80540728, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803B15D8: per-frame widget draw. Decides from the transform (|x|, |y|, |z| against lbl_80551008) which of
// three changes to send to the draw object (lbl_8054EB38: slots +0x14 begin, +0x1C/+0x24/+0x20 setters, +0x18
// end), then draws through fn_803E3CE0/fn_803E3DBC and fn_803C93B4 with a colour scaled by the alpha bytes.
struct DrawTr { char p0[8]; void* p8; char pc[0x14]; };   // arg0: +0x08 node, +0x2c flag pointer
struct DrawNode {
    char p0[0x10]; long w10; char p14[4]; float f18; long w1c; char p20[4];
    short s24, s26; char p28[4]; float f2c; float f30;
};
struct Flt3 { float e0, e4, e8; };
extern Flt3 lbl_80551008;
extern void** lbl_8054EB38;
extern "C" {
void fn_803C93B4(long a, void* b);
void fn_803E3CE0(void* g);
void fn_803E3DBC(void* g);
}

// NONMATCHING: 54.0% float/paired-single code and colour arithmetic approximated
extern "C" void fn_803B15D8(DrawTr* arg0) {
    long en = 1;
    long v6 = 0;
    if (*(void**)((char*)arg0 + 0x2c) != 0) {
        DrawNode* nd = (DrawNode*)arg0->p8;
        if (((unsigned char*)&nd->w10)[0] != 0) v6 = 1;
    }
    char* G = (char*)lbl_8054EB28;
    if (v6 == 0 && *(unsigned char*)(G + 0x18c) == 0) en = 0;
    if (en == 0) return;

    DrawNode* nd = (DrawNode*)arg0->p8;
    float x = (float)nd->s24, y = (float)nd->s26;
    long sx = (x > lbl_80551008.e0 || x < -lbl_80551008.e0);
    long sy = (y > lbl_80551008.e0 || y < -lbl_80551008.e0);
    long sz = (nd->f18 > lbl_80551008.e0 || nd->f18 < -lbl_80551008.e0);
    long sw = (nd->f2c > lbl_80551008.e4 + lbl_80551008.e0 || nd->f2c < lbl_80551008.e4 - lbl_80551008.e0);
    long sv = (nd->f30 > lbl_80551008.e4 + lbl_80551008.e0 || nd->f30 < lbl_80551008.e4 - lbl_80551008.e0);
    long any = (sx || sy || sz || sw || sv);
    (void)sy;

    void** O = lbl_8054EB38;
    if (any) {
        ((void (*)(void*))VOFF(*O, 0x14))(O);
        if (sx || sy) ((void (*)(void*, void*, float, float, float))VOFF(*O, 0x1c))(O, &lbl_80551008, x, y, lbl_80551008.e8);
        if (sz) ((void (*)(void*, void*, float, float, float))VOFF(*O, 0x24))(O, &lbl_80551008, (float)nd->w1c, nd->f18, lbl_80551008.e8);
        if (sw || sv) ((void (*)(void*, void*, float, float, float))VOFF(*O, 0x20))(O, &lbl_80551008, nd->f2c, nd->f30, lbl_80551008.e4);
    }
    fn_803E3CE0(G);
    long a = nd->w10;
    long push = (a != -1);
    if (push) {
        unsigned long tmp = (unsigned long)nd->w10;
        unsigned char* tb = (unsigned char*)&tmp;
        *(unsigned char*)(G + 0xa4) = *(unsigned char*)(G + 0xa4) + 1;
        unsigned char i = *(unsigned char*)(G + 0xa4);
        *(unsigned long*)(G + 0xa8 + i * 4) = *(unsigned long*)(G + 0xa8 + (i - 1) * 4);
        unsigned char* c = (unsigned char*)(G + 0xa8 + *(unsigned char*)(G + 0xa4) * 4);
        c[3] = (unsigned char)((c[3] * tb[3]) / 255);
        c[2] = (unsigned char)((c[2] * tb[2]) / 255);
        c[1] = (unsigned char)((c[1] * tb[1]) / 255);
        c[0] = (unsigned char)((c[0] * tb[0]) / 255);
    }
    fn_803C93B4((long)*(void**)((char*)arg0 + 0x2c), arg0);
    if (push) *(unsigned char*)(G + 0xa4) = *(unsigned char*)(G + 0xa4) - 1;
    fn_803E3DBC(G);
    if (any) ((void (*)(void*))VOFF(*O, 0x18))(O);
}

// 0x803B1A48: bounding rectangle of the visible children of the container at +0x2c, merged into arg1
// ({minX, maxX, minY, maxY} as shorts at +0/+2/+4/+6); with no children arg1 is moved by the caller's offsets.
struct RRect { short a0, a2, a4, a6; };
struct RChild { char p0[0x14]; void* p14; char p18[0x15]; unsigned char f2d; };
struct RCont { char p0[0x24]; void** arr; long count; };
struct RRef { void* obj; };                          // ref-counted handle; the count is at obj+4
extern unsigned char lbl_8055128C;
extern void* lbl_8054EE20;
extern "C" {
long fn_802AAD6C();
long fn_803A98B8(void* node, void** out);
void fn_803B2118(void* self);
void fn_803C58D0(void* obj, short* out, long zero);
long fn_803CA070(void* cont);
void fn_803CA0B0(void* cont, RRect* r);
void fn_803F3404(void** out, long kind, void* cls);
void fn_80403580(short* in, short* out);
}

static void rref_release(void* obj) {
    if (!obj) return;
    unsigned long* rc = (unsigned long*)((char*)obj + 4);
    if (*rc <= 1) {
        if (*rc != 1) ((void (*)(void*, long))VOFF(obj, 8))(obj, 1);
    } else {
        *rc = *rc - 1;
    }
}

// NONMATCHING: 67.7% ref-counted temporaries and rect merge approximated
extern "C" RRect* fn_803B1A48(WD* self, RRect* arg1, short extraY) {
    RCont* cont = (RCont*)self->p2c;
    if (cont) {
        if (fn_803CA070(cont) != 0) {
            arg1->a0 = 0;
            arg1->a2 = 0;
            arg1->a4 = 0;
            arg1->a6 = 0;
            short r[4] = {0, 0, 0, 0};
            long i = 0;
            long off = 0;
            unsigned char tag = lbl_8055128C;
            (void)tag;
            while (i < cont->count) {
                RChild* ch = (RChild*)((void**)cont->arr)[off / 4];
                if (ch->f2d & 1) {
                    fn_803B1F64(self, (WKey*)ch);
                    void* h1 = 0;
                    fn_803F3404(&h1, 0x2f, &lbl_8054EE20);
                    void* t1 = h1;
                    if (t1) ((unsigned long*)((char*)t1 + 4))[0]++;
                    rref_release(t1);
                    void* sp40 = t1;
                    void* h2 = 0;
                    long hit = fn_803A98B8(ch, &sp40) & 1;
                    void* t2 = 0;
                    if (hit) {
                        fn_803F3404(&h2, 0x2f, &lbl_8054EE20);
                        t2 = h2;
                        if (t2) ((unsigned long*)((char*)t2 + 4))[0]++;
                        rref_release(t2);
                        void* sp20 = 0;
                        ((void (*)(void*, void*, void*))VOFF(*(void**)ch->p14, 0x38))(ch->p14, &sp20, &t2);
                        rref_release(sp20);
                        void* u = ((void* (*)(void*))VOFF(*(void**)sp20, 0x28))(sp20);
                        hit = u ? 1 : 0;
                    }
                    rref_release(t2);
                    rref_release(sp40);
                    if (hit) {
                        fn_803C58D0(ch->p14, r, 0);
                        if (arg1->a0 > r[0]) arg1->a0 = arg1->a0 < r[0] ? arg1->a0 : r[0];
                        if (arg1->a2 < r[1]) arg1->a2 = r[1];
                        if (arg1->a4 > r[2]) arg1->a4 = r[2];
                        if (arg1->a6 < r[3]) arg1->a6 = r[3];
                    } else {
                        RRect tmp;
                        ((void (*)(void*, void*))VOFF(*(void**)ch->p14, 0x4c))(ch->p14, &tmp);
                        fn_80403580((short*)&tmp, r);
                        if (arg1->a0 > r[0]) arg1->a0 = arg1->a0 < r[0] ? arg1->a0 : r[0];
                        if (arg1->a2 < r[1]) arg1->a2 = r[1];
                        if (arg1->a4 > r[2]) arg1->a4 = r[2];
                        if (arg1->a6 < r[3]) arg1->a6 = r[3];
                    }
                    fn_803B2118(self);
                }
                i++;
                off += 4;
            }
            if (arg1->a0 < 0) {
                arg1->a2 = arg1->a2 + (short)fn_802AAD6C();
                arg1->a0 = 0;
            }
            if (arg1->a4 < 0) {
                arg1->a6 = arg1->a6 + (short)fn_802AAD6C();
                arg1->a4 = 0;
            }
        } else {
            fn_803CA0B0(cont, arg1);
            short d0 = -arg1->a0;
            short d1 = -extraY;
            arg1->a0 = arg1->a0 + d0;
            arg1->a2 = arg1->a2 + d0;
            arg1->a4 = arg1->a4 + d1;
            arg1->a6 = arg1->a6 + d1;
        }
    }
    return arg1;
}
