// K3D render helpers (0x80292FCC-0x80295754, part of the render TU): GOM_skin vertex components,
// K3D_GizmosArray bone matrix lookup, K3D_S AFX (post-effect) slot management, WGL draw sync, display lock.
// K3D_S layout (this-relative): afx[0..3] at 0x1AFBC (per-object slots), afx[4] at 0x1AFCC (external slot),
// counter 0x1AFD4, external count 0x1AFD8, buffers pointer 0x1AFA8, init flags 0x1AFAC / 0x1AFB4,
// type-slot array pointer 0x1AFB8 (capacity 0x19E44), current slot index 0x1AFD0, instance list 0x19E20,
// black-screen flag 0x1ADEC, display lock 0x1ADD4.
#include "LyN/lyn.h"

#define KF(T, off) (*(T*)((char*)this + (off)))

struct MTH_tt_Matrix44;
struct K3D_HLSL_Instance;

// Virtual slot N of a dummy class lives at vtable +8+4*N.
struct AFX_T {
    virtual void v0(long del);              // +0x08 (deleting destructor slot)
    virtual void v1();
    virtual void v2(unsigned long a, unsigned long b, unsigned long flag);   // +0x10
    virtual unsigned long v3();             // +0x14 type id
};

struct AFX_S_CrossFade;
struct AFX_S_Buffers;
struct K3D_VT16 {                           // +0x48 = slot 16
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16();
};

class GOM_skin {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual bool b_Applyable() const;                      // vtable +0x2C
    unsigned long m_flags;                                 // +0x04
    unsigned long GetVertexComponents() const;
};

struct QItem_ {
    unsigned long f0, f4, f8;
    QItem_& operator=(const QItem_& o);
};
struct K3D_S;
struct Queue_;
QItem_ dequeue__FP6Queue_(Queue_* q);

struct K3D_VertexBufferManager_WII {
    void NextGPUFrame();
};

// WGL_HW_States: current render-state block (0x1FC bytes), lbl_8054E1C8.
enum _GXFogType { _GXFogType_Placeholder = 0 };
struct WGL_HW_States {
    void Apply(unsigned long flags);
    void SetFog(_GXFogType type, float a, float b, float c, float d, unsigned long e);
};
extern WGL_HW_States* lbl_8054E1C8;
#define WST ((char*)lbl_8054E1C8)

struct K3D_GizmosArray {
    bool b_GetGizmosMatrixPtr(unsigned long idx, MTH_tt_Matrix44** out);
};

struct K3D_S {
    char pad0[0x1AFBC];
    AFX_T* afx[6];                                         // 0x1AFBC
    unsigned long m1AFD4;                                  // 0x1AFD4
    unsigned long extCount;                                // 0x1AFD8
    unsigned long AFX_u32_PerObjectGetTypeIdx(unsigned long slot);
    unsigned long AFX_u32_ExternalGetTypeIdx(unsigned long slot);
    long AFX_b_ExternalInit(unsigned long type);
    void LockDisplay();
    void UnlockDisplay();
    void DisplayBlackScreen(unsigned long on);
    void AFX_InitFromType(unsigned long type, unsigned long slot);
    long AFX_b_PerObjectInit(unsigned long type);
    void AFX_Init();
    long AFX_b_Build(K3D_HLSL_Instance* h);
    void AFX_Destroy();
    void AFX_Destroy(K3D_HLSL_Instance* h);
    void BaseGXInit();
    void ResetXFBs();
    void InitVertexFormats();
    void RSFogged(unsigned long v);
};
extern K3D_S* lbl_8054E178;

