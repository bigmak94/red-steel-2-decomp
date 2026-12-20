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
extern "C" void* memset_generic(void* dst, int c, unsigned long n);

// Branch-free min/max (fsel + frsp); macros because an inline function using __fsel is not inlined.
#define MTH_M_f32_Max(a, b) ((float)__fsel((a) - (b), (a), (b)))
#define MTH_M_f32_Min(a, b) ((float)__fsel((a) - (b), (b), (a)))

// Render root lbl_8054E178 (K3D_S) seen through its vtable: slot 0x6C locks a texture's image for writing,
// slot 0x70 unlocks it (vtable slot = 8 + 4 * index).
struct K3D_S {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void* LockTexture(void* tex, long a, long b);   // 0x6C
    virtual void UnlockTexture(void* tex);                  // 0x70
    void TexConvertRGBAUntileToTile(void* dst, const void* src, unsigned short w, unsigned short h);
};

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
    long cells[8][8];           // 0x30 picture id per tile (memset to -1, the 3x3 corner holds ids 0..8)

    K3D_texpro_photo* po_GetNewInstance(BIG_S* big, K3D_texture* tex);
    unsigned long* pu32_LoadFromBuffer(unsigned long* buf);
    void Reinit();
};

// Empty function at 802702D4 is defined at the end of this file (so callers keep their branch).
extern "C" void fn_802702D4();

