// OCC (occluder) object, packet D0234 (whole TU): constructor, instance factories, Destroy, dtor, Reinit,
// fn_800C4748 (vertex-count resize), render state, BV change, display matrix, Duplicate, LoadOCC callback.
// UpdateOccluderShape (800C4214) is not written yet: paired-single transform plus the TOOdynpool<BV_OOBox> allocator.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];          // K3D heap
extern void* lbl_8054DD80;                // loader handle for LoadOCC
struct K3D_FastOccluder;
class K3D_Scene {
public:
    void RemoveOccluder(K3D_FastOccluder* o);
};
struct K3D_Engine_ { char pad[0x10]; K3D_Scene* scene; };
extern K3D_Engine_* lbl_8054E090;

struct MTH_tt_Box { char pad[0x18]; };
struct LOA_tt_Ref { char pad0[4]; unsigned long size; OBJ* obj; };   // +4 size, +8 OBJ*
class BV_BoundingVolume {
public:
    void Release();
};

extern "C" void* __ct__3OCCFv(void* self);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void fn_801210A4(void* self);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_8021CD28(void* scene, void* arg, void* slot);
extern "C" void* fn_8003101C(void* loader, void* ref, void* out, long a, long b, long c);
extern "C" void* fn_801216E8(void* self, void* cursor, unsigned long len);
extern "C" void fn_801217E8(void* self, unsigned long len);
extern "C" unsigned long fn_8002C964(void** cursor, long kind, long flags);
extern "C" void fn_8002CE84(MTH_tt_Vector3* dst, void** cursor, long kind, long flags);
void MTH_pu8_LoadBoxFromBuffer(MTH_tt_Box* box, unsigned char* buf);

class OCC {
public:
    OCC();
    virtual ~OCC();
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();  virtual void vf5();
    virtual void vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();  virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(long arg);
    virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22();
    virtual void vf23(); virtual void vf24();
    virtual void* vf25(OBJ* o, MDF* m);

    static OCC* p_Callback_LoadOCC(LOA_tt_Ref* ref);
    OCC* spo_GetNewOCCInstance(OBJ* obj, MDF* mdf);
    OCC* po_GetNewInstance(OBJ* a, MDF* b);
    void Destroy(unsigned long a, unsigned long b);
    void UpdateOccluderShape();
    void Reinit();
    void UpdateRenderState(unsigned char flag);
    BV_BoundingVolume* po_UpdateBVChange(BV_BoundingVolume* unused);
    void UpdateDisplayMatrix();
    OCC* po_Duplicate(OBJ* o, unsigned long flags, MDF* m);

    unsigned long u04;                    // 0x04 (bit 0x8 = visible flag used by UpdateRenderState)
    unsigned short u08;                   // 0x08 (count below 2 selects the box path in LoadOCC)
    unsigned short type;                  // 0x0A (0x23 after the constructor)
    char pad0c[0xc];                      // 0x0C..0x17
    OBJ* obj18;                           // 0x18 (owner; spo_GetNewOCCInstance stores `this` here)
    char pad1c[4];                        // 0x1C..0x1F
    void* verts;                          // 0x20 (MTH_tt_Vector3[count], 12-byte stride)
    unsigned char count;                  // 0x24
    unsigned char lv25;                   // 0x25 (polygon point count)
    char pad26[2];                        // 0x26..0x27
    void* poly;                           // 0x28 (MTH_tt_Vector3[lv25])
    BV_BoundingVolume* bv;                // 0x2C
    K3D_FastOccluder* occ;                // 0x30 (registered in the scene)
};

// NONMATCHING: 72% vtable store is placed before the base constructor call (target calls it first)
OCC::OCC() {
    fn_80120F20(this);
    type = 0x23;
    count = 0;
    verts = 0;
    lv25 = 0;
    poly = 0;
    bv = 0;
    occ = 0;
}

OCC::~OCC() {
}

// NONMATCHING: 96% instance allocation and constructor ordering differ slightly (108 of 112 bytes)
OCC* OCC::spo_GetNewOCCInstance(OBJ* obj, MDF* mdf) {
    OCC* inst = (OCC*)obj;
    if (obj == 0) {
        inst = (OCC*)fn_800400DC(lbl_804A807C, 0x34, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        if (inst != 0) {
            inst = (OCC*)__ct__3OCCFv(inst);
        }
    }
    inst->obj18 = (OBJ*)this;
    return inst;
}

OCC* OCC::po_GetNewInstance(OBJ* a, MDF* b) {
    return ((OCC*)a)->spo_GetNewOCCInstance((OBJ*)b, b);
}

// NONMATCHING: 98% delete-this null check arrangement (192 of 188 bytes)
void OCC::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) {
        return;
    }
    if (occ != 0) {
        lbl_8054E090->scene->RemoveOccluder(occ);
        occ = 0;
    }
    if (bv != 0) {
        bv->Release();
    }
    fn_800403C4(lbl_804A807C, poly);
    fn_800403C4(lbl_804A807C, verts);
    fn_80120F5C(this, a, b);
    if (a != 0 && this != 0) {
        delete this;
    }
}

