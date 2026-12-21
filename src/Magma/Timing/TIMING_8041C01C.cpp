// Magma timing object (packet D0788, speed mode = default "magma" profile, no extra header).
// Layout of the timing object: vptr 0x0, node pointer 0x8 (Node*), nine sub-objects at
// 0x14 0x30 0x48 0x60 0x78 0x90 0xAC 0xC8 0xE4 (getter index 0..8), flags 0x100 and 0x101.
// Virtual slots (slot = (offset - 8) / 4): Sub v7 0x24, v9 0x2c, v11 0x34.

struct Rect { short x0, x1, y0, y1; };          // rect at 0x0 (x0 x1 y0 y1), as in the node rect at 0x24
struct Pt { short x, y; };                      // two shorts returned in r3
struct Fl4 { float a, b, c, d; };

// Ctx: the 12-byte scratch record of the timing draw path (shorts 0..6, flag bytes 8..0xA).
struct Ctx { short x0, x1, y0, y1; unsigned char f8, f9, fA; };

struct Node {                                   // 0x8 of the timing object
    char p0[0x10];
    long u10;                                   // colour word (bytes = RGBA multipliers)
    char p14[4];
    float f18;
    short s1c, s1e;
    char p20[4];
    Rect rc;                                    // 0x24..0x2a
};

struct Sub {                                    // sub-objects of the timing object
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(void* a);
    virtual void v8();
    virtual void v9(void* a);
    virtual void v10();
    virtual long v11(void* a);
    char p4[0xD];
    unsigned char b11;
    char p12[2];
    long w14;
};

struct Timing {
    void* vptr;
    char p4[4];
    Node* node8;
    char p0c[0xF4];
    unsigned char f100, f101;
};

struct Render {                                 // lbl_8054EB38
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(float x, float y, float z);
    virtual void v6();
    virtual void v7(float x, float y, float z);
};

struct Gx {                                     // lbl_8054ECE0
    virtual void v0(); virtual void v1();
    virtual void v2(unsigned long a);
    virtual void v3(long a, long b);
    virtual void v4(long a, long b);
    virtual void v5();
    virtual void v6();
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(long a);
    virtual void v12();
    virtual void v13(void* a);
    virtual void v14(long i, float x, float y, float z);
    virtual void v15(long i, void* c);
    virtual void v16(long i, float x, float y);
};

extern "C" {
void fn_803C7B8C(void* self);
void fn_803C8180(void* self, void* arg);
void fn_803C811C(void* self, void* arg);
void fn_8041A858(void* sub);
void fn_8041B04C(void* sub);
void fn_8041B174(void* sub, long i);
long fn_8041A908(void* sub);
long fn_8041B0D8(void* sub);
long fn_8041B0E8(void* sub);
long fn_8041B104(void* sub);
unsigned char fn_8041B120(void* sub);
unsigned char fn_8041B13C(void* sub);
unsigned char fn_8041B158(void* sub);
Fl4* fn_803CE74C(long id);
Pt fn_803CE778(long id);
void fn_803B6824(Rect* r, short dx, short dy);
void fn_802A5A10(void* p);
void* fn_8041C6B0(Timing* self, unsigned long i);
void* fn_8041C720(Timing* self, unsigned long i);
void fn_8041C790(Timing* self, Ctx* out);
void fn_8041CA30(Timing* self, Sub* sub, Ctx* out);
void fn_8041CBB8(Timing* self, Sub* sub, Node* node, Ctx* out);
void fn_8041CD30(Timing* self, Sub* sub, Node* node, Ctx* out);
void fn_8041CEDC(Timing* self, Sub* sub, Node* node, Ctx* out);
void fn_8041CFE4(Timing* self, Sub* sub, Rect* rect, Ctx* out);
void fn_8041D164(Timing* self, Sub* sub, Rect* rect, long mode, Ctx* out);
Pt fn_8041D9E8(void* self, Sub* sub, Ctx* out);
}

