// Script task system (SCR tasks): the task tree and its sibling/ring/top lists, pound timers, the visited-set walk,
// the per-frame task update and the script natives that push/pop task handles on the pointer stacks.
#include "LyN/lyn.h"

struct SCR_tt_Signal_;
struct SCR_tt_ComLinkID_;
struct SCR_tt_ComLink_;
struct SCR;
struct ViD_tt_Stock_;

struct SCR_tt_Task_ {
    unsigned long word0;        // 0x00 key (compared with the find key)
    long id;                    // 0x04 unique id (lbl_8054D168 counter)
    unsigned long stock8;       // 0x08 ViD_tt_Stock_ (0x8C bytes at +8): result word of the event callbacks
    SCR_tt_Task_* stockC;       // 0x0C
    unsigned long stock10;      // 0x10
    char pad014[0x1C - 0x14];
    float f1c;                  // 0x1C
    char pad020[0x44 - 0x20];
    SCR* owner;                 // 0x44
    char pad048[0x94 - 0x48];
    char signal[0x54];          // 0x94 SCR_tt_Signal_
    char comlink[0x8];          // 0xE8 SCR_tt_ComLinkID_
    long navPath;               // 0xF0 (-1 = none)
    SCR_tt_Task_* prevTop;      // 0xF4 top-level list
    SCR_tt_Task_* nextTop;      // 0xF8
    unsigned long flags;        // 0xFC bits: 1 0x2 0x8 0x10 0x20 0x40 0x80 0x100 0x200, state 0x7000
    float f100;                 // 0x100
    float f104;                 // 0x104
    SCR_tt_Task_* parent;       // 0x108
    SCR_tt_Task_* ring;         // 0x10C circular link
    SCR_tt_Task_* firstChild;   // 0x110
    SCR_tt_Task_* lastChild;    // 0x114
    SCR_tt_Task_* nextSib;      // 0x118
    float timer;                // 0x11C
    SCR* creator;               // 0x120
    void* extra;                // 0x124 freed with the task
    char pad128[4];
};

struct SCR {
    char pad000[0x164];
    SCR_tt_Task_* taskHead;     // 0x164
    SCR_tt_Task_* pick;         // 0x168
    unsigned long taskCount;    // 0x16C
    void TaskDestroyOne(SCR_tt_Task_* t);
    void TaskUnlinkParent(SCR_tt_Task_* t);
    void TaskUnlink(SCR_tt_Task_* t);
    void TaskDestroyAll();
    void TaskPickOne();
    void UpdatePound(SCR_tt_Task_* t, float a, float b);
    static void CallEGLTrigger(SCR_tt_Signal_* sig, ViD_tt_Stock_* stock, unsigned long flag);
};

struct MDF {
    void CallCallback(unsigned long id, void* stock);
};

struct COB {
    static void NavPathDel(unsigned short id);
};

extern char lbl_804A807C[0x480];          // engine heap
extern void* lbl_8054DD84;                // universe
extern void* lbl_8054DDF0;                // engine state (the task pointer stack is at +0x20000)
extern void* lbl_8054DE10;                // stack pool A
extern void* lbl_8054DE18;                // stack pool B
extern void** lbl_8054DE1C;               // pointer stack base
extern long lbl_8054DE20;                 // pointer stack byte pointer
extern long lbl_8054DE24;                 // pointer stack count
extern void** lbl_8054DE34;               // visited-set array
extern unsigned long lbl_8054DE38;        // visited-set capacity
extern unsigned long lbl_8054DE3C;        // visited-set count
extern long lbl_8054DE28;                 // result code of the last find
extern long lbl_8054DE2C;                 // task of the last find
extern long lbl_8054DE30;                 // "stop" flag set by the callbacks
extern long lbl_8054D168;                 // task id counter
extern float lbl_8054DBB8;                // frame step (time delta)

extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);
extern "C" long fn_8007E2C0();
extern "C" void fn_8007E434(long v);
extern "C" float fn_8007F238();
extern "C" long fn_800F0E20();
extern "C" float fn_80016250(float v);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);

long SCR_ComLinkIDIsValid(SCR_tt_ComLinkID_* id, unsigned long checkChannel);
SCR_tt_ComLink_* SCR_GetComLinkP(SCR_tt_ComLinkID_* id);
void SCR_ComKillLink(SCR_tt_ComLink_* link);
void SCR_TaskChangeState(SCR_tt_Task_* t);
void SCR_TaskDeleteAllChilds_priv(SCR* s, unsigned long task);

// Pointer stack of the VM: the current entry at lbl_8054DDF0+0x2380C (bit 0 = live, bit 16 = universe pool),
// the next free entry at +0x23810, the pool at +0x23804.
#define SKL_RESOLVE() { char* s_ = (char*)lbl_8054DDF0 + 0x20000; unsigned long v_ = *(unsigned long*)(s_ + 0x380C); if (v_ & 1) { if (v_ & 0x10000) { char* u_ = (char*)lbl_8054DD84; *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = fn_80076DE4(u_, *(char**)(u_ + 0xC) + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); } else { *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2C, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); } } }
#define SKL_TAKE(dst) { SKL_RESOLVE(); (dst) = *(void**)((char*)lbl_8054DDF0 + 0x2380C); *(void**)((char*)lbl_8054DDF0 + 0x2380C) = *(void**)((char*)lbl_8054DDF0 + 0x23810); }
#define SKL_ADVANCE() { SKL_RESOLVE(); *(void**)((char*)lbl_8054DDF0 + 0x2380C) = *(void**)((char*)lbl_8054DDF0 + 0x23810); }

void SCR_InitStack() {
    if (lbl_8054DE10 == 0) lbl_8054DE10 = fn_800400DC(lbl_804A807C, 0x20000, 0x10000000);
    if (lbl_8054DE18 == 0) lbl_8054DE18 = fn_800400DC(lbl_804A807C, 0x20000, 0x10000000);
    if (lbl_8054DE1C == 0) lbl_8054DE1C = (void**)fn_800400DC(lbl_804A807C, 0x4000, 0x10000000);
}

// visited-set walk of a task subtree (cycle detection); returns 0 on a repeat or when a child fails
// NONMATCHING: 94.8% logic follows the asm; register/block layout differs
extern "C" long fn_800F52E8(SCR_tt_Task_* t) {
    if (t == 0) return 0;
    void** arr = lbl_8054DE34;
    unsigned long n = lbl_8054DE3C;
    for (unsigned long i = 0; i < n; i++) {
        if (arr[i] == t) {
            fn_800403C4(lbl_804A807C, arr);
            return 0;
        }
    }
    if (n == lbl_8054DE38) {
        lbl_8054DE38 = lbl_8054DE38 + 1000;
        lbl_8054DE34 = (void**)fn_800404E8(lbl_804A807C, arr, lbl_8054DE38 * 4);
    }
    lbl_8054DE34[n] = t;
    lbl_8054DE3C = n + 1;
    for (SCR_tt_Task_* c = t->firstChild; c; c = c->nextSib) {
        if (!fn_800F52E8(c)) return 0;
    }
    return 1;
}

// NONMATCHING: 98.6% logic follows the asm; register/block layout differs
extern "C" long fn_800F53D0(SCR* s) {
    lbl_8054DE34 = (void**)fn_8001CBD8(lbl_804A807C, 4000);
    lbl_8054DE38 = 1000;
    long r = 1;
    for (SCR_tt_Task_* t = s->taskHead; t; t = t->nextTop) {
        lbl_8054DE3C = 0;
        if (!fn_800F52E8(t)) {
            r = 0;
            break;
        }
    }
    fn_800403C4(lbl_804A807C, lbl_8054DE34);
    return r;
}

