// Light (LIG / K3D_light) functions and small MTH/ABGR helpers, main.dol 0x80269CE4-0x8026BB98 (packet D0269,
// part of a larger TU).
// K3D_light record layout (0x28 bytes, from the ctor and Duplicate):
//   +0x00 u8 kind (switch selector for the parameter block), +0x04 u32 flags (0x10000 = has secondary record),
//   +0x08 u32, +0x0C u8, +0x10 float (1.0 in the ctor), +0x14 u32, +0x18 data (per-kind parameter block),
//   +0x1C secondary record pointer (0x18 bytes: flags, +4, u8 +8, float +0xC, u32 +0x10, data +0x14).
// Per-kind block sizes: 0,2,3 -> 0x20 (kind 2 = none), 4 -> 0x28, 5/13 -> 0x18, 6 -> 0x48, 7 -> 0x50, 9 -> 0xA0,
// 10 -> 0x40, 11 -> 0x70, 12 -> 0x38; kinds 1 and 8 have no block. Kinds 6 and 7 zero one word of the block.
#include "LyN/lyn.h"

extern "C" void* memset(void*, int, unsigned long);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_80268ED4(void* self);
extern char lbl_804A807C[0x480];

// 0x80269CE4: component-wise minimum of two ABGR colours (one byte per channel).
struct ABGR_ {
    unsigned char b[4];        // +0 low byte .. +3 top byte
};
ABGR_ ABGR_Min(ABGR_ a, ABGR_ b) {
    ABGR_ r;
    unsigned char v;
    v = b.b[0]; if (a.b[0] < v) v = a.b[0]; r.b[0] = v;
    v = b.b[1]; if (a.b[1] < v) v = a.b[1]; r.b[1] = v;
    v = b.b[2]; if (a.b[2] < v) v = a.b[2]; r.b[2] = v;
    v = b.b[3]; if (a.b[3] < v) v = a.b[3]; r.b[3] = v;
    return r;
}

// 0x80269D54: MTH_tt_Box copy (9 words)
struct MTH_tt_Box {
    unsigned long w[9];
    MTH_tt_Box& operator=(const MTH_tt_Box& o);
};
MTH_tt_Box& MTH_tt_Box::operator=(const MTH_tt_Box& o) {
    unsigned long* d = w;
    const unsigned long* s = o.w;
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d[4] = s[4];
    d[5] = s[5]; d[6] = s[6]; d[7] = s[7]; d[8] = s[8];
    return *this;
}

struct MTH_tt_Sphere { unsigned long w[4]; };
struct K3D_LightInstance {
    char p0[4];
    void* obj;                 // +0x04 shape object (vptr at obj+4)
    char p1[0x28 - 0x08];
    char pos[0xB8 - 0x28];     // +0x28 position passed to the shape query
    unsigned char b8;          // +0xB8 light type (shift count into the mask)
    unsigned char b9;          // +0xB9 group
    char pBA[2];
    unsigned long bc;          // +0xBC exclusion mask
    char pC0[4];
    unsigned char c4;          // +0xC4 flags
    char pC5[0xD0 - 0xC5];
    void* d0;                  // +0xD0 type data (first word 100 = skip)
};
struct K3D_RenderList { char p0[4]; K3D_LightInstance** arr; unsigned long count; };

