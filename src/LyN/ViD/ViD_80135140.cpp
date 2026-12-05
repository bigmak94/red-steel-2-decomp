// Engine: TRG profiler (edit-profile presets, IFV accessors, save/load) and ViD render-param loaders.
// Packet D0171, main.dol 80135140-80137DF8. TRG+0x244 = profiler block (TRG_Prof_).
#include "LyN/lyn.h"

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);                 // heap alloc
extern "C" void fn_800403C4(void* heap, void* p);                             // heap free
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);    // vector set
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" char* fn_8006D108(void* desc, long a, long b);                      // OBJ transform block
extern "C" void __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" unsigned long fn_8002CCDC(void* cur, long kind, long flags, long pad);   // read u32 from cursor
extern "C" float fn_8002CE54(void* cur, long kind, long flags);                    // read float
extern "C" void fn_8002CE84(MTH_tt_Vector3* d, void* cur, long kind, long flags);  // read vector
extern "C" void fn_8002CF88(MTH_tt_Vector3* d, void* cur, long kind, long flags);  // read vector (2nd kind)
extern "C" short fn_8002CC1C(void* cur, long kind, long flags);                    // read s16
extern "C" long fn_80026B40();
extern "C" void fn_80134D0C(struct TRG* t);

extern char lbl_804A807C[0x480];      // skidmark/profiler heap

struct TRG;

// Edit-profile point, stride 0x48 (block at skid+0xF4, allocated per point count at skid+0x74).
struct TRG_PPt_ {
    MTH_tt_Vector3 v00;               // 0x00
    MTH_tt_Vector3 v0c;               // 0x0C
    MTH_tt_Vector3 v18;               // 0x18
    MTH_tt_Vector3 v24;               // 0x24
    MTH_tt_Vector3 v30;               // 0x30
    float f3c;                        // 0x3C
    long i40;                         // 0x40
    long i44;                         // 0x44
};

// 16-byte record (p7c block: count skid+0x78; p134 block: count skid+0xEC).
struct TRG_RRec_ {
    unsigned long u0;                 // 0x00
    unsigned long u4;                 // 0x04
    float f8;                         // 0x08
    float fC;                         // 0x0C
};

// Profiler block at TRG+0x244.
struct TRG_Prof_ {
    unsigned long u00;                // 0x00 mode
    unsigned long u04;                // 0x04
    unsigned long u08;                // 0x08
    unsigned long u0c;                // 0x0C
    float f10;                        // 0x10
    float f14;                        // 0x14
    unsigned long u18;                // 0x18 (10 in the presets)
    char pad1c[0x08];                 // 0x1C..0x23
    float f24;                        // 0x24
    unsigned long u28;                // 0x28
    float f2c;                        // 0x2C
    MTH_tt_Vector3 v30;               // 0x30
    unsigned long u3c;                // 0x3C active flag (Validate sets 1)
    float f40;                        // 0x40
    char pad44[0x04];                 // 0x44
    unsigned short s48;               // 0x48
    unsigned short s4a;               // 0x4A
    MTH_tt_Vector3 v4c;               // 0x4C
    MTH_tt_Vector3 v58;               // 0x58
    char pad64[0x04];                 // 0x64..0x67
    unsigned long u68;                // 0x68
    unsigned long u6c;                // 0x6C
    unsigned long n70;                // 0x70 edit point count (allocation of p74)
    TRG_PPt_* p74;                    // 0x74
    unsigned long n78;                // 0x78 record count (allocation of p7c)
    TRG_RRec_* p7c;                   // 0x7C
    unsigned long n80;                // 0x80 sub-entry count (allocation of p88 / p8c)
    unsigned long u84;                // 0x84
    unsigned long* p88;               // 0x88
    char* p8c;                        // 0x8C (0x3C-byte blocks, n70 of them)
    unsigned long u90;                // 0x90 (DO_NeedElem count)
    unsigned long u94;                // 0x94 (DO_NeedGeom count)
    unsigned long u98;                // 0x98
    MTH_tt_Vector3 v9c;               // 0x9C
    MTH_tt_Vector3 va8;               // 0xA8
    MTH_tt_Vector3 vb4;               // 0xB4
    MTH_tt_Vector3 vc0;               // 0xC0
    unsigned long nCC;                // 0xCC index into p74
    unsigned long nD0;                // 0xD0 index into p7c
    unsigned long nD4;                // 0xD4
    unsigned long uD8;                // 0xD8
    unsigned long uDC;                // 0xDC
    char padE0[0x04];                 // 0xE0
    unsigned long uE4;                // 0xE4
    unsigned long uE8;                // 0xE8 edit point count
    unsigned long uEC;                // 0xEC record count (p134)
    unsigned long uF0;                // 0xF0
    TRG_PPt_* pF4;                    // 0xF4 edit-profile points
    MTH_tt_Vector3 vF8;               // 0xF8
    MTH_tt_Vector3 v104;              // 0x104
    MTH_tt_Vector3 v110;              // 0x110
    MTH_tt_Vector3 v11c;              // 0x11C
    float f128;                       // 0x128
    long i12c;                        // 0x12C
    long i130;                        // 0x130
    TRG_RRec_* p134;                  // 0x134 16-byte records
    unsigned long u138;               // 0x138
    unsigned long u13c;               // 0x13C
    unsigned long u140;               // 0x140
};

// TRG: vtable (dtor at slot 0, vfill04 at 0x18), OBJ at 0x18, profiler block at 0x244.
struct TRG {
    virtual void vdtor00();
    virtual void vfill01();
    virtual void vfill02();
    virtual void vfill03();
    virtual void vfill04(TRG_Prof_* sk);
    char pad04[0x14];
    OBJ* obj;                         // 0x18
    char pad1c[0x204];                // 0x1C..0x21F
    void* p220;                       // 0x220
    char pad224[0x20];                // 0x224..0x243
    TRG_Prof_* skid;                  // 0x244

    void Profiler_Preset_Reactor();
    void Profiler_Preset_Default();
    void Profiler_Duplicate(TRG* other);
    void Profiler_Render();
    long Profiler_Validate();
    void Profiler_IFVSeti(long id, long v);
    void Profiler_IFVSetf(long id, float v);
    void Profiler_IFVSetv(long id, MTH_tt_Vector3* v);
    unsigned long* Profiler_LoadFromBuffer(unsigned long* buf, unsigned long count);
    void Profiler_CreateLineProfil(unsigned long kind);
    void Profiler_CreateCircleProfil(unsigned long kind);
    void Profiler_CopyVarsToEditProfils(unsigned long which);
    void Profiler_CreateEditProfil();
    void Profiler_SetValidate();
    void Profiler_SendtoGenerator();
    void Profiler_StartStop(unsigned long v);
    void Profiler_Preset_Change(unsigned long mode);
    void Profiler_ComputeMeshState();
    void Profiler_UpdateMecanic(float dt);
    void Profiler_Update_With_XYT();
    void Profiler_Preset_WaterFall();
    void Profiler_Preset_WaterTrail();
};


#define PP_AT(base, off) ((TRG_PPt_*)((char*)(base) + (off)))

