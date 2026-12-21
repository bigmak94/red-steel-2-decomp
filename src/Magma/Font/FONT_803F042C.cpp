// Magma "MGM:Font" packet D0714 (0x803F042C-0x803F33EC). Speed mode = default "magma" profile.
// Object layout: vptr at +0, fn ptrs at +4/+8/+0xC, handle words at +0x10.., flag bytes at +0x1E0..+0x1E2.
// Main part: the registry of the 116 Magma widget properties (fn_803F1058), the slot tables that hold one property
// object per id, and the reference-counted value objects.

#define VT(o, off) ((*(void***)(o))[(off) / 4])

// virtual-slot classes: a declared index k is at vptr + 8 + 4k in this build; a target offset T is index (T - 8) / 4
struct SA { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(); virtual void v7(); virtual long v8(); };
struct SB { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual long v6(long, void*); };
struct SC { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(); virtual long v7(long, long*, void*); };
struct SF { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(); virtual void v7(); virtual void v8(); virtual long v9(long, void*); };
struct SG { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void* v10(long, void*); };
struct SH { virtual void v0(); virtual long v1(); virtual long v2(); };
struct SI { virtual void v0(long); };
struct SVirt3 { virtual void v0(); virtual void v1(); virtual void v2(); virtual long v3(void*); };

extern void* lbl_8055122C;
extern void* lbl_80551228;
extern char lbl_8049CAC8[];
extern char lbl_8049CC0C[];
extern void* lbl_8054EE40;
extern void (*lbl_8054DA1C)(void*);
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void fn_803F33AC();
extern "C" void fn_803F33EC();
extern "C" void __destroy_new_array3(void* p, void* dtor, void* dtor2, long n);

// 0x803F042C: (tag object) nonzero if the virtual test on obj returns nonzero
extern "C" long fn_803F042C(void* unused, void* obj) {
    long r;
    if (obj) r = ((SVirt3*)obj)->v3(lbl_8055122C);
    else r = 0;
    return r != 0;
}

// 0x803F047C: returns a if b is one of the two tag globals, else 0
extern "C" void* fn_803F047C(void* a, void* b) {
    if (b == lbl_8055122C) return a;
    if (b == lbl_80551228) return a;
    return 0;
}

// 0x803F049C: same test as fn_803F047C
extern "C" void* fn_803F049C(void* a, void* b) {
    if (b == lbl_8055122C) return a;
    if (b == lbl_80551228) return a;
    return 0;
}

// 0x803F04BC: tag global accessor
extern "C" void* fn_803F04BC() { return lbl_8055122C; }

// NONMATCHING: 90.6% placement new adds a null test that is never taken; logic verified
// 0x803F04C4: constructor (vptr lbl_8049CAC8, zeroed words, 0x74-word table at +0x10 cleared twice as in the original)
struct SlotTable { unsigned long slot[0x74]; SlotTable() : slot() {} };
inline void* operator new(unsigned long, void* p) { return p; }
extern "C" char* fn_803F04C4(char* self) {
    *(unsigned long*)(self + 4) = 0;
    *(unsigned long*)(self + 8) = 0;
    *(unsigned long*)(self + 0xc) = 0;
    *(char**)self = lbl_8049CAC8;
    new (self + 0x10) SlotTable;
    *(unsigned char*)(self + 0x1e0) = 0;
    *(unsigned char*)(self + 0x1e1) = 0;
    *(unsigned char*)(self + 0x1e2) = 0;
    memset(self + 0x10, 0, 0x1d0);
    return self;
}

// 0x803F0544: test self->v8(); create an object with the factory at +4, call its virtual pair, then
// the callback at +8 with (arg2, arg1, 5). Returns 1 unless the test failed.
extern "C" long fn_803F0544(char* self, long arg1, void* arg2) {
    if (((SA*)self)->v8() == 0) {
        void* r31;
        void* (*fac)(void*) = *(void* (**)(void*))(self + 4);
        if (fac) r31 = fac(arg2);
        else r31 = 0;
        if (r31 != 0) {
            void* t = ((SA*)r31)->v6();
            long res = ((SB*)t)->v6(arg1, r31);
            if (res == 0) {
                if (*(void**)(self + 8)) {
                    ((void (*)(void*, long, long))(*(void**)(self + 8)))(arg2, arg1, 5);
                }
            }
        }
        return 1;
    }
    return 0;
}

// 0x803F0630: as fn_803F0544 but stores the callback result (cb(arg3, arg1)) through arg2
#pragma push
#pragma use_lmw_stmw off
extern "C" long fn_803F0630(char* self, long arg1, long* arg2, void* arg3) {
    if (((SA*)self)->v8() == 0) {
        void* r31;
        void* (*fac)(void*) = *(void* (**)(void*))(self + 4);
        if (fac) r31 = fac(arg3);
        else r31 = 0;
        if (r31 != 0) {
            void* t = ((SA*)r31)->v6();
            long res = ((SC*)t)->v7(arg1, arg2, r31);
            if (res == 0) {
                long v;
                long (*cb)(void*, long) = *(long (**)(void*, long))(self + 0xc);
                if (cb) v = cb(arg3, arg1);
                else v = 0;
                *arg2 = v;
            }
        }
        return 1;
    }
    return 0;
}
#pragma pop

