// Magma "MGM:Font" packet D0704 (0x803E7AD8-0x803E9EC8). Speed mode = default "magma" profile.
// Font object: byte flags at +0x21 and +0x22 (one bit per character), a per-character table of 8-byte
// entries at +0x08 (the value word at +0x24 of an entry is returned for a character), and a 0x14-byte
// element vector at +0x00 (data, size, cap). Magma new/delete hooks: lbl_8054DA18 / lbl_8054DA1C.

extern "C" void* memmove(void* dst, const void* src, unsigned long n);
extern "C" void abort(void);
extern "C" void fprintf(void* stream, const char* fmt, ...);

extern char lbl_8049C588[];                         // vtable of the font class
extern char lbl_8049C570[];                         // "vector length error" message
extern char __files[];                              // stderr (MSL)
extern void (*lbl_8054DA1C)(void*);                 // Magma delete hook
extern void* (*lbl_8054DA18)(unsigned long size, long flags);   // Magma new hook
extern unsigned long lbl_80544948;                  // Magma allocation flags

struct Pt16 { short x; short y; };
struct Elem20 { unsigned long a; unsigned long b; short x; short y; unsigned char c; unsigned long d; };
struct Vec20 { Elem20* data; long size; long cap; };
struct Vec8 { unsigned char* data; long size; long cap; };

extern "C" {
long fn_803E812C(unsigned char* self, unsigned char* idx);
long fn_803E7D68(unsigned char* self, unsigned char* idx);
void fn_803E6A1C(unsigned char* self, void* rec);
void fn_803E7030(unsigned char* self, void* rec);
unsigned char* fn_803E85E4(Vec20* v, unsigned char* it, unsigned char* unused);
void fn_803E9C0C(Vec8* v, unsigned long n, unsigned char* flag);
void fn_803E9DAC(Vec20* v, unsigned long n, unsigned char* flag);
void fn_802A5A10(void* p);
void fn_803E91C4(unsigned char* self, long n, void* rec);
void fn_803E9848(unsigned char* self, long n);
}

// 0x803E7AD8: value of character *key if its bits are set in 0x21 and 0x22, else (-0x8000,-0x8000)
// NONMATCHING: 65% register allocation / local spills
extern "C" unsigned long fn_803E7AD8(unsigned char* self, unsigned char* key) {
    long found = 0;
    unsigned char k1 = *key;
    if (fn_803E812C(self, &k1)) {
        unsigned char k2 = *key;
        if (fn_803E7D68(self, &k2)) found = 1;
    }
    if (found) return *(unsigned long*)(self + (*key) * 8 + 0x24);
    Pt16 p; p.x = -0x8000; p.y = -0x8000;
    return *(unsigned long*)&p;
}

// 0x803E7B88: like fn_803E7AD8, then sets (flag) or clears (!flag) the character bit in 0x22 and runs the layout step
// NONMATCHING: 50% the local record and the dead flag test are not reproduced
extern "C" void fn_803E7B88(unsigned char* self, unsigned char* key, long flag) {
    long found = 0;
    unsigned char k1 = *key;
    if (fn_803E812C(self, &k1)) {
        unsigned char k2 = *key;
        if (fn_803E7D68(self, &k2)) found = 1;
    }
    unsigned long v;
    Pt16 p;
    if (found) v = *(unsigned long*)(self + (*key) * 8 + 0x24);
    else { p.x = -0x8000; p.y = -0x8000; v = *(unsigned long*)&p; }
    Pt16 r;
    *(unsigned long*)&r = v;
    struct { long a; short x; short y; unsigned char c; unsigned long z; } q;
    q.a = 0; q.x = r.x; q.y = r.y; q.c = *key; q.z = 0;
    if (flag) {
        unsigned char t = *key;
        self[0x22] = self[0x22] | (unsigned char)(1 << t);
        fn_803E6A1C(self, &q);
    } else {
        fn_803E7030(self, &q);
        unsigned char t = *key;
        self[0x22] = self[0x22] & (unsigned char)~(1 << t);
    }
}

