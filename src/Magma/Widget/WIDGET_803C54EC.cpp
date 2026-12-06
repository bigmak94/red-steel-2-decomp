// Magma widget TU (packet D0658, 0x803C54EC-0x803C66A8). Speed mode = default "magma" profile (no extra header).
// Widget record (offsets from the asm): vtable at 0, a sub-object at 0x18 (base-copied by fn_803B3084/30B0),
// bit flags in the byte at 0x38, three shorts at 0x3a/0x3c/0x3e (set to -1 by the constructors).

#define FLD(p, off, T) (*(T*)((char*)(p) + (off)))
#define VCALL(obj, byteoff) (*(void**)((char*)*(void**)(obj) + (byteoff)))   // virtual slot (offset 8 + 4n)
typedef void (*VF2)(void*, void*);
struct WTop { unsigned char top : 1, rest : 7; };
struct WFlags { unsigned char f7 : 1, f6 : 1, f5 : 1, f4 : 1, f3 : 1, rest : 3; };   // first field = MSB
struct IVB { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(void* p, void* a, void* b); };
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
void* fn_803EA060(void* arg);                      // allocation/lookup helper (returns a pointer)
void fn_803C5BD0(void* self, long a, long b);      // widget reset (shared tail)
void fn_803C58AC(void* self, void* arg);
void fn_803C58CC(void* self, void* arg);
}
extern void (*lbl_8054DA1C)(void*);                // Magma delete hook
extern char lbl_8049A4B0[], lbl_8049A5A0[];        // vtables of the widget class
extern unsigned char lbl_80551328, lbl_80551329, lbl_8055132A, lbl_8055132B;   // flag defaults
extern unsigned long lbl_80551338, lbl_8055133C;   // word defaults (copied to 0x24 / 0x28)
extern unsigned long lbl_80551050;                 // class id
extern void* lbl_8054ECB0;
extern void* lbl_8054EB28;                         // allocator argument
extern char lbl_80541E78[];                        // widget registry

// ---- 0x803C54EC: class id getter
extern "C" unsigned long fn_803C54EC() { return lbl_80551050; }

