// MSSG (script message objects) module (packet D0494): main.dol 0x800BBC48-0x800BBD94.
// Apply: per-element timer countdown over sub20 (removes expired or flagged entries), then applies sub34 entries.
// Reinit: resets the base state and releases both sub-objects.
#include "LyN/lyn.h"

struct OBJ;
struct MDF;

extern float lbl_8054DBB8;                                   // float constant: timer decrement step
extern float lbl_8054F060;                                   // 0.0f

extern "C" void fn_80025170(void* p);                        // sub-object release
extern "C" void fn_80025230(void* p, void* elem);            // apply one sub34 element to sub20
extern "C" void fn_800254D8(void* p, long index);            // remove element at index from sub-object
extern "C" void fn_801210A4(void* self);                     // base state reset

class MSSG {
public:
    MSSG();
    virtual ~MSSG();                                          // slot +0x08 (vf0): deleting destructor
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
    virtual MSSG* vf25(OBJ* b, MDF* d);                       // slot +0x6C (clone factory)

    static MSSG* spo_GetNewMSSGInstance(OBJ* owner, MDF* mdf);
    MSSG* po_GetNewInstance(OBJ* owner, MDF* mdf);
    void Destroy(unsigned long a, unsigned long b);
    MSSG* po_Duplicate(OBJ* owner, unsigned long flags, MDF* mdf);
    static MSSG* p_Callback_LoadMessage(void* ref);
    long Load(OBJ* obj, unsigned long ul, void** pp);
    void Apply();
    void Reinit();

    static void operator delete(void* p);

    char p04[0x0A - 4];
    short kind;                                               // +0x0A
    char p0C[0x18 - 0x0C];
    OBJ* owner;                                               // +0x18
    char p1C[0x20 - 0x1C];
    char sub20[0x14];                                         // +0x20
    char sub34[0x14];                                         // +0x34
};

// Sub-object array header (sub20 / sub34): base pointer, element stride, element count at +0x0C.
struct MSSG_Arr { char* base; unsigned long stride; char p8[4]; long count; char p10[4]; };
// Element of sub20: float timer at +0x04, reference at +0x08.
struct MSSG_Elem { char p0[4]; float t; void* ref; };
// Referenced record: flags at +0x18 (bit 0x2 = flagged for removal).
struct MSSG_Ref { char p0[0x18]; unsigned long flags; };

// NONMATCHING: 97% the constant 0.0f is loaded into f31 at the top of the function (target loads it after li r31,0); logic verified
// 0x800BBC48: countdown pass over sub20 (remove when the timer reaches 0, or when the record is flagged 0x2),
// then apply every sub34 element to sub20 and release sub34.
void MSSG::Apply() {
    MSSG_Arr* a = (MSSG_Arr*)sub20;
    long i = 0;
    float zero = lbl_8054F060;
    for (; i < a->count; i++) {
        MSSG_Elem* e = (MSSG_Elem*)(a->base + i * a->stride);
        if (e->t != zero) {
            e->t = e->t - lbl_8054DBB8;
            if (e->t <= zero) {
                fn_800254D8(sub20, i);
                i--;
                continue;
            }
        }
        MSSG_Ref* r = (MSSG_Ref*)e->ref;
        if (r != 0 && (r->flags & 2) != 0) {
            fn_800254D8(sub20, i);
            i--;
        }
    }
    MSSG_Arr* b = (MSSG_Arr*)sub34;
    for (long j = 0; j < b->count; j++) {
        fn_80025230(sub20, b->base + j * b->stride);
    }
    fn_80025170(sub34);
}

// 0x800BBD58: base state reset, then release both sub-objects.
void MSSG::Reinit() {
    fn_801210A4(this);
    fn_80025170(sub20);
    fn_80025170(sub34);
}
