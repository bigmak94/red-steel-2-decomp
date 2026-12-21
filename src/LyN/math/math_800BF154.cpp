// Navigation network (NET), packet D0242: constructor, instance factory, destruction, object/link
// bookkeeping (add/delete/search, rank decrease, alone-object cleanup).
// Layout (verified from the asm):
//   0x00 vptr, 0x0A u16 (5 after ctor), 0x18 owner OBJ*
//   0x20 nodes  : TOOarray of NET_tt_Node_ (stride 0x34)
//   0x34 objs   : TOOarray of u32 (stride 4), destroyed in Destroy/Reinit
//   0x48 u32
//   0x4C refs   : TOOsarray of {OBJ* key; u32 index} (stride 8), flag at 0x60
//   0x68..0x7C  six u32
// NET_tt_Node_ (0x34): OBJ* obj; NET_Vec_ links (NET_Link_ stride 0x34); float at 0x30.
// NET_Link_ (0x34): u32 rank (index into nodes); u32 a4, a8 (link tag); u32 flags; two vec3.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                                  // heap manager

extern "C" void fn_80120F20(void* self);                          // base constructor
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_801210A4(void* self);
extern "C" void fn_800C04AC(void* self);
extern "C" void* __ct__3NETFv(void* self);                        // NET::NET() (this file)
extern "C" void fn_80025028(void* v);                             // vector zero-init
extern "C" void fn_80025094(void* v, unsigned long stride, unsigned long cap, unsigned long alloc);
extern "C" void fn_800258C0(void* v, unsigned long elemSize, unsigned long cap, unsigned long alloc);
extern "C" void fn_80025884(void* v);                             // keyed vector ctor (flag at +0x14)
extern "C" void fn_80025120(void* v);                             // free data, clear
extern "C" void fn_80025044(void* v, long flag);                  // dtor (flag > 0 frees the object)
extern "C" void fn_80025170(void* v);                             // count = 0
extern "C" void fn_800254D8(void* v, unsigned long idx);          // remove at index
extern "C" unsigned long fn_80025230(void* v, const void* item);  // append, returns index
extern "C" void fn_80025B18(void* c, OBJ* obj, unsigned long* idx);
extern "C" void fn_80025C5C(void* c, OBJ* obj);                   // remove keyed record
extern "C" unsigned long* fn_80025A9C(void* c, OBJ* obj, unsigned long* idx);  // find keyed record
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                   // vec3 = 0
extern "C" void fn_802A5A10(void* p);                             // free (node heap)
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void fn_800BF864(void* self, OBJ* a, OBJ* b, unsigned long flag);
extern "C" void fn_800BFB14(void* self);

struct NET_Vec_ {                  // TOOarray layout without the destructor: data, stride, cap, count, extra
    void* data;
    unsigned long stride;
    unsigned long cap;
    unsigned long count;
    unsigned long extra;
};

// TOOarray / TOOsarray (R4 names): fn_80025028 = TOOarray::TOOarray(), fn_80025044 = TOOarray::~TOOarray(),
// fn_80025884 = TOOsarray::TOOsarray(). NET's destructor destroys these members implicitly, so they are real
// classes here (an explicit body would add a vptr reset the target does not have).
class TOOarray {
public:
    ~TOOarray();                   // fn_80025044 (not renamed yet)
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    void* data;
    unsigned long stride;
    unsigned long cap;
    unsigned long count;
    unsigned long extra;
};

class TOOsarray : public TOOarray {   // sorted/keyed array: TOOarray + fast-mode flag at +0x14
public:
    unsigned long flag;
};

struct NET_Link_ {                 // 0x34 bytes
    unsigned long rank;            // 0x00 index of the target node
    unsigned long a4;              // 0x04
    unsigned long a8;              // 0x08
    unsigned long flags;           // 0x0C (bit 0 kept by Reinit)
    MTH_tt_Vector3 v10;            // 0x10
    MTH_tt_Vector3 v1c;            // 0x1C
    char pad28[0xc];               // 0x28..0x33
};

class NET_tt_Node_ {
public:
    NET_tt_Node_() {
        fn_80025028(&links);
        fn_80025094(&links, 0x34, 0xa, 0);
    }
    ~NET_tt_Node_();
    void operator delete(void* p) { fn_802A5A10(p); }

