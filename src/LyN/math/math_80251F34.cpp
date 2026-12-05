// K3D_geometric functions main.dol 0x80251F34-0x8025376C (packet D0248, part of a larger TU): the TOOvector and
// TOOvectorC instantiations used for the basic-normal tables, the vertex-normal unpacker fn_80252870, K3D_geometric
// create / ctor / dtor / duplicate / free / element helpers and the GOM list walkers.
#include "LyN/lyn.h"

struct K3D_geometric;
struct K3D_VisualInstance;
struct K3D_VertexFormat;
struct K3D_geometric_Octree;
struct BV_BoundingVolume;
struct UniqueNormalArray {
    static UniqueNormalArray* po_GetInstance();
};

extern char lbl_804A807C[0x480];                  // K3D heap manager
extern char* lbl_8054E178;                        // K3D state root (K3D_S); VertexFormatManager at +0x19E58

extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long flags);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // realloc
extern "C" void* fn_80007368(void* heap);                                 // heap info (flags at +0x24)
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" long fn_80031E0C();
extern "C" void fn_802A14F4(void* octree);
extern "C" void __dt__20K3D_geometric_OctreeFv(void* octree, long flag);
extern "C" void fn_80264408(void* self);
extern "C" void fn_8022ACC8(void* p);
extern "C" void fn_8022ACD8(void* p, long flag);
extern "C" void* fn_80276030(void* p);
extern "C" void fn_80251854(K3D_geometric* g);
extern "C" void fn_800B33A8(void* elem, long flag);
void MEM_M_clearmemDC(void* p, unsigned long n);
extern "C" void fn_80010CE0(void* out, const void* in, const void* m);

struct HeapInfo_ { char p0[0x24]; unsigned long flags24; };

// Heap allocation as inlined in these functions: fn_800400DC(heap, size, heap->flags)
inline void* K3D_AllocEx(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
}
inline void K3D_Free(void* p) { fn_800403C4(lbl_804A807C, p); }

// K3D heap free for every delete (the deleting destructors call this).
inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

struct MTH_tt_Vector3;

template <class T, class U, int N>
class TOOvector {
public:
    T* data;                                            // +0x00
    unsigned long count;                                // +0x04
    unsigned long max;                                  // +0x08
    ~TOOvector();
    bool SetMaxSize(U n);
};

template <class T, class U, int N>
class TOOvectorC {
public:
    T* data;                                            // +0x00
    unsigned long count;                                // +0x04
    unsigned long max;                                  // +0x08
    ~TOOvectorC();
    bool SetMaxSize(U n);
    void PrivateSetSize(U n);
};

// TOOvector<TriMandatoryNormals,Ul,0>: SetMaxSize shrinks the count and reallocates to n records.
template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

template <class T, class U, int N>
bool TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != max) {
        if (count > n) {
            count = n;
        }
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) {
            return false;
        }
        data = p;
        max = n;
    }
    return true;
}


// TOOvectorC<VectorIndexNormals,Ul,0>: shrinking destroys the dropped records, growing zeroes the new ones.
template <class T, class U, int N>
TOOvectorC<T, U, N>::~TOOvectorC() {
    SetMaxSize(0);
    data = 0;
}

template <class T, class U, int N>
bool TOOvectorC<T, U, N>::SetMaxSize(U n) {
    if (n != max) {
        if (count > n) {
            PrivateSetSize(n);
        }
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) {
            return false;
        }
        data = p;
        max = n;
    }
    return true;
}

template <class T, class U, int N>
void TOOvectorC<T, U, N>::PrivateSetSize(U n) {
    if (n > count) {
        unsigned long i = count;
        for (; i < n; i++) {
            unsigned long* e = (unsigned long*)((char*)data + i * sizeof(T));
            if (e != 0) {
                e[0] = 0;
                e[1] = 0;
                e[2] = 0;
            }
        }
    } else if (n < count) {
        for (unsigned long i = n; i < count; i++) {
            void* e = (char*)data + i * sizeof(T);
            if (e != 0) {
                fn_800B33A8(e, -1);
            }
        }
    }
    count = n;
}


// ---- Basic-normal tables: per-triangle records and the per-vertex index lists ----
class K3D_computeBasicNormalInfo {
public:
    struct TriPos { unsigned short a, b, c, n; };                 // 8 bytes: three vertices, candidate count
    struct TriMandatoryNormals { unsigned short v[3]; };          // 6 bytes
    struct TriAdditionalNormals { unsigned short v[4]; };         // 8 bytes
    TOOvector<TriMandatoryNormals, unsigned long, 0> mand;        // +0x00 (12 bytes)
    TOOvector<TriAdditionalNormals, unsigned long, 0> add;        // +0x0C
    TOOvector<TriPos, unsigned long, 0> pos;                      // +0x18
};
class PointIndexToNormalIndexConversionInfo {
public:
    struct VectorIndexNormals {                                   // 12 bytes: a TOOvector of u16 vertex indices
        unsigned short* data;
        unsigned long count;
        unsigned long max;
    };
};

