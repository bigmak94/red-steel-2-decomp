// Render string (STR2) script parsers and letter-table helpers, 0x80279ABC-0x8027B250: STR_i32_* / STR2_Read*
// parameter readers, the letter-run lookups fn_80279C20/D0C/DFC, string insert fn_80279F00 (via fn_80279E58),
// the material accessors and the flag words at STR2 block +0x40/+0x44.
// STR2 data block lbl_8054E168 (see render_80277E20.cpp): +0x08 letter buffer (u16), +0x0C u16 n1,
// +0x10 table1 (0x48-byte entries: flags @0x0C, letter offset h10 @0x10, letter count h12 @0x12),
// +0x1C K3D_material*, +0x40/+0x44 flag words.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                  // K3D heap manager
extern void* lbl_8054E168;                        // STR2 data block

#define STR2_B(T, off) (*(T*)((char*)lbl_8054E168 + (off)))

struct STR2_E1 { char p0[0x0c]; unsigned long fl; unsigned short h10; unsigned short h12; char p14[4]; float t; char rest[0x2c]; };
// String record (table1 entry, 0x48 bytes; see render_80277E20.cpp)
struct STR2_tt_String_ {
    MTH_tt_Vector3 pos;      // 0x00
    unsigned long fl;        // 0x0c
    unsigned short h10;      // 0x10 first letter
    unsigned short h12;      // 0x12 letter count
    unsigned char b14, b15, b16, layer;
    float t;                 // 0x18
    float f1c;               // 0x1c text width (after layout)
    float f20;               // 0x20 text height
    float f24;               // 0x24 wrap / box width (0 = none)
    float f28;               // 0x28 box height (0 = text height)
    float f2c;               // 0x2c frame margin x
    float f30;               // 0x30 frame margin y
    unsigned long bgc;       // 0x34 frame colour
    unsigned short bgs;      // 0x38 frame sprite (0 = no frame)
    unsigned char bgf;       // 0x3a
    unsigned char j3b;       // 0x3b horizontal justification: 0 left, 1 centre, 2 right, 3 justified
    unsigned char j3c;       // 0x3c vertical justification: 0 top, 1 centre, 2 bottom
    char p3d[3];
    void* mat;               // 0x40
    unsigned char b44;
    char p45[3];
};

static inline STR2_E1* STR2_Entry(long idx) { return (STR2_E1*)((char*)STR2_B(char*, 0x10) + idx * 0x48); }

extern void* lbl_8054E178;                        // K3D state object
struct K3D_VB2 { unsigned long ul0; char p4[4]; unsigned long ul8; char pc[8]; unsigned long ul14; char p18[4];
    unsigned long ul1c; unsigned long ul20; char p24[4]; unsigned long ul28; unsigned long ul2c; unsigned long ul30; };
// Render group (0x28 bytes): +0 used, +4 id, +0x14/+0x18 textures, +0x1C u32, +0x20/+0x22/+0x24 u16 keys.
struct K3D_2DGroup { unsigned long used; long id; char p8[4]; unsigned long ulC; unsigned short h10; char p12[2];
    unsigned long a14; unsigned long b18; unsigned long c1c; unsigned short d20; unsigned short e22; unsigned short f24; char p26[2]; };
// Letter / sprite quad of the 2D renderer (0x34 bytes): x,y position, z kind (1.0 space, 2.0 frame quad), w,h size,
// line index at +0x32 (set by the string layout).
struct K3D_2DQuad { float x; float y; float z; char pc[8]; float w; float h; char p1c[0x16]; unsigned short line; };
struct K3D_2DRenderer {
    char pad[0x15c];
    K3D_2DQuad* m_quads;          // 0x15c quad pool (freed in Clean)
    char p160[0x10];
    unsigned long m_nQuads;       // 0x170
    char p174[4];
    unsigned long m_flags;        // 0x178
    unsigned long m_nGroups;      // 0x17c
    K3D_2DGroup m_groups[200];    // 0x180
    K3D_2DGroup* m_cur;           // 0x20c0
    char p20c4[0x216c - 0x20c4];
    K3D_VB2* m_vb[2];             // 0x216c
    char p2174[8];
    unsigned long m_base;         // 0x217c locked buffer base address
    unsigned long m_2180;
    unsigned long m_2184;
    char p2188[0x10];
    unsigned long m_locked[2];    // 0x2198
    char p21a0[8];
    unsigned long m_21a8;
    void Release();
    void Clean();
    void Lock(unsigned short flags);
    void AddSpriteToList(float x, float y, float w, float h, unsigned long color, float kind, struct MTH_tt_Vector4* uv,
                         struct K3D_material* mat, unsigned short font, unsigned long* list, unsigned short line);
};
struct K3D_HW_ { char pad[0x178]; unsigned long flags; };
#define K3D_HW() (*(K3D_HW_**)((char*)lbl_8054E178 + 0x19E74))
#define STR2_R (*(K3D_2DRenderer**)((char*)lbl_8054E178 + 0x19E74))

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void* fn_802AB9F8(void* d, const void* s, unsigned long n);      // memmove
extern "C" void fn_800403C4(void* heap, void* p);                           // heap free
extern "C" unsigned short* fn_8001CBD8(void* heap, unsigned long n);        // heap alloc (u16 buffer)
extern "C" long fn_8003C100(const unsigned short* s);                       // wcslen
extern "C" unsigned long fn_80026B40(unsigned long v);
int STR_i32_Readu32hex(unsigned short* p, unsigned short* end, unsigned long* out);
int STR2_i32_Readi32(unsigned short* p, unsigned short* end, long* out);
int STR2_i32_ReadUnknow(unsigned short* p, unsigned short* end);
int STR2_BeforeAddLetters(int n);
void STR2_ShiftLetters(int at, int n);
unsigned short* STD_wcscpy(unsigned short* d, const unsigned short* s);
// NONMATCHING: 98.7% register allocation only (the entry pointer e takes r31 where the original has idx; every instruction matches)
extern "C" void fn_80279F00(long idx, long code, unsigned short* text);
extern "C" long fn_80279DFC(long idx);
extern "C" long fn_80279C20(long idx, long id);
extern "C" long fn_80279D0C(long idx, long target);

