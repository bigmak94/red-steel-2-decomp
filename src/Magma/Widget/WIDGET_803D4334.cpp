// Magma widget group, packet D0682 (0x803D4334-0x803D5FE8), speed mode (default "magma" profile).
// Part of a larger TU: the file starts at the first packet function; earlier functions are in other packets.

// The original speed-mode TUs save callee-saved registers with `bl _savegpr_N` from 5 registers on; the "magma" profile
// has -use_lmw_stmw on, which emits stmw/lmw instead. This pragma restores the original prologues/epilogues.
#pragma use_lmw_stmw off
#pragma dont_inline on

// Shared layouts. Rec = 0x14-byte "change record" (vector of pointers, value, two 0xFF-initialised bytes, flag bits);
// Ent = 0x10-byte list entry {key byte, vector at +4}; It = 12-byte vector iterator (pointer + empty tag member + pad), IB its 8-byte base.
struct PVec { long* data; unsigned long size; unsigned long cap; };
struct Fl { unsigned char b7 : 1, b6 : 1, b5 : 1, b4 : 1, b3 : 1, b2 : 1, b1 : 1, b0 : 1; };
struct Rec { long* data; unsigned long size; unsigned long cap; long val; unsigned char i0; unsigned char i1; Fl f; };
struct Ent { unsigned char key; long* data; unsigned long size; unsigned long cap; };
struct IB { long* p; unsigned char a; };
struct It : IB { long z; };
struct Tag { unsigned char c; };
struct P2 { short x, y; };
struct KeyS { long a; short x; short y; unsigned char c; unsigned char p[3]; long d; };         // 0x10-byte lookup key
// K = 1-byte class temporary (a key / index byte passed by const reference): its frame slot is 4 bytes wide, unlike a plain byte local.
// The inline constructor is only expanded where `#pragma dont_inline off` is active at the call site.
struct K { unsigned char v; K() {} K(unsigned char c) { v = c; } };
struct VG {                                             // object at lbl_8054EB10; slot 0x2C (index 9) returns the active-record mask source
    virtual void g0();
    virtual void g1();
    virtual void g2();
    virtual void g3();
    virtual void g4();
    virtual void g5();
    virtual void g6();
    virtual void g7();
    virtual void g8();
    virtual long g9();
};
struct VW {                                             // vtable view of a widget: slot k at byte offset 8 + 4k
    virtual void w0();
    virtual void w1();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual VW* w8();                                   // 0x28: parent object
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual short w17();                                // 0x4C: x offset
    virtual short w18();                                // 0x50: y offset
};


// Default-constructed change record: vector ctor, value 4, two 0xFF bytes, flag bits cleared one by one (REC_INIT sets b7 afterwards),
// and the vector destructor call with its five redundant null checks (inlined destructor chain).
#define REC_INIT(r) \
    fn_803D14F0(&(r)); \
    (r).val = 4; \
    fn_803D14E4(&(r).i0); \
    fn_803D14E4(&(r).i1); \
    { unsigned char z = 0; (r).f.b7 = z; (r).f.b5 = z; (r).f.b4 = z; (r).f.b3 = z; (r).f.b2 = z; (r).f.b1 = z; (r).f.b0 = z; } \
    (r).f.b7 = 1;
#define VEC_DTOR(v) if (&(v) != 0) if (&(v) != 0) if (&(v) != 0) if (&(v) != 0) if (&(v) != 0) fn_803A0DE0(&(v), 0)
#define REC_INIT0(r)     fn_803D14F0(&(r));     (r).val = 4;     fn_803D14E4(&(r).i0);     fn_803D14E4(&(r).i1);     { unsigned char z = 0; (r).f.b7 = z; (r).f.b5 = z; (r).f.b4 = z; (r).f.b3 = z; (r).f.b2 = z; (r).f.b1 = z; (r).f.b0 = z; }
      // 1-byte class temporary passed by const reference (4-byte frame slot)
