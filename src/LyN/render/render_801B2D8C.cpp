// Render stream natives at 0x801B2D8C-0x801B372C: put/get of blobs, strings, words and matrices between
// the VM stack and an RND_Stream (the byte writer of render_801B24F4.cpp). Natives pop their operands from the
// VM stack, transfer bytes and push a result; the helpers without pc are the shared bodies.
#include "LyN/lyn.h"

struct RND_Stream { char* base; char* cur; unsigned long size; };
struct RND_Blob { void* data; unsigned long len; };

extern "C" char* lbl_8054DE18;      // VM stack data
extern "C" char** lbl_8054DE1C;     // VM stack: pointer per slot
extern "C" long lbl_8054DE20;       // VM stack: byte offset of the top
extern "C" long lbl_8054DE24;       // VM stack: slot count
extern "C" void* lbl_8054DDE8;      // resource table handle
extern char lbl_804A807C[0x480];    // heap manager of the stream buffers

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" long fn_8003C0FC(const char* s);
extern "C" long fn_8003C100(const unsigned short* s);
extern "C" void* fn_80271490(void* obj, long key);

extern "C" long fn_8007E2C0();                      // pop long
extern "C" long* fn_8007E2EC();                     // pop slot pointer
extern "C" void fn_8007E434(long v);                // push long
extern "C" RND_Stream* fn_800F00CC();              // pop object
extern "C" void* fn_801A8848();                     // pop blob pointer

extern "C" void fn_801B2670(RND_Stream* a);
extern "C" long fn_801B26BC(RND_Stream* a, unsigned long n);
extern "C" long fn_801B2D08(RND_Stream* a, RND_Blob* b);

// native: pop blob, pop stream, put the blob (result not pushed)
extern "C" char* fn_801B2D8C(char* pc) {
    RND_Blob* b = (RND_Blob*)fn_801A8848();
    RND_Stream* o = fn_800F00CC();
    fn_801B2D08(o, b);
    return pc + 4;
}

extern "C" long fn_801B2DCC(RND_Stream* a, RND_Stream* x) {
    if (x->base == 0) return 0;
    fn_801B2670(a);
    if (fn_801B26BC(a, x->size) == 0) return 0;
    long n = x->cur - x->base;
    memcpy(a->cur, x->base, n);
    a->cur = a->cur + n;
    return 1;
}

// native: pop stream x, pop stream a, put the used part of x into a, push result
extern "C" char* fn_801B2E54(char* pc) {
    RND_Stream* x = fn_800F00CC();
    RND_Stream* a = fn_800F00CC();
    fn_8007E434(fn_801B2DCC(a, x));
    return pc + 4;
}

extern "C" long fn_801B2E98(RND_Stream* a, RND_Stream* x, unsigned long n, long* off) {
    if (x->base == 0) return 0;
    fn_801B2670(a);
    a->cur = a->base;
    if (fn_801B26BC(a, n) == 0) return 0;
    memcpy(a->base, x->base + *off, n);
    a->cur = a->cur + n;
    *off = *off + n;
    return 1;
}

// native: pop offset, pop count, pop stream x, pop stream a, copy n bytes of x at offset, push result
extern "C" char* fn_801B2F3C(char* pc) {
    RND_Stream* x;
    long n;
    long* off;
    off = fn_8007E2EC();
    n = fn_8007E2C0();
    x = fn_800F00CC();
    RND_Stream* a = fn_800F00CC();
    fn_8007E434(fn_801B2E98(a, x, n, off));
    return pc + 4;
}

// native: pop stream, push its size field
extern "C" char* fn_801B2F98(char* pc) {
    fn_8007E434((long)fn_800F00CC()->size);
    return pc + 4;
}

extern "C" long fn_801B2FD0(RND_Stream* x) {
    return x->cur - x->base;
}

