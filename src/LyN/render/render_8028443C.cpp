// K3D render lists and viewpoint helpers (render 8028443C-802863F8, packet D0157): K3D_RenderList_Shadow dtor,
// K3D_RL_PoolOldGen Clear / PostProcess, K3D_SymmetryData::Process, the viewpoint block at K3D+0x1AAB8 (nesting
// counter), the K3D_tt_RenderParams default setup fn_80285840, RenderViewport / RenderViewpoint, the VP_* view-point
// parameter setters and getters, and the BVO background-video setters.
// lbl_8054E178 = K3D render root (virtual slot 47 = 0xC4), lbl_8054E090 = K3D_VisibilityManager,
// lbl_804A807C = K3D heap.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct K3D_texpro_video;
struct K3D_RenderList;
struct K3D_tt_ViewPoint { unsigned long f00; unsigned long mode; char p08[0x110]; };   // 0x118 bytes, mode at +4
struct MTH_tt_TrMatrix;
struct K3D_RL_VIface;

// Bounding box handed out by the GraphicInstance virtual at slot 5: lo (+0), hi (+0xC), flag byte (+0x18).
struct K3D_RefBox { MTH_tt_Vector3 lo; MTH_tt_Vector3 hi; unsigned char flag; };

// Element objects with the slot-5 virtual (vtable offset 0x1C): (pos out, key out, box out).
struct K3D_GraphicInstance {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(MTH_tt_Vector3* pos, float* key, K3D_RefBox** box);
};
struct K3D_VisualInstance {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(MTH_tt_Vector3* pos, float* key, K3D_RefBox** box);
};

template <class T, class U, int N> class TOOvector {
public:
    void x_Add(T const& v);
    int b_CheckSize();
    int SetMaxSize(U n);
    T* data;     // +0x0
    U count;     // +0x4
    U max;       // +0x8
};

float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixVec3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* in);
extern "C" void* fn_80040290(void* heap, unsigned long size);   // heap alloc
extern "C" void fn_80040488(void* heap, void* p);                // heap free
extern "C" void fn_802AB9F8(void* dst, const void* src, unsigned long n);   // memmove

// Element objects: vtable slot 0x10 is virtual index 2 (first virtual at +8).
struct K3D_RL_VObjA { virtual void f0(); virtual void f1(); virtual void f2(); };
struct K3D_RL_VObjB { virtual void f0(); virtual void f1(); virtual void f2(); };

// K3D render root: only the virtual slots this packet calls are declared (slot 47 at vtable offset 0xC4).
class K3D {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(unsigned long a, unsigned long b); virtual void vf8(); virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(bool b); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
    virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46(); virtual void vf47();
    void RenderViewpoint(bool b);
    void Render2D();
    void VP_SetViewPoints(K3D_tt_ViewPoint* vp);
    void VP_SetParam(unsigned long kind, unsigned long v, unsigned long idx);
    unsigned long VP_u32_GetParam(unsigned long kind, unsigned long idx);
    void BVO_SetBgVideO(K3D_texpro_video* v);
    void BVO_SetViewports(unsigned char v);
    void BVO_SetPlayOnBackground(unsigned long v);
    unsigned long* SDW_pu32_LoadFromBuffer(struct K3D_ShadowInstance* inst, unsigned long* buf);
    // Fields used through members (high offsets are recomputed with addis at each use, as in the target).
    char pad004[0xE8 - 0x4];
    unsigned long m_E8;                // +0xE8
    unsigned long m_EC;                // +0xEC: copy of +0xE8 taken at viewpoint start
    char padF0[0xFC - 0xF0];
    unsigned long m_FC;                // +0xFC
    char pad100[0x108 - 0x100];
    void* m_108;                       // +0x108: opaque-list renderer (slot 5)
    void* m_10C;                       // +0x10C: renderer interface (slot 5 renders a 2D element list)
    void* m_110;                       // +0x110: shadow-list renderer (slot 5)
    char pad114[0x118 - 0x114];
    void* m_118;                       // +0x118: list renderer (slot 5, list +0x3E0)
    char pad11C[0x12C - 0x11C];
    void* m_12C;                       // +0x12C: fn_80217D04 / fn_80217BD4 target
    char pad130[0x5DC - 0x130];
    char m_2dCamera[0x8E8 - 0x5DC];    // +0x5DC: 2D camera (focal get/set fn_802A2B3C / fn_802A2B44); size unknown
    void* m_pool;                      // +0x8E8: current render-list pool (K3D_RL_PoolOldGen)
    char m_poolStore[0x19E48 - 0x8EC]; // +0x8EC: the pool object itself
    unsigned char m_bvoViewports;      // +0x19E48: BVO viewport mask (bit per viewport index)
    unsigned long m_bvoPlayOnBackground; // +0x19E4C
    K3D_RL_VIface* m_bvoVideo;         // +0x19E50: background video (K3D_texpro_video)
    char pad19E54[0x19E74 - 0x19E54];
    void* m_19E74;                     // +0x19E74: render-state object (mode word at +0x128)
    char pad19E78[0x1AAB8 - 0x19E78];
    unsigned long m_vpDepth;           // +0x1AAB8: viewpoint nesting counter
};



extern K3D* lbl_8054E178;                  // K3D render root

