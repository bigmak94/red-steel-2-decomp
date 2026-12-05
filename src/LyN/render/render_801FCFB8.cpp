// Bitstream table reader: header "VCB" magic (0x564342), then per-entry tables read through the bit reader
// (fn_801ED548(rd, nbits)). FCB_Hdr is the 0x34-byte descriptor filled by fn_801FCFB8.
#include "LyN/lyn.h"

struct FCB_Hdr {
    long w;          // 0x00 (read 0x10 bits)
    long n;          // 0x04 entry count (read 0x18 bits)
    char* tab;       // 0x08 4-byte entries
    long kind;       // 0x0C (read 4 bits): 0 / 1 / 2
    long a10;        // 0x10 (read 0x20 bits)
    long a14;        // 0x14 (read 0x20 bits)
    long a18;        // 0x18 (read 4 bits) + 1: bit width of tab2 entries
    long a1c;        // 0x1C (read 1 bit)
    char* tab2;      // 0x20 4-byte entries
    char pad24[0x30 - 0x24];
    long flag;       // 0x30 set to 1 on entry
};

// Code table used by fn_801FD2D4 / fn_801FD3C8 / fn_801FD524 (a sorted-code Huffman-style decoder).
struct FCB_Sub { char pad0[8]; long* q; };                    // 0x08 table pointer
struct FCB_Tbl {
    long w;                // 0x00 row width (divisor of the total count)
    char pad4[4];
    long n8;               // 0x08 code count (search range end)
    FCB_Sub* sub;          // 0x0C
    char* data;            // 0x10 row data base (w floats per row)
    unsigned long* p14;    // 0x14 sorted codes (unsigned, bit-reversed compare)
    long* p18;             // 0x18 result table
    unsigned char* p1c;    // 0x1C code lengths
    unsigned long* p20;    // 0x20 entry table (bit 31 = long code)
    long p24;              // 0x24 peek width for entry lookup
    long w28;              // 0x28 initial code width
};

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* alloca(unsigned long n);
extern "C" long fn_801ED548(void* rd, long bits);
extern "C" void* fn_801E8C00(unsigned long size);
extern "C" void* fn_801E8BAC(long kind, unsigned long size);
extern "C" long fn_801F3B74(long v);
extern "C" long fn_801F3F10(FCB_Hdr* h);
extern "C" void fn_801F4374(FCB_Hdr* h);
extern "C" void fn_801ED248(long a, long b, long c);
extern "C" long fn_801ED450(void* rd, long nbits);
extern "C" void fn_801ED514(void* rd, long nbits);
extern "C" unsigned long fn_801FD330(unsigned long v);
extern "C" long fn_801FD3C8(FCB_Tbl* t, void* rd);

// NONMATCHING: 85.8% prologue saves r30/r31 with stw/lmw instead of stmw; register allocation
extern "C" long fn_801FD2D4(FCB_Tbl* t, long idx, long wr) {
    long off = idx << 2;
    fn_801ED248(wr, *(long*)((char*)t->p14 + off), *(long*)((char*)t->sub->q + off));
    return *(long*)((char*)t->sub->q + off);
}