// NONMATCHING: 99% register allocation and float constant register choice
void TRG::Profiler_Preset_Reactor() {
    char* r31 = fn_8006D108(obj, 1, 1);
    if (skid->u138 != 0) {
        skid->u18 = 0xA;
        skid->uE8 = 0xA;
        skid->uEC = 9;
        skid->uF0 = 0xA;
        Profiler_CreateLineProfil(0);
        fn_80017540(&skid->vF8, 0.0f, 0.0f, 0.0f);
        fn_80017540(&skid->v104, 0.0f, 0.0f, 0.0f);
        fn_80017540(&skid->v110, 0.0f, 0.0f, 0.0f);
        fn_80017540(&skid->v11c, 0.0f, 0.0f, 0.0f);
        skid->f128 = -1000.0f;
        skid->i12c = -1;
        skid->i130 = -1;
        skid->u13c = 1;
        Profiler_CopyVarsToEditProfils(0);
        skid->f2c = -95.0f;
        skid->f40 = 1.0f;
        fn_80017540(&skid->v30, 0.2f, 0.2f, 0.0f);
        fn_80017540(&skid->vc0, 0.0f, 0.0f, 0.0f);
        fn_80017540(&skid->v9c, 1.0f, 0.0f, 0.0f);
        fn_80017540(&skid->va8, 0.0f, 1.0f, 0.0f);
        fn_80017540(&skid->vb4, 0.0f, 0.0f, 1.0f);
        skid->u138 = 0;
        skid->u6c = 0;
    }
    if (skid->uE4 != 0) {
        MTH_M_VecCopy(&skid->vc0, (MTH_tt_Vector3*)(r31 + 0x80));
        MTH_M_VecCopy(&skid->v9c, (MTH_tt_Vector3*)(r31 + 0x40));
        MTH_M_VecCopy(&skid->va8, (MTH_tt_Vector3*)(r31 + 0x50));
        MTH_M_VecCopy(&skid->vb4, (MTH_tt_Vector3*)(r31 + 0x60));
    }
}

// NONMATCHING: 99% register allocation and float constant register choice
void TRG::Profiler_Preset_Default() {
    char* r31 = fn_8006D108(obj, 1, 1);
    if (skid->u138 != 0) {
        skid->u18 = 0xA;
        skid->uF0 = 0x14;
        skid->f14 = 1.0f;
        skid->u08 = 1;
        skid->uE4 = 1;
        Profiler_CreateCircleProfil(0);
        fn_80017540(&skid->vF8, 0.0f, 0.0f, 0.0f);
        fn_80017540(&skid->v104, 0.37f, 0.5f, 0.32f);
        fn_80017540(&skid->v110, 0.24f, 0.16f, 0.14f);
        fn_80017540(&skid->v11c, 0.0f, 226.0f, 20.0f);
        skid->f128 = -1000.0f;
        skid->i12c = -1;
        skid->i130 = -1;
        skid->u13c = 1;
        Profiler_CopyVarsToEditProfils(0);
        skid->f2c = -95.0f;
        skid->f40 = 1.0f;
        fn_80017540(&skid->v30, 0.2f, 0.2f, 0.0f);
        fn_80017540(&skid->vc0, 0.0f, 0.0f, 0.0f);
        fn_80017540(&skid->v9c, 1.0f, 0.0f, 0.0f);
        fn_80017540(&skid->va8, 0.0f, 1.0f, 0.0f);
        fn_80017540(&skid->vb4, 0.0f, 0.0f, 1.0f);
        skid->u138 = 0;
        skid->u6c = 1;
    }
    if (skid->uE4 != 0) {
        MTH_M_VecCopy(&skid->vc0, (MTH_tt_Vector3*)(r31 + 0x80));
        MTH_M_VecCopy(&skid->v9c, (MTH_tt_Vector3*)(r31 + 0x40));
        MTH_M_VecCopy(&skid->va8, (MTH_tt_Vector3*)(r31 + 0x50));
        MTH_M_VecCopy(&skid->vb4, (MTH_tt_Vector3*)(r31 + 0x60));
    }
}

// NONMATCHING: 99% one extra li (zero store not CSE'd with the counter register)
void TRG::Profiler_Duplicate(TRG* other) {
    long off = 0;
    skid->u28 = 0;
    skid->p74 = 0;
    skid->p7c = 0;
    skid->p88 = 0;
    skid->p8c = 0;
    skid->pF4 = 0;
    skid->p134 = 0;
    Profiler_CreateEditProfil();
    unsigned long i = 0;
    while (i < skid->uE8) {
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&PP_AT(skid->pF4, off)->v00, &PP_AT(other->skid->pF4, off)->v00);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&PP_AT(skid->pF4, off)->v0c, &PP_AT(other->skid->pF4, off)->v0c);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&PP_AT(skid->pF4, off)->v24, &PP_AT(other->skid->pF4, off)->v24);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&PP_AT(skid->pF4, off)->v18, &PP_AT(other->skid->pF4, off)->v18);
        __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(&PP_AT(skid->pF4, off)->v30, &PP_AT(other->skid->pF4, off)->v30);
        i += 1;
        PP_AT(skid->pF4, off)->f3c = PP_AT(other->skid->pF4, off)->f3c;
        PP_AT(skid->pF4, off)->i40 = PP_AT(other->skid->pF4, off)->i40;
        PP_AT(skid->pF4, off)->i44 = PP_AT(other->skid->pF4, off)->i44;
        off += 0x48;
    }
    unsigned long j = 0;
    long k = 0;
    while (j < skid->uEC) {
        j += 1;
        ((TRG_RRec_*)((char*)skid->p134 + k))->u0 = ((TRG_RRec_*)((char*)other->skid->p134 + k))->u0;
        ((TRG_RRec_*)((char*)skid->p134 + k))->u4 = ((TRG_RRec_*)((char*)other->skid->p134 + k))->u4;
        ((TRG_RRec_*)((char*)skid->p134 + k))->f8 = ((TRG_RRec_*)((char*)other->skid->p134 + k))->f8;
        ((TRG_RRec_*)((char*)skid->p134 + k))->fC = ((TRG_RRec_*)((char*)other->skid->p134 + k))->fC;
        k += 0x10;
    }
    p220 = skid;
    Profiler_SetValidate();
    Profiler_SendtoGenerator();
}

// ---- TRG render: raw K3D offsets (TRG+0x6C visual instance, 0x124 geometry, 0x12C K3D object, 0x228 dum object) ----
extern "C" void DO_NeedGeom__3K3DFP14K3D_tt_DumObj_UlUlUl(void* k3d, void* dum, unsigned long a, unsigned long b, unsigned long c);
extern "C" void DO_NeedElem__3K3DFP14K3D_tt_DumObj_UlUl(void* k3d, void* dum, unsigned long a, unsigned long b);
extern "C" void __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3(MTH_tt_Vector3* d, const MTH_tt_Vector3* s);
extern "C" void SynchroniseITindex__13K3D_geometricFv(void* geom);
extern "C" void DrawInitForSprites__3K3DFP18K3D_VisualInstance(void* k3d, void* vi);
extern "C" void fn_8028006C(void* k3d, void* obj);
extern "C" unsigned long GetVertexFormat__23K3D_VertexFormatManagerFUl(void* mgr, unsigned long flags, void* k3d);
extern void* lbl_8054E178;                          // K3D render root
extern float lbl_8054DBB8;                          // frame time
// 24-byte vertex record of the render index buffer (stride 0x18 at r31+0x60 -> +0x8)
struct TRG_Vtx_ {
    unsigned short h00, h02, h04, h06, h08, h0A, h0C, h0E, h10, h12, h14, h16;
};

