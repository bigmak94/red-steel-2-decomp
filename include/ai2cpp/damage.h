#ifndef AI2CPP_DAMAGE_H
#define AI2CPP_DAMAGE_H
#include "ai2cpp/scr2cpp.h"

// S_DamageContext, 0x74 bytes. Lead-verified: with separate scalar members (no arrays) and an `object`
// first member, the compiler-generated copy constructor __ct__15S_DamageContextFRC15S_DamageContext
// matches the original byte for byte (276 bytes, all loads then all stores). Arrays give a copy loop.
// Field names are placeholders; rename locally with #defines if you know the meaning.
struct S_DamageContext {
    object o0;                                  // 0x00 (source object)
    long w04, w08, w0C, w10, w14, w18, w1C, w20, w24, w28, w2C;
    float f30, f34, f38, f3C;                   // 0x30
    vector v40;                                 // 0x40
    vector v4C;                                 // 0x4C
    vector v58;                                 // 0x58
    float f64;                                  // 0x64
    long w68;                                   // 0x68
    long w6C;                                   // 0x6C
    long result;                                // 0x70
};

#endif
