// Script VM: SCR rule/group apply passes (struct SCR), trigger/signal calls, and the SCR run loop (SCR_u32_Run).
// Natives take the bytecode pc and return pc + 4. Callees defined later in this file are defined after their
// callers (the target calls them out of line). Records are reached through char offsets (real offsets from asm).
#include "LyN/lyn.h"

struct SCR_tt_Function_;
struct SCR_tt_Procedure_;
struct SCR_tt_Rule_;
struct SCR_tt_RuleExec_;
struct SCR_tt_RuleGroup_;
struct SCR_tt_RuleGroupExec_;
struct SCR_tt_Signal_;
struct SCR_tt_Trigger_;
struct ViD_tt_EngCallback_;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

typedef unsigned long (*SCR_CbU)(void*);          // rule / function callback taking one pointer
typedef unsigned long (*SCR_CbUL)(void*, long);   // function callback (object, 1)
typedef unsigned long (*SCR_CbS)(void*, void*);   // signal callback (object, stock)
typedef void* (*SCR_CbP)(void*);                  // lbl_804B2904 table callback (pointer in, pointer out)

extern "C" long fn_8007E2C0();                    // VM pop (long)
extern "C" void fn_8007E434(long v);              // VM push (long)
extern "C" long fn_800DCF50(void* r);             // PHOTO record lookup (SCR_800DC854.cpp)
extern "C" long fn_80165678();                    // run-state test (nonzero = skip)
extern "C" void* fn_80025A9C(void* tbl, void* key, long zero);
extern "C" long fn_80035C10(long lo, long hi);    // random index in [lo, hi)
extern "C" void fn_801A65D0(void* p);
extern "C" void fn_800F5B0C(void* self);

extern void* lbl_8054DDF0;                        // engine state: cursor word at 0, entries of 0x238 from 0
extern void* lbl_8054DD84;                        // universe
extern long lbl_8054DDF4;
extern long lbl_8054DE14;
extern long lbl_8054DE20;
extern long lbl_8054DE24;
extern float lbl_8054DBB8;                        // frame delta
extern char lbl_804B2904[0x28];                   // callback table: base at +0, entry stride at +4, fn at entry+4

extern "C" void fn_800DE380(unsigned long* out, char* fn);
extern "C" void fn_800DE450(unsigned long* in);
void SCR_ResetStack();
void SCR_PushE(void* p, unsigned long n);
void SCR_eval_KEYWORD_inprocstack(unsigned long* out);
unsigned long SCR_eval_KEYWORD_executecall(SCR_tt_Function_* fn, SCR_tt_Procedure_* proc, struct SCR* scr);
unsigned long SCR_u32_Run(SCR_tt_Function_* fn, SCR_tt_Procedure_* proc, SCR_tt_Rule_* rule, unsigned long mode,
                          unsigned long** outp, unsigned long* flagOut);

static inline char* SCR_Cur() {
    char* b = (char*)lbl_8054DDF0;
    return b + *(unsigned long*)b * 0x238;
}

// Native: pop, call fn_800DCF50, push result.
extern "C" char* fn_800DCF68(char* pc) {
    long v = fn_8007E2C0();
    fn_8007E434(fn_800DCF50((void*)v));
    return pc + 4;
}

extern "C" void fn_800DCFA0(char* o, long a, long b);

// NONMATCHING: 98.9% register allocation of the three pops (logic verified)
extern "C" char* fn_800DCFD8(char* pc) {
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    char* o = (char*)fn_8007E2C0();
    fn_800DCFA0(o, a, b);
    return pc + 4;
}

// fn_800DCFA0 follows its caller fn_800DCFD8 (the target calls it out of line).
extern "C" void fn_800DCFA0(char* o, long a, long b) {
    if (!o) return;
    if (a <= 0) {
        FLD(long, o, 0x1C) = 0;
    } else {
        FLD(long, o, 0x1C) = 1;
        FLD(long, o, 0x20) = a;
        FLD(long, o, 0x24) = b;
    }
    FLD(long, o, 0x14) = 1;
}

extern "C" void fn_800DD024(char* o, long p1, long p2, long p3);

extern "C" char* fn_800DD08C(char* pc) {
    long p3 = fn_8007E2C0();
    long p2 = fn_8007E2C0();
    long p1 = fn_8007E2C0();
    char* o = (char*)fn_8007E2C0();
    fn_800DD024(o, p1, p2, p3);
    return pc + 4;
}

// fn_800DD024 follows its caller fn_800DD08C (the target calls it out of line).
extern "C" void fn_800DD024(char* o, long p1, long p2, long p3) {
    if (!o) return;
    if (p1 == 0 || p2 <= 0 || p3 <= 0) {
        FLD(long, o, 0x28) = 0;
        return;
    }
    FLD(long, o, 0x28) = 1;
    FLD(short, o, 0x2C) = (short)(p2 < 8 ? p2 : 8);
    FLD(short, o, 0x2E) = (short)(p3 < 8 ? p3 : 8);
}

