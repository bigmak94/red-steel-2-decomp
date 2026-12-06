// Magma widget TU (packet D0649, 0x803BAF60-0x803BBDB0): widget class ctor/copy/dtor, child-object
// factories, the colour-stack helper and the quad/frame drawing routines. Speed mode (default "magma" profile).

struct WGT_KID;                                        // 12-byte child object (refs at 4, kind at 8)

// widget (r3 of the ctor): vtables at 0 and 0x14, child pointer at 0x8, flags at 0x18/0x19
struct WGT {
    void* vt0;                                         // 0x00
    char p04[4];                                       // 0x04
    WGT_KID* kid;                                      // 0x08
    char p0c[8];                                       // 0x0c
    void* vt14;                                        // 0x14
    signed long k18 : 8;                               // 0x18 (kind, copied as a word)
    unsigned char a7 : 1;                              // 0x19 bit 7
    unsigned char a6 : 1;                              // 0x19 bit 6
    unsigned char r19 : 6;                             // 0x19 other bits
};

struct WGT_KID {                                       // object made by fn_803BBB7C (kind is a word)
    void* vt;
    long refs;
    long kind;
};
struct WGT_KIDB {                                      // object made by fn_803BBC38 / fn_803BBCF4 (kind is a byte)
    void* vt;
    long refs;
    unsigned char kind;
};

// element of the widget list (r31 in fn_803BB0D0)
struct ITM {
    char p0[0x18];
    float f18;                                         // 0x18
    short s1c;                                         // 0x1c
    short s1e;                                         // 0x1e
    char p20[4];
    short s24;                                         // 0x24
    short s26;                                         // 0x26
    short s28;                                         // 0x28
    short s2a;                                         // 0x2a
    char p2c[4];
    unsigned char u30;                                 // 0x30
    char p31[3];
    long l34;                                          // 0x34
    long a38[4];                                       // 0x38..0x47
    long l48;                                          // 0x48
    signed char c4c;                                   // 0x4c
    signed char c4d;                                   // 0x4d
};

struct PoolHdr {                                       // small object pool (init flag at +8)
    char p[8];
    unsigned char init;
};

// colour stack and render state (lbl_8054EB28)
struct RenderState {
    char p0[0xa4];
    unsigned char sp;                                  // 0xa4
    char pa5[3];
    unsigned long st[12];                              // 0xa8: RGBA colour entries (byte 0 = R)
    unsigned char d8;                                  // 0xd8
    char pd9[3];
    long dc[24];                                       // 0xdc
    float f13c;                                        // 0x13c
    float f140;                                        // 0x140
    char p144[0x48];
    unsigned char f18c;                                // 0x18c
};

// graphics interface (lbl_8054ECE0): virtual slot k is at offset 8 + 4k
struct GxIface {
    virtual void v0(); virtual void v1(); virtual void v2(long); virtual void v3(long, long);
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(long); virtual void v12(); virtual void v13(long);
    virtual void v14(long, float, float, float); virtual void v15(long, void*);
};
// 2D transform interface (lbl_8054EB38)
struct XfIface {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(float, float, float); virtual void v6(); virtual void v7(float, float, float, float);
};
// child object interface (slot 1 = item lookup)
struct KidIf {
    virtual void v0(); virtual void* v1(long);
};
// generic node with a virtual slot 9 (fn_803BB094 / fn_803BB0B4)
struct VNode {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void* v9(void*);
};

extern char lbl_80499E10[], lbl_80499ED0[];            // vtables of the widget class
extern char lbl_80497488[], lbl_8049C9E0[], lbl_80497190[], lbl_80497400[];   // child-object vtables
extern unsigned long lbl_80551420, lbl_80550FC0, lbl_80550FA8;   // class ids
extern void (*lbl_8054DA1C)(void*);                    // Magma delete hook (called through a pointer)
extern void* (*lbl_8054DA18)(unsigned long, long);     // Magma new hook
extern char lbl_80541338[];                            // object returned by fn_803BBB64 / fn_803BBB70
extern PoolHdr lbl_8053F2D8, lbl_8053F428;             // pools of child objects
extern RenderState* lbl_8054EB28;
extern GxIface* lbl_8054ECE0;
extern XfIface* lbl_8054EB38;
extern long lbl_805513C0, lbl_80551070;
extern float lbl_80551088[2];

