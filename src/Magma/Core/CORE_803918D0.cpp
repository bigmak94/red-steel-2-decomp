// Magma core, packet D0565 (0x803918D0-0x80391FD8). Flags mode: core (-O4,s + peephole + scheduling).
#include "mgm_mode_core.h"

// Magma 2D math: V2 / V3 / 3x3 matrix + translation (identity, copy, multiply, scale). Shapes of the verified
// examples in src/Magma/_examples/core_math2d.cpp.
struct V2 { float x, y; };
struct V3 { float x, y, z; };
struct Mtx { float m[3][3]; float tx, ty; };

extern "C" void fn_803A5C68(void* registry, char* name, void* factory);   // registrar: (registry, name, factory)
extern "C" void fn_800403C4(void* heap, void* p);                         // heap free
extern "C" void* fn_80393A24(void* p);                                    // ctor, returns this
extern "C" void* fn_80393B90(void* p);
extern "C" void* fn_803930F8(void* p);
extern "C" void* fn_8039E33C(void* p);
extern "C" void* fn_8039E4D4(void* p);
extern "C" void* fn_8039E980(void* p);
extern "C" void* fn_8039EC1C(void* p);
extern "C" void* fn_8039EDFC(void* p);
extern "C" void* fn_8039F18C(void* p);
extern "C" void* fn_8039F438(void* p);
extern "C" void* fn_8039F77C(void* p);

extern void* (*lbl_8054DA18)(unsigned long, long);   // Magma new hook (size, flags)
extern void* lbl_8054EB30;                           // registry object (pointer value)
extern char lbl_80550E70[8];                         // class name "PlayMap"
extern char lbl_804475B8[];                          // table of class names, stride 0x14
extern char lbl_804A807C[];                          // engine heap

// 0x803918D0: registrar of the 11 class factories of this TU
// NONMATCHING: 92.9% the name-table base (lis/addi r31) is scheduled after the first call
extern "C" void fn_803918D0();
extern "C" void* fn_803919D8();
extern "C" void* fn_80391A14();
extern "C" void* fn_80391A50();
extern "C" void* fn_80391A8C();
extern "C" void* fn_80391AC8();
extern "C" void* fn_80391B04();
extern "C" void* fn_80391B40();
extern "C" void* fn_80391B7C();
extern "C" void* fn_80391BB8();
extern "C" void* fn_80391BF4();
extern "C" void* fn_80391C30();
extern "C" void fn_803918D0() {
    char* names = lbl_804475B8;
    fn_803A5C68(lbl_8054EB30, lbl_80550E70, (void*)fn_803919D8);
    fn_803A5C68(lbl_8054EB30, names + 0x00, (void*)fn_80391A14);
    fn_803A5C68(lbl_8054EB30, names + 0x14, (void*)fn_80391A50);
    fn_803A5C68(lbl_8054EB30, names + 0x20, (void*)fn_80391A8C);
    fn_803A5C68(lbl_8054EB30, names + 0x34, (void*)fn_80391AC8);
    fn_803A5C68(lbl_8054EB30, names + 0x48, (void*)fn_80391B04);
    fn_803A5C68(lbl_8054EB30, names + 0x54, (void*)fn_80391B40);
    fn_803A5C68(lbl_8054EB30, names + 0x60, (void*)fn_80391B7C);
    fn_803A5C68(lbl_8054EB30, names + 0x70, (void*)fn_80391BB8);
    fn_803A5C68(lbl_8054EB30, names + 0x80, (void*)fn_80391BF4);
    fn_803A5C68(lbl_8054EB30, names + 0x90, (void*)fn_80391C30);
}

// 0x803919D8 .. 0x80391C30: factories. new (0x14 bytes) then construct, NULL stays NULL
extern "C" void* fn_803919D8() { void* p = lbl_8054DA18(0x14, 0); if (p) return fn_80393A24(p); return p; }
extern "C" void* fn_80391A14() { void* p = lbl_8054DA18(0x14, 0); if (p) return fn_80393B90(p); return p; }
extern "C" void* fn_80391A50() { void* p = lbl_8054DA18(0x14, 0); if (p) return fn_803930F8(p); return p; }
extern "C" void* fn_80391A8C() { void* p = lbl_8054DA18(0x14, 0); if (p) return fn_8039E33C(p); return p; }
extern "C" void* fn_80391AC8() { void* p = lbl_8054DA18(0x14, 0); if (p) return fn_8039E4D4(p); return p; }
extern "C" void* fn_80391B04() { void* p = lbl_8054DA18(0x14, 0); if (p) return fn_8039E980(p); return p; }
extern "C" void* fn_80391B40() { void* p = lbl_8054DA18(0x14, 0); if (p) return fn_8039EC1C(p); return p; }
extern "C" void* fn_80391B7C() { void* p = lbl_8054DA18(0x14, 0); if (p) return fn_8039EDFC(p); return p; }
extern "C" void* fn_80391BB8() { void* p = lbl_8054DA18(0x14, 0); if (p) return fn_8039F18C(p); return p; }
extern "C" void* fn_80391BF4() { void* p = lbl_8054DA18(0x14, 0); if (p) return fn_8039F438(p); return p; }
extern "C" void* fn_80391C30() { void* p = lbl_8054DA18(0x14, 0); if (p) return fn_8039F77C(p); return p; }