extern "C" void fn_800DD0E4(char* o, long a, long b, long v);

extern "C" char* fn_800DD13C(char* pc) {
    long p3 = fn_8007E2C0();
    long p2 = fn_8007E2C0();
    long p1 = fn_8007E2C0();
    char* o = (char*)fn_8007E2C0();
    fn_800DD0E4(o, p1, p2, p3);
    return pc + 4;
}

// fn_800DD0E4 follows its caller fn_800DD13C (the target calls it out of line).
// NONMATCHING: 90.0% branch layout of the range checks and store address register (logic verified)
extern "C" void fn_800DD0E4(char* o, long a, long b, long v) {
    if (!o) return;
    if (a < 0) return;
    if (a < FLD(short, o, 0x2C)) {
        if (b < 0) return;
        if (b < FLD(short, o, 0x2E)) {
            char* q = (char*)o + (a << 5);
            q = q + (b << 2);
            FLD(long, q, 0x30) = v;
            FLD(long, o, 0x14) = 1;
        }
    }
}

// NONMATCHING: 90.8% register allocation and cmp/branch layout in the callback dispatch (logic verified)
unsigned long SCR_u32_Run(SCR_tt_Function_* fn, SCR_tt_Procedure_* proc, SCR_tt_Rule_* rule, unsigned long mode,
                          unsigned long** outp, unsigned long* flagOut) {
    char* e = SCR_Cur();
    FLD(void*, e, 0x8) = fn;
    FLD(void*, e, 0xC) = proc;
    FLD(void*, e, 0x10) = rule;
    FLD(unsigned long, e, 0x18) = mode;
    if (proc) {
        if (FLD(unsigned short, proc, 0xA) & 4) {
            FLD(char*, e, 0x14) = FLD(char*, proc, 0x10) + 0x10;
            FLD(unsigned long, e, 0x1C) = 0;
        } else {
            char* scr = FLD(char*, e, 0x4);
            if (scr && FLD(unsigned long, scr, 0xDC)) {
                FLD(char*, e, 0x14) = scr + 0xD8;
                unsigned long* p = (unsigned long*)fn_80025A9C(scr + 0xF4, FLD(void*, proc, 0x10), 0);
                FLD(unsigned long, e, 0x1C) = p ? *p : 0;
            }
        }
    }
    if (flagOut) *flagOut = 1;
    if (fn_80165678()) {
        if (rule) {
            if (mode == 1 && FLD(void*, rule, 0x30))
                return ((SCR_CbU)FLD(void*, rule, 0x30))(FLD(void*, FLD(char*, e, 0x4), 0x17C));
            if (mode == 2 && FLD(void*, rule, 0x28))
                return ((SCR_CbU)FLD(void*, rule, 0x28))(FLD(void*, FLD(char*, e, 0x4), 0x17C));
            if (mode == 3 && FLD(void*, rule, 0x2C))
                return ((SCR_CbU)FLD(void*, rule, 0x2C))(FLD(void*, FLD(char*, e, 0x4), 0x17C));
        } else if (fn && FLD(void*, fn, 0x4C)) {
            return ((SCR_CbUL)FLD(void*, fn, 0x4C))(FLD(void*, FLD(char*, e, 0x4), 0x17C), 1);
        }
    }
    if (flagOut) *flagOut = 0;
    unsigned long* p = *outp;
    while ((unsigned long)p > 6) {
        unsigned long idx = *p;
        if (idx == 0) break;
        char* ent = *(char**)lbl_804B2904 + idx * *(unsigned long*)(lbl_804B2904 + 4);
        p = (unsigned long*)((SCR_CbP)FLD(void*, ent, 4))(p);
    }
    return (unsigned long)p;
}

struct SCR {
    void ApplyCommon();
    static void ApplyInit(SCR* s);
    void ApplyProcessRules();
    void ApplyProcessRulesGroups();
    void RuleSetRunningFalse(SCR_tt_RuleExec_* r);
    SCR_tt_RuleExec_* ResetApplyGrpRule(SCR_tt_RuleGroup_* grp, SCR_tt_RuleGroupExec_** out);
    static void ApplyCallback(ViD_tt_EngCallback_* cb, void* arg);
    static unsigned long CallEGLTrigger(SCR_tt_Signal_* sig, ViD_tt_Stock_* stock, unsigned long flag);
    static unsigned long CallTrigger(SCR_tt_Trigger_* trig, unsigned long flag);
    static unsigned long CallSignal(SCR_tt_Signal_* sig, ViD_tt_Stock_* stock, unsigned long* outp);
};

