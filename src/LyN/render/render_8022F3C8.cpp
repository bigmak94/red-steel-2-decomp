// K3D_material_atomic: template list (items), variable get/set helpers, sub-template variable helpers,
// render-mask computation and stream loader at 0x8022F3C8-0x80230418.
// Layout: +0x00 u16 flags (0x1 finalized, 0x100, 0x2000, 0x4000, 0x8000 from the loader), +0x02 u16 count,
// +0x04 u32, +0x08 float, +0x0C items (void**, heap lbl_804A807C), +0x14 pointer to a render state (+0xC8 cache
// word cleared on change), +0x18 render mask (computed), +0x1C u32 mask input, +0x20/+0x24 u32 (version > 1).
// Sub-template object: +0x04 u32 flags (bit 0 = disabled), +0x14 u32 render mask. Its vtable slot k is at +4k.
#include "LyN/lyn.h"
#pragma pool_data on

extern char lbl_804A807C[0x480];            // K3D heap manager
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);
extern "C" void* fn_8022F27C(void* self);
extern "C" void* fn_8022AC90(void* buf);
extern "C" void fn_8002D720(void*, char**, long, long, long);
extern "C" unsigned long fn_8002CCDC(char**, long, long, long);
extern "C" unsigned short fn_8002CC1C(char**, long, long);
extern "C" float fn_8002CE54(char**, long, long);
extern "C" unsigned long fn_80026B40(unsigned long);
extern "C" void* fn_8003101C(void*, void*, unsigned long*, long, long, long);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" void fn_80083024(const char* fmt, ...);
extern "C" void* memset(void*, int, unsigned long);
struct LOA_tt_Ref;

// Sub-template (element of K3D_material_atomic::items). Only the slots this file calls are named; the
// index is the offset / 4 of the call (0x10 -> v04 ... 0x88 -> v34).
struct K3D_tmpl_base {
    virtual void v02();
    virtual void v03();
    virtual void v04(long del);                                  // 0x10 delete (arg 1)
    virtual unsigned long v05();                                 // 0x14
    virtual unsigned long v06();                                 // 0x18
    virtual void v07();
    virtual void v08();
    virtual unsigned long v09(char* pc);                         // 0x24 load, returns bytes used
    virtual void v10();
    virtual void v11();
    virtual void v12();                                          // 0x30
    virtual void v13();                                          // 0x34
    virtual void* v14(long copy);                                // 0x38 clone
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual float v20(unsigned long key);                        // 0x50
    virtual void v21(float value, unsigned long key);            // 0x54
    virtual void v22(float a, float b, unsigned long key);       // 0x58
    virtual void v23(unsigned long key, float a, float b, float c, float d);   // 0x5C
    virtual long v24(unsigned long key);                         // 0x60
    virtual void v25(unsigned long key, unsigned long value);    // 0x64
    virtual void v26();
    virtual void v27();
    virtual float v28(unsigned long b, unsigned long c);         // 0x70
    virtual void v29(float f, unsigned long b, unsigned long c, unsigned long z);     // 0x74
    virtual void v30(float a, float b, unsigned long c, unsigned long d, unsigned long z);   // 0x78
    virtual long v31(unsigned long b, unsigned long c);          // 0x7C
    virtual void v32(unsigned long b, unsigned long c, unsigned long d);   // 0x80
    virtual void v33(unsigned long b, unsigned long c);          // 0x84
    virtual void* v34(unsigned long b, unsigned long c);         // 0x88
    unsigned long f04;                                           // +0x04 flags (bit 0: disabled)
    char p08[0xc];
    unsigned long w14;                                           // +0x14 render mask
};

struct K3D_material_atomic {
    unsigned short h0;                                           // 0x00
    unsigned short count;                                        // 0x02
    unsigned long w04;                                           // 0x04
    float f08;                                                   // 0x08
    void** items;                                                // 0x0C
    unsigned long w10;                                           // 0x10
    void* w14;                                                   // 0x14
    unsigned long w18;                                           // 0x18
    unsigned long w1c;                                           // 0x1C
    unsigned long w20;                                           // 0x20
    unsigned long w24;                                           // 0x24