int STR_i32_ReadJustificationParam(unsigned short* a, unsigned short* end, STR2_tt_String_* s) {
    unsigned short* start = a;
    while (*a != '/' && *a != 0 && a < end) {
        if (*a == 'x') {
            unsigned short c2 = a[1];
            if (c2 == 'l') s->j3b = 0;
            else if (c2 == 'c') s->j3b = 1;
            else if (c2 == 'r') s->j3b = 2;
            else if (c2 == 'j') s->j3b = 3;
        }
        if (a[0] == 'y') {
            unsigned short c2 = a[1];
            if (c2 == 't') s->j3c = 0;
            else if (c2 == 'c') s->j3c = 1;
            else if (c2 == 'b') s->j3c = 2;
        }
        a++;
    }
    return a - start;
}

int STR2_ReadAlpha(unsigned short* p, unsigned short* end, unsigned long* out) {
    int r = STR_i32_Readu32hex(p, end, out);
    unsigned long v = (*out & 0xff) << 24;
    *out = v;
    v = fn_80026B40(v);
    *out = v & 0xff;
    return r;
}

int STR2_ReadColor(unsigned short* p, unsigned short* end, unsigned long* out) {
    unsigned long v;
    int r = STR_i32_Readu32hex(p, end, out);
    v = *out;
    v = fn_80026B40(v);
    *out = v & 0xffffff00;
    return r;
}

// Position of the first entry-N occurrence keyed by "/M<n>" or "/m<n>" tags; -1 when not found.
extern "C" long fn_80279C20(long idx, long id) {
    STR2_E1* e = STR2_Entry(idx);
    unsigned short* start;
    unsigned short* p;
    unsigned short* end;
    start = (unsigned short*)(STR2_B(char*, 0x08) + e->h10 * 2);
    end = (unsigned short*)((char*)start + e->h12 * 2);
    p = start;
    while (p < end && *p != 0) {
        if (*p == '/') {
            unsigned short c2 = p[1];
            p += 2;
            if (c2 == 'M' || c2 == 'm') {
                long tmp;
                int ret = STR2_i32_Readi32(p, end, &tmp);
                p += ret + 1;
                if (id == tmp) return p - start;
            } else {
                p += STR2_i32_ReadUnknow(p, end) + 1;
            }
        } else {
            p++;
        }
    }
    return -1;
}

// Letter-run lookup: counts plain letters and "/&" (char code) tags up to the target-th one and returns its position;
// any other tag is skipped (the scan continues at the TAG character, not after it: p++, then STR2_i32_ReadUnknow).
extern "C" long fn_80279D0C(long idx, long target) {
    STR2_E1* e = STR2_Entry(idx);
    unsigned short* p;
    unsigned short* end;
    unsigned short* start;
    long cnt;
    start = (unsigned short*)(STR2_B(char*, 0x08) + e->h10 * 2);
    end = (unsigned short*)((char*)start + e->h12 * 2);
    p = start;
    cnt = 0;
    while (p < end && *p != 0) {
        if (*p == '/') {
            if (p[1] == '&') {
                if (cnt == target) return p - start;
                cnt++;
            }
            p++;
            p += STR2_i32_ReadUnknow(p, end) + 1;
        } else {
            if (cnt == target) return p - start;
            cnt++;
            p++;
        }
    }
    return p - start;
}

// Number of characters of entry idx up to its NUL (bounded by h12).
extern "C" long fn_80279DFC(long idx) {
    STR2_E1* e = STR2_Entry(idx);
    unsigned short* p;
    unsigned short* end;
    unsigned short* start;
    start = (unsigned short*)(STR2_B(char*, 0x08) + e->h10 * 2);
    end = (unsigned short*)((char*)start + e->h12 * 2);
    p = start;
    while (p < end && *p != 0) p++;
    return p - start;
}

// Copies the string of entry src into a temp buffer and inserts it into entry dst at position code.
extern "C" void fn_80279E58(long dst, long code, long src) {
    if (src >= (long)STR2_B(unsigned short, 0x0c)) return;
    STR2_E1* e = STR2_Entry(src);
    if (((e->fl & 2) | 1) == 0) return;
    unsigned short* buf = fn_8001CBD8(lbl_804A807C, e->h12 + 1);
    STD_wcscpy(buf, (unsigned short*)(STR2_B(char*, 0x08) + e->h10 * 2));
    fn_80279F00(dst, code, buf);
    fn_800403C4(lbl_804A807C, buf);
}

