#include "ai2cpp/scr2cpp.h"

struct SCR_tt_Trigger_ { char data[0xE0]; };
struct ViD_tt_Stock_ {
    long w0, w1, w2, w3, w4;
    float f0, f1, f2, f3, f4;
    long x0, x1, x2, x3, x4, x5, x6, x7, x8, x9;
    MTH_tt_Vector3 v0, v1, v2, v3, v4;
};
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* trig);
void SCR_CallTrigger_C(SCR_tt_Trigger_* trig);
long SCR_GetObjFromTrigger_C(SCR_tt_Trigger_* trig);
void SCR_TriggerGetStock_C(SCR_tt_Trigger_* trig, ViD_tt_Stock_* stk);
void SCR_TriggerSetStock_C(SCR_tt_Trigger_* trig, ViD_tt_Stock_* stk);
long OBJ_GetModifier(SCR* scr, object a, object b, unsigned long mask);

extern unsigned long lbl_1_bss_A30;

class Quest_LIB : public virtual SCR2CPP_Root {
public:
    Quest_LIB();
    virtual ~Quest_LIB();
    virtual long QuestIngredient_ManageInputTrigger();
    virtual void QuestIngredient_Used(long);
    virtual void QuestIngredient_QuestCompleted();
    virtual void Quest_Lib_Init();
    virtual void Quest_Lib_Ingredients_CallTrigger(SCR_tt_Trigger_ trig, unsigned long, long);
    virtual void QuestIngredient_Do(long, long);
    virtual void QuestIngredient_DoAction(long, long);
    static void StaticInit();
    void Init(SCR* scr);
    long m_questUnk8;   // +0x8
};

// ctor, vtable: __ct__9Quest_LIBFv
Quest_LIB::Quest_LIB() {}

// __dt__9Quest_LIBFv
Quest_LIB::~Quest_LIB() {}

long Quest_LIB::QuestIngredient_ManageInputTrigger() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

void Quest_LIB::QuestIngredient_Used(long) {
    SCR2CPP_Context ctx(m_scr);
}

void Quest_LIB::QuestIngredient_QuestCompleted() {
    SCR2CPP_Context ctx(m_scr);
}

void Quest_LIB::Quest_Lib_Init() {
    SCR2CPP_Context ctx(m_scr);
    QuestIngredient_ManageInputTrigger();
}

void Quest_LIB::Quest_Lib_Ingredients_CallTrigger(SCR_tt_Trigger_ trig, unsigned long ul, long l) {
    SCR2CPP_Context ctx(m_scr);
    if (SCR_IsValidTrigger_C(&trig)) {
        long h = SCR_GetObjFromTrigger_C(&trig);
        if (h != 0 && OBJ_GetModifier(m_scr, *(object*)&m_obj, *(object*)&h, lbl_1_bss_A30) != 0) {
            ViD_tt_Stock_ s2;
            ViD_tt_Stock_ stk;
            SCR_TriggerGetStock_C(&trig, &stk);
            s2.w0 = stk.w0;
            s2.w1 = stk.w1;
            s2.w2 = stk.w2;
            s2.w3 = stk.w3;
            s2.w4 = stk.w4;
            s2.f0 = stk.f0;
            s2.f1 = stk.f1;
            s2.f2 = stk.f2;
            s2.f3 = stk.f3;
            s2.f4 = stk.f4;
            s2.x0 = stk.x0;
            s2.x1 = stk.x1;
            s2.x2 = stk.x2;
            s2.x3 = stk.x3;
            s2.x4 = stk.x4;
            s2.x5 = stk.x5;
            s2.x6 = stk.x6;
            s2.x7 = stk.x7;
            s2.x8 = stk.x8;
            s2.x9 = stk.x9;
            *(vector*)&s2.v0 = *(vector*)&stk.v0;
            *(vector*)&s2.v1 = *(vector*)&stk.v1;
            *(vector*)&s2.v2 = *(vector*)&stk.v2;
            *(vector*)&s2.v3 = *(vector*)&stk.v3;
            *(vector*)&s2.v4 = *(vector*)&stk.v4;
            s2.w2 = l;
            s2.w4 = ul;
            SCR_TriggerSetStock_C(&trig, &s2);
            SCR_CallTrigger_C(&trig);
            return;
        }
        SCR_CallTrigger_C(&trig);
    }
}

void Quest_LIB::QuestIngredient_Do(long, long) {
    SCR2CPP_Context ctx(m_scr);
}

void Quest_LIB::QuestIngredient_DoAction(long a, long b) {
    SCR2CPP_Context ctx(m_scr);
    QuestIngredient_Do(a, b);
}

void Quest_LIB::StaticInit() {
    lbl_1_bss_A30 = 0x1d300169;
}

void Quest_LIB::Init(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
}