extern long lbl_80551190;
extern void* lbl_8054EB10;
extern long lbl_80551058;
extern "C" long fn_803A11A0(void*, long);
extern "C" void fn_803A1278(void*, long, signed char*);
extern "C" void* memmove(void*, const void*, unsigned long);
extern "C" void fn_803A0E7C(void*, long*, long, long, unsigned long);
extern "C" void fn_803D1CD4(void*, void*, void*);
extern "C" void fn_803D40B4(void*, unsigned char*);
extern "C" void fn_803D54D8(PVec*, long*, It, It, Tag);
extern "C" void fn_803D5740(PVec*, long*, It, It, Tag);
extern "C" void fn_803D59A8(VW*, long);
extern "C" void fn_803D69A8(void*, long, signed char*);
extern "C" long fn_803D3C6C(void*, void*, const K&, unsigned char*, long, K&);
extern "C" void fn_803D3F7C(void*, long);
extern "C" void fn_803D4084(void*, long);
extern "C" long fn_803D614C(void* self);
extern "C" void fn_803D4588(unsigned long*);
extern "C" long fn_803D7CE8(void*);
extern "C" unsigned long fn_803DC734(void*);
extern "C" long fn_803D7BE0(const K&, long, long);
extern "C" long fn_803E812C(long, const K&);
extern "C" void fn_803D6A10(void*, long);
extern "C" void fn_803A0C0C(void*, void*, void*);
extern "C" long fn_803D4334(void*, unsigned char*, long, unsigned long*);
extern "C" void fn_803D14E4(void*);
extern "C" void fn_803D14F0(void*);
extern "C" void fn_803D6C38(void*);
extern "C" void fn_803D6BD4(void*);
extern "C" long fn_803B7814(void* self);
extern "C" long fn_803D6BF4(void*);
extern "C" long fn_803D6C0C(void*);
extern "C" void fn_803D6C4C(void*, void*);
extern "C" void fn_803D6BE4(void*);
extern "C" long fn_803E7D68(long, const K&);
extern "C" long fn_803E7AD8(long, const K&);
extern "C" void fn_803D23CC(long, long*, void*, long);
extern "C" void fn_803D14E4(void*);
extern "C" void fn_803D14F0(void*);
extern "C" long fn_803E812C(long, const K&);
#define VFN(o, off) (((void**)(*(void**)(o)))[(off) / 4])

struct VC { virtual void v0(); virtual long v1(long); };

struct VB {                                          // vtable view: slot k at byte offset 8 + 4k
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void* v8();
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
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43(void*);
};

extern "C" {
extern "C" void fn_803A0DE0(void*, long);
extern "C" void fn_803D4690(void*, unsigned char*);
extern "C" void fn_803D4654(void*, unsigned char*, long);
extern "C" void fn_803B7EB8(void*, void*);
extern "C" long fn_803B7E8C(void*);
extern "C" void fn_803B7E7C(long*, void*);
extern "C" unsigned long* fn_803B7E68(void*);
extern "C" void fn_803B7E74(void*);
extern "C" void fn_803B7A80(void*, long*, long);
extern "C" void fn_803B7F04(void*);
extern "C" struct VC* fn_803C9F28(void*, long*);
extern "C" long fn_803D7C98(void*, const K&);
extern "C" long fn_803D4C30(char*, const K&);
extern "C" long fn_803D4148(void*, const K&, long);
extern "C" void fn_803D1558(void*, void*, void*);
extern "C" void* fn_803D5B5C(void*);
extern "C" long fn_803CA070(void* self);
extern "C" void* fn_803CA0D4(void*);
extern "C" void fn_803B7B5C(void*, long*, void*, long);
extern "C" long fn_803B7A84(void*, long*);
extern "C" void fn_803B7F80(void*, long*, long*);
extern "C" long fn_803D5C30(void*, unsigned long);
extern "C" long fn_803D5CDC(void*, unsigned long);
}

// 0x803D4334: first pass over the 8 records (fn_803E812C test, key byte at +0, fn_803D7CE8 on +4), a range of
// objects built from the last entry of arg3 (fn_803D4084/3F7C), virtual slot 0x28 on each, then fn_803D3C6C per match.
// Returns 1 when every match was handled, 0 when fn_803D3C6C refused.
// NONMATCHING: 99.2% logic verified; frame offsets of the stack temporaries and callee-saved register numbers differ
#pragma dont_inline off
extern "C" long fn_803D4334(void* arg0v, unsigned char* arg1, long arg2, unsigned long* arg3) {
    char* self = (char*)arg0v;
    long cnt = arg3[1];
    signed char sp8 = 0;
    fn_803D69A8(arg3, cnt, &sp8);
    K sp18(0);
    long var_r24 = 1;
    if (fn_803D3C6C(arg0v, arg3, K(*arg1), arg1, arg2, sp18) != 0 && sp18.v == 0) var_r24 = 0;
    if (var_r24 != 0) return 0;
    char* temp = (char*)arg3[0] + (arg3[1] - 1) * 0x10;
    K sp20;
    struct Rng { long* b; unsigned long n; } rng;
    fn_803D4084(&sp20, (long)temp);
    fn_803D3F7C(&rng, (long)(temp + 4));
    long r30 = ((VG*)lbl_8054EB10)->g9();
    unsigned long r29 = 0;
    char* rec = self + 0x5C;
    for (;;) {
        if (fn_803E812C(r30, K((unsigned char)r29)) != 0 && *(unsigned char*)rec != *arg1 && fn_803D7CE8(*(void**)(rec + 4)) != 0) {
            long var_r22 = 0;
            long* it = rng.b;
            while (it != rng.b + rng.n) {
                VW* tmp = (VW*)*it;
                VW* par = tmp->w8();
                if (fn_803D614C(par) != 0) {
                    if (fn_803D7CE8(tmp) != 0) var_r22 = 1;
                    break;
                }
                if (*(void**)(rec + 4) == tmp) { it++; continue; }
                break;
            }
            if (var_r22 != 0) {
                sp18.v = 0;
                if (fn_803D3C6C(arg0v, arg3, K(*(unsigned char*)rec), &sp20.v, arg2, sp18) == 0) {
                    if (&rng != 0) if (&rng != 0) if (&rng != 0) if (&rng != 0) if (&rng != 0) fn_803A0DE0(&rng, 0);
                    return 0;
                }
                if (sp18.v != 0) fn_803D4588(arg3);
            }
        }
        rec += 0x3C;
        r29 += 1;
        if (r29 >= 8) {
            if (&rng != 0) if (&rng != 0) if (&rng != 0) if (&rng != 0) if (&rng != 0) fn_803A0DE0(&rng, 0);
            return 1;
        }
    }
}
#pragma dont_inline on

