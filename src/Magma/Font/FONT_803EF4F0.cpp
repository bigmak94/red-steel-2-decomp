// Magma "MGM:Font" class kit, tree walk and static initialiser (packet D0712, 0x803EF4F0-0x803EFF80).
// Speed mode = default "magma" profile (no extra header).

// use_lmw_stmw off: the speed functions of this file save their registers with separate stw / _savegpr_N (not stmw).
#pragma use_lmw_stmw off
struct FTNode { FTNode* kid[2]; };                 // kid[0] at +0, kid[1] at +4
struct FTObj { void* vptr; FTNode* tree; };         // root of the tree at +4
struct ClassDesc {                                   // static class descriptor (0x15 bytes)
    const char* name; void* idptr; void* p8; void* pC;
    unsigned char b10, b11, b12, b13, b14;
};

extern char lbl_8049C948[], lbl_80497EA0[], lbl_80498DE8[], lbl_8049B1A8[], lbl_8049C790[], lbl_8049C8A0[], lbl_8049C930[];
extern char lbl_8054D9B0, lbl_8054EE10;
extern char lbl_80547608[];                         // __register_global_object chain node (large)
extern unsigned long lbl_805511F8, lbl_805511F0, lbl_805511E8, lbl_80551150, lbl_80550FC0, lbl_80550FA8;
extern void (*lbl_8054DA1C)(void*);                 // Magma delete hook (called through a pointer)
extern ClassDesc lbl_805475F0;                      // static class descriptor of the font class
extern void* lbl_8054EE14;                          // registrar object (vptr only), static

extern "C" {
void fn_804012AC(void*);                            // registrar base constructor
void fn_80402030(void*);                            // per-level registration step
void fn_804012E8(void* self, long del);             // registrar base destructor
void fn_802A5A10(void* p);                          // operator delete
void* fn_803ED93C(void* p, long del);   // (the definition takes short: long keeps the thunk free of extsh)
void* __register_global_object(void* obj, void* dtor, void* chain);
void fn_803EFDD0(void* c);                          // container release (empty)
void fn_803EFDCC(void* c);                          // container release (empty)
void* fn_803EFDF0(void* c);                         // item release step (returns its argument)
void fn_803EFDEC(void* c, void* payload);           // item release step (empty)
void* fn_803EFDE4(void* c);                         // returns c + 4
void fn_803EFDD4(void* c, void* item, long flag);   // deletes the item through the Magma hook
void fn_803EF604(void* c, FTNode* n);               // recursive tree walk / release
void* fn_803EFEF0(void* self, short del);           // registrar object destructor
}

// 0x803EF554: class id of the font class
extern "C" unsigned long fn_803EF554() { return lbl_805511F8; }

// 0x803EF55C / 0x803EF5AC: QueryInterface by class id (this or 0), same chain of six ids
extern "C" void* fn_803EF55C(void* self, unsigned long id) {
    if (id == lbl_805511F8) return self;
    if (id == lbl_805511F0) return self;
    if (id == lbl_805511E8) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}
extern "C" void* fn_803EF5AC(void* self, unsigned long id) {
    if (id == lbl_805511F8) return self;
    if (id == lbl_805511F0) return self;
    if (id == lbl_805511E8) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803EF5FC: always true
extern "C" long fn_803EF5FC() { return 1; }

// 0x803EF4F0: scalar deleting destructor of the font object (tree at +4, then the object itself)
extern "C" void* fn_803EF4F0(void* self, short del) {
    if (self) {
        FTObj* o = (FTObj*)self;
        if (o->tree) fn_803EF604(self, o->tree);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803EF604: recursive walk over the font tree (deletes the node `n` and everything below it). Four container levels
// (kid[0] / kid[1] at each level) end in items; an item's children are walked again with this function, then the item
// is released through the hook. The third container level runs the (empty) destructor calls DD0, DCC(c+4) before the
// hook, the other levels and the node `n` itself only the hook. The recursion is written out level by level because the
// original unrolls it (the compiler inlined the recursive call into itself).
#define FT_RELEASE(c, q) { fn_803EFDD0(c); fn_803EFDCC((char*)(c) + 4); lbl_8054DA1C((void*)(q)); }
#define FT_ITEM(c, x) { FTNode* it_ = (x); \
    if (it_->kid[0]) fn_803EF604(c, it_->kid[0]); \
    if (it_->kid[1]) fn_803EF604(c, it_->kid[1]); \
    fn_803EFDEC(fn_803EFDF0(c), (char*)it_ + 0xc); \
    fn_803EFDD4(fn_803EFDE4(c), it_, 1); }
#define FT_CONT3(c, x) { FTNode* q3 = (x); \
    if (q3->kid[0]) FT_ITEM(c, q3->kid[0]) \
    if (q3->kid[1]) FT_ITEM(c, q3->kid[1]) \
    FT_RELEASE(c, q3) }
#define FT_CONT2(c, x) { FTNode* q2 = (x); \
    if (q2->kid[0]) FT_CONT3(c, q2->kid[0]) \
    if (q2->kid[1]) FT_CONT3(c, q2->kid[1]) \
    lbl_8054DA1C((void*)q2); }
