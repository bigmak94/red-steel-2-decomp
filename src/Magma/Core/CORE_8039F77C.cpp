// Magma core, packet D0592 (0x8039F77C-0x8039FB8C). Speed mode = default "magma" profile (no include): the
// size-mode functions of this mixed TU are switched with #pragma (see the NONMATCHING notes).
// Class kit constructors (base ctor, vtable store), deleting destructors (base dtor, then delete when del > 0),
// two tail-call dispatchers through virtual slots 0xE4 / 0xE8, the "CommandName / IntValue / FloatValue / bStop"
// record builder that sends record 0x19FFFF through the ViD callback, empty virtual stubs, a 12-byte value
// copy-or-forward (0x8039FB20) and the class id getter 0x8039F974.

extern char lbl_80497CF8[];                 // vtable of the class of fn_8039F77C
extern char lbl_80497DB0[];                 // vtable of the base class of fn_8039F97C
extern char lbl_80497E64[];                 // vtable of the class of fn_8039FAAC
extern void (*lbl_8054DA1C)(void*);         // Magma delete hook (called through a pointer)
extern char lbl_804489E0[];                 // "CommandName" / "IntValue" / "FloatValue" (+0, +0xC, +0x18)
extern char lbl_80550F18[8];                 // "bStop" (small data)
extern unsigned long lbl_80551370;          // class id
extern void* lbl_8054DD84;                  // universe / ViD callback object
extern float lbl_8054F060;                  // 0.0f

struct Rec12 { unsigned long w0, w1, w2; }; // 12-byte value: w0 bit 31 = "pointer" flag
struct CbRec {                              // 0x8C-byte callback record
    long res; long type; long a; long b; long c; long pad14; float f; char rest[0x8c - 0x1c];
};
struct Vt { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();  virtual void* v55(void* a); virtual void* v56(void* a); };

extern "C" {
void fn_8040593C(void* self);
void fn_804071E8(void* self);
void fn_80405A98(void* self);
void fn_80405980(void* self, long del);
void fn_80393470(void* out, const char* name);
void fn_803933D8(void* p);
void fn_8038F8CC(void* s, long del);
void fn_804044E4(long* out, void* obj);
void fn_80405A9C(void* self, void* name, long* out);
void fn_80405B9C(void* self, void* name, float* out);
void fn_80405C9C(void* self, void* name, void* obj);
void fn_80406088(void* self, void* name, unsigned char* out);
void CallCallback__3ViDFUlPv(void* self, unsigned long id, void* data);
void fn_8039FC20(void* a, long zero, unsigned long v);
void* memset(void* p, long c, unsigned long n);
void* fn_8039F97C(void* self);
void* fn_8039F9C0(void* self, short del);
}

// NONMATCHING: 85.3% the vtable address is built in r4 in the original (r3 here; the return value is only reloaded from r31)
// 0x8039F77C: constructor (base ctor, vtable)
extern "C" void* fn_8039F77C(void* self) {
    fn_8039F97C(self);
    char* vt = lbl_80497CF8;
    *(char**)self = vt;
    return self;
}

// Size-mode functions of this mixed TU (stmw / _savegpr_29 prologues, compare hoisted): core flags for the next two.
#pragma optimize_for_size on
#pragma scheduling on
#pragma peephole on

