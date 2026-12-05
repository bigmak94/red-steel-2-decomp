// Script API: SCR object helpers (heap new/delete, SCR_go_* accessors, meta-wait tracks, signals) and the
// SCR2CPP context forwarders. 0x80165140-0x80165494. Whole TU.
#include "LyN/lyn.h"

struct SCR_tt_ProcedureList_;
struct SCR_tt_MemoContext_;

extern char lbl_804A807C[0x480];                // K3D heap manager (the same heap as the K3D files)
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" char* fn_8003C164(char* dst, char* src, unsigned long n);      // strncpy
extern "C" long* fn_80025A9C(void* tbl, SCR_tt_ProcedureList_* key, long zero);
extern "C" void fn_800DE380(void* ctx, SCR* scr);                       // SCR2CPP push context
extern "C" void fn_800DE450(void* ctx);                                 // SCR2CPP pop context

void SCR_Delete(void* p) { fn_800403C4(lbl_804A807C, p); }

SCR* SCR_New(unsigned long size) { return (SCR*)fn_8001CBD8(lbl_804A807C, size); }

extern char lbl_804B2768[0xD4];                 // universe init block (the object at +0xD0)
extern void* lbl_8054DDF0;                      // script context pointer; the per-main slots are at +0x23808

void* SCR_go_GetUniverseInit() { return *(void**)(lbl_804B2768 + 0xD0); }

void* SCR_go_GetInitObject() { return *(void**)((char*)lbl_8054DDF0 + 0x23808); }

void* SCR_go_GetObject(SCR* s) { return *(void**)((char*)s + 0x18); }

void* SCR_go_GetStaticVars(SCR* s, unsigned long) {
    char* a = *(char**)((char*)s + 0x24);
    char* b = *(char**)(a + 0x30);
    if (b != 0) return *(void**)(b + 0x20);
    return 0;
}

void* SCR_go_GetInitVars(SCR* s) { return *(void**)((char*)s + 0xD0); }

void* SCR_go_GetVars(SCR* s) { return *(void**)((char*)s + 0xD4); }

void* SCR_go_GetLibVars(SCR* s, SCR_tt_ProcedureList_* p) {
    long* e = fn_80025A9C((char*)s + 0xF4, p, 0);
    if (e != 0 && *e != 0) {
        void** t = *(void***)((char*)s + 0xDC);
        return t[*e];
    }
    return (*(void***)((char*)s + 0xDC))[0];
}

struct SCR_GlobalLibEntry {                     // 0x0C id, 0x14 object
    char pad00[0x0C];
    unsigned long id;
    char pad10[0x04];
    void* obj;
};

struct SCR_GlobalLibTable {                     // lbl_8054DDE0 (8 bytes): list pointer and count
    SCR_GlobalLibEntry** list;
    unsigned long count;
};

extern SCR_GlobalLibTable lbl_8054DDE0;

// NONMATCHING: 98.9% list pointer is loaded into a different register (r5 vs r6); logic verified
void* SCR_go_GetGlobalLibVars(unsigned long id) {
    SCR_GlobalLibEntry** list = lbl_8054DDE0.list;
    for (unsigned long i = 0; i < lbl_8054DDE0.count; i++) {
        SCR_GlobalLibEntry* e = list[i];
        if (id == e->id) {
            if (e->obj == 0) return 0;
            return *(void**)e->obj;
        }
    }
    return 0;
}

void* SCR_go_GetNativeObject(SCR* s) { return *(void**)((char*)s + 0x17C); }

struct SCR_SignalRec {                          // 0x54 bytes built on the stack, then copied to the SCR at +0
    unsigned long w00;                          // 0x00 zero
    char buf[0x40];                             // 0x04 filled by strncpy
    unsigned long w44;                          // 0x44 zero
    unsigned long w48;                          // 0x48 zero
    char* f4C;                                  // 0x4C second argument
    long f50;                                   // 0x50 fourth argument
};

// NONMATCHING: 72.2% the target copies the 0x54-byte record with an unrolled 2-word loop and calls
// no operator=; the third argument is read as the strncpy source and the uninitialised long in r6 is
// stored at +0x50 (undefined in the source), so the copy shape and register use differ
void SCR_CreateSignal(SCR* scr, char* a, long (*fn)(void*, ViD_tt_Stock_&)) {
    SCR_SignalRec r;
    long lv;                                    // never set by the caller: the target stores an unused register here
    r.w00 = 0;
    fn_8003C164(r.buf, (char*)fn, 0x40);
    r.w44 = 0;
    r.w48 = 0;
    r.f4C = a;
    r.f50 = lv;
    unsigned long* d = (unsigned long*)scr;
    unsigned long* sp = (unsigned long*)&r;
    for (unsigned long i = 0; i < 21; i++) d[i] = sp[i];
}

// Meta-wait tracks: the current script context record (0x238 bytes per level, selected by the first word of
// lbl_8054DDF0) points at a track object; per track id it holds a float timer and a 32-bit label.
struct SCR_MetaEnt {                            // 0x18-byte entry, float at 0x0C
    char pad00[0x0C];
    float t;
    char pad10[0x08];
};

struct SCR_MetaObj {
    char pad00[0x50];
    float tf[5];                                // 0x50 wait timer per track id
    unsigned long tb[5];                        // 0x64 label per track id
    char pad78[0xE0 - 0x78];
    SCR_MetaEnt* ents;                          // 0xE0
};

struct SCR_MetaRec {                            // 0x238-byte context record
    char pad00[0x04];
    SCR_MetaObj* obj;                           // 0x04
    char pad08[0x08];
    unsigned long f10;                          // 0x10 entry mode flag
    char pad14[0x10];
    unsigned long cur;                          // 0x24 current track id
    char pad28[0x04];
    unsigned long f2c;                          // 0x2C entry index
    char pad30[0x238 - 0x30];
};

inline SCR_MetaRec* SCR_MetaCur() { return (SCR_MetaRec*)((char*)lbl_8054DDF0 + *(unsigned long*)lbl_8054DDF0 * 0x238); }

unsigned long SCR_i_GetMetaLabel() {
    SCR_MetaRec* r = SCR_MetaCur();
    return r->obj->tb[r->cur];
}

void SCR_SetMetaLabel(long v) {
    SCR_MetaRec* r = SCR_MetaCur();
    r->obj->tb[r->cur] = v;
}

void SCR_InitMetaWait(float t) {
    SCR_MetaRec* r = SCR_MetaCur();
    if (r->f10 != 0) {
        r->obj->ents[r->f2c].t = t;
        return;
    }
    r->obj->tf[r->cur] = t;
}

long SCR_b_CheckMetaWait() {
    SCR_MetaRec* r = SCR_MetaCur();
    if (r->f10 != 0) return r->obj->ents[r->f2c].t <= 0.0f;
    return r->obj->tf[r->cur] <= 0.0f;
}

long SCR_b_CheckMetaDuring() {
    SCR_MetaRec* r = SCR_MetaCur();
    if (r->f10 != 0) return r->obj->ents[r->f2c].t >= 0.0f;
    return r->obj->tf[r->cur] >= 0.0f;
}

void SCR2CPP_PushContext(SCR_tt_MemoContext_& ctx, SCR* scr) { fn_800DE380(&ctx, scr); }

void SCR2CPP_PopContext(SCR_tt_MemoContext_& ctx) { fn_800DE450(&ctx); }
