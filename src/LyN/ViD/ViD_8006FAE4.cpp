// ViD engine manager (LyN): variable table, callback hash table, RegRef page allocator, render-params pick,
// engine version string. Packet D0091, main.dol 8006FAE4-800711F4.
#pragma pool_data on
#pragma readonly_strings on
#include "LyN/lyn.h"

// render-params sub-blocks (offsets inside K3D_tt_RenderParams in brackets)
struct K3D_tt_CullingParams {                  // [0x14] 0x24 bytes
    float farPlane;                            // +0x00 (default 10000)
    float nearPlane;                           // +0x04 (default 0.05)
    float focal;                               // +0x08 (default 100), compared with K3D +0xD30
    float cullDist;                            // +0x0C (default 100000)
    char pad10[0xC];
    float sdw1;                                // +0x1C shadow params
    float sdw2;                                // +0x20
};
struct K3D_tt_Fog_ {                           // [0x38] 0x3C bytes
    unsigned long w00; float f04; float f08; unsigned long color0C;
    float f10; float f14; float f18; float f1C; float f20;
    unsigned long w24; unsigned long w28; unsigned long w2C; unsigned long w30;
    float f34; float f38;
};
struct K3D_tt_WiiGlow { unsigned long w0; unsigned long w4; float f8; float fC; };   // [0x74]
struct K3D_tt_CartoonParams { unsigned long w[14]; };                               // [0x84] 0x38 bytes
struct K3D_tt_WiiParams { unsigned long w0; };                                      // [0xBC]

// render parameters (0xE4 bytes); fn_80285840 is its constructor (fills the defaults)
struct K3D_tt_RenderParams {
    unsigned char b0;                          // +0x00
    unsigned char b1;                          // +0x01 priority (LRP sort key, active pick)
    unsigned char b2;                          // +0x02 view mask
    unsigned char b3;                          // +0x03
    unsigned long bgColor;                     // +0x04 background color
    unsigned long ambient;                     // +0x08
    unsigned long ambient2;                    // +0x0C
    unsigned long color10;                     // +0x10
    K3D_tt_CullingParams culling;              // +0x14
    K3D_tt_Fog_ fog;                           // +0x38
    K3D_tt_WiiGlow glow;                       // +0x74
    K3D_tt_CartoonParams cartoon;              // +0x84
    K3D_tt_WiiParams wii;                      // +0xBC
    float layerAlpha[8];                       // +0xC0 per-layer factor (0 = off, 1 = opaque)
    unsigned char bE0;                         // +0xE0
    unsigned char bE1;                         // +0xE1
};
extern "C" void fn_80285840(K3D_tt_RenderParams* p);            // K3D_tt_RenderParams ctor (defaults)

// The original copies K3D_tt_RenderParams with its compiler-generated copy (scalar members one by one, every
// sub-block as a 2-words-per-iteration block copy); here the generated copy is not inlined, so it is spelled
// out. Word-array views give the block copies (a struct with scalar members would emit an __as__ call).
template <int N> struct RP_Words { unsigned long w[N]; };
#define RP_BLOCK(d, s, m, N) (*(RP_Words<N>*)&(d)->m = *(const RP_Words<N>*)&(s)->m)
#define RP_COPY_HEAD(d, s)     (d)->b0 = (s)->b0; (d)->b1 = (s)->b1; (d)->b2 = (s)->b2; (d)->b3 = (s)->b3;     (d)->bgColor = (s)->bgColor; (d)->ambient = (s)->ambient; (d)->ambient2 = (s)->ambient2;     (d)->color10 = (s)->color10; RP_BLOCK(d, s, culling, 9)
#define RP_COPY_TAIL(d, s)     RP_BLOCK(d, s, glow, 4); RP_BLOCK(d, s, cartoon, 14); RP_BLOCK(d, s, wii, 1); RP_BLOCK(d, s, layerAlpha, 8);     (d)->bE0 = (s)->bE0; (d)->bE1 = (s)->bE1
// assignment: the fog block is copied as a block
#define RP_ASSIGN(d, s) { RP_COPY_HEAD(d, s); RP_BLOCK(d, s, fog, 15); RP_COPY_TAIL(d, s); }
// copy construction: the fog block is copied member by member
#define RP_COPY_FOG(d, s)     (d)->w00 = (s)->w00; (d)->f04 = (s)->f04; (d)->f08 = (s)->f08; (d)->color0C = (s)->color0C;     (d)->f10 = (s)->f10; (d)->f14 = (s)->f14; (d)->f18 = (s)->f18; (d)->f1C = (s)->f1C; (d)->f20 = (s)->f20;     (d)->w24 = (s)->w24; (d)->w28 = (s)->w28; (d)->w2C = (s)->w2C; (d)->w30 = (s)->w30;     (d)->f34 = (s)->f34; (d)->f38 = (s)->f38
#define RP_COPYCT(d, s) { RP_COPY_HEAD(d, s); RP_COPY_FOG(&(d)->fog, &(s)->fog); RP_COPY_TAIL(d, s); }

