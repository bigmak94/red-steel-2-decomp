// SLib_smp_instance functions of packet D0329: engine 0x801DB19C-0x801DBCB8 (instance init, Play/Stop dispatch by
// SLib_smp mode, child array walks, owner/position/local setters).
// Layouts (raw offsets, see the U32F/U16F/PF macros):
//   SLib_smp_instance: +0x4 owner pointer (passed to child vf38), +0xC SLib_smp*, +0x10 flag accumulator,
//                      +0x14 state (3 = stopped-ish, 2 = ...), +0x140/+0x144 owner params, +0x13C owner bone,
//                      +0x154 vector, +0x194 float (zeroed by Stop), +0x198 u16 (0x3000 at init),
//                      +0x1A0 float array indexed by SetLocal, +0x230 child count, +0x234 child pointer array,
//                      +0x238 sound-variable key.
//   SLib_smp (mode 7 = sequence): +0x4 u16 mode, +0x10 count, +0x14 entry pointer array, +0x1C mode (1 random,
//                      2 switch, 3 sort), +0x2C u16 key.
#include "LyN/lyn.h"

#define U16F(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U32F(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PF(p, o)   (*(void**)((char*)(p) + (o)))
#define VSLOT(vt, off) (*(void**)((char*)(vt) + (off)))
// the SLib_smp of an instance, or 0 when its mode is not 7 (sequence)
#define SMP7(self) ((U16F(PF(self, 0xC), 4) == 7) ? PF(self, 0xC) : 0)
// child pointer array element (byte offset off inside the array at +0x234)
#define CHILDP(self, off) (*(void**)(U32F(self, 0x234) + (off)))
// child pointer array element i
#define CHILDV(self, i) (((void**)U32F(self, 0x234))[i])

extern char lbl_804A807C[0x480];                 // engine heap
extern void* lbl_8054E004;                       // sound manager pointer (sda21)

extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_801C5938(void*);
extern "C" void fn_801C6FE8(void*, long);
extern "C" void fn_80036CC0(void*, const void*);
extern "C" void fn_80092754(void*, const void*);
extern "C" long fn_80091ED0(void*);
extern "C" long fn_801B7A9C(void*);
extern "C" void* fn_801C88E8(void*, void*, long, void*, void*, unsigned long);
extern "C" void fn_801DBE98();

// child objects: vtable slot 0x(8+4*n) is method fn; declared in slot order (slots are 0x28 = f8 ...)
class SLib_vobj {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8(const void*);
    virtual void f9(const void*);
    virtual void f10(void*, unsigned long, unsigned long);
    virtual void f11();
    virtual void f12(void*);
    virtual void f13();
    virtual void f14();
    virtual void f15(unsigned long, unsigned long);
    virtual void f16(unsigned long, float);
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
};

class SLib_instance {
public:
    enum te_InstanceState { te_IS0, te_IS1, te_IS2, te_IS3 };
    void DetachOneChild(SLib_instance*);
    void Pause(unsigned long);
    void Unpause(unsigned long);
    void RqState(te_InstanceState);
    void ResolveRqState();
    void Play(unsigned long);
    void AttachOneChild(SLib_instance*) const;
};

class SLib_smp {
public:
    long i_RandomPickChild();
    unsigned long u_SortMode_GetInd();
    unsigned long u_SwitchMode_GetAssociatedFileIndex(unsigned long) const;
};

class SLib_sound_variable_manager {
public:
    unsigned long u_GetValueKey(const void*, unsigned long);
};

// SetOwnerBone argument width (see its definition below).
#ifdef RS2_NATIVE
typedef unsigned long SLib_BoneArg_;
#else
typedef unsigned char SLib_BoneArg_;
#endif
class SLib_smp_instance : public SLib_instance {
public:
    void Destroy();
    void Play(unsigned long);
    void PlayMultiMode();
    void PlayRandomMode();
    void PlaySwitchMode();
    void PlaySortMode();
    void Stop();
    void PrivPause(unsigned long);
    void PrivUnpause(unsigned long);
    unsigned long u_PrivIsPlaying();
    unsigned long u_PrivIsRunning() const;
    void DetachOneChild(SLib_instance*);
    void DetachAllChildren();
    void* po_PlayFileRq(unsigned long) const;
    void ForcePlayNow();
    void SetOwnerBone(unsigned long, SLib_BoneArg_, SLib_BoneArg_);
    void ActivateInsert(unsigned long, unsigned long);
    void SetLocal(unsigned long, float);
    void SetPosition(const MTH_tt_Vector3*);
};