// 0x803D4588: pop the last 16-byte entry of a {base, count} array and tail-call fn_803A0DE0(entry+4, 0)
extern "C" void fn_803D4588(unsigned long* self) {
    char* base = (char*)self[0];
    unsigned long count = self[1] - 1;
    self[1] = count;
    char* p = base + count * 16;
    if (!p) return;
    p += 4;
    if (!p) return;
    if (!p) return;
    if (!p) return;
    if (!p) return;
    if (!p) return;
    fn_803A0DE0(p, 0);
}

// 0x803D45D0: for each 16-byte entry of the array at arg2 (base, count): fn_803D4690(self, &byte); fn_803D4654(self, entry, 0)
extern "C" void fn_803D45D0(void* self, unsigned long* arr) {
    unsigned char* it = (unsigned char*)arr[0];
    while (it != (unsigned char*)(arr[0] + arr[1] * 16)) {
        unsigned char b = *it;
        fn_803D4690(self, &b);
        fn_803D4654(self, it, 0);
        it += 16;
    }
}

// 0x803D4654: store table[idx] into record+0x60 (record = self + rec[0]*60) and tail-call its virtual slot 42 (+0xB0)
extern "C" void fn_803D4654(void* self0, unsigned char* rec, long idx) {
    char* r = (char*)self0 + (unsigned long)rec[0] * 0x3c;
    unsigned long* tbl = *(unsigned long**)(rec + 4);
    *(unsigned long*)(r + 0x60) = ((unsigned long*)tbl)[idx];
    VB* v = *(VB**)(r + 0x60);
    if (v) v->v42();
}

// 0x803D4690: if rec+0x60 is set: when rec+0x64 is set, apply a default change record (flag b7) to the slot list at +0x68 of the
// chain end (fn_803D5B5C, fn_803D1558); then v43 on rec+0x60 with the byte at rec+0x5C, and clear rec+0x60
extern "C" void fn_803D4690(void* self, unsigned char* idx) {
    char* rec = (char*)self + (unsigned long)*idx * 60;
    if (*(void**)(rec + 0x60) != 0) {
        if (*(long*)(rec + 0x64) != 0) {
            Rec t;
            REC_INIT(t);
            char* end = (char*)fn_803D5B5C(self);
            fn_803D1558(end, end + (unsigned long)*idx * 60 + 0x68, &t);
            VEC_DTOR(t.data);
        }
        unsigned char sp8 = rec[0x5c];
        VB* v = *(VB**)(rec + 0x60);
        v->v43(&sp8);
        *(void**)(rec + 0x60) = 0;
    }
}

