// IO (input thread / worker and timing) engine functions, 0x800249D0-0x80025230.
// Worker object (IO_Worker_): +0x00 value, +0x04 zeroed, +0x08 0x50-byte context block (zeroed, its address is
// stored in the thread's +0x310), +0x58 OSThread (flag 0x80000000 = owned), +0x5C thread stack (flag 0x40000000
// = owned), +0x60 flags. IO_Buf_: a growable array (data, element stride, requested capacity, count, allocated count).
#include "LyN/lyn.h"

// heap handle and small-data/float globals of the IO module
extern char lbl_804A807C[16];                  // heap used by the worker and buffer allocations
extern char lbl_80423F38[64];                  // object passed to fn_8002FA0C
extern unsigned char lbl_8054DB80;
extern long lbl_8054DB88;
extern long lbl_8054D0D0;
extern float lbl_8054D0D4;
extern float lbl_8054D0D8;
extern float lbl_8054D0DC;
extern unsigned long lbl_8054DB90;             // 64-bit timestamps stored as hi/lo pairs
extern unsigned long lbl_8054DB94;
extern unsigned long lbl_8054DB98;
extern unsigned long lbl_8054DB9C;
extern unsigned long lbl_8054DBA0;
extern unsigned long lbl_8054DBA4;
extern float lbl_8054DBA8;
extern float lbl_8054DBAC;
extern float lbl_8054DBB0;
extern long lbl_8054DBB4;
extern float lbl_8054DBB8;
extern float lbl_8054DBBC;
extern float lbl_8054DBC0;
extern float lbl_8054DBC4;
extern long lbl_8054DBC8;
extern double lbl_8054DBD0;                    // seconds per time-base tick

// SDK / engine helpers (declared, defined elsewhere)
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, long flag);  // alloc
extern "C" void fn_800403C4(void* heap, void* p);                                              // free
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);                         // realloc
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);                                  // alloc
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void OSCancelThread(void* thread);
extern "C" unsigned long long OSGetTime();
extern "C" long fn_802CB270(void* thread);
extern "C" long fn_802CB860(void* thread, long a, void* o, char* end, long size, long kind, unsigned short flag);
extern "C" void fn_802CBEF0(void* thread);
extern "C" void fn_802CBDA0(void* thread, long* out);
extern "C" void fn_802C9720(void* mutex);
extern "C" void fn_802C9760(void* mutex);
extern "C" void fn_802C9840(void* mutex);
extern "C" long fn_802CAE00(void* a, long b);
extern "C" long fn_802CB260();
extern "C" float fn_8002FA0C(void* obj, long* out, float dflt);
extern "C" double fn_802A67C8(unsigned long long v);
extern "C" unsigned long long fn_802A6878(double v);
extern "C" void fn_80024FEC();

struct IO_Thread_ { char pad[0x310]; void* ctx; };     // OSThread-sized object; ctx at +0x310

struct IO_Worker_ {
    long f00;                  // +0x00
    long f04;                  // +0x04
    char sub[0x50];            // +0x08 context block
    IO_Thread_* thread;        // +0x58
    void* stack;               // +0x5C
    unsigned long flags;       // +0x60
};

struct IO_Buf_ {
    void* data;                // +0x00
    long stride;               // +0x04
    long cap;                  // +0x08
    long count;                // +0x0C
    long allocCap;             // +0x10
};

extern "C" IO_Worker_* fn_800249D0(IO_Worker_* o, long a2, long a3, long a4, long mode, long a6, long a7);
extern "C" IO_Worker_* fn_80024A9C(IO_Worker_* o, void* a2, void* a3, long a4, long a5, long a6, long a7, long a8, long a9);
extern "C" void fn_80024AE0(IO_Worker_* o, void* p2, void* p3, long p4, long p5, long p6, long kind, long p8, long p9);
extern "C" IO_Worker_* fn_80024C10(IO_Worker_* o, short freeSelf);
extern "C" long fn_80024CEC(IO_Worker_* o);
extern "C" void fn_80024D50();
extern "C" void fn_80024DF4();
extern "C" void fn_80024EBC();
extern "C" void fn_80024FEC();
extern "C" void* fn_80025044(void* p, short n);
extern "C" long fn_80025094(IO_Buf_* o, long stride, long cap, long dyn);
extern "C" void fn_80025120(IO_Buf_* o);
extern "C" void fn_8002517C(IO_Buf_* o);
extern "C" void fn_800251D8(IO_Buf_* o);

