// Magma widget TU at 0x803D0F24 (packet D0679): pointer-to-member helpers, the widget constructor (eight child
// records of 0x3C bytes), flag/value setters, and the "dispatch to a child record" handlers: a busy flag in the
// record, a request block built from the key, a backwards walk over a pointer vector (virtual slot predicate and
// member-pointer call), then a virtual call on the record's object. Speed mode = the default "magma" profile,
// but this TU saves callee-saved registers with _savegpr_N from 5 registers up (use_lmw_stmw off).
#pragma use_lmw_stmw off

// ---- layouts (only the parts this TU touches) ----
struct RBits { unsigned char b7 : 1, b6 : 1, b5 : 1, b4 : 1, b3 : 1, b2 : 1, b1 : 1, b0 : 1; };
struct MapT { char a[4]; char b[4]; };                                     // std::map (compare/alloc word + tree)
struct VecT { void** begin; unsigned long count; unsigned long cap; };    // std::vector<void*>
// one of the eight child records (stride 0x3C): selected by key byte; busy flags per request kind at +0x34..
struct Rec {
    unsigned char id;           // 0x00 (record index 0..7)
    char p1[7];
    void* o08;                  // 0x08 object grabbed by the press handler
    char b0c[16];               // 0x0C sub-block (handed to fn_803D6158)
    void* o1c;                  // 0x1C object of the second kind of request
    void* o20;                  // 0x20 object kept while the second request is pending
    unsigned long w24;          // 0x24 saved key words
    unsigned long w28;
    unsigned char b2c;
    char p2d[3];
    unsigned long w30;
    unsigned char busy[6];      // 0x34..0x39 busy flag per request kind
    char pad3a[2];
};
struct Widget {
    void* vptr;                 // 0x00
    char pad04[0x4C];
    void* kids;                 // 0x50 pointer to the child vector {begin, count}
    unsigned long w54;          // 0x54
    unsigned char b58;          // 0x58
    char pad59[3];
    Rec recs[8];                // 0x5C
    MapT map;                   // 0x23C
    VecT vec;                   // 0x244
    RBits flags;                // 0x250
};
// key of the first two handlers (record index byte at +6, word at +8)
struct KeyA { char p0[6]; unsigned char b6; char p7; unsigned long w8; };
// key of the other handlers (record index byte at +8)
struct KeyB {
    unsigned long w0;
    union { unsigned long w4; short hh[2]; };
    unsigned char b8; char p9[3];
    unsigned long wc;
};
// event record built on the stack for fn_803A00FC (0x34 bytes)
struct Req {
    void* p0; unsigned long w4;
    union { unsigned long w8; struct { unsigned short h8; unsigned short ha; }; };
    unsigned char bc; char pd[3];
    unsigned long w10; long w14; unsigned long w18[7];
};
// result block (0x14 bytes): three words, a word, two bytes, a flag byte
struct Res { unsigned long w0, w4, w8; unsigned long wc; unsigned char b10; unsigned char b11; RBits f; char p13; };
struct Blk { unsigned long w0; short h4; short h6; unsigned char b8; char p9[3]; unsigned long wc; };
// a 1-byte argument temporary takes a 4-byte slot
struct UC4 { unsigned char v; char pad[3]; UC4(unsigned char x) { v = x; } };

struct Pmf12 { unsigned long a, b, c; };         // 12-byte pointer-to-member block
// scoped busy flag of a record request: set on entry, cleared on every exit (inlined destructor)
struct BusyGuard { unsigned char* p; BusyGuard(unsigned char* q) { p = q; *p = 1; } ~BusyGuard() { *p = 0; } };
struct PTarget { int method(long, long); };
typedef int (PTarget::*PMFI)(long, long);
struct PMF_Target { void method(long, long); };
typedef void (PMF_Target::*PMF)(long, long);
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

