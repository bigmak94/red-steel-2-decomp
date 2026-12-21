// Magma "Handler" TU, packet D0744 (speed mode = default "magma" profile, no include).
// 0x804044E4-0x80404918: a CRC-32 string hash with a lazily built table, a character-class test, two float
// helpers (scaled by a virtual getter), a short mode-switch, an object initialiser and a global setup.

extern unsigned char lbl_8054DA30;                 // one-shot flag: CRC table not built yet (1 at start)
extern unsigned long lbl_8054A3A8[256];            // CRC-32 table (0xEDB88320)
extern long lbl_8054EFC8;                          // global word used by the object initialiser
extern long lbl_8054EF40;                          // global word, -1 after fn_804048FC
extern short lbl_8054EF44;                         // global short, set by fn_804048FC
extern short lbl_8055132C;                         // global short constant
extern float lbl_80551318[2];                      // float constants {0, 1, 1000}
extern float lbl_80551350[2];                      // float constants {10, 0, 1}

// an object whose vtable slot 22 (offset 0x60 = (0x60-8)/4) is a boolean getter
struct IVirt22 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual long v22();
};

// object written by fn_80404890 (size 0x2C)
struct Obj890 {
    long w00;                                      // 0x00
    unsigned char f4a : 1;                         // 0x04 bit 0x80
    unsigned char f4b : 1;                         // 0x04 bit 0x40
    unsigned char f4c : 1;                         // 0x04 bit 0x20
    unsigned char f4rest : 5;                      // 0x04 other bits
    long p08;                                      // 0x08
    long p0c;                                      // 0x0C
    unsigned char c10;                             // 0x10
    unsigned char c11;                             // 0x11
    short s12;                                     // 0x12
    float f14;                                     // 0x14
    float f18;                                     // 0x18
    float f1c;                                     // 0x1C
    long w20;                                      // 0x20
    float f24;                                     // 0x24
    float f28;                                     // 0x28
};

extern "C" {
void fn_80404504(unsigned long* out, char* s);
}

// 0x804044E4: hash of a string reached through a tagged pointer (bit 31 of the first word set: follow the link
// at +8, otherwise skip one character)
extern "C" void fn_804044E4(unsigned long* out, char* p) {
    if ((*(unsigned long*)p >> 31) == 0) { p = p + 1; }
    else { p = *(char**)(p + 8); }
    fn_80404504(out, p);
}

// 0x80404504: CRC-32 of a zero-terminated string into *out (the table is built on the first call)
extern "C" void fn_80404504(unsigned long* out, char* s) {
    if (lbl_8054DA30) {
        lbl_8054DA30 = 0;
        for (unsigned long i = 0; i < 0x100; i++) {
            unsigned long c = i;
            for (int k = 0; k < 8; k++) {
                if (c & 1) c = (c >> 1) ^ 0xEDB88320;
                else c = c >> 1;
            }
            lbl_8054A3A8[i] = c;
        }
    }
    unsigned long crc = 0xFFFFFFFF;
    for (int c; (c = *s++) != 0;) {
        crc = (crc >> 8) ^ lbl_8054A3A8[(crc ^ c) & 0xff];
    }
    *out = crc ^ 0xFFFFFFFF;
}

// 0x80404648: 1 if the character (minus 0x20) is one of the flagged symbols
extern "C" long fn_80404648(unsigned short ch) {
    long result = 0;
    unsigned long c = (unsigned long)ch - 0x20;
    if (c <= 0x1b) {
        unsigned long bit = 1UL << c;
        if (bit & 0x0C00F001) result = 1;
    }
    return result;
}

// 0x80404684: f / (float)(short)self->b14, or lbl[1] when the virtual getter returns 0
extern "C" float fn_80404684(IVirt22* self, float f) {
    float r = lbl_80551318[1];
    if (self) {
        if (self->v22()) {
            r = f / (float)(short)*((unsigned char*)self + 0x14);
        }
    }
    return r;
}

// NONMATCHING: 99.9% the original keeps the second float-to-int temporary at 0x10(r1) (frame 0x20); logic verified
// 0x8040472C: short result selected by mode (0 and 3 give 0; 1 gives half the difference)
extern "C" short fn_8040472C(long mode, long v, float f) {
    if (mode == 0 || mode == 3) return 0;
    if (mode == 1) {
        int d = (short)v - (short)(int)f;
        return (short)(d / 2);
    }
    return (short)((short)v - (int)f);
}

// NONMATCHING: 99.5% stack-slot/register assignment of the conversion temporaries
// 0x8040479C: (f * (float)s) / lbl[2] or ((float)s * (float)self->b14) / lbl[2]; lbl[0] when self is null
extern "C" float fn_8040479C(IVirt22* self, float f, short s) {
    float r;
    if (self) {
        if (self->v22()) {
            r = (f * (float)s) / lbl_80551318[2];
        } else {
            r = ((float)s * (float)(short)*((unsigned char*)self + 0x14)) / lbl_80551318[2];
        }
    } else {
        r = lbl_80551318[0];
    }
    return r;
}

// 0x80404890: object initialiser (clears three flag bits, stores two globals and float constants)
extern "C" void fn_80404890(Obj890* self) {
    self->w00 = 0;
    self->f4a = 0;
    self->f4b = 0;
    self->f4c = 0;
    self->p08 = lbl_8054EFC8;
    self->p0c = lbl_8054EF40;
    self->c10 = 0;
    self->c11 = 0;
    self->s12 = 0;
    self->f14 = lbl_80551350[0];
    float one = lbl_80551350[1];
    self->f18 = one;
    self->f1c = one;
    self->w20 = 0;
    float two = lbl_80551350[2];
    self->f24 = two;
    self->f28 = two;
}

// 0x804048FC: global setup (lbl_8054EF40 = -1, lbl_8054EF44 = lbl_8055132C + 10)
extern "C" void fn_804048FC() {
    lbl_8054EF40 = -1;
    lbl_8054EF44 = (short)(lbl_8055132C + 10);
}