// Worker start: stores the first value, maps the mode to a kind code and starts the worker through fn_80024AE0.
extern "C" IO_Worker_* fn_800249D0(IO_Worker_* o, long a2, long a3, long a4, long mode, long a6, long a7) {
    o->f00 = a4;
    o->f04 = 0;
    long kind;
    switch (mode) {
    case 0: kind = 0x1f; break;
    case 1: kind = 0x1e; break;
    case 2: kind = 0x11; break;
    case 4: kind = 0xf; break;
    case 5: kind = 1; break;
    case 6: kind = 0; break;
    default: kind = 0x10; break;
    }
    fn_80024AE0(o, 0, 0, a2, a3, a4, kind, a6, a7);
    return o;
}

extern "C" IO_Worker_* fn_80024A9C(IO_Worker_* o, void* a2, void* a3, long a4, long a5, long a6, long a7, long a8, long a9) {
    o->f00 = a6;
    o->f04 = 0;
    fn_80024AE0(o, a2, a3, a4, a5, a6, a7, a8, a9);
    return o;
}

// Creates (or adopts) the thread and its stack, runs the setup call and clears the 0x50-byte context block.
// flags: bit 31 = thread owned, bit 30 = stack owned (bitfields, first field = most significant bit).
struct IO_Flags_ { unsigned long threadOwned : 1; unsigned long stackOwned : 1; unsigned long rest : 30; };

extern "C" void fn_80024AE0(IO_Worker_* o, void* p2, void* p3, long p4, long p5, long p6, long kind, long p8, long p9) {
    IO_Flags_* fl = (IO_Flags_*)&o->flags;
    if (p2 == 0) {
        o->thread = (IO_Thread_*)fn_800401B0(&lbl_804A807C, 0x318, 0x20, 1);
        fl->threadOwned = 1;
    } else {
        o->thread = (IO_Thread_*)p2;
        fl->threadOwned = 0;
    }
    if (p3 == 0) {
        o->stack = fn_800401B0(&lbl_804A807C, p8, 0x20, 1);
        fl->stackOwned = 1;
    } else {
        o->stack = p3;
        fl->stackOwned = 0;
    }
    long r = fn_802CB860(o->thread, p4, o, (char*)o->stack + p8, p8, kind, (unsigned short)(p9 == 0));
    memset_generic(o->sub, 0, 0x50);
    o->thread->ctx = o->sub;
    if (r != 0) fn_802CBEF0(o->thread);
}

// Stops and frees the worker parts (thread, stack, the object itself when freeSelf > 0). Returns o.
extern "C" IO_Worker_* fn_80024C10(IO_Worker_* o, short freeSelf) {
    if (o != 0) {
        if (o->thread != 0 && o->stack != 0) {
            if (fn_802CB270(o->thread) == 0) OSCancelThread(o->thread);
            if (((IO_Flags_*)&o->flags)->threadOwned) fn_800403C4(&lbl_804A807C, o->thread);
            o->thread = 0;
        }
        if (o->stack != 0) {
            if (((IO_Flags_*)&o->flags)->stackOwned) fn_800403C4(&lbl_804A807C, o->stack);
            o->stack = 0;
        }
        if (freeSelf > 0) fn_800403C4(&lbl_804A807C, o);
    }
    return o;
}

extern "C" long fn_80024CEC(IO_Worker_* o) {
    long out;
    fn_802CBDA0(o->thread, &out);
    return out;
}

