// Script module: SCR node and model reference resolution, script variable resolve and AfterLoading, the photo
// (PNG / JPEG) helpers and the SCR signal natives, main.dol 0x800DA784-0x800DC854 (packet D0534, part of a larger TU).
#include "LyN/lyn.h"

struct SCR;
struct SCR_tt_Model_;
struct SCR_tt_Var_;
struct SCR_tt_VarInfo_;
struct SCR_tt_Signal_;
struct SCR_tt_AutoVar_;
struct BIG;
struct _jpegdata;

struct OBJ {
    unsigned long u32_ModifierGetCountByType(unsigned short type);
};

struct AFX_S_Buffers {
    unsigned char* FB_pu8_Lock(unsigned long size);
    void FB_Unlock();
};

extern char lbl_804A807C[0x480];                 // engine heap
extern char lbl_804B2904[0x28];                  // type rank table: entry base pointer at +0, entry stride at +4
extern BIG* lbl_8054DD80;                        // BIG file (script data archive)
extern void* lbl_8054DD84;                       // universe (ViD manager); its +0x9CB4 / +0x9CB8 words gate the signals
extern void* lbl_8054DDE8;                       // photo object (+0x18 rows, +0x1C limit, +0x20 image data)
extern void* lbl_8054DDEC;                       // photo image pointer
extern void* lbl_8054E178;                       // AFX block: +0x8BC width, +0x8C0 height, +0x8C4 size, +0x8CC flag
extern char lbl_8054F968[8];                     // zero block used as an empty string
extern unsigned long lbl_8054F970;               // PNG signature words
extern unsigned long lbl_8054F974;
extern unsigned long lbl_8054F97C;
extern unsigned long lbl_8054F980;
extern unsigned long lbl_8054F984;

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);
extern "C" char* fn_80007368(void* heap);
extern "C" void fn_800258C0(void* self, unsigned long a, unsigned long b, long c);
extern "C" void fn_80025B18(void* table, unsigned long key, void* value);
extern "C" void fn_8003C134(char* dst, const char* src);
extern "C" unsigned long fn_80035C94(const unsigned char* data, long len);
extern "C" unsigned long fn_800CECB8(void* v, void* e);
extern "C" unsigned long fn_800CED10(void* v, void* e);
extern "C" unsigned long fn_800CE3C0(unsigned long id, unsigned long flags);
extern "C" int fn_800D08A8(void* v, void** item);
extern "C" long fn_80165678();
extern "C" unsigned long fn_80076DE4(void* vid, void* table, unsigned short type, unsigned long index);
extern "C" long fn_8007E2C0();
extern "C" void fn_80282568(void* self, unsigned long a4, unsigned long a5, unsigned long a6, unsigned long a7, unsigned long a8, void* cb);
extern "C" void fn_80271830(void* obj, long a, long b, long c, long d);
extern "C" long fn_80271534(void* self, void* data, unsigned short w, unsigned short h, unsigned long rows, void* out, long mode);
extern "C" long fn_8027161C(void* self, void* data, unsigned short w, unsigned short h, unsigned long rows, void* out);
extern "C" void fn_802713F0(void* p);
extern "C" void fn_800DC70C(void* p);
extern "C" void fn_800DC280(unsigned char* img);
extern "C" void fn_800DC4D8(unsigned char* img);
extern "C" void fn_800DC438(unsigned char* row, unsigned char* out);
extern "C" unsigned long fn_800DC408(unsigned long v);

void MEM_M_PushExt(unsigned long n);
void MEM_M_PopExt();
void JpegWrite(_jpegdata* j);
void GDK_images_Convert32To24BppInvertRB(unsigned char* src, unsigned char* dst, unsigned long w, unsigned long h);
unsigned long LOA_h_AddressSearchKey(const void* ptr, unsigned long* out);
void LOA_ResolveKey(BIG* file, unsigned long* pkey, unsigned long, char*);
long STD_is_memallzero(void* p, unsigned long n);
int STD_strcmp(const char* a, const char* b);
int STD_strcmpi(const char* a, const char* b);
void STD_InvertU32BufferEndns(unsigned long* buf, unsigned long n);
void STD_InvertU16BufferEndns(unsigned short* buf, unsigned long n);
void STD_U32StringEndns(char* d, const char* s);
long SCR_CBAdd_C(SCR* a, long b, SCR_tt_Signal_* sig);

// signal record: 0x54 bytes
struct SCR_tt_Signal_ {
    unsigned long w00;               // +0x00
    char b04[0x40];                  // +0x04 (name copy)
    unsigned long w44;               // +0x44 (key of the owner)
    unsigned long w48;               // +0x48
    unsigned long w4C;               // +0x4C
    unsigned long w50;               // +0x50
};

// script variable block
struct SCR_tt_Var_ {
    unsigned long count;             // +0x00
    unsigned long f4;                // +0x04 (window base)
    unsigned long f8;                // +0x08
    unsigned long f0C;               // +0x0C
    unsigned long stride;            // +0x10
    unsigned long f14;               // +0x14
    unsigned long f18;               // +0x18
    unsigned long f1C;               // +0x1C
    unsigned char* buf;              // +0x20
    SCR_tt_VarInfo_* elems;          // +0x24 (0x2C stride)
};

// variable info record: 0x2C bytes
struct SCR_tt_VarInfo_ {
    unsigned long tag;               // +0x00
    unsigned long f04;               // +0x04
    unsigned long off;               // +0x08
    unsigned long size;              // +0x0C
    unsigned long count;             // +0x10
    char p14[8];                     // +0x14
    char* name;                      // +0x1C
    unsigned short h20;              // +0x20
    unsigned char b22;               // +0x22 flags (0x10 hidden, 0x40 / 0x08 ...)
    unsigned char b23;               // +0x23
    char p24[4];                     // +0x24
    SCR_tt_Var_* sub;                // +0x28
};

// procedure entry: 0x14 bytes
struct SCR_tt_ProcEntry_ {
    SCR_tt_Var_* vars;               // +0x00
    void* p4;                        // +0x04 (node list)
    char p8[2];                      // +0x08
    unsigned short flags;            // +0x0A
    void* pC;                        // +0x0C (name)
    unsigned long f10;               // +0x10
};

