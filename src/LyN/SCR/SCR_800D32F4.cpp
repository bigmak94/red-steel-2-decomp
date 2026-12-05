// Script API: SCR bytecode KEYWORD_* evaluators (affect, unary and binary int/float ops, _cst forms).
// Each handler takes the bytecode pc (unsigned long words) and returns the next pc.
#include "LyN/lyn.h"

extern "C" long fn_8007E2C0();                       // VM pop (long)
extern "C" float fn_8007F238();                      // VM pop (float)
extern "C" void fn_8007E434(long v);                 // VM push (long)
extern "C" void fn_8007F298(float v);                // VM push (float)
extern "C" void* fn_800CC538(long n);                // VM temp block of n bytes
extern "C" void* memcpy(void*, const void*, unsigned long);

extern unsigned long* lbl_8054DE1C;                  // VM stack: address per slot
extern long lbl_8054DE24;                            // VM stack: slot count

void SCR_Push_4(void* p);
void SCR_ResetStack();

unsigned long* SCR_eval_KEYWORD_affect44(unsigned long* pc) {
    unsigned long* dst = (unsigned long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = pc[1];
    SCR_ResetStack();
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_affectX(unsigned long* pc) {
    void* src = fn_800CC538(pc[1]);
    memcpy((void*)lbl_8054DE1C[lbl_8054DE24 - 1], src, pc[1]);
    SCR_ResetStack();
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_invert(unsigned long* pc) {
    fn_8007E434(~fn_8007E2C0());
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_intnot(unsigned long* pc) {
    long v = fn_8007E2C0();
    fn_8007E434(!v);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_intneg(unsigned long* pc) {
    fn_8007E434(-fn_8007E2C0());
    return pc + 1;
}

// NONMATCHING: 99.2% fcmpu operand order and lfs placement differ (logic verified)
unsigned long* SCR_eval_KEYWORD_floatnot(unsigned long* pc) {
    float f = fn_8007F238();
    fn_8007F298((float)(unsigned long)!(0.0f != f));
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_floatneg(unsigned long* pc) {
    fn_8007F298(-fn_8007F238());
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_intminus(unsigned long* pc) {
    long v = fn_8007E2C0();
    v = fn_8007E2C0() - v;
    SCR_Push_4(&v);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_intplus(unsigned long* pc) {
    long v = fn_8007E2C0();
    v = v + fn_8007E2C0();
    SCR_Push_4(&v);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_intmul(unsigned long* pc) {
    long v = fn_8007E2C0();
    v = v * fn_8007E2C0();
    SCR_Push_4(&v);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_sleft(unsigned long* pc) {
    long v = fn_8007E2C0();
    v = fn_8007E2C0() << v;
    SCR_Push_4(&v);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_sright(unsigned long* pc) {
    long v = fn_8007E2C0();
    v = fn_8007E2C0() >> v;
    SCR_Push_4(&v);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_orop(unsigned long* pc) {
    long v = fn_8007E2C0();
    v = v | fn_8007E2C0();
    SCR_Push_4(&v);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_andop(unsigned long* pc) {
    long v = fn_8007E2C0();
    v = v & fn_8007E2C0();
    SCR_Push_4(&v);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_xorop(unsigned long* pc) {
    long v = fn_8007E2C0();
    v = v ^ fn_8007E2C0();
    SCR_Push_4(&v);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_floatminus(unsigned long* pc) {
    float v = fn_8007F238();
    v = fn_8007F238() - v;
    SCR_Push_4(&v);
    return pc + 1;
}

// NONMATCHING: 99.5% fadds operand registers swapped (logic verified)
unsigned long* SCR_eval_KEYWORD_floatplus(unsigned long* pc) {
    float v = fn_8007F238();
    v = v + fn_8007F238();
    SCR_Push_4(&v);
    return pc + 1;
}

// NONMATCHING: 99.5% fmuls operand registers swapped (logic verified)
unsigned long* SCR_eval_KEYWORD_floatmul(unsigned long* pc) {
    float v = fn_8007F238();
    v = v * fn_8007F238();
    SCR_Push_4(&v);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_intminus_cst(unsigned long* pc) {
    long v = (long)pc[1];
    v = fn_8007E2C0() - v;
    SCR_Push_4(&v);
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_intplus_cst(unsigned long* pc) {
    long v = (long)pc[1];
    v = v + fn_8007E2C0();
    SCR_Push_4(&v);
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_intmul_cst(unsigned long* pc) {
    long v = (long)pc[1];
    v = fn_8007E2C0() * v;
    SCR_Push_4(&v);
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_sleft_cst(unsigned long* pc) {
    long v = (long)pc[1];
    v = fn_8007E2C0() << v;
    SCR_Push_4(&v);
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_sright_cst(unsigned long* pc) {
    long v = (long)pc[1];
    v = fn_8007E2C0() >> v;
    SCR_Push_4(&v);
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_orop_cst(unsigned long* pc) {
    long v = (long)pc[1];
    v = v | fn_8007E2C0();
    SCR_Push_4(&v);
    return pc + 2;
}
