// Magma "Handler" TU, packet D0741 (speed mode = default "magma" profile, no include).
// 0x804022EC-0x804031A0: two vector-like tables of 8-byte elements (data, size, cap at +0/+4/+8):
//   RefVec  element = {word key, word count}   (ref-count table: 804023B0 / 80402454 / 80402514)
//   FlagVec element = {word key, byte flag}    (global table lbl_8054EF24: 80402354)
// Growth (80402AEC / 80402EC0 return the new capacity: cap + max(cap*0.6, extra)), fill-insert
// (80402844 / 80402C2C), erase (80402708), destructors (80402F98 / 80403018 / 804027C8, return self),
// and the static initialiser 804031A0 that registers the class kit. Allocation goes through the Magma
// heap hooks lbl_8054DA18 (alloc(size, heap)) and lbl_8054DA1C (free); lbl_80544948 is the heap handle.
// The allocation helpers (80402BC4 / 8040311C / 80403098) and fn_804025BC / fn_80402708 are called with a
// third argument (the address of an unsigned char local, `flag`) that the callee ignores.

// Speed mode with the callee-saved registers saved by separate stw / _savegpr_N (not stmw), as in the original.
#pragma use_lmw_stmw off
// The Magma build has no loop alignment padding (nop after the loop entry branch): function alignment 4.
#pragma function_align 4

// Reallocating inserts (80402844 / 80402C2C) follow the MSL vector "split buffer": a local {data, size, cap, &vec.cap,
// start} that receives the n new elements, then the old ones (backwards copy for RefEnt, memcpy + memset for the
// trivially copyable FlagEnt), then is swapped in; its destructor is fn_80402F98 / fn_80403018 (called with -1).
// The value to insert is a `const T*` (const makes the loads of its members shared inside the 8x unrolled fill loop).
struct RefEnt { unsigned long key; unsigned long count; };
struct RefVec { RefEnt* data; unsigned long size; unsigned long cap; };
struct FlagEnt { unsigned long key; unsigned char flag; };
struct FlagVec { FlagEnt* data; unsigned long size; unsigned long cap; };

extern "C" {
extern void* (*lbl_8054DA18)(unsigned long, void*);      // Magma allocate(size, heap) (sda21)
extern void (*lbl_8054DA1C)(void*);                      // Magma delete hook (sda21)
extern void* lbl_80544948[12];                           // heap handle block (word at label)
extern FlagVec* lbl_8054EF24;                            // global table pointer (sda21)
extern char lbl_8049E584[];                              // "vector length error" / class-name block
extern char lbl_8049E570[];                              // class descriptor (0x15 bytes)
extern unsigned long lbl_8054958C[];                     // class-id table
extern unsigned long lbl_8054EF20;                       // class descriptor pointer slot (sda21)
extern unsigned char lbl_8054DA20;                       // class-id count (sda21)
extern unsigned long lbl_805512F8;                       // compare value (sda21)
extern char lbl_80549568[];                              // registrar object (0x18 bytes)
extern char lbl_80549580[];                              // registrar dtor chain
extern char __files[];                                   // SDK stream table
void fn_803A12E0(void);                                  // length_error
void fn_802A5A10(void*);                                 // operator delete
void fn_804012E8(void*);                                 // registrar destructor
void __register_global_object(void*, void*, void*);
void* memmove(void* dst, const void* src, unsigned long n);
void* memcpy(void* dst, const void* src, unsigned long n);
void* memset(void* dst, int c, unsigned long n);
int fprintf(void* stream, const char* fmt, ...);
void abort(void);
}

