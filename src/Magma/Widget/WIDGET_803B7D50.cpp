// Magma widget packet D0644 (speed mode = default "magma" profile, no extra header).
// Accessors and id getters, QueryInterface-style id tests, single-word copies, two destructors that release
// a member, and the in-order iterator search over the entry tree (fn_803B8120).

struct MNode { MNode* left; MNode* right; unsigned long parent; unsigned long code; unsigned long v10; };
struct MIt { char* tree; MNode* node; };          // iterator: end sentinel is tree + 4

extern unsigned long lbl_80551058, lbl_80550FF8, lbl_805510E0, lbl_80550FC0, lbl_80550FA8;
extern char lbl_80540F08[0x18];                    // static descriptor object (returned by address)
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook (called through a pointer)

extern "C" {
void* fn_803A763C(void* self);                     // tail-call target of the +4 accessors
void* fn_803B868C(void* a, void* b);
void* fn_803B8768(void* a);
void fn_803B8784(void* a, void* b, void* c);
void fn_803B8948(void* self);                      // base constructor (copy of the first word)
void fn_803B8960(void* self);                      // base constructor (copy of the first word)
void fn_803B8978(MIt* it, void* tree, long mode);  // iterator start
void fn_803B8990(void* self, void* member);        // member release
void fn_803B9374(void* self, void* member);        // member release
void fn_803B9DE8(MIt* it, long flag);              // iterator action on a matching entry
void fn_802A5A10(void* p);                         // operator delete
void* fn_803B80BC(void* self, short del);          // deleting destructor
}

// 0x803B7D50: clear the first word
extern "C" void fn_803B7D50(void** self) { *self = 0; }

// 0x803B7D5C: release the object at +0 (base destructor, then the Magma delete hook), clear the word
extern "C" void fn_803B7D5C(void** self) {
    void* p = *self;
    if (p) {
        if (p) if (p) if (p) if (p) if (p) fn_803B80BC(p, 0);
        if (p) lbl_8054DA1C(p);
    }
    *self = 0;
}

// 0x803B7DD8: clear the first word
extern "C" void fn_803B7DD8(void** self) { *self = 0; }

// 0x803B7DE4: address of the field at +0xC of the object at +4
extern "C" void* fn_803B7DE4(void* self) { return (char*)*(void**)((char*)self + 4) + 0xc; }

// 0x803B7DF0: tail call with the +4 sub-object
extern "C" void* fn_803B7DF0(void* self) { return fn_803A763C((char*)self + 4); }

// 0x803B7DF8: word at +0x10 of the object at +4
extern "C" void* fn_803B7DF8(void* self) { return *(void**)(*(char**)((char*)self + 4) + 0x10); }

// 0x803B7E04: iterator at its end (no tree, or node == tree + 4)
// NONMATCHING: 99.1% compare operand order (cmplw r0,r4 in the target)
extern "C" unsigned long fn_803B7E04(MIt* it) {
    unsigned long r = 1;
    char* p = it->tree;
    if (p != 0) {
        p += 4;
        if (p != (char*)it->node) r = 0;
    }
    return r;
}

// 0x803B7E30: copy the first word of src, then the base constructor fn_803B8948
extern "C" void* fn_803B7E30(void* self, void** src) {
    *(void**)self = *src;
    fn_803B8948(self);
    return self;
}

// 0x803B7E68: address of the field at +0xC of the object at +4 (same as fn_803B7DE4)
extern "C" void* fn_803B7E68(void* self) { return (char*)*(void**)((char*)self + 4) + 0xc; }

// 0x803B7E74: tail call with the +4 sub-object (same as fn_803B7DF0)
extern "C" void* fn_803B7E74(void* self) { return fn_803A763C((char*)self + 4); }

// 0x803B7E7C: store the word at +0x10 of the object at +4 of src
extern "C" void fn_803B7E7C(void** dst, char* src) { *dst = *(void**)(*(char**)(src + 4) + 0x10); }

// 0x803B7E8C: iterator at its end (same test as fn_803B7E04)
// NONMATCHING: 97.3% register assignment (result in r4 in the target)
extern "C" unsigned long fn_803B7E8C(MIt* it) {
    unsigned long r = 1;
    if (it->tree != 0) {
        char* end = it->tree + 4;
        if ((char*)it->node != end) r = 0;
    }
    return r;
}

