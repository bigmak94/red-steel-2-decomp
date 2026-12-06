#include "mgm_mode_core.h"
// Magma core, packet D0582 (flags mode core = -O4,s + peephole + scheduling, mixed in the packet).
// 0x8039B1D4-0x8039B38C: eleven "singleton new" stubs (flag byte at +8 of a 0x1C-byte global: fn_80400B98(obj)
// or the new hook lbl_8054DA18(size, 0)). 0x8039B3B8: static initialiser registering 36 class kits
// (ctor + deleting dtor + __register_global_object chain at lbl_8053F0B8). 0x8039BC0C-0x8039BF1C: class kit
// constructors (vptr store after the base ctor) and deleting destructors.

extern unsigned char lbl_8053F0B8[];                // __register_global_object chain nodes (12 bytes each)
extern unsigned char lbl_80448828[];                // class descriptor passed to the 4-argument constructors
extern char lbl_80497494[], lbl_804974C0[], lbl_804974F0[], lbl_80497544[], lbl_80497570[];   // vtables
extern unsigned char lbl_8054EB44, lbl_8054EB48, lbl_8054EB4C, lbl_8054EB50, lbl_8054EB54, lbl_8054EB58;
extern unsigned char lbl_8054EB5C, lbl_8054EB60, lbl_8054EB64, lbl_8054EB68, lbl_8054EB6C, lbl_8054EB70;
extern unsigned char lbl_8054EB74, lbl_8054EB78, lbl_8054EB7C, lbl_8054EB80, lbl_8054EB84, lbl_8054EB88;
extern signed char lbl_8054EB8C, lbl_8054EB8D, lbl_8054EB8E, lbl_8054EB8F, lbl_8054EB90, lbl_8054EB91;
extern signed char lbl_8054EB92, lbl_8054EB93, lbl_8054EB94, lbl_8054EB95, lbl_8054EB96, lbl_8054EB97;
extern signed char lbl_8054EB98, lbl_8054EB99, lbl_8054EB9A, lbl_8054EB9B, lbl_8054EB9C, lbl_8054EB9D;
extern signed char lbl_8054EB9E, lbl_8054EB9F, lbl_8054EBA0, lbl_8054EBA1, lbl_8054EBA2, lbl_8054EBA3;
extern signed char lbl_8054EBA4, lbl_8054EBA5, lbl_8054EBA6, lbl_8054EBA7, lbl_8054EBA8, lbl_8054EBA9;
extern signed char lbl_8054EBAA, lbl_8054EBAB, lbl_8054EBAC, lbl_8054EBAD, lbl_8054EBAE, lbl_8054EBAF;
extern unsigned char lbl_8053F268[0x1c], lbl_8053F284[0x1c], lbl_8053F2A0[0x1c], lbl_8053F2BC[0x1c];
extern unsigned char lbl_8053F2D8[0x1c], lbl_8053F2F4[0x1c], lbl_8053F310[0x1c], lbl_8053F32C[0x1c];
extern unsigned char lbl_8053F348[0x1c], lbl_8053F364[0x1c], lbl_8053F380[0x1c], lbl_8053F39C[0x1c];
extern unsigned char lbl_8053F3B8[0x1c], lbl_8053F3D4[0x1c], lbl_8053F3F0[0x1c], lbl_8053F40C[0x1c];
extern unsigned char lbl_8053F428[0x1c], lbl_8053F444[0x1c];
extern void (*lbl_8054DA1C)(void*);                 // Magma delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long);  // Magma new hook (size, flags)
extern "C" {
void* fn_80400B98(void* gl);                        // singleton accessor
void* fn_8040085C(void* self, long size, long a, long b, void* c);   // base ctor (class size, 3 args)
void* fn_804008CC(void* self, long del);            // base dtor
void __register_global_object(void* obj, void* dtor, void* chain);
// constructors / destructors of the classes registered by fn_8039B3B8 (4-arg ctors and dtors of this file, plus other packets)
void* fn_8039BC0C(void* self, long a, long b, void* c);
void* fn_8039BCBC(void* self, long a, long b, void* c);
void* fn_8039BD6C(void* self, long a, long b, void* c);
void* fn_8039BE1C(void* self, long a, long b, void* c);
void* fn_8039BECC(void* self, long a, long b, void* c);
void* fn_8039BC5C(void* self, long del);
void* fn_8039BD0C(void* self, long del);
void* fn_8039BDBC(void* self, long del);
void* fn_8039BE6C(void* self, long del);
void* fn_8039BF1C(void* self, long del);
void* fn_8039BFCC(void* self, long del);
void* fn_8039BF7C(void* self, long a, long b, void* c);
void* fn_8039C02C(void* self, long a, long b, void* c);
void* fn_8039C0DC(void* self, long a, long b, void* c);
void* fn_8039C18C(void* self, long a, long b, void* c);
void* fn_8039C23C(void* self, long a, long b, void* c);
void* fn_8039C2EC(void* self, long a, long b, void* c);
void* fn_8039C39C(void* self, long a, long b, void* c);
void* fn_8039C44C(void* self, long a, long b, void* c);
void* fn_8039C4FC(void* self, long a, long b, void* c);
void* fn_8039C5AC(void* self, long a, long b, void* c);
void* fn_8039C65C(void* self, long a, long b, void* c);
void* fn_8039C70C(void* self, long a, long b, void* c);
void* fn_8039C7BC(void* self, long a, long b, void* c);
void* fn_8039C86C(void* self);
void* fn_8039C948(void* self);
void* fn_8039C9E0(void* self);
void* fn_8039CA78(void* self);
void* fn_8039CB10(void* self);
void* fn_8039CBA8(void* self);
void* fn_8039CC40(void* self);
void* fn_8039CCD8(void* self);
void* fn_8039CD70(void* self);
void* fn_8039CE08(void* self);
void* fn_8039CEA0(void* self);
void* fn_8039CF38(void* self);
void* fn_8039CFD0(void* self);
void* fn_8039D068(void* self);
void* fn_8039D100(void* self);
void* fn_8039D198(void* self);
void* fn_8039D230(void* self);
void* fn_8039D2C8(void* self);
// deleting destructors of the same classes (defined in other packets)
void* fn_8039C07C(void* self, long del);
void* fn_8039C12C(void* self, long del);
void* fn_8039C1DC(void* self, long del);
void* fn_8039C28C(void* self, long del);
void* fn_8039C33C(void* self, long del);
void* fn_8039C3EC(void* self, long del);
void* fn_8039C49C(void* self, long del);
void* fn_8039C54C(void* self, long del);
void* fn_8039C5FC(void* self, long del);
void* fn_8039C6AC(void* self, long del);
void* fn_8039C75C(void* self, long del);
void* fn_8039C80C(void* self, long del);
void* fn_8039C8F4(void* self, long del);
void* fn_8039C98C(void* self, long del);
void* fn_8039CA24(void* self, long del);
void* fn_8039CABC(void* self, long del);
void* fn_8039CB54(void* self, long del);
void* fn_8039CBEC(void* self, long del);
void* fn_8039CC84(void* self, long del);
void* fn_8039CD1C(void* self, long del);
void* fn_8039CDB4(void* self, long del);
void* fn_8039CE4C(void* self, long del);
void* fn_8039CEE4(void* self, long del);
void* fn_8039CF7C(void* self, long del);
void* fn_8039D014(void* self, long del);
void* fn_8039D0AC(void* self, long del);
void* fn_8039D144(void* self, long del);
void* fn_8039D1DC(void* self, long del);
void* fn_8039D274(void* self, long del);
void* fn_8039D30C(void* self, long del);
}

