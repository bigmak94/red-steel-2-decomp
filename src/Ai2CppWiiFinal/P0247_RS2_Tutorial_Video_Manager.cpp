#include "ai2cpp/interfaces.h"

// Engine / script helpers used by this class.
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
long K3D_BinkIsPreloadFinished_C();
long K3D_BinkIsRunning_C();
long K3D_BinkIsInPause_C(long);
void OBJ_ControlRenderSet_C(OBJ* obj, long v);
void OBJ_ControlApplySet_C(OBJ* obj, long v);
VIS* OBJ_MDFGet_C(OBJ* obj, long a, long b);
K3D_material* VIS_MaterialGet_C(VIS* vis);
long MAT_KeyGet_C(K3D_material* mat);
long MATANIM_CreateGlobalAnim_C(long a, long b);
void OBJ_RejoinAndOrient_C(OBJ* a, OBJ* b);
void OBJ_RotateLocalX_C(OBJ* obj, float f);
void OBJ_ScaleSet_C(OBJ* obj, float x, float y, float z);
void OBJ_LocalPosSet_C(OBJ* obj, OBJ* parent, MTH_tt_Vector3* v);
void OBJ_HieSetFather_C(OBJ* obj, OBJ* father);
long SCR_TrackCurStop_C();

object lbl_1_bss_8C0;  // constructed by this unit's static initializer (fn_1_17D648)
#define lbl_1_bss_8C0 (*(OBJ**)&lbl_1_bss_8C0)

// Script-side state of the Init/Loop blocks (m_initVars of this class).
struct RS2_TVM_InitVars {
    long f00;          // 0x00: material anim handle (Init)
    long f04;
    long f08;          // Loop: arg of K3D_BinkIsInPause_C
    long f0C;          // Loop: RequestPlay arg 1
    long f10;          // Loop: RequestPlay arg 2 / stop flag
    char pad14[0x6C];  // 0x14 .. 0x7F
    long state;        // 0x80
    long flag84;       // 0x84
};

class RS2_Tutorial_Video_Manager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Tutorial_Video_Manager_Functions_Init_14;   // 0x14
    void* m_Tutorial_Video_Manager_Public_Init_18;   // 0x18
    RS2_Tutorial_Video_Manager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Tutorial_Video_Manager_libs();
    long Tutorial_Video_Manager_Functions_Init(SCR*);
    static void Tutorial_Video_Manager_Functions_StaticInit();
    void Tutorial_Video_Manager_Play();
    long Tutorial_Video_Manager_Public_Init(SCR*);
    static void Tutorial_Video_Manager_Public_StaticInit();
    void Tutorial_Video_Manager_RequestPlay(long, long, long);
    void Tutorial_Video_Manager_Stop();
};

class RS2_Tutorial_Video_Manager : public RS2_Tutorial_Video_Manager_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    RS2_Tutorial_Video_Manager(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_Tutorial_Video_Manager();
    static RS2_Tutorial_Video_Manager* Create(SCR*);
    static long TRACK_Tutorial_Video_Manager_Init(void*, unsigned long);
    static long TRACK_Tutorial_Video_Manager_Loop(void*, unsigned long);
    long _Tutorial_Video_Manager_Init();
    long _Tutorial_Video_Manager_Loop();
};

long RS2_Tutorial_Video_Manager::_Tutorial_Video_Manager_Loop() {
    RS2_TVM_InitVars* iv = (RS2_TVM_InitVars*)m_initVars;
    if (iv->state == 1 && iv->flag84 == 0) {
        Tutorial_Video_Manager_RequestPlay(iv->f0C, iv->f10, 1);
    } else {
        if (iv->state == 1 && K3D_BinkIsPreloadFinished_C()) {
            Tutorial_Video_Manager_Play();
        } else {
            iv = (RS2_TVM_InitVars*)m_initVars;
            if (iv->state == 2 && !K3D_BinkIsRunning_C()) {
                iv = (RS2_TVM_InitVars*)m_initVars;
                if (iv->f10 != 0 || !K3D_BinkIsInPause_C(iv->f08)) {
                    Tutorial_Video_Manager_Stop();
                }
            }
        }
    }
    return 2;
}

long RS2_Tutorial_Video_Manager::_Tutorial_Video_Manager_Init() {
    OBJ_ControlRenderSet_C(m_obj, 0);
    OBJ_ControlApplySet_C(m_obj, 0);
    ((RS2_TVM_InitVars*)m_initVars)->f00 = MATANIM_CreateGlobalAnim_C(MAT_KeyGet_C(VIS_MaterialGet_C(OBJ_MDFGet_C(m_obj, 3, 0))), 0);
    ((RS2_TVM_InitVars*)m_initVars)->state = 0;
    OBJ_RejoinAndOrient_C(m_obj, lbl_1_bss_8C0);
    OBJ_RotateLocalX_C(m_obj, 1.57079637f);
    OBJ_ScaleSet_C(m_obj, 0.101f, 0.101f, 1.0f);
    MTH_tt_Vector3 v;
    v.x = -0.609f;
    v.y = 1.5f;
    v.z = -0.0045f;
    OBJ_LocalPosSet_C(m_obj, lbl_1_bss_8C0, &v);
    OBJ_HieSetFather_C(m_obj, lbl_1_bss_8C0);
    SCR_TrackCurStop_C();
    return 2;
}

long RS2_Tutorial_Video_Manager::TRACK_Tutorial_Video_Manager_Loop(void* self, unsigned long) {
    return ((RS2_Tutorial_Video_Manager*)self)->_Tutorial_Video_Manager_Loop();
}

long RS2_Tutorial_Video_Manager::TRACK_Tutorial_Video_Manager_Init(void* self, unsigned long) {
    return ((RS2_Tutorial_Video_Manager*)self)->_Tutorial_Video_Manager_Init();
}

RS2_Tutorial_Video_Manager::RS2_Tutorial_Video_Manager(SCR* scr) : RS2_Tutorial_Video_Manager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Tutorial_Video_Manager::~RS2_Tutorial_Video_Manager() {}

RS2_Tutorial_Video_Manager* RS2_Tutorial_Video_Manager::Create(SCR* scr) {
    return new RS2_Tutorial_Video_Manager(scr);
}

void RS2_Tutorial_Video_Manager::StaticInit() {
    RS2_Tutorial_Video_Manager_libs::StaticInit();
    lbl_1_bss_8C0 = (OBJ*)LOA_pt_KeySearchRealAddress(0x1000014e, 0);
}

void RS2_Tutorial_Video_Manager::Init(SCR* scr) {}

Quest_LIB* RS2_Tutorial_Video_Manager::Cast_Quest_LIB() {}
Ingredient_LIB* RS2_Tutorial_Video_Manager::Cast_Ingredient_LIB() {}
Message_LIB* RS2_Tutorial_Video_Manager::Cast_Message_LIB() {}
CheckPoint_LIB* RS2_Tutorial_Video_Manager::Cast_CheckPoint_LIB() {}
Damage_LIB* RS2_Tutorial_Video_Manager::Cast_Damage_LIB() {}
