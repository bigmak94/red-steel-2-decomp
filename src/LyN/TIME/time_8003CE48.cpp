// Stream / file layer of the TIME + DVD module (main.dol 0x8003CE48-0x8003D8B0).
// Stream objects (0x68 bytes) own a data ring buffer and a request queue; reads and writes are split into
// chunks that are queued with a completion callback. A one-second alarm (fn_8003CED4) drives the pending count.
// Names are provisional: they describe what the code does, not the original identifiers. R4 (Rabbids: Travel in
// Time) names this the STD IO layer over DVD: TIME_Stream = WiiFileInfo (a DVDFileInfo at +0x04, so f38 is the
// file length), fn_8003D1B4 = STD_h_IOOpenReadFile, fn_8003D550 = STD_b_IOReadFile, lbl_8054DCE0 = idle callback
// pumped while a DVD command is busy.
#include "LyN/lyn.h"

typedef long (*TIME_Cb)(void*, void*);

struct TIME_Stream {
    char* buf;                      // 0x00 ring buffer, bufSize bytes
    char queue[0x2c];               // 0x04 queue object, passed as &s->queue to fn_8032xxxx
    void* link;                     // 0x30 self while queued, otherwise the previous link
    unsigned long f34;              // 0x34
    unsigned long f38;              // 0x38 size of the pending chunk (limit used by reads)
    unsigned long f3c;              // 0x3c
    unsigned long segStart;         // 0x40 start of the current segment
    unsigned long segLen;           // 0x44 length of the current segment
    unsigned long avail;            // 0x48 bytes available to read
    unsigned long pos;              // 0x4c read position
    long handle;                    // 0x50 file/handle id
    unsigned long bufSize;          // 0x54
    unsigned long f58;              // 0x58
    unsigned char mode;             // 0x5c
    char pad5d[3];
    TIME_Cb callback;               // 0x60 completion callback
    void* prev;                     // 0x64
};

struct TIME_Req {                   // queue entry handed to the completion callback
    char pad[0x2c];
    TIME_Stream* stream;            // 0x2c
};

struct TIME_Node {                  // pending-request node
    char pad0[0xc];
    TIME_Stream* stream;            // 0x0c
    char pad1[0xc];
    TIME_Node* next;                // 0x1c
};

struct TIME_Heap { char pad[0x24]; unsigned long id; };   // 0x24: heap id

extern void (*lbl_8054DCE0)();                               // read-loop pump callback
extern long lbl_8054DCE4;                                  // set by the alarm handler
extern long lbl_8054DCE8;                                  // stream-queue enable flag
extern long lbl_8054DCEC;                                  // pending alarm count
extern TIME_Node* lbl_8054DCF0;                            // pending-request list head
extern char lbl_8054F450;                                  // address-only constant (returned by fn_8003D028)
extern char lbl_804A7F40[];                                // alarm object / critical section
extern char lbl_804A807C[];                                // heap pool

extern "C" long OSDisableInterrupts();
extern "C" void OSRestoreInterrupts(long level);
extern "C" void OSSetAlarm(void* alarm, long long tick, void (*handler)(void*, void*));
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* memset(void* dst, int c, unsigned long n);

extern "C" void fn_802C2A30(void* lock);
extern "C" void fn_802CAE60(void* cookie);
extern "C" long fn_802CAED0(void* stream, void* req);
extern "C" char* fn_800302C8(const char* path);
extern "C" long fn_80329BD0(const char* name);
extern "C" long fn_80329EE0(long handle, void* queue);
extern "C" void fn_8032A210(void* queue);
extern "C" void fn_8032A410(void* queue, unsigned long a, unsigned long b, unsigned long c, TIME_Cb cb, unsigned long mode);
extern "C" long DVDGetCommandBlockStatus(void* block);
extern "C" void* fn_800401B0(void* pool, unsigned long size, unsigned long align, unsigned long heap);
extern "C" void* fn_80040610(void* pool, void* ptr, unsigned long size, unsigned long align);
extern "C" void fn_800403C4(void* pool, void* ptr);
extern "C" TIME_Heap* fn_80007368(void* pool);

// The alarm fires once per period; the period is one second in time-base ticks (bus clock / 4 / 1000 * 1000).
inline unsigned long TIME_SecondTicks() { return ((*(unsigned long*)0x800000F8 >> 2) / 1000) * 1000; }

inline void* TIME_Alloc(unsigned long size) {
    return fn_800401B0(lbl_804A807C, size, 0x20, fn_80007368(lbl_804A807C)->id);
}

