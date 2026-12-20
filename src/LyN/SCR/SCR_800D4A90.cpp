// Script API: SCR variable evaluators (KEYWORD_*var*, fctvar, globalvar EX, modelvar, initvar), 0x800D4A90-0x800D5D98 (packet D0497).
// Frame stack: lbl_8054DDF0 word 0 = current entry index; entry = 0x238 bytes; +0x08/+0x0C/+0x10 owner handles
// (owner = *handle, first non-null of +8, +0x10, else +0x0C), +0x14 array handle, +0x1C array index, +0x20 frame base.
// Owner +0x24 = record table, stride 0x2C (+0x08 offset, +0x0C size, +0x10/+0x14/+0x18 dims, +0x20 u16 flags).
// Pending scope word at lbl_8054DDF0+0x2380C (bit 0 = packed request, resolved like ACT_TAKE_CUR), pop from +0x23810.
#include "LyN/lyn.h"

#define U32AT(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTRAT(p, o) (*(char**)((char*)(p) + (o)))

struct SCR {
    char pad0[0xD0];
    char* baseD0;                                           // +0xD0 base of the initvar area
    char* baseD4;                                           // +0xD4 base of the global var area
    char* pt_SearchVarInfoVarByName(char* name);
    void* GetModelVarAdress(unsigned long id, unsigned long n);
    char* GlobAdr_(unsigned long o) { return baseD4 + o; }
};

// Script-VM frame entry (0x238 bytes); lbl_8054DDF0 is an array of them and entry 0's first word is the current index.
struct SCR_Rec_ {
    unsigned long idx;       // +0x00 (entry 0: current frame index)
    char* obj;               // +0x04
    char** p08;              // +0x08
    char** p0C;              // +0x0C
    char** p10;              // +0x10
    char pad14[0xC];         // +0x14
    char* base20;            // +0x20
    char pad24[0x238 - 0x24];
};
#define SCR_REC() (&((SCR_Rec_*)lbl_8054DDF0)[((SCR_Rec_*)lbl_8054DDF0)->idx])

// Record of an owner table (stride 0x2C) and of a VarInfo returned by the name search: same layout.
struct SCR_Var_ {
    char pad0[8];
    unsigned long off;                                      // +0x08
    unsigned long size;                                     // +0x0C
    unsigned long d0;                                       // +0x10 (count / first dimension)
    unsigned long d1;                                       // +0x14
    unsigned long d2;                                       // +0x18
    unsigned long pad1;                                     // +0x1C
    unsigned short flags;                                   // +0x20
    char pad2[0xA];
};

extern "C" long fn_8007E2C0();                              // VM pop (long)
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);  // ViD::po_ModifierGetByType in R4

extern char* lbl_8054DDF0;                                // script-VM frame stack / pending scope state
extern void* lbl_8054DD84;                                  // universe (ViD singleton)
extern long lbl_8054DE10;                                   // frame base offset for locals
extern char** lbl_8054DE1C;                                 // VM stack: pointer per slot
extern long lbl_8054DE20;                                   // VM stack: byte offset of the top
extern long lbl_8054DE24;                                   // VM stack: slot count

void SCR_ResetStack();
void SCR_PushE(void* p, unsigned long n);

// Current frame entry: lbl_8054DDF0 + index * 0x238.
#define SCR_CTX() ((char*)lbl_8054DDF0 + U32AT(lbl_8054DDF0, 0) * 0x238)

// Owner table of the frame entry ctx: *handle of the first non-null of +0x08, +0x10, else +0x0C.
#define SCR_CTX_TABLE(ctx, tab) \
    char* tab; { char* o_; \
        if (PTRAT(ctx, 0x8)) o_ = PTRAT(PTRAT(ctx, 0x8), 0); \
        else if (PTRAT(ctx, 0x10)) o_ = PTRAT(PTRAT(ctx, 0x10), 0); \
        else o_ = PTRAT(PTRAT(ctx, 0xC), 0); \
        tab = PTRAT(o_, 0x24); }

