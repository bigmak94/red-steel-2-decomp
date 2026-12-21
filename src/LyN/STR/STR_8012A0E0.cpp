// Script API: STR (on-screen text) natives and record helpers. Packet D0246: 8012A0E0..8012AB98.
#include "LyN/lyn.h"

struct OBJ_K { char pad0[0x60]; long key60; };
struct STR_Tab { char pad0[0xc]; unsigned short n0c; char pad0e[2]; char* base10; };   // table: count at +0xC, records (stride 0x48) at +0x10
struct STR_Src { void* first; char pad4[0x14]; unsigned long flags18; };                 // object: first word at +0, flags at +0x18
struct K3D_material;

extern STR_Tab* lbl_8054E168;                                  // STR record table (pointer)
extern float MTH_gt_TrMatrixIdentity[36];
extern "C" int fn_8003C61C(wchar_t* buf, const wchar_t* fmt, ...);   // swprintf
extern "C" void fn_80279F00(long, long, wchar_t* text);
extern "C" void fn_801109FC(void* obj, long, long);
extern "C" long fn_8007E2C0();                                 // VM pop (long)
extern "C" float fn_8007F238();                                // VM pop (float)
extern "C" MTH_tt_Vector3* fn_8007E678();                      // VM pop (vector pointer)
extern "C" void* fn_80090490();                                // VM pop (OBJ pointer)
extern "C" void fn_8007E434(long v);                           // VM push (long)
extern "C" unsigned long fn_8027AB40(unsigned long set, unsigned long clr);
extern "C" unsigned long fn_8027AB70(unsigned long set, unsigned long clr);
extern "C" long fn_802793DC(long a, long b);
extern "C" long fn_8027880C(long, void*, void*, long, long, long, long, long, long, float, float);
extern "C" unsigned short* fn_8027A07C(long idx);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_8006D108(void* p, long a, long b);
extern "C" long fn_8001DDA8(void* a, void* b, void* c, void* d, void* e, void* f, float* g, float* h);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" double PSVECMag(const MTH_tt_Vector3* v);
extern "C" void fn_8012AB60(MTH_tt_Vector3* v, float s);
void MTH_Vec3Add(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
struct MTH_tt_TrMatrix;
struct K3D_VisualInstance;
enum GOM_Type { GOM_Type_9 = 9 };
struct K3D_geometric {
    char pad0[0x28];
    MTH_tt_Vector3* p28;                       // vertex array (fallback when no GOM buffer)
    char pad2C[0x50 - 0x2C];
    char* p50;                                 // UV pairs (s16 u, s16 v), 4 bytes each
    char pad54[0x5C - 0x54];
    unsigned long n5C;                         // triangle record count
    char* p60;                                 // triangle entries, stride 0x18
    void* po_GetGOM(GOM_Type t, unsigned long a);
};
struct STR_Ent { unsigned long n0; char pad4[4]; char* p8; char pad0c[0xc]; };   // triangle entry, stride 0x18
struct MDF { char pad0[0x18]; void* p18; K3D_geometric* po_GetGeometric(long i); };
struct STR_Args { MTH_tt_Vector3 v; long a; long b; float c; float d; };
class GOM_vgizmo {
public:
    void GetCurrentBuffer(K3D_VisualInstance* vi, MTH_tt_TrMatrix* mtx, MTH_tt_Vector3** a, MTH_tt_Vector3** b, MTH_tt_Vector3** c);
};
extern char** lbl_8054DE1C;
extern long lbl_8054DE20;
extern long lbl_8054DE24;

void STR_InsVector_C(long a, long b, MTH_tt_Vector3* v);
void STR_InsGaoKey_C(long a, long b, OBJ* o);
int STR2_SetMaterial(K3D_material* m);
void STR2_Delete(long idx);

extern "C" char* fn_8012A0E0(char* pc) {
    long a;
    long b;
    MTH_tt_Vector3* v;
    v = fn_8007E678();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    STR_InsVector_C(a, b, v);
    return pc + 4;
}

void STR_InsGaoKey_C(long a, long b, OBJ* o) {
    wchar_t buf[64];
    if (o) fn_8003C61C(buf, L"%X", ((OBJ_K*)o)->key60);
    else fn_8003C61C(buf, L"<Invalid Key>");
    fn_80279F00(a, b, buf);
}

extern "C" char* fn_8012A19C(char* pc) {
    long a;
    long b;
    OBJ* o;
    o = (OBJ*)fn_80090490();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    STR_InsGaoKey_C(a, b, o);
    return pc + 4;
}

extern "C" char* fn_8012A1E8(char* pc) {
    wchar_t buf[64];
    long a;
    long b;
    fn_8007E2C0();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_8003C61C(buf, L"<Not Engine Available>");
    fn_80279F00(a, b, buf);
    return pc + 4;
}

void STR_InsGaoName_C(long a, long b, OBJ* o) {
    STR_InsGaoKey_C(a, b, o);
}

extern "C" char* fn_8012A250(char* pc) {
    long a;
    long b;
    OBJ* o;
    o = (OBJ*)fn_80090490();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    STR_InsGaoKey_C(a, b, o);
    return pc + 4;
}

int STR_MaterialSet_C(K3D_material* m) {
    return STR2_SetMaterial(m);
}

extern "C" char* fn_8012A2A0(char* pc) {
    fn_8007E434(STR2_SetMaterial((K3D_material*)fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_8012A2D8(char* pc) {
    long clr = fn_8007E2C0();
    long set = fn_8007E2C0();
    fn_8007E434(fn_8027AB40(set, clr));
    return pc + 4;
}

extern "C" char* fn_8012A31C(char* pc) {
    long clr = fn_8007E2C0();
    long set = fn_8007E2C0();
    fn_8007E434(fn_8027AB70(set, clr));
    return pc + 4;
}

// Sets record idx: matrix pointer at +0x40 (identity when src is null), flag byte at +0x44.
extern "C" void fn_8012A360(long idx, STR_Src* src, unsigned long flag) {
    if (idx < 0) return;
    if (idx >= lbl_8054E168->n0c) return;
    char* e = lbl_8054E168->base10 + idx * 0x48;
    void* m;
    if (src) {
        if (src->flags18 & 0x08000000) fn_801109FC(src, 1, 1);
        m = src->first;
    } else {
        m = MTH_gt_TrMatrixIdentity;
    }
    *(void**)(e + 0x40) = m;
    *(unsigned char*)(e + 0x44) = (unsigned char)flag;
}

extern "C" char* fn_8012A3F4(char* pc) {
    long flag = fn_8007E2C0();
    STR_Src* src = (STR_Src*)fn_80090490();
    long idx = fn_8007E2C0();
    fn_8012A360(idx, src, flag);
    return pc + 4;
}

// Byte at record +0x15 (set from a script value).
extern "C" void fn_8012A440(long idx, unsigned long v) {
    if (idx < 0) return;
    if (idx >= lbl_8054E168->n0c) return;
    *(unsigned char*)(lbl_8054E168->base10 + idx * 0x48 + 0x15) = (unsigned char)v;
}

extern "C" char* fn_8012A470(char* pc) {
    long v = fn_8007E2C0();
    long idx = fn_8007E2C0();
    fn_8012A440(idx, v);
    return pc + 4;
}

extern "C" char* fn_8012A4B0(char* pc) {
    long h = fn_8007E2C0();
    STR2_Delete(h);
    return pc + 4;
}

extern "C" char* fn_8012A4E4(char* pc) {
    long idx = fn_8007E2C0();
    fn_8007E434((long)fn_8027A07C(idx));
    return pc + 4;
}

extern "C" char* fn_8012A51C(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_8007E434(fn_802793DC(a, b));
    return pc + 4;
}

// Byte at record +0x17.
extern "C" void fn_8012A560(long idx, unsigned long v) {
    if (idx < 0) return;
    if (idx >= lbl_8054E168->n0c) return;
    *(unsigned char*)(lbl_8054E168->base10 + idx * 0x48 + 0x17) = (unsigned char)v;
}

extern "C" char* fn_8012A590(char* pc) {
    long v = fn_8007E2C0();
    long idx = fn_8007E2C0();
    fn_8012A560(idx, v);
    return pc + 4;
}

extern "C" char* fn_8012A5D0(char* pc) {
    float f31;
    float f30;
    MTH_tt_Vector3* vB;
    long c4;
    long c3;
    long c2;
    MTH_tt_Vector3* vA;
    f30 = fn_8007F238();
    c2 = fn_8007E2C0();
    c3 = fn_8007E2C0();
    c4 = fn_8007E2C0();
    f31 = fn_8007F238();
    vB = fn_8007E678();
    vA = fn_8007E678();
    long r = fn_8027880C(-1, vA, vB, c4, c3, c2, 0, -1, 0, f31, f30);
    fn_8007E434(r);
    return pc + 4;
}

extern "C" char* fn_8012A678(char* pc) {
    float f31;
    float f30;
    MTH_tt_Vector3* vB;
    long c5;
    long c4;
    long c3;
    long c1;
    MTH_tt_Vector3* vA;
    c1 = fn_8007E2C0();
    f30 = fn_8007F238();
    c3 = fn_8007E2C0();
    c4 = fn_8007E2C0();
    c5 = fn_8007E2C0();
    f31 = fn_8007F238();
    vB = fn_8007E678();
    vA = fn_8007E678();
    long r = fn_8027880C(-1, vA, vB, c5, c4, c3, c1, -1, 0, f31, f30);
    fn_8007E434(r);
    return pc + 4;
}

extern "C" char* fn_8012A728(char* pc) {
    long n = fn_8007E2C0();
    long sz = n * 4;
    long top = lbl_8054DE20;
    long cnt = lbl_8054DE24;
    lbl_8054DE20 = top - 4;
    long i = cnt - 1;
    char** base = lbl_8054DE1C;
    lbl_8054DE24 = i;
    char* p = base[i];
    memset_generic(p, 0, sz);
    return pc + 4;
}

// Triangle sample: world corners of a 3-vertex record (matrix copy spB8, translation at +0x80), UVs of the
// corners and barycentric weights of the point; writes the interpolated point into *arg2 (x, y) and the weights.
// NONMATCHING: 97.2% saved-GPR numbering of the locals (target: matrix pointer in r31, geo r30, record r29, j r28) and the
// position of two stfs; stack layout matches (the two lengths are a float[2] in memory, uvp has four slots; the
// asm block uses register float locals; sp138 is the matrix translation at spB8+0x80); logic verified
extern "C" long fn_8012A788(MDF* arg0, MTH_tt_Vector3* arg1, STR_Args* arg2) {
    char mtx[0x90];
    MTH_tt_Vector3 tri[3];
    float uv[3][2];
    MTH_tt_Vector3 e2;
    MTH_tt_Vector3 e1;
    MTH_tt_Vector3 p2;
    MTH_tt_Vector3 p1;
    MTH_tt_Vector3 q3C;
    MTH_tt_Vector3 q30;
    float* uvp[4];
    float len[2];
    MTH_tt_Vector3* base;
    long spC;
    float w;
    K3D_geometric* geo;
    STR_Ent* ent;
    GOM_vgizmo* gom;
    char* rec;
    unsigned long j;

    arg2->v.z = 0.0f;
    arg2->v.y = 0.0f;
    arg2->v.x = 0.0f;
    geo = arg0->po_GetGeometric(-1);
    if (geo == 0) return 0;
    if ((unsigned long)arg2->a >= geo->n5C) return 0;
    ent = (STR_Ent*)(geo->p60 + arg2->a * 0x18);
    if ((unsigned long)arg2->b >= ent->n0) return 0;
    base = geo->p28;
    {
        void* src = fn_8006D108(arg0->p18, 1, 1);
        if ((void*)mtx != src) memcpy(mtx, src, 0x90);
    }
    gom = (GOM_vgizmo*)geo->po_GetGOM(GOM_Type_9, 0);
    if (gom != 0) {
        gom->GetCurrentBuffer((K3D_VisualInstance*)((char*)arg0 + 0x20), (MTH_tt_TrMatrix*)mtx, &base, (MTH_tt_Vector3**)&spC, 0);
        if (base == 0) base = geo->p28;
    }
    rec = ent->p8 + arg2->b * 0xC;
    for (j = 0; j < 3; j++) {
        unsigned short* tr = (unsigned short*)(rec + j * 2);
        unsigned long vi = tr[0];
        MTH_tt_Vector3* d = &tri[j];
        {
            register const char* mp = mtx;
            register const MTH_tt_Vector3* v = (const MTH_tt_Vector3*)((char*)base + vi * 0xC);
            register MTH_tt_Vector3* dd = d;
            register float rf0, rf1, rf2, rf3, rf4, rf5;
            asm {
                psq_l rf1, 0(mp), 0, 0
                psq_l rf0, 0x18(mp), 1, 0
                psq_l rf5, 0(v), 0, 0
                psq_l rf4, 8(v), 1, 0
                ps_muls0 rf3, rf1, rf5
                psq_l rf1, 0x10(mp), 0, 0
                ps_madds1 rf2, rf1, rf5, rf3
                psq_l rf1, 0x20(mp), 0, 0
                ps_madds0 rf3, rf1, rf4, rf2
                psq_l rf2, 0x8(mp), 1, 0
                ps_merge00 rf1, rf2, rf0
                psq_l rf0, 0x28(mp), 1, 0
                psq_st rf3, 0(dd), 0, 0
                ps_mul rf2, rf5, rf1
                ps_mul rf1, rf4, rf0
                ps_sum0 rf0, rf2, rf0, rf2
                ps_add rf0, rf1, rf0
                psq_st rf0, 8(dd), 1, 0
            }
        }
        MTH_Vec3Add(d, d, (const MTH_tt_Vector3*)(mtx + 0x80));
        {
            unsigned long ui = tr[3];
            short* t = (short*)(geo->p50 + ui * 4);
            uvp[j] = uv[j];
            uv[j][0] = (float)t[0] / 1024.0f;
            uv[j][1] = (float)t[1] / 1024.0f;
        }
    }
    fn_80010CE0(&e1, &tri[1], &tri[0]);
    {
        double m1 = PSVECMag(&e1);
        len[0] = m1;
        fn_8012AB60(&e1, m1);
    }
    fn_80010CE0(&e2, &tri[2], &tri[0]);
    {
        double m2 = PSVECMag(&e2);
        len[1] = m2;
        fn_8012AB60(&e2, m2);
    }
    MTH_Vec3Add(&p1, &tri[0], &e1);
    MTH_Vec3Add(&p2, arg1, &e2);
    if (fn_8001DDA8(&tri[0], &p1, arg1, &p2, &q30, &q3C, &arg2->c, &w) == 0) return 1;
    arg2->c = arg2->c / len[0];
    MTH_Vec3Add(&p1, &tri[0], &e2);
    MTH_Vec3Add(&p2, arg1, &e1);
    if (fn_8001DDA8(&tri[0], &p1, arg1, &p2, &q30, &q3C, &arg2->d, &w) == 0) return 1;
    {
        float f4 = arg2->c;
        float f5 = arg2->d / len[1];
        arg2->d = f5;
        w = (1.0f - f4) - f5;
        arg2->v.x = f5 * uvp[2][0] + (w * uvp[0][0] + f4 * uvp[1][0]);
        arg2->v.y = f5 * uvp[2][1] + (w * uvp[0][1] + f4 * uvp[1][1]);
    }
    return 1;
}

// v *= (s != 0 ? 1/s : 0): reciprocal estimate (fres) of s, then the 3-vector scaled in paired singles.
// The zero test appears twice in the target (nested inline reciprocal helper inside a zero-guarded ternary).
inline float STR_InvNoZero(float s) { return (0.0f == s) ? 0.0f : __fres(s); }
extern "C" void fn_8012AB60(MTH_tt_Vector3* v, float s) {
    float inv = (0.0f == s) ? 0.0f : STR_InvNoZero(s);
    register MTH_tt_Vector3* _p = v;
    register float _s = inv;
    register float _a, _b, _c, _d;
    asm {
        psq_l _a, 0(_p), 0, 0
        psq_l _b, 8(_p), 1, 0
        ps_muls0 _c, _a, _s
        ps_muls0 _d, _b, _s
        psq_st _c, 0(_p), 0, 0
        psq_st _d, 8(_p), 1, 0
    }
}
