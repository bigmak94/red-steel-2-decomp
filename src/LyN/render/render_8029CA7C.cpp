// K3D_PARticule_Elem particle emitter, continued: VB lock / unlock, the vertex fill routines and the
// geometric octree at 0x8029CA7C-0x802A282C. Packet D0160.
// Layout notes (same as render_8029B798.cpp): +0x00 VB ptr (buf0), +0x04 VB object (vb4), +0x08 heap buffer,
// +0x24 state byte (1 static, 2 dynamic, 3 dynamic+lock), +0x28 flags, +0x2C params, +0x54 vertex count.
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

#define U32(p, off) (*(unsigned long*)((char*)(p) + (off)))
#define U16(p, off) (*(unsigned short*)((char*)(p) + (off)))
#define U8(p, off)  (*(unsigned char*)((char*)(p) + (off)))
#define F32(p, off) (*(float*)((char*)(p) + (off)))
#define V3(p, off) ((MTH_tt_Vector3*)((char*)(p) + (off)))
// psq vec3 copy with a compiler-allocated temp (a hard-coded f0 shifts every float register of the function)
#define VCOPY(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t; asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
#define PTR(p, off) (*(char**)((char*)(p) + (off)))

extern char lbl_804A807C[0x480];             // K3D heap manager
extern char* lbl_8054E178;                   // K3D root (char view, offsets from the asm)
extern float lbl_8054F060;                   // 0.0f
#define ROOT_PTR(off) (*(char**)(lbl_8054E178 + (off)))
#define ROOT_U32(off) (*(unsigned long*)(lbl_8054E178 + (off)))

// K3D vertex buffer as used here: +0x00/+0x04/+0x08 lock offsets, +0x14 size, +0x28 mapped ptr, +0x2C/+0x30 flush
struct K3D_VertexBuffer_S {
    unsigned long a0;
    unsigned long a4;
    unsigned long a8;
    char p0C[8];
    unsigned long n14;
    char p18[0x10];
    unsigned char* p28;
    unsigned long n2C;
    unsigned long n30;
};

struct PAR_p_VBdataNOL { unsigned char* p0; unsigned char* p4; unsigned char* p8; };
struct PAR_p_VBdataBLD { unsigned char* p0; unsigned char* p4; unsigned char* p8; unsigned char* pC; unsigned char* p10; };   // pos, uv, uv2, colour, blend
struct PAR_p_VBdata { unsigned char* p0; unsigned char* p4; unsigned char* p8; unsigned char* pC; };   // pos, uv, colour, normal

struct K3D_PARticule_Elem;
struct K3D_VisualInstance;
class K3D {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); 
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); 
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); 
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39(); 
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49(); 
    virtual void vf50();
    virtual void vf51(unsigned long a, void* b, void** c, unsigned long d);   // vtable +0xD4
    void DrawCurrentMaskOr(unsigned long mask);
};
extern "C" void fn_8029D4B4(K3D_PARticule_Elem* self, unsigned long a);
extern "C" void fn_8029F470(K3D_PARticule_Elem* self);

extern "C" void DCStoreRangeNoSync(void* p, unsigned long n);
extern "C" void DCFlushRangeNoSync(void* p, unsigned long n);
extern "C" int bAreFrameAndLODValid__28K3D_VertexBufferManager_BaseFP16K3D_VertexBufferUl(void* vbm, void* vb, unsigned long a);
extern "C" int LockStorage__27K3D_VertexBufferManager_WIIFUlUlP16K3D_VertexBufferPPvb(void* vbm, unsigned long off, unsigned long a, void* vb, void* d, unsigned char lock);
extern "C" void fn_80245AD0(void* vbm, void* vb, void* d, unsigned long mode);
extern "C" void fn_8029C2A4(K3D_PARticule_Elem* self);

struct K3D_tt_Particule;
struct K3D_geometric_tt_UV_ {
    float u;
    float v;
    K3D_geometric_tt_UV_& operator=(const K3D_geometric_tt_UV_& o);   // out-of-line weak copy, emitted elsewhere
};
class K3D_PARticule_Elem {
public:
    int LockVertexBufferNOL(K3D_VertexBuffer_S* vb, PAR_p_VBdataNOL* d);
    int LockVertexBuffer(K3D_VertexBuffer_S* vb, PAR_p_VBdata* d);
    int LockVertexBufferBLD(K3D_VertexBuffer_S* vb, PAR_p_VBdataBLD* d);
    void SetParams();
    void FillParticuleVertexBufferBLD(unsigned long a);
    void FillParticuleVertexBufferLight(unsigned long a);
    void RecomputeTrailPosCramp(K3D_tt_Particule* pp);
    unsigned long u32MulColor(unsigned long a, unsigned long b);
    void ComputeUV2(K3D_tt_Particule* pp, K3D_geometric_tt_UV_* uv0, K3D_geometric_tt_UV_* uv1);
    int SetPARticuleGeometry(K3D_VisualInstance* vi);
    K3D_VertexBuffer_S* buf0;            // +0x00
    void* vb4;                           // +0x04
    void* buf8;                          // +0x08
    unsigned long w0C;                   // +0x0C
    void* tex10;                         // +0x10
    long w14;                            // +0x14
    unsigned long w18;                   // +0x18
    float f1C;                           // +0x1C
    void* mat20;                         // +0x20
    unsigned char state24;               // +0x24
    unsigned char p25;
    unsigned short u26;                  // +0x26
    unsigned long flags28;               // +0x28
    char* params2C;                      // +0x2C
    unsigned long w30;                   // +0x30
    unsigned long w34;                   // +0x34
    void* buf38;                         // +0x38
    float f3C;                           // +0x3C
    float f40;                           // +0x40
    unsigned long w44;                   // +0x44
    float f48;                           // +0x48
    unsigned long w4C;                   // +0x4C
    float f50;                           // +0x50
    unsigned long w54;                   // +0x54
    unsigned long w58;                   // +0x58
    unsigned long w5C;                   // +0x5C
    unsigned long w60;                   // +0x60
    unsigned long w64;                   // +0x64
    char* m68;                           // +0x68 emitter matrix (rows at +0x40/+0x50/+0x60, translation +0x80)
    float f6C;                           // +0x6C size scale
    unsigned long w70;                   // +0x70
    unsigned long w74;                   // +0x74
    MTH_tt_Matrix44 mtx78;               // +0x78 orientation matrix applied to the quad axes
    char pB8[0x108 - 0xB8];
    MTH_tt_Matrix44 mtx108;              // +0x108 local-to-world rotation for particle vectors
    char p148[0x198 - 0x148];
    MTH_tt_Vector3 v198;                 // +0x198 fixed right axis
    MTH_tt_Vector3 v1A4;                 // +0x1A4 fixed up axis
    MTH_tt_Vector3 v1B0;                 // +0x1B0 fixed direction (modes 10, 17)
    char p1BC[0x1D4 - 0x1BC];
    MTH_tt_Vector3 v1D4;                 // +0x1D4 fixed direction
};

// Math / heap helpers (MTH vec3 library, K3D heap)
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);           // normalise
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);  // scale
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);           // set
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* o, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void* fn_80040290(void* heap, unsigned long size);      // K3D heap temp alloc
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);     // K3D heap alloc
extern "C" void fn_80040488(void* heap, void* p);                  // K3D heap temp free

int K3D_PARticule_Elem::LockVertexBufferNOL(K3D_VertexBuffer_S* vb, PAR_p_VBdataNOL* d) {
    unsigned long off = 0;
    if (state24 != 3) {
        if (buf0 == 0) return 0;
        if (bAreFrameAndLODValid__28K3D_VertexBufferManager_BaseFP16K3D_VertexBufferUl(ROOT_PTR(0x8E0), buf0, 0)) return 1;
    }
    if (state24 == 2 || state24 == 3) off = w54 * 0x18;
    if (state24 == 2) {
        vb = buf0;
        LockStorage__27K3D_VertexBufferManager_WIIFUlUlP16K3D_VertexBufferPPvb(ROOT_PTR(0x8E0), off, 0, vb, d, 0);
    } else if (state24 == 1) {
        vb = buf0;
        fn_80245AD0(ROOT_PTR(0x8E0), vb, d, 1);
    } else if (state24 == 3) {
        LockStorage__27K3D_VertexBufferManager_WIIFUlUlP16K3D_VertexBufferPPvb(ROOT_PTR(0x8E0), off, 0, vb, d, 1);
    } else {
        return 0;
    }
    vb->a8 = w54 * 12;
    vb->a0 = vb->a8 + (w54 * 4);
    d->p8 = d->p0 + vb->a8;
    d->p4 = d->p0 + vb->a0;
    return 2;
}

// UnLockVertexBuffer (R4 name, symbol kept): store / flush the VB range according to state24.
extern "C" void fn_8029CBD8(K3D_PARticule_Elem* self, K3D_VertexBuffer_S* vb) {
    switch (self->state24) {
    case 2: {
        K3D_VertexBuffer_S* b = self->buf0;
        char* vbm = ROOT_PTR(0x8E0);
        DCStoreRangeNoSync(b->p28, b->n14);
        U32(vbm, 0x1C) = 1;
        break;
    }
    case 1: {
        K3D_VertexBuffer_S* b = self->buf0;
        char* vbm = ROOT_PTR(0x8E0);
        U32(vbm, 0x1C) = 1;
        DCFlushRangeNoSync(b->p28 + b->n2C, b->n30);
        b->n30 = 0;
        break;
    }
    case 3: {
        char* vbm = ROOT_PTR(0x8E0);
        DCStoreRangeNoSync(vb->p28, vb->n14);
        U32(vbm, 0x1C) = 1;
        self->buf0 = vb;
        break;
    }
    }
}


// ComputeOrientationQuad (R4 name, symbol kept): right / up / dir axes of particle p's quad by the orientation
// mode params+0x58 (0 fixed axes, 1-3 emitter matrix rows, 4-6 axis-locked, 7-17 cross-product built,
// 18-25 camera-facing billboards around the particle direction, up = camera up root+0x218/228/238).
// right is scaled by p+0x8C, up by p+0x90 (both times the emitter scale +0x6C).
extern "C" void fn_8029CC9C(K3D_PARticule_Elem* self, K3D_tt_Particule* p, MTH_tt_Vector3* right, MTH_tt_Vector3* up, MTH_tt_Vector3* dir) {
    switch (*(unsigned long*)(self->params2C + 0x58)) {
    case 1:
        fn_80015FD4(right, V3(self->m68, 0x50), F32(p, 0x8C) * self->f6C);
        fn_80015FD4(up, V3(self->m68, 0x60), F32(p, 0x90) * self->f6C);
        VCOPY(dir, V3(self->m68, 0x40));
        return;
    case 18:
        VCOPY(dir, V3(p, 0x20));
        fn_80017540(up, F32(lbl_8054E178, 0x218), F32(lbl_8054E178, 0x228), F32(lbl_8054E178, 0x238));
        goto billboard;
    case 19:
        fn_80015FD4(dir, V3(p, 0x5C), 1.0f / F32(p, 0x68));
        fn_80017540(up, F32(lbl_8054E178, 0x218), F32(lbl_8054E178, 0x228), F32(lbl_8054E178, 0x238));
        goto billboard;
    case 20:
        VCOPY(dir, V3(p, 0x20));
        VCOPY(up, V3(self->m68, 0x40));
        goto billboard;
    case 21:
        fn_80015FD4(dir, V3(p, 0x5C), 1.0f / F32(p, 0x68));
        VCOPY(up, V3(self->m68, 0x40));
        goto billboard;
    case 22:
        VCOPY(dir, V3(p, 0x20));
        VCOPY(up, V3(self->m68, 0x50));
        goto billboard;
    case 23:
        fn_80015FD4(dir, V3(p, 0x5C), 1.0f / F32(p, 0x68));
        VCOPY(up, V3(self->m68, 0x50));
        goto billboard;
    case 24:
        VCOPY(dir, V3(p, 0x20));
        VCOPY(up, V3(self->m68, 0x60));
        goto billboard;
    case 25:
        fn_80015FD4(dir, V3(p, 0x5C), 1.0f / F32(p, 0x68));
        VCOPY(up, V3(self->m68, 0x60));
        goto billboard;
    case 11:
        VCOPY(dir, V3(self->m68, 0x40));
        VCOPY(up, V3(p, 0x20));
        MTH_Matrix44Vec3Transform(up, &self->mtx108, up);
        MTH_Vec3CrossProduct(right, up, dir);
        fn_80015FD4(up, up, F32(p, 0x90) * self->f6C);
        fn_80015FD4(right, right, F32(p, 0x8C) * self->f6C);
        return;
    case 2: {
        fn_80015FD4(right, V3(self->m68, 0x40), F32(p, 0x8C) * self->f6C);
        fn_80015FD4(up, V3(self->m68, 0x60), F32(p, 0x90) * self->f6C);
        VCOPY(dir, V3(self->m68, 0x50));
        register MTH_tt_Vector3* _v = right;
        register float b, a;
        asm {
            psq_l a, 0(_v), 0, 0
            lfs b, 8(_v)
            ps_neg a, a
            fneg b, b
            psq_st a, 0(_v), 0, 0
            stfs b, 8(_v)
        }
        return;
    }
    case 12:
        VCOPY(dir, V3(self->m68, 0x50));
        VCOPY(up, V3(p, 0x20));
        MTH_Matrix44Vec3Transform(up, &self->mtx108, up);
        MTH_Vec3CrossProduct(right, up, dir);
        fn_80015FD4(right, right, F32(p, 0x8C) * self->f6C);
        fn_80015FD4(up, up, F32(p, 0x90) * self->f6C);
        return;
    case 3:
        fn_80015FD4(right, V3(self->m68, 0x40), F32(p, 0x8C) * self->f6C);
        fn_80015FD4(up, V3(self->m68, 0x50), F32(p, 0x90) * self->f6C);
        VCOPY(dir, V3(self->m68, 0x60));
        return;
    case 13:
        VCOPY(dir, V3(self->m68, 0x60));
        VCOPY(up, V3(p, 0x20));
        MTH_Matrix44Vec3Transform(up, &self->mtx108, up);
        MTH_Vec3CrossProduct(right, up, dir);
        fn_80015FD4(right, right, F32(p, 0x8C) * self->f6C);
        fn_80015FD4(up, up, F32(p, 0x90) * self->f6C);
        return;
    case 7:
        *dir = *&self->v1D4;
        VCOPY(up, V3(self->m68, 0x40));
        MTH_Vec3CrossProduct(right, up, dir);
        fn_80033584(right, right);
        break;
    case 8:
        *dir = *&self->v1D4;
        VCOPY(up, V3(self->m68, 0x60));
        MTH_Vec3CrossProduct(right, up, dir);
        fn_80033584(right, right);
        break;
    case 9:
        *dir = *&self->v1D4;
        VCOPY(up, V3(self->m68, 0x50));
        MTH_Vec3CrossProduct(right, up, dir);
        fn_80033584(right, right);
        break;
    case 10:
        *dir = *&self->v1B0;
        VCOPY(up, V3(p, 0x20));
        MTH_Matrix44Vec3Transform(up, &self->mtx108, up);
        MTH_Vec3CrossProduct(right, up, dir);
        fn_80033584(right, right);
        break;
    case 17:
        *dir = *&self->v1B0;
        fn_80015FD4(up, V3(p, 0x5C), 1.0f / F32(p, 0x68));
        MTH_Matrix44Vec3Transform(up, &self->mtx108, up);
        MTH_Vec3CrossProduct(right, up, dir);
        fn_80033584(right, right);
        break;
    case 14:
        VCOPY(dir, V3(p, 0x20));
        VCOPY(up, V3(p, 0x44));
        MTH_Vec3CrossProduct(right, up, dir);
        fn_80033584(right, right);
        MTH_Vec3CrossProduct(up, right, dir);
        break;
    case 15:
        fn_80017540(right, 1.0f, 0.0f, 0.0f);
        fn_80017540(up, 0.0f, 1.0f, 0.0f);
        fn_80017540(dir, 0.0f, 0.0f, 1.0f);
        break;
    case 16:
        *up = *V3(p, 0x38);
        *dir = *V3(p, 0x2C);
        MTH_Vec3CrossProduct(right, up, dir);
        break;
    default:
        *right = *&self->v198;
        *up = *&self->v1A4;
        *dir = *&self->v1D4;
        break;
    case 4:
        *right = *&self->v198;
        right->z = 0.0f;
        fn_80033584(right, right);
        fn_80017540(up, 0.0f, 0.0f, 1.0f);
        MTH_Vec3CrossProduct(dir, right, up);
        break;
    case 5:
        *up = *&self->v1A4;
        up->x = 0.0f;
        fn_80033584(up, up);
        fn_80017540(right, 1.0f, 0.0f, 0.0f);
        MTH_Vec3CrossProduct(dir, right, up);
        break;
    case 6:
        *up = *&self->v1A4;
        up->y = 0.0f;
        fn_80033584(up, up);
        fn_80017540(right, 0.0f, -1.0f, 0.0f);
        MTH_Vec3CrossProduct(dir, right, up);
        break;
    }
    MTH_Matrix44Vec3Transform(right, &self->mtx78, right);
    MTH_Matrix44Vec3Transform(up, &self->mtx78, up);
    MTH_Matrix44Vec3Transform(dir, &self->mtx78, dir);
    fn_80015FD4(right, right, F32(p, 0x8C) * self->f6C);
    fn_80015FD4(up, up, F32(p, 0x90) * self->f6C);
    return;
billboard:
    MTH_Vec3CrossProduct(right, dir, up);
    fn_80033584(right, right);
    MTH_Vec3CrossProduct(up, dir, right);
    fn_80015FD4(right, right, F32(p, 0x8C) * self->f6C);
    fn_80015FD4(up, up, F32(p, 0x90) * self->f6C);
}

