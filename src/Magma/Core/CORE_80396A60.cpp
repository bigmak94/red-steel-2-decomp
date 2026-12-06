// Magma core, packet D0572 (0x80396A60-0x803978C0): class kits (ctor = base ctor + vptr + one field copied from the
// source object; deleting dtor = base dtor + registry lookup/remove or the delete hook), a virtual-call wrapper
// and the wide-string helpers of MGM. Flags mode: core (-O4,s + peephole + scheduling).
#include "mgm_mode_core.h"

extern "C" {
void* fn_803965B0(void* self);                 // base constructor (sets vptr, zeroes +4)
void* fn_803EFF80(void* self, long del);       // base destructor
void* fn_80400FC8(void* registry, void* obj);  // registry lookup (nonzero = registered)
void fn_80400E64(void* registry, void* obj);   // registry remove
void* fn_803953B0();
void* fn_80396190(void* self, long a, long b, void* c, long d);
void fn_803961F8(void* self, long n);
void fn_8003C590(void* out, const void* fmt, ...);
void fn_800D196C(void* out, ...);
void fn_8039A7A4(void* self);
void fn_8039A7C4(void* self, long del);
void fn_8039A828(void* self, unsigned long n);
void fn_8039A9F0(void* self, long a, long b, const unsigned short* s, const unsigned short* e, void* c);
void fn_8039790C(void* self, long del);
void* fn_80397620(void* self, const float* f);
void* fn_803975B4(void* self, void* a, const float* f);
void* fn_80397854(void* self, void* a, void* b);
void* fn_803978C0(void* self, const void* src);
unsigned long wcslen(const unsigned short* s);
}

extern char lbl_80497260[], lbl_8049722C[], lbl_804971F8[], lbl_804971C4[], lbl_80497190[];
extern char lbl_8049715C[], lbl_80497434[], lbl_80497400[], lbl_804973CC[], lbl_80497128[];
extern char lbl_8053F348[], lbl_8053F32C[], lbl_8053F310[], lbl_8053F2F4[], lbl_8053F2D8[];
extern char lbl_8053F2BC[], lbl_8053F444[], lbl_8053F428[], lbl_8053F40C[], lbl_8053F2A0[];
extern char lbl_804484C4[], lbl_80448058[], lbl_8054EE20[];
extern void (*lbl_8054DA1C)(void*);            // Magma delete hook

typedef void* (*VFn4)(void*, void*, void*, long);
typedef void* (*VFn2)(void*, void*);
#define VSLOT(self, idx) (*(void***)(self))[idx]

