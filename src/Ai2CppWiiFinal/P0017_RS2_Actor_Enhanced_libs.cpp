#include "ai2cpp/interfaces.h"

#include "ai2cpp/damage.h"

struct RS2_Actor_Enhanced_vars {
    long active;      // 0x0
    float maxHealth;  // 0x4
    float health;     // 0x8
    char pad0C[0x4];
    long gameMatId;   // 0x10
    long autoDamage;  // 0x14
};

struct RS2_Actor_Enhanced_initvars {
    char pad0[0x18];
    vector repulsionSpeed;  // 0x18
    S_DamageContext out;    // 0x24
    S_DamageContext in;     // 0x98
};

long SCR_ObjMe_C();
float TIME_Get_C();

class RS2_Actor_libs : public SCR2CPP_BaseModel, public virtual Damage_LIB {
public:
    char pad0C[0x30 - 0x0C];
    virtual ~RS2_Actor_libs();
    virtual long Actor_IsActive();
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual void Actor_SetHealth(long);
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
    virtual long Actor_GetLastCheckWall();
    virtual void Actor_SetLastCheckWall(float);
};

class RS2_Actor : public RS2_Actor_libs {
public:
    RS2_Actor(SCR* scr);
    virtual ~RS2_Actor();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Damage_LIB* Cast_Damage_LIB();
};

class RS2_Actor_Enhanced_libs : public RS2_Actor {
public:
    void* m_vars;          // 0x30
    void* m_initVars;      // 0x34
    void* m_staticVars;    // 0x38
    long m_fnResult;       // 0x3C
    long m_pubResult;      // 0x40
    RS2_Actor_Enhanced_libs(SCR* scr);
    virtual ~RS2_Actor_Enhanced_libs();
    static void StaticInit();
    void Init(SCR* scr);
    static void Actor_Enhanced_Functions_StaticInit();
    long Actor_Enhanced_Functions_Init(SCR* scr);
    static void Actor_Enhanced_Public_StaticInit();
    long Actor_Enhanced_Public_Init(SCR* scr);
    virtual long Actor_IsDead();
    virtual float Actor_GetHealth();
    virtual void Actor_SetHealth(long);
    virtual long Actor_GetAutoDamageFromSlash();
    virtual void Actor_Activate(long);
    virtual void Actor_TakeDamage(S_DamageContext);
    virtual void Actor_DamageContextOut_Reset();
    virtual void Actor_DamageContextOut_SetResult(long);
    virtual long Actor_DamageContextIn_GetResult();
    virtual void Actor_SetGameMatId(long);
    virtual long Actor_CanFeedbackTargetting();
    void Actor_SetRepulsionSpeed(vector v);
    virtual void Actor_DamageContext_Reset(S_DamageContext& ctx);
};

RS2_Actor_Enhanced_libs::RS2_Actor_Enhanced_libs(SCR* scr) : RS2_Actor(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_fnResult = Actor_Enhanced_Functions_Init(scr);
    m_pubResult = Actor_Enhanced_Public_Init(scr);
}
RS2_Actor_Enhanced_libs::~RS2_Actor_Enhanced_libs() {}
void RS2_Actor_Enhanced_libs::StaticInit() {
    Actor_Enhanced_Functions_StaticInit();
    Actor_Enhanced_Public_StaticInit();
}
void RS2_Actor_Enhanced_libs::Init(SCR* scr) {
    m_fnResult = Actor_Enhanced_Functions_Init(scr);
    m_pubResult = Actor_Enhanced_Public_Init(scr);
}
void RS2_Actor_Enhanced_libs::Actor_Enhanced_Functions_StaticInit() {}
long RS2_Actor_Enhanced_libs::Actor_Enhanced_Functions_Init(SCR* scr) { return 0; }
void RS2_Actor_Enhanced_libs::Actor_Enhanced_Public_StaticInit() {}
long RS2_Actor_Enhanced_libs::Actor_Enhanced_Public_Init(SCR* scr) { return 0; }