extern "C" void fn_80024D18(void* mutex) { fn_802C9720(mutex); }
extern "C" void fn_80024D1C() {}
extern "C" void fn_80024D20(void* mutex) { fn_802C9760(mutex); }
extern "C" void fn_80024D24(void* mutex) { fn_802C9840(mutex); }
extern "C" long fn_80024D28(void* a, long unused, long c) { return fn_802CAE00(a, c); }
extern "C" void fn_80024D30() {}

extern "C" long fn_80024D34() {
    if (lbl_8054DB80 != 0) return 0;
    return fn_802CB260();
}

// Timer init: stamps the current time into the three hi/lo pairs.
extern "C" void fn_80024D50() {
    fn_80024FEC();
    unsigned long long t = OSGetTime();
    unsigned long hi = (unsigned long)(t >> 32);
    unsigned long lo = (unsigned long)t;
    lbl_8054DBA4 = lo;
    lbl_8054DBA0 = hi;
    lbl_8054DB9C = lo;
    lbl_8054DB98 = hi;
    lbl_8054DB94 = lo;
    lbl_8054DB90 = hi;
}

extern "C" void fn_80024D8C() {
    long tmp;
    lbl_8054D0D0 = 1;
    lbl_8054DBB0 = 0.0f;
    lbl_8054D0D4 = 1.0f;
    lbl_8054DB88 = 0;
    lbl_8054D0D8 = 1.0f;
    float r = fn_8002FA0C(&lbl_80423F38, &tmp, 0.0f);
    lbl_8054D0DC = tmp != 0 ? r : 0.04f;
}

// Per-frame counter: on the first enter it resets the timers and updates the elapsed time.
// NONMATCHING: 99.3% order of the two argument moves (mr r3/r4) before fn_802A67C8 (logic verified)
extern "C" void fn_80024DF4() {
    long c = lbl_8054DB88 + 1;
    lbl_8054DB88 = c;
    if ((unsigned long)c > 1) return;
    if (lbl_8054D0D0 != 0) {
        lbl_8054D0D0 = 0;
        unsigned long long now = OSGetTime();
        unsigned long hi = (unsigned long)(now >> 32);
        unsigned long lo = (unsigned long)now;
        lbl_8054DB9C = lo;
        lbl_8054DB98 = hi;
        lbl_8054DB94 = lo;
        lbl_8054DB90 = hi;
        lbl_8054DBB0 = 0.0f;
        lbl_8054DBC0 = 0.016666668f;
        if (lbl_8054DBC4) lbl_8054DBC0 = lbl_8054DBC4;
    }
    lbl_8054DBB8 = lbl_8054DBC0;
    unsigned long long now = OSGetTime();
    unsigned long hi = (unsigned long)(now >> 32);
    unsigned long lo = (unsigned long)now;
    unsigned long long prev = lbl_8054DBA4 | ((unsigned long long)lbl_8054DBA0 << 32);
    lbl_8054DB9C = lo;
    lbl_8054DB98 = hi;
    float t = lbl_8054DBD0 * fn_802A67C8(now - prev);
    lbl_8054DBB0 = 0.0f;
    lbl_8054DBB4 = 0;
    lbl_8054DBA8 = t;
}

