// SAV: script-API natives (VM pop/push wrappers around SAV engine calls), 0x800F0388-0x800F0668.

extern "C" long fn_8007E2C0();                 // VM pop (long)
extern "C" void fn_8007E434(long v);           // VM push (long)

extern "C" long fn_80021618();                 // no-argument callee returning a long (pushed)
extern "C" void fn_80021688(long v);           // one-argument callee
extern "C" void fn_80021280(long v);
extern "C" long fn_800223CC();
extern "C" void fn_8002241C();
extern "C" long fn_80022420();
extern "C" void fn_80022478();
extern "C" long fn_80022430();
extern "C" long fn_8002243C();
extern "C" void fn_80022448(long a, long b);
extern "C" long fn_80022460(long v);
extern "C" void fn_8002247C();
extern "C" void fn_8002248C();
extern "C" long fn_80022428();

void SAV_Step_C() {
    fn_80021618();
}

extern "C" char* fn_800F038C(char* pc) {
    fn_8007E434(fn_80021618());
    return pc + 4;
}

void SAV_ReturnCommand_C(long v) {
    fn_80021688(v);
}

extern "C" char* fn_800F03C4(char* pc) {
    SAV_ReturnCommand_C(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_800F03F8(char* pc) {
    fn_8007E434(fn_800223CC());
    return pc + 4;
}

extern "C" char* fn_800F042C(char* pc) {
    fn_8002241C();
    return pc + 4;
}

extern "C" char* fn_800F045C(char* pc) {
    fn_8007E434(fn_80022420());
    return pc + 4;
}

extern "C" char* fn_800F0490(char* pc) {
    fn_80022478();
    return pc + 4;
}

extern "C" char* fn_800F04C0(char* pc) {
    fn_80021280(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_800F04F4(char* pc) {
    fn_8007E434(fn_80022430());
    return pc + 4;
}

extern "C" char* fn_800F0528(char* pc) {
    fn_8007E434(fn_8002243C());
    return pc + 4;
}

extern "C" char* fn_800F055C(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    fn_80022448(b, a);
    return pc + 4;
}

extern "C" char* fn_800F059C(char* pc) {
    fn_8007E434(fn_80022460(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_800F05D4(char* pc) {
    fn_8002247C();
    return pc + 4;
}

extern "C" char* fn_800F0604(char* pc) {
    fn_8002248C();
    return pc + 4;
}

extern "C" char* fn_800F0634(char* pc) {
    fn_8007E434(fn_80022428());
    return pc + 4;
}