    void AllocTemplate(unsigned short n);
    unsigned long u32_LoadFromBufferBeforeInst(char* pc);
    char* pc_LoadFromBuffer(char* pc);
    static K3D_material_atomic* spo_Copy(K3D_material_atomic* src);
    static K3D_material_atomic* p_Callback_LoadMaterialAtomic(LOA_tt_Ref* ref);
    K3D_tmpl_base* po_GetTemplateMin(unsigned short a);
    long i32_GetVarInt(unsigned long a, unsigned long key);
    void SetVarInt(unsigned long a, unsigned long key, unsigned long value);
    void SetVarFloat(unsigned long a, unsigned long key, float value);
    void SetVarFloat2(unsigned long a, unsigned long key, float f1, float f2);
    long i32_GetSubTexVarInt(unsigned long a, unsigned long b, unsigned long c);
    void* i32_GetSubTexVarPointer(unsigned long a, unsigned long b, unsigned long c);
    void SetSubTexVarInt(unsigned long a, unsigned long b, unsigned long c, unsigned long d);
    void SetSubTexVarFloat(unsigned long a, unsigned long b, unsigned long c, float f);
    void SetSubTexVarFloat2(unsigned long a, unsigned long b, unsigned long c, float f1, float f2);
};

extern "C" void fn_8022F498(K3D_material_atomic* self) {
    for (unsigned short i = 0; i < self->count; i++) {
        ((K3D_tmpl_base*)self->items[i])->v13();
        ((K3D_tmpl_base*)self->items[i])->v12();
    }
}

extern "C" unsigned long fn_8022F514(K3D_material_atomic* self) {
    if (self->count == 0) {
        self->w18 = self->w1c | 0x2002;
        return self->w18;
    }
    self->w18 = 0;
    K3D_tmpl_base* s;
    unsigned long mask = self->w1c & 0x106;
    unsigned long i;
    for (i = 0; i < self->count; i++) {
        s = (K3D_tmpl_base*)self->items[i];
        if ((s->f04 & 1) == 0) {
            unsigned long a = s->v06();
            unsigned long b = s->v05();
            s->w14 = (mask | b) & ~a;
            self->w18 |= s->w14;
        }
    }
    if (self->h0 & 0x8000) {
        self->w18 = (self->w18 & ~0x2000UL) | 0x100;
    }
    return self->w18;
}

void K3D_material_atomic::AllocTemplate(unsigned short n) {
    if (n == count) return;
    while (count > n) {
        count--;
        K3D_tmpl_base* t = (K3D_tmpl_base*)items[count];
        if (t) t->v04(1);
    }
    items = (void**)fn_800404E8(lbl_804A807C, items, n * 4);
    while (count < n) {
        items[count++] = 0;
    }
}

K3D_material_atomic* K3D_material_atomic::spo_Copy(K3D_material_atomic* src) {
    K3D_material_atomic* o = (K3D_material_atomic*)fn_8001CBD8(lbl_804A807C, 0x28);
    if (o) o = (K3D_material_atomic*)fn_8022F27C(o);
    o->h0 = src->h0;
    o->count = src->count;
    o->w04 = src->w04;
    o->f08 = src->f08;
    o->w10 = 0;
    o->items = 0;
    o->w18 = src->w18;
    o->w1c = src->w1c;
    o->w18 = src->w18;
    o->w20 = src->w20;
    o->w24 = src->w24;
    if (src->items) {
        o->items = (void**)fn_8001CBD8(lbl_804A807C, o->count * 4);
        for (unsigned short i = 0; i < o->count; i++) {
            o->items[i] = ((K3D_tmpl_base*)src->items[i])->v14(1);
        }
    }
    return o;
}

long K3D_material_atomic::i32_GetVarInt(unsigned long a, unsigned long key) {
    K3D_tmpl_base* s = po_GetTemplateMin((unsigned short)a);
    if (s) return s->v24(key);
    return -1;
}

K3D_tmpl_base* K3D_material_atomic::po_GetTemplateMin(unsigned short a) {
    if (count == 0) return 0;
    if (a >= count) return (K3D_tmpl_base*)items[count - 1];
    return (K3D_tmpl_base*)items[a];
}

extern "C" float fn_8022F7BC(K3D_material_atomic* self, unsigned long a, unsigned long key) {
    K3D_tmpl_base* s = self->po_GetTemplateMin((unsigned short)a);
    if (s) return s->v20(key);
    return -1.0f;
}

