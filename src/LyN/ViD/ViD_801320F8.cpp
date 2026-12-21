// Engine: TRG skidmarks / profiler (tire marks, water trails). Object layout: TRG+0x244 = skid/profiler block
// (TRG_Skid_, real size 0x140+), 0x48-byte edit-profile points at +0xF4, 16-byte points at +0x134.
// Real names from the R4 hints: TRG::Skidmarks_* and TRG::Profiler_*.
#include "LyN/lyn.h"

// Vector copy with a compiler-allocated paired-single temporary (MTH_M_VecCopy pins f0, which keeps the
// compiler from using f0 elsewhere in the function).
#define TRG_M_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t; asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
// Same with a register pointer variable d used directly by the asm (not copied to a block-local pointer).
#define TRG_M_VecCopyTo(d, s) { register const MTH_tt_Vector3* _s = (s); register float _t; asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(d), 1, 0 } }
// *d = the vector at byte offset o0 of s (o8 = o0 + 8), both halves loaded before the stores; d and s are register
// pointer variables used directly.
#define TRG_M_VecCopyOff(d, s, o0, o8) { register float _b, _a; asm { psq_l _a, o0(s), 0, 0; psq_l _b, o8(s), 1, 0; psq_st _a, 0(d), 0, 0; psq_st _b, 8(d), 1, 0 } }

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);          // heap alloc
extern "C" void fn_800403C4(void* heap, void* p);                      // heap free
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);   // vector set
extern "C" void fn_8001594C(void* p);                                  // sub-object init (+0x1C)
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void fn_80134D0C(struct TRG* t);
extern "C" void* fn_8006D108(void* obj, long a, long b);

extern char lbl_804A807C[0x480];      // skidmark heap

struct MTH_tt_Vector4 { float x, y, z, w; };
void MTH_Vec4Set(MTH_tt_Vector4* v, float x, float y, float z, float w);

// Edit-profile point (stride 0x48, block at skid+0xF4).
struct TRG_ProfPt_ {
    char pad00[0x0c];
    MTH_tt_Vector3 v0c;     // 0x0C
    MTH_tt_Vector3 v18;     // 0x18
    MTH_tt_Vector3 v24;     // 0x24
    MTH_tt_Vector3 v30;     // 0x30
    float f3c;              // 0x3C
    long i40;               // 0x40
    long i44;               // 0x44
};

// Skid / profiler block at TRG+0x244. Offsets verified against the asm of this packet.
struct TRG_Skid_ {
    unsigned long u00;      // 0x00 mode (set by Profiler_Preset_Change)
    unsigned long u04;      // 0x04
    unsigned long u08;      // 0x08
    unsigned long u0c;      // 0x0C
    float f10;              // 0x10
    float f14;              // 0x14
    unsigned long u18;      // 0x18
    char pad1c[0x08];       // 0x1C (sub-object for fn_8001594C)
    float f24;              // 0x24 width (IFVGetf 0x14)
    union {
        float f28;          // 0x28 minimum link distance (IFVGetf 0x15)
        void* p28;          // 0x28 heap block of Preset_Change mode 2
        unsigned long u28;
    };
    float f2c;              // 0x2C
    MTH_tt_Vector3 v30;     // 0x30
    unsigned long u3c;      // 0x3C count / active flag
    float f40;              // 0x40
    char pad44[0x04];       // 0x44
    unsigned short s48;     // 0x48
    char pad4a[0x02];       // 0x4A
    MTH_tt_Vector3 v4c;     // 0x4C
    MTH_tt_Vector4 v58;     // 0x58
    unsigned long u68;      // 0x68
    unsigned long u6c;      // 0x6C
    unsigned long u70;      // 0x70
    void* p74;              // 0x74
    unsigned long u78;      // 0x78
    void* p7c;              // 0x7C
    unsigned long u80;      // 0x80
    unsigned long u84;      // 0x84
    void* p88;              // 0x88
    void* p8c;              // 0x8C
    unsigned long u90;      // 0x90 (ComputeMeshState)
    unsigned long u94;      // 0x94
    unsigned long u98;      // 0x98
    MTH_tt_Vector3 v9c;     // 0x9C
    MTH_tt_Vector3 va8;     // 0xA8
    MTH_tt_Vector3 vb4;     // 0xB4
    MTH_tt_Vector3 vc0;     // 0xC0
    unsigned long uCC;      // 0xCC current generator segment (Preset_WaterTrail)
    char padd0[0x08];       // 0xD0..0xD7
    unsigned long uD8;      // 0xD8
    unsigned long uDC;      // 0xDC (1 = edit profile needs creating)
    unsigned long uE0;      // 0xE0 base colour (ABGR)
    unsigned long uE4;      // 0xE4
    unsigned long uE8;      // 0xE8 edit point count
    unsigned long uEC;      // 0xEC second block count (16-byte records)
    unsigned long uF0;      // 0xF0
    TRG_ProfPt_* pF4;       // 0xF4 edit point block (0x48 stride)
    MTH_tt_Vector3 vF8;     // 0xF8
    MTH_tt_Vector3 v104;    // 0x104
    MTH_tt_Vector3 v110;    // 0x110
    MTH_tt_Vector3 v11c;    // 0x11C
    float f128;             // 0x128
    long i12c;              // 0x12C
    long i130;              // 0x130
    void* p134;             // 0x134 16-byte record block
    unsigned long u138;     // 0x138
    unsigned long u13c;     // 0x13C
};

struct TRG {
    char pad000[0x18];
    void* p18;              // 0x18
    char pad01c[0x204];
    void* p220;             // 0x220
    char pad224[0x20];
    TRG_Skid_* skid;        // 0x244
    void Skidmarks_IFVSetv(long id, MTH_tt_Vector3* v);
    MTH_tt_Vector3* Skidmarks_IFVGetv(long id);
    float Skidmarks_IFVGetf(long id);
    void Profiler_Destroy();
    void Profiler_Reinit();
    void Profiler_SetDefault();
    void Profiler_StartStop(unsigned long v);
    void Profiler_SetValidate();
    void Profiler_ComputeMeshState();
    void Profiler_Validate();
    void Profiler_SendtoGenerator();
    void Profiler_CopyVarsToEditProfils(unsigned long which);
    void Profiler_SetDefaultPoint(unsigned long first, unsigned long count);
    void Profiler_CreateEditProfil();
    void Profiler_Preset_Change(unsigned long mode);
    void Profiler_Preset_Reactor();
    void Profiler_Preset_Default();
    void Profiler_Preset_WaterFall();
    void Profiler_CreateLineProfil(unsigned long kind);
    void Profiler_CreateCircleProfil(unsigned long kind);
    void Profiler_UpdateMecanic(float dt);
    void Profiler_Update_With_XYT();
    void Profiler_Preset_WaterTrail();
    void Profiler_IFVSeti(long id, long v);
    void Profiler_IFVSetf(long id, float v);
    void Profiler_IFVSetv(long id, MTH_tt_Vector3* v);
};

// Float getter: 0x14 = f24, 0x15 = f28, otherwise 0.
float TRG::Skidmarks_IFVGetf(long id) {
    switch (id) {
    case 0x14: return skid->f24;
    case 0x15: return skid->f28;
    }
    return 0.0f;
}

// Vector setter: 0x14 = +0x5C, 0x15 = +0x68, 0x16 = +0x74 (paired-single copies).
void TRG::Skidmarks_IFVSetv(long id, MTH_tt_Vector3* v) {
    switch (id) {
    case 0x14: {
        MTH_tt_Vector3* d = (MTH_tt_Vector3*)((char*)skid + 0x5c);
        MTH_M_VecCopy(d, v);
        break;
    }
    case 0x15: {
        MTH_tt_Vector3* d = (MTH_tt_Vector3*)((char*)skid + 0x68);
        MTH_M_VecCopy(d, v);
        break;
    }
    case 0x16: {
        MTH_tt_Vector3* d = (MTH_tt_Vector3*)((char*)skid + 0x74);
        MTH_M_VecCopy(d, v);
        break;
    }
    }
}

// Vector getter: 0x14 = &+0x5C, 0x15 = &+0x68, 0x16 = &+0x74, otherwise 0.
MTH_tt_Vector3* TRG::Skidmarks_IFVGetv(long id) {
    switch (id) {
    case 0x14: return (MTH_tt_Vector3*)((char*)skid + 0x5c);
    case 0x15: return (MTH_tt_Vector3*)((char*)skid + 0x68);
    case 0x16: return (MTH_tt_Vector3*)((char*)skid + 0x74);
    }
    return 0;
}

