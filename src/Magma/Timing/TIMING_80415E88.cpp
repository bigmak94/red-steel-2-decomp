// Magma timing packet D0777 (speed mode, the default "magma" profile): a 16-byte element vector
// (data, size, capacity, head index), the element class (vtable lbl_8049FBB0, 16 bytes), a timing
// node that visits its items, and a 65-counter statistics class (vtable lbl_8049FCE0).

extern "C" int fprintf(void*, const char*, ...);
extern "C" void abort();
extern char __files[];
extern char lbl_80544948[0x30];                     // heap/allocator argument word (lwz from label)
extern void* (*lbl_8054DA18)(unsigned long, void*); // allocator hook
extern void (*lbl_8054DA1C)(void*);                 // operator delete hook of Magma
extern char lbl_8049FBB0[0x200];                    // vtable of the element class
extern char lbl_8049FCE0[0x400];                    // vtable of the statistics class
extern char lbl_8049FB98[];                         // "vector length error" literal

extern "C" void fn_802A5A10(void*);                 // runtime delete (free)
extern "C" void fn_80415548(void*, long);           // element destructor (deleting, flag -1)
extern "C" void fn_804160DC(struct Vec16*, unsigned long, void*);

// 16-byte element vector: data, size, capacity, ..., head index (0x10)
struct Vec16 {
    char* data;
    unsigned long size;
    unsigned long capacity;
    unsigned long pad;
    unsigned long head;
};

// class with the virtual slots used by this packet (slot n is at vtable offset 8 + 4n)
struct TVirt {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(void* a);
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35();
    virtual void v36(void* a);
    virtual void v37();
    virtual void v38(void* a);
};

// statistics class: vptr, 64 counters, 1 total (0x108 bytes)
struct TStats {
    void* vptr;
    unsigned long c[65];
};

// NONMATCHING: 95% fprintf literal/stream argument order (the original loads the literal first)
// 0x80415E88: capacity growth helper (returns the new capacity needed for n more elements)
extern "C" unsigned long fn_80415E88(Vec16* v, unsigned long n) {
    unsigned long sp10;
    unsigned long spC;
    unsigned long sp8 = n;
    unsigned long cap = v->capacity;
    if (n > 0x0FFFFFFFUL - cap) {
        fprintf((char*)__files + 0xa0, lbl_8049FB98);
        abort();
    }
    if (cap < 0x05555555UL) {
        sp10 = ((cap + 1) * 4 - (cap + 1)) / 5;
        unsigned long* p;
        if (sp10 >= sp8) p = &sp10;
        else p = &sp8;
        return cap + *p;
    }
    if (cap < 0x0AAAAAAAUL) {
        spC = (cap + 1) >> 1;
        unsigned long* p;
        if (spC >= sp8) p = &spC;
        else p = &sp8;
        return cap + *p;
    }
    return 0x0FFFFFFFUL;
}

// 0x80415F7C: destroy all live elements, free the buffer, optionally delete the object
extern "C" void* fn_80415F7C(Vec16* v, short del) {
    if (v) {
        char* begin = v->data + v->head * 16;
        char* end = begin + v->size * 16;
        while (end > begin) {
            end -= 16;
            fn_80415548(end, -1);
        }
        v->size = 0;
        if (v && v->data) {
            unsigned char f = 0;
            fn_804160DC(v, 0, &f);
            lbl_8054DA1C(v->data);
        }
        if (del > 0) fn_802A5A10(v);
    }
    return v;
}

// NONMATCHING: 91.4% fprintf literal/stream argument order (the original loads the literal first)
// 0x80416058: allocate n elements (16 bytes each) and set the capacity
extern "C" void fn_80416058(Vec16* v, unsigned long n) {
    if (n > 0x0FFFFFFFUL) {
        fprintf((char*)__files + 0xa0, lbl_8049FB98);
        abort();
    }
    v->data = (char*)lbl_8054DA18(n * 16, *(void**)lbl_80544948);
    v->capacity = n;
}

// 0x804160DC: remove `count` elements from the end (the third argument is not used)
extern "C" void fn_804160DC(Vec16* v, unsigned long count, void* unused) {
    char* p = v->data + v->size * 16;
    v->size = v->size - count;
    while (count != 0) {
        p -= 16;
        fn_80415548(p, -1);
        count--;
    }
}