#pragma use_lmw_stmw off
struct SV8 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void* v8(); };
struct SV6 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void* v6(); };
struct SV4 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void* v4(void*, void*, void*, void*); };
struct SV3 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*, void*, void*); };
// counted reference to a value object {vptr, refCount}
struct ValueRef {
    void* p;
    ValueRef(void* v) : p(v) { if (p) ((long*)p)[1] += 1; }
    ValueRef(const ValueRef& o) : p(o.p) { if (p) ((long*)p)[1] += 1; }
    ~ValueRef() {
        if (p) {
            long* rc = (long*)((char*)p + 4);
            if (*rc <= 1) {
                if (p) ((SI*)p)->v0(1);
            } else *rc -= 1;
        }
    }
};
struct SRef4 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual ValueRef v4(void*, void*); };
struct SRef12 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual ValueRef v12(void*); };
// 0x803F071C: lookup-and-dispatch: c = a->v(0x28)(); if c == 0 use the factory at +4 and a->v(0x20)/v(0x18) chain,
// else call c->v(0x18) with a temp out and release it. Returns 0, 1 or the object from the chain.
extern "C" void fn_803F3AA8(void* a, void* b, void* c);
extern "C" long fn_803F071C(char* a, char* b, void* cc, void* d, void* e) {
    void* c = ((SV8*)a)->v8();
    if (c == 0) {
        void* (*fac)(void*) = *(void* (**)(void*))(a + 4);
        void* r = fac ? fac(e) : 0;
        if (r != 0) {
            void* t = ((SV6*)r)->v6();
            void* r2 = ((SV4*)t)->v4(b, cc, d, r);
            if (r2 != 0) {
                void (*f)(void*, void*, void*) = *(void (**)(void*, void*, void*))(a + 8);
                if (f) f(e, b, d);
            }
            return (long)r2;
        }
    } else {
        if (*(long*)(b + 8) != -1) {
            ValueRef tmp = ((SRef4*)c)->v4(e, *(void**)b);
            fn_803F3AA8(tmp.p, *(void**)(b + 8), cc);
            ((SV3*)c)->v3(e, tmp.p, *(void**)b);
        } else {
            ((SV3*)c)->v3(e, cc, *(void**)b);
        }
        return 1;
    }
    return 0;
}

#pragma use_lmw_stmw on

// 0x803F08D0: current value of property b (+0 owner key, +8 component index or -1) as a counted reference.
// With an attached object (a->v(0x28)) the value comes from its v(0x18), reduced to one component by fn_803F47C4 when
// an index is given; otherwise from the object of the factory at +4; a null reference when there is none.
struct SV8k { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void* v8(void*); };
#ifdef RS2_NATIVE
extern "C" void fn_803F47C4(void** out, void* src, long n); // writes a counted reference to *out
#else
extern "C" ValueRef fn_803F47C4(void* src, long n);
#endif
extern "C" ValueRef fn_803F08D0(char* a, char* b, void* d) {
    void* c = ((SV8k*)a)->v8(b);
    if (c == 0) {
        void* (*fac)(void*) = *(void* (**)(void*))(a + 4);
        void* x = fac ? fac(d) : 0;
        if (x != 0) return ((SRef12*)x)->v12(b);
    } else {
        if (*(long*)(b + 8) != -1) {
            ValueRef whole = ((SRef4*)c)->v4(d, *(void**)b);
#ifdef RS2_NATIVE
            ValueRef part((void*)0);
            fn_803F47C4(&part.p, whole.p, *(long*)(b + 8));
            return part;
#else
            return fn_803F47C4(whole.p, *(long*)(b + 8));
#endif
        }
        return ((SRef4*)c)->v4(d, *(void**)b);
    }
    return ValueRef((void*)0);
}

// 0x803F0A3C / 0A44 / 0A4C: flag bytes at +0x1E0 / +0x1E1 / +0x1E2
extern "C" unsigned long fn_803F0A3C(char* self) { return *(unsigned char*)(self + 0x1e0); }
extern "C" unsigned long fn_803F0A44(char* self) { return *(unsigned char*)(self + 0x1e1); }
extern "C" unsigned long fn_803F0A4C(char* self) { return *(unsigned char*)(self + 0x1e2); }

// 0x803F0A54: table entry self[0x10 + 4 * key->word1]
extern "C" void* fn_803F0A54(char* self, char* key) {
    return *(void**)(self + ((*(unsigned long*)(key + 4)) << 2) + 0x10);
}

