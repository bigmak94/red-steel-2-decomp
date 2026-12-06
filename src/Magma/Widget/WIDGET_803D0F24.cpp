// Magma widget TU at 0x803D0F24 (packet D0679): pointer-to-member helpers, the widget constructor (eight child
// records of 0x3C bytes), flag/value setters, and the "dispatch to a child record" handlers: a busy flag in the
// record, a request block built from the key, a backwards walk over a pointer vector (virtual slot predicate and
// member-pointer call), then a virtual call on the record's object. Speed mode = the default "magma" profile.

// The widget layout is only partly known: fields are accessed by raw offsets.
#define U8(p, o)  (*(unsigned char*)((char*)(p) + (o)))
#define U16(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTR(p, o) (*(void**)((char*)(p) + (o)))
#define VSLOT(obj, off) ((*(void***)(obj))[(off) / 4])

struct PMF_Target { void method(long, long); };
typedef void (PMF_Target::*PMF)(long, long);
struct PTarget { int method(long, long); };
typedef int (PTarget::*PMFI)(long, long);
struct Pmf12 { PMFI pmf; unsigned long w8; };    // 12-byte block: pointer-to-member (8 bytes) and one word
struct Tri { unsigned long a, b, c; };
struct RBits { unsigned char b7 : 1, b6 : 1, b5 : 1, b4 : 1, b3 : 1, b2 : 1, b1 : 1, b0 : 1; };
struct VecP { void** begin; long count; };       // {begin, count} pointer vector (at +0x50 of a widget)

// Virtual slots used by the handlers: slot N of this table is at offset 8 + 4*N (two header words).
struct VS {
    virtual void v0();
    virtual long v1(void* a);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual long v21(void* a);
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual long v25();
    virtual long v26();
    virtual long v27();
    virtual long v28();
    virtual long v29();
    virtual long v30();
    virtual long v31();
    virtual void v32();
    virtual long v33(void* a, void* b);
    virtual long v34(void* a, void* b);
    virtual long v35(void* a, void* b);
    virtual long v36(void* a, void* b);
    virtual long v37(void* a, void* b);
};

typedef long (*VCall0)(void* self);
typedef long (*VCall2)(void* self, void* a);
typedef long (*VCall3)(void* self, void* a, void* b);
typedef void* (*VCallRet2)(void* self, void* a);

extern "C" {
void __ptmf_scall(long a, long b, long c, long d);
void fn_803C9040(void* self);                    // base-class constructor
void fn_803D3B68(void* rec);                     // constructor of one 0x3C child record
void fn_803B7D50(void* p);
void fn_803B7DD8(void* p);
void fn_803A1D40(void* p);
void fn_803CA0DC(void* self, void* tmp);
long fn_803B7EFC(void* p);
void fn_803B7EF0(void* dst, void* src);
void fn_803CBA48(void* dst, void* first, void* last, void* tmp);
void fn_803C92AC(void* self, void* src);
void fn_803B7E30(void* it, void* container);
void* fn_803B7DF8(void* it);
void* fn_803B7DE4(void* it);
void fn_803B7F80(void* dst, void* key, void* val);
void fn_803B7DF0(void* it);
long fn_803B7E04(void* it);
void fn_803A00FC(void* self, long k, void* blk);
void fn_803A0DE0(void* obj, long del);           // destructor of a local block (del = 0)
void fn_803D14E4(unsigned char* p);
void fn_803D14F0(void* p);
void* fn_803D3A90(void* self, unsigned char* idx);
void fn_803D5020(void* self, void* obj, void* blk, void* b, unsigned char* k, void* key, unsigned long w);
long fn_803D6158(void* self, void* p, void* b);
void fn_803DAC44(void* p);
long fn_803D5B9C(void* self, void* obj, long z);
void fn_803D4FA4(void* self, short* p);
void fn_803D13C8(void* self, void* pmf12, void* arg2, void* arg3);
void fn_803D1B64(void* self, void* pmf12, void* arg2, void* arg3);
extern char lbl_8049B308[];
extern char lbl_8049B268[], lbl_8049B274[], lbl_8049B280[], lbl_8049B28C[], lbl_8049B298[];
extern unsigned long lbl_805512C0;
}

