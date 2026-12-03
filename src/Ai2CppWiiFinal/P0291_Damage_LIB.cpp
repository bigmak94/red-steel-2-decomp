#include "ai2cpp/damage.h"
#include "ai2cpp/interfaces.h"

#pragma push
#pragma warning off (10184)

// Damage_LIB methods (interface class declared in interfaces.h).

void Damage_LIB::Actor_TakeDamage(S_DamageContext ctx) {
    SCR2CPP_Context guard(m_scr);
}

void Damage_LIB::Actor_DamageContext_Reset(S_DamageContext& ctx) {
    SCR2CPP_Context guard(m_scr);
}

// NONMATCHING: 66% by-value S_DamageContext copy is inlined in the original (word loads then stores), ours differs in copy/frame layout
void Damage_LIB::Actor_TakeDamageValue(long value) {
    SCR2CPP_Context guard(m_scr);
    S_DamageContext d;
    Actor_DamageContext_Reset(d);
    d.f38 = (float)value;
    S_DamageContext tmp;
    unsigned long* s = (unsigned long*)&d;
    unsigned long* t = (unsigned long*)&tmp;
    unsigned long w0 = s[0], w1 = s[1], w2 = s[2], w3 = s[3], w4 = s[4], w5 = s[5], w6 = s[6], w7 = s[7];
    unsigned long w8 = s[8], w9 = s[9], wa = s[10], wb = s[11], wc = s[12], wd = s[13], we = s[14], wf = s[15];
    t[0] = w0; t[1] = w1; t[2] = w2; t[3] = w3; t[4] = w4; t[5] = w5; t[6] = w6; t[7] = w7;
    t[8] = w8; t[9] = w9; t[10] = wa; t[11] = wb; t[12] = wc; t[13] = wd; t[14] = we; t[15] = wf;
    Actor_TakeDamage(tmp);
}

Damage_LIB::Damage_LIB() {}

Damage_LIB::~Damage_LIB() {}

void Damage_LIB::StaticInit() {}

void Damage_LIB::Init(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
}

#pragma pop
