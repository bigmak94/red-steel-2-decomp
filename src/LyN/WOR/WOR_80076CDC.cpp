// WOR modifier list functions (ViD modifier lists, MDF apply passes), engine 0x80076CDC-0x800775E8 (packet D0356).
// TOOarray (0x1C bytes): data +0 (pointer array, element i at data + i*stride), stride +4, count +0xC.
// ViD universe (lbl_8054DD84): world list at +0x18 (count +0x10 of the universe), apply-pass list of OBJ* at
// +0x9B18 (count +0x9C18). MDF: vtable, flags +4 (0x400 = out of range, 0x800 = queued, 0x2 = active,
// 0x4000-bit tested by the modifier tests), type +0xA, id +0xC, radius A +0x10, radius B +0x12, owner +0x18,
// callback +0x1C. Virtual slot at 8 + 4*index: vf14 = 0x40, vf15 = 0x44, vf22 = 0x60.
// The static initializer (__sinit_\ViD_mdf_reg_cpp, 0x800775E4) is compiler-generated from the global
// ViD_go_Modifiers (a TOOsarray with constructor and destructor), defined below.
#include "LyN/lyn.h"

#define TOO_AT(a, i)  (*(void**)((char*)(a)->data + (i) * (a)->stride))
#define VID_U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define VID_PTR(p, o) (*(void**)((char*)(p) + (o)))

struct TOOarray {                   // 0x1C bytes
    void* data;                     // +0x00
    unsigned long stride;           // +0x04
    char pad08[4];
    unsigned long count;            // +0x0C
    char pad10[4];
    unsigned long fastMode;         // +0x14
    long isFloat;                   // +0x18
};

struct WOR;

struct MDF {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();            // 0x40
    virtual void vf15();            // 0x44 (fn_800774BC)
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();            // 0x60 (fn_800775E0)
    unsigned long flags;            // +0x04
    unsigned char pad08[2];
    unsigned short type;            // +0x0A
    unsigned short id;              // +0x0C
    unsigned short pad0E;
    unsigned short w10;             // +0x10
    unsigned short w12;             // +0x12
    char pad14[4];
    void* owner;                    // +0x18
    void* callback;                 // +0x1C
    void CallCallback(unsigned long, void*);
};

struct OBJ {
    MTH_tt_Vector3* pt_GetTranslation(unsigned long withUpdate);
};

struct OBJ_ {                       // local view of the fields used here
    void* xf;                       // +0x00: transform, translation at +0x80
    char pad04[0x10];
    unsigned long f14;              // +0x14
    unsigned long f18;              // +0x18
};

struct ViD {
    void ModifierListRemoveAt(TOOarray* arr, unsigned long idx);
    unsigned long u32_ModifierFindByType(TOOarray* arr, unsigned short type, unsigned long start);
    void* po_ModifierGetByType(TOOarray* arr, unsigned short type, unsigned long n);
    void* po_ModifierFindByID(TOOarray* arr, unsigned short type, unsigned long id);
    void* po_ModifierFindByWorldID(unsigned short type, unsigned long id);
    unsigned long u32_ModifierFind(TOOarray* arr, MDF* key, unsigned long* out);
    void ModifierApply(MDF* m, OBJ* o);
    void ModifierApply(TOOarray* arr, OBJ* o);
    void ModifierApply(TOOarray* arr, WOR* w);
    void ModifierApplyAlways(TOOarray* arr, WOR* w);
    void AddModifierToApplyPass(MDF* m);
};

extern void* lbl_8054DD84;                      // ViD universe
extern "C" void fn_800254D8(void* v, unsigned long idx);
extern "C" void** fn_80025A9C(void*, unsigned long, long);
extern "C" void fn_80085524(void* m);
extern "C" void fn_801109FC(void* obj, long, long);
// ViD::b_OBJCanApply(OBJ*, unsigned char*): the callers here never set r5 (the callee ignores its second argument).
extern "C" long b_OBJCanApply__3ViDFP3OBJPUc(ViD* universe, OBJ* o);

// The modifier list: a TOOsarray (0x1C bytes, same layout as TOOarray above) with constructor and destructor
// (the ctor is still the unnamed fn_80025884 in the target, the dtor is __dt__9TOOsarrayFv). Defining it makes the
// compiler emit the unit's static initializer __sinit_\ViD_mdf_reg_cpp (0x800775E4): ctor call plus
// __register_global_object(dtor); its 12-byte registration record (lbl_804AC450) is compiler-made.
class TOOsarray {
public:
    TOOsarray();
    ~TOOsarray();
    void* data;                     // +0x00
    unsigned long stride;           // +0x04
    char pad08[4];
    unsigned long count;            // +0x0C
    char pad10[4];
    unsigned long fastMode;         // +0x14
    long isFloat;                   // +0x18
};

TOOsarray ViD_go_Modifiers;

// ---- 0x80076CDC: modifier-list lookup for id, falling back to key 0x11; returns the entry (0 if neither exists).
extern "C" void** fn_80076CDC(unsigned long id) {
    void** r = fn_80025A9C(&ViD_go_Modifiers, id, 0);
    if (r) return r;
    return fn_80025A9C(&ViD_go_Modifiers, 0x11, 0);
}

