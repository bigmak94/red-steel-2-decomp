#include "ai2cpp/interfaces.h"

struct SCR_tt_Function_;
struct SNL;
struct S_SoundRequest { long id; long b; float c; long d; OBJ* gao; };   // 0x14 bytes
struct RS2_SoundManager_vars {
    S_SoundRequest stack[10];   // 0x00
    S_SoundRequest cur;         // 0xC8
    long snlInst;               // 0xDC
    long prio;                  // 0xE0
    long f_e4;                  // 0xE4
    long f_e8;                  // 0xE8
    SNL* snl;                   // 0xEC
    long f_f0;                  // 0xF0
    long f_f4;                  // 0xF4
    long f_f8;                  // 0xF8
};
#define SMV ((RS2_SoundManager_vars*)m_vars)

class RS2_SoundManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_musicInit;   // 0x14
    void* m_callbacksInit;   // 0x18
    void* m_publicInit;   // 0x1C
    RS2_SoundManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SoundManager_libs();
    void* SoundManager_Music_Init(SCR* scr);
    void* SoundManager_Callbacks_Init(SCR* scr);
    void* SoundManager_Public_Init(SCR* scr);
    void SoundManager_Music_InitRequestArray();
    void SoundManager_Music_SetNullStruct(S_SoundRequest& r);
    long SoundManager_Music_GetMostPrioRequestFromStack();
    void SoundManager_Music_CheckStopConditions();
    long SoundManager_Music_IsInTheStack(S_SoundRequest& r);
    long SoundManager_Music_IsNullStruct(S_SoundRequest& r);
    long SoundManager_Music_GetNbRequestInStack();
    void SoundManager_Music_RefreshAndClearTimeout();
};

class RS2_LoadingManager_libs {
public:
    long RS2_LoadingManager_IsLoadingfinished();
};

class RS2_SoundManager : public RS2_SoundManager_libs {
public:
    void* m_vars;   // 0x20
    void* m_initVars;   // 0x24
    void* m_staticVars;   // 0x28
    RS2_SoundManager(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~RS2_SoundManager();
    static RS2_SoundManager* Create(SCR* scr);
    long _SoundManager_Init();
    static long TRACK_SoundManager_Init(void* self, unsigned long);
    long _SoundManager_Loop();
    static long TRACK_SoundManager_Loop(void* self, unsigned long);
    long _SoundManager_PageDebug();
    static long TRACK_SoundManager_PageDebug(void* self, unsigned long);
};

long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long);
char* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR*);
void* OBJ_MDFGet_C(OBJ*, long, long);
void DBG_TraceString_C(SCR*, long, char*);
void SCR_TrackCurStop_C();
void SCR_TrackChange_C(long, SCR_tt_Function_*);
void SCR_TrackCurChangeNow_C(SCR_tt_Function_*);
void* LOA_pt_KeySearchRealAddress(unsigned long, unsigned long);
long SNL_StatusGet_C(SNL*);
long SNL_Start_C(SNL*, long);
void SNL_Stop_C(SNL*);
long SND_InstanceIsPlaying_C(long);
long STR_Display_W_C(unsigned short*, MTH_tt_Vector3*, float);
long STR_InsText_W_C(long, long, unsigned short*);
long STR_InsInt_C(long, long, long);
long STR_InsGaoName_C(long, long, OBJ*);

