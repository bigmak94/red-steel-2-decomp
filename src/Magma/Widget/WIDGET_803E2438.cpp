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

struct PTarget { long method(void*, void*); };
typedef long (PTarget::*PMFL)(void*, void*);
struct Pmf12 { PMFL pmf; unsigned long w8; };        // 12-byte record: pointer-to-member and one word
struct Tri { unsigned long a, b, c; };               // 12-byte block copied by value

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
    unsigned long flag;                              // +0x48
    long cap;                                        // +0x4C
};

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
void fn_803E3838(void* self, void* a, long n);
void fn_803E38B4(void* self, void* rec);
void fn_803E3968(void* self, void* obj, void* rec);
long fn_80402010(void* self);
void fn_8039A4D0(void* dst, void* src);
void fn_8039A55C(void* self, unsigned long res);
void* fn_80393778(void* self, long pos, long cnt, const char* first, const char* last, unsigned char* c);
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
extern char lbl_8042DF28[];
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

// 0x803E32F4: fills out with the names found for s (loop over the candidates until fn_803E2474 yields none)
// NONMATCHING: 78.7% candidate-search loop and its out-of-line calls (2474, 3584, 34B8) are scheduled differently
extern "C" void fn_803E32F4(void* out, void* a, MgmS* s, void* c, Arr* d) {
    unsigned long* o = (unsigned long*)out;
    MgmS t1, t2, t3, t4;
    unsigned long cnt = 0;
    t1.w0 = 0; t1.w4 = 0; t1.w8 = 0;
    fn_803E3584(&t1, (long*)&cnt, s);
    fn_803E34B8(&t2, &t1, (const char*)lbl_8049BDE8 + 0x667);
    fn_8039A4D0(&t3, &t2);
    fn_8038F8CC(&t2, -1);
    o[0] = 0; o[1] = 0; o[2] = 0;
    int first = 1;
    for (;;) {
        if (first) {
            fn_8039FB20(out, s);
            first = 0;
        } else {
            cnt++;
            char* data = (t3.w0 >> 31) ? t3.w8 : (char*)&t3 + 1;
            const char* name = fn_803E11DC(data);
            fn_8039FB8C(&t4, name);
            fn_8039FB20(out, &t4);
            fn_8038F8CC(&t4, 0);
        }
        long r = fn_803E2474((Itf*)a, out, (Itf*)c);
        if (!(r != 0 && r != (long)a) && d != 0 && d->count > 0) {
            unsigned long key;
            fn_804044E4(&key, out);
            for (long i = 0; i < d->count; i++) {
                if (((unsigned long*)d->arr[i])[2] == key) { r = (long)d->arr[i]; break; }
            }
        }
        if (r == 0) break;
        if (r != (long)a) continue;
        break;
    }
    fn_8038F8CC(&t3, 0);
    fn_8038F8CC(&t1, 0);
}

// 0x803E2474 (defined after its caller fn_803E32F4: the original calls it out of line): when self->v8() is set, the pmf chosen by fn_803E2590 is called on the v8 object with (a1, 0);
// otherwise on a2 (the same call on the argument)
// NONMATCHING: 88.4% __ptmf_scall call form: original passes the pointer-to-member in r12 and a return buffer; record layout differs
extern "C" long fn_803E2474(Itf* self, void* a1, Itf* a2) {
    unsigned long r;
    if (self->v8()) {
        Itf* obj = (Itf*)self->v8();
        Pmf12 tmp = *fn_803E2590(fn_803E3224(), self);
        if (__ptmf_test(&tmp)) {
            unsigned long obj8;
            __ptmf_scall(&obj8, obj, a1, 0);
            r = obj8;
        }
    } else {
        Pmf12 tmp = *fn_803E2590(fn_803E3224(), self);
        if (__ptmf_test(&tmp)) {
            unsigned long obj8;
            __ptmf_scall(&obj8, a2, a1, 0);
            r = obj8;
        }
    }
    return r;
}