// 0x803D0F24: calls the pmf stored at holder+0xC on self with (a, b) (runtime __ptmf_scall4)
// NONMATCHING: 99.6% the original calls fn_802A61B4 (__ptmf_scall4, the 4-byte-pmf helper), this build calls __ptmf_scall
extern "C" void fn_803D0F24(PMF_Target* self, void* holder, long a, long b) {
    (self->*(*(PMF*)((char*)holder + 0xC)))(a, b);
}

// 0x803D0F58: calls the pmf stored at self+0x18 on obj with (a, b) (runtime __ptmf_scall)
extern "C" void fn_803D0F58(void* self, PMF_Target* obj, long a, long b) {
    (obj->*(*(PMF*)((char*)self + 0x18)))(a, b);
}

// NONMATCHING: 91.9% the loop and the local block keep one register more than the original (268 vs 252 bytes)
// 0x803D0F90: constructor of the widget: base, vtable, eight 0x3C child records (index byte at +0),
// two sub-objects at +0x23C/+0x244, flag bits at +0x250, then the child index bytes.
struct WFlags { unsigned char hi : 1; unsigned char b6 : 1; unsigned char rest : 6; };
extern "C" void* fn_803D0F90(void* self) {
    fn_803C9040(self);
    PTR(self, 0) = lbl_8049B308;
    U32(self, 0x54) = 0;
    U8(self, 0x58) = 0;
    for (char* p = (char*)self + 0x5C; p < (char*)self + 0x23C; p += 0x3C) {
        fn_803D3B68(p);
    }
    fn_803B7D50((char*)self + 0x23C);
    fn_803B7DD8((char*)self + 0x240);
    fn_803A1D40((char*)self + 0x244);
    ((WFlags*)((char*)self + 0x250))->hi = 0;
    ((WFlags*)((char*)self + 0x250))->b6 = 1;
    short tmp[4];
    tmp[0] = 0;
    tmp[1] = 0;
    tmp[2] = 0;
    tmp[3] = 0;
    fn_803CA0DC(self, tmp);
    U8(self, 0x5C) = 0;
    U8(self, 0x98) = 1;
    U8(self, 0xD4) = 2;
    U8(self, 0x110) = 3;
    U8(self, 0x14C) = 4;
    U8(self, 0x188) = 5;
    U8(self, 0x1C4) = 6;
    U8(self, 0x200) = 7;
    return self;
}

// 0x803D108C: tail call of the virtual slot 0x5C of b with (b, a)
extern "C" void* fn_803D108C(void* a, void* b) {
    return (void*)((VS*)b)->v21(a);
}

// 0x803D10A8: empty
extern "C" void fn_803D10A8() {}

// 0x803D10AC: same code as fn_803D108C
extern "C" void* fn_803D10AC(void* a, void* b) {
    return (void*)((VS*)b)->v21(a);
}

// 0x803D10C8: empty
extern "C" void fn_803D10C8() {}

// NONMATCHING: 82.6% logic checked against the asm; the flag bit is a bitfield copy, the frame differs (244 vs 236 bytes)
// 0x803D10CC: copies the flag bit 0x40, the vector at +0x244 and the map at +0x23C from src to self
extern "C" void fn_803D10CC(void* self, void* src) {
    fn_803C92AC(self, src);
    ((RBits*)((char*)self + 0x250))->b6 = ((RBits*)((char*)src + 0x250))->b6;
    if ((char*)self + 0x244 != (char*)src + 0x244) {
        char* first = (char*)PTR(src, 0x244);
        unsigned char tmp = 0;
        fn_803CBA48((char*)self + 0x244, first, first + U32(src, 0x248) * 4, &tmp);
    }
    if (fn_803B7EFC((char*)src + 0x23C)) {
        fn_803B7EF0((char*)self + 0x23C, (char*)src + 0x23C);
        return;
    }
    char it[8];
    fn_803B7E30(it, (char*)src + 0x23C);
    while (fn_803B7E04(it) == 0) {
        unsigned long val = *(unsigned long*)((char*)fn_803B7DF8(it) + 8);
        fn_803B7F80((char*)self + 0x23C, fn_803B7DE4(it), &val);
        fn_803B7DF0(it);
    }
}

