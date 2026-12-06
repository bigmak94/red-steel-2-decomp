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
    void Update();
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

struct K3D_tt_DumObj;
class K3D_geometric {
public:
    void* pt_GetVertexNormals();
    void SynchroniseITindex();
};
class K3D {
public:
    void DO_NeedGeom(K3D_tt_DumObj* dum, unsigned long a, unsigned long b, unsigned long c);
    void DO_NeedElem(K3D_tt_DumObj* dum, unsigned long a, unsigned long b);
};
extern void* lbl_8054E178;              // K3D render root
extern "C" void* fn_8028259C(void* k3d);
extern "C" void fn_802825BC(void* k3d, void* x);
extern "C" void fn_80280074(void* k3d, long x);
extern "C" float fn_80016250(float x);
extern "C" void fn_8019E704(PAR_subsystem* s);
extern "C" void fn_8019D6C4(PAR_subsystem* s);
extern "C" void fn_801A4B1C(PAR_subsystem* s);
extern "C" void* fn_8006D108(void* a, long b, long c);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixVertex3Transform(MTH_tt_Vector3* out, const void* mat, const MTH_tt_Vector3* in);

class CMarchingCubes {
public:
    static void BuildTables();
    static float m_CubeVertices[8][3];
    static unsigned char m_CubeEdges[12][2];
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