// Inserts text (wide, NUL-terminated) into entry idx at letter position code (ranges: >=0x4E20 absolute,
// >0x2710 tag-relative via fn_80279C20, >=0 via fn_80279D0C, negative = append).
extern "C" void fn_80279F00(long idx, long code, unsigned short* text) {
    if (idx < 0) return;
    if (idx >= (long)STR2_B(unsigned short, 0x0c)) return;
    STR2_E1* e = STR2_Entry(idx);
    if (!(e->fl & 3)) return;
    long cur = fn_80279DFC(idx);
    if (code >= 0x4e20) {
        idx = code - 0x4e20;
    } else if (code > 0x2710) {
        idx = fn_80279C20(idx, code - 0x2710);
    } else if (code >= 0) {
        idx = fn_80279D0C(idx, code);
    } else {
        idx = cur;
    }
    if (idx < 0 || idx >= (long)e->h12) return;
    {
        long wlen = fn_8003C100(text);
        if (wlen + cur + 1 > (long)e->h12) {
            if (!STR2_BeforeAddLetters((int)wlen)) return;
            unsigned short h10 = e->h10;
            STR2_ShiftLetters((int)(h10 + idx), (int)wlen);
            e->h10 = h10;
            e->h12 = (unsigned short)(e->h12 + (unsigned short)wlen);
        } else {
            char* s0 = STR2_B(char*, 0x08) + e->h10 * 2;
            unsigned long tail = (unsigned long)(cur - idx) + 1;
            fn_802AB9F8(s0 + idx * 2 + wlen * 2, s0 + idx * 2, tail * 2);
        }
        memcpy(STR2_B(char*, 0x08) + e->h10 * 2 + idx * 2, text, wlen * 2);
    }
}

// Letter pointer of entry idx, or NULL when the entry is not active.
extern "C" unsigned short* fn_8027A07C(long idx) {
    if (idx >= (long)STR2_B(unsigned short, 0x0c)) return 0;
    STR2_E1* e = STR2_Entry(idx);
    if (((e->fl & 2) | 1) != 0) return (unsigned short*)(STR2_B(char*, 0x08) + e->h10 * 2);
    return 0;
}

K3D_material* STR2_GetMaterial() {
    if (lbl_8054E168 != 0) return *(K3D_material**)((char*)lbl_8054E168 + 0x1c);
    return 0;
}

// Binds material m as the STR2 font source: resets the STR2 state, allocates the per-font tables and fills them;
// returns the number of fonts that resolved (0 when m is already the bound material).
struct K3D_tt_DumObj_;
struct STR2_tdst_Data_;
struct K3D { void DO_NeedGeom(K3D_tt_DumObj_* d, unsigned long a, unsigned long b, unsigned long c);
             void DO_NeedElem(K3D_tt_DumObj_* d, unsigned long a, unsigned long b); };
extern char STR2_gt_Data[0x58];
void STR2_Reinit(STR2_tdst_Data_* d);
unsigned long STR2_pt_GetFontDesc(K3D_material* m, unsigned long i);
extern "C" void* fn_800D196C(const char* fmt, ...);
int STR2_SetMaterial(K3D_material* m) {
    if (STR2_B(K3D_material*, 0x1c) == m) return 0;
    STR2_Reinit((STR2_tdst_Data_*)STR2_gt_Data);
    STR2_B(K3D_material*, 0x1c) = m;
    STR2_B(unsigned long, 0x28) = *(unsigned short*)((char*)m + 0x2);
    STR2_B(void*, 0x20) = fn_8001CBD8(lbl_804A807C, (*(unsigned short*)((char*)m + 0x2)) << 2);
    STR2_B(void*, 0x24) = fn_8001CBD8(lbl_804A807C, (*(unsigned short*)((char*)m + 0x2)) << 2);
    memset(STR2_B(void*, 0x20), 0, (*(unsigned short*)((char*)m + 0x2)) << 2);
    unsigned long i = 0;
    int nonzero = 0;
    while ((long)i < (long)*(unsigned short*)((char*)m + 0x2)) {
        ((unsigned long*)STR2_B(char*, 0x20))[i] = STR2_pt_GetFontDesc(m, i);
        if (((unsigned long*)STR2_B(char*, 0x20))[i]) nonzero++;
        i++;
    }
    K3D_tt_DumObj_* d = (K3D_tt_DumObj_*)((char*)lbl_8054E168 + 0x2c);
    ((K3D*)lbl_8054E178)->DO_NeedGeom(d, *(unsigned short*)((char*)m + 0x2), 0x200, 0x200);
    for (long j = 0; j < *(unsigned short*)((char*)m + 0x2); j++)
        ((K3D*)lbl_8054E178)->DO_NeedElem(d, j, 0x40);
    return nonzero;
}

// ---- STR2_BuildGeomForString ----
// glyph record (0x20 bytes): u0 u1 v0 v1 (the sprite uv rectangle), x offset, y offset, advance
struct STR2_Glyph { float u0, u1, v0, v1, offX, offY, adv; float f1c; };
struct STR2_GlyphHash { unsigned short glyph; unsigned short key; };
// font descriptor: glyph table, texture size, scale, character -> glyph hash (open addressing)
struct STR2_Font {
    STR2_Glyph* glyphs; unsigned short texW; unsigned short texH; float sx; float sy; char p10[4];
    unsigned short emptyKey; char p16[2]; STR2_GlyphHash* buckets; char p1c[8]; long count; char p28[4]; unsigned long mask;
};
struct STR2_ListEnt { char p0[4]; unsigned short font; char p6[0x10]; unsigned short h16; };
struct STR2_Lists { char p0[0x5c]; long next; STR2_ListEnt* ents; };
struct K3D_material;
struct MTH_tt_Vector4;
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" float fn_80016250(float x);           // fabsf
int STR_i32_Readf32(unsigned short* p, unsigned short* end, float* out);
int STR_i32_Readf32f32(unsigned short* p, unsigned short* end, float* a, float* b);
int STR_i32_ReadFrameParam(unsigned short* p, unsigned short* end, STR2_tt_String_* s);