struct SCR_tt_ProcedureList_ {
    SCR_tt_Var_* vars;               // +0x00
    unsigned short count;            // +0x04
    char pad6[2];
    SCR_tt_ProcEntry_* entries;      // +0x08
    unsigned long f0C;               // +0x0C
    void** p10;                      // +0x10
    void** p14;                      // +0x14
};

// rule list: count (u16) at +0, entries (0x34 stride) at +4, table (0x14 stride, count2 at +0x10) at +0xC
struct SCR_tt_RuleList_ {
    unsigned short count;            // +0x00
    unsigned short flag;             // +0x02
    char* entries;                   // +0x04
    unsigned long f08;               // +0x08
    char* table;                     // +0x0C
    unsigned long count2;            // +0x10
};

// model: child chain at +0, five keys, function / procedure / rule tables, var block, flags word at +0x34
struct SCR_tt_Model_ {
    SCR_tt_Model_* child;            // +0x00
    unsigned long keys[5];           // +0x04
    void** functions;                // +0x18
    unsigned long nFunctions;        // +0x1C
    void** procs;                    // +0x20
    unsigned long nProcs;            // +0x24
    void** rules;                    // +0x28
    unsigned long nRules;            // +0x2C
    SCR_tt_Var_* vars;               // +0x30
    unsigned long flags34;           // +0x34
    unsigned long pad38;             // +0x38
    unsigned long f3C;               // +0x3C
};

// auto variable table: count, base pointer, entries (0x0C stride)
struct SCR_tt_AutoVarEntry_ { unsigned long tag; void* ptr; unsigned long size; };
struct SCR_tt_AutoVar_ { unsigned long count; unsigned char* base; SCR_tt_AutoVarEntry_* arr; };

typedef void* (*SCR_HookFn)(SCR*);

struct ViD_tt_Stock_;
struct ViD {
    static void ResolveStock(BIG* b, ViD_tt_Stock_* stock, unsigned long flags, char* pc);
    static void ChangeReferenceStock(ViD_tt_Stock_* s, OBJ* oldObj, OBJ* newObj);
};

struct SCR {
    char p0[0x18];
    OBJ* f18;                        // +0x18 owner object
    char p1c[4];                     // +0x1C
    void* f20;                       // +0x20
    SCR_tt_Model_* f24;              // +0x24 root model
    char p28[0xA0];
    SCR_tt_Var_* fc8;                // +0xC8 script var block
    SCR_tt_AutoVar_* fcc;            // +0xCC
    unsigned char* fd0;              // +0xD0
    unsigned char* fd4;              // +0xD4
    void** fd8;                      // +0xD8
    void** fdc;                      // +0xDC
    void* fe0;                       // +0xE0
    unsigned long fe4;               // +0xE4
    unsigned long fe8;               // +0xE8
    void* fec;                       // +0xEC
    unsigned long ff0;               // +0xF0
    char pf4[0x7C];                  // +0xF4 (TOO table)
    char p170[0xC];                  // +0x170 (pointer list)
    void* f17c;                      // +0x17C

    static void ChangeReferenceNodes(unsigned long* p, OBJ* oldObj, OBJ* newObj);
    static void ResolveNodes(unsigned long* p, SCR_tt_Model_* m, unsigned long flags);
    static void ResolveSignal(SCR_tt_Signal_* s, unsigned long id, char* pc);
    static long b_TypeKey(unsigned long t);
    static long b_TypeKeyInfo(unsigned long t, unsigned long flags);
    static unsigned long* pu32_NextNode(unsigned long* p);
    static void DestroyVars(SCR_tt_Var_* v);
    void ResolveModelRefs(SCR_tt_Model_* m);
    void CheckVarRefs(SCR_tt_Model_* m);
    SCR_tt_VarInfo_* FindVarByNameInModel(SCR_tt_Var_* v, SCR_tt_VarInfo_* info);
    void ResolveOneStructVar(SCR_tt_VarInfo_* a, SCR_tt_VarInfo_* b, SCR_tt_Var_* va, SCR_tt_Var_* vb,
                             unsigned char* ba, unsigned char* bb, unsigned long flags);
    void ResolveVarsStruct(unsigned long flags, SCR_tt_Var_* dstV, SCR_tt_Var_* srcV, unsigned char* b7, unsigned char* b8);
    void ResolveVarsInstance(unsigned long flags);
    SCR_tt_VarInfo_* pt_SearchVarInfoVarByName(char* name);
    void ResolveVarsRefs(SCR_tt_Var_* v, void* a, unsigned char* b, unsigned long c);
    void AfterLoading();
};

// ---- 0x800DA784: SCR::ChangeReferenceNodes(unsigned long*, OBJ*, OBJ*) ----
void SCR::ChangeReferenceNodes(unsigned long* p, OBJ* oldObj, OBJ* newObj) {
    if (p == 0) {
        return;
    }
    unsigned long idx;
    while ((idx = *p) != 0) {
        unsigned long* next;
        *p = *(unsigned long*)(*(char**)lbl_804B2904 + idx * *(unsigned long*)(lbl_804B2904 + 4) + 8);
        if (b_TypeKey(*p)) {
            if (!((*p == 0x190000 && p[1] != 0 && p[1] <= 5) || (*p == 0x1A0000 && (p[1] & 1)))) {
                unsigned long key = LOA_h_AddressSearchKey((const void*)p[1], 0);
                if (key == *(unsigned long*)((char*)oldObj + 0x60)) {
                    p[1] = (unsigned long)newObj;
                }
            }
            next = p + 2;
        } else if (*p == 0x1B0000) {
            next = p + 2;
        } else if (*p == 0x200000) {
            next = p + 2;
        } else if (*p == 0x310000) {
            SCR_tt_Signal_* sig = (SCR_tt_Signal_*)(p + 1);
            if (sig->w44 == *(unsigned long*)((char*)oldObj + 0x60) && newObj != 0 && *(unsigned long*)((char*)newObj + 0x60) != 0) {
                sig->w44 = *(unsigned long*)((char*)newObj + 0x60);
                ResolveSignal(sig, 0, lbl_8054F968);
            }
            ViD::ChangeReferenceStock((ViD_tt_Stock_*)((char*)sig + 0x54), oldObj, newObj);
            next = (unsigned long*)((char*)p + 0xE4);
        } else if (*p == 0x1D0000) {
            ViD::ChangeReferenceStock((ViD_tt_Stock_*)(p + 1), oldObj, newObj);
            next = (unsigned long*)((char*)p + 0x90);
        } else if (*p == 0x10002) {
            ViD::ChangeReferenceStock((ViD_tt_Stock_*)((char*)p + 0x14), oldObj, newObj);
            next = (unsigned long*)((char*)p + 0x90);
        } else {
            next = pu32_NextNode(p);
        }
        *p = idx;
        p = next;
    }
}

