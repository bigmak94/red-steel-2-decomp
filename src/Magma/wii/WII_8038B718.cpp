// Ubisoft Wii system layer: SAV/NAND task objects and their state machine (packet D0557, 0x8038B718-0x8038C54C).
// Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

// Task object (vptr at +0x88). Offsets from the code: name +0x40, flags +0x80, busy +0x84, vptr +0x88,
// sscanf results +0x8c/+0x90, state +0x94, previous state +0x98, +0x9c/+0xa0 = sub-state pair.
struct WII_TaskHeader {
    char path[0x40];                  // 0x0 (printed with %s as the directory)
    char name[0x40];
    unsigned long flags80;
    unsigned char busy;
};

// Dispatch uses the vtable after the common task header. Initializers write it directly.
struct WII_TaskInterface : WII_TaskHeader {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void* slot5() = 0;
};

struct WII_Task : WII_TaskHeader {
    void* vptr;
    long a8c, a90;
    long state;
    long prev;
    long s9c;
    long sa0;
};
// Manager object (lbl_8054EAFC): current task at +0x94.
struct WII_Mgr {
    char pad0[0x94];
    WII_Task* cur;
};

extern "C" {
int sscanf(const char*, const char*, ...);
int sprintf(char*, const char*, ...);
char* strcpy(char*, const char*);
void* memset(void*, int, unsigned long);
void fn_8038A8A0(void*, long);
void fn_8038AE14(void*);
void fn_8038AE04(void*, long);
void fn_8038AE8C(void*);
void fn_8038AFF8(void*, long, long, long);
void fn_8038B614(void*, char*);
long fn_8038ADE4(void*);
long fn_8038ADFC(void*);
long fn_8038B02C(void*);
void fn_8038B548(void*, char*, long, long, long);
long fn_8038B43C(void*);
long fn_8038B4E8(void*);
void fn_8038B594(void*);
long fn_8038B710(void*);
void fn_8038B708(void*, long);
void fn_8038B748(void*, long);
void fn_8038D710(long, long);
long fn_8038D920(long);
void fn_80389658();
void fn_80073E84(long);
void fn_80024D20(void*);
void fn_80024D24(void*);
void fn_802A5A10(void*);
void fn_8038B750(WII_Task*, long);
void fn_8038BD94(WII_Task*, long);
long fn_8038B060(void*);
long fn_8038B700(void*);
unsigned long fn_8038AE0C(void*);
void fn_8038AED4(void*, long*, long);
long fn_8038ADEC(void*);
long fn_800256AC(long, long, long, long, long, long);
long fn_8038B6D8(void*, long);
long fn_8038B024(void*);
void fn_8038ADF4(void*, long);
void fn_8038B058(void*, long);
}
char* STD_strcat(char*, const char*);
extern void* lbl_8054EAFC;                  // manager object
extern void (*lbl_8054EAF8)(void*);         // Magma-side callback (called with a message block)
extern long lbl_8054EA8C;                   // lock counter
extern unsigned char ncdMutex[0x18];
extern char lbl_80495DDC[];                 // vtable of the task class A
extern char lbl_80495E9C[];                 // vtable of the task class B
extern char lbl_80446D98[];                 // format strings: "slt_%d_%d.sav" at 0, "slt_xx_%d.sav" at 0x34
extern char lbl_80446DA8[];
extern char lbl_80446DE8[];
extern char lbl_80446DF8[];
extern long lbl_8053EEA0[8];                // message block
extern long lbl_8053EF00[8];                // message block
extern char lbl_8053EEC0[];                 // 0x40-byte text buffer
extern char lbl_8053EF20[];                 // 0x40-byte text buffer (class B)
extern unsigned long lbl_804A0ED0[];        // size table
extern char lbl_804A8028[];

// 0x8038B718: calls the virtual slot 0x1c of the current task (tail call)
extern "C" void* fn_8038B718(WII_Mgr* m) {
    WII_TaskInterface* task = (WII_TaskInterface*)m->cur;
    if (!task) return task;
    return task->slot5();
}