// 0x803D11B8: stores the word at +0x54
extern "C" void fn_803D11B8(void* self, unsigned long v) {
    U32(self, 0x54) = v;
}

// NONMATCHING: 92.2% logic checked against the asm; the frame differs by 4 bytes (516 vs 520); the pragma selects the _savegpr-style prologue of the original
// 0x803D11C0: dispatch of one request through record key[6] (busy flag at +0x90): request block with the key
// pointer (fn_803A00FC slot 3), the walk (fn_803D13C8, pmf lbl_8049B268), the record's object virtual slot 0x8C,
// then fn_803D5020 on success. Result flags as one-bit stores (asm: seven rlwimi, bit 0x40 kept).
#pragma use_lmw_stmw off
extern "C" long fn_803D11C0(void* self, unsigned char* key, void* b) {
    char* rec = (char*)self + key[6] * 0x3C;
    if (U8(rec, 0x90)) {
        return 0;
    }
    U8(rec, 0x90) = 1;
    unsigned char req[0x34];
    U32(req, 0x04) = 0;
    U16(req, 0x08) = 0;
    U16(req, 0x0A) = 0;
    U8(req, 0x0C) = 0xFF;
    U32(req, 0x10) = 0;
    U32(req, 0x14) = (unsigned long)-1;
    U32(req, 0x18) = 0;
    U32(req, 0x1C) = 0;
    U32(req, 0x20) = 0;
    U32(req, 0x24) = 0;
    U32(req, 0x28) = 0;
    U32(req, 0x2C) = 0;
    U32(req, 0x30) = 0;
    *(void**)req = key;
    fn_803A00FC(self, 3, req);
    Tri pm = *(Tri*)lbl_8049B268;
    fn_803D13C8(self, &pm, self, key);
    if (PTR(rec, 0x64) != 0) {
        U8(rec, 0x90) = 0;
        return 0;
    }
    unsigned char k6 = key[6];
    void* obj = fn_803D3A90(self, &k6);
    if (obj == 0) {
        U8(rec, 0x90) = 0;
        return 0;
    }
    unsigned char res[0x14];
    fn_803D14F0(res);
    U32(res, 0x0C) = 4;
    fn_803D14E4(res + 0x10);
    fn_803D14E4(res + 0x11);
    RBits* rf = (RBits*)(res + 0x12);
    rf->b7 = 0;
    rf->b5 = 0;
    rf->b4 = 0;
    rf->b3 = 0;
    rf->b2 = 0;
    rf->b1 = 0;
    rf->b0 = 0;
    long r = ((VS*)obj)->v33(key, res);
    if (r != 0) {
        unsigned char k8 = key[6];
        fn_803D5020(self, obj, res, b, &k8, key, U32(key, 8));
    }
    {
        char* lp = (char*)res;
        if (lp) if (lp) if (lp) if (lp) if (lp) fn_803A0DE0(lp, 0);
    }
    U8(rec, 0x90) = 0;
    return r;
}

// NONMATCHING: 61.9% the walk loop shape (iterator kept on the stack, vtable global reloaded) differs; 228 vs 284 bytes
// 0x803D13C8: walks the vector at self+0x50 backwards: for each element, the virtual slot 0xC (with
// lbl_805512C0) gives an object, then the pointer-to-member copied from pmf12 is called on it with
// (arg2, arg3); the walk stops when that call returns non-zero.
extern "C" void fn_803D13C8(void* self, void* pmf12, void* arg2, void* arg3) {
    Pmf12 pm = *(Pmf12*)pmf12;
    VecP* v = *(VecP**)((char*)self + 0x50);
    if (v != 0) {
        void** it = v->begin + v->count;
        while (it != v->begin) {
            --it;
            void* e = *it;
            void* obj = 0;
            if (e != 0) {
                obj = (void*)((VS*)e)->v1((void*)lbl_805512C0);
            }
            if (obj == 0 || (((PTarget*)obj)->*pm.pmf)((long)arg2, (long)arg3) == 0) {
                continue;
            }
            break;
        }
    }
}

// 0x803D14E4: byte = 0xFF
extern "C" void fn_803D14E4(unsigned char* p) {
    *p = 0xFF;
}

// 0x803D14F0: three words = 0
extern "C" void fn_803D14F0(void* p) {
    Tri* t = (Tri*)p;
    t->a = 0;
    t->b = 0;
    t->c = 0;
}

