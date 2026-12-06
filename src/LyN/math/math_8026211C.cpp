// K3D_TRG (trail/rectangle geometry): XMen trail smoothing, the four vertex-buffer fills (rectangles, trail, profiler,
// strip indices), lifecycle and buffer management at 0x8026211C-0x802643B8. Packet D0297.
// Fills 0x80262214, 0x80262D18, 0x80263154 are NONMATCHING (logic transcribed from the asm, register allocation differs).
// K3D_TRG layout (from the asm): vptr 0x00 (K3D_visual base, size 0x18, BV at 0x14), 0x20 TRG_p_VBdata*,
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
struct K3D_VertexBuffer_S;
struct K3D_material;
struct BV_BoundingVolume;
struct K3D_Heap;
class BV_OOBox;
struct MTH_tt_TrMatrix;

// Rectangle link: two vectors at 0x0C and 0x18, flags word at 0x2C.
struct TRG_tt_Rectangle_Link_ {
    char p0[0x0C];
    MTH_tt_Vector3 v0C;                        // +0x0C
    MTH_tt_Vector3 v18;                        // +0x18
    char p24[0x2C - 0x24];
    unsigned long f2C;                         // +0x2C bit 2 (0x2) selects the orientation path
};

struct TRG_p_VBdata {
    unsigned long d00, d04, d08, d0C, d10;     // +0x00 .. +0x10
    unsigned long n14;                         // +0x14 size
    unsigned long n18;                         // +0x18
    unsigned long n1C;                         // +0x1C flags
    void* p20;                                 // +0x20 lock owner
    char* d28;                                 // +0x28 data
    unsigned long n2C;                         // +0x2C
    unsigned long n30;                         // +0x30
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
    };
};
typedef TOOdynpool<BV_OOBox>::PoolHeader BVOO_Page;
struct BVOO_PoolRoot {
    BVOO_Page** pages;            // 0x00
    unsigned long count;          // 0x04
    unsigned long capacity;       // 0x08
    unsigned long perPage;        // 0x0C
    unsigned long align;          // 0x10
};
extern BVOO_PoolRoot* lbl_8054DB48;

// Mode data at K3D_TRG+0x200 (only the fields read here).
struct TRG_ModeData {
    char p0[0x0C];
    unsigned long n0C;            // +0x0C element count of the index fill
    char p10[0x34 - 0x10];
    unsigned long n34;            // +0x34
    char p38[0x48 - 0x38];
    unsigned short h48;           // +0x48
    char p4A[0x6C - 0x4A];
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
extern "C" void fn_8024420C(void* p);
extern "C" void fn_8022AC14(void* p);
extern "C" void fn_8022A8A8(void* p);
extern "C" void fn_8022ABB4(void* p);
extern "C" int fn_80031E0C();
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
extern "C" void __ct__8BV_OOBoxFv(void* self);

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
    TRG_p_VBdata* vb20;                        // +0x20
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

extern "C" int fn_80262214(K3D_TRG* self);
extern "C" void fn_80263EEC(K3D_TRG* self);

// ---------------------------------------------------------------------------------------------
// 0x8026211C: XMen_Smooth_BufferVB (trail memory smoothing, pairs of 0x18-byte records)
// ---------------------------------------------------------------------------------------------
// NONMATCHING: 93.9% register allocation in the smoothing loops
void XMen_Smooth_BufferVB(TRG_tt_XMen_Trail_Memory_* p, unsigned long n, unsigned long k) {
    unsigned long step = (1UL << (k + 2)) * 0x18;
    unsigned long half = n >> 1;
    unsigned long stride = n * 0x18;
    unsigned long hs = half * 0x18;
    char* base = (char*)p;
    char* end = base + step - stride;
    char* mid = end + hs;
    fn_800EC5CC(mid, base, end, lbl_8054F0DC);
    fn_800EC5CC(mid + 0xC, base + 0xC, end + 0xC, lbl_8054F0DC);
    char* q = base;
    while (q < end) {
        fn_800EC5CC(q + hs, q, q + stride, lbl_8054F0DC);
        fn_800EC5CC(q + hs + 0xC, q + 0xC, q + stride + 0xC, lbl_8054F0DC);
        q += stride;
    }
    XMen_Smooth3Coords((TRG_tt_XMen_Trail_Memory_*)base, (TRG_tt_XMen_Trail_Memory_*)mid, (TRG_tt_XMen_Trail_Memory_*)(base + hs));
    char* r = base + stride;
    while (r <= end) {
        XMen_Smooth3Coords((TRG_tt_XMen_Trail_Memory_*)r, (TRG_tt_XMen_Trail_Memory_*)(r - hs), (TRG_tt_XMen_Trail_Memory_*)(r + hs));
        r += stride;
    }
}

// 0x80262214: K3D_TRG trail fill (index strips per item, arc-length texture coordinates, four vertex streams).
// Mode data (K3D_TRG+0x200) offsets: +0x04 flags (bit0 = split pattern, bit 0x20 = second run), +0x08 item count,
// +0x0C run length, +0x30 shift, +0x34 attribute word, +0x3C item array (0x40 each, +0x20 active), +0x40 records,
// +0x44 / +0x644 scratch areas. NONMATCHING: logic follows the asm; register allocation of the item loop differs.
extern "C" void memset_generic(void* d, int c, unsigned long n);
extern "C" void fn_80017540(float* out, float x, float y, float z);
extern "C" float PSVECMag(float* v);
extern "C" void* u_LockIndexBufferShared__27K3D_VertexBufferManager_WIIFUlUlP15K3D_IndexBufferPPv(void* mgr, unsigned long size, unsigned long type, void* rec, void** outIdx);
extern "C" unsigned long* fn_80262B38(unsigned long* out, unsigned long x, unsigned long y, unsigned long base);
extern "C" unsigned short* fn_80262B70(unsigned short* out, unsigned short x, unsigned short y, unsigned long base);
extern "C" unsigned char* fn_80262BC8(unsigned char* out, unsigned char x, unsigned char y, unsigned long base);
extern unsigned char lbl_8054E0E0;
extern char lbl_804C178C[];

#define MU(off) (*(unsigned long*)(m + (off)))
#define MP(off) (*(unsigned char**)(m + (off)))
#define COPY6(d, s) do { unsigned long* _d = (unsigned long*)(d); const unsigned long* _s = (const unsigned long*)(s); \
    _d[0] = _s[0]; _d[1] = _s[1]; _d[2] = _s[2]; _d[3] = _s[3]; _d[4] = _s[4]; _d[5] = _s[5]; } while (0)

