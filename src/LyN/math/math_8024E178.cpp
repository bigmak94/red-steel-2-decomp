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
struct K3D_VisualInstance {                                 // fields read by Render, b_SetStaticGeometry, fn_8024E574
    char p0[0x10];
    unsigned long u10;                                      // +0x10 flags (bit 30: re-init)
    char p14[0x28 - 0x14];
    char p28[0xBC - 0x28];                                  // +0x28 world matrix (passed to SetWorldMatrix)
    unsigned long uBC;
    void* pC0;                                              // template table (K3D_S+0x454)
    unsigned long uC4;
    char pC8[0xCC - 0xC8];
    unsigned char bCC;
    char pCD[0x104 - 0xCD];
    long i104;                                              // +0x104 signed index (-2 = use vi)
    long i108;
    char p10C[0x148 - 0x10C];
    K3D_VertexFormat* fmt148;
    void* p14C;                                             // +0x14C vertex buffers
    void* p150;
    void* p154;
    char p158[0x15C - 0x158];
    void* p15C;
    void* p160;
    void* p164;
    char p168[0x16C - 0x168];
    void* p16C;                                             // color entry of an instance-owned buffer
};
class K3D_geoNode;
class K3D_VertexBufferManager_WII {
public:
    void DestroyStatic(K3D_VertexBuffer* vb);
    void LockStorage(unsigned long size, unsigned long frame, K3D_VertexBuffer* vb, void** out, bool b);
    K3D_VertexBuffer* CreateStatic(unsigned long size, unsigned long flags);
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
    virtual int vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual int vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual unsigned long GetFormatBits();
    char p4[4];
    K3D_geoNode* next8;                                     // +0x08
    void* owner;                                            // +0x0C
};
// Color buffer entry (0x14 bytes): the vertex buffer at +0x10.
struct K3D_colEntry_ { char p0[8]; unsigned long mode8; unsigned long* tbl; K3D_VertexBuffer* vb10; };   // 0x14 bytes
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
    char p8[0xF8 - 0x8];
    K3D_VertexFormat* fmtF8;                                // +0xF8
};
enum GOM_Type { GOM_Type_0 = 0 };
class GOM_skin { public: unsigned char ApplyLOD(); };
// GOM objects have virtual slots up to 9 (0x2C, returns a flag) in the engine; declared only for the calls.
class GOM_vt { public: virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual int vf9(); };
class K3D { public: void LIG_InitColors(unsigned long n); };

// Element of the geometry list at +0x60 (0x18 bytes): id at +4.
struct K3D_geoElem_ {
    char p0[4];
    unsigned short id;                                      // +0x04
    char p6[2];
    void* p8;                                               // +0x08 buffers freed by CleanGeometricData
    void* pC;                                               // +0x0C
    void* p10;                                              // +0x10
    char p14[4];
};

