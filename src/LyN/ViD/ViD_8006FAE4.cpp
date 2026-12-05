// ViD engine manager (LyN): variable table, callback hash table, RegRef page allocator, render-params pick,
// engine version string. Packet D0091, main.dol 8006FAE4-800711F4.
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

struct K3D_tt_RenderParams { unsigned char b0; unsigned char b1; unsigned char b2; };

class K3D_RenderParamsManager {
public:
    K3D_tt_RenderParams* pt_Get(unsigned long i);
};

// callback node: 0x24 bytes, allocated from the engine heap lbl_804A807C
struct ViD_tt_EngCallback_ {
    void (*fn)(ViD_tt_EngCallback_*, void*);   // +0x00 called as fn(node, data)
    unsigned long type;                        // +0x04 event id
    void* p08;                                 // +0x08 freed by DestroyOneCallBack when flags & 1
    void* p0C;                                 // +0x0C freed when flags & 2
    void* p10;                                 // +0x10 freed when flags & 4
    void* p14;                                 // +0x14 freed when flags & 8
    unsigned long flags;                       // +0x18 (0x20 set: node itself is not freed)
    ViD_tt_EngCallback_* next;                 // +0x1C bucket chain
    MDF* mdf;                                  // +0x20 owner
};

// view of an MDF: flags word at +4, a pointer at +0x18
struct ViD_MDFView { unsigned long w0; unsigned long flags4; char pad8[0x10]; void* p18; };

// RegRef entry (8 bytes): word0 = object or next free index; gen and flags are halfwords
struct ViD_RegRefEntry { unsigned long w0; unsigned short gen; unsigned short flags; };

// RegRef page (0x200C bytes): 0x400 entries, free-list head, used count, next page
struct ViD_RegRefPage {
    ViD_RegRefEntry e[0x400];
    unsigned long freeHead;
    unsigned long count;
    ViD_RegRefPage* next;
};

// variable table entry (16 bytes): w0, pointer, key1, key2
struct ViD_VarEntry { unsigned long w0; unsigned long* ptr; unsigned long key1; unsigned long key2; };

struct ViD_RefAt14 { char pad[0x14]; unsigned long refId; };
struct ViD_RefAt88 { char pad[0x88]; unsigned long refId; };

struct LRPSortView { char pad0[0xC]; unsigned short hw0C; char pad1[0x24 - 0xE]; K3D_tt_RenderParams* params; };

extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_80007368(void* heap);
extern "C" int fn_8003C590(char* dst, const char* fmt, ...);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" long fn_802825D4(char* k3d);
char* STD_strcat(char* dst, const char* src);

extern char lbl_804A807C[0x100];                 // engine heap
extern char* lbl_8054E178;                       // K3D render root

class ViD {
public:
    char pad0000[0x0C];
    char* sub0C;                                 // +0x0C
    char pad0010[0x40AC - 0x10];
    K3D_tt_RenderParams* rp40AC;                 // +0x40AC
    unsigned long flag40B0;                      // +0x40B0
    K3D_tt_RenderParams* rp40B4;                 // +0x40B4
    char pad40B8[0x4D14 - 0x40B8];
    ViD_RegRefPage refRoot;                      // +0x4D14 root RegRef page
    char pad6D20[0x8A14 - 0x6D20];
    ViD_VarEntry varTable[0x100];                // +0x8A14
    unsigned long varCount;                      // +0x9A14
    ViD_tt_EngCallback_* bucket[0x40];           // +0x9A18 callback hash table
    char pad9B18[0x9C1C - 0x9B18];
    unsigned long verNum;                        // +0x9C1C
    unsigned long betaNum;                       // +0x9C20
    unsigned short projVer;                      // +0x9C24
    unsigned char pretest;                       // +0x9C26
    unsigned char beta;                          // +0x9C27
    unsigned long clNum;                         // +0x9C28
    char verStr[0x80];                           // +0x9C2C
    unsigned long flagW;                         // +0x9CAC
    char projName[0x20];                         // +0x9CB0

