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
