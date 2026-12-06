// Magma action TU (packet D0600, 0x803A2360-0x803A3324): byte/id vectors of an owner object
// (per-slot byte vectors with reference counts), in the speed mode of the default "magma" profile.
// The target saves its 5 registers with _savegpr (lmw off), like ACTION_8039FF94.cpp.
#pragma use_lmw_stmw off

// std::vector-like buffer {data, size, capacity} (bytes)
struct Vec { unsigned char* data; unsigned long size; unsigned long cap; };

// vector of 4-byte elements {data, size, capacity} (fn_803A283C)
struct Vec4 { unsigned long* data; unsigned long size; unsigned long cap; };

// id list {data, count}
struct IdList { unsigned long* data; unsigned long count; };

// owner object: vptr, id array (count at 8), slot vectors at 0x10
struct Owner {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(unsigned long a, unsigned long b);   // slot 0x38
    virtual void v13(); virtual void v14();
    virtual void v15(unsigned long a, unsigned long b);   // slot 0x44
    virtual unsigned long v16();                          // slot 0x48: number of entries
    virtual long v17(unsigned long idx);                  // slot 0x4C: byte count of an entry
    virtual long v18(unsigned long a, unsigned long b);   // slot 0x50
    virtual long v19(unsigned long a, unsigned long b);   // slot 0x54
    unsigned long* ids;                                   // 0x4
    unsigned long count;                                  // 0x8
    unsigned long pad;                                    // 0xC
    Vec** slots;                                          // 0x10
};

