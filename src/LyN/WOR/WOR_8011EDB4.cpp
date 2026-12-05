// WOR pause/unpause render keys, loading stats and stack natives, WOR_tt_OneSecto_ counters, secto loading and
// SectoAfterLoading, main.dol 8011EDB4-8011FE8C (packet D0543).
// Universe lbl_8054DD84 (ViD): +0x10 count and +0x18 pointer array of world entries (id at +0, flags at +0x58),
// +0x40C8 object count (fn_80006A9C(universe, i) = OBJ), +0x2040 loading word, +0x8600 sector table.
// Object flags: +0x14 bits 0x100000/0x200000 (pause checks), +0x18 bits 0x4000/0x8000 (pause state).
// OneSecto: +0x244 active counter (u32), +0x248 flag byte, +0x40 flags word (bit 0 = sector used by SectoAfterLoading).
// Push/pop stack: data lbl_8054DE18, pointer array lbl_8054DE1C, bytes used lbl_8054DE20, count lbl_8054DE24.
#include "LyN/lyn.h"

class ViD {
public:
    float f32_LoadList_SetThrottle(float f);
    void OBJAllWarnSectoChanged();
};

class OBJ {
public:
    void UpdateRenderState(unsigned char s);
};

class WOR_tt_OneSecto_ {
public:
    unsigned long u32_AddCptActif(long v);
    void ResetCptActifAndInactivatedValues(unsigned long v);
};

class WOR {
public:
    void SectoAfterLoading();
    unsigned char* LoadSectoFromBuffer(unsigned long* p);
};

struct MTH_tt_Box;
struct ViD_tt_Stock_ { unsigned long u00; unsigned long u04; unsigned long u08; char p0C[8]; float f14; };

extern ViD* lbl_8054DD84;                        // universe (ViD)
extern void* lbl_8054DE18;                       // stack data base
extern void* lbl_8054DE1C;                       // stack record pointer array
extern unsigned long lbl_8054DE20;               // stack bytes used
extern unsigned long lbl_8054DE24;               // stack record count
extern char lbl_804A807C[0x480];                 // engine heap (fn_8001CBD8 alloc)
extern float lbl_8054F8FC;                       // default height for old secto formats (10.0f)

extern "C" long fn_8007E2C0();                   // pop long
extern "C" void fn_8007E434(long v);             // push long
extern "C" OBJ* fn_80006A9C(ViD* mgr, unsigned long i);
extern "C" long fn_80072D20(ViD* mgr, unsigned long* a, float* b, unsigned long* c, unsigned long* d);
extern "C" void fn_80074624(ViD* mgr, long v);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80083024(const char* fmt, ...);
extern "C" unsigned long fn_8002CCDC(unsigned char** cur, long kind, long a, long b);
extern "C" unsigned char fn_8002C964(unsigned char** cur, long kind, long a);
extern "C" unsigned short fn_8002CC1C(unsigned char** cur, long kind, long a);
extern "C" float fn_8002CE54(unsigned char** cur, long kind, long a);
extern "C" void fn_8002CE84(void* dst, unsigned char** cur, long kind, long a);
extern "C" void fn_8002D81C(void* dst, unsigned char** cur, long n, long kind, long a);
extern "C" void fn_8002D2B8(void* dst, unsigned char** cur, long kind, long a);
unsigned long STD_HashString(char* s);
unsigned char* MTH_pu8_LoadBoxFromBuffer(MTH_tt_Box* box, unsigned char* cur);

// one WOR_tt_OneSecto_ record (0x2C8 bytes) as the secto loader writes it
struct WOR_Secto_ld {
    char p00[0x40];
    unsigned long u40;
    unsigned long u44[64];
    unsigned long u144[64];
    unsigned long u244;
    unsigned char b248;
    char p249[3];
    char box24C[0x24];               // MTH_tt_Box at +0x24C
    char p270[0x40];
    unsigned char b2B0;
    unsigned char b2B1;
    unsigned char b2B2;
    char p2B3;
    float f2B4;
    float f2B8;
    float f2BC;
    unsigned long u2C0;
    float f2C4;
};

// one entry of the WOR entry table (0x84 bytes stride)
struct WOR_Entry_ld {
    char p00[0x40];
    unsigned long u40;
    unsigned long u44;
    unsigned long u48;
    char p4C[0x30];
    unsigned long u7C;
    char pad80[4];
};

#define WOR_ENT(self, off) ((WOR_Entry_ld*)(*(char**)((self) + 0x4C) + (off)))

