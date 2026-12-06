#include "mgm_mode_core.h"
// Magma core, packet D0590 (0x8039E4D4-0x8039F18C): class-kit constructors and deleting destructors with
// their vtables, a lazily created singleton (0x8039E710), a counted table (vector of pointers + refcounts:
// find/insert, find/erase, release), a string-keyed property setter (0x8039EA1C, basic_string insert), and
// two ViD message builders (0x8039ECB8, 0x8039EE98) that send Target/Command/Int/Float records, and the
// static initialiser (0x8039F0EC) registering two global objects.
// Flags mode: core (-O4,s + peephole + scheduling).

extern "C" {
void* fn_8039F97C(void* self);                       // base-class constructor
void fn_8039F9C0(void* self, short del);             // base-class deleting destructor
void fn_80393470(void* out, const char* name);       // string constructor from a literal
void fn_803933D8(void* p);                           // default string constructor
void fn_8038F8CC(void* s, long del);                 // string destructor
void fn_804044E4(long* out, void* obj);              // object -> integer
void fn_80405A9C(void** self, void* name, long* out);
void fn_80405B9C(void** self, void* name, float* out);
void fn_80405C9C(void** self, void* name, void* obj);
void fn_80405DA4(void** self, void* name, void** out);
void fn_80405F74(void** self, void* name, void* out);
void fn_80406088(void* self, void* name, unsigned char* out);
void fn_803CA100(void* obj, long flag, long n);
void fn_80025028(void* o);
void fn_80025044(void* o, long n);
void fn_80025094(void* p, unsigned long elem, unsigned long count, long grow);
void fn_80025120(void* o);
unsigned long fn_80025230(void* arr, void* elem);    // find-or-insert: index, or -1
void fn_80025548(void* arr, unsigned long idx);      // erase element
void fn_800403C4(void* heap, void* p);               // MEM free
void* fn_800400DC(void* heap, unsigned long size, void* desc);   // MEM alloc
unsigned long* fn_802CC540(long idx);                // table of 0x2C-byte entries (by index)
void fn_8038EEA4(void* obj);                         // release one object
void* fn_8038FAE0();                                 // -> manager object (vtable call target)
void fn_8039A7A4(void* s);
void fn_8039A828(void* s, unsigned long n);
void fn_8039A9F0(void* s, unsigned long pos, unsigned long n, void* b, void* e, void* tag);
void fn_8039A7C4(void* s, long del);
void fn_8039790C(void* s, long del);
void fn_803978C0(void* s, void* src);
void fn_803F3404(void* self, long n, void* s);
void fn_803962D8(void* dst, void* src);
void fn_803961F8(void* self, long n);
void fn_80397010(void* self, unsigned char* src);
void fn_803EFF80(void* self, long del);
void fn_80393778(void* self, unsigned long pos, unsigned long n1, const char* j1, const char* j2, void* tag);
void fn_8039C948(void* self);
void fn_8039C98C(void* self, long del);
void fn_8039BCBC(void* o, long a, long size, const char* name);
void fn_8039BD0C(void* self, long del);
void fprintf(void* f, const char* fmt, ...);
void abort();
void* memset(void* p, long c, unsigned long n);
void* memmove(void* d, const void* s, unsigned long n);
unsigned long strlen(const char* s);
unsigned long wcslen(const wchar_t* s);
void CallCallback__3ViDFUlPv(void* self, unsigned long id, void* data);
void __register_global_object(void* obj, void* dtor, void* chain);
extern char __files[];
}

