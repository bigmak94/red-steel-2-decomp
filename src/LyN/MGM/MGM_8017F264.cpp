// Script API: MGM (menu/GUI object) natives and _C functions, 0x8017F264-0x8017FA88.
// Natives pop their arguments last first, call a virtual method of the object returned by fn_8038FAE0,
// push the result if any, then return pc + 4. Virtual slot index = (vtable offset - 8) / 4.
#include "LyN/lyn.h"

extern "C" void* fn_8038FAE0();                      // MGM manager object
extern "C" long fn_8007E2C0();                       // pop long
extern "C" float fn_8007F238();                      // pop float
extern "C" void fn_8007E434(long v);                 // push long

// script float stack: data base, entry table, data byte offset, entry count (IO_8007F18C.cpp)
extern char* lbl_8054DE18;
extern char** lbl_8054DE1C;
extern long lbl_8054DE20;
extern long lbl_8054DE24;

struct MGM_Vt_ {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void SetVisibility(bool v);                                                   // +0x1c
    virtual void SetActive(bool v);                                                       // +0x20
    virtual void f7();
    virtual void f8();
    virtual long IsActive();                                                              // +0x2c
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void SetTo30fps(bool v);                                                      // +0x3c
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void SetCurrentStackFromID(long id);                                          // +0x6c
    virtual void f26();
    virtual void PushPageFromName(char* name, bool b, long c);                            // +0x74
    virtual void PushPageFromID(long a, bool b, long c);                                  // +0x78
    virtual void PopPage(bool a, long b, bool c);                                         // +0x7c
    virtual void PopAll(long a);                                                          // +0x80
    virtual void f31();
    virtual void SetActiveController(long a, bool b);                                     // +0x88
    virtual void BindMagmaBoutonToJoystick(long a, long b);                               // +0x8c
    virtual void f34();
    virtual void f35();
    virtual void f36(long a, float b, float c);                                           // +0x98
    virtual void f37(long a, long b);                                                     // +0x9c
    virtual void f38(long a, long b);                                                     // +0xa0
    virtual long GetViewportWidth();                                                      // +0xa4
    virtual long GetViewportHeight();                                                     // +0xa8
    virtual void SetIntProperty(long a, long b, long c, long d, long e);                  // +0xac
    virtual void SetFloatProperty(float v, long a, long b, long c, long d);               // +0xb0
    virtual void SetStringProperty(long a, long b, long c, char* s, long d);              // +0xb4
    virtual void SetWStringProperty(long a, long b, long c, unsigned short* s, long d);   // +0xb8
    virtual long GetIntProperty(long a, long b, long c);                                  // +0xbc
    virtual float GetFloatProperty(long a, long b, long c);                               // +0xc0
    virtual long f47(long a);                                                             // +0xc4
    virtual long GetObjectIDFromString(char* s);                                          // +0xc8
};

long MGM_GetObjectIDFromString_C(char* s) {
    return ((MGM_Vt_*)fn_8038FAE0())->GetObjectIDFromString(s);
}

void MGM_PushPageFromID_C(long a, long b, long c) {
    ((MGM_Vt_*)fn_8038FAE0())->PushPageFromID(a, b != 0, c);
}

void MGM_PushPageFromName_C(char* name, long b, long c) {
    ((MGM_Vt_*)fn_8038FAE0())->PushPageFromName(name, b != 0, c);
}

void MGM_PopPage_C(long a, long b, long c) {
    ((MGM_Vt_*)fn_8038FAE0())->PopPage(a != 0, b, c != 0);
}

void MGM_PopAll_C(long a) {
    ((MGM_Vt_*)fn_8038FAE0())->PopAll(a);
}

void MGM_BindMagmaBoutonToJoystick_C(long a, long b) {
    ((MGM_Vt_*)fn_8038FAE0())->BindMagmaBoutonToJoystick(a, b);
}

