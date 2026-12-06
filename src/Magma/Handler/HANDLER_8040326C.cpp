// Magma handler packet D0742 (0x8040326C-0x804040BC): speed mode (default "magma" profile, no include).
// Small class (vptr lbl_8049E5A8, ref-counted member at 0x14), the table initialiser of 0x8054EF30,
// the vector<8-byte> assign and the class copy-assign. Plain C-style logic over raw offsets.

extern signed char lbl_8054EF30;                   // table initialised flag (lbz/extsb/stb, @sda21)
extern char lbl_80549988[0x7e8];                   // lookup table (words), built by fn_8040326C
extern int lbl_80449050[];                        // static init data: 0x23 entries of {idx, sub, value}
extern char lbl_8049E5A8[];                        // vtable of the small class (slot 0 = deleting dtor)
extern float lbl_80551300;                         // 0.0f
extern void* lbl_8054ED70;                         // heap handle for the ref-counted member
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook (called through a pointer)
extern char lbl_8054A1C0[0x1e8];                   // static object returned by fn_804040B0

struct Pair8_ { int a, b; };

extern "C" {
void fn_803E590C(void* heap, void* p);             // release of the member object
void fn_803E58C8(void* heap, void* p);             // add reference of the member object
void fn_8040350C(void* self, void* p);             // member pointer assign (at 0x14)
void fn_80405980(void* self, short del);           // base class deleting destructor
void fn_80405A98(void* self, void* other);         // base class copy-assign
void fn_803CBA48(void* vec, void* first, void* last, void* tmp);   // vector<4-byte> assign
void fn_803A0DE0(void* p, short del);              // vector<4-byte> destructor
void fn_803AA6B8(void* p, short del);              // vector<8-byte> destructor
void fn_80403954(void* vec, void* first, void* last, long* tmp);   // vector<8-byte> assign (this file)
void* fn_80402AEC(long n);                         // vector grow: returns the new block
void fn_80404134(void* vec, long n, void* block);  // vector finish-grow (vec, n, block)
long fn_803A98B8(void* item, long arg);            // predicate on a pointer item
void fn_802A5A10(void* p);                         // runtime delete
}

// ---- 0x8040326C: lookup-table initialiser (flag at 0x8054EF30) ----------------------------------------------
// NONMATCHING: 62% the same stores and logic; the loops are not turned into bdnz/ctr loops and the registers differ
extern "C" long fn_8040326C(long arg0, long arg1) {
    if (!lbl_8054EF30) {
        int* t = (int*)lbl_80549988;
        t[0] = 0;
        t[1] = -1;
        int* p = t + 2;
        int* end = (int*)(lbl_80549988 + 0x3a0);
        if (p < end) {
            int* seg = (int*)(lbl_80549988 + 0x360);
            unsigned long ctr = ((unsigned long)((char*)seg + 0x3f) - (unsigned long)p) >> 6;
            if (p < seg) {
                do {
                    p[0] = 0;  p[1] = -1;  p[2] = 0;  p[3] = -1;
                    p[4] = 0;  p[5] = -1;  p[6] = 0;  p[7] = -1;
                    p[8] = 0;  p[9] = -1;  p[10] = 0; p[11] = -1;
                    p[12] = 0; p[13] = -1; p[14] = 0; p[15] = -1;
                    p += 16;
                } while (--ctr != 0);
            }
            ctr = ((unsigned long)((char*)end + 7) - (unsigned long)p) >> 3;
            if (p < end) {
                do {
                    p[0] = 0;
                    p[1] = -1;
                    p += 2;
                } while (--ctr != 0);
            }
        }
        int* q = (int*)(lbl_80549988 + 0x39c);
        unsigned long n = 0x88;
        do {
            q[1] = 0;
            q += 2;
            q[0] = 0;
        } while (--n != 0);
        t[0x7e0 / 4] = 0;
        int* src = lbl_80449050;
        unsigned long m = 0x23;
        do {
            int* e = t + src[0] * 2;
            if (src[1] == -1) {
                e[0] = src[2];
            } else {
                if (e[1] == -1) {
                    e[1] = t[0x7e0 / 4];
                    t[0x7e0 / 4] = t[0x7e0 / 4] + 0x11;
                }
                t[(e[1] + src[1]) + 0x3a0 / 4] = src[2];
            }
            src += 3;
        } while (--m != 0);
        lbl_8054EF30 = 1;
    }
    int* t = (int*)lbl_80549988;
    int* e = t + arg0 * 2;
    if (arg1 == -1) return e[0];
    return t[(e[1] + arg1) + 0x3a0 / 4];
}

