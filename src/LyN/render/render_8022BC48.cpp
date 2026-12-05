// K3D material template tail, modifier list and instance factory at 0x8022BC48-0x8022C2D8.
// Continues render_8022B7DC.cpp (K3D_material_template at 0x8022B7DC). Modifier list: head pointer at template +0x0c,
// each modifier has its vtable at +0x0, next pointer at +0x08, owning template at +0x0c.
// The original unit is K3D_material_template_instantiate.cpp: its static initializer
// __sinit_\K3D_material_template_instantiate_cpp (0x8022C2D8) fills the class-name table lbl_804C1570 (end of file).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern float lbl_8054F080;                       // -1.0f
extern const char* lbl_804C1570[14];             // class-name table filled by the static initializer (index 1..12)

extern "C" char* fn_80007368(void* heap);                                    // heap entry (+0x24 = user word)
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);    // heap allocation
extern "C" void* fn_80226F68(void* self, unsigned long arg);                 // K3D_material_WiiMultiTex ctor
extern "C" void* fn_80229D64(void* self);
extern "C" void* fn_80226258(void* self);
extern "C" void* fn_8022680C(void* self);
extern "C" void* fn_80228618(void* self);
extern "C" void* __ct__21K3D_material_WiiBrushFv(void* self);
extern "C" void* fn_802296B0(void* self);
extern "C" void* fn_80229FE4(void* self);
extern "C" void* fn_80225E20(void* self, unsigned long n);
extern "C" void* fn_802260CC(void* self);
extern "C" void* fn_8022648C(void* self);
extern "C" void* __ct__25K3D_material_SimpleSpriteFv(void* self);
extern "C" void InvalidateAll__33K3D_material_modifier_coloradjustFv(void* self);
int STD_strcmp(const char* a, const char* b);

// Modifier base: vtable slots named by their vtable offset (slot 0 = 0x08, the first virtual).
class K3D_material_modifier {
public:
    virtual void vf08(long flags);                  // 0x08: deleting destructor
    virtual unsigned long vf0c();                   // 0x0c: modifier id
    virtual void vf10();
    virtual void vf14();                            // 0x14: called before destruction
    virtual void vf18();                            // 0x18: apply
    virtual void vf1c();                            // 0x1c: unapply
    virtual K3D_material_modifier* vf20();          // 0x20: clone

    unsigned long w04;
    K3D_material_modifier* next;                    // 0x08
    void* owner;                                    // 0x0c
};

// Template base (layout as in render_8022B7DC.cpp): modifier list head at +0x0c.
class K3D_material_template {
public:
    virtual void vf08(long flags);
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
    virtual void vf34(unsigned long a, unsigned long b);   // 0x34: sub-texture reset

    void ReinitSubTex(unsigned long a, unsigned long b);
    K3D_material_modifier* po_AddModifier(K3D_material_modifier* m);
    void ApplyModifiers();
    void UnapplyModifiers();
    void DestroyModifiers();
    K3D_material_modifier* po_GetModifier(unsigned long id);
    void DuplicateModifiers(K3D_material_template* src);
    void InvalidateColorAdjust();

    unsigned long w04;
    unsigned char b08;
    K3D_material_modifier* modHead;                 // 0x0c
};

// Heap entry at lbl_804A807C: a small stack of user words (depth at +0x20, current user word at +0x24).
struct K3D_heapEntry_ { unsigned long slot[8]; long depth; unsigned long user; };

extern "C" unsigned long fn_8022BC48(void* self) { return 0xFFFFFFFF; }
extern "C" unsigned char fn_8022BC50(void* self) { return 0xff; }
extern "C" float fn_8022BC58(void* self, unsigned long id, unsigned long sub) { return lbl_8054F080; }
extern "C" void fn_8022BC60(void* self, unsigned long id, unsigned long sub, float v, unsigned long flags) {}
extern "C" void fn_8022BC64(void* self, unsigned long id, unsigned long sub, float a, float b, unsigned long flags) {}
extern "C" unsigned long fn_8022BC68(void* self, unsigned long id, unsigned long sub) { return 0xFFFFFFFF; }
extern "C" void fn_8022BC70(void* self, unsigned long id, unsigned long sub, unsigned long v) {}
extern "C" void* fn_8022BC74(void* self, unsigned long id, unsigned long sub) { return (void*)-1; }

