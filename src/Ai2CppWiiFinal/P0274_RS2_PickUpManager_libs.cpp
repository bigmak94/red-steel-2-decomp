#include "ai2cpp/interfaces.h"
#include "ai2cpp/vector_ops.h"

struct SNK;
struct MDF;
struct MTH_tt_Matrix44 { float m[16]; };
class RS2_PickUp_libs {
public:
    long PickUp_Activate();
    void PickUp_SetDropEffet(object o, long a, float b, float c, float d);
    void PickUp_SetQuantity(long q);
    void PickUp_SpawnStatic(vector a, vector b, vector c, float d);
    long PickUp_IsActive();
    long PickUp_GetPickUpSpecIndex();
};
class RS2_PickUpSpawner_libs {
public:
    void PickUpSpawner_Token_RegisterToken(object o);
};
class RS2_Pawn_Player_libs {
public:
    long PawnPlr_HasPickUpSpec(long idx);
};
OBJ* SCR_MainActorGet_C(long a);
long MTH_IntModulo_C(long a, long b);
float MTH_FloatRand_C(float a, float b);
long OBJ_IsRender_C(OBJ* o);
long OBJ_KeyGet_C(OBJ* o);
void MTH_VecRotate_C(MTH_tt_Vector3* a, float ang, MTH_tt_Vector3* b, MTH_tt_Vector3* out);
long OBJ_IsRender_C(OBJ* o);
void DBG_TraceString_C(SCR* scr, long a, char* s);
void DBG_TraceInt_C(SCR* scr, long a, long v);
void OBJ_PosGet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_PosSet_C(OBJ* o, MTH_tt_Vector3* v);
void OBJ_RotationGetM44_C(OBJ* o, MTH_tt_Matrix44* m);
void OBJ_RotationSetM44_C(OBJ* o, MTH_tt_Matrix44* m);

long SCR_ObjMe_C();
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }
float TIME_Get_C();
float TIME_RealGet_C();
long Universe_IsMenuMap(SCR* scr, object o);
object Global_DuplicateInGlobal(SCR* scr, object a, object b);
void OBJ_ControlApplySet_C(OBJ* o, long v);
void OBJ_ControlRenderSet_C(OBJ* o, long v);
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
long SND_Play_C(SNK* s, long a, OBJ* o, long b);
void* SCR_go_GetNativeObject(SCR* scr);

#define PU_IV_L(o) (*(long*)((char*)m_initVars + o))
#define PU_IV_U(o) (*(unsigned long*)((char*)m_initVars + o))
#define PU_IV_F(o) (*(float*)((char*)m_initVars + o))

struct PU_IVS { char pad[0x40]; long pick[15][60]; char pad2[0xe8c - 0x40 - 15 * 60 * 4]; long inst[4]; };
struct PU_IVT { long pad0; long tmpl[15]; char pad1[0xe50 - 0x40]; long cnt[15]; };
class RS2_PickUpManager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    long m_PickUpManager_Functions_Init_14;   // 0x14
    long m_PickUpManager_Public_Init_18;   // 0x18
    RS2_PickUpManager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_PickUpManager_libs();
    long IncreaseInstance(long, long);
    void MoneyManager_ChestSpawn(long, vector, vector, vector, float);
    void MoneyManager(object, long, long, long, float, object);
    long PickUpManager_Functions_Init(SCR*);
    static void PickUpManager_Functions_StaticInit();
    void PickUpManager_Init();
    long PickUpManager_IsBlingBlingAvailable();
    long PickUpManager_PickUpSound(long, object);
    void PickUpManager_PlayDropSound(object, unsigned long);
    void PickUpManager_PlayMoneyRecoilSound(object);
    long PickUpManager_Public_Init(SCR*);
    static void PickUpManager_Public_StaticInit();
    void PickUpManager_RemoveInstance(object);
    void PickUpManager_SetPickUpDelayed(float);
    long PickUpManager_SpawnPickUp(object, object, long, float, object);
    void PickUpManager_Static_Spawn(object, vector, vector, vector, long, long);
    void PickUpManager_Use(object, long, long, long, long, float, object, object, long);
};

