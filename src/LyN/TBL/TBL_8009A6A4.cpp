// AFX (HLSL effect instances) and ANI (animation tracks) of the TBL module, engine 0x8009A6A4-0x8009AF74 (packet D0367).
#include "LyN/lyn.h"

struct LOA_tt_Ref { char p0[4]; unsigned long f4; OBJ* f8; };
struct EVE_tt_ListTracks;
struct EVE_tt_ListParams;
struct K3D_HLSL_Instance { void Destroy(); static K3D_HLSL_Instance* p_CreateFromBuffer(char** cur); };
struct K3D_S { void AFX_Destroy(K3D_HLSL_Instance* h); };
struct K3D { void AFX_SetHLSL(unsigned long mode, K3D_HLSL_Instance* h); void AFX_SetMode(unsigned long mode, unsigned short m);
             void AFX_SetViewports(unsigned long mode, unsigned char v); };

struct AFX {
    char p00[0x08];
    unsigned short n08;                  // 0x08: number of stored fields (2 or 3+)
    char p0a[0x16];
    K3D_HLSL_Instance* hlsl20;           // 0x20
    unsigned short mode24;               // 0x24
    unsigned char b26;                   // 0x26
    unsigned char b27;                   // 0x27

    AFX* po_GetNewInstance(OBJ* o, MDF* m);
    void Destroy(unsigned long a, unsigned long b);
    AFX* po_Duplicate(OBJ* o, unsigned long u, MDF* m);
    void ApplyAlways();
    void ChangeControlApply(unsigned long a, unsigned long b);
    static AFX* p_Callback_LoadAFX(LOA_tt_Ref* r);
    long Load(OBJ* o, unsigned long u, void** pp);
    static AFX* spo_GetNewAFXInstance(OBJ* o, MDF* m);
};

struct ANI {
    char p00[0x0a];
    unsigned short s0a;                  // 0x0A
    char p0c[0x0c];
    OBJ* owner18;                        // 0x18
    char p1c[0x04];
    unsigned long a20[3];                // 0x20
    char b2c[0x6c];                      // 0x2C: 3 records of 0x24
    unsigned long a98[3];                // 0x98
    char ba4[0x6c];                      // 0xA4: 3 records of 0x24
    void* p110;                          // 0x110
    unsigned long u114;                  // 0x114
    char p118[0x90];
    unsigned long u1a8;                  // 0x1A8
    unsigned long u1ac;                  // 0x1AC
    float f1b0, f1b4, f1b8, f1bc, f1c0;  // 0x1B0..0x1C0
    unsigned long u1c4, u1c8, u1cc, u1d0;

    static ANI* spo_GetNewANIInstance(OBJ* o, MDF* m);
    ANI* po_GetNewInstance(OBJ* o, MDF* m);
    void Destroy(unsigned long a, unsigned long b, unsigned long c);
    static void ToolsDestroyAll(unsigned long n, EVE_tt_ListTracks** t, EVE_tt_ListParams* p, unsigned long b);
};

// Virtual (deleting) destructor in the first vtable slot (vtable + 8) of AFX/ANI objects.
struct TBL_VDtor_ {
    virtual void Dtor(long flag);                                    // vtable + 0x08
    virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30();
    virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58();
    virtual void v5c(); virtual void v60(); virtual void v64(); virtual void v68();
    virtual AFX* po_GetNewInstance(OBJ* o, MDF* m);                  // vtable + 0x6C
};

// HLSL instance table: entries are 0x1C bytes, name pointer first.
struct HLSL_Table { char p0[0x14]; char* entries14; unsigned long count18; };

extern char lbl_804A807C[0x480];                  // engine heap
extern void* lbl_8054E178;                        // render root (K3D_S*)
extern void* lbl_8054DD84;                        // universe
extern void* lbl_8054DD80;                        // LOA loader
extern char* lbl_8054DDF0;                        // TBL cache root (+0x20000 view)
extern char lbl_804B2904[0x28];                   // callback registry
extern char lbl_8044A930[0x40];                   // ANI vtable
extern long lbl_8054DE20;                         // VM byte top
extern long lbl_8054DE24;                         // VM slot count
extern char* lbl_8054DE18;                        // VM data
extern void** lbl_8054DE1C;                       // VM slot pointers