// NONMATCHING: 94.2% loop counter register allocation differs
extern "C" long fn_801FCFB8(void* rd, FCB_Hdr* h) {
    long mode;
    long i;
    long off;
    memset(h, 0, 0x34);
    h->flag = 1;
    if ((unsigned long)(fn_801ED548(rd, 0x18) - 0x560000) != 0x4342UL) goto fail;
    h->w = fn_801ED548(rd, 0x10);
    h->n = fn_801ED548(rd, 0x18);
    if (h->n == -1) goto fail;
    mode = fn_801ED548(rd, 1);
    if (mode == 0) {
        h->tab = (char*)fn_801E8C00(h->n << 2);
        if (fn_801ED548(rd, 1) != 0) {
            i = 0;
            off = 0;
            while (i < h->n) {
                if (fn_801ED548(rd, 1) != 0) {
                    long v = fn_801ED548(rd, 5);
                    if (v == -1) goto fail;
                    *(long*)(h->tab + off) = v + 1;
                } else {
                    *(long*)(h->tab + off) = 0;
                }
                off += 4;
                i++;
            }
        } else {
            long cnt = 0;
            long off = 0;
            while (cnt < h->n) {
                long v = fn_801ED548(rd, 5);
                if (v == -1) goto fail;
                *(long*)(h->tab + off) = v + 1;
                cnt++;
                off += 4;
            }
        }
    } else if (mode == 1) {
        long val = fn_801ED548(rd, 5) + 1;
        h->tab = (char*)fn_801E8C00(h->n << 2);
        i = 0;
        off = 0;
        while (i < h->n) {
            long run = fn_801ED548(rd, fn_801F3B74(h->n - i));
            if (run == -1) goto fail;
            long k = 0;
            while (k < run && i < h->n) {
                k++;
                i++;
                *(long*)(h->tab + off) = val;
                off += 4;
            }
            val += 1;
        }
    } else {
        return -1;
    }

    h->kind = fn_801ED548(rd, 4);
    if ((unsigned long)(h->kind - 1) > 1) {
        if (h->kind != 0) goto fail;
        return 0;
    }
    h->a10 = fn_801ED548(rd, 0x20);
    h->a14 = fn_801ED548(rd, 0x20);
    h->a18 = fn_801ED548(rd, 4) + 1;
    h->a1c = fn_801ED548(rd, 1);
    {
        long cnt = 0;
        long j = 0;
        long off = 0;
        switch (h->kind) {
        case 1:
            cnt = fn_801F3F10(h);
            break;
        case 2:
            cnt = h->n * h->w;
            break;
        }
        h->tab2 = (char*)fn_801E8C00(cnt << 2);
        while (j < cnt) {
            long v = fn_801ED548(rd, h->a18);
            *(long*)(h->tab2 + off) = v;
            j++;
            off += 4;
        }
        if (cnt != 0) {
            if (*(long*)(h->tab2 + (cnt - 1) * 4) == -1) goto fail;
        }
        return 0;
    }

fail:
    fn_801F4374(h);
    return -1;
}

// NONMATCHING: 78.0% search-bound and long-code branch layout; register allocation
extern "C" long fn_801FD3C8(FCB_Tbl* t, void* rd) {
    long w = t->w28;
    long lo;
    long hi;
    long v = fn_801ED450(rd, t->p24);
    if (v >= 0) {
        unsigned long e = t->p20[v];
        if ((e & 0x80000000UL) == 0) {
            fn_801ED514(rd, (signed char)(t->p1c + e)[-1]);
            return (long)e - 1;
        }
        lo = (e >> 15) & 0x7FFF;
        hi = t->n8 - (long)(e & 0x7FFF);
    } else {
        lo = 0;
        hi = t->n8;
    }
    v = fn_801ED450(rd, w);
    while (v < 0 && w > 1) {
        w--;
        v = fn_801ED450(rd, w);
    }
    if (v < 0) return -1;
    unsigned long key = fn_801FD330(v);
    while (hi - lo > 1) {
        long mid = (hi - lo) >> 1;
        if (key < t->p14[lo + mid]) {
            hi -= mid;
        } else {
            lo += mid;
        }
    }
    if ((signed char)t->p1c[lo] <= w) {
        fn_801ED514(rd, (signed char)t->p1c[lo]);
        return lo;
    }
    fn_801ED514(rd, w);
    return -1;
}

// Defined after its caller on purpose: fn_801FD3C8 calls it out of line (bl), so it is not inlined.
extern "C" unsigned long fn_801FD330(unsigned long v) {
    v = (v >> 16) | (v << 16);
    v = ((v >> 8) & 0x00FF00FFUL) | ((v << 8) & 0xFF00FF00UL);
    v = ((v >> 4) & 0x0F0F0F0FUL) | ((v << 4) & 0xF0F0F0F0UL);
    v = ((v >> 2) & 0x33333333UL) | ((v << 2) & 0xCCCCCCCCUL);
    v = ((v >> 1) & 0x55555555UL) | ((v << 1) & 0xAAAAAAAAUL);
    return v;
}