extern "C" {
void fn_80402454(RefVec* v, unsigned long key, unsigned long n);
RefEnt* fn_80402708(RefVec* v, RefEnt* pos, unsigned char* flag);
void fn_80402844(RefVec* v, unsigned long n, const RefEnt* val);
unsigned long fn_80402AEC(RefVec* v, unsigned long n);
void fn_80402BC4(RefVec* v, unsigned long n, unsigned char* unused);
void fn_80402608(RefVec* v, unsigned long n);
void* fn_80402F98(FlagVec* v, short del);
void* fn_80403018(FlagVec* v, short del);
void fn_80403098(FlagVec* v, unsigned long n, unsigned char* unused);
void fn_8040311C(FlagVec* v, unsigned long n, unsigned char* unused);
void fn_80402C2C(FlagVec* v, unsigned long n, const FlagEnt* val);
unsigned long fn_80402EC0(RefVec* v, unsigned long n);
void* fn_804027C8(FlagVec* v, short del);
void fn_804025BC(RefVec* v, RefEnt* e, unsigned char* unused);
}

// Owner release: destroy the global table (no delete of the table object, del = 0), then free it.
extern "C" void fn_804022EC(void) {
    FlagVec* p = lbl_8054EF24;
    if (p) {
        if (p) if (p) if (p) fn_804027C8(p, 0);
        if (p) lbl_8054DA1C(p);
    }
    lbl_8054EF24 = 0;
}

// Flag lookup: key = word at self+0, table = lbl_8054EF24; returns the element's flag byte or 0.
// The search is an inlined find(first, last, key) over const data (loads of the table are shared);
// the parameter order (last, first, key) only decides the register numbering.
// NONMATCHING: 96.5% lookup: identical instructions, key/first/last use r5/r4/r3 instead of r4/r3/r5
static inline const FlagEnt* fn_80402354_find(const FlagEnt* last, const FlagEnt* first, unsigned long key) {
    for (; first != last; ++first) {
        if (key == first->key) return first;
    }
    return last;
}
extern "C" unsigned char fn_80402354(const FlagEnt* self) {
    const FlagEnt* it = fn_80402354_find(lbl_8054EF24->data + lbl_8054EF24->size, lbl_8054EF24->data, self->key);
    if (it != lbl_8054EF24->data + lbl_8054EF24->size) return it->flag;
    return 0;
}

// Ref-table constructor: empty table, reserve 32, then add four keys with count 1.
extern "C" RefVec* fn_804023B0(RefVec* v, unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
    v->data = 0;
    v->size = 0;
    v->cap = 0;
    if (v->cap < 0x20) fn_80402608(v, 0x20);
    fn_80402454(v, a, 1);
    fn_80402454(v, b, 1);
    fn_80402454(v, c, 1);
    fn_80402454(v, d, 1);
    return v;
}

// Add reference: bump the count of up to n matching keys; if none was found, append {key, 1}.
extern "C" void fn_80402454(RefVec* v, unsigned long key, unsigned long n) {
    if (key == 0) return;
    RefEnt* it = v->data;
    while (it != v->data + v->size) {
        if (it->key == key) {
            it->count = it->count + 1;
            n = n - 1;
            if (n == 0) return;
        }
        it++;
    }
    RefEnt tmp;
    tmp.key = key;
    tmp.count = 1;
    if (v->size < v->cap) {
        v->size = v->size + 1;
        RefEnt* slot = v->data + (v->size - 1);
        slot->key = tmp.key;
        slot->count = tmp.count;
    } else {
        unsigned char flag = 0;
        fn_804025BC(v, &tmp, &flag);
    }
}

// Release reference: decrement the count of matching keys (up to n); erase an element when it hits 0.
extern "C" void fn_80402514(RefVec* v, unsigned long key, unsigned long n) {
    if (key == 0) return;
    RefEnt* it = v->data;
    unsigned char zero = 0;
    while (it != v->data + v->size) {
        if (it->key == key) {
            unsigned long c = it->count - 1;
            it->count = c;
            if (c == 0) {
                unsigned char flag = zero;
                fn_80402708(v, it, &flag);
            }
            n = n - 1;
            if (n == 0) return;
        }
        it++;
    }
}