extern "C" void fn_80120F20(void* self);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, OBJ* o, void* n, unsigned long u);
extern "C" void fn_801210A4(void* self);
extern "C" void* fn_801216E8(void* inst, void* buf, unsigned long p);
extern "C" void fn_801217E8(void* inst, unsigned long p);
extern "C" void* fn_8003101C(void* loader, LOA_tt_Ref* ref, unsigned long* info, long a, long b, long c);
extern "C" void fn_800312A4(unsigned long, void**, AFX* (*)(LOA_tt_Ref*), OBJ*, long);
extern "C" unsigned short fn_8002CC1C(void* cur, long kind, long flags);
extern "C" unsigned char fn_8002C964(void* cur, long kind, long flags);
extern "C" long fn_80282558(void* k3d);
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);  // ViD::po_ModifierGetByType in R4
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* sel);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long* fn_802CC540(long which);
extern "C" void fn_80025B18(void* reg, unsigned long key, void* data);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" long fn_8009B704(void* a, void* b, void* c, void* d, long e);
extern "C" long fn_8009AACC(AFX* self, const char* name);
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" long STD_strcmp__FPCcPCc(const char* a, const char* b);
extern "C" ANI* __ct__3ANIFv(ANI* self);

// ---- 0x8009A6A4: AFX::po_GetNewInstance(OBJ*, MDF*), this unused
AFX* AFX::po_GetNewInstance(OBJ* o, MDF* m) {
    return spo_GetNewAFXInstance(o, m);
}

// ---- 0x8009A6B0: AFX::Destroy(unsigned long, unsigned long)
void AFX::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) return;
    if (this->hlsl20 != 0) {
        ((K3D_S*)lbl_8054E178)->AFX_Destroy(this->hlsl20);
        this->hlsl20->Destroy();
    }
    this->hlsl20 = 0;
    fn_80120F5C(this, a, b);
    if (a != 0 && this != 0) {
        ((TBL_VDtor_*)this)->Dtor(1);
    }
}

