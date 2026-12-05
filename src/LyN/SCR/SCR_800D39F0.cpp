// Script API: SCR bytecode KEYWORD_* evaluators (_cst forms, int/float div and mod, affect ops on the stack top).
// Each handler takes the bytecode pc (unsigned long words) and returns the next pc.
#include "LyN/lyn.h"

extern "C" long fn_8007E2C0();                       // VM pop (long)
extern "C" float fn_8007F238();                      // VM pop (float)

extern unsigned long* lbl_8054DE1C;                  // VM stack: address per slot
extern long lbl_8054DE24;                            // VM stack: slot count

void SCR_Push_4(void* p);
void SCR_ResetStack();

unsigned long* SCR_eval_KEYWORD_andop_cst(unsigned long* pc) {
    long v = (long)pc[1];
    v = v & fn_8007E2C0();
    SCR_Push_4(&v);
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_xorop_cst(unsigned long* pc) {
    long v = (long)pc[1];
    v = v ^ fn_8007E2C0();
    SCR_Push_4(&v);
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_floatminus_cst(unsigned long* pc) {
    float v = *(float*)&pc[1];
    v = fn_8007F238() - v;
    SCR_Push_4(&v);
    return pc + 2;
}

// NONMATCHING: 99.5% fadds/fmuls operand registers swapped (logic verified)
unsigned long* SCR_eval_KEYWORD_floatplus_cst(unsigned long* pc) {
    float v = *(float*)&pc[1];
    v = fn_8007F238() + v;
    SCR_Push_4(&v);
    return pc + 2;
}

// NONMATCHING: 99.5% fadds/fmuls operand registers swapped (logic verified)
unsigned long* SCR_eval_KEYWORD_floatmul_cst(unsigned long* pc) {
    float v = *(float*)&pc[1];
    v = fn_8007F238() * v;
    SCR_Push_4(&v);
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_intdiv(unsigned long* pc) {
    long v = fn_8007E2C0();
    v = fn_8007E2C0() / v;
    SCR_Push_4(&v);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_floatdiv(unsigned long* pc) {
    float v = fn_8007F238();
    v = fn_8007F238() / v;
    SCR_Push_4(&v);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_moduloop(unsigned long* pc) {
    long v = fn_8007E2C0();
    v = fn_8007E2C0() % v;
    SCR_Push_4(&v);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_moduloop_cst(unsigned long* pc) {
    long v = (long)pc[1];
    v = fn_8007E2C0() % v;
    SCR_Push_4(&v);
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_intminusaffect(unsigned long* pc) {
    long v = fn_8007E2C0();
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst -= v);
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_intplusaffect(unsigned long* pc) {
    long v = fn_8007E2C0();
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst += v);
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_intmulaffect(unsigned long* pc) {
    long v = fn_8007E2C0();
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst *= v);
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_sleftaffect(unsigned long* pc) {
    long v = fn_8007E2C0();
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst <<= v);
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_srightaffect(unsigned long* pc) {
    long v = fn_8007E2C0();
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst >>= v);
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_oropaffect(unsigned long* pc) {
    long v = fn_8007E2C0();
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst |= v);
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_andopaffect(unsigned long* pc) {
    long v = fn_8007E2C0();
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst &= v);
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_xoraffect(unsigned long* pc) {
    long v = fn_8007E2C0();
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst ^= v);
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_floatminusaffect(unsigned long* pc) {
    float v = fn_8007F238();
    float* dst = (float*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst -= v);
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_floatplusaffect(unsigned long* pc) {
    float v = fn_8007F238();
    float* dst = (float*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst += v);
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_floatmulaffect(unsigned long* pc) {
    float v = fn_8007F238();
    float* dst = (float*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst *= v);
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_intminusaffect_cst(unsigned long* pc) {
    long v = (long)pc[1];
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst -= v);
    SCR_ResetStack();
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_intplusaffect_cst(unsigned long* pc) {
    long v = (long)pc[1];
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst += v);
    SCR_ResetStack();
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_intmulaffect_cst(unsigned long* pc) {
    long v = (long)pc[1];
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst *= v);
    SCR_ResetStack();
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_sleftaffect_cst(unsigned long* pc) {
    long v = (long)pc[1];
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = (*dst <<= v);
    SCR_ResetStack();
    return pc + 2;
}
