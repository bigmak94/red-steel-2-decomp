// Packet D0306: STR (wide-text natives) and CON loader callbacks, 80128C7C..8012A0E0.
#include "LyN/lyn.h"

struct LOA_tt_Ref { char pad0[4]; long f4; OBJ* f8; };

class CON;

extern char lbl_804A807C[0x480];
extern unsigned long lbl_8054DD80;
extern unsigned short* lbl_8054DE90;

// VM stack helpers
extern "C" long fn_8007E2C0();                  // pop long
extern "C" float fn_8007F238();                 // pop float
extern "C" MTH_tt_Vector3* fn_8007E678();       // pop vector*
extern "C" void fn_8007E434(long v);            // push long

extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // heap realloc
extern "C" long fn_8003C0FC(const char* s);                              // strlen
extern "C" int fn_8003C61C(wchar_t* buf, const wchar_t* fmt, ...);     // swprintf
extern "C" void fn_80279F00(long, long, unsigned short* text);
extern "C" void fn_80279E58(long, long, long);
extern "C" void* fn_8003101C(unsigned long loader, LOA_tt_Ref* ref, unsigned long* size, long a, long b, long c);
extern "C" long fn_801216E8(void* self, void* cur, long size);
extern "C" void fn_801217E8(void* self, unsigned long size);
extern "C" void fn_80128B0C(void* self, unsigned long kind);
extern "C" void fn_800312A4(unsigned long, void**, CON* (*)(LOA_tt_Ref*), OBJ*, long);

// stream readers: the cursor is a pointer variable that each read advances
extern "C" unsigned long fn_8002CCDC(void** cur, long kind, long flags, long extra);
extern "C" unsigned short fn_8002CC1C(void** cur, long kind, long flags);
extern "C" float fn_8002CE54(void** cur, long kind, long flags);
extern "C" void fn_8002CE84(void* dst, void** cur, long kind, long flags);
extern "C" void fn_8002D2B8(void* dst, void** cur, long kind, long flags);

void* LOA_pt_KeySearchAddress(unsigned long key, unsigned long idx);
void Priv_ReadDOEf32(float* f, void** cur, unsigned char mode, const char* name);
unsigned short* STD_wcscpy(unsigned short* d, const unsigned short* s);
long STR2_i_Create(long, unsigned short*, MTH_tt_Vector3*, long, float, long, long, long);

static inline unsigned long RdU32(void** c) { return fn_8002CCDC(c, 2, 0, 0); }
static inline unsigned short RdU16(void** c) { return fn_8002CC1C(c, 2, 0); }
static inline float RdF32(void** c) { return fn_8002CE54(c, 2, 0); }

class CON {
public:
    virtual ~CON();
    static CON* spo_GetNewCONInstance(OBJ* o, long which, MDF* m);
    static CON* p_Callback_LoadCON(LOA_tt_Ref* ref);
    long Load(OBJ* o, unsigned long ul, void** pp);
    void AfterLoading();

    unsigned long flags4;                // 0x04 (vptr at 0x00)
    unsigned short u08;                  // 0x08
    char pad0a[0x16];                    // 0x0A..0x1F
    unsigned long f20;                   // 0x20
    char* sub24;                         // 0x24 (sub-object, fields addressed by offset)
};

#define SUB_F(o)   (*(float*)(self->sub24 + (o)))
#define SUB_U16(o) (*(unsigned short*)(self->sub24 + (o)))
#define SUB_U32(o) (*(unsigned long*)(self->sub24 + (o)))
#define SUB_V(o)   (self->sub24 + (o))

extern "C" long fn_80128C7C() {
    return 0x10;
}