// Inlined copy of SCR::ResolveStock (0x800DA3FC, SCR_800D78B8.cpp; same original TU). Its char* parameter
// becomes a temporary per call site, which is why the target hoists three separate `li rN, ""` out of the loop.
static inline void SCR_ResolveStock_(ViD_tt_Stock_* s, unsigned long n, char* c) {
    ViD::ResolveStock(lbl_8054DD80, s, n, c);
}

// NONMATCHING: 99.2% register numbers of the shared node pointer vs the three inlined "" temporaries (logic verified)
// ---- 0x800DA948: SCR::ResolveNodes(unsigned long*, SCR_tt_Model_*, unsigned long) ----
void SCR::ResolveNodes(unsigned long* p, SCR_tt_Model_* m, unsigned long flags) {
    if (p == 0) {
        return;
    }
    char buf[0x100];
    while (*p != 0) {
        char* str;
        switch ((long)*p) {
        case 0x08310000:
        case 0x08220000:
        case 0x0C2A0000:
        case 0x0C280000:
        case 0x0C290000:
        case 0x0C2E0000:
        case 0x0C2B0000: str = (char*)p + 0xC; break;
        case 0x08320000: str = (char*)p + 0x10; break;
        case 0x0AFD0000: str = (char*)p + 0x14; break;
        case 0x005F0000:
            STD_InvertU32BufferEndns(p + 2, p[1]);
            STD_InvertU16BufferEndns((unsigned short*)(p + 2), p[1] * 2);
            goto resolve;
        case 0x00170000: STD_InvertU32BufferEndns(p + 2, p[1]); goto resolve;
        case 0x00340000: str = (char*)p + 0x4; break;
        case 0x00310000: str = (char*)p + 0x8; break;
        default: goto resolve;
        }
        STD_U32StringEndns(buf, str);
        fn_8003C134(str, buf);
    resolve:
        unsigned long* next;
        if (b_TypeKeyInfo(*p, flags)) {
            if (!((*p == 0x190000 && p[1] != 0 && p[1] <= 5) || (*p == 0x1A0000 && (p[1] & 1)))) {
                LOA_ResolveKey(lbl_8054DD80, &p[1], flags, 0);
            }
            next = p + 2;
        } else if (*p == 0x1B0000) {
            next = p + 2;
        } else if (*p == 0x200000) {
            next = p + 2;
        } else if (*p == 0x310000) {
            SCR_tt_Signal_* sig = (SCR_tt_Signal_*)(p + 1);
            ResolveSignal(sig, flags, "");
            SCR_ResolveStock_((ViD_tt_Stock_*)((char*)sig + 0x54), flags, "");
            next = (unsigned long*)((char*)p + 0xE4);
        } else if (*p == 0x1D0000) {
            SCR_ResolveStock_((ViD_tt_Stock_*)(p + 1), flags, "");
            next = (unsigned long*)((char*)p + 0x90);
        } else if (*p == 0x10002) {
            SCR_ResolveStock_((ViD_tt_Stock_*)((char*)p + 0x14), flags, "");
            next = (unsigned long*)((char*)p + 0xA0);
        } else {
            next = pu32_NextNode(p);
        }
        *p = fn_800CE3C0(*p, flags);
        p = next;
    }
}

// ---- 0x800DAC20: SCR::ResolveModelRefs(SCR_tt_Model_*) ----
void SCR::ResolveModelRefs(SCR_tt_Model_* m) {
    if (m->flags34 & 1) {
        return;
    }
    m->flags34 |= 1;
    if (m->child != 0) {
        ResolveModelRefs(m->child);
    }
    for (unsigned long i = 0; i < 5; i++) {
        if (m->keys[i] != 0) {
            LOA_ResolveKey(lbl_8054DD80, &m->keys[i], 0, 0);
        }
    }
    for (unsigned long i = 0; i < m->nFunctions; i++) {
        char* f = (char*)m->functions[i];
        if (f != 0 && !(*(unsigned short*)(f + 0x4A) & 1)) {
            *(unsigned short*)(f + 0x4A) |= 1;
            ResolveNodes(*(unsigned long**)((char*)m->functions[i] + 4), m, 0);
        }
    }
    for (unsigned long i = 0; i < m->nProcs; i++) {
        if (m->procs[i] != 0 && !(*(unsigned short*)((char*)m->procs[i] + 6) & 1)) {
            *(unsigned short*)((char*)m->procs[i] + 6) |= 1;
            for (unsigned long j = 0; j < ((SCR_tt_ProcedureList_*)m->procs[i])->count; j++) {
                SCR_tt_ProcEntry_* e = (SCR_tt_ProcEntry_*)(((SCR_tt_ProcedureList_*)m->procs[i])->entries) + j;
                ResolveNodes((unsigned long*)e->p4, m, 0);
            }
        }
    }
    for (unsigned long i = 0; i < m->nRules; i++) {
        if (m->rules[i] != 0 && !(((SCR_tt_RuleList_*)m->rules[i])->flag & 1)) {
            ((SCR_tt_RuleList_*)m->rules[i])->flag |= 1;
            for (unsigned long j = 0; j < ((SCR_tt_RuleList_*)m->rules[i])->count; j++) {
                ResolveNodes(*(unsigned long**)(((SCR_tt_RuleList_*)m->rules[i])->entries + j * 0x34 + 0x14), m, 0);
                ResolveNodes(*(unsigned long**)(((SCR_tt_RuleList_*)m->rules[i])->entries + j * 0x34 + 0x18), m, 0);
                ResolveNodes(*(unsigned long**)(((SCR_tt_RuleList_*)m->rules[i])->entries + j * 0x34 + 0x1C), m, 0);
            }
        }
    }
}