extern "C" void fn_804025BC(RefVec* v, RefEnt* e, unsigned char* unused) {
    fn_80402AEC(v, 1);
    fn_80402844(v, 1, e);
}

// Reserve: allocate n elements into a temporary, copy the old elements, swap, free the old buffer.
extern "C" void fn_80402608(RefVec* v, unsigned long n) {
    RefVec tmp;
    tmp.data = 0;
    tmp.size = 0;
    tmp.cap = 0;
    unsigned char flag = 0;
    fn_80402BC4(&tmp, n, &flag);
    RefEnt* last;
    RefEnt* dst;
    RefEnt* src;
    src = v->data;
    last = src + v->size;
    dst = tmp.data + tmp.size;
    while (src < last) {
        if (dst) {
            dst->key = src->key;
            dst->count = src->count;
        }
        src++;
        dst++;
        tmp.size = tmp.size + 1;
    }
    v->size = 0;
    unsigned long oldcap = v->cap;
    v->cap = tmp.cap;
    tmp.cap = oldcap;
    RefEnt* olddata = v->data;
    v->data = tmp.data;
    tmp.data = olddata;
    v->size = tmp.size;
    tmp.size = 0;
    if (tmp.data) {
        tmp.size = 0;
        lbl_8054DA1C(tmp.data);
    }
}

// Erase one element at pos (shift the tail down by one element); returns pos.
extern "C" RefEnt* fn_80402708(RefVec* v, RefEnt* pos, unsigned char* flag) {
    RefEnt* end = v->data + v->size;
    unsigned long count = (unsigned long)(end - pos);
    memmove(pos, pos + 1, (count - 1) * 8);
    v->size = v->size - 1;
    return pos;
}

// Flag-table push: grow for one element, then fill-insert one {key, flag} at pos.
extern "C" void fn_8040277C(FlagVec* v, FlagEnt* pos) {
    fn_80402EC0((RefVec*)v, 1);
    fn_80402C2C(v, 1, pos);
}

// Destructor of a FlagVec holder: clear (size -= size, kept as subf by the const copy), free the buffer, delete if del > 0.
extern "C" void* fn_804027C8(FlagVec* v, short del) {
    if (v) {
        if (v->data) {
            const unsigned long n = v->size;
            v->size = v->size - n;
            lbl_8054DA1C(v->data);
        }
        if (del > 0) fn_802A5A10(v);
    }
    return v;
}

// Insert n copies of val at the end, reallocating: new capacity = cap + max(growth, extra).
struct RefBuf { RefEnt* data; unsigned long size; unsigned long cap; void* alloc; unsigned long start; };
static inline const unsigned long& vmax(const unsigned long& a, const unsigned long& b) { return (a < b) ? b : a; }
extern "C" void fn_80402844(RefVec* v, unsigned long n, const RefEnt* val) {
    RefBuf buf;
    buf.data = 0;
    buf.size = 0;
    buf.cap = 0;
    buf.alloc = &v->cap;
    buf.start = 0;
    unsigned long cap = v->cap;
    unsigned long extra = v->size + n - cap;
    unsigned long c2;
    unsigned long c1;
    if (extra > 0x1FFFFFFF - cap) fn_803A12E0();
    unsigned long newcap;
    if (cap < 0x0AAAAAAA) {
        c1 = (cap + 1) * 3 / 5;
        newcap = cap + vmax(c1, extra);
    } else if (cap < 0x15555554) {
        c2 = (cap + 1) / 2;
        newcap = cap + vmax(c2, extra);
    } else {
        newcap = 0x1FFFFFFF;
    }
    unsigned char flag = 0;
    fn_8040311C((FlagVec*)&buf, newcap, &flag);
    buf.start = v->size;
    RefEnt* p = buf.start + buf.data + buf.size;
    for (unsigned long i = n; i != 0; i--, p++) {
        p->key = val->key;
        p->count = val->count;
    }
    buf.size = buf.size + n;
    RefEnt* q;
    RefEnt* last;
    RefEnt* first;
    first = v->data;
    last = first + v->size;
    q = buf.data + buf.start;
    while (last > first) {
        --last;
        --q;
        if (q) {
            *q = *last;
        }
        buf.start = buf.start - 1;
        buf.size = buf.size + 1;
    }
    v->size = 0;
    unsigned long oldcap = v->cap;
    v->cap = buf.cap;
    buf.cap = oldcap;
    RefEnt* olddata = v->data;
    v->data = buf.data;
    buf.data = olddata;
    v->size = buf.size;
    buf.size = 0;
    fn_80402F98((FlagVec*)&buf, -1);
}

