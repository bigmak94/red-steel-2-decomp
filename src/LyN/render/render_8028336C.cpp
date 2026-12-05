// Render state and render list functions, 0x8028336C-0x8028443C (part of the render TU).
// Render state record (K3D_RenderContext): color buffer pointers at +0x00 (index*4), buffer count at +0x11,
// state count at +0x30, flags (u16) at +0x32, 0x10-byte records at +0x34, matrices at +0x74 / +0xB4 / +0xF4.
// K3D (lbl_8054E178) is the global render object (K3D_S, virtual slots modelled as vfN fillers).
// Render list (0x14 bytes): vtable at +0, TOOvector of GraphicInstance* at +4, index at +0x10.
// Sorted list (0x394 bytes): float at +0x14, plane table of 0x2c-byte entries at +0 (index*0x2c), output base at +0x390.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];              // K3D heap manager (see render_80229E98.cpp)
extern long lbl_8054DD1C;                     // GX-side state word
struct K3D_S;
extern K3D_S* lbl_8054E178;                   // K3D render object
extern "C" void fn_800403C4(void* heap, void* p);                                  // free
extern "C" void fn_80282494(void* dst, const void* src);                          // matrix copy
extern "C" void fn_800679AC(long state, void* p, unsigned long mask);
extern "C" void fn_80068264(void* base, unsigned long idx, unsigned long v, unsigned int a, unsigned int b);
extern "C" void fn_800682B0(void* base, void* rect);                              // scissor rect
extern "C" void* fn_80007368(void* heap);                                          // K3D heap stack
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long top);  // heap alloc (size, current tag)
extern "C" void fn_80216AAC(void* vec, unsigned long n);                           // GraphicInstance vector: set count
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);


struct K3D_GraphicInstance;
struct K3D_VisualInstance;

template <class T, class U, int N>
struct TOOvector {
    T* data;                      // +0
    unsigned long count;          // +4
    unsigned long maxSize;        // +8
    ~TOOvector();
    int SetMaxSize(U n);
    int b_CheckSize();
    long x_Add(const T& v);
    void RemoveAt(U index);
};

struct K3D_RenderContext {
    void SetScissor(unsigned int x0, unsigned int y0, unsigned int x1, unsigned int y1);
    void SetProj(const MTH_tt_Matrix44& a, const MTH_tt_Matrix44& b);
    void SetView(const MTH_tt_Matrix44& m);
};

