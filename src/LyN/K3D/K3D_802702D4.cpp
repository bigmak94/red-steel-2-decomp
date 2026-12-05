// K3D procedural texture providers, 0x802702D4-0x80271370: K3D_texpro_perlin (Perlin noise image) and
// K3D_texpro_photo (photo image). Globals: lbl_804A807C = K3D heap, lbl_8054E120 = last BIG_S/owner,
// lbl_8054E178 = K3D state object (vcall 0x6C = lock image, 0x70 = unlock image).

struct BIG_S;
struct K3D_texture;

extern char lbl_804A807C[0x480];
extern void* lbl_8054E120;
extern void* lbl_8054E178;
extern char lbl_80470A40[0x30];   // K3D_texpro_perlin vtable
extern char lbl_80470A70[0xD];    // "Perlin Noise"
extern char lbl_80470A80[0x30];   // K3D_texpro_photo vtable
extern void* lbl_8054DDE8;        // address stored in the photo object

// Engine and SDK callees (declared, defined elsewhere or later in this file)
extern "C" void fn_80270264(void* self);
extern "C" void* fn_80270274(void* self, short flags);
extern "C" void fn_802702C4(void* self, void* g, long v);
extern "C" void fn_802702D0(void* self);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long extra);
extern "C" void* fn_802CC540(long which);
extern "C" void* fn_80007368(void* heap);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" float fn_8002CE54(void* cursor, long kind, long flags);
extern "C" unsigned long ABGR_u32_Interpol2Colors__FUlUlf(unsigned long c1, unsigned long c2, float t);
extern "C" void* memset(void* dst, int c, unsigned long n);

// Image geometry read from the texture (lhz at +8 = width, +0xA = height).
struct K3D_TexInfo_ {
    char pad0[8];
    unsigned short w;
    unsigned short h;
};

// Perlin texture object. Vptr at +0, texture pointer at +4 (fn_802702C4).
struct K3D_texpro_perlin {
    void* vptr;                 // 0x00
    void* tex;                  // 0x04
    char pad08[4];
    float persist;              // 0x0C
    float freq;                 // 0x10
    unsigned long octaves;      // 0x14
    float amp;                  // 0x18
    long seed;                  // 0x1C
    float scale;                // 0x20
    float offset;               // 0x24
    float gain;                 // 0x28
    unsigned long colA;         // 0x2C
    unsigned long colB;         // 0x30
    unsigned long flags;        // 0x34 (bit 0 = normalise to min/max)

    void Reinit();
    void MakeImage();
    const char* GetName() const;
    unsigned long* pu32_LoadFromBuffer(unsigned long* buf);
    K3D_texpro_perlin* po_GetNewInstance(BIG_S* big, K3D_texture* tex);
    float Noise(long x, long y);
    float PerlinNoise(long x, long y);
    float InterpolateNoise(float x, float y);
};

// Photo texture object (size 0x130 in the heap).
struct K3D_texpro_photo {
    void* vptr;                 // 0x00
    void* tex;                  // 0x04
    char pad08[4];
    void* info;                 // 0x0C (address of lbl_8054DDE8)
    short s10;                  // 0x10
    short s12;                  // 0x12
    long f14;                   // 0x14 (set to 1 by Reinit)
    long f18;                   // 0x18
    long f1c;                   // 0x1C
    long f20;                   // 0x20
    long f24;                   // 0x24
    long f28;                   // 0x28
    short s2c;                  // 0x2C
    short s2e;                  // 0x2E
    char table[0x20];           // 0x30..0x4F (memset to 0xFF in the constructor, then cleared)
    long f50;                   // 0x50
    long f54;                   // 0x54
    long f58;                   // 0x58

    K3D_texpro_photo* po_GetNewInstance(BIG_S* big, K3D_texture* tex);
    unsigned long* pu32_LoadFromBuffer(unsigned long* buf);
    void Reinit();
};

