#pragma use_lmw_stmw off   // the speed-mode functions of this file save their registers with separate stw / _savegpr_N (not stmw)
#pragma function_align 4          // the original has func_align 4: no loop alignment nops (the default build aligns loop heads on speed)
// Magma widget packet D0700 (0x803E2438-0x803E3AD0). Speed mode = the default "magma" profile (no extra header).
// Shapes used here: a list object (entry pointers at +0x8, count at +0x44, flag at +0x48, capacity at +0x4C) that is
// walked as a stack of nodes; 12-byte pointer-to-member records; virtual objects whose vtable slot is 0x8 + 4*i (v{i}).

struct Itf {
    virtual unsigned long v0(); virtual void* v1(); virtual void v2(); virtual void* v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void* v7();
    virtual void* v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual long v24(); virtual void* v25(long i);
};

struct Tri { unsigned long a, b, c; };               // 12-byte block copied by value
struct Acc { unsigned long v; };                     // 4-byte object the handler (a member function pointer of Acc) is called on
typedef void (Acc::*Pmf12)(void*, void*, long);      // 12-byte pointer-to-member record
// the 256-record pointer-to-member table (0xC00 bytes): record 0 and 255 zeroed records; z() makes the compiler
// emit its word-pair zero loop
static inline void CopyTri(Tri* d, const Tri* s) { *d = *s; }
struct PmfTbl { Tri hdr; unsigned long z[765]; PmfTbl() : z() {} };
inline void* operator new(unsigned long, void* p) { return p; }

// node reached through v1(): w4 = array of pointers, w8 = entry word, w0c = array of words,
// b10 = count of w4, b12 / b14 = priority / level bytes
struct Node {
    void* vt; void** w4; unsigned long w8; void** w0c;
    unsigned char b10; unsigned char b11; unsigned char b12; unsigned char b13; unsigned char b14;
};

// ordered list of object pointers (entries at +0x8 + 4*i, count-1 is the top)
struct List {
    void* w0; void* w4;
    void* e[15];
    unsigned long count;                             // +0x44
    long flag;                                       // +0x48
    long cap;                                        // +0x4C
};

struct Alloc { unsigned char b; };                                     // empty allocator object passed (as a copy of an uninitialised byte) to the string insert

// MSL string as used here (12 bytes): long = {w0 (bit 31 set), size, data}; short = byte0 size, data at +1
struct MgmS { unsigned long w0; unsigned long w4; char* w8; };

struct Arr { void** arr; long count; };              // +0 array of entries, +4 count

extern "C" {
void* fn_803E0E98(void* a, void* b, void* c);
void* fn_803E3224();
Pmf12* fn_803E2590(void* tbl, Itf* key);
void fn_803E2654(List* self);
long fn_803E2474(Itf* self, void* a1, Itf* a2);
void fn_803E2984(List* self, void* arg);
long fn_803E30AC(void* self, Itf* obj, unsigned long key);
void fn_803E31F8(List* self, void* a, void* b, unsigned long c, long d);
void* fn_803E31D0(List* self);
unsigned char fn_803E31A0(void* obj);
long fn_803E2644(List* self);
long fn_803E3178(void* a, void* b);
unsigned char fn_803E2954(void* self);
void fn_803E3584(void* obj, long* num, MgmS* s);
void fn_803E34B8(MgmS* out, MgmS* s, const char* cs);
void* fn_803E3780(void* self, void* a, void* b, void* c);
void fn_803E3838(void* self, unsigned long* a, long n);
void fn_803E38B4(void* self, void* rec);
void fn_803E3968(void* self, void* obj, void* rec);
unsigned char fn_80402010(void* self);
void fn_8039A4D0(void* dst, void* src);
void fn_8039A55C(void* self, unsigned long res);
void* fn_80393778(void* self, long pos, long cnt, const char* first, const char* last, Alloc* c);
void fn_8039FB20(void* self, void* s);
void fn_8039FB8C(void* self, const char* s);
void fn_8038F8CC(void* self, long del);
MgmS* fn_803E1284(MgmS* self, const MgmS* src, unsigned long pos, unsigned long n);
const char* fn_803E11DC(const char* fmt, ...);
void fn_804044E4(void* out, void* self);
long __ptmf_test(void* p);
long __ptmf_cmpr(void* a, void* b);
void* __ptmf_scall(void* a, void* b, void* c, void* d);
unsigned long strlen(const char* s);
int atoi(const char* s);
extern char lbl_80549568[];
extern void* lbl_80551150;
extern signed char lbl_8054EDD8;
extern Pmf12 lbl_8042DF28;
extern char lbl_80546978[];
extern char lbl_80448F40[];
extern char lbl_8049BDE8[];
extern char lbl_8049BD10[], lbl_8049BD78[], lbl_8049BD88[], lbl_8049BDA8[];
extern void* lbl_80550FF8, *lbl_80551018, *lbl_80551058, *lbl_80551020, *lbl_80551028, *lbl_80551068;
extern void* lbl_80551030, *lbl_80551070, *lbl_805510B0, *lbl_80551050, *lbl_80551060, *lbl_80551090;
extern void* lbl_80551480, *lbl_805511F8, *lbl_805511E0, *lbl_80551450, *lbl_80551460, *lbl_80551458;
extern void* lbl_80551448, *lbl_805512B8, *lbl_805512A8, *lbl_805512A0, *lbl_805512C0, *lbl_805512B0;
extern void* lbl_805512C8, *lbl_805512D0, *lbl_805512D8;
extern void* lbl_805510E8, *lbl_80551178, *lbl_80551130, *lbl_80550FD8, *lbl_80551128, *lbl_805511A8;
extern char _current_locale[];
}

