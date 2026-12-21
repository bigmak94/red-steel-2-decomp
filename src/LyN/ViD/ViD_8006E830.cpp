// ViD engine core (LyN): TOOvector / TOOkdtree destructors and the kd-tree node walk, ViD_tt_View and VID_RayCastManager
// dtors, ViD::~ViD, ViD::b_Create, version info, mask DB and the stock load/resolve/reference helpers.
// Packet D0105, main.dol 8006E830-8006FAE4.
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

extern char lbl_804A807C[0x100];                 // engine heap
extern char* lbl_8054E178;                       // K3D render root
extern unsigned long lbl_8054DD80;               // value stored at K3D root +0xD3C
extern void* lbl_8054DD84;                       // universe for fn_80137B4C
extern void* lbl_8054DD94;                       // pool block (0x14)
extern void* lbl_8054DB38;
extern void* lbl_8054DB40;
extern void* lbl_8054DB48;
extern void* lbl_8054DB50;
extern void* lbl_8054DB58;
extern char gs_MeshReaperParams[0x58];
extern char lbl_80426638[0x44];                  // encoded version string (decoded by fn_8003C134)

struct LRP;
struct OBJ;
struct BIG;
struct VID_tt_MeshReaperParams_;

class TOOsarray { public: char pad[0x28]; void SetFastMode(unsigned long on); };
extern TOOsarray lbl_804B2904;

class SNF { public: static void InitStaticContents(); };
class TXT { public: static void OpenModule(); };

extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* fn_80040610(void* heap, void* p, unsigned long size, unsigned long align);
extern "C" void* fn_80285840(void* p);
extern "C" void fn_80079810(void* self, void* obj);
extern "C" void fn_8017C1E4();
extern "C" void* fn_801B0F9C();
extern "C" void fn_801217EC();
extern "C" void fn_80115D34();
extern "C" void fn_8011D398();
extern "C" void fn_8007A9A0(void* self);
extern "C" void fn_80075258(void* self);
extern "C" int fn_800ADFD8();
extern "C" void fn_801B66D0();
extern "C" void* __ct__3SUBFv(void* p);
extern "C" void fn_80071298(void* self);
extern "C" void fn_80020600();
extern "C" void fn_80024D50();
extern "C" void* fn_800829C0(void* self, unsigned long i);
extern "C" void fn_800829D0(void* self, void* v);
extern "C" void fn_80295754(void* p);
extern "C" void fn_80027064(void* p);
extern "C" void* fn_8038FAE0();
extern "C" void fn_8038D5F4(long a, long b, long c);
extern "C" void fn_8038D63C(long a, const char* s);
extern "C" void fn_80137B4C(void* mgr, void* big, unsigned long* out, unsigned long n, char* s);
extern "C" void fn_801AB64C(void* p);
extern "C" void fn_801ABCF0(void* p, long flag);
extern "C" void fn_80025044(void* p, long flag);
extern "C" void fn_802A26F0(void* self);
extern "C" void fn_802A2720(void* self, short flag);
extern "C" void fn_802A5A10(void* p);
extern "C" char* fn_8003C134(char* dst, const char* src);
extern "C" unsigned long fn_8002CD98(char** s, long kind, long a);
extern "C" float fn_8002CE54(char** s, long kind, long a);
extern "C" unsigned long fn_8002CCDC(char** s, long kind, long a, long b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" int atoi(const char* s);
extern "C" void srand(unsigned int seed);
extern "C" void __destroy_arr(void* p, void (*dtor)(void*, long), long size, long count);
extern "C" void __dt__3K3DFv(void* self, short flag);
extern "C" void __dt__11ViD_tt_ViewFv(void* self, long flag);
long CFG_GetKey(const char* name, unsigned long* out);
void LOA_ResolveKey(BIG* big, unsigned long* out, unsigned long a, char* s);
void MEM_M_PushExt(unsigned long n);
void MEM_M_PopExt();
void MTH_FirstInit();
int LOA_b_Init();
int SCR_b_Init();

// ---- TOOvector<T,U,N>: {data, count, max}. count/max are U (u16 for the OBJ* leaf vectors, u32 for Ul) ----
template <class T, class U, int N>
class TOOvector {
public:
    T* data;                                    // +0x00
    U count;                                    // +0x04
    U max;                                      // +0x08 (+0x06 for U = unsigned short)
    ~TOOvector() {
        if (max != 0) {
            if (count != 0) count = 0;
            data = (T*)fn_800404E8(lbl_804A807C, data, 0);
            max = 0;
        }
        data = 0;
    }
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void Destroy();
    int SetMaxSize(U n);
};

struct TOOkdTreeCell { unsigned long w[8]; };    // 0x20 bytes: 8 TOOkdNode slots
struct TOOkdNode { unsigned long w0; };          // leaf pointer | 3, or an inner-node word

// explicit specializations for the kd-tree cell vector and the LRP vectors (declared before any use)
template <> TOOvector<TOOkdTreeCell, unsigned long, 32>::~TOOvector();
template <> int TOOvector<TOOkdTreeCell, unsigned long, 32>::SetMaxSize(unsigned long n);
template <> TOOvector<LRP*, unsigned long, 0>::~TOOvector();
// (__dt__21TOOvector<P3OBJ,Ul,0> at 8006E768: specialization defined below, see the note there)

// ---- kd-tree over OBJ leaves: a cell vector (base at +0) ----
template <class T, class V, int N>
class TOOkdtree {
public:
    TOOvector<TOOkdTreeCell, unsigned long, 32> cells;     // +0x00 (destroyed as a member: flag -1)
    ~TOOkdtree();
    void DestroyTree();
    void DestroyNode(TOOkdNode* node);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

class VID_RayCastManager {                 // +0x00 kd-tree base (cell vector), +0x3f8 / +0x408 OBJ* vectors
public:
    ~VID_RayCastManager();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

class ViD_tt_View {
public:
    ViD_tt_View();
    ~ViD_tt_View();
    void operator delete(void* p) { fn_802A5A10(p); }
};

struct ViD_tt_Stock_ {
    unsigned long w00, w04, w08, w0c, w10;      // +0x00..0x10
    float f14, f18, f1c, f20, f24;              // +0x14..0x24
    unsigned long w28, w2c, w30, w34, w38;      // +0x28..0x38 (OBJ references)
    unsigned long w3c, w40, w44, w48, w4c;      // +0x3C..0x4C (only when w00 == 0xC0DEC0DE flag set)
    float f50[15];                              // +0x50..0x88
};

struct ViD_KdVec { void* data; unsigned long count; unsigned long max; };   // TOOvector<TOOkdTreeCell,Ul,32> layout

class ViD {
public:
    char pad0[0x6d28];
    ViD_KdVec kd;                               // +0x6d28 kd-tree cell vector (destroyed through ~VID_RayCastManager)
    ~ViD();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    int b_Create(unsigned long n);
    int b_CreateCamFXLists();
    void ReinitMeshReaperParams(VID_tt_MeshReaperParams_* p);
    void InitVersionInfo();
    void ReadMaskDB();
    static void ResetStock(ViD_tt_Stock_* s);
    static void* LoadStock(ViD_tt_Stock_* s, void* stream);
    static void ResolveStock(BIG* big, ViD_tt_Stock_* s, unsigned long a, char* name);
    static void ChangeReferenceStock(ViD_tt_Stock_* s, OBJ* oldObj, OBJ* newObj);
};

class K3D_S {
public:
    ~K3D_S();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// dtor thunk used as the element destructor for __destroy_arr (the call target is the same member dtor)
template <class T> void ViD_DtorThunk(void* p, long flag) { ((T*)p)->~T(); }

// explicit specialization: LRP* vectors call Destroy() out of line
template <> TOOvector<LRP*, unsigned long, 0>::~TOOvector() { Destroy(); }

// 8006E768 __dt__21TOOvector<P3OBJ,Ul,0>: the strong copy is in packet D0104 (ViD_8006D3F0.cpp); this TU emits its own weak copy (the dtor is
// defined in the class). Destroy() stays an out-of-line call to the D0104 definition.
template <> void TOOvector<OBJ*, unsigned long, 0>::Destroy();
template <> TOOvector<OBJ*, unsigned long, 0>::~TOOvector() { Destroy(); }

// ---- 8006E830 __dt__32TOOvector<13TOOkdTreeCell,Ul,32>: cell vector dtor = SetMaxSize(0), data = 0 ----
template <> TOOvector<TOOkdTreeCell, unsigned long, 32>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

// ---- 8006E894 SetMaxSize (cell vector, 32-byte elements, 0x20-aligned realloc) ----
template <> int TOOvector<TOOkdTreeCell, unsigned long, 32>::SetMaxSize(unsigned long n) {
    if (n != max) {
        if (count > n) count = n;
        TOOkdTreeCell* p = (TOOkdTreeCell*)fn_80040610(lbl_804A807C, data, n << 5, 0x20);
        if (n != 0 && p == 0) return 0;
        data = p;
        max = n;
    }
    return 1;
}

// ---- 8006E918 TOO_VecSet(MTH_tt_Vector3*, float) ----
void TOO_VecSet(MTH_tt_Vector3* v, float f) {
    register float a = f;
    register MTH_tt_Vector3* p = v;
    asm {
        ps_merge00 f0, a, a
        stfs a, 8(p)
        psq_st f0, 0(p), 0, 0
    }
}

// ---- 8006E928 __dt__34TOOkdtree<3OBJ,14MTH_tt_Vector3,0>: DestroyTree, then the base dtor ----
template <class T, class V, int N>
TOOkdtree<T, V, N>::~TOOkdtree() {
    DestroyTree();
}

// ---- 8006E98C DestroyTree ----
template <class T, class V, int N>
void TOOkdtree<T, V, N>::DestroyTree() {
    if (cells.count != 0) {
        DestroyNode((TOOkdNode*)cells.data);
        cells.SetMaxSize(0);
        cells.data = 0;
    }
}

// cell index (24 bits) and node slot k (8 bits) packed in one word
struct DN_Packed { unsigned long cell : 24; unsigned long k : 8; };

// ---- 8006E9DC DestroyNode: leaf (tag 3) frees a TOOvector<OBJ*,Us,0>; inner nodes recurse into the cell array ----
// NONMATCHING: 97.5% registers only: the packed cell/slot word and the 4*k temp swap r3/r5 (the signed /32 is the asm's srawi+addze)
template <class T, class V, int N>
void TOOkdtree<T, V, N>::DestroyNode(TOOkdNode* node) {
    unsigned long w = node->w0;
    if ((w & 3) == 3) {
        TOOvector<T*, unsigned short, 0>* leaf = (TOOvector<T*, unsigned short, 0>*)(w & ~3UL);
        if (leaf != 0) {
            leaf->~TOOvector();
            fn_800403C4(lbl_804A807C, leaf);
        }
        return;
    }
    DN_Packed pk;
    unsigned long k = ((unsigned long)node >> 2) & 7;
    long cell = ((long)((char*)node - 4 * k - (char*)cells.data)) / 32;
    pk.cell = cell;
    pk.k = k;
    unsigned long kk = pk.k;
    TOOkdNode* a;
    TOOkdNode* b;
    if (kk < 3) {
        a = (TOOkdNode*)((char*)node + 4 * (kk + 1));
        b = (TOOkdNode*)((char*)a + 4);
    } else {
        unsigned long ci = pk.cell;
        TOOkdTreeCell* c = (TOOkdTreeCell*)((char*)cells.data + (ci << 5));
        unsigned long W = c->w[7];
        unsigned long m = W & 0xF;
        unsigned long base = (W & ~0xFUL) >> 4;
        unsigned long mask = (1UL << (kk - 3)) - 1;
        unsigned long x = m & mask;
        unsigned long t = x - ((x & 0xA) >> 1);
        unsigned long cnt = (t & 3) + ((t >> 2) & 3);
        unsigned long idx = base + (cnt << 1);
        a = (TOOkdNode*)((char*)cells.data + (idx << 5));
        b = (TOOkdNode*)((char*)cells.data + ((idx + 1) << 5));
    }
    DestroyNode(a);
    DestroyNode(b);
}

// ---- 8006EBF4 Destroy__21TOOvector<P3LRP,Ul,0> ----
template <class T, class U, int N>
void TOOvector<T, U, N>::Destroy() {
    if (max != 0) {
        if (count != 0) count = 0;
        data = (T*)fn_800404E8(lbl_804A807C, data, 0);
        max = 0;
    }
    data = 0;
}

// ---- 8006EC64 __dt__18VID_RayCastManagerFv ----
VID_RayCastManager::~VID_RayCastManager() {
    ((TOOvector<OBJ*, unsigned long, 0>*)((char*)this + 0x408))->~TOOvector();
    ((TOOvector<OBJ*, unsigned long, 0>*)((char*)this + 0x3f8))->~TOOvector();
    ((TOOkdtree<OBJ, MTH_tt_Vector3, 0>*)this)->~TOOkdtree();
}

// ---- 8006ECDC __ct__11ViD_tt_ViewFv / 8006ED0C __dt__11ViD_tt_ViewFv ----
ViD_tt_View::ViD_tt_View() {
    fn_802A26F0(this);
}

ViD_tt_View::~ViD_tt_View() {
    fn_802A2720(this, -1);
}

// ---- 8006ED60 __dt__3ViDFv: member arrays and objects destroyed in reverse declaration order ----
// NONMATCHING: 99.9% element dtor of the OBJ* leaf vector is passed as ViD_DtorThunk (the target passes the TOOvector<OBJ*,Ul,0> dtor symbol;
// a destructor address cannot be taken in C++, and a real array member / wrapper class changes the instruction order); logic verified
ViD::~ViD() {
    __destroy_arr((char*)this + 0x77b4, __dt__11ViD_tt_ViewFv, 0xa4, 5);
    ((VID_RayCastManager*)((char*)this + 0x6d28))->~VID_RayCastManager();
    __destroy_arr((char*)this + 0x4c54, &ViD_DtorThunk<TOOvector<OBJ*, unsigned long, 0> >, 0xc, 0x10);
    fn_80025044((char*)this + 0x4c40, -1);
    fn_80025044((char*)this + 0x4c2c, -1);
    fn_80025044((char*)this + 0x4c18, -1);
    fn_80025044((char*)this + 0x4c04, -1);
    ((TOOvector<LRP*, unsigned long, 0>*)((char*)this + 0x4be4))->~TOOvector();
    __destroy_arr((char*)this + 0x46e4, fn_80025044, 0x14, 0x40);
    __destroy_arr((char*)this + 0x41e4, fn_80025044, 0x14, 0x40);
    fn_80025044((char*)this + 0x41d0, -1);
    fn_80025044((char*)this + 0x41b0, -1);
    fn_80025044((char*)this + 0x419c, -1);
    fn_80025044((char*)this + 0x4188, -1);
    fn_80025044((char*)this + 0x4174, -1);
    fn_80025044((char*)this + 0x4160, -1);
    fn_80025044((char*)this + 0x414c, -1);
    fn_80025044((char*)this + 0x4138, -1);
    fn_80025044((char*)this + 0x4124, -1);
    fn_80025044((char*)this + 0x4110, -1);
    fn_80025044((char*)this + 0x40f8, -1);
    fn_80025044((char*)this + 0x40e4, -1);
    fn_80025044((char*)this + 0x40d0, -1);
    fn_80025044((char*)this + 0x40bc, -1);
    fn_801ABCF0((char*)this + 0x4074, -1);
}

// dummy vtable classes: slot N sits at 8 + 4*N
struct ViD_VT9 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
                 virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); };
struct ViD_VT4 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); };
struct ViD_Pad10 { char pad[0x10]; };
struct ViD_VT1 : ViD_Pad10 { virtual void f0(); virtual void f1(); };   // vptr at +0x10