// 0x8039B1D4: lbl_8053F380 is a singleton (flag at +8): its accessor, else the new hook with size 0 flags
extern "C" void* fn_8039B1D4(unsigned long size) {
    if (lbl_8053F380[8]) return fn_80400B98(lbl_8053F380);
    return lbl_8054DA18(size, 0);
}

// 0x8039B200: lbl_8053F364 is a singleton (flag at +8): its accessor, else the new hook with size 0 flags
extern "C" void* fn_8039B200(unsigned long size) {
    if (lbl_8053F364[8]) return fn_80400B98(lbl_8053F364);
    return lbl_8054DA18(size, 0);
}

// 0x8039B22C: lbl_8053F348 is a singleton (flag at +8): its accessor, else the new hook with size 0 flags
extern "C" void* fn_8039B22C(unsigned long size) {
    if (lbl_8053F348[8]) return fn_80400B98(lbl_8053F348);
    return lbl_8054DA18(size, 0);
}

// 0x8039B258: lbl_8053F32C is a singleton (flag at +8): its accessor, else the new hook with size 0 flags
extern "C" void* fn_8039B258(unsigned long size) {
    if (lbl_8053F32C[8]) return fn_80400B98(lbl_8053F32C);
    return lbl_8054DA18(size, 0);
}

