#include "ai2cpp/scr2cpp.h"

struct VIF;
struct GRI;
long OBJ_MDFGet_C(OBJ* o, long a, long b);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
long GRID_GetBestGrid_C(MTH_tt_Vector3* v);
void GRID_StartPosGet_C(GRI* g, MTH_tt_Vector3* v);
long GRID_WidthGet_C(GRI* g);
long GRID_LengthGet_C(GRI* g);
long GRID_CapaGet_C(MTH_tt_Vector3* v);
long VIF_Visual_InstanceNumberGet_C(VIF* v, long i);
void VIF_Del_C(VIF* v, long a, long b);
void VIF_Clean_C(VIF* v, long i);
long VIF_AddMatrix_C(VIF* v, long n, MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c);
K3D_material* VIF_Visual_MaterialGet_C(VIF* v, long i);
long MAT_KeyGet_C(K3D_material* m);
long MATANIM_CreateGlobalAnim_C(long a, long b);
void MATANIM_SetInt_C(long a, long b, long c, long d);
void* SCR_go_GetUniverseInit();
void* LOA_pt_KeySearchRealAddress(unsigned long a, unsigned long b);

object lbl_1_bss_BF8;  // constructed by this unit's static initializer (fn_1_1F41F0)
#define lbl_1_bss_BF8 (*(void**)&lbl_1_bss_BF8)

class RS2_AIGrid_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    long m_aiGridInit14;   // 0x14
    RS2_AIGrid_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_AIGrid_libs();
    void AIGrid_Clean();
    long AIGrid_FirstInit(ViD_tt_Stock_&);
    long AIGrid_Functions_Init(SCR*);
    static void AIGrid_Functions_StaticInit();
    void AIGrid_UpdateBlend();
    void AIGrid_Update();
    void Grid_ResetCache();
    static long TRIGGER_AIGrid_FirstInit(void*, ViD_tt_Stock_&);
};

// Grid_ResetCache__15RS2_AIGrid_libsFv
// NONMATCHING: 98.8% register allocation of the loop counters differs
void RS2_AIGrid_libs::Grid_ResetCache() {
    SCR2CPP_Context ctx(m_scr);
    for (long i = 0; i < 100; i++) {
        for (long j = 0; j < 100; j++) {
            long o = j * 8 + i * 0x320;
            *(long*)((char*)m_initVars + 0x134 + o) = -1;
            *(long*)((char*)m_initVars + 0x138 + o) = 0;
        }
    }
}

// AIGrid_FirstInit__15RS2_AIGrid_libsFR13ViD_tt_Stock_
long RS2_AIGrid_libs::AIGrid_FirstInit(ViD_tt_Stock_& stk) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 0xc) = 0;
    *(long*)((char*)m_initVars + 0x10) = 1;
    *(long*)((char*)m_initVars + 0x14) = 2;
    *(long*)((char*)m_initVars + 0x18) = 2;
    *(long*)((char*)m_initVars + 0x1c) = 2;
    *(long*)((char*)m_initVars + 0x20) = 2;
    *(long*)((char*)m_initVars + 0x24) = 2;
    *(long*)((char*)m_initVars + 0x28) = 2;
    *(long*)((char*)m_initVars + 0x2c) = 3;
    *(long*)((char*)m_initVars + 0x30) = 4;
    *(long*)((char*)m_initVars + 0x34) = 4;
    *(long*)((char*)m_initVars + 0x5c) = 5;
    *(long*)((char*)m_initVars + 0x60) = 5;
    *(long*)((char*)m_initVars + 0x64) = 5;
    *(long*)((char*)m_initVars + 0x68) = 5;
    *(long*)((char*)m_initVars + 0x6c) = 5;
    *(long*)((char*)m_initVars + 0x70) = 5;
    *(long*)((char*)m_initVars + 0x8c) = 6;
    *(long*)((char*)m_initVars + 0x90) = 6;
    *(long*)((char*)m_initVars + 0x94) = 6;
    *(long*)((char*)m_initVars + 0xd4) = 7;
    Grid_ResetCache();
    return 0;
}

// AIGrid_UpdateBlend__15RS2_AIGrid_libsFv
void RS2_AIGrid_libs::AIGrid_UpdateBlend() {
    SCR2CPP_Context ctx(m_scr);
    if (*(long*)((char*)m_initVars + 0x128) == *(long*)((char*)SCR_go_GetUniverseInit() + 0x14180)) {
        return;
    }
    *(long*)((char*)m_initVars + 0x128) = *(long*)((char*)SCR_go_GetUniverseInit() + 0x14180);
    for (long i = 0; i < 10; i++) {
        long anim = MATANIM_CreateGlobalAnim_C(MAT_KeyGet_C(VIF_Visual_MaterialGet_C(*(VIF**)((char*)m_initVars + 0x8), i)), 0);
        MATANIM_SetInt_C(anim, 0, 0x10000001, *(long*)((char*)m_initVars + 0x128) == 1);
        MATANIM_SetInt_C(anim, 1, 0x10000001, *(long*)((char*)m_initVars + 0x128) == 0);
    }
}

