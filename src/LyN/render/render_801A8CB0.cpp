// Render stream / buffer natives at 0x801A8CB0-0x801A9604 (packet D0106).
// Script natives pop their arguments (last first), call the _C-level helpers below, push the result, return pc + 4.
// RND_Buf_ = {data, size} growable byte buffer (heap lbl_804A807C); RND_Stream = {base, cur, size} output stream.
// Callees defined later in this file than their caller are placed after it so the caller emits a bl (not an inline).
#include "LyN/lyn.h"

struct RND_Buf_ { char* data; unsigned long size; };
struct RND_Stream { char* base; char* cur; unsigned long size; };

extern char lbl_804A807C[0x480];      // heap manager
extern char* lbl_8054DE18;            // VM stack data
extern unsigned long lbl_8054DE20;    // VM stack byte counter
extern unsigned long lbl_8054DE24;    // VM stack entry count
extern void* lbl_8054DE1C;            // VM pointer stack

extern "C" long fn_8007E2C0();                                  // pop long
extern "C" void* fn_8007E2EC();                                 // pop (pointer variant)
extern "C" void fn_8007E434(long v);                            // push long
extern "C" void* fn_800F00CC();                                 // pop 12-byte stream pointer
extern "C" void* fn_801A8848();                                 // pop buffer record pointer
extern "C" void fn_801A8C48(RND_Buf_* r, long v);               // append 4-byte word
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long n);   // heap realloc
extern "C" unsigned long fn_8003C0FC(const char* s);            // strlen
extern "C" unsigned long fn_8003C100(const unsigned short* s);  // wcslen
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" unsigned long fn_801B2FD0(RND_Stream* s);            // bytes written (cur - base)
extern "C" void fn_801B2670(RND_Stream* s);                     // lazy stream init
extern "C" long fn_801B26BC(RND_Stream* s, unsigned long n);    // room check: (cur - base) + n <= size

// packet functions defined further down (after their callers)
extern "C" void fn_801A8CF0(RND_Buf_* a, RND_Stream* s);
extern "C" long fn_801A8DB8(RND_Buf_* a, RND_Stream* s, unsigned long n, unsigned long* off);
extern "C" void fn_801A8EA8(RND_Buf_* a, const unsigned short* s);
extern "C" void fn_801A8F5C(RND_Buf_* a, const void* m);
extern "C" void fn_801A901C(RND_Buf_* a, RND_Buf_* b);
extern "C" void fn_801A90C4(RND_Buf_* a, RND_Buf_* b, unsigned long n, unsigned long* off);
extern "C" unsigned short* fn_801A9494(RND_Buf_* a, unsigned long* off);

extern "C" char* fn_801A8CB0(char* pc) {
    long v = fn_8007E2C0();
    fn_801A8C48((RND_Buf_*)fn_801A8848(), v);
    return pc + 4;
}

extern "C" char* fn_801A8D78(char* pc) {
    RND_Stream* s = (RND_Stream*)fn_800F00CC();
    fn_801A8CF0((RND_Buf_*)fn_801A8848(), s);
    return pc + 4;
}

// appends the bytes written in stream s (from s->base) to buffer a
extern "C" void fn_801A8CF0(RND_Buf_* a, RND_Stream* s) {
    char* src;
    unsigned long n;
    unsigned long k;
    a->size += fn_801B2FD0(s);
    a->data = (char*)fn_800404E8(lbl_804A807C, a->data, a->size);
    n = fn_801B2FD0(s);
    src = s->base;
    k = fn_801B2FD0(s);
    memcpy(a->data + a->size - k, src, n);
}

extern "C" char* fn_801A8E4C(char* pc) {
    RND_Stream* s;
    unsigned long n;
    unsigned long* off;
    off = (unsigned long*)fn_8007E2EC();
    n = fn_8007E2C0();
    s = (RND_Stream*)fn_800F00CC();
    fn_8007E434(fn_801A8DB8((RND_Buf_*)fn_801A8848(), s, n, off));
    return pc + 4;
}

// copies n bytes from a->data + *off into stream s; returns 1 if they fit, 0 otherwise
extern "C" long fn_801A8DB8(RND_Buf_* a, RND_Stream* s, unsigned long n, unsigned long* off) {
    fn_801B2670(s);
    s->cur = s->base;
    if (fn_801B26BC(s, n) == 0) {
        return 0;
    }
    memcpy(s->base, a->data + *off, n);
    *off += n;
    s->cur += n;
    return 1;
}

