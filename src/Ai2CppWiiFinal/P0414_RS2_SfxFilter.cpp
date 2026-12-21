#include "ai2cpp/interfaces.h"

long SCR_ObjMe_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

class RS2_SfxManager_libs {
public:
    void SfxManager_RegisterFilter(long, object, long, long, long, vector, long, long);
    void SfxManager_Filter_BlendAlpha(long, float, long, long);
    void SfxManager_Filter_BlendThreshold(long, float, long, long);
};

inline RS2_SfxManager_libs* SfxMgr() {
    return (RS2_SfxManager_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e90));
}

class RS2_SfxFilter_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;        // 0x8
    void* m_initVars;    // 0xC
    void* m_staticVars;  // 0x10
    RS2_SfxFilter_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_SfxFilter_libs();
};

class RS2_SfxFilter : public RS2_SfxFilter_libs {
public:
    void* m_vars;        // 0x14
    void* m_initVars;    // 0x18
    void* m_staticVars;  // 0x1C
    RS2_SfxFilter(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_SfxFilter();
    static RS2_SfxFilter* Create(SCR* scr);
    static long TRACK_SfxFilter_Init(void* self, unsigned long);
    long _SfxFilter_Init();
};

struct SfxFilterVars {
    long f00;
    long f04;
    long f08;
    float fAlpha;   // 0x0C
    long f10;
    float fThr;     // 0x14
    long f18;
    long f1C;
    long x20, y24, z28;   // vector stored as words
    long f2C;
    long f30, f34, f38, f3C;
};

#define VARS ((SfxFilterVars*)m_vars)

// NONMATCHING: 97.2% m_vars reload after ObjMe() in the first call block (target keeps the top-level pointer in r4, reloads into r30); logic verified
// _SfxFilter_Init__13RS2_SfxFilterFv
long RS2_SfxFilter::_SfxFilter_Init() {
    if (VARS->f30 != 0) {
        if (VARS->f34 == 0) {
            SfxFilterVars* w = VARS;
            SfxMgr()->SfxManager_RegisterFilter(w->f04, ObjMe(), w->f18, w->f08, w->f10, *(vector*)&w->x20, w->f1C, w->f2C);
            if (w->f00 != 0) {
                SfxMgr()->SfxManager_Filter_BlendAlpha(w->f04, w->fAlpha, 0, w->f08);
                w = VARS;
                SfxMgr()->SfxManager_Filter_BlendThreshold(w->f04, w->fThr, 0xff, w->f10);
            }
            VARS->f34 = 1;
            VARS->f38 = VARS->f08;
            VARS->f3C = VARS->f10;
        }
    } else {
        VARS->f30 = 1;
    }
    SfxFilterVars* u = VARS;
    if (u->f34 != 0) {
        if (u->f00 != 0) {
            long t = u->f10;
            if (u->f3C != t) {
                SfxMgr()->SfxManager_Filter_BlendThreshold(u->f04, u->fThr, -1, t);
                VARS->f3C = VARS->f10;
            }
            u = VARS;
            long a = u->f08;
            if (u->f38 != a) {
                SfxMgr()->SfxManager_Filter_BlendAlpha(u->f04, u->fAlpha, -1, a);
                VARS->f38 = VARS->f08;
            }
        }
    }
    return 2;
}
#undef VARS

// TRACK_SfxFilter_Init__13RS2_SfxFilterFPvUl
long RS2_SfxFilter::TRACK_SfxFilter_Init(void* self, unsigned long) {
    return ((RS2_SfxFilter*)self)->_SfxFilter_Init();
}

// __ct__13RS2_SfxFilterFP3SCR
RS2_SfxFilter::RS2_SfxFilter(SCR* scr) : RS2_SfxFilter_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__13RS2_SfxFilterFv
RS2_SfxFilter::~RS2_SfxFilter() {}

// Create__13RS2_SfxFilterFP3SCR
RS2_SfxFilter* RS2_SfxFilter::Create(SCR* scr) { return new RS2_SfxFilter(scr); }

// StaticInit__13RS2_SfxFilterFv
void RS2_SfxFilter::StaticInit() { RS2_SfxFilter_libs::StaticInit(); }

// Init__13RS2_SfxFilterFP3SCR
void RS2_SfxFilter::Init(SCR* scr) {}

// Cast_Quest_LIB__13RS2_SfxFilterFv
Quest_LIB* RS2_SfxFilter::Cast_Quest_LIB() {}

// Cast_Ingredient_LIB__13RS2_SfxFilterFv
Ingredient_LIB* RS2_SfxFilter::Cast_Ingredient_LIB() {}

// Cast_Message_LIB__13RS2_SfxFilterFv
Message_LIB* RS2_SfxFilter::Cast_Message_LIB() {}

// Cast_CheckPoint_LIB__13RS2_SfxFilterFv
CheckPoint_LIB* RS2_SfxFilter::Cast_CheckPoint_LIB() {}

// Cast_Damage_LIB__13RS2_SfxFilterFv
Damage_LIB* RS2_SfxFilter::Cast_Damage_LIB() {}
