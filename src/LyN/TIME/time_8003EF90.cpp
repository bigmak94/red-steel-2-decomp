// BIG shadow archives and per-thread registration (main.dol 0x8003EF90-0x8003F964), the RSO module
// loaders, and the libc memcpy/memset family (0x8003F964-0x8003FCEC). Names of the BIG / BIG_S_P4 members
// are the real ones (R4 hints); fn_ names are kept as the packet shows them. The global heap manager
// object (lbl_804A807C) is defined at the end: its construction + __register_global_object(dtor) is the
// compiler-generated static initializer __sinit_\MEM_opt_init_cpp (0x8003FCA4).
#include "LyN/lyn.h"

struct MTH_tt_Matrix43 { float m[4][3]; };
struct BIG_tt_TmpBuffer_ { unsigned long w[3]; };   // 0xC bytes

struct THR_LocalStorage {
    long index;                                  // +0x00
    long iGetValue() const;
    void SetValue(long v);
};

struct BIG_ThreadSlot_ {                         // 0x14 bytes, BIG+0x1910 + thread*0x14
    unsigned long flag;                          // +0x00 in use
    void* handle;                                // +0x04 file handle (fn_8003D1B4)
    BIG_tt_TmpBuffer_* buf0;                     // +0x08 &ms_BufRead[0][thread]
    BIG_tt_TmpBuffer_* buf1;                     // +0x0C &ms_BufRead[1][thread] (ms_BufWrite)
    BIG_tt_TmpBuffer_* buf2;                     // +0x10 &ms_BufRead[2][thread] (0x804A7FE8)
};

class BIG {
public:
    virtual void v0();
    char path[0x1908];                           // +0x04 archive path
    THR_LocalStorage* tls;                       // +0x190C thread index storage
    BIG_ThreadSlot_ slot[5];                     // +0x1910 (slot 0 unused)
    static BIG_tt_TmpBuffer_ ms_BufRead[5];     // 0x804A7F70, one per thread slot
    static BIG_tt_TmpBuffer_ ms_BufWrite[5];    // 0x804A7FAC
    static BIG_tt_TmpBuffer_ ms_BufX[5];        // 0x804A7FE8 (lbl_804A7FE8, real name unknown)           // three per-thread buffer tables (+0, +0x3C, +0x78)

    int b_Open(char* name, unsigned long mode, unsigned long flags);
    long RegisterThreadInit();
    void RegisterThreadInit(unsigned long idx);
    long UnregisterThreadDestroy();
    void UnregisterThreadDestroy(unsigned long idx);
    void DestroyTmpBuf(BIG_tt_TmpBuffer_* b);
};

class BIG_S {
public:
    virtual void vf0(long deleting);             // slot 0x08: deleting destructor
    char path[0x1908];                           // +0x04
    char pad1[0x6c];                             // +0x190C .. +0x1978
    void* shadow[50];                            // +0x1978 open shadow archives
    unsigned long count;                         // +0x1A40
};

class BIG_S_P4 {
public:
    virtual void vf0();                          // slots 0x08 .. 0x84 (fillers)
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
    virtual void TranslateSlot(unsigned long link, void* child, const char* ext, char* out);   // slot 0x8C
    char path[0x1908];                           // +0x04
    char pad1[0x6c];                             // +0x190C .. +0x1978
    BIG_S* shadow[50];                           // +0x1978
    unsigned long count;                         // +0x1A40

    long Shadow_u32_OpenShadowBF(char* name, unsigned long);
    long Shadow_u32_GetShadowBFIndex(const char* name, unsigned long);
    void Shadow_TranslateLink(unsigned long link, const char* name, char* out);
    long RegisterThread();
    long UnregisterThread();
};

struct MEM_HeapInfo_ { unsigned long id; char pad[0x28]; };   // 0x2C bytes, one per thread
class MEM_Manager {                              // lbl_804A807C, the global heap manager (0x480 bytes)
public:
    MEM_Manager();                               // 0x8003FCEC (calls MEM_Manager_Concrete_WII's ctor)
    ~MEM_Manager();                              // 0x8003FD1C
    char pad0[0x3c];
    MEM_HeapInfo_ heap[19];                      // +0x3C per-thread heap ids
    char pad1[0x8];
    unsigned long tlsSlot;                       // +0x388 thread-local slot of the thread index
    char pad2[0xf4];
};
struct BIG_FileSize_ { long hi; long lo; };
struct BIG_TransEntry_ {
    char name[0x12];                             // matched against the extension
    unsigned short index;                        // +0x12
    void** child;                                // +0x14
};
struct RSOModule_ { void* image; void* second; };

