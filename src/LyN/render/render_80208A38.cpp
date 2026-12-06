// Render display-list and shadow-renderer functions (0x80208A38-0x8020AC94, part of the renderer TU).
// GX write-gather pipe at 0xCC008000; display lists are walked as 1-byte cmd + u16 count + vertices.
#include "LyN/lyn.h"

struct WGL_IdxObj_ { char pad[0xc]; unsigned long n; };     // +0xc: index size (1 = 8-bit, else 16-bit)
struct WGL_IndexData {
    void* obj[6];      // +0x00..0x14
    void* arr[6];      // +0x18..0x2c: index arrays (u8 or u16 depending on obj size)
    unsigned long ready;   // +0x30: set once WGL_GetIndexData has filled the slots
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

// WGL_DrawLevel_Stitch (0x80208C74): draws one WGL level group. Type 4 writes the index stream straight to the GX
// pipe. Other types build a display list for the group (cache entry with two static vertex buffers), then emit
// triangle strips whose matrix indices go through a 10-slot table; a full table or the last strip element flushes.
struct K3D_S;
struct K3D_IndexBufferSet;
struct K3D_IndexBufferElementParam { char p0[0xc]; unsigned short* tbl; };   // element: +4 start, +6 count, +8 strips, +0xc records
enum _GXAttr { _GX_VA_NULL_ = 0 };
enum _GXAttrType { _GX_NONE_ = 0 };

#define OFF(T, p, o) (*(T*)((char*)(p) + (o)))
#define ST_PIPE8(v) (*(volatile unsigned char*)0xCC008000 = (unsigned char)(v))
#define ST_PIPE16(v) (*(volatile unsigned short*)0xCC008000 = (unsigned short)(v))
#define ST_TM(i_) (OFF(unsigned short*, root, 0x1AFA4)[(unsigned short)(i_)])
#define ST_SETDESC(a, t) WGL_SetVtxDesc((enum _GXAttr)(a), (enum _GXAttrType)(t))
// Matrix index byte for one slot n (base byte n*3, or n*3+30 when the texture-matrix bit is set), 8 attribute bits.
#define ST_EMIT_IDX(n_) do { unsigned long b3_ = (n_) * 3; \
    unsigned long m5_ = 0x1000, m6_ = 0x100000; ST_PIPE8((unsigned char)b3_); unsigned char alt_ = (unsigned char)(b3_ + 0x1e); \
    for (unsigned long k_ = 0; k_ < 8; k_++) { \
        if ((flags & m5_ & 0x000FF000) != 0) ST_PIPE8(alt_); \
        else if ((flags & m6_ & 0x0FF00000) != 0) ST_PIPE8((unsigned char)b3_); \
        m5_ <<= 1; m6_ <<= 1; } } while (0)

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void GXClearVtxDesc();
extern "C" void GXBegin(unsigned long prim, unsigned long vtxfmt, unsigned short nverts);
extern "C" void GXSetVtxAttrFmt(unsigned long fmt, unsigned long attr, unsigned long cnt, unsigned long type, unsigned long frac);
extern "C" void GXSetArray(unsigned long attr, void* p, unsigned long stride);
extern "C" void GXLoadPosMtxIndx(unsigned short id, unsigned long off);
extern "C" void GXLoadNrmMtxIndx3x3(unsigned short id, unsigned long off);
extern "C" void GXLoadTexMtxIndx(unsigned short id, unsigned long off, unsigned long type);
extern "C" void GXBeginDisplayList(void* list, unsigned long size);
extern "C" unsigned long GXEndDisplayList();
extern "C" void GXCallDisplayList(void* list, unsigned long size);
extern "C" void GXSetCurrentMtx(unsigned long id);
extern "C" void FlushCache__27K3D_VertexBufferManager_WIIFv(void* mgr);
extern "C" void* CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(void* mgr, unsigned long size, unsigned long kind);
extern "C" void fn_80277294(void* mgr, void* vb, unsigned long size);
extern "C" void fn_802C38E0(void* p, unsigned long size);
extern "C" void fn_80208A24(void* unused, const char* s, unsigned long* out);
extern "C" unsigned long fn_8027635C(const K3D_IndexBufferSet* set);
extern "C" unsigned long fn_802763C4(const K3D_IndexBufferSet* set);
extern "C" unsigned long fn_8027642C(const K3D_IndexBufferSet* set);
extern "C" unsigned long fn_80276494(const K3D_IndexBufferSet* set);
extern "C" unsigned long fn_802764FC(const K3D_IndexBufferSet* set);
extern "C" unsigned long fn_80276564(const K3D_IndexBufferSet* set);
extern "C" long fn_80276B70(const K3D_IndexBufferSet* set, unsigned long idx);
extern "C" void fn_80276BB0(const K3D_IndexBufferSet* set, unsigned long idx);
extern "C" void* fn_80276A54(const K3D_IndexBufferSet* set, long a, unsigned long flags, unsigned long idx);
extern "C" void* fn_80276AB8(const K3D_IndexBufferSet* set, unsigned long idx);
extern "C" void* fn_80276B1C(const K3D_IndexBufferSet* set, long a, unsigned long flags, unsigned long idx,
                             unsigned long c, unsigned long size);
extern "C" void fn_80207CD4(unsigned char* base, unsigned long i, unsigned long flags, const K3D_IndexBufferSet* set,
                            const void* ctx, unsigned long stride, const void* ep, unsigned long pad);
