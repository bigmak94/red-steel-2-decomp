// Magma widget TU (pilot-style, packet D0673, speed mode = default "magma" profile, no include).
// Widget object: vptr at +0, sub-object at +0xc, four floats (rect) at +0x10..+0x1c.
// Refcounted helper objects: vptr chain, refcount at +4.

struct VT {                                       // generic view of a virtual object: slot N at 8 + 4*N
    virtual void s0(long a);                      // 0x08
    virtual void s1(char* a);                     // 0x0c
    virtual void s2(void* a, const char* b);      // 0x10
    virtual void* s3();                           // 0x14
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10();
    virtual void* s11(long a);                    // 0x34
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual long s16();                           // 0x48
    virtual long s17();                           // 0x4c
    virtual long s18();                           // 0x50
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42(void* a);                    // 0xb0
};

struct ShortPair { short a; short b; };
struct RcObj { void* vptr; long refs; short a; short b; };

extern char lbl_8049AF58[], lbl_805433A8[], lbl_80497488[], lbl_8049C9E0[], lbl_80499054[], lbl_8049AF24[];
extern char lbl_805403B0[], lbl_80543680[], lbl_80543468[];
extern short lbl_8054EE74[2];
extern void* lbl_8054ED70;
extern void (*lbl_8054DA1C)(void*);               // Magma delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long); // Magma new hook

extern "C" {
void fn_803D05EC(void*);
void fn_80403468(void*);
void fn_80403494(void*, long);
void fn_803D0608(void*, long);
void* fn_803EA0CC(void*);
void* fn_803E568C(void*, void*, void*);
void* fn_80403578(void*);
void* fn_8040350C(void*, void*);
void fn_803D06B4(void*, void*);
long fn_80400FC8(void*, void*);
void fn_80400E64(void*, void*);
void* fn_80400B98(void*);
void fn_802A5A10(void*);
void* fn_803CE87C(void*);
void* fn_803CE884(void*, void*);
void* fn_803CE74C(void*);
void fn_803CE754(void*, const void*);
void* fn_803CE568(void*, const char*, void*);
}

// 0x803CE3DC: constructor (base ctor, vptr, sub-object ctor), returns this
extern "C" void* fn_803CE3DC(void* self) {
    fn_803D05EC(self);
    *(void**)self = (void*)lbl_8049AF58;
    fn_80403468((char*)self + 0xc);
    return self;
}