void K3D_material_atomic::SetVarInt(unsigned long a, unsigned long key, unsigned long value) {
    bool changed = false;
    if (a == 0xFFFFFFFF) {
        for (unsigned short i = 0; i < count; i++) {
            K3D_tmpl_base* s = (K3D_tmpl_base*)items[i];
            if (key == 0x10000001) {
                unsigned long f;
                if (value) f = s->f04 & ~1UL;
                else f = s->f04 | 1;
                s->f04 = f;
                changed = true;
            } else {
                s->v25(key, value);
            }
        }
    } else {
        K3D_tmpl_base* s = po_GetTemplateMin((unsigned short)a);
        if (!s) return;
        if (key == 0x10000001) {
            unsigned long f;
            if (value) f = s->f04 & ~1UL;
            else f = s->f04 | 1;
            s->f04 = f;
            changed = true;
        } else {
            s->v25(key, value);
        }
    }
    if (changed) {
        unsigned long old = w18;
        if (old != fn_8022F514(this)) {
            if (w14) *(unsigned long*)((char*)w14 + 0xc8) = 0;
        }
    }
}

void K3D_material_atomic::SetVarFloat(unsigned long a, unsigned long key, float value) {
    if (a == 0xFFFFFFFF) {
        for (unsigned short i = 0; i < count; i++) {
            ((K3D_tmpl_base*)items[i])->v21(value, key);
        }
    } else {
        K3D_tmpl_base* s = po_GetTemplateMin((unsigned short)a);
        if (s) s->v21(value, key);
    }
}

void K3D_material_atomic::SetVarFloat2(unsigned long a, unsigned long key, float f1, float f2) {
    if (a == 0xFFFFFFFF) {
        for (unsigned short i = 0; i < count; i++) {
            ((K3D_tmpl_base*)items[i])->v22(f1, f2, key);
        }
    } else {
        K3D_tmpl_base* s = po_GetTemplateMin((unsigned short)a);
        if (s) s->v22(f1, f2, key);
    }
}

extern "C" void fn_8022FAD4(K3D_material_atomic* self, unsigned long a, unsigned long key,
                            float f1, float f2, float f3, float f4) {
    if (a == 0xFFFFFFFF) {
        for (unsigned short i = 0; i < self->count; i++) {
            ((K3D_tmpl_base*)self->items[i])->v23(key, f1, f2, f3, f4);
        }
    } else {
        K3D_tmpl_base* s = self->po_GetTemplateMin((unsigned short)a);
        if (s) s->v23(key, f1, f2, f3, f4);
    }
}

long K3D_material_atomic::i32_GetSubTexVarInt(unsigned long a, unsigned long b, unsigned long c) {
    K3D_tmpl_base* s = po_GetTemplateMin((unsigned short)a);
    if (s) return s->v31(b, c);
    return -1;
}

extern "C" float fn_8022FC10(K3D_material_atomic* self, unsigned long a, unsigned long b, unsigned long c) {
    K3D_tmpl_base* s = self->po_GetTemplateMin((unsigned short)a);
    if (s) return s->v28(b, c);
    return -1.0f;
}

void* K3D_material_atomic::i32_GetSubTexVarPointer(unsigned long a, unsigned long b, unsigned long c) {
    K3D_tmpl_base* s = po_GetTemplateMin((unsigned short)a);
    if (s) return s->v34(b, c);
    return (void*)-1;
}

void K3D_material_atomic::SetSubTexVarInt(unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
    if (a == 0xFFFFFFFF) {
        for (unsigned short i = 0; i < count; i++) {
            ((K3D_tmpl_base*)items[i])->v32(b, c, d);
        }
    } else {
        K3D_tmpl_base* s = po_GetTemplateMin((unsigned short)a);
        if (s) s->v32(b, c, d);
    }
}

void K3D_material_atomic::SetSubTexVarFloat(unsigned long a, unsigned long b, unsigned long c, float f) {
    if (a == 0xFFFFFFFF) {
        for (unsigned short i = 0; i < count; i++) {
            ((K3D_tmpl_base*)items[i])->v29(f, b, c, 0);
        }
    } else {
        K3D_tmpl_base* s = po_GetTemplateMin((unsigned short)a);
        if (s) s->v29(f, b, c, 0);
    }
}

