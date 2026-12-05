// Engine: NET (navigation network) script natives and helpers of the math module, 0x800C2DFC-0x800C3C88
// (continuation of math_800C19DC.cpp). NET layout as in math_800C19DC.cpp; 0x48 and 0x78 are u32 fields
// read/written by the natives below (names not known yet).
#include "LyN/lyn.h"

extern void* lbl_8054DD84;                       // universe
extern void* lbl_8054DDF0;                       // script context
extern char** lbl_8054DE1C;                      // VM pointer stack: slot address per entry
extern long lbl_8054DE20;                        // VM pointer stack: byte offset of the top
extern long lbl_8054DE24;                        // VM pointer stack: entry count

extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" void fn_8006C02C(void* universe);
extern "C" long fn_8007E2C0();                   // VM pop long
extern "C" long fn_8007E2EC();                   // VM pop long (4th argument of fn_800C1378)
extern "C" void fn_8007E434(long v);             // VM push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);  // VM push vector
extern "C" void fn_8007F298(float f);            // VM push float

struct NET_tt_Link_;

struct NET_Vec_ {                  // generic vector: data, stride, cap, count, extra
    void* data;
    unsigned long stride;
    unsigned long cap;
    unsigned long count;
    unsigned long extra;
};

struct NET_tt_Node_ {
    OBJ* obj;                      // 0x00
    NET_Vec_ links;                // 0x04 (NET_tt_Link_, stride 0x34)
    char pad18[0x18];              // 0x18..0x2F
    float f30;                     // 0x30
};

class NET {
public:
    int IsLinkOk(NET_tt_Link_* link);
    void ShortResetParams();
    unsigned long u32_FastSearchObj(OBJ* obj);

    NET_tt_Node_* Elem(unsigned long i) {
        return (NET_tt_Node_*)((char*)nodes.data + i * nodes.stride);
    }

    char pad00[0x20];              // 0x00..0x1F
    NET_Vec_ nodes;                // 0x20 (count at 0x2C)
    NET_Vec_ objs;                 // 0x34 (u32 entries, stride at 0x38, count at 0x40)
    unsigned long f48;             // 0x48
    char pad4C[0x2C];              // 0x4C..0x77
    unsigned long f78;             // 0x78
};

// VM context (lbl_8054DDF0 + 0x20000) and universe layout used by the handle resolution.
struct NET_Ctx { char p0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };
struct NET_Uni { char pad0[0xc]; char* p0c; };

// Takes the NET handle of the script context: resolves a pending handle (bit 0), then pops it.
#define NET_TAKE(rec) { unsigned long v_ = ((NET_Ctx*)lbl_8054DDF0)->cur; if (v_ & 1) { if (v_ & 0x10000) { NET_Uni* u_ = (NET_Uni*)lbl_8054DD84; ((NET_Ctx*)lbl_8054DDF0)->cur = fn_80076DE4(u_, u_->p0c + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); } else { ((NET_Ctx*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84, ((NET_Ctx*)lbl_8054DDF0)->p23804 + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); } } NET_Ctx* c_ = (NET_Ctx*)lbl_8054DDF0; (rec) = (NET*)c_->cur; c_->cur = c_->next; }

// Pops the top slot of the VM pointer stack (byte offset and count move down; a macro so no call is made).
#define NET_POP_SLOT() (lbl_8054DE20 -= 4, lbl_8054DE24 = lbl_8054DE24 - 1, lbl_8054DE1C[lbl_8054DE24])

extern "C" void fn_800C2D98(NET* self, unsigned long idx, MTH_tt_Vector3* out);
extern "C" void fn_800C1244(NET* self, long x, long y);
extern "C" long fn_800C1378(NET* self, long p1, long p2, long p3, long p4, long flag);
extern "C" float fn_800C1234(NET* self);
extern "C" void fn_800C396C(NET* self, long node, float v);
extern "C" float fn_800C3AA4(NET* self, long node);
long NET_NodeLinkGetCount_C(NET* self, long node);
OBJ* NET_NodeGetObj_C(NET* self, long node);

extern "C" char* fn_800C2DFC(char* pc) {
    NET* net;
    MTH_tt_Vector3 out;
    long a;
    NET_TAKE(net);
    a = fn_8007E2C0();
    fn_800C2D98(net, a, &out);
    fn_8007F080(&out);
    return pc + 4;
}

// Number of links of node 'node' accepted by IsLinkOk.
long NET_NodeLinkGetCount_C(NET* self, long node) {
    NET_tt_Node_* n = self->Elem(node);
    unsigned long j;
    long count = 0;
    for (j = 0; j < n->links.count; j++) {
        NET_tt_Link_* l = (NET_tt_Link_*)((char*)n->links.data + j * n->links.stride);
        if (self->IsLinkOk(l)) {
            count++;
        }
    }
    self->ShortResetParams();
    fn_8006C02C(lbl_8054DD84);
    return count;
}

