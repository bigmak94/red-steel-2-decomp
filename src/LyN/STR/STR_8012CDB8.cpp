// Packet D0237: STR (script-API text/handle natives and child lookup), 8012CDB8..8012DD24.
#include "LyN/lyn.h"

extern char* lbl_8054DD84;   // universe pointer (+0x0C = scene root record)
extern char* lbl_8054DDF0;   // handle state block: +0x23804 base, +0x2380C current handle, +0x23810 next handle

extern "C" long fn_8007E2C0();                        // VM pop long
extern "C" float fn_8007F238();                       // VM pop float
extern "C" MTH_tt_Vector3* fn_8007E678();             // VM pop vector pointer
extern "C" void fn_8008059C(MTH_tt_Vector3* v);       // VM pop vector into v
extern "C" void fn_8007E434(long v);                  // VM push long
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);  // ViD::po_ModifierGetByType in R4
extern "C" long fn_8012C774(unsigned long h, long key);
struct STR_Key { long v; };
extern "C" long fn_8012C7E8(unsigned long h, STR_Key key);   // 4-byte struct passed by value (caller copy at sp+8)
extern "C" long fn_8012C860(unsigned long h, unsigned long key, void* arg, void* p, long a, long b, float f);
extern "C" long fn_8012C94C(unsigned long h);
extern "C" long fn_8012C99C(unsigned long h);
extern "C" long fn_8012C9EC(unsigned long h, long key);
extern "C" long fn_8012CA44(unsigned long h);
extern "C" long fn_8012CAA8(unsigned long h, long key);
extern "C" long fn_8012CB1C(unsigned long h, long key);
extern "C" long fn_8012CB90(unsigned long h, long a, long b);
extern "C" long fn_8012CC1C(unsigned long h, long a, long b);
extern "C" long fn_8012CCB8(unsigned long h, MTH_tt_Vector3* v);
extern "C" void fn_80015FD4(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src, float s);
extern "C" void __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* self, const MTH_tt_Vector3* o);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
int STD_strcmp(const char* a, const char* b);
struct MDF { void* po_GetGeometric(long i); };       // member: po_GetGeometric__3MDFFl

struct STR_Geo { char pad0[0x60]; char* ents; };    // MDF geometry: entries of 0x18 bytes at +0x60
struct STR_Arr { char pad0[2]; unsigned short n; char pad4[8]; void** items; };   // child list
struct STR_Item {                                    // list element (virtual, slot 16 = name)
    virtual void fv0();  virtual void fv1();  virtual void fv2();  virtual void fv3();
    virtual void fv4();  virtual void fv5();  virtual void fv6();  virtual void fv7();
    virtual void fv8();  virtual void fv9();  virtual void fv10(); virtual void fv11();
    virtual void fv12(); virtual void fv13(); virtual void fv14(); virtual void fv15();
    virtual const char* fv16();
};

extern "C" void* fn_8012CE68(STR_Arr* a, unsigned short i);

// ---------------------------------------------------------------- child lookup by name
extern "C" void* fn_8012CDB8(MDF* self, long idx, const char* name) {
    char* ent = ((STR_Geo*)self->po_GetGeometric(-1))->ents + idx * 0x18;
    char* p = *(char**)((char*)self + 0xE0);
    STR_Arr* list = (*(STR_Arr***)(p + 4))[*(unsigned short*)(ent + 4)];
    for (unsigned long i = 0; i < list->n; i++) {
        STR_Item* o = (STR_Item*)fn_8012CE68(list, (unsigned short)i);
        if (STD_strcmp(o->fv16(), name) == 0) {
            return fn_8012CE68(list, (unsigned short)i);
        }
    }
    return 0;
}

extern "C" void* fn_8012CE68(STR_Arr* a, unsigned short i) {
    if (a->n == 0) {
        return 0;
    }
    if (i >= a->n) {
        return 0;
    }
    return a->items[i];
}

// ---------------------------------------------------------------- barycentric triangle point
struct STR_Obj { char pad0[0xC]; long c; long i10; float f14; float f18; };

