// Engine: NET (navigation network) script natives and helpers of the math module, 0x800C19DC-0x800C2DFC.
// NET layout (see math_800BF154.cpp): 0x0A u16 id, 0x18 owner, 0x20 nodes (NET_Vec_, stride 0x34),
// node: 0x00 OBJ*, 0x04 links (NET_Vec_, stride 0x34). Link: 0x00 rank (node index), 0x04 a4 (flags),
// 0x08 a8, 0x0C flags, 0x10 vec[0], 0x1C vec[1].
// Script natives take the NET handle from the VM context (lbl_8054DDF0 + 0x2380C, next at +0x23810):
// a handle with bit 0 set is resolved through fn_80076DE4 first (NET_TAKE macro, same as LIP_TAKE_CUR).
#include "LyN/lyn.h"

extern void* lbl_8054DD84;                       // universe
extern void* lbl_8054DDF0;                       // script context
extern char lbl_804B2904[0x28];                  // native callback table (keyed records)

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80025B18(void* table, unsigned long key, void* entry);
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" void fn_8006C02C(void* universe);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                  // vector = 0
extern "C" void fn_80033584(MTH_tt_Vector3* dst, MTH_tt_Vector3* src);   // vector normalize copy
extern "C" long fn_80035C10(long lo, long hi);                  // random index in [lo, hi)
extern "C" long fn_800C0634(void* self, MTH_tt_Vector3* v, long flag);
extern "C" long fn_8007E2C0();                                  // VM pop long
extern "C" MTH_tt_Vector3* fn_8007E678();                       // VM pop vector
extern "C" void fn_8007E434(long v);                            // VM push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                 // VM push vector

char* SCR_eval_TYPE_4(unsigned long* p);
extern "C" char* fn_800C2070(char* pc);
extern "C" char* fn_800C2228(char* pc);
extern "C" char* fn_800C24B4(char* pc);
extern "C" char* fn_800C259C(char* pc);
extern "C" char* fn_800C2688(char* pc);
extern "C" char* fn_800C279C(char* pc);
extern "C" char* fn_800C28B8(char* pc);
extern "C" char* fn_800C29F4(char* pc);
extern "C" char* fn_800C2B48(char* pc);
extern "C" char* fn_800C2C9C(char* pc);
extern "C" char* fn_800C3230(char* pc);
extern "C" char* fn_800C2F6C(char* pc);
extern "C" char* fn_800C2DFC(char* pc);
extern "C" char* fn_800C305C(char* pc);
extern "C" char* fn_800C3300(char* pc);
extern "C" char* fn_800C3138(char* pc);
extern "C" char* fn_800C3984(char* pc);
extern "C" char* fn_800C3ABC(char* pc);
extern "C" char* fn_800C33D0(char* pc);
extern "C" char* fn_800C34EC(char* pc);
extern "C" char* fn_800C3608(char* pc);
extern "C" char* fn_800C389C(char* pc);
extern "C" char* fn_800C36EC(char* pc);
extern "C" char* fn_800C37BC(char* pc);
extern "C" char* fn_800C3B98(char* pc);
extern "C" char* fn_800C3C88(char* pc);

struct OBJ {
    MTH_tt_Vector3* pt_GetTranslation(unsigned long flag);
};

struct NET_Vec_ {                  // generic vector: data, stride, cap, count, extra
    void* data;
    unsigned long stride;
    unsigned long cap;
    unsigned long count;
    unsigned long extra;
};

struct NET_tt_Link_ {              // 0x34 bytes
    unsigned long rank;            // 0x00 index of the target node
    unsigned long a4;              // 0x04
    unsigned long a8;              // 0x08
    unsigned long flags;           // 0x0C
    MTH_tt_Vector3 vec[2];         // 0x10, 0x1C
    char pad28[0xc];               // 0x28..0x33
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
    NET_tt_Link_* pt_SearchLinkNodeNode(unsigned long a, unsigned long b);
    unsigned long u32_NearestNodeOfPos(MTH_tt_Vector3* pos);

    NET_tt_Node_* Elem(unsigned long i) {
        return (NET_tt_Node_*)((char*)nodes.data + i * nodes.stride);
    }

    char pad00[0x20];              // 0x00..0x1F
    NET_Vec_ nodes;                // 0x20
};

// VM context (lbl_8054DDF0 + 0x20000) and universe layout used by the handle resolution.
struct NET_Ctx { char p0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };
struct NET_Uni { char pad0[0xc]; char* p0c; };