// 0x803E2438: *out = fn_803E0E98(a, b, c)
extern "C" void fn_803E2438(void** out, void* a, void* b, void* c) {
    *out = fn_803E0E98(a, b, c);
}

// 0x803E32F4: builds in `out` a name for `s` that fn_803E2474 does not know yet: s is split into a base text and a trailing
// number (fn_803E3584); the first candidate is s itself, the following ones are "<base><n>" for n = number+1, ... (the
// format "<base>%d" is built once and printed with fn_803E11DC). The loop ends when fn_803E2474(a, out, c) (the lookup
// of the name) yields nothing or `a` itself; the array d (entries with the name hash at +8) is searched first.
extern "C" void fn_803E32F4(void* out, void* a, MgmS* s, void* c, Arr* d) {
    unsigned long* o = (unsigned long*)out;
    int first = 1;
    MgmS* p4;                                          // address of t4 / t3 + 1 kept in registers across the loop
    char* t3p;
    MgmS t1;
    MgmS* p1 = (MgmS*)(void*)&t1;   // the void* round trip keeps the address in a register (the original reuses it for two calls)
    MgmS t3;
    MgmS t2;
    MgmS t4;
    long cnt;
    void* r;
    t1.w0 = 0; t1.w4 = 0; t1.w8 = 0;
    cnt = 0;
    fn_803E3584(p1, &cnt, s);
    fn_803E34B8(&t2, p1, (const char*)lbl_8049BDE8 + 0x667);
    fn_8039A4D0(&t3, &t2);
    fn_8038F8CC(&t2, -1);
    o[0] = 0; o[1] = 0; o[2] = 0;
    t3p = (char*)&t3 + 1;
    p4 = &t4;
    do {
        if (first) {
            fn_8039FB20(out, s);
            first = 0;
        } else {
            long n1 = ++cnt;
            fn_8039FB8C(&t4, fn_803E11DC(((t3.w0 >> 31) == 0) ? t3p : t3.w8, n1));
            fn_8039FB20(out, &t4);
            fn_8038F8CC(p4, 0);
        }
        r = (void*)fn_803E2474((Itf*)a, out, (Itf*)c);
        if (r == 0 || r == a) {
            if (d != 0) {
                unsigned long n = d->count;
                unsigned long key;
                fn_804044E4(&key, out);
                for (unsigned long i = 0; i < n; i++) {
                    unsigned long* e = (unsigned long*)d->arr[i];
                    if (e[2] == key) { r = d->arr[i]; break; }
                }
            }
        }
    } while (r != 0 && r != a);
    fn_8038F8CC(&t3, 0);
    fn_8038F8CC(&t1, 0);
}