class K3D {
public:
    void LIG_InitLights();
    void LIG_InitColors(unsigned long c);
    K3D_LightInstance* LIG_EnumBy_(const K3D_RenderList& rl, unsigned long* idx, unsigned long a6, unsigned long a7,
                                   unsigned long a8, unsigned short a9) const;
    unsigned long LIG_u32_Select(K3D_LightInstance** pp, unsigned long a2, unsigned long a3, unsigned long a4,
                                 unsigned long a5, unsigned long a6);
    unsigned long LIG_u32_FindMostInfluentLights(const K3D_RenderList& rl, unsigned long a, unsigned long b,
                                                 unsigned long c, unsigned short d, MTH_tt_Box box,
                                                 K3D_LightInstance** out, unsigned long e, unsigned long f, float* g);
    unsigned long LIG_u32_FindMostInfluentLights(const K3D_RenderList& rl, unsigned long a, unsigned long b,
                                                 unsigned long c, unsigned short d, MTH_tt_Sphere sph,
                                                 K3D_LightInstance** out, unsigned long e, unsigned long f, float* g);
    char p0[0xBD];
    unsigned char bd;          // +0xBD
    char pBE[0xC1 - 0xBE];
    unsigned char c1;          // +0xC1
    unsigned char c2;          // +0xC2
    char pC3[0x430 - 0xC3];
    void* r430;                // light source of the current view (K3D_LightSrc)
    char p1[0x45C - 0x434];
    unsigned long r45C;
    unsigned long r460;
    unsigned long r464;
    char p2[0x89C - 0x468];
    unsigned long r89C;
    char p3[0x8E8 - 0x8A0];
    void* r8E8;                // render list owner (render list at +0x3F8)
};

// Light source record at K3D+0x430 (the query shape comes from the object at +4).
struct K3D_LightSrc {
    char p0[4];
    void* obj;                 // +0x04 shape object (vptr at obj+4, flags at obj+8)
    unsigned long flags;       // +0x08 bits 0/1/2: negate the box axes x/y/z
    char p1[0x28 - 0x0C];
    char pos[0xCE - 0x28];     // +0x28 centre/position passed by pointer to the shape query
    unsigned char ce;          // +0xCE
};
struct K3D_LightObj_ { char p0[4]; void* vptr; unsigned long flags; };

extern K3D* lbl_8054E178;

// Virtual shape test (slot 0x50): nonzero when the light's position is inside the box/sphere.
inline unsigned long LIG_ShapeTest(void* obj, void* pos, void* box) {
    void* vt = ((K3D_LightObj_*)obj)->vptr;
    return ((unsigned long (*)(void*, void*, void*))(*(void**)((char*)vt + 0x50)))(obj, pos, box);
}

// Virtual shape query: vtable at obj+4, slot given by its byte offset (0x40 box, 0x4C sphere).
inline void LIG_ShapeQuery(void* obj, unsigned long slot, void* in, void* out) {
    void* vt = ((K3D_LightObj_*)obj)->vptr;
    ((void (*)(void*, void*, void*))(*(void**)((char*)vt + slot)))(obj, in, out);
}

// NONMATCHING: 94.0% register allocation of the arguments and the clrlwi on the us argument (logic verified)
// 0x80269DA0 (sphere or box from the source, then FindMostInfluentLights)
unsigned long K3D::LIG_u32_Select(K3D_LightInstance** pp, unsigned long a2, unsigned long a3, unsigned long a4,
                                  unsigned long a5, unsigned long a6) {
    K3D_LightSrc* src = (K3D_LightSrc*)lbl_8054E178->r430;
    const K3D_RenderList* list = (const K3D_RenderList*)((char*)lbl_8054E178->r8E8 + 0x3F8);
    unsigned long r29 = a6 | 0xC;
    if (src == 0) return 0;
    void* obj = src->obj;
    if (obj == 0) return 0;
    if (((K3D_LightObj_*)obj)->flags & 1) {
        MTH_tt_Sphere sph;
        LIG_ShapeQuery(obj, 0x4C, src->pos, &sph);
        MTH_tt_Sphere copy = sph;
        return lbl_8054E178->LIG_u32_FindMostInfluentLights(*list, a4, a5, r29, src->ce, copy, pp, a2, a3, 0);
    }
    MTH_tt_Box box;
    LIG_ShapeQuery(obj, 0x40, src->pos, &box);
    float* f = (float*)&box;
    K3D_LightSrc* s2 = (K3D_LightSrc*)lbl_8054E178->r430;
    if (s2->flags & 1) {
        float a = f[6];
        float b = f[3];
        f[3] = -a;
        f[6] = -b;
    }
    if (s2->flags & 2) {
        float a = f[7];
        float b = f[4];
        f[4] = -a;
        f[7] = -b;
    }
    if (s2->flags & 4) {
        float a = f[8];
        float b = f[5];
        f[5] = -a;
        f[8] = -b;
    }
    MTH_tt_Box boxCopy = box;
    return lbl_8054E178->LIG_u32_FindMostInfluentLights(*list, a4, a5, r29, src->ce, boxCopy, pp, a2, a3, 0);
}

