// Magma font/object factories (packet D0707, speed mode = default "magma" profile).
// Pattern: a static instance with a "created" flag at +8. If the flag is set, the instance's getter is called;
// otherwise a new block is allocated through Magma's allocator hook (size, 0) and its init function runs on it.

extern "C" {
void* fn_80400B98(void* obj);                      // getter of a flagged static instance (r3 = obj)
void fn_803B3C84(void* p);
void fn_803B7288(void* p);
void fn_803BC62C(void* p);
void fn_803C9040(void* p);
void fn_803CB6E8(void* p);
void fn_803CC6F4(void* p);
void fn_803CE3DC(void* p);
void fn_803D0F90(void* p);
void fn_803E0464(void* p);
void fn_803E0D1C(void* p);
void fn_803E2984(void* p, long n);
void* fn_803EA1BC(void* self);
void fn_803AC52C(void* p, void* arg);
void fn_803F04C4(void* p);
void fn_803EC0E4(void* p);
void fn_803F7838(void* p);
void fn_803F84FC(void* p);
void fn_803F8764(void* p, long flag);
void fn_803F8AAC(void* p, long flag);
void fn_803F99B4(void* p);
void fn_803F9DD8(void* p, void* a, void* b);
void fn_804003C4(void* p);
void fn_804023B0(void* p, long a, long b, long c, long d);
void fn_8040593C(void* p);
}

extern void* (*lbl_8054DA18)(unsigned long size, long flags);   // Magma allocator hook (size, 0)

extern char lbl_80540A98[], lbl_80540F38[], lbl_80541580[], lbl_80542588[], lbl_80542950[], lbl_80542E90[];
extern char lbl_80543A18[], lbl_80542BF0[], lbl_805433A8[], lbl_805446B0[], lbl_805491E8[], lbl_8053FE20[];
extern char lbl_8049ACE8[], lbl_80499104[], lbl_8049C5E8[], lbl_8049C5F4[], lbl_8049E5B8[];
extern unsigned long lbl_805510E8, lbl_80551100, lbl_80551108, lbl_80551110, lbl_80551158;

// Virtual slots used here: byte offset = 8 + 4 * index (two header words), so 0x48 = v16, 0x50 = v18 ... 0x60 = v22.
struct VtSlots {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(void* a);
    virtual long v17();
    virtual long v18(); virtual long v19(); virtual long v20(); virtual long v21(); virtual long v22();
};

// ---- 0x803EB83C: flagged instance -> getter, else allocate 0x74 and init
extern "C" void fn_803EB83C() {
    void* obj = lbl_80540A98;
    void* p;
    if (*((unsigned char*)obj + 8)) p = fn_80400B98(obj);
    else p = lbl_8054DA18(0x74, 0);
    if (p) fn_803B3C84(p);
}

// ---- 0x803EB894: flagged instance, else allocate 0x70
extern "C" void fn_803EB894() {
    void* obj = lbl_80540F38;
    void* p;
    if (*((unsigned char*)obj + 8)) p = fn_80400B98(obj);
    else p = lbl_8054DA18(0x70, 0);
    if (p) fn_803B7288(p);
}

// ---- 0x803EB8EC: flagged instance, else allocate 0x134
extern "C" void fn_803EB8EC() {
    void* obj = lbl_80541580;
    void* p;
    if (*((unsigned char*)obj + 8)) p = fn_80400B98(obj);
    else p = lbl_8054DA18(0x134, 0);
    if (p) fn_803BC62C(p);
}

