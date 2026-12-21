// K3D_geometric (geometry buffer) functions 0x80250F54-0x80251F34 (packet D0247): redirect of the geometry
// data, cleaning, GOM list lookups, template lookup, triangle count, bounding box and octree build,
// geometry modifiers, the GMat table, vertex and face normals and the basic-normal info buffer.
#include "LyN/lyn.h"

struct K3D_geometric;
struct K3D_VisualInstance;
struct MTH_tt_TrMatrix;

extern char lbl_804A807C[0x480];                            // K3D heap
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* user);
extern "C" long fn_800179D0(void* pool, unsigned long n);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                                              // zero a vector
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3NormalizeEqual(MTH_tt_Vector3* v);
void MTH_Vec3AddEqual(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);

// K3D state root (lbl_8054E178): only the offsets these functions read.
struct K3D_S_ {
    char p0[0x430];
    K3D_VisualInstance* vi430;                              // +0x430 current visual instance
    char p1[0x454 - 0x434];
    void* t454;                                             // +0x454 template table (u16 count at +2)
    char p2[0x8e0 - 0x458];
    void* o8e0;                                             // +0x8E0 renderer object of the geometry copy
    char p3[0xd2c - 0x8e4];
    unsigned long frame;                                    // +0xD2C frame counter
};
extern K3D_S_* lbl_8054E178;
extern float lbl_8054F060;                                  // 0.0f

// Oriented bounding box (0x28 bytes, vptr at +0x04). Virtual slot 24 (+0x68) fits the box to a point set.
class BV_OOBox {
public:
    unsigned long f00;                                      // +0x00
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void Fit(MTH_tt_Vector3* pts, unsigned long n);  // slot 24 (+0x68)
    char p08[0x28 - 0x08];
    BV_OOBox();
    static void* operator new(unsigned long size, void* p) { (void)size; return p; }
};

extern "C" long fn_800179D0(void* vec, unsigned long n);  // TOOvector<PoolHeader*>::SetMaxSize

// Pool of fixed-size items (lbl_8054DB48 = TOOdynpool<BV_OOBox>): a TOOvector of pages plus the number of
// items and the alignment of a new page. A page header (0x10 bytes, padded to the alignment) precedes its
// items; free items are chained by index in their first word (-1 ends the list).
template <class T>
class TOOdynpool {
public:
    class PoolHeader {
    public:
        unsigned long freeHead;                             // +0x00
        unsigned long n;                                    // +0x04
        unsigned long used;                                 // +0x08
        T* items;                                           // +0x0C
        T* po_AllocItem();
        inline PoolHeader(T* buf, unsigned long cnt);       // builds the free list 0, 1, .., cnt-1, -1
        static void* operator new(unsigned long, void* p) { return p; }
    };
    PoolHeader** data;                                      // +0x00
    unsigned long count;                                    // +0x04
    unsigned long max;                                      // +0x08
    unsigned long n;                                        // +0x0C items per page
    unsigned long align;                                    // +0x10
    inline T* po_Alloc();                                   // operator new of the pooled class
};
extern TOOdynpool<BV_OOBox>* lbl_8054DB48;

// Redirect table at +0x94 (fn_80245AD0 / fn_80245BF4 read the same table).
struct GeoMap_ {
    unsigned long o0, o4, o8, oC, o10;
    char p14[8];
    unsigned long w1c;                                      // +0x1C (low bits forced on when cleaned)
};
struct GeoHdr_ { unsigned long flags; };                    // +0x9C header; word 0 = redirect flags
struct GeoAux_ { char p0[0x14]; unsigned long w14; };       // +0x98 auxiliary block

// Element (0x18 bytes): triangle list of one sub-mesh.
struct K3D_geoTri_ { unsigned short a, b, c; unsigned short p6[3]; };   // 0x0C bytes per triangle
struct K3D_geoElem_ {
    unsigned long count;                                    // +0x00 triangle count
    unsigned short id;                                      // +0x04
    unsigned short p6;
    K3D_geoTri_* tris;                                      // +0x08
    MTH_tt_Vector3* nrm;                                    // +0x0C face normals (0x0C each)
    char p10[8];
};
// GMat table entry (0x08 bytes).
struct K3D_geoGMat_ { unsigned long count; unsigned char* data; };