// 0x803D1504: predicate: byte at +0xC, then the virtual slot 0x6C
extern "C" long fn_803D1504(void* self) {
    long r = 0;
    if (U8(self, 0xC) != 0) {
        if (((VS*)self)->v25() != 0) r = 1;
    }
    return r;
}

// 0x803D1558: dispatch through record key[6] (busy flag at +0x91), key block at fn_803A00FC slot 4, the walk
// calls the pmf with (self, key), the record's object (+0x64) gets slot 0x90 and fn_803D5020
// NONMATCHING: 66.1% the walk is inline here (the original calls the pmf with self and key); the stack layout differs (628 vs 776 bytes)
#pragma use_lmw_stmw reset
extern "C" long fn_803D1558(void* self, unsigned char* key, void* arg2) {
    char* rec = (char*)self + key[6] * 0x3C;
    if (U8(rec, 0x91)) {
        return 0;
    }
    U8(rec, 0x91) = 1;
    unsigned char req[0x34];
    U32(req, 0x04) = 0;
    U16(req, 0x08) = 0;
    U16(req, 0x0A) = 0;
    U8(req, 0x0C) = 0xFF;
    U32(req, 0x10) = 0;
    U32(req, 0x14) = (unsigned long)-1;
    U32(req, 0x18) = 0;
    U32(req, 0x1C) = 0;
    U32(req, 0x20) = 0;
    U32(req, 0x24) = 0;
    U32(req, 0x28) = 0;
    U32(req, 0x2C) = 0;
    U32(req, 0x30) = 0;
    *(void**)req = key;
    fn_803A00FC(self, 4, req);
    Pmf12 pm = *(Pmf12*)lbl_8049B274;
    VecP* v = *(VecP**)((char*)self + 0x50);
    if (v != 0) {
        void** it = v->begin + v->count;
        while (it != v->begin) {
            --it;
            void* e = *it;
            void* obj = 0;
            if (e != 0) {
                obj = (void*)((VS*)e)->v1((void*)lbl_805512C0);
            }
            if (obj == 0 || (((PTarget*)obj)->*pm.pmf)((long)self, (long)key) == 0) {
                continue;
            }
            break;
        }
    }
    if (PTR(rec, 0x64) == 0 || fn_803D6158(self, (char*)rec + 0x68, key) == 0) {
        unsigned char k6 = key[6];
        if (fn_803D3A90(self, &k6) != 0) {
            fn_803DAC44(key);
        }
        U8(rec, 0x91) = 0;
        return 0;
    }
    void* obj = PTR(rec, 0x64);
    unsigned char res[0x14];
    fn_803D14F0(res);
    U32(res, 0x0C) = 4;
    fn_803D14E4(res + 0x10);
    fn_803D14E4(res + 0x11);
    U8(res, 0x12) &= 0x40;
    if ((U8(arg2, 0x12) >> 7) & 1) {
        U8(res, 0x12) |= 0x80;
    }
    long r = ((VS*)obj)->v34(key, res);
    if (r != 0) {
        unsigned char k8 = key[6];
        fn_803D5020(self, obj, res, arg2, &k8, key, U32(key, 8));
    }
    {
        char* lp = (char*)res;
        if (lp) if (lp) if (lp) if (lp) if (lp) fn_803A0DE0(lp, 0);
    }
    U8(rec, 0x91) = 0;
    return r;
}

// 0x803D1860: predicate: byte at +0xC, then the virtual slot 0x70
extern "C" long fn_803D1860(void* self) {
    long r = 0;
    if (U8(self, 0xC) != 0) {
        if (((VS*)self)->v26() != 0) r = 1;
    }
    return r;
}

