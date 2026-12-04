#include "ai2cpp/interfaces.h"

struct MDF;
struct ACT;
struct S_Message { SCR_tt_StringID_ id; long arg; };

long MDF_ControlApplySet_C(MDF* mdf, long v);
long MDF_IsApply_C(MDF* m);
long ACT_CurSet_C(ACT* act, long a, long b);
float ACT_CurPlaySpeedGet_C(ACT* act);
long ACT_CurPlaySpeedSet_C(ACT* act, float f);
long SCR_ObjMe_C();
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
long OBJ_IsApply_C(OBJ* o);
long OBJ_IsRender_C(OBJ* o);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
long OBJ_ListGet_C(OBJ* o);
void OBJ_ListSet_C(OBJ* o, long v);
long SCR_StringIDIsEqual_C(SCR_tt_StringID_& a, SCR_tt_StringID_& b);
void DBG_TraceString_C(SCR* scr, long level, char* s);

// Script variable block pointed to by this->m_vars (0x10 in the libs object).
struct RS2_Mover_vars {
    char pad0[0xe4];
    long e4;                  // 0xe4
    char pad1[0x21c - 0xe8];
    long keys[16];            // 0x21c
    char pad2[0x368 - 0x25c];
    void* act;                // 0x368
    char pad3[0x3a0 - 0x36c];
    long a0;                  // 0x3a0
    long a4;                  // 0x3a4
    long a8;                  // 0x3a8
    char pad4[0x3b0 - 0x3ac];
    long b0;                  // 0x3b0
    char pad5[0x3bc - 0x3b4];
    long bc;                  // 0x3bc
    long c0;                  // 0x3c0
    char pad6[0x3c8 - 0x3c4];
    float speed;              // 0x3c8
};

#define VAR(T, off) (*(T*)((char*)m_vars + (off)))
#define IVAR(T, off) (*(T*)((char*)m_initVars + (off)))
#define MREC(i) (*(MvMsgRec*)((char*)m_initVars + 0x20d4 + (i) * 12))

struct MvMsgRec { long arg; SCR_tt_StringID_ id; };

void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void MTH_VecGlobalToLocal_C(OBJ* o, MTH_tt_Vector3* in, MTH_tt_Vector3* out);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* v);
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
inline vector PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector G2L(OBJ* o, vector& v) { vector r; MTH_VecGlobalToLocal_C(o, (MTH_tt_Vector3*)&v, (MTH_tt_Vector3*)&r); return r; }
struct V3 { float x, y, z; V3(float a, float b, float c) : x(a), y(b), z(c) {} };
inline const vector& AsVec(const V3& v) { return *(const vector*)&v; }

class RS2_SfxManager_libs {
public:
    void SfxManager_Fx_Fire_AtPosition(object o, long id, object p, vector a, vector b, vector c);
};