// Record idx of the owner selected like SCR_CTX_TABLE; the index is scaled inside each branch (a1/a2/a3 forms).
#define SCR_CTX_REC(ctx, idx, rec)     SCR_Var_* rec;     if (PTRAT(ctx, 0x8)) { rec = (SCR_Var_*)(PTRAT(PTRAT(PTRAT(ctx, 0x8), 0), 0x24) + (idx) * 0x2c); }     else if (PTRAT(ctx, 0x10)) { rec = (SCR_Var_*)(PTRAT(PTRAT(PTRAT(ctx, 0x10), 0), 0x24) + (idx) * 0x2c); }     else { rec = (SCR_Var_*)(PTRAT(PTRAT(PTRAT(ctx, 0xC), 0), 0x24) + (idx) * 0x2c); }

// Takes the current SCR: resolves the packed pending request at +0x2380C, then dequeues it (+0x23810 becomes head).
#define SCR_TAKE_CUR(dst) { \
    char* s_ = lbl_8054DDF0 + 0x20000; \
    unsigned long v_ = U32AT(s_, 0x380c); \
    if (v_ & 1) { \
        if (v_ & 0x10000) { \
            U32AT(lbl_8054DDF0, 0x2380c) = (unsigned long)fn_80076DE4(lbl_8054DD84, PTRAT(lbl_8054DD84, 0xc) + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); \
        } else { \
            U32AT(lbl_8054DDF0, 0x2380c) = (unsigned long)fn_80076DE4(lbl_8054DD84, PTRAT(s_, 0x3804) + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); \
        } \
    } \
    dst = (SCR*)U32AT(lbl_8054DDF0, 0x2380c); \
    U32AT(lbl_8054DDF0, 0x2380c) = U32AT(lbl_8054DDF0, 0x23810); \
}

