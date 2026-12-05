// Script API: SCR bytecode evaluators (KEYWORD_* handlers, 0x800D2188-0x800D2B9F) and the
// TOOvector<SCR_tt_Model_*> helper. Handlers take the bytecode pc (unsigned long words) and return the next pc
// (or a small step count for the return/meta family).
#include "LyN/lyn.h"

struct SCR_tt_Model_;

extern "C" long fn_8007E2C0();                       // VM pop (long)
extern "C" float fn_8007F238();                      // VM pop (float)
extern "C" void fn_8007E434(long v);                 // VM push (long)
extern "C" void fn_8007F298(float v);                // VM push (float)
extern "C" void* fn_800CC538(unsigned long n);       // resolves a pointer for popproc-style handlers
extern "C" unsigned long fn_80076DE4(void* universe, unsigned long a, unsigned long b, unsigned short c);
extern "C" void fn_800403C4(void* heap, void* p);

void SCR_Push(const void* p, unsigned long n);

extern unsigned long* lbl_8054DDF0;                  // current-context cursor: first word = index
extern void* lbl_8054DD84;                           // universe
extern long lbl_8054DE10;                            // base for popproc/poppproc destinations
extern unsigned long* lbl_8054DE1C;                  // VM stack: address per slot
extern long lbl_8054DE20;                            // VM stack: byte offset of the top
extern long lbl_8054DE24;                            // VM stack: slot count
extern float lbl_8054F060;                           // 0.0f
extern char lbl_804B2768[0x180];                     // static table (address only)
extern char lbl_804A807C[0x480];                     // K3D heap manager

// Current context: a 0x238-byte record per script level, indexed by the word at lbl_8054DDF0.
struct SCR_Rec {
    unsigned long idx;           // +0x00
    char* obj;                   // +0x04 object owning the arrays (+0xE0 table of 0x18 entries, +0x50 floats)
    char* p08;                   // +0x08
    char* p0C;                   // +0x0C
    char* p10;                   // +0x10 (non-zero: records go to the 0x18-entry table)
    char pad14[0x0C];            // +0x14
    unsigned long base20;        // +0x20
    unsigned long c24;           // +0x24
    unsigned long c28;           // +0x28
    unsigned long c2C;           // +0x2C
    unsigned long sp30;          // +0x30
    unsigned long cnt34;         // +0x34
    char pad38[0x1FC];           // +0x38
    unsigned long n234;          // +0x234
};

inline SCR_Rec* SCR_CurRec() { return (SCR_Rec*)((char*)lbl_8054DDF0 + *lbl_8054DDF0 * 0x238); }

// Field of the context block at lbl_8054DDF0 (reached with addis r,r,2 in the target)
#define SCR_CTX_W(off) (*(unsigned long*)((char*)lbl_8054DDF0 + (off)))

// ---- TOOvector<SCR_tt_Model_*, unsigned long, 0>: data, count, max; storage from the K3D heap ----
template <class T, class U, int N>
class TOOvector {
public:
    TOOvector();
    ~TOOvector();
    bool SetMaxSize(U n);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    T* data;                           // +0x00
    U count;                           // +0x04
    U max;                             // +0x08
};

template <class T, class U, int N>
TOOvector<T, U, N>::TOOvector() {
    data = 0;
    count = 0;
    max = 0;
}

template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

template TOOvector<SCR_tt_Model_*, unsigned long, 0>::TOOvector();
template TOOvector<SCR_tt_Model_*, unsigned long, 0>::~TOOvector();

