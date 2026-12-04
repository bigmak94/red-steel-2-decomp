#include "ai2cpp/scr2cpp.h"
#include "ai2cpp/vector_ops.h"

// Free-function script library (no class): Universe_LIB, AnimCallbacks_LIB, Callbacks, TTest/TrigTest.
struct ViD_tt_Stock_ { long w[2]; };
#define STK(off) (*(long*)((char*)&stk + (off)))
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
long SCR_ObjMe_C();
void* SCR_MdfMe_C();
long SCR_MainActorGet_C(long);
long OBJ_IsApply_C(OBJ*);
long IO_KeyboardKeyPressed_C(long);
long IO_JoystickButtonPressed_C(long, long);
long IO_JoystickButtonJustPressed_C(long, long);
void* SCR_go_GetGlobalLibVars(unsigned long idx);
long SCR_IsUnivActive_C();
void ViD_SetWiiIconsProhibited_C(long v);
void* SCR_go_GetUniverseInit();
#define UNIV_L(off) (*(long*)((char*)SCR_go_GetUniverseInit() + (off)))
#define UNIV_F(off) (*(float*)((char*)SCR_go_GetUniverseInit() + (off)))
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
void* OBJ_MDFGet_C(OBJ* o, long a, long b);
struct MDF;
struct BVO;
long MDF_IsApply_C(MDF* m);
long ZDE_ZdePosOverlap_C(ZDE* z, MTH_tt_Vector3* p);
long ZDE_ZdeZdeOverlap_C(ZDE* z, MDF* m);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* p);
float OBJ_SqrDist_C(OBJ* a, OBJ* b);
float OBJ_SqrHorzDist_C(OBJ* a, OBJ* b);
long OBJ_CustomBitsGet_C(OBJ* o);
long OBJ_CustomBitsTest_C(OBJ* o, long bit);
long ZDE_ZdePosGetAllOverlaps_C(ZDE* z, OBJ** out, long n, long flags);
long SCR_ModelKeyGet_C(SCR* scr);
void DBG_Error_C(char* s);
void OBJ_BankingGet_C(OBJ* o, MTH_tt_Vector3* p);
void OBJ_SightGet_C(OBJ* o, MTH_tt_Vector3* p);
float MTH_VecDotProduct_C(MTH_tt_Vector3* a, MTH_tt_Vector3* b);
float MTH_VecSqrNorm_C(MTH_tt_Vector3* a);
float MTH_FloatSqrt_C(float f);
float MTH_FloatCos_C(float f);
long OBJ_CustomBitsTest_C(OBJ* o, long bit);
long OBJ_BVView3Dto2DRect_C(OBJ* o, long a, MTH_tt_Vector3* p, MTH_tt_Vector3* q);
extern void* _Universe_LIB_vars;
extern void* _AnimCallbacks_LIB_vars;
void DBG_TraceColorSet_C(long c);
void DBG_TraceString_C(SCR* scr, long lvl, char* str);
void DBG_TraceEOL_C(SCR* scr, long lvl);
void Univers_CleanAllMapsCheckpointsAndMessages(SCR* scr, object o);
// NONMATCHING: 98.1% loop-counter/store register order differs
void Univers_CleanMapBackup(SCR* scr, object o);
// NONMATCHING: 95.5% loop-counter/store register order differs
void Univers_CleanSaveBackup(SCR* scr, object o);
// NONMATCHING: 98.2% loop-counter/store register order differs
void Univers_CleanChkpBackup(SCR* scr, object o);
void Univers_CleanAllProfileDatas(SCR* scr, object o);
void Univers_CleanAllOptionsDatas(SCR* scr, object o);
#define UNIV_IX(idx, off) (*(long*)((char*)SCR_go_GetUniverseInit() + (idx) + (off)))
void DBG_TraceKeyName_C(SCR* scr, long lvl, long key);
void DBG_TraceHexa_C(SCR* scr, long lvl, long v);
long BVO_IsRunning_C(BVO* b);
void BVO_Stop_C(BVO* b, long a);
void MDF_ControlApplySet_C(MDF* m, long a);
MDF* WOR_MDFGetByID_C(long a, long b);
void Universe_BackupCheckPointInfos(SCR* scr, object o, long a);
void Global_SetIsTransitingMaps(SCR* scr, object o, long a);
inline vector PosOfObj(object b) { vector r; OBJ_PosGet_C((OBJ*)b.m_handle, (MTH_tt_Vector3*)&r); return r; }
inline vector PosOfObjC(object b) { vector r; OBJ_PosGet_C((OBJ*)b.m_handle, (MTH_tt_Vector3*)&r); return r; }
inline vector BankOfObjC(object b) { vector r; OBJ_BankingGet_C((OBJ*)b.m_handle, (MTH_tt_Vector3*)&r); return r; }
inline vector SightOfObjC(object b) { vector r; OBJ_SightGet_C((OBJ*)b.m_handle, (MTH_tt_Vector3*)&r); return r; }