// 0x803F0A68: returns the first test value if nonzero, else creates an object and returns its v11(arg1, obj)
extern "C" long fn_803F0A68(char* self, long arg1, void* arg2) {
    long c = ((SA*)self)->v8();
    if (c == 0) {
        void* r31;
        void* (*fac)(void*) = *(void* (**)(void*))(self + 4);
        if (fac) r31 = fac(arg2);
        else r31 = 0;
        if (r31 != 0) {
            void* t = ((SA*)r31)->v6();
            return ((SF*)t)->v9(arg1, r31);
        }
        return 0;
    }
    return c;
}

// 0x803F0B20: as fn_803F0A68 with v12 returning a pointer; returns arg2 when the test is nonzero
extern "C" void* fn_803F0B20(char* self, long arg1, void* arg2) {
    if (((SA*)self)->v8() == 0) {
        void* r31;
        void* (*fac)(void*) = *(void* (**)(void*))(self + 4);
        if (fac) r31 = fac(arg2);
        else r31 = 0;
        if (r31 != 0) {
            void* t = ((SA*)r31)->v6();
            return ((SG*)t)->v10(arg1, r31);
        }
        return 0;
    }
    return arg2;
}

// NONMATCHING: 94.4% the current id lives in a register (stack slot in the original); logic verified
// 0x803F0BE0: registers in a every property object of b that a does not have yet: walks the property ids of b
// (b->v12(previous id), 0 = start; valid ids are 1..0x73), builds the query {default value, id, -1, 0}, asks b->v8 for
// the property object and stores it with fn_803F0E08 when its slot in a is empty
#pragma use_lmw_stmw off
extern char lbl_8054EE20;
extern "C" long fn_803F0DB4(char* self, void* obj);
extern "C" void fn_803F0E08(char* self, SH* obj);
#ifdef RS2_NATIVE
extern "C" void fn_803F3404(ValueRef* out, long id, void* lbl); // writes a counted reference to *out
#else
extern "C" ValueRef fn_803F3404(long id, void* lbl);
#endif
inline bool PropIdValid(const long& id) { long i = id; bool ok = false; if ((unsigned long)(i - 1) <= 0x72) ok = true; return ok; }
struct SBM { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void* v8(void*); virtual void v9(); virtual void v10(); virtual void v11(); virtual long v12(long); };
// a query for one property: starts with the property's default value
struct PropQuery {
    ValueRef value; long id; long index; unsigned char flag;
#ifdef RS2_NATIVE
    PropQuery(long i) : value((void*)0), id(i), index(-1), flag(0) { fn_803F3404(&value, i, &lbl_8054EE20); }
#else
    PropQuery(long i) : value(fn_803F3404(i, &lbl_8054EE20)), id(i), index(-1), flag(0) {}
#endif
};
inline void* PropObject(char* b, long id) { PropQuery q(id); return ((SBM*)b)->v8(&q); }
extern "C" void fn_803F0BE0(char* a, char* b) {
    long id = ((SBM*)b)->v12(0);
    while (PropIdValid(id)) {
        void* res = PropObject(b, id);
        if (!fn_803F0DB4(a, res)) fn_803F0E08(a, (SH*)res);
        id = ((SBM*)b)->v12(id);
    }
}

#pragma use_lmw_stmw on
// 0x803F0D70: index of the first nonzero word at self[0x10 + 4 * i] for i in (idx, 0x74), else 0x74
#pragma push
#pragma function_align 4
extern "C" unsigned long fn_803F0D70(char* self, unsigned long idx) {
    unsigned long i = idx + 1;
    char* p = self + (i << 2);
    for (; i < 0x74; p += 4, i++) {
        if (*(unsigned long*)(p + 0x10)) return i;
    }
    return 0x74;
}
#pragma pop

// 0x803F0DB4: nonzero if the slot self[0x10 + 4 * obj->v1()] is set
extern "C" long fn_803F0DB4(char* self, void* obj) {
    return *(unsigned long*)(self + 0x10 + (((SH*)obj)->v1() << 2)) != 0;
}

// 0x803F0E08: stores obj in the slot self[0x10 + 4 * obj->v1()] and bumps the flag bytes
extern "C" void fn_803F0E08(char* self, SH* obj) {
    long idx = obj->v1();
    *(void**)(self + 0x10 + (idx << 2)) = obj;
    *(unsigned char*)(self + 0x1e0) += 1;
    long b1 = (obj->v2() & 2) != 0;
    *(unsigned char*)(self + 0x1e1) += b1;
    long b2 = (obj->v2() & 4) != 0;
    *(unsigned char*)(self + 0x1e2) += b2;
}

