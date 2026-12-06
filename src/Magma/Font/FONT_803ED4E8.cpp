// Magma "MGM:Font" glyph map, font object, font-file loader and text layout (packet D0711, 0x803ED4E8-0x803EF4F0).
// Speed mode = default "magma" profile (no extra header).

// use_lmw_stmw off: the speed functions of this file save their registers with separate stw / _savegpr_N.
#pragma use_lmw_stmw off

struct FTGlyph {                                     // 0x20-byte glyph record (index << 5 from the glyph table at font+0x28)
    unsigned short u00, u02, u04, u06, u08;
    short adv0A;                                     // advance (lha 0xA)
    float f0C, f10, f14, f18;                        // texture coordinates
    unsigned short u1C;                              // texture (item) index
};
struct FTMap {                                       // font+0x2C: 256 page pointers (0x400 bytes) + default glyph index
    unsigned short* pages[256];
    unsigned short dflt;                             // +0x400
};
struct FTPair { void* a; void* b; };                 // 8-byte pair stored in the font's item vector
struct FTFont {
    void* vptr;                                      // +0
    char p04[4];
    void* unk8;                                      // +8 (name handle from the font file)
    void* vptrB;                                     // +0xC (second base, lbl + 0x44)
    char p10[4];
    unsigned char b14, b15, b16, b17, b18;           // +0x14..0x18
    char p19[3];
    float f1C;
    float f20;
    unsigned short u24;                              // max glyph index
    char p26[2];
    FTGlyph* glyphs;                                 // +0x28
    FTMap map;                                       // +0x2C .. +0x430
    long n430;                                       // +0x430
    FTPair** items;                                  // +0x434 (vector begin)
    unsigned long nItems;                            // +0x438 (vector size)
    unsigned long cap43C;                            // +0x43C
    unsigned char n440;                              // +0x440 (count to build)
    unsigned char flag441;                           // +0x441
};
struct FTWStr {                                      // 12-byte wide string: bit 7 of byte 0 = heap, else short form at +2
    unsigned char raw[12];
};
inline unsigned long FT_wlen(const FTWStr* s) {
    return (*(const unsigned long*)s->raw >> 31) ? *(const unsigned long*)(s->raw + 4) : (unsigned long)(s->raw[0] & 0x7f);
}
inline const unsigned short* FT_wdata(const FTWStr* s) {
    return (*(const unsigned long*)s->raw >> 31) ? *(unsigned short* const*)(s->raw + 8) : (const unsigned short*)(s->raw + 2);
}
struct FTDrawPrm {                                   // draw parameters (passed by pointer)
    float scale;                                     // +0
    unsigned long col;                               // +4 (alpha = low byte)
    float spacing;                                   // +8
    unsigned char flags;                             // +0xC: bit 5 underline, bit 6 space-scaled shadow, bit 7 shadow pass
};

// virtual slot of an object: vtable word at offset 0, slot at byte offset off (2 header words)
#define FT_VSLOT(obj, off) (*(void**)((char*)*(void**)(obj) + (off)))

extern char lbl_8049C8C8[];                          // font vtable (primary base)
extern char lbl_8049C948[];                          // string table used by the loader
extern char lbl_8054D9B4[];                          // magic string compared by fn_803EEA10
extern unsigned long lbl_805511F0;                   // class id (font subclass)
extern void (*lbl_8054DA1C)(void*);                  // Magma delete hook
extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma new hook
extern void* lbl_8054EB28;                           // global text-layout state object (colour stack, sizes)
extern void* lbl_8054ECE0;                           // global draw device object (virtual slots 0x10..0x48)
extern unsigned long lbl_805510B0, lbl_80551070;     // draw state values
extern float lbl_80551210[];                         // layout constants: [0] scale, [1] shadow, [2],[3] offsets, [4] min