void Univers_CleanChkpBackup(SCR* scr, object o) {
    DBG_TraceColorSet_C(0xAA8888);
    DBG_TraceString_C(scr, 5, "[Checkpoint] Cleaning Chkp Structure...");
    DBG_TraceColorSet_C(0);
    DBG_TraceEOL_C(scr, 5);
    long k = 0;
    for (; k < UNIV_L(0x136C4); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x4DB2] = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x13708) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x1370C) = 0;
    }
    UNIV_L(0x136C4) = 0;
    k = 0;
    for (; k < UNIV_L(0x13788); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x4DE3] = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x137AC) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x137B0) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x137B4) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x137B8) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x137BC) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x137C0) = 0;
    }
    UNIV_L(0x13788) = 0;
    k = 0;
    for (; k < UNIV_L(0xEA7C); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x3AA0] = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0xEB80) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0xEB84) = 0;
    }
    UNIV_L(0xEA7C) = 0;
    k = 0;
    for (; k < UNIV_L(0xED80); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x3B61] = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0xEE04) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0xEE08) = 0;
    }
    UNIV_L(0xED80) = 0;
    k = 0;
    for (; k < UNIV_L(0xEF04); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x3BC3] = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x3DC3] = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x3FC3] = 0;
    }
    UNIV_L(0xEF04) = 0;
    UNIV_L(0xEF08) = 0;
    k = 0;
    for (; k < UNIV_L(0x1070C); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x41C5] = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x44BD] = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x47B5] = 0;
    }
    UNIV_L(0x1070C) = 0;
    UNIV_L(0x10710) = 0;
    k = 0;
    for (; k < UNIV_L(0x130B4); k++) {
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x12AB4) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x12AB8) = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x4BAD] = 0;
    }
    UNIV_L(0x130B4) = 0;
    k = 0;
    for (; k < UNIV_L(0x136B8); k++) {
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x130B8) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x130BC) = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x4D2E] = 0;
    }
    UNIV_L(0x136B8) = 0;
    UNIV_L(0x136BC) = 0;
    UNIV_L(0x1386C) = 0;
    UNIV_L(0xEA78) = 0;
    UNIV_L(0x136C0) = 0;
    UNIV_L(0x13870) = 0;
}