inline void PAR_VecCopy(register MTH_tt_Vector3* d, register const MTH_tt_Vector3* s) {
    register float t;
    asm { psq_l t, 0(s), 0, 0; psq_st t, 0(d), 0, 0; psq_l t, 8(s), 1, 0; psq_st t, 8(d), 1, 0 }
}
extern signed char lbl_8054E220;                 // guard of the function-local static VB of the fill routines
extern K3D_VertexBuffer_S lbl_804C1F00;          // static K3D_VertexBuffer_S (locked as type 3)
extern "C" void* fn_8024420C(void* vb);          // K3D_VertexBuffer_S constructor
extern "C" float fn_80016250(float x);           // fabsf
extern "C" float fn_800ECD38(float x, float period);   // wrap x into [0, period)
extern "C" void fn_8003B650(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float angle, const MTH_tt_Vector3* axis);
extern "C" void fn_8003A7FC(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);   // out = -in
long MTH_b_Vec3Null(const MTH_tt_Vector3* v);
struct PAR_Particule { unsigned short group; unsigned short flags; unsigned short w4; unsigned short next; MTH_tt_Vector3 pos; };
struct PAR_Group { unsigned short w0; unsigned short count; unsigned long w4; };          // self+0x38, 8 bytes
struct K3D_DrawRange { unsigned long w0; unsigned short start; unsigned short count; char pad[8]; };   // root+0xF4->+0x8

// NONMATCHING: 99.9% volatile registers of the vertex index swapped (logic verified)
// FillParticuleVertexBuffer (R4 name, symbol kept): one camera-facing quad per live particle into the static VB.
extern "C" void fn_8029D4B4(K3D_PARticule_Elem* self, unsigned long a) {
    MTH_tt_Vector3 c3;
    MTH_tt_Vector3 c2;
    MTH_tt_Vector3 c1;
    MTH_tt_Vector3 c0;
    MTH_tt_Vector3 e3;
    MTH_tt_Vector3 e2;
    MTH_tt_Vector3 e1;
    MTH_tt_Vector3 e0;
    MTH_tt_Vector3 pos;
    MTH_tt_Vector3 roll;
    MTH_tt_Vector3 right;
    MTH_tt_Vector3 up;
    MTH_tt_Vector3 dir;
    PAR_p_VBdataNOL vd;
    MTH_tt_Vector3 camLocal;
    MTH_tt_Vector3 toCam;
    MTH_tt_Vector3 nright;
    MTH_tt_Vector3 nup;
    if (!lbl_8054E220) {
        fn_8024420C(&lbl_804C1F00);
        lbl_8054E220 = 1;
    }
    if (self->w30 == 0 || self->w54 == 0) return;
    switch (self->LockVertexBufferNOL(&lbl_804C1F00, &vd)) {
    case 0:
        return;
    case 1: {
        unsigned long start = 0;
        for (unsigned long i = 0; i < U32(self->params2C, 0x248); i++) {
            K3D_DrawRange* r = (K3D_DrawRange*)PTR(ROOT_PTR(0xF4), 0x8) + i;
            r->count = ((PAR_Group*)self->buf38)[i].count * 6;
            r->start = start;
            start += ((PAR_Group*)self->buf38)[i].count * 6;
        }
        **(unsigned long**)PTR(ROOT_PTR(0xF4), 0xC) = self->w60 * 4;
        return;
    }
    default: {
        unsigned short* cnt;
        unsigned long b;
        unsigned long* base;
        char* p;
        cnt = (unsigned short*)fn_80040290(lbl_804A807C, U32(self->params2C, 0x248) * 2);
        base = (unsigned long*)fn_80040290(lbl_804A807C, U32(self->params2C, 0x248) * 4);
        unsigned long i;
        unsigned long start = 0;
        unsigned long vtx = 0;
        for (i = 0; i < U32(self->params2C, 0x248); i++) {
            ((unsigned short*)self->buf8)[i * 2 + 1] = *(unsigned short*)(PTR(self->params2C, 0x24C) + i * 0xE4);
            K3D_DrawRange* r = (K3D_DrawRange*)PTR(ROOT_PTR(0xF4), 0x8) + i;
            r->count = ((PAR_Group*)self->buf38)[i].count * 6;
            r->start = start;
            cnt[i] = 0;
            base[i] = vtx;
            unsigned short c = ((PAR_Group*)self->buf38)[i].count;
            vtx += c * 4;
            start += c * 6;
        }
        **(unsigned long**)PTR(ROOT_PTR(0xF4), 0xC) = self->w60 * 4;
        unsigned short idx = self->u26;
        while (idx != 0xFFFF) {
            p = PTR(self, 0x30) + idx * 0x154;
            b = base[U16(p, 0)];
            PAR_VecCopy(&pos, &((PAR_Particule*)p)->pos);
            if (F32(self->params2C, 0x1C8) != 0.0f) {
                MTH_Matrix44Vec3Transform(&camLocal, &self->mtx78, V3(lbl_8054E178, 0x698));
                MTH_Vec3Add(&camLocal, &camLocal, V3(self, 0xF8));
                fn_80010CE0(&toCam, &camLocal, V3(p, 0x8));
                fn_80033584(&toCam, &toCam);
                fn_80015FD4(&toCam, &toCam, F32(self->params2C, 0x1C8));
                MTH_Vec3Add(&pos, &pos, &toCam);
            }
            fn_8029CC9C(self, (K3D_tt_Particule*)p, &right, &up, &dir);
            if (fn_80016250(F32(p, 0xE8)) > 0.001f) {
                float s;
                float ang = fn_800ECD38(F32(p, 0xE8), 6.2831855f);
                if (a != 0 && F32(self->params2C, 0x1B8) > 0.01f) {
                    fn_8003B650(&roll, &up, -ang, &dir);
                    s = F32(self->params2C, 0x1B8);
                    fn_80033584(&roll, &roll);
                    fn_80015FD4(&roll, &roll, s);
                    MTH_Vec3Add(&pos, &pos, &roll);
                }
                fn_8003B650(&right, &right, ang, &dir);
                fn_8003B650(&up, &up, ang, &dir);
            }
            if (!MTH_b_Vec3Null(V3(self->params2C, 0x1BC))) {
                float sx = F32(p, 0x8C) * self->f6C;
                float sy = F32(p, 0x90) * self->f6C;
                float kx = F32(self->params2C, 0x1BC) * sx;
                float ky = F32(self->params2C, 0x1C0) * sy;
                fn_80033584(&right, &right);
                fn_80033584(&up, &up);
                fn_8003A7FC(&nright, &right);
                fn_8003A7FC(&nup, &up);
                fn_80015FD4(&right, &right, sx - kx);
                fn_80015FD4(&up, &up, sy - ky);
                fn_80015FD4(&nright, &nright, sx + kx);
                fn_80015FD4(&nup, &nup, sy + ky);
                MTH_Vec3Add(&e0, &nright, &nup);
                MTH_Vec3Add(&e1, &nright, &up);
                MTH_Vec3Add(&e2, &right, &up);
                MTH_Vec3Add(&e3, &right, &nup);
                fn_80015FD4(&dir, &dir, F32(self->params2C, 0x1C4));
                MTH_Vec3Add(&pos, &pos, &dir);
                MTH_Vec3Add(&c0, &pos, &e0);
                MTH_Vec3Add(&c1, &pos, &e1);
                MTH_Vec3Add(&c2, &pos, &e2);
                MTH_Vec3Add(&c3, &pos, &e3);
            } else {
                c0.x = pos.x - (right.x + up.x);
                c0.y = pos.y - (right.y + up.y);
                c0.z = pos.z - (right.z + up.z);
                c1.x = pos.x - (right.x - up.x);
                c1.y = pos.y - (right.y - up.y);
                c1.z = pos.z - (right.z - up.z);
                c2.x = pos.x + (right.x + up.x);
                c2.y = pos.y + (right.y + up.y);
                c2.z = pos.z + (right.z + up.z);
                c3.x = pos.x + (right.x - up.x);
                c3.y = pos.y + (right.y - up.y);
                c3.z = pos.z + (right.z - up.z);
            }
            unsigned short c = cnt[U16(p, 0)];
            unsigned long v = b + c;
            MTH_tt_Vector3* vp = (MTH_tt_Vector3*)(vd.p0 + v * 12);
            float* uv = (float*)(vd.p4 + v * 8);
            unsigned long* col = (unsigned long*)(vd.p8 + v * 4);
            cnt[U16(p, 0)] = c + 4;
            PAR_VecCopy(&vp[0], &c1);
            uv[0] = F32(p, 0x98);
            uv[1] = F32(p, 0xA4);
            col[0] = U32(p, 0x88);
            PAR_VecCopy(&vp[1], &c0);
            uv[2] = F32(p, 0x98);
            uv[3] = F32(p, 0x9C);
            col[1] = U32(p, 0x88);
            PAR_VecCopy(&vp[2], &c3);
            uv[4] = F32(p, 0xA0);
            uv[5] = F32(p, 0x9C);
            col[2] = U32(p, 0x88);
            PAR_VecCopy(&vp[3], &c2);
            uv[6] = F32(p, 0xA0);
            uv[7] = F32(p, 0xA4);
            col[3] = U32(p, 0x88);
            idx = U16(p, 6);
        }
        fn_8029CBD8(self, &lbl_804C1F00);
        fn_80040488(lbl_804A807C, cnt);
        fn_80040488(lbl_804A807C, base);
    }
    }
}

extern signed char lbl_8054E221;                 // guard of the static VB of FillParticuleVertexBufferLight
extern K3D_VertexBuffer_S lbl_804C1F34;          // its static K3D_VertexBuffer_S
extern "C" float PSVECMag(const MTH_tt_Vector3* v);

