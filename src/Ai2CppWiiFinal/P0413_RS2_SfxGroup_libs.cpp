#include "ai2cpp/interfaces.h"

// ---- local declarations (verified signatures from asm mangled names) ----
struct ViD_tt_Stock_ { long w[0x23]; };
struct MDF;
struct SKL;
struct SCR_tt_Signal_ { long a, b, c; char pad[0x54 - 12]; };
struct SfxMsgRec { long action; SCR_tt_StringID_ id; };

long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void SCR_ResetStock_C(ViD_tt_Stock_* s);
long SCR_StringIDIsEqual_C(SCR_tt_StringID_& a, SCR_tt_StringID_& b);
SCR_tt_Signal_ SCR_CreateSignal(SCR* scr, char* name, long (*fn)(void*, ViD_tt_Stock_&));
void SCR_CBAdd_C(SCR* scr, long id, SCR_tt_Signal_* sig);
unsigned long LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
void DBG_TraceObj_C(SCR* scr, long a, OBJ* o);
void DBG_TraceString_C(SCR* scr, long a, char* s);
void DBG_TraceInt_C(SCR* scr, long a, long v);
void DBG_TraceEOL_C(SCR* scr, long a);
float TIME_GetDT_C();
float TIME_Get_C();
long ACT_TriggerInstigatorGet_C();
long OBJ_IsDuplicated_C(OBJ* o);
long OBJ_ListGet_C(OBJ* o);
void OBJ_ListSet_C(OBJ* o, long v);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
MDF* OBJ_MDFGet_C(OBJ* o, long a, long b);
void MDF_ControlApplySet_C(MDF* m, long v);
void MDF_ControlRenderSet_C(MDF* m, long v);
void MDF_Seti_C(MDF* m, long a, long b, long v);
void MDF_Setf_C(MDF* m, long a, long b, float v);
long MTH_IntMax_C(long a, long b);
float MTH_FloatMax_C(float a, float b);
float MTH_FloatLimit_C(float a, float b, float c);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_HorizonGet_C(OBJ* o, MTH_tt_Vector3* v);
long MTH_VecNullEpsilon_C(MTH_tt_Vector3* v);
void MTH_VecLocalToGlobal_C(OBJ* o, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
SKL* SKL_ObjGetByChannel_C(SKL* s, long ch);
long Universe_IsMenuMap(SCR* scr, object o);

class RS2_SfxManager_libs {
public:
    long SfxManager_Fx_FindSpecificId(object, long, object, long);
    long SfxManager_Fx_SetId_SetActivity(object, long, long);
    long SfxManager_RegisterGroup(long, object, long, long, long, long);
    void SfxManager_UnRegisterGroup(long, object, long);
    long SfxManager_Fx_Launch(object, long, object, long, object, vector, vector, vector, vector, long, float, float, long);
};

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
inline RS2_SfxManager_libs* SfxMgr() {
    return (RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e90));
}

static const char sfxBlob[] =
    " -- Sfx Trigger Error -- \000\000\000 -- Sfx Trigger Warning"
    " -- Same Trigger Call Again : \000\000\000=\314\314\315Play\000"
    "\000\000\000\000\000\000\000\077\200\000\000A \000\000<#\327"
    "\012B\310\000\000 Play Trigger use an invalid group instance"
    " index :\000 Play Trigger use an invalid Bone Index :\000\000"
    "\000S";;


object lbl_1_bss_1068;  // constructed by this unit's static initializer (fn_1_2748BC)
#define lbl_1_bss_1068 (*(void**)&lbl_1_bss_1068)