extern MEM_Manager lbl_804A807C;
extern char lbl_80449B18[];                      // BIG_S vtable
extern char lbl_8054F458[4];                 // ".bf"
extern char lbl_8054F45C[4];                 // "wii"
extern BIG_TransEntry_** lbl_8054DCB0;           // translation table
extern unsigned long lbl_8054DCB4;               // translation table count

extern "C" unsigned long* fn_802CC540(long key);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long flags);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_80040610(void* heap, void* p, unsigned long size, unsigned long align);
extern "C" void __ct__5BIG_SFv(void* self);
extern "C" void memset(void* p, int c, unsigned long n);
extern "C" void memset_generic(void* p, unsigned long pattern, unsigned long n);
extern "C" char* fn_8003C134(char* dst, const char* src);
extern "C" char* fn_8003C0F4(const char* s, int c);
extern "C" char* fn_8003C0BC(const char* s, int c);
char* STD_strcat(char* dst, const char* src);
int STD_strcmpi(const char* a, const char* b);
extern "C" void* fn_8003D1B4(const char* path);
extern "C" long fn_8003D550(void* h, void* dst, unsigned long n);
extern "C" void fn_8003D370(void* h);
extern "C" BIG_FileSize_ fn_8003DDA4(void* h);
extern "C" long fn_802CB260(void* self);
extern "C" unsigned long RSOGetFixedSize(void* image, long);
extern "C" void RSOLinkListFixed(void* image, void* second, long);
extern "C" void RSOListInit(void* image);
extern "C" void fn_802D06E4(void* image);
extern "C" void* RSOFindExportSymbolAddr(void* image, const char* name);

// ---- BIG_S_P4 shadow archives (0x8003EF90-0x8003F17C) ----

long BIG_S_P4::Shadow_u32_OpenShadowBF(char* name, unsigned long) {
    unsigned long* tls = fn_802CC540(0);
    unsigned long slot = tls ? tls[lbl_804A807C.tlsSlot] : 0;
    void* mem = fn_800400DC(&lbl_804A807C, 0x1a44, lbl_804A807C.heap[slot].id);
    BIG_S* bf = (BIG_S*)mem;
    if (bf != 0) {
        __ct__5BIG_SFv(bf);
        *(void**)bf = lbl_80449B18;
        bf->count = 0;
        memset(bf->shadow, 0, 0xc8);
    }
    if (((BIG*)bf)->b_Open(name, 1, 0) == 0) {
        if (bf != 0) {
            bf->vf0(1);
        }
        return -1;
    }
    shadow[count] = bf;
    return count++;
}

long BIG_S_P4::Shadow_u32_GetShadowBFIndex(const char* name, unsigned long ul) {
    char buf[0x208];
    fn_8003C134(buf, path);
    char* dot = fn_8003C0F4(buf, '.');
    if (dot != 0) {
        *dot = 0;
    }
    char* ext = fn_8003C0BC(name, '.');
    if (ext == 0) {
        return -1;
    }
    STD_strcat(buf, ext);
    STD_strcat(buf, lbl_8054F458);
    for (unsigned long i = 0; i < count; i++) {
        BIG_S* e = shadow[i];
        if (e != 0 && STD_strcmpi(buf, e->path) == 0) {
            return i;
        }
    }
    return Shadow_u32_OpenShadowBF(buf, ul);
}

void BIG_S_P4::Shadow_TranslateLink(unsigned long link, const char* name, char* out) {
    char* ext = fn_8003C0F4(name, '.');
    if (ext == 0) {
        return;
    }
    for (unsigned long i = 0; i < lbl_8054DCB4; i++) {
        BIG_TransEntry_* e = lbl_8054DCB0[i];
        if (e != 0 && STD_strcmpi(ext + 1, (const char*)e) != 0) {
            continue;
        }
        if (e->child != 0) {
            TranslateSlot(link, e->child[e->index], ext + 1, out);
        } else {
            TranslateSlot(link, lbl_8054F45C, ext + 1, out);
        }
        return;
    }
}

