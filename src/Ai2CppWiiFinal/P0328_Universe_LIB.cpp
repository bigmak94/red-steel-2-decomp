#include "ai2cpp/scr2cpp.h"

void* SCR_go_GetUniverseInit();
long Global_IsSaveEnabled(SCR* scr, object o);
long Global_IsInChallenge(SCR* scr, object o);
float MTH_FloatRound_C(float v, float step);
long MTH_IntMax_C(long a, long b);
void DBG_TraceColorSet_C(long c);
void DBG_TraceString_C(SCR* scr, long a, char* s);
void DBG_TraceEOL_C(SCR* scr, long a);
void DBG_Error_C(char* s);
struct MDF;
OBJ* MDF_OwnerGet_C(MDF* m);
long OBJ_KeyGet_C(OBJ* obj);
#define UNIV_L(off) (*(long*)((char*)SCR_go_GetUniverseInit() + (off)))
#define UNIV_P(off) (*(void**)((char*)SCR_go_GetUniverseInit() + (off)))
#define UP(off) ((char*)SCR_go_GetUniverseInit() + (off))
long Universe_ChapterRewardCompute(SCR* scr, object o, long v);
long Universe_ChapterScoreCompute(SCR* scr, object o, long v);
void Univers_CleanAllMapsCheckpointsAndMessages(SCR* scr, object o);


long Universe_IsMenuMap(SCR* scr, object o) {
    return UNIV_L(0x13c5c) == 0x4d311833;
}

void Universe_PlayVideo(SCR* scr, object o, long a, long b) {
    UNIV_L(0x13cd8) = a;
    UNIV_L(0x13cd0) = b;
}

void Universe_AskForSave(SCR* scr, const object o, long v) {
    UNIV_L(0x13c94) = v;
    if (Global_IsSaveEnabled(scr, o)) {
        if (!Global_IsInChallenge(scr, o)) {
            UNIV_L(0x13cb4) = (v == 0);
            UNIV_L(0x13c90) = v;
        }
    }
}

void Universe_AskForMapSave(SCR* scr, object o) {
    UNIV_L(0x13cb8) = 1;
}

float Universe_ChapterBonusLifeCompute(SCR* scr, object o) {
    float x;
    switch (UNIV_L(0x1391c)) {
    case 1: x = 13.0f; break;
    case 2: x = 8.0f; break;
    case 3: x = 34.0f; break;
    case 4: x = 18.0f; break;
    case 5: x = 26.0f; break;
    case 6: x = 7.0f; break;
    case 7: x = 5.0f; break;
    }
    return 1.0f + 0.5f / (2.0f * (1.0f / (0.1f * x + 1.0f) * (float)UNIV_L(0x1392c)) + 1.0f);
}

long Universe_ChapterLifeRankCompute(SCR* scr, object o) {
    float f = Universe_ChapterBonusLifeCompute(scr, o);
    if (f >= 1.4f) return 1;
    if (f >= 1.2f) return 2;
    return 3;
}

float Universe_ChapterBonusDifficultyCompute(SCR* scr, object o) {
    long d = *(long*)((char*)SCR_go_GetUniverseInit() + 0x30);
    switch (d) {
    case 1: return 1.0f;
    case 2: return 1.3f;
    case 3: return 1.5f;
    }
}

long Universe_ChapterScoreCompute(SCR* scr, object o, long v) {
    float d = Universe_ChapterBonusDifficultyCompute(scr, o);
    float life = Universe_ChapterBonusLifeCompute(scr, o);
    float x = ((float)v * (life + d)) / 2.0f;

    float r = MTH_FloatRound_C(x, 100.0f);
    return MTH_IntMax_C((long)r, 0);
}

long Universe_ChapterRewardCompute(SCR* scr, object o, long v) {
    long score = Universe_ChapterScoreCompute(scr, o, v);
    if (score > *(long*)((char*)SCR_go_GetUniverseInit() + UNIV_L(0x1391c) * 4 + 0x10)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + UNIV_L(0x1391c) * 4 + 0x10) = score;
    }
    long reward = 0;
    long level = 0;
