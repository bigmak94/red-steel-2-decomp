// PAR after-loading pass, marching-cubes tables and CMetaballs (metaball particle field), engine 0x800C7ED8-0x800C9BDC
// (packet D0511). PAR layout used here: +0x20 subsystem count, +0x24 subsystem table (void**), +0x22C flag word.
// PAR_subsystem layout: +0x214 pointer to a PAR_Sub214 record (+0x240 flags, +0x264 grid size, +0x268/+0x26C floats).
// CMetaballs: +0x00/+0x04 floats (size), +0x08 count, +0x28C..+0x2B8 grid arrays (heap lbl_804A807C).
#include "LyN/lyn.h"

struct MTH_tt_Box;
struct MTH_tt_TrMatrix;
void MTH_TransformBox(const MTH_tt_Box* a, MTH_tt_Box* b, const MTH_tt_TrMatrix* c);

extern char lbl_804A807C[0x480];        // K3D heap (fn_8001CBD8 = alloc, fn_800403C4 = free)
extern unsigned char lbl_804AEDB0[0x100];  // marching-cubes case table (filled by BuildTables)
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* __construct_new_array(void* block, void* ctor, void* dtor, unsigned long size, unsigned long n);
extern "C" void* fn_8006D108(void* a, long b, long c);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

class PAR;
unsigned long ABGR_u32_Interpol2Colors(unsigned long a, unsigned long b, float t);
extern "C" double sqrt(double x);
struct PAR_Sub214 {
    char p000[0x240];
    unsigned long f240;                 // +0x240 flags (bit 0x20 cleared on load)
    char p244[0x24C - 0x244];
    void* p24C;                         // +0x24C material record (u16 id at +0)
    char p250[0x264 - 0x250];
    long n264;                          // +0x264 grid size (clamped to 8..0x80)
    float f268;                         // +0x268
    float f26C;                         // +0x26C
};

class PAR_subsystem {
public:
    void AfterLoading(PAR* p);
    void InitVisualInstance();
    void ApplyAlways();
    long Update();                      // returns the live particle count
    void BigGenerate();
    void GenerateFast();
    void BigGenerateFast();
    void SetVBRenderParticule();
    void SetVBRenderTrace();
    void RenderMeta();
    char p000[0x1D8];
    long f1D8;                          // +0x1D8 (non-zero: applies always)
    char p1DC[0x214 - 0x1DC];
    PAR_Sub214* p214;                   // +0x214
};

class PAR {
public:
    void InitVisualInstance();
    void ComputeGlobalBV();
    void ApplyAlways();
    void Update();
    char p000[0x20];
    unsigned long count;                // +0x20
    PAR_subsystem** table;              // +0x24
    char p028[0x228 - 0x28];
    long f228;                          // +0x228
    long f22C;                          // +0x22C
    char p230[0x234 - 0x230];
    long f234;                          // +0x234 (bounds dirty flag)
    char p238[0x18];
};

struct K3D_tt_DumObj_;
class K3D_geometric {
public:
    void* pt_GetVertexNormals();
    void SynchroniseITindex();
};
class K3D {
public:
    void DO_NeedGeom(K3D_tt_DumObj_* dum, unsigned long a, unsigned long b, unsigned long c);
    void DO_NeedElem(K3D_tt_DumObj_* dum, unsigned long a, unsigned long b);
};
extern void* lbl_8054E178;              // K3D render root
extern "C" void* fn_8028259C(void* k3d);
extern "C" void fn_802825BC(void* k3d, void* x);
extern "C" void fn_80280074(void* k3d, long x);
extern "C" float fn_80016250(float x);
extern "C" void fn_8019E704(void* self, void* tr);           // PAR_subsystem::Generate (tr 0 = no transform)
extern "C" unsigned long fn_8019D6C4(PAR_subsystem* self);  // PAR_subsystem::UpdateFast
extern "C" void fn_801A4B1C(PAR_subsystem* s);
extern "C" void* fn_8006D108(void* a, long b, long c);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixVertex3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* mat, const MTH_tt_Vector3* in);

class CMarchingCubes {
public:
    static void BuildTables();
    static float m_CubeVertices[8][3];
    static signed char m_CubeEdges[12][2];
    static signed char m_CubeTriangles[256][16];
};

struct SVertex {                        // 0x24 bytes: position, normal, uv, colour
    float px, py, pz;
    float nx, ny, nz;
    float u, v;
    unsigned long col;
};

class CMetaballs {
public:
    void Create();
    void Reinit();
    void Render();
    void SetGridSize(long n);
    float ComputeEnergy(float x, float y, float z);
    void ComputeNormal(SVertex* v);
    float ComputeGridPointEnergy(long x, long y, long z);
    long ComputeGridVoxel(long x, long y, long z);
    long ConvertWorldCoordinateToGridPoint(float v);
    long IsGridVoxelComputed(long x, long y, long z);
    void SetGridPointComputed(long x, long y, long z);
    void AddNeighborsToList(long value, long x, long y, long z);
    void AddNeighbor(long x, long y, long z);
    void Draw();
    float ConvertGridPointToWorldCoordinate(long x) { return (float)x * this->r29C - 1.0f; }

