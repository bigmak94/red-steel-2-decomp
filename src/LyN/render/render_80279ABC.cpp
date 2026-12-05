// NOT WRITTEN (missing): STR2_BuildGeomForString (0x8027A238, 2312 bytes) and STR2_ComputeFrameAndJustification (0x8027ABA0, 1712 bytes): nested justification/geometry loops, not attempted in this packet.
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
struct STR2_tt_String_ { char pad[0x3b]; unsigned char j3b; unsigned char j3c; };

static inline STR2_E1* STR2_Entry(long idx) { return (STR2_E1*)((char*)STR2_B(char*, 0x10) + idx * 0x48); }

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);
extern void* lbl_8054E178;                        // K3D state object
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
// NONMATCHING: 91.1% 8-byte size gap (branch layout) and register allocation
extern "C" void fn_80279F00(long idx, long code, unsigned short* text);
// NONMATCHING: 97.8% register allocation in the letter-count loop
extern "C" long fn_80279DFC(long idx);
// NONMATCHING: 98.2% register allocation in the tag scan loop
extern "C" long fn_80279C20(long idx, long id);
// NONMATCHING: 98.3% register allocation in the slash/count loop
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

// NONMATCHING: 82.8% *out load scheduled before the return value copy
int STR2_ReadColor(unsigned short* p, unsigned short* end, unsigned long* out) {
    int r = STR_i32_Readu32hex(p, end, out);
    unsigned long c = *out;
    unsigned long v = fn_80026B40(c);
    *out = v & ~0xffUL;
    return r;
}

// Position of the first entry-N occurrence keyed by "/M<n>" or "/m<n>" tags; -1 when not found.
extern "C" long fn_80279C20(long idx, long id) {
    STR2_E1* e = STR2_Entry(idx);
    unsigned short* start = (unsigned short*)(STR2_B(char*, 0x08) + e->h10 * 2);
    unsigned short* end = (unsigned short*)((char*)start + e->h12 * 2);
    unsigned short* p = start;
    while (p < end && *p != 0) {
        if (*p == '/') {
            unsigned short c2 = p[1];
            p += 2;
            if (c2 == 'M' || c2 == 'm') {
                long tmp;
                int ret = STR2_i32_Readi32(p, end, &tmp);
                p += ret + 1;
                if (tmp == id) return p - start;
            } else {
                p += STR2_i32_ReadUnknow(p, end) + 1;
            }
        } else {
            p++;
        }
    }
    return -1;
}

