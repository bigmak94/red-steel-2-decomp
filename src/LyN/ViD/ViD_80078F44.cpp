// ViD engine raycast/object-list code and render-params reset (LyN). Packet D0102, main.dol 80078F44-80079CF0.
// TOOvector<TOOkdBoundary> and TOOkdLeaf<OBJ> growth, kd-tree object collection, RayCast optim add/remove,
// render-params defaults, per-view render loop, object update loops.
#include "LyN/lyn.h"

class OBJ;
class BV_BoundingVolume;
class TOOkdNode;
struct K3D_tt_WiiGlow { unsigned long w0; unsigned long w4; float f8; float fC; };
struct K3D_tt_WiiParams { unsigned long w0; };
struct K3D_tt_CullingParams { float f0; float f4; float f8; float fC; char pad10[0x24 - 0x10]; };
struct K3D_tt_CartoonParams {
    float f0; float f4; float f8; float fC; float f10; float f14;
    unsigned long w18; unsigned long w1C; unsigned long w20; unsigned long w24; unsigned long w28; unsigned long w2C;
    unsigned long w30;
};

// camera view record: viewport floats at +0x8C..+0x98, flags at +0x9C
struct ViD_tt_View { char pad0[0x8C]; float vp[4]; unsigned long flags; };

// OBJ fields read directly (OBJ is opaque in lyn.h)
struct OBJ_ {
    char p0[0x14]; unsigned long f14;
    char p18[0x38 - 0x18]; unsigned long f38;
    char p3C[0x84 - 0x3C]; unsigned long* f84;
    char p88[0x8C - 0x88]; unsigned long f8C;
    char p90[0x94 - 0x90]; char* f94;
};

// K3D render root: virtual slot i is at 8 + 4*i
class K3D_S {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14();
    virtual long s15(long mode);
};
extern K3D_S* lbl_8054E178;
extern void* lbl_8054E090;                       // K3D_VisibilityManager
extern char lbl_804A807C[0x480];                 // engine heap

class VT_Obj {
public:
    virtual void s0(); virtual void s1(); virtual void s2();
};

extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80071E4C(void* vec, unsigned long n);
extern "C" void fn_80072A64(void* leaf, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_802825DC(void* state, unsigned long i);
extern "C" MTH_tt_Matrix44* fn_802A2B1C(void* view);
extern "C" void fn_80114C68(OBJ* o);
extern "C" long fn_80114A30(OBJ* o, void* a, void* b, void* c);
extern "C" long fn_80114BB0(OBJ* o, void* a, void* b);
extern "C" long fn_80114AF0(OBJ* o, void* a, float t);
extern "C" VT_Obj* fn_8038FAE0();
extern "C" void AssignViewport__3K3DFffff(void* self, float a, float b, float c, float d);
extern "C" void SetSpecialCamera__21K3D_VisibilityManagerFPC15MTH_tt_Matrix44(void* self, const MTH_tt_Matrix44* m);
extern "C" unsigned long GetCounter__3OBJFv(OBJ* o);
extern "C" void SetCounter__3OBJFUl(OBJ* o, unsigned long c);
extern "C" void UpdateRenderState__3OBJFUc(OBJ* o, unsigned char mode);
extern "C" void UpdateSecto__3OBJFv(OBJ* o);
extern "C" void UpdateBVChange__3OBJFP17BV_BoundingVolume(OBJ* o, BV_BoundingVolume* bv);
void STR2_Render(K3D_S* k, unsigned long a, unsigned long b);
class ViD;
extern "C" ViD_tt_View* fn_800829C0(void* universe, long id);
extern "C" void fn_80079A0C(ViD* self, ViD_tt_View* parent);

// ---- TOOvector: { data, count, max }, U = count type -----------------------------------------------------------
template <class T, class U, int N>
class TOOvector {
public:
    bool SetMaxSize(unsigned long n);
    void push_back(const T& v);
    void* data;                        // +0x00
    U count;                           // +0x04
    U max;                             // +0x04 + sizeof(U)
};

// 8-byte element; its copy assignment is an out-of-line operator=
class TOOkdBoundary {
public:
    TOOkdBoundary& operator=(const TOOkdBoundary& o);
    char pad[8];
};

template <class T, class U, int N>
bool TOOvector<T, U, N>::SetMaxSize(unsigned long n) {
    if (n != max) {
        if (count > n) {
            count = n;
        }
        void* p = fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) {
            return false;
        }
        data = p;
        max = n;
    }
    return true;
}