// Parses the string's letters and tags and adds one sprite per glyph to the 2D renderer (font sprite lists are
// opened on first use). Tags: //  /&<n> char code, /a /A alpha (lower case = next glyph only, upper case =
// persistent), /c /C colour, /f /F<n> font, /Fw /Fh /Fs box size (fractions of the screen), /Fd frame sprite,
// /J /j justification, /n newline, /s /S scale; a line feed also starts a new line. Glyph: char -> glyph index through the font's
// hash (one-at-a-time hash, linear probing; missing -> glyph 3); size = uv size * texture size * font scale *
// tag scale * screen scale (STR2 +0x50/+0x54). Returns 0 when no material is bound.
// NONMATCHING: 99.4% register allocation only: the target keeps (u16)c in a scratch register (r4) for the compare,
// the hash key and the glyph copy, and allocates the last fadds pair (ox + w, curY + hgt) as f1/f0; logic verified
int STR2_BuildGeomForString(STR2_tt_String_* s) {
    float scale;
    float scaleP;
    unsigned long colorP;
    unsigned long color;
    unsigned long alphaP;
    unsigned long alpha;
    unsigned long font;
    unsigned long fontP;
    long tmp;
    long list;
    unsigned short key;
    STR2_Font* fd;
    STR2_Glyph* g;
    unsigned short* p;
    unsigned short* end;
    unsigned short c;
    unsigned short line;
    unsigned short glyph;
    float zero;
    float curX, curY, maxY;
    float w, ox, adv, hgt;
    list = -1;
    colorP = 0xffffff00;
    color = 0xffffff00;
    alphaP = 0xff;
    alpha = 0xff;
    fontP = 0;
    font = 0;
    scaleP = 1.0f;
    scale = 1.0f;
    curX = 0.0f;
    maxY = curX;
    curY = curX;
    c = 0xffff;
    line = 0;
    if (STR2_B(K3D_material*, 0x1c) == 0) return 0;
    memset_generic(STR2_B(void*, 0x24), -1, STR2_B(unsigned long, 0x28) << 2);
    zero = 0.0f;
    s->f20 = zero;
    s->f1c = zero;
    s->f28 = zero;
    s->f24 = zero;
    s->bgs = 0;
    s->bgc = 0xffffffff;
    s->j3b = 0;
    s->j3c = 0;
    p = (unsigned short*)(STR2_B(char*, 0x08) + s->h10 * 2);
    end = p + s->h12;
    while (*p != 0 && p < end) {
        if (*p == '/') {
            unsigned short tag = p[1];
            p += 2;
            switch (tag) {
            case '/':
                c = '/';
                break;
            case '&':
                p += STR2_i32_Readi32(p, end, &tmp) + 1;
                c = (unsigned short)tmp;
                break;
            case 'a':
                p += STR2_ReadAlpha(p, end, &alpha) + 1;
                break;
            case 'A':
                p += STR2_ReadAlpha(p, end, &alphaP) + 1;
                alpha = alphaP;
                break;
            case 'c':
                p += STR2_ReadColor(p, end, &color) + 1;
                break;
            case 'C':
                p += STR2_ReadColor(p, end, &colorP) + 1;
                color = colorP;
                break;
            case 'f':
                p += STR2_i32_Readi32(p, end, (long*)&font) + 1;
                break;
            case 'F':
                if (*p == 'w') {
                    p++;
                    p += STR_i32_Readf32(p, end, &s->f24) + 1;
                    s->f24 *= STR2_B(float, 0x48);
                } else if (*p == 'h') {
                    p++;
                    p += STR_i32_Readf32(p, end, &s->f28) + 1;
                    s->f28 *= STR2_B(float, 0x4c);
                } else if (*p == 's') {
                    p++;
                    p += STR_i32_Readf32f32(p, end, &s->f24, &s->f28) + 1;
                    s->f24 *= STR2_B(float, 0x48);
                    s->f28 *= STR2_B(float, 0x4c);
                } else if (*p == 'd') {
                    p++;
                    p += STR_i32_ReadFrameParam(p, end, s) + 1;
                    if (s->bgs != 0 && s->bgf < STR2_B(unsigned long, 0x28)) {
                        STR2_Font* fd = STR2_B(STR2_Font**, 0x20)[s->bgf];
                        if (fd != 0) {
                            STR2_Glyph* g = fd->glyphs + s->bgs;
                            if (STR2_B(long*, 0x24)[s->bgf] == -1) {
                                long id = STR2_B(STR2_Lists*, 0x3c)->next;
                                STR2_B(long*, 0x24)[s->bgf] = id;
                                STR2_B(STR2_Lists*, 0x3c)->ents[id].font = s->bgf;
                                STR2_B(STR2_Lists*, 0x3c)->ents[id].h16 = 0xffff;
                            }
                            STR2_R->AddSpriteToList(0.0f, 0.0f, 1.0f, 1.0f, s->bgc, 2.0f, (MTH_tt_Vector4*)g,
                                                    STR2_B(K3D_material*, 0x1c), s->bgf, (unsigned long*)&list, 0xffff);
                        }
                    }
                } else {
                    p += STR2_i32_Readi32(p, end, (long*)&fontP) + 1;
                    font = fontP;
                }
                break;
            case 'J':
            case 'j':
                p += STR_i32_ReadJustificationParam(p, end, s) + 1;
                break;
            case 'n':
                if (s->f1c < curX) s->f1c = curX;
                curY = maxY;
                curX = 0.0f;
                line++;
                break;
            case 's':
                p += STR_i32_Readf32(p, end, &scale) + 1;
                break;
            case 'S':
                p += STR_i32_Readf32(p, end, &scaleP) + 1;
                scale = scaleP;
                break;
            default:
                p += STR2_i32_ReadUnknow(p, end) + 1;
                break;
            }
            // Empty in the original (a dead assignment keeps the f24 test): no frame, no justification, wrap set.
            if (s->bgs == 0 && s->j3c == 0 && s->j3b == 0 && s->f24 != zero) {
                zero = zero;
            }
        } else if (*p == '\n') {
            if (s->f1c < curX) s->f1c = curX;
            curY = maxY;
            curX = 0.0f;
            p++;
            line++;
        } else {
            c = *p++;
        }
        if (c != 0xffff) {
            if (font < STR2_B(unsigned long, 0x28)) {
                fd = STR2_B(STR2_Font**, 0x20)[font];
                if (fd != 0) {
                    if (fd->count != 0) {
                        unsigned long h;
                        unsigned char* kp;
                        unsigned long i;
                        STR2_GlyphHash* e;
                        int ok;
                        key = c;
                        h = 0;
                        kp = (unsigned char*)&key;
                        for (i = 0; i < sizeof(key); i++) {
                            h += kp[i];
                            h += h << 10;
                            h ^= h >> 6;
                        }
                        h += h << 3;
                        h ^= h >> 11;
                        h += h << 15;
                        h = fd->mask & h;
                        e = &fd->buckets[h];
                        while (e->key != fd->emptyKey && e->key != c) {
                            h = (h + 1) & fd->mask;
                            e = &fd->buckets[h];
                        }
                        e = (e->key != fd->emptyKey) ? e : 0;
                        if (e) { glyph = e->glyph; ok = 1; } else ok = 0;
                        if (!ok) glyph = 3;
                    } else {
                        glyph = c;
                    }
                    g = &fd->glyphs[glyph];
                    w = STR2_B(float, 0x50) * (scale * (fd->sx * ((float)fd->texW * fn_80016250(g->u1 - g->u0))));
                    ox = STR2_B(float, 0x50) * (scale * (fd->sx * (g->offX * (float)fd->texW)));
                    adv = STR2_B(float, 0x50) * (scale * (fd->sx * (g->adv * (float)fd->texW)));
                    hgt = STR2_B(float, 0x54) * (scale * (fd->sy * ((float)fd->texH * fn_80016250(g->v1 - g->v0))));
                    float oy = STR2_B(float, 0x54) * (scale * (fd->sy * (g->offY * (float)fd->texH)));
                    if (STR2_B(long*, 0x24)[font] == -1) {
                        long id = STR2_B(STR2_Lists*, 0x3c)->next;
                        STR2_B(long*, 0x24)[font] = id;
                        STR2_B(STR2_Lists*, 0x3c)->ents[id].font = font;
                        STR2_B(STR2_Lists*, 0x3c)->ents[id].h16 = 0xffff;
                    }
                    STR2_R->AddSpriteToList(curX + ox, curY + oy, w, hgt, alpha | color, (c == ' ') ? 1.0f : 0.0f,
                                            (MTH_tt_Vector4*)g, STR2_B(K3D_material*, 0x1c), font,
                                            (unsigned long*)&list, line);
                    float bottom = curY + hgt;
                    curX += adv + (ox + w);
                    if (bottom > maxY) maxY = bottom;
                }
            }
            c = 0xffff;
            alpha = alphaP;
            color = colorP;
            font = fontP;
            scale = scaleP;
        }
    }
    if (s->f1c < curX) s->f1c = curX;
    s->f20 = maxY;
    return 1;
}