void WOR_PauseRenderKey(long kind, unsigned long key) {
    unsigned long i;
    unsigned long n = *(unsigned long*)((char*)lbl_8054DD84 + 0x40C8);
    for (i = 0; i < n; i++) {
        OBJ* o = fn_80006A9C(lbl_8054DD84, i);
        if (o == 0) continue;
        if (key != 0 && *(unsigned long*)(*(char**)((char*)o + 0x80)) != key) continue;
        if (kind == 0) {
            if (*(unsigned long*)((char*)o + 0x14) & 0x100000) continue;
            *(unsigned long*)((char*)o + 0x18) |= 0x4000;
            o->UpdateRenderState(2);
        } else {
            if (*(unsigned long*)((char*)o + 0x14) & 0x200000) continue;
            *(unsigned long*)((char*)o + 0x18) |= 0x8000;
            o->UpdateRenderState(2);
        }
    }
}

void WOR_PauseRender_C(long kind) {
    WOR_PauseRenderKey(kind, 0);
}

extern "C" char* fn_8011EE84(char* pc) {
    WOR_PauseRenderKey(fn_8007E2C0(), 0);
    return pc + 4;
}

extern "C" char* fn_8011EEBC(char* pc) {
    unsigned long key = fn_8007E2C0();
    long kind = fn_8007E2C0();
    WOR_PauseRenderKey(kind, key);
    return pc + 4;
}

void WOR_UnPauseRenderKey(long kind, unsigned long key) {
    unsigned long i;
    unsigned long n = *(unsigned long*)((char*)lbl_8054DD84 + 0x40C8);
    for (i = 0; i < n; i++) {
        OBJ* o = fn_80006A9C(lbl_8054DD84, i);
        if (o == 0) continue;
        if (key != 0 && *(unsigned long*)(*(char**)((char*)o + 0x80)) != key) continue;
        if (kind == 0) {
            if (!(*(unsigned long*)((char*)o + 0x18) & 0x4000)) continue;
            *(unsigned long*)((char*)o + 0x18) &= ~0x4000UL;
            o->UpdateRenderState(2);
        } else {
            if (!(*(unsigned long*)((char*)o + 0x18) & 0x8000)) continue;
            *(unsigned long*)((char*)o + 0x18) &= ~0x8000UL;
            o->UpdateRenderState(2);
        }
    }
}

void WOR_UnPauseRender_C(long kind) {
    WOR_UnPauseRenderKey(kind, 0);
}

extern "C" char* fn_8011EFC4(char* pc) {
    WOR_UnPauseRenderKey(fn_8007E2C0(), 0);
    return pc + 4;
}

extern "C" char* fn_8011EFFC(char* pc) {
    unsigned long key = fn_8007E2C0();
    long kind = fn_8007E2C0();
    WOR_UnPauseRenderKey(kind, key);
    return pc + 4;
}

extern "C" void fn_8011F03C(unsigned long id, long mode) {
    unsigned long j;
    unsigned long m;
    char* hit;
    unsigned long i;
    hit = 0;
    m = *(unsigned long*)((char*)lbl_8054DD84 + 0x40C8);
    unsigned long n = *(unsigned long*)((char*)lbl_8054DD84 + 0x10);
    for (i = 0; i < n; i++) {
        char* e = *(char**)((char*)lbl_8054DD84 + 0x18 + i * 4);
        if (e == 0) continue;
        if (id != *(unsigned long*)e) continue;
        hit = e;
        if (mode == 0) {
            *(unsigned long*)(e + 0x58) |= 1;
        } else {
            *(unsigned long*)(e + 0x58) &= ~1UL;
        }
        break;
    }
    for (j = 0; j < m; j++) {
        OBJ* o = fn_80006A9C(lbl_8054DD84, j);
        if (o != 0 && *(char**)((char*)o + 0x80) == hit) o->UpdateRenderState(2);
    }
}

extern "C" char* fn_8011F10C(char* pc) {
    fn_8011F03C(fn_8007E2C0(), 0);
    return pc + 4;
}

extern "C" char* fn_8011F144(char* pc) {
    fn_8011F03C(fn_8007E2C0(), 1);
    return pc + 4;
}

extern "C" char* fn_8011F17C(char* pc) {
    long v = fn_8007E2C0();
    *(long*)((char*)lbl_8054DD84 + 0x2040) = v;
    return pc + 4;
}

long WOR_GetLoadingStats_C(ViD_tt_Stock_* s) {
    unsigned long a;
    float b;
    unsigned long c;
    unsigned long d;
    long r = fn_80072D20(lbl_8054DD84, &a, &b, &c, &d);
    s->u00 = a;
    s->f14 = b;
    s->u04 = c;
    s->u08 = d;
    return r;
}

