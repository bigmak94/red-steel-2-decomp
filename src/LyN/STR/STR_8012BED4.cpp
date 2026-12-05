// Script API: STR (on-screen text) record natives. Packet D0236: 8012BED4..8012CDB8.
#include "LyN/lyn.h"

struct UNI_ { char pad0[0xc]; char* p0c; };
struct CTX_ { char pad0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };
struct K3D_S_ { char pad0[0x430]; void* p430; char pad434[0x20]; void* p454; };
struct MDFE0_ { char pad0[2]; unsigned short h2; };
struct MDF_ { char pad0[0xd8]; unsigned long fD8; char padDC[4]; MDFE0_* pE0; };
struct K3D_geometric { void* FindTemplate(const char* name); };
struct MDF { K3D_geometric* po_GetGeometric(long i); };
struct K3D_material_WiiBrush { static const char* spstr_GetClassName(); };
struct K3D_material_WiiPaint { static const char* spstr_GetClassName(); };
struct STR_Tmp { unsigned long w0; unsigned char b4; unsigned char b5; char pad6[0x22]; unsigned char b28; char tail[0x20]; };
struct STR_Args { MTH_tt_Vector3 v; long a; long b; float c; float d; };

extern void* lbl_8054DD84;                                     // universe
extern void* lbl_8054DDF0;                                     // STR context (cur/next at +0x2380C/+0x23810)
extern void* lbl_8054E178;                                     // K3D root (fields at +0x430 and +0x454)

extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" long fn_8007E2C0();                                 // VM pop (long)
extern "C" float fn_8007F238();                                // VM pop (float)
extern "C" MTH_tt_Vector3* fn_8007E678();                      // VM pop (vector pointer)
extern "C" void fn_8008059C(MTH_tt_Vector3* out);              // VM pop (vector copy)
extern "C" void fn_8007E434(long v);                           // VM push (long)
extern "C" MTH_tt_Vector3* __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" long LOA_pt_KeySearchRealAddress__FUlUl(unsigned long key, unsigned long idx);

extern "C" long fn_8012AB98(void* rec, long key, STR_Args* s, void* vp, float e);
extern "C" long fn_8012AC34(void* rec, long key, long a, STR_Args* s, void* vp, float e);
extern "C" void fn_8012ACE8(void* rec, long a, long b, long c, void* ctx);
extern "C" void fn_8012AD60(void* rec, long a, long b, void* ctx);
extern "C" void fn_8012ADD0(void* rec, void* ctx);
extern "C" void fn_8012AE18(void* rec, long a, void* ctx);
extern "C" long fn_8012AE70(void* rec, MTH_tt_Vector3* vp, void* ctx, float f);
extern "C" long fn_8012CDB8(void* obj, unsigned long key, const char* cls);
extern "C" void* fn_8012CD10(void* obj, const char* cls);
extern "C" void* fn_8022952C(void* t, void* sub, long a);
extern "C" void fn_8022027C(void* t, K3D_geometric* g, void* a);
extern "C" long fn_802247E4(void* t, long* p, void* e);
extern "C" long fn_8021F354();
extern "C" long fn_8021F428();
extern "C" long fn_8022441C(void* t, long a);
extern "C" long fn_802244C4();
extern "C" long fn_80224538(void* t, unsigned long a);
extern "C" long fn_80224644(void* t, unsigned long a);
extern "C" long fn_8022477C(void* t, unsigned long a, unsigned long b);
extern "C" long fn_8021F714(void* t, long a);
extern "C" void fn_80228BA8(STR_Tmp* t, long a);
extern "C" void fn_80228C40(STR_Tmp* t, void* a, void* b, long c, long d, long e, float f);
extern "C" void fn_8012C934(STR_Tmp* t);

// Takes the next record from the STR context (resolving a lazy handle first) into rec.
#define STR_TAKE_REC(rec, ctx)     { unsigned long v_ = ((CTX_*)lbl_8054DDF0)->cur;       if (v_ & 1) {           if (v_ & 0x10000) {               UNI_* u_ = (UNI_*)lbl_8054DD84;               ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(u_, u_->p0c + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));           } else {               ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84, ((CTX_*)lbl_8054DDF0)->p23804 + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));           }       } }     CTX_* ctx = (CTX_*)lbl_8054DDF0;     (rec) = (void*)ctx->cur;     ctx->cur = ctx->next;

extern "C" long fn_8012BED4(void* rec, long key, long a, long b, MTH_tt_Vector3* v, void* vp, float c, float d, float e);

extern "C" char* fn_8012BF54(char* pc) {
    float e = fn_8007F238();
    MTH_tt_Vector3* vp = fn_8007E678();
    STR_Args s;
    s.d = fn_8007F238();
    s.c = fn_8007F238();
    fn_8008059C(&s.v);
    s.b = fn_8007E2C0();
    s.a = fn_8007E2C0();
    long key = fn_8007E2C0();
    void* rec;
    STR_TAKE_REC(rec, ctx);
    fn_8007E434(fn_8012BED4(rec, key, s.a, s.b, &s.v, vp, s.c, s.d, e));
    return pc + 4;
}

