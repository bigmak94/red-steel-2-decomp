// Engine GRP (group object) functions of packet D0462: engine 0x800B1290-0x800B23D0.
// GRP layout: +0x08 u16, +0x0A u16 (registration key), +0x18 OBJ* owner, +0x20 TOOarr* refs (0 = none),
// +0x24 TOOarr children (OBJ* elements), +0x38 unsigned long.
// OBJ layout used here: +0x08 HieLink*, +0x14 flags (0x8 / 0x20 / 0x800), +0x18 flags2, +0x80 u32, +0x8C GRP* grp.
// Script-context pair: (char*)lbl_8054DDF0 + 0x2380C = current handle, +0x23810 = next handle (pop = cur <- next).
// Functions that the target calls out of line are defined AFTER their callers (the callee would otherwise be
// inlined): fn_800B17E8, fn_800B1954, fn_800B1A94, OBJ_GRPOwnerGet_C, GRP_ObjGetByRank_C, GRP_ObjGetCount_C,
// fn_800B1D38, fn_800B1F10, GRP_b_SkipElementDueToHierarchy.
#include "LyN/lyn.h"

struct GRP;
struct OBJ;
struct HieLink { char p0[4]; OBJ* obj4; };

struct MTH_tt_TrMatrix { char pad[0x90]; };
struct TOOarr { void* data; unsigned long stride; unsigned long x8; unsigned long count; };

struct GRP {
    void* vt;                     // 0x00
    char p04[4];
    unsigned short x08;           // 0x08
    unsigned short x0A;           // 0x0A
    char p0C[0xC];
    OBJ* owner;                   // 0x18
    char p1C[4];
    TOOarr* refs;                 // 0x20
    TOOarr children;              // 0x24
    char p34[4];
    unsigned long x38;            // 0x38

    void AfterLoading();
    void AfterLoadingPass2();
    void ComputingPass();
};

struct OBJ {
    char p0[8];
    HieLink* hie8;                // 0x08
    char p0C[8];
    unsigned long f14;            // 0x14
    unsigned long f18;            // 0x18
    char p1C[0x64];
    unsigned long f80;            // 0x80
    char p84[8];
    GRP* grp;                     // 0x8C

    void AfterLoading();
    void AfterLoadingPass2();
    void ComputingPass();
    void UpdateInheritApplyFlag();
    void UpdateInheritRenderFlag();
    MTH_tt_TrMatrix* pt_GetMatrixInit();
    void SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
};

extern void* lbl_8054DD84;                    // universe (ViD)
extern void* lbl_8054DDF0;                    // script context (current handle at +0x2380C)
extern char lbl_804B2904[];                   // callback registry

extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_80025028(void*);
extern "C" void fn_80025094(void*, unsigned long, unsigned long, unsigned long);
extern "C" void fn_80025120(void*);
extern "C" void fn_80025044(void*, long);
extern "C" void fn_80025170(void*);
extern "C" void fn_80025548(void*, unsigned long);
extern "C" void fn_80025230(void*, void*);
extern "C" void fn_80025B18(void*, void*);
extern "C" void* fn_80076DE4(void*, void*, unsigned long, unsigned long);
extern "C" void fn_8007E434(long);
extern "C" long fn_8007E2C0();
extern "C" void fn_8007F080(MTH_tt_Vector3*);
extern "C" void* fn_80090490();
extern "C" OBJ* fn_800817F0(void*);
extern "C" MTH_tt_TrMatrix* fn_8006D108(void*, long, long);
extern "C" void fn_800B39E4(void*, unsigned long);
extern "C" void fn_800B3878(void*, unsigned long);
extern "C" void fn_800B44F0(GRP*, TOOarr*, unsigned long);
extern "C" void fn_800B1954(GRP*);
extern "C" void fn_800B17E8(GRP*, OBJ*);
extern "C" void fn_800B1D38(GRP*, long);
// NONMATCHING: 99.4% register allocation in the children loop
extern "C" void fn_800B1F10(GRP*, long);
extern "C" void* fn_800B1A94(OBJ*);
extern "C" void* fn_800B1B70(void*);
extern "C" void* fn_800B1C68(void*);
extern "C" void* fn_800B1E38(void*);
extern "C" void* fn_800B2078(void*);
extern "C" void* fn_800B2150(void*);
extern "C" void* fn_800B187C(void*);
extern "C" void* fn_800B19C8(void*);
extern "C" void* fn_800B1AB0(void*);
extern "C" void* fn_800B1B04(void*);
extern "C" void* fn_800B23D0(void*);
extern "C" void* fn_800B2610(void*);
extern "C" void* fn_800B2854(void*);
extern "C" void* fn_800B292C(void*);
extern "C" void* fn_800B2A08(void*);
extern "C" void* fn_800B2AE4(void*);
extern "C" void* fn_800B2C58(void*);
extern "C" void* fn_800B2DD4(void*);
extern "C" void* fn_800B30A4(void*);
void OBJ_Destroy_C(OBJ*);
void OBJ_PosGet_C(OBJ*, MTH_tt_Vector3*);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*);
void MTH_TrMatrixMul(MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*, const MTH_tt_TrMatrix*);
long GRP_b_SkipElementDueToHierarchy(OBJ* o, GRP* g);
OBJ* GRP_ObjGetByRank_C(GRP* g, long idx);
long GRP_ObjGetCount_C(GRP* g);
OBJ* OBJ_GRPOwnerGet_C(OBJ* o);