// Constructor: __ct__22RS2_PickUpManager_libsFP3SCR
RS2_PickUpManager_libs::RS2_PickUpManager_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_PickUpManager_Functions_Init_14 = PickUpManager_Functions_Init(scr);
    m_PickUpManager_Public_Init_18 = PickUpManager_Public_Init(scr);
}
RS2_PickUpManager_libs::~RS2_PickUpManager_libs() {}
void RS2_PickUpManager_libs::StaticInit() {
    PickUpManager_Functions_StaticInit();
    PickUpManager_Public_StaticInit();
}
void RS2_PickUpManager_libs::Init(SCR* scr) {
    m_PickUpManager_Functions_Init_14 = PickUpManager_Functions_Init(scr);
    m_PickUpManager_Public_Init_18 = PickUpManager_Public_Init(scr);
}

void RS2_PickUpManager_libs::PickUpManager_Init() {
    SCR2CPP_Context ctx(m_scr);
    unsigned long h;
    long i;
    long j;
    if (Universe_IsMenuMap(m_scr, *(object*)&m_obj) == 0) {
        for (i = 0; i < 0xf; i++) {
            if (PU_IV_L(i * 4 + 4) != 0) {
                for (j = 0; j < ((PU_IVT*)m_initVars)->cnt[i]; j++) {
                    h = PU_IV_U(j * 4 + i * 0xf0 + 0x40);
                    if (h == 0) {
                        h = (unsigned long)Global_DuplicateInGlobal(m_scr, *(object*)&m_obj, ObjFromHandle(((PU_IVT*)m_initVars)->tmpl[i])).m_handle;
                        *(unsigned long*)((char*)m_initVars + i * 0xf0 + 0x40 + j * 4) = h;
                    }
                    OBJ_ControlApplySet_C((OBJ*)h, 0);
                    OBJ_ControlRenderSet_C((OBJ*)h, 0);
                }
            }
        }
        for (long k = 0; k < 4; k++) {
            PU_IV_L(0xe8c + k * 4) = 0;
        }
        PU_IV_L(0xed0) = 1;
    }
}

// Address order: IncreaseInstance, RemoveInstance, PickUpSound, PlayMoneyRecoilSound, PlayDropSound,
// IsBlingBlingAvailable, SpawnPickUp, SetPickUpDelayed.
long RS2_PickUpManager_libs::IncreaseInstance(long t, long n) {
    SCR2CPP_Context ctx(m_scr);
    long r = n + 1;
    if (r >= PU_IV_L(t * 4 + 0xe50)) r = 0;
    return r;
}

void RS2_PickUpManager_libs::PickUpManager_RemoveInstance(object o) {
    SCR2CPP_Context ctx(m_scr);
    long i = 0;
    for (; i < 0xf; i++) {
        long cnt = PU_IV_L(i * 4 + 0xe50);
        for (long j = 0; j < cnt; j++) {
            if (*(void**)((char*)m_initVars + i * 0xf0 + j * 4 + 0x40) == o.m_handle) {
                *(long*)((char*)m_initVars + i * 0xf0 + 0x40 + j * 4) = 0;
                PU_IV_L(0xed0) = 0;
                return;
            }
        }
    }
}

void RS2_PickUpManager_libs::PickUpManager_PlayMoneyRecoilSound(object o) {
    SCR2CPP_Context ctx(m_scr);
    SNK* s = (SNK*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x16, 0);
    if (s != 0) {
        SND_Play_C(s, 0x3d, (OBJ*)o.m_handle, 0);
    }
}

void RS2_PickUpManager_libs::PickUpManager_PlayDropSound(object o, unsigned long) {
    SCR2CPP_Context ctx(m_scr);
    long snd = 0;
    long kind = PU_IV_L(0xef8);
    switch (kind) {
    case 0: snd = 0x3d; break;
    case 1: snd = 0x3e; break;
    case 2: snd = 0x40; break;
    case 3: snd = 0x41; break;
    }
    SNK* s = (SNK*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x16, 0);
    if (s != 0) {
        if (TIME_RealGet_C() - PU_IV_F(0xee8) >= 1.0f) {
            SND_Play_C(s, snd, (OBJ*)o.m_handle, 0);
            PU_IV_F(0xee8) = TIME_RealGet_C();
        }
    }
}