extern "C" long fn_80292550(void* self);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* memset(void* p, long c, unsigned long n);
extern "C" void* memset_generic(void* p, long c, unsigned long n);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_802873EC(long a);
extern "C" void fn_80287458();
extern "C" void fn_802AB9F8(void* dst, void* src, unsigned long n);
extern "C" void fn_802940BC(void* self);
extern "C" void* fn_800404E8(void* heap, void* p, long size);
extern "C" void fn_8020AD6C(unsigned long a, void* p);
extern "C" void WGL_SetColorUpdate__FUc(unsigned char c);
extern "C" void fn_803403A0(unsigned long a);
extern "C" void fn_8020B190(long a, long b, long c, long d, long e);
extern "C" void fn_8020B248(long a);
extern "C" void FB_FreeAll__13AFX_S_BuffersFv();
extern "C" void GXSetTevDirect(unsigned long stage);
extern "C" long fn_802825D4(void* self);
extern "C" void fn_80340080(unsigned long* p);
extern "C" void* memcpy(void* d, const void* src, unsigned long n);
extern "C" void fn_8033FB30(unsigned long a, unsigned long b, unsigned long c);
extern "C" void* __ct__13AFX_S_BuffersFv(void* self);
extern "C" void* __ct__13AFX_S_BigBlurFv(void* self);
extern "C" void* __ct__15AFX_S_DepthBlurFv(void* self);
extern "C" void* __ct__21AFX_S_ColorCorrectionFv(void* self);
extern "C" void* __ct__15AFX_S_RemanenceFv(void* self);
extern "C" void* __ct__12AFX_S_GodRayFv(void* self);
extern "C" void* __ct__10AFX_S_GlowFv(void* self);
extern "C" void* __ct__15AFX_S_CrossFadeFv(void* self);
extern "C" void* fn_80291BD0(void* self);
extern "C" void* fn_80292104(void* self);
extern "C" void* fn_80291D28(void* self);
extern "C" void* fn_80291E58(void* self);
extern "C" void* fn_80292038(void* self);
extern "C" void b_Init__5AFX_SFP13AFX_S_Buffers(void* self, void* buffers);
extern "C" long fn_80073E84(long a);
extern "C" void fn_80024D20(void* lock);
extern "C" void fn_80024D24(void* lock);
extern "C" void fn_8033B2B0();
extern "C" void fn_8033C330();
extern "C" unsigned short fn_8033C7C0();
extern "C" unsigned long OSGetTick();
extern "C" void GXSetDrawSync(unsigned short token);
extern "C" void* fn_800400DC(void* heap, unsigned long size, long align);
extern "C" void* memset(void* p, long c, unsigned long n);
extern "C" void GXSetCurrentMtx(unsigned long m);
extern "C" void GXSetVtxAttrFmt(unsigned long fmt, unsigned long attr, unsigned long cnt, unsigned long type, unsigned long frac);
extern "C" void GXSetDstAlpha(unsigned char enable, unsigned char alpha);
extern "C" void GXSetCopyClear(void* color, unsigned long zdepth);
extern "C" void fn_8020A71C(void* p, long* out);
extern "C" void fn_8033FC30(unsigned long a, unsigned long b, unsigned long c);
extern "C" void GXAbortFrame();
extern "C" void GXSetBreakPtCallback(void* cb);
extern "C" long OSDisableInterrupts();
extern "C" void OSRestoreInterrupts(long level);
extern "C" void fn_8033C7D0();
extern "C" long fn_8033CAB0(long a);
extern "C" void fn_8033CB90(long a);
extern "C" void fn_8006D598(void* p, ...);
extern "C" void fn_802D7700(long black);
extern "C" void fn_802D7570();
extern "C" void fn_802D65B0();
typedef void (*K3D_Cb)();
extern "C" void fn_802D5CA0(K3D_Cb cb);
extern "C" void fn_802D5CF0(K3D_Cb cb);
extern "C" void fn_802986F0();
extern "C" void fn_80298778();
void BPCallback();
extern char DoneQ[];
extern char lbl_8042D050[];
extern char lbl_8042D068[];
extern char lbl_804A807C[];                               // K3D heap
extern unsigned char lbl_8054D27C[2];
extern unsigned char lbl_8054E204;
extern unsigned long lbl_8054E208;
extern unsigned long lbl_8054EA98;