extern "C" long fn_801FD524(FCB_Tbl* t, void* rd) {
    long v = fn_801FD3C8(t, rd);
    if (v >= 0) return t->p18[v];
    return v;
}

// Decodes K = total / w row indices (each row is w floats at data + idx * w * 4) and adds the rows
// column by column into out (out[c * K + k] += row_k[c]). The target keeps the rows in a stack VLA.
// NONMATCHING: 31.7% target unrolls the accumulate by 8 and keeps the row pointers in a stack VLA
extern "C" long fn_801FD564(FCB_Tbl* t, float* out, void* rd, long total) {
    long w = t->w;
    long K = total / w;
    char** rows = (char**)alloca(K * 4);
    for (long k = 0; k < K; k++) {
        long idx = fn_801FD3C8(t, rd);
        if (idx == -1) return -1;
        rows[k] = t->data + w * idx * 4;
    }
    for (long c = 0; c < w; c++) {
        for (long k = 0; k < K; k++) {
            out[c * K + k] = out[c * K + k] + *(float*)(rows[k] + c * 4);
        }
    }
    return 0;
}


// Sums the rows of the table into out (out[j] += row[c] for each element of each decoded row).
// NONMATCHING: 31.1% target unrolls the copy with a jump table on w (w <= 8)
extern "C" long fn_801FD7B8(FCB_Tbl* t, float* out, void* rd, long count) {
    long w = t->w;
    long j = 0;
    while (j < count) {
        long idx = fn_801FD3C8(t, rd);
        if (idx == -1) return -1;
        float* row = (float*)(t->data + idx * w * 4);
        for (long c = 0; c < w; c++) {
            out[j] = out[j] + row[c];
            j++;
        }
    }
    return 0;
}

// NONMATCHING: 84.5% loop layout and register allocation
extern "C" long fn_801FD9D8(FCB_Tbl* t, float* out, void* rd, long count) {
    long j = 0;
    while (j < count) {
        long idx = fn_801FD3C8(t, rd);
        if (idx == -1) return -1;
        float* row = (float*)(t->data + idx * t->w * 4);
        for (long c = 0; c < t->w; c++) {
            out[j] = row[c];
            j++;
        }
    }
    return 0;
}

// Adds decoded rows into a set of destination blocks: dst[j] + off (column block off/4 of row r).
// NONMATCHING: 73.4% loop layout and register allocation of the destination index
extern "C" long fn_801FDA84(FCB_Tbl* t, char** dst, long lo, long D, void* rd, long len) {
    long w = t->w;
    long r = lo / D;
    long off = r * 4;
    long j = 0;
    long end = (lo + len) / D;
    while (r < end) {
        long idx = fn_801FD3C8(t, rd);
        if (idx == -1) return -1;
        float* row = (float*)(t->data + idx * w * 4);
        for (long c = 0; c < w; c++) {
            float* p = (float*)(dst[j] + off);
            *p = *p + row[c];
            j++;
            if (j == D) {
                off += 4;
                r++;
                j = 0;
            }
        }
    }
    return 0;
}

extern "C" void fn_80203DA8(void* p);
extern "C" void fn_801E8C68(void* p);

// Release of a 0xB4-byte object: 7 sub-blocks at +0x30 (stride 0x10), then +0x24, +0x98, +0xA0; then clears it.
// NONMATCHING: 78.0% do-while layout and call ordering of the releases
extern "C" void fn_801FDB64(char* self) {
    long i = 0;
    char* p = self;
    fn_80203DA8(self + 0x10);
    do {
        fn_801E8C68(*(void**)(p + 0x30));
        p += 0x10;
        i++;
    } while (i < 7);
    fn_801E8C68(*(void**)(self + 0x24));
    fn_801E8C68(*(void**)(self + 0x98));
    fn_801E8C68(*(void**)(self + 0xA0));
    memset(self, 0, 0xB4);
}

