// VERIFIED examples (100% except 0x80391E8C = 99.8%, frame is 0x30 in the original: one more V2 temporary), mode core:
// Magma 2D math: V2 / V3 / 3x3 matrix + translation (identity ctor, copy, multiply). Loops are NOT unrolled in -O4,s.
#include "mgm_mode_core.h"
struct V2 { float x, y; };
struct V3 { float x, y, z; };
struct Mtx { float m[3][3]; float tx, ty; };
extern "C" void fn_80391CA8(V3* v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
extern "C" void fn_80391D94(Mtx* a) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            a->m[j][i] = (j == i) ? 1.0f : 0.0f;
    a->tx = 1.0f;
    a->ty = 1.0f;
}
extern "C" void fn_80391E7C(V3* v, float x, float y, float z) { v->x = x; v->y = y; v->z = z; }
extern "C" void fn_80391F58(V2* a, V2* b) { float bx = b->x; float by = b->y; a->x *= bx; a->y *= by; }

// ---- second group (needs the V2/Mtx types above)
extern "C" void fn_80391E68(V2* d, V2* s);
extern "C" void fn_80391F58(V2* a, V2* b);
extern "C" void fn_80391D88(V2* d, float x, float y);
extern "C" Mtx* fn_80391C6C(Mtx* a);
extern "C" Mtx* fn_80391DF4(Mtx* a, Mtx* b) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            a->m[j][i] = b->m[j][i];
    fn_80391E68((V2*)&a->tx, (V2*)&b->tx);
    return a;
}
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
extern "C" void fn_80391D08(Mtx* a, Mtx* b) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            a->m[j][i] = b->m[j][i];
    V2 t;
    fn_80391E68(&t, (V2*)&b->tx);
    fn_80391D88((V2*)&a->tx, t.x, t.y);
}