// 0x803D47C8: find the record (stride 0x3C at self+0x5C) matching the key (0xFF = any active one via fn_803DC734),
// push the result of fn_803D7BE0 on a small vector, then run fn_803D4334 and fn_803D45D0 over the temporary list
// NONMATCHING: 99.3% logic verified; frame offsets of the stack temporaries and callee-saved register numbers differ
#pragma dont_inline off
extern "C" long fn_803D47C8(char* self, const K& arg1, long arg2) {
    unsigned char key = arg1.v;
    long r27 = ((VG*)lbl_8054EB10)->g9();
    unsigned long r28 = 0;
    char* rec = self + 0x5C;
    unsigned long found;
    for (;;) {
        if (fn_803E812C(r27, K((unsigned char)r28)) != 0) {
            if (key == 0xFF) {
                long ok = 0;
                void* p = *(void**)(rec + 4);
                    if (p != 0 && (fn_803DC734(p) >> 24) == 0xFF) ok = 1;
                if (ok != 0) {
                    found = *(unsigned long*)(rec + 4);
                    break;
                }
            } else if (*(unsigned char*)rec == key) {
                found = *(unsigned long*)(rec + 4);
                break;
            }
        }
        rec += 0x3C;
        r28 += 1;
        if (r28 >= 8) { found = 0; break; }
    }
    long sp14 = fn_803D7BE0(K(arg1.v), (long)found, arg2);
    Ent ent;
    fn_803D14E4(&ent.key);
    fn_803D14F0(&ent.data);
    ent.key = arg1.v;
    if (ent.size < ent.cap) {
        long n = ent.size + 1;
        ent.size = n;
        long idx = n - 1;
        ent.data[idx] = sp14;
    } else {
        unsigned char z = 0;
        fn_803A0C0C(&ent.data, &sp14, &z);
    }
    unsigned long sp18[3];
    sp18[0] = 0; sp18[1] = 0; sp18[2] = 0;
    if (fn_803D4334(self, &ent.key, arg2, sp18) == 0) {
        if (sp18 != 0) if (sp18 != 0) fn_803D6A10(sp18, 0);
        VEC_DTOR(ent.data);
        return 0;
    }
    fn_803D45D0(self, sp18);
    if (sp18 != 0) if (sp18 != 0) fn_803D6A10(sp18, 0);
    VEC_DTOR(ent.data);
    return 1;
}
#pragma dont_inline on

// Find the first list entry (iteration through fn_803D6C4C/6C0C/6BF4/6BE4) accepted by fn_803D7C98 for the key; 0 when none.
// Inlined into the callers (a return from inside the loop compiles to `beq next; b done`).
#pragma dont_inline off
static inline long FindIt(char* self, unsigned long key0) {
    unsigned char key = key0;
    char it[8];
    fn_803D6C4C(it, self);
    while (fn_803D6C0C(it) == 0) {
        long r = fn_803D6BF4(it);
        if (fn_803D7C98((void*)r, K(key)) != 0) return r;
        fn_803D6BE4(it);
    }
    return 0;
}

// 0x803D49D8: r = fn_803D4C30(self, key); if fn_803D7C98 does not accept r, search the list (FindIt); then fn_803D4148(self, key, r)
extern "C" long fn_803D49D8(char* self, unsigned char* arg) {
    long r30 = fn_803D4C30(self, K(*arg));
    if (fn_803D7C98((void*)r30, K(*arg)) == 0) {
        r30 = FindIt(self, *arg);
    }
    return fn_803D4148(self, K(*arg), r30);
}

// 0x803D4AB4: bit loop over the byte at arg: for each set bit i, r = fn_803D4C30(self, i), FindIt when fn_803D7C98 rejects it,
// fn_803D4148(self, i, r); set or clear bit i of the result by the return value. Returns acc << 24.
// NONMATCHING: 83.4% logic verified block by block; the compiler hoists the common `1 << i` / `(unsigned char)acc` of the set/clear arms
// above the branch (the original keeps them in the arms) and the FindIt key copy is placed differently
extern "C" unsigned long fn_803D4AB4(char* self, unsigned char* arg) {
    unsigned long acc = 0;
    unsigned long one = 1;
    unsigned long bit;
    for (unsigned long i = 0; i < 8; i++) {
        if ((*arg & (one << (bit = (unsigned char)i))) != 0) {
            long r24 = fn_803D4C30(self, K(bit));
            if (fn_803D7C98((void*)r24, K(bit)) == 0) {
                r24 = FindIt(self, i);
            }
            if (fn_803D4148(self, K(bit), r24) != 0) {
                unsigned char m = 1 << (unsigned char)i;
                acc = (unsigned char)acc | m;
            } else {
                unsigned char m = ~(1 << (unsigned char)i);
                acc = (unsigned char)acc & m;
            }
        }
    }
    return (unsigned char)acc << 24;
}
#pragma dont_inline on

// 0x803D4BE4 / 0x803D4C30: clamp a byte (0xFF -> 8), key = v*5+4, forward to a sub-object call
extern "C" void fn_803D4BE4(char* self, const K& arg, void* p5, long flag) {
    unsigned char v = arg.v;
    unsigned char w = v;
    if (w == 0xFF) w = 8;
    long key = (unsigned char)w * 5 + 4;
    fn_803B7B5C(self + 0x23C, &key, p5, flag);
}
extern "C" long fn_803D4C30(char* self, const K& arg) {
    unsigned char v = arg.v;
    unsigned char w = v;
    if (w == 0xFF) w = 8;
    long key = (unsigned char)w * 5 + 4;
    return fn_803B7A84(self + 0x23C, &key);
}

