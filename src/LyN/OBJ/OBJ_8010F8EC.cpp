// Engine OBJ matrix / hierarchy functions of packet D0441, main.dol 0x8010F8EC-0x801109FC: the matrix setters
// (local and global), the matrix re-init helpers, the child list (ChildAdd/ChildDel/ChildDestroy) and
// HieComputeGlobalWithLocal.
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix { char pad[0x90]; };      // 0x90-byte transform (copied with memcpy 0x90)
struct OBJ;
struct OBJHie { OBJ* f0; OBJ* f4; unsigned long f8; MTH_tt_TrMatrix* local; };     // hierarchy link, OBJ+0x08
struct OBJChildList { OBJ** items; unsigned long count; };                           // children list, OBJ+0x0C
struct ViD {
    void AddToListObjectsMatrixChange(OBJ* o, unsigned long flag);
    void SetOldPosAble(OBJ* o);
    unsigned long u32_SearchOldPosAbleObject(OBJ* o);
};

struct OBJ {
    MTH_tt_TrMatrix* cur;                        // 0x00 current matrix
    char p04[4];
    OBJHie* hie;                                 // 0x08
    OBJChildList* children;                      // 0x0C
    unsigned long f10;                           // 0x10 matrix dirty bits
    unsigned long f14;                           // 0x14
    unsigned long f18;                           // 0x18
    char p1C[0x10];
    void* f2C;                                   // 0x2C modifier list (its address is taken)
    char p30[0x64];
    void* f94;                                   // 0x94

    void ApplyAlways();
    void AllocMatrixInit(unsigned long flag);
    void SetMatrixInit(const MTH_tt_TrMatrix* m);
    void SetMatrix(const MTH_tt_TrMatrix* m, unsigned long computeLocal, unsigned long unvalidate);
    void MarkDisplayMatrixChange(unsigned long flag);
    void SetLocalMatrix(const MTH_tt_TrMatrix* m);
    void SetMatrixTranslation(const MTH_tt_Vector3* v, unsigned long computeLocal, unsigned long unvalidate);
    void SetMatrixScale(const MTH_tt_Matrix44* m, unsigned long computeLocal, unsigned long unvalidate);
    void SetLocalMatrixTranslation(const MTH_tt_Vector3* v);
    void SetLocalMatrixRotation(const MTH_tt_Matrix44* m);
    void SetLocalMatrixScale(const MTH_tt_Matrix44* m);
    void RestoreMatrixFromInit();
    void ReinitTranslation();
    void ReinitRotation();
    void ReinitScale();
    void SetMatrixOld(const MTH_tt_TrMatrix* m);
    void ChildAdd(OBJ* child);
    void ChildDel(OBJ* child);
    void ChildDestroy(unsigned long flag);
    void HieComputeGlobalWithLocal();
    void HieUnvalidateChildren(unsigned long a, unsigned long b);
    void HieDestroy(unsigned long a, unsigned long b);
    void HieComputeLocalWithGlobal();
    void HieComputeLocalTranslationWithGlobal();
    void DirtyPos();
    MTH_tt_TrMatrix* pt_GetMatrixInit();
    MTH_tt_TrMatrix* pt_GetMatrixOld();
    void AllocMatrix(MTH_tt_TrMatrix* m);
    void AfterMatrixReAlloc();
};

extern ViD* lbl_8054DD84;                        // the universe
extern char lbl_804A807C[0x480];                 // K3D heap used by the child list
extern unsigned long lbl_8054DE78;

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_800400DC(void* heap, unsigned long size, long align);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_802AB9F8(void* d, const void* s, unsigned long n);
extern "C" MTH_tt_TrMatrix* fn_8006D108(OBJ* o, long a, long b);
extern "C" void fn_801109FC(OBJ* o, long a, long b);
extern "C" void fn_8007741C(ViD* u, void* list, OBJ* o);
extern "C" void fn_80072608(ViD* u, OBJ* o);
extern "C" void fn_800721E8(ViD* u, OBJ* o, unsigned long index);
extern "C" void fn_80036CC0(MTH_tt_TrMatrix* m, void* rot);
extern "C" void fn_80085FBC(MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);
extern "C" void fn_80085FF8(MTH_tt_TrMatrix* m, const MTH_tt_Matrix44* s);
extern "C" void fn_8003A818(MTH_tt_Matrix44* dst, const MTH_tt_TrMatrix* src);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
void MTH_TrMatrixOrthonormalizeWithEpsilon(MTH_tt_TrMatrix* m, float eps);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* m, const MTH_tt_Matrix44* r);