    float f00;                          // +0x00 (100.0f at construction)
    float f04;                          // +0x04 (0.0f at construction)
    unsigned long n08;                  // +0x08 metaball element count
    char p0C[0x28C - 0x0C];
    long n28C;                          // +0x28C neighbor list count
    long n290;                          // +0x290 neighbor list capacity (0x20, doubled on growth)
    void* p294;                         // +0x294 neighbor list (12-byte entries: x, y, z)
    long n298;                          // +0x298 grid size N
    float r29C;                         // +0x29C radius
    void* p2A0;                         // +0x2A0 (N+1)^3 words
    void* p2A4;                         // +0x2A4 (N+1)^3 bytes
    void* p2A8;                         // +0x2A8 N^3 words
    long n2AC;                          // +0x2AC vertex count
    long n2B0;                          // +0x2B0 index count
    SVertex* p2B4;                      // +0x2B4 vertex buffer (3000 x 0x24)
    unsigned short* p2B8;               // +0x2B8 index buffer (3000 shorts)
    PAR_subsystem* owner;               // +0x2BC
};

// ---- 0x800C7ED8: PAR::AfterLoading(), the subsystems' AfterLoading, then flags cleared on the record
extern "C" void fn_800C7ED8(PAR* self) {
    unsigned long i;
    for (i = 0; i < self->count; i++) {
        PAR_subsystem* sub = self->table[i];
        if (sub != 0) {
            sub->AfterLoading(self);
            if (self->f22C == 1) {
                PAR_Sub214* r = sub->p214;
                if (r != 0) {
                    r->f240 &= 0xFFFFFFDF;
                }
            }
        }
    }
    self->InitVisualInstance();
}

// ---- 0x800C7F68: CMarchingCubes::BuildTables(): per-case neighbour mask (256 entries: which of the six faces the surface crosses)
void CMarchingCubes::BuildTables() {
    for (unsigned long i = 0; i < 0x100; i++) {
        signed char r5 = 0;
        if ((i & 0x66) != 0 && (i & 0x66) != 0x66) {
            r5 |= 1;
        }
        if ((i & 0x99) != 0 && (i & 0x99) != 0x99) {
            r5 = (signed char)(r5 | 2);
        }
        if ((i & 0xF0) != 0 && (i & 0xF0) != 0xF0) {
            r5 = (signed char)(r5 | 4);
        }
        if ((i & 0x0F) != 0 && (i & 0x0F) != 0x0F) {
            r5 = (signed char)(r5 | 8);
        }
        if ((i & 0xCC) != 0 && (i & 0xCC) != 0xCC) {
            r5 = (signed char)(r5 | 0x10);
        }
        if ((i & 0x33) != 0 && (i & 0x33) != 0x33) {
            r5 = (signed char)(r5 | 0x20);
        }
        ((signed char*)lbl_804AEDB0)[i] = r5;
    }
}

// ---- 0x800C8038: CMetaballs::CMetaballs()
extern "C" CMetaballs* __ct__10CMetaballsFv(CMetaballs* self) {
    self->f00 = 100.0f;
    self->f04 = 0.0f;
    self->n290 = 0x20;
    self->p294 = fn_8001CBD8(lbl_804A807C, self->n290 * 3 * 4);
    *(long*)((char*)self + 0x28C) = 0;
    *(long*)((char*)self + 0x2A0) = 0;
    *(long*)((char*)self + 0x2A4) = 0;
    *(long*)((char*)self + 0x2A8) = 0;
    *(long*)((char*)self + 0x2AC) = 0;
    *(long*)((char*)self + 0x2B0) = 0;
    *(void**)((char*)self + 0x2B4) = __construct_new_array(fn_8001CBD8(lbl_804A807C, 0x1A5F0), 0, 0, 0x24, 0xBB8);
    *(void**)((char*)self + 0x2B8) = fn_8001CBD8(lbl_804A807C, 0x1770);
    self->n08 = 0;
    *(long*)((char*)self + 0x298) = 0;
    return self;
}

