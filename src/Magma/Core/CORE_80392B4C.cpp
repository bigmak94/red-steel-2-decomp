// Magma core, packet D0567 (0x80392B4C-0x803933F8). Flags mode: core (-O4,s + peephole + scheduling).
#include "mgm_mode_core.h"

extern char lbl_804A807C[];                  // engine heap
extern void (*lbl_8054DA1C)(void*);          // Magma delete hook
extern void* lbl_8054DD84;                   // universe / callback object
extern char* lbl_8054DD80;                   // pointer to the record table holder
extern char lbl_80550E78[7];                   // "No FAT"
extern char lbl_80447728[];                  // ERR1124 format
extern char lbl_80447768[];                  // CheckGo class strings
extern void* lbl_80551178;                   // class-name pointer for the virtual lookup

extern unsigned long lbl_80550FF0;           // class ids (values are the address of a name)
extern unsigned long lbl_80550FC0;
extern unsigned long lbl_80550FA8;

extern char lbl_80496650[];                  // vtables (vptr = address of the label)
extern char lbl_804966A4[];
extern char lbl_804966B0[];
extern char lbl_804966C0[];
extern char lbl_8053F09C[];                  // registered object (0x1C bytes)
extern char lbl_8053F090[];                  // registrar chain (0xC bytes)

extern "C" void* fn_80393048(void* self, long a, long b, long c);
extern "C" void* fn_80393098(void* self, long del);
extern "C" void fn_803933D8(void* p);
extern "C" void fn_803AFF40(void* self);
extern "C" void fn_803AFF50(void* self, long del);
extern "C" void fn_804008CC(void* self, long del);
extern "C" void fn_8039F97C(void* self);
extern "C" void fn_8039F9C0(void* self, long del);
extern "C" void fn_8040085C(void* self, long size, long a, long b, long c);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" long fn_80400FC8(void* lbl, void* self);
extern "C" void fn_80400E64(void* lbl, void* self);
extern "C" void fn_8038F8CC(void* obj, long del);
extern "C" void fn_80393470(void* out, const char* name);
extern "C" void fn_804044E4(long* out, void* obj);
extern "C" void fn_80405C9C(void** self, void* a, void* b);
extern "C" void fn_80405A9C(void** self, void* a, long* out);
extern "C" void fn_80405DA4(void** self, void* a, void** out);
extern "C" void fn_803C9874(void* obj, long a, long b, long c);
extern "C" long fn_803C9EE4(void* obj, void* value);   // index of value in obj, -1 if absent
extern "C" void* fn_8038FF70();
extern "C" char* fn_80395258(void* obj, char* path);   // file-name part of a path
extern "C" long fn_8039136C(void* obj, const char* name);  // find a resource by name
extern "C" int fn_8003C0FC(char* s);
extern "C" char* fn_8003C0F4(char* s, long c);
extern "C" char* fn_8003C164(char* dst, const char* src, unsigned long n);
extern "C" int fn_8003C590(char* dst, const char* fmt, ...);
extern "C" void fn_800068C0(char* msg, ...);
extern "C" void CallCallback__3ViDFUlPv(void* self, unsigned long id, void* data);
extern "C" void __register_global_object(void* obj, void* dtor, void* chain);
extern "C" void* memset(void* p, long c, unsigned long n);
extern "C" unsigned long strlen(const char* s);

// 0x80392B4C: per-element float triple at element + 0x48..0x50 (elements of 0x18 bytes)
extern "C" void fn_80392B4C(char* self, long idx, float a, float b, float c) {
    char* e = self + idx * 0x18;
    *(float*)(e + 0x48) = a;
    *(float*)(e + 0x4c) = b;
    *(float*)(e + 0x50) = c;
}

// 0x80392B64: store a word at element + 0x5c
#pragma push
#pragma opt_propagation off
extern "C" void fn_80392B64(char* self, long idx, long* v) {
    long val;
    long off = idx * 0x18;
    val = *v;
    *(long*)(self + off + 0x5c) = val;
}
#pragma pop

// 0x80392B78: element + 0x54 = a, element + 0x58 = 1.0f - b
extern "C" void fn_80392B78(char* self, long idx, float a, float b) {
    char* e = self + idx * 0x18;
    *(float*)(e + 0x54) = a;
    *(float*)(e + 0x58) = 1.0f - b;
}

extern "C" void fn_80392B94() {}