void Univers_CleanMapBackup(SCR* scr, object o) {
    DBG_TraceColorSet_C(0xAA8888);
    DBG_TraceString_C(scr, 5, "[Checkpoint] Cleaning Map Structure...");
    DBG_TraceColorSet_C(0);
    DBG_TraceEOL_C(scr, 5);
    long k = 0;
    for (; k < UNIV_L(0x9AC4); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x26B2] = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x9B08) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x9B0C) = 0;
    }
    UNIV_L(0x9AC4) = 0;
    k = 0;
    for (; k < UNIV_L(0x9B88); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x26E3] = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x9BAC) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x9BB0) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x9BB4) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x9BB8) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x9BBC) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x9BC0) = 0;
    }
    UNIV_L(0x9B88) = 0;
    k = 0;
    for (; k < UNIV_L(0x4E7C); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x13A0] = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x4F80) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x4F84) = 0;
    }
    UNIV_L(0x4E7C) = 0;
    k = 0;
    for (; k < UNIV_L(0x5180); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x1461] = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x5204) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x5208) = 0;
    }
    UNIV_L(0x5180) = 0;
    k = 0;
    for (; k < UNIV_L(0x5304); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x14C3] = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x16C3] = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x18C3] = 0;
    }
    UNIV_L(0x5304) = 0;
    UNIV_L(0x5308) = 0;
    k = 0;
    for (; k < UNIV_L(0x6B0C); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x1AC5] = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x1DBD] = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x20B5] = 0;
    }
    UNIV_L(0x6B0C) = 0;
    UNIV_L(0x6B10) = 0;
    k = 0;
    for (; k < UNIV_L(0x94B4); k++) {
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x8EB4) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x8EB8) = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x24AD] = 0;
    }
    UNIV_L(0x94B4) = 0;
    k = 0;
    for (; k < UNIV_L(0x9AB8); k++) {
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x94B8) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x94BC) = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x262E] = 0;
    }
    UNIV_L(0x9AB8) = 0;
    UNIV_L(0x9ABC) = 0;
    UNIV_L(0x9C6C) = 0;
    UNIV_L(0x4E78) = 0;
    UNIV_L(0x9AC0) = 0;
    UNIV_L(0x9C70) = 0;
}

void Univers_CleanSaveBackup(SCR* scr, object o) {
    DBG_TraceColorSet_C(0xAA8888);
    DBG_TraceString_C(scr, 5, "[Checkpoint] Cleaning Save Structure...");
    DBG_TraceColorSet_C(0);
    DBG_TraceEOL_C(scr, 5);
    long k = 0, a = 0, b = 0;
    for (; k < UNIV_L(0x4CC8); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x1333] = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x4D0C) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x4D10) = 0;
    }
    UNIV_L(0x4CC8) = 0;
    k = 0; b = 0; a = 0;
    for (; k < UNIV_L(0x4D8C); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x1364] = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x4DB0) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x4DB4) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x4DB8) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x4DBC) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x4DC0) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 0x18 + 0x4DC4) = 0;
    }
    UNIV_L(0x4D8C) = 0;
    k = 0; a = 0; b = 0;
    for (; k < UNIV_L(0x80); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x21] = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x184) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x188) = 0;
    }
    UNIV_L(0x80) = 0;
    k = 0; a = 0; b = 0;
    for (; k < UNIV_L(0x384); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0xE2] = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x408) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x40C) = 0;
    }
    UNIV_L(0x384) = 0;
    k = 0; b = 0;
    for (; k < UNIV_L(0x508); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x144] = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x344] = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x544] = 0;
    }
    UNIV_L(0x508) = 0;
    UNIV_L(0x50C) = 0;
    k = 0; b = 0;
    for (; k < UNIV_L(0x1D10); k++) {
        ((long*)SCR_go_GetUniverseInit())[k + 0x746] = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0xA3E] = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0xD36] = 0;
    }
    UNIV_L(0x1D10) = 0;
    UNIV_L(0x1D14) = 0;
    k = 0; a = 0; b = 0;
    for (; k < UNIV_L(0x46B8); k++) {
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x40B8) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x40BC) = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x112E] = 0;
    }
    UNIV_L(0x46B8) = 0;
    k = 0; a = 0; b = 0;
    for (; k < UNIV_L(0x4CBC); k++) {
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x46BC) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + k * 8 + 0x46C0) = 0;
        ((long*)SCR_go_GetUniverseInit())[k + 0x12AF] = 0;
    }
    UNIV_L(0x4CBC) = 0;
    UNIV_L(0x4CC0) = 0;
    UNIV_L(0x4E70) = 0;
    UNIV_L(0x7C) = 0;
    UNIV_L(0x4CC4) = 0;
    UNIV_L(0x4E74) = 0;
}

