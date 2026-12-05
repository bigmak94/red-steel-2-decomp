// Dynamics (DYN) script-native registration, impulse helpers and flag/mass/vector natives, engine 0x800A7E88-0x800A9684
// (packet D0538). The natives follow the script-VM pattern of DYN_800A9684.cpp: DYN_TAKE_CUR pops the current DYN,
// the pops (fn_8007E2C0 long, fn_8007F238 float, fn_8007E678 vector, fn_8007E2EC pointer, fn_80090490 OBJ*) read the
// arguments last-first, and every native returns pc + 4.
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_tt_Matrix44, MTH_M_VecCopy, opaque OBJ

#define DYN_U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define DYN_S32(p, o) (*(long*)((char*)(p) + (o)))
#define DYN_FLT(p, o) (*(float*)((char*)(p) + (o)))

struct MTH_tt_TrMatrix;
struct DYN {
    static void ComputePosAfterDt(float dt, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float gain,
                                  const MTH_tt_Vector3* c, const MTH_tt_Vector3* d, const MTH_tt_Vector3* e,
                                  MTH_tt_Vector3* out, MTH_tt_TrMatrix* m, unsigned long flags);
    static void MinimumImpulseWithZ(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float mass,
                                    const MTH_tt_Vector3* c, const MTH_tt_Vector3* d, float dt, float* pf,
                                    MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, unsigned long flags);
    static void MinimumImpulse(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float mass,
                               const MTH_tt_Vector3* c, const MTH_tt_Vector3* d, float* pf,
                               MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, unsigned long flags);
};

extern void* lbl_8054DDF0;                  // script-VM globals: handle queue at +0x2380C, next head at +0x23810
extern void* lbl_8054DD84;                  // universe (ViD singleton)
extern char lbl_804B2904[0x28];             // script native table

struct DYN_NativeRec_ { char* (*fn)(char*); unsigned long key; unsigned long zero; };   // 12-byte registration record

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80025B18(void* table, unsigned long key, void* rec);                 // register native
extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned short gen);
extern "C" long fn_8007E2C0();              // pop long
extern "C" float fn_8007F238();             // pop float
extern "C" MTH_tt_Vector3* fn_8007E678();   // pop vector
extern "C" void* fn_8007E2EC();             // pop pointer
extern "C" OBJ* fn_80090490();              // pop OBJ*
extern "C" void fn_8007E434(long v);        // push long
extern "C" void fn_8007F298(float f);       // push float
extern "C" void fn_8007F080(MTH_tt_Vector3* v);   // push vector
extern "C" void fn_800865BC(MTH_tt_Vector3* v, float s);   // v *= s
extern "C" void* fn_8006D108(OBJ* o, long a, long b);      // OBJ -> matrix record (translation at +0x80)
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// Takes the current DYN: resolve the queue head when bit 0 is set (bit 16 selects the universe pool, otherwise
// the pool at +0x23804), then the pending head at +0x23810 becomes the head.
#define DYN_TAKE_CUR(dst) { char* s_ = (char*)lbl_8054DDF0 + 0x20000; unsigned long v_ = *(unsigned long*)(s_ + 0x380c); if (v_ & 1) { if (v_ & 0x10000) { *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17, (v_ & 0xffff) >> 1); } else { *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v_ & 0xffff0000) >> 17, (v_ & 0xffff) >> 1); } } dst = *(char**)((char*)lbl_8054DDF0 + 0x2380c); *(void**)((char*)lbl_8054DDF0 + 0x2380c) = *(void**)((char*)lbl_8054DDF0 + 0x23810); }

// 12-byte vector moves with literal displacements (psq_l / psq_st at the offsets the target uses).
#define DYN_VEC_STORE(base, o0, o1, src) { \
    register char* _b = (char*)(base); \
    register const MTH_tt_Vector3* _s = (src); \
    asm { psq_l f0, 0(_s), 0, 0; psq_st f0, o0(_b), 0, 0; psq_l f0, 8(_s), 1, 0; psq_st f0, o1(_b), 1, 0 } \
}
#define DYN_VEC_LOAD(out, base, o0, o1) { \
    register const char* _b = (char*)(base); \
    register MTH_tt_Vector3* _d = (out); \
    asm { psq_l f0, o0(_b), 0, 0; psq_st f0, 0(_d), 0, 0; psq_l f0, o1(_b), 1, 0; psq_st f0, 8(_d), 1, 0 } \
}

