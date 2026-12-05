// Script API: RAY (ray casts) natives and helpers, main.dol 0x80081C24-0x80082780 (packet D0467).
#include "LyN/lyn.h"

struct RAY_Hdr { char pad[0xa]; unsigned short type; };
struct RAY_MatA { long f0, f4, f8, fc, f10; float f14, f18, f1c, f20, f24; char pad[0x34 - 0x28]; long f34; };
struct RAY_MatB { long f0, f4, f8, fc; };
struct RAY_Result { char pad[0x30]; long f30; long f34; RAY_MatA* a; RAY_MatB* b; long mat; RAY_Hdr* hdr; };
extern RAY_Result lbl_804AC478;     // last ray-cast result
#define G lbl_804AC478

// gs_MeshReaper (0x5C bytes), only the fields this file reads
struct RAY_Reaper { MTH_tt_Vector3 v0; char p0[0x30 - 0xC]; long f30; long f34; char p1[0x5C - 0x38]; };
extern RAY_Reaper gs_MeshReaper;

// gs_MeshReaperParams (0x58 bytes): flag/value pairs for the reaper settings
struct RAY_MRP {
    long f00, f04, f08, f0c, f10, f14, f18, f1c, f20, f24;
    long f28; float f2c; long f30; float f34; long f38; float f3c; long f40; float f44; long f48; float f4c;
    long f50, f54;
};
extern RAY_MRP gs_MeshReaperParams;

struct VID_tt_MeshReaperParams_;
class ViD { public: void ReinitMeshReaperParams(VID_tt_MeshReaperParams_* p); };
extern ViD* lbl_8054DD84;           // ViD universe

// script VM value stack (pointer array + count + offset) and float store
extern char* lbl_8054DE18;
extern long lbl_8054DE20;
extern char** lbl_8054DE1C;
extern long lbl_8054DE24;

extern "C" long fn_8007E2C0();                                        // VM pop (long)
extern "C" float fn_8007F238();                                       // VM pop (float)
extern "C" MTH_tt_Vector3* fn_8007E678();                             // VM pop (vector pointer)
extern "C" void fn_8007E434(long v);                                  // VM push (long)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                       // VM push (vector)
extern "C" void fn_8008059C(MTH_tt_Vector3* out);                     // VM pop (vector value)
extern "C" OBJ* fn_800817F0();
extern "C" long fn_8013BFBC(void* obj, MTH_tt_Vector3* out, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c);

extern "C" char* fn_80081C24(char* pc) {
    fn_8007E434(G.f34);
    return pc + 4;
}

extern "C" long fn_80081C60() {
    return ((unsigned char)G.f30) | (G.f34 << 8);
}

extern "C" char* fn_80081C80(char* pc) {
    fn_8007E434(fn_80081C60());
    return pc + 4;
}

extern "C" long fn_80081CB4() {
    return ((unsigned char)gs_MeshReaper.f30) | (gs_MeshReaper.f34 << 8);
}

extern "C" char* fn_80081CD4(char* pc) {
    fn_8007E434(fn_80081CB4());
    return pc + 4;
}

extern "C" float fn_80081D08(long id) {
    if (!G.hdr) return 0.0f;
    switch (id) {
    case 0: if (G.hdr->type != 0x14 || !G.a) return 0.0f; return G.a->f14;
    case 1: if (G.hdr->type != 0x14 || !G.a) return 0.0f; return G.a->f18;
    case 2: if (G.hdr->type != 0x14 || !G.a) return 0.0f; return G.a->f1c;
    case 3: if (G.hdr->type != 0x14 || !G.a) return 0.0f; return G.a->f20;
    case 4: if (G.hdr->type != 0x14 || !G.a) return 0.0f; return G.a->f24;
    }
    return 0.0f;
}

// NONMATCHING: 91% register allocation of the stack-push sequence (logic verified)
extern "C" char* fn_80081E20(char* pc) {
    float v = fn_80081D08(fn_8007E2C0());
    *(float*)(lbl_8054DE18 + lbl_8054DE20) = v;
    long n = lbl_8054DE24;
    char* base = lbl_8054DE18;
    long off = lbl_8054DE20;
    long n1 = n + 1;
    lbl_8054DE1C[n] = base + off;
    lbl_8054DE24 = n1;
    lbl_8054DE20 = lbl_8054DE20 + 4;
    return pc + 4;
}