// NONMATCHING: 85% counted-loop shape (bdnz) and register allocation in the vertex loops
void TRG::Profiler_Render() {
    char* self = (char*)this;
    switch (skid->u00) {
    case 2: Profiler_Preset_WaterTrail(); break;
    case 3: fn_80134D0C(this); break;
    case 1: Profiler_Preset_Reactor(); break;
    case 4: Profiler_Preset_Default(); break;
    case 5: Profiler_Preset_WaterFall(); break;
    }
    if (skid->u3c != 0) {
        Profiler_UpdateMecanic(lbl_8054DBB8);
        Profiler_Update_With_XYT();
        Profiler_ComputeMeshState();
        if (*(long*)(self + 0x224) == 0) {
            if (skid->u94 != 0 && skid->u90 != 0) {
                char* dum = self + 0x228;
                DO_NeedGeom__3K3DFP14K3D_tt_DumObj_UlUlUl(lbl_8054E178, dum, 1, skid->u94, skid->u98);
                DO_NeedElem__3K3DFP14K3D_tt_DumObj_UlUl(lbl_8054E178, dum, 0, skid->u90);
                char* r31 = *(char**)(dum + 0x10);
                *(unsigned short*)(*(char**)(r31 + 0x60) + 4) = 0;
                *(unsigned long*)(*(char**)(r31 + 0x60)) = skid->u90;
                *(unsigned long*)(r31 + 0x44) = 1;
                *(unsigned long*)(r31 + 0x24) = skid->u94;
                *(unsigned long*)(r31 + 0x4C) = skid->u98;
                *(unsigned long*)(r31 + 0x5C) = 1;
                *(unsigned long*)(r31 + 0x44) = 1;
                char* r30 = skid->p8c;
                unsigned long* r26 = skid->p88;
                char* r28 = *(char**)(r31 + 0x28);
                char* r27 = *(char**)(r31 + 0x34);
                unsigned long* r25 = skid->p88 + skid->n80;
                long* r23 = *(long**)(*(char**)(r31 + 0x48) + 0xC);
                while (r26 < r25) {
                    if (*r26 != 0) {
                        char* lim = skid->p8c + skid->n70 * 0x3C;
                        while (r30 < lim) {
                            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)r28, (MTH_tt_Vector3*)r30);
                            r28 += 0xC;
                            __as__14MTH_tt_Vector3FRC14MTH_tt_Vector3((MTH_tt_Vector3*)r27, (MTH_tt_Vector3*)(r30 + 0x18));
                            r27 += 0xC;
                            *r23 = *(long*)(r30 + 0x34);
                            r23 += 1;
                            r30 += 0x3C;
                        }
                    } else {
                        r30 += skid->n70 * 0x3C;
                    }
                    r26 += 1;
                }
                unsigned short s = skid->s48;
                unsigned long k = (unsigned long)s + 1;
                char* rec = (char*)skid->p7c;
                float f = 1.0f;
                char* out = *(char**)(r31 + 0x50);
                char* recEnd = (char*)skid->p7c + skid->n78 * 0x10;
                float step = 1.0f / (float)s;
                while (k != 0) {
                    k -= 1;
                    char* end16 = recEnd;
                    unsigned long ctr = ((unsigned long)(end16 + 0xF) - (unsigned long)rec) >> 4;
                    if (rec < end16) {
                        do {
                            ((float*)out)[0] = f;
                            ((float*)out)[2] = f;
                            ((float*)out)[1] = ((TRG_RRec_*)rec)->f8;
                            float t0 = ((TRG_RRec_*)rec)->fC;
                            rec += 0x10;
                            ((float*)out)[3] = t0;
                            out += 0x10;
                            ctr -= 1;
                        } while (ctr != 0);
                    }
                    f -= step;
                    rec = (char*)skid->p7c;
                }
                char* r4 = *(char**)(r31 + 0x60);
                *(unsigned long*)r4 = 0;
                char* r8 = *(char**)(r4 + 8);
                unsigned long* p88 = skid->p88;
                unsigned long* p88e = skid->p88 + skid->n80;
                unsigned long mask = *(p88e - 1);
                unsigned long var9 = 0;
                unsigned long n78 = skid->n78;
                char* recs = (char*)skid->p7c;
                char* recsEnd = (char*)skid->p7c + n78 * 0x10;
                unsigned long prev = mask;
                while (p88 < p88e) {
                    if ((*p88 & prev) != 0) {
                        char* r7 = (char*)skid->p7c;
                        if (r7 < recsEnd) {
                            unsigned long r11h = prev >> 1;
                            unsigned long ctr2 = ((unsigned long)(recsEnd + 0xF) - (unsigned long)r7) >> 4;
                            do {
                                unsigned long idx = var9 + 1;
                                TRG_Vtx_* d = (TRG_Vtx_*)r8;
                                d->h0A = 0;
                                unsigned long half = (*p88) >> 1;
                                d->h08 = 0;
                                d->h06 = 0;
                                d->h00 = (unsigned short)(half + ((TRG_RRec_*)r7)->u0);
                                d->h02 = (unsigned short)(half + ((TRG_RRec_*)r7)->u4);
                                d->h04 = (unsigned short)(r11h + ((TRG_RRec_*)r7)->u4);
                                d->h06 = (unsigned short)(var9 + (skid->n78 * 2));
                                d->h08 = (unsigned short)(var9 + (skid->n78 * 2) + 1);
                                d->h0A = (unsigned short)idx;
                                d->h16 = 0;
                                d->h14 = 0;
                                d->h12 = 0;
                                d->h0C = (unsigned short)(r11h + ((TRG_RRec_*)r7)->u4);
                                d->h0E = (unsigned short)(r11h + ((TRG_RRec_*)r7)->u0);
                                unsigned long t30 = ((TRG_RRec_*)r7)->u0;
                                r7 += 0x10;
                                d->h10 = (unsigned short)(half + t30);
                                d->h12 = (unsigned short)idx;
                                d->h14 = (unsigned short)var9;
                                unsigned long t10 = var9 + (skid->n78 * 2);
                                var9 += 2;
                                d->h16 = (unsigned short)t10;
                                r8 += 0x18;
                                *(unsigned long*)r4 = *(unsigned long*)r4 + 2;
                                ctr2 -= 1;
                            } while (ctr2 != 0);
                        }
                    } else {
                        var9 += skid->n78 * 2;
                    }
                    if (var9 == (unsigned long)(skid->s48 * skid->n78 * 2)) {
                        var9 = 0;
                    }
                    prev = *p88;
                    p88 += 1;
                }
                SynchroniseITindex__13K3D_geometricFv(r31);
                DrawInitForSprites__3K3DFP18K3D_VisualInstance(lbl_8054E178, self + 0x6C);
                fn_8028006C(lbl_8054E178, *(void**)(self + 0x12C));
                if (*(long*)(self + 0x1B4) == 0) {
                    void** vt = *(void***)r31;
                    unsigned long fl = ((unsigned long (*)(void*))vt[8])(r31) | 0x1000;
                    *(unsigned long*)(self + 0x1B4) = GetVertexFormat__23K3D_VertexFormatManagerFUl(*(void**)((char*)lbl_8054E178 + 0x19E58), fl, lbl_8054E178);
                }
                char* r3c = *(char**)(self + 0x12C);
                *(char**)(self + 0x124) = r31;
                *(unsigned long*)(self + 0x7C) = 0x2002;
                if (r3c != 0) {
                    char* r3d = *(char**)(r3c + 4);
                    if (r3d != 0) {
                        *(unsigned long*)(self + 0x7C) = *(unsigned long*)(r3d + 0x18);
                    }
                }
                *(char**)(self + 0x124) = r31;
            }
        }
    }
}

