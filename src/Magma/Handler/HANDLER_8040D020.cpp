// Magma handler packet D0757 (0x8040D020-0x8040D61C, speed mode = default "magma" profile, no include).
// HNode: 0x1C-byte handler node (two vtables: primary at 0, secondary at 0x14; float at 0x18; two shorts at 0x1C/0x1E).

struct HNode {
    void* vptr0;
    unsigned long f4;
    unsigned long f8;          // flags word (bits 0x20/0x40/0x80 select the overridden fields of a Mod)
    void* f0c;
    unsigned long f10;
    void* vptr14;
    float f18;
    short s1c;
    short s1e;
};

struct Vec2s { short x, y; };

struct Mod {                   // 0x14-byte modifier: scale/weight, mode, two HNodes, override mask
    float f0;
    long f4;                   // mode: 0 = none, 1 = linear, n >= 2 = curve table row n
    HNode* base;               // +8
    HNode* other;              // +0xC
    unsigned long mask;        // +0x10
};

struct Curve {                 // global table lbl_8054EDE0: count at +4, rows of float* from +8
    long a0;
    long n;
    float* rows[8];
};

struct VDisp28 {               // dispatch helper: virtual slot 28 = offset 0x78 (2 header words)
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(void* a);
};

struct RefObj {                // 0xC-byte ref-counted object made by fn_8040D564
    void* vptr;
    long rc;
    float f8;
};

extern "C" {
void fn_8040F43C(void* self);                       // handler node base constructor (D0761)
void fn_8040F4A8(void* self);                       // base init (D0761)
void fn_8040F4BC(void* dst, void* src);             // base copy (D0761)
void fn_8040F4D0(void* dst, void* src);             // base copy (D0761)
short fn_8040A0D4(void* tbl, short base, short other, void* mod);
void* fn_80400B98(void* gl);                        // singleton accessor
void fn_802A5A10(void* p);                          // operator delete
unsigned long fn_802A61DC(float f);                 // float -> unsigned (cvt helper)
double sin(double);
double cos(double);
void fn_8040D138(HNode* self, Vec2s* p, float a);
}

extern void* (*lbl_8054DA18)(unsigned long, long);  // Magma new hook (size, flags)
extern Curve* lbl_8054EDE0;
extern void* lbl_80551420;
extern char lbl_8049EED8[], lbl_8049EF50[], lbl_80497488[], lbl_8049C9E0[], lbl_80497128[], lbl_8054B940[];
extern unsigned char lbl_8053F2A0[0x1c];
extern float lbl_805513E8;                          // float table: 0, pi/180, 0.5, 0 (use ((float*)&lbl)[i])
extern short lbl_8054EFA8[4];

extern "C" void* fn_8040D020() { return lbl_80551420; }

// 0x8040D028: constructor of the handler node
extern "C" void fn_8040D084(HNode* self);
extern "C" HNode* fn_8040D028(HNode* self) {
    fn_8040F43C(self);
    self->vptr0 = lbl_8049EED8;
    self->vptr14 = lbl_8049EF50;
    self->s1c = 0;
    self->s1e = 0;
    fn_8040D084(self);
    return self;
}

// 0x8040D084: default position fields
extern "C" void fn_8040D084(HNode* self) {
    self->f18 = lbl_805513E8;
    self->s1c = lbl_8054EFA8[0];
    short* q = lbl_8054EFA8;
    self->s1e = q[1];
}

// 0x8040D0A4: init without the base constructor
extern "C" void fn_8040D0A4(HNode* self) {
    fn_8040F4A8(self);
    self->f18 = lbl_805513E8;
    self->s1c = lbl_8054EFA8[0];
    short* q = lbl_8054EFA8;
    self->s1e = q[1];
}

#pragma dont_inline on
// NONMATCHING: 94.7% register allocation of dx/dy/sin/cos temporaries and frame layout; logic verified
// 0x8040D138: rotate point p about the pivot (self->s1c, self->s1e) by angle a (radians)
extern "C" void fn_8040D138(HNode* self, Vec2s* p, float a) {
    short px = self->s1c;
    float dx = (float)(int)(p->x - px);
    float dy = (float)(int)(p->y - self->s1e);
    float sa = sin(a);
    float ca = cos(a);
    float t1 = dx * ca;
    float t2 = dy * sa;
    float x = t1 - t2;
    float ca2 = cos(a);
    float sa2 = sin(a);
    float t3 = dx * sa2;
    float t4 = dy * ca2;
    float y = t3 + t4;
    int ix = (int)(x > 0.0f ? x + ((float*)&lbl_805513E8)[2] : x - ((float*)&lbl_805513E8)[2]);
    int iy = (int)(y > 0.0f ? y + ((float*)&lbl_805513E8)[2] : y - ((float*)&lbl_805513E8)[2]);
    p->x = (short)(ix + px);
    p->y = (short)(iy + self->s1e);
}