void OBJ::ApplyAlways() {
    if (f18 & 0x08000000) fn_801109FC(this, 1, 1);
    fn_8007741C(lbl_8054DD84, &f2C, this);
}

void OBJ::AllocMatrixInit(unsigned long flag) {
    MTH_tt_TrMatrix tmp;
    MTH_tt_TrMatrix tmp2;
    if (&tmp != cur) memcpy(&tmp, cur, 0x90);
    MTH_tt_TrMatrix* old = pt_GetMatrixOld();
    if (&tmp2 != old) memcpy(&tmp2, old, 0x90);
    if (flag) f14 |= 0x80;
    else f14 &= ~0x80ul;
    AllocMatrix(&tmp);
    if (cur != &tmp) memcpy(cur, &tmp, 0x90);
    old = pt_GetMatrixOld();
    if (old != &tmp2) memcpy(old, &tmp2, 0x90);
    AfterMatrixReAlloc();
}

extern "C" void fn_8010FA1C(OBJ* self, unsigned long flag) {
    MTH_tt_TrMatrix tmp;
    MTH_tt_TrMatrix tmp2;
    if (&tmp != self->cur) memcpy(&tmp, self->cur, 0x90);
    MTH_tt_TrMatrix* init = self->pt_GetMatrixInit();
    if (&tmp2 != init) memcpy(&tmp2, init, 0x90);
    if (flag) self->f14 |= 0x100;
    else self->f14 &= ~0x100ul;
    self->AllocMatrix(&tmp);
    self->SetMatrix(&tmp, 1, 1);
    self->SetMatrixInit(&tmp2);
    if (flag) {
        if (lbl_8054DD84->u32_SearchOldPosAbleObject(self) == 0xFFFFFFFFul) lbl_8054DD84->SetOldPosAble(self);
    } else {
        unsigned long idx = lbl_8054DD84->u32_SearchOldPosAbleObject(self);
        if (idx != 0xFFFFFFFFul) fn_800721E8(lbl_8054DD84, self, idx);
    }
    self->AfterMatrixReAlloc();
}

extern "C" void fn_8010FB3C(OBJ* self, const MTH_tt_TrMatrix* m) {
    MTH_tt_TrMatrix* init = self->pt_GetMatrixInit();
    if (init != m) memcpy(init, m, 0x90);
    init = self->pt_GetMatrixInit();
    MTH_TrMatrixOrthonormalizeWithEpsilon(init, 0.00001f);
    self->f10 &= ~0x333ul;
}

void OBJ::SetMatrixInit(const MTH_tt_TrMatrix* m) {
    OBJHie* h = hie;
    if (h && h->f0) {
        MTH_tt_TrMatrix tmp;
        MTH_tt_TrMatrix tmp2;
        MTH_tt_TrMatrix* world = fn_8006D108(h->f0, 1, 1);
        MTH_TrMatrixInvert(&tmp, world);
        MTH_TrMatrixMul(&tmp2, m, &tmp);
        fn_8010FB3C(this, &tmp2);
    } else {
        fn_8010FB3C(this, m);
    }
}

void OBJ::SetMatrix(const MTH_tt_TrMatrix* m, unsigned long computeLocal, unsigned long unvalidate) {
    if (f18 & 0x08000000) {
        if (unvalidate) fn_801109FC(this, 0, 1);
        else f18 &= ~0x08000000ul;
    }
    f10 &= ~0xAAAul;
    if (cur != m) memcpy(cur, m, 0x90);
    MarkDisplayMatrixChange(0);
    if (unvalidate) HieUnvalidateChildren(1, 0);
    if (computeLocal) HieComputeLocalWithGlobal();
    if ((f14 & 0x02000000) && !(f18 & 0x80)) DirtyPos();
}

void OBJ::MarkDisplayMatrixChange(unsigned long flag) {
    if (!(f18 & 0x400)) {
        lbl_8054DD84->AddToListObjectsMatrixChange(this, flag);
    } else if (flag) {
        f18 |= 0x200;
    }
    if (f94 && !(f18 & 0x40)) fn_80072608(lbl_8054DD84, this);
}

void OBJ::SetLocalMatrix(const MTH_tt_TrMatrix* m) {
    OBJHie* h = hie;
    f10 &= ~0x555ul;
    MTH_tt_TrMatrix* local = h ? h->local : 0;
    if (local != m) memcpy(local, m, 0x90);
    MarkDisplayMatrixChange(0);
    f18 |= 0x08000000;
    HieUnvalidateChildren(1, 0);
    if ((f14 & 0x02000000) && !(f18 & 0x80)) DirtyPos();
}