static inline OBJ* GRP_Child(const GRP* g, unsigned long i) {
    return *(OBJ**)((char*)g->children.data + i * g->children.stride);
}

// Pop the script-context handle pair: dst = current, then current <- next. A pending (odd) current handle is
// resolved first through fn_80076DE4 (universe / base chosen by bit 0x10000). Expanded inline like the target.
#define GRP_POP_BVO(dst) { \
    unsigned long _c = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C); \
    if (_c & 1) { \
        if (_c & 0x10000) { \
            unsigned long _lo = _c & 0xFFFF; unsigned long _hi = _c & 0xFFFF0000; unsigned short _idx = _lo >> 1; \
            void* _r = fn_80076DE4((char*)lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xC) + 0x18, _hi >> 17, _idx); \
            *(void**)((char*)lbl_8054DDF0 + 0x2380C) = _r; \
        } else { \
            unsigned long _lo = _c & 0xFFFF; unsigned long _hi = _c & 0xFFFF0000; unsigned short _idx = _lo >> 1; \
            void* _r = fn_80076DE4((char*)lbl_8054DD84, *(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2C, _hi >> 17, _idx); \
            *(void**)((char*)lbl_8054DDF0 + 0x2380C) = _r; \
        } \
    } \
    dst = *(void**)((char*)lbl_8054DDF0 + 0x2380C); \
    *(void**)((char*)lbl_8054DDF0 + 0x2380C) = *(void**)((char*)lbl_8054DDF0 + 0x23810); }

// ---- 0x800B1290: GRP::AfterLoading()
void GRP::AfterLoading() {
    if (refs != 0) {
        fn_800B39E4(refs, 0);
    } else {
        for (unsigned long i = 0; i < children.count; i++) {
            OBJ* tmp = GRP_Child(this, i);
            if (tmp != 0) {
                tmp->grp = this;
                tmp->f80 = owner->f80;
                fn_80025230((char*)lbl_8054DD84 + 0x4124, &tmp);
                tmp->AfterLoading();
            }
        }
    }
}

// ---- 0x800B1334: GRP::AfterLoadingPass2()
void GRP::AfterLoadingPass2() {
    if (refs != 0) {
        fn_800B3878(refs, 0);
    } else {
        for (unsigned long i = 0; i < children.count; i++) {
            OBJ* c = GRP_Child(this, i);
            if (c != 0) {
                c->AfterLoadingPass2();
            }
        }
    }
}

// ---- 0x800B13AC: GRP::ComputingPass()
void GRP::ComputingPass() {
    if (refs == 0) {
        for (unsigned long i = 0; i < children.count; i++) {
            OBJ* c = GRP_Child(this, i);
            if (c != 0) {
                c->ComputingPass();
            }
        }
    }
}