// 0x803E7D68: bit test of *idx in byte 0x22
// NONMATCHING: 27% the spilled index and the result copy differ
extern "C" long fn_803E7D68(unsigned char* self, unsigned char* idx) {
    unsigned char t = *idx;
    unsigned char* tp = &t;
    unsigned long n = *tp;
    long a;
    long b;
    if (self[0x22] & (1 << n)) a = 1; else a = 0;
    b = a;
    return b;
}

// 0x803E7DC4: flag set: set bit 0x21 and return; flag clear: clear bit 0x21 and erase the element with key *key
// NONMATCHING: 13% logic from the asm; the second search pass is folded into one loop
extern "C" void fn_803E7DC4(unsigned char* self, unsigned char* key, long flag) {
    unsigned char c = *key;
    if (flag) {
        self[0x21] = self[0x21] | (unsigned char)(1 << c);
        return;
    }
    self[0x21] = self[0x21] & (unsigned char)~(1 << c);
    Vec20* v = (Vec20*)(self + 0x14);
    Elem20* end = (Elem20*)((char*)v->data + v->size * 0x14);
    unsigned long k = *key;
    Elem20* it = end;
    for (Elem20* p = v->data; p != end; p = (Elem20*)((char*)p + 0x14)) {
        if (p->a == k) { it = p; break; }
    }
    if (it != end) fn_803E85E4(v, (unsigned char*)it, 0);
}

// 0x803E812C: bit test of *idx in byte 0x21
// NONMATCHING: 27% the spilled index and the result copy differ
extern "C" long fn_803E812C(unsigned char* self, unsigned char* idx) {
    unsigned char t = *idx;
    unsigned char* tp = &t;
    unsigned long n = *tp;
    long a;
    long b;
    if (self[0x21] & (1 << n)) a = 1; else a = 0;
    b = a;
    return b;
}

// 0x803E8188: byte 0x21 in the top 8 bits
extern "C" unsigned long fn_803E8188(unsigned char* self) {
    return (unsigned long)self[0x21] << 24;
}

// 0x803E8194: append one record (vector end) through fn_803E91C4
// NONMATCHING: 3% the dead fast-path block of the original (constant-false flag) is not reproduced
extern "C" void fn_803E8194(unsigned char* self, void* rec) {
    fn_803E91C4(self, 1, rec);
}

// 0x803E85E4: erase one 0x14-byte element of a vector (memmove the tail down, size--)
// NONMATCHING: 80% the count is computed as a multiply-high; the value is the same
extern "C" unsigned char* fn_803E85E4(Vec20* v, unsigned char* it, unsigned char* unused) {
    unsigned char* end = (unsigned char*)v->data + v->size * 0x14;
    long count = (end - it) / 0x14;
    memmove(it, it + 0x14, (count - 1) * 0x14);
    v->size = v->size - 1;
    return it;
}

// 0x803E8AC4: clear a vector (size = 0), free its storage through the delete hook, then fn_803E9C0C(self, n)
// NONMATCHING: 46% register allocation of the flag local and the copy of n
extern "C" void fn_803E8AC4(Vec8* self, void* unused, unsigned long n) {
    long old = self->size;
    unsigned char f = 0;
    self->size = self->size - old;
    if (self->data) {
        lbl_8054DA1C(self->data);
        self->data = 0;
        self->cap = 0;
    }
    f = 0;
    fn_803E9C0C(self, n, &f);
}

// 0x803E8B80: erase one 8-byte element of a vector
// NONMATCHING: 78% the count is computed as a shift
extern "C" unsigned char* fn_803E8B80(Vec8* v, unsigned char* it) {
    unsigned char* end = v->data + v->size * 8;
    long count = (end - it) / 8;
    memmove(it, it + 8, (count - 1) * 8);
    v->size = v->size - 1;
    return it;
}