long TRG::Profiler_Validate() {
    if (skid->u3c != 0) return 0;
    if (skid->n70 == 0) return 0;
    if (skid->n78 == 0) return 0;
    if (skid->n80 == 0) return 0;
    if (skid->p7c != 0) fn_800403C4(lbl_804A807C, skid->p7c);
    if (skid->p8c != 0) fn_800403C4(lbl_804A807C, skid->p8c);
    if (skid->p88 != 0) fn_800403C4(lbl_804A807C, skid->p88);
    if (skid->p74 != 0) fn_800403C4(lbl_804A807C, skid->p74);
    skid->p7c = (TRG_RRec_*)fn_8001CBD8(lbl_804A807C, skid->n78 * 0x10);
    memset_generic(skid->p7c, 0, skid->n78 * 0x10);
    skid->p74 = (TRG_PPt_*)fn_8001CBD8(lbl_804A807C, skid->n70 * 0x48);
    memset_generic(skid->p74, 0, skid->n70 * 0x48);
    skid->p88 = (unsigned long*)fn_8001CBD8(lbl_804A807C, skid->n80 * 4);
    memset_generic(skid->p88, 0, skid->n80 * 4);
    skid->p8c = (char*)fn_8001CBD8(lbl_804A807C, skid->n70 * (skid->n80 * 0x3C));
    memset_generic(skid->p8c, 0, skid->n70 * (skid->n80 * 0x3C));
    TRG_Prof_* sk = skid;
    sk->u3c = 1;
    vfill04(sk);
    return 1;
}

void TRG::Profiler_IFVSeti(long id, long v) {
    switch (id) {
    case 0x64: skid->n70 = v; Profiler_Validate(); break;
    case 0x65: skid->n78 = v; Profiler_Validate(); break;
    case 0x66:
        skid->n80 = v;
        skid->nD4 = 0xFF / (unsigned long)v;
        if (skid->nD4 == 0) skid->nD4 = 1;
        if (skid->nD4 >= 0x7F) skid->nD4 = 0x7F;
        skid->nD4 = skid->nD4 << 24;
        Profiler_Validate();
        break;
    case 0x67: Profiler_StartStop(v); break;
    case 0x68: skid->nCC = v; break;
    case 0x69: skid->nD0 = v; break;
    case 0x6A: ((TRG_RRec_*)((char*)skid->p7c + skid->nD0 * 16))->u0 = v; break;
    case 0x6B: ((TRG_RRec_*)((char*)skid->p7c + skid->nD0 * 16))->u4 = v; break;
    case 0x6C: break;
    case 0x6D: PP_AT(skid->p74, skid->nCC * 0x48)->i40 = v; break;
    case 0x6E: PP_AT(skid->p74, skid->nCC * 0x48)->i44 = v; break;
    case 0x6F: skid->s48 = (unsigned short)v; break;
    case 0x70: skid->s4a = (unsigned short)v; break;
    }
}

void TRG::Profiler_IFVSetf(long id, float v) {
    switch (id) {
    case 0x64: skid->f2c = v; break;
    case 0x65: ((TRG_RRec_*)((char*)skid->p7c + skid->nD0 * 16))->f8 = v; break;
    case 0x66: ((TRG_RRec_*)((char*)skid->p7c + skid->nD0 * 16))->fC = v; break;
    case 0x67: PP_AT(skid->p74, skid->nCC * 0x48)->f3c = v; break;
    case 0x68: skid->f40 = v; break;
    }
}

void TRG::Profiler_IFVSetv(long id, MTH_tt_Vector3* v) {
    switch (id) {
    case 0x64: MTH_M_VecCopy(&PP_AT(skid->p74, skid->nCC * 0x48)->v00, v); break;
    case 0x65: MTH_M_VecCopy(&PP_AT(skid->p74, skid->nCC * 0x48)->v0c, v); break;
    case 0x66: MTH_M_VecCopy(&skid->v30, v); break;
    case 0x67: MTH_M_VecCopy(&skid->v9c, v); break;
    case 0x68: MTH_M_VecCopy(&skid->va8, v); break;
    case 0x69: MTH_M_VecCopy(&skid->vb4, v); break;
    case 0x6A: MTH_M_VecCopy(&skid->vc0, v); break;
    case 0x6B: MTH_M_VecCopy(&PP_AT(skid->p74, skid->nCC * 0x48)->v18, v); break;
    case 0x6C: MTH_M_VecCopy(&PP_AT(skid->p74, skid->nCC * 0x48)->v24, v); break;
    }
}

// NONMATCHING: 97% register allocation (this kept in r29 instead of r30)
unsigned long* TRG::Profiler_LoadFromBuffer(unsigned long* buf, unsigned long count) {
    unsigned long* sp8 = buf;
    if (count >= 0xA) {
        skid->u140 = fn_8002CCDC(&sp8, 2, 0, 0);
        if (skid->u140 >= 1) {
            Profiler_Preset_Change(fn_8002CCDC(&sp8, 2, 0, 0));
            fn_8002CE84(&skid->v30, &sp8, 2, 0);
            skid->f2c = fn_8002CE54(&sp8, 2, 0);
            skid->f40 = fn_8002CE54(&sp8, 2, 0);
            fn_8002CE84(&skid->v4c, &sp8, 2, 0);
            fn_8002CF88(&skid->v58, &sp8, 2, 0);
            fn_8002CE84(&skid->v9c, &sp8, 2, 0);
            fn_8002CE84(&skid->va8, &sp8, 2, 0);
            fn_8002CE84(&skid->vb4, &sp8, 2, 0);
            fn_8002CE84(&skid->vc0, &sp8, 2, 0);
            *(short*)&skid->s48 = fn_8002CC1C(&sp8, 2, 0);
            skid->uE4 = fn_8002CCDC(&sp8, 2, 0, 0);
            skid->u68 = fn_8002CCDC(&sp8, 2, 0, 0);
            skid->u6c = fn_8002CCDC(&sp8, 2, 0, 0);
            skid->uF0 = fn_8002CCDC(&sp8, 2, 0, 0);
            skid->uEC = fn_8002CCDC(&sp8, 2, 0, 0);
            skid->uE8 = fn_8002CCDC(&sp8, 2, 0, 0);
            Profiler_CreateEditProfil();
            unsigned long j = 0;
            long off = 0;
            while (j < skid->uE8) {
                fn_8002CE84(&PP_AT(skid->pF4, off)->v00, &sp8, 2, 0);
                fn_8002CE84(&PP_AT(skid->pF4, off)->v0c, &sp8, 2, 0);
                fn_8002CE84(&PP_AT(skid->pF4, off)->v24, &sp8, 2, 0);
                fn_8002CE84(&PP_AT(skid->pF4, off)->v18, &sp8, 2, 0);
                fn_8002CE84(&PP_AT(skid->pF4, off)->v30, &sp8, 2, 0);
                PP_AT(skid->pF4, off)->f3c = fn_8002CE54(&sp8, 2, 0);
                fn_8002CCDC(&sp8, 2, 0, 0);
                j += 1;
                PP_AT(skid->pF4, off)->i40 = fn_80026B40();
                fn_8002CCDC(&sp8, 2, 0, 0);
                PP_AT(skid->pF4, off)->i44 = fn_80026B40();
                off += 0x48;
            }
            unsigned long k = 0;
            long rec = 0;
            while (k < skid->uEC) {
                ((TRG_RRec_*)((char*)skid->p134 + rec))->u0 = fn_8002CCDC(&sp8, 2, 0, 0);
                ((TRG_RRec_*)((char*)skid->p134 + rec))->u4 = fn_8002CCDC(&sp8, 2, 0, 0);
                ((TRG_RRec_*)((char*)skid->p134 + rec))->f8 = fn_8002CE54(&sp8, 2, 0);
                k += 1;
                ((TRG_RRec_*)((char*)skid->p134 + rec))->fC = fn_8002CE54(&sp8, 2, 0);
                rec += 0x10;
            }
        }
    }
    Profiler_SetValidate();
    Profiler_SendtoGenerator();
    return sp8;
}