// NONMATCHING: 98.8% this/a/base (r30/r31/r29 here, r29/r30/r31 in the original) and the vertex-copy pointers get other callee-saved registers; stack layout exact (logic verified)
// Same as FillParticuleVertexBuffer with per-vertex normals (vd.pC): n1 = right + up, n2 = right - up, normalised
// with the reciprocal estimate of |n1|, and the particle colour modulated by the emitter colour +0x70.
void K3D_PARticule_Elem::FillParticuleVertexBufferLight(unsigned long a) {
    unsigned long* base;
    MTH_tt_Vector3 cv[12];         // e0..e3 = cv[0..3], c0..c3 = cv[4..7] (quad corners), nn1 nn2 n1 n2 = cv[8..11] (normals); one array: 8-byte aligned frame slot like the original
    unsigned long color;
    MTH_tt_Vector3 pos;
    MTH_tt_Vector3 roll;
    MTH_tt_Vector3 right;
    MTH_tt_Vector3 up;
    MTH_tt_Vector3 dir;
    PAR_p_VBdata vd;
    MTH_tt_Vector3 camLocal;
    MTH_tt_Vector3 toCam;
    MTH_tt_Vector3 nright;
    MTH_tt_Vector3 nup;
    if (!lbl_8054E221) {
        fn_8024420C(&lbl_804C1F34);
        lbl_8054E221 = 1;
    }
    if (w30 == 0 || w54 == 0) return;
    switch (LockVertexBuffer(&lbl_804C1F34, &vd)) {
    case 0:
        return;
    case 1: {
        unsigned long start = 0;
        for (unsigned long i = 0; i < U32(params2C, 0x248); i++) {
            K3D_DrawRange* r = (K3D_DrawRange*)PTR(ROOT_PTR(0xF4), 0x8) + i;
            r->count = ((PAR_Group*)buf38)[i].count * 6;
            r->start = start;
            start += ((PAR_Group*)buf38)[i].count * 6;
        }
        **(unsigned long**)PTR(ROOT_PTR(0xF4), 0xC) = w60 * 4;
        return;
    }
    default: {
        unsigned short* cnt;
        unsigned long b;
        char* p;
        cnt = (unsigned short*)fn_80040290(lbl_804A807C, U32(params2C, 0x248) * 2);
        base = (unsigned long*)fn_80040290(lbl_804A807C, U32(params2C, 0x248) * 4);
        unsigned long i;
        unsigned long start = 0;
        unsigned long vtx = 0;
        for (i = 0; i < U32(params2C, 0x248); i++) {
            ((unsigned short*)buf8)[i * 2 + 1] = *(unsigned short*)(PTR(params2C, 0x24C) + i * 0xE4);
            K3D_DrawRange* r = (K3D_DrawRange*)PTR(ROOT_PTR(0xF4), 0x8) + i;
            r->count = ((PAR_Group*)buf38)[i].count * 6;
            r->start = start;
            cnt[i] = 0;
            base[i] = vtx;
            unsigned short c = ((PAR_Group*)buf38)[i].count;
            vtx += c * 4;
            start += c * 6;
        }
        **(unsigned long**)PTR(ROOT_PTR(0xF4), 0xC) = w60 * 4;
        unsigned short idx = u26;
        while (idx != 0xFFFF) {
            p = PTR(this, 0x30) + idx * 0x154;
            b = base[U16(p, 0)];
            PAR_VecCopy(&pos, &((PAR_Particule*)p)->pos);
            if (F32(params2C, 0x1C8) != 0.0f) {
                MTH_Matrix44Vec3Transform(&camLocal, &mtx78, V3(lbl_8054E178, 0x698));
                MTH_Vec3Add(&camLocal, &camLocal, V3(this, 0xF8));
                fn_80010CE0(&toCam, &camLocal, V3(p, 0x8));
                fn_80033584(&toCam, &toCam);
                fn_80015FD4(&toCam, &toCam, F32(params2C, 0x1C8));
                MTH_Vec3Add(&pos, &pos, &toCam);
            }
            fn_8029CC9C(this, (K3D_tt_Particule*)p, &right, &up, &dir);
            if (fn_80016250(F32(p, 0xE8)) > 0.001f) {
                float s;
                float ang = fn_800ECD38(F32(p, 0xE8), 6.2831855f);
                if (a != 0 && F32(params2C, 0x1B8) > 0.01f) {
                    fn_8003B650(&roll, &up, -ang, &dir);
                    s = F32(params2C, 0x1B8);
                    fn_80033584(&roll, &roll);
                    fn_80015FD4(&roll, &roll, s);
                    MTH_Vec3Add(&pos, &pos, &roll);
                }
                fn_8003B650(&right, &right, ang, &dir);
                fn_8003B650(&up, &up, ang, &dir);
            }
            MTH_Vec3Add(&cv[10], &right, &up);
            fn_80010CE0(&cv[11], &right, &up);
            if (!MTH_b_Vec3Null(V3(params2C, 0x1BC))) {
                float sx = F32(p, 0x8C) * f6C;
                float sy = F32(p, 0x90) * f6C;
                float kx = F32(params2C, 0x1BC) * sx;
                float ky = F32(params2C, 0x1C0) * sy;
                fn_80033584(&right, &right);
                fn_80033584(&up, &up);
                fn_8003A7FC(&nright, &right);
                fn_8003A7FC(&nup, &up);
                fn_80015FD4(&right, &right, sx - kx);
                fn_80015FD4(&up, &up, sy - ky);
                fn_80015FD4(&nright, &nright, sx + kx);
                fn_80015FD4(&nup, &nup, sy + ky);
                MTH_Vec3Add(&cv[0], &nright, &nup);
                MTH_Vec3Add(&cv[1], &nright, &up);
                MTH_Vec3Add(&cv[2], &right, &up);
                MTH_Vec3Add(&cv[3], &right, &nup);
                fn_80015FD4(&dir, &dir, F32(params2C, 0x1C4));
                MTH_Vec3Add(&pos, &pos, &dir);
                MTH_Vec3Add(&cv[4], &pos, &cv[0]);
                MTH_Vec3Add(&cv[5], &pos, &cv[1]);
                MTH_Vec3Add(&cv[6], &pos, &cv[2]);
                MTH_Vec3Add(&cv[7], &pos, &cv[3]);
            } else {
                cv[4].x = pos.x - (right.x + up.x);
                cv[4].y = pos.y - (right.y + up.y);
                cv[4].z = pos.z - (right.z + up.z);
                cv[5].x = pos.x - (right.x - up.x);
                cv[5].y = pos.y - (right.y - up.y);
                cv[5].z = pos.z - (right.z - up.z);
                cv[6].x = pos.x + (right.x + up.x);
                cv[6].y = pos.y + (right.y + up.y);
                cv[6].z = pos.z + (right.z + up.z);
                cv[7].x = pos.x + (right.x - up.x);
                cv[7].y = pos.y + (right.y - up.y);
                cv[7].z = pos.z + (right.z - up.z);
            }
            float inv;
            float m = PSVECMag(&cv[10]);
            if (0.0f == m) inv = 0.0f;
            else inv = __fres(m);
            fn_80015FD4(&cv[10], &cv[10], inv);
            fn_8003A7FC(&cv[8], &cv[10]);
            fn_80015FD4(&cv[11], &cv[11], inv);
            fn_8003A7FC(&cv[9], &cv[11]);
            color = u32MulColor(U32(p, 0x88), w70);
            unsigned short c = cnt[U16(p, 0)];
            unsigned long v = b + c;
            MTH_tt_Vector3* vp = (MTH_tt_Vector3*)(vd.p0 + v * 12);
            float* uv = (float*)(vd.p4 + v * 8);
            unsigned long* col = (unsigned long*)(vd.p8 + v * 4);
            MTH_tt_Vector3* nrm = (MTH_tt_Vector3*)(vd.pC + v * 12);
            cnt[U16(p, 0)] = c + 4;
            PAR_VecCopy(&vp[0], &cv[5]);
            uv[0] = F32(p, 0x98);
            uv[1] = F32(p, 0xA4);
            col[0] = color;
            PAR_VecCopy(&nrm[0], &cv[9]);
            PAR_VecCopy(&vp[1], &cv[4]);
            uv[2] = F32(p, 0x98);
            uv[3] = F32(p, 0x9C);
            col[1] = color;
            PAR_VecCopy(&nrm[1], &cv[8]);
            PAR_VecCopy(&vp[2], &cv[7]);
            uv[4] = F32(p, 0xA0);
            uv[5] = F32(p, 0x9C);
            col[2] = color;
            PAR_VecCopy(&nrm[2], &cv[11]);
            PAR_VecCopy(&vp[3], &cv[6]);
            uv[6] = F32(p, 0xA0);
            uv[7] = F32(p, 0xA4);
            col[3] = color;
            PAR_VecCopy(&nrm[3], &cv[10]);
            idx = U16(p, 6);
        }
        fn_8029CBD8(this, &lbl_804C1F34);
        fn_80040488(lbl_804A807C, cnt);
        fn_80040488(lbl_804A807C, base);
    }
    }
}

// Colour modulate: per-channel (a * b) >> 8 for ARGB; b == 0xFFFFFFFF keeps a, b == 0 gives 0.
unsigned long K3D_PARticule_Elem::u32MulColor(unsigned long a, unsigned long b) {
    if (b == 0xFFFFFFFF) return a;
    if (b == 0) return 0;
    unsigned long r = ((a & 0x00FF0000) >> 16) * ((b & 0x00FF0000) >> 16);
    unsigned long g = ((a & 0x0000FF00) >> 8) * ((b & 0x0000FF00) >> 8);
    unsigned long bl = (a & 0x000000FF) * (b & 0x000000FF);
    unsigned long al = ((a & 0xFF000000) >> 24) * ((b & 0xFF000000) >> 24);
    return ((al >> 8) << 24) | (((r >> 8) << 16) | ((bl >> 8) | ((g >> 8) << 8)));
}

// UV rectangle of the particle's current atlas frame: the atlas has params+0x2A8 x +0x2AA cells; the scroll mode
// (params+0x29C, flipped by particle flag 0x4) steps u or v by one cell and wraps at 0 / 0.999.
void K3D_PARticule_Elem::ComputeUV2(K3D_tt_Particule* pp, K3D_geometric_tt_UV_* uv0, K3D_geometric_tt_UV_* uv1) {
    char* prm = params2C;
    unsigned long mode = 0;
    float du = 1.0f / U16(prm, 0x2A8);
    float dv = 1.0f / U16(prm, 0x2AA);
    switch (*(long*)(prm + 0x29C)) {
    case 0: mode = (U16(pp, 2) & 4) ? 1 : 0; break;
    case 4: mode = (U16(pp, 2) & 4) ? 3 : 2; break;
    case 5: mode = (U16(pp, 2) & 4) ? 2 : 3; break;
    case 3: mode = (U16(pp, 2) & 4) ? 0 : 1; break;
    case 1: mode = (U16(pp, 2) & 4) ? 4 : 5; break;
    case 2: mode = (U16(pp, 2) & 4) ? 5 : 4; break;
    }
    switch (mode) {
    case 0:
        uv0->u = F32(pp, 0x98) + du;
        uv0->v = F32(pp, 0x9C);
        if (uv0->u > 0.999f) {
            uv0->u = 0.0f;
            uv0->v = uv0->v - dv;
            if (uv0->v < 0.0f) uv0->v = 1.0f - dv;
        }
        uv1->u = uv0->u + du;
        uv1->v = uv0->v + dv;
        break;
    case 1:
        uv0->u = F32(pp, 0x98) - du;
        uv0->v = F32(pp, 0x9C);
        if (uv0->u < 0.0f) {
            uv0->u = 1.0f - du;
            uv0->v = uv0->v + dv;
            if (uv0->v > 0.999f) uv0->v = 0.0f;
        }
        uv1->u = uv0->u + du;
        uv1->v = uv0->v + dv;
        break;
    case 2:
        uv0->u = F32(pp, 0x98) + du;
        uv0->v = F32(pp, 0x9C);
        if (uv0->u > 0.999f) {
            uv0->u = 0.0f;
            uv0->v = uv0->v + dv;
            if (uv0->v > 0.999f) uv0->v = 0.0f;
        }
        uv1->u = uv0->u + du;
        uv1->v = uv0->v + dv;
        break;
    case 3:
        uv0->u = F32(pp, 0x98) - du;
        uv0->v = F32(pp, 0x9C);
        if (uv0->u < 0.0f) {
            uv0->u = 1.0f - du;
            uv0->v = uv0->v - dv;
            if (uv0->v < 0.0f) uv0->v = 1.0f - dv;
        }
        uv1->u = uv0->u + du;
        uv1->v = uv0->v + dv;
        break;
    case 4:
        uv0->u = F32(pp, 0x98);
        uv0->v = F32(pp, 0x9C) + du;
        if (uv0->v > 0.999f) {
            uv0->v = 0.0f;
            uv0->u = uv0->u + dv;
            if (uv0->u > 0.999f) uv0->u = 0.0f;
        }
        uv1->u = uv0->u + dv;
        uv1->v = uv0->v + du;
        break;
    case 5:
        uv0->u = F32(pp, 0x98);
        uv0->v = F32(pp, 0x9C) - du;
        if (uv0->v < 0.0f) {
            uv0->v = 1.0f - du;
            uv0->u = uv0->u - dv;
            if (uv0->u < 0.0f) uv0->u = 1.0f - dv;
        }
        uv1->u = uv0->u + dv;
        uv1->v = uv0->v + du;
        break;
    }
}


extern signed char lbl_8054E222;                 // guard of the static VB of FillParticuleVertexBufferBLD
extern K3D_VertexBuffer_S lbl_804C1F68;          // its static K3D_VertexBuffer_S
extern "C" unsigned long fn_80026B40(unsigned long v);   // 32-bit byte swap