// heap flags word of the engine heap, read from the heap descriptor (+0x24)
static inline unsigned long ViD_HeapFlags(void* hd) {
    return *(unsigned long*)((char*)hd + 0x24);
}

// ---- 8006EF0C ViD::b_Create(unsigned long) ----
int ViD::b_Create(unsigned long n) {
    TOOkdNode* cell;
    void* q;
    unsigned long i;
    void* hd;
    MEM_M_PushExt(1);
    hd = fn_80007368(lbl_804A807C);
    void* p = fn_800400DC(lbl_804A807C, 0xe4, ViD_HeapFlags(hd));
    if (p) p = fn_80285840(p);
    *(void**)((char*)this + 0x40ac) = p;
    MEM_M_PopExt();
    fn_80079810(this, *(void**)((char*)this + 0x40ac));
    *(unsigned long*)((char*)*(void**)((char*)this + 0x40ac) + 4) = 0;
    srand(0);

    MEM_M_PushExt(1);
    {
        void* hd = fn_80007368(lbl_804A807C);
        void* q = fn_800400DC(lbl_804A807C, 0x14, ViD_HeapFlags(hd));
        if (q) {
            *(unsigned long*)((char*)q + 0) = 0;
            *(unsigned long*)((char*)q + 4) = 0;
            *(unsigned long*)((char*)q + 8) = 0;
            *(unsigned long*)((char*)q + 0xc) = 0x32;
            *(unsigned long*)((char*)q + 0x10) = 0x10;
        }
        lbl_8054DD94 = q;
    }
    {
        void* hd = fn_80007368(lbl_804A807C);
        void* q = fn_800400DC(lbl_804A807C, 0x14, ViD_HeapFlags(hd));
        if (q) {
            *(unsigned long*)((char*)q + 0) = 0;
            *(unsigned long*)((char*)q + 4) = 0;
            *(unsigned long*)((char*)q + 8) = 0;
            *(unsigned long*)((char*)q + 0xc) = 0x20;
            *(unsigned long*)((char*)q + 0x10) = 0x10;
        }
        lbl_8054DB38 = q;
    }
    {
        void* hd = fn_80007368(lbl_804A807C);
        void* q = fn_800400DC(lbl_804A807C, 0x14, ViD_HeapFlags(hd));
        if (q) {
            *(unsigned long*)((char*)q + 0) = 0;
            *(unsigned long*)((char*)q + 4) = 0;
            *(unsigned long*)((char*)q + 8) = 0;
            *(unsigned long*)((char*)q + 0xc) = 8;
            *(unsigned long*)((char*)q + 0x10) = 0x10;
        }
        lbl_8054DB40 = q;
    }
    {
        void* hd = fn_80007368(lbl_804A807C);
        void* q = fn_800400DC(lbl_804A807C, 0x14, ViD_HeapFlags(hd));
        if (q) {
            *(unsigned long*)((char*)q + 0) = 0;
            *(unsigned long*)((char*)q + 4) = 0;
            *(unsigned long*)((char*)q + 8) = 0;
            *(unsigned long*)((char*)q + 0xc) = 0x20;
            *(unsigned long*)((char*)q + 0x10) = 0x10;
        }
        lbl_8054DB48 = q;
    }
    {
        void* hd = fn_80007368(lbl_804A807C);
        void* q = fn_800400DC(lbl_804A807C, 0x14, ViD_HeapFlags(hd));
        if (q) {
            *(unsigned long*)((char*)q + 0) = 0;
            *(unsigned long*)((char*)q + 4) = 0;
            *(unsigned long*)((char*)q + 8) = 0;
            *(unsigned long*)((char*)q + 0xc) = 8;
            *(unsigned long*)((char*)q + 0x10) = 0x10;
        }
        lbl_8054DB50 = q;
    }
    {
        void* hd = fn_80007368(lbl_804A807C);
        void* q = fn_800400DC(lbl_804A807C, 0x14, ViD_HeapFlags(hd));
        if (q) {
            *(unsigned long*)((char*)q + 0) = 0;
            *(unsigned long*)((char*)q + 4) = 0;
            *(unsigned long*)((char*)q + 8) = 0;
            *(unsigned long*)((char*)q + 0xc) = 8;
            *(unsigned long*)((char*)q + 0x10) = 0x10;
        }
        lbl_8054DB58 = q;
    }
    MEM_M_PopExt();
    MTH_FirstInit();

    MEM_M_PushExt(1);
    {
        void* hd = fn_80007368(lbl_804A807C);
        void* q = fn_800400DC(lbl_804A807C, 0x1B2E0, ViD_HeapFlags(hd));
        if (q) fn_80295754(q);
    }
    MEM_M_PopExt();

    for (i = 0; i < 5; i++) {
        fn_800829D0(this, fn_800829C0(this, i));
    }
    fn_80024D50();
    if (!LOA_b_Init()) return 0;
    if (!SCR_b_Init()) return 0;
    fn_80020600();

    ((TOOvector<TOOkdTreeCell, unsigned long, 32>*)&kd)->SetMaxSize(0x10);
    if (kd.max < 1) {
        ((TOOvector<TOOkdTreeCell, unsigned long, 32>*)&kd)->SetMaxSize(1);
    }
    kd.count = 1;
    ((TOOkdTreeCell*)kd.data)->w[7] = 0;
    cell = (TOOkdNode*)kd.data;
    hd = fn_80007368(lbl_804A807C);
    q = fn_800400DC(lbl_804A807C, 8, ViD_HeapFlags(hd));
    if (q) {
        *(unsigned long*)q = 0;
        *(unsigned short*)((char*)q + 4) = 0;
        *(unsigned short*)((char*)q + 6) = 0;
    }
    cell->w0 = (unsigned long)q + 3;
    *(unsigned long*)((char*)this + 0x6d34) = 0;
    ReinitMeshReaperParams((VID_tt_MeshReaperParams_*)gs_MeshReaperParams);

    MEM_M_PushExt(1);
    fn_8017C1E4();
    {
        ((ViD_VT1*)fn_801B0F9C())->f1();
    }
    lbl_804B2904.SetFastMode(1);
    fn_8007A9A0(this);
    fn_801217EC();
    fn_80115D34();
    fn_8011D398();
    fn_80075258(this);
    if (!fn_800ADFD8()) return 0;
    SNF::InitStaticContents();
    fn_801B66D0();
    lbl_804B2904.SetFastMode(0);
    TXT::OpenModule();
    {
        void* hd = fn_80007368(lbl_804A807C);
        void* s = fn_800400DC(lbl_804A807C, 0x34, ViD_HeapFlags(hd));
        if (s) s = __ct__3SUBFv(s);
        *(void**)((char*)this + 0x9cc0) = s;
    }
    MEM_M_PopExt();
    fn_80071298(this);
    *(unsigned long*)((char*)this + 0x410c) = 0x40d1;
    if (!b_CreateCamFXLists()) return 0;
    {
        ((ViD_VT9*)this)->f9();
    }
    return 1;
}