long RS2_PickUpManager_libs::PickUpManager_IsBlingBlingAvailable() {
    SCR2CPP_Context ctx(m_scr);
    float now = TIME_Get_C();
    for (long k = 0; k < 5; k++) {
        if (1.5f + PU_IV_F(0xebc + k * 4) <= now) {
            PU_IV_F(0xebc + k * 4) = now;
            return 1;
        }
    }
    return 0;
}

void RS2_PickUpManager_libs::PickUpManager_SetPickUpDelayed(float f) {
    SCR2CPP_Context ctx(m_scr);
    PU_IV_F(0xeb8) = f;
}

long RS2_PickUpManager_libs::PickUpManager_PickUpSound(long a, object o) {
    SCR2CPP_Context ctx(m_scr);
    long res = 0;
    float f = 0.0f;
    for (long s = 0; s < 0x14; s++) {
        if (a == PU_IV_L(0xf0c + s * 4)) {
            f = PU_IV_F(0xf5c + s * 4);
            PU_IV_L(0xfac) = s;
            break;
        }
    }
    if (f <= TIME_Get_C()) {
        SNK* snd = (SNK*)OBJ_MDFGet_C((OBJ*)SCR_ObjMe_C(), 0x16, 0);
        if (snd != 0) {
            res = SND_Play_C(snd, a, (OBJ*)o.m_handle, 0);
        }
        PU_IV_L(0xf0c + PU_IV_L(0xfac) * 4) = a;
        PU_IV_F(0xf5c + PU_IV_L(0xfac) * 4) = (float)*(long*)m_vars + TIME_Get_C();
        long k = 0;
        for (; k < 0x14; k++) {
            if (PU_IV_F(0xf5c + k * 4) <= TIME_Get_C()) {
                PU_IV_L(0xfac) = k;
                break;
            }
        }
        if (PU_IV_F(0xf5c + PU_IV_L(0xfac) * 4) > TIME_Get_C()) {
            PU_IV_L(0xfac) = 0x13;
        }
    }
    return res;
}

long RS2_PickUpManager_libs::PickUpManager_SpawnPickUp(object a, object b, long c, float f, object d) {
    SCR2CPP_Context ctx(m_scr);
    OBJ* ob = OBJ_MDFGet_C((OBJ*)b.m_handle, 0, 0);
    if (b.m_handle != 0) {
        if (((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)ob))->PickUp_Activate()) {
            vector p;
            OBJ_PosGet_C((OBJ*)a.m_handle, &p);
            OBJ_PosSet_C((OBJ*)b.m_handle, &p);
            MTH_tt_Matrix44 mt;
            OBJ_RotationGetM44_C((OBJ*)a.m_handle, &mt);
            OBJ_RotationSetM44_C((OBJ*)b.m_handle, &mt);
            if (d.m_handle == 0) {
                if (ob != 0) {
                    vector q;
                    OBJ_PosGet_C((OBJ*)a.m_handle, &q);
                    ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)ob))->PickUp_SetDropEffet(a, c, f, q.z, PU_IV_F(0xeb8));
                }
            } else {
                if (ob != 0) {
                    vector q;
                    OBJ_PosGet_C((OBJ*)d.m_handle, &q);
                    ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)ob))->PickUp_SetDropEffet(a, c, f, q.z, PU_IV_F(0xeb8));
                }
            }
            return 1;
        }
    }
    return 0;
}

void RS2_PickUpManager_libs::PickUpManager_Functions_StaticInit() {}
long RS2_PickUpManager_libs::PickUpManager_Functions_Init(SCR*) { return 0; }
void RS2_PickUpManager_libs::PickUpManager_Public_StaticInit() {}
long RS2_PickUpManager_libs::PickUpManager_Public_Init(SCR*) { return 0; }