// Script natives of this packet and of the neighbouring DYN files (registered below).
extern "C" char* fn_800A917C(char* pc);
extern "C" char* fn_800A9268(char* pc);
extern "C" char* fn_800A9388(char* pc);
extern "C" char* fn_800A94A0(char* pc);
extern "C" char* fn_800A9594(char* pc);
extern "C" char* fn_800A968C(char* pc);
extern "C" char* fn_800A9948(char* pc);
extern "C" char* fn_800A9C0C(char* pc);
extern "C" char* fn_800A8CA0(char* pc);
extern "C" char* fn_800A9A34(char* pc);
extern "C" char* fn_800A8AB8(char* pc);
extern "C" char* fn_800A9B20(char* pc);
extern "C" char* fn_800A8EF8(char* pc);
extern "C" char* fn_800A8944(char* pc);
extern "C" char* fn_800A9770(char* pc);
extern "C" char* fn_800A985C(char* pc);
extern "C" char* fn_800A9098(char* pc);
extern "C" char* fn_800A8FC0(char* pc);
extern "C" char* fn_800AAA40(char* pc);
extern "C" char* fn_800AABE0(char* pc);
extern "C" char* fn_800AAD80(char* pc);
extern "C" char* fn_800AAB10(char* pc);
extern "C" char* fn_800AACB0(char* pc);
extern "C" char* fn_800AAE50(char* pc);
extern "C" char* fn_800A9CE4(char* pc);
extern "C" char* fn_800A9DCC(char* pc);
extern "C" char* fn_800A9EBC(char* pc);
extern "C" char* fn_800A9F8C(char* pc);
extern "C" char* fn_800AA1FC(char* pc);
extern "C" char* fn_800AA05C(char* pc);
extern "C" char* fn_800AA12C(char* pc);
extern "C" char* fn_800AA81C(char* pc);
extern "C" char* fn_800AA978(char* pc);
extern "C" char* fn_800AA2F8(char* pc);
extern "C" char* fn_800AA3FC(char* pc);
extern "C" char* fn_800AA538(char* pc);
extern "C" char* fn_800AA650(char* pc);
extern "C" char* fn_800AA740(char* pc);
extern "C" char* fn_800ABA74(char* pc);
extern "C" char* fn_800ABB9C(char* pc);
extern "C" char* fn_800AAF20(char* pc);
extern "C" char* fn_800AB044(char* pc);
extern "C" char* fn_800AB140(char* pc);
extern "C" char* fn_800AB288(char* pc);
extern "C" char* fn_800AB3AC(char* pc);
extern "C" char* fn_800AB940(char* pc);
extern "C" char* fn_800AB4C8(char* pc);
extern "C" char* fn_800AB5F4(char* pc);
extern "C" char* fn_800AB848(char* pc);
extern "C" char* fn_800AB738(char* pc);
extern "C" char* fn_800ABCC8(char* pc);
extern "C" char* fn_800ABDFC(char* pc);

// ---- 0x800A7E88: registers the 52 DYN natives in the script table, key = (N << 16) + the u16 at self+0xA
extern "C" void fn_800A7E88(char* self) {
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A917C; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x10000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A9268; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x20000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A9388; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x30000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A94A0; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x40000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A9594; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x50000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A968C; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x60000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A9948; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x90000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A9C0C; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xA0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A8CA0; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xD0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A9A34; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xE0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A8AB8; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xF0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A9B20; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x100000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A8EF8; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x110000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A8944; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x120000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A9770; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x1E0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A985C; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x1F0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A9098; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x220000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A8FC0; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x230000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AAA40; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x320000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AABE0; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x330000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AAD80; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x340000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AAB10; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x350000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AACB0; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x360000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AAE50; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x370000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A9CE4; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x640000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A9DCC; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x660000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A9EBC; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x700000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800A9F8C; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x710000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AA1FC; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x720000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AA05C; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x730000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AA12C; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x740000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AA81C; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x960000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AA978; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x970000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AA2F8; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xC80000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AA3FC; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xC90000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AA538; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xCA0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AA650; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xCB0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AA740; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xCC0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800ABA74; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xCE0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800ABB9C; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xCF0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AAF20; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xFA0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AB044; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xFB0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AB140; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xFC0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AB288; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xFD0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AB3AC; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xFE0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AB940; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0xFF0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AB4C8; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x1000000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AB5F4; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x1010000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AB848; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x1020000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800AB738; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x1030000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800ABCC8; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x12C0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
    { DYN_NativeRec_ r; memset(&r, 0, 0xc); r.fn = fn_800ABDFC; unsigned long k = (unsigned long)*(unsigned short*)(self + 0xa) + 0x12D0000; r.key = k; fn_80025B18(lbl_804B2904, k, &r); }
}