// NONMATCHING: 95.0% logic follows the asm; register/block layout differs
void SCR::TaskDestroyOne(SCR_tt_Task_* t) {
    if (SCR_ComLinkIDIsValid((SCR_tt_ComLinkID_*)t->comlink, 1)) {
        SCR_ComKillLink(SCR_GetComLinkP((SCR_tt_ComLinkID_*)t->comlink));
    }
    if (t->navPath != -1) {
        COB::NavPathDel((unsigned short)t->navPath);
    }
    if (t->extra != 0) {
        fn_800403C4(lbl_804A807C, t->extra);
    }
    fn_800403C4(lbl_804A807C, t);
}

void SCR::TaskUnlinkParent(SCR_tt_Task_* t) {
    SCR_tt_Task_* p = t->parent;
    if (p == 0) return;
    SCR_tt_Task_* prev = p->firstChild;
    if (prev == t) {
        p->firstChild = t->nextSib;
        p = t->parent;
        if (p->lastChild == t) p->lastChild = 0;
        return;
    }
    while (prev->nextSib != t) prev = prev->nextSib;
    prev->nextSib = t->nextSib;
    if (prev->nextSib == 0) t->parent->lastChild = prev;
}

// NONMATCHING: 95.3% logic follows the asm; register/block layout differs
void SCR::TaskUnlink(SCR_tt_Task_* t) {
    if (pick == t) pick = 0;
    if (t->prevTop == 0) {
        taskHead = t->nextTop;
        if (taskHead != 0) taskHead->prevTop = 0;
    } else {
        t->prevTop->nextTop = t->nextTop;
        if (t->nextTop != 0) t->nextTop->prevTop = t->prevTop;
    }
    taskCount = taskCount - 1;
    for (SCR_tt_Task_* c = t->firstChild; c != 0; c = c->nextSib) {
        c->parent = 0;
    }
    SCR_tt_Task_* p = t->ring;
    if (p != 0) {
        SCR_tt_Task_* q = p;
        while (q->ring != t) q = q->ring;
        q->ring = p;
    }
    TaskUnlinkParent(t);
}

void SCR::TaskDestroyAll() {
    while (taskHead != 0) {
        SCR_tt_Task_* h = taskHead;
        SCR_tt_Task_* nx = h->nextTop;
        TaskDestroyOne(h);
        taskHead = nx;
    }
    taskCount = 0;
    pick = 0;
}

// NONMATCHING: 91.1% logic follows the asm; register/block layout differs
void SCR::TaskPickOne() {
    SCR_tt_Task_* best = 0;
    for (SCR_tt_Task_* t = taskHead; t != 0; t = t->nextTop) {
        unsigned long f = t->flags;
        if (!(f & 1)) continue;
        if (t->firstChild != 0) continue;
        if (f & 0x40) continue;
        if (!(f & 0x10)) continue;
        if (best != 0 && t->timer >= best->timer) continue;
        SCR_tt_Task_* p = t->parent;
        while (p != 0 && (p->flags & 1) && (p->flags & 0x2000)) p = p->parent;
        if (p == 0) best = t;
    }
    pick = best;
}

// NONMATCHING: 99.7% logic follows the asm; register/block layout differs
void SCR::UpdatePound(SCR_tt_Task_* t, float a, float b) {
    t->timer = t->timer - a + b;
    for (SCR_tt_Task_* c = t->firstChild; c != 0; c = c->nextSib) {
        UpdatePound(c, a, b);
    }
}

// NONMATCHING: 98.3% logic follows the asm; register/block layout differs
long SCR_TaskToNote(SCR_tt_Task_* t) {
    unsigned long f = t->flags;
    if ((f & 2) && (f & 0x1000)) return 0;
    if ((f & 2) || (f & 0x4000)) return 2;
    if ((f & 1) && (f & 0x2000)) return 1;
    return 0;
}

