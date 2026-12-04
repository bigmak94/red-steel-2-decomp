// Script API: MGM (menu/GUI object) property _C functions. Each one calls a virtual method of the
// object returned by fn_8038FAE0 (vtable offset = 8 + 4*index). Slots 0..40 are unknown fillers.
extern "C" void* fn_8038FAE0();

struct MGM_Mgr_ {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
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
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void SetIntProperty(long a, long b, long c, long d, long e);            // +0xac
    virtual void SetFloatProperty(float v, long a, long b, long c, long d);         // +0xb0
    virtual void SetStringProperty(long a, long b, long c, char* s, long d);        // +0xb4
    virtual void SetWStringProperty(long a, long b, long c, unsigned short* s, long d); // +0xb8
    virtual long GetIntProperty(long a, long b, long c);                            // +0xbc
};

void MGM_SetIntProperty_C(long a, long b, long c, long d, long e) {
    ((MGM_Mgr_*)fn_8038FAE0())->SetIntProperty(a, b, c, d, e);
}

void MGM_SetFloatProperty_C(long a, long b, long c, float v, long d) {
    ((MGM_Mgr_*)fn_8038FAE0())->SetFloatProperty(v, a, b, c, d);
}

void MGM_SetStringProperty_C(long a, long b, long c, char* s, long d) {
    ((MGM_Mgr_*)fn_8038FAE0())->SetStringProperty(a, b, c, s, d);
}

void MGM_SetWStringProperty_C(long a, long b, long c, unsigned short* s, long d) {
    ((MGM_Mgr_*)fn_8038FAE0())->SetWStringProperty(a, b, c, s, d);
}

long MGM_GetIntProperty_C(long a, long b, long c) {
    return ((MGM_Mgr_*)fn_8038FAE0())->GetIntProperty(a, b, c);
}
