// Magma "MGM:Font" packet D0722 (0x803F7C08-0x803F82AC). Speed mode = default "magma" profile.
// Vector<4-byte> assign / reset / allocate helpers over the MSL layout {data, size, cap}, QueryInterface-style
// getters, the TU class descriptor, registrar object and static initialiser, a deleting destructor and the
// pointer-to-member call thunks.

struct Vec4 {                                      // vector of 4-byte elements: data, size, capacity
    unsigned long* data;
    unsigned long size;
    unsigned long cap;
};

struct FontRec {                                   // object with a vector at +4 (data, size, cap), word at +0x10, byte at +0x14
    char pad0[4];
    Vec4 v;
    unsigned long w10;
    unsigned char b14;
};

struct ClassDesc {                                 // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

struct Tri { unsigned long a, b, c; };             // 12-byte block copied by the initialiser
struct Ent28 {                                     // 0x28-byte entry: vtable, two words, two Tri blocks, byte at +0x24
    void* vt; long w4; long w8; Tri ta; Tri tb; unsigned char b24; char pad[3];
};
struct Big { void* vt; void* f4; unsigned long w8; unsigned long wC; unsigned long rest[0x1D0 / 4];
             unsigned char b1E0, b1E1, b1E2; };

struct PMF_Target { void method(long, long); };
typedef void (PMF_Target::*PMF)(long, long);

extern ClassDesc lbl_805491B8;                     // static class descriptor of this TU
extern char lbl_8054D9C8, lbl_8054EED0;            // class id / parent id addresses used by the descriptor
extern unsigned long lbl_80551298, lbl_80551150, lbl_80550FC0, lbl_80550FA8;   // class ids
extern void* lbl_8054EED4;                         // registrar object (vptr only), sda21
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_8049DC08[];     // registrar vtables
extern char lbl_805491D0[], lbl_805491DC[];        // __register_global_object chain nodes
extern char lbl_805491E8[0x24];                    // 0x24-byte object (vptr at +0)
extern char lbl_8049DC64[], lbl_8049DC70[], lbl_8049CAC8[];   // vtables
extern Ent28 lbl_80549208;                         // 0x28-byte object
extern Big lbl_80549230;                           // large object (zeroed body, flags at +0x1E0)
extern Tri lbl_8042DF28;                           // 12-byte constant block
extern char lbl_8049DC90[];                        // "vector length error" string; class name at +0x14
extern char lbl_80544948[0x30];                    // allocator object of the new hook (its first word is passed)
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook (size, flags)
extern unsigned char __files[];                    // MSL file table (stderr at +0xA0)

extern "C" {
int fprintf(void* stream, const char* fmt, ...);
void abort(void);
void* memmove(void* dst, const void* src, unsigned long n);
int __ptmf_test(void*);
void fn_802A61B4(void* self, long c, long d);      // pointer-to-member call helper (__ptmf_scall4, pmf in r12)
void* __ptmf_scall(void*, void*, void*, void*);    // pointer-to-member call helper
unsigned long fn_803AC158(Vec4* v, long n);        // grow: returns the new capacity
void fn_803F7C80(Vec4* v, unsigned long* first, unsigned long* last, unsigned char* flag);
void fn_803F7E78(Vec4* v, long n, unsigned long cap);
void fn_803F7EF4(Vec4* v, unsigned long count, unsigned char* flag);
void fn_803F7AC4(void);                            // registrar destructor (other TU part)
void fn_803F7ABC(void);                            // function pointer stored in the large object
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // per-level registration step
void fn_804008CC(void* self, long del);            // base destructor of the 0x24-byte object
void fn_8040085C(void* obj, long size, long count, void* ctor, void* dtor);   // array constructor
void* __register_global_object(void* obj, void* dtor, void* chain);
void fn_803F0E08(void* a, void* b);
void* fn_803F8158(void* self, short del);          // scalar deleting destructor of the 0x24-byte object
}

// 0x803F7C08: copy assignment of the vector record: assigns the vector from src (unless it is the same vector),
// then copies the word at +0x10 and the byte at +0x14
extern "C" void fn_803F7C08(FontRec* self, FontRec* src) {
    if (&self->v != &src->v) {
        unsigned long* first = src->v.data;
        unsigned long* last = first + src->v.size;
        unsigned char flag = 0;
        fn_803F7C80(&self->v, first, last, &flag);
    }
    self->w10 = src->w10;
    self->b14 = src->b14;
}

// 0x803F7C80: vector assign from the range [first, last) (4-byte elements). Reuses the buffer when it is large
// enough, otherwise grows it (fn_803AC158) and resets it (fn_803F7E78), then copies the remaining elements.
// NONMATCHING: 98.9% the size update `size -= size - n` and the register use of n differ slightly
extern "C" void fn_803F7C80(Vec4* v, unsigned long* first, unsigned long* last, unsigned char* flag) {
    long n = last - first;
    unsigned long newcap;
    if ((unsigned long)n > v->cap) {
        newcap = fn_803AC158(v, n - (long)v->cap);
    } else {
        unsigned long* kp = (v->size < (unsigned long)n) ? &v->size : (unsigned long*)&n;
        unsigned long* mid = first + *kp;
        memmove(v->data, first, (mid - first) * 4);
        unsigned long size = v->size;
        if ((unsigned long)n < size) {
            v->size -= size - (unsigned long)n;
        } else if (size < (unsigned long)n) {
            unsigned long* p = v->data + size;
            unsigned long* f = mid;
            while (f != last) {
                if (p) *p = *f;
                f++;
                p++;
                v->size++;
            }
        }
        return;
    }
    fn_803F7E78(v, n, newcap);
    unsigned long* p = v->data + v->size;
    unsigned long* f = first;
    while (f != last) {
        if (p) *p = *f;
        f++;
        p++;
        v->size++;
    }
}

// 0x803F7DE8: address of the static class descriptor
extern "C" void* fn_803F7DE8() { return &lbl_805491B8; }

// 0x803F7DF4: address of the static class descriptor (same body)
extern "C" void* fn_803F7DF4() { return &lbl_805491B8; }

// 0x803F7E00: class id (word global)
extern "C" unsigned long fn_803F7E00() { return lbl_80551298; }

// 0x803F7E08: QueryInterface by class id (this or 0), four ids
extern "C" void* fn_803F7E08(void* self, unsigned long id) {
    if (id == lbl_80551298) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803F7E40: QueryInterface by class id, identical to fn_803F7E08
extern "C" void* fn_803F7E40(void* self, unsigned long id) {
    if (id == lbl_80551298) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// The original keeps `size - size` as a runtime subf: the front end folds it only for the identical expression, so the
// size is read through a second (cast) pointer expression.
// 0x803F7E78: vector reset: size = 0, frees the buffer through the delete hook (data = cap = 0), then allocates
// `cap` elements through fn_803F7EF4
extern "C" void fn_803F7E78(Vec4* v, long n, unsigned long cap) {
    v->size -= ((Vec4*)v)->size;
    if (v->data) {
        lbl_8054DA1C(v->data);
        v->data = 0;
        v->cap = 0;
    }
    unsigned char flag = 0;
    fn_803F7EF4(v, cap, &flag);
}

// 0x803F7EF4: vector allocation of `count` 4-byte elements (new hook); length_error for count > 0x3FFFFFFF
// NONMATCHING: 91.4% argument evaluation order of the fprintf call (string address is computed first in the original)
extern "C" void fn_803F7EF4(Vec4* v, unsigned long count, unsigned char* flag) {
    if (count > 0x3FFFFFFF) {
        const char* msg = lbl_8049DC90;
        void* stream = (void*)(__files + 0xA0);
        fprintf(stream, msg);
        abort();
    }
    v->data = (unsigned long*)lbl_8054DA18(count * 4, *(long*)lbl_80544948);
    v->cap = count;
}

// NONMATCHING: 91.7% the original zeroes the 0x1D0-byte block with a counted bdnz loop (speed mode unrolls a for loop, a do-while keeps subi/bne)
// 0x803F7F78: static initialiser of the TU (class descriptor, registrar object, two objects, zeroed block, one check)
extern "C" void fn_803F7F78() {
    ClassDesc* d = &lbl_805491B8;
    d->name = lbl_8049DC90 + 0x14;
    d->idptr = &lbl_8054D9C8;
    d->p8 = 0;
    d->pC = &lbl_8054EED0;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EED4);
    lbl_8054EED4 = lbl_80497EA0; fn_80402030(&lbl_8054EED4);
    lbl_8054EED4 = lbl_80498DE8; fn_80402030(&lbl_8054EED4);
    lbl_8054EED4 = lbl_8049B1A8; fn_80402030(&lbl_8054EED4);
    lbl_8054EED4 = lbl_8049DC08; fn_80402030(&lbl_8054EED4);
    __register_global_object(&lbl_8054EED4, (void*)fn_803F7AC4, lbl_805491D0);

    fn_8040085C(lbl_805491E8, 0x24, 1, 0, 0);
    *(void**)lbl_805491E8 = lbl_8049DC64;
    __register_global_object(lbl_805491E8, (void*)fn_803F8158, lbl_805491DC);

    lbl_80549208.vt = lbl_8049DC70;
    Ent28* e = &lbl_80549208;
    e->w4 = 0;
    e->w8 = 0;
    {
        unsigned long a = lbl_8042DF28.a;
        unsigned long b = lbl_8042DF28.b;
        e->ta.a = a;
        e->ta.b = b;
        unsigned long c = lbl_8042DF28.c;
        e->ta.c = c;
        e->tb.a = a;
        e->tb.b = b;
        e->tb.c = c;
    }
    e->b24 = 0;

    Big* bp = &lbl_80549230;
    bp->f4 = (void*)fn_803F7ABC;
    bp->w8 = 0;
    bp->wC = 0;
    bp->vt = lbl_8049CAC8;
    {
        char* p = (char*)bp + 0xC;
        long n = 0x3A;
        do {
            *(unsigned long*)(p + 4) = 0;
            p += 8;
            *(unsigned long*)p = 0;
        } while (--n != 0);
    }
    lbl_80549230.b1E0 = 0;
    lbl_80549230.b1E1 = 0;
    lbl_80549230.b1E2 = 0;
    if (lbl_80549208.w4 != 0) fn_803F0E08(&lbl_80549230, &lbl_80549208);
}

// 0x803F8158: scalar deleting destructor of the 0x24-byte object (base destructor fn_804008CC, delete hook when del > 0)
extern "C" void* fn_803F8158(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F81C4: pointer at +4
extern "C" void* fn_803F81C4(char* self) { return *(void**)(self + 4); }

// 0x803F81CC: flag word at +8 | 8 when the pmf at +0xC is set | 0x10 when the pmf at +0x18 is set
extern "C" unsigned long fn_803F81CC(char* self) {
    unsigned long m1 = __ptmf_test(self + 0x18) ? 0x10 : 0;
    unsigned long m2 = __ptmf_test(self + 0xC) ? 8 : 0;
    return *(unsigned long*)(self + 8) | (m2 | m1);
}

// 0x803F8238: byte at +0x24
extern "C" unsigned char fn_803F8238(char* self) { return *(unsigned char*)(self + 0x24); }

// NONMATCHING: 99% the original calls fn_802A61B4 (__ptmf_scall4, the 4-byte-pmf helper), this build calls __ptmf_scall
// 0x803F8240: calls the pmf stored at holder+0xC on self with (a, b)
extern "C" void fn_803F8240(PMF_Target* self, void* holder, long a, long b) {
    (self->*(*(PMF*)((char*)holder + 0xC)))(a, b);
}

// 0x803F8274: calls the pmf stored at self+0x18 on obj with (a, b) (runtime __ptmf_scall)
extern "C" void fn_803F8274(void* self, PMF_Target* obj, long a, long b) {
    (obj->*(*(PMF*)((char*)self + 0x18)))(a, b);
}
