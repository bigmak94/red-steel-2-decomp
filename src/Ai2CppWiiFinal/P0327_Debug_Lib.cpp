#include "ai2cpp/interfaces.h"

struct MDF;
struct VIS;

extern void* _Debug_Lib_vars;
void* SCR_go_GetUniverseInit();
void* SCR_go_GetGlobalLibVars(unsigned long idx);
void SCR_string2unichar_C(long* out, char* s, long n);
void SCR_strappend_s_C(long* buf, long n, char* s);
void SCR_strappend_i_C(long* buf, long n, long v);
char* SCR_unichar2string_C(long* buf);
unsigned short* SCR_string2wstring_C(char* s);
void STR_Display_W_C(unsigned short* s, MTH_tt_Vector3* pos, float scale);
void DBG_TraceString_C(SCR* scr, long id, char* str);
void DBG_TraceWString_C(SCR* scr, long id, unsigned short* str);
void DBG_TraceStringID_C(SCR* scr, long id, SCR_tt_StringID_& sid);
void DBG_TraceInt_C(SCR* scr, long id, long v);
void DBG_TraceFloat_C(SCR* scr, long id, float v);
void DBG_TraceVector_C(SCR* scr, long id, MTH_tt_Vector3* v);
void DBG_TraceMdf_C(SCR* scr, long id, MDF* m);
void DBG_TraceObj_C(SCR* scr, long id, OBJ* o);
void DBG_TraceKey_C(SCR* scr, long id, long k);
void DBG_TraceEOL_C(SCR* scr, long id);
void VIS_GeoEditStart_C(VIS* v);
void VIS_GeoCleanAll_C(VIS* v);
void VIS_GeoEditStop_C(VIS* v);
void VIS_GeoVertexAdd_C(VIS* v, MTH_tt_Vector3* p);
void VIS_GeoUVAdd_C(VIS* v, MTH_tt_Vector3* p);
long VIS_GeoElementAdd_C(VIS* v, long a, long b);
long VIS_GeoTriangleAdd_C(VIS* v, long a, long b, long c, long d);
void VIS_GeoTriangleSetUV_C(VIS* v, long a, long b, long c, long d, long e);

static const char lbl_1_rodata_AE10[] = "JackalSupport\000\000\000JackalTroop\000Jack"
"alHeavy\000JackalCommander\000JackalTa"
"nk\000\000\000\000\000\000JackalBossPayne\000Enforcer"
"Support\000EnforcerTroop\000\000\000Enforcer"
"Heavy\000\000\000EnforcerTank\000\000\000\000Enforcer"
"Commander\000\000\000EnforcerBoss\000\000\000\000Ninj"
"aSupport\000\000\000\000NinjaTroop\000\000NinjaHea"
"vy\000\000NinjaTank\000\000\000NinjaCommander\000\000"
"NinjaBoss\000\000\000Shinjiro\000\000\000\000JackalSu"
"pportYellow\000JackalSupportBlue\000\000\000"
"JackalSupportRed\000\000\000\000JackalTroopY"
"ellow\000\000\000JackalTroopBlue\000JackalTr"
"oopRed\000\000JackalCommanderYellow\000\000\000"
"JackalCommanderBlue\000JackalComman"
"derRed\000\000JackalTankYellow\000\000\000\000Jack"
"alTankBlue\000\000JackalTankRed\000\000\000Jack"
"alHeavyYellow\000\000\000JackalHeavyBlue\000"
"JackalHeavyRed\000\000EnforcerSupportG"
"reen\000\000\000\000EnforcerSupportBlue\000Enfo"
"rcerSupportRed\000\000EnforcerTroopGre"
"en\000\000EnforcerTroopBlue\000\000\000Enforcer"
"TroopRed\000\000\000\000EnforcerCommanderGre"
"en\000\000EnforcerCommanderBlue\000\000\000Enfo"
"rcerCommanderRed\000\000\000\000EnforcerTank"
"Green\000\000\000EnforcerTankBlue\000\000\000\000\000\000\000\000"
"EnforcerTankRed\000EnforcerHeavyGre"
"en\000\000EnforcerHeavyBlue\000\000\000Enforcer"
"HeavyRed\000\000\000\000NinjaSupportGreen\000\000\000"
"NinjaSupportBlue\000\000\000\000\000\000\000\000NinjaSup"
"portRed\000NinjaTroopGreen\000NinjaTro"
"opBlue\000\000NinjaTroopRed\000\000\000NinjaCom"
"manderGreen\000NinjaCommanderBlue\000\000"
"NinjaCommanderRed\000\000\000NinjaTankGre"
"en\000\000NinjaTankBlue\000\000\000NinjaTankRed"
"\000\000\000\000\000\000\000\000NinjaHeavyGreen\000NinjaHea"
"vyBlue\000\000NinjaHeavyRed\000\000\000Enforcer"
"BossLight\000\000\000\000\000\000\000Undefined (\000)\000";