extern char lbl_804A06C8[];                     // Timing vtable
extern char lbl_8054CE98[];                     // class descriptor (address only)
extern Render* lbl_8054EB38;
extern Gx* lbl_8054ECE0;
extern unsigned char* lbl_8054EB28;             // colour stack / render state
extern float lbl_80551490[2];                   // {0.0f, FLT_EPSILON}
extern void* lbl_80551480;                      // word constant (address of a table)

static inline Sub* SUB(void* s, long off) { return (Sub*)((char*)s + off); }

// 0x8041C01C: constructor of the timing object
struct TimingInit {
    void* vptr; char p4[0x10];
    char s14[0x1C]; char s30[0x18]; char s48[0x18]; char s60[0x18]; char s78[0x18];
    char s90[0x1C]; char sAC[0x1C]; char sC8[0x1C]; char sE4[0x1C];
    unsigned char f100, f101;
};
extern "C" Timing* fn_8041C01C(Timing* self) {
    TimingInit* t = (TimingInit*)self;
    fn_803C7B8C(self);
    t->vptr = lbl_804A06C8;
    fn_8041A858(t->s14);
    fn_8041B04C(t->s30);
    fn_8041B04C(t->s48);
    fn_8041B04C(t->s60);
    fn_8041B04C(t->s78);
    fn_8041A858(t->s90);
    fn_8041A858(t->sAC);
    fn_8041A858(t->sC8);
    fn_8041A858(t->sE4);
    t->f100 = 0;
    t->f101 = 0;
    fn_8041B174(t->s14, 0);
    fn_8041B174(t->s30, 1);
    fn_8041B174(t->s48, 2);
    fn_8041B174(t->s60, 3);
    fn_8041B174(t->s78, 4);
    fn_8041B174(t->s90, 5);
    fn_8041B174(t->sAC, 6);
    fn_8041B174(t->sC8, 7);
    fn_8041B174(t->sE4, 8);
    return self;
}

// 0x8041C118: forward a value to the nine sub-objects
extern "C" void fn_8041C118(Timing* self, void* arg) {
    fn_803C8180(self, arg);
    SUB(self, 0x14)->v9(arg);
    SUB(self, 0x30)->v9(arg);
    SUB(self, 0x48)->v9(arg);
    SUB(self, 0x60)->v9(arg);
    SUB(self, 0x78)->v9(arg);
    SUB(self, 0x90)->v9(arg);
    SUB(self, 0xAC)->v9(arg);
    SUB(self, 0xC8)->v9(arg);
    SUB(self, 0xE4)->v9(arg);
}

// 0x8041C228: copy the state of another timing object
extern "C" void fn_8041C228(Timing* self, Timing* arg) {
    fn_803C811C(self, arg);
    SUB(self, 0x14)->v7(fn_8041C6B0(arg, 0));
    SUB(self, 0x30)->v7(fn_8041C6B0(arg, 1));
    SUB(self, 0x48)->v7(fn_8041C6B0(arg, 2));
    SUB(self, 0x60)->v7(fn_8041C6B0(arg, 3));
    SUB(self, 0x78)->v7(fn_8041C6B0(arg, 4));
    SUB(self, 0x90)->v7(fn_8041C6B0(arg, 5));
    SUB(self, 0xAC)->v7(fn_8041C6B0(arg, 6));
    SUB(self, 0xC8)->v7(fn_8041C6B0(arg, 7));
    SUB(self, 0xE4)->v7(fn_8041C6B0(arg, 8));
    self->f100 = arg->f100;
    self->f101 = arg->f101;
}

// 0x8041C3B4 / 0x8041C3D0: tail call of virtual 11 of the second argument
extern "C" long fn_8041C3B4(void* a, Sub* b) { return b->v11(a); }
extern "C" long fn_8041C3D0(void* a, Sub* b) { return b->v11(a); }