template bool TOOvector<K3D_computeBasicNormalInfo::TriMandatoryNormals, unsigned long, 0>::SetMaxSize(unsigned long);
template TOOvector<K3D_computeBasicNormalInfo::TriMandatoryNormals, unsigned long, 0>::~TOOvector();
template bool TOOvectorC<PointIndexToNormalIndexConversionInfo::VectorIndexNormals, unsigned long, 0>::SetMaxSize(unsigned long);
template void TOOvectorC<PointIndexToNormalIndexConversionInfo::VectorIndexNormals, unsigned long, 0>::PrivateSetSize(unsigned long);
template TOOvectorC<PointIndexToNormalIndexConversionInfo::VectorIndexNormals, unsigned long, 0>::~TOOvectorC();

// ---- K3D_geometric ----
struct GeoRec {                                         // 0x14 bytes, K3D_geometric +0x48 table
    unsigned long a00;
    unsigned long a04;                                  // entry count of the +0x0C array
    unsigned long a08;
    unsigned long* a0C;
    unsigned long a10;
};

template <class T>
struct K3D_geometric_tt_Element {                       // 0x18 bytes, K3D_geometric +0x60 table
    unsigned long count;                                // +0x00
    unsigned short u04;                                 // +0x04
    unsigned short u06;                                 // +0x06 bit 0x8: +0x0C present, bit 0x20: +0x10 present
    void* p08;                                          // +0x08 vectors (12 bytes each)
    void* p0C;                                          // +0x0C vectors (12 bytes each)
    void* p10;                                          // +0x10 indices (6 bytes each)
    unsigned long p14;
};

class K3D_visual {
public:
    K3D_visual();
    virtual ~K3D_visual();
};

class BV_BoundingVolume {
public:
    void Release();
};

class K3D_VertexFormatManager {
public:
    void ReleaseVertexFormat(K3D_VertexFormat* vf);
    void SetVertexFormat(K3D_VertexFormat** slot, K3D_VertexFormat* vf);
};

// GOM list node (K3D_geometric +0x64): vptr, flags, next (+0x08), owning geometric (+0x0C)
struct GOM_node_ {
    void* vptr;
    unsigned long f04;
    GOM_node_* next;
    void* owner;
};

// +0x94 sub-object (0x34 bytes), copied by po_Duplicate
struct K3D_geo_sub94 {
    unsigned long w00, w04, w08, w0C, w10, w14, w18, w1C, w20;
    unsigned char b24;
    unsigned char pad25[3];
    unsigned long w28;
    unsigned long w2C;
    unsigned long w30;
};

class K3D_geometric : public K3D_visual {
public:
    K3D_geometric();
    K3D_geometric(BV_BoundingVolume* bv);
    ~K3D_geometric();

    bool b_Create(unsigned long a24, unsigned long a30, unsigned long a3C, unsigned long a4C,
                  unsigned long a5C, unsigned long a44, unsigned long a54, unsigned long flags,
                  unsigned long noAlloc);
    void DefaultInit();
    static K3D_geometric* po_Duplicate(const K3D_geometric* orig);
    void FreeMesh();
    static void DestroyContent(K3D_geometric* g);
    void Destroy();
    void Reinit(K3D_VisualInstance* vi);
    void UseIt(K3D_VisualInstance* vi, unsigned long n);
    void* pt_GetElement(unsigned long i);
    void ComputeBasicNormals(const MTH_tt_Vector3* in, MTH_tt_Vector3* out);

    void ProximityDestroy();
    void ProximityNavNodeDestroy();
    void GMatDestroy();
    void BasicNormalInfoDestroy();
    void InvalidateAllColorVertexBuffer();
    void RemoveVertexBuffers();

    char p04[4];
    unsigned char f08;                                  // +0x08 (1 after DefaultInit)
    unsigned char f09;
    unsigned short f0A;                                 // +0x0A
    unsigned long f0C;                                  // +0x0C
    void* p10;                                          // +0x10
    BV_BoundingVolume* bv14;                            // +0x14
    char p18[8];
    unsigned long f20;                                  // +0x20 flags (0x800 packed normals, 0x1000/0x2000 short
                                                        //        index sizes, 0x4000, 0x40000)
    unsigned long n24;                                  // +0x24 vertex count
    MTH_tt_Vector3* vtx28;                              // +0x28 vertex array (12 bytes each)
    void* p2C;                                          // +0x2C
    unsigned long n30;                                  // +0x30 normal count
    unsigned char* p34;                                 // +0x34 normals: 12 bytes each, or 3 packed bytes (0x800)
    void* p38;                                          // +0x38 K3D_computeBasicNormalInfo*
    unsigned long n3C;                                  // +0x3C
    unsigned long* p40;                                 // +0x40 (4 bytes each)
    unsigned long n44;                                  // +0x44 record count (0x14 bytes)
    GeoRec* recs48;                                     // +0x48
    unsigned long n4C;                                  // +0x4C
    void* p50;                                          // +0x50 (4 or 8 bytes each)
    unsigned long n54;                                  // +0x54
    void* p58;                                          // +0x58 (4 or 8 bytes each)
    unsigned long n5C;                                  // +0x5C element count (0x18 bytes each)
    void* p60;                                          // +0x60 element table
    GOM_node_* list64;                                  // +0x64 geometry modifier list
    K3D_geometric_Octree* octree68;                     // +0x68
    unsigned long f6C, f70, f74, f78, f7C;
    unsigned long f80;
    char p84[0x0C];                                     // +0x84 sub-object (fn_8022ACC8 / fn_8022ACD8)
    unsigned long f90;
    void* p94;                                          // +0x94 K3D_geo_sub94*
    void* p98;                                          // +0x98
    K3D_VertexFormat* p9C;                              // +0x9C
    unsigned long fA0, fA4, fA8, fAC, fB0, fB4;
    int iB8;                                            // +0xB8 (-1 after DefaultInit)
};

