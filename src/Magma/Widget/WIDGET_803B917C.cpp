// Magma widget packet D0646 (0x803B917C-0x803BA7B4), speed mode (default "magma" profile, no extra header).
// Small class-kit members, std::map (red-black tree) insert/erase/copy/swap helpers, and the TU static initialiser.
// Functions are in address order, except where a callee must be defined after its caller (see the comments).
// The original saves 5+ callee-saved registers with _savegpr_N (not stmw): the file uses the separate-stw/_savegpr form.
#pragma use_lmw_stmw off

struct ClassDesc { const char* name; void* idptr; void* p8; void* pC; unsigned char b10, b11, b12, b13, b14; };
extern void (*lbl_8054DA1C)(void*);               // operator delete hook of Magma (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long);
extern unsigned long lbl_80544948[12];
extern unsigned char __files[];
extern char lbl_80499BC8[];
extern "C" {
int fprintf(void* stream, const char* fmt, ...);
void abort(void);
}

// 0x803B9180 / 0x803B9C24: red-black tree node insert (same logic as the tree insert of WIDGET_803A7E58.cpp);
// the two copies differ only in the header layout (leftmost at +8 / +0xc) and the stack temporaries.
struct MgmTreeNode { MgmTreeNode* left; MgmTreeNode* right; unsigned long parent; unsigned long v0; unsigned long v1; };
struct MgmTree { unsigned long count; MgmTreeNode* root; MgmTreeNode* leftmost; };
struct MgmTree2 { unsigned long count; MgmTreeNode* root; unsigned char flag8; MgmTreeNode* leftmost; };
struct MgmPair { unsigned long a, b; };
extern "C" {
void fn_803B9374(MgmTree2* self, MgmTreeNode* x);
void fn_803B8904(void* t, short d);
void fn_803A8994(MgmTreeNode* x, MgmTreeNode* root);
MgmTreeNode* fn_803A845C(MgmTreeNode* z, MgmTreeNode* root);
void fn_803B9F0C(MgmTreeNode** it);
void fn_803B9D4C(MgmTree2* t);
void fn_803B9F60(MgmTree2* dst, MgmTree2* src);
void fn_803BA0E0(MgmTree2* t, MgmTreeNode* parent, MgmTreeNode* src, long which);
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
struct MgmPmfHost;
typedef void (MgmPmfHost::*MgmPmf3)(void*, void*);

// 0x803B917C: empty
extern "C" void fn_803B917C() {}

// 0x803B9180: tree insert
// NONMATCHING: 87% the guard lives in a stack slot (address taken, reloaded and cleared at the end); the parameters
// get other registers (r27 = value, r31 = lm)
extern "C" MgmTreeNode* fn_803B9180(MgmTree* t, MgmTreeNode* parent, unsigned long left, unsigned long lm, MgmPair* value) {
    if (t->count == 0xFFFFFFFF) {
        fprintf((void*)(__files + 0xA0), lbl_80499BC8);
        abort();
    }
    MgmNodeGuard guard(&t->root, (MgmTreeNode*)lbl_8054DA18(0x14, lbl_80544948[0]));
    unsigned long* slot = &guard.p->v0;
    if (slot) {
        slot[0] = value->a;
        slot[1] = value->b;
    }
    MgmTreeNode* node = guard.release();
    node->left = 0;
    node->right = 0;
    if (node) node->parent = (unsigned long)parent;
    if (left) parent->left = node;
    else parent->right = node;
    t->count = t->count + 1;
    fn_803A8994(node, t->root);
    if (lm) t->leftmost = node;
    return node;
}

// 0x803B92A8
// 0x803B92A8: erase the node *it from the tree (header {count, root, leftmost at +8}); *out receives the fixup result
// NONMATCHING: 98% branch layout of the leftmost-successor loop (same shape as fn_803A7FA8)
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

// 0x803B9374: erase the subtree of x (left, right, then the node; the value destructor with del = -1 does nothing)
// NONMATCHING: 74% the original inlines the recursion three levels deep and uses two destroy sequences (empty hooks
// with the delete hook at the end) that do the same work; this form gives one of them
extern "C" void fn_803B9C20(void*);
extern "C" void fn_803B9C1C(void*, void*);
extern "C" void* fn_803B9C14(void*);
extern "C" void fn_803B9C04(void*, void*, long);
extern "C" void fn_803B9374(MgmTree2* self, MgmTreeNode* x) {
    if (x->left) fn_803B9374(self, x->left);
    if (x->right) fn_803B9374(self, x->right);
    fn_803B9C20(self);
    fn_803B9C1C(self, &x->v0);
    fn_803B9C04(fn_803B9C14(self), x, 1);
}

// 0x803B9BFC: empty
extern "C" void fn_803B9BFC(void*) {}

// 0x803B9C00: empty
extern "C" void fn_803B9C00(void*) {}

// 0x803B9C04: tail call of the delete hook with the second argument
extern "C" void fn_803B9C04(void*, void* p, long) { lbl_8054DA1C(p); }

// 0x803B9C14: address of the member at offset 4
extern "C" void* fn_803B9C14(void* self) { return (char*)self + 0x4; }

// 0x803B9C1C: empty
extern "C" void fn_803B9C1C(void*, void*) {}

// 0x803B9C20: empty
extern "C" void fn_803B9C20(void*) {}

// 0x803B9C24: tree insert, header variant
// NONMATCHING: 87% same register/stack layout difference as fn_803B9180
// 0x803B9C24: the same insert for the header whose leftmost pointer is at +0xc
extern "C" MgmTreeNode* fn_803B9C24(MgmTree2* t, MgmTreeNode* parent, unsigned long left, unsigned long lm, MgmPair* value) {
    if (t->count == 0xFFFFFFFF) {
        fprintf((void*)(__files + 0xA0), lbl_80499BC8);
        abort();
    }
    MgmNodeGuard guard(&t->root, (MgmTreeNode*)lbl_8054DA18(0x14, lbl_80544948[0]));
    unsigned long* slot = &guard.p->v0;
    if (slot) {
        slot[0] = value->a;
        slot[1] = value->b;
    }
    MgmTreeNode* node = guard.release();
    node->left = 0;
    node->right = 0;
    if (node) node->parent = (unsigned long)parent;
    if (left) parent->left = node;
    else parent->right = node;
    t->count = t->count + 1;
    fn_803A8994(node, t->root);
    if (lm) t->leftmost = node;
    return node;
}

// 0x803B9D98: assignment; calls fn_803B9D4C, which is defined after it so that it is not inlined
// 0x803B9D98 is defined before the clear it calls (the clear must not be inlined into it)
// 0x803B9D98: assignment (clear, then copy the nodes of the source tree)
extern "C" MgmTree2* fn_803B9D98(MgmTree2* self, MgmTree2* other) {
    if (self != other) {
        fn_803B9D4C(self);
        fn_803B9F60(self, other);
    }
    return self;
}

// 0x803B9D4C: tree clear
// NONMATCHING: 99.7% register order of the header stores
// 0x803B9D4C: tree clear (erase the nodes, reset the header; leftmost points back at the header)
extern "C" void fn_803B9D4C(MgmTree2* t) {
    if (t->root) fn_803B9374(t, t->root);
    t->count = 0;
    t->root = 0;
    t->leftmost = (MgmTreeNode*)&t->root;
}

// NONMATCHING: 87.2% register allocation of the iterator and the leftmost branch
// 0x803B9DE8: erase the node of the iterator (tree header {count, root, leftmost}); arg1 != 0 steps the iterator
// forward first (successor), otherwise backward (fn_803B9F0C)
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
    if (node == t->leftmost) {
        MgmTreeNode* succ;
        if (node->right != 0) {
            succ = node->right;
            while (succ->left != 0) succ = succ->left;
        } else {
            succ = node;
            while (succ != mgm_parent(succ)->left) succ = mgm_parent(succ);
            succ = mgm_parent(succ);
        }
        t->leftmost = succ;
    }
    fn_803A845C(node, t->root);
    lbl_8054DA1C(node);
    t->count = t->count - 1;
}

