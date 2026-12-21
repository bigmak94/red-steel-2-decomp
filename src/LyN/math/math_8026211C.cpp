// K3D_TRG (trail/rectangle geometry): XMen trail smoothing, the four vertex-buffer fills (rectangles, trail, profiler,
// strip indices), lifecycle and buffer management at 0x8026211C-0x802643B8. Packet D0297.
// The fills (0x80262214 trail, 0x80262D18 rectangles, 0x80263154 profiler) match logic, blocks and stack layout; only register allocation differs.
// K3D_TRG layout (from the asm): vptr 0x00 (K3D_visual base, size 0x18, BV at 0x14), 0x20 K3D_VertexBuffer_S*,
//   0x24 MTH box, 0x48 vertex format, 0x4C K3D_VisualInstance, 0x104 self, 0x10C LOA ref, 0x119/0x11A/0x11E bytes,
//   0x194 cached vertex format, 0x1CC index block (vtable), 0x1D0 element table, 0x1D4 mode byte, 0x1D8..0x200
//   block (memset in the ctor), 0x1DC element count, 0x1E0-0x1F0 sizes, 0x1E4 rect count, 0x1F4 half, 0x1F8 mode,
//   0x200 mode-data pointer, 0x204 flag.
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

struct TRG_tt_XMen_Trail_Memory_;
struct K3D_VisualInstance;
struct K3D_VertexFormat;
struct K3D_material;
struct BV_BoundingVolume;
struct K3D_Heap;
class BV_OOBox {
public:
    BV_OOBox();
    static inline void* operator new(unsigned long);   // TOOdynpool<BV_OOBox>::po_Alloc (lbl_8054DB48)
};
struct MTH_tt_TrMatrix;

// Rectangle link: two vectors at 0x0C and 0x18, flags word at 0x2C.
struct TRG_tt_Rectangle_Link_ {
    char p0[0x0C];
    MTH_tt_Vector3 v0C;                        // +0x0C
    MTH_tt_Vector3 v18;                        // +0x18
    char p24[0x2C - 0x24];
    unsigned long f2C;                         // +0x2C bit 2 (0x2) selects the orientation path
};

// Vertex buffer (K3D_TRG+0x20): +0x1C flags word (top two bits kept, low 30 bits = frame stamp).
struct K3D_VertexBuffer_S {
    unsigned long d00, d04, d08, d0C, d10;     // +0x00 .. +0x10 stream offsets
    unsigned long n14;                         // +0x14 size
    unsigned long n18;                         // +0x18
    unsigned long n1C;                         // +0x1C flags
    void* p20;                                 // +0x20 lock owner
    char p24[4];
    char* d28;                                 // +0x28 data
    unsigned long n2C;                         // +0x2C
    unsigned long n30;                         // +0x30
};
// LockVertexBuffer output: the four stream write pointers (position 12, uv 8, colour 4, normal 12 bytes).
struct TRG_p_VBdata {
    char* d00;                                 // +0x00 positions
    char* d04;                                 // +0x04 uvs
    char* d08;                                 // +0x08 colours
    char* d0C;                                 // +0x0C normals
};

struct K3D_geometric_tt_UV_ { float u, v; };
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" K3D_geometric_tt_UV_* __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_(K3D_geometric_tt_UV_* d, const K3D_geometric_tt_UV_* s);
extern char lbl_804A807C[0x480];               // K3D heap
extern char* lbl_8054E178;                     // K3D root
extern char __vt__7K3D_TRG[];
extern char __vt__10K3D_visual[];
extern char lbl_804C17C0[];                    // Rectangles buffer lock block
extern char lbl_804C17F4[];                    // Profiler buffer lock block
extern char lbl_80424200[];                    // zero vector
extern char lbl_8054E0E1, lbl_8054E0E2;        // one-time init flags
extern float lbl_8054F060;                     // 0.0f
extern float lbl_8054F078;                     // 1.0f
extern float lbl_8054F0DC;                     // 0.5f (sdata2)
extern float lbl_8054D1A0;                     // 0.5f
extern float lbl_8054FBA8;
extern double lbl_8054F058;                    // 0x4330 bias for u16 -> float
extern double lbl_8054F340;

#define K3D_S_FIELD(T, off) (*(T*)(lbl_8054E178 + (off)))
extern char MTH_gt_TrMatrixIdentity[];

// Virtual slot at byte offset `off` of the object's vtable (vptr at 0). Offset 8 is the deleting destructor.
static inline void* VSlot(void* o, unsigned long off) { return (*(void***)o)[off / 4]; }
static inline void VSlot_dtor(void* o) { ((void (*)(void*, unsigned long))VSlot(o, 8))(o, 1); }

// BV_OOBox pool (TOOdynpool<BV_OOBox>), as in math_8025C6F0.cpp for BV_AABox.
template <class T> struct TOOdynpool {
    struct PoolHeader {
        unsigned long freeHead;   // 0x00
        unsigned long capacity;   // 0x04
        unsigned long used;       // 0x08
        char* items;              // 0x0C
        T* po_AllocItem();
        inline PoolHeader(T* buf, unsigned long cnt);       // builds the free list 0, 1, .., cnt-1, -1
        static void* operator new(unsigned long, void* p) { return p; }
    };
    PoolHeader** pages;       // 0x00
    unsigned long count;      // 0x04
    unsigned long capacity;   // 0x08
    unsigned long perPage;    // 0x0C
    unsigned long align;      // 0x10
    inline T* po_Alloc();     // operator new of the pooled class
};
typedef TOOdynpool<BV_OOBox>::PoolHeader BVOO_Page;
typedef TOOdynpool<BV_OOBox> BVOO_PoolRoot;
extern BVOO_PoolRoot* lbl_8054DB48;

// Mode data at K3D_TRG+0x200 (only the fields read here).
struct TRG_ModeData {
    char p0[0x04];
    unsigned long n04;            // +0x04 trail flags (bit 0 = 4x subdivided trail, bit 0x20 = uv variant)
    unsigned long n08;            // +0x08 trail item count
    unsigned long n0C;            // +0x0C element count of the index fill / trail head position
    unsigned long n10;            // +0x10 rectangle count (mode 1)
    unsigned long n14;            // +0x14 active rectangles (mode 1)
    char p18[0x20 - 0x18];
    unsigned long n20;            // +0x20 dirty flag (mode 1, cleared after the fill)
    char p24[0x30 - 0x24];
    unsigned long n30;            // +0x30 trail: log2 of the points per item
    unsigned long n34;            // +0x34 trail: colour word
    char p38[0x3C - 0x38];
    unsigned char* p3C;           // +0x3C trail items (0x40 each, +0x20 active)
    unsigned char* p40;           // +0x40 trail point records
    char p44[0x48 - 0x44];        // +0x44 trail: scratch point buffer (0x600 bytes, then 0x644 second buffer)
    unsigned short h48;           // +0x48
    char p4A[0x5C - 0x4A];
    unsigned char* p5C;           // +0x5C rectangle records (0x48 each, mode 1)
    char p60[0x6C - 0x60];
    unsigned long n6C;            // +0x6C
    unsigned long n70;            // +0x70
    unsigned long n74;            // +0x74
    unsigned long n78;            // +0x78
    unsigned long n7C;            // +0x7C
    unsigned long n80;            // +0x80
    unsigned long n84;            // +0x84
    unsigned long n88;            // +0x88
    unsigned long n8C;            // +0x8C
    unsigned long n90;            // +0x90
    unsigned long n94;            // +0x94
};

// LOA reference record at K3D_TRG+0x10C: h2 = count of the table, arr4 = material pointers, n0C = owner.
struct TRG_Ref {
    char p0[2];
    unsigned short h2;            // +0x02
    void** arr4;                  // +0x04
    char p8[4];
    unsigned long n0C;            // +0x0C
};

