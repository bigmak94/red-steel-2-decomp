#include "ai2cpp/interfaces.h"

struct BM_Vars {
    unsigned long entries[100];   // 0x000
    long cursor;                  // 0x190
    long count;                   // 0x194
};

class RS2_Breakable_Manager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;   // 0x8
    void* m_initVars;   // 0xC
    void* m_staticVars;   // 0x10
    void* m_Breakable_Manager_Functions_Init_14;   // 0x14
    void* m_Breakable_Manager_Public_Init_18;   // 0x18
    RS2_Breakable_Manager_libs(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    virtual ~RS2_Breakable_Manager_libs();
    void BreakableManager_RegisterBreakable(object);
    void BreakableManager_UnregisterBreakableByIndex(long);
    void BreakableManager_UnregisterBreakableByObj(object);
    void BreakableManager_Update();
    long Breakable_Manager_Functions_Init(SCR*);
    static void Breakable_Manager_Functions_StaticInit();
    long Breakable_Manager_Public_Init(SCR*);
    static void Breakable_Manager_Public_StaticInit();
};

// Other classes' methods called from here (declared only).
class RS2_Breakable_StateLess_libs {
public:
    void BreakableStateLess_NotifyTagGrid();
};
class RS2_Breakable_libs {
public:
    void Breakable_NotifyTagGrid();
};

void* SCR_go_GetNativeObject(SCR* scr);
SCR* OBJ_MDFGet_C(OBJ* o, long a, long b);
long SCR_IsModel_C(SCR* scr, unsigned long key);
OBJ* SCR_ObjRefResolve_C(unsigned long h);
unsigned long OBJ_ObjRefGet_C(OBJ* o);
long MTH_IntModulo_C(long a, long b);

static unsigned long lbl_1_bss_1048;

// BreakableManager_RegisterBreakable__26RS2_Breakable_Manager_libsF6object
void RS2_Breakable_Manager_libs::BreakableManager_RegisterBreakable(object o) {
    SCR2CPP_Context ctx(m_scr);
    BM_Vars* v = (BM_Vars*)m_vars;
    if (v->count < 100) {
        unsigned long h = OBJ_ObjRefGet_C((OBJ*)o.m_handle);
        v->entries[v->count] = h;
        ((BM_Vars*)m_vars)->count++;
    }
}

// BreakableManager_UnregisterBreakableByObj__26RS2_Breakable_Manager_libsF6object
// NONMATCHING: 98.9% register assignment of the loop (v/n swapped)
void RS2_Breakable_Manager_libs::BreakableManager_UnregisterBreakableByObj(object o) {
    SCR2CPP_Context ctx(m_scr);
    unsigned long h = OBJ_ObjRefGet_C((OBJ*)o.m_handle);
    BM_Vars* v = (BM_Vars*)m_vars;
    long n = v->count;
    long i = 0;
    long off = 0;
    unsigned long* e = v->entries;
    while (i < n && h != e[i]) {
        i++;
        off += 4;
    }
    if (i < n) {
        v->entries[i] = v->entries[n - 1];
        ((BM_Vars*)m_vars)->count--;
    }
}

// BreakableManager_UnregisterBreakableByIndex__26RS2_Breakable_Manager_libsFl
void RS2_Breakable_Manager_libs::BreakableManager_UnregisterBreakableByIndex(long index) {
    SCR2CPP_Context ctx(m_scr);
    BM_Vars* v = (BM_Vars*)m_vars;
    v->entries[index] = v->entries[v->count - 1];
    ((BM_Vars*)m_vars)->count--;
}

// BreakableManager_Update__26RS2_Breakable_Manager_libsFv
void RS2_Breakable_Manager_libs::BreakableManager_Update() {
    SCR2CPP_Context ctx(m_scr);
    ((BM_Vars*)m_vars)->cursor = MTH_IntModulo_C(((BM_Vars*)m_vars)->cursor + 1, 30);
    long i = ((BM_Vars*)m_vars)->cursor;
    while (i < ((BM_Vars*)m_vars)->count) {
        OBJ* o = SCR_ObjRefResolve_C(((BM_Vars*)m_vars)->entries[i]);
        if (o == 0) {
            BreakableManager_UnregisterBreakableByIndex(i);
            i -= 1;
        } else {
            SCR* m = OBJ_MDFGet_C(o, 0, 0);
            if (SCR_IsModel_C(m, lbl_1_bss_1048)) {
                ((RS2_Breakable_StateLess_libs*)SCR_go_GetNativeObject(m))->BreakableStateLess_NotifyTagGrid();
            } else {
                ((RS2_Breakable_libs*)SCR_go_GetNativeObject(m))->Breakable_NotifyTagGrid();
            }
        }
        i += 30;
    }
}

// Breakable_Manager_Functions_StaticInit__26RS2_Breakable_Manager_libsFv
#pragma dont_inline on
void RS2_Breakable_Manager_libs::Breakable_Manager_Functions_StaticInit() {
    lbl_1_bss_1048 = 0x1d30284f;
}

// Breakable_Manager_Functions_Init__26RS2_Breakable_Manager_libsFP3SCR
long RS2_Breakable_Manager_libs::Breakable_Manager_Functions_Init(SCR* scr) {
    return 0;
}

// Breakable_Manager_Public_StaticInit__26RS2_Breakable_Manager_libsFv
void RS2_Breakable_Manager_libs::Breakable_Manager_Public_StaticInit() {}

// Breakable_Manager_Public_Init__26RS2_Breakable_Manager_libsFP3SCR
long RS2_Breakable_Manager_libs::Breakable_Manager_Public_Init(SCR* scr) {
    return 0;
}
#pragma dont_inline off

// __ct__26RS2_Breakable_Manager_libsFP3SCR
RS2_Breakable_Manager_libs::RS2_Breakable_Manager_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    m_Breakable_Manager_Functions_Init_14 = (void*)Breakable_Manager_Functions_Init(scr);
    m_Breakable_Manager_Public_Init_18 = (void*)Breakable_Manager_Public_Init(scr);
}

// __dt__26RS2_Breakable_Manager_libsFv
RS2_Breakable_Manager_libs::~RS2_Breakable_Manager_libs() {}

// StaticInit__26RS2_Breakable_Manager_libsFv
void RS2_Breakable_Manager_libs::StaticInit() {
    Breakable_Manager_Functions_StaticInit();
    Breakable_Manager_Public_StaticInit();
}

// Init__26RS2_Breakable_Manager_libsFP3SCR
void RS2_Breakable_Manager_libs::Init(SCR* scr) {
    m_Breakable_Manager_Functions_Init_14 = (void*)Breakable_Manager_Functions_Init(scr);
    m_Breakable_Manager_Public_Init_18 = (void*)Breakable_Manager_Public_Init(scr);
}