class RS2_SfxGroup_libs : public SCR2CPP_BaseModel, public virtual Message_LIB, public virtual CheckPoint_LIB {
public:
    void* m_vars;   // 0x10
    void* m_initVars;   // 0x14
    void* m_staticVars;   // 0x18
    long m_trigInit;   // 0x1C
    long m_msgInit;    // 0x20
    long m_chkInit;    // 0x24
    long m_cbInit;     // 0x28
    RS2_SfxGroup_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SfxGroup_libs();
    virtual void MSGLIB_DoAction(long);
    virtual void MSGLIB_ParseMessage(SCR_tt_StringID_, long);
    virtual void MSGLIB_RegisterMe();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
    long SfxGroup_Checkpoints_Init(SCR*);
    static void SfxGroup_Checkpoints_StaticInit();
    long SfxGroup_InitCallback_Init(SCR*);
    static void SfxGroup_InitCallback_StaticInit();
    long SfxGroup_LastInit(ViD_tt_Stock_&);
    long SfxGroup_MessageImplementation_Init(SCR*);
    static void SfxGroup_MessageImplementation_StaticInit();
    long SfxGroup_OnDestroy(ViD_tt_Stock_&);
    long SfxGroup_Triggers_Init(SCR*);
    static void SfxGroup_Triggers_StaticInit();
    void SfxTrigger_DBG_InvalidIndex(long, char*);
    void SfxTrigger_DBG_SameTriggerCall(char*);
    long SfxTrigger_Free(ViD_tt_Stock_&);
    long SfxTrigger_Play_AutoStopLoop(ViD_tt_Stock_&);
    long SfxTrigger_Play_Loop(ViD_tt_Stock_&);
    long SfxTrigger_Play_Once(ViD_tt_Stock_&);
    long SfxTrigger_Stop(ViD_tt_Stock_&);
    static long TRIGGER_SfxGroup_LastInit(void*, ViD_tt_Stock_&);
    static long TRIGGER_SfxGroup_OnDestroy(void*, ViD_tt_Stock_&);
    static long TRIGGER_SfxTrigger_Free(void*, ViD_tt_Stock_&);
    static long TRIGGER_SfxTrigger_Play_AutoStopLoop(void*, ViD_tt_Stock_&);
    static long TRIGGER_SfxTrigger_Play_Loop(void*, ViD_tt_Stock_&);
    static long TRIGGER_SfxTrigger_Play_Once(void*, ViD_tt_Stock_&);
    static long TRIGGER_SfxTrigger_Stop(void*, ViD_tt_Stock_&);
};

#define IV(off) (*(long*)((char*)m_initVars + (off)))
#define IVF(off) (*(float*)((char*)m_initVars + (off)))
#define SKW(off) (*(long*)((char*)&stk + (off)))
#define SKF(off) (*(float*)((char*)&stk + (off)))
#define MREC(i) ((SfxMsgRec*)((char*)m_initVars + 0x20 + (i) * 12))

void RS2_SfxGroup_libs::SfxTrigger_DBG_InvalidIndex(long idx, char* msg) {
    SCR2CPP_Context ctx(m_scr);
    DBG_TraceObj_C(m_scr, 0, (OBJ*)SCR_ObjMe_C());
    DBG_TraceString_C(m_scr, 0, (char*)sfxBlob);
    DBG_TraceString_C(m_scr, 0, msg);
    DBG_TraceInt_C(m_scr, 0, idx);
    DBG_TraceEOL_C(m_scr, 0);
}

void RS2_SfxGroup_libs::SfxTrigger_DBG_SameTriggerCall(char* msg) {
    SCR2CPP_Context ctx(m_scr);
    DBG_TraceObj_C(m_scr, 0, (OBJ*)SCR_ObjMe_C());
    DBG_TraceString_C(m_scr, 0, (char*)" -- Sfx Trigger Warning -- Same Trigger Call Again : ");
    DBG_TraceString_C(m_scr, 0, msg);
    DBG_TraceEOL_C(m_scr, 0);
}

long RS2_SfxGroup_libs::SfxGroup_OnDestroy(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (!OBJ_IsDuplicated_C(m_obj)) {
        long grp;
        if (IV(4) != 0) grp = 0;
        else grp = *(long*)m_vars;
        object o = ObjFromHandle(IV(0x68));
        SfxMgr()->SfxManager_UnRegisterGroup(IV(0x14), o, grp);
    }
    return 0;
}