// 0x803D4C7C: walk the list at self+0x240 (fn_803B7E8C/7E7C/7E68/7E74); each entry calls fn_803C9F28 + slot 1 of the
// result and stores a byte-derived key with fn_803B7A80; ok = 0 when a lookup fails. Returns ok.
extern "C" long fn_803D4C7C(char* self) {
    long lbl;
    long ok = 1;
    char it[8];
    fn_803B7EB8(it, self + 0x240);
    lbl = lbl_80551190;
    while (fn_803B7E8C(it) == 0) {
        long v10;
        fn_803B7E7C(&v10, it);
        long r28 = 0;
        if (v10 != 0) {
            long spC = v10;
            VC* t = fn_803C9F28(self, &spC);
            if (t != 0) r28 = t->v1(lbl);
            else r28 = 0;
            if (r28 == 0) ok = 0;
        }
        unsigned long* q = fn_803B7E68(it);
        unsigned long t5;
        if (*q >= 0x28) t5 = 0xFF;
        else t5 = *q / 5;
        unsigned char v = t5;
        unsigned char w = v;
        if (w == 0xFF) w = 8;
        long key = (unsigned char)w * 5 + 4;
        fn_803B7A80(self + 0x23C, &key, r28);
        fn_803B7E74(it);
    }
    fn_803B7F04(self + 0x23C);
    return ok;
}

// 0x803D4DA8: as fn_803D4C30 with a second long argument passed by pointer
extern "C" void fn_803D4DA8(char* self, const K& arg, long* arg2) {
    long key;
    long k2 = *arg2;
    unsigned char v = arg.v;
    unsigned char w = v;
    if (w == 0xFF) w = 8;
    key = (unsigned char)w * 5 + 4;
    fn_803B7F80(self + 0x23C, &key, &k2);
}

#pragma dont_inline off
// 0x803D4E00: walk the list at self (fn_803D6C4C/6C0C/6BF4/6BD4); a child with a widget (+0x14) that answers slot 0x50 for the
// point and is accepted by fn_803D7C98 is a candidate: when its widget has no sub-list (slot 0xC) it is returned at once; otherwise
// the point is moved into the widget's frame (slot 0x50 of its +8 object) and the sub-list of fn_803B7814 is searched
// recursively; the first child whose sub-search succeeds is returned, else the first candidate (0 when none)
// NONMATCHING: 98.8% logic verified against the asm; only callee-saved register numbers differ
struct VQ {                                              // vtable view: slot k at byte offset 8 + 4k
    virtual void f0();
    virtual long f1(long);                               // slot 0x0C
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual long f18(void*);                             // slot 0x50
};
extern "C" void* fn_803D4E00(void* self0, short* arg1, const K& arg2) {
    char* self = (char*)self0;
    char it[8];
    fn_803D6C4C(it, self);
    void* r30 = 0;
    fn_803D6C38(it);
    long r31 = lbl_80551058;
    while (fn_803D6C0C(it) == 0) {
        char* t = (char*)fn_803D6BF4(it);
        VQ* x = *(VQ**)(t + 0x14);
        if (x != 0 && x->f18(arg1) != 0) {
            if (fn_803D7C98(t, K(arg2.v)) != 0) {
                VQ* x2 = *(VQ**)(t + 0x14);
                long v = (x2 != 0) ? x2->f1(r31) : 0;
                if (v != 0) {
                    long r28 = fn_803B7814((void*)v);
                    P2 p;
                    p.x = 0;
                    p.y = 0;
                    VQ* M = *(VQ**)(*(char**)(t + 0x14) + 8);
                    M->f18(&p);
                    p.x = (short)(arg1[0] - p.x);
                    p.y = (short)(arg1[1] - p.y);
                    long r24 = 0;
                    if (r28 != 0) {
                        if (fn_803D4E00((void*)r28, &p.x, K(arg2.v)) != 0) r24 = 1;
                    }
                    if (r24 != 0) return t;
                    if (r30 == 0) r30 = t;
                } else {
                    return t;
                }
            }
        }
        fn_803D6BD4(it);
    }
    return r30;
}

// 0x803D4FA4: if (fn_803CA070() == 0 && self->byte+0x58 == 0) add a 2-short offset from fn_803CA0D4(self) into out
extern "C" void fn_803D4FA4(char* self, short* out) {
    if (fn_803CA070(self) == 0 && *(unsigned char*)(self + 0x58) == 0) {
        short* t = (short*)fn_803CA0D4(self);
        short ty = t[2];
        out[0] = (short)(out[0] + t[0]);
        out[1] = (short)(out[1] + ty);
    }
}

