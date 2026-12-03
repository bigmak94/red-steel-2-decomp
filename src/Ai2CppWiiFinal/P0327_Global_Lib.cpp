#include "ai2cpp/interfaces.h"

struct MDF;

void* SCR_go_GetUniverseInit();
void DBG_TraceString_C(SCR* scr, long id, char* str);
void DBG_TraceInt_C(SCR* scr, long id, long v);
void DBG_TraceEOL_C(SCR* scr, long id);
OBJ* OBJ_Duplicate_C(OBJ* o);
long OBJ_WorldKeyGet_C(OBJ* o);
void OBJ_WorldAssign_C(OBJ* o, long key);
OBJ* MDF_OwnerGet_C(MDF* m);
void WOR_Reinit_C();
void WOR_PauseApply_C(long a, long b);
void WOR_UnPauseApply_C(long a, long b);
float TIME_Get_C();
void K3D_SplashTexture_Display_C(char* name, long id, float f);
void K3D_SplashTexture_Hide_C();

#define UNIV() ((char*)SCR_go_GetUniverseInit())

long Global_GameIsStarted(SCR* scr, object o) {
    if (*(long*)(UNIV() + 0x13c7c) != 0) {
        return *(long*)(UNIV() + 0x13ebc);
    }
    return 1;
}

void Global_ResetCheckstock(SCR* scr, object o, long* p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
}

static char lbl_1_rodata_B2C8[] = "[Loading] Can't Find Spawner, Duplicated objects attached to RS2_Base !!\n";

// NONMATCHING: 99% one extra register move in the world-lookup branch
long Global_GetCurrentGlobalWorld(SCR* scr, object o) {
    long r;
    if (*(long*)(UNIV() + 0x13e68) != 0) {
        r = OBJ_WorldKeyGet_C(MDF_OwnerGet_C((MDF*)*(long*)(UNIV() + 0x13e68)));
    } else {
        r = 0x1000005d;
        DBG_TraceString_C(scr, 5, "[Loading] Can't Find Spawner, Duplicated objects attached to RS2_Base !!\n");
    }
    return r;
}

// NONMATCHING: 94% compare-tree shape differs (original is a different binary-search layout)
long Global_IsWorldInFix(SCR* scr, object o, long w) {
    switch (w) {
    case 0x10000120:
    case 0x0b3016bf:
    case 0xbb30014d:
    case 0xa9300193:
    case 0x1000005d:
    case 0x36310f44:
    case 0x1000014b:
    case 0x4d31182e:
        return 1;
    }
    return 0;
}

struct ObjH : object {
    ObjH(void* p) { m_handle = p; }
};

object Global_DuplicateInMyWorld(SCR* scr, object a, object b, object c) {
    OBJ* d = OBJ_Duplicate_C((OBJ*)b.m_handle);
    object r = ObjH(d);
    OBJ_WorldAssign_C(d, OBJ_WorldKeyGet_C((OBJ*)c.m_handle));
    return r;
}

// NONMATCHING: 82% register order of the duplicated handle vs the world argument copy
object Global_DuplicateInGlobal(SCR* scr, object a, object b) {
    OBJ* d = OBJ_Duplicate_C((OBJ*)b.m_handle);
    object r = ObjH(d);
    OBJ_WorldAssign_C(d, Global_GetCurrentGlobalWorld(scr, a));
    return r;
}

// NONMATCHING: 95.6% handle reload order before the GetCurrentGlobalWorld call
object Global_DuplicateInMostSwitableWorld(SCR* scr, object a, object b) {
    object r = ObjH(OBJ_Duplicate_C((OBJ*)b.m_handle));
    long k = OBJ_WorldKeyGet_C((OBJ*)b.m_handle);
    long hit;
    switch (k) {
    case 0x10000120:
    case 0x0b3016bf:
    case 0xbb30014d:
    case 0xa9300193:
    case 0x1000005d:
    case 0x36310f44:
    case 0x1000014b:
    case 0x4d31182e:
        hit = 1;
        break;
    default:
        hit = 0;
        break;
    }
    if (hit) {
        OBJ_WorldAssign_C((OBJ*)r.m_handle, Global_GetCurrentGlobalWorld(scr, a));
    }
    return r;
}