// ---- 8003CE48: STD_snwprintf, forwards its variadic arguments to the wide vsnprintf (fn_802B3BF8) ----
// CodeWarrior va_list (MSL stdarg.h layout) filled by the __builtin_va_info intrinsic.
struct STD_va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char* input_arg_area;
    char* reg_save_area;
};
typedef STD_va_list_struct STD_va_list[1];
extern "C" int fn_802B3BF8(unsigned short* dst, unsigned long n, const unsigned short* fmt, STD_va_list_struct* ap);

int STD_snwprintf(unsigned short* dst, unsigned long n, const unsigned short* fmt, ...) {
    STD_va_list ap;
    __builtin_va_info(&ap);
    return fn_802B3BF8(dst, n, fmt, ap);
}

// ---- 8003CED4: alarm handler ----
extern "C" void fn_8003CED4(void* alarm, void* ctx) {
    lbl_8054DCE4 = 1;
}

// ---- 8003CEE0: queue completion, runs the item callback when the pending count reaches its step ----
extern "C" void fn_8003CEE0(void* a, void* b) {
    TIME_Req* req = (TIME_Req*)b;
    long irq = OSDisableInterrupts();
    fn_802C2A30(lbl_804A7F40);
    if (--lbl_8054DCEC != 0) {
        OSSetAlarm(lbl_804A7F40, TIME_SecondTicks(), fn_8003CED4);
    }
    OSRestoreInterrupts(irq);
    TIME_Stream* s = req->stream;
    s->link = s->prev;
    if (s->callback) {
        s->callback(a, b);
    }
}

// ---- 8003CF90: set the mode byte ----
extern "C" long fn_8003CF90(TIME_Stream* s, unsigned char mode) {
    if (s == 0) {
        return 0;
    }
    s->mode = mode;
    return 1;
}

// ---- 8003CFAC: resize the ring buffer (realloc), reset the segment ----
// The handle is an int (R4: STD_b_IOSetFileCacheSize(int, unsigned long)); casting it at every access makes
// the compiler re-read bufSize after the store, as the target does.
extern "C" long fn_8003CFAC(int h, unsigned long size) {
    if (h == 0) {
        return 0;
    }
    if (((TIME_Stream*)h)->bufSize != size) {
        ((TIME_Stream*)h)->bufSize = size;
        ((TIME_Stream*)h)->buf = (char*)fn_80040610(lbl_804A807C, ((TIME_Stream*)h)->buf, ((TIME_Stream*)h)->bufSize, 0x20);
        ((TIME_Stream*)h)->avail = 0;
        ((TIME_Stream*)h)->segStart = 0;
        ((TIME_Stream*)h)->segLen = 0;
        ((TIME_Stream*)h)->pos = 0;
    }
    return 1;
}

extern "C" void* fn_8003D028() { return &lbl_8054F450; }
extern "C" void* fn_8003D030() { return &lbl_8054F450; }
extern "C" void* fn_8003D038() { return &lbl_8054F450; }
extern "C" long fn_8003D040() { return 0; }

// ---- 8003D048: alias ----
extern "C" TIME_Stream* fn_8003D1B4(const char* path);
extern "C" TIME_Stream* fn_8003D048(const char* path) { return fn_8003D1B4(path); }

// ---- 8003D04C: recompute the bytes available at the read position ----
extern "C" void fn_8003D04C(TIME_Stream* s) {
    unsigned long start = s->segStart;
    unsigned long pos = s->pos;
    if (pos >= start) {
        unsigned long len = s->segLen;
        if (pos < start + len) {
            s->avail = len - (pos - start);
            return;
        }
    }
    s->avail = 0;
}

extern "C" void fn_8003D0F0(TIME_Stream* s, unsigned long a, unsigned long b, unsigned long c, TIME_Cb w);

// ---- 8003D088: place a segment at the ring tail and queue it ----
extern "C" void fn_8003D088(TIME_Stream* s, unsigned long a, unsigned long b, TIME_Cb c) {
    s->segStart = b;
    s->segLen = a;
    unsigned long end = (unsigned long)s->buf + s->bufSize;
    unsigned long x = end - a;
    fn_8003D04C(s);
    fn_8003D0F0(s, x, a, b, c);
}