// 800C4214 UpdateOccluderShape: see the header comment, not written yet.

// NONMATCHING: 59% allocation size and register use differ, shape vcall goes through a temporary
void OCC::Reinit() {
    if (verts == 0 || count == 0) {
        count = 4;
        verts = fn_800400DC(lbl_804A807C, 4 * 0xc, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        void* shape = *(void**)((char*)obj18 + 0x90);
        if (shape != 0) {
            float o[9];
            void* vt = *(void**)((char*)shape + 4);
            typedef void (*ShapeFn)(void* self, float* out);
            ShapeFn fn = (ShapeFn)(*(void**)((char*)vt + 0x34));
            fn(shape, o);
            MTH_tt_Vector3* v = (MTH_tt_Vector3*)verts;
            fn_80017540(&v[0], o[3], o[4], o[8]);
            fn_80017540(&v[1], o[6], o[4], o[8]);
            fn_80017540(&v[2], o[6], o[7], o[8]);
            fn_80017540(&v[3], o[3], o[7], o[8]);
        } else {
            MTH_tt_Vector3* v = (MTH_tt_Vector3*)verts;
            fn_80017540(&v[0], -2.0f, -2.0f, 2.0f);
            fn_80017540(&v[1], 2.0f, -2.0f, 2.0f);
            fn_80017540(&v[2], 2.0f, 2.0f, 2.0f);
            fn_80017540(&v[3], -2.0f, 2.0f, 2.0f);
        }
    }
    fn_801210A4(this);
}

extern "C" void fn_800C4748(OCC* self, long n) {
    if (n < 3) {
        n = 3;
    }
    if (n > 10) {
        n = 10;
    }
    unsigned char old = self->count;
    unsigned char nn = (unsigned char)n;
    self->count = nn;
    if (old != nn) {
        self->verts = fn_800404E8(lbl_804A807C, self->verts, nn * 0xc);
        if (self->count > old) {
            memset((char*)self->verts + old * 0xc, 0, (self->count - old) * 0xc);
        }
    }
}

// NONMATCHING: 92% visible-flag and scene-call register use differ (192 of 196 bytes)
void OCC::UpdateRenderState(unsigned char flag) {
    OBJ* obj = obj18;
    long visible = 0;
    if ((*(unsigned long*)((char*)obj + 0x18) & 0x800) && (u04 & 0x8)) {
        visible = 1;
    }
    UpdateOccluderShape();
    if (occ != 0) {
        lbl_8054E090->scene->RemoveOccluder(occ);
        occ = 0;
    }
    if (lv25 > 3 && visible != 0) {
        struct RenderArg { void* poly; unsigned short n; unsigned short m; void* p; } arg;
        arg.poly = poly;
        arg.n = lv25;
        arg.m = *(unsigned char*)((char*)obj + 0x74);
        arg.p = (char*)obj + 0x64;
        fn_8021CD28(lbl_8054E090->scene, &arg, &occ);
    }
}

BV_BoundingVolume* OCC::po_UpdateBVChange(BV_BoundingVolume* unused) {
    vf17(2);
    return bv;
}

void OCC::UpdateDisplayMatrix() {
    vf17(2);
}

// NONMATCHING: 86% copy and allocation ordering differ (160 of 164 bytes)
OCC* OCC::po_Duplicate(OBJ* o, unsigned long flags, MDF* m) {
    OCC* dup = (OCC*)vf25(o, m);
    dup->count = count;
    dup->verts = fn_800400DC(lbl_804A807C, count * 0xc, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
    memcpy(dup->verts, verts, count * 0xc);
    fn_8012107C(this, o, dup, flags);
    return dup;
}

// NONMATCHING: 94% load path; UpdateOccluderShape is not written yet, only declared
OCC* OCC::p_Callback_LoadOCC(LOA_tt_Ref* ref) {
    unsigned long tmp;
    void* cursor = fn_8003101C(lbl_8054DD80, ref, &tmp, 0, 0, -1);
    if (cursor == 0) {
        return 0;
    }
    OCC* inst = ((OCC*)ref->obj)->spo_GetNewOCCInstance(0, 0);
    cursor = fn_801216E8(inst, cursor, ref->size);
    if (cursor == 0) {
        if (inst != 0) {
            delete inst;
        }
        return 0;
    }
    if (inst->u08 < 2) {
        MTH_tt_Box box;
        MTH_pu8_LoadBoxFromBuffer(&box, (unsigned char*)cursor);
    } else {
        unsigned long n = fn_8002C964(&cursor, 2, 0);
        inst->count = (unsigned char)n;
        inst->verts = fn_800404E8(lbl_804A807C, inst->verts, inst->count * 0xc);
        for (unsigned long i = 0; i < inst->count; i++) {
            fn_8002CE84((MTH_tt_Vector3*)((char*)inst->verts + i * 0xc), &cursor, 2, 0);
        }
        inst->UpdateOccluderShape();
    }
    fn_801217E8(inst, ref->size);
    return inst;
}
