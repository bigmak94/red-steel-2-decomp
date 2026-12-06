// Ubisoft Wii system layer: SAV task state machine (end) and the save-buffer context. Packet D0558, 0x8038C54C-0x8038CED0.
// Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

// Task object (vptr at +0x88): same layout as in WII_8038B718.cpp (packet D0557).
struct WII_Task {
    char pad0[0x40];
    char name[0x40];
    unsigned long flags80;
    unsigned char busy;
    void* vptr;
    long a8c, a90;
    long state;
    long prev;
    long s9c;
    long sa0;
};

// Save context (lbl_8054EB04, 0x118 bytes from the engine heap): mutex, timestamp, 4 slots, 8-byte entries at 0x20.
struct WII_Ctx {
    void* mutex;               // 0x00
    unsigned long w4;          // 0x04
    unsigned long long t8;     // 0x08 (OSGetTime)
    char p10[0xc];             // 0x10
    unsigned long w1c;         // 0x1c
    char p20[0xc8];            // 0x20: entries of 8 bytes
    unsigned long we8;         // 0xe8
    unsigned long wec[4];      // 0xec..0xf8
    unsigned long wfc;         // 0xfc
    unsigned long w100;        // 0x100
    unsigned long w104;        // 0x104
    unsigned long w108;        // 0x108
    unsigned long w10c;        // 0x10c
    char p110[8];              // 0x110..0x118
};

// Sleep-thread object (lbl_8054EB00).
struct WII_Thr {
    unsigned long w0;          // 0x0
    unsigned long w4;          // 0x4 (running flag)
    unsigned long long t8;     // 0x8 (OSGetTime)
    char p10[0xfc];            // 0x10
    unsigned long w10c;        // 0x10c
};

struct MEM_Manager_Concrete_WII {
    void RegisterThread();
    void UnregisterThread();
};

