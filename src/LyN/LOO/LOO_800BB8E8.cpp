// MSSG (script message objects) module (packet D0373): main.dol 0x800BB8E8-0x800BBC08.
//
// MSSG object (0x48 bytes): vtable (lbl_8044B540) at +0x00; virtual slot 0 (+0x08) is the deleting destructor;
// +0x0A s16 kind (2); +0x18 owner OBJ*; +0x20 and +0x34 sub-objects of 0x14 bytes (fn_80025028 init, fn_80025044
// free with flag, fn_80025120 release, fn_80025094 array init of 10 x 0x9c).
//
// The class has no C++ virtuals: with virtuals the constructor stores the vptr before the base call, but the target
// stores it after fn_80120F20. The vptr is stored by hand (lbl_8044B540); the virtual calls go through the
// MSSG_Slots dummy class (slot k at 8 + 4*k) or through an explicit vtable read.
#include "LyN/lyn.h"

struct OBJ;
struct MDF;
struct LOA_tt_Ref { char p0[4]; void* p4; OBJ* owner; };    // +0x04 data pointer, +0x08 owner

class MSSG;

extern char lbl_804A807C[0x480];                             // engine heap (fn_800403C4 = free)
extern char lbl_8044B540[0xF8];                              // MSSG vtable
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

// Virtual slots of MSSG (slot k at vtable +8 + 4*k): slot 0 is the deleting destructor, slot 25 the clone factory.
class MSSG_Slots {
public:
    virtual void vdel(long flag);                             // slot 0: deleting destructor
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual MSSG* vf25(OBJ* b, MDF* d);                       // slot +0x6C (clone factory)
};

class MSSG {
public:
    MSSG();
    ~MSSG();                                                  // deleting variant via operator delete
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    static MSSG* spo_GetNewMSSGInstance(OBJ* owner, MDF* mdf);
    MSSG* po_GetNewInstance(OBJ* owner, MDF* mdf);
    void Destroy(unsigned long a, unsigned long b);
    MSSG* po_Duplicate(OBJ* owner, unsigned long flags, MDF* mdf);
    static MSSG* p_Callback_LoadMessage(LOA_tt_Ref* ref);
    long Load(OBJ* obj, unsigned long ul, void** pp);

    void* vptr;                                               // +0x00 (lbl_8044B540, stored by the ctor)
    char p04[0x0A - 4];
    short kind;                                               // +0x0A
    char p0C[0x18 - 0x0C];
    OBJ* owner;                                               // +0x18
    char p1C[0x20 - 0x1C];
    char sub20[0x14];                                         // +0x20
    char sub34[0x14];                                         // +0x34
};

// 0x800BB8E8: base init, vtable, two sub-objects, kind 2.
MSSG::MSSG() {
    fn_80120F20(this);
    *(void**)this = lbl_8044B540;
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

// NONMATCHING: 99.8% first branch (bne) encoding differs (logic verified)
// 0x800BBA08: release the sub-objects (when b == 0), base release, then delete through the virtual slot.
void MSSG::Destroy(unsigned long a, unsigned long b) {
    if (b == 0) {
        fn_80025120(sub20);
        fn_80025120(sub34);
        fn_80120F5C(this, a, b);
    }
    if (a && this) {
        ((MSSG_Slots*)this)->vdel(1);
    }
}

// 0x800BBA88: destructor (the deleting variant takes the short flag; the target does not reset the vptr).
MSSG::~MSSG() {
    fn_80025044(sub34, -1);
    fn_80025044(sub20, -1);
}

// 0x800BBAF4: clone through the virtual factory (slot 25), then fn_8012107C copies the base state.
MSSG* MSSG::po_Duplicate(OBJ* owner, unsigned long flags, MDF* mdf) {
    MSSG* dst = ((MSSG_Slots*)this)->vf25(owner, mdf);
    fn_8012107C(this, owner, dst, flags);
    return dst;
}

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
            ((MSSG_Slots*)o)->vdel(1);
        }
        return 0;
    }
    fn_801217E8(o, ref->p4);
    return o;
}
