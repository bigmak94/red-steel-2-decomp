// Magma widget packet D0652 (0x803BF174-0x803C0DEC), speed mode (default "magma" profile, no include).
// Widget field access: W_* macros read a field at a byte offset of the widget object (real offsets).
#define W_L(p, o)  (*(long*)((char*)(p) + (o)))
#define W_S(p, o)  (*(short*)((char*)(p) + (o)))
#define W_UC(p, o) (*(unsigned char*)((char*)(p) + (o)))
#define W_F(p, o)  (*(float*)((char*)(p) + (o)))
#define W_P(p, o)  (*(void**)((char*)(p) + (o)))

// Virtual view: slot k is the word at byte offset 8 + 4k (two CodeWarrior vtable header words).
struct VObj {
    virtual void s0();
    virtual void* s1(void*);                 // 0x0C
    virtual void s2();
    virtual void s3(long);                   // 0x14
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual long s8();                       // 0x28
};

// Virtual view of the sub-object at +8 (slots 0x50 and 0x5C take a short pair pointer).
struct VPt {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(short*);              // 0x50
    virtual void v19(); virtual void v20();
    virtual void v21(short*);              // 0x5C
};


struct RefObj { void* vptr; long count; long value; };
extern "C" void* fn_80400B98(void* pool);
extern char lbl_8053F310[], lbl_8053F2F4[], lbl_8053F444[], lbl_8053F428[];
extern char lbl_804971F8[], lbl_804971C4[], lbl_80497434[], lbl_80497400[];
extern char lbl_80497488[], lbl_8049C9E0[];
extern void* (*lbl_8054DA18)(unsigned long, unsigned long);
struct Result44 { char pad[0x44]; long f44; long f48; unsigned char f4C; };

extern "C" {
float fn_803BEDB8(void*, void*);
void fn_803BCE34(void*, float);
void fn_803BF1BC(void*);
long fn_803C1BCC(void*, long);
void fn_802A5A10(void*);
void fn_803CBCB8(void*, long, long, long);
long fn_803C0934(void*, long);
void fn_803C0228(void*, long);
void fn_803C0450(void*, long);
void fn_803C0678(void*, long);
void fn_803C07A4(void*, long);
}
extern void* lbl_80551100;
extern char lbl_80541820[];
extern VObj* lbl_8054ECC8;
extern float lbl_805510A0;

// 0x803BF174: copy the two shorts at +0x24/+0x26 to out[0..1]
extern "C" void fn_803BF174(void* self, short* out) {
    out[0] = W_S(self, 0x24);
    out[1] = W_S(self, 0x26);
}

// 0x803BF188: sets the slider value from the pointer position pt
extern "C" void fn_803BF188(void* self, void* pt) {
    fn_803BCE34(self, fn_803BEDB8(self, pt));
}

// Layout helpers: rectangles are {x0, x1, y0, y1}.
#define RC_W(r)      ((short)((r)[1] - (r)[0]))
#define RC_H(r)      ((short)((r)[3] - (r)[2]))
#define RC_MAX(a, b) ((a) > (b) ? (a) : (b))

static inline __attribute__((always_inline)) long rc_equal(void* self, long off, short* r) {
    long eq = 0;
    if (W_S(self, off) == r[0] && W_S(self, off + 2) == r[1] && W_S(self, off + 4) == r[2] && W_S(self, off + 6) == r[3]) eq = 1;
    return eq;
}
#define RC_UPDATE(off, r) \
    if (!rc_equal(self, off, r)) { \
        W_S(self, off) = r[0]; W_S(self, off + 2) = r[1]; W_S(self, off + 4) = r[2]; W_S(self, off + 6) = r[3]; \
    }