// 0x8039B284: lbl_8053F310 is a singleton (flag at +8): its accessor, else the new hook with size 0 flags
extern "C" void* fn_8039B284(unsigned long size) {
    if (lbl_8053F310[8]) return fn_80400B98(lbl_8053F310);
    return lbl_8054DA18(size, 0);
}

// 0x8039B2B0: lbl_8053F2F4 is a singleton (flag at +8): its accessor, else the new hook with size 0 flags
extern "C" void* fn_8039B2B0(unsigned long size) {
    if (lbl_8053F2F4[8]) return fn_80400B98(lbl_8053F2F4);
    return lbl_8054DA18(size, 0);
}

// 0x8039B2DC: lbl_8053F2D8 is a singleton (flag at +8): its accessor, else the new hook with size 0 flags
extern "C" void* fn_8039B2DC(unsigned long size) {
    if (lbl_8053F2D8[8]) return fn_80400B98(lbl_8053F2D8);
    return lbl_8054DA18(size, 0);
}

// 0x8039B308: lbl_8053F2BC is a singleton (flag at +8): its accessor, else the new hook with size 0 flags
extern "C" void* fn_8039B308(unsigned long size) {
    if (lbl_8053F2BC[8]) return fn_80400B98(lbl_8053F2BC);
    return lbl_8054DA18(size, 0);
}

// 0x8039B334: lbl_8053F2A0 is a singleton (flag at +8): its accessor, else the new hook with size 0 flags
extern "C" void* fn_8039B334(unsigned long size) {
    if (lbl_8053F2A0[8]) return fn_80400B98(lbl_8053F2A0);
    return lbl_8054DA18(size, 0);
}

// 0x8039B360: lbl_8053F284 is a singleton (flag at +8): its accessor, else the new hook with size 0 flags
extern "C" void* fn_8039B360(unsigned long size) {
    if (lbl_8053F284[8]) return fn_80400B98(lbl_8053F284);
    return lbl_8054DA18(size, 0);
}

// 0x8039B38C: lbl_8053F268 is a singleton (flag at +8): its accessor, else the new hook with size 0 flags
extern "C" void* fn_8039B38C(unsigned long size) {
    if (lbl_8053F268[8]) return fn_80400B98(lbl_8053F268);
    return lbl_8054DA18(size, 0);
}