extern "C" void SendSubStripVtxData__FUiUiUlRC13WGL_IndexDataPC27K3D_IndexBufferElementParam(
    unsigned int i, unsigned int j, unsigned long flags, const WGL_IndexData& d,
    const K3D_IndexBufferElementParam* ep, unsigned long pad);
void WGL_GetIndexData(K3D_S* k, WGL_IndexData* d, unsigned long idx);
void WGL_SetVtxDesc(enum _GXAttr attr, enum _GXAttrType type);
unsigned long GetMtxIdxFromDL(const unsigned char* dl, unsigned int i, const K3D_IndexBufferSet* set,
                              const K3D_DLContext* ctx, unsigned long stride, const K3D_IndexBufferElementParam* p);
unsigned long GetMtxIdx(unsigned int i, unsigned int j, const WGL_IndexData& d, const K3D_IndexBufferElementParam* p);
unsigned long DrawLevel_CalcVertexStride(unsigned long flags, const K3D_IndexBufferSet* set);

// NONMATCHING: 92% logic follows the asm block by block; the table-base addis is CSE'd and the spill slots differ
void WGL_DrawLevel_Stitch(unsigned long arg0) {
    char* root = (char*)lbl_8054E178;
    char* dl = (char*)OFF(void*, root, 0x410);
    if (dl == 0) return;
    char* ent = (char*)OFF(void*, dl, 8) + arg0 * 0x10;
    unsigned long flags = OFF(unsigned long, root, 0x424);
    if (OFF(unsigned short, ent, 6) == 0) return;
    unsigned long mode = OFF(unsigned short, dl, 0x12);
    unsigned long hasIdx = OFF(unsigned short, dl, 0x10) != 0;
    unsigned long saved = *(unsigned long*)lbl_8054E1C8;
    unsigned long prim = (mode == 1) ? 0x98 : ((mode == 3) ? 0x80 : 0x90);
    WGL_IndexData d;
    memset(&d, 0, 0x34);
    FlushCache__27K3D_VertexBufferManager_WIIFv(OFF(void*, root, 0x8e0));

    void* cache = 0;
    unsigned long built = 0;
    unsigned long isType4 = (mode == 4);
    if (!isType4 && (OFF(unsigned long, dl, 0x14) >> 24) != 0) {
        if (hasIdx) {
            WGL_GetIndexData((K3D_S*)root, &d, OFF(unsigned short, ent, 4));
            flags |= 0x3e;
            if (d.arr[1] == 0) flags &= ~0x20UL;
            if (d.obj[2] == 0) flags &= ~0x08UL;
            if (d.obj[3] == 0) flags &= ~0x10UL;
            if (d.obj[4] == 0) flags &= ~0x02UL;
            if (d.obj[5] == 0) flags &= ~0x04UL;
        }
        if (hasIdx && fn_80276B70((const K3D_IndexBufferSet*)dl, arg0) == 0) {
            fn_80276BB0((const K3D_IndexBufferSet*)dl, arg0);
            cache = 0;
        } else {
            cache = fn_80276A54((const K3D_IndexBufferSet*)dl, OFF(long, root, 0x428), flags, arg0);
        }
        if (cache == 0) {
            built = 1;
            unsigned long sz = fn_8027635C((const K3D_IndexBufferSet*)dl);
            if ((flags & 0x20) != 0) sz += fn_802763C4((const K3D_IndexBufferSet*)dl);
            if ((flags & 0x08) != 0) sz += fn_8027642C((const K3D_IndexBufferSet*)dl);
            if ((flags & 0x10) != 0) sz += fn_80276494((const K3D_IndexBufferSet*)dl);
            if ((flags & 0x02) != 0) sz += fn_802764FC((const K3D_IndexBufferSet*)dl);
            if ((flags & 0x04) != 0) sz += fn_80276564((const K3D_IndexBufferSet*)dl);
            unsigned long bytes = (((sz + 0x40) * OFF(unsigned short, ent, 6)) + 0x5f) & ~0x1fUL;
            cache = fn_80276B1C((const K3D_IndexBufferSet*)dl, OFF(long, root, 0x428), flags, arg0, 0, bytes);
            OFF(void*, cache, 0xc) = CreateStatic__27K3D_VertexBufferManager_WIIFUlUl(OFF(void*, (char*)lbl_8054E178, 0x8e0), bytes, 0);
        }
    }

    if (isType4) {
        memset((char*)lbl_8054E1C8 + 0x34, 0, 0x50);
        GXClearVtxDesc();
        ST_SETDESC(9, 3);
        if ((flags & 0x20) != 0) ST_SETDESC(0xA, 3);
        if ((flags & 0x08) != 0) ST_SETDESC(0xB, 3);
        if ((flags & 0x10) != 0) {
            unsigned long s10 = 0xB; if ((flags & 0x08) != 0) s10 = 0xC;
            ST_SETDESC(s10, 3);
        }
        if ((flags & 0x02) != 0) {
            ST_SETDESC(0xD, 3);
            if ((flags & 0x04) != 0) ST_SETDESC(0xE, 3);
        }
        unsigned short v = OFF(unsigned short, ent, 4);
        GXBegin(prim, 6, OFF(unsigned short, ent, 6));
        for (long i = 0; i < OFF(unsigned short, ent, 6); i++) {
            ST_PIPE16(v);
            if ((flags & 0x20) != 0) ST_PIPE16(v);
            if ((flags & 0x08) != 0) ST_PIPE16(v);
            if ((flags & 0x10) != 0) ST_PIPE16(v);
            if ((flags & 0x02) != 0) {
                ST_PIPE16(v);
                if ((flags & 0x04) != 0) ST_PIPE16(v);
            }
            v++;
        }
    } else {
        if ((flags & 0x20) == 0) {
            GXSetVtxAttrFmt(6, 0xa, 0, 1, 6);
            char* rs = (char*)lbl_8054E1C8;
            void* a = OFF(void*, rs, 0x158);
            if (!(OFF(void*, rs, 0x15c) == a && OFF(unsigned char, rs, 0x1a6) == 3 && OFF(long, rs, 0) == 0)) {
                GXSetArray(0xa, a, 3);
                OFF(void*, rs, 0x15c) = a;
                OFF(unsigned char, rs, 0x1a6) = 3;
            }
        }
        if (built != 0 && cache != 0) {
            *(unsigned long*)lbl_8054E1C8 = 1;
            unsigned long listAddr = 0;
            fn_80208A24(OFF(void*, root, 0x8e0), OFF(char*, cache, 0xc), &listAddr);
            GXBeginDisplayList((void*)listAddr, OFF(unsigned long, OFF(void*, cache, 0xc), 0x14));
        }
        if (built != 0 || cache == 0) {
            memset((char*)lbl_8054E1C8 + 0x34, 0, 0x50);
            GXClearVtxDesc();
            unsigned long f;
            { unsigned long r_ = fn_8027635C((const K3D_IndexBufferSet*)dl); f = 3; if (r_ == 1) f = 2; }
            ST_SETDESC(9, f);
            if ((flags & 0x20) != 0) {
                { unsigned long r_ = fn_802763C4((const K3D_IndexBufferSet*)dl); f = 3; if (r_ == 1) f = 2; }
                ST_SETDESC(0xA, f);
            } else ST_SETDESC(0xA, 2);
            if ((flags & 0x08) != 0) {
                { unsigned long r_ = fn_8027642C((const K3D_IndexBufferSet*)dl); f = 3; if (r_ == 1) f = 2; }
                ST_SETDESC(0xB, f);
            }
            if ((flags & 0x10) != 0) {
                { unsigned long r_ = fn_80276494((const K3D_IndexBufferSet*)dl); f = 3; if (r_ == 1) f = 2; }
                unsigned long s10 = 0xB; if ((flags & 0x08) != 0) s10 = 0xC;
                ST_SETDESC(s10, f);
            }
            if ((flags & 0x02) != 0) {
                { unsigned long r_ = fn_802764FC((const K3D_IndexBufferSet*)dl); f = 3; if (r_ == 1) f = 2; }
                ST_SETDESC(0xD, f);
                if ((flags & 0x04) != 0) {
                    { unsigned long r_ = fn_80276564((const K3D_IndexBufferSet*)dl); f = 3; if (r_ == 1) f = 2; }
                    ST_SETDESC(0xE, f);
                }
            }

        }
        if (built != 0 || cache == 0) {
            const K3D_DLContext* ctxp = 0;
            unsigned long stride = 0;
            if (hasIdx) {
                WGL_GetIndexData((K3D_S*)root, &d, OFF(unsigned short, ent, 4));
            } else {
                ctxp = (const K3D_DLContext*)fn_80276AB8((const K3D_IndexBufferSet*)dl, arg0);
                stride = DrawLevel_CalcVertexStride(OFF(unsigned long, ctxp, 4), (const K3D_IndexBufferSet*)dl);
            }
            unsigned char* cursor = 0;
            unsigned long flush = 0;
            ST_SETDESC(0, 1);
            unsigned long pm = 0x101000;
            for (unsigned long b = 0; b < 8; b++) {
                if ((pm & flags & 0x0FFFF000) != 0) ST_SETDESC(b + 1, 1);
                pm <<= 1;
            }

            unsigned char f5c = 0;
            unsigned long m41c = OFF(unsigned long, root, 0x41c) & 0x08000000;
            if (m41c != 0 && (flags & 0x20) != 0) f5c = 1;
            if ((flags & 0x20) != 0 && m41c == 0) {
                for (unsigned long i = 0; i < 10; i++) GXLoadNrmMtxIndx3x3(0, i * 3);
            }
            unsigned long sp58 = flags & 0x000FF000;
            unsigned long strips = OFF(unsigned short, ent, 8);
            unsigned short tbl10[10];

            for (unsigned long i = 0; i < strips; i++) {
                if (ctxp != 0) {
                    if (cursor == 0) cursor = DrawLevel_GetFirstVertexForStripInDL(i, ctxp, stride);
                    else DrawLevel_GetNextStripFirstVertexInDL(&cursor, ctxp, stride);
                }
                for (unsigned long k = 0; k < 10; k++) tbl10[k] = 0xFFFF;
                char* recs = OFF(char*, ent, 0xc);
                unsigned long cnt2 = OFF(unsigned short, recs, 4 * i + 2);
                unsigned long last = cnt2 - 1;
                unsigned long vi = 0;
                unsigned long cnt = 0;
                unsigned long tn = 0;
                unsigned long j;
                for (j = 0; j < cnt2; j++) {
                    unsigned long mi;
                    if (ctxp != 0) mi = GetMtxIdxFromDL((const unsigned char*)cursor, (unsigned int)j, (const K3D_IndexBufferSet*)dl, ctxp, stride, (const K3D_IndexBufferElementParam*)ent);
                    else mi = GetMtxIdx((unsigned int)i, (unsigned int)j, d, (const K3D_IndexBufferElementParam*)ent);
                    cnt += 1;
                    unsigned long m29 = ST_TM(mi);
                    unsigned long n = 0;
                    for (unsigned long q = 0; q < tn; q++) { if (tbl10[q] == m29) break; n++; }
                    if (n == tn) {
                        if (tn >= 10) {
                            cnt -= 1;
                            j -= 3;
                            flush = 1;
                        } else {
                            unsigned long m3 = tn * 3;
                            GXLoadPosMtxIndx((unsigned short)m29, m3);
                            if (f5c != 0) GXLoadNrmMtxIndx3x3((unsigned short)m29, m3);
                            if (sp58 != 0) GXLoadTexMtxIndx((unsigned short)m29, m3 + 0x1e, 0);
                            tbl10[tn++] = (unsigned short)m29;
                        }
                    }
                    if (j == last) flush = 1;
                    if (flush != 0) {
                        if ((vi & 1) != 0) {
                            GXBegin(0x98, 6, (unsigned short)(cnt + 1));
                            unsigned long mi2;
                            if (ctxp != 0) mi2 = GetMtxIdxFromDL((const unsigned char*)cursor, (unsigned int)vi, (const K3D_IndexBufferSet*)dl, ctxp, stride, (const K3D_IndexBufferElementParam*)ent);
                            else mi2 = GetMtxIdx((unsigned int)i, (unsigned int)vi, d, (const K3D_IndexBufferElementParam*)ent);
                            unsigned long m4 = ST_TM(mi2);
                            unsigned long n2 = 0;
                            for (unsigned long q = 0; q < tn; q++) { if (tbl10[q] == m4) break; n2++; }
                            ST_EMIT_IDX(n2);
                            if (ctxp != 0) fn_80207CD4((unsigned char*)cursor, vi, flags, (const K3D_IndexBufferSet*)dl, ctxp, stride, ent, 1);
                            else SendSubStripVtxData__FUiUiUlRC13WGL_IndexDataPC27K3D_IndexBufferElementParam((unsigned int)i, (unsigned int)vi, flags, d, (const K3D_IndexBufferElementParam*)ent, 1);
                        } else {
                            GXBegin(0x98, 6, (unsigned short)cnt);
                        }
                        cnt = vi + cnt;
                        while (vi < cnt) {
                            unsigned long mi3;
                            if (ctxp != 0) mi3 = GetMtxIdxFromDL((const unsigned char*)cursor, (unsigned int)vi, (const K3D_IndexBufferSet*)dl, ctxp, stride, (const K3D_IndexBufferElementParam*)ent);
                            else mi3 = GetMtxIdx((unsigned int)i, (unsigned int)vi, d, (const K3D_IndexBufferElementParam*)ent);
                            unsigned long m5 = ST_TM(mi3);
                            unsigned long n3 = 0;
                            for (unsigned long q = 0; q < tn; q++) { if (tbl10[q] == m5) break; n3++; }
                            ST_EMIT_IDX(n3);
                            if (ctxp != 0) fn_80207CD4((unsigned char*)cursor, vi, flags, (const K3D_IndexBufferSet*)dl, ctxp, stride, ent, 1);
                            else SendSubStripVtxData__FUiUiUlRC13WGL_IndexDataPC27K3D_IndexBufferElementParam((unsigned int)i, (unsigned int)vi, flags, d, (const K3D_IndexBufferElementParam*)ent, 1);
                            vi++;
                        }
                        for (unsigned long k = 0; k < 10; k++) tbl10[k] = 0xFFFF;
                        vi = j + 1;
                        tn = 0;
                        cnt = 0;
                        flush = 0;
                    }
                }
            }
        }
    }

    if (built != 0 && cache != 0) {
        unsigned long size = GXEndDisplayList();
        fn_80277294(OFF(void*, root, 0x8e0), OFF(void*, cache, 0xc), size);
        void* vb = OFF(void*, cache, 0xc);
        fn_802C38E0(OFF(void*, vb, 0x28), OFF(unsigned long, vb, 0x14));
        *(unsigned long*)lbl_8054E1C8 = saved;
    }
    if (cache != 0) {
        void* vb = OFF(void*, cache, 0xc);
        if (OFF(unsigned long, vb, 0x14) != 0) GXCallDisplayList(OFF(void*, vb, 0x28), OFF(unsigned long, vb, 0x14));
    }
    GXSetCurrentMtx(OFF(unsigned long, lbl_8054E1C8, 0x1b8));
}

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
                                long biasClamp, long doEdge, long maxAniso);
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