long RAY_GMat_Geti_C(long id) {
    if (!G.hdr) return 0;
    switch (id) {
    case 6: return G.mat;
    case 0: if (G.hdr->type != 0x14 || !G.a) return 0; return G.a->f0;
    case 1: if (G.hdr->type != 0x14 || !G.a) return 0; return G.a->f34;
    case 3: if (G.hdr->type != 0x14 || !G.a) return 0; return G.a->f8;
    case 4: if (G.hdr->type != 0x14 || !G.a) return 0; return G.a->fc;
    case 5: if (G.hdr->type != 0x14 || !G.a) return 0; return G.a->f10;
    case 7: if (G.hdr->type != 0x14 || !G.b) return 0; return G.b->f0;
    case 2: if (G.hdr->type != 0x14 || !G.b) return 0; return G.b->f4;
    case 8: if (G.hdr->type != 0x14 || !G.b) return 0; return G.b->f8;
    case 9: if (G.hdr->type != 0x14 || !G.b) return 0; return G.b->fc;
    }
    return 0;
}

extern "C" char* fn_80082044(char* pc) {
    fn_8007E434(RAY_GMat_Geti_C(fn_8007E2C0()));
    return pc + 4;
}

extern "C" void fn_8008207C(void* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c, float f1, float f2,
                            long d7, long d8, long d9, long d10, long d11, MTH_tt_Vector3* out) {
    fn_8013BFBC(obj, out, a, b, c);
    MTH_M_VecCopy(out, &gs_MeshReaper.v0);
    lbl_8054DD84->ReinitMeshReaperParams((VID_tt_MeshReaperParams_*)&gs_MeshReaperParams);
}

extern "C" char* fn_800820E8(char* pc) {
    MTH_tt_Vector3 out;
    OBJ* obj = fn_800817F0();
    gs_MeshReaperParams.f0c = fn_8007E2C0();
    gs_MeshReaperParams.f14 = fn_8007E2C0();
    gs_MeshReaperParams.f04 = fn_8007E2C0();
    gs_MeshReaperParams.f1c = fn_8007E2C0();
    gs_MeshReaperParams.f24 = fn_8007E2C0();
    gs_MeshReaperParams.f34 = fn_8007F238();
    gs_MeshReaperParams.f2c = fn_8007F238();
    MTH_tt_Vector3* a;
    MTH_tt_Vector3* b;
    long c;
    c = fn_8007E2C0();
    b = fn_8007E678();
    a = fn_8007E678();
    fn_8008207C(obj, a, b, c, gs_MeshReaperParams.f2c, gs_MeshReaperParams.f34, gs_MeshReaperParams.f04,
                gs_MeshReaperParams.f14, gs_MeshReaperParams.f0c, gs_MeshReaperParams.f1c,
                gs_MeshReaperParams.f24, &out);
    fn_8007F080(&out);
    return pc + 4;
}

extern "C" void fn_800821BC(long id, float v) {
    switch (id) {
    case 0: gs_MeshReaperParams.f2c = v; gs_MeshReaperParams.f28 = 1; break;
    case 1: gs_MeshReaperParams.f34 = v; gs_MeshReaperParams.f30 = 1; break;
    case 2: gs_MeshReaperParams.f3c = v; gs_MeshReaperParams.f38 = 1; break;
    case 3: gs_MeshReaperParams.f44 = v; gs_MeshReaperParams.f40 = 1; break;
    case 4: gs_MeshReaperParams.f4c = v; gs_MeshReaperParams.f48 = 1; break;
    }
}

extern "C" char* fn_80082260(char* pc) {
    float v = fn_8007F238();
    long id = fn_8007E2C0();
    fn_800821BC(id, v);
    return pc + 4;
}