extern "C" void fn_80078FC4(TOOvector<TOOkdBoundary, unsigned long, 0>* v, unsigned long n);

// push_back for the kd-boundary vector: when full, grow to max*3/2+4 capped at max*2, at least 4
template <>
void TOOvector<TOOkdBoundary, unsigned long, 0>::push_back(const TOOkdBoundary& v) {
    bool ok;
    if (data == 0 || count == max) {
        unsigned long n = (max * 3 >> 1) + 4;
        unsigned long lim = max * 2;
        if (n > lim) {
            n = lim;
        }
        if (n < 4) {
            n = 4;
        }
        ok = SetMaxSize(n);
    } else {
        ok = true;
    }
    if (ok) {
        ((TOOkdBoundary*)data)[count] = v;
        fn_80078FC4(this, count + 1);
    }
}

// SetSize: grow when needed, then set the count (defined after its caller, it is called out of line)
extern "C" void fn_80078FC4(TOOvector<TOOkdBoundary, unsigned long, 0>* v, unsigned long n) {
    if (n > v->max) {
        v->SetMaxSize(n);
    }
    v->count = n;
}

// ---- TOOkdLeaf<OBJ>: an OBJ* vector with 16-bit count and max -------------------------------------------------
template <class T, int N>
class TOOkdLeaf : public TOOvector<T*, unsigned short, 0> {
public:
    void vAddValue(T* o);
};

template <class T, int N>
void TOOkdLeaf<T, N>::vAddValue(T* o) {
    bool ok;
    if (this->data == 0 || this->count == this->max) {
        unsigned long m = this->max;
        unsigned short n = (unsigned short)((m * 3 >> 1) + 4);
        unsigned long lim = m * 2;
        if ((long)n > (long)lim) {
            n = (unsigned short)lim;
        }
        if (n < 4) {
            n = 4;
        }
        ok = this->SetMaxSize(n);
    } else {
        ok = true;
    }
    if (ok) {
        ((T**)this->data)[this->count] = o;
        fn_80072A64(this, this->count + 1);
    }
}

template class TOOkdLeaf<OBJ, 0>;

// ---- kd tree of OBJ: root at +0x00, frame counter at +0x0C -----------------------------------------------------
template <class T, class U, int N>
class TOOkdtree {
public:
    TOOkdNode* root;                   // +0x00
    char pad04[8];
    unsigned long counter;             // +0x0C
    void RemoveFromTree(TOOkdNode* r, T* o, const U* a, const U* b);
    void ComputeChildPointers(const TOOkdNode* node, TOOkdNode** lo, TOOkdNode** hi);
};

typedef TOOkdtree<OBJ, MTH_tt_Vector3, 0> OBJKdTree;

// ---- ViD (engine core) -----------------------------------------------------------------------------------------
class ViD {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    void AddObjectToRayCastOptim(OBJ* o);
    void RemoveObjectFromRayCastOptim(OBJ* o);
    void ResetRenderParams_WiiGlow(K3D_tt_WiiGlow* p);
    void ResetRenderParams_Cartoon(K3D_tt_CartoonParams* p);
    void ResetRenderParams_Wii(K3D_tt_WiiParams* p);
    void ResetRenderParams_Culling(K3D_tt_CullingParams* p);
    void ViewContextOut(ViD_tt_View* view);
    void RenderViewAssign(ViD_tt_View* view);
    void UpdateObjectsSecto();
    void UpdateObjectsBVChange(BV_BoundingVolume* bv);
    long b_TestFilterObject(void* o);
    void ApplyAlways();
    void UpdateDisplayMatrixChange();
    void UpdateDisplayRaycastMatrixChange();
    void RenderView(ViD_tt_View* view);
    char pad04[0x40BC - 4];
    char* objBase;                                       // +0x40BC object records
    unsigned long objStride;                             // +0x40C0
    char pad40C4[4];
    unsigned long objCount;                              // +0x40C8
    char pad40CC[0x6D28 - 0x40CC];
    OBJKdTree kd;                                        // +0x6D28 (declared as a placeholder below)
    char padKd[0x7120 - 0x6D28 - 0x10];
    TOOvector<OBJ*, unsigned long, 0> vecA;              // +0x7120
    unsigned long rayOptim;                              // +0x712C
    TOOvector<OBJ*, unsigned long, 0> vecB;              // +0x7130
    unsigned long zero713C;                              // +0x713C
};