void Univers_CleanAllProfileDatas(SCR* scr, object o) {
    DBG_TraceColorSet_C(0xAA8888);
    DBG_TraceString_C(scr, 5, "[Checkpoint] Cleaning Raw Structure...");
    DBG_TraceColorSet_C(0);
    DBG_TraceEOL_C(scr, 5);
    for (long off = 0, k = 0; k < UNIV_L(0xE8C0); k++, off += 4) { ((long*)SCR_go_GetUniverseInit())[k + 0x3a31] = 0; }
    UNIV_L(0xE8C0) = 0;
    for (long k = 0, off = 0; k < UNIV_L(0xE984); k++, off += 4) { ((long*)SCR_go_GetUniverseInit())[k + 0x3a62] = 0; }
    UNIV_L(0xE984) = 0;
    UNIV_L(0x10) = 0;
    for (long k = 0; k < 7; k++) *(long*)((char*)SCR_go_GetUniverseInit() + k * 4 + 0x14) = 0;
    UNIV_L(0xEA68) = 0;
    UNIV_L(0x14124) = 0;
    UNIV_L(0x13CC0) = 1;
    UNIV_L(0xEA6C) = 0;
}

void Univers_CleanAllOptionsDatas(SCR* scr, object o) {
    UNIV_L(0x30) = 2;
    UNIV_L(0x34) = 0;
    UNIV_L(0x38) = 1;
    UNIV_L(0x3C) = 1;
    UNIV_L(0x40) = 0;
    UNIV_L(0x48) = 0;
    UNIV_L(0x44) = 0;
    UNIV_L(0x4C) = 25;
    UNIV_L(0x50) = 25;
    UNIV_L(0x54) = 1;
    UNIV_L(0x58) = 50;
    UNIV_L(0x5C) = 50;
    UNIV_L(0x60) = 1;
    UNIV_L(0x64) = 1;
    UNIV_F(0x68) = 0.15f;
    UNIV_F(0x6C) = 0.25f;
    UNIV_F(0x70) = 1.0f;
    UNIV_F(0x74) = 0.67f;
    UNIV_L(0x78) = 0;
}

void Univers_FullReinitCheckPointInfos(SCR* scr, const object o) {
    UNIV_L(0x4) = 0;
    UNIV_L(0x8) = 0;
    UNIV_L(0xC) = 0;
    Univers_CleanAllOptionsDatas(scr, o);
    Univers_CleanAllProfileDatas(scr, o);
    Univers_CleanAllMapsCheckpointsAndMessages(scr, o);
    Univers_CleanMapBackup(scr, o);
    Univers_CleanSaveBackup(scr, o);
    Univers_CleanChkpBackup(scr, o);
}

long Universe_IsActive(SCR* scr, object o) {
    long r = 0;
    if (SCR_IsUnivActive_C()) {
        if (UNIV_L(0x13C7C)) r = 1;
    }
    return r;
}

