// Packet D0615 (Magma widget group, 0x803A7E58-0x803A8E90, speed mode): MSL red-black tree (std::map node insert,
// rebalance, erase) and std::vector (8-byte elements: growth, append, allocation, destructor), plus the TU's
// static initialiser at 0x803A8E08. Node {left, right, parent|red, 8-byte value}; tree header {count, root, leftmost};
// vector {data, size, cap}; the temporary of the append is {data, size, cap, allocator (&vector.cap), start}.
// The speed region of Magma never uses stmw/lmw (5+ saved registers: bl _savegpr_N) and has no loop-head alignment nops.
#pragma use_lmw_stmw off
#pragma function_align 4

struct TreeNode {
    TreeNode* left; TreeNode* right; unsigned long parent; unsigned long v0; unsigned long v1;
    TreeNode* parentp() { return (TreeNode*)(parent & ~1ul); }
    // volatile read: only to keep CodeWarrior from folding the bool into the branch (the original materialises it: neg/or/srwi)
    bool isred() { return *(volatile unsigned long*)&parent & 1; }
    void set_red() { parent |= 1; }
    void set_black() { *(volatile unsigned long*)&parent &= ~1ul; }
    void clr() { parent &= ~1; }                                    // plain clear (shares the word loaded by the test before it)
    void set_parent(TreeNode* p) { parent = (unsigned long)p | (parent & 1); }
};
struct Pair8 { unsigned long a, b; };
struct Tree { unsigned long count; TreeNode* root; TreeNode* leftmost; };
struct Vec { void* data; unsigned long size; unsigned long cap; };
struct VecTmp { void* data; unsigned long size; unsigned long cap; unsigned long* alloc; unsigned long start; };
struct ClassDesc { const char* name; void* idptr; void* p8; void* pC; unsigned char b10, b11, b12, b13, b14; };
// red-black helper (bit 0 of the parent word = red), same shape as the reference __tree_node_base
static inline TreeNode* parent_of(TreeNode* n) { return (TreeNode*)(n->parent & ~1ul); }
// std::max(const T&, const T&) as the MSL header has it: the operands live on the stack
static inline const unsigned long& max_ref(const unsigned long& a, const unsigned long& b) { return (a < b) ? b : a; }

extern void (*lbl_8054DA1C)(void*);                // Magma delete hook
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook (size, allocator)
extern unsigned long lbl_80544948[12];             // allocator argument (first word used)
extern unsigned char __files[];                    // MSL file table (stderr at +0xA0)
extern char lbl_80498C88[];                        // "tree::insert length error" (+0), "vector length error" (+0x1A)
extern char lbl_80498CB8[];                        // class name of this TU
extern ClassDesc lbl_8053FAC8;                     // static class descriptor
extern void* lbl_8054EC48;                         // registrar object (vptr only)
extern char lbl_80497EA0[];                        // vtable of the registrar
extern char lbl_8053FAE0[];                        // __register_global_object chain node

extern "C" {
int fprintf(void* stream, const char* fmt, ...);
void abort(void);
void fn_803A12E0(void);                            // length_error: fprintf(stderr, "vector length error") + abort
void fn_802A5A10(void* p);                         // operator delete
void fn_804012AC(void* obj);                       // registrar base constructor
void fn_80402030(void* obj);                       // registrar level step
void fn_8039FE90(void* self, long del);            // registrar destructor
void __register_global_object(void* obj, void* dtor, void* chain);
void fn_803A8994(TreeNode* x, TreeNode* root);
TreeNode* fn_803A7E80(Tree* t, TreeNode* parent, unsigned long left, unsigned long lm, const Pair8* value);
void fn_803A8BA0(TreeNode* x, TreeNode** root);
void fn_803A8C28(TreeNode* x, TreeNode** root);
void* fn_803A8CB0(VecTmp* self, short del);
void fn_803A8D30(Vec* out, unsigned long n, unsigned char* flag);
void fn_803A83F4(Vec* out, unsigned long n);
TreeNode* fn_803A845C(TreeNode* z, TreeNode* root);
// uninitialised copy backward of 8-byte elements into the front of the temporary (placement new: null check)
static inline void mvback(char* first, char* front, char* oldEnd, VecTmp& t) {
    while (oldEnd > first) {
        oldEnd -= 8;
        front -= 8;
        if (front) *(Pair8*)front = *(Pair8*)oldEnd;
        t.start = t.start - 1;
        t.size = t.size + 1;
    }
}
extern "C" void fn_803A8074(Vec* v, unsigned long count, const Pair8* src);
void fn_803A7FA8(TreeNode** out, Tree* t, TreeNode** it);
}

