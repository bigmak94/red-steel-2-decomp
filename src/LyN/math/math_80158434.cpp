// COB navigation script natives and helpers, engine functions 0x80158434-0x80158E5C (packet D0197).
// COB (fn_8010EA98(0x14)): +0x70 COB_tt_Layer** layers, +0x78 entry table.
// COB_tt_Layer: +0x84 u16 record array (stride 0x18), +0x98 record array (stride 0x304).
// Record (stride 0x304): +0x13C flags (bit 1 = blocked), +0x14C long.
// Table entries (stride 0x58, base at lbl_804B2AC8+0x24): +0x08 float, +0x0C u16, +0x24/+0x38/+0x3C long.
#include "LyN/lyn.h"

struct COB_tt_Layer { char p0[0x84]; char* p84; char p88[0x98 - 0x88]; char* p98; };
struct COB_tt_Vector3;
struct MTH_tt_TrMatrix;

class COB {
public:
    char p0[0x70];
    COB_tt_Layer** layers;             // +0x70
    char p1[4];
    char* tbl;                         // +0x78
    char* NavNodeGet(COB_tt_Layer* layer, unsigned short idx);   // COB::NavNodeGet
    static void NavPathDel(unsigned short id);                   // COB::NavPathDel
};

extern "C" long fn_8007E2C0();                 // pop long
extern "C" void* fn_8007E2EC();                // pop pointer
extern "C" float fn_8007F238();                // pop float
extern "C" MTH_tt_Vector3* fn_8007E678();      // pop vector pointer
extern "C" void fn_8007E434(long v);           // push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);   // push vector
extern "C" void fn_8007F298(float f);          // push float
extern "C" void fn_8008059C(MTH_tt_Vector3* v);   // zero a vector
extern "C" void fn_80155A54(MTH_tt_Vector3* v);
extern "C" COB* fn_8010EA98(long id);          // engine object by id (0x14 = COB)
extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" void fn_80148E8C(COB* self, void* layer, unsigned short idx, unsigned short cc, void* out,
                            long count, void* buf, void* f10, unsigned long old, float f);
extern "C" void fn_80140014(COB* self, COB_tt_Layer* layer, unsigned long idx);
extern "C" void fn_80150274(COB* self, COB_tt_Layer* layer, unsigned short idx, unsigned long a, unsigned long b);
extern "C" void fn_801477F4(unsigned short id);
extern "C" long fn_801459BC(long a, void* b);
extern "C" long fn_80145A40(long a0, float f, long a1, void* a2, void* a3, void* a4, void* a5, void* a6);
extern "C" long fn_80145F30(long a, long b, void* c);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* in);
void MTH_Vec3AddEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void COB_Vec3Copy(COB_tt_Vector3* dst, const MTH_tt_Vector3* src);
void COB_Vec3Copy(MTH_tt_Vector3* dst, const COB_tt_Vector3* src);
extern char lbl_804A807C[0x480];                // K3D heap
extern char lbl_804B2AC8[0x28];                 // entry table global
extern char lbl_804B2AF0[0x14];                 // scratch record of the heap work
extern char* lbl_8054DDF0;
extern char* lbl_8054DD84;