// ---- 0x8009A744: AFX::~AFX() (deleting form: flag > 0 frees the block)
extern "C" void* __dt__3AFXFv(void* self, short flag) {
    if (self != 0 && flag > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// ---- 0x8009A794: AFX::po_Duplicate(OBJ*, unsigned long, MDF*)
AFX* AFX::po_Duplicate(OBJ* o, unsigned long u, MDF* m) {
    AFX* n = ((TBL_VDtor_*)this)->po_GetNewInstance(o, m);
    n->mode24 = this->mode24;
    n->b26 = this->b26;
    fn_8012107C(this, o, n, u);
    return n;
}

// ---- 0x8009A804: AFX::Reinit(), tail call into the base class
extern "C" void fn_8009A804(void* self) {
    fn_801210A4(self);
}

// ---- 0x8009A808: AFX::ApplyAlways()
void AFX::ApplyAlways() {
    void* k = lbl_8054E178;
    if (*(unsigned long*)((char*)k + 0x19E40) == 8) return;
    if (fn_80282558(k) != 0) return;
    if (this->hlsl20 == 0) return;
    ((K3D*)lbl_8054E178)->AFX_SetHLSL(*(unsigned long*)((char*)lbl_8054E178 + 0x19E40), this->hlsl20);
    ((K3D*)lbl_8054E178)->AFX_SetMode(*(unsigned long*)((char*)lbl_8054E178 + 0x19E40), this->mode24);
    ((K3D*)lbl_8054E178)->AFX_SetViewports(*(unsigned long*)((char*)lbl_8054E178 + 0x19E40), this->b26);
    *(unsigned long*)((char*)lbl_8054E178 + 0x19E40) += 1;
}

// ---- 0x8009A8AC: AFX::ChangeControlApply(unsigned long, unsigned long), writes the render root
void AFX::ChangeControlApply(unsigned long a, unsigned long b) {
    *(long*)((char*)lbl_8054E178 + 0x1AFAC) = 1;
}

// ---- 0x8009A8C0: AFX::u32_GetAbleFlags()
extern "C" unsigned long fn_8009A8C0(void) {
    return 0x80;
}

// ---- 0x8009A8C8: AFX::p_Callback_LoadAFX(LOA_tt_Ref*), static
AFX* AFX::p_Callback_LoadAFX(LOA_tt_Ref* ref) {
    char* buf;
    unsigned long info;
    buf = (char*)fn_8003101C(lbl_8054DD80, ref, &info, 0, 0, -1);
    if (buf == 0) return 0;
    AFX* inst = spo_GetNewAFXInstance(ref->f8, 0);
    buf = (char*)fn_801216E8(inst, buf, ref->f4);
    if (buf == 0) {
        if (inst != 0) {
            ((TBL_VDtor_*)inst)->Dtor(1);
        }
        return 0;
    }
    if (inst->n08 >= 2) {
        inst->mode24 = fn_8002CC1C(&buf, 2, 0);
        if (inst->n08 >= 3) {
            inst->b26 = fn_8002C964(&buf, 2, 0);
            inst->b27 = fn_8002C964(&buf, 2, 0);
        } else {
            fn_8002CC1C(&buf, 2, 0);
        }
    }
    inst->hlsl20 = K3D_HLSL_Instance::p_CreateFromBuffer(&buf);
    if (inst->hlsl20 == 0) {
        fn_800068C0("AFX_ERROR: Bad HLSL Key (owner is %x).", ref->f4);
    }
    unsigned long* cnt = (unsigned long*)((char*)lbl_8054E178 + 0x19E44);
    *cnt += 1;
    fn_801217E8(inst, ref->f4);
    return inst;
}

// ---- 0x8009AA28: AFX::Load(OBJ*, unsigned long, void**), this unused
long AFX::Load(OBJ* o, unsigned long u, void** pp) {
    fn_800312A4(u, pp, &AFX::p_Callback_LoadAFX, o, 0);
    return 1;
}

// ---- 0x8009AA68: empty function
extern "C" void fn_8009AA68(void) {
}

extern "C" void* fn_8009AB68(char* self);

// ---- 0x8009AA6C: registers fn_8009AB68 as a callback keyed by (u16 at +0x0A) + 0x10000
extern "C" void fn_8009AA6C(char* self) {
    struct {
        void* cb;
        unsigned long key;
        unsigned long z;
    } buf;
    memset(&buf, 0, 0xc);
    buf.cb = (void*)fn_8009AB68;
    buf.key = *(unsigned short*)(self + 0xa) + 0x10000;
    fn_80025B18(lbl_804B2904, buf.key, &buf);
}

// ---- 0x8009AACC: index of the entry named `name` in the HLSL table of self (-1 if none)
extern "C" long fn_8009AACC(AFX* self, const char* name) {
    HLSL_Table* t = (HLSL_Table*)self->hlsl20;
    if (t == 0) return -1;
    if (t->entries14 == 0) return -1;
    unsigned long i;
    for (i = 0; i < ((HLSL_Table*)self->hlsl20)->count18; i++) {
        char* e = ((HLSL_Table*)self->hlsl20)->entries14 + i * 0x1c;
        if (STD_strcmp__FPCcPCc(*(char**)e, name) == 0) return i;
    }
    return -1;
}

// ---- 0x8009AB68: script native: takes the current AFX from the VM context (resolving a packed modifier
// handle), pops a name, pushes the index of the HLSL table entry with that name (-1 if none); returns self + 4
extern "C" void* fn_8009AB68(char* self) {
    void* cur;
    {
        char* s_ = lbl_8054DDF0 + 0x20000;
        unsigned long v = *(unsigned long*)(s_ + 0x380c);
        if (v & 1) {
            if (v & 0x10000) {
                *(unsigned long*)(lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84,
                    *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18,
                    (v & 0xffff0000) >> 17, (unsigned short)((v & 0xffff) >> 1));
            } else {
                *(unsigned long*)(lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84,
                    *(char**)(s_ + 0x3804) + 0x2c,
                    (v & 0xffff0000) >> 17, (unsigned short)((v & 0xffff) >> 1));
            }
        }
        cur = *(void**)(lbl_8054DDF0 + 0x2380c);
    }
    *(void**)(lbl_8054DDF0 + 0x2380c) = *(void**)(lbl_8054DDF0 + 0x23810);
    lbl_8054DE20 -= 4;
    char* name = *(char**)lbl_8054DE1C[--lbl_8054DE24];
    *(long*)(lbl_8054DE18 + lbl_8054DE20) = fn_8009AACC((AFX*)cur, name);
    lbl_8054DE1C[lbl_8054DE24++] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE20 += 4;
    return self + 4;
}

// ---- 0x8009AC98: forwards to fn_8009B704 with the two record arrays of the object
extern "C" long fn_8009AC98(char* self, unsigned long idx, void* val) {
    return fn_8009B704(*(void**)(self + 0x18), val, self + 0x20 + idx * 4, self + 0x2c + idx * 0x24, 0);
}

// ---- 0x8009ACC4: same as fn_8009AC98 for the second pair of arrays
extern "C" long fn_8009ACC4(char* self, unsigned long idx, void* val) {
    return fn_8009B704(*(void**)(self + 0x18), val, self + 0x98 + idx * 4, self + 0xa4 + idx * 0x24, 0);
}

// ---- 0x8009ACF0: ANI::ANI() (returns this)
extern "C" ANI* __ct__3ANIFv(ANI* self) {
    fn_80120F20(self);
    *(void**)self = lbl_8044A930;
    self->s0a = 0xe;
    memset(self->a20, 0, 0xc);
    memset(self->b2c, 0, 0x6c);
    memset(self->a98, 0, 0xc);
    memset(self->ba4, 0, 0x6c);
    self->p110 = 0;
    self->u114 = 0;
    self->u1a8 = 0;
    self->u1ac = 0;
    self->f1b0 = 0.0f;
    self->f1c0 = 0.0f;
    self->f1bc = 0.0f;
    self->f1b8 = 0.0f;
    self->f1b4 = 0.0f;
    self->u1d0 = 0;
    self->u1cc = 0;
    self->u1c8 = 0;
    self->u1c4 = 0;
    return self;
}

// ---- 0x8009ADB0: ANI::spo_GetNewANIInstance(OBJ*, MDF*), static
ANI* ANI::spo_GetNewANIInstance(OBJ* o, MDF* m) {
    ANI* a;
    if (m != 0) {
        a = (ANI*)m;
    } else {
        unsigned long* ctx = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx;
        if (ctx != 0) idx = ctx[*(unsigned long*)(heap + 0x388)];
        else idx = 0;
        void* heapsel = *(void**)(heap + 0x3c + idx * 0x2c);
        a = (ANI*)fn_800400DC(heap, 0x1d4, heapsel);
        if (a != 0) a = __ct__3ANIFv(a);
    }
    a->owner18 = o;
    return a;
}

// ---- 0x8009AE44: ANI::po_GetNewInstance(OBJ*, MDF*), this unused
ANI* ANI::po_GetNewInstance(OBJ* o, MDF* m) {
    return spo_GetNewANIInstance(o, m);
}

// ---- 0x8009AE50: ANI::Destroy(unsigned long, unsigned long, unsigned long)
void ANI::Destroy(unsigned long a, unsigned long b, unsigned long c) {
    if (c != 0) return;
    fn_80120F5C(this, a, c);
    ToolsDestroyAll(3, (EVE_tt_ListTracks**)this->a20, (EVE_tt_ListParams*)this->b2c, b);
    ToolsDestroyAll(3, (EVE_tt_ListTracks**)this->a98, (EVE_tt_ListParams*)this->ba4, b);
    if (a != 0 && this != 0) {
        ((TBL_VDtor_*)this)->Dtor(1);
    }
}

// ---- 0x8009AEE0: ANI::~ANI() (deleting form)
extern "C" void* fn_8009AEE0(void* self, short flag) {
    if (self != 0 && flag > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// ---- 0x8009AF30: allocates the per-ANI block from the universe (size 6)
extern "C" void fn_8009AF30(char* self) {
    *(void**)(self + 0x110) = (void*)fn_80076DE4(lbl_8054DD84, *(char**)(self + 0x18) + 0x2c, 6, *(unsigned long*)(self + 0x114));
}
