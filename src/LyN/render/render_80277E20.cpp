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
    K3D_VertexFormat_S* CreateVertexFormat(unsigned long n);
};

K3D_VertexFormat_S* K3D_VertexFormatManager_S::CreateVertexFormat(unsigned long n) {
    void* p;
    long one = 1;
    void* pool = VFPool();
    POOL_FLD(long, pool, 0x24) = one;
    long c = POOL_FLD(long, pool, 0x20) + 1;
    POOL_FLD(long, pool, 0x20) = c;
    POOL_FLD(long, pool, c * 4) = one;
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

extern "C" void* fn_800404E8(void* heap, void* old, unsigned long size);    // heap realloc (old table, new size)
extern "C" void* memset_generic(void* p, int c, unsigned long n);
#define STR2_D(T, off) (*(T*)((char*)lbl_8054E168 + (off)))
#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct K3D_material;
extern void* lbl_8054E178;                                                       // K3D render root (K3D_S)
struct MTH_tt_TrMatrix {                                                         // 0x90 bytes
    float m[4][4];                  // rotation rows (X 0x00, Y 0x10, Z 0x20)
    float m2[4][4];
    MTH_tt_Vector3 pos;             // 0x80 translation
    unsigned long flags;
};

// table1 entry = a string (0x48 bytes)
struct STR2_tt_String_ {
    MTH_tt_Vector3 pos;      // 0x00  position (2D: 0..1 screen fractions, 3D: local to mat)
    unsigned long fl;        // 0x0c  1 letters allocated, 2 in use, 4 hidden
    unsigned short h10;      // 0x10  first letter in the letter buffer
    unsigned short h12;      // 0x12  letter count
    unsigned char b14;       // 0x14  mask bit index (tested against STR2 mask 0x40)
    unsigned char b15;       // 0x15  viewport id (compared with K3D_S +0x5d8)
    unsigned char b16;
    unsigned char layer;     // 0x17  draw layer (ascending order; depth = 1 - layer/255)
    float t;                 // 0x18  timer
    char p1c[0x10];
    float fx;                // 0x2c  "X" (int) / "x" (float, scaled by the STR2 width 0x48)
    float fy;                // 0x30  "Y" (int) / "y" (float, scaled by the STR2 height 0x4c)
    unsigned long bgc;       // 0x34  "bgc" (hex)
    unsigned short bgs;      // 0x38  "bgs" ('c' quoted char or int)
    unsigned char bgf;       // 0x3a  "bgf" (int)
    char p3b[5];
    MTH_tt_TrMatrix* mat;    // 0x40  3D strings: world matrix (0 = 2D string)
    unsigned char b44;       // 0x44  1 face the camera, 2 store the camera dot in the renderer, 4 rotate pos by mat
    char p45[3];
};

// table2 entry = a 2D segment (0x34 bytes)
struct STR2_tt_Segment_ {
    float x0; float y0; char p08[4]; float x1; float y1; char p14[4]; float w18;
    unsigned long fl;                                              // 0x1c  2 in use, 4 hidden
    unsigned char b20, b21, b22, layer;                            // 0x20 mask bit, viewport id, ?, layer
    unsigned long w24; char p28[9]; unsigned char b31; unsigned short h32;
};
extern "C" void fn_80017540(MTH_tt_Vector3* out, float x, float y, float z);      // set vector
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);  // out = a - b
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
// K3D 2D renderer (K3D_S +0x19e74)
struct K3D_2DRenderer {
    char p000[0x160];
    MTH_tt_Vector3 offset;          // 0x160 screen offset of the next geometry
    float f16c;                     // 0x16c camera-facing dot (3D strings, flag 2)
    char p170[4];
    float depth;                    // 0x174 1 - layer/255
    unsigned long flags;            // 0x178 1 2D pass, 2 3D pass, 4 3D pass flag argument
    char p17c[0x20c8 - 0x17c];
    MTH_tt_TrMatrix mat;            // 0x20c8 world matrix of the next geometry
    void AddDirectQuad(MTH_tt_Vector3* p, float f1, float f2, float f3, float f4, float f5,
                       unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                       K3D_material* mat, unsigned short s);
};
#define STR2_R (*(K3D_2DRenderer**)((char*)lbl_8054E178 + 0x19e74))