// ---- 0x801DB19C: instance child-array setup from the SLib_smp (R4 unknown)
// The first mode test reads the SLib_smp through a typed record; the later raw reads are not merged with it (the
// target reloads the mode halfword in the else branch but keeps the pointer).
struct SmpRec_ { char pad0[4]; unsigned short mode; char pad1[0x16]; unsigned long m1c; };
extern "C" long fn_801DB19C(void* self) {
    SmpRec_* sp = (SmpRec_*)PF(self, 0xC);
    if ((unsigned long)((sp->mode == 7 ? sp : 0)->m1c - 1) <= 1) {
        U32F(self, 0x230) = 1;
        void* p = fn_8001CBD8(lbl_804A807C, 4);
        PF(self, 0x234) = p;
        *(unsigned long*)p = 0;
    } else {
        U32F(self, 0x230) = U32F(SMP7(self), 0x10);
        void* p = fn_8001CBD8(lbl_804A807C, U32F(SMP7(self), 0x10) * 4);
        PF(self, 0x234) = p;
        memset(p, 0, U32F(SMP7(self), 0x10) * 4);
    }
    U16F(self, 0x198) = 0x3000;
    return 1;
}

// ---- 0x801DB298: SLib_smp_instance::Destroy
void SLib_smp_instance::Destroy() {
    fn_801C5938(this);
    ((SLib_vobj*)this)->f14();
}

// ---- 0x801DB2D8: SLib_smp_instance::Play
void SLib_smp_instance::Play(unsigned long a) {
    switch ((long)U32F(SMP7(this), 0x1C)) {
    case 1:
        PlayRandomMode();
        break;
    case 2:
        PlaySwitchMode();
        break;
    case 3:
        PlaySortMode();
        break;
    default:
        PlayMultiMode();
        break;
    }
    ((SLib_instance*)this)->Play(a);
    ForcePlayNow();
}

// ---- 0x801DB37C: SLib_smp_instance::PlayMultiMode
void SLib_smp_instance::PlayMultiMode() {
    unsigned long off, i;
    for (i = 0, off = 0; i < U32F(this, 0x230); i++, off += 4) {
        if (CHILDP(this, off)) {
            ((SLib_instance*)this)->DetachOneChild((SLib_instance*)CHILDP(this, off));
            ((SLib_vobj*)CHILDP(this, off))->f26();
        }
        CHILDP(this, off) = po_PlayFileRq(i);
    }
}

// ---- 0x801DB408: SLib_smp_instance::PlayRandomMode
void SLib_smp_instance::PlayRandomMode() {
    long idx = ((SLib_smp*)SMP7(this))->i_RandomPickChild();
    if (idx >= 0) {
        CHILDP(this, 0) = po_PlayFileRq((unsigned long)idx);
    }
}

// ---- 0x801DB46C: SLib_smp_instance::PlaySwitchMode
void SLib_smp_instance::PlaySwitchMode() {
    unsigned long key = ((SLib_sound_variable_manager*)U32F(lbl_8054E004, 0x9CC))
        ->u_GetValueKey(PF(this, 0x238), U16F(SMP7(this), 0x2C));
    unsigned long idx = ((SLib_smp*)SMP7(this))->u_SwitchMode_GetAssociatedFileIndex(key);
    if (idx != 0xFFFFFFFF) {
        CHILDP(this, 0) = po_PlayFileRq(idx);
    }
}

// ---- 0x801DB504: SLib_smp_instance::PlaySortMode
void SLib_smp_instance::PlaySortMode() {
    if (U32F(SMP7(this), 0x10) != 0) {
        unsigned long idx = ((SLib_smp*)SMP7(this))->u_SortMode_GetInd();
        CHILDP(this, 0) = po_PlayFileRq(idx);
    }
}

// ---- 0x801DB580: SLib_smp_instance::Stop
// the state is re-read for the second test (the target reloads it)
void SLib_smp_instance::Stop() {
    long st = (long)U32F(this, 0x14);
    *(float*)((char*)this + 0x194) = 0.0f;
    if (st == 3) return;
    if (*(volatile long*)((char*)this + 0x14) == 2) return;
    fn_801C6FE8(this, 3);
    unsigned long off, i;
    for (i = 0, off = 0; i < U32F(this, 0x230); i++, off += 4) {
        if (CHILDP(this, off)) {
            ((SLib_instance*)CHILDP(this, off))->RqState((SLib_instance::te_InstanceState)2);
        }
    }
}