// Empty function at 802702D4 is defined at the end of this file (so callers keep their branch).
extern "C" void fn_802702D4();

// Virtual slot 0x24 is called only when the object at self+4 has a non-zero word at +4.
// NONMATCHING: 98.9% register choice for the vtable load (asm reuses r12)
extern "C" void fn_802702D8(void* self) {
    char* sub = (char*)*(void**)((char*)self + 4);
    if (*(long*)(sub + 4) == 0) return;
    void (*slot)(void*) = (void (*)(void*))((*(void***)self)[0x24 / 4]);
    slot(self);
}

extern "C" long fn_802702FC() {
    return 0;
}

extern "C" long fn_80270304() {
    return 0;
}

extern "C" long fn_8027030C() {
    return 1;
}

// Perlin texture: constructor and deleting destructor (the symbols keep their mangled names).
extern "C" void* __ct__17K3D_texpro_perlinFv(void* self) {
    K3D_texpro_perlin* p = (K3D_texpro_perlin*)self;
    fn_80270264(self);
    p->vptr = (void*)lbl_80470A40;
    p->octaves = 8;
    p->persist = 0.5f;
    p->freq = 0.5f;
    p->amp = 1.0f;
    p->seed = 0;
    p->scale = 1.0f;
    p->colA = 0xFF;
    p->colB = 0xFFFFFFFF;
    p->offset = 0.0f;
    p->gain = 1.0f;
    p->flags = 0;
    return self;
}