// Template table (K3D_S+0x454): two word arrays at +0x10 (count at +0x14).
struct K3D_tplTbl_ { char p0[0x10]; unsigned long* a10; unsigned long n14; };
struct K3DObj104_ { char p0[0x18]; unsigned long f18; };
// Draw list (K3D_S+0x410): count at +4, 0x10-byte elements at +8 (word 0 = material id in its low 16 bits).
struct K3D_drawElem_ { unsigned long w0; char p4[0xC]; };
struct K3D_drawList_ { char p0[4]; unsigned long count4; K3D_drawElem_* elems8; };
struct K3D_S_ {
    char p0[0xEC];
    void* pEC;                                              // +0xEC
    char pF0[0x104 - 0xF0];
    K3DObj104_* o104;                                       // +0x104
    char p108[0x410 - 0x108];
    K3D_drawList_* dl410;                                   // +0x410
    char p414[0x418 - 0x414];
    unsigned long f418;
    unsigned long f41C;                                     // +0x41C state flags (bit 2 selects 3-byte stride)
    char p420[0x428 - 0x420];
    unsigned long frame428;                                 // +0x428
    unsigned long u42C;                                     // +0x42C
    K3D_VisualInstance* vi430;                              // +0x430
    unsigned long u434;                                     // +0x434
    unsigned long u438;                                     // +0x438
    unsigned long u43C;                                     // +0x43C
    void* p440;                                             // +0x440 address of vi+0x28
    unsigned char* p444;                                    // +0x444
    unsigned char* p448;                                    // +0x448
    unsigned long u44C;                                     // +0x44C
    char p450[0x454 - 0x450];
    K3D_tplTbl_* t454;                                      // +0x454
    char p458[0x45C - 0x458];
    unsigned long* p45C;                                    // +0x45C 32-bit lookup table
    unsigned long u460;                                     // +0x460
    unsigned long u464;                                     // +0x464
    char p468[0x8A0 - 0x468];
    unsigned long u8A0;                                     // +0x8A0
    unsigned long u8A4;                                     // +0x8A4
    unsigned long u8A8;                                     // +0x8A8
    unsigned long u8AC;                                     // +0x8AC
    char p8B0[0x8E0 - 0x8B0];
    K3D_VertexBufferManager_WII* mgr8E0;                    // +0x8E0
    char p8E4[0xD2C - 0x8E4];
    unsigned long uD2C;                                     // +0xD2C
    char pD30[0x19E58 - 0xD30];
    K3D_VertexFormatManager* vfm19E58;                      // +0x19E58
    K3D_VertexFormat* fmt19E5C;                             // +0x19E5C
    char p19E60[0x19E70 - 0x19E60];
    unsigned long f19E70;                                   // +0x19E70 flag (CleanGeometricData, fn_8024F45C)
};
extern K3D_S_* lbl_8054E178;

// Template lookup (returns the material list of a template entry).
extern "C" void* fn_8022AAD8(void* t454, unsigned long i, unsigned long id, K3D_VisualInstance* vi);

// The K3D_S object (lbl_8054E178): vtable slot 51 (0xD4) submits the static geometry.
class MTH_tt_TrMatrix;
class K3D_S {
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
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void SubmitStatic(K3D_VertexFormat* fmt, void* o98, void** bufs, unsigned long count);
    void SetWorldMatrix(const MTH_tt_TrMatrix* m);
};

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
    virtual unsigned long vf6();
    char p0[0x08];
    unsigned long f0C;                                      // +0x0C vertex format bits (UpdateVertexFormat)
    unsigned long f10;                                      // +0x10
    char p14[0x20 - 0x14];
    unsigned long f20;                                      // +0x20 flags, bit 16 read by b_AreGlobalNormalsAllowed, bit 6 cleared by RemoveVertexBuffers
    unsigned long u24;                                      // +0x24
    void* p28;                                              // +0x28 buffer (freed by CleanGeometricData)
    char p2C[0x30 - 0x2C];
    unsigned long u30;                                      // +0x30
    void* p34;                                              // +0x34 buffer
    char p38[0x3C - 0x38];
    unsigned long n3c;                                      // +0x3C
    void* p40;                                              // +0x40 (a, b) index pairs

    unsigned long n44;                                      // +0x44 color buffer entries
    K3D_colEntry_* col48;                                   // +0x48 color buffer table (0x14 per entry)
    unsigned long u4C;                                      // +0x4C
    void* p50;                                              // +0x50 buffer
    unsigned long u54;                                      // +0x54
    void* p58;                                              // +0x58 buffer
    unsigned long n5C;                                      // +0x5C element count
    K3D_geoElem_* elems;                                    // +0x60
    K3D_geoNode* list64;                                    // +0x64 node list (next at +8)
    void* p68;                                              // +0x68
    char p6C[0x84 - 0x6C];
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
    unsigned long uB8;                                      // +0xB8
    void Render(K3D_VisualInstance* vi);
    bool b_SetStaticGeometry(K3D_VisualInstance* vi, K3D_VertexFormat* fmt, unsigned char& out);
    void ApplyGeometryModifiers(unsigned long bits);
    void UnApplyGeometryModifiers(unsigned long bits);
    K3D_VertexBuffer* po_GetColorVertexBuffer(unsigned long idx, K3D_VisualInstance* vi);
    void CleanGeometricData();
    GOM* po_GetGOM(GOM_Type type, unsigned long idx);
    void InitRLI(unsigned long n);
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