void K3D_material_atomic::SetSubTexVarFloat2(unsigned long a, unsigned long b, unsigned long c, float f1, float f2) {
    if (a == 0xFFFFFFFF) {
        for (unsigned short i = 0; i < count; i++) {
            ((K3D_tmpl_base*)items[i])->v30(f1, f2, b, c, 0);
        }
    } else {
        K3D_tmpl_base* s = po_GetTemplateMin((unsigned short)a);
        if (s) s->v30(f1, f2, b, c, 0);
    }
}

extern "C" void fn_8022FF2C(K3D_material_atomic* self, unsigned long a, unsigned long b, unsigned long c) {
    if (a == 0xFFFFFFFF) {
        for (unsigned short i = 0; i < self->count; i++) {
            ((K3D_tmpl_base*)self->items[i])->v33(b, c);
        }
    } else {
        K3D_tmpl_base* s = self->po_GetTemplateMin((unsigned short)a);
        if (s) s->v33(b, c);
    }
}

unsigned long K3D_material_atomic::u32_LoadFromBufferBeforeInst(char* pc) {
    char* cur = pc;
    char buf[0x40];
    w04 = fn_80026B40(fn_8002CCDC(&cur, 2, 0, 0));
    h0 = fn_8002CC1C(&cur, 2, 0);
    f08 = fn_8002CE54(&cur, 2, 0);
    w1c = fn_8002CCDC(&cur, 2, 0, 0);
    count = fn_8002CC1C(&cur, 2, 0);
    items = 0;
    if (count != 0) {
        items = (void**)fn_8001CBD8(lbl_804A807C, count * 4);
        memset(items, 0, count * 4);
        for (unsigned short i = 0; i < count; i++) {
            fn_8002D720(buf, &cur, 0x40, 2, 0);
            K3D_tmpl_base* t = (K3D_tmpl_base*)fn_8022AC90(buf);
            if (!t) {
                fn_8006D598("[K3D]WAR1406: Can't load material $k%x. It has some unknown templates\n");
                count = i;
                return 0;
            }
            items[i] = t;
            unsigned long n = t->v09(cur);
            if (!n) {
                fn_8006D598("[K3D]WAR1402: Can't load material $k%x. It has some templates that are too old\n");
                count = i + 1;
                return 0;
            }
            cur += n;
        }
    }
    fn_8002D720(0, &cur, 0x40, 3, 0);
    return (unsigned long)(cur - pc);
}

char* K3D_material_atomic::pc_LoadFromBuffer(char* pc) {
    char* cur = pc;
    char buf[0x40];
    unsigned short n;
    unsigned short i;
    unsigned long version = fn_8002CCDC(&cur, 2, 0, 0);
    if (version > 5) {
        fn_80083024("[K3D]FAT0014: Can't load %s info, too recent for this LyN version (data version : %d, max supported : %d). \n",
                    "Material Atomic", version, 5);
        return 0;
    }
    h0 = fn_8002CC1C(&cur, 2, 0);
    w04 = fn_80026B40(fn_8002CCDC(&cur, 2, 0, 0));
    f08 = fn_8002CE54(&cur, 2, 0);
    w1c = fn_8002CCDC(&cur, 2, 0, 0);
    if (version > 1) {
        w20 = fn_8002CCDC(&cur, 2, 0, 0);
        w24 = fn_8002CCDC(&cur, 2, 0, 0);
    } else {
        h0 |= 0x2000;
    }
    if (version < 3) h0 |= 0x4000;
    if (version < 4) h0 = h0 & ~0x8000;
    if (version < 5) h0 |= 0x100;
    n = fn_8002CC1C(&cur, 2, 0);
    items = n ? (void**)fn_800400DC(lbl_804A807C, n * 4, 1) : 0;
    count = n;
    for (i = 0; i < count; i++) {
        fn_8002D720(buf, &cur, 0x40, 2, 0);
        items[i] = fn_8022AC90(buf);
        if (!items[i]) {
            fn_800068C0("[K3D]ERR0403: Can not instanciate template $k%x from name.\n");
            AllocTemplate(i);
            return 0;
        }
        ((K3D_tmpl_base*)items[i])->f04 = fn_8002CCDC(&cur, 2, 0, 0);
        unsigned long used = ((K3D_tmpl_base*)items[i])->v09(cur);
        if (!used) {
            fn_8006D598("[K3D]WAR1402: Can't load material $k%x. It has some templates that are too old\n");
            count = i + 1;
            return 0;
        }
        cur += used;
    }
    return cur;
}