void TRG::Profiler_Destroy() {
    if (skid != 0) {
        if (skid->p7c != 0) fn_800403C4(lbl_804A807C, skid->p7c);
        if (skid->p8c != 0) fn_800403C4(lbl_804A807C, skid->p8c);
        if (skid->p88 != 0) fn_800403C4(lbl_804A807C, skid->p88);
        if (skid->p74 != 0) fn_800403C4(lbl_804A807C, skid->p74);
        if (skid->p28 != 0) fn_800403C4(lbl_804A807C, skid->p28);
        skid->u3c = 0;
        skid->uDC = 1;
        fn_800403C4(lbl_804A807C, skid);
        skid = 0;
    }
}

void TRG::Profiler_Reinit() {
    p220 = skid;
    skid->u84 = 0;
    skid->uD8 = 1;
}

void TRG::Profiler_SetDefault() {
    skid->p7c = 0;
    skid->p8c = 0;
    skid->p88 = 0;
    skid->p74 = 0;
    skid->p28 = 0;
    skid->u3c = 0;
    skid->u70 = 0;
    skid->u78 = 0;
    skid->u80 = 0;
    skid->u84 = 0;
    skid->uD8 = 0;
    skid->p28 = 0;
    skid->uE4 = 0;
    skid->u04 = 0;
    skid->f14 = 1.0f;
    skid->u00 = 0;
    skid->s48 = 4;
    skid->u68 = 0;
    skid->u6c = 0;
    skid->f40 = 1.0f;
    skid->f2c = -95.0f;
    fn_80017540((MTH_tt_Vector3*)((char*)skid + 0xc0), 0.0f, 0.0f, 0.0f);
    fn_80017540((MTH_tt_Vector3*)((char*)skid + 0x9c), 1.0f, 0.0f, 0.0f);
    fn_80017540((MTH_tt_Vector3*)((char*)skid + 0xa8), 0.0f, 1.0f, 0.0f);
    fn_80017540((MTH_tt_Vector3*)((char*)skid + 0xb4), 0.0f, 0.0f, 1.0f);
    fn_80017540((MTH_tt_Vector3*)((char*)skid + 0x4c), 0.0f, 0.0f, 1.0f);
    MTH_Vec4Set((MTH_tt_Vector4*)((char*)skid + 0x58), 0.0f, 1.0f, 0.0f, 0.0f);
    skid->u08 = 0;
    skid->f10 = 1.0f;
    skid->u0c = 0;
    skid->u18 = 2;
    fn_8001594C((char*)skid + 0x1c);
    skid->uDC = 1;
    Profiler_CreateEditProfil();
}

// Vector4 set (paired-single pair in the original, returns nothing).
void MTH_Vec4Set(MTH_tt_Vector4* v, float x, float y, float z, float w) {
    register MTH_tt_Vector4* _v = v;
    asm {
        ps_merge00 f0, f1, f2
        ps_merge00 f1, f3, f4
        psq_st f0, 0(_v), 0, 0
        psq_st f1, 8(_v), 0, 0
    }
}

