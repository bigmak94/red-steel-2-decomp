// K3D_geometric (geometry buffers) functions 0x8024E178-0x80250F54 (packet D0295): static and dynamic geometry
// setup, render and draw-batch helpers, index-buffer copy without degenerate triangles, vertex buffer compute,
// vertex compression helpers and the color/dynamic vertex buffer getters.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                            // K3D heap
extern "C" void* fn_800403C4(void* heap, void* p);           // K3D heap free
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void DCZeroRange(void* p, unsigned long n);
extern "C" void DCStoreRangeNoSync(void* p, unsigned long n);
extern "C" void fn_802A5A10(void* p);                       // operator delete(void*)

struct K3D_material_atomic { char p0[0x18]; unsigned long f18; };   // +0x18 flags (mask test)
struct K3D_VisualInstance;
struct K3D_VertexFormat;
struct K3D_material;
struct K3D_VertexBuffer { char p0[0x24]; unsigned char f24; };
struct K3D_VertexFormat { unsigned long flags0; };
class K3D_geoNode;
class K3D_VertexBufferManager_WII {
public:
    void DestroyStatic(K3D_VertexBuffer* vb);
    void LockStorage(unsigned long size, unsigned long frame, K3D_VertexBuffer* vb, void** out, bool b);
};
class K3D_VertexBufferManager_Base { public: bool bAreFrameAndLODValid(K3D_VertexBuffer* vb, unsigned long frame); };
class K3D_VertexFormatManager { public: void SetVertexFormat(K3D_VertexFormat** slot, unsigned long bits); };
// Node of the geometry list at +0x64: vtable slot 13 (0x3C) gives the format bits, next at +8, owner at +0xC.
class K3D_geoNode {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual unsigned long GetFormatBits();
    char p4[4];
    K3D_geoNode* next8;                                     // +0x08
    void* owner;                                            // +0x0C
};
// Color buffer entry (0x14 bytes): the vertex buffer at +0x10.
struct K3D_colEntry_ { char p0[0x10]; K3D_VertexBuffer* vb10; char p14[4]; };
// Renderer: vtable slot 11 (0x34) draws one material batch.
class K3D_renderer {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void DrawBatch(unsigned long idx, K3D_material_atomic* m);
    char p4[0x14 - 0x4];
    unsigned long mask14;                                   // +0x14 flag mask
};
class K3D_IndexBufferSet;
struct MTH_tt_Vector2 { float x, y; };
struct MTH_tt_Vector3i8 { unsigned char x, y, z; };
struct MTH_tt_Vector2i16 { short x, y; };

// GOM: only the flags word at +4 is used here.
class GOM {
public:
    char p0[4];
    unsigned long flags;                                    // +0x04, bit 0 read by b_Applyable
    bool b_Applyable() const;
};

// Element of the geometry list at +0x60 (0x18 bytes): id at +4.
struct K3D_geoElem_ {
    char p0[4];
    unsigned short id;                                      // +0x04
    char p6[0x18 - 6];
};

// Template table (K3D_S+0x454): two word arrays at +0x10 (count at +0x14).
struct K3D_tplTbl_ { char p0[0x10]; unsigned long* a10; unsigned long n14; };
struct K3DObj104_ { char p0[0x18]; unsigned long f18; };
// Draw list (K3D_S+0x410): count at +4, 0x10-byte elements at +8 (word 0 = material id in its low 16 bits).
struct K3D_drawElem_ { unsigned long w0; char p4[0xC]; };
struct K3D_drawList_ { char p0[4]; unsigned long count4; K3D_drawElem_* elems8; };
struct K3D_S_ {
    char p0[0x104];
    K3DObj104_* o104;                                       // +0x104
    char p108[0x410 - 0x108];
    K3D_drawList_* dl410;                                   // +0x410
    char p414[0x41C - 0x414];
    unsigned long f41C;                                     // +0x41C state flags (bit 2 selects 3-byte stride)
    char p420[0x428 - 0x420];
    unsigned long frame428;                                 // +0x428
    char p42C[0x430 - 0x42C];
    K3D_VisualInstance* vi430;                              // +0x430
    char p434[0x444 - 0x434];
    unsigned char* p444;                                    // +0x444
    unsigned char* p448;                                    // +0x448
    char p44C[0x454 - 0x44C];
    K3D_tplTbl_* t454;                                      // +0x454
    char p458[0x45C - 0x458];
    unsigned long* p45C;                                    // +0x45C 32-bit lookup table
    char p460[0x8E0 - 0x460];
    K3D_VertexBufferManager_WII* mgr8E0;                    // +0x8E0
    char p8E4[0x19E58 - 0x8E4];
    K3D_VertexFormatManager* vfm19E58;                      // +0x19E58
};
extern K3D_S_* lbl_8054E178;

