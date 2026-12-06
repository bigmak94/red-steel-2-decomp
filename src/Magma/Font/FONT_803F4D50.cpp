// Magma "MGM:Font" node helpers, reference-holder assignment and two font class kits (packet D0716, 0x803F4D50-0x803F50E0).
// Speed mode = default "magma" profile (no extra header).

#define VFN(obj, off) (((void**)*(void**)(obj))[(off) / 4])   // virtual slot at byte offset `off` of the vtable

extern char lbl_80548EEC[0x1c];                    // allocator object (flag byte at +8)
extern char lbl_80548EC4[0x1c];                    // allocator object (flag byte at +8)
extern char lbl_80497488[0x20];                    // vtable (base)
extern char lbl_8049C9E0[0x20];                    // vtable (middle)
extern char lbl_8049CBD8[0x20];                    // vtable (class A)
extern char lbl_8049CBA4[0x20];                    // vtable (class B)
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook (size, flags)
extern void* lbl_80551240;                         // 4-byte global (id)
extern void* lbl_80551228;                         // 4-byte global (id)
extern void* lbl_8055123C;                         // 4-byte global (id)
extern void* lbl_80551238;                         // 4-byte global (id)

extern "C" {
void* fn_80400B98(void* alloc);                    // allocator: new
}

// 0x803F4D50: key test, returns (*key == self->+8)
extern "C" long fn_803F4D50(char* self, unsigned long* key) {
    unsigned long a = *(unsigned long*)(self + 8);
    return a == *key;
}

// 0x803F4D68: self->+8 = *src
extern "C" void fn_803F4D68(char* self, unsigned long* src) {
    *(unsigned long*)(self + 8) = *src;
}

// 0x803F4D74: address of the field at +8
extern "C" void* fn_803F4D74(char* self) { return self + 8; }

// 0x803F4D7C: 4-byte global
extern "C" void* fn_803F4D7C() { return lbl_80551240; }

// 0x803F4D84: empty (virtual slot)
extern "C" void fn_803F4D84() {}

// 0x803F4D88: reference holder assignment. Allocates a node (pooled or new hook), builds its vtable chain,
// copies src->+8 into it, stores it in *self and counts one more reference.
extern "C" void fn_803F4D88(void** self, char* src) {
    void* p;
    if (((unsigned char*)lbl_80548EEC)[8]) p = fn_80400B98(lbl_80548EEC);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        *(void**)p = lbl_80497488;
        *(unsigned long*)((char*)p + 4) = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_8049CBD8;
        *(unsigned long*)((char*)p + 8) = *(unsigned long*)(src + 8);
    }
    *self = p;
    if (p) {
        unsigned long c = *(unsigned long*)((char*)p + 4);
        *(unsigned long*)((char*)p + 4) = c + 1;
    }
}

// NONMATCHING: 92.8% the node copy (mr r3,r4) is hoisted above the null test; the original copies it inside the branch
// 0x803F4E40: id test on a node: calls slot 0x14 of node with lbl_80551240, then compares the +8 fields
extern "C" long fn_803F4E40(char* self, void* node) {
    char* r = node ? (char*)((void* (*)(void*, void*))VFN(node, 0x14))(node, lbl_80551240) : 0;
    if (r == 0) return 0;
    return *(unsigned long*)(r + 8) == *(unsigned long*)(self + 8);
}

// 0x803F4EB4: QueryInterface-like: self if id matches one of two globals, else 0
extern "C" void* fn_803F4EB4(void* self, void* id) {
    if (id == lbl_80551240) return self;
    if (id == lbl_80551228) return self;
    return 0;
}

// 0x803F4ED4: same as fn_803F4EB4
extern "C" void* fn_803F4ED4(void* self, void* id) {
    if (id == lbl_80551240) return self;
    if (id == lbl_80551228) return self;
    return 0;
}

// 0x803F4EF4: 4-byte global
extern "C" void* fn_803F4EF4() { return lbl_80551240; }

// 0x803F4EFC: key test, same as fn_803F4D50
extern "C" long fn_803F4EFC(char* self, unsigned long* key) {
    unsigned long a = *(unsigned long*)(self + 8);
    return a == *key;
}

// 0x803F4F14: self->+8 = *src
extern "C" void fn_803F4F14(char* self, unsigned long* src) {
    *(unsigned long*)(self + 8) = *src;
}

// 0x803F4F20: address of the field at +8
extern "C" void* fn_803F4F20(char* self) { return self + 8; }

// 0x803F4F28: 4-byte global
extern "C" void* fn_803F4F28() { return lbl_8055123C; }

// 0x803F4F30: empty (virtual slot)
extern "C" void fn_803F4F30() {}

// 0x803F4F34: reference holder assignment, class B variant of fn_803F4D88 (allocator lbl_80548EC4, vtable lbl_8049CBA4)
extern "C" void fn_803F4F34(void** self, char* src) {
    void* p;
    if (((unsigned char*)lbl_80548EC4)[8]) p = fn_80400B98(lbl_80548EC4);
    else p = lbl_8054DA18(12, 0);
    if (p) {
        *(void**)p = lbl_80497488;
        *(unsigned long*)((char*)p + 4) = 0;
        *(void**)p = lbl_8049C9E0;
        *(void**)p = lbl_8049CBA4;
        *(unsigned long*)((char*)p + 8) = *(unsigned long*)(src + 8);
    }
    *self = p;
    if (p) {
        unsigned long c = *(unsigned long*)((char*)p + 4);
        *(unsigned long*)((char*)p + 4) = c + 1;
    }
}

// NONMATCHING: 92.8% the node copy (mr r3,r4) is hoisted above the null test; the original copies it inside the branch
// 0x803F4FEC: id test on a node, same as fn_803F4E40 with lbl_8055123C
extern "C" long fn_803F4FEC(char* self, void* node) {
    char* r = node ? (char*)((void* (*)(void*, void*))VFN(node, 0x14))(node, lbl_8055123C) : 0;
    if (r == 0) return 0;
    return *(unsigned long*)(r + 8) == *(unsigned long*)(self + 8);
}

// 0x803F5060: QueryInterface-like on lbl_8055123C / lbl_80551228
extern "C" void* fn_803F5060(void* self, void* id) {
    if (id == lbl_8055123C) return self;
    if (id == lbl_80551228) return self;
    return 0;
}

// 0x803F5080: same as fn_803F5060
extern "C" void* fn_803F5080(void* self, void* id) {
    if (id == lbl_8055123C) return self;
    if (id == lbl_80551228) return self;
    return 0;
}

// 0x803F50A0: 4-byte global
extern "C" void* fn_803F50A0() { return lbl_8055123C; }

// 0x803F50A8: key test, same as fn_803F4D50
extern "C" long fn_803F50A8(char* self, unsigned long* key) {
    unsigned long a = *(unsigned long*)(self + 8);
    return a == *key;
}

// 0x803F50C0: self->+8 = *src
extern "C" void fn_803F50C0(char* self, unsigned long* src) {
    *(unsigned long*)(self + 8) = *src;
}

// 0x803F50CC: address of the field at +8
extern "C" void* fn_803F50CC(char* self) { return self + 8; }

// 0x803F50D4: 4-byte global
extern "C" void* fn_803F50D4() { return lbl_80551238; }

// 0x803F50DC: empty (virtual slot)
extern "C" void fn_803F50DC() {}