extern "C" void fn_800EC5CC(void* dst, const void* a, const void* b, float t);
extern "C" void fn_80033584(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);
extern "C" void fn_800BAEF0(MTH_tt_Vector3* dst, const void* src);
extern "C" void fn_8003A7FC(MTH_tt_Vector3* out, MTH_tt_Vector3* in);
extern "C" void fn_800BAEF0(MTH_tt_Vector3* dst, const void* src);
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void fn_80010CE0(void* a, void* b, void* c);
extern "C" unsigned long fn_802A61DC(float f);
extern "C" void* fn_8024420C(void* p);
extern "C" void fn_8022AC14(void* p);
extern "C" void fn_8022A8A8(void* p);
extern "C" void fn_8022ABB4(void* p);
extern "C" int fn_80031E0C(void* self);
extern "C" void fn_80275464(void* mgr, void* vb);
extern "C" void* fn_80276FD4(void* mgr);
extern "C" void* fn_80275D18(void* ib, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_802768A4(void* ib, unsigned long a, unsigned long b, unsigned long c, long d, unsigned long e);
extern "C" void fn_80261308(void* self, void* lock);
extern "C" void fn_802762D4(void* ib);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long align);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long flag);
extern "C" void* fn_80007368(void* heap);
extern "C" long fn_800179D0(void* pool, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void Release__17BV_BoundingVolumeFv(void* bv);
extern "C" void MTH_SetDefaultBox__FP10MTH_tt_Box(void* box);
extern "C" void MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void MTH_Matrix44SetIdentity__FP15MTH_tt_Matrix44(MTH_tt_Matrix44* m);
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void XMen_Smooth3Coords(TRG_tt_XMen_Trail_Memory_* a, TRG_tt_XMen_Trail_Memory_* b, TRG_tt_XMen_Trail_Memory_* c);
extern "C" void DrawCurrentMaskOr__3K3DFUl(void* k3d, unsigned long mask);

// K3D_VisualInstance: sub-object at K3D_TRG+0x4C (only its constructor, destructor and methods are used here).
extern "C" void __ct__18K3D_VisualInstanceFv(void* self);
extern "C" void __dt__18K3D_VisualInstanceFv(void* self, short del);
extern "C" void ForceUseFirstRLI__18K3D_VisualInstanceFv(void* self);
extern "C" void SetMatrix__19K3D_GraphicInstanceFRC15MTH_tt_TrMatrix(void* self, const MTH_tt_TrMatrix* m);
extern "C" void SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(void* self, void* bv);
extern "C" void* GetVertexFormat__23K3D_VertexFormatManagerFUl(void* mgr, unsigned long id);
extern "C" void ReleaseVertexFormat__23K3D_VertexFormatManagerFP16K3D_VertexFormat(void* mgr, void* vf);
extern "C" void SetVertexFormat__23K3D_VertexFormatManagerFPP16K3D_VertexFormatUl(void* mgr, void* vf, unsigned long id);
extern "C" void* CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(void* mgr, unsigned long a, unsigned long b);
extern "C" void* __ct__8BV_OOBoxFv(void* self);

// K3D_visual: vptr + 0x10 bytes + BV at 0x14 (size 0x18). Slots 1..17 are declared to fix the vtable indices.
class K3D_visual {
public:
    virtual ~K3D_visual();
    K3D_visual();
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
    virtual void* vf17(unsigned long a, unsigned long b);   // +0x4C (ReInit stores the result at +0x5C)
    char p4[0x10];
    void* bv14;                                              // +0x14 BV pointer
};

class K3D_TRG : public K3D_visual {
public:
    K3D_TRG();
    virtual ~K3D_TRG();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    void Clear();
    void ReleaseContent();
    int DestroyBuffers();
    void Destroy();
    void InitVisualInstance();
    void ReInit();
    int CreateBuffers();
    void Duplicate(K3D_TRG* dst);
    int UpdateVertexFormat();
    int FillVertexBuffer();
    int Rectangles_FillVB();
    int Profiler_FillVB();
    int Skidmarks_FillVB();
    int SetGeometry(K3D_VisualInstance* vi, K3D_VertexFormat* vf);
    void SetVertexBufferInfo();
    void SetIndexInfo(unsigned long a, unsigned long idx);
    int LockVertexBuffer(K3D_VertexBuffer_S* vbuf, TRG_p_VBdata* out);
    void ComputeRectanglesOrientation(TRG_tt_Rectangle_Link_* r, MTH_tt_Matrix44* m);
    unsigned long GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat);

    char p18[0x20 - 0x18];
    K3D_VertexBuffer_S* vb20;                  // +0x20
    char p24[0x48 - 0x24];
    K3D_VertexFormat* vf48;                    // +0x48
    char p4C[0x5C - 0x4C];
    void* p5C;                                 // +0x5C (ReInit)
    unsigned long p60;                         // +0x60 (ctor)
    char p64[0x104 - 0x64];
    void* self104;                             // +0x104 (self)
    char p108[0x10C - 0x108];
    void* p10C;                                // +0x10C LOA ref
    char p110[0x119 - 0x110];
    unsigned char b119;                        // +0x119
    unsigned char b11A;                        // +0x11A
    char p11B[0x11E - 0x11B];
    unsigned char b11E;                        // +0x11E
    char p11F[0x194 - 0x11F];
    void* vf194;                               // +0x194
    char p198[0x1CC - 0x198];
    void* p1CC;                                // +0x1CC index block
    void** tbl1D0;                             // +0x1D0 element table
    unsigned char b1D4;                        // +0x1D4 mode byte
    char p1D5[0x1D8 - 0x1D5];
    char p1D8[0x1DC - 0x1D8];
    unsigned long n1DC;                        // +0x1DC element count
    unsigned long m1E0;                        // +0x1E0
    unsigned long n1E4;                        // +0x1E4 rect count
    unsigned long m1E8;                        // +0x1E8
    unsigned long n1EC;                        // +0x1EC
    unsigned long m1F0;                        // +0x1F0
    unsigned short h1F4;                       // +0x1F4
    char p1F6[0x1F8 - 0x1F6];
    unsigned long m1F8;                        // +0x1F8 mode
    unsigned long m1FC;                        // +0x1FC
    TRG_ModeData* p200;                        // +0x200 mode data
    unsigned long m204;                        // +0x204 flag
};

class TRG_IndexBlock {   // K3D index block (0x2C bytes); slot 0x14 sets up the index range
public:
    virtual ~TRG_IndexBlock();
    virtual void vf1();
    virtual void vf2();
    virtual void SetRange(unsigned long a, unsigned long n, unsigned long type, long b, unsigned long c);
};

extern "C" int fn_80262214(K3D_TRG* self);
extern "C" void fn_80263EEC(K3D_TRG* self);

// ---------------------------------------------------------------------------------------------
// 0x8026211C: XMen_Smooth_BufferVB (trail memory smoothing, pairs of 0x18-byte records)
// ---------------------------------------------------------------------------------------------
// The named pointer temporaries and their declaration order (mid, u, t, r, hs, stride, q, end) decide the callee-saved registers.
void XMen_Smooth_BufferVB(TRG_tt_XMen_Trail_Memory_* p, unsigned long n, unsigned long k) {
    char* mid;
    char* u;
    char* t;
    char* r;
    unsigned long hs;
    unsigned long stride;
    char* q;
    char* end;
    unsigned long step = (1UL << (k + 2)) * 0x18;
    unsigned long half = n >> 1;
    char* base = (char*)p;
    stride = n * 0x18;
    hs = half * 0x18;
    q = base;
    end = base + step - stride;
    mid = end + hs;
    fn_800EC5CC(mid, base, end, lbl_8054F0DC);
    fn_800EC5CC(mid + 0xC, base + 0xC, end + 0xC, lbl_8054F0DC);
    while (q < end) {
        u = q + stride;
        t = q + hs;
        fn_800EC5CC(t, q, u, lbl_8054F0DC);
        fn_800EC5CC(t + 0xC, q + 0xC, u + 0xC, lbl_8054F0DC);
        q += stride;
    }
    XMen_Smooth3Coords((TRG_tt_XMen_Trail_Memory_*)base, (TRG_tt_XMen_Trail_Memory_*)mid, (TRG_tt_XMen_Trail_Memory_*)(base + hs));
    r = base + stride;
    while (r <= end) {
        XMen_Smooth3Coords((TRG_tt_XMen_Trail_Memory_*)r, (TRG_tt_XMen_Trail_Memory_*)(r - hs), (TRG_tt_XMen_Trail_Memory_*)(r + hs));
        r += stride;
    }
}