extern "C" char* fn_800C2F6C(char* pc) {
    NET* net;
    long a;
    NET_TAKE(net);
    a = fn_8007E2C0();
    fn_8007E434(NET_NodeLinkGetCount_C(net, a));
    return pc + 4;
}

extern "C" char* fn_800C305C(char* pc) {
    NET* net;
    long a;
    NET_TAKE(net);
    a = fn_8007E2C0();
    fn_8007E434((long)NET_NodeGetObj_C(net, a));
    return pc + 4;
}

// Object of node 'node' (the first word of the node record).
OBJ* NET_NodeGetObj_C(NET* self, long node) {
    return self->Elem(node)->obj;
}

extern "C" char* fn_800C3138(char* pc) {
    NET* net;
    NET_TAKE(net);
    OBJ* obj = *(OBJ**)NET_POP_SLOT();
    fn_8007E434(net->u32_FastSearchObj(obj));
    return pc + 4;
}

extern "C" char* fn_800C3230(char* pc) {
    NET* net;
    NET_TAKE(net);
    fn_8007E434(net->nodes.count);
    return pc + 4;
}

extern "C" char* fn_800C3300(char* pc) {
    NET* net;
    NET_TAKE(net);
    fn_8007E434(net->f48);
    return pc + 4;
}

// NONMATCHING: 99.4% pop and argument registers swapped (logic verified)
extern "C" char* fn_800C33D0(char* pc) {
    NET* net;
    long a, b, c, d;
    NET_TAKE(net);
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2C0();
    d = fn_8007E2EC();
    long r = fn_800C1378(net, d, c, b, a, 0);
    fn_8006C02C(lbl_8054DD84);
    net->ShortResetParams();
    fn_8007E434(r);
    return pc + 4;
}

// NONMATCHING: 99.4% pop and argument registers swapped (logic verified)
extern "C" char* fn_800C34EC(char* pc) {
    NET* net;
    long a, b, c, d;
    NET_TAKE(net);
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2C0();
    d = fn_8007E2EC();
    long r = fn_800C1378(net, d, c, b, a, 1);
    fn_8006C02C(lbl_8054DD84);
    net->ShortResetParams();
    fn_8007E434(r);
    return pc + 4;
}

extern "C" char* fn_800C3608(char* pc) {
    NET* net;
    long a, b;
    NET_TAKE(net);
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    fn_800C1244(net, b, a);
    return pc + 4;
}

extern "C" char* fn_800C36EC(char* pc) {
    NET* net;
    NET_TAKE(net);
    fn_8007E434(net->objs.count);
    return pc + 4;
}

extern "C" char* fn_800C37BC(char* pc) {
    NET* net;
    long a;
    NET_TAKE(net);
    a = fn_8007E2C0();
    fn_8007E434(*(unsigned long*)((char*)net->objs.data + a * net->objs.stride));
    return pc + 4;
}

extern "C" char* fn_800C389C(char* pc) {
    NET* net;
    NET_TAKE(net);
    fn_8007F298(fn_800C1234(net));
    return pc + 4;
}

extern "C" char* fn_800C3984(char* pc) {
    NET* net;
    float v = *(float*)NET_POP_SLOT();
    long a = fn_8007E2C0();
    NET_TAKE(net);
    fn_800C396C(net, a, v);
    return pc + 4;
}

// Sets the float at +0x30 of node 'node'.
extern "C" void fn_800C396C(NET* self, long node, float v) {
    self->Elem(node)->f30 = v;
}

extern "C" char* fn_800C3ABC(char* pc) {
    NET* net;
    long a = fn_8007E2C0();
    NET_TAKE(net);
    fn_8007F298(fn_800C3AA4(net, a));
    return pc + 4;
}

// Float at +0x30 of node 'node'.
extern "C" float fn_800C3AA4(NET* self, long node) {
    return self->Elem(node)->f30;
}

// NONMATCHING: 96.9% flag update scheduling: target reloads the word into r4 and uses nor (logic verified)
extern "C" char* fn_800C3B98(char* pc) {
    NET* net;
    unsigned long clr, set;
    NET_TAKE(net);
    clr = fn_8007E2C0();
    set = fn_8007E2C0();
    net->f78 = net->f78 | set;
    net->f78 = net->f78 & ~clr;
    return pc + 4;
}

extern "C" char* fn_800C3C88(char* pc) {
    NET* net;
    NET_TAKE(net);
    fn_8007E434((long)net->f78);
    return pc + 4;
}