class RS2_Mover_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    char m_pad1C[0x18];   // unknown members up to 0x34
    RS2_Mover_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Mover_libs();
    virtual void Mover_AddImpactArea(long, long, long, vector, vector, vector);
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void MSGLIB_FlagMessageNotFound(SCR_tt_StringID_);
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long CB_Mover_Sfx(ViD_tt_Stock_&);
    void Mover_AnimInitializeColMap();
    void Mover_AttachObjectToBone(object, long, vector);
    long Mover_Base_Init(SCR*);
    static void Mover_Base_StaticInit();
    long Mover_Callbacks_Init(SCR*);
    static void Mover_Callbacks_StaticInit();
    long Mover_Checkpoints_Init(SCR*);
    static void Mover_Checkpoints_StaticInit();
    void Mover_ComputePositionAndRotation(long);
    void Mover_CountKey();
    long Mover_FirstInit(ViD_tt_Stock_&);
    long Mover_GetCurve(long);
    float Mover_GetDuration(long);
    void Mover_GoToNextBlockNormal();
    void Mover_GoToNextBlockReverse();
    void Mover_GoTo(long);
    void Mover_InDirection(long);
    long Mover_InitCallback_Init(SCR*);
    static void Mover_InitCallback_StaticInit();
    long Mover_IsEnemyOn(object);
    long Mover_IsOnFirstKey();
    long Mover_IsOnLastKey();
    void Mover_IsPickUpOn(object);
    void Mover_LeaveCurrentKey();
    long Mover_MessageImplementation_Init(SCR*);
    static void Mover_MessageImplementation_StaticInit();
    void Mover_OnArriveKeyPlaySound();
    void Mover_OnLeaveKeyPlaySound();
    void Mover_OnLeaveStopSound();
    void Mover_PlayAnim();
    void Mover_PlayNormal();
    void Mover_PlayReverse();
    long Mover_Public_Init(SCR*);
    static void Mover_Public_StaticInit();
    void Mover_Reset();
    void Mover_SetCurrentKey(long);
    void Mover_SetCurve(long, long);
    void Mover_SetDirectionNormal(long);
    void Mover_SetDuration(long, float);
    void Mover_TeleportTo(long, long);
    void Mover_UnlockWay();
    long TExec_Mover_Activate(ViD_tt_Stock_&);
    long TExec_Mover_DeactivateOnPlace(ViD_tt_Stock_&);
    long TExec_Mover_GoNextBlockNormal(ViD_tt_Stock_&);
    long TExec_Mover_GoNextBlockReverse(ViD_tt_Stock_&);
    long TExec_Mover_GoToThroughtBlock(ViD_tt_Stock_&);
    long TExec_Mover_LockKey(ViD_tt_Stock_&);
    long TExec_Mover_PauseAnim(ViD_tt_Stock_&);
    long TExec_Mover_PlayAnim(ViD_tt_Stock_&);
    long TExec_Mover_PlayFromStart(ViD_tt_Stock_&);
    long TExec_Mover_PlayNormal(ViD_tt_Stock_&);
    long TExec_Mover_PlayReverse(ViD_tt_Stock_&);
    long TExec_Mover_StopAnim(ViD_tt_Stock_&);
    long TExec_Mover_SwitchDirection(ViD_tt_Stock_&);
    long TExec_Mover_TeleportTo(ViD_tt_Stock_&);
    long TExec_Mover_UnlockKey(ViD_tt_Stock_&);
    static long TRIGGER_CB_Mover_Sfx(void*, ViD_tt_Stock_&);
    static long TRIGGER_Mover_FirstInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_Activate(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_DeactivateOnPlace(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_GoNextBlockNormal(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_GoNextBlockReverse(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_GoToThroughtBlock(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_LockKey(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PauseAnim(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PlayAnim(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PlayFromStart(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PlayNormal(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_PlayReverse(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_StopAnim(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_SwitchDirection(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_TeleportTo(void*, ViD_tt_Stock_&);
    static long TRIGGER_TExec_Mover_UnlockKey(void*, ViD_tt_Stock_&);
};

long RS2_Mover_libs::TExec_Mover_PlayNormal(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Mover_PlayNormal();
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_PlayNormal(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_PlayNormal(stk);
}

long RS2_Mover_libs::TExec_Mover_TeleportTo(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Mover_TeleportTo(*(long*)&stk, *((long*)&stk + 1));
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_TeleportTo(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_TeleportTo(stk);
}

long RS2_Mover_libs::CB_Mover_Sfx(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    char* sk = (char*)&stk;
    OBJ* o = *(OBJ**)(sk + 0x28);
    long id = -1;
    long type = *(long*)(sk + 0x0);
    long hi = *(long*)(sk + 0x8);
    long lo = *(long*)(sk + 0xc);
    vector pos = *(vector*)(sk + 0x50);
    vector dir = *(vector*)(sk + 0x5c);
    vector up = *(vector*)(sk + 0x68);
    vector off = *(vector*)(sk + 0x74);
    if (o == 0) {
        o = (OBJ*)SCR_ObjMe_C();
    }
    if (MTH_VecNullEpsilon_C((MTH_tt_Vector3*)&pos)) {
        pos = PosOf(o);
    }
    switch (type) {
    case 0:
        off = G2L(o, off);
        id = (hi << 16) | lo;
        break;
    case 1:
        off = G2L(o, off);
        id = 0x50001;
        break;
    }
    if (id != -1) {
        float sz = pos.z + off.z;
        float sy = pos.y + off.y;
        float sx = pos.x + off.x;
        ((RS2_SfxManager_libs*)SCR_go_GetNativeObject(*(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e90)))
            ->SfxManager_Fx_Fire_AtPosition(ObjMe(), id, object(), AsVec(V3(sx, sy, sz)), dir, up);
        return 1;
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_CB_Mover_Sfx(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->CB_Mover_Sfx(stk);
}

long RS2_Mover_libs::TExec_Mover_SwitchDirection(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Mover_vars*)m_vars)->a8 == 2) {
        if (((RS2_Mover_vars*)m_vars)->b0 == 0) {
            Mover_PlayReverse();
        } else {
            Mover_PlayNormal();
        }
    } else {
        if (((RS2_Mover_vars*)m_vars)->b0 == 0) {
            ((RS2_Mover_vars*)m_vars)->b0 = 1;
        } else {
            ((RS2_Mover_vars*)m_vars)->b0 = 0;
        }
    }
    ((RS2_Mover_vars*)m_vars)->c0 = 0;
    ((RS2_Mover_vars*)m_vars)->bc = -1;
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_SwitchDirection(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_SwitchDirection(stk);
}

long RS2_Mover_libs::TExec_Mover_GoToThroughtBlock(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Mover_GoTo(*(long*)&stk);
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_GoToThroughtBlock(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_GoToThroughtBlock(stk);
}

long RS2_Mover_libs::TExec_Mover_GoNextBlockNormal(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Mover_CountKey();
    if (((RS2_Mover_vars*)m_vars)->a0 + 1 == ((RS2_Mover_vars*)m_vars)->a4 &&
        ((RS2_Mover_vars*)m_vars)->e4 == 1) {
        ((RS2_Mover_vars*)m_vars)->a0 = 0;
    }
    for (long i = ((RS2_Mover_vars*)m_vars)->a0 + 1; i < ((RS2_Mover_vars*)m_vars)->a4; i++) {
        if (((RS2_Mover_vars*)m_vars)->keys[i] == 1) {
            ((RS2_Mover_vars*)m_vars)->bc = i;
            RS2_Mover_vars* v = (RS2_Mover_vars*)m_vars;
            i = v->a4;
            v->c0 = 0;
        }
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_GoNextBlockNormal(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_GoNextBlockNormal(stk);
}

void RS2_Mover_libs::Mover_GoToNextBlockNormal() {
    SCR2CPP_Context ctx(m_scr);
    Mover_CountKey();
    if (((RS2_Mover_vars*)m_vars)->a0 + 1 == ((RS2_Mover_vars*)m_vars)->a4 &&
        ((RS2_Mover_vars*)m_vars)->e4 == 1) {
        ((RS2_Mover_vars*)m_vars)->a0 = 0;
    }
    for (long i = ((RS2_Mover_vars*)m_vars)->a0 + 1; i < ((RS2_Mover_vars*)m_vars)->a4; i++) {
        if (((RS2_Mover_vars*)m_vars)->keys[i] == 1) {
            ((RS2_Mover_vars*)m_vars)->bc = i;
            RS2_Mover_vars* v = (RS2_Mover_vars*)m_vars;
            i = v->a4;
            v->c0 = 0;
        }
    }
}

void RS2_Mover_libs::Mover_GoToNextBlockReverse() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = ((RS2_Mover_vars*)m_vars)->a0 - 1; i >= 0; i--) {
        if (((RS2_Mover_vars*)m_vars)->keys[i] == 1) {
            ((RS2_Mover_vars*)m_vars)->bc = i;
            ((RS2_Mover_vars*)m_vars)->c0 = 0;
            i = -1;
        }
    }
}

long RS2_Mover_libs::TExec_Mover_PlayFromStart(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Mover_Reset();
    Mover_PlayNormal();
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_PlayFromStart(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_PlayFromStart(stk);
}

long RS2_Mover_libs::TExec_Mover_GoNextBlockReverse(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = ((RS2_Mover_vars*)m_vars)->a0 - 1; i >= 0; i--) {
        if (((RS2_Mover_vars*)m_vars)->keys[i] == 1) {
            ((RS2_Mover_vars*)m_vars)->bc = i;
            ((RS2_Mover_vars*)m_vars)->c0 = 0;
            i = -1;
        }
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_GoNextBlockReverse(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_GoNextBlockReverse(stk);
}

long RS2_Mover_libs::TExec_Mover_UnlockKey(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    unsigned long k = *(unsigned long*)&stk;
    if (k <= 0xf) {
        ((RS2_Mover_vars*)m_vars)->keys[k] = 0;
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_UnlockKey(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_UnlockKey(stk);
}

long RS2_Mover_libs::TExec_Mover_LockKey(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    unsigned long k = *(unsigned long*)&stk;
    if (k <= 0xf) {
        ((RS2_Mover_vars*)m_vars)->keys[k] = 1;
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_LockKey(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_LockKey(stk);
}

long RS2_Mover_libs::TExec_Mover_PlayAnim(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Mover_vars*)m_vars)->act != 0) {
        MDF_ControlApplySet_C((MDF*)((RS2_Mover_vars*)m_vars)->act, 1);
        ACT_CurSet_C((ACT*)((RS2_Mover_vars*)m_vars)->act, *(long*)&stk, 1);
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_PlayAnim(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_PlayAnim(stk);
}

long RS2_Mover_libs::TExec_Mover_PauseAnim(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Mover_vars*)m_vars)->act != 0) {
        MDF_ControlApplySet_C((MDF*)((RS2_Mover_vars*)m_vars)->act, 1);
        if (*(long*)&stk == 1) {
            ((RS2_Mover_vars*)m_vars)->speed = ACT_CurPlaySpeedGet_C((ACT*)((RS2_Mover_vars*)m_vars)->act);
            ACT_CurPlaySpeedSet_C((ACT*)((RS2_Mover_vars*)m_vars)->act, 0.0f);
        } else {
            ACT_CurPlaySpeedSet_C((ACT*)((RS2_Mover_vars*)m_vars)->act, ((RS2_Mover_vars*)m_vars)->speed);
        }
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_PauseAnim(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_PauseAnim(stk);
}

long RS2_Mover_libs::TExec_Mover_StopAnim(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (((RS2_Mover_vars*)m_vars)->act != 0) {
        MDF_ControlApplySet_C((MDF*)((RS2_Mover_vars*)m_vars)->act, 0);
    }
    return 0;
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_StopAnim(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_StopAnim(stk);
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_Activate(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_Activate(stk);
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_DeactivateOnPlace(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_DeactivateOnPlace(stk);
}

long RS2_Mover_libs::TRIGGER_TExec_Mover_PlayReverse(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->TExec_Mover_PlayReverse(stk);
}

long RS2_Mover_libs::Mover_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    Mover_CountKey();
    if (VAR(long, 0x1d8) != 0) {
        VAR(void*, 0x3c4) = OBJ_MDFGet_C(m_obj, 0x13, 0);
        if (VAR(void*, 0x3c4) == 0) {
            DBG_TraceString_C(m_scr, 0, "MOVER : drag need a ZDE, some crash can occurs");
        }
    }
    VAR(void*, 0x368) = OBJ_MDFGet_C(m_obj, 0xf, 0);
    if (VAR(long, 0x364) == 0) {
        Mover_ComputePositionAndRotation(0);
    } else if (VAR(void*, 0x368) != 0) {
        MDF_ControlApplySet_C((MDF*)VAR(void*, 0x368), 0);
        Mover_AnimInitializeColMap();
    }
    ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
    MSGLIB_RegisterMe();
    return 0;
}

long RS2_Mover_libs::TRIGGER_Mover_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_Mover_libs*)self)->Mover_FirstInit(stk);
}

void RS2_Mover_libs::MSGLIB_DoAction(long action) {
    SCR2CPP_Context ctx(m_scr);
    switch (action) {
    case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32:
    case 33: case 34: case 35: case 36: case 37: case 38: case 39: case 40:
        Mover_SetDirectionNormal(1);
        Mover_GoTo(action - 25);
        break;
    case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48:
    case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 56:
        Mover_SetDirectionNormal(0);
        Mover_GoTo(action - 41);
        break;
    case 21:
        Mover_GoToNextBlockNormal();
        break;
    case 22:
        Mover_GoToNextBlockReverse();
        break;
    case 57: case 58: case 59: case 60: case 61: case 62: case 63: case 64:
    case 65: case 66: case 67: case 68: case 69: case 70: case 71: case 72:
        Mover_TeleportTo(action - 57, 0);
        break;
    case 75: case 76: case 77: case 78: case 79: case 80: case 81: case 82:
    case 83: case 84: case 85: case 86: case 87: case 88: case 89: case 90:
        Mover_TeleportTo(action - 75, 0);
        break;
    case 73:
        Mover_PlayNormal();
        break;
    case 74:
        Mover_PlayReverse();
        break;
    case 23:
        Mover_SetDirectionNormal(1);
        break;
    case 24:
        Mover_SetDirectionNormal(0);
        break;
    case 11:
        OBJ_ControlApplySet_C(m_obj, 1);
        OBJ_ControlRenderSet_C(m_obj, 1);
        break;
    case 12:
        OBJ_ControlApplySet_C(m_obj, 0);
        OBJ_ControlRenderSet_C(m_obj, 0);
        break;
    case 13: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 1);
    } break;
    case 14: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 1);
    } break;
    case 15: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 1);
    } break;
    case 16: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 0);
    } break;
    case 17: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 0);
    } break;
    case 18: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 0);
    } break;
    case 3:
        OBJ_ControlRenderSet_C(m_obj, 1);
        break;
    case 4:
        OBJ_ControlRenderSet_C(m_obj, 0);
        break;
    case 1:
        OBJ_ControlApplySet_C(m_obj, 1);
        break;
    case 2:
        OBJ_ControlApplySet_C(m_obj, 0);
        break;
    case 5: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 1);
    } break;
    case 8: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 0);
    } break;
    case 6: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 1);
    } break;
    case 9: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 0);
    } break;
    case 7: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 1);
    } break;
    case 10: {
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, 0);
    } break;
    default:
        DBG_TraceString_C(m_scr, 4, "Message : The given action is unrecognized for this object");
        break;
    }
}