// 0x803D18B4: dispatch through record key[8] (busy flag at +0x92): request block (fn_803A00FC slot 5) from
// the key, the walk fn_803D1B64 (pmf lbl_8049B280), the record keeps the object (+0x78) and the key
// (+0x7C..+0x8C), then the object's virtual slot 0x94 on a block with the key halfwords (fn_803D4FA4).
// NONMATCHING: 77.2% logic checked against the asm; the frame (req at 0x44, blk at 0x20, res at 0x30) and the walk loop are not byte-exact
extern "C" long fn_803D18B4(void* self, unsigned char* key, void* arg2) {
    char* rec = (char*)self + key[8] * 0x3C;
    if (U8(rec, 0x92)) {
        return 0;
    }
    U8(rec, 0x92) = 1;
    unsigned char req[0x34];
    U32(req, 0x00) = 0;
    U32(req, 0x04) = 0;
    U16(req, 0x08) = 0;
    U16(req, 0x0A) = 0;
    U8(req, 0x0C) = 0xFF;
    U32(req, 0x10) = 0;
    U32(req, 0x14) = (unsigned long)-1;
    U32(req, 0x18) = 0;
    U32(req, 0x1C) = 0;
    U32(req, 0x20) = 0;
    U32(req, 0x24) = 0;
    U32(req, 0x28) = 0;
    U32(req, 0x2C) = 0;
    U32(req, 0x30) = 0;
    U32(req, 0x04) = U32(key, 0);
    U32(req, 0x08) = U32(key, 4);
    U8(req, 0x0C) = key[8];
    U32(req, 0x10) = U32(key, 0xC);
    fn_803A00FC(self, 5, req);
    Tri pm = *(Tri*)lbl_8049B280;
    fn_803D1B64(self, &pm, self, key);
    if (PTR(rec, 0x7C) != 0) {
        U8(rec, 0x92) = 0;
        return 0;
    }
    void* obj = PTR(rec, 0x78);
    if (obj == 0) {
        U8(rec, 0x92) = 0;
        return 0;
    }
    if (fn_803D5B9C(self, obj, 0) == 0) {
        U8(rec, 0x92) = 0;
        return 0;
    }
    PTR(rec, 0x7C) = obj;
    U32(rec, 0x80) = U32(key, 0);
    U32(rec, 0x84) = U32(key, 4);
    U8(rec, 0x88) = key[8];
    U32(rec, 0x8C) = U32(key, 0xC);
    unsigned char res[0x14];
    fn_803D14F0(res);
    U32(res, 0x0C) = 4;
    fn_803D14E4(res + 0x10);
    fn_803D14E4(res + 0x11);
    U8(res, 0x12) &= 0x40;
    short spC[2];
    spC[0] = *(short*)(key + 4);
    spC[1] = *(short*)(key + 6);
    fn_803D4FA4(self, spC);
    unsigned char blk[0x10];
    U32(blk, 0x00) = U32(key, 0);
    U16(blk, 0x04) = (unsigned short)*(short*)(key + 4);
    U16(blk, 0x06) = (unsigned short)*(short*)(key + 6);
    U8(blk, 0x08) = key[8];
    U32(blk, 0x0C) = U32(key, 0xC);
    U16(blk, 0x04) = (unsigned short)spC[0];
    U16(blk, 0x06) = (unsigned short)spC[1];
    long r = ((VS*)obj)->v35(blk, res);
    if (r != 0) {
        unsigned char k8 = blk[8];
        fn_803D5020(self, obj, res, arg2, &k8, 0, U32(blk, 0x0C));
    }
    {
        char* lp = (char*)res;
        if (lp) if (lp) if (lp) if (lp) if (lp) fn_803A0DE0(lp, 0);
    }
    U8(rec, 0x92) = 0;
    return r;
}

// NONMATCHING: 61.9% same walk as fn_803D13C8 (the original is a separate copy with the same loop shape difference)
// 0x803D1B64: same code as fn_803D13C8 (the walk with the pmf copied from the first argument)
extern "C" void fn_803D1B64(void* self, void* pmf12, void* arg2, void* arg3) {
    Pmf12 pm = *(Pmf12*)pmf12;
    VecP* v = *(VecP**)((char*)self + 0x50);
    if (v != 0) {
        void** it = v->begin + v->count;
        while (it != v->begin) {
            --it;
            void* e = *it;
            void* obj = 0;
            if (e != 0) {
                obj = (void*)((VS*)e)->v1((void*)lbl_805512C0);
            }
            if (obj == 0 || (((PTarget*)obj)->*pm.pmf)((long)arg2, (long)arg3) == 0) {
                continue;
            }
            break;
        }
    }
}

