// TIME module: DVD/OS alarm setup, timed-callback queue (node list at lbl_8054DCF0), OSTime calendar readers.
#include "LyN/lyn.h"

struct TIM_Node;
struct TIM_Ctl { char pad[0x2c]; TIM_Node* node; };                 // callback argument: node at +0x2c
typedef void (*TIM_Cb)(long, TIM_Ctl*);
struct TIM_Node {                                                     // queue node (also the owner object)
    long count;                 // 0x00
    unsigned long size;         // 0x04
    unsigned long unk08;        // 0x08
    TIM_Node* owner0c;          // 0x0c
    long a10;                   // 0x10
    TIM_Cb cb14;                // 0x14
    TIM_Ctl* ctl18;             // 0x18
    TIM_Node* a1c;              // 0x1c
    char pad20[0x10];           // 0x20
    TIM_Node* sub30;            // 0x30
    char pad34[4];              // 0x34
    unsigned long v38;          // 0x38
    char pad3c[0x0c];           // 0x3c
    unsigned long u48;          // 0x48
    unsigned long u4c;          // 0x4c
    char pad50[4];              // 0x50
    unsigned long v54;          // 0x54
    TIM_Node* link58;           // 0x58
};
struct TIM_Heap { char pad[0x24]; unsigned long flags; };
struct TIMPair { long a; long b; };

extern "C" void DVDInit(void);
extern "C" void OSCreateAlarm(void* alarm);
extern "C" unsigned long long OSGetTime(void);
extern "C" unsigned long OSDisableInterrupts(void);
extern "C" void OSRestoreInterrupts(unsigned long level);
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" long fn_8003D820(long);
extern "C" long DVDGetCommandBlockStatus(void* p);
extern "C" void fn_802CC7B0(unsigned long long t, void* out);
extern "C" TIM_Heap* fn_80007368(void* mgr);
extern "C" void* fn_800400DC(void* mgr, unsigned long size, unsigned long flags);
extern "C" TIM_Node* fn_8003D3BC(TIM_Node* src);
extern "C" void fn_8003D370(TIM_Node* n);
extern "C" void fn_8003D04C(TIM_Node* n);
extern "C" void fn_8003D088(TIM_Node* own, unsigned long n, unsigned long size, void* cb);
extern "C" void fn_8003D0F0(TIM_Node* n, long a, long b, unsigned long c, void* cb);
extern "C" void fn_8003D4C0(void* own, void* a, void* b);
extern "C" void fn_8003D8F0(long a, TIM_Ctl* ctl);
extern "C" void fn_8003DA24(TIM_Node* t);
extern "C" TIMPair fn_8003DCE8(TIM_Node* t);
extern "C" TIMPair fn_8003DD08(TIM_Node* t, TIMPair* p, unsigned long mode);

extern long lbl_8054DCE0;
extern long lbl_8054DCE8;
extern TIM_Node* lbl_8054DCF0;
extern char lbl_804A7F40[];
extern char lbl_804A807C[];

// Entry point: returns 0 through fn_8003D820 (tail call).
extern "C" long fn_8003D8B0(void) {
    return fn_8003D820(0);
}

extern "C" void fn_8003D8B8(void) {
    DVDInit();
    lbl_8054DCE8 = 1;
    OSCreateAlarm(lbl_804A7F40);
}

extern "C" void fn_8003D8EC(void) {
}

// Timer callback: fires the node's callback once it has elapsed, or reschedules the node's next interval.
extern "C" void fn_8003D8F0(long a, TIM_Ctl* ctl) {
    TIM_Node* t = ctl->node;
    if (t->count <= 0 || a < 0) {
        t->a1c->link58 = 0;
        t->a1c = 0;
        t->cb14(a, t->ctl18);
        fn_8003DA24(t);
    } else {
        fn_8003D4C0(t->owner0c, t, &t->a10);
        if (t->count > 0) {
            unsigned long n = (unsigned long)(t->count + 0x2000) & ~31UL;
            if (n > t->owner0c->v54) {
                n = t->owner0c->v54;
            }
            unsigned long v = t->owner0c->v38;
            unsigned long sz;
            if (v > n) {
                sz = (v - n + 3) & ~3UL;
            } else {
                sz = 0;
                n = (v + 0x1f) & ~31UL;
            }
            unsigned long m = t->owner0c->u4c & ~3UL;
            t->size = (sz < m) ? sz : m;
            t->owner0c->sub30 = t;
            fn_8003D088(t->owner0c, n, t->size, (void*)fn_8003D8F0);
        } else {
            t->a1c->link58 = 0;
            t->a1c = 0;
            t->cb14(a, t->ctl18);
            fn_8003DA24(t);
        }
    }
}

// Pushes a node onto the list at lbl_8054DCF0 (interrupts off).
extern "C" void fn_8003DA24(TIM_Node* t) {
    unsigned long level = OSDisableInterrupts();
    t->a1c = lbl_8054DCF0;
    lbl_8054DCF0 = t;
    OSRestoreInterrupts(level);
}

