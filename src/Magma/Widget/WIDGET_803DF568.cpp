// Magma widget TU (packet D0696, 0x803DF568-0x803E0464). Speed mode = default "magma" profile (no mode header).
#define MGM_VF(n) virtual void v##n();

// visit / ancestor chain node: {object, next}
struct Node { void* obj; Node* next; };

// interface base: slot offset 0x8 + 4*n
struct IObj {
    MGM_VF(0)
    virtual void* GetInterface(unsigned long id);   // slot 1 (0x0c): QueryInterface by class id
    MGM_VF(2) MGM_VF(3) MGM_VF(4) MGM_VF(5) MGM_VF(6) MGM_VF(7) MGM_VF(8) MGM_VF(9)
    MGM_VF(10) MGM_VF(11) MGM_VF(12) MGM_VF(13) MGM_VF(14) MGM_VF(15) MGM_VF(16)
    virtual long v17();                              // slot 17 (0x4c)
    MGM_VF(18) MGM_VF(19) MGM_VF(20) MGM_VF(21) MGM_VF(22) MGM_VF(23) MGM_VF(24) MGM_VF(25)
    MGM_VF(26) MGM_VF(27) MGM_VF(28) MGM_VF(29) MGM_VF(30) MGM_VF(31) MGM_VF(32) MGM_VF(33)
    MGM_VF(34) MGM_VF(35) MGM_VF(36) MGM_VF(37) MGM_VF(38)
    virtual void* v39(void* a);                      // slot 39 (0xa4)
    MGM_VF(40) MGM_VF(41) MGM_VF(42) MGM_VF(43)
    virtual void v44(long on);                       // slot 44 (0xb8)
};

extern unsigned long lbl_80551170, lbl_805511A0, lbl_80551190, lbl_80551178, lbl_80550F28;
extern unsigned long lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
extern char lbl_8049B9B0[];                       // vtable of the class at 0x803DF570
extern char lbl_8054D978, lbl_8054EDC0;           // small data objects (addresses taken)
extern char lbl_80544630[];                       // class descriptor (0x15 bytes)
extern char lbl_80544660[], lbl_80544648[], lbl_80544654[];
extern char lbl_8049BA90[], lbl_8049BA78[], lbl_8049BA6C[];
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_80497E88[], lbl_80497F70[];
extern char lbl_8049B600[], lbl_8049B780[], lbl_8049B508[];
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern void* lbl_8054EDC4;                        // registrar object (vptr only), static

extern "C" {
void fn_803D7D38(void* self);
void fn_803D7168(void* it, void* list);
void fn_803D7ECC(void* obj, void* arg);
void* fn_803DAA34(void* self);
long fn_803B7E04(void* it);
void** fn_803B7DF8(void* it);
void fn_803B7DF0(void* it);
void fn_804008CC(void* self, long del);
void fn_804012E8(void* self, long del);
void fn_802A5A10(void* p);
void fn_804012AC(void* self);
void fn_80402030(void* self);
void fn_8040085C(void* container, long size, long a, long b, long c);
long fn_80400FC8(void* container, void* elem);
void fn_80400E64(void* container, void* elem);
void fn_803D9ECC(void* self, long del);
void* __register_global_object(void* obj, void* dtor, void* chain);
long fn_803DFEC4(Node* n, void* id);
void* fn_803E037C(void* self);
void* fn_803E0300(void* self, short del);
void* fn_803E0294(void* self, short del);
}

// 0x803DF568: class id of the widget class
extern "C" unsigned long fn_803DF568() { return lbl_80551170; }

// 0x803DF570: constructor: base constructor, then the vtable
extern "C" void* fn_803DF570(void* self) {
    fn_803D7D38(self);
    *(void**)self = lbl_8049B9B0;
    return self;
}

// 0x803DF5AC / 0x803DF5CC: tail call of virtual slot 39 with the arguments swapped
extern "C" void* fn_803DF5AC(void* a, IObj* obj) { return obj->v39(a); }

