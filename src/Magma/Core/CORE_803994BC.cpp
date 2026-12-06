// Magma core (packet D0576, flags mode core): accessors and small compare/attach helpers of a 2-word-header class.
// Objects: the 8 bytes before the field are the class header (vptr and one more word); the field lives at +8.
#include "mgm_mode_core.h"

extern void* lbl_80550E9C;                         // class id / object pointer globals (4 bytes, @sda21)
extern void* lbl_80550EA0;
extern void* lbl_80550EA4;

struct MgmObj8 { char pad[8]; unsigned long f8; };
struct MgmVt {                                     // virtual slots: (offset - 8) / 4
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* v3(void* id);                    // slot 0x14: QueryInterface-style lookup
};

extern "C" {
void* fn_80398B08(void* self, void* id);           // out-of-line tail targets (return self)
void* fn_80398B1C(void* self, void* id);
void fn_80398B30(void* self, void* item);
void* fn_8039B2B0(unsigned long size);             // allocation of 12 bytes (heap alloc)
void* fn_8039B258(unsigned long size);
void* fn_8039B284(unsigned long size);
void* fn_80396CD0(void* mem, void* src);           // placement init of a 12-byte node
void* fn_80396C00(void* mem, void* src);
void* fn_80396B30(void* mem, void* src);
}

// 0x803994BC: attach (tail call to the base class unless the id is the class id; returns self)
extern "C" void* fn_803994BC(void* self, void* id) {
    if (id == lbl_80550E9C) return self;
    return fn_80398B1C(self, id);
}

// 0x803994D4: is the same field value as the object reported by v3(class id)
extern "C" bool fn_803994D4(MgmObj8* self, void* p) {
    void* o;
    if (p) o = ((MgmVt*)p)->v3(lbl_80550E9C);
    else o = 0;
    if (!o) return 0;
    unsigned long a = ((MgmObj8*)o)->f8;
    return (self->f8 - a) == 0;
}

// 0x80399548: allocate a 12-byte node from p+8 and attach it to self
extern "C" void fn_80399548(void* self, void* p) {
    void* n = fn_8039B2B0(12);
    void* r = n;
    if (n) r = fn_80396CD0(n, (char*)p + 8);
    fn_80398B30(self, r);
}

// 0x8039959C: empty
extern "C" void fn_8039959C() {}

// 0x803995A0: class id of the global
extern "C" void* fn_803995A0() { return lbl_80550E9C; }

// 0x803995A8: address of the field
extern "C" void* fn_803995A8(void* self) { return (char*)self + 8; }

// 0x803995B0: store the first word of p into the field
extern "C" void fn_803995B0(MgmObj8* self, unsigned long* p) { self->f8 = *p; }

// 0x803995BC: field equals the first word of p
extern "C" bool fn_803995BC(MgmObj8* self, unsigned long* p) {
    unsigned long a = self->f8;
    return (*p - a) == 0;
}

// 0x803995D4: class id global (second copy)
extern "C" void* fn_803995D4() { return lbl_80550EA0; }

// 0x803995DC / 0x803995F4: attach unless the id is the class id (returns self)
extern "C" void* fn_803995DC(void* self, void* id) {
    if (id == lbl_80550EA0) return self;
    return fn_80398B08(self, id);
}
extern "C" void* fn_803995F4(void* self, void* id) {
    if (id == lbl_80550EA0) return self;
    return fn_80398B1C(self, id);
}

// 0x8039960C: field equals the field of the object reported by v3(class id 0x80550EA0)
extern "C" bool fn_8039960C(MgmObj8* self, void* p) {
    void* o;
    if (p) o = ((MgmVt*)p)->v3(lbl_80550EA0);
    else o = 0;
    if (!o) return 0;
    unsigned long a = ((MgmObj8*)o)->f8;
    return (self->f8 - a) == 0;
}

// 0x80399680: allocate a 12-byte node from p+8 and attach it to self
extern "C" void fn_80399680(void* self, void* p) {
    void* n = fn_8039B284(12);
    void* r = n;
    if (n) r = fn_80396C00(n, (char*)p + 8);
    fn_80398B30(self, r);
}

// 0x803996D4: empty
extern "C" void fn_803996D4() {}

// 0x803996D8: class id global (second copy)
extern "C" void* fn_803996D8() { return lbl_80550EA0; }

// 0x803996E0: address of the field
extern "C" void* fn_803996E0(void* self) { return (char*)self + 8; }

// 0x803996E8: store the first word of p into the field
extern "C" void fn_803996E8(MgmObj8* self, unsigned long* p) { self->f8 = *p; }

// 0x803996F4: field equals the first word of p
extern "C" bool fn_803996F4(MgmObj8* self, unsigned long* p) {
    unsigned long a = self->f8;
    return (*p - a) == 0;
}

// 0x8039970C: class id global (third copy)
extern "C" void* fn_8039970C() { return lbl_80550EA4; }

// 0x80399714 / 0x8039972C: attach unless the id is the class id (returns self)
extern "C" void* fn_80399714(void* self, void* id) {
    if (id == lbl_80550EA4) return self;
    return fn_80398B08(self, id);
}
extern "C" void* fn_8039972C(void* self, void* id) {
    if (id == lbl_80550EA4) return self;
    return fn_80398B1C(self, id);
}

// 0x80399744: field equals the field of the object reported by v3(class id 0x80550EA4)
extern "C" bool fn_80399744(MgmObj8* self, void* p) {
    void* o;
    if (p) o = ((MgmVt*)p)->v3(lbl_80550EA4);
    else o = 0;
    if (!o) return 0;
    unsigned long a = ((MgmObj8*)o)->f8;
    return (self->f8 - a) == 0;
}

// 0x803997B8: allocate a 12-byte node from p+8 and attach it to self
extern "C" void fn_803997B8(void* self, void* p) {
    void* n = fn_8039B258(12);
    void* r = n;
    if (n) r = fn_80396B30(n, (char*)p + 8);
    fn_80398B30(self, r);
}

// 0x8039980C: empty
extern "C" void fn_8039980C() {}

// 0x80399810: class id global (fourth copy)
extern "C" void* fn_80399810() { return lbl_80550EA4; }
