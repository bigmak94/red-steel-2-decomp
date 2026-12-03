#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

long SCR_i_GetMetaLabel();
void SCR_SetMetaLabel(long v);
void SCR_TrackCurStop_C();
void* SCR_go_GetUniverseInit();
struct MDF;
long MDF_OwnerGet_C(MDF* m);

// RS2_DoorTeleporter_libs: declared only (its functions live in another packet).
class RS2_DoorTeleporter_libs : public SCR2CPP_BaseModel, public virtual CheckPoint_LIB {
public:
    void* m_vars;
    void* m_initVars;
    void* m_staticVars;
    char m_pad18[0xC];
    RS2_DoorTeleporter_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_DoorTeleporter_libs();
    virtual void Actor_CheckpointExchange(long*, long);
    virtual long Actor_CheckpointPersistancy();
};

class RS2_DoorTeleporter : public RS2_DoorTeleporter_libs {
public:
    void* m_vars;      // 0x24
    void* m_initVars;  // 0x28
    void* m_staticVars; // 0x2C
    RS2_DoorTeleporter(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual Damage_LIB* Cast_Damage_LIB();
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB();
    virtual Message_LIB* Cast_Message_LIB();
    virtual Ingredient_LIB* Cast_Ingredient_LIB();
    virtual Quest_LIB* Cast_Quest_LIB();
    virtual ~RS2_DoorTeleporter();
    static RS2_DoorTeleporter* Create(SCR*);
    static long TRACK_DoorTeleporter_Init(void*, unsigned long);
    long _DoorTeleporter_Init();
};

// __ct__18RS2_DoorTeleporterFP3SCR
RS2_DoorTeleporter::RS2_DoorTeleporter(SCR* scr) : RS2_DoorTeleporter_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

// __dt__18RS2_DoorTeleporterFv
RS2_DoorTeleporter::~RS2_DoorTeleporter() {}

// Create__18RS2_DoorTeleporterFP3SCR
RS2_DoorTeleporter* RS2_DoorTeleporter::Create(SCR* scr) { return new RS2_DoorTeleporter(scr); }

// _DoorTeleporter_Init__18RS2_DoorTeleporterFv
long RS2_DoorTeleporter::_DoorTeleporter_Init() {
    if (SCR_i_GetMetaLabel() != 1) SCR_SetMetaLabel(1);
    long i = 0;
    while (SCR_i_GetMetaLabel() != 0) {
        if (i++ != 0) return 1;
        goto check;
    body:
        if (*(long*)m_vars != 0) {
            SCR_SetMetaLabel(0);
            continue;
        }
        *(long*)m_vars = MDF_OwnerGet_C((MDF*)*(void**)((char*)SCR_go_GetUniverseInit() + 0x13e6c));
    check:
        if (i-- != 0) goto body;
    }
    SCR_TrackCurStop_C();
    return 2;
}

// TRACK_DoorTeleporter_Init__18RS2_DoorTeleporterFPvUl
long RS2_DoorTeleporter::TRACK_DoorTeleporter_Init(void* self, unsigned long) {
    return ((RS2_DoorTeleporter*)self)->_DoorTeleporter_Init();
}

// StaticInit__18RS2_DoorTeleporterFv
void RS2_DoorTeleporter::StaticInit() { RS2_DoorTeleporter_libs::StaticInit(); }

// Init__18RS2_DoorTeleporterFP3SCR
void RS2_DoorTeleporter::Init(SCR* scr) {}

// Cast_Damage_LIB__18RS2_DoorTeleporterFv
#pragma push
#pragma warning off (10184)
Damage_LIB* RS2_DoorTeleporter::Cast_Damage_LIB() {}
// Cast_CheckPoint_LIB__18RS2_DoorTeleporterFv
CheckPoint_LIB* RS2_DoorTeleporter::Cast_CheckPoint_LIB() { return this; }
// Cast_Message_LIB__18RS2_DoorTeleporterFv
Message_LIB* RS2_DoorTeleporter::Cast_Message_LIB() {}
// Cast_Ingredient_LIB__18RS2_DoorTeleporterFv
Ingredient_LIB* RS2_DoorTeleporter::Cast_Ingredient_LIB() {}
// Cast_Quest_LIB__18RS2_DoorTeleporterFv
Quest_LIB* RS2_DoorTeleporter::Cast_Quest_LIB() {}
#pragma pop
