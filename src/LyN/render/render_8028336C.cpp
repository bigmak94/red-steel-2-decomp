// Render state and render list functions, 0x8028336C-0x8028443C (part of the render TU).
// Render state record (K3D_RenderContext): color buffer pointers at +0x00 (index*4), buffer count at +0x11,
// state count at +0x30, flags (u16) at +0x32, 0x10-byte records at +0x34, matrices at +0x74 / +0xB4 / +0xF4.
// K3D (lbl_8054E178) is the global render object; its vtable slots are reached with K3D_VSLOT.
// Render list (0x14 bytes): vtable at +0, TOOvector of GraphicInstance* at +4, index at +0x10.
// Sorted list (0x394 bytes): float at +0x14, plane table of 0x2c-byte entries at +0 (index*0x2c), output base at +0x390.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];              // K3D heap manager (see render_80229E98.cpp)
extern long lbl_8054DD1C;                     // GX-side state word
extern void* lbl_8054E178;                    // K3D render object
extern "C" void fn_800403C4(void* heap, void* p);                                  // free
extern "C" void fn_80282494(void* dst, const void* src);                          // matrix copy
extern "C" void fn_800679AC(long state, void* p, unsigned long mask);
extern "C" void fn_80068264(void* base, unsigned long idx, unsigned long v);
extern "C" void fn_800682B0(void* base, void* rect);                              // scissor rect
extern "C" void* fn_80007368(void* heap);                                          // K3D heap stack
extern "C" void fn_800400DC(void* heap, unsigned long size, unsigned long top);   // heap bookkeeping
extern "C" void fn_80216AAC(void* vec, unsigned long n);                           // GraphicInstance vector: set count
float MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// Virtual slot of an object: vtable pointer at +0, slot at byte offset `off` (0x94 -> entry 0x94/4).
#define K3D_VSLOT(obj, off) (((void**)(*(void***)(obj)))[(off) / 4])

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

struct K3D_S {
    void SetProjMatrix(const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b);
    void SetViewMatrix(MTH_tt_Matrix44* m);
};

struct K3D {
    void RLS_Alloc(unsigned char n, unsigned long flag);
};

struct K3D_RenderList {
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    TOOvector<K3D_GraphicInstance*, unsigned long, 0> inst;   // +0x04
    long idx10;                                               // +0x10
    K3D_RenderList();
    ~K3D_RenderList();
    int b_Create(unsigned long n);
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
// NONMATCHING: 46% the target keeps a subfic/subfe/andc mask chain that folds to a constant 0 argument; not reproduced
extern "C" void fn_802833BC(char* self, unsigned long idx, void* tex) {
    *(void**)(self + idx * 4) = tex;
    fn_80068264(self + 0x10, idx, 0);
}

// Makes the render context active: copies its state to the K3D object and pushes its buffers and matrices.
// NONMATCHING: 86% register use (target saves r27-r31) and the lbl_8054E178 reload order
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
    unsigned long keep = 4 & (b - 1);                     // 4 when the 0x10 state bit is clear
    unsigned long set = 4 & (0 - (unsigned long)(flag != 0));
    unsigned char v = (unsigned char)(set | (*(unsigned char*)(self + 0x10) & ~keep));
    *(unsigned char*)(self + 0x10) = v;
    fn_800679AC(lbl_8054DD1C, self + 0x10, flag != 0 ? 0x103 : 0);
    unsigned char n = *(unsigned char*)(self + 0x30);
    ((void (*)(void*, unsigned long))K3D_VSLOT(lbl_8054E178, 0x98))(lbl_8054E178, (1u << n) - 1);
    char* recs = self + 0x34;
    unsigned long cnt = *(unsigned char*)(self + 0x30);
    unsigned long off = 0;
    for (unsigned long i = 0; i < cnt; i++, off += 0x10) {
        ((void (*)(void*, unsigned long, void*))K3D_VSLOT(lbl_8054E178, 0x94))(lbl_8054E178, i, recs + off);
    }
    if (*(unsigned short*)(self + 0x32) & 1) {
        ((K3D_S*)lbl_8054E178)->SetProjMatrix((const MTH_tt_Matrix44*)(self + 0x74), (const MTH_tt_Matrix44*)(self + 0xB4));
    }
    if (*(unsigned short*)(self + 0x32) & 2) {
        ((K3D_S*)lbl_8054E178)->SetViewMatrix((MTH_tt_Matrix44*)(self + 0xF4));
    }
    ((void (*)(void*))K3D_VSLOT(lbl_8054E178, 0x3c))(lbl_8054E178);
}