// ---- 0x800B1414: registers the 18 script callbacks (key = GRP x0A + k<<16) in lbl_804B2904
struct GRP_Cb { void* fn; unsigned long key; unsigned long zero; };
#define GRP_REG(f, k) { GRP_Cb cb; memset(&cb, 0, 12); cb.fn = (void*)(f); \
    cb.key = (unsigned long)g->x0A + ((unsigned long)(k) << 16); fn_80025B18(lbl_804B2904, &cb); }
// NONMATCHING: 98.2% 18 callback records: stack slot layout and register use differ
extern "C" void fn_800B1414(GRP* g) {
    GRP_REG(fn_800B1B70, 1)
    GRP_REG(fn_800B1C68, 2)
    GRP_REG(fn_800B1E38, 3)
    GRP_REG(fn_800B2078, 4)
    GRP_REG(fn_800B2610, 5)
    GRP_REG(fn_800B2150, 6)
    GRP_REG(fn_800B30A4, 7)
    GRP_REG(fn_800B2C58, 8)
    GRP_REG(fn_800B2DD4, 9)
    GRP_REG(fn_800B292C, 10)
    GRP_REG(fn_800B2A08, 11)
    GRP_REG(fn_800B2AE4, 12)
    GRP_REG(fn_800B1AB0, 13)
    GRP_REG(fn_800B19C8, 14)
    GRP_REG(fn_800B187C, 15)
    GRP_REG(fn_800B2854, 16)
    GRP_REG(fn_800B1B04, 17)
    GRP_REG(fn_800B23D0, 18)
}

// ---- 0x800B187C: pops g; removes the OBJ fn_80090490() returns from g; returns this + 4
// NONMATCHING: 90.8% pending-handle resolve in GRP_POP_BVO: branch and register order differ
extern "C" void* fn_800B187C(void* self) {
    void* g;
    GRP_POP_BVO(g);
    OBJ* o = (OBJ*)fn_80090490();
    fn_800B17E8((GRP*)g, o);
    return (char*)self + 4;
}

// ---- 0x800B17E8: removes o from g's children when o belongs to g (called out of line by fn_800B187C)
extern "C" void fn_800B17E8(GRP* g, OBJ* o) {
    if (o->grp == g && g->refs == 0 && g->x38 != 0) {
        for (unsigned long i = 0; i < g->children.count; i++) {
            if (GRP_Child(g, i) == o) {
                fn_80025548(&g->children, i);
                o->grp = 0;
            }
        }
    }
}

// ---- 0x800B19C8: pops g; fn_800B1954(g); returns this + 4
// NONMATCHING: 90.3% pending-handle resolve in GRP_POP_BVO: branch and register order differ
extern "C" void* fn_800B19C8(void* self) {
    void* g;
    GRP_POP_BVO(g);
    fn_800B1954((GRP*)g);
    return (char*)self + 4;
}

// ---- 0x800B1954: destroys the children of a plain group (no refs, flag x38 set)
extern "C" void fn_800B1954(GRP* g) {
    if (g->refs == 0 && g->x38 != 0) {
        for (unsigned long i = 0; i < g->children.count; i++) {
            OBJ_Destroy_C(GRP_Child(g, i));
        }
        fn_80025170(&g->children);
    }
}

// ---- 0x800B1AB0: pushes the group owner of the object fn_800817F0(self) returns; returns this + 4
extern "C" void* fn_800B1AB0(void* self) {
    OBJ* o = fn_800817F0(self);
    fn_8007E434((long)fn_800B1A94(o));
    return (char*)self + 4;
}

// ---- 0x800B1B04: same with OBJ_GRPOwnerGet_C
extern "C" void* fn_800B1B04(void* self) {
    OBJ* o = fn_800817F0(self);
    fn_8007E434((long)OBJ_GRPOwnerGet_C(o));
    return (char*)self + 4;
}

// ---- 0x800B1AE8: OBJ_GRPOwnerGet_C(OBJ*): owner of the group that o belongs to (0 = none)
OBJ* OBJ_GRPOwnerGet_C(OBJ* o) {
    if (o->grp != 0) {
        return o->grp->owner;
    }
    return 0;
}