// NONMATCHING: 96.0% register allocation and one conversion stack slot differ; logic verified
// 0x803BF1BC: slider layout. A (+0x5C) and B (+0xB0) are placed at the two ends of the chain A, C, B; C (+0x78)
// follows B; D (+0x94, the thumb) is placed inside B according to the value (+0xD8 in [+0xD0, +0xD4]).
extern "C" void fn_803C9A00(long obj, short* bounds, long c);
extern "C" void fn_803C1CC0(short*, short*);
extern "C" void fn_803BF1BC(void* self) {
    short A[4], B[4], C[4], D[4], P[2];
    A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 0;
    B[0] = 0; B[1] = 0; B[2] = 0; B[3] = 0;
    C[0] = 0; C[1] = 0; C[2] = 0; C[3] = 0;
    D[0] = 0; D[1] = 0; D[2] = 0; D[3] = 0;
    { long oA = (long)W_P(self, 0x5C); if (oA != 0) fn_803C9A00(oA, A, 0); else { A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 0; } }
    { long oB = (long)W_P(self, 0xB0); if (oB != 0) fn_803C9A00(oB, B, 0); else { B[0] = 0; B[1] = 0; B[2] = 0; B[3] = 0; } }
    { long oC = (long)W_P(self, 0x78); if (oC != 0) fn_803C9A00(oC, C, 0); else { C[0] = 0; C[1] = 0; C[2] = 0; C[3] = 0; } }
    { long oD = (long)W_P(self, 0x94); if (oD != 0) fn_803C9A00(oD, D, 0); else { D[0] = 0; D[1] = 0; D[2] = 0; D[3] = 0; } }
    void* o = W_P(self, 0x8);
    long span = W_L(self, 0xD4) - W_L(self, 0xD0);
    P[0] = 0;
    P[1] = 0;
    if (W_L(self, 0x10C) == 0) {
        long m = RC_MAX(RC_H(A), RC_MAX(RC_H(C), RC_MAX(RC_H(D), RC_H(B))));
        P[0] = W_S(o, 0x24);
        P[1] = (short)(W_S(o, 0x26) + (m - RC_H(A)) / 2);
        fn_803C1CC0(A, P);
        P[0] = A[1];
        P[1] = (short)(W_S(o, 0x26) + (m - RC_H(B)) / 2);
        fn_803C1CC0(B, P);
        P[0] = B[1];
        P[1] = (short)(W_S(o, 0x26) + (m - RC_H(C)) / 2);
        fn_803C1CC0(C, P);
        long gap = W_L(self, 0x20);
        long range = (long)(RC_W(B) - RC_W(D)) - gap * 2;
        long off = 0;
        float v = W_F(self, 0xD8);
        if ((W_UC(self, 0x1C) >> 7) & 1) v = (float)(long)(0.5f + W_F(self, 0xD8));
        if (v < 0.0f) v = 0.0f;
        if (span > 0) off = (long)((float)range * (v - (float)W_L(self, 0xD0)) / (float)span);
        if (W_L(self, 0x18) == 1) off = range - off;
        P[0] = (short)(B[0] + (gap + off));
        P[1] = (short)(W_S(o, 0x26) + (m - RC_H(D)) / 2);
        fn_803C1CC0(D, P);
    }
    else {
        long m = RC_MAX(RC_W(A), RC_MAX(RC_W(C), RC_MAX(RC_W(D), RC_W(B))));
        P[0] = (short)(W_S(o, 0x24) + (m - RC_W(A)) / 2);
        P[1] = W_S(o, 0x26);
        fn_803C1CC0(A, P);
        P[0] = (short)(W_S(o, 0x24) + (m - RC_W(B)) / 2);
        P[1] = A[3];
        fn_803C1CC0(B, P);
        P[0] = (short)(W_S(o, 0x24) + (m - RC_W(C)) / 2);
        P[1] = B[3];
        fn_803C1CC0(C, P);
        long range = (long)(RC_H(B) - RC_H(D)) - W_L(self, 0x20) * 2;
        long off = 0;
        float v = W_F(self, 0xD8);
        if ((W_UC(self, 0x1C) >> 7) & 1) v = (float)(long)(0.5f + W_F(self, 0xD8));
        if (v < 0.0f) v = 0.0f;
        if (span > 0) off = (long)((float)range * (v - (float)W_L(self, 0xD0)) / (float)span);
        if (W_L(self, 0x18) == 0) off = range - off;
        P[0] = (short)(W_S(o, 0x24) + (m - RC_W(D)) / 2);
        P[1] = (short)(B[2] + (W_L(self, 0x20) + off));
        fn_803C1CC0(D, P);
    }
    RC_UPDATE(0x110, A);
    RC_UPDATE(0x128, B);
    RC_UPDATE(0x118, C);
    RC_UPDATE(0x120, D);
}
// NONMATCHING: 90%: rectangle-test branch layout and register choice of the flags differ
// 0x803BFA84: hit test returning the point relative to the rectangle centre (packed x:y word), or (-1,-1)
extern "C" unsigned long fn_803BFA84(void* self, short* pt) {
    if (((W_UC(self, 0x130) >> 6) & 1) != 0) {
        VPt* o = (VPt*)W_P(self, 0x8);
        short p[2];
        short z[2];
        p[0] = pt[0];
        p[1] = pt[1];
        o->v21(p);
        z[0] = 0;
        z[1] = 0;
        o->v18(z);
        short x = (short)(p[0] + z[0]);
        p[0] = x;
        p[1] = (short)(p[1] + z[1]);
        long r5 = 0, r6 = 0, r4 = 0;
        if (x >= W_S(self, 0x110) && x <= W_S(self, 0x112)) r4 = 1;
        if (r4 != 0) {
            if (p[1] >= W_S(self, 0x114)) r6 = 1;
        }
        if (r6 != 0) {
            if (p[1] <= W_S(self, 0x116)) r5 = 1;
        }
        if (r5 != 0) {
            short t[2];
            long s = W_S(self, 0x110) + W_S(self, 0x112);
            long u = W_S(self, 0x114) + W_S(self, 0x116);
            t[0] = (short)(x - (short)(s / 2));
            t[1] = (short)(p[1] - (short)(u / 2));
            return *(unsigned long*)t;
        }
        long r5b = 0;
        if (x >= W_S(self, 0x118) && x <= W_S(self, 0x11A) && p[1] >= W_S(self, 0x11C) && p[1] <= W_S(self, 0x11E)) r5b = 1;
        if (r5b != 0) {
            short q1[2];
            long s = W_S(self, 0x118) + W_S(self, 0x11A);
            long u = W_S(self, 0x11C) + W_S(self, 0x11E);
            q1[0] = (short)(x - (short)(s / 2));
            q1[1] = (short)(p[1] - (short)(u / 2));
            return *(unsigned long*)q1;
        }
        long r5c = 0;
        if (x >= W_S(self, 0x120) && x <= W_S(self, 0x122) && p[1] >= W_S(self, 0x124) && p[1] <= W_S(self, 0x126)) r5c = 1;
        if (r5c != 0) {
            short q2[2];
            long s = W_S(self, 0x120) + W_S(self, 0x122);
            long u = W_S(self, 0x124) + W_S(self, 0x126);
            q2[0] = (short)(x - (short)(s / 2));
            q2[1] = (short)(p[1] - (short)(u / 2));
            return *(unsigned long*)q2;
        }
        long r5d = 0;
        if (x >= W_S(self, 0x128) && x <= W_S(self, 0x12A) && p[1] >= W_S(self, 0x12C) && p[1] <= W_S(self, 0x12E)) r5d = 1;
        if (r5d != 0) {
            short q3[2];
            long s = W_S(self, 0x128) + W_S(self, 0x12A);
            long u = W_S(self, 0x12C) + W_S(self, 0x12E);
            q3[0] = (short)(x - (short)(s / 2));
            q3[1] = (short)(p[1] - (short)(u / 2));
            return *(unsigned long*)q3;
        }
    }
    short q4[2];
    q4[0] = -1;
    q4[1] = -1;
    return *(unsigned long*)q4;
}
// NONMATCHING: 95.3%: first rectangle's flag branch layout and y reload from p[1] differ (logic verified)
// 0x803BFDF0: hit test of a point (two shorts) against the four rectangles at +0x110..+0x12E (returns 1..4, or 0)
extern "C" long fn_803BFDF0(void* self, short* pt) {
    if (((W_UC(self, 0x130) >> 6) & 1) != 0) {
        VPt* o = (VPt*)W_P(self, 0x8);
        short p[2];
        short z[2];
        p[0] = pt[0];
        p[1] = pt[1];
        o->v21(p);
        z[0] = 0;
        z[1] = 0;
        o->v18(z);
        short x = (short)(p[0] + z[0]);
        p[0] = x;
        p[1] = (short)(p[1] + z[1]);
        long r4 = 0, r6 = 0, r3 = 0;
        if (x >= W_S(self, 0x110) && x <= W_S(self, 0x112)) {
            r3 = 1;
            if (r3 != 0) {
                if (p[1] >= W_S(self, 0x114)) r6 = 1;
            }
            if (r6 != 0) {
                if (p[1] <= W_S(self, 0x116)) r4 = 1;
            }
        }
        if (r4 != 0) return 1;
        r4 = 0;
        if (x >= W_S(self, 0x118) && x <= W_S(self, 0x11A) && p[1] >= W_S(self, 0x11C) && p[1] <= W_S(self, 0x11E)) r4 = 1;
        if (r4 != 0) return 2;
        r4 = 0;
        if (x >= W_S(self, 0x120) && x <= W_S(self, 0x122) && p[1] >= W_S(self, 0x124) && p[1] <= W_S(self, 0x126)) r4 = 1;
        if (r4 != 0) return 3;
        r4 = 0;
        if (x >= W_S(self, 0x128) && x <= W_S(self, 0x12A) && p[1] >= W_S(self, 0x12C) && p[1] <= W_S(self, 0x12E)) r4 = 1;
        if (r4 != 0) return 4;
    }
    return 0;
}