// NONMATCHING: 97.9% GPR rotation only: target keeps j in r31 and the params in r27-r30 (logic verified); tried j declaration
// position / initialiser / type / register keyword, do-while and while forms, mp/v/d outside the loop, autoperm depth 2
extern "C" void fn_8012CEA0(MDF* self, MTH_tt_Vector3* out, STR_Obj* o, MTH_tt_Vector3* arr, char* m) {
    MTH_tt_Vector3 tmp[3];
    unsigned long j;
    STR_Geo* g = (STR_Geo*)self->po_GetGeometric(-1);
    char* ent = g->ents + o->c * 0x18;
    unsigned short* tri = (unsigned short*)(*(char**)(ent + 8) + o->i10 * 0xC);
    for (j = 0; j < 3; j++) {
        register const MTH_tt_Vector3* v = arr + tri[j];
        register MTH_tt_Vector3* d = &tmp[j];
        register const char* mp = m;
        register float x0, x1, x2, x3, x4;
        asm {
            psq_l x1, 0(mp), 0, 0
            psq_l x4, 0(v), 0, 0
            psq_l x3, 8(v), 1, 0
            ps_muls0 x0, x1, x4
            psq_l x1, 0x10(mp), 0, 0
            ps_madds1 x2, x1, x4, x0
            psq_l x1, 0x20(mp), 0, 0
            ps_madds0 x0, x1, x3, x2
            psq_st x0, 0(d), 0, 0
            psq_l x2, 0x8(mp), 1, 0
            psq_l x0, 0x18(mp), 1, 0
            ps_merge00 x1, x2, x0
            psq_l x0, 0x28(mp), 1, 0
            ps_mul x2, x4, x1
            ps_mul x1, x3, x0
            ps_sum0 x0, x2, x0, x2
            ps_add x0, x1, x0
            psq_st x0, 8(d), 1, 0
        }
        MTH_Vec3AddEqual(&tmp[j], (const MTH_tt_Vector3*)(m + 0x80));
    }
    MTH_tt_Vector3 t8;
    fn_80015FD4(out, &tmp[0], (1.0f - o->f14) - o->f18);
    fn_80015FD4(&t8, &tmp[1], o->f14);
    MTH_Vec3AddEqual(out, &t8);
    fn_80015FD4(&t8, &tmp[2], o->f18);
    MTH_Vec3AddEqual(out, &t8);
}

// ---------------------------------------------------------------- VM natives (script state handle)
struct STR_Arg { MTH_tt_Vector3 pos; long a; long b; float c; float d; };   // 0x18 bytes on the stack


// Shared prologue of the STR natives, written as a macro (a static inline is not inlined here): resolves a packed
// modifier handle (bit 0 set) through fn_80076DE4 = ViD::po_ModifierGetByType, takes the current handle into h and
// advances the head to +0x23810 (same prologue as render_801ABEE8.cpp RND_TAKE_POP).
#define STR_SYNC(h) unsigned long h; { char* s_ = lbl_8054DDF0 + 0x20000; unsigned long v_ = *(unsigned long*)(s_ + 0x380C); if (v_ & 1) { if (v_ & 0x10000) { *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, *(char**)(lbl_8054DD84 + 0xC) + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); } else { *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2C, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); } } h = *(unsigned long*)(lbl_8054DDF0 + 0x2380C); *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = *(unsigned long*)(lbl_8054DDF0 + 0x23810); }

extern "C" char* fn_8012CFE0(char* pc) {
    long key = fn_8007E2C0();
    STR_SYNC(h);
    fn_8007E434(fn_8012C774(h, key));
    return pc + 4;
}

// Helper of the two-vector natives: the arguments are packed into a 0x18-byte record on the stack.
extern "C" long fn_8012D0BC(unsigned long h, unsigned long a, long b, long c, MTH_tt_Vector3* v, void* p, long n, float f1, float f2, float f3) {
    STR_Arg s;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&s.pos, v);
    s.a = b;
    s.b = c;
    s.c = f1;
    s.d = f2;
    return fn_8012C860(h, a, &s, p, n, -1, f3);
}

