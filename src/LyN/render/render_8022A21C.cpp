// K3D water material (K3D_material_WiiWater): wanted-render-mask query and the data loader.
#include "LyN/lyn.h"

extern "C" unsigned long fn_8002CCDC(char** s, long kind, long a, long b);
extern "C" float fn_8002CE54(char** s, long kind, long a);
extern "C" void fn_800312A4(unsigned long id, void* slot, void (*cb)(), void* ctx, unsigned long flags);
extern "C" void fn_8026EA58();
extern "C" void fn_80083024(const char* fmt, const char* name, ...);
extern "C" unsigned long fn_80226EA4(unsigned long word);
extern "C" long fn_80226C60(char* cur, void* dst);
extern "C" long fn_8022C824(char* cur, void* dst);

class K3D_material_WiiWater {
public:
    unsigned long u32_GetWantedRenderMask();
    long u32_Load(char* data);

    void** vtbl;                       // 0x00
    char pad04[0x14 - 4];
    unsigned long wantedMask;          // 0x14
    char pad18[0x94 - 0x18];
    void* h94;                         // 0x94 handles, sub-fields loaded by u32_Load
    void* h98;                         // 0x98
    char pad9c[0xa0 - 0x9c];
    unsigned long wa0;                 // 0xa0 (read only here)
    char pa4[0xec - 0xa4];
    unsigned long wec;                 // 0xec flags word, first field = MSB
    float f0, f4, f8, fc;              // 0xf0..0xfc
    float f100;                        // 0x100
    unsigned long u104;                // 0x104
    float f108, f10c, f110, f114;      // 0x108..0x114
};

// u32_GetWantedRenderMask: builds the render mask from the flags word at 0xec (MSB-first bit numbering),
// and sets bit 30 unless flags bits 2,3 and the 0xa0 word bits 2,3 are all set.
unsigned long K3D_material_WiiWater::u32_GetWantedRenderMask() {
    unsigned long w = wec;
    wantedMask = ((w >> 31) | ((w >> 30) & 1)) << 21 | 0x40000;
    if (((w >> 29) & 1) == 0 || ((w >> 28) & 1) == 0 || ((wa0 >> 28) & 1) == 0 || ((wa0 >> 29) & 1) == 0) {
        wantedMask |= 0x40000000;
    }
    return *(volatile unsigned long*)&wantedMask;
}

// NONMATCHING: 99.7% register allocation (arg and count registers swapped r30/r31)
// u32_Load: reads the material record from the cursor (arg). Returns the number of bytes consumed, 0 on error.
long K3D_material_WiiWater::u32_Load(char* data) {
    unsigned long v;
    char* sp8 = data;
    char* base = data;
    v = fn_8002CCDC(&sp8, 2, 0, 0);
    if (v < 3) {
        return 0;
    }
    if (v > 5) {
        fn_80083024("[K3D]FAT0014: Can't load %s info, too recent for this LyN version (data version : %d, max supported : %d). \n",
                    "WiiWater Material", v, 5);
        return 0;
    }
    wec = fn_80226EA4(fn_8002CCDC(&sp8, 2, 0, 0));
    unsigned long id = fn_8002CCDC(&sp8, 2, 0, 0);
    if (id != 0) {
        fn_800312A4(id, &h94, fn_8026EA58, 0, 0);
    }
    long t = fn_8022C824(sp8, (char*)this + 0x1c);
    if (t == 0) {
        return 0;
    }
    sp8 += t;
    id = fn_8002CCDC(&sp8, 2, 0, 0);
    if (id != 0) {
        fn_800312A4(id, &h98, fn_8026EA58, 0, 0);
    }
    t = fn_8022C824(sp8, (char*)this + 0x58);
    if (t == 0) {
        return 0;
    }
    sp8 += t;
    f0 = fn_8002CE54(&sp8, 2, 0);
    f4 = fn_8002CE54(&sp8, 2, 0);
    f8 = fn_8002CE54(&sp8, 2, 0);
    fc = fn_8002CE54(&sp8, 2, 0);
    if (v < 4) {
        f100 = fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
        fn_8002CE54(&sp8, 2, 0);
    } else {
        f100 = fn_8002CE54(&sp8, 2, 0);
    }
    if (v >= 5) {
        u104 = fn_8002CCDC(&sp8, 2, 0, 0);
    }
    sp8 += fn_80226C60(sp8, (char*)this + 0x9c);
    f108 = fn_8002CE54(&sp8, 2, 0);
    f10c = fn_8002CE54(&sp8, 2, 0);
    f110 = fn_8002CE54(&sp8, 2, 0);
    f114 = fn_8002CE54(&sp8, 2, 0);
    return sp8 - base;
}