extern "C" bool b_CreateElement__13K3D_geometricFP27K3D_geometric_tt_ElementIT_Ul(K3D_geometric* self,
                                                                                 K3D_geometric_tt_Element<char>* e,
                                                                                 unsigned long flag);
extern "C" void DestroyElement__13K3D_geometricFP27K3D_geometric_tt_ElementIT_(K3D_geometric_tt_Element<char>* e);

// ---- K3D_geometric::b_Create (0x80252994, 0x210): allocates the arrays for the given counts ----
// NONMATCHING: 97% loop register assignment in the record zeroing (logic and calls match)
bool K3D_geometric::b_Create(unsigned long a24, unsigned long a30, unsigned long a3C, unsigned long a4C,
                             unsigned long a5C, unsigned long a44, unsigned long a54, unsigned long flags,
                             unsigned long noAlloc) {
    n24 = a24;
    n30 = a30;
    n3C = a3C;
    n4C = a4C;
    n54 = a54;
    n5C = a5C;
    n44 = a44;
    f20 = flags;
    if (n24 != 0 && noAlloc == 0) {
        vtx28 = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, n24 * 12);
    }
    if (n30 != 0 && noAlloc == 0) {
        p34 = (unsigned char*)fn_8001CBD8(lbl_804A807C, n30 * ((f20 & 0x800) ? 3 : 12));
    }
    if (n3C != 0) {
        p40 = (unsigned long*)fn_8001CBD8(lbl_804A807C, n3C << 2);
    } else {
        p40 = 0;
    }
    if (n4C != 0 && noAlloc == 0) {
        p50 = fn_8001CBD8(lbl_804A807C, n4C * ((f20 & 0x1000) ? 4 : 8));
    }
    if (n54 != 0 && noAlloc == 0) {
        p58 = fn_8001CBD8(lbl_804A807C, n54 * ((f20 & 0x2000) ? 4 : 8));
    }
    if (n5C != 0) {
        p60 = fn_8001CBD8(lbl_804A807C, n5C * 0x18);
        memset(p60, 0, n5C * 0x18);
    }
    if (n44 != 0) {
        recs48 = (GeoRec*)fn_8001CBD8(lbl_804A807C, n44 * 0x14);
        memset(recs48, 0, n44 * 0x14);
        unsigned long z = 0;
        unsigned long off = 0;
        unsigned long i = 0;
        while (i < n44) {
            i++;
            *(unsigned long*)((char*)recs48 + off) = z;
            *(unsigned long*)((char*)recs48 + off + 4) = z;
            *(unsigned long*)((char*)recs48 + off + 0xC) = z;
            off += 0x14;
        }
    }
    return true;
}

// ---- K3D_geometric::ComputeBasicNormals (0x80252018, 1724 bytes): per-vertex face normals, normalised at the end.
// First call (no info table yet, n3C != 0): builds the table of triangles (TriPos / TriMandatoryNormals /
// TriAdditionalNormals) from the vertex index lists p40. Then the table is walked; without a table the element
// triangles are walked directly.
typedef PointIndexToNormalIndexConversionInfo::VectorIndexNormals VIN;

// growth rule of the TOOvector helpers: new max = 1.5 * max + 4, clamped to [4, 2 * max]
#define GROW_MAX(mx, nm)                       \
    {                                          \
        unsigned long _lim = (mx) * 2;         \
        nm = (((mx) * 3) >> 1) + 4;            \
        if (nm > _lim) {                       \
            nm = _lim;                         \
        }                                      \
        if (nm < 4) {                          \
            nm = 4;                            \
        }                                      \
    }

void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3NormalizeEqual(MTH_tt_Vector3* v);