// 0x803D1C80: predicate: byte at +0xC, then the virtual slot 0x74
extern "C" long fn_803D1C80(void* self) {
    long r = 0;
    if (U8(self, 0xC) != 0) {
        if (((VS*)self)->v27() != 0) r = 1;
    }
    return r;
}

// NONMATCHING: 69.6% logic checked against the asm (request block, key copies, slot 0x98 on blk, fn_803D5020 args); the walk loop and the frame differ (708 vs 844 bytes)
// 0x803D1CD4: dispatch through record key[8] (busy flag at +0x93): request block (fn_803A00FC slot 6) from
// the key, the walk over the vector with pmf lbl_8049B28C, the record's object (+0x7C) with its slot 0x98
// (fn_803D5020 on success). Request block, key copies and result block follow the asm order.
extern "C" long fn_803D1CD4(void* self, unsigned char* key, void* arg2) {
    char* rec = (char*)self + key[8] * 0x3C;
    if (U8(rec, 0x93)) {
        return 0;
    }
    U8(rec, 0x93) = 1;
    unsigned char req[0x34];
    U32(req, 0x00) = 0;
    U32(req, 0x04) = 0;
    U16(req, 0x08) = 0;
    U16(req, 0x0A) = 0;
    U8(req, 0x0C) = 0xFF;
    U32(req, 0x10) = 0;
    U32(req, 0x14) = (unsigned long)-1;
    U32(req, 0x18) = 0;
    U32(req, 0x1C) = 0;
    U32(req, 0x20) = 0;
    U32(req, 0x24) = 0;
    U32(req, 0x28) = 0;
    U32(req, 0x2C) = 0;
    U32(req, 0x30) = 0;
    U32(req, 0x04) = U32(key, 0);
    U32(req, 0x08) = U32(key, 4);
    U8(req, 0x0C) = key[8];
    U32(req, 0x10) = U32(key, 0xC);
    fn_803A00FC(self, 6, req);
    Tri pm = *(Tri*)lbl_8049B28C;
    VecP* v = *(VecP**)((char*)self + 0x50);
    if (v != 0) {
        void** it = v->begin + v->count;
        while (it != v->begin) {
            --it;
            void* e = *it;
            void* obj = 0;
            if (e != 0) {
                obj = (void*)((VS*)e)->v1((void*)lbl_805512C0);
            }
            if (obj == 0 || (((PTarget*)obj)->*(*(PMFI*)&pm))((long)self, (long)key) == 0) {
                continue;
            }
            break;
        }
    }
    void* obj = PTR(rec, 0x7C);
    if (obj == 0) {
        U8(rec, 0x93) = 0;
        return 0;
    }
    if (U32(rec, 0x80) != U32(key, 0)) {
        U8(rec, 0x93) = 0;
        return 0;
    }
    PTR(rec, 0x7C) = 0;
    unsigned char res[0x14];
    fn_803D14F0(res);
    U32(res, 0x0C) = 4;
    fn_803D14E4(res + 0x10);
    fn_803D14E4(res + 0x11);
    U8(res, 0x12) &= 0x40;
    if ((U8(arg2, 0x12) >> 7) & 1) {
        U8(res, 0x12) |= 0x80;
    }
    short spC[2];
    spC[0] = *(short*)(key + 4);
    spC[1] = *(short*)(key + 6);
    fn_803D4FA4(self, spC);
    unsigned char blk[0x10];
    U32(blk, 0x00) = U32(key, 0);
    U16(blk, 0x04) = (unsigned short)*(short*)(key + 4);
    U16(blk, 0x06) = (unsigned short)*(short*)(key + 6);
    U8(blk, 0x08) = key[8];
    U32(blk, 0x0C) = U32(key, 0xC);
    U16(blk, 0x04) = (unsigned short)spC[0];
    U16(blk, 0x06) = (unsigned short)spC[1];
    long r = ((VS*)obj)->v36(blk, res);
    if (r != 0) {
        unsigned char k8 = blk[8];
        fn_803D5020(self, obj, res, arg2, &k8, 0, U32(blk, 0x0C));
    }
    {
        char* lp = (char*)res;
        if (lp) if (lp) if (lp) if (lp) if (lp) fn_803A0DE0(lp, 0);
    }
    U8(rec, 0x93) = 0;
    return r;
}

