// Magma core, packet D0574 (0x80398C80-0x80399200): 25 small MGM object-model functions. Two "attach a new child"
// methods (allocate 0x14 / 0xC bytes, construct from the argument's +8 member, attach), two string copy-assign
// helpers (char and wchar_t 12-byte basic_string, with the wrappers that sit at +8 of an object), the
// "same class id" queries, the class-id getters and two float-field helpers. Flags mode: core (-O4,s, peephole, scheduling).
#include "mgm_mode_core.h"

// Virtual slots: (offset - 8) / 4. Slot 0x14 is v3(id): the object of class id held by this object.
struct MgmVt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* v3(void* id);
};

struct MgmF8 { char pad[8]; float f8; };

// 12-byte basic_string (char or wchar_t), short-string optimisation: word 0 bit 31 = heap flag.
struct MgmStr {
    unsigned long w0;
    unsigned long w1;
    void* w2;
};

struct Tag {
    unsigned char c;
};

struct MgmObjS { char pad[8]; MgmStr s; };     // object with a string member at +8

extern void* lbl_80550E88;                         // class ids (4 bytes, @sda21)
extern void* lbl_80550E8C;
extern void* lbl_80550E90;

extern "C" {
void* fn_8039B334(unsigned long size);             // allocations (0xC and 0x14 bytes)
void* fn_8039B360(unsigned long size);
void* fn_8039B38C(unsigned long size);
void* fn_80397B24(void* obj, void* p);             // child constructors
void* fn_803978C0(void* obj, void* p);
void* fn_80397620(void* obj, void* p);
void fn_80398B30(void* self, void* item);          // attach a child
void* fn_80398B08(void* self, void* id);           // out-of-line tail targets (return self)
void* fn_80398B1C(void* self, void* id);
void* fn_8039AEE8(void* self, const void* a, const void* b);
void* fn_8039AFA0(void* self, const void* a, const void* b);
void* fn_8039A4D0(void* self, const void* src);    // char string copy-assign
void* fn_8039A714(void* self, const void* src);    // wchar string copy-assign
void fn_8039A7C4(void* self, long del);            // wchar string destructor
void fn_8038F8CC(void* self, long del);            // char string destructor
int fn_8039ADDC(const void* a, const void* b);     // string compare
int fn_8039ACD0(const void* a, const void* b);
void fn_8039A6DC(const void* s, char** data, unsigned long* size);
void fn_8039A9B8(const void* s, unsigned short** data, unsigned long* size);
void* fn_80393778(void* self, unsigned long pos, unsigned long n1, const char* j1, const char* j2, Tag tag);
void* fn_8039A9F0(void* self, unsigned long pos, unsigned long n1, const unsigned short* j1, const unsigned short* j2, Tag tag);
MgmStr* fn_80398D80(MgmStr* self, const MgmStr* src);
MgmStr* fn_80398FDC(MgmStr* self, const MgmStr* src);
}

// 0x80398C80: attach a new 0x14-byte child built from item+8
extern "C" void fn_80398C80(void* self, void* item) {
    void* p = fn_8039B38C(0x14);
    if (p) p = fn_80397B24(p, (char*)item + 8);
    fn_80398B30(self, p);
}

// NONMATCHING: 95% register allocation: the target keeps self+8 in r31 and recomputes it at each call
// 0x80398CD4: string a = self+8 + (src's +8 string), b = a, self+8 = b, destroy both
extern "C" void fn_80398CD4(void* self, void* src) {
    MgmStr b;
    MgmStr a;
    void* o = src ? ((MgmVt*)src)->v3(lbl_80550E88) : 0;
    fn_8039AEE8(&a, &((MgmObjS*)self)->s, (char*)o + 8);
    fn_8039A4D0(&b, &a);
    fn_80398D80(&((MgmObjS*)self)->s, &b);
    fn_8038F8CC(&b, 0);
    fn_8038F8CC(&a, -1);
}

// 0x80398D68: class id getter
extern "C" void* fn_80398D68() { return lbl_80550E88; }

// 0x80398D70: address of the string at +8
extern "C" void* fn_80398D70(void* self) { return (char*)self + 8; }

// 0x80398D78: copy-assign into the string at +8 (tail call)
extern "C" MgmStr* fn_80398D78(void* self, const MgmStr* src) {
    return fn_80398D80((MgmStr*)((char*)self + 8), src);
}

// NONMATCHING: 94.7% register allocation and load order of the src words (target loads src.w0 before the self heap test)
// 0x80398D80: char string copy-assign (a short-to-short copy of 3 words, else replace the whole text)
extern "C" MgmStr* fn_80398D80(MgmStr* self, const MgmStr* src) {
    MgmStr* r = self;
    unsigned long sw;
    if (!(self->w0 >> 31) && !((sw = src->w0) >> 31)) {
        self->w1 = src->w1;
        self->w0 = sw;
        self->w2 = src->w2;
    } else {
        unsigned long n1;
        unsigned long size;
        char* data;
        Tag tag;
        if (self->w0 >> 31) n1 = self->w1;
        else n1 = ((unsigned char*)self)[0] & 0x7F;
        fn_8039A6DC(src, &data, &size);
        r = (MgmStr*)fn_80393778(self, 0, n1, data, data + size, tag);
    }
    return r;
}

// 0x80398E30: compare the string at +8 with other (tail call)
extern "C" int fn_80398E30(void* self, const void* other) {
    return fn_8039ADDC((char*)self + 8, other);
}