void RS2_PickUpManager_libs::PickUpManager_Static_Spawn(const object a, const vector v1, const vector v2, const vector v3, long type, long q) {
    SCR2CPP_Context ctx(m_scr);
    if (type == 1) {
        MoneyManager_ChestSpawn(q, v1, v2, v3, PU_IV_F(0xeb8));
    } else if (type == 4) {
        OBJ* p = OBJ_MDFGet_C((OBJ*)PU_IV_L(PU_IV_L(0xe9c) * 4 + 0x8b0), 0, 0);
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_SetQuantity(q);
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_Activate();
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_SpawnStatic(v1 + v3 * 0.15f, -v3, v2, PU_IV_F(0xeb8));
        PU_IV_L(0xe9c) = IncreaseInstance(9, PU_IV_L(0xe9c));
    } else if (type == 5) {
        OBJ* p = OBJ_MDFGet_C((OBJ*)PU_IV_L(PU_IV_L(0xea0) * 4 + 0x9a0), 0, 0);
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_SetQuantity(q);
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_Activate();
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_SpawnStatic(v1 + v3 * 0.15f, -v3, v2, PU_IV_F(0xeb8));
        PU_IV_L(0xea0) = IncreaseInstance(10, PU_IV_L(0xea0));
    } else if (type == 8) {
        OBJ* p = OBJ_MDFGet_C((OBJ*)PU_IV_L(PU_IV_L(0xea8) * 4 + 0xa90), 0, 0);
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_SetQuantity(q);
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_Activate();
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_SpawnStatic(v1 + v3 * 0.15f, -v3, v2, PU_IV_F(0xeb8));
        PU_IV_L(0xea8) = IncreaseInstance(11, PU_IV_L(0xea8));
    } else if (type == 9) {
        OBJ* p = OBJ_MDFGet_C((OBJ*)PU_IV_L(PU_IV_L(0xea4) * 4 + 0xb80), 0, 0);
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_SetQuantity(q);
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_Activate();
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_SpawnStatic(v1 + v3 * 0.15f, -v3, v2, PU_IV_F(0xeb8));
        PU_IV_L(0xea4) = IncreaseInstance(12, PU_IV_L(0xea4));
    }
}