// NONMATCHING: 99.7% the first registration keeps `addi r5,r31,0` in the original (folded to mr here)
// 0x8039B3B8: static initialiser of the TU: 36 class kits, each guarded by its own flag byte
extern "C" void fn_8039B3B8() {
    unsigned char* chain = lbl_8053F0B8;
    if (!lbl_8054EB8C) {
        fn_8039BC0C(lbl_8053F268, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F268, (void*)fn_8039BC5C, chain + 0x0);
        lbl_8054EB8C = 1;
    }
    if (!lbl_8054EB8D) {
        fn_8039BCBC(lbl_8053F284, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F284, (void*)fn_8039BD0C, chain + 0xc);
        lbl_8054EB8D = 1;
    }
    if (!lbl_8054EB8E) {
        fn_8039BD6C(lbl_8053F2A0, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F2A0, (void*)fn_8039BDBC, chain + 0x18);
        lbl_8054EB8E = 1;
    }
    if (!lbl_8054EB8F) {
        fn_8039BE1C(lbl_8053F2BC, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F2BC, (void*)fn_8039BE6C, chain + 0x24);
        lbl_8054EB8F = 1;
    }
    if (!lbl_8054EB90) {
        fn_8039BECC(lbl_8053F2D8, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F2D8, (void*)fn_8039BF1C, chain + 0x30);
        lbl_8054EB90 = 1;
    }
    if (!lbl_8054EB91) {
        fn_8039BF7C(lbl_8053F2F4, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F2F4, (void*)fn_8039BFCC, chain + 0x3c);
        lbl_8054EB91 = 1;
    }
    if (!lbl_8054EB92) {
        fn_8039C02C(lbl_8053F310, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F310, (void*)fn_8039C07C, chain + 0x48);
        lbl_8054EB92 = 1;
    }
    if (!lbl_8054EB93) {
        fn_8039C0DC(lbl_8053F32C, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F32C, (void*)fn_8039C12C, chain + 0x54);
        lbl_8054EB93 = 1;
    }
    if (!lbl_8054EB94) {
        fn_8039C18C(lbl_8053F348, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F348, (void*)fn_8039C1DC, chain + 0x60);
        lbl_8054EB94 = 1;
    }
    if (!lbl_8054EB95) {
        fn_8039C23C(lbl_8053F364, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F364, (void*)fn_8039C28C, chain + 0x6c);
        lbl_8054EB95 = 1;
    }
    if (!lbl_8054EB96) {
        fn_8039C2EC(lbl_8053F380, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F380, (void*)fn_8039C33C, chain + 0x78);
        lbl_8054EB96 = 1;
    }
    if (!lbl_8054EB97) {
        fn_8039C39C(lbl_8053F39C, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F39C, (void*)fn_8039C3EC, chain + 0x84);
        lbl_8054EB97 = 1;
    }
    if (!lbl_8054EB98) {
        fn_8039C44C(lbl_8053F3B8, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F3B8, (void*)fn_8039C49C, chain + 0x90);
        lbl_8054EB98 = 1;
    }
    if (!lbl_8054EB99) {
        fn_8039C4FC(lbl_8053F3D4, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F3D4, (void*)fn_8039C54C, chain + 0x9c);
        lbl_8054EB99 = 1;
    }
    if (!lbl_8054EB9A) {
        fn_8039C5AC(lbl_8053F3F0, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F3F0, (void*)fn_8039C5FC, chain + 0xa8);
        lbl_8054EB9A = 1;
    }
    if (!lbl_8054EB9B) {
        fn_8039C65C(lbl_8053F40C, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F40C, (void*)fn_8039C6AC, chain + 0xb4);
        lbl_8054EB9B = 1;
    }
    if (!lbl_8054EB9C) {
        fn_8039C70C(lbl_8053F428, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F428, (void*)fn_8039C75C, chain + 0xc0);
        lbl_8054EB9C = 1;
    }
    if (!lbl_8054EB9D) {
        fn_8039C7BC(lbl_8053F444, 0, 0x20, lbl_80448828);
        __register_global_object(lbl_8053F444, (void*)fn_8039C80C, chain + 0xcc);
        lbl_8054EB9D = 1;
    }
    if (!lbl_8054EB9E) {
        fn_8039C86C(&lbl_8054EB44);
        __register_global_object(&lbl_8054EB44, (void*)fn_8039C8F4, chain + 0xd8);
        lbl_8054EB9E = 1;
    }
    if (!lbl_8054EB9F) {
        fn_8039C948(&lbl_8054EB48);
        __register_global_object(&lbl_8054EB48, (void*)fn_8039C98C, chain + 0xe4);
        lbl_8054EB9F = 1;
    }
    if (!lbl_8054EBA0) {
        fn_8039C9E0(&lbl_8054EB4C);
        __register_global_object(&lbl_8054EB4C, (void*)fn_8039CA24, chain + 0xf0);
        lbl_8054EBA0 = 1;
    }
    if (!lbl_8054EBA1) {
        fn_8039CA78(&lbl_8054EB50);
        __register_global_object(&lbl_8054EB50, (void*)fn_8039CABC, chain + 0xfc);
        lbl_8054EBA1 = 1;
    }
    if (!lbl_8054EBA2) {
        fn_8039CB10(&lbl_8054EB54);
        __register_global_object(&lbl_8054EB54, (void*)fn_8039CB54, chain + 0x108);
        lbl_8054EBA2 = 1;
    }
    if (!lbl_8054EBA3) {
        fn_8039CBA8(&lbl_8054EB58);
        __register_global_object(&lbl_8054EB58, (void*)fn_8039CBEC, chain + 0x114);
        lbl_8054EBA3 = 1;
    }
    if (!lbl_8054EBA4) {
        fn_8039CC40(&lbl_8054EB5C);
        __register_global_object(&lbl_8054EB5C, (void*)fn_8039CC84, chain + 0x120);
        lbl_8054EBA4 = 1;
    }
    if (!lbl_8054EBA5) {
        fn_8039CCD8(&lbl_8054EB60);
        __register_global_object(&lbl_8054EB60, (void*)fn_8039CD1C, chain + 0x12c);
        lbl_8054EBA5 = 1;
    }
    if (!lbl_8054EBA6) {
        fn_8039CD70(&lbl_8054EB64);
        __register_global_object(&lbl_8054EB64, (void*)fn_8039CDB4, chain + 0x138);
        lbl_8054EBA6 = 1;
    }
    if (!lbl_8054EBA7) {
        fn_8039CE08(&lbl_8054EB68);
        __register_global_object(&lbl_8054EB68, (void*)fn_8039CE4C, chain + 0x144);
        lbl_8054EBA7 = 1;
    }
    if (!lbl_8054EBA8) {
        fn_8039CEA0(&lbl_8054EB6C);
        __register_global_object(&lbl_8054EB6C, (void*)fn_8039CEE4, chain + 0x150);
        lbl_8054EBA8 = 1;
    }
    if (!lbl_8054EBA9) {
        fn_8039CF38(&lbl_8054EB70);
        __register_global_object(&lbl_8054EB70, (void*)fn_8039CF7C, chain + 0x15c);
        lbl_8054EBA9 = 1;
    }
    if (!lbl_8054EBAA) {
        fn_8039CFD0(&lbl_8054EB74);
        __register_global_object(&lbl_8054EB74, (void*)fn_8039D014, chain + 0x168);
        lbl_8054EBAA = 1;
    }
    if (!lbl_8054EBAB) {
        fn_8039D068(&lbl_8054EB78);
        __register_global_object(&lbl_8054EB78, (void*)fn_8039D0AC, chain + 0x174);
        lbl_8054EBAB = 1;
    }
    if (!lbl_8054EBAC) {
        fn_8039D100(&lbl_8054EB7C);
        __register_global_object(&lbl_8054EB7C, (void*)fn_8039D144, chain + 0x180);
        lbl_8054EBAC = 1;
    }
    if (!lbl_8054EBAD) {
        fn_8039D198(&lbl_8054EB80);
        __register_global_object(&lbl_8054EB80, (void*)fn_8039D1DC, chain + 0x18c);
        lbl_8054EBAD = 1;
    }
    if (!lbl_8054EBAE) {
        fn_8039D230(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, chain + 0x198);
        lbl_8054EBAE = 1;
    }
    if (!lbl_8054EBAF) {
        fn_8039D2C8(&lbl_8054EB88);
        __register_global_object(&lbl_8054EB88, (void*)fn_8039D30C, chain + 0x1a4);
        lbl_8054EBAF = 1;
    }
}