// ---- 0x800A8944: native, DYN::ComputePosAfterDt on the popped vectors, pushes the result
// NONMATCHING: 98.4% register allocation of the vector pops
extern "C" char* fn_800A8944(char* pc) {
    OBJ* obj = fn_80090490();
    unsigned long flags = (unsigned long)fn_8007E2C0();
    float gain = fn_8007F238();
    MTH_tt_Vector3* v1 = fn_8007E678();
    MTH_tt_Vector3* v2 = fn_8007E678();
    MTH_tt_Vector3* v3 = fn_8007E678();
    MTH_tt_Vector3* v4 = fn_8007E678();
    MTH_tt_Vector3* v5 = fn_8007E678();
    float dt = fn_8007F238();
    MTH_tt_Vector3 tmp;
    MTH_tt_TrMatrix* mat = obj ? (MTH_tt_TrMatrix*)fn_8006D108(obj, 1, 1) : 0;
    DYN::ComputePosAfterDt(dt, v5, v4, gain, v1, v3, v2, &tmp, mat, flags);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x800A8A1C: integrates the DYN's position over dt (self->obj matrix translation, speed at +0x310, gravity +0x2F8)
extern "C" void fn_800A8A1C(float dt, DYN* self, MTH_tt_Vector3* out) {
    MTH_tt_Vector3* pos = (MTH_tt_Vector3*)((char*)fn_8006D108(*(OBJ**)((char*)self + 0x18), 1, 1) + 0x80);
    MTH_tt_TrMatrix* mat = (MTH_tt_TrMatrix*)fn_8006D108(*(OBJ**)((char*)self + 0x18), 1, 1);
    DYN::ComputePosAfterDt(dt, pos, (const MTH_tt_Vector3*)((char*)self + 0x310), DYN_FLT(self, 0x2d8),
                           (const MTH_tt_Vector3*)((char*)self + 0x2ec), (const MTH_tt_Vector3*)((char*)self + 0x2f8),
                           (const MTH_tt_Vector3*)((char*)self + 0x304), out, mat, DYN_U32(self, 0x31c));
}

// ---- 0x800A8AB8: native, DYN_800A8A1C on the current DYN with a popped float, pushes the result vector
// NONMATCHING: 87.2% take-pop register allocation (context pointer in r3 not r4)
extern "C" char* fn_800A8AB8(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    float f = fn_8007F238();
    MTH_tt_Vector3 tmp;
    fn_800A8A1C(f, (DYN*)cur, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x800A8B98: impulse of the DYN (gravity * mass + the vector at +0x304), minimum-impulse variant by dt sign
// NONMATCHING: 99.8% register allocation of the impulse arguments
void DYN_Impulse_C(DYN* self, MTH_tt_Vector3* a, MTH_tt_Vector3* b, float dt, float* pf, MTH_tt_Vector3* out) {
    MTH_tt_Vector3 tmp;
    DYN_VEC_LOAD(&tmp, self, 0x2f8, 0x300);
    fn_800865BC(&tmp, DYN_FLT(self, 0x2d8));
    MTH_Vec3AddEqual(&tmp, (const MTH_tt_Vector3*)((char*)self + 0x304));
    if (dt > 0.0f) {
        DYN::MinimumImpulseWithZ(a, b, DYN_FLT(self, 0x2d8), (const MTH_tt_Vector3*)((char*)self + 0x2ec), &tmp, dt, pf,
                                 out, (const MTH_tt_TrMatrix*)fn_8006D108(*(OBJ**)((char*)self + 0x18), 1, 1),
                                 DYN_U32(self, 0x31c));
    } else {
        DYN::MinimumImpulse(a, b, DYN_FLT(self, 0x2d8), (const MTH_tt_Vector3*)((char*)self + 0x2ec), &tmp, pf,
                            out, (const MTH_tt_TrMatrix*)fn_8006D108(*(OBJ**)((char*)self + 0x18), 1, 1),
                            DYN_U32(self, 0x31c));
    }
}

// ---- 0x800A8CA0: native, DYN_Impulse_C on the current DYN (pointer, float, two vectors popped), pushes the result
// NONMATCHING: 89.2% take-pop register allocation (context pointer in r3 not r4)
extern "C" char* fn_800A8CA0(char* pc) {
    float* pf = (float*)fn_8007E2EC();
    float dt = fn_8007F238();
    MTH_tt_Vector3* b = fn_8007E678();
    MTH_tt_Vector3* a = fn_8007E678();
    char* cur;
    DYN_TAKE_CUR(cur);
    MTH_tt_Vector3 tmp;
    DYN_Impulse_C((DYN*)cur, a, b, dt, pf, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x800A8DB0: out = (p2 * dt + p3) impulse, MinimumImpulseWithZ when f2 != 0 else MinimumImpulse
// NONMATCHING: 94.9% register allocation of the MinimumImpulse call arguments
extern "C" void fn_800A8DB0(float dt, MTH_tt_Vector3* p0, const MTH_tt_Vector3* p1, const MTH_tt_Vector3* p2,
                            const MTH_tt_Vector3* p3, const MTH_tt_Vector3* p4, unsigned long flags, OBJ* obj,
                            float* pf, MTH_tt_Vector3* out, float f2) {
    MTH_tt_Vector3 tmp;
    MTH_M_VecCopy(&tmp, p2);
    fn_800865BC(&tmp, dt);
    MTH_Vec3AddEqual(&tmp, p3);
    if (f2 != 0.0f) {
        DYN::MinimumImpulseWithZ(p0, p1, dt, p4, &tmp, f2, pf, out,
                                 obj ? (const MTH_tt_TrMatrix*)fn_8006D108(obj, 1, 1) : 0, flags);
    } else {
        DYN::MinimumImpulse(p0, p1, dt, p4, &tmp, pf, out,
                            obj ? (const MTH_tt_TrMatrix*)fn_8006D108(obj, 1, 1) : 0, flags);
    }
}

// ---- 0x800A8EF8: native, DYN_800A8DB0 on five popped vectors, the flags, OBJ*, pointer and two floats (no push)
// NONMATCHING: 93.5% register allocation of the vector pops, 2 instructions short
extern "C" char* fn_800A8EF8(char* pc) {
    void* pf = fn_8007E2EC();
    OBJ* obj = fn_80090490();
    unsigned long flags = (unsigned long)fn_8007E2C0();
    float f31 = fn_8007F238();
    float f30 = fn_8007F238();
    MTH_tt_Vector3* v1 = fn_8007E678();
    MTH_tt_Vector3* v2 = fn_8007E678();
    MTH_tt_Vector3* v3 = fn_8007E678();
    MTH_tt_Vector3* v4 = fn_8007E678();
    MTH_tt_Vector3* v5 = fn_8007E678();
    MTH_tt_Vector3 tmp;
    fn_800A8DB0(f30, v5, v4, v3, v2, v1, flags, obj, (float*)pf, &tmp, f31);
    return pc + 4;
}

// ---- 0x800A8FB8: DYN mass (float at +0x2D8)
float DYN_MassGet_C(DYN* d) { return DYN_FLT(d, 0x2d8); }

// ---- 0x800A8FC0: native, pushes the mass of the current DYN
// NONMATCHING: 86.2% take-pop register allocation (context pointer in r3 not r4)
extern "C" char* fn_800A8FC0(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    fn_8007F298(DYN_MassGet_C((DYN*)cur));
    return pc + 4;
}

// ---- 0x800A9090: DYN mass setter
void DYN_MassSet_C(DYN* d, float f) { DYN_FLT(d, 0x2d8) = f; }

// ---- 0x800A9098: native, sets the mass of the current DYN from a popped float
// NONMATCHING: 86.2% take-pop register allocation (context pointer in r3 not r4)
extern "C" char* fn_800A9098(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    float f = fn_8007F238();
    DYN_MassSet_C((DYN*)cur, f);
    return pc + 4;
}

// ---- 0x800A9168: stores a vector at DYN +0x304 (12 bytes, psq pair)
extern "C" void fn_800A9168(DYN* self, const MTH_tt_Vector3* v) { DYN_VEC_STORE(self, 0x304, 0x30c, v); }

// ---- 0x800A917C: native, stores a popped vector at DYN +0x304 of the current DYN
// NONMATCHING: 86.8% take-pop register allocation (context pointer in r3 not r4), pool register
extern "C" char* fn_800A917C(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    fn_800A9168((DYN*)cur, fn_8007E678());
    return pc + 4;
}

// ---- 0x800A9254: loads the vector at DYN +0x304 into out
extern "C" void fn_800A9254(DYN* self, MTH_tt_Vector3* out) { DYN_VEC_LOAD(out, self, 0x304, 0x30c); }

// ---- 0x800A9268: native, pushes the vector at +0x304 of the current DYN
// NONMATCHING: 86.8% take-pop register allocation (context pointer in r3 not r4), pool register
extern "C" char* fn_800A9268(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    MTH_tt_Vector3 tmp;
    fn_800A9254((DYN*)cur, &tmp);
    fn_8007F080(&tmp);
    return pc + 4;
}

// ---- 0x800A9340: shape flags (byte at +1 of shape idx, 0x28 bytes each): flags |= set, flags &= ~clr
// NONMATCHING: 94.4% one extra clrlwi on the clear-byte path
void DYN_ZDMFlagsSet_C(DYN* d, long idx, long set, long clr) {
    if (idx >= DYN_S32(d, 0x2b0)) return;
    long off = idx * 0x28;
    char* sh = *(char**)((char*)d + 0x2b4) + off;
    *(unsigned char*)(sh + 1) = *(unsigned char*)(sh + 1) | (unsigned char)set;
    unsigned long c = (unsigned char)clr;
    char* sh2 = *(char**)((char*)d + 0x2b4) + off;
    *(unsigned char*)(sh2 + 1) = (unsigned char)(*(unsigned char*)(sh2 + 1) & ~c);
}

// ---- 0x800A9388: native, DYN_ZDMFlagsSet_C with three popped longs (index, set, clr)
// NONMATCHING: 87.8% take-pop register allocation (context pointer in r3 not r4), pool register
extern "C" char* fn_800A9388(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    long clr = fn_8007E2C0();
    long set = fn_8007E2C0();
    long idx = fn_8007E2C0();
    DYN_ZDMFlagsSet_C((DYN*)cur, idx, set, clr);
    return pc + 4;
}

// ---- 0x800A9478: shape flags byte of shape i, -1 when i is out of range
extern "C" long fn_800A9478(DYN* self, long i) {
    if (i >= DYN_S32(self, 0x2b0)) return -1;
    char* sh = *(char**)((char*)self + 0x2b4) + i * 0x28;
    return *(unsigned char*)(sh + 1);
}

// ---- 0x800A94A0: native, pushes the shape flags of a popped index in the current DYN
// NONMATCHING: 87.0% take-pop register allocation (context pointer in r3 not r4), pool register
extern "C" char* fn_800A94A0(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800A9478((DYN*)cur, idx));
    return pc + 4;
}

// ---- 0x800A957C: DYN flags word at +0x31C: flags = (flags | set) & ~clr
// NONMATCHING: 70.8% target keeps nor and and; the compiler folds ~clr into andc
void DYN_FlagsSet_C(DYN* d, long set, long clr) {
    unsigned long nclr = ~(unsigned long)clr;
    unsigned long v = DYN_U32(d, 0x31c) | (unsigned long)set;
    DYN_U32(d, 0x31c) = v & nclr;
}

// ---- 0x800A9594: native, DYN_FlagsSet_C with two popped longs (clr first, then set)
// NONMATCHING: 85.3% flags word stored then reloaded (set, then clear); register allocation
extern "C" char* fn_800A9594(char* pc) {
    char* cur;
    DYN_TAKE_CUR(cur);
    long clr = fn_8007E2C0();
    long set = fn_8007E2C0();
    unsigned long nclr = ~(unsigned long)clr;
    DYN_U32(cur, 0x31c) |= (unsigned long)set;
    DYN_U32(cur, 0x31c) &= nclr;
    return pc + 4;
}