extern "C" {
int sscanf(const char*, const char*, ...);
int sprintf(char*, const char*, ...);
char* strcpy(char*, const char*);
void* memset(void*, int, unsigned long);
void STD_strcat__FPcPCc(char*, const char*);
void fn_8038A8A0(void*, long);
void fn_8038AE14(void*);
void fn_8038AE8C(void*);
void fn_8038AF54(void*);
void fn_8038ADF4(void*, long);
unsigned long fn_8038ADE4(void*);
unsigned long fn_8038ADEC(void*);
long fn_8038B43C(void*);
long fn_8038B6D8(void*, long);
void fn_8038B444(void*, long);
void fn_8038B5CC(void*, char*, unsigned long, unsigned long, unsigned long);
unsigned long fn_800256AC(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
void fn_8006D598(const char*, ...);
void fn_80024D20(void*);
void fn_80024D24(void*);
void fn_80024CEC(void*);
void fn_80024C10(void*, long);
void fn_80073E84(long);
void fn_80389658();
void fn_802A5A10(void*);
void fn_803868F8(void*);
void* fn_8001CBD8(void*, unsigned long);
void fn_800403C4(void*, void*);
void fn_8038D258(void*);
void fn_80385F80();
void fn_802D65B0();
void OSSleepThread(void*);
unsigned long long OSGetTime();
void fn_8038C568(WII_Task*, long);
long fn_8038C734(WII_Task*);
void fn_8038CED0(void*);
}
void IO_Update();
void WGL_WaitDrawSync();

extern void* lbl_8054EAFC;                  // manager object
extern void (*lbl_8054EAF8)(void*);         // Magma-side callback (called with a message block)
extern long lbl_8054EA8C;                   // lock counter
extern char ncdMutex[];
extern long lbl_8053EF60[8];                // message block
extern char lbl_80495EC0[];                 // vtable of the task class B
extern unsigned long lbl_804A0ED0[];        // size table
extern char lbl_804A807C[];                 // engine heap
extern char lbl_80446E18[];                 // "slt_%d_%d.sav"
extern char lbl_80446E28[];                 // "slt_xx_%d.sav"
extern unsigned long lbl_80446F48[4];       // slot counts {2,1,1,1}
extern char lbl_80446E38[];                 // "[SAV] LoadFlow: checksum mismatch..."
extern char lbl_80550DE8[3];                 // "%s"
extern char lbl_80550DEC[7];                 // "/share"
extern char lbl_80550DF4[6];                 // "%s/%s"
extern WII_Ctx* lbl_8054EB04;               // save context
extern WII_Thr* lbl_8054EB00;               // sleep-thread object

// 0x8038C54C: 1 when the state is 0x16..0x18
extern "C" long fn_8038C54C(WII_Task* t) {
    return (unsigned long)(t->state - 0x16) <= 2;
}

// 0x8038C568: set the sub-state (keeping the old one), then notify the callback with the message block of the state
extern "C" void fn_8038C568(WII_Task* t, long v) {
    t->s9c = t->sa0;
    t->sa0 = v;
    if (!lbl_8054EAF8) return;
    long go = 1;
    switch (v) {
    case 0x15:
        fn_80024D20(ncdMutex);
        lbl_8054EA8C = lbl_8054EA8C + 1;
        fn_80024D24(ncdMutex);
        fn_80073E84(1);
        lbl_8053EF60[0] = 5;
        lbl_8053EF60[1] = 0;
        break;
    case 0xa:
        lbl_8053EF60[0] = 0xb;
        lbl_8053EF60[1] = 1;
        lbl_8053EF60[2] = 0;
        break;
    case 0x13:
        lbl_8053EF60[0] = 3;
        lbl_8053EF60[1] = 2;
        lbl_8053EF60[2] = 2;
        lbl_8053EF60[3] = 4;
        break;
    case 0x14:
        fn_80024D20(ncdMutex);
        if (lbl_8054EA8C != 0) lbl_8054EA8C = lbl_8054EA8C - 1;
        fn_80024D24(ncdMutex);
        fn_80073E84(0);
        lbl_8053EF60[0] = 4;
        lbl_8053EF60[1] = 0;
        break;
    case 6:
        lbl_8053EF60[0] = 8;
        lbl_8053EF60[1] = 2;
        lbl_8053EF60[2] = 6;
        lbl_8053EF60[3] = 5;
        break;
    case 9:
        go = 0;
        break;
    case 0xc:
        lbl_8053EF60[0] = 9;
        lbl_8053EF60[1] = 1;
        lbl_8053EF60[2] = 0;
        break;
    }
    if (go) lbl_8054EAF8((void*)lbl_8053EF60);
}

// 0x8038C734: the manager state picks the next sub-state (0 = done, 1 = still busy)
extern "C" long fn_8038C734(WII_Task* t) {
    switch (fn_8038B43C(lbl_8054EAFC)) {
    case 4:
        t->prev = t->state;
        t->state = 0x20;
        fn_8038C568(t, 0x14);
        return 0;
    case 3:
        t->prev = t->state;
        t->state = 0x24;
        fn_8038C568(t, 0x15);
        return 0;
    case 5:
    case 2:
        t->prev = t->state;
        t->state = 0x1f;
        fn_8038C568(t, 0x13);
        return 0;
    default:
        return 1;
    }
}

// NONMATCHING: 97.3% register/store order of the vptr (target stores the vptr between prev and state)
// 0x8038C7F8: constructor of task class B
extern "C" void fn_8038C7F8(WII_Task* t) {
    void* vt = lbl_80495EC0;
    long st = 0x26;
    t->prev = st;
    t->state = st;
    t->vptr = vt;
    t->s9c = 0;
    t->sa0 = 0;
}

// 0x8038C820: scalar deleting destructor (no base destructor)
extern "C" void* fn_8038C820(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8038C864: load the slot name (sscanf "slt_%d_%d.sav") and reset the state
extern "C" void fn_8038C864(WII_Task* t, const char* s, long a3) {
    fn_8038A8A0(t, a3);
    strcpy(t->name, s);
    sscanf(t->name, lbl_80446E18, &t->a8c, &t->a90);
    fn_8038AE14(lbl_8054EAFC);
    t->state = 0;
}

// 0x8038C8D0: load the slot name (sscanf "slt_xx_%d.sav"), keep a3 and reset the state
extern "C" void fn_8038C8D0(WII_Task* t, const char* s, long a3, long a4) {
    fn_8038A8A0(t, a4);
    strcpy(t->name, s);
    sscanf(t->name, lbl_80446E28, &t->a90);
    t->a8c = a3;
    fn_8038AE14(lbl_8054EAFC);
    t->state = 0;
}

// 0x8038C940: the SAV task state machine; returns 0 in the terminal states, 1 otherwise
extern "C" long fn_8038C940(WII_Task* t) {
    long s = t->state;
    switch (s) {
    case 0:
        if (fn_8038C734(t) != 0) {
            t->prev = t->state;
            t->state = 1;
        }
        break;
    case 1:
        t->prev = s;
        t->state = 2;
        break;
    case 2:
        t->prev = s;
        t->state = 0x13;
        break;
    case 0x13:
        if (fn_8038ADE4(lbl_8054EAFC) == 0) {
            t->prev = t->state;
            t->state = 0x26;
        } else {
            char buf[0x40];
            unsigned long r29;
            unsigned long al;
            al = (lbl_804A0ED0[t->a90 + 7] + 0x1f) & ~0x1fUL;
            memset(buf, 0, 0x40);
            sprintf(buf, lbl_80550DE8, t);
            if (fn_8038B6D8(lbl_8054EAFC, t->a90) != 0) STD_strcat__FPcPCc(buf, lbl_80550DEC);
            sprintf(buf, lbl_80550DF4, buf, t->name);
            r29 = fn_8038ADEC(lbl_8054EAFC);
            fn_8038B5CC(lbl_8054EAFC, buf, fn_8038ADE4(lbl_8054EAFC), al, r29);
            if (fn_8038C734(t) != 0) {
                unsigned long base = fn_8038ADE4(lbl_8054EAFC);
                unsigned long h = fn_800256AC(base, lbl_804A0ED0[t->a90 + 7] - 4, -1, 0xD971, 0xCE6D, 0x58BF, lbl_804A0ED0[t->a90 + 7]);
                if (h != *(unsigned long*)((char*)fn_8038ADE4(lbl_8054EAFC) + lbl_804A0ED0[t->a90 + 7] - 4)) {
                    fn_8006D598(lbl_80446E38);
                    fn_8038B444(lbl_8054EAFC, 5);
                    fn_8038C734(t);
                } else {
                    t->prev = t->state;
                    t->state = 0x19;
                }
            }
        }
        break;
    case 0x19:
        fn_8038AF54(lbl_8054EAFC);
        fn_8038ADF4(lbl_8054EAFC, 0);
        fn_8038AE8C(lbl_8054EAFC);
        t->prev = t->state;
        t->state = 0x1d;
        fn_8038C568(t, 0xa);
        break;
    case 0x1d:
    case 0x26:
        return 0;
    }
    return 1;
}

// 0x8038CBB0: empty virtual
extern "C" void fn_8038CBB0() {}

// 0x8038CBB4: sub-state transitions on the event value e
extern "C" void fn_8038CBB4(WII_Task* t, long e) {
    switch (t->sa0) {
    case 0xa:
        if (e != 0) return;
        t->prev = t->state;
        t->state = 0x26;
        return;
    case 0x13:
        if (e == 2) {
            t->prev = t->state;
            t->state = 0x26;
        }
        if (e != 4) return;
        t->prev = t->state;
        t->state = 0xd;
        fn_8038C568(t, 6);
        return;
    case 6:
        if (e == 5) {
            t->prev = t->state;
            t->state = 0x26;
        }
        if (e != 6) return;
        t->prev = t->state;
        t->state = 0x1f;
        fn_8038C568(t, 0x13);
        return;
    case 0xc:
        if (e != 0) return;
        t->prev = t->state;
        t->state = 0x26;
        return;
    }
}

// 0x8038CC84: create the save context on the engine heap (0x118 bytes, the mutex and counters zeroed)
extern "C" void fn_8038CC84() {
    WII_Ctx* c = (WII_Ctx*)fn_8001CBD8(lbl_804A807C, 0x118);
    c->mutex = 0;
    c->w4 = 0;
    c->w1c = 0;
    c->we8 = 0;
    c->wfc = 0;
    c->w100 = 0;
    c->w104 = 0;
    c->w10c = 0;
    lbl_8054EB04 = c;
}

// 0x8038CCD8: release the save context (free the entries, unlock, free the block)
extern "C" void fn_8038CCD8() {
    fn_80024CEC(lbl_8054EB04->mutex);
    unsigned long n;
    unsigned long i = 0;
    unsigned long sum = 0;
    for (; i < 4; i++) {
        if (lbl_8054EB04->wec[i] != 0) {
            n = lbl_80446F48[i];
            for (unsigned long j = 0; j < n; j++) {
                fn_803868F8((char*)lbl_8054EB04 + 0x20 + (sum + j) * 8);
            }
        }
        sum += lbl_80446F48[i];
    }
    fn_80024C10(lbl_8054EB04->mutex, 1);
    fn_800403C4(lbl_804A807C, lbl_8054EB04);
    lbl_8054EB04 = 0;
}

// 0x8038CDA0: tail call to the thread body with the save context
extern "C" void fn_8038CDA0() {
    fn_8038CED0(lbl_8054EB04);
}

// 0x8038CDA8: 1 when the sleep-thread object exists
extern "C" long fn_8038CDA8() {
    return lbl_8054EB00 != 0;
}

// 0x8038CDB8: tail call to the release function
extern "C" void fn_8038CDB8() {
    fn_8038CCD8();
}

// 0x8038CDBC: store the new value at +0x108; when it changes to 0, stamp the time at +0x8
extern "C" void fn_8038CDBC(WII_Ctx* c, unsigned long v) {
    if (v != c->w108 && v == 0) c->t8 = OSGetTime();
    c->w108 = v;
}

// NONMATCHING: 97.8% register choice of the heap pointer and GQR temporaries (target uses r3/r4, not r0)
// 0x8038CE0C: sleep-thread body: registers the thread, sets the GX quantize registers, loops while running
extern "C" void fn_8038CE0C(void*) {
    char* hp = lbl_804A807C;
    ((MEM_Manager_Concrete_WII*)hp)->RegisterThread();
    {
        register unsigned long q2 = 4;
        q2 |= 0x00040000;
        asm { mtspr GQR2, q2 }
        register unsigned long q3 = 5;
        q3 |= 0x00050000;
        asm { mtspr GQR3, q3 }
        register unsigned long q4 = 6;
        q4 |= 0x00060000;
        asm { mtspr GQR4, q4 }
        register unsigned long q5 = 7;
        q5 |= 0x00070000;
        asm { mtspr GQR5, q5 }
        register unsigned long q6 = 0x0F070F07;
        asm { mtspr GQR6, q6 }
    }
    WII_Thr* o = lbl_8054EB00;
    o->t8 = OSGetTime();
    while (o->w4 != 0) {
        IO_Update();
        fn_8038D258(o);
        fn_80385F80();
        OSSleepThread((char*)o + 0x110);
    }
    WGL_WaitDrawSync();
    fn_802D65B0();
    o->w10c = 0;
    lbl_8054EB00 = 0;
    {
        MEM_Manager_Concrete_WII* h = (MEM_Manager_Concrete_WII*)lbl_804A807C;
        h->UnregisterThread();
    }
}