// 0x8026A550
void K3D::LIG_InitLights() {
    r464 = r460;
    r45C = r460;
    fn_80268ED4(this);
}

// NONMATCHING: 88.6% loop register allocation (logic verified)
// 0x8026A880 (const member; scans the render list from *idx with a group/flag filter)
K3D_LightInstance* K3D::LIG_EnumBy_(const K3D_RenderList& rl, unsigned long* idx, unsigned long a6, unsigned long a7,
                                    unsigned long a8, unsigned short a9) const {
    unsigned long c = (unsigned char)(c2 | ~c1);
    unsigned long n = rl.count;
    while (*idx < n) {
        unsigned long i = *idx;
        *idx = i + 1;
        K3D_LightInstance* L = rl.arr[i];
        if (L->c4 & bd) continue;
        if (!((1UL << L->b8) & a6)) continue;
        if (L->b9 != a7) continue;
        if (L->bc & a8) continue;
        if (!((unsigned char)a9 & L->c4 & c)) continue;
        return L;
    }
    *idx = 0;
    return 0;
}

// NONMATCHING: 98.5% float compare form (logic verified)
// 0x8026AE34 (sorted insert by key a into three parallel arrays, capped at max)
void LIG_InsertLight(K3D_LightInstance* L, float a, float b, unsigned long* cnt, K3D_LightInstance** arr, float* fa,
                     float* fb, unsigned long max) {
    if (*cnt != 0) {
        unsigned long n = *cnt + 1;
        if (max <= n) n = max;
        for (unsigned long i = 0; i < n; i++) {
            if (a >= fa[i]) continue;
            unsigned long j = n - 1;
            while (j > i) {
                unsigned long k = j - 1;
                arr[j] = arr[k];
                fa[j] = fa[k];
                fb[j] = fb[k];
                j = k;
            }
            arr[i] = L;
            fa[i] = a;
            fb[i] = b;
            *cnt = n;
            return;
        }
    } else {
        arr[0] = L;
        fa[0] = a;
        fb[0] = b;
        *cnt = 1;
    }
}

float f32_ComputeLightScore(K3D_LightInstance* L, const MTH_tt_Vector3* v, float* out);

// NONMATCHING: 83.6% parameter register order and frame layout (alloca frame, logic verified)
// 0x8026AF00 (box query; the scored branch is taken when a3 != 0, otherwise lights are collected as they come)
unsigned long K3D::LIG_u32_FindMostInfluentLights(const K3D_RenderList& rl, unsigned long a, unsigned long b,
                                                  unsigned long c, unsigned short d, MTH_tt_Box box,
                                                  K3D_LightInstance** pp, unsigned long e, unsigned long f, float* g) {
    unsigned long idx = 0;
    unsigned long cnt = 0;
    float sc;
    K3D_LightInstance* L = LIG_EnumBy_(rl, &idx, a, (unsigned char)b, c, (unsigned char)d);
    if (f != 0) {
        float* A = (float*)__alloca(e * 4);
        float* B = g;
        if (g == 0) {
            B = (float*)__alloca(e * 4);
        }
        for (unsigned long i = 0; i < e; i++) {
            A[i] = 3.402823466e+38f;
            B[i] = 3.402823466e+38f;
        }
        if (a & 0x800) {
            K3D_LightInstance* top = *(K3D_LightInstance**)((char*)lbl_8054E178->r430 + 0x174);
            if (top != 0) {
                LIG_InsertLight(top, 0.0f, 0.0f, &cnt, pp, A, B, e);
            }
        }
        b = (unsigned char)b;
        d = (unsigned char)d;
        for (; L != 0; L = LIG_EnumBy_(rl, &idx, a, b, c, d)) {
            if (L->obj != 0) {
                if (!LIG_ShapeTest(L->obj, L->pos, &box)) continue;
            }
            if (L->b8 == 0xB) {
                if (*(unsigned long*)L->d0 == 0x64) continue;
            }
            float ret = f32_ComputeLightScore(L, (const MTH_tt_Vector3*)&box, &sc);
            LIG_InsertLight(L, ret, sc, &cnt, pp, A, B, e);
        }
        return cnt;
    }
    b = (unsigned char)b;
    d = (unsigned char)d;
    for (; L != 0; L = LIG_EnumBy_(rl, &idx, a, b, c, d)) {
        if (L->obj != 0) {
            if (!LIG_ShapeTest(L->obj, L->pos, &box)) continue;
        }
        pp[cnt] = L;
        cnt++;
        if (cnt >= e) return cnt;
    }
    return cnt;
}