// ---- 0x800DAE60: SCR::FindVarByNameInModel(SCR_tt_Var_*, SCR_tt_VarInfo_*) ----
SCR_tt_VarInfo_* SCR::FindVarByNameInModel(SCR_tt_Var_* v, SCR_tt_VarInfo_* info) {
    for (unsigned long i = 0; i < v->count; i++) {
        if (STD_strcmp(info->name, ((SCR_tt_VarInfo_*)((char*)v->elems + i * 0x2C))->name) == 0) {
            SCR_tt_VarInfo_* e = (SCR_tt_VarInfo_*)((char*)v->elems + i * 0x2C);
            if (e->b22 & 0x10) {
                return 0;
            }
            return e;
        }
    }
    return 0;
}

// ---- 0x800DAEEC: SCR::ResolveOneStructVar(...) ----
void SCR::ResolveOneStructVar(SCR_tt_VarInfo_* a, SCR_tt_VarInfo_* b, SCR_tt_Var_* va, SCR_tt_Var_* vb,
                              unsigned char* ba, unsigned char* bb, unsigned long flags) {
    if (b == 0) {
        return;
    }
    unsigned long offB = fn_800CED10(vb, b);
    unsigned long szB = b->size;
    unsigned long offA = fn_800CECB8(va, a);
    SCR_tt_Var_* subA = a->sub;
    unsigned long n = a->size;
    if (subA != 0 && b->sub != 0 && subA->stride != b->sub->stride) {
        ResolveVarsStruct(flags, b->sub, subA, ba + offB, bb + offA);
    } else {
        memcpy(ba + offB, bb + offA, szB < n ? szB : n);
    }
}

// ---- 0x800DAFB8: SCR::ResolveVarsStruct(unsigned long, SCR_tt_Var_*, SCR_tt_Var_*, unsigned char*, unsigned char*) ----
void SCR::ResolveVarsStruct(unsigned long flags, SCR_tt_Var_* dstV, SCR_tt_Var_* srcV, unsigned char* b7, unsigned char* b8) {
    for (unsigned long i = 0; i < srcV->count; i++) {
        SCR_tt_VarInfo_* f = FindVarByNameInModel(dstV, &srcV->elems[i]);
        if (f != 0) {
            ResolveOneStructVar(&srcV->elems[i], f, srcV, dstV, b7, b8, flags);
        }
    }
}

// engine-heap allocation whose size is evaluated before the heap-owner lookup
static inline void* SCR_HeapAlloc_(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24));
}

// dynamic array descriptor (0x14 bytes) that replaces a fixed array variable of tag 0x4D0000
struct SCR_tt_DynBuf_ {
    unsigned long f00;               // +0x00 (1)
    unsigned long n;                 // +0x04 element count
    unsigned long size;              // +0x08 byte size
    unsigned char* data;             // +0x0C heap block
    unsigned long f10;               // +0x10
};

// ---- 0x800DB058: ResolveOneVar(SCR*, SCR_tt_VarInfo_*, SCR_tt_VarInfo_*, SCR_tt_Var_*, unsigned long) ----
extern "C" void fn_800DB058(SCR* self, SCR_tt_VarInfo_* a, SCR_tt_VarInfo_* b, SCR_tt_Var_* c, unsigned long flags) {
    unsigned long offA = fn_800CECB8(self->fc8, a);
    unsigned long offB = fn_800CECB8(c, b);
    unsigned char* dstBuf;
    unsigned char* srcBuf;
    unsigned long aSize;
    unsigned long bSize;
    srcBuf = self->fc8->buf + offA;
    dstBuf = self->fd0 + offB;
    bSize = b->size;
    aSize = a->size;
    if (a->sub != 0 && b->sub != 0 && a->sub->stride != b->sub->stride) {
        unsigned long k;
        unsigned long cnt = bSize / b->sub->stride;
        unsigned long c2 = aSize / a->sub->stride;
        cnt = c2 < cnt ? c2 : cnt;
        for (k = 0; k < cnt; k++) {
            self->ResolveVarsStruct(flags, b->sub, a->sub, dstBuf, srcBuf);
            dstBuf += b->sub->stride;
            srcBuf += a->sub->stride;
        }
        return;
    }
    if (b->tag == 0x4D0000) {
        if (a->tag == 0x4D0000) {
            if (b->f04 != a->f04) {
                return;
            }
            memcpy(dstBuf, srcBuf, bSize < aSize ? bSize : aSize);
            *(void**)(dstBuf + 0xC) = SCR_HeapAlloc_(*(unsigned long*)(srcBuf + 8));
            fn_800D08A8(self->p170, (void**)(dstBuf + 0xC));
            memcpy(*(void**)(dstBuf + 0xC), *(void**)(srcBuf + 0xC), *(unsigned long*)(srcBuf + 8));
            return;
        }
        if (a->count == 0) {
            return;
        }
        if (a->tag != b->f04) {
            return;
        }
        unsigned long stride = aSize / a->count;
        unsigned long nz = 0;
        for (unsigned long j = 0; j < a->count; j++) {
            if (STD_is_memallzero(srcBuf + j * stride, stride) == 0) {
                nz++;
            }
        }
        SCR_tt_DynBuf_ tmp;
        tmp.n = 0;
        tmp.f10 = 0;
        tmp.f00 = 1;
        tmp.size = nz * stride;
        tmp.data = (unsigned char*)SCR_HeapAlloc_(tmp.size);
        fn_800D08A8(self->p170, (void**)&tmp.data);
        for (unsigned long j = 0; j < a->count; j++) {
            if (STD_is_memallzero(srcBuf + j * stride, stride) == 0) {
                memcpy(tmp.data + tmp.n * stride, (char*)srcBuf + j * stride, stride);
                tmp.n++;
            }
        }
        a->size = 0x14;
        memcpy(dstBuf, &tmp, 0x14);
        memcpy(srcBuf, &tmp, 0x14);
        *(unsigned long*)(srcBuf + 0xC) = 0;
        a->tag = 0x4D0000;
        a->f04 = b->f04;
        a->count = 0;
        return;
    }
    memcpy(dstBuf, srcBuf, bSize < aSize ? bSize : aSize);
}