void RS2_PickUpManager_libs::PickUpManager_Use(const object a, long b, long c, long d, long e, float f, const object g, const object h, long) {
    SCR2CPP_Context ctx(m_scr);
    if (PU_IV_L(0xed0) == 0) {
        PickUpManager_Init();
    }
    switch (b) {
    case 0:
        break;
    case 1:
        MoneyManager(a, c, d, e, f, g);
        break;
    case 4:
        {
            OBJ* p = OBJ_MDFGet_C((OBJ*)PU_IV_L(PU_IV_L(0xe9c) * 4 + 0x8b0), 0, 0);
            ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_SetQuantity(c);
            PickUpManager_SpawnPickUp(a, *(object*)&PU_IV_L(PU_IV_L(0xe9c) * 4 + 0x8b0), e, f, g);
            PU_IV_L(0xe9c) = IncreaseInstance(9, PU_IV_L(0xe9c));
        }
        break;
    case 5:
        {
            OBJ* p = OBJ_MDFGet_C((OBJ*)PU_IV_L(PU_IV_L(0xea0) * 4 + 0x9a0), 0, 0);
            ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_SetQuantity(c);
            PickUpManager_SpawnPickUp(a, *(object*)&PU_IV_L(PU_IV_L(0xea0) * 4 + 0x9a0), e, f, g);
            PU_IV_L(0xea0) = IncreaseInstance(10, PU_IV_L(0xea0));
        }
        break;
    case 8:
        {
            OBJ* p = OBJ_MDFGet_C((OBJ*)PU_IV_L(PU_IV_L(0xea8) * 4 + 0xa90), 0, 0);
            ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_SetQuantity(c);
            PickUpManager_SpawnPickUp(a, *(object*)&PU_IV_L(PU_IV_L(0xea8) * 4 + 0xa90), e, f, g);
            PU_IV_L(0xea8) = IncreaseInstance(11, PU_IV_L(0xea8));
        }
        break;
    case 9:
        {
            OBJ* p = OBJ_MDFGet_C((OBJ*)PU_IV_L(PU_IV_L(0xea4) * 4 + 0xb80), 0, 0);
            ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)p))->PickUp_SetQuantity(c);
            PickUpManager_SpawnPickUp(a, *(object*)&PU_IV_L(PU_IV_L(0xea4) * 4 + 0xb80), e, f, g);
            PU_IV_L(0xea4) = IncreaseInstance(12, PU_IV_L(0xea4));
        }
        break;
    case 7: {
        long i = 0;
        OBJ* found;
        while (i < PU_IV_L(0xe88)) {
            found = OBJ_MDFGet_C((OBJ*)PU_IV_L(i * 4 + 0xd60), 0, 0);
            if (found != 0) {
                if (((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)found))->PickUp_IsActive() == 0) {
                    break;
                }
            }
            i++;
        }
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)found))->PickUp_SetQuantity(c);
        PickUpManager_SpawnPickUp(a, *(object*)&PU_IV_L(i * 4 + 0xd60), e, f, g);
        ((RS2_PickUpSpawner_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)a.m_handle, 0, 0)))->PickUpSpawner_Token_RegisterToken(*(object*)&PU_IV_L(i * 4 + 0xd60));
        break;
    }
    case 6:
        PickUpManager_SpawnPickUp(a, h, e, f, g);
        return;
    case 2:
    case 3:
    default: {
        long n = 0;
        while (n < 0x3c && c > 0) {
            unsigned long hh = PU_IV_U(n * 4 + b * 0xf0 + 0x40);
            if (hh != 0) {
                if (PickUpManager_SpawnPickUp(a, ObjFromHandle(hh), e, f, g) != 0) {
                    c--;
                }
            } else {
                DBG_TraceString_C(m_scr, 2, (char*)"CAUTION : TRYING TO SPAWN PICKUP N°");
                DBG_TraceInt_C(m_scr, 2, b);
                DBG_TraceString_C(m_scr, 2, (char*)" BUT DID NOT FOUND ANY OBJ AT THIS INDEX IN PICKUP MANAGER");
                break;
            }
            n++;
        }
        break;
    }
    }
    if (h.m_handle != 0) {
        long idx = ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C((OBJ*)h.m_handle, 0, 0)))->PickUp_GetPickUpSpecIndex();
        if (idx != 0) {
            if (SCR_MainActorGet_C(0) == 0 || ((RS2_Pawn_Player_libs*)SCR_go_GetNativeObject((SCR*)OBJ_MDFGet_C(SCR_MainActorGet_C(0), 0, 0)))->PawnPlr_HasPickUpSpec(idx) == 0) {
                PickUpManager_SpawnPickUp(a, h, e, f, g);
            }
        }
    }
}

