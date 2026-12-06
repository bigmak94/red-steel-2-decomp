// Magma timing strategy functions (packet D0776, speed mode = default "magma" profile, no extra header).
// Virtual slots of Obj: slot = (offset - 8) / 4. Used: v3 0x14, v4 0x18, v13 0x3c, v14 0x40, v15 0x44, v16 0x48,
// v19 0x54, v25 0x6c, v36 0x98, v38 0xa0, v75 0x134.
// Obj fields: 0x10 pointer to a sub object, 0x14 byte flag. Ent fields: 0x14 pointer to an object, 0x2e flag byte.
// Buf (vector of 16-byte elements): data, size, cap, owner (&v->cap in a temporary), off (insert offset).

struct Obj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* a);
    virtual void v4(void* a);
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(void* a);
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70();
    virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual long v75(void* a);
    unsigned char pad4[0xc];
    Obj* p10;
    unsigned char b14;
};

struct FlagBits {                                   // first field = most significant bit
    unsigned char first : 1;                        // bit 0x80
    unsigned char rest : 7;
};

struct Ent {
    char pad0[0x14];
    Obj* p14;
    char pad18[0x2e - 0x18];
    FlagBits flags;                                 // 0x2e
};

struct Table {
    char pad[0x24];
    Obj** items;                                    // 0x24
    long count;                                     // 0x28
};

struct Elem16 { unsigned long w[4]; };

struct Buf {                                        // vector of Elem16 (also the insert temporary)
    Elem16* data;                                   // 0x00
    unsigned long size;                             // 0x04
    unsigned long cap;                              // 0x08
    unsigned long* owner;                           // 0x0c
    unsigned long off;                              // 0x10
};

struct CbObj {                                      // object behind lbl_8054EB10: callback at 0x9c
    char pad[0x9c];
    void (*fp)(void*);
};

extern void* lbl_8054EB10[2];                       // 8 bytes: pointer to a CbObj
extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern char __files[];
extern const char lbl_8049FB98[];                  // "vector length error"

extern "C" {
int fprintf(void* f, const char* fmt, ...);
void abort();
void fn_80415548(Elem16* p, long n);
void fn_80415674(void* a, void* b);
void* fn_803D69A0(long size, void* p);
void fn_80416058(Buf* b, unsigned long cap, unsigned char* flag);
void fn_80415E88(Buf* b, long n);
void fn_80415F7C(Buf* b, long del);
void fn_802A5A10(void* p);
void fn_80415A6C(Buf* v, long n, unsigned char* flag);
void fn_80415B4C(Buf* v, long n);
void fn_80415B78(Buf* v, long n, Elem16* val);
void fn_80415D48(Buf* d, Elem16* first, Elem16* last, unsigned char* flag);
void fn_80415DE8(Buf* d, long n, Elem16* val, unsigned char* flag);
}

// 0x80415740: copies one word (4 bytes) from *src to *dst
extern "C" void fn_80415740(unsigned long* dst, unsigned long* src) { *dst = *src; }

// 0x8041574C: first element (16 bytes) of v whose first word equals *key, else the end pointer
// NONMATCHING: 93% the loop is laid out with an extra nop (the end pointer is kept in another register)
extern "C" Elem16* fn_8041574C(Buf* v, unsigned long* key) {
    Elem16* end = v->data + v->size;
    for (Elem16* p = v->data; p != end; p++) {
        if (p->w[0] == *key) return p;
    }
    return end;
}

// 0x80415788: calls virtual 4 of every object of the table with self
// The original saves five registers with `bl _savegpr_27`; the magma profile emits stmw/lmw for that, so the
// pragma turns use_lmw_stmw off for this function only (scoped; restored below).
#pragma use_lmw_stmw off
extern "C" void fn_80415788(Obj* self, Table* t) {
    unsigned long off;
    long count = t->count;
    long i = 0;
    off = 0;
    for (; i < count; i++, off += 4) {
        Obj* e = *(Obj**)((char*)t->items + off);
        e->v4(self);
    }
}
#pragma use_lmw_stmw on

// 0x804157F8 / 0x80415808 / 0x80415818 / 0x80415828: tail calls of virtual 19
extern "C" void fn_804157F8(Obj* o) { o->v19(); }
extern "C" void fn_80415808(Obj* o) { o->v19(); }
extern "C" void fn_80415818(Obj* o) { o->v19(); }
extern "C" void fn_80415828(Obj* o) { o->v19(); }

// 0x80415838: callback from the global object; then a virtual step depending on the flag of the argument
extern "C" void fn_80415838(Obj* self, Ent* arg) {
    CbObj* cb = (CbObj*)lbl_8054EB10[0];
    if (cb->fp) cb->fp(cb);
    if (arg->flags.first) {
        if (self->b14 == 0) self->p10->v4(arg);
        arg->p14->v4(self);
    } else {
        if (self->b14 == 0) self->p10->v3(arg);
    }
}

// 0x804158F8: sets the flag bit of the argument when virtual 77 (slot 0x134) returns non-zero, then virtual 25
extern "C" void fn_804158F8(Obj* self, Ent* arg) {
    if (self->v75(arg)) arg->flags.first = 1;
    self->v25(arg);
}

