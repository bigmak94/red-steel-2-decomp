// Script universe: SCR_b_Init and the engine table registration, SCR global library loading, trigger and signal
// records, universe create/destroy, the IFV setters and the script-VM ComLinkChannel class, main.dol 0x800CD198-
// 0x800CE744 (packet D0529, part of a larger TU).
#include "LyN/lyn.h"

struct SCR;
struct SCR_tt_Model_;
struct SCR_tt_Var_;
struct SCR_tt_Trigger_;
struct SCR_tt_Signal_;
struct SCR_tt_ProcedureList_;
struct SCR_tt_ComLinkChannel_;
struct ViD_tt_Stock_;
struct BIG;
struct STR2_tdst_Data_;

extern char lbl_804A807C[0x480];                 // engine heap
extern char lbl_804B2758[0x1e8];                 // SCR universe object: entry table at +0x1AC, zeroed block +0x190, vector +0x1D4
extern char lbl_804B2768[0x180];                 // SCR instance used by the universe (b_CreateUniverseInstance / DestroyCommon)
extern char lbl_804B2904[0x28];                  // rank table (keyed by id)
extern void* lbl_8054DDF0;                       // SCR universe memory block (0x23820 bytes)
extern void* lbl_8054DDE8;                       // SCR allocation made by fn_80271370
extern BIG* lbl_8054DD80;                        // BIG file (script data archive)
extern char STR2_gt_Data[0x58];                  // STR2 data block
extern char lbl_804AEF48[];                      // ComLinkChannel arrays (destroyed with __destroy_arr)
extern char lbl_804B0B58[];

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_802A5A10(void* p);
extern "C" void fn_80025884(void* self);
extern "C" void fn_80025044(void* self, long flag);
extern "C" void fn_800258C0(void* self, unsigned long a, unsigned long b, long c);
extern "C" void fn_80025B18(void* self, unsigned long id, void* entry);
extern "C" void fn_80025A9C(void* table, unsigned long id, unsigned long* out);
extern "C" unsigned long fn_8002CCDC(void* h, long kind, long flags, long pad);
extern "C" void fn_8002D81C(void* dst, void* cur, unsigned long size, unsigned long kind, unsigned long flags);
extern "C" void fn_80020688();
extern "C" void fn_800D0284();
extern "C" void* fn_80271370(unsigned long size);
extern "C" void fn_801A9998(unsigned long size);
extern "C" void __destroy_arr(void* p, void* dtor, unsigned long size, unsigned long count);
extern "C" void __dt__22SCR_tt_ComLinkChannel_Fv(void* self, short flag);
void SCR_InitStack();
void SCR_SFCreate();
void SCR_ComFirstInit();
void STR2_Init(STR2_tdst_Data_* d);
unsigned long CFG_GetKey(const char* key, unsigned long* out);
void MEM_M_PushExt(unsigned long v);
void MEM_M_PopExt();
void SCR_VirtualReallocCache(SCR_tt_Model_* m);
void SCR_eval_TYPE_4(unsigned long* p);
void SCR_eval_TYPE_string(unsigned long* p);
void SCR_eval_TYPE_4X2(unsigned long* p);
void SCR_eval_TYPE_4X3(unsigned long* p);
void SCR_eval_TYPE_4X4(unsigned long* p);
void SCR_eval_TYPE_vector(unsigned long* p);
void SCR_eval_TYPE_vector4(unsigned long* p);
void SCR_eval_TYPE_stock(unsigned long* p);
void SCR_eval_TYPE_trigger(unsigned long* p);
void SCR_eval_TYPE_rule(unsigned long* p);
void SCR_eval_TYPE_comlinkid(unsigned long* p);
void SCR_eval_TYPE_signal(unsigned long* p);
void SCR_eval_TYPE_matrix44(unsigned long* p);
void SCR_eval_TYPE_dynarray(unsigned long* p);
void SCR_eval_TYPE_datasetref(unsigned long* p);
void SCR_eval_TYPE_Buffer(unsigned long* p);
void SCR_eval_TYPE_FixedBuffer(unsigned long* p);

// heap allocation with the heap's default pool word (heap info +0x24)
static inline void* SCR_HeapAlloc(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
}

// TOOvector {data, count, max}: 12 bytes
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U maxSize;
    int SetMaxSize(U n);
};
extern TOOvector<SCR_tt_Model_*, unsigned long, 0> lbl_804B292C;   // pointer list of the defragmentation pass