inline vector SG_BankOf(OBJ* o) { vector r; OBJ_BankingGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector SG_SightOf(OBJ* o) { vector r; OBJ_SightGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector SG_HorizonOf(OBJ* o) { vector r; OBJ_HorizonGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector SG_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, (MTH_tt_Vector3*)&r); return r; }
inline vector SG_L2G(OBJ* o, vector* a) { vector r; MTH_VecLocalToGlobal_C(o, (MTH_tt_Vector3*)a, (MTH_tt_Vector3*)&r); return r; }
inline const vector& SG_Ref(const vector& v) { return v; }
inline const vector& SG_Ref2(const vector& v, const vector*) { return v; }
long RS2_SfxGroup_libs::SfxTrigger_Play_AutoStopLoop(ViD_tt_Stock_& stk) {
    char* sb = (char*)sfxBlob;
    SCR2CPP_Context ctx(m_scr);
    if (IV(0x64) == 1) {
        if (IVF(0x60) - TIME_GetDT_C() < 0.1f) SfxTrigger_DBG_SameTriggerCall(sb + 0x58);
    }
    IV(0x64) = 1;
    IVF(0x60) = TIME_Get_C();
    if (SKF(0x18) <= 0.0f) SKF(0x18) = 1.0f;
    long who = SKW(0x28);
    long grp = SKW(0x2c);
    long idx = SKW(0);
    long r27 = SKW(0x4);
    long r26 = SKW(0x8);
    long r25 = SKW(0xc);
    long r24 = SKW(0x10);
    float f31 = MTH_FloatLimit_C(SKF(0x14), 0.0f, 10.0f);
    float f30 = MTH_FloatLimit_C(SKF(0x18), 0.01f, 100.0f);
    vector vA = *(vector*)((char*)&stk + 0x50);
    vector vB = *(vector*)((char*)&stk + 0x5c);
    vector vC = *(vector*)((char*)&stk + 0x68);
    vector vD = *(vector*)((char*)&stk + 0x74);
    long inst;
    long r21 = (long)SKF(0x1c);
    long r20 = (long)SKF(0x20);
    inst = ACT_TriggerInstigatorGet_C();
    if (idx >= *(long*)m_vars) {
        SfxTrigger_DBG_InvalidIndex(idx, sb + 0x74);
        return 0;
    }
    if (who == 0) who = SCR_ObjMe_C();
    if (inst != 0 && r24 == 0) {
        grp = inst;
        if ((unsigned long)who == (unsigned long)SCR_ObjMe_C()) who = inst;
    }
    if (grp != 0) {
        vB = vector(0.0f, 0.0f, 0.0f);
        MDF* mdf = OBJ_MDFGet_C((OBJ*)grp, 6, 0);
        if (mdf) {
            SKL* s = SKL_ObjGetByChannel_C((SKL*)mdf, r26);
            if (s) grp = (long)s;
            else SfxTrigger_DBG_InvalidIndex(r26, sb + 0xa8);
        }
        if (MTH_VecNullEpsilon_C(&vC)) {
            switch (r21) {
            case 1: vC = SG_BankOf((OBJ*)grp); break;
            case 2: vC = SG_SightOf((OBJ*)grp); break;
            case 3: vC = SG_HorizonOf((OBJ*)grp); break;
            case 4: vC = -SG_BankOf((OBJ*)grp); break;
            case 5: vC = -SG_SightOf((OBJ*)grp); break;
            case 6: vC = -SG_HorizonOf((OBJ*)grp); break;
            }
        }
        if (MTH_VecNullEpsilon_C(&vD) && r20 != r21) {
            switch (r20) {
            case 1: vD = SG_BankOf((OBJ*)grp); break;
            case 2: vD = SG_SightOf((OBJ*)grp); break;
            case 3: vD = SG_HorizonOf((OBJ*)grp); break;
            case 4: vD = -SG_BankOf((OBJ*)grp); break;
            case 5: vD = -SG_SightOf((OBJ*)grp); break;
            case 6: vD = -SG_HorizonOf((OBJ*)grp); break;
            }
        }
        if (r25 != 0) {
            if (!MTH_VecNullEpsilon_C(&vA) && r27 == 1) {
                vA = SG_L2G((OBJ*)grp, &vA);
            }
            const vector* p;
            vB = SG_Ref2(vector(p->x + vA.x, p->y + vA.y, p->z + vA.z), p = &SG_PosOf((OBJ*)grp));
            vA = vector(0.0f, 0.0f, 0.0f);
            grp = 0;
        }
    }
    SfxMgr()->SfxManager_Fx_Launch(ObjFromHandle(who), IV(0x14), ObjMe(), idx, ObjFromHandle(grp), vB, vC, vD, vA, r27, f31, f30, 0);
    return 0;
}

long RS2_SfxGroup_libs::SfxTrigger_Play_Once(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    SKF(0x14) = 1.0f;
    SKW(0) = -1;
    IV(0x1c) = 0;
    IV(0x1c) |= 1;
    SfxTrigger_Play_AutoStopLoop(stk);
    return 0;
}

long RS2_SfxGroup_libs::SfxTrigger_Play_Loop(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    SKF(0x14) = 0.0f;
    IV(0x1c) = 0;
    IV(0x1c) |= 2;
    SfxTrigger_Play_AutoStopLoop(stk);
    return 0;
}

long RS2_SfxGroup_libs::SfxTrigger_Stop(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    IV(0x1c) = 0;
    IV(0x1c) |= 3;
    if (IV(0x64) == 2) {
        if (IVF(0x60) - TIME_GetDT_C() < 0.1f) SfxTrigger_DBG_SameTriggerCall((char*)"Stop");
    }
    IV(0x64) = 2;
    IVF(0x60) = TIME_Get_C();
    long idx = SKW(0);
    if (idx >= *(long*)m_vars || idx < 0) {
        SfxTrigger_DBG_InvalidIndex(idx, (char*)" Stop Trigger use an invalid group instance index :");
        return 0;
    }
    long who = SCR_ObjMe_C();
    long inst = ACT_TriggerInstigatorGet_C();
    if (inst != 0) who = inst;
    object a = ObjMe();
    object b = ObjFromHandle(who);
    long found = SfxMgr()->SfxManager_Fx_FindSpecificId(b, 0, a, idx);
    if (found != -1) {
        object c = ObjFromHandle(who);
        SfxMgr()->SfxManager_Fx_SetId_SetActivity(c, found, 2);
    }
    return 0;
}

long RS2_SfxGroup_libs::SfxTrigger_Free(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    IV(0x1c) = 0;
    IV(0x1c) |= 4;
    if (IV(0x64) == 0) {
        if (IVF(0x60) - TIME_GetDT_C() < 0.1f) SfxTrigger_DBG_SameTriggerCall((char*)"Free");
    }
    IV(0x64) = 0;
    IVF(0x60) = TIME_Get_C();
    long found;
    long idx = SKW(0);
    if (idx >= *(long*)m_vars || idx < 0) {
        SfxTrigger_DBG_InvalidIndex(idx, (char*)" Free Trigger use an invalid group instance index :");
        return 0;
    }
    found = SfxMgr()->SfxManager_Fx_FindSpecificId(ObjMe(), 0, ObjMe(), idx);
    if (found != -1) {
        object c = ObjMe();
        SfxMgr()->SfxManager_Fx_SetId_SetActivity(c, found, 4);
    }
    return 0;
}

long RS2_SfxGroup_libs::TRIGGER_SfxGroup_OnDestroy(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SfxGroup_libs*)self)->SfxGroup_OnDestroy(stk);
}
long RS2_SfxGroup_libs::TRIGGER_SfxTrigger_Play_AutoStopLoop(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SfxGroup_libs*)self)->SfxTrigger_Play_AutoStopLoop(stk);
}
long RS2_SfxGroup_libs::TRIGGER_SfxTrigger_Play_Once(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SfxGroup_libs*)self)->SfxTrigger_Play_Once(stk);
}
long RS2_SfxGroup_libs::TRIGGER_SfxTrigger_Play_Loop(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SfxGroup_libs*)self)->SfxTrigger_Play_Loop(stk);
}
long RS2_SfxGroup_libs::TRIGGER_SfxTrigger_Stop(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SfxGroup_libs*)self)->SfxTrigger_Stop(stk);
}
long RS2_SfxGroup_libs::TRIGGER_SfxTrigger_Free(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SfxGroup_libs*)self)->SfxTrigger_Free(stk);
}

