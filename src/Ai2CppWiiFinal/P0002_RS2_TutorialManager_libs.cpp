#include "ai2cpp/scr2cpp.h"

OBJ* SCR_ObjByKeyGet_C(unsigned long key);
OBJ* OBJ_MDFGet_C(OBJ* obj, long a, long b);
void* SCR_go_GetNativeObject(SCR* scr);
void* SCR_go_GetUniverseInit();

// Local stand-in for `object` when returned by value: the original returns it through a hidden pointer.
class RS2_TM_ObjRef {
public:
    void* m_handle;
    RS2_TM_ObjRef() { m_handle = 0; }
    RS2_TM_ObjRef(void* h) { m_handle = h; }
    RS2_TM_ObjRef(const RS2_TM_ObjRef& o) { m_handle = o.m_handle; }
    ~RS2_TM_ObjRef() {}
};

class RS2_Tutorial_libs {
public:
    long RS2_Tutorial_GetState();
    long RS2_Tutorial_GetID();
    long RS2_Tutorial_NeedsDummy();
    long RS2_Tutorial_GetHiddenMoveID();
    void RS2_Tutorial_SetState(long s);
    void RS2_Tutorial_CompleteTutorial();
};

class RS2_Tutorial_Dummy_libs {
public:
    void DummyTuto_Kill();
    void DummyTuto_SetHiddenMoveId(long id);
    void RS2_Tutorial_Dummy_SetSpawnObject(object o);
    RS2_TM_ObjRef RS2_Tutorial_Dummy_GetSpawnObject();
    void RS2_Tutorial_Dummy_Tutorials_Activate(long id, object o);
    void RS2_Tutorial_Dummy_Tutorials_Start();
};

class RS2_Hud_libs {
public:
    void Hud_TutorialText_Disable();
};

struct RS2_TutorialManager_InitVars {
    char pad0[0x10];
    unsigned long keys[30];   // 0x10 .. 0x87
    unsigned long dummyKey;   // 0x88
    unsigned long pad88;      // 0x8C
    long field90;             // 0x90
    long field94;             // 0x94
    long field98;             // 0x98
    unsigned long pad9c[2];   // 0x9C, 0xA0
    unsigned long notANoob;   // 0xA4
    unsigned long fieldA8;    // 0xA8
};

class RS2_TutorialManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;          // 0x8
    void* m_initVars;      // 0xC
    void* m_staticVars;    // 0x10
    void* m_tests;         // 0x14
    void* m_functions;     // 0x18
    void* m_tutorials;     // 0x1C
    void* m_trainingDummy; // 0x20
    void* m_public;        // 0x24
    void* m_callbacks;     // 0x28

    RS2_TutorialManager_libs(SCR* scr);
    ~RS2_TutorialManager_libs();
    static void StaticInit();
    void Init(SCR* scr);

    void RS2_TutorialManager_TutorialApply();
    void RS2_TutorialManager_SetNotANoobMode(long on);
    long RS2_TutorialManager_GetNotANoob();
    static void RS2_TutorialManager_Tests_StaticInit();
    void* RS2_TutorialManager_Tests_Init(SCR* scr);
    static void RS2_TutorialManager_Functions_StaticInit();
    void* RS2_TutorialManager_Functions_Init(SCR* scr);
    static void RS2_TutorialManager_Tutorials_StaticInit();
    void* RS2_TutorialManager_Tutorials_Init(SCR* scr);
    void RS2_TutorialManager_TrainingDummyRegister(unsigned long key);
    void RS2_TutorialManager_TrainingDummyUnRegister();
    RS2_TM_ObjRef RS2_TutorialManager_GetTrainingDummy();
    void RS2_TutorialManager_SetDummyPos(unsigned long key);
    void RS2_TutorialManager_DestroyTrainingDummy();
    static void RS2_TutorialManager_TrainingDummy_StaticInit();
    void* RS2_TutorialManager_TrainingDummy_Init(SCR* scr);
    static void RS2_TutorialManager_Public_StaticInit();
    void* RS2_TutorialManager_Public_Init(SCR* scr);
    long TExec_UnlockTutorial(ViD_tt_Stock_& stk);
    long TExec_ResetTutorial(ViD_tt_Stock_& stk);
    long TExec_LoadTrainingDummy(ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_UnlockTutorial(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_ResetTutorial(void* self, ViD_tt_Stock_& stk);
    static long TRIGGER_TExec_LoadTrainingDummy(void* self, ViD_tt_Stock_& stk);
    static void RS2_TutorialManager_Callbacks_StaticInit();
    void* RS2_TutorialManager_Callbacks_Init(SCR* scr);
    void RS2_TutorialManager_Tutorial_SetUnlock(long id);
    void RS2_TutorialManager_Tutorial_Reset(long id);
    long RS2_TutorialManager_IsAllFatherCompleted(object o);
};

RS2_TutorialManager_libs::RS2_TutorialManager_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}