// 0x80392B98: constructor of the named-resource record (0x5C bytes): vptr, index, name copied from the
// record table lbl_8054DD80 -> +0x18E4 (stride 0x54), "No FAT" when the table is empty
#pragma push
#pragma opt_common_subs off
extern "C" char* fn_80392B98(char* self, long n) {
    *(char**)self = lbl_804966A4;
    *(long*)(self + 0x50) = n;
    *(long*)(self + 0x58) = 1;
    *(long*)(self + 0x4c) = 0;
    *(long*)(self + 0x48) = 0;
    if ((unsigned long)n == 0xffffffff) {
        *(long*)(self + 0x54) = 0;
        self[4] = 0;
    } else {
        char* recs = *(char**)(lbl_8054DD80 + 0x18e4);
        *(long*)(self + 0x54) = *(long*)(recs + n * 0x54 + 0x44);
        char* recs2 = *(char**)(lbl_8054DD80 + 0x18e4);
        char* name = recs2 ? recs2 + n * 0x54 : lbl_80550E78;
        if (!fn_8003C0FC(name)) {
            self[4] = 0;
        } else {
            fn_8003C164(self + 4, name, 0x40);
            char* dot = fn_8003C0F4(self + 4, 0x2e);
            if (dot) {
                *dot = 0;
            } else {
                self[4 + strlen(name)] = 0;
            }
        }
    }
    return self;
}
#pragma pop