// Takes the NET handle of the script context: resolves a pending handle (bit 0), then pops it.
#define NET_TAKE(rec) { unsigned long v_ = ((NET_Ctx*)lbl_8054DDF0)->cur; if (v_ & 1) { if (v_ & 0x10000) { NET_Uni* u_ = (NET_Uni*)lbl_8054DD84; ((NET_Ctx*)lbl_8054DDF0)->cur = fn_80076DE4(u_, u_->p0c + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); } else { ((NET_Ctx*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84, ((NET_Ctx*)lbl_8054DDF0)->p23804 + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); } } NET_Ctx* c_ = (NET_Ctx*)lbl_8054DDF0; (rec) = (NET*)c_->cur; c_->cur = c_->next; }

// Registration record of the callback table: {callback, key, extra}.
struct NET_Reg_ { void* cb; unsigned long key; unsigned long z; };

// Registers one native (the record is zeroed, then the callback and the key are stored).
#define NET_REG(self, fnp, hi) { NET_Reg_ e_; memset(&e_, 0, 0xC); e_.cb = (void*)(fnp); e_.key = *(unsigned short*)((self) + 0xa) + (hi); fn_80025B18(lbl_804B2904, e_.key, &e_); }

// NONMATCHING: 96.7% the three float stores are scheduled in another order (logic verified)
extern "C" void fn_800C19DC(MTH_tt_Vector3* dst, MTH_tt_Vector3* src) {
    float x = src->x;
    float y = src->y;
    float z = src->z;
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

// Registers the NET natives in the callback table, keyed by the u16 id at +0x0A plus a native index << 16.
extern "C" void fn_800C19F8(char* self) {
    NET_Reg_ e;
    memset(&e, 0, 0xC);
    e.cb = (void*)SCR_eval_TYPE_4;
    e.key = *(unsigned short*)(self + 0xa) + 0x10000;
    e.z = 3;
    fn_80025B18(lbl_804B2904, e.key, &e);

    NET_REG(self, fn_800C3230, 0x660000);
    NET_REG(self, fn_800C2070, 0x670000);
    NET_REG(self, fn_800C2228, 0x680000);
    NET_REG(self, fn_800C24B4, 0x690000);
    NET_REG(self, fn_800C259C, 0x6A0000);
    NET_REG(self, fn_800C2688, 0x6B0000);
    NET_REG(self, fn_800C28B8, 0x6C0000);
    NET_REG(self, fn_800C29F4, 0x6D0000);
    NET_REG(self, fn_800C2F6C, 0x6E0000);
    NET_REG(self, fn_800C2DFC, 0x6F0000);
    NET_REG(self, fn_800C305C, 0x700000);
    NET_REG(self, fn_800C3300, 0x710000);
    NET_REG(self, fn_800C3138, 0x730000);
    NET_REG(self, fn_800C3984, 0x740000);
    NET_REG(self, fn_800C3ABC, 0x750000);
    NET_REG(self, fn_800C2B48, 0x760000);
    NET_REG(self, fn_800C2C9C, 0x770000);
    NET_REG(self, fn_800C33D0, 0x780000);
    NET_REG(self, fn_800C34EC, 0x790000);
    NET_REG(self, fn_800C3608, 0x7A0000);
    NET_REG(self, fn_800C389C, 0x7B0000);
    NET_REG(self, fn_800C36EC, 0x820000);
    NET_REG(self, fn_800C37BC, 0x830000);
    NET_REG(self, fn_800C3B98, 0x960000);
    NET_REG(self, fn_800C3C88, 0x970000);
    NET_REG(self, fn_800C279C, 0x980000);
}

// Rank of the index-th usable link of node 'node' (links accepted by IsLinkOk, at most 100); -1 if none.
// NONMATCHING: 99.2% loop counter registers swapped (logic verified)
long NET_NextRank_C(NET* self, long node, long idx) {
    NET_tt_Node_* n = self->Elem(node);
    NET_tt_Link_* list[100];
    unsigned long j;
    long k = 0;
    for (j = 0; j < n->links.count; j++) {
        NET_tt_Link_* l = (NET_tt_Link_*)((char*)n->links.data + j * n->links.stride);
        if (self->IsLinkOk(l)) {
            if (k == 100) break;
            list[k++] = l;
        }
    }
    self->ShortResetParams();
    fn_8006C02C(lbl_8054DD84);
    if (idx >= k) return -1;
    return (long)list[idx]->rank;
}

extern "C" char* fn_800C2070(char* pc) {
    NET* net;
    long a, b;
    NET_TAKE(net);
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_8007E434(NET_NextRank_C(net, a, b));
    return pc + 4;
}

// Rank of a random usable link of node 'node'; -1 if none.
// NONMATCHING: 99.2% loop counter registers swapped (logic verified)
extern "C" long fn_800C2158(NET* self, long node) {
    NET_tt_Node_* n = self->Elem(node);
    NET_tt_Link_* list[100];
    unsigned long j;
    unsigned long k = 0;
    for (j = 0; j < n->links.count; j++) {
        NET_tt_Link_* l = (NET_tt_Link_*)((char*)n->links.data + j * n->links.stride);
        if (self->IsLinkOk(l)) {
            if (k == 100) break;
            list[k++] = l;
        }
    }
    self->ShortResetParams();
    fn_8006C02C(lbl_8054DD84);
    if (k == 0) return -1;
    long idx = fn_80035C10(0, k);
    return (long)list[idx]->rank;
}

extern "C" char* fn_800C2228(char* pc) {
    NET* net;
    long a;
    NET_TAKE(net);
    a = fn_8007E2C0();
    fn_8007E434(fn_800C2158(net, a));
    return pc + 4;
}

// Rank of the usable neighbour of 'node' whose direction (from the node, normalized) has the largest dot
// product with 'dir' (normalized); -1 if none is above -2.
// NONMATCHING: 98.2% register numbering differs (r22/r23 roles swapped, dot result in f3 not f0); frame and paired-single sequences match (logic verified)
extern "C" long fn_800C2304(NET* self, long node, MTH_tt_Vector3* dir) {
    MTH_tt_Vector3 v8;
    MTH_tt_Vector3 d;
    NET_tt_Link_* list[100];
    NET_tt_Node_* n = self->Elem(node);
    if (n->obj == 0) return -1;
    unsigned long k = 0;
    for (unsigned long j = 0; j < n->links.count; j++) {
        NET_tt_Link_* l = (NET_tt_Link_*)((char*)n->links.data + j * n->links.stride);
        if (self->IsLinkOk(l)) {
            if (k == 100) break;
            list[k++] = l;
        }
    }
    long r = -1;
    if (k != 0) {
        float best = -2.0f;
        fn_80033584(&v8, dir);
        MTH_tt_Vector3* np = n->obj->pt_GetTranslation(1);
        for (unsigned long i = 0; i < k; i++) {
            NET_tt_Link_* l = list[i];
            NET_tt_Node_* t = self->Elem(l->rank);
            if (t->obj != 0) {
                MTH_tt_Vector3* tp = t->obj->pt_GetTranslation(1);
                {
                    register float* _tp = (float*)tp;
                    register float* _np = (float*)np;
                    register float* _d = (float*)&d;
                    asm {
                        psq_l f1, 0x0(_tp), 0, 0
                        psq_l f0, 0x0(_np), 0, 0
                        ps_sub f0, f1, f0
                        psq_st f0, 0x0(_d), 0, 0
                        psq_l f1, 0x8(_tp), 1, 0
                        psq_l f0, 0x8(_np), 1, 0
                        ps_sub f0, f1, f0
                        psq_st f0, 0x8(_d), 1, 0
                    }
                }
                fn_80033584(&d, &d);
                register float dot;
                {
                    register float* _d = (float*)&d;
                    register float* _v = (float*)&v8;
                    asm {
                        psq_l f1, 0x4(_d), 0, 0
                        psq_l f0, 0x4(_v), 0, 0
                        psq_l f2, 0x0(_d), 0, 0
                        ps_mul f1, f1, f0
                        psq_l f0, 0x0(_v), 0, 0
                        ps_madd f0, f2, f0, f1
                        ps_sum0 dot, f0, f1, f1
                    }
                }
                if (dot > best) {
                    best = dot;
                    r = (long)l->rank;
                }
            }
        }
    }
    self->ShortResetParams();
    fn_8006C02C(lbl_8054DD84);
    return r;
}

extern "C" char* fn_800C24B4(char* pc) {
    NET* net;
    MTH_tt_Vector3* v;
    long a;
    NET_TAKE(net);
    v = fn_8007E678();
    a = fn_8007E2C0();
    fn_8007E434(fn_800C2304(net, a, v));
    return pc + 4;
}

extern "C" char* fn_800C259C(char* pc) {
    NET* net;
    MTH_tt_Vector3* v;
    NET_TAKE(net);
    v = fn_8007E678();
    unsigned long r = net->u32_NearestNodeOfPos(v);
    fn_8006C02C(lbl_8054DD84);
    fn_8007E434(r);
    return pc + 4;
}

extern "C" char* fn_800C2688(char* pc) {
    NET* net;
    MTH_tt_Vector3* v;
    NET_TAKE(net);
    v = fn_8007E678();
    fn_8007E434(fn_800C0634(net, v, 0));
    return pc + 4;
}

// Rank flags word of the link (a, b): the flags word at +0x0C, or 0 if the link is missing.
extern "C" unsigned long fn_800C2768(NET* self, unsigned long a, unsigned long b) {
    NET_tt_Link_* l = self->pt_SearchLinkNodeNode(a, b);
    if (l != 0) return l->flags;
    return 0;
}

extern "C" char* fn_800C279C(char* pc) {
    NET* net;
    long a, b;
    NET_TAKE(net);
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_8007E434(fn_800C2768(net, a, b));
    return pc + 4;
}

// Word at +0x04 of the link (a, b), or 0 if the link is missing.
extern "C" unsigned long fn_800C2884(NET* self, unsigned long a, unsigned long b) {
    NET_tt_Link_* l = self->pt_SearchLinkNodeNode(a, b);
    if (l != 0) return l->a4;
    return 0;
}

extern "C" char* fn_800C28B8(char* pc) {
    NET* net;
    long a, b;
    NET_TAKE(net);
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_8007E434(fn_800C2884(net, a, b));
    return pc + 4;
}

// Sets the bits 'set' and clears the bits 'clr' in the word at +0x04 of the link (a, b).
// NONMATCHING: 91.2% flag update scheduling: target computes ~clr with nor and reloads the word (logic verified)
extern "C" void fn_800C29A0(NET* self, unsigned long a, unsigned long b, unsigned long set, unsigned long clr) {
    NET_tt_Link_* l = self->pt_SearchLinkNodeNode(a, b);
    if (l != 0) {
        l->a4 = l->a4 | set;
        l->a4 = l->a4 & ~clr;
    }
}

extern "C" char* fn_800C29F4(char* pc) {
    NET* net;
    long a, b, set, clr;
    NET_TAKE(net);
    clr = fn_8007E2C0();
    set = fn_8007E2C0();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_800C29A0(net, a, b, set, clr);
    return pc + 4;
}

// Stores the vector v at vec[idx] of the link (a, b), if the link exists.
extern "C" void fn_800C2AF0(NET* self, unsigned long a, unsigned long b, unsigned long idx, MTH_tt_Vector3* v) {
    NET_tt_Link_* l = self->pt_SearchLinkNodeNode(a, b);
    if (l != 0) {
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)l + 0x10 + idx * 12), v);
    }
}

