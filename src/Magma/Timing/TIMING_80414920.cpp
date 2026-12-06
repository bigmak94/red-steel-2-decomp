// Magma timing class helpers (packet D0774, speed mode = default "magma" profile, no extra header).
#pragma use_lmw_stmw off

// timing object: 0x1c result pointer, 0x24 sub-object, 0x28 embedded member
struct Node {
    char p0[0x1c];
    void* f1c;
    void* f20;
    void* f24;
    char f28[0x10];
};

// sequence of object pointers: 0x4 array, 0x8 count (also read as unsigned char)
struct Seq {
    unsigned long a0;
    void** arr;
    unsigned long n;
};

struct CtxA {                                       // 0x10 array, 0x14 count
    char p[0x10];
    void** arr;
    long n;
};

struct CtxB {                                       // 0x24 array, 0x28 count
    char p[0x24];
    void** arr;
    long n;
};

struct CtxC {                                       // 0x14 object pointer
    char p[0x14];
    void* obj;
};

extern "C" {
void* fn_803EA0CC(void*);
void* fn_803EAB9C(void*, void*);
void* fn_803EABA4(void*, void*);
unsigned long fn_804061C8(void*);
void* fn_804061E4(void*, unsigned long);
void fn_804061EC(void*, void*, void*);
void fn_80407120(void*);
}

extern void (*lbl_8054DA1C)(void*);                // operator delete hook of Magma (called through a pointer)
extern char lbl_8049F930[];                        // vtable of the timing class

// Virtual views of the timing objects: vN is the slot at byte offset 8 + 4N (two header words).

// Only the slots a view uses have their real signature; the others are never called.

struct VZ {
    virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3(); virtual void* v4(); virtual void* v5(); virtual void* v6(); virtual void* v7();
    virtual void* v8(); virtual void* v9(); virtual void* v10(); virtual void* v11(); virtual void* v12(); virtual void* v13(); virtual void* v14(); virtual void* v15();
    virtual void* v16(); virtual void* v17(); virtual void* v18(); virtual void* v19(); virtual void* v20(); virtual void* v21(); virtual void* v22(); virtual void* v23();
    virtual void* v24(); virtual void* v25(); virtual void* v26(); virtual void* v27(); virtual void* v28(); virtual void* v29(); virtual void* v30(); virtual void* v31();
    virtual void* v32(); virtual void* v33(); virtual void* v34(); virtual void* v35(); virtual void* v36(); virtual void* v37(); virtual void* v38(); virtual void* v39();
    virtual void* v40(); virtual void* v41(); virtual void* v42(); virtual void* v43(); virtual void* v44(); virtual void* v45(); virtual void* v46(); virtual void* v47();
    virtual void* v48(); virtual void* v49(); virtual void* v50(); virtual void* v51(); virtual void* v52(); virtual void* v53(); virtual void* v54(); virtual void* v55();
    virtual void* v56(); virtual void* v57(); virtual void* v58(); virtual void* v59(); virtual void* v60(); virtual void* v61(); virtual void* v62(); virtual void* v63();
};

struct VV {
    virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3(); virtual void* v4(void*); virtual void* v5(void*); virtual void* v6(); virtual void* v7();
    virtual void* v8(); virtual void* v9(); virtual void* v10(); virtual void* v11(); virtual void* v12(); virtual void* v13(); virtual void* v14(); virtual void* v15();
    virtual void* v16(); virtual void* v17(); virtual void* v18(); virtual void* v19(); virtual void* v20(); virtual void* v21(); virtual void* v22(); virtual void* v23();
    virtual void* v24(); virtual void* v25(); virtual void* v26(); virtual void* v27(); virtual void* v28(); virtual void* v29(); virtual void* v30(); virtual void* v31();
    virtual void* v32(); virtual void* v33(); virtual void* v34(); virtual void* v35(); virtual void* v36(); virtual void* v37(); virtual void* v38(); virtual void* v39();
    virtual void* v40(); virtual void* v41(); virtual void* v42(); virtual void* v43(); virtual void* v44(); virtual void* v45(); virtual void* v46(); virtual void* v47();
    virtual void* v48(); virtual void* v49(); virtual void* v50(); virtual void* v51(); virtual void* v52(); virtual void* v53(); virtual void* v54(); virtual void* v55();
    virtual void* v56(); virtual void* v57(); virtual void* v58(); virtual void* v59(); virtual void* v60(); virtual void* v61(); virtual void* v62(); virtual void* v63();
};