// ---- MTH (4x3 result of a 4x4 times 4x4, affine) (0x8003F26C) ----
// Hand-written paired-single routine. out (4 rows of 3) = a * b with a and b affine 4x4 (row vectors):
//   out[i][j] = a[i][0]*b[0][j] + a[i][1]*b[1][j] + a[i][2]*b[2][j]            (i = 0..2)
//   out[3][j] = a[3][0]*b[0][j] + a[3][1]*b[1][j] + a[3][2]*b[2][j] + b[3][j]
// (the ps_mul f4,f7,f0 before the last row's ps_sum1 is dead in the original too).
// Convention: row vectors, translation in row 3 (the last three floats of out), a is applied first, then b. Column 3
// of a and b is not read. out has rows of 3 floats (0xC bytes): it is not the GX 3x4 column-vector layout. out may
// share its address with a or b.
#ifndef RS2_NATIVE
asm void MTH_Matrix43Mul(MTH_tt_Matrix43* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    nofralloc
    psq_l f0, 0x0(r4), 0, 0
    psq_l f6, 0x0(r5), 0, 0
    psq_l f8, 0x10(r5), 0, 0
    ps_muls0 f12, f6, f0
    psq_l f1, 0x8(r4), 1, 0
    ps_madds1 f13, f8, f0, f12
    psq_l f10, 0x20(r5), 0, 0
    ps_madds0 f13, f10, f1, f13
    psq_l f7, 0x8(r5), 1, 0
    psq_l f9, 0x18(r5), 1, 0
    psq_st f13, 0x0(r3), 0, 0
    ps_merge00 f7, f7, f9
    psq_l f11, 0x28(r5), 1, 0
    ps_mul f12, f0, f7
    ps_mul f13, f1, f11
    psq_l f2, 0x10(r4), 0, 0
    ps_sum1 f12, f13, f12, f12
    psq_l f3, 0x18(r4), 1, 0
    ps_sum0 f13, f12, f12, f12
    psq_st f13, 0x8(r3), 1, 0
    ps_muls0 f12, f6, f2
    psq_l f4, 0x20(r4), 0, 0
    ps_madds1 f13, f8, f2, f12
    psq_l f5, 0x28(r4), 1, 0
    ps_madds0 f0, f10, f3, f13
    ps_mul f12, f2, f7
    ps_mul f13, f3, f11
    psq_st f0, 0xc(r3), 0, 0
    ps_sum1 f12, f13, f12, f12
    ps_sum0 f12, f12, f12, f12
    ps_muls0 f13, f6, f4
    psq_st f12, 0x14(r3), 1, 0
    ps_mul f12, f4, f7
    ps_madds1 f0, f8, f4, f13
    ps_mul f13, f5, f11
    ps_madds0 f0, f10, f5, f0
    ps_sum1 f12, f13, f12, f12
    psq_st f0, 0x18(r3), 0, 0
    ps_sum0 f13, f12, f12, f12
    psq_st f13, 0x20(r3), 1, 0
    psq_l f0, 0x30(r4), 0, 0
    psq_l f1, 0x38(r4), 1, 0
    psq_l f2, 0x30(r5), 0, 0
    psq_l f3, 0x38(r5), 1, 0
    ps_muls0 f12, f6, f0
    ps_muls1 f13, f8, f0
    ps_mul f4, f7, f0
    ps_madds0 f5, f10, f1, f2
    ps_add f12, f12, f13
    ps_add f12, f12, f5
    psq_st f12, 0x24(r3), 0, 0
    ps_mul f12, f7, f0
    ps_madds0 f13, f11, f1, f3
    ps_sum1 f4, f12, f12, f12
    ps_sum0 f5, f13, f3, f4
    psq_st f5, 0x2c(r3), 1, 0
    blr
}
#endif
#ifdef RS2_NATIVE
// Native build. Checked against an interpretation of the original instructions (random inputs, also
// with the output equal to an input): bit-identical when compiled with fused multiply-add; without it at most 3e-7
// off for inputs in [-1, 1].
// (x, y, z) * k for a row vector and a 3x3 block, in the operation order of the asm: columns 0-1 are chained
// multiply-adds, column 2 is a sum of three separately rounded products.
static inline void MTH_N_RowMul33(float* out, float x, float y, float z, const float k[3][3]) {
    for (int j = 0; j < 2; j++) {
        float r = x * k[0][j];
        r = y * k[1][j] + r;
        r = z * k[2][j] + r;
        out[j] = r;
    }
    float p0 = x * k[0][2];
    float p1 = y * k[1][2];
    float p2 = z * k[2][2];
    out[2] = p0 + (p2 + p1);
}

