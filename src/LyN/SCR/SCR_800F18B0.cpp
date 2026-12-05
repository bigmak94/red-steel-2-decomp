// Script API: SCR natives, rules, filters, triggers and signals (packet D0483): engine 0x800F18B0-0x800F2348.
// Script-VM globals (same layout as ACT_8008DB5C.cpp): lbl_8054DDF0 holds the current-handle word at +0x2380C
// (bit 0 = unresolved, bit 16 = universe pool, else the SCR pool at +0x23804), the pending handle at +0x23810.
// The SCR-context record at lbl_8054DDF0 is 0x238 bytes per level, indexed by the word at lbl_8054DDF0[0].
// Rule table: SCR +0xE0, 0x18-byte entries, flags word at entry+0 (0x2 = paused, 0x1 cleared when paused).
#include "LyN/lyn.h"

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))

struct SCR_tt_Signal_;
struct SCR_tt_Trigger_;
struct SCR_tt_TypeRule_;

extern char* lbl_8054DDF0;                  // script-VM globals (see header)
extern char* lbl_8054DD84;                  // universe (ViD singleton)
extern void** lbl_8054DE1C;                 // pointer stack base
extern unsigned long lbl_8054DE20;          // pointer stack byte cursor
extern unsigned long lbl_8054DE24;          // pointer stack count

extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned short gen);
extern "C" long fn_8007E2C0();              // pop long
extern "C" void fn_8007E434(long v);        // push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);   // push vector
extern "C" void* fn_800CC538(unsigned long size); // VM temp block
extern "C" void fn_800DA418(char* scr, char* rec);
extern "C" void fn_800D09A8(char* scr, long mode);
extern "C" ViD_tt_Stock_* fn_800F0E20();
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void SCR_PushE(void* p, unsigned long n);
void SCR_eval_KEYWORD_inprocstack(unsigned long* out);

// Takes the current handle (resolves it when bit 0 is set, then the pending handle becomes current).
#define SCR_TAKE_CUR(dst) {                                                                                      char* s_ = lbl_8054DDF0 + 0x20000;                                                                       unsigned long v_ = U32(s_, 0x380C);                                                                      if (v_ & 1) {                                                                                                if (v_ & 0x10000) {                                                                                          U32(lbl_8054DDF0 + 0x20000, 0x380C) = (unsigned long)fn_80076DE4(lbl_8054DD84,                                                   PTR(lbl_8054DD84, 0xc) + 0x18, (v_ & 0xFFFF0000) >> 17,                                                  (unsigned short)((v_ & 0xFFFF) >> 1));                                                           } else {                                                                                                     U32(lbl_8054DDF0 + 0x20000, 0x380C) = (unsigned long)fn_80076DE4(lbl_8054DD84,                                                   PTR(s_, 0x3804) + 0x2c, (v_ & 0xFFFF0000) >> 17,                                                         (unsigned short)((v_ & 0xFFFF) >> 1));                                                           }                                                                                                    }                                                                                                        dst = PTR(lbl_8054DDF0 + 0x20000, 0x380C);                                                               U32(lbl_8054DDF0 + 0x20000, 0x380C) = U32(lbl_8054DDF0 + 0x20000, 0x3810);                           }

class ViD {
public:
    void AddFilter(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
    static void ResetStock(ViD_tt_Stock_* stock);
};

struct SCR {
    static unsigned long CallSignal(SCR_tt_Signal_* sig, ViD_tt_Stock_* stock, unsigned long* outp);
};

// Vector record getter: 12-byte vectors at +0x130 of the object, indexed.
extern "C" void fn_800F18B0(char* obj, long idx, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(obj + idx * 12 + 0x130));
}