long Universe_ReloadNeeded(SCR* scr, object o, unsigned long id) {
    long r31 = 1;
    long r30 = 0;
    if (id == 0) {
        r31 = 0;
    } else {
        long r27 = 0;
        if (SCR_IsUnivActive_C()) {
            if (UNIV_L(0x13C7C)) r27 = 1;
        }
        if (r27 == 0) {
            r31 = 1;
        } else if (UNIV_L(0x13CBC)) {
            r31 = 1;
        } else if (id == 0x4D311833 || id == 0x3330D5A7) {
            r31 = 0;
        } else {
            if (id == (unsigned long)UNIV_L(0x13C5C)) {
                r30 = 1;
                if (UNIV_L(0x13C80)) { r31 = 0; }
                else if (UNIV_L(0x138F8)) { r31 = 0; }
                else if (UNIV_L(0x13C84)) { r31 = 0; }
            } else if (UNIV_L(0x13D20)) { r31 = 0; }
        }
    }
    if (r31) {
        DBG_TraceColorSet_C(0xFF);
        DBG_TraceString_C(scr, 5, "[Loading] Reloading : ");
        DBG_TraceKeyName_C(scr, 5, id);
        DBG_TraceString_C(scr, 5, " (");
        DBG_TraceHexa_C(scr, 5, id);
        DBG_TraceString_C(scr, 5, ")");
        if (r30) {
            DBG_TraceString_C(scr, 5, "  -- ");
            if (UNIV_L(0x13C80)) DBG_TraceString_C(scr, 5, "M");
            if (UNIV_L(0x138F8)) DBG_TraceString_C(scr, 5, "S");
            if (UNIV_L(0x13C84)) DBG_TraceString_C(scr, 5, "C");
        }
        DBG_TraceEOL_C(scr, 5);
        DBG_TraceColorSet_C(0);
    }
    return r31;
}

void Universe_AlloWiiIcons(SCR* scr, object o, long b) {
    UNIV_L(0x13CE4) = (b == 0);
    ViD_SetWiiIconsProhibited_C(UNIV_L(0x13CE4));
}

// NONMATCHING: 98.7% slot <= 1 check compiled as ble+b in target (ViD_SetWiiIconsProhibited moved inside the guards: logic fix)
void Universe_StopVideo(SCR* scr, object o) {
    if (UNIV_L(0x13CD8) >= 0) {
    if (UNIV_L(0x13CD8) > 1) return;
        long off = UNIV_L(0x13CD8) * 4;
        if (*(long*)((char*)SCR_go_GetUniverseInit() + off + 0x13CC8)) {
            if (BVO_IsRunning_C((BVO*)UNIV_L(0x13CC8))) {
                BVO_Stop_C((BVO*)UNIV_L(0x13CC8), 0);
                UNIV_L(0x13EB4) = 0;
            }
            if (BVO_IsRunning_C((BVO*)UNIV_L(0x13CCC))) {
                BVO_Stop_C((BVO*)UNIV_L(0x13CCC), 0);
                UNIV_L(0x13EB4) = 0;
            }
            MDF_ControlApplySet_C((MDF*)UNIV_L(0x13CC8), 0);
            MDF_ControlApplySet_C((MDF*)UNIV_L(0x13CCC), 0);
            void* m = WOR_MDFGetByID_C(0x2E, 0xA);
            if (m) {
                BVO_Stop_C((BVO*)m, 0);
                MDF_ControlApplySet_C((MDF*)m, 0);
                UNIV_L(0x13EB4) = 0;
            }
        ViD_SetWiiIconsProhibited_C(UNIV_L(0x13CE4));
        }
    }
}


void Universe_ChapterLaunch(SCR* scr, const object o, long chapter) {
    object c1 = o;
    Universe_BackupCheckPointInfos(scr, c1, 0);
    long r26;
    long r31;
    switch (chapter) {
    case 1: r26 = 0x2D30299F; r31 = -1; break;
    case 2: r26 = 0x5A3026A1; r31 = -1; break;
    case 3: r26 = 0x2A312157; r31 = -1; break;
    case 4: r26 = 0x7F30056C; r31 = -1; break;
    case 5: r26 = 0x3F3068E6; r31 = 10; break;
    case 6: r26 = 0x47301C49; r31 = 13; break;
    case 7: r26 = 0x3D3049B4; r31 = 14; break;
    default:
        DBG_Error_C("[Universe_ChapterLaunch] This is not a valid Id!");
        break;
    }
    UNIV_L(0x13CE0) = 0;
    if (r31 == -1) UNIV_L(0x13CE0) = 1;
    UNIV_L(0x13C58) = r26;
    UNIV_L(0x13CD0) = r31;
    UNIV_L(0x13CD8) = 0;
    UNIV_L(0x13DB8) = 0;
    UNIV_L(0x13D8C) = 0;
    UNIV_L(0x13DF8) = 0;
    object c2 = o;
    Global_SetIsTransitingMaps(scr, c2, 1);
    UNIV_L(0x1391C) = chapter;
    UNIV_L(0x1392C) = 0;
}