// Mechanic point of the profiler mesh (stride 0x3C, block at skid+0x8C): position, velocity, floor, flags.
struct TRG_MechPt_ {
    MTH_tt_Vector3 pos;     // 0x00
    MTH_tt_Vector3 vel;     // 0x0C
    char pad18[0x1c];
    long i34;               // 0x34 (bits 0xFC: decay counter, -2 per frame)
    float f38;              // 0x38 floor for pos.z (water / ground level)
};
extern "C" double fn_802B845C(double base, double exponent);      // pow
extern "C" void MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(
    MTH_tt_Vector3* o, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
extern "C" void MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(
    MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);

// NONMATCHING: 97.7% scheduling of the first pow() call's argument setup and the placement of the hoisted &sp8 (logic verified)
// Profiler_UpdateMecanic(dt): per-frame motion of the profiler mesh points. The three per-axis decay factors
// are pow(1 - v30.axis, dt * 60); gravity (skid+0x2C) is added to vel.z; the list at skid+0x88 says which
// records are live (non-zero entries walk the point block at skid+0x74 with 0x48 stride).
void TRG::Profiler_UpdateMecanic(float dt) {
    if (skid->u3c == 0) return;
    char* r31 = (char*)fn_8006D108(p18, 1, 1);
    float t = dt / 0.016666668f;
    MTH_tt_Vector3* spd;
    unsigned long* p = (unsigned long*)skid->p88;
    unsigned long* end = p + skid->u80;
    TRG_MechPt_* rec;
    float pw[3];
    pw[0] = (float)fn_802B845C((double)(1.0f - skid->v30.x), (double)t);
    pw[1] = (float)fn_802B845C((double)(1.0f - skid->v30.y), (double)t);
    pw[2] = (float)fn_802B845C((double)(1.0f - skid->v30.z), (double)t);
    rec = (TRG_MechPt_*)skid->p8c;
    MTH_tt_Vector3 sp8;
    spd = &sp8;
    for (; p < end; p++) {
        if (*p != 0) {
            TRG_MechPt_* recEnd;
            TRG_ProfPt_* pt;
            pt = (TRG_ProfPt_*)skid->p74;
            recEnd = rec + skid->u70;
            while (rec < recEnd) {
                if (skid->uE4 != 0) {
                    MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(
                        &sp8, (MTH_tt_Matrix44*)(r31 + 0x40), &pt->v30);
                } else {
                    TRG_M_VecCopyR(spd, &pt->v30);
                }
                rec->vel.z = skid->f2c * dt + rec->vel.z;
                MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(&rec->vel, &rec->vel, &sp8, dt);
                MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(&rec->pos, &rec->pos, &rec->vel, dt);
                if (rec->pos.z < rec->f38) rec->pos.z = rec->f38;
                rec->vel.x = rec->vel.x * pw[0];
                rec->vel.y = rec->vel.y * pw[1];
                rec->vel.z = rec->vel.z * pw[2];
                if ((rec->i34 & 0xFC) != 0) rec->i34 = rec->i34 - 2;
                rec++;
                pt++;
            }
        } else {
            rec += skid->u70;
        }
    }
}

void TRG::Profiler_ComputeMeshState() {
    if (skid->u3c == 0) return;
    unsigned long prev;
    unsigned long n = 0;
    unsigned long sum = 0;
    unsigned long* p = (unsigned long*)skid->p88;
    unsigned long* end = p + skid->u80;
    prev = end[-1];
    for (; p < end; p++) {
        if (*p != 0) {
            *p = (sum << 1) | 1;
            sum += skid->u70;
            if (prev != 0) n++;
        }
        prev = *p;
    }
    skid->u90 = n * skid->u78 * 2;
    skid->u94 = sum;
    skid->u98 = (skid->s48 + 1) * (skid->u78 * 2);
}

void TRG::Profiler_StartStop(unsigned long v) {
    if (skid->u3c == 0) return;
    ((unsigned long*)skid->p88)[skid->u84] = v;
    if (v != 0) return;
    skid->u84 = skid->u84 + 1;
    if (skid->u84 != skid->u80) return;
    skid->u84 = 0;
}

// Per-frame update of the profiler ribbon (called from the TRG update): advances the ring of record groups,
// jitters each record by its random amplitudes (point v00/v18/v1C/v20 and v0C/v24/v28/v2C, scaled by the
// skid+0x9C/0xA8/0xB4 axes), and rebuilds the per-segment normals when u68 is set.
struct TRG_Pair_ { unsigned long a; unsigned long b; char pad[8]; };
struct TRG_Vec3W_ { MTH_tt_Vector3 v; float w; };
float f32_RandInter(float lo, float hi);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void fn_800EC5CC(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float t);
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void MTH_Vec3NormalizeEqual__FP14MTH_tt_Vector3(MTH_tt_Vector3* v);
extern "C" void MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// p, pt and vp are register variables used directly by the paired-single copies (that decides their registers); the
// first read of skid->p88 goes through another type than the store below it, so the pointer is loaded twice.
void TRG::Profiler_Update_With_XYT() {
    register MTH_tt_Vector3* vp;
    unsigned long cur;
    unsigned long v;
    TRG_Skid_* s = skid;
    register char* p;
    register char* pt;
    char* end;
    TRG_Vec3W_ side[2];
    MTH_tt_Vector3 edge[2];                 // edge[1] is unused (the original frame keeps its slot)
    MTH_tt_Vector3 sp44;
    MTH_tt_Vector3 sp38;
    MTH_tt_Vector3 v2c;
    MTH_tt_Vector3 sp20;
    MTH_tt_Vector3 sp14;
    MTH_tt_Vector3 sp8;
    if (s->u3c == 0) return;
    cur = s->u84;
    v = (*(unsigned long**)&s->p88)[cur];
    if (v == 0) return;
    cur = cur + 1;
    if (cur == s->u80) cur = 0;
    ((unsigned long*)s->p88)[cur] = v;
    skid->u84 = cur;
    if (skid->uD8 != 0) {
        if (skid->u84 == 0) skid->u84 = skid->u80 - 1;
        else skid->u84 = skid->u84 - 1;
    }

    p = (char*)skid->p8c + skid->u84 * skid->u70 * 0x3c;
    pt = (char*)skid->p74;
    end = p + skid->u70 * 0x3c;
    for (; p < end; p += 0x3c, pt += 0x48) {
        vp = &v2c;
        TRG_M_VecCopyTo(p, &skid->vc0);
        TRG_M_VecCopyOff(vp, pt, 0x0, 0x8);
        v2c.x = *(float*)(pt + 0x18) * f32_RandInter(0.0f, 1.0f) + v2c.x;
        v2c.y = *(float*)(pt + 0x1c) * f32_RandInter(0.0f, 1.0f) + v2c.y;
        v2c.z = *(float*)(pt + 0x20) * f32_RandInter(0.0f, 1.0f) + v2c.z;
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)p, (MTH_tt_Vector3*)p, &skid->v9c, v2c.x);
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)p, (MTH_tt_Vector3*)p, &skid->va8, v2c.y);
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)p, (MTH_tt_Vector3*)p, &skid->vb4, v2c.z);
        fn_8001594C(p + 0xc);
        TRG_M_VecCopyOff(vp, pt, 0xc, 0x14);
        v2c.x = *(float*)(pt + 0x24) * f32_RandInter(0.0f, 1.0f) + v2c.x;
        v2c.y = *(float*)(pt + 0x28) * f32_RandInter(0.0f, 1.0f) + v2c.y;
        v2c.z = *(float*)(pt + 0x2c) * f32_RandInter(0.0f, 1.0f) + v2c.z;
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)(p + 0xc), (MTH_tt_Vector3*)(p + 0xc), &skid->v9c, v2c.x);
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)(p + 0xc), (MTH_tt_Vector3*)(p + 0xc), &skid->va8, v2c.y);
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)(p + 0xc), (MTH_tt_Vector3*)(p + 0xc), &skid->vb4, v2c.z);
        if (skid->u68 == 0) {
            TRG_M_VecCopyR((MTH_tt_Vector3*)(p + 0x18), &skid->v4c);
            {
                register const float* _s4 = (const float*)&skid->v58;
                register float* _d4 = (float*)(p + 0x24);
                register float _b, _a;
                asm {
                    psq_l _b, 8(_s4), 0, 0
                    psq_l _a, 0(_s4), 0, 0
                    psq_st _a, 0(_d4), 0, 0
                    psq_st _b, 8(_d4), 0, 0
                }
            }
        }
        *(unsigned long*)(p + 0x34) = *(unsigned long*)(pt + 0x40) & 0xffffffe0;
        *(float*)(p + 0x38) = *(float*)(pt + 0x3c);
    }

    skid->uD8 = 0;
    if (skid->u84 != 0 && ((unsigned long*)skid->p88)[skid->u84 - 1] != 0) {
        unsigned long n;
        char* gp;
        p = (char*)skid->p8c + skid->u84 * skid->u70 * 0x3c;
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp20, (MTH_tt_Vector3*)p, (MTH_tt_Vector3*)(p + (skid->u70 - 1) * 0x3c));
        if (skid->u84 == 0) {
            n = skid->u70;
            gp = (char*)skid->p8c + (skid->u80 - 1) * (n * 0x3c);
        } else {
            n = skid->u70;
            gp = (char*)skid->p8c + (skid->u84 - 1) * (n * 0x3c);
        }
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp14, (MTH_tt_Vector3*)gp, (MTH_tt_Vector3*)(gp + (n - 1) * 0x3c));
        fn_80010CE0(&sp8, &sp20, &sp14);
        float len = 0.5f * PSVECMag(&sp8);
        if (len < skid->f40) {
            skid->uD8 = 1;
        } else {
            unsigned long g = skid->u84;
            long k = 8;
            do {
                g = (g >= skid->u80 - 1) ? 0 : g + 1;
                p = (char*)skid->p8c + g * skid->u70 * 0x3c;
                end = p + skid->u70 * 0x3c;
                for (; p < end; p += 0x3c) {
                    unsigned long f = *(unsigned long*)(p + 0x34);
                    if ((f & 0xe0) != 0) *(unsigned long*)(p + 0x34) = f - 0x20;
                }
            } while (k-- != 0);
        }
    }
    {
        unsigned long nx = skid->u84 + 1;
        if (nx == skid->u80) nx = 0;
        ((unsigned long*)skid->p88)[nx] = 0;
    }

    if (skid->u68 != 0) {
        unsigned long j;
        TRG_Pair_* pr;
        char* base;
        unsigned long* ap;
        unsigned long* apEnd;
        unsigned long i;
        TRG_Pair_* prs;
        ap = (unsigned long*)skid->p88;
        apEnd = ap + skid->u80;
        base = (char*)skid->p8c;
        prs = (TRG_Pair_*)skid->p7c;
        j = 0;
        for (; ap < apEnd; j++, ap++, base += skid->u70 * 0x3c) {
            if (*ap != 0) {
                for (i = 0; i < skid->u78; i++) {
                    if (((unsigned long*)skid->p88)[j + 1] != 0 && j < skid->u70 - 1) {
                        pr = &prs[i];
                        fn_80010CE0((MTH_tt_Vector3*)&side[0], (MTH_tt_Vector3*)(base + pr->a * 0x3c), (MTH_tt_Vector3*)(base + (skid->u70 + pr->a) * 0x3c));
                        fn_80010CE0((MTH_tt_Vector3*)&side[1], (MTH_tt_Vector3*)(base + pr->b * 0x3c), (MTH_tt_Vector3*)(base + (skid->u70 + pr->b) * 0x3c));
                    } else {
                        pr = &prs[i];
                        fn_80010CE0((MTH_tt_Vector3*)&side[0], (MTH_tt_Vector3*)(base + (pr->a - skid->u70) * 0x3c), (MTH_tt_Vector3*)(base + pr->a * 0x3c));
                        fn_80010CE0((MTH_tt_Vector3*)&side[1], (MTH_tt_Vector3*)(base + (pr->b - skid->u70) * 0x3c), (MTH_tt_Vector3*)(base + pr->b * 0x3c));
                    }
                    fn_80010CE0(&edge[0], (MTH_tt_Vector3*)(base + pr->b * 0x3c), (MTH_tt_Vector3*)(base + pr->a * 0x3c));
                    MTH_Vec3NormalizeEqual__FP14MTH_tt_Vector3(&edge[0]);
                    MTH_Vec3NormalizeEqual__FP14MTH_tt_Vector3(&side[0].v);
                    MTH_Vec3NormalizeEqual__FP14MTH_tt_Vector3(&side[1].v);
                    side[0].w = 0.0f;
                    side[1].w = 0.0f;
                    MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp38, &edge[0], &side[0].v);
                    MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp44, &edge[0], &side[1].v);
                    fn_800EC5CC((MTH_tt_Vector3*)(base + pr->a * 0x3c + 0x18), (MTH_tt_Vector3*)(base + pr->a * 0x3c + 0x18), &sp38, 0.5f);
                    fn_800EC5CC((MTH_tt_Vector3*)(base + pr->b * 0x3c + 0x18), (MTH_tt_Vector3*)(base + pr->b * 0x3c + 0x18), &sp44, 0.5f);
                    MTH_Vec3NormalizeEqual__FP14MTH_tt_Vector3((MTH_tt_Vector3*)(base + pr->a * 0x3c + 0x18));
                    MTH_Vec3NormalizeEqual__FP14MTH_tt_Vector3((MTH_tt_Vector3*)(base + pr->b * 0x3c + 0x18));
                }
            }
        }
    }
}

