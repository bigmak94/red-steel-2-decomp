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
extern "C" void* fn_80400B98();
extern char lbl_8053F310[], lbl_8053F2F4[], lbl_8053F444[], lbl_8053F428[];
extern char lbl_804971F8[], lbl_804971C4[], lbl_80497434[], lbl_80497400[];
extern char lbl_80497488[], lbl_8049C9E0[];
extern void* (*lbl_8054DA18)(unsigned long, unsigned long);
struct Result44 { char pad[0x44]; long f44; long f48; unsigned char f4C; };

extern "C" {
void fn_803BEDB8();
void fn_803BCE34(void*);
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

// 0x803BF188: fn_803BEDB8(); fn_803BCE34(self)
extern "C" void fn_803BF188(void* self) {
    fn_803BEDB8();
    fn_803BCE34(self);
}

// NONMATCHING: 81.5% the max-of-four-widths chains use a different branch layout (empty then-block kept as `b` in the original); register and stack layout differ; logic follows the asm
// 0x803BF1BC: layout of the four item rectangles (+0x5C, +0x78, +0x94, +0xB0 objects) in the widget's own rects
extern "C" void fn_803C9A00(long obj, short* bounds, long c);
extern "C" float fn_803C1CC0(short*, short*, ...);
extern double lbl_80551098;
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
        short e7 = B[3] - B[2];
        short e6 = D[3] - D[2];
        short var_r4 = e7;
        if (e6 > var_r4) var_r4 = e6;
        short e8 = C[3] - C[2];
        short var_r5 = e8;
        if (var_r5 > var_r4) {
        } else {
            var_r5 = e7;
            if (e6 > var_r5) var_r5 = e6;
        }
        short e9 = A[3] - A[2];
        short var_r3 = e9;
        if (var_r3 > var_r5) {
        } else {
            short t2 = e7;
            if (e6 > t2) t2 = e6;
            if (e8 > t2) var_r3 = e8;
            else {
                var_r3 = e7;
                if (e6 > var_r3) var_r3 = e6;
            }
        }
        P[0] = W_S(o, 0x24);
        long t3 = (short)(var_r3 - e9);
        P[1] = (short)(W_S(o, 0x26) + ((t3 + ((unsigned long)t3 >> 31)) >> 1));
        fn_803C1CC0(A, P);
        P[0] = A[1];
        long t3b = (short)(var_r3 - (short)(B[3] - B[2]));
        P[1] = (short)(W_S(o, 0x26) + ((t3b + ((unsigned long)t3b >> 31)) >> 1));
        fn_803C1CC0(B, P);
        P[0] = B[1];
        long t3c = (short)(var_r3 - (short)(C[3] - C[2]));
        P[1] = (short)(W_S(o, 0x26) + ((t3c + ((unsigned long)t3c >> 31)) >> 1));
        float f1 = fn_803C1CC0(C, P);
        long r6_2 = W_L(self, 0x20);
        long r4 = (long)((short)(B[1] - B[0]) - (short)(D[1] - D[0])) - r6_2 * 2;
        long r5_2 = 0;
        float f3 = W_F(self, 0xD8);
        if ((W_UC(self, 0x1C) >> 7) & 1) {
            f1 = (float)lbl_80551098;
            f3 = (float)(long)((*(float*)((char*)&lbl_805510A0 + 4)) + W_F(self, 0xD8));
        }
        if (f3 < lbl_805510A0) f3 = lbl_805510A0;
        if (span > 0) {
            f1 = (float)r4 * (f3 - (float)W_L(self, 0xD0));
            r5_2 = (long)(f1 / (float)span);
        }
        if (W_L(self, 0x18) == 1) r5_2 = r4 - r5_2;
        P[0] = (short)(B[0] + (r6_2 + r5_2));
        long t3d = (short)(var_r3 - (short)(D[3] - D[2]));
        P[1] = (short)(W_S(o, 0x26) + ((t3d + ((unsigned long)t3d >> 31)) >> 1));
        fn_803C1CC0(D, P, f1);
    }
    else {
        short e7 = (short)(B[1] - B[0]);
        short e6 = (short)(D[1] - D[0]);
        short var_r4 = e7;
        if (e6 > var_r4) var_r4 = e6;
        short e8 = (short)(C[1] - C[0]);
        short var_r5 = e8;
        if (var_r5 > var_r4) {
        } else {
            var_r5 = e7;
            if (e6 > var_r5) var_r5 = e6;
        }
        short e9 = (short)(A[1] - A[0]);
        short var_r3 = e9;
        if (var_r3 > var_r5) {
        } else {
            short t2 = e7;
            if (e6 > t2) t2 = e6;
            if (e8 > t2) var_r3 = e8;
            else {
                var_r3 = e7;
                if (e6 > var_r3) var_r3 = e6;
            }
        }
        long t5 = (short)(var_r3 - e9);
        P[0] = (short)(W_S(o, 0x24) + ((t5 + ((unsigned long)t5 >> 31)) >> 1));
        P[1] = W_S(o, 0x26);
        fn_803C1CC0(A, P);
        long t6 = (short)(var_r3 - (short)(B[1] - B[0]));
        P[0] = (short)(W_S(o, 0x24) + ((t6 + ((unsigned long)t6 >> 31)) >> 1));
        P[1] = A[3];
        fn_803C1CC0(B, P);
        long t7 = (short)(var_r3 - (short)(C[1] - C[0]));
        P[0] = (short)(W_S(o, 0x24) + ((t7 + ((unsigned long)t7 >> 31)) >> 1));
        P[1] = B[3];
        float f1 = fn_803C1CC0(C, P);
        long r4 = (long)((short)(B[3] - B[2]) - (short)(D[3] - D[2])) - W_L(self, 0x20) * 2;
        long r5_2 = 0;
        float f3 = W_F(self, 0xD8);
        if ((W_UC(self, 0x1C) >> 7) & 1) {
            f1 = (float)lbl_80551098;
            f3 = (float)(long)((*(float*)((char*)&lbl_805510A0 + 4)) + W_F(self, 0xD8));
        }
        if (f3 < lbl_805510A0) f3 = lbl_805510A0;
        if (span > 0) {
            f1 = (float)r4 * (f3 - (float)W_L(self, 0xD0));
            r5_2 = (long)(f1 / (float)span);
        }
        if (W_L(self, 0x18) == 0) r5_2 = r4 - r5_2;
        long t8 = (short)(var_r3 - (short)(D[1] - D[0]));
        P[0] = (short)(W_S(o, 0x24) + ((t8 + ((unsigned long)t8 >> 31)) >> 1));
        P[1] = (short)(B[2] + (W_L(self, 0x20) + r5_2));
        fn_803C1CC0(D, P, f1);
    }
    {
        short* a = A;
        if (!(W_S(self, 0x110) == a[0] && W_S(self, 0x112) == a[1] && W_S(self, 0x114) == a[2] && W_S(self, 0x116) == a[3])) {
            W_S(self, 0x110) = a[0];
            W_S(self, 0x112) = a[1];
            W_S(self, 0x114) = a[2];
            W_S(self, 0x116) = a[3];
        }
        if (!(W_S(self, 0x128) == B[0] && W_S(self, 0x12A) == B[1] && W_S(self, 0x12C) == B[2] && W_S(self, 0x12E) == B[3])) {
            W_S(self, 0x128) = B[0];
            W_S(self, 0x12A) = B[1];
            W_S(self, 0x12C) = B[2];
            W_S(self, 0x12E) = B[3];
        }
        if (!(W_S(self, 0x118) == C[0] && W_S(self, 0x11A) == C[1] && W_S(self, 0x11C) == C[2] && W_S(self, 0x11E) == C[3])) {
            W_S(self, 0x118) = C[0];
            W_S(self, 0x11A) = C[1];
            W_S(self, 0x11C) = C[2];
            W_S(self, 0x11E) = C[3];
        }
        if (!(W_S(self, 0x120) == D[0] && W_S(self, 0x122) == D[1] && W_S(self, 0x124) == D[2] && W_S(self, 0x126) == D[3])) {
            W_S(self, 0x120) = D[0];
            W_S(self, 0x122) = D[1];
            W_S(self, 0x124) = D[2];
            W_S(self, 0x126) = D[3];
        }
    }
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
    if (*(unsigned char*)(lbl_8053F310 + 8) != 0) r = (RefObj*)fn_80400B98();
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
    if (*(unsigned char*)(lbl_8053F2F4 + 8) != 0) r = (RefObj*)fn_80400B98();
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
    if (*(unsigned char*)(lbl_8053F444 + 8) != 0) r = (RefObj*)fn_80400B98();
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
    if (*(unsigned char*)(lbl_8053F444 + 8) != 0) r = (RefObj*)fn_80400B98();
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
    if (*(unsigned char*)(lbl_8053F444 + 8) != 0) r = (RefObj*)fn_80400B98();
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
    if (*(unsigned char*)(lbl_8053F428 + 8) != 0) r = (RefObj*)fn_80400B98();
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