void K3D_material_template::ReinitSubTex(unsigned long a, unsigned long b) {
    vf34(a, b);
}

extern "C" void fn_8022BC8C(void* self) {}

K3D_material_modifier* K3D_material_template::po_AddModifier(K3D_material_modifier* m) {
    K3D_material_modifier* found = po_GetModifier(m->vf0c());
    if (found) return found;
    if (modHead == 0) {
        modHead = m;
    } else {
        K3D_material_modifier* last = modHead;
        while (last->next) last = last->next;
        last->next = m;
    }
    m->owner = this;
    return m;
}

void K3D_material_template::ApplyModifiers() {
    for (K3D_material_modifier* m = modHead; m; m = m->next) m->vf18();
}

void K3D_material_template::UnapplyModifiers() {
    for (K3D_material_modifier* m = modHead; m; m = m->next) m->vf1c();
}

void K3D_material_template::DestroyModifiers() {
    K3D_material_modifier* next;
    K3D_material_modifier* cur = modHead;
    next = cur;
    while (next) {
        next = cur->next;
        cur->vf14();
        if (cur) cur->vf08(1);
        cur = next;
    }
}

K3D_material_modifier* K3D_material_template::po_GetModifier(unsigned long id) {
    for (K3D_material_modifier* m = modHead; m; m = m->next) {
        if (id == m->vf0c()) return m;
    }
    return 0;
}

void K3D_material_template::DuplicateModifiers(K3D_material_template* src) {
    for (K3D_material_modifier* m = src->modHead; m; m = m->next) {
        po_AddModifier(m->vf20());
    }
    K3D_material_modifier* g = src->po_GetModifier(1);
    if (g) InvalidateAll__33K3D_material_modifier_coloradjustFv(g);
}

void K3D_material_template::InvalidateColorAdjust() {
    K3D_material_modifier* g = po_GetModifier(1);
    if (g) InvalidateAll__33K3D_material_modifier_coloradjustFv(g);
}

extern "C" unsigned long fn_8022BF34(void* self) { return 0; }

// Heap helper: allocation with the current user word, as every case of the factory does.
inline void* K3D_heapAlloc_(unsigned long size) {
    K3D_heapEntry_* e = (K3D_heapEntry_*)fn_80007368(lbl_804A807C);
    return fn_800400DC(lbl_804A807C, size, (void*)e->user);
}

