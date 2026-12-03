#include "ai2cpp/interfaces.h"

// Packet P0084: Ingredient_LIB (interface class from interfaces.h; only the functions of this packet are defined here).

long Ingredient_LIB::LibIngredient_IsMinigameExited() {
    SCR2CPP_Context ctx(m_scr);
    return ((long*)m_ingrUnk8)[1];
}