// Template lookup (returns the material list of a template entry).
extern "C" void* fn_8022AAD8(void* t454, unsigned long i, unsigned long id, K3D_VisualInstance* vi);

// Object at K3D_geometric+0x98: virtual deleting destructor in slot 0.
class K3D_geoAux98_ { public: virtual void Dtor(int del); };

class K3D_geometric {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    char p0[0x08];
    unsigned long f0C;                                      // +0x0C vertex format bits (UpdateVertexFormat)
    char p10[0x20 - 0x10];
    unsigned long f20;                                      // +0x20 flags, bit 16 read by b_AreGlobalNormalsAllowed, bit 6 cleared by RemoveVertexBuffers
    char p24[0x30 - 0x24];
    unsigned long u30;                                      // +0x30
    char p34[0x3C - 0x34];
    unsigned long n3c;                                      // +0x3C
    char p40[0x44 - 0x40];
    unsigned long n44;                                      // +0x44 color buffer entries
    K3D_colEntry_* col48;                                   // +0x48 color buffer table (0x14 per entry)
    unsigned long u4C;                                      // +0x4C
    char p50[0x54 - 0x50];
    unsigned long u54;                                      // +0x54
    char p58[0x60 - 0x58];
    K3D_geoElem_* elems;                                    // +0x60
    K3D_geoNode* list64;                                    // +0x64 node list (next at +8)
    char p68[0x84 - 0x68];
    unsigned long* m84;                                     // +0x84 word mask array
    unsigned long n88;                                      // +0x88 mask count
    unsigned char b8C;                                      // +0x8C enable flag
    unsigned char idx8D;                                    // +0x8D element index
    unsigned char b8E;                                      // +0x8E
    unsigned char b8F;                                      // +0x8F
    unsigned long u90;                                      // +0x90
    K3D_VertexBuffer* vb94;                                 // +0x94
    K3D_geoAux98_* o98;                                     // +0x98
    K3D_VertexFormat* fmt9C;                                // +0x9C
    void* pA0;
    void* pA4;
    void* pA8;
    void* pAC;
    void* pB0;
    unsigned long uB4;                                      // +0xB4
    bool b_CanDrawBatch(K3D_material_atomic** out);
    bool b_AreGlobalNormalsAllowed();
    bool b_AreGlobalNormalsAllowed4Skin();
    void DrawElements(K3D_VisualInstance* vi, K3D_material* mat, K3D_renderer* rd);
    void InvalidateAllColorVertexBuffer();
    void RemoveVertexBuffers();
    void UpdateVertexFormat();
    void GetDynamicPointVertexBuffer(K3D_VertexBuffer* vb, K3D_VisualInstance* vi);
    void GetDynamicNormalVertexBuffer(K3D_VertexBuffer* vb, K3D_VisualInstance* vi);
    void GetDynamicColor1VertexBuffer(K3D_VertexBuffer* vb, K3D_VisualInstance* vi);
};

// K3D_MeshComputeParam_Wii: four heap buffers at +0x24..+0x30.
struct K3D_MeshComputeParam_Wii_ { char p0[0x24]; void* b24; void* b28; void* b2C; void* b30; };

// UniqueNormalArray: only the singleton accessor is used here.
class UniqueNormalArray {
public:
    static UniqueNormalArray* po_GetInstance();
    char p0[4];
    unsigned long n4;                                       // +0x04
};