#define RW_SET(r, l) { reward = (r); level = (l); UNIV_L(0x13924) = (l); }
    switch (UNIV_L(0x1391c)) {
    case 1:
        if (score >= 240000) RW_SET(20000, 3)
        else if (score >= 140000) RW_SET(10000, 2)
        else if (score >= 90000) RW_SET(5000, 1)
        else RW_SET(0, 0)
        break;
    case 2:
        if (score >= 140000) RW_SET(10000, 3)
        else if (score >= 90000) RW_SET(5000, 2)
        else if (score >= 50000) RW_SET(2500, 1)
        else RW_SET(0, 0)
        break;
    case 3:
        if (score >= 600000) RW_SET(40000, 3)
        else if (score >= 440000) RW_SET(20000, 2)
        else if (score >= 300000) RW_SET(10000, 1)
        else RW_SET(0, 0)
        break;
    case 4:
        if (score >= 500000) RW_SET(30000, 3)
        else if (score >= 360000) RW_SET(15000, 2)
        else if (score >= 240000) RW_SET(7500, 1)
        else RW_SET(0, 0)
        break;
    case 5:
        if (score >= 670000) RW_SET(50000, 3)
        else if (score >= 450000) RW_SET(25000, 2)
        else if (score >= 280000) RW_SET(12500, 1)
        else RW_SET(0, 0)
        break;
    case 6:
        if (score >= 150000) RW_SET(20000, 3)
        else if (score >= 100000) RW_SET(10000, 2)
        else if (score >= 70000) RW_SET(5000, 1)
        else RW_SET(0, 0)
        break;
    case 7:
        if (score >= 60000) RW_SET(20000, 3)
        else if (score >= 40000) RW_SET(10000, 2)
        else if (score >= 25000) RW_SET(5000, 1)
        else RW_SET(0, 0)
        break;
    default:
        DBG_Error_C("[Universe_ChapterLaunch] This is not a valid ChapterId!");
        break;
    }
#undef RW_SET
    UNIV_L(0x13928) = reward;
    return reward + UNIV_L(0xea74);
}

void Universe_ReinitCheckPointInfos(SCR* scr, object o) {
    long i = 0;
    while (i < UNIV_L(0x9c78)) {
        ((long*)SCR_go_GetUniverseInit())[i + 0x271f] = 0;
        i++;
    }
    UNIV_L(0x9c78) = 0;
    i = 0;
    while (i < UNIV_L(0xa100)) {
        ((long*)SCR_go_GetUniverseInit())[i + 0x2842] = 0;
        i++;
    }
    UNIV_L(0xa100) = 0;
    i = 0;
    while (i < UNIV_L(0xe8b4)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xe2b4) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xe2b8) = 0;
        ((long*)SCR_go_GetUniverseInit())[i + 0x39ad] = 0;
        i++;
    }
    UNIV_L(0xe8b4) = 0;
}

void Univers_CleanAllMapsCheckpointsAndMessages(SCR* scr, object o) {
    long i = 0;
    while (i < UNIV_L(0x9c78)) {
        ((long*)SCR_go_GetUniverseInit())[i + 0x271f] = 0;
        i++;
    }
    UNIV_L(0x9c78) = 0;
    i = 0;
    while (i < UNIV_L(0x9f7c)) {
        ((long*)SCR_go_GetUniverseInit())[i + 0x27e0] = 0;
        i++;
    }
    UNIV_L(0x9f7c) = 0;
    i = 0;
    while (i < UNIV_L(0xa100)) {
        ((long*)SCR_go_GetUniverseInit())[i + 0x2842] = 0;
        i++;
    }
    UNIV_L(0xa100) = 0;
    UNIV_L(0xa104) = 0;
    i = 0;
    while (i < UNIV_L(0xb908)) {
        ((long*)SCR_go_GetUniverseInit())[i + 0x2e44] = 0;
        i++;
    }
    UNIV_L(0xb908) = 0;
    UNIV_L(0xb90c) = 0;
    i = 0;
    while (i < UNIV_L(0xe2b0)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xdcb0) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xdcb4) = 0;
        ((long*)SCR_go_GetUniverseInit())[i + 0x382c] = 0;
        i++;
    }
    UNIV_L(0xe2b0) = 0;
    i = 0;
    while (i < UNIV_L(0xe8b4)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xe2b4) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xe2b8) = 0;
        ((long*)SCR_go_GetUniverseInit())[i + 0x39ad] = 0;
        i++;
    }
    UNIV_L(0xe8b4) = 0;
    UNIV_L(0xe8b8) = 0;
    UNIV_L(0x9c74) = 0;
    UNIV_L(0xe8bc) = 0;
}