// 0x80292FCC: flags word (+4) selects the vertex components returned for the skin.
unsigned long GOM_skin::GetVertexComponents() const {
    if (!b_Applyable()) return 0;
    if (m_flags & 0x2) {
        if (fn_80292550((void*)this) == 0) return 0x20000040;
    }
    unsigned long r = 0x100000;
    if (m_flags & 0x10000) r |= 0x200000;
    return r;
}

// 0x80293768
bool K3D_GizmosArray::b_GetGizmosMatrixPtr(unsigned long idx, MTH_tt_Matrix44** out) {
    unsigned char* base = (unsigned char*)this + idx;
    unsigned char v = base[0x128];
    if (v == 0xFF) return false;
    *out = (MTH_tt_Matrix44*)(*(char**)((char*)this + 0x22C) + (v << 6));
    return true;
}

// 0x80293798: clear the type slot, then build the effect object for this type (1..10 selected types).
void K3D_S::AFX_InitFromType(unsigned long type, unsigned long slot) {
    char* self = (char*)this;
    ((void**)*(void**)(self + 0x1AFB8))[slot] = 0;
    switch (type) {
    case 1: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x1C);
        if (p != 0) p = __ct__13AFX_S_BigBlurFv(p);
        ((void**)*(void**)(self + 0x1AFB8))[slot] = p;
    } break;
    case 2: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x28);
        if (p != 0) p = __ct__15AFX_S_DepthBlurFv(p);
        ((void**)*(void**)(self + 0x1AFB8))[slot] = p;
    } break;
    case 3: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x40);
        if (p != 0) p = __ct__21AFX_S_ColorCorrectionFv(p);
        ((void**)*(void**)(self + 0x1AFB8))[slot] = p;
    } break;
    case 4: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x20);
        if (p != 0) p = __ct__15AFX_S_RemanenceFv(p);
        ((void**)*(void**)(self + 0x1AFB8))[slot] = p;
    } break;
    case 5: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x34);
        if (p != 0) p = __ct__12AFX_S_GodRayFv(p);
        ((void**)*(void**)(self + 0x1AFB8))[slot] = p;
    } break;
    case 7: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x34);
        if (p != 0) p = fn_80291BD0(p);
        ((void**)*(void**)(self + 0x1AFB8))[slot] = p;
    } break;
    case 10: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x68);
        if (p != 0) p = fn_80292104(p);
        ((void**)*(void**)(self + 0x1AFB8))[slot] = p;
    } break;
    default:
        ((void**)*(void**)(self + 0x1AFB8))[slot] = 0;
        break;
    }
}

// 0x8029394C
unsigned long K3D_S::AFX_u32_PerObjectGetTypeIdx(unsigned long slot) {
    for (unsigned long i = 0; i < 4; i++) {
        AFX_T* a = afx[i];
        if (a != 0 && a->v3() == slot) return i;
    }
    return -1;
}

// 0x802939C8: per-object effect slots 0..3; the slot is the current count (0x1AFD4). Unknown types store null.
long K3D_S::AFX_b_PerObjectInit(unsigned long type) {
    char* self = (char*)this;
    if (*(unsigned long*)(self + 0x1AFD4) > 4) return 0;
    switch (type) {
    case 6: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x48);
        if (p != 0) p = __ct__10AFX_S_GlowFv(p);
        ((AFX_T**)(self + 0x1AFBC))[*(unsigned long*)(self + 0x1AFD4)] = (AFX_T*)p;
    } break;
    case 8: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x4C);
        if (p != 0) p = fn_80291D28(p);
        ((AFX_T**)(self + 0x1AFBC))[*(unsigned long*)(self + 0x1AFD4)] = (AFX_T*)p;
    } break;
    case 9: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x64);
        if (p != 0) p = fn_80291E58(p);
        ((AFX_T**)(self + 0x1AFBC))[*(unsigned long*)(self + 0x1AFD4)] = (AFX_T*)p;
    } break;
    case 12: {
        void* p = fn_8001CBD8(lbl_804A807C, 0x38);
        if (p != 0) p = fn_80292038(p);
        ((AFX_T**)(self + 0x1AFBC))[*(unsigned long*)(self + 0x1AFD4)] = (AFX_T*)p;
    } break;
    default:
        ((AFX_T**)(self + 0x1AFBC))[*(unsigned long*)(self + 0x1AFD4)] = 0;
        break;
    }
    b_Init__5AFX_SFP13AFX_S_Buffers((void*)((AFX_T**)(self + 0x1AFBC))[*(unsigned long*)(self + 0x1AFD4)], *(void**)(self + 0x1AFA8));
    return 1;
}