long RS2_Actor_Enhanced_libs::Actor_IsDead() {
    SCR2CPP_Context ctx(m_scr);
    RS2_Actor_Enhanced_vars* v = (RS2_Actor_Enhanced_vars*)m_vars;
    return v->health <= 0.0f;
}
float RS2_Actor_Enhanced_libs::Actor_GetHealth() {
    SCR2CPP_Context ctx(m_scr);
    float h = ((RS2_Actor_Enhanced_vars*)m_vars)->health;
    return h;
}
long RS2_Actor_Enhanced_libs::Actor_GetAutoDamageFromSlash() {
    SCR2CPP_Context ctx(m_scr);
    long r = ((RS2_Actor_Enhanced_vars*)m_vars)->autoDamage;
    return r;
}
void RS2_Actor_Enhanced_libs::Actor_Activate(long a) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Actor_Enhanced_vars*)m_vars)->active = a;
}
void RS2_Actor_Enhanced_libs::Actor_TakeDamage(S_DamageContext ctx) {
    SCR2CPP_Context c(m_scr);
    S_DamageContext& in = ((RS2_Actor_Enhanced_initvars*)m_initVars)->in;
    (*(long*)&in.o0) = (*(long*)&ctx.o0);
    in.w04 = ctx.w04;
    in.w08 = ctx.w08;
    in.w0C = ctx.w0C;
    in.w10 = ctx.w10;
    in.w14 = ctx.w14;
    in.w18 = ctx.w18;
    in.w1C = ctx.w1C;
    in.w20 = ctx.w20;
    in.w24 = ctx.w24;
    in.w28 = ctx.w28;
    in.w2C = ctx.w2C;
    in.f30 = ctx.f30;
    in.f34 = ctx.f34;
    in.f38 = ctx.f38;
    in.f3C = ctx.f3C;
    in.v40 = ctx.v40;
    in.v4C = ctx.v4C;
    in.v58 = ctx.v58;
    in.f64 = ctx.f64;
    in.w68 = ctx.w68;
    in.w6C = ctx.w6C;
    in.result = ctx.result;
}
// NONMATCHING: 99.7% SCR guard lands at r1+0x30 instead of r1+0x2c (stack slot layout)
void RS2_Actor_Enhanced_libs::Actor_DamageContext_Reset(S_DamageContext& ctx) {
    SCR2CPP_Context c(m_scr);
    (*(long*)&ctx.o0) = SCR_ObjMe_C();
    ctx.f3C = TIME_Get_C();
    ctx.w08 = 1;
    ctx.w0C = 0;
    ctx.w28 = -1;
    ctx.w2C = 0;
    ctx.f30 = 0.0f;
    ctx.f38 = 0.0f;
    ctx.w18 = 0;
    ctx.w1C = 0;
    ctx.w14 = 0;
    ctx.w04 = 0;
    ctx.result = 0;
    ctx.w10 = 0;
    ctx.w24 = 0;
    ctx.w20 = 0;
    ctx.v4C = vector(0.0f, 0.0f, 0.0f);
    ctx.v40 = vector(0.0f, 0.0f, 0.0f);
    ctx.v40 = vector(0.0f, 0.0f, 0.0f);
    ctx.w68 = 0;
    ctx.w6C = 0;
}
void RS2_Actor_Enhanced_libs::Actor_DamageContextOut_Reset() {
    SCR2CPP_Context ctx(m_scr);
    Actor_DamageContext_Reset(((RS2_Actor_Enhanced_initvars*)m_initVars)->out);
}
void RS2_Actor_Enhanced_libs::Actor_DamageContextOut_SetResult(long r) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Actor_Enhanced_initvars*)m_initVars)->out.result = r;
}
long RS2_Actor_Enhanced_libs::Actor_DamageContextIn_GetResult() {
    SCR2CPP_Context ctx(m_scr);
    return ((RS2_Actor_Enhanced_initvars*)m_initVars)->in.result;
}
void RS2_Actor_Enhanced_libs::Actor_SetGameMatId(long id) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Actor_Enhanced_vars*)m_vars)->gameMatId = id;
}
void RS2_Actor_Enhanced_libs::Actor_SetHealth(long h) {
    SCR2CPP_Context ctx(m_scr);
    RS2_Actor_Enhanced_vars* v = (RS2_Actor_Enhanced_vars*)m_vars;
    if ((float)h > v->maxHealth) {
        h = (long)v->maxHealth;
    }
    if (h < 0) {
        h = 0;
    }
    v->health = (float)h;
}
long RS2_Actor_Enhanced_libs::Actor_CanFeedbackTargetting() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}
void RS2_Actor_Enhanced_libs::Actor_SetRepulsionSpeed(vector v) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_Actor_Enhanced_initvars*)m_initVars)->repulsionSpeed = v;
}
