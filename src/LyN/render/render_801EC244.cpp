// Ogg container: page header access, page ingest into the stream buffer (fn_801ECC78), packet
// reassembly (fn_801ECA70), CRC-32 (fn_801EC578), stream buffer helpers and a 64-bit command reader.
// Ogg page header: "OggS" @0, version @4, flags @5 (1 continued, 2 BOS, 4 EOS), granule @6 (LE u64),
// serial @14 (LE u32), sequence @18 (LE u32), CRC @22 (LE u32), segment count @26, lacing table @27.
#include "LyN/lyn.h"

#define U32AT(p, off) (*(unsigned long*)((unsigned char*)(p) + (off)))

struct RND_Page { unsigned char* p; unsigned long pad4; unsigned char* body; unsigned long bodylen; };
struct RND_Crc { unsigned char* a; long na; unsigned char* b; long nb; };
struct RND_Buf { unsigned char* data; unsigned long cap; unsigned long used; unsigned long off; unsigned long rest[2]; unsigned long n18; };
struct RND_Parse { unsigned char* data; unsigned long cap; unsigned long used; unsigned long off; unsigned long f10; unsigned long f14; unsigned long f18; };
struct RND_Obj {
    unsigned char* data;      // 0x00 byte buffer
    unsigned long cap;        // 0x04
    unsigned long used;       // 0x08
    unsigned long off;        // 0x0c read cursor
    unsigned long* tabA;      // 0x10 u32 per segment (lacing value | flags)
    unsigned char* tabB;      // 0x14 8-byte granule per completed packet (hi, lo)
    unsigned long tabCap;     // 0x18
    unsigned long nEnt;       // 0x1c
    unsigned long nDone;      // 0x20 complete packets
    unsigned long nCons;      // 0x24
    char pad28[0x146 - 0x28];
};
struct RND_Out { unsigned char* start; unsigned long total; unsigned long fB; unsigned long fA; unsigned long g0; unsigned long g1; unsigned long c0; unsigned long c1; };
struct RND_Rec { unsigned char* start; unsigned long len; unsigned char* end; unsigned long sum; };