// 0x803E2474 (defined after its caller fn_803E32F4: the original calls it out of line): looks up the pointer-to-member
// handler for key `self` (fn_803E2590 over the static table fn_803E3224) and calls it with this = a 4-byte local,
// (target, a1, 0); target = self->v8() when set, else a2. Returns the local's first word (uninitialised in the
// original when no handler is found: the original reads the local either way)
extern "C" long fn_803E2474(Itf* self, void* a1, Itf* a2) {
    if (self->v8()) {
        void* obj = self->v8();
        Acc L;
        Pmf12 pmf = *fn_803E2590(fn_803E3224(), self);
        if (pmf) (L.*pmf)(obj, a1, 0);
        return L.v;
    } else {
        Acc L;
        Pmf12 pmf = *fn_803E2590(fn_803E3224(), self);
        if (pmf) (L.*pmf)(a2, a1, 0);
        return L.v;
    }
}

// 0x803E2590: walks a stack of nodes (seeded with key->v0()) and returns the 12-byte record of tbl selected by
// the level byte (+0x14 of v1()) or tbl itself when the stack runs out
extern "C" Pmf12* fn_803E2590(void* tbl, Itf* key) {
    List stk;
    fn_803E31F8(&stk, lbl_80551150, (void*)key->v0(), 1, -1);
    Pmf12* r;
    while (fn_803E2644(&stk) == 0) {
        unsigned char lvl = fn_803E31A0(fn_803E31D0(&stk));
        Pmf12* e = (Pmf12*)(((unsigned long)tbl + lvl * 12) + 0xc);   // integer form: keeps tbl + lvl*12 in a temporary before adding 0xc
        if (fn_803E3178(e, tbl) == 0) {
            r = e;
            goto done;
        }
        fn_803E2654(&stk);
    }
    r = (Pmf12*)tbl;
done:
    return r;
}

// 0x803E2644: list is empty
extern "C" long fn_803E2644(List* self) {
    return self->count == 0;
}

// element address of a node's child array by BYTE offset (the pre-scaled offset is kept in a register by the original)
#define CHILD(n, off) (*(void**)((char*)((Node*)(n))->w4 + (off)))

// 0x803E2654: one step of the node walk over the class tree held in the stack `self` (flag 0: children by w8 / w0c;
// flag 1: priority-ordered children w4[]). Descend into the first child when possible, else pop and take the next sibling
// of the parent (fn_803E2984 with arg 0 climbs further up).
extern "C" void fn_803E2654(List* self) {
    long i0 = self->count - 1;
    Itf* top = (Itf*)self->e[i0];
    if (self->flag == 0) {
        if (((Node*)top->v1())->w8 != 0 && (unsigned long)(self->count - 1) < (unsigned long)self->cap) {
            self->e[self->count] = (void*)((Node*)top->v1())->w8;
            self->count++;
            return;
        }
        self->count--;
        if (self->count == 0) return;
        long i1 = self->count - 1;
        void* key = self->e[i1];
        long idx = fn_803E30AC(self, top, (unsigned long)key);
        if (((Node*)top->v1())->w0c[idx] != 0) {
            self->e[self->count] = ((Node*)top->v1())->w0c[idx];
            self->count++;
        } else {
            fn_803E2984(self, 0);
        }
        return;
    }
    if (self->flag == 1) {
        if (((Node*)top->v1())->b10 != 0) {
            if ((unsigned long)fn_803E2954(*(void**)((Node*)top->v1())->w4) >= (unsigned long)fn_803E2954(self->w0) && (unsigned long)(self->count - 1) < (unsigned long)self->cap) {
                self->e[self->count] = *(void**)((Node*)top->v1())->w4;
                self->count++;
                return;
            }
        }
        self->count--;
        if (self->count == 0) return;
        long i2 = self->count - 1;
        Itf* sub = (Itf*)self->e[i2];
        unsigned long idx = fn_803E30AC(self, sub, (unsigned long)top);
        if (idx + 1 < ((Node*)sub->v1())->b10) {
            unsigned long k = (idx + 1) * 4;
            if ((unsigned long)fn_803E2954(CHILD(sub->v1(), k)) >= (unsigned long)fn_803E2954(self->w0)) {
                self->e[self->count] = CHILD(sub->v1(), k);
                self->count++;
                return;
            }
        }
        fn_803E2984(self, 0);
    }
}

