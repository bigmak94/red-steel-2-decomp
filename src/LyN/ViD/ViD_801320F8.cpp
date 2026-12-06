// Engine: TRG skidmarks / profiler (tire marks, water trails). Object layout: TRG+0x244 = skid/profiler block
// (TRG_Skid_, real size 0x140+), 0x48-byte edit-profile points at +0xF4, 16-byte points at +0x134.
// Real names from the R4 hints: TRG::Skidmarks_* and TRG::Profiler_*.
#include "LyN/lyn.h"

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
    char padcc[0x0c];       // 0xCC..0xD7
    unsigned long uD8;      // 0xD8
    unsigned long uDC;      // 0xDC (1 = edit profile needs creating)
    char padE0[0x04];       // 0xE0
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

// Mechanic point of the profiler mesh (stride 0x3C, block at skid+0x8C): velocity, position, floor, flags.
struct TRG_MechPt_ {
    MTH_tt_Vector3 vel;     // 0x00
    MTH_tt_Vector3 pos;     // 0x0C
    char pad18[0x1c];
    long i34;               // 0x34 (bits 0xFC: decay counter, -2 per frame)
    float f38;              // 0x38 floor for vel.z
};
extern "C" double fn_802B845C(double base, double exponent);      // pow
extern "C" void MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(
    MTH_tt_Vector3* o, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
extern "C" void MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(
    MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);

// NONMATCHING: 93.6% register allocation of the decay factors and record loop (logic verified)
// Profiler_UpdateMecanic(dt): per-frame motion of the profiler mesh points. The three per-axis decay factors
// are pow(1 - v30.axis, dt * 60); gravity (skid+0x2C) is added to pos.z; the list at skid+0x88 says which
// records are live (non-zero entries walk the point block at skid+0x74 with 0x48 stride).
void TRG::Profiler_UpdateMecanic(float dt) {
    if (skid->u3c == 0) return;
    char* r31 = (char*)fn_8006D108(p18, 1, 1);
    float t = dt / 0.016666668f;
    unsigned long* p = (unsigned long*)skid->p88;
    unsigned long* end = p + skid->u80;
    TRG_MechPt_* rec = (TRG_MechPt_*)skid->p8c;
    float pw[3];
    pw[0] = (float)fn_802B845C((double)(1.0f - skid->v30.x), (double)t);
    pw[1] = (float)fn_802B845C((double)(1.0f - skid->v30.y), (double)t);
    pw[2] = (float)fn_802B845C((double)(1.0f - skid->v30.z), (double)t);
    MTH_tt_Vector3 sp8;
    for (; p < end; p++) {
        if (*p != 0) {
            TRG_ProfPt_* pt = (TRG_ProfPt_*)skid->p74;
            TRG_MechPt_* recEnd = rec + skid->u70;
            while (rec < recEnd) {
                if (skid->uE4 != 0) {
                    MTH_Matrix44Vec3Transform__FP14MTH_tt_Vector3PC15MTH_tt_Matrix44PC14MTH_tt_Vector3(
                        &sp8, (MTH_tt_Matrix44*)(r31 + 0x40), &pt->v30);
                } else {
                    MTH_M_VecCopy(&sp8, &pt->v30);
                }
                rec->pos.z = skid->f2c * dt + rec->pos.z;
                MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(&rec->pos, &rec->pos, &sp8, dt);
                MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f(&rec->vel, &rec->vel, &rec->pos, dt);
                if (rec->vel.z < rec->f38) rec->vel.z = rec->f38;
                rec->pos.x = rec->pos.x * pw[0];
                rec->pos.y = rec->pos.y * pw[1];
                rec->pos.z = rec->pos.z * pw[2];
                if ((rec->i34 & 0xFC) != 0) rec->i34 = rec->i34 - 2;
                rec++;
                pt++;
            }
        } else {
            rec += skid->u70;
        }
    }
}

// NONMATCHING: 97.8% loop local register allocation (logic verified)
void TRG::Profiler_ComputeMeshState() {
    if (skid->u3c == 0) return;
    unsigned long n = 0;
    unsigned long* p = (unsigned long*)skid->p88;
    unsigned long sum = 0;
    unsigned long* end = p + skid->u80;
    unsigned long prev = end[-1];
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
extern "C" float f32_RandInter(float lo, float hi);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void fn_800EC5CC(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float t);
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void MTH_Vec3NormalizeEqual__FP14MTH_tt_Vector3(MTH_tt_Vector3* v);
extern "C" void MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(MTH_tt_Vector3* o, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

// NONMATCHING: 81.0% scheduling of the previous-group and ribbon loops (logic verified)
void TRG::Profiler_Update_With_XYT() {
    if (skid->u3c == 0) return;
    unsigned long* arr = (unsigned long*)skid->p88;
    unsigned long v = arr[skid->u84];
    if (v == 0) return;
    unsigned long nx = skid->u84 + 1;
    if (nx == skid->u80) nx = 0;
    arr[nx] = v;
    skid->u84 = nx;
    if (skid->uD8 != 0) {
        if (skid->u84 == 0) skid->u84 = skid->u80 - 1;
        else skid->u84 = skid->u84 - 1;
    }

    unsigned long stride = skid->u70 * 0x3c;
    char* pt = (char*)skid->p74;
    char* rec = (char*)skid->p8c + skid->u84 * stride;
    char* recEnd = rec + stride;
    MTH_tt_Vector3 v2c;
    for (; rec < recEnd; rec += 0x3c, pt += 0x48) {
        MTH_M_VecCopy((MTH_tt_Vector3*)rec, &skid->vc0);
        MTH_M_VecCopy(&v2c, (MTH_tt_Vector3*)pt);
        v2c.x = *(float*)(pt + 0x18) * f32_RandInter(0.0f, 1.0f) + v2c.x;
        v2c.y = *(float*)(pt + 0x1c) * f32_RandInter(0.0f, 1.0f) + v2c.y;
        v2c.z = *(float*)(pt + 0x20) * f32_RandInter(0.0f, 1.0f) + v2c.z;
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)rec, (MTH_tt_Vector3*)rec, &skid->v9c, v2c.x);
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)rec, (MTH_tt_Vector3*)rec, &skid->va8, v2c.y);
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)rec, (MTH_tt_Vector3*)rec, &skid->vb4, v2c.z);
        fn_8001594C(rec + 0xc);
        MTH_M_VecCopy(&v2c, (MTH_tt_Vector3*)(pt + 0xc));
        v2c.x = *(float*)(pt + 0x24) * f32_RandInter(0.0f, 1.0f) + v2c.x;
        v2c.y = *(float*)(pt + 0x28) * f32_RandInter(0.0f, 1.0f) + v2c.y;
        v2c.z = *(float*)(pt + 0x2c) * f32_RandInter(0.0f, 1.0f) + v2c.z;
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)(rec + 0xc), (MTH_tt_Vector3*)(rec + 0xc), &skid->v9c, v2c.x);
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)(rec + 0xc), (MTH_tt_Vector3*)(rec + 0xc), &skid->va8, v2c.y);
        MTH_Vec3AddScale__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3f((MTH_tt_Vector3*)(rec + 0xc), (MTH_tt_Vector3*)(rec + 0xc), &skid->vb4, v2c.z);
        if (skid->u68 == 0) {
            MTH_M_VecCopy((MTH_tt_Vector3*)(rec + 0x18), &skid->v4c);
            register const float* s4 = (const float*)&skid->v58;
            register float* d4 = (float*)(rec + 0x24);
            asm {
                psq_l f0, 0(s4), 0, 0
                psq_st f0, 0(d4), 0, 0
                psq_l f0, 8(s4), 0, 0
                psq_st f0, 8(d4), 0, 0
            }
        }
        *(unsigned long*)(rec + 0x34) = *(unsigned long*)(pt + 0x40) & 0xffffffe0;
        *(float*)(rec + 0x38) = *(float*)(pt + 0x3c);
    }

    skid->uD8 = 0;
    if (skid->u84 != 0 && arr[skid->u84 - 1] != 0) {
        char* gCur = (char*)skid->p8c + (skid->u84 * skid->u70) * 0x3c;
        MTH_tt_Vector3 sp20;
        MTH_tt_Vector3 sp14;
        MTH_tt_Vector3 sp8;
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp20, (MTH_tt_Vector3*)gCur, (MTH_tt_Vector3*)(gCur + (skid->u70 - 1) * 0x3c));
        unsigned long prevIdx = (skid->u84 == 0) ? skid->u80 - 1 : skid->u84 - 1;
        char* gPrev = (char*)skid->p8c + prevIdx * stride;
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp14, (MTH_tt_Vector3*)gPrev, (MTH_tt_Vector3*)(gPrev + (skid->u70 - 1) * 0x3c));
        fn_80010CE0(&sp8, &sp20, &sp14);
        float half = 0.5f * PSVECMag(&sp8);
        if (half < skid->f40) {
            skid->uD8 = 1;
        } else {
            unsigned long r8 = skid->u84;
            for (int k = 8; k >= 0; k--) {
                r8 = (r8 >= skid->u80 - 1) ? 0 : r8 + 1;
                char* g = (char*)skid->p8c + r8 * skid->u70 * 0x3c;
                char* gEnd = g + skid->u70 * 0x3c;
                for (; g < gEnd; g += 0x3c) {
                    unsigned long f = *(unsigned long*)(g + 0x34);
                    if ((f & 0xe0) != 0) *(unsigned long*)(g + 0x34) = f - 0x20;
                }
            }
        }
    }
    unsigned long nx2 = skid->u84 + 1;
    if (nx2 == skid->u80) nx2 = 0;
    arr[nx2] = 0;

    if (skid->u68 != 0) {
        unsigned long* arrEnd = arr + skid->u80;
        char* base = (char*)skid->p8c;
        TRG_Pair_* p7 = (TRG_Pair_*)skid->p7c;
        MTH_tt_Vector3 sp50;
        TRG_Vec3W_ sp68;
        TRG_Vec3W_ sp78;
        MTH_tt_Vector3 sp38;
        MTH_tt_Vector3 sp44;
        unsigned long j = 0;
        for (unsigned long* ap = arr; ap < arrEnd; ap++, j++, base += skid->u70 * 0x3c) {
            if (*ap == 0) continue;
            unsigned long s = 0;
            unsigned long off = 0;
            while (s < skid->u78) {
                TRG_Pair_* pr = (TRG_Pair_*)((char*)p7 + off);
                unsigned long a = pr->a;
                unsigned long b = pr->b;
                if (ap[1] != 0 && j < skid->u70 - 1) {
                    fn_80010CE0((MTH_tt_Vector3*)&sp68, (MTH_tt_Vector3*)(base + a * 0x3c), (MTH_tt_Vector3*)(base + (skid->u70 + a) * 0x3c));
                    fn_80010CE0((MTH_tt_Vector3*)&sp78, (MTH_tt_Vector3*)(base + b * 0x3c), (MTH_tt_Vector3*)(base + (skid->u70 + b) * 0x3c));
                } else {
                    fn_80010CE0((MTH_tt_Vector3*)&sp68, (MTH_tt_Vector3*)(base + (a - skid->u70) * 0x3c), (MTH_tt_Vector3*)(base + a * 0x3c));
                    fn_80010CE0((MTH_tt_Vector3*)&sp78, (MTH_tt_Vector3*)(base + (b - skid->u70) * 0x3c), (MTH_tt_Vector3*)(base + b * 0x3c));
                }
                fn_80010CE0(&sp50, (MTH_tt_Vector3*)(base + b * 0x3c), (MTH_tt_Vector3*)(base + a * 0x3c));
                MTH_Vec3NormalizeEqual__FP14MTH_tt_Vector3(&sp50);
                MTH_Vec3NormalizeEqual__FP14MTH_tt_Vector3(&sp68.v);
                MTH_Vec3NormalizeEqual__FP14MTH_tt_Vector3(&sp78.v);
                sp68.w = 0.0f;
                sp78.w = 0.0f;
                MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp38, &sp50, &sp68.v);
                MTH_Vec3CrossProduct__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(&sp44, &sp50, &sp78.v);
                fn_800EC5CC((MTH_tt_Vector3*)(base + a * 0x3c + 0x18), (MTH_tt_Vector3*)(base + a * 0x3c + 0x18), &sp38, 0.5f);
                fn_800EC5CC((MTH_tt_Vector3*)(base + b * 0x3c + 0x18), (MTH_tt_Vector3*)(base + b * 0x3c + 0x18), &sp44, 0.5f);
                MTH_Vec3NormalizeEqual__FP14MTH_tt_Vector3((MTH_tt_Vector3*)(base + a * 0x3c + 0x18));
                MTH_Vec3NormalizeEqual__FP14MTH_tt_Vector3((MTH_tt_Vector3*)(base + b * 0x3c + 0x18));
                s++;
                off += 0x10;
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

// NONMATCHING: 98.1% register allocation (logic verified)
void TRG::Profiler_CopyVarsToEditProfils(unsigned long which) {
    unsigned long i = 0;
    unsigned long off = 0;
    for (; i < skid->uE8; i++, off += 0x48) {
        if (which <= 1) {
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)((char*)skid->pF4 + off + 0x0c), &skid->vF8);
        }
        if (which == 0 || which == 2) {
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)((char*)skid->pF4 + off + 0x18), &skid->v104);
        }
        if (which == 0 || which == 3) {
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)((char*)skid->pF4 + off + 0x24), &skid->v110);
        }
        if (which == 0 || which == 4) {
            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)((char*)skid->pF4 + off + 0x30), &skid->v11c);
        }
        if (which == 0 || which == 5) {
            ((TRG_ProfPt_*)((char*)skid->pF4 + off))->f3c = skid->f128;
        }
        if (which == 0 || which == 6) {
            ((TRG_ProfPt_*)((char*)skid->pF4 + off))->i40 = skid->i12c;
        }
        if (which == 0 || which == 7) {
            ((TRG_ProfPt_*)((char*)skid->pF4 + off))->i44 = skid->i130;
        }
    }
    Profiler_SendtoGenerator();
}

