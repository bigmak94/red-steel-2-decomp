// Magma pointer-sequence helpers and forwarders (packet D0622, speed mode = default "magma" profile, no extra header).
// MgmSeq: {vptr-less pad, data, size, cap} at +4 is a pointer vector; +0x10 holds the last pushed value; +0x14 is a flag byte.

extern char lbl_8054EE20[8];                  // 8-byte small-data object (the string-table argument)
extern unsigned long lbl_8054EE70;            // 4-byte small-data word, used as a default when a pointer is null
extern void* lbl_80550FD8;                    // pointer-sized small-data value passed to fn_8040132C

extern "C" {
void fn_803F3404(void* out, long n, void* s);                  // writes a pointer to *out (string table lookup)
long fn_803A98B8(void* elem, void* key);                       // low bit = found flag
void fn_803ABE98(void* vec, void* value, unsigned char* flag); // vector slow path (grow and insert)
long fn_8040132C(void* a, void* b);                            // boolean test
}

struct MgmSeq {
    char pad0[4];          // 0x00
    void** data;           // 0x04
    unsigned long n;       // 0x08
    unsigned long cap;     // 0x0c
    void* p10;             // 0x10
    unsigned char flag;    // 0x14
};

struct MgmItem {                                  // element of a pointer vector: slot 0 returns a pointer
    virtual void* v0();
};

struct Key;
struct MgmObj;
struct Ret { MgmObj* p; Ret() {} ~Ret() {} };     // non-trivial class: returned through a hidden pointer

struct MgmObj {                                   // refcounted object: count at +4
    virtual void v0(short del);                   // 0x08 scalar deleting destructor
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8();                           // 0x28
    virtual void v9(); virtual void v10(); virtual void v11();
    virtual Ret v12(Key* key);                    // 0x38
    long count;                                   // 0x04
};

struct Key {                                      // 0x10-byte key: handle, two words, flag byte
    MgmObj* p;
    long a;
    long b;
    unsigned char c;
};

struct MgmVirt {                                  // dispatch object: slot 41 is used (0xac = 8 + 4*41)
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40();
    virtual void* v41(void* a);
};

// 0x803AA870: forwarder, calls virtual slot 41 of the second argument with the first one
extern "C" void* fn_803AA870(void* self, MgmVirt* other) { return other->v41(self); }

// 0x803AA88C: empty virtual
extern "C" void fn_803AA88C() {}

// 0x803AA890: forwarder, same as fn_803AA870
extern "C" void* fn_803AA890(void* self, MgmVirt* other) { return other->v41(self); }

// 0x803AA8AC: empty virtual
extern "C" void fn_803AA8AC() {}

// 0x803AA8B0: stores v at index idx; when idx is the last index, keeps v->v0() in the sequence's +0x10
extern "C" void fn_803AA8B0(MgmSeq* self, unsigned long idx, MgmItem* v) {
    self->data[idx] = v;
    if (idx == self->n - 1) self->p10 = v->v0();
}

// 0x803AA90C: pair-layout entry at (fn_803AACC8 - 1), or 0
extern "C" void* fn_803AAD20(MgmSeq* self, unsigned long i);
extern "C" unsigned long fn_803AACC8(MgmSeq* self);
extern "C" void* fn_803AA90C(MgmSeq* self) {
    if (fn_803AACC8(self)) return fn_803AAD20(self, fn_803AACC8(self) - 1);
    return 0;
}

// 0x803AA960: same as fn_803AA90C over the other pair slot
extern "C" void* fn_803AAD58(MgmSeq* self, unsigned long i);
extern "C" unsigned long fn_803AAD38(MgmSeq* self);
extern "C" void* fn_803AA960(MgmSeq* self) {
    if (fn_803AAD38(self)) return fn_803AAD58(self, fn_803AAD38(self) - 1);
    return 0;
}

// 0x803AA9B4: last element (no check)
extern "C" void* fn_803AA9B4(MgmSeq* self) {
    void** d = self->data;
    unsigned long i = self->n - 1;
    return d[i];
}

// 0x803AA9CC: the size
extern "C" unsigned long fn_803AA9CC(MgmSeq* self) { return self->n; }