// 0x803E2954: the priority byte (+0x12) of the object returned by v1 of self
// (defined before fn_803E2984 so that the root of that function inlines it, like the original)
extern "C" inline unsigned char fn_803E2954(void* self) {
    Node* n = (Node*)((Itf*)self)->v1();
    return n->b12;
}

// 0x803E30AC: index k of obj->v1()->w4 whose entry equals key, or -1 (self unused)
// (defined before fn_803E2984 for the same reason; address order is 2984 then 30AC)
extern "C" inline long fn_803E30AC(void* self, Itf* obj, unsigned long key) {
    (void)self;
    unsigned long* p = (unsigned long*)((Node*)obj->v1())->w4;
    unsigned long n = ((Node*)obj->v1())->b10;
    while (n != 0) {
        n--;
        if (*p == key) return ((Node*)obj->v1())->b10 - 1 - n;
        p++;
    }
    return -1;
}

// 0x803E2984: the same step with an `arg` that enables the descend part; fn_803E2654 calls it with arg 0 to climb.
// The original is an inline-style recursive function: its root inlines fn_803E30AC / fn_803E2954 and one copy of
// itself (arg 0) at each recursion site, where the callees stay calls. Written as `inline` so the compiler does the same.
// NONMATCHING: 99.5% identical instruction sequence; only the callee-saved register numbers r28/r29 are swapped in the two
// inlined copies (top/sub vs index) and in the sibling test of the root
extern "C" inline void fn_803E2984(List* self, void* arg) {
    long i0 = self->count - 1;
    Itf* top = (Itf*)self->e[i0];
    if (self->flag == 0) {
        if (arg != 0) {
            if (((Node*)top->v1())->w8 != 0 && (unsigned long)(self->count - 1) < (unsigned long)self->cap) {
                self->e[self->count] = (void*)((Node*)top->v1())->w8;
                self->count++;
                return;
            }
        }
        self->count--;
        if (self->count == 0) return;
        long i1 = self->count - 1;
        void* key = self->e[i1];
        long idx = fn_803E30AC(self, top, (unsigned long)key);
        if (((Node*)top->v1())->w0c[idx] != 0) {
            self->e[self->count] = ((Node*)top->v1())->w0c[idx];
            self->count++;
            return;
        }
        fn_803E2984(self, 0);
        return;
    }
    if (self->flag == 1) {
        if (arg != 0 && ((Node*)top->v1())->b10 != 0) {
            if (fn_803E2954(*(void**)((Node*)top->v1())->w4) >= fn_803E2954(self->w0) && (unsigned long)(self->count - 1) < (unsigned long)self->cap) {
                self->e[self->count] = *(void**)((Node*)top->v1())->w4;
                self->count++;
                return;
            }
        }
        self->count--;
        if (self->count == 0) return;
        long i2 = self->count - 1;
        Itf* sub = (Itf*)self->e[i2];
        unsigned long idx = fn_803E30AC(self, sub, (unsigned long)top);
        if (idx + 1 < ((Node*)sub->v1())->b10) {
            unsigned long k = (idx + 1) * 4;
            if (fn_803E2954(CHILD(sub->v1(), k)) >= fn_803E2954(self->w0)) {
                self->e[self->count] = CHILD(sub->v1(), k);
                self->count++;
                return;
            }
        }
        fn_803E2984(self, 0);
    }
}

// 0x803E316C: address of the static table lbl_80549568
extern "C" void* fn_803E316C() {
    return lbl_80549568;
}

// 0x803E3178: __ptmf_cmpr(a, b) == 0
extern "C" long fn_803E3178(void* a, void* b) {
    return __ptmf_cmpr(a, b) == 0;
}

// 0x803E31A0: the level byte (+0x14) of the object returned by v1 of obj
extern "C" unsigned char fn_803E31A0(void* obj) {
    Node* n = (Node*)((Itf*)obj)->v1();
    return n->b14;
}

// 0x803E31D0: top entry (count - 1) of the list or 0
extern "C" void* fn_803E31D0(List* self) {
    long n = self->count;
    if (n != 0) { long i = n - 1; return self->e[i]; }
    return 0;
}

// 0x803E31F8: initialises the list with one entry b (count = 1)
extern "C" void fn_803E31F8(List* self, void* a, void* b, unsigned long c, long d) {
    self->w0 = a;
    self->w4 = b;
    self->flag = c;
    self->cap = d;
    self->count = 0;
    self->e[0] = b;
    unsigned long c1 = *(volatile unsigned long*)&self->count;
    self->count = c1 + 1;
}

