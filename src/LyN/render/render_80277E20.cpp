// Render string and vertex-format-pool code (0x80277E20-0x80279ABC): K3D_VertexFormatManager_S pool helpers,
// then the STR2 string renderer (STR2_*, STR_i32_* script-string parsers).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // heap manager (pool of 4-byte handles at +0x20 count, +0x24 top)

extern "C" void* fn_80007368(void* heap);                                      // heap/pool get
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long x); // heap alloc
extern "C" void fn_800403C4(void* heap, void* p);                              // heap free
extern "C" void* __ct__18K3D_VertexFormat_SFUl(void* self, unsigned long n);   // ctor, returns self
extern "C" void* __dt__23K3D_VertexFormatManagerFv(void* self, short del);     // base dtor

struct K3D_VertexFormat_S;

// Pool block object: count at +0x20, top at +0x24, entries (4 bytes) indexed from the base.
#define POOL_FLD(T, p, off) (*(T*)((char*)(p) + (off)))
static inline void* VFPool() { return fn_80007368(lbl_804A807C); }

class K3D_VertexFormatManager_S {
public:
    static K3D_VertexFormat_S* CreateVertexFormat(unsigned long n);
};

// NONMATCHING: 99.4% pool-push operands take the other registers (r4/r5 swapped)
K3D_VertexFormat_S* K3D_VertexFormatManager_S::CreateVertexFormat(unsigned long n) {
    void* p;
    long c, one = 1;
    void* pool = VFPool();
    POOL_FLD(long, pool, 0x24) = one;
    c = POOL_FLD(long, pool, 0x20);
    POOL_FLD(long, pool, 0x20) = c + 1;
    POOL_FLD(long, pool, (c + 1) * 4) = one;
    p = fn_800400DC(lbl_804A807C, 0x24, POOL_FLD(long, VFPool(), 0x24));
    if (p) p = __ct__18K3D_VertexFormat_SFUl(p, n);
    pool = VFPool();
    long cnt = POOL_FLD(long, pool, 0x20);
    if (cnt == 0) {
        POOL_FLD(long, pool, 0x24) = 0;
        POOL_FLD(long, pool, 0x20) = -1;
    } else {
        POOL_FLD(long, pool, 0x20) = cnt - 1;
        POOL_FLD(long, pool, 0x24) = POOL_FLD(long, pool, (cnt - 1) * 4);
    }
    return (K3D_VertexFormat_S*)p;
}