// ---- 8003D0F0: queue one chunk (ring offset a, length b, position c) with completion callback w ----
extern "C" void fn_8003D0F0(TIME_Stream* s, unsigned long a, unsigned long b, unsigned long c, TIME_Cb w) {
    if (lbl_8054DCE8) {
        s->callback = w;
        s->prev = s->link;
        s->link = s;
        long irq = OSDisableInterrupts();
        long count = lbl_8054DCEC;
        lbl_8054DCEC = count + 1;
        if (count == 0) {
            OSSetAlarm(lbl_804A7F40, TIME_SecondTicks(), fn_8003CED4);
        }
        OSRestoreInterrupts(irq);
        w = (TIME_Cb)fn_8003CEE0;
    }
    fn_8032A410(s->queue, a, b, c, w, s->mode);
}

// ---- 8003D1B4: open a stream by name (normalise slashes, collapse "//", look up the handle) ----
extern "C" TIME_Stream* fn_8003D1B4(const char* path) {
    if (path == 0 || *path == 0) {
        return 0;
    }
    char* copy = fn_800302C8(path);
    for (char* p = copy; *p; p++) {
        if (*p == '\\') {
            *p = '/';
        }
    }
    char name[0x400];
    name[0] = 0;
    char* out = name;
    char* src = copy;
    while (*src) {
        if (*src == '/' && src[1] == '/') {
            src++;
        } else {
            *out++ = *src++;
        }
    }
    *out = 0;
    long id = fn_80329BD0(name);
    if (id == -1) {
        return 0;
    }
    TIME_Stream* s = (TIME_Stream*)TIME_Alloc(0x68);
    memset(s, 0, 0x68);
    s->bufSize = 0x10000;
    s->buf = (char*)TIME_Alloc(s->bufSize);
    memset(s->buf, 0, s->bufSize);
    s->avail = 0;
    s->segStart = 0;
    s->segLen = 0;
    s->pos = 0;
    s->mode = 2;
    s->handle = id;
    if (fn_80329EE0(s->handle, s->queue) == 0) {
        fn_800403C4(lbl_804A807C, s->buf);
        fn_800403C4(lbl_804A807C, s);
        return 0;
    }
    return s;
}

// ---- 8003D368: returns 0
extern "C" long fn_8003D368() { return 0; }

// ---- 8003D3BC: clone a stream ----
extern "C" TIME_Stream* fn_8003D3BC(TIME_Stream* src) {
    if (src == 0) {
        return 0;
    }
    TIME_Stream* d = (TIME_Stream*)TIME_Alloc(0x68);
    memset(d, 0, 0x68);
    d->bufSize = src->bufSize;
    d->buf = (char*)TIME_Alloc(d->bufSize);
    memset(d->buf, 0, d->bufSize);
    d->avail = 0;
    d->segStart = 0;
    d->segLen = 0;
    d->pos = 0;
    d->mode = src->mode;
    d->handle = src->handle;
    if (fn_80329EE0(d->handle, d->queue) == 0) {
        fn_800403C4(lbl_804A807C, d->buf);
        fn_800403C4(lbl_804A807C, d);
        return 0;
    }
    return d;
}

// ---- 8003D4C0: copy min(*n, avail) bytes out of the ring, advance the pointers ----
extern "C" void fn_8003D4C0(TIME_Stream* s, unsigned long* n, char** dst) {
    unsigned long k = *n;
    if (s->avail <= k) {
        k = s->avail;
    }
    memcpy(*dst, s->buf + s->bufSize - s->avail, k);
    *n -= k;
    *dst += k;
    s->avail -= k;
    s->pos += k;
}

// ---- 8003D550: read count bytes into dst (fast direct path when everything is 32-byte aligned) ----
// int handle (R4: STD_b_IOReadFile(int, void*, unsigned long)); the remaining count is signed (bgt tests).
extern "C" long fn_8003D550(int h, void* buf, unsigned long size) {
    if (((unsigned long)buf & 0x1f) == 0 && (size & 0x1f) == 0 && (((TIME_Stream*)h)->pos & 0x1f) == 0 &&
        size > ((TIME_Stream*)h)->bufSize) {
        fn_8003D0F0((TIME_Stream*)h, (unsigned long)buf, size, ((TIME_Stream*)h)->pos, 0);
        ((TIME_Stream*)h)->pos += size;
        fn_8003D04C((TIME_Stream*)h);
        while (DVDGetCommandBlockStatus(((TIME_Stream*)h)->queue)) {
            lbl_8054DCE0();
        }
    } else {
        char* out = (char*)buf;
        long cnt = size;
        if (((TIME_Stream*)h)->avail != 0) {
            fn_8003D4C0((TIME_Stream*)h, (unsigned long*)&cnt, &out);
        }
        if (cnt <= 0) {
            return 1;
        }
        size = (cnt + 0x201f) & ~0x1fUL;
        if (size > ((TIME_Stream*)h)->bufSize) {
            size = ((TIME_Stream*)h)->bufSize;
        }
        unsigned long skip;
        if (((TIME_Stream*)h)->f38 > size) {
            skip = ((((TIME_Stream*)h)->f38 - size) + 3) & ~3UL;
        } else {
            size = (((TIME_Stream*)h)->f38 + 0x1f) & ~0x1fUL;
            skip = 0;
        }
        while (cnt > 0) {
            unsigned long m = ((TIME_Stream*)h)->pos & ~3UL;
            fn_8003D088((TIME_Stream*)h, size, (skip < m) ? skip : m, 0);
            while (DVDGetCommandBlockStatus(((TIME_Stream*)h)->queue)) {
                lbl_8054DCE0();
            }
            fn_8003D4C0((TIME_Stream*)h, (unsigned long*)&cnt, &out);
        }
    }
    return 1;
}

