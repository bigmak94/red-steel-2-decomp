// Script API: SCR bytecode evaluators (KEYWORD_* handlers) and the VM value stack.
// Each handler takes the bytecode pc (unsigned long words) and returns the next pc.
#include "LyN/lyn.h"

extern "C" long fn_8007E2C0();                       // VM pop (long)
extern "C" float fn_8007F238();                      // VM pop (float)
extern "C" void fn_8007E434(long v);                 // VM push (long)
extern "C" void fn_8007F298(float v);                // VM push (float)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);      // VM push (vector)
extern "C" void* fn_800CC538(unsigned long n, void* ctx);
extern "C" void* memcpy(void*, const void*, unsigned long);

extern char* lbl_8054DE18;                           // VM stack data
extern unsigned long* lbl_8054DE1C;                  // VM stack: address per slot
extern long lbl_8054DE20;                            // VM stack: byte offset of the top
extern long lbl_8054DE24;                            // VM stack: slot count
extern long lbl_8054DE10;                            // base for popproc/poppproc destinations
extern unsigned long* lbl_8054DDF0;                  // current-context cursor: first word = index
extern MTH_tt_Vector3 lbl_804B2938;                  // constant vector
extern MTH_tt_Vector3 lbl_8044CB88;                  // constant vector

struct SCR_Rec { unsigned long idx; char pad1[0x1C]; long off20; char pad2[0x0C]; long sp30; long cnt34; };

inline SCR_Rec* SCR_CurRec() { return (SCR_Rec*)((char*)lbl_8054DDF0 + *lbl_8054DDF0 * 0x238); }

unsigned long* SCR_eval_KEYWORD_cfloat(unsigned long* pc) {
    long v = fn_8007E2C0();
    fn_8007F298((float)v);
    return pc + 1;
}

