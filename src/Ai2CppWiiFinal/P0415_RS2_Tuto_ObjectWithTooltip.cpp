#include "ai2cpp/interfaces.h"

long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
long SCR_ObjMe_C();
void SCR_TrackCurStop_C();
void* SCR_go_GetUniverseInit();
void* SCR_go_GetNativeObject(SCR* scr);

struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

class RS2_Hud_libs {
public:
    void Hud_RegisterForTooltip(object o, long l);
    long Hud_IsInitMagmaDone();
};

class RS2_Tuto_ObjectWithTooltip_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Tuto_ObjectWithTooltip_Functions_Init_14;   // 0x14
    void* m_Tuto_ObjectWithTooltip_Public_Init_18;   // 0x18
    RS2_Tuto_ObjectWithTooltip_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Tuto_ObjectWithTooltip_libs();
    long Tuto_ObjectWithTooltip_Functions_Init(SCR*);
    static void Tuto_ObjectWithTooltip_Functions_StaticInit();
    long Tuto_ObjectWithTooltip_GetTXGKey();
    long Tuto_ObjectWithTooltip_GetTextID();
    long Tuto_ObjectWithTooltip_Public_Init(SCR*);
    static void Tuto_ObjectWithTooltip_Public_StaticInit();
    void Tuto_ObjectWithTooltip_SetTXGKey(unsigned long);
    void Tuto_ObjectWithTooltip_SetTextID(long);
};

class RS2_Tuto_ObjectWithTooltip : public RS2_Tuto_ObjectWithTooltip_libs {
public:
    void* m_vars;   // 0x1C
    void* m_initVars;   // 0x20
    void* m_staticVars;   // 0x24
    RS2_Tuto_ObjectWithTooltip(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual ~RS2_Tuto_ObjectWithTooltip();
    static RS2_Tuto_ObjectWithTooltip* Create(SCR*);
    static long TRACK_Tuto_ObjectWithTooltip_Init(void*, unsigned long);
    long _Tuto_ObjectWithTooltip_Init();
};

long RS2_Tuto_ObjectWithTooltip::_Tuto_ObjectWithTooltip_Init() {
    long n;
    if (SCR_i_GetMetaLabel() != 1) {
        SCR_SetMetaLabel(1);
    }
    n = 0;
    goto CHECK;
B4:
    if (n++ == 0) goto F4;
    return 1;
CC:
    if (((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_IsInitMagmaDone() == 0) goto F4;
    SCR_SetMetaLabel(0);
    goto CHECK;
F4:
    if (n-- != 0) goto CC;
CHECK:
    if (SCR_i_GetMetaLabel() != 0) goto B4;
    ((RS2_Hud_libs*)SCR_go_GetNativeObject((SCR*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e84)))->Hud_RegisterForTooltip(ObjMe(), *(long*)((char*)m_initVars + 8));
    SCR_TrackCurStop_C();
    return 2;
}

long RS2_Tuto_ObjectWithTooltip::TRACK_Tuto_ObjectWithTooltip_Init(void* self, unsigned long) {
    return ((RS2_Tuto_ObjectWithTooltip*)self)->_Tuto_ObjectWithTooltip_Init();
}

RS2_Tuto_ObjectWithTooltip::RS2_Tuto_ObjectWithTooltip(SCR* scr) : RS2_Tuto_ObjectWithTooltip_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

RS2_Tuto_ObjectWithTooltip::~RS2_Tuto_ObjectWithTooltip() {}

RS2_Tuto_ObjectWithTooltip* RS2_Tuto_ObjectWithTooltip::Create(SCR* scr) {
    return new RS2_Tuto_ObjectWithTooltip(scr);
}

void RS2_Tuto_ObjectWithTooltip::StaticInit() {
    RS2_Tuto_ObjectWithTooltip_libs::StaticInit();
}

void RS2_Tuto_ObjectWithTooltip::Init(SCR* scr) {}