// Skin GOM (type 2): four 0x24-byte records (float at +0x68 + i*0x24, flags at +0x6C + i*0x24).
struct K3D_skinRec_ { float w; unsigned long flags; char p08[0x24 - 8]; };
struct K3D_skinGOM_ { char p0[0x68]; K3D_skinRec_ recs[4]; };
// Template lookup result (fn_8022AAD8): u16 count at +2, pointer array at +0x0C.
struct K3D_tplList_ { char p0[2]; unsigned short n2; char p4[8]; void** arr; };

// Template object (virtual slot 16 = +0x48 returns its name; flag word at +4, bit 0: skipped).
class K3D_tplObj_ {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual const char* Name();                             // slot 16 (+0x48)
    unsigned long f04;
};

// GOM object as seen from the geometry list. Virtual slots: 4 = type, 10 = Apply, 11 = UnApply.
class GOM_geo_ {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual long Type();                                    // slot 4 (+0x18)
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void Apply();                                   // slot 10 (+0x30)
    virtual void UnApply();                                 // slot 11 (+0x34)
    unsigned long f04;                                      // +0x04 flags (bit 0: skipped)
    GOM_geo_* next;                                         // +0x08
    K3D_geometric* geo;                                     // +0x0C
};

enum GOM_Type { GOM_Type_none = 0 };

class UniqueNormalArray {
public:
    static UniqueNormalArray* po_GetInstance();
};
extern "C" void* fn_802A39D4(UniqueNormalArray* a);        // returns the quantised normal table

extern "C" void fn_80245AD0(void* o, void* map, unsigned long* out, unsigned long mode);
extern "C" void fn_80245BF4(void* o, void* map, unsigned long mode);
extern "C" void fn_80276D9C(void* aux);
extern "C" void fn_80276D50(void* aux);
extern "C" void fn_80276978(void* aux);
extern "C" K3D_tplList_* fn_8022AAD8(void* t454, unsigned long i, unsigned long id, K3D_VisualInstance* vi);
struct K3D_geometric_tt_ElementIT_;
// Octree of a geometry (0x20 bytes, built by Build over the vertices and the elements).
class K3D_geometric_Octree {
public:
    char p00[0x18];
    unsigned short n18;                                     // +0x18 node count (0: nothing was built)
    char p1a[0x20 - 0x1a];
    void Build(unsigned long mode, unsigned long nVerts, MTH_tt_Vector3* verts, unsigned long nElems,
               K3D_geometric_tt_ElementIT_* elems);
};
extern "C" K3D_geometric_Octree* __ct__20K3D_geometric_OctreeFv(void* p);   // returns this
extern "C" void __dt__20K3D_geometric_OctreeFv(void* p, int flag);

