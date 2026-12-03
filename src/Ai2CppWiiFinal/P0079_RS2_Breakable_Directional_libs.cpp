#include "ai2cpp/interfaces.h"

struct S_DamageContext {
    long w[12];        // 0x00-0x2F
    float f[4];        // 0x30-0x3F
    vector v[3];       // 0x40, 0x4C, 0x58
    float g;           // 0x64
    long w68;          // 0x68
    long w6c;          // 0x6C
    long result;       // 0x70
};

long SCR_ObjMe_C();
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
SCR* OBJ_MDFGet_C(OBJ* o, long a, long b);
void* SCR_go_GetNativeObject(SCR* scr);

#define P0079_W(p, off) (*(long*)((char*)(p) + (off)))
#define P0079_F(p, off) (*(float*)((char*)(p) + (off)))

// Virtual-call proxy: native object vtable slot 48 (byte offset 0xC0) taking an object.
class P0079_NativeProxy : public SCR2CPP_BaseModel {
public:
    virtual void P0079_slot7();
    virtual void P0079_slot8();
    virtual void P0079_slot9();
    virtual void P0079_slot10();
    virtual void P0079_slot11();
    virtual void P0079_slot12();
    virtual void P0079_slot13();
    virtual void P0079_slot14();
    virtual void P0079_slot15();
    virtual void P0079_slot16();
    virtual void P0079_slot17();
    virtual void P0079_slot18();
    virtual void P0079_slot19();
    virtual void P0079_slot20();
    virtual void P0079_slot21();
    virtual void P0079_slot22();
    virtual void P0079_slot23();
    virtual void P0079_slot24();
    virtual void P0079_slot25();
    virtual void P0079_slot26();
    virtual void P0079_slot27();
    virtual void P0079_slot28();
    virtual void P0079_slot29();
    virtual void P0079_slot30();
    virtual void P0079_slot31();
    virtual void P0079_slot32();
    virtual void P0079_slot33();
    virtual void P0079_slot34();
    virtual void P0079_slot35();
    virtual void P0079_slot36();
    virtual void P0079_slot37();
    virtual void P0079_slot38();
    virtual void P0079_slot39();
    virtual void P0079_slot40();
    virtual void P0079_slot41();
    virtual void P0079_slot42();
    virtual void P0079_slot43();
    virtual void P0079_slot44();
    virtual void P0079_slot45();
    virtual void P0079_slot46();
    virtual void P0079_slot47();
    virtual void P0079_slot48(object o);
};

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char pad0C[0x30 - 0xC];
    RS2_Actor_libs(SCR* scr);
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual vector Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual vector Actor_GetPosition();
    virtual vector Actor_GetSpecialMoveStartPos();
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual long Actor_CanFeedbackTargetting();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    virtual long Actor_IsPlayerDetected();
    virtual float Actor_GetTimeOfDeath();
    virtual float Actor_GetDeathLatency();
    virtual long Actor_GetNumImpactAreas();
    virtual object Actor_GetImpactAreaObject(long);
    virtual object Actor_GetHeadImpactAreaObject();
    virtual long Actor_IsFightingTarget();
    virtual float Actor_GetShootAssistRange();
    virtual long Actor_HasToCheckWall();
    virtual float Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
};

class RS2_Actor : public RS2_Actor_libs {
public:

    RS2_Actor(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor();
};

class RS2_Actor_Enhanced_libs : public RS2_Actor {
public:
    char pad30[0x50 - 0x30];
    RS2_Actor_Enhanced_libs(SCR* scr);
    virtual ~RS2_Actor_Enhanced_libs();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual vector Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual long Actor_CanFeedbackTargetting();
    virtual void Actor_DamageContext_Reset(S_DamageContext&);
};

class RS2_Actor_Enhanced : public RS2_Actor_Enhanced_libs {
public:

