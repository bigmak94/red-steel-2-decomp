// ACT object setup: registers 14 callbacks keyed by (u16 0x0A + N<<16) on lbl_804B2904, engine 0x80185DD4 (packet D0352).
#include "LyN/lyn.h"

struct ACT_Self { char pad[0xA]; unsigned short id; };     // arg0: u16 at 0x0A
typedef void (*ACT_Fn)();
struct ACT_Rec { ACT_Fn fn; unsigned long val; unsigned long zero; };   // 12-byte stack record

extern char lbl_804B2904[0x28];                            // bss object, 0x28 bytes (purpose not identified)
extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_80025B18(void*, unsigned long, void*);
extern "C" void fn_801861C4();
extern "C" void fn_801860D8();
extern "C" void fn_801862B8();
extern "C" void fn_801863B8();
extern "C" void fn_80186488();
extern "C" void fn_80186578();
extern "C" void fn_801867F0();
extern "C" void fn_801866C4();
extern "C" void fn_801868C8();
extern "C" void fn_801869E8();
extern "C" void fn_80186B24();
extern "C" void fn_80186C78();
extern "C" void fn_80186DC8();
extern "C" void fn_80186F64();

// ---- 0x80185DD4
extern "C" void fn_80185DD4(ACT_Self* self) {
    {
        ACT_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801861C4;
        unsigned long v = (unsigned long)self->id + 0x10000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        ACT_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801860D8;
        unsigned long v = (unsigned long)self->id + 0x20000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        ACT_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801862B8;
        unsigned long v = (unsigned long)self->id + 0xA0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        ACT_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801863B8;
        unsigned long v = (unsigned long)self->id + 0xB0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        ACT_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80186488;
        unsigned long v = (unsigned long)self->id + 0x140000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        ACT_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80186578;
        unsigned long v = (unsigned long)self->id + 0x150000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        ACT_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801867F0;
        unsigned long v = (unsigned long)self->id + 0x1E0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        ACT_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801866C4;
        unsigned long v = (unsigned long)self->id + 0x1F0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        ACT_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801868C8;
        unsigned long v = (unsigned long)self->id + 0x200000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        ACT_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_801869E8;
        unsigned long v = (unsigned long)self->id + 0x210000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        ACT_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80186B24;
        unsigned long v = (unsigned long)self->id + 0x280000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        ACT_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80186C78;
        unsigned long v = (unsigned long)self->id + 0x320000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        ACT_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80186DC8;
        unsigned long v = (unsigned long)self->id + 0x330000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        ACT_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_80186F64;
        unsigned long v = (unsigned long)self->id + 0x340000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
}
