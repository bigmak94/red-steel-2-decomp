// Magma std::map<unsigned long, void*> helpers (packet D0645, 0x803B8280-0x803B917C), speed mode (default "magma" profile).
// Tree object: hdr0 +0, root +4 (end() = &root, i.e. object+4), hdr8 +8 (0x0C variant) or hdr12 +0xC (0x10 variant).
// Node (0x14 bytes): left +0, right +4, up +8, key +0xC (pair first), value +0x10 (pair second).

struct MgmNode { MgmNode* l; MgmNode* r; MgmNode* up; unsigned long key; void* value; };
struct MgmTree { MgmNode* hdr0; MgmNode* root; MgmNode* hdr8; MgmNode* hdr12; };
struct MgmPair { unsigned long key; void* value; };
struct MgmCursor { MgmNode* node; void* aux; };

extern void* (*lbl_8054DA18)(unsigned long size, unsigned long flags);   // Magma allocator hook
extern void (*lbl_8054DA1C)(void*);                                     // Magma delete hook
extern long lbl_8054D8DC;                                               // default mapped value (0)

extern "C" {
void fn_802A5A10(void* p);                                              // operator delete
void fn_803B7CD4(void** p);                                             // destroy the map at *p, then *p = 0
void fn_803B7D5C(void** p);                                             // member release of the map at *p
void fn_803B82FC(MgmNode** out, MgmTree* t, unsigned long* key);
void fn_803B92A8(MgmNode** out, MgmTree* t, MgmNode** node);
MgmNode* fn_803B837C(MgmTree* t, unsigned long* key, MgmNode* n, MgmNode* res);
MgmPair* fn_803B843C(MgmTree* t, unsigned long* key);
MgmNode* fn_803B84CC(MgmTree* t, unsigned long* key, MgmNode** out, unsigned char* a, unsigned char* b);
void fn_803B852C(MgmTree* t);
void fn_803B8750(MgmTree* t);
MgmPair* fn_803B8814(MgmTree* t, unsigned long* key);
MgmNode* fn_803B88A4(MgmTree* t, unsigned long* key, MgmNode** out, unsigned char* a, unsigned char* b);
MgmNode* fn_803B9180(MgmTree* t, MgmNode* y, unsigned char a, unsigned char b, MgmPair* p);
MgmNode* fn_803B9C24(MgmTree* t, MgmNode* y, unsigned char a, unsigned char b, MgmPair* p);
void fn_803B9D4C(MgmTree* t);
void fn_803B9D98(MgmTree* t);
void fn_803B917C(void* self);                                           // empty (blr), next packet
void fn_803B9158(void* p);
void fn_803B915C(void* self);
void fn_803B9160(void* self, MgmNode* node, long flag);
void* fn_803B9170(char* self);
void fn_803B9178(void* p);
void fn_803B8990(MgmTree* self, MgmNode* n);
}

// 0x803B8280: erase(key) from the map held in *h
extern "C" void fn_803B8280(MgmTree** h, unsigned long* key) {
    if (*h) {
        MgmNode* found;
        MgmNode* out;
        fn_803B82FC(&found, *h, key);
        if (found != (MgmNode*)&(*h)->root) {
            MgmNode* node = found;
            fn_803B92A8(&out, *h, &node);
        }
        if ((*h)->hdr0 == 0) fn_803B7CD4((void**)h);
    }
}

// 0x803B82FC: find(key): *out = the node with that key, or end()
extern "C" void fn_803B82FC(MgmNode** out, MgmTree* t, unsigned long* key) {
    MgmNode* it = fn_803B837C(t, key, t->root, (MgmNode*)&t->root);
    if (it == (MgmNode*)&t->root || *key < it->key) *out = (MgmNode*)&t->root;
    else *out = it;
}

// NONMATCHING: 92.3% branch layout (target loops with blt to the right-hand step, one extra nop)
// 0x803B837C: lower_bound(key) in the subtree n (res = the default result)
extern "C" MgmNode* fn_803B837C(MgmTree* t, unsigned long* key, MgmNode* n, MgmNode* res) {
    while (n) {
        if (n->key >= *key) {
            res = n;
            n = n->l;
        } else {
            n = n->r;
        }
    }
    return res;
}

// 0x803B83B0: (*h)[key] = value, creating the map (0x0C bytes) if needed
extern "C" void fn_803B83B0(MgmTree** h, unsigned long* key, long value) {
    if (*h == 0) {
        MgmTree* t = (MgmTree*)lbl_8054DA18(0x0C, 0);
        if (t) fn_803B852C(t);
        *h = t;
    }
    MgmPair* p = fn_803B843C(*h, key);
    p->value = (void*)value;
}

