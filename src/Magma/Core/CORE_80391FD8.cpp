#include "mgm_mode_core.h"
// Magma core, packet D0566 (0x80391FD8-0x80392B4C). Flags mode: core (-O4,s + peephole + scheduling).
//
// Shared shapes: Mtx = 3x3 affine matrix (m[row][col], translation in column 2 of rows 0/1) + tx/ty at 0x24/0x28.
// MtxStack = vtable, 16 slots of {Mtx, pad} at +4 (stride 0x30), count at +0x304.
// Quad object (fn_803928CC): affine Mtx at +0x18, 4 vertices {x, y, ?, ?, ?, id} at +0x48 (stride 0x18).

struct V2 { float x, y; };
struct V3 { float x, y, z; };
struct Mtx { float m[3][3]; float tx, ty; };
struct MTH_tt_Vector3 { float x, y, z; };
struct K3D_texture;

struct MtxSlot { Mtx m; long pad; };

struct MtxStack {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(float a, float b, float c);
    MtxSlot s[16];
    long count;                                  // 0x304
};

struct VtNoArg8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
};

struct VtSlot2 {
    virtual void v0(); virtual void v1();
    virtual void v2(void** out);
};

struct K3D_2DRenderer {
    void AddDirectQuad(MTH_tt_Vector3* p, float f1, float f2, float f3, float f4, float f5,
                       unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                       K3D_texture* t1, K3D_texture* t2, unsigned long u,
                       unsigned short s1, unsigned short s2, unsigned short s3);
};

#define MTXSLOT(s, i) ((Mtx*)((char*)(s) + (i) * 0x30 + 4))

extern char lbl_804965D0[];                  // vtable of MtxStack
extern char lbl_80496600[];                  // vtable of the quad class
extern void (*lbl_8054DA1C)(void*);          // Magma delete hook
extern void* lbl_8054EB28;                   // global state (flags at +0x178..)
extern void* lbl_8054EB38;                   // global interface object (vtable, slot 2)
extern long lbl_8054EB1C;                    // quad counter
extern char* lbl_8054E178;                   // K3D_S render root
extern float lbl_8054FBB8;                   // pi / 180
extern float lbl_8054F350;                   // 2 pi
extern float lbl_8054F3F0[2];
extern float lbl_8054F3F8[2];
extern float lbl_8054F3E8[2];
extern float lbl_8054F3D8[2];
extern float lbl_8054F3E0[2];
extern float lbl_8054F400;
extern float lbl_8054F060;
extern float lbl_8054F404;
extern float lbl_8054F408;
extern float lbl_8054F40C;
extern float lbl_8054F410;
extern char lbl_804476C8[];
extern char lbl_8044768C[];
extern char lbl_80447658[];

extern "C" {
void fn_803E59F8(void* self);                // base ctor
void* fn_803E5A08(void* self, short del);    // base dtor
void fn_803E9E68(void* self);                // base ctor
void* fn_803E9E78(void* self, short del);    // base dtor
void* fn_8038FF70();                         // MgmCore singleton
unsigned long fn_80026B40(unsigned long v);  // byte swap
void* fn_803CE87C(void* p);
int fn_8003C590(char* buf, const char* fmt, ...);
void fn_800D196C(const char* fmt, ...);
void __construct_array(void* p, void* ctor, void* dtor, unsigned long size, unsigned long n);
void __destroy_arr(void* p, void* dtor, unsigned long size, unsigned long n);
Mtx* fn_80391C6C(Mtx* a);
void* fn_80391CBC(void* self, long n);
void fn_80391D08(Mtx* a, Mtx* b);
void fn_80391D94(Mtx* a);
Mtx* fn_80391DF4(Mtx* a, Mtx* b);
void fn_80391E7C(V3* v, float x, float y, float z);
void fn_80391E8C(Mtx* a, Mtx* b, Mtx* c);
void fn_80391F7C(Mtx* a, V2* b);
void fn_80391F90(Mtx* a, V2* b);
}