extern char lbl_804A807C[];                  // K3D heap
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80216AAC(void* p, long mode);
class K3D_SymmetryData;
extern "C" K3D_GraphicInstance* fn_80264B04(K3D_SymmetryData* self, K3D_VisualInstance* vi);
extern "C" void fn_80285C44(K3D* self, bool b);
extern "C" void fn_8027CC88(long v);
struct K3D_RenderListPool;
class K3D_VisibilityManager {
public:
    void ComputeVisibility(K3D_RenderListPool* pool);
};
extern K3D_VisibilityManager* lbl_8054E090;  // K3D visibility manager
// Sub-objects of the viewpoint block: slot 3 (0x14), slot 5 (0x1C, one pointer argument), slot 7 (0x24).
struct K3D_RL_VIface {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(void* p); virtual void f6(); virtual void f7();
};
extern "C" void fn_8028595C(K3D* self);
extern "C" void fn_80217BD4(void* obj, void* p, long flag);
extern "C" void fn_8027C67C(void* obj, long a, long b);
extern "C" void fn_8027CFD4(void* obj);
extern "C" void fn_802941E4(void* self, long flag);
extern "C" void* fn_802831A8(void* k3d);
extern "C" float fn_802A2B3C(void* camera);
extern "C" void fn_802A2B44(void* camera, float f);
extern "C" void fn_80282BE8(K3D* self, MTH_tt_Matrix44* a, MTH_tt_Matrix44* b, long flag);
extern "C" void fn_8028329C(void* k3d);
extern "C" void fn_80283304(void* k3d);
extern "C" void fn_80283260(void* k3d);
extern MTH_tt_Matrix44 lbl_80471070;
extern float lbl_8054FA40;
class K3D_S {
public:
    void LIG_SetNoLight();
};
void STR2_Render(K3D_S* k3d, unsigned long mode, unsigned long flag);
struct K3D_RenderContext {
    void SetProj(const MTH_tt_Matrix44& a, const MTH_tt_Matrix44& b);
    void SetView(const MTH_tt_Matrix44& m);
};
class K3D_renderer_ApplyShadow {
public:
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(void* p);
    void StartOpaquePass();
    void StartTransparencyPass();
};
extern "C" void fn_80207A84(void* obj, long v);
extern "C" void fn_80217D04(void* obj, void* p, long flag);
extern "C" unsigned long fn_802825D4(K3D* self);

extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

// K3D_RenderList base (dtor defined elsewhere) and the shadow list that adds the K3D heap operator delete.
struct MEM_Allocator_S {
    static void operator delete[](void* p);
};
class K3D_RenderList : public MEM_Allocator_S {
public:
    virtual ~K3D_RenderList();                                // slot 0x08
    virtual int b_Create(unsigned long n);
    TOOvector<K3D_GraphicInstance*, unsigned long, 0> inst;   // +0x04 (data, count, max)
    long idx10;                                               // +0x10
    K3D_RenderList();
    void Free() { inst.SetMaxSize(0); inst.data = 0; }
};

// Sorted render list: the instance vector (TOOvector) sits at +4, flags/counters at +0x14..+0x18, the plane tree
// at +0x1C + idx*0x2C (node = plane record + 0x1C, see K3D_PlaneNode), plane count (u16) at +0x38E, root (u16) at +0x38C,
// output base at +0x390.
struct K3D_PlaneNode {
    MTH_tt_Vector3 pos;              // +0x00
    float key;                       // +0x0C
    K3D_GraphicInstance* inst;       // +0x10
    unsigned short child0;           // +0x14
    unsigned short child1;           // +0x16
    MTH_tt_Vector3 normal;           // +0x18
    float dist;                      // +0x24
    unsigned short outIdx;           // +0x28
    unsigned char flag;              // +0x2A
};

class K3D_RenderList_Sorted : public K3D_RenderList {
public:
    struct ObjectInfo {
        MTH_tt_Vector3 pos;          // +0x00
        float key;                   // +0x0C
        K3D_GraphicInstance* inst;   // +0x10
    };
    float f14;                       // +0x14: key scale (+1 front to back, -1 back to front)
    unsigned long u18;               // +0x18: sorting planes enabled
    char pad1c[0x38c - 0x1c];        // +0x1C: plane nodes (0x2C each, K3D_PlaneNode at +0x1C + idx*0x2C)
    unsigned short s38c;             // +0x38C: plane tree root
    unsigned short s38e;             // +0x38E: plane count
    K3D_GraphicInstance** base390;   // +0x390: output base of the sorting pass
    void Sort();
    void AddSorted(K3D_VisualInstance* vi);
    unsigned short u_FindInstancePlace(unsigned short a, unsigned short b, float key);
    void SortInfosFromPlane(unsigned short idx, ObjectInfo* lo, ObjectInfo* hi, K3D_GraphicInstance**& out);
};

#define PlaneNodeAt(self, idx) ((K3D_PlaneNode*)((char*)(self) + (idx) * 0x2c + 0x1c))

// Sorts the instances of the list. Sorting-plane mode (+0x18 != 0): every instance whose bounding info has a plane
// record (ref) becomes a node of the plane BSP (at most 20): its plane is the instance's box transformed to world
// space (point = lo transformed + translation, normal = hi transformed), its key the camera-side distance; nodes
// are inserted below the first node of lower priority byte, else walked down by the side of the plane. The other
// instances are collected as ObjectInfo (pos, key scaled by +0x14) and SortInfosFromPlane writes the final order
// back into the instance vector.
// NONMATCHING: 98% register allocation only (logic verified block by block; the declaration order at the top was
// searched for the closest allocation)
void K3D_RenderList_Sorted::Sort() {
    MTH_tt_Vector3 p;
    MTH_tt_Vector3 c;
    MTH_tt_Vector3 n;
    K3D_GraphicInstance** cur;
    float k;
    K3D_RefBox* ref;
    ObjectInfo* w2;
    unsigned long count;
    register MTH_tt_Vector3* pc;
    unsigned short* slot;
    K3D_GraphicInstance** end1;
    K3D_GraphicInstance** end2;
    ObjectInfo* w1;
    ObjectInfo* infos;
    K3D_PlaneNode* nd;
    unsigned short idx;
    const MTH_tt_TrMatrix* m;
    K3D_GraphicInstance* gi2;
    K3D_PlaneNode* o;
    K3D_GraphicInstance* gi1;
    count = inst.count;
    s38c = 0xFFFF;
    if (count == 0) return;
    base390 = inst.data;
    s38e = 0;
    infos = (ObjectInfo*)fn_80040290(lbl_804A807C, count * 0x14);
    if (u18 != 0) {
        w1 = infos;
        for (cur = base390, end1 = cur + count; cur < end1; cur++) {
            gi1 = *cur;
            gi1->f5(&p, &k, &ref);
            k *= f14;
            if (ref != 0 && s38e < 0x14) {
                idx = s38e++;
                nd = PlaneNodeAt(this, idx);
                nd->inst = gi1;
                nd->pos = p;
                nd->child0 = 0xFFFF;
                nd->child1 = 0xFFFF;
                m = (const MTH_tt_TrMatrix*)((char*)gi1 + 0x28);
                nd->flag = ref->flag;
                MTH_TrMatrixVec3Transform(&c, m, &ref->lo);
                {
                    pc = &c;
                    register const MTH_tt_TrMatrix* pm = m;
                    register float b, a;
                    asm {
                        psq_l a, 0(pc), 0, 0
                        psq_l b, 0x80(pm), 0, 0
                        ps_add b, a, b
                        psq_l a, 8(pc), 1, 0
                        psq_st b, 0(pc), 0, 0
                        psq_l b, 0x88(pm), 1, 0
                        ps_add b, a, b
                        psq_st b, 8(pc), 1, 0
                    }
                }
                MTH_TrMatrixVec3Transform(&n, m, &ref->hi);
                nd->normal = n;
                nd->dist = -MTH_f32_Vec3DotProduct(&n, &c);
                nd->key = f14 * (nd->dist + MTH_f32_Vec3DotProduct(&nd->normal, (const MTH_tt_Vector3*)((char*)lbl_8054E178 + 0x280)));
                slot = &s38c;
                while (*slot != 0xFFFF) {
                    o = PlaneNodeAt(this, *slot);
                    if (nd->flag > o->flag) {
                        if (nd->key * (nd->dist + MTH_f32_Vec3DotProduct(&nd->normal, &o->pos)) >= 0.0f)
                            nd->child0 = *slot;
                        else
                            nd->child1 = *slot;
                        break;
                    }
                    if (o->key * (o->dist + MTH_f32_Vec3DotProduct(&o->normal, &nd->pos)) >= 0.0f)
                        slot = &o->child0;
                    else
                        slot = &o->child1;
                }
                *slot = idx;
            } else {
                w1->inst = gi1;
                w1->key = k;
                w1->pos = p;
                w1++;
            }
        }
        cur = base390;
        SortInfosFromPlane(s38c, infos, w1 - 1, cur);
    } else {
        w2 = infos;
        for (cur = base390, end2 = cur + count; cur < end2; cur++) {
            gi2 = *cur;
            gi2->f5(&p, &k, &ref);
            k *= f14;
            w2->inst = gi2;
            w2->key = k;
            w2->pos = p;
            w2++;
        }
        cur = base390;
        SortInfosFromPlane(0xFFFF, infos, w2 - 1, cur);
    }
    fn_80040488(lbl_804A807C, infos);
}