// 0x803CE420: scalar deleting destructor (member dtor, base dtor, pool or delete hook)
extern "C" void* fn_803CE420(void* self, short del) {
    if (self) {
        fn_80403494((char*)self + 0xc, -1);
        fn_803D0608(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_805433A8, self)) fn_80400E64(lbl_805433A8, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// 0x803CE4C4: copy (base copy, sub-object, rect)
extern "C" void fn_803CE4C4(void* self, void* src) {
    fn_803D06B4(self, src);
    fn_803CE884(self, fn_803CE87C(src));
    fn_803CE754(self, fn_803CE74C(src));
}

// 0x803CE524 / 0x803CE544: virtual forwarders (slot 0xb0 of the second argument)
extern "C" void fn_803CE524(void* a, VT* b) { return b->s42(a); }
// 0x803CE540: empty virtual
extern "C" void fn_803CE540() {}
// 0x803CE544: same forwarder as 0x803CE524
extern "C" void fn_803CE544(void* a, VT* b) { return b->s42(a); }
// 0x803CE560: empty virtual
extern "C" void fn_803CE560() {}
// 0x803CE564: tail call of 0x803CE568
extern "C" void* fn_803CE564(void* self, const char* name, void* p5) { return fn_803CE568(self, name, p5); }

// 0x803CE568: virtual dispatch on the object returned by fn_803EA0CC; name string or sub-object string
extern "C" void* fn_803CE568(void* self, const char* name, void* p5) {
    VT* r31 = (VT*)((VT*)fn_803EA0CC(self))->s11(2);
    if (name == 0 || name[0] == 0) {
        void* s = ((VT*)self)->s3();
        char* str;
        if (((*(unsigned long*)s) >> 31) == 0) str = (char*)s + 1;
        else str = *(char**)((char*)s + 8);
        r31->s1(str);
    } else {
        r31->s2(self, name);
    }
    void* r30 = fn_803E568C(lbl_8054ED70, r31, p5);
    if (r31) r31->s0(1);
    return r30;
}

// 0x803CE680: virtual slot 0x48 of the sub-object, or 0
extern "C" long fn_803CE680(void* self) {
    long r;
    if (fn_803CE87C(self) == 0) r = 0;
    else r = ((VT*)fn_803CE87C(self))->s16();
    return r;
}

// 0x803CE6D4: virtual slot 0x4c of the sub-object, or 0
extern "C" long fn_803CE6D4(void* self) {
    long r;
    if (fn_803CE87C(self) == 0) r = 0;
    else r = ((VT*)fn_803CE87C(self))->s17();
    return r;
}

// 0x803CE728: read the four rect floats
extern "C" void fn_803CE728(void* self, float* a, float* b, float* c, float* d) {
    float* v = (float*)((char*)self + 0x10);
    *a = v[0]; *b = v[1]; *c = v[2]; *d = v[3];
}

// 0x803CE74C: address of the rect
extern "C" void* fn_803CE74C(void* self) { return (char*)self + 0x10; }

// 0x803CE754: store the rect
extern "C" void fn_803CE754(void* self, const void* src) {
    float* d = (float*)((char*)self + 0x10);
    const float* s = (const float*)src;
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
}

// 0x803CE778: scaled pair of shorts (virtual 0x48 and 0x4c of the sub-object, times the two scale floats)
extern "C" ShortPair fn_803CE778(void* self) {
    long r31;
    long s1;
    if (fn_803CE87C(self) == 0) r31 = 0;
    else r31 = ((VT*)fn_803CE87C(self))->s16();
    if (fn_803CE87C(self) == 0) s1 = 0;
    else s1 = ((VT*)fn_803CE87C(self))->s17();
    ShortPair p;
    int i1 = (int)((float)(short)s1 * ((float*)self)[7]);
    int i2 = (int)((float)(short)r31 * ((float*)self)[6]);
    p.a = (short)i2;
    p.b = (short)i1;
    return p;
}

// 0x803CE87C: the sub-object's pointer (member at +0xc, through fn_80403578)
extern "C" void* fn_803CE87C(void* self) { return fn_80403578((char*)self + 0xc); }

// 0x803CE884: store into the sub-object
extern "C" void* fn_803CE884(void* self, void* p) { return fn_8040350C((char*)self + 0xc, p); }

// 0x803CE88C: empty virtual
extern "C" void fn_803CE88C() {}

// 0x803CE890: scalar deleting destructor for a plain object (no base work)
extern "C" void* fn_803CE890(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x803CE8D4 / 0x803CE8E0: address of the static descriptor
extern "C" void* fn_803CE8D4() { return lbl_80543468; }
extern "C" void* fn_803CE8E0() { return lbl_80543468; }

struct WSrc { char pad[0xc]; char sub; char pad2[0x18 - 0xd]; float f18; float f1c; };

// 0x803CE8EC: create or refresh a refcounted object for the widget src (pool or new hook)
// NONMATCHING: 74% register allocation: the original keeps src in r28 and recomputes &src->sub (addi) at each call; the goto is the branch layout of the original
extern "C" void fn_803CE8EC(RcObj** out, void* src) {
    RcObj* o;
    if (fn_80403578(&((WSrc*)src)->sub) != 0) {
        if (((VT*)fn_80403578(&((WSrc*)src)->sub))->s18() != 0) goto second;
    }
    if (((unsigned char*)lbl_805403B0)[8]) o = (RcObj*)fn_80400B98(lbl_805403B0);
    else o = (RcObj*)(*lbl_8054DA18)(12, 0);
    if (o) {
        o->vptr = lbl_80497488;
        o->refs = 0;
        o->vptr = lbl_8049C9E0;
        o->vptr = lbl_80499054;
        o->a = lbl_8054EE74[0];
        o->b = lbl_8054EE74[1];
    }
    *out = o;
    if (o) o->refs = o->refs + 1;
    return;
second:
    if (((unsigned char*)lbl_805403B0)[8]) o = (RcObj*)fn_80400B98(lbl_805403B0);
    else o = (RcObj*)(*lbl_8054DA18)(12, 0);
    if (o) {
        short sa, sb;
        long t1, t2;
        if (fn_80403578(&((WSrc*)src)->sub) == 0) t1 = 0;
        else t1 = ((VT*)fn_80403578(&((WSrc*)src)->sub))->s17();
        if (fn_80403578(&((WSrc*)src)->sub) == 0) t2 = 0;
        else t2 = ((VT*)fn_80403578(&((WSrc*)src)->sub))->s16();
        sb = (short)(int)((float)(short)t1 * ((WSrc*)src)->f1c);
        sa = (short)(int)((float)(short)t2 * ((WSrc*)src)->f18);
        o->vptr = lbl_80497488;
        o->refs = 0;
        o->vptr = lbl_8049C9E0;
        o->vptr = lbl_80499054;
        o->a = sa;
        o->b = sb;
    }
    *out = o;
    if (o) o->refs = o->refs + 1;
}

// 0x803CEB50: create a refcounted object holding the four floats of src (pool or new hook)
extern "C" void fn_803CEB50(RcObj** out, void* src) {
    RcObj* o;
    if (((unsigned char*)lbl_80543680)[8]) o = (RcObj*)fn_80400B98(lbl_80543680);
    else o = (RcObj*)(*lbl_8054DA18)(0x18, 0);
    if (o) {
        o->vptr = lbl_80497488;
        o->refs = 0;
        o->vptr = lbl_8049C9E0;
        o->vptr = lbl_8049AF24;
        float* d = (float*)((char*)o + 8);
        const float* s = (const float*)((char*)src + 0x10);
        d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
    }
    *out = o;
    if (o) o->refs = o->refs + 1;
}
