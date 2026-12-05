// WOR/ViD engine lists (LyN): ViD list creation / emptying / filling, OBJ list insert and remove,
// script-list bits, apply-list bookkeeping, CamFX lists, plus the SLib_S and CAMOrder destructors.
// Packet D0486, main.dol 8007123C-80072114.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x100];                 // engine heap
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_801BD904(void* self, short flag);
extern "C" int fn_80025094(void* list, unsigned long stride, unsigned long max, long flag);
extern "C" void fn_80025120(void* list);
extern "C" void fn_80025170(void* list);
extern "C" void fn_800251D8(void* list);
extern "C" void fn_80025230(void* list, const void* elem);
extern "C" void fn_80025548(void* list, unsigned long idx);
extern "C" unsigned long fn_80113520(struct OBJ* o);
void MEM_M_PushExt(unsigned long n);
void MEM_M_PopExt();

struct OBJ {
    char p00[0x14];
    unsigned long f14;                           // +0x14 flags
    unsigned long f18;                           // +0x18 flags
    char p1C[0x28 - 0x1C];
    unsigned char b28;                           // +0x28 apply-able index
    unsigned char b29;                           // +0x29 apply-always index
    char p2A[0x38 - 0x2A];
    unsigned long f38;                           // +0x38 ray-cast flag/pointer
    char p3C[0x60 - 0x3C];
    unsigned long f60;                           // +0x60 dyn id (top byte)
    char p64[0x7A - 0x64];
    unsigned short h7A;                          // +0x7A script list bits (source)
    unsigned short h7C;                          // +0x7C script list bits (current)
    void ResetDynID();
};

// list header (16 bytes): data, element stride, capacity, count
struct ViD_List { char* data; unsigned long stride; unsigned long max; unsigned long count; };
// 0x14-byte apply entry: list header + one word
struct ViD_ApplyEntry { ViD_List list; unsigned long extra; };

// world: element list at +4 (data) / +8 (stride), count at +0x10
struct WOR {
    char p00[4];
    char* data04;
    unsigned long stride08;
    char p0C[4];
    unsigned long count10;
    OBJ* po_OBJGetAt(unsigned long i);
};

// vector of OBJ* (12 bytes): data, count, max
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U max;
    long x_Add(T const& ref);
};

// CamFX element: first virtual is the deleting destructor (vtable slot at +8)
struct ViD_CamFX {
    virtual void Destroy(long flag);
};

extern "C" int fn_800714A8(void* self, unsigned long n);
extern "C" void fn_80071E4C(void* self, unsigned long n);
extern "C" int fn_80071DBC(void* self, OBJ* const* ref);

class ViD {
public:
    char p00[0x04];
    unsigned long flags4;                        // +0x04
    char p08[0x10 - 0x08];
    unsigned long count10;                       // +0x10 number of worlds
    char p14[0x18 - 0x14];
    WOR* worlds[(0x40BC - 0x18) / 4];            // +0x18 world pointers
    ViD_List list40BC;                           // +0x40BC
    char p40CC[0x40D0 - 0x40CC];
    ViD_List list40D0;                           // +0x40D0
    char p40E0[0x40E4 - 0x40E0];
    ViD_List list40E4;                           // +0x40E4
    char p40F4[0x40F8 - 0x40F4];
    ViD_List list40F8;                           // +0x40F8
    char p4108[0x4110 - 0x4108];
    ViD_List list4110;                           // +0x4110 old-pos list
    char p4120[0x4124 - 0x4120];
    ViD_List list4124;                           // +0x4124
    char p4134[0x4138 - 0x4134];
    ViD_List list4138;                           // +0x4138
    char p4148[0x414C - 0x4148];
    ViD_List list414C;                           // +0x414C
    char p415C[0x4160 - 0x415C];
    ViD_List list4160;                           // +0x4160
    char p4170[0x4174 - 0x4170];
    ViD_List list4174;                           // +0x4174
    char p4184[0x4188 - 0x4184];
    ViD_List list4188;                           // +0x4188
    char p4198[0x419C - 0x4198];
    ViD_List listDirty;                          // +0x419C dirty objects
    char p41AC[0x41B0 - 0x41AC];
    ViD_List list41B0;                           // +0x41B0
    char p41C0[0x41D0 - 0x41C0];
    ViD_List list41D0;                           // +0x41D0 render-VP able
    char p41E0[0x41E4 - 0x41E0];
    ViD_ApplyEntry applyList41E4[0x40];          // +0x41E4, indexed by obj->b28
    ViD_ApplyEntry applyList46E4[0x40];          // +0x46E4, indexed by obj->b29
    char p4BE4[0x4C04 - 0x4BE4];
    ViD_List list4C04;                           // +0x4C04 matrix-change objects
    char p4C14[0x4C18 - 0x4C14];
    ViD_List list4C18;                           // +0x4C18 raycast matrix-change objects
    char p4C28[0x4C40 - 0x4C28];
    ViD_List list4C40;                           // +0x4C40 CamFX objects
    char p4C50[0x4C54 - 0x4C50];
    TOOvector<OBJ*, unsigned long, 0> objVec4C54[16];   // +0x4C54, index 13 at +0x4CF0
    char p4D14[0x8A10 - 0x4D14];
    unsigned long counter8A10;                   // +0x8A10