// NONMATCHING: 98.5%: last clamp value kept in a different register
// 0x803C0000: copy the rectangle at +0x110..+0x116 to out, clamp it to the bounds at +0x118..+0x12E, move it by -(obj+0x24, obj+0x26)
extern "C" void* fn_803C0000(void* self, short* out) {
    fn_803BF1BC(self);
    short t = W_S(self, 0x110);
    out[0] = t;
    out[1] = W_S(self, 0x112);
    out[2] = W_S(self, 0x114);
    out[3] = W_S(self, 0x116);
    short v = W_S(self, 0x128);
    if (t < v) v = t;
    out[0] = v;
    v = W_S(self, 0x12A);
    if (out[1] > v) v = out[1];
    out[1] = v;
    v = W_S(self, 0x12C);
    if (out[2] < v) v = out[2];
    out[2] = v;
    v = W_S(self, 0x12E);
    if (out[3] > v) v = out[3];
    out[3] = v;
    v = W_S(self, 0x118);
    if (out[0] < v) v = out[0];
    out[0] = v;
    v = W_S(self, 0x11A);
    if (out[1] > v) v = out[1];
    out[1] = v;
    v = W_S(self, 0x11C);
    if (out[2] < v) v = out[2];
    out[2] = v;
    v = W_S(self, 0x11E);
    if (out[3] > v) v = out[3];
    out[3] = v;
    v = W_S(self, 0x120);
    if (out[0] < v) v = out[0];
    out[0] = v;
    v = W_S(self, 0x122);
    if (out[1] > v) v = out[1];
    out[1] = v;
    v = W_S(self, 0x124);
    if (out[2] < v) v = out[2];
    out[2] = v;
    short v5 = W_S(self, 0x126);
    if (out[3] > v5) v5 = out[3];
    out[3] = v5;
    void* o = W_P(self, 0x8);
    short ny = (short)-W_S(o, 0x26);
    short nx = (short)-W_S(o, 0x24);
    out[0] = (short)(out[0] + nx);
    out[1] = (short)(out[1] + nx);
    out[2] = (short)(out[2] + ny);
    out[3] = (short)(v5 + ny);
    return out;
}
// 0x803C01D4: dispatch on kind 1..4 to the four per-side helpers (kind 0 = nothing)
extern "C" void fn_803C01D4(void* self, long kind) {
    switch (kind) {
    case 0: return;
    case 1: fn_803C0228(self, 1); return;
    case 2: fn_803C0450(self, 1); return;
    case 3: fn_803C0678(self, 1); return;
    case 4: fn_803C07A4(self, 1); return;
    }
}