// Binary search of the sorted instance range [lo, hi) by key: returns the index where an instance of this key goes.
unsigned short K3D_RenderList_Sorted::u_FindInstancePlace(unsigned short lo, unsigned short end, float key) {
    MTH_tt_Vector3 pos;
    float k;
    K3D_RefBox* ref;
    unsigned short mid;
    if (lo == end) return lo;
    unsigned short hi = end - 1;
    FLD(K3D_GraphicInstance**, this, 0x4)[lo]->f5(&pos, &k, &ref);
    k *= FLD(float, this, 0x14);
    if (key <= k) return lo;
    FLD(K3D_GraphicInstance**, this, 0x4)[hi]->f5(&pos, &k, &ref);
    k *= FLD(float, this, 0x14);
    if (key >= k) return hi + 1;
    while (lo + 1 < hi) {
        mid = (lo + hi) / 2;
        FLD(K3D_GraphicInstance**, this, 0x4)[mid]->f5(&pos, &k, &ref);
        k *= FLD(float, this, 0x14);
        if (key < k) hi = mid;
        else if (key > k) lo = mid;
        else return mid;
    }
    return lo + 1;
}

// Inserts the visual instance into the sorted list: walks the plane tree (camera side of each sorting plane vs the
// instance side) to narrow the output range, binary-searches the place by key, inserts the instance there and bumps
// the output index of every plane whose index is <= the insertion index.
void K3D_RenderList_Sorted::AddSorted(K3D_VisualInstance* vi) {
    MTH_tt_Vector3 pos;
    float key;
    K3D_RefBox* ref;
    unsigned short lo = 0;
    K3D_PlaneNode* pn;
    unsigned short hi = FLD(unsigned long, this, 0x8);
    vi->f5(&pos, &key, &ref);
    key *= FLD(float, this, 0x14);
    if (FLD(unsigned long, this, 0x18) != 0) {
        unsigned short p = FLD(unsigned short, this, 0x38C);
        while (p != 0xFFFF) {
            pn = PlaneNodeAt(this, p);
            float s = FLD(float, this, 0x14) *
                      (pn->dist + MTH_f32_Vec3DotProduct(&pn->normal, (const MTH_tt_Vector3*)((char*)lbl_8054E178 + 0x280)));
            if (s * (pn->dist + MTH_f32_Vec3DotProduct(&pn->normal, &pos)) >= 0.0f) {
                lo = pn->outIdx + 1;
                p = pn->child1;
            } else {
                hi = pn->outIdx;
                p = pn->child0;
            }
        }
    }
    unsigned short idx = u_FindInstancePlace(lo, hi, key);
    if (inst.count == 0) {
        inst.x_Add(*(K3D_GraphicInstance**)&vi);
    } else if (inst.b_CheckSize()) {
        K3D_GraphicInstance** at = inst.data + idx;
        fn_802AB9F8(at + 1, at, (inst.count - idx) * 4);
        fn_80216AAC(&inst, inst.count + 1);
        memcpy(inst.data + idx, &vi, 4);
    }
    for (unsigned short i = 0; i < FLD(unsigned short, this, 0x38E); i++) {
        pn = PlaneNodeAt(this, i);
        if (pn->outIdx <= idx) pn->outIdx++;
    }
}

// K3D_RL_PoolOldGen (0x438 bytes): real member lists (FrontToBack at +0xC, Shadow at +0x3A4, five plain K3D_RenderList
// at +0x3C8/+0x3E0/+0x3F8/+0x40C/+0x420) and per-slot arrays allocated with new[] (+0x8 FrontToBack[], +0x3A0, +0x3DC,
// +0x3F4 BackToFront[], +0x3B8..+0x3C4 K3D_RenderList[]); slot count byte at +0x434, flag byte at +0x435.
// Vtable: dtor, Clear, Add (fn_8028511C), PostProcess.
struct K3D_RenderList_FrontToBack : K3D_RenderList_Sorted {
    K3D_RenderList_FrontToBack();
    ~K3D_RenderList_FrontToBack();
};
struct K3D_RenderList_BackToFront : K3D_RenderList_Sorted {
    ~K3D_RenderList_BackToFront();
};