    void EmptyLists(unsigned long a);
    void FillLists(unsigned long a, unsigned long b);
    void FillListsGroup();
    int b_CreateCamFXLists();
    void ClearCamFXLists();
    void OBJAllWarnSectoChanged();
    void OBJListInsert(OBJ* o);
    void OBJListRemove(OBJ* o);
    void OBJScriptListSet(OBJ* o, unsigned long bits);
    void SetApplyAble(OBJ* o);
    void ResetApplyAble(OBJ* o, unsigned long idx);
    unsigned long u32_SearchApplyAbleObject(OBJ* o, unsigned long idx);
    void SetApplyAlwaysAble(OBJ* o);
    void ResetApplyAlwaysAble(OBJ* o, unsigned long idx);
    unsigned long u32_SearchApplyAlwaysAbleObject(OBJ* o, unsigned long idx);
    void SetRenderVPAble(OBJ* o);
    unsigned long u32_SearchRenderVPAbleObject(OBJ* o);
    void SetOldPosAble(OBJ* o);
    unsigned long u32_SearchOldPosAbleObject(OBJ* o);
    void AddObjectToRayCastOptim(OBJ* o);
    void RemoveObjectFromRayCastOptim(OBJ* o);
    void RemoveToListObjectsMatrixChange(OBJ* o);
    void RemoveToListObjectsRaycastMatrixChange(OBJ* o);
    void RemoveFromListDirty(OBJ* o);
};

extern ViD* lbl_8054DD84;                        // ViD instance used by the apply-list searches (sda21)

inline OBJ* ViD_At(const ViD_List& l, unsigned long i) { return *(OBJ**)(l.data + i * l.stride); }