#define UNIV() ((char*)SCR_go_GetUniverseInit())

void Debug_Start(SCR* scr, object o, long a, long b) {
    if (*(long*)(UNIV() + 0x14128) < 9) {
        *(long*)(UNIV() + 0x14128) += 1;
    }
    long n4 = *(long*)(UNIV() + 0x14128) * 4;
    *(long*)(UNIV() + n4 + 0x1412c) = a;
    long m4 = *(long*)(UNIV() + 0x14128) * 4;
    *(long*)(UNIV() + m4 + 0x14154) = b;
}

void Debug_Stop(SCR* scr, object o) {
    if (*(long*)(UNIV() + 0x14128) > 0) {
        *(long*)(UNIV() + 0x14128) -= 1;
    }
}

// NONMATCHING: 99.6% jump table label name, one case-4 mr vs addi
char* Debug_GetEnemyTypeName(SCR* scr, object o, long l) {
    long buf[12];
    const char* b = lbl_1_rodata_AE10;
    switch (l) {
    case 4: return (char*)(b + 0x0);
    case 5: return (char*)(b + 16);
    case 6: return (char*)(b + 28);
    case 7: return (char*)(b + 40);
    case 8: return (char*)(b + 56);
    case 9: return (char*)(b + 72);
    case 10: return (char*)(b + 88);
    case 11: return (char*)(b + 104);
    case 12: return (char*)(b + 120);
    case 13: return (char*)(b + 136);
    case 14: return (char*)(b + 152);
    case 15: return (char*)(b + 172);
    case 16: return (char*)(b + 188);
    case 17: return (char*)(b + 204);
    case 18: return (char*)(b + 216);
    case 19: return (char*)(b + 228);
    case 20: return (char*)(b + 240);
    case 21: return (char*)(b + 256);
    case 22: return (char*)(b + 268);
    case 24: return (char*)(b + 280);
    case 25: return (char*)(b + 300);
    case 26: return (char*)(b + 320);
    case 27: return (char*)(b + 340);
    case 28: return (char*)(b + 360);
    case 29: return (char*)(b + 376);
    case 30: return (char*)(b + 392);
    case 31: return (char*)(b + 416);
    case 32: return (char*)(b + 436);
    case 33: return (char*)(b + 456);
    case 34: return (char*)(b + 476);
    case 35: return (char*)(b + 492);
    case 36: return (char*)(b + 508);
    case 37: return (char*)(b + 528);
    case 38: return (char*)(b + 544);
    case 39: return (char*)(b + 560);
    case 40: return (char*)(b + 584);
    case 41: return (char*)(b + 604);
    case 42: return (char*)(b + 624);
    case 43: return (char*)(b + 644);
    case 44: return (char*)(b + 664);
    case 45: return (char*)(b + 684);
    case 46: return (char*)(b + 708);
    case 47: return (char*)(b + 732);
    case 48: return (char*)(b + 756);
    case 49: return (char*)(b + 776);
    case 50: return (char*)(b + 800);
    case 51: return (char*)(b + 816);
    case 52: return (char*)(b + 836);
    case 53: return (char*)(b + 856);
    case 54: return (char*)(b + 876);
    case 55: return (char*)(b + 896);
    case 56: return (char*)(b + 920);
    case 57: return (char*)(b + 936);
    case 58: return (char*)(b + 952);
    case 59: return (char*)(b + 968);
    case 60: return (char*)(b + 984);
    case 61: return (char*)(b + 1004);
    case 62: return (char*)(b + 1024);
    case 63: return (char*)(b + 1044);
    case 64: return (char*)(b + 1060);
    case 65: return (char*)(b + 1076);
    case 66: return (char*)(b + 1096);
    case 67: return (char*)(b + 1112);
    case 68: return (char*)(b + 1128);
    case 69: return (char*)(b + 1144);
    }
    SCR_string2unichar_C(buf, (char*)(b + 0x48c), 1);
    SCR_strappend_s_C(buf, 0xa, (char*)(b + 0x490));
    SCR_strappend_i_C(buf, 0xa, l);
    SCR_strappend_s_C(buf, 0xa, (char*)(b + 0x49c));
    return SCR_unichar2string_C(buf);
}