// Template vector (data, count, max): the element type and the dtor/SetMaxSize follow the asm.
template <class T, class U, int N>
class TOOvector {
public:
    T* data;                                                // +0x00
    U count;                                                // +0x04
    U max;                                                  // +0x08
    ~TOOvector();
    bool SetMaxSize(U n);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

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

// Basic-normal info (0x24 bytes), allocated per geometry (K3D_geometric +0x38).
class K3D_computeBasicNormalInfo {
public:
    struct TriMandatoryNormals { char p[6]; };
    struct TriAdditionalNormals { char p[8]; };
    struct TriPos { char p[8]; };
    TOOvector<TriMandatoryNormals, unsigned long, 0> triMan;     // +0x00
    TOOvector<TriAdditionalNormals, unsigned long, 0> triAdd;    // +0x0C
    TOOvector<TriPos, unsigned long, 0> triPos;                  // +0x18
    ~K3D_computeBasicNormalInfo() {}
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

class K3D_geometric {
public:
    char p00[0x0a];
    unsigned short f0a;                                     // +0x0A (bit 0: skip ComputeBV's box update)
    char p0c[0x14 - 0x0c];
    BV_OOBox* bv14;                                         // +0x14 bounding box
    char p18[0x20 - 0x18];
    unsigned long flags20;                                  // +0x20 (0x4000 face normals, 0x8000 no octree,
                                                            //        0x40000 global normals)
    unsigned long nVerts;                                   // +0x24
    MTH_tt_Vector3* verts;                                  // +0x28
    MTH_tt_Vector3* vnrm;                                   // +0x2C vertex normals (lazy)
    unsigned long n30;                                      // +0x30 (= nVerts after SynchroniseITindex)
    GOM_geo_* gomInst;                                      // +0x34
    K3D_computeBasicNormalInfo* bni;                        // +0x38
    unsigned long n3c;                                      // +0x3C (= nVerts after SynchroniseITindex)
    unsigned short* itIdx;                                  // +0x40 (SynchroniseITindex: 2 ushorts per vertex)
    unsigned long n44;                                      // +0x44 record count
    char* recs48;                                           // +0x48 records (0x14 each)
    char p4c[0x50 - 0x4c];
    void* f50;                                              // +0x50
    char p54[0x58 - 0x54];
    void* f58;                                              // +0x58
    unsigned long count5C;                                  // +0x5C element count
    K3D_geoElem_* elems60;                                  // +0x60 elements (0x18 each)
    GOM_geo_* gomHead;                                      // +0x64 GOM list
    K3D_geometric_Octree* octree68;                         // +0x68 octree
    char p6c[0x80 - 0x6c];
    K3D_geoGMat_* gmat80;                                   // +0x80 GMat table (count5C entries)
    char p84[0x94 - 0x84];
    GeoMap_* map94;                                         // +0x94 redirect table
    GeoAux_* aux98;                                         // +0x98 auxiliary block
    GeoHdr_* hdr9c;                                         // +0x9C redirect header
    char pa0[0xb8 - 0xa0];
    unsigned long stamp;                                    // +0xB8 frame stamp of the last clean