K3D_material_atomic* K3D_material_atomic::p_Callback_LoadMaterialAtomic(LOA_tt_Ref* ref) {
    K3D_material_atomic* m;
    unsigned long out;
    void* data = fn_8003101C(*(void**)ref, ref, &out, 0, 0, -1);
    if (!data) return 0;
    m = (K3D_material_atomic*)fn_8001CBD8(lbl_804A807C, 0x28);
    if (m) m = (K3D_material_atomic*)fn_8022F27C(m);
    m->pc_LoadFromBuffer((char*)data);
    return m;
}

// ---- K3D_material_WiiMultiTex level setup and WGL render-state helpers (0x802304A0-0x8023074C) ----
extern void* lbl_8054E178;                   // K3D render root (K3D_S)
extern void* lbl_8054E1C8;                   // WGL state object
extern unsigned long lbl_8054FE40;           // fog colour constant

enum K3D_RS_AlphaBlend {
    K3D_RS_AB0, K3D_RS_AB1, K3D_RS_AB2, K3D_RS_AB3, K3D_RS_AB4, K3D_RS_AB5, K3D_RS_AB6, K3D_RS_AB7,
    K3D_RS_AB8, K3D_RS_AB9, K3D_RS_AB10, K3D_RS_AB11, K3D_RS_AB12, K3D_RS_AB13, K3D_RS_AB14,
    K3D_RS_AB15, K3D_RS_AB16, K3D_RS_AB17
};
struct _GXColor { unsigned char r, g, b, a; };
struct K3D_S {
    char p0000[0x418];
    unsigned long flags418;                   // +0x418 (0x80 fog on, 0x100 alternate fog colour, 0x4000 ...)
    char p041C[0x5bc - 0x41c];
    unsigned long fogMode;                    // +0x5BC (bit 0: fog enabled; 1/3/5 = fog colour kind)
    char p05C0[0x1ae0c - 0x5c0];
    _GXColor fogColor;                        // +0x1AE0C
    char p1AE10[0x1ae28 - 0x1ae10];
    unsigned long depthDirty;                 // +0x1AE28
    unsigned long depthCompare;               // +0x1AE2C
    unsigned long depthWrite;                 // +0x1AE30
    void RSZWriteSet(unsigned long v) { depthWrite = v; depthDirty = 1; }
    void RSZCompareSet(unsigned long v) { depthCompare = v; depthDirty = 1; }
    void RSDepthFunc(long f);
    void RSAlphaFuncSet(unsigned char a, unsigned char b);
    void RSBlend(K3D_RS_AlphaBlend m);
    void RSDepthApplyAlways();
    inline __attribute__((always_inline)) void RSFog(K3D_RS_AlphaBlend m);
};
struct K3D {
    void CameraLinearDepthBias(float f);
};
struct K3D_material_template {
    char p00[4];
    unsigned long f04;                        // +0x04 flags
    static long BlendModeUsesZWriteByDefault(K3D_RS_AlphaBlend m);
};
struct K3D_material_template_WiiBasicLevelDesc_ {   // 0x50 bytes
    char p00[4];
    unsigned long f04;                        // +0x04 flags
    char p08[0x3c];
    unsigned char b44;                        // +0x44 blend mode
    unsigned char b45;                        // +0x45 alpha func
    unsigned char b46;                        // +0x46 alpha func
    char p47[0x9];
};
struct WGL_material_MultiLevelNfo {           // 0xC0 bytes
    char p00[0x14];
    unsigned long f14;
    unsigned long f18;
    unsigned long f1c;
    char p20[0x8];
    _GXColor c28;                             // +0x28 colour (fog colour when root fog is on, else 0)
    unsigned long f2c;
    unsigned long f30;
    unsigned long f34;
    char p38[0x10];
    unsigned long f48;
    char p4c[0xc0 - 0x4c];
};
struct K3D_material_WiiMultiTex {
    char p00[0x1c];
    unsigned long nLevels;                    // +0x1C
    char* levels;                             // +0x20 K3D_material_template_WiiBasicLevelDesc_ x nLevels
    float fl24;                               // +0x24
    unsigned long f28;                        // +0x28 flags
    void StartLevelBasic();
};