// 0x803AA9D4: last element or 0 when empty
extern "C" void* fn_803AA9D4(MgmSeq* self) {
    unsigned long n = self->n;
    if (n != 0) {
        unsigned long i = n - 1;
        return self->data[i];
    }
    return 0;
}

// NONMATCHING: 98.2% prologue uses stmw r27 (magma profile lmw flag, the target has bl _savegpr_27) and the stack slots of
// t1/t3/t5 are swapped (the target declares the returned handle first)
// 0x803AA9FC: copies element idx of a sequence to *out; with the flag set it goes through a refcounted lookup
// (the object's v12 returns a handle, its v8 gives the value; release = count-- or the virtual destructor).
#define MGM_ADDREF(p) do { if (p) (p)->count = (p)->count + 1; } while (0)
#define MGM_RELEASE(p) do { if (p) { if ((p)->count <= 1) { if (p) (p)->v0(1); } else (p)->count = (p)->count - 1; } } while (0)
extern "C" void fn_803AA9FC(void** out, MgmSeq* other, unsigned long idx) {
    if (other->flag != 0) {
        bool found = false;
        bool ok = other->data[idx] != 0;
        Key k2;
        if (ok) {
            MgmObj* t1;
            fn_803F3404(&t1, 2, lbl_8054EE20);
            k2.p = t1;
            MGM_ADDREF(k2.p);
            MGM_RELEASE(t1);
            k2.a = 2;
            k2.b = -1;
            k2.c = 0;
            found = true;
            ok = (fn_803A98B8(other->data[idx], &k2) & 1) != 0;
        }
        if (found && (void*)&k2 != 0) MGM_RELEASE(k2.p);
        if (ok) {
            Key k4;
            MgmObj* t3;
            fn_803F3404(&t3, 2, lbl_8054EE20);
            k4.p = t3;
            MGM_ADDREF(k4.p);
            MGM_RELEASE(t3);
            k4.a = 2;
            k4.b = -1;
            k4.c = 0;
            Ret t5 = ((MgmObj*)other->data[idx])->v12(&k4);
            void* q = t5.p->v8();
            if (!q) q = &lbl_8054EE70;
            *out = *(void**)q;
            MGM_RELEASE(t5.p);
            if ((void*)&k4 != 0) MGM_RELEASE(k4.p);
        } else {
            *out = 0;
        }
    } else {
        *out = other->data[idx];
    }
}

// 0x803AACC8: count of the pair layout (n/2, minus one when fn_8040132C(p10, global) is true), 0 when n <= 1
extern "C" unsigned long fn_803AACC8(MgmSeq* self) {
    if (self->n > 1) {
        unsigned long h = self->n >> 1;
        if (fn_8040132C(self->p10, lbl_80550FD8)) h = h - 1;
        return h;
    }
    return 0;
}

// 0x803AAD20: data[2*i + 1]
extern "C" void* fn_803AAD20(MgmSeq* self, unsigned long i) {
    unsigned long k = i * 2 + 1;
    return self->data[k];
}

// 0x803AAD38: (n - 1) / 2 when n > 2, else 0
extern "C" unsigned long fn_803AAD38(MgmSeq* self) {
    unsigned long n = self->n;
    return n > 2 ? (n - 1) >> 1 : 0;
}

// 0x803AAD58: data[2*i + 2]
extern "C" void* fn_803AAD58(MgmSeq* self, unsigned long i) {
    unsigned long k = i * 2 + 2;
    return self->data[k];
}

// NONMATCHING: 91.6% register allocation of the fast path (target keeps the data pointer in r4 and reloads the value from the stack)
// 0x803AAD70: push_back of the pointer *src (slow path grows the vector at +4)
extern "C" void fn_803AAD70(MgmSeq* self, void** src) {
    void* tmp = *src;
    if (self->n < self->cap) {
        unsigned long m = self->n + 1;
        self->n = m;
        void** d = self->data;
        unsigned long i = m - 1;
        d[i] = tmp;
    } else {
        unsigned char b = 0;
        fn_803ABE98(&self->data, &tmp, &b);
    }
}
