// Magma widget TU (packet D0650, 0x803BBDB0-0x803BC62C). Speed mode = default "magma" profile (no extra header).
// Class kits of the widget registrations: flag setters, deleting destructors, QueryInterface-style casts, the
// static initialiser 0x803BC050 (registers four widget class kits and the 4-entry table at lbl_80541298).

typedef int (*PmfTest)(void*);

extern "C" {
int __ptmf_test(void*);                            // MSL pmf null test
void* fn_803C7BBC(void* self, long del);           // base-class deleting destructor
int fn_80400FC8(void*, void*);                     // registry lookup (nonzero if registered)
void fn_80400E64(void*, void*);                    // registry removal
void* fn_804008CC(void* self, long del);           // base-class destructor (widget kit)
void fn_804012AC(void*);                           // registrar base constructor
void fn_80402030(void*);                           // registrar per-level step
void fn_804012E8(void* self, long del);            // registrar base destructor
void fn_802A5A10(void* p);                         // operator delete
void fn_8040085C(void*, long, long, long, void*);  // array/object constructor (5 args)
void fn_803F0E08(void*, void*);                    // per-entry registration
void* __register_global_object(void* obj, void* dtor, void* chain);
void fn_8039C75C(void*);                           // widget dtor (registered)
void fn_8039BF1C(void*);
void fn_8039D274(void*);
void fn_8039CB54(void*);
}

extern unsigned long lbl_80551254;                 // word default
extern unsigned char lbl_8055128C;                 // byte default
extern unsigned long lbl_80551070, lbl_805510E0, lbl_80550FC0, lbl_80550FA8;   // class ids
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook
extern char lbl_80541248[];                        // registrar object (vptr first)
extern char lbl_80541278[0x1c];                    // widget object (vptr first)
extern char lbl_8054126C[], lbl_80541260[];        // __register_global_object chain nodes
extern char lbl_80541298[];                        // 4-entry table, 0x28 bytes per entry
extern char lbl_80541338[];                        // table object
extern void* lbl_8054ED0C;                         // registrar object (vptr only, small-data)
extern void* lbl_8054EB84;                         // registrar object (small-data)
extern void* lbl_8054EB54;                         // registrar object (small-data)
extern char lbl_8054D8F0, lbl_8054ED08;            // small-data addresses
extern signed char lbl_8054EB9C, lbl_8054EB90, lbl_8054EBAE, lbl_8054EBA2;   // init flags
extern char lbl_80499F50[], lbl_80497EA0[], lbl_80498DE8[], lbl_8049A838[],
            lbl_80499EB8[], lbl_80499F24[], lbl_80499F30[], lbl_8042DF28[], lbl_80499EE8[], lbl_80499EDC[],
            lbl_80499F00[], lbl_80499EF4[], lbl_80499F18[], lbl_80499F0C[], lbl_8049CAC8[], lbl_8053F428[],
            lbl_8049752C[], lbl_8053F2D8[], lbl_80497570[], lbl_80497468[], lbl_804977A0[],
            lbl_80497580[],             lbl_8054151C[], lbl_80541528[], lbl_80541534[], lbl_80541540[];

// ---- 0x803BBDB0: byte 0x18 top byte = (arg->v8() ? *(u32*)r : lbl_80551254) low byte
// NONMATCHING: 88% the value/branch layout differs (rlwimi folded into clrlwi/slwi/or)
struct IFlagged { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void* v8(); };
extern "C" void fn_803BBDB0(void* self, void* arg) {
    unsigned long v;
    void* r = ((IFlagged*)arg)->v8();
    if (r == 0) v = lbl_80551254;
    else v = *(unsigned long*)r;
    unsigned long* f = (unsigned long*)((unsigned char*)self + 0x18);
    *f = ((v << 24) & 0xFF000000) | (*f & 0x00FFFFFF);
}

// ---- 0x803BBE0C: bit 0x80 of byte 0x19 = arg->v8() ? *(u8*)r : lbl_8055128C
// NONMATCHING: 84% bit insert folded into clrlwi/slwi/or (no rlwimi)
extern "C" void fn_803BBE0C(void* self, void* arg) {
    unsigned char v;
    void* r = ((IFlagged*)arg)->v8();
    if (r == 0) v = lbl_8055128C;
    else v = *(unsigned char*)r;
    unsigned char* b = (unsigned char*)self + 0x19;
    *b = (*b & 0x7F) | (v << 7);
}

// ---- 0x803BBE68: bit 0x40 of byte 0x19 = arg->v8() ? *(u8*)r : lbl_8055128C
// NONMATCHING: 84% bit insert folded into clrlwi/slwi/or (no rlwimi)
extern "C" void fn_803BBE68(void* self, void* arg) {
    unsigned char v;
    void* r = ((IFlagged*)arg)->v8();
    if (r == 0) v = lbl_8055128C;
    else v = *(unsigned char*)r;
    unsigned char* b = (unsigned char*)self + 0x19;
    *b = (*b & 0xBF) | (v << 6);
}