// NONMATCHING: 96.9% register/branch layout of the found path
// 0x803B843C: operator[] (inserts the key with value lbl_8054D8DC when missing); returns the pair
extern "C" MgmPair* fn_803B843C(MgmTree* t, unsigned long* key) {
    MgmNode* x;
    unsigned char a, b;
    MgmNode* y = fn_803B84CC(t, key, &x, &a, &b);
    if (x != 0) {
        MgmPair* pr = (MgmPair*)((char*)x + 0xC);
        if (pr->key >= *key) return pr;
    }
    MgmPair p;
    p.key = *key;
    p.value = (void*)lbl_8054D8DC;
    return (MgmPair*)((char*)fn_803B9180(t, y, a, b, &p) + 0xC);
}

// 0x803B84CC: insertion point for key: returns the parent y (or end), *out = last node with key <= node key,
// *a = went left at the last step, *b = the last step went left and no node matched
extern "C" MgmNode* fn_803B84CC(MgmTree* t, unsigned long* key, MgmNode** out, unsigned char* a, unsigned char* b) {
    *out = 0;
    MgmNode* y = (MgmNode*)&t->root;
    MgmNode* x = t->root;
    *a = 1;
    *b = 1;
    while (x) {
        y = x;
        if (*key < x->key) {
            x = x->l;
            *a = 1;
        } else {
            *out = x;
            x = x->r;
            *a = 0;
            *b = 0;
        }
    }
    return y;
}

// 0x803B852C: map init (12-byte object: end at +8)
extern "C" void fn_803B852C(MgmTree* t) {
    t->hdr0 = 0;
    t->root = 0;
    t->hdr8 = (MgmNode*)&t->root;
}

// NONMATCHING: 93.9% register allocation (the tree pointer is kept in other registers)
// 0x803B8544: find(key) in *h; on success *out = value and returns 1
extern "C" long fn_803B8544(MgmTree** h, unsigned long* key, long* out) {
    MgmTree* t = *h;
    if (t == 0) return 0;
    MgmNode* y = (MgmNode*)&t->root;
    MgmNode* x = t->root;
    while (x) {
        if (x->key >= *key) {
            y = x;
            x = x->l;
        } else {
            x = x->r;
        }
    }
    if (y == (MgmNode*)&t->root || *key < y->key) y = (MgmNode*)&t->root;
    if (y != (MgmNode*)&(*h)->root) {
        if (out) *out = (long)y->value;
        return 1;
    }
    return 0;
}

// NONMATCHING: 89.7% register allocation and loop layout (same search as 0x803B8544)
// 0x803B85DC: find(base + type*5) in *h, type 0xFF counts as 8
extern "C" long fn_803B85DC(MgmTree** h, unsigned char* typ, long base, long* out) {
    unsigned char tt = *typ;
    if (tt == 0xFF) tt = 8;
    unsigned long k = (unsigned long)base + tt * 5;
    MgmTree* t = *h;
    if (t == 0) return 0;
    MgmNode* y = (MgmNode*)&t->root;
    MgmNode* x = t->root;
    while (x) {
        if (x->key >= k) {
            y = x;
            x = x->l;
        } else {
            x = x->r;
        }
    }
    if (y == (MgmNode*)&t->root || k < y->key) y = (MgmNode*)&t->root;
    if (y != (MgmNode*)&t->root) {
        if (out) *out = (long)y->value;
        return 1;
    }
    return 0;
}

// NONMATCHING: 99.8% one branch placement
// 0x803B868C: (re)allocate or release the map in *h depending on the flag
extern "C" void** fn_803B868C(void** h, long* flag) {
    MgmTree* t = (MgmTree*)*h;
    if (t != 0 && *flag == 0) {
        fn_803B7D5C(h);
    } else if (t == 0 && *flag != 0) {
        MgmTree* n = (MgmTree*)lbl_8054DA18(0x10, 0);
        if (n) fn_803B8750(n);
        *h = n;
    } else if (t != 0) {
        fn_803B9D4C(t);
    }
    if (*flag != 0) fn_803B9D98((MgmTree*)*h);
    return h;
}

// 0x803B8768: first word of the map in *h (0 if none)
extern "C" MgmNode* fn_803B8768(MgmTree** h) {
    MgmTree* t = *h;
    if (t != 0) return t->hdr0;
    return 0;
}