// ---- 8006F374 unnamed vector SetMaxSize for 4-byte elements (aligned realloc, align 0x10) ----
struct ViD_VecF4 { void* data; unsigned long count; unsigned long max; };
extern "C" int fn_8006F374(ViD_VecF4* v, unsigned long n) {
    if (n != v->max) {
        if (v->count > n) v->count = n;
        void* p = fn_80040610(lbl_804A807C, v->data, n * 4, 0x10);
        if (n != 0 && p == 0) return 0;
        v->data = p;
        v->max = n;
    }
    return 1;
}

// ---- 8006F3F8 unnamed: K3D root update, then a virtual call on the fn_8038FAE0 object, then 2 calls ----
extern "C" void fn_8006F3F8(void* unused, void* p) {
    fn_80027064(p);
    *(unsigned long*)((char*)lbl_8054E178 + 0xd3c) = lbl_8054DD80;
    ((ViD_VT4*)fn_8038FAE0())->f4();
    fn_8038D5F4(3, 0, 1000);
    fn_8038D63C(3, "Logos/Splash/Tips_icn_load.tpl");
}

// ---- 8006F45C unnamed (empty) ----
extern "C" void fn_8006F45C() {
}

// ---- 8006F460 __dt__5K3D_SFv ----
K3D_S::~K3D_S() {
    __dt__3K3DFv(this, 0);
}