// 0x803B7EB8: copy the first word of src, then the base constructor fn_803B8960
extern "C" void* fn_803B7EB8(void* self, void** src) {
    *(void**)self = *src;
    fn_803B8960(self);
    return self;
}

// 0x803B7EF0: tail call with the +4 sub-objects of both arguments
extern "C" void* fn_803B7EF0(void* self, void* src) { return fn_803B868C((char*)self + 4, (char*)src + 4); }

// 0x803B7EFC: tail call with the +4 sub-object
extern "C" void* fn_803B7EFC(void* self) { return fn_803B8768((char*)self + 4); }

// 0x803B7F04: release the member at +4 (base destructor, then the Magma delete hook), clear it
extern "C" void fn_803B7F04(void* self) {
    void* p = *(void**)((char*)self + 4);
    if (p) {
        if (p) if (p) if (p) if (p) if (p) fn_803B80BC(p, 0);
        if (p) lbl_8054DA1C(p);
    }
    *(void**)((char*)self + 4) = 0;
}

// 0x803B7F80: copy the word at *v into a local and pass its address with the +4 sub-object
extern "C" void fn_803B7F80(void* self, void* a, void** v) {
    void* tmp = *v;
    fn_803B8784((char*)self + 4, a, &tmp);
}

// 0x803B7FB0: address of the static descriptor
extern "C" void* fn_803B7FB0() { return lbl_80540F08; }

// 0x803B7FBC: address of the static descriptor (same as fn_803B7FB0)
extern "C" void* fn_803B7FBC() { return lbl_80540F08; }

// 0x803B7FC8: class id
extern "C" unsigned long fn_803B7FC8() { return lbl_80551058; }

// 0x803B7FD0: QueryInterface by class id (this or 0)
extern "C" void* fn_803B7FD0(void* self, unsigned long id) {
    if (id == lbl_80551058) return self;
    if (id == lbl_80550FF8) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803B8014: QueryInterface by class id (same as fn_803B7FD0)
extern "C" void* fn_803B8014(void* self, unsigned long id) {
    if (id == lbl_80551058) return self;
    if (id == lbl_80550FF8) return self;
    if (id == lbl_805510E0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803B8058: scalar deleting destructor of the object with a member at +4
extern "C" void* fn_803B8058(void* self, short del) {
    if (self) {
        void* m = *(void**)((char*)self + 4);
        if (m) fn_803B8990(self, m);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803B80BC: scalar deleting destructor of the object with a member at +4 (member released by fn_803B9374)
extern "C" void* fn_803B80BC(void* self, short del) {
    if (self) {
        void* m = *(void**)((char*)self + 4);
        if (m) fn_803B9374(self, m);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// NONMATCHING: 90.3% register choice for hit/code (target: hit in r4, code in r5) and a reload of it.node before ->right
// 0x803B8120: walk the in-order entries from the tree root; entries whose code matches `kind` (code < 0x28,
// code % 5 == kind) are passed to fn_803B9DE8 when `mode` allows, the others are skipped
extern "C" void fn_803B8120(void* self, long kind, long mode) {
    MIt it;
    fn_803B8978(&it, *(void**)self, mode);
    while (fn_803B7E8C(&it) == 0) {
        unsigned long hit = 0;
        unsigned long code = it.node->code;
        if (kind == (long)(code % 5)) {
            unsigned char t;
            if (code >= 0x28) t = 0xFF;
            else t = (unsigned char)(code / 5);
            if (t != 0xFF) hit = 1;
        }
        if (hit && (mode == 0 || (mode == 1 && it.node->v10 == 0))) {
            fn_803B9DE8(&it, 1);
        } else {
            if (it.node->right) {
                MNode* r = it.node->right;
                while (r->left) r = r->left;
                it.node = r;
            } else {
                MNode* p;
                for (;;) {
                    p = (MNode*)(it.node->parent & ~1UL);
                    if (it.node == p->left) break;
                    it.node = p;
                }
                it.node = p;
            }
        }
    }
}