// One index strip of the element type (1: 8-bit, 2: 16-bit, 4: 32-bit indices).
#define STRIP(type, out, x, y, base) \
    if ((type) == 1) (out) = (void*)fn_80262BC8((unsigned char*)(out), (unsigned char)(x), (unsigned char)(y), (base)); \
    else if ((type) == 2) (out) = (void*)fn_80262B70((unsigned short*)(out), (unsigned short)(x), (unsigned short)(y), (base)); \
    else if ((type) == 4) (out) = (void*)fn_80262B38((unsigned long*)(out), (x), (y), (base));

// Emits one vertex of the four streams (position 12 bytes, attribute word, normal 12 bytes, uv stride 8).
#define EMIT_VERTEX(lk, pz, nrm) do { \
    COPY3((lk).d00, (pz)); (pz) += 0xC; \
    *(unsigned long*)((lk).d08) = MU(0x34); \
    COPY3((lk).d0C, (nrm)); \
    (lk).d00 += 0xC; (lk).d04 += 8; (lk).d08 += 4; (lk).d0C += 0xC; } while (0)
#define COPY3(d, s) do { float* _d = (float*)(d); const float* _s = (const float*)(s); \
    _d[0] = _s[0]; _d[1] = _s[1]; _d[2] = _s[2]; } while (0)
#define COPY2(d, s) do { float* _d = (float*)(d); const float* _s = (const float*)(s); _d[0] = _s[0]; _d[1] = _s[1]; } while (0)

