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

// The by-value S_DamageContext argument is copied inline by the original (all words loaded, then stored).
// Reproduced with an explicit word copy and a call through a view of the vtable (slot +0xc =
// Damage_LIB::Actor_TakeDamage(S_DamageContext); a by-value struct is passed as a pointer to the copy).
struct DL_DC_POD { long w00, w04, w08, w0C, w10, w14, w18, w1C, w20, w24, w28, w2C; float f30, f34, f38, f3C; long v40, v44, v48, v4C, v50, v54, v58, v5C, v60; float f64; long w68, w6C, w70; };
class DL_TakeDamageV : public virtual SCR2CPP_Root { public: virtual void vf0(); virtual void Actor_TakeDamagePOD(DL_DC_POD* ctx); };
inline __attribute__((always_inline)) void DL_DC_Copy(DL_DC_POD* d, const DL_DC_POD* s) {
    long tw00 = *(volatile long*)&s->w00;
    long tw04 = s->w04;
    long tw08 = s->w08;
    long tw0C = s->w0C;
    long tw10 = s->w10;
    long tw14 = s->w14;
    long tw18 = s->w18;
    long tw1C = s->w1C;
    long tw20 = s->w20;
    long tw24 = s->w24;
    long tw28 = s->w28;
    long tw2C = s->w2C;
    float tf30 = s->f30;
    float tf34 = s->f34;
    float tf38 = s->f38;
    float tf3C = s->f3C;
    long tv40 = s->v40;
    long tv44 = s->v44;
    long tv48 = s->v48;
    long tv4C = s->v4C;
    long tv50 = s->v50;
    long tv54 = s->v54;
    long tv58 = s->v58;
    long tv5C = s->v5C;
    long tv60 = s->v60;
    float tf64 = s->f64;
    long tw68 = s->w68;
    long tw6C = s->w6C;
    long tw70 = s->w70;
    d->w00 = tw00;
    d->w04 = tw04;
    d->w08 = tw08;
    d->w0C = tw0C;
    d->w10 = tw10;
    d->w14 = tw14;
    d->w18 = tw18;
    d->w1C = tw1C;
    d->w20 = tw20;
    d->w24 = tw24;
    d->w28 = tw28;
    d->w2C = tw2C;
    d->f30 = tf30;
    d->f34 = tf34;
    d->f38 = tf38;
    d->f3C = tf3C;
    d->v40 = tv40;
    d->v44 = tv44;
    d->v48 = tv48;
    d->v4C = tv4C;
    d->v50 = tv50;
    d->v54 = tv54;
    d->v58 = tv58;
    d->v5C = tv5C;
    d->v60 = tv60;
    d->f64 = tf64;
    d->w68 = tw68;
    d->w6C = tw6C;
    d->w70 = tw70;
}

void Damage_LIB::Actor_TakeDamageValue(long value) {
    SCR2CPP_Context guard(m_scr);
    S_DamageContext d;
    float fv;
    Actor_DamageContext_Reset(d);
    fv = (float)value;
    d.f38 = fv;
    {
        DL_DC_POD tmp;
        DL_DC_Copy(&tmp, (DL_DC_POD*)&d);
        ((DL_TakeDamageV*)this)->Actor_TakeDamagePOD(&tmp);
    }
}
// keeps the out-of-line S_DamageContext copy constructor emitted in this unit like the original
void P0291_DCUse(S_DamageContext);
static void P0291_DCEmit(S_DamageContext* d) { P0291_DCUse(*d); }

Damage_LIB::Damage_LIB() {}

Damage_LIB::~Damage_LIB() {}

void Damage_LIB::StaticInit() {}

void Damage_LIB::Init(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
}

#pragma pop