// NONMATCHING: 89% float ramp math: fsel selects the constant or the float term; byte store keeps a clrlwi, register choice differs
extern "C" void SetRampTexture__24K3D_renderer_ApplyShadowFUlUcUc(void* self, unsigned long idx, unsigned char a,
                                                                  unsigned char b) {
    if (lbl_8054E084 == 0) {
        long size = GXGetTexBufferSize(8, 8, 1, 0, 0);
        unsigned char* tex = (unsigned char*)fn_800401B0(&lbl_804A807C, size, 0x20,
                                                         *(void**)((char*)fn_80007368(&lbl_804A807C) + 0x24));
        unsigned char* p = tex;
        for (unsigned long x = 0; x < 8; x++) {
            float t = (lbl_8054FDC0 * (float)x + lbl_8054F0DC) - lbl_8054F1B0;
            int v = (int)(float)__fsel(t, lbl_8054FA78, (double)(lbl_8054FDC0 * (float)x + lbl_8054F0DC));
            for (int j = 0; j < 8; j++) *p++ = (unsigned char)v;
        }
        lbl_8054E084 = (long)fn_800400DC(&lbl_804A807C, 0x20, *(void**)((char*)fn_80007368(&lbl_804A807C) + 0x24));
        GXInitTexObj((void*)lbl_8054E084, tex, 8, 8, 1, 0, 0, 0);
        GXInitTexObjLOD((void*)lbl_8054E084, 1, 1, lbl_8054F060, lbl_8054F060, lbl_8054F060, 0, 0, 0);
    }
    SetSamplerBind__5K3D_SFUlUlUcUc(lbl_8054E178, lbl_8054E084, idx, a, b);
}