void TRG::Profiler_Preset_Change(unsigned long mode) {
    if (skid->p28 != 0) {
        fn_800403C4(lbl_804A807C, skid->p28);
        skid->p28 = 0;
    }
    skid->u138 = 1;
    switch (mode) {
    case 2:
        skid->p28 = fn_8001CBD8(lbl_804A807C, 0x54);
        break;
    case 3:
        fn_80134D0C(this);
        break;
    case 1:
        Profiler_Preset_Reactor();
        break;
    case 4:
        Profiler_Preset_Default();
        break;
    case 5:
        Profiler_Preset_WaterFall();
        break;
    }
    skid->u00 = mode;
}

void TRG::Profiler_SetValidate() {
    skid->u3c = 0;
    skid->u70 = skid->uE8;
    skid->u78 = skid->uEC;
    skid->u80 = skid->uF0;
    Profiler_Validate();
}

void TRG::Profiler_SendtoGenerator() {
    if (skid->u3c != 0) {
        Profiler_StartStop(skid->u13c);
        memcpy(skid->p74, skid->pF4, skid->uE8 * 0x48);
        memcpy(skid->p7c, skid->p134, skid->uEC << 4);
    }
}

void TRG::Profiler_CopyVarsToEditProfils(unsigned long which) {
    unsigned long i;
    for (i = 0; i < skid->uE8; i++) {
        if (which <= 1) {
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&skid->pF4[i].v0c, &skid->vF8);
        }
        if (which == 0 || which == 2) {
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&skid->pF4[i].v18, &skid->v104);
        }
        if (which == 0 || which == 3) {
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&skid->pF4[i].v24, &skid->v110);
        }
        if (which == 0 || which == 4) {
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&skid->pF4[i].v30, &skid->v11c);
        }
        if (which == 0 || which == 5) {
            skid->pF4[i].f3c = skid->f128;
        }
        if (which == 0 || which == 6) {
            skid->pF4[i].i40 = skid->i12c;
        }
        if (which == 0 || which == 7) {
            skid->pF4[i].i44 = skid->i130;
        }
    }
    Profiler_SendtoGenerator();
}

// NONMATCHING: 98.9% register allocation (the kind parameter gets r25 instead of r31; logic verified)
// Ring of profiler points (16-byte records at skid+0x134): index, next index, and the ring's running parameter.
struct TRG_Ring_ { long a; long b; float c; float d; };
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(
    MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void OptCosSin_0_2pi(float angle, float* c, float* s);

// Profiler_CreateCircleProfil(kind): n = max(u18, 4) points on a circle of radius skid+0x14, appended to the
// edit profile when kind != 0 (the old points are kept in temporaries and copied back after the rebuild).
void TRG::Profiler_CreateCircleProfil(unsigned long kind) {
    char* oldPts = 0;
    char* oldRec = 0;
    unsigned long n = 4;
    if (skid->u18 > 4) n = skid->u18;
    unsigned long oldN = skid->uE8;
    unsigned long oldRing = skid->uEC;
    unsigned long nRing;
    if (kind != 0 && oldN != 0) {
        skid->uE8 = oldN + n;
        nRing = n;
        skid->uEC = skid->uEC + n;
        oldPts = (char*)fn_8001CBD8(lbl_804A807C, oldN * 0x48);
        oldRec = (char*)fn_8001CBD8(lbl_804A807C, oldRing << 4);
        memcpy(oldPts, skid->pF4, oldN * 0x48);
        memcpy(oldRec, skid->p134, oldRing << 4);
    } else {
        skid->uE8 = n;
        oldN = 0;
        oldRing = 0;
        nRing = skid->uE8;
        skid->uEC = nRing;
    }
    Profiler_CreateEditProfil();
    if (kind != 0 && oldN != 0) {
        memcpy(skid->pF4, oldPts, oldN * 0x48);
        memcpy(skid->p134, oldRec, oldRing << 4);
        fn_800403C4(lbl_804A807C, oldPts);
        fn_800403C4(lbl_804A807C, oldRec);
    }

    char* mat = (char*)fn_8006D108(p18, 1, 1);
    MTH_tt_Vector3 vBase;
    MTH_tt_Vector3 vOff;
    float cosv;
    float sinv;
    if (skid->uE4 != 0) {
        TRG_M_VecCopyR(&vBase, (MTH_tt_Vector3*)((char*)skid + 0x1c));
    } else {
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(
            &vBase, (MTH_tt_Vector3*)((char*)skid + 0x1c), (MTH_tt_Vector3*)(mat + 0x80));
    }

    float f30 = 0.0f;
    float f29 = (6.2831855f * (float)(n - 1)) / (float)n;
    for (unsigned long i = 0; i < n; i++) {
        float ang = f30 + ((float)i * f29) / (float)(n - 1);
        switch (skid->u08) {
        case 0:
        case 3:
            vOff.x = 0.0f;
            OptCosSin_0_2pi(ang, &cosv, &sinv);
            vOff.y = skid->f14 * sinv;
            vOff.z = skid->f14 * cosv;
            break;
        case 1:
        case 4:
            OptCosSin_0_2pi(ang, &cosv, &sinv);
            vOff.x = skid->f14 * sinv;
            vOff.y = 0.0f;
            vOff.z = skid->f14 * cosv;
            break;
        case 2:
        case 5:
            OptCosSin_0_2pi(ang, &cosv, &sinv);
            vOff.x = skid->f14 * cosv;
            vOff.y = skid->f14 * sinv;
            vOff.z = 0.0f;
            break;
        }
        if ((unsigned long)(skid->u08 - 3) <= 2) {
            MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(
                &vOff, (MTH_tt_Matrix44*)(mat + 0x40), &vOff);
        }
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&vOff, &vOff, &vBase);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)((char*)skid->pF4 + (i + oldN) * 0x48), &vOff);
    }

    float acc = 0.0f;
    float step = 1.0f / (float)nRing;
    unsigned long ringOff = oldRing << 4;
    for (unsigned long j = 0; j < nRing; j++) {
        float nxt = acc + step;
        ((TRG_Ring_*)((char*)skid->p134 + ringOff + j * 16))->a = (long)(j + oldN);
        ((TRG_Ring_*)((char*)skid->p134 + ringOff + j * 16))->b = (long)(j + oldN + 1);
        ((TRG_Ring_*)((char*)skid->p134 + ringOff + j * 16))->c = acc;
        ((TRG_Ring_*)((char*)skid->p134 + ringOff + j * 16))->d = nxt;
        acc += step;
    }
    ((TRG_Ring_*)((char*)skid->p134 + (nRing + oldRing - 1) * 16))->b = (long)oldN;
    Profiler_SetValidate();
    Profiler_SendtoGenerator();
}

// OptCosSin_0_2pi(angle, cos_out, sin_out): sin/cos on [0, 2*pi), paired-single minimax polynomials.
// Hand-written paired-single assembly in the original (no compiler prologue, fixed registers), so it is a
// whole-function asm here. The math (a = angle folded to [0, pi/2] by quadrant):
//   x2 = a*a; sin = a * (1 - lo.x*x2 + hi.x*x2*x2); cos = 1 - lo.y*x2 + hi.y*x2*x2;
//   with the sign of (sin, cos) = (+,+) for x <= pi/2, (+,-) for x <= pi, (-,-) for x <= 3pi/2, (-,+) above.
// Quadrant fold onto [0, pi/2]: sin x = x * (1 - 0.16605 x^2 + 0.00761 x^4), cos x = 1 - 0.4967 x^2 + 0.03705 x^4.
static const float sOCS_PiPair[2] = {3.1415927f, 1.5707964f};   // (pi, pi/2)
static const float sOCS_Hi[2] = {0.00761f, 0.03705f};
static const float sOCS_Lo[2] = {0.16605f, 0.4967f};
static const float sOCS_Sgn1[2] = {1.0f, -1.0f};               // pi/2 < x <= pi
static const float sOCS_Sgn2[2] = {-1.0f, 1.0f};               // 3pi/2 < x
static const float sOCS_Pi = 3.1415927f;
static const float sOCS_HalfPi = 1.5707964f;
static const float sOCS_3HalfPi = 4.712389f;
static const float sOCS_MOne = -1.0f;
static const float sOCS_One = 1.0f;

