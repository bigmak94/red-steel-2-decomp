// Script API: SCR KEYWORD evaluators 0x800D5D98-0x800D6AB4: variable access (initvar / globalvar with 0-3 indices),
// vector and matrix affect/arithmetic ops on the VM stack, and the executecall / exectracksuper handlers.
// Handlers take the bytecode pc (unsigned long words) and return the next pc.
#include "LyN/lyn.h"

struct SCR_tt_Function_;
struct SCR_tt_Procedure_;
struct SCR_tt_Rule_;

extern "C" long fn_8007E2C0();                                              // VM pop (long)
extern "C" float fn_8007F238();                                             // VM pop (float)
extern "C" MTH_tt_Vector3* fn_8007E678();                                   // VM pop (vector pointer)
extern "C" void fn_8008059C(MTH_tt_Vector3* out);                           // VM pop vector into out
extern "C" void fn_8007E434(long v);                                        // VM push (long)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                             // VM push (vector)
extern "C" void fn_80036CC0(void* dst, const void* src);                    // copies a 0x40-byte matrix
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // vector sub
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);                  // vector scale
extern "C" unsigned long fn_80076DE4(void* vid, void* table, unsigned short type, unsigned long index);  // ViD::po_ModifierGetByType
extern "C" float fn_800D65D8(float x);                                      // safe reciprocal (defined below)