// (x, y, z) * k + t: the translation row of an affine product, in the operation order of the asm.
static inline void MTH_N_RowMulAdd33(float* out, float x, float y, float z, const float k[3][3], const float* t) {
    for (int j = 0; j < 3; j++) {
        float p0 = x * k[0][j];
        float p1 = y * k[1][j];
        float q = z * k[2][j] + t[j];
        out[j] = (p0 + p1) + q;
    }
}

void MTH_Matrix43Mul(MTH_tt_Matrix43* out, const MTH_tt_Matrix44* a, const MTH_tt_Matrix44* b) {
    float k[3][3];
    for (int r = 0; r < 3; r++) {
        for (int j = 0; j < 3; j++) {
            k[r][j] = b->m[r][j];
        }
    }
    for (int i = 0; i < 3; i++) {
        MTH_N_RowMul33(out->m[i], a->m[i][0], a->m[i][1], a->m[i][2], k);
    }
    MTH_N_RowMulAdd33(out->m[3], a->m[3][0], a->m[3][1], a->m[3][2], k, b->m[3]);
}
#endif

// ---- BIG thread slots (0x8003F354-0x8003F5BC) ----

// The three per-thread buffer tables are defined in this unit and addressed from one base (data pooling).
#pragma pool_data on
BIG_tt_TmpBuffer_ BIG::ms_BufRead[5];
BIG_tt_TmpBuffer_ BIG::ms_BufWrite[5];
BIG_tt_TmpBuffer_ BIG::ms_BufX[5];

// NONMATCHING: 99.4% code bytes identical; only the relocation symbol differs (the compiler's pooled .bss
// section symbol instead of ms_BufRead__3BIG, the same address once linked)
long BIG::RegisterThreadInit() {
    for (unsigned long i = 1; i <= 4; i++) {
        if (slot[i].flag == 0) {
            memset_generic(&ms_BufRead[i], 0, 0xc);
            memset_generic(&ms_BufWrite[i], 0, 0xc);
            memset_generic(&ms_BufX[i], 0, 0xc);
            RegisterThreadInit(i);
            tls->SetValue(i);
            return i;
        }
    }
    return -1;
}

// NONMATCHING: 99.0% code bytes identical; only the relocation symbol differs (pooled .bss, see above)
void BIG::RegisterThreadInit(unsigned long idx) {
    slot[idx].flag = 1;
    slot[idx].handle = fn_8003D1B4(path);
    slot[idx].buf0 = &ms_BufRead[idx];
    slot[idx].buf1 = &ms_BufWrite[idx];
    slot[idx].buf2 = &ms_BufX[idx];
}

#pragma pool_data reset

long BIG::UnregisterThreadDestroy() {
    long idx = tls->iGetValue();
    if (idx == 0) {
        return 0;
    }
    UnregisterThreadDestroy((unsigned long)idx);
    tls->SetValue(0);
    return idx;
}

void BIG::UnregisterThreadDestroy(unsigned long idx) {
    DestroyTmpBuf(slot[idx].buf0);
    DestroyTmpBuf(slot[idx].buf1);
    DestroyTmpBuf(slot[idx].buf2);
    fn_8003D370(slot[idx].handle);
    slot[idx].handle = 0;
    slot[idx].flag = 0;
    tls->SetValue(0);
}

extern "C" void* fn_8003F5BC(BIG* self) {
    fn_802CB260(self);
    long idx = self->tls->iGetValue();
    unsigned long* flag = &self->slot[idx].flag;
    if (*flag == 0 && idx != 0) {
        self->RegisterThreadInit((unsigned long)idx);
    }
    return flag;
}

void THR_LocalStorage::SetValue(long v) {
    unsigned long* tls = fn_802CC540(0);
    if (tls != 0) {
        tls[index] = v;
    }
}

extern "C" long fn_8003F350(BIG* self);
extern "C" long fn_8003F4D8(BIG* self);

// ---- BIG_S_P4 per-thread fan-out (0x8003F8A4-0x8003F964) ----

long BIG_S_P4::RegisterThread() {
    long r = fn_8003F350((BIG*)this);
    for (unsigned long i = 0; i < count; i++) {
        ((BIG*)shadow[i])->RegisterThreadInit();
    }
    return r;
}

long BIG_S_P4::UnregisterThread() {
    long r = fn_8003F4D8((BIG*)this);
    for (unsigned long i = 0; i < count; i++) {
        ((BIG*)shadow[i])->UnregisterThreadDestroy();
    }
    return r;
}

// ---- RSO module loaders (0x8003F620-0x8003F89C) ----