// static class descriptor (same shape as the ActionCaller kit of ACTION_803A050C.cpp)
struct ClassDesc {
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

extern "C" {
void fn_803A0A6C(Owner* self);
void fn_803A0B10(Owner* self, unsigned long id);
void fn_803A0B74(Owner* self, unsigned long a, unsigned long b);
void fn_803A1278(void* tmp, unsigned long n, unsigned char* flag);
void fn_803A1B4C(void* self, short del);
unsigned char* fn_803A2A6C(Vec* v, unsigned char* pos, unsigned char* out);
unsigned char* fn_803A2C94(Vec* v, unsigned char* old, unsigned long off, long n, unsigned long cap);
unsigned long fn_803A2F08(Vec* v, unsigned long n);
void fn_803A2FD4(Vec* v, unsigned long n, unsigned char* out);
void fn_803A30A8(Vec* v, unsigned long n, unsigned char* out);
void* fn_803A3028(Vec* v, short del);
void fn_803A2D24(Vec* v, unsigned long n, unsigned char* value);
void* fn_804008CC(void* self, long del);
void fn_802A5A10(void* p);
void fn_803A12E0();
void fn_804012AC(void* obj, ClassDesc* desc);
void fn_80402030(void* obj);
void fn_8040085C(void* arr, long size, long n, void* f, void* g);
void __register_global_object(void* obj, void* dtor, void* chain);
void* memmove(void* dst, const void* src, unsigned long n);
void* memcpy(void* dst, const void* src, unsigned long n);
void* memset(void* dst, int c, unsigned long n);
}
extern void (*lbl_8054DA1C)(void*);                        // Magma delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, void*);         // Magma new hook
extern char lbl_80544948[0x30];                            // allocator object of the new hook (its first word is passed)
extern unsigned long lbl_80550F48, lbl_80550F38;           // class ids (QueryInterface)

// 0x803A2360: erase-like helper on slot idx (sp8 is the byte out parameter)
extern "C" void fn_803A2360(Owner* self, long idx, long delta) {
    Vec* s = self->slots[idx];
    unsigned char* p = s->data + delta;
    unsigned char sp8;
    sp8 = 0;
    fn_803A2A6C(s, p, &sp8);
}

// 0x803A23A0: remove an id from the id list, shift the counters of the entries, drop it from the list
// NONMATCHING: 96.5% register choice of the loop counters and two nops from the goto label (logic verified)
extern "C" void fn_803A23A0(Owner* self, unsigned long id, IdList* list) {
    long found;
    fn_803A0A6C(self);
    unsigned char cnt = (unsigned char)self->count;
    for (unsigned char i = 0; i < cnt; i++) {
        if (self->ids[i] == id) { found = i; goto have_found; }
    }
    found = -1;
have_found:
    unsigned long n = self->v16();
    for (unsigned long e = 0; e < n; e++) {
        long k = self->v17(e);
        for (long j = 0; j < k; j++) {
            if ((long)self->slots[e]->data[j] >= found) self->slots[e]->data[j]++;
        }
    }
    if (list != 0) {
        for (unsigned long* p = list->data; p != list->data + list->count; p++) {
            self->v12(*p, id);
        }
    }
}

// 0x803A24E8: remove an id: decrement the counters that are above it
// NONMATCHING: 98.0% register choice of the loop counters and two nops from the goto label (logic verified)
extern "C" void fn_803A24E8(Owner* self, unsigned long id, IdList* list) {
    long found;
    unsigned char cnt = (unsigned char)self->count;
    for (unsigned char i = 0; i < cnt; i++) {
        if (self->ids[i] == id) { found = i; goto have_found; }
    }
    found = -1;
have_found:
    unsigned long n = self->v16();
    for (unsigned long e = 0; e < n; e++) {
        long r = self->v17(e) - 1;
        for (; r >= 0; r--) {
            if (id == (unsigned long)self->v19(r, e)) self->v15(e, r);
        }
    }
    fn_803A0B10(self, id);
    for (unsigned long e = 0; e < n; e++) {
        long k = self->v17(e);
        for (long j = 0; j < k; j++) {
            if ((long)self->slots[e]->data[j] > found) self->slots[e]->data[j]--;
        }
    }
    (void)list;
}

// 0x803A266C: swap the entries of two ids in every slot
// NONMATCHING: 98.5% register choice; the goto labels cost two nops (logic verified)
extern "C" void fn_803A266C(Owner* self, unsigned long a, unsigned long b) {
    long sa, sb;
    unsigned char cnt = (unsigned char)self->count;
    for (unsigned char i = 0; i < cnt; i++) {
        if (self->ids[i] == a) { sa = i; goto have_a; }
    }
    sa = -1;
have_a:
    for (unsigned char i = 0; i < cnt; i++) {
        if (self->ids[i] == b) { sb = i; goto have_b; }
    }
    sb = -1;
have_b:
    unsigned long n = self->v16();
    for (unsigned long e = 0; e < n; e++) {
        long ka = -1, kb = -1;
        unsigned long m = self->v17(e);
        for (unsigned long j = 0; j < m; j++) {
            if (sa == self->v18(j, e)) ka = j;
            else if (sb == self->v18(j, e)) kb = j;
        }
        if (ka != -1 && kb == -1) self->slots[e]->data[ka] = (unsigned char)sb;
        else if (ka == -1 && kb != -1) self->slots[e]->data[kb] = (unsigned char)sa;
    }
    fn_803A0B74(self, a, b);
}

// 0x803A283C: rebuild a 4-byte-element vector through a temporary buffer (n = new capacity request)
// NONMATCHING: 96.2% the target keeps the pointer difference end-data (add/subf) that the optimizer folds to the size; register choice
extern "C" void fn_803A283C(Vec4* v, unsigned long n) {
    Vec4 tmp = {0, 0, 0};
    unsigned char flag = 0;
    fn_803A1278(&tmp, n, &flag);
    unsigned long* old = v->data;
    unsigned long* end = old + v->size;
    unsigned long cnt = end - old;
    memcpy(tmp.data + tmp.size, old, cnt * 4);
    memset(old, 0, cnt * 4);
    tmp.size = tmp.size + cnt;
    v->size = 0;
    unsigned long oc = v->cap;
    v->cap = tmp.cap;
    tmp.cap = oc;
    unsigned long* od = v->data;
    v->data = tmp.data;
    tmp.data = od;
    v->size = tmp.size;
    tmp.size = 0;
    if (tmp.data != 0) { tmp.size = 0; lbl_8054DA1C(tmp.data); }
}

// 0x803A2930: push_back of one value (the value is passed by pointer)
extern "C" void fn_803A2930(Vec* self, unsigned char* value) {
    fn_803A2F08(self, 1);
    fn_803A2D24(self, 1, value);
}

// 0x803A297C: same rebuild for a byte vector (n = new capacity request)
// NONMATCHING: 94.4% the pointer difference end-data is folded by the optimizer (target keeps add/subf); register choice
extern "C" void fn_803A297C(Vec* v, unsigned long n) {
    Vec tmp = {0, 0, 0};
    unsigned char flag = 0;
    fn_803A2FD4(&tmp, n, &flag);
    unsigned char* old = v->data;
    unsigned long cnt = v->size;
    memcpy(tmp.data + tmp.size, old, cnt);
    memset(old, 0, cnt);
    tmp.size = tmp.size + cnt;
    v->size = 0;
    unsigned long oc = v->cap;
    v->cap = tmp.cap;
    tmp.cap = oc;
    unsigned char* od = v->data;
    v->data = tmp.data;
    tmp.data = od;
    v->size = tmp.size;
    tmp.size = 0;
    if (tmp.data != 0) lbl_8054DA1C(tmp.data);
}

// 0x803A2A6C: erase the byte at pos (shift the tail down), returns pos
extern "C" unsigned char* fn_803A2A6C(Vec* v, unsigned char* pos, unsigned char* out) {
    (void)out;
    memmove(pos, pos + 1, (v->data + v->size) - pos - 1);
    v->size = v->size - 1;
    return pos;
}

// 0x803A2AD0: insert the byte *val at pos (grows through fn_803A2C94 when the vector is full)
// NONMATCHING: 91.5% extsb of the else-path byte copy missing, end-pos folded; the else path returns the memmove result as in the asm (logic verified)
extern "C" unsigned char* fn_803A2AD0(Vec* v, unsigned char* pos, unsigned char* val) {
    if (v->size >= v->cap) {
        fn_803A2F08(v, 1);
    } else {
        unsigned char* end = v->data + v->size;
        signed char* vp = (signed char*)val;
        if (pos <= val && val < end) vp += 1;
        v->size = v->size + 1;
        unsigned long cnt = end - pos;
        unsigned char* ret = (unsigned char*)memmove((end + 1) - cnt, pos, cnt);
        { char c = *(char*)vp; *pos = c; }
        return ret;
    }
    unsigned char* data = v->data;
    unsigned long cap = v->cap;
    unsigned long off = pos - data;
    unsigned long newcap = fn_803A2F08(v, 1);
    unsigned char sp8 = 0;
    fn_803A2FD4(v, newcap, &sp8);
    signed char* sv = (signed char*)val;
    { char c2 = *(char*)val; ((signed char*)v->data)[off] = c2; }
    unsigned char* res = fn_803A2C94(v, data, off, 1, cap);
    return res;
}

// 0x803A2BD0: scalar deleting destructor of the byte vector
// NONMATCHING: 94.8% the target zeroes the size with subf r0,r0,r0 (register choice differs)
extern "C" Vec* fn_803A2BD0(Vec* self, short del) {
    if (self) {
        unsigned char* d = self->data;
        if (d) {
            self->size = 0;
            lbl_8054DA1C(d);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803A2C4C: class id getter
extern "C" unsigned long fn_803A2C4C() { return lbl_80550F48; }

// 0x803A2C54 / 0x803A2C74: QueryInterface by class id (this or 0)
extern "C" void* fn_803A2C54(void* self, unsigned long id) {
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}
extern "C" void* fn_803A2C74(void* self, unsigned long id) {
    if (id == lbl_80550F48) return self;
    if (id == lbl_80550F38) return self;
    return 0;
}

// 0x803A2C94: grow path of fn_803A2AD0: copy the head, leave a gap of n bytes, copy the tail, free the old buffer
// NONMATCHING: 98.9% register choice of the memmove arguments (logic verified)
extern "C" unsigned char* fn_803A2C94(Vec* v, unsigned char* old, unsigned long off, long n, unsigned long cap) {
    (void)cap;
    if (old != 0) {
        unsigned char* nd = v->data;
        memmove(nd, old, off);
        unsigned char* dst = nd + off + n;
        unsigned char* src = old + off;
        unsigned char* end = old + v->size;
        memmove(dst, src, end - src);
        lbl_8054DA1C(old);
    }
    v->size = v->size + n;
    return v->data + off;
}

// 0x803A2D24: append n copies of *value at the end (reallocates through a temporary vector)
// NONMATCHING: 92.5% two extra stack words of the target (&self->cap, 0) and register choice (logic verified)
extern "C" void fn_803A2D24(Vec* self, unsigned long n, unsigned char* value) {
    Vec tmp = {0, 0, 0};
    unsigned long cap = self->cap;
    unsigned long need = (self->size + n) - cap;
    unsigned long newcap;
    if (need > (unsigned long)(-1 - cap)) {
        fn_803A12E0();
    }
    if (cap < 0x55555555U) {
        unsigned long t = ((cap + 1) * 4 - (cap + 1)) / 5;
        unsigned long* p = (t < need) ? &need : &t;
        newcap = cap + *p;
    } else if (cap < 0xAAAAAAAAU) {
        unsigned long t = (cap + 1) >> 1;
        unsigned long* p = (t < need) ? &need : &t;
        newcap = cap + *p;
    } else {
        newcap = (unsigned long)-1;
    }
    unsigned char flag = 0;
    fn_803A30A8(&tmp, newcap, &flag);
    memset(tmp.data + tmp.size + self->size, *value, n);
    tmp.size = tmp.size + n;
    unsigned char* od = self->data;
    unsigned long cnt = (od + self->size) - od;
    memcpy(tmp.data + (self->size - cnt), od, cnt);
    memset(od, 0, cnt);
    tmp.size = tmp.size + cnt;
    self->size = 0;
    unsigned long oc = self->cap;
    self->cap = tmp.cap;
    tmp.cap = oc;
    unsigned char* nd = self->data;
    self->data = tmp.data;
    tmp.data = nd;
    self->size = tmp.size;
    tmp.size = 0;
    fn_803A3028(&tmp, -1);
}

// 0x803A2F08: capacity growth policy: returns cap + max(grow, n) (the new capacity for n more elements)
// NONMATCHING: 99.8% stack slot assignment of the temporaries (logic verified)
extern "C" unsigned long fn_803A2F08(Vec* v, unsigned long n) {
    unsigned long sn = n;
    unsigned long cap = v->cap;
    if (n > (unsigned long)(-1 - cap)) {
        fn_803A12E0();
    }
    if (cap < 0x55555555U) {
        unsigned long t = ((cap + 1) * 4 - (cap + 1)) / 5;
        unsigned long* p = (t < sn) ? &sn : &t;
        return cap + *p;
    }
    if (cap < 0xAAAAAAAAU) {
        unsigned long t = (cap + 1) >> 1;
        unsigned long* p = (t < sn) ? &sn : &t;
        return cap + *p;
    }
    return (unsigned long)-1;
}

// 0x803A2FD4: allocate a new buffer of n bytes through the Magma new hook
extern "C" void fn_803A2FD4(Vec* v, unsigned long n, unsigned char* out) {
    (void)out;
    v->data = (unsigned char*)lbl_8054DA18(n, *(void**)lbl_80544948);
    v->cap = n;
}

// 0x803A3028: destructor of the byte vector without the del-free of a fresh buffer (del > 0 frees self)
// NONMATCHING: 95.9% the size is zeroed in a different place (extra store in the null branch)
extern "C" void* fn_803A3028(Vec* self, short del) {
    if (self) {
        self->size = 0;
        unsigned char* d = self->data;
        if (d) {
            self->size = 0;
            lbl_8054DA1C(d);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803A30A8: allocate a new buffer of n bytes (same body as fn_803A2FD4, another TU)
extern "C" void fn_803A30A8(Vec* v, unsigned long n, unsigned char* out) {
    (void)out;
    v->data = (unsigned char*)lbl_8054DA18(n, *(void**)lbl_80544948);
    v->cap = n;
}

// 0x803A30FC: static initialiser of the TU (class descriptor, registrar object, two arrays, one guarded object)
extern "C" void* fn_803A324C(void* self, short del);
extern "C" void* fn_803A32B8(void* self, short del);
extern ClassDesc lbl_8053F780;
extern char lbl_804982A0[], lbl_80498120[], lbl_804981FC[];
extern char lbl_8054D800, lbl_8054EBE0;                    // small labels (sda21 addressing)
extern char lbl_8053F798[], lbl_8053F7A4[], lbl_8053F7CC[], lbl_80498290[], lbl_80498284[];
extern void* lbl_8054EBE4;                                  // registrar object (vptr only)
struct Obj1C { void* vptr; char rest[0x18]; };
struct Obj0C { void* vptr; char rest[0x8]; };
extern Obj1C lbl_8053F7B0;                                  // array object (0x1C bytes)
extern Obj0C lbl_8053F7D8;                                  // array object (0xC bytes)
extern unsigned char lbl_8054EBE8;                          // initialised flag
extern "C" void fn_803A30FC() {
    lbl_8053F780.name = lbl_804982A0 + 0x14;
    lbl_8053F780.idptr = &lbl_8054D800;
    lbl_8053F780.p8 = 0;
    lbl_8053F780.pC = &lbl_8054EBE0;
    lbl_8053F780.b10 = 1; lbl_8053F780.b11 = 0; lbl_8053F780.b12 = 0; lbl_8053F780.b13 = 0; lbl_8053F780.b14 = 0;
    fn_804012AC(&lbl_8054EBE4, &lbl_8053F780);
    lbl_8054EBE4 = lbl_80498120; fn_80402030(&lbl_8054EBE4);
    lbl_8054EBE4 = lbl_804981FC; fn_80402030(&lbl_8054EBE4);
    __register_global_object(&lbl_8054EBE4, (void*)fn_803A1B4C, lbl_8053F798);
    fn_8040085C(&lbl_8053F7B0, 0x1C, 1, 0, 0);
    lbl_8053F7B0.vptr = lbl_80498290;
    __register_global_object(&lbl_8053F7B0, (void*)fn_803A32B8, lbl_8053F7A4);
    if ((signed char)lbl_8054EBE8 == 0) {
        fn_8040085C(&lbl_8053F7D8, 0xC, 1, 0, 0);
        lbl_8053F7D8.vptr = lbl_80498284;
        __register_global_object(&lbl_8053F7D8, (void*)fn_803A324C, lbl_8053F7CC);
        lbl_8054EBE8 = 1;
    }
}
// 0x803A324C / 0x803A32B8: scalar deleting destructor (base destructor, then the delete hook)
extern "C" void* fn_803A324C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
extern "C" void* fn_803A32B8(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

