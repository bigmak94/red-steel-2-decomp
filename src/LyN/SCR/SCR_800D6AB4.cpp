// Script API: SCR virtual-model caches, call dispatch, dynarray and pint natives, 0x800D6AB4-0x800D78B8.
#include "LyN/lyn.h"

struct SCR;
struct SCR_tt_Function_;
struct SCR_tt_Procedure_;
struct SCR_tt_Signal_;

extern "C" long fn_8007E2C0();                                     // VM pop (long)
extern "C" void fn_8007E434(long v);                               // VM push (long)
extern "C" void* fn_800CC538(unsigned long n);                     // resolves a VM value of n bytes
extern "C" void fn_800403C4(void* heap, void* p);                  // heap free
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // heap realloc
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool); // heap alloc
extern "C" void* fn_802CC540(long idx);                            // heap pool table
extern "C" void fn_802AB9F8(void* dst, void* src, unsigned long n);      // memmove
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void fn_800073FC(const char* fmt, ...);                 // printf-style diagnostic
extern "C" void fn_800DE380(void* tmp, void* frame);               // push call frame
extern "C" void fn_800DE450(void* tmp);                            // pop call frame

void SCR_Push(const void* p, unsigned long n);
void SCR_PushE(void* p, unsigned long n);
void SCR_ResetStack();
SCR_tt_Function_* SCR_GetTrack(SCR* s, SCR_tt_Function_* f, unsigned long a);
unsigned long SCR_eval_KEYWORD_executecall(SCR_tt_Function_* f, SCR_tt_Procedure_* p, SCR* s);
long SCR_ResolveProc(unsigned long* pc, SCR_tt_Signal_* sig, unsigned long a, unsigned long b, unsigned long c);
struct SCR_tt_Model_;
unsigned long SCR_VirtualGetCache(SCR_tt_Model_* m, unsigned long* key);
void SCR_VirtualSetCache(SCR_tt_Model_* m, unsigned long* p);

extern char lbl_804A807C[0x480];                 // engine heap
extern unsigned long* lbl_8054DDF0;              // current context block base
extern unsigned long* lbl_8054DE1C;              // VM stack: pointer per slot
extern long lbl_8054DE20;                        // VM stack: byte offset of the top
extern long lbl_8054DE24;                        // VM stack: slot count
extern unsigned char lbl_8054D158;               // flag byte merged into call words

// Virtual-model cache: 63 buckets of 12 bytes at +0x14C; each bucket holds (word count, word capacity, arr).
struct SCR_CacheSlot_ {
    unsigned long* arr;              // +0x00
    unsigned long count;             // +0x04 (words: two per entry, key then value)
    unsigned long cap;               // +0x08
};

struct SCR_tt_Model_ {
    char pad[0x40];
    unsigned long f40;               // +0x40 (printed by the overflow diagnostic)
    char pad44[0x14C - 0x44];
    SCR_CacheSlot_ slots[0x3F];      // +0x14C
};

// Dynamic array handle (20 bytes): granularity, count, capacity in bytes, data.
struct SCR_DynArr_ {
    unsigned long gran;              // +0x00
    unsigned long count;             // +0x04
    unsigned long cap;               // +0x08
    char* data;                      // +0x0C
    unsigned long f10;               // +0x10
};

// Call frame at lbl_8054DDF0 + 0x2380C: +0x24 holds the model used by the cache.
struct SCR_Frame_ { char pad[0x24]; SCR_tt_Model_* model; };

// ---- virtual-model caches ----
void SCR_VirtualKillCache(SCR_tt_Model_* m) {
    for (unsigned long i = 0; i < 0x3F; i++) {
        SCR_CacheSlot_* b = &m->slots[i];
        fn_800403C4(lbl_804A807C, b->arr);
        b->cap = 0;
        b->count = 0;
        b->arr = 0;
    }
}

// NONMATCHING: 80% bucket is recomputed in the target and the callee-saved registers differ
void SCR_VirtualSetCache(SCR_tt_Model_* m, unsigned long* p) {
    unsigned long key = (unsigned long)p;
    SCR_CacheSlot_* b = &m->slots[key % 0x3F];
    unsigned long count = b->count;
    if (count >= b->cap) {
        b->cap += 0x20;
        b->arr = (unsigned long*)fn_800404E8(lbl_804A807C, b->arr, b->cap * 8);
    }
    char* dst = (char*)b->arr + count * 4;
    *(unsigned long*)dst = key;
    *(unsigned long*)(dst + 4) = p[1];
    b->count = b->count + 2;
}

// NONMATCHING: 59% loop shape (target uses a ctr loop with the array loaded once)
unsigned long SCR_VirtualGetCache(SCR_tt_Model_* m, unsigned long* p) {
    unsigned long key = (unsigned long)p;
    SCR_CacheSlot_* b = &m->slots[key % 0x3F];
    unsigned long count = b->count;
    unsigned long n = (count + 1) >> 1;
    unsigned long off = 0;
    if (count > 0) {
        char* a = (char*)b->arr;
        do {
            if (key == *(unsigned long*)(a + off)) return *(unsigned long*)(a + off + 4);
            off += 8;
        } while (--n != 0);
    }
    return (unsigned long)-1;
}

