// Magma widget containers (packet D0614), speed mode (default "magma" profile).
// Layouts from the asm: map node {left 0, right 4, parent|color 8, key 0xC, value 0x10};
// vector body {data 0, size 4, cap 8}; pointer vector at +4 of the owner (fn_803A6C94/C2C) or
// 8-byte pair vector at +0x28 (fn_803A7398/74C0).

typedef unsigned char u8;

struct VB { void** data; unsigned long size; unsigned long cap; };
struct Pair { void* a; void* b; };
struct L28 { char pad[0x15]; u8 flag; char rest[2]; };
struct Collector { void* vptr; VB items; void* out; };   // 0x14 bytes (fn_803A6344 writes the word at +0x10)

// virtual interface used through pointers (slot 3 = deleting dtor, slot 8 = id getter, slot 20 = item callback)
struct WObj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(long del);
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual unsigned long v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(void* item);
};

extern "C" {
void fn_803A0DE0(void* self, short del);
void fn_803A0C0C(VB* body, void* val, u8* flag);
void fn_803A1D40(void* p);
void fn_803A6344(void* out, void* node);
void fn_803A6394(void* p, long n);
void fn_8041513C(void* out, void* in);
void fn_804151EC(void* a, unsigned long b, unsigned long c, void* d);
void fn_80415168(void* p, long n);
void* fn_803A7E80(void* self, void* node, u8 a, u8 b, void* pair);
void fn_803A7FA8(void* a, void* b, void* c);
void fn_803A7474(void* self, void* pair, void* flag);
void fn_803A7398(void* self, void* a, void* b);
void fn_803A7248(void* self, void* a, void* b);
void fn_803A8074(void* self, long a, void* b);
void fn_803A831C(void* self, long a);
void fn_803A83F4(void* a, void* b, void* c);
void fn_803ADFFC(void* a, void* b);
void fn_802A5A10(void* p);
void fn_803A763C(void** iter);
void fn_803A7690(void* tree, void* node);
void fn_803A7154(void* self, void* body, long del);
void fn_803A7090(void* self, unsigned long key, long del);
}
extern "C" void* fn_803A75C0(void* p, short del);
extern "C" void* fn_803A7410(void* p, short del);
extern "C" void* fn_803A705C(void* m, unsigned long* key, void* x, void* y);
extern "C" void* fn_803A6EF4(void* m, unsigned long* key, void** out1, u8* f6, u8* f7);
extern "C" void fn_803A6FDC(void** out, char* m, unsigned long* key);
extern "C" void* fn_803A6E64(char* m, unsigned long* key);

extern void (*lbl_8054DA1C)(void*);                // Magma delete hook
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma allocator hook
extern unsigned long lbl_8054D860;

// 0x803A6B24: empty container head {0, 0, &self->+4}
extern "C" void fn_803A6B24(char* p) {
    ((unsigned long*)p)[0] = 0;
    ((unsigned long*)p)[1] = 0;
    ((unsigned long*)p)[2] = (unsigned long)(p + 4);
}