// NONMATCHING: 93.4% register allocation and stack slots of the circle loops (logic verified)
// Ring of profiler points (16-byte records at skid+0x134): index, next index, and the ring's running parameter.
struct TRG_Ring_ { long a; long b; float c; float d; };
extern "C" void MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(
    MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void OptCosSin_0_2pi(float angle, float* c, float* s);

// Profiler_CreateCircleProfil(kind): n = max(u18, 4) points on a circle of radius skid+0x14, appended to the
// edit profile when kind != 0 (the old points are kept in temporaries and copied back after the rebuild).
void TRG::Profiler_CreateCircleProfil(unsigned long kind) {
    unsigned long n = 4;
    if (skid->u18 > 4) n = skid->u18;
    unsigned long oldN = skid->uE8;
    unsigned long oldRing = skid->uEC;
    char* oldRec = 0;
    char* oldPts = 0;
    if (kind != 0 && oldN != 0) {
        skid->uE8 = oldN + n;
        skid->uEC = skid->uEC + n;
        oldPts = (char*)fn_8001CBD8(lbl_804A807C, oldN * 0x48);
        oldRec = (char*)fn_8001CBD8(lbl_804A807C, oldRing << 4);
        memcpy(oldPts, skid->pF4, oldN * 0x48);
        memcpy(oldRec, skid->p134, oldRing << 4);
    } else {
        skid->uE8 = n;
        oldN = 0;
        oldRing = 0;
        skid->uEC = skid->uE8;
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
        MTH_M_VecCopy(&vBase, (MTH_tt_Vector3*)((char*)skid + 0x1c));
    } else {
        MTH_Vec3Add__FP14MTH_tt_Vector3PC14MTH_tt_Vector3PC14MTH_tt_Vector3(
            &vBase, (MTH_tt_Vector3*)((char*)skid + 0x1c), (MTH_tt_Vector3*)(mat + 0x80));
    }

    float f29 = (6.2831855f * (float)(n - 1)) / (float)n;
    float f30 = 0.0f;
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
    float step = 1.0f / (float)n;
    for (unsigned long j = 0; j < n; j++) {
        float nxt = acc + step;
        ((TRG_Ring_*)((char*)skid->p134 + (oldRing + j) * 16))->a = (long)(oldN + j);
        ((TRG_Ring_*)((char*)skid->p134 + (oldRing + j) * 16))->b = (long)(oldN + j + 1);
        ((TRG_Ring_*)((char*)skid->p134 + (oldRing + j) * 16))->c = acc;
        ((TRG_Ring_*)((char*)skid->p134 + (oldRing + j) * 16))->d = nxt;
        acc += step;
    }
    ((TRG_Ring_*)((char*)skid->p134 + (n + oldRing - 1) * 16))->b = (long)oldN;
    Profiler_SetValidate();
    Profiler_SendtoGenerator();
}

// NONMATCHING: 98.7% constant-pointer register allocation (logic verified)
// OptCosSin_0_2pi(angle, cos_out, sin_out): sin/cos on [0, 2*pi), paired-single minimax polynomials.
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

void OptCosSin_0_2pi(float angle, float* c, float* s) {
    register float af = angle;
    register double x, pr, one, lo, hi;
    register const float* pa;
    register const float* pb;
    register const float* pc;
    register float* pcos = c;
    register float* psin = s;
    asm {
        ps_merge00 x, af, af
        la pa, sOCS_PiPair
        psq_l pr, 0(pa), 0, 0
        la pb, sOCS_Hi
        la pa, sOCS_Lo
        psq_l hi, 0(pb), 0, 0
        ps_cmpu0 cr0, x, pr
        psq_l lo, 0(pa), 0, 0
        lfs one, sOCS_One
        bgt gt_pi
        ps_cmpu1 cr1, x, pr
        bgt cr1, gt_halfpi
        ps_mul pr, x, x
        ps_msub hi, hi, pr, lo
        ps_madd pr, hi, pr, one
        ps_mul hi, pr, x
        ps_merge01 hi, hi, pr
        b done
    gt_halfpi:
        lfs pr, sOCS_HalfPi
        ps_sub x, x, pr
        ps_sub x, pr, x
        ps_mul pr, x, x
        ps_msub hi, hi, pr, lo
        la pc, sOCS_Sgn1
        psq_l lo, 0(pc), 0, 0
        ps_madd pr, hi, pr, one
        ps_mul hi, pr, x
        ps_merge01 hi, hi, pr
        ps_mul hi, hi, lo
        b done
    gt_pi:
        lfs pr, sOCS_3HalfPi
        ps_cmpu0 cr0, x, pr
        bgt gt_3halfpi
        lfs pr, sOCS_Pi
        ps_sub x, x, pr
        ps_mul pr, x, x
        ps_msub hi, hi, pr, lo
        lfs lo, sOCS_MOne
        ps_madd pr, hi, pr, one
        ps_mul hi, pr, x
        ps_merge01 hi, hi, pr
        ps_mul hi, hi, lo
        b done
    gt_3halfpi:
        ps_sub x, x, pr
        lfs pr, sOCS_HalfPi
        ps_sub x, pr, x
        ps_mul pr, x, x
        ps_msub hi, hi, pr, lo
        la pc, sOCS_Sgn2
        psq_l lo, 0(pc), 0, 0
        ps_madd pr, hi, pr, one
        ps_mul hi, pr, x
        ps_merge01 hi, hi, pr
        ps_mul hi, hi, lo
    done:
        ps_merge10 x, hi, hi
        psq_st hi, 0(psin), 1, 0
        psq_st x, 0(pcos), 1, 0
    }
}

extern "C" void fn_80015FD4(MTH_tt_Vector3* d, const MTH_tt_Vector3* s, float k);     // d = s * k
extern "C" void fn_80010CE0(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // d = a - b

// NONMATCHING: 93.3% register allocation and branch layout of the scale/ring blocks (logic verified)
// Profiler_CreateLineProfil(kind): a straight profile of u18 points along the mode direction (skid+0x2C
// or the matrix rows at +0x40/+0x50/+0x60), spaced by skid+0x10 * index and centred by skid+0x10 * uEC / 2.
// The point records are appended to the edit profile when kind != 0, as in CreateCircleProfil.
void TRG::Profiler_CreateLineProfil(unsigned long kind) {
    unsigned long oldN = skid->uE8;
    unsigned long oldRing = skid->uEC;
    char* tmpPts = 0;
    char* tmpRec = 0;
    unsigned long dRing;
    if (kind != 0 && oldN != 0) {
        unsigned long nn = 2;
        if (skid->u18 > 2) nn = skid->u18;
        skid->uE8 = oldN + nn;
        dRing = skid->u18 - 1;
        skid->uEC = skid->uEC + dRing;
        tmpPts = (char*)fn_8001CBD8(lbl_804A807C, oldN * 0x48);
        tmpRec = (char*)fn_8001CBD8(lbl_804A807C, oldRing << 4);
        memcpy(tmpPts, skid->pF4, oldN * 0x48);
        memcpy(tmpRec, skid->p134, oldRing << 4);
    } else {
        unsigned long nn = 2;
        if (skid->u18 > 2) nn = skid->u18;
        skid->uE8 = nn;
        oldN = 0;
        oldRing = 0;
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
    MTH_tt_Vector3 vBase;
    MTH_tt_Vector3 vScaled;
    MTH_tt_Vector3 vPt;
    MTH_tt_Vector3 vDir;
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
        MTH_M_VecCopy(&vDir, (MTH_tt_Vector3*)(mat + 0x40));
        break;
    case 4:
        MTH_M_VecCopy(&vDir, (MTH_tt_Vector3*)(mat + 0x50));
        break;
    case 5:
        MTH_M_VecCopy(&vDir, (MTH_tt_Vector3*)(mat + 0x60));
        break;
    }

    float scale = skid->u04 != 0 ? 0.5f * (skid->f10 * (float)skid->uEC) : 0.0f;
    fn_80015FD4(&vScaled, &vDir, scale);
    if (skid->uE4 != 0) {
        MTH_M_VecCopy(&vBase, (MTH_tt_Vector3*)((char*)skid + 0x1c));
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
        ((TRG_Ring_*)((char*)skid->p134 + ringOff + j * 16))->a = (long)(oldN + j);
        ((TRG_Ring_*)((char*)skid->p134 + ringOff + j * 16))->b = (long)(oldN + j + 1);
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

// NONMATCHING: 98.1% register allocation and stack layout of the local vectors (logic verified)
void TRG::Profiler_SetDefaultPoint(unsigned long first, unsigned long count) {
    if (count > skid->uE8) return;
    MTH_tt_Vector3 a;
    MTH_tt_Vector3 c;
    MTH_tt_Vector3 b;
    fn_80017540(&a, -0.0f, 0.0f, 0.0f);
    fn_80017540(&b, 0.0f, 0.0f, 0.0f);
    fn_80017540(&c, 0.0f, 0.0f, 0.0f);
    unsigned long off;
    unsigned long i = first;
    off = i * 0x48;
    for (; i < count; i++, off += 0x48) {
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)((char*)skid->pF4 + off + 0x0c), &a);
        ((TRG_ProfPt_*)((char*)skid->pF4 + off))->i40 = -1;
        ((TRG_ProfPt_*)((char*)skid->pF4 + off))->i44 = -1;
        ((TRG_ProfPt_*)((char*)skid->pF4 + off))->f3c = -1000.0f;
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)((char*)skid->pF4 + off + 0x24), &b);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)((char*)skid->pF4 + off + 0x18), &c);
    }
}

// NONMATCHING: 99.0% scalar constant stores use f1 instead of f0 (logic verified)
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
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)t->skid + 0xc0), (MTH_tt_Vector3*)(r + 0x80));
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)t->skid + 0x9c), (MTH_tt_Vector3*)(r + 0x40));
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)t->skid + 0xa8), (MTH_tt_Vector3*)(r + 0x50));
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)t->skid + 0xb4), (MTH_tt_Vector3*)(r + 0x60));
    }
}

// NONMATCHING: 98.9% scalar constant stores use f1 instead of f0 (logic verified)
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
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)skid + 0xc0), (MTH_tt_Vector3*)(r30 + 0x80));
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)skid + 0x9c), (MTH_tt_Vector3*)(r30 + 0x40));
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)skid + 0xa8), (MTH_tt_Vector3*)(r30 + 0x50));
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)skid + 0xb4), (MTH_tt_Vector3*)(r30 + 0x60));
    }
}