void SCR_TaskChangeState(SCR_tt_Task_* t) {
    if (t == 0) return;
    if (t->flags & 0x40) return;
    unsigned long r31 = 1;
    for (SCR_tt_Task_* c = t->firstChild; c != 0; c = c->nextSib) {
        if (c->flags & 0x8) continue;
        if (c->flags & 0x40) continue;
        unsigned long n;
        SCR_tt_Task_* x;
        unsigned long r27 = SCR_TaskToNote(c);
        c->flags |= 0x8;
        for (x = c->ring; x != 0 && x != c; x = x->ring) {
            if (x->flags & 0x40) continue;
            x->flags |= 0x8;
            n = SCR_TaskToNote(x);
            if (n == 1) r27 = 1;
            if (n == 2 && r27 == 0) r27 = 2;
        }
        if (r27 == 0) {
            r31 = 0;
        } else if (r27 == 2 && r31 != 0) {
            r31 = 2;
        }
    }
    for (SCR_tt_Task_* c = t->firstChild; c != 0; c = c->nextSib) {
        c->flags &= ~0x8UL;
    }
    if (r31 == 0 && !(t->flags & 0x1000)) goto update;
    if (r31 == 1 && !(t->flags & 0x2000)) goto update;
    if (r31 != 2) return;
    if (t->flags & 0x4000) return;
update:
    t->flags &= ~0x7000UL;
    switch (r31) {
    case 0:
        t->flags |= 0x1000;
        break;
    case 1:
        t->flags |= 0x2000;
        break;
    case 2:
        t->flags |= 0x4000;
        break;
    }
    SCR_TaskChangeState(t->parent);
}

void SCR_TaskDeleteAllChilds_priv(SCR* s, unsigned long task) {
    SCR_tt_Task_* t = (SCR_tt_Task_*)task;
    for (SCR_tt_Task_* c = t->firstChild; c != 0; c = c->nextSib) {
        if (!(c->flags & 0x40)) {
            c->flags |= 0x40;
            SCR_TaskDeleteAllChilds_priv(s, (unsigned long)c);
        }
    }
}

extern "C" char* fn_800F5A28(char* pc) {
    long t;
    void* cur;
    SKL_TAKE(cur);
    t = fn_8007E2C0();
    SCR_TaskDeleteAllChilds_priv((SCR*)cur, (unsigned long)t);
    SCR_TaskChangeState((SCR_tt_Task_*)t);
    return pc + 4;
}

