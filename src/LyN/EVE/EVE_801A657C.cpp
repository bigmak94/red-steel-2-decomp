// EVE / SCR_IADll (in-game AI dll loader) and SDP (script data point) functions, 0x801A657C-0x801A6FF8.
#include "LyN/lyn.h"

struct RSOModule;
struct LOA_tt_Ref { char pad00[4]; unsigned long f4; void* f8; };
typedef void (*IADllFn)();

// Vector (TOOvector-like) used by the records: data, element stride, capacity, size.
// Dummy polymorphic classes: virtual slot n sits at byte offset 8 + 4*n of the vtable.
struct IADllObj { virtual void v0(); virtual long v1(); virtual void v2(); virtual void v3(float); };
struct SDPMgr { virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3(); virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7(void*); };
struct SDP;
struct SDPVirt {                        // vptr only (4 bytes); slot 0 (0x08) = dtor, slot 25 (0x6c) = Duplicate
    virtual void f0(long flags);
    virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6();
    virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12();
    virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18();
    virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
    virtual SDP* f25(OBJ* obj, MDF* mdf);
};

struct SRC_IADll_Vec { void* data; unsigned long stride; unsigned long cap; unsigned long size; };

struct SCR_IADll {                       // 0x10 bytes used
    char pad00[4];
    void* unk04;
    void (*unk08)(void*);                // unload callback, called with unk0c
    void* unk0c;                         // owned object (vtable slot 0x0c = Apply, 0x14 = fn_801A65D0)
    void CompleteAIUnload();
    long Apply();
};

struct SRC_IADll_Record {               // stride 0xA4 inside SCR_IADll_Manager
    char name[0x80];                    // name[0] cleared by Init
    RSOModule* module;                  // 0x80
    IADllFn init;                       // 0x84  IADll_Init
    IADllFn shutdown;                   // 0x88  IADll_Shutdown
    unsigned long count;                // 0x8C  number of SCR_IADll in dlls
    SRC_IADll_Vec dlls;                 // 0x90  vector of SCR_IADll*
    char pad_a0[4];
    void Init();
    void Remove(SCR_IADll* dll);
    void RemoveAll();
};

struct SCR_IADll_Manager {              // singleton; the vector of SRC_IADll_Record
    SRC_IADll_Vec vec;
    char pad10[4];
    static SCR_IADll_Manager* oGet();
    RSOModule* LoadDll(const char* name, SCR_IADll* dll);
    void UnLoadDll(RSOModule* mod, SCR_IADll* dll);
};

struct SDP : SDPVirt {                  // 0x3C bytes, pool allocated from lbl_804A807C
    char pad04[0x0a - 0x04];
    short unk0a;                        // 0x0a
    char pad0c[0x18 - 0x0c];
    OBJ* unk18;                         // 0x18
    char pad1c[4];
    void* ref20;                        // 0x20
    unsigned long unk24;                // 0x24
    unsigned long activator;            // 0x28
    float r2c;                          // 0x2c
    float r30;                          // 0x30
    long mode34;                        // 0x34
    long flag38;                        // 0x38
    void Reinit();
    void AfterLoading();
    long Load(OBJ* obj, unsigned long a, void** out);
    unsigned long po_ResolveActivator(unsigned long u) const;
    SDP* po_GetNewInstance(OBJ* obj, MDF* mdf);
    static SDP* spo_GetNewSDPInstance(OBJ* obj, MDF* mdf);
    void Destroy(unsigned long a, unsigned long b);
    SDP* po_Duplicate(OBJ* src, unsigned long ul, MDF* mdf);
    void ChangeReference(OBJ* oldo, OBJ* newo);
    static void* p_Callback_LoadSDP(LOA_tt_Ref* ref);
};

typedef void* (*LoaCb)(LOA_tt_Ref*);


extern char lbl_8044E968[0xF8];          // SDP vtable
extern char lbl_804A807C[0x480];         // K3D heap
extern SCR_IADll_Manager* lbl_8054DFB0; // manager singleton
extern void* lbl_8054E004;               // manager used by SDP::Destroy
extern void* lbl_8054DD80;               // script universe pieces
extern void* lbl_8054DD84;
extern float lbl_8054DBB8;