// NONMATCHING: 80% register and stack-slot placement in the table build and the triangle walk (call sequence matches)
void K3D_geometric::ComputeBasicNormals(const MTH_tt_Vector3* in, MTH_tt_Vector3* out) {
    MEM_M_clearmemDC(out, n30 * 12);
    MTH_tt_Vector3* outEnd = (MTH_tt_Vector3*)((char*)out + n30 * 12);
    K3D_geometric_tt_Element<char>* els = (K3D_geometric_tt_Element<char>*)p60;
    K3D_geometric_tt_Element<char>* elsEnd = (K3D_geometric_tt_Element<char>*)((char*)p60 + n5C * 0x18);

    if (n3C != 0 && p38 == 0) {
        TOOvectorC<VIN, unsigned long, 0> tmp;
        tmp.data = 0;
        tmp.count = 0;
        tmp.max = 0;
        unsigned long nv = n24;
        if (nv > 0) {
            tmp.SetMaxSize(nv);
        }
        tmp.PrivateSetSize(nv);

        // per vertex: the list of neighbouring vertex indices (entry = two u16: vertex, neighbour)
        unsigned long i = 0;
        unsigned long j = 0;
        while (i < n3C) {
            unsigned short* ent = (unsigned short*)((char*)p40 + j);
            VIN* vin = &tmp.data[ent[0]];
            bool ok;
            if (vin->data == 0 || vin->count == vin->max) {
                unsigned long nm;
                GROW_MAX(vin->max, nm);
                ok = ((TOOvector<unsigned short, unsigned long, 0>*)vin)->SetMaxSize(nm);
            } else {
                ok = true;
            }
            if (ok) {
                vin->data[vin->count] = ent[1];
                unsigned long nc = vin->count + 1;
                if (nc > vin->max) {
                    ((TOOvector<unsigned short, unsigned long, 0>*)vin)->SetMaxSize(nc);
                }
                vin->count = nc;
            }
            i++;
            j += 4;
        }

        K3D_computeBasicNormalInfo* info = (K3D_computeBasicNormalInfo*)fn_8001CBD8(lbl_804A807C, 0x24);
        if (info != 0) {
            info->mand.data = 0;
            info->mand.count = 0;
            info->mand.max = 0;
            info->add.data = 0;
            info->add.count = 0;
            info->add.max = 0;
            info->pos.data = 0;
            info->pos.count = 0;
            info->pos.max = 0;
            info->mand.SetMaxSize(0xc8);
            info->add.SetMaxSize(0xc8);
            info->pos.SetMaxSize(0xc8);
        }
        p38 = info;

        // every triangle of every element: gather the neighbour lists of its three vertices (at most 7 entries,
        // the first three in a3, the rest in a4) and append one record to each of the three tables
        for (K3D_geometric_tt_Element<char>* e = els; e < elsEnd; e = (K3D_geometric_tt_Element<char>*)((char*)e + 0x18)) {
            unsigned long cnt = e->count;
            unsigned short* tri = (unsigned short*)e->p08;
            unsigned short* triEnd = (unsigned short*)((char*)e->p08 + cnt * 12);
            while (tri < triEnd) {
                K3D_computeBasicNormalInfo* inf = (K3D_computeBasicNormalInfo*)p38;
                unsigned short ea = tri[0];
                unsigned short eb = tri[1];
                unsigned short ec = tri[2];
                unsigned short cnt16 = 0;
                unsigned short a3[4];
                unsigned short a4[4];
                for (unsigned long k = 0; k < 3; k++) {
                    VIN* vin = &tmp.data[tri[k]];
                    unsigned long vc = vin->count;
                    for (unsigned long q = 0; q < vc; q++) {
                        unsigned short v = vin->data[q];
                        if (cnt16 < 3) {
                            a3[cnt16] = v;
                            cnt16++;
                        } else if (cnt16 < 7) {
                            a4[cnt16 - 3] = v;
                            cnt16++;
                        }
                    }
                }

                // TriPos record {a, b, c, gathered count}
                {
                    bool ok;
                    if (inf->pos.data == 0 || inf->pos.count == inf->pos.max) {
                        unsigned long nm;
                        GROW_MAX(inf->pos.max, nm);
                        ok = inf->pos.SetMaxSize(nm);
                    } else {
                        ok = true;
                    }
                    if (ok) {
                        K3D_computeBasicNormalInfo::TriPos* t = &inf->pos.data[inf->pos.count];
                        t->a = ea;
                        t->b = eb;
                        t->c = ec;
                        t->n = cnt16;
                        unsigned long nc = inf->pos.count + 1;
                        if (nc > inf->pos.max) {
                            inf->pos.SetMaxSize(nc);
                        }
                        inf->pos.count = nc;
                    }
                }
                // TriMandatoryNormals record = a3[0..2]
                {
                    bool ok;
                    if (inf->mand.data == 0 || inf->mand.count == inf->mand.max) {
                        unsigned long nm;
                        GROW_MAX(inf->mand.max, nm);
                        ok = inf->mand.SetMaxSize(nm);
                    } else {
                        ok = true;
                    }
                    if (ok) {
                        K3D_computeBasicNormalInfo::TriMandatoryNormals* m = &inf->mand.data[inf->mand.count];
                        *(unsigned long*)m = *(unsigned long*)a3;
                        m->v[2] = a3[2];
                        unsigned long nc = inf->mand.count + 1;
                        if (nc > inf->mand.max) {
                            inf->mand.SetMaxSize(nc);
                        }
                        inf->mand.count = nc;
                    }
                }
                // TriAdditionalNormals record = a4[0..3]
                {
                    bool ok;
                    if (inf->add.data == 0 || inf->add.count == inf->add.max) {
                        unsigned long nm;
                        GROW_MAX(inf->add.max, nm);
                        ok = inf->add.SetMaxSize(nm);
                    } else {
                        ok = true;
                    }
                    if (ok) {
                        K3D_computeBasicNormalInfo::TriAdditionalNormals* ad = &inf->add.data[inf->add.count];
                        *(unsigned long*)ad = *(unsigned long*)a4;
                        *(unsigned long*)((char*)ad + 4) = *(unsigned long*)(a4 + 2);
                        unsigned long nc = inf->add.count + 1;
                        if (nc > inf->add.max) {
                            inf->add.SetMaxSize(nc);
                        }
                        inf->add.count = nc;
                    }
                }
                tri = (unsigned short*)((char*)tri + 12);
            }
        }

        K3D_computeBasicNormalInfo* fin = (K3D_computeBasicNormalInfo*)p38;
        unsigned long pc = fin->pos.count;
        fin->pos.SetMaxSize(pc);
        fin->mand.SetMaxSize(pc);
        fin->add.SetMaxSize(pc);
    }

    K3D_computeBasicNormalInfo* info2 = (K3D_computeBasicNormalInfo*)p38;
    if (info2 != 0) {
        K3D_computeBasicNormalInfo::TriPos* pp = info2->pos.data;
        K3D_computeBasicNormalInfo::TriPos* ppEnd = (K3D_computeBasicNormalInfo::TriPos*)((char*)pp + info2->pos.count * 8);
        K3D_computeBasicNormalInfo::TriMandatoryNormals* mp = info2->mand.data;
        K3D_computeBasicNormalInfo::TriAdditionalNormals* ap = info2->add.data;
        while (pp < ppEnd) {
            unsigned short a = pp->a;
            unsigned short b = pp->b;
            unsigned short c = pp->c;
            long extra = (long)pp->n - 4;
            MTH_tt_Vector3 t1;
            MTH_tt_Vector3 t2;
            MTH_tt_Vector3 t3;
            fn_80010CE0(&t1, &in[a], &in[b]);
            fn_80010CE0(&t2, &in[a], &in[c]);
            MTH_Vec3CrossProduct(&t3, &t1, &t2);
            for (long k = extra; k >= 0; k--) {
                MTH_Vec3AddEqual(&out[ap->v[k]], &t3);
            }
            MTH_Vec3AddEqual(&out[mp->v[0]], &t3);
            MTH_Vec3AddEqual(&out[mp->v[1]], &t3);
            MTH_Vec3AddEqual(&out[mp->v[2]], &t3);
            pp++;
            mp++;
            ap++;
        }
    } else {
        for (K3D_geometric_tt_Element<char>* e = els; e < elsEnd; e = (K3D_geometric_tt_Element<char>*)((char*)e + 0x18)) {
            unsigned long cnt = e->count;
            unsigned short* tri = (unsigned short*)e->p08;
            unsigned short* triEnd = (unsigned short*)((char*)e->p08 + cnt * 12);
            while (tri < triEnd) {
                unsigned short a = tri[0];
                unsigned short b = tri[1];
                unsigned short c = tri[2];
                MTH_tt_Vector3 t1;
                MTH_tt_Vector3 t2;
                MTH_tt_Vector3 t3;
                fn_80010CE0(&t1, &in[a], &in[b]);
                fn_80010CE0(&t2, &in[a], &in[c]);
                MTH_Vec3CrossProduct(&t3, &t1, &t2);
                MTH_Vec3AddEqual(&out[a], &t3);
                MTH_Vec3AddEqual(&out[b], &t3);
                MTH_Vec3AddEqual(&out[c], &t3);
                tri = (unsigned short*)((char*)tri + 12);
            }
        }
    }

    for (MTH_tt_Vector3* o = out; o < outEnd; o++) {
        MTH_Vec3NormalizeEqual(o);
    }
}

