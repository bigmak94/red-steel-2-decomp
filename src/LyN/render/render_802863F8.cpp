// K3D HLSL instances and AFX_S buffers (render 802863F8-80287838): SharpShadow instance data (ctor, release,
// copy, load), the K3D AFX slot setters, K3D_HLSL and K3D_HLSL_Instance destruction, the tagged chunk loader
// pc_LoadFromBuffer (tag 0xC0DE00nn, payloads read through the stream helpers fn_8002CCDC / CC1C / C964 and
// fn_8002D720), and the AFX_S_Buffers texture pool (ctor, dtor, b_Init, FB_* allocators).
// lbl_804A807C = K3D heap, lbl_8054E178 = K3D_S (render root, +0x4D0 K3D_HLSLlist, +0x498 manager).
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct K3D_S;
struct LOA_tt_Ref;
struct K3D_HLSL;
struct K3D_HLSL_Instance;
struct AFX_S_Buffers;
enum _GXTexFmt { _GX_TF_DEFAULT = 0 };

extern char lbl_804A807C[];                  // K3D heap
extern K3D_S* lbl_8054E178;                  // K3D_S render root
extern float lbl_8054F060;                   // 0.0f

extern "C" unsigned long fn_8002CCDC(void** cur, long mode, long flags, long pad);   // stream: u32
extern "C" unsigned short fn_8002CC1C(void** cur, long mode, long flags);             // stream: u16
extern "C" unsigned char fn_8002C964(void** cur, long mode, long flags);              // stream: u8
extern "C" long fn_8002CD98(void** cur, long mode, long flags);                       // stream: s32 (signed)
extern "C" void fn_8002D720(void* dst, void** cur, long size, long mode, long name);  // stream: copy size bytes
extern "C" void fn_800403C4(void* heap, void* p);                                     // K3D heap free
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);                         // K3D heap alloc
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long flag);
extern "C" unsigned long* fn_802CC540(long);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_800312A4(unsigned long id, void* slot, void* cb, void* a, unsigned long b);
extern "C" void fn_8026EA58();                                                        // resource resolve callback
extern "C" void fn_8027DA78(void* pool, void* p);
extern "C" long fn_80031E0C(void* ptr);
extern "C" void fn_80083024(const char* fmt, const char* name, unsigned long ver, long max, ...);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" void fn_802A5A10(void* p);                                                 // operator delete
extern "C" void fn_8028797C(AFX_S_Buffers* self, unsigned long idx);
extern "C" void DCInvalidateRange(void* p, unsigned long n);
extern "C" void GXInitTexObj(void* obj, void* img, unsigned short w, unsigned short h, unsigned long fmt,
                             unsigned long wrapS, unsigned long wrapT, unsigned long mip);
extern "C" void GXInitTexObjLOD(void* obj, unsigned long minF, unsigned long magF, float minLOD, float maxLOD,
                                float lodBias, unsigned long biasClamp, unsigned long edgeLOD, unsigned long aniso);
extern "C" void GXInvalidateTexAll();

// ---- SharpShadow instance data (0x24 bytes) and its virtual helpers ----
struct SharpShadowData {
    unsigned long a00, a04, a08, a0C, a10, a14;
    void* p18;                         // owned object (slot 0 = destroy), see fn_80286480
    unsigned long a1C;
    long a20;                          // -1 by default
};
struct SS_Obj0 { virtual void Destroy(long del); };                       // slot 0 (+0x08)
struct SS_Obj7 {                                                          // slot 7 (+0x24)
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
};

extern "C" void fn_802863F8(SharpShadowData* self) {
    self->a00 = 0;
    self->a04 = 0;
    self->a08 = 0;
    self->a0C = 0;
    self->a10 = 0;
    self->a14 = 0x73000000;
    self->p18 = 0;
    self->a1C = 0;
    self->a20 = -1;
}

extern "C" void fn_80286480(SharpShadowData* self, long flag);

extern "C" void* fn_8028642C(void* self, short flag) {
    if (self) {
        fn_80286480((SharpShadowData*)self, 1);
        if (flag > 0) {
            fn_802A5A10(self);
        }
    }
    return self;
}