// NONMATCHING: 56.7% logic from the asm, frame and register allocation differ (2044 of 2340 bytes)
extern "C" int fn_80262214(K3D_TRG* self) {
    float diff[3];
    float nrm[3];
    float f0;
    float f28, f29;
    const float f30 = 0.0f;
    const float f31 = 1.0f;
    if (!lbl_8054E0E0) {
        fn_8024420C(lbl_804C178C);
        lbl_8054E0E0 = 1;
    }
    unsigned char* m = (unsigned char*)self->p200;
    unsigned long n8 = MU(0x08);
    if (n8 == 0) return 0;
    unsigned long act = n8;
    for (unsigned long k = 0; k < n8; k++) {
        if (*(unsigned long*)(MP(0x3C) + k * 0x40 + 0x20) == 0) act--;
    }
    if (act == 0) return 0;

    unsigned long sh = MU(0x30);
    unsigned long p = 1UL << sh;
    unsigned long r24, r23;
    if (MU(0x04) & 1) {
        r24 = (p - 1) * 8;
        r23 = p * 8;
    } else {
        r24 = (p - 1) * 2;
        r23 = p * 2;
    }
    self->n1DC = 1;
    self->n1EC = r24 * act;
    self->m1E0 = r23 * act;
    self->m1E8 = (r24 * act) * 3;

    TRG_p_VBdata lk;
    if (!self->LockVertexBuffer((K3D_VertexBuffer_S*)lbl_804C178C, &lk)) return 0;

    void** slot = *(void***)((char*)self->p1CC + 0x0C);
    void* rec = *slot;
    unsigned long size = self->m1E8 * act;
    unsigned long type = (self->m1E8 >= 0x100) ? 2 : 1;
    void* tmp8 = 0;
    unsigned char* ibase = (unsigned char*)((void* (*)(void*, unsigned long, unsigned long, void*, void**, void**, unsigned long, unsigned long, unsigned long, unsigned long))u_LockIndexBufferShared__27K3D_VertexBufferManager_WIIFUlUlP15K3D_IndexBufferPPv)(
        *(void**)(lbl_8054E178 + 0x8E0), size, type, rec, (void**)&tmp8, slot, lk.d00, lk.d04, lk.d08, lk.d0C);
    unsigned char* uv = (unsigned char*)lk.d04;
    f28 = 0.0f;
    f29 = 0.0f;
    unsigned long r21 = 0;
    unsigned long r20 = 0;
    unsigned char* r25 = 0;
    unsigned char* pv;
    unsigned long rr = MU(0x08);
    while (rr != 0) {
        rr--;
        self->SetIndexInfo((unsigned long)ibase + r20 * 3, 0);
        memset_generic(m + 0x644, 0, 0x600);
        memset_generic(m + 0x44, 0, 0x600);
        unsigned long s2 = MU(0x30);
        unsigned long rv;
        if (MU(0x04) & 1) {
            unsigned long cntp = 1UL << s2;
            unsigned char* src = MP(0x40) + (rr << s2) * 0x18;
            unsigned char* dst = m + 0x44;
            for (unsigned long j = 0; j < cntp; j++) {
                COPY6(dst + j * 0x60, src + j * 0x18);
            }
            unsigned long cnt = MU(0x0C);
            unsigned char* r31p = m + cnt * 0x60;
            unsigned char* r27p = MP(0x40) + cnt * 0x18 + (rr << s2) * 0x18;
            unsigned char* pA = r31p - 0x1C;
            unsigned char* pB = r27p - 0x18;
            if (cnt == 0) {
                pA += (1UL << (s2 + 2)) * 0x18;
                pB += (1UL << s2) * 0x18;
            }
            for (long j = 2; j >= 1; j--) {
                XMen_Smooth_BufferVB((TRG_tt_XMen_Trail_Memory_*)(m + 0x44), 1UL << j, s2);
                COPY6(r31p + 0x44, r27p);
                COPY6(pA, pB);
            }
            rv = 2;
        } else {
            rv = 0;
            r25 = MP(0x40) + (rr << s2) * 0xC;
        }

        // common part: index strips over the run, then the second run
        unsigned long r17 = 1UL << rv;
        unsigned long pr26 = 0;
        unsigned long prev = (1UL << (s2 + rv)) - 1;
        while (pr26 + r17 - 1 < (MU(0x0C) << rv)) {
            STRIP(*(unsigned long*)((char*)rec + 0x0C), tmp8, pr26, prev, r21);
            prev = pr26;
            pr26++;
        }
        if (rv != 0 && MU(0x0C) == 0) {
            pr26 = 1;
            prev = 0;
        } else {
            pr26 = pr26 + r17;
            prev = pr26 - 1;
        }
        while (pr26 < (1UL << (MU(0x30) + rv))) {
            STRIP(*(unsigned long*)((char*)rec + 0x0C), tmp8, pr26, prev, r21);
            prev = pr26;
            pr26++;
        }

        // arc-length pre-pass: f28 = 1 / (sum of |cur - prev| over both runs)
        unsigned long cnt = MU(0x0C);
        unsigned long shv = MU(0x30);
        f28 = 0.0f;
        pv = 0;
        unsigned char* pa = m + 0x44 + (((cnt << 1) << rv) * 0xC);
        unsigned long q = ((1UL << shv) - cnt) << rv;
        while (q != 0) {
            q--;
            if (pv) {
                fn_80010CE0(diff, pv, pa);
                f28 += PSVECMag(diff);
            }
            pv = pa;
            pa += 0x18;
        }
        pa = m + 0x44;
        q = cnt << rv;
        while (q != 0) {
            q--;
            if (pv) {
                fn_80010CE0(diff, pv, pa);
                f28 += PSVECMag(diff);
            }
            pv = pa;
            pa += 0x18;
        }
        if (f30 != f28) f28 = f31 / f28;

        // texture coordinates along the run (the two vertex runs of the pre-pass)
        f29 = 0.0f;
        pv = 0;
        unsigned long r8v = (cnt << 1) << rv;
        pa = m + 0x44 + r8v * 0xC;
        unsigned long r27v = r8v * 8;
        q = ((1UL << shv) - cnt) << rv;
        f0 = f29;
        while (q != 0) {
            q--;
            if (pv) {
                fn_80010CE0(diff, pv, pa);
                f0 = f28 * PSVECMag(diff);
            }
            float* w = (float*)(uv + r27v);
            w[0] = f30;
            f29 += f0;
            w[1] = f29;
            w[2] = f31;
            w[3] = f29;
            r27v += 0x10;
            pv = pa;
            pa += 0x18;
        }
        pa = m + 0x44;
        unsigned long r26v = 0;
        q = cnt << rv;
        while (q != 0) {
            q--;
            if (pv) {
                fn_80010CE0(diff, pv, pa);
                f0 = f28 * PSVECMag(diff);
            }
            float* w = (float*)(uv + r26v);
            w[0] = f30;
            f29 += f0;
            w[1] = f29;
            w[2] = f31;
            w[3] = f29;
            r26v += 0x10;
            pv = pa;
            pa += 0x18;
        }

        if (MU(0x04) & 1) {
            unsigned long n16 = r23;
            unsigned char* pz = m + 0x44;
            while (n16 != 0) {
                n16--;
                fn_80017540(nrm, 0.0f, 0.0f, 1.0f);
                EMIT_VERTEX(lk, pz, nrm);
            }
        }
        r21 += r23;
        r20 += r24;
    }

    if (!(MU(0x04) & 1)) {
        unsigned long q22 = r23 * act;
        while (q22 != 0) {
            q22--;
            fn_80017540(nrm, 0.0f, 0.0f, 1.0f);
            EMIT_VERTEX(lk, r25, nrm);
        }
    }
    fn_80261308(self, lbl_804C178C);
    return 1;
}


