// MSSG (script message objects) module (packet D0373): main.dol 0x800BB8E8-0x800BBC08.
//
// MSSG object (0x48 bytes): vtable (lbl_8044B540) at +0x00; virtual slot 0 (+0x08) is the deleting destructor;
// +0x0A s16 kind (2); +0x18 owner OBJ*; +0x20 and +0x34 sub-objects of 0x14 bytes (fn_80025028 init, fn_80025044
// free with flag, fn_80025120 release, fn_80025094 array init of 10 x 0x9c).
#include "LyN/lyn.h"

struct OBJ;
struct MDF;
struct LOA_tt_Ref { char p0[4]; void* p4; OBJ* owner; };    // +0x04 data pointer, +0x08 owner

extern char lbl_804A807C[0x480];                             // engine heap (fn_800403C4 = free)
extern void* lbl_8054DD80;                                   // loader data universe

extern "C" void fn_80120F20(void* self);                     // base init
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);   // base release
extern "C" void fn_80025028(void* p);
extern "C" void fn_80025044(void* p, long flag);
extern "C" void fn_80025094(void* p, unsigned long size, unsigned long count, long flag);
extern "C" void fn_80025120(void* p);
extern "C" void fn_800403C4(void* heap, void* p);            // heap free
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);   // pool alloc
extern "C" unsigned long* fn_802CC540(long);                 // current sound context
extern "C" void* __ct__4MSSGFv(void* p);                     // MSSG::MSSG() (returns this)
extern "C" void fn_8012107C(void* self, void* o, void* dst, unsigned long flags);
extern "C" void* fn_8003101C(void* universe, LOA_tt_Ref* ld, unsigned long* len, long a, long b, long c);
extern "C" void* fn_801216E8(void* o, void* rd, void* p4);
extern "C" void fn_801217E8(void* o, void* p4);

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
    static MSSG* p_Callback_LoadMessage(LOA_tt_Ref* ref);
    long Load(OBJ* obj, unsigned long ul, void** pp);

    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    char p04[0x0A - 4];
    short kind;                                               // +0x0A
    char p0C[0x18 - 0x0C];
    OBJ* owner;                                               // +0x18
    char p1C[0x20 - 0x1C];
    char sub20[0x14];                                         // +0x20
    char sub34[0x14];                                         // +0x34
};

// NONMATCHING: 70% the implicit vptr store is emitted before fn_80120F20 and against __vt__4MSSG (target stores lbl_8044B540 after the base init)
// 0x800BB8E8: base init, vtable, two sub-objects, kind 2.
MSSG::MSSG() {
    fn_80120F20(this);
    fn_80025028(sub20);
    fn_80025028(sub34);
    kind = 2;
}

// 0x800BB93C: take the MDF object when given, else allocate one from the engine heap (pool of the current context).
// The OBJ* owner is stored at +0x18; both sub-objects get a 10 x 0x9c array init.
MSSG* MSSG::spo_GetNewMSSGInstance(OBJ* owner, MDF* mdf) {
    MSSG* obj;
    if (mdf != 0) {
        obj = (MSSG*)mdf;
    } else {
        unsigned long* t = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx = t ? t[*(unsigned long*)(heap + 0x388)] : 0;
        void* pool = *(void**)(heap + idx * 0x2c + 0x3c);
        obj = (MSSG*)fn_800400DC(heap, 0x48, pool);
        if (obj) obj = (MSSG*)__ct__4MSSGFv(obj);
    }
    fn_80025094(obj->sub20, 0x9c, 10, 0);
    fn_80025094(obj->sub34, 0x9c, 10, 0);
    obj->owner = owner;
    return obj;
}

// 0x800BB9FC: forwards to spo_GetNewMSSGInstance (tail call).
MSSG* MSSG::po_GetNewInstance(OBJ* owner, MDF* mdf) {
    return spo_GetNewMSSGInstance(owner, mdf);
}

// NONMATCHING: 93% one extra vptr reload in the delete-slot call (logic verified)
// 0x800BBA08: release the sub-objects (when b == 0), base release, then delete through the virtual slot.
void MSSG::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        fn_80025120(sub20);
        fn_80025120(sub34);
        fn_80120F5C(this, a, b);
    }
    if (a && this) {
        void** vt = *(void***)this;
        ((void (*)(MSSG*, long))vt[2])(this, 1);
    }
}

// NONMATCHING: 86% CodeWarrior resets the vptr in the destructor; the target does not (logic verified)
// 0x800BBA88: destructor (virtual slot 0 is this deleting variant).
MSSG::~MSSG() {
    fn_80025044(sub34, -1);
    fn_80025044(sub20, -1);
}

// 0x800BBAF4: clone through the virtual factory (slot 25), then fn_8012107C copies the base state.
MSSG* MSSG::po_Duplicate(OBJ* owner, unsigned long flags, MDF* mdf) {
    MSSG* dst = vf25(owner, mdf);
    fn_8012107C(this, owner, dst, flags);
    return dst;
}

// NONMATCHING: 95% one extra vptr reload in the delete-slot call (logic verified)
// 0x800BBB54: loader callback. Reads the record, creates the object for ref->owner, fills it via fn_801216E8.
MSSG* MSSG::p_Callback_LoadMessage(LOA_tt_Ref* ref) {
    MSSG* o;
    unsigned long len;
    void* rd = fn_8003101C(lbl_8054DD80, ref, &len, 0, 0, -1);
    if (rd == 0) return 0;
    o = spo_GetNewMSSGInstance(ref->owner, 0);
    void* r = fn_801216E8(o, rd, ref->p4);
    if (r == 0) {
        if (o) {
            void** vt = *(void***)o;
            ((void (*)(MSSG*, long))vt[2])(o, 1);
        }
        return 0;
    }
    fn_801217E8(o, ref->p4);
    return o;
}