// 0x8041C3EC: draw the timing object (render state, colour stack, nine sub-objects)
// NONMATCHING: 97% the (float) conversion constant is an anonymous pooled literal (lfd @209) not lbl_80551488
struct ByteBits { unsigned char a : 4; unsigned char x : 1; unsigned char y : 1; unsigned char z : 2; };
extern "C" void fn_8041C3EC(Timing* self) {
    Node* node = self->node8;
    lbl_8054EB38->v3();
    lbl_8054EB38->v5((float)node->rc.x0, (float)node->rc.y0, lbl_80551490[0]);
    float c = lbl_80551490[1];
    if (node->f18 > c || node->f18 < -c) {
        lbl_8054EB38->v7((float)node->s1c, (float)node->s1e, lbl_80551490[0]);
    }
    unsigned char* g = lbl_8054EB28;
    unsigned char cnt0 = g[0xA4];
    g[0xA4] = cnt0 + 1;
    unsigned char cnt1 = g[0xA4];
    unsigned long prev = *(unsigned long*)(g + 0xA8 + (cnt1 - 1) * 4);
    *(unsigned long*)(g + 0xA8 + cnt1 * 4) = prev;
    unsigned long u = (unsigned long)self->node8->u10;
    unsigned char* nb = (unsigned char*)&u;
    unsigned char* col = lbl_8054EB28 + 0xA8 + lbl_8054EB28[0xA4] * 4;
    col[3] = (unsigned char)(((unsigned long)col[3] * nb[3]) / 255);
    col[2] = (unsigned char)(((unsigned long)col[2] * nb[2]) / 255);
    col[1] = (unsigned char)(((unsigned long)col[1] * nb[1]) / 255);
    col[0] = (unsigned char)(((unsigned long)col[0] * nb[0]) / 255);
    lbl_8054ECE0->v13(lbl_80551480);
    Ctx r;
    r.x0 = 0; r.x1 = 0; r.y0 = 0; r.y1 = 0;
    fn_8041C790(self, &r);
    for (long i = 0; i <= 8; i++) {
        Sub* sub = (Sub*)fn_8041C720(self, i);
        fn_8041CA30(self, sub, &r);
        if (((ByteBits*)&sub->b11)->x) {
            fn_8041CBB8(self, sub, node, &r);
        } else if (((ByteBits*)&sub->b11)->y) {
            fn_8041CD30(self, sub, node, &r);
        } else {
            fn_8041CEDC(self, sub, node, &r);
        }
    }
    lbl_8054EB28[0xA4] = lbl_8054EB28[0xA4] - 1;
    lbl_8054EB38->v4();
}

// 0x8041C6B0: sub-object getter (switch over 0..8)
extern "C" void* fn_8041C6B0(Timing* self, unsigned long i) {
    char* p = (char*)self;
    switch (i) {
    case 0: return p + 0x14;
    case 1: return p + 0x30;
    case 2: return p + 0x48;
    case 3: return p + 0x60;
    case 4: return p + 0x78;
    case 5: return p + 0x90;
    case 6: return p + 0xAC;
    case 7: return p + 0xC8;
    case 8: return p + 0xE4;
    }
    return 0;
}

// 0x8041C720: same sub-object getter (second copy)
extern "C" void* fn_8041C720(Timing* self, unsigned long i) {
    char* p = (char*)self;
    switch (i) {
    case 0: return p + 0x14;
    case 1: return p + 0x30;
    case 2: return p + 0x48;
    case 3: return p + 0x60;
    case 4: return p + 0x78;
    case 5: return p + 0x90;
    case 6: return p + 0xAC;
    case 7: return p + 0xC8;
    case 8: return p + 0xE4;
    }
    return 0;
}

