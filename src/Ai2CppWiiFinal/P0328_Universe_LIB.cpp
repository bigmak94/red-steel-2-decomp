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
// NONMATCHING: 99.2% float constant register allocation
long Universe_ChapterScoreCompute(SCR* scr, object o, long v);
// NONMATCHING: 97.0% zero-value register allocation in clear loops
void Univers_CleanAllMapsCheckpointsAndMessages(SCR* scr, object o);


long Universe_IsMenuMap(SCR* scr, object o) {
    return UNIV_L(0x13c5c) == 0x4d311833;
}

void Universe_PlayVideo(SCR* scr, object o, long a, long b) {
    UNIV_L(0x13cd8) = a;
    UNIV_L(0x13cd0) = b;
}

// NONMATCHING: 92.7% object copy vs. universe store scheduling
void Universe_AskForSave(SCR* scr, object o, long v) {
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

// NONMATCHING: 97.5% float constant register allocation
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
    long raw = UNIV_L(0x1392c);
    float t = 0.1f * x + 1.0f;
    float a = 1.0f / t;
    float r = (float)raw;
    float c = 2.0f * (a * r) + 1.0f;
    return 1.0f + 0.5f / c;
}

// NONMATCHING: 99.0% branch layout of the rank chain
long Universe_ChapterLifeRankCompute(SCR* scr, object o) {
    float f = Universe_ChapterBonusLifeCompute(scr, o);
    if (!(f >= 1.4f)) return 1;
    if (!(f >= 1.2f)) return 2;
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
    float x = 0.5f * ((float)v * (life + d));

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

// NONMATCHING: 96.8% zero-value register allocation in clear loops
void Universe_ReinitCheckPointInfos(SCR* scr, object o) {
    long k = 0;
    long off = 0;
    while (k < UNIV_L(0x9c78)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + off + 0x9c7c) = 0;
        k++;
        off += 4;
    }
    UNIV_L(0x9c78) = 0;
    k = 0;
    off = 0;
    while (k < UNIV_L(0xa100)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + off + 0xa108) = 0;
        k++;
        off += 4;
    }
    UNIV_L(0xa100) = 0;
    k = 0;
    long o8 = 0;
    off = 0;
    while (k < UNIV_L(0xe8b4)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + o8 + 0xe2b4) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + o8 + 0xe2b8) = 0;
        *(long*)((char*)SCR_go_GetUniverseInit() + off + 0xe6b4) = 0;
        k++;
        o8 += 8;
        off += 4;
    }
    UNIV_L(0xe8b4) = 0;
}

void Univers_CleanAllMapsCheckpointsAndMessages(SCR* scr, object o) {
    long k = 0;
    long off = 0;
    long z = 0;
    while (k < UNIV_L(0x9c78)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + off + 0x9c7c) = z;
        k++;
        off += 4;
    }
    UNIV_L(0x9c78) = z;
    k = 0;
    off = 0;
    while (k < UNIV_L(0x9f7c)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + off + 0x9f80) = z;
        k++;
        off += 4;
    }
    UNIV_L(0x9f7c) = z;
    k = 0;
    off = 0;
    while (k < UNIV_L(0xa100)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + off + 0xa108) = z;
        k++;
        off += 4;
    }
    UNIV_L(0xa100) = z;
    UNIV_L(0xa104) = z;
    k = 0;
    off = 0;
    while (k < UNIV_L(0xb908)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + off + 0xb910) = z;
        k++;
        off += 4;
    }
    UNIV_L(0xb908) = z;
    UNIV_L(0xb90c) = z;
    k = 0;
    long o8 = 0;
    off = 0;
    while (k < UNIV_L(0xe2b0)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + o8 + 0xdcb0) = z;
        *(long*)((char*)SCR_go_GetUniverseInit() + o8 + 0xdcb4) = z;
        *(long*)((char*)SCR_go_GetUniverseInit() + off + 0xe0b0) = z;
        k++;
        o8 += 8;
        off += 4;
    }
    UNIV_L(0xe2b0) = z;
    k = 0;
    o8 = 0;
    off = 0;
    while (k < UNIV_L(0xe8b4)) {
        *(long*)((char*)SCR_go_GetUniverseInit() + o8 + 0xe2b4) = z;
        *(long*)((char*)SCR_go_GetUniverseInit() + o8 + 0xe2b8) = z;
        *(long*)((char*)SCR_go_GetUniverseInit() + off + 0xe6b4) = z;
        k++;
        o8 += 8;
        off += 4;
    }
    UNIV_L(0xe8b4) = z;
    UNIV_L(0xe8b8) = z;
    UNIV_L(0x9c74) = z;
    UNIV_L(0xe8bc) = z;
}

