// Magma widget/container helpers (packet D0684, speed mode = default "magma" profile, no extra header).
// Layout of the 16-byte-element container ("Deq") and of its iterator ("Ref") as read from the asm.

struct Tbl { char pad[0x24]; void** tab; long count; };   // block map: table at 0x24, count at 0x28
struct Ref { Tbl* tbl; long idx; };                          // 0x0 tbl, 0x4 index
struct Deq { void* base; long size; unsigned long start; void* owner; long front; };   // 0x0,0x4,0x8,0xc,0x10

extern void (*lbl_8054DA1C)(void*);                          // Magma delete hook (called through a pointer)
extern char lbl_805439E8[0x10];
extern unsigned long lbl_80551158, lbl_805510E8, lbl_80550F28, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
extern char lbl_8049B3E0[];
extern char __files[];

extern "C" {
void fn_802A5A10(void* p);
void fn_803D6A88(void* self, long idx);
void* fn_803D6D58(Ref* self);
void fn_803D6FD4(Deq* self, unsigned long n, void* val, unsigned char* flag);
void fn_803D6F34(Deq* self, void* begin, void* end, unsigned char* flag);
void fn_803D69A8(void* self, long idx, unsigned char* flag);
void* fn_803D69A0(unsigned long size, void* p);
void fn_803D685C(void* q, void* src);
void fn_803D7168(void* it, void* self);
void* fn_803D7184(void* self);
void fn_803B9DE8(void* it, long flag);
void fn_803A763C(void* it);
void* fn_803D7228(void* self);
void* fn_803D72D4(void* self);
void* fn_803D73B0(void* self);
void fn_803D7454(void* self, long flag);
void fn_803D7530(void* it, unsigned long cap, unsigned char* flag);
int fprintf(void* f, const char* fmt, ...);
void abort();
}