// NONMATCHING: 82% the target keeps bucket fields in other registers; logic verified
void SCR_VirtualReallocCache(SCR_tt_Model_* m) {
    unsigned long tmp[0x40 * 2];
    for (unsigned long i = 0; i < 0x3F; i++) {
        SCR_CacheSlot_* b = &m->slots[i];
        if (b->arr == 0 || b->cap == 0) continue;
        if (b->count > 0x40) {
            fn_800073FC("[SCR::MemoryDefragmentation] Model=0x08X  max too high= %d\n", m->f40);
            continue;
        }
        memcpy(tmp, b->arr, b->count << 3);
        fn_800403C4(lbl_804A807C, b->arr);
        b->cap = b->count;
        unsigned long* t = (unsigned long*)fn_802CC540(0);
        unsigned long sel = 0;
        if (t != 0) sel = t[*(unsigned long*)(lbl_804A807C + 0x388)];
        void* pool = *(void**)(lbl_804A807C + sel * 0x2C + 0x3C);
        b->arr = (unsigned long*)fn_800400DC(lbl_804A807C, b->cap << 3, pool);
        memcpy(b->arr, tmp, b->count << 3);
    }
}

// ---- script natives ----
unsigned long* SCR_eval_KEYWORD_exectrack(unsigned long* pc) {
    unsigned long id = fn_8007E2C0();
    SCR* obj = *(SCR**)((char*)lbl_8054DDF0 + *lbl_8054DDF0 * 0x238 + 4);
    SCR_tt_Function_* track = SCR_GetTrack(obj, (SCR_tt_Function_*)id, 0);
    SCR* nos;
    unsigned long r = SCR_eval_KEYWORD_executecall(track, 0, nos);
    if (r == 3) return (unsigned long*)3;
    if (r == 4) return (unsigned long*)4;
    if (r == 5) return (unsigned long*)5;
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_csignal(unsigned long* pc) {
    SCR_tt_Signal_* sig;
    char buf[0x54];
    sig = (SCR_tt_Signal_*)buf;
    SCR_ResolveProc(pc, sig, 0, 0, 0);
    SCR_Push(buf, 0x54);
    return (unsigned long*)((char*)pc + ((pc[2] & 0xFFFF) << 2) + 0xC);
}

// NONMATCHING: 98% frame and arg3 register swap; the executecall third argument is an unset local (as in the target)
unsigned long* SCR_eval_KEYWORD_callcom(unsigned long* pc, unsigned long mode, unsigned long a, unsigned long b) {
    SCR_Frame_* fr = *(SCR_Frame_**)((char*)lbl_8054DDF0 + 0x2380C);
    unsigned long tmp[2];
    fn_800DE380(tmp, fr);
    if (mode != 0) {
        unsigned long t = pc[2];
        pc[2] = (unsigned short)t;
        unsigned long t2 = (unsigned short)t | ((unsigned long)lbl_8054D158 << 16);
        pc[2] = t2;
        pc[2] = t2 | (((unsigned long)fr->model & 0xFF0) << 20);
        pc[1] = SCR_VirtualGetCache(fr->model, pc);
    }
    if (SCR_ResolveProc(pc, 0, a, b, mode) == 0) fn_800DE450(tmp);
    SCR* nos2;
    unsigned long r = SCR_eval_KEYWORD_executecall(0, (SCR_tt_Procedure_*)pc[1], nos2);
    fn_800DE450(tmp);
    if ((unsigned long)fr != tmp[1]) r = 0;
    if (r == 3) return (unsigned long*)3;
    if (r == 4) return (unsigned long*)4;
    if (r == 5) return (unsigned long*)5;
    return (unsigned long*)((char*)pc + ((pc[2] & 0xFFFF) << 2) + 0xC);
}

unsigned long* SCR_eval_KEYWORD_call(unsigned long* pc) {
    return SCR_eval_KEYWORD_callcom(pc, 0, 0, 0);
}

unsigned long* SCR_eval_KEYWORD_vcall(unsigned long* pc) {
    return SCR_eval_KEYWORD_callcom(pc, 1, 0, 0);
}

unsigned long* SCR_eval_KEYWORD_mcall(unsigned long* pc) {
    return SCR_eval_KEYWORD_callcom(pc + 1, 1, pc[1], 0);
}

unsigned long* SCR_eval_KEYWORD_mmcall(unsigned long* pc) {
    return SCR_eval_KEYWORD_callcom(pc + 2, 1, pc[1], pc[2]);
}

unsigned long* SCR_eval_KEYWORD_dynarray_clear(unsigned long* pc) {
    SCR_DynArr_* d = (SCR_DynArr_*)lbl_8054DE1C[lbl_8054DE24 - 1];
    d->count = 0;
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_dynarray_free(unsigned long* pc) {
    SCR_DynArr_* d = (SCR_DynArr_*)lbl_8054DE1C[lbl_8054DE24 - 1];
    if (d->data != 0) fn_800403C4(lbl_804A807C, d->data);
    d->data = 0;
    d->cap = 0;
    d->count = 0;
    return pc + 1;
}

// NONMATCHING: 95% register allocation of pc/size/this
extern "C" unsigned long* fn_800D73D4(unsigned long* pc) {
    unsigned long size = pc[1];
    void* src = fn_800CC538(size);
    SCR_DynArr_* d = (SCR_DynArr_*)lbl_8054DE1C[lbl_8054DE24 - 1];
    if (d->count == d->cap / size) {
        unsigned long g = 100;
        if (d->gran != 0) g = d->gran;
        d->cap = d->cap + g * size;
        d->data = (char*)fn_800404E8(lbl_804A807C, d->data, d->cap);
    }
    memcpy(d->data + d->count * size, src, size);
    d->count = d->count + 1;
    SCR_ResetStack();
    return pc + 2;
}

// NONMATCHING: 97% register allocation
extern "C" unsigned long* fn_800D749C(unsigned long* pc) {
    unsigned long size = pc[1];
    void* src = fn_800CC538(size);
    unsigned long index = fn_8007E2C0();
    SCR_DynArr_* d = (SCR_DynArr_*)lbl_8054DE1C[lbl_8054DE24 - 1];
    if (index >= d->count) {
        unsigned long g = 100;
        if (d->gran != 0) g = d->gran;
        d->cap = (index + g + 1) * size;
        d->data = (char*)fn_800404E8(lbl_804A807C, d->data, d->cap);
        while (d->count <= index) {
            memcpy(d->data + d->count * size, src, size);
            d->count = d->count + 1;
        }
    } else {
        memcpy(d->data + index * size, src, size);
    }
    SCR_ResetStack();
    return pc + 2;
}

// NONMATCHING: 96% register allocation and the grow path order
extern "C" unsigned long* fn_800D7590(unsigned long* pc) {
    unsigned long size = pc[1];
    void* src = fn_800CC538(size);
    unsigned long index = fn_8007E2C0();
    SCR_DynArr_* d = (SCR_DynArr_*)lbl_8054DE1C[lbl_8054DE24 - 1];
    if (d->count == d->cap / size) {
        unsigned long g = 100;
        if (d->gran != 0) g = d->gran;
        d->cap = d->cap + g * size;
        d->data = (char*)fn_800404E8(lbl_804A807C, d->data, d->cap);
    }
    fn_802AB9F8(d->data + (index + 1) * size, d->data + index * size, size * (d->count - index));
    memcpy(d->data + index * size, src, size);
    d->count = d->count + 1;
    SCR_ResetStack();
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_dynarray_getnum(unsigned long* pc) {
    SCR_DynArr_* d = (SCR_DynArr_*)fn_800CC538(0x14);
    fn_8007E434(d->count);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_dynarray_getat(unsigned long* pc) {
    unsigned long size = pc[1];
    unsigned long index = fn_8007E2C0();
    SCR_DynArr_* d = (SCR_DynArr_*)fn_800CC538(0x14);
    SCR_PushE(d->data + index * size, size);
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_dynarray_removeat(unsigned long* pc) {
    unsigned long size = pc[1];
    unsigned long index = fn_8007E2C0();
    SCR_DynArr_* d = (SCR_DynArr_*)fn_800CC538(0x14);
    memcpy(d->data + index * size, d->data + (d->count - 1) * size, size);
    d->count = d->count - 1;
    SCR_ResetStack();
    return pc + 2;
}

unsigned long* SCR_eval_KEYWORD_dynarray_setgran(unsigned long* pc) {
    long g = fn_8007E2C0();
    SCR_DynArr_* d = (SCR_DynArr_*)lbl_8054DE1C[lbl_8054DE24 - 1];
    d->gran = g;
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_makeaddress(unsigned long* pc) {
    long off = lbl_8054DE20;
    long cnt = lbl_8054DE24;
    lbl_8054DE20 = off - 4;
    long idx = cnt - 1;
    unsigned long* arr = (unsigned long*)lbl_8054DE1C;
    lbl_8054DE24 = idx;
    fn_8007E434((long)arr[idx]);
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_pint_set(unsigned long* pc) {
    long v = fn_8007E2C0();
    long index = fn_8007E2C0();
    unsigned long* base = (unsigned long*)fn_8007E2C0();
    base[index] = v;
    SCR_ResetStack();
    return pc + 1;
}

unsigned long* SCR_eval_KEYWORD_pint_get(unsigned long* pc) {
    long index = fn_8007E2C0();
    unsigned long* base = (unsigned long*)fn_8007E2C0();
    fn_8007E434(base[index]);
    return pc + 1;
}

// SCR_ResolveProc (0x800D6DB8, 956 bytes, unnamed callees): not attempted in this packet.