void SCR_PushE(void* p, unsigned long n);
void SCR_ResetStack();
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
bool MTH_b_Vec3Equal(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
SCR_tt_Function_* SCR_GetTrack(SCR* s, SCR_tt_Function_* f, unsigned long a);
unsigned long SCR_eval_KEYWORD_executecall(SCR_tt_Function_* fn, SCR_tt_Procedure_* proc, SCR* scr);
unsigned long SCR_u32_Run(SCR_tt_Function_* fn, SCR_tt_Procedure_* proc, SCR_tt_Rule_* rule, unsigned long mode,
                          unsigned long** outp, unsigned long* flagOut);

extern unsigned long* lbl_8054DDF0;              // script-VM context block: word 0 = level index, 0x2380C = current
extern void* lbl_8054DD84;                       // universe
extern char** lbl_8054DE1C;                      // VM pointer stack: address per slot
extern long lbl_8054DE20;                        // VM stack: byte cursor
extern long lbl_8054DE24;                        // VM stack: slot count

#define CTX_W(off) (*(unsigned long*)((char*)lbl_8054DDF0 + (off)))
#define U32AT(p, off) (*(unsigned long*)((char*)(p) + (off)))
#define U16AT(p, off) (*(unsigned short*)((char*)(p) + (off)))

// Takes the current context value (0x2380C): a flagged word (bit 0) is resolved through the universe (bit 16 set:
// the universe's table at +0xC; clear: the context's table at 0x23804), then 0x23810 becomes the current word.
// A macro because the target inlines this block in every handler.
// Same shape as render_801ABEE8.cpp: read through s_ = ctx + 0x20000, write back through the global.
#define SCR_TAKE_CUR(cur)                                                                                     \
    {                                                                                                         \
        char* s_ = (char*)lbl_8054DDF0 + 0x20000;                                                             \
        unsigned long v_ = *(unsigned long*)(s_ + 0x380c);                                                    \
        if (v_ & 1) {                                                                                         \
            if (v_ & 0x10000) {                                                                               \
                CTX_W(0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18,       \
                                             (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));  \
            } else {                                                                                          \
                CTX_W(0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c,                    \
                                             (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));  \
            }                                                                                                 \
        }                                                                                                     \
        cur = (char*)CTX_W(0x2380c);                                                                          \
        CTX_W(0x2380c) = CTX_W(0x23810);                                                                      \
    }

struct SCR_RecB {
    unsigned long idx;       // +0x00
    char* obj;               // +0x04
    char* p08;               // +0x08
    char* p0C;               // +0x0C
    char* p10;               // +0x10
    char pad14[0xC];         // +0x14
    unsigned long base20;    // +0x20
    unsigned long c24;       // +0x24
    char pad28[0x238 - 0x28];
};
struct SCR_PS_B {
    char pad[0x2C];
    unsigned long sp;        // +0x2C
    unsigned long cnt;       // +0x30
    unsigned long a[64];     // +0x34
    unsigned long b[64];     // +0x134
    unsigned long n;         // +0x234
};

// ---- variable access: element address = base + pc[1] + elemSize * index, pushed with elemSize --------------
// The offset is built as `off = esize * idx; off += pc[1];` and added to the base last (one expression
// reassociates to base + pc[1] first).

// initvar, 2 indices (base +0xD0)
extern "C" unsigned long* fn_800D5D98(unsigned long* pc) {
    char* cur;
    SCR_TAKE_CUR(cur);
    long i0 = fn_8007E2C0();
    long i1 = fn_8007E2C0();
    unsigned long esize = pc[2] / (pc[3] * pc[4]);
    unsigned long off = esize * (i0 + pc[4] * i1);
    off += pc[1];
    SCR_PushE(*(char**)(cur + 0xd0) + off, esize);
    return pc + 5;
}

// initvar, 3 indices (base +0xD0)
extern "C" unsigned long* fn_800D5EA0(unsigned long* pc) {
    char* cur;
    SCR_TAKE_CUR(cur);
    long i0 = fn_8007E2C0();
    long i1 = fn_8007E2C0();
    long i2 = fn_8007E2C0();
    unsigned long esize = pc[2] / (pc[3] * pc[4] * pc[5]);
    unsigned long idx = pc[5] * (i1 + pc[4] * i2);
    idx += i0;
    unsigned long off = esize * idx;
    off += pc[1];
    SCR_PushE(*(char**)(cur + 0xd0) + off, esize);
    return pc + 6;
}

// globalvar, no index (base +0xD4)
extern "C" unsigned long* fn_800D5FC0(unsigned long* pc) {
    char* cur;
    SCR_TAKE_CUR(cur);
    char* addr = *(char**)(cur + 0xd4) + pc[1];
    SCR_PushE(addr, pc[2]);
    return pc + 3;
}

// globalvar, 1 index (base +0xD4)
extern "C" unsigned long* fn_800D609C(unsigned long* pc) {
    char* cur;
    SCR_TAKE_CUR(cur);
    long i0 = fn_8007E2C0();
    unsigned long esize = pc[2] / pc[3];
    unsigned long off = esize * i0;
    off += pc[1];
    SCR_PushE(*(char**)(cur + 0xd4) + off, esize);
    return pc + 4;
}

// globalvar, 2 indices (base +0xD4)
extern "C" unsigned long* fn_800D618C(unsigned long* pc) {
    char* cur;
    SCR_TAKE_CUR(cur);
    long i0 = fn_8007E2C0();
    long i1 = fn_8007E2C0();
    unsigned long esize = pc[2] / (pc[3] * pc[4]);
    unsigned long off = esize * (i0 + pc[4] * i1);
    off += pc[1];
    SCR_PushE(*(char**)(cur + 0xd4) + off, esize);
    return pc + 5;
}

// globalvar, 3 indices (base +0xD4)
unsigned long* SCR_eval_KEYWORD_globalvar_a3(unsigned long* pc) {
    char* cur;
    SCR_TAKE_CUR(cur);
    long i0 = fn_8007E2C0();
    long i1 = fn_8007E2C0();
    long i2 = fn_8007E2C0();
    unsigned long esize = pc[2] / (pc[3] * pc[4] * pc[5]);
    unsigned long idx = pc[5] * (i1 + pc[4] * i2);
    idx += i0;
    unsigned long off = esize * idx;
    off += pc[1];
    SCR_PushE(*(char**)(cur + 0xd4) + off, esize);
    return pc + 6;
}

// ---- matrix / vector affect ops --------------------------------------------------------------------------

// m44affect: pops a 4x4 matrix (0x40 bytes) and copies it to the slot below the new top.
unsigned long* SCR_eval_KEYWORD_m44affect(unsigned long* pc) {
    char tmp[0x40];
    lbl_8054DE20 = lbl_8054DE20 - 0x40;
    lbl_8054DE24 = lbl_8054DE24 - 1;
    fn_80036CC0(tmp, lbl_8054DE1C[lbl_8054DE24]);
    fn_80036CC0(lbl_8054DE1C[lbl_8054DE24 - 1], tmp);
    SCR_ResetStack();
    return pc + 1;
}

// vecaffect: pops a vector and stores it at the slot on top of the stack.
unsigned long* SCR_eval_KEYWORD_vecaffect(unsigned long* pc) {
    MTH_tt_Vector3 tmp;
    fn_8008059C(&tmp);
    char* dst = lbl_8054DE1C[lbl_8054DE24 - 1];
    MTH_M_VecCopy((MTH_tt_Vector3*)dst, &tmp);
    SCR_ResetStack();
    return pc + 1;
}

// vecplusaffect: top += popped vector.
unsigned long* SCR_eval_KEYWORD_vecplusaffect(unsigned long* pc) {
    MTH_tt_Vector3* b = fn_8007E678();
    MTH_tt_Vector3* top = (MTH_tt_Vector3*)lbl_8054DE1C[lbl_8054DE24 - 1];
    MTH_Vec3Add(top, top, b);
    SCR_ResetStack();
    return pc + 1;
}

// vecminusaffect: top -= popped vector.
unsigned long* SCR_eval_KEYWORD_vecminusaffect(unsigned long* pc) {
    MTH_tt_Vector3* b = fn_8007E678();
    MTH_tt_Vector3* top = (MTH_tt_Vector3*)lbl_8054DE1C[lbl_8054DE24 - 1];
    fn_80010CE0(top, top, b);
    SCR_ResetStack();
    return pc + 1;
}

// vecmulaffect: popped vector *= popped float (in place, the vector is the target).
unsigned long* SCR_eval_KEYWORD_vecmulaffect(unsigned long* pc) {
    float f = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    fn_80015FD4(v, v, f);
    return pc + 1;
}

// vecdivaffect: popped vector *= 1 / popped float (in place).
unsigned long* SCR_eval_KEYWORD_vecdivaffect(unsigned long* pc) {
    float f = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    float r = fn_800D65D8(f);
    fn_80015FD4(v, v, r);
    return pc + 1;
}

// ---- vector arithmetic: result pushed on the VM stack ----------------------------------------------------

// vecminus: second popped - first popped.
unsigned long* SCR_eval_KEYWORD_vecminus(unsigned long* pc) {
    MTH_tt_Vector3* first = fn_8007E678();
    MTH_tt_Vector3* second = fn_8007E678();
    MTH_tt_Vector3 tmp;
    fn_80010CE0(&tmp, second, first);
    fn_8007F080(&tmp);
    return pc + 1;
}

// vecplus: second popped + first popped.
unsigned long* SCR_eval_KEYWORD_vecplus(unsigned long* pc) {
    MTH_tt_Vector3* first = fn_8007E678();
    MTH_tt_Vector3* second = fn_8007E678();
    MTH_tt_Vector3 tmp;
    MTH_Vec3Add(&tmp, second, first);
    fn_8007F080(&tmp);
    return pc + 1;
}

// vecmul1: popped vector * popped float (float popped first).
unsigned long* SCR_eval_KEYWORD_vecmul1(unsigned long* pc) {
    float f = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    MTH_tt_Vector3 tmp;
    fn_80015FD4(&tmp, v, f);
    fn_8007F080(&tmp);
    return pc + 1;
}

// vecmul2: popped vector * popped float (vector popped first).
unsigned long* SCR_eval_KEYWORD_vecmul2(unsigned long* pc) {
    MTH_tt_Vector3* v = fn_8007E678();
    float f = fn_8007F238();
    MTH_tt_Vector3 tmp;
    fn_80015FD4(&tmp, v, f);
    fn_8007F080(&tmp);
    return pc + 1;
}

// vecmul3: component-wise product of two popped vectors (xy with ps_mul, z with fmuls).
unsigned long* SCR_eval_KEYWORD_vecmul3(unsigned long* pc) {
    MTH_tt_Vector3* a = fn_8007E678();
    MTH_tt_Vector3* b = fn_8007E678();
    MTH_tt_Vector3 tmp;
    register const MTH_tt_Vector3* _a = a;
    register const MTH_tt_Vector3* _b = b;
    register MTH_tt_Vector3* _t = &tmp;
    register float fb;
    register float fa;
    asm {
        psq_l fa, 0(_a), 0, 0
        psq_l fb, 0(_b), 0, 0
        ps_mul fb, fa, fb
        psq_st fb, 0(_t), 0, 0
        lfs fb, 8(_b)
        lfs fa, 8(_a)
        fmuls fb, fa, fb
        stfs fb, 8(_t)
    }
    fn_8007F080(&tmp);
    return pc + 1;
}

// vecdiv: popped vector * (1 / popped float) (float popped first).
unsigned long* SCR_eval_KEYWORD_vecdiv(unsigned long* pc) {
    float f = fn_8007F238();
    MTH_tt_Vector3* v = fn_8007E678();
    float r = fn_800D65D8(f);
    MTH_tt_Vector3 tmp;
    fn_80015FD4(&tmp, v, r);
    fn_8007F080(&tmp);
    return pc + 1;
}

// vecneg: negated popped vector (xy with ps_neg, z with fneg).
unsigned long* SCR_eval_KEYWORD_vecneg(unsigned long* pc) {
    MTH_tt_Vector3 tmp;
    fn_8008059C(&tmp);
    register MTH_tt_Vector3* _t = &tmp;
    register float fz;
    register float fxy;
    asm {
        lfs fz, 8(_t)
        psq_l fxy, 0(_t), 0, 0
        fneg fz, fz
        ps_neg fxy, fxy
        stfs fz, 8(_t)
        psq_st fxy, 0(_t), 0, 0
    }
    fn_8007F080(&tmp);
    return pc + 1;
}

// vecequal: pushes 1 when the two popped vectors are equal.
unsigned long* SCR_eval_KEYWORD_vecequal(unsigned long* pc) {
    MTH_tt_Vector3* a = fn_8007E678();
    MTH_tt_Vector3* b = fn_8007E678();
    fn_8007E434(MTH_b_Vec3Equal(a, b));
    return pc + 1;
}

// vecdifferent: pushes 1 when the two popped vectors differ.
unsigned long* SCR_eval_KEYWORD_vecdifferent(unsigned long* pc) {
    MTH_tt_Vector3* a = fn_8007E678();
    MTH_tt_Vector3* b = fn_8007E678();
    fn_8007E434(!MTH_b_Vec3Equal(a, b));
    return pc + 1;
}

// Safe reciprocal used by the divide handlers: 0 for 0, otherwise the fres estimate.
// Defined after its callers so that they call it (the target does not inline it).
extern "C" float fn_800D65D8(float x) {
    register float xr = x;
    register float rr;
    if (x == 0.0f) {
        return 0.0f;
    }
    asm {
        fres rr, xr
    }
    return rr;
}

// ---- calls ----------------------------------------------------------------------------------------------------

// executecall: pushes a call record for the next script level, runs the function/procedure, then pops the record.
// NONMATCHING: 98.4% only register numbers differ (new level record in r7/owner pointer in r6, the target has them swapped); logic verified
unsigned long SCR_eval_KEYWORD_executecall(SCR_tt_Function_* fn,
                                                                                            SCR_tt_Procedure_* proc,
                                                                                            SCR* scr) {
    lbl_8054DDF0[0] = lbl_8054DDF0[0] + 1;
    SCR_RecB* cur = (SCR_RecB*)lbl_8054DDF0 + lbl_8054DDF0[0];
    // copy the parent level's object and its base, then the offset from the parent's table
    cur->obj = cur[-1].obj;
    cur->c24 = cur[-1].c24;
    char* p = cur[-1].p08;
    if (p) {
        cur->base20 = cur[-1].base20 + U16AT(p, 0x48);
    } else {
        p = cur[-1].p10;
        if (p) {
            cur->base20 = cur[-1].base20 + U16AT(p, 0x8);
        } else {
            p = cur[-1].p0C;
            if (p) {
                cur->base20 = cur[-1].base20 + U16AT(p, 0x8);
            } else {
                cur->base20 = cur[-1].base20;
            }
        }
    }
    unsigned long* outv = (unsigned long*)(fn ? U32AT(fn, 4) : U32AT(proc, 4));
    unsigned long ret = SCR_u32_Run(fn, proc, 0, 0, &outv, 0);

    // pop the level: depth counter at +0x238 of the record (the next record's first word), saved tops/counts
    SCR_PS_B* ps = (SCR_PS_B*)((char*)lbl_8054DDF0 + 4) + lbl_8054DDF0[0];
    unsigned long n = ps->n;
    if (n != 0) {
        ps->n = n - 1;
    }
    n = ps->n;
    if (n != 0) {
        ps->sp = ps->a[n];
        ps->cnt = ps->b[n];
    }
    lbl_8054DDF0[0] = lbl_8054DDF0[0] - 1;
    return ret;
}

// exectracksuper: finds the function in the current object's tracks, runs it and maps results 3/4/5 to returns.
// The third executecall argument (`scr`, never read by executecall) is an uninitialised local in the original: the
// target sets only r3/r4 and leaves r5 as SCR_GetTrack's third argument left it.
unsigned long* SCR_eval_KEYWORD_exectracksuper(unsigned long* pc) {
    SCR_tt_Function_* f = (SCR_tt_Function_*)fn_8007E2C0();
    char* rec = (char*)lbl_8054DDF0 + lbl_8054DDF0[0] * 0x238;
    SCR_tt_Function_* track = SCR_GetTrack((SCR*)U32AT(rec, 4), f, pc[1]);
    SCR* scr_unused;
    unsigned long r = SCR_eval_KEYWORD_executecall(track, 0, scr_unused);
    if (r == 3) {
        return (unsigned long*)3;
    }
    if (r == 4) {
        return (unsigned long*)4;
    }
    if (r == 5) {
        return (unsigned long*)5;
    }
    return pc + 2;
}
