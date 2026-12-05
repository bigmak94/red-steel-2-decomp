// SLib_aux_slot: per-slot aux-volume / morph / fade state machine of the sound library (LyN engine),
// functions 0x801BB39C-0x801BC5D0 (packet D0221).
// Slot object (0x10C bytes): vptr +0x00 (lbl_8044F180), idx +0x04 (-1 = free), flags +0x08 (1 = destroy pending,
// 2 = morph updated, 4 = wet volume changed), engWet +0x0C, userWet +0x10, curve +0x14, f18 morph time, f1C position,
// f20 fade volume, f24 elapsed time, obj28/obj2c aux objects, n30 max seen, k34 current entry, counts[13] +0x38,
// vol[13] +0x6C, smx[13] +0xA0, elem[13] +0xD4, job state function +0x108.
// Virtual slot i sits at vptr + 8 + 4*i.
#include "LyN/lyn.h"

class SLib;
class SLib_smx;
class SLib_smx_instance;
class SLib_aux_slot;
class SLib_routing;
class SLib_group_obj;

extern char lbl_804A807C[0x480];                 // engine heap (K3D heap manager)
extern char lbl_8044F180[0x28];                  // vtable of SLib_aux_slot

extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* fn_801B7AF0(long type);         // creates an aux element for a type id
extern "C" void fn_801BBF88(const SLib* s, SLib_aux_slot* self);   // Job_Idle (empty)

// Aux element (virtual dispatch: v0 = deleting dtor, v2 = dtor body, v3 = attach settings, v4 = update,
// v5/v6 = queries).
class SLib_aux {
public:
    virtual void v0(long deleting);
    virtual void v1();
    virtual void v2();
    virtual void v3(SLib_aux* a);
    virtual void v4(void* a, void* b, float f1, float f2);
    virtual long v5(SLib_aux* a);
    virtual long v6();
    long type;                                   // +0x04
};

// Same vtable layout as SLib_aux, used for the three-argument v4 call (a, f1, f2).
class SLib_aux_m3 {
public:
    virtual void v0(long deleting);
    virtual void v1();
    virtual void v2();
    virtual void v3(void* a);
    virtual void v4(void* a, float f1, float f2);
};

// Smx data object: type +0x04, curve +0x20, n24 +0x24.
class SLib_smx {
public:
    MTH_tt_Curve* pt_GetMorphInCurveRq() const;
    float f_GetMorphInTimeRq() const;
    char p0[4];
    unsigned short type;                         // +0x04
    char p6[0x1A];
    MTH_tt_Curve* curve;                         // +0x20
    unsigned long n24;                           // +0x24
};

// Smx instance: smp pointer +0x0C, float +0x23C.
class SLib_smx_instance {
public:
    SLib_aux* po_GetAuxSettings(long k) const;
    char p0[0x0C];
    SLib_smx* smp;                               // +0x0C
    char p1[0x23C - 0x10];
    float f23c;                                  // +0x23C
};

class SLib_routing {
public:
    bool b_Create(SLib* s);
};

class SLib_group_obj {
public:
    virtual void g0();
    virtual void g1(SLib* s, long i);
    virtual void g2();
};

class SLib {
public:
    SLib_smx* po_GetGroupRouting() const;
    void CreateRouting();
    static long iGetiVolFromfVol(float x);
    char* pt_GetMicroOwner(long i);
    char* pt_GetMicroOrientation(long i);
    char* pt_GetMicroPosition(long i);

    char p0[0x9D0];
    float dt;                                    // +0x9D0 frame time
    char p1[0xA3C - 0x9D4];
    SLib_routing* mixer;                         // +0xA3C
    char p2[0xA54 - 0xA40];
    SLib_group_obj* grp[4];                      // +0xA54
};

class SLib_aux_slot {
public:
    // virtual slots 0..6 (vptr + 8 + 4*i)
    virtual void s0(long deleting);
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(long wet);
    virtual void s5(long x);
    virtual void s6(SLib_aux* a, SLib_aux* b, float f);

    bool b_Create(const SLib* s, long i);
    void Destroy();
    void PostRequest(SLib_smx_instance* inst);
    bool DelRequest(const SLib_smx_instance* smx);
    void BeforeApply();
    void Apply(const SLib* s);
    static void Job_Morphing(const SLib* s, SLib_aux_slot* self);
    static void Job_FadingOut(const SLib* s, SLib_aux_slot* self);
    static void Job_ChangeFx(const SLib* s, SLib_aux_slot* self);
    static void Job_FadingIn(const SLib* s, SLib_aux_slot* self);
    long i_GetWetVolume() const;
    void SetEngWetVolume(long v);
    void SetUserWetVolume(long v);