extern "C" long fn_80279D0C(long idx, long target) {
    STR2_E1* e = STR2_Entry(idx);
    unsigned short* start = (unsigned short*)(STR2_B(char*, 0x08) + e->h10 * 2);
    unsigned short* end = (unsigned short*)((char*)start + e->h12 * 2);
    unsigned short* p = start;
    long cnt = 0;
    while (p < end && *p != 0) {
        if (*p == '/') {
            if (p[1] == '&') {
                if (cnt == target) return p - start;
                cnt++;
            }
            p += 2;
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
    unsigned short* start = (unsigned short*)(STR2_B(char*, 0x08) + e->h10 * 2);
    unsigned short* end = (unsigned short*)((char*)start + e->h12 * 2);
    unsigned short* p = start;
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
    long pos;
    if (idx < 0) return;
    if (idx >= (long)STR2_B(unsigned short, 0x0c)) return;
    STR2_E1* e = STR2_Entry(idx);
    if (!(e->fl & 3)) return;
    long cur = fn_80279DFC(idx);
    if (code >= 0x4e20) {
        pos = code - 0x4e20;
    } else if (code > 0x2710) {
        pos = fn_80279C20(idx, code - 0x2710);
    } else if (code >= 0) {
        pos = fn_80279D0C(idx, code);
    } else {
        pos = cur;
    }
    if (pos >= 0 && pos < (long)e->h12) {
        long wlen = fn_8003C100(text);
        if (wlen + cur + 1 > (long)e->h12) {
            if (!STR2_BeforeAddLetters((int)wlen)) return;
            unsigned short h10 = e->h10;
            STR2_ShiftLetters((int)(h10 + pos), (int)wlen);
            e->h10 = h10;
            e->h12 = (unsigned short)(e->h12 + (unsigned short)wlen);
        } else {
            char* s0 = STR2_B(char*, 0x08) + e->h10 * 2;
            unsigned long tail = (unsigned long)(cur - pos) + 1;
            fn_802AB9F8(s0 + pos * 2 + wlen * 2, s0 + pos * 2, tail * 2);
        }
        memcpy(STR2_B(char*, 0x08) + (e->h10 + pos) * 2, text, wlen * 2);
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
extern char lbl_8042CAF8[];
void STR2_Reinit(STR2_tdst_Data_* d);
unsigned long STR2_pt_GetFontDesc(K3D_material* m, unsigned long i);
extern "C" void* fn_800D196C(const char* fmt, ...);
// NONMATCHING: 92.8% font-table loop codegen (indexed stores) and register allocation
int STR2_SetMaterial(K3D_material* m) {
    if (STR2_B(K3D_material*, 0x1c) == m) return 0;
    STR2_Reinit((STR2_tdst_Data_*)STR2_gt_Data);
    STR2_B(K3D_material*, 0x1c) = m;
    STR2_B(unsigned long, 0x28) = *(unsigned short*)((char*)m + 0x2);
    STR2_B(void*, 0x20) = fn_8001CBD8(lbl_804A807C, (*(unsigned short*)((char*)m + 0x2)) << 2);
    STR2_B(void*, 0x24) = fn_8001CBD8(lbl_804A807C, (*(unsigned short*)((char*)m + 0x2)) << 2);
    memset(STR2_B(void*, 0x20), 0, (*(unsigned short*)((char*)m + 0x2)) << 2);
    int nonzero = 0;
    unsigned long i = 0;
    while ((long)i < (long)*(unsigned short*)((char*)m + 0x2)) {
        ((unsigned long*)STR2_B(char*, 0x20))[i] = STR2_pt_GetFontDesc(m, i);
        if (((unsigned long*)STR2_B(char*, 0x20))[i]) nonzero++;
        i++;
    }
    ((K3D*)lbl_8054E178)->DO_NeedGeom((K3D_tt_DumObj_*)((char*)lbl_8054E168 + 0x2c), *(unsigned short*)((char*)m + 0x2), 0x200, 0x200);
    for (unsigned long j = 0; j < *(unsigned short*)((char*)m + 0x2); j++)
        ((K3D*)lbl_8054E178)->DO_NeedElem((K3D_tt_DumObj_*)((char*)lbl_8054E168 + 0x2c), j, 0x40);
    return nonzero;
}

// NONMATCHING: 83.3% compiler folds ~clr into andc (target keeps nor first)
extern "C" unsigned long fn_8027AB40(unsigned long set, unsigned long clr) {
    unsigned long nc = ~clr;
    unsigned long v = STR2_B(unsigned long, 0x40) | set;
    STR2_B(unsigned long, 0x40) = v;
    v = STR2_B(unsigned long, 0x40) & nc;
    STR2_B(unsigned long, 0x40) = v;
    return STR2_B(unsigned long, 0x40);
}

// NONMATCHING: 83.3% compiler folds ~clr into andc (target keeps nor first)
extern "C" unsigned long fn_8027AB70(unsigned long set, unsigned long clr) {
    unsigned long nc = ~clr;
    unsigned long v = STR2_B(unsigned long, 0x44) | set;
    STR2_B(unsigned long, 0x44) = v;
    v = STR2_B(unsigned long, 0x44) & nc;
    STR2_B(unsigned long, 0x44) = v;
    return STR2_B(unsigned long, 0x44);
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
struct K3D_2DRenderer {
    void Release();
    void Clean();
    void Lock(unsigned short flags);
};
extern "C" char __vt__14K3D_2DRenderer[];
extern "C" void __ct__7RVL_TplFv(void* p);
extern "C" void* __ct__25K3D_material_SimpleSpriteFv(void* p);
extern "C" void fn_8027CB30(void* self);
// NONMATCHING: 93.8% index-fill loop codegen (bdnz and pointer stride)
extern "C" void fn_8027B708(void* self);
extern "C" void fn_8027D718(void* self);
extern "C" void fn_802762D4(void* o);
extern "C" void fn_80275464(void* sub, void* o);
extern "C" void* fn_80275D18(void* o, unsigned long a, unsigned long b, unsigned long c);
extern "C" void DCFlushRangeNoSync(void* addr, unsigned long len);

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

// NONMATCHING: 94.4% deleting-path register allocation
extern "C" void* __dt__14K3D_2DRendererFv(void* self, short del) {
    if (self) {
        char* s = (char*)self;
        void* mat = *(void**)(s + 0x2188);
        *(void**)s = (void*)__vt__14K3D_2DRenderer;
        if (mat) {
            void** vt = *(void***)mat;
            ((void (*)(void*, long))vt[4])(mat, 1);
            *(void**)(s + 0x2188) = 0;
        }
        fn_8027D718(self);
        ((K3D_2DRenderer*)self)->Release();
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// NONMATCHING: 97.3% register allocation in the init block
extern "C" void fn_8027B374(void* self) {
    char* s = (char*)self;
    *(unsigned long*)(s + 0x20c4) = 0;
    void* mat = *(void**)(s + 0x2188);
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
    *(unsigned long*)((char*)mat + 0x14) = 8;
    K3D_VertexBufferManager_WII* vbm = (K3D_VertexBufferManager_WII*)*(void**)((char*)lbl_8054E178 + 0x8e0);
    *(void**)(s + 0x216c) = vbm->CreateStatic(0x24000, 1);
    *(void**)(s + 0x2170) = ((K3D_VertexBufferManager_WII*)*(void**)((char*)lbl_8054E178 + 0x8e0))->CreateStatic(0x24000, 1);
    void* o = fn_8001CBD8(lbl_804A807C, 0x2c);
    if (o) o = fn_80275D18(o, 0xc8, 1, 0);
    *(void**)(s + 0x2174) = o;
    void** vt = *(void***)o;
    ((void (*)(void*, unsigned long, unsigned long, unsigned long, long, unsigned long))vt[5])(o, 0, 0x2400, 2, -1, 0);
    unsigned long* w = (unsigned long*)((char*)*(void**)(s + 0x2174) + 0x14);
    *w = *w & 0x00ffffff;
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

// NONMATCHING: 99.8% one instruction ordering in the buffer release
void K3D_2DRenderer::Release() {
    char* s = (char*)this;
    Clean();
    void* o = *(void**)(s + 0x2174);
    if (o) {
        if (*(unsigned short*)((char*)o + 0x10) != 0) fn_802762D4(o);
        o = *(void**)(s + 0x2174);
        if (o) {
            void** vt = *(void***)o;
            ((void (*)(void*, long))vt[2])(o, 1);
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

// Locks vertex buffer (flags bit 0x10 selects buffer 1) and publishes its base addresses.
// NONMATCHING: 80.9% buffer-index branch shape (24 bytes short)
void K3D_2DRenderer::Lock(unsigned short flags) {
    char* s = (char*)this;
    unsigned long idx = (flags & 0x10) ? 1 : 0;
    if (*(unsigned long*)(s + 0x2198 + idx * 4) != 0) return;
    char* o = (char*)*(void**)(s + 0x216c + idx * 4);
    char* sub = (char*)*(void**)((char*)lbl_8054E178 + 0x8e0);
    *(unsigned long*)(s + 0x217c) = *(unsigned long*)(o + 0x28);
    *(unsigned long*)(o + 0x2c) = 0;
    *(unsigned long*)(o + 0x30) = *(unsigned long*)(o + 0x14);
    *(unsigned long*)(o + 0x1c) = (*(unsigned long*)(o + 0x1c) & ~3UL) | (*(unsigned long*)sub & 0xff);
    *(unsigned long*)(o + 0x20) = 0;
    *(unsigned long*)(o + 0x8) = 0x12000;
    *(unsigned long*)(o + 0x0) = *(unsigned long*)(o + 0x8) + 0x6000;
    *(unsigned long*)(s + 0x2184) = *(unsigned long*)(s + 0x217c) + *(unsigned long*)(o + 0x8);
    *(unsigned long*)(s + 0x2180) = *(unsigned long*)(s + 0x217c) + *(unsigned long*)(o + 0x0);
    *(unsigned long*)(s + 0x2198 + idx * 4) = 1;
}

// NONMATCHING: 90.0% flush-branch layout (8 bytes short)
extern "C" void fn_8027B684(void* self, unsigned short flags) {
    char* s = (char*)self;
    unsigned long idx = (flags & 0x10) ? 1 : 0;
    if (*(unsigned long*)(s + 0x2198 + idx * 4) != 0) {
        char* o = (char*)*(void**)(s + 0x216c + idx * 4);
        *(unsigned long*)((char*)*(void**)((char*)lbl_8054E178 + 0x8e0) + 0x1c) = 1;
        DCFlushRangeNoSync((char*)*(void**)(o + 0x28) + *(unsigned long*)(o + 0x2c), *(unsigned long*)(o + 0x30));
        *(unsigned long*)(o + 0x30) = 0;
        *(unsigned long*)(s + 0x2198 + idx * 4) = 0;
    }
}

// Fills the 0x600 six-index quad index buffer of the DumObj (pattern i,i+1,i+2,i+2,i+3,i; i += 4).
extern "C" void fn_8027B708(void* self) {
    char* o = (char*)*(void**)((char*)self + 0x2174);
    unsigned short* d = (unsigned short*)*(void**)(*(char**)(*(char**)(o + 0xc)) + 0x14);
    unsigned long i = 0;
    for (int n = 0; n < 0x600; n++) {
        d[0] = (unsigned short)i;
        d[1] = (unsigned short)(i + 1);
        d[2] = (unsigned short)(i + 2);
        d[3] = (unsigned short)(i + 2);
        d[4] = (unsigned short)(i + 3);
        d[5] = (unsigned short)i;
        d += 6;
        i += 4;
    }
}

// Render-state cache lookup: returns the entry index of a matching state, a new entry, or -1 when full.
// NONMATCHING: 86.8% cache-match condition shape (36 bytes short)
extern "C" long fn_8027B768(void* self, unsigned long a, unsigned long b, unsigned long c,
                            unsigned short d, unsigned short e, unsigned short f) {
    char* s = (char*)self;
    unsigned long r0 = 0;
    unsigned long* hw = (unsigned long*)*(void**)((char*)lbl_8054E178 + 0x19E74);
    if (*(unsigned long*)((char*)hw + 0x178) & 1) {
        r0 |= 1;
        *(unsigned long*)(s + 0x178) |= 0x100;
    } else {
        *(unsigned long*)(s + 0x178) |= 0x200;
        if (*(unsigned long*)((char*)hw + 0x178) & 4) r0 |= 4;
    }
    if (*(unsigned long*)(s + 0x21a8) != 0) {
        r0 |= 0x10;
        r0 = (unsigned short)r0;
    }
    r0 |= f;
    char* cur = (char*)*(void**)(s + 0x20c0);
    if (cur && *(unsigned long*)(cur + 0xc) == 0 && *(unsigned short*)(cur + 0x10) == 0 &&
        *(unsigned long*)(cur + 0x14) == a && *(unsigned long*)(cur + 0x18) == b &&
        *(unsigned long*)(cur + 0x1c) == c && *(unsigned short*)(cur + 0x20) == d &&
        *(unsigned short*)(cur + 0x22) == e && *(unsigned short*)(cur + 0x24) == (unsigned short)r0 &&
        *(unsigned long*)cur != 0) {
        return *(long*)(cur + 4);
    }
    unsigned long n = *(unsigned long*)(s + 0x17c);
    if (n >= 0xc8) {
        fn_800D196C(lbl_8042CAF8);
        return -1;
    }
    char* ent = s + 0x180 + n * 0x28;
    *(char**)(s + 0x20c0) = ent;
    *(unsigned long*)ent = 1;
    *(unsigned long*)(ent + 4) = *(unsigned long*)(s + 0x17c);
    *(unsigned long*)(ent + 0x14) = a;
    *(unsigned long*)(ent + 0x18) = b;
    *(unsigned short*)(ent + 0x20) = d;
    *(unsigned short*)(ent + 0x22) = e;
    *(unsigned long*)(ent + 0x1c) = c;
    *(unsigned short*)(ent + 0x24) = (unsigned short)r0;
    *(unsigned long*)(s + 0x17c) = *(unsigned long*)(s + 0x17c) + 1;
    return *(long*)(((char*)*(void**)(s + 0x20c0)) + 4);
}