    OBJ* obj;                      // 0x00
    NET_Vec_ links;                // 0x04 (NET_Link_, stride 0x34)
    char pad18[0x18];              // 0x18..0x2F
    float f30;                     // 0x30
};

class NET_Base_ {                  // base constructor (no vtable): runs before the NET vptr store
public:
    NET_Base_() { fn_80120F20(this); }
};

class NET : public NET_Base_ {
public:
    NET();
    virtual ~NET();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    static NET* spo_GetNewNETInstance(OBJ* obj, MDF* mdf);
    NET* po_GetNewInstance(OBJ* obj, MDF* mdf);
    void DestroyNet();
    void Destroy(unsigned long a, unsigned long b);
    void Reinit();
    unsigned long u32_AddObj(OBJ* obj);
    NET_Link_* pt_AddLink(unsigned long elem, unsigned long rank);
    void AddLinkedObjs(OBJ** objs, unsigned long n, unsigned long w);
    void AddLinkedObjObj(OBJ* a, OBJ* b, unsigned long w);
    void DeleteObj(OBJ* obj);
    unsigned long u32_ObjIsAlone(OBJ* obj);
    void DecreaseRank(unsigned long rank);
    unsigned long u32_SearchObj(OBJ* obj);
    unsigned long u32_FastSearchObj(OBJ* obj);
    unsigned long u32_SearchLinkToObj(unsigned long elem, OBJ* obj);
    NET_Link_* pt_SearchLinkNodeNode(unsigned long a, unsigned long b);
    void DestroyBox();
    void ShortResetParams();

    NET_tt_Node_* Elem(unsigned long i) {
        return (NET_tt_Node_*)((char*)nodes.data + i * nodes.stride);
    }

    char pad04[6];                 // 0x04..0x09 (base class)
    unsigned short u0a;            // 0x0A (5 after the constructor)
    char pad0c[0xc];               // 0x0C..0x17
    void* desc;                    // 0x18 (owner OBJ, set by spo_GetNewNETInstance)
    char pad1c[4];                 // 0x1C..0x1F
    TOOarray nodes;                // 0x20
    TOOarray objs;                 // 0x34
    unsigned long m48;             // 0x48
    TOOsarray refs;                // 0x4C
    char pad64[4];                 // 0x64..0x67
    unsigned long m68, m6c, m70, m74, m78, m7c;
};

NET::NET() {
    fn_80025028(&nodes);
    fn_80025028(&objs);
    fn_80025884(&refs);
    u0a = 5;
    m48 = 0;
    fn_80025094(&nodes, 0x34, 0xa, 0);
    fn_80025094(&objs, 4, 0xa, 0);
    fn_800258C0(&refs, 4, 0xa, 0);
    m68 = 0;
    m6c = 0;
    m70 = 0;
    m74 = 0;
    m78 = 0;
    m7c = 0;
}

// Static factory: allocates a NET when mdf is null, then stores obj as the owner.
NET* NET::spo_GetNewNETInstance(OBJ* obj, MDF* mdf) {
    NET* inst;
    if (mdf != 0) {
        inst = (NET*)mdf;
    } else {
        unsigned long* tab = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx;
        if (tab != 0) {
            idx = tab[*(unsigned long*)(heap + 0x388)];
        } else {
            idx = 0;
        }
        void* user = *(void**)(heap + idx * 0x2c + 0x3c);
        inst = (NET*)fn_800400DC(heap, 0x80, user);
        if (inst != 0) {
            inst = (NET*)__ct__3NETFv(inst);
        }
    }
    inst->desc = obj;
    return inst;
}

NET* NET::po_GetNewInstance(OBJ* obj, MDF* mdf) {
    return spo_GetNewNETInstance(obj, mdf);
}

void NET::DestroyNet() {
    for (unsigned long i = 0; i < nodes.count; i++) {
        fn_80025120(&Elem(i)->links);
    }
    fn_80025120(&nodes);
    fn_80025120(&refs);
}

// Deleting-dtor path: only when b == 0; a != 0 means delete this afterwards.
void NET::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        fn_80120F5C(this, a, b);
        fn_80025120(&objs);
        DestroyNet();
        DestroyBox();
        if (a != 0) {
            delete this;
        }
    }
}

// The members are destroyed implicitly: refs (TOOsarray, inline dtor -> TOOarray::~TOOarray(this, 0)),
// then objs and nodes (TOOarray::~TOOarray(this, -1)).
// NONMATCHING: 99.5% only the callee name: TOOarray::~TOOarray is still fn_80025044 in symbols.txt; logic verified
NET::~NET() {
}