// NONMATCHING: 98.9% this/a/base and the loop pointers get other callee-saved registers (this r19, a r20 here, r30/r31 in the original); stack layout exact (logic verified)
// Blended-atlas variant: second UV set from ComputeUV2 (next atlas frame) and a per-vertex blend byte
// (fraction of p+0x84 * params+0x2A4, scaled to 255, byte-swapped) for the cross-fade between the two frames.
void K3D_PARticule_Elem::FillParticuleVertexBufferBLD(unsigned long a) {
    unsigned long* base;
    MTH_tt_Vector3 cv[8];          // e0..e3 = cv[0..3], c0..c3 = cv[4..7] (quad corners); one array: 8-byte aligned frame slot like the original
    if (!lbl_8054E222) {
        fn_8024420C(&lbl_804C1F68);
        lbl_8054E222 = 1;
    }
    PAR_p_VBdataBLD vd = {0};
    PAR_p_VBdataBLD cur = {0};
    MTH_tt_Vector3 pos;
    MTH_tt_Vector3 roll;
    MTH_tt_Vector3 right;
    MTH_tt_Vector3 up;
    MTH_tt_Vector3 dir;
    MTH_tt_Vector3 camLocal;
    MTH_tt_Vector3 toCam;
    MTH_tt_Vector3 nright;
    MTH_tt_Vector3 nup;
    K3D_geometric_tt_UV_ uv0;
    K3D_geometric_tt_UV_ uv1;
    if (w30 == 0 || w54 == 0) return;
    switch (LockVertexBufferBLD(&lbl_804C1F68, &vd)) {
    case 0:
        return;
    case 1: {
        unsigned long start = 0;
        for (unsigned long i = 0; i < U32(params2C, 0x248); i++) {
            K3D_DrawRange* r = (K3D_DrawRange*)PTR(ROOT_PTR(0xF4), 0x8) + i;
            r->count = ((PAR_Group*)buf38)[i].count * 6;
            r->start = start;
            start += ((PAR_Group*)buf38)[i].count * 6;
        }
        **(unsigned long**)PTR(ROOT_PTR(0xF4), 0xC) = w60 * 4;
        return;
    }
    default: {
        unsigned short* cnt;
        unsigned long b;
        char* p;
        cnt = (unsigned short*)fn_80040290(lbl_804A807C, U32(params2C, 0x248) * 2);
        base = (unsigned long*)fn_80040290(lbl_804A807C, U32(params2C, 0x248) * 4);
        unsigned long i;
        unsigned long start = 0;
        unsigned long vtx = 0;
        for (i = 0; i < U32(params2C, 0x248); i++) {
            ((unsigned short*)buf8)[i * 2 + 1] = *(unsigned short*)(PTR(params2C, 0x24C) + i * 0xE4);
            K3D_DrawRange* r = (K3D_DrawRange*)PTR(ROOT_PTR(0xF4), 0x8) + i;
            r->count = ((PAR_Group*)buf38)[i].count * 6;
            r->start = start;
            cnt[i] = 0;
            base[i] = vtx;
            unsigned short c = ((PAR_Group*)buf38)[i].count;
            vtx += c * 4;
            start += c * 6;
        }
        **(unsigned long**)PTR(ROOT_PTR(0xF4), 0xC) = w60 * 4;
        unsigned short idx = u26;
        while (idx != 0xFFFF) {
            p = PTR(this, 0x30) + idx * 0x154;
            b = base[U16(p, 0)];
            PAR_VecCopy(&pos, &((PAR_Particule*)p)->pos);
            if (F32(params2C, 0x1C8) != 0.0f) {
                MTH_Matrix44Vec3Transform(&camLocal, &mtx78, V3(lbl_8054E178, 0x698));
                MTH_Vec3Add(&camLocal, &camLocal, V3(this, 0xF8));
                fn_80010CE0(&toCam, &camLocal, V3(p, 0x8));
                fn_80033584(&toCam, &toCam);
                fn_80015FD4(&toCam, &toCam, F32(params2C, 0x1C8));
                MTH_Vec3Add(&pos, &pos, &toCam);
            }
            fn_8029CC9C(this, (K3D_tt_Particule*)p, &right, &up, &dir);
            if (fn_80016250(F32(p, 0xE8)) > 0.001f) {
                float s;
                float ang = fn_800ECD38(F32(p, 0xE8), 6.2831855f);
                if (a != 0 && F32(params2C, 0x1B8) > 0.01f) {
                    fn_8003B650(&roll, &up, -ang, &dir);
                    s = F32(params2C, 0x1B8);
                    fn_80033584(&roll, &roll);
                    fn_80015FD4(&roll, &roll, s);
                    MTH_Vec3Add(&pos, &pos, &roll);
                }
                fn_8003B650(&right, &right, ang, &dir);
                fn_8003B650(&up, &up, ang, &dir);
            }
            if (!MTH_b_Vec3Null(V3(params2C, 0x1BC))) {
                float sx = F32(p, 0x8C) * f6C;
                float sy = F32(p, 0x90) * f6C;
                float kx = F32(params2C, 0x1BC) * sx;
                float ky = F32(params2C, 0x1C0) * sy;
                fn_80033584(&right, &right);
                fn_80033584(&up, &up);
                fn_8003A7FC(&nright, &right);
                fn_8003A7FC(&nup, &up);
                fn_80015FD4(&right, &right, sx - kx);
                fn_80015FD4(&up, &up, sy - ky);
                fn_80015FD4(&nright, &nright, sx + kx);
                fn_80015FD4(&nup, &nup, sy + ky);
                MTH_Vec3Add(&cv[0], &nright, &nup);
                MTH_Vec3Add(&cv[1], &nright, &up);
                MTH_Vec3Add(&cv[2], &right, &up);
                MTH_Vec3Add(&cv[3], &right, &nup);
                fn_80015FD4(&dir, &dir, F32(params2C, 0x1C4));
                MTH_Vec3Add(&pos, &pos, &dir);
                MTH_Vec3Add(&cv[4], &pos, &cv[0]);
                MTH_Vec3Add(&cv[5], &pos, &cv[1]);
                MTH_Vec3Add(&cv[6], &pos, &cv[2]);
                MTH_Vec3Add(&cv[7], &pos, &cv[3]);
            } else {
                cv[4].x = pos.x - (right.x + up.x);
                cv[4].y = pos.y - (right.y + up.y);
                cv[4].z = pos.z - (right.z + up.z);
                cv[5].x = pos.x - (right.x - up.x);
                cv[5].y = pos.y - (right.y - up.y);
                cv[5].z = pos.z - (right.z - up.z);
                cv[6].x = pos.x + (right.x + up.x);
                cv[6].y = pos.y + (right.y + up.y);
                cv[6].z = pos.z + (right.z + up.z);
                cv[7].x = pos.x + (right.x - up.x);
                cv[7].y = pos.y + (right.y - up.y);
                cv[7].z = pos.z + (right.z - up.z);
            }
            unsigned long color = u32MulColor(U32(p, 0x88), w70);
            b += cnt[U16(p, 0)];
            float t = F32(p, 0x84) * F32(params2C, 0x2A4);
            unsigned long blend = fn_80026B40((unsigned long)(255.0f * (t - (float)(unsigned long)t)) << 24);
            cur.p0 = vd.p0 + b * 12;
            cur.p4 = vd.p4 + b * 8;
            cur.p8 = vd.p8 + b * 8;
            cur.pC = vd.pC + b * 4;
            cur.p10 = vd.p10 + b * 4;
            cnt[U16(p, 0)] = cnt[U16(p, 0)] + 4;
            ComputeUV2((K3D_tt_Particule*)p, &uv0, &uv1);
            PAR_VecCopy((MTH_tt_Vector3*)cur.p0, &cv[5]);
            ((float*)cur.p4)[0] = F32(p, 0x98);
            ((float*)cur.p4)[1] = F32(p, 0xA4);
            ((float*)cur.p8)[0] = uv0.u;
            ((float*)cur.p8)[1] = uv1.v;
            ((unsigned long*)cur.pC)[0] = color;
            ((unsigned long*)cur.p10)[0] = blend;
            PAR_VecCopy((MTH_tt_Vector3*)cur.p0 + 1, &cv[4]);
            ((float*)cur.p4)[2] = F32(p, 0x98);
            ((float*)cur.p4)[3] = F32(p, 0x9C);
            ((float*)cur.p8)[2] = uv0.u;
            ((float*)cur.p8)[3] = uv0.v;
            ((unsigned long*)cur.pC)[1] = color;
            ((unsigned long*)cur.p10)[1] = blend;
            PAR_VecCopy((MTH_tt_Vector3*)cur.p0 + 2, &cv[7]);
            ((float*)cur.p4)[4] = F32(p, 0xA0);
            ((float*)cur.p4)[5] = F32(p, 0x9C);
            ((float*)cur.p8)[4] = uv1.u;
            ((float*)cur.p8)[5] = uv0.v;
            ((unsigned long*)cur.pC)[2] = color;
            ((unsigned long*)cur.p10)[2] = blend;
            PAR_VecCopy((MTH_tt_Vector3*)cur.p0 + 3, &cv[6]);
            ((float*)cur.p4)[6] = F32(p, 0xA0);
            ((float*)cur.p4)[7] = F32(p, 0xA4);
            ((float*)cur.p8)[6] = uv1.u;
            ((float*)cur.p8)[7] = uv1.v;
            ((unsigned long*)cur.pC)[3] = color;
            ((unsigned long*)cur.p10)[3] = blend;
            idx = U16(p, 6);
        }
        fn_8029CBD8(this, &lbl_804C1F68);
        fn_80040488(lbl_804A807C, cnt);
        fn_80040488(lbl_804A807C, base);
    }
    }
}

// psq vec3 copy, load/load/store/store form
#define PAR_VecCopy2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _z, _xy; asm { psq_l _xy, 0(_s), 0, 0; psq_l _z, 8(_s), 1, 0; psq_st _xy, 0(_d), 0, 0; psq_st _z, 8(_d), 1, 0 } }
// Re-spline the trail samples of particle pp (samples of 0x28 bytes, count params+0x14C) between its head and tail
// indices (u16 +0x130 / +0x132): Hermite-style cramp per axis, one sample per step.
void K3D_PARticule_Elem::RecomputeTrailPosCramp(K3D_tt_Particule* pp) {
    MTH_tt_Vector3 e;
    MTH_tt_Vector3 c;
    MTH_tt_Vector3 b;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 o;
    char* p = (char*)pp;
    if (U32(params2C, 0x14C) < 2) return;
    char* trail = PTR(p, 0x12C);
    if (trail == 0) return;
    if (U16(p, 0x130) > U16(p, 0x132)) return;
    float span = (float)(U16(p, 0x132) - U16(p, 0x130));
    long cnt = span * F32(params2C, 0x15C);
    if (cnt == 0) return;
    MTH_tt_Vector3* pa = &a;
    unsigned long cur = (U16(p, 0x130) + cnt) % U32(params2C, 0x14C);
    unsigned long nxt = (cur + 1) % U32(params2C, 0x14C);
    PAR_VecCopy2(pa, V3(trail, cur * 0x28));
    fn_80010CE0(&e, V3(trail, nxt * 0x28), V3(trail, cur * 0x28));
    {
        float s = F32(params2C, 0x160);
        fn_80033584(&e, &e);
        fn_80015FD4(&e, &e, s);
    }
    MTH_Matrix44Vec3Transform(&c, (MTH_tt_Matrix44*)m68, V3(p, 0x5C));
    {
        float s = F32(params2C, 0x164);
        fn_80033584(&c, &c);
        fn_80015FD4(&c, &c, s);
    }
    MTH_Matrix44Vec3Transform(&b, (MTH_tt_Matrix44*)m68, V3(p, 0x100));
    MTH_Vec3Add(&b, &b, V3(m68, 0x80));
    register MTH_tt_Vector3* _d2;
    register const MTH_tt_Vector3* _s2;
    register float _xy2;
    register float _z2;
    long idx = U16(p, 0x130);
    long i = 0;
    while (idx != U16(p, 0x132)) {
        if (i == cnt) return;
        MTH_tt_Vector3* dst = V3(PTR(p, 0x12C), idx * 0x28);
        float t = (float)i / (float)cnt;
        {
            float m0, m1;
            if (a.x == b.x) {
                m1 = m0 = 0.0f;
            } else {
                m0 = c.x / (a.x - b.x);
                m1 = e.x / (a.x - b.x);
            }
            float qa = (m1 - 2.0f) + m0;
            float qb = (1.0f - m0) - qa;
            o.x = t * (t * (qa * t + qb) + m0) * (a.x - b.x) + b.x;
        }
        {
            float m0, m1;
            if (a.y == b.y) {
                m1 = m0 = 0.0f;
            } else {
                m0 = c.y / (a.y - b.y);
                m1 = e.y / (a.y - b.y);
            }
            float qa = (m1 - 2.0f) + m0;
            float qb = (1.0f - m0) - qa;
            o.y = t * (t * (qa * t + qb) + m0) * (a.y - b.y) + b.y;
        }
        {
            float m0, m1;
            if (a.z == b.z) {
                m1 = m0 = 0.0f;
            } else {
                m0 = c.z / (a.z - b.z);
                m1 = e.z / (a.z - b.z);
            }
            float qa = (m1 - 2.0f) + m0;
            float qb = (1.0f - m0) - qa;
            o.z = t * (t * (qa * t + qb) + m0) * (a.z - b.z) + b.z;
        }
        _d2 = dst;
        _s2 = &o;
        asm { psq_l _xy2, 0(_s2), 0, 0; psq_l _z2, 8(_s2), 1, 0; psq_st _xy2, 0(_d2), 0, 0; psq_st _z2, 8(_d2), 1, 0 }
        i++;
        idx = (idx + 1) % U32(params2C, 0x14C);
    }
}


extern signed char lbl_8054E223;                 // guard of the static VB of the trail fill
extern K3D_VertexBuffer_S lbl_804C1F9C;          // its static K3D_VertexBuffer_S
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                    // v = 0
extern "C" MTH_tt_Matrix44* fn_802A2B1C(void* cam);                // camera matrix
extern "C" MTH_tt_Vector3* fn_802A2B20(void* cam);                 // camera position
long MTH_b_Vec3NullEpsilon(const MTH_tt_Vector3* v, float eps);
void MTH_Vec3Rotate(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float angle, const MTH_tt_Vector3* axis);
unsigned long ABGR_u32_Interpol2Colors(unsigned long a, unsigned long b, float t);
struct K3D_IndexBuffer { unsigned long count; char p4[8]; unsigned long format; };   // format = index size 1/2/4
class K3D_VertexBufferManager_WII {
public:
    unsigned long u_LockIndexBufferShared(unsigned long n, unsigned long fmt, K3D_IndexBuffer* ib, void** data);
};
// Trail sample (0x28 bytes) of a particle's ring buffer (+0x12C, head +0x130, tail +0x132)
struct PAR_TrailSample {
    MTH_tt_Vector3 pos;      // +0x00
    MTH_tt_Vector3 v0C;      // +0x0C
    unsigned long color;     // +0x18
    float size;              // +0x1C
    float angle;             // +0x20
    unsigned short pidx;     // +0x24 particle of a chain trail
    unsigned short pad26;
};
#define PART(i) (PTR(self, 0x30) + (i) * 0x154)
#define TRAIL(p) ((PAR_TrailSample*)PTR(p, 0x12C))
// psq vec3 copy, load/load/store/store form
#define PAR_VecCopy2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _z, _xy; asm { psq_l _xy, 0(_s), 0, 0; psq_l _z, 8(_s), 1, 0; psq_st _xy, 0(_d), 0, 0; psq_st _z, 8(_d), 1, 0 } }

