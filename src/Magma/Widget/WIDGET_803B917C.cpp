// Magma widget packet D0646 (0x803B917C-0x803BA7B4), speed mode (default "magma" profile, no extra header).
// Small class-kit members, std::map (red-black tree) insert/erase/copy/swap helpers, and the TU static initialiser.
// Functions are in address order, except where a callee must be defined before / after its caller (see the comments).
// The original saves 5+ callee-saved registers with _savegpr_N (not stmw): the file uses the separate-stw/_savegpr form.
// Tree node layout: {left, right, parent | red bit 0, value at +0xc}; the header is {count, root, [flag], leftmost}, and
// "end" is the address of the root slot (header + 4), so root->parent points back at it.
#pragma use_lmw_stmw off
// -O4,p implies -func_align 16 in this compiler, so loops get alignment nops that the original (func_align 4) does not have;
// function_align 4 reproduces the original loop layout (without it every loop gets a nop and several functions drop 2-5%).
#pragma function_align 4

struct ClassDesc { const char* name; void* idptr; void* p8; void* pC; unsigned char b10, b11, b12, b13, b14; };
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long);
extern unsigned long lbl_80544948[12];
extern char lbl_80499BC8[];
// MSL error reporting: an inline function (fprintf(stderr, msg); abort()): the message is loaded before the stream.
// stderr = &__files[2] (FILE is 0x50 bytes).
struct MslFile { unsigned char m[0x50]; };
extern "C" MslFile __files[];
extern "C" {
int fprintf(MslFile* stream, const char* fmt, ...);
void abort(void);
}
inline void __msl_error(const char* msg) { fprintf(&__files[2], msg); abort(); }

// 0x803B9180 / 0x803B9C24: red-black tree node insert (same logic as the tree insert of WIDGET_803A7E58.cpp);
// the two copies differ only in the header layout (leftmost at +8 / +0xc). The new node is held by a guard object that
// frees it if the construction does not finish (MSL NodeHolder); the placement-new null checks of the value and of the
// parent link (`addi r3,node,0xc; cmpwi r3,0`) are written with a pointer to the member.
struct MgmTreeNode { MgmTreeNode* left; MgmTreeNode* right; unsigned long parent; unsigned long v0; unsigned long v1; };
struct MgmTree { unsigned long count; MgmTreeNode* root; MgmTreeNode* leftmost; };
struct MgmTree2 { unsigned long count; MgmTreeNode* root; unsigned char flag8; MgmTreeNode* leftmost; };
struct MgmPair { unsigned long a, b; };
extern "C" {
void fn_803B9374(MgmTree2* self, MgmTreeNode* x);
void fn_803A8994(MgmTreeNode* x, MgmTreeNode* root);
MgmTreeNode* fn_803A845C(MgmTreeNode* z, MgmTreeNode* root);
void fn_803B9F0C(MgmTreeNode** it);
void fn_803B9D4C(MgmTree2* t);
void fn_803B9F60(MgmTree2* dst, MgmTree2* src);
void fn_803BA0E0(MgmTree2* t, MgmTreeNode* parent, MgmTreeNode* src, bool which);
void fn_803BA288(MgmTree2* a, MgmTree2* b);
void fn_803B80BC(MgmTree2* t, long del);
void fn_804008CC(void* self, long del);
long __ptmf_test(void* p);
void* fn_803BA660(void* self, short del);
}
struct MgmNodeGuard {
    void* ref;
    MgmTreeNode* p;
    MgmNodeGuard(void* r, MgmTreeNode* q) : ref(r), p(q) {}
    ~MgmNodeGuard() { if (p) lbl_8054DA1C(p); }
    MgmTreeNode* release() { MgmTreeNode* r = p; p = 0; return r; }
};
static inline MgmTreeNode* mgm_parent(MgmTreeNode* n) { return (MgmTreeNode*)(n->parent & ~1ul); }

// 0x803B917C: empty
extern "C" void fn_803B917C() {}

