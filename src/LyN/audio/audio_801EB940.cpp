// SLib sequence start and sound table loader, engine 0x801EB940-0x801EC244 (packet D0332).
// Table (built by fn_801EBD2C / fn_801EBD80 from a stream): lbl_8054E064 = row count (max 0x80),
// lbl_8054E060 = row pointer array. Row (0x14 bytes): +0 u32 (read B), +4 u32 (read A), +8 u32 (copy of +0,
// set by fn_801EBFD0), +0xC u32 sub count, +0x10 sub row pointer array; sub rows are 0x14 bytes with +0/+4.
// lbl_804C13F4 is a TOOsarray of the row values (+0) registered by fn_801EBFD0; fn_801EC1FC is its static init.
// SLib_set_instance (this): +0x0C smp, +0x230 sound handle, +0x20C, +0x2D4/+0x2D6 u16, +0x2D8..+0x308 state.
#include "LyN/lyn.h"

#define U16F(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U32F(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PF(p, o)   (*(void**)((char*)(p) + (o)))

extern char lbl_804A807C[0x480];                 // engine heap (fn_8001CBD8 = alloc, fn_800403C4 = free)
extern unsigned long lbl_8054E064;               // table row count
extern void* lbl_8054E060;                       // table row pointer array (SND_row**)
extern char lbl_804C13E8[0xC];                   // dso handle of the TOOsarray static
extern "C" void* memset(void*, int, unsigned long);