extern "C" void fn_800822A8(long id, long b, float v) {
    switch (id) {
    case 0: gs_MeshReaperParams.f2c = v; gs_MeshReaperParams.f28 = (b != 0); break;
    case 1: gs_MeshReaperParams.f34 = v; gs_MeshReaperParams.f30 = (b != 0); break;
    case 2: gs_MeshReaperParams.f3c = v; gs_MeshReaperParams.f38 = (b != 0); break;
    case 3: gs_MeshReaperParams.f44 = v; gs_MeshReaperParams.f40 = (b != 0); break;
    case 4: gs_MeshReaperParams.f4c = v; gs_MeshReaperParams.f48 = (b != 0); break;
    }
}

extern "C" char* fn_80082360(char* pc) {
    long b = fn_8007E2C0();
    float v = fn_8007F238();
    long id = fn_8007E2C0();
    fn_800822A8(id, b, v);
    return pc + 4;
}

extern "C" void fn_800823B4(long id, long b) {
    switch (id) {
    case 0: gs_MeshReaperParams.f04 = (b != 0); break;
    case 1: gs_MeshReaperParams.f0c = (b != 0); break;
    case 2: gs_MeshReaperParams.f14 = (b != 0); break;
    case 3: gs_MeshReaperParams.f1c = (b != 0); break;
    case 4: gs_MeshReaperParams.f24 = (b != 0); break;
    case 5: gs_MeshReaperParams.f50 = b; break;
    case 6: gs_MeshReaperParams.f54 = b; break;
    }
}

extern "C" char* fn_80082488(char* pc) {
    long b = fn_8007E2C0();
    long id = fn_8007E2C0();
    fn_800823B4(id, b);
    return pc + 4;
}

extern "C" void fn_800824C8(long id, long a, long b) {
    switch (id) {
    case 0: gs_MeshReaperParams.f04 = (a != 0); gs_MeshReaperParams.f00 = (b != 0); break;
    case 1: gs_MeshReaperParams.f0c = (a != 0); gs_MeshReaperParams.f08 = (b != 0); break;
    case 2: gs_MeshReaperParams.f14 = (a != 0); gs_MeshReaperParams.f10 = (b != 0); break;
    case 3: gs_MeshReaperParams.f1c = (a != 0); gs_MeshReaperParams.f18 = (b != 0); break;
    case 4: gs_MeshReaperParams.f24 = (a != 0); gs_MeshReaperParams.f20 = (b != 0); break;
    case 5: gs_MeshReaperParams.f50 = a; break;
    case 6: gs_MeshReaperParams.f54 = a; break;
    }
}

extern "C" char* fn_800825D8(char* pc) {
    long p1 = fn_8007E2C0();
    long p2 = fn_8007E2C0();
    long id = fn_8007E2C0();
    fn_800824C8(id, p2, p1);
    return pc + 4;
}

extern "C" void fn_80082624(void* obj, MTH_tt_Vector3* a, MTH_tt_Vector3* b, long c, MTH_tt_Vector3* out) {
    fn_8013BFBC(obj, out, a, b, c);
    MTH_M_VecCopy(out, &gs_MeshReaper.v0);
    lbl_8054DD84->ReinitMeshReaperParams((VID_tt_MeshReaperParams_*)&gs_MeshReaperParams);
}

// NONMATCHING: 99.9% register allocation around the vector pops (logic verified)
extern "C" char* fn_80082694(char* pc) {
    OBJ* obj = fn_800817F0();
    long c = fn_8007E2C0();
    MTH_tt_Vector3 v1, v2, out;
    fn_8008059C(&v1);
    fn_8008059C(&v2);
    fn_80082624(obj, &v2, &v1, c, &out);
    fn_8007F080(&out);
    return pc + 4;
}

// NONMATCHING: 99.6% register allocation around the vector pops (logic verified)
extern "C" char* fn_80082700(char* pc) {
    OBJ* obj = fn_800817F0();
    long c = fn_8007E2C0();
    MTH_tt_Vector3 v1, v2, out;
    fn_8008059C(&v1);
    fn_8008059C(&v2);
    long r = fn_8013BFBC(obj, &out, &v2, &v1, c);
    lbl_8054DD84->ReinitMeshReaperParams((VID_tt_MeshReaperParams_*)&gs_MeshReaperParams);
    fn_8007E434(r);
    return pc + 4;
}

#undef G