extern "C" void fn_80025028(void* vec);
extern "C" void fn_80025044(void* vec, long flags);
extern "C" void fn_80025094(void* vec, unsigned long stride, unsigned long cap, unsigned long flags);
extern "C" void fn_80025120(void* vec);
extern "C" void fn_80025230(void* vec, const void* elem);
extern "C" void fn_80025548(void* vec, unsigned long idx);
extern "C" void fn_8003C134(char* dst, const char* src);
extern "C" RSOModule* fn_8019A040(const char* name);
extern "C" void fn_8019A044(RSOModule* module);
extern "C" IADllFn fn_8019A048(RSOModule* module, const char* name);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" void* fn_802A5928(unsigned long size);
extern "C" void fn_802A5A10(void* p);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_802CC540(long idx);
extern "C" void fn_80120F20(void* p);
extern "C" void fn_80120F5C(void* p, unsigned long a, unsigned long b);
extern "C" void fn_801210A4(void* p);
extern "C" void fn_8012107C(void* p, OBJ* src, SDP* sdp, unsigned long ul);
extern "C" void fn_801217E8(SDP* sdp, unsigned long v);
extern "C" long fn_801216E8(SDP* sdp, long handle, unsigned long v);
extern "C" long fn_8003101C(void* universe, LOA_tt_Ref* ref, unsigned long* out, long a, long b, long c);
extern "C" unsigned long fn_8002CCDC(long* handle, long type, long a, long b);
extern "C" float fn_8002CE54(long* handle, long type, long a);
extern "C" long fn_800312A4(unsigned long a, void** out, LoaCb cb, void* obj, long z);
extern "C" void* fn_801D0A18(LOA_tt_Ref* ref);
extern "C" void fn_80137B4C(void* universe, void* a, unsigned long* v, long b, long c);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" void fn_8006D598(const char* fmt, ...);
void LOA_AddRefToAddress(void* p, long n);
int STD_strcmpi(const char* a, const char* b);

extern "C" SCR_IADll_Manager* __ct__17SCR_IADll_ManagerFv(SCR_IADll_Manager* p);
extern "C" SRC_IADll_Record* __dt__16SRC_IADll_RecordFv(SRC_IADll_Record* p, short flags);
extern "C" SDP* __ct__3SDPFv(SDP* p);
extern "C" SDP* __dt__3SDPFv(SDP* p, short flags);
extern "C" long fn_801A6CF0();

// ---- 801A657C ----
void SCR_IADll::CompleteAIUnload() {
    if (unk0c) unk08(unk0c);
    unk08 = 0;
    unk04 = 0;
    unk0c = 0;
}

// ---- 801A65D0 ----
extern "C" void fn_801A65D0(SCR_IADll* p) {
    void* o = p->unk0c;
    if (o) ((IADllObj*)o)->v3(lbl_8054DBB8);
}

// ---- 801A65F4 ----
long SCR_IADll::Apply() {
    void* o = unk0c;
    if (!o) return -2;
    return ((IADllObj*)o)->v1();
}

// ---- 801A6618 ----
void SRC_IADll_Record::Init() {
    name[0] = 0;
    module = 0;
    init = 0;
    shutdown = 0;
    count = 0;
    fn_80025094(&dlls, 4, 0xa, 0);
}

// ---- 801A6644 ----
void SRC_IADll_Record::Remove(SCR_IADll* dll) {
    for (unsigned long i = 0; i < dlls.size; i++) {
        if (*(SCR_IADll**)((char*)dlls.data + i * dlls.stride) == dll) {
            count--;
            fn_80025548(&dlls, i);
            dll->CompleteAIUnload();
            return;
        }
    }
}

// ---- 801A66C4 ----
void SRC_IADll_Record::RemoveAll() {
    while (dlls.size != 0) {
        SCR_IADll* d = *(SCR_IADll**)dlls.data;
        count--;
        d->CompleteAIUnload();
        fn_80025548(&dlls, 0);
    }
    fn_80025120(&dlls);
}

// ---- 801A6728 ----
SCR_IADll_Manager* SCR_IADll_Manager::oGet() {
    if (lbl_8054DFB0 == 0) {
        void* p = fn_802A5928(0x14);
        if (p) p = __ct__17SCR_IADll_ManagerFv((SCR_IADll_Manager*)p);
        lbl_8054DFB0 = (SCR_IADll_Manager*)p;
    }
    return lbl_8054DFB0;
}