class K3D_RenderParamsManager {
public:
    K3D_tt_RenderParams* pt_Get(unsigned long i);
    void SetCurrentRenderParam(K3D_tt_RenderParams* p);
};

class K3D {
public:
    void SetDefaultColorAmbiant(unsigned long c);
    void SetDefaultColorAmbiant2(unsigned long c);
    void SetCullingDistance(float d);
    void SetWiiGlowParams(K3D_tt_WiiGlow* p);
    void SetSdwParams(float a, float b);
    void SetCartoonParams(K3D_tt_CartoonParams* p);
    void SetWiiParams(K3D_tt_WiiParams* p);
};

// K3D render root (lbl_8054E178)
class K3D_S : public K3D {
public:
    void RSSetFogParams(K3D_tt_Fog_* fog);
    char pad0000[0x70];
    float layerAlpha[8];                       // +0x70
    char pad0090[0xBC - 0x90];
    unsigned char layerOpaqueMask;             // +0xBC layers with 0 < alpha < 1
    unsigned char layerOffMask;                // +0xBD layers with alpha 0
    char pad00BE[0xC1 - 0xBE];
    unsigned char bC1;                         // +0xC1
    unsigned char bC2;                         // +0xC2
    char pad00C3[0x490 - 0xC3];
    unsigned long mode490;                     // +0x490
    char pad0494[0xD30 - 0x494];
    float focal;                               // +0xD30
    char pad0D34[0x1AAC4 - 0xD34];
    K3D_RenderParamsManager* rpMgr;            // +0x1AAC4
    K3D_tt_RenderParams curParams;             // +0x1AAC8
};

class K3D_Camera {
public:
    void SetNearAndFarPlane(float nearP, float farP);
};

struct K3D_Engine_ { char pad[0x28C]; unsigned long flags28C; char pad290[0x2C0 - 0x290]; unsigned short hw2C0; };
extern K3D_Engine_* lbl_8054E090;
extern K3D_Camera* lbl_8054E194;                 // basic camera

struct ViD_tt_View { char pad0[0x9C]; unsigned long flags; };
class BV_BoundingVolume;
struct LRPBlendStruct;
struct ABGRf_ { float a, b, g, r; };
void ABGR_SetU32(unsigned long* dst, const ABGRf_* c);

class LRP {
public:
    char pad00[4];
    unsigned long flags;                       // +0x04 0x20000..0x100000: channels 0-3, 0x1000000<<k: layers
    char pad08[0x20 - 0x08];
    float factor;                              // +0x20
    K3D_tt_RenderParams* params;               // +0x24
    float ComputeLRPFactor(const MTH_tt_Vector3* v);
    void ApplyBRP(LRPBlendStruct* out, float s) const;
    static void InitBRP(LRPBlendStruct* b, const K3D_tt_RenderParams* src);
    static void MulBRP(LRPBlendStruct* b, float* w);
    static void BlendRenderParameters(K3D_tt_RenderParams* a, const K3D_tt_RenderParams* b, float* w);
};