struct K3D_IBRec_ { unsigned short a, b; };                 // 4-byte record: first index a, index count b
struct K3D_IBElem_ {                                        // 0x10 bytes
    unsigned long w0;                                       // +0x00 (0xFFFFFFFE = sentinel)
    unsigned short base4;                                   // +0x04 index base of the runs
    char p6[2];
    unsigned short n8;                                      // +0x08 record count
    char pA[2];
    K3D_IBRec_* recs;                                       // +0x0C
};
struct K3D_IBFmt_ {
    unsigned long count0;                                   // +0x00 entries written
    char p4[8];
    unsigned long kind;                                     // +0x0C index size in bytes (1, 2 or 4)
    char p10[4];
    void* data14;                                           // +0x14 destination buffer
};
class K3D_IndexBufferSet {                                  // vtable at +0 (slot 3 allocates the buffer)
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void AllocIndexData(unsigned long off, unsigned long size, unsigned long kind, unsigned long stride, unsigned long extra);
    unsigned long count;                                    // +0x04
    K3D_IBElem_* elems;                                     // +0x08
    K3D_IBFmt_** fmts;                                      // +0x0C one format per index buffer
};

// ---- 0x8024EDFC: GOM::b_Applyable() const
bool GOM::b_Applyable() const {
    return !(flags & 1);
}

// ---- 0x8024EE10: GOM::GetVertexComponents() const (no components)
extern "C" unsigned long fn_8024EE10() {
    return 0;
}

// ---- 0x8024EE18: MEM_M_clearmemDC(void*, unsigned long): zero a buffer, using DCZeroRange on the cache-aligned middle
// NONMATCHING: 92.9% loop and branch layout differs (register allocation)
void MEM_M_clearmemDC(void* p, unsigned long n) {
    char* a = (char*)(((unsigned long)p + 31) & ~31UL);
    unsigned long head = (unsigned long)a - (unsigned long)p;
    long body = (long)((n - head) & ~31UL);
    if (body > 32) {
        DCZeroRange(a, body);
        char* q = (char*)p;
        for (unsigned long i = 0; i < head; i++) {
            *q++ = 0;
        }
        q = (char*)p + body;
        for (unsigned long i = 0; i < n - body; i++) {
            *q++ = 0;
        }
    } else {
        memset(p, 0, n);
    }
}

// ---- 0x8024EEC0: flush a buffer to memory and mark it dirty
extern "C" void fn_8024EEC0(void* self, void* src) {
    struct Buf_ { char p0[0x14]; unsigned long size14; char p18[0x28 - 0x18]; void* ptr28; };
    Buf_* b = (Buf_*)src;
    DCStoreRangeNoSync(b->ptr28, b->size14);
    ((unsigned long*)self)[7] = 1;                          // +0x1C
}

// ---- 0x8024EEFC: K3D_geometric::b_CanDrawBatch(K3D_material_atomic**)
// NONMATCHING: 91.8% register allocation of the table pointers; store placed before the test
bool K3D_geometric::b_CanDrawBatch(K3D_material_atomic** out) {
    K3D_S_* s = lbl_8054E178;
    if (s->o104->f18 == 0) {
        return false;
    }
    if (b8C == 0) {
        return false;
    }
    K3D_tplTbl_* tbl = s->t454;
    unsigned long* m = m84;
    unsigned long cnt = tbl->n14;
    if (n88 < cnt) {
        cnt = n88;
    }
    unsigned long* t = tbl->a10;
    unsigned long ok;
    do {
        unsigned long a = *m++;
        unsigned long b = *t++;
        if (a != (a & b)) {
            ok = 0;
            goto done;
        }
    } while (--cnt != 0);
    ok = 1;
done:
    if (!ok) {
        return false;
    }
    K3D_material_atomic* r = (K3D_material_atomic*)fn_8022AAD8(tbl, idx8D, elems[idx8D].id, s->vi430);
    bool nz = r != 0;
    *out = r;
    return nz;
}

