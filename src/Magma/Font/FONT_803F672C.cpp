// Magma "MGM:Font" packet D0718 (0x803F672C-0x803F6CC4). Speed mode = default "magma" profile.
// Virtual slot n of an object sits at vtable offset 8+4n (CodeWarrior vtable: 2 header words before the slots).
// The two 7-register loops (fn_803F68A4 / fn_803F6AC0) save r25-r31 with _savegpr_25 (lmw off), like ACTION_8039FF94.cpp.
#pragma use_lmw_stmw off

extern "C" {
void* fn_80400B98(void* pool);                                  // pool allocator (pool object as argument)
void fn_803AD1AC(void* vec, void** node, unsigned char* flag);  // vector grow/insert helper (out of line)
}

extern void* (*lbl_8054DA18)(unsigned long size, long flags);   // Magma new hook (called through a pointer)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_8049CD14[], lbl_8049CBD8[], lbl_8049CBA4[], lbl_8049CB70[];   // vtables
extern char lbl_805490F8[], lbl_805490E0[], lbl_805490C8[];     // static objects (addresses returned)

struct Pool28 { char pad[8]; unsigned char flag; char rest[0x1C - 9]; };   // pool object (flag at +8)
extern Pool28 lbl_80549144, lbl_80548EEC, lbl_80548EC4, lbl_80548E9C;

extern unsigned short lbl_8055128E;                             // 2-byte value stored at +8 of a factory object
extern unsigned long lbl_8054EEA0, lbl_80551278, lbl_80551274; // 4-byte values stored at +8

struct RefNode {                                                // refcounted node: vptr, rc at +4, index at +8
    virtual void v0(long del);                                  // slot 0 (offset 8): scalar deleting destructor
    long rc;
    unsigned long idx;
};
struct Vec { RefNode** data; unsigned long size; unsigned long cap; };

// 0x803F672C: zero a 12-byte vector header (default constructor)
extern "C" void fn_803F672C(unsigned long* p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
}

// 0x803F6740: class-id getter (returns 0)
extern "C" void* fn_803F6740() { return 0; }

// 0x803F6748: factory - node from the pool (or the new hook), vtable chain, 2-byte value at +8; returns it or 0
extern "C" void* fn_803F6748() {
    void* obj;
    if (lbl_80549144.flag) obj = fn_80400B98(&lbl_80549144);
    else obj = lbl_8054DA18(12, 0);
    if (obj) {
        *(void**)obj = (void*)lbl_80497488;
        *(unsigned long*)((char*)obj + 4) = 0;
        *(void**)obj = (void*)lbl_8049C9E0;
        *(void**)obj = (void*)lbl_8049CD14;
        *(unsigned short*)((char*)obj + 8) = lbl_8055128E;
    }
    return obj;
}

// 0x803F67D0: address of a static object
extern "C" void* fn_803F67D0() { return lbl_805490F8; }

// 0x803F67DC: address of the same static object
extern "C" void* fn_803F67DC() { return lbl_805490F8; }

// 0x803F67E8: zero a 12-byte vector header (default constructor)
extern "C" void fn_803F67E8(unsigned long* p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
}

// 0x803F67FC: class-id getter (returns 0)
extern "C" void* fn_803F67FC() { return 0; }

// 0x803F6804: factory - node from the pool (or the new hook), vtable chain, 4-byte value at +8; returns it or 0
extern "C" void* fn_803F6804() {
    void* obj;
    if (lbl_80548EEC.flag) obj = fn_80400B98(&lbl_80548EEC);
    else obj = lbl_8054DA18(12, 0);
    if (obj) {
        *(void**)obj = (void*)lbl_80497488;
        *(unsigned long*)((char*)obj + 4) = 0;
        *(void**)obj = (void*)lbl_8049C9E0;
        *(void**)obj = (void*)lbl_8049CBD8;
        *(unsigned long*)((char*)obj + 8) = lbl_8054EEA0;
    }
    return obj;
}

// 0x803F688C / 0x803F6898: address of a static object
extern "C" void* fn_803F688C() { return lbl_805490E0; }
extern "C" void* fn_803F6898() { return lbl_805490E0; }