// MSL length error: message to stderr, then abort (exceptions are off)
static inline void length_error(const char* msg) {
    fprintf((void*)(__files + 0xA0), msg);
    abort();
}

// 0x803A7E58, 0x803A7E5C, 0x803A7E78, 0x803A7E7C: empty bodies
extern "C" void fn_803A7E58() {}
extern "C" void fn_803A7E5C() {}
extern "C" void fn_803A7E78() {}
extern "C" void fn_803A7E7C() {}

// 0x803A7E60: forwards its second argument to the delete hook (tail call)
extern "C" void fn_803A7E60(void* a, void* b) { lbl_8054DA1C(b); }

// 0x803A7E70: address of the field at +4
extern "C" void* fn_803A7E70(char* p) { return p + 4; }

// NONMATCHING: 96.1% fprintf argument order (the original computes the message address before the stderr address; same in every length-error site of Magma)
// 0x803A7E80: tree insert of a new node under `parent` (left or right child); value copied from *value; returns the node
// Guard: the allocation is owned by a local until the node is linked (released by the time the function returns).
// The guard holds {&tree->root, node}: the first word is stored by the constructor and never read again.
extern "C" TreeNode* fn_803A7E80(Tree* t, TreeNode* parent, unsigned long left, unsigned long lm, const Pair8* value) {
    struct NodeGuard {
        TreeNode** hdr;
        TreeNode* p;
        NodeGuard(TreeNode** h, TreeNode* q) : hdr(h), p(q) {}
        ~NodeGuard() { if (p) lbl_8054DA1C(p); }
        TreeNode* release() { TreeNode* r = p; p = 0; return r; }
    };
    if (t->count == 0xFFFFFFFF) {
        length_error(lbl_80498C88);
    }
    NodeGuard guard(&t->root, (TreeNode*)lbl_8054DA18(0x14, lbl_80544948[0]));
    Pair8* dst = (Pair8*)((char*)guard.p + 0xC);
    if (dst) *dst = *value;
    TreeNode* node = guard.release();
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

// 0x803A7FA8: erase the node *it from the tree; *out receives the successor, *it is advanced first when the node is leftmost
extern "C" void fn_803A7FA8(TreeNode** out, Tree* t, TreeNode** it) {
    TreeNode* z = *it;
    if (z == t->leftmost) {
        if (z->right) {
            TreeNode* p = z->right;
            while (p->left) p = p->left;
            *it = p;
        } else {
            while (*it != parent_of(*it)->left) *it = parent_of(*it);
            *it = parent_of(*it);
        }
        t->leftmost = *it;
    }
    *out = fn_803A845C(z, t->root);
    lbl_8054DA1C(z);
    t->count = t->count - 1;
}

// 0x803A8074: append `count` copies of the 8-byte element *src (vector::insert(end, n, x): reallocates through a temporary
// {data, size, cap, allocator, start}, fills the new tail, moves the old elements backwards in front of it, swaps).
// `src` is const (the fill loads it once per unrolled block); mvback is the uninitialised copy-backward with the tmp counters.
static inline void fill_n8(Pair8* first, unsigned long n, const Pair8& x) {
    for (; n != 0; --n) {
        *first = x;
        ++first;
    }
}
extern "C" void fn_803A8074(Vec* v, unsigned long count, const Pair8* src) {
    VecTmp tmp;
    tmp.data = 0;
    tmp.size = 0;
    tmp.cap = 0;
    tmp.alloc = (unsigned long*)&v->cap;
    tmp.start = 0;
    unsigned long cap = v->cap;
    unsigned long need = v->size + count - cap;
    if (need > 0x1FFFFFFF - cap) fn_803A12E0();
    unsigned long newcap;
    unsigned long g2, g1;
    if (cap < 0x0AAAAAAA) {
        g1 = (cap + 1) * 3 / 5;
        newcap = cap + max_ref(g1, need);
    } else if (cap < 0x15555554) {
        g2 = (cap + 1) / 2;
        newcap = cap + max_ref(g2, need);
    } else {
        newcap = 0x1FFFFFFF;
    }
    unsigned char flag = 0;
    fn_803A8D30((Vec*)&tmp, newcap, &flag);
    tmp.start = v->size;
    Pair8* dst = (Pair8*)((char*)tmp.data + v->size * 8 + tmp.size * 8);
    fill_n8(dst, count, *src);
    tmp.size = tmp.size + count;
    mvback((char*)v->data, (char*)tmp.data + tmp.start * 8, (char*)v->data + v->size * 8, tmp);
    v->size = 0;
    unsigned long oldcap = v->cap;
    v->cap = tmp.cap;
    tmp.cap = oldcap;
    void* olddata = v->data;
    v->data = tmp.data;
    tmp.data = olddata;
    v->size = tmp.size;
    tmp.size = 0;
    fn_803A8CB0(&tmp, -1);
}

// 0x803A831C: capacity needed for `need` more elements (returns the new capacity)
extern "C" unsigned long fn_803A831C(Vec* v, unsigned long need) {
    unsigned long cap = v->cap;
    if (need > 0x1FFFFFFF - cap) fn_803A12E0();
    if (cap < 0x0AAAAAAA) {
        unsigned long g = (cap + 1) * 3 / 5;
        return cap + max_ref(g, need);
    }
    if (cap < 0x15555554) {
        unsigned long g = (cap + 1) / 2;
        return cap + max_ref(g, need);
    }
    return 0x1FFFFFFF;
}

// 0x803A83F4: allocate n elements of 8 bytes (no message on overflow)
extern "C" void fn_803A83F4(Vec* out, unsigned long n) {
    if (n > 0x1FFFFFFF) fn_803A12E0();
    void* p = lbl_8054DA18(n * 8, lbl_80544948[0]);
    out->data = p;
    out->cap = n;
}

// 0x803A845C: MSL red-black balance_erase: unlink node z (the node is not freed) and rebalance; returns its in-order successor.
// Same algorithm as libc++ __tree_remove, with the parent of x and "x is a left child" kept in locals. [OK]
// Colour tests: children through isred() (volatile read), the sibling through (bool)(w->parent & 1) == true.
extern "C" TreeNode* fn_803A845C(TreeNode* z, TreeNode* root) {
    TreeNode* next = z;
    if (next->right != 0) {
        TreeNode* n = next->right;
        while (n->left != 0) {
            n = n->left;
        }
        next = n;
    } else {
        while (next != next->parentp()->left) {
            next = next->parentp();
        }
        next = next->parentp();
    }
    TreeNode* y = z;
    if (z->left != 0 && z->right != 0) {
        y = next;
    }
    TreeNode* x = y->left != 0 ? y->left : y->right;
    TreeNode* xp = y->parentp();
    if (x != 0) {
        x->set_parent(xp);
    }
    bool left;
    if (y == y->parentp()->left) {
        y->parentp()->left = x;
        left = true;
    } else {
        y->parentp()->right = x;
        left = false;
    }
    bool removedBlack = (*(volatile unsigned long*)&y->parent & 1) == 0;
    if (y != z) {
        y->set_parent(z->parentp());
        if (z == y->parentp()->left) {
            y->parentp()->left = y;
        } else {
            y->parentp()->right = y;
        }
        y->left = z->left;
        if (y->left != 0) {
            y->left->set_parent(y);
        } else {
            xp = y;
        }
        y->right = z->right;
        if (y->right != 0) {
            y->right->set_parent(y);
        } else {
            xp = y;
        }
        if (z->isred()) {
            y->set_red();
        } else {
            y->clr();
        }
        if (root == z) {
            root = y;
        }
    } else if (x == 0 && z == root) {
        removedBlack = false;
    }
    if (removedBlack) {
        while (x != root && (x == 0 || (x->parent & 1) == 0)) {
            if (left) {
                TreeNode* w = xp->right;
                if ((bool)(w->parent & 1) == true) {
                    w->parent &= ~1;
                    xp->set_red();
                    fn_803A8BA0(xp, &root);
                    w = xp->right;
                }
                if ((w->left == 0 || !w->left->isred()) && (w->right == 0 || !w->right->isred())) {
                    w->set_red();
                    x = xp;
                    xp = x->parentp();
                    left = x == xp->left;
                } else {
                    if (w->right == 0 || !w->right->isred()) {
                        w->left->clr();
                        w->set_red();
                        fn_803A8C28(w, &root);
                        w = xp->right;
                    }
                    if (xp->isred()) {
                        w->set_red();
                    } else {
                        w->clr();
                    }
                    xp->clr();
                    w->right->clr();
                    fn_803A8BA0(xp, &root);
                    x = root;
                }
            } else {
                TreeNode* w = xp->left;
                if ((bool)(w->parent & 1) == true) {
                    w->parent &= ~1;
                    xp->set_red();
                    fn_803A8C28(xp, &root);
                    w = xp->left;
                }
                if ((w->left == 0 || !w->left->isred()) && (w->right == 0 || !w->right->isred())) {
                    w->set_red();
                    x = xp;
                    xp = x->parentp();
                    left = x == xp->left;
                } else {
                    if (w->left == 0 || !w->left->isred()) {
                        w->right->clr();
                        w->set_red();
                        fn_803A8BA0(w, &root);
                        w = xp->left;
                    }
                    if (xp->isred()) {
                        w->set_red();
                    } else {
                        w->clr();
                    }
                    xp->clr();
                    w->left->clr();
                    fn_803A8C28(xp, &root);
                    x = root;
                }
            }
        }
        if (x != 0) {
            x->clr();
        }
    }
    return next;
}

// 0x803A8994: MSL red-black balance_insert (rebalance after inserting the red node x); root is a local copy. [OK]
extern "C" void fn_803A8994(TreeNode* x, TreeNode* root) {
    x->set_red();
    while (x != root && x->parentp()->isred() == true) {
        TreeNode* xp = x->parentp();
        if (xp == xp->parentp()->left) {
            TreeNode* y = xp->parentp()->right;
            if (y != 0 && y->isred() == true) {
                x->parentp()->set_black();
                y->set_black();
                x = x->parentp()->parentp();
                x->set_red();
            } else {
                if (x == x->parentp()->right) {
                    x = x->parentp();
                    fn_803A8BA0(x, &root);
                }
                x->parentp()->set_black();
                x->parentp()->parentp()->set_red();
                fn_803A8C28(x->parentp()->parentp(), &root);
            }
        } else {
            TreeNode* y = xp->parentp()->left;
            if (y != 0 && y->isred() == true) {
                x->parentp()->set_black();
                y->set_black();
                x = x->parentp()->parentp();
                x->set_red();
            } else {
                if (x == x->parentp()->left) {
                    x = x->parentp();
                    fn_803A8C28(x, &root);
                }
                x->parentp()->set_black();
                x->parentp()->parentp()->set_red();
                fn_803A8BA0(x->parentp()->parentp(), &root);
            }
        }
    }
    root->set_black();
}

// 0x803A8BA0: rotate left (x, root by reference)
extern "C" void fn_803A8BA0(TreeNode* x, TreeNode** root) {
    TreeNode* y = x->right;
    if (*root == x) *root = y;
    x->right = y->left;
    if (y->left) y->left->parent = (unsigned long)x | (y->left->parent & 1);
    y->parent = (x->parent & ~1ul) | (y->parent & 1);
    TreeNode* xp = (TreeNode*)(x->parent & ~1ul);
    if (x == xp->left) xp->left = y;
    else xp->right = y;
    y->left = x;
    x->parent = (unsigned long)y | (x->parent & 1);
}

// 0x803A8C28: rotate right (x, root by reference)
extern "C" void fn_803A8C28(TreeNode* x, TreeNode** root) {
    TreeNode* y = x->left;
    if (*root == x) *root = y;
    x->left = y->right;
    if (y->right) y->right->parent = (unsigned long)x | (y->right->parent & 1);
    y->parent = (x->parent & ~1ul) | (y->parent & 1);
    TreeNode* xp = (TreeNode*)(x->parent & ~1ul);
    if (x == xp->left) xp->left = y;
    else xp->right = y;
    y->right = x;
    x->parent = (unsigned long)y | (x->parent & 1);
}

// 0x803A8CB0: vector destructor (frees the data when present; deletes this when del > 0)
extern "C" void* fn_803A8CB0(VecTmp* self, short del) {
    if (self) {
        self->size = 0;
        if (self && self->data) {
            self->size = 0;
            lbl_8054DA1C(self->data);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// NONMATCHING: 98.2% fprintf argument order (the original computes the message address before the stderr address)
// 0x803A8D30: allocate n elements of 8 bytes (fprintf + abort on overflow); the third argument is not used
extern "C" void fn_803A8D30(Vec* out, unsigned long n, unsigned char* flag) {
    if (n > 0x1FFFFFFF) {
        length_error(lbl_80498C88 + 0x1A);
    }
    void* p = lbl_8054DA18(n * 8, lbl_80544948[0]);
    out->data = p;
    out->cap = n;
}

// 0x803A8DB8: deleting destructor helper (delete when del > 0)
extern "C" void* fn_803A8DB8(void* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A8E08: static initialiser of this TU (class descriptor + one-level registrar)
extern "C" void fn_803A8E08() {
    lbl_8053FAC8.name = lbl_80498CB8;
    lbl_8053FAC8.idptr = 0;
    lbl_8053FAC8.p8 = 0;
    lbl_8053FAC8.pC = 0;
    lbl_8053FAC8.b10 = 0; lbl_8053FAC8.b11 = 0; lbl_8053FAC8.b12 = 0; lbl_8053FAC8.b13 = 0; lbl_8053FAC8.b14 = 0;
    fn_804012AC(&lbl_8054EC48);
    lbl_8054EC48 = lbl_80497EA0;
    fn_80402030(&lbl_8054EC48);
    __register_global_object(&lbl_8054EC48, (void*)fn_8039FE90, lbl_8053FAE0);
}