// Release of a 0x20-byte object with an optional 8-byte block at +0x8 (its +0 and +4 pointers are freed first).
// NONMATCHING: 90.1% branch layout of the nested null checks
extern "C" void fn_801FDC30(char* self) {
    if (self != 0) {
        char* b = *(char**)(self + 0x8);
        if (b != 0) {
            if (*(void**)b != 0) fn_801E8C68(*(void**)b);
            if (*(void**)(b + 4) != 0) fn_801E8C68(*(void**)(b + 4));
            fn_801E8C68(b);
        }
        memset(self, 0, 0x20);
        fn_801E8C68(self);
    }
}

extern "C" void* fn_801E8C00(unsigned long size);
extern "C" void fn_801FDBEC(void* p);
extern "C" void fn_801FE474(void* p);

// Reads a 0x60-byte record header (6 fields, count +0x14 >= 1) and its index array at +0x18 (each < the owner's count at +0x18).
// NONMATCHING: 88.9% fail-path layout; the shared release call is an out-of-line helper
extern "C" char* fn_801FDCB0(char* self, void* rd) {
    char* owner = *(char**)(self + 0x1C);
    char* o = (char*)fn_801E8C00(0x60);
    *(long*)(o + 0x00) = fn_801ED548(rd, 8);
    *(long*)(o + 0x04) = fn_801ED548(rd, 0x10);
    *(long*)(o + 0x08) = fn_801ED548(rd, 0x10);
    *(long*)(o + 0x0C) = fn_801ED548(rd, 6);
    *(long*)(o + 0x10) = fn_801ED548(rd, 8);
    *(long*)(o + 0x14) = fn_801ED548(rd, 4) + 1;
    if (*(long*)(o + 0x00) >= 1 && *(long*)(o + 0x04) >= 1 && *(long*)(o + 0x08) >= 1 && *(long*)(o + 0x14) >= 1) {
        long i = 0;
        while (i < *(long*)(o + 0x14)) {
            *(long*)(o + 0x18 + i * 4) = fn_801ED548(rd, 8);
            long v = *(long*)(o + 0x18 + i * 4);
            if (v < 0 || v >= *(long*)(owner + 0x18)) {
                fn_801FDBEC(o);
                return 0;
            }
            i++;
        }
        return o;
    }
    fn_801FDBEC(o);
    return 0;
}

// fn_801FDDD8 (packet member) not attempted: float table builder with paired-single restores and a call to fn_802B75C4.
// Defined after its callers on purpose (fn_801FDCB0 calls it out of line): out of address order.
extern "C" void fn_801FDBEC(void* p) {
    if (p != 0) {
        memset(p, 0, 0x60);
        fn_801E8C68(p);
    }
}


// NONMATCHING: 87.3% order of the field stores and the second allocation
extern "C" char* fn_801FE15C(char* src) {
    char* o = (char*)fn_801E8BAC(1, 0x20);
    *(long*)(o + 0x04) = *(long*)(src + 0x00);
    *(long*)(o + 0x00) = *(long*)(src + 0x08);
    *(char**)(o + 0x14) = src;
    *(void**)(o + 0x08) = fn_801E8BAC(2, 4);
    return o;
}

extern "C" void* fn_801FB630(char* self, long size, char* base, char* owner);
typedef long (*FCB_F3B74F)(long n, float scale);

