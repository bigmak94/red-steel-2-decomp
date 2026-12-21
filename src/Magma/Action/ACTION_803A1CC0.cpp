// Magma actions (D0599). Each slot holds byte indices into the group's child array.
// The virtual declarations below describe only the slots used here.

#pragma use_lmw_stmw off
#pragma function_align 4

struct ActionBytes {
    unsigned char* data;
    unsigned long size, capacity;

    unsigned char* end() const { return data + size; }
};

struct ActionChild {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(unsigned long a, unsigned long b);
    virtual unsigned long v17();
    virtual unsigned long v18();
    virtual unsigned long v19();
    char pad[0xC];
    unsigned char enabled;
};

struct ActionVisitor {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57();
    virtual unsigned long v58(void*);
    virtual unsigned long v59(void*);
};

struct ActionGroup {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12();
    virtual unsigned long v13(unsigned long, int);
    virtual void v14();
    virtual unsigned long v15(unsigned long, int);
    virtual unsigned long v16();
    virtual void v17();
    virtual unsigned long v18();
    virtual void v19();
    virtual unsigned long v20(ActionChild*, unsigned long, unsigned long);

    ActionChild** children;
    unsigned long childCount, childCapacity;
    ActionBytes** slots;
    unsigned long slotCount, slotCapacity;
};

extern char lbl_8053F7F8[0x20];                    // address-only data
extern char lbl_8053F730[0x20];                    // address-only data
extern unsigned long lbl_80550F38;                 // 4-byte global (sda21)
extern char lbl_804980E0[0x20];                    // vtable of the base class
extern char lbl_80498228[0x20];                    // vtable of the derived class
extern char lbl_8053F7D8[0x20];                    // allocator object (flag byte at +8)
extern char lbl_8053F7B0[0x20];                    // allocator object for the delete path
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook

extern "C" {
void fn_803A1D40(void* p);                         // defined below (zeroes 12 bytes)
void fn_803A1D54(void* p);                         // defined below (zeroes 12 bytes)
void fn_803A0830(void* self, long del);            // base-class destructor
void fn_803A0DE0(void* member, long del);          // member destructor
void fn_803A2BD0(void* elem, long del);            // element destructor
int fn_80400FC8(void* alloc, void* p);             // allocator: can free through the object
void fn_80400E64(void* alloc, void* p);            // allocator: free
void* fn_80400B98(void* alloc);                    // allocator: new
void fn_803A283C(void* vec, unsigned long n);      // vector reserve
void fn_803A0C0C(void* vec, void** value, unsigned char* flag);   // vector push with growth
void fn_803A297C(ActionBytes* vec, unsigned long capacity);
void fn_803A2930(void* vec, unsigned char* value, unsigned char* flag);   // byte vector push with growth
void fn_803A2AD0(void* vec, void* begin, unsigned char* value, unsigned char* flag);   // byte vector insert
}

// 0x803A1CC0 / 0x803A1CCC / 0x803A1CD8: address of static data
extern "C" void* fn_803A1CC0() { return lbl_8053F7F8; }
extern "C" void* fn_803A1CCC() { return lbl_8053F730; }
extern "C" void* fn_803A1CD8() { return lbl_8053F730; }

// 0x803A1CE4: 4-byte global
extern "C" unsigned long fn_803A1CE4() { return lbl_80550F38; }

// 0x803A1CEC: constructor (base vtable, a 12-byte member at +4, a second vtable, a vector member at +0x10)
extern "C" void* fn_803A1CEC(void* self) {
    *(char**)self = lbl_804980E0;
    fn_803A1D54((char*)self + 4);
    *(char**)self = lbl_80498228;
    fn_803A1D40((char*)self + 0x10);
    return self;
}

// 0x803A1D40: zero a 12-byte member (also used for the vector member)
extern "C" void fn_803A1D40(void* p) {
    unsigned long* q = (unsigned long*)p;
    q[0] = 0; q[1] = 0; q[2] = 0;
}

// 0x803A1D54: zero a 12-byte member
extern "C" void fn_803A1D54(void* p) {
    unsigned long* q = (unsigned long*)p;
    q[0] = 0; q[1] = 0; q[2] = 0;
}

static inline void destroySlot(void* p) {
    if (p) {
        if (p) { if (p) { if (p) fn_803A2BD0(p, 0); } }
        if (p) {
            if (fn_80400FC8(lbl_8053F7D8, p)) fn_80400E64(lbl_8053F7D8, p);
            else lbl_8054DA1C(p);
        }
    }
}