// ---- raycast object add/remove ---------------------------------------------------------------------------------
void ViD::AddObjectToRayCastOptim(OBJ* o) {
    if (rayOptim == 0) {
        fn_80114C68(o);
    }
}

void ViD::RemoveObjectFromRayCastOptim(OBJ* o) {
    OBJ_* ob = (OBJ_*)o;
    if (ob->f94 == 0) {
        return;
    }
    kd.RemoveFromTree(kd.root, o, ob->f94 ? (const MTH_tt_Vector3*)ob->f94 : 0,
                      ob->f94 ? (const MTH_tt_Vector3*)(ob->f94 + 0x10) : 0);
    fn_800403C4(lbl_804A807C, ob->f94);
    ob->f94 = 0;
}

extern "C" void fn_80079328(OBJKdTree* tree, TOOkdNode* node, TOOvector<OBJ*, unsigned long, 0>* out,
                            const MTH_tt_Vector3* min, const MTH_tt_Vector3* max);

// collect the objects inside [min,max]: from the kd tree (raycast optim off) or the flat object list
extern "C" void fn_800791FC(ViD* self, const MTH_tt_Vector3* min, const MTH_tt_Vector3* max) {
    OBJ* obj;
    unsigned long i;
    unsigned long n;
    fn_80071E4C(&self->vecB, 0);
    self->zero713C = 0;
    if (self->rayOptim == 0) {
        self->UpdateDisplayRaycastMatrixChange();
        fn_80071E4C(&self->vecA, 0);
        self->kd.counter++;
        fn_80079328(&self->kd, self->kd.root, &self->vecA, min, max);
        n = self->vecA.count;
        for (i = 0; i < n; i++) {
            obj = ((OBJ**)self->vecA.data)[i];
            if (self->b_TestFilterObject(obj)) {
                self->vecB.push_back(obj);
            }
        }
    } else {
        n = self->objCount;
        for (i = 0; i < n; i++) {
            obj = *(OBJ**)(self->objBase + i * self->objStride);
            if (obj != 0 && ((OBJ_*)obj)->f38 != 0) {
                if (self->b_TestFilterObject(obj)) {
                    self->vecB.push_back(obj);
                }
            }
        }
    }
}

// NONMATCHING: 99.7% register numbering only: the object pointer reloaded from its stack slot lands in r3 (target r5)
// and the bounds temporary in r5 (target r3). Bounds record: min at +0, max at +0x10 (omin/omax below are the
// record's max/min, in the target's evaluation order).
// kd-tree walk: leaves test each object once per frame (counter), interior nodes recurse into the children
// whose half-space overlaps [min,max]
extern "C" void fn_80079328(OBJKdTree* tree, TOOkdNode* node, TOOvector<OBJ*, unsigned long, 0>* out,
                            const MTH_tt_Vector3* min, const MTH_tt_Vector3* max) {
    bool left, right;
    unsigned long w = *(unsigned long*)node;
    unsigned long t = w & 3;
    if (t == 3) {
        TOOkdLeaf<OBJ, 0>* leaf = (TOOkdLeaf<OBJ, 0>*)(w & ~3UL);
        for (unsigned long j = 0; j < leaf->count; j++) {
            OBJ* obj = ((OBJ**)leaf->data)[j];
            if (GetCounter__3OBJFv(obj) != tree->counter) {
                SetCounter__3OBJFUl(obj, tree->counter);
                MTH_tt_Vector3* omin = ((OBJ_*)obj)->f94 ? (MTH_tt_Vector3*)(((OBJ_*)obj)->f94 + 0x10) : 0;
                // the target re-reads the bounds pointer in the taken branch (a volatile read keeps the reload)
                MTH_tt_Vector3* omax = ((OBJ_*)obj)->f94 ? (MTH_tt_Vector3*)(*(char* volatile*)&((OBJ_*)obj)->f94) : 0;
                long inside = 0;
                if (omin->x >= min->x && max->x >= omax->x
                    && omin->y >= min->y && max->y >= omax->y
                    && omin->z >= min->z && max->z >= omax->z) {
                    inside = 1;
                }
                if (inside) {
                    out->push_back(obj);
                }
            }
        }
    } else {
        float split = *(float*)node;
        left = split > ((const float*)min)[t];
        right = split < ((const float*)max)[t];
        TOOkdNode* lo;
        TOOkdNode* hi;
        tree->ComputeChildPointers(node, &lo, &hi);
        if (left) {
            fn_80079328(tree, lo, out, min, max);
        }
        if (right) {
            fn_80079328(tree, hi, out, min, max);
        }
    }
}