// 0x80262B38: writes six 32-bit indices of a strip (a, a+1, b+1, a, b+1, b), returns the pointer past them.
// NONMATCHING: 95.7% register allocation
extern "C" unsigned long* fn_80262B38(unsigned long* out, unsigned long x, unsigned long y, unsigned long base) {
    unsigned long a = (x << 1) + base;
    unsigned long b = (y << 1) + base;
    out[0] = a;
    out[1] = a + 1;
    out[2] = b + 1;
    out[3] = a;
    out[4] = b + 1;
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
// NONMATCHING: 85.9% frame and register allocation differ (logic verified)
int K3D_TRG::Rectangles_FillVB() {
    if (!lbl_8054E0E1) {
        fn_8024420C(lbl_804C17C0);
        lbl_8054E0E1 = 1;
    }
    unsigned char* m = (unsigned char*)this->p200;
    if (*(unsigned long*)(m + 0x14) == 0) return 0;
    K3D_geometric_tt_UV_ uvs[4];
    uvs[0].u = 0.0f; uvs[0].v = 1.0f;
    uvs[1].u = 0.0f; uvs[1].v = 0.0f;
    uvs[2].u = 1.0f; uvs[2].v = 0.0f;
    uvs[3].u = 1.0f; uvs[3].v = 1.0f;
    this->SetIndexInfo(0, 0);
    TRG_p_VBdata lk;
    if (!this->LockVertexBuffer((K3D_VertexBuffer_S*)lbl_804C17C0, &lk)) return 0;

    float P[3], A[3], B[3], R1[3], c0[3], c1[3], c2[3], c3[3], nrm[3];
    float mat[16];
    unsigned long ri = 0;
    unsigned long off = 0;
    while (ri < *(unsigned long*)(((unsigned char*)this->p200) + 0x10)) {
        unsigned char* rec = *(unsigned char**)(((unsigned char*)this->p200) + 0x5C) + off;
        if (*(unsigned long*)(rec + 0x2C) & 1) {
            COPY3(P, rec);
            this->ComputeRectanglesOrientation((TRG_tt_Rectangle_Link_*)rec, (MTH_tt_Matrix44*)mat);
            fn_8003A7FC((MTH_tt_Vector3*)A, (MTH_tt_Vector3*)mat);
            COPY3(B, (char*)mat + 0x20);
            COPY3(R1, (char*)mat + 0x10);
            unsigned char* p44 = *(unsigned char**)(rec + 0x44);
            if (p44) {
                fn_800BAEF0((MTH_tt_Vector3*)P, p44);
                MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)P, (MTH_tt_Vector3*)P, (MTH_tt_Vector3*)(p44 + 0x80));
                fn_800BAEF0((MTH_tt_Vector3*)A, *(unsigned char**)(rec + 0x44));
                fn_800BAEF0((MTH_tt_Vector3*)B, *(unsigned char**)(rec + 0x44));
                fn_800BAEF0((MTH_tt_Vector3*)R1, *(unsigned char**)(rec + 0x44));
            }
            fn_80015FD4((MTH_tt_Vector3*)A, (MTH_tt_Vector3*)A, *(float*)(rec + 0x24));
            fn_80015FD4((MTH_tt_Vector3*)B, (MTH_tt_Vector3*)B, *(float*)(rec + 0x28));
            fn_80010CE0((MTH_tt_Vector3*)c0, (MTH_tt_Vector3*)P, (MTH_tt_Vector3*)A);
            fn_80010CE0((MTH_tt_Vector3*)c0, (MTH_tt_Vector3*)c0, (MTH_tt_Vector3*)B);
            fn_80010CE0((MTH_tt_Vector3*)c1, (MTH_tt_Vector3*)P, (MTH_tt_Vector3*)A);
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)c1, (MTH_tt_Vector3*)c1, (MTH_tt_Vector3*)B);
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)c2, (MTH_tt_Vector3*)P, (MTH_tt_Vector3*)A);
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)c2, (MTH_tt_Vector3*)c2, (MTH_tt_Vector3*)B);
            MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3((MTH_tt_Vector3*)c3, (MTH_tt_Vector3*)P, (MTH_tt_Vector3*)A);
            fn_80010CE0((MTH_tt_Vector3*)c3, (MTH_tt_Vector3*)c3, (MTH_tt_Vector3*)B);

            unsigned long attr;
            if (*(unsigned long*)(rec + 0x2C) & 4) {
                float a = *(float*)(rec + 0x30);
                if (a < 0.0f) a = -a;
                float b = *(float*)(rec + 0x34);
                unsigned long hi = *(unsigned long*)(rec + 0x38);
                unsigned long lowb = hi & 0xFF;
                float d = b - a;
                float t = (-d >= 0.0f) ? 0.0f : d;
                float val = (float)lowb * (t / b);
                attr = (hi & 0xFFFFFF00UL) | fn_802A61DC(val);
            } else {
                attr = *(unsigned long*)(rec + 0x38);
            }

            MTH_M_VecCopy((MTH_tt_Vector3*)lk.d00, (MTH_tt_Vector3*)c0);
            __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_((K3D_geometric_tt_UV_*)lk.d04, &uvs[0]);
            *(unsigned long*)lk.d08 = attr;
            MTH_M_VecCopy((MTH_tt_Vector3*)lk.d0C, (MTH_tt_Vector3*)R1);
            MTH_M_VecCopy((MTH_tt_Vector3*)(lk.d00 + 0x0C), (MTH_tt_Vector3*)c1);
            __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_((K3D_geometric_tt_UV_*)(lk.d04 + 0x08), &uvs[1]);
            *(unsigned long*)(lk.d08 + 0x04) = attr;
            MTH_M_VecCopy((MTH_tt_Vector3*)(lk.d0C + 0x0C), (MTH_tt_Vector3*)R1);
            MTH_M_VecCopy((MTH_tt_Vector3*)(lk.d00 + 0x18), (MTH_tt_Vector3*)c2);
            __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_((K3D_geometric_tt_UV_*)(lk.d04 + 0x10), &uvs[2]);
            *(unsigned long*)(lk.d08 + 0x08) = attr;
            MTH_M_VecCopy((MTH_tt_Vector3*)(lk.d0C + 0x18), (MTH_tt_Vector3*)R1);
            MTH_M_VecCopy((MTH_tt_Vector3*)(lk.d00 + 0x24), (MTH_tt_Vector3*)c3);
            __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_((K3D_geometric_tt_UV_*)(lk.d04 + 0x18), &uvs[3]);
            *(unsigned long*)(lk.d08 + 0x0C) = attr;
            MTH_M_VecCopy((MTH_tt_Vector3*)(lk.d0C + 0x24), (MTH_tt_Vector3*)R1);
            lk.d00 += 0x30;
            lk.d04 += 0x20;
            lk.d08 += 0x10;
            lk.d0C += 0x30;
        }
        ri++;
        off += 0x48;
    }
    *(unsigned long*)(((unsigned char*)this->p200) + 0x20) = 0;
    fn_80261308(this, lbl_804C17C0);
    return 1;
}

