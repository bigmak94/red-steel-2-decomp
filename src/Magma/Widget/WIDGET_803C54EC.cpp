// Magma widget TU (packet D0658, 0x803C54EC-0x803C66A8). Speed mode = default "magma" profile (no extra header).
// Widget record (offsets from the asm): vtable at 0, a sub-object at 0x18 (base-copied by fn_803B3084/30B0),
// bit flags in the byte at 0x38, three shorts at 0x3a/0x3c/0x3e (set to -1 by the constructors).

#define FLD(p, off, T) (*(T*)((char*)(p) + (off)))
#define VCALL(obj, byteoff) (*(void**)((char*)*(void**)(obj) + (byteoff)))   // virtual slot (offset 8 + 4n)
typedef void (*VF2)(void*, void*);
struct WTop { unsigned char top : 1, rest : 7; };
struct WFlags { unsigned char f7 : 1, f6 : 1, f5 : 1, f4 : 1, f3 : 1, rest : 3; };   // first field = MSB
struct IVB { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(void* p, void* a, void* b, void* c); };
struct IVF { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(void* a); virtual void v7(void* a); virtual void v8(void* a); virtual void v9(void* a); virtual void v10(void* a); virtual void v11(void* a); virtual void v12(void* a); virtual void v13(void* a); virtual void v14(void* a); virtual void v15(void* a); virtual void v16(void* a); virtual void v17(void* a); virtual void v18(void* a); virtual void v19(void* a); virtual void v20(void* a); virtual void v21(void* a); virtual void v22(void* a); virtual void v23(void* a); virtual void v24(void* a); virtual void v25(void* a); virtual void v26(void* a); virtual void v27(void* a); virtual void v28(void* a); virtual void v29(void* a); virtual void v30(void* a); virtual void v31(void* a); virtual void v32(void* a); virtual void v33(void* a); virtual void v34(void* a); virtual void v35(void* a); virtual void v36(void* a); virtual void v37(void* a); virtual void v38(void* a); virtual void v39(void* a); virtual void v40(void* a); virtual void v41(void* a); };

extern "C" {
void fn_803C7B8C(void* self);                      // base-class constructor (widget)
void fn_803C7BBC(void* self, long del);            // base-class deleting destructor (widget)
void fn_803C811C(void* self, void* src);           // base-class copy (widget)
void fn_803B3084(void* dst, void* src);            // sub-object constructor from a source record
void fn_803B30B0(void* dst, void* src);            // sub-object copy
void fn_8039A7C4(void* obj, long del);             // owned object destructor
int fn_80400FC8(void* reg, void* obj);             // registry lookup (nonzero if registered)
void fn_80400E64(void* reg, void* obj);            // registry removal
void* fn_803EA060(void* arg, void* pair);                    // allocation/lookup helper (returns a pointer)
void fn_803C5BD0(void* self, void* arg1, long arg2);  // widget layout (shared tail, arg1 = override record, arg2 = flag)
void fn_803D8ABC(void* a, void* b, unsigned short c, signed char* d);
typedef long (*VFL)(void*);
typedef void* (*VFP)(void*);
void fn_803C58AC(void* self, void* arg);
void fn_803C58CC(void* self, void* arg);
void fn_803C60C8(void* ctx, float* px, float* py, float ang, float cx, float cy);
int fn_80404B4C(int a, short b, short c);
}
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook
extern char lbl_8049A4B0[], lbl_8049A5A0[];        // vtables of the widget class
extern unsigned long lbl_80551338, lbl_8055133C;   // word defaults (copied to 0x24 / 0x28)
extern unsigned long lbl_80551050;                 // class id
extern __declspec(section ".sdata2") const float lbl_805510D0[4];
#define KF(i) (lbl_805510D0[i])
extern void* lbl_8054ECB0;
extern void* lbl_8054EB28;
extern struct IObj* lbl_8054EB38;                         // allocator argument
extern char lbl_80541E78[];                        // widget registry