extern "C" unsigned long* fn_800D2BF0(unsigned long* pc) {
    fn_8007E434((long)fn_8007F238());
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_cvector(unsigned long* pc) {
    MTH_tt_Vector3 v;
    v.z = fn_8007F238();
    v.y = fn_8007F238();
    v.x = fn_8007F238();
    fn_8007F080(&v);
    return pc + 1;
}

// NONMATCHING: 99.4% psq copy order and register choice differ
unsigned long* SCR_eval_KEYWORD_cvector4(unsigned long* pc) {
    float v[4];
    v[3] = fn_8007F238();
    v[2] = fn_8007F238();
    v[1] = fn_8007F238();
    v[0] = fn_8007F238();
    long off = lbl_8054DE20;
    char* dst = lbl_8054DE18 + off;
    register float* src = v;
    register char* d = dst;
    asm {
        psq_l f0, 0(src), 0, 0
        psq_l f1, 8(src), 0, 0
        psq_st f0, 0(d), 0, 0
        psq_st f1, 8(d), 0, 0
    }
    lbl_8054DE1C[lbl_8054DE24++] = (unsigned long)dst;
    lbl_8054DE20 += 16;
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_cvector000(unsigned long* pc) {
    fn_8007F080(&lbl_804B2938);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_cvector001(unsigned long* pc) {
    fn_8007F080(&lbl_8044CB88);
    return pc + 1;
}

// NONMATCHING: 95.0% register allocation of pc and the memcpy argument order
unsigned long* SCR_eval_KEYWORD_popproc(unsigned long* pc) {
    SCR_Rec* rec = SCR_CurRec();
    void* src = fn_800CC538(pc[1], lbl_8054DDF0);
    memcpy((char*)(pc[2] + (lbl_8054DE10 + rec->off20)), src, pc[1]);
    return pc + 3;
}

// NONMATCHING: 99.2% register allocation only
unsigned long* SCR_eval_KEYWORD_poppproc(unsigned long* pc) {
    SCR_Rec* rec = SCR_CurRec();
    void* v = fn_800CC538(pc[1], lbl_8054DDF0);
    memcpy((char*)(pc[2] + (lbl_8054DE10 + rec->off20)), &v, 4);
    return pc + 3;
}

unsigned long* SCR_eval_KEYWORD_field(unsigned long* pc) {
    unsigned long* slot = lbl_8054DE1C + lbl_8054DE24;
    slot[-1] += pc[1];
    return pc + 2;
}

// NONMATCHING: 97.6% scheduling of the slot update
unsigned long* SCR_eval_KEYWORD_field_a1(unsigned long* pc) {
    long v = fn_8007E2C0();
    unsigned long* slot = lbl_8054DE1C + lbl_8054DE24;
    slot[-1] = (slot[-1] + pc[1]) + (pc[2] / pc[3]) * v;
    return pc + 4;
}

// NONMATCHING: 98.2% scheduling and register choice in the slot update
unsigned long* SCR_eval_KEYWORD_field_a2(unsigned long* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    unsigned long n4 = pc[4];
    unsigned long ab = a + n4 * b;
    unsigned long* slot = lbl_8054DE1C + lbl_8054DE24;
    unsigned long top = slot[-1];
    top = top + pc[1];
    slot[-1] = top + (pc[2] / (pc[3] * n4)) * ab;
    return pc + 5;
}

// NONMATCHING: 91.2% scheduling and register choice in the slot update
unsigned long* SCR_eval_KEYWORD_field_a3(unsigned long* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    long c = fn_8007E2C0();
    unsigned long n5 = pc[5];
    unsigned long n4 = pc[4];
    unsigned long n3 = pc[3];
    unsigned long abc = a + n5 * (b + n4 * c);
    unsigned long* slot = lbl_8054DE1C + lbl_8054DE24;
    unsigned long top = slot[-1] + pc[1];
    slot[-1] = top + (pc[2] / (n3 * n4 * n5)) * abc;
    return pc + 6;
}

unsigned long* SCR_eval_KEYWORD_jumpfalsesp(unsigned long* pc) {
    if (fn_8007E2C0() != 0) return pc + 2;
    return pc + pc[1] + 1;
}

unsigned long* SCR_eval_KEYWORD_jumptruesp(unsigned long* pc) {
    unsigned long* next;
    if (fn_8007E2C0() != 0) next = pc + pc[1] + 1;
    else next = pc + 2;
    return next;
}

unsigned long* SCR_eval_KEYWORD_jump(unsigned long* pc) {
    return pc + pc[1] + 1;
}

unsigned long* SCR_eval_KEYWORD_jumpfalse(unsigned long* pc) {
    long c = *(long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    if (c != 0) return pc + 2;
    return pc + pc[1] + 1;
}

unsigned long* SCR_eval_KEYWORD_jumptrue(unsigned long* pc) {
    long c = *(long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    if (c != 0) return pc + pc[1] + 1;
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_jumptestend(unsigned long* pc) {
    long c = fn_8007E2C0();
    fn_8007E434(c != 0);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_jumpand(unsigned long* pc) {
    if (fn_8007E2C0() != 0) return pc + 2;
    fn_8007E434(0);
    return pc + pc[1] + 1;
}

unsigned long* SCR_eval_KEYWORD_jumpor(unsigned long* pc) {
    if (fn_8007E2C0() == 0) return pc + 2;
    fn_8007E434(1);
    return pc + pc[1] + 1;
}

void SCR_Push_4(void* p);

unsigned long* SCR_eval_KEYWORD_jumpff(unsigned long* pc) {
    unsigned long zero = 0;
    SCR_Push_4(&zero);
    return pc + pc[1] + 1;
}

void SCR_Push_4(void* p) {
    *(unsigned long*)(lbl_8054DE18 + lbl_8054DE20) = *(unsigned long*)p;
    lbl_8054DE1C[lbl_8054DE24++] = (unsigned long)(lbl_8054DE18 + lbl_8054DE20);
    lbl_8054DE20 += 4;
}

void SCR_ResetStack();

unsigned long* SCR_eval_KEYWORD_affect4(unsigned long* pc) {
    long v = fn_8007E2C0();
    *(long*)lbl_8054DE1C[lbl_8054DE24 - 1] = v;
    SCR_ResetStack();
    return pc + 1;
}

void SCR_ResetStack() {
    lbl_8054DE20 = SCR_CurRec()->sp30;
    lbl_8054DE24 = SCR_CurRec()->cnt34;
}