// fn_800DD44C: if (flags & 0x10000) ApplyCommon()
extern "C" void fn_800DD44C(char* s) {
    if ((FLD(unsigned long, s, 4) & 0x10000) == 0) return;
    ((SCR*)s)->ApplyCommon();
}

// fn_800DD464: if (!(flags & 0x10000)) ApplyCommon()
extern "C" void fn_800DD464(char* s) {
    if (FLD(unsigned long, s, 4) & 0x10000) return;
    ((SCR*)s)->ApplyCommon();
}

// NONMATCHING: 90.2% float-compare form (cror/bne) and dt global reloads; logic verified
void SCR::ApplyCommon() {
    char* self = (char*)this;
    if (FLD(unsigned long, self, 0x24) == 0) return;
    ApplyInit(this);
    if (FLD(void*, self, 0x20)) fn_801A65D0(FLD(void*, self, 0x20));

    unsigned long i = 0;
    while (i < 5) {
        char* n4 = self + i * 4;
        char* fnp = FLD(char*, n4, 0x78);
        if (fnp && fnp != FLD(char*, n4, 0x28) && (FLD(unsigned short, fnp, 0x4A) & 4)) {
            FLD(unsigned long, lbl_8054DDF0, 0x24) = i;
            FLD(unsigned long, lbl_8054DDF0, 0x28) = 2;
            FLD(long, lbl_8054DDF0, 0x2C) = -1;
            FLD(unsigned long, lbl_8054DDF0, 0x238) = 0;
            lbl_8054DE14 = 0;
            float t = FLD(float, n4, 0xA0);
            if (t > 0.0f) {
                t = t - lbl_8054DBB8;
                FLD(float, n4, 0xA0) = t;
                if (FLD(float, n4, 0xA0) < 0.0f) FLD(float, n4, 0xA0) = 0.0f;
            } else if (t < 0.0f) {
                t = t + lbl_8054DBB8;
                FLD(float, n4, 0xA0) = t;
                if (FLD(float, n4, 0xA0) > 0.0f) FLD(float, n4, 0xA0) = 0.0f;
            }
            if (FLD(float, n4, 0xA0) > 0.0f) {
                lbl_8054DDF4 = 0;
                char* out1 = n4 + 0x8C;
                unsigned long r3 = SCR_u32_Run((SCR_tt_Function_*)fnp, 0, 0, 0, (unsigned long**)out1, 0);
                if (r3 != 1) {
                    char* g = FLD(char*, n4, 0x78);
                    if (g != fnp) fnp = g;
                    if (fnp) FLD(void*, out1, 0) = FLD(void*, fnp, 4);
                    else FLD(void*, out1, 0) = 0;
                }
                if (r3 == 3) return;
                if (r3 == 5) {
                    fnp = FLD(char*, n4, 0x78);
                    i = i - 1;
                    FLD(void*, out1, 0) = FLD(void*, fnp, 4);
                }
            }
        }

        // second pass for the same slot, using the saved entry at +0x28
        char* n4b = self + i * 4;
        char* fnB = FLD(char*, n4b, 0x28);
        FLD(unsigned long, lbl_8054DDF0, 0x28) = (fnp != fnB) ? 1 : 4;
        FLD(void*, n4b, 0x78) = fnB;
        FLD(unsigned long, n4b, 0x8C) = fnB ? FLD(unsigned long, fnB, 4) : 0;
        FLD(float, n4b, 0xA0) = 0.0f;
        FLD(unsigned long, n4b, 0xB4) = 0;
        if (fnB) {
            FLD(unsigned long, lbl_8054DDF0, 0x24) = i;
            FLD(long, lbl_8054DDF0, 0x2C) = -1;
            FLD(unsigned long, lbl_8054DDF0, 0x238) = 0;
            lbl_8054DE14 = 0;
            float t2 = FLD(float, n4b, 0x50);
            if (t2 > 0.0f) {
                t2 = t2 - lbl_8054DBB8;
                FLD(float, n4b, 0x50) = t2;
                if (FLD(float, n4b, 0x50) < 0.0f) FLD(float, n4b, 0x50) = 0.0f;
            } else if (t2 < 0.0f) {
                t2 = t2 + lbl_8054DBB8;
                FLD(float, n4b, 0x50) = t2;
                if (FLD(float, n4b, 0x50) > 0.0f) FLD(float, n4b, 0x50) = 0.0f;
            }
            if (FLD(float, n4b, 0x50) > 0.0f) {
                lbl_8054DDF4 = 0;
                char* out2 = n4b + 0x3C;
                unsigned long r3b = SCR_u32_Run((SCR_tt_Function_*)fnB, 0, 0, 0, (unsigned long**)out2, 0);
                if (r3b != 1) {
                    char* g2 = FLD(char*, n4b, 0x28);
                    if (g2 != fnB) fnB = g2;
                    if (fnB) FLD(void*, out2, 0) = FLD(void*, fnB, 4);
                    else FLD(void*, out2, 0) = 0;
                }
                if (r3b == 3) return;
                if (r3b == 5) {
                    fnB = FLD(char*, n4b, 0x28);
                    i = i - 1;
                    FLD(void*, out2, 0) = FLD(void*, fnB, 4);
                }
            }
        }
        i = i + 1;
    }

    ApplyProcessRules();
    ApplyProcessRulesGroups();

    char* r24 = FLD(char*, self, 0xE8);
    long r27 = -1;
    while (r24) {
        FLD(long, lbl_8054DDF0, 0x24) = r27;
        FLD(unsigned long, lbl_8054DDF0, 0x2C) = FLD(unsigned long, r24, 0x10);
        FLD(unsigned long, r24, 0) |= 8;
        float t3 = FLD(float, r24, 0xC);
        if (t3 > 0.0f) {
            t3 = t3 - lbl_8054DBB8;
            FLD(float, r24, 0xC) = t3;
            if (FLD(float, r24, 0xC) < 0.0f) FLD(float, r24, 0xC) = 0.0f;
        }
        if (FLD(float, r24, 0xC) > 0.0f) {
            lbl_8054DDF4 = 0;
            unsigned long r = SCR_u32_Run(0, 0, (SCR_tt_Rule_*)FLD(char*, r24, 4), 1, (unsigned long**)(r24 + 8), 0);
            if (r != 1) {
                FLD(unsigned long, r24, 8) = FLD(unsigned long, FLD(char*, r24, 4), 0x1C);
            }
            if (r == 3) return;
        }
        r24 = FLD(char*, r24, 0x14);
    }
    fn_800F5B0C(this);
}