// AIGrid_Update__15RS2_AIGrid_libsFv
// NONMATCHING: 99.7% vector constructor stack order and one add operand order differ
void RS2_AIGrid_libs::AIGrid_Update() {
    SCR2CPP_Context ctx(m_scr);
    vector v38;
    vector pos;
    vector start;
    OBJ_PosGet_C((OBJ*)lbl_1_bss_BF8, &pos);
    *(long*)((char*)m_initVars + 4) = GRID_GetBestGrid_C(&pos);
    if (*(long*)((char*)m_initVars + 8) == 0) {
        *(long*)((char*)m_initVars + 8) = OBJ_MDFGet_C(m_obj, 0x2a, 0);
    }
    if (*(long*)((char*)m_initVars + 8) == 0 || *(long*)((char*)m_initVars + 4) == 0) {
        return;
    }
    GRID_StartPosGet_C((GRI*)*(long*)((char*)m_initVars + 4), &start);
    *(vector*)((char*)m_initVars + 0x10c) = start;
    *(long*)((char*)m_initVars + 0x12c) = GRID_WidthGet_C((GRI*)*(long*)((char*)m_initVars + 4));
    *(long*)((char*)m_initVars + 0x130) = GRID_LengthGet_C((GRI*)*(long*)((char*)m_initVars + 4));
    OBJ_PosSet_C(m_obj, (MTH_tt_Vector3*)((char*)m_initVars + 0x10c));
    for (long i = 0; i < *(long*)((char*)m_initVars + 0x12c); i++) {
        for (long j = 0; j < *(long*)((char*)m_initVars + 0x130); j++) {
            v38 = *(vector*)((char*)m_initVars + 0x10c);
            v38.x = v38.x + (0.5f + (float)i);
            v38.y = v38.y + (0.5f + (float)j);
            long capa = GRID_CapaGet_C(&v38);
            v38.x = v38.x - ((vector*)((char*)m_initVars + 0x10c))->x;
            v38.y = v38.y - ((vector*)((char*)m_initVars + 0x10c))->y;
            v38.z = v38.z - ((vector*)((char*)m_initVars + 0x10c))->z;
            v38.x = v38.x + *(float*)((char*)m_initVars + 0x118);
            v38.y = v38.y + *(float*)((char*)m_initVars + 0x11c);
            v38.z = v38.z + *(float*)((char*)m_initVars + 0x120);
            long n = *(long*)((char*)m_initVars + capa * 4 + 0xc);
            if (n > 10) {
                n = 10;
            }
            if (i < 100 && j < 100) {
                if (n != *(long*)((char*)m_initVars + i * 0x320 + j * 8 + 0x134)) {
                    VIF_Del_C(*(VIF**)((char*)m_initVars + 8), *(long*)((char*)m_initVars + i * 0x320 + j * 8 + 0x134), *(long*)((char*)m_initVars + i * 0x320 + j * 8 + 0x138));
                    vector v8(0.0f, 0.0f, 1.0f);
                    vector v14(0.0f, 1.0f, 0.0f);
                    *(long*)((char*)m_initVars + i * 0x320 + j * 8 + 0x138) = VIF_AddMatrix_C(*(VIF**)((char*)m_initVars + 8), n, &v38, &v14, &v8);
                    *(long*)((char*)m_initVars + i * 0x320 + j * 8 + 0x134) = n;
                }
            }
        }
    }
    AIGrid_UpdateBlend();
}

// AIGrid_Clean__15RS2_AIGrid_libsFv
void RS2_AIGrid_libs::AIGrid_Clean() {
    SCR2CPP_Context ctx(m_scr);
    *(long*)((char*)m_initVars + 8) = OBJ_MDFGet_C(m_obj, 0x2a, 0);
    if (*(long*)((char*)m_initVars + 8) != 0) {
        for (long i = 0; i < 10; i++) {
            for (long j = 0; j < VIF_Visual_InstanceNumberGet_C(*(VIF**)((char*)m_initVars + 8), i); j++) {
                VIF_Del_C(*(VIF**)((char*)m_initVars + 8), i, j);
            }
        }
        VIF_Clean_C(*(VIF**)((char*)m_initVars + 8), -1);
    }
    Grid_ResetCache();
}

long RS2_AIGrid_libs::TRIGGER_AIGrid_FirstInit(void* self, ViD_tt_Stock_& stk) {
    return ((RS2_AIGrid_libs*)self)->AIGrid_FirstInit(stk);
}

#pragma dont_inline on
// AIGrid_Functions_StaticInit__15RS2_AIGrid_libsFv
void RS2_AIGrid_libs::AIGrid_Functions_StaticInit() {
    lbl_1_bss_BF8 = LOA_pt_KeySearchRealAddress(0x830030c, 0);
}
#pragma dont_inline off

#pragma dont_inline on
// AIGrid_Functions_Init__15RS2_AIGrid_libsFP3SCR
long RS2_AIGrid_libs::AIGrid_Functions_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

// __ct__15RS2_AIGrid_libsFP3SCR
RS2_AIGrid_libs::RS2_AIGrid_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_aiGridInit14 = AIGrid_Functions_Init(scr);
}

// __dt__15RS2_AIGrid_libsFv
RS2_AIGrid_libs::~RS2_AIGrid_libs() {}

void RS2_AIGrid_libs::StaticInit() { AIGrid_Functions_StaticInit(); }

void RS2_AIGrid_libs::Init(SCR* scr) {
    m_aiGridInit14 = AIGrid_Functions_Init(scr);
}