void OBJ::SetMatrixTranslation(const MTH_tt_Vector3* v, unsigned long computeLocal, unsigned long unvalidate) {
    if (f18 & 0x08000000) {
        if (unvalidate) fn_801109FC(this, 1, 1);
        else f18 &= ~0x08000000ul;
    }
    f10 &= ~0xA0ul;
    fn_80085FBC(cur, v);
    MarkDisplayMatrixChange(0);
    if (unvalidate) HieUnvalidateChildren(1, 0);
    if (computeLocal) HieComputeLocalTranslationWithGlobal();
    if ((f14 & 0x02000000) && !(f18 & 0x80)) DirtyPos();
}

extern "C" void fn_8010FF28(OBJ* self, const MTH_tt_Matrix44* m, unsigned long computeLocal, unsigned long unvalidate) {
    if (self->f18 & 0x08000000) {
        if (unvalidate) fn_801109FC(self, 1, 1);
        else self->f18 &= ~0x08000000ul;
    }
    self->f10 &= ~0xAul;
    MTH_TrMatrixSetRotation(self->cur, m);
    self->MarkDisplayMatrixChange(0);
    if (unvalidate) self->HieUnvalidateChildren(1, 0);
    if (computeLocal) self->HieComputeLocalWithGlobal();
    if ((self->f14 & 0x02000000) && !(self->f18 & 0x80)) self->DirtyPos();
}

void OBJ::SetMatrixScale(const MTH_tt_Matrix44* m, unsigned long computeLocal, unsigned long unvalidate) {
    if (f18 & 0x08000000) {
        if (unvalidate) fn_801109FC(this, 1, 1);
        else f18 &= ~0x08000000ul;
    }
    f10 &= ~0xA00ul;
    fn_80085FF8(cur, m);
    MarkDisplayMatrixChange(1);
    if (unvalidate) HieUnvalidateChildren(1, 1);
    if (computeLocal) HieComputeLocalWithGlobal();
    if ((f14 & 0x02000000) && !(f18 & 0x80)) DirtyPos();
}

void OBJ::SetLocalMatrixTranslation(const MTH_tt_Vector3* v) {
    fn_80085FBC(hie ? hie->local : 0, v);
    f10 &= ~0x50ul;
    MarkDisplayMatrixChange(0);
    f18 |= 0x08000000;
    HieUnvalidateChildren(1, 0);
}

void OBJ::SetLocalMatrixRotation(const MTH_tt_Matrix44* m) {
    MTH_TrMatrixSetRotation(hie ? hie->local : 0, m);
    f10 &= ~0x5ul;
    MarkDisplayMatrixChange(0);
    f18 |= 0x08000000;
    HieUnvalidateChildren(1, 0);
}

void OBJ::SetLocalMatrixScale(const MTH_tt_Matrix44* m) {
    fn_80085FF8(hie ? hie->local : 0, m);
    f10 &= ~0x500ul;
    MarkDisplayMatrixChange(1);
    f18 |= 0x08000000;
    HieUnvalidateChildren(1, 1);
}

extern "C" void fn_80110254(OBJ* self) {
    if (self->f10 & 0x400) return;
    OBJHie* h = self->hie;
    self->f10 = (self->f10 & ~0x500ul) | 0x400;
    MTH_tt_TrMatrix* a = h ? h->local : 0;
    MTH_tt_TrMatrix* b = h ? h->local : 0;
    fn_80036CC0(b, (char*)a + 0x40);
    h = self->hie;
    MTH_tt_TrMatrix* l2 = h ? h->local : 0;
    unsigned long* w8c = (unsigned long*)((char*)l2 + 0x8c);
    *w8c &= ~1ul;
    self->MarkDisplayMatrixChange(1);
    self->f18 |= 0x08000000;
    self->HieUnvalidateChildren(1, 1);
}

void OBJ::RestoreMatrixFromInit() {
    if ((f10 & 0x111) == 0x111) return;
    MarkDisplayMatrixChange(0);
    OBJHie* h = hie;
    if (h && h->f0) {
        SetLocalMatrix(pt_GetMatrixInit());
    } else {
        SetMatrix(pt_GetMatrixInit(), 0, 1);
        f10 |= 0x222;
    }
    if (f14 & 0x100) {
        MTH_tt_TrMatrix* c = cur;
        MTH_tt_TrMatrix* o = pt_GetMatrixOld();
        if (o != c) memcpy(o, c, 0x90);
    }
    f10 |= 0x111;
}

