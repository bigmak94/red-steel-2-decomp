// Engine: ViD object (vtable lbl_8044D818), its resource-table loader and the ViD_Obj copy helpers.
#include "LyN/lyn.h"

// ViD object, 0x28 bytes. Virtual view of vtable lbl_8044D818: the compiler maps index k to +0x08+4k, so vDtor is
// +0x08 (deleting destructor, called with 1) and vCopy is +0x6C (creates a copy of the object).
struct ViD_Obj_ {
    virtual void vDtor(long flag);      // index 0 -> +0x08 (deleting destructor, called with 1)
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void* vCopy(void* a, void* b);   // index 25 -> +0x6C (creates a copy, returns it)
    unsigned long flags;    // 0x04 bit 0x10000: a second 0xE4-byte copy (f24) is kept
    char pad08[2];
    unsigned short sz0a;    // 0x0A set to 0x28 by the constructor
    char pad0c[0x0C];
    void* val18;            // 0x18
    char pad1c[4];
    void* f20;              // 0x20 0xE4-byte block
    void* f24;              // 0x24 0xE4-byte block (only with flags & 0x10000)
};

// Resource request (argument of fn_80139330): first word is the name, +4 and +8 are read by the loader.
struct ViD_Req_ {
    void* name;             // 0x00
    unsigned long a4;       // 0x04
    void* a8;               // 0x08
};

// Table header of 0xC bytes (fn_801396AC); entries are 0x48 bytes.
struct ViD_Ent_ {
    unsigned long a00, a04, a08, a0c, a10;
    float f14, f18, f1c, f20, f24;
    float v28[3];
    unsigned long a34, a38, a3c;
    float f40, f44;
};
struct ViD_Tab_ {
    ViD_Ent_* ents;         // 0x00
    unsigned long count;    // 0x04
    unsigned long cap;      // 0x08 clamped to 0 above 1000
};

extern "C" void fn_80120F20(void*);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_80285840(void*);
extern "C" void fn_80079810(void*);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80120F5C(void*, void*, void*);
extern "C" void fn_8012107C(void*, void*, void*, void*);
extern "C" void fn_801210A4(void*);
extern "C" long fn_801216E8(void*, void*, unsigned long);
extern "C" void* fn_801217E8(void*, unsigned long);
extern "C" void fn_80137728(void*, void*, long, void*);
extern "C" void* fn_802CC540(void*);
extern "C" void* fn_800400DC(void*, unsigned long, void*);
extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" void* fn_8029B984(void*, void*);
extern "C" void* fn_8003101C(void*, void*, unsigned long*, long, long, long);
extern "C" unsigned long fn_8002CCDC(char**, long, long, long);
extern "C" float fn_8002CE54(char**, long, long);
extern "C" void fn_8002CE84(void*, char**, long, long);
extern "C" void fn_8002D720(void*, char**, long, long, long);
extern "C" void fn_8002DD9C(void*, char**, long, long);
extern "C" void* fn_80139330(ViD_Req_* req);
extern "C" long fn_800312A4(void*, void*, void* (*)(ViD_Req_*), void*, long);
extern "C" void* fn_80139100(void* val, ViD_Obj_* obj);
extern "C" void* fn_80138FF8(ViD_Obj_* self);

extern void* lbl_8044D818[];
extern char lbl_804A807C[0x480];
extern void* lbl_8054DD80;
extern void* lbl_8054DD84;
extern void* lbl_8054E178;
extern float lbl_8054F060;
extern float lbl_8054F078;

extern "C" void fn_80138FEC() {}

extern "C" void* fn_80138FF0() { return 0; }

// NONMATCHING: 94% two extra mr r4 copies of the 0xE4 block pointer around fn_80285840 (source shape not found)
extern "C" void* fn_80138FF8(ViD_Obj_* self) {
    fn_80120F20(self);
    *(void**)self = lbl_8044D818;
    self->sz0a = 0x28;
    void* q = fn_8001CBD8(lbl_804A807C, 0xe4);
    if (q != 0) q = fn_80285840(q);
    self->f20 = q;
    fn_80079810(lbl_8054DD84);
    ((char*)self->f20)[1] = 0x10;
    self->f24 = 0;
    return self;
}