CON* CON::p_Callback_LoadCON(LOA_tt_Ref* ref) {
    void* spC;
    unsigned long sp8;
    spC = fn_8003101C(lbl_8054DD80, ref, &sp8, 0, 0, -1);
    if (spC == 0) {
        return 0;
    }
    CON* self = CON::spo_GetNewCONInstance(ref->f8, 1, 0);
    spC = (void*)fn_801216E8(self, spC, ref->f4);
    if (spC == 0) {
        delete self;
        return 0;
    }
    self->f20 = RdU32(&spC);
    unsigned long type = RdU32(&spC);
    fn_80128B0C(self, type);
    SUB_U32(0x0C) = RdU32(&spC);
    SUB_U16(0x14) = (unsigned short)(RdU16(&spC) | 2);
    SUB_U16(0x16) = RdU16(&spC);
    unsigned long v18 = RdU32(&spC);
    if (v18 != 0) {
        SUB_U32(0x18) = v18;
    } else {
        SUB_U32(0x18) = 0;
    }
    unsigned long v1c = RdU32(&spC);
    if (v1c != 0) {
        SUB_U32(0x1C) = v1c;
    } else {
        SUB_U32(0x1C) = 0;
    }
    fn_8002CE84(SUB_V(0x2C), &spC, 2, 0);
    fn_8002CE84(SUB_V(0x38), &spC, 2, 0);

    switch (type) {
    case 0:
        SUB_F(0x90) = RdF32(&spC);
        SUB_F(0x94) = RdF32(&spC);
        break;
    case 2:
        SUB_U16(0x90) = RdU16(&spC);
        SUB_U16(0x92) = RdU16(&spC);
        SUB_F(0x94) = RdF32(&spC);
        SUB_F(0x98) = RdF32(&spC);
        if (self->u08 >= 0xD) {
            SUB_F(0x9C) = RdF32(&spC);
            SUB_F(0xA0) = RdF32(&spC);
            SUB_F(0xA4) = RdF32(&spC);
        } else {
            SUB_F(0x9C) = 0.0f;
            SUB_F(0xA0) = 0.0f;
            SUB_F(0xA4) = 0.0f;
        }
        break;
    case 6:
        SUB_F(0x90) = RdF32(&spC);
        SUB_F(0x94) = RdF32(&spC);
        break;
    case 8:
        SUB_U16(0x90) = RdU16(&spC);
        SUB_U16(0x16) = RdU16(&spC);
        SUB_F(0x94) = RdF32(&spC);
        SUB_F(0x98) = RdF32(&spC);
        SUB_F(0x9C) = RdF32(&spC);
        SUB_F(0xA0) = RdF32(&spC);
        SUB_F(0xA4) = RdF32(&spC);
        if (self->u08 >= 0xE) {
            SUB_F(0xA8) = RdF32(&spC);
            SUB_F(0xAC) = RdF32(&spC);
            SUB_U32(0xB0) = RdU32(&spC);
        }
        SUB_U32(0xB4) = RdU32(&spC);
        SUB_F(0xB8) = RdF32(&spC);
        SUB_F(0xBC) = RdF32(&spC);
        break;
    case 9:
        SUB_U16(0x90) = RdU16(&spC);
        SUB_U16(0x16) = RdU16(&spC);
        fn_8002CE84(SUB_V(0x94), &spC, 2, 0);
        SUB_F(0xA0) = RdF32(&spC);
        SUB_F(0xA4) = RdF32(&spC);
        SUB_F(0xA8) = RdF32(&spC);
        SUB_F(0xAC) = RdF32(&spC);
        SUB_F(0xB0) = RdF32(&spC);
        SUB_F(0xB4) = RdF32(&spC);
        SUB_F(0xB8) = RdF32(&spC);
        SUB_F(0xBC) = RdF32(&spC);
        SUB_F(0xC0) = RdF32(&spC);
        SUB_F(0xC4) = RdF32(&spC);
        SUB_F(0xC8) = RdF32(&spC);
        SUB_F(0xCC) = RdF32(&spC);
        SUB_U32(0xD0) = RdU32(&spC);
        SUB_F(0xD4) = RdF32(&spC);
        break;
    case 1:
        SUB_U16(0x90) = RdU16(&spC);
        SUB_U16(0x16) = RdU16(&spC);
        SUB_U32(0x94) = RdU32(&spC);
        SUB_U32(0x98) = RdU32(&spC);
        SUB_U32(0x9C) = RdU32(&spC);
        SUB_U32(0xA0) = RdU32(&spC);
        SUB_U32(0xA4) = RdU32(&spC);
        SUB_U32(0xA8) = RdU32(&spC);
        SUB_F(0xAC) = RdF32(&spC);
        SUB_F(0xB0) = RdF32(&spC);
        SUB_F(0xB4) = RdF32(&spC);
        SUB_F(0xB8) = RdF32(&spC);
        SUB_F(0xBC) = RdF32(&spC);
        SUB_F(0xC0) = RdF32(&spC);
        SUB_F(0xC4) = RdF32(&spC);
        SUB_F(0xC8) = RdF32(&spC);
        SUB_F(0xCC) = RdF32(&spC);
        SUB_F(0xD0) = RdF32(&spC);
        SUB_F(0xD4) = RdF32(&spC);
        SUB_F(0xD8) = RdF32(&spC);
        SUB_F(0xDC) = RdF32(&spC);
        SUB_F(0xE0) = RdF32(&spC);
        SUB_F(0xE4) = RdF32(&spC);
        SUB_F(0xE8) = RdF32(&spC);
        SUB_F(0xEC) = RdF32(&spC);
        SUB_F(0xF0) = RdF32(&spC);
        SUB_F(0xF4) = RdF32(&spC);
        SUB_F(0xF8) = RdF32(&spC);
        SUB_U32(0xFC) = RdU32(&spC);
        SUB_F(0x100) = RdF32(&spC);
        SUB_F(0x104) = RdF32(&spC);
        SUB_F(0x108) = RdF32(&spC);
        SUB_U32(0x10C) = RdU32(&spC);
        SUB_F(0x110) = RdF32(&spC);
        SUB_F(0x114) = RdF32(&spC);
        SUB_F(0x118) = RdF32(&spC);
        SUB_U32(0x11C) = RdU32(&spC);
        SUB_F(0x120) = RdF32(&spC);
        SUB_F(0x124) = RdF32(&spC);
        SUB_F(0x128) = RdF32(&spC);
        SUB_U32(0x12C) = RdU32(&spC);
        SUB_F(0x130) = RdF32(&spC);
        SUB_F(0x134) = RdF32(&spC);
        SUB_F(0x138) = RdF32(&spC);
        SUB_U32(0x13C) = RdU32(&spC);
        SUB_F(0x140) = RdF32(&spC);
        SUB_F(0x144) = RdF32(&spC);
        SUB_F(0x148) = RdF32(&spC);
        SUB_U32(0x14C) = RdU32(&spC);
        SUB_F(0x150) = RdF32(&spC);
        SUB_F(0x154) = RdF32(&spC);
        SUB_F(0x158) = RdF32(&spC);
        fn_8002D2B8(SUB_V(0x1CC), &spC, 2, 0);
        fn_8002CE84(SUB_V(0x20C), &spC, 2, 0);
        fn_8002CE84(SUB_V(0x218), &spC, 2, 0);
        SUB_U32(0x1BC) = RdU32(&spC);
        SUB_F(0x1C0) = RdF32(&spC);
        SUB_F(0x1C4) = RdF32(&spC);
        SUB_F(0x1C8) = RdF32(&spC);
        break;
    }
    SUB_F(0x24) = RdF32(&spC);
    SUB_F(0x28) = RdF32(&spC);
    Priv_ReadDOEf32(0, &spC, 1, 0);
    self->flags4 &= 0xBFFFFFFF;
    fn_801217E8(self, ref->f4);
    return self;
}