// Virtual shape test (slot 0x54): the sphere variant of LIG_ShapeTest.
inline unsigned long LIG_SphereTest(void* obj, void* pos, void* sph) {
    void* vt = ((K3D_LightObj_*)obj)->vptr;
    return ((unsigned long (*)(void*, void*, void*))(*(void**)((char*)vt + 0x54)))(obj, pos, sph);
}

// NONMATCHING: 82.5% parameter register order and frame layout (alloca frame, logic verified)
// 0x8026B160 (sphere query; same shape as the box variant without the axis flips and the type-11 skip)
unsigned long K3D::LIG_u32_FindMostInfluentLights(const K3D_RenderList& rl, unsigned long a, unsigned long b,
                                                  unsigned long c, unsigned short d, MTH_tt_Sphere sph,
                                                  K3D_LightInstance** pp, unsigned long e, unsigned long f, float* g) {
    unsigned long idx = 0;
    unsigned long cnt = 0;
    float sc;
    K3D_LightInstance* L = LIG_EnumBy_(rl, &idx, a, (unsigned char)b, c, (unsigned char)d);
    if (f != 0) {
        float* A = (float*)__alloca(e * 4);
        float* B = g;
        if (g == 0) {
            B = (float*)__alloca(e * 4);
        }
        for (unsigned long i = 0; i < e; i++) {
            A[i] = 3.402823466e+38f;
            B[i] = 3.402823466e+38f;
        }
        b = (unsigned char)b;
        d = (unsigned char)d;
        for (; L != 0; L = LIG_EnumBy_(rl, &idx, a, b, c, d)) {
            if (L->obj != 0) {
                if (!LIG_SphereTest(L->obj, L->pos, &sph)) continue;
            }
            float ret = f32_ComputeLightScore(L, (const MTH_tt_Vector3*)&sph, &sc);
            LIG_InsertLight(L, ret, sc, &cnt, pp, A, B, e);
        }
        return cnt;
    }
    b = (unsigned char)b;
    d = (unsigned char)d;
    for (; L != 0; L = LIG_EnumBy_(rl, &idx, a, b, c, d)) {
        if (L->obj != 0) {
            if (!LIG_SphereTest(L->obj, L->pos, &sph)) continue;
        }
        pp[cnt] = L;
        cnt++;
        if (cnt >= e) return cnt;
    }
    return cnt;
}

// 0x8026B364
void K3D::LIG_InitColors(unsigned long) {
    if (r460 != 0) {
        r464 = r460;
    } else if (r89C != 0) {
        r464 = r89C;
    }
    r45C = r464;
}

// Secondary record (0x18 bytes) pointed to by K3D_light::sub.
struct K3D_light_Rec {
    unsigned long flags;       // +0x00
    unsigned long f04;         // +0x04
    unsigned char b08;         // +0x08
    float f0C;                 // +0x0C
    unsigned long f10;         // +0x10
    void* data;                // +0x14
};

struct K3D_light {
    unsigned char kind;        // +0x00
    unsigned char b1;          // +0x01
    unsigned char b2;          // +0x02
    signed char b3;            // +0x03
    unsigned long flags;       // +0x04
    unsigned long f08;         // +0x08
    unsigned char b0C;         // +0x0C
    float f10;                 // +0x10
    unsigned long f14;         // +0x14
    void* data;                // +0x18 per-kind parameter block
    K3D_light_Rec* sub;        // +0x1C secondary record
    unsigned long f20;         // +0x20
    unsigned long f24;         // +0x24