// Vector copy through a compiler-allocated paired-single register (MTH_M_VecCopy with a register temporary).
// Hand-written paired-single code in the original; plain C equivalent: d->x = s->x; d->y = s->y; d->z = s->z.
// Forced-inline functions rather than macros: the operand pointers are then compiler temporaries that rank above the
// loop variables in the callee-saved registers (a macro with `register` locals ranks them below: Rectangles_FillVB).
static inline __attribute__((always_inline)) void TRG_VecCopyF(register MTH_tt_Vector3* _d, register const MTH_tt_Vector3* _s) { register float _t; asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
static inline __attribute__((always_inline)) void TRG_VecCopyPSF(register MTH_tt_Vector3* _d, register const MTH_tt_Vector3* _s) { register float _a, _b; asm { psq_l _a, 0(_s), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _a, 0(_d), 0, 0; psq_st _b, 8(_d), 1, 0 } }
#define TRG_VecCopy(d, s) TRG_VecCopyF((d), (s))
#define TRG_VecCopyPS(d, s) TRG_VecCopyPSF((d), (s))
extern "C" void memset_generic(void* d, int c, unsigned long n);
extern "C" void fn_80017540(float* out, float x, float y, float z);
extern "C" float PSVECMag(float* v);
extern "C" void* u_LockIndexBufferShared__27K3D_VertexBufferManager_WIIFUlUlP15K3D_IndexBufferPPv(void* mgr, unsigned long size, unsigned long type, void* rec, void** outIdx);
extern "C" unsigned long* fn_80262B38(unsigned long* out, unsigned long x, unsigned long y, unsigned long base);
extern "C" unsigned short* fn_80262B70(unsigned short* out, unsigned short x, unsigned short y, unsigned long base);
extern "C" unsigned char* fn_80262BC8(unsigned char* out, unsigned char x, unsigned char y, unsigned long base);
extern char lbl_8054E0E0;
extern char lbl_804C178C[];

// One index strip of the element type (1: 8-bit, 2: 16-bit, 4: 32-bit indices).
#define STRIP(type, out, x, y, base)     switch (type) {     case 1: (out) = (void*)((unsigned char* (*)(unsigned char*, unsigned long, unsigned long, unsigned long))fn_80262BC8)((unsigned char*)(out), (x), (y), (base)); break;     case 2: (out) = (void*)((unsigned short* (*)(unsigned short*, unsigned long, unsigned long, unsigned long))fn_80262B70)((unsigned short*)(out), (x), (y), (base)); break;     case 4: (out) = (void*)fn_80262B38((unsigned long*)(out), (x), (y), (base)); break;     }

// 0x80262214: K3D_TRG trail fill (mode 4). For each trail item (counting down): index strips over its points,
// the points copied to the scratch buffer at +0x44 (4x subdivided and smoothed with XMen_Smooth_BufferVB when flag
// bit 0 is set), arc-length texture coordinates, and in subdivided mode the vertices (position, colour +0x34,
// normal (0,0,1)). Without subdivision the vertices of all items are emitted after the loop from the records at +0x40.
// Mode data (K3D_TRG+0x200): +0x04 flags, +0x08 item count, +0x0C head position, +0x30 log2 points per item,
// +0x34 colour, +0x3C items (0x40 each, +0x20 active), +0x40 point records (0x18 each, two points).
struct TRG_V3w { float v[3]; };
struct TRG_Mem6 { TRG_V3w a, b; };   // one trail record (two points), copied as a struct
inline float TRG_SegLen(void* a, void* b) {
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, a, b);
    return PSVECMag((float*)&d);
}
// NONMATCHING: 98.9% logic and stack layout verified; only scratch-register numbering differs (the m->n30 / p40 /
// cnt temporaries of the arc-length and strip set-up blocks, and the float-constant label names)
extern "C" int fn_80262214(K3D_TRG* self) {
    void* ip;
    MTH_tt_Vector3 nrm;
    TRG_p_VBdata lk;
    TRG_Mem6* hd;
    unsigned char* ibuf;
    unsigned char* uvb;
    TRG_Mem6* hs;
    unsigned long j;
    unsigned long step;
    MTH_tt_Vector3* src0;
    unsigned long nTri;
    unsigned long nVtx;
    unsigned long totV;
    unsigned long vbase;
    unsigned long ioff;
    unsigned long item;
    void* rec;
    TRG_Mem6* pd;
    unsigned long pr;
    TRG_Mem6* ps;
    unsigned long rv;
    unsigned long act;
    if (!lbl_8054E0E0) {
        fn_8024420C(lbl_804C178C);
        lbl_8054E0E0 = 1;
    }
    TRG_ModeData* m = self->p200;
    vbase = 0;
    ioff = 0;
    src0 = 0;
    act = m->n08;
    if (act == 0) return 0;
    for (unsigned long k = 0; k < m->n08; k++) {
        if (*(unsigned long*)(m->p3C + k * 0x40 + 0x20) == 0) act--;
    }
    if (act == 0) return 0;
    if (m->n04 & 1) {
        unsigned long p = 1UL << m->n30;
        nTri = (p - 1) * 8;
        unsigned long p2 = p * 2;
        nVtx = p2 * 4;
    } else {
        unsigned long p = 1UL << m->n30;
        nTri = (p - 1) * 2;
        nVtx = p * 2;
    }
    self->n1DC = 1;
    self->n1EC = nTri * act;
    totV = nVtx * act;
    self->m1E0 = totV;
    self->m1E8 = self->n1EC * 3;
    if (!self->LockVertexBuffer((K3D_VertexBuffer_S*)lbl_804C178C, &lk)) return 0;

    TRG_p_VBdata lk0 = lk;
    rec = **(void***)((char*)self->p1CC + 0x0C);
    ibuf = (unsigned char*)u_LockIndexBufferShared__27K3D_VertexBufferManager_WIIFUlUlP15K3D_IndexBufferPPv(
        *(void**)(lbl_8054E178 + 0x8E0), self->m1E8 * act, (self->m1E8 < 0x100) ? 1 : 2, rec, &ip);
    uvb = (unsigned char*)lk0.d04;
    item = self->p200->n08;
    while (item-- != 0) {
        self->SetIndexInfo((unsigned long)(ibuf + ioff * 3), 0);
        memset_generic((char*)self->p200 + 0x644, 0, 0x600);
        memset_generic((char*)self->p200 + 0x44, 0, 0x600);
        unsigned long sh;
        m = self->p200;
        if (m->n04 & 1) {
            // copy the item's points to every 4th slot of the scratch buffer, then subdivide twice
            unsigned long n = 1UL << m->n30;
            TRG_Mem6* src = (TRG_Mem6*)(m->p40 + (item << m->n30) * 0x18);
            TRG_Mem6* dst = (TRG_Mem6*)((char*)m + 0x44);
            for (; n != 0; n--) {
                *dst = *src;
                src++;
                dst += 4;
            }
            unsigned long cnt;
            TRG_ModeData* m2 = self->p200;
            cnt = m2->n0C;
            j = 2;
            hd = (TRG_Mem6*)((char*)m2 + 0x44) + (cnt << 2);
            hs = (TRG_Mem6*)m2->p40 + cnt + (item << m2->n30);
            pd = hd - 4;
            ps = hs - 1;
            if (cnt == 0) {
                pd += 1UL << (m2->n30 + 2);
                ps += 1UL << m2->n30;
            }
            do {
                XMen_Smooth_BufferVB((TRG_tt_XMen_Trail_Memory_*)((char*)self->p200 + 0x44), 1UL << j--, self->p200->n30);
                *hd = *hs;
                *pd = *ps;
            } while (j != 0);
            rv = 2;
            sh = self->p200->n30;
        } else {
            rv = 0;
            sh = m->n30;
            src0 = (MTH_tt_Vector3*)m->p40 + (item << sh);
        }

        // index strips: from the head position to the end of the item, then from its start to the head
        step = 1UL << rv;
        pr = 0;
        unsigned long prev = (1UL << (sh + rv)) - 1;
        while (pr + step - 1 < (self->p200->n0C << rv)) {
            STRIP(*(unsigned long*)((char*)rec + 0x0C), ip, pr, prev, vbase);
            prev = pr;
            pr++;
        }
        if (rv != 0 && self->p200->n0C == 0) {
            pr = 1;
            prev = 0;
        } else {
            pr = pr + step;
            prev = pr - 1;
        }
        while (pr < (1UL << (self->p200->n30 + rv))) {
            STRIP(*(unsigned long*)((char*)rec + 0x0C), ip, pr, prev, vbase);
            prev = pr;
            pr++;
        }

        // arc length of the item (both runs), as 1 / length
        m = self->p200;
        unsigned long cnt = m->n0C;
        float acc;
        float scale = 0.0f;
        unsigned char* pv = 0;
        unsigned long q = ((1UL << m->n30) - cnt) << rv;
        unsigned char* pa = (unsigned char*)m + 0x44 + ((cnt * 2) << rv) * 0xC;
        while (q-- != 0) {
            if (pv) scale += TRG_SegLen(pv, pa);
            pv = pa;
            pa += 0x18;
        }
        pa = (unsigned char*)self->p200 + 0x44;
        q = self->p200->n0C << rv;
        while (q-- != 0) {
            if (pv) scale += TRG_SegLen(pv, pa);
            pv = pa;
            pa += 0x18;
        }
        if (0.0f != scale) scale = 1.0f / scale;

        // texture coordinates: u = 0 / 1 across the strip, v = normalised arc length
        m = self->p200;
        pv = 0;
        acc = 0.0f;
        float seg = acc;
        cnt = m->n0C;
        unsigned long o = (cnt * 2) << rv;
        pa = (unsigned char*)m + 0x44 + o * 0xC;
        q = ((1UL << m->n30) - cnt) << rv;
        if (m->n04 & 0x20) {
            unsigned long uo = o * 8;
            while (q-- != 0) {
                if (pv) seg = scale * TRG_SegLen(pv, pa);
                float* w = (float*)(uvb + uo);
                w[0] = 0.0f;
                acc += seg;
                w[1] = acc;
                w[2] = 1.0f;
                w[3] = acc;
                uo += 0x10;
                pv = pa;
                pa += 0x18;
            }
            uo = 0;
            pa = (unsigned char*)self->p200 + 0x44;
            q = self->p200->n0C << rv;
            while (q-- != 0) {
                if (pv) seg = scale * TRG_SegLen(pv, pa);
                float* w = (float*)(uvb + uo);
                w[0] = 0.0f;
                acc += seg;
                w[1] = acc;
                w[2] = 1.0f;
                w[3] = acc;
                uo += 0x10;
                pv = pa;
                pa += 0x18;
            }
        } else {
            unsigned long uo = o * 8;
            while (q-- != 0) {
                if (pv) seg = scale * TRG_SegLen(pv, pa);
                float* w = (float*)(uvb + uo);
                w[0] = 0.0f;
                acc += seg;
                w[1] = acc;
                w[2] = 1.0f;
                w[3] = acc;
                uo += 0x10;
                pv = pa;
                pa += 0x18;
            }
            uo = 0;
            pa = (unsigned char*)self->p200 + 0x44;
            q = self->p200->n0C << rv;
            while (q-- != 0) {
                if (pv) seg = scale * TRG_SegLen(pv, pa);
                float* w = (float*)(uvb + uo);
                w[0] = 0.0f;
                acc += seg;
                w[1] = acc;
                w[2] = 1.0f;
                w[3] = acc;
                uo += 0x10;
                pv = pa;
                pa += 0x18;
            }
        }

        // subdivided trail: the vertices of this item from the scratch buffer
        if (self->p200->n04 & 1) {
            unsigned long n = nVtx;
            src0 = (MTH_tt_Vector3*)((char*)self->p200 + 0x44);
            while (n-- != 0) {
                fn_80017540((float*)&nrm, 0.0f, 0.0f, 1.0f);
                TRG_VecCopy((MTH_tt_Vector3*)lk.d00, src0++);
                *(unsigned long*)lk.d08 = self->p200->n34;
                TRG_VecCopy((MTH_tt_Vector3*)lk.d0C, &nrm);
                lk.d00 += 0xC;
                lk.d04 += 8;
                lk.d08 += 4;
                lk.d0C += 0xC;
            }
        }
        vbase += nVtx;
        ioff += nTri;
    }

    // plain trail: all vertices from the point records of the last item processed
    if (!(self->p200->n04 & 1)) {
        while (totV-- != 0) {
            fn_80017540((float*)&nrm, 0.0f, 0.0f, 1.0f);
            TRG_VecCopy((MTH_tt_Vector3*)lk.d00, src0++);
            *(unsigned long*)lk.d08 = self->p200->n34;
            TRG_VecCopy((MTH_tt_Vector3*)lk.d0C, &nrm);
            lk.d00 += 0xC;
            lk.d04 += 8;
            lk.d08 += 4;
            lk.d0C += 0xC;
        }
    }
    fn_80261308(self, lbl_804C178C);
    return 1;
}