// Decodes one interpolated row set: a scaled 0..1 key, a code from the table at +0x14 (sorted by +0x18 records),
// the referenced 0x2C-byte record's rows are summed into a fresh buffer of count + 1 floats (the last holds scale).
// NONMATCHING: 76.0% float running sum kept in f30 across the loop; register allocation
extern "C" float* fn_801FE1C4(char* self, char* arg1) {
    char* r29 = *(char**)(arg1 + 0x14);
    char* rd = self + 0x04;
    long bits = *(long*)(r29 + 0x0C);
    long v = fn_801ED548(rd, bits);
    if (v > 0) {
        float scale = (float)(unsigned long)*(unsigned long*)(r29 + 0x10);
        float f31 = scale * ((float)v / (float)((1L << bits) - 1));
        long n = *(long*)(r29 + 0x14);
        long idx = fn_801ED548(rd, ((FCB_F3B74F)fn_801F3B74)(n, scale));
        if (idx != -1 && idx < n) {
            char* owner = *(char**)(*(char**)(self + 0x40) + 0x04);
            char* base = *(char**)(*(char**)(owner + 0x1C) + 0xB20);
            char* rec = base + *(long*)(r29 + 0x18 + idx * 4) * 0x2C;
            float* out = (float*)fn_801FB630(self, (*(long*)rec + *(long*)(arg1 + 0x04) + 1) * 4, base, owner);
            long i = 0;
            long cnt = *(long*)(arg1 + 0x04);
            while (i < cnt) {
                if (fn_801FD9D8((FCB_Tbl*)rec, out + i, rd, *(long*)rec) == -1) return 0;
                i += *(long*)rec;
            }
            float f30 = 0.0f;
            float* p = out;
            long k = 0;
            while (k < cnt) {
                long c = 0;
                while (c < *(long*)rec) {
                    c++;
                    *p = *p + f30;
                    p++;
                    k++;
                }
                f30 = p[-1];
            }
            out[cnt] = f31;
            return out;
        }
    }
    return 0;
}

extern "C" void fn_80201A38(void* a, void* b, long c, long d, void* e, long f, float g, float h);
extern "C" void fn_801FDDD8(void* a, void* b);

// NONMATCHING: 75.4% unsigned-to-float conversion of the count and memset branch layout
extern "C" long fn_801FE3A0(char* self, char* arg1, long* arg2, void* arg3) {
    char* r31 = *(char**)(arg1 + 0x14);
    fn_801FDDD8(r31, arg1);
    if (arg2 != 0) {
        long r8 = *(long*)(arg1 + 0x04);
        long r0 = *(long*)(self + 0x1C) * 4;
        fn_80201A38(arg3, *(void**)(*(char**)(arg1 + 0x08) + r0), *(long*)(arg1 + r0 + 0x0C), *(long*)(arg1 + 0x00),
                    arg2, r8, *(float*)((char*)arg2 + r8 * 4), (float)(unsigned long)*(unsigned long*)(r31 + 0x10));
        return 1;
    }
    memset(arg3, 0, *(unsigned long*)(arg1 + *(long*)(self + 0x1C) * 4 + 0x0C) * 4);
    return 0;
}

// Release of a 0x520-byte block.
extern "C" void fn_801FE4B8(void* p) {
    if (p != 0) {
        memset(p, 0, 0x520);
        fn_801E8C68(p);
    }
}

// Number of significant bits of x (0 for 0).
extern "C" long fn_801FE4FC(unsigned long x) {
    long n = 0;
    while (x != 0) {
        n++;
        x >>= 1;
    }
    return n;
}

// Number of bits of x - 1 (0 for x == 0).
extern "C" long fn_801FE51C(unsigned long x) {
    long n = 0;
    if (x != 0) {
        x -= 1;
    }
    while (x != 0) {
        n++;
        x >>= 1;
    }
    return n;
}

