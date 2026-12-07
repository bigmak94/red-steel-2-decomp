// Magma "MGM:Font" glyph map, font object, font-file loader and text layout (packet D0711, 0x803ED4E8-0x803EF4F0).
// Speed mode = default "magma" profile (no extra header). Objects reached through vtables are modelled as classes of
// dummy virtual functions v0..vN (slot k = byte offset 8 + 4*k); the reader's read slots return the reader (chained reads).

// use_lmw_stmw off: the speed functions of this file save their registers with separate stw / _savegpr_N.
#pragma use_lmw_stmw off
// the glyph layout arithmetic is not fused into fmadds (separate fmuls/fadds in the original)
#pragma fp_contract off

struct FTGlyph {                                     // 0x20-byte glyph record (index << 5 from the glyph table at font+0x28)
    unsigned short u00, u02, u04;
    short u06, u08;                                  // offsets (signed)
    unsigned short adv0A;                            // advance (read as signed by the layout code, written unsigned by the loader)
    float f0C, f10, f14, f18;                        // texture coordinates
    unsigned short u1C;                              // texture (item) index
    float U0() const { return f0C; }                 // texture coordinates of the glyph box
    float V0() const { return f10; }
    float U1() const { return f14; }
    float V1() const { return f18; }
};
extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma new hook
struct FTMap {                                       // font+0x2C: 256 page pointers (0x400 bytes) + default glyph index
    unsigned short* pages[256];
    unsigned short dflt;                             // +0x400
    // sets the glyph index of character c; allocates the 256-entry page (filled with dflt) when missing
    inline void Set(unsigned short c, unsigned short v) {
        unsigned char hi = (unsigned long)c >> 8;
        if (pages[hi] == 0) {
            if (pages[hi] == 0) {
                pages[hi] = (unsigned short*)lbl_8054DA18(0x200, 0);
                for (long j = 0; j < 0x100; j++) pages[hi][j] = dflt;
            }
        }
        pages[hi][c % 256] = v;
    }
};
struct FTReader {                                    // font file reader object (vtable slot k at byte offset 8 + 4*k);
    virtual void v0(long del);                       // 0x08 deleting destructor           the read slots return the reader
    virtual FTReader* v1(long*);                     // 0x0c read 32-bit                   itself, so reads can be chained
    virtual FTReader* v2(unsigned long*);            // 0x10 read 32-bit
    virtual FTReader* v3(short*);                    // 0x14 read 16-bit signed
    virtual FTReader* v4(unsigned short*);           // 0x18 read 16-bit
    virtual FTReader* v5(unsigned char*);            // 0x1c read flag byte
    virtual FTReader* v6(unsigned char*);            // 0x20 read byte
    virtual FTReader* v7(float*);                    // 0x24 read float
    virtual FTReader* v8(unsigned char*);            // 0x28 read byte
    virtual FTReader* v9(void*, long);               // 0x2c read bytes
    void* src;                                       // +4 underlying stream
};
struct FTSrc {                                       // byte source object (resource manager slot 0x30)
    virtual void v0(long del); virtual void v1();
    virtual void v2();                               // 0x10 finish
};
struct FTStream {                                    // stream built on a source (new 0x10 bytes + fn_804006D0)
    virtual void v0(long del); virtual void v1();
    virtual long v2();                               // 0x10 open (nonzero = ok)
    virtual void v3();                               // 0x14 close
};
struct FTFontV {                                     // the font object seen through its vtable (slot 0x64 = v23)
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual long v23(void* file, void* out);         // 0x64 loads the extra data of newer file versions
};
struct FTObjV {                                      // object seen through its vtable (slot 0xCC = v49)
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); 
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); 
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); 
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); 
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); 
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); 
    virtual void v48(); 
    virtual void v49(void* o);
};
struct FTTex {                                       // texture/name object stored in the item pairs (vtable slot 2 = 0x10)
    virtual void v0(long del); virtual void v1();
    virtual void v2(void* name, void* str);          // 0x10 sets the texture name
};
struct FTMat {                                       // material object created per item (resource manager slot 0x44)
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(long del);                       // 0x14 destroy
};
struct FTMgr {                                       // global resource manager (fn_803EA0CC), vtable slot k at 8 + 4*k
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual FTSrc* v10(long);                        // 0x30 byte source object
    virtual FTTex* v11(long);                        // 0x34 texture object
    virtual FTReader* v12();                         // 0x38 file reader (as stored)
    virtual FTReader* v13();                         // 0x3c file reader (byte-swapped)
    virtual void v14();
    virtual FTMat* v15();                            // 0x44 material object
};
struct FTPair { FTTex* a; FTMat* b; };               // 8-byte pair stored in the font's item vector
extern "C" unsigned short fn_803ED4E8(void* map, unsigned short c);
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
    bool flag441;                                    // +0x441
    inline unsigned short GlyphIdx(unsigned short ch) { return fn_803ED4E8(&map, ch); }
};
struct FTWStr {                                      // MSL basic_string<wchar_t>, 12 bytes: word 0 bit 31 = heap form
    unsigned long w0;                                // short form: byte 0 = size, characters from +2
    unsigned long w1;                                // heap form: size
    unsigned short* w2;                              // heap form: data
    bool is_long() const { return *(const unsigned long*)this >> 31; }
    unsigned long size() const { return !is_long() ? (((unsigned char*)this)[0] & 0x7f) : w1; }
    unsigned short& operator[](unsigned long i) { return (!is_long() ? (unsigned short*)this + 1 : w2)[i]; }
};
union FTColor {                                     // RGBA colour word (4-byte aligned, copied as one word)
    unsigned long w;
    struct { unsigned char r, g, b, a; } c;
};
struct FTDrawPrm {                                   // draw parameters (passed by pointer)
    float scale;                                     // +0
    FTColor col;                                     // +4
    float spacing;                                   // +8
    unsigned char flags;                             // +0xC: bit 5 underline, bit 6 space-scaled shadow, bit 7 shadow pass
};