// native: pop stream, push its used length (cur - base)
extern "C" char* fn_801B2FE0(char* pc) {
    RND_Stream* o = fn_800F00CC();
    fn_8007E434(fn_801B2FD0(o));
    return pc + 4;
}

// native: pop offset, pop stream, push the long at base + offset and advance the offset by 4
extern "C" char* fn_801B3020(char* pc) {
    long* off = fn_8007E2EC();
    RND_Stream* x = fn_800F00CC();
    long o = *off;
    char* b = x->base;
    *off = o + 4;
    fn_8007E434(*(long*)(b + o));
    return pc + 4;
}

// native: pop offset, pop stream, read a float at base + offset, push it on the VM stack
extern "C" char* fn_801B3070(char* pc) {
    long* off = fn_8007E2EC();
    RND_Stream* x = fn_800F00CC();
    long o;
    char* b;
    b = x->base;
    o = *off;
    *off = o + 4;
    float f = *(float*)(b + o);
    *(float*)(lbl_8054DE18 + lbl_8054DE20) = f;
    lbl_8054DE1C[lbl_8054DE24++] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE20 += 4;
    return pc + 4;
}

// native: pop offset, pop stream, read a NUL-terminated string at base + offset, push its address
extern "C" char* fn_801B3100(char* pc) {
    long* off = fn_8007E2EC();
    RND_Stream* x = fn_800F00CC();
    char* p = x->base + *off;
    long n = fn_8003C0FC(p);
    *off = *off + n + 1;
    fn_8007E434((long)p);
    return pc + 4;
}

// native: pop offset, pop stream, copy a 12-byte vector out of the stream, push a pointer to a VM copy
extern "C" char* fn_801B3164(char* pc) {
    long* off = fn_8007E2EC();
    RND_Stream* x = fn_800F00CC();
    MTH_tt_Vector3 v;
    memcpy(&v, x->base + *off, 12);
    *off = *off + 12;
    MTH_M_VecCopy((MTH_tt_Vector3*)(lbl_8054DE18 + lbl_8054DE20), &v);
    lbl_8054DE1C[lbl_8054DE24++] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE20 += 12;
    return pc + 4;
}

// native: pop offset, pop stream, read a word at base + offset, push it on the VM stack
extern "C" char* fn_801B320C(char* pc) {
    long* off = fn_8007E2EC();
    RND_Stream* x = fn_800F00CC();
    long o;
    char* b;
    b = x->base;
    o = *off;
    *off = o + 4;
    long v = *(long*)(b + o);
    *(long*)(lbl_8054DE18 + lbl_8054DE20) = v;
    lbl_8054DE1C[lbl_8054DE24++] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE20 += 4;
    return pc + 4;
}

extern "C" unsigned short* fn_801B3294(RND_Stream* x, long* off) {
    unsigned short* p = (unsigned short*)(x->base + *off);
    *off = *off + (fn_8003C100(p) + 1) * 2;
    return p;
}

// native: pop offset, pop stream, push the wide string at base + offset
extern "C" char* fn_801B32E8(char* pc) {
    long* off = fn_8007E2EC();
    RND_Stream* x = fn_800F00CC();
    fn_8007E434((long)fn_801B3294(x, off));
    return pc + 4;
}

// native: pop offset, pop stream, copy a 64-byte matrix out of the stream, push a pointer to a VM copy
extern "C" char* fn_801B332C(char* pc) {
    long* off = fn_8007E2EC();
    RND_Stream* x = fn_800F00CC();
    MTH_tt_Matrix44 m;
    memcpy(&m, x->base + *off, 0x40);
    *off = *off + 0x40;
    register float* s = (float*)&m;
    register float* d = (float*)(lbl_8054DE18 + lbl_8054DE20);
    asm {
        psq_l f1, 0x8(s), 0, 0
        psq_l f0, 0x0(s), 0, 0
        psq_st f0, 0x0(d), 0, 0
        psq_st f1, 0x8(d), 0, 0
        psq_l f1, 0x18(s), 0, 0
        psq_l f0, 0x10(s), 0, 0
        psq_st f0, 0x10(d), 0, 0
        psq_st f1, 0x18(d), 0, 0
        psq_l f1, 0x28(s), 0, 0
        psq_l f0, 0x20(s), 0, 0
        psq_st f0, 0x20(d), 0, 0
        psq_st f1, 0x28(d), 0, 0
        psq_l f1, 0x38(s), 0, 0
        psq_l f0, 0x30(s), 0, 0
        psq_st f0, 0x30(d), 0, 0
        psq_st f1, 0x38(d), 0, 0
    }
    lbl_8054DE1C[lbl_8054DE24++] = (char*)d;
    lbl_8054DE20 += 0x40;
    return pc + 4;
}