// ---- 801A676C ----
extern "C" SCR_IADll_Manager* __ct__17SCR_IADll_ManagerFv(SCR_IADll_Manager* p) {
    fn_80025028(&p->vec);
    fn_80025094(&p->vec, 0xa4, 0xa, 0);
    return p;
}

// ---- 801A67B0 ----
// NONMATCHING: 99.6% local/register order of the returned module (r30 vs r31)
RSOModule* SCR_IADll_Manager::LoadDll(const char* name, SCR_IADll* dll) {
    for (unsigned long i = 0; i < vec.size; i++) {
        SRC_IADll_Record* e = (SRC_IADll_Record*)((char*)vec.data + i * vec.stride);
        if (STD_strcmpi(e->name, name) == 0) {
            SCR_IADll* d = dll;
            fn_80025230(&e->dlls, &d);
            e->count++;
            return e->module;
        }
    }
    RSOModule* ret;
    SRC_IADll_Record rec;
    fn_80025028(&rec.dlls);
    rec.Init();
    fn_8003C134(rec.name, name);
    rec.module = fn_8019A040(name);
    if (rec.module == 0) {
        __dt__16SRC_IADll_RecordFv(&rec, -1);
        return 0;
    }
    rec.init = fn_8019A048(rec.module, "IADll_Init");
    rec.shutdown = fn_8019A048(rec.module, "IADll_Shutdown");
    if (rec.init) rec.init();
    SCR_IADll* d = dll;
    fn_80025230(&rec.dlls, &d);
    rec.count++;
    fn_80025230(&vec, &rec);
    ret = rec.module;
    __dt__16SRC_IADll_RecordFv(&rec, -1);
    return ret;
}

// ---- 801A68F8 ----
extern "C" SRC_IADll_Record* __dt__16SRC_IADll_RecordFv(SRC_IADll_Record* p, short flags) {
    if (p) {
        fn_80025044(&p->dlls, -1);
        if (flags > 0) fn_802A5A10(p);
    }
    return p;
}

// ---- 801A6950 ----
void SCR_IADll_Manager::UnLoadDll(RSOModule* mod, SCR_IADll* dll) {
    SRC_IADll_Record* rec = 0;
    unsigned long idx = 0;
    for (; idx < vec.size; idx++) {
        rec = (SRC_IADll_Record*)((char*)vec.data + idx * vec.stride);
        if (rec->module == mod) {
            if (dll) {
                rec->Remove(dll);
                if (rec->count) return;
            }
            break;
        }
        rec = 0;
    }
    if (!rec) return;
    rec->RemoveAll();
    if (rec->shutdown) rec->shutdown();
    fn_8019A044(rec->module);
    fn_80025548(&vec, idx);
}

// ---- 801A6A14 ----
// NONMATCHING: 99.6% float compare operand order and fcmp/const load order
void* SDP::p_Callback_LoadSDP(LOA_tt_Ref* ref) {
    long h;
    unsigned long v8;
    h = fn_8003101C(lbl_8054DD80, ref, &v8, 0, 0, -1);
    if (h == 0) return 0;
    SDP* sdp = spo_GetNewSDPInstance((OBJ*)ref->f8, 0);
    h = fn_801216E8(sdp, h, ref->f4);
    if (h == 0) {
        if (sdp) sdp->f0(1);
        return 0;
    }
    sdp->unk24 = fn_8002CCDC(&h, 2, 0, 0);
    if (sdp->unk24) fn_800312A4(sdp->unk24, (void**)&sdp->ref20, fn_801D0A18, 0, 0);
    sdp->activator = fn_8002CCDC(&h, 2, 0, 0);
    if (sdp->activator + 0x10000 == 0xffff) sdp->activator = 0;
    sdp->r2c = fn_8002CE54(&h, 2, 0);
    sdp->r30 = fn_8002CE54(&h, 2, 0);
    if (sdp->r2c != 0.0f && sdp->r30 != 0.0f && sdp->r2c > sdp->r30) {
        fn_8006D598("[SDP]WAR0001: Modifier $k%x, needs a \"Request Radius\" lower than \"Destroy Radius\". Engine reverse it\n", 0);
        float t = sdp->r2c;
        sdp->r2c = sdp->r30;
        sdp->r30 = t;
    }
    fn_801217E8(sdp, ref->f4);
    return sdp;
}

