// K3D_geometric functions 0x80253770-0x80255208 (packet D0307, part of a larger TU): the geometry loader
// pu32_LoadFromBuffer, AfterLoading and b_RefMaterial, the GOM base class (ctor, deleting dtor, registry
// RegisterAll / UnRegisterAll, static po_CreateFromBuffer, UseCBVertex), GOM_empty2 and the unnamed GOM slots.
#include "LyN/lyn.h"

extern "C" void fn_80253770() {}

struct BIG_S;
struct BV_Sphere;
struct K3D_material;
struct K3D_VisualInstance;
struct K3D_geometric;
class GOM;
struct K3D_VertexBuffer;
struct K3D_VertexFormat;

extern char lbl_804A807C[0x480];                            // K3D heap
extern char lbl_8042C280[];                                 // "[K3D]WAR1003: Can't load geometry" log string
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_80007368(void* heap);                   // heap info (flags at +0x24)
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long flags);
extern "C" void* fn_8010922C(void* mat, unsigned short idx);
extern "C" void* fn_80076B78(unsigned long size);           // global allocator (class operator new)
extern "C" void* fn_800B8378(unsigned long size);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" long fn_8001AD70(void* pool, unsigned long n);
extern "C" void fn_80275FC8(void* buf, long idx);
extern "C" unsigned long fn_80026B40(unsigned long v);
extern "C" void fn_8006D598(const char* fmt, ...);

// VM-free stream readers: the cursor is a void** (the current position in the loaded buffer).
extern "C" unsigned long fn_8002CCDC(void** cur, unsigned long a, unsigned long b, unsigned long c);
extern "C" unsigned short fn_8002CC1C(void** cur, unsigned long a, unsigned long b);
extern "C" unsigned char fn_8002C964(void** cur, unsigned long a, unsigned long b);
extern "C" float fn_8002CE54(void** cur, unsigned long a, unsigned long b);
extern "C" long fn_8002CD98(void** cur, unsigned long a, unsigned long b);
extern "C" void fn_8002CE84(void* dst, void** cur, unsigned long a, unsigned long b);
extern "C" void fn_8002D720(void* dst, void** cur, unsigned long size, unsigned long kind, unsigned long flag);
extern "C" void fn_8002D8E4(void* dst, void** cur, unsigned long count, unsigned long a, unsigned long b);
extern "C" void fn_8002D9B8(void* dst, void** cur, unsigned long count, unsigned long a, unsigned long b);
extern "C" void fn_8002DA90(void* dst, void** cur, unsigned long bytes, unsigned long a, unsigned long b);
extern "C" void fn_8002DB78(void* dst, void** cur, unsigned long count, unsigned long a, unsigned long b);
extern "C" void fn_8002DD9C(void* dst, void** cur, unsigned long a, unsigned long b);
extern "C" void Priv_ReadDOEu16__FPUsPPvUcPCc(unsigned short* dst, void** cur, unsigned char a, const char* b);
extern "C" void Priv_ReadDOEu8__FPUcPPvUcPCc(unsigned char* dst, void** cur, unsigned char a, const char* b);
extern "C" void Priv_ReadDOEf32__FPfPPvUcPCc(float* dst, void** cur, unsigned char a, const char* b);

// Vertex buffer manager and vertex format manager (K3D state root fields).
extern "C" void* LoadStaticFromBuffer__28K3D_VertexBufferManager_BaseFPPUlUl(void* mgr, void** cur, unsigned long a);
extern "C" void* LoadIndexBufferSetFromBuffer__28K3D_VertexBufferManager_BaseFPPUl(void* mgr, void** cur);
extern "C" void BigEndianReorderMeshVertices__28K3D_VertexBufferManager_BaseFP16K3D_VertexBufferP16K3D_VertexFormatUlUlUlUl(
    void* mgr, void* vb, void* vf, unsigned long a, unsigned long b, unsigned long c, unsigned long d);
extern "C" unsigned long GetVertexFormat__23K3D_VertexFormatManagerFUl(void* mgr, unsigned long bits, void* state);

// Geometry-side helpers (named members, called with this as the first argument).
extern "C" long b_Create__13K3D_geometricFUlUlUlUlUlUlUlUlUl(void* self, unsigned long a, unsigned long b, unsigned long c,
                                                             unsigned long d, unsigned long e, unsigned long f,
                                                             unsigned long g, unsigned long h, unsigned long i);
extern "C" void b_CreateElement__13K3D_geometricFP27K3D_geometric_tt_ElementIT_Ul(void* self, void* elem, unsigned long flag);
extern "C" void* LoadGrpSel__13K3D_geometricFPUl(void* self, void* cur);
extern "C" void OK3LoadFromBuffer__13K3D_geometricFPPUcUl(void* self, void** cur, unsigned long v);
extern "C" void ComputeThings__13K3D_geometricFUlUl(void* self, unsigned long a, unsigned long b);
extern "C" void ComputeVertexBuffers__13K3D_geometricFP5BIG_S(void* self, void* big);
extern "C" void RedirectGeometricData__13K3D_geometricFv(void* self);
extern "C" void Init__12K3D_BatchKeyFUl(void* self, unsigned long n);
extern "C" void* __ct__20K3D_geometric_OctreeFv(void* p);
extern "C" void LoadFromBuffer__20K3D_geometric_OctreeFPPUcUs(void* oct, void** cur, unsigned short v);
extern "C" void Release__17BV_BoundingVolumeFv(void* bv);
extern "C" void* __ct__8BV_OOBoxFv(void* p);
extern "C" void* __ct__9BV_SphereFv(void* p);
extern "C" void* po_CreateFromBuffer__3GOMFPPUlUl(void** cur, unsigned long idx);

