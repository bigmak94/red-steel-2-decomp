// Script API: TXG / TXT text natives, 0x80101BD8-0x801025DC (packet D0267).
// Cursor records at lbl_8054DDF0 (cursor +0x2380C, next +0x23810); universe lbl_8054DD84.
#include "LyN/lyn.h"

struct MTH_tt_Box;
struct TXT_tt_TextEval_;
struct OBJ {                                             // only the fields used here (modifier list at +0x2c / +0x30)
    char pad0[0x2c];
    char* arr2c;
    unsigned long stride30;
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long start);
};
struct TBO { void* b_GetAABox(MTH_tt_Box* box, unsigned long flags); };
struct TXT {
    void* ItemGetPointer(unsigned long id);
    static void* CreateDialogContext(TXT* self, unsigned long* a, unsigned long b);
    static unsigned short* pwz_EvalToWString(TXT_tt_TextEval_* ev);
};

extern void* lbl_8054DD84;                               // universe
extern void* lbl_8054DDF0;                               // text state

extern "C" long fn_8007E2C0();                           // VM pop long
extern "C" void* fn_8007E2EC();                          // VM pop pointer
extern "C" void fn_8007E434(long v);                     // VM push long
extern "C" void* fn_800CC538(long n);                    // VM pop of an n-byte temp
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" unsigned long fn_8003C100(const unsigned short* s);
extern "C" void fn_800FCB38(long v);
extern "C" void* fn_800FC5B0(void* a);
extern "C" void* fn_800FD6C4(void* p, char* self, void* a);
extern "C" long fn_800FC5D4(void* a, long b, void* c, long d);
extern "C" long fn_80101B48(void* a, long b, void* c, long d);
void SCR_Push(const void* p, unsigned long n);
void SCR_PushE(void* p, unsigned long n);
void* LOA_pt_KeySearchAddress(unsigned long key, unsigned long zero);

struct TXG_CTX_ { char pad0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };
struct TXG_UNI_ { char pad0[0xc]; char* p0c; };
struct TXG_UNI2_ { char pad0[0x40bc]; char* objs; unsigned long stride; char pad40c4[4]; unsigned long count; };
struct TXG_REC_ {                                        // record returned by fn_800FC5B0
    char p0[4];
    unsigned long n4;                                    // +4 entry count
    char* p8;                                            // +8 entry block (0xA0 each)
    unsigned long n0c;                                   // +0xC index limit
    void** p10;                                          // +0x10 index table
    char p14[8];
    long v1c;                                            // +0x1C value
};