// 0x8038B738: set the current task
extern "C" void fn_8038B738(WII_Mgr* m, WII_Task* t);   // defined after fn_8038C00C (called, not inlined)

// 0x8038B750: set the sub-state, then notify through the callback with the message block of the state
extern "C" void fn_8038B750(WII_Task* t, long v) {
    t->s9c = t->sa0;
    t->sa0 = v;
    fn_8038B748(lbl_8054EAFC, 0);
    if (lbl_8054EAF8) {
        switch (t->sa0) {
        case 0x15:
            fn_80024D20(ncdMutex);
            lbl_8054EA8C = lbl_8054EA8C + 1;
            fn_80024D24(ncdMutex);
            fn_80073E84(1);
            lbl_8053EEA0[0] = 5;
            lbl_8053EEA0[1] = 0;
            break;
        case 0x14:
            fn_80389658();
            fn_80073E84(0);
            lbl_8053EEA0[0] = 4;
            lbl_8053EEA0[1] = 0;
            break;
        case 6:
            lbl_8053EEA0[0] = 8;
            lbl_8053EEA0[1] = 2;
            lbl_8053EEA0[2] = 5;
            lbl_8053EEA0[3] = 6;
            break;
        case 0xc:
            lbl_8053EEA0[0] = 9;
            lbl_8053EEA0[1] = 1;
            lbl_8053EEA0[2] = 0;
            break;
        }
        lbl_8054EAF8(lbl_8053EEA0);
    }
}

// 0x8038B890: constructor of task class A
extern "C" void fn_8038B890(WII_Task* t) {
    t->vptr = lbl_80495DDC;
    t->prev = 0x26;
    t->state = 0x26;
    t->s9c = 0;
    t->sa0 = 0;
}

