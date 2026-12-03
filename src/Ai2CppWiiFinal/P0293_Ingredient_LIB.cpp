#include "ai2cpp/interfaces.h"

struct SNK;
struct SCR_tt_ProcedureList_;
SNK* OBJ_MDFGet_C(OBJ* obj, long a, long b);
void SND_Play_C(SNK* snk, long h, OBJ* emitter, long flags);
long SCR_ObjMe_C();
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long flags);
void* SCR_go_GetLibVars(SCR* scr, SCR_tt_ProcedureList_* list);

// m_ingrUnk8 (+0x8) holds a pointer to a long flag block (see P0085_Ingredient_LIB.cpp).

void Ingredient_LIB::LibIngredient_PlaySnapSound() {
    SCR2CPP_Context ctx(m_scr);
    SNK* snd = OBJ_MDFGet_C(m_obj, 0x16, 0);
    if (snd != 0) {
        if (((long*)m_ingrUnk8)[2] != -1) {
            SND_Play_C(snd, ((long*)m_ingrUnk8)[2], (OBJ*)SCR_ObjMe_C(), 0);
        }
    }
}

void Ingredient_LIB::LibIngredient_Hit() {
    SCR2CPP_Context ctx(m_scr);
}

long Ingredient_LIB::LibIngredient_IsSnapNeeded() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long Ingredient_LIB::LibIngredient_IsNewSnapNeeded() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long Ingredient_LIB::LibIngredient_IsAutoSnapNeeded() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

long Ingredient_LIB::LibIngredient_IsManualSnapAllowed() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

long Ingredient_LIB::LibIngredient_IsSnapOnExitNeeded() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long Ingredient_LIB::LibIngredient_IsPosLockNeeded() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long Ingredient_LIB::LibIngredient_IsCamSnapNeeded() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long Ingredient_LIB::LibIngredient_IsCamLockNeeded() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long Ingredient_LIB::LibIngredient_IsSlashNeeded() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long Ingredient_LIB::LibIngredient_IsShootNeeded() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long Ingredient_LIB::LibIngredient_IsMagnumNeeded() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long Ingredient_LIB::LibIngredient_IsLiftNeeded() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long Ingredient_LIB::LibIngredient_GetWMPAnimType() {
    SCR2CPP_Context ctx(m_scr);
    return -1;
}

long Ingredient_LIB::LibIngredient_GetSide() {
    SCR2CPP_Context ctx(m_scr);
    return -1;
}

vector Ingredient_LIB::LibIngredient_GetSnapPos() {
    SCR2CPP_Context ctx(m_scr);
    vector r(0.0f, 0.0f, 0.0f);
    return r;
}

object Ingredient_LIB::LibIngredient_GetSnapObj() {
    SCR2CPP_Context ctx(m_scr);
    object r;
    return r;
}

vector Ingredient_LIB::LibIngredient_GetSnapSight() {
    SCR2CPP_Context ctx(m_scr);
    vector r(0.0f, 0.0f, 0.0f);
    return r;
}

long Ingredient_LIB::LibIngredient_IsComplete() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

long Ingredient_LIB::LibIngredient_IsValidForExit() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

void Ingredient_LIB::LibIngredient_MinigameStart() {
    SCR2CPP_Context ctx(m_scr);
    LibIngredient_PlaySnapSound();
}

void Ingredient_LIB::LibIngredient_MinigameStop() {
    SCR2CPP_Context ctx(m_scr);
}

void Ingredient_LIB::LibIngredient_MinigameEnter() {
    SCR2CPP_Context ctx(m_scr);
    LibIngredient_PlaySnapSound();
}

void Ingredient_LIB::LibIngredient_MinigameExit() {
    SCR2CPP_Context ctx(m_scr);
}

void Ingredient_LIB::LibIngredient_DisplayHint(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
}

float Ingredient_LIB::LibIngredient_GetSnapSpeed() {
    SCR2CPP_Context ctx(m_scr);
    float r = 7.0f;
    return r;
}

long Ingredient_LIB::LibIngredient_IsAnimControllNeeded() {
    SCR2CPP_Context ctx(m_scr);
    return 0;
}

Ingredient_LIB::Ingredient_LIB() {}

Ingredient_LIB::~Ingredient_LIB() {}

void Ingredient_LIB::StaticInit() {}

void Ingredient_LIB::Init(SCR* scr) {
    m_ingrUnk8 = (long)SCR_go_GetLibVars(scr, (SCR_tt_ProcedureList_*)LOA_pt_KeySearchRealAddress(0x1a3039f9, 0));
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
}