extern "C" void fn_80286480(SharpShadowData* self, long flag) {
    if (self->p18) {
        if (flag) {
            ((SS_Obj7*)*(void**)((char*)self->p18 + 0xB8))->f7();
        }
        if (self->p18) {
            ((SS_Obj0*)self->p18)->Destroy(1);
        }
        self->p18 = 0;
    }
}

extern "C" void fn_802864F8(SharpShadowData* dst, const SharpShadowData* src) {
    dst->a00 = src->a00;
    dst->a04 = src->a04;
    dst->a14 = src->a14;
    dst->a08 = src->a08;
    dst->a0C = src->a0C;
    dst->a10 = src->a10;
    dst->a20 = src->a20;
}

// Version-gated load: version 0..6 selects how many fields follow; > 6 is a fatal "too recent" error.
extern "C" void fn_80286534(SharpShadowData* self, void** cur) {
    unsigned long ver = fn_8002CCDC(cur, 2, 0, 0);
    if (ver > 6) {
        fn_80083024("[K3D]FAT0014: Can't load %s info, too recent for this LyN version (data version : %d, max supported : %d). \n",
                    "SharpShadows", ver, 6);
        *cur = 0;
        return;
    }
    if (ver < 2) {
        self->a00 = 0;
        self->a04 = fn_8002CCDC(cur, 2, 0, 0);
        self->a14 = 0x73000000;
        return;
    }
    self->a00 = fn_8002CCDC(cur, 2, 0, 0);
    self->a04 = fn_8002CCDC(cur, 2, 0, 0);
    unsigned long t = fn_8002CCDC(cur, 2, 0, 0);
    self->a14 = t;
    if (ver == 2) {
        self->a14 = (t & 0xFFFFFF) | 0x73000000;
    }
    if (ver > 3) {
        self->a08 = fn_8002CCDC(cur, 2, 0, 0);
        self->a10 = fn_8002CCDC(cur, 2, 0, 0);
    }
    if (ver > 4) {
        self->a0C = fn_8002CCDC(cur, 2, 0, 0);
    }
    if (ver > 5) {
        self->a20 = fn_8002CD98(cur, 2, 0);
    }
}

// ---- K3D AFX slots: 8-byte records at K3D+0x19DE0 (mode u16, viewports u8, HLSL instance pointer) ----
struct K3D_AFXSlot {
    unsigned short mode;               // +0
    unsigned char viewports;           // +2
    unsigned char pad3;
    K3D_HLSL_Instance* hlsl;           // +4
};

struct K3D {
    void AFX_SetHLSL(unsigned long slot, K3D_HLSL_Instance* h);
    void AFX_SetMode(unsigned long slot, unsigned short mode);
    void AFX_SetViewports(unsigned long slot, unsigned char n);
};

void K3D::AFX_SetHLSL(unsigned long slot, K3D_HLSL_Instance* h) {
    ((K3D_AFXSlot*)((char*)this + 0x19DE0))[slot].hlsl = h;
}

void K3D::AFX_SetMode(unsigned long slot, unsigned short mode) {
    ((K3D_AFXSlot*)((char*)this + 0x19DE0))[slot].mode = mode;
}

void K3D::AFX_SetViewports(unsigned long slot, unsigned char n) {
    ((K3D_AFXSlot*)((char*)this + 0x19DE0))[slot].viewports = n;
}

// ---- K3D_HLSL: compiled effect (0x1C+ bytes) ----
struct K3D_HLSL_Var {                  // stride 0x10
    char* name;                        // +0x00 (freed by FreeVars)
    unsigned char flags;               // +0x04 (0x10 = skipped on load)
    unsigned char type;                // +0x05 (0x0B = parameter bound to a slot)
    char p06[6];
    unsigned long off;                 // +0x0C byte offset in the instance var block
};
struct K3D_HLSL_Tech {                 // stride 0x0C
    char* name;                        // +0x00
    unsigned long count;               // +0x04
    char** strs;                       // +0x08
};
struct K3D_HLSL {
    unsigned long varCount;            // +0x00
    K3D_HLSL_Var* vars;                // +0x04
    unsigned long u08;                 // +0x08
    char* p0C;                         // +0x0C
    unsigned long u10;                 // +0x10
    unsigned long techCount;           // +0x14
    K3D_HLSL_Tech* techs;              // +0x18
    void Destroy();
    void FreeVars();
    void FreeTechniques();
};