extern char lbl_80497898[];                 // vtable: class kit A (0x8039E4D4)
extern char lbl_80497950[];                 // vtable: class kit B (0x8039E610, 0x8039E68C)
extern char lbl_80497960[];                 // vtable: class kit C (0x8039E980)
extern char lbl_80497A18[];                 // vtable: class kit D (0x8039EC1C)
extern char lbl_80497AD0[];                 // vtable: class kit E (0x8039EDFC)
extern void (*lbl_8054DA1C)(void*);         // Magma delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma new hook (size, flags)
extern char lbl_804A807C[0x480];            // MEM manager
extern void* lbl_8054DD84;                  // universe / callback object (ViD)
extern void* lbl_8054EBB0;                  // lazily created singleton (0x8039E710)
extern signed char lbl_8054EB8D, lbl_8054EB9F;   // static-init guard bytes
extern unsigned char lbl_8053F284[0x1c];    // registered object (0x1C bytes)
extern unsigned char lbl_8054EB48;          // registered object (small data)
extern char lbl_8053F610[], lbl_8053F61C[]; // __register_global_object chain nodes
extern char lbl_80448950[];                 // "SpecificType<ClassType> ... AllocateChunk"
extern char lbl_80448880[];                 // "Visibility"
extern char lbl_80448938[];                 // "Int Param"
extern char lbl_80448944[];                 // "Float Param"
extern char lbl_804488B8[];                 // "CommandName" / "IntValue" / "FloatValue"
extern char lbl_80448890[];                 // "basic_string::reserve length_error"
extern char lbl_80550ED8[8];                // "Area"
extern char lbl_80550EE0[8];                // "Enable"
extern char lbl_80550EE8[8];                // "Target"
extern char lbl_80550EF0[8];                // "Command"
extern char lbl_8054EE20[8];                // 8-byte small-data object (the string-table argument)
extern float lbl_8054F060;                  // 0.0f

// Virtual slots: slot n sits at byte offset 8 + 4n from the vptr (two header words).
struct MgmV {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(long flag);         // 0x30
    virtual void v11(void* a, void* b, long c);   // 0x34
};

// Table of pointers with 0x10-byte elements and two refcount arrays (see 0x8039E858/0x8039E914).
struct MgmTab {
    unsigned long n0;          // 0x00  live entries (A side)
    unsigned long n4;          // 0x04  live entries (B side)
    void* vptr;                // 0x08  class-kit vtable
    void* dataA;              // 0x0C  elements of A (pointers, stride 0x10)
    unsigned long strideA;    // 0x10
    unsigned long capA;       // 0x14
    unsigned long countA;     // 0x18
    unsigned long pad1C;      // 0x1C
    void* dataB;              // 0x20  elements of B (refcounts, stride 0x24)
    unsigned long strideB;    // 0x24
    unsigned long capB;       // 0x28
    unsigned long countB;     // 0x2C
};

// 0x8039E4D4: class kit constructor (base ctor, vtable)
extern "C" void* fn_8039E4D4(void* self) {
    fn_8039F97C(self);
    *(void**)self = lbl_80497898;
    return self;
}