long CON::Load(OBJ* o, unsigned long ul, void** pp) {
    fn_800312A4(ul, pp, &CON::p_Callback_LoadCON, o, 0);
    return 1;
}

void CON::AfterLoading() {
    if ((flags4 & 0x40000000) == 0) {
        unsigned long key18 = *(unsigned long*)(sub24 + 0x18);
        if (key18 != 0) {
            void* p = LOA_pt_KeySearchAddress(key18, 0);
            unsigned long v;
            if (p != 0) {
                v = *(unsigned long*)p;
            } else {
                v = 0;
            }
            *(unsigned long*)(sub24 + 0x18) = v;
        }
        unsigned long key1c = *(unsigned long*)(sub24 + 0x1C);
        if (key1c != 0) {
            void* p = LOA_pt_KeySearchAddress(key1c, 0);
            unsigned long v;
            if (p != 0) {
                v = *(unsigned long*)p;
            } else {
                v = 0;
            }
            *(unsigned long*)(sub24 + 0x1C) = v;
        }
        flags4 |= 0x40000000;
    }
}

extern "C" void fn_801299CC() {
}

// Wide-string builder: widens the bytes of a VM string into the heap buffer lbl_8054DE90 and returns it.
extern "C" unsigned short* fn_801299D0(const char* s) {
    unsigned long n = fn_8003C0FC(s) + 1;
    lbl_8054DE90 = (unsigned short*)fn_800404E8(lbl_804A807C, lbl_8054DE90, n << 1);
    for (unsigned long i = 0; i < n; i++) {
        ((short*)lbl_8054DE90)[i] = (signed char)s[i];
    }
    return lbl_8054DE90;
}

extern "C" char* fn_80129A48(char* pc) {
    float f = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    unsigned short* text = fn_801299D0((const char*)fn_8007E2C0());
    fn_8007E434(STR2_i_Create(-1, text, v, -1, f, 0, -1, 0));
    return pc + 4;
}