#ifndef RS2_NATIVE
asm void OptCosSin_0_2pi(float angle, float* c, float* s) {
    nofralloc
    la r5, sOCS_PiPair
    ps_merge00 f0, f1, f1
    psq_l f1, 0(r5), 0, 0
    la r6, sOCS_Hi
    la r5, sOCS_Lo
    psq_l f4, 0(r6), 0, 0
    ps_cmpu0 cr0, f0, f1
    psq_l f3, 0(r5), 0, 0
    lfs f2, sOCS_One
    bgt gt_pi
    ps_cmpu1 cr1, f0, f1
    bgt cr1, gt_halfpi
    ps_mul f1, f0, f0
    ps_msub f4, f4, f1, f3
    ps_madd f1, f4, f1, f2
    ps_mul f4, f1, f0
    ps_merge01 f4, f4, f1
    b done
gt_halfpi:
    lfs f1, sOCS_HalfPi
    la r7, sOCS_Sgn1
    ps_sub f0, f0, f1
    ps_sub f0, f1, f0
    ps_mul f1, f0, f0
    ps_msub f4, f4, f1, f3
    psq_l f3, 0(r7), 0, 0
    ps_madd f1, f4, f1, f2
    ps_mul f4, f1, f0
    ps_merge01 f4, f4, f1
    ps_mul f4, f4, f3
    b done
gt_pi:
    lfs f1, sOCS_3HalfPi
    ps_cmpu0 cr0, f0, f1
    bgt gt_3halfpi
    lfs f1, sOCS_Pi
    ps_sub f0, f0, f1
    ps_mul f1, f0, f0
    ps_msub f4, f4, f1, f3
    lfs f3, sOCS_MOne
    ps_madd f1, f4, f1, f2
    ps_mul f4, f1, f0
    ps_merge01 f4, f4, f1
    ps_mul f4, f4, f3
    b done
gt_3halfpi:
    ps_sub f0, f0, f1
    lfs f1, sOCS_HalfPi
    la r7, sOCS_Sgn2
    ps_sub f0, f1, f0
    ps_mul f1, f0, f0
    ps_msub f4, f4, f1, f3
    psq_l f3, 0(r7), 0, 0
    ps_madd f1, f4, f1, f2
    ps_mul f4, f1, f0
    ps_merge01 f4, f4, f1
    ps_mul f4, f4, f3
done:
    ps_merge10 f0, f4, f4
    psq_st f4, 0(r4), 1, 0
    psq_st f0, 0(r3), 1, 0
    blr
}
#endif
#ifdef RS2_NATIVE
// Native build. Checked against an interpretation of the original instructions on [0, 2pi]: bit-identical with fused
// multiply-add, at most 1.2e-7 off without it. Error to the true sine / cosine: 1.2e-3
// (short polynomials), so sinf / cosf would give slightly different positions.
void OptCosSin_0_2pi(float angle, float* c, float* s) {
    float a, signS, signC;
    if (angle > sOCS_Pi) {
        signS = -1.0f;
        if (angle > sOCS_3HalfPi) {
            a = sOCS_HalfPi - (angle - sOCS_3HalfPi);
            signC = 1.0f;
        } else {
            a = angle - sOCS_Pi;
            signC = -1.0f;
        }
    } else {
        signS = 1.0f;
        if (angle > sOCS_HalfPi) {
            a = sOCS_HalfPi - (angle - sOCS_HalfPi);
            signC = -1.0f;
        } else {
            a = angle;
            signC = 1.0f;
        }
    }
    float x2 = a * a;
    float ps = sOCS_Hi[0] * x2 - sOCS_Lo[0];
    float pc = sOCS_Hi[1] * x2 - sOCS_Lo[1];
    ps = ps * x2 + 1.0f;
    pc = pc * x2 + 1.0f;
    *s = ps * a * signS;
    *c = pc * signC;
}
#endif

extern "C" void fn_80015FD4(MTH_tt_Vector3* d, const MTH_tt_Vector3* s, float k);     // d = s * k
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // d = a - b

// NONMATCHING: 98.3% register allocation (the oldN*0x48 temporary and the kind parameter get other saved registers; logic verified)
// Profiler_CreateLineProfil(kind): a straight profile of u18 points along the mode direction (skid+0x2C
// or the matrix rows at +0x40/+0x50/+0x60), spaced by skid+0x10 * index and centred by skid+0x10 * uEC / 2.
// The point records are appended to the edit profile when kind != 0, as in CreateCircleProfil.
void TRG::Profiler_CreateLineProfil(unsigned long kind) {
    unsigned long oldN = skid->uE8;
    unsigned long oldRing = skid->uEC;
    char* tmpRec = 0;
    char* tmpPts = 0;
    unsigned long dRing;
    if (kind != 0 && oldN != 0) {
        unsigned long nn = 2;
        if (skid->u18 > 2) nn = skid->u18;
        skid->uE8 = skid->uE8 + nn;
        dRing = skid->u18 - 1;
        skid->uEC = skid->uEC + dRing;
        tmpPts = (char*)fn_8001CBD8(lbl_804A807C, oldN * 0x48);
        tmpRec = (char*)fn_8001CBD8(lbl_804A807C, oldRing << 4);
        memcpy(tmpPts, skid->pF4, oldN * 0x48);
        memcpy(tmpRec, skid->p134, oldRing << 4);
    } else {
        unsigned long nn = 2;
        oldN = 0;
        oldRing = 0;
        if (skid->u18 > 2) nn = skid->u18;
        skid->uE8 = nn;
        dRing = skid->uE8 - 1;
        skid->uEC = dRing;
    }
    Profiler_CreateEditProfil();
    if (kind != 0 && oldN != 0) {
        memcpy(skid->pF4, tmpPts, oldN * 0x48);
        memcpy(skid->p134, tmpRec, oldRing << 4);
        fn_800403C4(lbl_804A807C, tmpPts);
        fn_800403C4(lbl_804A807C, tmpRec);
    }

    char* mat = (char*)fn_8006D108(p18, 1, 1);
    MTH_tt_Vector3 vDir;
    MTH_tt_Vector3 vScaled;
    MTH_tt_Vector3 vBase;
    MTH_tt_Vector3 vPt;
    switch (skid->u08) {
    case 0:
        fn_80017540(&vDir, 1.0f, 0.0f, 0.0f);
        break;
    case 1:
        fn_80017540(&vDir, 0.0f, 1.0f, 0.0f);
        break;
    case 2:
        fn_80017540(&vDir, 0.0f, 0.0f, 1.0f);
        break;
    case 3:
        TRG_M_VecCopyR(&vDir, (MTH_tt_Vector3*)(mat + 0x40));
        break;
    case 4:
        TRG_M_VecCopyR(&vDir, (MTH_tt_Vector3*)(mat + 0x50));
        break;
    case 5:
        TRG_M_VecCopyR(&vDir, (MTH_tt_Vector3*)(mat + 0x60));
        break;
    }

    fn_80015FD4(&vScaled, &vDir, skid->u04 != 0 ? 0.5f * (skid->f10 * (float)skid->uEC) : 0.0f);
    if (skid->uE4 != 0) {
        TRG_M_VecCopyR(&vBase, (MTH_tt_Vector3*)((char*)skid + 0x1c));
    } else {
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(
            &vBase, (MTH_tt_Vector3*)((char*)skid + 0x1c), (MTH_tt_Vector3*)(mat + 0x80));
    }
    fn_80010CE0(&vBase, &vBase, &vScaled);

    for (unsigned long i = 0; i < skid->u18; i++) {
        fn_80015FD4(&vScaled, &vDir, (float)i * skid->f10);
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&vPt, &vBase, &vScaled);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)((char*)skid->pF4 + (i + oldN) * 0x48), &vPt);
    }

    float acc = 0.0f;
    float step = 1.0f / (float)dRing;
    unsigned long ringOff = oldRing << 4;
    for (unsigned long j = 0; j < dRing; j++) {
        ((TRG_Ring_*)((char*)skid->p134 + ringOff + j * 16))->a = (long)(j + oldN);
        ((TRG_Ring_*)((char*)skid->p134 + ringOff + j * 16))->b = (long)(j + oldN + 1);
        ((TRG_Ring_*)((char*)skid->p134 + ringOff + j * 16))->c = acc;
        ((TRG_Ring_*)((char*)skid->p134 + ringOff + j * 16))->d = acc + step;
        acc += step;
    }

    switch (skid->u08) {
    case 0:
        fn_80017540((MTH_tt_Vector3*)((char*)skid + 0x4c), 0.0f, 1.0f, 0.0f);
        MTH_Vec4Set((MTH_tt_Vector4*)((char*)skid + 0x58), 0.0f, 0.0f, -1.0f, 0.0f);
        break;
    case 1:
    case 4:
        fn_80017540((MTH_tt_Vector3*)((char*)skid + 0x4c), 1.0f, 0.0f, 0.0f);
        MTH_Vec4Set((MTH_tt_Vector4*)((char*)skid + 0x58), 0.0f, 0.0f, -1.0f, 0.0f);
        break;
    case 2:
    case 5:
        fn_80017540((MTH_tt_Vector3*)((char*)skid + 0x4c), 1.0f, 0.0f, 0.0f);
        MTH_Vec4Set((MTH_tt_Vector4*)((char*)skid + 0x58), 0.0f, 0.0f, -1.0f, 0.0f);
        break;
    }
    Profiler_SetValidate();
    Profiler_SendtoGenerator();
}