// Writes the code tables of a record: a 5-bit count, the 4-bit lengths, then per-group fields.
// NONMATCHING: 63.8% loop nest register allocation and branch layout of the second loop
extern "C" void fn_801FE548(char* self, void* wr) {
    long n = *(long*)(self + 0x00);
    long mx = -1;
    long total = 0;
    long i;
    long j;
    fn_801ED248((long)wr, n, 5);
    for (i = 0; i < n; i++) {
        long a = *(long*)(self + 0x04 + i * 4);
        fn_801ED248((long)wr, a, 4);
        if (mx < a) mx = a;
    }
    for (j = 0; j < mx + 1; j++) {
        fn_801ED248((long)wr, *(long*)(self + 0x80 + j * 4) - 1, 3);
        fn_801ED248((long)wr, *(long*)(self + 0xC0 + j * 4), 2);
        if (*(long*)(self + 0xC0 + j * 4) != 0) {
            fn_801ED248((long)wr, *(long*)(self + 0x100 + j * 4), 8);
        }
        for (long k = 0; k < (1L << *(long*)(self + 0xC0 + j * 4)); k++) {
            fn_801ED248((long)wr, *(long*)(self + 0x140 + j * 0x20 + k * 4) + 1, 8);
        }
    }
    fn_801ED248((long)wr, *(long*)(self + 0x340) - 1, 2);
    long width = fn_801FE51C(*(unsigned long*)(self + 0x348));
    fn_801ED248((long)wr, width, 4);
    long width2 = fn_801FE51C(*(unsigned long*)(self + 0x348));
    j = 0;
    for (i = 0; i < n; i++) {
        total += *(long*)(self + 0x80 + *(long*)(self + 0x04 + i * 4) * 4);
        while (j < total) {
            fn_801ED248((long)wr, *(long*)(self + 0x34C + j * 4), width2);
            j++;
        }
    }
}

// Reads the code tables written by fn_801FE548 into a 0x460-byte record (reader side of the same format).
// NONMATCHING: 61.3% record reader register allocation and fail-path layout
extern "C" char* fn_801FE70C(char* self, void* rd) {
    char* owner = *(char**)(self + 0x1C);
    char* rec = (char*)fn_801E8BAC(1, 0x460);
    long n;
    long mx = -1;
    long total = 0;
    long bits;
    long i;
    long j;
    long k;
    *(long*)(rec + 0x00) = fn_801ED548(rd, 5);
    n = *(long*)(rec + 0x00);
    for (i = 0; i < n; i++) {
        long a = fn_801ED548(rd, 4);
        *(long*)(rec + 0x04 + i * 4) = a;
        if (mx < a) mx = a;
    }
    for (j = 0; j < mx + 1; j++) {
        *(long*)(rec + 0x80 + j * 4) = fn_801ED548(rd, 3) + 1;
        *(long*)(rec + 0xC0 + j * 4) = fn_801ED548(rd, 2);
        if (*(long*)(rec + 0xC0 + j * 4) >= 0) {
            if (*(long*)(rec + 0xC0 + j * 4) != 0) {
                *(long*)(rec + 0x100 + j * 4) = fn_801ED548(rd, 8);
            }
            {
                long d = *(long*)(rec + 0x100 + j * 4);
                if (!(d >= 0 && d < *(long*)(owner + 0x18))) {
                    fn_801FE474(rec);
                    return 0;
                }
            }
        } else {
            fn_801FE474(rec);
            return 0;
        }
        for (k = 0; k < (1L << *(long*)(rec + 0xC0 + j * 4)); k++) {
            long e = fn_801ED548(rd, 8) - 1;
            *(long*)(rec + 0x140 + j * 0x20 + k * 4) = e;
            if (!(e >= -1 && e < *(long*)(owner + 0x18))) {
                fn_801FE474(rec);
                return 0;
            }
        }
    }
    *(long*)(rec + 0x340) = fn_801ED548(rd, 2) + 1;
    bits = fn_801ED548(rd, 4);
    long lim = 1L << bits;
    k = 0;
    for (i = 0; i < n; i++) {
        total += *(long*)(rec + 0x80 + *(long*)(rec + 0x04 + i * 4) * 4);
        while (k < total) {
            long f = fn_801ED548(rd, bits);
            *(long*)(rec + 0x34C + k * 4) = f;
            if (!(f >= 0 && f < lim)) {
                fn_801FE474(rec);
                return 0;
            }
            k++;
        }
    }
    *(long*)(rec + 0x344) = 0;
    *(long*)(rec + 0x348) = lim;
    return rec;
}

extern "C" long fn_801FE934(long** a, long** b) {
    return **a - **b;
}

// Defined after its callers on purpose (fn_801FE70C calls it out of line): out of address order.
// Release of a 0x460-byte block (clear, then free the wrapper).
extern "C" void fn_801FE474(void* p) {
    if (p != 0) {
        memset(p, 0, 0x460);
        fn_801E8C68(p);
    }
}