// 0x8041C790: bounding box of the nine sub-objects into out
extern "C" void fn_8041C790(Timing* self, Ctx* out) {
    Pt p30, p60, p48, p78, pAC, pC8, p90, pE4;
    fn_8041CA30(self, SUB(self, 0x30), out);
    p30 = fn_8041D9E8(self, (Sub*)((char*)self + 0x30), out);
    fn_8041CA30(self, SUB(self, 0x60), out);
    p60 = fn_8041D9E8(self, (Sub*)((char*)self + 0x60), out);
    fn_8041CA30(self, SUB(self, 0x48), out);
    p48 = fn_8041D9E8(self, (Sub*)((char*)self + 0x48), out);
    fn_8041CA30(self, SUB(self, 0x78), out);
    p78 = fn_8041D9E8(self, (Sub*)((char*)self + 0x78), out);
    fn_8041CA30(self, SUB(self, 0xAC), out);
    pAC = fn_8041D9E8(self, (Sub*)((char*)self + 0xAC), out);
    fn_8041CA30(self, SUB(self, 0xC8), out);
    pC8 = fn_8041D9E8(self, (Sub*)((char*)self + 0xC8), out);
    fn_8041CA30(self, SUB(self, 0x90), out);
    p90 = fn_8041D9E8(self, (Sub*)((char*)self + 0x90), out);
    fn_8041CA30(self, SUB(self, 0xE4), out);
    pE4 = fn_8041D9E8(self, (Sub*)((char*)self + 0xE4), out);

    short* m;
    m = p30.x < p60.x ? &p60.x : &p30.x;
    m = *m < pAC.x ? &pAC.x : m;
    out->x0 = *m;
    m = p30.y < p48.y ? &p48.y : &p30.y;
    m = *m < p90.y ? &p90.y : m;
    out->y0 = *m;
    m = p48.x < p78.x ? &p78.x : &p48.x;
    m = *m < pC8.x ? &pC8.x : m;
    out->x1 = *m;
    m = p60.y < p78.y ? &p78.y : &p60.y;
    m = *m < pE4.y ? &pE4.y : m;
    out->y1 = *m;
}

// 0x8041CA30: flags of a sub-object (three bytes) and the enable-state dispatch
extern "C" void fn_8041CA30(Timing* self, Sub* sub, Ctx* out) {
    out->f8 = fn_8041B120(sub);
    out->f9 = fn_8041B13C(sub);
    out->fA = fn_8041B158(sub);
    if (self->f100 != 0 && ((sub->b11 >> 3) & 1)) {
        out->fA = 0;
        switch (sub->w14) {
        case 1: out->f8 = 0; out->f9 = 0; break;
        case 2: out->f8 = 1; out->f9 = 0; break;
        case 3: out->f8 = 0; out->f9 = 1; break;
        case 4: out->f8 = 1; out->f9 = 1; break;
        }
    } else if (self->f101 != 0 && ((sub->b11 >> 2) & 1)) {
        switch (sub->w14) {
        case 6: out->f8 = 0; out->f9 = 0; out->fA = 0; break;
        case 7: out->f8 = 1; out->f9 = 0; out->fA = 0; break;
        case 5: out->f8 = 0; out->f9 = 0; out->fA = 1; break;
        case 8: out->f8 = 1; out->f9 = 0; out->fA = 1; break;
        }
    }
}

// 0x8041CBB8: draw a sub-object with its left/top offset from the node
// NONMATCHING: 94.4% register assignment of self/sub/node (target: self r28, sub r29, node r30)
extern "C" void fn_8041CBB8(Timing* self, Sub* sub, Node* node, Ctx* out) {
    if (fn_8041B0D8(sub) == 0) return;
    Pt p = fn_8041D9E8(self, sub, out);
    Rect L;
    L.x0 = 0; L.y0 = 0; L.x1 = p.x; L.y1 = p.y;
    switch (sub->w14) {
    case 1: fn_803B6824(&L, 0, 0); break;
    case 2: fn_803B6824(&L, (short)((short)(node->rc.x1 - node->rc.x0) - p.x), 0); break;
    case 3: fn_803B6824(&L, 0, (short)((short)(node->rc.y1 - node->rc.y0) - p.y)); break;
    case 4: fn_803B6824(&L, (short)((short)(node->rc.x1 - node->rc.x0) - p.x), (short)((short)(node->rc.y1 - node->rc.y0) - p.y)); break;
    }
    fn_8041D164(self, sub, &L, 0, out);
}