// NONMATCHING: 99.8%: stack frame 0x30 vs 0x20 (extra temporary) and a shared double constant label
// 0x803C0228: side-A layout update, the other side (0x58 object, kind 1)
extern "C" void fn_803C0228(void* self, long arg1) {
    VObj* o = (VObj*)W_P(self, 0x5C);
    Result44* r = o ? (Result44*)o->s1(lbl_80551100) : 0;
    if (r) {
        long var_r0;
        long m = W_L(self, 0x10C);
        if ((m == 1 && W_L(self, 0x18) == 0) || (m == 0 && W_L(self, 0x18) == 1)) {
            if ((W_UC(self, 0x1C) >> 7) & 1) var_r0 = (long)((*(float*)((char*)&lbl_805510A0 + 4)) + W_F(self, 0xD8)) < W_L(self, 0xD4);
            else var_r0 = W_F(self, 0xD8) < (float)W_L(self, 0xD4);
        } else if ((W_UC(self, 0x1C) >> 7) & 1) {
            var_r0 = (long)((*(float*)((char*)&lbl_805510A0 + 4)) + W_F(self, 0xD8)) > W_L(self, 0xD0);
        } else {
            var_r0 = W_F(self, 0xD8) > (float)W_L(self, 0xD0);
        }
        long var_r28;
        if (var_r0 == 0 || ((W_UC(self, 0x130) >> 6) & 1) == 0) var_r28 = 2;
        else if (W_L(self, 0xDC) == 1) var_r28 = 1;
        else {
            long t = fn_803C0934(self, 1);
            var_r28 = ((-t | t) >> 31) & 4;
        }
        VObj* o2 = (VObj*)W_P(self, 0x58);
        fn_803CBCB8(r, var_r28, arg1, o2->s8());
        W_L(self, 0x24) = r->f44;
        W_L(self, 0x28) = r->f48;
        W_UC(self, 0x2C) = r->f4C;
    }
}
// NONMATCHING: 98.3%: same frame and constant-label differences as fn_803C0228
// 0x803C0450: side-B layout update (object at 0x78, kind 2, results to +0x30..+0x38)
extern "C" void fn_803C0450(void* self, long arg1) {
    VObj* o = (VObj*)W_P(self, 0x78);
    Result44* r = o ? (Result44*)o->s1(lbl_80551100) : 0;
    if (r) {
        long var_r0;
        long m = W_L(self, 0x10C);
        if ((m == 1 && W_L(self, 0x18) == 0) || (m == 0 && W_L(self, 0x18) == 1)) {
            if ((W_UC(self, 0x1C) >> 7) & 1) var_r0 = W_L(self, 0xD0) < (long)((*(float*)((char*)&lbl_805510A0 + 4)) + W_F(self, 0xD8));
            else var_r0 = W_F(self, 0xD8) > (float)W_L(self, 0xD0);
        } else if ((W_UC(self, 0x1C) >> 7) & 1) {
            var_r0 = (long)((*(float*)((char*)&lbl_805510A0 + 4)) + W_F(self, 0xD8)) < W_L(self, 0xD4);
        } else {
            var_r0 = W_F(self, 0xD8) < (float)W_L(self, 0xD4);
        }
        long var_r28;
        if (var_r0 == 0 || ((W_UC(self, 0x130) >> 6) & 1) == 0) var_r28 = 2;
        else if (W_L(self, 0xDC) == 2) var_r28 = 1;
        else {
            long t = fn_803C0934(self, 2);
            var_r28 = ((-t | t) >> 31) & 4;
        }
        VObj* o2 = (VObj*)W_P(self, 0x74);
        fn_803CBCB8(r, var_r28, arg1, o2->s8());
        W_L(self, 0x30) = r->f44;
        W_L(self, 0x34) = r->f48;
        W_UC(self, 0x38) = r->f4C;
    }
}

