// Magma core (packet D0579, flags mode core): accessors, compare/attach helpers and node allocation of a 2-word-header class.
// Same class shape as CORE_80399200.cpp / CORE_803994BC.cpp: the 8 bytes before the field are the class header, the field lives at +8.
#include "mgm_mode_core.h"

extern void* lbl_80550EBC;                         // class id globals (4 bytes, @sda21)
extern void* lbl_80550EC0;
extern void* lbl_80550EC4;

struct MgmObj8 { char pad[8]; unsigned long f8; };
struct MgmVt {                                     // virtual slots: (offset - 8) / 4
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* v3(void* id);                    // slot 0x14: QueryInterface-style lookup
};

extern "C" {
void* fn_80398B08(void* self, void* id);           // out-of-line tail targets (return self)
void* fn_80398B1C(void* self, void* id);
void fn_80398B30(void* self, void* item);
void* fn_8039B150(unsigned long size);             // allocation of 12 bytes (heap alloc, hook via lbl_8054DA18)
void* fn_8039B124(unsigned long size);
void* fn_80396650(void* mem, void* src);           // placement init of a 12-byte node
void* fn_80396568(void* mem, void* src);
}

// 0x80399E30: address of the field
extern "C" void* fn_80399E30(void* self) { return (char*)self + 8; }

// 0x80399E38: store the first word of p into the field
extern "C" void fn_80399E38(MgmObj8* self, unsigned long* p) { self->f8 = *p; }

// 0x80399E44: field equals the first word of p
extern "C" bool fn_80399E44(MgmObj8* self, unsigned long* p) {
    unsigned long a = self->f8;
    return (*p - a) == 0;
}

// 0x80399E5C: class id global (first id)
extern "C" void* fn_80399E5C() { return lbl_80550EBC; }

// 0x80399E64 / 0x80399E7C: attach unless the id is the class id (returns self)
extern "C" void* fn_80399E64(void* self, void* id) {
    if (id == lbl_80550EBC) return self;
    return fn_80398B08(self, id);
}
extern "C" void* fn_80399E7C(void* self, void* id) {
    if (id == lbl_80550EBC) return self;
    return fn_80398B1C(self, id);
}

// 0x80399E94: field equals the field of the object reported by v3(class id 0x80550EBC)
extern "C" bool fn_80399E94(MgmObj8* self, void* p) {
    void* o;
    if (p) o = ((MgmVt*)p)->v3(lbl_80550EBC);
    else o = 0;
    if (!o) return 0;
    unsigned long a = ((MgmObj8*)o)->f8;
    return (self->f8 - a) == 0;
}

// 0x80399F08: allocate a 12-byte node from p+8 and attach it to self
extern "C" void fn_80399F08(void* self, void* p) {
    void* n = fn_8039B150(12);
    void* r = n;
    if (n) r = fn_80396650(n, (char*)p + 8);
    fn_80398B30(self, r);
}

// 0x80399F5C: empty
extern "C" void fn_80399F5C() {}

// 0x80399F60: class id global (first id again, second copy)
extern "C" void* fn_80399F60() { return lbl_80550EBC; }

// 0x80399F68: address of the field
extern "C" void* fn_80399F68(void* self) { return (char*)self + 8; }

// 0x80399F70: store the first word of p into the field
extern "C" void fn_80399F70(MgmObj8* self, unsigned long* p) { self->f8 = *p; }

// 0x80399F7C: field equals the first word of p
extern "C" bool fn_80399F7C(MgmObj8* self, unsigned long* p) {
    unsigned long a = self->f8;
    return (*p - a) == 0;
}

// 0x80399F94: class id global (second id)
extern "C" void* fn_80399F94() { return lbl_80550EC0; }

// 0x80399F9C / 0x80399FB4: attach unless the id is the class id (returns self)
extern "C" void* fn_80399F9C(void* self, void* id) {
    if (id == lbl_80550EC0) return self;
    return fn_80398B08(self, id);
}
extern "C" void* fn_80399FB4(void* self, void* id) {
    if (id == lbl_80550EC0) return self;
    return fn_80398B1C(self, id);
}

// 0x80399FCC: field equals the field of the object reported by v3(class id 0x80550EC0)
extern "C" bool fn_80399FCC(MgmObj8* self, void* p) {
    void* o;
    if (p) o = ((MgmVt*)p)->v3(lbl_80550EC0);
    else o = 0;
    if (!o) return 0;
    unsigned long a = ((MgmObj8*)o)->f8;
    return (self->f8 - a) == 0;
}

// 0x8039A040: allocate a 12-byte node from p+8 and attach it to self
extern "C" void fn_8039A040(void* self, void* p) {
    void* n = fn_8039B124(12);
    void* r = n;
    if (n) r = fn_80396568(n, (char*)p + 8);
    fn_80398B30(self, r);
}

// 0x8039A094: empty
extern "C" void fn_8039A094() {}

// 0x8039A098: class id global (third id)
extern "C" void* fn_8039A098() { return lbl_80550EC0; }

// 0x8039A0A0: address of the field
extern "C" void* fn_8039A0A0(void* self) { return (char*)self + 8; }

// 0x8039A0A8: store the first word of p into the field
extern "C" void fn_8039A0A8(MgmObj8* self, unsigned long* p) { self->f8 = *p; }

// 0x8039A0B4: field equals the first word of p
extern "C" bool fn_8039A0B4(MgmObj8* self, unsigned long* p) {
    unsigned long a = self->f8;
    return (*p - a) == 0;
}

// 0x8039A0CC: class id global (fourth id)
extern "C" void* fn_8039A0CC() { return lbl_80550EC4; }

// 0x8039A0D4: attach unless the id is the class id (returns self)
extern "C" void* fn_8039A0D4(void* self, void* id) {
    if (id == lbl_80550EC4) return self;
    return fn_80398B08(self, id);
}