// ---- fn_80252870 (0x80252870, 292 bytes): copies the vertex normals into out; packed (flag 0x800) normals are
// three signed bytes each, scaled by 1/64.
// NONMATCHING: 93% register order of the packed-normal loop (cursor and output pointers)
extern "C" void fn_80252870(K3D_geometric* g, MTH_tt_Vector3* out) {
    MEM_M_clearmemDC(out, g->n30 * 12);
    if (g->f20 & 0x800) {
        unsigned char* src = g->p34;
        unsigned char* end = src + g->n30 * 3;
        while (src < end) {
            unsigned char* cur = src;
            MTH_tt_Vector3* d = out;
            src += 3;
            d->x = 0.015625f * (float)(signed char)cur[0];
            d->y = 0.015625f * (float)(signed char)cur[1];
            d->z = 0.015625f * (float)(signed char)cur[2];
            out++;
        }
    } else {
        memcpy(out, g->p34, g->n30 * 12);
    }
}

// ---- K3D_geometric::DefaultInit (0x80252BA4, 216 bytes) ----
void K3D_geometric::DefaultInit() {
    f08 = 1;
    p38 = 0;
    f20 = 0;
    n24 = 0;
    vtx28 = 0;
    p2C = 0;
    n30 = 0;
    p34 = 0;
    n3C = 0;
    p40 = 0;
    n4C = 0;
    n54 = 0;
    p50 = 0;
    p58 = 0;
    n5C = 0;
    p60 = 0;
    n44 = 0;
    recs48 = 0;
    list64 = 0;
    octree68 = 0;
    f6C = 0;
    f80 = 0;
    f70 = 0;
    f74 = 0;
    f78 = 0;
    f7C = 0;
    p94 = 0;
    p9C = 0;
    p98 = 0;
    fB4 = 0;
    fA0 = 0;
    fA8 = 0;
    fA4 = 0;
    fAC = 0;
    fB0 = 0;
    memset(p84, 0, 12);
    bv14 = 0;
    iB8 = -1;
}