// NONMATCHING: 97.3%: branch layout of the bit-7 path
// 0x803C0678: side-C layout update (object at 0x94, kind 3, results to +0x3C..+0x44)
extern "C" void fn_803C0678(void* self, long arg1) {
    VObj* o = (VObj*)W_P(self, 0x94);
    Result44* r = o ? (Result44*)o->s1(lbl_80551100) : 0;
    if (r) {
        long var_r30;
        if (((W_UC(self, 0x130) >> 6) & 1) == 0) var_r30 = 2;
        else if (W_L(self, 0xDC) == 3) var_r30 = 1;
        else if (fn_803C0934(self, 3) != 0) {
            var_r30 = 4;
            if ((W_UC(self, 0x130) >> 7) & 1) var_r30 = 5;
        } else {
            long t = (W_UC(self, 0x130) >> 7) & 1;
            var_r30 = ((-t | t) >> 31) & 3;
        }
        VObj* o2 = (VObj*)W_P(self, 0x90);
        fn_803CBCB8(r, var_r30, arg1, o2->s8());
        W_L(self, 0x3C) = r->f44;
        W_L(self, 0x40) = r->f48;
        W_UC(self, 0x44) = r->f4C;
    }
}

// 0x803C07A4: side-D layout update (object at 0xB0, kind 4, results to +0x48..+0x50)
extern "C" void fn_803C07A4(void* self, long arg1) {
    VObj* o = (VObj*)W_P(self, 0xB0);
    Result44* r = o ? (Result44*)o->s1(lbl_80551100) : 0;
    if (r) {
        long var_r30;
        if (((W_UC(self, 0x130) >> 6) & 1) == 0) var_r30 = 2;
        else if (W_L(self, 0xDC) == 4) var_r30 = 1;
        else {
            long t = fn_803C0934(self, 4);
            var_r30 = ((-t | t) >> 31) & 4;
        }
        VObj* o2 = (VObj*)W_P(self, 0xAC);
        fn_803CBCB8(r, var_r30, arg1, o2->s8());
        W_L(self, 0x48) = r->f44;
        W_L(self, 0x4C) = r->f48;
        W_UC(self, 0x50) = r->f4C;
    }
}
// 0x803C08A4: returns two shorts packed in one word (x = high half, y = low half)
extern "C" unsigned long fn_803C08A4(void* self) {
    short t[2];
    fn_803BF1BC(self);
    short a = W_S(self, 0x126);
    short b = W_S(self, 0x120);
    short w = (short)(W_S(self, 0x122) - b);
    t[0] = (short)(b + w / 2);
    short e = (short)(a - W_S(self, 0x124));
    t[1] = (short)(a - e / 4);
    return *(unsigned long*)t;
}