extern "C" void* __dt__17K3D_texpro_perlinFv(void* self, short del) {
    if (self != 0) {
        fn_80270274(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Destroy: tail call to the empty function at 802702D4.
extern "C" void fn_80270398(void* self) {
    fn_802702D4();
}

void K3D_texpro_perlin::Reinit() {
    fn_802702D0(this);
    MakeImage();
}

// NONMATCHING: 72.8% table-lookup branch shape; logic follows the asm
K3D_texpro_perlin* K3D_texpro_perlin::po_GetNewInstance(BIG_S* big, K3D_texture* tex) {
    unsigned long* table = (unsigned long*)fn_802CC540(0);
    unsigned long idx = 0;
    if (table != 0) idx = table[*(long*)(lbl_804A807C + 0x388)];
    void* mem = fn_800400DC(lbl_804A807C, 0x38, *(unsigned long*)(lbl_804A807C + idx * 0x2c + 0x3c));
    K3D_texpro_perlin* p = (K3D_texpro_perlin*)mem;
    if (mem != 0) p = (K3D_texpro_perlin*)__ct__17K3D_texpro_perlinFv(mem);
    fn_802702C4(p, big, (long)tex);
    p->MakeImage();
    return p;
}

unsigned long* K3D_texpro_perlin::pu32_LoadFromBuffer(unsigned long* buf) {
    unsigned long* cur = buf;
    fn_8002CCDC(&cur, 2, 0, 0);
    octaves = fn_8002CCDC(&cur, 2, 0, 0);
    persist = fn_8002CE54(&cur, 2, 0);
    freq = fn_8002CE54(&cur, 2, 0);
    amp = fn_8002CE54(&cur, 2, 0);
    seed = fn_8002CCDC(&cur, 2, 0, 0);
    scale = fn_8002CE54(&cur, 2, 0);
    offset = fn_8002CE54(&cur, 2, 0);
    colA = fn_8002CCDC(&cur, 2, 0, 0);
    colB = fn_8002CCDC(&cur, 2, 0, 0);
    gain = fn_8002CE54(&cur, 2, 0);
    flags = fn_8002CCDC(&cur, 2, 0, 0);
    MakeImage();
    return cur;
}

// Hash noise in [-1, 1] for an integer lattice point (the seed is the +0x1C word).
// NONMATCHING: 79.0% hash constant scheduling (asm hoists the mulli/addis chain); logic verified
float K3D_texpro_perlin::Noise(long x, long y) {
    unsigned long n = (unsigned long)(x + y * 0x894AD3 + seed);
    n ^= n << 13;
    unsigned long t = n * n * 0x3d73 + 0xC0AE5;
    unsigned long h = n * t + 0x52090000;
    long v = (long)((h - 0x22F3) & 0x7fffffff);
    return 1.0f - (float)v / 1073741800.0f;
}

// Cosine-weighted blend of a and b by t (t in lattice units). Piecewise cos(pi*t) approximation.
// NONMATCHING: 44.8% the target repeats the polynomial per branch (264 bytes); logic verified, shape not
extern "C" float fn_80270624(float a, float b, float t) {
    float y = 3.1415927f * t;
    float u;
    float sign = 1.0f;
    if (y < 0.0f) y = -y;
    if (y <= 3.1415927f) {
        if (y <= 1.5707964f) {
            u = y * y;
        } else {
            float t1 = y - 1.5707964f;
            float t2 = 1.5707964f - t1;
            u = t2 * t2;
            sign = -1.0f;
        }
    } else {
        if (y < 4.712389f) {
            float t1 = y - 3.1415927f;
            u = t1 * t1;
            sign = -1.0f;
        } else {
            float t1 = y - 4.712389f;
            float t2 = 1.5707964f - t1;
            u = t2 * t2;
        }
    }
    // cos(sqrt(u)) as a polynomial in u
    float s = -0.0000002605f * u + 0.0000247609f;
    s = s * u - 0.0013888397f;
    s = s * u + 0.04166664f;
    s = s * u - 0.5f;
    s = s * u + 1.0f;
    s = sign * s;
    float w = 0.5f * (1.0f - s);
    return a * (1.0f - w) + b * w;
}

// NONMATCHING: 96.8% argument register order around the four Noise calls
float K3D_texpro_perlin::InterpolateNoise(float x, float y) {
    long ix = (long)x;
    long iy = (long)y;
    float fx = x - (float)ix;
    float fy = y - (float)iy;
    float n00 = Noise(ix, iy);
    float n10 = Noise(ix + 1, iy);
    float n01 = Noise(ix, iy + 1);
    float n11 = Noise(ix + 1, iy + 1);
    float top = fn_80270624(n00, n10, fx);
    float bottom = fn_80270624(n01, n11, fx);
    return fn_80270624(top, bottom, fy);
}

// NONMATCHING: 97.6% loop-carried amp/freq update order
float K3D_texpro_perlin::PerlinNoise(long x, long y) {
    float sum = 0.0f;
    float f = freq;
    float a = amp;
    for (unsigned long i = 0; i < octaves; i++) {
        float px = ((float)x * f) / scale;
        float py = ((float)y * f) / scale;
        float n = InterpolateNoise(px, py);
        sum = a * n + sum;
        f = f * 2.0f;
        a = a * persist;
    }
    return sum;
}

// NONMATCHING: 79.5% block layout and register allocation; logic follows the asm
void K3D_texpro_perlin::MakeImage() {
    float lo = 1000000.0f;
    float hi = -1000000.0f;
    if (octaves == 0) octaves = 1;
    if (octaves > 0x20) octaves = 0x20;
    K3D_TexInfo_* t = (K3D_TexInfo_*)tex;
    void* (*lock)(void*, void*, long, long) = (void* (*)(void*, void*, long, long))(*(void***)lbl_8054E178)[0x6c / 4];
    unsigned long* buf = (unsigned long*)lock(lbl_8054E178, tex, 0, 0);
    if (buf == 0) return;
    long y;
    long x;
    if (flags & 1) {
        for (y = 0; y < t->h; y++) {
            for (x = 0; x < t->w; x++) {
                float n = PerlinNoise(x, y);
                if (lo >= n) lo = n;
                if (n >= hi) hi = n;
            }
        }
    }
    for (y = 0; y < t->h; y++) {
        for (x = 0; x < t->w; x++) {
            float n = PerlinNoise(x, y);
            n = (n + offset) * gain;
            if (flags & 1) n = (n - lo) / (hi - lo);
            *buf++ = ABGR_u32_Interpol2Colors__FUlUlf(colA, colB, n);
        }
    }
    void (*unlock)(void*) = (void (*)(void*))(*(void***)lbl_8054E178)[0x70 / 4];
    unlock(lbl_8054E178);
}

const char* K3D_texpro_perlin::GetName() const {
    return "Perlin Noise";
}

// Photo texture: constructor (base ctor, vtable, defaults, then the table fill).
// NONMATCHING: 92.9% stores scheduled differently (200 vs 196 bytes)
extern "C" void* fn_80270BF4(void* self) {
    K3D_texpro_photo* p = (K3D_texpro_photo*)self;
    fn_80270264(self);
    p->vptr = (void*)lbl_80470A80;
    p->info = (void*)&lbl_8054DDE8;
    p->s10 = -1;
    p->s12 = -1;
    p->f14 = 1;
    p->f1c = 0;
    p->f20 = 2;
    p->f24 = -1;
    p->f28 = 0;
    p->s2c = 3;
    p->s2e = 3;
    memset((char*)p + 0x30, -1, 0x100);
    *(long*)((char*)p + 0x30) = 0;
    *(long*)((char*)p + 0x34) = 1;
    *(long*)((char*)p + 0x38) = 2;
    p->f50 = 3;
    p->f54 = 4;
    p->f58 = 5;
    *(long*)((char*)p + 0x70) = 6;
    *(long*)((char*)p + 0x74) = 7;
    *(long*)((char*)p + 0x78) = 8;
    return self;
}

K3D_texpro_photo* K3D_texpro_photo::po_GetNewInstance(BIG_S* big, K3D_texture* tex) {
    void* info = fn_80007368(lbl_804A807C);
    void* mem = fn_800400DC(lbl_804A807C, 0x130, *(unsigned long*)((char*)info + 0x24));
    K3D_texpro_photo* p = (K3D_texpro_photo*)mem;
    if (mem != 0) p = (K3D_texpro_photo*)fn_80270BF4(mem);
    fn_802702C4(p, big, (long)tex);
    return p;
}

unsigned long* K3D_texpro_photo::pu32_LoadFromBuffer(unsigned long* buf) {
    unsigned long* cur = buf;
    fn_8002CCDC(&cur, 2, 0, 0);
    return cur;
}

// Destroy: tail call to the empty function at 802702D4.
extern "C" void fn_80270D64(void* self) {
    fn_802702D4();
}

void K3D_texpro_photo::Reinit() {
    fn_802702D0(this);
    f14 = 1;
}

// Photo texture update (per frame): lock the target image, fill its tiles from the photo's JPEG
// (or zero them), apply the optional border pass, convert to the image format, unlock.
// Offsets are raw as in the asm: self+0x4 texture, +0xC pointer-to-pointer, +0x10/+0x12 level pair,
// +0x14 dirty, +0x18 reset request, +0x1C border flag, +0x20 border count, +0x24 border value,
// +0x28 grid mode, +0x2C/+0x2E tile counts (x/y), +0x30 + 4*x + 0x20*y tile grid (JPEG-id per tile).
extern "C" long fn_80271490(void* obj, long idx, void** pp);
extern "C" void* fn_800401B0(void* heap, unsigned long size, long align, unsigned long extra);
extern "C" void* fn_800404E8(void* heap, void* old, unsigned long bytes);
extern "C" long fn_80026B40(long v);
extern "C" void* FB_pu8_Lock__13AFX_S_BuffersFUl(void* buffers, unsigned long size);
extern "C" void FB_Unlock__13AFX_S_BuffersFv(void* buffers);
extern "C" void TexConvertRGBAUntileToTile__5K3D_SFPvPCvUsUs(void* self, void* a, void* b, unsigned short w, unsigned short h);
extern "C" void GDK_images_FreeDesc__FP18GDK_tt_images_Desc(void* d);
extern "C" void GDK_images_JPEG_b_LoadFromBuffer__FPUcP18GDK_tt_images_DescUlUl(unsigned char* buf, void* desc, unsigned long a, unsigned long b);
extern "C" void GDK_images_ConvertSize32__FPvUsUsPvUsUs(void* dst, unsigned short w, unsigned short h, void* src, unsigned short sw, unsigned short sh);
extern "C" void fn_8001C9E0(void* dst, long tw, long th, void* src, unsigned short dw, unsigned short dh);

// NONMATCHING: 63.2% (1436 vs 1492 bytes) logic transcribed from the asm, helper prototypes inferred: fn_80271490 third arg, GDK JPEG loader 4th arg, fn_8001C9E0 6-arg form, desc offsets
extern "C" long fn_80270D9C(void* selfp) {
    char* self = (char*)selfp;
    char* root = (char*)lbl_8054E178;
    if (*(long*)(root + 0x490) != 0) return 0;
    if (*(long*)(self + 0x18) != 0) {
        *(long*)(self + 0x18) = 0;
        *(long*)(self + 0x14) = 1;
        return 0;
    }
    void** pp = *(void***)(self + 0xc);
    if (pp != 0 && *pp != 0) *(long*)((char*)*pp + 0x20) = -1;
    if (*(short*)(self + 0x10) != *(short*)(self + 0x12)) *(long*)(self + 0x14) = 1;
    if (*(long*)(self + 0x14) == 0) return 0;
    *(short*)(self + 0x10) = *(short*)(self + 0x12);
    *(long*)(self + 0x14) = 0;

    long fresh = 1;
    char* tex = *(char**)(self + 4);
    void* (*lock)(void*, void*, long, long) = (void* (*)(void*, void*, long, long))(*(void***)root)[0x6c / 4];
    void* img = lock(root, tex, 0, 0);
    unsigned long w = *(unsigned short*)(tex + 8);
    unsigned long h = *(unsigned short*)(tex + 0xa);
    void* dst = 0;
    void* buffers = *(void**)(root + 0x1AFA8);
    if (buffers != 0) dst = FB_pu8_Lock__13AFX_S_BuffersFUl(buffers, (w * h) << 2);
    if (dst == 0) {
        void* info = fn_80007368(lbl_804A807C);
        dst = fn_800401B0(lbl_804A807C, (w * h) << 2, 0x20, *(unsigned long*)((char*)info + 0x24));
        fresh = 0;
    }

    if (*(long*)(self + 0x28) != 0) {
        if (pp == 0 || *pp == 0) {
            memset(dst, 0, (w * h) << 2);
        } else {
            // Grid pass: per tile (x over nx, y over ny) either zero the tile or JPEG-fill it.
            short nx = *(short*)(self + 0x2c);
            short ny = *(short*)(self + 0x2e);
            unsigned long arr1[0x20];   // column edges: arr1[i] = (w/ny)*i, arr1[ny] = w
            unsigned long arr2[0x20];   // row edges: arr2[i] = h - (h/nx)*i, arr2[nx] = 0
            unsigned long stepW = (unsigned short)(w / ny);
            for (long i = 0; i < ny; i++) arr1[i] = stepW * i;
            arr1[ny] = w;
            unsigned long stepH = (unsigned short)(h / nx);
            for (long i = 0; i < nx; i++) arr2[i] = h - stepH * i;
            arr2[nx] = 0;
            for (long x = 0; x < nx; x++) {
                for (long y = 0; y < ny; y++) {
                    unsigned long cell = *(unsigned long*)(self + 0x30 + 4 * x + 0x20 * y);
                    long r = fn_80271490(*pp, cell, pp);
                    unsigned long x0 = arr1[y];
                    unsigned long x1 = arr1[y + 1];
                    if (r == 0) {
                        for (unsigned long row = arr2[x + 1]; row < arr2[x]; row++)
                            for (unsigned long col = x0; col < x1; col++)
                                ((unsigned long*)dst)[row * w + col] = 0;
                    } else {
                        unsigned char desc[0x14];
                        memset(desc, 0, 0x14);
                        GDK_images_JPEG_b_LoadFromBuffer__FPUcP18GDK_tt_images_DescUlUl((unsigned char*)r + 0x10, desc, 1, 0);
                        unsigned long tw = x1 - x0;
                        unsigned long cw = *(unsigned short*)(desc + 0xa);
                        if (cw > tw) cw = tw;
                        unsigned long th = arr2[x] - arr2[x + 1];
                        unsigned long ch = *(unsigned short*)(desc + 0xc);
                        if (ch > th) ch = th;
                        void* nb = fn_800404E8(lbl_804A807C, *(void**)(desc + 4), (unsigned long)((cw * ch) << 2));
                        *(void**)(desc + 4) = nb;
                        fn_8001C9E0(nb, (long)(x1 - x0), (long)(arr2[x] - arr2[x + 1]), nb,
                                    *(unsigned short*)(desc + 0xa), *(unsigned short*)(desc + 0xc));
                        for (unsigned long row = arr2[x + 1]; row < arr2[x]; row++) {
                            unsigned long* drow = (unsigned long*)dst + row * w + x0;
                            unsigned long* srow = (unsigned long*)nb + (row - arr2[x + 1]) * (x1 - x0);
                            for (unsigned long k = 0; k < x1 - x0; k++) drow[k] = srow[k];
                        }
                        GDK_images_FreeDesc__FP18GDK_tt_images_Desc(desc);
                    }
                }
            }
        }
    } else {
        long r = 0;
        void** pp2 = *(void***)(self + 0xc);
        if (pp2 != 0 && *pp2 != 0) r = fn_80271490(*pp2, *(short*)(self + 0x10), pp2);
        if (r == 0) {
            memset(dst, 0, (w * h) << 2);
        } else {
            unsigned char desc[0x14];
            memset(desc, 0, 0x14);
            GDK_images_JPEG_b_LoadFromBuffer__FPUcP18GDK_tt_images_DescUlUl((unsigned char*)r + 0x10, desc, 1, 0);
            GDK_images_ConvertSize32__FPvUsUsPvUsUs(dst, (unsigned short)w, (unsigned short)h, *(void**)(desc + 4),
                                                    *(unsigned short*)(desc + 0xa), *(unsigned short*)(desc + 0xc));
            GDK_images_FreeDesc__FP18GDK_tt_images_Desc(desc);
        }
    }

    if (*(long*)(self + 0x1c) != 0) {
        long v = fn_80026B40(*(long*)(self + 0x24));
        unsigned long* d = (unsigned long*)dst;
        for (long y = 0; y < *(long*)(self + 0x20); y++) {
            for (unsigned long x = 0; x < w; x++) {
                d[y * w + x] = v;
                d[(h - 1 - y) * w + x] = v;
            }
            for (unsigned long x = 0; x < h; x++) {
                d[x * w + y] = v;
                d[x * w + (w - 1 - y)] = v;
            }
        }
    }

    TexConvertRGBAUntileToTile__5K3D_SFPvPCvUsUs(lbl_8054E178, img, dst, (unsigned short)w, (unsigned short)h);
    if (fresh != 0) {
        FB_Unlock__13AFX_S_BuffersFv(*(void**)(root + 0x1AFA8));
    } else {
        fn_800403C4(lbl_804A807C, dst);
    }
    void (*unlock)(void*, void*) = (void (*)(void*, void*))(*(void***)root)[0x70 / 4];
    unlock(lbl_8054E178, tex);
    return 1;
}

// Empty function, kept last so that the callers above use branches to it.
extern "C" void fn_802702D4() {
}