// NONMATCHING: 95.5% register allocation (this, particle and counters) and scheduling differ (logic verified)
// FillParticuleVertexBufferTrail (no symbol yet): ribbon trails. Every particle keeps a ring of samples (pos, colour,
// size, angle); the ring is advanced every params+0x150 seconds (mode 0), re-splined (mode 1, RecomputeTrailPosCramp)
// or rebuilt from the particle chain (mode 2). Each sample pair becomes a quad (2 triangles in the shared index
// buffer) oriented by params+0x58, widened by params+0x174, mapped by params+0x170 and coloured by +0x154/+0x156.
extern "C" void fn_8029F470(K3D_PARticule_Elem* self) {
    MTH_tt_Vector3 pos[4];
    MTH_tt_Vector3 nrm[4];
    K3D_geometric_tt_UV_ uv[4];
    MTH_tt_Vector3 tmp;
    MTH_tt_Vector3 rotIn;
    MTH_tt_Vector3 up0;
    MTH_tt_Vector3 up1;
    MTH_tt_Vector3 dir;
    MTH_tt_Vector3 seg;
    MTH_tt_Vector3 side0;
    MTH_tt_Vector3 side1;
    MTH_tt_Vector3 prev0;
    MTH_tt_Vector3 prev1;
    PAR_p_VBdata vd;
    MTH_tt_Vector3 toCam;
    MTH_tt_Vector3 camLocal;
    MTH_tt_Vector3 d0;
    void* ib;
    if (!lbl_8054E223) {
        fn_8024420C(&lbl_804C1F9C);
        lbl_8054E223 = 1;
    }
    if (self->w54 == 0) return;
    if (self->LockVertexBuffer(&lbl_804C1F9C, &vd) != 2) return;
    ((unsigned short*)self->buf8)[1] = *(unsigned short*)PTR(self->params2C, 0x24C);
    char* root = lbl_8054E178;
    K3D_DrawRange* range = (K3D_DrawRange*)PTR(self->vb4, 0x8);
    range->count = 0;
    K3D_IndexBuffer* ibo = *(K3D_IndexBuffer**)PTR(self->vb4, 0xC);
    ibo->count = 0;
    char* prm = self->params2C;
    unsigned long n = U32(prm, 0x14C);
    unsigned long nidx = n * 6 * self->w64;
    unsigned long fmt = (nidx < 0x100) ? 1 : 2;
    if (nidx > 0xFFFF && fmt == 2) {
        self->w64 = 0x2AAA / n;
        nidx = U32(prm, 0x14C) * (self->w64 * 6);
    }
    range->start = ((K3D_VertexBufferManager_WII*)ROOT_PTR(0x8E0))->u_LockIndexBufferShared(nidx, fmt, ibo, &ib);
    unsigned short ibase = 0;
    unsigned short vtx = 0;
    unsigned short idx = self->u26;
    while (idx != 0xFFFF) {
        char* p = PART(idx);
        switch (U32(self->params2C, 0x158)) {
        case 1:
            self->RecomputeTrailPosCramp((K3D_tt_Particule*)p);
            break;
        case 2: {
            if (PTR(p, 0x12C) == 0) PTR(p, 0x12C) = (char*)fn_8001CBD8(lbl_804A807C, U32(self->params2C, 0x14C) * 0x28);
            U16(p, 0x130) = 0;
            unsigned short cnt = 0;
            F32(p, 0x138) = 0.0f;
            char* parts = PTR(self, 0x30);
            unsigned short nx = U16(parts + idx * 0x154, 6);
            while (nx != 0xFFFF) {
                idx = nx;
                nx = U16(parts + nx * 0x154, 6);
            }
            unsigned short cur = U16(parts + idx * 0x154, 4);
            unsigned short last = cur;
            while (cur != 0xFFFF && cnt < U32(self->params2C, 0x14C) - 1) {
                fn_80010CE0(&tmp, V3(PART(cur), 8), V3(PART(last), 8));
                F32(p, 0x138) = F32(p, 0x138) + PSVECMag(&tmp);
                last = cur;
                VCOPY(&TRAIL(p)[cnt].pos, V3(PART(cur), 8));
                TRAIL(p)[cnt].size = F32(PART(cur), 0x8C);
                TRAIL(p)[cnt].color = U32(PART(cur), 0x88);
                TRAIL(p)[cnt].pidx = cur;
                cnt++;
                cur = U16(PART(cur), 4);
            }
            if (cnt != 0) cnt--;
            U16(p, 0x130) = 0;
            U16(p, 0x132) = cnt;
            if (U32(self->params2C, 0x180) != 0) {
                float len = 0.0f;
                long k = cnt - 1;
                long cut = 0;
                for (; k > -1; k--) {
                    if (cut) {
                        TRAIL(p)[k].size = 0.0f;
                    } else {
                        fn_80010CE0(&d0, &TRAIL(p)[k].pos, &TRAIL(p)[k + 1].pos);
                        len += PSVECMag(&d0);
                        if (len > F32(self->params2C, 0x17C)) {
                            cut = 1;
                            TRAIL(p)[k].size = 0.0f;
                        }
                    }
                }
            }
            break;
        }
        }
        float acc = 0.0f;
        prm = self->params2C;
        if (U32(prm, 0x158) != 2) {
            if (PTR(p, 0x12C) == 0) {
                PTR(p, 0x12C) = (char*)fn_8001CBD8(lbl_804A807C, U32(prm, 0x14C) * 0x28);
                U16(p, 0x130) = 0;
                U16(p, 0x132) = 1;
                VCOPY(&TRAIL(p)[U16(p, 0x130)].pos, V3(p, 8));
                TRAIL(p)[U16(p, 0x130)].color = U32(p, 0x88);
                TRAIL(p)[U16(p, 0x130)].size = F32(p, 0x8C);
                TRAIL(p)[U16(p, 0x130)].angle = F32(p, 0xE8);
                fn_8001594C(&TRAIL(p)[U16(p, 0x130)].v0C);
                VCOPY(&TRAIL(p)[U16(p, 0x132)].pos, V3(p, 8));
                TRAIL(p)[U16(p, 0x132)].color = U32(p, 0x88);
                TRAIL(p)[U16(p, 0x132)].size = F32(p, 0x8C);
                TRAIL(p)[U16(p, 0x132)].angle = F32(p, 0xE8);
                fn_8001594C(&TRAIL(p)[U16(p, 0x132)].v0C);
                fn_8001594C(V3(p, 0x13C));
                F32(p, 0x148) = 0.0f;
            }
            long same = 1;
            if (F32(p, 0x134) > F32(self->params2C, 0x150)) {
                F32(p, 0x134) = 0.0f;
                same = 0;
                U16(p, 0x132) = (U16(p, 0x132) + 1) % (unsigned short)U32(self->params2C, 0x14C);
                unsigned short e = U16(p, 0x132);
                unsigned short s = U16(p, 0x130);
                if (e == s) {
                    fn_80010CE0(&seg, &TRAIL(p)[s].pos, &TRAIL(p)[(s + 1) % (unsigned short)U32(self->params2C, 0x14C)].pos);
                    F32(p, 0x138) = F32(p, 0x138) - PSVECMag(&seg);
                    F32(p, 0x138) = F32(p, 0x138) + F32(p, 0x148);
                    U16(p, 0x130) = (U16(p, 0x130) + 1) % (unsigned short)U32(self->params2C, 0x14C);
                    prm = self->params2C;
                    if (U32(prm, 0x158) == 0 && U32(prm, 0x14C) > 2) {
                        unsigned short s2 = U16(p, 0x130);
                        fn_80010CE0(V3(p, 0x13C), &TRAIL(p)[(s2 + 1) % (unsigned short)U32(prm, 0x14C)].pos, &TRAIL(p)[s2].pos);
                    }
                } else {
                    prm = self->params2C;
                    if (U32(prm, 0x158) == 0 && e == (unsigned short)U32(prm, 0x14C) - 1) {
                        fn_80010CE0(V3(p, 0x13C), &TRAIL(p)[(s + 1) % (unsigned short)U32(prm, 0x14C)].pos, &TRAIL(p)[s].pos);
                    }
                }
            }
            unsigned short e = U16(p, 0x132);
            PAR_TrailSample* cs = &TRAIL(p)[e];
            long pe = e - 1;
            if (pe < 0) pe = U32(self->params2C, 0x14C) - 1;
            PAR_TrailSample* ps = &TRAIL(p)[pe];
            if (same) {
                fn_80010CE0(&seg, &cs->pos, &ps->pos);
                F32(p, 0x138) = F32(p, 0x138) - PSVECMag(&seg);
            }
            VCOPY(&TRAIL(p)[U16(p, 0x132)].pos, V3(p, 8));
            TRAIL(p)[U16(p, 0x132)].color = U32(p, 0x88);
            TRAIL(p)[U16(p, 0x132)].size = F32(p, 0x8C);
            TRAIL(p)[U16(p, 0x132)].angle = F32(p, 0xE8);
            fn_8001594C(&TRAIL(p)[U16(p, 0x132)].v0C);
            fn_80010CE0(&seg, &cs->pos, &ps->pos);
            F32(p, 0x138) = F32(p, 0x138) + PSVECMag(&seg);
        }
        if (F32(self->params2C, 0x1C8) != 0.0f) {
            MTH_Matrix44Vec3Transform(&camLocal, &self->mtx78, V3(lbl_8054E178, 0x698));
            MTH_Vec3Add(&camLocal, &camLocal, V3(self, 0xF8));
            fn_80010CE0(&toCam, &camLocal, &TRAIL(p)[U16(p, 0x130)].pos);
            fn_80033584(&toCam, &toCam);
            fn_80015FD4(&toCam, &toCam, F32(self->params2C, 0x1C8));
        }
        long k = U16(p, 0x130);
        long segs = 0;
        while (k != U16(p, 0x132)) {
            switch (ibo->format) {
            case 1: {
                unsigned char b2 = ibase + 2, b1 = ibase + 1, b0 = ibase, b3 = ibase + 3;
                ((unsigned char*)ib)[0] = b2;
                ((unsigned char*)ib)[1] = b1;
                ((unsigned char*)ib)[2] = b0;
                ((unsigned char*)ib)[3] = b2;
                ((unsigned char*)ib)[4] = b3;
                ((unsigned char*)ib)[5] = b1;
                ib = (unsigned char*)ib + 6;
                break;
            }
            case 2: {
                unsigned short h2 = ibase + 2, h1 = ibase + 1, h3 = ibase + 3;
                ((unsigned short*)ib)[0] = h2;
                ((unsigned short*)ib)[1] = h1;
                ((unsigned short*)ib)[2] = ibase;
                ((unsigned short*)ib)[3] = h2;
                ((unsigned short*)ib)[4] = h3;
                ((unsigned short*)ib)[5] = h1;
                ib = (unsigned short*)ib + 6;
                break;
            }
            case 4: {
                unsigned long w2 = ibase + 2, w1 = ibase + 1, w3 = ibase + 3;
                ((unsigned long*)ib)[0] = w2;
                ((unsigned long*)ib)[1] = w1;
                ((unsigned long*)ib)[2] = ibase;
                ((unsigned long*)ib)[3] = w2;
                ((unsigned long*)ib)[4] = w3;
                ((unsigned long*)ib)[5] = w1;
                ib = (unsigned long*)ib + 6;
                break;
            }
            }
            ibase = ibase + 2;
            unsigned long ns = U32(self->params2C, 0x14C);
            PAR_TrailSample* s0 = &TRAIL(p)[k];
            PAR_TrailSample* s1 = &TRAIL(p)[(k + 1) % ns];
            PAR_TrailSample* sp;
            if (segs != 0) sp = &TRAIL(p)[(k + ns - 1) % ns];
            else sp = 0;
            range->count += 6;
            ibo->count += 4;
            switch ((long)U32(self->params2C, 0x58)) {
            case 26:
                fn_80017540(&up0, 0.0f, 0.0f, 1.0f);
                PAR_VecCopy2(&up1, &up0);
                break;
            case 0:
                fn_80010CE0(&up0, V3(root, 0x280), &s1->pos);
                PAR_VecCopy2(&up1, &up0);
                break;
            case 1:
                fn_80017540(&up0, 1.0f, 0.0f, 0.0f);
                PAR_VecCopy2(&up1, &up0);
                break;
            case 2:
                fn_80017540(&up0, 0.0f, 1.0f, 0.0f);
                PAR_VecCopy2(&up1, &up0);
                break;
            case 3:
                fn_80017540(&up0, 0.0f, 0.0f, 1.0f);
                PAR_VecCopy2(&up1, &up0);
                break;
            }
            prm = self->params2C;
            if (U32(prm, 0x58) != 0 && U32(prm, 0x158) != 2) {
                fn_80010CE0(&tmp, &s1->pos, &s0->pos);
                if (MTH_b_Vec3NullEpsilon(&tmp, 0.001f)) fn_80017540(&tmp, 1.0f, 0.0f, 0.0f);
                fn_80033584(&tmp, &tmp);
                if (fn_80016250(s0->angle) > 0.001f) {
                    PAR_VecCopy2(&rotIn, &up0);
                    MTH_Vec3Rotate(&up0, &rotIn, s0->angle, &tmp);
                }
                if (fn_80016250(s1->angle) > 0.001f) {
                    PAR_VecCopy2(&rotIn, &up1);
                    MTH_Vec3Rotate(&up1, &rotIn, s1->angle, &tmp);
                }
            }
            fn_80010CE0(&dir, &s1->pos, &s0->pos);
            if (MTH_b_Vec3NullEpsilon(&dir, 0.001f)) fn_80017540(&dir, 0.0f, 0.0f, 1.0f);
            fn_80033584(&dir, &dir);
            MTH_Vec3CrossProduct(&tmp, &up0, &dir);
            fn_80033584(&side0, &tmp);
            MTH_Vec3CrossProduct(&tmp, &up1, &dir);
            fn_80033584(&side1, &tmp);
            if (sp != 0) {
                fn_80010CE0(&dir, &s0->pos, &sp->pos);
                if (MTH_b_Vec3NullEpsilon(&dir, 0.001f)) fn_80017540(&dir, 0.0f, 0.0f, 1.0f);
                fn_80033584(&dir, &dir);
                MTH_Vec3CrossProduct(&tmp, &up0, &dir);
                fn_80033584(&prev0, &tmp);
                MTH_Vec3CrossProduct(&tmp, &up1, &dir);
                fn_80033584(&prev1, &tmp);
                MTH_Vec3Add(&side0, &side0, &prev0);
                MTH_Vec3Add(&side1, &side1, &prev1);
                fn_80015FD4(&side0, &side0, 0.5f);
                fn_80015FD4(&side1, &side1, 0.5f);
            }
            MTH_Vec3CrossProduct(&tmp, &dir, &side0);
            fn_80033584(&nrm[0], &tmp);
            PAR_VecCopy2(&nrm[1], &nrm[0]);
            MTH_Vec3CrossProduct(&tmp, &dir, &side1);
            fn_80033584(&nrm[2], &tmp);
            PAR_VecCopy2(&nrm[3], &nrm[2]);
            PAR_VecCopy2(&up0, &side0);
            PAR_VecCopy2(&up1, &side1);
            prm = self->params2C;
            switch ((long)U32(prm, 0x174)) {
            case 0:
                fn_80015FD4(&up0, &up0, 0.5f * (s0->size * self->f6C));
                fn_80015FD4(&up1, &up1, 0.5f * (s1->size * self->f6C));
                break;
            case 1:
                if (F32(p, 0x138) > 0.001f) {
                    float w = 0.5f * (F32(p, 0x8C) * self->f6C);
                    if (U32(prm, 0x158) == 2) w = 0.5f * (self->f6C * F32(PTR(self, 0x30) + self->w64 * 0x154, -0xC8));
                    fn_80015FD4(&up0, &up0, (acc / F32(p, 0x138)) * w);
                    fn_80010CE0(&seg, &s1->pos, &s0->pos);
                    fn_80015FD4(&up1, &up1, ((acc + PSVECMag(&seg)) / F32(p, 0x138)) * w);
                } else {
                    fn_80015FD4(&up0, &up0, 0.001f);
                    fn_80015FD4(&up1, &up1, 0.001f);
                }
                break;
            case 2:
                if (F32(p, 0x138) > 0.001f) {
                    float w = 0.5f * (F32(p, 0x8C) * self->f6C);
                    if (U32(prm, 0x158) == 2) w = 0.5f * (self->f6C * F32(PTR(self, 0x30) + self->w64 * 0x154, -0xC8));
                    fn_80015FD4(&up0, &up0, (1.0f - acc / F32(p, 0x138)) * w);
                    fn_80010CE0(&seg, &s1->pos, &s0->pos);
                    fn_80015FD4(&up1, &up1, (1.0f - (acc + PSVECMag(&seg)) / F32(p, 0x138)) * w);
                } else {
                    fn_80015FD4(&up0, &up0, 0.001f);
                    fn_80015FD4(&up1, &up1, 0.001f);
                }
                break;
            case 3:
                if (F32(p, 0x138) > 0.001f) {
                    float w = 0.5f * (F32(p, 0x8C) * self->f6C);
                    if (U32(prm, 0x158) == 2) w = 0.5f * (self->f6C * F32(PTR(self, 0x30) + self->w64 * 0x154, -0xC8));
                    float t = acc / F32(p, 0x138);
                    fn_80015FD4(&up0, &up0, (1.0f - t) * w + t * F32(prm, 0x178));
                    fn_80010CE0(&seg, &s1->pos, &s0->pos);
                    float t1 = (acc + PSVECMag(&seg)) / F32(p, 0x138);
                    fn_80015FD4(&up1, &up1, (1.0f - t1) * w + t1 * F32(self->params2C, 0x178));
                } else {
                    fn_80015FD4(&up0, &up0, 0.001f);
                    fn_80015FD4(&up1, &up1, 0.001f);
                }
                break;
            case 4:
                if (F32(p, 0x138) > 0.001f) {
                    float w = 0.5f * (F32(p, 0x8C) * self->f6C);
                    float we = w * F32(prm, 0x178);
                    if (U32(prm, 0x158) == 2) w = 0.5f * (self->f6C * F32(PTR(self, 0x30) + self->w64 * 0x154, -0xC8));
                    float t = 1.0f - acc / F32(p, 0x138);
                    fn_80015FD4(&up0, &up0, t * w + (we - we * t));
                    fn_80010CE0(&seg, &s1->pos, &s0->pos);
                    float t1 = 1.0f - (acc + PSVECMag(&seg)) / F32(p, 0x138);
                    fn_80015FD4(&up1, &up1, t1 * w + (we - we * t1));
                } else {
                    fn_80015FD4(&up0, &up0, 0.001f);
                    fn_80015FD4(&up1, &up1, 0.001f);
                }
                break;
            }
            fn_80010CE0(&seg, &s1->pos, &s0->pos);
            float d = PSVECMag(&seg);
            if (F32(p, 0x138) > 0.001f) {
                prm = self->params2C;
                if (U32(prm, 0x158) == 2) {
                    long off = TRAIL(p)[k].pidx * 0x154;
                    char* q = PTR(self, 0x30) + off;
                    if (U32(q, 0x14C) != 0) {
                        uv[0].u = F32(q, 0xA0);
                        uv[0].v = F32(q, 0x9C);
                        uv[1].u = F32(q, 0x98);
                        uv[1].v = F32(q, 0x9C);
                        uv[2].u = F32(q, 0xA0);
                        uv[2].v = F32(q, 0xA4);
                        uv[3].u = F32(q, 0x98);
                        uv[3].v = F32(q, 0xA4);
                    } else {
                        switch ((long)U32(prm, 0x170)) {
                        case 1:
                            uv[0].u = F32(q, 0xA0);
                            uv[0].v = 0.0f;
                            uv[1].u = F32(q, 0x98);
                            uv[1].v = 0.0f;
                            uv[2].u = F32(q, 0xA0);
                            uv[2].v = d / F32(prm, 0x168);
                            uv[3].u = F32(q, 0x98);
                            uv[3].v = d / F32(prm, 0x168);
                            break;
                        case 0:
                            uv[0].u = F32(q, 0xA0);
                            uv[0].v = 0.0f;
                            uv[1].u = F32(q, 0x98);
                            uv[1].v = 0.0f;
                            uv[2].u = F32(q, 0xA0);
                            uv[2].v = 1.0f / (float)U32(prm, 0x244);
                            uv[3].u = F32(q, 0x98);
                            uv[3].v = 1.0f / (float)U32(prm, 0x244);
                            break;
                        }
                        q = PTR(self, 0x30) + off;
                        if (F32(q, 0x9C) > F32(q, 0xA4)) {
                            uv[2].v *= -1.0f;
                            uv[3].v *= -1.0f;
                        }
                        unsigned short nq = U16(PART(TRAIL(p)[k].pidx), 6);
                        if (nq != 0xFFFF) {
                            char* r = PART(nq);
                            uv[0].v += F32(r, 0xA4);
                            uv[1].v += F32(r, 0xA4);
                            uv[2].v += F32(r, 0xA4);
                            uv[3].v += F32(r, 0xA4);
                        }
                        F32(PTR(self, 0x30) + off, 0x9C) = uv[0].v;
                        F32(PTR(self, 0x30) + off, 0xA4) = uv[2].v;
                        U32(PTR(self, 0x30) + off, 0x14C) = 1;
                    }
                } else {
                    switch ((long)U32(prm, 0x170)) {
                    case 1: {
                        float e = acc + d;
                        uv[0].u = F32(p, 0xA0);
                        uv[0].v = 1.0f + (acc - F32(p, 0x138)) / F32(prm, 0x168);
                        uv[1].u = F32(p, 0x98);
                        uv[1].v = 1.0f + (acc - F32(p, 0x138)) / F32(prm, 0x168);
                        uv[2].u = F32(p, 0xA0);
                        uv[2].v = 1.0f + (e - F32(p, 0x138)) / F32(prm, 0x168);
                        uv[3].u = F32(p, 0x98);
                        uv[3].v = 1.0f + (e - F32(p, 0x138)) / F32(prm, 0x168);
                        break;
                    }
                    case 0: {
                        float e = acc + d;
                        uv[0].u = F32(p, 0xA0);
                        uv[0].v = acc / F32(p, 0x138);
                        uv[1].u = F32(p, 0x98);
                        uv[1].v = acc / F32(p, 0x138);
                        uv[2].u = F32(p, 0xA0);
                        uv[2].v = e / F32(p, 0x138);
                        uv[3].u = F32(p, 0x98);
                        uv[3].v = e / F32(p, 0x138);
                        break;
                    }
                    }
                    if (F32(p, 0x9C) > F32(p, 0xA4)) {
                        uv[0].v = 1.0f - uv[0].v;
                        uv[1].v = 1.0f - uv[1].v;
                        uv[2].v = 1.0f - uv[2].v;
                        uv[3].v = 1.0f - uv[3].v;
                    }
                }
            } else {
                uv[0].u = 1.0f;
                uv[0].v = 0.0f;
                uv[1].u = 0.0f;
                uv[1].v = 0.0f;
                uv[2].u = 1.0f;
                uv[2].v = 0.0f;
                uv[3].u = 0.0f;
                uv[3].v = 0.0f;
            }
            pos[0] = s0->pos;
            pos[1] = s0->pos;
            pos[2] = s1->pos;
            pos[3] = s1->pos;
            if (F32(self->params2C, 0x1C8) != 0.0f) {
                MTH_Vec3Add(&pos[0], &pos[0], &toCam);
                MTH_Vec3Add(&pos[1], &pos[1], &toCam);
                MTH_Vec3Add(&pos[2], &pos[2], &toCam);
                MTH_Vec3Add(&pos[3], &pos[3], &toCam);
            }
            fn_80010CE0(&pos[0], &pos[0], &up0);
            fn_80010CE0(&pos[2], &pos[2], &up1);
            MTH_Vec3Add(&pos[1], &pos[1], &up0);
            MTH_Vec3Add(&pos[3], &pos[3], &up1);
            if ((long)U32(self->params2C, 0x58) == 26) {
                for (long m = 0; m < 4; m++) {
                    MTH_tt_Vector3* v = &pos[m];
                    MTH_Matrix44Vec3Transform(v, fn_802A2B1C(lbl_8054E178 + 0x5DC), v);
                    MTH_Vec3Add(v, v, fn_802A2B20(lbl_8054E178 + 0x5DC));
                }
            }
            prm = self->params2C;
            unsigned long rgb0, rgb1, a0, a1;
            if (U32(prm, 0x288) != 0) {
                rgb0 = U32(p, 0x88) & 0xFFFFFF00;
                rgb1 = rgb0;
            } else {
                rgb0 = s0->color & 0xFFFFFF00;
                rgb1 = s1->color & 0xFFFFFF00;
            }
            if (U32(prm, 0x28C) != 0) {
                a0 = U32(p, 0x88) & 0xFF;
                a1 = a0;
            } else {
                a0 = s0->color & 0xFF;
                a1 = s1->color & 0xFF;
            }
            switch (U16(prm, 0x154)) {
            case 1:
                if (F32(p, 0x138) > 0.001f) {
                    rgb0 = ABGR_u32_Interpol2Colors(U32(prm, 0x280) & 0xFFFFFF00, rgb0, acc / F32(p, 0x138));
                    rgb1 = ABGR_u32_Interpol2Colors(U32(self->params2C, 0x280) & 0xFFFFFF00, rgb1, (acc + d) / F32(p, 0x138));
                }
                break;
            case 2:
                if (F32(p, 0x138) > 0.001f) {
                    rgb0 = ABGR_u32_Interpol2Colors(U32(prm, 0x280) & 0xFFFFFF00, rgb0, 1.0f - acc / F32(p, 0x138));
                    rgb1 = ABGR_u32_Interpol2Colors(U32(self->params2C, 0x280) & 0xFFFFFF00, rgb1, 1.0f - (acc + d) / F32(p, 0x138));
                }
                break;
            }
            prm = self->params2C;
            switch (U16(prm, 0x156)) {
            case 1:
                if (F32(p, 0x138) > 0.001f) {
                    a0 = ABGR_u32_Interpol2Colors(U32(prm, 0x280) & 0xFF, a0, acc / F32(p, 0x138));
                    a1 = ABGR_u32_Interpol2Colors(U32(self->params2C, 0x280) & 0xFF, a1, (acc + d) / F32(p, 0x138));
                }
                break;
            case 2:
                if (F32(p, 0x138) > 0.001f) {
                    a0 = ABGR_u32_Interpol2Colors(U32(prm, 0x280) & 0xFF, a0, 1.0f - acc / F32(p, 0x138));
                    a1 = ABGR_u32_Interpol2Colors(U32(self->params2C, 0x280) & 0xFF, a1, 1.0f - (acc + d) / F32(p, 0x138));
                }
                break;
            }
            unsigned long c0 = rgb0 | a0;
            acc += d;
            unsigned long c1 = rgb1 | a1;
            MTH_tt_Vector3* vp = (MTH_tt_Vector3*)(vd.p0 + vtx * 12);
            MTH_tt_Vector3* np = (MTH_tt_Vector3*)(vd.pC + vtx * 12);
            K3D_geometric_tt_UV_* tp = (K3D_geometric_tt_UV_*)(vd.p4 + vtx * 8);
            unsigned long* cp = (unsigned long*)(vd.p8 + vtx * 4);
            VCOPY(&vp[0], &pos[0]);
            tp[0] = uv[0];
            cp[0] = c0;
            VCOPY(&np[0], &nrm[0]);
            VCOPY(&vp[1], &pos[1]);
            tp[1] = uv[1];
            cp[1] = c0;
            VCOPY(&np[1], &nrm[1]);
            VCOPY(&vp[2], &pos[2]);
            tp[2] = uv[2];
            cp[2] = c1;
            VCOPY(&np[2], &nrm[2]);
            VCOPY(&vp[3], &pos[3]);
            tp[3] = uv[3];
            cp[3] = c1;
            VCOPY(&np[3], &nrm[3]);
            vtx = vtx + 2;
            segs++;
            k = (k + 1) % U32(self->params2C, 0x14C);
        }
        if (segs != 0) {
            vtx += 2;
            ibase = ibase + 2;
        }
        if (U32(self->params2C, 0x158) == 2) break;
        F32(p, 0x138) = acc;
        idx = U16(p, 6);
    }
    fn_8029CBD8(self, &lbl_804C1F9C);
}