class K3D_RenderList_Shadow : public K3D_RenderList {
public:
    K3D_RenderList_Shadow() {}
    virtual ~K3D_RenderList_Shadow();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};


extern "C" void fn_802A5A10(void* p);   // global operator delete (free)

class K3D_RL_PoolOldGen {
public:
    K3D_RL_PoolOldGen();
    virtual ~K3D_RL_PoolOldGen();
    virtual void Clear();
    virtual void vAdd();                              // slot 0x10: fn_8028511C
    virtual void PostProcess();
    unsigned long m_04;                               // +0x004
    K3D_RenderList_FrontToBack* m_ftbArr;             // +0x008
    K3D_RenderList_FrontToBack m_ftb;                 // +0x00C
    K3D_RenderList_BackToFront* m_btfArr;             // +0x3A0
    K3D_RenderList_Shadow m_shadow;                   // +0x3A4
    K3D_RenderList* m_arr3B8;                            // +0x3B8
    K3D_RenderList* m_arr3BC;                            // +0x3BC
    K3D_RenderList* m_arr3C0;                            // +0x3C0
    K3D_RenderList* m_arr3C4;                            // +0x3C4
    K3D_RenderList m_list3C8;                            // +0x3C8
    K3D_RenderList_BackToFront* m_btfArr2;            // +0x3DC
    K3D_RenderList m_list3E0;                            // +0x3E0
    K3D_RenderList_BackToFront* m_btfArr3;            // +0x3F4
    K3D_RenderList m_list3F8;                            // +0x3F8
    K3D_RenderList m_list40C;                            // +0x40C
    K3D_RenderList m_list420;                            // +0x420
    unsigned char m_count;                            // +0x434
    unsigned char m_flag435;                          // +0x435

    void operator delete(void* p) { fn_802A5A10(p); }
};

// The K3D_RenderList_Shadow constructor (base ctor + vptr store) is inlined in the target. At -O4,s with -inline auto
// this compiler never inlines the constructor of a class whose base has a destructor; `always_inline`, scoped to this
// one function (it would inline other helpers such as MTH_tt_Vector3::operator= file-wide), restores the inlining.
#pragma push
#pragma always_inline on
K3D_RL_PoolOldGen::K3D_RL_PoolOldGen() {
    m_04 = 0x04A92178;
    m_count = 0;
    m_ftbArr = 0;
    m_btfArr = 0;
    m_arr3B8 = 0;
    m_arr3C0 = 0;
    m_arr3BC = 0;
    m_arr3C4 = 0;
    m_btfArr2 = 0;
    m_btfArr3 = 0;
    m_ftb.b_Create(0x80);
    m_shadow.b_Create(0x40);
    m_list3C8.b_Create(0x10);
    m_list3E0.b_Create(0x10);
    m_list3F8.b_Create(0x10);
    m_list40C.b_Create(0x10);
    m_list420.b_Create(2);
}
#pragma pop

K3D_RenderList_Shadow::~K3D_RenderList_Shadow() {}

K3D_RL_PoolOldGen::~K3D_RL_PoolOldGen() {
    for (int i = 0; i < m_count; i++) {
        m_ftbArr[i].Free();
        m_btfArr[i].Free();
        m_btfArr2[i].Free();
        m_arr3BC[i].Free();
        m_arr3C4[i].Free();
        m_arr3B8[i].Free();
        m_arr3C0[i].Free();
        m_btfArr3[i].Free();
    }
    m_ftb.Free();
    m_shadow.Free();
    m_list3C8.Free();
    m_list3E0.Free();
    m_list3F8.Free();
    m_list40C.Free();
    m_list420.Free();
    if (m_count != 0) {
        delete[] m_ftbArr;
        delete[] m_btfArr;
        delete[] m_arr3B8;
        delete[] m_arr3C0;
        delete[] m_arr3BC;
        delete[] m_arr3C4;
        delete[] m_btfArr2;
        delete[] m_btfArr3;
    }
}


// NONMATCHING: 98% register allocation of the loop (logic verified)
void K3D_RL_PoolOldGen::Clear() {
    unsigned long i = 0;
    unsigned long offS = 0;
    unsigned long offA = 0;
    for (; i < FLD(unsigned char, this, 0x434); i++) {
        fn_80216AAC((char*)FLD(char*, this, 0x8) + offA + 4, 0);
        fn_80216AAC((char*)FLD(char*, this, 0x3A0) + offA + 4, 0);
        fn_80216AAC((char*)FLD(char*, this, 0x3DC) + offA + 4, 0);
        fn_80216AAC((char*)FLD(char*, this, 0x3C4) + offS + 4, 0);
        fn_80216AAC((char*)FLD(char*, this, 0x3BC) + offS + 4, 0);
        fn_80216AAC((char*)FLD(char*, this, 0x3C0) + offS + 4, 0);
        fn_80216AAC((char*)FLD(char*, this, 0x3B8) + offS + 4, 0);
        fn_80216AAC((char*)FLD(char*, this, 0x3F4) + offA + 4, 0);
        offA += 0x394;
        offS += 0x14;
    }
    fn_80216AAC((char*)this + 0x10, 0);
    fn_80216AAC((char*)this + 0x3A8, 0);
    fn_80216AAC((char*)this + 0x3CC, 0);
    fn_80216AAC((char*)this + 0x3E4, 0);
    fn_80216AAC((char*)this + 0x3FC, 0);
    fn_80216AAC((char*)this + 0x410, 0);
    fn_80216AAC((char*)this + 0x424, 0);
}