inline K3D_S* K3D_RootGet() { return (K3D_S*)lbl_8054E178; }
#define ROOT_U32(off) (*(unsigned long*)((char*)lbl_8054E178 + (off)))

void WGL_material_StartLevelChanels(WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelSetTextures(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelTEVDiffuseLighting(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelTEVBlendDesc(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo,
                                         const K3D_material_template_WiiBasicLevelDesc_* base, unsigned long i);
void WGL_material_Mul2X(WGL_material_MultiLevelNfo& nfo, bool b);
void WGL_material_StartLevelDepthDark(WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelEndDesc(WGL_material_MultiLevelNfo& nfo);
void WGL_material_MultiLevelNfoInit(WGL_material_MultiLevelNfo& nfo, const K3D_material_template_WiiBasicLevelDesc_* desc);
void WGL_material_StartLevelRenderStates(const K3D_material_template* t, WGL_material_MultiLevelNfo& nfo);
void WGL_material_StartLevelRenderStates(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo);
void WGL_SetFogColor(_GXColor c);
extern "C" void fn_8023101C(const void* a, void* b, const void* c, unsigned long d);
extern "C" void fn_80233668(const void* a, void* b);
extern "C" void fn_8020A71C(_GXColor* dst, const _GXColor* src);      // colour copy

void WGL_material_MultiLevelNfoInit(WGL_material_MultiLevelNfo& nfo, const K3D_material_template_WiiBasicLevelDesc_* desc) {
    memset(&nfo, 0, 0xc0);
    nfo.f2c = 4;
    nfo.f30 = 0xa;
    nfo.f34 = 5;
    if (desc) {
        nfo.f14 = (desc->f04 >> 29) & 1;
        nfo.f18 = (desc->f04 >> 28) & 1;
    }
    nfo.f48 = 2;
}

void WGL_material_StartLevelRenderStates(const K3D_material_template* t, WGL_material_MultiLevelNfo& nfo) {
    K3D_RootGet()->RSDepthFunc((t->f04 & 4) ? 3 : 2);
    _GXColor c = {0, 0, 0, 0};
    fn_8020A71C(&nfo.c28, &c);
    if (ROOT_U32(0x418) & 0x80) {
        if (ROOT_U32(0x418) & 0x100) {
            unsigned long v = (ROOT_U32(0x478) & ~0xffUL) | 0xff;
            fn_8020A71C(&nfo.c28, (_GXColor*)&v);
        } else {
            unsigned long v = (ROOT_U32(0x474) & ~0xffUL) | 0xff;
            fn_8020A71C(&nfo.c28, (_GXColor*)&v);
        }
    }
}

// WGL render-state cache (lbl_8054E1C8): +0x00 force flag (when set, every cached setter re-sends its state),
// +0x130 colour-update and +0x131 alpha-update enables, +0x1D4 fog colour.
struct WGL_StateCache {
    unsigned long force;                      // +0x000
    char p004[0x12c];
    unsigned char colorUpdate;                // +0x130 (GXSetColorUpdate)
    unsigned char alphaUpdate;                // +0x131 (GXSetAlphaUpdate)
    char p132[0x1d4 - 0x132];
    _GXColor fogColor;                        // +0x1D4
};
#define WGL_STATE ((WGL_StateCache*)lbl_8054E1C8)
extern "C" void fn_80340080(_GXColor c);                              // GXSetFogColor
extern "C" void fn_80340370(unsigned char enable);                    // GXSetColorUpdate
extern "C" void fn_803403A0(unsigned char enable);                    // GXSetAlphaUpdate

inline __attribute__((always_inline)) void K3D_S::RSFog(K3D_RS_AlphaBlend m) {
    unsigned long mode = this->fogMode;
    if (mode & 1) {
        switch (m) {
        case 0: case 1: case 2: case 3: case 4: case 7: case 8: case 9: case 10: case 14:
            if (mode != 1) {
                this->fogMode = 1;
                // inlined WGL_SetFogColor (0x8020A7C8)
                _GXColor c = this->fogColor;
                WGL_StateCache* g = WGL_STATE;
                if (*(unsigned long*)&g->fogColor != *(unsigned long*)&c || g->force) {
                    fn_80340080(c);
                    fn_8020A71C(&g->fogColor, &c);
                }
            }
            break;
        case 5: case 6: case 16: case 17:
            if (mode != 3) {
                this->fogMode = 3;
                _GXColor c = {0, 0, 0, 0};
                WGL_SetFogColor(c);
            }
            break;
        case 11:
            if (mode != 5) {
                this->fogMode = 5;
                _GXColor c = *(_GXColor*)&lbl_8054FE40;
                WGL_SetFogColor(c);
            }
            break;
        }
    }
}

// NONMATCHING: 99.3% the constant-1 register is r4 where the target has r5 (zc / fog mode swap), and the case 5 / case 11
// fog-colour stack slots are swapped; logic verified. The fog block is an always_inline K3D_S member (as the target's
// register numbering of root / blend requires).
void WGL_material_StartLevelRenderStates(const K3D_material_template_WiiBasicLevelDesc_& d, WGL_material_MultiLevelNfo& nfo) {
    K3D_RootGet()->RSAlphaFuncSet(d.b45, d.b46);
    K3D_RootGet()->RSBlend((K3D_RS_AlphaBlend)d.b44);
    unsigned long zw;
    if ((d.f04 >> 20) & 1) {
        zw = 1;
    } else if ((d.f04 >> 19) & 1) {
        zw = 0;
    } else {
        zw = K3D_material_template::BlendModeUsesZWriteByDefault((K3D_RS_AlphaBlend)d.b44);
    }
    K3D_RootGet()->RSZWriteSet(zw);
    unsigned long zc = 0;
    if ((d.f04 >> 14) & 1) {
        if (K3D_RootGet()->flags418 & 0x4000) zc = 1;
    }
    K3D_RootGet()->RSZCompareSet(zc);
    K3D_RootGet()->RSFog((K3D_RS_AlphaBlend)d.b44);
    K3D_RootGet()->RSDepthApplyAlways();
    {
        unsigned char v = d.b44 != 0x16;
        WGL_StateCache* g = WGL_STATE;
        if (g->colorUpdate != v || g->force) {
            fn_80340370(v);
            g->colorUpdate = v;
        }
    }
    {
        WGL_StateCache* g;
        unsigned char v = d.b44 != 0x15;
        g = WGL_STATE;
        if (g->alphaUpdate != v || g->force) {
            fn_803403A0(v);
            g->alphaUpdate = v;
        }
    }
}

void K3D_material_WiiMultiTex::StartLevelBasic() {
    WGL_material_MultiLevelNfo& nfo = *(WGL_material_MultiLevelNfo*)((char*)lbl_8054E178 + 0x1B000);
    WGL_material_MultiLevelNfoInit(nfo, 0);
    nfo.f1c = ((f28 >> 27) & 1) ? 1 : 0;
    nfo.f14 = 1;
    nfo.f18 = 1;
    for (unsigned long i = 0; i < nLevels; i++) {
#define LEVEL(i) ((const K3D_material_template_WiiBasicLevelDesc_*)(levels + (i) * 0x50))
        if (LEVEL(i)->f04 >> 31) {
            nfo.f14 &= (LEVEL(i)->f04 >> 29) & 1;
            nfo.f18 &= (LEVEL(i)->f04 >> 28) & 1;
        }
#undef LEVEL
    }
    K3D* root = (K3D*)lbl_8054E178;
    root->CameraLinearDepthBias(fl24);
    WGL_material_StartLevelRenderStates((const K3D_material_template*)this, nfo);
    WGL_material_StartLevelRenderStates(*(const K3D_material_template_WiiBasicLevelDesc_*)levels, nfo);
    WGL_material_StartLevelChanels(nfo);
    WGL_material_StartLevelSetTextures(*(const K3D_material_template_WiiBasicLevelDesc_*)levels, nfo);
    WGL_material_StartLevelTEVDiffuseLighting(*(const K3D_material_template_WiiBasicLevelDesc_*)levels, nfo);
    fn_8023101C(levels, &nfo, levels, 0);
    for (unsigned long i = 1; i < nLevels; i++) {
        WGL_material_StartLevelTEVBlendDesc(*(const K3D_material_template_WiiBasicLevelDesc_*)(levels + i * 0x50), nfo,
                                            (const K3D_material_template_WiiBasicLevelDesc_*)levels, i);
    }
    WGL_material_Mul2X(nfo, false);
    WGL_material_StartLevelDepthDark(nfo);
    fn_80233668(levels, &nfo);
    WGL_material_StartLevelEndDesc(nfo);
}