    float f00;                          // +0x00 (100.0f at construction)
    float f04;                          // +0x04 (0.0f at construction)
    unsigned long n08;                  // +0x08 metaball element count
    char p0C[0x28C - 0x0C];
    long n28C;                          // +0x28C neighbor list count
    long n290;                          // +0x290 neighbor list capacity (0x20, doubled on growth)
    void* p294;                         // +0x294 neighbor list (12-byte entries: x, y, z)
    unsigned long n298;                 // +0x298 grid size N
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

// ---- 0x800C7F68: CMarchingCubes::BuildTables(): per-case edge-mask table (256 entries)
// NONMATCHING: 96.0% register order of the six case tests and loop setup; logic verified
void CMarchingCubes::BuildTables() {
    unsigned long i;
    signed char* p = (signed char*)lbl_804AEDB0;
    for (i = 0; i < 0x100; i++) {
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
        p[i] = r5;
    }
}

// ---- 0x800C8038: CMetaballs::CMetaballs()
// NONMATCHING: 90.1% store order and allocation sequence differ; logic verified
extern "C" CMetaballs* __ct__10CMetaballsFv(CMetaballs* self) {
    self->f00 = 100.0f;
    self->f04 = 0.0f;
    *(long*)((char*)self + 0x290) = 0x20;
    *(void**)((char*)self + 0x294) = fn_8001CBD8(lbl_804A807C, 0x180);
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
// NONMATCHING: 65.0% the target selects with fsel (not reproduced, branches here), copies with psq_l/psq_st and has a different frame; logic verified
void CMetaballs::Draw() {
    PAR_subsystem* own = this->owner;
    if (own == 0 || own->p214 == 0) {
        return;
    }
    unsigned long vcount = this->n2AC;
    K3D_tt_DumObj* dum = (K3D_tt_DumObj*)((char*)own + 0x3FC);
    K3D* k = (K3D*)lbl_8054E178;
    k->DO_NeedGeom(dum, 1, vcount, vcount);
    K3D_geometric* g = *(K3D_geometric**)((char*)dum + 0x10);
    unsigned long tris = (unsigned long)this->n2B0 / 3;
    k->DO_NeedElem(dum, 0, tris);
    PAR_Sub214* s = own->p214;
    unsigned short mat16 = (s->p24C != 0) ? *(unsigned short*)s->p24C : 0;
    *(unsigned long*)*(void**)((char*)g + 0x60) = tris;
    *(unsigned short*)((char*)*(void**)((char*)g + 0x60) + 4) = mat16;
    *(long*)((char*)g + 0x5C) = 1;
    *(unsigned long*)((char*)g + 0x24) = vcount;
    *(unsigned long*)((char*)g + 0x4C) = vcount;
    *(long*)((char*)g + 0x44) = 1;

    // box extents -> half scale (the selects are the original's fsel chains)
    float e0 = fn_80016250(*(float*)((char*)s + 0x3C) - *(float*)((char*)s + 0x30));
    float e1 = fn_80016250(*(float*)((char*)s + 0x38) - *(float*)((char*)s + 0x2C));
    float e2 = fn_80016250(*(float*)((char*)s + 0x34) - *(float*)((char*)s + 0x28));
    float e3 = fn_80016250(*(float*)((char*)s + 0x38) - *(float*)((char*)s + 0x2C));
    float e4 = fn_80016250(*(float*)((char*)s + 0x34) - *(float*)((char*)s + 0x28));
    float f31 = ((e4 - e3) >= 0.0) ? e2 : e1;
    float e5 = fn_80016250(*(float*)((char*)s + 0x3C) - *(float*)((char*)s + 0x30));
    float e6 = fn_80016250(*(float*)((char*)s + 0x38) - *(float*)((char*)s + 0x2C));
    float e7 = fn_80016250(*(float*)((char*)s + 0x34) - *(float*)((char*)s + 0x28));
    float e8 = fn_80016250(*(float*)((char*)s + 0x38) - *(float*)((char*)s + 0x2C));
    float e9 = fn_80016250(*(float*)((char*)s + 0x34) - *(float*)((char*)s + 0x28));
    float x2 = ((e9 - e8) >= 0.0) ? e7 : e6;
    float scale = ((x2 - e5) >= 0.0) ? f31 : e0;
    scale = scale * 0.5f;

    void* mat = fn_8006D108(*(void**)(*(char**)((char*)own + 0x1BC) + 0x18), 1, 1);
    char* mat80 = (char*)mat + 0x80;
    MTH_tt_Vector3* pos = (MTH_tt_Vector3*)*(void**)((char*)g + 0x28);
    MTH_tt_Vector3* nrm = (MTH_tt_Vector3*)g->pt_GetVertexNormals();
    unsigned long* col = (unsigned long*)((char*)*(void**)((char*)g + 0x48) + 0xC);
    char* uv = (char*)*(void**)((char*)g + 0x50);
    unsigned long uvOff = 0;
    for (unsigned long i = 0; i < vcount; i++) {
        char* src = (char*)this->p2B4 + i * 0x24;
        pos->x = ((MTH_tt_Vector3*)src)->x * scale;
        pos->y = ((MTH_tt_Vector3*)src)->y * scale;
        pos->z = ((MTH_tt_Vector3*)src)->z * scale;
        MTH_Vec3AddEqual(pos, (const MTH_tt_Vector3*)mat80);
        nrm->x = *(float*)(src + 0xC);
        nrm->y = *(float*)(src + 0x10);
        nrm->z = *(float*)(src + 0x14);
        *(float*)(uv + uvOff) = *(float*)(src + 0x18);
        *(float*)(uv + uvOff + 4) = *(float*)(src + 0x1C);
        uvOff += 8;
        *col = *(unsigned long*)(src + 0x20);
        col++;
        pos++;
        nrm++;
    }

    unsigned short* in = (unsigned short*)this->p2B8;
    unsigned short* out = (unsigned short*)*(void**)((char*)*(void**)((char*)g + 0x60) + 8);
    for (unsigned long t = 0; t < (unsigned long)this->n2B0; t += 3) {
        out[0] = in[t];
        out[1] = in[t + 1];
        out[2] = in[t + 2];
        out[3] = in[t];
        out[4] = in[t + 1];
        out[5] = in[t + 2];
        out += 6;
    }

    void* kroot = lbl_8054E178;
    void* sel = fn_8028259C(kroot);
    fn_802825BC(kroot, sel);
    MTH_tt_Vector3 t1, t2, t3;
    MTH_TrMatrixVertex3Transform(&t1, fn_8006D108(*(void**)(*(char**)((char*)own + 0x1BC) + 0x18), 1, 1), (const MTH_tt_Vector3*)((char*)own->p214 + 0x28));
    MTH_TrMatrixVertex3Transform(&t2, fn_8006D108(*(void**)(*(char**)((char*)own + 0x1BC) + 0x18), 1, 1), (const MTH_tt_Vector3*)((char*)own->p214 + 0x34));
    MTH_TrMatrixVertex3Transform(&t3, fn_8006D108(*(void**)(*(char**)((char*)own + 0x1BC) + 0x18), 1, 1), (const MTH_tt_Vector3*)((char*)own->p214 + 0x1C));
    void* go = *(void**)((char*)g + 0x14);
    void** vtg = *(void***)((char*)go + 4);
    ((void (*)(void*, void*))vtg[4])(go, &t3);
    g->SynchroniseITindex();
    fn_80280074(kroot, -1);
}

// ---- 0x800C86FC: CMetaballs::Reinit()
void CMetaballs::Reinit() {
    unsigned long n = this->n298 + 1;
    memset(this->p2A0, 0, n * n * n * 4);
}

// ---- 0x800C871C: CMetaballs::Render(): clears the grids, clamps the elements, then flood-fills the grid
// NONMATCHING: 93.8% loop-variable register allocation; logic verified
void CMetaballs::Render() {
    unsigned long n1 = this->n298 + 1;
    *(long*)((char*)this + 0x2B0) = 0;
    *(long*)((char*)this + 0x2AC) = 0;
    memset(this->p2A4, 0, n1 * n1 * n1);
    memset(this->p2A8, 0, this->n298 * this->n298 * this->n298);
    fn_8006D108(*(void**)(*(char**)((char*)this->owner + 0x1BC) + 0x18), 1, 1);
    for (long i = 0; i < (long)this->n08; i++) {
        char* e = (char*)this + 0x14 * i;
        for (long j = 0; j < 3; j++) {
            float* pos = (float*)(e + 0xC + j * 4);
            float lo = -1.0f + this->r29C;
            if (*pos < lo) {
                *pos = lo;
            }
            float hi = 1.0f - this->r29C;
            if (*pos > hi) {
                *pos = hi;
            }
        }
        long X = this->ConvertWorldCoordinateToGridPoint(*(float*)(e + 0xC));
        long Y = this->ConvertWorldCoordinateToGridPoint(*(float*)(e + 0x10));
        long Z = this->ConvertWorldCoordinateToGridPoint(*(float*)(e + 0x14));
        long found = 0;
        long v = 0;
        for (;;) {
            if (this->IsGridVoxelComputed(X, Y, Z) != 0) {
                found = 1;
                break;
            }
            v = this->ComputeGridVoxel(X, Y, Z);
            if (v < 0xFF) {
                break;
            }
            Z--;
        }
        if (found == 0) {
            this->AddNeighborsToList(v, X, Y, Z);
            while (this->n28C != 0) {
                this->n28C--;
                long* en = (long*)((char*)this->p294 + this->n28C * 12);
                long ex = en[0];
                long ey = en[1];
                long ez = en[2];
                v = this->ComputeGridVoxel(ex, ey, ez);
                this->AddNeighborsToList(v, ex, ey, ez);
            }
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
// NONMATCHING: 98.2% branch layout of the visited test and the operand order of the index sum; logic verified
void CMetaballs::AddNeighbor(long x, long y, long z) {
    if (this->IsGridVoxelComputed(x, y, z) != 0) {
        return;
    }
    long N = this->n298;
    long* words = (long*)this->p2A8;
    if (words[N * (y + z * N) + x] != 2) {
        if (this->n290 == this->n28C) {
            this->n290 = this->n290 * 2;
            void* nl = fn_8001CBD8(lbl_804A807C, this->n290 * 12);
            memcpy(nl, this->p294, (this->n28C * 3) << 2);
            fn_800403C4(lbl_804A807C, this->p294);
            this->p294 = nl;
        }
        ((long*)((char*)this->p294 + this->n28C * 12))[0] = x;
        ((long*)((char*)this->p294 + this->n28C * 12))[1] = y;
        ((long*)((char*)this->p294 + this->n28C * 12))[2] = z;
        ((long*)this->p2A8)[this->n298 * (y + z * this->n298) + x] = 2;
        this->n28C++;
    }
}

// ---- 0x800C8B98: CMetaballs::ComputeEnergy(float x, float y, float z): sum of weight / distance^2
// NONMATCHING: 95.2% register allocation of the squared distance; logic verified
float CMetaballs::ComputeEnergy(float x, float y, float z) {
    float sum = 0.0f;
    for (unsigned long i = 0; i < this->n08; i++) {
        char* e = (char*)this + 0x14 * i;
        float dy = *(float*)(e + 0x10) - y;
        float dx = *(float*)(e + 0xC) - x;
        float dz = *(float*)(e + 0x14) - z;
        float d = dx * dx + dy * dy;
        d = dz * dz + d;
        if (d < 0.0001f) {
            d = 0.0001f;
        }
        sum += *(float*)(e + 0x18) / d;
    }
    return sum;
}

// ---- 0x800C8C04: CMetaballs::ComputeNormal(SVertex*): accumulates the field gradient, colour and the sphere uv
// NONMATCHING: 83.7% loop-body scheduling and frame size (target saves f30/f31 with psq); normalise is the frsqrte Newton step and ps_muls0 scaling as in the target; logic verified
void CMetaballs::ComputeNormal(SVertex* v) {
    v->col = 0;
    v->nz = 0.0f;
    v->ny = 0.0f;
    v->nx = 0.0f;
    for (long i = 0; i < (long)this->n08; i++) {
        char* e = (char*)this + 0x14 * i;
        float dx = v->px - *(float*)(e + 0xC);
        float dy = v->py - *(float*)(e + 0x10);
        float dz = v->pz - *(float*)(e + 0x14);
        float w = *(float*)(e + 0x18);
        float fac = 2.0f * w;
        float d2 = dz * dz + (dx * dx + dy * dy);
        float d4 = d2 * d2;
        v->nx += (dx * fac) / d4;
        v->ny += (dy * fac) / d4;
        v->nz += (dz * fac) / d4;
        if (d2 < 0.0001f) {
            d2 = 0.0001f;
        }
        float energy = w / d2;
        if (energy < this->f00) {
            float alpha = energy / this->f00;
            v->col = ABGR_u32_Interpol2Colors(v->col, *(unsigned long*)(e + 0x1C), alpha);
        }
    }
    register float len2 = v->nz * v->nz + v->nx * v->nx + v->ny * v->ny;
    if (len2 != 0.0f) {
        register SVertex* sv = v;
        register float r;
        register float rr;
        register float half = 0.5f;
        register float three = 3.0f;
        register float inv;
        register float pa;
        register float pb;
        asm {
            frsqrte r, len2
            fmuls rr, r, r
            fmuls r, r, half
            fnmsubs rr, rr, len2, three
            fmuls inv, rr, r
            psq_l pa, 0xC(sv), 0, 0
            psq_l pb, 0x14(sv), 1, 0
            ps_muls0 pa, pa, inv
            ps_muls0 pb, pb, inv
            psq_st pa, 0xC(sv), 0, 0
            psq_st pb, 0x14(sv), 1, 0
        }
    } else {
        v->nz = 0.0f;
        v->ny = 0.0f;
        v->nx = 0.0f;
    }
    v->u = v->nx * 0.5f + 0.5f;
    v->v = -v->ny * 0.5f + 0.5f;
}

// ---- 0x800C8DE4: CMetaballs::ComputeGridPointEnergy(long x, long y, long z): cached field value at a grid point
// NONMATCHING: 97.0% register allocation of the position terms; logic verified
float CMetaballs::ComputeGridPointEnergy(long x, long y, long z) {
    long N = this->n298;
    long M = N + 1;
    long idx = x + M * (y + M * z);
    long* flags = (long*)this->p2A4;
    float* vals = (float*)this->p2A0;
    if (flags[idx] == 1) {
        return vals[idx];
    }
    if (x == 0 || y == 0 || z == 0 || x == N || y == N || z == N) {
        vals[idx] = 0.0f;
        this->SetGridPointComputed(x, y, z);
        return 0.0f;
    }
    float px = (float)x * this->r29C - 1.0f;
    float py = (float)y * this->r29C - 1.0f;
    float pz = (float)z * this->r29C - 1.0f;
    vals[idx] = vals[idx] * this->f04;
    vals[idx] = vals[idx] + this->ComputeEnergy(px, py, pz);
    this->SetGridPointComputed(x, y, z);
    return vals[idx];
}

// ---- 0x800C8F3C: CMetaballs::ComputeGridVoxel(long x, long y, long z): marching cubes cell, returns the case index
// NONMATCHING: 72.9% the target keeps the cube-index test as mfcr/extrwi and the frame and register layout differ; logic follows the asm
long CMetaballs::ComputeGridVoxel(long x, long y, long z) {
    float c[8];
    unsigned short edgeVert[12];
    c[0] = this->ComputeGridPointEnergy(x, y, z);
    c[1] = this->ComputeGridPointEnergy(x + 1, y, z);
    c[2] = this->ComputeGridPointEnergy(x + 1, y, z + 1);
    c[3] = this->ComputeGridPointEnergy(x, y, z + 1);
    c[4] = this->ComputeGridPointEnergy(x, y + 1, z);
    c[5] = this->ComputeGridPointEnergy(x + 1, y + 1, z);
    c[6] = this->ComputeGridPointEnergy(x + 1, y + 1, z + 1);
    c[7] = this->ComputeGridPointEnergy(x, y + 1, z + 1);
    long cube = c[0] > this->f00;
    cube |= (c[1] > this->f00) ? 2 : 0;
    cube |= (c[2] > this->f00) ? 4 : 0;
    cube |= (c[3] > this->f00) ? 8 : 0;
    cube |= (c[4] > this->f00) ? 0x10 : 0;
    cube |= (c[5] > this->f00) ? 0x20 : 0;
    cube |= (c[6] > this->f00) ? 0x40 : 0;
    cube |= (c[7] > this->f00) ? 0x80 : 0;
    float px = (float)x * this->r29C - 1.0f;
    float py = (float)y * this->r29C - 1.0f;
    float pz = (float)z * this->r29C - 1.0f;
    memset(edgeVert, -1, 24);
    signed char* tri = CMarchingCubes::m_CubeTriangles[cube];
    for (; *tri != -1; tri++) {
        long e = *tri;
        if (edgeVert[e] == 0xFFFF) {
            edgeVert[e] = (unsigned short)this->n2AC;
            long a = CMarchingCubes::m_CubeEdges[e][0];
            long b = CMarchingCubes::m_CubeEdges[e][1];
            float tt = (this->f00 - c[a]) / (c[b] - c[a]);
            float* va = CMarchingCubes::m_CubeVertices[a];
            float* vb = CMarchingCubes::m_CubeVertices[b];
            float lp[3];
            lp[0] = (1.0f - tt) * va[0] + tt * vb[0];
            lp[1] = (1.0f - tt) * va[1] + tt * vb[1];
            lp[2] = (1.0f - tt) * va[2] + tt * vb[2];
            this->p2B4[this->n2AC].px = this->r29C * lp[0] + px;
            this->p2B4[this->n2AC].py = this->r29C * lp[1] + py;
            this->p2B4[this->n2AC].pz = this->r29C * lp[2] + pz;
            ComputeNormal(this->p2B4 + this->n2AC);
            this->n2AC = this->n2AC + 1;
        }
        this->p2B8[this->n2B0] = (unsigned short)edgeVert[e];
        this->n2B0++;
    }
    long N = this->n298;
    ((long*)this->p2A8)[x + N * (y + N * z)] = 1;
    if (this->n2B0 >= 0xB9A) {
        this->Draw();
        this->n2AC = 0;
        this->n2B0 = 0;
    }
    return cube;
}

// ---- 0x800C93C4: CMetaballs::ConvertWorldCoordinateToGridPoint(float): world -> grid index (rounded)
long CMetaballs::ConvertWorldCoordinateToGridPoint(float v) {
    return (long)((1.0f + v) / this->r29C + 0.5f);
}

// ---- 0x800C93F4: CMetaballs::SetGridSize(long n): grid radius, the value / flag / voxel arrays, then Reinit
// NONMATCHING: 98.7% register order of the float conversion and the M*M / M*4 size terms; logic verified
void CMetaballs::SetGridSize(long n) {
    this->n298 = n;
    this->r29C = 2.0f / (float)n;
    long M = n + 1;
    this->p2A0 = fn_8001CBD8(lbl_804A807C, M * M * (M * 4));
    this->p2A4 = fn_8001CBD8(lbl_804A807C, M * M * (M * 4));
    this->p2A8 = fn_8001CBD8(lbl_804A807C, n * n * (n * 4));
    this->Reinit();
}

// ---- 0x800C94A8: CMetaballs::IsGridVoxelComputed(long x, long y, long z)
// NONMATCHING: 99.2% register allocation of the index product
long CMetaballs::IsGridVoxelComputed(long x, long y, long z) {
    long N = this->n298;
    long* words = (long*)this->p2A8;
    return words[x + N * (y + z * N)] == 1;
}

// ---- 0x800C94D8: CMetaballs::SetGridPointComputed(long x, long y, long z)
// NONMATCHING: 99.1% register allocation of the index product
void CMetaballs::SetGridPointComputed(long x, long y, long z) {
    long M = this->n298 + 1;
    long* flags = (long*)this->p2A4;
    flags[x + M * (y + z * M)] = 1;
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
// NONMATCHING: 74.7% state machine transcribed from the asm; the target selects the time step with fsel and the register layout differs; logic verified
extern "C" void fn_800C9504(PAR* self) {
    char* p = (char*)self;
    PAR_subsystem** table = *(PAR_subsystem***)(p + 0x24);
    if (table == 0) {
        return;
    }
    long c6 = 1;
    if (PL(p, 0x23C) != 0 && PL(p, 0x240) != 0) {
        if (PU(p, 0xA0) != PU(lbl_8054E090, 0x1C)) {
            c6 = 0;
        }
    }
    if (c6 != 0) {
        if (PL(p, 0x238) != 0 || PL(p, 0x228) != 0) {
            PL(p, 0x228) = 0;
            if (PU(*(char**)(p + 0x18), 0x18) & 0x400) {
                void** vt = *(void***)self;
                ((void (*)(void*))vt[0x5C / 4])(self);
            }
            if ((PU(p, 0x04) & 2) != 0) {
                if (lbl_8054DBB8 > 0.0f) {
                    self->Update();
                }
            }
            PAR_subsystem** end = table + PU(p, 0x20);
            if (PL(p, 0x22C) == 0) {
                for (PAR_subsystem** sp = table; sp < end; sp++) {
                    PAR_subsystem* sub = *sp;
                    if (sub == 0) {
                        continue;
                    }
                    char* rec = (char*)sub->p214;
                    if (rec == 0) {
                        continue;
                    }
                    if ((PU(p, 0x04) & 2) != 0) {
                        float t30 = lbl_8054DBB8;
                        if (t30 > 0.0f) {
                            if (PF(sub, 0x260) < PF(rec, 0x23C)) {
                                do {
                                    float rem = PF(rec, 0x23C) - PF(sub, 0x260);
                                    lbl_8054DBB8 = ((0.033333335f - rem) >= 0.0) ? rem : (float)0.03333333507180214;
                                    PF(sub, 0x260) = PF(sub, 0x260) + lbl_8054DBB8;
                                    fn_8019E704(sub);
                                    sub->Update();
                                } while (PF(sub, 0x260) < PF(rec, 0x23C));
                                lbl_8054DBB8 = t30;
                            }
                        }
                    }
                    float t = lbl_8054DBB8;
                    if (PU(p, 0x28) != 0) {
                        lbl_8054DBB8 = t * (0.1f * (float)PU(p, 0x28));
                    }
                    sub->BigGenerate();
                    if (PL(sub, 0x1D8) != 0) {
                        sub->Update();
                        PL(p, 0x228) = PL(p, 0x228) + PL(sub, 0x1D8);
                        lbl_8054DBB8 = t;
                    } else {
                        lbl_8054DBB8 = t;
                        continue;
                    }
                    if (PL(sub, 0x1D8) != 0) {
                        switch (PL(rec, 0x54)) {
                        case 0:
                        case 4:
                            sub->SetVBRenderParticule();
                            break;
                        case 1:
                            if (PL(rec, 0x14C) != 0) {
                                sub->SetVBRenderTrace();
                            }
                            break;
                        case 2:
                            fn_801A4B1C(sub);
                            break;
                        case 3:
                            sub->RenderMeta();
                            break;
                        }
                    }
                }
            } else {
                for (PAR_subsystem** sp = table; sp < end; sp++) {
                    PAR_subsystem* sub = *sp;
                    if (sub == 0) {
                        continue;
                    }
                    char* rec = (char*)sub->p214;
                    if (rec == 0) {
                        continue;
                    }
                    if ((PU(p, 0x04) & 2) != 0) {
                        float t26 = lbl_8054DBB8;
                        if (t26 > 0.0f) {
                            if (PF(sub, 0x260) < PF(rec, 0x23C)) {
                                do {
                                    float rem = PF(rec, 0x23C) - PF(sub, 0x260);
                                    lbl_8054DBB8 = ((0.033333335f - rem) >= 0.0) ? rem : (float)0.03333333507180214;
                                    PF(sub, 0x260) = PF(sub, 0x260) + lbl_8054DBB8;
                                    sub->GenerateFast();
                                    fn_8019D6C4(sub);
                                } while (PF(sub, 0x260) < PF(rec, 0x23C));
                                lbl_8054DBB8 = t26;
                            }
                        }
                    }
                    float t = lbl_8054DBB8;
                    if (PU(p, 0x28) != 0) {
                        lbl_8054DBB8 = t * (0.1f * (float)PU(p, 0x28));
                    }
                    sub->BigGenerateFast();
                    if (PL(sub, 0x1D8) != 0) {
                        fn_8019D6C4(sub);
                        PL(p, 0x228) = PL(p, 0x228) + PL(sub, 0x1D8);
                        lbl_8054DBB8 = t;
                    } else {
                        lbl_8054DBB8 = t;
                        continue;
                    }
                    if (PL(sub, 0x1D8) != 0) {
                        switch (PL(rec, 0x54)) {
                        case 0:
                        case 4:
                            sub->SetVBRenderParticule();
                            break;
                        case 1:
                            if (PL(rec, 0x14C) != 0) {
                                sub->SetVBRenderTrace();
                            }
                            break;
                        case 2:
                            fn_801A4B1C(sub);
                            break;
                        case 3:
                            sub->RenderMeta();
                            break;
                        }
                    }
                }
            }
        }
    }
    if ((PU(p, 0x04) & 2) != 0 && lbl_8054DBB8 > 0.0f) {
        char* owner = *(char**)(p + 0x18);
        char* mat = (char*)fn_8006D108(owner, 1, 1);
        float d0 = PF(p, 0x5C) - PF(mat, 0x80);
        float d1 = PF(p, 0x60) - PF(mat, 0x84);
        float d2 = PF(p, 0x64) - PF(mat, 0x88);
        if (fn_80016250(d0) > 0.000001f && fn_80016250(d1) > 0.000001f && fn_80016250(d2) > 0.000001f) {
            PL(p, 0x234) = 1;
            mat = (char*)fn_8006D108(owner, 1, 1);
            PF(p, 0x5C) = PF(mat, 0x80);
            PF(p, 0x60) = PF(mat, 0x84);
            PF(p, 0x64) = PF(mat, 0x88);
        }
    }
    PL(p, 0x240) = 1;
}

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
        void* o8c = *(void**)((char*)this + 0x8C);
        void** vt8c = *(void***)((char*)o8c + 4);
        ((void (*)(void*, void*))vt8c[4])(o8c, tmp);
        void* o88 = (char*)this + 0x88;
        void** vt88 = *(void***)o88;
        ((void (*)(void*, long))vt88[3])(o88, 0);
        this->f234 = 0;
    }
}
