// VIF visual list, 0x80167090-0x80168180 (packet D0484, part of a larger TU).
// VIF_tt_Visual_ = 0x18-byte entry per visual (src, n, ...); the visual list is at VIF+0x24, count at VIF+0x20.
// Most functions here are VM natives (char* pc -> pc + 4) that take the current VIF from the handle table.
#include "LyN/lyn.h"

struct BV_BoundingVolume;
struct VIF_Obj_;
struct K3D_GraphicInstance;
struct MTH_tt_TrMatrix { char pad[0x90]; };      // 4x4 transform block (TrMatrix at obj+4 in VIF objects)

#define VFN(obj, off) (((void**)*(void**)(obj))[(off) / 4])

struct VIF {
    void** vtbl;                 // +0x00
    unsigned long flags;         // +0x04 (0x01000000 set after a visual change)
    char pad08[0x18];
    unsigned long count;         // +0x20 number of visuals
    char* visuals;               // +0x24 VIF_tt_Visual_[count]
    void DestroyInstanceList(unsigned long slot);
};

struct VIF_tt_Visual_ {
    K3D_GraphicInstance* src;    // +0x00
    char pad04[4];
    unsigned long n;             // +0x08 instance count
    char pad0c[0xc];
};

struct VIF_Obj_ {               // object behind K3D_GraphicInstance::obj (virtual at +0x2C, bounding volume at +0x14)
    void** vtbl;
    char pad04[0x10];
    BV_BoundingVolume* bv;       // +0x14
};

struct K3D_GraphicInstance {
    char pad00[0x14];
    void* f14;                   // +0x14
    char pad18[0xa0];
    VIF_Obj_* obj;               // +0xB8
    char padbc[4];
    void* mat;                   // +0xC0 material
    void SetBV(BV_BoundingVolume* bv);
};

struct VIF_Key_ {               // key (visual descriptor) passed to the visual add/find helpers
    char pad00[0xa];
    unsigned short type;         // +0x0A (3 = visual)
    char pad0c[0xcc];
    VIF_Obj_* obj;               // +0xD8
    char paddc[4];
    void* mat;                   // +0xE0
};

// Engine globals (sda21 unless noted).
extern char* lbl_8054DDF0;                  // handle table: +0x2380C current VIF, +0x23810 saved slot, +0x23804 manager
extern char* lbl_8054DD84;                  // VIF manager object
extern char* lbl_8054DE18;                  // matrix stack base
extern unsigned long lbl_8054DE20;          // matrix stack byte offset (0x40 per entry)
extern unsigned long* lbl_8054DE1C;         // pointer stack
extern unsigned long lbl_8054DE24;          // pointer stack count

// VM stack helpers (pop last argument first, push result).
extern "C" long fn_8007E2C0();              // pop long
extern "C" void fn_8007E434(long);          // push long

// Engine functions.
extern "C" char* fn_80076DE4(char*, char*, unsigned long, unsigned long);
extern "C" void fn_80036CC0(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* src);      // copy 64 bytes
extern "C" void fn_8003A818(MTH_tt_Matrix44* dst, const MTH_tt_TrMatrix* src);      // TrMatrix -> matrix44
extern "C" char* fn_80169760(VIF*, long, long);       // returns a VIF item (or 0)
extern "C" void fn_80169518(VIF*, long);
extern "C" void fn_801695EC(VIF*, long);
extern "C" long fn_801696E8(VIF*, long);
extern "C" void fn_8016AAEC(VIF*, long, long, long);
extern "C" void* fn_80105190(void* inst, long v);
extern "C" VIF_Key_* fn_8010EA98(long id);             // engine object by id
extern "C" void fn_8022A8A8(void* p);
extern "C" VIF_tt_Visual_* fn_80167408(VIF* self, unsigned long id);
void* LOA_h_AddressSearchKey(const void* p, unsigned long* k);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long zero);
void LOA_AddRefToAddress(void* p, long n);

// Takes the current VIF from the handle table (decoding a handle first when bit 0 is set), then swaps the
// saved slot into the current one. Declares `VIF* cur`.
#define VIF_TAKE_CURRENT()                                                                          \
    unsigned long vfl = *(unsigned long*)(lbl_8054DDF0 + 0x2380C);                                  \
    if (vfl & 1) {                                                                                  \
        if (vfl & 0x10000) {                                                                        \
            char* vmgr = lbl_8054DD84;                                                              \
            *(char**)(lbl_8054DDF0 + 0x2380C) = fn_80076DE4(vmgr, *(char**)(vmgr + 0xc) + 0x18,     \
                (vfl & 0xFFFF0000) >> 17, (unsigned short)((vfl & 0xFFFF) >> 1));                  \
        } else {                                                                                    \
            *(char**)(lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84,                          \
                *(char**)(lbl_8054DDF0 + 0x23804) + 0x2c,                                           \
                (vfl & 0xFFFF0000) >> 17, (unsigned short)((vfl & 0xFFFF) >> 1));                  \
        }                                                                                           \
    }                                                                                               \
    VIF* cur = *(VIF**)(lbl_8054DDF0 + 0x2380C);                                                    \
    *(char**)(lbl_8054DDF0 + 0x2380C) = *(char**)(lbl_8054DDF0 + 0x23810)