extern "C" char* fn_8011F214(char* pc) {
    lbl_8054DE20 -= 0x8c;
    lbl_8054DE24 -= 1;
    void* rec = ((void**)lbl_8054DE1C)[lbl_8054DE24];
    long r = WOR_GetLoadingStats_C((ViD_tt_Stock_*)rec);
    fn_8007E434(r);
    return pc + 4;
}

float WOR_SetLoadingThrottle_C(float f) {
    return lbl_8054DD84->f32_LoadList_SetThrottle(f);
}

// NONMATCHING: 93% the target loads the count and the record base before the store and updates the count last
extern "C" char* fn_8011F274(char* pc) {
    lbl_8054DE20 -= 4;
    lbl_8054DE24 -= 1;
    float v = *(float*)((void**)lbl_8054DE1C)[lbl_8054DE24];
    float r = WOR_SetLoadingThrottle_C(v);
    *(float*)((char*)lbl_8054DE18 + lbl_8054DE20) = r;
    unsigned long n = lbl_8054DE24;
    ((void**)lbl_8054DE1C)[n] = (char*)lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE24 = n + 1;
    lbl_8054DE20 += 4;
    return pc + 4;
}

void WOR_SetLoadingAmbienceFade_C(long v) {
    fn_80074624(lbl_8054DD84, v);
}

extern "C" char* fn_8011F318(char* pc) {
    long v = fn_8007E2C0();
    fn_80074624(lbl_8054DD84, v);
    return pc + 4;
}

void WOR_tt_OneSecto_::ResetCptActifAndInactivatedValues(unsigned long v) {
    char* p = (char*)this;
    *(unsigned char*)(p + 0x248) = 0;
    *(unsigned long*)(p + 0x244) = 0;
    if (v == 0) return;
    lbl_8054DD84->OBJAllWarnSectoChanged();
}

// NONMATCHING: 72% the target keeps the old flag compare before the store and branches on the reloaded byte
extern "C" void fn_8011F374(WOR_tt_OneSecto_* s, long flag) {
    volatile unsigned char* p = (volatile unsigned char*)s + 0x248;
    unsigned char old = *p;
    *p = flag;
    if (old == 0 && (unsigned char)flag != 0) {
        lbl_8054DD84->OBJAllWarnSectoChanged();
    } else if (old != 0 && *p == 0) {
        lbl_8054DD84->OBJAllWarnSectoChanged();
    }
}

// NONMATCHING: 86% the target keeps the sum in r0 and re-reads the counter after the store
unsigned long WOR_tt_OneSecto_::u32_AddCptActif(long v) {
    volatile unsigned long* p = (volatile unsigned long*)((char*)this + 0x244);
    unsigned long old = *p;
    unsigned long nw = old + v;
    *p = nw;
    if (old == 0 && nw != 0) {
        lbl_8054DD84->OBJAllWarnSectoChanged();
    } else if (old != 0 && *p == 0) {
        lbl_8054DD84->OBJAllWarnSectoChanged();
    }
    return *p;
}

