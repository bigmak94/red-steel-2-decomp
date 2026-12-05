// Render display-list and shadow-renderer functions (0x80208A38-0x8020AC94, part of the renderer TU).
// GX write-gather pipe at 0xCC008000; display lists are walked as 1-byte cmd + u16 count + vertices.
#include "LyN/lyn.h"

struct WGL_IdxObj_ { char pad[0xc]; unsigned long n; };     // +0xc: index size (1 = 8-bit, else 16-bit)
struct WGL_IndexData {
    void* obj[6];      // +0x00..0x14
    void* arr[6];      // +0x18..0x2c: index arrays (u8 or u16 depending on obj size)
};
struct K3D_DLBlock_ { char pad[0x28]; unsigned char* data; };
struct K3D_DLContext { char pad[0xc]; K3D_DLBlock_* blk; };

// Walk the strip list: skip `n` strips (3 header bytes + u16 count at +1, times stride).
unsigned char* DrawLevel_GetFirstVertexForStripInDL(unsigned int n, const K3D_DLContext* ctx, unsigned long stride) {
    unsigned char* p = ctx->blk->data;
    for (unsigned int i = 0; i < n; i++) {
        unsigned long h = *(unsigned short*)(p + 1);
        p = p + 3;
        p = p + stride * h;
    }
    return p + 3;
}

// Advance the cursor *pp past one strip (count at -2 from the cursor), return the new cursor.
void DrawLevel_GetNextStripFirstVertexInDL(unsigned char** pp, const K3D_DLContext* ctx, unsigned long stride) {
    unsigned char* p = *pp;
    p = p + stride * *(unsigned short*)(p - 2);
    *pp = p + 3;
}

// Emit one indexed vertex: each object's index size selects an 8-bit or 16-bit read of its array.
#define WGL_IB_PUT(k) {     unsigned long is8 = (((WGL_IdxObj_*)d.obj[k])->n == 1);     if (is8) *(volatile unsigned char*)0xCC008000 = ((unsigned char*)d.arr[k])[idx];     if (!is8) *(volatile unsigned short*)0xCC008000 = ((unsigned short*)d.arr[k])[idx]; }

void SendIBVtxData(unsigned int idx, unsigned long flags, const WGL_IndexData& d) {
    WGL_IB_PUT(0);
    if (flags & 0x20) WGL_IB_PUT(1);
    if (flags & 0x08) WGL_IB_PUT(2);
    if (flags & 0x10) WGL_IB_PUT(3);
    if (!(flags & 0x02)) return;
    WGL_IB_PUT(4);
    if (!(flags & 0x04)) return;
    WGL_IB_PUT(5);
}

// Render state block lbl_8054E1C8 (render-state cache): word 0 = pending flag, 0x04/0x08/0x0c = cached GXSetZMode
// (enable, func, update), 0xa8 = channel count, 0x130/0x131 = cached GX color/alpha update, 0x1d4 = fog colour.
struct _GXColor { unsigned char r, g, b, a; };
struct WGL_RS_ {
    long flag0;                  // 0x00
    unsigned char zEnable;       // 0x04
    char p1[3];
    long zFunc;                  // 0x08
    unsigned char zUpd;          // 0x0c
    char p2[0x9b];               // 0x0d..0xa7
    unsigned char numChans;      // 0xa8
    char p3[0x87];               // 0xa9..0x12f
    unsigned char colorUpd;      // 0x130
    unsigned char alphaUpd;      // 0x131
    char p4[0xa2];               // 0x132..0x1d3
    _GXColor fogColor;           // 0x1d4
};
extern void* lbl_8054E1C8;
extern void* lbl_8054E178;
extern char lbl_804A807C[0x480];
extern char __vt__24K3D_renderer_ApplyShadow[];
extern long lbl_8054E084;

