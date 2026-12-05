// K3D WiiSubsurface material (object size 0x44, vtable lbl_8045F378): ctor, deleting dtor, default init
// and the FAT-file reader. Strings: "K3D_material_WiiSubsurface", size 0x44.
// VR port: subsurface scattering parameters (sub->b94..b96, b5c, be4..be6) are the per-material render state.
#include "LyN/lyn.h"

extern char lbl_8045F378[];          // WiiSubsurface vtable
extern char lbl_804A807C[];          // K3D manager (heap table at +0x388, 0x2c-byte entries)
extern char lbl_8042B9C0[];          // "[K3D]FAT0014: Can't load %s info ..."
extern char lbl_8042BA30[];          // "WiiSubsurface Material"

// K3D_Material base (shared by both material kinds)
extern "C" void fn_80226F68(void* self, long kind);            // base ctor (kind 3 = subsurface, 1 = glow)
extern "C" void fn_80226FE4(void* self, long flags);           // base dtor
extern "C" void fn_800403C4(void* mgr, void* p);               // free
extern "C" void* fn_800400DC(void* mgr, unsigned long size, void* heap);   // alloc
extern "C" void* fn_802CC540(long which);                      // heap table lookup
extern "C" void fn_80083024(const char* fmt, const char* name, ...);       // K3D assert/message printer
extern "C" void fn_8026EA58(void);                             // callback passed to fn_800312A4
extern "C" void fn_800312A4(unsigned long id, void* slot, void* cb, long a, long b);   // resource bind
extern "C" unsigned long fn_80026B40(void);
extern "C" long fn_802272C4(void* self, void* data);           // read block, returns bytes consumed
extern "C" long fn_8022C824(void* data, void* dst);            // read record, returns bytes consumed
extern "C" unsigned long fn_80226EA4(unsigned long word);      // flag word transform
extern "C" void fn_80227CE4(void* self);
extern "C" void fn_80226C5C(void* self);

// FAT reader primitives: cursor is a pointer variable, 2 = read mode.
extern "C" unsigned long fn_8002CCDC(void* cursor, long mode, long a, long b);   // u32
extern "C" unsigned long fn_8002CD98(void* cursor, long mode, long a);           // u32
extern "C" float fn_8002CE54(void* cursor, long mode, long a);                   // float
extern "C" unsigned char fn_8002C964(void* cursor, long mode, long a);           // u8
extern "C" void fn_8002CE84(float* dst, void* cursor, long count, long a);       // float pair

struct K3D_MatSub {                  // material state block, object +0x20
    unsigned char b00, b01, b02, b03;   // 0x00 four bytes, copied as one word by fn_80226AF0
    unsigned long w04;                  // 0x04 flags, bit 31 cleared by init
    char p08[4];
    unsigned char b0c;                  // 0x0c
    char p0d[0x37];
    unsigned char b44;                  // 0x44
    char p45[0x0f];
    unsigned long w54_31 : 1;           // 0x54 bit 31 cleared by fn_80226530
    unsigned long w54_lo : 31;
    char p58[4];
    unsigned char b5c;                  // 0x5c
    char p5d[0x37];
    unsigned char b94, b95, b96;        // 0x94..0x96
    char p97[0x15];
    unsigned char bac;                  // 0xac
    char pad_ad[0x37];
    unsigned char be4, be5, be6;        // 0xe4..0xe6
};

struct K3D_Mat {                     // WiiSubsurface material object (0x44 bytes)
    void* vtbl;                         // 0x00
    unsigned long w04;                  // 0x04 flag word (bit fields, see fn_80226C60)
    char x08[4];                        // 0x08
    unsigned char b0c;                  // 0x0c
    char p0d[7];
    long x14;                           // 0x14 record size (0x20)
    char p18[8];
    K3D_MatSub* sub;                    // 0x20
    char p24[8];
    long x2c;                           // 0x2c
    float x30;                          // 0x30
    float v34[2];                       // 0x34 direction vector (x, y), z at 0x3c
    float x3c;                          // 0x3c
    float x40;                          // 0x40
    unsigned char b44, b45, b46;        // 0x44..0x46
    char p47;
    unsigned long x48;                  // 0x48
    unsigned long x4c;                  // 0x4c
};

