// GRID registration: registers 42 callbacks keyed by (u16 0x0A + N<<16) on lbl_804B2904, engine 0x80172D5C (packet D0482).
#include "LyN/lyn.h"

struct GRID_Self { char pad[0xA]; unsigned short id; };    // arg0: u16 at 0x0A
typedef void (*GRID_Fn)();
struct GRID_Rec { GRID_Fn fn; unsigned long val; unsigned long zero; };   // 12-byte stack record

extern char lbl_804B2904[0x28];                            // same callback table as ACT_80185DD4
extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_80025B18(void*, unsigned long, void*);
extern "C" void fn_80173C54();
extern "C" void fn_80173D20();
extern "C" void fn_80173DEC();
extern "C" void fn_80173EF0();
extern "C" void fn_80173FB4();
extern "C" void fn_80174080();
extern "C" void fn_80174144();
extern "C" void fn_80174164();
extern "C" void fn_8017422C();
extern "C" void fn_801742F4();
extern "C" void fn_801743B8();
extern "C" void fn_80174480();
extern "C" void fn_8017454C();
extern "C" void fn_80174618();
extern "C" void fn_80173B88();
extern "C" void fn_80173AC4();
extern "C" void fn_80173A00();
extern "C" void fn_801746E4();
extern "C" void fn_801747B0();
extern "C" void fn_80174878();
extern "C" void fn_80173EB8();
extern "C" void fn_80173610();
extern "C" void fn_80173640();
extern "C" void fn_80173670();
extern "C" void fn_801736A0();
extern "C" void fn_801736D0();
extern "C" void fn_80173700();
extern "C" void fn_80173730();
extern "C" void fn_80173760();
extern "C" void fn_80173790();
extern "C" void fn_801737C0();
extern "C" void fn_801737F0();
extern "C" void fn_80173820();
extern "C" void fn_80173850();
extern "C" void fn_80173880();
extern "C" void fn_801738B0();
extern "C" void fn_801738E0();
extern "C" void fn_80173910();
extern "C" void fn_80173940();
extern "C" void fn_80173970();
extern "C" void fn_801739A0();
extern "C" void fn_801739D0();

// ---- 0x80172D5C
extern "C" void fn_80172D5C(GRID_Self* self) {
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173C54;
        unsigned long v = (unsigned long)self->id + 0x157C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173D20;
        unsigned long v = (unsigned long)self->id + 0x157D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173DEC;
        unsigned long v = (unsigned long)self->id + 0x157E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173EF0;
        unsigned long v = (unsigned long)self->id + 0x157F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173FB4;
        unsigned long v = (unsigned long)self->id + 0x15800000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80174080;
        unsigned long v = (unsigned long)self->id + 0x15810000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80174144;
        unsigned long v = (unsigned long)self->id + 0x15820000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80174164;
        unsigned long v = (unsigned long)self->id + 0x15830000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_8017422C;
        unsigned long v = (unsigned long)self->id + 0x15840000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801742F4;
        unsigned long v = (unsigned long)self->id + 0x15850000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801743B8;
        unsigned long v = (unsigned long)self->id + 0x15860000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80174480;
        unsigned long v = (unsigned long)self->id + 0x15870000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_8017454C;
        unsigned long v = (unsigned long)self->id + 0x15880000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80174618;
        unsigned long v = (unsigned long)self->id + 0x15890000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173B88;
        unsigned long v = (unsigned long)self->id + 0x158A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173AC4;
        unsigned long v = (unsigned long)self->id + 0x158B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173A00;
        unsigned long v = (unsigned long)self->id + 0x158C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801746E4;
        unsigned long v = (unsigned long)self->id + 0x158D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801747B0;
        unsigned long v = (unsigned long)self->id + 0x158E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80174878;
        unsigned long v = (unsigned long)self->id + 0x158F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173EB8;
        unsigned long v = (unsigned long)self->id + 0x15900000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173610;
        unsigned long v = (unsigned long)self->id + 0x15910000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173640;
        unsigned long v = (unsigned long)self->id + 0x15920000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173670;
        unsigned long v = (unsigned long)self->id + 0x15930000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801736A0;
        unsigned long v = (unsigned long)self->id + 0x15940000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801736D0;
        unsigned long v = (unsigned long)self->id + 0x15950000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173700;
        unsigned long v = (unsigned long)self->id + 0x15960000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173730;
        unsigned long v = (unsigned long)self->id + 0x15970000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173760;
        unsigned long v = (unsigned long)self->id + 0x15980000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173790;
        unsigned long v = (unsigned long)self->id + 0x15990000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801737C0;
        unsigned long v = (unsigned long)self->id + 0x159A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801737F0;
        unsigned long v = (unsigned long)self->id + 0x159B0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173820;
        unsigned long v = (unsigned long)self->id + 0x159C0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173850;
        unsigned long v = (unsigned long)self->id + 0x159D0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173880;
        unsigned long v = (unsigned long)self->id + 0x159E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801738B0;
        unsigned long v = (unsigned long)self->id + 0x159F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801738E0;
        unsigned long v = (unsigned long)self->id + 0x15A00000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173910;
        unsigned long v = (unsigned long)self->id + 0x15A10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173940;
        unsigned long v = (unsigned long)self->id + 0x15A20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80173970;
        unsigned long v = (unsigned long)self->id + 0x15A30000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801739A0;
        unsigned long v = (unsigned long)self->id + 0x15A40000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        GRID_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801739D0;
        unsigned long v = (unsigned long)self->id + 0x15A50000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
}
