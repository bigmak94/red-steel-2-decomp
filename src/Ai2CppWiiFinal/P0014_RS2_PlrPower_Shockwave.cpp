#include "ai2cpp/interfaces.h"

struct MDF;
struct DYN;
struct ZDE;
struct SCR_tt_Function_;

struct S_DamageContext {
    char pad[0x74];
    S_DamageContext(const S_DamageContext& o);
};

extern void* lbl_1_bss_70;

void* SCR_go_GetNativeObject(SCR* scr);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
float TIME_GetDT_C();
void MDF_ControlApplySet_C(MDF* mdf, long v);
void OBJ_ControlRenderSet_C(OBJ* obj, long v);
void OBJ_ScaleSet_C(OBJ* obj, float a, float b, float c);
void MATANIM_SUBTEX_SetInt_C(long m, long a, long b, long c, long d);
long DYN_HasWallReport_C(DYN* d);
long DYN_HasGroundReport_C(DYN* d);
MDF* DYN_ReportGetI_C(DYN* d, long a, long b, long c);
OBJ* MDF_OwnerGet_C(MDF* m);
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
long ZDE_ZdeMdfGetAllOverlaps_C(ZDE* z, OBJ** arr, long a, long b);
long MTH_IntMin_C(long a, long b);
long SCR_IsModel_C(SCR* scr, unsigned long id);
void* OBJ_GetModifier(SCR* scr, object a, object b, unsigned long c);
void SCR_TrackCurChange_C(SCR_tt_Function_* fn);

class RS2_PlrPower_Shockwave_libs : public SCR2CPP_BaseModel {
public:
    RS2_PlrPower_Shockwave_libs(SCR* scr);
    virtual ~RS2_PlrPower_Shockwave_libs();
    static void StaticInit();
    void Init(SCR* scr);
    void PlrPower_Shockwave_End();
    long PlrPower_Shockwave_CheckPosNPC(object o);
    long PlrPower_Shockwave_CheckNewNPC(object o);
    void PlrPower_Shockwave_RegisterNPC(object o);
    void PlrPower_Shockwave_PlayHit();
};

// Native object interface: slot 2 = Cast_Damage_LIB (from SCR2CPP_BaseModel), slot 9 = a long query.
class RS2_PlrPower_Shockwave_NatIface : public SCR2CPP_BaseModel {
public:
    virtual void NatIface_Slot7();
    virtual void NatIface_Slot8();
    virtual long NatIface_Slot9();
};

class RS2_PlrPower_Shockwave : public RS2_PlrPower_Shockwave_libs, public virtual Damage_LIB {
public:
    char m_pad0C[0x20 - 0x0C];
    void* m_vars;        // 0x20
    void* m_initVars;    // 0x24
    void* m_staticVars;  // 0x28
    RS2_PlrPower_Shockwave(SCR* scr);
    virtual ~RS2_PlrPower_Shockwave();
    static RS2_PlrPower_Shockwave* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _PlrPower_Shockwave_Loop();
    long _PlrPower_Shockwave_Fade();
    static long TRACK_PlrPower_Shockwave_Loop(void* self, unsigned long);
    static long TRACK_PlrPower_Shockwave_Fade(void* self, unsigned long);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
};

#define SW_F(p, off) (*(float*)((char*)(p) + (off)))
#define SW_L(p, off) (*(long*)((char*)(p) + (off)))
#define SW_P(p, off) (*(void**)((char*)(p) + (off)))
#define SW_LBL(off) (*(unsigned long*)((char*)&lbl_1_bss_70 + (off)))