extern "C" void fn_80340370(long);
extern "C" void fn_8029B568(void* root, void* mat);
extern "C" void fn_80340080(unsigned long* a);
extern "C" void fn_8020A71C(_GXColor* dst, const _GXColor* src);
extern "C" void GXSetZMode(unsigned char enable, unsigned long func, unsigned char update);
extern "C" void fn_803403A0(long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void fn_80025044(void*, long);
extern "C" void fn_80025120(void*);
extern "C" long fn_8033E750(long);
extern "C" void StartGlobals__12K3D_rendererFv();
extern "C" void* __dt__24K3D_renderer_BasicShadowFv(void* self, short del);
extern "C" void Clean__24K3D_renderer_ApplyShadowFv(void* self);
extern "C" void WGL_SetColorUpdate__FUc(unsigned char v);
extern "C" void WGL_SetAlphaUpdate__FUc(unsigned char v);

extern "C" void StartGlobals__24K3D_renderer_ApplyShadowFv() {
    StartGlobals__12K3D_rendererFv();
    WGL_SetColorUpdate__FUc(1);
    WGL_SetAlphaUpdate__FUc(0);
}

// Cached GX color-update enable (byte 0x130): call the GX setter only when the value changes or a flag is pending.
void WGL_SetColorUpdate__FUc(unsigned char v) {
    WGL_RS_* rs = (WGL_RS_*)lbl_8054E1C8;
    if (rs->colorUpd != v || rs->flag0 != 0) {
        fn_80340370(v);
        rs->colorUpd = v;
    }
}

// Same as WGL_SetColorUpdate for the alpha-update enable (byte 0x131).
void WGL_SetAlphaUpdate__FUc(unsigned char v) {
    WGL_RS_* rs = (WGL_RS_*)lbl_8054E1C8;
    if (rs->alphaUpd != v || rs->flag0 != 0) {
        fn_803403A0(v);
        rs->alphaUpd = v;
    }
}

extern "C" void* __dt__24K3D_renderer_ApplyShadowFv(void* self, short del) {
    if (self) {
        *(void**)self = (void*)__vt__24K3D_renderer_ApplyShadow;
        Clean__24K3D_renderer_ApplyShadowFv(self);
        fn_80025044((char*)self + 0x48, -1);
        __dt__24K3D_renderer_BasicShadowFv(self, 0);
        if (del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

void Clean__24K3D_renderer_ApplyShadowFv(void* self) {
    if (lbl_8054E084) {
        fn_800403C4(lbl_804A807C, (void*)(fn_8033E750(lbl_8054E084) + 0x80000000));
        fn_800403C4(lbl_804A807C, (void*)lbl_8054E084);
        lbl_8054E084 = 0;
    }
    fn_80025120((char*)self + 0x48);
}

// Builds the 8x8 ramp texture once (ramp value = min(36.43 * x + 0.5, 255), each row repeated 8 times),
// then binds it through K3D_S::SetSamplerBind.
extern "C" long GXGetTexBufferSize(long w, long h, long fmt, long mips, long maxLod);
extern "C" void GXInitTexObj(void* obj, void* img, long w, long h, long fmt, long wrapS, long wrapT, long mips);
extern "C" void GXInitTexObjLOD(void* obj, long minFilt, long magFilt, float minLod, float maxLod, float lodBias,
                                long biasClamp, long doEdge);
extern "C" void SetSamplerBind__5K3D_SFUlUlUcUc(void* self, unsigned long tex, unsigned long idx,
                                                unsigned char a, unsigned char b);
extern long lbl_8054E084;
extern float lbl_8054F060;
extern float lbl_8054FDC0;
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* owner);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* owner);
extern float lbl_8054F0DC;
extern float lbl_8054F1B0;
extern double lbl_8054FA78;

// NONMATCHING: 85% float ramp math: target converts x twice and selects with fsel; logic verified
extern "C" void SetRampTexture__24K3D_renderer_ApplyShadowFUlUcUc(void* self, unsigned long idx, unsigned char a,
                                                                  unsigned char b) {
    if (lbl_8054E084 == 0) {
        long size = GXGetTexBufferSize(8, 8, 1, 0, 0);
        unsigned char* tex = (unsigned char*)fn_800401B0(&lbl_804A807C, size, 0x20,
                                                         *(void**)((char*)fn_80007368(&lbl_804A807C) + 0x24));
        unsigned char* p = tex;
        for (unsigned long x = 0; x < 8; x++) {
            float u = lbl_8054FDC0 * (float)x + lbl_8054F0DC;
            float t = u - lbl_8054F1B0;
            double r = (t >= 0.0f) ? lbl_8054FA78 : (double)u;
            int v = (int)(float)r;
            for (int j = 0; j < 8; j++) *p++ = (unsigned char)v;
        }
        lbl_8054E084 = (long)fn_800400DC(&lbl_804A807C, 0x20, *(void**)((char*)fn_80007368(&lbl_804A807C) + 0x24));
        GXInitTexObj((void*)lbl_8054E084, tex, 8, 8, 1, 0, 0, 0);
        GXInitTexObjLOD((void*)lbl_8054E084, 1, 1, lbl_8054F060, lbl_8054F060, lbl_8054F060, 0, 0);
    }
    SetSamplerBind__5K3D_SFUlUlUcUc(lbl_8054E178, lbl_8054E084, idx, a, b);
}

// Copy one 4-byte colour, byte by byte.
// NONMATCHING: 97% byte-copy register allocation differs (loads take r5/r6/r7 in another order)
extern "C" void fn_8020A71C(_GXColor* dst, const _GXColor* src) {
    unsigned char c = ((unsigned char*)src)[2];
    unsigned char b = ((unsigned char*)src)[1];
    unsigned char a = ((unsigned char*)src)[0];
    unsigned char d = ((unsigned char*)src)[3];
    ((unsigned char*)dst)[0] = a;
    ((unsigned char*)dst)[1] = b;
    ((unsigned char*)dst)[2] = c;
    ((unsigned char*)dst)[3] = d;
}

// Cached GXSetZMode (enable, compare func, update): only call the GX setter when something changed or a flag is pending.
extern "C" void fn_8020A740(unsigned char enable, long func, unsigned char update) {
    WGL_RS_* rs = (WGL_RS_*)lbl_8054E1C8;
    if (enable != rs->zEnable || update != rs->zUpd || func != rs->zFunc || rs->flag0 != 0) {
        GXSetZMode(enable, func, update);
        rs->zEnable = enable;
        rs->zUpd = update;
        rs->zFunc = func;
    }
}

// Cached fog colour: the GX fog setter and the colour copy run only when it changes or a flag is pending.
void WGL_SetFogColor(_GXColor c) {
    WGL_RS_* rs = (WGL_RS_*)lbl_8054E1C8;
    unsigned long v = *(unsigned long*)&c;
    if (*(unsigned long*)&rs->fogColor != v || rs->flag0 != 0) {
        unsigned long w = v;
        fn_80340080(&w);
        fn_8020A71C(&rs->fogColor, (const _GXColor*)&v);
    }
}

void WGL_SetNumChans(unsigned char n);

// Per-level shadow setup: when the level flag and lbl_8054E088 are set, program the TEV/GX stages and bump the
// stage counter at self+0x5E; the template's virtual slot 0x1C (index 7 of the 8-byte header) runs last.
struct SL_Self_ { char p0[0x5e]; unsigned char cnt; char p1[9]; long flag68; };
class SL_Tmpl_ {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6();
};
extern long lbl_8054E088;
extern long lbl_8054FDD0;
extern "C" void fn_8033DE70(long, void*);
extern "C" void fn_8033DF50(long, void*);
extern "C" void fn_8033E060(long, long, long, long, long, long, long);
extern "C" void fn_8033FCC0(unsigned char, long, long, long);
extern "C" void fn_8033F820(unsigned char, long, long, long, long);
extern "C" void fn_8033F8A0(unsigned char, long, long, long, long, long);
extern "C" void fn_8033F860(unsigned char, long, long, long, long);
extern "C" void fn_8033F900(unsigned char, long, long, long, long, long);

extern "C" void fn_8020A828(void* self, void* atomic, void** tmpl) {
    SL_Self_* s = (SL_Self_*)self;
    fn_8029B568(lbl_8054E178, atomic);
    long on = 0;
    if (s->flag68 != 0 && lbl_8054E088 != 0) on = 1;
    s->flag68 = on;
    if (on != 0) {
        long sp = 0;
        fn_8033DE70(4, &sp);
        long sp8 = lbl_8054FDD0;
        fn_8033DF50(4, &sp8);
        WGL_SetNumChans(1);
        fn_8033E060(4, 1, 0, 0, 1, 2, 2);
        fn_8033FCC0(s->cnt, 0xFF, 0xFF, 4);
        fn_8033F820(s->cnt, 0xF, 0xA, 0, 0xF);
        fn_8033F8A0(s->cnt, 0, 0, 0, 1, 0);
        fn_8033F860(s->cnt, 7, 7, 7, 7);
        fn_8033F900(s->cnt, 0, 0, 0, 0, 0);
        s->cnt++;
    } else {
        WGL_SetNumChans(0);
    }
    ((SL_Tmpl_*)tmpl)->v5();
    if (s->flag68 != 0) {
        s->cnt--;
    }
}

// Channel count cache (byte 0xa8): forwards to fn_8033E030 when it changes or a flag is pending.
extern "C" void fn_8033E030(long);
void WGL_SetNumChans(unsigned char n) {
    WGL_RS_* rs = (WGL_RS_*)lbl_8054E1C8;
    if (rs->numChans != n || rs->flag0 != 0) {
        rs->numChans = n;
        fn_8033E030(n);
    }
}

extern "C" void fn_8020A9C8() {}
extern "C" long fn_8020A9CC() { return 0; }
// K3D_renderer_Basic::DrawElement: walk the material's element list (count u16 at +2, array at +0xc); each element
// with flag bit 0 clear and a mask overlap (or a null slot) gets StartObject/EndObject-style virtual calls.
struct K3D_material_atomic;
struct DE_Renderer_ { char p0[0x14]; unsigned long mask; };
struct DE_Mat_ { char p0[2]; unsigned short count; char p1[8]; void** arr; };
class DE_El_ {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6();
    unsigned long f4;
    char p1[0xc];
    unsigned long f14;
};
extern "C" void fn_8029B568(void* root, void* mat);
extern "C" void fn_8029B41C(void* root, unsigned long id);

extern "C" void DrawElement__18K3D_renderer_BasicFUlP19K3D_material_atomic(void* self, unsigned long id, K3D_material_atomic* mat) {
    DE_Renderer_* r = (DE_Renderer_*)self;
    if (mat) {
        DE_Mat_* m = (DE_Mat_*)mat;
        for (unsigned long i = 0; i < m->count; i++) {
            DE_El_* e = (DE_El_*)m->arr[i];
            if (e && (e->f4 & 1)) continue;
            if (e == 0 || (r->mask & e->f14) != 0) {
                char* root = (char*)lbl_8054E178;
                *(unsigned long*)(root + 0x424) = *(unsigned long*)(root + 0x420);
                fn_8029B568(lbl_8054E178, mat);
                e->v5();
                fn_8029B41C(lbl_8054E178, id);
                e->v6();
            }
        }
    }
}

extern "C" void fn_8020AAB4() {}
// K3D_renderer_Basic::StartObject: pick the shadow/fog-range parameters from lbl_8054E218 when the root flags
// allow it, push them through fn_80006778, and re-send the cached GX state when it is dirty.
struct SO_State_ { char p0[0x1e8]; unsigned long f1e8; unsigned long f1ec; unsigned long f1f0; };
extern void* lbl_8054E194;
extern float* lbl_8054E218;
extern "C" float fn_8027FF98(void*);
extern "C" float fn_8027FF90(void*);
extern "C" void fn_80006778(long, float, float, float, float);
extern "C" void fn_8033FC30(long, long, unsigned long);
extern "C" void fn_80267E68();

// NONMATCHING: 91% compare-and-branch layout of the (d <= 0) test and folded self-compares
extern "C" void StartObject__18K3D_renderer_BasicFv(void* self) {
    long on = 0;
    char* root = (char*)lbl_8054E178;
    if ((*(unsigned long*)(root + 0x418) & 0x10) && *(long*)(root + 0x5bc) != 0) on = 1;
    if (on != 0) {
        long mode = 2;
        float* tbl = lbl_8054E218;
        float d = tbl[2] - tbl[1];
        if (d <= 0.0f) {
        } else {
            mode = 0;
        }
        float a = fn_8027FF98(lbl_8054E194);
        float b = fn_8027FF90(lbl_8054E194);
        fn_80006778(mode, tbl[1], tbl[2], b, a);
    } else {
        fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    SO_State_* st = (SO_State_*)lbl_8054E1C8;
    unsigned long c1f0 = st->f1f0;
    unsigned long c1ec = st->f1ec;
    if (st->f1e8 != 0 || c1f0 != st->f1f0 || c1ec != st->f1ec || *(long*)st != 0) {
        fn_8033FC30(0, c1ec, c1f0);
        st->f1e8 = 0;
        st->f1ec = c1ec;
        st->f1f0 = c1f0;
    }
    *(unsigned long*)((char*)lbl_8054E178 + 0x4d8) = 0;
    if (*(unsigned long*)((char*)lbl_8054E178 + 0x430) != 0) fn_80267E68();
}

extern "C" long fn_8020AC0C() { return 1; }
extern "C" void fn_8020AC14() {}
extern "C" long fn_8020AC18() { return 0; }

// Shadow target slot: a virtual factory on the object at root+0x19E54 creates the target and stores it at
// base + 0x1ABCC + 4*idx (the first argument is used as the slot index, the second as the base).
struct K3D_S;
extern void* lbl_8054E178;
extern char lbl_8054FDD8;
extern unsigned short lbl_8054D1E0;
typedef void* (*K3D_ShadowMakeFn)(void*, void*, long, unsigned long, unsigned long, long, long, long);

// NONMATCHING: 93% vtable pointer kept in r10 instead of r12 (register choice only)
extern "C" void GetShadowTarget__24K3D_renderer_BasicShadowFUlP5K3D_S(unsigned long idx, K3D_S* s) {
    void* obj = *(void**)((char*)lbl_8054E178 + 0x19E54);
    unsigned long v = lbl_8054D1E0;
    void* t = ((K3D_ShadowMakeFn)((*(void***)obj)[6]))(obj, &lbl_8054FDD8, 0, v, v, 0x12, 0, 0);
    *(void**)((char*)s + 0x1ABCC + idx * 4) = t;
}