// 0x80391FD8: rotation matrix of angle a (radians): reduce mod 2 pi, sin/cos by quadrant polynomials.
// m00 = c, m01 = -s, m10 = s, m11 = c, m22 = tx = ty = 1 (0x8, 0x14, 0x18, 0x1c untouched)
// The quadrant polynomials are paired-single code in the original (ps_madd/ps_msub with sin lane 0, cos lane 1).
extern "C" void fn_80391FD8(Mtx* m, float a) {
    long n = (long)(a / 6.2831855f);
    n = a >= 0.0f ? n : n - 1;
    a -= 6.2831855f * (float)n;
    if (a <= 0.0f || a >= 6.2831855f) a = 0.0f;

#ifdef RS2_NATIVE
    // sin and cos of a in [0, 2 pi): bring a to the first quadrant, then the polynomials (p * x^2 - q) * x^2 + 1.
    float x = a, sinSign = 1.0f, cosSign = 1.0f;
    if (a > lbl_8054F3E8[0]) {                   // pi
        if (a > lbl_8054F410) {                  // 3 pi / 2
            x = lbl_8054F40C - (a - lbl_8054F410);
            sinSign = -1.0f;
        } else {
            x = a - lbl_8054F408;
            sinSign = -1.0f;
            cosSign = -1.0f;
        }
    } else if (a > lbl_8054F3E8[1]) {            // pi / 2
        x = lbl_8054F40C - (a - lbl_8054F40C);
        cosSign = -1.0f;
    }
    float xx = x * x;
    float s = ((lbl_8054F3F0[0] * xx - lbl_8054F3F8[0]) * xx + lbl_8054F400) * x * sinSign;
    float c = ((lbl_8054F3F0[1] * xx - lbl_8054F3F8[1]) * xx + lbl_8054F400) * cosSign;
#else
    register float ang = a;
    register float t, p, q, x;
    register float s, c;
    register char* tab;
    register char* tab2;
    asm {
        la tab, lbl_8054F3E8                     // {pi, pi / 2}
        ps_merge00 x, ang, ang
        psq_l t, 0(tab), 0, 0
        la tab, lbl_8054F3F0
        la tab2, lbl_8054F3F8
        psq_l p, 0(tab), 0, 0
        ps_cmpu0 cr0, x, t
        psq_l q, 0(tab2), 0, 0
        lfs f5, lbl_8054F400                     // 1
        bgt hi
        ps_cmpu1 cr1, x, t
        bgt cr1, mid
        ps_mul t, x, x                           // first quadrant
        ps_msub p, p, t, q
        ps_madd t, p, t, f5
        ps_mul p, t, x
        ps_merge01 p, p, t
        b end
    mid:                                         // second quadrant
        lfs t, lbl_8054F40C                      // pi / 2
        la r7, lbl_8054F3D8                      // {1, -1}
        ps_sub x, x, t
        ps_sub x, t, x
        ps_mul t, x, x
        ps_msub p, p, t, q
        psq_l q, 0(r7), 0, 0
        ps_madd t, p, t, f5
        ps_mul p, t, x
        ps_merge01 p, p, t
        ps_mul p, p, q
        b end
    hi:
        lfs t, lbl_8054F410                      // 3 pi / 2
        ps_cmpu0 cr0, x, t
        bgt top
        lfs t, lbl_8054F408                      // third quadrant: pi
        ps_sub x, x, t
        ps_mul t, x, x
        ps_msub p, p, t, q
        lfs q, lbl_8054F404                      // -1
        ps_madd t, p, t, f5
        ps_mul p, t, x
        ps_merge01 p, p, t
        ps_mul p, p, q
        b end
    top:                                         // fourth quadrant
        ps_sub x, x, t
        lfs t, lbl_8054F40C                      // pi / 2
        la r7, lbl_8054F3E0                      // {-1, 1}
        ps_sub x, t, x
        ps_mul t, x, x
        ps_msub p, p, t, q
        psq_l q, 0(r7), 0, 0
        ps_madd t, p, t, f5
        ps_mul p, t, x
        ps_merge01 p, p, t
        ps_mul p, p, q
    end:
        frsp s, p
        ps_merge10 x, p, p
        frsp c, x
    }
#endif
    m->m[1][0] = s;
    m->m[0][1] = -s;
    m->m[0][0] = c;
    m->m[1][1] = c;
    m->m[2][2] = 1.0f;
    m->tx = 1.0f;
    m->ty = 1.0f;
}

// 0x8039215C: constructor (base ctor, vtable, 16 elements of Mtx at +4)
extern "C" void* fn_8039215C(void* self) {
    fn_803E59F8(self);
    *(void**)self = lbl_804965D0;
    __construct_array((char*)self + 4, (void*)fn_80391C6C, (void*)fn_80391CBC, 0x30, 0x10);
    return self;
}