void MGM_SetActiveController_C(long a, long b) {
    ((MGM_Vt_*)fn_8038FAE0())->SetActiveController(a, b != 0);
}

void MGM_SetActive_C(long a) {
    ((MGM_Vt_*)fn_8038FAE0())->SetActive(a != 0);
}

void MGM_SetVisibility_C(long a) {
    ((MGM_Vt_*)fn_8038FAE0())->SetVisibility(a != 0);
}

long MGM_GetViewportWidth_C() {
    return ((MGM_Vt_*)fn_8038FAE0())->GetViewportWidth();
}

long MGM_GetViewportHeight_C() {
    return ((MGM_Vt_*)fn_8038FAE0())->GetViewportHeight();
}

void MGM_SetTo30fps_C(long a) {
    bool v = (a != 0) ? true : false;
    ((MGM_Vt_*)fn_8038FAE0())->SetTo30fps(v);
}

void MGM_SetCurrentStackFromID_C(long a) {
    ((MGM_Vt_*)fn_8038FAE0())->SetCurrentStackFromID(a);
}

long MGM_IsActive_C() {
    return ((MGM_Vt_*)fn_8038FAE0())->IsActive();
}

extern "C" char* fn_8017F614(char* pc) {
    float b;
    float a;
    a = fn_8007F238();
    b = fn_8007F238();
    long c = fn_8007E2C0();
    ((MGM_Vt_*)fn_8038FAE0())->f36(c, b, a);
    return pc + 4;
}

extern "C" char* fn_8017F688(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    ((MGM_Vt_*)fn_8038FAE0())->f37(b, a);
    return pc + 4;
}

extern "C" char* fn_8017F6E0(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    ((MGM_Vt_*)fn_8038FAE0())->f38(b, a);
    return pc + 4;
}

extern "C" char* fn_8017F738(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    long c = fn_8007E2C0();
    long d = fn_8007E2C0();
    long e = fn_8007E2C0();
    ((MGM_Vt_*)fn_8038FAE0())->SetIntProperty(e, d, c, b, a);
    return pc + 4;
}

extern "C" char* fn_8017F7B4(char* pc) {
    long a = fn_8007E2C0();
    float b = fn_8007F238();
    long c = fn_8007E2C0();
    long d = fn_8007E2C0();
    long e = fn_8007E2C0();
    ((MGM_Vt_*)fn_8038FAE0())->SetFloatProperty(b, e, d, c, a);
    return pc + 4;
}

extern "C" char* fn_8017F838(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    long c = fn_8007E2C0();
    long d = fn_8007E2C0();
    long e = fn_8007E2C0();
    ((MGM_Vt_*)fn_8038FAE0())->SetStringProperty(e, d, c, (char*)b, a);
    return pc + 4;
}

extern "C" char* fn_8017F8B4(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    long c = fn_8007E2C0();
    long d = fn_8007E2C0();
    long e = fn_8007E2C0();
    ((MGM_Vt_*)fn_8038FAE0())->SetWStringProperty(e, d, c, (unsigned short*)b, a);
    return pc + 4;
}

extern "C" char* fn_8017F930(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    long c = fn_8007E2C0();
    fn_8007E434(((MGM_Vt_*)fn_8038FAE0())->GetIntProperty(c, b, a));
    return pc + 4;
}

extern "C" char* fn_8017F998(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    long c = fn_8007E2C0();
    float v = ((MGM_Vt_*)fn_8038FAE0())->GetFloatProperty(c, b, a);
    *(float*)(lbl_8054DE18 + lbl_8054DE20) = v;
    lbl_8054DE1C[lbl_8054DE24++] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE20 += 4;
    return pc + 4;
}

extern "C" char* fn_8017FA38(char* pc) {
    long a = fn_8007E2C0();
    fn_8007E434(((MGM_Vt_*)fn_8038FAE0())->f47(a));
    return pc + 4;
}