extern "C" void* fn_801E8C00(unsigned long size);
extern "C" void* fn_801E8C54(void* p, unsigned long size);
extern "C" void fn_801E8C68(void* p);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* memmove(void* dst, const void* src, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" int memcmp(const void* a, const void* b, unsigned long n);
extern "C" void* memchr(const void* p, int c, unsigned long n);
extern const unsigned long lbl_8042B1D0[256];   // CRC-32 table (MSB-first)
extern const char lbl_8054FCC8[5];              // "OggS"

extern "C" long fn_801EC244(RND_Page* pg);
extern "C" long fn_801EC250(RND_Page* pg);
extern "C" long fn_801EC260(RND_Page* pg);
extern "C" long fn_801EC270(RND_Page* pg);
// NONMATCHING: 41.2% target reads the 64-bit value with srawi sign lanes (signed long long), 8 steps unrolled
extern "C" long long fn_801EC280(RND_Page* pg);
extern "C" unsigned long fn_801EC354(RND_Page* pg);
extern "C" unsigned long fn_801EC384(RND_Page* pg);
extern "C" void fn_801EC4B8(RND_Obj* s, long n);
extern "C" void fn_801EC50C(RND_Obj* s, long n);
extern "C" long fn_801EC90C(RND_Buf* s);
extern "C" long fn_801ED00C(RND_Obj* s);
// NONMATCHING: 76.0% lacing loop scheduling; target is 4 bytes smaller; logic verified against asm
extern "C" long fn_801ED090(RND_Obj* s, RND_Out* out, long consume);

// Ogg page ingest: trims consumed packets, appends the body, records lacing values and granule positions.
// NONMATCHING: 84.7% register allocation differs (target keeps page ptr in r18); logic verified against asm
extern "C" long fn_801ECC78(RND_Obj* s, RND_Page* pg) {
    unsigned char* hp = pg->p;
    unsigned char* body = pg->body;
    unsigned long bodylen = pg->bodylen;
    long version = fn_801EC244(pg);
    long cont = fn_801EC250(pg);
    long bos = fn_801EC260(pg);
    long eos = fn_801EC270(pg);
    long long gran = fn_801EC280(pg);
    unsigned long serial = fn_801EC354(pg);
    unsigned long seq = fn_801EC384(pg);
    long nseg = hp[0x1a];
    long i = 0;
    unsigned long consumed = s->nCons;
    unsigned long ghi = (unsigned long)((unsigned long long)gran >> 32);
    unsigned long glo = (unsigned long)gran;

    if (s->off != 0) {
        s->used = s->used - s->off;
        if (s->used != 0) memmove(s->data, s->data + s->off, s->used);
        s->off = 0;
    }
    if (consumed != 0) {
        long left = (long)s->nEnt - (long)consumed;
        if (left != 0) {
            memmove(s->tabA, s->tabA + consumed, left * 4);
            memmove(s->tabB, s->tabB + consumed * 8, left * 8);
        }
        s->nEnt = s->nEnt - consumed;
        s->nDone = s->nDone - consumed;
        s->nCons = 0;
    }
    if (serial != U32AT(s, 0x14e)) return -1;
    if (version > 0) return -1;
    fn_801EC50C(s, nseg + 1);
    if (seq != U32AT(s, 0x152)) {
        for (long k = (long)s->nDone; k < (long)s->nEnt; k++) s->used = s->used - (unsigned char)s->tabA[k];
        s->nEnt = s->nDone;
        if (U32AT(s, 0x152) != 0xFFFFFFFF) {
            s->tabA[s->nDone] = 0x400;
            s->nEnt = s->nDone + 1;
            s->nDone++;
        }
    }
    if (cont != 0 && ((long)s->nEnt < 1 || s->tabA[s->nEnt - 1] == 0x400)) {
        bos = 0;
        for (long k = nseg; k > 0; k--) {
            unsigned long seg = hp[0x1b + i];
            body += seg;
            bodylen -= seg;
            i++;
            if (seg < 0xff) break;
        }
    }
    if (bodylen != 0) {
        fn_801EC4B8(s, (long)bodylen);
        memcpy(s->data + s->used, body, bodylen);
        s->used += bodylen;
    }
    long lastDone = -1;
    for (; i < nseg; i++) {
        unsigned long seg = hp[0x1b + i];
        s->tabA[s->nEnt] = seg;
        U32AT(s->tabB + s->nEnt * 8, 0) = 0xFFFFFFFF;
        U32AT(s->tabB + s->nEnt * 8, 4) = 0xFFFFFFFF;
        if (bos != 0) {
            s->tabA[s->nEnt] |= 0x100;
            bos = 0;
        }
        if (seg < 0xff) lastDone = (long)s->nEnt;
        s->nEnt++;
        if (seg < 0xff) s->nDone = s->nEnt;
    }
    if (lastDone != -1) {
        U32AT(s->tabB + lastDone * 8, 0) = ghi;
        U32AT(s->tabB + lastDone * 8, 4) = glo;
    }
    if (eos != 0) {
        U32AT(s, 0x146) = 1;
        if ((long)s->nEnt > 0) s->tabA[s->nEnt - 1] |= 0x200;
    }
    U32AT(s, 0x152) = seq + 1;
    return 0;
}

extern "C" long fn_801EC244(RND_Page* pg) { return pg->p[4]; }
extern "C" long fn_801EC250(RND_Page* pg) { return pg->p[5] & 1; }
extern "C" long fn_801EC260(RND_Page* pg) { return pg->p[5] & 2; }
extern "C" long fn_801EC270(RND_Page* pg) { return pg->p[5] & 4; }

// Granule position: 8 bytes at +6, little-endian.
// NONMATCHING: 41.2% target reads the 64-bit value with srawi sign lanes (signed long long), 8 steps unrolled
extern "C" long long fn_801EC280(RND_Page* pg) {
    unsigned char* h = pg->p;
    long long v = h[13];
    v = (v << 8) | h[12];
    v = (v << 8) | h[11];
    v = (v << 8) | h[10];
    v = (v << 8) | h[9];
    v = (v << 8) | h[8];
    v = (v << 8) | h[7];
    v = (v << 8) | h[6];
    return v;
}

extern "C" unsigned long fn_801EC354(RND_Page* pg) {
    unsigned char* h = pg->p;
    return h[14] | ((unsigned long)h[15] << 8) | ((unsigned long)h[16] << 16) | ((unsigned long)h[17] << 24);
}

extern "C" unsigned long fn_801EC384(RND_Page* pg) {
    unsigned char* h = pg->p;
    return h[18] | ((unsigned long)h[19] << 8) | ((unsigned long)h[20] << 16) | ((unsigned long)h[21] << 24);
}

// Stream init: 0x166-byte object, 0x4000 data buffer, u32 table (0x400 entries) and 8-byte table.
// NONMATCHING: 90.9% target saves r30/r31 with two stw (we emit stmw) and reloads tabCap
extern "C" long fn_801EC3B4(RND_Obj* s, unsigned long serial) {
    if (s != 0) {
        memset(s, 0, 0x166);
        s->cap = 0x4000;
        s->data = (unsigned char*)fn_801E8C00(0x4000);
        s->tabCap = 0x400;
        s->tabA = (unsigned long*)fn_801E8C00(0x1000);
        s->tabB = (unsigned char*)fn_801E8C00(s->tabCap * 8);
        U32AT(s, 0x14e) = serial;
        return 0;
    }
    return -1;
}

extern "C" long fn_801EC444(RND_Obj* s) {
    if (s != 0) {
        if (s->data != 0) fn_801E8C68(s->data);
        if (s->tabA != 0) fn_801E8C68(s->tabA);
        if (s->tabB != 0) fn_801E8C68(s->tabB);
        memset(s, 0, 0x166);
    }
    return 0;
}

// Ensure room for n more bytes (grows to cap + n + 0x400).
extern "C" void fn_801EC4B8(RND_Obj* s, long n) {
    if ((long)s->cap <= (long)s->used + n) {
        s->cap = n + (long)s->cap + 0x400;
        s->data = (unsigned char*)fn_801E8C54(s->data, s->cap);
    }
}

// Ensure room for n more table entries (grows to tabCap + n + 0x20).
extern "C" void fn_801EC50C(RND_Obj* s, long n) {
    if ((long)s->tabCap <= (long)s->nEnt + n) {
        s->tabCap = n + s->tabCap + 0x20;
        s->tabA = (unsigned long*)fn_801E8C54(s->tabA, s->tabCap * 4);
        s->tabB = (unsigned char*)fn_801E8C54(s->tabB, s->tabCap * 8);
    }
}

// CRC-32 (MSB-first, table lbl_8042B1D0) over region a (na bytes) then b (nb bytes); the result is
// stored little-endian into a[0x16..0x19] after zeroing those bytes first.
// NONMATCHING: 77.6% CRC loops: target has an extra count guard per region and different scheduling
extern "C" void fn_801EC578(RND_Crc* c) {
    if (c == 0) return;
    unsigned char* a = c->a;
    a[0x16] = 0;
    a[0x17] = 0;
    a[0x18] = 0;
    a[0x19] = 0;
    unsigned long crc = 0;
    long i = 0;
    if (c->na > 8) {
        for (; i < c->na - 8; i += 8) {
            unsigned char* q = c->a + i;
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[0]];
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[1]];
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[2]];
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[3]];
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[4]];
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[5]];
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[6]];
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[7]];
        }
    }
    for (; i < c->na; i++) crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ c->a[i]];
    i = 0;
    if (c->nb > 8) {
        for (; i < c->nb - 8; i += 8) {
            unsigned char* q = c->b + i;
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[0]];
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[1]];
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[2]];
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[3]];
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[4]];
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[5]];
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[6]];
            crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ q[7]];
        }
    }
    for (; i < c->nb; i++) crc = (crc << 8) ^ lbl_8042B1D0[(crc >> 24) ^ c->b[i]];
    a = c->a;
    a[0x16] = (unsigned char)crc;
    a[0x17] = (unsigned char)(crc >> 8);
    a[0x18] = (unsigned char)(crc >> 16);
    a[0x19] = (unsigned char)(crc >> 24);
}