void Universe_LIB_StaticInit() {}

void Universe_LIB_Init() {
    _Universe_LIB_vars = SCR_go_GetGlobalLibVars(0x4d31343d);
}

long Callback_100(SCR* scr, object o, ViD_tt_Stock_& stk) { return 1; }

long Callback_1000(SCR* scr, object o, ViD_tt_Stock_& stk) { return 1; }

long Callback_101(SCR* scr, object o, ViD_tt_Stock_& stk) { return 1; }

long Callback_110(SCR* scr, object o, ViD_tt_Stock_& stk) { return 1; }

long Callback_200(SCR* scr, object o, ViD_tt_Stock_& stk) { return 1; }

long TRIGGER_Callback_100(void* self, ViD_tt_Stock_& stk) { return Callback_100((SCR*)SCR_MdfMe_C(), ObjMe(), stk); }

long TRIGGER_Callback_1000(void* self, ViD_tt_Stock_& stk) { return Callback_1000((SCR*)SCR_MdfMe_C(), ObjMe(), stk); }

long TRIGGER_Callback_101(void* self, ViD_tt_Stock_& stk) { return Callback_101((SCR*)SCR_MdfMe_C(), ObjMe(), stk); }

long TRIGGER_Callback_110(void* self, ViD_tt_Stock_& stk) { return Callback_110((SCR*)SCR_MdfMe_C(), ObjMe(), stk); }

long TRIGGER_Callback_200(void* self, ViD_tt_Stock_& stk) { return Callback_200((SCR*)SCR_MdfMe_C(), ObjMe(), stk); }

void AnimCallbacks_LIB_StaticInit() {}

void AnimCallbacks_LIB_Init() {
    _AnimCallbacks_LIB_vars = SCR_go_GetGlobalLibVars(0x4d316e92);
}

long TTest_True(SCR* scr, object o, ViD_tt_Stock_& stk) { return 1; }

long TTest_False(SCR* scr, object o, ViD_tt_Stock_& stk) { return 0; }

long TTest_MainActor(SCR* scr, object o, ViD_tt_Stock_& stk) {
    long flag = STK(0x10);
    long m = SCR_MainActorGet_C(0);
    long eq = (m == STK(0x28));
    if (flag) return 1 - eq;
    return eq;
}

long TTest_ObjectActive(SCR* scr, object o, ViD_tt_Stock_& stk) {
    if (STK(0x28)) {
        if (OBJ_IsApply_C((OBJ*)STK(0x28))) return 1;
    }
    return 0;
}

long TTest_KeyPressed(SCR* scr, object o, ViD_tt_Stock_& stk) {
    long flag = STK(0x10);
    long p = IO_KeyboardKeyPressed_C(STK(0)) != 0;
    if (flag) return 1 - p;
    return p;
}

long TTest_JoyButtonPressed(SCR* scr, object o, ViD_tt_Stock_& stk) {
    long flag = STK(0x10);
    long p = IO_JoystickButtonPressed_C(0, STK(0)) != 0;
    if (flag) return 1 - p;
    return p;
}

long TTest_JoyButtonJustPressed(SCR* scr, object o, ViD_tt_Stock_& stk) {
    long flag = STK(0x10);
    long p = IO_JoystickButtonJustPressed_C(0, STK(0)) != 0;
    if (flag) return 1 - p;
    return p;
}

long TrigTest_PosInBV(SCR* scr, object a, vector v, object c) {
    void*m;
    long i = 0;
    for (; i < 5; i++) {
        m = OBJ_MDFGet_C((OBJ*)c.m_handle, 0x13, i);
        if (m) {
            if (MDF_IsApply_C((MDF*)m)) {
                if (ZDE_ZdePosOverlap_C((ZDE*)m, (MTH_tt_Vector3*)&v)) return 1;
            }
        }
    }
    return 0;
}