// ---- 0x800DB32C: SCR::ResolveVarsInstance(unsigned long) ----
void SCR::ResolveVarsInstance(unsigned long flags) {
    for (unsigned long i = 0; i < fc8->count; i++) {
        SCR_tt_Var_* v;
        SCR_tt_Model_* m;
        SCR_tt_VarInfo_* e = (SCR_tt_VarInfo_*)((char*)fc8->elems + i * 0x2C);
        for (m = f24; m != 0; m = m->child) {
            v = m->vars;
            if (v == 0) {
                continue;
            }
            SCR_tt_VarInfo_* f = FindVarByNameInModel(v, e);
            if (f == 0) {
                continue;
            }
            if ((f->b22 & 0x50) == 0) {
                fn_800DB058(this, e, f, v, flags);
            }
            break;
        }
    }
}

// ---- 0x800DB3E8: SCR::pt_SearchVarInfoVarByName(char*) ----
SCR_tt_VarInfo_* SCR::pt_SearchVarInfoVarByName(char* name) {
    unsigned long j;
    SCR_tt_Model_* m;
    for (m = f24; m != 0; m = m->child) {
        if (m->vars == 0) {
            continue;
        }
        for (j = 0; j < m->vars->count; j++) {
            if (STD_strcmpi(((SCR_tt_VarInfo_*)((char*)m->vars->elems + j * 0x2C))->name, name) == 0) {
                return (SCR_tt_VarInfo_*)((char*)m->vars->elems + j * 0x2C);
            }
        }
    }
    return (SCR_tt_VarInfo_*)-1;
}

// NONMATCHING: 98.8% element pointer / offset register swap in the second loop (logic verified)
// ---- 0x800DB484: SCR::CheckVarRefs(SCR_tt_Model_*) ----
void SCR::CheckVarRefs(SCR_tt_Model_* m) {
    SCR_tt_Var_* v;
    SCR_tt_Var_* qv;
    SCR_tt_Model_* q;
    unsigned long sum7;
    unsigned long sum8;
    unsigned long d8;
    unsigned long d7;
    SCR_tt_VarInfo_* e;
    unsigned long off;
    unsigned long k;
    if (m->flags34 & 1) {
        return;
    }
    if (m->child != 0) {
        CheckVarRefs(m->child);
    }
    v = m->vars;
    if (v == 0) {
        return;
    }
    sum7 = 0;
    sum8 = 0;
    for (q = m; q != 0; q = q->child) {
        qv = q->vars;
        if (qv != 0) {
            sum7 += qv->f1C;
            sum8 += qv->stride;
        }
    }
    long base = (long)v->f4;
    if (base == -1) {
        return;
    }
    d7 = sum7 - base;
    if (d7 == 0) {
        return;
    }
    d8 = sum8 - base;
    for (k = 0, off = 0; k < m->vars->count; k++, off += 0x2C) {
        e = (SCR_tt_VarInfo_*)((char*)m->vars->elems + off);
        if (e->b22 & 0x10) {
            e->off += d8;
        } else {
            e->off += d7;
        }
    }
    m->vars->f4 += d7;
}

// NONMATCHING: 98.2% elems/element pointer register choice (logic verified)
// ---- 0x800DB590: GetAutoVarsCount(SCR_tt_Var_*, unsigned long*) ----
void GetAutoVarsCount(SCR_tt_Var_* v, unsigned long* out) {
    for (unsigned long i = 0; i < v->count; i++) {
        if (v->elems[i].tag == 0x2F0000 && v->elems[i].sub != 0) {
            for (unsigned long j = 0; j < v->elems[i].size / v->elems[i].sub->stride; j++) {
                GetAutoVarsCount(v->elems[i].sub, out);
            }
        }
        unsigned long t = v->elems[i].tag;
        if (t == 0x210000 || t == 0x690000 || t == 0x4C0000 || t == 0x370000 || t == 0x4A0000) {
            (*out)++;
        }
    }
}

// NONMATCHING: 98.6% elems/element pointer register choice (logic verified)
// ---- 0x800DB680: FillAutoVars(SCR_tt_Var_*, SCR_tt_AutoVar_*, unsigned long) ----
void FillAutoVars(SCR_tt_Var_* v, SCR_tt_AutoVar_* av, unsigned long base) {
    for (unsigned long i = 0; i < v->count; i++) {
        unsigned long pos = base + fn_800CECB8(v, &v->elems[i]);
        if (v->elems[i].tag == 0x2F0000 && v->elems[i].sub != 0) {
            for (unsigned long j = 0; j < v->elems[i].size / v->elems[i].sub->stride; j++) {
                FillAutoVars(v->elems[i].sub, av, pos + j * v->elems[i].sub->stride);
            }
        }
        unsigned long t = v->elems[i].tag;
        if (t == 0x210000 || t == 0x690000 || t == 0x4C0000 || t == 0x370000 || t == 0x4A0000) {
            SCR_tt_AutoVarEntry_* slot = &av->arr[av->count];
            slot->tag = t;
            slot->ptr = (void*)pos;
            slot->size = v->elems[i].size;
            av->count++;
        }
    }
}