struct K3D_S {
    char p000[0x5c0];
    unsigned long width;            // 0x5c0 render width
    unsigned long height;           // 0x5c4 render height
    char p5c8[0x85c - 0x5c8];
    unsigned long aspectMode;       // 0x85c display aspect mode (0..7)
};
extern "C" unsigned long fn_802825D4(K3D_S* k3d);                               // K3D_S +0x5d8 (current viewport id)
extern "C" MTH_tt_Matrix44* fn_802A2B1C(void* view);                            // view -> its matrix (returns view)
extern "C" void fn_800BAF3C(MTH_tt_Vector3* v);                                 // v = -v
extern "C" void fn_8027C320(K3D_2DRenderer* r);                                 // flush the built geometry
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void MTH_Matrix44MakeRotUsingZ(MTH_tt_Matrix44* m, const MTH_tt_Vector3* y, const MTH_tt_Vector3* z);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* t, const MTH_tt_Matrix44* m);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
int STR2_BuildGeomForString(STR2_tt_String_* s);
void STR2_ComputeFrameAndJustification(STR2_tt_String_* s);
int STR2_BuildGeomForSegment(STR2_tt_Segment_* seg);

// The shared 1.0f constant, read as a variable by the identity-matrix asm: the original reloads it there instead of
// reusing the hoisted 1.0f literal (a literal is CSE'd and hoisted, which changes the float registers).
extern float lbl_8054F078;                                                      // 1.0f