// ---- 0x803BBEC4: deleting destructor; registry check (fn_80400FC8 / fn_80400E64) before the delete hook
extern "C" void* fn_803BBEC4(void* self, short del) {
    if (self) {
        fn_803C7BBC(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80541278, self)) {
                fn_80400E64(lbl_80541278, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// ---- 0x803BBF58: registrar-kit destructor (4 nested null checks around the base dtor), then delete if del > 0
extern "C" void* fn_803BBF58(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    fn_804012E8(self, 0);
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// ---- 0x803BBFC0 / 0x803BBFCC: address of the registrar object lbl_80541248
extern "C" void* fn_803BBFC0() { return &lbl_80541248; }
extern "C" void* fn_803BBFCC() { return &lbl_80541248; }

// ---- 0x803BBFD8: class id
extern "C" unsigned long fn_803BBFD8() { return lbl_80551070; }

// ---- 0x803BBFE0 / 0x803BC018: QueryInterface by class id (this or 0)
extern "C" void* fn_803BBFE0(void* self, unsigned long id) {
    if (id == lbl_80551070) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803BC018(void* self, unsigned long id) {
    if (id == lbl_80551070) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// ---- 0x803BC4D8: deleting destructor (base dtor fn_804008CC, then the delete hook if del > 0)
extern "C" void* fn_803BC4D8(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// ---- 0x803BC544: word at +4
extern "C" void* fn_803BC544(void* self) { return *(void**)((unsigned char*)self + 4); }

// ---- 0x803BC54C: ((self+8) | (ptmf@0x18 set ? 0x10 : 0) | (ptmf@0xC set ? 0x08 : 0))
// NONMATCHING: 92% register allocation of the two pmf-null tests
extern "C" unsigned long fn_803BC54C(void* self) {
    unsigned long a = (__ptmf_test((unsigned char*)self + 0x18) != 0) ? 0x10 : 0;
    unsigned long b = (__ptmf_test((unsigned char*)self + 0x0C) != 0) ? 0x08 : 0;
    return *(unsigned long*)((unsigned char*)self + 8) | a | b;
}

// ---- 0x803BC5B8: byte at +0x24
extern "C" unsigned char fn_803BC5B8(void* self) { return *((unsigned char*)self + 0x24); }

// ---- 0x803BC5C0 / 0x803BC5F4: pointer-to-member-function calls (pmf at +0xC / +0x18 of the holder)
// NONMATCHING: 99.6% fn_803BC5C0 only (the pmf call's register setup; fn_803BC5F4 exact)
class PmfTarget;
typedef long (PmfTarget::*PmfCall2)(long, long);
struct PmfHolderC { char pad[0xc]; PmfCall2 pmf; };
struct PmfHolder18 { char pad[0x18]; PmfCall2 pmf; };
extern "C" long fn_803BC5C0(PmfTarget* a, PmfHolderC* obj, long b, long c) { return (a->*(obj->pmf))(b, c); }
extern "C" long fn_803BC5F4(PmfHolder18* self, PmfTarget* a, long b, long c) { return (a->*(self->pmf))(b, c); }

// ---- 0x803BC050: static initialiser. Registers the widget kits and fills the 4-entry table.
// NONMATCHING: 89% register allocation of the struct copies and the lis/addi bases
struct Ent28 { void* vptr; unsigned long id; unsigned long n; unsigned long c1[3]; unsigned long c2[3]; unsigned char flag; };
#define COPY3(dst, src) do { unsigned long a_ = ((unsigned long*)(src))[0]; unsigned long b_ = ((unsigned long*)(src))[1];     (dst)[0] = a_; (dst)[1] = b_; (dst)[2] = ((unsigned long*)(src))[2]; } while (0)
extern "C" void fn_803BC050() {
    // registrar object lbl_80541248 (class kit 1)
    *(void**)(lbl_80541248 + 0) = (void*)lbl_80499F50;
    *(void**)(lbl_80541248 + 4) = (void*)&lbl_8054D8F0;
    *(unsigned long*)(lbl_80541248 + 8) = 0;
    *(void**)(lbl_80541248 + 0xC) = (void*)&lbl_8054ED08;
    lbl_80541248[0x10] = 1;
    lbl_80541248[0x11] = 0;
    lbl_80541248[0x12] = 0;
    lbl_80541248[0x13] = 0;
    lbl_80541248[0x14] = 0;
    fn_804012AC(&lbl_8054ED0C);
    lbl_8054ED0C = (void*)lbl_80497EA0; fn_80402030(&lbl_8054ED0C);
    lbl_8054ED0C = (void*)lbl_80498DE8; fn_80402030(&lbl_8054ED0C);
    lbl_8054ED0C = (void*)lbl_8049A838; fn_80402030(&lbl_8054ED0C);
    lbl_8054ED0C = (void*)lbl_80499EB8; fn_80402030(&lbl_8054ED0C);
    __register_global_object(&lbl_8054ED0C, (void*)fn_803BBF58, (void*)lbl_80541260);

    // widget object lbl_80541278 (vptr first, registered with fn_803BC4D8)
    fn_8040085C((void*)lbl_80541278, 0x1C, 1, 0, 0);
    *(void**)lbl_80541278 = (void*)lbl_80499F24;
    __register_global_object((void*)lbl_80541278, (void*)fn_803BC4D8, (void*)lbl_8054126C);

    // 4-entry table lbl_80541298, 0x28 bytes per entry
    Ent28* e = (Ent28*)lbl_80541298;
    e[0].vptr = (void*)lbl_80499F30;
    e[0].id = 0;
    e[0].n = 0;
    COPY3(e[0].c1, lbl_8042DF28);
    COPY3(e[0].c2, lbl_8042DF28);
    e[0].flag = 0;
    e[1].vptr = (void*)lbl_80499F30;
    e[1].id = 6;
    e[1].n = 2;
    COPY3(e[1].c1, lbl_80499EE8);
    COPY3(e[1].c2, lbl_80499EDC);
    e[1].flag = 0;
    e[2].vptr = (void*)lbl_80499F30;
    e[2].id = 7;
    e[2].n = 2;
    COPY3(e[2].c1, lbl_80499F00);
    COPY3(e[2].c2, lbl_80499EF4);
    e[2].flag = 0;
    e[3].vptr = (void*)lbl_80499F30;
    e[3].id = 8;
    e[3].n = 2;
    COPY3(e[3].c1, lbl_80499F18);
    COPY3(e[3].c2, lbl_80499F0C);
    e[3].flag = 0;

    // table object lbl_80541338
    unsigned long* t = (unsigned long*)lbl_80541338;
    t[1] = 0;
    t[2] = 0;
    t[3] = 0;
    t[0] = (unsigned long)lbl_8049CAC8;
    unsigned char* p = (unsigned char*)lbl_80541338 + 0xC;
    unsigned long ctr = 0x3A;
    do {
        *(unsigned long*)(p + 4) = 0;
        p += 8;
        *(unsigned long*)p = 0;
    } while (--ctr != 0);
    lbl_80541338[0x1E0] = 0;
    lbl_80541338[0x1E1] = 0;
    lbl_80541338[0x1E2] = 0;

    for (unsigned long i = 0; i < 4; i++) {
        Ent28* ent = (Ent28*)(lbl_80541298 + i * 0x28);
        if (ent->id != 0) {
            fn_803F0E08(lbl_80541338, ent);
        }
    }

    // kit 2: lbl_8053F428 (fn_8039C75C), flag lbl_8054EB9C
    if (lbl_8054EB9C == 0) {
        fn_8040085C((void*)lbl_8053F428, 0xc, 0, 0x20, (void*)(lbl_80499F50 + 0xa));
        *(void**)lbl_8053F428 = (void*)lbl_8049752C;
        __register_global_object((void*)lbl_8053F428, (void*)fn_8039C75C, (void*)lbl_8054151C);
        lbl_8054EB9C = 1;
    }

    // kit 3: lbl_8053F2D8 (fn_8039BF1C), flag lbl_8054EB90
    if (lbl_8054EB90 == 0) {
        fn_8040085C((void*)lbl_8053F2D8, 0xc, 0, 0x20, (void*)(lbl_80499F50 + 0xa));
        *(void**)lbl_8053F2D8 = (void*)lbl_80497570;
        __register_global_object((void*)lbl_8053F2D8, (void*)fn_8039BF1C, (void*)lbl_80541528);
        lbl_8054EB90 = 1;
    }

    // kit 4: lbl_8054EB84 (fn_8039D274), flag lbl_8054EBAE
    if (lbl_8054EBAE == 0) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = (void*)lbl_80497468; fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = (void*)lbl_804977A0; fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, (void*)lbl_80541534);
        lbl_8054EBAE = 1;
    }

    // kit 5: lbl_8054EB54 (fn_8039CB54), flag lbl_8054EBA2
    if (lbl_8054EBA2 == 0) {
        fn_804012AC(&lbl_8054EB54);
        lbl_8054EB54 = (void*)lbl_80497468; fn_80402030(&lbl_8054EB54);
        lbl_8054EB54 = (void*)lbl_80497580; fn_80402030(&lbl_8054EB54);
        __register_global_object(&lbl_8054EB54, (void*)fn_8039CB54, (void*)lbl_80541540);
        lbl_8054EBA2 = 1;
    }
}