// _PlrPower_Shockwave_Loop__22RS2_PlrPower_ShockwaveFv
// NONMATCHING: 96% register allocation of loop locals and OBJ_GetModifier argument evaluation order differ
long RS2_PlrPower_Shockwave::_PlrPower_Shockwave_Loop() {
    unsigned long* lb = (unsigned long*)&lbl_1_bss_70;
    float dt = TIME_GetDT_C();
    SW_F(m_initVars, 0x14) = SW_F(m_initVars, 0x14) + dt;
    if (SW_F(m_initVars, 0x14) >= SW_F(m_initVars, 0x0C)) {
        if (SW_F(m_initVars, 0x14) == SW_F(m_initVars, 0x0C) + TIME_GetDT_C()) {
            PlrPower_Shockwave_End();
            SCR_TrackCurChange_C((SCR_tt_Function_*)lb[3]);
        }
        SW_F(m_initVars, 0x14) = SW_F(m_initVars, 0x0C);
    }
    object arr[20];
    void* zde = OBJ_MDFGet_C((OBJ*)m_obj, 0x13, 0);
    long cnt = (zde != 0) ? ZDE_ZdeMdfGetAllOverlaps_C((ZDE*)zde, (OBJ**)arr, 0x14, 1) : 0;
    long n = MTH_IntMin_C(cnt, 0x14);
    for (long i = 0; i < n; i++) {
        if (PlrPower_Shockwave_CheckPosNPC(arr[i]) == 0) {
            continue;
        }
        void* mod = OBJ_GetModifier(m_scr, *(object*)&m_obj, arr[i], lb[1]);
        if (mod != 0) {
            if (PlrPower_Shockwave_CheckNewNPC(arr[i]) == 0) {
                continue;
            }
            if (((RS2_PlrPower_Shockwave_NatIface*)SCR_go_GetNativeObject((SCR*)mod))->NatIface_Slot9() != 0) {
                continue;
            }
            PlrPower_Shockwave_RegisterNPC(arr[i]);
            ((RS2_PlrPower_Shockwave_NatIface*)SCR_go_GetNativeObject((SCR*)mod))->Cast_Damage_LIB()->Actor_TakeDamage(S_DamageContext(*(S_DamageContext*)((char*)m_initVars + 0x40)));
            SW_L(m_initVars, 0xE4) = 1;
            SW_P(m_initVars, 0xEC) = arr[i].m_handle;
            PlrPower_Shockwave_PlayHit();
        } else {
            void* mod2 = OBJ_GetModifier(m_scr, *(object*)&m_obj, arr[i], lb[0]);
            if (mod2 != 0) {
                ((RS2_PlrPower_Shockwave_NatIface*)SCR_go_GetNativeObject((SCR*)mod2))->Cast_Damage_LIB()->Actor_TakeDamage(S_DamageContext(*(S_DamageContext*)((char*)m_initVars + 0x40)));
                continue;
            }
            void* mod3 = OBJ_GetModifier(m_scr, *(object*)&m_obj, arr[i], lb[2]);
            if (mod3 != 0) {
                ((RS2_PlrPower_Shockwave_NatIface*)SCR_go_GetNativeObject((SCR*)mod3))->Cast_Damage_LIB()->Actor_TakeDamage(S_DamageContext(*(S_DamageContext*)((char*)m_initVars + 0x40)));
            }
        }
    }
    void* dyn = SW_P(m_initVars, 0x100);
    if (DYN_HasWallReport_C((DYN*)dyn) != 0) {
        MDF* rep = DYN_ReportGetI_C((DYN*)dyn, 0, 1, 0xCE);
        if (rep != 0) {
            void* mod = OBJ_MDFGet_C(MDF_OwnerGet_C(rep), 0, 0);
            if (mod == 0) {
                SW_L(m_initVars, 0xE4) = 1;
                PlrPower_Shockwave_PlayHit();
            } else {
                if (SCR_IsModel_C((SCR*)mod, lb[0]) == 0) {
                    if (SCR_IsModel_C((SCR*)mod, lb[4]) == 0) {
                        SW_L(m_initVars, 0xE4) = 1;
                        PlrPower_Shockwave_PlayHit();
                    }
                }
            }
        }
    }
    if (DYN_HasGroundReport_C((DYN*)SW_P(m_initVars, 0x100)) != 0) {
        if (DYN_ReportGetI_C((DYN*)SW_P(m_initVars, 0x100), 0, 2, 0xCE) != 0) {
            SW_L(m_initVars, 0xE4) = 1;
            PlrPower_Shockwave_PlayHit();
        }
    }
    if (SW_L(m_initVars, 0xE4) != 0) {
        PlrPower_Shockwave_End();
        SCR_TrackCurChange_C((SCR_tt_Function_*)lb[3]);
    }
    return 2;
}