extern "C" {
void fn_803ECF68(void* self);                        // font base constructor
void fn_803ECFCC(void* self, short del);             // font base destructor
void fn_803A1D40(void* vec);                         // vector constructor (font+0x434)
void fn_803A0DE0(void* vec, short del);              // vector destructor
void fn_803DEF94(void* vec, unsigned long n, unsigned char* v);  // vector insert-n
void* fn_803EA0CC();                                 // global resource manager
void* fn_803E11DC(char* tbl, unsigned long h, long k);
void fn_8039FB8C(void* out, void* in);               // string constructor
void fn_803E2250(void* a, void* b, long c, void* d, long e);     // string/layout helper
void fn_8038F8CC(void* s, long del);                 // temp string destructor
void* fn_803CE564(void* a, char* b, long c);
void fn_803CE884(void* a, void* b);
void* fn_804006D0(void* self, void* f, void* g);     // stream constructor (returns self)
long fn_803E21BC(long n, void* s);
void fn_80404504(void* out, void* in);               // string (MgmString) constructor
void fn_803ED0C8(void* self, unsigned short v);
void fn_803EF4F0(void* self);
long strcmp(const char* a, const char* b);
unsigned short fn_803EF4E0(FTFont* self, unsigned short* table, long idx);
void fn_803EF378(FTFont* self, long n);
long fn_803EEA10(FTFont* self, void* reader, void* name, short* ver);
}

// 0x803ED4E8: glyph index of a 16-bit character code (page table in the first argument); never inlined
#pragma dont_inline on
// NONMATCHING: 98.1% operand order of the two shift temporaries (srwi/slwi swapped); rotate via __rlwinm (logic verified)
extern "C" unsigned short fn_803ED4E8(void* map, unsigned short c0) {
    unsigned long c = c0;
    unsigned short** pages = (unsigned short**)map;
    unsigned short* page = pages[c >> 8];
    if (page == 0) return 0;
    unsigned long t = (c << 24) - (c >> 31);
    t = __rlwinm(t, 8, 0, 31);
    t += (c >> 31);
    return *(unsigned short*)((char*)page + t * 2);
}
#pragma dont_inline off

// 0x803ED528: builds the character map pages of a font (map = font+0x2C). n <= 0x6E: ASCII page 0 (c-0x20);
// otherwise each page is queried from the source (virtual slot 0x1C: page valid, 0x18: glyph value).
// NONMATCHING: 86.9% register allocation of the loops (base/lo/0x10 counters, v kept in a register) and a zero-constant temp
extern "C" void fn_803ED528(void* mapp, void* src, short n) {
    FTMap* m = (FTMap*)mapp;
    if (n > 0x6e) {
        unsigned long base = 0;
        for (long hi = 0; hi < 0x100; hi++) {
            unsigned char flag = 0;
            ((void (*)(void*, void*))FT_VSLOT(src, 0x1c))(src, &flag);
            if ((signed char)flag == 0) continue;
            for (long lo = 0; lo < 0x100; lo++) {
                unsigned short v;
                ((void (*)(void*, void*))FT_VSLOT(src, 0x18))(src, &v);
                unsigned long c = base + lo;
                unsigned long p = (unsigned char)((unsigned short)c >> 8);
                if (m->pages[p] == 0) {
                    m->pages[p] = (unsigned short*)lbl_8054DA18(0x200, 0);
                    for (long j = 0; j < 0x100; j++) m->pages[p][j] = m->dflt;
                }
                unsigned long cs = (unsigned short)c;
                unsigned long t = (cs << 24) - (cs >> 31);
                t = __rlwinm(t, 8, 0, 31);
                t += (cs >> 31);
                m->pages[p][t] = v;
            }
            base += 0x100;
        }
    } else {
        for (unsigned long c = 0x20; c < 0x100; c++) {
            if (m->pages[c >> 8] == 0) {
                m->pages[c >> 8] = (unsigned short*)lbl_8054DA18(0x200, 0);
                for (long j = 0; j < 0x100; j++) m->pages[c >> 8][j] = m->dflt;
            }
            unsigned long t = (c << 24) - (c >> 31);
            t = __rlwinm(t, 8, 0, 31);
            t += (c >> 31);
            m->pages[c >> 8][t] = (unsigned short)(c - 0x20);
        }
    }
}

// 0x803ED8D4: class id of the font subclass
extern "C" unsigned long fn_803ED8D4() { return lbl_805511F0; }

// 0x803ED8DC: font constructor
extern "C" FTFont* fn_803ED8DC(FTFont* self) {
    fn_803ECF68(self);
    self->vptr = lbl_8049C8C8;
    self->vptrB = lbl_8049C8C8 + 0x44;
    self->n430 = 1;
    fn_803A1D40(&self->items);
    self->n440 = 0;
    self->flag441 = 0;
    return self;
}