// ---- 0x80076D30: ViD::ModifierListRemoveAt(TOOarray*, unsigned long)
void ViD::ModifierListRemoveAt(TOOarray* arr, unsigned long idx) {
    fn_800254D8(arr, idx);
}

// ---- 0x80076D3C: first index after start whose modifier type matches, -1 if none.
unsigned long ViD::u32_ModifierFindByType(TOOarray* arr, unsigned short type, unsigned long start) {
    unsigned long n = arr->count;
    for (unsigned long i = start + 1; i < n; i++) {
        MDF* e = (MDF*)TOO_AT(arr, i);
        if (e && type == e->type) return i;
    }
    return -1;
}

// ---- 0x80076D8C: n-th (0-based) modifier of the given type, 0 if none.
void* ViD::po_ModifierGetByType(TOOarray* arr, unsigned short type, unsigned long n) {
    unsigned long cnt = arr->count;
    for (unsigned long i = 0; i < cnt; i++) {
        MDF* e = (MDF*)TOO_AT(arr, i);
        if (e && type == e->type) {
            if (n == 0) return e;
            n--;
        }
    }
    return 0;
}

// ---- 0x80076DE4: modifier of the given type at rank 'rank' (counted over the matches), 0 if none.
extern "C" void* fn_80076DE4(ViD* self, TOOarray* arr, unsigned short type, unsigned long rank) {
    void* e = 0;
    unsigned long j = 0;
    unsigned long idx = self->u32_ModifierFindByType(arr, type, -1);
    while (idx != 0xFFFFFFFF) {
        if (j == rank) {
            e = TOO_AT(arr, idx);
            break;
        }
        j++;
        idx = self->u32_ModifierFindByType(arr, type, idx);
    }
    return e;
}

// ---- 0x80076E78: modifier of the given type and id, 0 if none.
void* ViD::po_ModifierFindByID(TOOarray* arr, unsigned short type, unsigned long id) {
    unsigned long idx = u32_ModifierFindByType(arr, type, -1);
    while (idx != 0xFFFFFFFF) {
        MDF* e = (MDF*)TOO_AT(arr, idx);
        if (e && e->id == (unsigned short)id) return e;
        idx = u32_ModifierFindByType(arr, type, idx);
    }
    return 0;
}

// ---- 0x80076F10: search the world list (this, entries at +0x18) from the last entry down.
void* ViD::po_ModifierFindByWorldID(unsigned short type, unsigned long id) {
    char* self = (char*)this;
    for (long i = (long)VID_U32(lbl_8054DD84, 0x10) - 1; i >= 0; i--) {
        void* p = *(void**)(self + 0x18 + i * 4);
        if (p) {
            void* r = ((ViD*)lbl_8054DD84)->po_ModifierFindByID((TOOarray*)((char*)p + 0x18), type, id);
            if (r) return r;
        }
    }
    return 0;
}

// ---- 0x80076F98: index of modifier 'key' (returns -1 if absent); *out counts the same-type modifiers before it.
unsigned long ViD::u32_ModifierFind(TOOarray* arr, MDF* key, unsigned long* out) {
    if (out) *out = 0;
    unsigned long n = arr->count;
    for (unsigned long i = 0; i < n; i++) {
        MDF* e = (MDF*)TOO_AT(arr, i);
        if (e) {
            if (e == key) return i;
            if (out && e->type == key->type) (*out)++;
        }
    }
    return -1;
}

