// WOR script natives (reinit, render params stack, back color, pause levels), engine 0x8011E708-0x8011EDB4 (packet D0374).
// Universe lbl_8054DD84 (ViD): +0x10 count and +0x18 inline pointer array of world entries (id at +0, render params at +0x40),
// +0x40B4 current render params pointer, +0x40B8/+0x40B9 flag bytes, +0x779C reinit flag, +0x77A4/+0x77A8 pause pair,
// +0x9CC4 pause level array (long per index), +0xC pointer to a record whose first word is read by a native,
// +0x4BF4 vector valid flag, +0x4BF8 vector (lrpPos).
// Render params (pt_GetActiverRenderParams(1)): +0x4 back color, +0x8 and +0xC words, +0x38 0x3C-byte block.
// Shared push/pop stack: data lbl_8054DE18, pointer array lbl_8054DE1C, bytes used lbl_8054DE20, count lbl_8054DE24.
// Records are 0x3C bytes (render params) or 0xC bytes (vector), both counted in the same byte offset.
#include "LyN/lyn.h"

extern void* lbl_8054DD84;                       // universe (ViD)
extern void* lbl_8054DE18;                       // stack data base
extern void* lbl_8054DE1C;                       // stack record pointer array
extern unsigned long lbl_8054DE20;               // stack bytes used
extern unsigned long lbl_8054DE24;               // stack record count
extern float lbl_8054F060;
extern float lbl_8054F078;
extern float lbl_8054F0DC;
extern float lbl_8054F1D8;
extern float lbl_8054F258;

extern "C" long fn_8007E2C0();                   // pop long
extern "C" void fn_8007E434(long v);             // push long
extern "C" unsigned long fn_80026B40(unsigned long v);   // 32-bit byte swap
extern "C" void fn_8006E08C(void* universe, long a);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

struct ViD {
    void* pt_GetActiverRenderParams(unsigned long);
    void PauseApply(long);
};

static inline char* WOR_RenderParams() { return (char*)((ViD*)lbl_8054DD84)->pt_GetActiverRenderParams(1); }

void WOR_Reinit_C() { *(long*)((char*)lbl_8054DD84 + 0x779C) = 1; }

extern "C" char* fn_8011E718(char* pc) {
    WOR_Reinit_C();
    return pc + 4;
}

extern "C" char* fn_8011E72C(char* pc) {
    char* p = *(char**)((char*)lbl_8054DD84 + 0xC);
    fn_8007E434(*(long*)p);
    return pc + 4;
}

// Volatile reads of the universe global and of the entry slot reproduce the target's reloads in the match block.
void WOR_RenderParamWorldChange_C(long id) {
    if (id == 0) {
        *(void**)((char*)lbl_8054DD84 + 0x40B4) = 0;
        return;
    }
    unsigned long n = *(unsigned long*)((char*)lbl_8054DD84 + 0x10);
    for (unsigned long i = 0; i < n; i++) {
        char* e = *(char**)((char*)lbl_8054DD84 + 0x18 + i * 4);
        if (e != 0 && (unsigned long)id == *(unsigned long*)e) {
            char* u = (char*)*(void* volatile*)&lbl_8054DD84;
            *(void* volatile*)(u + 0x40B4) = *(void**)(*(char* volatile*)(u + 0x18 + i * 4) + 0x40);
            *(unsigned char*)((char*)*(void* volatile*)&lbl_8054DD84 + 0x40B9) = 0;
            *(unsigned char*)((char*)*(void* volatile*)&lbl_8054DD84 + 0x40B8) = 0;
            return;
        }
    }
}