// ---- 0x800B1A94: owner of the group that o belongs to (0 = none); same body as OBJ_GRPOwnerGet_C
extern "C" void* fn_800B1A94(OBJ* o) {
    if (o->grp != 0) {
        return o->grp->owner;
    }
    return 0;
}

// ---- 0x800B1B70: pops g; pops idx; pushes GRP_ObjGetByRank_C(g, idx); returns this + 4
// NONMATCHING: 91.0% pending-handle resolve in GRP_POP_BVO: branch and register order differ
extern "C" void* fn_800B1B70(void* self) {
    void* g;
    GRP_POP_BVO(g);
    long idx = fn_8007E2C0();
    fn_8007E434((long)GRP_ObjGetByRank_C((GRP*)g, idx));
    return (char*)self + 4;
}

// ---- 0x800B1B3C: GRP_ObjGetByRank_C(GRP*, long): element idx of the refs list or the children
OBJ* GRP_ObjGetByRank_C(GRP* g, long idx) {
    if (g->refs != 0) {
        return *(OBJ**)((char*)g->refs->data + idx * g->refs->stride);
    }
    return *(OBJ**)((char*)g->children.data + idx * g->children.stride);
}

// ---- 0x800B1C68: pops g; pushes its object count; returns this + 4
// NONMATCHING: 90.5% pending-handle resolve in GRP_POP_BVO: branch and register order differ
extern "C" void* fn_800B1C68(void* self) {
    void* g;
    GRP_POP_BVO(g);
    fn_8007E434(GRP_ObjGetCount_C((GRP*)g));
    return (char*)self + 4;
}

// ---- 0x800B1C4C: GRP_ObjGetCount_C(GRP*): count of the refs list or of the children
long GRP_ObjGetCount_C(GRP* g) {
    if (g->refs != 0) {
        return g->refs->count;
    }
    return g->children.count;
}

// ---- 0x800B1E38: pops g; pops flag; fn_800B1D38(g, flag); returns this + 4
// NONMATCHING: 90.8% pending-handle resolve in GRP_POP_BVO: branch and register order differ
extern "C" void* fn_800B1E38(void* self) {
    void* g;
    GRP_POP_BVO(g);
    long flag = fn_8007E2C0();
    fn_800B1D38((GRP*)g, flag);
    return (char*)self + 4;
}

// ---- 0x800B1D38: sets (flag != 0) or clears bit 0x8 of the elements' flags and calls UpdateInheritApplyFlag
// (called out of line by fn_800B1E38)
extern "C" void fn_800B1D38(GRP* g, long flag) {
    if (g->refs != 0) {
        for (unsigned long i = 0; i < g->refs->count; i++) {
            OBJ* o = *(OBJ**)((char*)g->refs->data + i * g->refs->stride);
            if (o != 0) {
                if (flag != 0) {
                    if (o->f14 & 0x8) {
                        continue;
                    }
                    o->f14 |= 0x8;
                } else {
                    if (!(o->f14 & 0x8)) {
                        continue;
                    }
                    o->f14 &= ~0x8ul;
                }
                o->UpdateInheritApplyFlag();
            }
        }
    } else if (g->children.count != 0) {
        OBJ* o = g->owner;
        if (flag != 0) {
            if (!(o->f14 & 0x8)) {
                o->f14 |= 0x8;
            }
        } else {
            if (o->f14 & 0x8) {
                o->f14 &= ~0x8ul;
            }
        }
        o->UpdateInheritApplyFlag();
    }
}

// ---- 0x800B2078: pops g; pops flag; fn_800B1F10(g, flag); returns this + 4
// NONMATCHING: 90.8% pending-handle resolve in GRP_POP_BVO: branch and register order differ
extern "C" void* fn_800B2078(void* self) {
    void* g;
    GRP_POP_BVO(g);
    long flag = fn_8007E2C0();
    fn_800B1F10((GRP*)g, flag);
    return (char*)self + 4;
}

