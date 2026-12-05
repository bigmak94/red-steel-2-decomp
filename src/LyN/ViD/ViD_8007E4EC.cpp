// Script API: ViD (video / movie) sector natives. Each native pops its arguments from the script VM stack
// (last argument first), calls into the ViD manager lbl_8054DD84 and returns pc + 4.
#include "LyN/lyn.h"

// the ViD manager (lbl_8054DD84) and its member functions (real C++ signatures)
class ViD {
public:
    void AddRemoveSectorApply(unsigned long id, long on);
    void UpdateSectorApply(unsigned long* ids, MTH_tt_Vector3* pos);
    void PauseAll(OBJ* obj);
};

// script VM stack (other files)
extern "C" long fn_8007E2C0();                          // pop long
extern "C" void fn_8007E434(long v);                    // push long
extern "C" MTH_tt_Vector3* fn_8007E678();               // pop vector pointer (defined below)
extern "C" long fn_8007E520(long i);                    // defined below (value of view i)

// engine helpers (other files)
extern "C" long fn_8002EAA4();                          // platform current (tail-called by ViD_PlatformCurrentGet_C)
extern "C" void fn_8006CC74(ViD* self);
extern "C" void fn_8006DB04(ViD* self, long a, long b);
extern "C" void fn_8006DBA4(ViD* self, unsigned long a, long b);
extern "C" long fn_8006DC1C(ViD* self, MTH_tt_Vector3* v);
extern "C" void fn_8006DF14(ViD* self);
extern "C" char* fn_8003C0F4(const char* s, int c);       // strrchr
extern "C" char* fn_8003C134(char* dst, const char* src); // strcpy

extern ViD* lbl_8054DD84;
extern long lbl_8054DD8C;
extern char* lbl_8054DDF0;
extern long lbl_8054DE20;                               // vector pool counter (12 bytes per entry)
extern long lbl_8054DE24;                               // vector pointer stack index
extern char* lbl_8054DE1C;                              // vector pointer stack base
extern char lbl_804A1170[0x200];                        // output path buffer
// two initialized 0x400-byte path buffers in .data (not literals): save file name ("save.sav") and
// save directory (".")
extern char lbl_80449C10[0x400];
extern char lbl_8044A010[0x400];

extern "C" char* fn_8007E4EC(char* pc) {
    fn_8006CC74(lbl_8054DD84);
    return pc + 4;
}

extern "C" char* fn_8007E548(char* pc) {
    long i = fn_8007E2C0();
    fn_8007E434(fn_8007E520(i));
    return pc + 4;
}

// fn_8007E520 is defined after its caller (out of address order): it is a leaf that the original calls with bl.
extern "C" long fn_8007E520(long i) {
    char* slot = *(char**)((char*)lbl_8054DD84 + 0x8600 + (i << 2));
    char* table = *(char**)(slot + 0x48);
    return *(long*)(table + i * 0x2C8 + 0x244);
}

void ViD_SectoAddApply_C(long a, long b) {
    lbl_8054DD84->AddRemoveSectorApply(a, b);
}

extern "C" char* fn_8007E594(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    ViD_SectoAddApply_C(a, b);
    return pc + 4;
}

extern "C" char* fn_8007E5DC(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_8006DB04(lbl_8054DD84, a, b);
    return pc + 4;
}

extern "C" char* fn_8007E624(char* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    unsigned long x = fn_8007E2C0();
    lbl_8054DD84->UpdateSectorApply(&x, v);
    fn_8007E434(x);
    return pc + 4;
}

extern "C" char* fn_8007E6A0(char* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    fn_8007E434(fn_8006DC1C(lbl_8054DD84, v));
    return pc + 4;
}

// fn_8007E678 is defined after its callers (out of address order): the original calls it with bl.
// pop a vector pointer from the script VM stack (each entry also owns 12 bytes of the vector pool)
extern "C" MTH_tt_Vector3* fn_8007E678() {
    lbl_8054DE20 -= 12;
    lbl_8054DE24--;
    return ((MTH_tt_Vector3**)lbl_8054DE1C)[lbl_8054DE24];
}

void ViD_SectoSetPortalOpen_C(unsigned long a, long b) {
    fn_8006DBA4(lbl_8054DD84, a, b);
}

extern "C" char* fn_8007E6F4(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    ViD_SectoSetPortalOpen_C(a, b);
    return pc + 4;
}

long ViD_PlatformCurrentGet_C() {
    return fn_8002EAA4();
}

extern "C" char* fn_8007E740(char* pc) {
    fn_8007E434(ViD_PlatformCurrentGet_C());
    return pc + 4;
}

extern "C" char* fn_8007E774(char* pc) {
    fn_8007E434((long)lbl_8044A010);
    return pc + 4;
}

// file name of the save path without directory and extension, in a static buffer
static inline char* FileNameOf(char* path) {
    char* sep = fn_8003C0F4(path, 0x5C);
    return sep ? sep + 1 : path;
}
// file name of the save path (lbl_80449C10) without directory and extension, in a static buffer
extern "C" char* fn_8007E7AC() {
    char* name = fn_8003C0F4(lbl_80449C10, 0x5C);    // strrchr(path, '\')
    if (name == 0) {
        name = lbl_80449C10;
    } else {
        name++;
    }
    fn_8003C134(lbl_804A1170, name);
    char* dot = fn_8003C0F4(lbl_804A1170, '.');
    if (dot != 0) {
        *dot = 0;
    }
    return lbl_804A1170;
}

extern "C" char* fn_8007E824(char* pc) {
    fn_8007E434((long)fn_8007E7AC());
    return pc + 4;
}

extern "C" char* fn_8007E858(char* pc) {
    return pc + 4;
}

extern "C" char* fn_8007E860(char* pc) {
    fn_8007E434(lbl_8054DD8C);
    return pc + 4;
}

extern "C" char* fn_8007E894(char* pc) {
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_8007E8C4(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_8007E8F8(char* pc) {
    char* base = lbl_8054DDF0;
    OBJ* prev = *(OBJ**)(base + 0x23804);
    *(OBJ**)(base + 0x23804) = *(OBJ**)(base + 0x23808);
    lbl_8054DD84->PauseAll(prev);
    return pc + 4;
}

extern "C" char* fn_8007E940(char* pc) {
    fn_8006DF14(lbl_8054DD84);
    return pc + 4;
}

extern "C" char* fn_8007E974(char* pc) {
    fn_8007E434(1);
    return pc + 4;
}