// 0x803921B8: deleting destructor
extern "C" void* fn_803921B8(void* self, long del) {
    if (self) {
        __destroy_arr((char*)self + 4, (void*)fn_80391CBC, 0x30, 0x10);
        fn_803E5A08(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80392234: reset the stack to one identity matrix
extern "C" void fn_80392234(MtxStack* s) {
    s->count = 0;
    fn_80391D94(MTXSLOT(s, s->count));
}

// 0x8039224C: out = address of the top matrix
extern "C" void fn_8039224C(MtxStack* s, void** out) {
    *out = MTXSLOT(s, s->count);
}

// 0x80392264: push (copy the top into the next slot)
extern "C" void fn_80392264(MtxStack* s) {
    long n = s->count;
    fn_80391DF4(MTXSLOT(s, n + 1), MTXSLOT(s, n));
    s->count = s->count + 1;
}

// 0x803922BC: pop
extern "C" void fn_803922BC(MtxStack* s) {
    s->count = s->count - 1;
}

// 0x803922CC: tail call of virtual slot 8 (no arguments)
extern "C" void fn_803922CC(void* self) {
    ((VtNoArg8*)self)->v8();
}

// 0x803922DC: set the translation of the top matrix to the transformed point (x, y)
// NONMATCHING: 90.6% the element base is kept in a different register (addi scheduled late)
struct MtxElem { long hdr; Mtx m; };
#pragma push
#pragma opt_propagation off
extern "C" void fn_803922DC(MtxStack* s, float x, float y) {
    MtxElem* E = (MtxElem*)((char*)s + s->count * 0x30);
    Mtx* M = &E->m;
    float b;
    float ox;
    float a;
    float oy;
    a = y * E->m.m[0][1];
    b = y * E->m.m[1][1];
    float ax = x * E->m.m[0][0] + a;
    float by = x * E->m.m[1][0] + b;
    ox = E->m.m[0][2];
    oy = E->m.m[1][2];
    float px = ox + ax;
    float py = oy + by;
    V3 t;
    fn_80391E7C(&t, px, py, E->m.m[2][2]);
    fn_80391F7C(M, (V2*)&t);
}
#pragma pop

// 0x80392358: top = top * scale(x, y)
#pragma push
#pragma opt_propagation off
extern "C" void fn_80392358(MtxStack* s, float x, float y, float z) {
    char* slot = (char*)s + s->count * 0x30;
    Mtx* M = (Mtx*)(slot + 4);
    V3 v;
    v.x = x; v.y = y; v.z = z;
    MtxSlot t;
    fn_80391C6C(&t.m);
    fn_80391F90(&t.m, (V2*)&v);
    MtxSlot r;
    fn_80391E8C(&r.m, M, &t.m);
    fn_80391DF4(M, &r.m);
}
#pragma pop

// 0x803923C8: virtual slot 8 before and after: top = top * rotation(d deg), slot 8 with (x, y, z)
// NONMATCHING: 36.6% prologue save order (original saves LR, then the angle, then the arguments)
extern "C" void fn_803923C8(MtxStack* s, float a, float b, float c, float d) {
    float ang = lbl_8054FBB8 * d;
    Mtx* M = MTXSLOT(s, s->count);
    s->v8(a, b, c);
    MtxSlot t;
    fn_80391C6C(&t.m);
    fn_80391FD8(&t.m, ang);
    MtxSlot r;
    fn_80391E8C(&r.m, M, &t.m);
    fn_80391DF4(M, &r.m);
    s->v8(-a, -b, -c);
}

// 0x803924BC: constructor of the quad class (Mtx at +0x18, 4 vertex ids = -1)
extern "C" void* fn_803924BC(void* self) {
    fn_803E9E68(self);
    *(void**)self = lbl_80496600;
    *(long*)((char*)self + 0x4) = 0;
    *(long*)((char*)self + 0x8) = 0;
    *(long*)((char*)self + 0xc) = 0;
    *(long*)((char*)self + 0x10) = 0;
    *(long*)((char*)self + 0x14) = 0;
    fn_80391C6C((Mtx*)((char*)self + 0x18));
    char* p = (char*)self + 0x48;
    do {
        *(long*)(p + 0x14) = -1;
        p += 0x18;
    } while (p < (char*)self + 0xa8);
    return self;
}

// 0x80392534: deleting destructor of the quad class
extern "C" void* fn_80392534(void* self, long del) {
    if (self) {
        fn_80391CBC((char*)self + 0x18, -1);
        fn_803E9E78(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803925A4: state mode -> flag value; unknown mode reports an error
extern "C" void fn_803925A4(void* self, long mode) {
    char* g = (char*)lbl_8054EB28;
    if (*(unsigned char*)(g + 0x178) != 0) {
        char buf[0x80];
        switch (mode) {
        case 0:
            *(long*)((char*)self + 0x14) = 0;
            // fall through
        case 2:
            *(long*)((char*)self + 0x14) = 1;
            break;
        case 3:
            *(long*)((char*)self + 0x14) = 2;
            break;
        case 1:
            *(long*)((char*)self + 0x14) = 4;
            break;
        default:
            *(long*)((char*)self + 0x14) = 0;
            fn_8003C590(buf, lbl_80447658, mode);
            fn_800D196C(buf);
            break;
        }
        *(unsigned char*)((char*)lbl_8054EB28 + 0x178) = 0;
    }
}

// 0x80392658: state (a, b) changed -> store the new flag value, the state and the active flag
extern "C" void fn_80392658(void* self, long a, long b) {
    long changed = 0;
    char* g = (char*)lbl_8054EB28;
    if (a != *(long*)(g + 0x17c)) goto set;
    if ((unsigned long)b == *(unsigned char*)(g + 0x180)) goto check;
set:
    changed = 1;
check:
    if (changed != 0) {
        char buf[0x80];
        switch (a) {
        case 0:
            *(long*)((char*)self + 0xc) = 1;
            break;
        case 1:
            *(long*)((char*)self + 0xc) = 6;
            break;
        case 0x11:
            *(long*)((char*)self + 0xc) = 5;
            break;
        case 0x14:
            *(long*)((char*)self + 0xc) = 0xb;
            break;
        case 2:
        case 0x1b:
            break;
        case 0x16:
            *(long*)((char*)self + 0xc) = 0xe;
            break;
        default:
            fn_8003C590(buf, lbl_8044768C, a);
            fn_800D196C(buf);
            break;
        }
        unsigned char one = 1;
        char* g2 = (char*)lbl_8054EB28;
        *(long*)(g2 + 0x17c) = a;
        *(unsigned char*)(g2 + 0x180) = (unsigned char)b;
        *(unsigned char*)((char*)lbl_8054EB28 + 0x178) = one;
    }
}

// 0x80392764: (a, b) changed -> encode both into the word at +0x10 (shifted by 8)
extern "C" void fn_80392764(void* self, long a, long b) {
    long changed = 0;
    char* g = (char*)lbl_8054EB28;
    long* w = (long*)((char*)self + 0x10);
    if (a != *(long*)(g + 0x184)) goto set;
    if (b == *(long*)(g + 0x188)) goto check;
set:
    changed = 1;
check:
    if (changed == 0) return;
    switch (a) {
    case 2: *w = 0; break;
    case 0: *w = 1; break;
    case 1: *w = 2; break;
    case 3: *w = 4; break;
    default: *w = 1; break;
    }
    *w = *w << 8;
    switch (b) {
    case 2: break;
    case 0: *w = *w | 1; break;
    case 1: *w = *w | 2; break;
    case 3: *w = *w | 4; break;
    default: *w = *w | 1; break;
    }
    char* g3 = (char*)lbl_8054EB28;
    *(long*)(g3 + 0x184) = a;
    *(long*)(g3 + 0x188) = b;
}

// 0x80392858: empty
extern "C" void fn_80392858() {
}

// 0x8039285C: empty
extern "C" void fn_8039285C() {
}

// 0x80392860: copy the matrix that the interface object (slot 2) returns into the quad's Mtx
extern "C" void fn_80392860(void* self) {
    void* out;
    ((VtSlot2*)lbl_8054EB38)->v2(&out);
    fn_80391D08((Mtx*)((char*)self + 0x18), (Mtx*)out);
}

// 0x803928AC: identity on the quad's Mtx
extern "C" void fn_803928AC(void* self) {
    fn_80391D94((Mtx*)((char*)self + 0x18));
}

// 0x803928B4: *(self + 4) = -1
extern "C" void fn_803928B4(void* self) {
    *(long*)((char*)self + 0x4) = -1;
}

// 0x803928C0: empty
extern "C" void fn_803928C0() {
}

// 0x803928C4: *(self + 4) = v
extern "C" void fn_803928C4(void* self, long v) {
    *(long*)((char*)self + 0x4) = v;
}

// 0x803928CC: transform the 4 vertices by the quad's Mtx, then draw one 2D quad
// NONMATCHING: 95.7% register allocation of the vertex loop and of the swap of vertices 1 and 3
extern "C" void fn_803928CC(void* selfv) {
    char* self = (char*)selfv;
    float f31 = *(float*)((char*)fn_8038FF70() + 0x1bc);
    float f6 = *(float*)((char*)fn_8038FF70() + 0x1c0);
    char* g = (char*)lbl_8054EB28;
    unsigned char idx = *(unsigned char*)(g + 0xd8);
    long sel = *(long*)(g + 0xdc + idx * 4);
    float f5;
    if (sel == 0) f5 = *(float*)(g + 0x13c);
    else if (sel == 1) f5 = *(float*)(g + 0x13c);
    else f5 = *(float*)(g + 0x140);

    MTH_tt_Vector3 tmp[4];
    for (int i = 0; i < 4; i++) {
        char* P = self + 0x18 * i;
        tmp[i].z = f5;
        float py = *(float*)(P + 0x4c);
        float px = *(float*)(P + 0x48);
        float x = (float)(*(float*)(self + 0x20) + (px * *(float*)(self + 0x18) + py * *(float*)(self + 0x1c)));
        tmp[i].x = x;
        float y = (float)(*(float*)(self + 0x2c) + (px * *(float*)(self + 0x24) + py * *(float*)(self + 0x28)));
        tmp[i].x = x * f31;
        tmp[i].y = y * f6;
    }
    // quad order: swap vertices 1 and 3
    float t1x = tmp[1].x;
    float t3x = tmp[3].x;
    float t1y = tmp[1].y;
    float t3y = tmp[3].y;
    tmp[1].x = t3x; tmp[3].x = t1x;
    tmp[1].y = t3y; tmp[3].y = t1y;

    long t30 = 0, t29 = 0;
    void* A = *(void**)(self + 0x4);
    if (A != 0 && fn_803CE87C(A) != 0) {
        char* T = *(char**)((char*)fn_803CE87C(*(void**)(self + 0x4)) + 0x4);
        if (T == 0) {
            fn_800D196C(lbl_804476C8);
            return;
        }
        long r4v = *(long*)(T + 0x48);
        if (r4v == 0 && *(long*)(T + 0x4c) == 0) {
            fn_800D196C(lbl_804476C8);
            return;
        }
        if (r4v != 0) t30 = r4v;
        long r0v = *(long*)(T + 0x4c);
        if (r0v != 0) t29 = r0v;
    }
    unsigned long a = fn_80026B40(*(unsigned long*)(self + 0x5c));
    unsigned long b = fn_80026B40(*(unsigned long*)(self + 0x74));
    unsigned long c = fn_80026B40(*(unsigned long*)(self + 0x8c));
    unsigned long d = fn_80026B40(*(unsigned long*)(self + 0xa4));
    lbl_8054EB1C = lbl_8054EB1C + 1;
    K3D_2DRenderer* R = *(K3D_2DRenderer**)(lbl_8054E178 + 0x19e74);
    R->AddDirectQuad(tmp, 0.0f, *(float*)(self + 0x9c), *(float*)(self + 0xa0),
                     *(float*)(self + 0x6c), *(float*)(self + 0x70), a, b, c, d,
                     (K3D_texture*)t30, (K3D_texture*)t29, *(unsigned long*)(self + 0xc),
                     (unsigned short)*(unsigned long*)(self + 0x10),
                     (unsigned short)*(unsigned long*)(self + 0x14), 8);
}

// 0x80392B1C: set the value at +8; a change resets the state word and the flag at +0x14
extern "C" void fn_80392B1C(void* self, unsigned long v) {
    char* p = (char*)self;
    if (v != *(unsigned long*)(p + 0x8)) {
        char* g = (char*)lbl_8054EB28;
        *(long*)(g + 0x17c) = 0x1b;
        *(unsigned char*)(g + 0x180) = 0;
        *(long*)(p + 0x14) = 1;
    }
    *(unsigned long*)(p + 0x8) = v;
}