// NONMATCHING: 90.9% take-current decode scheduling (clrrwi/srwi order, table base register in the else branch)
extern "C" char* fn_80167090(char* pc) {
    VIF_TAKE_CURRENT();
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    char* item = fn_80169760(cur, a, b);
    MTH_tt_Matrix44 m;
    if (item) fn_8003A818(&m, (MTH_tt_TrMatrix*)(item + 4));
    fn_80036CC0((MTH_tt_Matrix44*)(lbl_8054DE18 + lbl_8054DE20), &m);
    unsigned long n = lbl_8054DE24;
    lbl_8054DE1C[n] = (unsigned long)(lbl_8054DE18 + lbl_8054DE20);
    lbl_8054DE24 = n + 1;
    lbl_8054DE20 = lbl_8054DE20 + 0x40;
    return pc + 4;
}

void VIF_Clean_C(VIF* self, long id) {
    if (id == -1) {
        fn_80169518(self, -1);
        return;
    }
    fn_80169518(self, id);
}

// NONMATCHING: 91.8%% VIF_TAKE_CURRENT decode is scheduled differently (clrrwi/srwi order, base register)
extern "C" char* fn_801671E4(char* pc) {
    VIF_TAKE_CURRENT();
    long id = fn_8007E2C0();
    if (id == -1) {
        fn_80169518(cur, -1);
    } else {
        fn_80169518(cur, id);
    }
    return pc + 4;
}

long VIF_NumberVisualsGet_C(VIF* self) { return self->count; }

// NONMATCHING: 90.5%% VIF_TAKE_CURRENT decode is scheduled differently (clrrwi/srwi order, base register)
extern "C" char* fn_801672DC(char* pc) {
    VIF_TAKE_CURRENT();
    fn_8007E434(VIF_NumberVisualsGet_C(cur));
    return pc + 4;
}

// NONMATCHING: 90.9% early-return layout (target shares one li r3,0 exit, 2 extra instructions)
extern "C" void* fn_801673AC(VIF* self, long id) {
    VIF_tt_Visual_* item = fn_80167408(self, id);
    if (!item) return 0;
    K3D_GraphicInstance* src = item->src;
    if (!src) return 0;
    void* k = fn_80105190(src, -1);
    if (k) return LOA_h_AddressSearchKey(k, 0);
    return 0;
}

// NONMATCHING: 91.0%% VIF_TAKE_CURRENT decode is scheduled differently (clrrwi/srwi order, base register)
extern "C" char* fn_8016742C(char* pc) {
    VIF_TAKE_CURRENT();
    long id = fn_8007E2C0();
    fn_8007E434((long)fn_801673AC(cur, id));
    return pc + 4;
}

extern "C" VIF_tt_Visual_* fn_80167408(VIF* self, unsigned long id) {
    if (id < self->count) return (VIF_tt_Visual_*)(self->visuals + id * 0x18);
    return 0;
}

long VIF_Visual_InstanceNumberGet_C(VIF* self, long id) {
    VIF_tt_Visual_* item = fn_80167408(self, id);
    if (item) return item->n;
    return 0;
}

// NONMATCHING: 91.0%% VIF_TAKE_CURRENT decode is scheduled differently (clrrwi/srwi order, base register)
extern "C" char* fn_8016753C(char* pc) {
    VIF_TAKE_CURRENT();
    long id = fn_8007E2C0();
    fn_8007E434(VIF_Visual_InstanceNumberGet_C(cur, id));
    return pc + 4;
}

// NONMATCHING: 97.0% register allocation of the key/slot/new-object temporaries
extern "C" long fn_80167618(VIF* self, unsigned long slot, unsigned long key) {
    VIF_tt_Visual_* item = fn_80167408(self, slot);
    if (!item) return 0;
    VIF_Obj_* newObj = (VIF_Obj_*)LOA_pt_KeySearchRealAddress(key, 0);
    if (!newObj) return 0;
    if (item->src->obj == newObj) return 0;
    if (LOA_h_AddressSearchKey(item->src->obj, 0)) {
        VIF_Obj_* old = item->src->obj;
        ((void (*)(void*, void*, long))VFN(old, 0x2c))(old, item->src, 0);
    }
    item->src->obj = newObj;
    if (item->src->obj) {
        LOA_AddRefToAddress(item->src->obj, 1);
        VIF_Obj_* obj = item->src->obj;
        ((void (*)(void*, void*, long))VFN(obj, 0x2c))(obj, item->src, 1);
        item->src->SetBV(item->src->obj->bv);
    }
    ((void (*)(void*))VFN(self, 0x64))(self);
    self->DestroyInstanceList(slot);
    self->flags |= 0x01000000;
    return 1;
}

// NONMATCHING: 91.5%% VIF_TAKE_CURRENT decode is scheduled differently (clrrwi/srwi order, base register)
extern "C" char* fn_80167744(char* pc) {
    VIF_TAKE_CURRENT();
    long key = fn_8007E2C0();
    long slot = fn_8007E2C0();
    fn_8007E434(fn_80167618(cur, slot, key));
    return pc + 4;
}