// MSL std::vector<T*> iterator machinery as the original TU instantiated it: the vector iterator is a class
// (WI), std::reverse_iterator holds {tmp, current} with a user constructor that leaves tmp uninitialised.
struct WI {
    void** i;
    WI() {}
    WI(void** p) : i(p) {}
    WI& operator--() { --i; return *this; }
    void*& operator*() const { return *i; }
    bool operator!=(const WI& o) const { return i != o.i; }
};
struct RIt {
    WI tmp;
    WI current;
    RIt() {}
    RIt(WI it) : current(it) {}
    void*& operator*() { tmp = current; return *--tmp; }
    RIt& operator++() { --current; return *this; }
    WI base() const { return current; }
};
inline bool operator!=(const RIt& l, const RIt& r) { return (l.base() != r.base()) != false; }
struct Vec {                                     // {begin, size}: the child vector at +0x50 of a widget
    void** mBegin; long mSize;
    WI begin() { return WI(mBegin); }
    WI end() { return WI(mBegin + mSize); }
    RIt rbegin() { return RIt(end()); }
    RIt rend() { return RIt(begin()); }
};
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
void* fn_803D3A90(void* self, const UC4& idx);
void fn_803D5020(void* self, void* obj, void* blk, void* b, const UC4& k, void* key, unsigned long w);
long fn_803D6158(void* self, void* p, void* b);
void fn_803DAC44(void* obj, void* key);
long fn_803D5B9C(void* self, void* obj, long z);
void fn_803D4FA4(void* self, short* p);
void fn_803D13C8(void* self, Pmf12* pmf12, void* arg2, void* arg3);
void fn_803D1B64(void* self, Pmf12* pmf12, void* arg2, void* arg3);
extern char lbl_8049B308[];
extern char lbl_8049B268[], lbl_8049B274[], lbl_8049B280[], lbl_8049B28C[], lbl_8049B298[];
extern const unsigned long lbl_805512C0;
}

// the walk shared by the handlers: from the last child to the first, ask each child for the interface
// lbl_805512C0 (virtual slot 0xC) and call the pointer-to-member on the object that answers; stop on non-zero
inline void Walk(void* self, PMFI* ppm, void* arg2, void* arg3) {
    Vec* v = *(Vec**)((char*)self + 0x50);
    if (v != 0) {
        for (RIt it = v->rbegin(); it != v->rend(); ++it) {
            void* e = *it;
            void* obj = e ? (void*)((VS*)e)->v1((void*)lbl_805512C0) : 0;
            if (obj != 0 && (((PTarget*)obj)->*(*ppm))((long)arg2, (long)arg3) != 0) {
                break;
            }
        }
    }
}

// 0x803D0F24: returns (by value, through the hidden result pointer that stays in r3) the result of calling the
// pointer-to-member stored at holder+0xC on obj with one argument (runtime __ptmf_scall4: the object is in r4)
// EQUIVALENT: runtime helper not yet named (fn_802A61B4 = __ptmf_scall4); the only difference is the callee name
struct Ret12 { long a, b, c; };
struct RTarget { Ret12 method(long); };
typedef Ret12 (RTarget::*PMFR)(long);
extern "C" Ret12 fn_803D0F24(void* holder, RTarget* obj, long arg) {
    return (obj->*(*(PMFR*)((char*)holder + 0xC)))(arg);
}

// 0x803D0F58: calls the pmf stored at self+0x18 on obj with (a, b) (runtime __ptmf_scall)
extern "C" void fn_803D0F58(void* self, PMF_Target* obj, long a, long b) {
    (obj->*(*(PMF*)((char*)self + 0x18)))(a, b);
}