// NONMATCHING: 98.9% two saved registers swapped, constant 1 loaded directly; logic verified
// 0x803F0EC8: one-time set-up (flag lbl_8054EE38) after the property registry: walks the class tree from its root
// lbl_80550FC0 with fn_803E2984 (the walker keeps the path from the root in a stack); each class whose slot
// object (v3) differs from its parent's gets the parent's slot object (v11), and the parent's non-null factory and
// callbacks (+4, +8, +0xC) replace its own
extern "C" void fn_803F1058();
struct TreeWalk {                    // same layout as List in WIDGET_803E2438.cpp
    void* root;                      // +0x00
    void* current;                   // +0x04
    void* path[15];                  // +0x08
    long depth;                      // +0x44
    long mode;                       // +0x48
    long maxDepth;                   // +0x4C
};
extern "C" void fn_803E2984(TreeWalk* walk, long descend);
extern unsigned char lbl_8054EE38;
extern void* lbl_80550FC0;
struct SQ { virtual void v0(); virtual void v1(); virtual void v2(); virtual void* v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(void*); };
#pragma use_lmw_stmw off
extern "C" void fn_803F0EC8() {
    fn_803F1058();
    if (lbl_8054EE38 != 0) return;
    void* root = lbl_80550FC0;
    TreeWalk w;
    w.root = root;
    w.current = root;
    w.depth = 0;
    w.mode = 0;
    w.maxDepth = -1;
    w.path[0] = root;
    w.depth++;
    void** path = w.path;
    while (w.depth != 0) {
        long depth = w.depth;
        void* parent;
        void* node = path[(unsigned long)(depth - 1)];
        if (node != root) {
            parent = path[(unsigned long)(depth - 2)];
            node = depth != 0 ? node : 0;
            void* z1 = ((SQ*)parent)->v3();
            if (((SQ*)node)->v3() != z1) {
                void* z2 = ((SQ*)parent)->v3();
                ((SQ*)((SQ*)node)->v3())->v11(z2);
                void* from = ((SQ*)parent)->v3();
                void* to = ((SQ*)node)->v3();
                if (((long*)from)[1]) ((long*)to)[1] = ((long*)from)[1];
                if (((long*)from)[2]) ((long*)to)[2] = ((long*)from)[2];
                if (((long*)from)[3]) ((long*)to)[3] = ((long*)from)[3];
            }
        }
        fn_803E2984(&w, 1);
    }
    lbl_8054EE38 = 1;
}

#pragma use_lmw_stmw on
// 0x803F1054: tail call to the array destructor 0x803F33AC
extern "C" void fn_803F1054() { fn_803F33AC(); }

// ---- the property registry (table lbl_8054EE40), filled by fn_803F1058 ----
// One record per property of the Magma widgets. fn_803F3404 returns the default value of a property from `defaults`.
struct MgmPropertyDesc {
    void* vptr;                  // +0x00 lbl_8049CC0C
    unsigned long id;            // +0x04 index of the record in the table (0..0x73)
    const char* key;             // +0x08 identifier used in the data ("TEXT_WRAP")
    const char* label;           // +0x0C readable name of the authoring tool ("Wrap")
    unsigned char keyLength;     // +0x10 strlen(key)
    unsigned char flag;          // +0x11 0 for NONE, NAME, ID, NEIGHBOR, ITEMS_COUNT, PLAYING, ...; meaning unknown
    void* type;                  // +0x14 class id of the property's value type
    void* defaults[2];           // +0x18 owned default values (0 = none), released by fn_803F32C0
};
// Reference-counted value objects: vptr, reference count, and (except for the null value) a payload at +8.
struct MgmPool { char pad[8]; unsigned char active; char pad2[0x13]; };   // allocation pool of one value class
template <class T> struct MgmValue { void* vptr; long refCount; T value; };
struct MgmNullValue { void* vptr; long refCount; };

extern "C" void* fn_80400B98(void* pool);                      // allocation from a pool
extern "C" void* __construct_new_array(void* block, void* ctor, void* dtor, unsigned long size, unsigned long n);
extern "C" unsigned long strlen(const char* s);
extern void* (*lbl_8054DA18)(unsigned long size, long flags);  // Magma new hook
extern "C" char* fn_803F32C0(char* self, short del);
extern "C" char* fn_803F3378(char* self);
extern MgmPool lbl_8053F380, lbl_8053F444, lbl_80540388, lbl_805439A8, lbl_80547648, lbl_80548E9C, lbl_80548EC4, lbl_80548EEC;
extern char lbl_80497488[], lbl_8049C9E0[];                    // vtables of the two base classes of every value
extern char lbl_804972C8[], lbl_80497434[], lbl_80499020[], lbl_8049B130[], lbl_8049CA20[], lbl_8049CB70[], lbl_8049CBA4[], lbl_8049CBD8[];
// class ids of the value types (constants; names inferred from the properties that use them)
extern void* const lbl_80550E88;     // name
extern void* const lbl_80550E8C;     // string
extern void* const lbl_80550E90;     // number with fraction (rotation, font size, current value)
extern void* const lbl_80550E94;     // addressing mode
extern void* const lbl_80550E98;     // blending mode
extern void* const lbl_80550E9C;     // order
extern void* const lbl_80550EA0;     // orientation
extern void* const lbl_80550EA4;     // interpolation type
extern void* const lbl_80550EA8;     // horizontal alignment
extern void* const lbl_80550EAC;     // vertical alignment
extern void* const lbl_80550EB0;     // controller input
extern void* const lbl_80550EB4;     // header/footer position
extern void* const lbl_80550EB8;     // timing of an instance
extern void* const lbl_80550EBC;     // mask mode
extern void* const lbl_80550EC0;     // stretch mode
extern void* const lbl_80550EC4;     // colour
extern void* const lbl_80550EC8;     // boolean
extern void* const lbl_80550ECC;     // integer
extern void* const lbl_80550FE4;     // object reference
extern void* const lbl_80550FE8;     // point / size
extern void* const lbl_805510E4;     // rectangle
extern void* const lbl_80551140;     // texture
extern void* const lbl_80551144;     // texture region
extern void* const lbl_80551148;     // scale
extern void* const lbl_80551154;     // id
extern void* const lbl_80551234;     // character
extern const unsigned long lbl_80551280;                       // default payload of HAS_OBJECT
extern const unsigned long lbl_80551290;                       // default payload of OBJECT (0x80000000)
extern unsigned long lbl_8054D9C0;                             // default payload of FOCUSABLE_FRAME_INDEX (0)
extern unsigned long lbl_8054D9C4;                             // default payload of CHECKABLE_FRAME_INDEX (6)

