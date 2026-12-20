// Script API: SCR virtual-model caches, call dispatch, dynarray and pint natives, 0x800D6AB4-0x800D78B8.
#include "LyN/lyn.h"

struct SCR;
struct SCR_tt_Function_;
struct SCR_tt_Procedure_;
struct SCR_Frame_;
struct SCR_tt_Signal_ { unsigned long f0; char pad4[0x40]; unsigned long f44; unsigned long f48; SCR_Frame_* f4c; void* f50; };
struct SCR_NameEnt_ { char pad0[0xA]; unsigned short flags; char* name; void* f10; };      // 0x14 bytes
struct SCR_NameList_ { char pad0[4]; unsigned short count; char pad6[2]; SCR_NameEnt_* ents; unsigned long type; };
struct SCR_NameTab_ { SCR_NameList_** tab; unsigned long count; };
struct SCR_P18_ { unsigned long w0; char pad4[0x5C]; unsigned long w60; };
struct TOOarray;
struct MDF;
class ViD { public: unsigned long u32_ModifierFind(TOOarray*, MDF*, unsigned long*); };
extern ViD* lbl_8054DD84;
extern SCR_NameTab_ lbl_8054DDE0;
extern "C" void fn_8003C134(void* dst, void* name);
unsigned long LOA_h_AddressSearchKey(const void* p, unsigned long* q);
int STD_strcmp(const char* a, const char* b);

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
    SCR_tt_Model_* next;             // +0x00
    char pad4[0x20 - 4];
    SCR_NameList_** table;           // +0x20
    unsigned long count;             // +0x24
    char pad28[0x40 - 0x28];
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
struct SCR_Frame_ {
    char pad0[4];
    unsigned long flags4;            // +0x04
    char pad8[0x10];
    SCR_P18_* p18;                   // +0x18
    char pad1c[8];
    SCR_tt_Model_* model;            // +0x24
};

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

void SCR_VirtualSetCache(SCR_tt_Model_* m, unsigned long* p) {
    unsigned long idx = (unsigned long)p % 0x3F;
    unsigned long count = m->slots[idx].count;
    if (count >= m->slots[idx].cap) {
        m->slots[idx].cap += 0x20;
        m->slots[idx].arr = (unsigned long*)fn_800404E8(lbl_804A807C, m->slots[idx].arr, m->slots[idx].cap << 3);
    }
    m->slots[idx].arr[count] = (unsigned long)p;
    m->slots[idx].arr[count + 1] = p[1];
    m->slots[idx].count += 2;
}

unsigned long SCR_VirtualGetCache(SCR_tt_Model_* m, unsigned long* p) {
    unsigned long idx = (unsigned long)p % 0x3F;
    for (unsigned long i = 0; i < m->slots[idx].count; i += 2) {
        if ((unsigned long*)m->slots[idx].arr[i] == p) return m->slots[idx].arr[i + 1];
    }
    return (unsigned long)-1;
}

// engine heap allocation (lbl_804A807C): owner slots of 0x2C bytes from +0x3C, current slot index at +0x388
inline void* SCR_HeapAlloc(void* heap, unsigned long n) {
    unsigned long* t = (unsigned long*)fn_802CC540(0);
    unsigned long sel = t ? t[*(unsigned long*)((char*)heap + 0x388)] : 0;
    return fn_800400DC(heap, n, *(void**)((char*)heap + sel * 0x2C + 0x3C));
}

// NONMATCHING: 95.6% the inlined heap argument is hoisted as a loop invariant (target keeps it in r3); logic verified
#pragma push
#pragma always_inline on
void SCR_VirtualReallocCache(SCR_tt_Model_* m) {
    unsigned long tmp[0x40 * 2];
    for (unsigned long i = 0; i < 0x3F; i++) {
        if (m->slots[i].arr == 0 || m->slots[i].cap == 0) continue;
        if (m->slots[i].count > 0x40) {
            fn_800073FC("[SCR::MemoryDefragmentation] Model=0x08X  max too high= %d\n", m->f40);
            continue;
        }
        memcpy(tmp, m->slots[i].arr, m->slots[i].count << 3);
        fn_800403C4(lbl_804A807C, m->slots[i].arr);
        m->slots[i].cap = m->slots[i].count;
        m->slots[i].arr = (unsigned long*)SCR_HeapAlloc(lbl_804A807C, m->slots[i].cap << 3);
        memcpy(m->slots[i].arr, tmp, m->slots[i].count << 3);
    }
}
#pragma pop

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