// 0x80262B38: writes six 32-bit indices of a strip (a, a+1, b+1, a, b+1, b), returns the pointer past them.
extern "C" unsigned long* fn_80262B38(unsigned long* out, unsigned long x, unsigned long y, unsigned long base) {
    unsigned long a = (x << 1) + base;
    unsigned long b = (y << 1) + base;
    unsigned long b1 = b + 1;
    out[0] = a;
    out[1] = a + 1;
    out[2] = b1;
    out[3] = a;
    out[4] = b1;
    out[5] = b;
    return out + 6;
}

// 0x80262B70: the same strip as 16-bit indices (six halfwords).
extern "C" unsigned short* fn_80262B70(unsigned short* out, unsigned short x, unsigned short y, unsigned long base) {
    unsigned long a = (unsigned short)(x << 1) + base;
    unsigned long b = (unsigned short)(y << 1) + base;
    out[0] = (unsigned short)a;
    out[1] = (unsigned short)(a + 1);
    out[2] = (unsigned short)(b + 1);
    out[3] = (unsigned short)a;
    out[4] = (unsigned short)(b + 1);
    out[5] = (unsigned short)b;
    return out + 6;
}

// 0x80262BC8: the same strip as 8-bit indices (six bytes).
extern "C" unsigned char* fn_80262BC8(unsigned char* out, unsigned char x, unsigned char y, unsigned long base) {
    unsigned long a = (unsigned char)(x << 1) + base;
    unsigned long b = (unsigned char)(y << 1) + base;
    out[0] = (unsigned char)a;
    out[1] = (unsigned char)(a + 1);
    out[2] = (unsigned char)(b + 1);
    out[3] = (unsigned char)a;
    out[4] = (unsigned char)(b + 1);
    out[5] = (unsigned char)b;
    return out + 6;
}