// NONMATCHING: 85.0% indexed table access: compiler folds the constant into the displacement (original uses lwzx)
void Universe_BackupCheckPointInfos(SCR* scr, object o, long flag) {
    unsigned long k1 = (unsigned long)OBJ_KeyGet_C(MDF_OwnerGet_C((MDF*)UNIV_P(0x13e8c)));
    unsigned long k2 = (unsigned long)OBJ_KeyGet_C(MDF_OwnerGet_C((MDF*)UNIV_P(0x13e88)));
    unsigned long b0, b1, b2, b3, b4, b5;
    long i;
    long off;
    if (flag != 0) {
        DBG_TraceColorSet_C(0xAA8888);
        DBG_TraceString_C(scr, 5, "[Checkpoint] Retrieving Story Mode Information...");
        DBG_TraceColorSet_C(0);
        DBG_TraceEOL_C(scr, 5);
        Univers_CleanAllMapsCheckpointsAndMessages(scr, o);
        i = 0;
        off = 0;
        while (i < UNIV_L(0xE984)) {
            if (k1 == ((unsigned long*)SCR_go_GetUniverseInit())[i + 0x3a62]) {
                long m = i * 24;
                k1 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m + 0xe9a8));
                b1 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m + 0xe9ac));
                b2 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m + 0xe9b0));
                b3 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m + 0xe9b4));
                b4 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m + 0xe9b8));
                b5 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m + 0xe9bc));
                break;
            }
            i++;
            off += 4;
        }
        UNIV_L(0x13920) = b3;
        long rew = Universe_ChapterRewardCompute(scr, o, b3);
        long idx = i * 24;
        *(unsigned long*)(UP(0x4db0) + idx) = k1;
        *(unsigned long*)(UP(0x4db4) + idx) = b1;
        *(unsigned long*)(UP(0x4db8) + idx) = b2;
        *(long*)(UP(0x4dbc) + idx) = rew;
        *(unsigned long*)(UP(0x4dc0) + idx) = b4;
        *(unsigned long*)(UP(0x4dc4) + idx) = b5;
        long j = 0;
        long o8 = 0;
        long o4 = 0;
        while (j < UNIV_L(0xE8C0)) {
            *(long*)(UP(0x4ccc) + o4) = *(long*)((char*)SCR_go_GetUniverseInit() + (o4 + 0xe8c4));
            *(long*)(UP(0x4d0c) + o8) = *(long*)((char*)SCR_go_GetUniverseInit() + (o8 + 0xe904));
            j++;
            *(long*)(UP(0x4d10) + o8) = *(long*)((char*)SCR_go_GetUniverseInit() + (o8 + 0xe908));
            o8 += 8;
            o4 += 4;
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
    off = 0;
    while (i < UNIV_L(0xE984)) {
        if (k1 == ((unsigned long*)SCR_go_GetUniverseInit())[i + 0x3a62]) {
            long m = i * 24;
            k1 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m + 0xe9a8));
            b1 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m + 0xe9ac));
            b2 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m + 0xe9b0));
            b3 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m + 0xe9b4));
            b4 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m + 0xe9b8));
            b5 = *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m + 0xe9bc));
            break;
        }
        i++;
        off += 4;
    }
    if (i == UNIV_L(0xE984)) {
        DBG_Error_C("[Universe_BackupCheckPointInfos] Inventory not found!");
    } else {
        UNIV_L(0xEA74) = b3;
        long m2 = i * 24;
        *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m2 + 0xe9a8)) = k1;
        *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m2 + 0xe9ac)) = b1;
        *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m2 + 0xe9b0)) = b2;
        *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m2 + 0xe9b4)) = 0;
        *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m2 + 0xe9b8)) = b4;
        *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m2 + 0xe9bc)) = b5;
    }
    i = 0;
    long k = 0;
    while (k < UNIV_L(0xE984)) {
        if (k2 == ((unsigned long*)SCR_go_GetUniverseInit())[k + 0x3a62]) break;
        k++;
        i += 4;
    }
    long m3 = k * 24;
    k = 0;
    *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m3 + 0xe9a8)) = 0;
    *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m3 + 0xe9ac)) = 0;
    *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m3 + 0xe9b0)) = 0;
    *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m3 + 0xe9b4)) = 0;
    *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m3 + 0xe9b8)) = 0;
    *(unsigned long*)((char*)SCR_go_GetUniverseInit() + (m3 + 0xe9bc)) = 0;
    UNIV_L(0x9c74) = 0;
    Univers_CleanAllMapsCheckpointsAndMessages(scr, o);
}

