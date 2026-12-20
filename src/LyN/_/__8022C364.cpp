// K3D_MaterialList loader and its static containers (lbl_804C15A8 block), 8022C364-8022C5A0.
#include "LyN/lyn.h"

// The unit's own .bss block (0x804C15A8, 0x40 bytes): dtor handle 0, container 1, dtor handle 1, container 2.
#pragma push
#pragma pool_data on
char lbl_804C15A8[0xC];                         // dtor handle of container 1
char lbl_804C15B4[0x14];                        // container 1 (filled from the K3D_MaterialList stream)
char lbl_804C15C8[0xC];                         // dtor handle of container 2
char lbl_804C15D4[0x14];                        // container 2
#pragma pop

extern "C" void fn_80025028(void*);             // container ctor (zero)
extern "C" void fn_80025044(void*);             // container dtor thunk (registered with __register_global_object)
extern "C" void fn_80025094(void*, unsigned long, unsigned long, long);   // container reserve (elem size 0x44, cap 0xA)
extern "C" void fn_80025120(void*);             // container dtor
extern "C" void fn_80025230(void*, void*);      // container push (element copied from the local)
extern "C" void fn_8002D720(void*, void*, unsigned long, long, long);     // stream skip (NULL dst)
extern "C" unsigned long fn_8002CCDC(void**, unsigned char, const char*, const char*);   // stream read u32
extern "C" void* fn_8003101C(void*, void**, unsigned long*, unsigned long, unsigned long, long);
long CFG_GetKey(const char* key, unsigned long* out);     // C++ name: CFG_GetKey__FPCcPUl
extern "C" void __register_global_object(void* obj, void (*dtor)(void*), void* handle);

struct K3D_MatListElem { char name[0x40]; unsigned long id; };   // 0x44 bytes; name skipped by the reader

// 8022C364: read the K3D_MaterialList stream into the two containers
// `hs` is the LOA ref that fn_8003101C opens: word 0 = loader/self, word 1 = the CFG key result; the remaining words
// stay zero (the target keeps those dead stores because the struct's address escapes). Only ONE u32 is skipped before the
// two counts (an earlier version skipped two: logic bug).
extern "C" void fn_8022C364(void* self) {
    fn_80025094(lbl_804C15B4, 0x44, 0xA, 0);
    fn_80025094(lbl_804C15D4, 0x44, 0xA, 0);
    struct { void* p; long found; long a, b, c, d; } hs;
    void* cur;
    unsigned long cnt;
    K3D_MatListElem e;
    hs.found = CFG_GetKey("K3D_MaterialList", 0);
    hs.c = 0; hs.p = self; hs.b = 0; hs.a = 0;
    if (!hs.found) return;
    cur = fn_8003101C(self, (void**)&hs, &cnt, 0, 0, -1);
    if (!cur || !cnt) return;
    fn_8002CCDC(&cur, 2, 0, 0);
    unsigned long n1 = fn_8002CCDC(&cur, 2, 0, 0);
    unsigned long n2 = fn_8002CCDC(&cur, 2, 0, 0);
    unsigned long j;
    unsigned long i;
    for (i = 0; i < n1; i++) {
        fn_8002D720(0, &cur, 0x40, 1, 0);
        e.id = fn_8002CCDC(&cur, 2, 0, 0);
        fn_80025230(lbl_804C15B4, &e);
    }
    for (j = 0; j < n2; j++) {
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

// 8022C540: static initializer; construct both containers and register their destructors
#pragma push
#pragma pool_data on
extern "C" void fn_8022C540() {
    fn_80025028(lbl_804C15B4);
    __register_global_object(lbl_804C15B4, fn_80025044, lbl_804C15A8);
    fn_80025028(lbl_804C15D4);
    __register_global_object(lbl_804C15D4, fn_80025044, lbl_804C15C8);
}
#pragma pop