#pragma dont_inline off

// 0x8040D0EC: rotate by +f18 degrees (tail call)
extern "C" void fn_8040D0EC(HNode* self, Vec2s* p) {
    if (self->f18 != 0.0f) fn_8040D138(self, p, ((float*)&lbl_805513E8)[1] * self->f18);
}

// 0x8040D110: rotate by -f18 degrees (tail call)
extern "C" void fn_8040D110(HNode* self, Vec2s* p) {
    if (self->f18 != 0.0f) fn_8040D138(self, p, ((float*)&lbl_805513E8)[1] * -self->f18);
}

// 0x8040D2EC / 0x8040D308: dispatch through slot 28 of the second argument
extern "C" void fn_8040D2EC(void* a, void* b) { ((VDisp28*)b)->v28(a); }
extern "C" void fn_8040D308(void* a, void* b) { ((VDisp28*)b)->v28(a); }

// 0x8040D324: copy the position fields of a handler node
extern "C" void fn_8040D324(HNode* dst, HNode* src) {
    fn_8040F4BC(dst, src);
    dst->f18 = src->f18;
    dst->s1c = src->s1c;
    dst->s1e = src->s1e;
}

// NONMATCHING: 98.4% register assignment of the other/base pointers (logic exact)
// 0x8040D374: apply the modifier to dst (each field only where its mask bit is clear)
extern "C" void fn_8040D374(HNode* dst, Mod* m) {
    fn_8040F4D0(dst, m);
    HNode* base = m->base;
    HNode* other = m->other;
    unsigned long oflags = other->f8;
    if (~m->mask & 0x20) {
        float of = other->f18;
        float f31 = base->f18;
        if (oflags & 0x20) {
            Curve* t = lbl_8054EDE0;
            if (m->f4 == 0) {
            } else {
                float f30 = of - f31;
                if (m->f4 == 1) {
                    float prod = f30 * m->f0;
                    f31 = f31 + prod;
                } else {
                    long n = t->n;
                    unsigned long idx = fn_802A61DC(m->f0 * (float)(unsigned long)(n - 1));
                    float prod = f30 * t->rows[m->f4][idx];
                    f31 = f31 + prod;
                }
            }
        }
        dst->f18 = f31;
    }
    if (~m->mask & 0x40) {
        short ob = other->s1c;
        short bb = base->s1c;
        short v;
        if (oflags & 0x40) v = fn_8040A0D4(lbl_8054EDE0, bb, ob, m);
        else v = bb;
        dst->s1c = v;
    }
    if (~m->mask & 0x80) {
        short ob = other->s1e;
        short bb = base->s1e;
        short v;
        if (oflags & 0x80) v = fn_8040A0D4(lbl_8054EDE0, bb, ob, m);
        else v = bb;
        dst->s1e = v;
    }
}

// 0x8040D508: deleting destructor (no body): operator delete when del > 0
extern "C" void* fn_8040D508(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x8040D54C / 0x8040D558: address of the global table
extern "C" void* fn_8040D54C() { return lbl_8054B940; }
extern "C" void* fn_8040D558() { return lbl_8054B940; }

// 0x8040D564: get (singleton or new) ref-counted object into *out
extern "C" void fn_8040D564(void** out, HNode* src) {
    RefObj* p;
    if (lbl_8053F2A0[8]) p = (RefObj*)fn_80400B98(lbl_8053F2A0);
    else p = (RefObj*)lbl_8054DA18(0xc, 0);
    if (p) {
        p->vptr = lbl_80497488;
        p->rc = 0;
        p->vptr = lbl_8049C9E0;
        p->vptr = lbl_80497128;
        p->f8 = src->f18;
    }
    *out = p;
    if (p) p->rc = p->rc + 1;
}