// 0x8041596C / 0x8041597C: tail calls of virtual 36 (0x98)
extern "C" void fn_8041596C(Obj* o) { o->v36(); }
extern "C" void fn_8041597C(Obj* o) { o->v36(); }

// 0x8041598C: tail call of virtual 38 (0xa0)
extern "C" void fn_8041598C(Obj* o) { o->v38(); }

// 0x8041599C: if self->b14 then virtual 4 of (arg + 0x24) with self
extern "C" void fn_8041599C(Obj* self, char* arg) {
    if (!self->b14) return;
    Obj* p = (Obj*)(arg + 0x24);
    if (!p) return;
    p->v4(self);
}

// 0x804159D0 / 0x804159F0: tail calls of virtual 13 (0x3c); 0x804159E0: virtual 14 (0x40)
extern "C" void fn_804159D0(Obj* o) { o->v13(); }
extern "C" void fn_804159E0(Obj* o) { o->v14(); }
extern "C" void fn_804159F0(Obj* o) { o->v13(); }

// 0x80415A00: tail call of virtual 15 (0x44); 0x80415A10: virtual 16 (0x48)
extern "C" void fn_80415A00(Obj* o) { o->v15(); }
extern "C" void fn_80415A10(Obj* o) { o->v16(); }

// 0x80415A20: append one element (default object, then the value)
extern "C" void fn_80415A20(Buf* self, Elem16* arg) {
    fn_80415E88(self, 1);
    fn_80415B78(self, 1, arg);
}

// 0x80415AD4: scalar deleting destructor of the vector (destroy elements, free the buffer when del > 0)
extern "C" void* fn_80415AD4(Buf* self, short del) {
    if (self) {
        if (self->data) {
            fn_80415B4C(self, self->size);
            lbl_8054DA1C(self->data);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x80415B4C: clear n elements (the flag argument is a local zero byte)
extern "C" void fn_80415B4C(Buf* v, long n) {
    unsigned char flag = 0;
    fn_80415A6C(v, n, &flag);
}

// 0x80415A6C is defined after its caller fn_80415B4C (out of address order): inlined otherwise
// 0x80415A6C: shrinks the vector by n elements, destroying the removed ones from the end
// (the third argument is passed by the callers and not used here)
extern "C" void fn_80415A6C(Buf* v, long n, unsigned char* flag) {
    Elem16* end = v->data + v->size;
    v->size -= n;
    while (n != 0) {
        end--;
        fn_80415548(end, -1);
        n--;
    }
}

// 0x80415B78: insert n copies of *val at the end (reallocates; the old buffer is destroyed through the temporary)
// NONMATCHING: 93% register allocation of cap/need and the order of the string argument in the error path
static const unsigned long& ulmax(const unsigned long& a, const unsigned long& b) { return (a < b) ? b : a; }
extern "C" void fn_80415B78(Buf* v, long n, Elem16* val) {
    Buf t;
    t.data = 0;
    t.size = 0;
    t.cap = 0;
    t.owner = &v->cap;
    t.off = 0;
    unsigned long cap = v->cap;
    unsigned long need = v->size + n - cap;
    if (need > 0x0FFFFFFFul - cap) {
        fprintf(__files + 0xa0, lbl_8049FB98);
        abort();
    }
    unsigned long newcap;
    if (cap < 0x05555555ul) {
        unsigned long g = 3 * (cap + 1) / 5;
        newcap = cap + ulmax(g, need);
    } else if (cap < 0x0AAAAAAAul) {
        unsigned long g = (cap + 1) >> 1;
        newcap = cap + ulmax(g, need);
    } else {
        newcap = 0x0FFFFFFFul;
    }
    unsigned char f1 = 0;
    fn_80416058(&t, newcap, &f1);
    t.off = v->size;
    unsigned char f2 = 0;
    fn_80415DE8(&t, n, val, &f2);
    unsigned char f3 = 0;
    fn_80415D48(&t, v->data, v->data + v->size, &f3);
    unsigned long tc = v->cap; v->cap = t.cap; t.cap = tc;
    Elem16* td = v->data; v->data = t.data; t.data = td;
    unsigned long ts = v->size; v->size = t.size; t.size = ts;
    fn_80415F7C(&t, -1);
}

// 0x80415D48: copies [first, last) backwards to the front of the temporary (before its off offset)
extern "C" void fn_80415D48(Buf* d, Elem16* first, Elem16* last, unsigned char* flag) {
    Elem16* p = d->data + d->off;
    while (last > first) {
        last--;
        p--;
        void* r = fn_803D69A0(16, p);
        if (r) fn_80415674(r, last);
        d->off--;
        d->size++;
    }
}

// 0x80415DE8: appends n copies of *val at data + (size + off) elements of the temporary
extern "C" void fn_80415DE8(Buf* d, long n, Elem16* val, unsigned char* flag) {
    Elem16* p = (Elem16*)((char*)d->data + (d->off << 4) + (d->size << 4));
    while (n != 0) {
        void* r = fn_803D69A0(16, p);
        if (r) fn_80415674(r, val);
        n--;
        p++;
        d->size++;
    }
}