// ---- 0x80403468: constructor of the small class ---------------------------------------------------------------
extern "C" void fn_80403468(void* self) {
    char* p = (char*)self;
    *(void**)p = lbl_8049E5A8;
    float v = lbl_80551300;
    *(float*)(p + 0x4) = v;
    *(float*)(p + 0x8) = v;
    *(float*)(p + 0xc) = v;
    *(float*)(p + 0x10) = v;
    *(void**)(p + 0x14) = 0;
}

// ---- 0x80403494: deleting destructor of the small class -------------------------------------------------------
extern "C" void* fn_80403494(void* self, short del) {
    if (self) {
        *(void**)self = lbl_8049E5A8;
        fn_8040350C(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// ---- 0x8040350C: assign the reference-counted member at 0x14 --------------------------------------------------
extern "C" void fn_8040350C(void* self, void* p) {
    void** slot = (void**)((char*)self + 0x14);
    void* old = *slot;
    if (p != old) {
        if (old) fn_803E590C(lbl_8054ED70, old);
        *slot = p;
        if (p) fn_803E58C8(lbl_8054ED70, p);
    }
}

// ---- 0x80403578: member at 0x14 ---------------------------------------------------------------------------------
extern "C" void* fn_80403578(void* self) {
    return *(void**)((char*)self + 0x14);
}

// ---- 0x80403580: component-wise min/max of 8 shorts into 4 shorts ---------------------------------------------
// out[0] = min(in[0],in[2],in[4],in[6]), out[1] = max(same), out[2] = min(in[1],in[3],in[5],in[7]), out[3] = max(same)
// (macro-style nested min/max: the ternaries are expanded per use, which gives the 564-byte original)
#define MN16_(a, b) ((a) < (b) ? (a) : (b))
#define MX16_(a, b) ((a) > (b) ? (a) : (b))
extern "C" void fn_80403580(short* in, short* out) {
    out[0] = MN16_(in[0], MN16_(in[2], MN16_(in[4], in[6])));
    out[2] = MN16_(in[1], MN16_(in[3], MN16_(in[5], in[7])));
    out[1] = MX16_(in[0], MX16_(in[2], MX16_(in[4], in[6])));
    out[3] = MX16_(in[1], MX16_(in[3], MX16_(in[5], in[7])));
}

// ---- 0x804037B4: deleting destructor of the large class (sub-objects at 0x10 and 0x200) ----------------------
extern "C" void* fn_804037B4(void* self, short del) {
    if (self) {
        char* p = (char*)self;
        // the original repeats the address test 4 and 5 times (inlined member-null checks; same branch target)
        if (p + 0x200 && p + 0x200 && p + 0x200 && p + 0x200) fn_803AA6B8(p + 0x200, 0);
        if (p + 0x10 && p + 0x10 && p + 0x10 && p + 0x10 && p + 0x10) fn_803A0DE0(p + 0x10, 0);
        fn_80405980(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// ---- 0x80403868: copy-assign of the large class ----------------------------------------------------------------
// NONMATCHING: 89.6% the copy loop is not a bdnz loop (the original counts with ctr) and the registers differ; logic as in the asm
extern "C" void fn_80403868(void* self, void* other) {
    char* d = (char*)self;
    char* s = (char*)other;
    fn_80405A98(self, other);
    unsigned long tmp2, tmp1;
    if (d + 0x10 != s + 0x10) {
        int* begin = *(int**)(s + 0x10);
        int count = *(int*)(s + 0x14);
        int* end = begin + count;
        *(unsigned char*)&tmp1 = 0;
        fn_803CBA48(d + 0x10, begin, end, &tmp1);
    }
    *(int*)(d + 0x20) = *(int*)(s + 0x20);
    *(int*)(d + 0x24) = *(int*)(s + 0x24);
    *(int*)(d + 0x28) = *(int*)(s + 0x28);
    int* dp = (int*)(d + 0x28);
    int* sp = (int*)(s + 0x28);
    unsigned long n = 0x3a;
    do {
        int a = sp[1];
        int b = (sp += 2)[0];
        dp[1] = a;
        (dp += 2)[0] = b;
    } while (--n != 0);
    d[0x1fc] = s[0x1fc];
    d[0x1fd] = s[0x1fd];
    d[0x1fe] = s[0x1fe];
    if (d + 0x200 != s + 0x200) {
        Pair8_* begin = *(Pair8_**)(s + 0x200);
        int count = *(int*)(s + 0x204);
        Pair8_* end = begin + count;
        *(unsigned char*)&tmp2 = 0;
        fn_80403954(d + 0x200, begin, end, (long*)&tmp2);
    }
}

// ---- 0x80403954: vector<8-byte> assign (first, last); vec = {begin 0x0, size 0x4, capacity 0x8} --------------
// NONMATCHING: 35% logic as the MSL assign (grow path, assign of the common part, copy-construct of the rest);
// the original's unrolled 64-byte copy blocks and tail loops are not reproduced yet; tmp is not used by the original
struct Vec8_ { Pair8_* begin; long size; unsigned long cap; };
extern "C" void fn_80403954(void* vec, void* first_, void* last_, long* tmp) {
    Vec8_* v = (Vec8_*)vec;
    Pair8_* first = (Pair8_*)first_;
    Pair8_* last = (Pair8_*)last_;
    long n = ((char*)last - (char*)first) / 8;
    *tmp = n;
    if ((unsigned long)n > v->cap) {
        fn_80404134(v, n, fn_80402AEC(n - (long)v->cap));
        Pair8_* dst = v->begin + v->size;
        for (Pair8_* s = first; s != last; ++s, ++dst) {
            if (dst) *dst = *s;
            v->size++;
        }
        return;
    }
    long m = (v->size < n) ? v->size : n;
    Pair8_* mid = first + m;
    Pair8_* dst = v->begin;
    for (Pair8_* s = first; s != mid; ++s, ++dst) *dst = *s;
    if (v->size > n) {
        v->size = n;
        return;
    }
    if (v->size < n) {
        dst = v->begin + v->size;
        for (Pair8_* s = mid; s != last; ++s, ++dst) {
            if (dst) *dst = *s;
            v->size++;
        }
    }
}

// ---- 0x80403BE4: sum of item->v11(a,b,c) over the items that pass fn_803A98B8 -------------------------------
// NONMATCHING: 92.9% prologue (the original saves r25-r31 with _savegpr_25, this build with stmw)
struct VI_ {
    virtual void v0(long del);
    virtual void v1(); virtual void v2(); virtual void v3();
    virtual long v4(void* best);
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual long v11(long a, long b, long c);
    virtual void v12(void* out, long arg);
    virtual long v13(long arg);
    virtual long v14(long arg);
    long rc;                                       // reference count at 0x4
};
struct Cont_ {
    char pad[0x10];
    VI_** items;                                   // 0x10
    unsigned long count;                           // 0x14
};

extern "C" long fn_80403BE4(Cont_* self, long a, long b, long c) {
    VI_** it;
    long sum = 0;
    for (it = self->items; it != self->items + self->count; ++it) {
        VI_* item = *it;
        bool ok = fn_803A98B8(item, a) & 1;
        if (ok) sum += item->v11(a, b, c);
    }
    return sum;
}

// ---- 0x80403C98: find the first matching item and store it (ref-counted) into *out ----------------------------
static void VI_AddRef(VI_* p) { if (p) p->rc++; }
static void VI_Release(VI_* p) { if (p) { if (p->rc > 1) p->rc--; else p->v0(1); } }

// NONMATCHING: 53.5% logic of the intrusive ref-count path; the original schedules the Add/Release ops differently
extern "C" void fn_80403C98(VI_** out, Cont_* c, long arg) {
    VI_* best = 0;
    for (VI_** it = c->items; it != c->items + c->count; ++it) {
        VI_* item = *it;
        if ((fn_803A98B8(item, arg) & 1) != 0) {
            VI_* got = 0;
            item->v12(&got, arg);
            if (best == 0) {
                if (got) { best = got; VI_AddRef(got); }
            } else {
                if (!(got && got->v4(best))) {
                    *out = 0;
                    VI_Release(got);
                    VI_Release(best);
                    return;
                }
            }
            VI_Release(got);
        }
    }
    *out = best;
    VI_AddRef(best);
    VI_Release(best);
}

// ---- 0x80403F14: sum of item->v14(a) where item->v13(a) == 1 ------------------------------------------------
extern "C" long fn_80403F14(Cont_* self, long a) {
    VI_** it;
    long sum = 0;
    for (it = self->items; it != self->items + self->count; ++it) {
        if ((*it)->v13(a) == 1) sum += (*it)->v14(a);
    }
    return sum;
}

// ---- 0x80403FC0: common value of item->v13(a) over all items (3 when they differ) -------------------------------
// NONMATCHING: 94.7% register allocation (the original reloads self->items for the end pointer)
extern "C" long fn_80403FC0(Cont_* self, long a) {
    VI_** it;
    long best = 0;
    for (it = self->items; it != self->items + self->count; ++it) {
        long r = (*it)->v13(a);
        if (it == self->items) {
            best = r;
        } else if (r != best) {
            return 3;
        }
    }
    return best;
}

// ---- 0x8040406C: deleting-style release of a pointer with a positive count -----------------------------------
extern "C" void* fn_8040406C(void* self, short n) {
    if (self && n > 0) fn_802A5A10(self);
    return self;
}

// ---- 0x804040B0: address of the static object ----------------------------------------------------------------
extern "C" void* fn_804040B0() {
    return lbl_8054A1C0;
}