// per-frame task update: runs the event callbacks, advances the timers and walks the top-level list
// NONMATCHING: 96.8% logic follows the asm; the t/flag/next locals take other registers and one instruction is missing
extern "C" void fn_800F5B0C(SCR* s) {
    lbl_8054DE30 = 0;
    SCR_tt_Task_* t;
    long r26 = 0;
    // phase 1: fire the signal of every top-level task
    for (t = s->taskHead; t != 0; t = t->nextTop) {
        t->stock8 = 0;
        t->stockC = t;
        t->stock10 = t->word0;
        t->flags |= 0x20;
        SCR::CallEGLTrigger((SCR_tt_Signal_*)t->signal, (ViD_tt_Stock_*)((char*)t + 8), 1);
        t->flags &= ~0x20UL;
        if (lbl_8054DE30 != 0) {
            lbl_8054DE30 = 0;
            return;
        }
        if (t->stock8 == 1) {
            if (t->parent != 0) {
                t->parent->f104 = 0.0f;
                r26 = 1;
            }
            t->flags |= 0x40;
            SCR_TaskDeleteAllChilds_priv(s, (unsigned long)t);
            SCR_TaskChangeState(t->parent);
        }
    }
    // phase 2: timers and state transitions
    SCR_tt_Task_* nxt;
    for (t = s->taskHead; t != 0; t = nxt) {
        t->flags &= ~0x100UL;
        nxt = t->nextTop;
        if (t->flags & 0x80) {
            t->flags &= ~0x80UL;
            t->flags |= 0x40;
            SCR_TaskDeleteAllChilds_priv(s, (unsigned long)t);
            SCR_TaskChangeState(t->parent);
        }
        unsigned long old = t->flags;
        if (old & 0x40) {
            if (s->pick == t) s->pick = 0;
            s->UpdatePound(t, t->f1c, 0.0f);
            s->TaskUnlink(t);
            s->TaskDestroyOne(t);
            t = nxt;
            continue;
        }
        if (t->f100 != 0.0f) {
            t->f104 = t->f104 - lbl_8054DBB8;
            if (t->f104 <= 0.0f) t->flags |= 2;
        }
        if (t->flags & 2) {
            t->flags &= ~2UL;
            t->flags &= ~1UL;
            t->f104 = t->f100;
            t->flags &= ~0x10UL;
            if (s->pick == t) r26 = 1;
            t->stock8 = 1;
            t->stockC = t;
            t->stock10 = t->word0;
            float old1c = t->f1c;
            t->f1c = 0.0f;
            t->owner = s;
            t->flags |= 0x20;
            ((MDF*)s)->CallCallback(0x3EA0000, (char*)t + 8);
            t->flags &= ~0x20UL;
            if (lbl_8054DE30 != 0) {
                lbl_8054DE30 = 0;
                return;
            }
            unsigned long st = t->stock8;
            switch (st) {
            case 0:
                s->UpdatePound(t, old1c, t->f1c);
                if (t->firstChild == 0) {
                    t->flags &= ~0x7000UL;
                    t->flags |= 0x1000;
                }
                if (old & 1) {
                    SCR_TaskChangeState(t->parent);
                } else if (old & 2) {
                    SCR_TaskChangeState(t->parent);
                }
                break;
            case 1:
                t->flags |= 1;
                s->UpdatePound(t, old1c, t->f1c);
                if (t->firstChild == 0) {
                    t->flags &= ~0x7000UL;
                    t->flags |= 0x2000;
                }
                if (!(old & 1)) {
                    SCR_TaskChangeState(t->parent);
                } else if (old & 2) {
                    SCR_TaskChangeState(t->parent);
                }
                break;
            case 2:
                t->flags |= 0x11;
                s->UpdatePound(t, old1c, t->f1c);
                if (t->firstChild == 0) {
                    t->flags &= ~0x7000UL;
                    t->flags |= 0x2000;
                }
                if (!(old & 1)) {
                    SCR_TaskChangeState(t->parent);
                } else if (old & 2) {
                    SCR_TaskChangeState(t->parent);
                }
                break;
            case 3:
                t->f1c = old1c;
                t->f104 = 0.0f;
                t->flags = old;
                if (s->pick == t) r26 = 0;
                break;
            case 4:
                t->flags |= 0x40;
                SCR_TaskDeleteAllChilds_priv(s, (unsigned long)t);
                SCR_TaskChangeState(t->parent);
                break;
            }
        }
    }
    if (s->taskHead == 0) {
        s->pick = 0;
        return;
    }
    if (r26) s->pick = 0;
    if (s->pick != 0 && (s->pick->flags & 0x200)) s->pick = 0;
    if (s->pick != 0 && (s->pick->flags & 0x40)) s->pick = 0;
    SCR_tt_Task_* old = s->pick;
    if (old == 0) {
        s->TaskPickOne();
        old = s->pick;
        if (old == 0) return;
    }
    r26 = 0;
    for (;;) {
        s->pick->flags |= 0x100;
        s->pick->stock8 = 0;
        s->pick->stockC = s->pick;
        s->pick->stock10 = s->pick->word0;
        s->pick->owner = s;
        s->pick->flags |= 0x20;
        ((MDF*)s)->CallCallback(0x3EB0000, (char*)s->pick + 8);
        s->pick->flags &= ~0x20UL;
        if (lbl_8054DE30 != 0) {
            lbl_8054DE30 = 0;
            return;
        }
        if (s->pick->stock8 == 1) {
            s->pick->flags |= 0x40;
            SCR_TaskDeleteAllChilds_priv(s, (unsigned long)s->pick);
            SCR_TaskChangeState(s->pick->parent);
            s->pick = 0;
            return;
        }
        if (old != 0 && s->pick->stock8 == 2) {
            r26 = 1;
            SCR_tt_Task_* sel = 0;
            for (SCR_tt_Task_* q = s->taskHead; q != 0; q = q->nextTop) {
                if (!(q->flags & 0x10)) continue;
                if (q->flags & 0x100) continue;
                if (sel != 0 && !(q->f1c <= sel->f1c)) continue;
                sel = q;
            }
            s->pick = sel;
            if (sel != 0) continue;
            s->pick = old;
            old = 0;
            continue;
        }
        break;
    }
    if (r26 != 0 && s->pick != 0) s->pick->flags |= 0x200;
}