// 0x803DF5C8: empty
extern "C" void fn_803DF5C8() {}

extern "C" void* fn_803DF5CC(void* a, IObj* obj) { return obj->v39(a); }

// 0x803DF5E8: if the object reports true for v17 and its flag byte at 0x41 is clear, enable it (v44) and run fn_803DAA34
extern "C" void* fn_803DF5E8(IObj* self) {
    if (self->v17() && *((unsigned char*)self + 0x41) == 0) {
        self->v44(1);
        return fn_803DAA34(self);
    }
    return 0;
}

// 0x803DF65C: walk the object (if arg given) with a one-entry chain, then fn_803D7ECC(self, arg)
extern "C" void fn_803DF6B8(void* self, Node* chain);
extern "C" void fn_803DF65C(void* self, void* arg) {
    if (arg) {
        Node t;
        t.obj = self;
        t.next = 0;
        fn_803DF6B8(self, &t);
    }
    fn_803D7ECC(self, arg);
}

// 0x803DFEC4 is written before its caller 0x803DF6B8 (out of address order) and declared inline: the caller inlines it
// (CodeWarrior inlines only a callee whose body is known and declared inline; its out-of-line copy is still emitted)
// 0x803DFEC4: linked-list search for id in the node chain (node->obj, node->next). Nine compare steps per loop
// pass (the compiler's unrolling), each exit to its own `return 0` block after the loop; the last step ends with an
// explicit back-branch to the top.
// NONMATCHING: 99.6% block order of the exit returns: the last step's back-branch is kept as an unconditional `b`
extern "C" inline long fn_803DFEC4(Node* n, void* id) {
top:
    if (id == n->obj) return 1;
    n = n->next;
    if (n == 0) goto r0;
    if (id == n->obj) return 1;
    n = n->next;
    if (n == 0) goto r1;
    if (id == n->obj) return 1;
    n = n->next;
    if (n == 0) goto r2;
    if (id == n->obj) return 1;
    n = n->next;
    if (n == 0) goto r3;
    if (id == n->obj) return 1;
    n = n->next;
    if (n == 0) goto r4;
    if (id == n->obj) return 1;
    n = n->next;
    if (n == 0) goto r5;
    if (id == n->obj) return 1;
    n = n->next;
    if (n == 0) goto r6;
    if (id == n->obj) return 1;
    n = n->next;
    if (n == 0) goto r7;
    if (id == n->obj) return 1;
    n = n->next;
    if (n == 0) goto r8;
    goto top;
r0: return 0;
r1: return 0;
r2: return 0;
r3: return 0;
r4: return 0;
r5: return 0;
r6: return 0;
r7: return 0;
r8: return 0;
}

// 0x803DF6B8: recursive walk over the child list (+0x34) of self: every child that exposes class lbl_805511A0
// and is not on the ancestor chain is entered and walked in turn.
// NONMATCHING: 58.9% the original inlines the recursion ~4 levels deep with 15 saved registers (1912 bytes); the logic (child walk, chain check, frame node {parent, chain}) is the same, the register/block layout of the inlined levels is not
extern "C" void fn_803DF6B8(void* self, Node* chain) {
    char it[0x18];
    fn_803D7168(it, (char*)self + 0x34);
    while (fn_803B7E04(it) == 0) {
        IObj** slot = (IObj**)fn_803B7DF8(it);
        IObj* v = slot ? (IObj*)(*slot)->GetInterface(lbl_805511A0) : 0;
        if (v && fn_803DFEC4(chain, v) == 0) {
            fn_803D7ECC(v, 0);
            Node frame = {self, chain};
            fn_803DF6B8(v, &frame);
        }
        fn_803B7DF0(it);
    }
}

// 0x803DFE30: store two words into the object
extern "C" void fn_803DFE30(void** self, void* a, void* b) {
    self[0] = a;
    self[1] = b;
}

// 0x803DFE3C: GetInterface(lbl_805511A0) or 0
extern "C" void* fn_803DFE3C(IObj* self) {
    if (self) return self->GetInterface(lbl_805511A0);
    return 0;
}