extern "C" unsigned long fn_802765CC(void* o);
extern "C" unsigned long fn_80276608(void* o);
extern "C" unsigned long fn_80276644(void* o);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void MEM_M_clearmemDC(void* p, unsigned long n);
extern "C" void fn_8024EEC0(void* self, void* src);

// ---- 0x8024E178: K3D_geometric::Render(K3D_VisualInstance*)
extern "C" bool fn_8024E574(K3D_geometric* self, K3D_VisualInstance* vi, K3D_VertexFormat* fmt, unsigned char* out);
// NONMATCHING: 99.1% register allocation of the state stores
void K3D_geometric::Render(K3D_VisualInstance* vi) {
    K3D_VertexFormat* spC;
    unsigned char sp8;
    uB8 = lbl_8054E178->uD2C;
    lbl_8054E178->vi430 = vi;
    lbl_8054E178->frame428 = (lbl_8054E178->vi430 != 0) ? lbl_8054E178->vi430->bCC : 0;
    lbl_8054E178->t454 = (K3D_tplTbl_*)vi->pC0;
    lbl_8054E178->u42C = vi->uBC;
    lbl_8054E178->p440 = (char*)vi + 0x28;
    lbl_8054E178->f418 = vi->uC4;
    ((K3D_renderer*)lbl_8054E178->o104)->vf8();
    ((K3D_S*)lbl_8054E178)->SetWorldMatrix((const MTH_tt_TrMatrix*)((char*)vi + 0x28));
    if (fmt9C == 0) {
        vf6();
    }
    if (vi->fmt148 == 0) {
        vi = 0;
    }
    lbl_8054E178->f41C &= 0xF3F9F7E3UL;
    spC = (vi != 0) ? vi->fmt148 : fmt9C;
    if (f10 != (f10 & spC->flags0)) {
        lbl_8054E178->vfm19E58->SetVertexFormat(&spC, spC->flags0 | f10);
        if (vi != 0) {
            vi->fmt148 = spC;
        } else {
            fmt9C = spC;
        }
    }
    lbl_8054E178->fmt19E5C = spC;
    unsigned long ok;
    if ((spC->flags0 & 0x2FF00000UL) != 0) {
        ok = fn_8024E574(this, vi, spC, &sp8);
    } else {
        ok = b_SetStaticGeometry(vi, spC, sp8);
    }
    if (ok) {
        ((K3D_renderer*)lbl_8054E178->o104)->vf9();
        DrawElements(vi, (K3D_material*)lbl_8054E178->t454, (K3D_renderer*)lbl_8054E178->o104);
        ((K3D_renderer*)lbl_8054E178->o104)->vf10();
    }
    if (sp8 != 0) {
        UnApplyGeometryModifiers(sp8 == 2);
    }
    lbl_8054E178->vi430 = 0;
}

