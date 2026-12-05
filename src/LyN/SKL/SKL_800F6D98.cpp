// Engine: SKL (skeleton) script natives, 0x800F6D98-0x800F7FE4 (packet D0463).
// Most natives first resolve the "current SKL" cursor kept in the engine state block (lbl_8054DDF0 + 0x20000):
// word +0x380C is the current handle (bit 0 = valid, bit 16 = table selector, index/gen in the rest) and
// +0x3810 is the next handle. SKL_RESOLVE turns a valid handle into a pointer through fn_80076DE4;
// SKL_COPY then moves +0x3810 into +0x380C (a one-deep pop of the cursor).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // engine heap
extern void* lbl_8054DD84;                       // universe
extern void* lbl_8054DDF0;                       // engine state (the SKL cursor block is at +0x20000)
extern void** lbl_8054DE1C;                      // VM pointer stack: slot array
extern long lbl_8054DE20;                        // VM pointer stack: byte offset of the top
extern long lbl_8054DE24;                        // VM pointer stack: slot count

extern "C" long fn_8007E2C0();                   // VM pop long
extern "C" void fn_8007E434(long v);             // VM push long
extern "C" float fn_8007F238();                  // VM pop float
extern "C" void* fn_80076DE4(void* universe, void* pool, unsigned long index, unsigned short gen);
extern "C" void* fn_800F0E20(void* s);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void SCR_Push(const void* p, unsigned long n);

#define SKL_C() ((char*)lbl_8054DDF0)

// Resolve the cursor handle at S+0x380C (when valid) to a pointer.
#define SKL_RESOLVE() do { \
        unsigned long w_ = *(unsigned long*)(SKL_C() + 0x2380C); \
        if (w_ & 1) { \
            if (w_ & 0x10000) { \
                char* u_ = (char*)lbl_8054DD84; \
                *(void**)(SKL_C() + 0x2380C) = fn_80076DE4(u_, *(char**)(u_ + 0x0C) + 0x18, ((w_ & 0xFFFF0000) >> 17), (unsigned short)((w_ & 0xFFFF) >> 1)); \
            } else { \
                *(void**)(SKL_C() + 0x2380C) = fn_80076DE4(lbl_8054DD84, *(char**)(SKL_C() + 0x23804) + 0x2C, ((w_ & 0xFFFF0000) >> 17), (unsigned short)((w_ & 0xFFFF) >> 1)); \
            } \
        } \
    } while (0)

// Move the next handle (S+0x3810) into the current one (S+0x380C).
#define SKL_COPY() do { \
        *(unsigned long*)(SKL_C() + 0x2380C) = *(unsigned long*)(SKL_C() + 0x23810); \
    } while (0)

// NONMATCHING: 86.5% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F6D98(char* pc) {
    char* self = (char*)fn_8007E2C0();
    SKL_RESOLVE();
    SKL_COPY();
    fn_8007E434(*(long*)(self + 0xF0));
    return pc + 4;
}

// NONMATCHING: 87.7% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F6E6C(char* pc) {
    char* self = (char*)fn_8007E2C0();
    SKL_RESOLVE();
    SKL_COPY();
    char buf[8];
    memcpy(buf, self + 0xE8, 8);
    SCR_Push(buf, 8);
    return pc + 4;
}

// NONMATCHING: 87.8% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F6F54(char* pc) {
    char* self;
    char* p;
    // pop a pointer from the VM pointer stack
    long off = lbl_8054DE20;
    long idx = lbl_8054DE24 - 1;
    lbl_8054DE20 = off - 8;
    lbl_8054DE24 = idx;
    p = (char*)lbl_8054DE1C[idx];
    self = (char*)fn_8007E2C0();
    SKL_RESOLVE();
    SKL_COPY();
    memcpy(self + 0xE8, p, 8);
    return pc + 4;
}

// NONMATCHING: 86.2% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F7054(char* pc) {
    SKL_RESOLVE();
    char* cur = *(char**)(SKL_C() + 0x2380C);
    SKL_COPY();
    fn_8007E434(*(long*)(cur + 0x168));
    return pc + 4;
}

// NONMATCHING: 86.8% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F7124(char* pc) {
    SKL_RESOLVE();
    char* cur = *(char**)(SKL_C() + 0x2380C);
    SKL_COPY();
    fn_8007E434(*(unsigned long*)(cur + 0x164) != 0);
    return pc + 4;
}

// NONMATCHING: 86.2% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F71FC(char* pc) {
    SKL_RESOLVE();
    char* cur = *(char**)(SKL_C() + 0x2380C);
    SKL_COPY();
    fn_8007E434(*(long*)(cur + 0x16C));
    return pc + 4;
}

// NONMATCHING: 86.0% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F72CC(char* pc) {
    SKL_RESOLVE();
    SKL_COPY();
    fn_8007E2C0();
    fn_8007E2C0();
    return pc + 4;
}

// Callee of fn_800F73CC: defined after its caller so the call stays out of line (as in the original).
extern "C" long fn_800F7398(void* cur, char* obj);

// NONMATCHING: 87.0% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F73CC(char* pc) {
    SKL_RESOLVE();
    char* cur = *(char**)(SKL_C() + 0x2380C);
    SKL_COPY();
    long p = fn_8007E2C0();
    fn_8007E434(fn_800F7398(cur, (char*)p));
    return pc + 4;
}

// NONMATCHING: 87.7% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F74A8(char* pc) {
    SKL_RESOLVE();
    SKL_COPY();
    char* p = (char*)fn_8007E2C0();
    char buf[0x8C];
    memcpy(buf, p + 8, 0x8C);
    SCR_Push(buf, 0x8C);
    return pc + 4;
}