extern "C" char* fn_801A8F1C(char* pc) {
    const unsigned short* s = (const unsigned short*)fn_8007E2C0();
    fn_801A8EA8((RND_Buf_*)fn_801A8848(), s);
    return pc + 4;
}

// appends a wide string (with terminator) to the buffer
extern "C" void fn_801A8EA8(RND_Buf_* a, const unsigned short* s) {
    unsigned long n = (fn_8003C100(s) + 1) * 2;
    a->size += n;
    a->data = (char*)fn_800404E8(lbl_804A807C, a->data, a->size);
    memcpy(a->data + a->size - n, s, n);
}

// NONMATCHING: 77% base of the VM pointer stack is reloaded after the call (target keeps it before); frame saves r31 only
extern "C" char* fn_801A8FC0(char* pc) {
    lbl_8054DE20 -= 0x40;
    unsigned long idx = lbl_8054DE24 - 1;
    lbl_8054DE24 = idx;
    void* m = ((void**)lbl_8054DE1C)[idx];
    fn_801A8F5C((RND_Buf_*)fn_801A8848(), m);
    return pc + 4;
}

// appends a 64-byte matrix to the buffer
extern "C" void fn_801A8F5C(RND_Buf_* a, const void* m) {
    a->size += 0x40;
    a->data = (char*)fn_800404E8(lbl_804A807C, a->data, a->size);
    memcpy(a->data + a->size - 0x40, m, 0x40);
}

extern "C" char* fn_801A9084(char* pc) {
    RND_Buf_* b = (RND_Buf_*)fn_801A8848();
    RND_Buf_* a = (RND_Buf_*)fn_801A8848();
    fn_801A901C(a, b);
    return pc + 4;
}

// appends the whole content of buffer b to buffer a
extern "C" void fn_801A901C(RND_Buf_* a, RND_Buf_* b) {
    a->size += b->size;
    a->data = (char*)fn_800404E8(lbl_804A807C, a->data, a->size);
    memcpy(a->data + a->size - b->size, b->data, b->size);
}

extern "C" char* fn_801A9130(char* pc) {
    RND_Buf_* a;
    RND_Buf_* b;
    unsigned long n;
    unsigned long* off;
    off = (unsigned long*)fn_8007E2EC();
    n = fn_8007E2C0();
    b = (RND_Buf_*)fn_801A8848();
    a = (RND_Buf_*)fn_801A8848();
    fn_801A90C4(a, b, n, off);
    return pc + 4;
}

// replaces buffer a with n bytes of buffer b starting at *off, advancing *off
extern "C" void fn_801A90C4(RND_Buf_* a, RND_Buf_* b, unsigned long n, unsigned long* off) {
    a->size = n;
    a->data = (char*)fn_800404E8(lbl_804A807C, a->data, n);
    memcpy(a->data, b->data + *off, n);
    *off += n;
}

extern "C" char* fn_801A9188(char* pc) {
    fn_801A8848();
    return pc + 4;
}

extern "C" char* fn_801A91B8(char* pc) {
    fn_801A8848();
    return pc + 4;
}

extern "C" char* fn_801A91E8(char* pc) {
    fn_8007E434((long)((RND_Buf_*)fn_801A8848())->size);
    return pc + 4;
}

// reads a 4-byte word from buffer at *off, advances *off by 4
extern "C" char* fn_801A9220(char* pc) {
    unsigned long* off = (unsigned long*)fn_8007E2EC();
    RND_Buf_* a = (RND_Buf_*)fn_801A8848();
    char* p = a->data;
    unsigned long idx = *off;
    *off = idx + 4;
    fn_8007E434(*(long*)(p + idx));
    return pc + 4;
}

// reads a float from buffer at *off, pushes it on the VM data stack, advances *off by 4
// NONMATCHING: 92% register choice for the VM pointer-stack push tail (target loads count into r4, base into r6)
extern "C" char* fn_801A9270(char* pc) {
    unsigned long* off = (unsigned long*)fn_8007E2EC();
    RND_Buf_* a = (RND_Buf_*)fn_801A8848();
    char* p = a->data;
    unsigned long idx = *off;
    *off = idx + 4;
    *(float*)(lbl_8054DE18 + lbl_8054DE20) = *(float*)(p + idx);
    unsigned long n = lbl_8054DE24;
    ((void**)lbl_8054DE1C)[n] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE24 = n + 1;
    lbl_8054DE20 += 4;
    return pc + 4;
}