// 0x8039F7B8: deleting destructor (base destructor, then delete when del > 0)
extern "C" void* fn_8039F7B8(void* self, long del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// NONMATCHING: 91.4% the string-table address (lis/addi) is hoisted above memset in the original; here it is sunk
// 0x8039F818: builds the record {res, type 8, long, int, bool, float} from four named properties of 'self',
// sends it through the ViD callback 0x19FFFF and returns 0
extern "C" long fn_8039F818(void* self) {
    long iv = 0;
    const char* names = lbl_804489E0;
    float fv = lbl_8054F060;
    CbRec rec;
    long s0c;
    char s48[12], s3c[12], s30[12], s24[12], s18[12];
    unsigned char bStop;
    memset(&rec, 0, 0x8c);
    fn_803933D8(s48);
    bStop = 0;
    fn_80393470(s3c, names);
    fn_80405C9C(self, s3c, s48);
    fn_8038F8CC(s3c, 0);
    fn_80393470(s30, names + 0xc);
    fn_80405A9C(self, s30, &iv);
    fn_8038F8CC(s30, 0);
    fn_80393470(s24, names + 0x18);
    fn_80405B9C(self, s24, &fv);
    fn_8038F8CC(s24, 0);
    fn_80393470(s18, lbl_80550F18);
    fn_80406088(self, s18, &bStop);
    fn_8038F8CC(s18, 0);
    rec.type = 8;
    fn_804044E4(&s0c, s48);
    rec.a = s0c;
    rec.b = iv;
    rec.c = bStop;
    rec.f = fv;
    fn_8038F8CC(s48, 0);
    CallCallback__3ViDFUlPv(lbl_8054DD84, 0x19FFFF, &rec);
    return 0;
}

#pragma optimize_for_size off
#pragma scheduling off
#pragma peephole off

// 0x8039F974: class id getter
extern "C" unsigned long fn_8039F974() { return lbl_80551370; }

// 0x8039F97C: base constructor (vtable, flag byte at +0x10 = 1)
extern "C" void* fn_8039F97C(void* self) {
    fn_8040593C(self);
    *(void**)self = lbl_80497DB0;
    *((unsigned char*)self + 0x10) = 1;
    return self;
}

// 0x8039F9C0: base deleting destructor (root base destructor, then delete when del > 0)
extern "C" void* fn_8039F9C0(void* self, short del) {
    if (self) {
        fn_80405980(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x8039FA2C: forwards the first argument through virtual slot 0xE4 of the second (tail call)
extern "C" void* fn_8039FA2C(void* a, void* b) { return ((Vt*)b)->v55(a); }

// 0x8039FA48: empty virtual stub
extern "C" void fn_8039FA48() {}

// 0x8039FA4C: forwards the first argument through virtual slot 0xE8 of the second (tail call)
extern "C" void* fn_8039FA4C(void* a, void* b) { return ((Vt*)b)->v56(a); }

// 0x8039FA68: empty virtual stub
extern "C" void fn_8039FA68() {}

// 0x8039FA6C: base constructor call, then copies the flag byte at +0x10 from src
extern "C" void fn_8039FA6C(void* self, void* src) {
    fn_80405A98(self);
    *((unsigned char*)self + 0x10) = *((unsigned char*)src + 0x10);
}

// 0x8039FAAC: deleting destructor (vtable, base destructor, then delete when del > 0)
extern "C" void* fn_8039FAAC(void* self, short del) {
    if (self) {
        *(void**)self = lbl_80497E64;
        fn_804071E8(self);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// NONMATCHING: 91.2% the original keeps b in r6 for a dead copy and holds the flag bool in r7 with b0 in r5 (register allocation; same size 104)
// 0x8039FB20: copies the 12-byte value b into a when neither has the flag bit; otherwise tail-calls fn_8039FC20
extern "C" void fn_8039FB20(Rec12* a, Rec12* b) {
    unsigned long fl = a->w0 >> 31;
    bool fa = fl != 0;
    if (!fa) {
        unsigned long b0 = b->w0;
        if (!((b0 >> 31) != 0)) {
            unsigned long b1 = b->w1;
            a->w0 = b0;
            a->w1 = b1;
            a->w2 = b->w2;
            return;
        }
    }
    unsigned long v = fa ? a->w1 : (((unsigned char*)a)[0] & 0x7f);
    fn_8039FC20(a, 0, v);
}

// 0x8039FB88: empty virtual stub
extern "C" void fn_8039FB88() {}