// Flag word 0x40 of the STR2 block: sets bits `set`, then clears bits `clr`; returns the new value.
extern "C" unsigned long fn_8027AB40(long set, long clr) {
    unsigned long nc = (unsigned long)~clr;
    STR2_B(unsigned long, 0x40) |= set;
    STR2_B(unsigned long, 0x40) &= nc;
    return STR2_B(unsigned long, 0x40);
}

// Flag word 0x44 of the STR2 block: sets bits `set`, then clears bits `clr`; returns the new value.
extern "C" unsigned long fn_8027AB70(long set, long clr) {
    unsigned long nc = (unsigned long)~clr;
    STR2_B(unsigned long, 0x44) |= set;
    STR2_B(unsigned long, 0x44) &= nc;
    return STR2_B(unsigned long, 0x44);
}

// Layout of the string's quads (renderer quad pool): (1) word wrap at width f24: quads are grouped in lines by their
// y; a line overflowing f24 is broken at the last space (z == 1.0) that fits, the break space is hidden
// (x = -10000), the rest moves down by the line height, and for justified text (j3b == 3) the spaces of the
// broken line are stretched; (2) horizontal justification per line index (+0x32); (3) vertical justification;
// (4) the frame quad (z == 2.0) is mapped from 0..1 onto the text box plus the margins f2c/f30.
// Note: the justified-space sum adds (p->x + p->w) - p->x of the BREAK quad for every space (engine code uses the
// break pointer, not the loop pointer), and the "x += 0" in the stretch loop is in the original.
// NONMATCHING: 97.9% register allocation only (p/it, end/line and a few float temporaries are permuted); every
// instruction and block matches; logic verified
void STR2_ComputeFrameAndJustification(STR2_tt_String_* s) {
    K3D_2DQuad* p;
    K3D_2DQuad* q;
    K3D_2DQuad* lineStart;
    K3D_2DRenderer* r;
    K3D_2DQuad* lastBreak;
    unsigned short line;
    unsigned long n;
    K3D_2DQuad* lim;
    K3D_2DQuad* saved;
    K3D_2DQuad* it;
    lastBreak = 0;
    line = 0;
    r = STR2_R;
    n = r->m_nQuads;
    if (n == 0) return;
    q = r->m_quads;
    if (q == 0) return;
    float wrapW = s->f24;
    if (wrapW != 0.0f && s->f1c > wrapW) {
        float lineY;
        float off = 0.0f;
        float shift = 0.0f;
        p = q;
        K3D_2DQuad* end = q + n;
        if (q == 0) return;
        while (p < end) {
            if (p->z == 2.0f) { p++; continue; }
            lineY = p->y;
            lineStart = p;
            lim = p + n;
            while (p->y == lineY && lim > p) {
                p->line = line;
                it = p;
                p++;
                it->y += off;
            }
            lineY += off;
            saved = p;
            while (lineStart != p && p[-1].x + p[-1].w > s->f24) {
                lim = p;
                lastBreak = p;
                for (p--; p > lineStart; p--) {
                    if (p->z == 1.0f) {
                        if (p->x > s->f24) lastBreak = p;
                        else {
                        do_break:
                            if (s->j3b == 3) {
                                float sum = 0.0f;
                                for (it = lineStart; it < p; it++)
                                    if (it->z == 1.0f) sum += (p->x + p->w) - p->x;
                                float gap = s->f24 - p->x;
                                if (gap > 0.0f) {
                                    float k;
                                    if (gap > sum) k = 1.0f; else k = gap / sum;
                                    for (it = lineStart; it <= p; it++) {
                                        float m;
                                        if (it->z == 1.0f) m = k; else m = 0.0f;
                                        it->x += shift;
                                        it->w *= m;
                                    }
                                    if (s->f24 - p->x > 0.0f) {
                                        float sc = s->f24 / p->x;
                                        for (it = lineStart; it < p; it++) { it->x *= sc; it->w *= sc; }
                                    }
                                }
                            }
                            p->x = -10000.0f;
                            p++;
                            {
                                float maxY = 0.0f;
                                for (; lineStart < p; lineStart++)
                                    if (lineStart->y + lineStart->h > maxY) maxY = lineStart->y + lineStart->h;
                                float dy = maxY - lineY;
                                float x0 = p->x;
                                for (; p < lim; p++) { p->x -= x0; p->y += dy; }
                                lineY = maxY;
                                line++;
                                off += dy;
                                lastBreak = 0;
                            }
                            break;
                        }
                    }
                }
            }
            if (lastBreak) {
                float w = lastBreak[-1].x + lastBreak[-1].w;
                if (w != 0.0f) {
                    float sc = s->f24 / w;
                    it = lineStart;
                    while (it < lastBreak) { K3D_2DQuad* t = it; it++; t->x *= sc; }
                }
                if (lastBreak != lim) { p = lastBreak; goto do_break; }
            }
            p = saved;
        }
        s->f1c = s->f24;
        s->f20 += off;
    }
    unsigned short lineNo = 0;
    float dx = 0.0f;
    if (s->j3b != 0 && s->j3b != 3) {
        if (s->j3b == 1) dx = -s->f1c * 0.5f; else dx = -s->f1c;
        p = q;
        K3D_2DQuad* end = q + n;
        while (p < end) {
            if (p->x == -10000.0f || p->z == 2.0f) { p++; continue; }
            float w = 0.0f;
            it = p;
            lim = p + n;
            while (p->line == lineNo && lim > p) {
                if (p->x + p->w > w) w = p->x + p->w;
                p++;
            }
            if (s->j3b == 1) w *= 0.5f;
            while (it < p) { K3D_2DQuad* t = it; it++; t->x -= w; }
            lineNo++;
        }
    }
    float dy = 0.0f;
    if (s->j3c != 0) {
        float oy = -s->f20;
        if (s->j3c == 1) oy *= 0.5f;
        p = q;
        K3D_2DQuad* end = q + n;
        while (p < end) {
            if (p->z == 2.0f || p->x == -10000.0f) { p++; continue; }
            it = p; p++;
            it->y += oy;
        }
        dy = -s->f28;
        if (s->j3c == 1) dy *= 0.5f;
    }
    if (s->bgs != 0) {
        float x0 = dx - s->f2c;
        K3D_2DQuad* end = q + n;
        float bw = s->f24;
        float x1 = s->f2c + (dx + (bw != 0.0f ? bw : s->f1c));
        float y0 = dy - s->f30;
        float bh = s->f28;
        float y1 = s->f30 + (dy + (bh != 0.0f ? bh : s->f20));
        for (p = q; p < end; p++) {
            if (p->z == 2.0f) {
                p->w = p->x + p->w;
                p->h = p->y + p->h;
                p->w = p->w * x1 + (1.0f - p->w) * x0;
                p->h = p->h * y1 + (1.0f - p->h) * y0;
                p->x = p->x * x1 + (1.0f - p->x) * x0;
                p->y = p->y * y1 + (1.0f - p->y) * y0;
                p->z = 0.0f;
                p->w -= p->x;
                p->h -= p->y;
                return;
            }
        }
    }
}