    long idx;                                    // +0x04
    unsigned long flags;                         // +0x08
    long engWet;                                 // +0x0C
    long userWet;                                // +0x10
    MTH_tt_Curve* curve;                         // +0x14
    float f18;                                   // +0x18
    float f1c;                                   // +0x1C
    float f20;                                   // +0x20
    float f24;                                   // +0x24
    SLib_aux* obj28;                             // +0x28
    SLib_aux* obj2c;                             // +0x2C
    unsigned long n30;                           // +0x30
    long k34;                                    // +0x34
    long counts[13];                             // +0x38
    float vol[13];                               // +0x6C
    SLib_smx* smx[13];                           // +0xA0
    SLib_aux* elem[13];                          // +0xD4
    void (*job)(const SLib* s, SLib_aux_slot* self);   // +0x108
};

extern "C" SLib_aux_slot* fn_801BB444(SLib_aux_slot* self, short flag);
extern "C" void fn_801BC4D4(SLib* s, long i, long a, long b, long c);
extern "C" void fn_801BC518(SLib* s, long i, const MTH_tt_Vector3* v);
extern "C" void fn_801BC55C(SLib* s, long i, const MTH_tt_Matrix44* m);

template <class T> void SLib_Clamp(T& v, T lo, T hi);
template <> void SLib_Clamp<long>(long& v, long lo, long hi);

void MTH_CurveDestroy(MTH_tt_Curve* c);
MTH_tt_Curve* MTH_pt_CurveDuplicate(const MTH_tt_Curve* c);
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float t);

// Constructor (vptr store, then the defaults). Returns this.
extern "C" SLib_aux_slot* fn_801BB39C(SLib_aux_slot* self) {
    *(void**)self = (void*)lbl_8044F180;
    self->idx = -1;
    self->flags = 0;
    self->engWet = -10000;
    self->userWet = -10000;
    self->curve = 0;
    self->f1c = 1.0f;
    self->f20 = 0.0f;
    self->f24 = 0.0f;
    self->job = fn_801BBF88;
    self->obj28 = 0;
    self->obj2c = 0;
    self->SetEngWetVolume(-10000);
    memset(self->smx, 0, 0x34);
    memset(self->elem, 0, 0x34);
    return self;
}