// 0x8038B8B8: scalar deleting destructor (no base destructor)
extern "C" void* fn_8038B8B8(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8038B8FC: load the slot name (sscanf "slt_%d_%d.sav") and reset the state
extern "C" void fn_8038B8FC(WII_Task* t, const char* s, long a3) {
    fn_8038A8A0(t, a3);
    if (t->flags80) sscanf(s, lbl_80446D98, &t->a8c, &t->a90);
    t->state = 0;
}

// 0x8038B960: load the slot name (sscanf "slt_xx_%d.sav")
extern "C" void fn_8038B960(WII_Task* t, const char* s, long a3, long a4) {
    fn_8038A8A0(t, a4);
    if (t->flags80) sscanf(s, lbl_80446DA8, &t->a90);
    t->a8c = a3;
    t->state = 0;
}

// 0x8038B9C8: the task state machine (virtual slot 0x10); returns 0 when the task is finished
// NONMATCHING: 98.1% register allocation of the table base (r29/r30) and the tail merge of the "return 0" paths differ
extern "C" long fn_8038B9C8(WII_Task* t) {
    unsigned long s = t->state;
    char* fmt = lbl_80446D98;
    switch (s) {
    case 0:
        t->prev = s;
        t->state = 1;
        break;
    case 1:
        t->prev = s;
        t->state = 2;
        break;
    case 2:
        fn_8038B750(t, 6);
        break;
    case 0x1a:
        fn_80024D20(ncdMutex);
        lbl_8054EA8C = lbl_8054EA8C + 1;
        fn_80024D24(ncdMutex);
        fn_80073E84(1);
        if (t->flags80 != 0) {
            fn_8038AFF8(lbl_8054EAFC, t->a8c, t->a90, 0);
            t->busy = 1;
            memset(lbl_8053EEC0, 0, 0x40);
            sprintf(lbl_8053EEC0, fmt + 0x20, t, t->a8c, t->a90);
            fn_8038B614(lbl_8054EAFC, lbl_8053EEC0);
            long r5 = fn_8038ADE4(lbl_8054EAFC);
            unsigned long sz = lbl_804A0ED0[t->a90 + 7];
            fn_8038B548(lbl_8054EAFC, lbl_8053EEC0, r5, (sz + 0x1f) & ~0x1fUL, 0);
            if (fn_8038B43C(lbl_8054EAFC) == 3) {
                t->prev = t->state;
                t->state = 0x24;
                fn_8038B750(t, 0x15);
            } else {
                fn_8038B748(lbl_8054EAFC, 1);
                t->prev = t->state;
                t->state = 0x17;
            }
        } else {
            memset(lbl_8053EEC0, 0, 0x40);
            sprintf(lbl_8053EEC0, fmt + 0x34, t, (char*)lbl_804A8028 + 4, t->name);
            fn_8038B614(lbl_8054EAFC, lbl_8053EEC0);
            t->prev = t->state;
            t->state = 0x1d;
        }
        break;
    case 0x17:
        if (fn_8038B4E8(lbl_8054EAFC) != 0) {
            if (t->busy != 0) {
                memset(lbl_8053EEC0, 0, 0x40);
                sprintf(lbl_8053EEC0, fmt + 0x40, t);
                {
                    long r30 = fn_8038ADFC(lbl_8054EAFC);
                    long r5 = fn_8038B02C(lbl_8054EAFC);
                    fn_8038B548(lbl_8054EAFC, lbl_8053EEC0, r5, 0xe0, r30);
                }
                t->busy = 0;
            } else {
                t->prev = t->state;
                t->state = 0x18;
            }
        } else {
            fn_8038B594(lbl_8054EAFC);
            if (fn_8038B43C(lbl_8054EAFC) == 3) {
                t->prev = t->state;
                t->state = 0x24;
                fn_8038B750(t, 0x15);
            }
        }
        break;
    case 0x18:
        t->prev = s;
        t->state = 0x1d;
        break;
    case 0x1d:
        fn_80389658();
        fn_80073E84(0);
        fn_8038AE04(lbl_8054EAFC, 0);
        if (fn_8038B43C(lbl_8054EAFC) == 3) {
            t->prev = t->state;
            t->state = 0x24;
            fn_8038B750(t, 0x15);
            break;
        }
        fn_8038AE8C(lbl_8054EAFC);
        fn_8038B750(t, 0xc);
        return 0;
    case 0x26:
        return 0;
    case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
    case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22:
    case 25: case 27: case 28:
    case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37:
    default:
        break;
    }
    return 1;
}

// 0x8038BCF8: empty virtual
extern "C" void fn_8038BCF8() {}

// 0x8038BCFC: sub-state transition on the event code e
extern "C" void fn_8038BCFC(WII_Task* t, long e) {
    switch (t->sa0) {
    case 6:
        if (e == 5) {
            t->prev = t->state;
            t->state = 0x1a;
        }
        if (e == 6) {
            t->prev = t->state;
            t->state = 0x26;
        }
        break;
    case 0xc:
        if (e == 0) {
            t->prev = t->state;
            t->state = 0x26;
        }
        break;
    }
}

// 0x8038BD64: 1 for states 0x17, 0x18, 0x1a (bits 0, 1, 3 of state-0x17), else 0
extern "C" long fn_8038BD64(WII_Task* t) {
    long r = 0;
    unsigned long s = t->state - 0x17;
    if (s <= 3) {
        if (((1UL << s) & 0xb) != 0) r = 1;
    }
    return r;
}

// 0x8038BD94: sub-state transition (like fn_8038B750, other message block and states)
extern "C" void fn_8038BD94(WII_Task* t, long v) {
    t->s9c = t->sa0;
    t->sa0 = v;
    fn_8038B748(lbl_8054EAFC, 0);
    if (lbl_8054EAF8) {
        switch (t->sa0) {
        case 0x15:
            fn_80024D20(ncdMutex);
            lbl_8054EA8C = lbl_8054EA8C + 1;
            fn_80024D24(ncdMutex);
            fn_80073E84(1);
            lbl_8053EF00[0] = 5;
            lbl_8053EF00[1] = 0;
            break;
        case 0x14:
            fn_80389658();
            fn_80073E84(0);
            lbl_8053EF00[0] = 4;
            lbl_8053EF00[1] = 0;
            break;
        case 0xb:
            lbl_8053EF00[0] = 0xa;
            lbl_8053EF00[1] = 1;
            lbl_8053EF00[2] = 0;
            break;
        case 0x8:
            lbl_8053EF00[0] = 0xc;
            lbl_8053EF00[1] = 0;
            break;
        }
        lbl_8054EAF8(lbl_8053EF00);
    }
}

// 0x8038BEC4: constructor of task class B
extern "C" void fn_8038BEC4(WII_Task* t) {
    t->vptr = lbl_80495E9C;
    t->prev = 0x26;
    t->state = 0x26;
    t->s9c = 0;
    t->sa0 = 0;
}

// 0x8038BEEC: scalar deleting destructor of class B
extern "C" void* fn_8038BEEC(void* self, short del) {
    if (self) {
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x8038BF30: copy the name, sscanf "slt_%d_%d.sav", reset the state
extern "C" void fn_8038BF30(WII_Task* t, const char* s, long a3) {
    fn_8038A8A0(t, a3);
    strcpy(t->name, s);
    sscanf(t->name, lbl_80446DE8, &t->a8c, &t->a90);
    fn_8038AE14(lbl_8054EAFC);
    t->state = 0;
}

// 0x8038BF9C: copy the name, sscanf "slt_xx_%d.sav", reset the state
extern "C" void fn_8038BF9C(WII_Task* t, const char* s, long a3, long a4) {
    fn_8038A8A0(t, a4);
    strcpy(t->name, s);
    sscanf(t->name, lbl_80446DF8, &t->a90);
    t->a8c = a3;
    fn_8038AE14(lbl_8054EAFC);
    t->state = 0;
}

// 0x8038C00C: second task state machine (virtual slot 0x10 of class B); returns 0 when finished
// NONMATCHING: 99.5% register allocation of the ncdMutex/buffer bases (r29/r30) and of the 0x16 locals (r28/r29); logic verified
extern "C" long fn_8038C00C(WII_Task* t) {
    unsigned long s = t->state;
    switch (s) {
    case 0:
        t->prev = s;
        t->state = 1;
        break;
    case 1:
        t->prev = s;
        t->state = 2;
        break;
    case 2:
        if (fn_8038B060(lbl_8054EAFC) != 0) {
            if (fn_8038B700(lbl_8054EAFC) == 0 || fn_8038B710(lbl_8054EAFC) == 0) {
                fn_80024D20(ncdMutex);
                lbl_8054EA8C = lbl_8054EA8C + 1;
                fn_80024D24(ncdMutex);
                fn_80073E84(1);
            }
            t->prev = t->state;
            t->state = 0x18;
        } else {
            t->prev = t->state;
            t->state = 0x15;
        }
        break;
    case 0x15:
        if (fn_8038ADE4(lbl_8054EAFC) == 0) {
            t->prev = t->state;
            t->state = 0x26;
            break;
        }
        fn_8038B748(lbl_8054EAFC, 1);
        if (fn_8038B700(lbl_8054EAFC) == 0 || fn_8038B710(lbl_8054EAFC) == 0) {
            fn_80024D20(ncdMutex);
            lbl_8054EA8C = lbl_8054EA8C + 1;
            fn_80024D24(ncdMutex);
            fn_80073E84(1);
        }
        t->prev = t->state;
        t->state = 0x16;
        if (fn_8038B700(lbl_8054EAFC) != 0) {
            if (fn_8038B710(lbl_8054EAFC) == 0) fn_8038BD94(t, 8);
        } else {
            if (fn_8038AE0C(lbl_8054EAFC) > 0x100000UL) fn_8038BD94(t, 8);
        }
        fn_8038B738((WII_Mgr*)lbl_8054EAFC, t);
        break;
    case 0x16: {
        if (t->sa0 == 8) fn_8038B708(lbl_8054EAFC, 1);
        memset(lbl_8053EF20, 0, 0x40);
        sprintf(lbl_8053EF20, "%s", (char*)t);
        if (fn_8038B6D8(lbl_8054EAFC, t->a90) != 0) STD_strcat(lbl_8053EF20, "/share");
        sprintf(lbl_8053EF20, "%s/%s", lbl_8053EF20, t->name);
        unsigned long r28 = fn_8038AE0C(lbl_8054EAFC);
        long x = -1;
        x = fn_800256AC(fn_8038ADE4(lbl_8054EAFC), r28, -1, 0xD971, 0xCE6D, 0x58BF);
        fn_8038AED4(lbl_8054EAFC, &x, 4);
        r28 = (fn_8038AE0C(lbl_8054EAFC) + 0x1f) & ~0x1fUL;
        long r29 = fn_8038ADEC(lbl_8054EAFC);
        long r5 = fn_8038ADE4(lbl_8054EAFC);
        fn_8038B548(lbl_8054EAFC, lbl_8053EF20, r5, r28, r29);
        t->busy = 1;
        if (fn_8038B43C(lbl_8054EAFC) == 3) {
            t->prev = t->state;
            t->state = 0x24;
            fn_8038BD94(t, 0x15);
        } else {
            t->prev = t->state;
            t->state = 0x17;
        }
        break;
    }
    case 0x17:
        if (fn_8038B4E8(lbl_8054EAFC) != 0) {
            if (t->busy != 0) {
                if (fn_8038B024(lbl_8054EAFC) != 0) fn_8038AFF8(lbl_8054EAFC, t->a8c, t->a90, 1);
                memset(lbl_8053EF20, 0, 0x40);
                sprintf(lbl_8053EF20, "%s/index.dat", (char*)t);
                long r30 = fn_8038ADFC(lbl_8054EAFC);
                long r5 = fn_8038B02C(lbl_8054EAFC);
                fn_8038B548(lbl_8054EAFC, lbl_8053EF20, r5, 0xe0, r30);
                t->busy = 0;
            } else {
                t->prev = t->state;
                t->state = 0x18;
            }
        } else {
            fn_8038B594(lbl_8054EAFC);
            if (fn_8038B43C(lbl_8054EAFC) == 3) {
                t->prev = t->state;
                t->state = 0x24;
                fn_8038BD94(t, 0x15);
            }
        }
        break;
    case 0x18:
        fn_8038ADF4(lbl_8054EAFC, 0);
        fn_8038AE04(lbl_8054EAFC, 0);
        fn_8038B058(lbl_8054EAFC, 0);
        fn_8038AE8C(lbl_8054EAFC);
        if (fn_8038B43C(lbl_8054EAFC) == 3) {
            t->prev = t->state;
            t->state = 0x24;
            fn_8038BD94(t, 0x15);
        } else {
            t->prev = t->state;
            t->state = 0x1d;
            if (fn_8038B700(lbl_8054EAFC) == 0) {
                fn_80389658();
                fn_80073E84(0);
                fn_8038BD94(t, 0xb);
            }
        }
        break;
    case 0x1d:
    case 0x26:
        return 0;
    default:
        break;
    }
    return 1;
}

extern "C" void fn_8038B738(WII_Mgr* m, WII_Task* t) { m->cur = t; }

// 0x8038C4C4: empty virtual
extern "C" void fn_8038C4C4() {}

// 0x8038C4C8: sub-state 0x0b -> 0x26 on event 0
extern "C" void fn_8038C4C8(WII_Task* t, long e) {
    if (t->sa0 != 0xb) return;
    if (e != 0) return;
    t->prev = t->state;
    t->state = 0x26;
}

// 0x8038C4F0: when the manager reports busy, drop the state and reset the sub-state
extern "C" void fn_8038C4F0(WII_Task* t) {
    if (fn_8038B710(lbl_8054EAFC)) {
        fn_80389658();
        fn_80073E84(0);
        fn_8038BD94(t, 0xb);
        fn_8038B708(lbl_8054EAFC, 0);
    }
}

// 0x8038B740 / 0x8038B748: tail calls to the state helpers (the object argument is ignored). Defined here, after
// their callers, so the callers keep the out-of-line call (CodeWarrior inlines a function defined earlier).
extern "C" long fn_8038B740() { return fn_8038D920(1); }
extern "C" void fn_8038B748(void* m, long v) { fn_8038D710(1, v); }