long STR_Display_W_C(unsigned short* text, MTH_tt_Vector3* v, float f) {
    return STR2_i_Create(-1, text, v, -1, f, 0, -1, 0);
}

extern "C" char* fn_80129ADC(char* pc) {
    float f = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    unsigned short* text = (unsigned short*)fn_8007E2C0();
    fn_8007E434(STR_Display_W_C(text, v, f));
    return pc + 4;
}

extern "C" char* fn_80129B4C(char* pc) {
    MTH_tt_Vector3* v;
    float f;
    long p1;
    p1 = fn_8007E2C0();
    f = fn_8007F238();
    v = fn_8007E678();
    unsigned short* text = fn_801299D0((const char*)fn_8007E2C0());
    fn_8007E434(STR2_i_Create(-1, text, v, -1, f, p1, -1, 0));
    return pc + 4;
}

extern "C" char* fn_80129BC8(char* pc) {
    MTH_tt_Vector3* v;
    float f;
    long p1;
    p1 = fn_8007E2C0();
    f = fn_8007F238();
    v = fn_8007E678();
    unsigned short* text = (unsigned short*)fn_8007E2C0();
    fn_8007E434(STR2_i_Create(-1, text, v, -1, f, p1, -1, 0));
    return pc + 4;
}

extern "C" char* fn_80129C40(char* pc) {
    MTH_tt_Vector3* v;
    float f;
    long p1;
    p1 = fn_8007E2C0();
    f = fn_8007F238();
    v = fn_8007E678();
    unsigned short* text = fn_801299D0((const char*)fn_8007E2C0());
    fn_8007E434(STR2_i_Create(-1, text, v, -1, f, 0, -1, p1));
    return pc + 4;
}

extern "C" char* fn_80129CBC(char* pc) {
    MTH_tt_Vector3* v;
    float f;
    long p1;
    p1 = fn_8007E2C0();
    f = fn_8007F238();
    v = fn_8007E678();
    unsigned short* text = (unsigned short*)fn_8007E2C0();
    fn_8007E434(STR2_i_Create(-1, text, v, -1, f, 0, -1, p1));
    return pc + 4;
}

extern "C" char* fn_80129D34(char* pc) {
    long p3, p2, p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    fn_80279F00(p3, p2, fn_801299D0((const char*)p1));
    return pc + 4;
}

void STR_InsText_W_C(long a, long b, unsigned short* text) {
    fn_80279F00(a, b, text);
}

extern "C" char* fn_80129D94(char* pc) {
    long p3, p2, p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    STR_InsText_W_C(p3, p2, (unsigned short*)p1);
    return pc + 4;
}

extern "C" char* fn_80129DE0(char* pc) {
    long p3, p2, p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    fn_80279E58(p3, p2, p1);
    return pc + 4;
}

void STR_InsInt_C(long a, long b, long value) {
    unsigned short buf[64];
    fn_8003C61C((wchar_t*)buf, L"%d", value);
    fn_80279F00(a, b, buf);
}

extern "C" char* fn_80129E78(char* pc) {
    long value = fn_8007E2C0();
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    STR_InsInt_C(a, b, value);
    return pc + 4;
}

void STR_InsHexa_C(long a, long b, long value) {
    unsigned short buf[64];
    fn_8003C61C((wchar_t*)buf, L"%X", value);
    fn_80279F00(a, b, buf);
}

extern "C" char* fn_80129F2C(char* pc) {
    long value = fn_8007E2C0();
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    STR_InsHexa_C(a, b, value);
    return pc + 4;
}

void STR_InsFloat_C(long a, long b, float f, long fmt) {
    unsigned short fmtbuf[16];
    unsigned short buf[68];
    if (fmt == -1) {
        STD_wcscpy(fmtbuf, (const unsigned short*)L"%f");
    } else {
        fn_8003C61C((wchar_t*)fmtbuf, L"%%.%df", fmt);
    }
    fn_8003C61C((wchar_t*)buf, (const wchar_t*)fmtbuf, f);
    fn_80279F00(a, b, buf);
}

extern "C" char* fn_8012A01C(char* pc) {
    long a, b, fmt;
    float f;
    fmt = fn_8007E2C0();
    f = fn_8007F238();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    STR_InsFloat_C(a, b, f, fmt);
    return pc + 4;
}

void STR_InsVector_C(long a, long b, MTH_tt_Vector3* v) {
    unsigned short buf[64];
    fn_8003C61C((wchar_t*)buf, L"(%.3f, %.3f, %.3f)", v->x, v->y, v->z);
    fn_80279F00(a, b, buf);
}