// Wide-string blob: the original addresses all debug strings as offsets from one label.
static const char sb[] =
    "\x23\x20\x53\x4e\x44\x5f\x4d\x55\x53\x49\x43\x5f\x4d\x41\x4e\x41"
    "\x47\x45\x52\x5f\x49\x6e\x69\x74\x20\x23\x20\x54\x68\x65\x20\x4d"
    "\x75\x73\x69\x63\x20\x4d\x61\x6e\x61\x67\x65\x72\x20\x63\x61\x6e"
    "\x27\x74\x20\x66\x69\x6e\x64\x20\x61\x20\x53\x6f\x75\x6e\x64\x20"
    "\x4c\x69\x6e\x6b\x65\x72\x20\x6f\x6e\x20\x74\x68\x65\x20\x4d\x61"
    "\x70\x20\x4d\x61\x6e\x61\x67\x65\x72\x2c\x20\x4d\x75\x73\x69\x63"
    "\x73\x20\x77\x6f\x6e\x27\x74\x20\x77\x6f\x72\x6b\x20\x21\x21\x0a"
    "\x00\x00\x00\x00\x3d\x4c\xcc\xcd\x3e\x4c\xcc\xcd\x00\x00\x00\x00"
    "\x00\x2f\x00\x43\x00\x38\x00\x30\x00\x30\x00\x30\x00\x30\x00\x30"
    "\x00\x2f\x00\x2f\x00\x53\x00\x30\x00\x2e\x00\x37\x00\x2f\x00\x3d"
    "\x00\x3d\x00\x20\x00\x53\x00\x6f\x00\x75\x00\x6e\x00\x64\x00\x5f"
    "\x00\x4d\x00\x61\x00\x6e\x00\x61\x00\x67\x00\x65\x00\x72\x00\x5f"
    "\x00\x4d\x00\x75\x00\x73\x00\x69\x00\x63\x00\x5f\x00\x53\x00\x74"
    "\x00\x61\x00\x63\x00\x6b\x00\x3d\x00\x3d\x00\x00\x00\x0a\x00\x20"
    "\x00\x50\x00\x6c\x00\x61\x00\x79\x00\x00\x00\x00\x00\x5f\x00\x3d"
    "\x00\x49\x00\x44\x00\x5f\x00\x00\x00\x3d\x00\x5f\x00\x3d\x00\x50"
    "\x00\x72\x00\x69\x00\x6f\x00\x20\x00\x52\x00\x65\x00\x71\x00\x75"
    "\x00\x65\x00\x73\x00\x74\x00\x5f\x00\x00\x00\x00\x00\x3d\x00\x5f"
    "\x00\x3d\x00\x49\x00\x73\x00\x50\x00\x65\x00\x72\x00\x73\x00\x69"
    "\x00\x73\x00\x74\x00\x61\x00\x6e\x00\x74\x00\x5f\x00\x00\x00\x00"
    "\x00\x3d\x00\x5f\x00\x3d\x00\x47\x00\x41\x00\x4f\x00\x00\x00\x00"
    "\x3e\x99\x99\x9a\x00\x00\x00\x00\x00\x2f\x00\x43\x00\x30\x00\x30"
    "\x00\x38\x00\x30\x00\x30\x00\x30\x00\x2f\x00\x2f\x00\x53\x00\x30"
    "\x00\x2e\x00\x37\x00\x2f\x00\x3d\x00\x3d\x00\x20\x00\x52\x00\x65"
    "\x00\x71\x00\x75\x00\x65\x00\x73\x00\x74\x00\x20\x00\x53\x00\x74"
    "\x00\x61\x00\x63\x00\x6b\x00\x20\x00\x3d\x00\x3d\x00\x0a\x00\x00"
    "\x00\x0a\x00\x53\x00\x6c\x00\x6f\x00\x74\x00\x00\x00\x00\x00\x00"
    "\x00\x3d\x00\x5f\x00\x3d\x00\x52\x00\x65\x00\x71\x00\x75\x00\x65"
    "\x00\x73\x00\x74\x00\x5f\x00\x00\x00\x3d\x00\x5f\x00\x3d\x00\x50"
    "\x00\x65\x00\x72\x00\x73\x00\x69\x00\x73\x00\x74\x00\x61\x00\x6e"
    "\x00\x74\x00\x5f\x00\x00\x00\x00\x00\x0a\x00\x53\x00\x6c\x00\x6f"
    "\x00\x74\x00\x20\x00\x20\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00"
    ;