// ---- 0x80077010: apply one modifier to object o (range test against the apply-pass objects).
// The squared distance between the two translations is hand-written paired-single code in the original (an inlined
// vector subtract + squared magnitude, ps_sub/ps_mul/ps_madd/ps_sum0, the difference staged on the stack); kept as
// asm blocks on register floats so that the compiler schedules and allocates them like the original (the order of the
// register declarations below is what selects the f-registers). Plain C equivalent for the PC port:
//     float dx = pt->x - po->x, dy = pt->y - po->y, dz = pt->z - po->z;  dist2 = dx * dx + dy * dy + dz * dz;
// Radii are SIGNED int products (w*w as int, the target converts them with xoris + lbl_8054F068): a radius above
// 46340 wraps negative, as in the original.
void ViD::ModifierApply(MDF* mdf, OBJ* o) {
    mdf->w10 = (unsigned short)(mdf->w10 & ~0x400);
    unsigned long ra = mdf->w10;
    if (VID_U32(lbl_8054DD84, 0x9C18) != 0 && ra != 0) {
        MTH_tt_Vector3 d;
        register MTH_tt_Vector3* _d;
        long found = 0;
        unsigned long i;
        for (i = 0; i < VID_U32(lbl_8054DD84, 0x9C18); i++) {
            OBJ* other = (OBJ*)((void**)lbl_8054DD84)[0x26C6 + i];
            MTH_tt_Vector3* po = o->pt_GetTranslation(1);
            MTH_tt_Vector3* pt = other->pt_GetTranslation(1);
            long b2 = mdf->w12 * mdf->w12;
            _d = &d;
            register const MTH_tt_Vector3* _p = pt;
            register const MTH_tt_Vector3* _o = po;
            register float dist2, sqz, oxy, z, oz, zd, xy, sq, dz;
            asm {
                psq_l xy, 0(_p), 0, 0
                psq_l oxy, 0(_o), 0, 0
                psq_l z, 8(_p), 1, 0
                psq_l oz, 8(_o), 1, 0
                ps_sub xy, xy, oxy
                ps_sub zd, z, oz
            }
            asm {
                ps_mul sq, xy, xy
                psq_st xy, 0(_d), 0, 0
                psq_st zd, 8(_d), 1, 0
            }
            asm {
                lfs dz, 8(_d)
                ps_madd sqz, dz, dz, sq
                ps_sum0 dist2, sqz, sq, sq
            }
            if (dist2 > (float)b2) {
                mdf->flags |= 0x400;
            } else {
                float rA = (float)(mdf->w10 * mdf->w10);
                if (dist2 < rA) {
                    found = 1;
                } else if ((mdf->flags & 0x400) && dist2 < (float)b2) {
                    found = 1;
                }
                if (found) break;
            }
        }
        if (found) {
            mdf->flags &= ~0x400;
        } else {
            return;
        }
    }
    mdf->owner = o;
    if (mdf->flags & 0x800) {
        ((ViD*)lbl_8054DD84)->AddModifierToApplyPass(mdf);
        return;
    }
    if (mdf->type == 0xF) fn_80085524(mdf);
    if (mdf->callback) mdf->CallCallback(0x1FFFF, 0);
    mdf->vf14();
    if (mdf->callback && (mdf->flags & 0x2)) mdf->CallCallback(0x2FFFF, 0);
}

// ---- 0x80077260: translation pointer of the object (refreshes the transform when flagged).
MTH_tt_Vector3* OBJ::pt_GetTranslation(unsigned long withUpdate) {
    if (withUpdate && (((OBJ_*)this)->f18 & 0x08000000)) fn_801109FC(this, 1, 1);
    return (MTH_tt_Vector3*)(*(char**)this + 0x80);
}

// ---- 0x800772B4: apply every active modifier of the list to o.
void ViD::ModifierApply(TOOarray* arr, OBJ* o) {
    unsigned long i;
    unsigned long n = arr->count;
    for (i = 0; i < n; i++) {
        MDF* m = (MDF*)TOO_AT(arr, i);
        if (m) {
            if (o && !(((OBJ_*)o)->f14 & 0x400)) return;
            if (m->flags & 0x2) ModifierApply(m, o);
        }
    }
}

// ---- 0x80077348: apply every active modifier of the list with owner w (callbacks around the virtual apply).
void ViD::ModifierApply(TOOarray* arr, WOR* w) {
    unsigned long i;
    unsigned long n = arr->count;
    for (i = 0; i < n; i++) {
        MDF* m = (MDF*)TOO_AT(arr, i);
        if (m && (m->flags & 0x2)) {
            if (m->callback) m->CallCallback(0x1FFFF, 0);
            m->owner = w;
            m->vf14();
            if (m->callback && (m->flags & 0x2)) m->CallCallback(0x2FFFF, 0);
        }
    }
}

// ---- 0x8007741C: ModifierApplyAlways check pass for object o (returns early when the object cannot apply).
extern "C" void fn_8007741C(void* self, TOOarray* arr, OBJ* o) {
    unsigned long i;
    unsigned long n = arr->count;
    for (i = 0; i < n; i++) {
        MDF* m = (MDF*)TOO_AT(arr, i);
        if (m) {
            if (o && !b_OBJCanApply__3ViDFP3OBJPUc((ViD*)lbl_8054DD84, o)) return;
            if (m->flags & 0x2) {
                m->owner = o;
                m->vf15();
            }
        }
    }
}

// ---- 0x800774BC: MDF::ApplyAlways (empty virtual).
extern "C" void fn_800774BC() {
}

// ---- 0x800774C0: ViD::ModifierApplyAlways(TOOarray*, WOR*)
void ViD::ModifierApplyAlways(TOOarray* arr, WOR* w) {
    unsigned long i;
    unsigned long n = arr->count;
    for (i = 0; i < n; i++) {
        MDF* m = (MDF*)TOO_AT(arr, i);
        if (m && (m->flags & 0x2)) {
            m->owner = w;
            m->vf15();
        }
    }
}

// ---- 0x80077540: ViD::ModifierRenderVP(TOOarray*, OBJ*) (same shape as fn_8007741C, virtual slot 0x60).
extern "C" void fn_80077540(void* self, TOOarray* arr, OBJ* o) {
    unsigned long i;
    unsigned long n = arr->count;
    for (i = 0; i < n; i++) {
        MDF* m = (MDF*)TOO_AT(arr, i);
        if (m) {
            if (o && !b_OBJCanApply__3ViDFP3OBJPUc((ViD*)lbl_8054DD84, o)) return;
            if (m->flags & 0x2) {
                m->owner = o;
                m->vf22();
            }
        }
    }
}

// ---- 0x800775E0: MDF::RenderVP (empty virtual).
extern "C" void fn_800775E0() {
}