// ---- 8006F4BC ViD::InitVersionInfo() ----
void ViD::InitVersionInfo() {
    char buf[0x80];
    fn_8003C134(buf, lbl_80426638);
    memcpy((char*)this + 0x9cb0, buf + 8, 3);
    *((unsigned char*)this + 0x9cb3) = 0;
    char* s = buf + 0xc;
    for (int i = 0; i < 4; i++) {
        char* p = s;
        while (*p != '.') p++;
        *p = 0;
        unsigned long v = atoi(s);
        s = p + 1;
        switch (i) {
        case 0:
            *(unsigned long*)((char*)this + 0x9c1c) = v;
            break;
        case 1:
            *(unsigned long*)((char*)this + 0x9c20) = v;
            break;
        case 2: {
            unsigned short hi = (unsigned short)(v >> 16);
            unsigned char b1 = (unsigned char)((v >> 8) & 0xff);
            unsigned char b0 = (unsigned char)(v & 0xff);
            *(unsigned short*)((char*)this + 0x9c24) = hi;
            *((unsigned char*)this + 0x9c26) = b1;
            *((unsigned char*)this + 0x9c27) = b0;
            break;
        }
        case 3:
            *(unsigned long*)((char*)this + 0x9c28) = v;
            break;
        }
    }
    *((unsigned char*)this + 0x9c2c) = 0;
    *(unsigned long*)((char*)this + 0x9cac) = 0;
}