// NONMATCHING: 91.3% logic follows the asm; register/block layout differs
extern "C" void fn_800F6164(void* self, SCR_tt_Task_* t, SCR_tt_Task_* p) {
    if (p == 0) return;
    t->timer = p->timer + t->f1c;
    SCR_TaskChangeState(t->parent);
    t->parent = p;
    SCR_tt_Task_* last = p->lastChild;
    if (last == 0) {
        p->lastChild = t;
        p->firstChild = t;
    } else {
        last->nextSib = t;
        p->lastChild = t;
    }
    SCR_TaskChangeState(p);
}

// find a task matching the stock/signal/key/flags pattern, or create one (returns the task as long, 0 on a stop)
extern "C" long fn_800F67A8(MTH_tt_Vector3* a, MTH_tt_Vector3* b, float eps);

// NONMATCHING: 95.7% logic follows the asm; one instruction short (1472 of 1476 bytes)
extern "C" long fn_800F61E4(SCR* self, SCR_tt_Task_* parent, float f, SCR_tt_Task_* sib, unsigned long key, void* sig, void* stock, unsigned long flags) {
    lbl_8054DE28 = 0;
    lbl_8054DE2C = 0;
    if (self->taskCount >= 0x1F4) {
        lbl_8054DE28 = 2;
        self->TaskDestroyAll();
        return 0;
    }
    if (flags & 0x4) {
        char buf[0x8C];
        memcpy(buf, stock, 0x8C);
        *(unsigned long*)(buf + 0) = 0;
        *(unsigned long*)(buf + 8) = key;
        SCR::CallEGLTrigger((SCR_tt_Signal_*)sig, (ViD_tt_Stock_*)buf, 0);
        if (*(unsigned long*)(buf + 0) == 1) {
            lbl_8054DE28 = 0;
            return 0;
        }
    }
    if (flags & 0xFFFFF000) {
        for (SCR_tt_Task_* t = self->taskHead; t != 0; t = t->nextTop) {
            char* tc = (char*)t;
            char* e = (char*)stock;
            char* sg = (char*)sig;
            if (t->flags & 0x40) continue;
            if (*(unsigned long*)(tc + 0xE4) != *(unsigned long*)(sg + 0x50)) continue;
            if (*(unsigned long*)(tc + 0xE0) != *(unsigned long*)(sg + 0x4C)) continue;
            if (t->word0 != key) continue;
            if (flags & 0x10000) { if (!fn_800F67A8((MTH_tt_Vector3*)(e + 0x50), (MTH_tt_Vector3*)(tc + 0x58), 0.001f)) continue; }
            if (flags & 0x20000) { if (!fn_800F67A8((MTH_tt_Vector3*)(e + 0x5C), (MTH_tt_Vector3*)(tc + 0x64), 0.001f)) continue; }
            if (flags & 0x40000) { if (!fn_800F67A8((MTH_tt_Vector3*)(e + 0x68), (MTH_tt_Vector3*)(tc + 0x70), 0.001f)) continue; }
            if (flags & 0x80000) { if (!fn_800F67A8((MTH_tt_Vector3*)(e + 0x74), (MTH_tt_Vector3*)(tc + 0x7C), 0.001f)) continue; }
            if (flags & 0x100000) { if (!fn_800F67A8((MTH_tt_Vector3*)(e + 0x80), (MTH_tt_Vector3*)(tc + 0x88), 0.001f)) continue; }
            if (flags & 0x200000) { if (*(unsigned long*)(e + 0x28) != *(unsigned long*)(tc + 0x30)) continue; }
            if (flags & 0x400000) { if (*(unsigned long*)(e + 0x2C) != *(unsigned long*)(tc + 0x34)) continue; }
            if (flags & 0x800000) { if (*(unsigned long*)(e + 0x30) != *(unsigned long*)(tc + 0x38)) continue; }
            if (flags & 0x1000000) { if (*(unsigned long*)(e + 0x34) != *(unsigned long*)(tc + 0x3C)) continue; }
            if (flags & 0x2000000) { if (*(unsigned long*)(e + 0x38) != *(unsigned long*)(tc + 0x40)) continue; }
            if (flags & 0x4000000) { if (*(unsigned long*)(e + 0x40) != *(unsigned long*)(tc + 0x48)) continue; }
            if (flags & 0x8000000) { if (*(unsigned long*)(e + 0x44) != *(unsigned long*)(tc + 0x4C)) continue; }
            if (flags & 0x10000000) { if (*(unsigned long*)(e + 0x48) != *(unsigned long*)(tc + 0x50)) continue; }
            if (flags & 0x20000000) { if (*(unsigned long*)(e + 0x4C) != *(unsigned long*)(tc + 0x54)) continue; }
            if (flags & 0x40000000) { if (fn_80016250(*(float*)(e + 0x18) - *(float*)(tc + 0x20)) > 0.001f) continue; }
            if (flags & 0x80000000) { if (fn_80016250(*(float*)(e + 0x1C) - *(float*)(tc + 0x24)) > 0.001f) continue; }
            if (flags & 0x1000) { if (fn_80016250(*(float*)(e + 0x20) - *(float*)(tc + 0x28)) > 0.001f) continue; }
            if (flags & 0x2000) { if (fn_80016250(*(float*)(e + 0x24) - *(float*)(tc + 0x2C)) > 0.001f) continue; }
            if (flags & 0x4000) { if (*(long*)(e + 0xC) != *(long*)(tc + 0x14)) continue; }
            if (flags & 0x8000) { if (*(long*)(e + 0x10) != *(long*)(tc + 0x18)) continue; }
            // a match: already a child of parent, or a cycle (t is an ancestor of parent)
            if (parent == t->parent) {
                t->flags &= ~0x80UL;
                lbl_8054DE2C = (long)t;
                lbl_8054DE28 = -1;
                return 0;
            }
            for (SCR_tt_Task_* a = parent; a != 0; a = a->parent) {
                if (a == t) {
                    lbl_8054DE2C = (long)t;
                    lbl_8054DE28 = 1;
                    return 0;
                }
            }
        }
    }
    // create a new task
    SCR_tt_Task_* nt = (SCR_tt_Task_*)fn_8001CBD8(lbl_804A807C, 0x12C);
    nt->word0 = key;
    memcpy((char*)nt + 0x94, sig, 0x54);
    memcpy((char*)nt + 8, stock, 0x8C);
    memset((char*)nt + 0xE8, 0, 8);
    nt->navPath = -1;
    nt->f1c = 0.0f;
    nt->flags = flags | 0x4002;
    nt->f104 = f;
    nt->f100 = f;
    nt->parent = 0;
    nt->ring = 0;
    nt->firstChild = 0;
    nt->lastChild = 0;
    nt->nextSib = 0;
    nt->id = lbl_8054D168;
    lbl_8054D168 = lbl_8054D168 + 1;
    nt->timer = 0.0f;
    nt->creator = self;
    nt->extra = 0;
    nt->pad128[0] = 0;
    if (sib != 0) {
        nt->ring = sib->ring != 0 ? sib->ring : sib;
        sib->ring = nt;
    }
    if (parent != 0) fn_800F6164(self, nt, parent);
    if (parent == 0) parent = sib;
    if (parent != 0 && parent->prevTop != 0) {
        parent->prevTop->nextTop = nt;
        nt->prevTop = parent->prevTop;
        nt->nextTop = parent;
        parent->prevTop = nt;
    } else {
        SCR_tt_Task_* head = self->taskHead;
        if (head != 0) head->prevTop = nt;
        nt->prevTop = 0;
        nt->nextTop = head;
        self->taskHead = nt;
    }
    self->taskCount = self->taskCount + 1;
    SCR_TaskChangeState(nt->parent);
    return (long)nt;
}

