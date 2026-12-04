#include "Geea_DBG_StaticMine_libs.h"

unsigned long COLOR_SetRGBA_C(long r, long g, long b, long a);
void OBJ_PosGet_C(OBJ* obj, MTH_tt_Vector3* out);
void DBG_RenderDisc_C(SCR* scr, MTH_tt_Vector3* pos, MTH_tt_Vector3* normal, float radius, unsigned long color);
float MTH_FloatSqrt_C(float v);

class Geea_DBG_StaticMine : public Geea_DBG_StaticMine_libs {
public:
    void* m_vars;        // 0x14
    void* m_initVars;    // 0x18
    void* m_staticVars;  // 0x1C

    Geea_DBG_StaticMine(SCR* scr);
    ~Geea_DBG_StaticMine();
    static Geea_DBG_StaticMine* Create(SCR* scr);
    static void StaticInit();
    void Init(SCR* scr);
    long _Geea_DBG_StaticMine_Track();
    static long TRACK_Geea_DBG_StaticMine_Track(void* self, unsigned long);
    virtual Quest_LIB* Cast_Quest_LIB() {}
    virtual Ingredient_LIB* Cast_Ingredient_LIB() {}
    virtual Message_LIB* Cast_Message_LIB() {}
    virtual CheckPoint_LIB* Cast_CheckPoint_LIB() {}
    virtual Damage_LIB* Cast_Damage_LIB() {}
};

inline vector GDSM_PosOf(OBJ* o) { vector r; OBJ_PosGet_C(o, &r); return r; }
inline void GDSM_Disc(SCR* s, const vector& c, const vector& n, float r, unsigned long col) { DBG_RenderDisc_C(s, (MTH_tt_Vector3*)&c, (MTH_tt_Vector3*)&n, r, col); }
inline vector GDSM_Div(const vector& v, float f) { return vector(v.x / f, v.y / f, v.z / f); }

long Geea_DBG_StaticMine::_Geea_DBG_StaticMine_Track() {
    unsigned long col = COLOR_SetRGBA_C(0x80, 0x80, 0x80, 0x80);
    vector pos;
    vector up(0.0f, 0.0f, 1.0f);
    OBJ_PosGet_C(m_obj, &pos);
    DBG_RenderDisc_C(m_scr, &pos, &up, 6.9767437f, col);
    col = COLOR_SetRGBA_C(0xff, 0, 0, 0xb4);
    float r = MTH_FloatSqrt_C(4.0f);
    vector* p;
    vector* q;
    GDSM_Disc(m_scr,
        vector(p->x + q->x, p->y + q->y, (p = &GDSM_PosOf(m_obj))->z + (q = &GDSM_Div(vector(0.0f, 0.0f, 1.0f), 10.0f))->z),
        vector(0.0f, 0.0f, 1.0f), r, col);
    return 2;
}

void Geea_DBG_StaticMine_VecAssignForEmit(vector& a, const vector& b) { a = b; }

long Geea_DBG_StaticMine::TRACK_Geea_DBG_StaticMine_Track(void* self, unsigned long) {
    return ((Geea_DBG_StaticMine*)self)->_Geea_DBG_StaticMine_Track();
}

Geea_DBG_StaticMine::Geea_DBG_StaticMine(SCR* scr) : Geea_DBG_StaticMine_libs(scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
}

Geea_DBG_StaticMine::~Geea_DBG_StaticMine() {}

Geea_DBG_StaticMine* Geea_DBG_StaticMine::Create(SCR* scr) {
    return new Geea_DBG_StaticMine(scr);
}

void Geea_DBG_StaticMine::StaticInit() {
    Geea_DBG_StaticMine_libs::StaticInit();
}

void Geea_DBG_StaticMine::Init(SCR* scr) {}
