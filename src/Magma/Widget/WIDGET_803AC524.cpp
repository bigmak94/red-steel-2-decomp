// Magma widget class kit (packet D0624, 0x803AC524-0x803ACA40), speed mode (default "magma" profile).
typedef unsigned char u8;

struct WObj {                                      // virtual interface; slot k is at offset 8 + 4k
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(long a);
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();
    virtual void v9(void* a);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(void* a);
};

struct MgmW {                                      // widget instance layout from the asm
    void* vt;                                      // 0x00 vtable
    void* p4;                                      // 0x04
    char pad8[0xc];
    void* p14;                                     // 0x14 (virtual object, slot 3 = deleting dtor)
    unsigned short u18;                            // 0x18
    char pad1a[2];
    unsigned long f1c;                             // 0x1C
};

extern "C" {
void* fn_8039FFA0(void* self, void* parent);       // base constructor
void* fn_8039FFE4(void* self, long del);           // base destructor
void* fn_803A969C(void* self, long del);           // base destructor (other class)
long fn_80400FC8(void* pool, void* obj);           // pool: nonzero if obj is in the pool
void fn_80400E64(void* pool, void* obj);           // pool: remove obj
void* fn_80400B98(void* pool);                     // pool: allocate
void fn_803D9278(void* a, void* b);
void fn_803D91D8(void* a, void* b);
void fn_802A5A10(void* p);                         // operator delete
}
extern char lbl_80498F10[];                        // vtable of this class
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497434[], lbl_8049722C[];   // vtables of the list-item class
extern char lbl_8053FE20[], lbl_8053FEB8[], lbl_8053F444[], lbl_8053F32C[];
extern unsigned long lbl_80550F28;                 // class id
extern unsigned long lbl_80551290;
extern void* (*lbl_8054DA18)(unsigned long size, long flags);   // Magma new hook
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook

// 0x803AC524: class id getter
extern "C" unsigned long fn_803AC524() { return lbl_80550F28; }

// 0x803AC52C: constructor (base ctor, vtable, parent link, then parent->v9(self))
extern "C" MgmW* fn_803AC52C(MgmW* self, WObj* parent) {
    fn_8039FFA0(self, parent);
    self->vt = lbl_80498F10;
    self->p14 = parent;
    self->u18 = 0;
    self->f1c = 0;
    parent->v9(self);
    return self;
}

// 0x803AC59C: store the p4 field
extern "C" void fn_803AC59C(MgmW* self, void* v) { self->p4 = v; }

// 0x803AC5A4: scalar deleting destructor
extern "C" MgmW* fn_803AC5A4(MgmW* self, short del) {
    if (self) {
        self->vt = lbl_80498F10;
        if (self->p14) ((WObj*)self->p14)->v3(1);
        fn_8039FFE4(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053FE20, self)) fn_80400E64(lbl_8053FE20, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803AC668: scalar deleting destructor (base class fn_803A969C)
extern "C" MgmW* fn_803AC668(MgmW* self, short del) {
    if (self) {
        fn_803A969C(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803AC6D4 / 0x803AC724: deleting destructor without a base call
extern "C" void* fn_803AC6D4(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
extern "C" void* fn_803AC724(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803AC774 / 0x803AC794: tail call of b->v26(a) (arguments swapped)
extern "C" void fn_803AC774(void* a, WObj* b) { b->v26(a); }

// 0x803AC790: empty function
extern "C" void fn_803AC790() {}

extern "C" void fn_803AC794(void* a, WObj* b) { b->v26(a); }

// 0x803AC7B0: operator-delete style destructor
extern "C" void* fn_803AC7B0(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x803AC7F4 / 0x803AC800: address of the static instance
extern "C" void* fn_803AC7F4() { return lbl_8053FEB8; }
extern "C" void* fn_803AC800() { return lbl_8053FEB8; }

// 0x803AC80C: create a list-item object (pool or new), store it in *out, add a reference
extern "C" void fn_803AC80C(void** out, MgmW* src) {
    void* p;
    if (((unsigned char*)lbl_8053F444)[8]) p = fn_80400B98(lbl_8053F444);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        unsigned short s = src->u18;
        *(void**)p = lbl_80497488;
        ((unsigned long*)p)[1] = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_80497434;
        ((unsigned long*)p)[2] = s;
    }
    *out = p;
    if (p) ((unsigned long*)p)[1]++;
}

// 0x803AC8C4: same as above with the item taken from src->v8() and src->f1c
extern "C" void fn_803AC8C4(void** out, WObj* src) {
    void* p;
    void* q = src->v8();
    unsigned long r31 = ((MgmW*)src)->f1c;
    void* t = *(void**)((char*)q + 0x18);
    if (*(void**)t == (void*)src) r31 = 0;
    if (((unsigned char*)lbl_8053F32C)[8]) p = fn_80400B98(lbl_8053F32C);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        *(void**)p = lbl_80497488;
        ((unsigned long*)p)[1] = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_8049722C;
        ((unsigned long*)p)[2] = r31;
    }
    *out = p;
    if (p) ((unsigned long*)p)[1]++;
}

// 0x803AC9AC: take the id of arg (or the default), then the two registration calls on self's object
extern "C" void fn_803AC9AC(MgmW* self, WObj* arg) {
    void* q = arg->v8();
    unsigned long v = (q == 0) ? lbl_80551290 : *(unsigned long*)q;
    self->u18 = (unsigned short)v;
    void* p = ((WObj*)self)->v8();
    if (p) {
        fn_803D9278(p, self);
        fn_803D91D8(p, self);
    }
}
