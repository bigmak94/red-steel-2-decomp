// Magma core (packet D0575, flags mode core): accessors and compare/attach helpers of a 2-word-header class.
// Same class shape as CORE_803994BC.cpp (D0576): the 8 bytes before the field are the class header, the field lives at +8.
#include "mgm_mode_core.h"

extern void* lbl_80550E94;                         // class id globals (4 bytes, @sda21)
extern void* lbl_80550E98;
extern void* lbl_80550E9C;

struct MgmObj8 { char pad[8]; unsigned long f8; };
struct MgmF8 { char pad[8]; float f8; };
struct MgmVt {                                     // virtual slots: (offset - 8) / 4
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* v3(void* id);                    // slot 0x14: QueryInterface-style lookup
};

extern "C" {
void* fn_80398B08(void* self, void* id);           // out-of-line tail targets (return self)
void* fn_80398B1C(void* self, void* id);
void fn_80398B30(void* self, void* item);
void* fn_8039B308(unsigned long size);             // allocation of 12 bytes (heap alloc)
void* fn_8039B2DC(unsigned long size);
void* fn_80396E70(void* mem, void* src);           // placement init of a 12-byte node
void* fn_80396DA0(void* mem, void* src);
}

// 0x80399200: address of the field
extern "C" void* fn_80399200(void* self) { return (char*)self + 8; }

// 0x80399208: store a float into the field
extern "C" void fn_80399208(MgmF8* self, float* p) { self->f8 = *p; }

// 0x80399214: float field equals *p
extern "C" bool fn_80399214(MgmF8* self, float* p) { return self->f8 == *p; }

// 0x8039922C: class id global (first copy)
extern "C" void* fn_8039922C() { return lbl_80550E94; }

// 0x80399234 / 0x8039924C: attach unless the id is the class id (returns self)
extern "C" void* fn_80399234(void* self, void* id) {
    if (id == lbl_80550E94) return self;
    return fn_80398B08(self, id);
}
extern "C" void* fn_8039924C(void* self, void* id) {
    if (id == lbl_80550E94) return self;
    return fn_80398B1C(self, id);
}

// 0x80399264: field equals the field of the object reported by v3(class id 0x80550E94)
extern "C" bool fn_80399264(MgmObj8* self, void* p) {
    void* o;
    if (p) o = ((MgmVt*)p)->v3(lbl_80550E94);
    else o = 0;
    if (!o) return 0;
    unsigned long a = ((MgmObj8*)o)->f8;
    return (self->f8 - a) == 0;
}

// 0x803992D8: allocate a 12-byte node from p+8 and attach it to self
extern "C" void fn_803992D8(void* self, void* p) {
    void* n = fn_8039B308(12);
    void* r = n;
    if (n) r = fn_80396E70(n, (char*)p + 8);
    fn_80398B30(self, r);
}

// 0x8039932C: empty
extern "C" void fn_8039932C() {}

// 0x80399330: class id global (second copy)
extern "C" void* fn_80399330() { return lbl_80550E94; }

// 0x80399338: address of the field
extern "C" void* fn_80399338(void* self) { return (char*)self + 8; }

// 0x80399340: store the first word of p into the field
extern "C" void fn_80399340(MgmObj8* self, unsigned long* p) { self->f8 = *p; }

// 0x8039934C: field equals the first word of p
extern "C" bool fn_8039934C(MgmObj8* self, unsigned long* p) {
    unsigned long a = self->f8;
    return (*p - a) == 0;
}

// 0x80399364: class id global (second id)
extern "C" void* fn_80399364() { return lbl_80550E98; }

// 0x8039936C / 0x80399384: attach unless the id is the class id (returns self)
extern "C" void* fn_8039936C(void* self, void* id) {
    if (id == lbl_80550E98) return self;
    return fn_80398B08(self, id);
}
extern "C" void* fn_80399384(void* self, void* id) {
    if (id == lbl_80550E98) return self;
    return fn_80398B1C(self, id);
}

// 0x8039939C: field equals the field of the object reported by v3(class id 0x80550E98)
extern "C" bool fn_8039939C(MgmObj8* self, void* p) {
    void* o;
    if (p) o = ((MgmVt*)p)->v3(lbl_80550E98);
    else o = 0;
    if (!o) return 0;
    unsigned long a = ((MgmObj8*)o)->f8;
    return (self->f8 - a) == 0;
}

// 0x80399410: allocate a 12-byte node from p+8 and attach it to self
extern "C" void fn_80399410(void* self, void* p) {
    void* n = fn_8039B2DC(12);
    void* r = n;
    if (n) r = fn_80396DA0(n, (char*)p + 8);
    fn_80398B30(self, r);
}

// 0x80399464: empty
extern "C" void fn_80399464() {}

// 0x80399468: class id global (second id)
extern "C" void* fn_80399468() { return lbl_80550E98; }

// 0x80399470: address of the field
extern "C" void* fn_80399470(void* self) { return (char*)self + 8; }

// 0x80399478: store the first word of p into the field
extern "C" void fn_80399478(MgmObj8* self, unsigned long* p) { self->f8 = *p; }

// 0x80399484: field equals the first word of p
extern "C" bool fn_80399484(MgmObj8* self, unsigned long* p) {
    unsigned long a = self->f8;
    return (*p - a) == 0;
}

// 0x8039949C: class id global (third id)
extern "C" void* fn_8039949C() { return lbl_80550E9C; }

// 0x803994A4: attach unless the id is the class id (returns self)
extern "C" void* fn_803994A4(void* self, void* id) {
    if (id == lbl_80550E9C) return self;
    return fn_80398B08(self, id);
}