// NONMATCHING: 98.0% one extra register move in the cursor setup (logic verified)
void SCR::ApplyInit(SCR* s) {
    lbl_8054DE20 = 0;
    lbl_8054DE24 = 0;
    FLD(unsigned long, lbl_8054DDF0, 0) = 0;
    FLD(unsigned long, lbl_8054DDF0, 0x2381C) = 0;
    FLD(void*, lbl_8054DDF0, 0x4) = s;
    FLD(unsigned long, lbl_8054DDF0, 0x20) = 0;
    FLD(unsigned long, lbl_8054DDF0, 0x30) = 0;
    FLD(unsigned long, lbl_8054DDF0, 0x34) = 0;
    FLD(unsigned long, lbl_8054DDF0, 0x238) = 0;
    if (FLD(unsigned long, s, 0x4) & 0x40) {
        FLD(unsigned long, lbl_8054DDF0, 0x23808) = 0;
        FLD(unsigned long, lbl_8054DDF0, 0x23804) = 0;
    } else {
        FLD(unsigned long, lbl_8054DDF0, 0x23808) = FLD(unsigned long, s, 0x18);
        FLD(unsigned long, lbl_8054DDF0, 0x23804) = FLD(unsigned long, s, 0x18);
    }
    FLD(void*, lbl_8054DDF0, 0x23810) = s;
    FLD(void*, lbl_8054DDF0, 0x2380C) = s;
    FLD(unsigned long, lbl_8054DDF0, 0x23814) = 0;
    FLD(unsigned long, lbl_8054DDF0, 0x23818) = 0;
}

