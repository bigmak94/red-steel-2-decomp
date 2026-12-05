// Script API: TXG (text groups). Pilot: only some functions done.
#include "LyN/lyn.h"

struct TXG_Group { char pad[8]; long lineCount; };
extern "C" TXG_Group* fn_800FE94C(long id);
extern "C" void* fn_800CC538(long n);                          // VM temp record (8 bytes): pops a slot of n bytes
extern "C" long fn_8007E2C0();                                 // VM pop (long)
extern "C" void* fn_8007E2EC();                                // VM pop (pointer)
extern "C" void fn_8007E434(long v);                           // VM push (long)
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" long fn_800FE620(TXG_Group* g, long index);
extern "C" void* fn_800FDE54(void* x, void* a, void* b);
extern "C" long fn_800FCCA4(void* x, void* a, long b, void* c, long d);
void SCR_Push(const void* p, unsigned long n);
extern void* lbl_8054DD84;                                     // universe
extern void* lbl_8054DDF0;                                     // text state (cursor at +0x2380C, next at +0x23810)

struct UNI_ { char pad0[0xc]; char* p0c; };
struct CTX_ { char pad0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };
struct TXT { void* ItemGetPointer(unsigned long id); };
struct R8_ { long a; long b; };

// cursor resolve shared by the TXG script natives (same code as CAM_800B5698)
#define TXG_CURSOR_RESOLVE() \
    { unsigned long v_ = ((CTX_*)lbl_8054DDF0)->cur; \
      if (v_ & 1) { \
        if (v_ & 0x10000) { \
            UNI_* u_ = (UNI_*)lbl_8054DD84; \
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(u_, u_->p0c + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); \
        } else { \
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84, ((CTX_*)lbl_8054DDF0)->p23804 + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); \
        } \
      } }

long TXG_LinesGetCount_C(long id) {
    TXG_Group* g = fn_800FE94C(id);
    if (g) return g->lineCount;
    return 0;
}

extern "C" char* fn_801013E4(char* pc) {
    fn_8007E434(TXG_LinesGetCount_C(fn_8007E2C0()));
    return pc + 4;
}

extern "C" char* fn_8010141C(char* pc) {
    TXG_CURSOR_RESOLVE();
    char* rec = (char*)((CTX_*)lbl_8054DDF0)->cur;
    ((CTX_*)lbl_8054DDF0)->cur = ((CTX_*)lbl_8054DDF0)->next;
    long idx = fn_8007E2C0();
    void** arr = *(void***)(rec + 0x24);
    fn_8007E434(**(long**)&arr[idx]);
    return pc + 4;
}

long TXG_GetIDByIndex_C(long group, long index) {
    TXG_Group* g = fn_800FE94C(group);
    if (g) return fn_800FE620(g, index);
    return -1;
}

extern "C" char* fn_80101540(char* pc) {
    long index = fn_8007E2C0();
    long group = fn_8007E2C0();
    fn_8007E434(TXG_GetIDByIndex_C(group, index));
    return pc + 4;
}

extern "C" char* fn_80101584(char* pc) {
    R8_* p = (R8_*)fn_800CC538(8);
    p->b = 0;
    return pc + 4;
}

extern "C" char* fn_801015C0(char* pc) {
    fn_8007E434(((R8_*)fn_800CC538(8))->b);
    return pc + 4;
}

extern "C" char* fn_801015FC(char* pc) {
    fn_8007E434(((R8_*)fn_800CC538(8))->a);
    return pc + 4;
}

extern "C" char* fn_80101638(char* pc) {
    fn_8007E434(((R8_*)fn_800CC538(8))->b);
    return pc + 4;
}

extern "C" char* fn_80101674(char* pc) {
    fn_8007E434(((R8_*)fn_800CC538(8))->a);
    return pc + 4;
}

// NONMATCHING: 85% extra register copy of the object pointer before the tail call; logic matches
extern "C" void* fn_801016B0(char* a, char* b) {
    char* x = *(char**)(a + 0x20);
    if (!x) return a;
    return fn_800FDE54(x, a, b);
}