// NONMATCHING: 98% register allocation of the second loop (logic verified)
void K3D_RL_PoolOldGen::PostProcess() {
    unsigned char count = FLD(unsigned char, this, 0x434);
    if (FLD(unsigned char, this, 0x435) != 0) {
        unsigned long off = 0;
        for (unsigned long i = 0; i < count; i++) {
            void** e = (void**)(FLD(char*, this, 0x8) + off);
            ((K3D_RL_VObjA*)e)->f2();
            off += 0x394;
        }
    }
    unsigned long offA = 0, offS = 0;
    for (unsigned long i = 0; i < count; i++) {
        void** e = (void**)(FLD(char*, this, 0x3A0) + offA);
        ((K3D_RL_VObjA*)e)->f2();
        e = (void**)(FLD(char*, this, 0x3DC) + offA);
        ((K3D_RL_VObjA*)e)->f2();
        e = (void**)(FLD(char*, this, 0x3F4) + offA);
        ((K3D_RL_VObjA*)e)->f2();
        unsigned long* s;
        s = (unsigned long*)(FLD(char*, this, 0x3B8) + offS);
        if (s[2] > 1) ((K3D_RL_VObjB*)s)->f2();
        s = (unsigned long*)(FLD(char*, this, 0x3C0) + offS);
        if (s[2] > 1) ((K3D_RL_VObjB*)s)->f2();
        s = (unsigned long*)(FLD(char*, this, 0x3BC) + offS);
        if (s[2] > 1) ((K3D_RL_VObjB*)s)->f2();
        s = (unsigned long*)(FLD(char*, this, 0x3C4) + offS);
        if (s[2] > 1) ((K3D_RL_VObjB*)s)->f2();
        offA += 0x394;
        offS += 0x14;
    }
    ((K3D_RL_VObjA*)((char*)this + 0xC))->f2();
    ((K3D_RL_VObjA*)((char*)this + 0x3A4))->f2();
    if (FLD(unsigned long, this, 0x3D0) > 1) ((K3D_RL_VObjA*)((char*)this + 0x3C8))->f2();
    if (FLD(unsigned long, this, 0x3E8) > 1) ((K3D_RL_VObjA*)((char*)this + 0x3E0))->f2();
    if (FLD(unsigned long, this, 0x400) > 1) ((K3D_RL_VObjA*)((char*)this + 0x3F8))->f2();
}

// K3D_SymmetryData::Process: when the symmetry data is active, the instance returned by fn_80264B04 is appended
// to the render list's graphic-instance vector (list + 4).
class K3D_SymmetryData {
public:
    void Process(K3D_RenderList* list, K3D_VisualInstance* vi);
    unsigned long active;                  // +0x00
};

void K3D_SymmetryData::Process(K3D_RenderList* list, K3D_VisualInstance* vi) {
    if (active != 0) {
        K3D_GraphicInstance* gi = fn_80264B04(this, vi);
        if (gi != 0) {
            K3D_GraphicInstance* t = gi;
            list->inst.x_Add(t);   // copy: the reference temporary is stored after the null test
        }
    }
}

// fn_8028511C (R4: K3D_RL_PoolOldGen::Add(K3D_GraphicInstance*)): routes a visual instance into the pool's lists by its
// flag word (+0x10) and index (+0xD2). Two shadow-query sections (flag 0x2000) test the instance's bounds against the
// view through the vtable at +4 of the object at +0xB8/+0x14, then the flag bits add the instance to the matching
// element lists (0x3A8, 0x3E4, 0x3C0/0x3B8, 0x3C4/0x3BC, 0x3CC, 0x3F4, 0x3FC, 0x424) and the 0x3DC element list.
extern char lbl_804C1A18[];
extern float lbl_8054F1D8;
extern float lbl_8054F07C;
extern float lbl_8054D240;
extern float lbl_8054F060;
extern "C" void fn_8028511C(void* pool, void* inst);
typedef void (*ShadowQueryFn)(void* self, void* a, void* b, float* out, void** ref);
#define SHADOW_QUERY(X) ((ShadowQueryFn)(*(void***)((char*)(X) + 4))[7])
#define POOL_ADD(addr, inst) do { K3D_GraphicInstance* _g = (K3D_GraphicInstance*)(inst); \
    ((TOOvector<K3D_GraphicInstance*, unsigned long, 0>*)(addr))->x_Add(_g); } while (0)
