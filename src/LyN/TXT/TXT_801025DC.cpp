// Text lookup (TXT) script natives, packet D0196: TXT_cwstr_C and its VM natives, TXT_GetByRank_C,
// TXT_Construct_C, and the TXT eval-record natives (LOA key lookups through fn_800FED64).
#include "LyN/lyn.h"

extern "C" void* fn_800CC538(long size);          // VM pop of a size-byte block
extern "C" void fn_8007E434(long v);              // VM push long
extern "C" long fn_8007E2C0();                    // VM pop long
extern "C" void* fn_8007E2EC();                   // VM pop pointer
extern "C" void fn_8003C164(void* dst, const char* src, unsigned long n);
extern "C" void fn_8003C1A4(void* dst, const wchar_t* src, unsigned long n);
extern "C" void fn_800FE984(long v);
struct TXT_tt_TextEval_ { unsigned long id; unsigned long key; };   // +0 id, +4 key for LOA search
struct TXT_tt_Found_ {                                              // record filled by fn_800FED64
    unsigned long f0;
    unsigned long key4;                                             // +4 LOA key
    unsigned long key8;                                             // +8 LOA key
    unsigned char b0c;                                              // +0xC
    unsigned char b0d;                                              // +0xD
    unsigned char b0e;                                              // +0xE
};
extern "C" void fn_800FED64(TXT_tt_TextEval_* ev, TXT_tt_Found_** a, TXT_tt_Found_** b);
extern long lbl_8054D170;
unsigned long* LOA_pt_KeySearchAddress(unsigned long key, unsigned long zero);
void SCR_Push(const void* p, unsigned long n);
class TXT {
public:
    static wchar_t* pwz_EvalToWString(TXT_tt_TextEval_* ev);
    static void GetEvalByRank(TXT_tt_TextEval_* out, unsigned long a, unsigned long b);
};

// ---- text strings ----

wchar_t* TXT_cwstr_C(TXT_tt_TextEval_* ev) {
    wchar_t* w = TXT::pwz_EvalToWString(ev);
    if (w != 0) return w;
    return L"INVALID TEXT";
}

extern "C" char* fn_80102610(char* pc) {
    fn_8007E434((long)TXT_cwstr_C((TXT_tt_TextEval_*)fn_800CC538(8)));
    return pc + 4;
}

// size = n * 4 bytes, computed once before the lookup (sizeof(wchar_t) is 2 here, so the original
// multiplies by a literal 4: a 4-byte-per-character buffer size)
extern "C" void fn_8010264C(void* dst, TXT_tt_TextEval_* ev, long n) {
    unsigned long size = n << 2;
    wchar_t* w = TXT::pwz_EvalToWString(ev);
    if (w != 0) {
        fn_8003C1A4(dst, w, size);
    } else {
        fn_8003C164(dst, "INVALID TEXT\n", size);
    }
}

extern "C" char* fn_801026B0(char* pc) {
    long n = fn_8007E2C0();
    TXT_tt_TextEval_* ev = (TXT_tt_TextEval_*)fn_800CC538(8);
    fn_8010264C(fn_8007E2EC(), ev, n);
    return pc + 4;
}

void TXT_GetByRank_C(long a, long b, TXT_tt_TextEval_* out) {
    TXT::GetEvalByRank(out, a, b);
}

extern "C" char* fn_80102718(char* pc) {
    long first = fn_8007E2C0();
    long second = fn_8007E2C0();
    TXT_tt_TextEval_ tmp;
    TXT::GetEvalByRank(&tmp, second, first);
    SCR_Push(&tmp, 8);
    return pc + 4;
}

void TXT_Construct_C(long a, long b, TXT_tt_TextEval_* ev) {
    ev->id = b;
    ev->key = a;
}

extern "C" char* fn_80102778(char* pc) {
    long first = fn_8007E2C0();
    TXT_tt_TextEval_ tmp;
    tmp.key = fn_8007E2C0();
    tmp.id = first;
    SCR_Push(&tmp, 8);
    return pc + 4;
}

extern "C" char* fn_801027C4(char* pc) {
    TXT_tt_TextEval_* ev = (TXT_tt_TextEval_*)fn_800CC538(8);
    ev->key = 0;
    return pc + 4;
}

extern "C" char* fn_80102800(char* pc) {
    TXT_tt_TextEval_* ev = (TXT_tt_TextEval_*)fn_800CC538(8);
    fn_8007E434(ev->key == 0);
    return pc + 4;
}

extern "C" char* fn_80102844(char* pc) {
    fn_800FE984(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_80102878(char* pc) {
    fn_8007E434(lbl_8054D170);
    return pc + 4;
}

// ---- LOA record lookups ----

extern "C" unsigned long fn_801028AC(TXT_tt_TextEval_* ev) {
    LOA_pt_KeySearchAddress(ev->key, 0);
    TXT_tt_Found_* f;
    TXT_tt_Found_* g;
    fn_800FED64(ev, &f, &g);
    if (f == 0) return 0;
    unsigned long* p = LOA_pt_KeySearchAddress(f->key4, 0);
    return p != 0 ? *p : 0;
}

extern "C" char* fn_80102924(char* pc) {
    fn_8007E434((long)fn_801028AC((TXT_tt_TextEval_*)fn_800CC538(8)));
    return pc + 4;
}

extern "C" unsigned long fn_80102960(TXT_tt_TextEval_* ev) {
    LOA_pt_KeySearchAddress(ev->key, 0);
    TXT_tt_Found_* f;
    TXT_tt_Found_* g;
    fn_800FED64(ev, &f, &g);
    if (f == 0) return 0;
    unsigned long* p = LOA_pt_KeySearchAddress(f->key8, 0);
    return p != 0 ? *p : 0;
}

extern "C" char* fn_801029D8(char* pc) {
    fn_8007E434((long)fn_80102960((TXT_tt_TextEval_*)fn_800CC538(8)));
    return pc + 4;
}

extern "C" unsigned long fn_80102A14(TXT_tt_TextEval_* ev) {
    LOA_pt_KeySearchAddress(ev->key, 0);
    TXT_tt_Found_* f;
    TXT_tt_Found_* g;
    fn_800FED64(ev, &f, &g);
    return f != 0 ? f->b0c : 0;
}

extern "C" char* fn_80102A70(char* pc) {
    fn_8007E434((long)fn_80102A14((TXT_tt_TextEval_*)fn_800CC538(8)));
    return pc + 4;
}

extern "C" unsigned long fn_80102AAC(TXT_tt_TextEval_* ev) {
    LOA_pt_KeySearchAddress(ev->key, 0);
    TXT_tt_Found_* f;
    TXT_tt_Found_* g;
    fn_800FED64(ev, &f, &g);
    return f != 0 ? f->b0d : 0;
}

extern "C" char* fn_80102B08(char* pc) {
    fn_8007E434((long)fn_80102AAC((TXT_tt_TextEval_*)fn_800CC538(8)));
    return pc + 4;
}

extern "C" unsigned long fn_80102B44(TXT_tt_TextEval_* ev) {
    LOA_pt_KeySearchAddress(ev->key, 0);
    TXT_tt_Found_* f;
    TXT_tt_Found_* g;
    fn_800FED64(ev, &f, &g);
    return f != 0 ? f->b0e : 0;
}

extern "C" char* fn_80102BA0(char* pc) {
    fn_8007E434((long)fn_80102B44((TXT_tt_TextEval_*)fn_800CC538(8)));
    return pc + 4;
}