// Draw the strings (and in the 2D pass the segments) layer by layer, ascending layer order.
// mode != 0: 2D pass (strings without matrix, screen positions * render size); mode == 0: 3D pass (strings with a
// world matrix; flag selects the strings whose mask bit is in STR2 mask 0x44, else those outside it).
// Also refreshes the STR2 render size (0x48/0x4c = K3D render width/height, 0x50 = width/640,
// 0x54 = height * display aspect / 640).
// NONMATCHING: 98.2% register allocation only (GPR numbering of the loop variables vs the hoisted stack addresses,
// zero/width/height float registers rotated); every instruction and block matches
void STR2_Render(K3D_S* k3d, unsigned long mode, unsigned long flag) {
    MTH_tt_TrMatrix T;
    MTH_tt_Matrix44 M;
    MTH_tt_Vector3 z;
    MTH_tt_Vector3 y;
    unsigned long mask;
    STR2_tt_String_* e;
    STR2_tt_String_* end;
    STR2_tt_String_* first;
    STR2_tt_String_* last;
    unsigned char layer;
    unsigned char next;
    if (!(STR2_D(unsigned long, 0x00) & 1)) return;
    mask = STR2_D(unsigned long, 0x40);
    if (mode == 0) {
        STR2_R->flags |= 2;
        if (flag) {
            STR2_R->flags |= 4;
            mask &= STR2_D(unsigned long, 0x44);
        } else {
            mask &= ~STR2_D(unsigned long, 0x44);
        }
    } else {
        STR2_R->flags |= 1;
    }
    if (STR2_D(K3D_material*, 0x1c) != 0) {
        float w = (float)k3d->width;
        STR2_D(float, 0x48) = w;
        float h = (float)k3d->height;
        STR2_D(float, 0x4c) = h;
        STR2_D(float, 0x50) = STR2_D(float, 0x48) / 640.0f;
        float aspect;
        switch (k3d->aspectMode) {
        case 6: aspect = 1.0f; break;
        case 1: aspect = 1.3333334f; break;
        case 2: aspect = 2.4f; break;
        case 3: aspect = 1.7777778f; break;
        case 4: aspect = 1.6f; break;
        case 5: aspect = 1.25f; break;
        case 7: aspect = 1.5f; break;
        case 0: aspect = 0.0f; break;
        default: aspect = 0.0f; break;
        }
        STR2_D(float, 0x54) = STR2_D(float, 0x4c) * aspect / 640.0f;

        layer = 0;
        e = STR2_D(STR2_tt_String_*, 0x10);
        end = e + STR2_D(unsigned short, 0x0c);
        do {
            last = 0;
            first = 0;
            next = 0xff;
            for (; e < end; e++) {
                if (mode ? (unsigned long)e->mat : (e->mat == 0)) continue;
                if (!(e->fl & 2)) continue;
                if (e->fl & 4) continue;
                if (!((1 << e->b14) & mask)) continue;
                if (e->layer != layer) {
                    if (e->layer > layer) {
                        if (first == 0) first = e;
                        last = e;
                        if (e->layer < next) next = e->layer;
                    }
                    continue;
                }
                if (e->b15 != fn_802825D4(k3d)) continue;
                if (mode) {
                    fn_80017540(&STR2_R->offset, e->pos.x * w, e->pos.y * h, 0.0f);
                    STR2_R->depth = 1.0f - (float)e->layer / 255.0f;
                } else {
                    if (e->b44 & 1) {
                        // billboard: rotation built from the camera Z axis and the negated camera Y axis
                        MTH_tt_Matrix44* cam = fn_802A2B1C((char*)lbl_8054E178 + 0x5dc);
                        if (e->b44 & 2) {
                            // dot(z, camera Z): z is only written just below, so this reads the previous
                            // string's camera Z (uninitialised stack for the first one) - as in the original
                            register MTH_tt_Vector3* _a = &z;
                            register float* _b = cam->m[2];
                            register float a0, a1, a2;
                            asm {
                                psq_l a1, 4(_a), 0, 0
                                psq_l a0, 4(_b), 0, 0
                                ps_mul a1, a1, a0
                                psq_l a2, 0(_a), 0, 0
                                psq_l a0, 0(_b), 0, 0
                                ps_madd a0, a2, a0, a1
                                ps_sum0 a0, a0, a1, a1
                            }
                            STR2_R->f16c = a0;
                        }
                        {
                            register MTH_tt_Vector3* _d = &z;
                            register float* _s = cam->m[2];
                            register float c;
                            asm {
                                psq_l c, 0(_s), 0, 0
                                psq_st c, 0(_d), 0, 0
                                psq_l c, 8(_s), 1, 0
                                psq_st c, 8(_d), 1, 0
                            }
                        }
                        {
                            register MTH_tt_Vector3* _d = &y;
                            register float* _s = cam->m[1];
                            register float xy;
                            asm {
                                psq_l xy, 0(_s), 0, 0
                                ps_neg xy, xy
                                psq_st xy, 0(_d), 0, 0
                            }
                            y.z = -cam->m[1][2];
                        }
                        {
                            register MTH_tt_Matrix44* _m = &M;
                            register float zero = 0.0f;
                            register float c01;
                            register float one = lbl_8054F078;
                            asm {
                                ps_merge00 c01, zero, one
                                ps_merge00 one, one, zero
                                psq_st one, 0x00(_m), 0, 0
                                psq_st zero, 0x08(_m), 0, 0
                                psq_st c01, 0x10(_m), 0, 0
                                psq_st zero, 0x18(_m), 0, 0
                                psq_st zero, 0x20(_m), 0, 0
                                psq_st one, 0x28(_m), 0, 0
                                psq_st zero, 0x30(_m), 0, 0
                                psq_st c01, 0x38(_m), 0, 0
                            }
                        }
                        MTH_Matrix44MakeRotUsingZ(&M, &y, &z);
                        memset(&T, 0, 0x90);
                        T.m2[3][3] = 1.0f;
                        T.m2[2][2] = 1.0f;
                        T.m2[1][1] = 1.0f;
                        T.m2[0][0] = 1.0f;
                        T.m[3][3] = 1.0f;
                        T.m[2][2] = 1.0f;
                        T.m[1][1] = 1.0f;
                        T.m[0][0] = 1.0f;
                        MTH_TrMatrixSetRotation(&T, &M);
                    } else if (&T != e->mat) {
                        memcpy(&T, e->mat, 0x90);
                    }
                    if (e->b44 & 4) {
                        MTH_tt_TrMatrix* m = e->mat;
                        register MTH_tt_Vector3* _in = &e->pos;
                        register MTH_tt_Vector3* _out = &T.pos;
                        register MTH_tt_TrMatrix* _a = m;
                        register float a0, a1, a2, a3, a4;
                        asm {
                            psq_l a4, 0(_in), 0, 0
                            psq_l a1, 0(_a), 0, 0
                            psq_l a3, 8(_in), 1, 0
                            ps_muls0 a0, a1, a4
                            psq_l a1, 0x10(_a), 0, 0
                            ps_madds1 a2, a1, a4, a0
                            psq_l a1, 0x20(_a), 0, 0
                            ps_madds0 a0, a1, a3, a2
                            psq_st a0, 0(_out), 0, 0
                            psq_l a2, 0x8(_a), 1, 0
                            psq_l a0, 0x18(_a), 1, 0
                            ps_merge00 a1, a2, a0
                            psq_l a0, 0x28(_a), 1, 0
                            ps_mul a2, a4, a1
                            ps_mul a1, a3, a0
                            ps_sum0 a0, a2, a0, a2
                            ps_add a0, a1, a0
                            psq_st a0, 8(_out), 1, 0
                        }
                        MTH_Vec3Add(&T.pos, &T.pos, &m->pos);
                    } else {
                        MTH_Vec3Add(&T.pos, &e->mat->pos, &e->pos);
                    }
                    // mirror X and Y (text is laid out in screen axes)
                    fn_800BAF3C((MTH_tt_Vector3*)T.m[0]);
                    fn_800BAF3C((MTH_tt_Vector3*)T.m[1]);
                    memcpy(&STR2_R->mat, &T, 0x90);
                }
                if (STR2_BuildGeomForString(e)) {
                    STR2_ComputeFrameAndJustification(e);
                    fn_8027C320(STR2_R);
                }
            }
            e = first;
            layer = next;
            end = last + 1;
        } while (first != 0);

        if (mode != 0 && STR2_D(void*, 0x18) != 0) {
            fn_80017540(&STR2_R->offset, 0.0f, 0.0f, 0.0f);
            unsigned char layer2 = 0;
            STR2_tt_Segment_* s = STR2_D(STR2_tt_Segment_*, 0x18);
            STR2_tt_Segment_* send = s + STR2_D(unsigned short, 0x14);
            STR2_tt_Segment_* sfirst;
            STR2_tt_Segment_* slast;
            unsigned char snext;
            do {
                slast = 0;
                sfirst = 0;
                snext = 0xff;
                for (; s < send; s++) {
                    if (!(s->fl & 2)) continue;
                    if (s->fl & 4) continue;
                    if (!((1 << s->b20) & mask)) continue;
                    if (s->layer != layer2) {
                        if (s->layer > layer2) {
                            if (sfirst == 0) sfirst = s;
                            slast = s;
                            if (s->layer < snext) snext = s->layer;
                        }
                        continue;
                    }
                    if (s->b21 != fn_802825D4(k3d)) continue;
                    STR2_R->depth = 1.0f - (float)s->layer / 255.0f;
                    if (STR2_BuildGeomForSegment(s)) fn_8027C320(STR2_R);
                }
                s = sfirst;
                layer2 = snext;
                send = slast + 1;
            } while (sfirst != 0);
        }
    }
    STR2_R->flags &= ~7ul;
}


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