#pragma use_lmw_stmw off
// ---- 0x803EB944: work-list dispatch over five class ids; unknown ids are handed to fn_803E2984
// NONMATCHING: 93% register allocation of the cached class ids (a in r31 instead of r26, the others shifted) and the
// count reload (r3 instead of addi r0,r3,1: the original keeps a live zero in r3); prologue matches with the pragma below
struct FontWork {
    unsigned long a8;                 // 0x08 (passed to fn_803E2984)
    unsigned long aC;                 // 0x0C
    unsigned long items[15];          // 0x10..0x4B
    long count;                       // 0x4C
    long f50;                         // 0x50 = 1
    long f54;                         // 0x54 = -1
};
extern "C" long fn_803EB944(void* self, unsigned long arg) {
    FontWork w;
    unsigned long e, d, c, b;
    unsigned long* arr;
    unsigned long a;
    long n = 0;
    long k;
    a = lbl_805510E8;
    w.a8 = a;
    w.aC = arg;
    w.f50 = 1;
    w.f54 = -1;
    w.items[n] = arg;
    w.count = n + 1;
    arr = w.items;
    b = lbl_80551100;
    c = lbl_80551110;
    d = lbl_80551158;
    e = lbl_80551108;
    while ((k = w.count) != 0) {
        unsigned long id = arr[k - 1];
        if (id == a) return ((VtSlots*)self)->v18();
        if (id == b) return ((VtSlots*)self)->v19();
        if (id == c) return ((VtSlots*)self)->v20();
        if (id == d) return ((VtSlots*)self)->v21();
        if (id == e) return ((VtSlots*)self)->v22();
        fn_803E2984(&w.a8, 1);
    }
    return 0;
}

#pragma use_lmw_stmw on
// ---- 0x803EBA80: flagged instance, else allocate 0x54
extern "C" void fn_803EBA80() {
    void* obj = lbl_80542588;
    void* p;
    if (*((unsigned char*)obj + 8)) p = fn_80400B98(obj);
    else p = lbl_8054DA18(0x54, 0);
    if (p) fn_803C9040(p);
}

// ---- 0x803EBAD8: flagged instance, else allocate 0x60
extern "C" void fn_803EBAD8() {
    void* obj = lbl_80542950;
    void* p;
    if (*((unsigned char*)obj + 8)) p = fn_80400B98(obj);
    else p = lbl_8054DA18(0x60, 0);
    if (p) fn_803CB6E8(p);
}

// ---- 0x803EBB30: flagged instance, else allocate 0x5c; sets two vtable words and clears two shorts
extern "C" void* fn_803EBB30() {
    void* obj = lbl_80542E90;
    void* p;
    if (*((unsigned char*)obj + 8)) p = fn_80400B98(obj);
    else p = lbl_8054DA18(0x5c, 0);
    if (p) {
        fn_803C9040(p);
        *(void**)p = lbl_8049ACE8;
        *(void**)((char*)p + 0x54) = lbl_80499104;
        *(void**)((char*)p + 0x54) = lbl_8049C5E8;
        *(short*)((char*)p + 0x58) = 0;
        *(short*)((char*)p + 0x5a) = 0;
    }
    return p;
}

// ---- 0x803EBBD0: flagged instance, else allocate 0x254
extern "C" void fn_803EBBD0() {
    void* obj = lbl_80543A18;
    void* p;
    if (*((unsigned char*)obj + 8)) p = fn_80400B98(obj);
    else p = lbl_8054DA18(0x254, 0);
    if (p) fn_803D0F90(p);
}

// ---- 0x803EBC28: flagged instance, else allocate 0x60
extern "C" void fn_803EBC28() {
    void* obj = lbl_80542BF0;
    void* p;
    if (*((unsigned char*)obj + 8)) p = fn_80400B98(obj);
    else p = lbl_8054DA18(0x60, 0);
    if (p) fn_803CC6F4(p);
}

// ---- 0x803EBC80: flagged instance, else allocate 0x24
extern "C" void fn_803EBC80() {
    void* obj = lbl_805433A8;
    void* p;
    if (*((unsigned char*)obj + 8)) p = fn_80400B98(obj);
    else p = lbl_8054DA18(0x24, 0);
    if (p) fn_803CE3DC(p);
}

// ---- 0x803EBCD8: virtual call on self (slot 0x48) with the result of fn_803EA1BC(self)
extern "C" void fn_803EBCD8(void* self) {
    void* a = fn_803EA1BC(self);
    ((VtSlots*)self)->v16(a);
}