struct FTState {                                     // global text-layout state (lbl_8054EB28)
    char p00[0x9e];
    short vpH;                                       // +0x9E viewport height
    char p0A0[4];
    unsigned char depth;                             // +0xA4 colour stack depth
    char p0A5[3];
    FTColor stack[12];                               // +0xA8 colour stack
    unsigned char mode;                              // +0xD8 current display-config index
    char p0D9[3];
    long dc[24];                                     // +0xDC display-config table
    float lineA;                                     // +0x13C vertex z for config 0/1
    float lineB;                                     // +0x140 vertex z for the other configs
};
struct FTDev {                                       // global draw device (lbl_8054ECE0), vtable slot k at 8 + 4*k
    virtual void v0(); virtual void v1();
    virtual void v2(unsigned long cfg);              // 0x10 select display config
    virtual void v3(long a, long b);                 // 0x14
    virtual void v4(long a, long b);                 // 0x18
    virtual void v5();                               // 0x1C begin
    virtual void v6();                               // 0x20 end
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(void* tex);                     // 0x34 set texture
    virtual void v12();                              // 0x38 draw the quad
    virtual void v13(unsigned long state);           // 0x3C set render state
    virtual void v14(long i, float x, float y, float z);   // 0x40 vertex position
    virtual void v15(long i, FTColor* col);          // 0x44 vertex colour
    virtual void v16(long i, float u, float v);      // 0x48 vertex texture coordinate
};

extern char lbl_8049C8C8[];                          // font vtable (primary base)
extern char lbl_8049C948[];                          // string table used by the loader
extern char* lbl_8054D9B4;                           // pointer to the magic string compared by fn_803EEA10
extern unsigned long lbl_805511F0;                   // class id (font subclass)
extern void (*lbl_8054DA1C)(void*);                  // Magma delete hook
extern FTState* lbl_8054EB28;                        // global text-layout state object (colour stack, sizes)
extern FTDev* lbl_8054ECE0;                          // global draw device object (virtual slots 0x10..0x48)
extern unsigned long lbl_805510B0, lbl_80551070;     // draw state values
extern float lbl_80551210;                           // float pool of the layout code: 0.25, 0.0, 0.5, 1.5, 1.0
#define K (&lbl_80551210)