void TRG::Profiler_CreateEditProfil() {
    if (skid->pF4 != 0) fn_800403C4(lbl_804A807C, skid->pF4);
    skid->pF4 = (TRG_ProfPt_*)fn_8001CBD8(lbl_804A807C, skid->uE8 * 0x48);
    if (skid->p134 != 0) fn_800403C4(lbl_804A807C, skid->p134);
    skid->p134 = fn_8001CBD8(lbl_804A807C, skid->uEC << 4);
    Profiler_SetDefaultPoint(0, skid->uE8);
    if (skid->uDC != 0) {
        skid->uE8 = 0;
        skid->uEC = 0;
        skid->uF0 = 10;
        fn_80017540(&skid->vF8, -0.0f, 0.0f, 0.0f);
        fn_80017540(&skid->v104, 0.0f, 0.0f, 0.0f);
        fn_80017540(&skid->v110, 0.0f, 0.0f, 0.0f);
        fn_80017540(&skid->v11c, 0.0f, 0.0f, 0.0f);
        skid->f128 = -1000.0f;
        skid->i12c = -1;
        skid->i130 = -1;
        skid->u13c = 1;
        skid->uDC = 0;
    }
}

void TRG::Profiler_SetDefaultPoint(unsigned long first, unsigned long count) {
    if (count > skid->uE8) return;
    MTH_tt_Vector3 b;
    MTH_tt_Vector3 c;
    MTH_tt_Vector3 a;
    fn_80017540(&a, -0.0f, 0.0f, 0.0f);
    fn_80017540(&b, 0.0f, 0.0f, 0.0f);
    fn_80017540(&c, 0.0f, 0.0f, 0.0f);
    unsigned long i;
    for (i = first; i < count; i++) {
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&skid->pF4[i].v0c, &a);
        skid->pF4[i].i40 = -1;
        skid->pF4[i].i44 = -1;
        skid->pF4[i].f3c = -1000.0f;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&skid->pF4[i].v24, &b);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&skid->pF4[i].v18, &c);
    }
}

// Water-trail parameters (skid+0x28, 0x54 bytes, allocated by Profiler_Preset_Change mode 2).
struct TRG_WaterTrail_ {
    MTH_tt_Vector3 dir;     // 0x00 trail direction (compared with the up axis)
    MTH_tt_Vector3 side;    // 0x0C (z < 0: fade the outer heights)
    MTH_tt_Vector3 water;   // 0x18 water plane point (z = water level)
    float wA;               // 0x24 outer width, side A
    float wB;               // 0x28 outer width, side B
    float hA;               // 0x2C outer height, side A
    float hB;               // 0x30 outer height, side B
    float speed;            // 0x34 (copied to lbl_8054D188)
    float split;            // 0x38 share of the 0x6C (end) point against the 0x65 (start) point
    float w0;               // 0x3C inner width
    float w1;               // 0x40 middle width
    float w2;               // 0x44 centre width
    float lift0;            // 0x48 vertical offset (summed with lift1)
    float lift1;            // 0x4C
    long useMatrix;         // 0x50 non-zero: basis from the owner matrix
};
extern float lbl_8054D188;   // current water-trail speed (initial 200)
extern float lbl_8054DBB8;   // frame time
extern "C" float fn_80038438(float x);   // cos
extern "C" float fn_80016250(float x);   // fabsf
float f32_Limit(float v, float lo, float hi);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
unsigned long ABGR_u32_Interpol2Colors(unsigned long a, unsigned long b, float t);