// 0x803D6A10: scalar deleting destructor of the Ref iterator
extern "C" void* fn_803D6A10(Ref* self, short del) {
    if (self) {
        if (self->tbl) {
            fn_803D6A88(self, self->idx);
            lbl_8054DA1C(self->tbl);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803D6A88: destroys the element at idx with a local flag
extern "C" void fn_803D6A88(void* self, long idx) {
    unsigned char flag = 0;
    fn_803D69A8(self, idx, &flag);
}

// NONMATCHING: 99.7% loop flag register allocation (the final compare is cmplw with operands swapped)
// 0x803D6AB4: find the value v in the container (iterator walk over the block map); 1 if found
struct Iter { char* m; char* cur; };
extern "C" unsigned long fn_803D6AB4(void* self, unsigned long v) {
    Iter it;
    fn_803D7168(&it, self);
    goto cond;
body:
    if (*(unsigned long*)(it.cur + 0x10) == v) {
        fn_803B9DE8(&it, 1);
        return 1;
    }
    fn_803A763C(&it.cur);
cond:
    {
        int r = 1;
        if (it.m != 0) {
            if (it.m + 4 != it.cur) r = 0;
        }
        if (r == 0) goto body;
    }
    return 0;
}

// 0x803D6B4C: ++index, then the tail call
extern "C" void* fn_803D6B4C(Ref* self) {
    self->idx = self->idx + 1;
    return fn_803D7184(self);
}

// 0x803D6B5C: element at the current index of the block table
extern "C" void* fn_803D6B5C(Ref* self) {
    return self->tbl->tab[self->idx];
}

// 0x803D6B74: index is out of range (idx < 0 or idx >= count)
extern "C" long fn_803D6B74(Ref* self) {
    long r = 1;
    long i = self->idx;
    if (i >= 0 && i < self->tbl->count) r = 0;
    return r;
}

// 0x803D6BA0: set the table, rewind through fn_803D7228; returns self
extern "C" void* fn_803D6BA0(Ref* self, Tbl* t) {
    self->tbl = t;
    fn_803D7228(self);
    return self;
}

// 0x803D6BD4: --index, then the tail call
extern "C" void* fn_803D6BD4(Ref* self) {
    self->idx = self->idx - 1;
    return fn_803D72D4(self);
}

// 0x803D6BE4: ++index, then the tail call
extern "C" void* fn_803D6BE4(Ref* self) {
    self->idx = self->idx + 1;
    return fn_803D73B0(self);
}

// 0x803D6BF4: same as fn_803D6B5C
extern "C" void* fn_803D6BF4(Ref* self) {
    return self->tbl->tab[self->idx];
}

// 0x803D6C0C: same as fn_803D6B74
extern "C" long fn_803D6C0C(Ref* self) {
    long r = 1;
    long i = self->idx;
    if (i >= 0 && i < self->tbl->count) r = 0;
    return r;
}

// 0x803D6C38: index = count - 1, then the tail call
extern "C" void* fn_803D6C38(Ref* self) {
    self->idx = self->tbl->count - 1;
    return fn_803D72D4(self);
}

// 0x803D6C4C: set the table, reset through fn_803D6D58; returns self
extern "C" void* fn_803D6C4C(Ref* self, Tbl* t) {
    self->tbl = t;
    fn_803D6D58(self);
    return self;
}

// 0x803D6C80 / 0x803D6C8C: address of a global table
extern "C" void* fn_803D6C80() { return lbl_805439E8; }
extern "C" void* fn_803D6C8C() { return lbl_805439E8; }

// 0x803D6C98: value of a global
extern "C" unsigned long fn_803D6C98() { return lbl_80551158; }

// 0x803D6CA0: QueryInterface-style id test against seven class ids; returns self on a match
extern "C" void* fn_803D6CA0(void* self, unsigned long id) {
    if (id == lbl_80551158) return self;
    if (id == lbl_805510E8) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803D6CFC: same as fn_803D6CA0
extern "C" void* fn_803D6CFC(void* self, unsigned long id) {
    if (id == lbl_80551158) return self;
    if (id == lbl_805510E8) return self;
    if (id == lbl_80550F28) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803D6D58: index = 0, then the tail call
extern "C" void* fn_803D6D58(Ref* self) {
    self->idx = 0;
    return fn_803D73B0(self);
}

// NONMATCHING: 94.0% fprintf argument order (original loads the message literal first) and the flag/temp slot layout
// 0x803D6D64: insert n copies of val at the back of the container (grow into a temporary, swap, destroy)
struct Flag { unsigned char b; char pad[3]; };
extern "C" void fn_803D6D64(Deq* self, unsigned long n, void* val) {
    Deq tmp;
    unsigned long need;
    unsigned long a;
    unsigned long b;
    unsigned long newcap;
    Flag flag1, flag2, flag3;
    unsigned long start;

    tmp.base = 0;
    tmp.size = 0;
    tmp.start = 0;
    tmp.owner = &self->start;
    tmp.front = 0;

    start = self->start;
    need = (unsigned long)self->size + n - start;
    if (need > 0x0FFFFFFFUL - start) {
        fprintf((char*)__files + 0xa0, lbl_8049B3E0);
        abort();
    }
    if (start < 0x05555555UL) {
        a = (3UL * (start + 1)) / 5;
        newcap = start + *(a >= need ? &a : &need);
    } else if (start < 0x0AAAAAAAUL) {
        b = (start + 1) >> 1;
        newcap = start + *(b >= need ? &b : &need);
    } else {
        newcap = 0x0FFFFFFFUL;
    }

    flag1.b = 0;
    fn_803D7530(&tmp, newcap, &flag1.b);
    tmp.front = self->size;
    flag2.b = 0;
    fn_803D6FD4(&tmp, n, val, &flag2.b);
    flag3.b = 0;
    fn_803D6F34(&tmp, self->base, (char*)self->base + (self->size << 4), &flag3.b);

    {
        unsigned long s = self->start;
        self->start = tmp.start;
        tmp.start = s;
    }
    {
        void* bb = self->base;
        self->base = tmp.base;
        tmp.base = bb;
    }
    {
        long sz = self->size;
        self->size = tmp.size;
        tmp.size = sz;
    }
    fn_803D7454(&tmp, -1);
}

// 0x803D6F34: copy [begin, end) backwards onto the front of the container
extern "C" void fn_803D6F34(Deq* self, void* begin, void* end, unsigned char* flag) {
    char* p = (char*)self->base + (self->front << 4);
    while ((unsigned long)end > (unsigned long)begin) {
        end = (char*)end - 16;
        p -= 16;
        void* q = fn_803D69A0(16, p);
        if (q) fn_803D685C(q, end);
        self->front = self->front - 1;
        self->size = self->size + 1;
    }
}

// 0x803D6FD4: append n copies of val
extern "C" void fn_803D6FD4(Deq* self, unsigned long n, void* val, unsigned char* flag) {
    char* p = (char*)self->base + (self->front << 4) + (self->size << 4);
    while (n != 0) {
        void* q = fn_803D69A0(16, p);
        if (q) fn_803D685C(q, val);
        n = n - 1;
        p += 16;
        self->size = self->size + 1;
    }
}

// NONMATCHING: 95.1% same fprintf argument-order difference as fn_803D6D64
// 0x803D7074: new capacity for a request of n elements (abort if it exceeds max_size)
extern "C" unsigned long fn_803D7074(Deq* self, unsigned long n) {
    unsigned long start = self->start;
    unsigned long a;
    unsigned long b;
    if (n > 0x0FFFFFFFUL - start) {
        const char* m = lbl_8049B3E0;
        fprintf((char*)__files + 0xa0, m);
        abort();
    }
    if (start < 0x05555555UL) {
        a = (3UL * (start + 1)) / 5;
        return start + *(a >= n ? &a : &n);
    } else if (start < 0x0AAAAAAAUL) {
        b = (start + 1) >> 1;
        return start + *(b >= n ? &b : &n);
    }
    return 0x0FFFFFFFUL;
}