void NET::Reinit() {
    NET_tt_Node_* e;
    NET_Link_* l;
    unsigned long i;
    unsigned long j;
    fn_801210A4(this);
    m78 = m7c;
    fn_80025170(&objs);
    ShortResetParams();
    for (i = 0; i < nodes.count; i++) {
        e = Elem(i);
        e->f30 = 0.0f;
        for (j = 0; j < e->links.count; j++) {
            l = (NET_Link_*)((char*)e->links.data + j * e->links.stride);
            l->a4 = l->a8;
            l->flags &= 1;
            fn_8001594C(&l->v10);
            fn_8001594C(&l->v1c);
        }
    }
    fn_800C04AC(this);
}

unsigned long NET::u32_AddObj(OBJ* obj) {
    NET_tt_Node_ tmp;
    tmp.obj = obj;
    unsigned long idx = nodes.count;
    fn_80025B18(&refs, obj, &idx);
    return fn_80025230(&nodes, &tmp);
}

NET_tt_Node_::~NET_tt_Node_() {
    fn_80025044(&links, -1);
}

NET_Link_* NET::pt_AddLink(unsigned long elem, unsigned long rank) {
    NET_tt_Node_* e = Elem(elem);
    NET_Link_ tmp;
    tmp.rank = rank;
    tmp.a4 = 0;
    tmp.a8 = 0;
    tmp.flags = 0;
    unsigned long k = fn_80025230(&e->links, &tmp);
    return (NET_Link_*)((char*)e->links.data + k * e->links.stride);
}

void NET::AddLinkedObjs(OBJ** objs, unsigned long n, unsigned long w) {
    for (unsigned long i = 0; i < n - 1; i++) {
        unsigned long a = u32_SearchObj(objs[i]);
        if (a == 0xFFFFFFFF) {
            a = u32_AddObj(objs[i]);
        }
        unsigned long b = u32_SearchObj(objs[i + 1]);
        if (b == 0xFFFFFFFF) {
            b = u32_AddObj(objs[i + 1]);
        }
        if (u32_SearchLinkToObj(a, objs[i + 1]) == 0xFFFFFFFF) {
            NET_Link_* l = pt_AddLink(a, b);
            l->a4 = w;
            l->a8 = w;
        }
    }
}

void NET::AddLinkedObjObj(OBJ* a, OBJ* b, unsigned long w) {
    OBJ* arr[2];
    arr[0] = a;
    arr[1] = b;
    AddLinkedObjs(arr, 2, w);
}

void NET::DeleteObj(OBJ* obj) {
    unsigned long idx = u32_SearchObj(obj);
    if (idx != 0xFFFFFFFF) {
        NET_tt_Node_* e = Elem(idx);
        unsigned long k = e->links.count;
        while (k-- != 0) {
            NET_Link_* l = (NET_Link_*)e->links.data;
            fn_800BF864(this, obj, Elem(l->rank)->obj, 1);
        }
    }
    if (u32_SearchObj(obj) != 0xFFFFFFFF) {
        for (unsigned long i = 0; i < nodes.count; i++) {
            NET_tt_Node_* e = Elem(i);
            unsigned long n = e->links.count;
            for (unsigned long k = 0; k < n; k++) {
                NET_Link_* l = (NET_Link_*)((char*)e->links.data + k * e->links.stride);
                if (Elem(l->rank)->obj == obj) {
                    fn_800BF864(this, e->obj, obj, 1);
                    break;
                }
            }
        }
    }
    fn_800BFB14(this);
}