// ---- 0x801DB610: SLib_smp_instance::PrivPause
void SLib_smp_instance::PrivPause(unsigned long p) {
    unsigned long off, i;
    for (i = 0, off = 0; i < U32F(this, 0x230); i++, off += 4) {
        if (CHILDP(this, off)) {
            ((SLib_instance*)CHILDP(this, off))->Pause(p);
        }
    }
}

// ---- 0x801DB674: SLib_smp_instance::PrivUnpause
void SLib_smp_instance::PrivUnpause(unsigned long p) {
    unsigned long off, i;
    for (i = 0, off = 0; i < U32F(this, 0x230); i++, off += 4) {
        if (CHILDP(this, off)) {
            ((SLib_instance*)CHILDP(this, off))->Unpause(p);
        }
    }
}

// ---- 0x801DB6D8: SLib_smp_instance::u_PrivIsPlaying
unsigned long SLib_smp_instance::u_PrivIsPlaying() {
    unsigned long off, i;
    for (i = 0, off = 0; i < U32F(this, 0x230); i++, off += 4) {
        if (CHILDP(this, off) && fn_80091ED0(CHILDP(this, off))) {
            return fn_80091ED0(CHILDP(this, off));
        }
    }
    return 0;
}

// ---- 0x801DB750: SLib_smp_instance::u_PrivIsRunning
unsigned long SLib_smp_instance::u_PrivIsRunning() const {
    unsigned long off, i;
    for (i = 0, off = 0; i < U32F(this, 0x230); i++, off += 4) {
        if (CHILDP(this, off) && fn_801B7A9C(CHILDP(this, off))) {
            return fn_801B7A9C(CHILDP(this, off));
        }
    }
    return 0;
}

// ---- 0x801DB7C8: SLib_smp_instance::DetachOneChild (clears the slot, then base detach)
// (indexed by element, not by a byte-offset counter: that is the shape that gives the target's registers)
void SLib_smp_instance::DetachOneChild(SLib_instance* child) {
    for (unsigned long i = 0; i < U32F(this, 0x230); i++) {
        if (CHILDV(this, i) == child) {
            CHILDV(this, i) = 0;
        }
    }
    ((SLib_instance*)this)->DetachOneChild(child);
}

// ---- 0x801DB804: SLib_smp_instance::DetachAllChildren
void SLib_smp_instance::DetachAllChildren() {
    for (unsigned long i = 0; i < U32F(this, 0x230); i++) {
        if (CHILDV(this, i)) {
            ((SLib_instance*)this)->DetachOneChild((SLib_instance*)CHILDV(this, i));
            ((SLib_vobj*)CHILDV(this, i))->f26();
            CHILDV(this, i) = 0;
        }
    }
}

// ---- 0x801DB888: SLib_smp_instance::po_PlayFileRq (const)
void* SLib_smp_instance::po_PlayFileRq(unsigned long idx) const {
    unsigned long arr = U32F(SMP7(this), 0x14);
    void* e = *(void**)(arr + idx * 4);
    if (!e) {
        return 0;
    }
    void* r = fn_801C88E8(PF(this, 4), e, 0x62, (void*)fn_801DBE98, (void*)this, U32F(this, 0x238));
    if (!r) {
        return 0;
    }
    ((const SLib_instance*)this)->AttachOneChild((SLib_instance*)r);
    U32F(r, 8) &= 0xFBFFFFFF;
    return r;
}

// ---- 0x801DB930 (R4 unknown): per-child copy of owner state
extern "C" void fn_801DB930(void* self, void* child) {
    ((SLib_vobj*)child)->f10(self, U32F(self, 0x144), U32F(self, 0x140));
    fn_80036CC0((char*)child + 0xE4, (char*)self + 0xE4);
    fn_80036CC0((char*)child + 0x154, (char*)self + 0x154);
    MTH_M_VecCopy((MTH_tt_Vector3*)((char*)child + 0xD8), (MTH_tt_Vector3*)((char*)self + 0xD8));
    unsigned long d78 = U32F(child, 0x78);
    unsigned long d7C = U32F(child, 0x7C);
    MTH_M_VecCopy((MTH_tt_Vector3*)((char*)child + 0x148), (MTH_tt_Vector3*)((char*)self + 0x148));
    MTH_M_VecCopy((MTH_tt_Vector3*)((char*)child + 0x124), (MTH_tt_Vector3*)((char*)self + 0x124));
    MTH_M_VecCopy((MTH_tt_Vector3*)((char*)child + 0x130), (MTH_tt_Vector3*)((char*)self + 0x130));
    U32F(child, 0x78) = d78 + U32F(self, 0x78);
    U32F(child, 0x7C) = (U32F(self, 0x7C) < d7C) ? U32F(self, 0x7C) : d7C;
}