    K3D_light();
    ~K3D_light();
    void DestroyParams();
    static void Duplicate(K3D_light* dst, const K3D_light* src);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

extern "C" void fn_8026B4FC(K3D_light* self);
extern "C" void fn_8026B650(K3D_light* self);
extern "C" void fn_8026B814(K3D_light* self);
extern "C" unsigned long fn_8026B818(K3D_light* self, unsigned long which);

// 0x8026B394
K3D_light::K3D_light() {
    kind = 2;
    b2 = 1;
    b3 = -1;
    b1 = 0;
    memset((char*)this + 4, 0, 0x18);
    flags = 0x21;
    f10 = 1.0f;
    f08 = 0xFFFFFF00;
    f14 = 0;
    b0C = 1;
    sub = 0;
    f20 = 0;
    f24 = 0;
    fn_8026B818(this, 0);
}

// 0x8026B430 (deleting destructor: the operator delete above is the heap free)
K3D_light::~K3D_light() {
    DestroyParams();
}

// 0x8026B488
void K3D_light::DestroyParams() {
    if (data != 0) {
        fn_800403C4(lbl_804A807C, data);
    }
    if (sub != 0) {
        if (sub->data != 0) {
            fn_800403C4(lbl_804A807C, sub->data);
        }
        fn_800403C4(lbl_804A807C, sub);
    }
}

// NONMATCHING: 93.6% kind dispatch register allocation (logic verified)
// 0x8026B4FC (unnamed; R4: Reinit)
extern "C" void fn_8026B4FC(K3D_light* self) {
    if (!(self->flags & 0x10000) || self->sub == 0) {
        switch (self->kind) {
        case 6:
            *(unsigned long*)((char*)self->data + 0x40) = 0;
            return;
        case 7:
            *(unsigned long*)((char*)self->data + 0x48) = 0;
            return;
        }
    }
    K3D_light_Rec* s = self->sub;
    self->flags = s->flags;
    self->f08 = s->f04;
    self->b0C = s->b08;
    self->f10 = s->f0C;
    self->f14 = s->f10;
    if (self->kind > 0xD) return;
    switch (self->kind) {
    case 0:  memcpy(self->data, s->data, 0x20); return;
    case 3:  memcpy(self->data, s->data, 0x20); return;
    case 12: memcpy(self->data, s->data, 0x38); return;
    case 13: memcpy(self->data, s->data, 0x18); return;
    case 4:  memcpy(self->data, s->data, 0x28); return;
    case 5:  memcpy(self->data, s->data, 0x18); return;
    case 6:  memcpy(self->data, s->data, 0x48); return;
    case 7:  memcpy(self->data, s->data, 0x50); return;
    case 9:  memcpy(self->data, s->data, 0xA0); return;
    case 10: memcpy(self->data, s->data, 0x40); return;
    case 11: memcpy(self->data, s->data, 0x70); return;
    default: return;
    }
}

// NONMATCHING: 98.0% sub-record null-check layout (logic verified)
// 0x8026B650 (unnamed; R4: Uninit): saves this record and the block into the secondary record.
extern "C" void fn_8026B650(K3D_light* self) {
    if (!(self->flags & 0x10000)) return;
    if (self->sub != 0) {
        self->sub->flags = self->flags;
        self->sub->f04 = self->f08;
        self->sub->b08 = self->b0C;
        self->sub->f0C = self->f10;
        self->sub->f10 = self->f14;
        if (self->kind > 0xD) return;
        switch (self->kind) {
        case 0:  memcpy(self->sub->data, self->data, 0x20); break;
        case 3:  memcpy(self->sub->data, self->data, 0x20); break;
        case 12: memcpy(self->sub->data, self->data, 0x38); break;
        case 13: memcpy(self->sub->data, self->data, 0x18); break;
        case 4:  memcpy(self->sub->data, self->data, 0x28); break;
        case 5:  memcpy(self->sub->data, self->data, 0x18); break;
        case 6:
            memcpy(self->sub->data, self->data, 0x48);
            *(unsigned long*)((char*)self->sub->data + 0x40) = 0;
            break;
        case 7:
            memcpy(self->sub->data, self->data, 0x50);
            *(unsigned long*)((char*)self->sub->data + 0x48) = 0;
            break;
        case 9:  memcpy(self->sub->data, self->data, 0xA0); break;
        case 10: memcpy(self->sub->data, self->data, 0x40); break;
        case 11: memcpy(self->sub->data, self->data, 0x70); break;
        default: break;
        }
    }
}

// 0x8026B814 (unnamed; R4: AfterLoading), empty
extern "C" void fn_8026B814(K3D_light*) {
}

// 0x8026B818 (unnamed; R4: u32_AllocateSpecificData). which == 0: the primary record (this+4), else the secondary
// record. Frees the old block, allocates the block of the current kind and returns its size (0 = none).
extern "C" unsigned long fn_8026B818(K3D_light* self, unsigned long which) {
    K3D_light_Rec* r;
    if (which == 0) {
        r = (K3D_light_Rec*)&self->flags;
    } else {
        r = self->sub;
        if (r == 0) return 0;
    }
    if (r->data != 0) {
        fn_800403C4(lbl_804A807C, r->data);
    }
    switch (self->kind) {
    case 0:
        r->data = fn_800400DC(lbl_804A807C, 0x20, 1);
        memset(r->data, 0, 0x20);
        return 0x20;
    case 2:
        r->data = 0;
        break;
    case 3:
        r->data = fn_800400DC(lbl_804A807C, 0x20, 1);
        memset(r->data, 0, 0x20);
        return 0x20;
    case 12:
        r->data = fn_800400DC(lbl_804A807C, 0x38, 1);
        memset(r->data, 0, 0x38);
        return 0x38;
    case 13:
        r->data = fn_800400DC(lbl_804A807C, 0x18, 1);
        memset(r->data, 0, 0x18);
        return 0x18;
    case 4:
        r->data = fn_800400DC(lbl_804A807C, 0x28, 1);
        memset(r->data, 0, 0x28);
        return 0x28;
    case 5:
        r->data = fn_800400DC(lbl_804A807C, 0x18, 1);
        memset(r->data, 0, 0x18);
        return 0x18;
    case 6:
        r->data = fn_800400DC(lbl_804A807C, 0x48, 1);
        memset(r->data, 0, 0x48);
        return 0x48;
    case 7:
        r->data = fn_800400DC(lbl_804A807C, 0x50, 1);
        memset(r->data, 0, 0x50);
        return 0x50;
    case 9:
        r->data = fn_800400DC(lbl_804A807C, 0xA0, 1);
        memset(r->data, 0, 0xA0);
        return 0xA0;
    case 10:
        r->data = fn_800400DC(lbl_804A807C, 0x40, 1);
        memset(r->data, 0, 0x40);
        return 0x40;
    case 11:
        r->data = fn_800400DC(lbl_804A807C, 0x70, 1);
        memset(r->data, 0, 0x70);
        return 0x70;
    default:
        break;
    }
    return 0;
}

// 0x8026BAC0 (R4: Duplicate). Static: the mangled name has no implicit this.
void K3D_light::Duplicate(K3D_light* dst, const K3D_light* src) {
    dst->DestroyParams();
    memcpy(dst, src, 0x28);
    dst->data = 0;
    dst->sub = 0;
    unsigned long size = fn_8026B818(dst, 0);
    memcpy(dst->data, src->data, size);
    switch (dst->kind) {
    case 6:
        *(unsigned long*)((char*)dst->data + 0x40) = 0;
        break;
    case 7:
        *(unsigned long*)((char*)dst->data + 0x48) = 0;
        break;
    }
    if (dst->flags & 0x10000) {
        dst->sub = (K3D_light_Rec*)fn_8001CBD8(lbl_804A807C, 0x18);
        memset(dst->sub, 0, 0x18);
        fn_8026B818(dst, 1);
        fn_8026B650(dst);
    }
}