long TrigTest_PivotInBV(SCR* scr, const object a, const object b, const object c, long f) {
    long r = TrigTest_PosInBV(scr, ObjFromHandle((long)a.m_handle), PosOfObj(b), ObjFromHandle((long)c.m_handle));
    if (f) r = !r;
    return r;
}

long TTest_PivotInBV(SCR* scr, const object o, ViD_tt_Stock_& stk) {
    if (STK(0x2c) == 0) {
        STK(0x2c) = SCR_ObjMe_C();
    }
    return TrigTest_PivotInBV(scr, o, *(object*)((char*)&stk + 0x28), *(object*)((char*)&stk + 0x2c), STK(0));
}

long TTest_ActorPlayedPivotInBV(SCR* scr, const object o, ViD_tt_Stock_& stk) {
    if (STK(0x2c) == 0) {
        STK(0x2c) = SCR_ObjMe_C();
    }
    if ((unsigned long)STK(0x28) != (unsigned long)SCR_MainActorGet_C(0)) {
        return STK(0) != 0;
    }
    return TrigTest_PivotInBV(scr, o, *(object*)((char*)&stk + 0x28), *(object*)((char*)&stk + 0x2c), STK(0));
}

long TrigTest_BVBVOverlap(SCR* scr, object a, object b, object c, long f) {
    void* m1 = OBJ_MDFGet_C((OBJ*)b.m_handle, 0x13, 0);
    void* m2 = OBJ_MDFGet_C((OBJ*)c.m_handle, 0x13, 0);
    long r = ZDE_ZdeZdeOverlap_C((ZDE*)m1, (MDF*)m2);
    if (f) r = !r;
    return r;
}

long TrigTest_Dist(SCR* scr, object a, object b, object c, float d, long f) {
    float s = OBJ_SqrDist_C((OBJ*)b.m_handle, (OBJ*)c.m_handle);
    long r = s < d * d;
    if (f) r = !r;
    return r;
}

long TrigTest_HorzDist(SCR* scr, object a, object b, object c, float d, long f) {
    float d2 = d * d;
    float s = OBJ_SqrHorzDist_C((OBJ*)b.m_handle, (OBJ*)c.m_handle);
    long r = s < d2 * d2;
    if (f) r = !r;
    return r;
}

inline __attribute__((always_inline)) void UCopyV(vector& d, const vector& s) { d.x = s.x; d.y = s.y; d.z = s.z; }
inline __attribute__((always_inline)) vector UMulF(const vector& v, float k) { vector r; r.x = v.x * k; r.y = v.y * k; r.z = v.z * k; return r; }
inline __attribute__((always_inline)) void UDivSelf(vector& v, float k) { v.x = v.x / k; v.y = v.y / k; v.z = v.z / k; }
// NONMATCHING: 95.0% logic verified; the scaled-bank temp's default ctor is an out-of-line __ct__6vectorFv call (original fully inline)
long TrigTest_PivotInCamembert(SCR* scr, object a, object b, object c, float f1, float f2, float f3, float f4, long f) {
    long r;
    vector d;
    UCopyV(d, PosOfObjC(b));
    d -= PosOfObjC(c);
    float dot = MTH_VecDotProduct_C((MTH_tt_Vector3*)&d, (MTH_tt_Vector3*)&BankOfObjC(c));
    if (dot < f2 || dot > f3) {
        r = 0;
    } else {
        d -= UMulF(BankOfObjC(c), dot);
        float sq = MTH_VecSqrNorm_C((MTH_tt_Vector3*)&d);
        if (sq > f1 * f1) {
            r = 0;
        } else if (sq > 0.0f) {
            UDivSelf(d, MTH_FloatSqrt_C(sq));
            dot = MTH_VecDotProduct_C((MTH_tt_Vector3*)&d, (MTH_tt_Vector3*)&SightOfObjC(c));
            if (dot >= MTH_FloatCos_C(0.017453292f * (0.5f * f4))) r = 1;
            else r = 0;
        } else {
            r = 1;
        }
    }
    if (f) r = !r;
    return r;
}