// tolerance test of two 3-vectors: true when every axis of |a - b| is <= eps (paired-single difference)
extern "C" long fn_800F67A8(MTH_tt_Vector3* a, MTH_tt_Vector3* b, float eps) {
    MTH_tt_Vector3 d;
    register MTH_tt_Vector3* _a = a;
    register MTH_tt_Vector3* _b = b;
    register MTH_tt_Vector3* _d = &d;
    asm {
        psq_l f2, 0(_a), 0, 0
        psq_l f0, 0(_b), 0, 0
        ps_sub f2, f2, f0
        psq_l f1, 8(_a), 1, 0
        psq_l f0, 8(_b), 1, 0
        ps_sub f0, f1, f0
        psq_st f2, 0(_d), 0, 0
        psq_st f0, 8(_d), 1, 0
    }
    long r = fn_80016250(d.x) <= eps;
    if (r) r = fn_80016250(d.y) <= eps;
    if (r) r = fn_80016250(d.z) <= eps;
    return r;
}

// NONMATCHING: 99.3% logic follows the asm; the pop locals take other registers
extern "C" char* fn_800F6858(char* pc) {
    void* cur;
    SKL_TAKE(cur);
    SCR* s = (SCR*)cur;
    long a, b, c;
    long r27 = fn_8007E2C0();
    float f31 = fn_8007F238();
    long r25 = fn_800F0E20();
    lbl_8054DE20 = lbl_8054DE20 - 0x54;
    lbl_8054DE24 = lbl_8054DE24 - 1;
    void* r30 = lbl_8054DE1C[lbl_8054DE24];
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    c = fn_8007E2C0();
    long res = fn_800F61E4(s, (SCR_tt_Task_*)c, f31, (SCR_tt_Task_*)b, (unsigned long)a, r30, (void*)r25, (unsigned long)r27);
    fn_8007E434(res);
    fn_800F53D0(s);
    return pc + 4;
}