extern "C" {
void fn_803ECF68(void* self);                        // font base constructor
void fn_803ECFCC(void* self, short del);             // font base destructor
void fn_803A1D40(void* vec);                         // vector constructor (font+0x434)
void fn_803A0DE0(void* vec, short del);              // vector destructor
void fn_803DEF94(void* vec, unsigned long n, unsigned char* v);  // vector insert-n
FTMgr* fn_803EA0CC();                                // global resource manager
char* fn_803E11DC(char* fmt, ...);                   // sprintf into a static buffer ("FontMaterial_%d_%d")
void fn_8039FB8C(void* out, void* in);               // string constructor
void fn_803E2250(void* a, void* b, long c, void* d, long e);     // string/layout helper
void fn_8038F8CC(void* s, long del);                 // temp string destructor
void* fn_803CE564(void* a, char* b, long c);
void fn_803CE884(void* a, void* b);
void* fn_804006D0(void* self, void* f, void* g);     // stream constructor (returns self)
long fn_803E21BC(long n, void* s);
void fn_80404504(void* out, void* in);               // string (MgmString) constructor
void fn_803ED0C8(void* self, unsigned short v);
void fn_803EF4F0(void* self, short del);             // destructor of the 12-byte layout list object
void fn_803EE5C8(void* h);                           // constructor of the 12-byte layout list object
long strcmp(const char* a, const char* b);
unsigned short fn_803EF4E0(FTFont* self, unsigned short* table, long idx, void* ctx, long z, unsigned char* fa,
                           unsigned char* fb, long* pc, long* pd);
void fn_803EF378(FTFont* self, long n);
long fn_803EEA10(FTFont* self, void* reader, void* name, short* ver);
}

// 0x803ED4E8: glyph index of a 16-bit character code (page table in the first argument); the original is called
// out of line from the later functions of the file, so inlining is switched off for it
#pragma dont_inline on
extern "C" unsigned short fn_803ED4E8(void* map, unsigned short c) {
    FTMap* m = (FTMap*)map;
    unsigned short* p = m->pages[(unsigned long)c >> 8];
    if (p == 0) return 0;
    return p[c % 256];
}
#pragma dont_inline off