// NONMATCHING: 86.1% indexed table access folding (original uses lwzx/stwx)
void Universe_Copy_Raw2Map(SCR* scr, object o, long flag) {
    long i, v, a, b, c, d, e;
    if (flag != 0) {
        DBG_TraceColorSet_C(0xAA8888);
        DBG_TraceString_C(scr, 5, "[Checkpoint] Copying Map structure into Raw structure...");
        DBG_TraceColorSet_C(0);
        DBG_TraceEOL_C(scr, 5);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0x4E7C)) {
            v = *(long*)(UP(0x4E80) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x271f] = v;
            v = *(long*)(UP(0x4F80) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x9D7C)) = v;
            v = *(long*)(UP(0x4F84) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x9D80)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0x9C78) = UNIV_L(0x4E7C);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0x5180)) {
            v = *(long*)(UP(0x5184) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x27e0] = v;
            v = *(long*)(UP(0x5204) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xA000)) = v;
            v = *(long*)(UP(0x5208) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xA004)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0x9F7C) = UNIV_L(0x5180);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0x9AC4)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x9AC8));
            ((long*)SCR_go_GetUniverseInit())[i + 0x3a31] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x9B08));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE904)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x9B0C));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE908)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0xE8C0) = UNIV_L(0x9AC4);
        i = 0;
        a = 0;
        c = 0;
        while (i < UNIV_L(0x9B88)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x9B8C));
            ((long*)SCR_go_GetUniverseInit())[i + 0x3a62] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x9BAC));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9A8)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x9BB0));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9AC)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x9BB4));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9B0)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x9BB8));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9B4)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x9BBC));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9B8)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x9BC0));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9BC)) = v;
            i++;
            c += 24;
        }
        UNIV_L(0xE984) = UNIV_L(0x9B88);
        i = 0;
        d = 0;
        while (i < UNIV_L(0x5304)) {
            v = *(long*)(UP(0x530C) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x2842] = v;
            v = *(long*)(UP(0x5B0C) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x2a42] = v;
            v = *(long*)(UP(0x630C) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x2c42] = v;
            i++;
        }
        UNIV_L(0xA100) = UNIV_L(0x5304);
        UNIV_L(0xA104) = UNIV_L(0x5308);
        i = 0;
        e = 0;
        while (i < UNIV_L(0x6B0C)) {
            v = *(long*)(UP(0x6B14) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x2e44] = v;
            v = *(long*)(UP(0x76F4) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x313c] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x82D4));
            ((long*)SCR_go_GetUniverseInit())[i + 0x3434] = v;
            i++;
        }
        UNIV_L(0xB908) = UNIV_L(0x6B0C);
        UNIV_L(0xB90C) = UNIV_L(0x6B10);
        i = 0;
        b = 0;
        a = 0;
        while (i < UNIV_L(0x94B4)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x8EB4));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xDCB0)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x8EB8));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xDCB4)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x92B4));
            ((long*)SCR_go_GetUniverseInit())[i + 0x382c] = v;
            i++;
            b += 8;
        }
        UNIV_L(0xE2B0) = UNIV_L(0x94B4);
        i = 0;
        b = 0;
        a = 0;
        while (i < UNIV_L(0x9AB8)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x94B8));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE2B4)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x94BC));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE2B8)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x98B8));
            ((long*)SCR_go_GetUniverseInit())[i + 0x39ad] = v;
            i++;
            b += 8;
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
        a = 0;
        b = 0;
        while (i < UNIV_L(0x9C78)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x9C7C));
            *(long*)(UP(0x4E80) + i * 4) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x9D7C));
            *(long*)(UP(0x4F80) + b) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x9D80));
            *(long*)(UP(0x4F84) + b) = v;
            i++;
            b += 8;
        }
        UNIV_L(0x4E7C) = UNIV_L(0x9C78);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0x9F7C)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x9F80));
            *(long*)(UP(0x5184) + i * 4) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xA000));
            *(long*)(UP(0x5204) + b) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xA004));
            *(long*)(UP(0x5208) + b) = v;
            i++;
            b += 8;
        }
        UNIV_L(0x5180) = UNIV_L(0x9F7C);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0xE8C0)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xE8C4));
            ((long*)SCR_go_GetUniverseInit())[i + 0x26b2] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE904));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x9B08)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE908));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x9B0C)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0x9AC4) = UNIV_L(0xE8C0);
        i = 0;
        a = 0;
        c = 0;
        while (i < UNIV_L(0xE984)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xE988));
            ((long*)SCR_go_GetUniverseInit())[i + 0x26e3] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9A8));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x9BAC)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9AC));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x9BB0)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9B0));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x9BB4)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9B4));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x9BB8)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9B8));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x9BBC)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9BC));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x9BC0)) = v;
            i++;
            c += 24;
        }
        UNIV_L(0x9B88) = UNIV_L(0xE984);
        i = 0;
        d = 0;
        while (i < UNIV_L(0xA100)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xA108));
            *(long*)(UP(0x530C) + i * 4) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xA908));
            *(long*)(UP(0x5B0C) + i * 4) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xB108));
            *(long*)(UP(0x630C) + i * 4) = v;
            i++;
        }
        UNIV_L(0x5304) = UNIV_L(0xA100);
        UNIV_L(0x5308) = UNIV_L(0xA104);
        i = 0;
        e = 0;
        while (i < UNIV_L(0xB908)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xB910));
            *(long*)(UP(0x6B14) + i * 4) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xC4F0));
            *(long*)(UP(0x76F4) + i * 4) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xD0D0));
            ((long*)SCR_go_GetUniverseInit())[i + 0x20b5] = v;
            i++;
        }
        UNIV_L(0x6B0C) = UNIV_L(0xB908);
        UNIV_L(0x6B10) = UNIV_L(0xB90C);
        i = 0;
        b = 0;
        a = 0;
        while (i < UNIV_L(0xE2B0)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xDCB0));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x8EB4)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xDCB4));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x8EB8)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xE0B0));
            ((long*)SCR_go_GetUniverseInit())[i + 0x24ad] = v;
            i++;
            b += 8;
        }
        UNIV_L(0x94B4) = UNIV_L(0xE2B0);
        i = 0;
        b = 0;
        a = 0;
        while (i < UNIV_L(0xE8B4)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE2B4));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x94B8)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE2B8));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x94BC)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xE6B4));
            ((long*)SCR_go_GetUniverseInit())[i + 0x262e] = v;
            i++;
            b += 8;
        }
        UNIV_L(0x9AB8) = UNIV_L(0xE8B4);
        UNIV_L(0x9ABC) = UNIV_L(0xE8B8);
        UNIV_L(0x9C6C) = UNIV_L(0xEA68);
        UNIV_L(0x4E78) = UNIV_L(0x9C74);
        UNIV_L(0x9AC0) = UNIV_L(0xE8BC);
        UNIV_L(0x9C70) = UNIV_L(0xEA6C);
    }
}