void Global_LaunchLoadingWiideo(SCR* scr, object o) {
    *(long*)(UNIV() + 0x13cd8) = 1;
    *(long*)(UNIV() + 0x13cd0) = 0;
}

long Global_HasLoadingVideo(SCR* scr, object o, long v) {
    switch (v) {
    case 0x3330d5a7:
    case 0x3031b2d4:
    case 0x4130415d:
    case 0x3f3068e6:
    case 0x47301c49:
    case 0x3d3049b4:
        return 1;
    case 0x4d311833:
        if (*(long*)(UNIV() + 0x13d24) != 0) {
            *(long*)(UNIV() + 0x13d24) = 0;
            return 1;
        }
        break;
    }
    return 0;
}

// NONMATCHING: 99.6% tip id switch (zero-valued cases placed first; last compare-tree pivot differs)
void Global_TipDisplayNow(SCR* scr, object o, long v) {
    if (*(long*)(UNIV() + 0x13cf0) == -1) {
        long t = 0;
        switch (v) {
        case 0x3031b2d4:
        case 0x3f3068eb:
            t = 0;
            break;
        case 0x2d30299f:
            t = 1;
            break;
        case 0x5a3026a1:
            t = 2;
            break;
        case 0x2a312157:
        case 0x2a312159:
        case 0x41303e7d:
        case 0x42301b92:
            t = 3;
            break;
        case 0x43302e29:
        case 0x46302721:
            t = 5;
            break;
        case 0x4130415d:
        case 0x4a301681:
            t = 6;
            break;
        case 0x41303ff7:
        case 0x7f30056c:
            t = 7;
            break;
        case 0x47301c49:
        case 0x49302e1f:
            t = 8;
            break;
        case 0x3d3049b4:
        case 0x3f3068e6:
        case 0x3f3068ea:
        case 0x3f3068ec:
            t = 12;
            break;
        }
        DBG_TraceString_C(scr, 9, "[K3D_SplashTexture_Display] Tips #");
        DBG_TraceInt_C(scr, 9, t);
        DBG_TraceEOL_C(scr, 9);
        K3D_SplashTexture_Display_C("Tips", t, -1.0f);
        *(long*)(UNIV() + 0x13cf0) = t;
    }
}

// NONMATCHING: 79% branch layout of the two tip-id trees (r31 dependent cases are semantically exact)
long Global_TipDisplay(SCR* scr, object o, long a, long b, long c) {
    long t = 0;
    int found = 0;
    if (*(long*)(UNIV() + 0x13cf0) != -1) {
        return 1;
    }
    if (a == -1) {
        *(long*)(UNIV() + 0x13cd8) = 1;
        *(long*)(UNIV() + 0x13cd0) = 0;
        return 0;
    }
    if (b == -1) {
        switch (a) {
        case 0x2a312157:
        case 0x2a312159:
        case 0x41303e7d:
        case 0x42301b92:
            t = 3; found = 1; break;
        case 0x2d30299f:
            t = 1; found = 1; break;
        case 0x3031b2d4:
        case 0x3330d5a7:
            t = 0; found = 1; break;
        case 0x3d3049b4:
        case 0x3f3068e6:
        case 0x3f3068ea:
        case 0x3f3068ec:
            t = 12; found = 1; break;
        case 0x41303ff7:
        case 0x7f30056c:
            t = 7; found = 1; break;
        case 0x4130415d:
        case 0x4a301681:
            t = 6; found = 1; break;
        case 0x43302e29:
        case 0x46302721:
            t = 5; found = 1; break;
        case 0x47301c49:
        case 0x49302e1f:
            t = 8; found = 1; break;
        case 0x5a3026a1:
            t = 2; found = 1; break;
        }
    } else {
        switch (a) {
        case 0x2a312157:
        case 0x2a312159:
        case 0x42301b92:
            t = (b == 0x5a3026a1) ? 9 : ((b == 0x43302e29) ? 11 : 7);
            found = 1;
            break;
        case 0x3f3068e6:
        case 0x3f3068ea:
        case 0x3f3068ec:
            t = (b == 0x41303e7d) ? 9 : ((b == 0x46302721) ? 11 : 7);
            found = 1;
            break;
        case 0x2d30299f:
        case 0x3031b2d4:
        case 0x3330d5a7:
        case 0x4130415d:
            t = 0; found = 1; break;
        case 0x3d3049b4:
        case 0x49302e1f:
        case 0x4a301681:
            t = 10; found = 1; break;
        case 0x41303e7d:
            t = 2; found = 1; break;
        case 0x41303ff7:
            t = 12; found = 1; break;
        case 0x43302e29:
        case 0x46302721:
            t = 4; found = 1; break;
        case 0x47301c49:
            t = 11; found = 1; break;
        case 0x5a3026a1:
            t = 6; found = 1; break;
        case 0x7f30056c:
            t = 8; found = 1; break;
        }
    }
    if (!found) {
        *(long*)(UNIV() + 0x13cd8) = 1;
        *(long*)(UNIV() + 0x13cd0) = 0;
        return 0;
    }
    DBG_TraceString_C(scr, 9, "[K3D_SplashTexture_Display] Tips #");
    DBG_TraceInt_C(scr, 9, t);
    DBG_TraceEOL_C(scr, 9);
    K3D_SplashTexture_Display_C("Tips", t, -1.0f);
    *(long*)(UNIV() + 0x13cf0) = t;
    *(long*)(UNIV() + 0x13cf4) = (long)TIME_Get_C();
    return 1;
}