// 0x803D2020: predicate: byte at +0xC, then the virtual slot 0x78
extern "C" long fn_803D2020(void* self) {
    long r = 0;
    if (U8(self, 0xC) != 0) {
        if (((VS*)self)->v28() != 0) r = 1;
    }
    return r;
}

// NONMATCHING: 66.4% logic checked against the asm (request block, key copies, slot 0x9C on blk); the walk loop and the frame differ (652 vs 772 bytes)
// 0x803D2074: dispatch through record key[8] (busy flag at +0x95): request block (fn_803A00FC slot 7) from
// the key, the walk over the vector with pmf lbl_8049B298, the record's object (+0x78) with its slot 0x9C
// (fn_803D5020 on success). Like fn_803D1CD4 without the record key check and without the arg2 flag copy.
extern "C" long fn_803D2074(void* self, unsigned char* key, void* arg2) {
    char* rec = (char*)self + key[8] * 0x3C;
    if (U8(rec, 0x95)) {
        return 0;
    }
    U8(rec, 0x95) = 1;
    unsigned char req[0x34];
    U32(req, 0x00) = 0;
    U32(req, 0x04) = 0;
    U16(req, 0x08) = 0;
    U16(req, 0x0A) = 0;
    U8(req, 0x0C) = 0xFF;
    U32(req, 0x10) = 0;
    U32(req, 0x14) = (unsigned long)-1;
    U32(req, 0x18) = 0;
    U32(req, 0x1C) = 0;
    U32(req, 0x20) = 0;
    U32(req, 0x24) = 0;
    U32(req, 0x28) = 0;
    U32(req, 0x2C) = 0;
    U32(req, 0x30) = 0;
    U32(req, 0x04) = U32(key, 0);
    U32(req, 0x08) = U32(key, 4);
    U8(req, 0x0C) = key[8];
    U32(req, 0x10) = U32(key, 0xC);
    fn_803A00FC(self, 7, req);
    Tri pm = *(Tri*)lbl_8049B298;
    VecP* v = *(VecP**)((char*)self + 0x50);
    if (v != 0) {
        void** it = v->begin + v->count;
        while (it != v->begin) {
            --it;
            void* e = *it;
            void* obj = 0;
            if (e != 0) {
                obj = (void*)((VS*)e)->v1((void*)lbl_805512C0);
            }
            if (obj == 0 || (((PTarget*)obj)->*(*(PMFI*)&pm))((long)self, (long)key) == 0) {
                continue;
            }
            break;
        }
    }
    void* obj = PTR(rec, 0x78);
    if (obj == 0) {
        U8(rec, 0x95) = 0;
        return 0;
    }
    unsigned char res[0x14];
    fn_803D14F0(res);
    U32(res, 0x0C) = 4;
    fn_803D14E4(res + 0x10);
    fn_803D14E4(res + 0x11);
    U8(res, 0x12) &= 0x40;
    short spC[2];
    spC[0] = *(short*)(key + 4);
    spC[1] = *(short*)(key + 6);
    fn_803D4FA4(self, spC);
    unsigned char blk[0x10];
    U32(blk, 0x00) = U32(key, 0);
    U16(blk, 0x04) = (unsigned short)*(short*)(key + 4);
    U16(blk, 0x06) = (unsigned short)*(short*)(key + 6);
    U8(blk, 0x08) = key[8];
    U32(blk, 0x0C) = U32(key, 0xC);
    U16(blk, 0x04) = (unsigned short)spC[0];
    U16(blk, 0x06) = (unsigned short)spC[1];
    long r = ((VS*)obj)->v37(blk, res);
    if (r != 0) {
        unsigned char k8 = blk[8];
        fn_803D5020(self, obj, res, arg2, &k8, 0, U32(blk, 0x0C));
    }
    {
        char* lp = (char*)res;
        if (lp) if (lp) if (lp) if (lp) if (lp) fn_803A0DE0(lp, 0);
    }
    U8(rec, 0x95) = 0;
    return r;
}

// 0x803D2378: predicate: byte at +0xC, then the virtual slot 0x7C
extern "C" long fn_803D2378(void* self) {
    long r = 0;
    if (U8(self, 0xC) != 0) {
        if (((VS*)self)->v29() != 0) r = 1;
    }
    return r;
}