// NONMATCHING: 75.6% indexed table access folding (original uses lwzx/stwx)
void Universe_Copy_Raw2Save(SCR* scr, object o, long flag) {
    long i, a, b, c, d, v;
    if (flag != 0) {
        DBG_TraceColorSet_C(0xAA8888);
        DBG_TraceString_C(scr, 5, "[Checkpoint] Copying Save structure into Raw structure...");
        DBG_TraceColorSet_C(0);
        DBG_TraceEOL_C(scr, 5);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0x4CC8)) {
            v = *(long*)(UP(0x4CCC) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x3a31] = v;
            v = *(long*)(UP(0x4D0C) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xe904)) = v;
            v = *(long*)(UP(0x4D10) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xe908)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0xE8C0) = UNIV_L(0x4CC8);
        i = 0;
        a = 0;
        c = 0;
        while (i < UNIV_L(0x4D8C)) {
            v = *(long*)(UP(0x4D90) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x3a62] = v;
            v = *(long*)(UP(0x4DB0) + c);
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xe9a8)) = v;
            v = *(long*)(UP(0x4DB4) + c);
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xe9ac)) = v;
            v = *(long*)(UP(0x4DB8) + c);
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xe9b0)) = v;
            v = *(long*)(UP(0x4DBC) + c);
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xe9b4)) = v;
            v = *(long*)(UP(0x4DC0) + c);
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xe9b8)) = v;
            v = *(long*)(UP(0x4DC4) + c);
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xe9bc)) = v;
            i++;
            c += 24;
        }
        UNIV_L(0xE984) = UNIV_L(0x4D8C);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0x80)) {
            v = *(long*)(UP(0x84) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x271f] = v;
            v = *(long*)(UP(0x184) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x9d7c)) = v;
            v = *(long*)(UP(0x188) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x9d80)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0x9C78) = UNIV_L(0x80);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0x384)) {
            v = *(long*)(UP(0x388) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x27e0] = v;
            v = *(long*)(UP(0x408) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xa000)) = v;
            v = *(long*)(UP(0x40C) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xa004)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0x9F7C) = UNIV_L(0x384);
        i = 0;
        b = 0;
        while (i < UNIV_L(0x508)) {
            v = *(long*)(UP(0x510) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xa108)) = v;
            v = *(long*)(UP(0xD10) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xa908)) = v;
            v = *(long*)(UP(0x1510) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xb108)) = v;
            i++;
            b += 4;
        }
        UNIV_L(0xA100) = UNIV_L(0x508);
        UNIV_L(0xA104) = UNIV_L(0x50C);
        i = 0;
        d = 0;
        while (i < UNIV_L(0x1D10)) {
            v = *(long*)(UP(0x1D18) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x2e44] = v;
            v = *(long*)(UP(0x28F8) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x313c] = v;
            v = *(long*)(UP(0x34D8) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x3434] = v;
            i++;
        }
        UNIV_L(0xB908) = UNIV_L(0x1D10);
        UNIV_L(0xB90C) = UNIV_L(0x1D14);
        i = 0;
        b = 0;
        a = 0;
        while (i < UNIV_L(0x46B8)) {
            v = *(long*)(UP(0x40B8) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xdcb0)) = v;
            v = *(long*)(UP(0x40BC) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xdcb4)) = v;
            v = *(long*)(UP(0x44B8) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x382c] = v;
            i++;
            b += 8;
        }
        UNIV_L(0xE2B0) = UNIV_L(0x46B8);
        i = 0;
        b = 0;
        a = 0;
        while (i < UNIV_L(0x4CBC)) {
            v = *(long*)(UP(0x46BC) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xe2b4)) = v;
            v = *(long*)(UP(0x46C0) + b);
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xe2b8)) = v;
            v = *(long*)(UP(0x4ABC) + i * 4);
            ((long*)SCR_go_GetUniverseInit())[i + 0x39ad] = v;
            i++;
            b += 8;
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
        a = 0;
        b = 0;
        while (i < UNIV_L(0xE8C0)) {
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (a + 0x10000 - 0xB334)));
            *(long*)(UP(0xE8C4) + i * 4) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (b + 0x10000 - 0xB2F4)));
            *(long*)(UP(0xE904) + b) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (b + 0x10000 - 0xB2F0)));
            *(long*)(UP(0xE908) + b) = v;
            i++;
            b += 8;
        }
        UNIV_L(0xE8C0) = UNIV_L(0x4CC8);
        i = 0;
        a = 0;
        c = 0;
        while (i < UNIV_L(0xE984)) {
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (a + 0x10000 - 0xB270)));
            *(long*)(UP(0xE988) + i * 4) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (c + 0x10000 - 0xB250)));
            *(long*)(UP(0xE9A8) + c) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (c + 0x10000 - 0xB24C)));
            *(long*)(UP(0xE9AC) + c) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (c + 0x10000 - 0xB248)));
            *(long*)(UP(0xE9B0) + c) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (c + 0x10000 - 0xB244)));
            *(long*)(UP(0xE9B4) + c) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (c + 0x10000 - 0xB240)));
            *(long*)(UP(0xE9B8) + c) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (c + 0x10000 - 0xB23C)));
            *(long*)(UP(0xE9BC) + c) = v;
            i++;
            c += 24;
        }
        UNIV_L(0xE984) = UNIV_L(0x4D8C);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0x9C78)) {
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (a + 0x10000 - 0xFF7C)));
            *(long*)(UP(0x9C7C) + i * 4) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (b + 0x10000 - 0xFE7C)));
            *(long*)(UP(0x9D7C) + b) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (b + 0x10000 - 0xFE78)));
            *(long*)(UP(0x9D80) + b) = v;
            i++;
            b += 8;
        }
        UNIV_L(0x9C78) = UNIV_L(0x80);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0x9F7C)) {
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (a + 0x10000 - 0xFC78)));
            *(long*)(UP(0x9F80) + i * 4) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (b + 0x10000 - 0xFBF8)));
            *(long*)(UP(0xA000) + b) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (b + 0x10000 - 0xFBF4)));
            *(long*)(UP(0xA004) + b) = v;
            i++;
            b += 8;
        }
        UNIV_L(0x9F7C) = UNIV_L(0x384);
        i = 0;
        b = 0;
        while (i < UNIV_L(0xA100)) {
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (b + 0x10000 - 0xFAF0)));
            *(long*)(UP(0xA108) + b) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (b + 0x10000 - 0xF2F0)));
            *(long*)(UP(0xA908) + b) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (b + 0x10000 - 0xEAF0)));
            *(long*)(UP(0xB108) + b) = v;
            i++;
            b += 4;
        }
        UNIV_L(0xA100) = UNIV_L(0x508);
        UNIV_L(0x50C) = UNIV_L(0xA104);
        i = 0;
        d = 0;
        while (i < UNIV_L(0xB908)) {
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (d + 0x10000 - 0xE2E8)));
            *(long*)(UP(0xB910) + i * 4) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (d + 0x10000 - 0xD708)));
            *(long*)(UP(0xC4F0) + i * 4) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (d + 0x10000 - 0xCB28)));
            *(long*)(UP(0xD0D0) + i * 4) = v;
            i++;
        }
        UNIV_L(0xB908) = UNIV_L(0x1D10);
        UNIV_L(0x1D14) = UNIV_L(0xB90C);
        i = 0;
        b = 0;
        a = 0;
        while (i < UNIV_L(0xE2B0)) {
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (b + 0x10000 - 0xBF48)));
            *(long*)(UP(0xDCB0) + b) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (b + 0x10000 - 0xBF44)));
            *(long*)(UP(0xDCB4) + b) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (a + 0x10000 - 0xBB48)));
            *(long*)(UP(0xE0B0) + i * 4) = v;
            i++;
            b += 8;
        }
        UNIV_L(0xE2B0) = UNIV_L(0x46B8);
        i = 0;
        b = 0;
        a = 0;
        while (i < UNIV_L(0xE8B4)) {
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (b + 0x10000 - 0xB944)));
            *(long*)(UP(0xE2B4) + b) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (b + 0x10000 - 0xB940)));
            *(long*)(UP(0xE2B8) + b) = v;
            v = *(long*)(((char*)SCR_go_GetUniverseInit() + (a + 0x10000 - 0xB544)));
            *(long*)(UP(0xE6B4) + i * 4) = v;
            i++;
            b += 8;
        }
        UNIV_L(0xE8B4) = UNIV_L(0x4CBC);
        UNIV_L(0x4CC0) = UNIV_L(0xE8B8);
        UNIV_L(0x4E70) = UNIV_L(0xEA68);
        UNIV_L(0x7C) = UNIV_L(0x9C74);
        UNIV_L(0x4CC4) = UNIV_L(0xE8BC);
        UNIV_L(0x4E74) = UNIV_L(0xEA6C);
    }
}