// ---- 801A6BB0 ----
extern "C" SDP* __dt__3SDPFv(SDP* p, short flags) {
    if (p && flags > 0) fn_800403C4(lbl_804A807C, p);
    return p;
}

// ---- 801A6C00 ----
long SDP::Load(OBJ* obj, unsigned long a, void** out) {
    fn_800312A4(a, out, p_Callback_LoadSDP, obj, 0);
    return 1;
}

// ---- 801A6C40 ----
void SDP::AfterLoading() {
    activator = po_ResolveActivator(activator);
}

// ---- 801A6C74 ----
// NONMATCHING: 87.6% early mr of the return value and error-path register reuse
unsigned long SDP::po_ResolveActivator(unsigned long u) const {
    unsigned long v = u;
    if (u > 0xc7) {
        if (u != 0xFFFFFFFF) {
            fn_80137B4C(lbl_8054DD84, lbl_8054DD80, &v, 0, 0);
            if (v) return v;
        }
        fn_800068C0("[SDP]ERR0000: Modifier $k%x, uses a bad activator %d.\n", 0UL, v);
        return 0;
    }
    return u;
}

// ---- 801A6CF0 ----
extern "C" long fn_801A6CF0() {
    return 0x10;
}

// ---- 801A6CF8 ----
extern "C" SDP* __ct__3SDPFv(SDP* p) {
    fn_80120F20(p);
    *(void**)p = lbl_8044E968;
    p->ref20 = 0;
    p->unk24 = 0;
    p->activator = 0;
    p->r2c = 0.0f;
    p->r30 = 0.0f;
    p->flag38 = 0;
    p->unk0a = 0x39;
    p->mode34 = 0;
    return p;
}

// ---- 801A6D60 ----
// NONMATCHING: 93.0% float compare operand order (fcmpu lhs is the constant)
void SDP::Reinit() {
    fn_801210A4(this);
    flag38 = 0;
    if (0.0f != r30 && 0.0f != r2c) {
        mode34 = 3;
    } else if (0.0f != r2c) {
        mode34 = 1;
    } else if (0.0f != r30) {
        mode34 = 2;
        flag38 = 1;
    } else {
        mode34 = 0;
    }
}

// ---- 801A6E00 ----
// NONMATCHING: 67.8% pool-lookup block layout (tbl/heap register use and branch order)
SDP* SDP::spo_GetNewSDPInstance(OBJ* obj, MDF* mdf) {
    SDP* p;
    if (mdf == 0) {
        void* tbl = fn_802CC540(0);
        unsigned long k = 0;
        if (tbl) k = ((unsigned long*)tbl)[*(unsigned long*)(lbl_804A807C + 0x388)];
        void* pool = *(void**)(lbl_804A807C + k * 0x2c + 0x3c);
        p = (SDP*)fn_800400DC(lbl_804A807C, 0x3c, pool);
        if (p) p = __ct__3SDPFv(p);
    } else {
        p = (SDP*)mdf;
    }
    p->unk18 = obj;
    return p;
}

// ---- 801A6E94 ----
SDP* SDP::po_GetNewInstance(OBJ* obj, MDF* mdf) {
    return spo_GetNewSDPInstance(obj, mdf);
}

// ---- 801A6EA0 ----
void SDP::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        if (ref20) ((SDPMgr*)lbl_8054E004)->m7(ref20);
        ref20 = 0;
        fn_80120F5C(this, a, b);
        SDP* self = this;
        if (a != 0 && self) self->f0(1);
    }
}

// ---- 801A6F38 ----
SDP* SDP::po_Duplicate(OBJ* src, unsigned long ul, MDF* mdf) {
    SDP* p = this->f25(src, mdf);
    fn_8012107C(this, src, p, ul);
    if (ref20) {
        p->ref20 = ref20;
        p->unk24 = unk24;
        LOA_AddRefToAddress(ref20, 1);
        p->activator = activator;
        p->r2c = r2c;
        p->r30 = r30;
        p->flag38 = 0;
    }
    return p;
}

// ---- 801A6FE4 ----
void SDP::ChangeReference(OBJ* oldo, OBJ* newo) {
    if (activator == (unsigned long)oldo) activator = (unsigned long)newo;
}