RS2_TutorialManager_libs::~RS2_TutorialManager_libs() {}

void RS2_TutorialManager_libs::StaticInit() {
    RS2_TutorialManager_Tests_StaticInit();
    RS2_TutorialManager_Functions_StaticInit();
    RS2_TutorialManager_Tutorials_StaticInit();
    RS2_TutorialManager_TrainingDummy_StaticInit();
    RS2_TutorialManager_Public_StaticInit();
    RS2_TutorialManager_Callbacks_StaticInit();
}

void RS2_TutorialManager_libs::Init(SCR* scr) {
    m_tests = RS2_TutorialManager_Tests_Init(scr);
    m_functions = RS2_TutorialManager_Functions_Init(scr);
    m_tutorials = RS2_TutorialManager_Tutorials_Init(scr);
    m_trainingDummy = RS2_TutorialManager_TrainingDummy_Init(scr);
    m_public = RS2_TutorialManager_Public_Init(scr);
    m_callbacks = RS2_TutorialManager_Callbacks_Init(scr);
}

#define TA_NAT(x) SCR_go_GetNativeObject((SCR*)(x))
#define TA_TUT(m) ((RS2_Tutorial_libs*)TA_NAT(m))
#define TA_DUMP(h) ((RS2_Tutorial_Dummy_libs*)TA_NAT(OBJ_MDFGet_C((OBJ*)(h), 0, 0)))
#define TA_IV ((RS2_TutorialManager_InitVars*)m_initVars)