// copy n bytes from a (at *off) into x, allocating x when it is empty; advances *off
extern "C" long fn_801B3404(RND_Stream* a, RND_Stream* x, unsigned long n, long* off) {
    if (x->base == 0) {
        x->base = (char*)fn_8001CBD8(lbl_804A807C, n);
    }
    memcpy(x->base, a->base + *off, n);
    *off = *off + n;
    return 1;
}

// native: pop offset, pop count, pop blob pointer, pop stream, copy into the blob, push result
extern "C" char* fn_801B3480(char* pc) {
    RND_Stream* x;
    long n;
    long* off;
    off = fn_8007E2EC();
    n = fn_8007E2C0();
    x = (RND_Stream*)fn_801A8848();
    RND_Stream* a = fn_800F00CC();
    fn_8007E434(fn_801B3404(a, x, n, off));
    return pc + 4;
}

// put a length-prefixed block (u32 length, then the bytes) into a
extern "C" long fn_801B34DC(RND_Stream* a, unsigned long* x) {
    fn_801B2670(a);
    if (fn_801B26BC(a, x[0]) == 0) return 0;
    memcpy(a->cur, x + 1, x[0]);
    a->cur = a->cur + x[0];
    return 1;
}

// native: pop block pointer, pop stream, put the block, push result
extern "C" char* fn_801B354C(char* pc) {
    unsigned long* x = (unsigned long*)fn_8007E2C0();
    RND_Stream* a = fn_800F00CC();
    fn_8007E434(fn_801B34DC(a, x));
    return pc + 4;
}

// put the payload of resource record key into a
extern "C" long fn_801B3590(RND_Stream* a, long key) {
    unsigned long* rec = (unsigned long*)fn_80271490(lbl_8054DDE8, key);
    if (rec == 0) return 0;
    fn_801B2670(a);
    if (fn_801B26BC(a, rec[1]) == 0) return 0;
    memcpy(a->cur, (char*)rec + 0x10, rec[1]);
    a->cur = a->cur + rec[1];
    return 1;
}

// native: pop key, pop stream, put the resource payload, push result
extern "C" char* fn_801B361C(char* pc) {
    long key = fn_8007E2C0();
    RND_Stream* a = fn_800F00CC();
    fn_8007E434(fn_801B3590(a, key));
    return pc + 4;
}

// copy-assign a stream: capacity, reallocated bytes, then the used part (or zeroes when src is empty)
extern "C" void fn_801B3660(RND_Stream* d, RND_Stream* s) {
    unsigned long sz = s->size;
    d->size = sz;
    d->base = (char*)fn_800404E8(lbl_804A807C, d->base, sz);
    if (s->base != 0) {
        memcpy(d->base, s->base, d->size);
        d->cur = d->base + (s->cur - s->base);
    } else {
        memset(d->base, 0, d->size);
        d->cur = d->base;
    }
}

// native: pop source stream, pop destination stream, copy-assign (no result)
extern "C" char* fn_801B36EC(char* pc) {
    RND_Stream* s = fn_800F00CC();
    RND_Stream* d = fn_800F00CC();
    fn_801B3660(d, s);
    return pc + 4;
}