// _PlrPower_Shockwave_Fade__22RS2_PlrPower_ShockwaveFv
// NONMATCHING: 99% operand order of the byte-splat add (add r7,r7,r9) differs
long RS2_PlrPower_Shockwave::_PlrPower_Shockwave_Fade() {
    float dt = TIME_GetDT_C();
    SW_F(m_initVars, 0xF0) = SW_F(m_initVars, 0xF0) + dt;
    if (SW_F(m_initVars, 0xF0) >= 0.4f) {
        MDF_ControlApplySet_C((MDF*)m_scr, 0);
        OBJ_ControlRenderSet_C((OBJ*)SW_P(m_initVars, 0xB4), 0);
    } else {
        float x = SW_F(m_initVars, 0xF0) / 0.4f;
        long v = (long)(255.0f * (1.0f - x));
        unsigned long p = ((unsigned long)v + ((unsigned long)v << 16)) + (((unsigned long)v << 24) + ((unsigned long)v << 8));
        MATANIM_SUBTEX_SetInt_C((long)SW_P(m_initVars, 0xD8), 0, 0, 1, p);
        MATANIM_SUBTEX_SetInt_C((long)SW_P(m_initVars, 0xD8), 0, 1, 1, p);
        MATANIM_SUBTEX_SetInt_C((long)SW_P(m_initVars, 0xD8), 0, 2, 1, p);
        float e8 = SW_F(m_initVars, 0xE8);
        OBJ_ScaleSet_C((OBJ*)SW_P(m_initVars, 0xB4), e8, e8 - e8 * (SW_F(m_initVars, 0xF0) / 0.4f), e8);
    }
    return 2;
}

// TRACK_PlrPower_Shockwave_Loop__22RS2_PlrPower_ShockwaveFPvUl
long RS2_PlrPower_Shockwave::TRACK_PlrPower_Shockwave_Loop(void* self, unsigned long) {
    return ((RS2_PlrPower_Shockwave*)self)->_PlrPower_Shockwave_Loop();
}

// TRACK_PlrPower_Shockwave_Fade__22RS2_PlrPower_ShockwaveFPvUl
long RS2_PlrPower_Shockwave::TRACK_PlrPower_Shockwave_Fade(void* self, unsigned long) {
    return ((RS2_PlrPower_Shockwave*)self)->_PlrPower_Shockwave_Fade();
}

// __ct__22RS2_PlrPower_ShockwaveFP3SCR
RS2_PlrPower_Shockwave::RS2_PlrPower_Shockwave(SCR* scr) : RS2_PlrPower_Shockwave_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__22RS2_PlrPower_ShockwaveFv
RS2_PlrPower_Shockwave::~RS2_PlrPower_Shockwave() {}

// Create__22RS2_PlrPower_ShockwaveFP3SCR
RS2_PlrPower_Shockwave* RS2_PlrPower_Shockwave::Create(SCR* scr) {
    return new RS2_PlrPower_Shockwave(scr);
}

// StaticInit__22RS2_PlrPower_ShockwaveFv
// NONMATCHING: 82% store/constant scheduling around LOA_pt_KeySearchRealAddress differs
void RS2_PlrPower_Shockwave::StaticInit() {
    unsigned long* p = (unsigned long*)&lbl_1_bss_70;
    RS2_PlrPower_Shockwave_libs::StaticInit();
    p[4] = 0x10000000 + 0x119;
    unsigned long v2 = 0x073001D0;
    unsigned long v0 = 0x0830136F;
    unsigned long r = (unsigned long)LOA_pt_KeySearchRealAddress(0x1D301C7D, 0);
    p[3] = r;
    p[2] = v2;
    p[1] = 0x100004CD;
    p[0] = v0;
}

// Init__22RS2_PlrPower_ShockwaveFP3SCR
void RS2_PlrPower_Shockwave::Init(SCR* scr) {}

// Cast_Damage_LIB__22RS2_PlrPower_ShockwaveFv
Damage_LIB* RS2_PlrPower_Shockwave::Cast_Damage_LIB() {
    return this;
}

// Cast_CheckPoint_LIB__22RS2_PlrPower_ShockwaveFv
CheckPoint_LIB* RS2_PlrPower_Shockwave::Cast_CheckPoint_LIB() {}

// Cast_Message_LIB__22RS2_PlrPower_ShockwaveFv
Message_LIB* RS2_PlrPower_Shockwave::Cast_Message_LIB() {}

// Cast_Ingredient_LIB__22RS2_PlrPower_ShockwaveFv
Ingredient_LIB* RS2_PlrPower_Shockwave::Cast_Ingredient_LIB() {}

// Cast_Quest_LIB__22RS2_PlrPower_ShockwaveFv
Quest_LIB* RS2_PlrPower_Shockwave::Cast_Quest_LIB() {}