void RS2_Mover_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        if (SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + 0x20d8 + i * 12))) {
            if (((IVAR(long, 0x2110) >> i) & 1) == 0 || arg != 0) {
                SCR_tt_StringID_ idA = id;
                ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), idA, MREC(i).arg, 1);
            } else {
                SCR_tt_StringID_ idB = id;
                ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), idB, MREC(i).arg, 0);
            }
            if (((IVAR(long, 0x2110) >> i) & 1) == 0 || arg != 0) {
                IVAR(long, 0x2110) |= (1 << (i + 5));
                MSGLIB_DoAction(MREC(i).arg);
            }
        }
    }
}

void RS2_Mover_libs::MSGLIB_RegisterMe() {
    SCR_tt_StringID_ ids[5];
    OBJ* o;
    SCR2CPP_Context ctx(m_scr);
    long i;
    long count = 0;
    for (i = 0; i < 5; i++) {
        SCR_tt_StringID_ tmp = MREC(i).id;
        if (((Message_LIB*)this)->MSGLIB_IsValidID(tmp)) {
            ids[count].id = MREC(i).id.id;
            ids[count].id2 = MREC(i).id.id2;
            count++;
        }
    }
    if (count != 0) {
        o = m_obj;
        OBJ_ListSet_C(o, OBJ_ListGet_C(o) | 0x4000);
        object from;
        *(long*)&from = SCR_ObjMe_C();
        ((Message_LIB*)this)->MSGLIB_CheckMessages(from, ids, count);
    }
}