// NONMATCHING: 95.9% stack frame 0x90 vs 0x80 and register assignment of locals in the loop
void RS2_TutorialManager_libs::RS2_TutorialManager_TutorialApply() {
    SCR2CPP_Context ctx(m_scr);
    TA_IV->fieldA8 = 0;
    for (int i = 0; i < 30; i++) {
        OBJ* o;
        OBJ* m;
        long id;
        void* h;
        long hm;
        o = SCR_ObjByKeyGet_C(TA_IV->keys[i]);
        if (!o || !TA_IV->keys[i]) goto NEXT;
        m = OBJ_MDFGet_C(o, 0, 0);
        if (TA_TUT(m)->RS2_Tutorial_GetState() == 5) {
            if (TA_TUT(m)->RS2_Tutorial_GetID() == TA_IV->field98) TA_IV->field98 = 0;
            goto NEXT;
        }
        if (TA_TUT(m)->RS2_Tutorial_GetState() == 1) {
            object ob;
            ob.m_handle = o;
            if (RS2_TutorialManager_IsAllFatherCompleted(ob)) TA_TUT(m)->RS2_Tutorial_SetState(2);
            goto NEXT;
        }
        if (TA_TUT(m)->RS2_Tutorial_GetState() == 2) {
            id = TA_TUT(m)->RS2_Tutorial_GetID();
            if (!TA_TUT(m)->RS2_Tutorial_NeedsDummy()) goto NEXT;
            {
                RS2_TM_ObjRef t44 = RS2_TutorialManager_GetTrainingDummy();
                if (!t44.m_handle) goto NEXT;
            }
            {
                RS2_TM_ObjRef t3c = RS2_TutorialManager_GetTrainingDummy();
                h = t3c.m_handle;
                RS2_TM_ObjRef t40 = TA_DUMP(h)->RS2_Tutorial_Dummy_GetSpawnObject();
                if (!t40.m_handle) goto NEXT;
            }
            if (TA_IV->field90 == id) goto NEXT;
            {
                RS2_TM_ObjRef t38 = RS2_TutorialManager_GetTrainingDummy();
                h = t38.m_handle;
                hm = TA_TUT(m)->RS2_Tutorial_GetHiddenMoveID();
                TA_DUMP(h)->DummyTuto_SetHiddenMoveId(hm);
            }
            {
                object none;
                RS2_TM_ObjRef t34 = RS2_TutorialManager_GetTrainingDummy();
                h = t34.m_handle;
                TA_DUMP(h)->RS2_Tutorial_Dummy_Tutorials_Activate(id, none);
            }
            TA_IV->field90 = id;
            TA_IV->field94 = 0;
            goto NEXT;
        }
        if (TA_TUT(m)->RS2_Tutorial_GetState() != 3) goto NEXT;
        if (TA_IV->notANoob != 0) goto CT;
        TA_IV->field98 = TA_TUT(m)->RS2_Tutorial_GetID();
        if (!TA_TUT(m)->RS2_Tutorial_NeedsDummy()) goto B2;
        {
            RS2_TM_ObjRef t2c = RS2_TutorialManager_GetTrainingDummy();
            if (!t2c.m_handle) goto B2;
        }
        {
            RS2_TM_ObjRef t24 = RS2_TutorialManager_GetTrainingDummy();
            h = t24.m_handle;
            RS2_TM_ObjRef t28 = TA_DUMP(h)->RS2_Tutorial_Dummy_GetSpawnObject();
            if (!t28.m_handle) goto B2;
        }
        if (TA_IV->field90 == TA_IV->field98) goto NEXT;
        {
            RS2_TM_ObjRef t20 = RS2_TutorialManager_GetTrainingDummy();
            h = t20.m_handle;
            hm = TA_TUT(m)->RS2_Tutorial_GetHiddenMoveID();
            TA_DUMP(h)->DummyTuto_SetHiddenMoveId(hm);
        }
        {
            object none;
            RS2_TM_ObjRef t1c = RS2_TutorialManager_GetTrainingDummy();
            h = t1c.m_handle;
            TA_DUMP(h)->RS2_Tutorial_Dummy_Tutorials_Activate(TA_IV->field98, none);
        }
        TA_IV->field90 = TA_IV->field98;
        TA_IV->field94 = 0;
    B2:
        if (!TA_TUT(m)->RS2_Tutorial_NeedsDummy()) goto NEXT;
        {
            RS2_TM_ObjRef t14 = RS2_TutorialManager_GetTrainingDummy();
            if (!t14.m_handle) goto NEXT;
        }
        {
            RS2_TM_ObjRef t0c = RS2_TutorialManager_GetTrainingDummy();
            h = t0c.m_handle;
            RS2_TM_ObjRef t10 = TA_DUMP(h)->RS2_Tutorial_Dummy_GetSpawnObject();
            if (!t10.m_handle) goto NEXT;
        }
        TA_IV->fieldA8 = 1;
        if (TA_IV->field94 == TA_IV->field98) goto NEXT;
        {
            RS2_TM_ObjRef t08 = RS2_TutorialManager_GetTrainingDummy();
            h = t08.m_handle;
            TA_DUMP(h)->RS2_Tutorial_Dummy_Tutorials_Start();
        }
        TA_IV->field94 = TA_IV->field98;
        goto NEXT;
    CT:
        TA_TUT(m)->RS2_Tutorial_CompleteTutorial();
        ((RS2_Hud_libs*)TA_NAT(*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialText_Disable();
    NEXT:
        ;
    }
    SCR2CPP_PopContext(ctx);
}

void RS2_TutorialManager_libs::RS2_TutorialManager_SetNotANoobMode(long on) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_TutorialManager_InitVars*)m_initVars)->notANoob = on;
    if (on) {
        for (int i = 0; i < 30; i++) {
            OBJ* o = SCR_ObjByKeyGet_C(((RS2_TutorialManager_InitVars*)m_initVars)->keys[i]);
            if (o && ((RS2_TutorialManager_InitVars*)m_initVars)->keys[i]) {
                OBJ* m = OBJ_MDFGet_C(o, 0, 0);
                if (m) {
                    if (((RS2_Tutorial_libs*)SCR_go_GetNativeObject((SCR*)m))->RS2_Tutorial_GetState() == 3) {
                        ((RS2_Tutorial_libs*)SCR_go_GetNativeObject((SCR*)m))->RS2_Tutorial_CompleteTutorial();
                        ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_TutorialText_Disable();
                    }
                }
            }
        }
    }
}