// 0x803B9F0C: tree iterator decrement
// NONMATCHING: 90.5% loop layout (the original has the test at the bottom, with an extra branch)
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

// 0x803B9F60: tree copy into dst; calls fn_803BA0E0 and fn_803BA288 (defined later)
// NONMATCHING: 87.5% stack guard and register order (as fn_803B9180); the copy and swap logic follows the asm
// 0x803B9F60: copy the tree `src` into `dst`: a temporary tree receives the root copy and the two sides, then it is
// swapped with dst and destroyed (the old contents of dst)
extern "C" void fn_803B9F60(MgmTree2* dst, MgmTree2* src) {
    if (src->root != 0) {
        MgmNodeGuard guard(&dst->root, (MgmTreeNode*)lbl_8054DA18(0x14, lbl_80544948[0]));
        if (guard.p) {
            guard.p->v0 = src->root->v0;
            guard.p->v1 = src->root->v1;
        }
        MgmTree2 t;
        t.count = 0;
        t.root = 0;
        t.flag8 = dst->flag8;
        t.leftmost = (MgmTreeNode*)&t.root;
        MgmTreeNode* node = guard.release();
        node->right = 0;
        node->left = 0;
        node->parent = (unsigned long)&t.root | (node->parent & 1);
        if (src->root->parent & 1) node->parent |= 1;
        else node->parent &= ~1ul;
        t.root = node;
        t.count = 1;
        t.leftmost = node;
        if (src->root->right != 0) fn_803BA0E0(&t, node, src->root, 0);
        if (src->root->left != 0) fn_803BA0E0(&t, t.root, src->root, 1);
        fn_803BA288(dst, &t);
        fn_803B80BC(&t, -1);
    }
}