// Defined after its caller (fn_8012BF54) so the caller keeps the out-of-line call (address order otherwise).
extern "C" long fn_8012BED4(void* rec, long key, long a, long b, MTH_tt_Vector3* v, void* vp, float c, float d, float e) {
    STR_Args s;
    s.a = a;
    s.b = b;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&s.v, v);
    s.c = c;
    s.d = d;
    return fn_8012AB98(rec, key, &s, vp, e);
}

extern "C" void fn_8012C0A0(void* rec, long key, long a, long b, long c, MTH_tt_Vector3* v, void* vp, float f1, float f2, float f3) {
    STR_Args s;
    __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&s.v, v);
    s.a = b;
    s.b = c;
    s.c = f1;
    s.d = f2;
    fn_8012AC34(rec, key, a, &s, vp, f3);
}

extern "C" char* fn_8012C130(char* pc) {
    float e = fn_8007F238();
    MTH_tt_Vector3* vp = fn_8007E678();
    STR_Args s;
    s.d = fn_8007F238();
    s.c = fn_8007F238();
    fn_8008059C(&s.v);
    s.b = fn_8007E2C0();
    s.a = fn_8007E2C0();
    long p8 = fn_8007E2C0();
    long key = fn_8007E2C0();
    void* rec;
    STR_TAKE_REC(rec, ctx);
    fn_8012C0A0(rec, key, p8, s.a, s.b, &s.v, vp, s.c, s.d, e);
    return pc + 4;
}

extern "C" char* fn_8012C284(char* pc) {
    long p1 = fn_8007E2C0();
    long p2 = fn_8007E2C0();
    long p3 = fn_8007E2C0();
    void* rec;
    STR_TAKE_REC(rec, ctx);
    fn_8012ACE8(rec, p3, p2, p1, (char*)ctx + 0x20000);
    return pc + 4;
}

extern "C" char* fn_8012C374(char* pc) {
    long p1 = fn_8007E2C0();
    long p2 = fn_8007E2C0();
    void* rec;
    STR_TAKE_REC(rec, ctx);
    fn_8012AD60(rec, p2, p1, (char*)ctx + 0x20000);
    return pc + 4;
}

extern "C" char* fn_8012C458(char* pc) {
    void* rec;
    STR_TAKE_REC(rec, ctx);
    fn_8012ADD0(rec, (char*)ctx + 0x20000);
    return pc + 4;
}

extern "C" char* fn_8012C524(char* pc) {
    long p1 = fn_8007E2C0();
    void* rec;
    STR_TAKE_REC(rec, ctx);
    fn_8012AE18(rec, p1, (char*)ctx + 0x20000);
    return pc + 4;
}

extern "C" char* fn_8012C5FC(char* pc) {
    float f = fn_8007F238();
    MTH_tt_Vector3* vp = fn_8007E678();
    void* rec;
    STR_TAKE_REC(rec, ctx);
    fn_8007E434(fn_8012AE70(rec, vp, (char*)ctx + 0x20000, f));
    return pc + 4;
}

extern "C" long fn_8012C6EC(void* obj, void* arg1) {
    const char* cn = K3D_material_WiiBrush::spstr_GetClassName();
    void* t = fn_8012CD10(obj, cn);
    if (t == 0) {
        return -2;
    }
    K3D_S_* k = (K3D_S_*)lbl_8054E178;
    void* saved = k->p454;
    k->p454 = ((MDF_*)obj)->pE0;
    K3D_geometric* g = ((MDF*)obj)->po_GetGeometric(-1);
    fn_8022027C(t, g, arg1);
    ((K3D_S_*)lbl_8054E178)->p454 = saved;
    return 0;
}

extern "C" long fn_8012C774(void* obj, long arg1) {
    void* t = fn_8012CD10(obj, K3D_material_WiiPaint::spstr_GetClassName());
    if (t == 0) {
        return -1;
    }
    void* r = fn_8022952C(t, (char*)obj + 0x20, arg1);
    if (r != 0) {
        return fn_8012C6EC(obj, r);
    }
    return -3;
}

extern "C" long fn_8012C7E8(void* obj, long* arg1) {
    void* t = fn_8012CD10(obj, K3D_material_WiiBrush::spstr_GetClassName());
    if (t == 0) {
        return -2;
    }
    void* e = ((MDF_*)obj)->pE0;
    K3D_S_* k = (K3D_S_*)lbl_8054E178;
    void* saved = k->p454;
    long v = *arg1;
    k->p454 = e;
    long sp8 = v;
    fn_802247E4(t, &sp8, e);
    ((K3D_S_*)lbl_8054E178)->p454 = saved;
    return 0;
}

extern "C" long fn_8012C860(void* obj, unsigned long key, void* arg2, long a3, long a4, long a5, float f) {
    STR_Tmp sp8;
    if (fn_8012CDB8(obj, *(unsigned long*)((char*)arg2 + 0xC), K3D_material_WiiBrush::spstr_GetClassName()) == 0) {
        return -2;
    }
    long r = LOA_pt_KeySearchRealAddress__FUlUl(key, 0);
    if (r == 0) {
        return -4;
    }
    fn_8012C934(&sp8);
    fn_80228C40(&sp8, (void*)r, arg2, a3, a4, a5, f);
    long res = fn_8012C6EC(obj, &sp8);
    fn_80228BA8(&sp8, 1);
    return res;
}