#pragma dont_inline on
void RS2_SfxGroup_libs::SfxGroup_Triggers_StaticInit() {}
long RS2_SfxGroup_libs::SfxGroup_Triggers_Init(SCR* scr) { return 0; }
#pragma dont_inline off

void RS2_SfxGroup_libs::MSGLIB_DoAction(long action) {
    SCR2CPP_Context ctx(m_scr);
    ViD_tt_Stock_ stk;
    SCR_ResetStock_C(&stk);
    SKW(0x2c) = 0;
    switch (action) {
    case 19: SfxTrigger_Play_Once(stk); break;
    case 20: SKW(0x28) = SCR_ObjMe_C(); SfxTrigger_Play_Loop(stk); break;
    case 21: SKW(0x28) = SCR_ObjMe_C(); SKW(0) = 1; SfxTrigger_Play_Loop(stk); break;
    case 22: SKW(0x28) = SCR_ObjMe_C(); SKW(0) = 2; SfxTrigger_Play_Loop(stk); break;
    case 23: SKW(0x28) = SCR_ObjMe_C(); SKW(0) = 3; SfxTrigger_Play_Loop(stk); break;
    case 24: SKW(0x28) = SCR_ObjMe_C(); SKW(0) = 4; SfxTrigger_Play_Loop(stk); break;
    case 25: SKW(0) = 0; SfxTrigger_Stop(stk); break;
    case 26: SKW(0) = 1; SfxTrigger_Stop(stk); break;
    case 27: SKW(0) = 2; SfxTrigger_Stop(stk); break;
    case 28: SKW(0) = 3; SfxTrigger_Stop(stk); break;
    case 29: SKW(0) = 4; SfxTrigger_Stop(stk); break;
    case 30: SKW(0) = 0; SfxTrigger_Free(stk); break;
    case 31: SKW(0) = 1; SfxTrigger_Free(stk); break;
    case 32: SKW(0) = 2; SfxTrigger_Free(stk); break;
    case 33: SKW(0) = 3; SfxTrigger_Free(stk); break;
    case 34: SKW(0) = 4; SfxTrigger_Free(stk); break;
    case 11: OBJ_ControlApplySet_C(m_obj, 1); OBJ_ControlRenderSet_C(m_obj, 1); break;
    case 12: OBJ_ControlApplySet_C(m_obj, 0); OBJ_ControlRenderSet_C(m_obj, 0); break;
    case 13: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0); if (m) MDF_ControlApplySet_C(m, 1); } break;
    case 14: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1); if (m) MDF_ControlApplySet_C(m, 1); } break;
    case 15: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2); if (m) MDF_ControlApplySet_C(m, 1); } break;
    case 16: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 0); if (m) MDF_ControlApplySet_C(m, 0); } break;
    case 17: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 1); if (m) MDF_ControlApplySet_C(m, 0); } break;
    case 18: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x14, 2); if (m) MDF_ControlApplySet_C(m, 0); } break;
    case 3: OBJ_ControlRenderSet_C(m_obj, 1); break;
    case 4: OBJ_ControlRenderSet_C(m_obj, 0); break;
    case 1: OBJ_ControlApplySet_C(m_obj, 1); break;
    case 2: OBJ_ControlApplySet_C(m_obj, 0); break;
    case 5: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0); if (m) MDF_ControlApplySet_C(m, 1); } break;
    case 8: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 0); if (m) MDF_ControlApplySet_C(m, 0); } break;
    case 6: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1); if (m) MDF_ControlApplySet_C(m, 1); } break;
    case 9: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 1); if (m) MDF_ControlApplySet_C(m, 0); } break;
    case 7: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2); if (m) MDF_ControlApplySet_C(m, 1); } break;
    case 10: { MDF* m = OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0, 2); if (m) MDF_ControlApplySet_C(m, 0); } break;
    default: DBG_TraceString_C(m_scr, 4, (char*)"Message : The given action is unrecognized for this object"); break;
    }
}