// ---- constructors / destructor (0x80252C7C, 0x80252CC8, 0x80252D3C) ----
K3D_geometric::K3D_geometric() {
    fn_8022ACC8(p84);
    DefaultInit();
}

// NONMATCHING: 86% the target has no vtable store before the sub-object dtor (member dtor and base dtor match)
K3D_geometric::~K3D_geometric() {
    if ((char*)&p84 != 0) {
        fn_8022ACD8(&p84, -1);
    }
}

K3D_geometric::K3D_geometric(BV_BoundingVolume* bv) {
    fn_8022ACC8(p84);
    DefaultInit();
    bv14 = bv;
}

extern "C" void* __ct__13K3D_geometricFP17BV_BoundingVolume(void* self, BV_BoundingVolume* bv);

// ---- K3D_geometric::po_Duplicate (0x80252D90, 1232 bytes): static, returns a copy of orig ----
// NONMATCHING: 85% register allocation and scheduling of the element and node copies (logic matches)
K3D_geometric* K3D_geometric::po_Duplicate(const K3D_geometric* orig) {
    // virtual call on the bounding volume (slot 0 at vtable + 8, vptr at +4)
    void* bvObj = orig->bv14;
    void* bvNew = ((void* (*)(void*))(*(void**)((char*)*(void**)((char*)bvObj + 4) + 8)))(bvObj);
    K3D_geometric* dup = (K3D_geometric*)K3D_AllocEx(0xBC);
    if (dup != 0) {
        dup = (K3D_geometric*)__ct__13K3D_geometricFP17BV_BoundingVolume(dup, (BV_BoundingVolume*)bvNew);
    }
    dup->b_Create(orig->n24, orig->n30, orig->n3C, orig->n4C, orig->n5C, orig->n44, orig->n54, orig->f20, 0);
    dup->f90 = orig->f90;
    dup->f0A = orig->f0A;
    dup->f0C = orig->f0C;
    K3D_VertexFormatManager* vfm = *(K3D_VertexFormatManager**)(lbl_8054E178 + 0x19E58);
    vfm->SetVertexFormat(&dup->p9C, orig->p9C);
    dup->p98 = fn_80276030(orig->p98);

    K3D_geo_sub94* sub = (K3D_geo_sub94*)K3D_AllocEx(0x34);
    K3D_geo_sub94* src = (K3D_geo_sub94*)orig->p94;
    if (sub != 0) {
        sub->w00 = src->w00;
        sub->w04 = src->w04;
        sub->w08 = src->w08;
        sub->w0C = src->w0C;
        sub->w10 = src->w10;
        sub->w14 = src->w14;
        sub->w18 = src->w18;
        sub->w1C = src->w1C;
        sub->w20 = src->w20;
        sub->b24 = src->b24;
        sub->w28 = src->w28;
        sub->w2C = src->w2C;
        sub->w30 = src->w30;
    }
    sub->w28 = (unsigned long)fn_800401B0(lbl_804A807C, sub->w14, 0x20, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
    memcpy((void*)sub->w28, (void*)src->w28, sub->w14);
    dup->p94 = sub;

    if (dup->n24 != 0) {
        memcpy(dup->vtx28, orig->vtx28, dup->n24 * 12);
    }
    if (dup->n30 != 0) {
        UniqueNormalArray* ua = UniqueNormalArray::po_GetInstance();
        unsigned long sharedFlag = 0;
        if (((unsigned long*)ua)[1] != 0) {
            sharedFlag = orig->f20 & 0x40000;
        }
        if (sharedFlag != 0) {
            dup->p34 = orig->p34;
        } else {
            unsigned long sz = (dup->f20 & 0x800) ? 3 : 12;
            memcpy(dup->p34, orig->p34, dup->n30 * sz);
        }
    }
    if (dup->n3C != 0) {
        memcpy(dup->p40, orig->p40, dup->n3C << 2);
    }
    if (dup->n4C != 0) {
        unsigned long sz = (dup->f20 & 0x1000) ? 4 : 8;
        memcpy(dup->p50, orig->p50, dup->n4C * sz);
    }
    if (dup->n54 != 0) {
        unsigned long sz = (dup->f20 & 0x2000) ? 4 : 8;
        memcpy(dup->p58, orig->p58, dup->n54 * sz);
    }
    if (dup->n5C != 0) {
        memcpy(dup->p60, orig->p60, dup->n5C * 0x18);
        unsigned long off = 0;
        for (unsigned long i = 0; i < dup->n5C; i++) {
            K3D_geometric_tt_Element<char>* de = (K3D_geometric_tt_Element<char>*)((char*)dup->p60 + off);
            K3D_geometric_tt_Element<char>* oe = (K3D_geometric_tt_Element<char>*)((char*)orig->p60 + off);
            b_CreateElement__13K3D_geometricFP27K3D_geometric_tt_ElementIT_Ul(dup, de, 0);
            de->u04 = oe->u04;
            memcpy(de->p08, oe->p08, de->count * 12);
            if (de->p0C != 0) {
                memcpy(de->p0C, oe->p0C, de->count * 12);
            }
            if (de->p10 != 0) {
                memcpy(de->p10, oe->p10, de->count * 6);
            }
            off += 0x18;
        }
    }
    if (orig->f80 != 0) {
        fn_80251854(dup);
    }
    if (dup->n44 != 0) {
        unsigned long off = 0;
        for (unsigned long i = 0; i < dup->n44; i++) {
            GeoRec* sr = (GeoRec*)((char*)orig->recs48 + off);
            if (sr->a04 != 0) {
                ((GeoRec*)((char*)dup->recs48 + off))->a00 = sr->a00;
                ((GeoRec*)((char*)dup->recs48 + off))->a08 = sr->a08;
                ((GeoRec*)((char*)dup->recs48 + off))->a04 = sr->a04;
                ((GeoRec*)((char*)dup->recs48 + off))->a0C = (unsigned long*)K3D_AllocEx(((GeoRec*)((char*)dup->recs48 + off))->a04 << 2);
                memcpy(((GeoRec*)((char*)dup->recs48 + off))->a0C, sr->a0C, ((GeoRec*)((char*)dup->recs48 + off))->a04 << 2);
            }
            off += 0x14;
        }
    }
    dup->list64 = 0;
    GOM_node_* prev = 0;
    GOM_node_* node = orig->list64;
    while (node != 0) {
        GOM_node_* nn = ((GOM_node_* (*)(void*))(*(void**)((char*)*(void**)node + 0x14)))(node);
        if (prev == 0) {
            dup->list64 = nn;
        } else {
            prev->next = nn;
        }
        nn->owner = dup;
        prev = nn;
        node = node->next;
    }
    return dup;
}

// ---- K3D_geometric::FreeMesh (0x80253260, 320 bytes) ----
// NONMATCHING: 95% register order of the zeroing stores
void K3D_geometric::FreeMesh() {
    InvalidateAllColorVertexBuffer();
    RemoveVertexBuffers();
    if (p2C != 0) {
        K3D_Free(p2C);
    }
    if (p40 != 0) {
        K3D_Free(p40);
    }
    GeoRec* recs = recs48;
    vtx28 = 0;
    p2C = 0;
    p34 = 0;
    p40 = 0;
    n24 = 0;
    n30 = 0;
    n3C = 0;
    p50 = 0;
    n4C = 0;
    p58 = 0;
    n54 = 0;
    if (recs != 0) {
        for (unsigned long i = 0; i < n44; i++) {
            K3D_Free(recs[i].a0C);
        }
        K3D_Free(recs48);
    }
    recs48 = 0;
    n44 = 0;
    void* els = p60;
    if (els != 0) {
        char* end = (char*)els + n5C * 0x18;
        for (char* e = (char*)els; e < end; e += 0x18) {
            DestroyElement__13K3D_geometricFP27K3D_geometric_tt_ElementIT_((K3D_geometric_tt_Element<char>*)e);
        }
        K3D_Free(els);
    }
    p60 = 0;
    n5C = 0;
    f20 = 0;
}

// ---- K3D_geometric::DestroyContent (0x802533A0, 200 bytes): static, releases everything but the sub-object ----
// NONMATCHING: 91% register allocation around the list walk and the release calls
void K3D_geometric::DestroyContent(K3D_geometric* g) {
    g->ProximityDestroy();
    g->GMatDestroy();
    g->BasicNormalInfoDestroy();
    g->FreeMesh();
    GOM_node_* node = g->list64;
    while (node != 0) {
        GOM_node_* nx = node->next;
        ((void (*)(void*))(*(void**)((char*)*(void**)node + 0x20)))(node);
        node = nx;
    }
    g->list64 = 0;
    if (g->octree68 != 0) {
        fn_802A14F4(g->octree68);
        __dt__20K3D_geometric_OctreeFv(g->octree68, 1);
    }
    g->octree68 = 0;
    if (g->bv14 != 0) {
        g->bv14->Release();
        g->bv14 = 0;
    }
    K3D_VertexFormatManager* vfm = *(K3D_VertexFormatManager**)(lbl_8054E178 + 0x19E58);
    vfm->ReleaseVertexFormat(g->p9C);
    g->p9C = 0;
}

// ---- K3D_geometric::Destroy (0x80253468, 92 bytes) ----
void K3D_geometric::Destroy() {
    if (fn_80031E0C()) {
        DestroyContent(this);
        delete this;
    }
}

// virtual slot lookup: slot byte offset (8 + 4 * index) from the vptr at +0 of the object
inline void* VSlot(void* obj, unsigned long off) { return *(void**)((char*)*(void**)obj + off); }

// ---- K3D_geometric::Reinit (0x802534C4, 100 bytes): resets every geometry modifier of the list (slot 5) ----
// NONMATCHING: 92% the vptr load is hoisted before the argument moves of the virtual call
void K3D_geometric::Reinit(K3D_VisualInstance* vi) {
    fn_80264408(this);
    ProximityNavNodeDestroy();
    GOM_node_* node = list64;
    while (node != 0) {
        ((void (*)(void*, void*))VSlot(node, 0x1c))(node, vi);
        node = node->next;
    }
}

// ---- K3D_geometric::UseIt (0x80253528, 92 bytes): calls UseIt (slot 14) on every geometry modifier ----
// NONMATCHING: 91% the vptr load is hoisted before the argument moves of the virtual call
void K3D_geometric::UseIt(K3D_VisualInstance* vi, unsigned long n) {
    GOM_node_* node = list64;
    while (node != 0) {
        ((void (*)(void*, void*, unsigned long))VSlot(node, 0x40))(node, vi, n);
        node = node->next;
    }
}

// fn_80253584 (4 bytes): empty function
extern "C" void fn_80253584() {}

// ---- K3D_geometric::b_CreateElement (0x80253588, 360 bytes): member template in the source; the engine symbol is
// the unscoped name below, so it is written as an extern "C" function with the same register arguments (this, e, flag) ----
// NONMATCHING: 92% register allocation in the allocation chain
extern "C" bool b_CreateElement__13K3D_geometricFP27K3D_geometric_tt_ElementIT_Ul(K3D_geometric* self,
                                                                                 K3D_geometric_tt_Element<char>* e,
                                                                                 unsigned long flag) {
    unsigned long n = e->count;
    e->p0C = 0;
    e->p10 = 0;
    if (n == 0) {
        e->p08 = 0;
        return true;
    }
    e->p08 = K3D_AllocEx(n * 12);
    if (e->p08 == 0) {
        return false;
    }
    memset(e->p08, 0, e->count * 12);
    if ((flag != 0 && (e->u06 & 0x8) != 0) || (self->f20 & 0x4000) != 0) {
        e->p0C = K3D_AllocEx(e->count * 12);
        if (e->p0C == 0) {
            return false;
        }
        memset(e->p0C, 0, e->count * 12);
    }
    if ((e->u06 & 0x20) != 0) {
        e->p10 = K3D_AllocEx(e->count * 6);
        if (e->p10 == 0) {
            return false;
        }
        memset(e->p10, 0, e->count * 6);
    }
    return true;
}

// ---- K3D_geometric::DestroyElement (0x802536F0, 96 bytes): static member, written as extern "C" (see above) ----
extern "C" void DestroyElement__13K3D_geometricFP27K3D_geometric_tt_ElementIT_(K3D_geometric_tt_Element<char>* e) {
    K3D_Free(e->p08);
    e->p08 = 0;
    K3D_Free(e->p0C);
    e->p0C = 0;
    K3D_Free(e->p10);
    e->p10 = 0;
}

// fn_80253750 (8 bytes): element count
extern "C" unsigned long fn_80253750(K3D_geometric* g) {
    return g->n5C;
}

// ---- K3D_geometric::pt_GetElement (0x80253758, 16 bytes) ----
void* K3D_geometric::pt_GetElement(unsigned long i) {
    return (char*)p60 + i * 0x18;
}

// fn_80253768 (4 bytes): tail call of po_Duplicate on the same object
extern "C" K3D_geometric* fn_80253768(const K3D_geometric* self) {
    return K3D_geometric::po_Duplicate(self);
}

// fn_8025376C (4 bytes): empty function
extern "C" void fn_8025376C() {}