// 0x803E2590: walks a stack of nodes (seeded with key->v0()) and returns the 12-byte record of tbl selected by
// the level byte (+0x14 of v1()) or tbl itself when the stack runs out
// NONMATCHING: 95.2% node walk: the register for the level byte differs
extern "C" Pmf12* fn_803E2590(void* tbl, Itf* key) {
    List stk;
    fn_803E31F8(&stk, lbl_80551150, (void*)key->v0(), 1, -1);
    while (fn_803E2644(&stk) == 0) {
        unsigned char lvl = fn_803E31A0(fn_803E31D0(&stk));
        Pmf12* e = (Pmf12*)((char*)tbl + lvl * 12 + 0xc);
        if (fn_803E3178(e, tbl) == 0) return e;
        fn_803E2654(&stk);
    }
    return (Pmf12*)tbl;
}

// 0x803E2644: list is empty
extern "C" long fn_803E2644(List* self) {
    return self->count == 0;
}

// 0x803E2654: one step of the node walk (flag 0: children by w8 / w0c; flag 1: priority-ordered children)
// NONMATCHING: 91.7% flag-1 priority branch: 4 bytes longer than the original
extern "C" void fn_803E2654(List* self) {
    Itf* top = (Itf*)self->e[self->count - 1];
    if (self->flag == 0) {
        if (((Node*)top->v1())->w8 != 0 && (long)(self->count - 1) < self->cap) {
            self->e[self->count] = (void*)((Node*)top->v1())->w8;
            self->count++;
            return;
        }
        self->count--;
        if (self->count == 0) return;
        void* key = self->e[self->count - 1];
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
            unsigned char a = fn_803E2954(self->w0);
            if (fn_803E2954(*(void**)((Node*)top->v1())->w4) >= a && (long)(self->count - 1) < self->cap) {
                self->e[self->count] = *(void**)((Node*)top->v1())->w4;
                self->count++;
                return;
            }
        }
        self->count--;
        if (self->count == 0) return;
        Itf* sub = (Itf*)self->e[self->count - 1];
        long idx = fn_803E30AC(self, sub, (unsigned long)top);
        if (idx + 1 < (long)((Node*)sub->v1())->b10) {
            unsigned char a = fn_803E2954(self->w0);
            if (fn_803E2954(((Node*)sub->v1())->w4[idx + 1]) >= a) {
                self->e[self->count] = ((Node*)sub->v1())->w4[idx + 1];
                self->count++;
                return;
            }
        }
        fn_803E2984(self, 0);
    }
}

// 0x803E2954: the priority byte (+0x12) of the object returned by v1 of self
extern "C" unsigned char fn_803E2954(void* self) {
    Node* n = (Node*)((Itf*)self)->v1();
    return n->b12;
}