// ---- ViD render-params loaders (non-static members: r3 = this, r4 = params, next = cursor) ----

extern "C" void fn_8006D598(const char* msg);                                  // WAR debug message
extern "C" void fn_80083024(const char* fmt, ...);                             // FAT/WAR debug message
extern "C" long BIG_b_IsBinaryData__Fv();
extern "C" void fn_80079810(void* self, void* p);                              // render-params defaults
extern "C" unsigned char fn_8002C964(void* cur, long kind, long flags);        // read u8
extern "C" long fn_80026B40();                                                 // read s32 (no cursor)
extern char* lbl_8054DD80;                                                     // global (+0x404 flags)

struct K3D_tt_CullingParams {
    float farPlane;                   // 0x00
    float nearPlane;                  // 0x04
    float focal;                      // 0x08
    float cullDist;                   // 0x0C
    unsigned char c10, c11, c12, c13; // 0x10
    float f14;                        // 0x14
    float f18;                        // 0x18
    float sdw1;                       // 0x1C
    float sdw2;                       // 0x20
};
struct K3D_tt_Fog_ {                  // 0x3C bytes
    unsigned long w00;                // 0x00
    float f04;                        // 0x04
    float f08;                        // 0x08
    unsigned long color0C;            // 0x0C
    float f10, f14, f18, f1C, f20;    // 0x10..0x20
    unsigned long w24, w28, w2C, w30; // 0x24..0x30
    float f34;                        // 0x34
    float f38;                        // 0x38
};
struct K3D_tt_WiiGlow {               // 0x10 bytes
    unsigned long w0;                 // 0x00
    unsigned long w4;                 // 0x04
    float f8;                         // 0x08
    float fC;                         // 0x0C
};
struct K3D_tt_CartoonParams {         // 0x38 bytes
    float f00, f04, f08, f0C, f10, f14;   // 0x00..0x14
    unsigned long u18, u1C, u20, u24, u28, u2C, u30, u34;  // 0x18..0x34
};
struct K3D_tt_WiiParams { unsigned long w0; };   // 4 bytes

// render parameters (0xE4 bytes)
struct K3D_tt_RenderParams {
    unsigned char b0, b1, b2, b3;     // 0x00
    unsigned long bgColor;            // 0x04
    unsigned long ambient;            // 0x08
    unsigned long ambient2;           // 0x0C
    unsigned long color10;            // 0x10
    K3D_tt_CullingParams culling;     // 0x14
    K3D_tt_Fog_ fog;                  // 0x38
    K3D_tt_WiiGlow glow;              // 0x74
    K3D_tt_CartoonParams cartoon;     // 0x84
    K3D_tt_WiiParams wii;             // 0xBC
    float layerAlpha[8];              // 0xC0
    unsigned char bE0, bE1;           // 0xE0
};

class ViD {
public:
    void ResetRenderParams_All(K3D_tt_RenderParams* p);
    void ResetRenderParams_Culling(K3D_tt_CullingParams* p);
    void ResetRenderParams_WiiGlow(K3D_tt_WiiGlow* p);
    void ResetRenderParams_Cartoon(K3D_tt_CartoonParams* p);
    void ResetRenderParams_Wii(K3D_tt_WiiParams* p);
    unsigned long* pu32_LoadRenderParams_AO_Dummy(unsigned long* cur);
    unsigned long* pu32_LoadRenderParams_Culling(K3D_tt_CullingParams* p, unsigned long* cur);
    unsigned long* pu32_LoadRenderParams_Fog(K3D_tt_Fog_* p, unsigned long* cur);
    unsigned long* pu32_LoadRenderParams_Hdr_Dummy(unsigned long* cur);
    unsigned long* pu32_LoadRenderParams_AA_Dummy(unsigned long* cur);
    unsigned long* pu32_LoadRenderParams_Deferred_Dummy(unsigned long* cur);
    unsigned long* pu32_LoadRenderParams_WiiGlow(K3D_tt_WiiGlow* p, unsigned long* cur);
    unsigned long* pu32_LoadRenderParams_Cartoon(K3D_tt_CartoonParams* p, unsigned long* cur);
    unsigned long* pu32_LoadRenderParams_Wii(K3D_tt_WiiParams* p, unsigned long* cur);
    unsigned long* pu32_LoadRenderParams_PostProprocessRenderer_Dummy(unsigned long* cur);
    unsigned long* pu32_SkipOldRenderParams(K3D_tt_RenderParams* p, unsigned long* cur, unsigned long& ver);
};

extern "C" unsigned long fn_8002CCDC(void* cur, long kind, long flags, long pad);
extern "C" float fn_8002CE54(void* cur, long kind, long flags);
extern "C" void fn_8002CF88(MTH_tt_Vector3* d, void* cur, long kind, long flags);

#define RP_WAR_FMT "[ViD]FAT4022: Can't load render params (%s), too recent for this LyN version (data version: %d, max supported: %d). \n"

// 80136590: AO (old) block, version 0 or 1 (one u32 read then 3 discarded values)
unsigned long* ViD::pu32_LoadRenderParams_AO_Dummy(unsigned long* cur) {
    unsigned long* sp8 = cur;
    unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
    if (v > 1) {
        fn_80083024(RP_WAR_FMT, "AO", v, 1);
        return 0;
    }
    fn_8002CCDC(&sp8, 2, 0, 0);
    fn_8002CE54(&sp8, 2, 0);
    fn_8002CCDC(&sp8, 2, 0, 0);
    return sp8;
}

// 8013662C: culling block (version 0..5)
unsigned long* ViD::pu32_LoadRenderParams_Culling(K3D_tt_CullingParams* p, unsigned long* cur) {
    unsigned long* sp8 = cur;
    unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
    if (v > 5) {
        fn_80083024(RP_WAR_FMT, "Culling", v, 5);
        return 0;
    }
    p->farPlane = fn_8002CE54(&sp8, 2, 0);
    if (v >= 3) {
        p->nearPlane = fn_8002CE54(&sp8, 2, 0);
    }
    p->focal = fn_8002CE54(&sp8, 2, 0);
    p->cullDist = fn_8002CE54(&sp8, 2, 0);
    p->c10 = fn_8002C964(&sp8, 2, 0);
    p->c11 = fn_8002C964(&sp8, 2, 0);
    p->c12 = fn_8002C964(&sp8, 2, 0);
    p->c13 = fn_8002C964(&sp8, 2, 0);
    p->f14 = fn_8002CE54(&sp8, 2, 0);
    p->f18 = fn_8002CE54(&sp8, 2, 0);
    if (v >= 2) {
        p->sdw1 = fn_8002CE54(&sp8, 2, 0);
        p->sdw2 = fn_8002CE54(&sp8, 2, 0);
    } else {
        p->sdw1 = 0.0f;
        p->sdw2 = 0.0f;
    }
    if (v == 4) {
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
    }
    return sp8;
}