// 0x80263154: K3D_TRG::Profiler_FillVB(). Profile vertices (0x3C records at +0x8C, count +0x70) are emitted per
// mask entry of +0x88; the texture v comes from the 16-byte rows at +0x7C; the u coordinate steps down by 1/(+0x48).
// The index pass writes quad indices per mask change (mask and previous mask ANDed). NONMATCHING: logic follows
// the asm, register allocation differs.
extern "C" void fn_80261308(void* self, void* lock);
// NONMATCHING: 70.8% struct-copy vertex loops match; frame, register and prologue layout differ
int K3D_TRG::Profiler_FillVB() {
    if (!lbl_8054E0E2) {
        fn_8024420C(lbl_804C17F4);
        lbl_8054E0E2 = 1;
    }
    unsigned char* m = (unsigned char*)this->p200;
    if (*(unsigned long*)(m + 0x6C) == 0) {
        this->m1E0 = *(unsigned long*)(m + 0x94);
    } else {
        this->m1E0 = (*(unsigned long*)(m + 0x80) - 1) * (*(unsigned long*)(m + 0x78) * 2);
    }
    this->n1DC = 1;
    unsigned long n90 = *(unsigned long*)(m + 0x90);
    this->n1EC = n90;
    this->m1E8 = n90 * 3;
    if (this->m1E0 == 0) return 0;
    TRG_p_VBdata lk;
    if (!this->LockVertexBuffer((K3D_VertexBuffer_S*)lbl_804C17F4, &lk)) return 0;

    m = (unsigned char*)this->p200;
    float f30 = 1.0f;
    float f31 = 1.0f / (float)*(unsigned short*)(m + 0x48);
    float f29 = -0.0001f;
    unsigned long n70 = *(unsigned long*)(m + 0x70);
    unsigned long n78 = *(unsigned long*)(m + 0x78);
    unsigned long n6C = *(unsigned long*)(m + 0x6C);
    unsigned long n80 = *(unsigned long*)(m + 0x80);
    unsigned char* vb = *(unsigned char**)(m + 0x8C);
    unsigned char* arr7c = *(unsigned char**)(m + 0x7C);
    unsigned long* arr88 = *(unsigned long**)(m + 0x88);
    unsigned long* end88 = arr88 + n80;
    K3D_geometric_tt_UV_ tmp10;
    MTH_tt_Vector3 tmp28;
    MTH_tt_Vector3 tmp34;

    for (unsigned long* r27 = arr88; r27 < end88; r27++) {
        if (*r27 == 0) {
            vb += n70 * 0x3C;
        } else if (n6C == 0) {
            unsigned char* r28 = vb + n70 * 0x3C;
            long k = 0;
            while (vb < r28) {
                float v = (k == (long)n78) ? *(float*)(arr7c + (k - 1) * 16 + 12) : *(float*)(arr7c + k * 16 + 8);
                tmp10.u = f30;
                tmp10.v = v;
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&tmp28, (MTH_tt_Vector3*)(vb + 0x18));
                MTH_M_VecCopy((MTH_tt_Vector3*)lk.d00, (MTH_tt_Vector3*)vb);
                __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_((K3D_geometric_tt_UV_*)lk.d04, &tmp10);
                *(unsigned long*)lk.d08 = *(unsigned long*)(vb + 0x34);
                MTH_M_VecCopy((MTH_tt_Vector3*)lk.d0C, &tmp28);
                lk.d00 += 0x0C;
                lk.d04 += 8;
                lk.d08 += 4;
                lk.d0C += 0x0C;
                vb += 0x3C;
                k++;
            }
        } else {
            for (unsigned long k = 0; k < n78; k++) {
                unsigned char* e = arr7c + k * 16;
                unsigned long i0 = *(unsigned long*)e;
                unsigned long i1 = *(unsigned long*)(e + 4);
                unsigned char* p0 = vb + i0 * 0x3C;
                unsigned char* p1 = vb + i1 * 0x3C;
                tmp10.u = f30;
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&tmp28, (MTH_tt_Vector3*)(p0 + 0x18));
                __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&tmp34, (MTH_tt_Vector3*)(p1 + 0x18));
                MTH_M_VecCopy((MTH_tt_Vector3*)lk.d00, (MTH_tt_Vector3*)p0);
                tmp10.v = *(float*)(e + 8);
                __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_((K3D_geometric_tt_UV_*)lk.d04, &tmp10);
                *(unsigned long*)lk.d08 = *(unsigned long*)(p0 + 0x34);
                MTH_M_VecCopy((MTH_tt_Vector3*)lk.d0C, &tmp28);
                MTH_M_VecCopy((MTH_tt_Vector3*)(lk.d00 + 0x0C), (MTH_tt_Vector3*)p1);
                tmp10.v = *(float*)(e + 0x0C);
                __as__20K3D_geometric_tt_UV_FRC20K3D_geometric_tt_UV_((K3D_geometric_tt_UV_*)(lk.d04 + 8), &tmp10);
                *(unsigned long*)(lk.d08 + 4) = *(unsigned long*)(p1 + 0x34);
                MTH_M_VecCopy((MTH_tt_Vector3*)(lk.d0C + 0x0C), &tmp34);
                lk.d00 += 0x18;
                lk.d04 += 0x10;
                lk.d08 += 8;
                lk.d0C += 0x18;
            }
            vb += n70 * 0x3C;
        }
        f30 -= f31;
        if (f30 < f29) f30 = 1.0f;
    }

    // index buffer
    void** slot = *(void***)((char*)this->p1CC + 0x0C);
    void* rec = *slot;
    unsigned long type = (this->m1E8 >= 0x100) ? 2 : 1;
    void* tmp8 = 0;
    unsigned char* ibase = (unsigned char*)u_LockIndexBufferShared__27K3D_VertexBufferManager_WIIFUlUlP15K3D_IndexBufferPPv(
        *(void**)(lbl_8054E178 + 0x8E0), this->m1E8, type, rec, (void**)&tmp8);
    this->SetIndexInfo((unsigned long)ibase, 0);

    m = (unsigned char*)this->p200;
    n80 = *(unsigned long*)(m + 0x80);
    arr88 = *(unsigned long**)(m + 0x88);
    end88 = arr88 + n80;
    n78 = *(unsigned long*)(m + 0x78);
    n70 = *(unsigned long*)(m + 0x70);
    n6C = *(unsigned long*)(m + 0x6C);
    arr7c = *(unsigned char**)(m + 0x7C);
    unsigned char* aEnd = arr7c + n78 * 16;
    unsigned long prevMask = *(end88 - 1);
    unsigned long idx = 0;
    for (unsigned long* r3 = arr88; r3 < end88; r3++) {
        unsigned long cur = *r3;
        if (cur & prevMask) {
            if (n6C == 0) {
                unsigned long h0 = cur >> 1;
                unsigned long h7 = prevMask >> 1;
                for (unsigned char* e = arr7c; e < aEnd; e += 16) {
                    unsigned long a = *(unsigned long*)e;
                    unsigned long b = *(unsigned long*)(e + 4);
                    *(unsigned short*)((unsigned char*)tmp8 + idx * 2 + 0x0) = (unsigned short)(h0 + a);
                    *(unsigned short*)((unsigned char*)tmp8 + idx * 2 + 0x2) = (unsigned short)(h0 + b);
                    *(unsigned short*)((unsigned char*)tmp8 + idx * 2 + 0x4) = (unsigned short)(h7 + b);
                    *(unsigned short*)((unsigned char*)tmp8 + idx * 2 + 0x6) = (unsigned short)(h7 + b);
                    *(unsigned short*)((unsigned char*)tmp8 + idx * 2 + 0x8) = (unsigned short)(h7 + a);
                    *(unsigned short*)((unsigned char*)tmp8 + idx * 2 + 0xA) = (unsigned short)(h0 + a);
                    idx += 6;
                }
            } else {
                unsigned long nC = (cur >> 1) / n70;
                unsigned long nP = (prevMask >> 1) / n70;
                unsigned long curBase = (n78 * 2) * nC;
                unsigned long prevBase = (n78 * 2) * nP;
                unsigned long k = 0;
                for (unsigned char* e = arr7c; e < aEnd; e += 16) {
                    unsigned short A = (unsigned short)(k + prevBase);
                    unsigned short B = (unsigned short)(k + prevBase + 1);
                    unsigned short D = (unsigned short)(k + curBase);
                    unsigned short C = (unsigned short)(k + curBase + 1);
                    *(unsigned short*)((unsigned char*)tmp8 + idx * 2 + 0x0) = A;
                    *(unsigned short*)((unsigned char*)tmp8 + idx * 2 + 0x2) = B;
                    *(unsigned short*)((unsigned char*)tmp8 + idx * 2 + 0x4) = C;
                    *(unsigned short*)((unsigned char*)tmp8 + idx * 2 + 0x6) = C;
                    *(unsigned short*)((unsigned char*)tmp8 + idx * 2 + 0x8) = D;
                    *(unsigned short*)((unsigned char*)tmp8 + idx * 2 + 0xA) = A;
                    k += 2;
                    idx += 6;
                }
            }
        }
        prevMask = cur;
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

// 0x802637F8: K3D_TRG::SetGeometry(vi, vf)
// NONMATCHING: 99.9% register allocation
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
    ((void (*)(void*, void*, void*, void*, long))VSlot(lbl_8054E178, 0xd4))(lbl_8054E178, vf, this->p1CC, &tmp, 1);
    return 1;
}