void Debug_TraceEnemyTypeName(SCR* scr, object o, long a, long b) {
    DBG_TraceString_C(scr, a, Debug_GetEnemyTypeName(scr, o, b));
}

void Debug_Print(SCR* scr, object o, char* s) {
    if (*(long*)((char*)_Debug_Lib_vars + 0x4c) >= 0x12) {
        long off = 4;
        for (long k = 0; k < 0x11; k++) {
            char* q = (char*)_Debug_Lib_vars + off;
            *(long*)q = *(long*)(q + 4);
            off += 4;
        }
        *(long*)((char*)_Debug_Lib_vars + *(long*)((char*)_Debug_Lib_vars + 0x4c) * 4) = (long)s;
    } else {
        *(long*)((char*)_Debug_Lib_vars + *(long*)((char*)_Debug_Lib_vars + 0x4c) * 4 + 4) = (long)s;
        *(long*)((char*)_Debug_Lib_vars + 0x4c) += 1;
    }
}

void Debug_Print_Init(SCR* scr, object o) {
    *(long*)((char*)_Debug_Lib_vars + 0x4c) = 0;
    for (long k = 0; k < 0x12; k++) {
        *(char**)((char*)_Debug_Lib_vars + k * 4 + 4) = "";
    }
}

void Debug_PrintDisplaySet(SCR* scr, object o, long v) {
    *(long*)_Debug_Lib_vars = v;
}

// NONMATCHING: 98.5% register allocation of the loop offset vs the global base
void Debug_Print_Update(SCR* scr, object o) {
    if (*(long*)_Debug_Lib_vars != 0) {
        long off;
        long i = 0;
        off = 0;
        for (; i < *(long*)((char*)_Debug_Lib_vars + 0x4c); i++, off += 4) {
            MTH_tt_Vector3 v;
            v.x = 0.05f;
            v.y = 0.05f * (float)i + 0.05f;
            v.z = 0.0f;
            STR_Display_W_C(SCR_string2wstring_C(*(char**)((char*)_Debug_Lib_vars + off + 4)), &v, 0.0f);
        }
    }
}

void Debug_SetOutputNum(SCR* scr, object o, long v) {
    Debug_Stop(scr, o);
    Debug_Start(scr, o, v, 0x00ffffff);
}

void Debug_RestoreOutputNum(SCR* scr, object o) {}

void Debug_TraceString(SCR* scr, object o, char* str) {
    long n4 = *(long*)(UNIV() + 0x14128) * 4;
    DBG_TraceString_C(scr, *(long*)(UNIV() + n4 + 0x1412c), str);
    Debug_Print(scr, o, str);
}

void Debug_TraceWString(SCR* scr, object o, unsigned short* str) {
    long n4 = *(long*)(UNIV() + 0x14128) * 4;
    DBG_TraceWString_C(scr, *(long*)(UNIV() + n4 + 0x1412c), str);
}

void Debug_TraceStringID(SCR* scr, object o, SCR_tt_StringID_ id) {
    long n4 = *(long*)(UNIV() + 0x14128) * 4;
    long k = *(long*)(UNIV() + n4 + 0x1412c);
    DBG_TraceStringID_C(scr, k, id);
}