// K3D_renderer_ApplyShadow::StartObject (0x80209B60): clears the light/TEV caches, programs the shadow light
// (direction, position, colour) from the shadow object, then walks the element list (self+0x48, stride self+0x4c,
// count self+0x54): the first element picks the blend mode and fog from its type, every element binds its texture
// matrix, TEV stage, sampler and ramp and bumps the stage counters at self+0x5c/0x5d/0x5e.
enum _GXBlendMode { _GX_BM_NONE_ = 0, _GX_BM_BLEND_ = 1, _GX_BM_LOGIC_ = 2, _GX_BM_SUBTRACT_ = 3 };
enum _GXBlendFactor { _GX_BF_ZERO_ = 0 };
enum _GXLogicOp { _GX_LO_CLEAR_ = 0 };
void WGL_SetBlendMode(enum _GXBlendMode m, enum _GXBlendFactor s, enum _GXBlendFactor d, enum _GXLogicOp op);
void WGL_SetFogColor(_GXColor c);
extern "C" void fn_8020A740(unsigned char enable, long func, unsigned char update);
extern "C" void fn_8033FB30(long a, long b, long c);
extern "C" void fn_8033FC30(long a, long b, unsigned long c);
extern "C" float fn_8027FF98(void*);
extern "C" float fn_8027FF90(void*);
extern "C" void fn_80006778(long, float, float, float, float);
extern "C" void fn_8033FCC0(unsigned char, long, long, long);
extern "C" void fn_8033F820(unsigned char, long, long, long, long);
extern "C" void fn_8033F8A0(unsigned char, long, long, long, long, long);
extern "C" void fn_8033F860(unsigned char, long, long, long, long);
extern "C" void fn_8033F900(unsigned char, long, long, long, long, long);
extern "C" void SetSamplerBind__5K3D_SFUlUlUcUc(void* self, unsigned long tex, unsigned long idx,
                                                unsigned char a, unsigned char b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void GXSetTevKColor(unsigned long id, void* c);
extern "C" void GXSetTevKColorSel(unsigned long stage, unsigned long sel);
extern "C" void GXLoadTexMtxImm(void* m, unsigned long id, unsigned long type);
extern "C" void GXSetTexCoordGen2(unsigned long coord, unsigned long func, unsigned long src, unsigned long mtx,
                                  unsigned long normalize, unsigned long postmtx);
extern "C" void GXInitLightDir(void* lt, float x, float y, float z);
extern "C" void GXInitLightPos(void* lt, float x, float y, float z);
extern "C" void GXInitLightColor(void* lt, void* col);
extern "C" void GXLoadLightObjImm(void* lt, unsigned long id);
extern "C" void PSMTXMultVecSR(const float* m, const float* src, float* dst);
extern "C" void PSMTXMultVec(const float* m, const float* src, float* dst);
extern "C" void PSVECScale(const float* src, float* dst, float s);
extern "C" void PSVECAdd(const float* a, const float* b, float* out);
extern "C" float* fn_802A2B8C(void* obj);
extern "C" float* fn_802A2B20(void* obj);
extern "C" void SetRampTexture__24K3D_renderer_ApplyShadowFUlUcUc(void* self, unsigned long idx, unsigned char a,
                                                                  unsigned char b);
extern long lbl_8054E080;
extern long lbl_8054E088;
extern void* lbl_8054E194;
extern float* lbl_8054E218;
extern float lbl_8054FDCC;
extern unsigned long lbl_8054FDC4;
extern unsigned long lbl_8054FDC8;

#define SO_BM(a, b, c) WGL_SetBlendMode((enum _GXBlendMode)(a), (enum _GXBlendFactor)(b), (enum _GXBlendFactor)(c), \
                                        (enum _GXLogicOp)0)