extern "C" char* fn_8011E7EC(char* pc) {
    WOR_RenderParamWorldChange_C(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_8011E820(char* pc) {
    unsigned long v = fn_80026B40(fn_8007E2C0());
    *(unsigned long*)(WOR_RenderParams() + 0x8) = v;
    return pc + 4;
}

extern "C" char* fn_8011E868(char* pc) {
    fn_8007E434(fn_80026B40(*(unsigned long*)(WOR_RenderParams() + 0x8)));
    return pc + 4;
}

extern "C" char* fn_8011E8AC(char* pc) {
    unsigned long v = fn_80026B40(fn_8007E2C0());
    *(unsigned long*)(WOR_RenderParams() + 0xC) = v;
    return pc + 4;
}

extern "C" char* fn_8011E8F4(char* pc) {
    fn_8007E434(fn_80026B40(*(unsigned long*)(WOR_RenderParams() + 0xC)));
    return pc + 4;
}

void WOR_BackColorSet_C(unsigned long c) {
    unsigned long v = fn_80026B40(c);
    *(unsigned long*)(WOR_RenderParams() + 0x4) = v;
}

extern "C" char* fn_8011E974(char* pc) {
    unsigned long v = fn_80026B40(fn_8007E2C0());
    *(unsigned long*)(WOR_RenderParams() + 0x4) = v;
    return pc + 4;
}

extern "C" char* fn_8011E9BC(char* pc) {
    fn_8007E434(fn_80026B40(*(unsigned long*)(WOR_RenderParams() + 0x4)));
    return pc + 4;
}

// NONMATCHING: 93% mr of the copy source after the pt call is scheduled differently
extern "C" char* fn_8011EA00(char* pc) {
    lbl_8054DE20 -= 0x3C;
    unsigned long idx = lbl_8054DE24 - 1;
    lbl_8054DE24 = idx;
    void* src = ((void**)lbl_8054DE1C)[idx];
    memcpy(WOR_RenderParams() + 0x38, src, 0x3C);
    return pc + 4;
}

// NONMATCHING: 94% constant loads and the memcpy argument setup are scheduled differently
extern "C" char* fn_8011EA6C(char* pc) {
    struct {
        unsigned long w08;
        float f0C;
        float f10;
        long l14;
        float f18;
        float f1C;
        float f20;
        float f24;
        float f28;
        long l2C;
        long l30;
        long l34;
        unsigned long w38;
        float f3C;
        float f40;
    } rec;
    rec.w08 = 0;
    rec.f0C = lbl_8054F060;
    rec.f10 = lbl_8054F258;
    rec.l14 = -1;
    rec.f18 = lbl_8054F060;
    rec.f1C = lbl_8054F060;
    rec.f20 = lbl_8054F078;
    rec.f24 = lbl_8054F060;
    rec.f28 = lbl_8054F0DC;
    rec.l2C = -0x1F30;
    rec.l30 = -0x4F70;
    rec.l34 = -0x2F50;
    rec.w38 = 0xFFB0FFFF;
    rec.f3C = lbl_8054F1D8;
    rec.f40 = lbl_8054F0DC;
    memcpy(&rec, WOR_RenderParams() + 0x38, 0x3C);
    memcpy((char*)lbl_8054DE18 + lbl_8054DE20, &rec, 0x3C);
    unsigned long cnt = lbl_8054DE24;
    ((void**)lbl_8054DE1C)[cnt] = (char*)lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE24 = cnt + 1;
    lbl_8054DE20 = lbl_8054DE20 + 0x3C;
    return pc + 4;
}

// NONMATCHING: 97% register choice for the universe pointer
extern "C" void fn_8011EB68(MTH_tt_Vector3* v) {
    char* u = (char*)lbl_8054DD84;
    MTH_M_VecCopy((MTH_tt_Vector3*)(u + 0x4BF8), v);
    *(unsigned long*)(u + 0x4BF4) = 1;
}

extern "C" char* fn_8011EB8C(char* pc) {
    lbl_8054DE20 -= 0xC;
    unsigned long idx = lbl_8054DE24 - 1;
    lbl_8054DE24 = idx;
    void* v = ((void**)lbl_8054DE1C)[idx];
    fn_8011EB68((MTH_tt_Vector3*)v);
    return pc + 4;
}

extern "C" void fn_8011EBE0(MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)((char*)lbl_8054DD84 + 0x4BF8));
}

// NONMATCHING: 97% load order of the stack pointers
extern "C" char* fn_8011EBFC(char* pc) {
    MTH_tt_Vector3 tmp;
    fn_8011EBE0(&tmp);
    MTH_tt_Vector3* dst = (MTH_tt_Vector3*)((char*)lbl_8054DE18 + lbl_8054DE20);
    MTH_M_VecCopy(dst, &tmp);
    unsigned long cnt = lbl_8054DE24;
    ((void**)lbl_8054DE1C)[cnt] = dst;
    lbl_8054DE24 = cnt + 1;
    lbl_8054DE20 = lbl_8054DE20 + 0xC;
    return pc + 4;
}

void WOR_PauseApply_C(long a, long b) {
    if (b != 0) {
        ((ViD*)lbl_8054DD84)->PauseApply(a);
        return;
    }
    *(long*)((char*)lbl_8054DD84 + 0x77A4) = a + 1;
    *(long*)((char*)lbl_8054DD84 + 0x77A8) = 0;
}

extern "C" char* fn_8011ECA4(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    WOR_PauseApply_C(a, b);
    return pc + 4;
}

void WOR_UnPauseApply_C(long a, long b) {
    if (b != 0) {
        fn_8006E08C(lbl_8054DD84, a);
        return;
    }
    *(long*)((char*)lbl_8054DD84 + 0x77A4) = 0;
    *(long*)((char*)lbl_8054DD84 + 0x77A8) = a + 1;
}

extern "C" char* fn_8011ED14(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    WOR_UnPauseApply_C(a, b);
    return pc + 4;
}

long WOR_PauseApplyGet_C(long id) {
    return *(long*)((char*)lbl_8054DD84 + 0x9CC4 + id * 4);
}

extern "C" char* fn_8011ED6C(char* pc) {
    long id = fn_8007E2C0();
    fn_8007E434(WOR_PauseApplyGet_C(id));
    return pc + 4;
}