struct VR {
    virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3(); virtual void* v4(); virtual void* v5(); virtual void* v6(); virtual void* v7(void*);
    virtual void* v8(); virtual void* v9(); virtual void* v10(); virtual void* v11(); virtual void* v12(); virtual void* v13(); virtual void* v14(); virtual void* v15();
    virtual void* v16(); virtual void* v17(); virtual void* v18(); virtual void* v19(); virtual void* v20(); virtual void* v21(); virtual void* v22(); virtual void* v23();
    virtual void* v24(); virtual void* v25(); virtual void* v26(); virtual void* v27(); virtual void* v28(); virtual void* v29(); virtual void* v30(); virtual void* v31();
    virtual void* v32(); virtual void* v33(); virtual void* v34(); virtual void* v35(); virtual void* v36(); virtual void* v37(); virtual void* v38(); virtual void* v39();
    virtual void* v40(); virtual void* v41(); virtual void* v42(); virtual void* v43(); virtual void* v44(); virtual void* v45(); virtual void* v46(); virtual void* v47();
    virtual void* v48(); virtual void* v49(); virtual void* v50(); virtual void* v51(); virtual void* v52(); virtual void* v53(); virtual void* v54(); virtual void* v55();
    virtual void* v56(); virtual void* v57(); virtual void* v58(); virtual void* v59(); virtual void* v60(); virtual void* v61(); virtual void* v62(); virtual void* v63();
};

struct VC {
    virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3(); virtual void* v4(); virtual void* v5(); virtual void* v6(); virtual void* v7(void*, long, long);
    virtual void* v8(); virtual void* v9(); virtual void* v10(); virtual void* v11(); virtual void* v12(); virtual void* v13(long, long); virtual void* v14(); virtual void* v15();
    virtual void* v16(); virtual void* v17(); virtual void* v18(); virtual void* v19(); virtual void* v20(); virtual void* v21(); virtual void* v22(); virtual void* v23();
    virtual void* v24(); virtual void* v25(); virtual void* v26(); virtual void* v27(); virtual void* v28(); virtual void* v29(); virtual void* v30(); virtual void* v31();
    virtual void* v32(); virtual void* v33(); virtual void* v34(); virtual void* v35(); virtual void* v36(); virtual void* v37(); virtual void* v38(); virtual void* v39();
    virtual void* v40(); virtual void* v41(); virtual void* v42(); virtual void* v43(); virtual void* v44(); virtual void* v45(); virtual void* v46(); virtual void* v47();
    virtual void* v48(); virtual void* v49(); virtual void* v50(); virtual void* v51(); virtual void* v52(); virtual void* v53(); virtual void* v54(); virtual void* v55();
    virtual void* v56(); virtual void* v57(); virtual void* v58(); virtual void* v59(); virtual void* v60(); virtual void* v61(); virtual void* v62(); virtual void* v63();
};

struct VS {
    virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3(); virtual void* v4(); virtual void* v5(); virtual void* v6(); virtual void* v7();
    virtual void* v8(); virtual void* v9(); virtual void* v10(); virtual void* v11(); virtual void* v12(); virtual void* v13(); virtual void* v14(); virtual void* v15();
    virtual void* v16(); virtual void* v17(long); virtual void* v18(); virtual void* v19(long, long); virtual void* v20(); virtual void* v21(); virtual void* v22(); virtual void* v23();
    virtual void* v24(); virtual void* v25(); virtual void* v26(); virtual void* v27(); virtual void* v28(); virtual void* v29(); virtual void* v30(); virtual void* v31();
    virtual void* v32(); virtual void* v33(); virtual void* v34(); virtual void* v35(); virtual void* v36(); virtual void* v37(); virtual void* v38(); virtual void* v39();
    virtual void* v40(); virtual void* v41(); virtual void* v42(); virtual void* v43(); virtual void* v44(); virtual void* v45(); virtual void* v46(); virtual void* v47();
    virtual void* v48(); virtual void* v49(); virtual void* v50(); virtual void* v51(); virtual void* v52(); virtual void* v53(); virtual void* v54(); virtual void* v55();
    virtual void* v56(); virtual void* v57(); virtual void* v58(); virtual void* v59(); virtual void* v60(); virtual void* v61(); virtual void* v62(); virtual void* v63();
};


extern "C" void fn_80414B5C(Node* self, void* ctx, Seq* seq);
extern "C" void fn_80414BF8(Node* self, void* ctx, Seq* seq);

// NONMATCHING: 95.5% register order of res/e (the original keeps res in r28 and e in r30)
// 0x80414920: build the result object, then walk the sequence
extern "C" void fn_80414920(Node* self, Seq* x) {
    unsigned long tmp = x->n;
    void* res = fn_803EAB9C(fn_803EA0CC(self), &tmp);
    self->f1c = res;
    ((VR*)res)->v7(x);
    unsigned long cnt = fn_804061C8(x);
    for (unsigned long i = 0; i < cnt; i++) {
        void* e = fn_804061E4(x, i);
        fn_80407120(self->f28);
        ((VV*)e)->v5(self);
        fn_804061EC(res, (char*)e + 4, self->f28);
    }
}

// 0x804149E4: build the sub-object, then 80414B5C
extern "C" void fn_804149E4(Node* self, Seq* x) {
    void* m = ((VZ*)x)->v0();
    self->f24 = fn_803EABA4(fn_803EA0CC(m), m);
    ((VZ*)self->f24)->v6();
    fn_80414B5C(self, self->f24, x);
}