extern "C" long fn_80226530(K3D_Mat* self);

// WiiSubsurface material ctor: base ctor (kind 3), vtable, default state.
extern "C" K3D_Mat* fn_8022648C(K3D_Mat* self) {
    fn_80226F68(self, 3);
    self->vtbl = lbl_8045F378;
    fn_80226530(self);
    return self;
}

// Deleting destructor (vtable slot 2): del > 0 frees the object through the K3D heap.
extern "C" K3D_Mat* fn_802264D4(K3D_Mat* self, long del) {
    if (self) {
        fn_80226FE4(self, 0);
        if ((short)del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Default state of a WiiSubsurface material.
extern "C" long fn_80226530(K3D_Mat* self) {
    self->sub->b94 = 0x0f;
    self->sub->b95 = 0;
    self->sub->b96 = 0;
    self->sub->b5c = 2;
    self->sub->w54_31 = 0;
    self->sub->be4 = 0x0e;
    self->sub->be5 = 0;
    self->sub->be6 = 0;
    self->sub->bac = 4;
    self->x2c = 0;
    self->x30 = 1.5f;
    // direction v34/x3c = (0, 0, -1): paired-single (0,0) store + z
    register float zero = 0.0f;
    register float z = -1.0f;
    register float pair;
    register float* v = self->v34;
    asm {
        ps_merge00 pair, zero, zero
        psq_st pair, 0(v), 0, 0
        stfs z, 8(v)
    }
    self->x40 = 1.0f;
    return 1;
}

// Reads a WiiSubsurface material record from the FAT data at data. Returns bytes consumed, 0 on error.
// v34/x3c form a direction vector, normalised in place (paired-single length + one Newton rsqrt step).
extern "C" long fn_802265C4(K3D_Mat* self, char* cur) {
    char* data = cur;
    unsigned long ver = fn_8002CCDC(&cur, 2, 0, 0);
    if (ver < 3) return 0;
    if (ver > 7) {
        fn_80083024(lbl_8042B9C0, lbl_8042BA30, ver, 7);
        return 0;
    }
    cur += fn_802272C4(self, cur);
    if (ver >= 4) {
        self->x2c = fn_8002CD98(&cur, 2, 0);
        if (ver >= 5) {
            self->x30 = fn_8002CE54(&cur, 2, 0);
            if (ver >= 6) {
                fn_8002CE84(self->v34, &cur, 2, 0);
                register float* v = self->v34;
                register float len2;
                register float xy;
                asm {
                    psq_l xy, 0(v), 0, 0
                    lfs len2, 8(v)
                    ps_mul xy, xy, xy
                    ps_madd len2, len2, len2, xy
                    ps_sum0 len2, len2, xy, xy
                }
                if (0.0f != len2) {
                    register float three = 3.0f;
                    register float half = 0.5f;
                    register float rr;
                    register float r;
                    register float inv;
                    register float b;
                    register float a;
                    register float oa;
                    register float ob;
                    asm {
                        frsqrte r, len2
                        psq_l a, 0(v), 0, 0
                        fmuls rr, r, r
                        psq_l b, 8(v), 1, 0
                        fmuls half, r, half
                        fnmsubs rr, rr, len2, three
                        fmuls inv, rr, half
                        ps_muls0 oa, a, inv
                        ps_muls0 ob, b, inv
                        psq_st oa, 0(v), 0, 0
                        psq_st ob, 8(v), 1, 0
                    }
                } else {
                    self->x3c = 0.0f;
                    self->v34[1] = 0.0f;
                    self->v34[0] = 0.0f;
                }
                if (ver >= 7) self->x40 = fn_8002CE54(&cur, 2, 0);
            }
        }
    }
    return cur - data;
}