#pragma dont_inline off
// 0x803D5020: apply one change record (arg2) to the record arg3 and to the widget arg0. Flag bits of arg2 (byte +0x12):
// b5: fn_803D47C8 on the pending value (arg3 inherits value + b5 when it fails); b3: append arg1 to arg3's vector (when
// fn_803D7C98 accepts it), append arg2's vector to it and, unless arg0+0x54 is set, run fn_803D40B4 on a temporary entry
// holding a copy of arg3's vector (else set b3 in arg3); b4: store arg1 + the 16-byte block arg5 into slot *arg4 (b6) or clear
// it; b1 / b0: apply a default change record to the slot lists at +0x68 / +0x80 of slot i0 / i1 (fn_803D1558 / fn_803D1CD4);
// b2: fn_803D59A8(arg0, arg6). Returns 1.
// NONMATCHING: 97.3% logic verified block by block; frame offsets of the iterator temporaries and the order of the pointer
// computations before the iterator construction differ (uninitialised tag byte copied through a volatile read to keep the copy)
extern "C" long fn_803D5020(void* arg0, long arg1, void* arg2, void* arg3, unsigned char* arg4, void* arg5, long arg6) {
    Rec* in = (Rec*)arg2;
    Rec* out = (Rec*)arg3;
    if (in->f.b5) {
        long pv = in->val;
        if (fn_803D47C8((char*)arg0, K(*arg4), pv) == 0) {
            out->val = in->val;
            out->f.b5 = 1;
        }
    } else if (in->f.b3) {
        if (fn_803D7C98((void*)arg1, K(*arg4)) != 0) {
            long sp1c = arg1;
            if (out->size < out->cap) {
                long n = out->size + 1;
                out->size = n;
                long idx = n - 1;
                out->data[idx] = sp1c;
            } else {
                unsigned char z = 0;
                fn_803A0C0C(out, &sp1c, &z);
            }
            {
                long* oe = out->data + out->size;
                long* b = in->data;
                long* e = in->data + in->size;
                IB e0; e0.p = e;
                It e1; e1.p = e0.p; e1.a = *(volatile unsigned char*)&e0.a;
                IB b0; b0.p = b;
                It b1; b1.p = b0.p; b1.a = *(volatile unsigned char*)&b0.a;
                Tag tg; tg.c = 0;
                fn_803D54D8((PVec*)out, oe, b1, e1, tg);
            }
            if (*(long*)((char*)arg0 + 0x54) == 0) {
                Ent ent;
                fn_803D14E4(&ent.key);
                fn_803D14F0(&ent.data);
                ent.key = *arg4;
                { long t = ent.size; ent.size = t - ent.size; }
                {
                    long* b = out->data;
                    long* e = out->data + out->size;
                    long* pos = ent.data + ent.size;
                    IB e0; e0.p = e;
                    It e1; e1.p = e0.p; e1.a = *(volatile unsigned char*)&e0.a;
                    IB b0; b0.p = b;
                    It b1; b1.p = b0.p; b1.a = *(volatile unsigned char*)&b0.a;
                    Tag tg; tg.c = 0;
                    fn_803D5740((PVec*)&ent.data, pos, b1, e1, tg);
                }
                fn_803D40B4(arg0, &ent.key);
                VEC_DTOR(ent.data);
            } else {
                out->f.b3 = 1;
            }
        }
    }
    if (in->f.b4) {
        char* rec = (char*)arg0 + (*arg4) * 0x3C;
        if (in->f.b6) {
            *(long*)(rec + 0x64) = arg1;
            *(long*)(rec + 0x68) = *(long*)arg5;
            *(unsigned short*)(rec + 0x6C) = *(unsigned short*)((char*)arg5 + 4);
            ((unsigned char*)rec)[0x6E] = ((unsigned char*)arg5)[6];
            *(long*)(rec + 0x70) = *(long*)((char*)arg5 + 8);
            *(long*)(rec + 0x74) = *(long*)((char*)arg5 + 0xC);
            out->f.b6 = 1;
            out->f.b4 = 1;
        } else {
            *(long*)(rec + 0x64) = 0;
            out->f.b6 = 0;
            out->f.b4 = 1;
        }
    }
    if (in->f.b1) {
        char* list = (char*)fn_803D5B5C(arg0);
        unsigned char idx = in->i0;
        Rec r;
        REC_INIT(r);
        fn_803D1558(list, list + idx * 0x3C + 0x68, &r);
        VEC_DTOR(r.data);
    }
    if (in->f.b0) {
        char* list = (char*)fn_803D5B5C(arg0);
        unsigned char idx = in->i1;
        Rec r;
        REC_INIT(r);
        fn_803D1CD4(list, list + idx * 0x3C + 0x80, &r);
        VEC_DTOR(r.data);
    }
    if (in->f.b2) {
        fn_803D59A8((VW*)arg0, arg6);
    }
    return 1;
}