    void RegVariableTest(unsigned long a, unsigned long b);
    void u32_AddCallback(MDF* mdf, unsigned long idx, void (*fn)(ViD_tt_EngCallback_*, void*),
                         unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                         unsigned long e, unsigned long f);
    void DestroyOneCallBack(ViD_tt_EngCallback_* node);
    void DelCallback(unsigned long h);
    void DelCallback(MDF* m);
    void DelAllCallback();
    void DelAllCallbackByType(unsigned long type);
    void CallCallback(unsigned long ev, void* data);
    long b_OBJCanApply(OBJ* o, unsigned char* p);
    K3D_tt_RenderParams* pt_GetActiverRenderParams(unsigned long);
    void GetEngineVersionInfo();
    ViD_RegRefPage* RegRefGetFreePlace(unsigned long& index, unsigned long& pageNo);
    ViD_RegRefPage* RegRefToTable(unsigned long id, unsigned long& idx);
    void RegRefAdd(OBJ* o);
    void RegRefDel(OBJ* o);
    void RegRefDel(MDF* m);
    OBJ* RegRefGetObj(unsigned long id);
};

extern ViD* lbl_8054DD84;

void ViD::RegVariableTest(unsigned long a, unsigned long b) {
    for (unsigned long i = 0; i < varCount; i++) {
        if (a == varTable[i].key1 && b == varTable[i].key2) {
            *varTable[i].ptr = 0;
            memcpy(&varTable[i], &varTable[varCount - 1], 16);
            varCount--;
            i--;
        } else if (b == varTable[i].w0) {
            memcpy(&varTable[i], &varTable[varCount - 1], 16);
            varCount--;
            i--;
        }
    }
}

void ViD::u32_AddCallback(MDF* mdf, unsigned long idx, void (*fn)(ViD_tt_EngCallback_*, void*),
                          unsigned long a, unsigned long b, unsigned long c, unsigned long d,
                          unsigned long e, unsigned long f) {
    void* hdl = fn_80007368(lbl_804A807C);
    ViD_tt_EngCallback_* node = (ViD_tt_EngCallback_*)fn_800400DC(lbl_804A807C, 0x24, *(unsigned long*)((char*)hdl + 0x24));
    node->type = a;
    node->p08 = (void*)b;
    node->p0C = (void*)c;
    node->p10 = (void*)d;
    node->p14 = (void*)e;
    node->next = bucket[idx];
    node->fn = fn;
    node->flags = f;
    node->mdf = mdf;
    bucket[idx] = node;
}

// fn_8006FC88: push a ready-made node on bucket idx, returns the node
extern "C" ViD_tt_EngCallback_* fn_8006FC88(ViD* self, ViD_tt_EngCallback_* node, unsigned long idx) {
    node->next = self->bucket[idx];
    self->bucket[idx] = node;
    return node;
}

void ViD::DestroyOneCallBack(ViD_tt_EngCallback_* node) {
    if (node->flags & 1) fn_800403C4(lbl_804A807C, node->p08);
    if (node->flags & 2) fn_800403C4(lbl_804A807C, node->p0C);
    if (node->flags & 4) fn_800403C4(lbl_804A807C, node->p10);
    if (node->flags & 8) fn_800403C4(lbl_804A807C, node->p14);
    if (!(node->flags & 0x20)) fn_800403C4(lbl_804A807C, node);
}

void ViD::DelCallback(unsigned long h) {
    for (unsigned long i = 0; i < 0x40; i++) {
        ViD_tt_EngCallback_* node = bucket[i];
        ViD_tt_EngCallback_* prev = 0;
        while (node) {
            if ((unsigned long)node == h) {
                if (prev == 0) bucket[i] = node->next;
                else prev->next = node->next;
                DestroyOneCallBack(node);
                return;
            }
            prev = node;
            node = node->next;
        }
    }
}

void ViD::DelCallback(MDF* m) {
    for (unsigned long i = 0; i < 0x40; i++) {
        ViD_tt_EngCallback_* node = bucket[i];
        ViD_tt_EngCallback_* prev = 0;
        while (node) {
            if (node->mdf == m) {
                if (prev == 0) bucket[i] = node->next;
                else prev->next = node->next;
                ViD_tt_EngCallback_* next = node->next;
                DestroyOneCallBack(node);
                node = next;
            } else {
                prev = node;
                node = node->next;
            }
        }
    }
}

void ViD::DelAllCallback() {
    ViD_tt_EngCallback_* next = 0;
    for (unsigned long i = 0; i < 0x40; i++) {
        while (bucket[i]) {
            ViD_tt_EngCallback_* node = bucket[i];
            next = node->next;
            DestroyOneCallBack(node);
            bucket[i] = next;
        }
    }
}