// ---- ultras family: pop a value into the context, call the universe helper with mode N ----
unsigned long* SCR_eval_KEYWORD_ultras(unsigned long* pc) {
    SCR_CTX_W(0x23804) = fn_8007E2C0();
    unsigned long r = fn_80076DE4(lbl_8054DD84, SCR_CTX_W(0x23804) + 0x2C, 0, 0);
    pc[1] = r;
    SCR_CTX_W(0x2380C) = r;
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_ultras1(unsigned long* pc) {
    SCR_CTX_W(0x23804) = fn_8007E2C0();
    unsigned long r = fn_80076DE4(lbl_8054DD84, SCR_CTX_W(0x23804) + 0x2C, 0, 1);
    pc[1] = r;
    SCR_CTX_W(0x2380C) = r;
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_ultras2(unsigned long* pc) {
    SCR_CTX_W(0x23804) = fn_8007E2C0();
    unsigned long r = fn_80076DE4(lbl_8054DD84, SCR_CTX_W(0x23804) + 0x2C, 0, 2);
    pc[1] = r;
    SCR_CTX_W(0x2380C) = r;
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_ultras3(unsigned long* pc) {
    SCR_CTX_W(0x23804) = fn_8007E2C0();
    unsigned long r = fn_80076DE4(lbl_8054DD84, SCR_CTX_W(0x23804) + 0x2C, 0, 3);
    pc[1] = r;
    SCR_CTX_W(0x2380C) = r;
    return pc + 2;
}

extern "C" unsigned long* fn_800D23B0(unsigned long* pc) {
    SCR_CTX_W(0x23804) = fn_8007E2C0();
    return pc + 1;
}

// Pops a value word-pointer from the VM stack; a flagged word (bit 0) is resolved through the universe
// (bit 16 set: via the universe's table at +0xC) or the context (bit 16 clear), then stored to 0x2380C.
// NONMATCHING: 95.6% register allocation / evaluation order of the universe-path arguments
extern "C" unsigned long* fn_800D23EC(unsigned long* pc) {
    lbl_8054DE20 = lbl_8054DE20 - 4;
    lbl_8054DE24 = lbl_8054DE24 - 1;
    unsigned long* slot = (unsigned long*)lbl_8054DE1C[lbl_8054DE24];
    unsigned long r = slot[0];
    if (r & 1) {
        if (r & 0x10000) {
            char* u = (char*)lbl_8054DD84;
            r = fn_80076DE4(u, (unsigned long)(*(char**)(u + 0xC) + 0x18), (r & 0xFFFF0000) >> 17, (unsigned short)((r & 0xFFFF) >> 1));
        } else {
            r = fn_80076DE4(lbl_8054DD84, SCR_CTX_W(0x23804) + 0x2C, (r & 0xFFFF0000) >> 17, (unsigned short)((r & 0xFFFF) >> 1));
        }
    }
    SCR_CTX_W(0x2380C) = r;
    return pc + 1;
}

// Same resolution as fn_800D23EC applied to the context value 0x2380C; the result goes to 0x2380C (mdf)
// and the popped word is replaced by the next context word (0x23810).
// Global read: the value at (pc[1] + the object's table at +0xD4) goes to 0x2380C.
// NONMATCHING: 87.2% register allocation of the context pointer and the universe arguments
unsigned long* SCR_eval_KEYWORD_ultramdfglobal(unsigned long* pc) {
    char* s = (char*)lbl_8054DDF0 + 0x20000;
    unsigned long r = *(unsigned long*)(s + 0x380C);
    if (r & 1) {
        if (r & 0x10000) {
            char* u = (char*)lbl_8054DD84;
            SCR_CTX_W(0x2380C) = fn_80076DE4(u, (unsigned long)(*(char**)(u + 0xC) + 0x18), (r & 0xFFFF0000) >> 17, (unsigned short)((r & 0xFFFF) >> 1));
        } else {
            SCR_CTX_W(0x2380C) = fn_80076DE4(lbl_8054DD84, *(unsigned long*)(s + 0x3804) + 0x2C, (r & 0xFFFF0000) >> 17, (unsigned short)((r & 0xFFFF) >> 1));
        }
    }
    unsigned long old = SCR_CTX_W(0x2380C);
    SCR_CTX_W(0x2380C) = SCR_CTX_W(0x23810);
    SCR_CTX_W(0x2380C) = *(unsigned long*)(*(char**)(old + 0xD4) + pc[1]);
    return pc + 3;
}

// As ultramdfglobal, but the final value goes to 0x23804.
// NONMATCHING: 87.2% register allocation of the context pointer and the universe arguments
unsigned long* SCR_eval_KEYWORD_ultraobjglobal(unsigned long* pc) {
    char* s = (char*)lbl_8054DDF0 + 0x20000;
    unsigned long r = *(unsigned long*)(s + 0x380C);
    if (r & 1) {
        if (r & 0x10000) {
            char* u = (char*)lbl_8054DD84;
            SCR_CTX_W(0x2380C) = fn_80076DE4(u, (unsigned long)(*(char**)(u + 0xC) + 0x18), (r & 0xFFFF0000) >> 17, (unsigned short)((r & 0xFFFF) >> 1));
        } else {
            SCR_CTX_W(0x2380C) = fn_80076DE4(lbl_8054DD84, *(unsigned long*)(s + 0x3804) + 0x2C, (r & 0xFFFF0000) >> 17, (unsigned short)((r & 0xFFFF) >> 1));
        }
    }
    unsigned long old = SCR_CTX_W(0x2380C);
    SCR_CTX_W(0x2380C) = SCR_CTX_W(0x23810);
    SCR_CTX_W(0x23804) = *(unsigned long*)(*(char**)(old + 0xD4) + pc[1]);
    return pc + 3;
}

// Local variable read: the record's object (first non-null of +8, +0x10, +0xC) gives an element of 0x2C bytes
// indexed by pc[1]; bit 13 of its flags selects an indirect read through the record's base at +0x20.
// NONMATCHING: 99.5% operand order of the add for the indirect offset (add r0,r7,r0)
unsigned long* SCR_eval_KEYWORD_ultramdflocal(unsigned long* pc) {
    SCR_Rec* rec = SCR_CurRec();
    unsigned long idx = pc[1];
    char* obj;
    if (rec->p08 != 0) obj = *(char**)rec->p08;
    else if (rec->p10 != 0) obj = *(char**)rec->p10;
    else obj = *(char**)rec->p0C;
    unsigned short flags = *(unsigned short*)(*(char**)(obj + 0x24) + idx * 0x2C + 0x20);
    unsigned long off = *(unsigned long*)(*(char**)(obj + 0x24) + idx * 0x2C + 0x8);
    unsigned long val;
    if (flags & 0x2000) {
        char* p = *(char**)(rec->base20 + off + lbl_8054DE10);
        val = *(unsigned long*)p;
    } else {
        val = *(unsigned long*)(rec->base20 + off + lbl_8054DE10);
    }
    SCR_CTX_W(0x2380C) = val;
    return pc + 2;
}

// As ultramdflocal, storing into 0x23804.
// NONMATCHING: 99.5% operand order of the add for the indirect offset (add r0,r7,r0)
unsigned long* SCR_eval_KEYWORD_ultraobjlocal(unsigned long* pc) {
    SCR_Rec* rec = SCR_CurRec();
    unsigned long idx = pc[1];
    char* obj;
    if (rec->p08 != 0) obj = *(char**)rec->p08;
    else if (rec->p10 != 0) obj = *(char**)rec->p10;
    else obj = *(char**)rec->p0C;
    unsigned short flags = *(unsigned short*)(*(char**)(obj + 0x24) + idx * 0x2C + 0x20);
    unsigned long off = *(unsigned long*)(*(char**)(obj + 0x24) + idx * 0x2C + 0x8);
    unsigned long val;
    if (flags & 0x2000) {
        char* p = *(char**)(rec->base20 + off + lbl_8054DE10);
        val = *(unsigned long*)p;
    } else {
        val = *(unsigned long*)(rec->base20 + off + lbl_8054DE10);
    }
    SCR_CTX_W(0x23804) = val;
    return pc + 2;
}

// Pushes the address of a static table entry (lbl_804B2768).
unsigned long* SCR_eval_KEYWORD_ultrauniv(unsigned long* pc) {
    SCR_CTX_W(0x2380C) = (unsigned long)lbl_804B2768;
    return pc + 1;
}

// Saves the VM stack top/count into the next context record (nested proc call).
// NONMATCHING: 99.6% register choice for the destination pointer (add r4,r5,r0)
unsigned long* SCR_eval_KEYWORD_inprocstack(unsigned long* pc) {
    char* nxt = (char*)lbl_8054DDF0 + (*lbl_8054DDF0 + 1) * 0x238;
    char* p = nxt + 4;
    if (pc == 0) *(unsigned long*)(p + 0x234) = 0;
    unsigned long n = *(unsigned long*)(p + 0x234);
    *(unsigned long*)(p + 0x34 + n * 4) = *(unsigned long*)(p + 0x2C);
    *(unsigned long*)(p + 0x134 + n * 4) = *(unsigned long*)(p + 0x30);
    *(unsigned long*)(p + 0x234) = *(unsigned long*)(p + 0x234) + 1;
    *(long*)(p + 0x2C) = lbl_8054DE20;
    *(long*)(p + 0x30) = lbl_8054DE24;
    return pc + 1;
}

// Restores the VM stack top/count from the current record.
unsigned long* SCR_eval_KEYWORD_outprocstack(unsigned long* pc) {
    SCR_Rec* rec = SCR_CurRec();
    lbl_8054DE20 = rec->sp30;
    lbl_8054DE24 = rec->cnt34;
    return pc + 1;
}

// Switch: pc[1] = case count; cases are (key, target) word pairs read from the top down; pc[3] is the default
// target (0 = fall to the end of the table).
unsigned long* SCR_eval_KEYWORD_switch(unsigned long* pc) {
    unsigned long key = fn_8007E2C0();
    long i = pc[1] * 2;
    long n2 = i;
    while (i != 0) {
        i -= 2;
        if (i == 0) {
            unsigned long* e = (unsigned long*)((char*)pc + i * 4);
            if (e[3] != 0) return pc + 2 + e[3];
        } else if (key == pc[i + 2]) {
            return pc + 2 + pc[i + 3];
        }
    }
    return pc + 2 + n2;
}

extern "C" long fn_800D290C(unsigned long* pc) {
    return 2;
}

// returnpp: resolve a pointer from n = pc[1] and push it with its size.
long SCR_eval_KEYWORD_returnpp(unsigned long* pc) {
    unsigned long n = pc[1];
    void* v = fn_800CC538(n);
    SCR_Push(v, n);
    return 2;
}

extern "C" long fn_800D2950(unsigned long* pc) {
    return 4;
}

extern "C" long fn_800D2958(unsigned long* pc) {
    return 3;
}

// meta: record the address pc + pc[1] in the current record (a fixup list, 0x18-entry table or float table).
long SCR_eval_KEYWORD_meta(unsigned long* pc) {
    SCR_Rec* rec = SCR_CurRec();
    if (rec->p10 != 0) {
        char* tbl = *(char**)(rec->obj + 0xE0);
        *(unsigned long**)(tbl + rec->c2C * 0x18 + 0x8) = pc + pc[1];
    } else {
        *(unsigned long**)(rec->obj + rec->c24 * 4 + 0x3C) = pc + pc[1];
    }
    return 1;
}

// duringinit: store -value into the record's float slot (table entry +0xC, or the float array at +0x50).
unsigned long* SCR_eval_KEYWORD_duringinit(unsigned long* pc) {
    float f = fn_8007F238();
    SCR_Rec* rec = SCR_CurRec();
    if (rec->p10 != 0) {
        char* tbl = *(char**)(rec->obj + 0xE0);
        *(float*)(tbl + rec->c2C * 0x18 + 0xC) = -f;
    } else {
        *(float*)(rec->obj + rec->c24 * 4 + 0x50) = -f;
    }
    return pc + 1;
}

// during: a float slot is tested against 0 (>= 0 pushes 1, else the slot is cleared and 0 is pushed).
unsigned long* SCR_eval_KEYWORD_during(unsigned long* pc) {
    SCR_Rec* rec = SCR_CurRec();
    float* p;
    if (rec->p10 != 0) {
        char* tbl = *(char**)(rec->obj + 0xE0);
        p = (float*)(tbl + rec->c2C * 0x18 + 0xC);
    } else {
        p = (float*)(rec->obj + rec->c24 * 4 + 0x50);
    }
    long v;
    if (!(*p >= lbl_8054F060)) {
        *p = lbl_8054F060;
        v = 0;
    } else {
        v = 1;
    }
    fn_8007E434(v);
    return pc + 1;
}

// wait: store the float timer and the resume address (pc + 1) in the current record; returns 1.
long SCR_eval_KEYWORD_wait(unsigned long* pc) {
    float f = fn_8007F238();
    SCR_Rec* rec = SCR_CurRec();
    if (rec->p10 != 0) {
        *(float*)(*(char**)(rec->obj + 0xE0) + rec->c2C * 0x18 + 0xC) = f;
        *(unsigned long**)(*(char**)(rec->obj + 0xE0) + rec->c2C * 0x18 + 0x8) = pc + 1;
    } else {
        *(float*)(rec->obj + rec->c24 * 4 + 0x50) = f;
        *(unsigned long**)(rec->obj + rec->c24 * 4 + 0x3C) = pc + 1;
    }
    return 1;
}