struct K3D_HLSLlist {
    void DelHLSL(K3D_HLSL* h);
};

void K3D_HLSL::Destroy() {
    if (fn_80031E0C(this) && lbl_8054E178) {
        ((K3D_HLSLlist*)((char*)lbl_8054E178 + 0x4D0))->DelHLSL(this);
        FreeVars();
        FreeTechniques();
        fn_800403C4(lbl_804A807C, this);
    }
}

void K3D_HLSL::FreeVars() {
    for (unsigned long i = 0; i < varCount; i++) {
        if (vars[i].name) {
            fn_800403C4(lbl_804A807C, vars[i].name);
        }
    }
    if (vars) {
        fn_800403C4(lbl_804A807C, vars);
        vars = 0;
    }
    if (p0C) {
        fn_800403C4(lbl_804A807C, p0C);
        p0C = 0;
    }
    varCount = 0;
    u08 = 0;
}

void K3D_HLSL::FreeTechniques() {
    if (techs) {
        for (unsigned long i = 0; i < techCount; i++) {
            if (techs[i].strs) {
                for (unsigned long j = 0; j < techs[i].count; j++) {
                    if (techs[i].strs[j]) {
                        fn_800403C4(lbl_804A807C, techs[i].strs[j]);
                    }
                }
                fn_800403C4(lbl_804A807C, techs[i].strs);
            }
            if (techs[i].name) {
                fn_800403C4(lbl_804A807C, techs[i].name);
            }
        }
        fn_800403C4(lbl_804A807C, techs);
    }
    techs = 0;
    techCount = 0;
}

// ---- K3D_HLSL_Instance: one loaded effect instance (0x28 bytes) ----
struct K3D_HLSL_Save {                 // stride 0x1C
    void* data0;                       // +0x00
    unsigned char b04;                 // +0x04
    unsigned char type;                // +0x05
    char p06[2];
    unsigned short n08;                // +0x08
    char p0A[2];
    void* data_c;                      // +0x0C
    char p10[0xC];
};

struct K3D_HLSL_Instance {
    K3D_HLSL* hlsl;                    // +0x00
    unsigned char flags04;             // +0x04
    long a08;                          // +0x08 (-1)
    char* varBlock;                    // +0x0C
    long a10;                          // +0x10 (-1)
    K3D_HLSL_Save* saves14;            // +0x14
    unsigned long n18;                 // +0x18
    K3D_HLSL_Save* saves1C;            // +0x1C
    unsigned long n20;                 // +0x20
    long a24;                          // +0x24 (-1)

    void DestroyModel();
    void FreeVar();
    void FreeSaveVar();
    void Destroy();
    char* pc_LoadFromBuffer(char* pc);
    static K3D_HLSL_Instance* p_CreateFromBuffer(char** pp);
    static long p_Callback_ResolveInstance(LOA_tt_Ref* ref);
};

extern "C" void* __ct__17K3D_HLSL_InstanceFv(void* self) {
    K3D_HLSL_Instance* s = (K3D_HLSL_Instance*)self;
    s->hlsl = 0;
    s->flags04 = 0;
    s->varBlock = 0;
    s->a10 = -1;
    s->a08 = -1;
    s->saves1C = 0;
    s->n20 = 0;
    s->saves14 = 0;
    s->n18 = 0;
    s->a24 = -1;
    return self;
}

void K3D_HLSL_Instance::DestroyModel() {
    FreeVar();
    if (hlsl) {
        hlsl->Destroy();
    }
    hlsl = 0;
}

void K3D_HLSL_Instance::Destroy() {
    DestroyModel();
    FreeSaveVar();
    if (this) {
        fn_800403C4(lbl_804A807C, this);
    }
}

void K3D_HLSL_Instance::FreeVar() {
    a10 = -1;
    if (varBlock) {
        if (hlsl) {
            K3D_HLSL_Var* v = hlsl->vars;
            K3D_HLSL_Var* end = v + hlsl->varCount;
            for (; v < end; v++) {
                if (!(v->flags & 0x10) && v->type == 0x0B) {
                    void* val = *(void**)(varBlock + v->off);
                    if (val) {
                        fn_8027DA78((char*)lbl_8054E178 + 0x498, val);
                    }
                }
            }
        }
        if (varBlock) {
            fn_800403C4(lbl_804A807C, varBlock);
            varBlock = 0;
        }
    }
}