extern "C" unsigned long fn_80026B40(unsigned long v);                 // 32-bit byte swap (one argument)
// Fill a table2 entry (idx -1 = first free entry), flags = 2 (in use).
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
    ent->p24 = (void*)fn_80026B40((unsigned long)c);
    ent->b31 = (unsigned char)d;
    ent->h32 = (unsigned short)e;
    ent->fl &= ~0xEul;
    ent->fl |= 2;
    return idx;
}

// Build the quad of a 2D line segment (width w18, perpendicular offset) textured from the STR2 texture table, and draw it.
// The direction vector takes a 0x10-byte stack slot in the original (vector + 4 bytes): modelled by STR2_Vec3Slot.
struct STR2_Vec3Slot { MTH_tt_Vector3 v; float pad; };
int STR2_BuildGeomForSegment(STR2_tt_Segment_* seg) {
    MTH_tt_Vector3 q[4];                                // quad corners: p0+d, p0-d, p1-d, p1+d
    float t;
    STR2_Vec3Slot dir;
    register MTH_tt_Vector3* pd;
    if (STR2_D(unsigned long, 0x1c) == 0) return 0;
    if (seg->b31 >= STR2_D(unsigned long, 0x28)) return 0;
    void** entry = STR2_D(void***, 0x20)[seg->b31];
    if (entry == 0) return 0;
    char* rec = (char*)*entry + seg->h32 * 0x20;      // texture record: u0 @0, v0 @4, u1 @8, v1 @0xc
    // screen positions: x * width, (1 - y) * height
    fn_80017540(&q[0], seg->x0 * STR2_D(float, 0x48), (1.0f - seg->y0) * STR2_D(float, 0x4c), 0.0f);
    fn_80017540(&q[3], seg->x1 * STR2_D(float, 0x48), (1.0f - seg->y1) * STR2_D(float, 0x4c), 0.0f);
    fn_80010CE0(&dir.v, &q[3], &q[0]);
    float len = PSVECMag(&dir.v);
    if (len == 0.0f) return 0;
    float inv = (len == 0.0f) ? 0.0f : __fres(len);    // estimate of 1/len
    // dir *= half width / len
    register float k = 0.5f * (seg->w18 * inv);
    pd = &dir.v;
    register float zo;
    register float xy;
    register float z;
    asm {
        psq_l xy, 0(pd), 0, 0
        psq_l z, 8(pd), 1, 0
        ps_muls0 xy, xy, k
        ps_muls0 zo, z, k
        psq_st xy, 0(pd), 0, 0
        psq_st zo, 8(pd), 1, 0
    }
    // perpendicular in the screen plane: (-y, x, 0)
    t = dir.v.y;
    dir.v.y = dir.v.x;
    dir.v.x = -t;
    dir.v.z = 0.0f;
    fn_80010CE0(&q[1], &q[0], pd);
    MTH_Vec3AddEqual(&q[0], pd);
    fn_80010CE0(&q[2], &q[3], pd);
    MTH_Vec3AddEqual(&q[3], pd);
    unsigned long c = seg->w24;
    (*(K3D_2DRenderer**)((char*)lbl_8054E178 + 0x19e74))->AddDirectQuad(&q[0], 1.0f, *(float*)(rec + 0x0), *(float*)(rec + 0x8),
                     *(float*)(rec + 0x4), *(float*)(rec + 0xc), c, c, c, c,
                     STR2_D(K3D_material*, 0x1c), (unsigned short)seg->b31);
    return 1;
}