    void RedirectGeometricData();
    int CleanIfOld(unsigned long force);
    bool b_AreGlobalNormalsAllowed();
    bool b_AreGlobalNormalsAllowed4Skin();
    void InvalidateAllColorVertexBuffer();
    GOM_geo_* po_GetGOM(GOM_Type type, unsigned long n);
    void* FindTemplate(const char* name);
    unsigned long u32_GetNumberOfTriangles();
    void SynchroniseITindex();
    void ComputeBV(MTH_tt_Vector3* a, MTH_tt_TrMatrix* b);
    void ComputeThings(unsigned long build, unsigned long unused);
    void ApplyGeometryModifiers(unsigned long force);
    void UnApplyGeometryModifiers(unsigned long force);
    void GMatDestroy();
    unsigned short GMatID(unsigned long mode, unsigned long elem, unsigned long idx);
    void ComputeVertexNormals(MTH_tt_Vector3* normals, MTH_tt_Vector3* v);
    MTH_tt_Vector3* pt_GetVertexNormals();
    bool AllocFaceNormals();
    void ComputeFaceNormals();
    void BasicNormalInfoDestroy();
};

// Unnamed helpers of this packet.
extern "C" long fn_8025119C(K3D_geometric* self, long key);
extern "C" long fn_80251254(K3D_geometric* self, void* g);
extern "C" void fn_80251854(K3D_geometric* self);

// ---------------------------------------------------------------------------------------------------------
// 0x80250F54: redirect the geometry data through the table at +0x94 (fn_80245AD0 writes the copy).
void K3D_geometric::RedirectGeometricData() {
    if (map94 == 0) {
        return;
    }
    unsigned long flags = hdr9c->flags;
    if (verts != 0) {
        fn_800403C4(lbl_804A807C, verts);
        verts = 0;
    }
    if (gomInst != 0) {
        fn_800403C4(lbl_804A807C, gomInst);
        gomInst = 0;
    }
    if (f50 != 0) {
        fn_800403C4(lbl_804A807C, f50);
        f50 = 0;
    }
    if (f58 != 0) {
        fn_800403C4(lbl_804A807C, f58);
        f58 = 0;
    }
    unsigned long out;
    fn_80245AD0(lbl_8054E178->o8e0, map94, &out, 0);
    if (flags & 1) {
        verts = (MTH_tt_Vector3*)out;
    }
    if (flags & 2) {
        f50 = (void*)(out + map94->o0);
    }
    if (flags & 4) {
        f58 = (void*)(out + map94->o4);
    }
    if (flags & 0x10) {
        if (b_AreGlobalNormalsAllowed()) {
            gomInst = (GOM_geo_*)fn_802A39D4(UniqueNormalArray::po_GetInstance());
            flags20 |= 0x40000;
        } else {
            gomInst = (GOM_geo_*)(out + map94->o10);
        }
    }
    fn_80245BF4(lbl_8054E178->o8e0, map94, 0);
}

// 0x802510DC: clean the derived data when it is older than 300 frames (or when forced).
int K3D_geometric::CleanIfOld(unsigned long force) {
    if (force != 0 || (lbl_8054E178->frame - stamp) > 0x12c) {
        stamp = 0xFFFFFFFF;
        InvalidateAllColorVertexBuffer();
        if (map94 != 0) {
            map94->w1c = (map94->w1c & 0xC0000000UL) | 0x3FFFFFFF;
        }
        if (aux98 != 0) {
            if ((aux98->w14 >> 16) & 0xFF) {
                fn_80276D9C(aux98);
            } else {
                fn_80276D50(aux98);
            }
            if (force != 0) {
                fn_80276978(aux98);
            }
        }
        return 1;
    }
    return 0;
}

// 0x8025119C: index of the record whose first word equals key, or -1.
extern "C" long fn_8025119C(K3D_geometric* self, long key) {
    unsigned long i;
    for (i = 0; i < self->n44; i++) {
        if (*(long*)(self->recs48 + i * 0x14) == key) {
            return (long)i;
        }
    }
    return -1;
}

// 0x802511E0: n-th GOM of the given type in the list (n counts the matches before it).
GOM_geo_* K3D_geometric::po_GetGOM(GOM_Type type, unsigned long n) {
    for (GOM_geo_* g = gomHead; g != 0; g = g->next) {
        if (g->Type() == (long)type) {
            if (n == 0) {
                return g;
            }
            n--;
        }
    }
    return 0;
}

// 0x80251254: true when g is in the GOM list.
extern "C" long fn_80251254(K3D_geometric* self, void* g) {
    for (GOM_geo_* p = self->gomHead; p != 0; p = p->next) {
        if ((void*)p == g) {
            return 1;
        }
    }
    return 0;
}

// 0x80251280: the skin GOM (type 2) has four 0x24-byte influence records; global normals are refused when a
// record before the first zero weight (record 0 always counts) has flag 0x10000. No skin GOM: allowed.
bool K3D_geometric::b_AreGlobalNormalsAllowed4Skin() {
    K3D_skinGOM_* g = (K3D_skinGOM_*)po_GetGOM((GOM_Type)2, 0);
    if (g != 0) {
        for (unsigned long i = 0; i < 4; i++) {
            if (i != 0) {
                float w = g->recs[i].w;
                if (w == lbl_8054F060) {
                    break;
                }
            }
            if (g->recs[i].flags & 0x10000) {
                return false;
            }
        }
    }
    return true;
}

// 0x80251308: find the template object of this element list whose name equals name.
void* K3D_geometric::FindTemplate(const char* name) {
    if (lbl_8054E178->t454 != 0 && ((unsigned short*)lbl_8054E178->t454)[1] != 0) {
        K3D_tplList_* list;
        K3D_geoElem_* e = elems60;
        K3D_geoElem_* end = elems60 + count5C;
        K3D_tplObj_* obj;
        unsigned long j;
        unsigned long i = 0;
        for (; e < end; e++, i++) {
            list = fn_8022AAD8(lbl_8054E178->t454, i, e->id, lbl_8054E178->vi430);
            if (list == 0) {
                continue;
            }
            for (j = 0; j < list->n2; j++) {
                obj = (K3D_tplObj_*)list->arr[j];
                if (obj == 0 || (obj->f04 & 1)) {
                    continue;
                }
                if (name == obj->Name()) {
                    return obj;
                }
            }
        }
    }
    return 0;
}

// 0x80251400: total triangle count over the elements.
unsigned long K3D_geometric::u32_GetNumberOfTriangles() {
    K3D_geoElem_* e = elems60;
    K3D_geoElem_* end = elems60 + count5C;
    unsigned long sum = 0;
    for (; e < end; e++) {
        sum += e->count;
    }
    return sum;
}

// 0x80251448: fill the index table (two ushorts per vertex) and the counts.
void K3D_geometric::SynchroniseITindex() {
    unsigned short* p = itIdx;
    for (unsigned long i = 0; i < nVerts; i++) {
        p[0] = (unsigned short)i;
        p[1] = (unsigned short)i;
        p += 2;
    }
    n30 = nVerts;
    n3c = nVerts;
}

// new BV_OOBox: TOOdynpool<BV_OOBox>::po_Alloc takes an item from the first page with a free one, otherwise
// allocates a page (header padded to the pool alignment + n items) on the K3D heap, constructs its PoolHeader in
// place and appends it to the page vector. The original nests inline functions here (heap allocation wrapper,
// PoolHeader constructor inside po_Alloc); CodeWarrior inlines nested functions with branches/loops only inside an
// always_inline region. This nested form (not the hand-expanded one) gives the original register numbering of
// `this` against the page-scan offset; the locals are declared up front in the order the allocator needs.
#pragma push
#pragma always_inline on
inline void* K3D_HeapAlloc(void* heap, unsigned long size, unsigned long align) {
    return fn_800401B0(heap, size, align, *(void**)((char*)fn_80007368(heap) + 0x24));
}
template <> inline TOOdynpool<BV_OOBox>::PoolHeader::PoolHeader(BV_OOBox* buf, unsigned long cnt) {
    unsigned long k;
    BV_OOBox* it;
    freeHead = 0;
    n = cnt;
    used = 0;
    if (buf != 0) {
        items = buf;
    } else {
        items = (BV_OOBox*)(this + 1);
    }
    it = items;
    for (k = 0; k < cnt - 1; k++) {
        *(unsigned long*)it = k + 1;
        it++;
    }
    *(long*)it = -1;
}
template <> inline BV_OOBox* TOOdynpool<BV_OOBox>::po_Alloc() {
    unsigned long al;
    unsigned long hdr;
    unsigned long c;
    unsigned long i;
    void* page;
    unsigned long size;
    unsigned long rem;
    PoolHeader* ph;
    unsigned long last;
    for (i = 0; i < count; i++) {
        BV_OOBox* p = data[i]->po_AllocItem();
        if (p != 0) {
            return p;
        }
    }
    al = align;
    rem = 0x10 % al;
    hdr = ((rem != 0) ? al - rem : 0) + 0x10;
    size = hdr + n * sizeof(BV_OOBox);
    page = K3D_HeapAlloc(lbl_804A807C, size, al);
    ph = new (page) PoolHeader((BV_OOBox*)((char*)page + hdr), n);
    long ok;
    if (data == 0 || count == max) {
        unsigned long want = (max * 3) / 2 + 4;
        if (want > max * 2) {
            want = max * 2;
        }
        if (want < 4) {
            want = 4;
        }
        ok = fn_800179D0(this, want);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        data[count] = ph;
        c = count + 1;
        if (c > max) {
            fn_800179D0(this, c);
        }
        count = c;
    }
    last = count - 1;
    return data[last]->po_AllocItem();
}
// 0x80251480: bounding box of the geometry (created from the BV pool on first use).
// NONMATCHING: 99.6% only the scratch registers of the PoolHeader constructor's arguments differ (n r4 / items r5,
// target r5 / r4); `this` and the pool locals now have the original registers. Logic verified.
void K3D_geometric::ComputeBV(MTH_tt_Vector3* a, MTH_tt_TrMatrix* b) {
    (void)a;
    (void)b;
    if (bv14 == 0) {
        bv14 = new (lbl_8054DB48->po_Alloc()) BV_OOBox;
    }
    if ((f0a & 1) == 0) {
        bv14->Fit(verts, nVerts);
    }
}
#pragma pop

// 0x8025169C: normals, bounding box and (optionally) the octree of the geometry.
void K3D_geometric::ComputeThings(unsigned long build, unsigned long unused) {
    (void)unused;
    ComputeFaceNormals();
    if (vnrm != 0) {
        ComputeVertexNormals(vnrm, 0);
    }
    ComputeBV(0, 0);
    if (build != 0 && (flags20 & 0x8000) == 0) {
        if (octree68 == 0) {
            void* heap = fn_80007368(lbl_804A807C);
            K3D_geometric_Octree* p =
                (K3D_geometric_Octree*)fn_800400DC(lbl_804A807C, 0x20, *(void**)((char*)heap + 0x24));
            if (p != 0) {
                p = __ct__20K3D_geometric_OctreeFv(p);
            }
            octree68 = p;
        }
        octree68->Build(1, nVerts, verts, count5C, (K3D_geometric_tt_ElementIT_*)elems60);
        if (octree68->n18 == 0) {
            __dt__20K3D_geometric_OctreeFv(octree68, 1);
            octree68 = 0;
        }
    }
}

// 0x80251784: apply every GOM of the list (no-op when force is set).
void K3D_geometric::ApplyGeometryModifiers(unsigned long force) {
    GOM_geo_* g = gomHead;
    if (force == 0) {
        for (; g != 0; g = g->next) {
            g->geo = this;
            if ((g->f04 & 1) == 0) {
                g->Apply();
            }
        }
    }
}

// 0x802517F0: unapply every GOM of the list (no-op when force is set).
void K3D_geometric::UnApplyGeometryModifiers(unsigned long force) {
    GOM_geo_* g = gomHead;
    if (force == 0) {
        for (; g != 0; g = g->next) {
            if ((g->f04 & 1) == 0) {
                g->UnApply();
            }
        }
    }
}

// 0x80251854: empty function (blr).
extern "C" void fn_80251854(K3D_geometric* self) {
    (void)self;
}

// 0x80251858: free the GMat table and its per-element arrays.
void K3D_geometric::GMatDestroy() {
    if (gmat80 == 0) {
        return;
    }
    for (unsigned long i = 0; i < count5C; i++) {
        fn_800403C4(lbl_804A807C, gmat80[i].data);
    }
    fn_800403C4(lbl_804A807C, gmat80);
    gmat80 = 0;
}

// 0x802518DC: entry idx of element elem (mode 0 = first ushort of a pair, mode 1 = second).
unsigned short K3D_geometric::GMatID(unsigned long mode, unsigned long elem, unsigned long idx) {
    K3D_geoGMat_* t = gmat80;
    if (t == 0) {
        return 0;
    }
    if (elem >= count5C) {
        return 0;
    }
    if (idx >= t[elem].count) {
        return 0;
    }
    switch (mode) {
    case 0:
        return *(unsigned short*)(t[elem].data + idx * 4);
    case 1:
        return *(unsigned short*)(t[elem].data + idx * 4 + 2);
    }
    return 0;
}

// 0x80251964: per-vertex normals from the triangle faces (zeroed, accumulated, normalised).
// NONMATCHING: 98.2% register numbering only (face pointer / k / this and parameters swap with the loop locals; instructions and stack layout match)
void K3D_geometric::ComputeVertexNormals(MTH_tt_Vector3* normals, MTH_tt_Vector3* v) {
    if (normals == 0) {
        return;
    }
    MTH_tt_Vector3* end = normals + nVerts;
    unsigned long k;
    K3D_geoElem_* e;
    K3D_geoElem_* eend;
    K3D_geoTri_* t;
    for (MTH_tt_Vector3* p = normals; p < end; p++) {
        fn_8001594C(p);
    }
    v = (v != 0) ? v : verts;
    e = elems60;
    eend = elems60 + count5C;
    for (; e < eend; e++) {
        K3D_geoTri_* tend;
        t = e->tris;
        tend = t + e->count;
        k = 0;
        for (; t < tend; t++) {
            MTH_tt_Vector3 face, t1, t2;
            MTH_tt_Vector3* v0 = &v[t->a];
            MTH_tt_Vector3* v2 = &v[t->c];
            fn_80010CE0(&t1, v0, &v[t->b]);
            fn_80010CE0(&t2, v0, v2);
            MTH_Vec3CrossProduct(&face, &t1, &t2);
            MTH_Vec3NormalizeEqual(&face);
            if (flags20 & 0x4000) {
                MTH_M_VecCopy((MTH_tt_Vector3*)((char*)e->nrm + k), &face);
            }
            MTH_Vec3AddEqual(&normals[t->a], &face);
            MTH_Vec3AddEqual(&normals[t->b], &face);
            MTH_Vec3AddEqual(&normals[t->c], &face);
            k += 12;
        }
    }
    for (MTH_tt_Vector3* p = normals; p < end; p++) {
        MTH_Vec3NormalizeEqual(p);
    }
}

// 0x80251AFC: vertex normals array, created on first use.
MTH_tt_Vector3* K3D_geometric::pt_GetVertexNormals() {
    if (vnrm == 0) {
        vnrm = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, nVerts * 12);
        ComputeVertexNormals(vnrm, 0);
    }
    return vnrm;
}

// 0x80251B5C: allocate the face normal array of every element that has none (sets flag 0x4000).
bool K3D_geometric::AllocFaceNormals() {
    bool any = false;
    unsigned long i;
    for (i = 0; i < count5C; i++) {
        if (elems60[i].nrm == 0) {
            any = true;
            flags20 |= 0x4000;
            elems60[i].nrm = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, elems60[i].count * 12);
        }
    }
    return any;
}