extern "C" long fn_801EC940(RND_Buf* s) {
    if (s != 0) {
        if (s->data != 0) fn_801E8C68(s->data);
        fn_801EC90C(s);
    }
    return 0;
}

extern "C" long fn_801EC90C(RND_Buf* s) {
    if (s != 0) memset(s, 0, 0x1c);
    return 0;
}

// Reserve n bytes at the write position (compacts consumed bytes first); returns the write pointer.
// NONMATCHING: 93.1% target saves r30/r31 with two stw (we emit stmw)
extern "C" unsigned char* fn_801EC98C(RND_Buf* s, long n) {
    if (s->off != 0) {
        s->used = s->used - s->off;
        if ((long)s->used > 0) memmove(s->data, s->data + s->off, s->used);
        s->off = 0;
    }
    if (n > (long)s->cap - (long)s->used) {
        unsigned long nc = n + s->used + 0x1000;
        if (s->data != 0) s->data = (unsigned char*)fn_801E8C54(s->data, nc);
        else s->data = (unsigned char*)fn_801E8C00(nc);
        s->cap = nc;
    }
    return s->data + s->used;
}

// Commit n written bytes; fails when they do not fit.
extern "C" long fn_801ECA48(RND_Buf* s, long n) {
    long u = (long)s->used + n;
    if (u > (long)s->cap) return -1;
    s->used = u;
    return 0;
}

