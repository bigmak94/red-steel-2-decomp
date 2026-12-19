// Magma pointer-vector container class (packet D0596, speed mode = default "magma" profile).
// The owner class is polymorphic (vtable lbl_804980E0: slot 0 = class id, slot 3 = deleting dtor, slots 4/5 =
// double dispatch, 7-10 = add/remove/swap/loop over children) and owns a pointer vector at +4.
struct MgmPtrVec { void** data; unsigned long count; unsigned long cap; };     // pointer array (data, count, capacity)

struct MgmPtrOwner {
    virtual unsigned long v0();                              // 0x803A0E5C class id
    virtual void v1();
    virtual void v2();
    virtual void* v3(short del);                             // 0x803A0830 deleting destructor
    virtual void v4(MgmPtrOwner* other);                     // 0x803A09A8: other->v57(this)
    virtual void v5(MgmPtrOwner* other);                     // 0x803A09C8: other->v58(this)
    virtual void v6();
    virtual void v7(void* item, void* unused, long index);   // 0x803A0A6C insert / append
    virtual void v8(void* item);                             // 0x803A0B10 remove by value
    virtual void v9(void* a, void* b);                       // 0x803A0B74 swap two entries
    virtual long v10(void* a, void* b);                      // 0x803A09E4 loop: child->v16 if flag
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(void* a, void* b);
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(MgmPtrOwner* other);
    virtual void v58(MgmPtrOwner* other);
    MgmPtrVec arr;                                           // +4
    unsigned char flag10;                                    // +0x10
};

extern "C" {
void fn_80400E64(void* map, void* key);                      // map erase
void* fn_80400FC8(void* map, void* key);                     // map find
void* fn_803A11A0(MgmPtrVec* a, long n);                     // grow / reserve, returns new storage
void fn_803A0F38(MgmPtrVec* a, long n, void** item);         // append helper
void fn_803A1278(MgmPtrVec* a, void* buf, unsigned char* flag);
void** fn_803A0E7C(MgmPtrVec* a, void** old, long idx, long n, long cap);
void* memmove(void* dst, const void* src, unsigned long n);
void fn_802A5A10(void* p);                                   // operator delete
void fn_803A0C0C(MgmPtrVec* a, void** item, unsigned char* flag);
void** fn_803A0C58(MgmPtrVec* a, void** pos, unsigned char* flag);
void** fn_803A0CCC(MgmPtrVec* a, void** pos, void** item, unsigned char* flag);
void* fn_803A0DE0(MgmPtrVec* self, short del);
}
extern char lbl_804980E0[];                                  // vtable of the owner class
extern char lbl_8053F710[];                                  // registry map of owners
extern void (*lbl_8054DA1C)(void*);                          // Magma delete hook (called through a pointer)
extern unsigned long lbl_80550F38;                           // class id of the owner class

