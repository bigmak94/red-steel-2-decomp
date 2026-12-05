// MSSG module (packet D0373): main.dol 0x800BBC08-0x800BBC48. Load entry (fn_800312A4 with the MSSG loader callback).
#include "LyN/lyn.h"

struct OBJ;
struct MDF;
struct LOA_tt_Ref { char p0[4]; void* p4; OBJ* owner; };

extern "C" void fn_800312A4(unsigned long, void**, void (*)(LOA_tt_Ref*), OBJ*, long);

class MSSG {
public:
    MSSG();
    virtual ~MSSG();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual MSSG* vf25(OBJ* b, MDF* d);
    static MSSG* spo_GetNewMSSGInstance(OBJ* owner, MDF* mdf);
    MSSG* po_GetNewInstance(OBJ* owner, MDF* mdf);
    void Destroy(unsigned long a, unsigned long b);
    MSSG* po_Duplicate(OBJ* owner, unsigned long flags, MDF* mdf);
    static MSSG* p_Callback_LoadMessage(LOA_tt_Ref* ref);
    long Load(OBJ* obj, unsigned long ul, void** pp);
    static void operator delete(void* p);
    char p04[0x0A - 4];
    short kind;
    char p0C[0x18 - 0x0C];
    OBJ* owner;
    char p1C[0x20 - 0x1C];
    char sub20[0x14];
    char sub34[0x14];
};

// 0x800BBC08: this unused; loads through fn_800312A4 with the MSSG callback (same shape as GBV::Load).
long MSSG::Load(OBJ* obj, unsigned long ul, void** pp) {
    fn_800312A4(ul, pp, (void (*)(LOA_tt_Ref*))&MSSG::p_Callback_LoadMessage, obj, 0);
    return 1;
}