// ---- 0x803C54EC: class id getter
extern "C" unsigned long fn_803C54EC() { return lbl_80551050; }

// ---- 0x803C54F4: constructor (base, vtables, defaults, sub-object from arg, two default words)
// The four flag defaults live in .sdata2 (read through r2): they must be const, otherwise the bitfield stores are not merged.
struct WSub { unsigned long a, b, c; };
struct WRec {
    void* vt;
    char pad4[0x10];
    void* vt14;
    WSub sub;                                   // 0x18
    unsigned long w24, w28, w2c, w30, w34;
    WFlags fl;                                  // 0x38
    char pad39;
    short s3a, s3c, s3e;
};
extern const unsigned char lbl_80551328, lbl_80551329, lbl_8055132A, lbl_8055132B;   // flag defaults
extern "C" void* fn_803C54F4(WRec* self, void* arg) {
    fn_803C7B8C(self);
    self->vt = lbl_8049A4B0;
    self->vt14 = lbl_8049A5A0;
    self->sub.a = 0;
    self->sub.b = 0;
    self->sub.c = 0;
    self->fl.f7 = lbl_80551328;
    self->fl.f6 = lbl_80551329;
    self->fl.f5 = lbl_8055132A;
    self->fl.f4 = lbl_8055132B;
    self->fl.f3 = 1;
    self->s3a = -1;
    self->s3c = -1;
    self->s3e = -1;
    self->w2c = 0;
    self->w30 = 0;
    self->w34 = 0;
    fn_803B3084(&self->sub, arg);
    self->w24 = lbl_80551338;
    self->w28 = lbl_8055133C;
    return self;
}

