// SKL (skeleton) engine functions, 0x800F9C2C-0x800FB588 (packet D0428).
#include "LyN/lyn.h"

struct K3D_GizmosArray;
struct MDF;
struct LOA_tt_Ref;
struct MTH_tt_TrMatrix { char m[0x90]; };
struct K3D_ShadowInstance {
    char p00[0xD0];
    unsigned long d0;                    // 0xD0: bit 0x10000000 = matrix dirty
    void SetMatrix(const MTH_tt_TrMatrix* m);
};
struct OBJ {
    char p00[0x14];
    unsigned long flags14;               // 0x14: bit 0x00400000 gates ApplyAlways
    char p18[0x6C];
    void* p84;                           // 0x84: pointer to a record whose first word receives SKL::u18
    void SetGizmo(K3D_GizmosArray* g, MDF* m);
    void ApplyAlways();
    void CleanIfOld(unsigned long t);
    void ReinitPass();
};

struct SKL_List { char* base; unsigned long stride; char p8[4]; unsigned long count; };   // list at SKL+0x20
struct SKL_Pool { unsigned long head; unsigned long u4; long count; char* base; };        // record pool
struct SKL_Buf { void* p0; unsigned long u4; unsigned long u8; };
struct SKL_Ent { unsigned short h0; unsigned short h2; void* p4; };                       // 8-byte entry
struct SKL_Arr { char p0[0x0C]; SKL_Ent* base; unsigned long count; };
struct SKL_Ref { char p0[0x28]; struct SKL* c28; };

struct SKL {
    char p00[0x18];
    void* p18;                           // 0x18: object handle passed to fn_8006D108
    char p1c[0x04];
    SKL_List* p20;                       // 0x20: list of OBJ slots (nonzero = present)
    char* p24;                           // 0x24: OBJ* slots, byte stride u28
    unsigned long u28;                   // 0x28: stride in bytes
    char p2c[0x04];
    unsigned long u30;                   // 0x30: slot count
    char p34[0x04];
    unsigned long u38;                   // 0x38: flag, calls fn_80161398 when set
    void* p3c;                           // 0x3C: byte arrays, set to 0xFF by fn_800FA860
    void* p40;
    void* p44;
    unsigned long u48;                   // 0x48: flag, reset by fn_800FA7F4 / set by fn_800FA860
    char p4c[0x24];
    unsigned long u70;                   // 0x70: result of fn_800FA6C4 / fn_800FA750
    unsigned char b74[5];                // 0x74: per-level bytes (indexed 1..4)
    char p79[0x03];
    void* p7c[5];                        // 0x7C: per-level pointers (indexed 0..4)
    unsigned char b90;                   // 0x90
    char p91[0x07];
    void* p98;                           // 0x98: K3D_ShadowInstance* (see fn_800FA548)
    void* p9c;                           // 0x9C: per-skeleton data block (matrices)

    void AfterLoading();
    static long Load(OBJ* o, unsigned long u, void** pp);
    static void p_Callback_LoadSKL(LOA_tt_Ref* r);
};

extern char lbl_804A807C[0x480];         // engine heap
extern long lbl_8054DE40;                // enable flag
extern "C" void* fn_80040610(void* heap, void* p, unsigned long size, unsigned long align);
extern "C" void fn_800F9C2C(SKL* s);
extern "C" void fn_80161398(SKL* s);
extern "C" OBJ* fn_800F9134(SKL* s);
extern "C" void fn_801208C0(void* p);
extern "C" void fn_800312A4(unsigned long, void**, void (*)(LOA_tt_Ref*), OBJ*, long);
extern "C" void memset_generic(void* p, int c, unsigned long n);
void MEM_M_PushExt(unsigned long);
void MEM_M_PopExt();

extern "C" void fn_800F9F58(SKL* s) {
    unsigned long n = s->u30;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* o = *(OBJ**)(s->p24 + i * s->u28);
        if (o) o->SetGizmo((K3D_GizmosArray*)s->p9c, 0);
    }
}

// NONMATCHING: 97% target has a second beq on the same CR0 (dead branch) after the p20 test
extern "C" void fn_800F9FBC(SKL* s) {
    if (!s->p20) return;
    if (s->u38) fn_80161398(s);
    fn_800F9C2C(s);
    unsigned long i = 0;
    unsigned long n = s->u30;
    for (; i < n; i++) {
        OBJ* o = *(OBJ**)(s->p24 + i * s->u28);
        if (o && (o->flags14 & 0x00400000)) o->ApplyAlways();
    }
}

extern "C" char* fn_800FA484(SKL_Pool* p) {
    if (p->head == 0xFFFFFFFF) return 0;
    char* e = p->base + p->head * 0x158;
    p->head = *(unsigned long*)e;
    p->count = p->count + 1;
    return e;
}