// ---- 0x800C80F4: CMetaballs::~CMetaballs() (deleting form: flags > 0 frees the object)
extern "C" CMetaballs* __dt__10CMetaballsFv(CMetaballs* self, short flags) {
    if (self != 0) {
        fn_800403C4(lbl_804A807C, *(void**)((char*)self + 0x294));
        fn_800403C4(lbl_804A807C, *(void**)((char*)self + 0x2A0));
        fn_800403C4(lbl_804A807C, *(void**)((char*)self + 0x2A4));
        fn_800403C4(lbl_804A807C, *(void**)((char*)self + 0x2A8));
        fn_800403C4(lbl_804A807C, *(void**)((char*)self + 0x2B4));
        fn_800403C4(lbl_804A807C, *(void**)((char*)self + 0x2B8));
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// ---- 0x800C8190: CMetaballs::Create(): clamps the owner's grid parameters, builds the tables
void CMetaballs::Create() {
    if (this->owner->p214 != 0) {
        if ((unsigned long)this->owner->p214->n264 < 8) {
            this->owner->p214->n264 = 8;
        }
        if ((unsigned long)this->owner->p214->n264 > 0x80) {
            this->owner->p214->n264 = 0x80;
        }
        if (this->owner->p214->f268 < 1.0f) {
            this->owner->p214->f268 = 1.0f;
        }
        if (this->owner->p214->f26C < 0.0f) {
            this->owner->p214->f268 = 0.0f;
        }
        if (this->owner->p214->f26C > 1.0f) {
            this->owner->p214->f26C = 1.0f;
        }
        this->f00 = this->owner->p214->f268;
        this->f04 = this->owner->p214->f26C;
        this->SetGridSize(this->owner->p214->n264);
        CMarchingCubes::BuildTables();
    }
}

// ---- 0x800C826C: CMetaballs::Draw(): copies the vertices and triangles into the K3D geometry
#define PAR_M_Max(a, b) ((float)__fsel((a) - (b), (a), (b)))
#define PAR_M_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
struct K3D_GeomElem { unsigned long n; unsigned short mat; char p06[2]; unsigned short* idx; };
struct K3D_GeomUV { float u, v; };
class K3D_GeomBV {
public:
    char p0[4];
    virtual void f0();
    virtual void f1();
    virtual void SetCenter(MTH_tt_Vector3* c);  // slot +0x10
};
struct K3D_geometric_ {
    char p00[0x14];
    K3D_GeomBV* bv;                     // +0x14 bounding volume object (vtable at +4)
    char p18[0x24 - 0x18];
    unsigned long nVert;                // +0x24
    MTH_tt_Vector3* pos;                // +0x28
    char p2C[0x44 - 0x2C];
    long f44;                           // +0x44
    char* colBlk;                       // +0x48 colour block (+0x0C colour array)
    unsigned long nCol;                 // +0x4C
    K3D_GeomUV* uv;                     // +0x50
    char p54[0x5C - 0x54];
    long f5C;                           // +0x5C
    K3D_GeomElem* elem;                 // +0x60
};
void CMetaballs::Draw() {
    unsigned long i;
    MTH_tt_Vector3* pos;
    MTH_tt_Vector3* nrm;
    MTH_tt_Vector3* trans;
    unsigned long* col;
    K3D_geometric* g;
    if (this->owner == 0 || this->owner->p214 == 0) {
        return;
    }
    K3D_tt_DumObj_* dum = (K3D_tt_DumObj_*)((char*)this->owner + 0x3FC);
    ((K3D*)lbl_8054E178)->DO_NeedGeom(dum, 1, this->n2AC, this->n2AC);
    g = *(K3D_geometric**)((char*)dum + 0x10);
    K3D_geometric_* gg = (K3D_geometric_*)g;
    ((K3D*)lbl_8054E178)->DO_NeedElem(dum, 0, this->n2B0 / 3);
    void* m = this->owner->p214->p24C;
    gg->elem->mat = (m != 0) ? *(unsigned short*)m : 0;
    gg->elem->n = this->n2B0 / 3;
    gg->f5C = 1;
    gg->nVert = this->n2AC;
    gg->nCol = this->n2AC;
    gg->f44 = 1;
    PAR_Sub214* s = this->owner->p214;
    float scale = PAR_M_Max(PAR_M_Max(fn_80016250(*(float*)((char*)s + 0x34) - *(float*)((char*)s + 0x28)),
                                      fn_80016250(*(float*)((char*)s + 0x38) - *(float*)((char*)s + 0x2C))),
                            fn_80016250(*(float*)((char*)s + 0x3C) - *(float*)((char*)s + 0x30)));
    scale *= 0.5f;
    trans = (MTH_tt_Vector3*)((char*)fn_8006D108(*(void**)(*(char**)((char*)this->owner + 0x1BC) + 0x18), 1, 1) + 0x80);
    pos = gg->pos;
    nrm = (MTH_tt_Vector3*)g->pt_GetVertexNormals();
    col = *(unsigned long**)(gg->colBlk + 0xC);
    for (i = 0; i < this->n2AC; i++, pos++) {
        PAR_M_VecCopy(pos, (MTH_tt_Vector3*)&this->p2B4[i].px);
        pos->x *= scale;
        pos->y *= scale;
        pos->z *= scale;
        MTH_Vec3AddEqual(pos, trans);
        PAR_M_VecCopy(nrm, (MTH_tt_Vector3*)&this->p2B4[i].nx);
        nrm++;
        *col = this->p2B4[i].col;
        col++;
        gg->uv[i].u = this->p2B4[i].u;
        gg->uv[i].v = this->p2B4[i].v;
    }
    unsigned short* out = gg->elem->idx;
    for (i = 0; i < this->n2B0; i += 3) {
        out[0] = this->p2B8[i];
        out[1] = this->p2B8[i + 1];
        out[2] = this->p2B8[i + 2];
        out[3] = this->p2B8[i];
        out[4] = this->p2B8[i + 1];
        out[5] = this->p2B8[i + 2];
        out += 6;
    }
    fn_802825BC(lbl_8054E178, fn_8028259C(lbl_8054E178));
    MTH_tt_Vector3 bmax, bmin, bcenter;
    MTH_TrMatrixVertex3Transform(&bmin, (const MTH_tt_TrMatrix*)fn_8006D108(*(void**)(*(char**)((char*)this->owner + 0x1BC) + 0x18), 1, 1), (const MTH_tt_Vector3*)((char*)this->owner->p214 + 0x28));
    MTH_TrMatrixVertex3Transform(&bmax, (const MTH_tt_TrMatrix*)fn_8006D108(*(void**)(*(char**)((char*)this->owner + 0x1BC) + 0x18), 1, 1), (const MTH_tt_Vector3*)((char*)this->owner->p214 + 0x34));
    MTH_TrMatrixVertex3Transform(&bcenter, (const MTH_tt_TrMatrix*)fn_8006D108(*(void**)(*(char**)((char*)this->owner + 0x1BC) + 0x18), 1, 1), (const MTH_tt_Vector3*)((char*)this->owner->p214 + 0x1C));
    gg->bv->SetCenter(&bcenter);
    g->SynchroniseITindex();
    fn_80280074(lbl_8054E178, -1);
}

// ---- 0x800C86FC: CMetaballs::Reinit()
void CMetaballs::Reinit() {
    unsigned long n = this->n298 + 1;
    memset(this->p2A0, 0, n * n * n * 4);
}

// ---- 0x800C871C: CMetaballs::Render(): clears the grids, clamps the elements, then flood-fills the grid
void CMetaballs::Render() {
    long x; long y; long z; long j; long c; long bComputed; long i;
    c = 0;
    this->n2B0 = 0;
    this->n2AC = 0;
    // clear the status grids
    memset(this->p2A4, 0, (this->n298 + 1) * (this->n298 + 1) * (this->n298 + 1));
    memset(this->p2A8, 0, this->n298 * this->n298 * this->n298);
    fn_8006D108(*(void**)(*(char**)((char*)this->owner + 0x1BC) + 0x18), 1, 1);
    for (i = 0; i < (long)this->n08; i++) {
        // keep the balls inside the grid
        for (j = 0; j < 3; j++) {
            if (((float*)((char*)this + 0x14 * i + 0xC))[j] < -1.0f + this->r29C) {
                ((float*)((char*)this + 0x14 * i + 0xC))[j] = -1.0f + this->r29C;
            }
            if (((float*)((char*)this + 0x14 * i + 0xC))[j] > 1.0f - this->r29C) {
                ((float*)((char*)this + 0x14 * i + 0xC))[j] = 1.0f - this->r29C;
            }
        }
        x = this->ConvertWorldCoordinateToGridPoint(*(float*)((char*)this + 0x14 * i + 0xC));
        y = this->ConvertWorldCoordinateToGridPoint(*(float*)((char*)this + 0x14 * i + 0x10));
        z = this->ConvertWorldCoordinateToGridPoint(*(float*)((char*)this + 0x14 * i + 0x14));
        // walk out from the centre of the ball until the surface is reached; an already computed voxel means
        // this ball shares its surface with a previous one
        bComputed = 0;
        for (;;) {
            if (this->IsGridVoxelComputed(x, y, z)) {
                bComputed = 1;
                break;
            }
            c = this->ComputeGridVoxel(x, y, z);
            if (c < 0xFF) {
                break;
            }
            z--;
        }
        if (bComputed) {
            continue;
        }
        // flood the surface through the neighbouring voxels it enters
        this->AddNeighborsToList(c, x, y, z);
        while (this->n28C) {
            this->n28C--;
            x = ((long*)this->p294)[this->n28C * 3];
            y = ((long*)this->p294)[this->n28C * 3 + 1];
            z = ((long*)this->p294)[this->n28C * 3 + 2];
            c = this->ComputeGridVoxel(x, y, z);
            this->AddNeighborsToList(c, x, y, z);
        }
    }
}

// ---- 0x800C8948: CMetaballs::AddNeighborsToList(long value, long x, long y, long z): the six face neighbours
void CMetaballs::AddNeighborsToList(long value, long x, long y, long z) {
    signed char* cube = (signed char*)lbl_804AEDB0;
    if (cube[value] & 0x1) {
        this->AddNeighbor(x + 1, y, z);
    }
    if (cube[value] & 0x2) {
        this->AddNeighbor(x - 1, y, z);
    }
    if (cube[value] & 0x4) {
        this->AddNeighbor(x, y + 1, z);
    }
    if (cube[value] & 0x8) {
        this->AddNeighbor(x, y - 1, z);
    }
    if (cube[value] & 0x10) {
        this->AddNeighbor(x, y, z + 1);
    }
    if (cube[value] & 0x20) {
        this->AddNeighbor(x, y, z - 1);
    }
}

// ---- 0x800C8A74: CMetaballs::AddNeighbor(long x, long y, long z): queues an unvisited grid point
void CMetaballs::AddNeighbor(long x, long y, long z) {
    if (this->IsGridVoxelComputed(x, y, z) || ((long*)this->p2A8)[x + y * this->n298 + z * this->n298 * this->n298] == 2) {
        return;
    }
    if (this->n290 == this->n28C) {
        this->n290 = this->n290 * 2;
        void* nl = fn_8001CBD8(lbl_804A807C, this->n290 * 12);
        memcpy(nl, this->p294, (this->n28C * 3) << 2);
        fn_800403C4(lbl_804A807C, this->p294);
        this->p294 = nl;
    }
    ((long*)this->p294)[this->n28C * 3] = x;
    ((long*)this->p294)[this->n28C * 3 + 1] = y;
    ((long*)this->p294)[this->n28C * 3 + 2] = z;
    ((long*)this->p2A8)[x + y * this->n298 + z * this->n298 * this->n298] = 2;
    this->n28C++;
}

// ---- 0x800C8B98: CMetaballs::ComputeEnergy(float x, float y, float z): sum of weight / distance^2
float CMetaballs::ComputeEnergy(float x, float y, float z) {
    float fEnergy = 0.0f;
    float fSqDist;
    for (long i = 0; i < (long)this->n08; i++) {
        char* e = (char*)this + 0x14 * i;
        fSqDist = (*(float*)(e + 0xC) - x) * (*(float*)(e + 0xC) - x) +
                  (*(float*)(e + 0x10) - y) * (*(float*)(e + 0x10) - y) +
                  (*(float*)(e + 0x14) - z) * (*(float*)(e + 0x14) - z);
        if (fSqDist < 0.0001f) {
            fSqDist = 0.0001f;
        }
        fEnergy += *(float*)(e + 0x18) / fSqDist;
    }
    return fEnergy;
}

// MTH asm helpers inlined into ComputeNormal (out-of-line copies: fn_8001B77C sqr norm, fn_80032FAC 1/sqrt,
// fn_80015FD4 scale); written as macros because CodeWarrior does not inline functions that contain asm.
#define PAR_M_Vec3SqrNorm(out, v) { register const MTH_tt_Vector3* _rv = (v); register float _r; register float _a;     asm { psq_l _a, 0(_rv), 0, 0; lfs _r, 8(_rv); ps_mul _a, _a, _a; ps_madd _r, _r, _r, _a; ps_sum0 _r, _r, _a, _a }     (out) = _r; }
#define PAR_M_InvSqrt(out, x) { register float _xr = (x); register float _c3 = 3.0f; register float _c05 = 0.5f; register float _r; register float _t; register float _h; register float _y; asm { frsqrte _y, _xr; fmuls _t, _y, _y; fmuls _h, _y, _c05; fnmsubs _t, _t, _xr, _c3; fmuls _r, _t, _h } (out) = _r; }
#define PAR_M_Vec3Scale(d, s, k) { register MTH_tt_Vector3* _rd = (d); register const MTH_tt_Vector3* _rs = (s); register float _rk = (k); register float _b; register float _a; register float _c; register float _e; asm { psq_l _a, 0(_rs), 0, 0; psq_l _b, 8(_rs), 1, 0; ps_muls0 _c, _a, _rk; ps_muls0 _e, _b, _rk; psq_st _c, 0(_rd), 0, 0; psq_st _e, 8(_rd), 1, 0 } }

// ---- 0x800C8C04: CMetaballs::ComputeNormal(SVertex*): accumulates the field gradient, colour and the sphere uv
void CMetaballs::ComputeNormal(SVertex* v) {
    v->col = 0;
    v->nz = 0.0f;
    v->ny = 0.0f;
    v->nx = 0.0f;
    for (long i = 0; i < (long)this->n08; i++) {
        char* e = (char*)this + 0x14 * i;
        float x = v->px - *(float*)(e + 0xC);
        float y = v->py - *(float*)(e + 0x10);
        float z = v->pz - *(float*)(e + 0x14);
        float d2 = x * x + y * y + z * z;
        MTH_tt_Vector3 n;
        n.x = x * (2.0f * *(float*)(e + 0x18)) / (d2 * d2);
        n.y = y * (2.0f * *(float*)(e + 0x18)) / (d2 * d2);
        n.z = z * (2.0f * *(float*)(e + 0x18)) / (d2 * d2);
        v->nx += n.x;
        v->ny += n.y;
        v->nz += n.z;
        if (d2 < 0.0001f) {
            d2 = 0.0001f;
        }
        n.x = *(float*)(e + 0x18) / d2;     // energy: the target keeps it in the gradient's x stack slot
        if (n.x < this->f00) {
            n.x = n.x / this->f00;
            v->col = ABGR_u32_Interpol2Colors(v->col, *(unsigned long*)(e + 0x1C), n.x);
        }
    }
    MTH_tt_Vector3* n = (MTH_tt_Vector3*)&v->nx;
    float l2;
    PAR_M_Vec3SqrNorm(l2, n);
    if (0.0f != l2) {
        float k;
        PAR_M_InvSqrt(k, l2);
        PAR_M_Vec3Scale(n, n, k);
    } else {
        n->x = n->y = n->z = 0.0f;
    }
    v->u = v->nx / 2 + 0.5f;
    v->v = -v->ny / 2 + 0.5f;
}

// ---- 0x800C8DE4: CMetaballs::ComputeGridPointEnergy(long x, long y, long z): cached field value at a grid point
// off = 4 * (x + y * (N + 1) + z * (N + 1)^2): a named byte offset (declared after vals) gives the registers of the target;
// an element index in a named local does not.
float CMetaballs::ComputeGridPointEnergy(long x, long y, long z) {
    float* vals = (float*)this->p2A0;
    long off = (x + y * (this->n298 + 1) + z * (this->n298 + 1) * (this->n298 + 1)) * 4;
    if (*(long*)((char*)this->p2A4 + off) == 1) {
        return *(float*)((char*)vals + off);
    }
    // the energy on the grid border is always zero so that the isosurface stays closed
    if (x == 0 || y == 0 || z == 0 || x == this->n298 || y == this->n298 || z == this->n298) {
        *(float*)((char*)vals + off) = 0.0f;
        this->SetGridPointComputed(x, y, z);
        return 0.0f;
    }
    float fx = this->ConvertGridPointToWorldCoordinate(x);
    float fy = this->ConvertGridPointToWorldCoordinate(y);
    float fz = this->ConvertGridPointToWorldCoordinate(z);
    *(float*)((char*)vals + off) *= this->f04;             // decay of the previous frame's value
    *(float*)((char*)vals + off) += this->ComputeEnergy(fx, fy, fz);
    this->SetGridPointComputed(x, y, z);
    return *(float*)((char*)vals + off);
}

// ---- 0x800C8F3C: CMetaballs::ComputeGridVoxel(long x, long y, long z): marching cubes cell, returns the case index
extern "C" void* memset_generic(void* p, int c, unsigned long n);
long CMetaballs::ComputeGridVoxel(long x, long y, long z) {
    float b[8];
    b[0] = this->ComputeGridPointEnergy(x, y, z);
    b[1] = this->ComputeGridPointEnergy(x + 1, y, z);
    b[2] = this->ComputeGridPointEnergy(x + 1, y, z + 1);
    b[3] = this->ComputeGridPointEnergy(x, y, z + 1);
    b[4] = this->ComputeGridPointEnergy(x, y + 1, z);
    b[5] = this->ComputeGridPointEnergy(x + 1, y + 1, z);
    b[6] = this->ComputeGridPointEnergy(x + 1, y + 1, z + 1);
    b[7] = this->ComputeGridPointEnergy(x, y + 1, z + 1);
    float fx = this->ConvertGridPointToWorldCoordinate(x) + this->r29C / 2;
    float fy = this->ConvertGridPointToWorldCoordinate(y) + this->r29C / 2;
    float fz = this->ConvertGridPointToWorldCoordinate(z) + this->r29C / 2;
    long c = 0;
    c |= b[0] > this->f00 ? 1 : 0;
    c |= b[1] > this->f00 ? 2 : 0;
    c |= b[2] > this->f00 ? 4 : 0;
    c |= b[3] > this->f00 ? 8 : 0;
    c |= b[4] > this->f00 ? 0x10 : 0;
    c |= b[5] > this->f00 ? 0x20 : 0;
    c |= b[6] > this->f00 ? 0x40 : 0;
    c |= b[7] > this->f00 ? 0x80 : 0;
    fx = this->ConvertGridPointToWorldCoordinate(x);
    fy = this->ConvertGridPointToWorldCoordinate(y);
    fz = this->ConvertGridPointToWorldCoordinate(z);
    unsigned short EdgeIndices[12];
    memset_generic(EdgeIndices, -1, 12 * sizeof(unsigned short));
    long i = 0;
    for (;;) {
        long nEdge = CMarchingCubes::m_CubeTriangles[c][i];
        if (nEdge == -1) {
            break;
        }
        if (EdgeIndices[nEdge] == 0xFFFF) {
            EdgeIndices[nEdge] = (unsigned short)this->n2AC;
            long ea = CMarchingCubes::m_CubeEdges[nEdge][0];
            long eb = CMarchingCubes::m_CubeEdges[nEdge][1];
            float t = (this->f00 - b[ea]) / (b[eb] - b[ea]);
            this->p2B4[this->n2AC].px = (1.0f - t) * CMarchingCubes::m_CubeVertices[ea][0] + t * CMarchingCubes::m_CubeVertices[eb][0];
            this->p2B4[this->n2AC].py = (1.0f - t) * CMarchingCubes::m_CubeVertices[ea][1] + t * CMarchingCubes::m_CubeVertices[eb][1];
            this->p2B4[this->n2AC].pz = (1.0f - t) * CMarchingCubes::m_CubeVertices[ea][2] + t * CMarchingCubes::m_CubeVertices[eb][2];
            this->p2B4[this->n2AC].px = this->r29C * this->p2B4[this->n2AC].px + fx;
            this->p2B4[this->n2AC].py = this->r29C * this->p2B4[this->n2AC].py + fy;
            this->p2B4[this->n2AC].pz = this->r29C * this->p2B4[this->n2AC].pz + fz;
            this->ComputeNormal(&this->p2B4[this->n2AC]);
            this->n2AC++;
        }
        this->p2B8[this->n2B0] = EdgeIndices[nEdge];
        this->n2B0++;
        i++;
    }
    ((long*)this->p2A8)[x + y * this->n298 + z * this->n298 * this->n298] = 1;
    if (this->n2B0 >= 0xB9A) {
        this->Draw();
        this->n2AC = 0;
        this->n2B0 = 0;
    }
    return c;
}

// ---- 0x800C93C4: CMetaballs::ConvertWorldCoordinateToGridPoint(float): world -> grid index (rounded)
long CMetaballs::ConvertWorldCoordinateToGridPoint(float v) {
    return (long)((1.0f + v) / this->r29C + 0.5f);
}

// ---- 0x800C93F4: CMetaballs::SetGridSize(long n): grid radius, the value / flag / voxel arrays, then Reinit
void CMetaballs::SetGridSize(long n) {
    this->n298 = n;
    this->r29C = 2.0f / (float)n;
    this->p2A0 = fn_8001CBD8(lbl_804A807C, 4 * (n + 1) * (n + 1) * (n + 1));
    this->p2A4 = fn_8001CBD8(lbl_804A807C, 4 * (n + 1) * (n + 1) * (n + 1));
    this->p2A8 = fn_8001CBD8(lbl_804A807C, 4 * n * n * n);
    this->Reinit();
}

// ---- 0x800C94A8: CMetaballs::IsGridVoxelComputed(long x, long y, long z)
long CMetaballs::IsGridVoxelComputed(long x, long y, long z) {
    long N = this->n298;
    long* words = (long*)this->p2A8;
    return words[x + y * N + z * N * N] == 1;
}

// ---- 0x800C94D8: CMetaballs::SetGridPointComputed(long x, long y, long z)
void CMetaballs::SetGridPointComputed(long x, long y, long z) {
    long M = this->n298 + 1;
    long* flags = (long*)this->p2A4;
    flags[x + y * M + z * M * M] = 1;
}

// ---- 0x800C9504: PAR::Apply() (R4 name PAR::Apply()): per-frame state machine over the subsystems.
// Offsets are read through PF/PL/PU so the record layout stays in one place: PAR +0x04 flags, +0x18 owner,
// +0x20 count, +0x24 table, +0x28 generation word, +0x5C/+0x64 position, +0x228 pending count, +0x22C mode,
// +0x234 bounds dirty, +0x238/+0x23C/+0x240 state; subsystem +0x214 record, +0x260 accumulated time, +0x1D8 count;
// record +0x23C limit, +0x14C trace flag, +0x54 render type.
extern char* lbl_8054E090;
extern float lbl_8054DBB8;              // global time step (overwritten inside the loops, restored after)
#define PF(b, o) (*(float*)((char*)(b) + (o)))
#define PL(b, o) (*(long*)((char*)(b) + (o)))
#define PU(b, o) (*(unsigned long*)((char*)(b) + (o)))
// PAR virtual at vtable +0x5C (vptr at +0)
class PAR_V {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual void Slot5C();
};
// out = a - b with paired singles (inline form of fn_80010CE0)
#define PAR_M_Vec3Sub(o, a, b) { register MTH_tt_Vector3* _o = (o); register const MTH_tt_Vector3* _a = (a); register const MTH_tt_Vector3* _b = (b); register float _bxy; register float _az; register float _axy; register float _bz; asm { psq_l _axy, 0(_a), 0, 0; psq_l _bxy, 0(_b), 0, 0; psq_l _az, 8(_a), 1, 0; ps_sub _axy, _axy, _bxy; psq_l _bz, 8(_b), 1, 0; ps_sub _bz, _az, _bz; psq_st _axy, 0(_o), 0, 0; psq_st _bz, 8(_o), 1, 0 } }
#define PAR_M_Min(a, b) ((float)__fsel((b) - (a), (a), (b)))
// Substeps: while a subsystem's accumulated time (+0x260) is below its record's limit (+0x23C), the global time
// step is set to min(remaining, 1/30 s) and the subsystem generates/updates; the step is restored afterwards and
// scaled by 0.1 * PAR+0x28 for the big generation. Render setup runs if the count (+0x1D8) or the update result
// is non-zero. Finally the bounds are flagged dirty when the owner moved by more than 1e-6 on any axis.
// NONMATCHING: 99.6% first loop: float registers of the saved time step and the hoisted constants; logic verified
extern "C" void fn_800C9504(PAR* self) {
    float saved;
    char* p = (char*)self;
    if (self->table == 0) {
        return;
    }
    long run = 1;
    if (PL(p, 0x23C) != 0 && PL(p, 0x240) != 0 && PU(p, 0xA0) != PU(lbl_8054E090, 0x1C)) {
        run = 0;
    }
    if (run != 0 && (PL(p, 0x238) != 0 || PL(p, 0x228) != 0)) {
        PL(p, 0x228) = 0;
        if (PU(*(char**)(p + 0x18), 0x18) & 0x400) {
            ((PAR_V*)self)->Slot5C();
        }
        if ((PU(p, 0x04) & 2) && lbl_8054DBB8 > 0.0f) {
            self->Update();
        }
        PAR_subsystem** it = self->table;
        PAR_subsystem** end = it + self->count;
        if (PL(p, 0x22C) == 0) {
            for (; it < end; it++) {
                if (*it == 0 || (*it)->p214 == 0) {
                    continue;
                }
                long ok = 0;
                if ((PU(p, 0x04) & 2) && (saved = lbl_8054DBB8) > 0.0f) {
                    if (PF(*it, 0x260) < PF((*it)->p214, 0x23C)) {
                        while (PF(*it, 0x260) < PF((*it)->p214, 0x23C)) {
                            lbl_8054DBB8 = PAR_M_Min(PF((*it)->p214, 0x23C) - PF(*it, 0x260), 0.033333335f);
                            PF(*it, 0x260) += lbl_8054DBB8;
                            fn_8019E704(*it, 0);
                            (*it)->Update();
                        }
                        lbl_8054DBB8 = saved;
                    }
                    saved = lbl_8054DBB8;
                    if (PU(p, 0x28) != 0) {
                        lbl_8054DBB8 = saved * (0.1f * (float)PU(p, 0x28));
                    }
                    (*it)->BigGenerate();
                    if ((*it)->f1D8 != 0) {
                        ok = (*it)->Update();
                        PL(p, 0x228) += (*it)->f1D8;
                    } else {
                        lbl_8054DBB8 = saved;
                        continue;
                    }
                    lbl_8054DBB8 = saved;
                }
                if ((*it)->f1D8 != 0 || ok != 0) {
                    switch (PL((*it)->p214, 0x54)) {
                    case 0:
                    case 4:
                        (*it)->SetVBRenderParticule();
                        break;
                    case 1:
                        if (PL((*it)->p214, 0x14C) != 0) {
                            (*it)->SetVBRenderTrace();
                        }
                        break;
                    case 2:
                        fn_801A4B1C(*it);
                        break;
                    case 3:
                        (*it)->RenderMeta();
                        break;
                    }
                }
            }
        } else {
            for (; it < end; it++) {
                if (*it == 0 || (*it)->p214 == 0) {
                    continue;
                }
                long ok = 0;
                float saved;
                if ((PU(p, 0x04) & 2) && (saved = lbl_8054DBB8) > 0.0f) {
                    if (PF(*it, 0x260) < PF((*it)->p214, 0x23C)) {
                        while (PF(*it, 0x260) < PF((*it)->p214, 0x23C)) {
                            lbl_8054DBB8 = PAR_M_Min(PF((*it)->p214, 0x23C) - PF(*it, 0x260), 0.033333335f);
                            PF(*it, 0x260) += lbl_8054DBB8;
                            (*it)->GenerateFast();
                            fn_8019D6C4(*it);
                        }
                        lbl_8054DBB8 = saved;
                    }
                    saved = lbl_8054DBB8;
                    if (PU(p, 0x28) != 0) {
                        lbl_8054DBB8 = saved * (0.1f * (float)PU(p, 0x28));
                    }
                    (*it)->BigGenerateFast();
                    if ((*it)->f1D8 != 0) {
                        ok = fn_8019D6C4(*it);
                        PL(p, 0x228) += (*it)->f1D8;
                    } else {
                        lbl_8054DBB8 = saved;
                        continue;
                    }
                    lbl_8054DBB8 = saved;
                }
                if ((*it)->f1D8 != 0 || ok != 0) {
                    switch (PL((*it)->p214, 0x54)) {
                    case 0:
                    case 4:
                        (*it)->SetVBRenderParticule();
                        break;
                    case 1:
                        if (PL((*it)->p214, 0x14C) != 0) {
                            (*it)->SetVBRenderTrace();
                        }
                        break;
                    case 2:
                        fn_801A4B1C(*it);
                        break;
                    case 3:
                        (*it)->RenderMeta();
                        break;
                    }
                }
            }
        }
    }
    if ((PU(p, 0x04) & 2) && lbl_8054DBB8 > 0.0f) {
        MTH_tt_Vector3 d;
        MTH_tt_Vector3* t = (MTH_tt_Vector3*)((char*)fn_8006D108(*(void**)(p + 0x18), 1, 1) + 0x80);
        PAR_M_Vec3Sub(&d, (MTH_tt_Vector3*)(p + 0x5C), t);
        long same = fn_80016250(d.x) <= 0.000001f;
        if (same) {
            same = fn_80016250(d.y) <= 0.000001f;
        }
        if (same) {
            same = fn_80016250(d.z) <= 0.000001f;
        }
        if (!same) {
            PL(p, 0x234) = 1;
            PAR_M_VecCopy((MTH_tt_Vector3*)(p + 0x5C), (MTH_tt_Vector3*)((char*)fn_8006D108(*(void**)(p + 0x18), 1, 1) + 0x80));
        }
    }
    PL(p, 0x240) = 1;
}

class PAR_BV {                          // vptr at +4, slot +0x10
public:
    char p0[4];
    virtual void f0();
    virtual void f1();
    virtual void Set(void* box);
};
class PAR_Sub88 {                       // embedded at PAR+0x88, vptr at +0, slot +0x0C
public:
    virtual void f0();
    virtual void Set(long v);
};
// ---- 0x800C9AF8: PAR::ApplyAlways(): applies the subsystems flagged for it, then refreshes the bounds and transforms
void PAR::ApplyAlways() {
    PAR_subsystem** p = this->table;
    if (p == 0) {
        return;
    }
    if (this->f228 != 0) {
        PAR_subsystem** end = p + this->count;
        for (; p < end; p++) {
            PAR_subsystem* s = *p;
            if (s != 0 && s->f1D8 != 0) {
                s->ApplyAlways();
            }
        }
    }
    this->ComputeGlobalBV();
    if (this->f234 != 0) {
        char tmp[0x24];
        void* mat = fn_8006D108(*(void**)((char*)this + 0x18), 1, 1);
        MTH_TransformBox((const MTH_tt_Box*)((char*)this + 0x2C), (MTH_tt_Box*)tmp, (const MTH_tt_TrMatrix*)mat);
        (*(PAR_BV**)((char*)this + 0x8C))->Set(tmp);
        ((PAR_Sub88*)((char*)this + 0x88))->Set(0);
        this->f234 = 0;
    }
}