// NONMATCHING: 98.5% float register allocation (cos10/cos30 temporaries, lift/height registers off by one); logic verified, same size
// Profiler_Preset_WaterTrail(): builds (once, when u138 is set) a 6-point / 5-segment profile and then, each
// frame, shapes the wake of an object moving on water: speed ratio (speed / 120) widens it, the height above
// the water plane fades it out, turning (dot of the side axis with the owner X row) widens one side.
// Stops the generator when the trail direction is more than ~10 degrees from vertical.
void TRG::Profiler_Preset_WaterTrail() {
    MTH_tt_Vector3 p;
    MTH_tt_Vector3 grav;
    MTH_tt_Vector3 up;
    MTH_tt_Vector3 xaxis;
    MTH_tt_Vector3 vx;
    MTH_tt_Vector3 vneg;
    MTH_tt_Vector3 vy;
    MTH_tt_Vector3 vz;
    MTH_tt_Vector3 pos;
    MTH_tt_Vector3 rel;
    MTH_tt_Vector3 proj;
    float wA, wB;
    float a;
    float half;
    float w0, w1, w2;
    float y;
    float speed;
    float blend;
    float d;
    float lift0, lift1;
    float hA, hB;
    float alphaA, alphaB;
    float k;
    float cos10, cos30;
    float b;
    float dz;
    float h;
    float rmin;
    float v;
    float zA, zB;
    float sh;
    long stop;
    long useMatrix;
    char* mat;
    TRG_WaterTrail_* t;
    unsigned long base, colA, colB;

    a = 1.0f;
    half = 0.5f;
    b = 1.0f;
    cos10 = fn_80038438(10.0f);
    cos30 = fn_80038438(30.0f);
    blend = 0.0f;
    t = (TRG_WaterTrail_*)skid->p28;
    if (t == 0) return;
    useMatrix = t->useMatrix;
    fn_80017540(&grav, 0.0f, 0.0f, -1.0f);
    mat = (char*)fn_8006D108(p18, 1, 1);
    TRG_M_VecCopyR(&pos, (MTH_tt_Vector3*)(mat + 0x80));
    h = pos.z;
    fn_80017540(&up, 0.0f, 0.0f, 1.0f);
    fn_80017540(&xaxis, 1.0f, 0.0f, 0.0f);
    if (skid->u138 != 0) {
        skid->uE8 = 6;
        skid->uEC = 5;
        skid->uF0 = 0x1e;
        Profiler_CreateEditProfil();
        ((TRG_Ring_*)skid->p134)[0].a = 0;
        ((TRG_Ring_*)skid->p134)[0].b = 1;
        ((TRG_Ring_*)skid->p134)[0].c = 1.0f;
        ((TRG_Ring_*)skid->p134)[0].d = 0.75f;
        ((TRG_Ring_*)skid->p134)[1].a = 1;
        ((TRG_Ring_*)skid->p134)[1].b = 2;
        ((TRG_Ring_*)skid->p134)[1].c = 0.75f;
        ((TRG_Ring_*)skid->p134)[1].d = 0.5f;
        ((TRG_Ring_*)skid->p134)[2].a = 2;
        ((TRG_Ring_*)skid->p134)[2].b = 3;
        ((TRG_Ring_*)skid->p134)[2].c = 0.5f;
        ((TRG_Ring_*)skid->p134)[2].d = 0.5f;
        ((TRG_Ring_*)skid->p134)[3].a = 3;
        ((TRG_Ring_*)skid->p134)[3].b = 4;
        ((TRG_Ring_*)skid->p134)[3].c = 0.5f;
        ((TRG_Ring_*)skid->p134)[3].d = 0.75f;
        ((TRG_Ring_*)skid->p134)[4].a = 4;
        ((TRG_Ring_*)skid->p134)[4].b = 5;
        ((TRG_Ring_*)skid->p134)[4].c = 0.75f;
        ((TRG_Ring_*)skid->p134)[4].d = 1.0f;
        skid->u13c = 1;
        Profiler_SetValidate();
        Profiler_SendtoGenerator();
        skid->f40 = 2.0f;
        skid->s48 = 8;
        fn_80017540(&skid->v30, 0.2f, 0.2f, 0.0f);
        fn_80017540(&t->dir, 0.0f, 1.0f, 0.0f);
        fn_80017540(&t->side, 1.0f, 0.0f, 0.0f);
        t->wA = 20.0f;
        t->wB = 20.0f;
        t->hA = 12.0f;
        t->hB = 12.0f;
        a = 1.0f;
        t->speed = a;
        t->split = 0.15f;
        t->w0 = 1.5f;
        t->w1 = 0.85f;
        t->w2 = 0.5f;
        fn_80017540(&t->water, 0.2f, 0.2f, 0.0f);
        blend = 1.0f;
        skid->u6c = 0;
        skid->u138 = 0;
    }
    lbl_8054D188 = t->speed;
    skid->f40 = f32_Limit(lbl_8054D188 / 60.0f, 0.1f, 2.0f);
    stop = 0;
    lift0 = t->lift0;
    lift1 = t->lift1;
    h = h + 2.0f * grav.z * lbl_8054DBB8;
    dz = t->water.z - h;
    if (MTH_f32_Vec3DotProduct(&up, &t->dir) < cos10) stop = 1;
    speed = lbl_8054D188;
    w0 = t->w0;
    w1 = t->w1;
    w2 = t->w2;
    wA = t->wA;
    wB = t->wB;
    hA = t->hA;
    hB = t->hB;
    alphaA = 1.0f;
    alphaB = alphaA;
    k = speed / 120.0f;
    k = (float)__fsel(1.0f - k, k, 1.0f);
    y = 2.0f * k + 1.0f;
    if (useMatrix != 0) {
        TRG_M_VecCopyR(&vx, (MTH_tt_Vector3*)(mat + 0x40));
        TRG_M_VecCopyR(&vy, (MTH_tt_Vector3*)(mat + 0x50));
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&vz, &t->dir);
        v = 1.0f;
    } else {
        long isNull;
        register MTH_tt_Vector3* pu = &up;
        register MTH_tt_Vector3* px = &xaxis;
        register MTH_tt_Vector3* pz = &vz;
        register MTH_tt_Vector3* py = &vy;
        register MTH_tt_Vector3* pxx = &vx;
        register float c1, c0, c3, c2;
        asm {
            psq_l c0, 0(pu), 0, 0
            psq_l c1, 8(pu), 1, 0
            psq_l c2, 0(px), 0, 0
            psq_l c3, 8(px), 1, 0
            psq_st c0, 0(pz), 0, 0
            psq_st c1, 8(pz), 1, 0
            psq_st c2, 0(py), 0, 0
            psq_st c3, 8(py), 1, 0
            psq_st c0, 0(pxx), 0, 0
            psq_st c1, 8(pxx), 1, 0
        }
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&vx, &vy, &vz);
        isNull = 0;
        if ((*(long*)&vx.x & 0x7FFFFFFF) == 0 && (*(long*)&vx.y & 0x7FFFFFFF) == 0 &&
            (*(long*)&vx.z & 0x7FFFFFFF) == 0)
            isNull = 1;
        if (isNull == 0) MTH_Vec3NormalizeEqual__FP14MTH_tt_Vector3(&vx);
        MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&vy, &vz, &vx);
        v = (MTH_f32_Vec3DotProduct(&vz, &t->dir) - cos30) / (1.0f - cos30);
        v = (float)__fsel(v - 0.3f, v, 0.3f);
    }
    Profiler_IFVSetf(0x64, -95.5f * v);
    alphaA *= f32_Limit(4.0f * k, 0.1f, 1.0f);
    alphaB *= f32_Limit(4.0f * k, 0.1f, 1.0f);
    rmin = (float)__fsel(k - 0.4f, k, 0.4f);
    k = f32_Limit(fn_80016250(dz) / (1.0f + blend), 0.0f, 1.0f);
    if (1.0f == k) {
        if (fn_80016250(1.0f - a) < 0.01f) {
            Profiler_StartStop(0);
            return;
        }
        {
            float s = 8.0f * lbl_8054DBB8;
            k = (float)__fsel(s, (float)__fsel(s - 1.0f, k, (1.0f - s) * a + k * s), a);
        }
    }
    {
        float k4 = k * k;
        float omk = 1.0f - k;
        k4 = k4 * k4;
        alphaA *= 1.0f - k4;
        alphaB *= 1.0f - k4;
        if (t->side.z < 0.0f) {
            float m = omk * rmin;
            hB *= m;
            hA *= m;
        } else {
            hB *= rmin;
            hA *= rmin;
        }
        {
            float m2 = (1.0f - 0.5f * omk) * rmin;
            wB *= m2;
            wA *= m2;
        }
    }
    d = MTH_f32_Vec3DotProduct(&vy, (MTH_tt_Vector3*)(mat + 0x40));
    {
        float q = b / 60.0f;
        sh = (float)__fsel(1.0f - q, q, 1.0f) * 40.0f;
    }
    if (d > 0.0f) {
        wA *= 8.0f * d + 1.0f;
        hA *= 2.0f * d + 1.0f;
        wB *= 1.0f - 0.5f * d;
        wA = wA - half * sh;
        hA = hA - half * sh;
        hB *= 1.0f - 0.5f * d;
    } else {
        wB *= 1.0f - 8.0f * d;
        hB *= 1.0f - 2.0f * d;
        wA *= 0.5f * d + 1.0f;
        hA *= 0.5f * d + 1.0f;
        wB = half * sh + wB;
        hB = half * sh + hB;
    }
    alphaA *= 0.25f * d + 1.0f;
    alphaB *= 1.0f - 0.25f * d;
    if (stop != 0) {
        Profiler_StartStop(0);
        return;
    }
    base = ABGR_u32_Interpol2Colors(skid->uE0, 0xFFFFFFFF, 0.75f);
    colA = ABGR_u32_Interpol2Colors(0, base, alphaA);
    colB = ABGR_u32_Interpol2Colors(0, base, alphaB);
    w0 *= 4.0f * fn_80016250(d) + 1.0f;
    w1 *= 2.0f * fn_80016250(d) + 1.0f;
    w2 *= 1.0f + fn_80016250(d);
    {
        float kk = k * k;
        kk = 1.0f - kk;
        w0 *= kk;
        w1 *= kk;
        w2 *= kk;
    }
    zA = MTH_f32_Vec3DotProduct(&t->dir, &vx);
    zA = (float)__fsel(zA, zA, 0.0);
    {
        register MTH_tt_Vector3* _d = &vneg;
        register const MTH_tt_Vector3* _s = &vx;
        register float _n, _xy;
        asm { psq_l _xy, 0(_s), 0, 0; ps_neg _n, _xy; psq_st _n, 0(_d), 0, 0 }
        vneg.z = -vx.z;
    }
    zB = MTH_f32_Vec3DotProduct(&t->dir, &vneg);
    zB = (float)__fsel(zB, zB, 0.0);
    hA = wA * zA + hA;
    hB = wB * zB + hB;

    skid->uCC = 0;
    Profiler_IFVSeti(0x6d, colA);
    fn_80017540(&p, -w0, y, w0 * zA);
    Profiler_IFVSetv(0x64, &p);
    fn_80017540(&p, 1.5f * -wA, speed, hA);
    fn_80015FD4(&p, &p, 2.0f * (1.0f - t->split));
    Profiler_IFVSetv(0x65, &p);
    fn_80017540(&p, 1.5f * -wA, speed, hA);
    fn_80015FD4(&p, &p, 2.0f * t->split);
    Profiler_IFVSetv(0x6c, &p);
    Profiler_IFVSetf(0x67, lift0 + lift1);

    skid->uCC = 5;
    Profiler_IFVSeti(0x6d, colB);
    fn_80017540(&p, w0, y, w0 * zB);
    Profiler_IFVSetv(0x64, &p);
    fn_80017540(&p, 1.5f * wB, speed, hB);
    fn_80015FD4(&p, &p, 2.0f * (1.0f - t->split));
    Profiler_IFVSetv(0x65, &p);
    fn_80017540(&p, 1.5f * wB, speed, hB);
    fn_80015FD4(&p, &p, 2.0f * t->split);
    Profiler_IFVSetv(0x6c, &p);
    Profiler_IFVSetf(0x67, lift0 + lift1);

    skid->uCC = 1;
    Profiler_IFVSeti(0x6d, colA);
    fn_80017540(&p, -w1, y, w1 * zA);
    Profiler_IFVSetv(0x64, &p);
    fn_80017540(&p, -wA, speed, 1.5f * hA);
    fn_80015FD4(&p, &p, 1.0f - t->split);
    Profiler_IFVSetv(0x65, &p);
    fn_80017540(&p, -wA, speed, 1.5f * hA);
    fn_80015FD4(&p, &p, t->split);
    Profiler_IFVSetv(0x6c, &p);
    Profiler_IFVSetf(0x67, lift0 + lift1);

    skid->uCC = 4;
    Profiler_IFVSeti(0x6d, colB);
    fn_80017540(&p, w1, y, w1 * zB);
    Profiler_IFVSetv(0x64, &p);
    fn_80017540(&p, wB, speed, 1.5f * hB);
    fn_80015FD4(&p, &p, 1.0f - t->split);
    Profiler_IFVSetv(0x65, &p);
    fn_80017540(&p, wB, speed, 1.5f * hB);
    fn_80015FD4(&p, &p, t->split);
    Profiler_IFVSetv(0x6c, &p);
    Profiler_IFVSetf(0x67, lift0 + lift1);

    skid->uCC = 2;
    Profiler_IFVSeti(0x6d, colA);
    fn_80017540(&p, -w2, y, w2 * zA);
    Profiler_IFVSetv(0x64, &p);
    fn_80017540(&p, 2.0f, speed, 0.0f);
    fn_80015FD4(&p, &p, 1.0f - t->split);
    Profiler_IFVSetv(0x65, &p);
    fn_80017540(&p, 2.0f, speed, 0.0f);
    fn_80015FD4(&p, &p, t->split);
    Profiler_IFVSetv(0x6c, &p);
    fn_80017540(&p, 0.0f, 0.0f, 0.0f);
    Profiler_IFVSetv(0x6b, &p);
    Profiler_IFVSetf(0x67, lift0 + lift1);

    skid->uCC = 3;
    Profiler_IFVSeti(0x6d, colB);
    fn_80017540(&p, w2, y, w2 * zB);
    Profiler_IFVSetv(0x64, &p);
    fn_80017540(&p, -2.0f, speed, 0.0f);
    fn_80015FD4(&p, &p, 1.0f - t->split);
    Profiler_IFVSetv(0x65, &p);
    fn_80017540(&p, -2.0f, speed, 0.0f);
    fn_80015FD4(&p, &p, t->split);
    Profiler_IFVSetv(0x6c, &p);
    fn_80017540(&p, 0.0f, 0.0f, 0.0f);
    Profiler_IFVSetv(0x6b, &p);
    Profiler_IFVSetf(0x67, lift0 + lift1);

    Profiler_IFVSetv(0x67, &vx);
    Profiler_IFVSetv(0x68, &vy);
    Profiler_IFVSetv(0x69, &vz);
    Profiler_StartStop(1);
    fn_80017540(&rel, 0.0f, 0.0f, pos.z - (lift0 + lift1));
    {
        float pd = MTH_f32_Vec3DotProduct(&vz, &rel);
        fn_80017540(&proj, pd, pd, pd);
    }
    {
        register MTH_tt_Vector3* _d = &proj;
        register const MTH_tt_Vector3* _s = &vz;
        register float _a, _b;
        asm { psq_l _a, 0(_d), 0, 0; psq_l _b, 0(_s), 0, 0; ps_mul _b, _a, _b; psq_st _b, 0(_d), 0, 0 }
        proj.z = proj.z * vz.z;
    }
    fn_80010CE0(&pos, &pos, &proj);
    Profiler_IFVSetv(0x6a, &pos);
}