// 0x8041CD30: draw a sub-object (mode 1 or tiled)
extern "C" void fn_8041CD30(Timing* self, Sub* sub, Node* node, Ctx* out) {
    short w;
    short py;
    short h;
    if (fn_8041B0D8(sub) == 0) return;
    Pt p = fn_8041D9E8(self, sub, out);
    py = p.y;
    Rect L;
    L.x0 = 0; L.x1 = 0; L.y0 = 0; L.y1 = 0;
    w = (short)(node->rc.x1 - node->rc.x0);
    L.x1 = w;
    h = (short)(node->rc.y1 - node->rc.y0);
    L.y1 = h;
    switch (sub->w14) {
    case 5: L.y1 = py; L.x0 = out->x0; L.x1 = (short)(w - out->x1); break;
    case 6: L.x1 = p.x; L.y0 = out->y0; L.y1 = (short)(h - out->y1); break;
    case 7: L.x0 = (short)(w - p.x); L.y0 = out->y0; L.y1 = (short)(h - out->y1); break;
    case 8: L.y0 = (short)(h - py); L.x0 = out->x0; L.x1 = (short)(w - out->x1); break;
    }
    if (fn_8041A908(sub) == 0) fn_8041D164(self, sub, &L, 1, out);
    else fn_8041CFE4(self, sub, &L, out);
}

// 0x8041CEDC: draw a sub-object (remaining case)
// NONMATCHING: 91% Rect temp stores differ (target stores w/h before the out-> loads)
extern "C" void fn_8041CEDC(Timing* self, Sub* sub, Node* node, Ctx* out) {
    if (fn_8041B0D8(sub) == 0) return;
    Rect L;
    L.x0 = 0; L.x1 = 0; L.y0 = 0; L.y1 = 0;
    short w = (short)(node->rc.x1 - node->rc.x0);
    short h = (short)(node->rc.y1 - node->rc.y0);
    L.x0 = out->x0;
    L.x1 = (short)(w - out->x1);
    L.y0 = out->y0;
    L.y1 = (short)(h - out->y1);
    if (fn_8041A908(sub) == 0) fn_8041D164(self, sub, &L, 1, out);
    else fn_8041CFE4(self, sub, &L, out);
}

// 0x8041CFE4: tile a rectangle with a sub-object (columns left to right, each one top to bottom; the last ones are cut)
// NONMATCHING: 96.4% stmw instead of _savegpr, two registers swapped (y1 - y0 / its short copy h); logic verified
static inline void MoveRect(Rect& r, short dx, short dy) {
    r.x0 = (short)(r.x0 + dx);
    r.x1 = (short)(r.x1 + dx);
    r.y0 = (short)(r.y0 + dy);
    r.y1 = (short)(r.y1 + dy);
}
extern "C" void fn_8041CFE4(Timing* self, Sub* sub, Rect* rect, Ctx* out) {
    short w;
    short x0 = rect->x0;
    short y0 = rect->y0;
    Pt p = fn_8041D9E8(self, sub, out);
    short x1 = (short)(x0 + p.x);
    short y1 = (short)(y0 + p.y);
    if (x1 > rect->x1) x1 = rect->x1;
    if (y1 > rect->y1) y1 = rect->y1;
    Rect L;
    L.x0 = x0; L.x1 = x1; L.y0 = y0; L.y1 = y1;
    while (L.x0 < rect->x1) {
        if (L.x1 > rect->x1) L.x1 = rect->x1;
        while (L.y0 < rect->y1) {
            if (L.y1 > rect->y1) L.y1 = rect->y1;
            fn_8041D164(self, sub, &L, 0, out);
            short h = y1 - y0;
            MoveRect(L, 0, h);
        }
        w = x1 - x0;
        MoveRect(L, w, 0);
        L.y0 = (short)y0;
        L.y1 = (short)y1;
    }
}