// ---- 0x8024EFE8: K3D_geometric::DrawElements(K3D_VisualInstance*, K3D_material*, K3D_renderer*)
// NONMATCHING: 98.5% register allocation in the draw loop
void K3D_geometric::DrawElements(K3D_VisualInstance* vi, K3D_material* mat, K3D_renderer* rd) {
    K3D_material_atomic* sp8 = 0;
    K3D_drawList_* dl = lbl_8054E178->dl410;
    unsigned long mask = rd->mask14;
    unsigned long n = dl->count4;
    unsigned long i = 0;
    if (b8C != 0) {
        n -= 1;
    }
    if (b_CanDrawBatch(&sp8)) {
        if (mask & sp8->f18) {
            rd->DrawBatch(b8F, sp8);
        }
        i = b8E + idx8D;
    }
    while (i < n) {
        K3D_material_atomic* m = (K3D_material_atomic*)fn_8022AAD8(mat, i, (unsigned short)dl->elems8[i].w0, vi);
        sp8 = m;
        if (m != 0 && (mask & m->f18)) {
            rd->DrawBatch(i, m);
        }
        i++;
    }
}

// ---- 0x8024F100: CopyIBDataWithoutDegenerate(K3D_IndexBufferSet*, unsigned long, void*, unsigned short*, unsigned short*, unsigned long)
// NONMATCHING: 90.6% per-kind store code is laid out differently (size +16)
void CopyIBDataWithoutDegenerate(K3D_IndexBufferSet* ibs, unsigned long idx, void* dst, unsigned short* src, unsigned short* remap, unsigned long count) {
    K3D_IBFmt_* fmt = ibs->fmts[idx];
    unsigned long written = 0;
    bool any = false;
    for (unsigned long i = 0; i < ibs->count; i++) {
        K3D_IBElem_* e = &ibs->elems[i];
        if (e->w0 == 0xFFFFFFFEUL) {
            return;
        }
        if (e->n8 != 0) {
            for (unsigned long j = 0; j < e->n8; j++) {
                K3D_IBRec_* rec = &e->recs[j];
                if (fmt != 0) {
                    for (unsigned long k = 0; k < rec->b; k++) {
                        switch (fmt->kind) {
                        case 1:
                            if (remap != 0) {
                                ((unsigned char*)dst)[written] = (unsigned char)remap[src[rec->a + e->base4 + k]];
                            } else {
                                ((unsigned char*)dst)[written] = (unsigned char)src[rec->a + e->base4 + k];
                            }
                            break;
                        case 2:
                            if (remap != 0) {
                                ((unsigned short*)dst)[written] = remap[src[rec->a + e->base4 + k]];
                            } else {
                                ((unsigned short*)dst)[written] = src[rec->a + e->base4 + k];
                            }
                            break;
                        case 4:
                            if (remap != 0) {
                                ((unsigned long*)dst)[written] = remap[src[rec->a + e->base4 + k]];
                            } else {
                                ((unsigned long*)dst)[written] = src[rec->a + e->base4 + k];
                            }
                            break;
                        }
                        written++;
                    }
                }
            }
            any = true;
        }
    }
    if (any) {
        return;
    }
    switch (fmt->kind) {
    case 1:
        for (unsigned long k = 0; k < count; k++) {
            if (remap != 0) {
                ((unsigned char*)dst)[k] = (unsigned char)remap[src[k]];
            } else {
                ((unsigned char*)dst)[k] = (unsigned char)src[k];
            }
        }
        break;
    case 2:
        for (unsigned long k = 0; k < count; k++) {
            if (remap != 0) {
                ((unsigned short*)dst)[k] = remap[src[k]];
            } else {
                ((unsigned short*)dst)[k] = src[k];
            }
        }
        break;
    case 4:
        for (unsigned long k = 0; k < count; k++) {
            if (remap != 0) {
                ((unsigned long*)dst)[k] = remap[src[k]];
            } else {
                ((unsigned long*)dst)[k] = src[k];
            }
        }
        break;
    }
}

// ---- 0x8024F3D0: u32_GetIBSizeWithoutDegenerateTriangles(K3D_IndexBufferSet*, unsigned long)

// NONMATCHING: 97.7% loop register allocation
unsigned long u32_GetIBSizeWithoutDegenerateTriangles(K3D_IndexBufferSet* ibs, unsigned long def) {
    unsigned long total = 0;
    for (unsigned long i = 0; i < ibs->count; i++) {
        K3D_IBElem_* e = &ibs->elems[i];
        if (e->w0 == 0xFFFFFFFEUL) {
            return def;
        }
        if (e->n8 != 0) {
            for (unsigned long k = 0; k < e->n8; k++) {
                total += e->recs[k].b;
            }
        }
    }
    if (total == 0) {
        return def;
    }
    return total;
}