// 0x803E3224: returns the static table lbl_80546978 (built once: six {class object, member-function record} entries
// copied from the constant table lbl_80448F40, their class objects filled in, then fn_803E3780 constructs the table)
extern "C" void* fn_803E3224() {
    struct Ent16 { void* w0; unsigned long w4; unsigned long w8; unsigned long wC; };
    struct Blk96 { unsigned long w[24]; };
    Ent16 ents[6];
    *(Blk96*)ents = *(Blk96*)lbl_80448F40;
    ents[0].w0 = lbl_805510E8;
    ents[1].w0 = lbl_80551178;
    ents[2].w0 = lbl_80551130;
    ents[3].w0 = lbl_80550FD8;
    ents[4].w0 = lbl_80551128;
    ents[5].w0 = lbl_805511A8;
    if (lbl_8054EDD8 == 0) {
        Pmf12 hdr = lbl_8042DF28;
        fn_803E3780(lbl_80546978, ents, (void*)6, &hdr);
        lbl_8054EDD8 = 1;
    }
    return lbl_80546978;
}

// 0x803E3584: parses the decimal number at the end of s into *num and pushes the text before it into self
// (MSL isdigit(c): c outside 0..255 -> 0, else ctype table bit 8; the locale table is read inside the loop and hoisted)
static inline int Isdigit(int c) { return (int)(c < 0 || c > 0xff ? 0 : ((*(unsigned short**)(*(char**)((char*)_current_locale + 0x38) + 8))[c] & 8)); }
extern "C" void fn_803E3584(void* self, long* num, MgmS* s) {
    long isShort = ((s->w0 >> 31) == 0);
    long size = isShort ? (long)(((unsigned char*)s)[0] & 0x7f) : (long)s->w4;
    long i = size - 1;
    signed char* d;
    while (i >= 0 && (d = (isShort ? (signed char*)s + 1 : (signed char*)s->w8), Isdigit(d[i])) != 0) i--;
    char* dp = isShort ? (char*)s + 1 : s->w8;
    *num = atoi(&dp[i + 1]);
    MgmS t14;
    fn_803E1284(&t14, s, 0, i + 1);
    MgmS t8;
    fn_8039A4D0(&t8, &t14);
    fn_8039FB20(self, &t8);
    fn_8038F8CC(&t8, 0);
    fn_8038F8CC(&t14, -1);
}

// 0x803E34B8: out = s + cs (out is cleared first)
extern "C" void fn_803E34B8(MgmS* out, MgmS* s, const char* cs) {
    out->w0 = 0; out->w4 = 0; out->w8 = 0;
    unsigned long n = strlen(cs);
    unsigned long len;
    char* first;
    if (!(s->w0 >> 31)) {
        first = (char*)s + 1;
        len = ((unsigned char*)s)[0] & 0x7f;
    } else {
        first = s->w8;
        len = s->w4;
    }
    fn_8039A55C(out, len + n);
    Alloc a1;
    Alloc c1 = a1;
    void* t = fn_80393778(out, 0, 0, first, first + len, &c1);
    Alloc a2;
    Alloc c2 = a2;
    fn_80393778(t, (long)len, 0, cs, cs + n, &c2);
}

// 0x803E3780: constructor of the 256-record pointer-to-member table (0xC00 bytes): record 0 = the empty record
// lbl_8042DF28, the other 255 records zeroed, then `rec` is stored into the matching records (fn_803E38B4) and the
// `b` entries `a` (16 bytes each: class object + record) are inserted (fn_803E3838)
// NONMATCHING: 95.7% the original is the class constructor itself (no null test); the placement new needed to get the compiler's; logic verified
// array value-initialisation loop adds `cmpwi r3,0 / beq` (8 bytes); everything else is identical
extern "C" void* fn_803E3780(void* self, void* a, void* b, void* c) {
    *(Pmf12*)self = lbl_8042DF28;
    new (self) PmfTbl();
    Tri local = *(Tri*)c;
    fn_803E38B4(self, &local);
    fn_803E3838(self, (unsigned long*)a, (long)b);
    return self;
}