// NONMATCHING: 87% slot kept in r31 across the virtual call; index register allocation differs
// 0x80293B2C
unsigned long K3D_S::AFX_u32_ExternalGetTypeIdx(unsigned long slot) {
    AFX_T* a = afx[4];
    if (a != 0 && a->v3() == slot) return 0;
    return -1;
}

// 0x80293B90
long K3D_S::AFX_b_ExternalInit(unsigned long type) {
    if (extCount > 1) return 0;
    if (type == 0xB) {
        void* p = fn_8001CBD8(lbl_804A807C, 0x3C);
        if (p != 0) p = __ct__15AFX_S_CrossFadeFv(p);
        afx[4 + extCount] = (AFX_T*)p;
    }
    b_Init__5AFX_SFP13AFX_S_Buffers(afx[4 + extCount], *(void**)((char*)this + 0x1AFA8));
    return 1;
}

// 0x80293C28
void K3D_S::AFX_Init() {
    char* self = (char*)this;
    if (*(void**)(self + 0x1AFB8) == 0 && *(unsigned long*)(self + 0x19E44) != 0) {
        void* p = fn_8001CBD8(lbl_804A807C, *(unsigned long*)(self + 0x19E44) << 2);
        *(void**)(self + 0x1AFB8) = p;
        memset(p, 0, *(unsigned long*)(self + 0x19E44) << 2);
    }
    if (*(void**)(self + 0x1AFA8) == 0) {
        void* b = fn_8001CBD8(lbl_804A807C, 0x160);
        if (b != 0) b = __ct__13AFX_S_BuffersFv(b);
        *(void**)(self + 0x1AFA8) = b;
        fn_80287458();
        memset(self + 0x1AFBC, 0, 0x10);
        memset(self + 0x1AFCC, 0, 4);
    }
    *(long*)(self + 0x1AFAC) = 1;
    *(long*)(self + 0x1AFB4) = 1;
}

// 0x80293D04
long K3D_S::AFX_b_Build(K3D_HLSL_Instance* h) {
    char* self = (char*)this;
    char* inst = (char*)h;
    if (*(unsigned long*)(self + 0x19E44) == 0) return 0;
    long slot = *(long*)(inst + 0x24);
    if (slot == -1) {
        unsigned long type = *(unsigned long*)(inst + 0x08);
        if (type == 0xFFFFFFFFUL || type == 0) return 0;
        AFX_InitFromType(type, *(unsigned long*)(self + 0x1AFD0));
        AFX_T* p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[*(unsigned long*)(self + 0x1AFD0)];
        if (p == 0) return 0;
        b_Init__5AFX_SFP13AFX_S_Buffers(p, *(void**)(self + 0x1AFA8));
        p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[*(unsigned long*)(self + 0x1AFD0)];
        p->v2(*(unsigned long*)(inst + 0x14), *(unsigned long*)(inst + 0x18), 1);
        p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[*(unsigned long*)(self + 0x1AFD0)];
        p->v2(*(unsigned long*)(inst + 0x1C), *(unsigned long*)(inst + 0x20), 0);
        return 1;
    }
    AFX_T* p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[slot];
    p->v2(*(unsigned long*)(inst + 0x14), *(unsigned long*)(inst + 0x18), 1);
    p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[*(unsigned long*)(inst + 0x24)];
    p->v2(*(unsigned long*)(inst + 0x1C), *(unsigned long*)(inst + 0x20), 0);
    return 1;
}