// NONMATCHING: 99.3% saved/scratch register numbers only (logic verified block by block)
// ---- 0x800DB7C0: SCR::AfterLoading() ----
void SCR::AfterLoading() {
    unsigned long total;
    unsigned long i;
    SCR_tt_RuleList_* R;
    SCR_tt_Model_* m;
    unsigned long k;
    SCR_tt_AutoVar_* av;
    SCR_tt_Var_* v;
    SCR_tt_ProcedureList_* P;
    fd0 = 0;
    fd4 = 0;
    if (f24 == 0) {
        return;
    }
    MEM_M_PushExt(0x10000000);
    CheckVarRefs(f24);
    unsigned long sumA = 0;
    unsigned long sumB = 0;
    unsigned long sumC = 0;
    for (m = f24; m != 0; m = m->child) {
        if (m->vars != 0) {
            sumA += m->vars->f1C;
            sumB += m->vars->f18;
            sumC += m->vars->stride;
        }
    }
    if (sumA != 0) {
        unsigned char* p = (unsigned char*)fn_800400DC(lbl_804A807C, sumA, 2);
        fd0 = p;
        memset(p, 0, sumA);
    }
    if (sumB != 0) {
        unsigned char* p = (unsigned char*)fn_800400DC(lbl_804A807C, sumB, *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24));
        fd4 = p;
        memset(p, 0, sumB);
    }
    if (sumA != 0) {
        unsigned long off = sumA;
        for (m = f24; m != 0; m = m->child) {
            if (m->vars != 0) {
                off -= m->vars->f1C;
                if (m->vars->buf != 0) {
                    memcpy(fd0 + off, m->vars->buf, m->vars->f1C);
                }
            }
        }
        if (fc8 != 0 && fc8->count != 0) {
            ResolveVarsInstance(sumC);
        }
    }
    v = fc8;
    if (v != 0) {
        av = 0;
        if (v == 0) {
            av = 0;
        } else {
            unsigned long nAuto = 0;
            GetAutoVarsCount(v, &nAuto);
            if (nAuto != 0) {
                av = (SCR_tt_AutoVar_*)fn_800400DC(lbl_804A807C, 0xC, 2);
                av->count = 0;
                av->arr = (SCR_tt_AutoVarEntry_*)fn_800400DC(lbl_804A807C, nAuto * 0xC, 2);
                av->base = v->buf;
                FillAutoVars(v, av, 0);
                v->buf = 0;
            }
        }
        fcc = av;
        DestroyVars(fc8);
        fc8 = 0;
    }
    fd8 = 0;
    fdc = 0;
    total = 0;
    for (m = f24; m != 0; m = m->child) {
        if (m->f3C == 0xFFFFFFFF) {
            m->f3C = 0;
            for (k = 0; k < m->nProcs; k++) {
                P = (SCR_tt_ProcedureList_*)m->procs[k];
                if (P != 0 && P->vars != 0 && P->vars->stride != 0) {
                    m->f3C++;
                }
            }
        }
        total += m->f3C;
    }
    if (total != 0) {
        fd8 = (void**)SCR_HeapAlloc_(total * 4);
        memset(fd8, 0, total * 4);
        fdc = (void**)SCR_HeapAlloc_(total * 4);
        memset(fdc, 0, total * 4);
        fn_800258C0(pf4, 4, total, 1);
        for (m = f24, i = 0; m != 0; m = m->child) {
            for (k = 0; k < m->nProcs; k++) {
                P = (SCR_tt_ProcedureList_*)m->procs[k];
                if (P != 0 && P->vars != 0 && P->vars->stride != 0) {
                    fd8[i] = 0;
                    fdc[i] = 0;
                    fn_80025B18(pf4, (unsigned long)P, &i);
                    fd8[i] = SCR_HeapAlloc_(P->vars->stride);
                    fdc[i] = SCR_HeapAlloc_(P->vars->stride);
                    memset(fdc[i], 0, P->vars->stride);
                    if (P->vars->buf != 0) {
                        memcpy(fd8[i], P->vars->buf, P->vars->stride);
                    } else {
                        memset(fd8[i], 0, P->vars->stride);
                    }
                    i++;
                }
            }
        }
    } else {
        fn_800258C0(pf4, 4, 0, 0);
    }
    ResolveModelRefs(f24);
    for (m = f24; m != 0; m = m->child) {
        if (m->vars != 0) {
            ResolveVarsRefs(m->vars, fd0, fd0 + sumC, 0);
        }
    }
    if (fd8 != 0) {
        for (m = f24, i = 0; m != 0; m = m->child) {
            for (k = 0; k < m->nProcs; k++) {
                P = (SCR_tt_ProcedureList_*)m->procs[k];
                if (P != 0 && P->vars != 0 && P->vars->stride != 0) {
                    ResolveVarsRefs(P->vars, fd8[i], (unsigned char*)fd8[i] + P->vars->stride, P->f0C);
                    i++;
                }
            }
        }
    }
    fe4 = 0;
    for (m = f24; m != 0; m = m->child) {
        for (k = 0; k < m->nRules; k++) {
            R = (SCR_tt_RuleList_*)m->rules[k];
            if (R != 0) {
                fe4 += R->count;
            }
        }
    }
    unsigned long n4 = fe4;
    fe0 = 0;
    if (n4 != 0) {
        fe0 = fn_800400DC(lbl_804A807C, n4 * 0x18, *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24));
        unsigned long e = 0;
        for (m = f24; m != 0; m = m->child) {
            for (i = 0; i < m->nRules; i++) {
                if (m->rules[i] != 0) {
                    for (unsigned long j = 0, off = 0; j < ((SCR_tt_RuleList_*)m->rules[i])->count; j++, off += 0x34) {
                        *(float*)((char*)fe0 + e * 0x18 + 0xC) = 0.0f;
                        *(char**)((char*)fe0 + e * 0x18 + 4) = ((SCR_tt_RuleList_*)m->rules[i])->entries + off;
                        *(unsigned long*)((char*)fe0 + e * 0x18 + 8) = *(unsigned long*)(((SCR_tt_RuleList_*)m->rules[i])->entries + off + 0x1C);
                        *(unsigned long*)((char*)fe0 + e * 0x18) = 0;
                        *(unsigned long*)((char*)fe0 + e * 0x18 + 0x10) = e;
                        *(unsigned long*)(*(char**)((char*)fe0 + e * 0x18 + 4) + 0x10) = e;
                        e++;
                    }
                }
            }
        }
    }
    ff0 = 0;
    for (m = f24; m != 0; m = m->child) {
        for (k = 0; k < m->nRules; k++) {
            R = (SCR_tt_RuleList_*)m->rules[k];
            if (R != 0) {
                ff0 += R->count2;
            }
        }
    }
    unsigned long n5 = ff0;
    fec = 0;
    if (n5 != 0) {
        fec = fn_800400DC(lbl_804A807C, n5 * 8, *(unsigned long*)(fn_80007368(lbl_804A807C) + 0x24));
        unsigned long idx = 0;
        for (m = f24; m != 0; m = m->child) {
            for (i = 0; i < m->nRules; i++) {
                if (m->rules[i] != 0) {
                    for (unsigned long j = 0, off = 0; j < ((SCR_tt_RuleList_*)m->rules[i])->count2; j++, off += 0x14) {
                        *(char**)((char*)fec + idx * 8) = ((SCR_tt_RuleList_*)m->rules[i])->table + off;
                        *(long*)((char*)fec + idx * 8 + 4) = -1;
                        *(unsigned long*)(*(char**)((char*)fec + idx * 8) + 0xC) = idx;
                        idx++;
                    }
                }
            }
        }
    }
    f17c = 0;
    if (fn_80165678() != 0) {
        SCR_HookFn hook = *(SCR_HookFn*)((char*)f24 + 0x440);
        if (hook != 0) {
            f17c = hook(this);
        }
    }
    MEM_M_PopExt();
}