void RS2_Mover_libs::MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        if (SCR_StringIDIsEqual_C(id, *(SCR_tt_StringID_*)((char*)m_initVars + 0x20d8 + i * 12))) {
            IVAR(long, 0x2110) &= ~(1 << (i + 5));
        }
    }
}

void RS2_Mover_libs::Actor_CheckpointExchange(long* d, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        OBJ_ControlApplySet_C(m_obj, (*d & 0x80000000) != 0);
        OBJ_ControlRenderSet_C(m_obj, (*d & 0x40000000) != 0);
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, (*d & 0x20000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, (*d & 0x10000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, (*d & 0x08000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, (*d & 0x04000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, (*d & 0x02000000) != 0);
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0) MDF_ControlApplySet_C((MDF*)m, (*d & 0x01000000) != 0);
        VAR(long, 0x21c) = d[0] & 1;
        VAR(long, 0x220) = (d[0] >> 1) & 1;
        VAR(long, 0x224) = (d[0] >> 2) & 1;
        VAR(long, 0x228) = (d[0] >> 3) & 1;
        VAR(long, 0x22c) = (d[0] >> 4) & 1;
        VAR(long, 0x230) = (d[0] >> 5) & 1;
        VAR(long, 0x234) = (d[0] >> 6) & 1;
        VAR(long, 0x238) = (d[0] >> 7) & 1;
        VAR(long, 0x23c) = (d[0] >> 8) & 1;
        VAR(long, 0x240) = (d[0] >> 9) & 1;
        VAR(long, 0x244) = (d[0] >> 10) & 1;
        VAR(long, 0x248) = (d[0] >> 11) & 1;
        VAR(long, 0x24c) = (d[0] >> 12) & 1;
        VAR(long, 0x250) = (d[0] >> 13) & 1;
        VAR(long, 0x254) = (d[0] >> 14) & 1;
        VAR(long, 0x258) = (d[0] >> 15) & 1;
        VAR(long, 0x3a0) = (long)((unsigned long)d[1] >> 28);
        Mover_TeleportTo(VAR(long, 0x3a0), 0);
        VAR(long, 0x3bc) = (long)(((unsigned long)d[1] >> 23) & 0x1f);
        if (VAR(long, 0x3bc) == 0x1f) {
            VAR(long, 0x3bc) = -1;
        }
        VAR(long, 0x3b0) = (long)(((unsigned long)d[1] >> 20) & 1);
        VAR(long, 0x3a8) = (long)(((unsigned long)d[1] >> 21) & 3);
        VAR(long, 0x3c0) = (long)(((unsigned long)d[1] >> 19) & 1);
        VAR(long, 0xe0) = (long)(((unsigned long)d[1] >> 18) & 1);
        VAR(long, 0x3ac) = (long)(((unsigned long)d[1] >> 10) & 0xff);
        VAR(float, 0x3b4) = (float)(long)(((unsigned long)d[0] >> 16) & 0xff) / 128.0f;
        IVAR(long, 0x450) = (long)(((unsigned long)d[1] >> 9) & 1);
        IVAR(long, 0x2110) = d[1] & 0x1f;
    } else {
        if (OBJ_IsApply_C(m_obj)) d[0] |= 0x80000000;
        if (OBJ_IsRender_C(m_obj)) d[0] |= 0x40000000;
        void* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0);
        if (m != 0 && MDF_IsApply_C((MDF*)m)) d[0] |= 0x20000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1);
        if (m != 0 && MDF_IsApply_C((MDF*)m)) d[0] |= 0x10000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2);
        if (m != 0 && MDF_IsApply_C((MDF*)m)) d[0] |= 0x08000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0);
        if (m != 0 && MDF_IsApply_C((MDF*)m)) d[0] |= 0x04000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1);
        if (m != 0 && MDF_IsApply_C((MDF*)m)) d[0] |= 0x02000000;
        m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2);
        if (m != 0 && MDF_IsApply_C((MDF*)m)) d[0] |= 0x01000000;
        d[0] |= ((long)(VAR(float, 0x3b4) * 128.0f) & 0xff) << 16;
        d[0] |= VAR(long, 0x21c) & 1;
        d[0] |= (VAR(long, 0x220) & 1) << 1;
        d[0] |= (VAR(long, 0x224) & 1) << 2;
        d[0] |= (VAR(long, 0x228) & 1) << 3;
        d[0] |= (VAR(long, 0x22c) & 1) << 4;
        d[0] |= (VAR(long, 0x230) & 1) << 5;
        d[0] |= (VAR(long, 0x234) & 1) << 6;
        d[0] |= (VAR(long, 0x238) & 1) << 7;
        d[0] |= (VAR(long, 0x23c) & 1) << 8;
        d[0] |= (VAR(long, 0x240) & 1) << 9;
        d[0] |= (VAR(long, 0x244) & 1) << 10;
        d[0] |= (VAR(long, 0x248) & 1) << 11;
        d[0] |= (VAR(long, 0x24c) & 1) << 12;
        d[0] |= (VAR(long, 0x250) & 1) << 13;
        d[0] |= (VAR(long, 0x254) & 1) << 14;
        d[0] |= (VAR(long, 0x258) & 1) << 15;
        d[1] |= (VAR(long, 0x3a0) & 0xf) << 28;
        d[1] |= (VAR(long, 0x3bc) & 0x1f) << 23;
        d[1] |= (VAR(long, 0x3a8) & 3) << 21;
        d[1] |= (VAR(long, 0x3b0) & 1) << 20;
        d[1] |= (VAR(long, 0x3c0) & 1) << 19;
        d[1] |= (VAR(long, 0xe0) & 1) << 18;
        d[1] |= (VAR(long, 0x3ac) & 0xff) << 10;
        d[1] |= (IVAR(long, 0x450) & 1) << 9;
        IVAR(long, 0x2110) = IVAR(long, 0x2110) | (IVAR(long, 0x2110) >> 5);
        d[1] |= IVAR(long, 0x2110) & 0x1f;
    }
}