extern "C" RSOModule_* fn_8003F620(char* name) {
    void* h;
    unsigned long size;
    RSOModule_* m;
    m = (RSOModule_*)fn_8001CBD8(&lbl_804A807C, 8);
    h = fn_8003D1B4(name);
    if (h == 0) {
        return 0;
    }
    BIG_FileSize_ sz = fn_8003DDA4(h);
    size = (sz.lo + 0x1f) & ~0x1f;
    if (size == 0) {
        return 0;
    }
    m->image = fn_800401B0(&lbl_804A807C, size, 0x20, 5);
    if (fn_8003D550(h, m->image, size) == 0) {
        return 0;
    }
    fn_8003D370(h);
    unsigned long extra = *(unsigned long*)((char*)m->image + 0x1c);
    if (extra != 0) {
        m->second = fn_800401B0(&lbl_804A807C, extra, 0x20, 5);
    } else {
        m->second = 0;
    }
    unsigned long fixed = RSOGetFixedSize(m->image, 2);
    RSOLinkListFixed(m->image, m->second, 2);
    fn_80040610(&lbl_804A807C, m->image, fixed, 0x20);
    void (*init)(void*) = *(void (**)(void*))((char*)m->image + 0x24);
    if (init != 0) {
        init(m->image);
    }
    return m;
}

extern "C" RSOModule_* fn_8003F760(char* name) {
    void* h;
    unsigned long size;
    RSOModule_* m;
    m = (RSOModule_*)fn_8001CBD8(&lbl_804A807C, 8);
    h = fn_8003D1B4(name);
    if (h == 0) {
        return 0;
    }
    BIG_FileSize_ sz = fn_8003DDA4(h);
    size = (sz.lo + 0x1f) & ~0x1f;
    m->image = fn_800401B0(&lbl_804A807C, size, 0x20, 1);
    m->second = 0;
    if (fn_8003D550(h, m->image, size) == 0) {
        return 0;
    }
    fn_8003D370(h);
    RSOListInit(m->image);
    return m;
}

extern "C" void fn_8003F820(RSOModule_* m) {
    void (*unload)(RSOModule_*) = *(void (**)(RSOModule_*))((char*)m->image + 0x28);
    if (unload != 0) {
        unload(m);
    }
    fn_802D06E4(m->image);
    fn_800403C4(&lbl_804A807C, m->image);
    if (m->second != 0) {
        fn_800403C4(&lbl_804A807C, m->second);
    }
    fn_800403C4(&lbl_804A807C, m);
}

extern "C" void* fn_8003F89C(RSOModule_* m, char* name) {
    return RSOFindExportSymbolAddr(m->image, name);
}

// ---- libc (0x8003F964-0x8003FCA4) ----
// Engine memcpy: small copies by words then bytes; large ones align the destination to a 32-byte cache
// line, then clear each destination line with dcbz (no read-for-ownership) and copy it by doubles when the
// source is 8-byte aligned, by words otherwise; remaining words/doubles and bytes follow.
extern "C" void* memcpy(void* dst, const void* src, unsigned long n) {
    const unsigned char* s = (const unsigned char*)src;
    if (n < 0x60) {
        const unsigned char* end = s + n;
        const unsigned char* wend = s + (n & ~3);
        unsigned char* d = (unsigned char*)dst;
        while (s != wend) {
            *(unsigned long*)d = *(const unsigned long*)s;
            s += 4;
            d += 4;
        }
        while (s != end) {
            *d++ = *s++;
        }
        return dst;
    }
    unsigned char* d = (unsigned char*)dst;
    unsigned char* aligned = (unsigned char*)(((unsigned long)dst + 0x1f) & ~0x1f);
    n -= aligned - (unsigned char*)dst;
    while (d != aligned) {
        *d++ = *s++;
    }
    unsigned char* cd;
    const unsigned char* cs;
    if (((unsigned long)s & 7) != 0) {
        unsigned long blocks = n >> 5;
        unsigned long* dw = (unsigned long*)d - 1;
        const unsigned long* sw = (const unsigned long*)s - 1;
        n -= blocks << 5;
        for (unsigned long i = 0; i < blocks; i++) {
            __dcbz(dw, 4);
            dw[1] = sw[1];
            dw[2] = sw[2];
            dw[3] = sw[3];
            dw[4] = sw[4];
            dw[5] = sw[5];
            dw[6] = sw[6];
            dw[7] = sw[7];
            *(dw += 8) = *(sw += 8);
        }
        unsigned long words = n >> 2;
        for (unsigned long i = 0; i < words; i++) {
            *++dw = *++sw;
            n -= 4;
        }
        cd = (unsigned char*)(dw + 1);
        cs = (const unsigned char*)(sw + 1);
    } else {
        unsigned long blocks = n >> 5;
        double* dd = (double*)d - 1;
        const double* sd = (const double*)s - 1;
        for (unsigned long i = 0; i < blocks; i++) {
            __dcbz(dd, 8);
            n -= 0x20;
            dd[1] = sd[1];
            dd[2] = sd[2];
            dd[3] = sd[3];
            *(dd += 4) = *(sd += 4);
        }
        unsigned long dbls = n >> 3;
        for (unsigned long i = 0; i < dbls; i++) {
            *++dd = *++sd;
            n -= 8;
        }
        cd = (unsigned char*)(dd + 1);
        cs = (const unsigned char*)(sd + 1);
    }
    cs--;
    cd--;
    for (unsigned long i = 0; i < n; i++) {
        *++cd = *++cs;
    }
    return dst;
}