// NONMATCHING: 95% prologue: the target saves r27-r31 with `bl _savegpr_27`, this build emits `stmw` (lmw flag of the magma profile)
// 0x803A0830: deleting destructor of the owner (slot 3)
extern "C" void* fn_803A0830(MgmPtrOwner* self, short del) {
    if (self) {
        *(void**)self = lbl_804980E0;
        unsigned long n = self->arr.count;
        for (unsigned long i = 0; i < n; i++) {
            MgmPtrOwner* c = (MgmPtrOwner*)self->arr.data[i];
            if (c) c->v3(1);
        }
        MgmPtrVec* a = &self->arr;
        if (a) if (a) if (a) if (a) if (a) fn_803A0DE0(a, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F710, self)) fn_80400E64(lbl_8053F710, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803A0930: deleting destructor of the pointer vector (base dtor + delete hook)
extern "C" MgmPtrVec* fn_803A0930(MgmPtrVec* self, short del) {
    if (self) {
        if (self) if (self) if (self) fn_803A0DE0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A09A8 / 0x803A09C8: double-dispatch thunks (tail calls)
extern "C" void fn_803A09A8(MgmPtrOwner* self, MgmPtrOwner* other) { other->v57(self); }
// 0x803A09C4: empty virtual
extern "C" void fn_803A09C4() {}
extern "C" void fn_803A09C8(MgmPtrOwner* self, MgmPtrOwner* other) { other->v58(self); }

// NONMATCHING: 90.6% prologue: target `bl _savegpr_26` (5+ saved registers), this build emits `stmw r26`
// 0x803A09E4: loop over children, call slot 16 on those with the flag set
extern "C" long fn_803A09E4(MgmPtrOwner* self, void* a, void* b) {
    unsigned long n = self->arr.count;
    for (unsigned long i = 0; i < n; i++) {
        MgmPtrOwner* c = (MgmPtrOwner*)self->arr.data[i];
        if (c->flag10) c->v16(a, b);
    }
    return 0;
}

// 0x803A0A6C: insert (append when index < 0 or == count, else insert at index)
struct MgmFlag { unsigned char f; char pad[3]; };
extern "C" void fn_803A0A6C(MgmPtrOwner* h, void* item, void* unused, long index) {
    MgmFlag fl2;
    MgmFlag fl1;
    if (index < 0 || index == (long)h->arr.count) {
        if (h->arr.count < h->arr.cap) {
            unsigned long n = h->arr.count + 1;
            h->arr.count = n;
            void** slot = h->arr.data + (n - 1);
            *slot = item;
        } else {
            fl1.f = 0;
            fn_803A0C0C(&h->arr, &item, &fl1.f);
        }
    } else {
        void** pos = h->arr.data + index;
        fl2.f = 0;
        fn_803A0CCC(&h->arr, pos, &item, &fl2.f);
    }
}

// 0x803A0B10: remove the first entry equal to item
extern "C" void fn_803A0B10(MgmPtrOwner* h, void* item) {
    void** end;
    void** p = h->arr.data;
    end = p + h->arr.count;
    for (; p != end; p++) {
        if (*p == item) {
            unsigned char flag = 0;
            fn_803A0C58(&h->arr, p, &flag);
            break;
        }
    }
}

// NONMATCHING: 94.3% register allocation of the two search loops (count reload order)
// 0x803A0B74: swap the slots of a and b
extern "C" void fn_803A0B74(MgmPtrOwner* h, void* a, void* b) {
    unsigned long cnt = h->arr.count;
    long ia, ib;
    unsigned char n = (unsigned char)cnt;
    unsigned char i;
    for (i = 0; i < n; i++) {
        if (h->arr.data[i] == a) { ia = i; goto found_b; }
    }
    ia = -1;
found_b:
    for (i = 0; i < n; i++) {
        if (h->arr.data[i] == b) { ib = i; goto found_c; }
    }
    ib = -1;
found_c:
    h->arr.data[ia] = b;
    h->arr.data[ib] = a;
}

// 0x803A0C0C: append (grow path)
extern "C" void fn_803A0C0C(MgmPtrVec* a, void** item, unsigned char* flag) {
    fn_803A11A0(a, 1);
    fn_803A0F38(a, 1, item);
}

// 0x803A0C58: erase the entry at pos, returns pos
extern "C" void** fn_803A0C58(MgmPtrVec* a, void** pos, unsigned char* flag) {
    void** end = a->data + a->count;
    memmove(pos, pos + 1, (end - pos - 1) * 4);
    a->count = a->count - 1;
    return pos;
}

// NONMATCHING: 86.7% register allocation: target keeps item in r28 and pos in r29 (this build: item r31, pos r28, so old/cap/idx shift by one); prologue `_savegpr_27` vs `stmw` as 0830. Control flow and calls verified block by block (grow path: fn_803A11A0 x2, fn_803A1278, fn_803A0E7C; fast path: memmove with count+1)
// 0x803A0CCC: insert *item at pos, returns the slot
extern "C" void** fn_803A0CCC(MgmPtrVec* a, void** pos, void** item, unsigned char* flag) {
    if (a->count >= a->cap) {
        fn_803A11A0(a, 1);
    } else {
        void** end = a->data + a->count;
        if (pos <= item && item < end) item++;
        a->count = a->count + 1;
        long n = end - pos;
        memmove(end + 1 - n, pos, n * 4);
        *pos = *item;
        return pos;
    }
    void** old = a->data;
    long oldcap = a->cap;
    long idx = pos - old;
    void* buf = fn_803A11A0(a, 1);
    unsigned char f = 0;
    fn_803A1278(a, buf, &f);
    a->data[idx] = *item;
    return fn_803A0E7C(a, old, idx, 1, oldcap);
}

// 0x803A0DE0: destructor of the pointer vector (frees the storage, deletes self when del > 0)
extern "C" void* fn_803A0DE0(MgmPtrVec* self, short del) {
    if (self) {
        if (self->data) {
            long t = self->count;
            self->count = t - self->count;
            lbl_8054DA1C(self->data);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803A0E5C: class id getter (slot 0)
extern "C" unsigned long fn_803A0E5C() { return lbl_80550F38; }