// 0x803E3838: inserts n 0x10-byte entries (word 0 = object, words 1-3 = record) into self
extern "C" void fn_803E3838(void* self, unsigned long* a, long n) {
    while (n-- > 0) {
        Pmf12 local = *(Pmf12*)(a + 1);
        fn_803E3968(self, (void*)a[0], &local);
        a += 4;
    }
}

// 0x803E3968: stores rec at +0xC of the 12-byte slot self + 12 * obj->v1()->b14
extern "C" void fn_803E3968(void* self, void* obj, void* rec) {
    unsigned char n = ((Node*)((Itf*)obj)->v1())->b14;
    Pmf12* slot = (Pmf12*)((char*)self + n * 12 + 0xc);
    *slot = *(Pmf12*)rec;
}

// 0x803E38B4: copies rec into every 12-byte slot from self+0xC whose compare with self is equal, then into self
extern "C" void fn_803E38B4(void* self, void* rec) {
    Pmf12* r = (Pmf12*)rec;
    Pmf12* e = (Pmf12*)((char*)self + 0xc);
    unsigned char k = fn_80402010(self);
    while (k-- != 0) {
        if (fn_803E3178(e, self)) {
            *e = *r;
        }
        e++;
    }
    *(Pmf12*)self = *r;
}

// 0x803E36D0: the child object (element w8, with w30 == *key) of the container at self+0x14, or 0
extern "C" void* fn_803E36D0(Itf* self, unsigned long* key) {
    Itf* c = *(Itf**)((char*)self + 0x14);
    for (unsigned long i = 0; i < c->v24(); i++) {
        Itf* o = (Itf*)((Node*)c->v25(i))->w8;
        long found = 0;
        if (o != 0 && *(unsigned long*)((char*)o + 0x30) == *key) found = 1;
        if (found) return o;
    }
    return 0;
}

// 0x803E39D4: copies the module's pointer globals into the 0x8049BD10 / BD78 / BD88 / BDA8 tables
extern "C" void fn_803E39D4() {
    *(void**)(lbl_8049BD10 + 0x00) = lbl_80550FF8;
    *(void**)(lbl_8049BD10 + 0x08) = lbl_80551018;
    *(void**)(lbl_8049BD10 + 0x10) = lbl_80551058;
    *(void**)(lbl_8049BD10 + 0x18) = lbl_80551020;
    *(void**)(lbl_8049BD10 + 0x20) = lbl_80551028;
    *(void**)(lbl_8049BD10 + 0x28) = lbl_80551068;
    *(void**)(lbl_8049BD10 + 0x30) = lbl_80551030;
    *(void**)(lbl_8049BD10 + 0x38) = lbl_80551070;
    *(void**)(lbl_8049BD10 + 0x40) = lbl_805510B0;
    *(void**)(lbl_8049BD10 + 0x48) = lbl_80551050;
    *(void**)(lbl_8049BD10 + 0x50) = lbl_80551060;
    *(void**)(lbl_8049BD10 + 0x58) = lbl_80551090;
    *(void**)(lbl_8049BD10 + 0x60) = lbl_80551480;
    *(void**)(lbl_8049BD78 + 0x00) = lbl_805511F8;
    *(void**)(lbl_8049BD78 + 0x08) = lbl_805511E0;
    *(void**)(lbl_8049BD88 + 0x00) = lbl_80551450;
    *(void**)(lbl_8049BD88 + 0x08) = lbl_80551460;
    *(void**)(lbl_8049BD88 + 0x10) = lbl_80551458;
    *(void**)(lbl_8049BD88 + 0x18) = lbl_80551448;
    *(void**)(lbl_8049BDA8 + 0x00) = lbl_805512B8;
    *(void**)(lbl_8049BDA8 + 0x08) = lbl_805512A8;
    *(void**)(lbl_8049BDA8 + 0x10) = lbl_805512A0;
    *(void**)(lbl_8049BDA8 + 0x18) = lbl_805512C0;
    *(void**)(lbl_8049BDA8 + 0x20) = lbl_805512B0;
    *(void**)(lbl_8049BDA8 + 0x28) = lbl_805512C8;
    *(void**)(lbl_8049BDA8 + 0x30) = lbl_805512D0;
    *(void**)(lbl_8049BDA8 + 0x38) = lbl_805512D8;
}