// NONMATCHING: 92.7% register allocation and branch order in the rule loops (logic verified)
void SCR::ApplyProcessRules() {
    char* self = (char*)this;
    char* list = 0;
    unsigned long off = 0;
    unsigned long i = 0;
    unsigned long l8;
    unsigned long l12;
    char* rec;
    char* rule;
    char* T;
    unsigned long idx;
    char* g;
    unsigned long fl;
    char* p;
    unsigned long r;
    unsigned short id;
    unsigned long ix;
    char* ent;
    char* t;
    char* r29;
    while (i < FLD(unsigned long, self, 0xE4)) {
        rec = FLD(char*, self, 0xE0) + off;
        FLD(unsigned long, rec, 0) &= ~4ul;
        rule = FLD(char*, rec, 4);
        T = FLD(char*, rule, 0x20);
        idx = FLD(unsigned short, rule, 0xC);
        if (idx < FLD(unsigned long, T, 0x10)) {
            g = FLD(char*, T, 0xC) + idx * 0x14;
            FLD(unsigned long, g, 8) &= ~0x10000ul;
        }
        if (FLD(unsigned long, rec, 0) & 2) {
            RuleSetRunningFalse((SCR_tt_RuleExec_*)rec);
            goto next;
        }
        if (FLD(unsigned long, (char*)lbl_8054DD84 + 0x8A04, 0) == 0) {
            id = FLD(unsigned short, FLD(char*, rec, 4), 0x24);
            if (id != 0 && id < 0x100) {
                ix = ((unsigned long)id << 2) + 0x8600;
                ent = *(char**)((char*)lbl_8054DD84 + ix);
                if (ent) {
                    t = FLD(char*, ent, 0x48) + id * 0x2C8;
                    if (FLD(unsigned long, t, 0x244) == 0) {
                        RuleSetRunningFalse((SCR_tt_RuleExec_*)rec);
                        goto next;
                    }
                }
            }
        }
        fl = FLD(unsigned long, rec, 0);
        if (fl & 1) {
            rule = FLD(char*, rec, 4);
            p = FLD(char*, rule, 0x18);
            l12 = (unsigned long)p;
            if (p == 0) goto run9a0;
            if (FLD(unsigned long, p, 0) != 0) goto run9b0;
        run9a0:
            if (FLD(void*, FLD(char*, rec, 4), 0x2C) == 0) goto next;
        run9b0:
            lbl_8054DDF4 = 0;
            r = SCR_u32_Run(0, 0, (SCR_tt_Rule_*)FLD(char*, rec, 4), 3, (unsigned long**)&l12, &l8);
            if (l8 == 0) r = fn_8007E2C0();
            if (r != 0) RuleSetRunningFalse((SCR_tt_RuleExec_*)rec);
            goto next;
        }
        rule = FLD(char*, rec, 4);
        p = FLD(char*, rule, 0x18);
        l12 = (unsigned long)p;
        if (p == 0) goto run9f8a;
        if (FLD(unsigned long, p, 0) == 0) goto run9f8a;
        goto run9f8b;
    run9f8a:
        if (FLD(void*, FLD(char*, rec, 4), 0x2C) == 0) goto append;
    run9f8b:
        lbl_8054DDF4 = 0;
        r = SCR_u32_Run(0, 0, (SCR_tt_Rule_*)FLD(char*, rec, 4), 3, (unsigned long**)&l12, &l8);
        if (l8 == 0) r = fn_8007E2C0();
        if (r != 0) goto next;
    append:
        FLD(void*, rec, 0x14) = list;
        list = rec;
        FLD(unsigned long, rec, 0) |= 4;
    next:
        i = i + 1;
        off += 0x18;
    }

    // second pass: records on the list, mode 2
    r29 = list;
    while (r29) {
        rule = FLD(char*, r29, 4);
        p = FLD(char*, rule, 0x14);
        l12 = (unsigned long)p;
        if (p == 0) goto run2a;
        if (FLD(unsigned long, p, 0) != 0) goto run2b;
    run2a:
        if (FLD(void*, rule, 0x28) == 0) goto flag1;
    run2b:
        lbl_8054DDF4 = 0;
        r = SCR_u32_Run(0, 0, (SCR_tt_Rule_*)rule, 2, (unsigned long**)&l12, &l8);
        if (l8 == 0) r = fn_8007E2C0();
        if (r != 0) FLD(unsigned long, r29, 0) |= 1;
        goto step2;
    flag1:
        FLD(unsigned long, r29, 0) |= 1;
    step2:
        r29 = FLD(char*, r29, 0x14);
    }
}