// ---- 0x8024E398: K3D_geometric::b_SetStaticGeometry(K3D_VisualInstance*, K3D_VertexFormat*, unsigned char&)
// NONMATCHING: 99.9% stack frame is 0x30 bytes (target 0x50); the code matches
bool K3D_geometric::b_SetStaticGeometry(K3D_VisualInstance* vi, K3D_VertexFormat* fmt, unsigned char& out) {
    lbl_8054E178->u434 = u24;
    lbl_8054E178->p444 = (unsigned char*)p28;
    lbl_8054E178->u438 = u30;
    lbl_8054E178->p448 = (unsigned char*)p34;
    lbl_8054E178->u43C = n3c;
    lbl_8054E178->u44C = (unsigned long)p40;
    lbl_8054E178->p45C = 0;
    lbl_8054E178->u460 = 0;
    lbl_8054E178->u464 = 0;
    unsigned long flags = fmt->flags0;
    ApplyGeometryModifiers(1);
    out = 2;
    unsigned long cnt = 1;
    void* bufs[3];
    bufs[0] = vb94;
    lbl_8054E178->dl410 = (K3D_drawList_*)o98;
    if ((flags & 0x1000) != 0) {
        long idx = vi->i104;
        void* c;
        if (idx >= 0) {
            c = po_GetColorVertexBuffer(idx, 0);
            if (c == 0) {
                c = lbl_8054E178->pEC;
            }
        } else if (idx == -2) {
            c = po_GetColorVertexBuffer(-2, vi);
            if (c == 0) {
                c = lbl_8054E178->pEC;
            }
        } else {
            c = lbl_8054E178->pEC;
        }
        cnt = 2;
        bufs[1] = c;
    }
    if ((flags & 0x2000) != 0) {
        long idx = vi->i108;
        void* c;
        if (idx >= 0) {
            c = po_GetColorVertexBuffer(idx, 0);
            if (c == 0) {
                c = lbl_8054E178->pEC;
            }
        } else if (idx == -2) {
            c = po_GetColorVertexBuffer(-2, vi);
            if (c == 0) {
                c = lbl_8054E178->pEC;
            }
        } else {
            c = lbl_8054E178->pEC;
        }
        bufs[cnt] = c;
        cnt++;
    }
    ((K3D_S*)lbl_8054E178)->SubmitStatic(fmt, o98, bufs, cnt);
    return true;
}

