// Render command-buffer natives at 0x801A853C-0x801A8CB0 (packet D0031).
// Script natives pop their arguments (last first), call the _C-level helpers below, push the result, return pc + 4.
// RND_Buf_ is a growable byte buffer (data pointer at +0, used size at +4) allocated from the lbl_804A807C heap.
// lbl_8054DE1C is a pointer stack (entries are pointers), lbl_8054DE24 its entry count, lbl_8054DE20 a byte
// counter moved by each pop (8 for a record, 4 for a float, 12 for a vector).
#include "LyN/lyn.h"

struct RND_Buf_ { char* data; unsigned long size; };

extern void* lbl_8054DE1C;            // pointer stack base
extern unsigned long lbl_8054DE20;    // stack byte counter
extern unsigned long lbl_8054DE24;    // stack entry count
extern char lbl_804A807C[0x480];      // heap manager

extern "C" long fn_8007E2C0();                                  // pop long
extern "C" long fn_8007E2EC();                                  // pop long (second variant)
extern "C" void fn_8007E434(long v);                            // push long
extern "C" void* fn_801A7D8C();                                 // render state object
extern "C" long fn_801A8068(void* obj, long a, long b);
extern "C" long fn_801A8070(void* obj, long a, long b);
extern "C" long fn_801A80A8(void* obj, long a, long b);
extern "C" long fn_801A80B8(void* obj, long a, long b);
extern "C" long fn_801A80C8(void* obj, long a);
extern "C" long fn_801A80D0(void* obj, long a);
extern "C" long fn_801A80D8(void* obj, long a);
extern "C" long fn_801A80E0(void* obj, long a, long b);
extern "C" long fn_801A80E8(void* obj, long a, void* p, void* q);
extern "C" void fn_800403C4(void* heap, void* p);               // heap free
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long n);   // heap realloc
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" unsigned long fn_8003C0FC(const char* s);            // strlen

extern "C" void* fn_801A8848();
extern "C" void fn_801A88CC(RND_Buf_* r);

extern "C" char* fn_801A853C(char* pc) {
    long b;
    long c;
    c = fn_8007E2C0();
    b = fn_8007E2EC();
    fn_8007E434(fn_801A8068(fn_801A7D8C(), b, c));
    return pc + 4;
}

extern "C" char* fn_801A858C(char* pc) {
    long b;
    long c;
    c = fn_8007E2EC();
    b = fn_8007E2C0();
    fn_8007E434(fn_801A8070(fn_801A7D8C(), b, c));
    return pc + 4;
}

extern "C" char* fn_801A85DC(char* pc) {
    long b;
    long c;
    c = fn_8007E2EC();
    b = fn_8007E2C0();
    fn_8007E434(fn_801A80A8(fn_801A7D8C(), b, c));
    return pc + 4;
}

extern "C" char* fn_801A862C(char* pc) {
    long b;
    long c;
    c = fn_8007E2EC();
    b = fn_8007E2C0();
    fn_8007E434(fn_801A80B8(fn_801A7D8C(), b, c));
    return pc + 4;
}

extern "C" char* fn_801A867C(char* pc) {
    long a = fn_8007E2C0();
    fn_8007E434(fn_801A80C8(fn_801A7D8C(), a));
    return pc + 4;
}

extern "C" char* fn_801A86C0(char* pc) {
    long a = fn_8007E2C0();
    fn_8007E434(fn_801A80D0(fn_801A7D8C(), a));
    return pc + 4;
}

extern "C" char* fn_801A8704(char* pc) {
    fn_8007E434((long)((RND_Buf_*)fn_801A7D8C())->size);
    return pc + 4;
}

extern "C" char* fn_801A873C(char* pc) {
    long a = fn_8007E2EC();
    fn_8007E434(fn_801A80D8(fn_801A7D8C(), a));
    return pc + 4;
}

extern "C" char* fn_801A8780(char* pc) {
    long a = fn_8007E2EC();
    fn_8007E434(fn_801A80D8(fn_801A7D8C(), a));
    return pc + 4;
}

extern "C" long fn_801A87C4(RND_Buf_* r) {
    long a = (long)r->data;
    if (a != 0) {
        void* obj = fn_801A7D8C();
        return fn_801A80E0(obj, a, (long)r->size);
    }
    return 1;
}