// Native: push vector record idx of the current object (idx popped).
// NONMATCHING: 87.5% handle-take register allocation (base pointer and resolve sequence)
extern "C" char* fn_800F18CC(char* pc) {
    char* cur;
    SCR_TAKE_CUR(cur);
    MTH_tt_Vector3 v;
    fn_800F18B0(cur, fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

// Script API: ViD::AddFilter with five longs (the first argument is the first pushed value).
void SCR_AddFilter_C(long a, long b, long c, long d, long e) {
    ((ViD*)lbl_8054DD84)->AddFilter(a, b, c, d, e);
}

// Native: five popped longs go to SCR_AddFilter_C (last pop = first argument).
// NONMATCHING: 98.5% pop-to-argument register order differs
extern "C" char* fn_800F19DC(char* pc) {
    long e = fn_8007E2C0();
    long d = fn_8007E2C0();
    long c = fn_8007E2C0();
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    SCR_AddFilter_C(a, b, c, d, e);
    return pc + 4;
}

// Unpause: clears the paused bit (0x2) of the rule referenced by rec+0x40 (1-based index).
// NONMATCHING: 98.8% branch layout of the flag test
extern "C" void fn_800F1A48(char* scr, char* rec) {
    fn_800DA418(scr, rec);
    unsigned long idx = U32(rec, 0x40);
    if (idx) {
        char* e = PTR(scr, 0xe0) + idx * 0x18;
        unsigned long f = U32(e, -0x18);
        if (f & 2) {
            U32(e, -0x18) = f & ~2UL;
        }
    }
}

// Native: allocates a 0x44 record and unpauses with it.
// NONMATCHING: 87.0% handle-take register allocation (base pointer and resolve sequence)
extern "C" char* fn_800F1AA8(char* pc) {
    char* cur;
    SCR_TAKE_CUR(cur);
    char* blk = (char*)fn_800CC538(0x44);
    fn_800F1A48(cur, blk);
    return pc + 4;
}

// Pause a rule: sets the paused bit (0x2) and clears bit 0 of the rule referenced by rule+0x40 (1-based).
// NONMATCHING: 99.0% one register differs in the flag update
void SCR_RulePause_C(SCR* scr, SCR_tt_TypeRule_* rule) {
    char* s = (char*)scr;
    char* r = (char*)rule;
    fn_800DA418(s, r);
    unsigned long idx = U32(r, 0x40);
    if (idx) {
        unsigned long f = U32(PTR(s, 0xe0) + idx * 0x18, -0x18);
        if (!(f & 2)) {
            U32(PTR(s, 0xe0) + idx * 0x18, -0x18) = f | 2;
            idx = U32(r, 0x40);
            U32(PTR(s, 0xe0) + idx * 0x18, -0x18) = U32(PTR(s, 0xe0) + idx * 0x18, -0x18) & ~1UL;
        }
    }
}

// Native: allocates a 0x44 record, links it to the current handle and pauses the rule.
// NONMATCHING: 87.9% handle-take register allocation (base pointer and resolve sequence)
extern "C" char* fn_800F1C00(char* pc) {
    char* cur;
    SCR_TAKE_CUR(cur);
    char* blk = (char*)fn_800CC538(0x44);
    fn_800DA418(cur, blk);
    SCR_RulePause_C((SCR*)cur, (SCR_tt_TypeRule_*)blk);
    return pc + 4;
}

// Pause the rule of the current context record (word at +0x2C of the record at lbl_8054DDF0[0]).
// NONMATCHING: 97.0% schedule of the second flag update
void SCR_RulePauseMe_C(SCR* scr) {
    char* s = (char*)scr;
    char* rec = lbl_8054DDF0 + U32(lbl_8054DDF0, 0) * 0x238;
    unsigned long idx = U32(rec, 0x2c);
    unsigned long f = U32(PTR(s, 0xe0), idx * 0x18);
    if (f & 2) {
        return;
    }
    U32(PTR(s, 0xe0), idx * 0x18) = f | 2;
    idx = U32(rec, 0x2c);
    U32(PTR(s, 0xe0), idx * 0x18) = U32(PTR(s, 0xe0), idx * 0x18) & ~1UL;
}

// Native: pauses the current context's rule, returns the step size 4.
// NONMATCHING: 85.1% handle-take register allocation (base pointer and resolve sequence)
extern "C" long fn_800F1D3C() {
    char* cur;
    SCR_TAKE_CUR(cur);
    SCR_RulePauseMe_C((SCR*)cur);
    return 4;
}

// Model list of the SCR: linked through +0x0, key at +0x40.
struct SCR_ModelNode_ {
    SCR_ModelNode_* next;
    char pad[0x3c];
    unsigned long key;
};

long SCR_IsModel_C(SCR* scr, unsigned long key) {
    for (SCR_ModelNode_* m = (SCR_ModelNode_*)PTR(scr, 0x24); m; m = m->next) {
        if (m->key == key) {
            return 1;
        }
    }
    return 0;
}

// Native: pops a key, pushes 1 if the current SCR has that model.
// NONMATCHING: 87.0% handle-take register allocation (base pointer and resolve sequence)
extern "C" char* fn_800F1E2C(char* pc) {
    char* cur;
    SCR_TAKE_CUR(cur);
    fn_8007E434(SCR_IsModel_C((SCR*)cur, fn_8007E2C0()));
    return pc + 4;
}

unsigned long SCR_ModelKeyGet_C(SCR* scr) {
    SCR_ModelNode_* m = (SCR_ModelNode_*)PTR(scr, 0x24);
    if (m) {
        return m->key;
    }
    return 0;
}

// Native: pushes the key of the first model of the current SCR.
// NONMATCHING: 86.2% handle-take register allocation (base pointer and resolve sequence)
extern "C" char* fn_800F1F24(char* pc) {
    char* cur;
    SCR_TAKE_CUR(cur);
    fn_8007E434((long)SCR_ModelKeyGet_C((SCR*)cur));
    return pc + 4;
}

struct SCR_Lib { char pad[0xc]; unsigned long key; };
struct SCR_LibBlock { SCR_LibBlock* next; char pad[0x20 - 4]; SCR_Lib** libs; unsigned long count; };

long SCR_HasLib_C(SCR* scr, unsigned long key) {
    for (SCR_LibBlock* b = (SCR_LibBlock*)PTR(scr, 0x24); b; b = b->next) {
        for (unsigned long i = 0; i < b->count; i++) {
            SCR_Lib* l = b->libs[i];
            if (l && key == l->key) return 1;
        }
    }
    return 0;
}

// Native: pops a key, pushes 1 if the current SCR has the library.
// NONMATCHING: 87.0% handle-take register allocation (base pointer and resolve sequence)
extern "C" char* fn_800F2050(char* pc) {
    char* cur;
    SCR_TAKE_CUR(cur);
    fn_8007E434(SCR_HasLib_C((SCR*)cur, fn_8007E2C0()));
    return pc + 4;
}

// Native: resolves the current handle, then calls fn_800D09A8(cur, 1).
// NONMATCHING: 86.2% handle-take register allocation (base pointer and resolve sequence)
extern "C" char* fn_800F212C(char* pc) {
    char* cur;
    SCR_TAKE_CUR(cur);
    fn_800D09A8(cur, 1);
    return pc + 4;
}

void SCR_ResetStock_C(ViD_tt_Stock_* stk) {
    ViD::ResetStock(stk);
}

// Native: resets the stock returned by fn_800F0E20.
extern "C" char* fn_800F2200(char* pc) {
    ViD::ResetStock(fn_800F0E20());
    return pc + 4;
}

unsigned long SCR_CallTrigger_C(SCR_tt_Trigger_* trig) {
    return SCR::CallSignal((SCR_tt_Signal_*)trig, (ViD_tt_Stock_*)((char*)trig + 0x54), 0);
}


SCR_tt_Trigger_* SCR_Pop_triggerptr();
// NONMATCHING: 89.7% the trigger+0x54 address is shared (CSE) where the target recomputes it
void SCR_CallTrigger(unsigned long* p) {
    SCR_tt_Trigger_* trig = SCR_Pop_triggerptr();
    SCR_eval_KEYWORD_inprocstack(p);
    SCR_PushE((char*)trig + 0x54, 0x8c);
    SCR::CallSignal((SCR_tt_Signal_*)trig, (ViD_tt_Stock_*)((char*)trig + 0x54), p);
}

// Pops one trigger pointer from the pointer stack.
SCR_tt_Trigger_* SCR_Pop_triggerptr() {
    unsigned long sp = lbl_8054DE20;
    unsigned long k;
    lbl_8054DE20 = sp - 0xe0;
    k = lbl_8054DE24 - 1;
    lbl_8054DE24 = k;
    return (SCR_tt_Trigger_*)lbl_8054DE1C[k];
}

unsigned long SCR_CallSignal_C(SCR_tt_Signal_* sig, ViD_tt_Stock_* stk) {
    return SCR::CallSignal(sig, stk, 0);
}

// Native: copies the 0x54-byte trigger popped from the pointer stack and calls its signal with the stock fn_800F0E20.
extern "C" void fn_800F22C4(unsigned long* pc) {
    char buf[0x54];
    ViD_tt_Stock_* stk = fn_800F0E20();
    unsigned long sp = lbl_8054DE20;
    unsigned long k;
    lbl_8054DE20 = sp - 0x54;
    k = lbl_8054DE24 - 1;
    lbl_8054DE24 = k;
    memcpy(buf, lbl_8054DE1C[k], 0x54);
    SCR_eval_KEYWORD_inprocstack(0);
    SCR_PushE(stk, 0x8c);
    SCR::CallSignal((SCR_tt_Signal_*)buf, stk, pc);
}
