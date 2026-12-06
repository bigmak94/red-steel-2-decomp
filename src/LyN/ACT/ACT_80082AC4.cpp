// ACT / ViD / EVE track engine 0x80082AC4-0x80084158 (packet D0412).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_tt_Matrix44

struct MTH_tt_TrMatrix; struct MTH_tt_Box; struct ViD_tt_View;
struct EVE_tt_ListTracks; struct EVE_tt_ListParams;

// Event object at the head of an ACT entry (its vptr is at +0).
struct EVE {
    void AnimSoundEvent_StopSoundWithAnim(const EVE_tt_ListTracks*, EVE_tt_ListParams*);
    void SetCurTimeTrl(const EVE_tt_ListTracks*, EVE_tt_ListParams*, float, unsigned long, unsigned long,
                       unsigned long, unsigned long, unsigned long);
};

struct MDF {
    void CallCallback(unsigned long, void*);
};

struct K3D_Camera {
    static unsigned char u8_ComputeVisibilityLODVP(MTH_tt_Vector3*, MTH_tt_Vector3*, const MTH_tt_TrMatrix*,
                                            const MTH_tt_Matrix44*, float);
};

struct ViD {
    unsigned char u8_GetBoxRenderMaxRatio(MTH_tt_TrMatrix*, MTH_tt_Box*);
    unsigned char* pu8_ViewLoad(ViD_tt_View*, unsigned char*);
};

extern char* lbl_8054DD84;                  // ViD singleton (view records at +id*0xA4+0x77B4)
extern char* lbl_8054E178;                  // K3D render root
extern unsigned long lbl_8054E190;          // non-zero: run the visibility hook
extern float lbl_8054E18C;
extern char lbl_804C1A18[0xF8];
extern unsigned long lbl_8054DDB0;          // ACT nesting counter
extern unsigned long lbl_8054DDAC;          // ACT enable flag
extern float lbl_8054F060;                  // 0.0f
extern float lbl_8054F078;                  // 1.0f
extern float lbl_8054F158;
extern float lbl_8054F288;                  // 60.0f

extern "C" void* fn_802A2B1C(char* view);   // view accessors
extern "C" float fn_802A2B3C(char* view);
extern "C" void fn_801109FC(unsigned char* ent, long a, long b);
extern "C" void fn_801944E0(void* a, void* b, void* c, unsigned long d);
extern "C" void* fn_800CA5F4(void* base, unsigned short idx, unsigned short k);
extern "C" void fn_800887D0();
extern "C" void fn_80088604(void* a, char* b, unsigned short c);
extern "C" long fn_80088928(char* a, unsigned long b, void* c, float d);
extern "C" void fn_800886B4(char* a, unsigned long b);
extern "C" void fn_8009B704(void* a, void* b, void* c, void* d, unsigned long e);
extern "C" void fn_80087EC8(char* a);
extern "C" void fn_80087FAC(char* a, unsigned long b);
extern "C" void* fn_80193734(void* a, char* b);
extern "C" long fn_80193658(void* a, char* b, unsigned short c, unsigned long d);
extern "C" float fn_80196B88(void* a, unsigned long b);
extern "C" void fn_80196F4C(void* a, void* b, unsigned long c, unsigned long d, unsigned long e, float f);
extern "C" float fn_80196C68(void* a, void* b, unsigned long c);
extern "C" void* fn_800883DC(char* a, unsigned long b, unsigned long c, unsigned long d);
extern "C" float fn_8027FC58(MTH_tt_Vector3*, MTH_tt_Vector3*, void*, void*, float);
extern "C" void fn_80083A44(char* self, unsigned long idx, unsigned long old, unsigned long two);
// NONMATCHING: 95.9% register allocation of the slot reset
extern "C" long fn_8008356C(char* self, unsigned long id, unsigned char a5, unsigned char a6, unsigned char a7, unsigned long idx, unsigned long a9, unsigned long a10, float f);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" float fn_8002CE54(void* cursor, long kind, long flags);
extern "C" void fn_8002D1D0(void* dst, void* cur, unsigned char mode, const char* name);
extern "C" void fn_8002D2B8(void* dst, void* cur, unsigned char mode, const char* name);
extern "C" void fn_8002DD9C(void* dst, void* cur, unsigned char mode, const char* name);
extern "C" void fn_802A2770(void* view);
extern "C" void fn_802A2B78(void* view);
extern "C" void fn_802A2B44(void* view);
extern "C" void fn_80083024(...);
struct K3D_BasicCamera { void SetMatrix(const MTH_tt_Matrix44* m); void SetPerspective(unsigned long on); };
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset_generic(void* p, int c, unsigned long n);