// ---- 0x8024E574: K3D_geometric::b_SetDynamicGeometry(K3D_VisualInstance*, K3D_VertexFormat*, unsigned char&)
// Logic follows the asm block by block; the byte-level scheduling is not matched yet.
extern "C" void* fn_80276FD4(void* mgr);
extern "C" void fn_802925D0(void* g);
extern unsigned long lbl_8054FED8;
extern unsigned long lbl_8054FEDC;
// NONMATCHING: 80.5% logic follows the asm block by block; register allocation and block order differ
extern "C" bool fn_8024E574(K3D_geometric* self, K3D_VisualInstance* vi, K3D_VertexFormat* fmt, unsigned char* out) {
    K3D_S_* s = lbl_8054E178;
    K3D_VertexFormat* spC;
    K3D_VertexFormat* sp8;
    void* arr[8];
    s->frame428 = vi->bCC;
    unsigned long inv = 0;                                  // bits of the buffers that are not valid this frame
    unsigned long lck = 0;                                  // bits of the buffers locked this frame
    GOM* g = self->po_GetGOM(GOM_Type_0, 0);
    if (g != 0) {
        unsigned char lod = ((GOM_skin*)g)->ApplyLOD();
        unsigned long bits = self->vf6() | (fmt->flags0 & 0x3000);
        s->vfm19E58->SetVertexFormat(&g->fmtF8, bits);
        fmt = g->fmtF8;
        if ((bits & 0x20000000UL) != 0) {
            s->frame428 |= ((unsigned long)(unsigned char)(lod + 1)) << 8;
            if ((g->flags & 0x10000) != 0) {
                s->f41C |= 0x08000000UL;
            }
        }
    }
    unsigned long fl = fmt->flags0;
    K3D_VertexBufferManager_Base* base = (K3D_VertexBufferManager_Base*)s->mgr8E0;
    if ((fl & 0x100000) != 0 && !base->bAreFrameAndLODValid((K3D_VertexBuffer*)vi->p14C, s->frame428)) {
        inv |= 0x100000;
    }
    if ((fl & 0x200000) != 0 && !base->bAreFrameAndLODValid((K3D_VertexBuffer*)vi->p150, s->frame428)) {
        inv |= 0x200000;
    }
    if ((fl & 0x800000) != 0 && !base->bAreFrameAndLODValid((K3D_VertexBuffer*)vi->p154, s->frame428)) {
        inv |= 0x800000;
    }
    if ((fl & 0x20000000) != 0 && !base->bAreFrameAndLODValid((K3D_VertexBuffer*)vi->p15C, s->frame428)) {
        inv |= 0x20000000;
    }
    s->f41C &= 0xF3F9F7E3UL;
    s->u434 = self->u24;
    s->p444 = (unsigned char*)self->p28;
    s->u438 = self->u30;
    s->p448 = (unsigned char*)self->p34;
    s->u43C = self->n3c;
    s->u44C = (unsigned long)self->p40;
    if ((self->f20 & 0x800) != 0) {
        s->f41C |= 0x04000000UL;
    }
    s->u8A0 = s->u8A8;
    s->u8A4 = s->u8AC;
    if (inv == 0 && g != 0 && ((GOM_vt*)g)->vf9() != 0) {
        fn_802925D0(g);
    }
    unsigned long cnt;
    if (inv != 0) {
        *out = 1;
        s->u42C = (unsigned long)self;
        s->p45C = 0;
        s->u460 = 0;
        s->u464 = 0;
        unsigned long idx = 0;
        unsigned long m24 = lbl_8054FED8;
        unsigned long m25 = lbl_8054FEDC;
        K3D_geoNode* node = self->list64;
        if ((fl & 0x300000) != 0) {
            while (node != 0) {
                if (node->vf9() != 0) {
                    unsigned long t = node->GetFormatBits();
                    if ((fl & 0x100000) != 0 && (t & 0x100000) != 0) {
                        m24 = idx;
                    }
                    if ((fl & 0x200000) != 0 && (t & 0x200000) != 0) {
                        m25 = idx;
                    }
                }
                node = node->next8;
                idx++;
            }
        }
        spC = 0;
        sp8 = 0;
        unsigned long c1 = (unsigned long)fn_802765CC(self->o98);
        unsigned long c2 = (unsigned long)fn_80276608(self->o98);
        if (m24 != 0xFFFFFFFFUL) {
            lck |= 0x100000;
            if (vi->p14C == 0) {
                vi->p14C = fn_80276FD4(s->mgr8E0);
            }
            s->mgr8E0->LockStorage(c1 * 12, s->frame428, (K3D_VertexBuffer*)vi->p14C, (void**)&spC, 0);
        }
        if (m25 != 0xFFFFFFFFUL) {
            lck |= 0x200000;
            if (vi->p150 == 0) {
                vi->p150 = fn_80276FD4(s->mgr8E0);
            }
            s->mgr8E0->LockStorage(c2 * 12, s->frame428, (K3D_VertexBuffer*)vi->p150, (void**)&sp8, 0);
        }
        idx = 0;
        s->f41C |= 0x01800000UL;
        node = self->list64;
        while (node != 0) {
            node->owner = self;
            if (node->vf9() != 0) {
                if (m24 == idx) {
                    s->f41C &= 0xFF7FFFFFUL;
                    s->u8A4 = (unsigned long)spC;
                }
                if (m25 == idx) {
                    s->f41C &= 0xFEFFFFFFUL;
                    s->u8A0 = (unsigned long)sp8;
                }
                node->vf10();
            }
            node = node->next8;
            idx++;
        }
        if ((s->f41C & 0x01800000UL) != 0x01800000UL) {
            if ((s->f41C & 0x800000UL) == 0) {
                MEM_M_clearmemDC(spC, c1 * 12);
                memcpy(spC, s->p444, c1 * 12);
            }
            if ((s->f41C & 0x01000000UL) == 0) {
                MEM_M_clearmemDC(sp8, c1 * 12);
                memcpy(sp8, s->p448, c2 * 12);
            }
        }
        if (m24 != 0xFFFFFFFFUL) {
            fn_8024EEC0(s->mgr8E0, vi->p14C);
        }
        if (m25 != 0xFFFFFFFFUL) {
            fn_8024EEC0(s->mgr8E0, vi->p150);
            K3D_VertexBuffer* vb = (K3D_VertexBuffer*)vi->p150;
            if ((s->f41C & 0x04000000UL) != 0) {
                vb->f24 = (unsigned char)(vb->f24 | 2);
            } else {
                vb->f24 = (unsigned char)(vb->f24 & 0xFD);
            }
        }
        if ((inv & 0x800000) != 0) {
            if ((vi->u10 & 0x40000000UL) != 0) {
                self->InitRLI(0);
            }
            ((K3D*)lbl_8054E178)->LIG_InitColors(self->n3c);
        }
    } else {
        *out = 0;
    }
    // buffer array for the submit: own vertex buffer, then the color buffers
    arr[0] = self->vb94;
    cnt = 1;
    s->dl410 = (K3D_drawList_*)self->o98;
    if ((fl & 0x1000) != 0) {
        void* c = 0;
        if (vi->i104 >= 0) {
            c = self->po_GetColorVertexBuffer((unsigned long)vi->i104, 0);
        }
        if (c == 0) {
            c = s->pEC;
        }
        cnt = 2;
        arr[1] = c;
    }
    if ((fl & 0x2000) != 0) {
        void* c = 0;
        if (vi->i108 >= 0) {
            c = self->po_GetColorVertexBuffer((unsigned long)vi->i108, 0);
        }
        if (c == 0) {
            c = s->pEC;
        }
        arr[cnt] = c;
        cnt++;
    }
    if (inv != 0) {
        if ((fl & 0x100000) != 0) {
            if ((lck & 0x100000) == 0) {
                if (vi->p14C == 0) {
                    vi->p14C = fn_80276FD4(s->mgr8E0);
                }
                self->GetDynamicPointVertexBuffer((K3D_VertexBuffer*)vi->p14C, vi);
            }
            arr[cnt++] = vi->p14C;
        }
        if ((fl & 0x200000) != 0) {
            if ((lck & 0x200000) == 0) {
                if (vi->p150 == 0) {
                    vi->p150 = fn_80276FD4(s->mgr8E0);
                }
                self->GetDynamicNormalVertexBuffer((K3D_VertexBuffer*)vi->p150, vi);
            }
            arr[cnt++] = vi->p150;
        }
        if ((fl & 0x800000) != 0) {
            if (vi->p154 == 0) {
                vi->p154 = fn_80276FD4(s->mgr8E0);
            }
            self->GetDynamicColor1VertexBuffer((K3D_VertexBuffer*)vi->p154, vi);
            arr[cnt++] = vi->p154;
        }
        if ((fl & 0x20000000) != 0) {
            arr[cnt++] = vi->p15C;
            arr[cnt++] = vi->p160;
            arr[cnt++] = vi->p164;
        }
    } else {
        if ((fl & 0x100000) != 0) {
            arr[cnt++] = vi->p14C;
        }
        if ((fl & 0x200000) != 0) {
            arr[cnt++] = vi->p150;
        }
        if ((fl & 0x800000) != 0) {
            arr[cnt++] = vi->p154;
        }
        if ((fl & 0x20000000) != 0) {
            arr[cnt++] = vi->p15C;
            arr[cnt++] = vi->p160;
            arr[cnt++] = vi->p164;
        }
    }
    ((K3D_S*)lbl_8054E178)->SubmitStatic(fmt, self->o98, arr, cnt);
    return 1;
}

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