#define MGM_FORCE_INLINE inline __attribute__((always_inline))

MGM_FORCE_INLINE void* MgmNewNullValue() {
    MgmNullValue* p;
    if (lbl_80547648.active) p = (MgmNullValue*)fn_80400B98(&lbl_80547648);
    else p = (MgmNullValue*)lbl_8054DA18(sizeof(MgmNullValue), 0);
    if (p) {
        p->vptr = lbl_80497488;
        p->refCount = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_8049CA20;
    }
    return p;
}

MGM_FORCE_INLINE void* MgmNewValue(MgmPool& pool, char* vtable, const unsigned long& value) {
    MgmValue<unsigned long>* p;
    if (pool.active) p = (MgmValue<unsigned long>*)fn_80400B98(&pool);
    else p = (MgmValue<unsigned long>*)lbl_8054DA18(sizeof(MgmValue<unsigned long>), 0);
    if (p) {
        p->vptr = lbl_80497488;
        p->refCount = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = vtable;
        p->value = value;
    }
    return p;
}

MGM_FORCE_INLINE void* MgmNewZeroValue() {
    MgmValue<unsigned long>* p;
    if (lbl_805439A8.active) p = (MgmValue<unsigned long>*)fn_80400B98(&lbl_805439A8);
    else p = (MgmValue<unsigned long>*)lbl_8054DA18(sizeof(MgmValue<unsigned long>), 0);
    if (p) {
        p->vptr = lbl_80497488;
        p->refCount = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_8049B130;
        p->value = 0;
    }
    return p;
}

// one byte of payload; the other three bytes of the word stay uninitialised, as in the original
MGM_FORCE_INLINE void* MgmNewByteValue(unsigned char value) {
    MgmValue<unsigned char>* p;
    if (lbl_8053F380.active) p = (MgmValue<unsigned char>*)fn_80400B98(&lbl_8053F380);
    else p = (MgmValue<unsigned char>*)lbl_8054DA18(sizeof(MgmValue<unsigned char>), 0);
    if (p) {
        p->vptr = lbl_80497488;
        p->refCount = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_804972C8;
        p->value = value;
    }
    return p;
}

// payload = 5 * direction + 4; the "unset" direction 0xFF is stored as 8, so the default payload is 0x2C
MGM_FORCE_INLINE void* MgmNewNeighborValue() {
    MgmValue<unsigned long>* p;
    if (lbl_80548EEC.active) p = (MgmValue<unsigned long>*)fn_80400B98(&lbl_80548EEC);
    else p = (MgmValue<unsigned long>*)lbl_8054DA18(sizeof(MgmValue<unsigned long>), 0);
    if (p) {
        unsigned char direction = 0xff;
        if (direction == 0xff) direction = 8;
        p->vptr = lbl_80497488;
        p->refCount = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_8049CBD8;
        p->value = direction * 5 + 4;
    }
    return p;
}

inline void MgmSetProperty(MgmPropertyDesc& d, unsigned long id, const char* key, const char* label, unsigned char flag,
                           void* const& type, void* default0, void* default1) {
    d.id = id;
    d.key = key;
    d.label = label;
    d.keyLength = (unsigned char)strlen(key);
    d.flag = flag;
    d.type = type;
    d.defaults[0] = default0;
    d.defaults[1] = default1;
}
#define MGM_PROPERTY(id, key, label, flag, type, default0, default1) \
    MgmSetProperty(((MgmPropertyDesc*)lbl_8054EE40)[id], id, key, label, flag, type, default0, default1)

