// Magma core (packet D0577, flags mode core): accessors and compare/attach helpers of a 2-word-header class
// (same class shape as CORE_803994BC.cpp / CORE_80399200.cpp): the 8 bytes before the field are the class
// header, the field lives at +8. Class ids are the globals lbl_80550EA8 / EAC / EB0.
#include "mgm_mode_core.h"

extern void* lbl_80550EA8;                         // class id globals (4 bytes, @sda21)
extern void* lbl_80550EAC;
extern void* lbl_80550EB0;

struct MgmObj8 { char pad[8]; unsigned long f8; };
struct MgmVt {                                     // virtual slots: (offset - 8) / 4
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* v3(void* id);                    // slot 0x14: QueryInterface-style lookup
};

extern "C" {
void* fn_80398B08(void* self, void* id);           // out-of-line tail targets (return self)
void* fn_80398B1C(void* self, void* id);
void fn_80398B30(void* self, void* item);
void* fn_8039B22C(unsigned long size);             // allocation of 12 bytes (heap alloc)
void* fn_8039B200(unsigned long size);
void* fn_80396A60(void* mem, void* src);           // placement init of a 12-byte node
void* fn_80396990(void* mem, void* src);
}

// 0x80399818: address of the field
extern "C" void* fn_80399818(void* self) { return (char*)self + 8; }

// 0x80399820: store the first word of p into the field
extern "C" void fn_80399820(MgmObj8* self, unsigned long* p) { self->f8 = *p; }

// 0x8039982C: field equals the first word of p
extern "C" bool fn_8039982C(MgmObj8* self, unsigned long* p) {
    unsigned long a = self->f8;
    return (*p - a) == 0;
}

// 0x80399844: class id global (first id)
extern "C" void* fn_80399844() { return lbl_80550EA8; }

// 0x8039984C / 0x80399864: attach unless the id is the class id (returns self)
extern "C" void* fn_8039984C(void* self, void* id) {
    if (id == lbl_80550EA8) return self;
    return fn_80398B08(self, id);
}
extern "C" void* fn_80399864(void* self, void* id) {
    if (id == lbl_80550EA8) return self;
    return fn_80398B1C(self, id);
}

// 0x8039987C: field equals the field of the object reported by v3(class id 0x80550EA8)
extern "C" bool fn_8039987C(MgmObj8* self, void* p) {
    void* o;
    if (p) o = ((MgmVt*)p)->v3(lbl_80550EA8);
    else o = 0;
    if (!o) return 0;
    unsigned long a = ((MgmObj8*)o)->f8;
    return (self->f8 - a) == 0;
}

// 0x803998F0: allocate a 12-byte node from p+8 and attach it to self
extern "C" void fn_803998F0(void* self, void* p) {
    void* n = fn_8039B22C(12);
    void* r = n;
    if (n) r = fn_80396A60(n, (char*)p + 8);
    fn_80398B30(self, r);
}

// 0x80399944: empty
extern "C" void fn_80399944() {}

// 0x80399948: class id global (second id)
extern "C" void* fn_80399948() { return lbl_80550EA8; }

// 0x80399950: address of the field
extern "C" void* fn_80399950(void* self) { return (char*)self + 8; }

// 0x80399958: store the first word of p into the field
extern "C" void fn_80399958(MgmObj8* self, unsigned long* p) { self->f8 = *p; }

// 0x80399964: field equals the first word of p
extern "C" bool fn_80399964(MgmObj8* self, unsigned long* p) {
    unsigned long a = self->f8;
    return (*p - a) == 0;
}

// 0x8039997C: class id global (third id)
extern "C" void* fn_8039997C() { return lbl_80550EAC; }

// 0x80399984 / 0x8039999C: attach unless the id is the class id (returns self)
extern "C" void* fn_80399984(void* self, void* id) {
    if (id == lbl_80550EAC) return self;
    return fn_80398B08(self, id);
}
extern "C" void* fn_8039999C(void* self, void* id) {
    if (id == lbl_80550EAC) return self;
    return fn_80398B1C(self, id);
}

// 0x803999B4: field equals the field of the object reported by v3(class id 0x80550EAC)
extern "C" bool fn_803999B4(MgmObj8* self, void* p) {
    void* o;
    if (p) o = ((MgmVt*)p)->v3(lbl_80550EAC);
    else o = 0;
    if (!o) return 0;
    unsigned long a = ((MgmObj8*)o)->f8;
    return (self->f8 - a) == 0;
}

// 0x80399A28: allocate a 12-byte node from p+8 and attach it to self
extern "C" void fn_80399A28(void* self, void* p) {
    void* n = fn_8039B200(12);
    void* r = n;
    if (n) r = fn_80396990(n, (char*)p + 8);
    fn_80398B30(self, r);
}

// 0x80399A7C: empty
extern "C" void fn_80399A7C() {}

// 0x80399A80: class id global (second id)
extern "C" void* fn_80399A80() { return lbl_80550EAC; }

// 0x80399A88: address of the field
extern "C" void* fn_80399A88(void* self) { return (char*)self + 8; }

// 0x80399A90: store the first word of p into the field
extern "C" void fn_80399A90(MgmObj8* self, unsigned long* p) { self->f8 = *p; }

// 0x80399A9C: field equals the first word of p
extern "C" bool fn_80399A9C(MgmObj8* self, unsigned long* p) {
    unsigned long a = self->f8;
    return (*p - a) == 0;
}

// 0x80399AB4: class id global (fourth id)
extern "C" void* fn_80399AB4() { return lbl_80550EB0; }

// 0x80399ABC: attach unless the id is the class id (returns self)
extern "C" void* fn_80399ABC(void* self, void* id) {
    if (id == lbl_80550EB0) return self;
    return fn_80398B08(self, id);
}