// ---- 8006F5C8 unnamed (empty) ----
extern "C" void fn_8006F5C8() {
}

// ---- 8006F5CC ViD::ReadMaskDB() ----
struct ViD_MaskDBView { char pad[0x4074]; long maskOn; };
void ViD::ReadMaskDB() {
    unsigned long out;
    long ok = CFG_GetKey("VID_LdMaskDB", &out);
    ((ViD_MaskDBView*)this)->maskOn = ok & -(long)(out != 0);
    fn_801AB64C((char*)this + 0x4074);
}

// ---- 8006F620 ViD::ResetStock(ViD_tt_Stock_*) ----
void ViD::ResetStock(ViD_tt_Stock_* s) {
    memset(s, 0, 0x8c);
}

// ---- 8006F62C ViD::LoadStock(ViD_tt_Stock_*, void* stream): versioned stream read ----
void* ViD::LoadStock(ViD_tt_Stock_* st, void* stream) {
    char* s = (char*)stream;
    unsigned long flag = 0;
    st->w00 = fn_8002CD98(&s, 2, 0);
    if (st->w00 == 0xC0DEC0DE) {
        flag = fn_8002CD98(&s, 2, 0);
        st->w00 = fn_8002CD98(&s, 2, 0);
    }
    st->w04 = fn_8002CD98(&s, 2, 0);
    st->w08 = fn_8002CD98(&s, 2, 0);
    st->w0c = fn_8002CD98(&s, 2, 0);
    st->w10 = fn_8002CD98(&s, 2, 0);
    st->f14 = fn_8002CE54(&s, 2, 0);
    st->f18 = fn_8002CE54(&s, 2, 0);
    st->f1c = fn_8002CE54(&s, 2, 0);
    st->f20 = fn_8002CE54(&s, 2, 0);
    st->f24 = fn_8002CE54(&s, 2, 0);
    st->w28 = fn_8002CCDC(&s, 2, 0, 0);
    st->w2c = fn_8002CCDC(&s, 2, 0, 0);
    st->w30 = fn_8002CCDC(&s, 2, 0, 0);
    st->w34 = fn_8002CCDC(&s, 2, 0, 0);
    st->w38 = fn_8002CCDC(&s, 2, 0, 0);
    if (flag != 0) {
        st->w3c = fn_8002CCDC(&s, 2, 0, 0);
        st->w40 = fn_8002CCDC(&s, 2, 0, 0);
        st->w44 = fn_8002CCDC(&s, 2, 0, 0);
        st->w48 = fn_8002CCDC(&s, 2, 0, 0);
        st->w4c = fn_8002CCDC(&s, 2, 0, 0);
    }
    st->f50[0] = fn_8002CE54(&s, 2, 0);
    st->f50[1] = fn_8002CE54(&s, 2, 0);
    st->f50[2] = fn_8002CE54(&s, 2, 0);
    st->f50[3] = fn_8002CE54(&s, 2, 0);
    st->f50[4] = fn_8002CE54(&s, 2, 0);
    st->f50[5] = fn_8002CE54(&s, 2, 0);
    st->f50[6] = fn_8002CE54(&s, 2, 0);
    st->f50[7] = fn_8002CE54(&s, 2, 0);
    st->f50[8] = fn_8002CE54(&s, 2, 0);
    st->f50[9] = fn_8002CE54(&s, 2, 0);
    st->f50[10] = fn_8002CE54(&s, 2, 0);
    st->f50[11] = fn_8002CE54(&s, 2, 0);
    st->f50[12] = fn_8002CE54(&s, 2, 0);
    st->f50[13] = fn_8002CE54(&s, 2, 0);
    st->f50[14] = fn_8002CE54(&s, 2, 0);
    return s;
}