void K3D_HLSL_Instance::FreeSaveVar() {
    if (n20 != 0) {
        K3D_HLSL_Save* s = saves1C;
        for (long i = 0; i < (long)n20; i++, s++) {
            if (s->data_c) {
                fn_800403C4(lbl_804A807C, s->data_c);
            }
            if (s->data0) {
                fn_800403C4(lbl_804A807C, s->data0);
            }
        }
        fn_800403C4(lbl_804A807C, saves1C);
        saves1C = 0;
        n20 = 0;
    }
    if (n18 != 0) {
        long i = 0;
        K3D_HLSL_Save* s = saves14;
        for (; i < (long)n18; i++, s++) {
            if (s->data_c) {
                fn_800403C4(lbl_804A807C, s->data_c);
            }
            if (s->data0) {
                fn_800403C4(lbl_804A807C, s->data0);
            }
        }
        fn_800403C4(lbl_804A807C, saves14);
        saves14 = 0;
        n18 = 0;
    }
}

// Create an instance from a buffer: magic 0xC0DE0005, then the chunk stream. *pp is advanced past the chunk.
K3D_HLSL_Instance* K3D_HLSL_Instance::p_CreateFromBuffer(char** pp) {
    if (!pp) {
        return 0;
    }
    void* buf = *pp;
    if (!buf) {
        return 0;
    }
    if (fn_8002CCDC(&buf, 2, 0, 0) != 0xC0DE0005) {
        return 0;
    }
    K3D_HLSL_Instance* inst = (K3D_HLSL_Instance*)fn_8001CBD8(lbl_804A807C, 0x28);
    if (inst) {
        inst = (K3D_HLSL_Instance*)__ct__17K3D_HLSL_InstanceFv(inst);
    }
    *pp = inst->pc_LoadFromBuffer((char*)buf);
    return inst;
}