// NONMATCHING: 97% float compare/branch layout, 4 bytes short (logic verified)
extern "C" void fn_8028511C(void* pool, void* inst) {
    unsigned long flags = FLD(unsigned long, inst, 0x10);
    unsigned long idx = FLD(unsigned char, inst, 0xD2);
    char* p = (char*)pool;
    char* in = (char*)inst;
    if (flags & 0x2000) {
        if (flags & 0x10000000) {
            POOL_ADD(p + 0x410, in);
            goto tail;
        }
        if (FLD(unsigned long, inst, 0x128) == 0) {
            if (idx >= FLD(unsigned char, pool, 0x434)) return;
            if (FLD(unsigned long, inst, 0xE0) != 0 && !(flags & 8)) {
                void* X = FLD(void*, FLD(void*, inst, 0xB8), 0x14);
                float a5c;
                void* o60;
                float f31 = lbl_8054F1D8;
                SHADOW_QUERY(X)(X, in + 0x28, (char*)lbl_804C1A18 + 0x40, &a5c, &o60);
                a5c = -a5c;
                float f2 = FLD(float, inst, 0x20);
                FLD(float, inst, 0xE4) = lbl_8054F060;
                float f1 = f2 / f31;
                if (a5c > f2 - f1) {
                    unsigned long r30 = idx * 0x394;
                    FLD(float, inst, 0xE4) = (f2 - a5c) / f1;
                    ((K3D_SymmetryData*)(in + 0x140))->Process((K3D_RenderList*)(p + 0x3A0 + r30), (K3D_VisualInstance*)inst);
                    POOL_ADD(p + 0x3A0 + r30 + 4, in);
                    return;
                }
            } else {
                FLD(float, inst, 0xE4) = lbl_8054F060;
            }
            unsigned long r27 = idx * 0x394;
            ((K3D_SymmetryData*)(in + 0x140))->Process((K3D_RenderList*)(FLD(char*, pool, 0x8) + r27), (K3D_VisualInstance*)inst);
            POOL_ADD(FLD(char*, pool, 0x8) + r27 + 4, in);
            goto tail;
        } else {
            if (idx >= FLD(unsigned char, pool, 0x434)) return;
            if (FLD(unsigned long, inst, 0xE0) != 0 && !(flags & 8)) {
                void* X = FLD(void*, FLD(void*, inst, 0xB8), 0x14);
                float a54;
                void* o58;
                float f31 = lbl_8054F07C;
                SHADOW_QUERY(X)(X, in + 0x28, (char*)lbl_804C1A18 + 0x40, &a54, &o58);
                a54 = -a54;
                float f1 = FLD(float, inst, 0x20);
                if (a54 > f1 - f1 / f31) {
                    unsigned long r27 = idx * 0x394;
                    ((K3D_SymmetryData*)(in + 0x140))->Process((K3D_RenderList*)(FLD(char*, pool, 0x3A0) + r27), (K3D_VisualInstance*)inst);
                    POOL_ADD(FLD(char*, pool, 0x3A0) + r27 + 4, in);
                    return;
                }
            } else {
                FLD(float, inst, 0xE4) = lbl_8054F060;
            }
            ((K3D_SymmetryData*)(in + 0x140))->Process((K3D_RenderList*)(p + 0xC), (K3D_VisualInstance*)inst);
            POOL_ADD(p + 0x10, in);
        }
    }
tail:
    if (flags & 8) {
        if (idx >= FLD(unsigned char, pool, 0x434)) return;
        if (FLD(unsigned long, inst, 0xE0) != 0) {
            void* X = FLD(void*, FLD(void*, inst, 0xB8), 0x14);
            float f31 = FLD(float, inst, 0x20);
            float a4c;
            void* o50;
            SHADOW_QUERY(X)(X, in + 0x28, (char*)lbl_804C1A18 + 0x40, &a4c, &o50);
            a4c = -a4c;
            FLD(float, inst, 0xE4) = lbl_8054F060;
            float f1 = f31 / lbl_8054D240;
            if (a4c > f31 - f1) {
                unsigned long r27 = idx * 0x394;
                FLD(float, inst, 0xE4) = (f31 - a4c) / f1;
                ((K3D_SymmetryData*)(in + 0x140))->Process((K3D_RenderList*)(FLD(char*, pool, 0x3A0) + r27), (K3D_VisualInstance*)inst);
                POOL_ADD(FLD(char*, pool, 0x3A0) + r27 + 4, in);
            }
        } else {
            FLD(float, inst, 0xE4) = lbl_8054F060;
        }
        unsigned long r27 = idx * 0x394;
        ((K3D_SymmetryData*)(in + 0x140))->Process((K3D_RenderList*)(FLD(char*, pool, 0x3DC) + r27), (K3D_VisualInstance*)inst);
        POOL_ADD(FLD(char*, pool, 0x3DC) + r27 + 4, in);
    }
    if (flags & 0x80000) POOL_ADD(p + 0x3A8, in);
    if (flags & 0x20) POOL_ADD(p + 0x3E4, in);
    if (flags & 0x10) {
        if (idx >= FLD(unsigned char, pool, 0x434)) return;
        if (flags & 0x40) POOL_ADD(FLD(char*, pool, 0x3C0) + idx * 0x14 + 4, in);
        else POOL_ADD(FLD(char*, pool, 0x3B8) + idx * 0x14 + 4, in);
    }
    if (flags & 0x04000000) {
        if (idx >= FLD(unsigned char, pool, 0x434)) return;
        if (flags & 0x40) POOL_ADD(FLD(char*, pool, 0x3C4) + idx * 0x14 + 4, in);
        else POOL_ADD(FLD(char*, pool, 0x3BC) + idx * 0x14 + 4, in);
    }
    if (flags & 0x10000) POOL_ADD(p + 0x3CC, in);
    if (flags & 0x200000) {
        if (idx >= FLD(unsigned char, pool, 0x434)) return;
        POOL_ADD(FLD(char*, pool, 0x3F4) + idx * 0x394 + 4, in);
    }
    if (flags & 0x800000) POOL_ADD(p + 0x3FC, in);
    if (flags & 0x100) POOL_ADD(p + 0x424, in);
}

extern "C" void fn_8028583C() {}

// K3D_tt_RenderParams default setup: stores the defaults, then clears the block (memset_generic(this,0,0xE4)).
struct K3D_tt_RenderParams {
    char p00[0x38];
    long f38;
    float f3c;
    float f40;
    long f44;
    float f48;
    float f4c;
    float f50;
    float f54;
    float f58;
    long f5c;
    long f60;
    long f64;
    unsigned long f68;
    float f6c;
    float f70;
};

extern "C" void* fn_80285840(void* self) {
    K3D_tt_RenderParams* p = (K3D_tt_RenderParams*)self;
    p->f38 = 0;
    p->f3c = 0.0f;
    p->f40 = 100.0f;
    p->f44 = -1;
    p->f48 = 0.0f;
    p->f4c = 0.0f;
    p->f50 = 1.0f;
    p->f54 = 0.0f;
    p->f58 = 0.5f;
    p->f5c = -0x1F30;
    p->f60 = -0x4F70;
    p->f64 = -0x2F50;
    p->f68 = 0xFFB0FFFF;
    p->f6c = 3.0f;
    p->f70 = 0.5f;
    memset_generic(self, 0, 0xE4);
    return self;
}

// K3D::RenderViewport(bool): the viewpoint counter is cleared, the optional fn_80285C44 pass runs when the
// counter flag is set, the render root is rendered and the saved flag restored.
extern "C" void fn_802858E4(K3D* self, bool b) {
    FLD(unsigned long, self, 0x1AAB8) = 0;
    unsigned long saved = FLD(unsigned long, self, 0xDC);
    if (FLD(unsigned long, self, 0x1AABC) != 0) {
        fn_80285C44(self, b);
    }
    FLD(unsigned long, self, 0xDC) = 0;
    self->Render2D();
    FLD(unsigned long, self, 0xDC) = saved;
    fn_8027CC88(FLD(long, self, 0x19E74));
}

// K3D::RenderViewpoint(bool): clears the viewpoint counter and tail-calls the body fn_80285C44.
void K3D::RenderViewpoint(bool b) {
    FLD(unsigned long, this, 0x1AAB8) = 0;
    fn_80285C44(this, b);
}