struct HeapInfo_ { char p0[0x24]; unsigned long flags24; };

// K3D heap allocation as inlined in these functions: fn_800400DC(heap, size, heap->flags)
inline void* K3D_AllocEx(unsigned long size) {
    unsigned long sz1 = size;
    return fn_800400DC(lbl_804A807C, sz1, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
}

// K3D state root (lbl_8054E178): only the offsets these functions touch.
struct K3D_S_ {
    char p0[0x41c];
    unsigned long f41c;                                     // +0x41C flags (0x4 = vertex buffer copied)
    char p1[0x434 - 0x420];
    unsigned long n434;                                     // +0x434 vertex count
    char p2[0x444 - 0x438];
    void* p444;                                             // +0x444 vertex array (12 bytes each)
    char p3[0x8a4 - 0x448];
    void* p8a4;                                             // +0x8A4 copy of the vertex array
    char p4[0x8e0 - 0x8a8];
    void* p8e0;                                             // +0x8E0 vertex buffer manager
    char p5[0x19e58 - 0x8e4];
    void* p19e58;                                           // +0x19E58 vertex format manager
    char p6[0x19e70 - 0x19e5c];
    unsigned long f19e70;                                   // +0x19E70 geometry version gate
};
extern K3D_S_* lbl_8054E178;
extern unsigned long lbl_8054DC30;                          // big-endian reorder gate

// Geometry element (0x18 bytes) in K3D_geometric +0x60.
struct K3D_geoElem_ {
    unsigned long n0;                                       // +0x00 count
    unsigned short a4;                                      // +0x04
    unsigned short f6;                                      // +0x06 flags (0x20 set by AfterLoading)
    void* p8;                                               // +0x08 sub-entries (0xC each)
    void* pC;                                               // +0x0C floats (0xC each)
    void* p10;                                              // +0x10 buffer (allocated on demand, 6 bytes each)
    char p14[2];
    unsigned short v16;                                     // +0x16
};

// Node of the geometry list at +0x64: vtable slot 12 (0x38) runs after the load, next at +8.
class K3D_geoNode {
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
    virtual void vf12(void);
    virtual void vf13();
    unsigned long p04;
    K3D_geoNode* next8;                                     // +0x08
};

// Entry of the +0x48 table (0x14 bytes): count/data pair plus a flag word.
struct K3D_geoEnt_ {
    unsigned long e0;
    unsigned long e4;                                       // +0x04 count of data
    unsigned long e8;                                       // +0x08 remapped flag
    void* eC;                                               // +0x0C data (u32 per item)
    unsigned long e10;                                      // +0x10
};

// BV pool (lbl_8054DB58): a TOOvector of pages plus the page size (n) and the item alignment.
struct BVPool_ {
    void** data;                                            // +0x00
    unsigned long count;                                    // +0x04
    unsigned long max;                                      // +0x08
    unsigned long n;                                        // +0x0C items per new page
    unsigned long align;                                    // +0x10
};
extern BVPool_* lbl_8054DB58;

template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;                             // 0x00
        unsigned long n;                                    // 0x04 items in the page
        unsigned long used;                                 // 0x08
        char* items;                                        // 0x0C
        T* po_AllocItem();
    };
};

// Object with its vptr at +4 (word 0 is a type tag). Virtual slot k is at 8 + 4*k.
inline long BV_Call6C(void* bv, void* cur) {
    void** vt = *(void***)((char*)bv + 4);
    return ((long (*)(void*, void*))((void**)vt)[0x6c / 4])(bv, cur);
}
inline void BV_Call68(void* bv, void* a, unsigned long b) {
    void** vt = *(void***)((char*)bv + 4);
    ((void (*)(void*, void*, unsigned long))((void**)vt)[0x68 / 4])(bv, a, b);
}

struct K3D_geometric {
    char p00[4];
    unsigned long f04;                                      // +0x04 (version > 0x24)
    char p08[4];
    unsigned long f0C;                                      // +0x0C
    char p10[4];
    void* f14;                                              // +0x14 bounding volume (BV_OOBox / BV_Sphere)
    char p18[8];
    unsigned long f20;                                      // +0x20 flags (0x80 = skip stream tables)
    unsigned long f24;                                      // +0x24 count
    void* f28;                                              // +0x28 buffer
    char p2C[4];
    unsigned long f30;                                      // +0x30 count
    void* f34;                                              // +0x34 buffer
    char p38[4];
    unsigned long f3C;                                      // +0x3C count
    void* f40;                                              // +0x40 u16 index buffer
    unsigned long f44;                                      // +0x44 count of the +0x48 table
    K3D_geoEnt_* f48;                                       // +0x48 table (0x14 each)
    unsigned long f4C;                                      // +0x4C count
    void* f50;                                              // +0x50 floats (8 each)
    unsigned long f54;                                      // +0x54 count
    void* f58;                                              // +0x58 floats (8 each)
    unsigned long f5C;                                      // +0x5C element count
    K3D_geoElem_* f60;                                      // +0x60 element table (0x18 each)
    K3D_geoNode* f64;                                       // +0x64 node list
    void* f68;                                              // +0x68 octree
    char p6C[0x14];
    void* f80;                                              // +0x80 (count, data) pairs (8 each)
    void* f84;                                              // +0x84 batch key (array pointer first)
    char p88[4];
    unsigned char f8C;
    unsigned char f8D;
    unsigned char f8E;
    unsigned char f8F;
    unsigned long f90;                                      // +0x90 mode (2 = redirect)
    void* f94;                                              // +0x94 static vertex buffer
    void* f98;                                              // +0x98 index buffer set
    unsigned long f9C;                                      // +0x9C vertex format
    void* fA0;
    void* fA4;
    void* fA8;
    void* fAC;
    void* fB0;
    unsigned long fB4;                                      // +0xB4 count of the u16 arrays