// NONMATCHING: 97% duplicate null-test branch and buffer load order
// 0x80293E6C
void K3D_S::AFX_Destroy() {
    char* self = (char*)this;
    if (*(void**)(self + 0x1AFB8) != 0) {
        for (unsigned long i = 0; i < *(unsigned long*)(self + 0x19E44); i++) {
            AFX_T* p = ((AFX_T**)*(void**)(self + 0x1AFB8))[i];
            if (p != 0) p->v0(1);
        }
        fn_800403C4(lbl_804A807C, *(void**)(self + 0x1AFB8));
        *(void**)(self + 0x1AFB8) = 0;
    }
    fn_802940BC((void*)this);
    void* buf = *(void**)(self + 0x1AFA8);
    *(unsigned long*)(self + 0x19E44) = 0;
    if (buf != 0) {
        fn_802873EC(1);
        *(void**)(self + 0x1AFA8) = 0;
    }
}

// NONMATCHING: 95% cap/arr register allocation and loop counter differ
// 0x80293F38
void K3D_S::AFX_Destroy(K3D_HLSL_Instance* h) {
    char* self = (char*)this;
    char* inst = (char*)h;
    unsigned long idx = *(unsigned long*)(inst + 0x24);
    unsigned long n = *(unsigned long*)(self + 0x1AFD0);
    long found = -1;
    if (idx != 0xFFFFFFFFUL) {
        AFX_T* p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[idx];
        if (p != 0) p->v0(1);
        unsigned long cap = *(unsigned long*)(self + 0x19E44);
        if (cap > 1 && idx < cap - 1) {
            void** arr = (void**)*(void**)(self + 0x1AFB8);
            fn_802AB9F8(&arr[idx], &arr[idx + 1], (cap - (idx + 1)) * 4);
        }
        ((void**)*(void**)(self + 0x1AFB8))[*(unsigned long*)(self + 0x19E44) - 1] = 0;
        *(unsigned long*)(self + 0x1AFD0) = *(unsigned long*)(self + 0x1AFD0) - 1;
    }
    *(unsigned long*)(self + 0x19E44) = *(unsigned long*)(self + 0x19E44) - 1;
    for (unsigned long i = 0; i < n; i++) {
        char* e = (char*)((void**)(self + 0x19E20))[i];
        unsigned long ei = *(unsigned long*)(e + 0x24);
        if (ei > idx) {
            *(unsigned long*)(e + 0x24) = ei - 1;
        } else if (((void**)(self + 0x19E20))[i] == (void*)h) {
            found = i;
        }
    }
    if (found != -1) {
        fn_802AB9F8(&((void**)(self + 0x19E20))[found], &((void**)(self + 0x19E20))[found + 1], (n - (found + 1)) * 4);
    }
    *(long*)(self + 0x19E40) = 0;
    *(long*)(self + 0x1AFAC) = 1;
}

// NONMATCHING: 85% register allocation of the afx slot base; target indexes the slot through a zeroed offset
// 0x802940BC (unnamed): release the per-object and external slots.
extern "C" void fn_802940BC(void* self) {
    K3D_S* s = (K3D_S*)self;
    if ((char*)self + 0x1AFBC != 0) {
        for (unsigned long i = 0; i < 4; i++) {
            AFX_T* p = s->afx[i];
            if (p != 0) {
                p->v0(1);
                s->afx[i] = 0;
            }
        }
        s->m1AFD4 = 0;
    }
    if ((char*)self + 0x1AFCC != 0) {
        AFX_T** pp = &s->afx[4];
        AFX_T* p = *pp;
        if (p != 0) {
            p->v0(1);
            *pp = 0;
        }
        s->extCount = 0;
    }
}

// 0x802941A0 (AFX_Reinit): virtual slot 16 then flag word
extern "C" void fn_802941A0(void* self) {
    ((K3D_VT16*)self)->s16();
    *(long*)((char*)self + 0x1AFB0) = 1;
}