void RS2_PickUpManager_libs::MoneyManager(const object a, long b, long c, long d, float fp, const object g) {
    SCR2CPP_Context ctx(m_scr);
    long arr3[4];
    long arr2[4];
    long arr1[4];
    arr3[0] = 0; arr3[1] = 0; arr3[2] = 0; arr3[3] = 0;
    arr2[0] = 1000; arr2[1] = 100; arr2[2] = 10; arr2[3] = 1;
    arr1[0] = 7; arr1[1] = 6; arr1[2] = 5; arr1[3] = 4;
    long k;
    long r27 = 0;
    long r26 = 1;
    long r25 = 1;
    long r24 = 1;
    long r23 = 0;
    long r22 = 0;
    long r21 = 0;
    switch (c) {
    case 1: c = 0; break;
    case 2: c = 1; break;
    case 3: c = 2; break;
    case 4: c = 3; break;
    default: c = 0; break;
    }
    for (; c < 4; c++) {
        if (b < arr2[c]) continue;
        arr3[c] = b / arr2[c];
        b = MTH_IntModulo_C(b, arr2[c]);
        for (k = 0; k < arr3[c]; k++) {
            OBJ* obj = OBJ_MDFGet_C((OBJ*)((PU_IVS*)m_initVars)->pick[arr1[c]][((PU_IVS*)m_initVars)->inst[c]], 0, 0);
            if (obj != 0) {
                ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)obj))->PickUp_SetQuantity(arr2[c]);
            }
            if (d == 12) {
                float rnd = MTH_FloatRand_C(0.0f, 1.0f);
                if (rnd <= (float)r26 / (float)(r24 + (r26 + r25))) {
                    fp = (float)(r23 * 10);
                    r23++;
                    r25++;
                } else if (rnd <= (float)(r26 + r25) / (float)(r24 + (r26 + r25))) {
                    fp = (float)(r22 * 10 + 1);
                    r22++;
                    r24++;
                } else {
                    fp = (float)(r21 * 10 + 2);
                    r21++;
                    r26++;
                }
            }
            PickUpManager_SpawnPickUp(a, ObjFromHandle(((PU_IVS*)m_initVars)->pick[arr1[c]][((PU_IVS*)m_initVars)->inst[c]]), d, fp, g);
            r27++;
            long budget = 0x3c;
            ((long*)m_initVars)[c + 0x3a3] = IncreaseInstance(arr1[c], ((long*)m_initVars)[c + 0x3a3]);
            while (OBJ_IsRender_C((OBJ*)((PU_IVS*)m_initVars)->pick[arr1[c]][((PU_IVS*)m_initVars)->inst[c]]) != 0) {
                ((long*)m_initVars)[c + 0x3a3] = IncreaseInstance(arr1[c], ((long*)m_initVars)[c + 0x3a3]);
                budget--;
                if (budget <= 0) break;
            }
        }
    }
    if (d != 11) {
        PickUpManager_PickUpSound(0x3c, a);
    }
    PU_IV_L(0xed8 + PU_IV_L(0xf08) * 4) = OBJ_KeyGet_C((OBJ*)a.m_handle);
    if (arr3[0] <= 0) {
        if (r27 >= 5) {
            PU_IV_L(0xef8 + PU_IV_L(0xf08) * 4) = 1;
        } else {
            PU_IV_L(0xef8 + PU_IV_L(0xf08) * 4) = 0;
        }
    } else {
        if (r27 >= 5) {
            PU_IV_L(0xef8 + PU_IV_L(0xf08) * 4) = 2;
        } else {
            PU_IV_L(0xef8 + PU_IV_L(0xf08) * 4) = 3;
        }
    }
    if (PU_IV_L(0xf08) >= 3) {
        PU_IV_L(0xf08) = 0;
    } else {
        PU_IV_L(0xf08) = PU_IV_L(0xf08) + 1;
    }
}

