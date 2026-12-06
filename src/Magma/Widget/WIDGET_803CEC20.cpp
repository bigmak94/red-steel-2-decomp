// Magma widget helpers (pilot packet D0674, 0x803CEC20-0x803CF448): ref-counted holder/node objects, box
// comparisons, a class-id getter group. Magma speed mode = the default "magma" profile (no extra header).

extern unsigned char lbl_80543658[];              // object pool/map (byte +8 selects the pool allocator)
extern unsigned char lbl_80543680[];              // second pool/map of the same kind
extern unsigned long lbl_8054ED70;                // ref-count heap handle (passed to fn_803E58C8/590C)
extern unsigned long lbl_8054EEA8;                // static null holder (only its address is used)
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma operator new hook (size, flags)
extern void (*lbl_8054DA1C)(void*);               // Magma operator delete hook (called through a pointer)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_8049AEF0[], lbl_8049AF24[];   // vtables
extern unsigned long lbl_80551140, lbl_80551144, lbl_80551228;               // class ids
extern float lbl_8055114C;                        // 1.1920929e-7f (comparison epsilon)
extern float lbl_80549190[4];                     // default vector (zero)

extern "C" {
void* fn_80400B98(void* pool);                    // pool allocator: new
void* fn_80403578(void* key);                     // ref-holder lookup/attach (returns the node or 0)
void fn_8040350C(void* holder, void* node);       // ref-holder assign
void fn_803E58C8(unsigned long heap, void* p);    // add reference
void fn_803E590C(unsigned long heap, void* p);    // release reference
void* fn_803EFF80(void* self, long del);          // base-class destructor
long fn_80400FC8(void* map, void* key);           // map find
void fn_80400E64(void* map, void* key);           // map erase
void fn_802A5A10(void* p);                        // operator delete
void fn_804012E8(void* self, long del);           // base destructor (registrar kind)
void fn_803CF66C(void* out, void* a, void* b);    // out-of-packet helper
}

// Layouts used by this block
struct RefObj { void* vptr; long refs; void* target; };     // 0xC bytes: created by fn_803CEC20
struct Holder { void* node; };                              // first word = node pointer
struct Holder12 { char pad[0xc]; void* node; };             // holder at +0xC of an object
struct Vec4 { float x, y, z, w; };
struct Box8 { char pad[8]; float a, b, c, d; };             // floats at +8..+0x14
struct Virt {                                               // slot n at 8 + 4n (two header words)
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* v3(unsigned long a);                      // slot 0x14
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();                                     // slot 0x28
};

// 0x803CEC20: create a RefObj for a node (pooled or new 0xC block), attach the target, add one reference
// NONMATCHING: 97.4% the create flag takes r30 (target r31) and the release reloads the temp differently
extern "C" void fn_803CEC20(RefObj** out, void* arg1) {
    RefObj* obj;
    long created = 0;
    void* volatile sp8;
    if (lbl_80543658[8]) {
        obj = (RefObj*)fn_80400B98(lbl_80543658);
    } else {
        obj = (RefObj*)lbl_8054DA18(0xc, 0);
    }
    if (obj != 0) {
        sp8 = arg1 = fn_80403578((char*)arg1 + 0xc);
        if (arg1 != 0) fn_803E58C8(lbl_8054ED70, arg1);
        created = 1;
        obj->vptr = lbl_80497488;
        obj->refs = 0;
        obj->vptr = lbl_8049C9E0;
        obj->vptr = lbl_8049AEF0;
        obj->target = arg1;
        if (obj->target != 0) fn_803E58C8(lbl_8054ED70, obj->target);
    }
    *out = obj;
    if (obj != 0) obj->refs = obj->refs + 1;
    if (created && sp8 != 0) fn_803E590C(lbl_8054ED70, sp8);
}