// Virtual slot 0x24 is called only when the object at self+4 has a non-zero word at +4.
// Texture provider base seen through its vtable: slot 0x24 (index 7) is the image update hook.
struct K3D_texpro_vt {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void Update();   // 0x24
};
extern "C" void fn_802702D8(K3D_texpro_vt* self) {
    char* sub = (char*)*(void**)((char*)self + 4);
    if (*(long*)(sub + 4) == 0) return;
    self->Update();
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

K3D_texpro_perlin* K3D_texpro_perlin::po_GetNewInstance(BIG_S* big, K3D_texture* tex) {
    unsigned long* tab = (unsigned long*)fn_802CC540(0);
    char* heap = lbl_804A807C;
    void* mem = fn_800400DC(heap, 0x38,
        *(unsigned long*)(heap + (tab ? tab[*(unsigned long*)(heap + 0x388)] : 0) * 0x2c + 0x3c));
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
float K3D_texpro_perlin::Noise(long x, long y) {
    long n = x + y * 0x894AD3;
    n += seed;
    n = (n << 13) ^ n;
    return 1.0f - (float)((n * (n * n * 15731 + 789221) + 1376312589) & 0x7fffffff) / 1073741800.0f;
}

// Cosine interpolation between a and b (t in [0, 1]). cos(pi*t) uses the engine's range-folded polynomial
// cosine (Taylor series in x^2 on [0, pi/2]), written in place.
#define K3D_CosPoly(u) r = r * (u) + k1; r = r * (u) - k2; r = r * (u) + k3; r = r * (u) - k4; r = r * (u) + k5

// The accumulator r stays in one register in the original (no live-range splitting): opt_lifetimes off.
#pragma push
#pragma opt_lifetimes off
extern "C" float fn_80270624(void* self, float a, float b, float t) {
    float k1, k2, k3, k4, k5, r;
    float x = 3.1415927f * t;
    if (x < 0.0f) x = -x;
    r = -0.0000002605f;
    k1 = 0.0000247609f;
    k2 = 0.0013888397f;
    k3 = 0.04166664f;
    k4 = 0.5f;
    k5 = 1.0f;
    if (x <= 3.1415927f) {
        if (x <= 1.5707964f) {
            float u = x * x;
            K3D_CosPoly(u);
        } else {
            float u = 1.5707964f - (x - 1.5707964f);
            u = u * u;
            K3D_CosPoly(u);
            r = -r;
        }
    } else if (x < 4.712389f) {
        float u = x - 3.1415927f;
        u = u * u;
        K3D_CosPoly(u);
        r = -r;
    } else {
        float u = 1.5707964f - (x - 4.712389f);
        u = u * u;
        K3D_CosPoly(u);
    }
    float w = 0.5f * (1.0f - r);
    return a * (1.0f - w) + b * w;
}
#pragma pop

// fn_80270624 is a member function in the original (this passed in r3, unused).
float K3D_texpro_perlin::InterpolateNoise(float x, float y) {
    long ix = (long)x;
    float fx = x - (float)ix;
    long iy = (long)y;
    float fy = y - (float)iy;
    float n00 = Noise(ix, iy);
    float n10 = Noise(ix + 1, iy);
    float n01 = Noise(ix, iy + 1);
    float n11 = Noise(ix + 1, iy + 1);
    float top = fn_80270624(this, n00, n10, fx);
    float bottom = fn_80270624(this, n01, n11, fx);
    return fn_80270624(this, top, bottom, fy);
}

float K3D_texpro_perlin::PerlinNoise(long x, long y) {
    float sum, a, f;
    f = freq;
    a = amp;
    sum = 0.0f;
    for (unsigned long i = 0; i < octaves; i++) {
        float px = ((float)x * f) / scale;
        float py = ((float)y * f) / scale;
        float n = InterpolateNoise(px, py);
        sum = a * n + sum;
        f *= 2.0f;
        a = a * persist;
    }
    return sum;
}

void K3D_texpro_perlin::MakeImage() {
    float lo = 1000000.0f;
    float hi = -1000000.0f;
    if (octaves == 0) octaves = 1;
    if (octaves > 0x20) octaves = 0x20;
    unsigned long* buf = (unsigned long*)((K3D_S*)lbl_8054E178)->LockTexture(tex, 0, 0);
    if (buf == 0) return;
    long x;
    long y;
    if (flags & 1) {
        for (y = 0; y < ((K3D_TexInfo_*)tex)->h; y++) {
            for (x = 0; x < ((K3D_TexInfo_*)tex)->w; x++) {
                float n = PerlinNoise(x, y);
                lo = MTH_M_f32_Min(lo, n);
                hi = MTH_M_f32_Max(n, hi);
            }
        }
    }
    for (y = 0; y < ((K3D_TexInfo_*)tex)->h; y++) {
        for (x = 0; x < ((K3D_TexInfo_*)tex)->w; x++) {
            float n = PerlinNoise(x, y);
            n += offset;
            n *= gain;
            if (flags & 1) n = (n - lo) / (hi - lo);
            *buf++ = ABGR_u32_Interpol2Colors__FUlUlf(colA, colB, n);
        }
    }
    ((K3D_S*)lbl_8054E178)->UnlockTexture(tex);
}

const char* K3D_texpro_perlin::GetName() const {
    return "Perlin Noise";
}

// Photo texture: constructor (base ctor, vtable, defaults, then the table fill).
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
    memset_generic(p->cells, -1, 0x100);
    p->cells[0][0] = 0;
    p->cells[0][1] = 1;
    p->cells[0][2] = 2;
    p->cells[1][0] = 3;
    p->cells[1][1] = 4;
    p->cells[1][2] = 5;
    p->cells[2][0] = 6;
    p->cells[2][1] = 7;
    p->cells[2][2] = 8;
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

// Photo texture update (per frame): lock the target image, fill it from the photo album's JPEG records
// (either one picture scaled to the whole image, or a grid of nx * ny tiles, each with its own picture),
// optionally draw a border, convert to the GX tiled format, unlock.
struct GDK_tt_images_Desc {
    unsigned long f0;           // 0x00
    void* data;                 // 0x04 (32-bit pixels)
    char pad08[2];
    unsigned short w;           // 0x0A
    unsigned short h;           // 0x0C
    unsigned short f0E;         // 0x0E
    unsigned char bpp;          // 0x10
    unsigned char f11;          // 0x11
    char pad12[2];
};
struct AFX_S_Buffers {
    unsigned char* FB_pu8_Lock(unsigned long size);   // borrow the shared frame buffer as scratch
    void FB_Unlock();
};
struct K3D_PhotoAlbum_ {        // *self->album: header word = size in bytes, records from +0x28
    char pad00[0x20];
    long f20;                   // 0x20 (set to -1 on every update)
};
struct K3D_PhotoRec_ {          // record: +0 id, +4 size, +0x10 JPEG data
    long id;
    long size;
    char pad08[8];
    unsigned char jpeg[1];
};
struct K3D_texpro_photo_ {
    void* vptr;                 // 0x00
    K3D_TexInfo_* tex;          // 0x04
    char pad08[4];
    K3D_PhotoAlbum_** album;    // 0x0C
    short cur;                  // 0x10 picture shown
    short req;                  // 0x12 picture requested
    long dirty;                 // 0x14
    long reset;                 // 0x18
    long border;                // 0x1C
    long borderWidth;           // 0x20
    long borderColor;           // 0x24
    long grid;                  // 0x28
    short nx;                   // 0x2C tile rows
    short ny;                   // 0x2E tile columns
    long cells[8][8];           // 0x30 picture id per tile: cells[column][row]
};
// Finds the record with the given id in an album (defined after this file's range).
extern "C" K3D_PhotoRec_* fn_80271490(K3D_PhotoAlbum_* album, long id);
extern "C" void* fn_800401B0(void* heap, unsigned long size, long align, unsigned long extra);
extern "C" void* fn_800404E8(void* heap, void* old, unsigned long bytes);
extern "C" unsigned long fn_80026B40(long color);
extern "C" void fn_8001C9E0(void* dst, long w, long h, void* src, unsigned short sw, unsigned short sh);
void GDK_images_FreeDesc(GDK_tt_images_Desc* d);
void GDK_images_ConvertSize32(void* dst, unsigned short w, unsigned short h, void* src, unsigned short sw, unsigned short sh);
// The mangled name carries a 4th (unused) parameter, but every call site here passes only three arguments
// (r6 is never set): declared through its symbol with three parameters.
extern "C" long GDK_images_JPEG_b_LoadFromBuffer__FPUcP18GDK_tt_images_DescUlUl(unsigned char* buf,
                                                                              GDK_tt_images_Desc* d, unsigned long flag);

inline unsigned long K3D_MaxU(unsigned long a, unsigned long b) { return a < b ? b : a; }

// NONMATCHING: 98.6% one register copy at the frame-buffer lock (target keeps the buffers pointer in r4); logic verified
extern "C" long fn_80270D9C(void* selfp) {
    K3D_texpro_photo_* self = (K3D_texpro_photo_*)selfp;
    if (*(long*)((char*)lbl_8054E178 + 0x490) != 0) return 0;
    if (self->reset != 0) {
        self->reset = 0;
        self->dirty = 1;
        return 0;
    }
    if (self->album != 0 && *self->album != 0) (*self->album)->f20 = -1;
    if (self->cur != self->req) self->dirty = 1;
    if (self->dirty == 0) return 0;
    self->cur = self->req;
    self->dirty = 0;

    unsigned long* dst;
    long y;
    unsigned short w;
    unsigned short h;
    long x;
    void* img;
    long shared;
    img = ((K3D_S*)lbl_8054E178)->LockTexture(self->tex, 0, 0);
    shared = 1;
    dst = 0;
    w = self->tex->w;
    h = self->tex->h;
    if (*(AFX_S_Buffers**)((char*)lbl_8054E178 + 0x1AFA8) != 0)
        dst = (unsigned long*)(*(AFX_S_Buffers**)((char*)lbl_8054E178 + 0x1AFA8))->FB_pu8_Lock(w * h << 2);
    if (dst == 0) {
        dst = (unsigned long*)fn_800401B0(lbl_804A807C, w * h << 2, 0x20,
                                          *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
        shared = 0;
    }

    K3D_PhotoRec_* rec;
    GDK_tt_images_Desc desc;
    if (self->grid != 0) {
        if (self->album == 0 || *self->album == 0) {
            memset(dst, 0, w * h << 2);
        } else {
            long cols[9];   // column edges: cols[i] = i * (w / ny), cols[ny] = w
            long rows[9];   // row edges, top to bottom: rows[i] = h - i * (h / nx), rows[nx] = 0
            unsigned short stepW;
            long i;
            unsigned short stepH;
            stepW = w / self->ny;
            for (i = 0; i < self->ny; i++) cols[i] = stepW * i;
            cols[i] = w;
            stepH = h / self->nx;
            for (i = 0; i < self->nx; i++) rows[i] = h - stepH * i;
            rows[i] = 0;
            for (x = 0; x < self->nx; x++) {
                for (y = 0; y < self->ny; y++) {
                    rec = fn_80271490(*self->album, self->cells[y][x]);
                    if (rec == 0) {
                        long col;
                        long row;
                        for (row = rows[x + 1]; row < rows[x]; row++) {
                            unsigned long* d = dst + row * w + cols[y];
                            for (col = cols[y]; col < cols[y + 1]; col++) *d++ = 0;
                        }
                    } else {
                        memset(&desc, 0, 0x14);
                        GDK_images_JPEG_b_LoadFromBuffer__FPUcP18GDK_tt_images_DescUlUl(rec->jpeg, &desc, 1);
                        unsigned short cw = K3D_MaxU(desc.w, cols[y + 1] - cols[y]);
                        unsigned short ch = K3D_MaxU(desc.h, rows[x] - rows[x + 1]);
                        desc.data = fn_800404E8(lbl_804A807C, desc.data, cw * ch << 2);
                        fn_8001C9E0(desc.data, cols[y + 1] - cols[y], rows[x] - rows[x + 1], desc.data, desc.w, desc.h);
                        for (long row = rows[x + 1]; row < rows[x]; row++) {
                            unsigned long* d = dst + row * w + cols[y];
                            unsigned long* s = (unsigned long*)desc.data + (row - rows[x + 1]) * (cols[y + 1] - cols[y]);
                            for (long col = cols[y]; col < cols[y + 1]; col++) *d++ = *s++;
                        }
                        GDK_images_FreeDesc(&desc);
                    }
                }
            }
        }
    } else {
        if (self->album == 0 || *self->album == 0) {
            rec = 0;
        } else {
            rec = fn_80271490(*self->album, self->cur);
        }
        if (rec == 0) {
            memset(dst, 0, w * h << 2);
        } else {
            memset(&desc, 0, 0x14);
            GDK_images_JPEG_b_LoadFromBuffer__FPUcP18GDK_tt_images_DescUlUl(rec->jpeg, &desc, 1);
            GDK_images_ConvertSize32(dst, w, h, desc.data, desc.w, desc.h);
            GDK_images_FreeDesc(&desc);
        }
    }

    if (self->border != 0) {
        unsigned long c = fn_80026B40(self->borderColor);
        for (y = 0; y < self->borderWidth; y++) {
            unsigned short k;
            unsigned long* top = dst + y * w;
            unsigned long* bottom = dst + (h - 1 - y) * w;
            unsigned long* right = dst + (w - 1 - y);
            unsigned long* left = dst + y;
            for (k = 0; k < w; k++) {
                *top++ = c;
                *bottom++ = c;
            }
            for (k = 0; k < h; k++) {
                *left = c;
                left += w;
                *right = c;
                right += w;
            }
        }
    }

    ((K3D_S*)lbl_8054E178)->TexConvertRGBAUntileToTile(img, dst, w, h);
    if (shared != 0) {
        (*(AFX_S_Buffers**)((char*)lbl_8054E178 + 0x1AFA8))->FB_Unlock();
    } else {
        fn_800403C4(lbl_804A807C, dst);
    }
    ((K3D_S*)lbl_8054E178)->UnlockTexture(self->tex);
    return 1;
}

// Empty function, kept last so that the callers above use branches to it.
extern "C" void fn_802702D4() {
}