    void AfterLoading(BIG_S* big);
    bool b_RefMaterial(K3D_material* mat);
    void* pu32_LoadFromBuffer(unsigned long* buf);
};

// GOM base layout as read through a pointer from the registry (vptr, f04, next at +8, geometry at +0x0C).
struct GOMLink_ {
    void* vptr;
    unsigned long f04;
    GOMLink_* next08;
    K3D_geometric* geo0C;
};

#define ELEM(o) ((K3D_geoElem_*)((char*)f60 + (o)))
// Geometry loader: the stream is a sequence of counted tables, read in order into the geometry.
// The cursor is the parameter itself (its address is passed to the readers); `f20` is read as a member after the
// calls (the target reloads it); `tmp` is a 16-byte scratch (the frame is 0x50).
// NONMATCHING: 95.8% same tables, calls and branches; register allocation differs (`version` gets r26 and the
// two skip counters r25/r27 instead of r25 / r26 / r27, the loop counters shift accordingly); logic verified
void* K3D_geometric::pu32_LoadFromBuffer(unsigned long* buf) {
    unsigned long n26 = 0;                                  // r26
    unsigned long n27 = 0;                                  // r27
    unsigned long version = 0;                              // r25
    unsigned long v = fn_8002CCDC((void**)&buf, 2, 0, 0);
    f24 = v;
    if ((unsigned long)(v + 0x3F220000) == 0xC0DE) {
        version = fn_8002CCDC((void**)&buf, 2, 0, 0);
        f24 = fn_8002CCDC((void**)&buf, 2, 0, 0);
    }
    if (version < 0x1B) {
        f24 = 0;
        fn_8006D598(lbl_8042C280);
        return buf;
    }
    f30 = fn_8002CCDC((void**)&buf, 2, 0, 0);
    if ((version - 0x1F) <= 2) {
        n26 = fn_8002CCDC((void**)&buf, 2, 0, 0);
        n27 = fn_8002CCDC((void**)&buf, 2, 0, 0);
    }
    f3C = fn_8002CCDC((void**)&buf, 2, 0, 0);
    unsigned long n3C = f3C;
    f4C = fn_8002CCDC((void**)&buf, 2, 0, 0);
    f54 = fn_8002CCDC((void**)&buf, 2, 0, 0);
    f5C = fn_8002CCDC((void**)&buf, 2, 0, 0);
    f44 = fn_8002CCDC((void**)&buf, 2, 0, 0);
    f20 = fn_8002CCDC((void**)&buf, 2, 0, 0);
    unsigned long r28 = 0;
    unsigned long r5 = 0;
    if ((f20 & 0x40) != 0 && lbl_8054E178->f19e70 != 0) {
        r5 = 1;
    }
    if (r5 != 0 && (f20 & 8) == 0) {
        r28 = 1;
    }
    if (version > 0x24) {
        f04 = fn_8002CD98((void**)&buf, 2, 0);
    }
    unsigned long r6 = (r28 != 0) ? 0 : f3C;
    if (b_Create__13K3D_geometricFUlUlUlUlUlUlUlUlUl(this, f24, f30, r6, f4C, f5C, f44, f54, f20, f20 & 0x80) == 0) {
        return 0;
    }
    if ((f20 & 0x80) == 0) {
        fn_8002DB78(f28, (void**)&buf, f24, 2, 0);
        fn_8002DB78(f34, (void**)&buf, f30, 2, 0);
    }
    if (n26 != 0) {
        fn_8002DA90(0, (void**)&buf, n26 * 4, 1, 0);
    }
    if (n27 != 0) {
        fn_8002DB78(0, (void**)&buf, n27, 1, 0);
    }
    fn_8002D8E4(f40, (void**)&buf, (n3C * 4) >> 1, 2, 0);
    if (r28 != 0) {
        f3C = 0;
    }
    if ((f20 & 0x80) == 0) {
        for (unsigned long i = 0, off = 0; i < f4C; i++, off += 8) {
            *(float*)((char*)f50 + off) = fn_8002CE54((void**)&buf, 2, 0);
            *(float*)((char*)f50 + off + 4) = fn_8002CE54((void**)&buf, 2, 0);
        }
        for (unsigned long i = 0, off = 0; i < f54; i++, off += 8) {
            *(float*)((char*)f58 + off) = fn_8002CE54((void**)&buf, 2, 0);
            *(float*)((char*)f58 + off + 4) = fn_8002CE54((void**)&buf, 2, 0);
        }
    }
    // Element table: 0x18 bytes per element, each with a sub-entry list, floats and u16 pairs.
    for (unsigned long i = 0, off = 0; i < f5C; i++, off += 0x18) {
        ((K3D_geoElem_*)((char*)f60 + off))->a4 = fn_8002CC1C((void**)&buf, 2, 0);
        ((K3D_geoElem_*)((char*)f60 + off))->v16 = fn_8002CC1C((void**)&buf, 2, 0);
        ((K3D_geoElem_*)((char*)f60 + off))->f6 = fn_8002CC1C((void**)&buf, 2, 0);
        *(unsigned long*)((char*)f60 + off) = fn_8002CCDC((void**)&buf, 2, 0, 0);
        b_CreateElement__13K3D_geometricFP27K3D_geometric_tt_ElementIT_Ul(this, (char*)f60 + off, version < 0x23);
        for (unsigned long k = 0, so = 0; k < ((K3D_geoElem_*)((char*)f60 + off))->n0; k++, so += 0xC) {
            unsigned short* s = (unsigned short*)((char*)((K3D_geoElem_*)((char*)f60 + off))->p8 + so);
            s[0] = fn_8002CC1C((void**)&buf, 2, 0);
            s[1] = fn_8002CC1C((void**)&buf, 2, 0);
            s[2] = fn_8002CC1C((void**)&buf, 2, 0);
            s[3] = fn_8002CC1C((void**)&buf, 2, 0);
            s[4] = fn_8002CC1C((void**)&buf, 2, 0);
            s[5] = fn_8002CC1C((void**)&buf, 2, 0);
            Priv_ReadDOEu16__FPUsPPvUcPCc(0, (void**)&buf, 1, 0);
            Priv_ReadDOEu16__FPUsPPvUcPCc(0, (void**)&buf, 1, 0);
            Priv_ReadDOEu16__FPUsPPvUcPCc(0, (void**)&buf, 1, 0);
            Priv_ReadDOEu16__FPUsPPvUcPCc(0, (void**)&buf, 1, 0);
            Priv_ReadDOEu16__FPUsPPvUcPCc(0, (void**)&buf, 1, 0);
            Priv_ReadDOEu16__FPUsPPvUcPCc(0, (void**)&buf, 1, 0);
            fn_8002DD9C(0, (void**)&buf, 1, 0);
            fn_8002DD9C(0, (void**)&buf, 1, 0);
            Priv_ReadDOEu16__FPUsPPvUcPCc(0, (void**)&buf, 1, 0);
            Priv_ReadDOEu16__FPUsPPvUcPCc(0, (void**)&buf, 1, 0);
        }
        if ((version < 0x23 && (ELEM(off)->f6 & 8) != 0) || (f20 & 0x4000) != 0) {
            ELEM(off)->f6 = (unsigned short)(ELEM(off)->f6 & ~8);
            for (unsigned long k = 0, so = 0; k < ELEM(off)->n0; k++, so += 0xC) {
                fn_8002CE84((char*)ELEM(off)->pC + so, (void**)&buf, 2, 0);
            }
        }
        if ((ELEM(off)->f6 & 0x80) != 0) {
            for (unsigned long k = 0; k < ELEM(off)->n0; k++) {
                Priv_ReadDOEu8__FPUcPPvUcPCc(0, (void**)&buf, 1, 0);
            }
        }
        if ((ELEM(off)->f6 & 0x20) != 0) {
            for (unsigned long k = 0, so = 0; k < ELEM(off)->n0; k++, so += 6) {
                ((unsigned short*)((char*)ELEM(off)->p10 + so))[0] = fn_8002CC1C((void**)&buf, 2, 0);
                ((unsigned short*)((char*)ELEM(off)->p10 + so))[1] = fn_8002CC1C((void**)&buf, 2, 0);
                ((unsigned short*)((char*)ELEM(off)->p10 + so))[2] = fn_8002CC1C((void**)&buf, 2, 0);
            }
        }
    }
#undef ELEM
    // Per-entry table (0x14 bytes each): a 0x20-byte skip, the item list, and a remap through f40.
#define ENT(o) ((K3D_geoEnt_*)((char*)f48 + (o)))
    for (unsigned long i = 0, eo = 0; i < f44; i++, eo += 0x14) {
        fn_8002D720(0, (void**)&buf, 0x20, 3, 0);
        ENT(eo)->e0 = fn_8002CCDC((void**)&buf, 2, 0, 0);
        if (version > 0x23) {
            ENT(eo)->e8 = fn_8002CCDC((void**)&buf, 2, 0, 0);
            unsigned long t = fn_8002CCDC((void**)&buf, 2, 0, 0);
            if (t != ENT(eo)->e4) {
                ENT(eo)->e4 = t;
                ENT(eo)->eC = fn_800404E8(lbl_804A807C, ENT(eo)->eC, ENT(eo)->e4 * 4);
            }
        } else {
            ENT(eo)->e4 = f24;
            unsigned long sz2 = f24 * 4;
            ENT(eo)->eC = fn_800400DC(lbl_804A807C, sz2, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
            ENT(eo)->e8 = 0;
        }
        fn_8002D9B8(ENT(eo)->eC, (void**)&buf, ENT(eo)->e4, 2, 0);
        if (ENT(eo)->e8 == 0 && lbl_8054E178->f19e70 != 0) {
            unsigned long sz3 = f3C * 4;
            void* tmp = fn_800400DC(lbl_804A807C, sz3, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
            for (unsigned long r7 = 0, r4 = 0; r7 < f24; r7++, r4 += 4) {
                for (unsigned long r8 = 0, r5 = 0; r8 < f3C; r8++, r5 += 4) {
                    if (r7 == *(unsigned short*)((char*)f40 + r5)) {
                        *(unsigned long*)((char*)tmp + r5) = *(unsigned long*)((char*)ENT(eo)->eC + r4);
                    }
                }
            }
            fn_800403C4(lbl_804A807C, ENT(eo)->eC);
            ENT(eo)->eC = tmp;
            ENT(eo)->e8 = 1;
            ENT(eo)->e4 = f3C;
        }
        fn_8002DD9C(0, (void**)&buf, 1, 0);
        fn_8002DD9C(0, (void**)&buf, 1, 0);
        for (unsigned long j = 0, so = 0; j < ENT(eo)->e4; j++, so += 4) {
            *(unsigned long*)((char*)ENT(eo)->eC + so) = fn_80026B40(*(unsigned long*)((char*)ENT(eo)->eC + so));
        }
        ENT(eo)->e10 = 0;
    }
#undef ENT
    f64 = 0;
    void* prev = 0;
    unsigned long gv = fn_8002CCDC((void**)&buf, 2, 0, 0);
    while ((unsigned long)(gv + 0x10000) != 0xFFFF) {
        GOMLink_* po = (GOMLink_*)po_CreateFromBuffer__3GOMFPPUlUl((void**)&buf, gv);
        if (po != 0) {
            po->geo0C = (K3D_geometric*)this;
            if (prev == 0) {
                f64 = (K3D_geoNode*)po;
            } else {
                ((GOMLink_*)prev)->next08 = po;
            }
            prev = po;
        }
        gv = fn_8002CCDC((void**)&buf, 2, 0, 0);
    }
    unsigned long n3 = 0;
    if (version < 0x22) {
        n3 = fn_8002CCDC((void**)&buf, 2, 0, 0);
    }
    if (n3 != 0) {
        fn_8002CE54((void**)&buf, 2, 0);
        fn_8002CE84(0, (void**)&buf, 1, 0);
        unsigned long k = 0;
        do {
            fn_8002CE84(0, (void**)&buf, 1, 0);
            k++;
        } while (k < 0x20);
    }
    f90 = fn_8002CCDC((void**)&buf, 2, 0, 0);
    Priv_ReadDOEf32__FPfPPvUcPCc(0, (void**)&buf, 1, 0);
    f80 = 0;
    if (fn_8002CCDC((void**)&buf, 2, 0, 0) != 0) {
        unsigned long sz4 = f5C * 8;
        f80 = fn_800400DC(lbl_804A807C, sz4, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
        for (unsigned long i = 0, o = 0; i < f5C; i++, o += 8) {
            *(unsigned long*)((char*)f80 + o) = fn_8002CCDC((void**)&buf, 2, 0, 0);
            *(void**)((char*)f80 + o + 4) = 0;
            if (*(unsigned long*)((char*)f80 + o) != 0) {
                unsigned long c24 = *(unsigned long*)((char*)f80 + o);
                unsigned long sz24 = c24 * 4;
                *(void**)((char*)f80 + o + 4) = fn_800400DC(lbl_804A807C, sz24, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
                for (unsigned long j = 0, s = 0; j < *(unsigned long*)((char*)f80 + o); j++, s += 4) {
                    ((unsigned short*)((char*)*(void**)((char*)f80 + o + 4) + s))[0] = fn_8002CC1C((void**)&buf, 2, 0);
                    ((unsigned short*)((char*)*(void**)((char*)f80 + o + 4) + s))[1] = fn_8002CC1C((void**)&buf, 2, 0);
                }
            }
        }
    }
    if (fn_8002CCDC((void**)&buf, 2, 0, 0) != 0) {
        f94 = LoadStaticFromBuffer__28K3D_VertexBufferManager_BaseFPPUlUl(lbl_8054E178->p8e0, (void**)&buf, 0);
    }
    if (fn_8002CCDC((void**)&buf, 2, 0, 0) != 0) {
        f98 = LoadIndexBufferSetFromBuffer__28K3D_VertexBufferManager_BaseFPPUl(lbl_8054E178->p8e0, (void**)&buf);
        for (unsigned long j = 0, eo = 0, ro = 0; j < *(unsigned long*)((char*)f98 + 4); j++, eo += 0x18, ro += 0x10) {
            unsigned long* t8 = *(unsigned long**)((char*)f98 + 8);
            if ((unsigned long)(*(unsigned long*)((char*)t8 + ro) + 0x10000) == 0xFFFF) {
                *(unsigned long*)((char*)t8 + ro) = *(unsigned short*)((char*)f60 + eo + 4);
            }
        }
    }
    unsigned long bits = fn_8002CCDC((void**)&buf, 2, 0, 0);
    if (bits != 0) {
        f9C = GetVertexFormat__23K3D_VertexFormatManagerFUl(lbl_8054E178->p19e58, bits, lbl_8054E178);
    }
    if (lbl_8054DC30 != 0 && f94 != 0 && f9C != 0) {
        BigEndianReorderMeshVertices__28K3D_VertexBufferManager_BaseFP16K3D_VertexBufferP16K3D_VertexFormatUlUlUlUl(
            lbl_8054E178->p8e0, f94, (void*)f9C, f24, f30, f4C, f54);
        *(unsigned char*)((char*)f94 + 0x24) |= 2;
    }
    fB4 = fn_8002CCDC((void**)&buf, 2, 0, 0);
    if (fB4 != 0) {
        unsigned long sz6 = fB4 * 2;
        fA0 = fn_800400DC(lbl_804A807C, sz6, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
        fn_8002D8E4(fA0, (void**)&buf, fB4, 2, 0);
        unsigned long sz7 = fB4 * 2;
        fA4 = fn_800400DC(lbl_804A807C, sz7, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
        fn_8002D8E4(fA4, (void**)&buf, fB4, 2, 0);
        unsigned long sz8 = fB4 * 2;
        fA8 = fn_800400DC(lbl_804A807C, sz8, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
        fn_8002D8E4(fA8, (void**)&buf, fB4, 2, 0);
        if (version >= 0x1C) {
            unsigned long sz9 = fB4 * 2;
            fAC = fn_800400DC(lbl_804A807C, sz9, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
            fn_8002D8E4(fAC, (void**)&buf, fB4, 2, 0);
            unsigned long sz10 = fB4 * 2;
            fB0 = fn_800400DC(lbl_804A807C, sz10, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
            fn_8002D8E4(fB0, (void**)&buf, fB4, 2, 0);
        }
    }
    f0C = fn_8002CCDC((void**)&buf, 2, 0, 0);
    unsigned long sw = fn_8002CCDC((void**)&buf, 2, 0, 0);
    switch (sw) {
    case 1:
        if (f14 != 0 && *(unsigned long*)f14 != sw) {
            Release__17BV_BoundingVolumeFv(f14);
        }
        if (f14 == 0) {
            void* p = fn_800B8378(0x28);
            if (p != 0) {
                p = __ct__8BV_OOBoxFv(p);
            }
            f14 = p;
        }
        {
            unsigned long c26 = (unsigned long)buf;
            long nb = BV_Call6C(f14, (void*)c26);
            buf = (unsigned long*)(c26 + nb);
        }
        break;
    case 0: {
        if (f14 != 0 && *(unsigned long*)f14 != sw) {
            Release__17BV_BoundingVolumeFv(f14);
        }
        if (f14 == 0) {
            BVPool_* pool = lbl_8054DB58;
            void* item = 0;
            bool found = false;
            for (unsigned long i = 0; i < pool->count; i++) {
                item = ((TOOdynpool<BV_Sphere>::PoolHeader*)pool->data[i])->po_AllocItem();
                if (item != 0) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                unsigned long n = pool->n;
                unsigned long al = pool->align;
                unsigned long pad = 0x10 - ((0x10 / al) * al);
                unsigned long padOff = 0x10 + ((pad != 0) ? (al - pad) : 0);
                unsigned long size = padOff + (n << 5);
                void* block = fn_800401B0(lbl_804A807C, size, al, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
                if (block != 0) {
                    unsigned long* hb = (unsigned long*)block;
                    hb[0] = 0;
                    hb[1] = n;
                    hb[2] = 0;
                    void* items = (char*)block + padOff;
                    ((void**)hb)[3] = (items != 0) ? items : (char*)block + 0x10;
                    unsigned long* p = (unsigned long*)hb[3];
                    unsigned long cnt = n - 1;
                    for (unsigned long k = 0; k < cnt; k++) {
                        *p = k + 1;
                        p = (unsigned long*)((char*)p + 0x20);
                    }
                    *p = 0xFFFFFFFF;
                }
                long var;
                if (pool->data == 0 || pool->count == pool->max) {
                    unsigned long r4 = (pool->max * 3) / 2 + 4;
                    unsigned long r5 = pool->max * 2;
                    if (r4 > r5) {
                        r4 = r5;
                    }
                    if (r4 < 4) {
                        r4 = 4;
                    }
                    var = fn_8001AD70(pool, r4);
                } else {
                    var = 1;
                }
                if (var != 0) {
                    pool->data[pool->count] = block;
                    unsigned long nc = pool->count + 1;
                    if (nc > pool->max) {
                        fn_8001AD70(pool, nc);
                    }
                    pool->count = nc;
                }
                item = ((TOOdynpool<BV_Sphere>::PoolHeader*)pool->data[pool->count - 1])->po_AllocItem();
            }
            if (item != 0) {
                item = __ct__9BV_SphereFv(item);
            }
            f14 = item;
        }
        {
            unsigned long c26 = (unsigned long)buf;
            long nb = BV_Call6C(f14, (void*)c26);
            buf = (unsigned long*)(c26 + nb);
        }
        break;
    }
    default:
        if (f14 == 0) {
            void* p = fn_800B8378(0x28);
            if (p != 0) {
                p = __ct__8BV_OOBoxFv(p);
            }
            f14 = p;
        }
        BV_Call68(f14, f28, f24);
        break;
    }
    if (version < 0x20) {
        OK3LoadFromBuffer__13K3D_geometricFPPUcUl(this, (void**)&buf, version);
    }
    if (version >= 0x20) {
        unsigned short u = fn_8002CC1C((void**)&buf, 2, 0);
        if (u != 0) {
            unsigned long sz11 = 0x20;
            void* oct = fn_800400DC(lbl_804A807C, sz11, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
            if (oct != 0) {
                oct = __ct__20K3D_geometric_OctreeFv(oct);
            }
            f68 = oct;
            LoadFromBuffer__20K3D_geometric_OctreeFPPUcUs(oct, (void**)&buf, u);
        } else if (version == 0x20) {
            float tmp[4];
            fn_8002CE84(tmp, (void**)&buf, 2, 0);
            fn_8002CE84(tmp, (void**)&buf, 2, 0);
        }
    }
    if (version >= 0x1D) {
        unsigned long cnt = fn_8002CCDC((void**)&buf, 2, 0, 0);
        Init__12K3D_BatchKeyFUl(&f84, cnt);
        for (unsigned long j = 0, o = 0; j < cnt; j++, o += 4) {
            *(unsigned long*)((char*)f84 + o) = fn_8002CCDC((void**)&buf, 2, 0, 0);
        }
        f8C = fn_8002C964((void**)&buf, 2, 0);
    } else {
        fn_8002CCDC((void**)&buf, 2, 0, 0);
        unsigned char t = fn_8002C964((void**)&buf, 2, 0);
        void* g = f98;
        f8C = 0;
        if (g != 0 && t != 0) {
            fn_80275FC8(g, *(long*)((char*)g + 4) - 1);
        }
    }
    f8D = fn_8002C964((void**)&buf, 2, 0);
    f8E = fn_8002C964((void**)&buf, 2, 0);
    f8F = fn_8002C964((void**)&buf, 2, 0);
    buf = (unsigned long*)LoadGrpSel__13K3D_geometricFPUl(this, buf);
    fn_8002DD9C(0, (void**)&buf, 1, 0);
    fn_8002DD9C(0, (void**)&buf, 1, 0);
    fn_8002DD9C(0, (void**)&buf, 1, 0);
    fn_8002DD9C(0, (void**)&buf, 1, 0);
    fn_8002DD9C(0, (void**)&buf, 1, 0);
    if ((f20 & 0x80) == 0) {
        ComputeThings__13K3D_geometricFUlUl(this, 0, 0);
    }
    if (f90 == 2) {
        if ((f20 & 0x80) != 0) {
            RedirectGeometricData__13K3D_geometricFv(this);
        }
    } else {
        ComputeVertexBuffers__13K3D_geometricFP5BIG_S(this, 0);
    }
    if (version < 0x26) {
        f20 = f20 | 2;
    }
    return buf;
}

// NONMATCHING: 98.8% register allocation only: `this` gets r29 and `off` r30 (target: r30 and r29); logic verified
void K3D_geometric::AfterLoading(BIG_S* big) {
    unsigned long i;
    unsigned long off;
    unsigned long size;
    K3D_geoNode* n;
    for (n = f64; n != 0; n = n->next8) {
        n->vf12();
    }
    if (f58 != 0) {
        for (i = 0, off = 0; i < f5C; i++, off += 0x18) {
            ((K3D_geoElem_*)((char*)f60 + off))->f6 |= 0x20;
            if (((K3D_geoElem_*)((char*)f60 + off))->p10 == 0) {
                size = ((K3D_geoElem_*)((char*)f60 + off))->n0 * 6;
                unsigned long sz12 = size;
                ((K3D_geoElem_*)((char*)f60 + off))->p10 = fn_800400DC(lbl_804A807C, sz12, ((HeapInfo_*)fn_80007368(lbl_804A807C))->flags24);
                memset_generic(((K3D_geoElem_*)((char*)f60 + off))->p10, 0,
                               ((K3D_geoElem_*)((char*)f60 + off))->n0 * 6);
            }
        }
    }
}

bool K3D_geometric::b_RefMaterial(K3D_material* mat) {
    for (unsigned long i = 0; i < f5C; i++) {
        K3D_geoElem_* e = &f60[i];
        unsigned short mv = *(unsigned short*)((char*)mat + 2);
        unsigned short a = e->a4;
        void* r;
        if (a < mv) {
            r = fn_8010922C(mat, a);
        } else {
            r = fn_8010922C(mat, (unsigned short)(mv - 1));
        }
        if (r != 0) {
            *(unsigned short*)r |= 0x1000;
        }
        if (f60[i].v16 == 0xFFFF) {
            r = 0;
        } else {
            unsigned short v = f60[i].v16;
            mv = *(unsigned short*)((char*)mat + 2);
            if (v < mv) {
                r = fn_8010922C(mat, v);
            } else {
                r = fn_8010922C(mat, (unsigned short)(mv - 1));
            }
        }
        if (r != 0) {
            *(unsigned short*)r |= 0x1000;
        }
    }
    return true;
}

// ---- GOM base class (0x10 bytes: vptr, f04 flags, f08, f0C) ----
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern char lbl_80470050[0x60];                             // __vt__3GOM
extern char __vt__10GOM_empty2[0x5c];
extern char __vt__10GOM_empty1[0x5c];
// (the registry names are real string literals: lbl_8042C2C0 pool 0x00/0x0C/0x20/0x2C, and the small ones in .sdata2)

inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

class GOM {
public:
    virtual ~GOM();                                         // slot 0
    virtual GOM* po_CreateFromBuffer(unsigned long** buf);  // slot 1
    virtual GOM* po_GetNewInstance(K3D_geometric* g);       // slot 2
    virtual GOM* po_Duplicate();                            // slot 3
    virtual void vf4();                                     // slot 4
    virtual void Reinit(K3D_VisualInstance* vi);            // slot 5
    virtual void Destroy();                                 // slot 6
    virtual long u16_GetValidityMask(K3D_material* mat);    // slot 7
    virtual long p_Instanciate();                           // slot 8
    virtual bool b_Applyable();                             // slot 9
    virtual void Apply();                                   // slot 10
    virtual void UnApply();                                 // slot 11
    virtual void AfterLoading();                            // slot 12
    virtual long IFVGetv(unsigned long a, unsigned long b); // slot 13
    virtual long IFVGeti(unsigned long a, unsigned long b); // slot 14
    virtual float IFVSetf(unsigned long a, unsigned long b);// slot 15
    virtual void IFVSeti(unsigned long a, unsigned long b, long c);   // slot 16
    unsigned long f04;                                      // +0x04
    unsigned long f08;                                      // +0x08
    unsigned long f0C;                                      // +0x0C

    static void RegisterAll();
    static void UnRegisterAll();
    static GOM* po_CreateFromBuffer(unsigned long** buf, unsigned long idx);
    void UseCBVertex();
};

// Registry entry (8 bytes): name string, then the GOM object (12 entries).
struct GOMReg_ {
    const char* name;
    GOM* obj;
};
extern "C" GOMReg_ mat_AllGoms__3GOM[12];

extern "C" void* __ct__9GOM_sinusFv(void* p);
extern "C" void* __ct__8GOM_skinFv(void* p);
extern "C" void* __ct__9GOM_morphFv(void* p);
extern "C" void* __ct__10GOM_recnorFv(void* p);
extern "C" void* __ct__10GOM_springFv(void* p);
extern "C" void* __ct__7GOM_ffdFv(void* p);
extern "C" void* __ct__12GOM_verticesFv(void* p);
extern "C" void* __ct__10GOM_vgizmoFv(void* p);
extern "C" void* __ct__7GOM_furFv(void* p);
extern "C" void* __ct__8GOM_wrapFv(void* p);

// GOM::GOM(): vptr, then the three words zeroed. Returns this.
extern "C" void* __ct__3GOMFv(void* p) {
    *(void**)p = lbl_80470050;
    ((GOM*)p)->f04 = 0;
    ((GOM*)p)->f08 = 0;
    ((GOM*)p)->f0C = 0;
    return p;
}

GOM::~GOM() {}

// GOM_empty2: the registry stores its vptr after the base constructor.
class GOM_empty2 : public GOM {
public:
    virtual ~GOM_empty2();
    void Destroy();
};

// GOM_empty1 is the same shape; its vptr is __vt__10GOM_empty1 (constructed in RegisterAll).

// GOM::RegisterAll(): fills the 12-entry registry, each with its name and its new object.
#pragma push
#pragma pool_data on
// NONMATCHING: 97.3% register allocation in the registry stores (logic verified)
void GOM::RegisterAll() {
    mat_AllGoms__3GOM[0].name = "Sinus";
    mat_AllGoms__3GOM[1].name = "";
    mat_AllGoms__3GOM[2].name = "Skin";
    mat_AllGoms__3GOM[3].name = "Morphing";
    mat_AllGoms__3GOM[4].name = "Recompute Normals";
    mat_AllGoms__3GOM[5].name = "Spring";
    mat_AllGoms__3GOM[6].name = "FFD";
    mat_AllGoms__3GOM[7].name = "";
    mat_AllGoms__3GOM[8].name = "Vertices";
    mat_AllGoms__3GOM[9].name = "Vertex Gizmos";
    mat_AllGoms__3GOM[10].name = "Fur";
    mat_AllGoms__3GOM[11].name = "Wrap";

    void* p = fn_80076B78(0x88);
    if (p) {
        p = __ct__9GOM_sinusFv(p);
    }
    mat_AllGoms__3GOM[0].obj = (GOM*)p;

    p = fn_80076B78(0x10);
    if (p) {
        __ct__3GOMFv(p);
        *(void**)p = __vt__10GOM_empty2;
    }
    mat_AllGoms__3GOM[1].obj = (GOM*)p;

    p = fn_80076B78(0xfc);
    if (p) {
        p = __ct__8GOM_skinFv(p);
    }
    mat_AllGoms__3GOM[2].obj = (GOM*)p;

    p = fn_80076B78(0x42c);
    if (p) {
        p = __ct__9GOM_morphFv(p);
    }
    mat_AllGoms__3GOM[3].obj = (GOM*)p;

    p = fn_80076B78(0x10);
    if (p) {
        p = __ct__10GOM_recnorFv(p);
    }
    mat_AllGoms__3GOM[4].obj = (GOM*)p;

    p = fn_80076B78(0x104);
    if (p) {
        p = __ct__10GOM_springFv(p);
    }
    mat_AllGoms__3GOM[5].obj = (GOM*)p;

    p = fn_80076B78(0x30);
    if (p) {
        p = __ct__7GOM_ffdFv(p);
    }
    mat_AllGoms__3GOM[6].obj = (GOM*)p;

    p = fn_80076B78(0x10);
    if (p) {
        __ct__3GOMFv(p);
        *(void**)p = __vt__10GOM_empty1;
    }
    mat_AllGoms__3GOM[7].obj = (GOM*)p;

    p = fn_80076B78(0x14);
    if (p) {
        p = __ct__12GOM_verticesFv(p);
    }
    mat_AllGoms__3GOM[8].obj = (GOM*)p;

    p = fn_80076B78(0x14);
    if (p) {
        p = __ct__10GOM_vgizmoFv(p);
    }
    mat_AllGoms__3GOM[9].obj = (GOM*)p;

    p = fn_80076B78(0x2c);
    if (p) {
        p = __ct__7GOM_furFv(p);
    }
    mat_AllGoms__3GOM[10].obj = (GOM*)p;

    p = fn_80076B78(0x14);
    if (p) {
        p = __ct__8GOM_wrapFv(p);
    }
    mat_AllGoms__3GOM[11].obj = (GOM*)p;
}
#pragma pop

// GOM::UnRegisterAll(): Destroy() on each registry entry.
void GOM::UnRegisterAll() {
    for (unsigned long i = 0; i < 12; i++) {
        mat_AllGoms__3GOM[i].obj->Destroy();
    }
}

// GOM::po_CreateFromBuffer(buf, idx): dispatches to the registry entry idx.
GOM* GOM::po_CreateFromBuffer(unsigned long** buf, unsigned long idx) {
    return mat_AllGoms__3GOM[idx].obj->po_CreateFromBuffer(buf);
}

// GOM::UseCBVertex(): once per frame, copies the vertex array into the 0x8A4 buffer and swaps it in.
void GOM::UseCBVertex() {
    K3D_S_* s = lbl_8054E178;
    if ((s->f41c & 4) == 0) {
        s->f41c |= 0x00800004;
        s = lbl_8054E178;
        unsigned long n = s->n434;
        void* src = s->p8a4;
        memcpy(src, s->p444, n * 12);
        s = lbl_8054E178;
        s->p444 = s->p8a4;
    }
}

// Unnamed GOM virtual slots (free functions with self as the first argument).
extern "C" long fn_80255150(void* self, void* mat) { return 0; }
extern "C" long fn_80255158(void* self) { return 0; }
extern "C" void fn_80255160(void* self) {}
extern "C" void fn_80255164(void* self) {}
extern "C" void fn_80255168(void* self) {}
extern "C" long fn_8025516C(void* self, unsigned long a, unsigned long b) { return 0; }
extern "C" long fn_80255174(void* self, unsigned long a, unsigned long b) { return 0; }
extern "C" float fn_8025517C(void* self, unsigned long a, unsigned long b) { return 0.0f; }
extern "C" void fn_80255184(void* self, unsigned long a, unsigned long b, long c) {}
GOM_empty2::~GOM_empty2() {}

extern "C" long fn_802551D8(void* self) { return 1; }

void GOM_empty2::Destroy() {
    delete this;
}

extern "C" void fn_80255200(void* self, void* vi) {}
extern "C" void fn_80255204(void* self) {}
extern "C" void* fn_80255208(void* self) { return 0; }