extern "C" long fn_8016782C(VIF* self, unsigned long slot, void* mat) {
    VIF_tt_Visual_* item = fn_80167408(self, slot);
    if (!item || !item->src) return 0;
    if (item->src->mat) fn_8022A8A8(item->src->mat);
    item->src->mat = mat;
    if (mat) LOA_AddRefToAddress(mat, 1);
    self->DestroyInstanceList(slot);
    self->flags |= 0x01000000;
    return 1;
}

// NONMATCHING: 91.5%% VIF_TAKE_CURRENT decode is scheduled differently (clrrwi/srwi order, base register)
extern "C" char* fn_801678C8(char* pc) {
    VIF_TAKE_CURRENT();
    long mat = fn_8007E2C0();
    long slot = fn_8007E2C0();
    fn_8007E434(fn_8016782C(cur, slot, (void*)mat));
    return pc + 4;
}

void* VIF_Visual_MaterialGet_C(VIF* self, long id) {
    VIF_tt_Visual_* item = fn_80167408(self, id);
    if (!item || !item->src) return 0;
    return item->src->mat;
}

// NONMATCHING: 91.0%% VIF_TAKE_CURRENT decode is scheduled differently (clrrwi/srwi order, base register)
extern "C" char* fn_801679F0(char* pc) {
    VIF_TAKE_CURRENT();
    long id = fn_8007E2C0();
    fn_8007E434((long)VIF_Visual_MaterialGet_C(cur, id));
    return pc + 4;
}

extern "C" long fn_80167ACC(VIF* self, VIF_Key_* key) {
    if (!key || key->type != 3) return -1;
    for (unsigned long i = 0; i < self->count; i++) {
        VIF_tt_Visual_* item = fn_80167408(self, i);
        K3D_GraphicInstance* src = item->src;
        if (src && src->mat == key->mat && src->obj == key->obj) return i;
    }
    return -1;
}

// NONMATCHING: 91.2%% VIF_TAKE_CURRENT decode is scheduled differently (clrrwi/srwi order, base register)
extern "C" char* fn_80167B70(char* pc) {
    VIF_TAKE_CURRENT();
    fn_8007E434(fn_80167ACC(cur, fn_8010EA98(3)));
    return pc + 4;
}

// NONMATCHING: 96.5% register allocation of the item pointer across the mat/obj stores
extern "C" long fn_80167C50(VIF* self, VIF_Key_* key) {
    if (!key || key->type != 3) return -1;
    fn_801695EC(self, self->count + 1);
    VIF_tt_Visual_* item = fn_80167408(self, self->count - 1);
    item->src->mat = key->mat;
    if (item->src->mat) LOA_AddRefToAddress(item->src->mat, 1);
    item->src->obj = key->obj;
    if (item->src->obj) {
        LOA_AddRefToAddress(item->src->obj, 1);
        VIF_Obj_* obj = item->src->obj;
        ((void (*)(void*, void*, long))VFN(obj, 0x2c))(obj, item->src, 1);
        item->src->SetBV(item->src->obj->bv);
    }
    ((void (*)(void*))VFN(self, 0x64))(self);
    return self->count - 1;
}

// NONMATCHING: 91.2%% VIF_TAKE_CURRENT decode is scheduled differently (clrrwi/srwi order, base register)
extern "C" char* fn_80167D48(char* pc) {
    VIF_TAKE_CURRENT();
    fn_8007E434(fn_80167C50(cur, fn_8010EA98(3)));
    return pc + 4;
}

// NONMATCHING: 91.0%% VIF_TAKE_CURRENT decode is scheduled differently (clrrwi/srwi order, base register)
extern "C" char* fn_80167E28(char* pc) {
    VIF_TAKE_CURRENT();
    long id = fn_8007E2C0();
    fn_8007E434(fn_801696E8(cur, id));
    return pc + 4;
}

// NONMATCHING: 90.1%% VIF_TAKE_CURRENT decode is scheduled differently (clrrwi/srwi order, base register)
extern "C" char* fn_80167F04(char* pc) {
    VIF_TAKE_CURRENT();
    fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 91.4%% VIF_TAKE_CURRENT decode is scheduled differently (clrrwi/srwi order, base register)
extern "C" char* fn_80167FCC(char* pc) {
    VIF_TAKE_CURRENT();
    long c = fn_8007E2C0();
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_8016AAEC(cur, a, b, c);
    return pc + 4;
}

extern "C" void* fn_801680BC(VIF* self, long id) {
    VIF_tt_Visual_* item = fn_80167408(self, id);
    if (item) {
        if (item->src) return item->src->f14;
    }
    return 0;
}

// NONMATCHING: 91.0%% VIF_TAKE_CURRENT decode is scheduled differently (clrrwi/srwi order, base register)
extern "C" char* fn_801680FC(char* pc) {
    VIF_TAKE_CURRENT();
    long id = fn_8007E2C0();
    fn_8007E434((long)fn_801680BC(cur, id));
    return pc + 4;
}