extern "C" void* fn_80139080(ViD_Obj_* self, long flag) {
    if (self != 0) {
        *(void**)self = lbl_8044D818;
        if (self->f20 != 0) {
            fn_800403C4(lbl_804A807C, self->f20);
            self->f20 = 0;
        }
        if ((short)flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// NONMATCHING: 95% branch polarity of the allocation test (beq to alloc, b to store); body logic verified
extern "C" void* fn_80139100(void* val, ViD_Obj_* obj) {
    if (obj != 0) {
    } else {
        obj = (ViD_Obj_*)fn_8001CBD8(lbl_804A807C, 0x28);
        if (obj != 0) obj = (ViD_Obj_*)fn_80138FF8(obj);
    }
    obj->val18 = val;
    return obj;
}

extern "C" void* fn_80139160(void* a, void* b, void* c) {
    return fn_80139100(b, (ViD_Obj_*)c);
}

extern "C" void fn_8013916C(ViD_Obj_* self, void* a, void* b) {
    if (self->f24 != 0) fn_800403C4(lbl_804A807C, self->f24);
    self->f24 = 0;
    fn_80120F5C(self, a, b);
    if (a != 0 && self != 0) self->vDtor(1);
}

extern "C" void* fn_801391F8(ViD_Obj_* self, void* a2, void* a3, void* a4) {
    ViD_Obj_* ret = (ViD_Obj_*)self->vCopy(a2, a4);
    memcpy(ret->f20, self->f20, 0xe4);
    fn_8012107C(self, a2, ret, a3);
    if (self->flags & 0x10000) {
        ret->f24 = fn_8001CBD8(lbl_804A807C, 0xe4);
        if (self->f24 != 0) memcpy(ret->f24, self->f24, 0xe4);
        else memcpy(ret->f24, self->f20, 0xe4);
    }
    return ret;
}

extern "C" void fn_801392B8(ViD_Obj_* self) {
    if (self->flags & 0x10000) {
        if (self->f24 != 0) memcpy(self->f20, self->f24, 0xe4);
    }
    fn_801210A4(self);
}

extern "C" void fn_80139310() {}

extern "C" void* fn_80139314(ViD_Obj_* self) {
    return fn_8029B984(*(void**)((char*)lbl_8054E178 + 0x1AAC4), self->f20);
}

extern "C" long fn_80139328() { return 0x10; }

// NONMATCHING: 91% r30/r31 swap for the buffer and object, and the table-base copy (mr r5,r3); logic verified
extern "C" void* fn_80139330(ViD_Req_* req) {
    unsigned long size;
    void* out;
    ViD_Obj_* o;
    char* buf;
    buf = (char*)fn_8003101C(lbl_8054DD80, req, &size, 0, 0, -1);
    if (buf == 0) return 0;
    o = (ViD_Obj_*)fn_80139100(req->a8, 0);
    long r = fn_801216E8(o, buf, req->a4);
    if (r == 0) {
        if (o != 0) o->vDtor(1);
        return 0;
    }
    fn_80137728(lbl_8054DD84, o->f20, r, &out);
    fn_801217E8(o, req->a4);
    if (o->flags & 0x10000) {
        unsigned long* tab = (unsigned long*)fn_802CC540(0);
        char* g = lbl_804A807C;
        unsigned long idx = 0;
        if (tab != 0) idx = tab[*(unsigned long*)(g + 0x388)];
        void* q = *(void**)(g + idx * 0x2c + 0x3c);
        o->f24 = fn_800400DC(g, 0xe4, q);
        memcpy(o->f24, o->f20, 0xe4);
    }
    return o;
}

extern "C" long fn_80139460(void* p3, void* a4, void* a5, void* a6) {
    fn_800312A4(a5, a6, fn_80139330, a4, 0);
    return 1;
}

extern "C" void fn_801394A0() {}

extern "C" void fn_801394A4() {}

extern "C" char* fn_801394A8(ViD_Ent_* e, char* p) {
    char* cur = p;
    e->a00 = fn_8002CCDC(&cur, 2, 0, 0);
    e->f40 = fn_8002CE54(&cur, 2, 0);
    e->f44 = fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    fn_8002CE54(&cur, 2, 0);
    e->a04 = fn_8002CCDC(&cur, 2, 0, 0);
    e->a08 = fn_8002CCDC(&cur, 2, 0, 0);
    e->a0c = fn_8002CCDC(&cur, 2, 0, 0);
    e->a10 = fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002CCDC(&cur, 2, 0, 0);
    e->f14 = fn_8002CE54(&cur, 2, 0);
    e->f18 = fn_8002CE54(&cur, 2, 0);
    e->f1c = fn_8002CE54(&cur, 2, 0);
    e->f20 = fn_8002CE54(&cur, 2, 0);
    e->f24 = fn_8002CE54(&cur, 2, 0);
    fn_8002CE84(e->v28, &cur, 2, 0);
    e->a34 = fn_8002CCDC(&cur, 2, 0, 0);
    e->a38 = fn_8002CCDC(&cur, 2, 0, 0);
    e->a3c = fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002D720(0, &cur, 0x40, 1, 0);
    fn_8002DD9C(0, &cur, 1, 0);
    fn_8002DD9C(0, &cur, 1, 0);
    return cur;
}

// NONMATCHING: 99.8% the two float defaults (1.0f, 0.0f) are loaded in the other order; registers match
extern "C" ViD_Tab_* fn_801396AC(void* name) {
    unsigned long size;
    char* cur = (char*)fn_8003101C(lbl_8054DD80, name, &size, 0, 0, -1);
    if (cur == 0) return 0;
    ViD_Tab_* t = (ViD_Tab_*)fn_8001CBD8(lbl_804A807C, 0xc);
    t->count = fn_8002CCDC(&cur, 2, 0, 0);
    t->cap = fn_8002CCDC(&cur, 2, 0, 0);
    if (t->cap > 0x3e8) t->cap = 0;
    t->ents = 0;
    if (t->count != 0) {
        t->ents = (ViD_Ent_*)fn_8001CBD8(lbl_804A807C, t->count * 0x48);
        float one;
        float zero;
        one = lbl_8054F078;
        zero = lbl_8054F060;
        for (unsigned long i = 0; i < t->count; i++) {
            cur = fn_801394A8(&t->ents[i], cur);
            if (t->cap == 0) {
                t->ents[i].f40 = one;
                t->ents[i].f44 = zero;
            }
        }
    }
    return t;
}