void ViD::DelAllCallbackByType(unsigned long type) {
    for (unsigned long i = 0; i < 0x40; i++) {
        ViD_tt_EngCallback_* node = bucket[i];
        ViD_tt_EngCallback_* prev = 0;
        while (node) {
            if (node->type == type) {
                if (prev == 0) bucket[i] = node->next;
                else prev->next = node->next;
                ViD_tt_EngCallback_* next = node->next;
                DestroyOneCallBack(node);
                node = next;
            } else {
                prev = node;
                node = node->next;
            }
        }
    }
}

// NONMATCHING: 98% the data pointer is copied to another register before b_OBJCanApply
void ViD::CallCallback(unsigned long ev, void* data) {
    for (unsigned long i = 0; i < 0x40; i++) {
        for (ViD_tt_EngCallback_* node = bucket[i]; node; node = node->next) {
            if (node->type != ev) continue;
            if (ev - 1 <= 1 || ev == 4) {
                if (!b_OBJCanApply((OBJ*)((ViD_MDFView*)node->mdf)->p18, (unsigned char*)data)) continue;
                if (!(((ViD_MDFView*)node->mdf)->flags4 & 2)) continue;
            }
            node->fn(node, data);
        }
    }
    if (ev == 3) DelAllCallbackByType(3);
}

// NONMATCHING: 98% one register differs in the fallback chain (logic identical)
K3D_tt_RenderParams* ViD::pt_GetActiverRenderParams(unsigned long) {
    if (flag40B0 != 0) return rp40AC;
    K3D_tt_RenderParams* r31 = lbl_8054DD84->rp40B4;
    if (r31 == 0) {
        char* s = lbl_8054DD84->sub0C;
        if (s != 0) r31 = *(K3D_tt_RenderParams**)(s + 0x40);
        else r31 = rp40AC;
    }
    ((unsigned char*)r31)[1] = 0;
    unsigned long i = 0;
    unsigned long mask = 1UL << fn_802825D4(lbl_8054E178);
    K3D_RenderParamsManager* mgr = *(K3D_RenderParamsManager**)(lbl_8054E178 + 0x1AAC4);
    K3D_tt_RenderParams* p;
    for (; (p = mgr->pt_Get(i++)) != 0; ) {
        if (!(p->b1 < r31->b1) && (p->b2 & mask)) r31 = p;
    }
    return r31;
}

long LRP_sort(const void* a, const void* b) {
    const LRPSortView* eb = *(LRPSortView* const*)b;
    const LRPSortView* ea = *(LRPSortView* const*)a;
    long d = (long)ea->params->b1 - (long)eb->params->b1;
    if (d != 0) return d;
    return (long)ea->hw0C - (long)eb->hw0C;
}

// NONMATCHING: 99% the format strings sit in this unit's pool, the original shares one pool (addresses only)
void ViD::GetEngineVersionInfo() {
    char tmp[0x80];
    fn_8003C590(tmp, "(Release)");
    fn_8003C590(verStr, "LyN Version %s %03d", tmp, verNum);
    if (betaNum != 0) {
        fn_8003C590(tmp, ".%d", betaNum);
        STD_strcat(verStr, tmp);
    }
    if (beta != 0 && pretest != 0 && flagW != 0) {
        fn_8003C590(tmp, " (PRETEST %d)", pretest);
        STD_strcat(verStr, tmp);
    } else if (beta != 0 || flagW == 0) {
        STD_strcat(verStr, " (BETA)");
    }
    if (projVer != 0) {
        fn_8003C590(tmp, " [Project: %.3s / Version : %03d]", projName, projVer);
        STD_strcat(verStr, tmp);
    }
    if (clNum != 0) {
        fn_8003C590(tmp, " --  CL %d", clNum);
        STD_strcat(verStr, tmp);
    }
}

// ViD::ApplyLRP (80070164, 1632 bytes) and ViD::SetDisplayParams (800707C4, 1088 bytes): not written yet
// (float blend loop with fsel/frsp and K3D render-state struct copies; needs LRP and K3D layouts).