// 0x80262C20: K3D_TRG::ComputeRectanglesOrientation(rect, matrix). The matrix rows are its three vectors
// (row 0 at +0x00, row 1 at +0x10, row 2 at +0x20).
void K3D_TRG::ComputeRectanglesOrientation(TRG_tt_Rectangle_Link_* r, MTH_tt_Matrix44* m) {
    MTH_Matrix44SetIdentity__FP15MTH_tt_Matrix44(m);
    if (r->f2C & 2) {
        fn_80033584((MTH_tt_Vector3*)m->m[2], &r->v18);
        fn_80033584((MTH_tt_Vector3*)m->m[1], (const MTH_tt_Vector3*)lbl_80424200);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)m->m[0], (MTH_tt_Vector3*)m->m[1], (MTH_tt_Vector3*)m->m[2]);
        fn_80033584((MTH_tt_Vector3*)m->m[0], (MTH_tt_Vector3*)m->m[0]);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)m->m[1], (MTH_tt_Vector3*)m->m[2], (MTH_tt_Vector3*)m->m[0]);
        fn_80033584((MTH_tt_Vector3*)m->m[1], (MTH_tt_Vector3*)m->m[1]);
        fn_8003A7FC((MTH_tt_Vector3*)m->m[2], (MTH_tt_Vector3*)m->m[2]);
    } else {
        fn_80033584((MTH_tt_Vector3*)m->m[2], &r->v18);
        fn_80033584((MTH_tt_Vector3*)m->m[1], &r->v0C);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)m->m[0], (MTH_tt_Vector3*)m->m[1], (MTH_tt_Vector3*)m->m[2]);
        fn_80033584((MTH_tt_Vector3*)m->m[0], (MTH_tt_Vector3*)m->m[0]);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)m->m[2], (MTH_tt_Vector3*)m->m[1], (MTH_tt_Vector3*)m->m[0]);
        fn_80033584((MTH_tt_Vector3*)m->m[2], (MTH_tt_Vector3*)m->m[2]);
    }
}

// 0x80262D18: K3D_TRG::Rectangles_FillVB(). Each active rectangle (flag bit 0 of +0x2C) becomes a quad: the corners are
// centre +- half-axes (rows 0/1 of its orientation, scaled by +0x24 / +0x28), written as position (12 bytes), uv (8),
// attribute word (4) and normal (12) streams. Flag bit 2 packs a fraction of +0x38 into the attribute.
struct TRG_RectRec { unsigned char d[0x48]; };   // rectangle record (TRG_tt_Rectangle_Link_, 0x48 bytes)
// EQUIVALENT: runtime helper not yet named (the only difference is `bl fn_802A61DC` vs `bl __cvt_fp2unsigned`)
int K3D_TRG::Rectangles_FillVB() {
    MTH_tt_Matrix44 mat;
    MTH_tt_Vector3 c[4];
    K3D_geometric_tt_UV_ uvs[4];
    MTH_tt_Vector3 A, B, R1, P;
    TRG_p_VBdata lk;
    if (!lbl_8054E0E1) {
        fn_8024420C(lbl_804C17C0);
        lbl_8054E0E1 = 1;
    }
    if (((TRG_ModeData*)this->p200)->n14 == 0) return 0;
    uvs[0].u = 0.0f; uvs[0].v = 1.0f;
    uvs[1].u = 0.0f; uvs[1].v = 0.0f;
    uvs[2].u = 1.0f; uvs[2].v = 0.0f;
    uvs[3].u = 1.0f; uvs[3].v = 1.0f;
    this->SetIndexInfo(0, 0);
    if (!this->LockVertexBuffer((K3D_VertexBuffer_S*)lbl_804C17C0, &lk)) return 0;

    for (unsigned long ri = 0; ri < this->p200->n10; ri++) {
        unsigned char* rec = ((TRG_RectRec*)this->p200->p5C)[ri].d;
        if (!(*(unsigned long*)(rec + 0x2C) & 1)) continue;
        TRG_VecCopy(&P, (MTH_tt_Vector3*)rec);
        this->ComputeRectanglesOrientation((TRG_tt_Rectangle_Link_*)rec, &mat);
        fn_8003A7FC(&A, (MTH_tt_Vector3*)mat.m[0]);
        TRG_VecCopyPS(&B, (MTH_tt_Vector3*)mat.m[2]);
        TRG_VecCopyPS(&R1, (MTH_tt_Vector3*)mat.m[1]);
        unsigned char* p44 = *(unsigned char**)(rec + 0x44);
        if (p44) {
            fn_800BAEF0(&P, p44);
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&P, &P, (MTH_tt_Vector3*)(p44 + 0x80));
            fn_800BAEF0(&A, *(unsigned char**)(rec + 0x44));
            fn_800BAEF0(&B, *(unsigned char**)(rec + 0x44));
            fn_800BAEF0(&R1, *(unsigned char**)(rec + 0x44));
        }
        fn_80015FD4(&A, &A, *(float*)(rec + 0x24));
        fn_80015FD4(&B, &B, *(float*)(rec + 0x28));
        fn_80010CE0(&c[0], &P, &A);
        fn_80010CE0(&c[0], &c[0], &B);
        fn_80010CE0(&c[1], &P, &A);
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&c[1], &c[1], &B);
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&c[2], &P, &A);
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&c[2], &c[2], &B);
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&c[3], &P, &A);
        fn_80010CE0(&c[3], &c[3], &B);

        unsigned long attr;
        if (*(unsigned long*)(rec + 0x2C) & 4) {
            float a = __fabsf(*(float*)(rec + 0x30));
            unsigned long w = *(unsigned long*)(rec + 0x38);
            float b = *(float*)(rec + 0x34);
            float d = b - a;
            float t = (float)__fsel(-d, 0.0, d);
            attr = w & 0xFFFFFF00UL;
            attr |= (unsigned long)((float)(w & 0xFF) * (t / b));
        } else {
            attr = *(unsigned long*)(rec + 0x38);
        }

        TRG_VecCopy((MTH_tt_Vector3*)lk.d00, &c[0]);
        __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_((K3D_geometric_tt_UV_*)lk.d04, &uvs[0]);
        *(unsigned long*)lk.d08 = attr;
        TRG_VecCopy((MTH_tt_Vector3*)lk.d0C, &R1);
        TRG_VecCopy((MTH_tt_Vector3*)(lk.d00 + 0x0C), &c[1]);
        __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_((K3D_geometric_tt_UV_*)(lk.d04 + 0x08), &uvs[1]);
        *(unsigned long*)(lk.d08 + 0x04) = attr;
        TRG_VecCopy((MTH_tt_Vector3*)(lk.d0C + 0x0C), &R1);
        TRG_VecCopy((MTH_tt_Vector3*)(lk.d00 + 0x18), &c[2]);
        __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_((K3D_geometric_tt_UV_*)(lk.d04 + 0x10), &uvs[2]);
        *(unsigned long*)(lk.d08 + 0x08) = attr;
        TRG_VecCopy((MTH_tt_Vector3*)(lk.d0C + 0x18), &R1);
        TRG_VecCopy((MTH_tt_Vector3*)(lk.d00 + 0x24), &c[3]);
        __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_((K3D_geometric_tt_UV_*)(lk.d04 + 0x18), &uvs[3]);
        *(unsigned long*)(lk.d08 + 0x0C) = attr;
        TRG_VecCopy((MTH_tt_Vector3*)(lk.d0C + 0x24), &R1);
        lk.d00 += 0x30;
        lk.d04 += 0x20;
        lk.d08 += 0x10;
        lk.d0C += 0x30;
    }
    this->p200->n20 = 0;
    fn_80261308(this, lbl_804C17C0);
    return 1;
}