// 0x803DFE60: init the child-list iterator of obj (obj + 0x34)
extern "C" void* fn_803DFE60(void* it, void* obj) {
    fn_803D7168(it, (char*)obj + 0x34);
    return it;
}

// 0x803DFE94: init the iterator on the given list
extern "C" void* fn_803DFE94(void* it, void* list) {
    fn_803D7168(it, list);
    return it;
}

// 0x803E0030: deleting destructor of the class registered in lbl_80544660 (remove from the container, else delete)
extern "C" void* fn_803E0030(void* self, short del) {
    if (self) {
        if (self) fn_803D9ECC(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80544660, self)) {
                fn_80400E64(lbl_80544660, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// 0x803E00C8: class id
extern "C" unsigned long fn_803E00C8() { return lbl_805511A0; }

// 0x803E00D0 / 0x803E0144: QueryInterface by class id (this or 0)
extern "C" void* fn_803E00D0(void* self, unsigned long id) {
    if (id == lbl_805511A0) return self;
    if (id == lbl_80551170) return self;
    if (id == lbl_80551190) return self;
    if (id == lbl_80551178) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803E0144: same QueryInterface as 0x803E00D0 (second copy in the TU)
extern "C" void* fn_803E0144(void* self, unsigned long id) {
    if (id == lbl_805511A0) return self;
    if (id == lbl_80551170) return self;
    if (id == lbl_80551190) return self;
    if (id == lbl_80551178) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803E01B8: static initialiser of the TU (class descriptor, registrar, container, two destructors)
extern "C" void fn_803E01B8() {
    *(void**)lbl_80544630 = lbl_8049BA90;
    *(void**)(lbl_80544630 + 4) = &lbl_8054D978;
    *(void**)(lbl_80544630 + 8) = 0;
    *(void**)(lbl_80544630 + 0xc) = &lbl_8054EDC0;
    lbl_80544630[0x10] = 1;
    lbl_80544630[0x11] = 0;
    lbl_80544630[0x12] = 0;
    lbl_80544630[0x13] = 0;
    lbl_80544630[0x14] = 0;
    fn_803E037C(&lbl_8054EDC4);
    lbl_8054EDC4 = lbl_8049BA78;
    fn_80402030(&lbl_8054EDC4);
    __register_global_object(&lbl_8054EDC4, (void*)fn_803E0300, lbl_80544648);
    fn_8040085C(lbl_80544660, 0x44, 1, 0, 0);
    *(void**)lbl_80544660 = lbl_8049BA6C;
    __register_global_object(lbl_80544660, (void*)fn_803E0294, lbl_80544654);
}

// 0x803E0294: scalar deleting destructor (base + delete hook)
extern "C" void* fn_803E0294(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803E0300: destructor of the registrar object (8 levels of null checks around the base destructor)
extern "C" void* fn_803E0300(void* self, short del) {
    if (self) {
        if (self) { if (self) { if (self) { if (self) { if (self) { if (self) { if (self) { if (self) {
            fn_804012E8(self, 0);
        } } } } } } } }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803E037C: registrar: base constructor, then eight vptr + registration steps
extern "C" void* fn_803E037C(void* self) {
    fn_804012AC(self);
    *(void**)self = lbl_80497EA0; fn_80402030(self);
    *(void**)self = lbl_80498DE8; fn_80402030(self);
    *(void**)self = lbl_8049B1A8; fn_80402030(self);
    *(void**)self = lbl_80497E88; fn_80402030(self);
    *(void**)self = lbl_80497F70; fn_80402030(self);
    *(void**)self = lbl_8049B600; fn_80402030(self);
    *(void**)self = lbl_8049B780; fn_80402030(self);
    *(void**)self = lbl_8049B508; fn_80402030(self);
    return self;
}

// 0x803E044C / 0x803E0458: address of the class descriptor lbl_80544630
extern "C" void* fn_803E044C() { return lbl_80544630; }
extern "C" void* fn_803E0458() { return lbl_80544630; }