// 0x80263934: K3D_TRG::K3D_TRG() (BV_OOBox pool allocation, then the default flags)
// NONMATCHING: 82.6% pool page growth block ordering and register allocation (logic verified)
K3D_TRG::K3D_TRG() {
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

    BVOO_PoolRoot* pool = lbl_8054DB48;
    BV_OOBox* obj;
    for (unsigned long i = 0; i < pool->count; i++) {
        obj = pool->pages[i]->po_AllocItem();
        if (obj) goto found;
    }
    {
        // no page has a free item: make a new page of perPage items (0x28 each) after a 0x10-byte header
        unsigned long align = pool->align;
        unsigned long rem = 0x10 % align;
        unsigned long pad = rem ? align - rem : 0;
        unsigned long hdr = 0x10 + pad;
        unsigned long total = hdr + pool->perPage * 0x28;
        void* heap = lbl_804A807C;
        unsigned long flag = *(unsigned long*)((char*)fn_80007368(heap) + 0x24);
        char* page = (char*)fn_800401B0(heap, total, align, flag);
        if (page) {
            *(unsigned long*)(page + 0x00) = 0;
            *(unsigned long*)(page + 0x04) = pool->perPage;
            *(unsigned long*)(page + 0x08) = 0;
            char* items = page + hdr;
            *(char**)(page + 0x0C) = items ? items : page + 0x10;
            char* it = *(char**)(page + 0x0C);
            unsigned long n = pool->perPage - 1;
            for (unsigned long k = 0; k < n; k++, it += 0x28) *(unsigned long*)it = k + 1;
            *(long*)it = -1;
        }
        int ok = 1;
        if (pool->pages == 0 || pool->count == pool->capacity) {
            unsigned long cap = pool->capacity;
            unsigned long want = ((cap * 3) >> 1) + 4;
            if (want > cap * 2) want = cap * 2;
            if (want < 4) want = 4;
            ok = (int)fn_800179D0(pool, want);
        }
        if (ok) {
            pool->pages[pool->count] = (BVOO_Page*)page;
            unsigned long nc = pool->count + 1;
            if (nc > pool->capacity) fn_800179D0(pool, nc);
            pool->count = nc;
        }
        obj = pool->pages[pool->count - 1]->po_AllocItem();
    }
found:
    if (obj) __ct__8BV_OOBoxFv(obj);
    this->bv14 = obj;
    SetBV__19K3D_GraphicInstanceFP17BV_BoundingVolume((char*)this + 0x4C, obj);
    this->m204 = 1;
    this->b11A = 1;
    this->b119 = 3;
    this->b11E = 0;
    unsigned long flags = 0xC42F5;
    flags &= ~0x4UL;
    flags &= ~0x80UL;
    this->p60 = flags;
}