// 0x80251BF0: face normals of every triangle (only when flag 0x4000 is set).
// NONMATCHING: 98.9% register numbering only (this / faceptr / e / eend swap with the loop locals; instructions and stack layout match)
void K3D_geometric::ComputeFaceNormals() {
    if ((flags20 & 0x4000) == 0) {
        return;
    }
    K3D_geoTri_* t;
    K3D_geoTri_* tend;
    K3D_geoElem_* e;
    unsigned long k;
    K3D_geoElem_* eend;
    e = elems60;
    eend = elems60 + count5C;
    for (; e < eend; e++) {
        t = e->tris;
        tend = t + e->count;
        k = 0;
        for (; t < tend; t++) {
            MTH_tt_Vector3 face, t1, t2;
            MTH_tt_Vector3* v0 = &verts[t->a];
            MTH_tt_Vector3* v2 = &verts[t->c];
            fn_80010CE0(&t1, v0, &verts[t->b]);
            fn_80010CE0(&t2, v0, v2);
            MTH_Vec3CrossProduct(&face, &t1, &t2);
            MTH_Vec3NormalizeEqual(&face);
            MTH_M_VecCopy((MTH_tt_Vector3*)((char*)e->nrm + k), &face);
            k += 12;
        }
    }
}

// 0x80251CF8: release the basic-normal info buffer.
// (delete expression: the destructor of the info class is force-inlined, hence the second null test.)
#pragma push
#pragma always_inline on
void K3D_geometric::BasicNormalInfoDestroy() {
    if (bni != 0) {
        delete bni;
        bni = 0;
    }
}
#pragma pop