void OBJ::ReinitTranslation() {
    if (!(f10 & 0x10)) {
        OBJHie* h = hie;
        if (h && h->f4) {
            SetLocalMatrixTranslation((MTH_tt_Vector3*)((char*)pt_GetMatrixInit() + 0x80));
        } else {
            SetMatrixTranslation((MTH_tt_Vector3*)((char*)pt_GetMatrixInit() + 0x80), 1, 1);
            f10 |= 0x20;
        }
        f10 |= 0x10;
    }
    if ((f14 & 0x02000000) && !(f18 & 0x80)) DirtyPos();
}

void OBJ::ReinitRotation() {
    if (!(f10 & 0x1)) {
        OBJHie* h = hie;
        if (h && h->f4) {
            SetLocalMatrixRotation((MTH_tt_Matrix44*)((char*)pt_GetMatrixInit() + 0x40));
        } else {
            fn_8010FF28(this, (MTH_tt_Matrix44*)((char*)pt_GetMatrixInit() + 0x40), 1, 1);
            f10 |= 0x2;
        }
        f10 |= 0x1;
    }
    if ((f14 & 0x02000000) && !(f18 & 0x80)) DirtyPos();
}

void OBJ::ReinitScale() {
    if (!(f10 & 0x100)) {
        MTH_tt_Matrix44 s;
        fn_8003A818(&s, pt_GetMatrixInit());
        OBJHie* h = hie;
        if (h && h->f4) {
            SetLocalMatrixScale(&s);
        } else {
            SetMatrixScale(&s, 1, 1);
            f10 |= 0x200;
        }
        f10 |= 0x100;
    }
    if ((f14 & 0x02000000) && !(f18 & 0x80)) DirtyPos();
}

void OBJ::SetMatrixOld(const MTH_tt_TrMatrix* m) {
    MTH_tt_TrMatrix* o = pt_GetMatrixOld();
    if (o != m) memcpy(o, m, 0x90);
}

// NONMATCHING: 99.4% register allocation differs (logic verified)
void OBJ::ChildAdd(OBJ* child) {
    if (!children) {
        children = (OBJChildList*)fn_800400DC(lbl_804A807C, 8, 1);
        children->count = 0;
        children->items = (OBJ**)fn_800400DC(lbl_804A807C, 0x10, 1);
    }
    for (unsigned long i = 0; i < children->count; i++) {
        if (children->items[i] == child) return;
    }
    if ((children->count & 3) == 0) {
        children->items = (OBJ**)fn_800404E8(lbl_804A807C, children->items, (children->count + 4) * 4);
    }
    OBJChildList* l = children;
    unsigned long n = l->count;
    l->items[n] = child;
    l->count = n + 1;
}

// NONMATCHING: 99.1% register allocation differs (logic verified)
void OBJ::ChildDel(OBJ* child) {
    if (!children) return;
    unsigned long zero = 0;
    for (unsigned long i = 0; i < children->count; i++) {
        if (children->items[i] == child) {
            child->hie->f4 = (OBJ*)zero;
            if (children->count > 1) {
                unsigned long j = i + 1;
                fn_802AB9F8(&children->items[i], &children->items[j], (children->count - j) * 4);
                children->count--;
            } else {
                fn_800403C4(lbl_804A807C, children->items);
                fn_800403C4(lbl_804A807C, children);
                children = (OBJChildList*)zero;
            }
            return;
        }
    }
}

void OBJ::ChildDestroy(unsigned long flag) {
    OBJChildList* l = children;
    if (!l) return;
    if (l->items) {
        for (unsigned long i = 0; i < children->count; i++) {
            OBJ* c = children->items[i];
            if (flag) {
                if (c->hie->f0 == this) c->hie->f0 = 0;
                c->hie->f4 = 0;
            } else {
                OBJHie* h = c->hie;
                if (h->f4 == h->f0) c->HieDestroy(1, 0);
                else h->f4 = 0;
            }
        }
        fn_800403C4(lbl_804A807C, children->items);
    }
    fn_800403C4(lbl_804A807C, children);
    children = 0;
}

// NONMATCHING: 97.2% register allocation of local/parent matrices differs (logic verified)
void OBJ::HieComputeGlobalWithLocal() {
    OBJHie* h = hie;
    f10 &= ~0xAAAul;
    if (h && h->f4 && (!(h->f8 & 0x10000) || lbl_8054DE78)) {
        MTH_tt_TrMatrix* local;
        MTH_tt_TrMatrix* parent;
        local = h ? h->local : 0;
        parent = fn_8006D108(h->f4, 1, 1);
        MTH_tt_TrMatrix* self = fn_8006D108(this, 0, 1);
        MTH_TrMatrixMul(self, local, parent);
        HieUnvalidateChildren(1, 0);
    }
}