// 0x803F68A4: fills a vector with six refcounted nodes (index 0..5)
extern "C" void fn_803F68A4(Vec* self) {
    self->data = 0;
    self->size = 0;
    self->cap = 0;
    for (long i = 0; i < 6; i++) {
        RefNode* node;
        if (lbl_80548EC4.flag) node = (RefNode*)fn_80400B98(&lbl_80548EC4);
        else node = (RefNode*)lbl_8054DA18(12, 0);
        if (node) {
            *(void**)node = (void*)lbl_80497488;
            node->rc = 0;
            *(void**)node = (void*)lbl_8049C9E0;
            *(void**)node = (void*)lbl_8049CBA4;
            node->idx = i;
        }
        RefNode* slot = node;
        if (slot) slot->rc++;
        if (self->size < self->cap) {
            RefNode** p = self->data + self->size;
            if (p) {
                *p = slot;
                RefNode* q = *p;
                if (q) q->rc++;
            }
            self->size++;
        } else {
            unsigned char flag = 0;
            fn_803AD1AC(self, (void**)&slot, &flag);
        }
        if (slot) {
            if (slot->rc <= 1) {
                if (slot) slot->v0(1);
            } else {
                slot->rc--;
            }
        }
    }
}

// 0x803F6A18: class-id getter (returns 1)
extern "C" long fn_803F6A18() { return 1; }

// 0x803F6A20: factory - node from the pool (or the new hook), vtable chain, 4-byte value at +8; returns it or 0
extern "C" void* fn_803F6A20() {
    void* obj;
    if (lbl_80548EC4.flag) obj = fn_80400B98(&lbl_80548EC4);
    else obj = lbl_8054DA18(12, 0);
    if (obj) {
        *(void**)obj = (void*)lbl_80497488;
        *(unsigned long*)((char*)obj + 4) = 0;
        *(void**)obj = (void*)lbl_8049C9E0;
        *(void**)obj = (void*)lbl_8049CBA4;
        *(unsigned long*)((char*)obj + 8) = lbl_80551278;
    }
    return obj;
}

// 0x803F6AA8 / 0x803F6AB4: address of a static object
extern "C" void* fn_803F6AA8() { return lbl_805490C8; }
extern "C" void* fn_803F6AB4() { return lbl_805490C8; }

// 0x803F6AC0: fills a vector with twelve refcounted nodes (index 0..11)
extern "C" void fn_803F6AC0(Vec* self) {
    self->data = 0;
    self->size = 0;
    self->cap = 0;
    for (long i = 0; i < 12; i++) {
        RefNode* node;
        if (lbl_80548E9C.flag) node = (RefNode*)fn_80400B98(&lbl_80548E9C);
        else node = (RefNode*)lbl_8054DA18(12, 0);
        if (node) {
            *(void**)node = (void*)lbl_80497488;
            node->rc = 0;
            *(void**)node = (void*)lbl_8049C9E0;
            *(void**)node = (void*)lbl_8049CB70;
            node->idx = i;
        }
        RefNode* slot = node;
        if (slot) slot->rc++;
        if (self->size < self->cap) {
            RefNode** p = self->data + self->size;
            if (p) {
                *p = slot;
                RefNode* q = *p;
                if (q) q->rc++;
            }
            self->size++;
        } else {
            unsigned char flag = 0;
            fn_803AD1AC(self, (void**)&slot, &flag);
        }
        if (slot) {
            if (slot->rc <= 1) {
                if (slot) slot->v0(1);
            } else {
                slot->rc--;
            }
        }
    }
}

// 0x803F6C34: class-id getter (returns 1)
extern "C" long fn_803F6C34() { return 1; }

// 0x803F6C3C: factory - node from the pool (or the new hook), vtable chain, 4-byte value at +8; returns it or 0
extern "C" void* fn_803F6C3C() {
    void* obj;
    if (lbl_80548E9C.flag) obj = fn_80400B98(&lbl_80548E9C);
    else obj = lbl_8054DA18(12, 0);
    if (obj) {
        *(void**)obj = (void*)lbl_80497488;
        *(unsigned long*)((char*)obj + 4) = 0;
        *(void**)obj = (void*)lbl_8049C9E0;
        *(void**)obj = (void*)lbl_8049CB70;
        *(unsigned long*)((char*)obj + 8) = lbl_80551274;
    }
    return obj;
}