// NONMATCHING: 99.4% register allocation only (k1 and loop counter i swap r30/r24)
void Universe_BackupCheckPointInfos(SCR* scr, const object o, long flag) {
    unsigned long b1, b2, b3, b4, b5;
    long i;
    unsigned long k1 = (unsigned long)OBJ_KeyGet_C(MDF_OwnerGet_C((MDF*)UNIV_P(0x13e8c)));
    unsigned long k2 = (unsigned long)OBJ_KeyGet_C(MDF_OwnerGet_C((MDF*)UNIV_P(0x13e88)));
    if (flag != 0) {
        DBG_TraceColorSet_C(0xAA8888);
        DBG_TraceString_C(scr, 5, "[Checkpoint] Retrieving Story Mode Information...");
        DBG_TraceColorSet_C(0);
        DBG_TraceEOL_C(scr, 5);
        Univers_CleanAllMapsCheckpointsAndMessages(scr, o);
        i = 0;
        while (i < UNIV_L(0xE984)) {
            if (k1 == ((unsigned long*)SCR_go_GetUniverseInit())[i + 0x3a62]) {
                long m = i * 24;
                k1 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + m + 0xe9a8);
                b1 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + m + 0xe9ac);
                b2 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + m + 0xe9b0);
                b3 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + m + 0xe9b4);
                b4 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + m + 0xe9b8);
                b5 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + m + 0xe9bc);
                break;
            }
            i++;
        }
        UNIV_L(0x13920) = b3;
        long rew = Universe_ChapterRewardCompute(scr, o, b3);
        long idx = i * 24;
        *(unsigned long*)(UP(0x4db0) + idx) = k1;
        *(unsigned long*)(UP(0x4db4) + idx) = b1;
        *(unsigned long*)(UP(0x4db8) + idx) = b2;
        *(unsigned long*)(UP(0x4dbc) + idx) = rew;
        *(unsigned long*)(UP(0x4dc0) + idx) = b4;
        *(unsigned long*)(UP(0x4dc4) + idx) = b5;
        long j = 0;
        while (j < UNIV_L(0xE8C0)) {
            *(long*)(UP(0x4ccc) + j * 4) = ((long*)SCR_go_GetUniverseInit())[j + 0x3a31];
            *(long*)(UP(0x4d0c) + j * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + j * 8 + 0xe904);
            *(long*)(UP(0x4d10) + j * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + j * 8 + 0xe908);
            j++;
        }
        long cnt = UNIV_L(0xE8C0);
        *(long*)(UP(0x4cc8)) = cnt;
        return;
    }
    DBG_TraceColorSet_C(0xAA8888);
    DBG_TraceString_C(scr, 5, "[Checkpoint] Preparing Story Mode Backup Informations...");
    DBG_TraceColorSet_C(0);
    DBG_TraceEOL_C(scr, 5);
    i = 0;
    while (i < UNIV_L(0xE984)) {
        if (k1 == ((unsigned long*)SCR_go_GetUniverseInit())[i + 0x3a62]) {
            long m = i * 24;
            k1 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + m + 0xe9a8);
            b1 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + m + 0xe9ac);
            b2 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + m + 0xe9b0);
            b3 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + m + 0xe9b4);
            b4 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + m + 0xe9b8);
            b5 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + m + 0xe9bc);
            break;
        }
        i++;
    }
    if (i == UNIV_L(0xE984)) {
        DBG_Error_C("[Universe_BackupCheckPointInfos] Inventory not found!");
    } else {
        UNIV_L(0xEA74) = b3;
        ((unsigned long*)SCR_go_GetUniverseInit())[i * 6 + 0x3a6a] = k1;
        ((unsigned long*)SCR_go_GetUniverseInit())[i * 6 + 0x3a6b] = b1;
        ((unsigned long*)SCR_go_GetUniverseInit())[i * 6 + 0x3a6c] = b2;
        ((unsigned long*)SCR_go_GetUniverseInit())[i * 6 + 0x3a6d] = 0;
        ((unsigned long*)SCR_go_GetUniverseInit())[i * 6 + 0x3a6e] = b4;
        ((unsigned long*)SCR_go_GetUniverseInit())[i * 6 + 0x3a6f] = b5;
    }
    long k = 0;
    while (k < UNIV_L(0xE984)) {
        if (k2 == ((unsigned long*)SCR_go_GetUniverseInit())[k + 0x3a62]) break;
        k++;
    }
    ((unsigned long*)SCR_go_GetUniverseInit())[k * 6 + 0x3a6a] = 0;
    ((unsigned long*)SCR_go_GetUniverseInit())[k * 6 + 0x3a6b] = 0;
    ((unsigned long*)SCR_go_GetUniverseInit())[k * 6 + 0x3a6c] = 0;
    ((unsigned long*)SCR_go_GetUniverseInit())[k * 6 + 0x3a6d] = 0;
    ((unsigned long*)SCR_go_GetUniverseInit())[k * 6 + 0x3a6e] = 0;
    ((unsigned long*)SCR_go_GetUniverseInit())[k * 6 + 0x3a6f] = 0;
    UNIV_L(0x9c74) = 0;
    Univers_CleanAllMapsCheckpointsAndMessages(scr, o);
}