// fn_8028595C: per-element pass over the pool (count byte at +0xD24): the element arrays of the pool at +0x8E8 are
// updated through the sub-object interfaces; the opaque pass runs on the first element, the transparency pass after.
// NONMATCHING: 98% register allocation of the loop (logic verified)
extern "C" void fn_8028595C(K3D* self) {
    long i = 0;
    unsigned long offA = 0;
    unsigned long offS = 0;
    while (i < (long)FLD(unsigned char, self, 0xD24)) {
        ((K3D_RL_VIface*)self->m_108)->f5(FLD(char*, self->m_pool, 0x8) + offA);
        ((K3D_RL_VIface*)self->m_108)->f5(FLD(char*, self->m_pool, 0x3A0) + offA);
        fn_80217BD4(self->m_12C, FLD(char*, self->m_pool, 0x8) + offA, 0);
        ((K3D_renderer_ApplyShadow*)FLD(void*, self, 0x114))->StartOpaquePass();
        ((K3D_renderer_ApplyShadow*)FLD(void*, self, 0x114))->f5(FLD(char*, self->m_pool, 0x8) + offA);
        if (i == 0) {
            ((K3D_RL_VIface*)FLD(void*, self, 0x128))->f5((char*)self->m_pool + 0x420);
            STR2_Render((K3D_S*)self, 0, 0);
            fn_8027C67C(self->m_19E74, 0, 0);
        }
        if (self->m_FC != 0) self->vf23();
        char* slot = FLD(char*, self->m_pool, 0x3C0) + offS;
        if (FLD(unsigned long, slot, 0x8) != 0) ((K3D_RL_VIface*)FLD(void*, self, 0x124))->f5(slot);
        slot = FLD(char*, self->m_pool, 0x3B8) + offS;
        if (FLD(unsigned long, slot, 0x8) != 0) ((K3D_RL_VIface*)FLD(void*, self, 0x120))->f5(slot);
        char* el = FLD(char*, self->m_pool, 0x3F4) + offA;
        if (FLD(unsigned long, el, 0x8) != 0) ((K3D_RL_VIface*)FLD(void*, self, 0x11C))->f5(el);
        ((K3D_RL_VIface*)self->m_10C)->f5(FLD(char*, self->m_pool, 0x3DC) + offA);
        fn_80217BD4(self->m_12C, FLD(char*, self->m_pool, 0x8) + offA, 1);
        ((K3D_renderer_ApplyShadow*)FLD(void*, self, 0x114))->StartTransparencyPass();
        ((K3D_renderer_ApplyShadow*)FLD(void*, self, 0x114))->f5(FLD(char*, self->m_pool, 0x3DC) + offA);
        if (self->m_FC != 0) {
            self->m_FC = 0;
            self->vf24();
        }
        unsigned long c26 = FLD(unsigned long, FLD(char*, self->m_pool, 0x3BC) + offS, 0x8);
        unsigned long c25 = FLD(unsigned long, FLD(char*, self->m_pool, 0x3C4) + offS, 0x8);
        if (c26 != 0 || c25 != 0) {
            self->vf23();
            if (c25 != 0) ((K3D_RL_VIface*)FLD(void*, self, 0x124))->f5(FLD(char*, self->m_pool, 0x3C4) + offS);
            if (c26 != 0) ((K3D_RL_VIface*)FLD(void*, self, 0x120))->f5(FLD(char*, self->m_pool, 0x3BC) + offS);
            self->vf24();
        }
        i++;
        offA += 0x394;
        offS += 0x14;
    }
}

// Viewpoint body (fn_80285C44): nesting counter, visibility pass, then the sub-object updates.
extern "C" void fn_80285C44(K3D* self, bool b) {
    self->m_vpDepth++;
    self->m_FC = 0;
    self->m_pool = self->m_poolStore;
    self->m_EC = self->m_E8;
    lbl_8054E090->ComputeVisibility((K3D_RenderListPool*)self->m_poolStore);
    ((K3D_RL_VIface*)self->m_pool)->f3();
    ((K3D_RL_VIface*)self->m_110)->f5((char*)self->m_pool + 0x3A4);
    self->vf22(b);
    if (self->m_bvoVideo != 0 && self->m_bvoPlayOnBackground != 0) {
        if (self->m_bvoViewports & (1 << fn_802825D4(self))) {
            self->m_bvoVideo->f7();
        }
    }
    ((K3D_RL_VIface*)self->m_108)->f5((char*)self->m_pool + 0xC);
    fn_80217D04(self->m_12C, (char*)self->m_pool + 0x40C, 0);
    fn_8028595C(self);
    fn_80207A84(FLD(void*, lbl_8054E178, 0x118), 1);
    ((K3D_RL_VIface*)self->m_118)->f5((char*)self->m_pool + 0x3E0);
    if (self->m_bvoVideo != 0 && self->m_bvoPlayOnBackground == 0) {
        if (self->m_bvoViewports & (1 << fn_802825D4(self))) {
            self->m_bvoVideo->f7();
        }
    }
    self->m_vpDepth--;
}

// K3D::Render2D: viewpoint hooks around the 2D pass: the element list at +0x3C of the pool's visibility block is
// bound with no light, the projection/view of the 2D camera are set when it has entries, then the closing passes run.
void K3D::Render2D() {
    vf22(false);
    fn_802941E4(this, 0);
    STR2_Render((K3D_S*)lbl_8054E178, 0, 1);
    fn_8027C67C(m_19E74, 0, 1);
    vf7(0x20, 0);
    K3D_RL_VIface* v = (K3D_RL_VIface*)FLD(void*, FLD(void*, lbl_8054E090, 0x10), 0x3C);
    ((K3D_S*)lbl_8054E178)->LIG_SetNoLight();
    if (FLD(unsigned long, v, 0x8) != 0) {
        K3D_RenderContext* ctx = (K3D_RenderContext*)fn_802831A8(lbl_8054E178);
        float focal = fn_802A2B3C(m_2dCamera);
        fn_802A2B44(m_2dCamera, lbl_8054FA40);
        MTH_tt_Matrix44 a, b;
        fn_80282BE8(lbl_8054E178, &a, &b, 0);
        fn_802A2B44(m_2dCamera, focal);
        ctx->SetProj(a, b);
        ctx->SetView(lbl_80471070);
        fn_8028329C(lbl_8054E178);
        v->f2();
        ((K3D_RL_VIface*)m_10C)->f5(v);
        K3D* k = lbl_8054E178;
        fn_80283304(k);
        fn_80283260(k);
    }
    if (FLD(long, m_19E74, 0x128) != 3) fn_8027C67C(m_19E74, 1, 0);
    fn_8027CFD4(m_19E74);
    fn_802941E4(this, 1);
}

void K3D::VP_SetViewPoints(K3D_tt_ViewPoint* vp) {
    if (vp->mode == 5) {
        lbl_8054E178->vf47();
    }
    memcpy((char*)this + 0x73c, vp, 0x118);
}