extern "C" char* fn_800F69A8(char* pc) {
    fn_8007E434(lbl_8054DE28);
    return pc + 4;
}

extern "C" char* fn_800F69DC(char* pc) {
    fn_8007E434(lbl_8054DE2C);
    return pc + 4;
}

extern "C" long fn_800F6A10(void* self, SCR_tt_Task_* t) {
    if (t->flags & 0x1000) return 0;
    return (t->flags & 0x2000) ? 1 : 2;
}

extern "C" char* fn_800F6A3C(char* pc) {
    void* cur;
    SKL_TAKE(cur);
    long v = fn_8007E2C0();
    fn_8007E434(fn_800F6A10(cur, (SCR_tt_Task_*)v));
    return pc + 4;
}

extern "C" char* fn_800F6B18(char* pc) {
    void* cur;
    SKL_TAKE(cur);
    lbl_8054DE30 = 1;
    ((SCR*)cur)->TaskDestroyAll();
    return pc + 4;
}

extern "C" char* fn_800F6BEC(char* pc) {
    long v = fn_8007E2C0();
    SKL_ADVANCE();
    fn_8007E434(((long*)v)[1]);
    return pc + 4;
}

extern "C" char* fn_800F6CC0(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    SKL_ADVANCE();
    ((SCR_tt_Task_*)b)->navPath = a;
    return pc + 4;
}