// 0x8041D164: draw one textured quad of a sub-object (rect in pixels; mode 0 = natural size, the texture is cropped when the
// rect is smaller than the image; mode 1 = the whole image is stretched over the rect)
struct Rgba { unsigned char c[4]; };
struct RState {                                 // lbl_8054EB28 (render state: colour stack, layer stack, depths)
    char p0[0xA4];
    unsigned char nCol; char pA5[3]; Rgba col[12];              // 0xA4 top index, 0xA8 colours
    unsigned char nLayer; char pD9[3]; long layer[24];          // 0xD8 top index, 0xDC layers (size to 0x13C not checked)
    float z01, z2;                                              // 0x13C depth of layers 0 and 1, 0x140 of the others
};
static inline RState* RS() { return (RState*)lbl_8054EB28; }
static inline Gx* GetGx() { return lbl_8054ECE0; }
struct Uv { float u, v; };
static inline void SwapUv(Uv& a, Uv& b) { Uv t; t = a; a = b; b = t; }
static inline float LerpUv(float a, float b, float t) { float d = t * (b - a); return a + d; }
extern "C" void fn_8041D164(Timing* self, Sub* sub, Rect* rect, long mode, Ctx* out) {
    Pt p = fn_8041D9E8(self, sub, out);
    short py = p.y;
    float z;
    lbl_8054EB38->v3();
    lbl_8054EB38->v5((float)rect->x0, (float)rect->y0, 0.0f);
    lbl_8054ECE0->v5();
    GetGx()->v3(fn_8041B0E8(sub), fn_8041B104(sub));
    lbl_8054ECE0->v4(2, 2);
    lbl_8054ECE0->v2(RS()->layer[RS()->nLayer]);
    float w = (float)(rect->x1 - rect->x0);
    float h = (float)(rect->y1 - rect->y0);
    GetGx()->v11(fn_8041B0D8(sub));
    RState* st = RS();
    long layer = st->layer[st->nLayer];
    if (!layer || layer == 1) z = st->z01;
    else z = st->z2;
    lbl_8054ECE0->v14(0, 0.0f, 0.0f, z);
    lbl_8054ECE0->v14(1, w, 0.0f, z);
    lbl_8054ECE0->v14(2, w, h, z);
    lbl_8054ECE0->v14(3, 0.0f, h, z);
    bool push = self->node8->u10 != -1;
    if (push) {
        RState* g = RS();
        g->nCol++;
        g->col[g->nCol] = g->col[g->nCol - 1];
        unsigned long u = (unsigned long)self->node8->u10;
        unsigned char* nb = (unsigned char*)&u;
        unsigned char* col = RS()->col[RS()->nCol].c;
        col[3] = (unsigned char)(((unsigned long)col[3] * nb[3]) / 255);
        col[2] = (unsigned char)(((unsigned long)col[2] * nb[2]) / 255);
        col[1] = (unsigned char)(((unsigned long)col[1] * nb[1]) / 255);
        col[0] = (unsigned char)(((unsigned long)col[0] * nb[0]) / 255);
    }
    lbl_8054ECE0->v15(0, &RS()->col[RS()->nCol]);
    lbl_8054ECE0->v15(1, &RS()->col[RS()->nCol]);
    lbl_8054ECE0->v15(2, &RS()->col[RS()->nCol]);
    lbl_8054ECE0->v15(3, &RS()->col[RS()->nCol]);
    if (push) {
        RS()->nCol--;
    }
    long tex = fn_8041B0D8(sub);
    Uv uv[4];                                   // corners: 0 top-left, 1 top-right, 2 bottom-right, 3 bottom-left
    uv[0].u = 0.0f; uv[0].v = 0.0f;
    uv[1].u = 0.0f; uv[1].v = 0.0f;
    uv[2].u = 0.0f; uv[2].v = 0.0f;
    uv[3].u = 0.0f; uv[3].v = 0.0f;
    uv[0].u = fn_803CE74C(tex)->a;
    uv[0].v = fn_803CE74C(tex)->b;
    uv[2].u = fn_803CE74C(tex)->a + fn_803CE74C(tex)->c;
    uv[2].v = fn_803CE74C(tex)->b + fn_803CE74C(tex)->d;
    uv[1].u = uv[2].u;
    uv[1].v = uv[0].v;
    uv[3].u = uv[0].u;
    uv[3].v = uv[2].v;
    if (out->f8 != 0) {                         // mirror left / right
        SwapUv(uv[0], uv[1]);
        SwapUv(uv[2], uv[3]);
    }
    if (out->f9 != 0) {                         // mirror top / bottom
        SwapUv(uv[0], uv[3]);
        SwapUv(uv[1], uv[2]);
    }
    if (out->fA != 0) {                         // quarter turn (after the mirrors)
        Uv t;
        t = uv[3];
        uv[3] = uv[2];
        uv[2] = uv[1];
        uv[1] = uv[0];
        uv[0] = t;
    }
    if (mode == 0) {
        if (out->fA == 0) {
            long rw = rect->x1 - rect->x0;
            if (p.x > (short)rw) {
                float s = (float)(short)rw / (float)p.x;
                uv[1].u = LerpUv(uv[0].u, uv[1].u, s);
                uv[2].u = LerpUv(uv[3].u, uv[2].u, s);
            }
            long rh = rect->y1 - rect->y0;
            if (py > (short)rh) {
                float s = (float)(short)rh / (float)py;
                uv[2].v = LerpUv(uv[1].v, uv[2].v, s);
                uv[3].v = LerpUv(uv[0].v, uv[3].v, s);
            }
        } else {
            long rw = rect->x1 - rect->x0;
            if (py > (short)rw) {
                float s = (float)(short)rw / (float)py;
                uv[1].v = LerpUv(uv[0].v, uv[1].v, s);
                uv[2].v = LerpUv(uv[3].v, uv[2].v, s);
            }
            long rh = rect->y1 - rect->y0;
            if (p.x > (short)rh) {
                float s = (float)(short)rh / (float)p.x;
                uv[2].u = LerpUv(uv[1].u, uv[2].u, s);
                uv[3].u = LerpUv(uv[0].u, uv[3].u, s);
            }
        }
    }
    lbl_8054ECE0->v16(0, uv[0].u, uv[0].v);
    lbl_8054ECE0->v16(1, uv[1].u, uv[1].v);
    lbl_8054ECE0->v16(2, uv[2].u, uv[2].v);
    lbl_8054ECE0->v16(3, uv[3].u, uv[3].v);
    lbl_8054ECE0->v12();
    lbl_8054ECE0->v6();
    lbl_8054EB38->v4();
}

// 0x8041D9E8: sub-object value pair (returned in r3)
// NONMATCHING: 99.8% register allocation only
extern "C" Pt fn_8041D9E8(void* self, Sub* sub, Ctx* out) {
    Pt r;
    if (fn_8041B0D8(sub) != 0) {
        if (out->fA != 0) {
            Pt w1 = fn_803CE778(fn_8041B0D8(sub));
            Pt w2 = fn_803CE778(fn_8041B0D8(sub));
            r.x = w2.y;
            r.y = w1.x;
            return r;
        }
        return fn_803CE778(fn_8041B0D8(sub));
    }
    r.x = 0;
    r.y = 0;
    return r;
}

// 0x8041DA90: scalar deleting destructor helper (delete when del > 0)
extern "C" void* fn_8041DA90(void* self, short del) {
    if (self && del > 0) fn_802A5A10(self);
    return self;
}

// 0x8041DAD4 / 0x8041DAE0: address of the class descriptor
extern "C" void* fn_8041DAD4() { return lbl_8054CE98; }
extern "C" void* fn_8041DAE0() { return lbl_8054CE98; }
