// Magma timing TU, packet D0771 (speed mode = default "magma" profile).
// The file needs the speed register-save style for 5-register functions (_savegpr from 5): the pragma below.
#pragma use_lmw_stmw off
// Vtable stores and class-id getters (fn_804128B0, fn_80412914, fn_80412A0C), the deleting destructor
// fn_804128C0 / fn_80412A20, and the visitor family fn_80412A9C..fn_80412F7C that walks the child arrays
// of an object (obj+4/+8, obj+0x18/+0x1c) and forwards to the sub-objects at +0x54/+0x70/+0x8c/+0xa8.
// Virtual slot = (offset - 8) / 4.

struct TObj {                                      // any object with a vtable used here (only the slots used)
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void* a);
    virtual void v5(void* a);
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void* v16();
};

struct TSelf { void* vptr; void* w4; };            // first argument: vptr + one word at +4
struct TElem { char pad[0xc]; long kind; TObj* target; };

#define TM_P(p, off) (*(void**)((char*)(p) + (off)))
#define TM_L(p, off) (*(long*)((char*)(p) + (off)))
#define TM_T(p, off) (*(TObj**)((char*)(p) + (off)))

extern char lbl_8049F6C0[], lbl_8049F6D0[];        // vtables (registrar / class kit)
extern char lbl_8049F590[], lbl_8049F650[], lbl_8049F5F0[], lbl_8049F510[];   // static object addresses
extern unsigned long lbl_80551450, lbl_80551460, lbl_80551458, lbl_80551448;  // class ids
extern char lbl_8054F008, lbl_8054F010, lbl_8054F018, lbl_8054F020;           // lazy-init flags
extern void* lbl_8054F00C, *lbl_8054F014, *lbl_8054F01C, *lbl_8054F024;       // lazily stored pointers
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)

extern "C" {
unsigned long fn_804061C8(void* obj);               // child count of obj
void* fn_804061E4(void* obj, unsigned long i);      // child i of obj (element record)
void fn_80407400(void* a, void* b);
void fn_804164C4(void* a, void* b);
void fn_8041304C(void* a, void* b);
void fn_80412A9C(TSelf* self, TObj* obj);
void fn_80412C2C(TSelf* a, TObj* b);
void fn_80412DC0(TSelf* a, TObj* b);
void fn_80412E98(TSelf* a, TObj* b);
void fn_80412D18(TSelf* a, TObj* b);
void fn_80412C90(TSelf* a, TObj* b);
}

// 0x804128B0: vptr = lbl_8049F6C0
extern "C" void* fn_804128B0(void* self) { *(void**)self = lbl_8049F6C0; return self; }