// Per-frame counter exit: on the last leave, measures the frame time (seconds, minus the time already
// accounted in lbl_8054DBB0), forces it to lbl_8054DBC4 when set, else clamps it to [0.001, lbl_8054D0DC]
// (max only when non-zero); lbl_8054DBBC = raw frame dt, lbl_8054DBC0 = dt * time scale (lbl_8054D0D4).
// Unless paused (lbl_8054DBC8), the scaled time is added to the game clock (DB90/DB94) and lbl_8054DBAC =
// game clock - start time (DBA0/DBA4), in seconds.
// The hi/lo pairs are 64-bit OSTime globals split into two labels by dtk; the volatile reads keep the
// original load order (hi first) that a 64-bit read produces.
extern "C" void fn_80024EBC() {
    long c = lbl_8054DB88;
    if (c == 0) return;
    c = c - 1;
    lbl_8054DB88 = c;
    if (c != 0) return;
    unsigned long hi = *(volatile unsigned long*)&lbl_8054DB98;
    unsigned long lo = *(volatile unsigned long*)&lbl_8054DB9C;
    unsigned long long prev = lo | ((unsigned long long)hi << 32);
    float t = lbl_8054DBD0 * fn_802A67C8(OSGetTime() - prev);
    double dt = t - lbl_8054DBB0;
    lbl_8054DBB0 = 0.0f;
    if (lbl_8054DBC4) {
        dt = lbl_8054DBC4;
    } else {
        float mn = 0.001f;
        if (dt < mn) dt = mn;
        if (lbl_8054D0DC && (float)dt > lbl_8054D0DC) dt = lbl_8054D0DC;
    }
    lbl_8054DBBC = dt;
    lbl_8054DBC0 = lbl_8054DBBC * lbl_8054D0D4;
    if (lbl_8054DBC8 == 0) {
        unsigned long long d = fn_802A6878(lbl_8054DBC0 / lbl_8054DBD0);
        unsigned long long acc = lbl_8054DB94 | ((unsigned long long)lbl_8054DB90 << 32);
        acc += d;
        lbl_8054DB94 = (unsigned long)acc;
        lbl_8054DB90 = (unsigned long)(acc >> 32);
        lbl_8054DBAC = lbl_8054DBD0 * fn_802A67C8(acc - (lbl_8054DBA4 | ((unsigned long long)lbl_8054DBA0 << 32)));
    }
    lbl_8054DBB8 = 0.0f;
}

// Time base: lbl_8054DBD0 = 1.0 / (bus clock / 4), seconds per tick.
extern "C" void fn_80024FEC() {
    unsigned long bus = *(unsigned long*)0x800000F8;
    double k = 4503599627370496.0;
    unsigned long buf[2];
    buf[0] = 0x43300000;
    buf[1] = bus >> 2;
    double x = *(double*)buf - k;
    lbl_8054DBD0 = 1.0 / x;
}

extern "C" IO_Buf_* fn_80025028(IO_Buf_* o) {
    o->data = 0;
    o->stride = 0;
    o->cap = 0;
    o->count = 0;
    o->allocCap = 0;
    return o;
}

extern "C" void* fn_80025044(void* p, short n) {
    if (p != 0 && n > 0) fn_800403C4(&lbl_804A807C, p);
    return p;
}

// Buffer init: stride and capacity; a dynamic buffer allocates stride * cap (default cap 10 when cap is 0).
extern "C" long fn_80025094(IO_Buf_* o, long stride, long cap, long dyn) {
    o->stride = stride;
    o->cap = cap;
    o->count = 0;
    o->allocCap = 0;
    if (dyn != 0) {
        if (cap != 0) {
            o->allocCap = cap;
            void* d = fn_8001CBD8(&lbl_804A807C, stride * cap);
            o->data = d;
            if (d == 0) return 0;
        } else {
            o->cap = 10;
            o->data = 0;
        }
    } else {
        o->data = 0;
    }
    return 1;
}

extern "C" void fn_80025120(IO_Buf_* o) {
    if (o->data != 0) fn_800403C4(&lbl_804A807C, o->data);
    o->data = 0;
    o->count = 0;
    o->allocCap = 0;
}

extern "C" void fn_80025170(IO_Buf_* o) {
    o->count = 0;
}

// Resizes the data to count elements when the allocated count differs.
extern "C" void fn_8002517C(IO_Buf_* o) {
    unsigned long n = o->count;
    if ((unsigned long)o->allocCap != n) {
        o->data = fn_800404E8(&lbl_804A807C, o->data, n * o->stride);
        o->allocCap = o->count;
    }
}

// Reset: count = 0, free the data and reallocate stride * allocCap.
extern "C" void fn_800251D8(IO_Buf_* o) {
    o->count = 0;
    fn_800403C4(&lbl_804A807C, o->data);
    o->data = fn_8001CBD8(&lbl_804A807C, o->stride * o->allocCap);
}
