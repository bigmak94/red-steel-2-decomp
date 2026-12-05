// K3D material templates at 0x8022B7DC-0x8022BC48: K3D_material_SimpleSprite (object 0x1a8, ctor
// __ct__25K3D_material_SimpleSpriteFv in another unit), its base K3D_material_template (object 0x1c,
// vtable __vt__21K3D_material_template), K3D_template_kind (feature flags "USE_*" at lbl_8042BEE0).
// Virtual slots: a call through vtable offset 8+4*i is slot i (two header words before the first entry),
// so template slot 13 (0x3c) is b_Copy, 14 (0x40) is the post-copy hook, 16/17 (0x48/0x4c) are sizes.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];             // K3D heap manager (see render_80229E98.cpp)
extern char lbl_8042BEE0[0x40];              // flag names: "USE_INSTANCING" +0x00, "USE_RLI1" +0x10,
                                             // "USE_RLI2" +0x1c, "USE_GEOM0" +0x28, "USE_GEOM1" +0x34
extern char __vt__21K3D_material_template[];
extern char __vt__17K3D_template_kind[];
extern float lbl_8054F060;                   // 0.0f (default for unknown ids)
extern float lbl_8054F080;                   // -1.0f

extern "C" void* fn_80076B78(unsigned long size);                 // allocator (0x1a8 bytes)
extern "C" void* __ct__25K3D_material_SimpleSpriteFv(void* self); // constructor, returns self
extern "C" void fn_8022CA10(void* dst, void* src);                // copies the 0x58-byte sprite block
extern "C" void fn_8006A830(void* dst, unsigned char* init, const char* name);   // feature flag init
extern "C" void fn_800403C4(void* mgr, void* p);                  // free
extern "C" void fn_80025028(void* arr);                           // texref list: init
extern "C" void fn_80025094(void* arr, long elemSize, long grow, long a);         // texref list: setup
extern "C" void fn_80025044(void* arr, long a);                   // texref list: release
extern "C" void fn_80025120(void* arr);                           // texref list: finish
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
void LOA_AddRefToAddress(void* p, long n);

struct K3D_material_template_tt_MaskInfo { unsigned long w00; };
struct F4Byte_ { unsigned char v; char pad[3]; };
struct K3D_TexrefList_ { void* data; unsigned long elemSize; unsigned long res8; unsigned long count; unsigned long res10[2]; };

// Base material template. Slots 0..12 are not used by this file (placeholders keep the indices).
class K3D_material_template {
public:
    virtual void vf08(long flags);          // slot 0: deleting destructor (Destroy passes 1)
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual long b_Copy(K3D_material_template* src, unsigned long flags);   // slot 13 (0x3c)
    virtual void vf40();                    // slot 14: post-copy hook when flags != 0
    virtual void vf44(void* list);          // slot 15: fills a texref list
    virtual unsigned long vf48();           // slot 16: object size (source side of the compare)
    virtual unsigned long vf4c();           // slot 17: object size used for the copy
    void DestroyModifiers();
    void GetMaskInfo(K3D_material_template_tt_MaskInfo& info);
    void AddTexref();

    unsigned long w04;
    unsigned char b08;
    unsigned long w0c, w10, w14, w18;
};

class K3D_material_SimpleSprite : public K3D_material_template {
public:
    long b_Copy(K3D_material_template* src, unsigned long flags);
    K3D_material_template* po_Duplicate(unsigned long flags);
    float GetFloat(unsigned long id) const;
    void SetFloat(unsigned long id, float v);

    unsigned char pad1c[0x130 - 0x1c];
    unsigned char sub130[0x188 - 0x130];    // copied by fn_8022CA10
    float f188;
    unsigned char pad18c[0x1a8 - 0x18c];
};

class K3D_template_kind {
public:
    K3D_template_kind();
    virtual void vf00();
    virtual void vf04();
    virtual void ReleaseShaders();          // slot 2 (0x10)

    unsigned char b04;                      // 0xff
    char p05[3];
    char s08[4], s0c[4], s10[4], s14[4], s18[4];
};

extern "C" unsigned long fn_8022B7DC(void* self) { return 0x1a8; }