// 0x802941E4 (unnamed): AFX slot rebuild and render-state re-apply. Rebuilds the per-type slot array when a
// reset is pending, then copies the current WGL state, resets the TEV/fog state and applies the copy.
// NONMATCHING: 56% state copy is a memcpy (target copies field by field, ~550 bytes more); control flow matches
extern "C" void fn_802941E4(void* arg0, unsigned long arg1) {
    char* self = (char*)arg0;
    if (*(long*)(self + 0x1AFB4) != 0) {
        if (*(long*)(self + 0x1AFAC) != 0 || *(long*)(self + 0x1AFB0) != 0) {
            *(void**)(self + 0x1AFB8) = fn_800404E8(lbl_804A807C, *(void**)(self + 0x1AFB8), *(unsigned long*)(self + 0x19E44) * 4);
            K3D_S* s = (K3D_S*)arg0;
            for (unsigned long i = 0; i < *(unsigned long*)(self + 0x19E40); i++) {
                unsigned char* rec = (unsigned char*)(self + 0x19DE0 + i * 8);
                K3D_HLSL_Instance* inst = *(K3D_HLSL_Instance**)(rec + 4);
                long slot = *(long*)((char*)inst + 0x24);
                if (slot == -1) {
                    if (s->AFX_b_Build(inst) != 0) {
                        *(unsigned long*)((char*)inst + 0x24) = *(unsigned long*)(self + 0x1AFD0);
                        ((void**)(self + 0x19E20))[*(unsigned long*)(self + 0x1AFD0)] = (void*)inst;
                        *(unsigned long*)(self + 0x1AFD0) = *(unsigned long*)(self + 0x1AFD0) + 1;
                    }
                } else if (*(long*)(self + 0x1AFB0) != 0) {
                    AFX_T* p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[slot];
                    if (p != 0) {
                        p->v2(*(unsigned long*)((char*)inst + 0x1C), *(unsigned long*)((char*)inst + 0x20), 0);
                    }
                }
            }
            for (unsigned long k = *(unsigned long*)(self + 0x1AFD0); k < *(unsigned long*)(self + 0x19E44); k++) {
                ((void**)*(void**)(self + 0x1AFB8))[k] = 0;
            }
            *(long*)(self + 0x1AFAC) = 0;
            *(long*)(self + 0x1AFB0) = 0;
        }
        unsigned char sp[0x1FC];
        memcpy(sp, WST, 0x1FC);
        fn_8020AD6C(0, WST);
        WGL_SetColorUpdate__FUc(1);
        if (*(unsigned long*)(WST + 0x131) != 0 || *(unsigned long*)(WST + 0x00) != 0) {
            fn_803403A0(0);
            *(unsigned char*)(WST + 0x131) = 0;
        }
        unsigned long k = 0;
        unsigned long off = 0;
        do {
            if (*(unsigned long*)(WST + off + 0xB0) != 0 || *(unsigned long*)(WST + off + 0xF0) != 0 ||
                *(unsigned long*)(WST + 0x00) != 0) {
                *(unsigned long*)(WST + off + 0xB0) = 0;
                *(unsigned long*)(WST + off + 0xF0) = 0;
                fn_8033FB30(k, 0, 0);
            }
            GXSetTevDirect(k);
            k += 1;
            off += 4;
        } while (k < 8);
        lbl_8054E1C8->SetFog(_GXFogType_Placeholder, 0.0f, 0.0f, 0.0f, 0.0f,
                             *(unsigned long*)(WST + 0x1D4));
        fn_8020B190(7, 0, 1, 0, 0);
        fn_8020B248(0);
        if (*(void**)(self + 0x1AFA8) != 0) {
            FB_FreeAll__13AFX_S_BuffersFv();
        }
        for (unsigned long i = 0; i < *(unsigned long*)(self + 0x19E40); i++) {
            unsigned char* rec = (unsigned char*)(self + 0x19DE0 + i * 8);
            if (arg1 == *(unsigned short*)rec && (*(unsigned short*)(rec + 2) & (1 << fn_802825D4(arg0))) != 0) {
                K3D_HLSL_Instance* inst = *(K3D_HLSL_Instance**)(rec + 4);
                if (inst != 0) {
                    long slot = *(long*)((char*)inst + 0x24);
                    if (slot != -1) {
                        AFX_T* p = (AFX_T*)((void**)*(void**)(self + 0x1AFB8))[slot];
                        if ((*(unsigned long*)((char*)p + 4) & 1) == 0) {
                            *(unsigned long*)((char*)p + 0x10) = *(unsigned long*)(self + 0x870);
                            *(unsigned long*)((char*)p + 0x14) = *(unsigned long*)(self + 0x874);
                            p->v1();
                        }
                    }
                }
            }
        }
        ((WGL_HW_States*)sp)->Apply(1);
        unsigned long tmp = *(unsigned long*)((char*)lbl_8054E178 + 0x1AE0C);
        unsigned long spC = tmp;
        if (*(unsigned long*)(WST + 0x1D4) != tmp || *(unsigned long*)(WST + 0x00) != 0) {
            unsigned long sp8 = tmp;
            fn_80340080(&sp8);
            fn_8020A71C(WST + 0x1D4, (long*)&spC);
        }
        lbl_8054E178->RSFogged(*(unsigned long*)((char*)lbl_8054E178 + 0x5BC));
    }
}