extern "C" char* fn_801016D0(char* pc) {
    void* p = fn_8007E2EC();
    long a = fn_8007E2C0();
    fn_801016B0((char*)a, (char*)p);
    return pc + 4;
}

extern "C" char* fn_80101710(char* pc) {
    fn_8007E434(((R8_*)fn_800CC538(8))->b == 0);
    return pc + 4;
}

extern "C" long fn_80101754(void* self, unsigned long* idp) {
    char* item = (char*)((TXT*)self)->ItemGetPointer(*idp);
    if (item) {
        if (*(unsigned long*)(item + 4) & 0x2000) {
            char* q = *(char**)(*(char**)(item + 0x3c));
            return *(unsigned char*)(q + 0x98);
        }
        return *(unsigned char*)(item + 0x98);
    }
    return -1;
}

extern "C" char* fn_801017AC(char* pc) {
    TXG_CURSOR_RESOLVE();
    char* rec = (char*)((CTX_*)lbl_8054DDF0)->cur;
    ((CTX_*)lbl_8054DDF0)->cur = ((CTX_*)lbl_8054DDF0)->next;
    void* tmp = fn_800CC538(8);
    fn_8007E434(fn_80101754(rec, (unsigned long*)tmp));
    return pc + 4;
}

extern "C" long fn_8010188C(void* self, unsigned long* idp) {
    char* item = (char*)((TXT*)self)->ItemGetPointer(*idp);
    if (item) {
        if (*(unsigned long*)(item + 4) & 0x2000) {
            char* q = *(char**)(*(char**)(item + 0x3c));
            return *(unsigned short*)(q + 0x94);
        }
        return *(unsigned short*)(item + 0x94);
    }
    return -1;
}

extern "C" char* fn_801018E4(char* pc) {
    TXG_CURSOR_RESOLVE();
    char* rec = (char*)((CTX_*)lbl_8054DDF0)->cur;
    ((CTX_*)lbl_8054DDF0)->cur = ((CTX_*)lbl_8054DDF0)->next;
    void* tmp = fn_800CC538(8);
    fn_8007E434(fn_8010188C(rec, (unsigned long*)tmp));
    return pc + 4;
}

extern "C" long fn_801019C4(void* self, unsigned long* idp) {
    char* item = (char*)((TXT*)self)->ItemGetPointer(*idp);
    if (item) {
        if (*(unsigned long*)(item + 4) & 0x2000) {
            char* q = *(char**)(*(char**)(item + 0x3c));
            return *(unsigned short*)(q + 0x96);
        }
        return *(unsigned short*)(item + 0x96);
    }
    return -1;
}

extern "C" char* fn_80101A1C(char* pc) {
    TXG_CURSOR_RESOLVE();
    char* rec = (char*)((CTX_*)lbl_8054DDF0)->cur;
    ((CTX_*)lbl_8054DDF0)->cur = ((CTX_*)lbl_8054DDF0)->next;
    void* tmp = fn_800CC538(8);
    fn_8007E434(fn_801019C4(rec, (unsigned long*)tmp));
    return pc + 4;
}

extern "C" char* fn_80101AFC(char* pc) {
    struct { long a; long b; } rec;
    long b;
    long a;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    rec.b = b;
    rec.a = a;
    SCR_Push(&rec, 8);
    return pc + 4;
}

struct TXG_A_ { char pad[0x20]; char* f20; };
// NONMATCHING: 87% scheduling differs (object pointer copied to a scratch register before the branch); logic matches
extern "C" long fn_80101B48(TXG_A_* a, long b, void* c, long d) {
    char* x = a->f20;
    if (!x) return 0;
    return fn_800FCCA4(x, a, b, c, d);
}

extern "C" char* fn_80101B7C(char* pc) {
    long d = fn_8007E2C0();
    long b;
    void* c;
    long a;
    c = fn_8007E2EC();
    b = fn_8007E2C0();
    a = fn_8007E2C0();
    fn_8007E434(fn_80101B48((TXG_A_*)a, b, c, d));
    return pc + 4;
}