typedef void* (*VFnP)(void*);
typedef long (*VFn6)(void*, void*, unsigned long, void*, float, float);
typedef void (*VFnV)(void*, void*);

// Entry of the ACT table: self + id*4 + 0x30 holds a pointer to the entry.
static inline unsigned char* ACT_Ent(char* self, unsigned long id) { return *(unsigned char**)(self + id * 4 + 0x30); }

// Virtual call through the vptr at obj+0 (slot at byte offset off).
static inline void* VCallSlot(void* obj, unsigned long off) {
    void** vt = *(void***)obj;
    return ((VFnP)(*(void**)((char*)vt + off)))(obj);
}

extern "C" long fn_80082AC4(void* self, long id, float* f, void** p, unsigned long flag);
// ---- 0x80082B1C: visibility test for entry id
// Object queried through its vtable (slot 0xC4 returns a record whose +0x14 is the visibility helper).
struct ACT_VisObj {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24();
    virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28(); virtual void f29();
    virtual void f30(); virtual void f31(); virtual void f32(); virtual void f33(); virtual void f34();
    virtual void f35(); virtual void f36(); virtual void f37(); virtual void f38(); virtual void f39();
    virtual void f40(); virtual void f41(); virtual void f42(); virtual void f43(); virtual void f44();
    virtual void f45(); virtual void f46();
    virtual char* GetVisRecord();                                   // vtable +0xC4
};
struct ACT_VisHelperBase { long pad0; };
// Visibility helper: its vptr is at +4.
struct ACT_VisHelper : ACT_VisHelperBase {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8();
    virtual long IsVisible(void* head, unsigned long hook, void* data, float a, float b);   // vtable +0x2C
    virtual void f10();
    virtual void GetFrustum(void* out);                                                   // vtable +0x34
};
struct ACT_VisFrustum { MTH_tt_Vector3 a, b, c; };

extern "C" long fn_80082B1C(void* u, long id, ACT_VisObj* self, ACT_VisHelper* inner, unsigned char* outB, float* outF) {
    void* pC;
    float f8;
    ACT_VisFrustum fr;
    if (outB) *outB = 0;
    if (outF) *outF = lbl_8054F158;
    if (!self) return 0;
    if (id < 0) return 0;
    if (!inner) {
        if (!self->GetVisRecord()) return 0;
        inner = *(ACT_VisHelper**)(self->GetVisRecord() + 0x14);
        if (!inner) return 0;
    }
    unsigned long flag;
    if (id >= 10) {
        id -= 10;
        flag = 1;
    } else {
        flag = 0;
    }
    if (!fn_80082AC4(lbl_8054DD84, id, &f8, &pC, flag)) return 0;
    unsigned char* ent = *(unsigned char**)((char*)self + 0x18);
    if (*(unsigned long*)(ent + 0x18) & 0x08000000) fn_801109FC(ent, 1, 1);
    unsigned char* head = *(unsigned char**)ent;
    if (lbl_8054E190) {
        if (!inner->IsVisible(head, lbl_8054E190, lbl_804C1A18 + 0x40, lbl_8054E18C, *(float*)(lbl_8054E178 + 0x1ABC8))) return 1;
    }
    inner->GetFrustum(&fr);
    if (outB) *outB = K3D_Camera::u8_ComputeVisibilityLODVP(&fr.b, &fr.c, (const MTH_tt_TrMatrix*)head, (const MTH_tt_Matrix44*)pC, f8);
    if (outF) *outF = fn_8027FC58(&fr.b, &fr.c, head, pC, f8);
    return 1;
}

// fn_80082AC4 is defined after its caller so CodeWarrior does not inline it into fn_80082B1C.
// ---- 0x80082AC4: view record lookup (id), out float + out pointer
// NONMATCHING: 99.5% unused flag argument, register order differs
extern "C" long fn_80082AC4(void* self, long id, float* f, void** p, unsigned long flag) {
    char* v = lbl_8054DD84 + id * 0xA4 + 0x77B4;
    *p = fn_802A2B1C(v);
    *f = fn_802A2B3C(v);
    return 1;
}