// ---- class kit ctor: base ctor, vptr, one word copied from *src into +8 (72 bytes)
// 0x80396A60
// NONMATCHING: 98.5% vtable address in r4 (original r3); the vptr/field store order differs
extern "C" void* fn_80396A60(void* self, unsigned long* src) {
    fn_803965B0(self);
    unsigned long v = *src;
    *(void**)self = lbl_80497260;
    ((unsigned long*)self)[2] = v;
    return self;
}
// 0x80396AA8: deleting dtor with registry (136 bytes)
extern "C" void* fn_80396AA8(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F348, self)) fn_80400E64(lbl_8053F348, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}
// 0x80396B30
// NONMATCHING: 98.5% vtable address in r4 (original r3); the vptr/field store order differs
extern "C" void* fn_80396B30(void* self, unsigned long* src) {
    fn_803965B0(self);
    unsigned long v = *src;
    *(void**)self = lbl_8049722C;
    ((unsigned long*)self)[2] = v;
    return self;
}
// 0x80396B78
extern "C" void* fn_80396B78(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F32C, self)) fn_80400E64(lbl_8053F32C, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}
// 0x80396C00
// NONMATCHING: 98.5% vtable address in r4 (original r3); the vptr/field store order differs
extern "C" void* fn_80396C00(void* self, unsigned long* src) {
    fn_803965B0(self);
    unsigned long v = *src;
    *(void**)self = lbl_804971F8;
    ((unsigned long*)self)[2] = v;
    return self;
}
// 0x80396C48
extern "C" void* fn_80396C48(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F310, self)) fn_80400E64(lbl_8053F310, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}
// 0x80396CD0
// NONMATCHING: 98.5% vtable address in r4 (original r3); the vptr/field store order differs
extern "C" void* fn_80396CD0(void* self, unsigned long* src) {
    fn_803965B0(self);
    unsigned long v = *src;
    *(void**)self = lbl_804971C4;
    ((unsigned long*)self)[2] = v;
    return self;
}
// 0x80396D18
extern "C" void* fn_80396D18(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F2F4, self)) fn_80400E64(lbl_8053F2F4, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}
// 0x80396DA0
// NONMATCHING: 98.5% vtable address in r4 (original r3); the vptr/field store order differs
extern "C" void* fn_80396DA0(void* self, unsigned long* src) {
    fn_803965B0(self);
    unsigned long v = *src;
    *(void**)self = lbl_80497190;
    ((unsigned long*)self)[2] = v;
    return self;
}
// 0x80396DE8
extern "C" void* fn_80396DE8(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F2D8, self)) fn_80400E64(lbl_8053F2D8, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}
// 0x80396E70
// NONMATCHING: 98.5% vtable address in r4 (original r3); the vptr/field store order differs
extern "C" void* fn_80396E70(void* self, unsigned long* src) {
    fn_803965B0(self);
    unsigned long v = *src;
    *(void**)self = lbl_8049715C;
    ((unsigned long*)self)[2] = v;
    return self;
}
// 0x80396EB8
extern "C" void* fn_80396EB8(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F2BC, self)) fn_80400E64(lbl_8053F2BC, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}
// 0x80396F40
// NONMATCHING: 98.5% vtable address in r4 (original r3); the vptr/field store order differs
extern "C" void* fn_80396F40(void* self, unsigned long* src) {
    fn_803965B0(self);
    unsigned long v = *src;
    *(void**)self = lbl_80497434;
    ((unsigned long*)self)[2] = v;
    return self;
}
// 0x80396F88
extern "C" void* fn_80396F88(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F444, self)) fn_80400E64(lbl_8053F444, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}
// 0x80397010: byte field at +8 (72 bytes)
// NONMATCHING: 76.9% vtable address in r4 and the vptr store scheduled after the byte store
extern "C" void* fn_80397010(void* self, unsigned char* src) {
    fn_803965B0(self);
    unsigned char v = *src;
    *(void**)self = lbl_80497400;
    ((unsigned char*)self)[8] = v;
    return self;
}
// 0x80397058
extern "C" void* fn_80397058(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F428, self)) fn_80400E64(lbl_8053F428, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}
// 0x803970E0
// NONMATCHING: 98.5% vtable address in r4 (original r3); the vptr/field store order differs
extern "C" void* fn_803970E0(void* self, unsigned long* src) {
    fn_803965B0(self);
    unsigned long v = *src;
    *(void**)self = lbl_804973CC;
    ((unsigned long*)self)[2] = v;
    return self;
}
// 0x80397128
extern "C" void* fn_80397128(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F40C, self)) fn_80400E64(lbl_8053F40C, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}
// ---- 0x803971B0: dispatch on the element kind (switch with fall-through, 1028 bytes)
struct Temp16 { unsigned char b[0x10]; };
extern "C" void fn_803971B0(long arg1, long arg2, long arg3, long arg4, float farg0) {
    float sp8 = farg0;
    void* obj = fn_803953B0();
    Temp16 t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
    unsigned char f1[8], f2[8], f3[8], f4[8];
    if (obj != 0) {
        switch (arg2) {
        case 0x1F:
            fn_80396190(&t1, arg2, -1, lbl_8054EE20, 0);
            fn_803975B4(obj, &t1, &sp8);
            fn_803961F8(&t1, -1);
            return;
        case 0x23:
        case 0x32:
        case 0x35:
            if (arg4 == 1) {
                fn_80396190(&t2, arg2, -1, lbl_8054EE20, 0);
                fn_80397620(f1, &sp8);
                ((VFn4)VSLOT(obj, 13))(obj, &t2, f1, 1);
                fn_803EFF80(f1, 0);
                fn_803961F8(&t2, -1);
                return;
            }
            if (arg4 == 2) {
                fn_80396190(&t3, arg2, -1, lbl_8054EE20, 0);
                ((VFn2)VSLOT(obj, 16))(obj, &t3);
                fn_803961F8(&t3, -1);
                return;
            }
            fn_80396190(&t4, arg2, -1, lbl_8054EE20, 0);
            fn_803975B4(obj, &t4, &sp8);
            fn_803961F8(&t4, -1);
            return;
        case 0xC:
            if ((unsigned long)(arg3 - 0xB) <= 5UL) {
                if (arg4 == 1) {
                    fn_80396190(&t5, arg2, arg3, lbl_8054EE20, 0);
                    fn_80397620(f2, &sp8);
                    ((VFn4)VSLOT(obj, 13))(obj, &t5, f2, 1);
                    fn_803EFF80(f2, 0);
                    fn_803961F8(&t5, -1);
                } else if (arg4 == 2) {
                    fn_80396190(&t6, arg2, arg3, lbl_8054EE20, 0);
                    ((VFn2)VSLOT(obj, 16))(obj, &t6);
                    fn_803961F8(&t6, -1);
                } else {
                    fn_80396190(&t7, arg2, arg3, lbl_8054EE20, 0);
                    fn_803975B4(obj, &t7, &sp8);
                    fn_803961F8(&t7, -1);
                }
            } else {
                fn_8003C590(&t8, lbl_80448058 + 0x2FC, arg1, arg2, arg3);
                fn_800D196C(&t8);
            }
            /* fall through */
        case 0x22:
            if ((unsigned long)(arg3 - 0xB) <= 1UL) {
                if (arg4 == 1) {
                    fn_80396190(&t9, arg2, arg3, lbl_8054EE20, 0);
                    fn_80397620(f3, &sp8);
                    ((VFn4)VSLOT(obj, 13))(obj, &t9, f3, 1);
                    fn_803EFF80(f3, 0);
                    fn_803961F8(&t9, -1);
                    return;
                }
                if (arg4 == 2) {
                    fn_80396190(&t10, arg2, arg3, lbl_8054EE20, 0);
                    ((VFn2)VSLOT(obj, 16))(obj, &t10);
                    fn_803961F8(&t10, -1);
                    return;
                }
                fn_80396190(&t1, arg2, arg3, lbl_8054EE20, 0);
                fn_803975B4(obj, &t1, &sp8);
                fn_803961F8(&t1, -1);
                return;
            }
            fn_8003C590(&t2, lbl_80448058 + 0x378, arg1, arg2, arg3);
            fn_800D196C(&t2);
            return;
        default:
            fn_8003C590(&t3, lbl_80448058 + 0x400, arg1, arg2);
            fn_800D196C(&t3);
            break;
        }
    }
}