// NONMATCHING: 78.7% indexed table access folding and extra copy code
void Universe_Copy_Raw2Chkp(SCR* scr, object o, long flag) {
    long i, v, a, b, c, d, e;
    if (flag != 0) {
        DBG_TraceColorSet_C(0xAA8888);
        DBG_TraceString_C(scr, 5, "[Checkpoint] Copying Chkp structure into Raw structure...");
        DBG_TraceColorSet_C(0);
        DBG_TraceEOL_C(scr, 5);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0x36C4)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x136C8));
            ((long*)SCR_go_GetUniverseInit())[i + 0x3a31] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x13708));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE904)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x1370C));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE908)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0xE8C0) = UNIV_L(0x36C4);
        i = 0;
        a = 0;
        c = 0;
        while (i < UNIV_L(0x3788)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x1378C));
            ((long*)SCR_go_GetUniverseInit())[i + 0x3a62] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x137AC));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9A8)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x137B0));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9AC)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x137B4));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9B0)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x137B8));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9B4)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x137BC));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9B8)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x137C0));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9BC)) = v;
            i++;
            c += 24;
        }
        UNIV_L(0xE984) = UNIV_L(0x3788);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0xEA7C)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xEA80));
            ((long*)SCR_go_GetUniverseInit())[i + 0x271f] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xEB80));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x9D7C)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xEB84));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x9D80)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0x9C78) = UNIV_L(0xEA7C);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0xED80)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xED84));
            ((long*)SCR_go_GetUniverseInit())[i + 0x27e0] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xEE04));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xA000)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xEE08));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xA004)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0x9F7C) = UNIV_L(0xED80);
        i = 0;
        d = 0;
        while (i < UNIV_L(0xEF04)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xEF0C));
            ((long*)SCR_go_GetUniverseInit())[i + 0x2842] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xF70C));
            ((long*)SCR_go_GetUniverseInit())[i + 0x2a42] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xFF0C));
            ((long*)SCR_go_GetUniverseInit())[i + 0x2c42] = v;
            i++;
        }
        UNIV_L(0xA100) = UNIV_L(0xEF04);
        UNIV_L(0xA104) = UNIV_L(0xEF08);
        i = 0;
        e = 0;
        while (i < UNIV_L(0x70C)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x10714));
            ((long*)SCR_go_GetUniverseInit())[i + 0x2e44] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x112F4));
            ((long*)SCR_go_GetUniverseInit())[i + 0x313c] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x11ED4));
            ((long*)SCR_go_GetUniverseInit())[i + 0x3434] = v;
            i++;
        }
        UNIV_L(0xB908) = UNIV_L(0x70C);
        UNIV_L(0xB90C) = UNIV_L(0x710);
        i = 0;
        b = 0;
        a = 0;
        while (i < UNIV_L(0x30B4)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x12AB4));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xDCB0)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x12AB8));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xDCB4)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x12EB4));
            ((long*)SCR_go_GetUniverseInit())[i + 0x382c] = v;
            i++;
            b += 8;
        }
        UNIV_L(0xE2B0) = UNIV_L(0x30B4);
        i = 0;
        b = 0;
        a = 0;
        while (i < UNIV_L(0x36B8)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x130B8));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE2B4)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x130BC));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE2B8)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x134B8));
            ((long*)SCR_go_GetUniverseInit())[i + 0x39ad] = v;
            i++;
            b += 8;
        }
        UNIV_L(0xE8B4) = UNIV_L(0x36B8);
        UNIV_L(0xE8B8) = UNIV_L(0x36BC);
        UNIV_L(0xEA68) = UNIV_L(0x386C);
        UNIV_L(0x9C74) = UNIV_L(0xEA78);
        UNIV_L(0xE8BC) = UNIV_L(0x36C0);
        UNIV_L(0xEA6C) = UNIV_L(0x3870);
    } else {
        DBG_TraceColorSet_C(0xAA8888);
        DBG_TraceString_C(scr, 5, "[Checkpoint] Copying Raw structure into Chkp structure...");
        DBG_TraceColorSet_C(0);
        DBG_TraceEOL_C(scr, 5);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0xE8C0)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xE8C4));
            *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x136C8)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE904));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x13708)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE908));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x1370C)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0x36C4) = UNIV_L(0xE8C0);
        i = 0;
        a = 0;
        c = 0;
        while (i < UNIV_L(0xE984)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xE988));
            *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x1378C)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9A8));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x137AC)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9AC));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x137B0)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9B0));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x137B4)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9B4));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x137B8)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9B8));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x137BC)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0xE9BC));
            *(long*)((char*)SCR_go_GetUniverseInit() + (c + 0x137C0)) = v;
            i++;
            c += 24;
        }
        UNIV_L(0x3788) = UNIV_L(0xE984);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0x9C78)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x9C7C));
            ((long*)SCR_go_GetUniverseInit())[i + 0x3aa0] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x9D7C));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xEB80)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x9D80));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xEB84)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0xEA7C) = UNIV_L(0x9C78);
        i = 0;
        a = 0;
        b = 0;
        while (i < UNIV_L(0x9F7C)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x9F80));
            ((long*)SCR_go_GetUniverseInit())[i + 0x3b61] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xA000));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xEE04)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xA004));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xEE08)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0xED80) = UNIV_L(0x9F7C);
        i = 0;
        d = 0;
        while (i < UNIV_L(0xA100)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xA108));
            ((long*)SCR_go_GetUniverseInit())[i + 0x3bc3] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xA908));
            ((long*)SCR_go_GetUniverseInit())[i + 0x3dc3] = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xB108));
            ((long*)SCR_go_GetUniverseInit())[i + 0x3fc3] = v;
            i++;
        }
        UNIV_L(0xEF04) = UNIV_L(0xA100);
        UNIV_L(0xEF08) = UNIV_L(0xA104);
        i = 0;
        e = 0;
        while (i < UNIV_L(0xB908)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xB910));
            *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x10714)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xC4F0));
            *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x112F4)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xD0D0));
            *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x11ED4)) = v;
            i++;
        }
        UNIV_L(0x70C) = UNIV_L(0xB908);
        UNIV_L(0x710) = UNIV_L(0xB90C);
        i = 0;
        b = 0;
        a = 0;
        while (i < UNIV_L(0xE2B0)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xDCB0));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x12AB4)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xDCB4));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x12AB8)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xE0B0));
            *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x12EB4)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0x30B4) = UNIV_L(0xE2B0);
        i = 0;
        b = 0;
        d = 0;
        while (i < UNIV_L(0xE8B4)) {
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE2B4));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x130B8)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0xE2B8));
            *(long*)((char*)SCR_go_GetUniverseInit() + (b + 0x130BC)) = v;
            v = *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0xE6B4));
            *(long*)((char*)SCR_go_GetUniverseInit() + (i * 4 + 0x134B8)) = v;
            i++;
            b += 8;
        }
        UNIV_L(0x36B8) = UNIV_L(0xE8B4);
        UNIV_L(0x36BC) = UNIV_L(0xE8B8);
        UNIV_L(0x386C) = UNIV_L(0xEA68);
        UNIV_L(0xEA78) = UNIV_L(0x9C74);
        UNIV_L(0x36C0) = UNIV_L(0xE8BC);
        UNIV_L(0x3870) = UNIV_L(0xEA6C);
    }
}