// pushes a C string from the buffer at *off (pointer), advances *off past the terminator
extern "C" char* fn_801A9300(char* pc) {
    unsigned long* off = (unsigned long*)fn_8007E2EC();
    RND_Buf_* a = (RND_Buf_*)fn_801A8848();
    char* s = a->data + *off;
    unsigned long len = fn_8003C0FC(s);
    *off = *off + len + 1;
    fn_8007E434((long)s);
    return pc + 4;
}

// reads a 12-byte vector from buffer at *off, pushes it on the VM data stack, advances *off by 12
// NONMATCHING: 99% register choice for the VM pointer-stack push tail
extern "C" char* fn_801A9364(char* pc) {
    unsigned long* off = (unsigned long*)fn_8007E2EC();
    RND_Buf_* a = (RND_Buf_*)fn_801A8848();
    MTH_tt_Vector3 v;
    memcpy(&v, a->data + *off, 12);
    *off += 12;
    char* dst = lbl_8054DE18 + lbl_8054DE20;
    MTH_M_VecCopy((MTH_tt_Vector3*)dst, &v);
    unsigned long n = lbl_8054DE24;
    ((void**)lbl_8054DE1C)[n] = dst;
    lbl_8054DE24 = n + 1;
    lbl_8054DE20 += 12;
    return pc + 4;
}

// reads a 4-byte word from buffer at *off, pushes it on the VM data stack, advances *off by 4
// NONMATCHING: 91% register choice for the VM pointer-stack push tail (same as fn_801A9270)
extern "C" char* fn_801A940C(char* pc) {
    unsigned long* off = (unsigned long*)fn_8007E2EC();
    RND_Buf_* a = (RND_Buf_*)fn_801A8848();
    char* p = a->data;
    unsigned long idx = *off;
    *off = idx + 4;
    *(unsigned long*)(lbl_8054DE18 + lbl_8054DE20) = *(unsigned long*)(p + idx);
    unsigned long n = lbl_8054DE24;
    ((void**)lbl_8054DE1C)[n] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE24 = n + 1;
    lbl_8054DE20 += 4;
    return pc + 4;
}

extern "C" char* fn_801A94E8(char* pc) {
    unsigned long* off = (unsigned long*)fn_8007E2EC();
    RND_Buf_* a = (RND_Buf_*)fn_801A8848();
    fn_8007E434((long)fn_801A9494(a, off));
    return pc + 4;
}

// returns the wide string at a->data + *off and advances *off past it (with terminator)
extern "C" unsigned short* fn_801A9494(RND_Buf_* a, unsigned long* off) {
    unsigned short* s = (unsigned short*)(a->data + *off);
    *off = *off + ((fn_8003C100(s) + 1) << 1);
    return s;
}

// reads a 64-byte matrix from buffer at *off, pushes it on the VM data stack, advances *off by 64
// NONMATCHING: 98% register choice for the VM dst pointer and push tail (asm psq copy matches)
extern "C" char* fn_801A952C(char* pc) {
    unsigned long* off = (unsigned long*)fn_8007E2EC();
    RND_Buf_* a = (RND_Buf_*)fn_801A8848();
    char tmp[0x40];
    memcpy(tmp, a->data + *off, 0x40);
    *off += 0x40;
    char* dst = lbl_8054DE18 + lbl_8054DE20;
    {
        register char* _d = dst;
        register char* _s = tmp;
        asm {
            psq_l f1, 0x08(_s), 0, 0
            psq_l f0, 0x00(_s), 0, 0
            psq_st f0, 0x00(_d), 0, 0
            psq_st f1, 0x08(_d), 0, 0
            psq_l f1, 0x18(_s), 0, 0
            psq_l f0, 0x10(_s), 0, 0
            psq_st f0, 0x10(_d), 0, 0
            psq_st f1, 0x18(_d), 0, 0
            psq_l f1, 0x28(_s), 0, 0
            psq_l f0, 0x20(_s), 0, 0
            psq_st f0, 0x20(_d), 0, 0
            psq_st f1, 0x28(_d), 0, 0
            psq_l f1, 0x38(_s), 0, 0
            psq_l f0, 0x30(_s), 0, 0
            psq_st f0, 0x30(_d), 0, 0
            psq_st f1, 0x38(_d), 0, 0
        }
    }
    unsigned long n = lbl_8054DE24;
    ((void**)lbl_8054DE1C)[n] = dst;
    lbl_8054DE24 = n + 1;
    lbl_8054DE20 += 0x40;
    return pc + 4;
}