// blend accumulator: five ABGRf_ colors, then the blended render params (constructed by fn_80285840)
struct LRPBlendStruct {
    ABGRf_ ambient;                            // +0x00
    ABGRf_ ambient2;                           // +0x10
    ABGRf_ bg;                                 // +0x20
    ABGRf_ fogColor;                           // +0x30
    ABGRf_ color10;                            // +0x40
    K3D_tt_RenderParams params;                // +0x50
};

extern "C" void fn_80280094(K3D_S* k, unsigned long c);        // K3D +0x468 = background color
extern "C" void fn_8028009C(K3D_S* k, unsigned long c);        // K3D +0x47C
extern "C" void fn_8028026C(K3D_S* k, float f);                // K3D +0xD30 = focal
extern "C" char* fn_802A2B1C(K3D_Camera* cam);                 // camera matrix
extern "C" void qsort(void* base, unsigned long n, unsigned long size, long (*cmp)(const void*, const void*));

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
extern "C" int sprintf(char* dst, const char* fmt, ...);        // MSL sprintf (0x802AE224); fn_8003C590 is the engine's own
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" long fn_802825D4(char* k3d);
char* STD_strcat(char* dst, const char* src);

extern char lbl_804A807C[0x100];                 // engine heap
extern char* lbl_8054E178;                       // K3D render root

// TOOvector<LRP*, unsigned long, 0>: data, count, max
struct ViD_LRPVector {
    LRP** data;
    unsigned long count;
    unsigned long max;
    void Sort(long (*cmp)(const void*, const void*)) { qsort(data, count, sizeof(LRP*), cmp); }
};

class ViD {
public:
    char pad0000[0x0C];
    char* sub0C;                                 // +0x0C
    char pad0010[0x40AC - 0x10];
    K3D_tt_RenderParams* rp40AC;                 // +0x40AC
    unsigned long flag40B0;                      // +0x40B0
    K3D_tt_RenderParams* rp40B4;                 // +0x40B4
    char pad40B8[0x4BE4 - 0x40B8];
    ViD_LRPVector lrps;                          // +0x4BE4 active LRPs (sorted by LRP_sort)
    unsigned long lrpNeedSort;                   // +0x4BF0
    unsigned long lrpPosValid;                   // +0x4BF4 0: take the camera position
    MTH_tt_Vector3 lrpPos;                       // +0x4BF8 position the LRP factors are computed at
    char pad4C04[0x4D14 - 0x4C04];
    ViD_RegRefPage refRoot;                      // +0x4D14 root RegRef page
    char pad6D20[0x85E0 - 0x6D20];
    unsigned long bgColor85E0;                   // +0x85E0 background color used when K3D mode is 1
    char pad85E4[0x8A00 - 0x85E4];
    unsigned long w8A00;                         // +0x8A00 0: set K3D engine flag 1
    char pad8A04[4];
    unsigned long w8A08;                         // +0x8A08 K3D engine flags 2 and 4
    char pad8A0C[0x8A14 - 0x8A0C];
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
    void ApplyLRP(K3D_tt_RenderParams* rp, const K3D_tt_RenderParams* def);
    void SetDisplayParams(ViD_tt_View* view, unsigned long noCartoon);
    void RenderViewAssign(ViD_tt_View* view);
    void UpdateObjectsBVChange(BV_BoundingVolume* bv);
    void GetEngineVersionInfo();
    ViD_RegRefPage* RegRefGetFreePlace(unsigned long& index, unsigned long& pageNo);
    ViD_RegRefPage* RegRefToTable(unsigned long id, unsigned long& idx);
    void RegRefAdd(OBJ* o);
    void RegRefDel(OBJ* o);
    void RegRefDel(MDF* m);
    OBJ* RegRefGetObj(unsigned long id);
};

extern ViD* lbl_8054DD84;
// ViD::b_OBJCanApply(OBJ*, unsigned char*): the second argument is unused by the callee and the callers never set r5, so
// it is called through its mangled symbol with the two real arguments (as in DYN_800A42C4.cpp).
extern "C" long b_OBJCanApply__3ViDFP3OBJPUc(ViD* self, OBJ* o);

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