// NONMATCHING: 97.6% one extra zero load in the prologue and one register move in the default group loop (logic verified)
void SCR::ApplyProcessRulesGroups() {
    char* self = (char*)this;
    char* r27;
    char* l8;
    unsigned long fl;
    unsigned long j;
    unsigned long off;
    long k;
    unsigned long type;
    char* T;
    char* ex;
    char* g;
    char* rec;
    char* rule;
    unsigned long cnt;
    unsigned long i;
    unsigned long idx;
    char* list2;

    FLD(void*, self, 0xE8) = 0;
    list2 = 0;
    i = 0;
    off = 0;
    goto cond1;
body1:
    rec = FLD(char*, self, 0xE0) + off;
    if ((FLD(unsigned long, rec, 0) & 1) == 0) goto skip1;
    rule = FLD(char*, rec, 4);
    T = FLD(char*, rule, 0x20);
    idx = FLD(unsigned short, rule, 0xC);
    if (!(idx < FLD(unsigned long, T, 0x10))) {
        FLD(void*, rec, 0x14) = FLD(void*, self, 0xE8);
        FLD(void*, self, 0xE8) = rec;
    } else {
        g = FLD(char*, T, 0xC) + idx * 0x14;
        if (FLD(unsigned long, g, 8) & 0x10000) goto skip1;
        FLD(void*, g, 0x10) = list2;
        list2 = g;
        FLD(unsigned long, g, 8) |= 0x10000;
    }
skip1:
    i = i + 1;
    off += 0x18;
cond1:
    if (i < FLD(unsigned long, self, 0xE4)) goto body1;
    goto cond2;

body2:
    g = list2;
    r27 = 0;
    type = FLD(unsigned long, g, 8) & 0xF;
    if (type == 1) goto case1;
    if (type == 2) goto case2;
    if (type == 3) goto case3;
    // default: every rule of the group, keep the one with the lowest priority
    for (j = 0; j < FLD(unsigned long, g, 0); j++) {
        rule = FLD(char*, FLD(char*, g, 4), j * 4);
        ex = FLD(char*, self, 0xE0) + FLD(unsigned long, rule, 0x10) * 0x18;
        if (!(FLD(unsigned long, ex, 0) & 1)) continue;
        if (!r27) {
            r27 = ex;
            continue;
        }
        if (FLD(unsigned short, FLD(char*, r27, 4), 0xE) >= FLD(unsigned short, FLD(char*, ex, 4), 0xE)) {
            RuleSetRunningFalse((SCR_tt_RuleExec_*)r27);
            r27 = ex;
        } else {
            RuleSetRunningFalse((SCR_tt_RuleExec_*)ex);
        }
    }
    goto endcase;

case1:
    r27 = (char*)ResetApplyGrpRule((SCR_tt_RuleGroup_*)g, (SCR_tt_RuleGroupExec_**)&l8);
    if (r27) goto endcase;
c1loop:
    j = 0;
    goto c1cond;
c1body:
    rule = FLD(char*, FLD(char*, g, 4), j * 4);
    ex = FLD(char*, self, 0xE0) + FLD(unsigned long, rule, 0x10) * 0x18;
    fl = FLD(unsigned long, ex, 0);
    if (!(fl & 1)) goto c1next;
    if (fl & 8) goto c1next;
    l8 = FLD(char*, self, 0xEC) + FLD(unsigned long, g, 0xC) * 8;
    if ((unsigned long)FLD(long, l8, 4) + 0x10000 == 0xFFFF) {
        FLD(long, l8, 4) = FLD(unsigned short, rule, 0xE);
        r27 = ex;
        goto c1next;
    }
    if ((unsigned long)FLD(long, l8, 4) <= (unsigned long)FLD(unsigned short, rule, 0xE)) goto c1next;
    if (r27) RuleSetRunningFalse((SCR_tt_RuleExec_*)r27);
    FLD(long, l8, 4) = FLD(unsigned short, rule, 0xE);
    r27 = ex;
c1next:
    j = j + 1;
c1cond:
    if (j < FLD(unsigned long, g, 0)) goto c1body;
    if (!r27) {
        for (j = 0; j < FLD(unsigned long, g, 0); j++) {
            rule = FLD(char*, FLD(char*, g, 4), j * 4);
            ex = FLD(char*, self, 0xE0) + FLD(unsigned long, rule, 0x10) * 0x18;
            FLD(unsigned long, ex, 0) &= ~8ul;
        }
    }
    if (!r27) goto c1loop;
    goto endcase;

case2:
    r27 = (char*)ResetApplyGrpRule((SCR_tt_RuleGroup_*)g, (SCR_tt_RuleGroupExec_**)&l8);
    if (r27) goto endcase;
    cnt = 0;
    for (j = 0; j < FLD(unsigned long, g, 0); j++) {
        rule = FLD(char*, FLD(char*, g, 4), j * 4);
        ex = FLD(char*, self, 0xE0) + FLD(unsigned long, rule, 0x10) * 0x18;
        if (FLD(unsigned long, ex, 0) & 1) cnt++;
    }
    k = fn_80035C10(0, (long)cnt);
    for (j = 0; j < FLD(unsigned long, g, 0); j++) {
        rule = FLD(char*, FLD(char*, g, 4), j * 4);
        ex = FLD(char*, self, 0xE0) + FLD(unsigned long, rule, 0x10) * 0x18;
        if (!(FLD(unsigned long, ex, 0) & 1)) continue;
        if (k == 0) {
            FLD(long, l8, 4) = FLD(unsigned short, rule, 0xE);
            r27 = ex;
            goto endcase;
        }
        k = k - 1;
    }
    goto endcase;

case3:
    r27 = (char*)ResetApplyGrpRule((SCR_tt_RuleGroup_*)g, (SCR_tt_RuleGroupExec_**)&l8);
    if (r27) goto endcase;
c3loop:
    cnt = 0;
    for (j = 0; j < FLD(unsigned long, g, 0); j++) {
        rule = FLD(char*, FLD(char*, g, 4), j * 4);
        ex = FLD(char*, self, 0xE0) + FLD(unsigned long, rule, 0x10) * 0x18;
        fl = FLD(unsigned long, ex, 0);
        if ((fl & 1) && !(fl & 8)) cnt++;
    }
    if (cnt == 0) {
        for (j = 0; j < FLD(unsigned long, g, 0); j++) {
            rule = FLD(char*, FLD(char*, g, 4), j * 4);
            ex = FLD(char*, self, 0xE0) + FLD(unsigned long, rule, 0x10) * 0x18;
            FLD(unsigned long, ex, 0) &= ~8ul;
        }
    }
    if (cnt == 0) goto c3loop;
    k = fn_80035C10(0, (long)cnt);
    for (j = 0; j < FLD(unsigned long, g, 0); j++) {
        rule = FLD(char*, FLD(char*, g, 4), j * 4);
        ex = FLD(char*, self, 0xE0) + FLD(unsigned long, rule, 0x10) * 0x18;
        fl = FLD(unsigned long, ex, 0);
        if (!((fl & 1) && !(fl & 8))) continue;
        if (k == 0) {
            FLD(long, l8, 4) = FLD(unsigned short, rule, 0xE);
            r27 = ex;
            goto endcase;
        }
        k = k - 1;
    }
    goto endcase;

endcase:
    if (r27) {
        FLD(void*, r27, 0x14) = FLD(void*, self, 0xE8);
        FLD(void*, self, 0xE8) = r27;
    }
    list2 = FLD(char*, g, 0x10);
cond2:
    if (list2) goto body2;
}