// 0x80392C94: deleting-style free (heap) when del > 0
extern "C" void* fn_80392C94(void* self, long del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// 0x80392CE0: constructor of a 8-byte object (vptr + zero word)
extern "C" void* fn_80392CE0(void* self) {
    fn_803AFF40(self);
    *(char**)self = lbl_80496650;
    *(long*)((char*)self + 4) = 0;
    return self;
}

// 0x80392D24: destructor: base dtor, then the registered free or the delete hook
extern "C" void* fn_80392D24(void* self, long del) {
    if (self) {
        fn_803AFF50(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F09C, self)) {
                fn_80400E64(lbl_8053F09C, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// NONMATCHING: 92% register allocation and the == 3 branch layout; logic verified
// 0x80392DAC: error report: name of a resource (virtual lookup) into a 0x40 buffer, then lookup or ERR1124
extern "C" void fn_80392DAC(char* self, void** arg1) {
    char buf[0x40];
    char msg[0x400];
    char* p = buf;
    void* t = ((void* (*)(void*))(((void**)*arg1)[5]))(arg1);
    char* var;
    if ((*(unsigned long*)t >> 31) == 0) {
        var = (char*)t + 1;
    } else {
        var = *(char**)((char*)t + 8);
    }
    fn_8003C164(p, fn_80395258(fn_8038FF70(), var), 0x40);
    char* dot = fn_8003C0F4(p, 0x2e);
    if (dot) {
        *dot = 0;
    }
    if (*(unsigned long*)((char*)fn_8038FF70() + 4) != 2) {
        if (*(unsigned long*)((char*)fn_8038FF70() + 4) == 3) {
            return;
        }
        long r = fn_8039136C(fn_8038FF70(), p);
        if (r == 0) {
            fn_8003C590(msg, lbl_80447728, p);
            fn_800068C0(msg);
            return;
        }
        *(long*)(self + 4) = r;
    }
}

// 0x80392EA0 / 0x80392F10: short attribute (+8 / +0xA) of the referenced resource, 0 when absent
extern "C" long fn_80392EA0(char* self) {
    if (*(unsigned long*)((char*)fn_8038FF70() + 4) & 2) return 0;
    char* x = *(char**)(self + 4);
    char* y = *(char**)(x + 0x48);
    if (y) return *(short*)(y + 8);
    char* z = *(char**)(x + 0x4c);
    if (z) return *(short*)(z + 8);
    return 0;
}

extern "C" long fn_80392F10(char* self) {
    if (*(unsigned long*)((char*)fn_8038FF70() + 4) & 2) return 0;
    char* x = *(char**)(self + 4);
    char* y = *(char**)(x + 0x48);
    if (y) return *(short*)(y + 0xa);
    char* z = *(char**)(x + 0x4c);
    if (z) return *(short*)(z + 0xa);
    return 0;
}

// 0x80392F80: self->+4 != 0
extern "C" long fn_80392F80(char* self) {
    return *(void**)(self + 4) != 0;
}

extern "C" void fn_80392F90() {}

// 0x80392F94 / 0x80392FC0: QueryInterface(this, id) over three class ids
extern "C" void* fn_80392F94(void* self, unsigned long id) {
    if (id == lbl_80550FF0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

extern "C" void* fn_80392FC0(void* self, unsigned long id) {
    if (id == lbl_80550FF0) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x80392FEC: class-id getter
extern "C" unsigned long fn_80392FEC() {
    return lbl_80550FF0;
}

// 0x80392FF4: static initialiser of the object at lbl_8053F09C
extern "C" void fn_80392FF4() {
    fn_80393048(lbl_8053F09C, 0, 0, 0);
    __register_global_object(lbl_8053F09C, (void*)fn_80393098, lbl_8053F090);
}

// 0x80393048: constructor (base ctor with size 8, then vptr)
extern "C" void* fn_80393048(void* self, long a, long b, long c) {
    fn_8040085C(self, 8, a, b, c);
    *(char**)self = lbl_804966B0;
    return self;
}

// 0x80393098: deleting destructor (base dtor, then the delete hook when del > 0)
extern "C" void* fn_80393098(void* self, long del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) {
            lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803930F8: constructor (base ctor, then vptr)
extern "C" void* fn_803930F8(void* self) {
    fn_8039F97C(self);
    *(char**)self = lbl_804966C0;
    return self;
}

// 0x80393134: deleting destructor (base dtor 0x8039F9C0, then the delete hook)
extern "C" void* fn_80393134(void* self, long del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) {
            lbl_8054DA1C(self);
        }
    }
    return self;
}

// NONMATCHING: 93.8% register choice and the position of the string-base load; logic verified
// 0x80393194: builds five named lookups ("CheckGo..." class names) into 12-byte holders, runs the callback,
// then sets the value of the found object
extern "C" long fn_80393194(void** self, char* arg1) {
    struct CbBlock {
        long res;
        long f68;
        long f6c;
        long f70;
        char rest[0x8c - 0x10];
    };
    CbBlock sp64;
    char sp58[12];
    char sp4c[12];
    char sp40[12];
    char sp34[12];
    char sp28[12];
    char sp1c[12];
    long sp18 = 0;
    void* sp14 = 0;
    long sp10 = -1;
    long spC = -1;
    long sp8;
    memset(&sp64, 0, 0x8c);
    fn_803933D8(sp58);
    fn_80393470(sp4c, lbl_80447768);
    fn_80405C9C(self, sp4c, sp58);
    fn_8038F8CC(sp4c, 0);
    fn_80393470(sp40, lbl_80447768 + 0xc);
    fn_80405A9C(self, sp40, &sp18);
    fn_8038F8CC(sp40, 0);
    sp64.f68 = 2;
    fn_804044E4(&sp8, sp58);
    sp64.f6c = sp8;
    sp64.f70 = sp18;
    ((void (*)(void*, const char*, long))fn_80393470)(sp34, lbl_80447768 + 0x1c, sp8);
    fn_80405DA4(self, sp34, &sp14);
    fn_8038F8CC(sp34, 0);
    fn_80393470(sp28, lbl_80447768 + 0x28);
    fn_80405A9C(self, sp28, &sp10);
    fn_8038F8CC(sp28, 0);
    fn_80393470(sp1c, lbl_80447768 + 0x38);
    fn_80405A9C(self, sp1c, &spC);
    fn_8038F8CC(sp1c, 0);
    fn_8038F8CC(sp58, 0);
    CallCallback__3ViDFUlPv(lbl_8054DD84, 0x19FFFF, &sp64);
    if (sp64.res != 0 && sp14 != 0) {
        long var = sp64.res > 0 ? sp10 : spC;
        if (arg1 != 0 && var == *(long*)(arg1 + 0x14) / (long)*(unsigned short*)((char*)sp14 + 0x18)) {
            void* t = ((void* (*)(void*))(((void**)*self)[10]))(self);
            void* r4;
            if (t != 0) {
                r4 = ((void* (*)(void*, void*))(((void**)*(void**)t)[3]))(t, lbl_80551178);
            } else {
                r4 = 0;
            }
            if (r4 != 0 && fn_803C9EE4(sp14, r4) >= 0) {
                ((void (*)(void*, long, long))(((void**)*(void**)sp14)[17]))(sp14, 0, 0);
            }
        }
        fn_803C9874(sp14, var * (long)*(unsigned short*)((char*)sp14 + 0x18), 1, 0);
    }
    return 0;
}

// 0x803933D8: zero three words
extern "C" void fn_803933D8(void* p) {
    for (long i = 0; i < 3; i++) {
        ((long*)p)[i] = 0;
    }
}