// 0x80414A68: as 804149E4 but walks with 80414BF8
extern "C" void fn_80414A68(Node* self, Seq* x) {
    void* m = ((VZ*)x)->v0();
    self->f24 = fn_803EABA4(fn_803EA0CC(m), m);
    ((VZ*)self->f24)->v6();
    fn_80414BF8(self, self->f24, x);
}

// 0x80414AEC..0x80414B4C: tail calls of virtual slots 0xf4, 0xf8, 0xfc
extern "C" void* fn_80414AEC(void* a) { return ((VZ*)a)->v59(); }
extern "C" void* fn_80414AFC(void* a) { return ((VZ*)a)->v60(); }
extern "C" void* fn_80414B0C(void* a) { return ((VZ*)a)->v60(); }
extern "C" void* fn_80414B1C(void* a) { return ((VZ*)a)->v61(); }
extern "C" void* fn_80414B2C(void* a) { return ((VZ*)a)->v61(); }
extern "C" void* fn_80414B3C(void* a) { return ((VZ*)a)->v61(); }
extern "C" void* fn_80414B4C(void* a) { return ((VZ*)a)->v61(); }

// 0x80414B5C: for each element of seq: element->v5(self), then ctx->v7(self->f1c, 0, -1)
extern "C" void fn_80414B5C(Node* self, void* ctx, Seq* seq) {
    unsigned long n = seq->n;
    for (unsigned long i = 0; i < n; i++) {
        self->f1c = 0;
        ((VV*)seq->arr[i])->v5(self);
        ((VC*)ctx)->v7(self->f1c, 0, -1);
    }
}

// NONMATCHING: 98.4% one extra nop after the search-loop branch (goto form); counter registers differ
// 0x80414BF8: two sequence passes plus a search of the element table per (i, j)
extern "C" void fn_80414BF8(Node* self, void* ctx, Seq* seq) {
    unsigned long n = seq->n;
    for (unsigned long i = 0; i < n; i++) {
        self->f1c = 0;
        ((VV*)seq->arr[i])->v5(self);
        ((VC*)ctx)->v7(self->f1c, 0, -1);
    }
    unsigned long c2 = (unsigned long)((VZ*)seq)->v16();
    for (unsigned long i = 0; i < c2; i++) {
        unsigned long c3 = (unsigned long)((VS*)seq)->v17(i);
        for (unsigned long j = 0; j < c3; j++) {
            unsigned long key = (unsigned long)((VS*)seq)->v19(j, i);
            unsigned char cnt = (unsigned char)seq->n;
            long idx;
            for (unsigned char k = 0; k < cnt; k++) {
                if ((unsigned long)seq->arr[k] == key) {
                    idx = k;
                    goto found;
                }
            }
            idx = -1;
found:
            ((VC*)ctx)->v13(i, idx);
        }
    }
}

// 0x80414D64, 0x80414D68: empty virtuals
extern "C" void fn_80414D64() {}
extern "C" void fn_80414D68() {}

// 0x80414D6C: constructor step (vtable, one word)
extern "C" void fn_80414D6C(void* self, void* p) {
    *(void**)self = lbl_8049F930;
    ((void**)self)[1] = p;
}

// 0x80414D80: deleting destructor (no base destructor)
extern "C" void* fn_80414D80(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// NONMATCHING: 99.2% loop increment order (the original bumps the counter before the byte offset)
// 0x80414DD0: for each element of ctx (0x10 array, 0x14 count): element->v4(self)
extern "C" void fn_80414DD0(void* self, CtxA* ctx) {
    long n = ctx->n;
    for (long i = 0; i < n; i++) {
        void* e = ctx->arr[i];
        ((VV*)e)->v4(self);
    }
}

// NONMATCHING: 99.2% loop increment order (the original bumps the counter before the byte offset)
// 0x80414E40: same over the 0x24 array / 0x28 count
extern "C" void fn_80414E40(void* self, CtxB* ctx) {
    long n = ctx->n;
    for (long i = 0; i < n; i++) {
        void* e = ctx->arr[i];
        ((VV*)e)->v4(self);
    }
}

// 0x80414EB0..0x80414EE0: tail calls of virtual slot 0x54
extern "C" void* fn_80414EB0(void* a) { return ((VZ*)a)->v19(); }
extern "C" void* fn_80414EC0(void* a) { return ((VZ*)a)->v19(); }
extern "C" void* fn_80414ED0(void* a) { return ((VZ*)a)->v19(); }
extern "C" void* fn_80414EE0(void* a) { return ((VZ*)a)->v19(); }

// 0x80414EF0: tail call of virtual slot 0x18 on c->obj with a
extern "C" void* fn_80414EF0(void* a, CtxC* c) {
    void* o = c->obj;
    return ((VV*)o)->v4(a);
}

// 0x80414F0C, 0x80414F1C: tail calls of virtual slots 0x6c and 0x98
extern "C" void* fn_80414F0C(void* a) { return ((VZ*)a)->v25(); }
extern "C" void* fn_80414F1C(void* a) { return ((VZ*)a)->v36(); }