// 0x80416144: element constructor (vptr, two words)
extern "C" void fn_80416144(void* self, unsigned long a, unsigned long b) {
    ((void**)self)[0] = lbl_8049FBB0;
    ((unsigned long*)self)[1] = a;
    ((unsigned long*)self)[2] = b;
}

// 0x8041615C: element scalar deleting destructor
extern "C" void* fn_8041615C(void* self, short del) {
    if (self && del > 0 && self) lbl_8054DA1C(self);
    return self;
}

// NONMATCHING: 99.3% the original increments the index before the byte offset
// 0x804161AC: call slot 4 of every item of the owner (owner at +4, items at owner+0x24, count at owner+0x28)
struct TNode {
    void* vptr;
    struct TOwner* owner;
};
struct TOwner {
    char pad[0x24];
    TVirt** items;
    long count;
};
extern "C" void fn_804161AC(TNode* self) {
    long n = self->owner->count;
    for (long i = 0; i < n; i++) {
        TVirt* item = self->owner->items[i];
        item->v4(self);
    }
}

// 0x80416230: empty virtual (returns at once)
extern "C" void fn_80416230() {}

// NONMATCHING: 99.9% branch layout of the (value >= 0x28) select
// 0x80416234: visits the element's sub-records, calling fn_803DC798 for each
extern "C" long fn_803C9F28(unsigned long, unsigned long*);
extern "C" void fn_803D7168(unsigned long*, long);
extern "C" unsigned long* fn_803B7DF8(unsigned long*);
extern "C" void fn_803B7DF0(unsigned long*);
extern "C" unsigned long* fn_803B7DE4(unsigned long*);
extern "C" long fn_803B7E04(unsigned long*);
extern "C" void fn_803DC798(void*, unsigned char*, unsigned long, unsigned long*);
extern "C" void fn_803DC7F0(void*);

extern "C" void fn_80416234(TVirt* self, void* arg1) {
    unsigned long* a1 = (unsigned long*)arg1;
    unsigned long sp10 = a1[2];
    unsigned long it[2];
    fn_803D7168(it, fn_803C9F28(((unsigned long*)self)[2], &sp10) + 0x34);
    while (fn_803B7E04(it) == 0) {
        unsigned long spC = fn_803B7DF8(it)[2];
        unsigned long temp_r29 = *fn_803B7DE4(it) % 5;
        unsigned long* temp_r3 = fn_803B7DE4(it);
        unsigned char sp8;
        if (*temp_r3 >= 0x28) {
            sp8 = 0xFF;
        } else {
            sp8 = *temp_r3 / 5;
        }
        fn_803DC798(arg1, &sp8, temp_r29, &spC);
        fn_803B7DF0(it);
    }
    fn_803DC7F0(arg1);
}

// 0x80416334 / 0x80416344: tail calls of virtual slot 36
extern "C" void fn_80416334(TVirt* self, void* a) { self->v36(a); }
extern "C" void fn_80416344(TVirt* self, void* a) { self->v36(a); }

// 0x80416354: tail call of virtual slot 38
extern "C" void fn_80416354(TVirt* self, void* a) { self->v38(a); }

// NONMATCHING: 99.6% register choice for the trailing zero store
// 0x80416364: statistics constructor (vptr, zeroed counters)
extern "C" void fn_80416364(TStats* s) {
    s->vptr = lbl_8049FCE0;
    for (unsigned long i = 0; i < 65; i++) s->c[i] = 0;
}

// 0x80416424: statistics scalar deleting destructor
extern "C" void* fn_80416424(void* self, short del) {
    if (self && del > 0 && self) lbl_8054DA1C(self);
    return self;
}

// 0x80416474 .. 0x80416514: counter increments (c[i] at offset 4 + 4*i)
extern "C" void fn_80416474(TStats* s) { s->c[0]++; }
extern "C" void fn_80416484(TStats* s) { s->c[1]++; }
extern "C" void fn_80416494(TStats* s) { s->c[2]++; }
extern "C" void fn_804164A4(TStats* s) { s->c[3]++; }
extern "C" void fn_804164B4(TStats* s) { s->c[4]++; }
extern "C" void fn_804164C4(TStats* s, unsigned long n) { s->c[64] += n; }
extern "C" void fn_804164D4(TStats* s) { s->c[5]++; }
extern "C" void fn_804164E4(TStats* s) { s->c[6]++; }
extern "C" void fn_804164F4(TStats* s) { s->c[51]++; }
extern "C" void fn_80416504(TStats* s) { s->c[7]++; }
extern "C" void fn_80416514(TStats* s) { s->c[8]++; }