// Deleting destructor thunk: runs the body (vtable slot 2), then frees with the K3D heap when flag > 0.
extern "C" SLib_aux_slot* fn_801BB444(SLib_aux_slot* self, short flag) {
    if (self) {
        *(void* volatile*)self = (void*)lbl_8044F180;
        self->s2();
        if (flag > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

bool SLib_aux_slot::b_Create(const SLib* s, long i) {
    idx = i;
    for (long k = 0; k < 13; k++) {
        elem[k] = (SLib_aux*)fn_801B7AF0(k);
    }
    SLib_smx* g = s->po_GetGroupRouting();
    if (g && g->curve) {
        if (curve) {
            MTH_CurveDestroy(curve);
        }
        curve = MTH_pt_CurveDuplicate(g->curve);
    }
    return true;
}

// NONMATCHING: 95% target repeats a null test before each release call (extra beq); register use differs
void SLib_aux_slot::Destroy() {
    SetEngWetVolume(-10000);
    if (obj28) {
        obj28->v0(1);
    }
    SLib_aux* o = obj2c;
    obj28 = 0;
    flags |= 1;
    if (o) {
        o->v0(1);
    }
    obj2c = 0;
    if (curve) {
        MTH_CurveDestroy(curve);
    }
    curve = 0;
    for (long k = 0; k < 13; k++) {
        if (elem[k]) {
            elem[k]->v0(1);
        }
        elem[k] = 0;
    }
}

// NONMATCHING: 89.6% fabs/compare and the p->type test layout, stack slot of the local float and the call registers differ
void SLib_aux_slot::PostRequest(SLib_smx_instance* inst) {
    if (idx == -1) {
        return;
    }
    SLib_smx* p = inst->smp;
    if (p->type != 5) {
        p = 0;
    }
    if (__fabs(inst->f23c) <= 0.00001f) {
        return;
    }
    if (p->n24 > n30) {
        n30 = p->n24;
        SLib_aux* aux = inst->po_GetAuxSettings(idx);
        k34 = aux->type;
        float t = inst->f23c;
        SLib_Clamp<float>(t, 0.00001f, 1.0f);
        counts[aux->type] = 1;
        if (p->curve == 0) {
            p = 0;
        }
        this->smx[aux->type] = p;
        vol[aux->type] = t;
        elem[aux->type]->v3(aux);
    } else if (n30 == p->n24) {
        SLib_aux* aux = inst->po_GetAuxSettings(idx);
        float t = inst->f23c;
        SLib_Clamp<float>(t, 0.00001f, 1.0f);
        SLib_aux* e = elem[aux->type];
        if (counts[aux->type] == 1) {
            e->v4(e, aux, vol[aux->type], t);
        } else {
            e->v4(e, aux, 1.0f, t);
        }
        vol[aux->type] += t;
        counts[aux->type] += 1;
        smx[aux->type] = 0;
    }
}

// NONMATCHING: 12% target has only `lwz r0,4(r3); cmpwi r0,-1; blr` (the compare result is left in cr0 and r3 is
// never written), so the bool return of the source is not reproduced; the value is logically idx == -1.
bool SLib_aux_slot::DelRequest(const SLib_smx_instance* smx) {
    return idx == -1;
}

void SLib_aux_slot::BeforeApply() {
    if (idx == -1) {
        return;
    }
    n30 = 0;
    k34 = -1;
    memset(counts, 0, 0x34);
    memset(smx, 0, 0x34);
    memset(vol, 0, 0x34);
    for (unsigned long i = 0; i < 13; i++) {
        if (elem[i]) {
            elem[i]->v2();
        }
    }
}

// NONMATCHING: 81.5% block layout of the obj28 == 0 path and the flag/morph-time scheduling differ
void SLib_aux_slot::Apply(const SLib* s) {
    if (idx == -1) {
        return;
    }
    flags = 0;
    SLib_aux* a29 = 0;
    SLib_smx* a30 = 0;
    SLib_smx* grp = s->po_GetGroupRouting();
    if (k34 == -1) {
        if (grp) {
            a29 = *(SLib_aux**)((char*)grp + idx * 4 + 0x34);
        }
    } else {
        if ((unsigned long)counts[k34] > 1) {
            SLib_aux* o = elem[k34];
            o->v4(o, o, 0.0f, 1.0f / vol[k34]);
        }
        a30 = smx[k34];
        a29 = elem[k34];
    }

    if (a29) {
        if (obj28 == 0) {
            obj28 = (SLib_aux*)fn_801B7AF0(a29->type);
            obj28->v3(a29);
            job = Job_FadingIn;
            flags |= 7;
            if (a30 && a30->pt_GetMorphInCurveRq() != curve) {
                if (curve) {
                    MTH_CurveDestroy(curve);
                }
                curve = MTH_pt_CurveDuplicate(a30->pt_GetMorphInCurveRq());
                f18 = a30->f_GetMorphInTimeRq();
            } else if (grp && grp->pt_GetMorphInCurveRq() != curve) {
                if (curve) {
                    MTH_CurveDestroy(curve);
                }
                curve = MTH_pt_CurveDuplicate(grp->pt_GetMorphInCurveRq());
                f18 = grp->f_GetMorphInTimeRq();
            }
            if (f18 != 0.0f && curve) {
                f18 = *(float*)((char*)curve + 4) / f18;
            } else {
                f18 = 1.0f;
            }
            f1c = 0.0f;
            f20 = 0.0f;
            f24 = 0.0f;
        } else if (obj28->v5(a29) == 0 && (obj2c == 0 || obj2c->v5(a29) == 0)) {
            if (obj2c) {
                if (job == Job_Morphing) {
                    ((SLib_aux_m3*)obj28)->v4(obj28, 1.0f - f1c, f1c);
                } else {
                    obj28->v4(obj28, obj28, 0.0f, f1c);
                }
                flags |= 2;
                if (obj2c->type != a29->type) {
                    if (obj2c) {
                        obj2c->v0(1);
                    }
                    obj2c = 0;
                }
            }
            if (obj2c == 0) {
                obj2c = (SLib_aux*)fn_801B7AF0(a29->type);
            }
            obj2c->v3(a29);
            f24 = 0.0f;
            f1c = 0.0f;
            f20 = 1.0f;
            if (obj2c->type == obj28->type) {
                job = Job_Morphing;
            } else {
                job = Job_FadingOut;
            }
            if (a30 && a30->pt_GetMorphInCurveRq() != curve) {
                if (curve) {
                    MTH_CurveDestroy(curve);
                }
                curve = MTH_pt_CurveDuplicate(a30->pt_GetMorphInCurveRq());
                f18 = a30->f_GetMorphInTimeRq();
            } else if (grp && grp->pt_GetMorphInCurveRq() != curve) {
                if (curve) {
                    MTH_CurveDestroy(curve);
                }
                curve = MTH_pt_CurveDuplicate(grp->pt_GetMorphInCurveRq());
                f18 = grp->f_GetMorphInTimeRq();
            }
            if (f18 != 0.0f && curve) {
                f18 = *(float*)((char*)curve + 4) / f18;
            } else {
                f18 = 1.0f;
            }
        }
    }

    job(s, this);

    if (obj28 == 0) {
        SetUserWetVolume(-10000);
        SetEngWetVolume(-10000);
        if (flags & 4) {
            s4(i_GetWetVolume());
        }
    } else {
        long u;
        if (obj2c && job == Job_Morphing) {
            float t = f1c;
            long ra = obj2c->v6();
            long rb = obj28->v6();
            float fa = (float)ra;
            float fb = (float)rb;
            u = (long)(0.5f + (fb + t * (fa - fb)));
        } else {
            u = obj28->v6();
        }
        SetUserWetVolume(u);
        SetEngWetVolume(SLib::iGetiVolFromfVol(f20));
        if (flags & 4) {
            s4(i_GetWetVolume());
        }
        if (flags & 1) {
            s5(obj28->type);
        }
        if (flags & 2) {
            if (job == Job_Morphing) {
                s6(obj28, obj2c, f1c);
            } else {
                s6(obj28, obj28, 0.0f);
            }
        }
    }
}

extern "C" void fn_801BBF88(const SLib* s, SLib_aux_slot* self) {
}

// NONMATCHING: 97.7% float operand order (f0/f1) and constant registers differ
void SLib_aux_slot::Job_Morphing(const SLib* s, SLib_aux_slot* self) {
    if (self->curve) {
        self->f1c = MTH_f32_CurveInterpolate(self->curve, self->f24 * self->f18);
    } else {
        self->f1c = self->f1c + 0.1f;
    }
    self->f24 = self->f24 + s->dt;
    self->flags |= 2;
    if (self->f1c >= 1.0f) {
        self->f1c = 0.0f;
        if (self->obj28) {
            self->obj28->v0(1);
        }
        self->obj28 = self->obj2c;
        self->obj2c = 0;
        self->job = fn_801BBF88;
    }
}

void SLib_aux_slot::Job_FadingOut(const SLib* s, SLib_aux_slot* self) {
    if (self->curve) {
        self->f20 = 1.0f - MTH_f32_CurveInterpolate(self->curve, self->f24 * self->f18);
    } else {
        self->f20 = self->f20 - 0.1f;
    }
    self->f24 = self->f24 + s->dt;
    self->flags |= 4;
    if (self->f20 <= 0.0f) {
        self->f20 = 0.0f;
        self->f24 = 0.0f;
        self->job = Job_ChangeFx;
    }
}

// NONMATCHING: 95.4% the target stores the flags word before the obj2c reassignment
void SLib_aux_slot::Job_ChangeFx(const SLib* s, SLib_aux_slot* self) {
    self->flags |= 4;
    self->f20 = 0.0f;
    if (self->f24 < 0.0000001f) {
        if (self->obj28) {
            self->obj28->v0(1);
        }
        self->obj28 = self->obj2c;
        self->obj2c = 0;
        self->flags |= 1;
    } else {
        self->job = Job_FadingIn;
        self->f24 = 0.0f;
    }
    self->f24 = self->f24 + s->dt;
}

// NONMATCHING: 97.3% float operand registers (f2/f3) swapped against the target
void SLib_aux_slot::Job_FadingIn(const SLib* s, SLib_aux_slot* self) {
    if (self->curve) {
        self->f20 = MTH_f32_CurveInterpolate(self->curve, self->f24 * self->f18);
        self->f24 = self->f24 + s->dt;
    } else {
        self->f20 = self->f20 + 0.1f;
        self->f24 = self->f24 + s->dt;
    }
    self->flags |= 4;
    if (self->f20 >= 1.0f) {
        self->f20 = 1.0f;
        self->job = fn_801BBF88;
    }
}

long SLib_aux_slot::i_GetWetVolume() const {
    long v = engWet + userWet;
    SLib_Clamp<long>(v, -10000, 0);
    return v;
}

// NONMATCHING: 44% target is branchless (subf/srawi/and/andc/or for each clamp side); this ?: form emits branches.
template <> void SLib_Clamp<long>(long& v, long lo, long hi) {
    v = (v < lo) ? lo : v;
    v = (hi < v) ? hi : v;
}

void SLib_aux_slot::SetEngWetVolume(long v) {
    if (engWet == v) {
        return;
    }
    engWet = v;
    flags |= 4;
}

void SLib_aux_slot::SetUserWetVolume(long v) {
    SLib_Clamp<long>(v, -10000, 0);
    if (userWet != v) {
        userWet = v;
        flags |= 4;
    }
}

void SLib::CreateRouting() {
    if (mixer) {
        mixer->b_Create(this);
    }
    for (long i = 0; i < 4; i++) {
        if (grp[i]) {
            grp[i]->g2();
            grp[i]->g1(this, i);
        }
    }
}

SLib_smx* SLib::po_GetGroupRouting() const {
    if (mixer) {
        return *(SLib_smx**)((char*)mixer + 0x2648);
    }
    return 0;
}

char* SLib::pt_GetMicroOwner(long i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 0x10) {
        return 0;
    }
    return (char*)mixer + i * 0xEC + 0x1734;
}

char* SLib::pt_GetMicroOrientation(long i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 0x10) {
        return 0;
    }
    return (char*)mixer + i * 0xEC + 0x1728;
}

char* SLib::pt_GetMicroPosition(long i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 0x10) {
        return 0;
    }
    return (char*)mixer + i * 0xEC + 0x1774;
}