// Build the geometry of the visible particles and upload them through the root's render vtable slot.
int K3D_PARticule_Elem::SetPARticuleGeometry(K3D_VisualInstance* vi) {
    unsigned long z = 0;
    ROOT_U32(0x434) = z;
    ROOT_U32(0x444) = z;
    ROOT_U32(0x438) = z;
    ROOT_U32(0x448) = z;
    ROOT_U32(0x43C) = z;
    ROOT_U32(0x44C) = z;
    ROOT_U32(0x45C) = z;
    ROOT_U32(0x460) = z;
    ROOT_U32(0x464) = z;
    ((K3D*)lbl_8054E178)->DrawCurrentMaskOr(0x800);
    if (U32(params2C, 0x244) != w5C) {
        w60 = z;
        w64 = z;
        return 0;
    }
    SetParams();
    if (w74 != 0) {
        fn_8029F470(this);
    } else {
        unsigned long fl = U32(params2C, 0x240);
        if ((fl & 0x200000) && U32(params2C, 0x294) != 0) {
            FillParticuleVertexBufferBLD(1);
        } else if (fl & 0x800000) {
            FillParticuleVertexBufferLight(1);
        } else {
            fn_8029D4B4(this, 1);
        }
    }
    if (buf0 == 0) return 0;
    void* tmp = buf0;
    ROOT_U32(0x19E5C) = U32(vi, 0x148);
    if (w74 != 0) {
        ((K3D*)lbl_8054E178)->vf51(U32(vi, 0x148), vb4, &tmp, 1);
    } else {
        ((K3D*)lbl_8054E178)->vf51(U32(vi, 0x148), ROOT_PTR(0xF4), &tmp, 1);
    }
    return 1;
}