// 0x803A1D68: destructor (deletes the elements of the pointer vector at +0x10, destroys the members, base dtor)
extern "C" void* fn_803A1D68(ActionGroup* self, short del) {
    if (self) {
        *(char**)self = lbl_80498228;
        unsigned long n = self->slotCount;
        for (unsigned long i = 0; i < n; i++) {
            destroySlot(self->slots[i]);
        }
        // Erasing the entire range subtracts its length from the vector size.
        long count = self->slotCount;
        self->slotCount = count - self->slotCount;
        ActionBytes*** v = &self->slots;
        if (v) { if (v) { if (v) { if (v) { if (v) fn_803A0DE0(v, 0); } } } }
        fn_803A0830(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F7B0, self)) fn_80400E64(lbl_8053F7B0, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803A1EC4: tail call of virtual slot 0xF0 on the second argument, the first one is passed on
extern "C" unsigned long fn_803A1EC4(void* a, ActionVisitor* b) {
    return b->v58(a);
}

// 0x803A1EE0: empty function
extern "C" void fn_803A1EE0() {}

// 0x803A1EE4: tail call of virtual slot 0xF4 (same shape as fn_803A1EC4)
extern "C" unsigned long fn_803A1EE4(void* a, ActionVisitor* b) {
    return b->v59(a);
}

// 0x803A1F00: fills the pointer vector at +0x10 with n new 12-byte objects (n = virtual slot 0x48 of self)
extern "C" void fn_803A1F00(ActionGroup* self) {
    unsigned char* allocator;
    unsigned long n = self->v16();
    if (n > self->slotCapacity) fn_803A283C(&self->slots, n);
    unsigned long i = 0;
    allocator = (unsigned char*)lbl_8053F7D8;
    for (; i < n; i++) {
        void* storage;
        if (allocator[8]) storage = fn_80400B98(allocator);
        else storage = lbl_8054DA18(sizeof(ActionBytes), 0);
        ActionBytes* slot = (ActionBytes*)storage;
        if (slot) {
            slot->data = 0;
            slot->size = 0;
            slot->capacity = 0;
        }
        void* p = slot;
        unsigned long c = self->slotCount;
        if (c < self->slotCapacity) {
            unsigned long nc = c + 1;
            self->slotCount = nc;
            self->slots[nc - 1] = (ActionBytes*)p;
        } else {
            unsigned char z = 0;
            fn_803A0C0C(&self->slots, &p, &z);
        }
    }
}

// 0x803A2004: constant
extern "C" long fn_803A2004() { return 3; }

extern "C" unsigned long fn_803A200C(ActionGroup* self, unsigned long i) {
    return self->slots[i]->size;
}

extern "C" unsigned char fn_803A2020(ActionGroup* self, unsigned long x, unsigned long y) {
    return self->slots[y]->data[x];
}

// 0x803A2038: element (virtual slot 0x50 result) of the pointer array at +4
extern "C" void* fn_803A2038(ActionGroup* self) {
    unsigned long i = self->v18();
    return self->children[i];
}

// 0x803A207C: range check against the element, tail call of fn_803A297C
extern "C" void fn_803A207C(ActionGroup* self, unsigned long capacity, unsigned long index) {
    ActionBytes* slot = self->slots[index];
    if (capacity <= slot->capacity) return;
    fn_803A297C(slot, capacity);
}

static inline void dispatchChild(ActionGroup* self, ActionChild* child, unsigned long k, unsigned long a, unsigned long b) {
    if (child->enabled && self->v20(child, k, a) == 0)
        child->v16(a, b);
}

// 0x803A209C: loop over the byte table of element k, virtual dispatch on the object of each byte
#pragma push
#pragma optimization_level 2
extern "C" unsigned long fn_803A209C(ActionGroup* self, unsigned long k, unsigned long a, unsigned long b) {
    unsigned long n = self->slots[k]->size;
    for (unsigned long i = 0; i < n; i++) {
        dispatchChild(self, self->children[self->slots[k]->data[i]], k, a, b);
    }
    return 0;
}
#pragma pop

// 0x803A216C: switch on kind, tail call of a virtual getter (slots 0x4C / 0x50 / 0x54)
extern "C" unsigned long fn_803A216C(void*, ActionChild* obj, unsigned long kind) {
    switch (kind) {
    case 0: return obj->v17();
    case 1: return obj->v18();
    case 2: return obj->v19();
    default: return 0;
    }
}

static inline int childIndex(ActionGroup* self, ActionChild* target) {
    unsigned char n = (unsigned char)self->childCount;
    for (unsigned char i = 0; i < n; i++) {
        if (self->children[i] == target) return i;
    }
    return -1;
}

extern "C" unsigned long fn_803A21CC(ActionGroup* self, unsigned long arg, ActionChild* target) {
    return self->v13(arg, childIndex(self, target));
}

#pragma push
#pragma opt_loop_invariants off
// Append when c is at least as large as every index. Otherwise insert at the front.
// NONMATCHING: 99.1% slot offset and iterator registers are swapped, as are the final add operands; logic verified
extern "C" void fn_803A2220(ActionGroup* self, unsigned long k, unsigned long c) {
    unsigned char appended, inserted;
    struct Flag { unsigned char f; } insertFlag, appendFlag;
    unsigned char* p;
    ActionBytes* slot;
    unsigned long n = 0;
    slot = self->slots[k];
    for (p = self->slots[k]->data; p != slot->end(); ++p) {
        if (*p > c) break;
        n++;
    }
    if (n >= slot->size) {
        appended = (unsigned char)c;
        ActionBytes* dst = self->slots[k];
        if (dst->size < dst->capacity) {
            dst->size++;
            ((signed char*)dst->end())[-1] = (signed char)appended;
        } else {
            appendFlag.f = 0;
            fn_803A2930(dst, &appended, &appendFlag.f);
        }
    } else {
        inserted = (unsigned char)c;
        ActionBytes* dst = self->slots[k];
        unsigned char* begin = dst->data;
        insertFlag.f = 0;
        fn_803A2AD0(dst, begin, &inserted, &insertFlag.f);
    }
}
#pragma pop

extern "C" unsigned long fn_803A230C(ActionGroup* self, unsigned long arg, ActionChild* target) {
    return self->v15(arg, childIndex(self, target));
}