extern "C" long fn_800FA4C4(SKL_Buf* b, unsigned long n) {
    if (n != b->u8) {
        if (b->u4 > n) b->u4 = n;
        void* r = fn_80040610(lbl_804A807C, b->p0, n * 4, 0x10);
        if (n != 0 && r == 0) return 0;
        b->p0 = r;
        b->u8 = n;
    }
    return 1;
}

extern "C" void* fn_8006D108(void* o, long a, long b);

// NONMATCHING: 91% register allocation and branch layout of the shadow-matrix dirty flag
extern "C" void fn_800FA548(SKL* s, long flag) {
    if (s->p98) {
        K3D_ShadowInstance* x = (K3D_ShadowInstance*)s->p98;
        if (flag != 0) {
            if (!(x->d0 & 0x10000000)) {
                x->d0 |= 0x10000000;
                ((K3D_ShadowInstance*)s->p98)->SetMatrix((const MTH_tt_TrMatrix*)fn_8006D108(s->p18, 1, 1));
            }
        }
        if (flag == 0) {
            if (x->d0 & 0x10000000) {
                x->d0 &= ~0x10000000;
                ((K3D_ShadowInstance*)s->p98)->SetMatrix((const MTH_tt_TrMatrix*)fn_8006D108(s->p18, 1, 1));
            }
        }
    }
}

extern "C" void fn_800FA5F8(SKL* s, unsigned long t) {
    if (s->p20) {
        for (unsigned long i = 0; i < s->p20->count; i++) {
            char* e = s->p20->base + i * s->p20->stride;
            if (e && *(OBJ**)e) (*(OBJ**)e)->CleanIfOld(t);
        }
    }
}

extern "C" void fn_800FA678(SKL* s) {
    unsigned long n = s->u30;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* o = *(OBJ**)(s->p24 + i * s->u28);
        if (o && o->p84) *(void**)o->p84 = s->p18;
    }
}

// Walks the level bytes b74[] downward while b90 < b74[r], flagging p7c[r] with bit 0x80000000 when p7c[0] is set.
extern "C" unsigned long fn_800FA6C4(SKL* s) {
    unsigned long r = 4;
    if (lbl_8054DE40 != 0) {
        if (s->p7c[0] != 0) {
            while (r != 0 && s->b90 < s->b74[r]) {
                unsigned long* q = (unsigned long*)s->p7c[r];
                q[1] |= 0x80000000;
                r--;
            }
        } else {
            while (r != 0 && s->b90 < s->b74[r]) r--;
        }
    }
    return r;
}

// NONMATCHING: 97% one extra instruction (register allocation of the loop)
extern "C" void fn_800FA750(SKL* s, SKL_Arr* p) {
    s->u70 = fn_800FA6C4(s);
    if (s->u70 == 4 || p == 0) return;
    for (unsigned long i = 0; i < p->count; i++) {
        SKL_Ent* e = p->base + i;
        if (e->h0 == 0) {
            SKL* c = ((SKL_Ref*)e->p4)->c28;
            if (c) {
                unsigned long r = fn_800FA6C4(c);
                if (r > s->u70) {
                    s->u70 = r;
                    if (r == 4) return;
                }
            }
        }
    }
}

extern "C" void fn_800FA7F4(SKL* s) {
    unsigned long n = (s->u30 >> 3) + 1;
    memset_generic(s->p3c, 0, n);
    memset_generic(s->p40, 0, n);
    memset_generic(s->p44, 0, n);
    s->u48 = 0;
}

// NONMATCHING: 96% operand order of the stbx stores (base/index registers)
extern "C" void fn_800FA860(SKL* s) {
    unsigned long n = (s->u30 >> 3) + 1;
    for (unsigned long i = 0; i < n; i++) {
        ((unsigned char*)s->p3c)[i] = 0xFF;
        ((unsigned char*)s->p40)[i] = 0xFF;
        ((unsigned char*)s->p44)[i] = 0xFF;
    }
    s->u48 = 1;
}

extern "C" void fn_800FAB74() {}

extern "C" void fn_800FAB78() {}

// NONMATCHING: 99% register allocation around the MEM_M push/pop calls
long SKL::Load(OBJ* o, unsigned long u, void** pp) {
    MEM_M_PushExt(1);
    fn_800312A4(u, pp, &SKL::p_Callback_LoadSKL, o, 0);
    MEM_M_PopExt();
    return 1;
}

void SKL::AfterLoading() {
    if (p20) {
        fn_801208C0(p20);
        fn_800F9134(this)->ReinitPass();
    }
}