// object filter with (a, b, c) args: first object that passes the test returns 1
extern "C" long fn_800794FC(ViD* self, void* a, void* b, void* c) {
    unsigned long n = self->objCount;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* obj = *(OBJ**)(self->objBase + i * self->objStride);
        if (obj != 0 && ((OBJ_*)obj)->f38 != 0 && (((OBJ_*)obj)->f14 & 0x01000000) == 0) {
            if (self->b_TestFilterObject(obj) && fn_80114A30(obj, a, b, c)) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" long fn_800795B8(ViD* self, void* a, float t) {
    unsigned long n = self->objCount;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* obj = *(OBJ**)(self->objBase + i * self->objStride);
        if (obj != 0 && ((OBJ_*)obj)->f38 != 0 && (((OBJ_*)obj)->f14 & 0x01000000) == 0) {
            if (self->b_TestFilterObject(obj) && fn_80114AF0(obj, a, t)) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" long fn_80079674(ViD* self, void* a, void* b) {
    unsigned long n = self->objCount;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* obj = *(OBJ**)(self->objBase + i * self->objStride);
        if (obj != 0 && ((OBJ_*)obj)->f38 != 0 && (((OBJ_*)obj)->f14 & 0x01000000) == 0) {
            if (self->b_TestFilterObject(obj) && fn_80114BB0(obj, a, b)) {
                return 1;
            }
        }
    }
    return 0;
}

// ---- render params defaults --------------------------------------------------------------------------------------
void ViD::ResetRenderParams_WiiGlow(K3D_tt_WiiGlow* p) {
    p->w0 = 0;
    p->w4 = 1;
    p->fC = 0.0f;
    p->f8 = 1.0f;
}

void ViD::ResetRenderParams_Cartoon(K3D_tt_CartoonParams* p) {
    p->w30 = 3;
    p->f0 = 0.02f;
    p->f4 = 0.5f;
    p->f8 = 0.0f;
    p->fC = 0.0f;
    p->f10 = 0.0f;
    p->w18 = 0xFF000000;
    p->w1C = 0xFF7F7F7F;
    p->w20 = 0xFFFFFFFF;
    p->w24 = 0;
    p->w28 = 0;
    p->w2C = 0;
    p->f14 = 0.3f;
}

void ViD::ResetRenderParams_Wii(K3D_tt_WiiParams* p) {
    p->w0 = 0;
}

void ViD::ResetRenderParams_Culling(K3D_tt_CullingParams* p) {
    memset(p, 0, 0x24);
    p->f0 = 10000.0f;
    p->f4 = 0.05f;
    p->f8 = 100.0f;
    p->fC = 100000.0f;
}

// reset the per-object render block (culling, glow, cartoon params, flags) to its defaults
extern "C" void fn_80079810(ViD* self, unsigned char* p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0xFF;
    p[3] = 0xFF;
    *(unsigned long*)(p + 0x4) = 0x5E595600;
    *(unsigned long*)(p + 0x8) = 0xA3A3A300;
    *(unsigned long*)(p + 0xC) = 0xFFFFFF00;
    *(unsigned long*)(p + 0x10) = 0x40;
    p[0xE0] = 0;
    p[0xE1] = 0;
    for (int i = 0; i < 8; i++) {
        *(float*)(p + 0xC0 + i * 4) = 1.0f;
    }
    self->ResetRenderParams_Culling((K3D_tt_CullingParams*)(p + 0x14));
    self->ResetRenderParams_WiiGlow((K3D_tt_WiiGlow*)(p + 0x74));
    self->ResetRenderParams_Cartoon((K3D_tt_CartoonParams*)(p + 0x84));
    *(unsigned long*)(p + 0xBC) = 0;
}

// one render pass: apply objects, draw the K3D frame, render every view
extern "C" void fn_800798D4(ViD* self, long mode) {
    self->ApplyAlways();
    self->UpdateDisplayMatrixChange();
    if (lbl_8054E178->s15(mode)) {
        lbl_8054E178->s4();
        fn_80079A0C(self, 0);
        lbl_8054E178->s5();
        self->v3();
        lbl_8054E178->s6();
        self->v2();
    }
}

// K3D flag toggle around STR2_Render (bit 0 of the K3D state word at +0x178 of the object at +0x19E74)
extern "C" void fn_8007999C() {
    char* k = *(char**)((char*)lbl_8054E178 + 0x19E74);
    *(unsigned long*)(k + 0x178) |= 1;
    VT_Obj* o = fn_8038FAE0();
    o->s2();
    k = *(char**)((char*)lbl_8054E178 + 0x19E74);
    *(unsigned long*)(k + 0x178) &= ~1UL;
    STR2_Render(lbl_8054E178, 1, 0);
}

// render every active view (flags bit 0x80 = disabled); a parent view modulates the viewport of each view
extern "C" void fn_80079A0C(ViD* self, ViD_tt_View* parent) {
    for (long i = 0; i < 5; i++) {
        ViD_tt_View* v = fn_800829C0(self, i);
        if (!(v->flags & 0x80)) {
            fn_802825DC(lbl_8054E178, i);
            if (parent != 0) {
                float s0 = v->vp[0];
                float s1 = v->vp[1];
                float s2 = v->vp[2];
                float s3 = v->vp[3];
                v->vp[0] = s0 * parent->vp[2] + parent->vp[0];
                v->vp[1] = s1 * parent->vp[3] + parent->vp[1];
                v->vp[2] = v->vp[2] * parent->vp[2];
                v->vp[3] = v->vp[3] * parent->vp[3];
                self->RenderView(v);
                v->vp[0] = s0;
                v->vp[1] = s1;
                v->vp[2] = s2;
                v->vp[3] = s3;
            } else {
                self->RenderView(v);
            }
        }
    }
}

// set the K3D viewport and the special camera matrix from view 0
void ViD::RenderViewAssign(ViD_tt_View* view) {
    ViewContextOut(view);
    AssignViewport__3K3DFffff(lbl_8054E178, view->vp[0], view->vp[1], view->vp[2], view->vp[3]);
    SetSpecialCamera__21K3D_VisibilityManagerFPC15MTH_tt_Matrix44(lbl_8054E090, fn_802A2B1C(fn_800829C0(this, 0)));
}

// reset the flag word of each object list entry: UpdateRenderState(2) when no render-state record is set
extern "C" void fn_80079BBC(ViD* self) {
    unsigned long i;
    unsigned long n = self->objCount;
    for (i = 0; i < n; i++) {
        OBJ* obj = *(OBJ**)(self->objBase + i * self->objStride);
        OBJ_* ob = (OBJ_*)obj;
        if (ob->f8C == 0) {
            unsigned long* p = ob->f84;
            unsigned long r0 = p != 0 ? *p : 0;
            if (r0 == 0) {
                UpdateRenderState__3OBJFUc(obj, 2);
            }
        }
    }
}

// apply the object update to every object of the list
void ViD::UpdateObjectsSecto() {
    unsigned long i;
    unsigned long n = objCount;
    for (i = 0; i < n; i++) {
        UpdateSecto__3OBJFv(*(OBJ**)(objBase + i * objStride));
    }
}

void ViD::UpdateObjectsBVChange(BV_BoundingVolume* bv) {
    unsigned long i;
    unsigned long n = objCount;
    for (i = 0; i < n; i++) {
        UpdateBVChange__3OBJFP17BV_BoundingVolume(*(OBJ**)(objBase + i * objStride), bv);
    }
}