// Chunk loader. Tags 0xC0DE00nn: 06 = end (resolve callback, return the cursor), 07/10 = header words and flags,
// 09 = raw block, 0B/12 = entry tables (entries end at 0C / 13, entry tags 0D / 14), 16 = version id.
// NONMATCHING: 99.4% chunk loader logic and reads follow the asm; only the register allocation differs (target: this r27, entry
// index r28, entry offset r26, e r21 / size r22; ours has this r26 and the offset above it).
// The `unsigned short` word-swap counter keeps the target's dead counter (li r3 / addi r3); the cursor + 0x100 scratch buffer are one
// struct so the buffer sits at 0x14(r1) like the target; `switch (e->type)` (not type - 3) gives the target's jump-table register order.
char* K3D_HLSL_Instance::pc_LoadFromBuffer(char* pc) {
    struct { void* cur; unsigned char scratch[0x100]; } S;
    S.cur = pc;
    unsigned long tag = fn_8002CCDC(&S.cur, 2, 0, 0);
    while (tag != 0xC0DE0006) {
        if (tag == 0xC0DE0007) {
            fn_8002CCDC(&S.cur, 2, 0, 0);
            fn_8002CCDC(&S.cur, 2, 0, 0);
            flags04 = (unsigned char)fn_8002CCDC(&S.cur, 2, 0, 0);
            fn_8002CCDC(&S.cur, 2, 0, 0);
        } else if (tag == 0xC0DE0010) {
            fn_8002CCDC(&S.cur, 2, 0, 0);
            unsigned long n = fn_8002CCDC(&S.cur, 2, 0, 0);
            fn_8002D720(S.scratch, &S.cur, n, 2, 0);
            flags04 = (unsigned char)fn_8002CCDC(&S.cur, 2, 0, 0);
            fn_8002CCDC(&S.cur, 2, 0, 0);
        } else if (tag == 0xC0DE0009) {
            unsigned long n = fn_8002CCDC(&S.cur, 2, 0, 0);
            varBlock = (char*)fn_8001CBD8(lbl_804A807C, n);
            fn_8002D720(varBlock, &S.cur, n, 2, 0);
            fn_8002CCDC(&S.cur, 2, 0, 0);
        } else if (tag == 0xC0DE000B) {
            fn_8002CCDC(&S.cur, 2, 0, 0);
            unsigned long n = fn_8002CCDC(&S.cur, 2, 0, 0);
            n20 = n;
            unsigned long idx = 0;
            unsigned long off = 0;
            if (n != 0) {
                saves1C = (K3D_HLSL_Save*)fn_8001CBD8(lbl_804A807C, n * 0x1C);
                memset(saves1C, 0, n * 0x1C);
            }
            tag = fn_8002CCDC(&S.cur, 2, 0, 0);
            while (tag != 0xC0DE000C) {
                if (tag == 0xC0DE000D) {
                    unsigned long skip = fn_8002CCDC(&S.cur, 2, 0, 0);
                    if (idx < n20) {
                        K3D_HLSL_Save* e = (K3D_HLSL_Save*)((char*)saves1C + off);
                        e->type = fn_8002C964(&S.cur, 2, 0);
                        e->b04 = fn_8002C964(&S.cur, 2, 0);
                        e->n08 = fn_8002CC1C(&S.cur, 2, 0);
                        unsigned long sz = fn_8002CCDC(&S.cur, 2, 0, 0);
                        idx++;
                        off += 0x1C;
                        if (e->n08 != 0) {
                            e->data_c = fn_8001CBD8(lbl_804A807C, e->n08);
                        }
                        if (sz != 0) {
                            e->data0 = fn_8001CBD8(lbl_804A807C, sz);
                        }
                        fn_8002D720(e->data_c, &S.cur, e->n08, 2, 0);
                        fn_8002D720(e->data0, &S.cur, sz, 2, 0);
                        unsigned long* w = (unsigned long*)e->data_c;
                        unsigned long words;
                        switch (e->type) {
                            case 3: case 4: words = 1; break;
                            case 5: words = 2; break;
                            case 6: case 15: words = 3; break;
                            case 7: case 8: case 16: words = 4; break;
                            case 9: words = 9; break;
                            case 10: words = 0x10; break;
                            default: words = 0; break;
                        }
                        for (unsigned short k = 0; k < words; k++) {
                            unsigned long t = *w;
                            *w = __lwbrx(&t, 0);
                            w++;
                        }
                    } else {
                        S.cur = (char*)S.cur + skip;
                    }
                    fn_8002CCDC(&S.cur, 2, 0, 0);
                }
                tag = fn_8002CCDC(&S.cur, 2, 0, 0);
            }
        } else if (tag == 0xC0DE0012) {
            fn_8002CCDC(&S.cur, 2, 0, 0);
            unsigned long n = fn_8002CCDC(&S.cur, 2, 0, 0);
            n18 = n;
            unsigned long idx = 0;
            unsigned long off = 0;
            if (n != 0) {
                saves14 = (K3D_HLSL_Save*)fn_8001CBD8(lbl_804A807C, n * 0x1C);
                memset(saves14, 0, n * 0x1C);
            }
            tag = fn_8002CCDC(&S.cur, 2, 0, 0);
            while (tag != 0xC0DE0013) {
                if (tag == 0xC0DE0014) {
                    unsigned long skip = fn_8002CCDC(&S.cur, 2, 0, 0);
                    if (idx < n18) {
                        K3D_HLSL_Save* e = (K3D_HLSL_Save*)((char*)saves14 + off);
                        e->type = fn_8002C964(&S.cur, 2, 0);
                        e->b04 = fn_8002C964(&S.cur, 2, 0);
                        e->n08 = fn_8002CC1C(&S.cur, 2, 0);
                        unsigned long sz = fn_8002CCDC(&S.cur, 2, 0, 0);
                        idx++;
                        off += 0x1C;
                        e->data_c = fn_8001CBD8(lbl_804A807C, e->n08);
                        e->data0 = fn_8001CBD8(lbl_804A807C, sz);
                        fn_8002D720(e->data_c, &S.cur, e->n08, 2, 0);
                        fn_8002D720(e->data0, &S.cur, sz, 2, 0);
                        unsigned long* w = (unsigned long*)e->data_c;
                        unsigned long words;
                        switch (e->type) {
                            case 3: case 4: words = 1; break;
                            case 5: words = 2; break;
                            case 6: case 15: words = 3; break;
                            case 7: case 8: case 16: words = 4; break;
                            case 9: words = 9; break;
                            case 10: words = 0x10; break;
                            default: words = 0; break;
                        }
                        for (unsigned short k = 0; k < words; k++) {
                            unsigned long t = *w;
                            *w = __lwbrx(&t, 0);
                            w++;
                        }
                    } else {
                        S.cur = (char*)S.cur + skip;
                    }
                    fn_8002CCDC(&S.cur, 2, 0, 0);
                }
                tag = fn_8002CCDC(&S.cur, 2, 0, 0);
            }
        } else if (tag == 0xC0DE0016) {
            unsigned long c = fn_8002CCDC(&S.cur, 2, 0, 0);
            a08 = (long)c;
            if (c == 0) {
                a08 = 10;
            }
        }
        tag = fn_8002CCDC(&S.cur, 2, 0, 0);
    }
    fn_800312A4(0, 0, (void*)p_Callback_ResolveInstance, this, 1);
    return (char*)S.cur;
}