void Universe_Copy_Raw2Map(SCR* scr, object o, long flag) {
    long i;
    if (flag != 0) {
        DBG_TraceColorSet_C(0xAA8888);
        DBG_TraceString_C(scr, 5, "[Checkpoint] Copying Map structure into Raw structure...");
        DBG_TraceColorSet_C(0);
        DBG_TraceEOL_C(scr, 5);
        i = 0;
        while (i < UNIV_L(0x4E7C)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x271f] = *(long*)(UP(0x4E80) + i * 4);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9D7C) = *(long*)(UP(0x4F80) + i * 8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9D80) = *(long*)(UP(0x4F84) + i * 8);
            i++;
        }
        UNIV_L(0x9C78) = UNIV_L(0x4E7C);
        i = 0;
        while (i < UNIV_L(0x5180)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x27e0] = *(long*)(UP(0x5184) + i * 4);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xA000) = *(long*)(UP(0x5204) + i * 8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xA004) = *(long*)(UP(0x5208) + i * 8);
            i++;
        }
        UNIV_L(0x9F7C) = UNIV_L(0x5180);
        i = 0;
        while (i < UNIV_L(0x9AC4)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x3a31] = ((long*)SCR_go_GetUniverseInit())[i + 0x26b2];
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE904) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9B08);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE908) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9B0C);
            i++;
        }
        UNIV_L(0xE8C0) = UNIV_L(0x9AC4);
        i = 0;
        while (i < UNIV_L(0x9B88)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x3a62] = ((long*)SCR_go_GetUniverseInit())[i + 0x26e3];
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9A8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x9BAC);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9AC) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x9BB0);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9B0) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x9BB4);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9B4) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x9BB8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9B8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x9BBC);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9BC) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x9BC0);
            i++;
        }
        UNIV_L(0xE984) = UNIV_L(0x9B88);
        i = 0;
        while (i < UNIV_L(0x5304)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x2842] = *(long*)(UP(0x530C) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x2a42] = *(long*)(UP(0x5B0C) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x2c42] = *(long*)(UP(0x630C) + i * 4);
            i++;
        }
        UNIV_L(0xA100) = UNIV_L(0x5304);
        UNIV_L(0xA104) = UNIV_L(0x5308);
        i = 0;
        while (i < UNIV_L(0x6B0C)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x2e44] = *(long*)(UP(0x6B14) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x313c] = *(long*)(UP(0x76F4) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x3434] = ((long*)SCR_go_GetUniverseInit())[i + 0x20b5];
            i++;
        }
        UNIV_L(0xB908) = UNIV_L(0x6B0C);
        UNIV_L(0xB90C) = UNIV_L(0x6B10);
        i = 0;
        while (i < UNIV_L(0x94B4)) {
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xDCB0) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x8EB4);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xDCB4) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x8EB8);
            ((long*)SCR_go_GetUniverseInit())[i + 0x382c] = ((long*)SCR_go_GetUniverseInit())[i + 0x24ad];
            i++;
        }
        UNIV_L(0xE2B0) = UNIV_L(0x94B4);
        i = 0;
        while (i < UNIV_L(0x9AB8)) {
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE2B4) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x94B8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE2B8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x94BC);
            ((long*)SCR_go_GetUniverseInit())[i + 0x39ad] = ((long*)SCR_go_GetUniverseInit())[i + 0x262e];
            i++;
        }
        UNIV_L(0xE8B4) = UNIV_L(0x9AB8);
        UNIV_L(0xE8B8) = UNIV_L(0x9ABC);
        UNIV_L(0xEA68) = UNIV_L(0x9C6C);
        UNIV_L(0x9C74) = UNIV_L(0x4E78);
        UNIV_L(0xE8BC) = UNIV_L(0x9AC0);
        UNIV_L(0xEA6C) = UNIV_L(0x9C70);
    } else {
        DBG_TraceColorSet_C(0xAA8888);
        DBG_TraceString_C(scr, 5, "[Checkpoint] Copying Raw structure into Map structure...");
        DBG_TraceColorSet_C(0);
        DBG_TraceEOL_C(scr, 5);
        i = 0;
        while (i < UNIV_L(0x9C78)) {
            *(long*)(UP(0x4E80) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x271f];
            *(long*)(UP(0x4F80) + i * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9D7C);
            *(long*)(UP(0x4F84) + i * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9D80);
            i++;
        }
        UNIV_L(0x4E7C) = UNIV_L(0x9C78);
        i = 0;
        while (i < UNIV_L(0x9F7C)) {
            *(long*)(UP(0x5184) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x27e0];
            *(long*)(UP(0x5204) + i * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xA000);
            *(long*)(UP(0x5208) + i * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xA004);
            i++;
        }
        UNIV_L(0x5180) = UNIV_L(0x9F7C);
        i = 0;
        while (i < UNIV_L(0xE8C0)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x26b2] = ((long*)SCR_go_GetUniverseInit())[i + 0x3a31];
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9B08) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE904);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9B0C) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE908);
            i++;
        }
        UNIV_L(0x9AC4) = UNIV_L(0xE8C0);
        i = 0;
        while (i < UNIV_L(0xE984)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x26e3] = ((long*)SCR_go_GetUniverseInit())[i + 0x3a62];
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x9BAC) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9A8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x9BB0) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9AC);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x9BB4) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9B0);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x9BB8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9B4);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x9BBC) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9B8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x9BC0) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9BC);
            i++;
        }
        UNIV_L(0x9B88) = UNIV_L(0xE984);
        i = 0;
        while (i < UNIV_L(0xA100)) {
            *(long*)(UP(0x530C) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x2842];
            *(long*)(UP(0x5B0C) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x2a42];
            *(long*)(UP(0x630C) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x2c42];
            i++;
        }
        UNIV_L(0x5304) = UNIV_L(0xA100);
        UNIV_L(0x5308) = UNIV_L(0xA104);
        i = 0;
        while (i < UNIV_L(0xB908)) {
            *(long*)(UP(0x6B14) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x2e44];
            *(long*)(UP(0x76F4) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x313c];
            ((long*)SCR_go_GetUniverseInit())[i + 0x20b5] = ((long*)SCR_go_GetUniverseInit())[i + 0x3434];
            i++;
        }
        UNIV_L(0x6B0C) = UNIV_L(0xB908);
        UNIV_L(0x6B10) = UNIV_L(0xB90C);
        i = 0;
        while (i < UNIV_L(0xE2B0)) {
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x8EB4) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xDCB0);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x8EB8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xDCB4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x24ad] = ((long*)SCR_go_GetUniverseInit())[i + 0x382c];
            i++;
        }
        UNIV_L(0x94B4) = UNIV_L(0xE2B0);
        i = 0;
        while (i < UNIV_L(0xE8B4)) {
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x94B8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE2B4);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x94BC) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE2B8);
            ((long*)SCR_go_GetUniverseInit())[i + 0x262e] = ((long*)SCR_go_GetUniverseInit())[i + 0x39ad];
            i++;
        }
        UNIV_L(0x9AB8) = UNIV_L(0xE8B4);
        UNIV_L(0x9ABC) = UNIV_L(0xE8B8);
        UNIV_L(0x9C6C) = UNIV_L(0xEA68);
        UNIV_L(0x4E78) = UNIV_L(0x9C74);
        UNIV_L(0x9AC0) = UNIV_L(0xE8BC);
        UNIV_L(0x9C70) = UNIV_L(0xEA6C);
    }
}