// NONMATCHING: 85% logic transcribed from the asm; remaining diff is block layout, stack-slot and register choice
extern "C" void fn_80209B60(void* selfp) {
    char* self = (char*)selfp;
    char fr[0x160];
    if (lbl_8054E080 != 0) {
        for (unsigned long i = 0; i < 16; i++) {
            char* rs = (char*)lbl_8054E1C8;
            if (OFF(unsigned long, rs, 4 * i + 0xb0) != 0 || OFF(unsigned long, rs, 4 * i + 0xf0) != 0 ||
                *(unsigned long*)rs != 0) {
                OFF(unsigned long, rs, 4 * i + 0xb0) = 0;
                OFF(unsigned long, rs, 4 * i + 0xf0) = 0;
                fn_8033FB30((long)i, (long)OFF(unsigned long, rs, 4 * i + 0xb0), (long)OFF(unsigned long, rs, 4 * i + 0xf0));
            }
        }
        lbl_8054E080 = 0;
    }

    char* root = (char*)lbl_8054E178;
    unsigned long on = 0;
    if ((OFF(unsigned long, root, 0x418) & 0x10) != 0 && OFF(unsigned long, root, 0x5bc) != 0) on = 1;
    if (on != 0) {
        unsigned long mode = 2;
        float* t = lbl_8054E218;
        float d = t[2] - t[1];
        if (d <= 0.0f) mode = 0;
        float a = fn_8027FF98(lbl_8054E194);
        float b = fn_8027FF90(lbl_8054E194);
        fn_80006778((long)mode, t[1], t[2], b, a);
    } else {
        fn_80006778(0, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    unsigned long v1f0 = OFF(unsigned long, lbl_8054E1C8, 0x1f0);
    unsigned long v1ec = OFF(unsigned long, lbl_8054E1C8, 0x1ec);
    if (OFF(unsigned long, lbl_8054E1C8, 0x1e8) != 0 || OFF(unsigned long, lbl_8054E1C8, 0x1f0) != v1f0 ||
        OFF(unsigned long, lbl_8054E1C8, 0x1ec) != v1ec || *(unsigned long*)lbl_8054E1C8 != 0) {
        fn_8033FC30(0, (long)v1ec, v1f0);
        OFF(unsigned long, lbl_8054E1C8, 0x1e8) = 0;
        OFF(unsigned long, lbl_8054E1C8, 0x1ec) = v1ec;
        OFF(unsigned long, lbl_8054E1C8, 0x1f0) = v1f0;
    }

    root = (char*)lbl_8054E178;
    if (OFF(unsigned long, root, 0x1AE28) != 0) {
        unsigned long r6 = OFF(unsigned long, root, 0x1AE2C);
        if (r6 == 0 && OFF(unsigned long, root, 0x1AE30) != 0) {
            fn_8020A740(1, 7, 1);
        } else {
            fn_8020A740((unsigned char)(r6 != 0), OFF(long, root, 0x1AE34), (unsigned char)(OFF(unsigned long, root, 0x1AE30) != 0));
        }
        OFF(unsigned long, root, 0x1AE28) = 0;
    }

    OFF(unsigned char, self, 0x5c) = 0;
    OFF(unsigned char, self, 0x5d) = 0;
    OFF(unsigned char, self, 0x5e) = 0;
    OFF(unsigned long, self, 0x60) = 1;

    float* p = fn_802A2B8C(lbl_8054E194);
    OFF(float, fr, 0x58) = p[0];
    OFF(float, fr, 0x68) = p[1];
    OFF(float, fr, 0x78) = -p[2];
    OFF(float, fr, 0x64) = p[12];
    OFF(float, fr, 0x5c) = p[4];
    OFF(float, fr, 0x6c) = p[5];
    OFF(float, fr, 0x7c) = -p[6];
    OFF(float, fr, 0x74) = p[13];
    OFF(float, fr, 0x60) = p[8];
    OFF(float, fr, 0x70) = p[9];
    OFF(float, fr, 0x80) = -p[10];
    OFF(float, fr, 0x84) = -p[14];
    OFF(float, fr, 0x2c) = -OFF(float, self, 0x6c);
    OFF(float, fr, 0x30) = -OFF(float, self, 0x70);
    OFF(float, fr, 0x34) = -OFF(float, self, 0x74);
    PSMTXMultVecSR((const float*)(fr + 0x58), (const float*)(fr + 0x2c), (float*)(fr + 0x20));
    GXInitLightDir(fr + 0x88, OFF(float, fr, 0x20), OFF(float, fr, 0x24), OFF(float, fr, 0x28));
    PSVECScale((const float*)(fr + 0x2c), (float*)(fr + 0x2c), lbl_8054FDCC);
    float* pos = fn_802A2B20(lbl_8054E194);
    PSVECAdd(pos, (const float*)(fr + 0x2c), (float*)(fr + 0x2c));
    PSMTXMultVec((const float*)(fr + 0x58), (const float*)(fr + 0x2c), (float*)(fr + 0x20));
    GXInitLightPos(fr + 0x88, OFF(float, fr, 0x20), OFF(float, fr, 0x24), OFF(float, fr, 0x28));
    OFF(unsigned long, fr, 0x1c) = lbl_8054FDC4;
    GXInitLightColor(fr + 0x88, fr + 0x1c);
    GXLoadLightObjImm(fr + 0x88, 1);

    OFF(float, fr, 0x38) = lbl_8054F060;
    OFF(float, fr, 0x3c) = lbl_8054F060;
    OFF(float, fr, 0x40) = lbl_8054F060;
    OFF(float, fr, 0x44) = lbl_8054F060;
    unsigned long r28 = 0;
    unsigned long n31 = 0;
    unsigned long r17 = 0xff;
    for (unsigned long r30 = 0; r30 < OFF(unsigned long, self, 0x54); r30++, r28 += 12) {
        unsigned long* sl = (unsigned long*)(fr + 0xc8 + r28);
        sl[0] = OFF(unsigned long, self, 0x48) + r30 * OFF(unsigned long, self, 0x4c);
        if (r30 == 0) {
            char* E = (char*)sl[0];
            char* O = *(char**)E;
            switch ((int)(signed char)OFF(unsigned char, O, 0x70)) {
            case 0: case 4: case 9: case 10: case 15: case 16:
            case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26:
            default: SO_BM(0, 4, 5); break;
            case 1: SO_BM(1, 4, 5); break;
            case 2: SO_BM(1, 1, 5); break;
            case 3: SO_BM(1, 6, 7); break;
            case 5: case 27: SO_BM(1, 1, 1); break;
            case 6: SO_BM(1, 0, 3); break;
            case 7: SO_BM(1, 5, 4); break;
            case 8: SO_BM(1, 1, 4); break;
            case 11: SO_BM(1, 0, 2); break;
            case 12: SO_BM(1, 0, 4); break;
            case 13: SO_BM(1, 0, 5); break;
            case 14: SO_BM(1, 4, 1); break;
            case 17: SO_BM(1, 1, 3); break;
            }

            root = (char*)lbl_8054E178;
            O = *(char**)E;
            signed char type2 = (signed char)OFF(unsigned char, O, 0x70);
            unsigned long r4v = OFF(unsigned long, root, 0x5bc);
            if ((r4v & 1) != 0 && (unsigned long)(int)type2 <= 0x11) {
                switch ((int)type2) {
                case 5: case 6: case 16: case 17:
                    if (r4v != 3) {
                        OFF(unsigned long, root, 0x5bc) = 3;
                        _GXColor c0 = {0, 0, 0, 0};
                        WGL_SetFogColor(c0);
                    }
                    break;
                case 11:
                    if (r4v != 5) {
                        OFF(unsigned long, root, 0x5bc) = 5;
                        _GXColor c1 = *(_GXColor*)&lbl_8054FDC8;
                        WGL_SetFogColor(c1);
                    }
                    break;
                case 12: case 13: case 15:
                    break;
                case 0: case 1: case 2: case 3: case 4: case 7: case 8: case 9: case 10: case 14:
                    if (r4v != 1) {
                        OFF(unsigned long, root, 0x5bc) = 1;
                        unsigned long fv = OFF(unsigned long, root, 0x1AE0C);
                        OFF(unsigned long, fr, 0x18) = fv;
                        char* st = (char*)lbl_8054E1C8;
                        if (OFF(unsigned long, st, 0x1d4) != fv || *(unsigned long*)st != 0) {
                            OFF(unsigned long, fr, 0x14) = fv;
                            fn_80340080((unsigned long*)(fr + 0x14));
                            fn_8020A71C((_GXColor*)(st + 0x1d4), (const _GXColor*)(fr + 0x18));
                        }
                    }
                    break;
                }
            }

            char* O2 = *(char**)E;
            char* S = *(char**)O2;
            OFF(unsigned long, self, 0x60) = OFF(unsigned long, S, 0xd0) & 0x40000000;
            lbl_8054E088 = (long)(OFF(unsigned long, S, 0xd0) & 0x08000000);
        }

        unsigned long cnt = OFF(unsigned long, self, 0x54);
        unsigned long r21 = (cnt - 1 - r30) != 0;
        unsigned long r20 = (r30 == 0) ? r21 : 2;
        unsigned long r19 = r20;
        {
            char* E = (char*)sl[0];
            char* S = *(char**)*(char**)E;
            if ((OFF(unsigned long, S, 0xd0) & 0x04000000) != 0) r19 = 0;
        }

        unsigned long r16 = 3;
        unsigned long j = 0;
        unsigned long off = 0;
        while (j < r30 && r16 != 0) {
            unsigned long* sj = (unsigned long*)(fr + 0xc8 + off);
            if ((r16 & 1) != 0) {
                if (OFF(unsigned long, (char*)sl[0], 0x38) == OFF(unsigned long, (char*)sj[0], 0x38)) {
                    r16 &= ~1UL;
                    sl[1] = sj[1];
                }
            }
            if ((r16 & 2) != 0) {
                char* Ec = (char*)sl[0];
                char* Ej = (char*)sj[0];
                if (OFF(unsigned long, OFF(char*, Ec, 4), 4) == OFF(unsigned long, OFF(char*, Ej, 4), 4)) {
                    r16 &= ~2UL;
                    sl[2] = sj[2];
                }
            }
            j++;
            off += 12;
        }

        if ((r16 & 1) != 0) {
            OFF(unsigned long, fr, 8) = OFF(unsigned long, (char*)sl[0], 0x38);
            GXSetTevKColor(n31, fr + 8);
            sl[1] = n31 + 0xc;
            n31++;
        }
        GXSetTevKColorSel(OFF(unsigned char, self, 0x5e), sl[1]);
        if ((r16 & 2) != 0) {
            unsigned char c5d = OFF(unsigned char, self, 0x5d);
            sl[2] = c5d;
            unsigned long tex = OFF(unsigned long, OFF(char*, (char*)sl[0], 4), 4);
            OFF(unsigned char, self, 0x5d) = c5d + 1;
            SetSamplerBind__5K3D_SFUlUlUcUc((char*)lbl_8054E178, tex, c5d, 0, 0);
        }

        unsigned char c5c = OFF(unsigned char, self, 0x5c);
        unsigned long r15 = c5c * 3 + 0x1e;
        GXLoadTexMtxImm((char*)sl[0] + 8, r15, 1);
        GXSetTexCoordGen2(c5c, 1, 0, r15, 0, 0x7d);
        OFF(unsigned char, self, 0x5c) = c5c + 1;
        fn_8033FCC0(OFF(unsigned char, self, 0x5e), (long)c5c, (long)sl[2], 0xff);
        fn_8033F820(OFF(unsigned char, self, 0x5e), 0xf, 0xe, 8, 0xf);
        fn_8033F8A0(OFF(unsigned char, self, 0x5e), 0, 0, 0, 1, (long)r19);
        fn_8033F860(OFF(unsigned char, self, 0x5e), 7, 7, 7, 7);
        fn_8033F900(OFF(unsigned char, self, 0x5e), 0, 0, 0, 0, (long)r19);
        OFF(unsigned char, self, 0x5e) += 1;

        {
            char* S = *(char**)*(char**)sl[0];
            if ((OFF(unsigned long, S, 0xd0) & 0x04000000) != 0) {
                if (r17 == 0xff) {
                    r17 = OFF(unsigned char, self, 0x5d);
                    OFF(unsigned char, self, 0x5d) = r17 + 1;
                    SetRampTexture__24K3D_renderer_ApplyShadowFUlUcUc(self, r17, 0, 0);
                }
                unsigned char r19b = OFF(unsigned char, self, 0x5c);
                memcpy(fr + 0x48, (char*)sl[0] + 0x28, 0x10);
                unsigned long r16c = r19b * 3 + 0x1e;
                GXLoadTexMtxImm(fr + 0x38, r16c, 1);
                GXSetTexCoordGen2(r19b, 1, 0, r16c, 0, 0x7d);
                OFF(unsigned char, self, 0x5c) = r19b + 1;
                fn_8033FCC0(OFF(unsigned char, self, 0x5e), (long)r19b, (long)r17, 0xff);
                fn_8033F820(OFF(unsigned char, self, 0x5e), 0xf, 0, 8, 0xf);
                fn_8033F8A0(OFF(unsigned char, self, 0x5e), 0, 0, 0, 1, (long)r20);
                fn_8033F860(OFF(unsigned char, self, 0x5e), 7, 7, 7, 7);
                fn_8033F900(OFF(unsigned char, self, 0x5e), 0, 0, 0, 0, (long)r20);
                OFF(unsigned char, self, 0x5e) += 1;
            }
        }

        if (r30 != 0) {
            char* E0 = *(char**)(fr + 0xc8);
            char* S0 = *(char**)*(char**)E0;
            if (OFF(unsigned char, S0, 0x14c) == 0) {
                fn_8033FCC0(OFF(unsigned char, self, 0x5e), 0xff, 0xff, 0xff);
                fn_8033F820(OFF(unsigned char, self, 0x5e), 0xf, 2, 4, 4);
                fn_8033F8A0(OFF(unsigned char, self, 0x5e), 1, 0, 0, 1, 2);
                fn_8033F860(OFF(unsigned char, self, 0x5e), 7, 7, 7, 7);
                fn_8033F900(OFF(unsigned char, self, 0x5e), 0, 0, 0, 0, 2);
                OFF(unsigned char, self, 0x5e) += 1;
                fn_8033FCC0(OFF(unsigned char, self, 0x5e), 0xff, 0xff, 0xff);
                fn_8033F820(OFF(unsigned char, self, 0x5e), 0xf, 2, 0xc, 4);
                fn_8033F8A0(OFF(unsigned char, self, 0x5e), 0, 0, 0, 1, (long)r21);
                fn_8033F860(OFF(unsigned char, self, 0x5e), 7, 7, 7, 7);
                fn_8033F900(OFF(unsigned char, self, 0x5e), 0, 0, 0, 0, (long)r21);
            } else {
                fn_8033FCC0(OFF(unsigned char, self, 0x5e), 0xff, 0xff, 0xff);
                fn_8033F820(OFF(unsigned char, self, 0x5e), 4, 2, 4, 0xf);
                fn_8033F8A0(OFF(unsigned char, self, 0x5e), 0xe, 0, 0, 1, 2);
                fn_8033F860(OFF(unsigned char, self, 0x5e), 7, 7, 7, 7);
                fn_8033F900(OFF(unsigned char, self, 0x5e), 0, 0, 0, 0, 2);
                OFF(unsigned char, self, 0x5e) += 1;
                fn_8033FCC0(OFF(unsigned char, self, 0x5e), 0xff, 0xff, 0xff);
                fn_8033F820(OFF(unsigned char, self, 0x5e), 4, 0xf, 2, 4);
                fn_8033F8A0(OFF(unsigned char, self, 0x5e), 0xf, 0, 0, 1, (long)r21);
                fn_8033F860(OFF(unsigned char, self, 0x5e), 7, 7, 7, 7);
                fn_8033F900(OFF(unsigned char, self, 0x5e), 0, 0, 0, 0, (long)r21);
            }
            OFF(unsigned char, self, 0x5e) += 1;
        }
    }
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