extern "C" void* fn_8001CBD8(void* pool, unsigned long size);                // pool alloc
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void fn_800403C4(void* heap, void* p);                              // free
extern char lbl_804A807C[0x480];                                               // heap manager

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

// d->f48/f4c = 640.0f x 480.0f (screen size). Float literals, not extern labels: an extern float load cannot be hoisted.
void STR2_Init(STR2_tdst_Data_* d) {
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
        d->f48 = 640.0f;
        d->f4c = 480.0f;
        lbl_8054E168 = d;
    }
}

void STR2_Reinit(STR2_tdst_Data_* d) {
    if (d && (d->w00 & 1)) {
        memset_generic(d->p10, 0, d->h0c * 0x48);
        if (d->p18 != 0) memset_generic(d->p18, 0, d->h14 * 0x34);
        d->h06 = 0;
        d->w1c = 0;
        fn_800403C4(lbl_804A807C, d->p20);
        d->p20 = 0;
        fn_800403C4(lbl_804A807C, d->p24);
        d->p24 = 0;
        d->l40 = -1;
        d->l44 = 0;
        d->f48 = 640.0f;
        d->f4c = 480.0f;
    }
}

// Font lookup of a K3D_material: entry idx (clamped to the last one) -> font holder -> font descriptor.
// The temporary below is the 0x14-byte handle the holder fills in (value pointer at +0, flag word at +0xc); the
// holder object is a K3D font object whose virtual Fill (vtable slot 0x44) fills it. fn_80025120 takes only the handle.
struct STR2_FontTmp { void** v0; long size; long count; long flag; long flag2; };
struct STR2_FontObj {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void Fill(STR2_FontTmp* t);
};
extern "C" void fn_80025028(STR2_FontTmp* t);                                       // init temp
extern "C" void fn_80025094(STR2_FontTmp* t, long a, long b, long c);               // init temp (args)
extern "C" void fn_80025120(STR2_FontTmp* t);                                      // release value
extern "C" void fn_80025044(STR2_FontTmp* t, short del);                            // dispose temp