// ----------------------------------------------------------------------------------------------------------------
// K3D_geometric_Octree (0x802A0F2C..): bounding box +0x00..+0x14, u16 count +0x18, u16 +0x1A, node array +0x1C.
// Node (12 bytes): +0x06 u16 flags, +0x08 pointer to a block whose +0x04 word is a second pointer.
struct K3D_geometric_Octree_Node { unsigned char mn[3]; unsigned char mx[3]; unsigned short flags6; char* p8; };

extern float lbl_8054FA40;
extern float lbl_8054F078;
extern float lbl_8054F1B0;
extern "C" double floor(double x);
extern "C" double ceil(double x);
extern char lbl_804A807C[0x480];
extern "C" void fn_800403C4(void* heap, void* p);
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }   // K3D heap free

extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
class K3D_geometric_Octree {
public:
    K3D_geometric_Octree();
    ~K3D_geometric_Octree();
    unsigned short GetNumElements(unsigned short i);
    void LoadFromBuffer(unsigned char** pp, unsigned short n);
    void Build(unsigned long freeOld, unsigned long npts, MTH_tt_Vector3* pts, unsigned long nelem, struct K3D_geometric_tt_ElementIT_* elems);
    void BuildMin(unsigned short i, MTH_tt_Vector3 v);
    void BuildMax(unsigned short i, MTH_tt_Vector3 v);
    void recursiveSubdivide(unsigned short i, MTH_tt_Vector3* pts, struct K3D_geometric_tt_ElementIT_* elems, unsigned short* out);
    unsigned long SubdivideNode(unsigned short i, MTH_tt_Vector3* pts, struct K3D_geometric_tt_ElementIT_* elems, unsigned short* out);
    // Node byte box -> world corner: (bmax * q + bmin * (255 - q)) / 255 per axis. Inlined into SubdivideNode, where
    // the result is a stack temporary that is copied into the named local.
    inline __attribute__((always_inline)) MTH_tt_Vector3 DequantMax(unsigned short i) {
        MTH_tt_Vector3 r;
        r.x = (bmax[0] * nodes[i].mx[0]) / 255.0f + (bmin[0] * (255 - nodes[i].mx[0])) / 255.0f;
        r.y = (bmax[1] * nodes[i].mx[1]) / 255.0f + (bmin[1] * (255 - nodes[i].mx[1])) / 255.0f;
        r.z = (bmax[2] * nodes[i].mx[2]) / 255.0f + (bmin[2] * (255 - nodes[i].mx[2])) / 255.0f;
        return r;
    }
    inline __attribute__((always_inline)) MTH_tt_Vector3 DequantMin(unsigned short i) {
        MTH_tt_Vector3 r;
        r.x = (bmax[0] * nodes[i].mn[0]) / 255.0f + (bmin[0] * (255 - nodes[i].mn[0])) / 255.0f;
        r.y = (bmax[1] * nodes[i].mn[1]) / 255.0f + (bmin[1] * (255 - nodes[i].mn[1])) / 255.0f;
        r.z = (bmax[2] * nodes[i].mn[2]) / 255.0f + (bmin[2] * (255 - nodes[i].mn[2])) / 255.0f;
        return r;
    }
    // Minimal cell size: box extent * 0.00824, clamped to 1.3 / 1.3 / 2.0.
    inline __attribute__((always_inline)) MTH_tt_Vector3 MinCell() {
        MTH_tt_Vector3 ext;
        fn_80010CE0(&ext, (MTH_tt_Vector3*)bmax, (MTH_tt_Vector3*)bmin);
        fn_80015FD4(&ext, &ext, 0.008235293f);
        if (1.3f > ext.x) ext.x = 1.3f;
        if (1.3f > ext.y) ext.y = 1.3f;
        if (2.0f > ext.z) ext.z = 2.0f;
        return ext;
    }
    float bmin[3];                       // +0x00
    float bmax[3];                       // +0x0C
    unsigned short count;                // +0x18
    unsigned short w1A;                  // +0x1A
    K3D_geometric_Octree_Node* nodes;    // +0x1C
};

K3D_geometric_Octree::K3D_geometric_Octree() {
    count = 0;
    w1A = 0;
    nodes = 0;
    bmin[0] = 0.0f;
    bmin[1] = 0.0f;
    bmin[2] = 0.0f;
    bmax[0] = 0.0f;
    bmax[1] = 0.0f;
    bmax[2] = 0.0f;
}

K3D_geometric_Octree::~K3D_geometric_Octree() {
}

struct K3D_geometric_Tri { unsigned short v[3]; char pad[6]; };   // 12-byte triangle: vertex indices
struct K3D_geometric_tt_ElementIT_ { unsigned long w0; unsigned long w4; K3D_geometric_Tri* tris; char pad[0xC]; };   // 0x18-byte element record: triangle count, triangles (6 u16: v0 v1 v2 ...)
extern "C" void fn_802A14F4(K3D_geometric_Octree* self);
struct K3D_geometric_Rec8 { unsigned short idx; unsigned short cnt; unsigned short* list; };   // 8-byte node record

extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);

// NONMATCHING: 95.3% callee-saved registers of this/npts/pts/nelem/elems assigned in another order (logic verified)
// Build the octree over npts points (only when npts >= 30) with nelem element records.
void K3D_geometric_Octree::Build(unsigned long freeOld, unsigned long npts, MTH_tt_Vector3* pts, unsigned long nelem, struct K3D_geometric_tt_ElementIT_* elems) {
    unsigned short* out;
    unsigned short* tmp;
    K3D_geometric_Octree_Node* root;
    K3D_geometric_tt_ElementIT_* el;
    K3D_geometric_Rec8* rec;
    if (freeOld != 0) fn_802A14F4(this);
    if (npts < 0x1E) return;
    VCOPY((MTH_tt_Vector3*)bmin, pts);
    VCOPY((MTH_tt_Vector3*)bmax, pts);
    for (unsigned long i = 0; i < npts; i++) {
        MTH_tt_Vector3 v = pts[i];
        if (v.x < bmin[0]) bmin[0] = v.x;
        if (v.y < bmin[1]) bmin[1] = v.y;
        if (v.z < bmin[2]) bmin[2] = v.z;
        if (v.x > bmax[0]) bmax[0] = v.x;
        if (v.y > bmax[1]) bmax[1] = v.y;
        if (v.z > bmax[2]) bmax[2] = v.z;
    }
    MTH_tt_Vector3 ext;
    fn_80010CE0(&ext, (MTH_tt_Vector3*)bmax, (MTH_tt_Vector3*)bmin);
    count = 0;
    nodes = 0;
    if (ext.x < 2.0f && ext.y < 2.0f && ext.z < 2.0f) return;
    fn_80015FD4(&ext, &ext, 0.00001f);
    fn_80010CE0((MTH_tt_Vector3*)bmin, (MTH_tt_Vector3*)bmin, &ext);
    {
        register float* d = bmax;
        register MTH_tt_Vector3* e = &ext;
        register float x, z, y;
        asm {
            psq_l x, 0(d), 0, 0
            psq_l y, 0(e), 0, 0
            psq_l z, 8(d), 1, 0
            ps_add x, x, y
            psq_st x, 0(d), 0, 0
            psq_l x, 8(e), 1, 0
            ps_add x, z, x
            psq_st x, 8(d), 1, 0
        }
    }
    root = (K3D_geometric_Octree_Node*)fn_8001CBD8(lbl_804A807C, 0x120);
    w1A = 0x18;
    nodes = root;
    BuildMin(0, *(MTH_tt_Vector3*)bmin);
    BuildMax(0, *(MTH_tt_Vector3*)bmax);
    root->flags6 = nelem * 4;
    root->p8 = (char*)fn_8001CBD8(lbl_804A807C, nelem * 8);
    rec = (K3D_geometric_Rec8*)root->p8;
    unsigned long sum = 0;
    K3D_geometric_tt_ElementIT_* es = elems;
    for (unsigned long j = 0; j < nelem; j++) {
        sum += es->w0;
        es++;
    }
    tmp = 0;
    if (nelem != 0) tmp = (unsigned short*)fn_8001CBD8(lbl_804A807C, sum * 2);
    el = elems;
    for (unsigned long i = 0; i < nelem; i++) {
        rec->idx = i;
        rec->cnt = el->w0;
        if (el->w0 != 0) {
            rec->list = tmp;
            tmp += el->w0;
            for (unsigned long k = 0; k < el->w0; k++) rec->list[k] = k;
        } else {
            rec->list = 0;
        }
        el++;
        rec++;
    }
    count++;
    out = (unsigned short*)fn_80040290(lbl_804A807C, 0x1FFFE);
    recursiveSubdivide(0, pts, elems, out);
    fn_80040488(lbl_804A807C, out);
}

// Quantise a point against the box into the three min bytes of node i (255 * (v - min) / (max - min), floored).
void K3D_geometric_Octree::BuildMin(unsigned short i, const MTH_tt_Vector3 v) {
    float f;
    f = floor(255.0f * ((v.x - bmin[0]) / (bmax[0] - bmin[0])));
    nodes[i].mn[0] = f;
    f = floor(255.0f * ((v.y - bmin[1]) / (bmax[1] - bmin[1])));
    nodes[i].mn[1] = f;
    f = floor(255.0f * ((v.z - bmin[2]) / (bmax[2] - bmin[2])));
    nodes[i].mn[2] = f;
}

// Same as BuildMin for the three max bytes of node i (ceiled).
void K3D_geometric_Octree::BuildMax(unsigned short i, const MTH_tt_Vector3 v) {
    float f;
    f = ceil(255.0f * ((v.x - bmin[0]) / (bmax[0] - bmin[0])));
    nodes[i].mx[0] = f;
    f = ceil(255.0f * ((v.y - bmin[1]) / (bmax[1] - bmin[1])));
    nodes[i].mx[1] = f;
    f = ceil(255.0f * ((v.z - bmin[2]) / (bmax[2] - bmin[2])));
    nodes[i].mx[2] = f;
}

// Free all node blocks, the node array and reset the count (R4 name: K3D_geometric_Octree::Free()).
extern "C" void fn_802A14F4(K3D_geometric_Octree* self) {
    unsigned short i = 0;
    while (i < self->count) {
        if (self->GetNumElements(i) != 0) {
            char* q = *(char**)((char*)self->nodes[i].p8 + 4);
            if (q != 0) fn_800403C4(lbl_804A807C, q);
        }
        if (self->nodes[i].p8 != 0) fn_800403C4(lbl_804A807C, self->nodes[i].p8);
        i++;
    }
    if (self->nodes != 0) fn_800403C4(lbl_804A807C, self->nodes);
    self->count = 0;
    self->nodes = 0;
}

// Number of elements of node i: 0 unless the low 2 bits of the flags are 0, then flags >> 2.
unsigned short K3D_geometric_Octree::GetNumElements(unsigned short i) {
    unsigned short w = nodes[i].flags6;
    return (w & 3) == 0 ? (w >> 2) : 0;
}

// Split node i while it holds more than 30 elements (sum of the per-element u16 at +2): subdivide it and recurse
// into its children (first child index in the flags word >> 2).
void K3D_geometric_Octree::recursiveSubdivide(unsigned short i, MTH_tt_Vector3* pts, struct K3D_geometric_tt_ElementIT_* elems, unsigned short* out) {
    unsigned long sum = 0;
    unsigned short k = 0;
    while (k < GetNumElements(i)) {
        sum += *(unsigned short*)((char*)nodes[i].p8 + k * 8 + 2);
        k++;
    }
    if (sum > 0x1E) {
        unsigned short j;
        unsigned long cnt;
        cnt = SubdivideNode(i, pts, elems, out);
        for (j = 0; j < (unsigned short)cnt; j++) {
            recursiveSubdivide((unsigned short)(j + (unsigned short)(nodes[i].flags6 >> 2)), pts, elems, out);
        }
    }
}

extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);     // K3D heap realloc
extern "C" void* memset(void* p, int c, unsigned long n);
long INT_b_TriangleAABBox(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* mn, MTH_tt_Vector3* mx);