// 0x804128C0: scalar deleting destructor without a base call
extern "C" void* fn_804128C0(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80412910: empty
extern "C" void fn_80412910() {}

// NONMATCHING: 93% compare chain: original emits "bne next; b body" per id (bodies after the chain); same logic
// 0x80412914: class-id getter; each id returns the address of its lazily initialised static pointer
extern "C" void* fn_80412914(void* self, unsigned long id) {
    if (id != lbl_80551450) {
        if (id != lbl_80551460) {
            if (id != lbl_80551458) {
                if (id != lbl_80551448) return 0;
                goto c3;
            }
            goto c2;
        }
        goto c1;
    }
c0:
    if (!lbl_8054F008) { lbl_8054F00C = lbl_8049F590; lbl_8054F008 = 1; }
    return &lbl_8054F00C;
c1:
    if (!lbl_8054F010) { lbl_8054F014 = lbl_8049F650; lbl_8054F010 = 1; }
    return &lbl_8054F014;
c2:
    if (!lbl_8054F018) { lbl_8054F01C = lbl_8049F5F0; lbl_8054F018 = 1; }
    return &lbl_8054F01C;
c3:
    if (!lbl_8054F020) { lbl_8054F024 = lbl_8049F510; lbl_8054F020 = 1; }
    return &lbl_8054F024;
}

// 0x80412A0C: vptr = lbl_8049F6D0, word +4 = value
extern "C" void fn_80412A0C(TSelf* self, void* value) {
    self->vptr = lbl_8049F6D0;
    self->w4 = value;
}

// 0x80412A20: scalar deleting destructor without a base call (same shape as fn_804128C0)
extern "C" void* fn_80412A20(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80412A70: five dead branches to 0x80412A84, which tail-calls fn_80412C2C
// NONMATCHING: 16% five dead branches to the tail call are not reproduced (logic = tail call)
extern "C" void fn_80412A70(TSelf* a, TObj* b) { fn_80412C2C(a, b); }

// 0x80412A88: tail call fn_80412DC0
extern "C" void fn_80412A88(TSelf* a, TObj* b) { fn_80412DC0(a, b); }

// 0x80412A8C..0x80412A98: tail calls fn_80412E98
extern "C" void fn_80412A8C(TSelf* a, TObj* b) { fn_80412E98(a, b); }
extern "C" void fn_80412A90(TSelf* a, TObj* b) { fn_80412E98(a, b); }
extern "C" void fn_80412A94(TSelf* a, TObj* b) { fn_80412E98(a, b); }
extern "C" void fn_80412A98(TSelf* a, TObj* b) { fn_80412E98(a, b); }

#pragma dont_inline on
// 0x80412A9C: if obj has children: fn_80407400(obj->c, self->w4); for each child i:
//             child->kind 0x11/0x12/0x15 -> child->target->v5(self->w4)
extern "C" void fn_80412A9C(TSelf* self, TObj* obj) {
    if (fn_804061C8(obj)) {
        fn_80407400(TM_P(obj, 0xc), self->w4);
        for (unsigned long i = 0; i < fn_804061C8(obj); i++) {
            TObj* e = (TObj*)fn_804061E4(obj, i);
            e->v5(self->w4);
            switch (TM_L(e, 0xc)) {
            case 0x11: TM_T(e, 0x10)->v5(self->w4); break;
            case 0x12: TM_T(e, 0x10)->v5(self->w4); break;
            case 0x15: TM_T(e, 0x10)->v5(self->w4); break;
            }
        }
    }
}

#pragma dont_inline off
// 0x80412BAC: dead virtual-call thunks; logic = tail call fn_80412A9C
// NONMATCHING: 3% dead branches and virtual thunks (7 copies) not reproduced (logic = tail call)
extern "C" void fn_80412BAC(TSelf* self, TObj* obj) { fn_80412A9C(self, obj); }

// 0x80412C2C: fn_80412A9C(self, obj); t = obj->+0x10; if (t && t->+8) t->v4(self)
extern "C" void fn_80412C2C(TSelf* self, TObj* obj) {
    fn_80412A9C(self, obj);
    TObj* t = TM_T(obj, 0x10);
    if (t && TM_L(t, 8)) t->v4(self);
}

// 0x80412C90: obj->v5(self->w4); for i < obj->+8: obj->+4[i]->v4(self)
extern "C" void fn_80412C90(TSelf* self, TObj* obj) {
    obj->v5(self->w4);
    unsigned long n = *(unsigned long*)((char*)obj + 8);
    for (unsigned long i = 0; i < n; i++) ((TObj**)TM_P(obj, 4))[i]->v4(self);
}

// 0x80412D18: obj->v5(self->w4); for i < obj->+8: obj->+4[i]->v4(self); fn_804164C4(self->w4, obj->v16())
extern "C" void fn_80412D18(TSelf* self, TObj* obj) {
    unsigned long i;
    unsigned long n;
    unsigned long offset;
    TObj* child;
    obj->v5(self->w4);
    n = *(unsigned long*)((char*)obj + 8);
    i = 0;
    offset = 0;
    for (; i < n; offset += sizeof(void*), i++) {
        child = *(TObj**)((char*)TM_P(obj, 4) + offset);
        child->v4(self);
    }
    fn_804164C4(self->w4, obj->v16());
}

// 0x80412DC0: obj->v5(self->w4); fn_80412A9C(self, obj); t = obj->+0x10, if (t && t->+8) t->v4(self);
//             obj->+0x14->v4(self); for i < obj->+0x1c (signed): obj->+0x18[i]->v4(self)
#pragma push
#pragma opt_strength_reduction off
extern "C" void fn_80412DC0(TSelf* self, TObj* obj) {
    obj->v5(self->w4);
    fn_80412A9C(self, obj);
    TObj* t = TM_T(obj, 0x10);
    if (t && TM_L(t, 8)) t->v4(self);
    TM_T(obj, 0x14)->v4(self);
    long n = TM_L(obj, 0x1c);
    for (long i = 0; i < n; i++) ((TObj**)TM_P(obj, 0x18))[i]->v4(self);
}
#pragma pop

// 0x80412E98: same logic as fn_80412DC0
#pragma push
#pragma opt_strength_reduction off
extern "C" void fn_80412E98(TSelf* self, TObj* obj) {
    obj->v5(self->w4);
    fn_80412A9C(self, obj);
    TObj* t = TM_T(obj, 0x10);
    if (t && TM_L(t, 8)) t->v4(self);
    TM_T(obj, 0x14)->v4(self);
    long i;
    long n = TM_L(obj, 0x1c);
    for (i = 0; i < n; i++) ((TObj**)TM_P(obj, 0x18))[i]->v4(self);
}
#pragma pop

// 0x80412F70, 0x80412F74, 0x80412F78: tail calls fn_8041304C
extern "C" void fn_80412F70(void* a, void* b) { fn_8041304C(a, b); }
extern "C" void fn_80412F74(void* a, void* b) { fn_8041304C(a, b); }
extern "C" void fn_80412F78(void* a, void* b) { fn_8041304C(a, b); }

// 0x80412F7C: fn_8041304C(self, obj); then forward v4(self) to the four sub-objects whose flag word is set
extern "C" void fn_80412F7C(TSelf* self, TObj* obj) {
    fn_8041304C(self, obj);
    if (TM_L(obj, 0x5c)) ((TObj*)((char*)obj + 0x54))->v4(self);
    if (TM_L(obj, 0x78)) ((TObj*)((char*)obj + 0x70))->v4(self);
    if (TM_L(obj, 0x94)) ((TObj*)((char*)obj + 0x8c))->v4(self);
    if (TM_L(obj, 0xb0)) ((TObj*)((char*)obj + 0xa8))->v4(self);
}

// 0x80413044, 0x80413048: tail calls fn_8041304C
extern "C" void fn_80413044(void* a, void* b) { fn_8041304C(a, b); }
extern "C" void fn_80413048(void* a, void* b) { fn_8041304C(a, b); }