ViD_RegRefPage* ViD::RegRefGetFreePlace(unsigned long& index, unsigned long& pageNo) {
    pageNo = 0;
    ViD_RegRefPage* page = &refRoot;
    ViD_RegRefPage* tail = 0;
    ViD_RegRefPage* pick = 0;
    unsigned long pickNo = 0;
    while (page) {
        if (page->freeHead != 0) {
            index = page->freeHead;
            page->freeHead = page->e[page->freeHead].w0;
            return page;
        }
        if (pick == 0 && page->count < 0x400) {
            pickNo = pageNo;
            pick = page;
        }
        tail = page;
        pageNo++;
        page = page->next;
    }
    if (pick != 0) {
        index = pick->count;
        pick->count = pick->count + 1;
        pageNo = pickNo;
        return pick;
    }
    void* hdl = fn_80007368(lbl_804A807C);
    ViD_RegRefPage* np = (ViD_RegRefPage*)fn_800400DC(lbl_804A807C, 0x200C, *(unsigned long*)((char*)hdl + 0x24));
    memset(np, 0, 0x200C);
    tail->next = np;
    np->count = 2;
    index = 1;
    return np;
}

ViD_RegRefPage* ViD::RegRefToTable(unsigned long id, unsigned long& idx) {
    if (id == 0) return 0;
    unsigned long low = id & 0xFFFF;
    ViD_RegRefPage* page = &refRoot;
    idx = low >> 10;
    unsigned long n = 0;
    while (page && n < idx) {
        page = page->next;
        n++;
    }
    if (page == 0) return 0;
    idx = low - (idx << 10);
    if (idx >= 0x400) return 0;
    if ((id >> 16) == page->e[idx].gen) return page;
    return 0;
}

extern "C" void fn_80070F10(ViD* self, OBJ* o) {
    unsigned long index;
    unsigned long pageNo;
    ViD_RegRefPage* page = self->RegRefGetFreePlace(index, pageNo);
    ViD_RefAt88* ro = (ViD_RefAt88*)o;
    ro->refId = index + (pageNo << 10);
    ro->refId = ro->refId | ((unsigned long)page->e[index].gen << 16);
    page->e[index].flags = 1;
    page->e[index].w0 = (unsigned long)o;
}

void ViD::RegRefAdd(OBJ* o) {
    unsigned long index;
    unsigned long pageNo;
    ViD_RegRefPage* page = RegRefGetFreePlace(index, pageNo);
    ViD_RefAt14* ro = (ViD_RefAt14*)o;
    ro->refId = index + (pageNo << 10);
    ro->refId = ro->refId | ((unsigned long)page->e[index].gen << 16);
    page->e[index].flags = 2;
    page->e[index].w0 = (unsigned long)o;
}

void ViD::RegRefDel(OBJ* o) {
    unsigned long id = ((ViD_RefAt88*)o)->refId;
    if (id == 0) return;
    unsigned long idx;
    ViD_RegRefPage* page = RegRefToTable(id, idx);
    if (page == 0) return;
    if (!(page->e[idx].flags & 1)) return;
    page->e[idx].w0 = page->freeHead;
    page->e[idx].flags = 0;
    page->e[idx].gen++;
    page->freeHead = idx;
}

void ViD::RegRefDel(MDF* m) {
    unsigned long id = ((ViD_RefAt14*)m)->refId;
    if (id == 0) return;
    unsigned long idx;
    ViD_RegRefPage* page = RegRefToTable(id, idx);
    if (page == 0) return;
    if (!(page->e[idx].flags & 2)) return;
    page->e[idx].w0 = page->freeHead;
    page->e[idx].flags = 0;
    page->e[idx].gen++;
    page->freeHead = idx;
}

extern "C" OBJ* fn_80071138(ViD* self, unsigned long id) {
    unsigned long idx;
    ViD_RegRefPage* page = self->RegRefToTable(id, idx);
    if (page == 0) return 0;
    if (!(page->e[idx].flags & 1)) return 0;
    return (OBJ*)page->e[idx].w0;
}

OBJ* ViD::RegRefGetObj(unsigned long id) {
    unsigned long idx;
    ViD_RegRefPage* page = RegRefToTable(id, idx);
    if (page == 0) return 0;
    if (!(page->e[idx].flags & 2)) return 0;
    return (OBJ*)page->e[idx].w0;
}

extern "C" void fn_800711F0() {
}

// __sinit_\ViD_init_cpp (800711F4, 0x48 bytes): static init of SLib_SF; not written, the symbol name is derived
// from the translation unit's file name, which is not this file.