extern "C" void* __dt__25K3D_VertexFormatManager_SFv(void* self, short del) {
    if (self) {
        __dt__23K3D_VertexFormatManagerFv(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- STR2 string renderer -------------------------------------------------------------------------
// STR2 data block lbl_8054E168 (void*): u16 n1 @0x0c, table1 @0x10 (0x48-byte entries),
// u16 n2 @0x14, table2 @0x18 (0x34-byte entries). Entry1 flags @0x0c (bit 0x2 = timed), float timer @0x18;
// entry2 flags @0x1c, float timer @0x28.
extern void* lbl_8054E168;     // STR2 data block

// table1 entry (0x48 bytes): flags @0x0c, letter offset h10, letter count h12, timer @0x18
struct STR2_E1 { char p0[0x0c]; unsigned long fl; unsigned short h10; unsigned short h12; char p14[4]; float t; char rest[0x2c]; };
// table2 entry (0x34 bytes): two vectors, timer f18, flags @0x1c, bytes @0x20-0x23, pointer @0x24, timer @0x28
struct STR2_E2 {
    MTH_tt_Vector3 v0; MTH_tt_Vector3 v1; float f18; unsigned long fl;
    unsigned char b20, b21, b22, b23; void* p24; float t; unsigned long w2c;
    char p30; unsigned char b31; unsigned short h32;
};

void STR2_Update(float dt) {
    if (dt <= 0.0f) return;
    char* base;
    STR2_E1* e;
    STR2_E1* end;
    base = (char*)lbl_8054E168;
    e = *(STR2_E1**)(base + 0x10);
    end = (STR2_E1*)((char*)e + *(unsigned short*)(base + 0x0c) * 0x48);
    for (; e < end; e++) {
        if (e->fl & 2) {
            if (e->t >= 0.0f) {
                e->t -= dt;
                if (e->t < 0.0f) e->fl &= ~2u;
            }
        }
    }
    base = (char*)lbl_8054E168;
    STR2_E2* e2;
    STR2_E2* end2;
    e2 = *(STR2_E2**)(base + 0x18);
    end2 = (STR2_E2*)((char*)e2 + *(unsigned short*)(base + 0x14) * 0x34);
    for (; e2 < end2; e2++) {
        if (e2->fl & 2) {
            if (e2->t >= 0.0f) {
                e2->t -= dt;
                if (e2->t < 0.0f) e2->fl &= ~2u;
            }
        }
    }
}

// STR2_Render (0x8027804C-0x80278730, 1764 bytes): not written yet (jump table, ps_* math, nested loops).

extern "C" void* fn_800404E8(void* heap, void* old, unsigned long size);    // heap realloc (old table, new size)
extern "C" void* memset_generic(void* p, int c, unsigned long n);
#define STR2_D(T, off) (*(T*)((char*)lbl_8054E168 + (off)))

// First free entry of table2 (flag 0x2 clear), else grow table2 by 0x20 entries (max 0x400).
extern "C" long fn_80278730(void) {
    char* begin;
    unsigned short cnt;
    begin = STR2_D(char*, 0x18);
    cnt = STR2_D(unsigned short, 0x14);
    char* p = begin;
    char* end = begin + cnt * 0x34;
    for (; p < end; p += 0x34) {
        if (!(((STR2_E2*)p)->fl & 2)) return (long)(p - begin) / 0x34;
    }
    unsigned short n = (unsigned short)(cnt + 0x20);
    if (n > 0x400) return -1;
    STR2_D(void*, 0x18) = fn_800404E8(lbl_804A807C, begin, n * 0x34);
    memset_generic(STR2_D(char*, 0x18) + STR2_D(unsigned short, 0x14) * 0x34, 0, 0x680);
    STR2_D(unsigned short, 0x14) = n;
    return n - 0x20;
}

extern "C" void* fn_80026B40(void* a, unsigned long b);                 // handle/ptr from arg
// Fill a table2 entry (idx -1 = first free entry), flags = 2 (in use).
// NONMATCHING: 98.7% register of the zero stores and the second zero argument (r5 vs r4)
extern "C" long fn_8027880C(long idx, MTH_tt_Vector3* a, MTH_tt_Vector3* b, void* c, unsigned long d, unsigned long e,
                            long f, long g, float h, float i, long j) {
    unsigned long zero = 0;
    if (idx == -1) idx = fn_80278730();
    if (idx < 0 || idx >= (long)STR2_D(unsigned short, 0x14)) return -1;
    STR2_E2* ent = (STR2_E2*)(STR2_D(char*, 0x18) + idx * 0x34);
    if (ent->fl & 2) return -1;
    ent->b23 = (unsigned char)zero;
    ent->b22 = (unsigned char)(signed char)g;
    ent->b20 = (unsigned char)(signed char)f;
    ent->b21 = (unsigned char)(signed char)j;
    ent->t = i;
    ent->w2c = zero;
    MTH_M_VecCopy(&ent->v0, a);
    MTH_M_VecCopy(&ent->v1, b);
    ent->f18 = h;
    ent->p24 = fn_80026B40(c, zero);
    ent->b31 = (unsigned char)d;
    ent->h32 = (unsigned short)e;
    ent->fl &= ~0xEul;
    ent->fl |= 2;
    return idx;
}

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct K3D_2DRenderer;
struct K3D_material;
extern void* lbl_8054E178;                                                       // K3D render root
struct STR2_tt_Segment_ {
    float x0; float y0; char p08[4]; float x1; float y1; char p14[4]; float w18;
    char p1c[8]; unsigned long w24; char p28[9]; unsigned char b31; unsigned short h32;
};
extern "C" void fn_80017540(MTH_tt_Vector3* out, float x, float y, float z);      // set vector
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);  // out = a - b
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
struct K3D_2DRenderer {
    void AddDirectQuad(MTH_tt_Vector3* p, float f1, float f2, float f3, float f4, float f5,
                       unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                       K3D_material* mat, unsigned short s);
};

// Build the two-sided quad of a 2D segment (0x2 rule) from the STR2 texture table and draw it.
// NONMATCHING: 61% float locals kept in f30/f31 across the calls; the original reloads the render scale for the second quad
int STR2_BuildGeomForSegment(STR2_tt_Segment_* seg) {
    MTH_tt_Vector3 p0, p1, dir, a, b;
    char* d = (char*)lbl_8054E168;
    if (FLD(unsigned long, d, 0x1c) == 0) return 0;
    if (seg->b31 >= FLD(unsigned long, d, 0x28)) return 0;
    void** entry = ((void***)FLD(void*, d, 0x20))[seg->b31];
    if (entry == 0) return 0;
    char* rec = (char*)*entry + seg->h32 * 0x20;
    float W = FLD(float, d, 0x48);
    float H = FLD(float, d, 0x4c);
    fn_80017540(&p0, seg->x0 * W, (1.0f - seg->y0) * H, 0.0f);
    fn_80017540(&p1, seg->x1 * W, (1.0f - seg->y1) * H, 0.0f);
    fn_80010CE0(&dir, &p1, &p0);
    float len = PSVECMag(&dir);
    if (len == 0.0f) return 0;
    float inv = 1.0f / len;
    float k = 0.5f * (seg->w18 * inv);
    dir.x *= k;
    dir.y *= k;
    dir.z *= k;
    float ox = -dir.y;
    dir.y = dir.x;
    dir.x = ox;
    dir.z = 0.0f;
    fn_80010CE0(&a, &p0, &dir);
    MTH_Vec3AddEqual(&p0, &dir);
    fn_80010CE0(&b, &p1, &dir);
    MTH_Vec3AddEqual(&p1, &dir);
    K3D_2DRenderer* r = *(K3D_2DRenderer**)((char*)lbl_8054E178 + 0x19e74);
    r->AddDirectQuad(&p0, 1.0f, *(float*)(rec + 0x0), *(float*)(rec + 0x8), *(float*)(rec + 0x4),
                     *(float*)(rec + 0xc), seg->w24, seg->w24, seg->w24, seg->w24,
                     *(K3D_material**)(d + 0x1c), (unsigned short)seg->b31);
    return 1;
}

extern "C" void* fn_8001CBD8(void* pool, unsigned long size);                // pool alloc
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void fn_800403C4(void* heap, void* p);                              // free
extern char lbl_804A807C[0x480];                                               // heap manager
extern float lbl_8054FFA8;                                                     // 640.0f (screen width)
extern float lbl_8054FFB0;                                                     // 480.0f (screen height)

struct STR2_tdst_Data_ {
    unsigned long w00;             // bit 0: initialised
    unsigned short h04;            // 0x1000 at init
    unsigned short h06;

    void* p08;                     // 0x2000 block
    unsigned short h0c;            // table1 count (0x80 at init)
    char p0e[2];
    void* p10;                     // table1 (0x48-byte entries, 0x2400 block)
    unsigned short h14;            // table2 count
    char p16[2];
    void* p18;                     // table2 (0x34-byte entries)
    unsigned long w1c;
    void* p20;
    void* p24;
    unsigned long c28;             // count of the 0x20 table (entries at p20)
    char p2c[0x14];
    long l40;
    unsigned long l44;
    float f48;
    float f4c;
    char p50[8];
};

// NONMATCHING: 99.8% the dead-branch and the float load order
void STR2_Init(STR2_tdst_Data_* d) {
    float fw, fh;
    if (d && !(d->w00 & 1)) {
        memset_generic(d, 0, 0x58);
        d->w00 |= 1;
        d->l40 = -1;
        d->l44 = 0;
        d->h04 = 0x1000;
        d->p08 = fn_8001CBD8(lbl_804A807C, 0x2000);
        d->h0c = 0x80;
        d->p10 = fn_8001CBD8(lbl_804A807C, 0x2400);
        memset_generic(d->p10, 0, 0x2400);
        d->h14 = 0;
        if (d->h14 != 0) {
            d->p18 = fn_8001CBD8(lbl_804A807C, 0);
            memset_generic(d->p18, 0, 0);
        } else {
            d->p18 = 0;
        }
        fw = lbl_8054FFA8;
        fh = lbl_8054FFB0;
        d->f48 = fw;
        d->f4c = fh;
        lbl_8054E168 = d;
    }
}

// NONMATCHING: 95.8% float constant register order
void STR2_Reinit(STR2_tdst_Data_* d) {
    float fh, fw;
    if (d && (d->w00 & 1)) {
        memset_generic(d->p10, 0, d->h0c * 0x48);
        if (d->p18 != 0) memset_generic(d->p18, 0, d->h14 * 0x34);
        d->h06 = 0;
        d->w1c = 0;
        fn_800403C4(lbl_804A807C, d->p20);
        d->p20 = 0;
        fn_800403C4(lbl_804A807C, d->p24);
        fw = lbl_8054FFA8;
        fh = lbl_8054FFB0;
        d->p24 = 0;
        d->l40 = -1;
        d->l44 = 0;
        d->f48 = fw;
        d->f4c = fh;
    }
}

// Font lookup of a K3D_material: entry idx (clamped to the last one) -> font holder -> font descriptor.
// The temporary below is the 0x10-byte handle the holder fills in (value pointer at +0, flag word at +0xc).
struct STR2_FontTmp { void** v0; char p4[8]; long flag; };
extern "C" void fn_80025028(STR2_FontTmp* t);                                       // init temp
extern "C" void fn_80025094(STR2_FontTmp* t, long a, long b, long c);               // init temp (args)
extern "C" void fn_80025120(STR2_FontTmp* t, void** v);                             // release value
extern "C" void fn_80025044(STR2_FontTmp* t, short del);                            // dispose temp

// NONMATCHING: 95% frame layout (temp handle is 0x20 bytes larger in the original)
void* STR2_pt_GetFontDesc(K3D_material* mat, unsigned long idx) {
    STR2_FontTmp sp8;
    unsigned short count = FLD(unsigned short, mat, 0x2);
    if (idx >= count) idx = count - 1;
    void* entry;
    if ((unsigned short)idx >= FLD(unsigned short, mat, 0x2)) {
        entry = 0;
    } else {
        entry = ((void**)FLD(void*, mat, 0x4))[(unsigned short)idx];
    }
    if (entry == 0 || FLD(unsigned short, entry, 0x2) == 0) return 0;
    void** holder = FLD(void**, entry, 0xc);
    void* obj = *holder;
    if (obj == 0) return 0;
    fn_80025028(&sp8);
    fn_80025094(&sp8, 0x20, 0xa, 0);
    void** vt = *(void***)obj;
    ((void (*)(void*, STR2_FontTmp*))vt[0x11])(obj, &sp8);
    if (sp8.flag == 0) {
        fn_80025120(&sp8, sp8.v0);
        fn_80025044(&sp8, -1);
        return 0;
    }
    void* desc = *sp8.v0;
    fn_80025120(&sp8, sp8.v0);
    if (desc == 0) {
        fn_80025044(&sp8, -1);
        return 0;
    }
    void* inner = FLD(void*, desc, 0x34);
    if (inner == 0) {
        fn_80025044(&sp8, -1);
        return 0;
    }
    FLD(unsigned short, inner, 0x4) = FLD(unsigned short, desc, 0x8);
    FLD(unsigned short, FLD(void*, desc, 0x34), 0x6) = FLD(unsigned short, desc, 0xa);
    void* r = FLD(void*, desc, 0x34);
    fn_80025044(&sp8, -1);
    return r;
}

// First free entry of table1 (flag 0x2 clear), else grow table1 by 0x20 entries (max 0x400).
long STR2_GetUnusedString() {
    char* begin;
    unsigned short cnt;
    begin = STR2_D(char*, 0x10);
    cnt = STR2_D(unsigned short, 0x0c);
    char* p = begin;
    char* end = begin + cnt * 0x48;
    for (; p < end; p += 0x48) {
        if (!(((STR2_E1*)p)->fl & 2)) return (long)(p - begin) / 0x48;
    }
    unsigned short n = (unsigned short)(cnt + 0x20);
    if (n > 0x400) return -1;
    STR2_D(void*, 0x10) = fn_800404E8(lbl_804A807C, begin, n * 0x48);
    memset_generic(STR2_D(char*, 0x10) + STR2_D(unsigned short, 0x0c) * 0x48, 0, 0x900);
    STR2_D(unsigned short, 0x0c) = n;
    return n - 0x20;
}

extern "C" void fn_8006D598(const char* msg, ...);                              // error report (varargs)
extern char lbl_8042CAB8[];                                                     // error message

// Reserve n more letters in the STR2 letter buffer: grow capacity (+0x400 steps, max 0x10000) and realloc.
// NONMATCHING: 87% the grow loop is emitted as a counted loop (target keeps the check-first form)
long STR2_BeforeAddLetters(int n) {
    unsigned long c;
    unsigned long need;
    need = STR2_D(unsigned short, 0x06) + n;
    if (need >= 0x10000) {
        fn_8006D598(lbl_8042CAB8);
        return 0;
    }
    c = STR2_D(unsigned short, 0x04);
    if (need <= c) return 1;
grow:
    if (c >= need) goto store;
    c += 0x400;
    if (c < 0x10000) goto grow;
    fn_8006D598(lbl_8042CAB8);
    return 0;
store:
    STR2_D(unsigned short, 0x04) = (unsigned short)c;
    STR2_D(void*, 0x08) = fn_800404E8(lbl_804A807C, STR2_D(void*, 0x08), STR2_D(unsigned short, 0x04) * 2);
    return 1;
}

extern "C" void fn_802AB9F8(void* d, void* s, unsigned long n);                // move bytes (memmove)

// NONMATCHING: 97.5% the two int arguments take the other registers (r30/r31 swapped)
// Open a gap of arg1 letters at arg0 in the letter buffer and shift the table1 entries at or after arg0.
void STR2_ShiftLetters(int arg0, int arg1) {
    STR2_E1* e;
    STR2_E1* end;
    char* src;
    char* dst;
    unsigned long bytes;
    src = (char*)STR2_D(void*, 0x08) + arg0 * 2;
    dst = src + arg1 * 2;
    bytes = (STR2_D(unsigned short, 0x04) - (arg0 + arg1)) * 2;
    fn_802AB9F8(dst, src, bytes);
    STR2_D(unsigned short, 0x06) = (unsigned short)(STR2_D(unsigned short, 0x06) + (unsigned short)arg1);
    e = STR2_D(STR2_E1*, 0x10);
    end = (STR2_E1*)((char*)e + STR2_D(unsigned short, 0x0c) * 0x48);
    for (; e < end; e++) {
        if (e->fl & 1) {
            unsigned short* h = (unsigned short*)((char*)e + 0x10);
            if ((long)*h >= arg0) *h = (unsigned short)(*h + arg1);
        }
    }
}

// Give table1 entry arg0 a string of arg1 letters (grows the entry in place when it already exists).
// NONMATCHING: 98.7% register order of the grow-in-place path
int STR2_AllocStringLetter(int arg0, int arg1) {
    if (arg0 < 0 || arg0 >= (long)STR2_D(unsigned short, 0x0c)) return -1;
    if (arg1 <= 0) return -1;
    STR2_E1* e = (STR2_E1*)(STR2_D(char*, 0x10) + arg0 * 0x48);
    if (e->fl & 1) {
        if ((long)e->h12 >= arg1) return e->h12;
        int extra = arg1 - e->h12;
        if (STR2_BeforeAddLetters(extra) == 0) return -1;
        unsigned short off = e->h10;
        STR2_ShiftLetters(off + e->h12, extra);
        e->h10 = off;
        e->h12 = (unsigned short)arg1;
    } else {
        if (STR2_BeforeAddLetters(arg1) == 0) return -1;
        e->h10 = STR2_D(unsigned short, 0x06);
        e->h12 = (unsigned short)arg1;
        e->fl |= 1;
        STR2_D(unsigned short, 0x06) = (unsigned short)(STR2_D(unsigned short, 0x06) + (unsigned short)arg1);
    }
    return e->h12;
}

// Create a string in table1 (slot -1 = first free one) and fill its entry; returns the slot or -1.
extern "C" long fn_8003C100(const unsigned short* s);                              // wcslen
unsigned short* STD_wcscpy(unsigned short* d, const unsigned short* s);
extern float lbl_8054F1F4;                                                          // default timer (1e-7)

// NONMATCHING: 98.7% one compare operand order
long STR2_i_Create(long slot, unsigned short* text, MTH_tt_Vector3* pos, long len, float t, long a, long b, long c) {
    if (text == 0) return -1;
    if (slot == -1) {
        slot = STR2_GetUnusedString();
    } else {
        if (slot < 0 || slot >= (long)STR2_D(unsigned short, 0x0c)) return -1;
        if (FLD(unsigned long, STR2_D(char*, 0x10) + slot * 0x48, 0x0c) & 2) return -1;
    }
    if (len <= 0) len = fn_8003C100(text) + 1;
    if (STR2_AllocStringLetter((int)slot, (int)len) == -1) return -1;
    char* e = STR2_D(char*, 0x10) + slot * 0x48;
    STD_wcscpy((unsigned short*)(STR2_D(char*, 0x08) + FLD(unsigned short, e, 0x10) * 2), text);
    FLD(unsigned char, e, 0x17) = 0;
    FLD(unsigned char, e, 0x16) = (unsigned char)(signed char)b;
    FLD(unsigned char, e, 0x14) = (unsigned char)(signed char)a;
    FLD(unsigned char, e, 0x15) = (unsigned char)(signed char)c;
    if (t == 0.0f) t = lbl_8054F1F4;
    FLD(float, e, 0x18) = t;
    FLD(unsigned long, e, 0x40) = 0;
    MTH_M_VecCopy((MTH_tt_Vector3*)e, pos);
    FLD(unsigned long, e, 0x0c) &= ~0xEul;
    FLD(unsigned long, e, 0x0c) |= 2;
    return slot;
}

// Free the letters of table1 entry idx (tail-calls the letter shift with -len).
void STR2_Delete(long idx) {
    if (idx < 0) return;
    if (idx >= (long)STR2_D(unsigned short, 0x0c)) return;
    STR2_E1* e = (STR2_E1*)(STR2_D(char*, 0x10) + idx * 0x48);
    if (!(e->fl & 3)) return;
    e->fl = 0;
    STR2_ShiftLetters(e->h10 + e->h12, -e->h12);
}

// Table1 flag helper: mode 1 clears 0x4 and returns 1, mode 0 sets 0x4, other modes return the inverse of 0x4.
extern "C" int fn_802793DC(long idx, long mode) {
    if (idx < 0) return 0;
    if (idx >= (long)STR2_D(unsigned short, 0x0c)) return 0;
    STR2_E1* e = (STR2_E1*)(STR2_D(char*, 0x10) + idx * 0x48);
    if (mode == 1) {
        e->fl &= ~4ul;
        return 1;
    }
    if (mode == 0) {
        e->fl |= 4;
        return 0;
    }
    return (e->fl & 4) == 0;
}

// Script string readers: wide-string scanning up to '/', NUL or end (see STR_i32_* in the script API).
// NONMATCHING: 95% the '/' compare is unsigned (cmplwi), the target uses cmpwi
int STR2_i32_ReadUnknow(unsigned short* p, unsigned short* end) {
    int n = 0;
    while (*p != 0x2f && *p != 0 && p < end) {
        p++;
        n++;
    }
    return n;
}

// NONMATCHING: 97.8% the '/' compare is unsigned (cmplwi), the target uses cmpwi
int STR2_i32_Readi32(unsigned short* p, unsigned short* end, long* out) {
    int n = 0;
    int done = 0;
    *out = 0;
    while (*p != 0x2f && *p != 0 && p < end) {
        if (!done) {
            unsigned long d = *p - 0x30;
            if (d <= 9) *out = d + *out * 10;
            else done = 1;
        }
        p++;
        n++;
    }
    return n;
}

// Read one decimal float (digits, then a '.' and fraction digits) up to '/', NUL or end.
// NONMATCHING: 91% float register assignment (f4/f5 swapped)
int STR_i32_Readf32(unsigned short* p, unsigned short* end, float* out) {
    float first = 0.0f;
    float scale = 0.0f;
    int n = 0;
    int done = 0;
    *out = scale;
    while (*p != 0x2f && *p != 0 && p < end) {
        if (!done) {
            int d = *p - 0x30;
            if ((unsigned long)d <= 9) {
                if (first == scale) {
                    *out = 10.0f * *out + (float)d;
                } else {
                    float t = (float)d * scale + *out;
                    scale /= 10.0f;
                    *out = t;
                }
            } else {
                if (*p == 0x2e) scale = 0.1f;
                if (*p != 0x2e) done = 1;
            }
        }
        p++;
        n++;
    }
    return n;
}

// Two decimal floats separated by '/': the second one starts when a non-digit separator ends the first.
// NONMATCHING: 86% same float register assignment as STR_i32_Readf32
int STR_i32_Readf32f32(unsigned short* p, unsigned short* end, float* a, float* b) {
    float first = 0.0f;
    float scale = 0.0f;
    float* outp = a;
    int n = 0;
    int done = 0;
    *a = scale;
    *b = scale;
    first = scale;
    while (*p != 0x2f && *p != 0 && p < end) {
        if (!done) {
            int d = *p - 0x30;
            if ((unsigned long)d <= 9) {
                if (first == scale) {
                    *outp = 10.0f * *outp + (float)d;
                } else {
                    float t = (float)d * scale + *outp;
                    scale /= 10.0f;
                    *outp = t;
                }
            } else if (*p == 0x2e) {
                scale = 0.1f;
            } else if (outp == a) {
                scale = 0.0f;
                outp = b;
            } else {
                done = 1;
            }
        }
        p++;
        n++;
    }
    return n;
}

// Read a hexadecimal number (0-9, a-f, A-F) up to '/', NUL or end.
// NONMATCHING: 95% int-compare vs unsigned-compare for the '/' test and register order
int STR_i32_Readu32hex(unsigned short* p, unsigned short* end, unsigned long* out) {
    int done = 0;
    int n = 0;
    *out = 0;
    while (*p != 0x2f && *p != 0 && p < end) {
        if (!done) {
            unsigned long c = *p;
            if (c - 0x30 <= 9) {
                *out = (c - 0x30) + *out * 0x10;
            } else if (c - 0x61 <= 5) {
                *out = (c + *out * 0x10) - 0x57;
            } else if (c - 0x41 <= 5) {
                *out = (c + *out * 0x10) - 0x37;
            } else {
                done = 1;
            }
        }
        p++;
        n++;
    }
    return n;
}

// Script string parameters: the wide-string name selects the field, the value is parsed into it.
struct STR2_tt_String_ {
    char p00[0x2c];
    float fx;                // 0x2c  "X" (int) / "x" (float, scaled by the STR2 width 0x48)
    float fy;                // 0x30  "Y" (int) / "y" (float, scaled by the STR2 height 0x4c)
    unsigned long bgc;       // 0x34  "bgc" (hex)
    unsigned short bgs;      // 0x38  "bgs" ('c' quoted char or int)
    unsigned char bgf;       // 0x3a  "bgf" (int)
};

int STD_wcscmp(const unsigned short* a, const char* b);                        // compare wide to narrow
int STD_wcscmpi(const unsigned short* a, const char* b);                       // case-insensitive
int STR2_i32_Readi32(unsigned short* p, unsigned short* end, long* out);
int STR_i32_Readf32(unsigned short* p, unsigned short* end, float* out);
int STR_i32_Readu32hex(unsigned short* p, unsigned short* end, unsigned long* out);

void STR_i32_ReadFrameParam_Analyse(unsigned short* unused, unsigned short* name, unsigned short* value,
                                    STR2_tt_String_* s) {
    long tmp;
    if (STD_wcscmp(name, "X") == 0) {
        STR2_i32_Readi32(value, value + 0x7f, &tmp);
        s->fx = (float)tmp;
    } else if (STD_wcscmp(name, "x") == 0) {
        STR_i32_Readf32(value, value + 0x7f, &s->fx);
        s->fx = s->fx * STR2_D(float, 0x48);
    } else if (STD_wcscmp(name, "Y") == 0) {
        STR2_i32_Readi32(value, value + 0x7f, &tmp);
        s->fy = (float)tmp;
    } else if (STD_wcscmp(name, "y") == 0) {
        STR_i32_Readf32(value, value + 0x7f, &s->fy);
        s->fy = s->fy * STR2_D(float, 0x4c);
    } else if (STD_wcscmp(name, "bgc") == 0) {
        STR_i32_Readu32hex(value, value + 0x7f, &s->bgc);
    } else if (STD_wcscmpi(name, "bgs") == 0) {
        if ((long)value[0] == 0x27 && (long)value[2] == 0x27) {
            s->bgs = value[1];
        } else {
            STR2_i32_Readi32(value, value + 0x7f, &tmp);
            s->bgs = (unsigned short)tmp;
        }
    } else if (STD_wcscmp(name, "bgf") == 0) {
        STR2_i32_Readi32(value, value + 0x7f, &tmp);
        s->bgf = (unsigned char)tmp;
    }
}

// Parse one "name=value" (or "name value") parameter up to '/', NUL or end, then hand it to the Analyse step.
// NONMATCHING: 98.4% register order of the parameter copies
int STR_i32_ReadFrameParam(unsigned short* p0, unsigned short* end0, STR2_tt_String_* s0) {
    unsigned short name[0x80];
    unsigned short value[0x80];
    unsigned short* p = p0;
    unsigned short* end = end0;
    STR2_tt_String_* s = s0;
    unsigned short* start = p;
    signed char nameLen = 0;
    signed char valLen = 0;
    int inValue = 0;
    int c;
    while (*p != 0x2f && *p != 0 && p < end) {
        c = *p;
        if (c == 0x20) {
            if (nameLen != 0) {
                value[valLen] = 0;
                name[nameLen] = 0;
                STR_i32_ReadFrameParam_Analyse(p, name, value, s);
                inValue = 0;
                valLen = 0;
                nameLen = 0;
            }
        } else if (c == 0x3d) {
            inValue = 1;
        } else if (inValue) {
            if (valLen < 0x7f) {
                value[valLen] = (unsigned short)c;
                valLen++;
            }
        } else {
            if (nameLen < 0x7f) {
                name[nameLen] = (unsigned short)c;
                nameLen++;
            }
        }
        p++;
    }
    if (nameLen != 0) {
        value[valLen] = 0;
        name[nameLen] = 0;
        STR_i32_ReadFrameParam_Analyse(p, name, value, s);
    }
    return (int)(p - start);
}