// Resource callback: resolves every parameter slot of the instance (type 0x0B, not skipped) through fn_800312A4.
long K3D_HLSL_Instance::p_Callback_ResolveInstance(LOA_tt_Ref* ref) {
    K3D_HLSL_Instance* inst = *(K3D_HLSL_Instance**)((char*)ref + 8);
    K3D_HLSL* h = inst->hlsl;
    if (!h) {
        inst->a10 = -1;
        return 0;
    }
    inst->a10 = (long)h->u10;
    if (!inst->varBlock) {
        return 0;
    }
    unsigned long cnt = inst->hlsl->varCount;
    K3D_HLSL_Var* v = inst->hlsl->vars;
    K3D_HLSL_Var* end = v + cnt;
    for (; v < end; v++) {
        if (!(v->flags & 0x10) && v->type == 0x0B) {
            unsigned long* slot = (unsigned long*)(inst->varBlock + v->off);
            *(void**)slot = 0;
            unsigned long id = slot[1];
            if (id != 0 && id != 0xFFFFFFFF) {
                fn_800312A4(id, slot, (void*)fn_8026EA58, 0, 0);
            }
        }
    }
    return 0;
}

// ---- AFX_S_Buffers: texture pool (0x154 bytes). 0x00/0x08 buffer pointers, 0x04/0x0C slot flags, 0x10+0x28*i
// texture objects (flags u16 at 0x30+0x28*i, data at 0x34+0x28*i), 0x150 pool base, 0x154 lock word ----
struct AFX_S_Buffers {
    AFX_S_Buffers();
    void FB_FreeAll();
    void InitTexDesc(unsigned long idx, unsigned char* data, unsigned short w, unsigned short h, enum _GXTexFmt fmt);
};

AFX_S_Buffers::AFX_S_Buffers() {
    unsigned long z = 0;
    FLD(unsigned long, this, 0x150) = z;
    FLD(unsigned long, this, 0x154) = z;
    FLD(unsigned long, this, 0x158) = z;
    FLD(unsigned long, this, 0x15C) = z;
    for (unsigned long i = 0; i < 2; i++) {
        char* q = (char*)this + 8 * i;
        *(unsigned long*)q = z;
        *(unsigned short*)(q + 4) = (unsigned short)z;
    }
    for (unsigned long i = 0; i < 8; i++) {
        char* q = (char*)this + 0x28 * i;
        *(unsigned short*)(q + 0x30) = (unsigned short)z;
        *(unsigned long*)(q + 0x34) = z;
    }
}