// ---- K3D_2DRenderer (0x8027B250-0x8027B8F8) -------------------------------------------------------------
// Layout (partial): +0x00 vptr (__vt__14K3D_2DRenderer), +0x12C RVL_Tpl base, +0x15C u8 pool block (freed in
// Clean), +0x160..0x174 floats (0.0), +0x178 flags, +0x17C render-state count, +0x180 state entries (0x28 bytes,
// max 200), +0x20C0 current state entry, +0x2170/+0x216C K3D vertex buffers [2], +0x2174 DumObj (0x2C),
// +0x2178 vertex format, +0x2180/+0x2184 vertex range bases, +0x2188 K3D_material_SimpleSprite*,
// +0x2198/+0x219C per-buffer locked flags.
struct K3D_VertexFormat;
struct K3D_VertexFormatManager { void ReleaseVertexFormat(K3D_VertexFormat* f); };
struct K3D_VertexBufferManager_WII { void* CreateStatic(unsigned long size, unsigned long kind); };
extern "C" char __vt__14K3D_2DRenderer[];
extern "C" void __ct__7RVL_TplFv(void* p);
extern "C" void* __ct__25K3D_material_SimpleSpriteFv(void* p);
extern "C" void fn_8027CB30(void* self);
extern "C" void fn_8027B708(void* self);
extern "C" void fn_8027D718(void* self);
extern "C" void fn_802762D4(void* o);
extern "C" void fn_80275464(void* sub, void* o);
extern "C" void* fn_80275D18(void* o, unsigned long a, unsigned long b, unsigned long c);
extern "C" void DCFlushRangeNoSync(void* addr, unsigned long len);

