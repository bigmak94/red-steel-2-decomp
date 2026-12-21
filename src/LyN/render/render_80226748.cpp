// K3D material loader, WiiGlow side and shared FAT helpers (objects: WiiSubsurface 0x44, WiiGlow 0x30).
// Names: "K3D_material_WiiSubsurface" (lbl_8042BA48), "K3D_material_WiiGlow" (lbl_8042BAEC).
// VR port: these records carry the per-material shader/texture state the PC renderer will need to rebuild.
#include "LyN/lyn.h"

extern char lbl_804A807C[];          // K3D manager (heap table at +0x388, 0x2c-byte entries)
extern char lbl_8045F410[];          // WiiGlow vtable
extern char lbl_8042BA48[];          // "K3D_material_WiiSubsurface"
extern char lbl_8042BAEC[];          // "K3D_material_WiiGlow"
extern char lbl_8042B9C0[];          // FAT0014 message format
extern char lbl_8042BA30[];          // "WiiSubsurface Material"
extern char lbl_8042BA68[];          // FAT0014 message format (glow)
extern char lbl_8042BAD8[];          // "WiiGlow Material"
extern void* lbl_8054E178;           // global render object (sda21)
extern "C" void fn_8026EA58(void);   // callback passed to fn_800312A4

extern "C" void fn_80226F68(void* self, long kind);            // K3D_Material base ctor
extern "C" void fn_80226FE4(void* self, long flags);           // K3D_Material base dtor
extern "C" void fn_800403C4(void* mgr, void* p);               // free
extern "C" void* fn_800400DC(void* mgr, unsigned long size, void* heap);   // alloc
extern "C" void* fn_802CC540(long which);                      // heap table lookup
extern "C" void fn_80083024(const char* fmt, const char* name, ...);       // K3D message printer
extern "C" void fn_800312A4(unsigned long id, void* slot, void* cb, long a, long b);   // resource bind
extern "C" unsigned long fn_80026B40(unsigned long v);
extern "C" long fn_802272C4(void* self, void* data);           // read block, bytes consumed
extern "C" long fn_8022C824(void* data, void* dst);            // read record, bytes consumed
extern "C" unsigned long fn_80226EA4(unsigned long word);      // flag word transform
extern "C" void fn_80227CE4(void* self);
extern "C" void fn_80226C5C(void* self);   // empty (blr), defined below: called, not inlined

extern "C" unsigned long fn_8002CCDC(void* cursor, long mode, long a, long b);   // u32
extern "C" unsigned long fn_8002CD98(void* cursor, long mode, long a);           // u32
extern "C" float fn_8002CE54(void* cursor, long mode, long a);                   // float
extern "C" unsigned char fn_8002C964(void* cursor, long mode, long a);           // u8

struct K3D_MatSub {                  // material state block, object +0x20
    unsigned char b00, b01, b02, b03;   // 0x00
    unsigned long w04_31 : 1;           // 0x04 bit 31 cleared by fn_802268B0
    unsigned long w04_lo : 31;
    char p08[4];
    unsigned char b0c;                  // 0x0c
    char p0d[0x37];
    unsigned char b44;                  // 0x44
    char p45[0x0f];
    unsigned long w54;                  // 0x54
    char p58[4];
    unsigned char b5c;                  // 0x5c
    char p5d[0x37];
    unsigned char b94, b95, b96;        // 0x94..0x96
    char p97[0x15];
    unsigned char bac;                  // 0xac
    char pad_ad[0x37];
    unsigned char be4, be5, be6;        // 0xe4..0xe6
};