// The entry-count check after the clamp re-reads the count (the original does not reuse the first load): volatile read.
void* STR2_pt_GetFontDesc(K3D_material* mat, unsigned long idx) {
    STR2_FontTmp sp8;
    if (idx >= FLD(unsigned short, mat, 0x2)) idx = FLD(unsigned short, mat, 0x2) - 1;
    void* entry;
    if ((unsigned short)idx >= *(volatile unsigned short*)((char*)mat + 0x2)) {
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
    ((STR2_FontObj*)obj)->Fill(&sp8);
    if (sp8.flag == 0) {
        fn_80025120(&sp8);
        fn_80025044(&sp8, -1);
        return 0;
    }
    void* desc = *sp8.v0;
    fn_80025120(&sp8);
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
// The step goes through a temporary (t = c + 0x400; check t; c = t): the plain `c += 0x400` makes the compiler turn the
// while loop into a counted (bdnz) loop, which the original is not.
long STR2_BeforeAddLetters(int n) {
    unsigned long need = STR2_D(unsigned short, 0x06) + n;
    unsigned long c = STR2_D(unsigned short, 0x04);
    if (need >= 0x10000) {
        fn_8006D598(lbl_8042CAB8);
        return 0;
    }
    if (need <= c) return 1;
    while (c < need) {
        unsigned long t = c + 0x400;
        if (t >= 0x10000) {
            fn_8006D598(lbl_8042CAB8);
            return 0;
        }
        c = t;
    }
    STR2_D(unsigned short, 0x04) = (unsigned short)c;
    STR2_D(void*, 0x08) = fn_800404E8(lbl_804A807C, STR2_D(void*, 0x08), STR2_D(unsigned short, 0x04) * 2);
    return 1;
}

extern "C" void fn_802AB9F8(void* d, void* s, unsigned long n);                // move bytes (memmove)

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
    unsigned long n16 = (unsigned short)arg1;
    STR2_D(unsigned short, 0x06) = (unsigned short)(STR2_D(unsigned short, 0x06) + n16);
    e = STR2_D(STR2_E1*, 0x10);
    end = (STR2_E1*)((char*)e + STR2_D(unsigned short, 0x0c) * 0x48);
    for (; e < end; e++) {
        if (e->fl & 1) {
            unsigned short* h = (unsigned short*)((char*)e + 0x10);
            if ((long)*h >= arg0) *h = (unsigned short)(*h + n16);
        }
    }
}

// Give table1 entry arg0 a string of arg1 letters (grows the entry in place when it already exists).
int STR2_AllocStringLetter(int arg0, int arg1) {
    unsigned short off;
    if (arg0 < 0 || arg0 >= (long)STR2_D(unsigned short, 0x0c)) return -1;
    if (arg1 <= 0) return -1;
    STR2_E1* e = (STR2_E1*)(STR2_D(char*, 0x10) + arg0 * 0x48);
    if (e->fl & 1) {
        if ((long)e->h12 >= arg1) return e->h12;
        int extra = arg1 - e->h12;
        if (STR2_BeforeAddLetters(extra) == 0) return -1;
        off = e->h10;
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

// Vector copy through a compiler-chosen float register (the hand-coded MTH_M_VecCopy reserves f0 for the whole function).
#define STR2_M_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }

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
    t = t ? t : lbl_8054F1F4;
    FLD(float, e, 0x18) = t;
    FLD(unsigned long, e, 0x40) = 0;
    STR2_M_VecCopyR((MTH_tt_Vector3*)e, pos);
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
int STR2_i32_ReadUnknow(unsigned short* p, unsigned short* end) {
    int c;
    int n = 0;
    while ((c = *p) != 0x2f && c != 0 && p < end) {
        p++;
        n++;
    }
    return n;
}

int STR2_i32_Readi32(unsigned short* p, unsigned short* end, long* out) {
    int c;
    int n = 0;
    int done = 0;
    *out = 0;
    while ((c = *p) != 0x2f && c != 0 && p < end) {
        if (!done) {
            unsigned long d = c - 0x30;
            if (d <= 9) *out = d + *out * 10;
            else done = 1;
        }
        p++;
        n++;
    }
    return n;
}

// Read one decimal float (digits, then a '.' and fraction digits) up to '/', NUL or end.
int STR_i32_Readf32(unsigned short* p, unsigned short* end, float* out) {
    int d;
    int c;
    int n;
    int done;
    float scale = 0.0f;                 // 0 = integer part, else weight of the next fraction digit
    n = 0;
    done = 0;
    *out = scale;
    while ((c = *p) != 0x2f && c != 0 && p < end) {
        if (!done) {
            d = c - 0x30;
            if ((unsigned long)d <= 9) {
                if (scale == 0.0f) {
                    *out = 10.0f * *out + (float)d;
                } else {
                    float t = (float)d * scale + *out;
                    scale /= 10.0f;
                    *out = t;
                }
            } else {
                if (c == 0x2e) scale = 0.1f;
                if (c != 0x2e) done = 1;
            }
        }
        p++;
        n++;
    }
    return n;
}

// Two decimal floats: any separator other than a digit or '.' ends the first one and starts the second
// (a second such separator stops parsing); '/', NUL or end terminate.
int STR_i32_Readf32f32(unsigned short* p, unsigned short* end, float* a, float* b) {
    int d;
    int c;
    int n;
    int done;
    float* out;
    float scale = 0.0f;                 // 0 = integer part, else weight of the next fraction digit
    out = a;
    n = 0;
    done = 0;
    *a = scale;
    *b = scale;
    while ((c = *p) != 0x2f && c != 0 && p < end) {
        if (!done) {
            d = c - 0x30;
            if ((unsigned long)d <= 9) {
                if (scale == 0.0f) {
                    *out = 10.0f * *out + (float)d;
                } else {
                    float t = (float)d * scale + *out;
                    scale /= 10.0f;
                    *out = t;
                }
            } else if (c == 0x2e) {
                scale = 0.1f;
            } else if (out == a) {
                scale = 0.0f;
                out = b;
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
int STR_i32_Readu32hex(unsigned short* p, unsigned short* end, unsigned long* out) {
    int c;
    unsigned long d;
    int n;
    int done;
    *out = 0;
    n = 0;
    done = 0;
    while ((c = *p) != 0x2f && c != 0 && p < end) {
        if (!done) {
            d = c - 0x30;
            if (d <= 9) {
                *out = d + *out * 0x10;
            } else if ((unsigned long)(c - 0x61) <= 5) {
                *out = (c + *out * 0x10) - 0x57;
            } else if ((unsigned long)(c - 0x41) <= 5) {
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
int STR_i32_ReadFrameParam(unsigned short* p, unsigned short* end, STR2_tt_String_* s) {
    unsigned short name[0x80];
    unsigned short value[0x80];
    int c;
    signed char nameLen;
    signed char valLen;
    int inValue;
    unsigned short* start;
    start = p;
    inValue = 0;
    valLen = 0;
    nameLen = 0;
    while ((c = *p) != 0x2f && c != 0 && p < end) {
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