// 0x8039BC0C: class kit constructor (0x14-byte base); returns self
extern "C" void* fn_8039BC0C(void* self, long a, long b, void* c) {
    fn_8040085C(self, 0x14, a, b, c);
    *(void**)self = lbl_80497494;
    return self;
}

// 0x8039BC5C: scalar deleting destructor
extern "C" void* fn_8039BC5C(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039BCBC: class kit constructor (0x14-byte base); returns self
extern "C" void* fn_8039BCBC(void* self, long a, long b, void* c) {
    fn_8040085C(self, 0x14, a, b, c);
    *(void**)self = lbl_804974C0;
    return self;
}

// 0x8039BD0C: scalar deleting destructor
extern "C" void* fn_8039BD0C(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039BD6C: class kit constructor (0xc-byte base); returns self
extern "C" void* fn_8039BD6C(void* self, long a, long b, void* c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(void**)self = lbl_804974F0;
    return self;
}

// 0x8039BDBC: scalar deleting destructor
extern "C" void* fn_8039BDBC(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039BE1C: class kit constructor (0xc-byte base); returns self
extern "C" void* fn_8039BE1C(void* self, long a, long b, void* c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(void**)self = lbl_80497544;
    return self;
}

// 0x8039BE6C: scalar deleting destructor
extern "C" void* fn_8039BE6C(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039BECC: class kit constructor (0xc-byte base); returns self
extern "C" void* fn_8039BECC(void* self, long a, long b, void* c) {
    fn_8040085C(self, 0xc, a, b, c);
    *(void**)self = lbl_80497570;
    return self;
}

// 0x8039BF1C: scalar deleting destructor
extern "C" void* fn_8039BF1C(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