// Split node i into 2, 4 or 8 children along the axes whose extent is clearly the longest (> 1.5x another axis and
// larger than the minimal cell size = box extent * 0.00824, clamped to 1.3 / 1.3 / 2.0). Each child gets the
// triangles of the parent's elements that touch its box (INT_b_TriangleAABBox), its box is shrunk to those
// triangles and quantised (BuildMin/BuildMax), and the parent keeps (first child << 2) | split code in its flags.
unsigned long K3D_geometric_Octree::SubdivideNode(unsigned short i, MTH_tt_Vector3* pts, K3D_geometric_tt_ElementIT_* elems, unsigned short* out) {
    MTH_tt_Vector3 nmax = DequantMax(i);
    MTH_tt_Vector3 nmin = DequantMin(i);
    MTH_tt_Vector3 minSize = MinCell();
    MTH_tt_Vector3 size;
    fn_80010CE0(&size, &nmax, &nmin);
    long axes = 0;
    if (size.z > 1.5f * size.x || size.z > 1.5f * size.y) axes = size.z > minSize.z;
    if (size.y > 1.5f * size.x || size.y > 1.5f * size.z) axes |= (size.y > minSize.y) ? 2 : 0;
    if (size.x > 1.5f * size.y || size.x > 1.5 * size.z) axes |= (size.x > minSize.x) ? 4 : 0;
    if (axes == 0) {
        axes |= size.z > minSize.z;
        axes |= (size.y > minSize.y) ? 2 : 0;
        axes |= (size.x > minSize.x) ? 4 : 0;
    }
    unsigned long n;
    switch (axes) {
    case 7:
        n = 8;
        break;
    case 3:
    case 5:
    case 6:
        n = 4;
        break;
    case 1:
    case 2:
    case 4:
        n = 2;
        break;
    case 0:
        return 0;
    default:
        n = 8;
        break;
    }
    fn_80015FD4(&size, &size, 0.5f);
    if ((long)(count + n) > (long)w1A) {
        w1A = count + 0x18;
        nodes = (K3D_geometric_Octree_Node*)fn_800404E8(lbl_804A807C, nodes, w1A * 12);
    }
    long child;
    unsigned short first = count;
    unsigned short numEl = GetNumElements(i);
    for (unsigned short k = 0; k < n; k++) {
        MTH_tt_Vector3 lo;
        MTH_tt_Vector3 hi;
        long bit = 1;
        child = first + k;
        K3D_geometric_Octree_Node* c = &nodes[child];
        if (axes & 1) {
            lo.z = (k & 1) ? nmin.z : nmin.z + size.z;
            hi.z = (k & 1) ? nmax.z - size.z : nmax.z;
            bit = 2;
        } else {
            lo.z = nmin.z;
            hi.z = nmax.z;
        }
        if (axes & 2) {
            lo.y = (k & bit) ? nmin.y : nmin.y + size.y;
            hi.y = (k & bit) ? nmax.y - size.y : nmax.y;
            bit *= 2;
        } else {
            lo.y = nmin.y;
            hi.y = nmax.y;
        }
        if (axes & 4) {
            lo.x = (k & bit) ? nmin.x : nmin.x + size.x;
            hi.x = (k & bit) ? nmax.x - size.x : nmax.x;
        } else {
            lo.x = nmin.x;
            hi.x = nmax.x;
        }
        c->p8 = (char*)fn_8001CBD8(lbl_804A807C, (unsigned short)numEl * 8);
        memset(c->p8, 0, (unsigned short)numEl * 8);
        unsigned short e;
        unsigned short cnt;
        unsigned short j;
        unsigned long total;
        MTH_tt_Vector3* v0;
        MTH_tt_Vector3* v1;
        MTH_tt_Vector3* v2;
        unsigned short empty;
        K3D_geometric_Rec8* rec;
        unsigned short kept;
        unsigned short m;
        unsigned short nk;
        unsigned short* buf;
        total = 0;
        empty = 0;
        kept = 0;
        MTH_tt_Vector3 bbMin = nmax;
        MTH_tt_Vector3 bbMax = nmin;
        for (e = 0; e < (unsigned short)numEl; e++) {
            rec = (K3D_geometric_Rec8*)c->p8 + kept;
            cnt = 0;
            rec->idx = ((K3D_geometric_Rec8*)nodes[i].p8)[e].idx;
            rec->cnt = 0;
            for (j = 0; j < ((K3D_geometric_Rec8*)nodes[i].p8)[e].cnt; j++) {
                K3D_geometric_Tri* tri = &elems[rec->idx].tris[((K3D_geometric_Rec8*)nodes[i].p8)[e].list[j]];
                v0 = &pts[tri->v[0]];
                v1 = &pts[tri->v[1]];
                v2 = &pts[tri->v[2]];
                if (INT_b_TriangleAABBox(v0, v1, v2, &lo, &hi)) {
                    out[cnt++] = ((K3D_geometric_Rec8*)nodes[i].p8)[e].list[j];
                    if (v0->x < bbMin.x) bbMin.x = v0->x;
                    if (v0->y < bbMin.y) bbMin.y = v0->y;
                    if (v0->z < bbMin.z) bbMin.z = v0->z;
                    if (v1->x < bbMin.x) bbMin.x = v1->x;
                    if (v1->y < bbMin.y) bbMin.y = v1->y;
                    if (v1->z < bbMin.z) bbMin.z = v1->z;
                    if (v2->x < bbMin.x) bbMin.x = v2->x;
                    if (v2->y < bbMin.y) bbMin.y = v2->y;
                    if (v2->z < bbMin.z) bbMin.z = v2->z;
                    if (v0->x > bbMax.x) bbMax.x = v0->x;
                    if (v0->y > bbMax.y) bbMax.y = v0->y;
                    if (v0->z > bbMax.z) bbMax.z = v0->z;
                    if (v1->x > bbMax.x) bbMax.x = v1->x;
                    if (v1->y > bbMax.y) bbMax.y = v1->y;
                    if (v1->z > bbMax.z) bbMax.z = v1->z;
                    if (v2->x > bbMax.x) bbMax.x = v2->x;
                    if (v2->y > bbMax.y) bbMax.y = v2->y;
                    if (v2->z > bbMax.z) bbMax.z = v2->z;
                }
            }
            if (cnt != 0) {
                rec->cnt = cnt;
                rec->list = (unsigned short*)fn_80040290(lbl_804A807C, cnt * 2);
                total += cnt;
                memcpy(rec->list, out, cnt * 2);
                kept++;
            } else {
                empty++;
            }
        }
        nk = numEl - empty;
        if (total != 0) {
            buf = (unsigned short*)fn_8001CBD8(lbl_804A807C, total * 2);
            for (m = 0; m < nk; m++) {
                K3D_geometric_Rec8* r = (K3D_geometric_Rec8*)c->p8 + m;
                memcpy(buf, r->list, r->cnt * 2);
                fn_80040488(lbl_804A807C, r->list);
                r->list = buf;
                buf += r->cnt;
            }
        }
        if (empty != 0) {
            if (nk == 0) {
                fn_800403C4(lbl_804A807C, c->p8);
                c->p8 = 0;
            } else {
                c->p8 = (char*)fn_800404E8(lbl_804A807C, c->p8, nk * 8);
            }
        }
        c->flags6 = nk * 4;
        if (bbMin.x > lo.x) lo.x = bbMin.x;
        if (bbMin.y > lo.y) lo.y = bbMin.y;
        if (bbMin.z > lo.z) lo.z = bbMin.z;
        if (bbMax.x < hi.x) hi.x = bbMax.x;
        if (bbMax.y < hi.y) hi.y = bbMax.y;
        if (bbMax.z < hi.z) hi.z = bbMax.z;
        BuildMin(child, lo);
        BuildMax(child, hi);
        if (nodes[i].mn[0] > nodes[first + k].mn[0]) nodes[first + k].mn[0] = nodes[i].mn[0];
        if (nodes[i].mn[1] > nodes[first + k].mn[1]) nodes[first + k].mn[1] = nodes[i].mn[1];
        if (nodes[i].mn[2] > nodes[first + k].mn[2]) nodes[first + k].mn[2] = nodes[i].mn[2];
        if (nodes[i].mx[0] < nodes[first + k].mx[0]) nodes[first + k].mx[0] = nodes[i].mx[0];
        if (nodes[i].mx[1] < nodes[first + k].mx[1]) nodes[first + k].mx[1] = nodes[i].mx[1];
        if (nodes[i].mx[2] < nodes[first + k].mx[2]) nodes[first + k].mx[2] = nodes[i].mx[2];
    }
    count = count + n;
    if ((unsigned short)numEl != 0 && ((K3D_geometric_Rec8*)nodes[i].p8)->list != 0)
        fn_800403C4(lbl_804A807C, ((K3D_geometric_Rec8*)nodes[i].p8)->list);
    if (nodes[i].p8 != 0) fn_800403C4(lbl_804A807C, nodes[i].p8);
    nodes[i].p8 = 0;
    nodes[i].flags6 = (first << 2) | ((n == 8) ? 3 : ((n == 4) + 1));
    return n;
}


extern "C" void fn_8002CE84(void* dst, void* cursor, long kind, long flags);
extern "C" unsigned char fn_8002C964(void* cursor, long kind, long flags);
extern "C" unsigned short fn_8002CC1C(void* cursor, long kind, long flags);

// Read the octree from a stream cursor: bbox, node count n, then per node 6 bytes + u16 flags and its element lists
// (each list read into a temporary block, then all lists of the node packed into one allocation).
void K3D_geometric_Octree::LoadFromBuffer(unsigned char** pp, unsigned short n) {
    unsigned short j;
    unsigned short i;
    unsigned short k;
    count = n;
    w1A = count;
    fn_8002CE84(this, pp, 2, 0);
    fn_8002CE84(bmax, pp, 2, 0);
    if (count != 0) nodes = (K3D_geometric_Octree_Node*)fn_8001CBD8(lbl_804A807C, count * 12);
    else nodes = 0;
    for (i = 0; i < count; i++) {
        nodes[i].mn[0] = fn_8002C964(pp, 2, 0);
        nodes[i].mn[1] = fn_8002C964(pp, 2, 0);
        nodes[i].mn[2] = fn_8002C964(pp, 2, 0);
        nodes[i].mx[0] = fn_8002C964(pp, 2, 0);
        nodes[i].mx[1] = fn_8002C964(pp, 2, 0);
        nodes[i].mx[2] = fn_8002C964(pp, 2, 0);
        nodes[i].flags6 = fn_8002CC1C(pp, 2, 0);
        unsigned short ne = GetNumElements(i);
        if (ne != 0) nodes[i].p8 = (char*)fn_8001CBD8(lbl_804A807C, ne * 8);
        else nodes[i].p8 = 0;
        unsigned long sum = 0;
        for (j = 0; j < ne; j++) {
            ((K3D_geometric_Rec8*)nodes[i].p8)[j].idx = fn_8002CC1C(pp, 2, 0);
            ((K3D_geometric_Rec8*)nodes[i].p8)[j].cnt = fn_8002CC1C(pp, 2, 0);
            sum += ((K3D_geometric_Rec8*)nodes[i].p8)[j].cnt;
            ((K3D_geometric_Rec8*)nodes[i].p8)[j].list = (unsigned short*)fn_80040290(lbl_804A807C, ((K3D_geometric_Rec8*)nodes[i].p8)[j].cnt * 2);
            for (k = 0; k < ((K3D_geometric_Rec8*)nodes[i].p8)[j].cnt; k++)
                ((K3D_geometric_Rec8*)nodes[i].p8)[j].list[k] = fn_8002CC1C(pp, 2, 0);
        }
        unsigned short* buf = (unsigned short*)fn_8001CBD8(lbl_804A807C, sum * 2);
        for (j = 0; j < ne; j++) {
            memcpy(buf, ((K3D_geometric_Rec8*)nodes[i].p8)[j].list, ((K3D_geometric_Rec8*)nodes[i].p8)[j].cnt * 2);
            fn_80040488(lbl_804A807C, ((K3D_geometric_Rec8*)nodes[i].p8)[j].list);
            ((K3D_geometric_Rec8*)nodes[i].p8)[j].list = buf;
            buf += ((K3D_geometric_Rec8*)nodes[i].p8)[j].cnt;
        }
    }
}

// ----------------------------------------------------------------------------------------------------------------
// K3D_BasicCamera (0x802A26F0..): matrices at +0x00 and +0x40, flags word +0x80, floats +0x84 / +0x88.
extern "C" void fn_802A282C(void* m);
extern "C" void fn_802A2880(void* self);
extern "C" void fn_802A2B44(void* self, float f);
extern "C" void fn_80036CC0(void* dst, const void* src);

class K3D_BasicCamera {
public:
    void SetPerspective(unsigned long p);
    void Set(const K3D_BasicCamera* cam);
    char m00[0x40];                      // +0x00
    char m40[0x40];                      // +0x40
    mutable unsigned long flags80;       // +0x80
    float f84;                           // +0x84
    float f88;                           // +0x88
};

extern "C" void fn_802A2770(K3D_BasicCamera* self);

// Constructor body: Reset and return this (R4 name: K3D_BasicCamera::K3D_BasicCamera()).
extern "C" K3D_BasicCamera* fn_802A26F0(K3D_BasicCamera* self) {
    fn_802A2770(self);
    return self;
}

// Deleting destructor: free the block when the delete flag is positive (R4: K3D_BasicCamera::~K3D_BasicCamera()).
extern "C" K3D_BasicCamera* fn_802A2720(K3D_BasicCamera* self, short del) {
    if (self != 0 && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// Reset to the default perspective camera (R4: K3D_BasicCamera::Reset()).
extern "C" void fn_802A2770(K3D_BasicCamera* self) {
    fn_802A282C(self);
    fn_802A282C(self->m40);
    self->flags80 = 1;
    self->f84 = 1.2f;
    self->f88 = 1.0f;
    self->SetPerspective(1);
}

// The flags word is `mutable`: a load of a mutable member through a const pointer may not move above the f88 store.
// Copy the camera state from another camera (R4: K3D_BasicCamera::Set(const K3D_BasicCamera*)).
void K3D_BasicCamera::Set(const K3D_BasicCamera* cam) {
    fn_80036CC0(this, cam);
    fn_802A2880(this);
    fn_802A2B44(this, cam->f84);
    f88 = cam->f88;
    SetPerspective(cam->flags80 & 1);
}