#define WS(off) ((unsigned short*)(sb + (off)))

static SCR_tt_Function_* lbl_1_bss_634;
static SCR_tt_Function_* lbl_1_bss_630;

// _SoundManager_Init__16RS2_SoundManagerFv
long RS2_SoundManager::_SoundManager_Init() {
    if (SCR_i_GetMetaLabel() != 1) SCR_SetMetaLabel(1);
    SCR* u = *(SCR**)((char*)SCR_go_GetUniverseInit() + 0x13e88);
    if (((RS2_LoadingManager_libs*)SCR_go_GetNativeObject(u))->RS2_LoadingManager_IsLoadingfinished() == 0) return 1;
    SCR_SetMetaLabel(0);
    SMV->snl = (SNL*)OBJ_MDFGet_C(m_obj, 0x29, 0);
    if (SMV->snl == 0) {
        DBG_TraceString_C(m_scr, 0, (char*)sb);
        SMV->f_f8 = 1;
        SCR_TrackCurStop_C();
        goto L980;
    }
    SoundManager_Music_InitRequestArray();
    SoundManager_Music_SetNullStruct(SMV->cur);
    SCR_TrackChange_C(1, lbl_1_bss_630);
    SCR_TrackCurChangeNow_C(lbl_1_bss_634);
    return 5;
L980:
    return 2;
}

// _SoundManager_Loop__16RS2_SoundManagerFv
// NONMATCHING: 97% first stack[i].id load is lwzx in target, we emit add+lwz
long RS2_SoundManager::_SoundManager_Loop() {
    long i = SoundManager_Music_GetMostPrioRequestFromStack();
    SoundManager_Music_CheckStopConditions();
    SMV->f_e8 = 0;
    if (SMV->f_f0 != 0) {
        if (!SoundManager_Music_IsInTheStack(SMV->cur)) SoundManager_Music_SetNullStruct(SMV->cur);
    }
    long off = i * 0x14;
    if (*(long*)((char*)m_vars + off) > SMV->cur.id) {
        if (SMV->cur.b != ((S_SoundRequest*)((char*)m_vars + off))->b) SMV->f_e8 = 1;
        SMV->cur.id = ((S_SoundRequest*)((char*)m_vars + off))->id;
        SMV->cur.b = ((S_SoundRequest*)((char*)m_vars + off))->b;
        SMV->cur.c = ((S_SoundRequest*)((char*)m_vars + off))->c;
        SMV->cur.d = ((S_SoundRequest*)((char*)m_vars + off))->d;
        SMV->cur.gao = ((S_SoundRequest*)((char*)m_vars + off))->gao;
        SMV->prio = i;
    }
    if (SNL_StatusGet_C(SMV->snl) == -1) goto END;
    if (SoundManager_Music_IsNullStruct(SMV->cur) != 0) goto NB;
    if (SMV->f_e8 != 0) {
        SMV->snlInst = SNL_Start_C(SMV->snl, SMV->cur.b);
        SMV->f_e4 = 1;
    }
    if (SND_InstanceIsPlaying_C(SMV->snlInst) != 0) goto END;
    if (SMV->f_e4 != 0) {
        if (SMV->cur.d == 0) {
            SMV->f_e4 = 0;
            goto END;
        }
    }
    SMV->snlInst = SNL_Start_C(SMV->snl, SMV->cur.b);
    SMV->f_e4 = 1;
    goto END;
NB:
    if (SoundManager_Music_GetNbRequestInStack() == 0) {
        if (SMV->f_f0 != 0) {
            SMV->f_f0 = 0;
            SNL_Stop_C(SMV->snl);
        }
    }
END:
    return 2;
}

