// Magma handler packet D0736 (0x803FEB6C-0x803FECEC, speed mode = default "magma" profile, no include).
// 0x803FEB6C/0x803FEB7C: tail calls into fn_804009EC with the object's address and r4 passed through (b=0).
// 0x803FEB8C-0x803FECDC: one-byte setters: store r4 into byte +8 of a global object (stb r4,8(r3)).

struct Obj8 { char pad[8]; unsigned char b; };   // global object, the byte at +8 is the stored flag

extern "C" void fn_804009EC(void* self, long a, long b);

extern Obj8 lbl_8053F828, lbl_8053F918, lbl_80540448, lbl_80540B88, lbl_805411D8, lbl_80541278, lbl_80541580, lbl_80541AE0, lbl_80542588, lbl_80542950, lbl_80542BF0, lbl_80542E90, lbl_805433A8, lbl_80543A18, lbl_80543CF8, lbl_80543F98, lbl_80544278, lbl_80544610, lbl_80544660, lbl_8054AB04, lbl_8054B1F8, lbl_8054B5E0, lbl_8054BB88, lbl_8054C3C8;

// 0x803FEB6C: tail call fn_804009EC(&lbl_8053F828, a, 0)
extern "C" void fn_803FEB6C(void*, long a) { fn_804009EC(&lbl_8053F828, a, 0); }

// 0x803FEB7C: tail call fn_804009EC(&lbl_8053F918, a, 0)
extern "C" void fn_803FEB7C(void*, long a) { fn_804009EC(&lbl_8053F918, a, 0); }

// 0x803FEB8C
extern "C" void fn_803FEB8C(void*, unsigned char v) { lbl_805433A8.b = v; }

// 0x803FEB9C
extern "C" void fn_803FEB9C(void*, unsigned char v) { lbl_80540448.b = v; }

// 0x803FEBAC
extern "C" void fn_803FEBAC(void*, unsigned char v) { lbl_80542588.b = v; }

// 0x803FEBBC
extern "C" void fn_803FEBBC(void*, unsigned char v) { lbl_80543A18.b = v; }

// 0x803FEBCC
extern "C" void fn_803FEBCC(void*, unsigned char v) { lbl_80542950.b = v; }

// 0x803FEBDC
extern "C" void fn_803FEBDC(void*, unsigned char v) { lbl_80542BF0.b = v; }

// 0x803FEBEC
extern "C" void fn_803FEBEC(void*, unsigned char v) { lbl_80542E90.b = v; }

// 0x803FEBFC
extern "C" void fn_803FEBFC(void*, unsigned char v) { lbl_80543F98.b = v; }

// 0x803FEC0C
extern "C" void fn_803FEC0C(void*, unsigned char v) { lbl_80544278.b = v; }

// 0x803FEC1C
extern "C" void fn_803FEC1C(void*, unsigned char v) { lbl_80544610.b = v; }

// 0x803FEC2C
extern "C" void fn_803FEC2C(void*, unsigned char v) { lbl_80543CF8.b = v; }

// 0x803FEC3C
extern "C" void fn_803FEC3C(void*, unsigned char v) { lbl_80544660.b = v; }

// 0x803FEC4C
extern "C" void fn_803FEC4C(void*, unsigned char v) { lbl_8054BB88.b = v; }

// 0x803FEC5C
extern "C" void fn_803FEC5C(void*, unsigned char v) { lbl_8054B5E0.b = v; }

// 0x803FEC6C
extern "C" void fn_803FEC6C(void*, unsigned char v) { lbl_8054C3C8.b = v; }

// 0x803FEC7C
extern "C" void fn_803FEC7C(void*, unsigned char v) { lbl_8054AB04.b = v; }

// 0x803FEC8C
extern "C" void fn_803FEC8C(void*, unsigned char v) { lbl_8054B1F8.b = v; }

// 0x803FEC9C
extern "C" void fn_803FEC9C(void*, unsigned char v) { lbl_80540B88.b = v; }

// 0x803FECAC
extern "C" void fn_803FECAC(void*, unsigned char v) { lbl_80541AE0.b = v; }

// 0x803FECBC
extern "C" void fn_803FECBC(void*, unsigned char v) { lbl_80541278.b = v; }

// 0x803FECCC
extern "C" void fn_803FECCC(void*, unsigned char v) { lbl_80541580.b = v; }

// 0x803FECDC
extern "C" void fn_803FECDC(void*, unsigned char v) { lbl_805411D8.b = v; }
