// Packet D0615 (Magma widget group, 0x803A7E58-0x803A8E90, speed mode): MSL red-black tree (std::map node insert,
// rebalance, erase) and std::vector (8-byte elements: growth, append, allocation, destructor), plus the TU's
// static initialiser at 0x803A8E08. Node {left, right, parent|red, 8-byte value}; tree header {count, root, leftmost};
// vector {data, size, cap}; the temporary of the append is {data, size, cap, allocator (&vector.cap), start}.

struct TreeNode { TreeNode* left; TreeNode* right; unsigned long parent; unsigned long v0; unsigned long v1; };
struct Tree { unsigned long count; TreeNode* root; TreeNode* leftmost; };
struct Vec { void* data; unsigned long size; unsigned long cap; };
struct VecTmp { void* data; unsigned long size; unsigned long cap; unsigned long* alloc; unsigned long start; };
struct ClassDesc { const char* name; void* idptr; void* p8; void* pC; unsigned char b10, b11, b12, b13, b14; };
// red-black helpers (bit 0 of the parent word = red), same shape as the reference __tree_node_base
static inline bool is_red(TreeNode* n) { return n->parent & 1; }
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

int fprintf(void* stream, const char* fmt, ...);
void abort(void);
extern "C" {
void fn_803A12E0(void);                            // length_error: fprintf(stderr, "vector length error") + abort
void fn_802A5A10(void* p);                         // operator delete
void fn_804012AC(void* obj);                       // registrar base constructor
void fn_80402030(void* obj);                       // registrar level step
void fn_8039FE90(void* self, long del);            // registrar destructor
void __register_global_object(void* obj, void* dtor, void* chain);
void fn_803A8994(TreeNode* x, TreeNode* root);
TreeNode* fn_803A7E80(Tree* t, TreeNode* parent, unsigned long left, unsigned long lm, unsigned long* value);
void fn_803A8BA0(TreeNode* x, TreeNode** root);
void fn_803A8C28(TreeNode* x, TreeNode** root);
void* fn_803A8CB0(VecTmp* self, short del);
void fn_803A8D30(Vec* out, unsigned long n, unsigned char* flag);
void fn_803A83F4(Vec* out, unsigned long n);
TreeNode* fn_803A845C(TreeNode* z, TreeNode* root);
void fn_803A8074(Vec* v, unsigned long count, void* src);
void fn_803A7FA8(TreeNode** out, Tree* t, TreeNode** it);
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

// NONMATCHING: 78.5% the guard lives in a register (original: stack slot 0xC(r1), r27..r31 saved with _savegpr_27); fprintf argument order
// 0x803A7E80: tree insert of a new node under `parent` (left or right child); value copied from *value; returns the node
// Guard: the allocation is owned by a local until the node is linked (released by the time the function returns).
struct NodeGuard {
    TreeNode* p;
    NodeGuard(TreeNode* q) : p(q) {}
    ~NodeGuard() { if (p) lbl_8054DA1C(p); }
    TreeNode* release() { TreeNode* r = p; p = 0; return r; }
};
extern "C" TreeNode* fn_803A7E80(Tree* t, TreeNode* parent, unsigned long left, unsigned long lm, unsigned long* value) {
    if (t->count == 0xFFFFFFFF) {
        const char* msg = lbl_80498C88;
        fprintf((void*)(__files + 0xA0), msg);
        abort();
    }
    NodeGuard guard((TreeNode*)lbl_8054DA18(0x14, lbl_80544948[0]));
    if (guard.p) {
        guard.p->v0 = value[0];
        guard.p->v1 = value[1];
    }
    TreeNode* node = guard.release();
    node->right = 0;
    node->left = 0;
    if (node) node->parent = (unsigned long)parent;
    if (left) parent->left = node;
    else parent->right = node;
    t->count = t->count + 1;
    fn_803A8994(node, t->root);
    if (lm) t->leftmost = node;
    return node;
}

// NONMATCHING: 98.0% branch layout of the leftmost-successor branch (original jumps into the loop test)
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

// NONMATCHING: 80.9% the 8x-unrolled fill loop is shaped differently (original CSEs one load of the value per block)
// 0x803A8074: append `count` 8-byte elements from src (reallocates through a temporary, then swaps)
extern "C" void fn_803A8074(Vec* v, unsigned long count, void* src) {
    VecTmp tmp;
    tmp.data = 0;
    tmp.size = 0;
    tmp.cap = 0;
    tmp.alloc = (unsigned long*)&v->cap;
    tmp.start = 0;
    tmp.start = v->size;
    unsigned long cap = v->cap;
    unsigned long need = v->size + count - cap;
    if (need > 0x1FFFFFFF - cap) fn_803A12E0();
    unsigned long newcap;
    if (cap < 0x0AAAAAAA) {
        unsigned long g = (cap + 1) * 3 / 5;
        newcap = cap + max_ref(g, need);
    } else if (cap < 0x15555554) {
        unsigned long g = (cap + 1) / 2;
        newcap = cap + max_ref(g, need);
    } else {
        newcap = 0x1FFFFFFF;
    }
    unsigned char flag = 0;
    fn_803A8D30((Vec*)&tmp, newcap, &flag);
    char* dst = (char*)tmp.data + v->size * 8 + tmp.size * 8;
    if (count) {
        unsigned long* s = (unsigned long*)src;
        unsigned long* d = (unsigned long*)dst;
        for (unsigned long i = 0; i < count; i++) {
            d[0] = s[0];
            d[1] = s[1];
            d += 2;
        }
    }
    tmp.size = tmp.size + count;
    char* oldEnd = (char*)v->data + v->size * 8;
    char* front = (char*)tmp.data + tmp.start * 8;
    if (oldEnd > (char*)v->data) {
        unsigned long n = ((unsigned long)oldEnd + 7 - (unsigned long)v->data) >> 3;
        for (unsigned long i = 0; i < n; i++) {
            oldEnd -= 8;
            front -= 8;
            if (front) {
                ((unsigned long*)front)[0] = ((unsigned long*)oldEnd)[0];
                ((unsigned long*)front)[1] = ((unsigned long*)oldEnd)[1];
            }
            tmp.start = tmp.start - 1;
            tmp.size = tmp.size + 1;
        }
    }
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

// 0x803A845C: erase node z from the tree (relinking, the node is not freed); returns its in-order successor
// NONMATCHING: 69.7% the successor walk and the fixup branches are laid out in another order (same operations)
extern "C" TreeNode* fn_803A845C(TreeNode* z, TreeNode* root) {
    TreeNode* rt = root;
    TreeNode* y;
    if (z->right == 0) {
        TreeNode* c = z;
        for (;;) {
            y = (TreeNode*)(c->parent & ~1ul);
            if (c == y->left) break;
            c = y;
        }
    } else {
        y = z->right;
        while (y->left) y = y->left;
    }
    TreeNode* n = (z->left && z->right) ? y : z;
    TreeNode* x = n->left;
    if (x == 0) x = n->right;
    TreeNode* xp = (TreeNode*)(n->parent & ~1ul);
    if (x) x->parent = (unsigned long)xp | (x->parent & 1);
    unsigned long leftFlag;
    if (n == xp->left) {
        xp->left = x;
        leftFlag = 1;
    } else {
        xp->right = x;
        leftFlag = 0;
    }
    unsigned long nBlack = (n->parent & 1) == 0;
    if (n != z) {
        y->parent = (z->parent & ~1ul) | (y->parent & 1);
        TreeNode* zp = (TreeNode*)(y->parent & ~1ul);
        if (z == zp->left) zp->left = y;
        else zp->right = y;
        y->left = z->left;
        if (y->left) y->left->parent = (y->left->parent & 1) | (unsigned long)y;
        else xp = y;
        y->right = z->right;
        if (y->right) y->right->parent = (y->right->parent & 1) | (unsigned long)y;
        else xp = y;
        if (is_red(z)) y->parent |= 1;
        else y->parent &= ~1ul;
        if (root == z) rt = y;
    } else if (x == 0 && root == z) {
        nBlack = 0;
    }
    if (nBlack) {
        TreeNode* cur = x;
        while (cur != rt && (cur == 0 || !is_red(cur))) {
            if (leftFlag) {
                TreeNode* w = xp->right;
                if (is_red(w)) {
                    w->parent &= ~1ul;
                    xp->parent |= 1;
                    fn_803A8BA0(xp, &rt);
                    w = xp->right;
                }
                if ((w->left && is_red(w->left)) || (w->right && is_red(w->right))) {
                    if (!(w->right && is_red(w->right))) {
                        w->left->parent &= ~1ul;
                        w->parent |= 1;
                        fn_803A8C28(w, &rt);
                        w = xp->right;
                    }
                    if (is_red(xp)) w->parent |= 1;
                    else w->parent &= ~1ul;
                    xp->parent &= ~1ul;
                    w->right->parent &= ~1ul;
                    fn_803A8BA0(xp, &rt);
                    cur = rt;
                } else {
                    w->parent |= 1;
                    cur = xp;
                    xp = (TreeNode*)(xp->parent & ~1ul);
                    leftFlag = (xp->left == cur);
                }
            } else {
                TreeNode* w = xp->left;
                if (is_red(w)) {
                    w->parent &= ~1ul;
                    xp->parent |= 1;
                    fn_803A8C28(xp, &rt);
                    w = xp->left;
                }
                if ((w->left && is_red(w->left)) || (w->right && is_red(w->right))) {
                    if (!(w->left && is_red(w->left))) {
                        w->right->parent &= ~1ul;
                        w->parent |= 1;
                        fn_803A8BA0(w, &rt);
                        w = xp->left;
                    }
                    if (is_red(xp)) w->parent |= 1;
                    else w->parent &= ~1ul;
                    xp->parent &= ~1ul;
                    w->left->parent &= ~1ul;
                    fn_803A8C28(xp, &rt);
                    cur = rt;
                } else {
                    w->parent |= 1;
                    cur = xp;
                    xp = (TreeNode*)(xp->parent & ~1ul);
                    leftFlag = (xp->left == cur);
                }
            }
        }
        if (cur) cur->parent &= ~1ul;
    }
    return y;
}

// NONMATCHING: 73.8% the rebalance case bodies reload the parents in another order (same operations)
// 0x803A8994: insert rebalance of a red node x under root (root is a local copy, as in the original)
extern "C" void fn_803A8994(TreeNode* x, TreeNode* root) {
    TreeNode* rt = root;
    x->parent |= 1;
    while (x != rt && is_red(parent_of(x))) {
        TreeNode* p = (TreeNode*)(x->parent & ~1ul);
        TreeNode* gp = (TreeNode*)(p->parent & ~1ul);
        if (p == gp->left) {
            TreeNode* u = gp->right;
            if (u && is_red(u)) {
                p->parent &= ~1ul;
                u->parent &= ~1ul;
                gp->parent |= 1;
                x = gp;
            } else {
                if (x == p->right) {
                    x = p;
                    fn_803A8BA0(x, &rt);
                }
                parent_of(x)->parent &= ~1ul;
                gp = parent_of(parent_of(x));
                gp->parent |= 1;
                fn_803A8C28(gp, &rt);
            }
        } else {
            TreeNode* u = gp->left;
            if (u && is_red(u)) {
                p->parent &= ~1ul;
                u->parent &= ~1ul;
                gp->parent |= 1;
                x = gp;
            } else {
                if (x == p->left) {
                    x = p;
                    fn_803A8C28(x, &rt);
                }
                parent_of(x)->parent &= ~1ul;
                gp = parent_of(parent_of(x));
                gp->parent |= 1;
                fn_803A8BA0(gp, &rt);
            }
        }
    }
    rt->parent &= ~1ul;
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

// NONMATCHING: 97.9% fprintf argument evaluation order (message address is computed first in the original)
// 0x803A8D30: allocate n elements of 8 bytes (fprintf + abort on overflow); the third argument is not used
extern "C" void fn_803A8D30(Vec* out, unsigned long n, unsigned char* flag) {
    if (n > 0x1FFFFFFF) {
        const char* msg = lbl_80498C88 + 0x1A;
        fprintf((void*)(__files + 0xA0), msg);
        abort();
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