// NONMATCHING: 98% logic verified (sizes and call order match); the remaining diff is loop-counter register assignment
unsigned char* WOR::LoadSectoFromBuffer(unsigned long* arg) {
    char* self = (char*)this;
    unsigned char* sp = (unsigned char*)arg;
    unsigned long ver = fn_8002CCDC(&sp, 2, 0, 0);
    if (ver == 0) {
        fn_80083024("[WORld]FAT0102: Can't load secto info, secto format is too old. \n");
        return 0;
    }
    if (ver > 0xD) {
        fn_80083024("[WORld]FAT0103: Can't load secto info, too recent for this LyN version (data version: %d, max supported: %d). \n", ver, 0xD);
        return 0;
    }
    if (ver < 0xC) {
        *(void**)(self + 0x48) = fn_8001CBD8(lbl_804A807C, 0x2C800);
        *(void**)(self + 0x4C) = fn_8001CBD8(lbl_804A807C, 0x8400);
        memset(*(void**)(self + 0x48), 0, 0x2C800);
        memset(*(void**)(self + 0x4C), 0, 0x8400);
        if (ver == 3) fn_8002CCDC(&sp, 2, 0, 0);
        unsigned long n;
        if (fn_8002CCDC(&sp, 2, 0, 0) >= 0x100) {
            n = 0x100;
        } else {
            n = fn_8002CCDC(&sp, 2, 0, 0);
        }
        float def = lbl_8054F8FC;
        unsigned long k = 0;
        long off = 0;
        for (; k < n; k++) {
            WOR_Secto_ld* r = (WOR_Secto_ld*)(*(char**)(self + 0x48) + off);
            fn_8002D81C(r, &sp, 0x40, 2, 0);
            r->u40 = fn_8002CCDC(&sp, 2, 0, 0);
            if (ver >= 7) {
                r->b2B0 = fn_8002C964(&sp, 2, 0);
                r->b2B1 = fn_8002C964(&sp, 2, 0);
            } else {
                r->b2B0 = 0;
                r->b2B1 = 0;
            }
            if (ver >= 8) {
                r->b2B2 = fn_8002C964(&sp, 2, 0);
            } else {
                r->b2B2 = 0;
            }
            if (ver >= 0xB) {
                r->f2B4 = fn_8002CE54(&sp, 2, 0);
            } else {
                r->f2B4 = def;
            }
            if (ver >= 9 && r->b2B1 == 1) {
                r->f2B8 = fn_8002CE54(&sp, 2, 0);
                r->f2BC = fn_8002CE54(&sp, 2, 0);
                r->u2C0 = fn_8002CCDC(&sp, 2, 0, 0);
            }
            if (ver >= 0xA && r->b2B1 == 2) {
                r->f2C4 = fn_8002CE54(&sp, 2, 0);
            }
            unsigned long c1 = fn_8002CCDC(&sp, 2, 0, 0);
            for (unsigned long i = 0; i < c1; i++) {
                r->u44[i] = fn_8002CCDC(&sp, 2, 0, 0);
            }
            unsigned long c2 = fn_8002CCDC(&sp, 2, 0, 0);
            for (unsigned long i = 0; i < c2; i++) {
                r->u144[i] = fn_8002CCDC(&sp, 2, 0, 0);
            }
            if (ver > 1) fn_8002CCDC(&sp, 2, 0, 0);
            fn_8002CCDC(&sp, 2, 0, 0);
            if (ver > 4) {
                if (ver >= 8) {
                    switch (r->b2B2) {
                    case 0:
                        sp = MTH_pu8_LoadBoxFromBuffer((MTH_tt_Box*)r->box24C, sp);
                        break;
                    case 1: {
                        unsigned long i = 0;
                        long o = 0;
                        do {
                            fn_8002CE84(r->box24C + o, &sp, 2, 0);
                            i += 1;
                            o += 0xC;
                        } while (i < 8);
                        break;
                    }
                    case 2:
                        sp = MTH_pu8_LoadBoxFromBuffer((MTH_tt_Box*)r->box24C, sp);
                        fn_8002D2B8(r->p270, &sp, 2, 0);
                        break;
                    }
                } else {
                    sp = MTH_pu8_LoadBoxFromBuffer((MTH_tt_Box*)r->box24C, sp);
                }
            }
            if (ver > 5) {
                *(unsigned long*)(self + 0x50) = fn_8002CCDC(&sp, 2, 0, 0);
                unsigned long j = 0;
                long eo = 0;
                for (; j < *(unsigned long*)(self + 0x50); j++) {
                            fn_8002D81C(WOR_ENT(self, eo), &sp, 0x40, 2, 0);
                    if (ver > 0xC) {
                        WOR_ENT(self, eo)->u40 = fn_8002CCDC(&sp, 2, 0, 0);
                        if (WOR_ENT(self, eo)->u40 == 0) WOR_ENT(self, eo)->u40 = STD_HashString((char*)WOR_ENT(self, eo));
                    } else {
                        WOR_ENT(self, eo)->u40 = STD_HashString((char*)WOR_ENT(self, eo));
                    }
                    WOR_ENT(self, eo)->u44 = fn_8002CCDC(&sp, 2, 0, 0);
                    WOR_ENT(self, eo)->u48 = fn_8002CCDC(&sp, 2, 0, 0);
                    WOR_ENT(self, eo)->u7C = fn_8002CCDC(&sp, 2, 0, 0);
                    fn_8002CE84(WOR_ENT(self, eo)->p4C, &sp, 2, 0);
                    fn_8002CE84(WOR_ENT(self, eo)->p4C + 0xC, &sp, 2, 0);
                    fn_8002CE84(WOR_ENT(self, eo)->p4C + 0x18, &sp, 2, 0);
                    fn_8002CE84(WOR_ENT(self, eo)->p4C + 0x24, &sp, 2, 0);
                    eo += 0x84;
                }
            }
            off += 0x2C8;
        }
    } else {
        unsigned long cnt = fn_8002CCDC(&sp, 2, 0, 0);
        if (cnt != 0) {
            *(void**)(self + 0x48) = fn_8001CBD8(lbl_804A807C, 0x2C800);
            memset(*(void**)(self + 0x48), 0, 0x2C800);
        }
        for (unsigned long k = 0; k < cnt; k++) {
            unsigned short idx = fn_8002CC1C(&sp, 2, 0);
            WOR_Secto_ld* r = (WOR_Secto_ld*)(*(char**)(self + 0x48) + idx * 0x2C8);
            fn_8002D81C(r, &sp, 0x40, 2, 0);
            r->u40 = fn_8002CCDC(&sp, 2, 0, 0);
            r->b2B0 = fn_8002C964(&sp, 2, 0);
            r->b2B1 = fn_8002C964(&sp, 2, 0);
            r->b2B2 = fn_8002C964(&sp, 2, 0);
            r->f2B4 = fn_8002CE54(&sp, 2, 0);
            if (r->b2B1 == 1) {
                r->f2B8 = fn_8002CE54(&sp, 2, 0);
                r->f2BC = fn_8002CE54(&sp, 2, 0);
                r->u2C0 = fn_8002CCDC(&sp, 2, 0, 0);
            }
            if (r->b2B1 == 2) {
                r->f2C4 = fn_8002CE54(&sp, 2, 0);
            }
            unsigned long c1 = fn_8002CCDC(&sp, 2, 0, 0);
            for (unsigned long i = 0; i < c1; i++) {
                r->u44[i] = fn_8002CCDC(&sp, 2, 0, 0);
            }
            unsigned long c2 = fn_8002CCDC(&sp, 2, 0, 0);
            for (unsigned long i = 0; i < c2; i++) {
                r->u144[i] = fn_8002CCDC(&sp, 2, 0, 0);
            }
            switch (r->b2B2) {
            case 0:
                sp = MTH_pu8_LoadBoxFromBuffer((MTH_tt_Box*)r->box24C, sp);
                break;
            case 1: {
                unsigned long i = 0;
                long o = 0;
                do {
                    fn_8002CE84(r->box24C + o, &sp, 2, 0);
                    i += 1;
                    o += 0xC;
                } while (i < 8);
                break;
            }
            case 2:
                sp = MTH_pu8_LoadBoxFromBuffer((MTH_tt_Box*)r->box24C, sp);
                fn_8002D2B8(r->p270, &sp, 2, 0);
                break;
            }
        }
        unsigned long n50 = fn_8002CCDC(&sp, 2, 0, 0);
        *(unsigned long*)(self + 0x50) = n50;
        if (n50 != 0) {
            *(void**)(self + 0x4C) = fn_8001CBD8(lbl_804A807C, 0x8400);
            memset(*(void**)(self + 0x4C), 0, 0x8400);
        }
        unsigned long j = 0;
        long eo = 0;
        for (; j < *(unsigned long*)(self + 0x50); j++) {
            fn_8002D81C(WOR_ENT(self, eo), &sp, 0x40, 2, 0);
            if (ver > 0xC) {
                WOR_ENT(self, eo)->u40 = fn_8002CCDC(&sp, 2, 0, 0);
                if (WOR_ENT(self, eo)->u40 == 0) WOR_ENT(self, eo)->u40 = STD_HashString((char*)WOR_ENT(self, eo));
            } else {
                WOR_ENT(self, eo)->u40 = STD_HashString((char*)WOR_ENT(self, eo));
            }
            WOR_ENT(self, eo)->u44 = fn_8002CCDC(&sp, 2, 0, 0);
            WOR_ENT(self, eo)->u48 = fn_8002CCDC(&sp, 2, 0, 0);
            WOR_ENT(self, eo)->u7C = fn_8002CCDC(&sp, 2, 0, 0);
            fn_8002CE84(WOR_ENT(self, eo)->p4C, &sp, 2, 0);
            fn_8002CE84(WOR_ENT(self, eo)->p4C + 0xC, &sp, 2, 0);
            fn_8002CE84(WOR_ENT(self, eo)->p4C + 0x18, &sp, 2, 0);
            fn_8002CE84(WOR_ENT(self, eo)->p4C + 0x24, &sp, 2, 0);
            eo += 0x84;
        }
    }
    return sp;
}

void WOR::SectoAfterLoading() {
    char* self = (char*)this;
    if (*(char**)(self + 0x48) != 0) {
        for (unsigned long i = 0; i < 0x100; i++) {
            char* sec = *(char**)(self + 0x48) + i * 0x2C8;
            if (*(unsigned long*)(sec + 0x40) & 1) {
                unsigned long idx = i * 4;
                *(void**)((char*)lbl_8054DD84 + idx + 0x8600) = (void*)this;
            }
        }
    }
    *(void**)((char*)lbl_8054DD84 + 0x8600) = 0;
}