extern "C" char* fn_801A8810(char* pc) {
    fn_8007E434(fn_801A87C4((RND_Buf_*)fn_801A8848()));
    return pc + 4;
}

extern "C" char* fn_801A8870(char* pc) {
    long a;
    RND_Buf_* r;
    r = (RND_Buf_*)fn_801A8848();
    a = fn_8007E2C0();
    fn_801A88CC(r);
    void* obj = fn_801A7D8C();
    fn_8007E434(fn_801A80E8(obj, a, r, &r->size));
    return pc + 4;
}

// frees the record's heap block and clears it
extern "C" void fn_801A88CC(RND_Buf_* r) {
    if (r->data != 0) fn_800403C4(lbl_804A807C, r->data);
    r->data = 0;
    r->size = 0;
}

// appends one 4-byte word (long value) to the buffer
extern "C" void fn_801A894C(RND_Buf_* r, long v) {
    long sp;
    r->size += 4;
    r->data = (char*)fn_800404E8(lbl_804A807C, r->data, r->size);
    sp = v;
    memcpy(r->data + r->size - 4, &sp, 4);
}

extern "C" char* fn_801A89B4(char* pc) {
    long v = fn_8007E2C0();
    fn_801A894C((RND_Buf_*)fn_801A8848(), v);
    return pc + 4;
}

// appends one 4-byte float to the buffer
extern "C" void fn_801A89F4(RND_Buf_* r, float f) {
    float sp;
    r->size += 4;
    r->data = (char*)fn_800404E8(lbl_804A807C, r->data, r->size);
    sp = f;
    memcpy(r->data + r->size - 4, &sp, 4);
}

extern "C" char* fn_801A8A64(char* pc) {
    // pop a float (4 bytes) from the pointer stack, then the target record
    lbl_8054DE20 -= 4;
    unsigned long idx = lbl_8054DE24 - 1;
    lbl_8054DE24 = idx;
    float f = *(float*)((void**)lbl_8054DE1C)[idx];
    fn_801A89F4((RND_Buf_*)fn_801A8848(), f);
    return pc + 4;
}

// appends a NUL-terminated string, terminator included, to the record
extern "C" void fn_801A8AD8(RND_Buf_* r, char* s) {
    unsigned long n = fn_8003C0FC(s) + 1;
    r->size += n;
    r->data = (char*)fn_800404E8(lbl_804A807C, r->data, r->size);
    memcpy(r->data + r->size - n, s, n);
}

extern "C" char* fn_801A8B48(char* pc) {
    long s = fn_8007E2C0();
    fn_801A8AD8((RND_Buf_*)fn_801A8848(), (char*)s);
    return pc + 4;
}

// appends a 12-byte vector to the buffer
extern "C" void fn_801A8B88(RND_Buf_* r, const void* v) {
    r->size += 0xC;
    r->data = (char*)fn_800404E8(lbl_804A807C, r->data, r->size);
    memcpy(r->data + r->size - 0xC, v, 0xC);
}

extern "C" char* fn_801A8BEC(char* pc) {
    // pop a 12-byte vector from the pointer stack, then the target record
    lbl_8054DE20 -= 0xC;
    unsigned long idx = lbl_8054DE24 - 1;
    lbl_8054DE24 = idx;
    void* v = ((void**)lbl_8054DE1C)[idx];
    RND_Buf_* r = (RND_Buf_*)fn_801A8848();
    fn_801A8B88(r, v);
    return pc + 4;
}

// appends one 4-byte word (long value) to the buffer (same body as fn_801A894C)
extern "C" void fn_801A8C48(RND_Buf_* r, long v) {
    long sp;
    r->size += 4;
    r->data = (char*)fn_800404E8(lbl_804A807C, r->data, r->size);
    sp = v;
    memcpy(r->data + r->size - 4, &sp, 4);
}

extern "C" char* fn_801A8918(char* pc) {
    fn_801A88CC((RND_Buf_*)fn_801A8848());
    return pc + 4;
}

// pops the top record of the pointer stack (8-byte entry); defined after its callers so they call it
extern "C" void* fn_801A8848() {
    lbl_8054DE20 -= 8;
    unsigned long idx = lbl_8054DE24 - 1;
    lbl_8054DE24 = idx;
    return ((void**)lbl_8054DE1C)[idx];
}