// ---- 0x800DC054: SCR script-signal registration over the procedure entries ----
extern "C" void fn_800DC054(SCR* self) {
    SCR_tt_Signal_ sig;
    SCR_tt_ProcedureList_* P;
    SCR_tt_Model_* m;
    unsigned long found;
    SCR_tt_ProcEntry_* E;
    unsigned long j;
    unsigned short e;
    unsigned long n = self->f18->u32_ModifierGetCountByType(0);
    found = 0;
    for (unsigned long k = 0; k < n; k++) {
        if ((unsigned long)self == fn_80076DE4(lbl_8054DD84, (char*)self->f18 + 0x2C, 0, k)) {
            found = k;
            break;
        }
    }
    for (m = self->f24; m != 0; m = m->child) {
        for (j = 0; j < m->nProcs; j++) {
            P = (SCR_tt_ProcedureList_*)m->procs[j];
            if (P == 0) {
                continue;
            }
            E = P->entries;
            for (e = 0; e < P->count; e++, E++) {
                if (E->flags & 0x100) {
                    sig.w00 = LOA_h_AddressSearchKey(P, 0);
                    fn_8003C134(sig.b04, (const char*)E->pC);
                    sig.w44 = *(unsigned long*)((char*)self->f18 + 0x60);
                    sig.w48 = found;
                    sig.w4C = (unsigned long)self;
                    sig.w50 = (unsigned long)E;
                    SCR::ResolveSignal(&sig, 0, lbl_8054F968);
                    SCR_CBAdd_C(self, 0x1BFFFF, &sig);
                    *(unsigned long*)((char*)lbl_8054DD84 + 0x9CB4) = 1;
                } else if (E->flags & 0x200) {
                    sig.w00 = LOA_h_AddressSearchKey(P, 0);
                    fn_8003C134(sig.b04, (const char*)E->pC);
                    sig.w44 = *(unsigned long*)((char*)self->f18 + 0x60);
                    sig.w48 = found;
                    sig.w4C = (unsigned long)self;
                    sig.w50 = (unsigned long)E;
                    SCR::ResolveSignal(&sig, 0, lbl_8054F968);
                    SCR_CBAdd_C(self, 0x1CFFFF, &sig);
                    *(unsigned long*)((char*)lbl_8054DD84 + 0x9CB8) = 1;
                }
            }
        }
    }
}

// ---- 0x800DC220: photo buffer copy ----
extern "C" void fn_800DC220(const void* src, unsigned long size) {
    if (lbl_8054DDE8 != 0) {
        fn_802713F0(&lbl_8054DDE8);
    }
    void* p = fn_8001CBD8(lbl_804A807C, size);
    lbl_8054DDE8 = p;
    memcpy(p, src, size);
}

// ---- 0x800DC280: photo JPEG output ----
extern "C" void fn_800DC280(unsigned char* img) {
    long fl;
    long w;
    long h;
    unsigned long size;
    unsigned long last;
    unsigned long rows;
    unsigned char* out;
    fl = 1;
    if (img == 0) {
        return;
    }
    long wt = *(long*)((char*)lbl_8054E178 + 0x8BC);
    long ht = *(long*)((char*)lbl_8054E178 + 0x8C0);
    w = 0x20;
    if (wt >= 0x20) {
        w = wt;
    }
    h = 0x20;
    if (ht >= 0x20) {
        h = ht;
    }
    size = *(unsigned long*)((char*)lbl_8054E178 + 0x8C4);
    out = (*(AFX_S_Buffers**)((char*)lbl_8054E178 + 0x1AFA8))->FB_pu8_Lock(size);
    if (out == 0) {
        out = (unsigned char*)fn_80040290(lbl_804A807C, size);
        fl = 0;
    }
    GDK_images_Convert32To24BppInvertRB(img, img, w, h);
    rows = *(unsigned long*)((char*)lbl_8054DDE8 + 0x18);
    unsigned long jd[12];
    do {
        memset(jd, 0, 0x30);
        jd[1] = w;
        jd[2] = h;
        jd[0] = (unsigned long)img;
        jd[3] = (unsigned long)out;
        jd[7] = rows;
        JpegWrite((_jpegdata*)jd);
        rows -= 5;
        last = jd[11];
    } while ((long)last > *(long*)((char*)lbl_8054DDE8 + 0x1C));
    if (fn_80271534(&lbl_8054DDE8, lbl_8054DDEC, (short)w, (short)h, last, out, 0) == 0) {
        fn_8027161C(&lbl_8054DDE8, lbl_8054DDEC, (short)w, (short)h, last, out);
    }
    *(void**)((char*)lbl_8054DDE8 + 0x20) = lbl_8054DDEC;
    if (fl != 0) {
        (*(AFX_S_Buffers**)((char*)lbl_8054E178 + 0x1AFA8))->FB_Unlock();
    } else {
        fn_80040488(lbl_804A807C, out);
    }
}

// ---- 0x800DC438: photo rows: swap R and B, prepend the filter byte ----
extern "C" void fn_800DC438(unsigned char* row, unsigned char* out) {
    unsigned long w = *(unsigned long*)((char*)lbl_8054E178 + 0x8BC);
    unsigned long h = *(unsigned long*)((char*)lbl_8054E178 + 0x8C0);
    unsigned long stride = w * 4;
    for (unsigned long y = 0; y < h; y++) {
        for (unsigned long x = 0; x < w; x++) {
            unsigned char t = row[x * 4];
            row[x * 4] = row[x * 4 + 2];
            row[x * 4 + 2] = t;
        }
        out[0] = 0;
        memcpy(out + 1, row, stride);
        out += stride + 1;
        row += stride;
    }
}