// NONMATCHING: 98% store base register reloaded per store in target
// 0x80294C48: builds the default render-state block (sizes/offsets as in the stores below).
extern "C" void WGL_HW_States_Init__Fv() {
    if (lbl_8054E1C8 == 0) lbl_8054E1C8 = (WGL_HW_States*)fn_800400DC(lbl_804A807C, 0x1FC, 0x15);
    memset_generic(WST, -1, 0x1FC);
    *(unsigned long*)(WST + 0x00) = 0;
    *(unsigned char*)(WST + 0x04) = 1;
    *(unsigned long*)(WST + 0x08) = 3;
    *(unsigned char*)(WST + 0x0C) = 1;
    memset_generic(WST + 0x10, 0, 0x24);
    memset_generic(WST + 0x34, 0, 0x50);
    *(unsigned long*)(WST + 0x84) = 7;
    *(unsigned char*)(WST + 0x88) = 0;
    *(unsigned long*)(WST + 0x8C) = 1;
    *(unsigned long*)(WST + 0x90) = 7;
    *(unsigned char*)(WST + 0x94) = 0;
    *(unsigned char*)(WST + 0x95) = 0;
    *(unsigned long*)(WST + 0x98) = 0;
    *(unsigned long*)(WST + 0x9C) = 0;
    *(unsigned long*)(WST + 0xA0) = 0;
    *(unsigned long*)(WST + 0xA4) = 5;
    *(unsigned char*)(WST + 0xA8) = 1;
    *(unsigned char*)(WST + 0xA9) = 1;
    *(unsigned char*)(WST + 0xAA) = 1;
    *(unsigned char*)(WST + 0xAB) = 0;
    *(unsigned long*)(WST + 0xAC) = 1;
    *(unsigned char*)(WST + 0x130) = 1;
    *(unsigned char*)(WST + 0x131) = 1;
    *(unsigned char*)(WST + 0x1C4) = 1;
    *(unsigned char*)(WST + 0x1CC) = 1;
    *(unsigned char*)(WST + 0x1CD) = 1;
    for (unsigned long off = 0; off < 0x10 * 4; off += 4) {
        *(unsigned long*)(WST + 0xB0 + off) = 0;
        *(unsigned long*)(WST + 0xF0 + off) = 0;
    }
    memset_generic(WST + 0x134, 0, 0x68);
    memset_generic(WST + 0x19C, 0, 0x1A);
    *(unsigned long*)(WST + 0x1B8) = 0;
    GXSetCurrentMtx(0);
    *(unsigned long*)(WST + 0x1BC) = 0;
    *(unsigned long*)(WST + 0x1C0) = 0;
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xA, 0, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xC, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetDstAlpha(0, 0);
    *(unsigned long*)(WST + 0x1E8) = 0;
    *(unsigned long*)(WST + 0x1EC) = 0x11;
    *(unsigned long*)(WST + 0x1F0) = 0;
    fn_8033FC30(*(unsigned long*)(WST + 0x1E8), *(unsigned long*)(WST + 0x1EC), *(unsigned long*)(WST + 0x1F0));
    long spC = 0;
    fn_8020A71C(WST + 0x1F4, &spC);
    *(unsigned long*)(WST + 0x1F8) = 0x1000000 - 1;
    unsigned long sp8 = *(unsigned long*)(WST + 0x1F4);
    GXSetCopyClear(&sp8, *(unsigned long*)(WST + 0x1F8));
    *(unsigned long*)(WST + 0x1C8) = 0xA;
    lbl_8054E1C8->Apply(0);
}