// ---- 0x803C54F4: constructor (base, vtables, defaults, sub-object from arg, two default words)
// NONMATCHING: 89.6% the zero/flag stores are scheduled in another order (register choice for the zero and flag temporaries)
extern "C" void* fn_803C54F4(void* self, void* arg) {
    fn_803C7B8C(self);
    *(void**)self = lbl_8049A4B0;
    FLD(self, 0x14, void*) = lbl_8049A5A0;
    ((unsigned long*)self)[6] = 0;
    FLD(self, 0x1c, unsigned long) = 0;
    FLD(self, 0x20, unsigned long) = 0;
    WFlags fl = FLD(self, 0x38, WFlags);
    fl.f7 = lbl_80551328;
    fl.f6 = lbl_80551329;
    fl.f5 = lbl_8055132A;
    fl.f4 = lbl_8055132B;
    fl.f3 = 1;
    FLD(self, 0x38, WFlags) = fl;
    FLD(self, 0x3a, short) = -1;
    FLD(self, 0x3c, short) = -1;
    FLD(self, 0x3e, short) = -1;
    FLD(self, 0x2c, unsigned long) = 0;
    FLD(self, 0x30, unsigned long) = 0;
    FLD(self, 0x34, unsigned long) = 0;
    fn_803B3084((char*)self + 0x18, arg);
    FLD(self, 0x24, unsigned long) = lbl_80551338;
    FLD(self, 0x28, unsigned long) = lbl_8055133C;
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
extern "C" void fn_803C57D4(void* self) {
    FLD(self, 0x2c, void*) = fn_803EA060(lbl_8054ECB0);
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
// NONMATCHING: 86.2% the sub-object address is computed once (addi) and reused for the stores; the original stores at +0x30 directly
extern "C" void fn_803C5860(void* self, void* src, long flag) {
    ((unsigned long*)self)[12] = ((unsigned long*)src)[0];
    FLD(self, 0x34, unsigned long) = FLD(src, 4, unsigned long);
    if (flag == 0) return;
    ((IVF*)self)->v41((char*)self + 0x30);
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
// NONMATCHING: 89.5% same logic, the original loads the rectangle words in a different order (register allocation of the locals)
extern "C" void fn_803C58D0(void* self, short* out, void* arg) {
    void* other = arg;
    if (arg == 0) other = FLD(self, 0x8, void*);
    short A[4];
    A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 0;
    ((IVC*)self)->v51(A, other);
    out[1] = (short)(FLD(other, 0x26, short) - FLD(other, 0x24, short));
    out[3] = (short)(FLD(other, 0x2a, short) - FLD(other, 0x28, short));
    short B[2];
    B[0] = 0; B[1] = 0;
    ((IVC*)other)->v18(B);
    short nx0, nx1, ny0, ny1;
    long mx = FLD(self, 0x24, long);
    if (mx == 1) {
        short W = (short)(out[1] - out[0]);
        int D = (short)(A[1] - A[0]) - W;
        int H = D / 2;
        nx0 = (short)(B[0] + (short)(out[0] - H));
        nx1 = (short)(B[0] + out[1] + H);
    } else if (mx == 2) {
        short W = (short)(out[1] - out[0]);
        int D = (short)(A[1] - A[0]) - W;
        nx0 = (short)(B[0] + (short)(out[0] - D));
        nx1 = (short)(out[1] + B[0]);
    } else {
        short W = (short)(out[1] - out[0]);
        int D = (short)(A[1] - A[0]) - W;
        nx0 = (short)(out[0] + B[0]);
        nx1 = (short)(B[0] + out[1] + D);
    }
    long my = FLD(self, 0x28, long);
    if (my == 1) {
        short W2 = (short)(out[3] - out[2]);
        int D2 = (short)(A[3] - A[2]) - W2;
        int H2 = D2 / 2;
        ny0 = (short)(B[1] + (short)(out[2] - H2));
        ny1 = (short)(B[1] + out[3] + H2);
    } else if (my == 2) {
        short W2 = (short)(out[3] - out[2]);
        int D2 = (short)(A[3] - A[2]) - W2;
        ny0 = (short)(B[1] + (short)(out[2] - D2));
        ny1 = (short)(out[3] + B[1]);
    } else {
        short W2 = (short)(out[3] - out[2]);
        int D2 = (short)(A[3] - A[2]) - W2;
        ny0 = (short)(B[1] + out[2]);
        ny1 = (short)(B[1] + out[3] + D2);
    }
    out[0] = nx0;
    out[1] = nx1;
    out[2] = ny0;
    out[3] = ny1;
}
// ---- 0x803C5BBC: two shorts (+0x24, +0x28) copied to the output array
extern "C" void fn_803C5BBC(void* self, void* out) {
    FLD(out, 0, short) = FLD(self, 0x24, short);
    FLD(out, 2, short) = FLD(self, 0x28, short);
}

// ---- 0x803C60C8: rotate the point (*px, *py) about (cx, cy) by ang (radians, float sin/cos)
// NONMATCHING: 98.9% register numbering of the float temporaries differs (products kept separate to avoid fmsubs/fmadds)
extern "C" double sin(double);
extern "C" double cos(double);
extern "C" void fn_803C60C8(void* ctx, float* px, float* py, float ang, float cx, float cy) {
    float dy, dx;
    dx = *px - cx;
    dy = *py - cy;
    float s1 = (float)sin(ang);
    float c1 = (float)cos(ang);
    float t1 = dx * c1;
    float t2 = dy * s1;
    *px = cx + (t1 - t2);
    float c2 = (float)cos(ang);
    float s2 = (float)sin(ang);
    float t3 = dx * s2;
    float t4 = dy * c2;
    *py = cy + (t3 + t4);
}

// ---- 0x803C6620: dispatch through the table entry selected by byte 4 of the table (virtual slot 0xB8)
// NONMATCHING: 88.7% the original copies the second argument into r8 before the table lookup and keeps the third argument in r7 (unused here)
extern "C" void fn_803C6620(void* self, void* a, void* b) {
    void* a8 = a;
    unsigned char* t = (unsigned char*)lbl_8054EB28;
    unsigned char idx = t[4];
    char* e = (char*)t + idx * 4;
    void* p = FLD(e, 0x8, void*);
    if (p) {
        ((IVB*)self)->v44(p, a8, FLD(e, 0x38, void*));
        return;
    }
    void* q = FLD(self, 0x2c, void*);
    if (q) q = (char*)q + 0x10;
    else q = (char*)self + 0x18;
    ((IVB*)self)->v44(q, a8, (char*)self + 0x3a);
}

// ---- 0x803C668C: clear +0x30/+0x34/+0x2c and reset with (0, 1)
extern "C" void fn_803C668C(void* self) {
    FLD(self, 0x30, unsigned long) = 0;
    FLD(self, 0x34, unsigned long) = 0;
    FLD(self, 0x2c, unsigned long) = 0;
    fn_803C5BD0(self, 0, 1);
}