// 0x80263154: K3D_TRG::Profiler_FillVB(). Profile vertices (0x3C-byte records at +0x8C, +0x70 per row) are emitted
// per non-zero entry of the mask array (+0x88, +0x80 entries): with +0x6C == 0 the whole row in order (v from the
// 16-byte rows at +0x7C, the last one from the previous row's +0xC), else two vertices per row entry (indices at
// +0x0/+0x4, v at +0x8/+0xC). u starts at 1 and steps down by 1/(+0x48) per mask entry, wrapping to 1 below -0.0001.
// Indices: a quad strip between consecutive mask entries that share a bit (16-bit indices).
// NONMATCHING: 98.8% logic, blocks and stack layout match; the u/step/limit float registers, the k/row-pointer pair of
// the row loop and the cur/hc/hp/nr*2 scratch registers of the index phase are ranked differently
struct TRG_ProfRow { unsigned long i0, i1; float v0, v1; };   // one profile row (16 bytes)
int K3D_TRG::Profiler_FillVB() {
    void* ip;
    K3D_geometric_tt_UV_ uv;
    MTH_tt_Vector3 n1;
    MTH_tt_Vector3 n0;
    TRG_p_VBdata lk;
    if (!lbl_8054E0E2) {
        fn_8024420C(lbl_804C17F4);
        lbl_8054E0E2 = 1;
    }
    TRG_ModeData* m = this->p200;
    if (m->n6C == 0) {
        this->m1E0 = m->n94;
    } else {
        this->m1E0 = (m->n80 - 1) * (m->n78 * 2);
    }
    this->n1EC = this->p200->n90;
    this->n1DC = 1;
    this->m1E8 = this->n1EC * 3;
    if (this->m1E0 == 0) return 0;
    if (!this->LockVertexBuffer((K3D_VertexBuffer_S*)lbl_804C17F4, &lk)) return 0;

    // vertices: one row of profile points per non-empty mask entry, u steps down by 1/h48 and wraps to 1
    m = this->p200;
    float step = 1.0f / (float)m->h48;
    float u = 1.0f;
    unsigned long* mk = (unsigned long*)m->n88;
    unsigned long* mkEnd = mk + m->n80;
    unsigned char* vb = (unsigned char*)m->n8C;
    while (mk < mkEnd) {
        if (*mk != 0) {
            unsigned char* runEnd = vb + this->p200->n70 * 0x3C;
            unsigned long k = 0;
            TRG_ProfRow* rows = (TRG_ProfRow*)this->p200->n7C;
            if (this->p200->n6C == 0) {
                while (vb < runEnd) {
                    uv.u = u;
                    if (k == this->p200->n78) uv.v = rows[k - 1].v1;
                    else uv.v = rows[k].v0;
                    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&n0, (MTH_tt_Vector3*)(vb + 0x18));
                    TRG_VecCopy((MTH_tt_Vector3*)lk.d00, (MTH_tt_Vector3*)vb);
                    __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_((K3D_geometric_tt_UV_*)lk.d04, &uv);
                    *(unsigned long*)lk.d08 = *(unsigned long*)(vb + 0x34);
                    TRG_VecCopy((MTH_tt_Vector3*)lk.d0C, &n0);
                    lk.d00 += 0x0C;
                    lk.d04 += 8;
                    lk.d08 += 4;
                    lk.d0C += 0x0C;
                    vb += 0x3C;
                    k++;
                }
            } else {
                for (k = 0; k < this->p200->n78; k++) {
                    uv.u = u;
                    unsigned long* e = (unsigned long*)&rows[k];
                    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&n0, (MTH_tt_Vector3*)(vb + e[0] * 0x3C + 0x18));
                    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&n1, (MTH_tt_Vector3*)(vb + e[1] * 0x3C + 0x18));
                    TRG_VecCopy((MTH_tt_Vector3*)lk.d00, (MTH_tt_Vector3*)(vb + e[0] * 0x3C));
                    uv.v = *(float*)(e + 2);
                    __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_((K3D_geometric_tt_UV_*)lk.d04, &uv);
                    *(unsigned long*)lk.d08 = *(unsigned long*)(vb + e[0] * 0x3C + 0x34);
                    TRG_VecCopy((MTH_tt_Vector3*)lk.d0C, &n0);
                    TRG_VecCopy((MTH_tt_Vector3*)(lk.d00 + 0x0C), (MTH_tt_Vector3*)(vb + e[1] * 0x3C));
                    uv.v = *(float*)(e + 3);
                    __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_((K3D_geometric_tt_UV_*)(lk.d04 + 8), &uv);
                    *(unsigned long*)(lk.d08 + 4) = *(unsigned long*)(vb + e[1] * 0x3C + 0x34);
                    TRG_VecCopy((MTH_tt_Vector3*)(lk.d0C + 0x0C), &n1);
                    lk.d00 += 0x18;
                    lk.d04 += 0x10;
                    lk.d08 += 8;
                    lk.d0C += 0x18;
                }
                vb += this->p200->n70 * 0x3C;
            }
        } else {
            vb += this->p200->n70 * 0x3C;
        }
        u -= step;
        mk++;
        if (u < -0.0001f) u = 1.0f;
    }

    // indices: a quad strip between consecutive mask entries that share a bit
    void* rec = **(void***)((char*)this->p1CC + 0x0C);
    this->SetIndexInfo((unsigned long)u_LockIndexBufferShared__27K3D_VertexBufferManager_WIIFUlUlP15K3D_IndexBufferPPv(
        *(void**)(lbl_8054E178 + 0x8E0), this->m1E8, (this->m1E8 < 0x100) ? 1 : 2, rec, &ip), 0);
    m = this->p200;
    unsigned char* e;
    unsigned char* rowsEnd;
    unsigned long k;
    unsigned long idx = 0;
    mk = (unsigned long*)m->n88;
    mkEnd = mk + m->n80;
    unsigned long nr = m->n78;
    rowsEnd = (unsigned char*)m->n7C + nr * 0x10;
    unsigned long prev = mkEnd[-1];
    for (; mk < mkEnd; mk++) {
        unsigned long cur = *mk;
        if (cur & prev) {
            e = (unsigned char*)this->p200->n7C;
            if (this->p200->n6C == 0) {
                unsigned long hc = cur >> 1;
                unsigned long hp = prev >> 1;
                for (; e < rowsEnd; e += 0x10) {
                    ((unsigned short*)ip)[idx + 0] = (unsigned short)(hc + *(unsigned long*)(e + 0));
                    ((unsigned short*)ip)[idx + 1] = (unsigned short)(hc + *(unsigned long*)(e + 4));
                    ((unsigned short*)ip)[idx + 2] = (unsigned short)(hp + *(unsigned long*)(e + 4));
                    ((unsigned short*)ip)[idx + 3] = (unsigned short)(hp + *(unsigned long*)(e + 4));
                    ((unsigned short*)ip)[idx + 4] = (unsigned short)(hp + *(unsigned long*)(e + 0));
                    ((unsigned short*)ip)[idx + 5] = (unsigned short)(hc + *(unsigned long*)(e + 0));
                    idx += 6;
                }
            } else {
                unsigned long n70 = this->p200->n70;
                unsigned long curBase = (nr * 2) * ((cur >> 1) / n70);
                unsigned long prevBase = (nr * 2) * ((prev >> 1) / n70);
                k = 0;
                for (; e < rowsEnd; e += 0x10) {
                    unsigned short a = (unsigned short)(k + prevBase);
                    unsigned short b = (unsigned short)(k + prevBase + 1);
                    unsigned short c = (unsigned short)(k + curBase + 1);
                    unsigned short d = (unsigned short)(k + curBase);
                    ((unsigned short*)ip)[idx + 0] = a;
                    ((unsigned short*)ip)[idx + 1] = b;
                    ((unsigned short*)ip)[idx + 2] = c;
                    ((unsigned short*)ip)[idx + 3] = c;
                    ((unsigned short*)ip)[idx + 4] = d;
                    ((unsigned short*)ip)[idx + 5] = a;
                    idx += 6;
                    k += 2;
                }
            }
        }
        prev = *mk;
    }
    fn_80261308(this, lbl_804C17F4);
    return 1;
}

// ---------------------------------------------------------------------------------------------
// 0x80263788 .. 0x80263934: buffer dispatch and geometry setup
// ---------------------------------------------------------------------------------------------

// 0x80263788: K3D_TRG::FillVertexBuffer()
int K3D_TRG::FillVertexBuffer() {
    if (this->m1E0 == 0) return 0;
    if (this->tbl1D0 == 0) return 0;
    *(unsigned short*)((char*)this->tbl1D0 + 2) = this->h1F4;
    switch (this->m1F8) {
    case 1: return Rectangles_FillVB();
    case 2: return Skidmarks_FillVB();
    case 3: return Profiler_FillVB();
    case 4: return fn_80262214(this);
    default: return 0;
    }
}