extern "C" char* fn_800C2B48(char* pc) {
    NET* net;
    unsigned long a, b, idx;
    MTH_tt_Vector3* v;
    NET_TAKE(net);
    v = fn_8007E678();
    idx = fn_8007E2C0();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_800C2AF0(net, a, b, idx, v);
    return pc + 4;
}

// Copies vec[idx] of the link (a, b) to out, if the link exists.
extern "C" void fn_800C2C44(NET* self, unsigned long a, unsigned long b, unsigned long idx, MTH_tt_Vector3* out) {
    NET_tt_Link_* l = self->pt_SearchLinkNodeNode(a, b);
    if (l != 0) {
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)((char*)l + 0x10 + idx * 12));
    }
}

extern "C" char* fn_800C2C9C(char* pc) {
    NET* net;
    MTH_tt_Vector3 out;
    unsigned long a, b, idx;
    NET_TAKE(net);
    idx = fn_8007E2C0();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_800C2C44(net, a, b, idx, &out);
    fn_8007F080(&out);
    return pc + 4;
}

// Position of the object of node idx (translation 1), or zero when the node has no object.
extern "C" void fn_800C2D98(NET* self, unsigned long idx, MTH_tt_Vector3* out) {
    NET_tt_Node_* n = self->Elem(idx);
    if (n->obj == 0) {
        fn_8001594C(out);
    } else {
        MTH_M_VecCopy(out, n->obj->pt_GetTranslation(1));
    }
}