// 0x803A6B3C: destructor of the container (members at +0x28, +0x1C, +0x10, +0x4), deleting when del > 0
extern "C" void* fn_803A6B3C(char* self, short del) {
    if (self) {
        if (self + 0x28) { if (self + 0x28) { if (self + 0x28) fn_803A75C0(self + 0x28, 0); } }
        if (self + 0x1c) { if (self + 0x1c) { if (self + 0x1c) { if (self + 0x1c) { if (self + 0x1c) fn_803A7410(self + 0x1c, 0); } } } }
        if (self + 0x10) { if (self + 0x10) { if (self + 0x10) { if (self + 0x10) { if (self + 0x10) fn_803A7410(self + 0x10, 0); } } } }
        if (self + 4) { if (self + 4) { if (self + 4) { if (self + 4) { if (self + 4) fn_803A0DE0(self + 4, 0); } } } }
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803A6C28: empty function
extern "C" void fn_803A6C28() {}

// 0x803A6C2C: push_back of a pointer into the vector at +4 (grow through fn_803A0C0C)
extern "C" void fn_803A6C2C(char* self, void* val) {
    unsigned long size = ((unsigned long*)self)[2];
    unsigned long cap = ((unsigned long*)self)[3];
    if (size < cap) {
        unsigned long n = size + 1;
        ((unsigned long*)self)[2] = n;
        void** data = *(void***)(self + 4);
        unsigned long idx = n - 1;
        data[idx] = val;
    } else {
        unsigned char flag = 0;
        fn_803A0C0C((VB*)(self + 4), &val, &flag);
    }
}

// 0x803A6C94: closes the pending group: the items of the pointer vector at +4 become a new vector `group` (each item goes
// through a collector / walker pair built on the stack), the "pending" bit 0x40 of every item is cleared, the group is stored in
// the map at +0x1C (a5 != 0, key = word +8 of the first item) or at +0x10 (key a4), and the pending vector is emptied
// NONMATCHING: 95.3% stmw instead of _savegpr, two registers swapped (item iterator / &one), flag cleared with a mask (the
// original has a bit-field; the mask is independent of the compiler's bit order); logic verified
struct ItemA6C94 { char p0[8]; unsigned long id; unsigned long w0c; char p10[8]; u8 flags; };   // flags: 0x40 = pending
struct ItemIter {
    void** p;
    ItemIter(void** q) : p(q) {}
    bool operator!=(const ItemIter& o) const { return p != o.p; }
    void* operator*() { return *p; }
    ItemIter& operator++() { ++p; return *this; }
};
extern "C" void fn_803A6C94(char* self, unsigned long a4, unsigned long a5) {
    VB* group = (VB*)lbl_8054DA18(sizeof(VB), 0);
    if (group) fn_803A1D40(group);
    VB* v = (VB*)(self + 4);
    for (ItemIter i(v->data); i != ItemIter(v->data + v->size); ++i) {
        Collector collector;
        L28 walker;
        VB one;
        void* item = *i;
        unsigned long w0c = ((ItemA6C94*)item)->w0c;
        unsigned long id = ((ItemA6C94*)item)->id;
        fn_803A6344(&collector, group);
        fn_8041513C(&walker, &collector);
        walker.flag = (((ItemA6C94*)item)->flags >> 5) & 1;
        fn_803A1D40(&one);
        if (one.size < one.cap) {
            one.size = one.size + 1;
            one.data[one.size - 1] = item;
        } else {
            u8 tag = 0;
            fn_803A0C0C(&one, &item, &tag);
        }
        fn_804151EC(&walker, w0c, id, &one);
        VB* po = &one;
        if (po) { if (po) { if (po) { if (po) { if (po) fn_803A0DE0(po, 0); } } } }
        fn_80415168(&walker, -1);
        fn_803A6394(&collector, -1);
    }
    for (void** c = v->data; c != v->data + v->size; c++) {
        ((ItemA6C94*)*c)->flags &= 0xBF;
    }
    if (a5) {
        unsigned long key = ((ItemA6C94*)v->data[0])->id;
        ((void**)fn_803A6E64(self + 0x1c, &key))[1] = group;
    } else {
        ((void**)fn_803A6E64(self + 0x10, &a4))[1] = group;
    }
    { long t = v->size; v->size = t - v->size; }
}

// 0x803A6E64: map insert-or-find returning the value slot (node + 0xC)
extern "C" void* fn_803A6E64(char* m, unsigned long* key) {
    void* out1;
    u8 f6, f7;
    unsigned long pair[2];
    void* y = fn_803A6EF4(m, key, &out1, &f6, &f7);
    unsigned long* result;
    if (out1 == 0 || *(result = (unsigned long*)out1 + 3) < *key) {
        pair[0] = *key;
        pair[1] = lbl_8054D860;
        result = (unsigned long*)fn_803A7E80(m, y, f6, f7, pair) + 3;
    }
    return result;
}

// 0x803A6EF4: lower_bound walk; returns the last node visited (or the header m+4)
#pragma push
#pragma opt_common_subs off
extern "C" void* fn_803A6EF4(void* m, unsigned long* key, void** out1, u8* f6, u8* f7) {
    *out1 = 0;
    void* y = (char*)m + 4;
    void* x = ((void**)m)[1];
    *f6 = 1;
    *f7 = 1;
    while (x) {
        y = x;
        if (*key < ((unsigned long*)x)[3]) {
            x = ((void**)x)[0];
            *f6 = 1;
        } else {
            *out1 = x;
            x = ((void**)x)[1];
            *f6 = 0;
            *f7 = 0;
        }
    }
    return y;
}
#pragma pop

// 0x803A6F54: erase by key
extern "C" void fn_803A6F54(char* self, unsigned long key) {
    void* iter;
    void* next;
    void* current;
    unsigned long searchKey = key;
    fn_803A6FDC(&iter, self + 0x10, &searchKey);
    void* it = iter;
    if (it != self + 0x14) {
        fn_803A7154(self, ((void**)it)[4], 0);
        current = it;
        fn_803A7FA8(&next, self + 0x10, &current);
    }
    fn_803A7090(self, searchKey, 0);
}

// 0x803A6FDC: find(key) -> node or the end sentinel m+4
extern "C" void fn_803A6FDC(void** out, char* m, unsigned long* key) {
    void* y = fn_803A705C(m, key, ((void**)m)[1], m + 4);
    if (y == m + 4 || *key < ((unsigned long*)y)[3]) *out = m + 4;
    else *out = y;
}

// 0x803A705C: lower_bound on a tree (root x, header y)
#pragma push
#pragma optimize_for_size on
extern "C" void* fn_803A705C(void* m, unsigned long* key, void* x, void* y) {
    while (x) {
        if (((unsigned long*)x)[3] >= *key) {
            y = x;
            x = ((void**)x)[0];
        } else {
            x = ((void**)x)[1];
        }
    }
    return y;
}
#pragma pop

// 0x803A7090: erase every item whose id (virtual slot 8) equals key
// NONMATCHING: 97.1% not analysed further
extern "C" void fn_803A7090(void* selfv, unsigned long key, long del) {
    char* self = (char*)selfv;
    void* local10 = ((void**)self)[9];
    while (local10 != self + 0x20) {
        WObj* obj = (WObj*)((void**)local10)[3];
        if (obj->v8() == key) {
            fn_803A7154(self, ((void**)local10)[4], del);
            void* local8 = local10;
            void* local0c;
            fn_803A7FA8(&local0c, self + 0x1c, &local8);
            local10 = ((void**)self)[9];
        } else {
            fn_803A763C(&local10);
        }
    }
}

// 0x803A7154: destroy the items of a body {data, size}: re-added with fn_803A7398 (del) or fn_803A7248, then the body
extern "C" void fn_803A7154(void* self, void* bodyv, long delv) {
    void** body = (void**)bodyv;
    long del = delv;
    void** cur = (void**)body[0];
    for (; cur != (void**)body[0] + ((unsigned long*)body)[1]; cur++) {
        if (del) fn_803A7398(self, ((void**)*cur)[0], ((void**)*cur)[1]);
        else fn_803A7248(self, ((void**)*cur)[0], ((void**)*cur)[1]);
        if (*cur) lbl_8054DA1C(*cur);
    }
    if (body) {
        if (body) { if (body) { if (body) { if (body) fn_803A0DE0(body, 0); } } }
        if (body) lbl_8054DA1C(body);
    }
}

// 0x803A7248: collect the items of q (data +0x24, count +0x28) that do not have bit 0x80 of +0x2E into a temp vector,
// call q's virtual slot 20 on each, then q's delete (slot 3, del 1)
// NONMATCHING: 91.6% original saves r26-r31 with _savegpr_26 (here stmw) and keeps x-x for the size store
extern "C" void fn_803A7248(void* selfv, void* p, void* qv) {
    char* q = (char*)qv;
    VB local10;
    void* local0c;
    u8 local8;
    fn_803A1D40(&local10);
    long count = ((long*)q)[0x28 / 4];
    for (long k = 0; k < count; k++) {
        local0c = ((void**)*(void***)(q + 0x24))[k];
        if (!((((u8*)local0c)[0x2e] >> 7) & 1)) {
            if (local10.size < local10.cap) {
                local10.size = local10.size + 1;
                local10.data[local10.size - 1] = local0c;
            } else {
                local8 = 0;
                fn_803A0C0C(&local10, &local0c, &local8);
            }
        }
    }
    for (void** cur = local10.data; cur != local10.data + local10.size; cur++) {
        ((WObj*)q)->v20(*cur);
    }
    fn_803ADFFC(p, q);
    if (q) ((WObj*)q)->v3(1);
    { unsigned long t = local10.size; local10.size = t - t; }
    VB* pl = &local10;
    if (pl) { if (pl) { if (pl) { if (pl) fn_803A0DE0(pl, 0); } } }
}

// 0x803A7398: push_back of the pair (a, b) into the 8-byte entry vector at +0x28 (grow through fn_803A7474)
// NONMATCHING: 92.6% not analysed further
extern "C" void fn_803A7398(void* selfv, void* a, void* b) {
    char* self = (char*)selfv;
    Pair pr;
    pr.a = a;
    pr.b = b;
    VB* v = (VB*)(self + 0x28);
    if (v->size < v->cap) {
        v->size = v->size + 1;
        Pair* d = (Pair*)v->data + (v->size - 1);
        d->a = pr.a;
        d->b = pr.b;
    } else {
        u8 flag = 0;
        fn_803A7474(v, &pr, &flag);
    }
}

// 0x803A7410: destructor of a tree-like member (frees the tree when non-empty), deleting when del > 0
extern "C" void* fn_803A7410(void* self, short del) {
    if (self) {
        void* root = ((void**)self)[1];
        if (root) fn_803A7690(self, root);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803A7474: grow helper: reserve through fn_803A831C, then insert the pair through fn_803A8074
extern "C" void fn_803A7474(void* self, void* pair, void* flag) {
    fn_803A831C(self, 1);
    fn_803A8074(self, 1, pair);
}

// 0x803A74C0: rebuild the 8-byte pair vector at self: copy into a new buffer (fn_803A83F4), then swap and free
#pragma push
#pragma function_align 4
extern "C" void fn_803A74C0(void* selfv, void* x) {
    VB* me = (VB*)selfv;
    VB t;
    t.data = 0;
    t.size = 0;
    t.cap = 0;
    u8 flag = 0;
    fn_803A83F4(&t, x, &flag);
    Pair *se, *d, *s;
    s = (Pair*)me->data;
    se = s + me->size;
    d = (Pair*)t.data + t.size;
    while (s < se) {
        if (d) {
            d->a = s->a;
            d->b = s->b;
        }
        s++;
        d++;
        t.size = t.size + 1;
    }
    me->size = 0;
    unsigned long oc = me->cap;
    me->cap = t.cap;
    t.cap = oc;
    void** od = me->data;
    me->data = t.data;
    t.data = od;
    me->size = t.size;
    t.size = 0;
    if (t.data) {
        t.size = 0;
        lbl_8054DA1C(t.data);
    }
}
#pragma pop

// 0x803A75C0: clear a tree-like member: frees its data (hook) and the object when del > 0
extern "C" void* fn_803A75C0(void* self, short del) {
    if (self) {
        void* d = ((void**)self)[0];
        if (d) {
            long count = ((unsigned long*)self)[1];
            ((unsigned long*)self)[1] = count - ((unsigned long*)self)[1];
            lbl_8054DA1C(d);
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803A763C: tree iterator increment (in-order successor, the parent bit is in the low bit of +8)
#pragma push
#pragma optimize_for_size on
extern "C" void fn_803A763C(void** it) {
    void* n = *it;
    void* r = ((void**)n)[1];
    if (r) {
        n = r;
        while (((void**)n)[0]) n = ((void**)n)[0];
        *it = n;
    } else {
        void* p;
        while (*it != ((void**)(p = (void*)(((unsigned long)((void**)*it)[2]) & ~1ul)))[0]) {
            *it = p;
        }
        *it = p;
    }
}
#pragma pop

// ---- 0x803A7690: std::map subtree erase (the pair value has no destructor to run) ----------------------------------------
// Same function as fn_803B9374 (WIDGET_803B917C.cpp): the compiler inlines the recursion four levels deep and runs out of its
// inline budget one step earlier at each deeper level, so the deepest levels show the raw helper calls. The helpers belong to
// the next address range (strong copies in WIDGET_803A7E58.cpp); these inline (weak) copies must come BEFORE the erase function.
// NONMATCHING: 99.4% only stmw/lmw instead of _savegpr_26/_restgpr_26; logic verified
struct TreeNode { TreeNode* left; TreeNode* right; unsigned long parent; Pair value; };
extern "C" inline void fn_803A7E58(void*) {}                              // empty allocator hook
extern "C" inline void* fn_803A7E5C(void* t) { return t; }                // value allocator (at offset 0)
extern "C" inline void fn_803A7E60(void* a, void* p, long) { fn_803A7E58(a); lbl_8054DA1C(p); }   // node deallocate
extern "C" inline void* fn_803A7E70(void* t) { return (char*)t + 4; }     // node allocator
extern "C" inline void fn_803A7E78(void*, Pair*) {}                       // destroy the value: nothing to do
extern "C" inline void* fn_803A7E7C(void* t) { return fn_803A7E5C(t); }

extern "C" void fn_803A7690(void* tree, void* nodev) {
    TreeNode* node = (TreeNode*)nodev;
    if (node->left) fn_803A7690(tree, node->left);
    if (node->right) fn_803A7690(tree, node->right);
    fn_803A7E78(fn_803A7E7C(tree), &node->value);
    fn_803A7E60(fn_803A7E70(tree), node, 1);
}