// 0x803E8BFC: vector insert of one 8-byte element at pos (fast path when size < cap)
// NONMATCHING: 16% slow path (reallocation) is approximate; fast path follows the asm
extern "C" unsigned char* fn_803E8BFC(Vec8* self, unsigned char* pos, unsigned char* value) {
    if (self->size < self->cap) {
        unsigned char* end = self->data + self->size * 8;
        if (pos <= value && value < end) value += 8;
        memmove(pos + 8, pos, end - pos);
        self->size = self->size + 1;
        pos[0] = value[0]; pos[1] = value[1]; pos[2] = value[2]; pos[3] = value[3];
        pos[4] = value[4]; pos[5] = value[5];
        return pos;
    }
    unsigned long idx = (pos - self->data) / 8;
    unsigned long oldcap = self->cap;
    unsigned long newcap = oldcap ? oldcap * 2 : 1;
    unsigned char* nd = (unsigned char*)lbl_8054DA18(newcap * 8, (long)lbl_80544948);
    memmove(nd, self->data, idx * 8);
    memmove(nd + idx * 8 + 8, self->data + idx * 8, (self->size - idx) * 8);
    nd[idx * 8 + 0] = value[0]; nd[idx * 8 + 1] = value[1]; nd[idx * 8 + 2] = value[2];
    nd[idx * 8 + 3] = value[3]; nd[idx * 8 + 4] = value[4]; nd[idx * 8 + 5] = value[5];
    if (self->data) lbl_8054DA1C(self->data);
    self->data = nd;
    self->cap = newcap;
    self->size = self->size + 1;
    return nd + idx * 8;
}

// 0x803E9A08: allocate storage for n 0x14-byte elements (cap = n); twin of fn_803E9DAC
// NONMATCHING: 51% allocation helper; register allocation and the abort path differ
extern "C" void fn_803E9A08(Vec20* v, unsigned long n, unsigned char* flag) {
    unsigned long max = 0x0CCCCCCC;
    unsigned long m = max ? max : 1;
    if (n > m) {
        fprintf(__files, lbl_8049C570);
        abort();
    }
    v->data = (Elem20*)lbl_8054DA18(n * 0x14, (long)lbl_80544948);
    v->cap = n;
}

// 0x803E9C0C: allocate storage for n 8-byte elements (cap = n); element count left as is
// NONMATCHING: 51% allocation helper; register allocation and the abort path differ
extern "C" void fn_803E9C0C(Vec8* v, unsigned long n, unsigned char* flag) {
    unsigned long max = 0x1FFFFFFF;
    unsigned long m = max ? max : 1;
    if (n > m) {
        fprintf(__files, lbl_8049C570);
        abort();
    }
    v->data = (unsigned char*)lbl_8054DA18(n * 8, (long)lbl_80544948);
    v->cap = n;
}

// 0x803E9CC8: vector clear + free storage (delete hook) + scalar delete when del > 0
// NONMATCHING: 42% pointer-walk loop and dead locals not reproduced
extern "C" void* fn_803E9CC8(Vec20* self, short del) {
    if (self) {
        Elem20* begin = self->data;
        Elem20* end = (Elem20*)((char*)begin + self->size * 0x14);
        for (Elem20* p = end; p > begin; p = (Elem20*)((char*)p - 0x14)) { }
        self->size = 0;
        if (self->data) lbl_8054DA1C(self->data);
    }
    if (del > 0 && self) fn_802A5A10(self);
    return self;
}

// 0x803E9DAC: allocate storage for n 0x14-byte elements (cap = n)
// NONMATCHING: 51% 20-byte twin of fn_803E9C0C; register allocation differs
extern "C" void fn_803E9DAC(Vec20* v, unsigned long n, unsigned char* flag) {
    unsigned long max = 0x0CCCCCCC;
    unsigned long m = max ? max : 1;
    if (n > m) {
        fprintf(__files, lbl_8049C570);
        abort();
    }
    v->data = (Elem20*)lbl_8054DA18(n * 0x14, (long)lbl_80544948);
    v->cap = n;
}

// 0x803E9E68: vtable pointer store
extern "C" void fn_803E9E68(void* self) {
    *(void**)self = (void*)lbl_8049C588;
}

// 0x803E9E78: scalar deleting destructor (no base): delete hook when del > 0
extern "C" void* fn_803E9E78(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