// 0x803C0920: tail call of virtual slot 3 of the global object (arg passed through)
extern "C" void fn_803C0920(void*, long kind) {
    lbl_8054ECC8->s3(kind);
}

// 0x803C0934: tail call of fn_803C1BCC on the sub-object at +0xE4
extern "C" long fn_803C0934(void* self, long kind) {
    return fn_803C1BCC((char*)self + 0xE4, kind);
}

// 0x803C093C: deleting-destructor helper: free when del > 0, return self
extern "C" void* fn_803C093C(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x803C0980 / 0x803C098C: address of a static block
extern "C" void* fn_803C0980() { return lbl_80541820; }
extern "C" void* fn_803C098C() { return lbl_80541820; }






// Ref-counted object factory: RefObj (vptr, count, value) of 12 bytes from the pool or lbl_8054DA18; writes *out, count++

// 0x803C0998: lbl_8053F310-pool ref object with vtable lbl_804971F8, value from arg1+0x10C
extern "C" void fn_803C0998(void** out, void* arg1) {
    RefObj* r;
    if (*(unsigned char*)(lbl_8053F310 + 8) != 0) r = (RefObj*)fn_80400B98(lbl_8053F310);
    else r = (RefObj*)lbl_8054DA18(0xC, 0);
    if (r) {
        long v_ = W_L(arg1, 0x10C);
        r->vptr = (void*)lbl_80497488;
        r->count = 0;
        r->vptr = (void*)lbl_8049C9E0;
        r->vptr = (void*)lbl_804971F8;
        r->value = v_;
    }
    *out = r;
    if (r) r->count = r->count + 1;
}

// 0x803C0A50: lbl_8053F2F4-pool ref object with vtable lbl_804971C4, value from arg1+0x18
extern "C" void fn_803C0A50(void** out, void* arg1) {
    RefObj* r;
    if (*(unsigned char*)(lbl_8053F2F4 + 8) != 0) r = (RefObj*)fn_80400B98(lbl_8053F2F4);
    else r = (RefObj*)lbl_8054DA18(0xC, 0);
    if (r) {
        long v_ = W_L(arg1, 0x18);
        r->vptr = (void*)lbl_80497488;
        r->count = 0;
        r->vptr = (void*)lbl_8049C9E0;
        r->vptr = (void*)lbl_804971C4;
        r->value = v_;
    }
    *out = r;
    if (r) r->count = r->count + 1;
}

// 0x803C0B08: lbl_8053F444-pool ref object with vtable lbl_80497434, value from arg1+0x20
extern "C" void fn_803C0B08(void** out, void* arg1) {
    RefObj* r;
    if (*(unsigned char*)(lbl_8053F444 + 8) != 0) r = (RefObj*)fn_80400B98(lbl_8053F444);
    else r = (RefObj*)lbl_8054DA18(0xC, 0);
    if (r) {
        long v_ = W_L(arg1, 0x20);
        r->vptr = (void*)lbl_80497488;
        r->count = 0;
        r->vptr = (void*)lbl_8049C9E0;
        r->vptr = (void*)lbl_80497434;
        r->value = v_;
    }
    *out = r;
    if (r) r->count = r->count + 1;
}

// 0x803C0BC0: lbl_8053F444-pool ref object with vtable lbl_80497434, value from arg1+0xD0
extern "C" void fn_803C0BC0(void** out, void* arg1) {
    RefObj* r;
    if (*(unsigned char*)(lbl_8053F444 + 8) != 0) r = (RefObj*)fn_80400B98(lbl_8053F444);
    else r = (RefObj*)lbl_8054DA18(0xC, 0);
    if (r) {
        long v_ = W_L(arg1, 0xD0);
        r->vptr = (void*)lbl_80497488;
        r->count = 0;
        r->vptr = (void*)lbl_8049C9E0;
        r->vptr = (void*)lbl_80497434;
        r->value = v_;
    }
    *out = r;
    if (r) r->count = r->count + 1;
}

// 0x803C0C78: lbl_8053F444-pool ref object with vtable lbl_80497434, value from arg1+0xD4
extern "C" void fn_803C0C78(void** out, void* arg1) {
    RefObj* r;
    if (*(unsigned char*)(lbl_8053F444 + 8) != 0) r = (RefObj*)fn_80400B98(lbl_8053F444);
    else r = (RefObj*)lbl_8054DA18(0xC, 0);
    if (r) {
        long v_ = W_L(arg1, 0xD4);
        r->vptr = (void*)lbl_80497488;
        r->count = 0;
        r->vptr = (void*)lbl_8049C9E0;
        r->vptr = (void*)lbl_80497434;
        r->value = v_;
    }
    *out = r;
    if (r) r->count = r->count + 1;
}

// 0x803C0D30: lbl_8053F428-pool ref object with vtable lbl_80497400, value from arg1+0x1C
extern "C" void fn_803C0D30(void** out, void* arg1) {
    RefObj* r;
    if (*(unsigned char*)(lbl_8053F428 + 8) != 0) r = (RefObj*)fn_80400B98(lbl_8053F428);
    else r = (RefObj*)lbl_8054DA18(0xC, 0);
    if (r) {
        unsigned char v_ = (unsigned char)((W_UC(arg1, 0x1C) >> 7) & 1);
        r->vptr = (void*)lbl_80497488;
        r->count = 0;
        r->vptr = (void*)lbl_8049C9E0;
        r->vptr = (void*)lbl_80497400;
        *(unsigned char*)((char*)r + 8) = v_;
    }
    *out = r;
    if (r) r->count = r->count + 1;
}