// Dummy classes giving the original's `lwz r12,0(r3); lwz r12,slot(r12)` virtual dispatch on K3D objects whose class is
// not declared (slot 0x8 = v0, 0xc = v1, 0x10 = v2, 0x14 = v3); K3D_Top8 is the top byte of a flags word.
struct K3D_Top8 { unsigned long top : 8; unsigned long low : 24; };
struct K3D_DumVD { virtual void v0(long); virtual void v1(long); virtual void v2(long);
                  virtual void v3(unsigned long, unsigned long, unsigned long, long, unsigned long); };
extern "C" void* __ct__14K3D_2DRendererFv(void* self) {
    char* s = (char*)self;
    *(void**)s = (void*)__vt__14K3D_2DRenderer;
    __ct__7RVL_TplFv(s + 0x12c);
    *(unsigned long*)(s + 0x15c) = 0;
    *(unsigned long*)(s + 0x2178) = 0;
    *(float*)(s + 0x168) = 0.0f;
    *(float*)(s + 0x164) = 0.0f;
    *(float*)(s + 0x160) = 0.0f;
    *(float*)(s + 0x174) = 0.0f;
    *(unsigned long*)(s + 0x2198) = 0;
    *(unsigned long*)(s + 0x219c) = 0;
    void* p = fn_8001CBD8(lbl_804A807C, 0x1a8);
    if (p) p = __ct__25K3D_material_SimpleSpriteFv(p);
    *(void**)(s + 0x2188) = p;
    return self;
}