// Reads one Ogg packet from the stream buffer. Returns the packet size (header + payload) on success,
// 0 when more data is needed, and a negative skipped count when the bytes are not a valid page.
// NONMATCHING: 82.6% register allocation and resync tail layout; logic verified against asm
extern "C" long fn_801ECA70(RND_Parse* s, RND_Rec* out) {
    unsigned long cur = s->off;
    unsigned char* p = s->data + cur;
    long rem = (long)s->used - (long)cur;
    bool resync = false;

    if (s->f14 == 0) {
        if (rem < 0x1b) return 0;
        if (memcmp(p, lbl_8054FCC8, 4) != 0) {
            resync = true;
        } else {
            long hdr = p[0x1a] + 0x1b;
            if (rem < hdr) return 0;
            for (long k = 0; k < p[0x1a]; k++) s->f18 += p[0x1b + k];
            s->f14 = hdr;
        }
    }
    if (!resync) {
        if ((long)(s->f18 + s->f14) > rem) return 0;
        unsigned char saved[4];
        RND_Crc c;
        memcpy(saved, p + 0x16, 4);
        memset(p + 0x16, 0, 4);
        c.a = p;
        c.na = (long)s->f14;
        c.b = p + s->f14;
        c.nb = (long)s->f18;
        fn_801EC578(&c);
        if (memcmp(saved, p + 0x16, 4) != 0) {
            memcpy(p + 0x16, saved, 4);
            resync = true;
        } else {
            if (out != 0) {
                out->start = p;
                out->len = s->f14;
                out->end = p + s->f14;
                out->sum = s->f18;
            }
            unsigned long recsize = s->f14 + s->f18;
            s->f10 = 0;
            s->off = cur + recsize;
            s->f14 = 0;
            s->f18 = 0;
            return (long)recsize;
        }
    }
    s->f14 = 0;
    s->f18 = 0;
    unsigned char* found = (unsigned char*)memchr(p + 1, 0x4f, rem - 1);
    if (found == 0) found = s->data + s->used;
    s->off = (unsigned long)(found - s->data);
    return (long)(p - found);
}