// NONMATCHING: 87.2% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F7590(char* pc) {
    SKL_RESOLVE();
    char* ctx = SKL_C() + 0x20000;
    *(unsigned long*)(ctx + 0x380C) = *(unsigned long*)(ctx + 0x3810);
    char* s = (char*)fn_800F0E20(ctx);
    char* p = (char*)fn_8007E2C0();
    memcpy(p + 8, s, 0x8C);
    return pc + 4;
}

// Callee of fn_800F76A8: defined after its caller.
extern "C" long fn_800F7670(char* obj, char* target);

// NONMATCHING: 87.0% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F76A8(char* pc) {
    SKL_RESOLVE();
    char* cur = *(char**)(SKL_C() + 0x2380C);
    SKL_COPY();
    char* p = (char*)fn_8007E2C0();
    fn_8007E434(fn_800F7670(cur, p));
    return pc + 4;
}

// List search: first node of the 0x108-linked list from start that equals target (returns nonzero when found).
extern "C" long fn_800F7784(void* cur, char* start, char* target) {
    char* p = start;
    while (p && p != target) p = *(char**)(p + 0x108);
    return p != 0;
}

// NONMATCHING: 87.3% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F77A8(char* pc) {
    SKL_RESOLVE();
    char* cur = *(char**)(SKL_C() + 0x2380C);
    SKL_COPY();
    long t = fn_8007E2C0();
    char* start = (char*)fn_8007E2C0();
    fn_8007E434(fn_800F7784(cur, start, (char*)t));
    return pc + 4;
}

// NONMATCHING: 86.2% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F7890(char* pc) {
    SKL_RESOLVE();
    SKL_COPY();
    char* p = (char*)fn_8007E2C0();
    fn_8007E434(*(long*)(p + 0x108));
    return pc + 4;
}

// NONMATCHING: 87.0% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F7960(char* pc) {
    SKL_RESOLVE();
    SKL_COPY();
    float f = fn_8007F238();
    char* p = (char*)fn_8007E2C0();
    *(float*)(p + 0x104) = f;
    return pc + 4;
}

// NONMATCHING: 86.5% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F7A3C(char* pc) {
    SKL_RESOLVE();
    SKL_COPY();
    long v = fn_8007E2C0();
    char* p = (char*)fn_8007E2C0();
    *(long*)p = v;
    return pc + 4;
}

// NONMATCHING: 86.2% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F7B10(char* pc) {
    SKL_RESOLVE();
    SKL_COPY();
    char* p = (char*)fn_8007E2C0();
    fn_8007E434(*(long*)(p + 0x120));
    return pc + 4;
}

// Walk the 0x110-headed list (next at +0x118) and set flag 0x80 on every node.
extern "C" void fn_800F7BE0(void* cur, char* obj);

// NONMATCHING: 86.8% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F7C04(char* pc) {
    SKL_RESOLVE();
    char* cur = *(char**)(SKL_C() + 0x2380C);
    SKL_COPY();
    char* p = (char*)fn_8007E2C0();
    fn_800F7BE0(cur, p);
    return pc + 4;
}

extern "C" void fn_800F7CDC(void* cur, char* self, long n) {
    if (n > 1000) n = 1000;
    *(long*)(self + 0x128) = n;
    if (n == 0) {
        fn_800403C4(lbl_804A807C, *(void**)(self + 0x124));
        *(void**)(self + 0x124) = 0;
    } else {
        *(void**)(self + 0x124) = fn_800404E8(lbl_804A807C, *(void**)(self + 0x124), (unsigned long)n << 2);
    }
}

// NONMATCHING: 87.1% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F7D50(char* pc) {
    SKL_RESOLVE();
    char* cur = *(char**)(SKL_C() + 0x2380C);
    SKL_COPY();
    long n = fn_8007E2C0();
    char* self = (char*)fn_8007E2C0();
    fn_800F7CDC(cur, self, n);
    return pc + 4;
}

// NONMATCHING: 86.2% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F7E34(char* pc) {
    SKL_RESOLVE();
    SKL_COPY();
    char* p = (char*)fn_8007E2C0();
    fn_8007E434(*(long*)(p + 0x128));
    return pc + 4;
}

// NONMATCHING: 87.2% logic follows the asm; register and scheduling of the cursor block differ
extern "C" char* fn_800F7F04(char* pc) {
    SKL_RESOLVE();
    SKL_COPY();
    long idx = fn_8007E2C0();
    char* p = (char*)fn_8007E2C0();
    char* base = *(char**)(p + 0x124);
    fn_8007E434(*(long*)(base + (idx << 2)));
    return pc + 4;
}

// Helper: walk of the 0x110/0x118 list; returns 1 on the first node without flag 0x40 (callee of fn_800F73CC).
extern "C" long fn_800F7398(void* cur, char* obj) {
    char* n = *(char**)(obj + 0x110);
    while (n) {
        if (!(*(unsigned long*)(n + 0xFC) & 0x40)) return 1;
        n = *(char**)(n + 0x118);
    }
    return 0;
}

// Helper: is target on the 0xF8-linked list headed at obj+0x164 (callee of fn_800F76A8).
extern "C" long fn_800F7670(char* obj, char* target) {
    if (target == 0) return 0;
    char* p = *(char**)(obj + 0x164);
    while (p && p != target) p = *(char**)(p + 0xF8);
    return p != 0;
}

// Helper: set flag 0x80 on every node of the 0x110/0x118 list (callee of fn_800F7C04).
extern "C" void fn_800F7BE0(void* cur, char* obj) {
    for (char* n = *(char**)(obj + 0x110); n; n = *(char**)(n + 0x118)) {
        *(unsigned long*)(n + 0xFC) |= 0x80;
    }
}
