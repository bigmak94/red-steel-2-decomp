// Magma core, packet D0580 (0x8039A0EC-0x8039A4A4): 25 small MGM object-model functions. Class-id getters,
// QueryInterface-style "return self when id matches" tests, word/byte field compares against the object of a
// class id (virtual slot 0x14 = v3), field copies, one field add, and "attach a new child" (allocate 0xC bytes,
// construct from item+8, attach). Flags mode: core (-O4,s, peephole, scheduling).
#include "mgm_mode_core.h"

// Virtual slots: (offset - 8) / 4. Slot 0x14 is v3(id): the object of class id held by this object.
struct MgmVt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* v3(void* id);
};

struct MgmF8w { char pad[8]; unsigned long w8; };   // word field at +8

extern void* lbl_80550EC4;                         // class ids (4 bytes, @sda21)
extern void* lbl_80550EC8;
extern void* lbl_80550ECC;

extern "C" {
void* fn_8039B0F8(unsigned long size);             // allocations (0xC bytes)
void* fn_8039B0CC(unsigned long size);
void* fn_8039B0A0(unsigned long size);
void* fn_803970E0(void* obj, unsigned long* src);  // child constructors (from a word)
void* fn_80397010(void* obj, unsigned char* src);  // child constructors (from a byte)
void* fn_80396F40(void* obj, unsigned long* src);
void fn_80398B30(void* self, void* item);          // attach a child
void* fn_80398B08(void* self, void* id);           // out-of-line tail targets (return self)
void* fn_80398B1C(void* self, void* id);
}

// 0x8039A0EC: return self when id is the class id 0x80550EC4, else the lookup
extern "C" void* fn_8039A0EC(void* self, void* id) {
    if (id == lbl_80550EC4) return self;
    return fn_80398B1C(self, id);
}

// 0x8039A104: word at +8 of self equals the word at +8 of the object of class 0x80550EC4 held by other (0 if none)
extern "C" int fn_8039A104(void* self, void* other) {
    void* o = other ? ((MgmVt*)other)->v3(lbl_80550EC4) : 0;
    if (!o) return 0;
    return ((MgmF8w*)o)->w8 == ((MgmF8w*)self)->w8;
}

// 0x8039A178: attach a new 0xC-byte child built from item+8
extern "C" void fn_8039A178(void* self, void* item) {
    void* p = fn_8039B0F8(0xC);
    if (p) p = fn_803970E0(p, (unsigned long*)((char*)item + 8));
    fn_80398B30(self, p);
}

// 0x8039A1CC: empty
extern "C" void fn_8039A1CC() {}

// 0x8039A1D0: class id getter 0x80550EC4
extern "C" void* fn_8039A1D0() { return lbl_80550EC4; }

// 0x8039A1D8: address of the field at +8
extern "C" void* fn_8039A1D8(void* self) { return (char*)self + 8; }

// 0x8039A1E0: store a word into the field at +8
extern "C" void fn_8039A1E0(void* self, unsigned long* src) {
    ((MgmF8w*)self)->w8 = *src;
}

// 0x8039A1EC: the word at +8 equals *src
extern "C" int fn_8039A1EC(void* self, unsigned long* src) {
    return ((MgmF8w*)self)->w8 == *src;
}

// 0x8039A204: class id getter 0x80550EC8
extern "C" void* fn_8039A204() { return lbl_80550EC8; }

// 0x8039A20C: return self when id is the class id 0x80550EC8, else the lookup
extern "C" void* fn_8039A20C(void* self, void* id) {
    if (id == lbl_80550EC8) return self;
    return fn_80398B08(self, id);
}

// 0x8039A224: as fn_8039A20C with the second lookup
extern "C" void* fn_8039A224(void* self, void* id) {
    if (id == lbl_80550EC8) return self;
    return fn_80398B1C(self, id);
}

// 0x8039A23C: byte at +8 of self equals the byte at +8 of the object of class 0x80550EC8 held by other (0 if none)
extern "C" int fn_8039A23C(void* self, void* other) {
    void* o = other ? ((MgmVt*)other)->v3(lbl_80550EC8) : 0;
    if (!o) return 0;
    return ((unsigned char*)o)[8] == ((unsigned char*)self)[8];
}

// 0x8039A2B0: attach a new 0xC-byte child built from item+8 (byte-field constructor)
extern "C" void fn_8039A2B0(void* self, void* item) {
    void* p = fn_8039B0CC(0xC);
    if (p) p = fn_80397010(p, (unsigned char*)((char*)item + 8));
    fn_80398B30(self, p);
}

// 0x8039A304: empty
extern "C" void fn_8039A304() {}

// 0x8039A308: class id getter 0x80550EC8 (second)
extern "C" void* fn_8039A308() { return lbl_80550EC8; }

// 0x8039A310: address of the field at +8
extern "C" void* fn_8039A310(void* self) { return (char*)self + 8; }

// 0x8039A318: store a byte into the field at +8
extern "C" void fn_8039A318(void* self, unsigned char* src) {
    ((unsigned char*)self)[8] = *src;
}

// 0x8039A324: the byte at +8 equals *src
extern "C" int fn_8039A324(void* self, unsigned char* src) {
    return ((unsigned char*)self)[8] == *src;
}

// 0x8039A33C: class id getter 0x80550ECC
extern "C" void* fn_8039A33C() { return lbl_80550ECC; }

// 0x8039A344: return self when id is the class id 0x80550ECC, else the lookup
extern "C" void* fn_8039A344(void* self, void* id) {
    if (id == lbl_80550ECC) return self;
    return fn_80398B08(self, id);
}

// 0x8039A35C: as fn_8039A344 with the second lookup
extern "C" void* fn_8039A35C(void* self, void* id) {
    if (id == lbl_80550ECC) return self;
    return fn_80398B1C(self, id);
}

// 0x8039A374: word at +8 equals the word at +8 of the object of class 0x80550ECC held by other (0 if none)
extern "C" int fn_8039A374(void* self, void* other) {
    void* o = other ? ((MgmVt*)other)->v3(lbl_80550ECC) : 0;
    if (!o) return 0;
    return ((MgmF8w*)o)->w8 == ((MgmF8w*)self)->w8;
}

// 0x8039A3E8: attach a new 0xC-byte child built from item+8 (word-field constructor, second allocator)
extern "C" void fn_8039A3E8(void* self, void* item) {
    void* p = fn_8039B0A0(0xC);
    if (p) p = fn_80396F40(p, (unsigned long*)((char*)item + 8));
    fn_80398B30(self, p);
}

// 0x8039A43C: add the word at +8 of the object of class 0x80550ECC held by src into the word at +8 of self
extern "C" void fn_8039A43C(void* self, void* src) {
    void* o = src ? ((MgmVt*)src)->v3(lbl_80550ECC) : 0;
    ((MgmF8w*)self)->w8 += ((MgmF8w*)o)->w8;
}

// 0x8039A49C: class id getter 0x80550ECC (second)
extern "C" void* fn_8039A49C() { return lbl_80550ECC; }