// 0x803ED93C: font destructor (self, del): deletes the items, the base and the object when del > 0
// NONMATCHING: 97.9% the original's `self == 0` exit branch is laid out differently; the reloaded zero of nItems is folded
extern "C" FTFont* fn_803ED93C(FTFont* self, short del) {
    if (self) {
        self->vptr = lbl_8049C8C8;
        self->vptrB = lbl_8049C8C8 + 0x44;
        for (unsigned long i = 0; i < self->nItems; i++) {
            if (self->items[i]->a) ((void (*)(void*, long))FT_VSLOT(self->items[i]->a, 0x8))(self->items[i]->a, 1);
            if (self->items[i]->b) ((void (*)(void*, long))FT_VSLOT(self->items[i]->b, 0x14))(self->items[i]->b, 1);
            if (self->items[i]) lbl_8054DA1C(self->items[i]);
        }
        self->nItems = self->nItems - self->nItems;
        void* vp = &self->items;
        if (vp) if (vp) if (vp) if (vp) if (vp) fn_803A0DE0(vp, 0);
        fn_803ECFCC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803EDA8C: advance of the character at index i of a wide string; the glyph of the character is looked up
// through the font's map and the advance is read from its glyph record
extern "C" short fn_803EDA8C(FTFont* self, FTWStr* s, unsigned long i) {
    const unsigned short* d = (*(const unsigned long*)s->raw >> 31) == 0 ? (const unsigned short*)(s->raw + 2)
                                                                        : *(const unsigned short* const*)(s->raw + 8);
    unsigned short ch = d[i];
    unsigned short g = fn_803ED4E8((char*)self + 0x2c, ch);
    return self->glyphs[g].adv0A;
}

// 0x803EDAF4: draws a string as glyph quads through the draw device, with a shadow pass (prm bit 7) and an
// underline pass (prm bit 5).
// are not reproduced; the vertex order and the state stack follow the asm.
// NONMATCHING: 65.2% layout arithmetic and paired-single float sequence not reproduced
extern "C" void fn_803EDAF4(FTFont* self, unsigned short* text, long x, long y, FTDrawPrm* prm, long a5, long a6,
                            long maxChars, float space, long cR, long cG, long cB) {
    char* st = (char*)lbl_8054EB28;
    void* dev = lbl_8054ECE0;
    ((void (*)(void*, unsigned long))FT_VSLOT(dev, 0x3c))(dev, lbl_805510B0);
    ((void (*)(void*, long, long))FT_VSLOT(dev, 0x14))(dev, a5, a6);
    ((void (*)(void*, long, long))FT_VSLOT(dev, 0x18))(dev, 0, 0);
    unsigned long mode = *(unsigned long*)(st + 0xd8);
    unsigned long dcMode = *(unsigned long*)(st + 0xdc + mode * 4);
    ((void (*)(void*, unsigned long))FT_VSLOT(dev, 0x10))(dev, dcMode);
    ((void (*)(void*))FT_VSLOT(dev, 0x1c))(dev);

    float penX = (float)x;
    float penY = (float)(*(short*)(st + 0x9e) - y);
    float lineH = (dcMode == 0 || dcMode == 1) ? *(float*)(st + 0x13c) : *(float*)(st + 0x140);
    float shadowOff;
    if ((prm->flags >> 6) & 1) {
        float spaceAdv = (float)self->glyphs[fn_803ED4E8((char*)self + 0x2c, 0x20)].adv0A;
        shadowOff = lbl_80551210[0] * spaceAdv * prm->scale;
    } else {
        shadowOff = lbl_80551210[1];
    }
    // colour: push a copy of the top entry, multiply its bytes by the colour arguments, read it, pop
    unsigned char depth = (unsigned char)(*(unsigned char*)(st + 0xa4) + 1);
    *(unsigned char*)(st + 0xa4) = depth;
    *(unsigned long*)(st + 0xa8 + depth * 4) = *(unsigned long*)(st + 0xa8 + (depth - 1) * 4);
    unsigned char* top = (unsigned char*)(st + 0xa8 + depth * 4);
    top[3] = (unsigned char)((top[3] * cB) / 255);
    top[2] = (unsigned char)((top[2] * cG) / 255);
    top[1] = (unsigned char)((top[1] * cR) / 255);
    top[0] = (unsigned char)((top[0] * (unsigned char)prm->col) / 255);
    unsigned long colour = *(unsigned long*)(st + 0xa8 + depth * 4);
    *(unsigned char*)(st + 0xa4) = (unsigned char)(*(unsigned char*)(st + 0xa4) - 1);

    float m2 = lbl_80551210[2];
    float m3 = lbl_80551210[3];
    for (long i = 0; i < maxChars; i++) {
        unsigned short ch = text[i];
        if (ch == 0xd || ch == 0xa) continue;
        unsigned short g = fn_803EF4E0(self, text, i);
        FTGlyph* gl = &self->glyphs[g];
        void* tex = ((FTPair**)self->items)[gl->u1C]->b;
        ((void (*)(void*, void*))FT_VSLOT(dev, 0x34))(dev, tex);
        float a = prm->scale;
        float x0 = penX + a * (float)gl->u06;
        float x1 = penX + a * (float)(gl->u06 + gl->u02);
        float y0 = penY - a * (float)gl->u08;
        float y1 = penY - a * (float)(gl->u08 - gl->u04);
        // main quad
        ((void (*)(void*, long, float, float, float))FT_VSLOT(dev, 0x40))(dev, 0, (x0 + shadowOff) - m2, y0 - m2, lineH);
        ((void (*)(void*, long, float, float))FT_VSLOT(dev, 0x48))(dev, 0, gl->f0C, gl->f10);
        ((void (*)(void*, long, float, float, float))FT_VSLOT(dev, 0x40))(dev, 1, (x1 + shadowOff) - m2, y0 - m2, lineH);
        ((void (*)(void*, long, float, float))FT_VSLOT(dev, 0x48))(dev, 1, gl->f14, gl->f10);
        ((void (*)(void*, long, float, float, float))FT_VSLOT(dev, 0x40))(dev, 2, x1 - m2, y1 - m2, lineH);
        ((void (*)(void*, long, float, float))FT_VSLOT(dev, 0x48))(dev, 2, gl->f14, gl->f18);
        ((void (*)(void*, long, float, float, float))FT_VSLOT(dev, 0x40))(dev, 3, x0 - m2, y1 - m2, lineH);
        ((void (*)(void*, long, float, float))FT_VSLOT(dev, 0x48))(dev, 3, gl->f0C, gl->f18);
        for (long v = 0; v < 4; v++) ((void (*)(void*, long, unsigned long*))FT_VSLOT(dev, 0x44))(dev, v, &colour);
        ((void (*)(void*))FT_VSLOT(dev, 0x38))(dev);
        // shadow pass (bit 7): same quad at the shadow offsets f2/f3
        if ((prm->flags >> 7) & 1) {
            float sx0 = penX + a * (m2 + (float)gl->u06);
            float sx1 = penX + a * (m3 + (float)(gl->u06 + gl->u02));
            float sy0 = penY - a * (m2 + (float)gl->u08);
            float sy1 = penY - a * (m3 + (float)(gl->u08 - gl->u04));
            ((void (*)(void*, void*))FT_VSLOT(dev, 0x34))(dev, tex);
            ((void (*)(void*, long, float, float, float))FT_VSLOT(dev, 0x40))(dev, 0, sx1 - m2, sy1 - m2, lineH);
            ((void (*)(void*, long, float, float))FT_VSLOT(dev, 0x48))(dev, 0, gl->f14, gl->f10);
            ((void (*)(void*, long, float, float, float))FT_VSLOT(dev, 0x40))(dev, 1, sx0 - m2, sy1 - m2, lineH);
            ((void (*)(void*, long, float, float))FT_VSLOT(dev, 0x48))(dev, 1, gl->f0C, gl->f10);
            ((void (*)(void*, long, float, float, float))FT_VSLOT(dev, 0x40))(dev, 2, sx0 - m2, sy0 - m2, lineH);
            ((void (*)(void*, long, float, float))FT_VSLOT(dev, 0x48))(dev, 2, gl->f0C, gl->f18);
            ((void (*)(void*, long, float, float, float))FT_VSLOT(dev, 0x40))(dev, 3, sx1 - m2, sy0 - m2, lineH);
            ((void (*)(void*, long, float, float))FT_VSLOT(dev, 0x48))(dev, 3, gl->f14, gl->f18);
            for (long v = 0; v < 4; v++) ((void (*)(void*, long, unsigned long*))FT_VSLOT(dev, 0x44))(dev, v, &colour);
            ((void (*)(void*))FT_VSLOT(dev, 0x38))(dev);
        }
        penX += prm->spacing + ((ch == 0x20) ? space : 0.0f) + a * (float)gl->adv0A;
    }
    // underline pass (bit 5): a bar under the line, from the first glyph to the pen position
    if ((prm->flags >> 5) & 1) {
        unsigned short first = text[0];
        FTGlyph* g0 = &self->glyphs[fn_803ED4E8((char*)self + 0x2c, first)];
        float a = prm->scale;
        float ux0 = (float)x + a * (float)g0->u06 - m2;
        float ux1 = (penX - prm->spacing) - m2;
        float uy0 = (penY - ((self->f1C - lbl_80551210[2]) * a)) - m2;
        float uy1 = (penY - ((self->f1C + lbl_80551210[2]) * a)) - m2;
        if ((uy0 - uy1) < lbl_80551210[4]) uy1 = lbl_80551210[4] + uy0;
        ((void (*)(void*, unsigned long))FT_VSLOT(dev, 0x3c))(dev, lbl_80551070);
        ((void (*)(void*, long))FT_VSLOT(dev, 0x34))(dev, 0);
        ((void (*)(void*, long, float, float, float))FT_VSLOT(dev, 0x40))(dev, 0, ux0, uy0, lineH);
        ((void (*)(void*, long, float, float, float))FT_VSLOT(dev, 0x40))(dev, 1, ux1, uy0, lineH);
        ((void (*)(void*, long, float, float, float))FT_VSLOT(dev, 0x40))(dev, 2, ux1, uy1, lineH);
        ((void (*)(void*, long, float, float, float))FT_VSLOT(dev, 0x40))(dev, 3, ux0, uy1, lineH);
        for (long v = 0; v < 4; v++) ((void (*)(void*, long, unsigned long*))FT_VSLOT(dev, 0x44))(dev, v, &colour);
        ((void (*)(void*))FT_VSLOT(dev, 0x38))(dev);
    }
    ((void (*)(void*))FT_VSLOT(dev, 0x20))(dev);
}

// 0x803EE5C8: list head init: { 0, 0, &self + 4 }
extern "C" void fn_803EE5C8(void* h) {
    unsigned long* p = (unsigned long*)h;
    p[0] = 0;
    p[1] = 0;
    p[2] = (unsigned long)h + 4;
}

// 0x803EE5E0: for each of the n440 items, creates a new object (resource manager slot 0x44), looks up the item's
// name in the font name table (fn_803E11DC) and stores the object in the item's second word. Returns 1.
// NONMATCHING: 84.0% register allocation: the original keeps the two temporary addresses in registers and sets up a 9-register frame
extern "C" long fn_803EE5E0(FTFont* self, void* unused, long a3) {
    (void)unused;
    long k = 0;
    unsigned long off = 0;
    char tmpA[12];
    char tmpB[12];
    char* pB = tmpB;
    char* pA = tmpA;
    if (self->n440 > 0) {
        for (; k < self->n440; k++) {
            void* g = fn_803EA0CC();
            void* obj = ((void* (*)(void*))FT_VSLOT(g, 0x44))(g);
            fn_8039FB8C(pB, fn_803E11DC(lbl_8049C948, (unsigned long)self->unk8, k));
            fn_803E2250(pA, obj, a3, tmpB, 0);
            fn_8038F8CC(pA, 0);
            void* cur = (*(FTPair**)((char*)self->items + off))->a;
            void* tex = fn_803CE564(cur, lbl_8049C948 + 0x13, 2);
            fn_803CE884(obj, tex);
            (*(FTPair**)((char*)self->items + off))->b = obj;
            fn_8038F8CC(pB, 0);
            off += 4;
        }
    }
    return 1;
}

// 0x803EE6EC: width of a wide string in font units (sum of advances of the glyphs that exist); stops at a control character (< 0x20)
// NONMATCHING: 79.0% register allocation (self+0x2c and s+2 hoisted, the original recomputes them) (logic verified)
extern "C" long fn_803EE6EC(FTFont* self, FTWStr* s) {
    long width = 0;
    long i = 0;
    unsigned long off = 0;
    while (i < (long)FT_wlen(s)) {
        const unsigned short* data = ((*(const unsigned long*)s->raw >> 31) == 0)
            ? (const unsigned short*)(s->raw + 2) : *(const unsigned short* const*)(s->raw + 8);
        unsigned short ch = *(unsigned short*)((char*)data + off);
        if (ch < 0x20) break;
        unsigned short g = fn_803ED4E8((char*)self + 0x2c, ch);
        if (g <= self->u24) width += self->glyphs[g].adv0A;
        i++;
        off += 2;
    }
    return width;
}

// 0x803EE7C0: swap-and-dispatch: b->vtbl[0xCC](b, a)
// NONMATCHING: 98.6% vtable pointer loaded into r5 instead of r12
extern "C" void fn_803EE7C0(void* a, void* b) { ((void (*)(void*, void*))FT_VSLOT(b, 0xcc))(b, a); }

// 0x803EE7DC: identical to fn_803EE7C0
// NONMATCHING: 98.6% vtable pointer loaded into r5 instead of r12
extern "C" void fn_803EE7DC(void* a, void* b) { ((void (*)(void*, void*))FT_VSLOT(b, 0xcc))(b, a); }

// 0x803EE7F8: empty
extern "C" void fn_803EE7F8() {}

// 0x803EE7FC: opens a font file: the reader is created from the resource manager, parsed by fn_803EEA10 and
// released again; a version >= 0x82 also calls the self's virtual slot 0x64 (file, out).
// NONMATCHING: 92.0% temporary release order differs
extern "C" long fn_803EE7FC(FTFont* self, void* file, void* name, void* out) {
    if (file == 0 || name == 0) return 0;
    unsigned long tmp = 0;
    fn_80404504(&tmp, name);
    self->unk8 = (void*)tmp;
    void* mgr = fn_803EA0CC();
    void* obj = ((void* (*)(void*, long))FT_VSLOT(mgr, 0x30))(mgr, 3);
    if (obj == 0) return 0;
    void* node = lbl_8054DA18(0x10, 0);
    void* reader = node;
    if (node != 0) reader = fn_804006D0(node, file, obj);
    if (((long (*)(void*))FT_VSLOT(reader, 0x10))(reader) != 0) {
        short ver = 0;
        if (fn_803EEA10(self, reader, name, &ver) == 0) {
            ((void (*)(void*))FT_VSLOT(obj, 0x10))(obj);
            if (obj != 0) ((void (*)(void*, long))FT_VSLOT(obj, 0x8))(obj, 1);
            return 0;
        }
        ((void (*)(void*))FT_VSLOT(reader, 0x14))(reader);
        if (reader != 0) ((void (*)(void*, long))FT_VSLOT(reader, 0x8))(reader, 1);
        if (obj != 0) ((void (*)(void*, long))FT_VSLOT(obj, 0x8))(obj, 1);
        if (ver >= 0x82 && ((long (*)(void*, void*, void*))FT_VSLOT(self, 0x64))(self, file, out) == 0) return 0;
        return 1;
    }
    if (reader != 0) ((void (*)(void*, long))FT_VSLOT(reader, 0x8))(reader, 1);
    if (obj != 0) ((void (*)(void*, long))FT_VSLOT(obj, 0x8))(obj, 1);
    return 0;
}

// 0x803EEA10: parses a font file: magic check, name, glyph table (0x20-byte records), texture items and the map.
// NONMATCHING: 76.9% file-object reads and the glyph loop not reproduced exactly
extern "C" long fn_803EEA10(FTFont* self, void* reader, void* name, short* ver) {
    if (reader == 0) return 0;
    void* mgr = fn_803EA0CC();
    void* f = ((void* (*)(void*))FT_VSLOT(mgr, 0x38))(mgr);
    if (f == 0) return 0;
    ((void**)f)[1] = reader;
    char magic[12];
    ((void (*)(void*, void*, long))FT_VSLOT(f, 0x2c))(f, magic, 0xb);
    if (strcmp(magic, lbl_8054D9B4) != 0) {
        if (f != 0) ((void (*)(void*, long))FT_VSLOT(f, 0x8))(f, 1);
        return 0;
    }
    ((void (*)(void*, void*))FT_VSLOT(f, 0x14))(f, ver);
    unsigned short tag = 0;
    ((void (*)(void*, unsigned short*))FT_VSLOT(f, 0x18))(f, &tag);
    if (tag == 0) {
        if (*ver >= 0x8d) {
            if (f != 0) ((void (*)(void*, long))FT_VSLOT(f, 0x8))(f, 1);
            return 0;
        }
    } else if (((tag & 0xff00) >> 8) != 0xab) {
        if (f != 0) ((void (*)(void*, long))FT_VSLOT(f, 0x8))(f, 1);
        void* mgr2 = fn_803EA0CC();
        f = ((void* (*)(void*))FT_VSLOT(mgr2, 0x3c))(mgr2);
        if (f == 0) return 0;
        ((void**)f)[1] = reader;
        unsigned char sw = *(unsigned char*)ver;
        *(unsigned char*)ver = *((unsigned char*)ver + 1);
        *((unsigned char*)ver + 1) = sw;
    }
    if (*(unsigned char*)ver != 0xa0) {
        if (f != 0) ((void (*)(void*, long))FT_VSLOT(f, 0x8))(f, 1);
        return 0;
    }
    unsigned short nameLen = 0x40;
    if (*(unsigned char*)ver >= 0x94) ((void (*)(void*, unsigned short*))FT_VSLOT(f, 0x18))(f, &nameLen);
    char* buf = (char*)lbl_8054DA18(nameLen + 1, 0);
    buf[nameLen] = 0;
    ((void (*)(void*, char*, unsigned short))FT_VSLOT(f, 0x2c))(f, buf, nameLen);
    unsigned long hname = 0;
    fn_80404504(&hname, buf);
    self->unk8 = (void*)hname;
    if (buf != 0) lbl_8054DA1C(buf);
    if (*(unsigned char*)ver >= 0x8f) {
        unsigned long l2 = 0;
        ((void (*)(void*, unsigned long*))FT_VSLOT(f, 0x10))(f, &l2);
        if (l2 != 0) {
            char* b2 = (char*)lbl_8054DA18(l2 + 1, 0);
            b2[l2] = 0;
            ((void (*)(void*, char*, unsigned long))FT_VSLOT(f, 0x2c))(f, b2, l2);
            if (b2 != 0) lbl_8054DA1C(b2);
        }
    }
    unsigned long u4c = 0x40, u48 = 0x40, u44 = 0x400, u40 = 0x400, u3c = 1;
    if (*(unsigned char*)ver >= 0x91) {
        ((void (*)(void*, unsigned long*))FT_VSLOT(f, 0xc))(f, &u4c);
        ((void (*)(void*, unsigned long*))FT_VSLOT(f, 0xc))(f, &u48);
        ((void (*)(void*, unsigned long*))FT_VSLOT(f, 0xc))(f, &u44);
        ((void (*)(void*, unsigned long*))FT_VSLOT(f, 0xc))(f, &u40);
        ((void (*)(void*, unsigned long*))FT_VSLOT(f, 0xc))(f, &u3c);
    }
    if (*(unsigned char*)ver >= 0x8e) {
        unsigned char spB = 0;
        ((void (*)(void*, unsigned char*))FT_VSLOT(f, 0x28))(f, &spB);
        self->flag441 = (unsigned char)((signed char)spB - 1 == 0);
    }
    ((void (*)(void*, void*))FT_VSLOT(f, 0x20))(f, &self->b14);
    if (*(unsigned char*)ver >= 0x8c) {
        ((void (*)(void*, void*))FT_VSLOT(f, 0x20))(f, &self->b15);
        ((void (*)(void*, void*))FT_VSLOT(f, 0x20))(f, &self->b16);
        ((void (*)(void*, void*))FT_VSLOT(f, 0x20))(f, &self->b17);
        ((void (*)(void*, void*))FT_VSLOT(f, 0x20))(f, &self->b18);
    }
    unsigned short sp1A = 0xe0;
    if (*(unsigned char*)ver < 0xa0) {
        unsigned long sp38 = 0;
        ((void (*)(void*, unsigned long*))FT_VSLOT(f, 0x10))(f, &sp38);
    } else {
        unsigned char spA = 0;
        ((void (*)(void*, unsigned char*))FT_VSLOT(f, 0x20))(f, &spA);
        while (spA-- != 0) {
            unsigned char sp9 = 0;
            ((void (*)(void*, unsigned char*))FT_VSLOT(f, 0x28))(f, &sp9);
        }
    }
    if (*(unsigned char*)ver > 0x6e) ((void (*)(void*, unsigned short*))FT_VSLOT(f, 0x18))(f, &sp1A);
    fn_803ED0C8(self, sp1A);
    if (*(unsigned char*)ver >= 0x96) {
        for (unsigned long k = 0; k < self->u24; k++) {
            unsigned short c0 = 0, c1 = 0;
            ((void (*)(void*, unsigned short*))FT_VSLOT(f, 0x18))(f, &c0);
            ((void (*)(void*, unsigned short*))FT_VSLOT(f, 0x18))(f, &c1);
            unsigned short sp14 = 0, sp12 = 0, sp10 = 0, spE = 0, spC = 0;
            ((void (*)(void*, unsigned short*))FT_VSLOT(f, 0x14))(f, &sp12);
            ((void (*)(void*, unsigned short*))FT_VSLOT(f, 0x18))(f, &spE);
            float fa = 0, fb = 0, fc = 0, fd = 0;
            ((void (*)(void*, float*))FT_VSLOT(f, 0x24))(f, &fa);
            ((void (*)(void*, float*))FT_VSLOT(f, 0x24))(f, &fb);
            ((void (*)(void*, float*))FT_VSLOT(f, 0x24))(f, &fc);
            ((void (*)(void*, float*))FT_VSLOT(f, 0x24))(f, &fd);
            ((void (*)(void*, unsigned short*))FT_VSLOT(f, 0x18))(f, &spC);
            (void)sp14; (void)sp10;
            FTGlyph* gl = (FTGlyph*)((char*)self->glyphs + (k << 5));
            gl->u00 = c0;
            gl->u02 = c1;
            gl->u04 = sp14;
            gl->u06 = sp12;
            gl->u08 = sp10;
            gl->adv0A = (short)spE;
            gl->f0C = fa;
            gl->f10 = fb;
            gl->f14 = fc;
            gl->f18 = fd;
            gl->u1C = spC;
        }
    }
    fn_803ED528((char*)self + 0x2c, f, *ver);
    ((void (*)(void*, void*))FT_VSLOT(f, 0x24))(f, &self->f1C);
    ((void (*)(void*, void*))FT_VSLOT(f, 0x24))(f, &self->f20);
    signed char sp8 = 1;
    if (*(unsigned char*)ver > 0x6e) {
        ((void (*)(void*, signed char*))FT_VSLOT(f, 0x20))(f, &sp8);
        if (sp8 < 1) {
            if (f != 0) ((void (*)(void*, long))FT_VSLOT(f, 0x8))(f, 1);
            return 0;
        }
    }
    fn_803EF378(self, (long)sp8);
    for (unsigned long k = 0; k < self->n440; k++) {
        void* mgr3 = fn_803EA0CC();
        void* tex = ((void* (*)(void*, long))FT_VSLOT(mgr3, 0x34))(mgr3, 2);
        ((FTPair**)self->items)[k]->a = tex;
        if (*(unsigned char*)ver >= 0x90) {
            unsigned long l3 = 0;
            ((void (*)(void*, unsigned long*))FT_VSLOT(f, 0x10))(f, &l3);
            char* b3 = (char*)lbl_8054DA18(l3 + 1, 0);
            b3[l3] = 0;
            ((void (*)(void*, char*, unsigned long))FT_VSLOT(f, 0x2c))(f, b3, l3);
            ((void (*)(void*, void*, void*))FT_VSLOT(tex, 0x10))(tex, name, b3);
            if (b3 != 0) lbl_8054DA1C(b3);
        }
    }
    if (*(unsigned char*)ver >= 0x82) {
        char sp54[12];
        ((void (*)(void*, char*, long))FT_VSLOT(f, 0x2c))(f, sp54, 0xa);
        self->n430 = fn_803E21BC(0xc, sp54);
    }
    if (f != 0) ((void (*)(void*, long))FT_VSLOT(f, 0x8))(f, 1);
    return 1;
}

// 0x803EF378: sets the byte count (n440) and resizes the item vector; each item is a new 8-byte pair
// NONMATCHING: 97.9% register of the first loop counter (r30 instead of r28; the zero for the pair stores is r30 in the original)
extern "C" void fn_803EF378(FTFont* self, long n) {
    self->n440 = (unsigned char)n;
    for (unsigned long i = 0; i < self->nItems; i++) {
        if (self->items[i]->a) ((void (*)(void*, long))FT_VSLOT(self->items[i]->a, 0x8))(self->items[i]->a, 1);
        if (self->items[i]->b) ((void (*)(void*, long))FT_VSLOT(self->items[i]->b, 0x14))(self->items[i]->b, 1);
        if (self->items[i]) lbl_8054DA1C(self->items[i]);
    }
    if (self->n440 > self->nItems) {
        unsigned char zero = 0;
        fn_803DEF94(&self->items, self->n440 - self->nItems, &zero);
    } else if (self->n440 < self->nItems) {
        self->nItems -= self->nItems - self->n440;
    }
    for (unsigned long i = 0; i < self->n440; i++) {
        self->items[i] = (FTPair*)lbl_8054DA18(8, 0);
        self->items[i]->a = 0;
        self->items[i]->b = 0;
    }
}

// 0x803EF4E0: glyph index lookup for table[idx] through the map at font+0x2C (tail call, not inlined)
#pragma dont_inline on
extern "C" unsigned short fn_803EF4E0(FTFont* self, unsigned short* table, long idx) {
    return fn_803ED4E8((char*)self + 0x2c, table[idx]);
}
#pragma dont_inline off