// 0x803B9180: tree insert (left / lm = insert as left child / new leftmost node)
extern "C" MgmTreeNode* fn_803B9180(MgmTree* t, MgmTreeNode* parent, bool left, bool lm, MgmPair* value) {
    if (t->count == 0xFFFFFFFF) {
        __msl_error("tree::insert length error");
    }
    MgmNodeGuard guard(&t->root, (MgmTreeNode*)lbl_8054DA18(0x14, lbl_80544948[0]));
    unsigned long* slot = &guard.p->v0;
    if (slot) {
        slot[0] = value->a;
        slot[1] = value->b;
    }
    MgmTreeNode* node = guard.release();
    node->right = 0;
    node->left = 0;
    unsigned long* pp = &node->parent;
    if (pp) *pp = (unsigned long)parent;
    if (left) parent->left = node;
    else parent->right = node;
    t->count = t->count + 1;
    fn_803A8994(node, t->root);
    if (lm) t->leftmost = node;
    return node;
}

// 0x803B92A8: erase the node *it from the tree (header {count, root, leftmost at +8}); *out receives the fixup result
extern "C" void fn_803B92A8(MgmTreeNode** out, MgmTree* t, MgmTreeNode** it) {
    MgmTreeNode* z = *it;
    if (z == t->leftmost) {
        if (z->right != 0) {
            MgmTreeNode* p = z->right;
            while (p->left != 0) p = p->left;
            *it = p;
        } else {
            while (*it != mgm_parent(*it)->left) *it = mgm_parent(*it);
            *it = mgm_parent(*it);
        }
        t->leftmost = *it;
    }
    *out = fn_803A845C(z, t->root);
    lbl_8054DA1C(z);
    t->count = t->count - 1;
}