long RS2_Mover_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)((char*)m_initVars + 0x448);
}

#pragma dont_inline on
void RS2_Mover_libs::Mover_Callbacks_StaticInit() {
}

long RS2_Mover_libs::Mover_Callbacks_Init(SCR* scr) {
    return 0;
}

void RS2_Mover_libs::Mover_MessageImplementation_StaticInit() {
}

long RS2_Mover_libs::Mover_MessageImplementation_Init(SCR* scr) {
    return 0;
}

void RS2_Mover_libs::Mover_Checkpoints_StaticInit() {
}

long RS2_Mover_libs::Mover_Checkpoints_Init(SCR* scr) {
    return 0;
}

void RS2_Mover_libs::Mover_InitCallback_StaticInit() {
}

long RS2_Mover_libs::Mover_InitCallback_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

RS2_Mover_libs::RS2_Mover_libs(SCR* scr) {
    Message_LIB::Init(scr);
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_Mover_libs::~RS2_Mover_libs() {
}

void RS2_Mover_libs::StaticInit() {
    Mover_Public_StaticInit();
    Mover_Base_StaticInit();
    Mover_Callbacks_StaticInit();
    Mover_MessageImplementation_StaticInit();
    Mover_Checkpoints_StaticInit();
    Mover_InitCallback_StaticInit();
}