extern "C" long fn_801ECFEC(RND_Obj* s) {
    s->used = 0;
    s->off = 0;
    s->tabA = 0;
    s->tabB = 0;
    s->tabCap = 0;
    return 0;
}

// NONMATCHING: 79.6% target saves r30/r31 with two stw (we emit stmw)
extern "C" long fn_801ED050(RND_Obj* s, unsigned long arg) {
    fn_801ED00C(s);
    U32AT(s, 0x14e) = arg;
    return 0;
}

extern "C" long fn_801ED00C(RND_Obj* s) {
    s->used = 0;
    s->off = 0;
    s->nEnt = 0;
    s->nDone = 0;
    s->nCons = 0;
    U32AT(s, 0x142) = 0;
    U32AT(s, 0x146) = 0;
    U32AT(s, 0x14a) = 0;
    U32AT(s, 0x152) = 0xFFFFFFFF;
    U32AT(s, 0x15a) = 0;
    U32AT(s, 0x156) = 0;
    U32AT(s, 0x162) = 0;
    U32AT(s, 0x15e) = 0;
    return 0;
}

// Command reader: reads entries from tabA starting at nCons; a 0x400 entry is a skip (returns -1);
// 0xff-terminated runs are summed into one record; consume advances the cursor by the record size.
// NONMATCHING: 76.0% lacing loop scheduling; target is 4 bytes smaller; logic verified against asm
extern "C" long fn_801ED090(RND_Obj* s, RND_Out* out, long consume) {
    unsigned long idx = s->nCons;
    if (s->nDone <= idx) return 0;
    unsigned long e = s->tabA[idx];
    if ((e & 0x400) != 0) {
        unsigned long long c = ((unsigned long long)U32AT(s, 0x156) << 32) | U32AT(s, 0x15a);
        c++;
        U32AT(s, 0x156) = (unsigned long)(c >> 32);
        U32AT(s, 0x15a) = (unsigned long)c;
        s->nCons = idx + 1;
        return -1;
    }
    if (out == 0 && consume == 0) return 1;
    unsigned long low = e & 0xff;
    unsigned long total = low;
    unsigned long fA = e & 0x200;
    unsigned long fB = e & 0x100;
    while (low == 0xff) {
        idx++;
        unsigned long e2 = s->tabA[idx];
        if ((e2 & 0x200) != 0) fA = 0x200;
        low = e2 & 0xff;
        total += low;
    }
    if (out != 0) {
        out->fA = fA;
        out->fB = fB;
        out->start = s->data + s->off;
        out->total = total;
        unsigned long* g = (unsigned long*)(s->tabB + idx * 8);
        out->g0 = g[0];
        out->g1 = g[1];
        out->c0 = U32AT(s, 0x156);
        out->c1 = U32AT(s, 0x15a);
    }
    if (consume != 0) {
        unsigned long long c = ((unsigned long long)U32AT(s, 0x156) << 32) | U32AT(s, 0x15a);
        c++;
        U32AT(s, 0x156) = (unsigned long)(c >> 32);
        U32AT(s, 0x15a) = (unsigned long)c;
        s->off = s->off + total;
        s->nCons = idx + 1;
    }
    return 1;
}

extern "C" long fn_801ED1E4(RND_Obj* s, RND_Out* out) { return fn_801ED090(s, out, 1); }
extern "C" long fn_801ED1EC(RND_Obj* s, RND_Out* out) { return fn_801ED090(s, out, 0); }
