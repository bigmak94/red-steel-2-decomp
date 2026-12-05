// Bink texture set-up and swizzle helpers, 0x80273754-0x80274DBC (part of the render TU).
// Bink player texture block (self): +0x00 count, +0x04/+0x08/+0x0c/+0x10 plane sizes, +0x18/+0x24/+0x3c plane gates,
// +0x178 allocation, +0x17c slot size, +0x180..+0x18c swizzle outputs, +0x190/+0x1b0 swizzle texobjs, +0x1d8 lock flag.
// Per entry i: record at +0x30*i (+0x18 flag, +0x1c ptr, +0x20 w, ...), GXTexObj x4 at +0x80*i + {0x78, 0x98, 0xb8, 0xd8}.
#include "LyN/lyn.h"

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct _GXTexObj;

class AFX_S_Buffers {
public:
    void FB_Unlock();
    unsigned char* FB_pu8_Lock(unsigned long size);
};

extern void* lbl_8054E178;               // render root; +0x1AFA8 = AFX_S_Buffers object
extern float lbl_8054F060;               // 0.0f

extern "C" void radfree(void* p);
extern "C" void* radmalloc(unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void DCFlushRange(void* p, unsigned long n);
extern "C" void GXInitTexObj(void* obj, void* image, unsigned short w, unsigned short h, int fmt, int s, int t, int mip);
extern "C" void GXInitTexObjLOD(void* obj, int a, int b, int c, int d, int e, float f1, float f2, float f3);
extern "C" void Free_Bink_textures(void* list);

// Frees the Bink texture block: the lock-owned buffer (flag +0x1d8) or the radmalloc block (+0x178).
extern "C" void Free_Bink_textures(void* list) {
    char* self = (char*)list;
    if (FLD(void*, self, 0x178) != 0) {
        if (FLD(unsigned long, self, 0x1d8) != 0) {
            AFX_S_Buffers* afx = *(AFX_S_Buffers**)((char*)lbl_8054E178 + 0x1AFA8);
            afx->FB_Unlock();
            FLD(unsigned long, self, 0x1d8) = 0;
        } else {
            radfree(FLD(void*, self, 0x178));
        }
        FLD(void*, self, 0x178) = 0;
    }
}

// Smallest power of two >= (w / 8) rounded up to a multiple of 4 (0 stays 0).
unsigned int swizz_div(unsigned int w) {
    register unsigned int x = ((w >> 3) + 3) & ~3u;
    if ((x & (x - 1)) == 0) return x;
    register unsigned int n;
    asm {
        cntlzw n, x
    }
    return 1u << (32 - n);
}

// NONMATCHING: 88% register allocation differs (frame and loop bodies follow the asm)
// Builds the swizzled 4-bit-pair index table and copies it into the 32-byte texel blocks at buf; returns the size.
unsigned int make_swizzler(void* buf, _GXTexObj* obj, unsigned int* out1, unsigned int* out2, unsigned int width) {
    unsigned char tbl[0x810];
    unsigned int w = swizz_div(width);
    *out1 = w;
    *out2 = 4;
    unsigned int size = ((w * 8) + 0x7F) & ~0x7Fu;
    unsigned int n = width >> 3;
    unsigned int r9 = 0, r10 = 0;
    for (unsigned int r7 = 0; r7 < 4; r7++) {
        for (unsigned int r8 = 0; r8 < n; r8++) {
            unsigned char b0 = (unsigned char)((r10 - r8) + 0x80);
            unsigned char b1 = (unsigned char)((r9 - r7) + 0x80);
            unsigned char* p = tbl + ((r8 + r7 * w) * 2);
            p[0] = b0;
            p[1] = b1;
            r9 += 1;
            if (r9 == 4) {
                r9 = 0;
                r10 += 1;
            }
        }
    }
    unsigned int r12 = w * 2;
    unsigned int r11 = r12 >> 3;
    unsigned int dst = 0;
    unsigned int blk = 0;
    for (unsigned int k = 0; k < r11; k++) {
        unsigned char* src = tbl + blk;
        for (unsigned int row = 0; row < 4; row++) {
            unsigned long* s = (unsigned long*)(src + row * r12);
            unsigned long* d = (unsigned long*)((char*)buf + dst + row * 8);
            d[0] = s[0];
            d[1] = s[1];
        }
        dst += 0x20;
        blk += 8;
    }
    DCFlushRange(buf, size);
    GXInitTexObj(obj, buf, (unsigned short)width, 4, 3, 1, 1, 0);
    GXInitTexObjLOD(obj, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    return size;
}

extern "C" void fn_802739A8(void* p) {
    memset(p, 0, 0x1dc);
}

// NONMATCHING: 78% register allocation and statement order differ; logic follows the asm
// Allocates and sets up the Bink texture block: per entry four planes (GXTexObj each) in one buffer,
// then two swizzle tables appended after the planes. Returns 1 on success, 0 on failure.
extern "C" long Create_Bink_textures(void* selfp, long flag) {
    char* self = (char*)selfp;
    unsigned long g23 = FLD(unsigned long, self, 0x18) ? FLD(unsigned long, self, 0x04) : 0;
    unsigned long g24 = FLD(unsigned long, self, 0x3c) ? FLD(unsigned long, self, 0x04) : 0;
    unsigned long g31 = FLD(unsigned long, self, 0x24) ? FLD(unsigned long, self, 0x0c) : 0;
    unsigned long w = FLD(unsigned long, self, 0x08);
    unsigned long a1 = (g23 * w + 0x7F) & ~0x7Fu;
    unsigned long c = (g31 * FLD(unsigned long, self, 0x10) + 0x7F) & ~0x7Fu;
    unsigned long r20 = swizz_div(FLD(unsigned int, self, 0x0c)) << 3;
    unsigned long r3v = swizz_div(FLD(unsigned int, self, 0x04)) << 3;
    unsigned long a2 = (g24 * w + 0x7F) & ~0x7Fu;
    unsigned long r23 = g23 | g24;
    if (r23 > 0x400) return 0;
    unsigned long r3s = (r20 + 0x7F) & ~0x7Fu;
    unsigned long r5s = (r3v + 0x7F) & ~0x7Fu;
    unsigned long extra = r5s + r3s;
    unsigned long a12 = a1 + a2;
    unsigned long slot = a12 + 2 * c;
    unsigned long c25 = c + a12;
    unsigned long n = FLD(unsigned long, self, 0x00);
    unsigned long total = extra + n * slot + 0x7F;
    void* buf;
    if (flag != 0) {
        AFX_S_Buffers* afx = *(AFX_S_Buffers**)((char*)lbl_8054E178 + 0x1AFA8);
        buf = afx->FB_pu8_Lock(total);
        if (buf != 0) {
            FLD(unsigned long, self, 0x1d8) = 1;
        } else {
            buf = radmalloc(total);
        }
    } else {
        buf = radmalloc(total);
    }
    if (buf == 0) {
        Free_Bink_textures(self);
        return 0;
    }
    FLD(void*, self, 0x178) = buf;
    char* base = (char*)(((unsigned long)buf + 0x7F) & ~0x7Fu);
    long r26 = 0;
    long r21 = 0;
    long r20o = 0;
    for (; r26 < (long)FLD(unsigned long, self, 0x00); r26++) {
        char* rec = self + r20o;
        if (FLD(unsigned long, rec, 0x18) != 0) {
            FLD(char*, rec, 0x1c) = base;
            FLD(unsigned long, rec, 0x20) = r23;
            GXInitTexObj(self + r21 + 0x78, base, (unsigned short)r23, (unsigned short)FLD(unsigned long, self, 0x08), 1, 0, 0, 0);
            GXInitTexObjLOD(self + r21 + 0x78, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        }
        if (FLD(unsigned long, rec, 0x24) != 0) {
            FLD(char*, rec, 0x28) = base + a12;
            FLD(unsigned long, rec, 0x2c) = g31;
            GXInitTexObj(self + r21 + 0x98, base + a12, (unsigned short)g31, (unsigned short)FLD(unsigned long, self, 0x10), 1, 0, 0, 0);
            GXInitTexObjLOD(self + r21 + 0x98, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        }
        if (FLD(unsigned long, rec, 0x30) != 0) {
            FLD(char*, rec, 0x34) = base + c25;
            FLD(unsigned long, rec, 0x38) = g31;
            GXInitTexObj(self + r21 + 0xb8, base + c25, (unsigned short)g31, (unsigned short)FLD(unsigned long, self, 0x10), 1, 0, 0, 0);
            GXInitTexObjLOD(self + r21 + 0xb8, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        }
        if (FLD(unsigned long, rec, 0x3c) != 0) {
            FLD(char*, rec, 0x40) = base + a1;
            FLD(unsigned long, rec, 0x44) = r23;
            GXInitTexObj(self + r21 + 0xd8, base + a1, (unsigned short)r23, (unsigned short)FLD(unsigned long, self, 0x08), 1, 0, 0, 0);
            GXInitTexObjLOD(self + r21 + 0xd8, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        }
        base += slot;
        r21 += 0x80;
        r20o += 0x30;
    }
    FLD(unsigned long, self, 0x17c) = slot;
    unsigned long sz1 = make_swizzler(base, (_GXTexObj*)(self + 0x190), (unsigned int*)(self + 0x180), (unsigned int*)(self + 0x184), FLD(unsigned int, self, 0x04));
    make_swizzler(base + sz1, (_GXTexObj*)(self + 0x1b0), (unsigned int*)(self + 0x188), (unsigned int*)(self + 0x18c), FLD(unsigned int, self, 0x0c));
    return 1;
}

// Writes X and Y to the GX FIFO (0xCC008000).
void WGL_Position2f32(float x, float y) {
    *(volatile float*)0xCC008000 = x;
    *(volatile float*)0xCC008000 = y;
}

// Index buffer set: a vertex-format style object with a count, two pool arrays (+0x0c handles, +0x34 values) and +0x2c.
extern char lbl_804A807C[0x480];          // TOO dynpool
extern "C" void* fn_8001CBD8(void* pool, unsigned long size);
extern "C" void fn_800403C4(void* pool, void* p);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_80275D18(void* self, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_80275DD8(void* self, long flag);
extern "C" void fn_80276264(void* self);
extern "C" void fn_80276DE8(void* self, unsigned long idx, unsigned long v);
extern "C" void* fn_802774B4(void* obj, unsigned long a, unsigned long b, unsigned long c, unsigned long d);

struct K3D_VertexFormat;
struct K3D_IndexBufferElementParam { char p0[4]; unsigned short v4; };

class K3D_SortedIndexBufferSet {
public:
    virtual void vf0();                             // +0x08
    virtual void SetElementNb(unsigned long n);     // +0x0c
    K3D_SortedIndexBufferSet(unsigned long n);
    virtual ~K3D_SortedIndexBufferSet();
    void SetIBElementParam(unsigned long idx, K3D_IndexBufferElementParam& p);
    virtual void AddIndexBuffer(unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e);   // +0x14 (after the dtor slot at +0x10)
    void FillIndexBuffer(unsigned long idx, unsigned short* src, unsigned long n);
    void SortIndexBuffers();
    unsigned long m04;                              // +0x04 element count
    void* m08;                                      // +0x08 16-byte entries
    void** m0c;                                     // +0x0c handle array
    char p10[0x1c - 0x10];
    long m1c;                                       // +0x1c (-1 after SetElementNb)
    char p20[0x2c - 0x20];
    void* m2c;                                      // +0x2c
    unsigned long m30;                              // +0x30 count
    unsigned long* m34;                             // +0x34 index values
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// NONMATCHING: 78% the target stores the vtable after the base ctor call (base class not modelled); logic identical
K3D_SortedIndexBufferSet::K3D_SortedIndexBufferSet(unsigned long n) {
    fn_80275D18(this, 0, 1, 0);
    m2c = 0;
    m30 = 0;
    m34 = 0;
    if (n != 0) SetElementNb(n);
}

K3D_SortedIndexBufferSet::~K3D_SortedIndexBufferSet() {
    fn_800403C4(lbl_804A807C, m34);
    fn_800403C4(lbl_804A807C, m2c);
    fn_80275DD8(this, 0);
}

void K3D_SortedIndexBufferSet::SetIBElementParam(unsigned long idx, K3D_IndexBufferElementParam& p) {
    fn_80276264(this);
    m34[idx] = p.v4;
}

void K3D_SortedIndexBufferSet::SetElementNb(unsigned long n) {
    m04 = n;
    m08 = fn_8001CBD8(lbl_804A807C, n << 4);
    memset_generic(m08, 0, m04 << 4);
    m34 = (unsigned long*)fn_8001CBD8(lbl_804A807C, n << 2);
    m1c = -1;
}

void K3D_SortedIndexBufferSet::AddIndexBuffer(unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e) {
    m30 = b;
    m2c = fn_8001CBD8(lbl_804A807C, b << 1);
    void* obj = fn_8001CBD8(lbl_804A807C, 0x1c);
    if (obj != 0) obj = fn_802774B4(obj, b, c, d, 0);
    m0c[a] = obj;
    fn_80276DE8(this, a, d);
}

void K3D_SortedIndexBufferSet::FillIndexBuffer(unsigned long idx, unsigned short* src, unsigned long n) {
    memcpy(m2c, src, m30 * 2);
    *(unsigned long*)m0c[0] = n;
}

// Sort callback: ascending by the float at the start of each record (1 when a < b, else -1).
int i_TriangleSortCallback(const void* a, const void* b) {
    if (*(const float*)a < *(const float*)b) return 1;
    return -1;
}

// ---- K3D_VertexBufferManager_Base (managers of 0x34-byte vertex buffers and 0x1c index buffers) ----
struct K3D_VertexBuffer {
    unsigned long f0;
    unsigned long f4;
    unsigned long f8;
    char pc[4];
    unsigned long f10;
    unsigned long f14;
    char p18[4];
    unsigned long f1c;        // +0x1c flags: top bits select static (0x4000_0000) / shared (0x8000_0000)
    unsigned long f20;
    char p24[4];
    void* f28;
    char p2c[8];
};

class K3D_VertexBufferManager_WII {
public:
    K3D_VertexBuffer* CreateStatic(unsigned long size, unsigned long kind);
    void DestroyStatic(K3D_VertexBuffer* vb);
};

extern "C" void fn_80277034(void* mgr, void* vb);
extern "C" void fn_80245AD0(void* mgr, void* vb, void** out, long flag);
extern "C" void fn_80245BF4(void* mgr, void* vb, long flag);

// Base manager constructor: clears the first word.
extern "C" void fn_80275408(void* self) {
    *(unsigned long*)self = 0;
}

// Deleting destructor: frees the object when the flag is positive (short), returns this.
extern "C" void* fn_80275414(void* p, long flag) {
    if (p != 0 && (short)flag > 0) fn_800403C4(lbl_804A807C, p);
    return p;
}

// NONMATCHING: 84% the two tail-call blocks are laid out in the other order
// Frees a vertex buffer: static (0x40000000 kind) through the WII manager, shared (0x80000000 kind) through fn_80277034.
extern "C" void fn_80275464(void* mgr, K3D_VertexBuffer* vb) {
    if (vb == 0) return;
    unsigned long kind = vb->f1c & 0xC0000000u;
    if (kind != 0x40000000) {
        if (kind == 0x80000000) return fn_80277034(mgr, vb);
        return;
    }
    return ((K3D_VertexBufferManager_WII*)mgr)->DestroyStatic(vb);
}


class K3D_VertexBufferManager_Base {
public:
    K3D_VertexBuffer* LoadStaticFromBuffer(unsigned long** pbuf, unsigned long n);
    void* LoadIndexBufferSetFromBuffer(unsigned long** pbuf);
    void BigEndianReorderMeshVertices(K3D_VertexBuffer* vb, K3D_VertexFormat* vf, unsigned long a, unsigned long b, unsigned long c, unsigned long d);
};

extern "C" unsigned long fn_8002CCDC(unsigned long** s, long kind, long a, long b);
extern "C" void fn_8002DA90(void* dst, unsigned long** src, unsigned long count, long kind, long z);
extern "C" short fn_8002CC1C(unsigned long** s, long kind, long a, void* extra = 0);
extern "C" void* __ct__24K3D_SortedIndexBufferSetFUl(void* self, unsigned long n);

// Reads a static vertex buffer record: magic (0xC0DE0001 / 0xC0DE0002 gate the extra words), size, the words, then the data.
K3D_VertexBuffer* K3D_VertexBufferManager_Base::LoadStaticFromBuffer(unsigned long** pbuf, unsigned long n) {
    unsigned long magic = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long size = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long w0 = 0, w4 = 0, w8 = 0, w10 = 0;
    if (magic >= 0xC0DE0001) {
        w0 = fn_8002CCDC(pbuf, 2, 0, 0);
        w4 = fn_8002CCDC(pbuf, 2, 0, 0);
        w10 = fn_8002CCDC(pbuf, 2, 0, 0);
    }
    if (magic >= 0xC0DE0002) {
        w8 = fn_8002CCDC(pbuf, 2, 0, 0);
    }
    K3D_VertexBuffer* vb = ((K3D_VertexBufferManager_WII*)this)->CreateStatic(size, n);
    vb->f0 = w0;
    vb->f4 = w4;
    vb->f8 = w8;
    vb->f10 = w10;
    void* data;
    fn_80245AD0(this, vb, &data, 0);
    fn_8002DA90(data, pbuf, size >> 2, 2, 0);
    fn_80245BF4(this, vb, 0);
    return vb;
}

extern "C" void fn_8002D720(void* dst, unsigned long** src, unsigned long count, long kind, long z);
extern "C" void fn_8002D8E4(void* dst, unsigned long** src, unsigned long count, long kind, long z);
extern "C" void fn_8002D9B8(void* dst, unsigned long** src, unsigned long count, long kind, long z);

// Index buffer set object: vtable slot +0x14 is the setup call (index 3 after the vptr header).
class K3D_IndexBufferSet_V {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void Setup(unsigned long idx, unsigned long a, unsigned long b, unsigned long c, unsigned long d);
};

// Reads an index buffer record from the stream and hands it to the index buffer set (ibs) and its slot idx.
extern "C" void fn_802755F0(void* mgr, void* ibsp, unsigned long idx, unsigned long** pbuf) {
    K3D_IndexBufferSet_V* ibs = (K3D_IndexBufferSet_V*)ibsp;
    unsigned long magic = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long b = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long c = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long d = -1;
    if (magic >= 0xC0DE0001) {
        d = fn_8002CCDC(pbuf, 2, 0, 0);
    }
    unsigned long e = fn_8002CCDC(pbuf, 2, 0, 0);
    ibs->Setup(idx, b, c, d, 0);
    *(unsigned long*)(((void**)*(void***)((char*)ibsp + 0xc))[idx]) = e;
    void* ptr = ((void**)*(void***)((char*)ibsp + 0xc))[idx];
    void* f14 = *(void**)((char*)ptr + 0x14);
    if (c == 1) {
        fn_8002D720(f14, pbuf, b, 2, 0);
        return;
    }
    if (c == 2) {
        fn_8002D8E4(f14, pbuf, b, 2, 0);
        return;
    }
    fn_8002D9B8(f14, pbuf, b, 2, 0);
}

struct IBEntry {                  // 0x10-byte entry of an index buffer set
    unsigned long u0;
    unsigned short u4;
    unsigned short u6;
    unsigned short u8;
    char pa[2];
    void* uC;
};
struct IBPair { unsigned short a; unsigned short b; };

extern "C" void fn_802755F0(void* mgr, void* ibs, unsigned long idx, unsigned long** pbuf);

// NONMATCHING: 93% the 3-argument fn_8002CC1C calls get a zeroed fourth argument register (one prototype for both call forms)
// Reads an index buffer set: a 0x1000-flag record builds a K3D_SortedIndexBufferSet, other records a 0x2C set.
void* K3D_VertexBufferManager_Base::LoadIndexBufferSetFromBuffer(unsigned long** pbuf) {
    unsigned long hdr = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long flags = hdr & 0xFFF;
    if ((hdr & 0xF000) == 0x1000) {
        unsigned long n0 = fn_8002CCDC(pbuf, 2, 0, 0);
        K3D_SortedIndexBufferSet* obj = (K3D_SortedIndexBufferSet*)fn_8001CBD8(lbl_804A807C, 0x38);
        if (obj != 0) obj = (K3D_SortedIndexBufferSet*)__ct__24K3D_SortedIndexBufferSetFUl(obj, n0);
        obj->AddIndexBuffer(0, fn_8002CCDC(pbuf, 2, 0, 0), 2, 0, 0);
        if (flags >= 5) {
            *(unsigned long*)obj->m0c[0] = fn_8002CCDC(pbuf, 2, 0, 0);
        }
        unsigned long i;
        unsigned long off16 = 0;
        unsigned long off4 = 0;
        for (i = 0; i < obj->m04; i++) {
            IBEntry* e = (IBEntry*)((char*)obj->m08 + off16);
            e->u6 = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
            obj->m34[i] = fn_8002CCDC(pbuf, 2, 0, 0);
            e->u4 = (unsigned short)obj->m34[i];
            fn_8002CCDC(pbuf, 2, 0, 0);
            e->u0 = fn_8002CCDC(pbuf, 2, 0, 0);
            if (flags >= 3) {
                e->u8 = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
                e->uC = fn_8001CBD8(lbl_804A807C, e->u8 * 4);
                unsigned long j;
                unsigned long offj = 0;
                for (j = 0; j < (unsigned short)e->u8; j++) {
                    if (flags < 4) {
                        unsigned short va = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
                        ((IBPair*)((char*)e->uC + offj))->a = va;
                        unsigned short vb = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
                        ((IBPair*)((char*)e->uC + offj))->b = vb;
                    } else {
                        unsigned short va = (unsigned short)fn_8002CC1C(pbuf, 2, 0);
                        ((IBPair*)((char*)e->uC + offj))->a = va;
                        unsigned short vb = (unsigned short)fn_8002CC1C(pbuf, 2, 0, e->uC);
                        ((IBPair*)((char*)e->uC + offj))->b = vb;
                    }
                    offj += 4;
                }
            }
            off16 += 0x10;
            off4 += 4;
        }
        unsigned long k;
        unsigned long off2 = 0;
        for (k = 0; k < obj->m30; k++) {
            *(unsigned short*)((char*)obj->m2c + off2) = (unsigned short)fn_8002CC1C(pbuf, 2, 0);
            off2 += 2;
        }
        return obj;
    }
    unsigned long cnt = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long a = fn_8002CCDC(pbuf, 2, 0, 0);
    unsigned long b = fn_8002CCDC(pbuf, 2, 0, 0);
    void* obj2 = fn_8001CBD8(lbl_804A807C, 0x2C);
    if (obj2 != 0) obj2 = fn_80275D18(obj2, cnt, a, b);
    unsigned long q;
    unsigned long off16b = 0;
    for (q = 0; q < cnt; q++) {
        IBEntry* e = (IBEntry*)((char*)*(void**)((char*)obj2 + 8) + off16b);
        e->u6 = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
        e->u4 = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
        if (flags >= 1) {
            fn_8002CCDC(pbuf, 2, 0, 0);
        }
        unsigned long v3;
        if (flags >= 2) {
            v3 = fn_8002CCDC(pbuf, 2, 0, 0);
        } else {
            v3 = -1;
        }
        e->u0 = v3;
        if (flags >= 3) {
            e->u8 = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
            e->uC = fn_8001CBD8(lbl_804A807C, e->u8 * 4);
            unsigned long j2;
            unsigned long offj2 = 0;
            for (j2 = 0; j2 < (unsigned short)e->u8; j2++) {
                if (flags < 4) {
                    unsigned short va = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
                    ((IBPair*)((char*)e->uC + offj2))->a = va;
                    unsigned short vb = (unsigned short)fn_8002CCDC(pbuf, 2, 0, 0);
                    ((IBPair*)((char*)e->uC + offj2))->b = vb;
                } else {
                    unsigned short va = (unsigned short)fn_8002CC1C(pbuf, 2, 0);
                    ((IBPair*)((char*)e->uC + offj2))->a = va;
                    unsigned short vb = (unsigned short)fn_8002CC1C(pbuf, 2, 0, e->uC);
                    ((IBPair*)((char*)e->uC + offj2))->b = vb;
                }
                offj2 += 4;
            }
        }
        off16b += 0x10;
    }
    unsigned long r;
    for (r = 0; r < a; r++) {
        fn_802755F0(this, obj2, r, pbuf);
    }
    return obj2;
}

typedef void (*VFBigEndianFn)(void* self, void* data, K3D_VertexBuffer* vb, unsigned long a, unsigned long b, unsigned long c, unsigned long d);

// NONMATCHING: 87% the vtable pointer is loaded before the argument moves in the target
// Locks the vertex buffer, reorders its mesh vertices through the vertex format's virtual slot 1, unlocks.
void K3D_VertexBufferManager_Base::BigEndianReorderMeshVertices(K3D_VertexBuffer* vb, K3D_VertexFormat* vf, unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
    void* data;
    fn_80245AD0(this, vb, &data, 0);
    (*(VFBigEndianFn*)((char*)*(void**)((char*)vf + 0x10) + 0xc))(vf, data, vb, a, b, c, d);
    fn_80245BF4(this, vb, 0);
}

// Base manager: default vertex format function (empty; the vertex format's virtual slot 1).
extern "C" void fn_80275CA8(void* self, void* data, K3D_VertexBuffer* vb, unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
}