extern "C" void* fn_802873EC(AFX_S_Buffers* self, short flag) {
    if (self) {
        if (FLD(void*, self, 0x150)) {
            fn_800403C4(lbl_804A807C, FLD(void*, self, 0x150));
        }
        if (flag > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// Allocates the 0x2D0000-byte pool (aligned 0x20, size from the heap table) and splits it into two 0x168000 halves.
extern "C" long fn_80287458(AFX_S_Buffers* self) {
    unsigned long* tbl = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long k;
    if (tbl != 0) {
        k = *(unsigned long*)((char*)tbl + *(unsigned long*)(heap + 0x388) * 4);
    } else {
        k = 0;
    }
    unsigned long owner = *(unsigned long*)(heap + k * 0x2c + 0x3c);
    void* p = fn_800401B0(heap, 0x2D0000, 0x20, owner);
    FLD(void*, self, 0x150) = p;
    for (unsigned long i = 0; i < 2; i++) {
        FLD(void*, self, 8 * i) = (char*)FLD(void*, self, 0x150) + i * 0x168000;
        DCInvalidateRange(FLD(void*, self, 8 * i), 0x168000);
    }
    return 1;
}

void AFX_S_Buffers::InitTexDesc(unsigned long idx, unsigned char* data, unsigned short w, unsigned short h,
                                enum _GXTexFmt fmt) {
    char* e = (char*)this + 0x28 * idx;
    FLD(unsigned char*, e, 0x34) = data;
    char* obj = e + 0x10;
    GXInitTexObj(obj, FLD(void*, e, 0x34), w, h, fmt, 0, 0, 0);
    GXInitTexObjLOD(obj, 1, 1, lbl_8054F060, lbl_8054F060, lbl_8054F060, 0, 0, 0);
}

void AFX_S_Buffers::FB_FreeAll() {
    unsigned long any = 0;
    for (unsigned long i = 0; i < 8; i++) {
        char* p = (char*)this + 0x28 * i;
        if (*(unsigned short*)(p + 0x30)) {
            fn_8028797C(this, i);
            any = 1;
        }
    }
    if (any) {
        for (unsigned long j = 0; j < 2; j++) {
            DCInvalidateRange(FLD(void*, this, 8 * j), 0x168000);
        }
        GXInvalidateTexAll();
        fn_8006D598("AFX buffers were not freed properly by external component.\n");
    }
}

// Finds a free texture slot (4-bit masks per half-pool) and initialises its texture; returns the slot or -1.
// (the volatile flags read reproduces the target's reload of the slot mask word; ww is a ternary computed before data)
extern "C" long fn_80287638(AFX_S_Buffers* self, long halve, unsigned short w, unsigned short h, long fmt) {
    unsigned long idx;
    unsigned long g;
    if (FLD(unsigned long, self, 0x154)) {
        fn_8006D598("AFX buffer is fully locked by an external component.\n");
        return -1;
    }
    unsigned long r12 = 4;
    if (fmt == 1) {
        r12 = 1;
    } else if (fmt == 3) {
        r12 = 2;
    }
    if (halve) {
        r12 = (r12 > 3) ? (r12 >> 2) : 1;
    }
    if (r12 == 4) {
        for (g = 0; g < 2; g++) {
            unsigned short* fl = (unsigned short*)((char*)self + 8 * g + 4);
            if ((*fl & 0xF) == 0) {
                idx = g * 4;
                *fl = (unsigned short)(*fl | 0xF);
                *(unsigned short*)((char*)self + idx * 0x28 + 0x30) = 0xF;
                self->InitTexDesc(idx, (unsigned char*)FLD(void*, self, 8 * g), w, h, (enum _GXTexFmt)fmt);
                return (long)idx;
            }
        }
    } else {
        for (g = 0; g < 2; g++) {
            unsigned short* fl = (unsigned short*)((char*)self + 8 * g + 4);
            if ((unsigned long)(*fl & 0xF) != 0xF) {
                unsigned short mask = 1;
                for (unsigned long k = 1; k < r12; k++) {
                    mask = (unsigned short)(mask | (mask << 1));
                }
                unsigned short off = 0;
                while ((mask & (*fl & 0xF)) != 0) {
                    mask = (unsigned short)(mask << 1);
                    off++;
                }
                idx = off + g * 4;
                long hh = h;
                *(volatile unsigned short*)fl |= mask;
                *(unsigned short*)((char*)self + idx * 0x28 + 0x30) = mask;
                if (halve) {
                    hh >>= 1;
                }
                long ww = halve ? (long)w >> 1 : (long)w;
                unsigned char* data = (unsigned char*)FLD(void*, self, 8 * g) + off * 0x5A000;
                self->InitTexDesc(idx, data, ww, hh, (enum _GXTexFmt)fmt);
                return (long)idx;
            }
        }
    }
    fn_8006D598("Not enough AFX Buffers\n");
    return -1;
}