// Engine fill (a variant of MSL __fill_mem): v is a 32-bit pattern laid down from dst. Large fills write
// leading words up to the next 32-byte line, then clear whole lines with dcbz and, for a non-zero pattern,
// store it as doubles (rotated by the misalignment); then words and bytes. Returns nothing (r3 is
// clobbered), so memset below returns no meaningful value either.
// Note: the trailing word loop uses the unrotated pattern; only byte-uniform patterns (memset) are safe
// on an unaligned dst.
extern "C" void memset_generic(void* dst, unsigned long v, unsigned long n) {
    unsigned long* d;
    long i;
    long j;
    if (n >= 0x40) {
        long cnt;
        unsigned char* aligned;
        unsigned long* h;
        aligned = (unsigned char*)(((unsigned long)dst + 0x1f) & ~0x1f);
        h = (unsigned long*)dst - 1;
        cnt = (((unsigned long)aligned - (unsigned long)dst) >> 2) + 1;
        i = cnt;
        do {
            *++h = v;
        } while (--i != 0);
        unsigned long ofs = aligned - (unsigned char*)h;
        unsigned long rv = __rlwnm(v, ofs * 8, 0, 31);
        n = n - (cnt - 1) * 4 - ofs;
        j = n >> 5;
        if (j != 0) {
            double* dd = (double*)aligned - 1;
            if (v != 0) {
                union {
                    double f;
                    unsigned long w[2];
                } u;
                u.w[1] = rv;
                u.w[0] = rv;
                double f = u.f;
                do {
                    __dcbz(dd, 8);
                    j--;
                    dd[1] = f;
                    dd[2] = f;
                    dd[3] = f;
                    *(dd += 4) = f;
                } while (j != 0);
            } else {
                do {
                    __dcbz(dd, 8);
                    j--;
                    dd += 4;
                } while (j != 0);
            }
            d = (unsigned long*)(dd + 1) - 1;
        } else {
            d = (unsigned long*)aligned - 1;
        }
        n &= 31;
    } else {
        d = (unsigned long*)dst - 1;
    }
    long k = n >> 2;
    if (k != 0) {
        do {
            *++d = v;
        } while (--k != 0);
    }
    n &= 3;
    unsigned char* c = (unsigned char*)(d + 1) - 1;
    if (n != 0) {
        unsigned char b = v;
        do {
            *++c = b;
        } while (--n != 0);
    }
}

extern "C" void memset(void* p, int c, unsigned long n) {
    unsigned long w = (unsigned char)c;
    if (w != 0) {
        w = (w | (w << 8)) | ((w << 24) | (w << 16));
    }
    memset_generic(p, w, n);
}

// Tiny wrappers that are called out of line by the packet's callers: defined last so they are not inlined.
extern "C" long fn_8003F350(BIG* self) {
    return self->RegisterThreadInit();
}

extern "C" long fn_8003F4D8(BIG* self) {
    return self->UnregisterThreadDestroy();
}

// ---- MEM_opt_init: the global heap manager (static initializer 0x8003FCA4) ----
// `check` scores the compiler's initializer (named __sinit_\time_8003EF90_cpp here) against the target
// __sinit_\MEM_opt_init_cpp through tools/sinit_map.json: 99.4%, identical code; only the NAME of the compiler-made
// destructor-chain record differs (@576 here, lbl_804A8070 in the target). With that name applied to the target
// object the sinit is 100% exact (checked on a patched copy).
MEM_Manager lbl_804A807C;