// cursor resolve shared by the TXG natives (same code as TXG_801013B0.cpp)
#define TXG_CURSOR_RESOLVE() \
    { unsigned long v_ = ((TXG_CTX_*)lbl_8054DDF0)->cur; \
      if (v_ & 1) { \
        if (v_ & 0x10000) { \
            TXG_UNI_* u_ = (TXG_UNI_*)lbl_8054DD84; \
            ((TXG_CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(u_, u_->p0c + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); \
        } else { \
            ((TXG_CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84, ((TXG_CTX_*)lbl_8054DDF0)->p23804 + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1)); \
        } \
      } }



// Helper (called out of line by fn_80101BF8 / fn_80101F18).
// the context is copied to a second local before the test: that makes the target hoist "mr r4,r3"
// (same shape as fn_801016B0 in TXG_801013B0.cpp)
extern "C" void fn_80101BD8(char* a, void* b) {
    void* p = *(void**)(a + 0x20);
    void* self = a;
    if (p) fn_800FD6C4(p, (char*)self, b);
}

extern "C" char* fn_80101BF8(char* pc) {
    void* a = fn_8007E2EC();
    fn_80101BD8((char*)fn_8007E2C0(), a);
    return pc + 4;
}

extern "C" char* fn_80101C38(char* pc, MTH_tt_Box* box, unsigned long flags) {
    void* h = ((TBO*)pc)->b_GetAABox(box, flags);
    fn_8007E434((long)TXT::CreateDialogContext((TXT*)h, 0, 0));
    return pc + 4;
}

// NONMATCHING: 99% b_GetAABox box/flags are read uninitialized (the script does not set them); logic matches
extern "C" char* fn_80101C78(char* pc) {
    long n = fn_8007E2C0();
    void* p = fn_8007E2EC();
    MTH_tt_Box* box;                                     // not set by the script: the target passes what r4/r5 hold
    unsigned long flags;
    void* h = ((TBO*)p)->b_GetAABox(box, flags);
    fn_8007E434((long)TXT::CreateDialogContext((TXT*)h, (unsigned long*)p, n));
    return pc + 4;
}

extern "C" char* fn_80101CC8(char* pc) {
    fn_800FCB38(fn_8007E2C0());
    return pc + 4;
}


// Walks every object in the universe list and its modifiers of type 8; returns the first non-zero result.
// NONMATCHING: 98% register allocation of the loop variables (logic matches)
extern "C" long fn_80101CFC(long* self, void* arg2) {
    long r26 = 0;
    unsigned long i;
    for (i = 0; i < ((TXG_UNI2_*)lbl_8054DD84)->count; i++) {
        OBJ* obj = *(OBJ**)(((TXG_UNI2_*)lbl_8054DD84)->objs + i * ((TXG_UNI2_*)lbl_8054DD84)->stride);
        if (!obj) continue;
        unsigned long m = obj->u32_ModifierFindByType(8, 0xFFFFFFFF);
        while (m != 0xFFFFFFFF) {
            r26 = fn_800FC5D4(*(void**)(obj->arr2c + m * obj->stride30), *self, arg2, 4);
            if (r26) { i = ((TXG_UNI2_*)lbl_8054DD84)->count + 1; break; }
            m = obj->u32_ModifierFindByType(8, m);
        }
    }
    return r26;
}

extern "C" char* fn_80101DDC(char* pc) {
    void* a = fn_8007E2EC();
    fn_8007E434(fn_80101CFC((long*)fn_8007E2EC(), a));
    return pc + 4;
}

// NONMATCHING: 99.5% register/stack allocation (logic matches)
extern "C" char* fn_80101E20(char* pc) {
    TXG_CURSOR_RESOLVE();
    char* rec = (char*)((TXG_CTX_*)lbl_8054DDF0)->cur;
    ((TXG_CTX_*)lbl_8054DDF0)->cur = ((TXG_CTX_*)lbl_8054DDF0)->next;
    long a = fn_8007E2C0();
    void* b = fn_8007E2EC();
    void* c = fn_8007E2EC();
    fn_8007E434(fn_800FC5D4(rec, *(long*)c, b, a));
    return pc + 4;
}

extern "C" char* fn_80101F18(char* pc) {
    void* p = fn_8007E2EC();
    void* cdc = TXT::CreateDialogContext(0, 0, 0);
    fn_80101BD8((char*)cdc, p);
    struct { long a; long b; } tmp;
    fn_80101B48(cdc, -1, &tmp, 1);
    SCR_Push(&tmp, 8);
    return pc + 4;
}

extern "C" void fn_80101F88(void* a, long, long* out) {
    out[1] = 0;
    out[0] = 0;
    TXG_REC_* r = (TXG_REC_*)fn_800FC5B0(a);
    if (r) {
        out[1] = r->v1c;
        if (r->n4) out[0] = *(long*)r->p8;
    }
}

extern "C" char* fn_80101FE8(char* pc) {
    TXG_CURSOR_RESOLVE();
    char* rec = (char*)((TXG_CTX_*)lbl_8054DDF0)->cur;
    ((TXG_CTX_*)lbl_8054DDF0)->cur = ((TXG_CTX_*)lbl_8054DDF0)->next;
    long a = fn_8007E2C0();
    long tmp[2];
    fn_80101F88(rec, a, tmp);
    SCR_Push(tmp, 8);
    return pc + 4;
}

extern "C" char* fn_801020D0(char* pc) {
    TXG_CURSOR_RESOLVE();
    char* rec = (char*)((TXG_CTX_*)lbl_8054DDF0)->cur;
    ((TXG_CTX_*)lbl_8054DDF0)->cur = ((TXG_CTX_*)lbl_8054DDF0)->next;
    fn_8007E434(*(long*)(rec + 0x2c));
    return pc + 4;
}

extern "C" long fn_801021A0(char* self) {
    void* rec = LOA_pt_KeySearchAddress(*(unsigned long*)(self + 4), 0);
    if (!rec) return 0;
    return *(long*)(*(char**)rec + 0xc);
}

extern "C" char* fn_801021E0(char* pc) {
    fn_8007E434(fn_801021A0((char*)fn_8007E2EC()));
    return pc + 4;
}

extern "C" long fn_80102218(TXT* self, unsigned long* idp) {
    char* item = (char*)self->ItemGetPointer(*idp);
    if (item && (*(unsigned long*)(item + 4) & 0x1000)) return *(unsigned char*)(item + 0x9c);
    return -1;
}

extern "C" char* fn_80102260(char* pc) {
    TXG_CURSOR_RESOLVE();
    char* rec = (char*)((TXG_CTX_*)lbl_8054DDF0)->cur;
    ((TXG_CTX_*)lbl_8054DDF0)->cur = ((TXG_CTX_*)lbl_8054DDF0)->next;
    unsigned long* tmp = (unsigned long*)fn_800CC538(8);
    fn_8007E434(fn_80102218((TXT*)rec, tmp));
    return pc + 4;
}

// Looks up index a in the record table; writes the value through out (two longs).
// NONMATCHING: 93% register allocation of the record pointers (logic matches)
extern "C" void fn_80102340(void* self, long, long a, long b, long* out) {
    out[1] = 0;
    out[0] = 0;
    TXG_REC_* r = (TXG_REC_*)fn_800FC5B0(self);
    if (!r) return;
    if (a == -1) return;
    if ((unsigned long)a >= r->n0c) return;
    out[1] = r->v1c;
    if (b != -1) {
        char* last = r->p8 + (r->n4 - 1) * 0xa0;
        char* elem = (char*)r->p10[a] + b * 0xa0;
        if ((unsigned long)elem <= (unsigned long)last) out[0] = *(long*)(elem + 0xa0);
    } else {
        out[0] = *(long*)(r->p10[a]);
    }
}

// NONMATCHING: 99.7% register allocation (logic matches)
extern "C" char* fn_801023FC(char* pc) {
    TXG_CURSOR_RESOLVE();
    char* rec = (char*)((TXG_CTX_*)lbl_8054DDF0)->cur;
    ((TXG_CTX_*)lbl_8054DDF0)->cur = ((TXG_CTX_*)lbl_8054DDF0)->next;
    long p1 = fn_8007E2C0();
    long p2 = fn_8007E2C0();
    long p3 = fn_8007E2C0();
    long tmp[2];
    fn_80102340(rec, p3, p2, p1, tmp);
    SCR_Push(tmp, 8);
    return pc + 4;
}

void* TYPE_text(unsigned long* self) {
    SCR_PushE((char*)self + 4, 8);
    return (char*)self + 0xc;
}

void* TYPE_dialog(unsigned long* self) {
    SCR_PushE((char*)self + 4, 8);
    return (char*)self + 0xc;
}

extern "C" unsigned long fn_8010256C(TXT_tt_TextEval_* ev) {
    unsigned short* s = TXT::pwz_EvalToWString(ev);
    if (s) return fn_8003C100(s);
    return 0;
}

extern "C" char* fn_801025A0(char* pc) {
    fn_8007E434((long)fn_8010256C((TXT_tt_TextEval_*)fn_800CC538(8)));
    return pc + 4;
}