// NONMATCHING: 98.2% the target computes the record base into r8 (register allocation only)
extern "C" void fn_801BC4D4(SLib* s, long i, long a, long b, long c) {
    if (i < 0) {
        return;
    }
    if (i >= 0x10) {
        return;
    }
    char* rec = (char*)s->mixer + i * 0xEC;
    *(long*)(rec + 0x17D8) = a;
    if (b) {
        *(long*)(rec + 0x17E0) = b;
    }
    if (c) {
        *(long*)((char*)s->mixer + i * 0xEC + 0x17DC) = c;
    }
}

extern "C" void fn_801BC518(SLib* s, long i, const MTH_tt_Vector3* v) {
    if (i < 0) {
        return;
    }
    if (i >= 0x10) {
        return;
    }
    *(long*)((char*)s->mixer + i * 0xEC + 0x17E0) = 0;
    register const MTH_tt_Vector3* _s = v;
    register char* _d = (char*)s->mixer + i * 0xEC + 0x1780;
    asm {
        psq_l f1, 0x0(_s), 0, 0
        psq_l f0, 0x8(_s), 1, 0
        psq_st f1, 0x0(_d), 0, 0
        psq_st f0, 0x8(_d), 1, 0
    }
}

extern "C" void fn_801BC55C(SLib* s, long i, const MTH_tt_Matrix44* m) {
    if (i < 0) {
        return;
    }
    if (i >= 0x10) {
        return;
    }
    *(long*)((char*)s->mixer + i * 0xEC + 0x17DC) = 0;
    register const char* _s = (const char*)m;
    register char* _d = (char*)s->mixer + i * 0xEC + 0x178C;
    asm {
        psq_l f1, 0x0(_s), 0, 0
        psq_l f0, 0x8(_s), 0, 0
        psq_l f5, 0x10(_s), 0, 0
        psq_l f4, 0x18(_s), 0, 0
        psq_l f3, 0x20(_s), 0, 0
        psq_l f2, 0x28(_s), 0, 0
        psq_st f1, 0x0(_d), 0, 0
        psq_l f1, 0x30(_s), 0, 0
        psq_st f0, 0x8(_d), 0, 0
        psq_l f0, 0x38(_s), 0, 0
        psq_st f5, 0x10(_d), 0, 0
        psq_st f4, 0x18(_d), 0, 0
        psq_st f3, 0x20(_d), 0, 0
        psq_st f2, 0x28(_d), 0, 0
        psq_st f1, 0x30(_d), 0, 0
        psq_st f0, 0x38(_d), 0, 0
    }
}