long RS2_TutorialManager_libs::RS2_TutorialManager_GetNotANoob() {
    SCR2CPP_Context ctx(m_scr);
    return ((RS2_TutorialManager_InitVars*)m_initVars)->notANoob;
}

void RS2_TutorialManager_libs::RS2_TutorialManager_TrainingDummyRegister(unsigned long key) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_TutorialManager_InitVars*)m_initVars)->dummyKey = key;
    ((RS2_TutorialManager_InitVars*)m_initVars)->field90 = 0;
    ((RS2_TutorialManager_InitVars*)m_initVars)->field94 = 0;
}

void RS2_TutorialManager_libs::RS2_TutorialManager_TrainingDummyUnRegister() {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_TutorialManager_InitVars*)m_initVars)->dummyKey = 0;
}

RS2_TM_ObjRef RS2_TutorialManager_libs::RS2_TutorialManager_GetTrainingDummy() {
    SCR2CPP_Context ctx(m_scr);
    void* p = SCR_ObjByKeyGet_C(((RS2_TutorialManager_InitVars*)m_initVars)->dummyKey);
    if (p) {
        return RS2_TM_ObjRef(p);
    }
    return RS2_TM_ObjRef((void*)0);
}

void RS2_TutorialManager_libs::RS2_TutorialManager_SetDummyPos(unsigned long key) {
    SCR2CPP_Context ctx(m_scr);
    RS2_TM_ObjRef d = RS2_TutorialManager_GetTrainingDummy();
    void* p = SCR_ObjByKeyGet_C(key);
    if (d.m_handle && p) {
        object o;
        o.m_handle = p;
        ((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)d.m_handle, 0, 0)))->RS2_Tutorial_Dummy_SetSpawnObject(o);
    }
}

// NONMATCHING: 99.7% stack slot of the context guard differs (0x10 vs 0xc, frame 0x30 vs 0x20)
void RS2_TutorialManager_libs::RS2_TutorialManager_DestroyTrainingDummy() {
    SCR2CPP_Context ctx(m_scr);
    RS2_TM_ObjRef d = RS2_TutorialManager_GetTrainingDummy();
    if (d.m_handle) {
        ((RS2_Tutorial_Dummy_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)d.m_handle, 0, 0)))->DummyTuto_Kill();
    }
}

long RS2_TutorialManager_libs::TExec_UnlockTutorial(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    RS2_TutorialManager_Tutorial_SetUnlock(*(long*)&stk);
    return 0;
}

long RS2_TutorialManager_libs::TExec_ResetTutorial(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    RS2_TutorialManager_Tutorial_Reset(*(long*)&stk);
    return 0;
}

long RS2_TutorialManager_libs::TExec_LoadTrainingDummy(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    RS2_TutorialManager_SetDummyPos(*(unsigned long*)&stk);
    return 0;
}

long RS2_TutorialManager_libs::TRIGGER_TExec_UnlockTutorial(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_TutorialManager_libs*)self)->TExec_UnlockTutorial(stk);
}

long RS2_TutorialManager_libs::TRIGGER_TExec_ResetTutorial(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_TutorialManager_libs*)self)->TExec_ResetTutorial(stk);
}

long RS2_TutorialManager_libs::TRIGGER_TExec_LoadTrainingDummy(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_TutorialManager_libs*)self)->TExec_LoadTrainingDummy(stk);
}

void RS2_TutorialManager_libs::RS2_TutorialManager_Tutorials_StaticInit() {}
void* RS2_TutorialManager_libs::RS2_TutorialManager_Tutorials_Init(SCR* scr) { return 0; }
void RS2_TutorialManager_libs::RS2_TutorialManager_TrainingDummy_StaticInit() {}
void* RS2_TutorialManager_libs::RS2_TutorialManager_TrainingDummy_Init(SCR* scr) { return 0; }
void RS2_TutorialManager_libs::RS2_TutorialManager_Public_StaticInit() {}
void* RS2_TutorialManager_libs::RS2_TutorialManager_Public_Init(SCR* scr) { return 0; }
void RS2_TutorialManager_libs::RS2_TutorialManager_Callbacks_StaticInit() {}
void* RS2_TutorialManager_libs::RS2_TutorialManager_Callbacks_Init(SCR* scr) { return 0; }