void RS2_SfxGroup_libs::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 5; i++) {
        if (SCR_StringIDIsEqual_C(id, MREC(i)->id)) {
            ((Message_LIB*)this)->MSGLIB_DebugReception(ObjMe(), id, MREC(i)->action, 1);
            MSGLIB_DoAction(MREC(i)->action);
        }
    }
}

void RS2_SfxGroup_libs::MSGLIB_RegisterMe() {
    SCR_tt_StringID_ ids[5];
    OBJ* o;
    SCR2CPP_Context ctx(m_scr);
    long i;
    long count = 0;
    for (i = 0; i < 5; i++) {
        SCR_tt_StringID_ tmp = MREC(i)->id;
        if (((Message_LIB*)this)->MSGLIB_IsValidID(tmp)) {
            ids[count].id = MREC(i)->id.id;
            ids[count].id2 = MREC(i)->id.id2;
            count++;
        }
    }
    if (count != 0) {
        o = m_obj;
        OBJ_ListSet_C(o, OBJ_ListGet_C(o) | 0x4000);
        ((Message_LIB*)this)->MSGLIB_CheckMessages(ObjMe(), ids, count);
    }
}

#pragma dont_inline on
void RS2_SfxGroup_libs::SfxGroup_MessageImplementation_StaticInit() {}
long RS2_SfxGroup_libs::SfxGroup_MessageImplementation_Init(SCR* scr) { return 0; }
#pragma dont_inline off

void RS2_SfxGroup_libs::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
    if (mode != 0) {
        long c = data[1] & 0xff;
        ViD_tt_Stock_ stk;
        switch (c) {
        case 2:
            SCR_ResetStock_C(&stk);
            stk.w[0] = data[1] >> 31;
            SfxTrigger_Play_Loop(stk);
            break;
        case 1:
            SCR_ResetStock_C(&stk);
            SfxTrigger_Play_Once(stk);
            break;
        case 3:
            SCR_ResetStock_C(&stk);
            SfxTrigger_Play_Once(stk);
            SCR_ResetStock_C(&stk);
            SfxTrigger_Stop(stk);
            break;
        }
    } else {
        data[1] = IV(0x1c);
    }
}