// ---- 0x80082D08: stub returning 0
extern "C" void* fn_80082D08() { return 0; }

// ---- 0x80082D10: ViD::u8_GetBoxRenderMaxRatio(TrMatrix*, Box*)
unsigned char ViD::u8_GetBoxRenderMaxRatio(MTH_tt_TrMatrix* tr, MTH_tt_Box* box) {
    unsigned char best = 0;
    for (unsigned long i = 0; i < 5; i++) {
        char* self = (char*)this + i * 0xA4;
        if (!(*(unsigned long*)(self + 0x7850) & 0x80)) {
            void* pC;
            float f8;
            fn_80082AC4(this, i, &f8, &pC, 0);
            unsigned char r = K3D_Camera::u8_ComputeVisibilityLODVP((MTH_tt_Vector3*)((char*)box + 0xC), (MTH_tt_Vector3*)((char*)box + 0x18), (const MTH_tt_TrMatrix*)tr, (const MTH_tt_Matrix44*)pC, f8);
            if (r > best) best = r;
        }
    }
    return best;
}

// NONMATCHING: 99.9% the format string is pooled here, so the lis/addi relocations name a different label
// ---- 0x80082DC0: ViD::pu8_ViewLoad(ViD_tt_View*, unsigned char*): read one view record from the data cursor
unsigned char* ViD::pu8_ViewLoad(ViD_tt_View* view, unsigned char* data) {
    unsigned char* p = data;
    unsigned long ver = fn_8002CCDC(&p, 2, 0, 0);
    if (ver > 5) {
        fn_80083024("[ViD]FAT4021: Can't load view info of this world, too recent for this LyN version (data version: %d, max supported: %d). 
", ver, 5);
        return 0;
    }
    memset(view, 0, 0xA4);
    if (ver < 5) fn_8002D1D0(0, &p, 1, 0);
    fn_802A2770(view);
    MTH_tt_Matrix44 m;
    fn_8002D2B8(&m, &p, 2, 0);
    ((K3D_BasicCamera*)view)->SetMatrix(&m);
    fn_8002CE54(&p, 2, 0);
    fn_802A2B78(view);
    fn_8002CE54(&p, 2, 0);
    fn_802A2B44(view);
    if (ver == 1) {
        fn_8002CE54(&p, 2, 0);
        fn_8002CE54(&p, 2, 0);
        fn_8002CE54(&p, 2, 0);
        fn_8002CE54(&p, 2, 0);
    }
    unsigned long flags = fn_8002CCDC(&p, 2, 0, 0);
    *(unsigned long*)((char*)view + 0x9C) = flags;
    ((K3D_BasicCamera*)view)->SetPerspective(!((flags & 0x10) | (flags & 0x20000)));
    unsigned long y = fn_8002CCDC(&p, 2, 0, 0);
    *(unsigned long*)((char*)view + 0xA0) = y;
    if (ver < 4) *(unsigned long*)((char*)view + 0xA0) = y | 0x40000;
    if (ver < 5) fn_8002D2B8(0, &p, 1, 0);
    if (ver < 5) fn_8002D2B8(0, &p, 1, 0);
    if (ver == 1) {
        fn_8002D2B8(0, &p, 1, 0);
        fn_8002D2B8(0, &p, 1, 0);
        fn_8002D2B8(0, &p, 1, 0);
        fn_8002DD9C(0, &p, 1, 0);
        fn_8002DD9C(0, &p, 1, 0);
        fn_8002DD9C(0, &p, 1, 0);
        fn_8002DD9C(0, &p, 1, 0);
    }
    return p;
}

// ---- 0x80083024: vararg trace stub (no named arguments)
extern "C" void fn_80083024(...) {}

// ---- 0x80083074: (re)load an ACT entry from a template p5 (returns fn_80193658 result)
// NONMATCHING: 95.3% block layout of the event reload branch
extern "C" long fn_80083074(char* self, unsigned long idx, void* p5) {
    unsigned char* e = ACT_Ent(self, idx);
    unsigned long changed = 0;
    if (*(unsigned long*)(e + 0x38)) fn_800887D0();
    if (*(unsigned long*)(e + 0x30) & 4) {
        if (*(unsigned short*)(e + 0x28) == 0) fn_80088604(*(void**)(e + 0x2C), self, *(unsigned short*)(e + 0x2A));
        lbl_8054DDB0++;
    }
    if (*(void**)e) {
        ((EVE*)*(void**)e)->AnimSoundEvent_StopSoundWithAnim((const EVE_tt_ListTracks*)(e + 4), (EVE_tt_ListParams*)p5);
        fn_80193734(*(void**)e, self);
        lbl_8054DDB0--;
    }
    long r = -1;
    if (lbl_8054DDAC && (*(unsigned long*)(e + 0x30) & 2) && p5 && *(unsigned long*)((char*)p5 + 0x20))
        r = fn_80088928(self, idx, p5, 0.0f);
    if (*(void**)e != p5) changed = 1;
    if (r != -1) {
        unsigned char* rec = (unsigned char*)*(void**)((char*)p5 + 0x1C) + r * 8;
        *(unsigned long*)(e + 0x2C) = *(unsigned long*)(rec + 4);
        *(unsigned short*)(e + 0x2A) = *(unsigned short*)(rec + 2);
        *(unsigned short*)(e + 0x28) = *(unsigned short*)(rec + 0);
        *(void**)e = p5;
        fn_800886B4(self, idx);
    } else {
        *(unsigned long*)(e + 0x30) &= ~2UL;
        fn_8009B704(*(void**)(self + 0x18), p5, e, e + 4, *(unsigned long*)(self + 0x28));
        lbl_8054DDB0++;
    }
    if (changed) fn_80087EC8(self);
    return fn_80193658(p5, self, (unsigned short)idx, 0);
}

// ---- 0x80083218: EVE stop sound for entry id
extern "C" void fn_80083218(char* self, unsigned long id, void* p5) {
    unsigned char* ent = ACT_Ent(self, id);
    if (*(void**)ent) {
        ((EVE*)*(void**)ent)->AnimSoundEvent_StopSoundWithAnim((const EVE_tt_ListTracks*)(ent + 4), (EVE_tt_ListParams*)p5);
    }
    fn_801944E0(*(void**)(self + 0x18), ent + 4, *(void**)ent, 0);
}

// ---- 0x80083274: set/clear one bit (code = 16-bit index, on)
// NONMATCHING: 95.0% bit set/clear register allocation
extern "C" void fn_80083274(char* self, unsigned long id, unsigned long code, unsigned long on) {
    unsigned short c = (unsigned short)code;
    if (c > 0xFE) return;
    if (id >= 5) return;
    unsigned long w = c >> 5;
    unsigned long bit = code & 31;
    if (on) {
        unsigned long* p = (unsigned long*)(ACT_Ent(self, id) + w * 4 + 0x188);
        *p = *p | (1UL << bit);
    } else {
        unsigned long* p = (unsigned long*)(ACT_Ent(self, id) + w * 4 + 0x188);
        *p = *p & ~(1UL << bit);
    }
}

// ---- 0x800832F4: test bit code in a flag array (1 if words is NULL)
extern "C" long fn_800832F4(unsigned long* words, unsigned long code) {
    if (words == 0) return 1;
    return (words[(unsigned short)code >> 5] & (1UL << (code & 31))) != 0;
}

// ---- 0x80083330: clamp f to [0,1] and store at +0x178
// NONMATCHING: 93.4% clamp branch layout
extern "C" void fn_80083330(char* self, unsigned long id, float f) {
    if (id >= 5) return;
    if (!(f >= lbl_8054F060)) f = lbl_8054F060;
    else if (f > lbl_8054F078) f = lbl_8054F078;
    *(float*)(ACT_Ent(self, id) + 0x178) = f;
}

// ---- 0x80083370: EVE stop sound + recompute frame time for entry id
extern "C" void fn_80083370(char* self, unsigned long id, void* p5) {
    char* slot = self + id * 4;
    unsigned char* ent = *(unsigned char**)(slot + 0x30);
    if (ent[0x17E] & 2) {
        if (*(void**)ent) ((EVE*)*(void**)ent)->AnimSoundEvent_StopSoundWithAnim((const EVE_tt_ListTracks*)(ent + 4), (EVE_tt_ListParams*)p5);
        ent[0x17E] = (unsigned char)((int)ent[0x17E] & ~2);
        if (ent[0x17E] & 0x80) {
            void* base = ((void**)*(void**)(self + 0x20))[*(unsigned short*)(*(unsigned char**)(slot + 0x30) + 0x48)];
            unsigned char* e2 = *(unsigned char**)(slot + 0x30);
            char* r3 = (char*)fn_800CA5F4(base, e2[0x4A], 0xFFFE);
            if (r3) ent[0x17D] = r3[4];
        }
        *(float*)(ent + 0x1A8) = *(float*)(ent + 0x180) / ((float)(ent[0x17D] + 1) / lbl_8054F288);
    }
}

// ---- 0x80083464: find/validate a slot and call 8356C
// The slot search is written with gotos: a for loop becomes a bdnz counter loop, the target tests idx at the top.
extern "C" long fn_80083464(char* self, unsigned long id, float f, unsigned long a5, unsigned long a6,
                            unsigned long a7, unsigned long idx, unsigned long a9) {
    if (!*(void**)(self + 0x20)) return -1;
    if ((unsigned short)id >= 0x200) return -1;
    if (f < lbl_8054F060) f = lbl_8054F060;
    else if (f > lbl_8054F078) f = lbl_8054F078;
    if (idx == 0) {
        idx = 1;
        goto test;
    next:
        idx++;
    test:
        if (idx >= 5) goto done;
        {
            unsigned char* e = ACT_Ent(self, idx);
            if ((e[0x17E] & 1) && (unsigned short)id != *(unsigned short*)(e + 0x48)) goto next;
        }
    done:
        if (idx == 5) return -1;
    } else {
        unsigned char* e;
        if (idx - 1 > 3 || ((e = ACT_Ent(self, idx))[0x17E] & 1) && (unsigned short)id != *(unsigned short*)(e + 0x48)) return -1;
    }
    return fn_8008356C(self, (unsigned short)id, (unsigned char)a5, (unsigned char)a6, (unsigned char)a7, idx, 0, a9, f);
}

// ---- 0x8008356C: (re)initialise a slot (idx) for id; returns idx or -1
// NONMATCHING: 95.9% register allocation of the slot reset
extern "C" long fn_8008356C(char* self, unsigned long id, unsigned char a5, unsigned char a6, unsigned char a7,
                            unsigned long idx, unsigned long a9, unsigned long a10, float f) {
    unsigned char* e = ACT_Ent(self, idx);
    if ((e[0x17E] & 1) && (e[0x17E] & 2) && (unsigned short)id == *(unsigned short*)(e + 0x48) && !a9) return idx;
    unsigned char* e2 = *(unsigned char**)(*(char**)(self + 0x20) + (unsigned short)id * 4);
    if (e2 && e2[0x140]) {
        unsigned char* h = *(unsigned char**)e2;
        *(float*)(e + 0x4C) = lbl_8054F078;
        *(unsigned short*)(e + 0x48) = (unsigned short)id;
        *(unsigned short*)(e + 0x174) = 0xFFFF;
        e[0x4A] = 0;
        e[0x4B] = 0;
        *(unsigned long*)(e + 0x170) = 0;
        fn_80083074(self, idx, h);
        *(float*)(e + 0x180) = lbl_8054F060;
        *(float*)(e + 0x184) = lbl_8054F060;
        *(float*)(e + 0x178) = f;
        e[0x17C] = a6;
        e[0x17D] = a7;
        e[0x17E] = a5;
        e[0x17E] |= 1;
        e[0x17E] |= 2;
        *(float*)(e + 0x1A8) = lbl_8054F078;
        if (a5 & 8) e[0x17E] |= 8;
        if (a5 & 4) memset_generic(e + 0x188, -1, 0x20);
        else if (a10) memcpy(e + 0x188, (void*)a10, 0x20);
        else memset(e + 0x188, 0, 0x20);
        fn_80087FAC(self, idx);
        return idx;
    }
    fn_80087FAC(self, idx);
    return -1;
}

// ---- 0x80083738: memset(p, 0, n)
extern "C" void fn_80083738(void* p, unsigned long n) { memset(p, 0, n); }

// ---- 0x80083744: entry init helper calling 8356C with a looked-up byte
// NONMATCHING: 95.3% argument register order
extern "C" long fn_80083744(char* self, unsigned long id, unsigned long a3, unsigned long a4, unsigned long a5, float f) {
    if (!*(void**)(self + 0x20)) return -1;
    if ((unsigned short)id >= 0x200) return -1;
    unsigned char v = 0;
    void* p = fn_800883DC(self, a4, a3, 0);
    if (p) v = ((unsigned char*)p)[4];
    return fn_8008356C(self, (unsigned short)id, (unsigned char)(a3 | 0x80), v, 0, a4, a5, 0, f);
}

// ---- 0x800837F8: store float at +0x4C
extern "C" void fn_800837F8(char* self, unsigned long id, float f) {
    if (id >= 6) return;
    *(float*)(ACT_Ent(self, id) + 0x4C) = f;
}

// ---- 0x80083814: EVE set current time
extern "C" void fn_80083814(char* self, unsigned long id, unsigned long t, unsigned long flag,
                            unsigned long a7, unsigned long a8, unsigned long a9, unsigned long a10) {
    unsigned char* ent = ACT_Ent(self, id);
    ((EVE*)*(void**)ent)->SetCurTimeTrl((const EVE_tt_ListTracks*)(ent + 4), 0, 0.0f, 0,
                                        (unsigned short)t + 1, 1, 1, a10);
    if (!flag) *(unsigned long*)(ent + 0x170) |= 1;
}

// ---- 0x8008388C: set the time of an entry, clamped to the track length
// NONMATCHING: 90.3% loop layout and float saves
extern "C" void fn_8008388C(char* self, unsigned long idx, unsigned long a2, float f) {
    unsigned char* e = ACT_Ent(self, idx);
    unsigned char* h = *(unsigned char**)e;
    float lim = fn_80196B88(h, 0);
    if (!(f >= lbl_8054F060)) f = lbl_8054F060;
    else if (f > lim) f = lim;
    if (h) {
        for (unsigned long i = 0; i < *(unsigned long*)(h + 4); i++)
            fn_80196F4C(h, e + 4, i, 1, 0, f);
    }
    if (!a2) *(unsigned long*)(e + 0x170) |= 1;
}

// ---- 0x80083964: clamp f to [0,1], scale by the track length, forward to 8388C
// NONMATCHING: 94.9% clamp and multiply order
extern "C" void fn_80083964(char* self, unsigned long idx, unsigned long a2, float f) {
    if (!(f >= lbl_8054F060)) f = lbl_8054F060;
    else if (f > lbl_8054F078) f = lbl_8054F078;
    fn_8008388C(self, idx, a2, f * fn_80196B88(*(void**)ACT_Ent(self, idx), 0));
}

// ---- 0x80083A08: store byte at +0x1B7
extern "C" void fn_80083A08(char* self, unsigned long id, unsigned char v) {
    ACT_Ent(self, id)[0x1B7] = v;
}

// ---- 0x80083A1C: store f at +0x1BC, lower +0x1B8 to it if larger
// NONMATCHING: 97.5% compare branch layout
extern "C" void fn_80083A1C(char* self, unsigned long id, float f) {
    unsigned char* ent = ACT_Ent(self, id);
    *(float*)(ent + 0x1BC) = f;
    float a = *(float*)(ent + 0x1B8);
    float b = *(float*)(ent + 0x1BC);
    if (a > b) *(float*)(ent + 0x1B8) = b;
}

// NONMATCHING: 91.5% register allocation and a few reloads of the entry pointer; logic checked against the asm
extern unsigned long lbl_8054DF80;
extern float lbl_8054DF84;
extern float lbl_8054DBB8;
extern "C" void fn_800865F8(char* a, float b);
extern "C" float fn_80083F60(char* self, unsigned long id);
struct ACT { float f32_FindBlendTime(unsigned long idx, float f); };
extern "C" void fn_80083A44(char* self, unsigned long idx, unsigned long v, unsigned long fl) {
    char* sub = *(char**)(self + 0x28);
    if (sub && *(unsigned long*)(sub + 0x20) == 0) return;
    char* tbl = *(char**)(self + 0x20);
    if (!tbl) return;
    if ((unsigned short)v >= 0x200) return;
    char* rec = *(char**)(tbl + (unsigned short)v * 4);
    if (!rec) return;
    if (((unsigned char*)rec)[0x142] & 4) {
        if (*(unsigned long*)(self + 0x24) == 0) return;
    }
    unsigned char* ent = ACT_Ent(self, idx);
    if (*(unsigned short*)(ent + 0x48) == (unsigned short)v && !(*(unsigned long*)(ent + 0x170) & 2) && !(fl & 1)) {
        *(unsigned long*)(ent + 0x1B0) = 0;
        return;
    }
    unsigned char* cur = *(unsigned char**)(ent + 0x1B0);
    if (cur && *(unsigned short*)(ent + 0x1B4) == (unsigned short)v) return;
    if (lbl_8054DF80) {
        *(unsigned short*)(ent + 0x1C4) = (unsigned short)v;
        *(float*)(ent + 0x1C8) = lbl_8054DF84;
        *(unsigned long*)(ent + 0x1CC) = fl;
        *(unsigned short*)(ent + 0x174) = 0xFFFF;
        return;
    }
    unsigned long r27 = v;
    float f30, f31;
    *(void**)(ent + 0x1B0) = fn_800883DC(self, idx, (unsigned short)v, fl);
    f31 = lbl_8054F060;
    ent[0x1B6] = 0;
    f30 = f31;
    unsigned char* nb = *(unsigned char**)(ent + 0x1B0);
    if (nb) {
        if (cur && *(unsigned short*)(cur + 2) == *(unsigned short*)(nb + 2)) {
            *(unsigned short*)(ent + 0x1B4) = (unsigned short)v;
            if (ent[0x1B7]) {
                float f3 = *(float*)(ent + 0x1BC);
                if (f3 > f31) f30 = f3 / ((float)(ent[0x1B7] + 1) / lbl_8054F288);
            }
            ent[0x1B7] = nb[4];
            if (ent[0x1B7]) {
                if (f30 > f31) f30 = f30 * ((float)(ent[0x1B7] + 1) / lbl_8054F288);
            }
            fn_80083A1C(self, idx, f30);
            return;
        }
        ent[0x1B6] = nb[5];
        if (ent[0x1B6] & 3) {
            f30 = fn_80083F60(self, idx);
            f31 = fn_80196B88(*(void**)ACT_Ent(self, idx), 0);
        } else if (ent[0x1B6] & 4) {
            *(unsigned long*)(ent + 0x1AC) = *(unsigned long*)ent;
            f30 = fn_80083F60(self, idx);
        }
        ACT_Ent(self, idx)[0x1B7] = nb[4];
        fn_80083A1C(self, idx, 0.0f);
        *(float*)(ent + 0x1C0) = lbl_8054DBB8;
        *(unsigned short*)(ent + 0x1B4) = (unsigned short)v;
        r27 = *(unsigned short*)(*(unsigned char**)(ent + 0x1B0) + 2);
        if ((unsigned short)r27 == 0xFFFF) {
            r27 = *(unsigned short*)(ent + 0x1B4);
            *(unsigned short*)(ent + 0x1B4) = 0xFFFF;
            *(unsigned long*)(ent + 0x1B0) = 0;
        }
    }
    char* rec2 = *(char**)(*(char**)(self + 0x20) + (unsigned short)r27 * 4);
    void* h = 0;
    if (rec2 && ((unsigned char*)rec2)[0x140]) {
        h = *(void**)rec2;
        if (ent[0x1B6]) *(unsigned long*)(ent + 0x30) &= ~2UL;
        *(float*)(ent + 0x4C) = lbl_8054F078;
        *(unsigned short*)(ent + 0x48) = (unsigned short)r27;
        *(unsigned short*)(ent + 0x174) = 0xFFFF;
        ent[0x4A] = 0;
        ent[0x4B] = 0;
        *(unsigned long*)(ent + 0x170) = 0;
        fn_80083074(self, idx, h);
        if (ent[0x1B6]) {
            float f29 = lbl_8054F060;
            if (ent[0x1B6] & 3) {
                float f1 = fn_80196B88(*(void**)ent, 0);
                if (ent[0x1B6] & 1) f29 = f1 * (f30 / f31);
                else f29 = f1 * (lbl_8054F078 - f30 / f31);
                fn_8008388C(self, idx, 1, f29);
            } else if (ent[0x1B6] & 4) {
                f29 = ((ACT*)self)->f32_FindBlendTime(idx, f30);
                fn_8008388C(self, idx, 1, f29);
            }
            if (lbl_8054DDAC && (*(unsigned long*)(ent + 0x30) & 2) && *(void**)ent && *(unsigned long*)((char*)*(void**)ent + 0x20)) {
                long r = fn_80088928(self, idx, *(void**)ent, f29);
                if ((unsigned long)(r + 0x10000) != 0xFFFF) {
                    char* table = *(char**)((char*)*(void**)ent + 0x1C);
                    char* rc = table + r * 8;
                    *(unsigned long*)(ent + 0x2C) = *(unsigned long*)(rc + 4);
                    *(unsigned short*)(ent + 0x2A) = *(unsigned short*)(rc + 2);
                    *(unsigned short*)(ent + 0x28) = *(unsigned short*)(rc + 0);
                    fn_800886B4(self, idx);
                    lbl_8054DDB0--;
                }
            }
        }
    }
    fn_80087FAC(self, idx);
    if (h && !(fl & 2)) fn_800865F8(self, lbl_8054F060);
    unsigned long* n2 = *(unsigned long**)(ent + 0x1B0);
    if (n2 && *(unsigned short*)((char*)n2 + 2) == 0xFFFF) *(unsigned long*)(ent + 0x1B0) = 0;
}

// ---- 0x80083F60: float getter of entry (tail call into fn_80196C68 when a target exists)
extern "C" float fn_80083F60(char* self, unsigned long id) {
    unsigned char* ent = ACT_Ent(self, id);
    void* a = 0;
    void* b = 0;
    if (*(unsigned long*)(ent + 0x30) & 4) {
        if (*(unsigned short*)(ent + 0x28) == 0) {
            unsigned char* e2 = ACT_Ent(*(char**)(ent + 0x2C), id);
            a = *(void**)ent;
            b = e2 + 4;
        }
    } else {
        a = *(void**)ent;
        b = ent + 4;
    }
    if (a) return fn_80196C68(a, b, 0);
    return lbl_8054F060;
}

// ---- 0x80083FCC: per-frame step of entry idx (advances its track, fires events)
// NONMATCHING: 94.3% register allocation (self/idx/ent) and the null-check branch shape
extern "C" void fn_80083FCC(char* self, unsigned long idx) {
    unsigned char* ent = ACT_Ent(self, idx);
    unsigned char* r27 = *(unsigned char**)(ent + 0x40);
    unsigned char* r26 = *(unsigned char**)(ent + 0x44);
    if (!r27) return;
    if (r26) {
    unsigned long t4b = ent[0x4B] + 1;
    ent[0x4B] = t4b;
    unsigned long c = (unsigned char)t4b;
    if (c < r26[0xC]) {
        fn_80083218(self, idx, (void*)c);
        return;
    }
    fn_80087EC8(self);
    ent[0x4B] = 0;
    unsigned char cur = ent[0x4A];
    unsigned char r3v = (unsigned char)(cur + 1);
    if (r3v >= r27[0x140]) {
        if (idx == 0 && *(unsigned long*)(ent + 0x1B0) && *(unsigned short*)(ent + 0x1B4) != 0xFFFF) {
            unsigned char loc8[0x90];
            ((MDF*)self)->CallCallback(0x3E8000F, loc8);
            unsigned long old = *(unsigned short*)(ent + 0x1B4);
            *(unsigned short*)(ent + 0x1B4) = 0xFFFF;
            float f = *(float*)(ent + 0x4C);
            fn_80083A44(self, idx, old, 2);
            *(float*)(ent + 0x4C) = f;
            return;
        }
        r3v = r27[0x141];
    }
    if (cur != r3v) {
        if (r3v != 0xFF) {
            ent[0x4A] = r3v;
            fn_80087FAC(self, idx);
            ACT_Ent(self, idx)[0x1B7] = r26[0xD];
            fn_80083A1C(self, idx, 0.0f);
            fn_80083074(self, idx, *(void**)(*(unsigned char**)(ACT_Ent(self, idx) + 0x44)));
        } else {
            *(unsigned long*)(ent + 0x170) |= 2;
        }
    } else {
        ((void (*)(char*, long))fn_80083218)(self, idx);
    }
    }
}
