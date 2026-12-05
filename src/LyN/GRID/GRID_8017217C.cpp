// GRID object: registers its 23 event callbacks on lbl_804B2904, engine 0x8017217C (packet D0429).
// Key = ((0x28A + N) << 16) | GRI id (u16 at +0x0A). Each record is 12 bytes {fn, key, 0}, as in ACT_80185DD4.
#include "LyN/lyn.h"

typedef void (*GRI_Fn)();
struct GRI_Rec { GRI_Fn fn; unsigned long val; unsigned long zero; };
struct GRI_Self { char pad[0xA]; unsigned short id; };     // u16 id at 0x0A

extern char lbl_804B2904[0x28];                            // callback table (bss)
extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_80025B18(void*, unsigned long, void*);
extern "C" void fn_80170D30();
extern "C" void fn_80170E90();
extern "C" void fn_80171084();
extern "C" void fn_801711E8();
extern "C" void fn_801711B0();
extern "C" void fn_80171278();
extern "C" void fn_8017130C();
extern "C" void fn_8017139C();
extern "C" void fn_801714B8();
extern "C" void fn_801715E0();
extern "C" void fn_801716D4();
extern "C" void fn_801717D4();
extern "C" void fn_801718E0();
extern "C" void fn_80171A04();
extern "C" void fn_80171BB4();
extern "C" void fn_80171D18();
extern "C" void fn_80171D50();
extern "C" void fn_80171E4C();
extern "C" void fn_80171E84();
extern "C" void fn_801713DC();
extern "C" void fn_80171ED4();
extern "C" void fn_80171FBC();
extern "C" void fn_801720A4();

// ---- 0x8017217C
extern "C" void fn_8017217C(GRI_Self* self) {
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80170D30;
        unsigned long v = (unsigned long)self->id + 0x28A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80170E90;
        unsigned long v = (unsigned long)self->id + 0x28B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80171084;
        unsigned long v = (unsigned long)self->id + 0x28C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801711E8;
        unsigned long v = (unsigned long)self->id + 0x28D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801711B0;
        unsigned long v = (unsigned long)self->id + 0x28E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80171278;
        unsigned long v = (unsigned long)self->id + 0x28F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_8017130C;
        unsigned long v = (unsigned long)self->id + 0x2900000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_8017139C;
        unsigned long v = (unsigned long)self->id + 0x2910000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801714B8;
        unsigned long v = (unsigned long)self->id + 0x2920000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801715E0;
        unsigned long v = (unsigned long)self->id + 0x2930000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801716D4;
        unsigned long v = (unsigned long)self->id + 0x2940000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801717D4;
        unsigned long v = (unsigned long)self->id + 0x2950000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801718E0;
        unsigned long v = (unsigned long)self->id + 0x2960000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80171A04;
        unsigned long v = (unsigned long)self->id + 0x2970000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80171BB4;
        unsigned long v = (unsigned long)self->id + 0x2980000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80171D18;
        unsigned long v = (unsigned long)self->id + 0x2990000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80171D50;
        unsigned long v = (unsigned long)self->id + 0x29A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80171E4C;
        unsigned long v = (unsigned long)self->id + 0x29B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80171E84;
        unsigned long v = (unsigned long)self->id + 0x29C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801713DC;
        unsigned long v = (unsigned long)self->id + 0x29D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80171ED4;
        unsigned long v = (unsigned long)self->id + 0x29E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80171FBC;
        unsigned long v = (unsigned long)self->id + 0x29F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRI_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801720A4;
        unsigned long v = (unsigned long)self->id + 0x2A00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
}
