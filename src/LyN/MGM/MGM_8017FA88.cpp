// API:MGM script natives (wave D0351). Each one pops its arguments from the VM stack, calls a virtual
// method of the MGM manager returned by fn_8038FAE0 (vtable offset = 8 + 4*index) and pushes the result
// if it returns one. Slots not used by this file are unnamed fillers.
extern "C" long fn_8007E2C0();
extern "C" void fn_8007E434(long v);
extern "C" void* fn_8038FAE0();

struct MGM_Mgr_ {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5(long a);
    virtual void f6(long a);
    virtual void f7();
    virtual void f8();
    virtual long f9();
    virtual void f10(long a);
    virtual long f11();
    virtual long f12();
    virtual void f13(long a);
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
    virtual void f25(long a);
    virtual long f26();
    virtual void f27(long a, bool b, long c);
    virtual void f28(long a, bool b, long c);
    virtual void f29(long a, long b, long c);
    virtual void f30(long a);
    virtual void f31(long a, long b);
    virtual void f32(long a, bool b);
    virtual void f33(long a, long b);
    virtual void f34(long a, long b);
    virtual void f35(long a);
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual long f39();
    virtual long f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
    virtual long f48(long a);
    virtual long f49();
};

extern "C" char* fn_8017FA88(char* pc) {
    long a = fn_8007E2C0();
    fn_8007E434(((MGM_Mgr_*)fn_8038FAE0())->f48(a));
    return pc + 4;
}

extern "C" char* fn_8017FAD8(char* pc) {
    long y, x, z;
    z = fn_8007E2C0();
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    ((MGM_Mgr_*)fn_8038FAE0())->f28(x, y != 0, z);
    return pc + 4;
}

extern "C" char* fn_8017FB40(char* pc) {
    long y, x, z;
    z = fn_8007E2C0();
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    ((MGM_Mgr_*)fn_8038FAE0())->f27(x, y != 0, z);
    return pc + 4;
}

extern "C" char* fn_8017FBA8(char* pc) {
    long z, y, x;
    z = fn_8007E2C0();
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    ((MGM_Mgr_*)fn_8038FAE0())->f29(x != 0, y, z != 0);
    return pc + 4;
}

extern "C" char* fn_8017FC14(char* pc) {
    long a = fn_8007E2C0();
    ((MGM_Mgr_*)fn_8038FAE0())->f30(a);
    return pc + 4;
}

extern "C" char* fn_8017FC60(char* pc) {
    long x, y;
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    ((MGM_Mgr_*)fn_8038FAE0())->f31(x, y);
    return pc + 4;
}

extern "C" char* fn_8017FCB8(char* pc) {
    long x, y;
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    ((MGM_Mgr_*)fn_8038FAE0())->f33(x, y);
    return pc + 4;
}

extern "C" char* fn_8017FD10(char* pc) {
    long y, x;
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    ((MGM_Mgr_*)fn_8038FAE0())->f32(x, y != 0);
    return pc + 4;
}

extern "C" char* fn_8017FD6C(char* pc) {
    long a = fn_8007E2C0();
    ((MGM_Mgr_*)fn_8038FAE0())->f6(a != 0);
    return pc + 4;
}

extern "C" char* fn_8017FDBC(char* pc) {
    long a = fn_8007E2C0();
    ((MGM_Mgr_*)fn_8038FAE0())->f5(a != 0);
    return pc + 4;
}

extern "C" char* fn_8017FE0C(char* pc) {
    long x, y;
    y = fn_8007E2C0();
    x = fn_8007E2C0();
    ((MGM_Mgr_*)fn_8038FAE0())->f34(x, y);
    return pc + 4;
}

extern "C" char* fn_8017FE64(char* pc) {
    long a = fn_8007E2C0();
    ((MGM_Mgr_*)fn_8038FAE0())->f35(a);
    return pc + 4;
}

extern "C" char* fn_8017FEB0(char* pc) {
    fn_8007E434(((MGM_Mgr_*)fn_8038FAE0())->f39());
    return pc + 4;
}

extern "C" char* fn_8017FEF4(char* pc) {
    fn_8007E434(((MGM_Mgr_*)fn_8038FAE0())->f40());
    return pc + 4;
}

extern "C" char* fn_8017FF38(char* pc) {
    long a = (fn_8007E2C0() != 0);
    ((MGM_Mgr_*)fn_8038FAE0())->f13(a);
    return pc + 4;
}

extern "C" char* fn_8017FF88(char* pc) {
    fn_8007E434(((MGM_Mgr_*)fn_8038FAE0())->f12() != 0);
    return pc + 4;
}

extern "C" char* fn_8017FFD4(char* pc) {
    fn_8007E434(((MGM_Mgr_*)fn_8038FAE0())->f49());
    return pc + 4;
}

extern "C" char* fn_80180018(char* pc) {
    long a = fn_8007E2C0();
    ((MGM_Mgr_*)fn_8038FAE0())->f25(a);
    return pc + 4;
}

extern "C" char* fn_80180064(char* pc) {
    long a = fn_8007E2C0();
    long r = ((MGM_Mgr_*)fn_8038FAE0())->f48(a);
    ((MGM_Mgr_*)fn_8038FAE0())->f25(r);
    return pc + 4;
}

extern "C" char* fn_801800CC(char* pc) {
    fn_8007E434(((MGM_Mgr_*)fn_8038FAE0())->f26());
    return pc + 4;
}

extern "C" char* fn_80180110(char* pc) {
    fn_8007E434(((MGM_Mgr_*)fn_8038FAE0())->f9());
    return pc + 4;
}

extern "C" char* fn_80180154(char* pc) {
    long a = fn_8007E2C0();
    ((MGM_Mgr_*)fn_8038FAE0())->f10(a);
    return pc + 4;
}

extern "C" char* fn_801801A0(char* pc) {
    fn_8007E434(((MGM_Mgr_*)fn_8038FAE0())->f11());
    return pc + 4;
}