// Range insert of the pointer vector (MSL vector<T*>::insert(pos, first, last) for forward iterators, memmove path):
// n = last - first; when n exceeds the capacity (or size > cap - n) the storage is regrown (fn_803A11A0 recommends the
// capacity, fn_803A1278 reallocates, fn_803A0E7C moves the old ends and frees the old block) and [first,last) is copied at
// the insertion index; otherwise the tail is moved up by n (memmove) and [first,last) is copied at pos. The iterators are
// 12-byte objects passed by value; the tag argument is unused. Two instantiations (0x803D54D8, 0x803D5740) are identical.
#pragma dont_inline off
static inline long* B2(IB x) { return x.p; }
static inline long* B1(IB x) { return B2(x); }
static inline long D1(It a, It b) { return b.p - a.p; }
static inline long* CP(It first, It last, long* dst) {
    while (first.p != last.p) {
        *dst = *B1(first);
        first.p++;
        dst++;
    }
    return dst;
}

// 0x803D54D8: vector range insert, first instantiation
// NONMATCHING: 90.9% one dead 12-byte copy of `first` (stack temporary) missing, in-place path pointer arithmetic folded differently, register numbers; logic verified
extern "C" void fn_803D54D8(PVec* v, long* pos, It first, It last, Tag t) {
    long* oldp;
    long oldcap;
    long n = D1(first, last);
    if (n == 0) return;
    if ((unsigned long)n > v->cap || v->size > v->cap - (unsigned long)n) {
        fn_803A11A0(v, (long)(v->size + n) - (long)v->cap);
        goto grow;
    }
    {
        long* end = v->data + v->size;
        long ea = end - pos;
        long* res = end + n;
        v->size += n;
        long* d = res;
        if (ea != 0) {
            long* lst = res - n;
            long* fst = res - (n + ea);
            long cnt = lst - fst;
            d = res - cnt;
            memmove(d, fst, cnt * 4);
        }
        CP(first, last, d - n);
    }
    return;
grow:
    {
        oldp = v->data;
        oldcap = v->cap;
        long idx = pos - oldp;
        long newcap = fn_803A11A0(v, (long)(v->size + n) - oldcap);
        signed char z = 0;
        fn_803A1278(v, newcap, &z);
        long* dst = v->data + idx;
        CP(first, last, dst);
        fn_803A0E7C(v, oldp, idx, n, oldcap);
    }
}

// 0x803D5740: vector range insert, second instantiation (same code as 0x803D54D8)
// NONMATCHING: 90.9% one dead 12-byte copy of `first` (stack temporary) missing, in-place path pointer arithmetic folded differently, register numbers; logic verified
extern "C" void fn_803D5740(PVec* v, long* pos, It first, It last, Tag t) {
    long* oldp;
    long oldcap;
    long n = D1(first, last);
    if (n == 0) return;
    if ((unsigned long)n > v->cap || v->size > v->cap - (unsigned long)n) {
        fn_803A11A0(v, (long)(v->size + n) - (long)v->cap);
        goto grow;
    }
    {
        long* end = v->data + v->size;
        long ea = end - pos;
        long* res = end + n;
        v->size += n;
        long* d = res;
        if (ea != 0) {
            long* lst = res - n;
            long* fst = res - (n + ea);
            long cnt = lst - fst;
            d = res - cnt;
            memmove(d, fst, cnt * 4);
        }
        CP(first, last, d - n);
    }
    return;
grow:
    {
        oldp = v->data;
        oldcap = v->cap;
        long idx = pos - oldp;
        long newcap = fn_803A11A0(v, (long)(v->size + n) - oldcap);
        signed char z = 0;
        fn_803A1278(v, newcap, &z);
        long* dst = v->data + idx;
        CP(first, last, dst);
        fn_803A0E7C(v, oldp, idx, n, oldcap);
    }
}

#pragma dont_inline on

#pragma dont_inline off
// 0x803D59A8: for each of 8 records (fn_803E7D68 test), build a key from fn_803E7AD8 minus the object's (+0x4C, +0x50)
// offsets and call fn_803D23CC(list, key, &tmp, 1); then fn_803A0DE0 on the temporary
// NONMATCHING: 99.1% logic verified; only callee-saved register numbers differ (the address of the record temporary is hoisted into a register)
extern "C" void fn_803D59A8(VW* arg0, long arg1) {
    long r28 = ((VG*)lbl_8054EB10)->g9();
    long r27 = (long)fn_803D5B5C(arg0);
    unsigned long i = 0;
    do {
        if (fn_803E7D68(r28, K((unsigned char)i)) != 0) {
            Rec t;
            KeyS key;
            REC_INIT0(t);
            long sp10 = fn_803E7AD8(r28, K((unsigned char)i));
            key.a = 0;
            key.x = ((short*)&sp10)[0];
            key.y = ((short*)&sp10)[1];
            key.c = i;
            key.d = arg1;
            VW* temp = arg0->w8();
            short xv = key.x;
            short yv = key.y;
            short nx = (short)(xv - temp->w17());
            short ny = (short)(yv - temp->w18());
            key.x = nx;
            key.y = ny;
            fn_803D23CC(r27, (long*)&key, &t, 1);
            VEC_DTOR(t.data);
        }
        i += 1;
    } while (i < 8);
}