// 0x80391C6C: identity matrix (3x3 part and translation at 0x24)
extern "C" void fn_80391CA8(V3* v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
extern "C" void fn_80391D94(Mtx* a);
#pragma dont_inline on
extern "C" Mtx* fn_80391C6C(Mtx* a) {
    fn_80391CA8((V3*)&a->tx);
    fn_80391D94(a);
    return a;
}
#pragma dont_inline off

// 0x80391CBC: if (self && n > 0) heap free (self); returns self
extern "C" void* fn_80391CBC(void* self, long n) {
    if (self && n > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// 0x80391D08: copy the 3x3 part and the translation (through a temporary V2)
extern "C" void fn_80391E68(V2* d, V2* s);
extern "C" void fn_80391D88(V2* d, float x, float y);
extern "C" void fn_80391D08(Mtx* a, Mtx* b) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            a->m[j][i] = b->m[j][i];
    V2 t;
    fn_80391E68(&t, (V2*)&b->tx);
    fn_80391D88((V2*)&a->tx, t.x, t.y);
}

// 0x80391D88: store two floats
extern "C" void fn_80391D88(V2* d, float x, float y) { d->x = x; d->y = y; }

// 0x80391D94: identity matrix (3x3 part 1/0, translation 1,1)
extern "C" void fn_80391D94(Mtx* a) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            a->m[j][i] = (j == i) ? 1.0f : 0.0f;
    a->tx = 1.0f;
    a->ty = 1.0f;
}

// 0x80391DF4: copy of a matrix
extern "C" Mtx* fn_80391DF4(Mtx* a, Mtx* b) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            a->m[j][i] = b->m[j][i];
    fn_80391E68((V2*)&a->tx, (V2*)&b->tx);
    return a;
}

// 0x80391E68: copy a V2
// NONMATCHING: 97.6% store order (original stores x first, scheduler emits y first)
extern "C" void fn_80391E68(V2* d, V2* s) { float sx = s->x; float sy = s->y; d->x = sx; d->y = sy; }

// 0x80391E7C: set a V3
extern "C" void fn_80391E7C(V3* v, float x, float y, float z) { v->x = x; v->y = y; v->z = z; }

extern "C" void fn_80391F58(V2* a, V2* b);
// 0x80391E8C: a = b * c (matrix product; translation composed)
// NONMATCHING: 99.8% frame size (0x30 in the original, one more V2 temporary)
extern "C" void fn_80391E8C(Mtx* a, Mtx* b, Mtx* c) {
    fn_80391C6C(a);
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            float s = 0.0f;
            for (int k = 0; k < 3; k++)
                s += b->m[i][k] * c->m[k][j];
            a->m[i][j] = s;
        }
    V2 t;
    fn_80391E68(&t, (V2*)&c->tx);
    fn_80391F58(&t, (V2*)&b->tx);
    fn_80391E68((V2*)&a->tx, &t);
}

// 0x80391F58: a *= b componentwise (V2)
extern "C" void fn_80391F58(V2* a, V2* b) { float bx = b->x; float by = b->y; a->x *= bx; a->y *= by; }

// 0x80391F7C: set column 2 of rows 0 and 1 (x -> m[0][2], y -> m[1][2])
// NONMATCHING: 97.6% store order (same scheduling difference as fn_80391E68)
extern "C" void fn_80391F7C(Mtx* a, V2* b) { float bx = b->x; float by = b->y; a->m[0][2] = bx; a->m[1][2] = by; }

// 0x80391F90: scale the 2x2 part by b (column-wise), then the translation by b (tail call)
// NONMATCHING: 97.2% register allocation of the operand loads (logic verified)
extern "C" void fn_80391F90(Mtx* a, V2* b) {
    a->m[0][0] = a->m[0][0] * b->x;
    a->m[0][1] = b->y * a->m[0][1];
    a->m[1][1] = b->y * a->m[1][1];
    a->m[1][0] = b->x * a->m[1][0];
    fn_80391F58((V2*)&a->tx, b);
}