// 0x8039E510: deleting destructor (base destructor, then delete when del > 0)
extern "C" void* fn_8039E510(void* self, long del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039E570: reads the "Area" object of self and its "Visibility" flag, then forwards the flag to that object
// (fn_803CA100) when it exists; returns 1
extern "C" long fn_8039E570(void* self) {
    unsigned char flag;
    void* obj;
    char sa1c[0xc], s10[0xc];

    flag = 0;
    fn_80393470(sa1c, lbl_80550ED8);
    fn_80405DA4((void**)self, sa1c, (void**)&obj);
    fn_8038F8CC(sa1c, 0);
    fn_80393470(s10, lbl_80448880);
    fn_80406088(self, s10, &flag);
    fn_8038F8CC(s10, 0);
    if (obj != 0) {
        fn_803CA100(obj, flag, 0);
    }
    return 1;
}

// 0x8039E610: container constructor (vtable at +8, two sub-arrays at +0xC and +0x20, counters zeroed)
extern "C" void* fn_8039E610(void* self) {
    MgmTab* t = (MgmTab*)self;
    t->vptr = lbl_80497950;
    fn_80025028(&t->dataA);
    fn_80025028(&t->dataB);
    fn_80025094(&t->dataA, 4, 1, 1);
    fn_80025094(&t->dataB, 4, 1, 1);
    t->n0 = 0;
    t->n4 = 0;
    return self;
}

// 0x8039E68C: deleting destructor of the container (sub-arrays, then MEM free when del > 0)
extern "C" void* fn_8039E68C(void* self, long del) {
    MgmTab* t = (MgmTab*)self;
    if (self) {
        t->vptr = lbl_80497950;
        fn_80025120(&t->dataA);
        fn_80025120(&t->dataB);
        fn_80025044(&t->dataB, -1);
        fn_80025044(&t->dataA, -1);
        if (del > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// 0x8039E710: lazily created singleton (new from the MEM table entry chosen by the lookup, then the constructor)
extern "C" void* fn_8039E710() {
    if (lbl_8054EBB0 == 0) {
        unsigned long* tab = fn_802CC540(0);
        char* mgr = lbl_804A807C;
        unsigned long idx = (tab != 0) ? tab[*(unsigned long*)(mgr + 0x388)] : 0;
        void* p;
        p = fn_800400DC(mgr, 0x34, *(void**)(mgr + idx * 0x2c + 0x3c));
        if (p != 0) {
            p = fn_8039E610(p);
        }
        lbl_8054EBB0 = p;
    }
    return lbl_8054EBB0;
}

// NONMATCHING: 99.9% the key and the one-word slot swap stack slots 0x8/0xC (same logic, layout only)
// 0x8039E78C: find the key among the A-side pointers; if absent, insert it into both sides (refcount 1)
// and count it. Returns 1 when found (or inserted), 0 otherwise.
extern "C" long fn_8039E78C(void* self, void* key) {
    MgmTab* t = (MgmTab*)self;
    void* k = key;
    unsigned long i;
    unsigned long n = t->countA;

    for (i = 0; i < n; i++) {
        if (*(void**)((char*)t->dataA + i * t->strideA) == k) {
            return 1;
        }
    }
    {
        unsigned long one = 1;
        long ok = 0;
        if (fn_80025230(&t->dataA, &k) != -1) {
            if (fn_80025230(&t->dataB, &one) != -1) {
                ok = 1;
            }
        }
        if (ok) {
            t->n0 = t->n0 + 1;
            t->n4 = t->n4 + 1;
        }
        return ok;
    }
}

// 0x8039E858: remove the key from the A side when its refcount is 1 (erase from both sides, counters down)
// and report 1 whenever the key was found
extern "C" long fn_8039E858(void* self, void* key) {
    void* obj;
    unsigned long i = 0;
    MgmTab* t = (MgmTab*)self;

    for (; i < t->countA; i++) {
        obj = *(void**)((char*)t->dataA + i * t->strideA);
        if (obj == key) {
            unsigned long* rc = (unsigned long*)((char*)t->dataB + i * t->strideB);
            if (*rc - 1 == 0) {
                fn_80025548(&t->dataA, i);
                fn_80025548(&t->dataB, i);
                t->n0 = t->n0 - 1;
                if (*(long*)((char*)obj + 0x94) == 0) {
                    t->n4 = t->n4 - 1;
                }
            }
            return 1;
        }
    }
    return 0;
}

// 0x8039E914: release every A-side object that is not flagged, counting the B side down
extern "C" void fn_8039E914(void* self) {
    MgmTab* t = (MgmTab*)self;
    unsigned long i;
    for (i = 0; i < t->countA; i++) {
        void* obj = *(void**)((char*)t->dataA + i * t->strideA);
        if (*(long*)((char*)obj + 0x94) == 0) {
            fn_8038EEA4(obj);
            t->n4 = t->n4 - 1;
        }
    }
}

// 0x8039E980: class kit constructor (base ctor, vtable)
extern "C" void* fn_8039E980(void* self) {
    fn_8039F97C(self);
    *(void**)self = lbl_80497960;
    return self;
}

// 0x8039E9BC: deleting destructor (base destructor, then delete hook when del > 0)
extern "C" void* fn_8039E9BC(void* self, long del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// NONMATCHING: 88.6% the original keeps the string address and the source pointer in registers across the whole
// function and has a 0x20-byte local area (this has 0x10); the logic (MSL basic_string growth, short/long form,
// insert of the literal, then the virtual call) is verified block by block against the asm
// 0x8039EA1C: builds a basic_string from the literal "Enable" (MSL short/long form, flag bit in byte 0),
// passes it with the flag byte to the object lookup of self, and sends the flag through the manager's virtual
// slot 0x30. The tag byte is read from a stack slot the original never writes here (uninitialised, as in the asm).
// basic_string object as laid out on the stack at 0x14 (short form: flag byte + inline chars; long form: capacity/flag
// word, size, data pointer); its fields stay in memory because the object is passed by address
struct MgmStr {
    unsigned long w0;             // 0x00: flag bit 31 (long form) + capacity, or flag + size (short form)
    unsigned long wsize;          // 0x04: size (long form)
    void* wptr;                   // 0x08: data pointer (long form)
};

extern "C" long fn_8039EA1C(void* self) {
    unsigned char t8;             // 0x08: never written here (uninitialised, as in the asm)
    unsigned char tag;            // 0x0c: copy of t8, passed to fn_80393778
    unsigned char flag;           // 0x10
    MgmStr s;                     // 0x14
    MgmStr* ps = &s;
    unsigned long slen;           // r28: strlen of the literal (used for the end pointer)
    unsigned long len;            // r24: max(length, size)
    unsigned long size;           // r29
    unsigned long cap;            // r3
    unsigned long newcap;         // r26
    unsigned long isLong;         // r25
    unsigned long newLong;        // r24 (reuses the len register)
    char* src = lbl_80550EE0;
    char* dst;
    char* old;
    unsigned char* b0;

    flag = 1;
    fn_803933D8(ps);
    slen = strlen(src);
    if (slen > 0x7FFFFFFE) {
        fprintf(__files + 0xA0, lbl_80448890);
        abort();
    }
    b0 = (unsigned char*)ps;
    isLong = ps->w0 >> 31;
    if (isLong == 0) {
        size = b0[0] & 0x7F;
        cap = 0xB;
    } else {
        size = ps->wsize;
        cap = ps->w0 & 0x7FFFFFFF;
    }
    len = slen;
    if (len < size) {
        len = size;
    }
    if (len + 1 > 0xB) {
        newcap = (len + 0x10) & 0xFFFFFFF0;
    } else {
        newcap = 0xB;
    }
    if (newcap != cap) {
        if (newcap == 0xB) {
            old = (char*)ps->wptr;
            dst = (char*)ps + 1;
            newLong = 0;
            goto copy;
        }
        if (newcap > cap) {
            dst = (char*)lbl_8054DA18(newcap, 0);
        } else {
            dst = (char*)lbl_8054DA18(newcap, 0);
            if (dst == 0) {
                goto done;
            }
        }
        newLong = 1;
        if (isLong != 0) {
            old = (char*)ps->wptr;
        } else {
            old = (char*)ps + 1;
        }
copy:
        memmove(dst, old, size);
        dst[size] = 0;
        if (isLong != 0) {
            lbl_8054DA1C(old);
        }
        ps->w0 = (ps->w0 & 0x7FFFFFFF) | (newLong << 31);
        if (newLong == 0) {
            b0[0] = (unsigned char)((b0[0] & ~0x7F) | (size & 0x7F));
        } else {
            ps->wptr = dst;
            ps->wsize = size;
            ps->w0 = (ps->w0 & 0x80000000) | (newcap & 0x7FFFFFFF);
        }
    }
done:
    tag = t8;
    fn_80393778(ps, 0, 0, src, src + slen, &tag);
    fn_80406088(self, ps, &flag);
    fn_8038F8CC(ps, 0);
    ((MgmV*)fn_8038FAE0())->v10(flag);
    return 0;
}

// 0x8039EC1C: class kit constructor (base ctor, vtable)
extern "C" void* fn_8039EC1C(void* self) {
    fn_8039F97C(self);
    *(void**)self = lbl_80497A18;
    return self;
}

// 0x8039EC58: deleting destructor (base destructor, then delete hook when del > 0)
extern "C" void* fn_8039EC58(void* self, long del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// NONMATCHING: 90.0% register and stack-slot placement of the locals (the lis of the name table is hoisted in the original)
// 0x8039ECB8: builds a 0x8C-byte record {0, 4, CommandName object, int, 0/-1 flag byte of arg, float} and
// sends it to the ViD callback 0x19FFFF. Returns 0.
extern "C" long fn_8039ECB8(void** self, void* arg) {
    long msg[0x8c / 4];
    float f0c = lbl_8054F060;
    char* names = lbl_804488B8;
    long i10 = 0;
    long l8;
    char s38[0xc], s2c[0xc], s20[0xc], s14[0xc];

    memset(msg, 0, 0x8c);
    fn_803933D8(s38);
    fn_80393470(s2c, names);                          // "CommandName"
    fn_80405C9C(self, s2c, s38);
    fn_8038F8CC(s2c, 0);
    fn_80393470(s20, names + 0xc);                    // "IntValue"
    fn_80405A9C(self, s20, &i10);
    fn_8038F8CC(s20, 0);
    fn_80393470(s14, names + 0x18);                   // "FloatValue"
    fn_80405B9C(self, s14, &f0c);
    fn_8038F8CC(s14, 0);
    msg[1] = 4;
    fn_804044E4(&l8, s38);
    msg[2] = l8;
    msg[3] = i10;
    msg[4] = arg != 0 ? (long)((unsigned char*)arg)[0xc] : -1;
    *(float*)&msg[6] = f0c;
    fn_8038F8CC(s38, 0);
    CallCallback__3ViDFUlPv(lbl_8054DD84, 0x19FFFF, msg);
    return 0;
}

// 0x8039EDFC: class kit constructor (base ctor, vtable)
extern "C" void* fn_8039EDFC(void* self) {
    fn_8039F97C(self);
    *(void**)self = lbl_80497AD0;
    return self;
}

// 0x8039EE38: deleting destructor (base destructor, then delete hook when del > 0)
extern "C" void* fn_8039EE38(void* self, long del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// NONMATCHING: 91.3% register and stack layout of the locals and initialisers (the logic of every branch is verified)
// 0x8039EE98: sends the "Target / Command / Int Param / Float Param" record to the ViD callback; when the
// callback reports a wide-string value (not 0 or 1) it is copied into a string, and a 0x10-byte record
// {string, 0x15, -1, 1} is passed with the object of the lookup to its virtual slot 0x34. Returns 1.
struct MgmRec34 { void* a; long b; long c; unsigned char d; };

extern "C" long fn_8039EE98(void** self) {
    long msg[0x8c / 4];
    char s74[0xc], s5c[0xc], s50[0xc], s44[0xc], s38[0xc];
    long i20 = 0;
    float f1c = lbl_8054F060;
    void* p18 = 0;
    long l14;
    MgmRec34 rec;

    memset(msg, 0, 0x8c);
    fn_803933D8(s74);
    fn_80393470(s5c, lbl_80550EE8);                   // "Target"
    fn_80405F74(self, s5c, &p18);
    fn_8038F8CC(s5c, 0);
    fn_80393470(s50, lbl_80550EF0);                   // "Command"
    fn_80405C9C(self, s50, s74);
    fn_8038F8CC(s50, 0);
    fn_80393470(s44, lbl_80448938);                   // "Int Param"
    fn_80405A9C(self, s44, &i20);
    fn_8038F8CC(s44, 0);
    fn_80393470(s38, lbl_80448944);                   // "Float Param"
    fn_80405B9C(self, s38, &f1c);
    fn_8038F8CC(s38, 0);
    msg[1] = 5;
    fn_804044E4(&l14, s74);
    msg[2] = l14;
    msg[3] = i20;
    *(float*)&msg[6] = f1c;
    fn_8038F8CC(s74, 0);
    CallCallback__3ViDFUlPv(lbl_8054DD84, 0x19FFFF, msg);
    if (p18 != 0) {
        long r31 = msg[0];
        if (r31 != 1 && r31 != 0) {
            char s68[0xc], s80[0xc], s10[0x10];
            unsigned long len;
            volatile unsigned char b8;   // uninitialised read (the asm loads a stack byte that is never written)
            unsigned char tag;
            void* obj;
            MgmRec34* pr = &rec;
            fn_8039A7A4(s68);
            len = wcslen((const wchar_t*)r31);
            fn_8039A828(s68, len);
            tag = b8;
            fn_8039A9F0(s68, 0, 0, (void*)r31, (void*)((char*)r31 + len * 2), &tag);
            fn_803F3404(s10, 0x15, lbl_8054EE20);
            fn_803962D8(pr, s10);
            fn_803961F8(s10, -1);
            pr->b = 0x15;
            pr->c = -1;
            pr->d = 1;
            obj = p18;
            fn_803978C0(s80, s68);
            ((MgmV*)obj)->v11(pr, s80, 0);
            fn_8039790C(s80, -1);
            fn_803961F8(pr, -1);
            fn_8039A7C4(s68, 0);
        }
    }
    return 1;
}

// 0x8039F0EC: static initialiser: registers two global objects (0x1C-byte object with its ctor fn_8039BCBC,
// and the 1-word-sized object of fn_8039C948) with their destructors, once per guard byte
extern "C" void fn_8039F0EC() {
    if (lbl_8054EB8D == 0) {
        fn_8039BCBC(lbl_8053F284, 0, 0x20, lbl_80448950);
        __register_global_object(lbl_8053F284, (void*)fn_8039BD0C, lbl_8053F610);
        lbl_8054EB8D = 1;
    }
    if (lbl_8054EB9F == 0) {
        fn_8039C948(&lbl_8054EB48);
        __register_global_object(&lbl_8054EB48, (void*)fn_8039C98C, lbl_8053F61C);
        lbl_8054EB9F = 1;
    }
}