// ---- 0x801DBA04: SLib_smp_instance::ForcePlayNow
void SLib_smp_instance::ForcePlayNow() {
    unsigned long off, i;
    U32F(this, 0x10) = off = 0;
    for (i = 0; i < U32F(this, 0x230); i++, off += 4) {
        if (CHILDP(this, off)) {
            fn_801DB930(this, CHILDP(this, off));
            ((SLib_vobj*)CHILDP(this, off))->f12((void*)U32F(this, 4));
            ((SLib_instance*)CHILDP(this, off))->ResolveRqState();
            U32F(this, 0x10) = U32F(this, 0x10) | U32F(CHILDP(this, off), 0x10);
        }
    }
}

// ---- 0x801DBAA8 (R4 inferred): constant getter returning 0
extern "C" long fn_801DBAA8(const void*) {
    return 0;
}

// ---- 0x801DBAB0 (R4 inferred): returns 0
extern "C" long fn_801DBAB0(const void*, unsigned long) {
    return 0;
}

// ---- 0x801DBAB8 (R4 inferred): empty
extern "C" void fn_801DBAB8(const void*, float) {
}

// ---- 0x801DBABC: SLib_smp_instance::SetOwnerBone
// NONMATCHING: 93.6% the target stores both params raw (no clrlwi); logic verified. With (unsigned long, unsigned long,
// unsigned long) parameters this body is byte-exact (build/tmp/fix114/chk_ul.py), so the symbol name (R4 signature UlUcUc)
// is wrong for RS2. SLib_BoneArg_ is full width for RS2_NATIVE (no truncation) and unsigned char only to keep the symbol.
void SLib_smp_instance::SetOwnerBone(unsigned long bone, SLib_BoneArg_ b, SLib_BoneArg_ c) {
    U32F(this, 0x13C) = bone;
    U32F(this, 0x144) = b;
    U32F(this, 0x140) = c;
    unsigned long off, i;
    for (i = 0, off = 0; i < U32F(this, 0x230); i++, off += 4) {
        if (CHILDP(this, off)) {
            ((SLib_vobj*)CHILDP(this, off))->f10(this, U32F(this, 0x144), U32F(this, 0x140));
        }
    }
}

// ---- 0x801DBB3C: SLib_smp_instance::ActivateInsert
void SLib_smp_instance::ActivateInsert(unsigned long a, unsigned long b) {
    unsigned long off, i;
    for (i = 0, off = 0; i < U32F(this, 0x230); i++, off += 4) {
        if (CHILDP(this, off)) {
            ((SLib_vobj*)CHILDP(this, off))->f15(a, b);
        }
    }
}

// ---- 0x801DBBB4: SLib_smp_instance::SetLocal
void SLib_smp_instance::SetLocal(unsigned long idx, float v) {
    *(float*)((char*)this + 0x1A0 + idx * 4) = v;
    unsigned long off, i;
    for (i = 0, off = 0; i < U32F(this, 0x230); i++, off += 4) {
        if (CHILDP(this, off)) {
            ((SLib_vobj*)CHILDP(this, off))->f16(idx, v);
        }
    }
}

// ---- 0x801DBC40: SLib_smp_instance::SetPosition
void SLib_smp_instance::SetPosition(const MTH_tt_Vector3* pos) {
    fn_80092754(this, pos);
    unsigned long off, i;
    for (i = 0, off = 0; i < U32F(this, 0x230); i++, off += 4) {
        if (CHILDP(this, off)) {
            ((SLib_vobj*)CHILDP(this, off))->f8(pos);
        }
    }
}

// ---- 0x801DBCB4 (R4 unknown): copies a vector into +0x154, clears +0x140, forwards to children
extern "C" void fn_801DBCB4(void* self, const void* src) {
    fn_80036CC0((char*)self + 0x154, src);
    unsigned long off, i;
    U32F(self, 0x140) = off = 0;
    for (i = 0; i < U32F(self, 0x230); i++, off += 4) {
        if (CHILDP(self, off)) {
            ((SLib_vobj*)CHILDP(self, off))->f9(src);
        }
    }
}