// ---- 0x800CE298: TOOvector<SCR_tt_Model_*, Ul, 0>::SetMaxSize(unsigned long) ---------------------------------
template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != maxSize) {
        if (count > n) {
            count = n;
        }
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * 4);
        if (n != 0 && p == 0) {
            return 0;
        }
        data = p;
        maxSize = n;
    }
    return 1;
}

// script variable block (the parts used here)
struct SCR_tt_Var_ {
    unsigned long count;             // +0x00
    char pad04[0x0C];
    unsigned long stride;            // +0x10
    char pad14[0x0C];
    unsigned char* buf;              // +0x20
};

// procedure list entry: 0x14 bytes, the node list is at +0x04, flags (u16) at +0x0A
struct SCR_tt_ProcEntry_ {
    SCR_tt_Var_* vars;               // +0x00
    unsigned long* nodes;            // +0x04
    char pad08[0x02];
    unsigned short flags;            // +0x0A
    void* pC;                        // +0x0C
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

// signal record: 0x54 bytes
struct SCR_tt_Signal_ {
    unsigned long w00;               // +0x00 (fn_8002CCDC)
    char b04[0x40];                  // +0x04 (fn_8002D81C window)
    unsigned long w44;               // +0x44
    unsigned long w48;               // +0x48
    unsigned long w4C;               // +0x4C
    unsigned long w50;               // +0x50
};

// trigger record: 0xE0 bytes, the stock (ViD block) at +0x54
struct SCR_tt_Trigger_ {
    char p00[0x54];
    char stock[0x8C];
};

// universe entry handler: {function, id, kind}, 12 bytes
struct SCR_tt_Handler_ {
    void* fn;
    unsigned long id;
    unsigned long kind;
};

struct ViD {
    static void ResetStock(ViD_tt_Stock_* stock);
    static void* LoadStock(ViD_tt_Stock_* stock, void* cur);
    static void ResolveStock(BIG* b, ViD_tt_Stock_* stock, unsigned long flags, char* pc);
};

struct SCR {
    char p000[0x110];
    long iv110[4];                   // +0x110
    float fv120[4];                  // +0x120
    MTH_tt_Vector3 vv130[4];         // +0x130
    static void ResolveNodes(unsigned long* nodes, SCR_tt_Model_* m, unsigned long flags);
    static void ResolveSignal(SCR_tt_Signal_* s, unsigned long id, char* pc);
    static void ResetTrigger(SCR_tt_Trigger_* t);
    static void* LoadSignal(SCR_tt_Signal_* s, void* cur);
    static void LoadTrigger(SCR_tt_Trigger_* t, void* cur);
    static void ResolveTrigger(SCR_tt_Trigger_* t, unsigned long id, char* pc);
    static void MemoryDefragmentation();
    void IFVSeti(long idx, long v);
    void IFVSetf(long idx, float v);
    void IFVSetv(long idx, MTH_tt_Vector3* v);
    long b_CreateUniverseInstance(unsigned long id);
    void DestroyCommon();
};

// the script-VM ComLinkChannel: 0x38 bytes, a sub-object at +0x18
struct SCR_tt_ComLinkChannel_ {
    char pad[0x38];
    SCR_tt_ComLinkChannel_();
    ~SCR_tt_ComLinkChannel_();
    static void operator delete(void* p) { fn_802A5A10(p); }
};

// ---- 0x800CD198: SCR_tt_ComLinkChannel_::SCR_tt_ComLinkChannel_() ---------------------------------------
SCR_tt_ComLinkChannel_::SCR_tt_ComLinkChannel_() {
    fn_80025884((char*)this + 0x18);
}

// ---- 0x800CD1CC: SCR_tt_ComLinkChannel_::~SCR_tt_ComLinkChannel_() (deleting) ---------------------------------
SCR_tt_ComLinkChannel_::~SCR_tt_ComLinkChannel_() {
    char* sub = (char*)this + 0x18;
    if (sub != 0) {
        fn_80025044(sub, 0);
    }
}

// 0x800CD22C / 0x800CD248 (__arraydtor$53541 / $53551): compiler-generated array destructors of the two
// SCR_tt_ComLinkChannel_ tables (__destroy_arr(base, __dt__22SCR_tt_ComLinkChannel_Fv, 0x38, 0x80)). Not written
// here: the compiler emits them from the table definitions in PAR_800CC730.cpp (same TU, SCR_com.cpp), where they
// come out instruction-identical to the target but named __arraydtor$550 / $552 (compiler counter).

// ---- 0x800CD264: SCR::IFVSeti(long, long) -----------------------------------------------------------------
void SCR::IFVSeti(long idx, long v) {
    if (idx >= 4) {
        return;
    }
    iv110[idx] = v;
}

// ---- 0x800CD27C: SCR::IFVSetf(long, float) ----------------------------------------------------------------
void SCR::IFVSetf(long idx, float v) {
    if (idx >= 4) {
        return;
    }
    fv120[idx] = v;
}

// ---- 0x800CD294: SCR::IFVSetv(long, MTH_tt_Vector3*) ------------------------------------------------------
void SCR::IFVSetv(long idx, MTH_tt_Vector3* v) {
    if (idx >= 4) {
        return;
    }
    MTH_M_VecCopy(&vv130[idx], v);
}

// ---- 0x800CD2B8: SCR_b_Init() ----------------------------------------------------------------------------
long SCR_b_Init() {
    char* u = lbl_804B2758;
    SCR_InitStack();
    if (lbl_8054DDF0 == 0) {
        lbl_8054DDF0 = fn_800400DC(lbl_804A807C, 0x23820, 0x10000000);
    }
    fn_800258C0(u + 0x1ac, 12, 100, 0);
    SCR_SFCreate();
    lbl_8054DDE8 = fn_80271370(100);
    fn_801A9998(100);
    STR2_Init((STR2_tdst_Data_*)STR2_gt_Data);
    {
        unsigned long id = 0x10000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x20000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 4;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x30000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 4;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x90000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0xa0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0xb0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x140000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 4;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x150000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x160000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_vector;
        h.id = id;
        h.kind = 0x10;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x170000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_string;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x180000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 2;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x190000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 6;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x1a0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 7;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x1b0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x1c0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 4;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x1d0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_stock;
        h.id = id;
        h.kind = 0x10;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x1e0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 4;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x1f0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 2;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x200000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x210000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 2;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x220000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x230000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x280000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x290000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x2a0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x2b0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x2c0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x2d0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x2e0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x2f0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x300000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x310000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_trigger;
        h.id = id;
        h.kind = 0x10;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x330000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x340000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_rule;
        h.id = id;
        h.kind = 0x10;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x350000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x360000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x370000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 2;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x3b0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_comlinkid;
        h.id = id;
        h.kind = 0x10;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x3c0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_signal;
        h.id = id;
        h.kind = 0x10;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x3d0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 4;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x3e0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_matrix44;
        h.id = id;
        h.kind = 0x10;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x3f0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x400000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x410000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x430000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4X2;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x440000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4X3;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x450000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4X4;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x460000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_vector4;
        h.id = id;
        h.kind = 0x10;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x470000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x480000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x490000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x4a0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 2;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x4b0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x4c0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 2;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x4d0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_dynarray;
        h.id = id;
        h.kind = 0x10;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x4e0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x4f0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x500000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x510000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x520000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x530000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x540000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x550000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_datasetref;
        h.id = id;
        h.kind = 0x10;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x560000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x570000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x580000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x590000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x5a0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 4;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x5b0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 4;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x5c0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x5d0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x5e0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x5f0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_string;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x600000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x610000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x620000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x630000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x640000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_Buffer;
        h.id = id;
        h.kind = 0x10;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x650000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4X2;
        h.id = id;
        h.kind = 0x10;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x660000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x670000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&fn_800D0284;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x680000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 0;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x690000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_4;
        h.id = id;
        h.kind = 2;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    {
        unsigned long id = 0x6a0000;
        SCR_tt_Handler_ h;
        memset(&h, 0, 12);
        h.fn = (void*)&SCR_eval_TYPE_FixedBuffer;
        h.id = id;
        h.kind = 0x10;
        fn_80025B18(u + 0x1ac, h.id, &h);
    }
    memset(lbl_8054DDF0, 0, 0x23820);
    memset(u + 0x190, 0, 0x10);
    SCR_ComFirstInit();
    ((TOOvector<SCR_tt_Model_*, unsigned long, 0>*)(u + 0x1d4))->SetMaxSize(0x12c);
    return 1;
}

// ---- 0x800CE318: SCR::MemoryDefragmentation() ------------------------------------------------------------
void SCR::MemoryDefragmentation() {
    MEM_M_PushExt(1);
    for (unsigned long i = 0; i < lbl_804B292C.count; i++) {
        SCR_VirtualReallocCache(lbl_804B292C.data[i]);
    }
    MEM_M_PopExt();
}

// ---- 0x800CE37C: SCR_u32_GetRankID(unsigned long) --------------------------------------------------------
unsigned long SCR_u32_GetRankID(unsigned long id) {
    unsigned long out;
    fn_80025A9C(lbl_804B2904, id, &out);
    return out == 0xFFFFFFFF ? 0 : out;
}

// ---- 0x800CE3C0: fn_800CE3C0 (same body as SCR_u32_GetRankID) ---------------------------------------------
extern "C" unsigned long fn_800CE3C0(unsigned long id) {
    unsigned long out;
    fn_80025A9C(lbl_804B2904, id, &out);
    return out == 0xFFFFFFFF ? 0 : out;
}

// ---- 0x800CE404: SCR_InitGlobalLibrary(SCR_tt_ProcedureList_*) -------------------------------------------
void SCR_InitGlobalLibrary(SCR_tt_ProcedureList_* l) {
    if (l->vars != 0 && l->vars->stride != 0) {
        l->p10 = (void**)SCR_HeapAlloc(4);
        l->p14 = (void**)SCR_HeapAlloc(4);
        *l->p10 = SCR_HeapAlloc(l->vars->stride);
        memset(*l->p10, 0, l->vars->stride);
        *l->p14 = SCR_HeapAlloc(l->vars->stride);
        memset(*l->p14, 0, l->vars->stride);
        if (l->vars->buf != 0) {
            memcpy(*l->p10, l->vars->buf, l->vars->stride);
        } else {
            memset(*l->p10, 0, l->vars->stride);
        }
    }
    for (unsigned long j = 0; j < l->count; j++) {
        SCR_tt_ProcEntry_* e = (SCR_tt_ProcEntry_*)((char*)l->entries + j * 0x14);
        unsigned short fl = e->flags;
        unsigned long* nodes = e->nodes;
        e->flags = fl | 4;
        SCR::ResolveNodes(nodes, 0, 0);
    }
}

// ---- 0x800CE584: SCR::ResetTrigger(SCR_tt_Trigger_*) -----------------------------------------------------
void SCR::ResetTrigger(SCR_tt_Trigger_* t) {
    memset(t, 0, 0x54);
    ViD::ResetStock((ViD_tt_Stock_*)((char*)t + 0x54));
}

// ---- 0x800CE5C0: SCR::LoadTrigger(SCR_tt_Trigger_*, void*) -----------------------------------------------
void SCR::LoadTrigger(SCR_tt_Trigger_* t, void* cur) {
    void* c = SCR::LoadSignal((SCR_tt_Signal_*)t, cur);
    ViD::LoadStock((ViD_tt_Stock_*)((char*)t + 0x54), c);
}

// ---- 0x800CE5F8: SCR::ResolveTrigger(SCR_tt_Trigger_*, unsigned long, char*) -----------------------------
void SCR::ResolveTrigger(SCR_tt_Trigger_* t, unsigned long id, char* pc) {
    SCR::ResolveSignal((SCR_tt_Signal_*)t, id, pc);
    ViD::ResolveStock(lbl_8054DD80, (ViD_tt_Stock_*)((char*)t + 0x54), id, pc);
}

// ---- 0x800CE640: SCR::LoadSignal(SCR_tt_Signal_*, void*) -------------------------------------------------
void* SCR::LoadSignal(SCR_tt_Signal_* s, void* cur) {
    void* ref = cur;
    s->w00 = fn_8002CCDC(&ref, 2, 0, 0);
    fn_8002D81C(s->b04, &ref, 0x40, 2, 0);
    s->w44 = fn_8002CCDC(&ref, 2, 0, 0);
    s->w48 = fn_8002CCDC(&ref, 2, 0, 0);
    s->w4C = 0;
    s->w50 = 0;
    return ref;
}

// ---- 0x800CE6DC: SCR_b_CreateUniverse() ------------------------------------------------------------------
void SCR_b_CreateUniverse() {
    unsigned long key = CFG_GetKey("SCR_Universe", 0);
    ((SCR*)lbl_804B2768)->b_CreateUniverseInstance(key);
}

// ---- 0x800CE718: fn_800CE718 (SCR_DestroyUniverse) -------------------------------------------------------
extern "C" void fn_800CE718() {
    ((SCR*)lbl_804B2768)->DestroyCommon();
    fn_80020688();
}