void Debug_TraceInt(SCR* scr, object o, long v) {
    long n4 = *(long*)(UNIV() + 0x14128) * 4;
    DBG_TraceInt_C(scr, *(long*)(UNIV() + n4 + 0x1412c), v);
}

void Debug_TraceFloat(SCR* scr, object o, float v) {
    long n4 = *(long*)(UNIV() + 0x14128) * 4;
    DBG_TraceFloat_C(scr, *(long*)(UNIV() + n4 + 0x1412c), v);
}

void Debug_TraceVector(SCR* scr, object o, vector v) {
    long n4 = *(long*)(UNIV() + 0x14128) * 4;
    long id = *(long*)(UNIV() + n4 + 0x1412c);
    DBG_TraceVector_C(scr, id, &v);
}

void Debug_TraceMdf(SCR* scr, object o, MDF* m) {
    long n4 = *(long*)(UNIV() + 0x14128) * 4;
    DBG_TraceMdf_C(scr, *(long*)(UNIV() + n4 + 0x1412c), m);
}

void Debug_TraceObj(SCR* scr, object o, object x) {
    long n4 = *(long*)(UNIV() + 0x14128) * 4;
    DBG_TraceObj_C(scr, *(long*)(UNIV() + n4 + 0x1412c), (OBJ*)x.m_handle);
}

void Debug_TraceKey(SCR* scr, object o, unsigned long k) {
    long n4 = *(long*)(UNIV() + 0x14128) * 4;
    DBG_TraceKey_C(scr, *(long*)(UNIV() + n4 + 0x1412c), k);
}

void Debug_TraceEOL(SCR* scr, object o) {
    long n4 = *(long*)(UNIV() + 0x14128) * 4;
    DBG_TraceEOL_C(scr, *(long*)(UNIV() + n4 + 0x1412c));
}

void Debug_Assert(SCR* scr, object o, long c, char* s) {
    if (c == 0) {
        DBG_TraceString_C(scr, 0, s);
        DBG_TraceEOL_C(scr, 0);
    }
}

void Debug_Error(SCR* scr, object o, char* s) {
    DBG_TraceString_C(scr, 0, s);
    DBG_TraceEOL_C(scr, 0);
}

// NONMATCHING: 80% original passes the previous call result (r3) as the VIS arg across vector ctors
void Debug_RenderGrid(SCR* scr, object o) {
    VIS* v = (VIS*)scr;
    VIS_GeoEditStart_C(v);
    VIS_GeoCleanAll_C(v);
    { vector t(-1.0f, -1.0f, 0.0f); VIS_GeoVertexAdd_C(v, &t); }
    { vector t(-1.0f, 1.0f, 0.0f); VIS_GeoVertexAdd_C(v, &t); }
    { vector t(1.0f, 1.0f, 0.0f); VIS_GeoVertexAdd_C(v, &t); }
    { vector t(1.0f, -1.0f, 0.0f); VIS_GeoVertexAdd_C(v, &t); }
    { vector t(0.0f, 0.0f, 0.0f); VIS_GeoUVAdd_C(v, &t); }
    { vector t(0.0f, 1.0f, 0.0f); VIS_GeoUVAdd_C(v, &t); }
    { vector t(1.0f, 1.0f, 0.0f); VIS_GeoUVAdd_C(v, &t); }
    { vector t(1.0f, 0.0f, 0.0f); VIS_GeoUVAdd_C(v, &t); }
    long e = VIS_GeoElementAdd_C(v, 2, 0);
    long t = VIS_GeoTriangleAdd_C(v, e, 0, 2, 1);
    VIS_GeoTriangleSetUV_C(v, e, t, 0, 2, 1);
    t = VIS_GeoTriangleAdd_C(v, e, 0, 3, 2);
    VIS_GeoTriangleSetUV_C(v, e, t, 0, 3, 2);
    VIS_GeoEditStop_C(v);
}

void Debug_Lib_StaticInit() {}

void Debug_Lib_Init() {
    _Debug_Lib_vars = SCR_go_GetGlobalLibVars(0x4d311320);
}