// ---- 0x800DC4D8: PNG encode of the photo, handed to the photo object ----
// IHDR chunk data (13 bytes used)
struct PNG_IHDR_ {
    unsigned long w;                 // +0x00 (byte-swapped)
    unsigned long h;                 // +0x04 (byte-swapped)
    unsigned char bitDepth;          // +0x08
    unsigned char colorType;         // +0x09
    unsigned char compression;       // +0x0A
    unsigned char filter;            // +0x0B
    unsigned char interlace;         // +0x0C
};

extern "C" void fn_800DC4D8(unsigned char* img) {
    PNG_IHDR_ hdr;
    unsigned long sig[2];
    unsigned long ihdr[2];
    unsigned long iend[2];
    unsigned long crc;
    unsigned char* buf;
    unsigned char* d;
    unsigned long total;
    unsigned long size;
    unsigned char* out;
    if (img == 0) {
        return;
    }
    size = *(unsigned long*)((char*)lbl_8054E178 + 0x8C4) + *(unsigned long*)((char*)lbl_8054E178 + 0x8C0);
    buf = (unsigned char*)fn_8001CBD8(lbl_804A807C, size);
    fn_800DC438(img, buf);
    sig[0] = lbl_8054F970;
    sig[1] = lbl_8054F974;
    ihdr[1] = lbl_8054F97C;
    ihdr[0] = 0x0D000000;
    hdr.w = fn_800DC408(*(unsigned long*)((char*)lbl_8054E178 + 0x8BC));
    hdr.h = fn_800DC408(*(unsigned long*)((char*)lbl_8054E178 + 0x8C0));
    hdr.bitDepth = 8;
    hdr.colorType = 6;
    hdr.compression = 0;
    hdr.filter = 0;
    hdr.interlace = 0;
    unsigned char* tmp = (unsigned char*)fn_8001CBD8(lbl_804A807C, size);
    fn_800403C4(lbl_804A807C, buf);
    buf = tmp;
    iend[0] = lbl_8054F980;
    iend[1] = lbl_8054F984;
    out = (unsigned char*)fn_8001CBD8(lbl_804A807C, size + 0x2D);
    memcpy(out, sig, 8);
    memcpy(out + 8, ihdr, 8);
    memcpy(out + 0x10, &hdr, 0xD);
    crc = fn_800DC408(fn_80035C94(out + 0xC, 0x11));
    memcpy(out + 0x1D, &crc, 4);
    d = out + 0x21;
    memcpy(d, buf, size);
    d += size;
    memcpy(d, iend, 8);
    crc = fn_800DC408(fn_80035C94(d + 4, 4));
    memcpy(d + 8, &crc, 4);
    total = (unsigned long)(d + 0xC) - (unsigned long)out;
    if (fn_80271534(&lbl_8054DDE8, lbl_8054DDEC, (short)*(unsigned long*)((char*)lbl_8054E178 + 0x8BC), (short)*(unsigned long*)((char*)lbl_8054E178 + 0x8C0), total, out, 1) == 0) {
        fn_8027161C(&lbl_8054DDE8, lbl_8054DDEC, (short)*(unsigned long*)((char*)lbl_8054E178 + 0x8BC), (short)*(unsigned long*)((char*)lbl_8054E178 + 0x8C0), total, out);
    }
    *(void**)((char*)lbl_8054DDE8 + 0x20) = lbl_8054DDEC;
    fn_800403C4(lbl_804A807C, buf);
    fn_800403C4(lbl_804A807C, out);
}

// ---- 0x800DC408: byte swap of a 32-bit word (out of line; defined after its caller fn_800DC4D8) ----
// fn_800DC408 is called out of line by fn_800DC4D8, so it is defined after its caller.
extern "C" unsigned long fn_800DC408(unsigned long v) {
    unsigned long hi = ((v & 0xFF000000) >> 24) | ((v & 0xFF0000) >> 8);
    unsigned long lo = ((v & 0xFF) << 24) | ((v & 0xFF00) << 8);
    return hi | lo;
}

// ---- 0x800DC74C: script native: photo set-up through fn_800DC70C ----
extern "C" char* fn_800DC74C(char* pc) {
    fn_800DC70C((void*)fn_8007E2C0());
    return pc + 4;
}

// ---- 0x800DC70C: photo object set-up ----
// fn_800DC70C is called out of line by fn_800DC74C, so it is defined after its caller.
extern "C" void fn_800DC70C(void* p) {
    if (*(unsigned long*)((char*)lbl_8054E178 + 0x8CC) != 0) {
        return;
    }
    lbl_8054DDEC = p;
    char* d = (char*)lbl_8054DDE8;
    fn_80282568(lbl_8054E178, *(unsigned long*)(d + 0x8), *(unsigned long*)(d + 0xC), *(unsigned long*)(d + 0x10),
                *(unsigned long*)(d + 0x14), *(unsigned long*)(d + 0x24), (void*)fn_800DC280);
}

// ---- 0x800DC780: photo object set-up with the render callback fn_800DC4D8 ----
extern "C" void fn_800DC780(void* p) {
    if (*(unsigned long*)((char*)lbl_8054E178 + 0x8CC) != 0) {
        return;
    }
    lbl_8054DDEC = p;
    char* d = (char*)lbl_8054DDE8;
    fn_80282568(lbl_8054E178, *(unsigned long*)(d + 0x8), *(unsigned long*)(d + 0xC), *(unsigned long*)(d + 0x10),
                *(unsigned long*)(d + 0x14), *(unsigned long*)(d + 0x24), (void*)fn_800DC4D8);
}

// ---- 0x800DC7C0: script native: photo render set-up through fn_800DC780 ----
extern "C" char* fn_800DC7C0(char* pc) {
    fn_800DC780((void*)fn_8007E2C0());
    return pc + 4;
}

// ---- 0x800DC7F4: script native: four pops into the photo object ----
extern "C" char* fn_800DC7F4(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    long c = fn_8007E2C0();
    long d = fn_8007E2C0();
    fn_80271830(lbl_8054DDE8, d, c, b, a);
    return pc + 4;
}