// ---- SLib_S destructor (deleting form) ----
class SLib_S {
public:
    ~SLib_S();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

SLib_S::~SLib_S() { fn_801BD904(this, 0); }

// ---- ViD::CreateLists: list headers and the two apply-entry arrays, then the TOOvector sizes ----
extern "C" void fn_80071298(ViD* self) {
    MEM_M_PushExt(1);
    fn_80025094(&self->list40BC, 4, 0x3E8, 1);
    fn_80025094(&self->list4160, 4, 0x4B0, 1);
    fn_80025094(&self->list4124, 4, 0x32, 1);
    fn_80025094(&self->list40D0, 4, 0x32, 1);
    fn_80025094(&self->list40E4, 4, 0x32, 1);
    fn_80025094(&self->list40F8, 4, 0x32, 1);
    fn_80025094(&self->list4174, 4, 0x32, 1);
    fn_80025094(&self->list4188, 4, 0x32, 1);
    fn_80025094(&self->list4110, 4, 0x32, 1);
    fn_80025094(&self->list41B0, 4, 0x32, 1);
    fn_80025094(&self->list4C04, 4, 0x3E8, 1);
    fn_80025094(&self->listDirty, 4, 0xC8, 1);
    fn_80025094(&self->list4C18, 4, 0x64, 1);
    fn_80025094(&self->list41D0, 4, 0x32, 1);
    fn_80025094(&self->list4138, 4, 0x1F4, 1);
    fn_80025094(&self->list414C, 4, 0x32, 1);
    for (unsigned long i = 0; i < 0x40; i++) fn_80025094(&self->applyList41E4[i], 4, 0xC8, 1);
    for (unsigned long i = 0; i < 0x40; i++) fn_80025094(&self->applyList46E4[i], 4, 0xC8, 1);
    fn_800714A8(&self->objVec4C54[13], 0x12C);
    for (unsigned long i = 0; i < 16; i++) {
        if (i != 13) fn_800714A8(&self->objVec4C54[i], 0x32);
    }
    MEM_M_PopExt();
}

// ---- TOOvector<OBJ*,Ul,0>::SetMaxSize: reallocate to n entries, clamp count ----
extern "C" int fn_800714A8(void* self, unsigned long n) {
    TOOvector<OBJ*, unsigned long, 0>* v = (TOOvector<OBJ*, unsigned long, 0>*)self;
    if (n != v->max) {
        if (v->count > n) v->count = n;
        OBJ** p = (OBJ**)fn_800404E8(lbl_804A807C, v->data, n * 4);
        if (n != 0 && p == 0) return 0;
        v->data = p;
        v->max = n;
    }
    return 1;
}

// ---- ViD::EmptyLists ----
void ViD::EmptyLists(unsigned long a) {
    MEM_M_PushExt(1);
    fn_800251D8(&list40BC);
    if (a == 0) {
        fn_800251D8(&list4160);
        fn_800251D8(&list4124);
    }
    fn_800251D8(&list40D0);
    fn_800251D8(&list40E4);
    fn_800251D8(&list40F8);
    fn_800251D8(&list4174);
    fn_800251D8(&list4188);
    fn_800251D8(&list4110);
    fn_800251D8(&list41B0);
    fn_800251D8(&list4C04);
    fn_800251D8(&listDirty);
    fn_800251D8(&list4C18);
    fn_800251D8(&list41D0);
    fn_800251D8(&list4138);
    fn_800251D8(&list414C);
    for (unsigned long i = 0; i < 0x40; i++) fn_800251D8(&applyList41E4[i]);
    for (unsigned long i = 0; i < 0x40; i++) fn_800251D8(&applyList46E4[i]);
    MEM_M_PopExt();
}

// ---- OBJ::ResetDynID ----
void OBJ::ResetDynID() {
    if ((f60 >> 24) == 2) f60 = 0;
}

// ---- ViD::FillLists ----
void ViD::FillLists(unsigned long a, unsigned long b) {
    unsigned long j;
    for (unsigned long i = 0; i < count10; i++) {
        for (j = 0; worlds[i] != 0 && j < worlds[i]->count10; j++) {
            OBJ* o = worlds[i]->po_OBJGetAt(j);
            if (o != 0 && !(o->f18 & 4)) o->f18 &= ~0x00400000UL;
        }
    }
    if (a == 0 || b == 0) {
        unsigned long e = 0;
        if (a != 0 && b == 0) e = 1;
        EmptyLists(e);
    }
    if (a != 0) {
        unsigned long j;
        for (unsigned long i = 0; i < count10; i++) {
            for (j = 0; worlds[i] != 0 && j < worlds[i]->count10; j++) {
                OBJ* o = worlds[i]->po_OBJGetAt(j);
                if (o != 0 && !(o->f18 & 4)) OBJListInsert(o);
            }
        }
    } else {
        unsigned long j;
        for (unsigned long i = 0; i < count10; i++) {
            for (j = 0; worlds[i] != 0 && j < worlds[i]->count10; j++) {
                OBJ* o = worlds[i]->po_OBJGetAt(j);
                if (o != 0) OBJListInsert(o);
            }
        }
    }
}

// ---- WOR::po_OBJGetAt ----
OBJ* WOR::po_OBJGetAt(unsigned long i) {
    return *(OBJ**)(data04 + i * stride08);
}

// ---- ViD::FillListsGroup ----
void ViD::FillListsGroup() {
    for (unsigned long i = 0; i < list4124.count; i++) {
        OBJ* o = ViD_At(list4124, i);
        if (o != 0) OBJListInsert(o);
    }
    fn_80025120(&list4124);
}

// ---- ViD::b_CreateCamFXLists ----
int ViD::b_CreateCamFXLists() {
    MEM_M_PushExt(1);
    int r = fn_80025094(&list4C40, 4, 5, 1);
    MEM_M_PopExt();
    return r;
}

// ---- ViD::ClearCamFXLists ----
void ViD::ClearCamFXLists() {
    unsigned long i;
    unsigned long n = list4C40.count;
    for (i = 0; i < n; i++) {
        ViD_CamFX* p = (ViD_CamFX*)ViD_At(list4C40, i);
        if (p != 0) p->Destroy(1);
    }
    fn_80025170(&list4C40);
}

// ---- CAMOrder destructor (deleting form) ----
class CAMOrder {
public:
    ~CAMOrder();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

CAMOrder::~CAMOrder() {}

// ---- ViD::OBJAllWarnSectoChanged: wrapping counter at +0x8A10 ----
void ViD::OBJAllWarnSectoChanged() {
    unsigned long c = counter8A10 + 1;
    counter8A10 = c;
    if (c == 0x0FFFFFFF) counter8A10 = 0;
}

// ---- ViD::OBJListInsert ----
void ViD::OBJListInsert(OBJ* o) {
    if (o == 0) return;
    if (o->f18 & 0x00400000) return;
    o->f18 |= 0x00400000;
    if (o->f18 & 0x20000000) {
        fn_80025230(&list4160, &o);
        return;
    }
    fn_80025230(&list40BC, &o);
    unsigned long r = fn_80113520(o);
    o->f14 &= ~1UL;
    o->f14 &= ~0x02000000UL;
    o->f14 &= ~0x00400000UL;
    o->f14 &= ~0x00002000UL;
    if (r & 0x10) o->f14 |= 1;
    if (r & 0x40) o->f14 |= 0x02000000;
    if (r & 0x80) o->f14 |= 0x00400000;
    if (r & 0x400) o->f14 |= 0x2000;
    if (o->f14 & 1) SetApplyAble(o);
    if (o->f14 & 0x00400000) SetApplyAlwaysAble(o);
    if (o->f14 & 0x2000) SetRenderVPAble(o);
    if (o->f14 & 0x100) SetOldPosAble(o);
    if (o->f38 != 0 && !(o->f14 & 0x10000)) AddObjectToRayCastOptim(o);
    OBJScriptListSet(o, o->h7A);
}

// ---- ViD::OBJListRemove ----
void ViD::OBJListRemove(OBJ* o) {
    if (o == 0) return;
    if (o->f18 & 0x400) RemoveToListObjectsMatrixChange(o);
    if (o->f18 & 0x40) RemoveToListObjectsRaycastMatrixChange(o);
    if (o->f18 & 0x80) RemoveFromListDirty(o);
    if (o->f18 & 0x20000000) {
        for (unsigned long i = 0; i < list4160.count; i++) {
            if (ViD_At(list4160, i) == o) {
                fn_80025548(&list4160, i);
                return;
            }
        }
        return;
    }
    for (unsigned long i = 0; i < list40BC.count; i++) {
        if (ViD_At(list40BC, i) == o) {
            fn_80025548(&list40BC, i);
            break;
        }
    }
    RemoveObjectFromRayCastOptim(o);
    OBJScriptListSet(o, 0);
    if (o->f14 & 1) {
        unsigned long idx = lbl_8054DD84->u32_SearchApplyAbleObject(o, o->b28);
        if (idx != 0xFFFFFFFF) ResetApplyAble(o, idx);
    }
    if (o->f14 & 0x00400000) {
        unsigned long idx = lbl_8054DD84->u32_SearchApplyAlwaysAbleObject(o, o->b29);
        if (idx != 0xFFFFFFFF) ResetApplyAlwaysAble(o, idx);
    }
    if (o->f14 & 0x100) {
        unsigned long idx = lbl_8054DD84->u32_SearchOldPosAbleObject(o);
        if (idx != 0xFFFFFFFF) {
            o->f14 &= ~0x100UL;
            fn_80025548(&list4110, idx);
        }
    }
    if (o->f14 & 0x2000) {
        unsigned long idx = lbl_8054DD84->u32_SearchRenderVPAbleObject(o);
        if (idx != 0xFFFFFFFF) {
            o->f14 &= ~0x2000UL;
            fn_80025548(&list41D0, idx);
        }
    }
}

// ---- ViD apply-list helper: remove o from a TOOvector (swap with last), returns 1 if found ----
extern "C" int fn_80071DBC(void* self, OBJ* const* ref) {
    TOOvector<OBJ*, unsigned long, 0>* v = (TOOvector<OBJ*, unsigned long, 0>*)self;
    if (v->count != 0) {
        OBJ** p = v->data;
        OBJ** last = p + (v->count - 1);
        for (; p <= last; p++) {
            if (*p == *ref) {
                if (p < last) *p = *last;
                fn_80071E4C(v, v->count - 1);
                return 1;
            }
        }
    }
    return 0;
}

// ---- TOOvector<OBJ*,Ul,0>::SetCount helper: set count, growing capacity when needed ----
extern "C" void fn_80071E4C(void* self, unsigned long n) {
    TOOvector<OBJ*, unsigned long, 0>* v = (TOOvector<OBJ*, unsigned long, 0>*)self;
    if (n > v->max) fn_800714A8(v, n);
    v->count = n;
}

// ---- TOOvector<OBJ*,Ul,0>::x_Add: append, return the index of the new element (-1 on failure) ----
template <class T, class U, int N>
long TOOvector<T, U, N>::x_Add(T const& ref) {
    long ok;
    if (data == 0 || count == max) {
        unsigned long lim = max * 2;
        unsigned long want = ((max * 3) >> 1) + 4;
        if (want > lim) want = lim;
        if (want < 4) want = 4;
        ok = fn_800714A8(this, want);
    } else {
        ok = 1;
    }
    if (!ok) return -1;
    data[count] = ref;
    fn_80071E4C(this, count + 1);
    return count - 1;
}

// ---- ViD::OBJScriptListSet: sync the 16 script lists to the bits of o ----
void ViD::OBJScriptListSet(OBJ* o, unsigned long bits) {
    unsigned short old = o->h7C;
    MEM_M_PushExt(1);
    long i;
    unsigned long mask;
    for (i = 0, mask = 1; i < 16; i++, mask <<= 1) {
        if ((old & mask) != (bits & mask)) {
            if (bits & mask) objVec4C54[i].x_Add(o);
            else fn_80071DBC(&objVec4C54[i], &o);
        }
    }
    MEM_M_PopExt();
    o->h7C = (unsigned short)bits;
}

// ---- ViD::SetApplyAble ----
void ViD::SetApplyAble(OBJ* o) {
    o->f14 |= 1;
    if (!(flags4 & 0x10000)) fn_80025230(&applyList41E4[o->b28], &o);
}

// ---- ViD::ResetApplyAble ----
void ViD::ResetApplyAble(OBJ* o, unsigned long idx) {
    o->f14 &= ~1UL;
    fn_80025548(&applyList41E4[o->b28], idx);
}

// ---- ViD::u32_SearchApplyAbleObject: index of o in its apply list, or -1 ----
unsigned long ViD::u32_SearchApplyAbleObject(OBJ* o, unsigned long idx) {
    ViD_ApplyEntry& e = applyList41E4[idx];
    for (unsigned long i = 0; i < e.list.count; i++) {
        if (ViD_At(e.list, i) == o) return i;
    }
    return -1;
}

// ---- ViD::SetApplyAlwaysAble ----
void ViD::SetApplyAlwaysAble(OBJ* o) {
    o->f14 |= 0x00400000;
    if (!(flags4 & 0x10000)) fn_80025230(&applyList46E4[o->b29], &o);
}