// 0x803ED528: builds the character map pages of a font (map = font+0x2C). n <= 0x6E: ASCII page 0 (c-0x20);
// otherwise each page is queried from the source (virtual slot 0x1C: page valid, 0x18: glyph value).
extern "C" void fn_803ED528(void* mapp, FTReader* src, short n) {
    FTMap* m = (FTMap*)mapp;
    if (n > 0x6e) {
        unsigned char flag = 0;
        unsigned short v;
        for (long hi = 0; hi < 0x100; hi++) {
            src->v5(&flag);
            if ((signed char)flag == 0) continue;
            for (long lo = 0; lo < 0x100; lo++) {
                src->v4(&v);
                m->Set(lo + hi * 256, v);
            }
        }
    } else {
        for (unsigned long c = 0x20; c < 0x100; c++) {
            m->Set(c, c - 0x20);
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
// NONMATCHING: 98.8% the original reloads nItems after the loop (one lwz more: here the loop condition's load is reused); logic verified
extern "C" FTFont* fn_803ED93C(FTFont* self, short del) {
    if (self) {
        self->vptr = lbl_8049C8C8;
        self->vptrB = lbl_8049C8C8 + 0x44;
        for (unsigned long i = 0; i < self->nItems; i++) {
            if (self->items[i]->a) self->items[i]->a->v0(1);
            if (self->items[i]->b) self->items[i]->b->v3(1);
            if (self->items[i]) lbl_8054DA1C(self->items[i]);
        }
        { unsigned long n = self->nItems; self->nItems = self->nItems - n; }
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
    unsigned short ch = (*s)[i];
    unsigned short g = fn_803ED4E8((char*)self + 0x2c, ch);
    return self->glyphs[g].adv0A;
}

// 0x803EDAF4: draws a string as glyph quads through the draw device: per character a quad (position through slot 0x40,
// texture coordinates 0x48, colours 0x44, draw 0x38), an optional shadow quad (prm bit 7) and, after the loop, an optional
// underline bar (prm bit 5). prm: scale, colour, spacing, flags (bit 6: shadow offset = 0.25 * space advance * scale).
// NONMATCHING: 95.3% float/int register numbering (the original keeps shadowOff/x1/x0 above penX/penY/lineH and y0/y1 lowest)
// and the hoisted pool constants are loaded one statement earlier; same instructions otherwise, logic verified block by block
extern "C" void fn_803EDAF4(FTFont* self, unsigned short* text, long x, long y, FTDrawPrm* prm, long a5, long a6,
                            long maxChars, float space) {
    char sp24[12];
    FTColor sp20;
    long sp1C;
    long sp18;
    FTColor sp14;
    unsigned char sp11;
    unsigned char sp10;
    lbl_8054ECE0->v13(lbl_805510B0);
    lbl_8054ECE0->v3(a5, a6);
    lbl_8054ECE0->v4(0, 0);
    lbl_8054ECE0->v2(lbl_8054EB28->dc[lbl_8054EB28->mode]);
    lbl_8054ECE0->v5();
    float penX = (float)x;
    float penY = (float)(lbl_8054EB28->vpH - y);
    float lineH;
    long cfg = lbl_8054EB28->dc[lbl_8054EB28->mode];
    if (!(cfg != 0 && cfg != 1)) lineH = lbl_8054EB28->lineA;
    else lineH = lbl_8054EB28->lineB;
    float shadowOff;
    if ((prm->flags >> 6) & 1) shadowOff = K[0] * (float)(short)self->glyphs[self->GlyphIdx(0x20)].adv0A * prm->scale;
    else shadowOff = K[1];
    // colour: push a copy of the top entry, multiply its channels by the colour of prm (/255), read it, pop
    FTState* st = lbl_8054EB28;
    st->depth++;
    *(FTColor*)((char*)st + st->depth * 4 + 0xa8) = *(FTColor*)((char*)st + (st->depth - 1) * 4 + 0xa8);
    sp14 = prm->col;
    FTColor* top = (FTColor*)((char*)lbl_8054EB28 + lbl_8054EB28->depth * 4 + 0xa8);
    top->c.a = (unsigned long)(top->c.a * sp14.c.a) / 255;
    top->c.b = (unsigned long)(top->c.b * sp14.c.b) / 255;
    top->c.g = (unsigned long)(top->c.g * sp14.c.g) / 255;
    top->c.r = (unsigned long)(top->c.r * sp14.c.r) / 255;
    sp20 = *(FTColor*)((char*)lbl_8054EB28 + lbl_8054EB28->depth * 4 + 0xa8);
    lbl_8054EB28->depth--;
    fn_803EE5C8(sp24);
    sp11 = 0;
    sp1C = 0;
    sp18 = 0;
    float m2 = K[2];
    float m3 = K[3];
    long i;
    unsigned short* p = text;
    for (i = 0; i < maxChars; i++, p++) {
        if ((long)*p == 0xd || (long)*p == 0xa) continue;
        sp10 = 0;
        unsigned short g = fn_803EF4E0(self, text, i, sp24, 0, &sp10, &sp11, &sp1C, &sp18);
        unsigned long ti = self->glyphs[g].u1C * 4;
        lbl_8054ECE0->v11((*(FTPair**)((char*)self->items + ti))->b);
        float x0 = penX + prm->scale * (float)self->glyphs[g].u06;
        float x1 = penX + prm->scale * (float)(self->glyphs[g].u06 + self->glyphs[g].u02);
        float y0 = penY - prm->scale * (float)self->glyphs[g].u08;
        float y1 = penY - prm->scale * (float)(self->glyphs[g].u08 - self->glyphs[g].u04);
        lbl_8054ECE0->v14(0, (x0 + shadowOff) - m2, y0 - m2, lineH);
        lbl_8054ECE0->v16(0, self->glyphs[g].U0(), self->glyphs[g].V0());
        lbl_8054ECE0->v14(1, (x1 + shadowOff) - m2, y0 - m2, lineH);
        lbl_8054ECE0->v16(1, self->glyphs[g].U1(), self->glyphs[g].V0());
        lbl_8054ECE0->v14(2, x1 - m2, y1 - m2, lineH);
        lbl_8054ECE0->v16(2, self->glyphs[g].U1(), self->glyphs[g].V1());
        lbl_8054ECE0->v14(3, x0 - m2, y1 - m2, lineH);
        lbl_8054ECE0->v16(3, self->glyphs[g].U0(), self->glyphs[g].V1());
        long j;
        for (j = 0; j < 4; j++) lbl_8054ECE0->v15(j, &sp20);
        lbl_8054ECE0->v12();
        if ((prm->flags >> 7) & 1) {
            float sx1 = penX + prm->scale * (m2 + (float)self->glyphs[g].u06);
            float sx0 = penX + prm->scale * (m3 + (float)(self->glyphs[g].u06 + self->glyphs[g].u02));
            float sy0 = penY - prm->scale * (m2 + (float)self->glyphs[g].u08);
            float sy1 = penY - prm->scale * ((float)(self->glyphs[g].u08 - self->glyphs[g].u04) - m2);
            lbl_8054ECE0->v11((*(FTPair**)((char*)self->items + ti))->b);
            lbl_8054ECE0->v14(0, (sx1 + shadowOff) - m2, sy0 - m2, lineH);
            lbl_8054ECE0->v16(0, self->glyphs[g].U0(), self->glyphs[g].V0());
            lbl_8054ECE0->v14(1, (sx0 + shadowOff) - m2, sy0 - m2, lineH);
            lbl_8054ECE0->v16(1, self->glyphs[g].U1(), self->glyphs[g].V0());
            lbl_8054ECE0->v14(2, sx0 - m2, sy1 - m2, lineH);
            lbl_8054ECE0->v16(2, self->glyphs[g].U1(), self->glyphs[g].V1());
            lbl_8054ECE0->v14(3, sx1 - m2, sy1 - m2, lineH);
            lbl_8054ECE0->v16(3, self->glyphs[g].U0(), self->glyphs[g].V1());
            for (j = 0; j < 4; j++) lbl_8054ECE0->v15(j, &sp20);
            lbl_8054ECE0->v12();
        }
        if ((long)*p == 0x20) penX += prm->spacing + (space + prm->scale * (float)(short)self->glyphs[g].adv0A);
        else penX += prm->spacing + prm->scale * (float)(short)self->glyphs[g].adv0A;
    }
    if ((prm->flags >> 5) & 1) {
        float ux0 = (float)x + prm->scale * (float)self->glyphs[self->GlyphIdx(text[0])].u06;
        float ux1 = penX - prm->spacing;
        float hh = K[2] * self->f20;
        float uy0 = penY - (self->f1C - hh) * prm->scale;
        float uy1 = penY - (self->f1C + hh) * prm->scale;
        ux0 -= K[2];
        ux1 -= K[2];
        uy0 -= K[2];
        uy1 -= K[2];
        if (uy0 - uy1 < K[4]) uy1 = K[4] + uy0;
        lbl_8054ECE0->v13(lbl_80551070);
        lbl_8054ECE0->v11(0);
        lbl_8054ECE0->v14(0, ux0, uy0, lineH);
        lbl_8054ECE0->v14(1, ux1, uy0, lineH);
        lbl_8054ECE0->v14(2, ux1, uy1, lineH);
        lbl_8054ECE0->v14(3, ux0, uy1, lineH);
        long k;
        for (k = 0; k < 4; k++) lbl_8054ECE0->v15(k, &sp20);
        lbl_8054ECE0->v12();
    }
    lbl_8054ECE0->v6();
    void* o = sp24;
    if (o) if (o) if (o) if (o) fn_803EF4F0(o, 0);
}

// 0x803EE5C8: list head init: { 0, 0, &self + 4 }
extern "C" void fn_803EE5C8(void* h) {
    unsigned long* p = (unsigned long*)h;
    p[0] = 0;
    p[1] = 0;
    p[2] = (unsigned long)h + 4;
}

// 0x803EE5E0: for each of the n440 items, creates a new material object (resource manager slot 0x44), looks up the item's
// name in the font name table ("FontMaterial_%d_%d", fn_803E11DC) and stores the object in the item's second word. Returns 1.
// NONMATCHING: 95.6% register numbering only (the original gives off/lbl/lis the high registers and k the lowest; same instructions, logic verified)
extern "C" long fn_803EE5E0(FTFont* self, void* unused, long a3) {
    long k = 0;
    unsigned long off = 0;
    long n = self->n440;
    if (n > 0) {
        char tmpA[12];
        char tmpB[12];
        char* pB = tmpB;
        char* pA = tmpA;
        for (; k < self->n440; k++) {
            FTMat* obj = fn_803EA0CC()->v15();
            fn_8039FB8C(tmpA, fn_803E11DC(lbl_8049C948, self->unk8, k));
            fn_803E2250(tmpB, obj, a3, tmpA, 0);
            fn_8038F8CC(pB, 0);
            void* tex = fn_803CE564((*(FTPair**)((char*)self->items + off))->a, lbl_8049C948 + 0x13, 2);
            fn_803CE884(obj, tex);
            (*(FTPair**)((char*)self->items + off))->b = obj;
            fn_8038F8CC(pA, 0);
            off += 4;
        }
    }
    return 1;
}

// 0x803EE6EC: width of a wide string in font units (sum of advances of the glyphs that exist); stops at a control character (< 0x20)
extern "C" long fn_803EE6EC(FTFont* self, FTWStr* s) {
    long width = 0;
    for (long i = 0; i < (long)s->size(); i++) {
        unsigned short ch = (*s)[i];
        if (ch < 0x20) break;
        unsigned short g = self->GlyphIdx(ch);
        if (g <= self->u24) width += (short)self->glyphs[g].adv0A;
    }
    return width;
}

// 0x803EE7C0: swap-and-dispatch: b->vtbl[0xCC](b, a)
extern "C" void fn_803EE7C0(void* a, FTObjV* b) { b->v49(a); }

// 0x803EE7DC: identical to fn_803EE7C0
extern "C" void fn_803EE7DC(void* a, FTObjV* b) { b->v49(a); }

// 0x803EE7F8: empty
extern "C" void fn_803EE7F8() {}

// 0x803EE7FC: opens a font file: a stream is built over a source object from the resource manager, parsed by fn_803EEA10
// and released again; a version >= 0x82 also calls the font's virtual slot 0x64 (file, out).
extern "C" long fn_803EE7FC(FTFont* self, void* file, void* name, void* out) {
    if (file == 0 || name == 0) return 0;
    unsigned long tmp;
    fn_80404504(&tmp, name);
    self->unk8 = (void*)tmp;
    FTStream* reader;
    FTSrc* obj = fn_803EA0CC()->v10(3);
    if (obj == 0) return 0;
    reader = (FTStream*)lbl_8054DA18(0x10, 0);
    if (reader != 0) reader = (FTStream*)fn_804006D0(reader, file, obj);
    if (reader->v2() != 0) {
        short ver = 0;
        if (fn_803EEA10(self, reader, file, &ver) == 0) {
            obj->v2();
            if (obj != 0) obj->v0(1);
            return 0;
        }
        reader->v3();
        if (reader != 0) reader->v0(1);
        if (obj != 0) obj->v0(1);
        if (ver >= 0x82) {
            if (((FTFontV*)self)->v23(file, out) == 0) return 0;
        }
    } else {
        if (reader != 0) reader->v0(1);
        if (obj != 0) obj->v0(1);
        return 0;
    }
    return 1;
}

// 0x803EEA10: parses a font file (reader = stream, name = font name, ver = out: format version): magic check, name,
// glyph table (0x20-byte records), character map, texture items. Only version 0xA0 passes; older branches are kept.
// NONMATCHING: 99.8% register allocation of the last item loop (k/zero/tex/b3 registers), same instructions; logic verified
extern "C" long fn_803EEA10(FTFont* self, void* reader, void* name, short* ver) {
    char magic[12];
    char sp54[12];
    unsigned long l2;
    long u4c, u48, u44, u40, u3c;
    unsigned long sp38;
    float sp34, sp30, sp2c, sp28;
    unsigned long l3;
    unsigned long hname;
    unsigned short tag, nameLen, sp1A, sp18, sp16, sp14;
    short sp12, sp10;
    unsigned short spE, spC;
    signed char spB;
    unsigned char spA, sp9, sp8;
    if (reader == 0) return 0;
    FTReader* f = fn_803EA0CC()->v12();
    if (f == 0) return 0;
    f->src = reader;
    f->v9(magic, 0xb);
    if (strcmp(magic, lbl_8054D9B4) != 0) {
        if (f != 0) f->v0(1);
        return 0;
    }
    f->v3(ver);
    f->v4(&tag);
    if (tag == 0) {
        if (*ver >= 0x8d) {
            if (f != 0) f->v0(1);
            return 0;
        }
    } else if ((unsigned char)((tag & 0xff00) >> 8) != 0xab) {
        if (f != 0) f->v0(1);
        f = fn_803EA0CC()->v13();
        if (f == 0) return 0;
        f->src = reader;
        unsigned char sw = ((unsigned char*)ver)[0];
        ((unsigned char*)ver)[0] = ((unsigned char*)ver)[1];
        ((unsigned char*)ver)[1] = sw;
    }
    switch (*ver) { case 0xa0: break; default: if (f != 0) f->v0(1); return 0; }
    if (*ver >= 0x94) f->v4(&nameLen);
    else nameLen = 0x40;
    char* buf = (char*)lbl_8054DA18(nameLen + 1, 0);
    buf[nameLen] = 0;
    f->v9(buf, nameLen);
    fn_80404504(&hname, buf);
    self->unk8 = (void*)hname;
    if (buf != 0) lbl_8054DA1C(buf);
    if (*ver >= 0x8f) {
        f->v2(&l2);
        if (l2 != 0) {
            char* b2 = (char*)lbl_8054DA18(l2 + 1, 0);
            b2[l2] = 0;
            f->v9(b2, l2);
            if (b2 != 0) lbl_8054DA1C(b2);
        }
    }
    u4c = 0x40; u48 = 0x40; u44 = 0x400; u40 = 0x400; u3c = 1;
    if (*ver >= 0x91) {
        f->v1(&u4c);
        f->v1(&u48);
        f->v1(&u44);
        f->v1(&u40);
        f->v1(&u3c);
    }
    if (*ver >= 0x8e) {
        f->v8((unsigned char*)&spB);
        self->flag441 = (spB == 1);
    }
    f->v6(&self->b14);
    if (*ver >= 0x8c) {
        f->v6(&self->b15);
        f->v6(&self->b16);
        f->v6(&self->b17);
        f->v6(&self->b18);
    }
    if (*ver < 0xa0) {
        f->v2(&sp38);
    } else {
        f->v6(&spA);
        while (spA-- != 0) {
            f->v8(&sp9);
        }
    }
    if (*ver > 0x6e) f->v4(&sp1A);
    else sp1A = 0xe0;
    fn_803ED0C8(self, sp1A);
    if (*ver >= 0x96) {
        unsigned short k;
        for (k = 0; k < self->u24; k++) {
            f->v4(&sp18);
            f->v4(&sp16)->v4(&sp14);
            f->v3(&sp12)->v3(&sp10);
            f->v4(&spE);
            f->v7(&sp34)->v7(&sp30)->v7(&sp2c)->v7(&sp28);
            f->v4(&spC);
            if (*ver < 0xa0) {
                sp34 -= (float)spC;
                sp30 -= (float)spC;
                sp2c -= (float)spC;
                sp28 -= (float)spC;
            }
            self->glyphs[k].u00 = sp18;
            self->glyphs[k].u02 = sp16;
            self->glyphs[k].u04 = sp14;
            self->glyphs[k].u06 = sp12;
            self->glyphs[k].u08 = sp10;
            self->glyphs[k].adv0A = spE;
            self->glyphs[k].f0C = sp34;
            self->glyphs[k].f10 = sp30;
            self->glyphs[k].f14 = sp2c;
            self->glyphs[k].f18 = sp28;
            self->glyphs[k].u1C = spC;
        }
    }
    fn_803ED528(&self->map, f, *ver);
    f->v7(&self->f1C);
    f->v7(&self->f20);
    sp8 = 1;
    if (*ver > 0x6e) {
        f->v6(&sp8);
        if (sp8 < 1) {
            if (f != 0) f->v0(1);
            return 0;
        }
    }
    fn_803EF378(self, sp8);
    long k;
    for (k = 0; k < self->n440; k++) {
        FTTex* tex = fn_803EA0CC()->v11(2);
        self->items[k]->a = tex;
        if (*ver >= 0x90) {
            f->v2(&l3);
            char* b3 = (char*)lbl_8054DA18(l3 + 1, 0);
            b3[l3] = 0;
            f->v9(b3, l3);
            tex->v2(name, b3);
            if (b3 != 0) lbl_8054DA1C(b3);
        }
    }
    if (*ver >= 0x82) {
        f->v9(sp54, 0xa);
        self->n430 = fn_803E21BC(0xc, sp54);
    }
    if (f != 0) f->v0(1);
    return 1;
}


// 0x803EF378: sets the byte count (n440) and resizes the item vector; each item is a new 8-byte pair
// NONMATCHING: 98.1% the original reloads nItems after the first loop (here the condition's load is reused, which shifts r4/r5 and the loop counter register); logic verified
extern "C" void fn_803EF378(FTFont* self, long n) {
    self->n440 = (unsigned char)n;
    for (unsigned long i = 0; i < self->nItems; i++) {
        if (self->items[i]->a) self->items[i]->a->v0(1);
        if (self->items[i]->b) self->items[i]->b->v3(1);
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
extern "C" unsigned short fn_803EF4E0(FTFont* self, unsigned short* table, long idx, void* ctx, long z, unsigned char* fa,
                                      unsigned char* fb, long* pc, long* pd) {
    return fn_803ED4E8((char*)self + 0x2c, table[idx]);
}
#pragma dont_inline off