struct K3D_Mat {                     // material object (WiiSubsurface 0x44, WiiGlow 0x30)
    void* vtbl;                         // 0x00
    unsigned long w04;                  // 0x04 flag word (bit fields: K3D_MatFlags, see fn_80226C60)
    char x08[4];                        // 0x08
    unsigned char b0c;                  // 0x0c
    char p0d[7];
    long x14;                           // 0x14 record size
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

// Virtual interface of a K3D material as seen by the factories (slot 13 at vtable +0x3c = load from parent).
class K3D_MatVirt {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual long v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void Load(void* parent, long arg);
};

// Name of the WiiSubsurface material type.
extern "C" void* fn_80226748() {
    return lbl_8042BA48;
}

// Same name getter, second entry point.
extern "C" void* fn_80226754() {
    return lbl_8042BA48;
}

// Object size of the WiiSubsurface material.
extern "C" long fn_80226760() {
    return 0x44;
}

// Factory: allocate a WiiSubsurface material from the K3D heap of the current context, construct it,
// then let it load itself (vtable +0x3c) from parent with arg.
extern "C" K3D_Mat* fn_8022648C(K3D_Mat* self);
extern "C" K3D_Mat* fn_8022680C(K3D_Mat* self);
extern "C" void* fn_80226768(void* parent, long arg) {
    long* tbl = (long*)fn_802CC540(0);
    char* mgr = lbl_804A807C;
    long e = tbl ? tbl[*(long*)(mgr + 0x388)] : 0;
    K3D_Mat* obj = (K3D_Mat*)fn_800400DC(mgr, 0x44, *(void**)(mgr + e * 0x2c + 0x3c));
    if (obj) obj = fn_8022648C(obj);
    ((K3D_MatVirt*)obj)->Load(parent, arg);
    return obj;
}

// Deleting destructor of the WiiGlow material (vtable slot 2).
extern "C" K3D_Mat* fn_80226854(K3D_Mat* self, long del) {
    if (self) {
        fn_80226FE4(self, 0);
        if ((short)del > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// WiiGlow default state.
extern "C" long fn_802268B0(K3D_Mat* self) {
    self->x2c = 1;
    self->x14 = 0x20;
    self->sub->b0c = 0;
    self->sub->b44 = 1;
    self->sub->w04_31 = 0;
    fn_80226C5C(self);
    return 1;
}

// Record size of the WiiGlow material (vtable slot 3).
extern "C" long fn_80226908(K3D_Mat* self) {
    self->x14 = 0x20;
    return 0x20;
}

// Reads a WiiGlow material record from the FAT data at data. Returns bytes consumed, 0 on error.
extern "C" long fn_80226918(K3D_Mat* self, char* cur) {
    char* data = cur;
    unsigned long ver = fn_8002CCDC(&cur, 2, 0, 0);
    if (ver > 4) {
        fn_80083024(lbl_8042BA68, lbl_8042BAD8, ver, 4);
        return 0;
    }
    self->x2c = fn_8002CCDC(&cur, 2, 0, 0);
    if (ver < 3) {
        fn_8002CE54(&cur, 2, 0);
        if (ver < 2) {
            fn_8002CE54(&cur, 2, 0);
            if (ver == 1) fn_8002CE54(&cur, 2, 0);
        }
    } else {
        cur += fn_802272C4(self, cur);
        self->x14 = ((K3D_MatVirt*)self)->v3();
    }
    return cur - data;
}

// Name of the WiiGlow material type.
extern "C" void* fn_80226A2C() {
    return lbl_8042BAEC;
}

// Same name getter, second entry point.
extern "C" void* fn_80226A38() {
    return lbl_8042BAEC;
}

// Object size of the WiiGlow material.
extern "C" long fn_80226A44() {
    return 0x30;
}

// Factory for the WiiGlow material (same scheme as fn_80226768, 0x30-byte object).
extern "C" void* fn_80226A4C(void* parent, long arg) {
    long* tbl = (long*)fn_802CC540(0);
    char* mgr = lbl_804A807C;
    long e = tbl ? tbl[*(long*)(mgr + 0x388)] : 0;
    K3D_Mat* obj = (K3D_Mat*)fn_800400DC(mgr, 0x30, *(void**)(mgr + e * 0x2c + 0x3c));
    if (obj) obj = fn_8022680C(obj);
    ((K3D_MatVirt*)obj)->Load(parent, arg);
    return obj;
}

// (defined after its caller fn_80226A4C, as in the original TU order, so it is not inlined)
// Ctor of the WiiGlow material: base ctor (kind 1), vtable, default state.
extern "C" long fn_802268B0(K3D_Mat* self);
extern "C" K3D_Mat* fn_8022680C(K3D_Mat* self) {
    fn_80226F68(self, 1);
    self->vtbl = lbl_8045F410;
    fn_802268B0(self);
    return self;
}

// Applies the global render scale (lbl_8054E178 -> cfg +0x430 -> +0xec) to the 4 packed bytes of the
// material state. Only the first branch touches bytes 0..2, the second only byte 3.
extern "C" void fn_80226AF0(K3D_Mat* self) {
    char* g = (char*)lbl_8054E178;
    char* cfg = *(char**)(g + 0x430);
    if (cfg && *(void**)(*(char**)(g + 0x118) + 0xb0) && *(void**)(g + 0xc8)) {
        unsigned long tmp = *(unsigned long*)self->sub;
        if (self->sub->b44 == 0) {
            self->sub->b00 = (*(float*)(cfg + 0xec)) * (float)self->sub->b00;
            self->sub->b01 = (*(float*)(cfg + 0xec)) * (float)self->sub->b01;
            self->sub->b02 = (*(float*)(cfg + 0xec)) * (float)self->sub->b02;
        } else {
            self->sub->b03 = (*(float*)(cfg + 0xec)) * (float)self->sub->b03;
        }
        fn_80227CE4(self);
        unsigned char* t = (unsigned char*)&tmp;
        K3D_MatSub* sub = self->sub;
        sub->b00 = t[0];
        sub->b01 = t[1];
        sub->b02 = t[2];
        sub->b03 = t[3];
    } else {
        fn_80227CE4(self);
    }
}

// Empty slots (asm: blr only).
extern "C" void fn_80226C58() {
}

extern "C" void fn_80226C5C(void* self) {
}

// Flag word of a material (object +0x04), MSB first.
struct K3D_MatFlags {
    unsigned long b31 : 1;      // with b30: first texture id is bound
    unsigned long b30 : 1;
    unsigned long p24 : 6;
    unsigned long b23 : 1;      // cleared when there is no second texture
    unsigned long b22 : 1;      // copied into b21 when there is no second texture
    unsigned long b21 : 1;      // second texture id is bound
    unsigned long p18 : 3;
    unsigned long f16 : 2;      // 2-bit field, its two bits are swapped on load
    unsigned long p14 : 2;
    unsigned long f12 : 2;      // 2-bit field, its two bits are swapped on load
    unsigned long p00 : 12;
};

// Shared reader for the flag word, the sub-records and the 3 state bytes. data is the cursor start.
// Returns bytes consumed, 0 if the record header is missing.
extern "C" long fn_80226C60(char* cur, K3D_Mat* self) {
    char* data = cur;
    K3D_MatFlags* fl = (K3D_MatFlags*)&self->w04;
    self->w04 = fn_8002CCDC(&cur, 2, 0, 0);
    unsigned long w = fn_80226EA4(self->w04);
    K3D_MatFlags* f = (K3D_MatFlags*)&w;
    f->f16 = (f->f16 << 1) | (f->f16 >> 1);
    self->x48 = 0;
    self->x4c = 0;
    f->f12 = (f->f12 << 1) | (f->f12 >> 1);
    self->w04 = w;

    unsigned long id = fn_8002CCDC(&cur, 2, 0, 0);
    if (!fl->b30 || !fl->b31) id = 0;
    if (id) fn_800312A4(id, &self->x48, (void*)fn_8026EA58, 0, 0);

    unsigned long id2 = fn_8002CCDC(&cur, 2, 0, 0);
    if (!fl->b21) id2 = 0;
    if (id2) fn_800312A4(id2, &self->x4c, (void*)fn_8026EA58, 0, 0);

    self->vtbl = (void*)fn_80026B40(fn_8002CCDC(&cur, 2, 0, 0));

    long n = fn_8022C824(cur, self->x08);
    if (!n) return 0;
    cur += n;

    if (self->b0c > 4) self->b0c = 0;
    self->b44 = fn_8002C964(&cur, 2, 0);
    self->b45 = fn_8002C964(&cur, 2, 0);
    self->b46 = fn_8002C964(&cur, 2, 0);
    if (self->b44 >= 0x1f) self->b44 = 0;
    else if (self->b44 == 2) self->b44 = 1;
    else if (self->b44 == 8) self->b44 = 7;

    if (id == 0) fl->b30 = 0;
    if (id2 == 0) {
        fl->b21 = fl->b22;
        fl->b23 = 0;
    }
    return cur - data;
}