long TTest_OBJ_CustomBits(SCR* scr, object o, ViD_tt_Stock_& stk) {
    long obj = STK(0x28);
    if (obj == 0) {
        DBG_Error_C("pas de gao1 ???");
    }
    long mask = STK(0);
    long bits = OBJ_CustomBitsGet_C((OBJ*)obj);
    long z;
    if ((bits & mask) != 0) {
        if (STK(0x10) != 0) z = 0;
        else z = 1;
    } else {
        z = STK(0x10) != 0;
    }
    return z;
}

long TTest_KindOfObjInBV(SCR* scr, object o, ViD_tt_Stock_& stk) {
    object arr[30];
    if (STK(0x2c) == 0) {
        STK(0x2c) = SCR_ObjMe_C();
    }
    long n = ZDE_ZdePosGetAllOverlaps_C((ZDE*)OBJ_MDFGet_C((OBJ*)STK(0x2c), 0x13, 0), (OBJ**)arr, 30, 2);
    long key = SCR_ModelKeyGet_C((SCR*)OBJ_MDFGet_C((OBJ*)STK(0x28), 0, 0));
    for (long i = 0; i < n; i++) {
        void* m = OBJ_MDFGet_C((OBJ*)((object*)arr)[i].m_handle, 0, 0);
        if (m) {
            if (SCR_ModelKeyGet_C((SCR*)m) == key) return 1;
        }
    }
    return 0;
}

long TTest_ObjIsOnScreen(SCR* scr, object o, ViD_tt_Stock_& stk) {
    long r = 0;
    MTH_tt_Vector3 v;
    if (OBJ_BVView3Dto2DRect_C((OBJ*)STK(0x28), 0, &v, &v)) r = 1;
    return r;
}

long TTest_CustomBitInBV(SCR* scr, object o, ViD_tt_Stock_& stk) {
    object arr[30];
    long n = ZDE_ZdePosGetAllOverlaps_C((ZDE*)OBJ_MDFGet_C((OBJ*)STK(0x28), 0x13, 0), (OBJ**)arr, 30, 2);
    for (long i = 0; i < n; i++) {
        if (OBJ_CustomBitsTest_C((OBJ*)((object*)arr)[i].m_handle, STK(0))) return 1;
    }
    return 0;
}

long TRIGGER_TTest_True(void* self, ViD_tt_Stock_& stk) { return TTest_True((SCR*)SCR_MdfMe_C(), ObjMe(), stk); }

long TRIGGER_TTest_False(void* self, ViD_tt_Stock_& stk) { return TTest_False((SCR*)SCR_MdfMe_C(), ObjMe(), stk); }

long TRIGGER_TTest_MainActor(void* self, ViD_tt_Stock_& stk) { return TTest_MainActor((SCR*)SCR_MdfMe_C(), ObjMe(), stk); }

long TRIGGER_TTest_ObjectActive(void* self, ViD_tt_Stock_& stk) { return TTest_ObjectActive((SCR*)SCR_MdfMe_C(), ObjMe(), stk); }

long TRIGGER_TTest_KeyPressed(void* self, ViD_tt_Stock_& stk) { return TTest_KeyPressed((SCR*)SCR_MdfMe_C(), ObjMe(), stk); }

long TRIGGER_TTest_JoyButtonPressed(void* self, ViD_tt_Stock_& stk) { return TTest_JoyButtonPressed((SCR*)SCR_MdfMe_C(), ObjMe(), stk); }

// keeps the vector operators this unit emits in the original (their former users now inline them)
static void U_EmitVectorOps(vector& a, const vector& b, float k) { a = b * k; a = b / k; a = vector(k, k, k); }