// 801367E0: fog block (version 0..1)
unsigned long* ViD::pu32_LoadRenderParams_Fog(K3D_tt_Fog_* p, unsigned long* cur) {
    unsigned long* sp8 = cur;
    unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
    if (v > 1) {
        fn_80083024(RP_WAR_FMT, "Fog", v, 1);
        return 0;
    }
    p->w00 = fn_8002CCDC(&sp8, 2, 0, 0);
    fn_8002CCDC(&sp8, 2, 0, 0);
    p->color0C = fn_80026B40();
    p->f04 = fn_8002CE54(&sp8, 2, 0);
    p->f08 = fn_8002CE54(&sp8, 2, 0);
    p->f10 = fn_8002CE54(&sp8, 2, 0);
    p->f14 = fn_8002CE54(&sp8, 2, 0);
    p->f18 = fn_8002CE54(&sp8, 2, 0);
    p->f1C = fn_8002CE54(&sp8, 2, 0);
    p->f20 = fn_8002CE54(&sp8, 2, 0);
    p->w24 = fn_8002CCDC(&sp8, 2, 0, 0);
    p->w28 = fn_8002CCDC(&sp8, 2, 0, 0);
    p->w2C = fn_8002CCDC(&sp8, 2, 0, 0);
    p->w30 = fn_8002CCDC(&sp8, 2, 0, 0);
    p->f34 = fn_8002CE54(&sp8, 2, 0);
    p->f38 = fn_8002CE54(&sp8, 2, 0);
    return sp8;
}

// 80136998: HDR dummy (version 0..6)
unsigned long* ViD::pu32_LoadRenderParams_Hdr_Dummy(unsigned long* cur) {
    unsigned long* sp8 = cur;
    unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
    if (v > 6) {
        fn_80083024(RP_WAR_FMT, "Hdr", v, 6);
        return 0;
    }
    fn_8002CCDC(&sp8, 2, 0, 0);
    fn_8002CE54(&sp8, 2, 0);
    fn_8002CE54(&sp8, 2, 0);
    fn_8002CE54(&sp8, 2, 0);
    fn_8002CE54(&sp8, 2, 0);
    fn_8002CE54(&sp8, 2, 0);
    if (v >= 6) {
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
    }
    fn_8002CE54(&sp8, 2, 0);
    if (BIG_b_IsBinaryData__Fv() == 0) {
        fn_8002CF88(0, &sp8, 2, 0);
        fn_8002CF88(0, &sp8, 2, 0);
        fn_8002CF88(0, &sp8, 2, 0);
    }
    fn_8002CCDC(&sp8, 2, 0, 0);
    fn_8002CE54(&sp8, 2, 0);
    fn_8002CE54(&sp8, 2, 0);
    fn_8002CE54(&sp8, 2, 0);
    fn_8002CE54(&sp8, 2, 0);
    fn_8002CE54(&sp8, 2, 0);
    fn_8002CE54(&sp8, 2, 0);
    if (BIG_b_IsBinaryData__Fv() == 0) {
        fn_8002CF88(0, &sp8, 2, 0);
    }
    return sp8;
}

// 80136B90: AA dummy (version 0..2)
unsigned long* ViD::pu32_LoadRenderParams_AA_Dummy(unsigned long* cur) {
    unsigned long* sp8 = cur;
    unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
    if (v > 2) {
        fn_80083024(RP_WAR_FMT, "AA", v, 2);
        return 0;
    }
    fn_8002CCDC(&sp8, 2, 0, 0);
    fn_8002CCDC(&sp8, 2, 0, 0);
    if (v > 1) {
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
    }
    return sp8;
}

// 80136C90: deferred dummy (version 0..1)
unsigned long* ViD::pu32_LoadRenderParams_Deferred_Dummy(unsigned long* cur) {
    unsigned long* sp8 = cur;
    unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
    if (v > 1) {
        fn_80083024(RP_WAR_FMT, "Deferred", v, 1);
        return 0;
    }
    fn_8002CCDC(&sp8, 2, 0, 0);
    fn_8002CCDC(&sp8, 2, 0, 0);
    fn_8002CE54(&sp8, 2, 0);
    return sp8;
}

// 80136D30: wii glow block (version 0..2), fC clamped to 0.25
unsigned long* ViD::pu32_LoadRenderParams_WiiGlow(K3D_tt_WiiGlow* p, unsigned long* cur) {
    unsigned long* sp8 = cur;
    unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
    if (v > 2) {
        fn_80083024(RP_WAR_FMT, "WiiGlow", v, 2);
        return 0;
    }
    p->w0 = fn_8002CCDC(&sp8, 2, 0, 0);
    if (v < 2) {
        p->w4 = 0;
    } else {
        p->w4 = fn_8002CCDC(&sp8, 2, 0, 0);
    }
    p->fC = fn_8002CE54(&sp8, 2, 0);
    p->f8 = fn_8002CE54(&sp8, 2, 0);
    if (p->fC > 0.25f) {
        p->fC = 0.25f;
    }
    return sp8;
}

// 80136E2C: cartoon block (version 0..2)
unsigned long* ViD::pu32_LoadRenderParams_Cartoon(K3D_tt_CartoonParams* p, unsigned long* cur) {
    unsigned long* sp8 = cur;
    unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
    if (v > 2) {
        fn_80083024(RP_WAR_FMT, "Cartoon", v, 2);
        return 0;
    }
    p->u30 = fn_8002CCDC(&sp8, 2, 0, 0);
    p->u18 = fn_8002CCDC(&sp8, 2, 0, 0);
    p->u1C = fn_8002CCDC(&sp8, 2, 0, 0);
    p->u20 = fn_8002CCDC(&sp8, 2, 0, 0);
    p->u24 = fn_8002CCDC(&sp8, 2, 0, 0);
    p->u28 = fn_8002CCDC(&sp8, 2, 0, 0);
    p->u2C = fn_8002CCDC(&sp8, 2, 0, 0);
    p->f00 = fn_8002CE54(&sp8, 2, 0);
    p->f04 = fn_8002CE54(&sp8, 2, 0);
    p->f08 = fn_8002CE54(&sp8, 2, 0);
    p->f0C = fn_8002CE54(&sp8, 2, 0);
    p->f10 = fn_8002CE54(&sp8, 2, 0);
    if (v > 1) {
        p->f14 = fn_8002CE54(&sp8, 2, 0);
    }
    return sp8;
}

// 80136FC8: wii block (version 0..1)
unsigned long* ViD::pu32_LoadRenderParams_Wii(K3D_tt_WiiParams* p, unsigned long* cur) {
    unsigned long* sp8 = cur;
    unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
    if (v > 1) {
        fn_80083024(RP_WAR_FMT, "Wii", v, 1);
        return 0;
    }
    p->w0 = fn_8002CCDC(&sp8, 2, 0, 0);
    return sp8;
}