// 0x803E2984: the variant of fn_803E2654 that is also given an argument (arg == 0 selects the plain pop)
// NONMATCHING: 64.7% flag-1 branches re-call v1() in more places in the original (1832 bytes); merged here
extern "C" void fn_803E2984(List* self, void* arg) {
    Itf* top = (Itf*)self->e[self->count - 1];
    if (self->flag == 0) {
        if (arg != 0) {
            if (((Node*)top->v1())->w8 != 0 && (long)(self->count - 1) < self->cap) {
                self->e[self->count] = (void*)((Node*)top->v1())->w8;
                self->count++;
                return;
            }
        }
        self->count--;
        if (self->count == 0) return;
        Itf* key = (Itf*)self->e[self->count - 1];
        unsigned long* p = (unsigned long*)((Node*)top->v1())->w4;
        unsigned long n = ((Node*)top->v1())->b10;
        long idx = -1;
        while (n != 0) {
            n--;
            if (*p == (unsigned long)key) { idx = ((Node*)top->v1())->b10 - 1 - n; break; }
            p++;
        }
        if (((Node*)top->v1())->w0c[idx] != 0) {
            self->e[self->count] = ((Node*)top->v1())->w0c[idx];
            self->count++;
            return;
        }
        self->count--;
        if (self->count == 0) return;
        long j = fn_803E30AC(self, key, (unsigned long)self->e[self->count - 1]);
        if (((Node*)key->v1())->w0c[j] != 0) {
            self->e[self->count] = ((Node*)key->v1())->w0c[j];
            self->count++;
            return;
        }
        fn_803E2984(self, 0);
        return;
    }
    if (self->flag == 1) {
        if (arg != 0 && ((Node*)top->v1())->b10 != 0) {
            unsigned char a = fn_803E2954(*(void**)((Node*)top->v1())->w4);
            unsigned char b = fn_803E2954(self->w0);
            if (a >= b && (long)(self->count - 1) < self->cap) {
                self->e[self->count] = *(void**)((Node*)top->v1())->w4;
                self->count++;
                return;
            }
        }
        self->count--;
        if (self->count == 0) return;
        Itf* sub = (Itf*)self->e[self->count - 1];
        unsigned long* p = (unsigned long*)((Node*)sub->v1())->w4;
        unsigned long n = ((Node*)sub->v1())->b10;
        long idx = -1;
        while (n != 0) {
            n--;
            if (*p == (unsigned long)top) { idx = ((Node*)sub->v1())->b10 - 1 - n; break; }
            p++;
        }
        if (idx + 1 < (long)((Node*)sub->v1())->b10) {
            unsigned char a = fn_803E2954(self->w0);
            if (fn_803E2954(((Node*)sub->v1())->w4[idx + 1]) >= a) {
                self->e[self->count] = ((Node*)sub->v1())->w4[idx + 1];
                self->count++;
                return;
            }
        }
        self->count--;
        if (self->count == 0) return;
        Itf* obj = (Itf*)self->e[self->count - 1];
        long j = fn_803E30AC(self, obj, (unsigned long)sub);
        if (j + 1 >= (long)((Node*)obj->v1())->b10) {
            fn_803E2984(self, 0);
            return;
        }
        if (fn_803E2954(((Node*)obj->v1())->w4[j + 1]) < fn_803E2954(self->w0)) {
            fn_803E2984(self, 0);
            return;
        }
        self->e[self->count] = ((Node*)obj->v1())->w4[j + 1];
        self->count++;
    }
}

// 0x803E30AC: index k of obj->v1()->w4 whose entry equals key, or -1 (self unused)
extern "C" long fn_803E30AC(void* self, Itf* obj, unsigned long key) {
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

// 0x803E3224: returns the static table lbl_80546978 (filled once: six 0x10-byte entries and one 12-byte header)
// NONMATCHING: 79.6% table copy: original uses a CTR loop with lwzu/stwu; ctype locals and fn_803E3780 argument registers differ
extern "C" void* fn_803E3224() {
    struct Ent16 { void* w0; unsigned long w4; unsigned long w8; unsigned long wC; };
    unsigned long buf[25];
    Ent16* ents = (Ent16*)(buf + 1);
    unsigned long* sp = (unsigned long*)(lbl_80448F40 - 4);
    unsigned long* dp = buf;
    unsigned long* ee = dp + 24; while (dp != ee) { dp[1] = sp[1]; sp += 2; dp += 2; dp[0] = sp[0]; }
    ents[0].w0 = lbl_805510E8;
    ents[1].w0 = lbl_80551178;
    ents[2].w0 = lbl_80551130;
    ents[3].w0 = lbl_80550FD8;
    ents[4].w0 = lbl_80551128;
    ents[5].w0 = lbl_805511A8;
    if (lbl_8054EDD8 == 0) {
        Tri hdr = *(Tri*)lbl_8042DF28;
        fn_803E3780(lbl_80546978, ents, (void*)6, &hdr);
        lbl_8054EDD8 = 1;
    }
    return lbl_80546978;
}

// 0x803E3584: parses the decimal number at the end of s into *num and pushes the text before it into self
// NONMATCHING: 82.7% ctype table lookup bool form and locale pointer hoisting differ; loop uses CTR here
extern "C" void fn_803E3584(void* self, long* num, MgmS* s) {
    unsigned long isShort = (s->w0 >> 31) == 0;
    long size = isShort ? (long)(((unsigned char*)s)[0] & 0x7f) : (long)s->w4;
    long i = size - 1;
    for (;;) {
        if (i < 0) break;
        signed char c = isShort ? ((signed char*)s + 1)[i] : ((signed char*)s->w8)[i];
        long r0 = 0;
        if (!((unsigned long)(long)c > 0xff)) {
            unsigned short* ct = *(unsigned short**)(*(char**)((char*)_current_locale + 0x38) + 8);
            r0 = ct[(unsigned char)c] & 8;
        }
        if (r0 == 0) break;
        i--;
    }
    *num = atoi((isShort ? (char*)s + 1 : s->w8) + i + 1);
    MgmS t14;
    fn_803E1284(&t14, s, 0, i + 1);
    MgmS t8;
    fn_8039A4D0(&t8, &t14);
    fn_8039FB20(self, &t8);
    fn_8038F8CC(&t8, 0);
    fn_8038F8CC(&t14, -1);
}

// 0x803E34B8: out = s + cs (out is cleared first)
// NONMATCHING: 85.8% register allocation (6 saved registers instead of 5) and byte locals of the two fn_80393778 calls differ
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
    unsigned char c1 = 0;
    fn_80393778(out, 0, 0, first, first + len, &c1);
    unsigned char c2 = 0;
    fn_80393778(out, (long)len, 0, cs, cs + n, &c2);
}