    RS2_Actor_Enhanced(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Actor_Enhanced();
};

class RS2_Breakable_libs : public RS2_Actor_Enhanced, public virtual CheckPoint_LIB, public virtual Message_LIB {
public:
    void Breakable_PlayHit();
    void Breakable_Destroyed();
    long Breakable_FindTransition();
    void Breakable_SwitchTransition(long t);
    void Breakable_BlinkSet();
    RS2_Breakable_libs(SCR* scr);
    virtual ~RS2_Breakable_libs();
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual vector Actor_GetLookAtPos();
    virtual vector Actor_GetPointingZoneCenter();
    virtual vector Actor_GetTargettingFeedbackCenter();
    virtual float Actor_GetSnapDistance();
    virtual float Actor_GetColDistance();
    virtual float Actor_GetAutoLockingRange();
    virtual float Actor_GetPointingZoneRadius();
    virtual float Actor_GetCursorAttractionPower();
    virtual long Actor_IsFightingTarget();
    virtual long Actor_HasToCheckWall();
    virtual float Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    virtual void Breakable_UpdateTargetting();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
};

class RS2_Breakable : public RS2_Breakable_libs {
public:
    char pad58[0x8C - 0x58];
    RS2_Breakable(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Breakable();
};

class RS2_Breakable_Directional_libs : public RS2_Breakable {
public:
    void* m_vars;        // 0x8C
    void* m_initVars;    // 0x90
    void* m_staticVars;  // 0x94
    void* m_dirFuncs;    // 0x98
    static void StaticInit();
    void Init(SCR* scr);
    static void Breakable_Directional_Functions_StaticInit();
    void* Breakable_Directional_Functions_Init(SCR* scr);
    RS2_Breakable_Directional_libs(SCR* scr);
    virtual ~RS2_Breakable_Directional_libs();
    virtual void Actor_TakeDamage(S_DamageContext);
};

void RS2_Breakable_Directional_libs::Actor_TakeDamage(S_DamageContext ctx) {
    SCR2CPP_Context guard(m_scr);
    if (P0079_W(m_vars, 0x3c) == 0) {
        if (ctx.w[5] != P0079_W(m_vars, 0x40)) return;
    } else {
        long v44 = P0079_W(m_vars, 0x44);
        if (v44 == 0) {
            long c = ctx.w[5];
            if (c == 8 || c == 4) return;
        }
        if (v44 == 1) {
            if ((unsigned long)(ctx.w[5] - 1) <= 1) return;
        }
    }
    if (ctx.w[2] == 1) {
        if (P0079_F(m_vars, 0x38) == ctx.f[3]) return;
        P0079_F(m_vars, 0x38) = ctx.f[3];
    }
    P0079_W(m_initVars, 0xa0) = ctx.w[2];
    P0079_W(m_initVars, 0xa4) = ctx.w[3];
    P0079_F(m_initVars, 0xd0) = ctx.f[2];
    *(vector*)((char*)m_initVars + 0xd8) = ctx.v[0];
    *(vector*)((char*)m_initVars + 0xe4) = ctx.v[1];
    P0079_W(m_initVars, 0xb0) = ctx.w[6];
    if (P0079_W(m_initVars, 0x170) != 0) {
        if (P0079_W(m_vars, 0x4c) != 0) Breakable_PlayHit();
        if (ctx.w[2] == 1) {
            SCR* s = OBJ_MDFGet_C((OBJ*)ctx.w[0], 0, 0);
            ((P0079_NativeProxy*)SCR_go_GetNativeObject(s))->P0079_slot48(ObjMe());
        }
        return;
    }
    if (P0079_W(m_initVars, 0x87c) != 0) {
        if (P0079_W(m_initVars, 0x144) != 0) {
            if (P0079_W(m_vars, 0x4c) != 0) Breakable_PlayHit();
        }
        return;
    }
    if (P0079_W(m_vars, 0x4c) != 0) Breakable_PlayHit();
    switch (P0079_W(m_initVars, 0x130)) {
    case 1:
        if (ctx.w[2] != 2) return;
        goto BC8;
    case 2:
        if (ctx.w[2] != 1) return;
        goto BC8;
    case 3:
        if (ctx.w[2] == 1 && P0079_W(m_initVars, 0xb0) >= 4) goto BC8;
        return;
    case 4:
        if (P0079_W(m_initVars, 0xb0) >= 4) goto BC8;
        return;
    case 5:
        if (ctx.w[2] == 1) return;
        goto BC8;
    case 7:
        if (ctx.w[2] == 2) return;
        goto BC8;
    default:
        goto BC8;
    }
BC8:
    if (P0079_W(m_initVars, 0x138) != 0) {
        switch (P0079_W(m_initVars, 0xa0)) {
        case 2:
            P0079_F(m_vars, 0x8) = P0079_F(m_vars, 0x8) - (float)P0079_W(m_initVars, 0x13c);
            break;
        case 1:
            P0079_F(m_vars, 0x8) = P0079_F(m_vars, 0x8) - (float)P0079_W(m_initVars, 0x140);
            break;
        case 4:
            P0079_F(m_vars, 0x8) = P0079_F(m_vars, 0x8) - ctx.f[2];
            break;
        case 9:
            P0079_F(m_vars, 0x8) = P0079_F(m_vars, 0x8) - ctx.f[2];
            break;
        case 0xa:
            P0079_F(m_vars, 0x8) = 0.0f;
            break;
        case 0xb:
            P0079_F(m_vars, 0x8) = 0.0f;
            break;
        }
    } else {
        P0079_F(m_vars, 0x8) = P0079_F(m_vars, 0x8) - P0079_F(m_initVars, 0xd0);
    }
    if (P0079_F(m_vars, 0x8) <= 0.0f) {
        Breakable_Destroyed();
    } else {
        if (ctx.w[2] == 1 && P0079_W(m_vars, 0x48) != 0) {
            SCR* s = OBJ_MDFGet_C((OBJ*)ctx.w[0], 0, 0);
            ((P0079_NativeProxy*)SCR_go_GetNativeObject(s))->P0079_slot48(ObjMe());
        }
        long t = Breakable_FindTransition();
        if (t != -1 && t != P0079_W(m_vars, 0x30)) {
            P0079_W(m_vars, 0x30) = t;
            Breakable_SwitchTransition(t);
        } else {
            Breakable_BlinkSet();
        }
    }
}

RS2_Breakable_Directional_libs::RS2_Breakable_Directional_libs(SCR* scr) : RS2_Breakable(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_dirFuncs = Breakable_Directional_Functions_Init(scr);
}

RS2_Breakable_Directional_libs::~RS2_Breakable_Directional_libs() {}

void RS2_Breakable_Directional_libs::StaticInit() {
    Breakable_Directional_Functions_StaticInit();
}

void RS2_Breakable_Directional_libs::Init(SCR* scr) {
    m_dirFuncs = Breakable_Directional_Functions_Init(scr);
}

void RS2_Breakable_Directional_libs::Breakable_Directional_Functions_StaticInit() {}

void* RS2_Breakable_Directional_libs::Breakable_Directional_Functions_Init(SCR* scr) {
    return 0;
}