// Factory: pushes user word 1, builds one object by kind (1..12, others give NULL), pops the user word.
K3D_material_template* K3D_material_template_Instansiate(unsigned long kind) {
    K3D_material_template* p;
    K3D_heapEntry_* e = (K3D_heapEntry_*)fn_80007368(lbl_804A807C);
    e->user = 1;
    long d = e->depth + 1;
    e->depth = d;
    e->slot[d] = 1;
    switch (kind) {
    case 1:
        p = (K3D_material_template*)K3D_heapAlloc_(0x2c);
        if (p) p = (K3D_material_template*)fn_80226F68(p, 4);
        break;
    case 2:
        p = (K3D_material_template*)K3D_heapAlloc_(0x30);
        if (p) p = (K3D_material_template*)fn_80229D64(p);
        break;
    case 3:
        p = (K3D_material_template*)K3D_heapAlloc_(0x2c);
        if (p) p = (K3D_material_template*)fn_80226258(p);
        break;
    case 4:
        p = (K3D_material_template*)K3D_heapAlloc_(0x30);
        if (p) p = (K3D_material_template*)fn_8022680C(p);
        break;
    case 5:
        p = (K3D_material_template*)K3D_heapAlloc_(0x4c);
        if (p) p = (K3D_material_template*)fn_80228618(p);
        break;
    case 6:
        p = (K3D_material_template*)K3D_heapAlloc_(0x194);
        if (p) p = (K3D_material_template*)__ct__21K3D_material_WiiBrushFv(p);
        break;
    case 7:
        p = (K3D_material_template*)K3D_heapAlloc_(0x13c);
        if (p) p = (K3D_material_template*)fn_802296B0(p);
        break;
    case 8:
        p = (K3D_material_template*)K3D_heapAlloc_(0x118);
        if (p) p = (K3D_material_template*)fn_80229FE4(p);
        break;
    case 9:
        p = (K3D_material_template*)K3D_heapAlloc_(0x50);
        if (p) p = (K3D_material_template*)fn_80225E20(p, 1);
        break;
    case 10:
        p = (K3D_material_template*)K3D_heapAlloc_(0x50);
        if (p) p = (K3D_material_template*)fn_802260CC(p);
        break;
    case 11:
        p = (K3D_material_template*)K3D_heapAlloc_(0x44);
        if (p) p = (K3D_material_template*)fn_8022648C(p);
        break;
    case 12:
        p = (K3D_material_template*)K3D_heapAlloc_(0x1a8);
        if (p) p = (K3D_material_template*)__ct__25K3D_material_SimpleSpriteFv(p);
        break;
    default:
        p = 0;
        break;
    }
    e = (K3D_heapEntry_*)fn_80007368(lbl_804A807C);
    long top = e->depth;
    if (top == 0) {
        e->user = 0;
        e->depth = -1;
    } else {
        long below = top - 1;
        e->depth = below;
        e->user = e->slot[below];
    }
    return p;
}

// Lookup of a class name in lbl_804C1570 (index 1..12); a match returns the new object.
extern "C" K3D_material_template* fn_8022C26C(const char* name) {
    for (long i = 1; i < 13; i++) {
        if (STD_strcmp(name, lbl_804C1570[i]) == 0) return K3D_material_template_Instansiate(i);
    }
    return 0;
}

// Class-name sources of the table (static members; the unnamed ones are the same getter of other material classes).
class K3D_material_WiiMultiTex { public: static const char* spstr_GetClassName(); };
class K3D_material_WiiPaint { public: static const char* spstr_GetClassName(); };
class K3D_material_WiiBrush { public: static const char* spstr_GetClassName(); };
class K3D_material_WiiRefraction { public: static const char* spstr_GetClassName(); };
class K3D_material_WiiCartoon { public: static const char* spstr_GetClassName(); };
class K3D_material_SimpleSprite { public: static const char* spstr_GetClassName(); };
extern "C" const char* fn_80229E98();
extern "C" const char* fn_802263C8();
extern "C" const char* fn_80226A2C();
extern "C" const char* fn_8022A6CC();
extern "C" const char* fn_8022610C();
extern "C" const char* fn_80226748();

// Class names by K3D_material_template_Instansiate kind (0 and 13 stay NULL). Its dynamic initialization is the
// unit's __sinit_\K3D_material_template_instantiate_cpp (scored on a copy of this file named
// K3D_material_template_instantiate.cpp).
const char* lbl_804C1570[14] = {
    0,
    K3D_material_WiiMultiTex::spstr_GetClassName(),
    fn_80229E98(),
    fn_802263C8(),
    fn_80226A2C(),
    K3D_material_WiiPaint::spstr_GetClassName(),
    K3D_material_WiiBrush::spstr_GetClassName(),
    K3D_material_WiiRefraction::spstr_GetClassName(),
    fn_8022A6CC(),
    K3D_material_WiiCartoon::spstr_GetClassName(),
    fn_8022610C(),
    fn_80226748(),
    K3D_material_SimpleSprite::spstr_GetClassName(),
    0,
};