// 0x80398E38: class id getter (second id)
extern "C" void* fn_80398E38() { return lbl_80550E8C; }

// 0x80398E40: return self when id is the class id, else attach lookup
extern "C" void* fn_80398E40(void* self, void* id) {
    if (id == lbl_80550E8C) return self;
    return fn_80398B08(self, id);
}

// 0x80398E58: as fn_80398E40 with the second lookup
extern "C" void* fn_80398E58(void* self, void* id) {
    if (id == lbl_80550E8C) return self;
    return fn_80398B1C(self, id);
}

// NONMATCHING: 86% branch layout of the null/compare result (target: bne to the call block, li 0 fall-through)
// 0x80398E70: compare the strings at +8 of self and of the object of class id 0x80550E8C from src
extern "C" int fn_80398E70(void* self, void* src) {
    void* o = src ? ((MgmVt*)src)->v3(lbl_80550E8C) : 0;
    int r = 0;
    if (o) r = fn_8039ACD0((char*)o + 8, (char*)self + 8);
    return r;
}

// 0x80398EDC: attach a new 0x14-byte child built from item+8 (second child class)
extern "C" void fn_80398EDC(void* self, void* item) {
    void* p = fn_8039B360(0x14);
    if (p) p = fn_803978C0(p, (char*)item + 8);
    fn_80398B30(self, p);
}

// NONMATCHING: 95% same as fn_80398CD4 (self+8 register allocation)
// 0x80398F30: wide-string version of fn_80398CD4
extern "C" void fn_80398F30(void* self, void* src) {
    MgmStr a;
    MgmStr b;
    void* o = src ? ((MgmVt*)src)->v3(lbl_80550E8C) : 0;
    fn_8039AFA0(&a, (char*)self + 8, (char*)o + 8);
    fn_8039A714(&b, &a);
    fn_80398FDC((MgmStr*)((char*)self + 8), &b);
    fn_8039A7C4(&b, 0);
    fn_8039A7C4(&a, -1);
}

// 0x80398FC4: class id getter (second id)
extern "C" void* fn_80398FC4() { return lbl_80550E8C; }

// 0x80398FCC: address of the wide string at +8
extern "C" void* fn_80398FCC(void* self) { return (char*)self + 8; }

// 0x80398FD4: copy-assign into the wide string at +8 (tail call)
extern "C" MgmStr* fn_80398FD4(void* self, const MgmStr* src) {
    return fn_80398FDC((MgmStr*)((char*)self + 8), src);
}

// NONMATCHING: 94.8% same as fn_80398D80 (load order and register allocation)
// 0x80398FDC: wide-string copy-assign (as fn_80398D80 with the wchar_t helpers)
extern "C" MgmStr* fn_80398FDC(MgmStr* self, const MgmStr* src) {
    MgmStr* r = self;
    unsigned long sw;
    if (!(self->w0 >> 31) && !((sw = src->w0) >> 31)) {
        self->w1 = src->w1;
        self->w0 = sw;
        self->w2 = src->w2;
    } else {
        unsigned long n1;
        unsigned long size;
        unsigned short* data;
        Tag tag;
        if (self->w0 >> 31) n1 = self->w1;
        else n1 = ((unsigned char*)self)[0] & 0x7F;
        fn_8039A9B8(src, &data, &size);
        r = (MgmStr*)fn_8039A9F0(self, 0, n1, data, data + size, tag);
    }
    return r;
}

// 0x80399090: compare the wide string at +8 with src (tail call)
extern "C" int fn_80399090(void* self, const void* src) {
    return fn_8039ACD0((char*)self + 8, src);
}

// 0x80399098: class id getter (third id)
extern "C" void* fn_80399098() { return lbl_80550E90; }

// 0x803990A0: return self when id is the third class id, else attach lookup
extern "C" void* fn_803990A0(void* self, void* id) {
    if (id == lbl_80550E90) return self;
    return fn_80398B08(self, id);
}

// 0x803990B8: as fn_803990A0 with the second lookup
extern "C" void* fn_803990B8(void* self, void* id) {
    if (id == lbl_80550E90) return self;
    return fn_80398B1C(self, id);
}

// NONMATCHING: 89.9% branch layout of the null/compare result
// 0x803990D0: float field of self equals the float field of the object of class id 0x80550E90 from src
extern "C" int fn_803990D0(MgmF8* self, void* src) {
    void* o = src ? ((MgmVt*)src)->v3(lbl_80550E90) : 0;
    int r = 0;
    if (o) r = ((MgmF8*)o)->f8 == self->f8;
    return r;
}

// 0x80399144: attach a new 0xC-byte child built from item+8
extern "C" void fn_80399144(void* self, void* item) {
    void* p = fn_8039B334(0xc);
    if (p) p = fn_80397620(p, (char*)item + 8);
    fn_80398B30(self, p);
}

// 0x80399198: self->f8 += the f8 of the object of class id 0x80550E90 from src
extern "C" void fn_80399198(MgmF8* self, void* src) {
    MgmF8* o = (MgmF8*)(src ? ((MgmVt*)src)->v3(lbl_80550E90) : 0);
    self->f8 = self->f8 + o->f8;
}

// 0x803991F8: class id getter (third id, second copy)
extern "C" void* fn_803991F8() { return lbl_80550E90; }