// 0x803D0F90: constructor of the widget: base, vtable, eight 0x3C child records (index byte at +0),
// the map/vector sub-objects at +0x23C/+0x244, flag bits at +0x250, then the child index bytes.
// NONMATCHING: 99.9% the map's second sub-object call takes its address from the register that holds the map
// pointer (addi r3,r30,4), this build recomputes it from the widget (addi r3,r29,0x240)
inline void MapInit(MapT* m) { fn_803B7D50(m); fn_803B7DD8(&m->b); }
extern "C" void* fn_803D0F90(Widget* self) {
    fn_803C9040(self);
    self->vptr = lbl_8049B308;
    self->w54 = 0;
    self->b58 = 0;
    Rec* p = &self->recs[0];
    do {
        fn_803D3B68(p);
        p++;
    } while (p < &self->recs[8]);
    MapInit(&self->map);
    fn_803A1D40(&self->vec);
    self->flags.b7 = 0;
    self->flags.b6 = 1;
    short tmp[4];
    tmp[0] = 0;
    tmp[1] = 0;
    tmp[2] = 0;
    tmp[3] = 0;
    fn_803CA0DC(self, tmp);
    self->recs[0].id = 0;
    self->recs[1].id = 1;
    self->recs[2].id = 2;
    self->recs[3].id = 3;
    self->recs[4].id = 4;
    self->recs[5].id = 5;
    self->recs[6].id = 6;
    self->recs[7].id = 7;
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

// 0x803D10CC: copy-assign: base copy, flag bit 0x40, the vector at +0x244 and the map at +0x23C from src to self
inline void VecAssign(VecT* v, void** first, void** last) { unsigned char tmp = 0; fn_803CBA48(v, first, last, &tmp); }
extern "C" void fn_803D10CC(Widget* self, Widget* src) {
    fn_803C92AC(self, src);
    self->flags.b6 = src->flags.b6;
    if (&self->vec != &src->vec) {
        VecAssign(&self->vec, src->vec.begin, src->vec.begin + src->vec.count);
    }
    if (fn_803B7EFC(&src->map)) {
        fn_803B7EF0(&self->map, &src->map);
        return;
    }
    char it[8];
    fn_803B7E30(it, &src->map);
    while (fn_803B7E04(it) == 0) {
        unsigned long val = *(unsigned long*)((char*)fn_803B7DF8(it) + 8);
        fn_803B7F80(&self->map, fn_803B7DE4(it), &val);
        fn_803B7DF0(it);
    }
}

// 0x803D11B8: stores the word at +0x54
extern "C" void fn_803D11B8(Widget* self, unsigned long v) {
    self->w54 = v;
}

// 0x803D11C0: dispatch of one press request through record key[6] (busy flag 0): request block with the key
// pointer (fn_803A00FC slot 3), the walk (fn_803D13C8, pmf lbl_8049B268), the record's object lookup
// (fn_803D3A90), its virtual slot 0x8C, then fn_803D5020 on success.
extern "C" long fn_803D11C0(Widget* self, KeyA* key, void* b) {
    Rec* rec = &self->recs[key->b6];
    if (rec->busy[0]) {
        return 0;
    }
    BusyGuard guard(&rec->busy[0]);
    Req req;
    req.w4 = 0;
    req.h8 = 0;
    req.ha = 0;
    req.bc = 0xFF;
    req.w10 = 0;
    req.w14 = -1;
    req.w18[0] = 0; req.w18[1] = 0; req.w18[2] = 0; req.w18[3] = 0; req.w18[4] = 0; req.w18[5] = 0; req.w18[6] = 0;
    req.p0 = key;
    fn_803A00FC(self, 3, &req);
    Pmf12 pm = *(Pmf12*)lbl_8049B268;
    fn_803D13C8(self, &pm, self, key);
    if (rec->o08 != 0) {
        return 0;
    }
    void* obj = fn_803D3A90(self, UC4(key->b6));
    if (obj != 0) {
        Res res;
        fn_803D14F0(&res);
        res.wc = 4;
        fn_803D14E4(&res.b10);
        fn_803D14E4(&res.b11);
        res.f.b7 = 0;
        res.f.b5 = 0;
        res.f.b4 = 0;
        res.f.b3 = 0;
        res.f.b2 = 0;
        res.f.b1 = 0;
        res.f.b0 = 0;
        long r = ((VS*)obj)->v33(key, &res);
        if (r != 0) {
            unsigned long w8 = key->w8;
            fn_803D5020(self, obj, &res, b, UC4(key->b6), key, w8);
        }
        {
            char* lp = (char*)&res;
            if (lp) if (lp) if (lp) if (lp) if (lp) fn_803A0DE0(lp, 0);
        }
        return r;
    }
    return 0;
}

// 0x803D13C8: walks the vector at self+0x50 backwards (see Walk): the pointer-to-member is copied from pmf12
extern "C" void fn_803D13C8(void* self, Pmf12* pmf12, void* arg2, void* arg3) {
    PMFI pm = *(PMFI*)pmf12;
    Walk(self, &pm, arg2, arg3);
}

#pragma dont_inline on
// 0x803D14E4: byte = 0xFF
extern "C" void fn_803D14E4(unsigned char* p) {
    *p = 0xFF;
}

// 0x803D14F0: three words = 0
extern "C" void fn_803D14F0(void* p) {
    unsigned long* t = (unsigned long*)p;
    t[0] = 0;
    t[1] = 0;
    t[2] = 0;
}

#pragma dont_inline reset
// 0x803D1504: predicate: byte at +0xC, then the virtual slot 0x6C
extern "C" long fn_803D1504(void* self) {
    long r = 0;
    if (*((unsigned char*)self + 0xC) != 0) {
        if (((VS*)self)->v25() != 0) r = 1;
    }
    return r;
}

// 0x803D1558: release dispatch through record key[6] (busy flag 1): request block (fn_803A00FC slot 4), the
// walk calls the pmf lbl_8049B274 with (self, key) on every object that answers the query, then the record's
// press object (+0x08) must accept the key (fn_803D6158) and gets slot 0x90 (the flag bit of arg2 is copied);
// fn_803D5020 on success. Without an object the lookup result (fn_803D3A90) is released (fn_803DAC44).
// NONMATCHING: reverse_iterator copies, see fn_803D13C8
extern "C" long fn_803D1558(Widget* self, KeyA* key, Res* arg2) {
    Rec* rec = &self->recs[key->b6];
    if (rec->busy[1]) {
        return 0;
    }
    BusyGuard guard(&rec->busy[1]);
    Req req;
    req.w4 = 0;
    req.h8 = 0;
    req.ha = 0;
    req.bc = 0xFF;
    req.w10 = 0;
    req.w14 = -1;
    req.w18[0] = 0; req.w18[1] = 0; req.w18[2] = 0; req.w18[3] = 0; req.w18[4] = 0; req.w18[5] = 0; req.w18[6] = 0;
    req.p0 = key;
    fn_803A00FC(self, 4, &req);
    PMFI pm = *(PMFI*)lbl_8049B274;
    Walk(self, &pm, self, key);
    if (rec->o08 == 0 || fn_803D6158(self, &rec->b0c, key) == 0) {
        void* o = fn_803D3A90(self, UC4(key->b6));
        if (o != 0) {
            fn_803DAC44(o, key);
        }
        return 0;
    }
    void* obj = rec->o08;
    if (obj != 0) {
        Res res;
        fn_803D14F0(&res);
        res.wc = 4;
        fn_803D14E4(&res.b10);
        fn_803D14E4(&res.b11);
        res.f.b7 = 0;
        res.f.b5 = 0;
        res.f.b4 = 0;
        res.f.b3 = 0;
        res.f.b2 = 0;
        res.f.b1 = 0;
        res.f.b0 = 0;
        if (arg2->f.b7) res.f.b7 = 1;
        long r = ((VS*)obj)->v34(key, &res);
        if (r != 0) {
            unsigned long w8 = key->w8;
            fn_803D5020(self, obj, &res, arg2, UC4(key->b6), key, w8);
        }
        {
            char* lp = (char*)&res;
            if (lp) if (lp) if (lp) if (lp) if (lp) fn_803A0DE0(lp, 0);
        }
        return r;
    }
    return 0;
}

// 0x803D1860: predicate: byte at +0xC, then the virtual slot 0x70
extern "C" long fn_803D1860(void* self) {
    long r = 0;
    if (*((unsigned char*)self + 0xC) != 0) {
        if (((VS*)self)->v26() != 0) r = 1;
    }
    return r;
}

// 0x803D18B4: drag-start dispatch through record key[8] (busy flag 2): request block (fn_803A00FC slot 5) from
// the key, the walk fn_803D1B64 (pmf lbl_8049B280), the record's object (+0x1C) must accept the key
// (fn_803D5B9C) and is kept (+0x20) with the key words (+0x24..+0x30); then the object's virtual slot 0x94 on
// a block with the key halfwords adjusted by fn_803D4FA4; fn_803D5020 on success.
extern "C" long fn_803D18B4(Widget* self, KeyB* key, void* arg2) {
    Req req;
    Res res;
    Blk blk;
    Rec* rec = &self->recs[key->b8];
    if (rec->busy[2]) {
        return 0;
    }
    BusyGuard guard(&rec->busy[2]);
    req.p0 = 0;
    req.w4 = 0;
    req.h8 = 0;
    req.ha = 0;
    req.bc = 0xFF;
    req.w10 = 0;
    req.w14 = -1;
    req.w18[0] = 0; req.w18[1] = 0; req.w18[2] = 0; req.w18[3] = 0; req.w18[4] = 0; req.w18[5] = 0; req.w18[6] = 0;
    req.w4 = key->w0;
    req.w8 = key->w4;
    req.bc = key->b8;
    req.w10 = key->wc;
    fn_803A00FC(self, 5, &req);
    Pmf12 pm = *(Pmf12*)lbl_8049B280;
    fn_803D1B64(self, &pm, self, key);
    if (rec->o20 != 0) {
        return 0;
    }
    void* obj = rec->o1c;
    if (obj != 0) {
        if (fn_803D5B9C(self, obj, 0) == 0) {
                return 0;
        }
        rec->o20 = obj;
        rec->w24 = key->w0;
        rec->w28 = key->w4;
        rec->b2c = key->b8;
        rec->w30 = key->wc;
        fn_803D14F0(&res);
        res.wc = 4;
        fn_803D14E4(&res.b10);
        fn_803D14E4(&res.b11);
        res.f.b7 = 0;
        res.f.b5 = 0;
        res.f.b4 = 0;
        res.f.b3 = 0;
        res.f.b2 = 0;
        res.f.b1 = 0;
        res.f.b0 = 0;
        short sp[2];
        sp[0] = key->hh[0];
        sp[1] = key->hh[1];
        fn_803D4FA4(self, sp);
        blk.w0 = key->w0;
        blk.h4 = key->hh[0];
        blk.h6 = key->hh[1];
        blk.b8 = key->b8;
        blk.wc = key->wc;
        blk.h4 = sp[0];
        blk.h6 = sp[1];
        long r = ((VS*)obj)->v35(&blk, &res);
        if (r != 0) {
            fn_803D5020(self, obj, &res, arg2, UC4(blk.b8), 0, blk.wc);
        }
        {
            char* lp = (char*)&res;
            if (lp) if (lp) if (lp) if (lp) if (lp) fn_803A0DE0(lp, 0);
        }
        return r;
    }
    return 0;
}

// 0x803D1B64: same code as fn_803D13C8 (the walk with the pmf copied from the first argument)
extern "C" void fn_803D1B64(void* self, Pmf12* pmf12, void* arg2, void* arg3) {
    PMFI pm = *(PMFI*)pmf12;
    Walk(self, &pm, arg2, arg3);
}

// 0x803D1C80: predicate: byte at +0xC, then the virtual slot 0x74
extern "C" long fn_803D1C80(void* self) {
    long r = 0;
    if (*((unsigned char*)self + 0xC) != 0) {
        if (((VS*)self)->v27() != 0) r = 1;
    }
    return r;
}

// 0x803D1CD4: drag-end dispatch through record key[8] (busy flag 3): request block (fn_803A00FC slot 6) from
// the key, the walk over the children with pmf lbl_8049B28C and (self, key), then the record's kept object
// (+0x20) is released if the saved key word (+0x24) matches; the object's virtual slot 0x98 on a block with
// the key halfwords adjusted by fn_803D4FA4 (the flag bit of arg2 is copied); fn_803D5020 on success.
extern "C" long fn_803D1CD4(Widget* self, KeyB* key, Res* arg2) {
    Req req;
    Res res;
    Blk blk;
    Rec* rec = &self->recs[key->b8];
    if (rec->busy[3]) {
        return 0;
    }
    BusyGuard guard(&rec->busy[3]);
    req.p0 = 0;
    req.w4 = 0;
    req.h8 = 0;
    req.ha = 0;
    req.bc = 0xFF;
    req.w10 = 0;
    req.w14 = -1;
    req.w18[0] = 0; req.w18[1] = 0; req.w18[2] = 0; req.w18[3] = 0; req.w18[4] = 0; req.w18[5] = 0; req.w18[6] = 0;
    req.w4 = key->w0;
    req.w8 = key->w4;
    req.bc = key->b8;
    req.w10 = key->wc;
    fn_803A00FC(self, 6, &req);
    PMFI pm = *(PMFI*)lbl_8049B28C;
    Walk(self, &pm, self, key);
    void* obj = rec->o20;
    if (obj == 0 || rec->w24 != key->w0) {
        return 0;
    }
    if (obj != 0) {
        rec->o20 = 0;
        fn_803D14F0(&res);
        res.wc = 4;
        fn_803D14E4(&res.b10);
        fn_803D14E4(&res.b11);
        res.f.b7 = 0;
        res.f.b5 = 0;
        res.f.b4 = 0;
        res.f.b3 = 0;
        res.f.b2 = 0;
        res.f.b1 = 0;
        res.f.b0 = 0;
        if (arg2->f.b7) res.f.b7 = 1;
        short sp[2];
        sp[0] = key->hh[0];
        sp[1] = key->hh[1];
        fn_803D4FA4(self, sp);
        blk.w0 = key->w0;
        blk.h4 = key->hh[0];
        blk.h6 = key->hh[1];
        blk.b8 = key->b8;
        blk.wc = key->wc;
        blk.h4 = sp[0];
        blk.h6 = sp[1];
        long r = ((VS*)obj)->v36(&blk, &res);
        if (r != 0) {
            fn_803D5020(self, obj, &res, arg2, UC4(blk.b8), 0, blk.wc);
        }
        {
            char* lp = (char*)&res;
            if (lp) if (lp) if (lp) if (lp) if (lp) fn_803A0DE0(lp, 0);
        }
        return r;
    }
    return 0;
}

// 0x803D2020: predicate: byte at +0xC, then the virtual slot 0x78
extern "C" long fn_803D2020(void* self) {
    long r = 0;
    if (*((unsigned char*)self + 0xC) != 0) {
        if (((VS*)self)->v28() != 0) r = 1;
    }
    return r;
}

// 0x803D2074: like fn_803D1CD4 without the key check and without the arg2 flag copy: request block slot 7
// (busy flag 5), pmf lbl_8049B298, the record's object (+0x1C) with its virtual slot 0x9C
extern "C" long fn_803D2074(Widget* self, KeyB* key, void* arg2) {
    Req req;
    Res res;
    Blk blk;
    Rec* rec = &self->recs[key->b8];
    if (rec->busy[5]) {
        return 0;
    }
    BusyGuard guard(&rec->busy[5]);
    req.p0 = 0;
    req.w4 = 0;
    req.h8 = 0;
    req.ha = 0;
    req.bc = 0xFF;
    req.w10 = 0;
    req.w14 = -1;
    req.w18[0] = 0; req.w18[1] = 0; req.w18[2] = 0; req.w18[3] = 0; req.w18[4] = 0; req.w18[5] = 0; req.w18[6] = 0;
    req.w4 = key->w0;
    req.w8 = key->w4;
    req.bc = key->b8;
    req.w10 = key->wc;
    fn_803A00FC(self, 7, &req);
    PMFI pm = *(PMFI*)lbl_8049B298;
    Walk(self, &pm, self, key);
    void* obj = rec->o1c;
    if (obj != 0) {
        fn_803D14F0(&res);
        res.wc = 4;
        fn_803D14E4(&res.b10);
        fn_803D14E4(&res.b11);
        res.f.b7 = 0;
        res.f.b5 = 0;
        res.f.b4 = 0;
        res.f.b3 = 0;
        res.f.b2 = 0;
        res.f.b1 = 0;
        res.f.b0 = 0;
        short sp[2];
        sp[0] = key->hh[0];
        sp[1] = key->hh[1];
        fn_803D4FA4(self, sp);
        blk.w0 = key->w0;
        blk.h4 = key->hh[0];
        blk.h6 = key->hh[1];
        blk.b8 = key->b8;
        blk.wc = key->wc;
        blk.h4 = sp[0];
        blk.h6 = sp[1];
        long r = ((VS*)obj)->v37(&blk, &res);
        if (r != 0) {
            fn_803D5020(self, obj, &res, arg2, UC4(blk.b8), 0, blk.wc);
        }
        {
            char* lp = (char*)&res;
            if (lp) if (lp) if (lp) if (lp) if (lp) fn_803A0DE0(lp, 0);
        }
        return r;
    }
    return 0;
}

// 0x803D2378: predicate: byte at +0xC, then the virtual slot 0x7C
extern "C" long fn_803D2378(void* self) {
    long r = 0;
    if (*((unsigned char*)self + 0xC) != 0) {
        if (((VS*)self)->v29() != 0) r = 1;
    }
    return r;
}
