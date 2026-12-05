// K3D_MaterialList loader and its static containers (lbl_804C15A8 block), 8022C364-8022C5A0.
#include "LyN/lyn.h"

extern char lbl_804C15B4[0x20];                 // container 1 (filled from the K3D_MaterialList stream)
extern char lbl_804C15D4[0x14];                 // container 2
extern char lbl_804C15A8[0x40];                 // static block: container objects at +0xC / +0x2C, dtor handles at +0 / +0x20

extern "C" void fn_80025028(void*);             // container ctor (zero)
extern "C" void fn_80025044(void*);             // container dtor thunk (registered with __register_global_object)
extern "C" void fn_80025094(void*, unsigned long, unsigned long, long);   // container reserve (elem size 0x44, cap 0xA)
extern "C" void fn_80025120(void*);             // container dtor
extern "C" void fn_80025230(void*, void*);      // container push (element copied from the local)
extern "C" void fn_8002D720(void*, void*, unsigned long, long, long);     // stream skip (NULL dst)
extern "C" unsigned long fn_8002CCDC(void**, unsigned char, const char*, const char*);   // stream read u32
extern "C" void* fn_8003101C(void*, void**, unsigned long*, unsigned long, unsigned long, long);
extern "C" long CFG_GetKey(const char* key, unsigned long* out);
extern "C" void __register_global_object(void* obj, void (*dtor)(void*), void* handle);

struct K3D_MatListElem { char name[0x40]; unsigned long id; };   // 0x44 bytes; name skipped by the reader

// NONMATCHING: 88.9% stack layout (target frame 0x80 keeps three zeroed words at 0x18-0x20 and the element at 0x28; logic verified)
// 8022C364: read the K3D_MaterialList stream into the two containers
extern "C" void fn_8022C364(void* self) {
    fn_80025094(lbl_804C15B4, 0x44, 0xA, 0);
    fn_80025094(lbl_804C15D4, 0x44, 0xA, 0);
    K3D_MatListElem e;
    long found = CFG_GetKey("K3D_MaterialList", 0);
    if (!found) return;
    void* hdr = self;
    unsigned long cnt = 0;
    void* cur = fn_8003101C(self, &hdr, &cnt, 0, 0, -1);
    if (!cur) return;
    if (!cnt) return;
    fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002CCDC(&cur, 2, 0, 0);
    unsigned long n1 = fn_8002CCDC(&cur, 2, 0, 0);
    unsigned long n2 = fn_8002CCDC(&cur, 2, 0, 0);
    for (unsigned long i = 0; i < n1; i++) {
        fn_8002D720(0, &cur, 0x40, 1, 0);
        e.id = fn_8002CCDC(&cur, 2, 0, 0);
        fn_80025230(lbl_804C15B4, &e);
    }
    for (unsigned long i = 0; i < n2; i++) {
        fn_8002D720(0, &cur, 0x40, 1, 0);
        e.id = fn_8002CCDC(&cur, 2, 0, 0);
        fn_80025230(lbl_804C15D4, &e);
    }
}

// 8022C50C: destroy both containers
extern "C" void fn_8022C50C() {
    fn_80025120(lbl_804C15B4);
    fn_80025120(lbl_804C15D4);
}

// NONMATCHING: 92.5% target loads the handle as addi r5,r30,0 after the object address (argument order differs)
// 8022C540: static initializer; construct both containers and register their destructors
extern "C" void fn_8022C540() {
    fn_80025028(lbl_804C15A8 + 0xC);
    __register_global_object(lbl_804C15A8 + 0xC, fn_80025044, lbl_804C15A8 + 0x0);
    fn_80025028(lbl_804C15A8 + 0x2C);
    __register_global_object(lbl_804C15A8 + 0x2C, fn_80025044, lbl_804C15A8 + 0x20);
}