// ---- 0x803B9374: erase the subtree of x. The compiler inlines the recursion four levels deep (r29, r28, r27, r26) and the
// inline-depth budget runs out one level further down the helper chain at each deeper level: the node destroy of the deepest
// level is the raw chain of helper calls (9C20 / 9C1C / 9C14 / 9C04), one level up the helpers are inlined down to the calls
// 9C00 / 8904 / 9BFC, then 8904 is inlined down to the call of 933F8, then to nothing. That is why the helpers and the two
// weak inline functions below (the pair destructor 803B8904 and the string-like deleting destructor 803933F8, whose real
// copies live in other TUs) must be defined BEFORE the erase function (verified: 100%).
// (the copy of 803933F8 that the linker kept comes from a size-mode TU: compile this weak copy like it, so it checks exact)
#pragma push
#pragma optimize_for_size on
#pragma scheduling on
#pragma peephole on
extern "C" inline void* fn_803933F8(void* self, long del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
#pragma pop
struct MgmPair2 { unsigned long first; unsigned long second; };
extern "C" void* fn_802A5A10(void*);
extern "C" inline MgmPair2* fn_803B8904(MgmPair2* t, short del) {
    MgmPair2* u = t;
    if (u) {
        fn_803933F8(&u->second, -1);
        if (del > 0) fn_802A5A10(u);
    }
    return u;
}
// 0x803B9BFC / 0x803B9C00: empty hooks (0x803B9C00 passes its argument through)
extern "C" void fn_803B9BFC(void*) {}
extern "C" void* fn_803B9C00(void* s) { return s; }
// 0x803B9C04: node deallocate (allocator at +4, node, count): empty hook, then the delete hook
extern "C" void fn_803B9C04(void* a, void* p, long) { fn_803B9BFC(a); lbl_8054DA1C(p); }
// 0x803B9C14: address of the member at offset 4 (the node allocator)
extern "C" void* fn_803B9C14(void* self) { return (char*)self + 0x4; }
// 0x803B9C1C: destroy the value of a node (the pair destructor with del = -1)
extern "C" void fn_803B9C1C(void*, MgmPair2* p) { fn_803B8904(p, -1); }
// 0x803B9C20: the value allocator (self at offset 0)
extern "C" void* fn_803B9C20(void* self) { return fn_803B9C00(self); }

extern "C" void fn_803B9374(MgmTree2* self, MgmTreeNode* x) {
    if (x->left) fn_803B9374(self, x->left);
    if (x->right) fn_803B9374(self, x->right);
    fn_803B9C1C(fn_803B9C20(self), (MgmPair2*)&x->v0);
    fn_803B9C04(fn_803B9C14(self), x, 1);
}

// 0x803B9C24: the same insert for the header whose leftmost pointer is at +0xc
extern "C" MgmTreeNode* fn_803B9C24(MgmTree2* t, MgmTreeNode* parent, bool left, bool lm, MgmPair* value) {
    if (t->count == 0xFFFFFFFF) {
        __msl_error("tree::insert length error");
    }
    MgmNodeGuard guard(&t->root, (MgmTreeNode*)lbl_8054DA18(0x14, lbl_80544948[0]));
    unsigned long* slot = &guard.p->v0;
    if (slot) {
        slot[0] = value->a;
        slot[1] = value->b;
    }
    MgmTreeNode* node = guard.release();
    node->right = 0;
    node->left = 0;
    unsigned long* pp = &node->parent;
    if (pp) *pp = (unsigned long)parent;
    if (left) parent->left = node;
    else parent->right = node;
    t->count = t->count + 1;
    fn_803A8994(node, t->root);
    if (lm) t->leftmost = node;
    return node;
}

// 0x803B9D98: assignment (clear, then copy the nodes of the source tree); defined before the clear it calls (fn_803B9D4C
// is defined after it so that it is not inlined)
extern "C" MgmTree2* fn_803B9D98(MgmTree2* self, MgmTree2* other) {
    if (self != other) {
        fn_803B9D4C(self);
        fn_803B9F60(self, other);
    }
    return self;
}

// 0x803B9D4C: tree clear: only a non-empty tree is erased and its header reset (leftmost points back at the header)
extern "C" void fn_803B9D4C(MgmTree2* t) {
    if (t->root != 0) {
        fn_803B9374(t, t->root);
        t->count = 0;
        t->root = 0;
        t->leftmost = (MgmTreeNode*)&t->root;
    }
}

// NONMATCHING: 99.4% register choice: the original keeps the tree in r30 and the node copy z in r29 (we swap them)
// 0x803B9DE8: erase the node of the iterator (tree header {count, root, leftmost}); arg1 != 0 steps the iterator
// forward first (successor), otherwise backward (fn_803B9F0C); then the inlined erase(z): the leftmost pointer moves to
// the successor of z when z was the leftmost node, the node is unlinked (fn_803A845C), deleted and counted off
struct MgmIter { MgmTree* tree; MgmTreeNode* node; };
extern "C" void fn_803B9F0C(MgmTreeNode** it);
extern "C" MgmTreeNode* fn_803A845C(MgmTreeNode* z, MgmTreeNode* root);
extern "C" void fn_803B9DE8(MgmIter* it, long inc) {
    MgmTreeNode* node = it->node;
    if (inc != 0) {
        if (node->right != 0) {
            MgmTreeNode* r = node->right;
            while (r->left != 0) r = r->left;
            it->node = r;
        } else {
            while (it->node != mgm_parent(it->node)->left) it->node = mgm_parent(it->node);
            it->node = mgm_parent(it->node);
        }
    } else {
        fn_803B9F0C(&it->node);
    }
    MgmTree* t = it->tree;
    MgmTreeNode* z = node;
    if (node == t->leftmost) {
        MgmTreeNode** pn = &node;   // the successor step of the inlined iterator increment works on the variable by reference
        MgmTreeNode* succ = node->right;
        if (succ != 0) {
            while (succ->left != 0) succ = succ->left;
            *pn = succ;
        } else {
            while (*pn != mgm_parent(*pn)->left) *pn = mgm_parent(*pn);
            *pn = mgm_parent(*pn);
        }
        t->leftmost = *pn;
    }
    fn_803A845C(z, t->root);
    lbl_8054DA1C(z);
    t->count = t->count - 1;
}

// 0x803B9F0C: tree iterator decrement (*it is a node pointer; predecessor via the left subtree or the parents)
extern "C" void fn_803B9F0C(MgmTreeNode** it) {
    MgmTreeNode* x = *it;
    if (x->left != 0) {
        x = x->left;
        while (x->right != 0) x = x->right;
        *it = x;
        return;
    }
    while (*it == mgm_parent(*it)->left) *it = mgm_parent(*it);
    *it = mgm_parent(*it);
}

// 0x803B9F60: copy the tree `src` into `dst`: a temporary tree receives the root copy and the two sides, then it is
// swapped with dst and destroyed (the old contents of dst). The colour test is an `int` compared with > 0: that keeps
// the (x & 1) != 0 normalisation (neg/or/srwi) of the original; the original tests it with beq, ours with ble.
// NONMATCHING: 99.9% one branch opcode (ble instead of beq on the 0/1 colour value); logic verified
extern "C" void fn_803B9F60(MgmTree2* dst, MgmTree2* src) {
    if (src->root != 0) {
        MgmNodeGuard guard(&dst->root, (MgmTreeNode*)lbl_8054DA18(0x14, lbl_80544948[0]));
        MgmPair* v = (MgmPair*)&src->root->v0;
        unsigned long* slot = &guard.p->v0;
        if (slot) {
            slot[0] = v->a;
            slot[1] = v->b;
        }
        MgmTree2 t;
        t.count = 0;
        t.root = 0;
        t.flag8 = dst->flag8;
        t.leftmost = (MgmTreeNode*)&t.root;
        MgmTreeNode* n = guard.p;
        n->right = 0;
        n->left = 0;
        n->parent = (unsigned long)&t.root | (n->parent & 1);
        int red = (src->root->parent & 1) != 0;
        if (red > 0) n->parent |= 1;
        else n->parent &= ~1ul;
        MgmTreeNode* node = guard.release();
        t.root = node;
        t.count = 1;
        t.leftmost = node;
        if (src->root->right != 0) fn_803BA0E0(&t, node, src->root, 0);
        if (src->root->left != 0) fn_803BA0E0(&t, t.root, src->root, 1);
        fn_803BA288(dst, &t);
        fn_803B80BC(&t, -1);
    }
}

// 0x803BA0E0: copy the subtree of `src` on one side (which != 0: left child, else right child) under `parent`
// NONMATCHING: 100.0% one branch opcode (ble instead of beq on the 0/1 colour value, see fn_803B9F60); logic verified
extern "C" void fn_803BA0E0(MgmTree2* t, MgmTreeNode* parent, MgmTreeNode* src, bool which) {
    MgmNodeGuard guard(&t->root, (MgmTreeNode*)lbl_8054DA18(0x14, lbl_80544948[0]));
    MgmTreeNode* n = guard.p;
    n->right = 0;
    n->left = 0;
    n->parent = (unsigned long)parent | (n->parent & 1);
    MgmTreeNode* node;
    if (which) {
        MgmPair* v = (MgmPair*)&src->left->v0;
        unsigned long* slot = &n->v0;
        if (slot) { slot[0] = v->a; slot[1] = v->b; }
        t->leftmost = guard.p;
        node = guard.release();
        parent->left = node;
        parent = node;
        src = src->left;
    } else {
        MgmPair* v = (MgmPair*)&src->right->v0;
        unsigned long* slot = &n->v0;
        if (slot) { slot[0] = v->a; slot[1] = v->b; }
        node = guard.release();
        parent->right = node;
        parent = node;
        src = src->right;
    }
    int red = (src->parent & 1) != 0;
    if (red > 0) parent->parent |= 1;
    else parent->parent &= ~1ul;
    t->count = t->count + 1;
    if (src->right != 0) fn_803BA0E0(t, parent, src, 0);
    if (src->left != 0) fn_803BA0E0(t, parent, src, 1);
}

// 0x803BA288: swap two trees (header fields and the root's parent link, which points back at the header)
extern "C" void fn_803BA288(MgmTree2* a, MgmTree2* b) {
    if (a != b) {
        unsigned long c = a->count;
        a->count = b->count;
        b->count = c;
        MgmTreeNode* r = a->root;
        a->root = b->root;
        b->root = r;
        unsigned char f = a->flag8;
        a->flag8 = b->flag8;
        b->flag8 = f;
        MgmTreeNode* l = a->leftmost;
        a->leftmost = b->leftmost;
        b->leftmost = l;
        if (a->root != 0) a->root->parent = (unsigned long)&a->root | (a->root->parent & 1);
        else a->leftmost = (MgmTreeNode*)&a->root;
        if (b->root != 0) {
            b->root->parent = (unsigned long)&b->root | (b->root->parent & 1);
            return;
        }
        b->leftmost = (MgmTreeNode*)&b->root;
    }
}

// ---- 0x803BA32C: static initialiser of this TU (widget class descriptor, two registrar objects, the two registries
// and the registrar of the global objects; the same shape as the ACTION_803A050C initialiser)
// property descriptor (0x28 bytes, two of them): name, id, flags, getter / setter pointer-to-member (12 bytes each), extra byte
// (fn_803BA6D4 reads the flags: bit 3 = getter set, bit 4 = setter set; fn_803BA748 / fn_803BA77C call the two members)
struct MgmPmfHost;
typedef void (MgmPmfHost::*MgmPtmf)(void*, void*);
struct FinInit58 { const char* name; long id; unsigned long flags; MgmPtmf get; MgmPtmf set; unsigned char b24; unsigned char pad25[3]; };
extern ClassDesc lbl_80540F08;
extern char lbl_80499BC8[];
extern char lbl_8054D8D8;
extern char lbl_8054ECF0;
extern void* lbl_8054ECF4;
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049A838[], lbl_80499458[], lbl_80499B68[];
extern char lbl_80540F38[0x20];
extern char lbl_80499B98[], lbl_80499BA8[], lbl_8049CAC8[];
extern MgmPtmf lbl_8042DF28;
extern MgmPtmf lbl_80499B8C, lbl_80499B80;
extern FinInit58 lbl_80540F58[2];
extern char lbl_80540FA8[0x1E4];
extern char lbl_80540F20[], lbl_80540F2C[];
extern char lbl_80540388[0x1C];
extern char lbl_80499158[], lbl_80499168[], lbl_80497468[], lbl_8054118C[], lbl_80541198[];
extern void* lbl_8054EC94;
extern unsigned char lbl_8054EC9C, lbl_8054EC9E;
extern "C" {
void fn_804012AC(void*);
void fn_80402030(void*);
void fn_8040085C(void*, long, long, long, void*);
void fn_803F0E08(void*, void*);
void* fn_803B7A14(void*, short);
void* fn_803AFC68(void*, short);
void* fn_803AFB9C(void*, short);
void* __register_global_object(void*, void*, void*);
}

// zero `n` pairs of words: a counted while loop, which the compiler turns into a ctr loop
inline void mgm_zero_pairs(char* p, long n) { while (n-- > 0) { *(unsigned long*)(p + 4) = 0; p += 8; *(unsigned long*)p = 0; } }
// The original zeroing loop below (58 pairs) is a plain ctr loop that the compiler does not unroll; the pragma keeps it at one
// pair per pass (the ctr loop still differs: the original fuses the pointer step into a `stwu`).
// NONMATCHING: 95.8% (1) the zeroing ctr loop (original: stw 4(r3); stwu 8(r3); bdnz), (2) the first property store
// computes the table address (lis r4) before the string, (3) the string argument of fn_8040085C (a constructor in the
// original: `this` is evaluated last) is materialised before `lis r31` there, after it here. The property table
// copies use real pointer-to-member types: that is what gives the original's address-register struct copies.
#pragma ppc_unroll_factor_limit 1
extern "C" void fn_803BA32C(void) {
    lbl_80540F08.name = lbl_80499BC8 + 0x1A;
    lbl_80540F08.idptr = &lbl_8054D8D8;
    lbl_80540F08.p8 = 0;
    lbl_80540F08.pC = &lbl_8054ECF0;
    lbl_80540F08.b10 = 1; lbl_80540F08.b11 = 0; lbl_80540F08.b12 = 0; lbl_80540F08.b13 = 0; lbl_80540F08.b14 = 0;
    fn_804012AC(&lbl_8054ECF4);
    lbl_8054ECF4 = lbl_80497EA0; fn_80402030(&lbl_8054ECF4);
    lbl_8054ECF4 = lbl_80498DE8; fn_80402030(&lbl_8054ECF4);
    lbl_8054ECF4 = lbl_8049A838; fn_80402030(&lbl_8054ECF4);
    lbl_8054ECF4 = lbl_80499458; fn_80402030(&lbl_8054ECF4);
    lbl_8054ECF4 = lbl_80499B68; fn_80402030(&lbl_8054ECF4);
    __register_global_object(&lbl_8054ECF4, (void*)fn_803B7A14, lbl_80540F20);
    fn_8040085C(lbl_80540F38, 0x70, 1, 0, 0);
    *(void**)lbl_80540F38 = lbl_80499B98;
    __register_global_object(lbl_80540F38, (void*)fn_803BA660, lbl_80540F2C);
    FinInit58* e0 = &lbl_80540F58[0];
    e0->name = lbl_80499BA8; e0->id = 0; e0->flags = 0; e0->set = e0->get = lbl_8042DF28; e0->b24 = 0;
    FinInit58* e1 = &lbl_80540F58[1];
    e1->name = lbl_80499BA8; e1->id = 0x6D; e1->flags = 0; e1->get = lbl_80499B8C; e1->set = lbl_80499B80; e1->b24 = 0;
    char* o = lbl_80540FA8;
    *(unsigned long*)(o + 0x4) = 0;
    *(unsigned long*)(o + 0x8) = 0;
    *(unsigned long*)(o + 0xC) = 0;
    *(void**)lbl_80540FA8 = lbl_8049CAC8;
    mgm_zero_pairs(o + 0xC, 0x3A);
    lbl_80540FA8[0x1E0] = 0;
    lbl_80540FA8[0x1E1] = 0;
    lbl_80540FA8[0x1E2] = 0;
    unsigned long i = 0;
    FinInit58* r29 = &lbl_80540F58[0];
    FinInit58* r28 = &lbl_80540F58[0];
    do {
        if (r29->id != 0) fn_803F0E08(o, r28);
        r29 += 1;
        r28 += 1;
        i += 1;
    } while (i < 2);
    if ((signed char)lbl_8054EC9C == 0) {
        const char* nm = lbl_80499BC8 + 0x27;
        fn_8040085C(lbl_80540388, 0xC, 0, 0x20, (void*)nm);
        *(void**)lbl_80540388 = lbl_80499158;
        __register_global_object(lbl_80540388, (void*)fn_803AFC68, lbl_8054118C);
        lbl_8054EC9C = 1;
    }
    if ((signed char)lbl_8054EC9E == 0) {
        fn_804012AC(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80497468; fn_80402030(&lbl_8054EC94);
        lbl_8054EC94 = lbl_80499168; fn_80402030(&lbl_8054EC94);
        __register_global_object(&lbl_8054EC94, (void*)fn_803AFB9C, lbl_80541198);
        lbl_8054EC9E = 1;
    }
}

// 0x803BA660: scalar deleting destructor of the base class (base destructor, then the delete hook)
extern "C" void fn_804008CC(void* self, long del);
extern "C" void* fn_803BA660(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803BA6CC: member at offset 4
extern "C" void* fn_803BA6CC(void* self) { return *(void**)((char*)self + 0x4); }

// 0x803BA6D4: flag word: bit 4 = member pointer at +0x18 is set, bit 3 = member pointer at +0xc is set, OR the field at +8
extern "C" long __ptmf_test(void* p);
extern "C" unsigned long fn_803BA6D4(void* self) {
    unsigned long first = (__ptmf_test((char*)self + 0x18) != 0) ? 0x10 : 0;
    unsigned long second = (__ptmf_test((char*)self + 0xc) != 0) ? 0x8 : 0;
    unsigned long field = *(unsigned long*)((char*)self + 0x8);
    return field | (second | first);
}

// 0x803BA740: byte member at offset 0x24
extern "C" unsigned char fn_803BA740(void* self) { return *((unsigned char*)self + 0x24); }

// 0x803BA748 / 0x803BA77C: property accessors: call the pointer-to-member stored in the descriptor (getter at +0xc, setter
// at +0x18) on `host`. A member function that returns a struct by value takes the hidden return pointer in r3 and `this`
// in r4: the runtime then uses the second stub fn_802A61B4 (it adjusts r4) instead of __ptmf_scall (which adjusts r3).
struct MgmPmfHost;
struct MgmRet12 { unsigned long w0, w1, w2; };
typedef MgmRet12 (MgmPmfHost::*MgmPmfGet)(void*);
typedef void (MgmPmfHost::*MgmPmf3)(void*, void*);
// 0x803BA748: getter call: returns the 12-byte result of (host->*get)(x) in the caller's buffer
// EQUIVALENT: the compiler calls its runtime stub __ptmf_scall4 for this form; the DOL names that stub fn_802A61B4
extern "C" MgmRet12 fn_803BA748(char* obj, MgmPmfHost* host, void* x) {
    return (host->*(*(MgmPmfGet*)(obj + 0xc)))(x);
}
// 0x803BA77C: setter call: (host->*set)(a, b)
extern "C" void fn_803BA77C(char* obj, MgmPmfHost* host, void* a, void* b) {
    (host->*(*(MgmPmf3*)(obj + 0x18)))(a, b);
}