// NONMATCHING: 99.6% register allocation only
// 0x803975B4: build a float temp, virtual call slot 0x34 with (a, temp, 0), drop the temp
extern "C" void* fn_803975B4(void* self, void* a, const float* f) {
    void* tmp[2];
    void* r;
    fn_80397620(tmp, f);
    r = ((VFn4)VSLOT(self, 13))(self, a, tmp, 0);
    fn_803EFF80(tmp, 0);
    return r;
}
// ---- 0x80397620: float field class (ctor, 80 bytes): base ctor, vptr, float copied to +8
extern "C" void* fn_80397620(void* self, const float* f) {
    fn_803965B0(self);
    float v = *f;
    *(void**)self = lbl_80497128;
    ((float*)self)[2] = v;
    return self;
}
// 0x80397670: deleting dtor with registry (136 bytes)
extern "C" void* fn_80397670(void* self, short del) {
    if (self) {
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F2A0, self)) fn_80400E64(lbl_8053F2A0, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}
// 0x803976F8: wide-string argument (252 bytes)
// NONMATCHING: 95.7% stack layout of the temporaries; the byte copy from the uninitialised local is kept as is
extern "C" void fn_803976F8(long a0, long arg1, long arg2, long a3, const unsigned short* s) {
    unsigned char sp8;
    unsigned char spC;
    unsigned char sp10[0x10];
    unsigned char sp20[0x10];
    unsigned char sp30[0x10];
    unsigned long len;
    void* obj = fn_803953B0();
    if (obj != 0) {
        if (arg2 == 0x15) {
            fn_8039A7A4(sp20);
            len = wcslen(s);
            fn_8039A828(sp20, len);
            spC = sp8;
            fn_8039A9F0(sp20, 0, 0, s, (const unsigned short*)((const char*)s + len * 2), &spC);
            fn_80396190(sp10, arg2, -1, lbl_8054EE20, 0);
            fn_80397854(obj, sp10, sp20);
            fn_803961F8(sp10, -1);
            fn_8039A7C4(sp20, 0);
            return;
        }
        fn_8003C590(sp30, lbl_804484C4, arg1, arg2);
        fn_800D196C(sp30);
    }
}
// 0x803977F4: deleting dtor, no registry (96 bytes)
extern "C" void* fn_803977F4(void* self, short del) {
    if (self) {
        fn_8039A7C4(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}
// NONMATCHING: 99.4% register allocation only
// 0x80397854: temp built by fn_803978C0 from b, virtual call slot 0x34 with (a, temp, 0), temp dtor with -1
extern "C" void* fn_80397854(void* self, void* a, void* b) {
    void* tmp[2];
    void* r;
    fn_803978C0(tmp, b);
    r = ((VFn4)VSLOT(self, 13))(self, a, tmp, 0);
    fn_8039790C(tmp, -1);
    return r;
}