extern "C" void fn_8012C934(STR_Tmp* t) {
    t->w0 = 0;
    t->b4 = 0;
    t->b5 = 0;
    t->b28 = 0;
}

extern "C" long fn_8012C94C(void* obj) {
    if (fn_8012CD10(obj, K3D_material_WiiBrush::spstr_GetClassName()) == 0) {
        return -2;
    }
    fn_8021F354();
    return 0;
}

extern "C" long fn_8012C99C(void* obj) {
    if (fn_8012CD10(obj, K3D_material_WiiBrush::spstr_GetClassName()) == 0) {
        return -2;
    }
    fn_8021F428();
    return 0;
}

extern "C" long fn_8012C9EC(void* obj, long arg1) {
    void* t = fn_8012CD10(obj, K3D_material_WiiBrush::spstr_GetClassName());
    if (t == 0) {
        return -2;
    }
    fn_8022441C(t, arg1);
    return 0;
}

extern "C" long fn_8012CA44(void* obj) {
    void* t = fn_8012CD10(obj, K3D_material_WiiBrush::spstr_GetClassName());
    if (t == 0) {
        return -2;
    }
    if (*(unsigned long*)((char*)t + 0x38) == 0) {
        return -5;
    }
    fn_802244C4();
    return 0;
}

extern "C" long fn_8012CAA8(void* obj, unsigned long arg1) {
    STR_Tmp sp8;
    fn_8012C934(&sp8);
    void* t = fn_8012CD10(obj, K3D_material_WiiBrush::spstr_GetClassName());
    if (t == 0) {
        return -2;
    }
    if (arg1 >= *(unsigned long*)((char*)t + 0x38)) {
        return -3;
    }
    fn_80224538(t, arg1);
    return 0;
}

extern "C" long fn_8012CB1C(void* obj, unsigned long arg1) {
    STR_Tmp sp8;
    fn_8012C934(&sp8);
    void* t = fn_8012CD10(obj, K3D_material_WiiBrush::spstr_GetClassName());
    if (t == 0) {
        return -2;
    }
    if (arg1 >= *(unsigned long*)((char*)t + 0x38)) {
        return -3;
    }
    fn_80224644(t, arg1);
    return 0;
}

extern "C" long fn_8012CB90(void* obj, unsigned long arg1, unsigned long arg2) {
    STR_Tmp sp8;
    fn_8012C934(&sp8);
    void* t = fn_8012CD10(obj, K3D_material_WiiBrush::spstr_GetClassName());
    if (t == 0) {
        return -2;
    }
    unsigned long n = *(unsigned long*)((char*)t + 0x38);
    if (arg1 >= n) {
        return -3;
    }
    if (arg2 >= n) {
        return -3;
    }
    fn_8022477C(t, arg1, arg2);
    return 0;
}

extern "C" long fn_8012CC1C(void* obj, long arg1, long arg2) {
    void* t = fn_8012CD10(obj, K3D_material_WiiBrush::spstr_GetClassName());
    if (t == 0) {
        return -2;
    }
    long r2 = LOA_pt_KeySearchRealAddress__FUlUl(arg1, 0);
    if (r2 == 0) {
        return -4;
    }
    long r3 = LOA_pt_KeySearchRealAddress__FUlUl(arg2, 0);
    if (r3 == 0) {
        return -4;
    }
    *(long*)((char*)t + 0x2C) = r2;
    *(long*)((char*)t + 0x30) = r3;
    return 0;
}

// NONMATCHING: 89% the result variable is kept in r31 by the compiler (target keeps it in r0); logic identical
extern "C" long fn_8012CCB8(void* obj, long arg1) {
    long var = 0;
    void* t = fn_8012CD10(obj, K3D_material_WiiBrush::spstr_GetClassName());
    if (t != 0) {
        var = fn_8021F714(t, arg1);
    }
    return var;
}

// K3D material geometric lookup: obj's geometric template named cls, with the K3D root fields swapped in.
extern "C" void* fn_8012CD10(void* obj, const char* cls) {
    MDF_* o = (MDF_*)obj;
    if (o->fD8 == 0 || o->pE0 == 0 || o->pE0->h2 == 0) {
        return 0;
    }
    K3D_geometric* g = ((MDF*)obj)->po_GetGeometric(-1);
    if (g == 0) {
        return 0;
    }
    K3D_S_* k = (K3D_S_*)lbl_8054E178;
    void* old430 = k->p430;
    void* old454 = k->p454;
    k->p430 = (char*)obj + 0x20;
    ((K3D_S_*)lbl_8054E178)->p454 = o->pE0;
    void* r = g->FindTemplate(cls);
    ((K3D_S_*)lbl_8054E178)->p430 = old430;
    ((K3D_S_*)lbl_8054E178)->p454 = old454;
    return r;
}