void Universe_Copy_Raw2Save(SCR* scr, object o, long flag) {
    long i;
    if (flag != 0) {
        DBG_TraceColorSet_C(0xAA8888);
        DBG_TraceString_C(scr, 5, "[Checkpoint] Copying Save structure into Raw structure...");
        DBG_TraceColorSet_C(0);
        DBG_TraceEOL_C(scr, 5);
        i = 0;
        while (i < UNIV_L(0x4CC8)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x3a31] = *(long*)(UP(0x4CCC) + i * 4);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xe904) = *(long*)(UP(0x4D0C) + i * 8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xe908) = *(long*)(UP(0x4D10) + i * 8);
            i++;
        }
        UNIV_L(0xE8C0) = UNIV_L(0x4CC8);
        i = 0;
        while (i < UNIV_L(0x4D8C)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x3a62] = *(long*)(UP(0x4D90) + i * 4);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xe9a8) = *(long*)(UP(0x4DB0) + i * 24);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xe9ac) = *(long*)(UP(0x4DB4) + i * 24);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xe9b0) = *(long*)(UP(0x4DB8) + i * 24);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xe9b4) = *(long*)(UP(0x4DBC) + i * 24);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xe9b8) = *(long*)(UP(0x4DC0) + i * 24);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xe9bc) = *(long*)(UP(0x4DC4) + i * 24);
            i++;
        }
        UNIV_L(0xE984) = UNIV_L(0x4D8C);
        i = 0;
        while (i < UNIV_L(0x80)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x271f] = *(long*)(UP(0x84) + i * 4);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9d7c) = *(long*)(UP(0x184) + i * 8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9d80) = *(long*)(UP(0x188) + i * 8);
            i++;
        }
        UNIV_L(0x9C78) = UNIV_L(0x80);
        i = 0;
        while (i < UNIV_L(0x384)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x27e0] = *(long*)(UP(0x388) + i * 4);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xa000) = *(long*)(UP(0x408) + i * 8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xa004) = *(long*)(UP(0x40C) + i * 8);
            i++;
        }
        UNIV_L(0x9F7C) = UNIV_L(0x384);
        i = 0;
        while (i < UNIV_L(0x508)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x2842] = *(long*)(UP(0x510) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x2a42] = *(long*)(UP(0xD10) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x2c42] = *(long*)(UP(0x1510) + i * 4);
            i++;
        }
        UNIV_L(0xA100) = UNIV_L(0x508);
        UNIV_L(0xA104) = UNIV_L(0x50C);
        i = 0;
        while (i < UNIV_L(0x1D10)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x2e44] = *(long*)(UP(0x1D18) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x313c] = *(long*)(UP(0x28F8) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x3434] = *(long*)(UP(0x34D8) + i * 4);
            i++;
        }
        UNIV_L(0xB908) = UNIV_L(0x1D10);
        UNIV_L(0xB90C) = UNIV_L(0x1D14);
        i = 0;
        while (i < UNIV_L(0x46B8)) {
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xdcb0) = *(long*)(UP(0x40B8) + i * 8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xdcb4) = *(long*)(UP(0x40BC) + i * 8);
            ((long*)SCR_go_GetUniverseInit())[i + 0x382c] = *(long*)(UP(0x44B8) + i * 4);
            i++;
        }
        UNIV_L(0xE2B0) = UNIV_L(0x46B8);
        i = 0;
        while (i < UNIV_L(0x4CBC)) {
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xe2b4) = *(long*)(UP(0x46BC) + i * 8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xe2b8) = *(long*)(UP(0x46C0) + i * 8);
            ((long*)SCR_go_GetUniverseInit())[i + 0x39ad] = *(long*)(UP(0x4ABC) + i * 4);
            i++;
        }
        UNIV_L(0xE8B4) = UNIV_L(0x4CBC);
        UNIV_L(0xE8B8) = UNIV_L(0x4CC0);
        UNIV_L(0xEA68) = UNIV_L(0x4E70);
        UNIV_L(0x9C74) = UNIV_L(0x7C);
        UNIV_L(0xE8BC) = UNIV_L(0x4CC4);
        UNIV_L(0xEA6C) = UNIV_L(0x4E74);
    } else {
        DBG_TraceColorSet_C(0xAA8888);
        DBG_TraceString_C(scr, 5, "[Checkpoint] Copying Raw structure into Save structure...");
        DBG_TraceColorSet_C(0);
        DBG_TraceEOL_C(scr, 5);
        i = 0;
        while (i < UNIV_L(0xE8C0)) {
            *(long*)(UP(0x4CCC) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x3a31];
            *(long*)(UP(0x4D0C) + i * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xe904);
            *(long*)(UP(0x4D10) + i * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xe908);
            i++;
        }
        UNIV_L(0x4CC8) = UNIV_L(0xE8C0);
        i = 0;
        while (i < UNIV_L(0xE984)) {
            *(long*)(UP(0x4D90) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x3a62];
            *(long*)(UP(0x4DB0) + i * 24) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xe9a8);
            *(long*)(UP(0x4DB4) + i * 24) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xe9ac);
            *(long*)(UP(0x4DB8) + i * 24) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xe9b0);
            *(long*)(UP(0x4DBC) + i * 24) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xe9b4);
            *(long*)(UP(0x4DC0) + i * 24) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xe9b8);
            *(long*)(UP(0x4DC4) + i * 24) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xe9bc);
            i++;
        }
        UNIV_L(0x4D8C) = UNIV_L(0xE984);
        i = 0;
        while (i < UNIV_L(0x9C78)) {
            *(long*)(UP(0x84) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x271f];
            *(long*)(UP(0x184) + i * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9d7c);
            *(long*)(UP(0x188) + i * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9d80);
            i++;
        }
        UNIV_L(0x80) = UNIV_L(0x9C78);
        i = 0;
        while (i < UNIV_L(0x9F7C)) {
            *(long*)(UP(0x388) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x27e0];
            *(long*)(UP(0x408) + i * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xa000);
            *(long*)(UP(0x40C) + i * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xa004);
            i++;
        }
        UNIV_L(0x384) = UNIV_L(0x9F7C);
        i = 0;
        while (i < UNIV_L(0xA100)) {
            *(long*)(UP(0x510) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x2842];
            *(long*)(UP(0xD10) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x2a42];
            *(long*)(UP(0x1510) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x2c42];
            i++;
        }
        UNIV_L(0x508) = UNIV_L(0xA100);
        UNIV_L(0x50C) = UNIV_L(0xA104);
        i = 0;
        while (i < UNIV_L(0xB908)) {
            *(long*)(UP(0x1D18) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x2e44];
            *(long*)(UP(0x28F8) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x313c];
            *(long*)(UP(0x34D8) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x3434];
            i++;
        }
        UNIV_L(0x1D10) = UNIV_L(0xB908);
        UNIV_L(0x1D14) = UNIV_L(0xB90C);
        i = 0;
        while (i < UNIV_L(0xE2B0)) {
            *(long*)(UP(0x40B8) + i * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xdcb0);
            *(long*)(UP(0x40BC) + i * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xdcb4);
            *(long*)(UP(0x44B8) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x382c];
            i++;
        }
        UNIV_L(0x46B8) = UNIV_L(0xE2B0);
        i = 0;
        while (i < UNIV_L(0xE8B4)) {
            *(long*)(UP(0x46BC) + i * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xe2b4);
            *(long*)(UP(0x46C0) + i * 8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xe2b8);
            *(long*)(UP(0x4ABC) + i * 4) = ((long*)SCR_go_GetUniverseInit())[i + 0x39ad];
            i++;
        }
        UNIV_L(0x4CBC) = UNIV_L(0xE8B4);
        UNIV_L(0x4CC0) = UNIV_L(0xE8B8);
        UNIV_L(0x4E70) = UNIV_L(0xEA68);
        UNIV_L(0x7C) = UNIV_L(0x9C74);
        UNIV_L(0x4CC4) = UNIV_L(0xE8BC);
        UNIV_L(0x4E74) = UNIV_L(0xEA6C);
    }
}