// ---- 0x800B1F10: same as fn_800B1D38 for bit 0x20 (render flag, UpdateInheritRenderFlag)
// (called out of line by fn_800B2078)
extern "C" void fn_800B1F10(GRP* g, long flag) {
    if (g->refs != 0) {
        for (unsigned long i = 0; i < g->refs->count; i++) {
            OBJ* o = *(OBJ**)((char*)g->refs->data + i * g->refs->stride);
            if (o != 0) {
                if (flag != 0) {
                    if (o->f14 & 0x20) {
                        continue;
                    }
                    o->f14 |= 0x20;
                } else {
                    if (!(o->f14 & 0x20)) {
                        continue;
                    }
                    o->f14 &= ~0x20ul;
                }
                o->UpdateInheritRenderFlag();
            }
        }
    } else if (g->children.count != 0) {
        OBJ* owner = g->owner;
        if (flag != 0) {
            if (!(owner->f14 & 0x20)) owner->f14 |= 0x20;
        } else {
            if (owner->f14 & 0x20) owner->f14 &= ~0x20ul;
        }
        for (unsigned long i = 0; i < g->children.count; i++) {
            OBJ* c = GRP_Child(g, i);
            if (flag != 0) {
                if (!(c->f14 & 0x20)) c->f14 |= 0x20;
            } else {
                if (c->f14 & 0x20) c->f14 &= ~0x20ul;
            }
        }
        owner->UpdateInheritRenderFlag();
    }
}

// ---- 0x800B2150: pops g; pushes the position of its owner; returns this + 4
// NONMATCHING: 91.0% pending-handle resolve in GRP_POP_BVO: branch and register order differ
extern "C" void* fn_800B2150(void* self) {
    void* g;
    GRP_POP_BVO(g);
    MTH_tt_Vector3 v;
    OBJ_PosGet_C(((GRP*)g)->owner, &v);
    fn_8007F080(&v);
    return (char*)self + 4;
}

// ---- 0x800B22AC: propagates the world matrices of the group's elements (inverse of the owner's init matrix)
// NONMATCHING: 98.9% register allocation in the matrix loop
extern "C" void fn_800B22AC(GRP* g) {
    TOOarr tmp;
    fn_80025028(&tmp);
    OBJ* owner = g->owner;
    fn_80025094(&tmp, 4, 10, 0);
    fn_800B44F0(g, &tmp, 0);
    MTH_tt_TrMatrix inv;
    MTH_TrMatrixInvert(&inv, owner->pt_GetMatrixInit());
    for (unsigned long i = 0; i < tmp.count; i++) {
        OBJ* c = *(OBJ**)((char*)tmp.data + i * tmp.stride);
        if (GRP_b_SkipElementDueToHierarchy(c, g)) {
            continue;
        }
        MTH_tt_TrMatrix a;
        MTH_TrMatrixMul(&a, c->pt_GetMatrixInit(), &inv);
        MTH_tt_TrMatrix* t = fn_8006D108(owner, 1, 1);
        MTH_tt_TrMatrix b;
        MTH_TrMatrixMul(&b, &a, t);
        c->SetMatrix(&b, 1, 1);
        if (c->f14 & 0x800) {
            c->f18 |= 1;
        }
    }
    fn_80025120(&tmp);
    fn_80025044(&tmp, -1);
}
// ---- 0x800B222C: GRP_b_SkipElementDueToHierarchy(OBJ*, GRP*): 1 when the element must be skipped
// (g has refs, or o's hierarchy links reach g through its owners)
long GRP_b_SkipElementDueToHierarchy(OBJ* o, GRP* g) {
    if (g->refs != 0) {
        return 1;
    }
    HieLink* h = o->hie8;
    if (h == 0) {
        return 0;
    }
    OBJ* cur = h->obj4;
    while (cur != 0) {
        GRP* cg = cur->grp;
        while (cg != 0) {
            if (cg == g) {
                return 1;
            }
            cg = cg->owner->grp;
        }
        HieLink* nh = cur->hie8;
        cur = (nh != 0) ? nh->obj4 : 0;
    }
    return 0;
}