// 0x80263BB8: K3D_TRG::~K3D_TRG() (deleting variant: operator delete is the K3D heap free)
K3D_TRG::~K3D_TRG() {
    ReleaseContent();
    __dt__18K3D_VisualInstanceFv((char*)this + 0x4C, -1);
}

// 0x80263C34: K3D_TRG::DestroyBuffers()
// NONMATCHING: 91.1% null-check order and register allocation
int K3D_TRG::DestroyBuffers() {
    if (this->p1CC) {
        VSlot_dtor(this->p1CC);
    }
    this->p1CC = 0;
    if (this->vb20) {
        if ((unsigned char)(this->b1D4 - 1) <= 1) fn_80275464(*(void**)(lbl_8054E178 + 0x8E0), this->vb20);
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
// NONMATCHING: 90.9% null-check order around the dtor call
void K3D_TRG::Destroy() {
    if (fn_80031E0C()) ReleaseContent();
    if (this) VSlot_dtor(this);
}

// 0x80263DC8: K3D_TRG::GetRenderMask(vi, mat): OR of the material masks of the element table
// NONMATCHING: 89.3% loop register allocation (logic verified)
unsigned long K3D_TRG::GetRenderMask(K3D_VisualInstance* vi, K3D_material* mat) {
    TRG_Ref* ref = (TRG_Ref*)this->p10C;
    unsigned long mask = 0;
    if (!ref || ref->h2 == 0 || this->tbl1D0 == 0) return 0x2002;
    if (ref->n0C) fn_8022AC14(ref);
    unsigned long n = this->n1DC;
    if (n == 0) return mask;
    for (unsigned long i = 0; i < n; i++) {
        unsigned short key = *(unsigned short*)((char*)this->tbl1D0 + i * 4 + 2);
        TRG_Ref* r = (TRG_Ref*)this->p10C;
        K3D_material* m;
        if (key >= r->h2) m = ((K3D_material**)r->arr4)[r->h2 - 1];
        else m = ((K3D_material**)r->arr4)[key];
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
// NONMATCHING: 89.6% register allocation in the index loop (stores and logic match)
extern "C" void fn_80263EEC(K3D_TRG* self) {
    char* ib = (char*)self->p1CC;
    unsigned long i = 0;
    char* rec = *(char**)(*(char**)(ib + 0x0C));
    unsigned long base = 0;
    char* out = *(char**)(rec + 0x14);
    for (i = 0; i < self->p200->n0C; i++) {
        switch (*(unsigned long*)(rec + 0x0C)) {
        case 1: {
            unsigned char* o = (unsigned char*)out;
            o[0] = (unsigned char)base;
            o[1] = (unsigned char)(base + 1);
            o[2] = (unsigned char)(base + 2);
            o[3] = (unsigned char)(base + 2);
            o[4] = (unsigned char)(base + 3);
            o[5] = (unsigned char)base;
            out += 6;
            break;
        }
        case 2: {
            unsigned short* o = (unsigned short*)out;
            o[0] = (unsigned short)base;
            o[1] = (unsigned short)(base + 1);
            o[2] = (unsigned short)(base + 2);
            o[3] = (unsigned short)(base + 2);
            o[4] = (unsigned short)(base + 3);
            o[5] = (unsigned short)base;
            out += 0xC;
            break;
        }
        case 4: {
            unsigned long* o = (unsigned long*)out;
            o[0] = base;
            o[1] = base + 1;
            o[2] = base + 2;
            o[3] = base + 2;
            o[4] = base + 3;
            o[5] = base;
            out += 0x18;
            break;
        }
        }
        base += 4;
    }
}

// 0x80263FE4: K3D_TRG::CreateBuffers()
// NONMATCHING: 80.4% register allocation and heap call order (logic verified)
int K3D_TRG::CreateBuffers() {
    if (this->n1E4 == 0) return 0;
    unsigned long vbSize = this->n1E4 * 0x24;
    if (this->vb20 == 0) {
        if (this->b1D4 == 2) {
            this->vb20 = (TRG_p_VBdata*)fn_80276FD4(*(void**)(lbl_8054E178 + 0x8E0));
        } else if (this->b1D4 == 1) {
            this->vb20 = (TRG_p_VBdata*)CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(*(void**)(lbl_8054E178 + 0x8E0), vbSize, 0);
        }
    }
    void* heap = lbl_804A807C;
    unsigned long tblSize = this->n1DC * 4;
    this->tbl1D0 = (void**)fn_800400DC(heap, tblSize, *(unsigned long*)((char*)fn_80007368(heap) + 0x24));
    memset(this->tbl1D0, 0, 4);
    void* ib = fn_800400DC(heap, 0x2C, *(unsigned long*)((char*)fn_80007368(heap) + 0x24));
    if (ib) fn_80275D18(ib, this->n1DC, 1, 0);
    this->p1CC = ib;
    *(unsigned long*)((char*)ib + 0x14) |= 0xFF000000UL;
    unsigned long typ = (this->m1F0 >= 0x100) ? 2 : 1;
    if (this->m1F8 == 1) {
        ((void (*)(void*, unsigned long, unsigned long, unsigned long, long, unsigned long))VSlot(ib, 0x14))(ib, 0, this->m1F0, typ, -1, 0);
        fn_80263EEC(this);
    } else {
        fn_802768A4(ib, 0, this->m1F0, typ, -1, 0);
    }
    return 1;
}

// 0x80264154: K3D_TRG::Duplicate(dst)
// NONMATCHING: 94.8% register allocation
void K3D_TRG::Duplicate(K3D_TRG* dst) {
    dst->p10C = this->p10C;
    LOA_AddRefToAddress__FPvl(this->p10C, 1);
    memcpy((char*)dst + 0x24, (char*)this + 0x24, 0x24);
    if (dst->bv14) Release__17BV_BoundingVolumeFv(dst->bv14);
    void* bv = this->bv14;
    dst->bv14 = ((void* (*)(void*))(*(void***)((char*)bv + 4))[2])(bv);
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
// NONMATCHING: 99.6% register allocation of the flag word store
void K3D_TRG::Clear() {
    if (this->p1CC && *(unsigned short*)((char*)this->p1CC + 0x10) != 0) fn_802762D4(this->p1CC);
    unsigned char m = this->b1D4;
    if ((unsigned char)(m - 1) <= 1) {
        if (this->vb20) this->vb20->n1C = (this->vb20->n1C & 0xFFFFFFFCUL) | 0x3FFFFFFFUL;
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