// K3D render root (lbl_8054E178): virtual slot 0xD4 (index 51) binds the vertex streams (format, index block, buffers, count).
#define TRGV4_(a, b, c, d) virtual void a(); virtual void b(); virtual void c(); virtual void d();
class TRG_Root {
public:
    TRGV4_(f0, f1, f2, f3) TRGV4_(f4, f5, f6, f7) TRGV4_(f8, f9, f10, f11) TRGV4_(f12, f13, f14, f15)
    TRGV4_(f16, f17, f18, f19) TRGV4_(f20, f21, f22, f23) TRGV4_(f24, f25, f26, f27) TRGV4_(f28, f29, f30, f31)
    TRGV4_(f32, f33, f34, f35) TRGV4_(f36, f37, f38, f39) TRGV4_(f40, f41, f42, f43) TRGV4_(f44, f45, f46, f47)
    virtual void f48(); virtual void f49(); virtual void f50();
    virtual void SetVertexStreams(void* fmt, void* ib, void** bufs, long n);   // +0xD4
};

// 0x802637F8: K3D_TRG::SetGeometry(vi, vf)
int K3D_TRG::SetGeometry(K3D_VisualInstance* vi, K3D_VertexFormat* vf) {
    K3D_S_FIELD(unsigned long, 0x434) = 0;
    K3D_S_FIELD(unsigned long, 0x444) = 0;
    K3D_S_FIELD(unsigned long, 0x438) = 0;
    K3D_S_FIELD(unsigned long, 0x448) = 0;
    K3D_S_FIELD(unsigned long, 0x43C) = 0;
    K3D_S_FIELD(unsigned long, 0x44C) = 0;
    K3D_S_FIELD(unsigned long, 0x45C) = 0;
    K3D_S_FIELD(unsigned long, 0x460) = 0;
    K3D_S_FIELD(unsigned long, 0x464) = 0;
    DrawCurrentMaskOr__3K3DFUl(lbl_8054E178, 0x800);
    SetVertexBufferInfo();
    if (this->m1E0 == 0) return 0;
    if (this->p200->n0C == 0 && this->m1F8 == 1) return 0;
    if (this->p200->n34 == 0 && this->m1F8 == 2) return 0;
    if (!FillVertexBuffer()) return 0;
    if (!this->vb20) return 0;
    void* tmp = this->vb20;
    ((TRG_Root*)lbl_8054E178)->SetVertexStreams(vf, this->p1CC, &tmp, 1);
    return 1;
}

// TOOdynpool<T>::po_Alloc (the pooled class's operator new): an item from the first page with a free one, otherwise
// a new page (header padded to the pool alignment + perPage items) on the K3D heap, its PoolHeader constructed in
// place (free list 0, 1, .., n-1, -1) and appended to the page vector (grow x1.5+4, at most x2, at least 4).
// The original nests inline functions (heap wrapper, PoolHeader constructor in po_Alloc, po_Alloc in operator new);
// CodeWarrior inlines nested functions with branches/loops only inside an always_inline region, which covers the
// helpers and their caller. Locals are declared up front in the order the allocator needs; the constructor's
// first argument is the named local `buf` (an argument held in a named local of po_Alloc gives the original
// argument registers, r4 = buf / r5 = n). Same text in every unit (math_8025C6F0.cpp form): shared-header material.
#pragma push
#pragma always_inline on
inline void* K3D_HeapAlloc(void* heap, unsigned long size, unsigned long align) {
    return fn_800401B0(heap, size, align, *(unsigned long*)((char*)fn_80007368(heap) + 0x24));
}
template <> inline TOOdynpool<BV_OOBox>::PoolHeader::PoolHeader(BV_OOBox* buf, unsigned long cnt) {
    unsigned long k;
    char* it;
    freeHead = 0;
    capacity = cnt;
    used = 0;
    if (buf != 0) {
        items = (char*)buf;
    } else {
        items = (char*)(this + 1);
    }
    it = items;
    for (k = 0; k < cnt - 1; k++) {
        *(unsigned long*)it = k + 1;
        it += 0x28;
    }
    *(long*)it = -1;
}
template <> inline BV_OOBox* TOOdynpool<BV_OOBox>::po_Alloc() {
    unsigned long al;
    unsigned long hdr;
    void* page;
    unsigned long size;
    unsigned long c;
    unsigned long i;
    unsigned long rem;
    BV_OOBox* buf;
    PoolHeader* ph;
    unsigned long last;
    for (i = 0; i < count; i++) {
        BV_OOBox* p = pages[i]->po_AllocItem();
        if (p != 0) {
            return p;
        }
    }
    al = align;
    rem = 0x10 % al;
    hdr = ((rem != 0) ? al - rem : 0) + 0x10;
    size = hdr + perPage * 0x28;
    page = K3D_HeapAlloc(lbl_804A807C, size, al);
    ph = new (page) PoolHeader(buf = (BV_OOBox*)((char*)page + hdr), perPage);
    long ok;
    if (pages == 0 || count == capacity) {
        unsigned long want = (capacity * 3) / 2 + 4;
        if (want > capacity * 2) {
            want = capacity * 2;
        }
        if (want < 4) {
            want = 4;
        }
        ok = fn_800179D0(this, want);
    } else {
        ok = 1;
    }
    if (ok != 0) {
        pages[count] = ph;
        c = count + 1;
        if (c > capacity) {
            fn_800179D0(this, c);
        }
        count = c;
    }
    last = count - 1;
    return pages[last]->po_AllocItem();
}
inline void* BV_OOBox::operator new(unsigned long) {
    return lbl_8054DB48->po_Alloc();
}

// 0x80263934: K3D_TRG::K3D_TRG(): base ctors, zeroed state, default box, and a BV_OOBox from its pool (same code
// as K3D_EFFects::K3D_EFFects in render_80241508.cpp).
K3D_TRG::K3D_TRG() {
    BV_OOBox* obj;
    this->vb20 = 0;
    this->vf48 = 0;
    __ct__18K3D_VisualInstanceFv((char*)this + 0x4C);
    this->p1CC = 0;
    this->tbl1D0 = 0;
    this->self104 = this;
    this->p10C = 0;
    this->b1D4 = 3;
    memset((char*)this + 0x1D8, 0, 0x28);
    memset((char*)this + 0x24, 0, 0x24);
    MTH_SetDefaultBox__FP10MTH_tt_Box((char*)this + 0x24);
    obj = new BV_OOBox;
    this->bv14 = obj;
    SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume((char*)this + 0x4C, obj);
    this->m204 = 1;
    this->p60 = 0xC42F5;
    this->p60 &= ~4UL;
    this->p60 &= ~0x80UL;
    this->b11A = 1;
    this->b119 = 3;
    this->b11E = 0;
}
#pragma pop

// 0x80263BB8: K3D_TRG::~K3D_TRG() (deleting variant: operator delete is the K3D heap free)
K3D_TRG::~K3D_TRG() {
    ReleaseContent();
    __dt__18K3D_VisualInstanceFv((char*)this + 0x4C, -1);
}

// 0x80263C34: K3D_TRG::DestroyBuffers()
int K3D_TRG::DestroyBuffers() {
    if (this->p1CC) {
        delete (TRG_IndexBlock*)this->p1CC;
        this->p1CC = 0;
    }
    if (this->vb20) {
        if (this->b1D4 == 1 || this->b1D4 == 2) fn_80275464(*(void**)(lbl_8054E178 + 0x8E0), this->vb20);
        this->vb20 = 0;
    }
    if (this->tbl1D0) {
        fn_800403C4(lbl_804A807C, this->tbl1D0);
        this->tbl1D0 = 0;
    }
    return 1;
}

// 0x80263CE4: K3D_TRG::ReleaseContent()
void K3D_TRG::ReleaseContent() {
    Clear();
    DestroyBuffers();
    ReleaseVertexFormat__23K3D_VertexFormatManagerFP16K3D_VertexFormat(*(void**)(lbl_8054E178 + 0x19E58), this->vf48);
    void* bv = this->bv14;
    this->vf48 = 0;
    if (bv) {
        Release__17BV_BoundingVolumeFv(bv);
        this->bv14 = 0;
    }
    if (this->p10C) {
        fn_8022A8A8(this->p10C);
        this->p10C = 0;
    }
    SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume((char*)this + 0x4C, 0);
}