inline vector PU_Rot(vector& a, float ang, vector& b) { vector r; MTH_VecRotate_C((MTH_tt_Vector3*)&a, ang, (MTH_tt_Vector3*)&b, (MTH_tt_Vector3*)&r); return r; }
inline __attribute__((always_inline)) vector PU_VSub(const vector& a, const vector& b) { return vector(a.x - b.x, a.y - b.y, a.z - b.z); }
void RS2_PickUpManager_libs::MoneyManager_ChestSpawn(long amount, vector v1, vector v2, vector v3, float fd) {
    SCR2CPP_Context ctx(m_scr);
    long arr3[4];
    long arr2[4];
    long arr1[4];
    vector P230;
    vector P224;
    vector P218;
    vector P20c;
    float f31 = 1.0f;
    float f30 = 1.0f;
    float f29 = 1.0f;
    float f28 = 1.2f;
    OBJ* obj; long i; long j; long r17; long r16; long r15;
    arr3[0] = 0; arr3[1] = 0; arr3[2] = 0; arr3[3] = 0;
    arr2[0] = 1000; arr2[1] = 100; arr2[2] = 10; arr2[3] = 1;
    arr1[0] = 7; arr1[1] = 6; arr1[2] = 5; arr1[3] = 4;
    r17 = 0;
    r16 = 0;
    r15 = 0;
    P224 = v1 + v2 * 0.1f;
    P218 = v1 + PU_Rot(v2, 2.0943952f, v3) * 0.1f;
    P20c = v1 + PU_Rot(v2, -2.0943952f, v3) * 0.1f;
    if (amount > 1200) {
        P224 = v1 + v2 * 0.1f + PU_Rot(v2, 1.5707964f, v3) * MTH_FloatRand_C(-0.1f, 0.1f);
        P218 = P224 + PU_Rot(v2, 1.5707964f, v3) * MTH_FloatRand_C(0.1f, 0.2f);
        P20c = P224 + PU_Rot(v2, -1.5707964f, v3) * MTH_FloatRand_C(0.1f, 0.2f);
        P230 = PU_VSub(v1, v2 * 0.1f) + v3 * 0.05f;
        OBJ* obj0 = OBJ_MDFGet_C((OBJ*)((long*)((char*)m_initVars + arr1[0] * 0xf0 + 0x40))[PU_IV_L(0xe8c)], 0, 0);
        if (obj0 != 0) {
            ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)obj0))->PickUp_SetQuantity(arr2[0]);
        }
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)obj0))->PickUp_Activate();
        ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)obj0))->PickUp_SpawnStatic(P230, v3, v2, fd + f28);
        f28 = f28 - 0.1f * f28;
        long budget0 = 0x3c;
        PU_IV_L(0xe8c) = IncreaseInstance(7, PU_IV_L(0xe8c));
        while (OBJ_IsRender_C((OBJ*)*(long*)(PU_IV_L(0xe8c) * 4 + ((char*)m_initVars + arr1[0] * 0xf0) + 0x40)) != 0) {
            PU_IV_L(0xe8c) = IncreaseInstance(arr1[0], PU_IV_L(0xe8c));
            budget0--;
            if (budget0 <= 0) break;
        }
    }
    for (i = 1; i < 4; i++) {
        arr3[i] = amount / arr2[i];
        amount = MTH_IntModulo_C(amount, arr2[i]);
        for (j = 0; j < arr3[i]; j++) {
            obj = OBJ_MDFGet_C((OBJ*)((PU_IVS*)m_initVars)->pick[arr1[i]][((PU_IVS*)m_initVars)->inst[i]], 0, 0);
            if (obj != 0) {
                ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)obj))->PickUp_SetQuantity(arr2[i]);
            }
            float rnd1 = MTH_FloatRand_C(0.0f, 1.0f);
            vector T = PU_Rot(v2, MTH_FloatRand_C(-3.1415927f, 3.1415927f), v3) * MTH_FloatRand_C(0.0f, 0.02f);
            if (rnd1 <= f31 / (f29 + (f31 + f30))) {
                P230 = P224 + v3 * 0.02f * (float)r17 + T;
                f30 += 0.5f;
                r17++;
            } else if (rnd1 <= (f31 + f30) / (f29 + (f31 + f30))) {
                P230 = P218 + v3 * 0.02f * (float)r16 + T;
                f29 += 0.5f;
                r16++;
            } else {
                P230 = P20c + v3 * 0.02f * (float)r15 + T;
                f31 += 0.5f;
                r15++;
            }
            ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)obj))->PickUp_Activate();
            ((RS2_PickUp_libs*)SCR_go_GetNativeObject((SCR*)obj))->PickUp_SpawnStatic(P230, v3, v2, fd + f28);
            f28 = f28 - 0.1f * f28;
            long budget = 0x3c;
            ((long*)m_initVars)[i + 0x3a3] = IncreaseInstance(arr1[i], ((long*)m_initVars)[i + 0x3a3]);
            while (OBJ_IsRender_C((OBJ*)((PU_IVS*)m_initVars)->pick[arr1[i]][((PU_IVS*)m_initVars)->inst[i]]) != 0) {
                ((long*)m_initVars)[i + 0x3a3] = IncreaseInstance(arr1[i], ((long*)m_initVars)[i + 0x3a3]);
                budget--;
                if (budget <= 0) break;
            }
        }
    }
}