extern "C" void* fn_8001CBD8(void*, unsigned long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void* fn_80076B78(unsigned long);
extern "C" void* __construct_new_array(void* base, void* ctor, void* dtor, unsigned long size, unsigned long count);
extern "C" void __register_global_object(void* obj, void (*dtor)(void*), void* handle);
extern "C" void __dt__9TOOsarrayFv(void*);
extern "C" unsigned long fn_8002CCDC(void**, unsigned long, unsigned long, unsigned long);
extern "C" void fn_8002D720(void*, void**, unsigned long, long, long);
extern "C" void* fn_8003101C(void*, void*, unsigned long*, unsigned long, unsigned long, long);
extern "C" void** fn_80025A9C(void*, unsigned long, long);
extern "C" void fn_80025884(void*);
extern "C" void fn_80025120(void*);
extern "C" void fn_800258C0(void*, unsigned long, unsigned long, unsigned long);
extern "C" void fn_80025B18(void*, unsigned long, void*);   // TOOsarray add: (table, key, entry data pointer)
extern "C" void* __ct__13SLib_buffer_SFv(void*);
extern "C" void* __ct__17SLib_smp_instanceFv(void*);
extern "C" void* __ct__17SLib_smx_instanceFv(void*);
extern "C" void* __ct__17SLib_mic_instanceFv(void*);
extern "C" void* fn_801E7958(void*);
extern "C" void* fn_801CB844(void*);
extern "C" void* fn_801BD49C(void*, float);
extern "C" void fn_801CDBCC(void*, void*, long, unsigned long*, unsigned long);

// Sound instance: the vtable slot used by fn_801EB940 is at vptr+0x7c (virtual index 29, first at +0x08).
class SLib_instance {
public:
    virtual void s08(); virtual void s0c(); virtual void s10(); virtual void s14(); virtual void s18();
    virtual void s1c(); virtual void s20(); virtual void s24(); virtual void s28(); virtual void s2c();
    virtual void s30(); virtual void s34(); virtual void s38(); virtual void s3c(); virtual void s40();
    virtual void s44(); virtual void s48(); virtual void s4c(); virtual void s50(); virtual void s54();
    virtual void s58(); virtual void s5c(); virtual void s60(); virtual void s64(); virtual void s68();
    virtual void s6c(); virtual void s70(); virtual void s74(); virtual void s78();
    virtual void s7c(unsigned long, unsigned long, void*);
    void QueueReset(unsigned long);
};

class SLib_set_instance {
public:
    void* po_PlayFileRq(unsigned long);
};

// TOOsarray (0x1C bytes): data +0, stride +4, count +0xC, fastMode +0x14, isFloat +0x18.
class TOOsarray {
public:
    void SetFastMode(unsigned long mode);
    void* data;
    unsigned long stride;
    char pad08[4];
    unsigned long count;
    char pad10[4];
    unsigned long fastMode;
    long isFloat;
};

extern TOOsarray lbl_804C13F4;

struct SND_row {                    // 0x14 bytes; rows use +0x0C/+0x10, sub rows only +0/+4/+8
    unsigned long w0;               // +0x00
    unsigned long w4;               // +0x04
    unsigned long w8;               // +0x08
    unsigned long wC;               // +0x0C sub count
    SND_row** sub;                  // +0x10 sub rows
};

// ---- 0x801EB940: start the sequence on this SLib_set_instance (handle at +0x230).
extern "C" void fn_801CDBCC(void*, void*, long, unsigned long*, unsigned long);

extern "C" void fn_801EB940(SLib_set_instance* self) {
    PF(self, 0x230) = self->po_PlayFileRq(0);
    if (PF(self, 0x230) == 0) return;
    U16F(self, 0x2D4) = 0;
    U16F(self, 0x2D6) = 0xFFFF;
    U32F(self, 0x2D8) = 0;
    U32F(self, 0x2DC) = 0;
    U32F(self, 0x300) = 0;
    U32F(self, 0x2FC) = 0;
    U32F(self, 0x304) = 0;
    U32F(self, 0x2F0) = 0;
    U32F(self, 0x2F8) = 0;
    char* smp = (char*)PF(self, 0xC);
    // Asm reads the count/array at sel+0x14/+0x18 even when smp is not a sequence (sel == 0 reads address 0x14/0x18).
    char* sel = (U16F(smp, 4) == 3) ? smp : 0;
    unsigned long r31 = 0;
    unsigned long n = U32F(sel, 0x14);
    for (unsigned long i = 0; i < n; i++) {
        void** arr = (void**)PF(sel, 0x18);
        if (arr[i] != 0) {
            r31 = U32F(arr[i], 8);
            break;
        }
    }
    ((SLib_instance*)PF(self, 0x230))->QueueReset(0);
    ((SLib_instance*)PF(self, 0x230))->QueueReset(1);
    U32F(self, 0x20C) = 0;
    U32F(PF(self, 0x230), 0x20C) = 0;
    U32F(self, 0x308) = 0xFFFFFFFF;
    unsigned long out = 0;
    void* arr2 = __construct_new_array(fn_8001CBD8(lbl_804A807C, 0x20), 0, 0, 8, 2);
    long k = 1;
    do {
        fn_801CDBCC(self, arr2, 0, &out, r31);
    } while (k-- != 0);
    ((SLib_instance*)PF(self, 0x230))->s7c(0, out, arr2);
    ((SLib_instance*)PF(self, 0x230))->s7c(1, out, arr2);
    if (arr2 != 0) {
        fn_800403C4(lbl_804A807C, (char*)arr2 - 0x10);
    }
}

// ---- 0x801EBAD8: allocates and constructs one sound object by type (1..7); 0 for other types.
extern "C" void* fn_801EBAD8(unsigned long type) {
    void* r = 0;
    switch (type) {
    case 1:
        r = fn_80076B78(0x23C);
        if (r != 0) r = __ct__13SLib_buffer_SFv(r);
        break;
    case 2:
        r = fn_80076B78(0x264);
        if (r != 0) r = fn_801E7958(r);
        break;
    case 3:
        r = fn_80076B78(0x310);
        if (r != 0) r = fn_801CB844(r);
        break;
    case 7:
        r = fn_80076B78(0x23C);
        if (r != 0) r = __ct__17SLib_smp_instanceFv(r);
        break;
    case 4:
        r = fn_80076B78(0x238);
        if (r != 0) r = fn_801BD49C(r, 1.0f);
        break;
    case 5:
        r = fn_80076B78(0x274);
        if (r != 0) r = __ct__17SLib_smx_instanceFv(r);
        break;
    case 6:
        r = fn_80076B78(0x23C);
        if (r != 0) r = __ct__17SLib_mic_instanceFv(r);
        break;
    }
    return r;
}

// ---- 0x801EBC18: row value (+8) of TOOsarray element idx, -1 when absent.
extern "C" long fn_801EBC18(unsigned long idx) {
    long r31 = -1;
    void** p = fn_80025A9C(&lbl_804C13F4, idx, 0);
    if (p != 0) {
        SND_row* row = (SND_row*)*p;
        if (row != 0) r31 = row->w8;
    }
    return r31;
}

// ---- 0x801EBC70: element idx's +4 value; outB gets its +8 link, outA gets the value of the linked element.
extern "C" unsigned long fn_801EBC70(unsigned long idx, unsigned long* outA, unsigned long* outB) {
    unsigned long r31 = 0;
    void** p = fn_80025A9C(&lbl_804C13F4, idx, 0);
    if (p != 0) {
        SND_row* row = (SND_row*)*p;
        r31 = row->w4;
        if (outB != 0) *outB = row->w8;
        if (outA != 0) {
            if (outB != 0 && *outB == idx) {
                *outA = r31;
            } else {
                void** p2 = fn_80025A9C(&lbl_804C13F4, ((SND_row*)*p)->w8, 0);
                if (p2 != 0) *outA = ((SND_row*)*p2)->w4;
            }
        }
    }
    return r31;
}

// ---- 0x801EBD2C: reads one table block from the stream self (*self = source) and loads it via fn_801EBD80.
extern "C" SND_row** fn_801EBD80(void** p);

extern "C" SND_row** fn_801EBD2C(void* self) {
    void* res;
    unsigned long sz;
    res = fn_8003101C(*(void**)self, self, &sz, 0, 0, -1);
    SND_row** r;
    if (res == 0) {
        r = 0;
    } else {
        r = fn_801EBD80(&res);
    }
    return r;
}

// ---- 0x801EBD80: loads the table (row count into lbl_8054E064, rows and sub rows) from the stream.
extern "C" SND_row** fn_801EBD80(void** p) {
    void* sp8 = *p;
    unsigned long flag = fn_8002CCDC(&sp8, 2, 0, 0);
    unsigned long n = fn_8002CCDC(&sp8, 2, 0, 0);
    lbl_8054E064 = n;
    if (n > 0x80) {
        lbl_8054E064 = 0;
        return 0;
    }
    SND_row** base = (SND_row**)fn_8001CBD8(lbl_804A807C, n * 4);
    memset(base, 0, lbl_8054E064 * 4);
    for (unsigned long i = 0; i < lbl_8054E064; i++) {
        base[i] = (SND_row*)fn_8001CBD8(lbl_804A807C, 0x14);
        memset(base[i], 0, 0x14);
        fn_8002D720(0, &sp8, 0x40, 1, 0);
        base[i]->w4 = fn_8002CCDC(&sp8, 2, 0, 0);
        base[i]->w0 = fn_8002CCDC(&sp8, 2, 0, 0);
        if (flag != 0) {
            base[i]->wC = fn_8002CCDC(&sp8, 2, 0, 0);
            base[i]->sub = (SND_row**)fn_8001CBD8(lbl_804A807C, base[i]->wC * 4);
            memset(base[i]->sub, 0, base[i]->wC * 4);
            for (unsigned long j = 0; j < base[i]->wC; j++) {
                base[i]->sub[j] = (SND_row*)fn_8001CBD8(lbl_804A807C, 0x14);
                memset(base[i]->sub[j], 0, 0x14);
                fn_8002D720(0, &sp8, 0x40, 1, 0);
                base[i]->sub[j]->w4 = fn_8002CCDC(&sp8, 2, 0, 0);
                base[i]->sub[j]->w0 = fn_8002CCDC(&sp8, 2, 0, 0);
            }
        } else {
            base[i]->wC = 0;
            base[i]->sub = 0;
        }
    }
    return base;
}

// ---- 0x801EBFD0: registers every table value (row +0 and sub +0) in lbl_804C13F4 (fast mode off by the end).
#define SND_TBL(i) (((SND_row**)lbl_8054E060)[i])
#define SND_TBLO(o) (*(SND_row**)((char*)lbl_8054E060 + (o)))

extern "C" void fn_801EBFD0() {
    if (lbl_8054E060 == 0 || lbl_8054E064 == 0) return;
    fn_80025120(&lbl_804C13F4);
    fn_800258C0(&lbl_804C13F4, 4, 0xA, 0);
    lbl_804C13F4.SetFastMode(1);
    for (unsigned long i = 0; i < lbl_8054E064; i++) {
        SND_TBL(i)->w8 = SND_TBL(i)->w0;
        SND_row** slot = (SND_row**)((char*)lbl_8054E060 + i * 4);
        fn_80025B18(&lbl_804C13F4, (*slot)->w0, slot);
        for (unsigned long j = 0; j < SND_TBL(i)->wC; j++) {
            SND_TBL(i)->sub[j]->w8 = SND_TBL(i)->w0;
            SND_row** sslot = SND_TBL(i)->sub + j;
            fn_80025B18(&lbl_804C13F4, (*sslot)->w0, sslot);
        }
    }
    lbl_804C13F4.SetFastMode(0);
}

// ---- 0x801EC0EC: frees the table (rows, sub rows and the pointer arrays) and clears lbl_804C13F4.
// NONMATCHING: 96.8% the target indexes the row table through the compiler's own i*4 induction (idx-first lwzx, one
// shared zero register); explicit byte offsets give the same code except those forms and one reused table load; logic verified
extern "C" void fn_801EC0EC() {
    unsigned long j, joff, i, ioff;
    for (i = 0, ioff = 0; i < lbl_8054E064; i++, ioff += 4) {
        j = 0;
        joff = 0;
        while (j < SND_TBLO(ioff)->wC) {
            if (*(void**)((char*)SND_TBLO(ioff)->sub + joff) != 0) {
                fn_800403C4(lbl_804A807C, *(void**)((char*)SND_TBLO(ioff)->sub + joff));
            }
            j++;
            *(void**)((char*)SND_TBLO(ioff)->sub + joff) = 0;
            joff += 4;
        }
        if (SND_TBLO(ioff)->sub != 0) {
            fn_800403C4(lbl_804A807C, SND_TBLO(ioff)->sub);
        }
        SND_TBLO(ioff)->sub = 0;
        if (SND_TBLO(ioff) != 0) {
            fn_800403C4(lbl_804A807C, SND_TBLO(ioff));
        }
        SND_TBLO(ioff) = 0;
    }
    if (lbl_8054E060 != 0) {
        fn_800403C4(lbl_804A807C, lbl_8054E060);
    }
    lbl_8054E060 = 0;
    lbl_8054E064 = 0;
    fn_80025120(&lbl_804C13F4);
}

// ---- 0x801EC1FC: static initializer of lbl_804C13F4 (constructor + global dtor registration).
extern "C" void fn_801EC1FC() {
    fn_80025884(&lbl_804C13F4);
    __register_global_object(&lbl_804C13F4, __dt__9TOOsarrayFv, lbl_804C13E8);
}