// Removes the link between a and b; with flag set, drops objects left alone.
void fn_800BF864(void* self_, OBJ* a, OBJ* b, unsigned long flag) {
    NET* self = (NET*)self_;
    unsigned long* ix;
    unsigned long ia = self->u32_SearchObj(a);
    if (ia == 0xFFFFFFFF) {
        return;
    }
    NET_tt_Node_* ea = self->Elem(ia);
    unsigned long k = self->u32_SearchLinkToObj(ia, b);
    if (k == 0xFFFFFFFF) {
        return;
    }
    fn_800254D8(&ea->links, k);
    if (flag == 0) {
        return;
    }
    unsigned long x = self->u32_ObjIsAlone(a);
    if (x != 0xFFFFFFFF) {
        fn_80025120(&self->Elem(x)->links);
        fn_800254D8(&self->nodes, x);
        fn_80025C5C(&self->refs, a);
        for (unsigned long j = 0; j < self->refs.count; j++) {
            ix = (unsigned long*)((char*)self->refs.data + j * self->refs.stride + 4);
            if (*ix > x) {
                *ix = *ix - 1;
            }
        }
        self->DecreaseRank(x);
    }
    unsigned long y = self->u32_ObjIsAlone(b);
    if (y != 0xFFFFFFFF) {
        fn_80025120(&self->Elem(y)->links);
        fn_800254D8(&self->nodes, y);
        fn_80025C5C(&self->refs, b);
        for (unsigned long j = 0; j < self->refs.count; j++) {
            ix = (unsigned long*)((char*)self->refs.data + j * self->refs.stride + 4);
            if (*ix > y) {
                *ix = *ix - 1;
            }
        }
        self->DecreaseRank(y);
    }
}

unsigned long NET::u32_ObjIsAlone(OBJ* obj) {
    unsigned long idx = u32_SearchObj(obj);
    if (Elem(idx)->links.count != 0) {
        return 0xFFFFFFFF;
    }
    for (unsigned long i = 0; i < nodes.count; i++) {
        if (i != idx) {
            if (u32_SearchLinkToObj(i, obj) != 0xFFFFFFFF) {
                return 0xFFFFFFFF;
            }
        }
    }
    return idx;
}

void NET::DecreaseRank(unsigned long rank) {
    unsigned long i, j;
    for (i = 0; i < nodes.count; i++) {
        NET_tt_Node_* e = Elem(i);
        for (j = 0; j < e->links.count; j++) {
            NET_Link_* l = (NET_Link_*)((char*)e->links.data + j * e->links.stride);
            if (l->rank > rank) {
                l->rank = l->rank - 1;
            }
        }
    }
}

// Removes every object that has no links any more.
// NONMATCHING: 98.7% index and element pointer registers swapped (i is r30 and e r31, the target has them the other way
// round; every declaration order, scope and loop shape and autoperm were tried)
void fn_800BFB14(void* self_) {
    NET* self = (NET*)self_;
    unsigned long* ix;
    unsigned long i;
    for (i = 0; i < self->nodes.count; i++) {
        NET_tt_Node_* e = self->Elem(i);
        if (self->u32_ObjIsAlone(e->obj) != 0xFFFFFFFF) {
            fn_80025120(&e->links);
            fn_800254D8(&self->nodes, i);
            fn_80025C5C(&self->refs, e->obj);
            for (unsigned long j = 0; j < self->refs.count; j++) {
                ix = (unsigned long*)((char*)self->refs.data + j * self->refs.stride + 4);
                if (*ix > i) {
                    *ix = *ix - 1;
                }
            }
            self->DecreaseRank(i);
            i--;
        }
    }
}

unsigned long NET::u32_SearchObj(OBJ* obj) {
    for (unsigned long i = 0; i < nodes.count; i++) {
        if (Elem(i)->obj == obj) {
            return i;
        }
    }
    return 0xFFFFFFFF;
}

unsigned long NET::u32_FastSearchObj(OBJ* obj) {
    unsigned long* p = fn_80025A9C(&refs, obj, 0);
    if (p != 0) {
        return *p;
    }
    return 0xFFFFFFFF;
}

// The original reloads nodes.stride inside the loop (no CSE with the Elem(elem) lookup above it): the volatile read
// reproduces that; the logic is the plain search of the link whose target node owns obj.
unsigned long NET::u32_SearchLinkToObj(unsigned long elem, OBJ* obj) {
    NET_tt_Node_* e = Elem(elem);
    for (unsigned long j = 0; j < e->links.count; j++) {
        unsigned long rank = *(unsigned long*)((char*)e->links.data + j * e->links.stride);
        if (*(OBJ**)((char*)nodes.data + rank * *(volatile unsigned long*)&nodes.stride) == obj) {
            return j;
        }
    }
    return 0xFFFFFFFF;
}

NET_Link_* NET::pt_SearchLinkNodeNode(unsigned long a, unsigned long b) {
    unsigned long j = u32_SearchLinkToObj(a, Elem(b)->obj);
    if (j == 0xFFFFFFFF) {
        return 0;
    }
    NET_tt_Node_* e = Elem(a);
    return (NET_Link_*)((char*)e->links.data + j * e->links.stride);
}