// NONMATCHING: 91.9% register allocation of the child pointer and the zero register (the original keeps the child in r31)
// 0x803BA0E0: copy the subtree of `src` on one side (which != 0: left child, else right child) under `parent`
extern "C" void fn_803BA0E0(MgmTree2* t, MgmTreeNode* parent, MgmTreeNode* src, long which) {
    MgmNodeGuard guard(&t->root, (MgmTreeNode*)lbl_8054DA18(0x14, lbl_80544948[0]));
    MgmTreeNode* child;
    MgmTreeNode* node = guard.p;
    node->right = 0;
    node->left = 0;
    node->parent = (unsigned long)parent | (node->parent & 1);
    if (which != 0) {
        child = src->left;
        unsigned long* slot = &node->v0;
        if (slot) { slot[0] = child->v0; slot[1] = child->v1; }
        node = guard.release();
        t->leftmost = node;
        parent->left = node;
    } else {
        child = src->right;
        unsigned long* slot = &node->v0;
        if (slot) { slot[0] = child->v0; slot[1] = child->v1; }
        node = guard.release();
        parent->right = node;
    }
    bool f = (child->parent & 1) != 0;
    if (f) node->parent |= 1;
    else node->parent &= ~1ul;
    t->count = t->count + 1;
    if (child->right != 0) fn_803BA0E0(t, node, child, 0);
    if (child->left != 0) fn_803BA0E0(t, node, child, 1);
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

// NONMATCHING: 75% initialiser: the register order of the globals and the unrolled zeroing loop differ

// ---- 0x803BA32C: static initialiser of this TU (widget class descriptor, two registrar objects, the two registries
// and the registrar of the global objects; the same shape as the ACTION_803A050C initialiser)
struct FinInit58 { void* a0; unsigned long a4, a8, aC, a10, a14, a18, a1C, a20; unsigned char a24; unsigned char pad25[3]; };  // 0x28 bytes, two of them
extern ClassDesc lbl_80540F08;
extern char lbl_80499BC8[];
extern char lbl_8054D8D8;
extern char lbl_8054ECF0;
extern void* lbl_8054ECF4;
extern char lbl_80497EA0[], lbl_80498DE8[], lbl_8049A838[], lbl_80499458[], lbl_80499B68[];
extern char lbl_80540F38[0x20];
extern char lbl_80499B98[], lbl_80499BA8[], lbl_8049CAC8[];
extern unsigned long lbl_8042DF28[4];
extern unsigned long lbl_80499B8C[3], lbl_80499B80[3];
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
    lbl_80540F58[0].a0 = lbl_80499BA8;
    lbl_80540F58[0].a4 = 0;
    lbl_80540F58[0].a8 = 0;
    lbl_80540F58[0].aC = lbl_8042DF28[0];
    lbl_80540F58[0].a10 = lbl_8042DF28[1];
    lbl_80540F58[0].a14 = lbl_8042DF28[2];
    lbl_80540F58[0].a18 = lbl_8042DF28[0];
    lbl_80540F58[0].a1C = lbl_8042DF28[1];
    lbl_80540F58[0].a20 = lbl_8042DF28[2];
    lbl_80540F58[0].a24 = 0;
    lbl_80540F58[1].a0 = lbl_80499BA8;
    lbl_80540F58[1].a4 = 0x6D;
    lbl_80540F58[1].a8 = 0;
    lbl_80540F58[1].aC = lbl_80499B8C[0];
    lbl_80540F58[1].a10 = lbl_80499B8C[1];
    lbl_80540F58[1].a14 = lbl_80499B8C[2];
    lbl_80540F58[1].a18 = lbl_80499B80[0];
    lbl_80540F58[1].a1C = lbl_80499B80[1];
    lbl_80540F58[1].a20 = lbl_80499B80[2];
    lbl_80540F58[1].a24 = 0;
    *(void**)(lbl_80540FA8 + 0x0) = lbl_8049CAC8;
    *(unsigned long*)(lbl_80540FA8 + 0x4) = 0;
    *(unsigned long*)(lbl_80540FA8 + 0x8) = 0;
    *(unsigned long*)(lbl_80540FA8 + 0xC) = 0;
    char* p = lbl_80540FA8 + 0xC;
    long ctr = 0x3A;
    do {
        *(unsigned long*)(p + 4) = 0;
        p += 8;
        *(unsigned long*)(p + 8) = 0;
        ctr -= 1;
    } while (ctr != 0);
    lbl_80540FA8[0x1E0] = 0;
    lbl_80540FA8[0x1E1] = 0;
    lbl_80540FA8[0x1E2] = 0;
    unsigned long i = 0;
    FinInit58* r29 = &lbl_80540F58[0];
    FinInit58* r28 = &lbl_80540F58[0];
    do {
        if (r29->a4 != 0) fn_803F0E08(lbl_80540FA8, r28);
        r29 += 1;
        r28 += 1;
        i += 1;
    } while (i < 2);
    if ((signed char)lbl_8054EC9C == 0) {
        fn_8040085C(lbl_80540388, 0xC, 0, 0x20, lbl_80499BC8 + 0x27);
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

// 0x803BA748 / 0x803BA77C: member-pointer call wrappers. The original loads the member pointer address into r12 and
// calls the runtime's pointer-to-member stub (fn_802A61B4 / __ptmf_scall); the C++ form below is the closest expression.
struct MgmPmfHost;
typedef void (MgmPmfHost::*MgmPmf3)(void*, void*);
// fn_803BA748: the member pointer lives in obj at +0xc; the runtime stub fn_802A61B4 (entry of __ptmf_scall) makes the call
// NONMATCHING: 99.6% the original calls the stub at fn_802A61B4 (the second entry of __ptmf_scall), this form calls __ptmf_scall
extern "C" void fn_803BA748(MgmPmfHost* host, char* obj, void* a, void* b) {
    (host->*(*(MgmPmf3*)(obj + 0xc)))(a, b);
}
// 0x803BA77C: same with the member pointer at obj+0x18 (the first argument is the object)
extern "C" void fn_803BA77C(char* obj, MgmPmfHost* host, void* a, void* b) {
    (host->*(*(MgmPmf3*)(obj + 0x18)))(a, b);
}