extern "C" {
void fn_803C7B8C(void*);                               // widget base constructor
void fn_803C811C(void*, void*);                        // widget base copy
void* fn_80400B98(void*);                              // pool allocation
void fn_802A5A10(void* p);                             // operator delete
}

// 0x803BAF60: widget constructor (base, then both vtables, flags cleared: a6 set)
extern "C" WGT* fn_803BAF60(WGT* self) {
    fn_803C7B8C(self);
    self->vt0 = lbl_80499E10;
    self->vt14 = lbl_80499ED0;
    self->a7 = 0;
    self->a6 = 1;
    self->k18 = 0;
    return self;
}

// 0x803BAFD0: scalar deleting destructor of the widget (no base destructor)
extern "C" WGT* fn_803BAFD0(WGT* self, short del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803BB020: copy of the widget flags (base copy, then flag bits 7, 6 and the kind byte)
extern "C" void fn_803BB020(WGT* dst, WGT* src) {
    fn_803C811C(dst, src);
    dst->a7 = src->a7;
    dst->a6 = src->a6;
    dst->k18 = src->k18;
}

// 0x803BB094: forward to the virtual slot 9 of the second argument (args swapped)
extern "C" void* fn_803BB094(void* a, VNode* b) {
    return b->v9(a);
}

// 0x803BB0B0: empty function
extern "C" void fn_803BB0B0() {
}

// 0x803BB0B4: same as fn_803BB094
extern "C" void* fn_803BB0B4(void* a, VNode* b) {
    return b->v9(a);
}

extern "C" void fn_803BB5F4(void* unused, long kind, unsigned char* p0, unsigned char* p1, unsigned char* p2, unsigned char* p3, float x0, float x1, float y0, float y1);
extern "C" void fn_803BB5B0(void* self, long kind, unsigned long* p, float f1, float f2, float f3, float f4);
extern "C" void fn_803BB890(WGT* self, unsigned long* p, float w, float a, float b, float c, float d);
extern "C" unsigned long fn_803BBA48(void* unused, void* col);

// NONMATCHING: 91.8% (0x803BB0D0 draw one widget item: frame, background, borders via GX and 2D interfaces; logic
// verified block by block. Left: the (float)short conversions use the anonymous literal @NNN instead of lbl_80551078 /
// lbl_80551080, float args materialised after the pointer args, and the frame layout of the temporaries)
extern "C" void fn_803BB0D0(WGT* self) {
    ITM* item;
    if (self->kid) item = (ITM*)((KidIf*)self->kid)->v1(lbl_805513C0);
    else item = 0;
    lbl_8054ECE0->v13(lbl_80551070);
    lbl_8054EB38->v3();
    lbl_8054EB38->v5((float)item->s24, (float)item->s28, lbl_80551088[0]);
    float f18 = item->f18;
    if (f18 > lbl_80551088[1] || f18 < -lbl_80551088[1]) {
        lbl_8054EB38->v7((float)item->s1c, (float)item->s1e, lbl_80551088[0], item->f18);
    }
    lbl_8054ECE0->v5();
    float z0 = lbl_80551088[0];
    float x1 = (float)(item->s26 - item->s24);
    float y1 = (float)-(item->s28 - item->s2a);
    float var_f28 = z0;
    if (self->a7) var_f28 = (float)item->u30;
    if (item->c4c != 0 || item->c4d != 0) {
        float fa = z0 + (float)item->c4c;
        float fc = x1 + (float)item->c4c;
        float fb = z0 + (float)item->c4d;
        float fd = y1 + (float)item->c4d;
        if (self->a6) {
            long t = item->l48;
            unsigned long v = fn_803BBA48(self, &t);
            fn_803BB5B0(self, 0x16, &v, fa, fc, fb, fd);
        } else if (self->a7) {
            long t = item->l48;
            unsigned long v = fn_803BBA48(self, &t);
            fn_803BB890(self, &v, var_f28, fa, fc, fb, fd);
        }
    }
    if (self->a6) {
        float var_f27, var_f26, var_f25, var_f24;
        if (self->a7) {
            var_f27 = z0 + var_f28;
            var_f26 = var_f27;
            var_f25 = x1 - var_f28;
            var_f24 = y1 - var_f28;
        } else {
            var_f27 = z0;
            var_f26 = z0;
            var_f25 = x1;
            var_f24 = y1;
        }
        long sp[4];
        sp[0] = -1; sp[1] = -1; sp[2] = -1; sp[3] = -1;
        for (int i = 0; i < 4; i++) {
            long t = *(long*)((char*)item + 0x38 + i * 4);
            sp[i] = fn_803BBA48(self, &t);
        }
        long rv[4] = {sp[3], sp[2], sp[1], sp[0]};
        fn_803BB5F4(self, (long)self->k18, (unsigned char*)&rv[3], (unsigned char*)&rv[2], (unsigned char*)&rv[1], (unsigned char*)&rv[0], var_f27, var_f25, var_f26, var_f24);
    }
    if (self->a7) {
        long t = item->l34;
        unsigned long v = fn_803BBA48(self, &t);
        fn_803BB890(self, &v, var_f28, z0, x1, z0, y1);
    }
    lbl_8054ECE0->v6();
    lbl_8054EB38->v4();
}

// 0x803BB584: class id test (ids 0x80551420, 0x80550FC0, 0x80550FA8), returns this or 0
extern "C" void* fn_803BB584(void* self, unsigned long id) {
    if (id == lbl_80551420) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// 0x803BB5B0: draws a quad with one colour word (4 copies of *p)
extern "C" void fn_803BB5B0(void* self, long kind, unsigned long* p, float f1, float f2, float f3, float f4) {
    unsigned long q[4];
    q[0] = *p; q[1] = *p; q[2] = *p; q[3] = *p;
    fn_803BB5F4(self, kind, (unsigned char*)&q[3], (unsigned char*)&q[2], (unsigned char*)&q[1], (unsigned char*)&q[0], f1, f2, f3, f4);
}

// 0x803BB5F4: quad with four vertex colours (flags p0..p3 select the draw, the z value comes from the render state)
// NONMATCHING: 94% (argument-register copies and the z-select branch layout)
extern "C" void fn_803BB5F4(void* unused, long kind, unsigned char* p0, unsigned char* p1, unsigned char* p2, unsigned char* p3, float x0, float x1, float y0, float y1) {
    if (*p0 || *p1 || *p2 || *p3 || lbl_8054EB28->f18c) {
        lbl_8054ECE0->v3(kind, 0);
        lbl_8054ECE0->v2(lbl_8054EB28->dc[lbl_8054EB28->d8]);
        long idx = lbl_8054EB28->dc[lbl_8054EB28->d8];
        float z;
        if (idx == 0) z = lbl_8054EB28->f13c;
        else if (idx == 1) z = lbl_8054EB28->f13c;
        else z = lbl_8054EB28->f140;
        lbl_8054ECE0->v11(0);
        lbl_8054ECE0->v14(0, x0, y0, z);
        lbl_8054ECE0->v14(1, x1, y0, z);
        lbl_8054ECE0->v14(2, x1, y1, z);
        lbl_8054ECE0->v14(3, x0, y1, z);
        lbl_8054ECE0->v15(0, p0);
        lbl_8054ECE0->v15(1, p1);
        lbl_8054ECE0->v15(2, p2);
        lbl_8054ECE0->v15(3, p3);
        lbl_8054ECE0->v12();
    }
}

// 0x803BB890: four border quads around a rectangle of width w (each with the same colour word)
// NONMATCHING: 78% float argument scheduling (the float args are copied before the pointer args in the target)
extern "C" void fn_803BB890(WGT* self, unsigned long* p, float w, float a, float b, float c, float d) {
    unsigned long aq[4], bq[4], cq[4], dq[4];
    float cw = c + w;
    unsigned long v = *p;
    long kind = self->k18;
    aq[3] = v; aq[2] = v; aq[1] = v; aq[0] = v;
    fn_803BB5F4(self, kind, (unsigned char*)&aq[0], (unsigned char*)&aq[1], (unsigned char*)&aq[2], (unsigned char*)&aq[3], a, b, c, cw);
    float x0 = b - w;
    float y1 = c + w;
    float y0 = d - w;
    v = *p;
    kind = self->k18;
    bq[3] = v; bq[2] = v; bq[1] = v; bq[0] = v;
    fn_803BB5F4(self, kind, (unsigned char*)&bq[0], (unsigned char*)&bq[1], (unsigned char*)&bq[2], (unsigned char*)&bq[3], x0, b, y1, y0);
    v = *p;
    kind = self->k18;
    cq[3] = v; cq[2] = v; cq[1] = v; cq[0] = v;
    fn_803BB5F4(self, kind, (unsigned char*)&cq[0], (unsigned char*)&cq[1], (unsigned char*)&cq[2], (unsigned char*)&cq[3], a, b, d - w, d);
    v = *p;
    kind = self->k18;
    dq[3] = v; dq[2] = v; dq[1] = v; dq[0] = v;
    fn_803BB5F4(self, kind, (unsigned char*)&dq[0], (unsigned char*)&dq[1], (unsigned char*)&dq[2], (unsigned char*)&dq[3], a, a + w, d - w, c + w);
}

// 0x803BBA48: push a colour: duplicate the top entry, modulate it by the colour (per byte, /255), pop it and return it
// NONMATCHING: 91.9% register allocation of the modulate loop and the copy address order
extern "C" unsigned long fn_803BBA48(void* unused, void* col) {
    unsigned char* in = (unsigned char*)col;
    RenderState* g = lbl_8054EB28;
    g->sp++;
    unsigned char s = g->sp;
    g->st[s] = g->st[s - 1];
    RenderState* h = lbl_8054EB28;
    unsigned char* e = (unsigned char*)&h->st[h->sp];
    unsigned long m;
    m = (unsigned long)e[3] * in[3];
    e[3] = (unsigned char)(m / 255);
    m = (unsigned long)e[2] * in[2];
    e[2] = (unsigned char)(m / 255);
    m = (unsigned long)e[1] * in[1];
    e[1] = (unsigned char)(m / 255);
    m = (unsigned long)e[0] * in[0];
    e[0] = (unsigned char)(m / 255);
    unsigned long r = h->st[h->sp];
    h->sp--;
    return r;
}

// 0x803BBB20: deleting destructor of a plain buffer (operator delete when del > 0)
extern "C" void* fn_803BBB20(void* p, short del) {
    if (p && del > 0) fn_802A5A10(p);
    return p;
}

// 0x803BBB64: address of the static object lbl_80541338
extern "C" void* fn_803BBB64() {
    return lbl_80541338;
}

// 0x803BBB70: same as fn_803BBB64
extern "C" void* fn_803BBB70() {
    return lbl_80541338;
}

// 0x803BBB7C: creates the child object (pool or new) into *out, kind = the other widget's kind word
extern "C" void fn_803BBB7C(WGT_KID** out, WGT* src) {
    WGT_KID* o;
    if (lbl_8053F2D8.init) o = (WGT_KID*)fn_80400B98(&lbl_8053F2D8);
    else o = (WGT_KID*)lbl_8054DA18(12, 0);
    if (o) {
        long kind = (long)src->k18;
        o->vt = lbl_80497488;
        o->refs = 0;
        o->vt = lbl_8049C9E0;
        o->vt = lbl_80497190;
        o->kind = kind;
    }
    *out = o;
    if (o) o->refs = o->refs + 1;
}

// 0x803BBC38: creates the child object from bit 7 of the other widget's flags byte
extern "C" void fn_803BBC38(WGT_KID** out, WGT* src) {
    WGT_KIDB* o;
    if (lbl_8053F428.init) o = (WGT_KIDB*)fn_80400B98(&lbl_8053F428);
    else o = (WGT_KIDB*)lbl_8054DA18(12, 0);
    if (o) {
        unsigned char kind = src->a7;
        o->vt = lbl_80497488;
        o->refs = 0;
        o->vt = lbl_8049C9E0;
        o->vt = lbl_80497400;
        o->kind = kind;
    }
    *out = (WGT_KID*)o;
    if (o) o->refs = o->refs + 1;
}

// 0x803BBCF4: as fn_803BBC38 with bit 6 of the flags byte
extern "C" void fn_803BBCF4(WGT_KID** out, WGT* src) {
    WGT_KIDB* o;
    if (lbl_8053F428.init) o = (WGT_KIDB*)fn_80400B98(&lbl_8053F428);
    else o = (WGT_KIDB*)lbl_8054DA18(12, 0);
    if (o) {
        unsigned char kind = src->a6;
        o->vt = lbl_80497488;
        o->refs = 0;
        o->vt = lbl_8049C9E0;
        o->vt = lbl_80497400;
        o->kind = kind;
    }
    *out = (WGT_KID*)o;
    if (o) o->refs = o->refs + 1;
}