// 0x80263D6C: K3D_TRG::Destroy()
void K3D_TRG::Destroy() {
    if (fn_80031E0C(this)) {
        ReleaseContent();
        delete this;
    }
}

// 0x80263DC8: K3D_TRG::GetRenderMask(vi, mat): OR of the material masks of the element table
// Material of a LOA reference by key (the key is clamped to the last entry); forced inline like the original's helper.
static inline __attribute__((always_inline)) K3D_material* TRG_RefGet(TRG_Ref* r, unsigned short key) {
    if (key >= r->h2) return ((K3D_material**)r->arr4)[r->h2 - 1];
    return ((K3D_material**)r->arr4)[key];
}
unsigned long K3D_TRG::GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat) {
    unsigned long mask = 0;
    TRG_Ref* ref = (TRG_Ref*)this->p10C;
    if (!ref || ref->h2 == 0 || this->tbl1D0 == 0) return 0x2002;
    if (this->tbl1D0 == 0) return 0x2002;   // redundant second test, as in the asm
    if (ref->n0C) fn_8022AC14(ref);
    for (unsigned long i = 0; i < this->n1DC; i++) {
        unsigned short key = *(unsigned short*)((char*)this->tbl1D0 + i * 4 + 2);
        K3D_material* m = TRG_RefGet((TRG_Ref*)this->p10C, key);
        if (m) mask |= *(unsigned long*)((char*)m + 0x18);
    }
    return mask;
}

// 0x80263EB4: K3D_TRG::UpdateVertexFormat()
int K3D_TRG::UpdateVertexFormat() {
    SetVertexFormat__23K3D_VertexFormatManagerFPP16K3D_VertexFormatUl(*(void**)(lbl_8054E178 + 0x19E58), &this->vf48, 0x1B);
    return 0x1B;
}

// 0x80263EEC: fill the index block from the element record (quads -> 6 indices, per type 1/2/4)
// The quad base is written as i * 4 (the compiler strength-reduces it to its own induction register).
extern "C" void fn_80263EEC(K3D_TRG* self) {
    char* rec;
    unsigned long i;
    char* out;
    rec = *(char**)(*(char**)((char*)self->p1CC + 0x0C));
    out = *(char**)(rec + 0x14);
    for (i = 0; i < self->p200->n0C; i++) {
        switch (*(unsigned long*)(rec + 0x0C)) {
        case 1: {
            unsigned char* o = (unsigned char*)out;
            o[0] = i * 4; o[1] = i * 4 + 1; o[2] = i * 4 + 2; o[3] = i * 4 + 2; o[4] = i * 4 + 3; o[5] = i * 4;
            out += 6;
            break;
        }
        case 2: {
            unsigned short* o = (unsigned short*)out;
            o[0] = i * 4; o[1] = i * 4 + 1; o[2] = i * 4 + 2; o[3] = i * 4 + 2; o[4] = i * 4 + 3; o[5] = i * 4;
            out += 0xC;
            break;
        }
        case 4: {
            unsigned long* o = (unsigned long*)out;
            o[0] = i * 4; o[1] = i * 4 + 1; o[2] = i * 4 + 2; o[3] = i * 4 + 2; o[4] = i * 4 + 3; o[5] = i * 4;
            out += 0x18;
            break;
        }
        }
    }
}

// 0x80263FE4: K3D_TRG::CreateBuffers()
struct TRG_IndexBlockBits { unsigned long top : 8; unsigned long rest : 24; };   // word at index block +0x14
inline void* TRG_HeapAlloc(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
}
int K3D_TRG::CreateBuffers() {
    if (this->n1E4 == 0) return 0;
    unsigned long vbSize = this->n1E4 * 0x24;
    if (this->vb20 == 0) {
        if (this->b1D4 == 2) {
            this->vb20 = (K3D_VertexBuffer_S*)fn_80276FD4(*(void**)(lbl_8054E178 + 0x8E0));
        } else if (this->b1D4 == 1) {
            this->vb20 = (K3D_VertexBuffer_S*)CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(*(void**)(lbl_8054E178 + 0x8E0), vbSize, 0);
        }
    }
    this->tbl1D0 = (void**)TRG_HeapAlloc(this->n1DC * 4);
    memset(this->tbl1D0, 0, 4);
    void* ib = TRG_HeapAlloc(0x2C);
    if (ib) ib = fn_80275D18(ib, this->n1DC, 1, 0);
    this->p1CC = ib;
    unsigned long typ = (this->m1F0 < 0x100) ? 1 : 2;
    ((TRG_IndexBlockBits*)((char*)ib + 0x14))->top = 0;
    if (this->m1F8 == 1) {
        ((TRG_IndexBlock*)this->p1CC)->SetRange(0, this->m1F0, typ, -1, 0);
        fn_80263EEC(this);
    } else {
        fn_802768A4(this->p1CC, 0, this->m1F0, typ, -1, 0);
    }
    return 1;
}

// 0x80264154: K3D_TRG::Duplicate(dst)
class TRG_BV {                          // BV_BoundingVolume view: kind word at +0, vptr at +4, Clone at slot +8
public:
    unsigned long kind;
    virtual TRG_BV* Clone();
};
void K3D_TRG::Duplicate(K3D_TRG* dst) {
    void* ref = this->p10C;
    dst->p10C = ref;
    LOA_AddRefToAddress__FPvl(ref, 1);
    memcpy((char*)dst + 0x24, (char*)this + 0x24, 0x24);
    if (dst->bv14) Release__17BV_BoundingVolumeFv(dst->bv14);   // (dst->bv14 is not cleared here)
    dst->bv14 = ((TRG_BV*)this->bv14)->Clone();
    dst->InitVisualInstance();
    dst->b119 = this->b119;
    dst->b11E = this->b11E;
    dst->CreateBuffers();
    dst->p5C = this->p5C;
}

// 0x802641F4: K3D_TRG::InitVisualInstance()
void K3D_TRG::InitVisualInstance() {
    ForceUseFirstRLI__18K3D_VisualInstanceFv(this->p4C);
    SetMatrix__19K3D_GraphicInstanceFRC15MTH_tt_TrMatrix(this->p4C, (const MTH_tt_TrMatrix*)MTH_gt_TrMatrixIdentity);
    SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume(this->p4C, this->bv14);
    if (this->vf194 == 0) {
        this->vf194 = GetVertexFormat__23K3D_VertexFormatManagerFUl(*(void**)(lbl_8054E178 + 0x19E58), 0x1B);
    }
}

// 0x80264264: K3D_TRG::ReInit()
void K3D_TRG::ReInit() {
    if (this->p10C) fn_8022ABB4(this->p10C);
    if (this->m204) {
        Clear();
        DestroyBuffers();
        SetVertexBufferInfo();
        CreateBuffers();
        if (this->tbl1D0) *(unsigned short*)((char*)this->tbl1D0 + 2) = this->h1F4;
        this->p5C = this->vf17(0, 0);
    }
}

// 0x80264300: K3D_TRG::Clear()
void K3D_TRG::Clear() {
    void* ib = this->p1CC;
    if (ib && *(unsigned short*)((char*)ib + 0x10) != 0) fn_802762D4(ib);
    if ((this->b1D4 == 1 || this->b1D4 == 2) && this->vb20) {
        unsigned long* w = &this->vb20->n1C;
        *w = (*w & 0xC0000000UL) | 0x3FFFFFFFUL;   // keeps the top two bits, resets the write mask
    }
}

// 0x8026437C: returns the K3D_TRG type id (10)
extern "C" long fn_8026437C() {
    return 10;
}

// 0x80264384: K3D_visual::K3D_visual()
K3D_visual::K3D_visual() {
    *(unsigned long*)((char*)this + 0x04) = 0;
    *(unsigned char*)((char*)this + 0x08) = 0;
    *(unsigned char*)((char*)this + 0x09) = 0;
    *(unsigned short*)((char*)this + 0x0A) = 2;
    this->bv14 = 0;
    *(unsigned long*)((char*)this + 0x0C) = 0;
    *(unsigned long*)((char*)this + 0x10) = 0;
}