void Universe_Copy_Raw2Chkp(SCR* scr, object o, long flag) {
    long i;
    if (flag != 0) {
        DBG_TraceColorSet_C(0xAA8888);
        DBG_TraceString_C(scr, 5, "[Checkpoint] Copying Chkp structure into Raw structure...");
        DBG_TraceColorSet_C(0);
        DBG_TraceEOL_C(scr, 5);
        i = 0;
        while (i < UNIV_L(0x136C4)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x3a31] = ((long*)SCR_go_GetUniverseInit())[i + 0x4db2];
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE904) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x13708);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE908) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x1370C);
            i++;
        }
        UNIV_L(0xE8C0) = UNIV_L(0x136C4);
        i = 0;
        while (i < UNIV_L(0x13788)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x3a62] = ((long*)SCR_go_GetUniverseInit())[i + 0x4de3];
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9A8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x137AC);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9AC) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x137B0);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9B0) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x137B4);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9B4) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x137B8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9B8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x137BC);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9BC) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x137C0);
            i++;
        }
        UNIV_L(0xE984) = UNIV_L(0x13788);
        i = 0;
        while (i < UNIV_L(0xEA7C)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x271f] = ((long*)SCR_go_GetUniverseInit())[i + 0x3aa0];
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9D7C) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xEB80);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9D80) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xEB84);
            i++;
        }
        UNIV_L(0x9C78) = UNIV_L(0xEA7C);
        i = 0;
        while (i < UNIV_L(0xED80)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x27e0] = ((long*)SCR_go_GetUniverseInit())[i + 0x3b61];
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xA000) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xEE04);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xA004) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xEE08);
            i++;
        }
        UNIV_L(0x9F7C) = UNIV_L(0xED80);
        i = 0;
        while (i < UNIV_L(0xEF04)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x2842] = ((long*)SCR_go_GetUniverseInit())[i + 0x3bc3];
            ((long*)SCR_go_GetUniverseInit())[i + 0x2a42] = ((long*)SCR_go_GetUniverseInit())[i + 0x3dc3];
            ((long*)SCR_go_GetUniverseInit())[i + 0x2c42] = ((long*)SCR_go_GetUniverseInit())[i + 0x3fc3];
            i++;
        }
        UNIV_L(0xA100) = UNIV_L(0xEF04);
        UNIV_L(0xA104) = UNIV_L(0xEF08);
        i = 0;
        while (i < UNIV_L(0x1070C)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x2e44] = ((long*)SCR_go_GetUniverseInit())[i + 0x41c5];
            ((long*)SCR_go_GetUniverseInit())[i + 0x313c] = ((long*)SCR_go_GetUniverseInit())[i + 0x44bd];
            ((long*)SCR_go_GetUniverseInit())[i + 0x3434] = ((long*)SCR_go_GetUniverseInit())[i + 0x47b5];
            i++;
        }
        UNIV_L(0xB908) = UNIV_L(0x1070C);
        UNIV_L(0xB90C) = UNIV_L(0x10710);
        i = 0;
        while (i < UNIV_L(0x130B4)) {
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xDCB0) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x12AB4);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xDCB4) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x12AB8);
            ((long*)SCR_go_GetUniverseInit())[i + 0x382c] = ((long*)SCR_go_GetUniverseInit())[i + 0x4bad];
            i++;
        }
        UNIV_L(0xE2B0) = UNIV_L(0x130B4);
        i = 0;
        while (i < UNIV_L(0x136B8)) {
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE2B4) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x130B8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE2B8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x130BC);
            ((long*)SCR_go_GetUniverseInit())[i + 0x39ad] = ((long*)SCR_go_GetUniverseInit())[i + 0x4d2e];
            i++;
        }
        UNIV_L(0xE8B4) = UNIV_L(0x136B8);
        UNIV_L(0xE8B8) = UNIV_L(0x136BC);
        UNIV_L(0xEA68) = UNIV_L(0x1386C);
        UNIV_L(0x9C74) = UNIV_L(0xEA78);
        UNIV_L(0xE8BC) = UNIV_L(0x136C0);
        UNIV_L(0xEA6C) = UNIV_L(0x13870);
    } else {
        DBG_TraceColorSet_C(0xAA8888);
        DBG_TraceString_C(scr, 5, "[Checkpoint] Copying Raw structure into Chkp structure...");
        DBG_TraceColorSet_C(0);
        DBG_TraceEOL_C(scr, 5);
        i = 0;
        while (i < UNIV_L(0xE8C0)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x4db2] = ((long*)SCR_go_GetUniverseInit())[i + 0x3a31];
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x13708) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE904);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x1370C) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE908);
            i++;
        }
        UNIV_L(0x136C4) = UNIV_L(0xE8C0);
        i = 0;
        while (i < UNIV_L(0xE984)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x4de3] = ((long*)SCR_go_GetUniverseInit())[i + 0x3a62];
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x137AC) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9A8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x137B0) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9AC);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x137B4) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9B0);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x137B8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9B4);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x137BC) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9B8);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0x137C0) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 24 + 0xE9BC);
            i++;
        }
        UNIV_L(0x13788) = UNIV_L(0xE984);
        i = 0;
        while (i < UNIV_L(0x9C78)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x3aa0] = ((long*)SCR_go_GetUniverseInit())[i + 0x271f];
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xEB80) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9D7C);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xEB84) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x9D80);
            i++;
        }
        UNIV_L(0xEA7C) = UNIV_L(0x9C78);
        i = 0;
        while (i < UNIV_L(0x9F7C)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x3b61] = ((long*)SCR_go_GetUniverseInit())[i + 0x27e0];
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xEE04) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xA000);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xEE08) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xA004);
            i++;
        }
        UNIV_L(0xED80) = UNIV_L(0x9F7C);
        i = 0;
        while (i < UNIV_L(0xA100)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x3bc3] = ((long*)SCR_go_GetUniverseInit())[i + 0x2842];
            ((long*)SCR_go_GetUniverseInit())[i + 0x3dc3] = ((long*)SCR_go_GetUniverseInit())[i + 0x2a42];
            ((long*)SCR_go_GetUniverseInit())[i + 0x3fc3] = ((long*)SCR_go_GetUniverseInit())[i + 0x2c42];
            i++;
        }
        UNIV_L(0xEF04) = UNIV_L(0xA100);
        UNIV_L(0xEF08) = UNIV_L(0xA104);
        i = 0;
        while (i < UNIV_L(0xB908)) {
            ((long*)SCR_go_GetUniverseInit())[i + 0x41c5] = ((long*)SCR_go_GetUniverseInit())[i + 0x2e44];
            ((long*)SCR_go_GetUniverseInit())[i + 0x44bd] = ((long*)SCR_go_GetUniverseInit())[i + 0x313c];
            ((long*)SCR_go_GetUniverseInit())[i + 0x47b5] = ((long*)SCR_go_GetUniverseInit())[i + 0x3434];
            i++;
        }
        UNIV_L(0x1070C) = UNIV_L(0xB908);
        UNIV_L(0x10710) = UNIV_L(0xB90C);
        i = 0;
        while (i < UNIV_L(0xE2B0)) {
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x12AB4) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xDCB0);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x12AB8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xDCB4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x4bad] = ((long*)SCR_go_GetUniverseInit())[i + 0x382c];
            i++;
        }
        UNIV_L(0x130B4) = UNIV_L(0xE2B0);
        i = 0;
        while (i < UNIV_L(0xE8B4)) {
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x130B8) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE2B4);
            *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0x130BC) = *(long*)((char*)SCR_go_GetUniverseInit() + i * 8 + 0xE2B8);
            ((long*)SCR_go_GetUniverseInit())[i + 0x4d2e] = ((long*)SCR_go_GetUniverseInit())[i + 0x39ad];
            i++;
        }
        UNIV_L(0x136B8) = UNIV_L(0xE8B4);
        UNIV_L(0x136BC) = UNIV_L(0xE8B8);
        UNIV_L(0x1386C) = UNIV_L(0xEA68);
        UNIV_L(0xEA78) = UNIV_L(0x9C74);
        UNIV_L(0x136C0) = UNIV_L(0xE8BC);
        UNIV_L(0x13870) = UNIV_L(0xEA6C);
    }
}