extern "C" char* fn_80158434(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

// NONMATCHING: 90.2% register allocation of the table-state branches and the loop; spA0 (r1+0xA0) is read but never written in this function
extern "C" void fn_80158468(COB* self, long a1, void* layer, long a3, MTH_tt_Vector3* v7, long count,
                            MTH_tt_Vector3* arr, MTH_tt_Vector3* f10, float f) {
    unsigned long s = *(unsigned long*)(lbl_8054DDF0 + 0x2380C);
    if (s & 1) {
        if (s & 0x10000) {
            char* u = lbl_8054DD84;
            *(unsigned long*)(lbl_8054DDF0 + 0x2380C) =
                fn_80076DE4(u, *(char**)(u + 0xC) + 0x18, (s & 0xFFFF0000UL) >> 17, (unsigned short)((unsigned short)s >> 1));
        } else {
            char* list = (char*)*(unsigned long*)(lbl_8054DDF0 + 0x23804) + 0x2C;
            *(unsigned long*)(lbl_8054DDF0 + 0x2380C) =
                fn_80076DE4(lbl_8054DD84, list, (s & 0xFFFF0000UL) >> 17, (unsigned short)((unsigned short)s >> 1));
        }
    }
    unsigned long old = *(unsigned long*)(lbl_8054DDF0 + 0x2380C);
    *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);

    MTH_tt_Vector3* buf = (MTH_tt_Vector3*)fn_8001CBD8(lbl_804A807C, count * 12);
    MTH_tt_Matrix44 inv;
    MTH_TrMatrixInvert((MTH_tt_TrMatrix*)&inv, (const MTH_tt_TrMatrix*)fn_8006D108(*(void**)((char*)self + 0x18), 1, 1));
    MTH_Matrix44Vec3Transform(v7, &inv, v7);
    MTH_tt_Vector3 spA0;
    MTH_Vec3AddEqual(v7, &spA0);
    char v18[12];
    COB_Vec3Copy((COB_tt_Vector3*)v18, v7);
    unsigned long v10[2];
    v10[0] = ((unsigned long*)v18)[0];
    v10[1] = ((unsigned long*)v18)[1];

    long i = 0;
    long off = 0;
    for (; i < count; i++) {
        MTH_tt_Vector3* d = (MTH_tt_Vector3*)((char*)buf + off);
        MTH_Matrix44Vec3Transform(d, &inv, (MTH_tt_Vector3*)((char*)arr + off));
        MTH_Vec3AddEqual(d, &spA0);
        off += 12;
    }

    fn_80148E8C(self, layer, (unsigned short)a1, (unsigned short)a3, v10, count, buf, f10, old, f);
    *(long*)(lbl_804B2AF0 + 0xC) = -1;
    *(long*)(lbl_804B2AF0 + 0x10) = 0;
    fn_800403C4(lbl_804A807C, buf);
}

// NONMATCHING: 98.8% register allocation of the pops
extern "C" char* fn_8015864C(char* pc) {
    MTH_tt_Vector3 tmp14;
    fn_80155A54(&tmp14);
    MTH_tt_Vector3* v27 = fn_8007E678();
    long v29 = fn_8007E2C0();
    float f31 = fn_8007F238();
    MTH_tt_Vector3 v8;
    fn_8008059C(&v8);
    long v30 = fn_8007E2C0();
    void* v28 = fn_8007E2EC();
    long v31 = fn_8007E2C0();
    fn_80158468(fn_8010EA98(0x14), v31, v28, v30, &v8, v29, v27, &tmp14, f31);
    return pc + 4;
}

extern "C" void fn_801586EC() {}

extern "C" void fn_801586F0(COB* self, long layer, unsigned short idx, MTH_tt_Vector3* out) {
    char* node = self->NavNodeGet(self->layers[layer], idx);
    COB_Vec3Copy(out, *(const COB_tt_Vector3**)node);
    char* t = fn_8006D108(*(void**)((char*)self + 0x18), 1, 1);
    MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)t, out);
    MTH_Vec3AddEqual(out, (const MTH_tt_Vector3*)(t + 0x80));
}

// NONMATCHING: 97.3% register allocation (pop registers, NavNodeGet result)
extern "C" char* fn_80158770(char* pc) {
    long layer;
    long idx;
    idx = fn_8007E2C0();
    layer = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    o->NavNodeGet(o->layers[layer], (unsigned short)idx);
    MTH_tt_Vector3 v8;
    fn_801586F0(o, layer, (unsigned short)idx, &v8);
    fn_8007F080(&v8);
    return pc + 4;
}

extern "C" long fn_801587E8(COB* self, long layer, long idx) {
    if (idx < 0) return 0;
    COB_tt_Layer* l = self->layers[layer];
    if (idx >= (long)(*(unsigned short*)((char*)l + 0xC) + *(unsigned short*)((char*)l + 0x12))) return 0;
    char* node = self->NavNodeGet(l, (unsigned short)idx);
    return !(*(unsigned long*)(node + 0x14) & 2);
}

// NONMATCHING: 99.0% register allocation
extern "C" char* fn_80158854(char* pc) {
    long idx = fn_8007E2C0();
    long layer = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_8007E434(fn_801587E8(o, layer, idx));
    return pc + 4;
}

// NONMATCHING: 90% the two transforms are scheduled in the other order
extern "C" void fn_801588A8(COB* self, long layer, unsigned short idx, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    fn_80140014(self, self->layers[layer], idx);
    char* t = fn_8006D108(*(void**)((char*)self + 0x18), 1, 1);
    MTH_Matrix44Vec3Transform(a, (const MTH_tt_Matrix44*)t, a);
    t = fn_8006D108(*(void**)((char*)self + 0x18), 1, 1);
    MTH_Matrix44Vec3Transform(b, (const MTH_tt_Matrix44*)t, b);
}