extern "C" char* fn_8012D150(char* pc) {
    long r31 = fn_8007E2C0();
    float f31 = fn_8007F238();
    MTH_tt_Vector3* r30 = fn_8007E678();
    STR_Arg s;
    s.d = fn_8007F238();
    s.c = fn_8007F238();
    fn_8008059C(&s.pos);
    s.b = fn_8007E2C0();
    s.a = fn_8007E2C0();
    long r29 = fn_8007E2C0();
    STR_SYNC(h);
    fn_8007E434(fn_8012D0BC(h, r29, s.a, s.b, &s.pos, r30, r31, s.c, s.d, f31));
    return pc + 4;
}

extern "C" char* fn_8012D2A8(char* pc) {
    STR_SYNC(h);
    fn_8007E434(fn_8012C94C(h));
    return pc + 4;
}

extern "C" char* fn_8012D378(char* pc) {
    STR_SYNC(h);
    fn_8007E434(fn_8012C99C(h));
    return pc + 4;
}

extern "C" char* fn_8012D448(char* pc) {
    long key = fn_8007E2C0();
    STR_SYNC(h);
    fn_8007E434(fn_8012C9EC(h, key));
    return pc + 4;
}

extern "C" char* fn_8012D524(char* pc) {
    STR_SYNC(h);
    fn_8007E434(fn_8012CA44(h));
    return pc + 4;
}

extern "C" char* fn_8012D5F4(char* pc) {
    long key = fn_8007E2C0();
    STR_SYNC(h);
    fn_8007E434(fn_8012CAA8(h, key));
    return pc + 4;
}

extern "C" char* fn_8012D6D0(char* pc) {
    long key = fn_8007E2C0();
    STR_SYNC(h);
    fn_8007E434(fn_8012CB1C(h, key));
    return pc + 4;
}

extern "C" char* fn_8012D7AC(char* pc) {
    long a, b;
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    STR_SYNC(h);
    fn_8007E434(fn_8012CB90(h, a, b));
    return pc + 4;
}

extern "C" char* fn_8012D894(char* pc) {
    long r31 = fn_8007E2C0();
    long r30 = fn_8007E2C0();
    STR_SYNC(h);
    fn_8007E434(fn_8012CC1C(h, r30, r31));
    return pc + 4;
}

extern "C" char* fn_8012D97C(char* pc) {
    MTH_tt_Vector3* r31 = fn_8007E678();
    STR_SYNC(h);
    fn_8007E434(fn_8012CCB8(h, r31));
    return pc + 4;
}

extern "C" long fn_8012DA58(unsigned long h, unsigned long a, long b, long c, MTH_tt_Vector3* v, void* p, long n, float f1, float f2, float f3) {
    STR_Arg s;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&s.pos, v);
    s.a = b;
    s.b = c;
    s.c = f1;
    s.d = f2;
    return fn_8012C860(h, a, &s, p, 0, n, f3);
}

extern "C" char* fn_8012DAEC(char* pc) {
    long r31 = fn_8007E2C0();
    float f31 = fn_8007F238();
    MTH_tt_Vector3* r30 = fn_8007E678();
    STR_Arg s;
    s.d = fn_8007F238();
    s.c = fn_8007F238();
    fn_8008059C(&s.pos);
    s.b = fn_8007E2C0();
    s.a = fn_8007E2C0();
    long r29 = fn_8007E2C0();
    STR_SYNC(h);
    fn_8007E434(fn_8012DA58(h, r29, s.a, s.b, &s.pos, r30, r31, s.c, s.d, f31));
    return pc + 4;
}

extern "C" char* fn_8012DC44(char* pc) {
    STR_Key key;
    key.v = fn_8007E2C0();
    STR_SYNC(h);
    fn_8007E434(fn_8012C7E8(h, key));
    return pc + 4;
}