// ---- 0x8024F45C: ComputeColorVertexBuffersFromD3DToWii(K3D_geometric*, K3D_IndexBufferSet*, unsigned long&)
struct GeoHdr2_ { unsigned long n0; char p4[4]; unsigned long n8; char pC[8]; unsigned short* src14; };
struct GeoAux2_ { char p0[0xC]; GeoHdr2_** pp; };          // +0x0C pointer to the header pointer
struct GeoF_ {
    char p0[0x3C];
    unsigned long n3c;                                      // +0x3C unique entries
    K3D_IBRec_* p40;                                        // +0x40 (a, b) pairs
    char p44[0x98 - 0x44];
    GeoAux2_* aux98;                                        // +0x98
    char p9C[0xA0 - 0x9C];
    unsigned short* a0;                                     // +0xA0
    char pA4[0xA8 - 0xA4];
    unsigned short* b8;                                     // +0xA8
};
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" unsigned long fn_802765CC(void* o);
extern "C" unsigned long fn_80276608(void* o);
extern "C" unsigned long fn_80276644(void* o);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

// NONMATCHING: 81.3% size +8 bytes; scheduling of the remap loop and the vf3 call
extern "C" void fn_8024F45C(GeoF_* g, K3D_IndexBufferSet* ibs, unsigned long* cnt) {
    GeoHdr2_* hdr = *g->aux98->pp;
    unsigned long n31 = hdr->n8;
    if (*(unsigned long*)((char*)lbl_8054E178 + 0x19E70) == 0) {
        return;
    }
    if (g->n3c == 0) {
        return;
    }
    unsigned long n28 = hdr->n0;
    void* t = fn_80007368(lbl_804A807C);
    unsigned short* remap = (unsigned short*)fn_800400DC(lbl_804A807C, n28 * 2, *(void**)((char*)t + 0x24));
    for (unsigned long i = 0; i < n28; i++) {
        unsigned long m = 0;
        unsigned long nn = g->n3c;
        for (unsigned long j = 0; j < nn; j++) {
            if (g->p40[j].a == g->a0[i] && g->p40[j].b == g->b8[i]) {
                break;
            }
            m++;
        }
        if (m < nn) {
            remap[i] = (unsigned short)m;
        } else {
            remap[i] = 0;
        }
    }
    unsigned long n3c = g->n3c;
    unsigned long size = u32_GetIBSizeWithoutDegenerateTriangles(ibs, n31);
    unsigned long kind = (n31 >= 0x100) ? 2 : 1;
    ibs->AllocIndexData(*cnt, size, kind, 0x18, 0);
    CopyIBDataWithoutDegenerate(ibs, *cnt, ibs->fmts[*cnt]->data14, hdr->src14, remap, n31);
    ibs->fmts[*cnt]->count0 = n3c;
    (*cnt)++;
}