long RS2_SfxGroup_libs::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    long v = IV(0x18);
    return v;
}

#pragma dont_inline on
void RS2_SfxGroup_libs::SfxGroup_Checkpoints_StaticInit() {}
long RS2_SfxGroup_libs::SfxGroup_Checkpoints_Init(SCR* scr) { return 0; }
#pragma dont_inline off

// NONMATCHING: 98.5% initVars reload placement and temp register order
long RS2_SfxGroup_libs::SfxGroup_LastInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    if (!OBJ_IsDuplicated_C(m_obj)) {
        SCR_tt_Signal_ sig;
        ((void (*)(SCR_tt_Signal_*, SCR*, char*, long (*)(void*, ViD_tt_Stock_&)))SCR_CreateSignal)(&sig, m_scr, (char*)"SfxGroup_OnDestroy", &RS2_SfxGroup_libs::TRIGGER_SfxGroup_OnDestroy);
        SCR_CBAdd_C(m_scr, 0xdffff, &sig);
        MDF* mdf = OBJ_MDFGet_C(m_obj, 0xa, 0);
        if (mdf) {
            MDF_ControlApplySet_C(mdf, IV(4));
            MDF_ControlRenderSet_C(mdf, IV(4));
            MDF_Seti_C(mdf, 0x3a, 0, IV(4));
            if (IV(4) != 0) *(long*)m_vars = 0;
            else *(long*)m_vars = MTH_IntMax_C(1, *(long*)m_vars);
            if (IV(0xc) == 1) {
                MDF_Setf_C(mdf, 0x51, 0, 0.0f);
            } else {
                IVF(0x5c) = MTH_FloatMax_C(0.01f, IVF(0x5c));
                MDF_Setf_C(mdf, 0x51, 0, IVF(0x5c));
            }
            IV(0x68) = SCR_ObjMe_C();
            if (*(long*)((char*)SCR_go_GetUniverseInit() + 0x13e90) == 0) {
                long mg = (long)OBJ_MDFGet_C((OBJ*)lbl_1_bss_1068, 0, 0);
                *(long*)((char*)SCR_go_GetUniverseInit() + 0x13e90) = mg;
            }
            if (!Universe_IsMenuMap(m_scr, ObjFromHandle((long)m_obj))) {
                object o = ObjFromHandle(SCR_ObjMe_C());
                char* iv = (char*)m_initVars;
                *(long*)m_vars = SfxMgr()->SfxManager_RegisterGroup(*(long*)(iv + 0x14), o, *(long*)m_vars, *(long*)(iv + 8), *(long*)(iv + 0xc), *(long*)(iv + 0x10));
            }
            ((CheckPoint_LIB*)this)->Actor_UpdateDataFromLastCheckpoint(ObjMe());
            MSGLIB_RegisterMe();
        }
    }
    return 1;
}

long RS2_SfxGroup_libs::TRIGGER_SfxGroup_LastInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_SfxGroup_libs*)self)->SfxGroup_LastInit(stk);
}

#pragma dont_inline on
void RS2_SfxGroup_libs::SfxGroup_InitCallback_StaticInit() {
    lbl_1_bss_1068 = (void*)LOA_pt_KeySearchRealAddress(0x1b307449, 0);
}
#pragma dont_inline off

#pragma dont_inline on
long RS2_SfxGroup_libs::SfxGroup_InitCallback_Init(SCR* scr) { return 0; }
#pragma dont_inline off

RS2_SfxGroup_libs::RS2_SfxGroup_libs(SCR* scr) {
    Message_LIB::Init(scr);
    CheckPoint_LIB::Init(scr);
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_SfxGroup_libs::~RS2_SfxGroup_libs() {}

void RS2_SfxGroup_libs::StaticInit() {
    SfxGroup_Triggers_StaticInit();
    SfxGroup_MessageImplementation_StaticInit();
    SfxGroup_Checkpoints_StaticInit();
    SfxGroup_InitCallback_StaticInit();
}

void RS2_SfxGroup_libs::Init(SCR* scr) {
    m_trigInit = SfxGroup_Triggers_Init(scr);
    m_msgInit = SfxGroup_MessageImplementation_Init(scr);
    m_chkInit = SfxGroup_Checkpoints_Init(scr);
    m_cbInit = SfxGroup_InitCallback_Init(scr);
}