// RuleSetRunningFalse follows its callers ApplyProcessRules / ApplyProcessRulesGroups (the target calls it out of line).
void SCR::RuleSetRunningFalse(SCR_tt_RuleExec_* rp) {
    char* r = (char*)rp;
    unsigned long f = FLD(unsigned long, r, 0);
    char* rule = FLD(char*, r, 4);
    unsigned long c = f & ~1ul;
    FLD(unsigned long, r, 0) = c;
    FLD(unsigned long, r, 8) = FLD(unsigned long, rule, 0x1C);
    if (FLD(unsigned short, rule, 0xA) & 1) {
        FLD(unsigned long, r, 0) = c | 2;
    }
}

// ResetApplyGrpRule follows ApplyProcessRulesGroups (the target calls it out of line).
// NONMATCHING: 99.0% register choice for the return value (logic verified)
SCR_tt_RuleExec_* SCR::ResetApplyGrpRule(SCR_tt_RuleGroup_* grpp, SCR_tt_RuleGroupExec_** out) {
    char* self = (char*)this;
    char* grp = (char*)grpp;
    char* entry = FLD(char*, self, 0xEC) + FLD(unsigned long, grp, 0xC) * 8;
    *out = (SCR_tt_RuleGroupExec_*)entry;
    char* ret = 0;
    if ((unsigned long)FLD(long, entry, 4) + 0x10000 != 0xFFFF) {
        char* rule = FLD(char*, FLD(char*, grp, 4), FLD(long, entry, 4) * 4);
        char* rec = FLD(char*, self, 0xE0) + FLD(unsigned long, rule, 0x10) * 0x18;
        ret = rec;
        if (FLD(void*, rec, 4) == rule) {
            FLD(long, entry, 4) = -1;
            ret = 0;
        }
        if (!(FLD(unsigned long, rec, 0) & 1)) {
            FLD(long, *out, 4) = -1;
            ret = 0;
        }
    }
    return (SCR_tt_RuleExec_*)ret;
}

void SCR::ApplyCallback(ViD_tt_EngCallback_* cb, void* arg) {
    char* c = (char*)cb;
    void* sig = FLD(void*, c, 0xC);
    FLD(unsigned long, lbl_8054DDF0, 0x23818) = FLD(unsigned long, c, 4);
    lbl_8054DDF4 = 0;
    if (arg) {
        CallEGLTrigger((SCR_tt_Signal_*)sig, (ViD_tt_Stock_*)arg, 0);
    } else {
        char stock[0x98];
        CallEGLTrigger((SCR_tt_Signal_*)sig, (ViD_tt_Stock_*)stock, 0);
    }
    FLD(unsigned long, lbl_8054DDF0, 0x23814) = 0;
    FLD(unsigned long, lbl_8054DDF0, 0x23818) = 0;
}