// 0x802954E0
extern "C" void WGL_ClearXFBRq__Fv() {
    lbl_8054D27C[0] = 1;
    lbl_8054D27C[1] = 1;
}

// NONMATCHING: 94% target spills the polled tick to the stack
// 0x802954F4
extern "C" void WGL_WaitDrawSync__Fv() {
    OSGetTick();
    GXSetDrawSync(0xC0DE);
    fn_8033C330();
    for (;;) {
        unsigned short t = fn_8033C7C0();
        if (lbl_8054E208 >= 0x12C) {
            lbl_8054E204 = 1;
            break;
        }
        if (t == 0xC0DE) break;
    }
    GXSetDrawSync(0xC1DE);
}

// 0x80295564
void K3D_S::LockDisplay() {
    fn_80024D20((char*)this + 0x1ADD4);
    fn_8033B2B0();
}

// 0x80295590
void K3D_S::UnlockDisplay() {
    fn_80024D24((char*)this + 0x1ADD4);
}

// 0x8029559C
void K3D_S::DisplayBlackScreen(unsigned long on) {
    char* self = (char*)this;
    if (*(long*)(self + 0x1ADEC) == 0 && lbl_8054EA98 == 0) fn_80073E84(1);
    *(unsigned long*)(self + 0x1ADEC) = on;
}

// 0x802955F4 (unnamed; GPU frame-end / reset handler): when the reset flag is set, re-initialises the GX
// state and the vertex formats; otherwise it takes the next finished GPU frame from DoneQ.
// NONMATCHING: 92% register order of the QItem copy and reset sequence
extern "C" void fn_802955F4() {
    if (lbl_8054E204 != 0) {
        lbl_8054E204 = 0;
        fn_8006D598(lbl_8042D050, OSGetTick());
        fn_8006D598(lbl_8042D068);
        long saved = fn_8033CAB0(0);
        fn_802D7700(1);
        fn_802D7570();
        fn_802D65B0();
        fn_802D5CA0(0);
        fn_802D5CF0(0);
        GXSetBreakPtCallback(0);
        fn_8033CB90(0);
        GXAbortFrame();
        long level = OSDisableInterrupts();
        lbl_8054E178->BaseGXInit();
        lbl_8054E178->ResetXFBs();
        fn_8033CB90(0);
        fn_8033C330();
        fn_8033C7D0();
        OSRestoreInterrupts(level);
        lbl_8054E178->InitVertexFormats();
        fn_8033CAB0(saved);
        fn_802D5CA0(fn_802986F0);
        fn_802D5CF0(fn_80298778);
        GXSetBreakPtCallback((void*)BPCallback);
        fn_802D7700(0);
        fn_802D7570();
        fn_802D65B0();
        fn_802D65B0();
        return;
    }
    QItem_ sp8 = dequeue__FP6Queue_((Queue_*)DoneQ);
    QItem_ sp14;
    sp14 = sp8;
    ((K3D_VertexBufferManager_WII*)*(void**)((char*)lbl_8054E178 + 0x8E0))->NextGPUFrame();
}

// 0x80295738: QItem assignment copies three words and returns this.
QItem_& QItem_::operator=(const QItem_& o) {
    f0 = o.f0;
    f4 = o.f4;
    f8 = o.f8;
    return *this;
}