// 0x803CED48: deleting destructor of a Holder (releases its node)
extern "C" void* fn_803CED48(Holder* self, short del) {
    if (self) {
        if (self->node) fn_803E590C(lbl_8054ED70, self->node);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803CEDB0: copy the 4 floats of the vector returned by a virtual call (or the zero vector) to +0x10
extern "C" void fn_803CEDB0(Vec4* self, Virt* src) {
    float* v = (float*)src->v8();
    if (!v) v = lbl_80549190;
    ((float*)self)[4] = v[0];
    ((float*)self)[5] = v[1];
    ((float*)self)[6] = v[2];
    ((float*)self)[7] = v[3];
}

// 0x803CEE1C: assign a node fetched through fn_803CEE6C into the holder at +0xC, release the local reference
extern "C" void fn_803CEE6C(void** out, Virt* src);
extern "C" void fn_803CEE1C(void* self, Virt* src) {
    void* local;
    fn_803CEE6C(&local, src);
    fn_8040350C((char*)self + 0xc, local);
    if (local) fn_803E590C(lbl_8054ED70, local);
}

// 0x803CEE6C: out = the node held by the holder a virtual call returns (or the static null holder); add a reference
extern "C" void fn_803CEE6C(void** out, Virt* src) {
    void* p = src->v8();
    unsigned long v;
    if (!p) p = &lbl_8054EEA8;
    v = *(unsigned long*)p;
    *(unsigned long*)out = v;
    if (v) fn_803E58C8(lbl_8054ED70, (void*)v);
}

// 0x803CEECC: address of the holder at +0xC (tail call of fn_80403578)
extern "C" void* fn_803CEECC(void* self) {
    return fn_80403578((char*)self + 0xc);
}

// 0x803CEED4: deleting destructor of a RefObj (releases the target; erased from the pool map or deleted)
extern "C" void* fn_803CEED4(RefObj* self, short del) {
    if (self) {
        if (&self->target != 0 && self->target != 0) fn_803E590C(lbl_8054ED70, self->target);
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80543658, self)) {
                fn_80400E64(lbl_80543658, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// 0x803CEF8C: deleting destructor of a second RefObj kind (pool map lbl_80543680)
extern "C" void* fn_803CEF8C(RefObj* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80543680, self)) {
                fn_80400E64(lbl_80543680, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// 0x803CF020: deleting destructor of a registrar-style object (4 nested null checks around the base dtor)
extern "C" void* fn_803CF020(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) { fn_804012E8(self, 0); } } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// NONMATCHING: 96.0% the target loads the epsilon before the arg loads of the last compare (load order not reproduced)
// 0x803CF088: are the (x,y) and (z) components of a Box8 and a Vec4 within epsilon? (AND chain)
extern "C" long fn_803CF088(Box8* arg0, Vec4* arg1) {
    long var_r0 = 0;
    long var_r5 = 0;
    long var_r6 = 0;
    float eps = lbl_8055114C;
    if (((float)__fabs(arg0->a - arg1->x) < eps)) {
        if (((float)__fabs(arg0->b - arg1->y) < eps)) var_r6 = 1;
    }
    if (var_r6 != 0) {
        if (((float)__fabs(arg0->c - arg1->z) < eps)) var_r5 = 1;
    }
    if (var_r5 != 0) {
        float e2 = lbl_8055114C;
        if (((float)__fabs(arg0->d - arg1->w) < e2)) var_r0 = 1;
    }
    return var_r0;
}

// 0x803CF134: copy 4 floats (Vec4) into the Box8 at +8
extern "C" void fn_803CF134(Box8* self, Vec4* src) {
    self->a = src->x;
    self->b = src->y;
    self->c = src->z;
    self->d = src->w;
}

// 0x803CF158 / 0x803CF438: address of +8
extern "C" void* fn_803CF158(void* self) { return (char*)self + 8; }

// 0x803CF160: class-id getter
extern "C" unsigned long fn_803CF160() { return lbl_80551144; }

// 0x803CF168: forward the box at +8 and the argument to fn_803CF66C through a local
extern "C" void fn_803CF168(void* self, void* arg2) {
    unsigned char tmp[8];
    fn_803CF66C(tmp, (char*)self + 8, arg2);
}

// 0x803CF198: create a Box8 object (0x18 bytes, vtables) copied from arg1 (+8..+0x14), add one reference
extern "C" void fn_803CF198(RefObj** out, Box8* arg1) {
    RefObj* obj;
    if (lbl_80543680[8]) {
        obj = (RefObj*)fn_80400B98(lbl_80543680);
    } else {
        obj = (RefObj*)lbl_8054DA18(0x18, 0);
    }
    if (obj != 0) {
        obj->vptr = lbl_80497488;
        obj->refs = 0;
        obj->vptr = lbl_8049C9E0;
        obj->vptr = lbl_8049AF24;
        ((Box8*)obj)->a = arg1->a;
        ((Box8*)obj)->b = arg1->b;
        ((Box8*)obj)->c = arg1->c;
        ((Box8*)obj)->d = arg1->d;
    }
    *out = obj;
    if (obj != 0) obj->refs = obj->refs + 1;
}

// 0x803CF268: is the Box8 returned by a virtual call (slot 0x14) within epsilon of self? (AND chain)
// NONMATCHING: 97.3% the target orders the flag zeroing as r0 then r5 and the epsilon load after the compares (register order not reproduced)
// 0x803CF268: is the Box8 returned by a virtual call (slot 0x14) within epsilon of self? (AND chain)
extern "C" long fn_803CF268(Box8* self, Virt* arg) {
    long var_r0;
    long var_r4;
    long var_r5;
    Box8* box;
    if (arg) box = (Box8*)arg->v3(lbl_80551144);
    else box = 0;
    if (box == 0) {
        var_r0 = 0;
    } else {
        var_r5 = 0;
        var_r4 = 0;
        var_r0 = 0;
        float eps = lbl_8055114C;
        if (((float)__fabs(box->a - self->a) < eps)) {
            if (((float)__fabs(box->b - self->b) < eps)) var_r5 = 1;
        }
        if (var_r5 != 0) {
            if (((float)__fabs(box->c - self->c) < eps)) var_r4 = 1;
        }
        if (var_r4 != 0) {
            float e2 = lbl_8055114C;
            if (((float)__fabs(box->d - self->d) < e2)) var_r0 = 1;
        }
    }
    return var_r0;
}

// 0x803CF370 / 0x803CF390: QueryInterface by class id (self or 0)
extern "C" void* fn_803CF370(void* self, unsigned long id) {
    if (id == lbl_80551144) return self;
    if (id == lbl_80551228) return self;
    return 0;
}
extern "C" void* fn_803CF390(void* self, unsigned long id) {
    if (id == lbl_80551144) return self;
    if (id == lbl_80551228) return self;
    return 0;
}

// 0x803CF3B0: class-id getter
extern "C" unsigned long fn_803CF3B0() { return lbl_80551144; }

// 0x803CF3B8: does the word at +8 equal *arg1?
extern "C" long fn_803CF3B8(Holder12* self, unsigned long* arg1) {
    return *(unsigned long*)((char*)self + 8) == *arg1;
}

// 0x803CF3D0: set the word at +8 to *src with reference counting
extern "C" void fn_803CF3D0(void* self, unsigned long* src) {
    unsigned long temp_r31 = *src;
    unsigned long temp_r4 = *(unsigned long*)((char*)self + 8);
    if (temp_r4 != temp_r31) {
        if (temp_r4 != 0) fn_803E590C(lbl_8054ED70, (void*)temp_r4);
        *(unsigned long*)((char*)self + 8) = temp_r31;
        if (temp_r31 != 0) fn_803E58C8(lbl_8054ED70, (void*)temp_r31);
    }
}

// 0x803CF438: address of +8
extern "C" void* fn_803CF438(void* self) { return (char*)self + 8; }

// 0x803CF440: class-id getter
extern "C" unsigned long fn_803CF440() { return lbl_80551140; }