// NONMATCHING: 93.7% register allocation of the CopyIB argument setup
extern "C" void fn_8024F45C(GeoF_* g, K3D_IndexBufferSet* ibs, unsigned long* cnt) {
    unsigned long n31, kind;
    GeoHdr2_* hdr;
    hdr = *g->aux98->pp;
    n31 = hdr->n8;
    kind = (n31 < 0x100) ? 1 : 2;
    if (*(unsigned long*)((char*)lbl_8054E178 + 0x19E70) == 0 || g->n3c == 0) {
        return;
    }
    {
        unsigned long n28 = hdr->n0;
        void* t = fn_80007368(lbl_804A807C);
        unsigned short* remap = (unsigned short*)fn_800400DC(lbl_804A807C, n28 * 2, *(void**)((char*)t + 0x24));
        unsigned long nn, i, m;
        for (i = 0; i < n28; i++) {
            m = 0;
            nn = g->n3c;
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
        n28 = g->n3c;
        unsigned short* src = hdr->src14;
        unsigned long size = u32_GetIBSizeWithoutDegenerateTriangles(ibs, n31);
        ibs->AllocIndexData(*cnt, size, kind, 0x18, 0);
        CopyIBDataWithoutDegenerate(ibs, *cnt, ibs->fmts[*cnt]->data14, src, remap, n31);
        ibs->fmts[*cnt]->count0 = n28;
        (*cnt)++;
    }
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
void K3D_CompressNormalWii(MTH_tt_Vector3i8& o, const MTH_tt_Vector3& v) {
    float t[4];
    register float k = lbl_8054FDA8;
    register float* tp = t;
    register const float* srcp = (const float*)&v;
    register float b, a;
    asm {
        psq_l a, 0(srcp), 0, 0
        psq_l b, 8(srcp), 1, 0
        ps_muls0 a, a, k
        ps_muls0 k, b, k
        psq_st a, 0(tp), 0, 0
        psq_st k, 8(tp), 1, 0
    }
    o.x = (unsigned char)t[0];
    o.y = (unsigned char)t[1];
    o.z = (unsigned char)t[2];
}

// ---- 0x8024F70C: K3D_CompressUVWii(MTH_tt_Vector2i16&, const MTH_tt_Vector2&): uv * 1024 as shorts
extern float lbl_8054F470;                                  // 1024.0f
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
    o.x = (short)t[0];
    o.y = (short)t[1];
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

// ---- 0x80250684: K3D_geometric::po_GetColorVertexBuffer(unsigned long, K3D_VisualInstance*)
extern "C" void fn_80245AD0(void* mgr, void* vb, void** out, long b);
extern "C" void fn_80245BF4(void* mgr, void* vb, long b);
struct VBRaw_ {                                             // 0x34-byte buffer built by the color path
    unsigned long w[9];                                     // +0x00..+0x20
    unsigned char b24;                                      // +0x24
    char p25[3];
    unsigned long w28[3];                                   // +0x28..+0x30
};
// NONMATCHING: 83.4% the search loop and the 0xFF000000 fill are laid out differently
K3D_VertexBuffer* K3D_geometric::po_GetColorVertexBuffer(unsigned long idx, K3D_VisualInstance* vi) {
    if (idx >= n44 && (idx + 0x10000UL) != 0xFFFEUL) {
        return 0;
    }
    if ((idx + 0x10000UL) == 0xFFFEUL && vi->p16C == 0) {
        return 0;
    }
    if (o98 == 0) {
        return 0;
    }
    K3D_colEntry_* e;
    if ((idx + 0x10000UL) == 0xFFFEUL) {
        e = (K3D_colEntry_*)vi->p16C;
    } else {
        e = (K3D_colEntry_*)((char*)col48 + idx * 0x14);
    }
    if (e->tbl == 0) {
        return 0;
    }
    if (e->vb10 == 0) {
        fn_80276644(o98);
        if ((f20 & 8) != 0) {
            unsigned long n = uB4;
            e->vb10 = lbl_8054E178->mgr8E0->CreateStatic(n * 4, 0);
            unsigned long* sp8;
            fn_80245AD0(lbl_8054E178->mgr8E0, e->vb10, (void**)&sp8, 0);
            unsigned long i;
            for (i = 0; i < n; i++) {
                unsigned short a0i = ((unsigned short*)pA0)[i];
                if (e->mode8 == 0) {
                    sp8++;
                    *sp8 = e->tbl[a0i];
                } else {
                    unsigned long cnt = n3c;
                    unsigned long m = 0;
                    K3D_IBRec_* rec = (K3D_IBRec_*)p40;
                    for (unsigned long j = 0; j < cnt; j++) {
                        if (rec[j].a == a0i && rec[j].b == ((unsigned short*)pA8)[i]) {
                            break;
                        }
                        m++;
                    }
                    sp8++;
                    if (m < cnt) {
                        *sp8 = e->tbl[m];
                    } else {
                        *sp8 = 0xFF000000UL;
                    }
                }
            }
            fn_80245BF4(lbl_8054E178->mgr8E0, e->vb10, 0);
        } else {
            VBRaw_* buf = (VBRaw_*)fn_800400DC(lbl_804A807C, 0x34, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
            if (buf != 0) {
                buf->w[0] = 0;
                buf->w[1] = 0;
                buf->w[2] = 0;
                buf->w[3] = 0;
                buf->w[4] = 0;
                buf->w[5] = 0;
                buf->w[6] = 0;
                buf->w[7] = 0;
                buf->w[8] = 0;
                buf->b24 = 0;
                buf->w28[0] = 0;
                buf->w28[1] = 0;
                buf->w28[2] = 0;
            }
            e->vb10 = (K3D_VertexBuffer*)buf;
            ((VBRaw_*)e->vb10)->w[7] = 0x40000000;
            ((VBRaw_*)e->vb10)->w28[0] = (unsigned long)e->tbl;
            ((VBRaw_*)e->vb10)->w[5] = 0;
        }
    }
    return e->vb10;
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

// ---- 0x80250C3C: K3D_geometric::CleanGeometricData(): free the buffers that the current format no longer needs
// NONMATCHING: 99.2% loop layout of the node walk
void K3D_geometric::CleanGeometricData() {
    unsigned long mask = 0;
    if ((f20 & 0x40) != 0) {
        return;
    }
    mask |= 1;
    if ((f20 & 2) != 0) {
        mask |= 0x40;
    }
    K3D_geoNode* n = list64;
    if (n != 0) do {
        switch (n->vf4()) {
        case 0:
        case 11:
            mask |= 0x20;
            break;
        case 2:
            if (!b_AreGlobalNormalsAllowed4Skin()) {
                mask |= 0x22;
            }
            break;
        case 9:
            mask |= 0x2;
            break;
        case 4:
            mask |= 0x60;
            break;
        }
        n = n->next8;
    } while (n != 0);
    if (p68 != 0) {
        mask |= 0x40;
    }
    if ((f20 & 0x10) != 0) {
        mask |= 0xC1;
    }
    if ((f20 & 0x20) != 0) {
        mask |= 0x43;
    }
    if (lbl_8054E178->f19E70 != 0) {
        mask |= 0x20;
    }
    if ((f20 & 0x80) == 0) {
        if (p28 != 0 && (mask & 1) == 0) {
            fn_800403C4(lbl_804A807C, p28);
            p28 = 0;
        }
        if (p34 != 0 && (mask & 2) == 0) {
            fn_800403C4(lbl_804A807C, p34);
            p34 = 0;
        }
        if (p50 != 0 && (mask & 4) == 0) {
            fn_800403C4(lbl_804A807C, p50);
            p50 = 0;
        }
        if (p58 != 0 && (mask & 8) == 0) {
            fn_800403C4(lbl_804A807C, p58);
            p58 = 0;
        }
    }
    if (p40 != 0 && (mask & 0x20) == 0) {
        fn_800403C4(lbl_804A807C, p40);
        p40 = 0;
        n3c = 0;
    }
    K3D_geoElem_* el = elems;
    if (el != 0) {
        if ((mask & 0x40) == 0) {
            for (unsigned long i = 0; i < n5C; i++) {
                if (el[i].p8 != 0) {
                    fn_800403C4(lbl_804A807C, el[i].p8);
                    el[i].p8 = 0;
                }
            }
        }
        if ((mask & 0x80) == 0) {
            for (unsigned long i = 0; i < n5C; i++) {
                if (el[i].pC != 0) {
                    fn_800403C4(lbl_804A807C, el[i].pC);
                    el[i].pC = 0;
                }
            }
        }
        if ((mask & 0x100) == 0) {
            for (unsigned long i = 0; i < n5C; i++) {
                if (el[i].p10 != 0) {
                    fn_800403C4(lbl_804A807C, el[i].p10);
                    el[i].p10 = 0;
                }
            }
        }
    }
    f20 |= 0x40;
}

// Not written yet: fn_8024F7B8 ComputeVertexBuffers(BIG_S*) (3252 bytes, index-set construction through unnamed
// vtable slots and a local param struct); it belongs between b_AreGlobalNormalsAllowed (8024F754) and
// RemoveVertexBuffers (8025046C).