// Growth helper: returns the new capacity for `n` extra elements (length check first).
extern "C" unsigned long fn_80402AEC(RefVec* v, unsigned long n) {
    unsigned long cap = v->cap;
    if (n > 0x1FFFFFFF - cap) fn_803A12E0();
    unsigned long newcap;
    if (cap < 0x0AAAAAAA) {
        unsigned long c = (cap + 1) * 3 / 5;
        unsigned long* sel = (c < n) ? &n : &c;
        newcap = cap + *sel;
    } else if (cap < 0x15555554) {
        unsigned long c = (cap + 1) >> 1;
        unsigned long* sel = (c < n) ? &n : &c;
        newcap = cap + *sel;
    } else {
        newcap = 0x1FFFFFFF;
    }
    return newcap;
}

// Allocate a buffer of n elements (length check first) into v->data, set v->cap = n.
extern "C" void fn_80402BC4(RefVec* v, unsigned long n, unsigned char* unused) {
    if (n > 0x1FFFFFFF) fn_803A12E0();
    v->data = (RefEnt*)lbl_8054DA18(n * 8, lbl_80544948[0]);
    v->cap = n;
}

// Flag-table fill-insert: same shape as 80402844 for the {key, flag} element (trivially copyable: the old
// elements are moved with memcpy and the source is cleared with memset).
struct FlagBuf { FlagEnt* data; unsigned long size; unsigned long cap; void* alloc; unsigned long start; };
extern "C" void fn_80402C2C(FlagVec* v, unsigned long n, const FlagEnt* val) {
    FlagBuf buf;
    buf.data = 0;
    buf.size = 0;
    buf.cap = 0;
    buf.alloc = &v->cap;
    buf.start = 0;
    unsigned long cap = v->cap;
    unsigned long extra = v->size + n - cap;
    unsigned long c2;
    unsigned long c1;
    if (extra > 0x1FFFFFFF - cap) fn_803A12E0();
    unsigned long newcap;
    if (cap < 0x0AAAAAAA) {
        c1 = (cap + 1) * 3 / 5;
        newcap = cap + vmax(c1, extra);
    } else if (cap < 0x15555554) {
        c2 = (cap + 1) / 2;
        newcap = cap + vmax(c2, extra);
    } else {
        newcap = 0x1FFFFFFF;
    }
    unsigned char flag = 0;
    fn_80403098((FlagVec*)&buf, newcap, &flag);
    buf.start = v->size;
    FlagEnt* p = buf.start + buf.data + buf.size;
    for (unsigned long i = n; i != 0; i--, p++) {
        p->key = val->key;
        p->flag = val->flag;
    }
    buf.size = buf.size + n;
    unsigned long cnt;
    FlagEnt* first;
    FlagEnt* last;
    unsigned long bytes;
    first = v->data;
    last = first + v->size;
    cnt = ((char*)last - (char*)first) / (int)sizeof(FlagEnt);
    buf.start = buf.start - cnt;
    bytes = cnt * sizeof(FlagEnt);
    memcpy(buf.data + buf.start, first, bytes);
    memset(first, 0, bytes);
    buf.size = buf.size + cnt;
    v->size = 0;
    unsigned long oldcap = v->cap;
    v->cap = buf.cap;
    buf.cap = oldcap;
    FlagEnt* olddata = v->data;
    v->data = buf.data;
    buf.data = olddata;
    v->size = buf.size;
    buf.size = 0;
    fn_80403018((FlagVec*)&buf, -1);
}