void ViD::CallCallback(unsigned long ev, void* data) {
    for (unsigned long i = 0; i < 0x40; i++) {
        for (ViD_tt_EngCallback_* node = bucket[i]; node; node = node->next) {
            if (node->type != ev) continue;
            if (ev - 1 <= 1 || ev == 4) {
                if (!b_OBJCanApply__3ViDFP3OBJPUc(this, (OBJ*)((ViD_MDFView*)node->mdf)->p18)) continue;
                if (!(((ViD_MDFView*)node->mdf)->flags4 & 2)) continue;
            }
            node->fn(node, data);
        }
    }
    if (ev == 3) DelAllCallbackByType(3);
}

// The fallback chain is one ternary (`r = r ? r : ...`): it gives the target's `beq body; b end` block order.
K3D_tt_RenderParams* ViD::pt_GetActiverRenderParams(unsigned long) {
    if (flag40B0 != 0) return rp40AC;
    K3D_tt_RenderParams* r31 = lbl_8054DD84->rp40B4;
    char* s;
    r31 = r31 ? r31 : ((s = lbl_8054DD84->sub0C) != 0 ? *(K3D_tt_RenderParams**)(s + 0x40) : rp40AC);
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

// NONMATCHING: 99.4% logic verified (strings checked), instruction-for-instruction identical; the format strings sit in this file's pool (base ...rodata.0) while
// the target addresses them from the label lbl_80426618 (+0x74.. : the unit's pool starts in an earlier function of another file)
void ViD::GetEngineVersionInfo() {
    char tmp[0x80];
    sprintf(tmp, "(Release)");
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

#define MTH_M_f32_Max(a, b) __fsel((a) - (b), (a), (b))

// Blend the active LRPs (local render parameters, sorted by priority) into rp: one pass per priority group,
// each group weighted by what the higher groups left over (0x20000..0x100000: the 4 color channels, 0x1000000 << k:
// the 8 layers); then rp keeps 1 - (max coverage) of its original value.
// The `def` argument is not used. The camera-position copy is the MTH_M_VecCopy asm with a `register float`
// temporary: the lyn.h macro names f0, which keeps f0 out of the allocator for the whole function.
// The emptiness test reads the count volatile: the target reloads it for qsort instead of reusing the compared value. The
// channel tests are `flags & mask & BIT` (hoisted masks in ascending registers) and the layer test goes through a named
// `bit` temporary.
void ViD::ApplyLRP(K3D_tt_RenderParams* rp, const K3D_tt_RenderParams* def) {
    LRPBlendStruct blend;
    fn_80285840(&blend.params);
    if (*(volatile unsigned long*)&lrps.count != 0) {
    if (lrpNeedSort != 0) lrps.Sort(LRP_sort);
    lrpNeedSort = 0;
    K3D_tt_RenderParams orig;
    float left[12];
    float cover[12];
    float sum[12];
    float total[12];
    unsigned long j;
    unsigned long i;
    unsigned long start;
    unsigned long n;
    unsigned long mask;
    RP_COPYCT(&orig, rp);
    LRP::InitBRP(&blend, rp);
    for (j = 0; j < 12; j++) {
        cover[j] = 0.0f;
        left[j] = 1.0f;
        total[j] = 0.0f;
    }
    LRP::BlendRenderParameters(rp, &blend.params, left);
    mask = 0xFF1E0000;
    if (lrpPosValid == 0) {
        register const MTH_tt_Vector3* camPos = (MTH_tt_Vector3*)(fn_802A2B1C(lbl_8054E194) + 0x30);
        register MTH_tt_Vector3* dst = &lrpPos;
        register float t;
        asm {
            psq_l t, 0(camPos), 0, 0
            psq_st t, 0(dst), 0, 0
            psq_l t, 8(camPos), 1, 0
            psq_st t, 8(dst), 1, 0
        }
    }
    lrpPosValid = 0;
    n = lrps.count;
    i = 0;
    while (i < n) {
        start = i;
        unsigned char prio = lrps.data[i]->params->b1;
        for (j = 0; j < 12; j++) {
            left[j] *= 1.0f - cover[j];
            cover[j] = 0.0f;
            sum[j] = 0.0f;
        }
        for (; i < n; i++) {
            LRP* l = lrps.data[i];
            if (prio != l->params->b1) break;
            l->factor = l->ComputeLRPFactor(&lrpPos);
            if (l->flags & mask & 0x20000) {
                cover[0] = MTH_M_f32_Max(cover[0], l->factor);
                sum[0] += l->factor;
            }
            if (l->flags & mask & 0x40000) {
                cover[1] = MTH_M_f32_Max(cover[1], l->factor);
                sum[1] += l->factor;
            }
            if (l->flags & mask & 0x80000) {
                cover[2] = MTH_M_f32_Max(cover[2], l->factor);
                sum[2] += l->factor;
            }
            if (l->flags & mask & 0x100000) {
                cover[3] = MTH_M_f32_Max(cover[3], l->factor);
                sum[3] += l->factor;
            }
            for (unsigned long k = 0; k < 8; k++) {
                unsigned long bit = mask & (0x1000000 << k);
                if (bit & l->flags) {
                    cover[4 + k] = MTH_M_f32_Max(cover[4 + k], l->factor);
                    sum[4 + k] += l->factor;
                }
            }
        }
        for (j = 0; j < 12; j++) {
            if (sum[j] > 0.0f) sum[j] = (0.0f == sum[j]) ? 0.0f : __fres(sum[j]);
            total[j] = MTH_M_f32_Max(cover[j], total[j]);
        }
        LRP::InitBRP(&blend, rp);
        for (; start < i; start++) {
            LRP* l = lrps.data[start];
            l->ApplyBRP(&blend, l->factor);
            if (1.0f == l->factor) {
                blend.params.bE0 |= l->params->bE0;
                blend.params.bE1 |= l->params->bE1;
            }
        }
        LRP::MulBRP(&blend, sum);
        ABGR_SetU32(&blend.params.ambient, &blend.ambient);
        ABGR_SetU32(&blend.params.ambient2, &blend.ambient2);
        ABGR_SetU32(&blend.params.bgColor, &blend.bg);
        ABGR_SetU32(&blend.params.fog.color0C, &blend.fogColor);
        ABGR_SetU32(&blend.params.color10, &blend.color10);
        LRP::BlendRenderParameters(rp, &blend.params, left);
        if (cover[0] >= 1.0f) mask &= ~0x20000;
        if (cover[1] >= 1.0f) mask &= ~0x40000;
        if (cover[2] >= 1.0f) mask &= ~0x80000;
        if (cover[3] >= 1.0f) mask &= ~0x100000;
        for (unsigned long k = 0; k < 8; k++) {
            if (cover[4 + k] >= 1.0f) mask &= ~(0x1000000 << k);
        }
        if (mask == 0) break;
    }
    for (j = 0; j < 12; j++) total[j] = 1.0f - total[j];
    LRP::BlendRenderParameters(rp, &orig, total);
    }
}

// Install the active render params of a view into K3D (copy, LRP blend, then every K3D setter).
void ViD::SetDisplayParams(ViD_tt_View* view, unsigned long noCartoon) {
    RenderViewAssign(view);
    long useCull = (view->flags & 0x20010) == 0;
    K3D_tt_RenderParams* src = pt_GetActiverRenderParams(0);
    K3D_Engine_* e;
    e = lbl_8054E090;
    if (w8A00 == 0) e->flags28C |= 1;
    else e->flags28C &= ~1;
    e = lbl_8054E090;
    if (w8A08 != 0) e->flags28C |= 2;
    else e->flags28C &= ~2;
    e = lbl_8054E090;
    if (w8A08 != 0) e->flags28C |= 4;
    else e->flags28C &= ~4;
    e = lbl_8054E090;
    if (useCull) e->flags28C |= 8;
    else e->flags28C &= ~8;
    K3D_tt_RenderParams* d = &((K3D_S*)lbl_8054E178)->curParams;
    RP_ASSIGN(d, src);
    ApplyLRP(&((K3D_S*)lbl_8054E178)->curParams, src);
    K3D_tt_RenderParams* rp = &((K3D_S*)lbl_8054E178)->curParams;
    ((K3D_S*)lbl_8054E178)->SetDefaultColorAmbiant(rp->ambient);
    ((K3D_S*)lbl_8054E178)->SetDefaultColorAmbiant2(rp->ambient2);
    fn_8028009C((K3D_S*)lbl_8054E178, rp->color10);
    ((K3D_S*)lbl_8054E178)->layerOffMask = 0;
    ((K3D_S*)lbl_8054E178)->layerOpaqueMask = 0;
    ((K3D_S*)lbl_8054E178)->bC1 = rp->bE0;
    ((K3D_S*)lbl_8054E178)->bC2 = rp->bE1;
    for (unsigned long i = 0; i < 8; i++) {
        if (0.0f == rp->layerAlpha[i]) {
            ((K3D_S*)lbl_8054E178)->layerOffMask = ((K3D_S*)lbl_8054E178)->layerOffMask | (1 << i);
        } else if (1.0f != rp->layerAlpha[i]) {
            ((K3D_S*)lbl_8054E178)->layerOpaqueMask = ((K3D_S*)lbl_8054E178)->layerOpaqueMask | (1 << i);
        }
        ((K3D_S*)lbl_8054E178)->layerAlpha[i] = rp->layerAlpha[i];
    }
    ((K3D_S*)lbl_8054E178)->RSSetFogParams(&rp->fog);
    if (((K3D_S*)lbl_8054E178)->mode490 != 1) {
        if (lbl_8054DD84->sub0C != 0 && (view->flags & 0x10)) {
            fn_80280094((K3D_S*)lbl_8054E178, 0xAAAAAA);
        } else {
            fn_80280094((K3D_S*)lbl_8054E178, rp->bgColor);
        }
        lbl_8054E194->SetNearAndFarPlane(rp->culling.nearPlane, rp->culling.farPlane);
    } else {
        fn_80280094((K3D_S*)lbl_8054E178, bgColor85E0);
    }
    if (useCull) {
        ((K3D_S*)lbl_8054E178)->SetCullingDistance(rp->culling.cullDist);
    } else {
        ((K3D_S*)lbl_8054E178)->SetCullingDistance(100000.0f);
    }
    if (((K3D_S*)lbl_8054E178)->focal != rp->culling.focal && lbl_8054E090->hw2C0 == 0) {
        fn_8028026C((K3D_S*)lbl_8054E178, rp->culling.focal);
        UpdateObjectsBVChange(0);
    }
    ((K3D_S*)lbl_8054E178)->rpMgr->SetCurrentRenderParam(rp);
    ((K3D_S*)lbl_8054E178)->SetWiiGlowParams(&rp->glow);
    ((K3D_S*)lbl_8054E178)->SetSdwParams(rp->culling.sdw1, rp->culling.sdw2);
    if (noCartoon == 0) ((K3D_S*)lbl_8054E178)->SetCartoonParams(&rp->cartoon);
    ((K3D_S*)lbl_8054E178)->SetWiiParams(&rp->wii);
}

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

// Global sound-library object of this unit (class SLib_S, 0xA6C bytes, .bss lbl_804AB9E4). Its constructor is
// 0x801E4338 (fn_801E4338, still unnamed: R4 __ct__6SLib_SFv) and its destructor __dt__6SLib_SFv (0x8007123C,
// the weak instance right after this unit's initializer, not in this packet) are only declared here. Defining
// the object makes the compiler emit the unit's static initializer __sinit_\ViD_init_cpp (0x800711F4):
// ctor call + __register_global_object(obj, dtor, chain lbl_804AB9D8).
// NOTE: `check` scores the compiler's initializer (named __sinit_\ViD_8006FAE4_cpp here) against the target
// __sinit_\ViD_init_cpp through tools/sinit_map.json: 99.2%, identical code; only two symbol NAMES differ: the ctor
// callee (__ct__6SLib_SFv here, fn_801E4338 in config/symbols.txt until it is renamed) and the compiler's chain
// record (@952 here, lbl_804AB9D8 in the target). With both names applied to the target the sinit is 100% exact.
class SLib_S {
public:
    SLib_S();
    ~SLib_S();
    char pad[0xA6C];
};
SLib_S lbl_804AB9E4;
