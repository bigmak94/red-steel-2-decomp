// Magma core (packet D0578, flags mode core): accessors, compare/attach helpers and node allocation of 2-word-header
// classes, the same shape as CORE_80399818.cpp / CORE_80399E30.cpp: the 8 bytes before the field are the class header,
// the field lives at +8 (byte field in fn_80399AEC / BC8 / BD4, word field elsewhere). Class ids: lbl_80550EB0/EB4/EB8.
#include "mgm_mode_core.h"

extern void* lbl_80550EB0;                         // class id globals (4 bytes, @sda21)
extern void* lbl_80550EB4;
extern void* lbl_80550EB8;

struct MgmObj8 { char pad[8]; unsigned long f8; };
struct MgmObj8b { char pad[8]; unsigned char f8; };
struct MgmVt {                                     // virtual slots: (offset - 8) / 4
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* v3(void* id);                    // slot 0x14: QueryInterface-style lookup
};

extern "C" {
void* fn_80398B08(void* self, void* id);           // out-of-line tail targets (return self)
void* fn_80398B1C(void* self, void* id);
void fn_80398B30(void* self, void* item);
void* fn_8039B1D4(unsigned long size);             // allocation of 12 bytes (heap alloc)
void* fn_8039B1A8(unsigned long size);
void* fn_8039B17C(unsigned long size);
void* fn_803968C0(void* mem, void* src);           // placement init of a 12-byte node
void* fn_803967F0(void* mem, void* src);
void* fn_80396720(void* mem, void* src);
}

// 0x80399AD4: attach unless the id is the class id (returns self); tail call otherwise
extern "C" void* fn_80399AD4(void* self, void* id) {
    if (id == lbl_80550EB0) return self;
    return fn_80398B1C(self, id);
}

// 0x80399AEC: byte field equals the byte of the object reported by v3(class id 0x80550EB0)
extern "C" bool fn_80399AEC(MgmObj8b* self, void* p) {
    void* o;
    if (p) o = ((MgmVt*)p)->v3(lbl_80550EB0);
    else o = 0;
    if (!o) return 0;
    unsigned char a = ((MgmObj8b*)o)->f8;
    return (self->f8 - a) == 0;
}

// 0x80399B60: allocate a 12-byte node from p+8 and attach it to self
extern "C" void fn_80399B60(void* self, void* p) {
    void* n = fn_8039B1D4(12);
    void* r = n;
    if (n) r = fn_803968C0(n, (char*)p + 8);
    fn_80398B30(self, r);
}

// 0x80399BB4: empty
extern "C" void fn_80399BB4() {}

// 0x80399BB8: class id global (first id)
extern "C" void* fn_80399BB8() { return lbl_80550EB0; }

// 0x80399BC0: address of the field
extern "C" void* fn_80399BC0(void* self) { return (char*)self + 8; }

// 0x80399BC8: store the byte of p into the field
extern "C" void fn_80399BC8(MgmObj8b* self, unsigned char* p) { self->f8 = *p; }

// 0x80399BD4: byte field equals the byte of p
extern "C" bool fn_80399BD4(MgmObj8b* self, unsigned char* p) {
    unsigned char a = self->f8;
    return (*p - a) == 0;
}

// 0x80399BEC: class id global (second id)
extern "C" void* fn_80399BEC() { return lbl_80550EB4; }

// 0x80399BF4 / 0x80399C0C: attach unless the id is the class id (returns self)
extern "C" void* fn_80399BF4(void* self, void* id) {
    if (id == lbl_80550EB4) return self;
    return fn_80398B08(self, id);
}
extern "C" void* fn_80399C0C(void* self, void* id) {
    if (id == lbl_80550EB4) return self;
    return fn_80398B1C(self, id);
}

// 0x80399C24: field equals the field of the object reported by v3(class id 0x80550EB4)
extern "C" bool fn_80399C24(MgmObj8* self, void* p) {
    void* o;
    if (p) o = ((MgmVt*)p)->v3(lbl_80550EB4);
    else o = 0;
    if (!o) return 0;
    unsigned long a = ((MgmObj8*)o)->f8;
    return (self->f8 - a) == 0;
}

// 0x80399C98: allocate a 12-byte node from p+8 and attach it to self
extern "C" void fn_80399C98(void* self, void* p) {
    void* n = fn_8039B1A8(12);
    void* r = n;
    if (n) r = fn_803967F0(n, (char*)p + 8);
    fn_80398B30(self, r);
}

// 0x80399CEC: empty
extern "C" void fn_80399CEC() {}

// 0x80399CF0: class id global (second id)
extern "C" void* fn_80399CF0() { return lbl_80550EB4; }

// 0x80399CF8: address of the field
extern "C" void* fn_80399CF8(void* self) { return (char*)self + 8; }

// 0x80399D00: store the first word of p into the field
extern "C" void fn_80399D00(MgmObj8* self, unsigned long* p) { self->f8 = *p; }

// 0x80399D0C: field equals the first word of p
extern "C" bool fn_80399D0C(MgmObj8* self, unsigned long* p) {
    unsigned long a = self->f8;
    return (*p - a) == 0;
}

// 0x80399D24: class id global (third id)
extern "C" void* fn_80399D24() { return lbl_80550EB8; }

// 0x80399D2C / 0x80399D44: attach unless the id is the class id (returns self)
extern "C" void* fn_80399D2C(void* self, void* id) {
    if (id == lbl_80550EB8) return self;
    return fn_80398B08(self, id);
}
extern "C" void* fn_80399D44(void* self, void* id) {
    if (id == lbl_80550EB8) return self;
    return fn_80398B1C(self, id);
}

// 0x80399D5C: field equals the field of the object reported by v3(class id 0x80550EB8)
extern "C" bool fn_80399D5C(MgmObj8* self, void* p) {
    void* o;
    if (p) o = ((MgmVt*)p)->v3(lbl_80550EB8);
    else o = 0;
    if (!o) return 0;
    unsigned long a = ((MgmObj8*)o)->f8;
    return (self->f8 - a) == 0;
}

// 0x80399DD0: allocate a 12-byte node from p+8 and attach it to self
extern "C" void fn_80399DD0(void* self, void* p) {
    void* n = fn_8039B17C(12);
    void* r = n;
    if (n) r = fn_80396720(n, (char*)p + 8);
    fn_80398B30(self, r);
}

// 0x80399E24: empty
extern "C" void fn_80399E24() {}

// 0x80399E28: class id global (third id)
extern "C" void* fn_80399E28() { return lbl_80550EB8; }