// ---- 8006F980 ViD::ResolveStock(BIG*, ViD_tt_Stock_*, unsigned long, char*) ----
void ViD::ResolveStock(BIG* big, ViD_tt_Stock_* st, unsigned long a, char* name) {
    fn_80137B4C(lbl_8054DD84, big, (unsigned long*)&st->w28, a, name);
    fn_80137B4C(lbl_8054DD84, big, (unsigned long*)&st->w2c, a, name);
    fn_80137B4C(lbl_8054DD84, big, (unsigned long*)&st->w30, a, name);
    fn_80137B4C(lbl_8054DD84, big, (unsigned long*)&st->w34, a, name);
    fn_80137B4C(lbl_8054DD84, big, (unsigned long*)&st->w38, a, name);
    LOA_ResolveKey(big, &st->w3c, a, name);
    LOA_ResolveKey(big, &st->w40, a, name);
    LOA_ResolveKey(big, &st->w44, a, name);
    LOA_ResolveKey(big, &st->w48, a, name);
    LOA_ResolveKey(big, &st->w4c, a, name);
}

// ---- 8006FA90 ViD::ChangeReferenceStock(ViD_tt_Stock_*, OBJ*, OBJ*) ----
void ViD::ChangeReferenceStock(ViD_tt_Stock_* st, OBJ* oldObj, OBJ* newObj) {
    if (st->w28 == (unsigned long)oldObj) st->w28 = (unsigned long)newObj;
    if (st->w2c == (unsigned long)oldObj) st->w2c = (unsigned long)newObj;
    if (st->w30 == (unsigned long)oldObj) st->w30 = (unsigned long)newObj;
    if (st->w34 == (unsigned long)oldObj) st->w34 = (unsigned long)newObj;
    if (st->w38 == (unsigned long)oldObj) st->w38 = (unsigned long)newObj;
}