extern "C" unsigned long fn_80402EC0(RefVec* v, unsigned long n) {
    unsigned long cap = v->cap;
    if (n > 0x1FFFFFFF - cap) fn_803A12E0();
    unsigned long newcap;
    if (cap < 0x0AAAAAAA) {
        unsigned long c = (cap + 1) * 3 / 5;
        unsigned long* sel = (c < n) ? &n : &c;
        newcap = cap + *sel;
    } else if (cap < 0x15555554) {
        unsigned long c = (cap + 1) >> 1;
        unsigned long* sel = (c < n) ? &n : &c;
        newcap = cap + *sel;
    } else {
        newcap = 0x1FFFFFFF;
    }
    return newcap;
}

// Destructor of a FlagVec: clear the size, free the buffer, delete the object if del > 0; returns self.
extern "C" void* fn_80402F98(FlagVec* v, short del) {
    if (v) {
        v->size = 0;
        if (v) if (v->data) {
            v->size = 0;
            lbl_8054DA1C(v->data);
        }
        if (del > 0) fn_802A5A10(v);
    }
    return v;
}

extern "C" void* fn_80403018(FlagVec* v, short del) {
    if (v) {
        v->size = 0;
        if (v) if (v->data) {
            v->size = 0;
            lbl_8054DA1C(v->data);
        }
        if (del > 0) fn_802A5A10(v);
    }
    return v;
}

// Allocate for FlagVec with the length check; error text then abort (exceptions off).
static inline void msl_length_error(const char* msg) {
    fprintf(__files + 0xa0, msg);
    abort();
}
extern "C" void fn_80403098(FlagVec* v, unsigned long n, unsigned char* unused) {
    if (n > 0x1FFFFFFF) {
        msl_length_error("vector length error");
    }
    v->data = (FlagEnt*)lbl_8054DA18(n * 8, lbl_80544948[0]);
    v->cap = n;
}

extern "C" void fn_8040311C(FlagVec* v, unsigned long n, unsigned char* unused) {
    if (n > 0x1FFFFFFF) {
        msl_length_error("vector length error");
    }
    v->data = (FlagEnt*)lbl_8054DA18(n * 8, lbl_80544948[0]);
    v->cap = n;
}

// Class-id registration (the body of fn_80402030, inlined here): no duplicates; the primary value goes to slot 0.
static inline void register_class_id(void* p) {
    unsigned char* cnt = &lbl_8054DA20;
    void** tbl = (void**)lbl_8054958C;
    unsigned char i;
    for (i = 0; i < lbl_8054DA20; i++) {
        if (tbl[i] == p) return;
    }
    if (p == (void*)lbl_805512F8) {
        tbl[0] = p;
    } else {
        tbl[*cnt] = p;
        (*cnt)++;
    }
}

// Static initialiser: registrar object vptr + zeroed fields, class descriptor pointer, class-id
// registration, then __register_global_object(&lbl_8054EF20, dtor, chain).
extern "C" void fn_804031A0(void) {
    char* vp = lbl_8049E584 + 0x14;
    *(char**)lbl_80549568 = vp;
    *(unsigned long*)(lbl_80549568 + 4) = 0;
    *(unsigned long*)(lbl_80549568 + 8) = 0;
    *(unsigned long*)(lbl_80549568 + 0xc) = 0;
    lbl_80549568[0x10] = 0;
    lbl_80549568[0x11] = 0;
    lbl_80549568[0x12] = 0;
    lbl_80549568[0x13] = 0;
    lbl_80549568[0x14] = 0;
    lbl_8054EF20 = (unsigned long)lbl_8049E570;
    register_class_id(&lbl_8054EF20);
    __register_global_object(&lbl_8054EF20, (void*)fn_804012E8, lbl_80549580);
}