void K3D::VP_SetParam(unsigned long kind, unsigned long v, unsigned long idx) {
    switch (kind) {
    case 1:
        switch (idx) {
        case 1: FLD(unsigned long, this, 0x830) = v; break;
        case 2: FLD(unsigned long, this, 0x834) = v; break;
        case 3: FLD(unsigned long, this, 0x838) = v; break;
        case 4: FLD(unsigned long, this, 0x83c) = v; break;
        }
        break;
    case 2:
        switch (idx) {
        case 1: FLD(unsigned long, this, 0x840) = v; break;
        case 2: FLD(unsigned long, this, 0x844) = v; break;
        case 3: FLD(unsigned long, this, 0x848) = v; break;
        case 4: FLD(unsigned long, this, 0x84c) = v; break;
        }
        break;
    case 3:
        FLD(unsigned long, this, 0x740) = idx;
        break;
    }
}

unsigned long K3D::VP_u32_GetParam(unsigned long kind, unsigned long idx) {
    switch (kind) {
    case 1:
        switch (idx) {
        case 1: return FLD(unsigned long, this, 0x830);
        case 2: return FLD(unsigned long, this, 0x834);
        case 3: return FLD(unsigned long, this, 0x838);
        case 4: return FLD(unsigned long, this, 0x83c);
        }
        return -1;
    case 2:
        switch (idx) {
        case 1: return FLD(unsigned long, this, 0x840);
        case 2: return FLD(unsigned long, this, 0x844);
        case 3: return FLD(unsigned long, this, 0x848);
        case 4: return FLD(unsigned long, this, 0x84c);
        }
        return -1;
    case 3:
        return FLD(unsigned long, this, 0x740);
    }
    return -1;
}

void K3D::BVO_SetBgVideO(K3D_texpro_video* v) { FLD(K3D_texpro_video*, this, 0x19E50) = v; }
void K3D::BVO_SetViewports(unsigned char v) { FLD(unsigned char, this, 0x19E48) = v; }
void K3D::BVO_SetPlayOnBackground(unsigned long v) { FLD(unsigned long, this, 0x19E4C) = v; }

// Shadow instance record: float parameters at +0x120..+0x134, flag word at +0xD0, u32 at +0x118/+0x138/+0x148,
// the 0x13C block read by fn_8002CE84, byte at +0x14C.
extern "C" unsigned long fn_8002CCDC(unsigned long** cur, long a, long b, long c);
extern "C" float fn_8002CE54(unsigned long** cur, long a, long b);
extern "C" void fn_8002CE84(void* dst, unsigned long** cur, long a, long b);
extern "C" void fn_8002CC1C(unsigned long** cur, long a, long b);
extern "C" signed char fn_8002C964(unsigned long** cur, long a, long b);
extern "C" unsigned long fn_80026B40();
extern "C" void fn_800312A4(void* obj, void* fn, long a, long b);
extern "C" void fn_80083024(void* a, void* b, unsigned long n, ...);
extern "C" void fn_8026EA58();
extern char lbl_8042CD48[];
extern char lbl_8054FFE8;

// K3D::SDW_pu32_LoadFromBuffer: reads a shadow instance record from the u32 stream at buf. The cursor is a local copy
// advanced by the fn_8002CC/CE helpers; the record version (first word) gates the optional fields. Returns the cursor
// after the record, or 0 when the version is above 10.
// NONMATCHING: 99% one instruction placement differs (logic verified)
unsigned long* K3D::SDW_pu32_LoadFromBuffer(K3D_ShadowInstance* inst, unsigned long* buf) {
    unsigned long* cur = buf;
    unsigned long n = fn_8002CCDC(&cur, 2, 0, 0);
    if (n > 0xA) {
        fn_80083024(lbl_8042CD48, &lbl_8054FFE8, n, 0xA);
        return 0;
    }
    if (n >= 1) {
        FLD(float, inst, 0x120) = fn_8002CE54(&cur, 2, 0);
        FLD(float, inst, 0x124) = fn_8002CE54(&cur, 2, 0);
        FLD(float, inst, 0x130) = fn_8002CE54(&cur, 2, 0);
        FLD(float, inst, 0x128) = fn_8002CE54(&cur, 2, 0);
        FLD(float, inst, 0x12C) = fn_8002CE54(&cur, 2, 0);
        if (n >= 5) {
            FLD(float, inst, 0x134) = fn_8002CE54(&cur, 2, 0);
        }
        unsigned long c = fn_8002CCDC(&cur, 2, 0, 0);
        FLD(unsigned long, inst, 0x118) = c;
        if (c == 0) {
            FLD(unsigned long, inst, 0x11C) = 0;
        } else {
            fn_800312A4((char*)inst + 0x11C, (void*)fn_8026EA58, 0, 0);
        }
        fn_8002CE84((char*)inst + 0x13C, &cur, 2, 0);
        if (n < 2) {
            fn_8002CC1C(&cur, 2, 0);
        }
        unsigned long flags = fn_8002CCDC(&cur, 2, 0, 0);
        FLD(unsigned long, inst, 0xD0) = flags;
        if (n < 6) {
            FLD(unsigned long, inst, 0xD0) = flags | 0x02000000;
        }
        if (n < 7) {
            FLD(unsigned long, inst, 0xD0) = FLD(unsigned long, inst, 0xD0) | 0x04000000;
        }
        if (n < 9) {
            FLD(unsigned long, inst, 0xD0) = FLD(unsigned long, inst, 0xD0) | 0x08000000;
        }
        if (n < 0xA) {
            FLD(unsigned long, inst, 0xD0) = FLD(unsigned long, inst, 0xD0) | 0x40000000;
        }
        if (n == 3 && fn_8002CCDC(&cur, 2, 0, 0) != 0) {
            FLD(unsigned long, inst, 0xD0) = FLD(unsigned long, inst, 0xD0) | 0x80000;
        }
        FLD(unsigned long, inst, 0x148) = fn_8002CCDC(&cur, 2, 0, 0);
        fn_8002CCDC(&cur, 2, 0, 0);
        FLD(unsigned long, inst, 0x138) = fn_80026B40();
        FLD(signed char, inst, 0x14C) = fn_8002C964(&cur, 2, 0);
        if (n < 8) {
            FLD(signed char, inst, 0x14C) = 0;
        }
    }
    return cur;
}