// NONMATCHING: 96% the original shares one return block for the early returns
static char lbl_1_rodata_B348[] = "[K3D_SplashTexture_Hide] Tips #";

long Global_TipHide(SCR* scr, object o) {
    if (*(long*)(UNIV() + 0x13cf0) == -1) {
        goto RET1;
    }
    if (*(long*)(UNIV() + 0x13cf4) != -1) {
        float dt = TIME_Get_C() - (float)*(long*)(UNIV() + 0x13cf4);
        if (dt < 5.0f) {
            return 0;
        }
    }
    DBG_TraceString_C(scr, 9, lbl_1_rodata_B348);
    DBG_TraceInt_C(scr, 9, *(long*)(UNIV() + 0x13cf0));
    DBG_TraceEOL_C(scr, 9);
    K3D_SplashTexture_Hide_C();
    *(long*)(UNIV() + 0x13cf0) = -1;
    *(long*)(UNIV() + 0x13cf4) = -1;
    {
        long rv = 1;
        return rv;
    }
RET1:
    return 1;
}

void Global_Restart(SCR* scr, object o, long v) {
    *(long*)(UNIV() + 0x13c74) = v;
    *(long*)(UNIV() + 0x13d14) = 1;
    *(long*)(UNIV() + 0x13c84) = (v == 0);
    WOR_Reinit_C();
}

void Global_Pause(SCR* scr, object o, long a, long b) {
    if ((unsigned long)a <= 1) {
        *(long*)(UNIV() + a * 4 + 0x13d5c) = 1;
        WOR_PauseApply_C(a, b);
    }
}

void Global_UnPause(SCR* scr, object o, long a, long b) {
    if ((unsigned long)a <= 1) {
        *(long*)(UNIV() + a * 4 + 0x13d5c) = 0;
        WOR_UnPauseApply_C(a, b);
    }
}

long Global_IsPaused(SCR* scr, object o, long a) {
    if ((unsigned long)a <= 1) {
        return *(long*)(UNIV() + a * 4 + 0x13d5c);
    }
    return 0;
}

long Global_IsLoadingCheckPoint(SCR* scr, object o) {
    return *(long*)(UNIV() + 0x13c84);
}

long Global_IsTransitingMaps(SCR* scr, object o) {
    return *(long*)(UNIV() + 0x13c88);
}

void Global_SetIsTransitingMaps(SCR* scr, object o, long v) {
    *(long*)(UNIV() + 0x13c88) = v;
}