extern "C" void fn_80134D0C(TRG* t) {
    char* r = (char*)fn_8006D108(t->p18, 1, 1);
    if (t->skid->u138 != 0) {
        t->skid->u18 = 0xA;
        t->skid->uE8 = 0xA;
        t->skid->uEC = 9;
        t->skid->uF0 = 8;
        t->Profiler_CreateLineProfil(0);
        fn_80017540((MTH_tt_Vector3*)((char*)t->skid + 0xf8), -20.0f, 0.0f, 0.0f);
        fn_80017540((MTH_tt_Vector3*)((char*)t->skid + 0x104), 0.0f, 1.0f, 0.0f);
        fn_80017540((MTH_tt_Vector3*)((char*)t->skid + 0x110), 5.0f, 5.0f, 5.0f);
        fn_80017540((MTH_tt_Vector3*)((char*)t->skid + 0x11c), -100.0f, 10.0f, 0.0f);
        t->skid->f128 = 0.0f;
        t->skid->i12c = -1;
        t->skid->i130 = -1;
        t->skid->u13c = 1;
        t->Profiler_CopyVarsToEditProfils(0);
        t->skid->f2c = -95.0f;
        t->skid->f40 = 1.0f;
        fn_80017540(&t->skid->v30, 0.06f, 0.0f, 0.0f);
        fn_80017540((MTH_tt_Vector3*)((char*)t->skid + 0xc0), 0.0f, 0.0f, 0.0f);
        fn_80017540((MTH_tt_Vector3*)((char*)t->skid + 0x9c), 1.0f, 0.0f, 0.0f);
        fn_80017540((MTH_tt_Vector3*)((char*)t->skid + 0xa8), 0.0f, 1.0f, 0.0f);
        fn_80017540((MTH_tt_Vector3*)((char*)t->skid + 0xb4), 0.0f, 0.0f, 1.0f);
        t->skid->u6c = 0;
        t->skid->u138 = 0;
    }
    if (t->skid->uE4 != 0) {
        TRG_M_VecCopyR((MTH_tt_Vector3*)((char*)t->skid + 0xc0), (MTH_tt_Vector3*)(r + 0x80));
        TRG_M_VecCopyR((MTH_tt_Vector3*)((char*)t->skid + 0x9c), (MTH_tt_Vector3*)(r + 0x40));
        TRG_M_VecCopyR((MTH_tt_Vector3*)((char*)t->skid + 0xa8), (MTH_tt_Vector3*)(r + 0x50));
        TRG_M_VecCopyR((MTH_tt_Vector3*)((char*)t->skid + 0xb4), (MTH_tt_Vector3*)(r + 0x60));
    }
}

void TRG::Profiler_Preset_WaterFall() {
    char* r30 = (char*)fn_8006D108(p18, 1, 1);
    if (skid->u138 != 0) {
        skid->u18 = 10;
        skid->uF0 = 8;
        skid->f14 = 1.0f;
        skid->u08 = 1;
        skid->uE4 = 1;
        Profiler_CreateCircleProfil(0);
        fn_80017540((MTH_tt_Vector3*)((char*)skid + 0xf8), 0.0f, 10.0f, 0.0f);
        fn_80017540((MTH_tt_Vector3*)((char*)skid + 0x104), 0.37f, 0.5f, 0.32f);
        fn_80017540((MTH_tt_Vector3*)((char*)skid + 0x110), 1.0f, 10.0f, 2.0f);
        fn_80017540((MTH_tt_Vector3*)((char*)skid + 0x11c), 0.0f, 100.0f, 20.0f);
        skid->f128 = -1000.0f;
        skid->i12c = 0xFFE900FF;
        skid->i130 = 0xFFE900FF;
        skid->u13c = 1;
        Profiler_CopyVarsToEditProfils(0);
        skid->f2c = 20.0f;
        skid->f40 = 1.5f;
        fn_80017540(&skid->v30, 0.2f, 0.2f, 0.2f);
        fn_80017540((MTH_tt_Vector3*)((char*)skid + 0xc0), 0.0f, 0.0f, 0.0f);
        fn_80017540((MTH_tt_Vector3*)((char*)skid + 0x9c), 1.0f, 0.0f, 0.0f);
        fn_80017540((MTH_tt_Vector3*)((char*)skid + 0xa8), 0.0f, 1.0f, 0.0f);
        fn_80017540((MTH_tt_Vector3*)((char*)skid + 0xb4), 0.0f, 0.0f, 1.0f);
        skid->u138 = 0;
        skid->u6c = 1;
    }
    if (skid->uE4 != 0) {
        TRG_M_VecCopyR((MTH_tt_Vector3*)((char*)skid + 0xc0), (MTH_tt_Vector3*)(r30 + 0x80));
        TRG_M_VecCopyR((MTH_tt_Vector3*)((char*)skid + 0x9c), (MTH_tt_Vector3*)(r30 + 0x40));
        TRG_M_VecCopyR((MTH_tt_Vector3*)((char*)skid + 0xa8), (MTH_tt_Vector3*)(r30 + 0x50));
        TRG_M_VecCopyR((MTH_tt_Vector3*)((char*)skid + 0xb4), (MTH_tt_Vector3*)(r30 + 0x60));
    }
}