extern "C" void* __dt__14K3D_2DRendererFv(void* self, short del) {
    if (self) {
        char* s = (char*)self;
        void* mat = *(void**)(s + 0x2188);
        *(void**)s = (void*)__vt__14K3D_2DRenderer;
        if (mat) {
            ((K3D_DumVD*)mat)->v2(1);
            *(void**)(s + 0x2188) = 0;
        }
        fn_8027D718(self);
        ((K3D_2DRenderer*)self)->Release();
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void fn_8027B374(void* self) {
    char* s = (char*)self;
    *(unsigned long*)(s + 0x20c4) = 0;
    *(unsigned long*)(s + 0x178) = 0;
    *(unsigned long*)(s + 0x170) = 0;
    *(unsigned long*)(s + 0x21a0) = 0;
    *(unsigned long*)(s + 0x21a4) = 0;
    *(unsigned long*)(s + 0x21a8) = 0;
    *(unsigned long*)(s + 0x21ac) = 0;
    *(unsigned long*)(s + 0x21b0) = 0;
    *(unsigned long*)(s + 0x21b4) = 0;
    *(unsigned long*)(s + 0x21b8) = 0;
    *(unsigned long*)(s + 0x20c0) = 0;
    *(unsigned long*)(s + 0x17c) = 0;
    *(unsigned long*)((char*)*(void**)(s + 0x2188) + 0x14) = 8;
    K3D_VertexBufferManager_WII* vbm = (K3D_VertexBufferManager_WII*)*(void**)((char*)lbl_8054E178 + 0x8e0);
    *(void**)(s + 0x216c) = vbm->CreateStatic(0x24000, 1);
    *(void**)(s + 0x2170) = ((K3D_VertexBufferManager_WII*)*(void**)((char*)lbl_8054E178 + 0x8e0))->CreateStatic(0x24000, 1);
    void* o = fn_8001CBD8(lbl_804A807C, 0x2c);
    if (o) o = fn_80275D18(o, 0xc8, 1, 0);
    *(void**)(s + 0x2174) = o;
    ((K3D_DumVD*)o)->v3(0, 0x2400, 2, -1, 0);
    ((K3D_Top8*)((char*)*(void**)(s + 0x2174) + 0x14))->top = 0;
    *(unsigned long*)(s + 0x14) = 0;
    *(unsigned long*)(s + 0x4) = 0;
    *(unsigned long*)(s + 0x10) = 0;
    *(unsigned long*)(s + 0x18) = 0;
    *(float*)(s + 0x1c) = 0.0f;
    *(float*)(s + 0x20) = 0.0f;
    *(float*)(s + 0x24) = 0.0f;
    *(unsigned long*)(s + 0x128) = 0;
    *(unsigned long*)(s + 0x8) = 0;
    *(unsigned char*)(s + 0x28) = 0;
    fn_8027B708(self);
    fn_8027CB30(self);
}

void K3D_2DRenderer::Release() {
    char* s = (char*)this;
    Clean();
    void* o = *(void**)(s + 0x2174);
    if (o) {
        if (*(unsigned short*)((char*)o + 0x10) != 0) fn_802762D4(o);
        o = *(void**)(s + 0x2174);
        if (o) {
            ((K3D_DumVD*)o)->v0(1);
        }
        *(void**)(s + 0x2174) = 0;
    }
    if (*(void**)(s + 0x216c)) {
        fn_80275464(*(void**)((char*)lbl_8054E178 + 0x8e0), *(void**)(s + 0x216c));
        *(void**)(s + 0x216c) = 0;
    }
    if (*(void**)(s + 0x2170)) {
        fn_80275464(*(void**)((char*)lbl_8054E178 + 0x8e0), *(void**)(s + 0x2170));
        *(void**)(s + 0x2170) = 0;
    }
}

void K3D_2DRenderer::Clean() {
    char* s = (char*)this;
    void* mgr = *(void**)((char*)lbl_8054E178 + 0x19E58);
    ((K3D_VertexFormatManager*)mgr)->ReleaseVertexFormat(*(K3D_VertexFormat**)(s + 0x2178));
    void* p = *(void**)(s + 0x15c);
    *(unsigned long*)(s + 0x2178) = 0;
    if (p) {
        fn_800403C4(lbl_804A807C, p);
        *(void**)(s + 0x15c) = 0;
    }
}

// Locks vertex buffer idx (flags bit 0x10 selects buffer 1) and publishes its base addresses.
void K3D_2DRenderer::Lock(unsigned short flags) {
    long idx = 0;
    if (flags & 0x10) idx = 1;
    if (m_locked[idx] != 0) return;
    unsigned long* sub = *(unsigned long**)((char*)lbl_8054E178 + 0x8e0);
    K3D_VB2* o = m_vb[idx];
    m_base = o->ul28;
    o->ul2c = 0;
    o->ul30 = o->ul14;
    o->ul1c = (o->ul1c & 0xc0000000) | (*sub & 0x00ffffff);
    o->ul20 = 0;
    m_vb[idx]->ul8 = 0x12000;
    m_vb[idx]->ul0 = m_vb[idx]->ul8 + 0x6000;
    unsigned long base = m_base;
    m_2184 = base + m_vb[idx]->ul8;
    m_2180 = base + m_vb[idx]->ul0;
    m_locked[idx] = 1;
}

// Unlocks vertex buffer idx (flags bit 0x10 selects buffer 1): flags the manager dirty and flushes the written range.
extern "C" void fn_8027B684(K3D_2DRenderer* self, unsigned short flags) {
    long idx = 0;
    if (flags & 0x10) idx = 1;
    if (self->m_locked[idx] != 0) {
        K3D_VB2* o = self->m_vb[idx];
        *(unsigned long*)((char*)*(void**)((char*)lbl_8054E178 + 0x8e0) + 0x1c) = 1;
        DCFlushRangeNoSync((void*)(o->ul28 + o->ul2c), o->ul30);
        o->ul30 = 0;
        self->m_locked[idx] = 0;
    }
}

// Fills the 0x600 six-index quad index buffer of the DumObj (pattern i,i+1,i+2,i+2,i+3,i; i += 4).
// NONMATCHING: 97.1% register allocation (the loop's pointer and temporaries take r5/r4 where the original has r4/r5); logic verified
extern "C" void fn_8027B708(void* self) {
    char* o = (char*)*(void**)((char*)self + 0x2174);
    unsigned short* d = (unsigned short*)*(void**)(*(char**)(*(char**)(o + 0xc)) + 0x14);
    for (int k = 0; k < 0x600; k++) {
        unsigned long i = k * 4;
        unsigned short a = (unsigned short)i;
        unsigned short b = (unsigned short)(i + 2);
        d[0] = a;
        d[1] = (unsigned short)(i + 1);
        d[2] = b;
        d[3] = b;
        d[4] = (unsigned short)(i + 3);
        d[5] = a;
        d += 6;
    }
}

// Render-group lookup (R4: K3D_2DRenderer::GetAvailablePoolTex): returns the id of the current group when its keys
// match, else opens a new group (max 200; -1 and an error print when full). The mode bits come from the K3D
// hardware state at K3D_S+0x19E74 (+0x178 bit0 -> 1 and renderer flag 0x100, else 2 | 4 when bit2, flag 0x200)
// plus 0x10 when +0x21A8 is set, plus f.
// NONMATCHING: 99.0% one extra clrlwi after `fl |= 4` (u16 range tracking; with a 32-bit accumulator the code is
// identical but the registers differ, 96.2%); logic verified
extern "C" long fn_8027B768(K3D_2DRenderer* self, unsigned long a, unsigned long b, unsigned long c,
                            unsigned short d, unsigned short e, unsigned short f) {
    unsigned short fl = 0;
    if (K3D_HW()->flags & 1) {
        fl |= 1;
        self->m_flags |= 0x100;
    } else {
        fl |= 2;
        self->m_flags |= 0x200;
        if (K3D_HW()->flags & 4) fl |= 4;
    }
    if (self->m_21a8 != 0) fl |= 0x10;
    fl |= f;
    K3D_2DGroup* cur = self->m_cur;
    if (cur && cur->ulC == 0 && cur->h10 == 0 && cur->a14 == a && cur->b18 == b && cur->c1c == c &&
        cur->d20 == d && cur->e22 == e && cur->f24 == fl && cur->used != 0)
        return cur->id;
    if (self->m_nGroups >= 200) {
        fn_800D196C("[K3D]ERR0602: Max group reached in 2DRender ! Extra group won't be displayed. Add More groups !\n");
        return -1;
    }
    K3D_2DGroup* g = &self->m_groups[self->m_nGroups];
    self->m_cur = g;
    g->used = 1;
    self->m_cur->id = self->m_nGroups;
    self->m_cur->a14 = a;
    self->m_cur->b18 = b;
    self->m_cur->d20 = d;
    self->m_cur->e22 = e;
    self->m_cur->c1c = c;
    self->m_cur->f24 = fl;
    self->m_nGroups++;
    return self->m_cur->id;
}