// ---- 0x803EBD1C: flagged instance, else allocate 0x20; arg is the second parameter (r4)
extern "C" void fn_803EBD1C(void* self, void* arg) {
    void* obj = lbl_8053FE20;
    void* p;
    if (*((unsigned char*)obj + 8)) p = fn_80400B98(obj);
    else p = lbl_8054DA18(0x20, 0);
    if (p) fn_803AC52C(p, arg);
}

// ---- 0x803EBD84: allocate 0x134 and init with the two arguments
extern "C" void fn_803EBD84(void* self, void* a, void* b) {
    void* p = lbl_8054DA18(0x134, 0);
    if (p) fn_803F9DD8(p, a, b);
}

// ---- 0x803EBDE0: allocate 0x10, init with flag 1
extern "C" void fn_803EBDE0() {
    void* p = lbl_8054DA18(0x10, 0);
    if (p) fn_803F8764(p, 1);
}

// ---- 0x803EBE20: allocate 0x10, init (other routine) with flag 1
extern "C" void fn_803EBE20() {
    void* p = lbl_8054DA18(0x10, 0);
    if (p) fn_803F8AAC(p, 1);
}

// ---- 0x803EBE60: allocate 0x10, init with flag 1, then set the vtable
// NONMATCHING: 99.8% the cmpwi uses r3 instead of a copy in r31 (register allocation of the result)
extern "C" void* fn_803EBE60() {
    void* p = lbl_8054DA18(0x10, 0);
    if (p) {
        fn_803F8764(p, 1);
        *(void**)p = lbl_8049C5F4;
        *(void**)((char*)p + 4) = (char*)lbl_8049C5F4 + 0x44;
    }
    return p;
}

// ---- 0x803EBEC4: allocate 8, init
extern "C" void fn_803EBEC4() {
    void* p = lbl_8054DA18(0x8, 0);
    if (p) fn_804003C4(p);
}

// ---- 0x803EBF00: allocate 8, init
extern "C" void fn_803EBF00() {
    void* p = lbl_8054DA18(0x8, 0);
    if (p) fn_803F99B4(p);
}

// ---- 0x803EBF3C: allocate 0x18, init
extern "C" void fn_803EBF3C() {
    void* p = lbl_8054DA18(0x18, 0);
    if (p) fn_803E0D1C(p);
}

// ---- 0x803EBF78: flagged instance, else allocate 0x1c
extern "C" void fn_803EBF78() {
    void* obj = lbl_805446B0;
    void* p;
    if (*((unsigned char*)obj + 8)) p = fn_80400B98(obj);
    else p = lbl_8054DA18(0x1c, 0);
    if (p) fn_803E0464(p);
}

// ---- 0x803EBFD0: allocate 0x18, init
extern "C" void fn_803EBFD0() {
    void* p = lbl_8054DA18(0x18, 0);
    if (p) fn_803F84FC(p);
}

// ---- 0x803EC00C: flagged instance, else allocate 0x24
extern "C" void fn_803EC00C() {
    void* obj = lbl_805491E8;
    void* p;
    if (*((unsigned char*)obj + 8)) p = fn_80400B98(obj);
    else p = lbl_8054DA18(0x24, 0);
    if (p) fn_803F7838(p);
}

// ---- 0x803EC064: allocate 0x20c, construct the sub-objects, set the vtable, return the block
// NONMATCHING: 99.8% the cmpwi uses r3 instead of a copy in r31 (register allocation of the result)
extern "C" void* fn_803EC064() {
    void* p = lbl_8054DA18(0x20c, 0);
    if (p) {
        fn_8040593C(p);
        *(void**)p = lbl_8049E5B8;
        fn_803EC0E4((char*)p + 0x10);
        fn_803F04C4((char*)p + 0x1c);
        fn_804023B0((char*)p + 0x200, 0, 0, 0, 0);
    }
    return p;
}
