#include "ai2cpp/interfaces.h"

class RS2_Tutorial_Video_Manager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    long m_Tutorial_Video_Manager_Functions_Init_14;   // 0x14
    long m_Tutorial_Video_Manager_Public_Init_18;   // 0x18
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

struct TVMInit {
    long k0;        // 0x0 (-1 = none)
    long k4;        // 0x4
    long k8;        // 0x8
    long kC;        // 0xC current index
    long k10;       // 0x10 mode flag
    long tbl[27];   // 0x14 .. 0x7F
    long k80;       // 0x80 state
    long k84;       // 0x84 preload handle
    long k88;       // 0x88 minimap hidden flag
};

class RS2_Hud_libs {
public:
    void Hud_Tutorial_Video_Border(long);
};
class RS2_MinimapManager_libs {
public:
    void MinimapManager_Show();
    void MinimapManager_Hide();
};

struct SCR_tt_Function_;
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long idx);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void MATANIM_SetInt_C(long a, long b, long c, long d);
void K3D_BinkSwitchToKey_C(long a, long b);
void K3D_BinkForcePlay_C(long a);
long K3D_BinkPreload_C(long a);
void K3D_BinkStopCurrentVideo_C();
void SCR_TrackCurStop_C();
void SCR_TrackCurChange_C(SCR_tt_Function_* f);
void Debug_SetOutputNum(SCR* scr, object o, long v);
void Debug_TraceString(SCR* scr, object o, char* s);
void Debug_TraceEOL(SCR* scr, object o);

static SCR_tt_Function_* lbl_1_bss_8B8;

void RS2_Tutorial_Video_Manager_libs::Tutorial_Video_Manager_Play() {
    SCR2CPP_Context ctx(m_scr);
    if (((TVMInit*)m_initVars)->k88 == 0) {
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_Hide();
        ((TVMInit*)m_initVars)->k88 = 1;
    }
    OBJ_ControlApplySet_C(m_obj, 1);
    OBJ_ControlRenderSet_C(m_obj, 1);
    if (((TVMInit*)m_initVars)->k10 != 0) {
        if (((TVMInit*)m_initVars)->k0 != -1) {
            MATANIM_SetInt_C(((TVMInit*)m_initVars)->k0, 0, 0x10000001, 0);
            MATANIM_SetInt_C(((TVMInit*)m_initVars)->k0, 1, 0x10000001, 1);
        }
        K3D_BinkSwitchToKey_C(((TVMInit*)m_initVars)->k4, ((TVMInit*)m_initVars)->tbl[((TVMInit*)m_initVars)->kC]);
        K3D_BinkForcePlay_C(((TVMInit*)m_initVars)->k4);
    } else {
        if (((TVMInit*)m_initVars)->k0 != -1) {
            MATANIM_SetInt_C(((TVMInit*)m_initVars)->k0, 0, 0x10000001, 1);
            MATANIM_SetInt_C(((TVMInit*)m_initVars)->k0, 1, 0x10000001, 0);
        }
        K3D_BinkSwitchToKey_C(((TVMInit*)m_initVars)->k8, ((TVMInit*)m_initVars)->tbl[((TVMInit*)m_initVars)->kC]);
        K3D_BinkForcePlay_C(((TVMInit*)m_initVars)->k8);
    }
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_Tutorial_Video_Border(1);
    ((TVMInit*)m_initVars)->k80 = 2;
    SCR_TrackCurChange_C(lbl_1_bss_8B8);
}

void RS2_Tutorial_Video_Manager_libs::Tutorial_Video_Manager_RequestPlay(long a, long b, long c) {
    SCR2CPP_Context ctx(m_scr);
    if (a == ((TVMInit*)m_initVars)->kC && b == ((TVMInit*)m_initVars)->k10 && ((TVMInit*)m_initVars)->k80 != 0) {
        return;
    }
    if (a == ((TVMInit*)m_initVars)->kC) {
        Tutorial_Video_Manager_Play();
        return;
    }
    if ((unsigned long)a <= 0x1a) {
        if (c != 0) {
            K3D_BinkStopCurrentVideo_C();
        }
        ((TVMInit*)m_initVars)->kC = a;
        ((TVMInit*)m_initVars)->k10 = b;
        ((TVMInit*)m_initVars)->k84 = K3D_BinkPreload_C(((TVMInit*)m_initVars)->tbl[((TVMInit*)m_initVars)->kC]);
        OBJ_ControlApplySet_C(m_obj, 1);
        ((TVMInit*)m_initVars)->k80 = 1;
        SCR_TrackCurChange_C(lbl_1_bss_8B8);
    } else {
        Debug_SetOutputNum(m_scr, *(object*)&m_obj, 0);
        Debug_TraceString(m_scr, *(object*)&m_obj, "ERROR: invalid parameter for Tutorial_Video_Manager_RequestPlay()");
        Debug_TraceEOL(m_scr, *(object*)&m_obj);
    }
}

void RS2_Tutorial_Video_Manager_libs::Tutorial_Video_Manager_Stop() {
    SCR2CPP_Context ctx(m_scr);
    if (((TVMInit*)m_initVars)->k80) {
        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_Tutorial_Video_Border(0);
        OBJ_ControlRenderSet_C(m_obj, 0);
        OBJ_ControlApplySet_C(m_obj, 0);
        K3D_BinkStopCurrentVideo_C();
        ((RS2_MinimapManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13ea8)))->MinimapManager_Show();
        ((TVMInit*)m_initVars)->k88 = 0;
        ((TVMInit*)m_initVars)->k80 = 0;
        SCR_TrackCurStop_C();
    }
}

RS2_Tutorial_Video_Manager_libs::RS2_Tutorial_Video_Manager_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Tutorial_Video_Manager_Functions_Init_14 = Tutorial_Video_Manager_Functions_Init(scr);
    m_Tutorial_Video_Manager_Public_Init_18 = Tutorial_Video_Manager_Public_Init(scr);
}

RS2_Tutorial_Video_Manager_libs::~RS2_Tutorial_Video_Manager_libs() {}

void RS2_Tutorial_Video_Manager_libs::StaticInit() {
    Tutorial_Video_Manager_Functions_StaticInit();
    Tutorial_Video_Manager_Public_StaticInit();
}

void RS2_Tutorial_Video_Manager_libs::Init(SCR* scr) {
    m_Tutorial_Video_Manager_Functions_Init_14 = Tutorial_Video_Manager_Functions_Init(scr);
    m_Tutorial_Video_Manager_Public_Init_18 = Tutorial_Video_Manager_Public_Init(scr);
}

long RS2_Tutorial_Video_Manager_libs::Tutorial_Video_Manager_Public_Init(SCR*) { return 0; }

void RS2_Tutorial_Video_Manager_libs::Tutorial_Video_Manager_Public_StaticInit() {}

long RS2_Tutorial_Video_Manager_libs::Tutorial_Video_Manager_Functions_Init(SCR*) { return 0; }

void RS2_Tutorial_Video_Manager_libs::Tutorial_Video_Manager_Functions_StaticInit() {
    lbl_1_bss_8B8 = (SCR_tt_Function_*)LOA_pt_KeySearchRealAddress(0x05e0014d, 0);
}