// 0x803B8784: (*h)[key] = *valp, creating the map (0x10 bytes) if needed
extern "C" void fn_803B8784(MgmTree** h, unsigned long* key, void** valp) {
    if (*h == 0) {
        MgmTree* t = (MgmTree*)lbl_8054DA18(0x10, 0);
        if (t) fn_803B8750(t);
        *h = t;
    }
    MgmPair* p = fn_803B8814(*h, key);
    p->value = *valp;
}

// (0x803B8750 follows here: its callers 0x803B868C/0x803B8784 come first, so it stays out of line)
// 0x803B8750: map init (16-byte object: end at +0xC)
extern "C" void fn_803B8750(MgmTree* t) {
    t->hdr0 = 0;
    t->root = 0;
    t->hdr12 = (MgmNode*)&t->root;
}

// NONMATCHING: 95.0% register/branch layout of the found path (same as 0x803B843C)
// 0x803B8814: operator[] with value 0 (inserted when missing); returns the pair
extern "C" MgmPair* fn_803B8814(MgmTree* t, unsigned long* key) {
    MgmNode* x;
    unsigned char a, b;
    MgmNode* y = fn_803B88A4(t, key, &x, &a, &b);
    if (x != 0) {
        MgmPair* pr = (MgmPair*)((char*)x + 0xC);
        if (pr->key >= *key) return pr;
    }
    MgmPair p;
    p.key = *key;
    p.value = (void*)0;
    return (MgmPair*)((char*)fn_803B9C24(t, y, a, b, &p) + 0xC);
}

// 0x803B88A4: same search as 0x803B84CC (second instance)
extern "C" MgmNode* fn_803B88A4(MgmTree* t, unsigned long* key, MgmNode** out, unsigned char* a, unsigned char* b) {
    *out = 0;
    MgmNode* y = (MgmNode*)&t->root;
    MgmNode* x = t->root;
    *a = 1;
    *b = 1;
    while (x) {
        y = x;
        if (*key < x->key) {
            x = x->l;
            *a = 1;
        } else {
            *out = x;
            x = x->r;
            *a = 0;
            *b = 0;
        }
    }
    return y;
}

// 0x803B8904: deleting destructor of the map object
extern "C" MgmTree* fn_803B8904(MgmTree* t, short del) {
    if (t != 0) {
        if (del > 0) fn_802A5A10(t);
    }
    return t;
}

// 0x803B8948: cursor.aux = node->up (node = cursor.node)
extern "C" void fn_803B8948(MgmCursor* c) {
    MgmNode* n = c->node;
    if (n != 0) c->aux = n->up;
}

// 0x803B8960: cursor.aux = node->key
extern "C" void fn_803B8960(MgmCursor* c) {
    MgmNode* n = c->node;
    if (n != 0) c->aux = (void*)n->key;
}

// 0x803B8978: cursor.node = node; cursor.aux = node->up
extern "C" void fn_803B8978(MgmCursor* c, MgmNode* node) {
    c->node = node;
    if (node != 0) c->aux = node->up;
}

// 0x803B8990: destroy the subtrees below n (children first, each child deleted after its own subtree); n itself is kept
// NONMATCHING: 3.1% the original is a recursion unrolled ~3 levels by the compiler with out-of-line hook calls and
// two extra hook calls (915C/9158) at some levels; the tree-clear logic here is the same but the code shape is not
extern "C" void fn_803B8990(MgmTree* self, MgmNode* n) {
    MgmNode* c = n->l;
    if (c != 0) {
        fn_803B8990(self, c);
        fn_803B917C(self);
        fn_803B9178(&c->key);
        fn_803B9170((char*)self);
        fn_803B9160(self, c, 1);
    }
    c = n->r;
    if (c != 0) {
        fn_803B8990(self, c);
        fn_803B917C(self);
        fn_803B9178(&c->key);
        fn_803B9170((char*)self);
        fn_803B9160(self, c, 1);
    }
}

// 0x803B9158 / 0x803B915C / 0x803B9178 / 0x803B917C: empty hooks (blr)
extern "C" void fn_803B9158(void* p) {}
extern "C" void fn_803B915C(void* self) {}

// 0x803B9160: delete hook call (the second argument is the node; the flag is unused)
extern "C" void fn_803B9160(void* self, MgmNode* node, long flag) {
    lbl_8054DA1C(node);
}

// 0x803B9170: self + 4
extern "C" void* fn_803B9170(char* self) {
    return self + 4;
}

// 0x803B9178: empty hook (blr)
extern "C" void fn_803B9178(void* p) {}