// Re-applies the matrices of a render context (flag 1 = projection, 2 = view) and runs the K3D end hook.
// NONMATCHING: 99% register allocation of the lbl_8054E178 reload
extern "C" void fn_80283554(void* selfv) {
    char* self = (char*)selfv;
    if (*(unsigned short*)(self + 0x32) & 1) {
        ((K3D_S*)lbl_8054E178)->SetProjMatrix((const MTH_tt_Matrix44*)(self + 0x74), (const MTH_tt_Matrix44*)(self + 0xB4));
    }
    if (*(unsigned short*)(self + 0x32) & 2) {
        ((K3D_S*)lbl_8054E178)->SetViewMatrix((MTH_tt_Matrix44*)(self + 0xF4));
    }
    ((void (*)(void*))K3D_VSLOT(lbl_8054E178, 0x3c))(lbl_8054E178);
}

// Clears the active bit (0x8) of a render context and unbinds its color buffers from the K3D object.
// NONMATCHING: 99% register allocation of the loop counter
extern "C" void fn_802835CC(void* selfv) {
    char* self = (char*)selfv;
    unsigned short f = *(unsigned short*)(self + 0x32);
    if (f & 8) {
        *(unsigned short*)(self + 0x32) = (unsigned short)(f & ~8);
        unsigned long n = *(unsigned char*)(self + 0x11);
        for (unsigned long i = 0; i < n; i++) {
            ((void (*)(void*, unsigned long, unsigned long, void*))K3D_VSLOT(lbl_8054E178, 0xb0))(
                lbl_8054E178, i, 0, *(void**)(self + i * 4));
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
// NONMATCHING: 98% register allocation of the loop
extern "C" void fn_802836B0(void* selfv, void* listv) {
    char* list = (char*)listv;
    unsigned long count = *(unsigned long*)(list + 0x8);
    for (unsigned long i = 0; i < count; i++) {
        char** data = *(char***)(list + 0x4);
        char* e = data[i];
        if (*(void**)(e + 0xbc) != 0) {
            char* o = *(char**)((char*)selfv + 0x104);
            if (((void* (*)(void*, void*))K3D_VSLOT(o, 0xc))(o, e) != 0) {
                char* q = *(char**)(e + 0xbc);
                ((void (*)(void*, void*))K3D_VSLOT(q, 0x48))(q, e);
            }
        }
    }
}

// Clears one entry of a render list array: its SetMaxSize(0) and data pointer.
inline void RLS_ClearEntry(char* arr, unsigned long off) {
    K3D_RenderList* e = (K3D_RenderList*)(arr + off);
    e->inst.SetMaxSize(0);
    e->inst.data = 0;
}

// Calls the entry's virtual slot 0xC with a size argument (entry init).
inline void RLS_InitEntry(char* e, unsigned long arg) {
    ((void (*)(void*, unsigned long))K3D_VSLOT(e, 0xc))(e, arg);
}

inline unsigned long RLS_HeapTop() {
    return *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24);
}

// Sets up the render list pools of the K3D object for n entries (flag: the second mode bit).
// NONMATCHING: 76% the pool arrays use C++ new[]/delete[] (__nwa__ / __destroy_new_array) where the target calls fn_800400DC + __construct_new_array directly
void K3D::RLS_Alloc(unsigned char n, unsigned long flag) {
    char* self = (char*)this;
    char* st = (char*)fn_80007368(lbl_804A807C);
    *(unsigned long*)(st + 0x24) = 1;
    unsigned long c = *(unsigned long*)(st + 0x20) + 1;
    *(unsigned long*)(st + 0x20) = c;
    *(unsigned long*)(st + c * 4) = 1;

    if (*(unsigned char*)(self + 0xd24) != 0) {
        unsigned long off394 = 0;
        unsigned long off14 = 0;
        for (unsigned long i = 0; i < *(unsigned char*)(self + 0xd24); i++) {
            RLS_ClearEntry(*(char**)(self + 0x8f4), off394);
            RLS_ClearEntry(*(char**)(self + 0xc8c), off394);
            RLS_ClearEntry(*(char**)(self + 0xcc8), off394);
            RLS_ClearEntry(*(char**)(self + 0xcb0), off14);
            RLS_ClearEntry(*(char**)(self + 0xcac), off14);
            RLS_ClearEntry(*(char**)(self + 0xca8), off14);
            RLS_ClearEntry(*(char**)(self + 0xca4), off14);
            RLS_ClearEntry(*(char**)(self + 0xce0), off394);
            off394 += 0x394;
            off14 += 0x14;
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

    fn_800400DC(lbl_804A807C, n * 0x394 + 0x10, RLS_HeapTop());
    *(K3D_RenderList_FrontToBack**)(self + 0x8f4) = new K3D_RenderList_FrontToBack[n];
    fn_800400DC(lbl_804A807C, n * 0x394 + 0x10, RLS_HeapTop());
    *(K3D_RenderList_BackToFront**)(self + 0xc8c) = new K3D_RenderList_BackToFront[n];
    fn_800400DC(lbl_804A807C, n * 0x14 + 0x10, RLS_HeapTop());
    *(K3D_RenderList**)(self + 0xca4) = new K3D_RenderList[n];
    fn_800400DC(lbl_804A807C, n * 0x14 + 0x10, RLS_HeapTop());
    *(K3D_RenderList**)(self + 0xcac) = new K3D_RenderList[n];
    fn_800400DC(lbl_804A807C, n * 0x14 + 0x10, RLS_HeapTop());
    *(K3D_RenderList**)(self + 0xca8) = new K3D_RenderList[n];
    fn_800400DC(lbl_804A807C, n * 0x14 + 0x10, RLS_HeapTop());
    *(K3D_RenderList**)(self + 0xcb0) = new K3D_RenderList[n];
    fn_800400DC(lbl_804A807C, n * 0x394 + 0x10, RLS_HeapTop());
    *(K3D_RenderList_BackToFront**)(self + 0xcc8) = new K3D_RenderList_BackToFront[n];
    fn_800400DC(lbl_804A807C, n * 0x394 + 0x10, RLS_HeapTop());
    *(K3D_RenderList_BackToFront**)(self + 0xce0) = new K3D_RenderList_BackToFront[n];

    unsigned long off394b = 0;
    unsigned long off14b = 0;
    for (unsigned long i = 0; i < n; i++) {
        RLS_InitEntry(*(char**)(self + 0x8f4) + off394b, 0xC8);
        RLS_InitEntry(*(char**)(self + 0xc8c) + off394b, 0xC8);
        RLS_InitEntry(*(char**)(self + 0xcc8) + off394b, 0xC8);
        RLS_InitEntry(*(char**)(self + 0xca4) + off14b, 0x10);
        RLS_InitEntry(*(char**)(self + 0xcac) + off14b, 0x1E);
        RLS_InitEntry(*(char**)(self + 0xca8) + off14b, 0x1E);
        RLS_InitEntry(*(char**)(self + 0xcb0) + off14b, 0x1E);
        RLS_InitEntry(*(char**)(self + 0xce0) + off394b, 0x10);
        off394b += 0x394;
        off14b += 0x14;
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
// NONMATCHING: 90% the counted loop is a plain loop, not bdnz
void K3D_RenderList::Remove(K3D_GraphicInstance* gi) {
    if (inst.count == 0) return;
    K3D_GraphicInstance** last = inst.data + (inst.count - 1);
    unsigned long n = ((unsigned long)((char*)last + 4 - (char*)inst.data)) >> 2;
    K3D_GraphicInstance** p = inst.data;
    if (p > last) return;
    for (; n != 0; n--) {
        if (*p == gi) {
            if (p < last) *p = *last;
            fn_80216AAC(&inst, inst.count - 1);
            return;
        }
        p++;
    }
}

// Appends a visual instance to the list.
void K3D_RenderList::AddSorted(K3D_VisualInstance* vi) {
    K3D_GraphicInstance* g = (K3D_GraphicInstance*)vi;
    inst.x_Add(g);
}

// Partitions the entries lo..hi by key (descending) and returns the pivot position.
// NONMATCHING: 94% the swap temporaries are placed differently by the compiler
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
        if (j->key > pivot) {
            i++;
            ObjectInfo t;
            t = *i;
            *i = *j;
            *j = t;
        }
    }
    ObjectInfo* k = i + 1;
    ObjectInfo t;
    t = *k;
    *k = *hi;
    *hi = t;
    return k;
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
// NONMATCHING: 87% the count-loop of the leaf case and the float compare layout (cror) differ
void K3D_RenderList_Sorted::SortInfosFromPlane(unsigned short idx, ObjectInfo* lo, ObjectInfo* hi, K3D_GraphicInstance**& out) {
    char* self = (char*)this;
    if (idx == 0xFFFF) {
        if (lo < hi) QuickSortInfos(lo, hi);
        K3D_GraphicInstance** cur = out;
        unsigned long cnt = (unsigned long)((char*)(hi + 1) - (char*)lo) / 0x14;
        if (lo <= hi) {
            do {
                ObjectInfo* p = lo;
                lo++;
                *cur = p->inst;
                cur++;
            } while (--cnt != 0);
        }
        out = cur;
        return;
    }
    char* pl = self + (unsigned long)idx * 0x2c;
    float k = *(float*)(pl + 0x28);
    ObjectInfo* left = lo - 1;
    for (ObjectInfo* q = lo; q <= hi; q++) {
        float dot = MTH_f32_Vec3DotProduct__FPC14MTH_tt_Vector3PC14MTH_tt_Vector3((const MTH_tt_Vector3*)(pl + 0x34), &q->pos);
        float v = k * (*(float*)(pl + 0x40) + dot);
        if (v >= 0.0f) continue;
        {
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
        if (*(unsigned short*)(pl + 0x30) == 0xFFFF) {
            K3D_GraphicInstance** c = out;
            *c = lo->inst;
            out = c + 1;
        } else {
            SortInfosFromPlane(*(unsigned short*)(pl + 0x30), lo, lo, out);
        }
    } else {
        if (*(unsigned short*)(pl + 0x30) != 0xFFFF) AddSortingPlanes(*(unsigned short*)(pl + 0x30), out);
    }

    K3D_GraphicInstance** base = *(K3D_GraphicInstance***)(self + 0x390);
    *(unsigned short*)(pl + 0x44) = (unsigned short)(out - base);
    K3D_GraphicInstance** c = out;
    *c = *(K3D_GraphicInstance**)(pl + 0x2c);
    out = c + 1;
    if (left + 1 < hi) {
        SortInfosFromPlane(*(unsigned short*)(pl + 0x32), left + 1, hi, out);
    } else if (left + 1 == hi) {
        if (*(unsigned short*)(pl + 0x32) != 0xFFFF) {
            SortInfosFromPlane(*(unsigned short*)(pl + 0x32), hi, hi, out);
        } else {
            K3D_GraphicInstance** c2 = out;
            *c2 = hi->inst;
            out = c2 + 1;
        }
    } else {
        if (*(unsigned short*)(pl + 0x32) != 0xFFFF) AddSortingPlanes(*(unsigned short*)(pl + 0x32), out);
    }
}