// 0x803E3780: fills self with the 0x17E-word zero block, copies the header and the table, then runs 38B4 and 3838
// NONMATCHING: 76.8% zeroing loop: only the countdown form is not unrolled, register use differs
extern "C" void* fn_803E3780(void* self, void* a, void* b, void* c) {
    *(Tri*)self = *(Tri*)lbl_8042DF28;
    unsigned long* p = (unsigned long*)((char*)self + 8);
    unsigned long cnt = 0x17e;
    do {
        p[1] = 0;
        p += 2;
        p[0] = 0;
    } while (--cnt != 0);
    p[1] = 0;
    Tri local = *(Tri*)c;
    fn_803E38B4(self, &local);
    fn_803E3838(self, a, (long)b);
    return self;
}

// 0x803E3838: inserts n 0x10-byte entries (word 0 = object, words 1-3 = record) into self
// NONMATCHING: 91.6% entry copy order differs
extern "C" void fn_803E3838(void* self, void* a, long n) {
    unsigned long* p = (unsigned long*)a;
    while (n-- > 0) {
        Tri local;
        local.a = p[1];
        local.b = p[2];
        local.c = p[3];
        fn_803E3968(self, (void*)p[0], &local);
        p += 4;
    }
}

// 0x803E3968: stores rec at +0xC of the 12-byte slot self + 12 * obj->v1()->b14
// NONMATCHING: 91.9% slot store addressing differs
extern "C" void fn_803E3968(void* self, void* obj, void* rec) {
    unsigned char n = ((Node*)((Itf*)obj)->v1())->b14;
    Tri* slot = (Tri*)((char*)self + n * 12 + 0xc);
    *slot = *(Tri*)rec;
}

// 0x803E38B4: copies rec into every 12-byte slot from self+0xC whose compare with self is equal, then into self
// NONMATCHING: 86.4% bool result of the pointer-to-member compare and the struct copy (first word in r3) differ; decrement placed before the test
extern "C" void fn_803E38B4(void* self, void* rec) {
    Tri* r = (Tri*)rec;
    Tri* e = (Tri*)((char*)self + 0xc);
    long k = fn_80402010(self);
    while ((unsigned char)k != 0) {
        k--;
        long eq = (__ptmf_cmpr(e, self) == 0);
        if (eq) {
            *e = *r;
        }
        e++;
    }
    *(Tri*)self = *r;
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