unsigned long* SCR_eval_KEYWORD_intdecaffect(unsigned long* pc) {
    long* dst = (long*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = *dst - 1;
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_floatincaffect(unsigned long* pc) {
    float* dst = (float*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst += 1.0f;
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_floatdecaffect(unsigned long* pc) {
    float* dst = (float*)lbl_8054DE1C[lbl_8054DE24 - 1];
    *dst = *dst - 1.0f;
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_localvar(unsigned long* pc) {
    char* ctx;
    unsigned long idx;
    ctx = SCR_CTX();
    idx = pc[1];
    SCR_CTX_TABLE(ctx, tab);
    SCR_Var_* rec = (SCR_Var_*)(tab + idx * 0x2c);
    unsigned short flags = rec->flags;
    unsigned long size = rec->size;
    unsigned long off = rec->off;
    if (flags & 0x2000) {
        SCR_PushE(*(void**)(U32AT(ctx, 0x20) + lbl_8054DE10 + off), size);
    } else {
        SCR_PushE((void*)(U32AT(ctx, 0x20) + lbl_8054DE10 + off), size);
    }
    return pc + 2;
}

void SCR_PushE(void* p, unsigned long n) {
    lbl_8054DE20 += n;
    lbl_8054DE1C[lbl_8054DE24++] = (char*)p;
}

unsigned long* SCR_eval_KEYWORD_localvar_intincaffect(unsigned long* pc) {
    char* ctx;
    unsigned long idx;
    ctx = SCR_CTX();
    idx = pc[1];
    SCR_CTX_TABLE(ctx, tab);
    SCR_Var_* rec = (SCR_Var_*)(tab + idx * 0x2c);
    unsigned short flags = rec->flags;
    unsigned long off = rec->off;
    long* dst;
    if (flags & 0x2000) {
        dst = *(long**)(U32AT(ctx, 0x20) + lbl_8054DE10 + off);
    } else {
        dst = (long*)(U32AT(ctx, 0x20) + lbl_8054DE10 + off);
    }
    *dst = *dst + 1;
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_localvar_intdecaffect(unsigned long* pc) {
    char* ctx;
    unsigned long idx;
    ctx = SCR_CTX();
    idx = pc[1];
    SCR_CTX_TABLE(ctx, tab);
    SCR_Var_* rec = (SCR_Var_*)(tab + idx * 0x2c);
    unsigned short flags = rec->flags;
    unsigned long off = rec->off;
    long* dst;
    if (flags & 0x2000) {
        dst = *(long**)(U32AT(ctx, 0x20) + lbl_8054DE10 + off);
    } else {
        dst = (long*)(U32AT(ctx, 0x20) + lbl_8054DE10 + off);
    }
    *dst = *dst - 1;
    return pc + 2;
}

// NONMATCHING: 99.5% only the register numbers of the two address terms in the direct branch differ (logic verified)
unsigned long* SCR_eval_KEYWORD_localvar_a1(unsigned long* pc) {
    unsigned long idx = fn_8007E2C0();
    char* ctx = SCR_CTX();
    SCR_CTX_REC(ctx, pc[1], rec);
    if (rec->flags & 0x4000) {
        SCR_PushE(*(char**)(lbl_8054DE10 + (rec->off + U32AT(ctx, 0x20))) + rec->size * idx, rec->size);
    } else {
        unsigned long elem = rec->size / rec->d0;
        unsigned long o = elem * idx;
        o += rec->off;
        SCR_PushE(lbl_8054DE10 + (PTRAT(ctx, 0x20) + o), elem);
    }
    return pc + 2;
}

// NONMATCHING: 95.4% the target re-derives the frame entry after the join (+4 bytes); the form that does (SCR_REC() base) scores 94.1% on register numbers (logic verified)
unsigned long* SCR_eval_KEYWORD_localvar_a2(unsigned long* pc) {
    unsigned long b;
    unsigned long a;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    char* ctx = SCR_CTX();
    SCR_CTX_REC(ctx, pc[1], rec);
    unsigned long d1 = rec->d1;
    unsigned long elem = rec->size / (rec->d0 * d1);
    unsigned long o = elem * (a + d1 * b);
    o += rec->off;
    SCR_PushE(lbl_8054DE10 + (PTRAT(ctx, 0x20) + o), elem);
    return pc + 2;
}

// NONMATCHING: 94.2% register numbers only (frame entry is re-derived after the join like the target; logic verified)
unsigned long* SCR_eval_KEYWORD_localvar_a3(unsigned long* pc) {
    unsigned long a = fn_8007E2C0();
    unsigned long b = fn_8007E2C0();
    unsigned long c = fn_8007E2C0();
    SCR_Var_* rec;
    if (PTRAT(SCR_CTX(), 0x8)) { rec = (SCR_Var_*)(PTRAT(PTRAT(PTRAT(SCR_CTX(), 0x8), 0), 0x24) + pc[1] * 0x2c); }
    else if (PTRAT(SCR_CTX(), 0x10)) { rec = (SCR_Var_*)(PTRAT(PTRAT(PTRAT(SCR_CTX(), 0x10), 0), 0x24) + pc[1] * 0x2c); }
    else { rec = (SCR_Var_*)(PTRAT(PTRAT(PTRAT(SCR_CTX(), 0xC), 0), 0x24) + pc[1] * 0x2c); }
    unsigned long d1 = rec->d1;
    unsigned long elem = rec->size / (rec->d0 * d1 * rec->d2);
    unsigned long i = rec->d2 * (b + d1 * c);
    i += a;
    unsigned long o = elem * i;
    o += rec->off;
    SCR_PushE(lbl_8054DE10 + (SCR_REC()->base20 + o), elem);
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_fctvar(unsigned long* pc) {
    char* ctx = SCR_CTX();
    char* owner = PTRAT(PTRAT(PTRAT(ctx, 0xC), 0x10), 0);
    char* val = ((char**)PTRAT(PTRAT(ctx, 0x14), 4))[U32AT(ctx, 0x1C)];
    SCR_Var_* tab = (SCR_Var_*)PTRAT(owner, 0x24);
    SCR_PushE(val + tab[pc[1]].off, tab[pc[1]].size);
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_fctvar_a1(unsigned long* pc) {
    unsigned long idx = fn_8007E2C0();
    char* ctx = SCR_CTX();
    char* owner = PTRAT(PTRAT(PTRAT(ctx, 0xC), 0x10), 0);
    char* val = ((char**)PTRAT(PTRAT(ctx, 0x14), 4))[U32AT(ctx, 0x1C)];
    SCR_Var_* rec = (SCR_Var_*)(PTRAT(owner, 0x24) + pc[1] * 0x2c);
    unsigned long elem = rec->size / rec->d0;
    unsigned long o = elem * idx;
    o += rec->off;
    SCR_PushE(val + o, elem);
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_fctvar_a2(unsigned long* pc) {
    unsigned long a = fn_8007E2C0();
    unsigned long b = fn_8007E2C0();
    char* ctx = SCR_CTX();
    char* owner = PTRAT(PTRAT(PTRAT(ctx, 0xC), 0x10), 0);
    char* val = ((char**)PTRAT(PTRAT(ctx, 0x14), 4))[U32AT(ctx, 0x1C)];
    SCR_Var_* rec = (SCR_Var_*)(PTRAT(owner, 0x24) + pc[1] * 0x2c);
    unsigned long d1 = rec->d1;
    unsigned long elem = rec->size / (rec->d0 * d1);
    unsigned long o = elem * (a + d1 * b);
    o += rec->off;
    SCR_PushE(val + o, elem);
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_fctvar_a3(unsigned long* pc) {
    unsigned long a = fn_8007E2C0();
    unsigned long b = fn_8007E2C0();
    unsigned long c = fn_8007E2C0();
    char* ctx = SCR_CTX();
    char* owner = PTRAT(PTRAT(PTRAT(ctx, 0xC), 0x10), 0);
    char* val = ((char**)PTRAT(PTRAT(ctx, 0x14), 4))[U32AT(ctx, 0x1C)];
    SCR_Var_* rec = (SCR_Var_*)(PTRAT(owner, 0x24) + pc[1] * 0x2c);
    unsigned long d1 = rec->d1;
    unsigned long elem = rec->size / (rec->d0 * d1 * rec->d2);
    unsigned long i = rec->d2 * (b + d1 * c);
    i += a;
    unsigned long o = elem * i;
    o += rec->off;
    SCR_PushE(val + o, elem);
    return pc + 2;
}

// Script global var by name: pc[1] caches the VarInfo (0xFFFFFFFF = unresolved), name is the string at pc+3, pc[2] words long.
unsigned long* SCR_eval_KEYWORD_globalvarEX(unsigned long* pc) {
    SCR* cur;
    SCR_TAKE_CUR(cur);
    if (pc[1] == 0xFFFFFFFF) {
        pc[1] = (unsigned long)cur->pt_SearchVarInfoVarByName((char*)(pc + 3));
    }
    SCR_Var_* info = (SCR_Var_*)pc[1];
    SCR_PushE(cur->baseD4 + info->off, info->size);
    return pc + 3 + pc[2];
}

extern "C" unsigned long* fn_800D5414(unsigned long* pc) {
    SCR* cur;
    SCR_TAKE_CUR(cur);
    if (pc[1] == 0xFFFFFFFF) {
        pc[1] = (unsigned long)cur->pt_SearchVarInfoVarByName((char*)(pc + 3));
    }
    unsigned long idx = fn_8007E2C0();
    SCR_Var_* info = (SCR_Var_*)pc[1];
    unsigned long elem = info->size / info->d0;
    unsigned long o = elem * idx;
    o += info->off;
    SCR_PushE(cur->baseD4 + o, elem);
    return pc + 3 + pc[2];
}

extern "C" unsigned long* fn_800D5534(unsigned long* pc) {
    SCR* cur;
    SCR_TAKE_CUR(cur);
    if (pc[1] == 0xFFFFFFFF) {
        pc[1] = (unsigned long)cur->pt_SearchVarInfoVarByName((char*)(pc + 3));
    }
    unsigned long a = fn_8007E2C0();
    unsigned long b = fn_8007E2C0();
    unsigned long d1 = ((SCR_Var_*)pc[1])->d1;
    SCR_Var_* info = (SCR_Var_*)pc[1];
    unsigned long elem = info->size / (info->d0 * d1);
    unsigned long o = elem * (a + d1 * b);
    o += info->off;
    SCR_PushE(cur->baseD4 + o, elem);
    return pc + 3 + pc[2];
}

extern "C" unsigned long* fn_800D566C(unsigned long* pc) {
    SCR* cur;
    SCR_TAKE_CUR(cur);
    if (pc[1] == 0xFFFFFFFF) {
        pc[1] = (unsigned long)cur->pt_SearchVarInfoVarByName((char*)(pc + 3));
    }
    unsigned long a = fn_8007E2C0();
    unsigned long b = fn_8007E2C0();
    unsigned long c = fn_8007E2C0();
    unsigned long d1 = ((SCR_Var_*)pc[1])->d1;
    SCR_Var_* info = (SCR_Var_*)pc[1];
    unsigned long elem = info->size / (info->d0 * d1 * info->d2);
    unsigned long i = info->d2 * (b + d1 * c);
    i += a;
    unsigned long o = elem * i;
    o += info->off;
    SCR_PushE(cur->baseD4 + o, elem);
    return pc + 3 + pc[2];
}

extern "C" unsigned long* fn_800D57BC(unsigned long* pc) {
    SCR* cur;
    SCR_TAKE_CUR(cur);
    unsigned long n = pc[2];
    void* addr = cur->GetModelVarAdress(pc[1], 1);
    SCR_PushE(addr, n);
    return pc + 3;
}

extern "C" unsigned long* fn_800D589C(unsigned long* pc) {
    unsigned long q;
    SCR* cur;
    SCR_TAKE_CUR(cur);
    unsigned long idx = fn_8007E2C0();
    q = pc[2] / pc[3];
    unsigned long o = q * idx;
    o += pc[1];
    void* addr = cur->GetModelVarAdress(o, 1);
    SCR_PushE(addr, q);
    return pc + 4;
}

extern "C" unsigned long* fn_800D5994(unsigned long* pc) {
    unsigned long q;
    SCR* cur;
    SCR_TAKE_CUR(cur);
    unsigned long a = fn_8007E2C0();
    unsigned long b = fn_8007E2C0();
    q = pc[2] / (pc[3] * pc[4]);
    unsigned long o = q * (a + pc[4] * b);
    o += pc[1];
    void* addr = cur->GetModelVarAdress(o, 1);
    SCR_PushE(addr, q);
    return pc + 5;
}

extern "C" unsigned long* fn_800D5AA4(unsigned long* pc) {
    unsigned long q;
    SCR* cur;
    SCR_TAKE_CUR(cur);
    unsigned long a = fn_8007E2C0();
    unsigned long b = fn_8007E2C0();
    unsigned long c = fn_8007E2C0();
    q = pc[2] / (pc[3] * pc[4] * pc[5]);
    unsigned long i = pc[5] * (b + pc[4] * c);
    i += a;
    unsigned long o = q * i;
    o += pc[1];
    void* addr = cur->GetModelVarAdress(o, 1);
    SCR_PushE(addr, q);
    return pc + 6;
}

extern "C" unsigned long* fn_800D5BCC(unsigned long* pc) {
    SCR* cur;
    SCR_TAKE_CUR(cur);
    SCR_PushE(cur->baseD0 + pc[1], pc[2]);
    return pc + 3;
}

extern "C" unsigned long* fn_800D5CA8(unsigned long* pc) {
    SCR* cur;
    SCR_TAKE_CUR(cur);
    unsigned long idx = fn_8007E2C0();
    unsigned long elem = pc[2] / pc[3];
    unsigned long o = elem * idx;
    o += pc[1];
    SCR_PushE(cur->baseD0 + o, elem);
    return pc + 4;
}