#pragma dont_inline on

// 0x803D5B5C: follow the chain at +0x54, calling virtual slot 8 on each link until it is null; returns the last link

extern "C" void* fn_803D5B5C(void* self0) {
    char* p = (char*)self0;
    for (;;) {
        VB* t = *(VB**)(p + 0x54);
        if (t) {
            p = (char*)t->v8();
        } else {
            return p;
        }
    }
}

// 0x803D5B9C: 1 if both status bytes of (arg1,arg2) are 8 (arg2 record, its +0xC must be <= 1)
extern "C" long fn_803D5B9C(long a, long b, unsigned long* rec) {
    if (rec != 0 && rec[3] > 1) return 0;
    long r = 0;
    if (((unsigned long)fn_803D5C30((void*)a, b) >> 0x18) == 8 && ((unsigned long)fn_803D5CDC((void*)a, b) >> 0x18) == 8) r = 1;
    return r;
}

#pragma dont_inline off
// 0x803D5C30: among the 8 records (stride 0x3C) at self+0x5C, the first with fn_803E812C(index) != 0 and +8 == key
// returns record[0] << 24, else 0x08000000. Index test uses the object at lbl_8054EB10 (slot +0x2C).
extern "C" long fn_803D5C30(void* self0, unsigned long key) {
    char* rec = (char*)self0;
    long r30 = ((VG*)lbl_8054EB10)->g9();
    unsigned long idx = 0;
    rec += 0x5C;
    for (;;) {
        if (fn_803E812C(r30, K((unsigned char)idx)) != 0 && *(unsigned long*)(rec + 8) == key) {
            return (long)(*(unsigned char*)rec) << 24;
        }
        rec += 0x3C;
        idx += 1;
        if (idx >= 8) return 0x08000000;
    }
}

// 0x803D5CDC: as fn_803D5C30 with the key compared at record +0x20
extern "C" long fn_803D5CDC(void* self0, unsigned long key) {
    char* rec = (char*)self0;
    long r30 = ((VG*)lbl_8054EB10)->g9();
    unsigned long idx = 0;
    rec += 0x5C;
    for (;;) {
        if (fn_803E812C(r30, K((unsigned char)idx)) != 0 && *(unsigned long*)(rec + 0x20) == key) {
            return (long)(*(unsigned char*)rec) << 24;
        }
        rec += 0x3C;
        idx += 1;
        if (idx >= 8) return 0x08000000;
    }
}

#pragma dont_inline off
// 0x803D5D88: find the entry for key (arg1 + the offset of fn_803CA0D4 when no override at arg0+0x58) with fn_803D4E00, accept it
// only when it equals the record's pinned entry (+0x7C, when set), and replace the cached entry at record+0x78: virtual slot 0xA8
// (leave) on the old object, slot 0xA4 (enter) on the new one, each with the key struct and a default change record
struct VEnt {                                            // vtable view: slot k at byte offset 8 + 4k
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void
    v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual
    void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void
    v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual
    void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void
    v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38();
    virtual void v39(KeyS*, Rec*);                       // 0xA4: enter
    virtual void v40(KeyS*, Rec*);                       // 0xA8: leave
};
extern "C" void fn_803D5D88(void* arg0, short* arg1, unsigned char* arg2, long arg3) {
    char* rec = (char*)arg0 + (*arg2) * 0x3C;
    P2 pt;
    pt.x = arg1[0];
    pt.y = arg1[1];
    fn_803D4FA4((char*)arg0, &pt.x);
    void* r = fn_803D4E00(arg0, &pt.x, K(*arg2));
    void* var30 = r;
    if (*(void**)(rec + 0x7C) != 0 && r != *(void**)(rec + 0x7C)) var30 = 0;
    unsigned char kc;
    void* current = *(void**)(rec + 0x78);
    if (var30 != current) {
        kc = *arg2;
        KeyS key;
        key.a = 0;
        key.x = pt.x;
        key.y = pt.y;
        key.c = kc;
        key.d = arg3;
        if (current != 0) {
            Rec t;
            REC_INIT0(t);
            (*(VEnt**)(rec + 0x78))->v40(&key, &t);
            VEC_DTOR(t.data);
        }
        *(void**)(rec + 0x78) = var30;
        if (var30 != 0) {
            Rec t;
            REC_INIT0(t);
            ((VEnt*)var30)->v39(&key, &t);
            VEC_DTOR(t.data);
        }
    }
}
#pragma dont_inline off