// Creates a timed node for owner r3 (callback r7, arg r8). Returns 1 on success, 0 if no owner.
// The 64-bit position `p` is passed BY VALUE (callers pass an i64_; the callee gets the address of a copy).
// NONMATCHING: 99.7% only the order of the argument-register copies in the prologue (mr r29,r7 first); registers identical
extern "C" long fn_8003DA60(TIM_Node* a, const TIMPair p, unsigned long flags, long count, TIM_Cb cb, TIM_Ctl* ctl) {
    if (count == 0) {
        return 1;
    }
    TIM_Node* owner = fn_8003D3BC(a);
    if (owner == 0) {
        return 0;
    }
    TIMPair pair = p;
    fn_8003DD08(owner, &pair, 1);
    if ((flags & 31) == 0 && ((unsigned long)count & 31) == 0 && (owner->u4c & 3) == 0 &&
        (unsigned long)count > owner->v54) {
        TIM_Heap* h = fn_80007368(lbl_804A807C);
        TIM_Node* node = (TIM_Node*)fn_800400DC(lbl_804A807C, 0x20, h->flags);
        memset(node, 0, 0x20);
        node->count = 0;
        node->unk08 = 0;
        node->owner0c = owner;
        node->a10 = flags;
        node->cb14 = (TIM_Cb)cb;
        node->ctl18 = ctl;
        node->a1c = a;
        node->a1c->link58 = node;
        owner->sub30 = node;
        fn_8003D0F0(owner, flags, count, owner->u4c, (void*)fn_8003D8F0);
    } else {
        long B = flags;
        long A = count;
        if (owner->u48 != 0) {
            fn_8003D4C0(owner, &A, &B);
        }
        if (A <= 0) {
            fn_8003D370(owner);
            cb(count, ctl);
            return 1;
        }
        unsigned long sz;
        unsigned long n = ((unsigned long)(A + 0x2000)) & ~31UL;
        if (n > owner->v54) {
            n = owner->v54;
        }
        unsigned long v = owner->v38;
        if (v > n) {
            sz = (v - n + 3) & ~3UL;
        } else {
            sz = 0;
            n = (v + 0x1f) & ~31UL;
        }
        TIM_Heap* h = fn_80007368(lbl_804A807C);
        TIM_Node* node = (TIM_Node*)fn_800400DC(lbl_804A807C, 0x20, h->flags);
        node->count = A;
        node->unk08 = 0;
        node->owner0c = owner;
        node->a10 = B;
        node->cb14 = cb;
        node->ctl18 = ctl;
        unsigned long m = owner->u4c & ~3UL;
        unsigned long s = (sz < m) ? sz : m;
        node->size = s;
        node->a1c = a;
        node->a1c->link58 = node;
        owner->sub30 = node;
        fn_8003D088(owner, n, s, (void*)fn_8003D8F0);
    }
    return 1;
}

extern "C" void fn_8003DCA8(TIM_Node* t) {
    while (DVDGetCommandBlockStatus(&t->size)) {
    }
}

extern "C" long fn_8003DCE0(void) {
    return 0;
}

// Returns {0, n->v4c}; the asm stores the pair on the stack and returns it in r3:r4.
extern "C" TIMPair fn_8003DCE8(TIM_Node* t) {
    TIMPair r;
    r.a = 0;
    r.b = t->u4c;
    return r;
}

extern "C" TIMPair fn_8003DD08(TIM_Node* t, TIMPair* p, unsigned long mode) {
    switch (mode) {
    case 1:
        if ((unsigned long)p->b == t->u4c) {
            return *p;
        }
        t->u4c = p->b;
        break;
    case 2:
        t->u4c = t->v38 - p->b;
        break;
    case 4:
        t->u4c = t->u4c + p->b;
        break;
    }
    fn_8003D04C(t);
    return fn_8003DCE8(t);
}

extern "C" TIMPair fn_8003DDA4(TIM_Node* t) {
    TIMPair r;
    r.a = 0;
    r.b = t->v38;
    return r;
}

extern "C" long fn_8003DDC4(void) {
    return 0;
}

extern "C" long fn_8003DDCC(void) {
    return 0;
}

extern "C" void fn_8003DDD4(void) {
}

extern "C" long fn_8003DDD8(void) {
    return 0;
}

extern "C" long fn_8003DDE0(long v) {
    long old = lbl_8054DCE0;
    lbl_8054DCE0 = v;
    return old;
}

extern "C" long fn_8003DDF0(void) {
    unsigned long buf[10];
    fn_802CC7B0(OSGetTime(), buf);
    return (unsigned char)buf[0];
}

extern "C" long fn_8003DE20(void) {
    unsigned long buf[10];
    fn_802CC7B0(OSGetTime(), buf);
    return (unsigned char)buf[1];
}

extern "C" long fn_8003DE50(void) {
    unsigned long buf[10];
    fn_802CC7B0(OSGetTime(), buf);
    return (unsigned char)buf[2];
}

extern "C" long fn_8003DE80(void) {
    unsigned long buf[10];
    fn_802CC7B0(OSGetTime(), buf);
    return (unsigned char)buf[3];
}

extern "C" long fn_8003DEB0(void) {
    unsigned long buf[10];
    fn_802CC7B0(OSGetTime(), buf);
    return (unsigned char)buf[4];
}

extern "C" long fn_8003DEE0(void) {
    unsigned long buf[10];
    fn_802CC7B0(OSGetTime(), buf);
    return (unsigned short)buf[5];
}
