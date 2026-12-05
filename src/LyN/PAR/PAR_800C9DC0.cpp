// PAR function-table setup at 0x800C9DC0 (packet D0454): registers 11 callbacks keyed by (u16 0x0A + N<<16) on
// lbl_804B2904 (same registration pattern as ACT_80185DD4). Keys 0xD0000..0x100000 are the PAR natives of
// PAR_800CA028.cpp, 0x640000..0x6A0000 the IFV/PAR natives of the other PAR files.
#include "LyN/lyn.h"

class PAR {
public:
    void* vt;                           // +0x00
    char p04[0x06];
    unsigned short u0A;                 // +0x0A
    char p0C[0x0C];
    void* owner;                        // +0x18
};

extern char lbl_804B2904[0x28];         // bss object (purpose not identified)
extern "C" void* memset(void*, int, unsigned long);
extern "C" void fn_80025B18(void*, unsigned long, void*);

// Natives are only referenced by address: declared as plain functions (the record stores the address).
extern "C" void fn_800CA05C();
extern "C" void fn_800CA29C();
extern "C" void fn_800CA150();
extern "C" void fn_800CA3D4();
extern "C" void fn_800C5188();
extern "C" void IFVSetv__3PARFlP14MTH_tt_Vector3();
extern "C" void IFVGetv__3PARFl();
extern "C" void fn_800C5334();
extern "C" void fn_800C53BC();
extern "C" void fn_800C547C();
extern "C" void fn_800C5518();

struct PAR_Rec { void (*fn)(); unsigned long val; unsigned long zero; };   // 12-byte stack record

// ---- 0x800C9DC0
extern "C" void fn_800C9DC0(PAR* self) {
    {
        PAR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800CA05C;
        unsigned long v = (unsigned long)self->u0A + 0xD0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        PAR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800CA29C;
        unsigned long v = (unsigned long)self->u0A + 0xE0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        PAR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800CA150;
        unsigned long v = (unsigned long)self->u0A + 0xF0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        PAR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800CA3D4;
        unsigned long v = (unsigned long)self->u0A + 0x100000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        PAR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800C5188;
        unsigned long v = (unsigned long)self->u0A + 0x640000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        PAR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = IFVSetv__3PARFlP14MTH_tt_Vector3;
        unsigned long v = (unsigned long)self->u0A + 0x650000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        PAR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = IFVGetv__3PARFl;
        unsigned long v = (unsigned long)self->u0A + 0x660000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        PAR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800C5334;
        unsigned long v = (unsigned long)self->u0A + 0x670000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        PAR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800C53BC;
        unsigned long v = (unsigned long)self->u0A + 0x680000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        PAR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800C547C;
        unsigned long v = (unsigned long)self->u0A + 0x690000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
    {
        PAR_Rec r;
        memset(&r, 0, 0xC);
        r.fn = fn_800C5518;
        unsigned long v = (unsigned long)self->u0A + 0x6A0000;
        r.val = v;
        fn_80025B18(lbl_804B2904, v, &r);
    }
}