unsigned long SCR::CallEGLTrigger(SCR_tt_Signal_* sig, ViD_tt_Stock_* stock, unsigned long flag) {
    if (flag) SCR_ResetStack();
    if (fn_80165678() == 0) {
        SCR_eval_KEYWORD_inprocstack(0);
        SCR_PushE(stock, 0x8c);
        unsigned long r = CallSignal(sig, stock, 0);
        if (r == 3) goto zero;
        if (r == 4) goto zero;
        return (unsigned long)fn_8007E2C0();
    zero:
        return 0;
    }
    return CallSignal(sig, stock, 0);
}

unsigned long SCR::CallTrigger(SCR_tt_Trigger_* trig, unsigned long flag) {
    char* t = (char*)trig;
    if (flag) SCR_ResetStack();
    if (fn_80165678() == 0) {
        SCR_eval_KEYWORD_inprocstack(0);
        SCR_PushE(t + 0x54, 0x8c);
        unsigned long r = CallSignal((SCR_tt_Signal_*)trig, (ViD_tt_Stock_*)(t + 0x54), 0);
        if (r == 3) goto zero;
        if (r == 4) goto zero;
        return (unsigned long)fn_8007E2C0();
    zero:
        return 0;
    }
    return CallSignal((SCR_tt_Signal_*)trig, (ViD_tt_Stock_*)(t + 0x54), 0);
}

// NONMATCHING: 94.7% argument register scheduling around the context save (logic verified)
unsigned long SCR::CallSignal(SCR_tt_Signal_* sig, ViD_tt_Stock_* stock, unsigned long* outp) {
    char* s = (char*)sig;
    unsigned long save[3];
    fn_80165678();
    if (FLD(void*, s, 0x4C)) fn_800DE380(save, FLD(char*, s, 0x4C));
    unsigned long r31;
    if (fn_80165678() == 0) {
        typedef unsigned long (*ExecFn)(SCR_tt_Function_*, SCR_tt_Procedure_*);
        r31 = ((ExecFn)SCR_eval_KEYWORD_executecall)(0, (SCR_tt_Procedure_*)FLD(void*, s, 0x50));
    } else if (FLD(void*, s, 0x4C)) {
        r31 = ((SCR_CbS)FLD(void*, s, 0x50))(FLD(void*, FLD(char*, s, 0x4C), 0x17C), stock);
    } else if (FLD(void*, s, 0x50)) {
        r31 = ((SCR_CbS)FLD(void*, s, 0x50))(0, stock);
    } else {
        r31 = 0;
    }
    if (FLD(void*, s, 0x4C)) fn_800DE450(save);
    if (fn_80165678() != 0) return r31;
    void* s4c = FLD(void*, s, 0x4C);
    if (s4c == 0 || s4c == FLD(void*, lbl_8054DDF0, 0x2380C)) {
        if (r31 == 3) return 3;
        if (r31 == 4) return 4;
    }
    if (outp) return (unsigned long)((char*)outp + 4);
    return 0;
}

// fn_800DE380 / fn_800DE450 follow CallSignal (the target calls them out of line).
// fn_800DE380 saves the current context into out[0..2] and switches the current entry to fn (r4).
// NONMATCHING: 98.1% register allocation of the context save (logic verified)
extern "C" void fn_800DE380(unsigned long* out, char* fn) {
    out[0] = FLD(unsigned long, lbl_8054DDF0, 0x23808);
    out[1] = FLD(unsigned long, lbl_8054DDF0, 0x23810);
    out[2] = FLD(unsigned long, SCR_Cur(), 4);
    if (fn == FLD(char*, lbl_8054DDF0, 0x23810)) return;
    if (fn == FLD(char*, SCR_Cur(), 4)) return;
    FLD(void*, SCR_Cur(), 4) = fn;
    if (FLD(unsigned long, fn, 4) & 0x40) {
        FLD(unsigned long, lbl_8054DDF0, 0x23804) = 0;
        FLD(unsigned long, lbl_8054DDF0, 0x23808) = 0;
    } else {
        FLD(unsigned long, lbl_8054DDF0, 0x23804) = FLD(unsigned long, fn, 0x18);
        FLD(unsigned long, lbl_8054DDF0, 0x23808) = FLD(unsigned long, fn, 0x18);
    }
    FLD(void*, lbl_8054DDF0, 0x2380C) = fn;
    FLD(void*, lbl_8054DDF0, 0x23810) = fn;
}

// NONMATCHING: 90.5% per-store reload of the source words (logic verified)
extern "C" void fn_800DE450(unsigned long* in) {
    FLD(unsigned long, lbl_8054DDF0, 0x23804) = in[0];
    FLD(unsigned long, lbl_8054DDF0, 0x23808) = in[0];
    FLD(unsigned long, lbl_8054DDF0, 0x2380C) = in[1];
    FLD(unsigned long, lbl_8054DDF0, 0x23810) = in[1];
    FLD(unsigned long, SCR_Cur(), 4) = in[2];
}
