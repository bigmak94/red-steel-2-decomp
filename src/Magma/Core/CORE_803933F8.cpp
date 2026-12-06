#include "mgm_mode_core.h"
// Magma core, packet D0568 (0x803933F8-0x803936DC): a 12-byte string object (short-string optimisation: inline
// buffer at +1, capacity 0xB; heap form: flag in bit 31 of word 0, capacity in bits 0-30, length word 4, pointer word 8),
// its deleting helper, a class-id query, the heap-assign method and 22 small accessors / stubs.
// Flags mode: core (-O4,s, peephole, scheduling). lbl_8054DA18 = Magma new hook (size, flags),
// lbl_8054DA1C = Magma delete hook (ptr).

extern "C" {
void* fn_803933F8(void* self, long del);
void fn_803933D8(void* self, const char* s);
void* fn_80393778(void* self, long pos, long cnt, const char* first, const char* last, unsigned char* c);
void abort(void);
int fprintf(void* stream, const char* fmt, ...);
unsigned long strlen(const char* s);
void* memmove(void* d, const void* s, unsigned long n);
}

extern void* (*lbl_8054DA18)(unsigned long, long);
extern void (*lbl_8054DA1C)(void*);
extern char __files[];
extern char lbl_804477AC[];
extern unsigned long lbl_80551150, lbl_80550FC0, lbl_80550FA8;

extern "C" {
void* fn_803933F8(void* self, long del) {
    if (self) {
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

void* fn_80393444(void* self, unsigned long id) {
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

// string assign-at-front: reserve max(len, cur)+1 (new heap buffer when the capacity changes), move the old text,
// then fn_80393778 inserts the new text. Word 0 bit 31 = heap flag, short length in byte 0 bits 0-6.
// NONMATCHING: 94.3% register allocation (the target keeps self/len in r29-r31 and reloads word 0 once; frame 456 vs 444 bytes); the logic is verified
void* fn_80393470(void* self, const char* s) {
    long fl;
    unsigned long newcap, cap, cur, heap, req, w0, n;
    char* dst;
    char* src;
    volatile unsigned char spC;
    unsigned char sp8;

    fn_803933D8(self, s);
    n = strlen(s);
    if ((req = n) > 0x7FFFFFFE) {
        fprintf((void*)(__files + 0xA0), lbl_804477AC);
        abort();
    }
    w0 = ((unsigned long*)self)[0];
    heap = w0 >> 31;
    if (heap == 0) {
        cur = ((unsigned char*)self)[0] & 0x7F;
        cap = 0xB;
    } else {
        cur = ((unsigned long*)self)[1];
        cap = w0 & 0x7FFFFFFF;
    }
    if (n < cur) req = cur;
    if (req + 1 > 0xB) {
        newcap = (req + 0x10) & ~0xFUL;
    } else {
        newcap = 0xB;
    }
    if (newcap != cap) {
        if (newcap == 0xB) {
            src = (char*)((unsigned long*)self)[2];
            dst = (char*)self + 1;
            fl = 0;
        } else {
            if (newcap > cap) {
                dst = (char*)lbl_8054DA18(newcap, 0);
            } else {
                dst = (char*)lbl_8054DA18(newcap, 0);
                if (dst == 0) goto done;
            }
            fl = 1;
            if (heap != 0) {
                src = (char*)((unsigned long*)self)[2];
            } else {
                src = (char*)self + 1;
            }
        }
        memmove(dst, src, cur);
        dst[cur] = 0;
        if (heap != 0) lbl_8054DA1C(src);
        w0 = (((unsigned long*)self)[0] & 0x7FFFFFFF) | (fl << 31);
        ((unsigned long*)self)[0] = w0;
        if (fl == 0) {
            ((unsigned char*)self)[0] = (unsigned char)((((unsigned char*)self)[0] & 0x80) | (cur & 0x7F));
        } else {
            ((unsigned long*)self)[2] = (unsigned long)dst;
            ((unsigned long*)self)[1] = cur;
            w0 = (w0 & 0x80000000) | (newcap & 0x7FFFFFFF);
            ((unsigned long*)self)[0] = w0;
        }
    }
done:
    sp8 = spC;
    fn_80393778(self, 0, 0, s, s + n, &sp8);
    return self;
}

void fn_8039362C(void* self, long v) {
    ((long*)self)[1] = v;
}

void* fn_80393634(void) { return 0; }
void* fn_8039363C(void) { return 0; }
void* fn_80393644(void) { return 0; }
void* fn_8039364C(void) { return 0; }
void* fn_80393654(void) { return 0; }
void* fn_8039365C(void) { return 0; }
void* fn_80393664(void) { return 0; }
void* fn_8039366C(void) { return 0; }
void* fn_80393674(void) { return 0; }
void* fn_8039367C(void) { return 0; }
void* fn_80393684(void) { return 0; }
void* fn_8039368C(void) { return 0; }
void* fn_80393694(void) { return 0; }
void* fn_8039369C(void) { return 0; }
void* fn_803936A4(void) { return 0; }
void* fn_803936AC(void) { return 0; }
void* fn_803936B4(void) { return 0; }
void* fn_803936BC(void) { return 0; }
void* fn_803936C4(void) { return 0; }
void* fn_803936CC(void) { return 0; }
void* fn_803936D4(void) { return 0; }
}