// ---- 0x8024F5F8: K3D_MeshComputeParam_Wii::~K3D_MeshComputeParam_Wii(del): free the four buffers
extern "C" void* __dt__24K3D_MeshComputeParam_WiiFv(void* self, short del) {
    K3D_MeshComputeParam_Wii_* m = (K3D_MeshComputeParam_Wii_*)self;
    if (self != 0) {
        if (m->b24 != 0) fn_800403C4(lbl_804A807C, m->b24);
        if (m->b28 != 0) fn_800403C4(lbl_804A807C, m->b28);
        if (m->b2C != 0) fn_800403C4(lbl_804A807C, m->b2C);
        if (m->b30 != 0) fn_800403C4(lbl_804A807C, m->b30);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// ---- 0x8024F6A4: K3D_CompressNormalWii(MTH_tt_Vector3i8&, const MTH_tt_Vector3&): normal * 64 as signed bytes
extern float lbl_8054FDA8;                                  // 64.0f
// NONMATCHING: 79.0% paired-single round trip differs from the target; extra conversion code
void K3D_CompressNormalWii(MTH_tt_Vector3i8& o, const MTH_tt_Vector3& v) {
    float t[4];
    register float k = lbl_8054FDA8;
    register float* tp = t;
    register const float* srcp = (const float*)&v;
    register float a, b;
    asm {
        psq_l a, 0(srcp), 0, 0
        ps_muls0 a, a, k
        psq_st a, 0(tp), 0, 0
        psq_l b, 8(srcp), 1, 0
        ps_muls0 b, b, k
        psq_st b, 8(tp), 1, 0
    }
    o.x = (unsigned char)(int)t[0];
    o.y = (unsigned char)(int)t[1];
    o.z = (unsigned char)(int)t[2];
}

// ---- 0x8024F70C: K3D_CompressUVWii(MTH_tt_Vector2i16&, const MTH_tt_Vector2&): uv * 1024 as shorts
extern float lbl_8054F470;                                  // 1024.0f
// NONMATCHING: 88.9% paired-single round trip differs from the target; extra conversion code
void K3D_CompressUVWii(MTH_tt_Vector2i16& o, const MTH_tt_Vector2& v) {
    float t[2];
    register float k = lbl_8054F470;
    register float* tp = t;
    register const float* srcp = (const float*)&v;
    register float a;
    asm {
        psq_l a, 0(srcp), 0, 0
        ps_muls0 a, a, k
        psq_st a, 0(tp), 0, 0
    }
    o.x = (short)(int)t[0];
    o.y = (short)(int)t[1];
}

// ---- 0x8024F754: K3D_geometric::b_AreGlobalNormalsAllowed() const
bool K3D_geometric::b_AreGlobalNormalsAllowed() {
    if (UniqueNormalArray::po_GetInstance()->n4 != 0 && !(f20 & 0x10000) && b_AreGlobalNormalsAllowed4Skin()) {
        return true;
    }
    return false;
}

// ---- 0x8025046C: K3D_geometric::RemoveVertexBuffers()
// NONMATCHING: 98.6% size -4 bytes; ordering of the zeroing stores
void K3D_geometric::RemoveVertexBuffers() {
    K3D_VertexBuffer* v = vb94;
    u90 = 0;
    f20 &= ~0x40UL;
    if (v != 0) {
        lbl_8054E178->mgr8E0->DestroyStatic(v);
        vb94 = 0;
    }
    if (o98 != 0) {
        o98->Dtor(1);
        o98 = 0;
    }
    uB4 = 0;
    if (pA0 != 0) {
        fn_800403C4(lbl_804A807C, pA0);
        pA0 = 0;
    }
    if (pA4 != 0) {
        fn_800403C4(lbl_804A807C, pA4);
        pA4 = 0;
    }
    if (pA8 != 0) {
        fn_800403C4(lbl_804A807C, pA8);
        pA8 = 0;
    }
    if (pAC != 0) {
        fn_800403C4(lbl_804A807C, pAC);
        pAC = 0;
    }
    if (pB0 != 0) {
        fn_800403C4(lbl_804A807C, pB0);
        pB0 = 0;
    }
}

// ---- 0x80250594: K3D_geometric::UpdateVertexFormat()
// NONMATCHING: 97.3% register allocation in the node loop
void K3D_geometric::UpdateVertexFormat() {
    f0C = 1;
    if (u4C != 0) {
        f0C = 3;
    }
    if (u54 != 0) {
        f0C |= 4;
    }
    if (u30 != 0) {
        f0C |= 0x10;
    }
    for (K3D_geoNode* n = list64; n != 0; n = n->next8) {
        n->owner = this;
        f0C |= n->GetFormatBits();
    }
    if (fmt9C == 0 || (fmt9C->flags0 & 0xFFF) != (f0C & 0xFFF)) {
        lbl_8054E178->vfm19E58->SetVertexFormat(&fmt9C, f0C & 0xFFF);
    }
}

// ---- 0x8025091C: K3D_geometric::InvalidateAllColorVertexBuffer()
void K3D_geometric::InvalidateAllColorVertexBuffer() {
    for (unsigned long i = 0; i < n44; i++) {
        K3D_colEntry_* e = &col48[i];
        if (e->vb10 != 0) {
            lbl_8054E178->mgr8E0->DestroyStatic(e->vb10);
            e->vb10 = 0;
        }
    }
}

// ---- 0x8025098C: K3D_geometric::GetDynamicPointVertexBuffer(K3D_VertexBuffer*, K3D_VisualInstance*)
// NONMATCHING: 99.2% register allocation
void K3D_geometric::GetDynamicPointVertexBuffer(K3D_VertexBuffer* vb, K3D_VisualInstance* vi) {
    if (((K3D_VertexBufferManager_Base*)lbl_8054E178->mgr8E0)->bAreFrameAndLODValid(vb, lbl_8054E178->frame428)) {
        return;
    }
    unsigned long n = fn_802765CC(o98);
    unsigned char* src = lbl_8054E178->p444;
    unsigned long size = n * 0xC;
    void* tmp;
    lbl_8054E178->mgr8E0->LockStorage(size, lbl_8054E178->frame428, vb, &tmp, false);
    MEM_M_clearmemDC(tmp, size);
    memcpy(tmp, src, size);
    fn_8024EEC0(lbl_8054E178->mgr8E0, vb);
}

// ---- 0x80250A2C: K3D_geometric::GetDynamicNormalVertexBuffer(K3D_VertexBuffer*, K3D_VisualInstance*)
// NONMATCHING: 99.8% register allocation
void K3D_geometric::GetDynamicNormalVertexBuffer(K3D_VertexBuffer* vb, K3D_VisualInstance* vi) {
    if (((K3D_VertexBufferManager_Base*)lbl_8054E178->mgr8E0)->bAreFrameAndLODValid(vb, lbl_8054E178->frame428)) {
        return;
    }
    unsigned long n = fn_80276608(o98);
    unsigned char* src = lbl_8054E178->p448;
    void* tmp;
    lbl_8054E178->mgr8E0->LockStorage(n * 12, lbl_8054E178->frame428, vb, &tmp, false);
    unsigned long stride = 0xC;
    if (lbl_8054E178->f41C & 4) {
        stride = 3;
        vb->f24 = (unsigned char)(vb->f24 | 2);
    } else {
        vb->f24 = (unsigned char)(vb->f24 & ~2);
    }
    n = n * stride;
    MEM_M_clearmemDC(tmp, n);
    memcpy(tmp, src, n);
    fn_8024EEC0(lbl_8054E178->mgr8E0, vb);
}

// ---- 0x80250B0C: K3D_geometric::GetDynamicColor1VertexBuffer(K3D_VertexBuffer*, K3D_VisualInstance*)
// NONMATCHING: 90.0% size -16 bytes; the indirect gather path is laid out differently
void K3D_geometric::GetDynamicColor1VertexBuffer(K3D_VertexBuffer* vb, K3D_VisualInstance* vi) {
    if (((K3D_VertexBufferManager_Base*)lbl_8054E178->mgr8E0)->bAreFrameAndLODValid(vb, lbl_8054E178->frame428)) {
        return;
    }
    unsigned long n = fn_80276644(o98);
    if (f20 & 8) {
        n = uB4;
    }
    unsigned long* src = lbl_8054E178->p45C;
    unsigned long size = n << 2;
    void* tmp;
    lbl_8054E178->mgr8E0->LockStorage(size, lbl_8054E178->frame428, vb, &tmp, false);
    if (src != 0) {
        if ((f20 & 8) == 0) {
            MEM_M_clearmemDC(tmp, size);
            memcpy(tmp, src, size);
        } else {
            unsigned long* q = (unsigned long*)tmp - 1;
            for (unsigned long i = 0; i < n; i++) {
                unsigned short idx = ((unsigned short*)pA4)[i];
                q++;
                *q = src[idx];
            }
        }
    } else {
        memset_generic(tmp, -1, size);
    }
    fn_8024EEC0(lbl_8054E178->mgr8E0, vb);
}

// Not written in packet D0295 (missing): fn_8024E178 Render, fn_8024E398 b_SetStaticGeometry,
// fn_8024E574 b_SetDynamicGeometry, fn_80250684 po_GetColorVertexBuffer, fn_80250C3C CleanGeometricData,
// fn_8024F7B8 ComputeVertexBuffers.
