// Magma widget TU, packet D0670 (13 functions, 0x803CD238-0x803CD66C, speed mode = the default "magma" profile).
// Widgets keep a 2-short position at +0x58 (x, y); the globals below are Magma singletons / allocator / pool hooks.

struct Vec2s { short x, y; };                         // widget position (+0x58 x, +0x5a y)
struct MgmWidget { char pad[0x58]; Vec2s pos; };

// the global display/manager object (virtual calls v3, v4, v5 used)
struct MgmDisplay {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(float x, float y, float z);
};
extern void* lbl_8054EB38;                            // manager object pointer (8 bytes, @sda21)
extern unsigned char lbl_805403B0[];                  // pool singleton; byte +8 selects the pool allocator
extern char lbl_80542E90[];                           // registry pool (0x20 bytes)
extern char lbl_80542F00[];                           // object table (0x1E4 bytes), its address is returned
extern char lbl_80497488[];                           // vtables of the created object (ctor chain)
extern char lbl_8049C9E0[];
extern char lbl_80499054[];
extern unsigned long lbl_8054EE74;                    // default 2-short value (4 bytes, @sda21)
extern void* (*lbl_8054DA18)(unsigned long, unsigned long);   // allocator hook (new)
extern void (*lbl_8054DA1C)(void*);                   // delete hook

extern "C" {
void fn_803C92AC(void* self, void* src);                     // base-class step (no return used)
void fn_803C93AC(void* self);                         // widget refresh
void fn_803C9168(void* self, long del);               // base destructor
void* fn_80400B98(void* pool);                        // pool allocator
long fn_80400FC8(void* pool, void* obj);              // pool: nonzero if obj is in the pool
void fn_80400E64(void* pool, void* obj);              // pool: release obj
void fn_802A5A10(void* p);                            // operator delete
}

// virtual target of the forwarding thunks (slot 0x68 = v24: r3 = b, r4 = a)
struct Target {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(void* a);
};

// the source of a position (virtual v8 returns the position, or 0)
struct PosSource {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual const Vec2s* v8();
};

// created widget object: vtable words at +0, reference count at +4, position at +8
struct Created { void* vptr; long ref; Vec2s pos; };

// Position copies transfer both signed coordinates in one word.
union PackedPosition { Vec2s value; unsigned long word; };

// 0x803CD238: refresh: display->v3(); display->v5(x, y, 0.0f); fn_803C93AC(self); display->v4()
extern "C" void fn_803CD238(MgmWidget* self) {
    MgmDisplay* d = (MgmDisplay*)lbl_8054EB38;
    d->v3();
    d = (MgmDisplay*)lbl_8054EB38;
    d->v5((float)self->pos.x, (float)self->pos.y, 0.0f);
    fn_803C93AC(self);
    ((MgmDisplay*)lbl_8054EB38)->v4();
}

// 0x803CD2E0: forward to the second argument's slot 0x68 (tail call)
extern "C" void fn_803CD2E0(void* a, Target* b) { b->v24(a); }

// 0x803CD2FC: empty virtual slot
extern "C" void fn_803CD2FC() {}

// 0x803CD300: forward to the second argument's slot 0x68 (tail call), same as fn_803CD2E0
extern "C" void fn_803CD300(void* a, Target* b) { b->v24(a); }

// 0x803CD31C: empty virtual slot
extern "C" void fn_803CD31C() {}

// 0x803CD320: self refreshed by a double negation of the source position
extern "C" void fn_803CD320(MgmWidget* self, MgmWidget* src) {
    fn_803C92AC(self, src);
    struct { PackedPosition restored, negated, result, copy; } tmp;
    tmp.negated.value.x = -src->pos.x;
    tmp.negated.value.y = -src->pos.y;
    tmp.copy.word = tmp.negated.word;
    tmp.restored.value.x = -tmp.copy.value.x;
    tmp.restored.value.y = -tmp.copy.value.y;
    tmp.result.word = tmp.restored.word;
    self->pos.x = tmp.result.value.x;
    self->pos.y = tmp.result.value.y;
}

// 0x803CD3B8: scalar deleting destructor without base (delete when del > 0)
extern "C" void* fn_803CD3B8(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803CD3FC / 0x803CD408: address of the object table
extern "C" void* fn_803CD3FC() { return lbl_80542F00; }
extern "C" void* fn_803CD408() { return lbl_80542F00; }

// 0x803CD414: factory: allocate a created object (pool or hook), copy the negated position, store it in *out,
// bump its reference count and return it
extern "C" Created* fn_803CD414(Created** out, MgmWidget* src) {
    Created* p;
    if (lbl_805403B0[8]) {
        p = (Created*)fn_80400B98(lbl_805403B0);
    } else {
        p = (Created*)lbl_8054DA18(12, 0);
    }
    if (p) {
        struct { PackedPosition negated, copy; } tmp;
        tmp.negated.value.x = -src->pos.x;
        tmp.negated.value.y = -src->pos.y;
        tmp.copy.word = tmp.negated.word;
        p->vptr = lbl_80497488;
        p->ref = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80499054;
        p->pos.x = tmp.copy.value.x;
        p->pos.y = tmp.copy.value.y;
    }
    *out = p;
    if (p) p->ref = p->ref + 1;
    return p;
}

// 0x803CD4FC: position = -(source position), where the source is obj->v8() (or the default value)
extern "C" void fn_803CD4FC(MgmWidget* self, PosSource* obj) {
    const Vec2s* s = obj->v8();
    unsigned long w;
    w = !s ? lbl_8054EE74 : *(unsigned long*)s;
    Vec2s v = *(Vec2s*)&w;
    PackedPosition result, negated;
    negated.value.x = -v.x;
    negated.value.y = -v.y;
    result.word = negated.word;
    self->pos.x = result.value.x;
    self->pos.y = result.value.y;
}

// 0x803CD588: scalar deleting destructor (base destructor, then pool removal or the delete hook)
extern "C" void* fn_803CD588(void* self, short del) {
    if (self) {
        fn_803C9168(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80542E90, self)) fn_80400E64(lbl_80542E90, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803CD61C: scalar deleting destructor (delete hook when del > 0)
extern "C" void* fn_803CD61C(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
