// Script API: SCR bytecode KEYWORD_* evaluators (affect ops on the stack top, int/float compares, int increment).
// Each handler takes the bytecode pc (unsigned long words) and returns the next pc.
#include "LyN/lyn.h"

extern "C" long fn_8007E2C0();                       // VM pop (long)
extern "C" float fn_8007F238();                      // VM pop (float)

extern char** lbl_8054DE1C;                          // VM stack: pointer per slot
extern long lbl_8054DE24;                            // VM stack: slot count

void SCR_Push_4(void* p);
void SCR_ResetStack();

unsigned long* SCR_eval_KEYWORD_srightaffect_cst(unsigned long* pc) {
    long v = (long)pc[1];
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst >>= v);
    SCR_ResetStack();
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_oropaffect_cst(unsigned long* pc) {
    long v = (long)pc[1];
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst |= v);
    SCR_ResetStack();
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_andopaffect_cst(unsigned long* pc) {
    long v = (long)pc[1];
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst &= v);
    SCR_ResetStack();
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_xoraffect_cst(unsigned long* pc) {
    long v = (long)pc[1];
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst ^= v);
    SCR_ResetStack();
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_floatminusaffect_cst(unsigned long* pc) {
    float v = *(float*)&pc[1];
    float* dst = (float*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst -= v);
    SCR_ResetStack();
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_floatplusaffect_cst(unsigned long* pc) {
    float v = *(float*)&pc[1];
    float* dst = (float*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst += v);
    SCR_ResetStack();
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_floatmulaffect_cst(unsigned long* pc) {
    float v = *(float*)&pc[1];
    float* dst = (float*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst *= v);
    SCR_ResetStack();
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_intdivaffect(unsigned long* pc) {
    long v = fn_8007E2C0();
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = *dst / v;
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_floatdivaffect(unsigned long* pc) {
    float v = fn_8007F238();
    float* dst = (float*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = *dst / v;
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_moduloaffect(unsigned long* pc) {
    long v = fn_8007E2C0();
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = *dst % v;
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_moduloaffect_cst(unsigned long* pc) {
    long v = (long)pc[1];
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = *dst % v;
    SCR_ResetStack();
    return pc + 2;
}

// Two int pops, the first one popped is X, the second Y. Pushes the 0/1 result as a long.
unsigned long* SCR_eval_KEYWORD_intdifferent(unsigned long* pc) {
    long r = fn_8007E2C0();
    r = (r - fn_8007E2C0()) == 0;
    SCR_Push_4(&r);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_intgreateq(unsigned long* pc) {
    long r = fn_8007E2C0();
    r = (r - fn_8007E2C0()) != 0;
    SCR_Push_4(&r);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_intgreat(unsigned long* pc) {
    long r = fn_8007E2C0();
    r = fn_8007E2C0() >= r;
    SCR_Push_4(&r);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_intlesseq(unsigned long* pc) {
    long r = fn_8007E2C0();
    r = r < fn_8007E2C0();
    SCR_Push_4(&r);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_intless(unsigned long* pc) {
    long r = fn_8007E2C0();
    r = r >= fn_8007E2C0();
    SCR_Push_4(&r);
    return pc + 1;
}

extern "C" unsigned long* fn_800D4750(unsigned long* pc) {
    long r = fn_8007E2C0();
    r = r > fn_8007E2C0();
    SCR_Push_4(&r);
    return pc + 1;
}

// NONMATCHING: 99.4% fcmpu operand order and lfd constant scheduling (logic verified)
extern "C" unsigned long* fn_800D47AC(unsigned long* pc) {
    float r = fn_8007F238();
    unsigned long c = (r == fn_8007F238());
    r = (float)c;
    SCR_Push_4(&r);
    return pc + 1;
}

// NONMATCHING: 99.5% int-to-float store order of the xori result (logic verified)
extern "C" unsigned long* fn_800D4818(unsigned long* pc) {
    float r = fn_8007F238();
    unsigned long c = (r != fn_8007F238());
    r = (float)c;
    SCR_Push_4(&r);
    return pc + 1;
}

extern "C" unsigned long* fn_800D4888(unsigned long* pc) {
    float r = fn_8007F238();
    unsigned long c = (fn_8007F238() >= r);
    r = (float)c;
    SCR_Push_4(&r);
    return pc + 1;
}

extern "C" unsigned long* fn_800D48F8(unsigned long* pc) {
    float r = fn_8007F238();
    unsigned long c = (fn_8007F238() > r);
    r = (float)c;
    SCR_Push_4(&r);
    return pc + 1;
}

extern "C" unsigned long* fn_800D4964(unsigned long* pc) {
    float r = fn_8007F238();
    unsigned long c = (fn_8007F238() <= r);
    r = (float)c;
    SCR_Push_4(&r);
    return pc + 1;
}

extern "C" unsigned long* fn_800D49D4(unsigned long* pc) {
    float r = fn_8007F238();
    unsigned long c = (fn_8007F238() < r);
    r = (float)c;
    SCR_Push_4(&r);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_intincaffect(unsigned long* pc) {
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = *dst + 1;
    SCR_ResetStack();
    return pc + 1;
}