// _SoundManager_PageDebug__16RS2_SoundManagerFv
long RS2_SoundManager::_SoundManager_PageDebug() {
    const char* base = sb;
    if (SMV->f_f4 != 0) {
        vector t1(0.05f, 0.2f, 0.0f);
        long h = STR_Display_W_C(((unsigned short*)(base + 0x80)), &t1, 0.0f);
        STR_InsText_W_C(h, -1, ((unsigned short*)(base + 0xdc)));
        STR_InsText_W_C(h, -1, ((unsigned short*)(base + 0xec)));
        STR_InsInt_C(h, -1, SMV->cur.b);
        STR_InsText_W_C(h, -1, ((unsigned short*)(base + 0xf8)));
        STR_InsInt_C(h, -1, SMV->cur.id);
        STR_InsText_W_C(h, -1, ((unsigned short*)(base + 0x11c)));
        STR_InsInt_C(h, -1, SMV->cur.d);
        STR_InsText_W_C(h, -1, ((unsigned short*)(base + 0x140)));
        if (SMV->cur.gao != 0) STR_InsGaoName_C(h, -1, SMV->cur.gao);

        vector t2(0.05f, 0.3f, 0.0f);
        long h2 = STR_Display_W_C(((unsigned short*)(base + 0x158)), &t2, 0.0f);
        for (long i = 0; i < 10; i++) {
            if (SMV->stack[i].b != -1) {
                STR_InsText_W_C(h2, -1, ((unsigned short*)(base + 0x1a0)));
                STR_InsInt_C(h2, -1, i);
                STR_InsText_W_C(h2, -1, ((unsigned short*)(base + 0xec)));
                STR_InsInt_C(h2, -1, SMV->stack[i].b);
                STR_InsText_W_C(h2, -1, ((unsigned short*)(base + 0x1b0)));
                STR_InsInt_C(h2, -1, SMV->stack[i].id);
                STR_InsText_W_C(h2, -1, ((unsigned short*)(base + 0x1c8)));
                STR_InsInt_C(h2, -1, SMV->stack[i].d);
                STR_InsText_W_C(h2, -1, ((unsigned short*)(base + 0x140)));
                STR_InsGaoName_C(h2, -1, SMV->stack[i].gao);
            } else {
                STR_InsText_W_C(h2, -1, ((unsigned short*)(base + 0x1e8)));
                STR_InsInt_C(h2, -1, i);
            }
            STR_InsText_W_C(h2, -1, ((unsigned short*)(base + 0x1f8)));
        }
    }
    SoundManager_Music_RefreshAndClearTimeout();
    return 2;
}

long RS2_SoundManager::TRACK_SoundManager_Init(void* self, unsigned long) {
    return ((RS2_SoundManager*)self)->_SoundManager_Init();
}

long RS2_SoundManager::TRACK_SoundManager_Loop(void* self, unsigned long) {
    return ((RS2_SoundManager*)self)->_SoundManager_Loop();
}

long RS2_SoundManager::TRACK_SoundManager_PageDebug(void* self, unsigned long) {
    return ((RS2_SoundManager*)self)->_SoundManager_PageDebug();
}

// __ct__16RS2_SoundManagerFP3SCR
RS2_SoundManager::RS2_SoundManager(SCR* scr) : RS2_SoundManager_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__16RS2_SoundManagerFv
RS2_SoundManager::~RS2_SoundManager() {}

// Create__16RS2_SoundManagerFP3SCR
RS2_SoundManager* RS2_SoundManager::Create(SCR* scr) { return new RS2_SoundManager(scr); }

// StaticInit__16RS2_SoundManagerFv
void RS2_SoundManager::StaticInit() {
    RS2_SoundManager_libs::StaticInit();
    lbl_1_bss_634 = (SCR_tt_Function_*)LOA_pt_KeySearchRealAddress(0x1b307916, 0);
    lbl_1_bss_630 = (SCR_tt_Function_*)LOA_pt_KeySearchRealAddress(0x1b307918, 0);
}

// Init__16RS2_SoundManagerFP3SCR
void RS2_SoundManager::Init(SCR* scr) {}