// K3D render root (lbl_8054E178). Virtual slot at byte offset 8 + 4*index: 0x3C = vf13 (end of state setup),
// 0x94 = vf35 (bind state record i), 0x98 = vf36 (enable mask of state records), 0xB0 = vf42 (bind color buffer).
struct K3D_S {
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18();
    virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28();
    virtual void vf29(); virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34();
    virtual void vf35(unsigned long i, void* rec);
    virtual void vf36(unsigned long mask);
    virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40(); virtual void vf41();
    virtual void vf42(unsigned long i, unsigned long a, void* buf);
    void SetProjMatrix(const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
    void SetViewMatrix(MTH_tt_Matrix44* m);
};

struct K3D {
    void RLS_Alloc(unsigned char n, unsigned long flag);
};

// Engine allocator base: array new/delete go through the K3D heap (lbl_804A807C) with the heap stack's current
// tag (+0x24 of fn_80007368's record); operator delete[] is out of line (0x801C99D0).
struct MEM_Allocator_S {
    static void* operator new[](unsigned long size) {
        return fn_800400DC(lbl_804A807C, size, *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
    }
    static void operator delete[](void* p);
};

struct K3D_RenderList : MEM_Allocator_S {
    virtual void vf04();                                      // slot 0x08: destructor
    virtual int b_Create(unsigned long n);                    // slot 0x0C
    virtual void vf0c();                                      // slot 0x10: Sort
    TOOvector<K3D_GraphicInstance*, unsigned long, 0> inst;   // +0x04
    long idx10;                                               // +0x10
    K3D_RenderList();
    ~K3D_RenderList();
    void Destroy();
    void Remove(K3D_GraphicInstance* gi);
    void AddSorted(K3D_VisualInstance* vi);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct K3D_RenderList_Sorted : K3D_RenderList {
    struct ObjectInfo {
        MTH_tt_Vector3 pos;          // +0x00 (the first three words are read as a vector)
        float key;                   // +0x0C
        K3D_GraphicInstance* inst;   // +0x10
        ObjectInfo& operator=(const ObjectInfo& o);
    };
    float f14;                       // +0x14
    unsigned long u18;               // +0x18
    char pad1c[0x38c - 0x1c];
    unsigned short s38c;             // +0x38C
    unsigned short s38e;             // +0x38E
    K3D_GraphicInstance** base390;   // +0x390: output base of the sorting pass
    K3D_RenderList_Sorted();
    void AddSortingPlanes(unsigned short idx, K3D_GraphicInstance**& out);
    void SortInfosFromPlane(unsigned short idx, ObjectInfo* lo, ObjectInfo* hi, K3D_GraphicInstance**& out);
    ObjectInfo* po_PartitionInfos(ObjectInfo* lo, ObjectInfo* hi);
    void QuickSortInfos(ObjectInfo* lo, ObjectInfo* hi);
};

struct K3D_RenderList_FrontToBack : K3D_RenderList_Sorted {
    K3D_RenderList_FrontToBack();
    ~K3D_RenderList_FrontToBack();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct K3D_RenderList_BackToFront : K3D_RenderList_Sorted {
    K3D_RenderList_BackToFront();
    ~K3D_RenderList_BackToFront();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// Scissor rectangle as four halfwords (x0, y0, width, height) at the context's +0x10.
void K3D_RenderContext::SetScissor(unsigned int x0, unsigned int y0, unsigned int x1, unsigned int y1) {
    unsigned short r[4];
    r[0] = (unsigned short)x0;
    r[1] = (unsigned short)y0;
    r[2] = (unsigned short)(x1 - x0);
    r[3] = (unsigned short)(y1 - y0);
    fn_800682B0((char*)this + 0x10, r);
}

// Stores a color buffer at slot idx of the context and updates the state at +0x10.
// (R4: K3D_RenderContext::SetColorBuffer(idx, tex, a, b)). The state call receives a third argument that is
// always 0 (`tex ? 0 : x*0`: the target computes it with a subfic/subfe/andc mask that the compiler only folds
// late) and forwards a, b untouched in r6/r7; fn_80068264 itself only uses base and idx (count = max(idx+1)).
extern "C" void fn_802833BC(char* self, unsigned long idx, void* tex, unsigned int a, unsigned int b) {
    *(void**)(self + idx * 4) = tex;
    fn_80068264(self + 0x10, idx, tex ? 0 : a * 0, a, b);
}

// Makes the render context active: copies its state to the K3D object and pushes its buffers and matrices.
// Bit 2 of the state byte at +0x10 mirrors flag 0x10 of +0x32; flag != 0 passes mask 0x103 to the GX-side state.
extern "C" void fn_802833DC(void* selfv, unsigned long flag) {
    char* self = (char*)selfv;
    unsigned short f = *(unsigned short*)(self + 0x32);
    if (f & 8) return;
    char* p = *(char**)(self + 0x00);
    *(unsigned short*)(self + 0x32) = (unsigned short)(f | 8);
    if (p != 0) {
        *(unsigned long*)((char*)lbl_8054E178 + 0x888) = *(unsigned short*)(p + 0x8);
        *(unsigned long*)((char*)lbl_8054E178 + 0x88c) = *(unsigned short*)(*(char**)(self + 0x00) + 0xa);
    }
    unsigned long b = (*(unsigned short*)(self + 0x32) & 0x10) != 0;
    *(unsigned char*)(self + 0x10) = (unsigned char)((b ? 4 : 0) | (*(unsigned char*)(self + 0x10) & ~(b ? 0 : 4)));
    fn_800679AC(lbl_8054DD1C, self + 0x10, flag ? 0x103 : 0);
    unsigned char n = *(unsigned char*)(self + 0x30);
    lbl_8054E178->vf36((1u << n) - 1);
    struct StateRec { char d[0x10]; };                     // 0x10-byte state records at +0x34
    unsigned long cnt = *(unsigned char*)(self + 0x30);
    StateRec* recs = (StateRec*)(self + 0x34);
    for (unsigned long i = 0; i < cnt; i++) {
        lbl_8054E178->vf35(i, &recs[i]);
    }
    if (*(unsigned short*)(self + 0x32) & 1) {
        lbl_8054E178->SetProjMatrix((const MTH_tt_Matrix44*)(self + 0x74), (const MTH_tt_Matrix44*)(self + 0xB4));
    }
    if (*(unsigned short*)(self + 0x32) & 2) {
        lbl_8054E178->SetViewMatrix((MTH_tt_Matrix44*)(self + 0xF4));
    }
    lbl_8054E178->vf13();
}

// Re-applies the matrices of a render context (flag 1 = projection, 2 = view) and runs the K3D end hook.
extern "C" void fn_80283554(void* selfv) {
    char* self = (char*)selfv;
    if (*(unsigned short*)(self + 0x32) & 1) {
        lbl_8054E178->SetProjMatrix((const MTH_tt_Matrix44*)(self + 0x74), (const MTH_tt_Matrix44*)(self + 0xB4));
    }
    if (*(unsigned short*)(self + 0x32) & 2) {
        lbl_8054E178->SetViewMatrix((MTH_tt_Matrix44*)(self + 0xF4));
    }
    lbl_8054E178->vf13();
}

// Clears the active bit (0x8) of a render context and unbinds its color buffers from the K3D object.
extern "C" void fn_802835CC(void* selfv) {
    char* self = (char*)selfv;
    unsigned short f = *(unsigned short*)(self + 0x32);
    if (f & 8) {
        *(unsigned short*)(self + 0x32) = (unsigned short)(f & ~8);
        unsigned long n = *(unsigned char*)(self + 0x11);
        for (unsigned long i = 0; i < n; i++) {
            lbl_8054E178->vf42(i, 0, *(void**)(self + i * 4));
        }
    }
}

// Projection (+0x74) and second (+0xB4) matrices of a context; sets the projection flag.
void K3D_RenderContext::SetProj(const MTH_tt_Matrix44& a, const MTH_tt_Matrix44& b) {
    char* self = (char*)this;
    *(unsigned short*)(self + 0x32) = (unsigned short)(*(unsigned short*)(self + 0x32) | 1);
    fn_80282494(self + 0x74, &a);
    fn_80282494(self + 0xB4, &b);
}

// View matrix (+0xF4) of a context; sets the view flag.
void K3D_RenderContext::SetView(const MTH_tt_Matrix44& m) {
    char* self = (char*)this;
    *(unsigned short*)(self + 0x32) = (unsigned short)(*(unsigned short*)(self + 0x32) | 2);
    fn_80282494(self + 0xF4, &m);
}

// Renders the entries of a render list (count at +8, entry pointers at +4) through the object at +0x104.
// Filter at +0x104 (vf1 = slot 0xC: accept entry?) and per-entry visual at +0xBC (vf16 = slot 0x48: render).
struct RLS_Filter { virtual void vf0(); virtual long vf1(void* e); };
struct RLS_Visual {
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(void* e);
};
extern "C" void fn_802836B0(void* selfv, K3D_RenderList* list) {   // R4: K3D::RLS_Render(K3D_RenderList*)
    unsigned long count = list->inst.count;
    char* e;                                  // K3D_GraphicInstance (visual at +0xBC)
    unsigned long i;
    for (i = 0; i < count; i++) {
        e = (char*)list->inst.data[i];
        if (*(void**)(e + 0xbc) != 0) {
            if ((*(RLS_Filter**)((char*)selfv + 0x104))->vf1(e) != 0) {
                (*(RLS_Visual**)(e + 0xbc))->vf16(e);
            }
        }
    }
}

// Clears one entry of a render list array: its SetMaxSize(0) and data pointer.
inline void RLS_ClearEntry(K3D_RenderList* e) {
    e->inst.SetMaxSize(0);
    e->inst.data = 0;
}

// Sets up the render list pools of the K3D object for n entries (flag: the second mode bit).
void K3D::RLS_Alloc(unsigned char n, unsigned long flag) {
    char* self = (char*)this;
    char* st = (char*)fn_80007368(lbl_804A807C);
    *(unsigned long*)(st + 0x24) = 1;
    unsigned long c = *(unsigned long*)(st + 0x20) + 1;
    *(unsigned long*)(st + 0x20) = c;
    *(unsigned long*)(st + c * 4) = 1;

    if (*(unsigned char*)(self + 0xd24) != 0) {
        for (int i = 0; i < *(unsigned char*)(self + 0xd24); i++) {
            RLS_ClearEntry(&(*(K3D_RenderList_FrontToBack**)(self + 0x8f4))[i]);
            RLS_ClearEntry(&(*(K3D_RenderList_BackToFront**)(self + 0xc8c))[i]);
            RLS_ClearEntry(&(*(K3D_RenderList_BackToFront**)(self + 0xcc8))[i]);
            RLS_ClearEntry(&(*(K3D_RenderList**)(self + 0xcb0))[i]);
            RLS_ClearEntry(&(*(K3D_RenderList**)(self + 0xcac))[i]);
            RLS_ClearEntry(&(*(K3D_RenderList**)(self + 0xca8))[i]);
            RLS_ClearEntry(&(*(K3D_RenderList**)(self + 0xca4))[i]);
            RLS_ClearEntry(&(*(K3D_RenderList_BackToFront**)(self + 0xce0))[i]);
        }
        delete[] *(K3D_RenderList_FrontToBack**)(self + 0x8f4);
        delete[] *(K3D_RenderList_BackToFront**)(self + 0xc8c);
        delete[] *(K3D_RenderList**)(self + 0xca4);
        delete[] *(K3D_RenderList**)(self + 0xca8);
        delete[] *(K3D_RenderList**)(self + 0xcb0);
        delete[] *(K3D_RenderList**)(self + 0xcac);
        delete[] *(K3D_RenderList_BackToFront**)(self + 0xcc8);
        delete[] *(K3D_RenderList_BackToFront**)(self + 0xce0);
    }
    *(unsigned char*)(self + 0xd24) = n;

    *(K3D_RenderList_FrontToBack**)(self + 0x8f4) = new K3D_RenderList_FrontToBack[n];
    *(K3D_RenderList_BackToFront**)(self + 0xc8c) = new K3D_RenderList_BackToFront[n];
    *(K3D_RenderList**)(self + 0xca4) = new K3D_RenderList[n];
    *(K3D_RenderList**)(self + 0xcac) = new K3D_RenderList[n];
    *(K3D_RenderList**)(self + 0xca8) = new K3D_RenderList[n];
    *(K3D_RenderList**)(self + 0xcb0) = new K3D_RenderList[n];
    *(K3D_RenderList_BackToFront**)(self + 0xcc8) = new K3D_RenderList_BackToFront[n];
    *(K3D_RenderList_BackToFront**)(self + 0xce0) = new K3D_RenderList_BackToFront[n];

    for (int i = 0; i < n; i++) {
        (*(K3D_RenderList_FrontToBack**)(self + 0x8f4))[i].b_Create(0xC8);
        (*(K3D_RenderList_BackToFront**)(self + 0xc8c))[i].b_Create(0xC8);
        (*(K3D_RenderList_BackToFront**)(self + 0xcc8))[i].b_Create(0xC8);
        (*(K3D_RenderList**)(self + 0xca4))[i].b_Create(0x10);
        (*(K3D_RenderList**)(self + 0xcac))[i].b_Create(0x1E);
        (*(K3D_RenderList**)(self + 0xca8))[i].b_Create(0x1E);
        (*(K3D_RenderList**)(self + 0xcb0))[i].b_Create(0x1E);
        (*(K3D_RenderList_BackToFront**)(self + 0xce0))[i].b_Create(0x10);
    }
    *(unsigned char*)(self + 0xd20) = n;
    *(unsigned char*)(self + 0xd21) = (flag != 0);

    char* st2 = (char*)fn_80007368(lbl_804A807C);
    unsigned long cc = *(unsigned long*)(st2 + 0x20);
    if (cc == 0) {
        *(unsigned long*)(st2 + 0x24) = 0;
        *(long*)(st2 + 0x20) = -1;
    } else {
        cc -= 1;
        *(unsigned long*)(st2 + 0x20) = cc;
        *(unsigned long*)(st2 + 0x24) = *(unsigned long*)(st2 + cc * 4);
    }
}

// ---------------------------------------------------------------- render list classes

K3D_RenderList_FrontToBack::K3D_RenderList_FrontToBack() {
    f14 = 1.0f;
}

K3D_RenderList_Sorted::K3D_RenderList_Sorted() {
    f14 = 1.0f;
    u18 = 1;
    s38c = 0xFFFF;
    s38e = 0;
}

K3D_RenderList_BackToFront::K3D_RenderList_BackToFront() {
    f14 = -1.0f;
}

K3D_RenderList_FrontToBack::~K3D_RenderList_FrontToBack() {
}

K3D_RenderList::K3D_RenderList() {
    inst.data = 0;
    inst.count = 0;
    inst.maxSize = 0;
    idx10 = -1;
}

K3D_RenderList::~K3D_RenderList() {
    inst.SetMaxSize(0);
    inst.data = 0;
}

// Reserves n entries in the list; returns 1.
int K3D_RenderList::b_Create(unsigned long n) {
    inst.SetMaxSize(n);
    return 1;
}

// Releases the list storage.
void K3D_RenderList::Destroy() {
    inst.SetMaxSize(0);
    inst.data = 0;
}

// Removes gi from the list: the last entry takes its slot, then the count drops by one.
void K3D_RenderList::Remove(K3D_GraphicInstance* gi) {
    if (inst.count == 0) return;
    K3D_GraphicInstance** last = inst.data + (inst.count - 1);
    for (K3D_GraphicInstance** p = inst.data; p <= last; p++) {
        if (*p == gi) {
            if (p < last) *p = *last;
            fn_80216AAC(&inst, inst.count - 1);
            return;
        }
    }
}

// Appends a visual instance to the list.
void K3D_RenderList::AddSorted(K3D_VisualInstance* vi) {
    K3D_GraphicInstance* g = (K3D_GraphicInstance*)vi;
    inst.x_Add(g);
}

// Quicksort partition (Lomuto, pivot = hi): entries with key <= pivot go left, so the list is sorted by
// ascending key. Returns the pivot position.
K3D_RenderList_Sorted::ObjectInfo* K3D_RenderList_Sorted::po_PartitionInfos(ObjectInfo* lo, ObjectInfo* hi) {
    if (lo + 1 == hi) {
        if (lo->key > hi->key) {
            ObjectInfo t;
            t = *lo;
            *lo = *hi;
            *hi = t;
        }
        return lo;
    }
    float pivot = hi->key;
    ObjectInfo* i = lo - 1;
    for (ObjectInfo* j = lo; j < hi; j++) {
        if (j->key <= pivot) {
            i++;
            ObjectInfo t;
            t = *i;
            *i = *j;
            *j = t;
        }
    }
    ObjectInfo t;
    t = *(i + 1);
    *(i + 1) = *hi;
    *hi = t;
    return i + 1;
}

// Copies the five words of an entry (pos, key, inst).
K3D_RenderList_Sorted::ObjectInfo& K3D_RenderList_Sorted::ObjectInfo::operator=(const ObjectInfo& o) {
    unsigned long* d = (unsigned long*)this;
    const unsigned long* s = (const unsigned long*)&o;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    *(float*)&d[3] = *(const float*)&s[3];
    d[4] = s[4];
    return *this;
}

// Quicksort of the entries lo..hi by key.
void K3D_RenderList_Sorted::QuickSortInfos(ObjectInfo* lo, ObjectInfo* hi) {
    if (lo + 1 == hi) {
        if (lo->key > hi->key) {
            ObjectInfo t;
            t = *lo;
            *lo = *hi;
            *hi = t;
        }
        return;
    }
    ObjectInfo* p = po_PartitionInfos(lo, hi);
    if (lo < p - 1) QuickSortInfos(lo, p - 1);
    if (p + 1 < hi) QuickSortInfos(p + 1, hi);
}

// Appends the plane's entry to the output cursor (out), recursing into the children of the plane.
void K3D_RenderList_Sorted::AddSortingPlanes(unsigned short idx, K3D_GraphicInstance**& out) {
    char* self = (char*)this;
    char* pl = self + (unsigned long)idx * 0x2c;
    K3D_GraphicInstance** base = *(K3D_GraphicInstance***)(self + 0x390);
    *(unsigned short*)(pl + 0x44) = (unsigned short)(out - base);
    K3D_GraphicInstance** c = out;
    *c = *(K3D_GraphicInstance**)(pl + 0x2c);
    out = c + 1;
    unsigned short a = *(unsigned short*)(pl + 0x30);
    if (a != 0xFFFF) AddSortingPlanes(a, out);
    unsigned short b = *(unsigned short*)(pl + 0x32);
    if (b != 0xFFFF) AddSortingPlanes(b, out);
}

// Distributes the entries lo..hi over the planes of the tree (plane idx) and writes them to out.
// Plane record (0x2C bytes at this + idx*0x2C): +0x28 side sign, +0x2C instance, +0x30/+0x32 child planes
// (0xFFFF = none), +0x34 normal, +0x40 distance, +0x44 output index (u16).
void K3D_RenderList_Sorted::SortInfosFromPlane(unsigned short idx, ObjectInfo* lo, ObjectInfo* hi, K3D_GraphicInstance**& out) {
    char* self = (char*)this;
    if (idx == 0xFFFF) {
        // leaf: sort by key and append
        if (lo < hi) QuickSortInfos(lo, hi);
        K3D_GraphicInstance** cur = out;
        while (lo <= hi) {
            *cur++ = (lo++)->inst;
        }
        out = cur;
        return;
    }
    char* pl = self + (unsigned long)idx * 0x2c;
    float k = *(float*)(pl + 0x28);
    // partition: entries on the positive side of the plane go to lo..left
    ObjectInfo* left = lo - 1;
    for (ObjectInfo* q = lo; q <= hi; q++) {
        if (k * (*(float*)(pl + 0x40) + MTH_f32_Vec3DotProduct((const MTH_tt_Vector3*)(pl + 0x34), &q->pos)) >= 0.0f) {
            left++;
            ObjectInfo t;
            t = *left;
            *left = *q;
            *q = t;
        }
    }
    if (lo < left) {
        SortInfosFromPlane(*(unsigned short*)(pl + 0x30), lo, left, out);
    } else if (lo == left) {
        if (*(unsigned short*)(pl + 0x30) != 0xFFFF) {
            SortInfosFromPlane(*(unsigned short*)(pl + 0x30), lo, lo, out);
        } else {
            *out++ = lo->inst;
        }
    } else {
        if (*(unsigned short*)(pl + 0x30) != 0xFFFF) AddSortingPlanes(*(unsigned short*)(pl + 0x30), out);
    }

    *(unsigned short*)(pl + 0x44) = (unsigned short)(out - *(K3D_GraphicInstance***)(self + 0x390));
    *out++ = *(K3D_GraphicInstance**)(pl + 0x2c);
    if (left + 1 < hi) {
        SortInfosFromPlane(*(unsigned short*)(pl + 0x32), left + 1, hi, out);
    } else if (left + 1 == hi) {
        if (*(unsigned short*)(pl + 0x32) != 0xFFFF) {
            SortInfosFromPlane(*(unsigned short*)(pl + 0x32), hi, hi, out);
        } else {
            *out++ = hi->inst;
        }
    } else {
        if (*(unsigned short*)(pl + 0x32) != 0xFFFF) AddSortingPlanes(*(unsigned short*)(pl + 0x32), out);
    }
}