// ---- 0x803C55D0: deleting destructor (owned sub-object at +4)
extern "C" void* fn_803C55D0(void* self, short del) {
    if (self) {
        char* sub = (char*)self + 4;
        if (sub) fn_8039A7C4(sub, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// ---- 0x803C5648: deleting destructor (owned sub-object at +0x18, widget base, registry or delete hook)
extern "C" void* fn_803C5648(void* self, short del) {
    if (self) {
        char* a = (char*)self + 0x14;
        if (a) {
            char* b = a + 4;
            if (b) fn_8039A7C4(b, 0);
        }
        if (self) fn_803C7BBC(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_80541E78, self)) fn_80400E64(lbl_80541E78, self);
            else lbl_8054DA1C(self);
        }
    }
    return self;
}

// ---- 0x803C5708: copy from another widget record (sub-object, flag bits 0xF0, words, default shorts)
extern "C" void fn_803C5708(void* self, void* src) {
    fn_803C811C(self, src);
    fn_803B30B0((char*)self + 0x18, (char*)src + 0x18);
    FLD(self, 0x24, unsigned long) = FLD(src, 0x24, unsigned long);
    FLD(self, 0x28, unsigned long) = FLD(src, 0x28, unsigned long);
    WFlags* fl = (WFlags*)((char*)self + 0x38);
    WFlags* sf = (WFlags*)((char*)src + 0x38);
    fl->f7 = sf->f7;
    fl->f6 = sf->f6;
    fl->f5 = sf->f5;
    fl->f4 = sf->f4;
    FLD(self, 0x3a, short) = -1;
    FLD(self, 0x3c, short) = -1;
    FLD(self, 0x3e, short) = -1;
    FLD(self, 0x2c, unsigned long) = FLD(src, 0x2c, unsigned long);
    FLD(self, 0x30, unsigned long) = FLD(src, 0x30, unsigned long);
    FLD(self, 0x34, unsigned long) = FLD(src, 0x34, unsigned long);
}

// ---- 0x803C57D4: reset (allocator result stored; state word decides which pointer is cleared)
extern "C" void fn_803C57D4(void* self, void* pair) {
    FLD(self, 0x2c, void*) = fn_803EA060(lbl_8054ECB0, pair);
    if (!(FLD(self, 0x18, unsigned long) >> 31)) {
        short z = 0;
        FLD(self, 0x1a, short) = z;
        WTop* t = (WTop*)((char*)self + 0x18);
        t->rest = z;
    } else {
        FLD(FLD(self, 0x20, void*), 0, short) = 0;
        FLD(self, 0x1c, unsigned long) = 0;
    }
    FLD(self, 0x3a, short) = -1;
    FLD(self, 0x3c, short) = -1;
    FLD(self, 0x3e, short) = -1;
    fn_803C5BD0(self, 0, 1);
}

// ---- 0x803C5860: store a 8-byte value at +0x30; if flag, virtual slot 0xAC(self, &self->+0x30)
extern "C" void fn_803C5860(void* self, void* src, long flag) {
    FLD(self, 0x30, unsigned long) = FLD(src, 0, unsigned long);
    FLD(self, 0x34, unsigned long) = FLD(src, 4, unsigned long);
    if (flag == 0) return;
    ((IVF*)self)->v41((void*)((unsigned long)self + 0x30));
}

// ---- 0x803C5890: forward to the virtual slot 0x20 of arg with (arg, self)
extern "C" void fn_803C5890(void* self, void* arg) {
    ((IVF*)arg)->v6(self);
}

// ---- 0x803C58AC / 0x803C58CC: empty virtual bodies
extern "C" void fn_803C58AC(void* self, void* arg) {}
extern "C" void fn_803C58CC(void* self, void* arg) {}

// ---- 0x803C58B0: same forwarder as fn_803C5890
extern "C" void fn_803C58B0(void* self, void* arg) {
    ((IVF*)arg)->v6(self);
}

// ---- 0x803C58D0: lay out two rectangles (position from the record's modes, size from the other record)
struct IVC { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(void* a); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(void* a, void* b); };
// Rect = {x0, x1, y0, y1} shorts. The helper Half() must be an inline function (a plain `/ 2` changes the register
// allocation of the centring case); the member accessors read the fields through `this` (the loads are not CSE'd).
inline int Half(int v) { return v / 2; }
struct MRect {
    short x0, x1, y0, y1;
    short W() const { return x1 - x0; }
    short H() const { return y1 - y0; }
};
// out = rectangle of the child (x0/y0 on entry); A = size of the area given by virtual slot 51; B = offset of the child.
// Alignment mode per axis (self+0x24 / +0x28): 1 = grow on both sides, 2 = grow at the start, else grow at the end.
extern "C" void fn_803C58D0(void* self, MRect* out, void* arg) {
    void* other = arg;
    if (arg == 0) other = FLD(self, 0x8, void*);
    MRect A;
    A.x0 = 0; A.x1 = 0; A.y0 = 0; A.y1 = 0;
    ((IVC*)self)->v51(&A, other);
    MRect* orc = (MRect*)((char*)other + 0x24);
    out->x1 = orc->W();
    out->y1 = orc->H();
    short B[2];
    B[0] = 0; B[1] = 0;
    ((IVC*)other)->v18(B);
    MRect n;
    long mx = FLD(self, 0x24, long);
    if (mx == 1) {
        int D = A.W() - out->W();
        int H = Half(D);
        n.x0 = (short)(B[0] + (short)(out->x0 - H));
        n.x1 = (short)(B[0] + (short)(out->x1 + H));
    } else if (mx == 2) {
        int D = A.W() - out->W();
        n.x0 = (short)(B[0] + (short)(out->x0 - D));
        n.x1 = (short)(out->x1 + B[0]);
    } else {
        int D = A.W() - out->W();
        n.x0 = (short)(out->x0 + B[0]);
        n.x1 = (short)(B[0] + (short)(out->x1 + D));
    }
    long my = FLD(self, 0x28, long);
    if (my == 1) {
        int D2 = A.H() - out->H();
        int H2 = Half(D2);
        n.y0 = (short)(B[1] + (short)(out->y0 - H2));
        n.y1 = (short)(B[1] + (short)(out->y1 + H2));
    } else if (my == 2) {
        int D2 = A.H() - out->H();
        n.y0 = (short)(B[1] + (short)(out->y0 - D2));
        n.y1 = (short)(out->y1 + B[1]);
    } else {
        int D2 = A.H() - out->H();
        n.y0 = (short)(out->y0 + B[1]);
        n.y1 = (short)(B[1] + (short)(out->y1 + D2));
    }
    *out = n;
}
// ---- 0x803C5BD0: layout of the record list (sub-object at +4 supplies the children, arg1 overrides the record, arg2 = flag)
// For every child record (or the single record arg1 / the widget's own record at +8) the rectangle is laid out by
// fn_803C58D0; if arg2 != 0 the rectangle is also scaled and rotated about the pivot (fn_803C60C8, angle = ang * deg2rad
// from the constant pool) and rounded back to shorts (+/-0.5 rounding), otherwise the pivot offset is just re-based.
// NONMATCHING: 97.1% logic verified block by block; the original keeps the four zero shorts of the local rect in four
// separate registers (mr r26..r29 from the zero counter) where we share one li, and does not drop an extsh of the y origin
struct ISub { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void* v8(); };
struct LRec {                                   // child layout record
    char pad0[0x18];
    float ang;                                  // 0x18 rotation (radians per unit)
    short px, py;                               // 0x1c / 0x1e pivot offset
    char pad20[4];
    short x0, x1, y0, y1;                       // 0x24..0x2a rectangle
};
inline float AngOf(LRec* r) { return r->ang; }
struct LSelf { char pad0[4]; ISub* sub; void* rec; };   // +4 children provider, +8 own record
extern "C" void fn_803C5BD0(void* self_, void* arg1_, long arg2) {
    LSelf* self = (LSelf*)self_;
    LRec* arg1 = (LRec*)arg1_;
    short R[4];
    float sp18, sp14, sp10, spC;
    signed char sp8;
    if ((FLD(self, 0x38, unsigned char) >> 4) & 1) {
        if (self->sub != 0 && self->sub->v8() != 0) {
            int n = FLD(self->sub, 0x1c, int);
            int i = 0;
            unsigned long off = 0;
            float f27, f26;
            while (i < n || n == 0 || arg1 != 0) {
                LRec* r22;
                if (arg1 != 0) r22 = arg1;
                else if (n != 0) r22 = (LRec*)FLD(*(void**)((char*)FLD(self->sub, 0x18, void*) + off), 0x14, void*);
                else r22 = (LRec*)self->rec;
                R[0] = 0; R[1] = 0; R[2] = 0; R[3] = 0;
                fn_803C58D0(self, (MRect*)R, r22);
                short x0 = r22->x0;
                short x1 = r22->x1;
                short y0 = r22->y0;
                short y1 = r22->y1;
                int ox;
                int oy;
                if (arg2 != 0) {
                    f27 = KF(0);
                    f26 = f27;
                    short dw = (short)(x1 - x0);
                    if (dw != 0) f27 = (float)(short)(R[1] - R[0]) * ((float)r22->px / (float)dw);
                    short dh = (short)(y1 - y0);
                    if (dh != 0) f26 = (float)(short)(R[3] - R[2]) * ((float)r22->py / (float)dh);
                    float a = (f27 > KF(0)) ? KF(1) + f27 : f27 - KF(1);
                    int px = (int)a;
                    float b = (f26 > KF(0)) ? KF(1) + f26 : f26 - KF(1);
                    int py = (int)b;
                    sp18 = (float)R[0];
                    sp14 = (float)R[2];
                    short cx = (short)(x0 + r22->px);
                    short cy = (short)(y0 + r22->py);
                    fn_803C60C8(self, &sp18, &sp14, KF(2) * AngOf(r22), (float)cx, (float)cy);
                    sp10 = (float)R[0] + f27;
                    spC = (float)R[2] + f26;
                    fn_803C60C8(self, &sp10, &spC, KF(2) * AngOf(r22), (float)cx, (float)cy);
                    fn_803C60C8(self, &sp18, &sp14, KF(2) * -AngOf(r22), sp10, spC);
                    short t4 = (short)(R[1] - R[0]);
                    short t5 = (short)(R[3] - R[2]);
                    float c0 = (sp18 > KF(0)) ? KF(1) + sp18 : sp18 - KF(1);
                    R[0] = (short)c0;
                    float c1 = (sp14 > KF(0)) ? KF(1) + sp14 : sp14 - KF(1);
                    short nc = (short)c1;
                    R[2] = nc;
                    R[1] = (short)(R[0] + t4);
                    R[3] = (short)(nc + t5);
                    ox = px; oy = py;
                } else {
                    ox = (short)(x0 + r22->px - R[0]);
                    oy = (short)(r22->py + y0 - R[2]);
                }
                r22->px = (short)ox;
                r22->py = (short)oy;
                r22->x0 = R[0];
                r22->x1 = R[1];
                r22->y0 = R[2];
                r22->y1 = R[3];
                if (n == 0 || arg1 != 0) break;
                i++;
                off += 4;
            }
            sp8 = 0;
            void* rr = self->sub->v8();
            fn_803D8ABC(self->sub, FLD(rr, 0x44, void*), FLD(rr, 0x18, unsigned short), &sp8);
        }
    }
}

// ---- 0x803C5BBC: two shorts (+0x24, +0x28) copied to the output array
extern "C" void fn_803C5BBC(void* self, void* out) {
    FLD(out, 0, short) = FLD(self, 0x24, short);
    FLD(out, 2, short) = FLD(self, 0x28, short);
}

// ---- 0x803C60C8: rotate the point (*px, *py) about (cx, cy) by ang (radians, float sin/cos)
// The (float) casts around each product stop fp_contract from fusing them into fmsubs/fmadds; the declaration order of the
// four locals (s1, dx, dy, c2) fixes the callee-saved float registers.
extern "C" double sin(double);
extern "C" double cos(double);
extern "C" void fn_803C60C8(void* ctx, float* px, float* py, float ang, float cx, float cy) {
    float s1, dx, dy, c2;
    dx = *px - cx;
    dy = *py - cy;
    s1 = (float)sin(ang);
    float c1 = (float)cos(ang);
    *px = cx + ((float)(dx * c1) - (float)(dy * s1));
    c2 = (float)cos(ang);
    float s2 = (float)sin(ang);
    *py = cy + ((float)(dx * s2) + (float)(dy * c2));
}

// ---- 0x803C6620: dispatch through the table entry selected by byte 4 of the table (virtual slot 0xB8, 4 arguments)
extern "C" void fn_803C6620(void* self, void* a, void* b) {
    unsigned char* t = (unsigned char*)lbl_8054EB28;
    unsigned char idx = t[4];
    char* e = (char*)t + idx * 4;
    void* p = FLD(e, 0x8, void*);
    if (p) {
        ((IVB*)self)->v44(p, a, FLD(e, 0x38, void*), b);
        return;
    }
    void* q = FLD(self, 0x2c, void*);
    if (q) q = (char*)q + 0x10;
    else q = (char*)self + 0x18;
    ((IVB*)self)->v44(q, a, (char*)self + 0x3a, b);
}

// ---- 0x803C668C: clear +0x30/+0x34/+0x2c and reset with (0, 1)
extern "C" void fn_803C668C(void* self) {
    FLD(self, 0x30, unsigned long) = 0;
    FLD(self, 0x34, unsigned long) = 0;
    FLD(self, 0x2c, unsigned long) = 0;
    fn_803C5BD0(self, 0, 1);
}

// ---- 0x803C61E4: draw the widget: push a 2D transform (translate by the record's position, rotate/scale about the pivot),
// call the draw virtuals (0xC4/0xC8 with the table entry or the widget's own sub-object), pop the transform.
// lbl_805510D0 is a pool of four float constants in .sdata2 (0.0, 0.5, deg->rad, FLT_EPSILON-like 1.19e-7): it is
// declared with __declspec(section ".sdata2") so that a 16-byte object is still reached with sda21 (li rX,lbl; lfs 0xc(rX)).
// Rule used by the target: "a flag is set when |v| > eps" is written as `!(v > th) && !(v < -th)` with th loaded
// into a block-local float first (the eps load comes BEFORE the operand, once per basic block); inline accessors
// (ScaleOf/PivotOf) are used so that the loads stay in call-argument order.
// NONMATCHING: 99.5% only the callee-saved register numbers of `self` and the position flag (fx) are swapped (r28/r29)
struct IObj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(float a, float b, float c); virtual void v6(); virtual void v7(float a, float b, float c, float d); };
struct IWd { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual int v46(); virtual void v47(void* p, short a); virtual void v48(void* p); virtual short v49(void* p, int z); virtual short v50(void* p); };
struct Pt { short x, y; };
inline float ScaleOf(void* rec) { return *(float*)((char*)rec + 0x18); }
inline Pt PivotOf(void* rec) { return *(Pt*)((char*)rec + 0x1c); }
extern "C" void fn_803C61E4(IWd* self) {
    if (self->v46() != 0) {
        int any;
        void* rec = FLD(self, 0x8, void*);
        int fx = 1, fy = 1, fz = 1;
        { float th = KF(3); if (!((float)FLD(rec, 0x24, short) > th) && !((float)FLD(rec, 0x24, short) < -th)) fz = 0; }
        if (fz == 0) { float th = KF(3); if (!((float)FLD(rec, 0x28, short) > th)) fy = 0; }
        if (fy == 0) { float th = KF(3); if (!((float)FLD(rec, 0x28, short) < -th)) fx = 0; }
        int fs = 1;
        { float th = KF(3); float sc = FLD(rec, 0x18, float); if (!(sc > th) && !(sc < -th)) fs = 0; }
        any = 0;
        if (fx != 0 || fs != 0) any = 1;
        if (any != 0) {
            lbl_8054EB38->v3();
            if (fx != 0) {
                lbl_8054EB38->v5((float)FLD(rec, 0x24, short), (float)FLD(rec, 0x28, short), 0.0f);
            }
            if (fs != 0) {
                lbl_8054EB38->v7((float)PivotOf(rec).x, (float)PivotOf(rec).y, 0.0f, ScaleOf(rec));
            }
        }
        void* tbl = lbl_8054EB28;
        unsigned char idx = FLD(tbl, 0x4, unsigned char);
        void* p27 = FLD((char*)tbl + idx * 4, 0x8, void*);
        p27 = p27 ? p27 : (FLD(self, 0x2c, void*) ? (char*)FLD(self, 0x2c, void*) + 0x10 : (char*)self + 0x18);
        int r4b = 0;
        float th4, f1;
        if (FLD(self, 0x28, int) != 0 || (th4 = KF(3), f1 = FLD(rec, 0x30, float), f1 > th4) || f1 < -th4) r4b = 1;
        if (r4b == 0) {
            self->v48(p27);
        } else {
            unsigned long sub[3];
            sub[0] = 0; sub[1] = 0; sub[2] = 0;
            float f31 = FLD(rec, 0x30, float);
            float f30 = (float)FLD(rec, 0x34, short);
            unsigned char fl = FLD(self, 0x38, unsigned char);
            short r28;
            if (!((fl >> 4) & 1) && (((fl >> 5) & 1) || ((fl >> 7) & 1))) {
                fn_803B30B0(sub, p27);
                p27 = sub;
                r28 = self->v50(p27);
            } else {
                r28 = self->v49(p27, 0);
            }
            short t = (short)(FLD(rec, 0x2a, short) - FLD(rec, 0x28, short));
            int q = fn_80404B4C(FLD(self, 0x28, int), r28, t);
            self->v47(p27, (short)(q - (int)(f30 + (float)(f31 * (float)r28))));
            fn_8039A7C4(sub, 0);
        }
        if (any != 0) {
            lbl_8054EB38->v4();
        }
    }
}