K3D_material_template* K3D_material_SimpleSprite::po_Duplicate(unsigned long flags) {
    K3D_material_template* p = (K3D_material_template*)fn_80076B78(0x1a8);
    if (p) p = (K3D_material_template*)__ct__25K3D_material_SimpleSpriteFv(p);
    p->b_Copy(this, flags);
    return p;
}

extern "C" long fn_8022BA84(K3D_material_template* self, K3D_material_template* src, long flag);

long K3D_material_SimpleSprite::b_Copy(K3D_material_template* src, unsigned long flags) {
    if (!fn_8022BA84(this, src, flags)) return 0;
    fn_8022CA10((char*)this + 0x130, (char*)src + 0x130);
    return 1;
}

// Ids 2 and 0x10006 select the float at +0x188; any other id reads the default constant.
float K3D_material_SimpleSprite::GetFloat(unsigned long id) const {
    if (id == 2 || id == 0x10006) return f188;
    return lbl_8054F060;
}

void K3D_material_SimpleSprite::SetFloat(unsigned long id, float v) {
    if (id == 2 || id == 0x10006) f188 = v;
}

// NONMATCHING: 88.0% original keeps the name-table base in a register and gives each flag a 4-byte slot (addi folded here)
K3D_template_kind::K3D_template_kind() {
    b04 = 0xff;
    const char* names = lbl_8042BEE0;
    unsigned char def = 0xfe;
    F4Byte_ t0, t1, t2, t3, t4;
    t0.v = def;
    fn_8006A830(s08, &t0.v, names + 0x00);
    t1.v = def;
    fn_8006A830(s0c, &t1.v, names + 0x10);
    t2.v = def;
    fn_8006A830(s10, &t2.v, names + 0x1c);
    t3.v = def;
    fn_8006A830(s14, &t3.v, names + 0x28);
    t4.v = def;
    fn_8006A830(s18, &t4.v, names + 0x34);
}

// Deleting destructor: releases the shaders, then frees the object when flags > 0.
extern "C" K3D_template_kind* __dt__17K3D_template_kindFv(K3D_template_kind* self, short flags) {
    if (self) {
        *(void**)self = __vt__17K3D_template_kind;
        self->ReleaseShaders();
        if (flags > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void fn_8022B9FC(void* self) {}

extern "C" void fn_8022BA00(K3D_material_template* self) {
    *(void**)self = __vt__21K3D_material_template;
    self->w04 = 0;
    self->b08 = 0;
    self->w0c = 0;
    self->w10 = 0;
    self->w14 = 0;
    self->w18 = 0;
}

extern "C" void* fn_8022BA2C(void* self, short flags) {
    if (self && flags > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

extern "C" long fn_8022BA7C(void* self) { return 1; }

// NONMATCHING: 99.8% the size compare operands are ordered the other way round in the original
extern "C" long fn_8022BA84(K3D_material_template* self, K3D_material_template* src, long flag) {
    unsigned long srcSize = src->vf48();
    if (self->vf48() != srcSize) return 0;
    memcpy(self, src, self->vf4c());
    if (flag) self->vf40();
    return 1;
}

extern "C" void fn_8022BB34(K3D_material_template* self) {
    self->DestroyModifiers();
    if (self) self->vf08(1);
}

void K3D_material_template::GetMaskInfo(K3D_material_template_tt_MaskInfo& info) {
    info.w00 = 0;
}

void K3D_material_template::AddTexref() {
    K3D_TexrefList_ list;
    fn_80025028(&list);
    fn_80025094(&list, 4, 0xa, 0);
    this->vf44(&list);
    for (unsigned long i = 0; i < list.count; i++) {
        LOA_AddRefToAddress(*(void**)((char*)list.data + i * list.elemSize), 1);
    }
    fn_80025120(&list);
    fn_80025044(&list, -1);
}

extern "C" void fn_8022BC2C(void* self, unsigned long id, float v) {}
extern "C" void fn_8022BC30(void* self, unsigned long id, float a, float b) {}
extern "C" void fn_8022BC34(void* self, unsigned long id, float a, float b, float c, float d) {}
extern "C" void fn_8022BC38(void* self, unsigned long id, unsigned long v) {}
extern "C" void fn_8022BC3C(void* self, unsigned long id, unsigned long v) {}

extern "C" float fn_8022BC40(void* self, unsigned long id) { return lbl_8054F080; }