// NONMATCHING: 98.7% register allocation of the loop indices (logic follows the target block by block)
long SCR_ResolveProc(unsigned long* pc, SCR_tt_Signal_* sig, unsigned long a, unsigned long b, unsigned long c) {
    SCR_Frame_* fr = *(SCR_Frame_**)((char*)lbl_8054DDF0 + 0x2380C);
    if (fr != 0) {
        unsigned long w = pc[2];
        if ((w >> 16) != (lbl_8054D158 | ((((unsigned long)fr->model) & 0xFF0) << 4))) {
            w = (w & 0xFFFF) | ((unsigned long)lbl_8054D158 << 16);
            pc[2] = w;
            unsigned long mk = ((unsigned long)fr->model) & 0xFF0;
            pc[1] = 0xFFFFFFFF;
            pc[2] = w | (mk << 20);
        }
    } else {
        pc[1] = 0xFFFFFFFF;
    }
    if (pc[1] == 0xFFFFFFFF) {
        if (fr != 0) {
            pc[1] = 0xFFFFFFFF;
            SCR_tt_Model_* m = fr->model;
            while (m != 0 && pc[1] == 0xFFFFFFFF) {
                if (a != 0 && a != m->f40) {
                    m = m->next;
                    continue;
                }
                a = 0;
                if (b == 0) {
                    for (unsigned long i = 0; i < m->count; i++) {
                        SCR_NameList_* L = m->table[i];
                        if (L == 0) continue;
                        for (unsigned long j = 0; j < L->count; j++) {
                            if (L->ents[j].flags & 0x80) break;
                            if (STD_strcmp(L->ents[j].name, (const char*)pc + 0xC) == 0) {
                                pc[1] = (unsigned long)&L->ents[j];
                                goto third;
                            }
                        }
                    }
                }
                for (unsigned long k = 0; k < m->count; k++) {
                    SCR_NameList_* L = m->table[k];
                    if (L == 0) continue;
                    if (b != 0 && b != L->type) continue;
                    for (unsigned long j = 0; j < L->count; j++) {
                        if ((L->ents[j].flags & 0x80) == 0) break;
                        if (STD_strcmp(L->ents[j].name, (const char*)pc + 0xC) == 0) {
                            pc[1] = (unsigned long)&L->ents[j];
                            goto third;
                        }
                    }
                }
                if (b != 0) break;
                m = m->next;
            }
        }
third:
        for (unsigned long i = 0; pc[1] == 0xFFFFFFFF && i < lbl_8054DDE0.count; i++) {
            SCR_NameList_* L = lbl_8054DDE0.tab[i];
            if (L == 0) continue;
            for (unsigned long j = 0; j < L->count; j++) {
                if (STD_strcmp(L->ents[j].name, (const char*)pc + 0xC) == 0) {
                    pc[1] = (unsigned long)&L->ents[j];
                    break;
                }
            }
        }
        if (c != 0 && fr != 0) SCR_VirtualSetCache(fr->model, pc);
    }
    if (sig != 0 && pc[1] != 0xFFFFFFFF) {
        sig->f4c = fr;
        SCR_NameEnt_* ep = (SCR_NameEnt_*)pc[1];
        sig->f50 = ep;
        sig->f0 = LOA_h_AddressSearchKey(ep->f10, 0);
        if (fr->flags4 & 0x40) {
            sig->f44 = fr->p18->w0;
            if (lbl_8054DD84->u32_ModifierFind((TOOarray*)((char*)fr->p18 + 0x18), (MDF*)fr, &sig->f48) == 0xFFFFFFFF) return 0;
        } else {
            sig->f44 = fr->p18->w60;
            if (lbl_8054DD84->u32_ModifierFind((TOOarray*)((char*)fr->p18 + 0x2C), (MDF*)fr, &sig->f48) == 0xFFFFFFFF) return 0;
        }
        fn_8003C134((char*)sig + 4, ((SCR_NameEnt_*)sig->f50)->name);
    }
    return 1;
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
    SCR_DynArr_* d;
    void* src;
    unsigned long size;
    size = pc[1];
    src = fn_800CC538(size);
    d = (SCR_DynArr_*)lbl_8054DE1C[lbl_8054DE24 - 1];
    if (d->count == d->cap / size) {
        unsigned long g = d->gran != 0 ? d->gran : 100;
        d->cap += g * size;
        d->data = (char*)fn_800404E8(lbl_804A807C, d->data, d->cap);
    }
    memcpy(d->data + d->count * size, src, size);
    d->count = d->count + 1;
    SCR_ResetStack();
    return pc + 2;
}

// NONMATCHING: 97% register allocation
extern "C" unsigned long* fn_800D749C(unsigned long* pc) {
    SCR_DynArr_* d;
    void* src;
    unsigned long size;
    unsigned long index;
    size = pc[1];
    src = fn_800CC538(size);
    index = fn_8007E2C0();
    d = (SCR_DynArr_*)lbl_8054DE1C[lbl_8054DE24 - 1];
    if (index >= d->count) {
        unsigned long g = d->gran != 0 ? d->gran : 100;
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
    SCR_DynArr_* d;
    void* src;
    unsigned long size;
    unsigned long index;
    size = pc[1];
    src = fn_800CC538(size);
    index = fn_8007E2C0();
    d = (SCR_DynArr_*)lbl_8054DE1C[lbl_8054DE24 - 1];
    if (d->count == d->cap / size) {
        unsigned long g = d->gran != 0 ? d->gran : 100;
        d->cap += g * size;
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