// 80137050: post-processing renderer dummy (version 0..6)
// NONMATCHING: 99% register allocation
unsigned long* ViD::pu32_LoadRenderParams_PostProprocessRenderer_Dummy(unsigned long* cur) {
    unsigned long* sp8 = cur;
    unsigned long v = fn_8002CCDC(&sp8, 2, 0, 0);
    if (v > 6) {
        fn_80083024(RP_WAR_FMT, "PostProprocessRenderer", v, 6);
        return 0;
    }
    fn_8002CCDC(&sp8, 2, 0, 0);
    if (v >= 5) {
        fn_8002CCDC(&sp8, 2, 0, 0);
    }
    fn_8002CCDC(&sp8, 2, 0, 0);
    fn_8002CCDC(&sp8, 2, 0, 0);
    for (unsigned long i = 0; i < 4; i++) {
        fn_8002CE54(&sp8, 2, 0);
    }
    for (unsigned long i = 0; i < 4; i++) {
        fn_8002CE54(&sp8, 2, 0);
    }
    fn_8002CE54(&sp8, 2, 0);
    if (v >= 1) {
        for (unsigned long i = 0; i < 2; i++) {
            fn_8002CE54(&sp8, 2, 0);
        }
    }
    if (v >= 4) {
        fn_8002CCDC(&sp8, 2, 0, 0);
        fn_8002CCDC(&sp8, 2, 0, 0);
        fn_8002CCDC(&sp8, 2, 0, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
    }
    if (v >= 2) {
        fn_8002CCDC(&sp8, 2, 0, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
    }
    if (v >= 3) {
        fn_8002CCDC(&sp8, 2, 0, 0);
        for (unsigned long i = 0; i < 4; i++) {
            fn_8002CCDC(&sp8, 2, 0, 0);
        }
    }
    if (v >= 6) {
        fn_8002CE54(&sp8, 2, 0);
    }
    return sp8;
}

// 8013731C: reset every sub-block of a render-params record
void ViD::ResetRenderParams_All(K3D_tt_RenderParams* p) {
    fn_80079810(this, p);
    ResetRenderParams_Culling((K3D_tt_CullingParams*)((char*)p + 0x14));
    ResetRenderParams_WiiGlow((K3D_tt_WiiGlow*)((char*)p + 0x74));
    ResetRenderParams_Cartoon((K3D_tt_CartoonParams*)((char*)p + 0x84));
    ResetRenderParams_Wii((K3D_tt_WiiParams*)((char*)p + 0xBC));
}

// 8013737C: skip a pre-current render-params record, reads its version into *ver
// NONMATCHING: 99% comparison against 0x3F220000 folded differently (addis)
unsigned long* ViD::pu32_SkipOldRenderParams(K3D_tt_RenderParams* p, unsigned long* cur, unsigned long& ver) {
    unsigned long* sp8 = cur;
    for (unsigned long i = 0; i < 8; i++) {
        fn_8002CCDC(&sp8, 2, 0, 0);
    }
    ver = fn_8002CCDC(&sp8, 2, 0, 0);
    if (ver >= 2) {
        fn_8002CCDC(&sp8, 2, 0, 0);
        fn_8002CCDC(&sp8, 2, 0, 0);
        if (ver >= 3) {
            fn_8002CCDC(&sp8, 2, 0, 0);
        }
        if (ver >= 6) {
            fn_8002CCDC(&sp8, 2, 0, 0);
        }
        if (ver >= 7) {
            fn_8002CCDC(&sp8, 2, 0, 0);
        }
        if (ver >= 5) {
            fn_8002CCDC(&sp8, 2, 0, 0);
        }
        if (ver >= 0xC) {
            fn_8002CCDC(&sp8, 2, 0, 0);
        }
        if (ver >= 0xF) {
            fn_8002CCDC(&sp8, 2, 0, 0);
        }
        if (ver >= 0xA) {
            for (unsigned long i = 0; i < 7; i++) {
                fn_8002CCDC(&sp8, 2, 0, 0);
            }
            if (ver < 0xB) {
                for (unsigned long i = 0; i < 3; i++) {
                    fn_8002CCDC(&sp8, 2, 0, 0);
                }
            }
            for (unsigned long i = 0; i < 3; i++) {
                fn_8002CCDC(&sp8, 2, 0, 0);
            }
        }
    }
    if (ver >= 4) {
        unsigned long v5;
        unsigned long t5 = fn_8002CCDC(&sp8, 2, 0, 0);
        if (t5 + 0x3F220000UL == 0xFFFFC0DEUL) {
            v5 = fn_8002CCDC(&sp8, 2, 0, 0);
            fn_8002CCDC(&sp8, 2, 0, 0);
        } else {
            v5 = 0;
        }
        if (v5 < 2) {
            fn_8002CCDC(&sp8, 2, 0, 0);
        }
        if (v5 != 0) {
            fn_8002C964(&sp8, 2, 0);
            fn_8002C964(&sp8, 2, 0);
            fn_8002CCDC(&sp8, 2, 0, 0);
            fn_8002CCDC(&sp8, 2, 0, 0);
            if (v5 >= 3) {
                fn_8002CCDC(&sp8, 2, 0, 0);
                fn_8002CCDC(&sp8, 2, 0, 0);
            }
        }
    }
    unsigned long v0 = ver;
    if (v0 > 7) {
        if (v0 != 8) {
            fn_8002CCDC(&sp8, 2, 0, 0);
        }
        for (unsigned long i = 0; i < 6; i++) {
            fn_8002CCDC(&sp8, 2, 0, 0);
        }
        for (unsigned long i = 0; i < 9; i++) {
            fn_8002CCDC(&sp8, 2, 0, 0);
        }
    }
    if (ver >= 0xD) {
        for (unsigned long i = 0; i < 3; i++) {
            fn_8002CCDC(&sp8, 2, 0, 0);
        }
    }
    if (ver >= 0xE) {
        for (unsigned long i = 0; i < 4; i++) {
            fn_8002CCDC(&sp8, 2, 0, 0);
        }
    }
    return sp8;
}

// 80137728: load one render-params record of version *ver (the current loader)
// NONMATCHING: 93% message block base address CSE (one lis for all strings) and register allocation
extern "C" unsigned long* fn_80137728(ViD* self, K3D_tt_RenderParams* p, unsigned long* cur, unsigned long* ver) {
    unsigned long* sp8 = cur;
    unsigned long t = fn_8002CCDC(&sp8, 2, 0, 0);
    *ver = t;
    if ((unsigned long)(t - 0xA) > 0x59) {
        if (t > 9) {
            *ver = 0;
        }
    } else {
        fn_80083024(RP_WAR_FMT, "Main version", t, 9);
    }
    if (*ver < 1) {
        unsigned long* r = self->pu32_SkipOldRenderParams(p, sp8, *ver);
        sp8 = r;
        self->ResetRenderParams_All(p);
        fn_8006D598("[ViD]WAR4020: RenderParams in old format has been reseted");
        return r;
    }
    p->b0 = fn_8002C964(&sp8, 2, 0);
    p->b1 = fn_8002C964(&sp8, 2, 0);
    p->b2 = fn_8002C964(&sp8, 2, 0);
    p->b3 = fn_8002C964(&sp8, 2, 0);
    fn_8002CCDC(&sp8, 2, 0, 0);
    p->bgColor = fn_80026B40();
    fn_8002CCDC(&sp8, 2, 0, 0);
    p->ambient = fn_80026B40();
    fn_8002CCDC(&sp8, 2, 0, 0);
    p->ambient2 = fn_80026B40();
    if (*ver != 7 && (*ver != 6 || (*(unsigned long*)(lbl_8054DD80 + 0x404) & 1) == 0)) {
        fn_8002CCDC(&sp8, 2, 0, 0);
        p->color10 = fn_80026B40();
    }
    unsigned long v2 = *ver;
    if (v2 >= 5 && (v2 != 6 || (*(unsigned long*)(lbl_8054DD80 + 0x404) & 1) == 0)) {
        p->bE0 = fn_8002C964(&sp8, 2, 0);
        unsigned char e1 = fn_8002C964(&sp8, 2, 0);
        p->bE1 = e1;
        if ((p->bE0 | e1) != 0) {
            fn_8006D598("[ViD]WAR4026: RenderParams use deprecated light control data, set \"Light mask off\" and \"Light mask on\" to 0.\n");
        }
    }
    if (*ver >= 9) {
        for (unsigned long i = 0; i < 8; i++) {
            p->layerAlpha[i] = fn_8002CE54(&sp8, 2, 0);
        }
    }
    if (*ver < 5) {
        sp8 = self->pu32_LoadRenderParams_AO_Dummy(sp8);
        if (sp8 == 0) {
            return 0;
        }
    }
    sp8 = self->pu32_LoadRenderParams_Culling(&p->culling, sp8);
    if (sp8 == 0) {
        return 0;
    }
    unsigned long* cur2 = self->pu32_LoadRenderParams_Fog(&p->fog, sp8);
    sp8 = cur2;
    if (cur2 == 0) {
        return 0;
    }
    if (*ver < 5) {
        cur2 = self->pu32_LoadRenderParams_Hdr_Dummy(sp8);
        sp8 = cur2;
        if (cur2 == 0) {
            return 0;
        }
    }
    if (*ver < 5) {
        cur2 = self->pu32_LoadRenderParams_AA_Dummy(sp8);
        sp8 = cur2;
        if (cur2 == 0) {
            return 0;
        }
    }
    if (*ver < 5) {
        cur2 = self->pu32_LoadRenderParams_Deferred_Dummy(sp8);
        sp8 = cur2;
        if (cur2 == 0) {
            return 0;
        }
    }
    cur2 = self->pu32_LoadRenderParams_WiiGlow(&p->glow, cur2);
    sp8 = cur2;
    if (cur2 == 0) {
        return 0;
    }
    if (*ver > 1) {
        cur2 = self->pu32_LoadRenderParams_Cartoon(&p->cartoon, cur2);
        sp8 = cur2;
        if (cur2 == 0) {
            return 0;
        }
    }
    if (*ver > 2) {
        cur2 = self->pu32_LoadRenderParams_Wii(&p->wii, cur2);
        sp8 = cur2;
        if (cur2 == 0) {
            return 0;
        }
    }
    if (*ver == 4) {
        cur2 = self->pu32_LoadRenderParams_PostProprocessRenderer_Dummy(cur2);
        if (cur2 == 0) {
            return 0;
        }
    }
    return cur2;
}

// 80137B4C: find or create the object for a LOA key, then resolve the key (LOA_ResolveKey tail call)
extern "C" char* fn_80007368(void* heap);                                          // heap entry (+0x20 count, +0x24 user word)
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* user);
extern "C" long fn_8006F374(void* tab, unsigned long n);                           // grow table
extern "C" void* fn_8011326C(void* elem, void* tab);
extern "C" void* __ct__3OBJFv(void* p);                                            // OBJ::OBJ()
extern "C" void fn_80025230(void* cont, void* elem);                               // container push
extern "C" long LOA_pt_KeySearchAddress__FUlUl(unsigned long key, unsigned long flag);
extern "C" void LOA_AddAddress__FUlPv(unsigned long key, void* obj);
extern "C" void LOA_ResolveKey__FP3BIGPUlUlPc(void* big, unsigned long* key, unsigned long x, char* name);

struct LOA_Tab_ {
    char** data;                      // 0x00
    unsigned long count;              // 0x04
    unsigned long cap;                // 0x08
    unsigned long nRec;               // 0x0C records per block (stride 0x9C)
    unsigned long align;              // 0x10
};
extern LOA_Tab_* lbl_8054DD94;

// NONMATCHING: 82% allocator/table code from m2c, loop shape and callee argument order unverified
extern "C" void fn_80137B4C(char* self, void* big, unsigned long* key, unsigned long x, char* name) {
    unsigned long t8 = *key;
    if ((t8 >> 24) == 2 && LOA_pt_KeySearchAddress__FUlUl(t8, 0) == 0) {
        char* e = fn_80007368(lbl_804A807C);
        *(long*)(e + 0x24) = 1;
        unsigned long r24 = 0;
        long r30 = 0;
        long idx = *(long*)(e + 0x20) + 1;
        *(long*)(e + 0x20) = idx;
        *(long*)(e + idx * 4) = 1;
        LOA_Tab_* tab = lbl_8054DD94;
        void* found = 0;
        for (;;) {
            if (r24 >= tab->count) {
                unsigned long al = tab->align;
                unsigned long r6 = 0x10 - ((0x10 / al) * al);
                unsigned long pad = (r6 != 0) ? (al - r6) : 0;
                unsigned long r22 = pad + 0x10;
                unsigned long size = r22 + tab->nRec * 0x9C;
                char* blk = (char*)fn_800401B0(lbl_804A807C, size, al, *(void**)(fn_80007368(lbl_804A807C) + 0x24));
                if (blk != 0) {
                    unsigned long n = tab->nRec;
                    char* recs = blk + r22;
                    ((unsigned long*)blk)[0] = 0;
                    ((unsigned long*)blk)[1] = n;
                    ((unsigned long*)blk)[2] = 0;
                    ((char**)blk)[3] = (recs != 0) ? recs : blk + 0x10;
                    char* w = ((char**)blk)[3];
                    unsigned long ctr = n - 1;
                    if (n - 1 > 0) {
                        unsigned long k = 0;
                        do {
                            *(long*)w = k + 1;
                            w += 0x9C;
                            k += 1;
                            ctr -= 1;
                        } while (ctr != 0);
                    }
                    *(long*)w = -1;
                }
                long grow;
                if (tab->data == 0 || tab->count == tab->cap) {
                    unsigned long c = tab->cap;
                    unsigned long c2 = c * 2;
                    unsigned long nc = ((c * 3) >> 1) + 4;
                    if (nc > c2) nc = c2;
                    if (nc < 4) nc = 4;
                    grow = fn_8006F374(tab, nc);
                } else {
                    grow = 1;
                }
                if (grow != 0) {
                    tab->data[tab->count] = blk;
                    unsigned long c3 = tab->count + 1;
                    if (c3 > tab->cap) {
                        fn_8006F374(tab, c3);
                    }
                    tab->count = c3;
                }
                found = fn_8011326C(tab->data[tab->count - 1], tab->data);
                break;
            }
            found = fn_8011326C(*(char**)((char*)tab->data + r30), tab->data);
            if (found != 0) {
                break;
            }
            r24 += 1;
            r30 += 4;
        }
        if (found != 0) {
            found = __ct__3OBJFv(found);
        }
        void* sp8 = found;
        char* e2 = fn_80007368(lbl_804A807C);
        long c = *(long*)(e2 + 0x20);
        if (c == 0) {
            *(long*)(e2 + 0x24) = 0;
            *(long*)(e2 + 0x20) = -1;
        } else {
            *(long*)(e2 + 0x20) = c - 1;
            *(long*)(e2 + 0x24) = *(long*)(e2 + (c - 1) * 4);
        }
        LOA_AddAddress__FUlPv(*key, sp8);
        fn_80025230(self + 0x4188, &sp8);
    }
    LOA_ResolveKey__FP3BIGPUlUlPc(big, key, x, name);
}