// NONMATCHING: 97.0% register allocation of the pops
extern "C" char* fn_8015892C(char* pc) {
    long layer;
    long idx;
    MTH_tt_Vector3* pb;
    MTH_tt_Vector3* pa;
    pa = fn_8007E678();
    pb = fn_8007E678();
    idx = fn_8007E2C0();
    layer = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    o->NavNodeGet(o->layers[layer], (unsigned short)idx);
    fn_801588A8(o, layer, (unsigned short)idx, pb, pa);
    return pc + 4;
}

extern "C" char* fn_801589B0(char* pc) {
    long idx = fn_8007E2C0();
    long layer = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_80150274(o, o->layers[layer], (unsigned short)idx, 2, 0);
    return pc + 4;
}

extern "C" char* fn_80158A10(char* pc) {
    long idx = fn_8007E2C0();
    long layer = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_80150274(o, o->layers[layer], (unsigned short)idx, 0, 2);
    return pc + 4;
}

extern "C" long fn_80158A70(COB* self, long layer, long idx) {
    char* rec = (char*)self->layers[layer]->p98 + idx * 0x304;
    return !(*(unsigned long*)(rec + 0x13C) & 2);
}

// NONMATCHING: 99.0% register allocation
extern "C" char* fn_80158A9C(char* pc) {
    long idx = fn_8007E2C0();
    long layer = fn_8007E2C0();
    COB* o = fn_8010EA98(0x14);
    fn_8007E434(fn_80158A70(o, layer, idx));
    return pc + 4;
}

extern "C" char* fn_80158AF0(char* pc) {
    long i = fn_8007E2C0();
    char* t = *(char**)(lbl_804B2AC8 + 0x24) + i * 0x58;
    fn_8007F298(*(float*)(t + 0x8));
    return pc + 4;
}

extern "C" char* fn_80158B3C(char* pc) {
    long i = fn_8007E2C0();
    char* t = *(char**)(lbl_804B2AC8 + 0x24) + i * 0x58;
    fn_8007E434(*(long*)t);
    return pc + 4;
}

extern "C" char* fn_80158B84(char* pc) {
    long i = fn_8007E2C0();
    char* t = *(char**)(lbl_804B2AC8 + 0x24) + i * 0x58;
    fn_8007E434(*(unsigned short*)(t + 0xC));
    return pc + 4;
}

extern "C" char* fn_80158BD0(char* pc) {
    long i = fn_8007E2C0();
    char* t = *(char**)(lbl_804B2AC8 + 0x24) + i * 0x58;
    fn_8007E434(*(long*)(t + 0x24));
    return pc + 4;
}

extern "C" char* fn_80158C1C(char* pc) {
    long i = fn_8007E2C0();
    char* t = *(char**)(lbl_804B2AC8 + 0x24) + i * 0x58;
    fn_8007E434(*(long*)(t + 0x38));
    return pc + 4;
}

extern "C" char* fn_80158C68(char* pc) {
    long i = fn_8007E2C0();
    char* t = *(char**)(lbl_804B2AC8 + 0x24) + i * 0x58;
    fn_8007E434(*(long*)(t + 0x3C));
    return pc + 4;
}

extern "C" char* fn_80158CB4(char* pc) {
    void* p = fn_8007E2EC();
    long a = fn_8007E2C0();
    fn_8007E434(fn_801459BC(a, p));
    return pc + 4;
}

// NONMATCHING: 98.4% register allocation of the pops
extern "C" char* fn_80158CF8(char* pc) {
    MTH_tt_Vector3* v26 = fn_8007E678();
    void* p27 = fn_8007E2EC();
    void* p28 = fn_8007E2EC();
    void* p29 = fn_8007E2EC();
    void* p30 = fn_8007E2EC();
    float f31 = fn_8007F238();
    long r31 = fn_8007E2C0();
    long a8 = fn_8007E2C0();
    fn_8007E434(fn_80145A40(a8, f31, r31, p30, p29, p28, p27, v26));
    return pc + 4;
}

extern "C" char* fn_80158D8C(char* pc) {
    unsigned long* p = (unsigned long*)fn_8007E2EC();
    COB::NavPathDel((unsigned short)*p);
    *(long*)p = -1;
    return pc + 4;
}

extern "C" char* fn_80158DD4(char* pc) {
    long i = fn_8007E2C0();
    fn_801477F4((unsigned short)i);
    return pc + 4;
}

// NONMATCHING: 99.0% register allocation
extern "C" char* fn_80158E0C(char* pc) {
    void* p = fn_8007E2EC();
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_8007E434(fn_80145F30(a, b, p));
    return pc + 4;
}
