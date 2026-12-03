#include "ai2cpp/interfaces.h"

// Ingredient_LIB helpers (the m_ingrUnk8 field at +0x8 holds a pointer to a long flag block)

long Ingredient_LIB::LibIngredient_IsMinigameStarted() {
    SCR2CPP_Context ctx(m_scr);
    return *(long*)m_ingrUnk8;
}

void Ingredient_LIB::LibIngredient_SetMinigameStarted(long v) {
    SCR2CPP_Context ctx(m_scr);
    *(long*)m_ingrUnk8 = v;
}

void Ingredient_LIB::LibIngredient_SetMinigameExited(long v) {
    SCR2CPP_Context ctx(m_scr);
    ((long*)m_ingrUnk8)[1] = v;
}
