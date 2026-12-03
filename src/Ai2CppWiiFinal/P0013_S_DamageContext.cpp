#include "ai2cpp/scr2cpp.h"

struct S_DamageContext {
    long m_00, m_04, m_08, m_0c, m_10, m_14, m_18, m_1c, m_20, m_24, m_28, m_2c;
    float m_30, m_34, m_38, m_3c;
    long m_40, m_44, m_48, m_4c, m_50, m_54, m_58, m_5c, m_60;
    float m_64;
    long m_68, m_6c, m_70;
    S_DamageContext(const S_DamageContext& o);
};

S_DamageContext::S_DamageContext(const S_DamageContext& o) {
    m_00 = o.m_00; m_04 = o.m_04; m_08 = o.m_08; m_0c = o.m_0c;
    m_10 = o.m_10; m_14 = o.m_14; m_18 = o.m_18; m_1c = o.m_1c;
    m_20 = o.m_20; m_24 = o.m_24; m_28 = o.m_28; m_2c = o.m_2c;
    m_30 = o.m_30; m_34 = o.m_34; m_38 = o.m_38; m_3c = o.m_3c;
    m_40 = o.m_40; m_44 = o.m_44; m_48 = o.m_48; m_4c = o.m_4c;
    m_50 = o.m_50; m_54 = o.m_54; m_58 = o.m_58; m_5c = o.m_5c;
    m_60 = o.m_60; m_64 = o.m_64; m_68 = o.m_68; m_6c = o.m_6c;
    m_70 = o.m_70;
}