// ---- 8003D6D0: completion helper, forwards to fn_802CAED0 with the request's stream ----
extern "C" long fn_8003D6D0(void* a, void* b) {
    return fn_802CAED0(((TIME_Req*)b)->stream, b);
}

// ---- 8003D6D8: write-side variant of 8003D550, stores cookie in link and completes with fn_802CAE60 ----
// int handle (R4: STD_b_IOReadFileAsyncWait(int, void*, unsigned long, void*)); same shape as fn_8003D550.
extern "C" long fn_8003D6D8(int h, void* buf, unsigned long size, void* cookie) {
    ((TIME_Stream*)h)->link = cookie;
    if (((unsigned long)buf & 0x1f) == 0 && (size & 0x1f) == 0 && (((TIME_Stream*)h)->pos & 3) == 0 &&
        size > ((TIME_Stream*)h)->bufSize) {
        fn_8003D0F0((TIME_Stream*)h, (unsigned long)buf, size, ((TIME_Stream*)h)->pos, fn_8003D6D0);
        fn_802CAE60(cookie);
    } else {
        char* out = (char*)buf;
        long cnt = size;
        if (((TIME_Stream*)h)->avail != 0) {
            fn_8003D4C0((TIME_Stream*)h, (unsigned long*)&cnt, &out);
        }
        if (cnt <= 0) {
            return 1;
        }
        size = (cnt + 0x2000) & ~0x1fUL;
        if (size > ((TIME_Stream*)h)->bufSize) {
            size = ((TIME_Stream*)h)->bufSize;
        }
        unsigned long skip;
        if (((TIME_Stream*)h)->f38 > size) {
            skip = ((((TIME_Stream*)h)->f38 - size) + 3) & ~3UL;
        } else {
            size = (((TIME_Stream*)h)->f38 + 0x1f) & ~0x1fUL;
            skip = 0;
        }
        while (cnt > 0) {
            unsigned long m = ((TIME_Stream*)h)->pos & ~3UL;
            fn_8003D088((TIME_Stream*)h, size, (skip < m) ? skip : m, fn_8003D6D0);
            fn_802CAE60(cookie);
            fn_8003D4C0((TIME_Stream*)h, (unsigned long*)&cnt, &out);
        }
    }
    return 1;
}

extern "C" void fn_8003D370(TIME_Stream* s);

// ---- 8003D820: drop all pending requests of a stream, return whether s was one of them ----
extern "C" long fn_8003D820(TIME_Stream* s) {
    TIME_Node* next;
    long found = 0;
    TIME_Node* n;
    if (lbl_8054DCF0 == 0) {
        return 0;
    }
    long irq = OSDisableInterrupts();
    n = lbl_8054DCF0;
    lbl_8054DCF0 = 0;
    OSRestoreInterrupts(irq);
    while (n != 0) {
        next = n->next;
        if (s == (TIME_Stream*)n) {
            found = 1;
        }
        fn_8003D370(n->stream);
        fn_800403C4(lbl_804A807C, n);
        n = next;
    }
    return found;
}

// 8003D370 is defined after its caller 8003D820 (defined earlier, mwcc would inline it there).
// ---- 8003D370: destroy a stream ----
extern "C" void fn_8003D370(TIME_Stream* s) {
    fn_8032A210(s->queue);
    fn_800403C4(lbl_804A807C, s->buf);
    fn_800403C4(lbl_804A807C, s);
}