// NONMATCHING: 80.3% the original addresses all strings from one pooled base register; logic verified (the original and
// this code were executed side by side: same allocations, same 116 records, with and without pools / failed allocations)
// 0x803F1058: allocates the registry and fills the 0x74 property descriptors
extern "C" void fn_803F1058() {
    void* second;                // the second default is created before the first
    void* first;
    lbl_8054EE40 = __construct_new_array(lbl_8054DA18(0x74 * sizeof(MgmPropertyDesc) + 0x10, 0), (void*)fn_803F3378,
                                         (void*)fn_803F32C0, sizeof(MgmPropertyDesc), 0x74);
    //           id, key, label, flag, value type, default values
    MGM_PROPERTY(0, "NONE", "", 0, lbl_8055122C, 0, 0);
    MGM_PROPERTY(1, "NAME", "Name", 0, lbl_80550E88, 0, 0);
    MGM_PROPERTY(2, "ID", "Id", 0, lbl_80551154, 0, 0);
    MGM_PROPERTY(3, "ADDRESSING_MODE_U", "Addressing Mode U", 1, lbl_80550E94, 0, 0);
    MGM_PROPERTY(4, "ADDRESSING_MODE_V", "Addressing Mode V", 1, lbl_80550E94, 0, 0);
    MGM_PROPERTY(5, "ALPHA_BLEND_FIRST", "Alpha Blend First", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(6, "BLENDING_MODE", "Blending Mode", 1, lbl_80550E98, 0, 0);
    MGM_PROPERTY(7, "OUTLINE_FLAG", "Outline Flag", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(8, "FILLED_FLAG", "Filled Flag", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(9, "TEXTURE_FLIP_X", "Flip X", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(10, "TEXTURE_FLIP_Y", "Flip Y", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(11, "TEXTURE_ROTATE_90DEG", "Rotate 90 degrees Clockwise", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(12, "TEXTURE_REGION", "Region", 1, lbl_80551144, 0, 0);
    MGM_PROPERTY(13, "TEXTURE_ACTUAL_SIZE", "Actual Size", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(14, "UNIFORM_COLOR", "Uniform Color", 1, lbl_80550EC4, 0, 0);
    MGM_PROPERTY(15, "COLOR_0", "Top Left Color", 1, lbl_80550EC4, 0, 0);
    MGM_PROPERTY(16, "COLOR_1", "Top Right Color", 1, lbl_80550EC4, 0, 0);
    MGM_PROPERTY(17, "COLOR_2", "Bottom Right Color", 1, lbl_80550EC4, 0, 0);
    MGM_PROPERTY(18, "COLOR_3", "Bottom Left Color", 1, lbl_80550EC4, 0, 0);
    MGM_PROPERTY(19, "SHADOW_COLOR", "Shadow Color", 1, lbl_80550EC4, 0, 0);
    MGM_PROPERTY(20, "SHADOW_OFFSET", "Shadow Offset", 1, lbl_80550FE8, 0, 0);
    second = MgmNewZeroValue();
    first = MgmNewNullValue();
    MGM_PROPERTY(21, "STRING", "String", 1, lbl_80550E8C, first, second);
    second = MgmNewZeroValue();
    first = MgmNewNullValue();
    MGM_PROPERTY(22, "STRING_RESOURCE", "String Resource", 1, lbl_80550FE4, first, second);
    MGM_PROPERTY(23, "STRING_LIMIT", "Limit", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(24, "PASSWORD_CHARACTER", "Password Character", 1, lbl_80551234, 0, 0);
    MGM_PROPERTY(25, "ORDER", "Order", 1, lbl_80550E9C, 0, 0);
    MGM_PROPERTY(26, "ORIENTATION", "Orientation", 1, lbl_80550EA0, 0, 0);
    MGM_PROPERTY(27, "SLIDER_MARGIN", "Margin", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(28, "SLIDER_SNAPPING", "Snapping", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(29, "RANGE_MIN", "Min", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(30, "RANGE_MAX", "Max", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(31, "CURRENT_VALUE", "Current Value", 1, lbl_80550E90, 0, 0);
    MGM_PROPERTY(32, "POSITION", "Position", 1, lbl_80550FE8, 0, 0);
    MGM_PROPERTY(33, "SIZE", "Size", 1, lbl_80550FE8, 0, 0);
    MGM_PROPERTY(34, "SCALE", "Scale", 1, lbl_80551148, 0, 0);
    MGM_PROPERTY(35, "ROTATION", "Rotation", 1, lbl_80550E90, 0, 0);
    MGM_PROPERTY(36, "ORIGIN", "Origin", 1, lbl_80550FE8, 0, 0);
    MGM_PROPERTY(37, "OUTLINE_WEIGHT", "Outline Weight", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(38, "OUTLINE_COLOR", "Outline Color", 1, lbl_80550EC4, 0, 0);
    MGM_PROPERTY(39, "INTERPOLATION_TYPE", "Interpolation Type", 1, lbl_80550EA4, 0, 0);
    MGM_PROPERTY(40, "FRAME_INDEX", "Frame Index", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(41, "TEXT_BOLD", "Bold", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(42, "TEXT_ITALIC", "Italic", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(43, "TEXT_UNDERLINE", "Underline", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(44, "TEXT_WRAP", "Wrap", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(45, "TEXT_CLIP", "Clip", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(46, "TEXT_ELLIPSIS", "Ellipsis", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(47, "TEXT_FIT_BBOX", "Fit Bounding Box To Text", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(48, "ALIGNMENT_VERTICAL", "Vertical Alignement", 1, lbl_80550EAC, 0, 0);
    MGM_PROPERTY(49, "ALIGNMENT_HORIZONTAL", "Horizontal Alignement", 1, lbl_80550EA8, 0, 0);
    MGM_PROPERTY(50, "FONT_SIZE", "Size", 1, lbl_80550E90, 0, 0);
    MGM_PROPERTY(51, "TEXT_LEADING", "Leading", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(52, "TEXT_TRACKING", "Tracking", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(53, "TEXT_RELATIVE_OFFSET_Y", "Relative Offset Y", 1, lbl_80550E90, 0, 0);
    MGM_PROPERTY(54, "TEXT_ABSOLUTE_OFFSET_Y", "Absolute Offset Y", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(55, "CONTROLLER_INPUT", "Controller Input", 1, lbl_80550EB0, 0, 0);
    MGM_PROPERTY(56, "NEIGHBOR", "Neighbor", 0, lbl_80550FE4, MgmNewNeighborValue(), 0);
    MGM_PROPERTY(57, "ENABLED", "Enabled", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(58, "PRESSED", "Pressed", 1, lbl_80550EC8, MgmNewByteValue(0xff), 0);
    MGM_PROPERTY(59, "SELECTED", "Selected", 1, lbl_80550EC8, MgmNewByteValue(0xff), 0);
    MGM_PROPERTY(60, "MOUSE_OVER", "Mouse Over", 1, lbl_80550EC8, MgmNewByteValue(0xff), 0);
    MGM_PROPERTY(61, "CHECKED", "Checked", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(62, "MAX_ITEMS_COUNT", "Max Items Count", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(63, "VISIBLE_ITEMS_COUNT", "Visible Items Count", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(64, "FIRST_VISIBLE_ITEM", "First Visible Item", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(65, "SPACING", "Spacing", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(66, "HEADER_FOOTER_POSITION", "Header/Footer Position", 1, lbl_80550EB4, 0, 0);
    MGM_PROPERTY(67, "WRAP_SELECTION", "Wrap Selection", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(68, "SLIDE_SELECTION", "Slide Selection", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(69, "AUTO_CENTER_SELECTION", "Auto Center Selection", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(70, "CURRENT_ITEM_INDEX", "Current Item Index", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(71, "ITEMS_COUNT", "Items Count", 0, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(72, "FRAME_RATE", "Frame Rate", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(73, "STATIC_BOUNDING_BOX", "Static Bounding Box", 1, lbl_805510E4, 0, 0);
    MGM_PROPERTY(74, "BOUNDING_BOX", "Bounding Box", 1, lbl_805510E4, 0, 0);
    MGM_PROPERTY(75, "BOUNDING_BOX_TYPE", "Bounding Box Type", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(76, "CURRENT_TIME", "Current Time", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(77, "CURRENT_FRAME_INDEX", "Current Frame Index", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(78, "PLAYING", "Playing", 0, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(79, "SINGLE_GLOBAL_SELECTION", "Single Global Selection", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(80, "DEFAULT_ELEMENT", "Default Element", 0, lbl_80550FE4, MgmNewByteValue(0xff), 0);
    MGM_PROPERTY(81, "TEXTURE_OBJECT", "Texture Object", 1, lbl_80551140, 0, 0);
    second = MgmNewZeroValue();
    first = MgmNewNullValue();
    MGM_PROPERTY(82, "MATERIAL_OBJECT", "Material Object", 1, lbl_80550FE4, first, second);
    MGM_PROPERTY(83, "FONTFAMILY_OBJECT", "FontFamily Object", 1, lbl_80550FE4, 0, 0);
    MGM_PROPERTY(84, "FONT_OBJECT", "Font Object", 1, lbl_80550FE4, 0, 0);
    MGM_PROPERTY(85, "INSTANCE_OBJECT", "Instance Object", 1, lbl_80550FE4, 0, 0);
    MGM_PROPERTY(86, "INSTANCE_OBJECT_TIMING", "Instance Timing", 1, lbl_80550EB8, 0, 0);
    MGM_PROPERTY(87, "ITEMS_OBJECT", "Items Object", 1, lbl_80550FE4, 0, 0);
    MGM_PROPERTY(88, "ITEMS_OBJECT_TIMING", "Items Timing", 1, lbl_80550EB8, 0, 0);
    MGM_PROPERTY(89, "HEADER_OBJECT", "Header Object", 1, lbl_80550FE4, 0, 0);
    MGM_PROPERTY(90, "HEADER_OBJECT_TIMING", "Header Timing", 1, lbl_80550EB8, 0, 0);
    MGM_PROPERTY(91, "FOOTER_OBJECT", "Footer Object", 1, lbl_80550FE4, 0, 0);
    MGM_PROPERTY(92, "FOOTER_OBJECT_TIMING", "Footer Timing", 1, lbl_80550EB8, 0, 0);
    MGM_PROPERTY(93, "KNOB_OBJECT", "Knob Object", 1, lbl_80550FE4, 0, 0);
    MGM_PROPERTY(94, "KNOB_OBJECT_TIMING", "Knob Timing", 1, lbl_80550EB8, 0, 0);
    MGM_PROPERTY(95, "TRACK_OBJECT", "Track Object", 1, lbl_80550FE4, 0, 0);
    MGM_PROPERTY(96, "TRACK_OBJECT_TIMING", "Track Timing", 1, lbl_80550EB8, 0, 0);
    MGM_PROPERTY(97, "ENTRYFIELD_OBJECT", "Entry Field Object", 1, lbl_80550FE4, 0, 0);
    MGM_PROPERTY(98, "ENTRYFIELD_OBJECT_TIMING", "Entry Field Timing", 1, lbl_80550EB8, 0, 0);
    MGM_PROPERTY(99, "CURSOR_OBJECT", "Cursor Object", 1, lbl_80550FE4, 0, 0);
    MGM_PROPERTY(100, "CURSOR_OBJECT_TIMING", "Cursor Timing", 1, lbl_80550EB8, 0, 0);
    MGM_PROPERTY(101, "INPUT_STATE", "Input State", 1, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(102, "HOTSPOT", "Hot Spot", 1, lbl_80550FE8, 0, 0);
    MGM_PROPERTY(103, "OBJECTS_COUNT", "Objects Count", 1, lbl_80550ECC, 0, 0);
    MGM_PROPERTY(104, "OBJECT", "Object", 1, lbl_80550FE4, MgmNewValue(lbl_8053F444, lbl_80497434, lbl_80551290), 0);
    MGM_PROPERTY(105, "HAS_OBJECT", "Has Object", 1, lbl_80550EC8, MgmNewValue(lbl_80540388, lbl_80499020, lbl_80551280), 0);
    MGM_PROPERTY(106, "DEFAULT_MATERIAL", "Default Material", 1, lbl_80550FE4, 0, 0);
    MGM_PROPERTY(107, "FOCUSABLE_FRAME_INDEX", "Focusable Frame Index", 1, lbl_80550ECC, MgmNewValue(lbl_80548EC4, lbl_8049CBA4, lbl_8054D9C0), 0);
    MGM_PROPERTY(108, "CHECKABLE_FRAME_INDEX", "Checked Frame Index", 1, lbl_80550ECC, MgmNewValue(lbl_80548E9C, lbl_8049CB70, lbl_8054D9C4), 0);
    MGM_PROPERTY(109, "DEFAULT_FOCUS_ELEMENT", "Default Focus Element", 0, lbl_80550FE4, MgmNewNeighborValue(), 0);
    MGM_PROPERTY(110, "MASKMODE", "Mask Mode", 0, lbl_80550EBC, 0, 0);
    MGM_PROPERTY(111, "IS_VALID", "Is Valid", 0, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(112, "SINGLE_EDGE", "Single Edge", 0, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(113, "SINGLE_CORNER", "Single Corner", 0, lbl_80550EC8, 0, 0);
    MGM_PROPERTY(114, "STRETCH_MODE", "Stretch Mode", 0, lbl_80550EC0, 0, 0);
    MGM_PROPERTY(115, "VISIBLE", "Visible", 0, lbl_80550EC8, 0, 0);
}

// 0x803F32C0: deleting destructor (vptr lbl_8049CC0C; the two owned pointers at +0x18/+0x1C get v0(1))
extern "C" char* fn_803F32C0(char* self, short del) {
    if (self) {
        *(char**)self = lbl_8049CC0C;
        for (unsigned long i = 0; i < 2; i++) {
            SI* o = *(SI**)(self + i * 4 + 0x18);
            if (o) o->v0(1);
        }
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F3378: constructor (vptr lbl_8049CC0C, zeroed words and bytes)
extern "C" char* fn_803F3378(char* self) {
    *(char**)self = lbl_8049CC0C;
    *(unsigned long*)(self + 4) = 0;
    *(unsigned long*)(self + 8) = 0;
    *(unsigned long*)(self + 0xc) = 0;
    *(unsigned char*)(self + 0x10) = 0;
    *(unsigned char*)(self + 0x11) = 0;
    *(unsigned long*)(self + 0x14) = 0;
    *(unsigned long*)(self + 0x18) = 0;
    *(unsigned long*)(self + 0x1c) = 0;
    return self;
}

// 0x803F33AC: destroys the array lbl_8054EE40 (element destructor fn_803F32C0, cookie fn_803F33EC)
extern "C" void fn_803F33AC() {
    __destroy_new_array3(lbl_8054EE40, (void*)fn_803F32C0, (void*)fn_803F33EC, 0);
    lbl_8054EE40 = 0;
}
