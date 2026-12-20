// SUB (subtitles): script natives and small SUB methods, 0x801B6C8C-0x801B7008. The SUB object lives in the
// universe (lbl_8054DD84) at +0x9CC0. Natives pop their arguments and return pc + 4.
#include "LyN/lyn.h"

struct Universe { char pad[0x9cc0]; void* x9cc0; };
extern Universe* lbl_8054DD84;

struct SUB {
    char pad0[0x28];
    long x28;
    void Stop();
    void Clear();
    float GetLineStartingTime(unsigned long line);
    float GetLineDuration(unsigned long line);
};
inline SUB* SUB_Instance() { return (SUB*)lbl_8054DD84->x9cc0; }

struct MUI_FIREValueButton { long x0; long x4; long x8; };

extern "C" long fn_8007E2C0();                          // VM pop (long)
extern "C" float fn_8007F238();                         // VM pop (float)
extern "C" void fn_8007E434(long v);                    // VM push (long)
extern "C" void fn_8007F298(float f);                   // VM push (float)
extern "C" void fn_801B5298(SUB* s);
extern "C" void fn_801B63B4(SUB* s, float f);
extern "C" void* fn_801B653C(SUB* s, long line);
extern "C" long fn_801B6698(SUB* s);
extern "C" void fn_801B66C8(SUB* s, float f);
// symbol BAS_TraceWarningOnce__Fe is really SUB::SetDisplayMode(long) (see SUB_801B5298.cpp): a plain call, no varargs
extern "C" void BAS_TraceWarningOnce__Fe(void* s, long mode);
extern "C" int fn_8003C908(char* buf, unsigned long size, const char* fmt, ...);
extern "C" void fn_800D196C(const char* fmt, ...);      // error report

void* COM_Callback_Validate(MUI_FIREValueButton b) {
    fn_801B5298(SUB_Instance());
    return &b.x4;
}

extern "C" char* fn_801B6CC8(char* pc) {
    float f = fn_8007F238();
    fn_801B63B4(SUB_Instance(), f);
    return pc + 4;
}

extern "C" char* fn_801B6D08(char* pc) {
    SUB_Instance()->Stop();
    return pc + 4;
}

extern "C" char* fn_801B6D44(char* pc) {
    SUB_Instance()->Clear();
    return pc + 4;
}

extern "C" void fn_801B6D80(unsigned long e) {
    if (e <= 3) {
        BAS_TraceWarningOnce__Fe(lbl_8054DD84->x9cc0, e);
    } else {
        char buf[0x100];
        fn_8003C908(buf, 0x100, "[SUB]ERR1004: Bad display mode given in parameter to the script function SUB_SetDisplayMode. (it must be lower than %i)\n", 4);
        fn_800D196C(buf);
    }
}

extern "C" char* fn_801B6DE4(char* pc) {
    fn_801B6D80(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_801B6E18(char* pc) {
    long v = fn_8007E2C0();
    SUB_Instance()->x28 = v;
    return pc + 4;
}

void* SUB_GetLineText_C(long line) {
    return fn_801B653C(SUB_Instance(), line);
}

extern "C" char* fn_801B6E6C(char* pc) {
    long line = fn_8007E2C0();
    fn_8007E434((long)fn_801B653C(SUB_Instance(), line));
    return pc + 4;
}

extern "C" char* fn_801B6EB4(char* pc) {
    long line = fn_8007E2C0();
    fn_8007F298(SUB_Instance()->GetLineStartingTime(line));
    return pc + 4;
}

float SUB_GetLineDuration_C(long line) {
    return SUB_Instance()->GetLineDuration(line);
}

extern "C" char* fn_801B6F10(char* pc) {
    long line = fn_8007E2C0();
    fn_8007F298(SUB_Instance()->GetLineDuration(line));
    return pc + 4;
}

long SUB_GetLineCount_C() {
    return fn_801B6698(SUB_Instance());
}

extern "C" char* fn_801B6F68(char* pc) {
    fn_8007E434(fn_801B6698(SUB_Instance()));
    return pc + 4;
}

void SUB_SetBlockDefaultDuration_C(float f) {
    fn_801B66C8(SUB_Instance(), f * 1000.0f);
}

extern "C" char* fn_801B6FC0(char* pc) {
    float f = fn_8007F238();
    fn_801B66C8(SUB_Instance(), f * 1000.0f);
    return pc + 4;
}
