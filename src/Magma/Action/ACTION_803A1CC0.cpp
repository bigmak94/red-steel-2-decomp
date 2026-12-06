// Magma action TU (packet D0599, speed mode = default "magma" profile): address getters, class constructor,
// pointer-vector destructor, virtual dispatch wrappers, byte-vector helpers.

#define VFN(obj, off) (((void**)*(void**)(obj))[(off) / 4])   // virtual slot at byte offset `off` of the vtable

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
void fn_803A297C(void* self, unsigned long a, unsigned long b);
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

// 0x803A1D68: destructor (deletes the elements of the pointer vector at +0x10, destroys the members, base dtor)
// NONMATCHING: 93% nested-if layout and the count reset (subf) differ
extern "C" void* fn_803A1D68(char* self, short del) {
    if (self) {
        *(char**)self = lbl_80498228;
        unsigned long n = *(unsigned long*)(self + 0x14);
        for (unsigned long i = 0; i < n; i++) {
            void* p = ((void**)*(void**)(self + 0x10))[i];
            if (p) {
                if (p) { if (p) { if (p) fn_803A2BD0(p, 0); } }
                if (p) {
                    if (fn_80400FC8(lbl_8053F7D8, p)) fn_80400E64(lbl_8053F7D8, p);
                    else lbl_8054DA1C(p);
                }
            }
        }
        *(unsigned long*)(self + 0x14) = *(unsigned long*)(self + 0x14) - *(unsigned long*)(self + 0x14);
        char* v = self + 0x10;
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
// NONMATCHING: 98% register copy order of the arguments
extern "C" unsigned long fn_803A1EC4(void* a, void* b) {
    return ((unsigned long (*)(void*, void*))VFN(b, 0xf0))(b, a);
}

// 0x803A1EE0: empty function
extern "C" void fn_803A1EE0() {}

// 0x803A1EE4: tail call of virtual slot 0xF4 (same shape as fn_803A1EC4)
// NONMATCHING: 98% register copy order of the arguments
extern "C" unsigned long fn_803A1EE4(void* a, void* b) {
    return ((unsigned long (*)(void*, void*))VFN(b, 0xf4))(b, a);
}

// 0x803A1F00: fills the pointer vector at +0x10 with n new 12-byte objects (n = virtual slot 0x48 of self)
// NONMATCHING: 89% prologue (target saves r27-r31 with _savegpr_27, this uses stmw r26) and the stack slot order of p; the allocator address is recomputed instead of kept in a register
extern "C" void fn_803A1F00(char* self) {
    unsigned long n = ((unsigned long (*)(void*))VFN(self, 0x48))(self);
    if (n > *(unsigned long*)(self + 0x18)) fn_803A283C(self + 0x10, n);
    for (unsigned long i = 0; i < n; i++) {
        void* p;
        if (((unsigned char*)lbl_8053F7D8)[8]) p = fn_80400B98(lbl_8053F7D8);
        else p = lbl_8054DA18(12, 0);
        if (p) {
            unsigned long* q = (unsigned long*)p;
            q[0] = 0; q[1] = 0; q[2] = 0;
        }
        unsigned long c = *(unsigned long*)(self + 0x14);
        if (c < *(unsigned long*)(self + 0x18)) {
            unsigned long nc = c + 1;
            *(unsigned long*)(self + 0x14) = nc;
            void** d = *(void***)(self + 0x10);
            d[nc - 1] = p;
        } else {
            unsigned char z = 0;
            fn_803A0C0C(self + 0x10, &p, &z);
        }
    }
}

// 0x803A2004: constant
extern "C" long fn_803A2004() { return 3; }

// 0x803A200C: element i of the pointer vector at +0x10, its field +4
extern "C" void* fn_803A200C(char* self, unsigned long i) {
    char* e = ((char**)*(char**)(self + 0x10))[i];
    return *(void**)(e + 4);
}

// 0x803A2020: byte x of the data of element y of the vector at +0x10
extern "C" unsigned char fn_803A2020(char* self, unsigned long x, unsigned long y) {
    char* e = ((char**)*(char**)(self + 0x10))[y];
    char* d = *(char**)e;
    return (unsigned char)d[x];
}

// 0x803A2038: element (virtual slot 0x50 result) of the pointer array at +4
// NONMATCHING: 99% register allocation of the indirect load
extern "C" void* fn_803A2038(char* self) {
    unsigned long i = ((unsigned long (*)(void*))VFN(self, 0x50))(self);
    return ((void**)*(void**)(self + 4))[i];
}

// 0x803A207C: range check against the element, tail call of fn_803A297C
// NONMATCHING: 97% branch layout of the range check
extern "C" void fn_803A207C(char* self, unsigned long a, unsigned long b) {
    char* e = ((char**)*(char**)(self + 0x10))[b];
    if (a <= *(unsigned long*)(e + 8)) return;
    fn_803A297C(self, a, b);
}

// 0x803A209C: loop over the byte table of element k, virtual dispatch on the object of each byte
// NONMATCHING: 90% saved registers (target uses _savegpr_24, this uses stmw) and the loop registers
extern "C" unsigned long fn_803A209C(char* self, unsigned long k, unsigned long a, unsigned long b) {
    unsigned long n = *(unsigned long*)(((char**)*(char**)(self + 0x10))[k] + 4);
    for (unsigned long i = 0; i < n; i++) {
        char* e = ((char**)*(char**)(self + 0x10))[k];
        unsigned char idx = (unsigned char)((unsigned char*)*(char**)e)[i];
        char* obj = ((char**)*(char**)(self + 4))[idx];
        if (((unsigned char*)obj)[0x10]) {
            if (((unsigned long (*)(void*, void*, unsigned long, unsigned long))VFN(self, 0x58))(self, obj, k, a) == 0)
                ((void (*)(void*, unsigned long, unsigned long))VFN(obj, 0x48))(obj, a, b);
        }
    }
    return 0;
}

// 0x803A216C: switch on kind, tail call of a virtual getter (slots 0x4C / 0x50 / 0x54)
// NONMATCHING: 98% the vtable load comes from r4 instead of r3 after `mr r3,r4`
extern "C" unsigned long fn_803A216C(void*, void* obj, unsigned long kind) {
    switch (kind) {
    case 0: return ((unsigned long (*)(void*))VFN(obj, 0x4c))(obj);
    case 1: return ((unsigned long (*)(void*))VFN(obj, 0x50))(obj);
    case 2: return ((unsigned long (*)(void*))VFN(obj, 0x54))(obj);
    default: return 0;
    }
}

// 0x803A21CC: index of target in the pointer array (count byte at +8), tail call of virtual slot 0x3C
// NONMATCHING: 99.5% operand order of the compare (cmplw r0,r5 in the original) and r12 as the vtable temp
extern "C" unsigned long fn_803A21CC(char* self, unsigned long r4, unsigned long target) {
    unsigned long n = *(unsigned long*)(self + 8) & 0xff;
    int idx;
    unsigned long j;
    for (j = 0; j < n; j++) {
        unsigned long v = ((unsigned long*)*(char**)(self + 4))[(unsigned char)j];
        if (v == target) { idx = (unsigned char)j; goto done; }
    }
    idx = -1;
done:
    return ((unsigned long (*)(void*, unsigned long, int))VFN(self, 0x3c))(self, r4, idx);
}

// 0x803A2220: insert byte c into the byte vector of element k (sorted position n), grow when full
// NONMATCHING: 41% loop shape (the original reloads begin/size in the loop condition, this hoists them), frame 0x10 vs 0x20, register order; logic verified block by block
extern "C" void fn_803A2220(char* self, unsigned long k, unsigned long c) {
    unsigned long n = 0;
    char* e = ((char**)*(char**)(self + 0x10))[k];
    unsigned char* p = *(unsigned char**)e;
    while (p != *(unsigned char**)e + *(unsigned long*)(e + 4)) {
        if (*p > c) break;
        n++;
        p++;
    }
    if (n < *(unsigned long*)(e + 4)) {
        unsigned char v = (unsigned char)c;
        char* e2 = ((char**)*(char**)(self + 0x10))[k];
        unsigned char z = 0;
        fn_803A2AD0(e2, *(void**)e2, &v, &z);
    } else {
        signed char v = (signed char)c;
        char* e3 = ((char**)*(char**)(self + 0x10))[k];
        if (*(unsigned long*)(e3 + 4) < *(unsigned long*)(e3 + 8)) {
            *(unsigned long*)(e3 + 4) = *(unsigned long*)(e3 + 4) + 1;
            unsigned char* d = *(unsigned char**)e3;
            d[*(unsigned long*)(e3 + 4) - 1] = v;
        } else {
            unsigned char z = 0;
            fn_803A2930(e3, (unsigned char*)&v, &z);
        }
    }
}

// 0x803A230C: index of target in the pointer array (count byte at +8), tail call of virtual slot 0x44
// NONMATCHING: 99.5% operand order of the compare (cmplw r0,r5 in the original) and r12 as the vtable temp
extern "C" unsigned long fn_803A230C(char* self, unsigned long r4, unsigned long target) {
    unsigned long n = *(unsigned long*)(self + 8) & 0xff;
    int idx;
    unsigned long j;
    for (j = 0; j < n; j++) {
        unsigned long v = ((unsigned long*)*(char**)(self + 4))[(unsigned char)j];
        if (v == target) { idx = (unsigned char)j; goto done; }
    }
    idx = -1;
done:
    return ((unsigned long (*)(void*, unsigned long, int))VFN(self, 0x44))(self, r4, idx);
}