#define FT_CONT1(c, x) { FTNode* q1 = (x); \
    if (q1->kid[0]) FT_CONT2(c, q1->kid[0]) \
    if (q1->kid[1]) FT_CONT2(c, q1->kid[1]) \
    lbl_8054DA1C((void*)q1); }
extern "C" void fn_803EF604(void* c, FTNode* n) {
    if (n->kid[0]) FT_CONT1(c, n->kid[0])
    if (n->kid[1]) FT_CONT1(c, n->kid[1])
    lbl_8054DA1C((void*)n);
}

// Release helpers of the walk (empty in the original; defined after their callers, as in the address order)
extern "C" void fn_803EFDD0(void* c) {}
extern "C" void fn_803EFDCC(void* c) {}
extern "C" void fn_803EFDD4(void* c, void* item, long flag) { lbl_8054DA1C(item); }
extern "C" void* fn_803EFDE4(void* c) { return (char*)c + 4; }
extern "C" void fn_803EFDEC(void* c, void* payload) {}
extern "C" void* fn_803EFDF0(void* c) { return c; }

// 0x803EFDF4: static initialiser of the font TU (class descriptor + six-level registrar object)
extern "C" void fn_803EFDF4() {
    ClassDesc* d = &lbl_805475F0;
    d->name = lbl_8049C948 + 0x8c;
    d->idptr = &lbl_8054D9B0;
    d->p8 = 0;
    d->pC = &lbl_8054EE10;
    d->b10 = 1; d->b11 = 0; d->b12 = 0; d->b13 = 0; d->b14 = 0;
    fn_804012AC(&lbl_8054EE14);
    lbl_8054EE14 = lbl_80497EA0; fn_80402030(&lbl_8054EE14);
    lbl_8054EE14 = lbl_80498DE8; fn_80402030(&lbl_8054EE14);
    lbl_8054EE14 = lbl_8049B1A8; fn_80402030(&lbl_8054EE14);
    lbl_8054EE14 = lbl_8049C790; fn_80402030(&lbl_8054EE14);
    lbl_8054EE14 = lbl_8049C8A0; fn_80402030(&lbl_8054EE14);
    lbl_8054EE14 = lbl_8049C930; fn_80402030(&lbl_8054EE14);
    __register_global_object(&lbl_8054EE14, (void*)fn_803EFEF0, &lbl_80547608);
}

// 0x803EFEF0: destructor of the registrar object (six inlined levels collapse to null checks + base dtor)
extern "C" void* fn_803EFEF0(void* self, short del) {
    if (self) {
        if (self) {
            if (self) {
                if (self) {
                    if (self) {
                        if (self) {
                            fn_804012E8(self, 0);
                        }
                    }
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803EFF60 / 0x803EFF6C: address of the static class descriptor
extern "C" void* fn_803EFF60() { return &lbl_805475F0; }
extern "C" void* fn_803EFF6C() { return &lbl_805475F0; }

// 0x803EFF78: this-adjustor thunk (-0xc) into 0x803ED93C
extern "C" void* fn_803EFF78(void* self, long del) { return fn_803ED93C((char*)self - 0xc, del); }
