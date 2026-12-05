// SND/SNK (sound instance) playback and positioning, 0x80091928-0x800935A8 (packet D0339): modifier lookups
// (po_GetZde, fn_800919DC), the play / go-stop predicates, Play / Stop / Apply (state machine on PlayerData+0x68),
// the instance creation (fn_80092770), the per-instance position updates (channel / barycenter / multi-object),
// b_ProcessSndPos, b_CanRegisterPlayEvent, DestroyInstanceCallback and the IFV setters / getter.
// Layouts: SNK 0x30 bytes (owner +0x18, LOA refs +0x24/+0x28, PlayerData +0x2C), SNK_tt_PlayerData 0x78 bytes,
// SLib_instance: vtable slot i at 8 + 4*i, x0C = IFV key, x13C/x140/x144 pointers, x148 position, x19C routing mask.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                          // engine heap (alloc fn_80076B78, free fn_800403C4)
extern char lbl_804AC588[0x10];                           // IFVGetv output vector
extern void* lbl_8054DD84;                                // universe (ViD singleton)
extern void* lbl_8054DDD0;                                // SNK play-count table

struct OBJ;
struct SLib;
struct SLib_instance;
struct SLib_tt_Micro;
struct SLib_tt_SoundBank;
struct SLib_routing;
struct SNK;
struct SNK_tt_InstanceRef;
struct SNK_tt_PlayerData;
struct SCR_tt_Trigger_ { char pad[0xe0]; };

extern SLib* lbl_8054E004;

extern "C" void* fn_80076B78(unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                                           // zero a vector
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);       // out = in * s
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" float fn_80032FAC(float f);                                                    // 1/sqrt
extern "C" unsigned long fn_802AE468();                                                   // random u32
extern "C" void* fn_80076DE4(void* vid, void* table, unsigned short type, unsigned long index);
extern "C" long fn_8010B0FC(void* zde, MTH_tt_Vector3* p);
extern "C" void fn_8010C0B8(void* zde, MTH_tt_Vector3* p, float a, float b, float c);
extern "C" long fn_801C828C(SLib* lib, void* inst);
extern "C" long* fn_80025A9C(void* tbl, unsigned long key, long zero);
extern "C" void fn_800258C0(void* p, unsigned long size, unsigned long count, unsigned long zero);
extern "C" void fn_80025884(void* p);
extern "C" void fn_80025B18(void* table, unsigned long key, void* entry);
extern "C" void fn_80096554(unsigned short id, SLib_instance* p, float v);
extern "C" void fn_80096B10(long type, SLib_instance* p, MTH_tt_Vector3* out);
extern "C" void fn_80092754(SLib_instance* p, const MTH_tt_Vector3* v);
extern "C" void fn_800929D8(SLib_instance* p, void* a, void* b, void* c);
extern "C" void fn_80092770(SNK* s, void* file);
extern "C" long fn_80091ED0(SLib_instance* inst);
extern "C" long fn_80091E78(const SNK* s);
extern "C" long fn_80091CC0(const SNK* s);
extern "C" MTH_tt_Vector3* fn_800919DC(const SNK* s, unsigned long id, unsigned long idx, unsigned long flag);

long SND_Setv(long type, SLib_instance* p, MTH_tt_Vector3* v);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);
float f32_RandInter(float lo, float hi);
long SCR_IsValidTrigger_C(SCR_tt_Trigger_* t);
OBJ* SCR_MainActorGet_C(long id);
void SLib_ApplyMicroBalance(SLib_tt_Micro* m, float& w);

// Engine object: flags at +0x14, the modifier table at +0x2C (stride +0x30), translation getter.
struct OBJ {
    char p0[0x14];
    unsigned long f14;
    char p1[0x2c - 0x18];
    char* modTbl;
    unsigned long modStride;
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long start);
    MTH_tt_Vector3* pt_GetTranslation(unsigned long flag);
};

struct ModTbl_ { char p0[0x4c]; unsigned short count; char p1[2]; OBJ** items; };      // +0x4C count, +0x50 items

struct SLib_tt_Micro { char p0[4]; unsigned long x4; };

struct SLib_routing { long u_GetCurrGroupUsage(long id) const; };

struct SCR {
    static unsigned long CallTrigger(SCR_tt_Trigger_* t, unsigned long on);
};

struct SLib_tt_SoundBank {
    unsigned long count;                                   // +0
    void** files;                                          // +4
    void* po_GetFile(unsigned long i) const;
};

typedef void (*SLib_cb)(const SLib_instance* inst, unsigned long ud);

struct SLib_instance {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(const MTH_tt_Vector3* p);             // slot 8 (0x28): SetPosition
    virtual void vf9();
    virtual void vf10(void* a, void* b, void* c);          // slot 10 (0x30)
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
    virtual long vf21();                                   // slot 21 (0x5C)
    char p0[0x0c - 4];
    void* x0c;                                             // +0x0C IFV key
    char p1[0x18 - 0x10];
    unsigned long x18;
    long x1c;
    char p2[0x78 - 0x20];
    long x78;
    char p3[0x13c - 0x7c];
    void* x13c;
    void* x140;
    void* x144;
    MTH_tt_Vector3 x148;
    char p4[0x194 - 0x154];
    float x194;
    char p5[0x19c - 0x198];
    unsigned long x19c;
    void SetChannelPosition(unsigned long ch, const MTH_tt_Vector3* v);
    void SetChannelVolume(unsigned long ch, long vol);
};

class SLib {
public:
    virtual void vs0();
    virtual void vs1();
    virtual void vs2();
    virtual SLib_instance* vs3(void* file, unsigned long id, SLib_cb cb, unsigned long ud1, unsigned long ud2);
    virtual void vs4(SLib_instance* inst);
    virtual void vs5(SLib_instance* inst, long flag);
    char p0[0x9d0 - 4];
    float dt;                                              // +0x9D0 frame time
    char p1[0xa3c - 0x9d4];
    SLib_routing* a3c;                                     // +0xA3C
    unsigned long GetOutputFromRouting(unsigned long mask);
    SLib_tt_Micro* GetNextActiveMicro(long& cursor);
    MTH_tt_Vector3* pt_GetMicroOrientation(long id);
    static float fGetfVolFromiVol(long v);
};

struct SNK_tt_InstanceRef {
    SLib_instance* inst;                                   // +0
    MTH_tt_Vector3 pos;                                    // +4
    SNK_tt_InstanceRef* next;                              // +0x10
};

struct SNK_tt_Entry { unsigned long n; unsigned long* a4; unsigned long* a8; };   // 12 bytes

struct SNK_tt_PlayerData {
    unsigned long w00;                                     // +0x00 low byte = mode, bit 8 inverts the result
    unsigned long f04;
    unsigned long f08;
    SCR_tt_Trigger_* blk0c;
    float f10;
    SCR_tt_Trigger_* blk14;
    unsigned short s18;
    unsigned short s1a;
    unsigned long w1c;
    unsigned long w20;                                     // +0x20 low byte = mode, bit 8 inverts
    unsigned long f24;
    unsigned long f28;
    SCR_tt_Trigger_* blk2c;
    float f30;
    SCR_tt_Trigger_* blk34;
    unsigned short s38;
    unsigned short s3a;
    long i3c;
    long i40;
    unsigned long n44;
    unsigned long* arr48;
    unsigned long* arr4c;
    SNK_tt_Entry* arr50;
    unsigned long w54;
    unsigned long w58;
    unsigned long w5c;
    SNK_tt_InstanceRef* list60;
    unsigned long w64;
    unsigned long w68;                                     // state
    float f6c;
    float f70;
    unsigned short s74;
    unsigned short s76;
};

struct SNK {
    char pad0[0x18];
    OBJ* owner;                                            // +0x18
    char pad1[0x24 - 0x1c];
    SLib_tt_SoundBank* p24;                                // +0x24 LOA ref (sound bank)
    void* p28;                                             // +0x28 LOA ref (single file)
    SNK_tt_PlayerData* d;                                  // +0x2C

    void Play();
    void Stop();
    void Apply();
    long b_GetGoPlay() const;
    void* po_GetZde(unsigned long id) const;
    void SetOneObjectByChannelPosition(SNK_tt_InstanceRef* r) const;
    void SetMultiObjectByChannelPosition(SNK_tt_InstanceRef* r) const;
    void SetBarycenterPosition(SNK_tt_InstanceRef* r, unsigned long flag) const;
    long b_ProcessSndPos(const unsigned long* a, const long* b, unsigned long n, MTH_tt_Vector3* out, float* w,
                         const SLib_tt_Micro* micro, unsigned long ul) const;
    static long b_CanRegisterPlayEvent(const SNK* s);
    static void DestroyInstanceCallback(const SLib_instance* inst, unsigned long ud);
    void IFVSetv(long id, MTH_tt_Vector3* v);
    MTH_tt_Vector3* IFVGetv(long id);
    void IFVSetf(long id, float v);
};

// 0x80091928  SNK::po_GetZde(unsigned long) const: the id-th modifier of type 0x13 on the owner, read from the
// owner's table (stride +0x30). Returns 0 for id -1 or when there is no such modifier.
// NONMATCHING: 86.0% modifier-walk loop and load order differ
void* SNK::po_GetZde(unsigned long id) const {
    if (id == 0xFFFFFFFF) return 0;
    OBJ* o = owner;
    unsigned long idx = o->u32_ModifierFindByType(0x13, 0xFFFFFFFF);
    unsigned long i = 0;
    while (i != id) {
        if (idx == 0xFFFFFFFF) return 0;
        i++;
        idx = o->u32_ModifierFindByType(0x13, idx);
    }
    if (idx == 0xFFFFFFFF) return 0;
    return (void*)*(unsigned long*)(o->modTbl + idx * o->modStride);
}

// 0x800919DC  id < 4: main actor translation (flag: actor must have bit 0x8); 0x64..0xC7: micro orientation;
// otherwise id is an OBJ* whose translation is returned, or that of the modifier table entry idx.
// NONMATCHING: 78.1% branch order of the id ranges differs
MTH_tt_Vector3* fn_800919DC(const SNK* s, unsigned long id, unsigned long idx, unsigned long flag) {
    (void)s;
    if (id == 0xFFFFFFFF) return 0;
    if (id < 0x64) {
        if (id >= 4) return 0;
        OBJ* a = SCR_MainActorGet_C(id);
        if (!a) return 0;
        if (flag && !(a->f14 & 0x8)) return 0;
        return a->pt_GetTranslation(1);
    }
    if (id <= 0xC7) return lbl_8054E004->pt_GetMicroOrientation(id - 0x64);
    OBJ* o = (OBJ*)id;
    if (flag && !(o->f14 & 0x8)) return 0;
    if (idx != 0xFFFFFFFF) {
        ModTbl_* m = (ModTbl_*)fn_80076DE4(lbl_8054DD84, (char*)o + 0x2c, 6, 0);
        unsigned short i = (unsigned short)idx;
        OBJ* sub = (i < m->count) ? m->items[i] : 0;
        if (sub) return sub->pt_GetTranslation(1);
    }
    return o->pt_GetTranslation(1);
}

// 0x80091B10  SNK::b_GetGoPlay() const: mode (w00 low byte) decides; bit 8 of w00 inverts the value.
// NONMATCHING: 62.3% mode chain layout and shared epilogue differ
long SNK::b_GetGoPlay() const {
    SNK_tt_PlayerData* dd = d;
    unsigned long mode = dd->w00 & 0xff;
    unsigned long r = 0;
    if (mode == 4) return 1;
    if (mode == 5) {
        if (dd->w54 == 0) return 0;
        return 1;
    }
    if (mode == 6) {
        if (dd->w54 == 0) return 0;
        return 1;
    }
    if (mode == 3) {
        if (dd->s74 != 0) return 0;
        return 1;
    }
    if (mode == 2) {
        if (!SCR_IsValidTrigger_C(dd->blk0c)) return 0;
        r = SCR::CallTrigger(dd->blk0c, 1);
    } else if (mode == 1) {
        void* zde = po_GetZde(dd->f04);
        MTH_tt_Vector3* p = fn_800919DC(this, dd->f08, 0xFFFFFFFF, 0);
        if (!zde || !p) return 0;
        r = fn_8010B0FC(zde, p);
    } else if (mode == 7) {
        SLib_routing* rt = lbl_8054E004->a3c;
        r = rt ? (rt->u_GetCurrGroupUsage(dd->f04) != 0) : 0;
    } else {
        return 0;
    }
    if (dd->w00 & 0x100) r = (r == 0);
    return r;
}

// 0x80091CC0  b_GetGoStop: the same predicate on the stop side (mode in w20, ids f24/f28, trigger blk2c).
// NONMATCHING: 61.6% mode chain layout and shared epilogue differ
extern "C" long fn_80091CC0(const SNK* s) {
    SNK_tt_PlayerData* dd = s->d;
    unsigned long mode = dd->w20 & 0xff;
    unsigned long r = 0;
    if (mode == 4) return 1;
    if (mode == 5) {
        if (dd->w58 == 0) return 0;
        return 1;
    }
    if (mode == 6) {
        if (dd->w58 == 0) return 0;
        return 1;
    }
    if (mode == 3) {
        if (dd->s76 != 0) return 0;
        return 1;
    }
    if (mode == 2) {
        if (!dd->blk2c) return 0;
        if (!SCR_IsValidTrigger_C(dd->blk2c)) return 0;
        r = SCR::CallTrigger(dd->blk2c, 1);
    } else if (mode == 1) {
        void* zde = s->po_GetZde(dd->f24);
        MTH_tt_Vector3* p = fn_800919DC(s, dd->f28, 0xFFFFFFFF, 0);
        if (!zde || !p) return 0;
        r = fn_8010B0FC(zde, p);
    } else if (mode == 7) {
        SLib_routing* rt = lbl_8054E004->a3c;
        r = rt ? (rt->u_GetCurrGroupUsage(dd->f24) != 0) : 0;
    } else {
        return 0;
    }
    if (dd->w20 & 0x100) r = (r == 0);
    return r;
}

// 0x80091E78  b_IsPlaying: any instance of the list is still active (fn_80091ED0 != 0).
extern "C" long fn_80091E78(const SNK* s) {
    SNK_tt_InstanceRef* n = s->d->list60;
    while (n) {
        if (fn_80091ED0(n->inst)) return 1;
        n = n->next;
    }
    return 0;
}

// 0x80091ED0  instance activity: 4 if x1C is set, 1 if x194 is nonzero or the state x18 is 1, else virtual 21.
// NONMATCHING: 89.0% constant load order and an extra blr after the tail call
extern "C" long fn_80091ED0(SLib_instance* i) {
    if (i->x1c != 0) return 4;
    if (i->x194 != 0.0f) return 1;
    if (i->x18 == 1) return 1;
    return i->vf21();
}

// 0x80091F20  empty function
extern "C" void fn_80091F20() {}

// 0x80091F24  SNK::Play(): drops the finished instances of the list, then creates the new ones while
// w64 < w1c (from the LOA ref p28, or from each file of the sound bank p24).
// NONMATCHING: 99.7% register allocation in the play loop
void SNK::Play() {
    SNK_tt_InstanceRef* prev = 0;
    SNK_tt_InstanceRef* n = d->list60;
    while (n) {
        if (fn_80091ED0(n->inst)) {
            prev = n;
            n = n->next;
            continue;
        }
        lbl_8054E004->vs4(n->inst);
        SNK_tt_InstanceRef* dead = n;
        n = n->next;
        if (prev) prev->next = n;
        if (d->list60 == dead) d->list60 = n;
        fn_800403C4(lbl_804A807C, dead);
        d->w64--;
    }
    if (d->w64 < d->w1c) {
        if (d->blk14 && SCR_IsValidTrigger_C(d->blk14)) SCR::CallTrigger(d->blk14, 1);
        if (p28) {
            fn_80092770(this, p28);
        } else if (p24) {
            for (unsigned long i = 0; i < p24->count; i++) {
                if (p24->po_GetFile(i)) fn_80092770(this, p24->po_GetFile(i));
            }
        }
    }
}

// 0x80092080  SLib_tt_SoundBank::po_GetFile(unsigned long) const
void* SLib_tt_SoundBank::po_GetFile(unsigned long i) const {
    if (i < count) return files[i];
    return 0;
}

// 0x800920A4  SNK::Stop(): trigger blk34, then the list is emptied (each live instance gets vs5(inst, 1)).
// NONMATCHING: 89.8% list pop loop layout differs
void SNK::Stop() {
    if (d->blk34 && SCR_IsValidTrigger_C(d->blk34)) SCR::CallTrigger(d->blk34, 1);
    while (d->list60) {
        SNK_tt_InstanceRef* n = d->list60;
        if (n->inst) lbl_8054E004->vs5(n->inst, 1);
        d->list60 = n->next;
        fn_800403C4(lbl_804A807C, n);
    }
    d->w64 = 0;
}

// 0x80092154  SNK::Apply(): state machine on PlayerData+0x68 (jump table over states 0..7), then the per-instance
// position update for every instance of the list.
// NONMATCHING: 69.2% state switch and per-node update layout (jump table, shared epilogue)
void SNK::Apply() {
    SNK_tt_PlayerData* dd = d;
    if (!dd) return;
    unsigned long state = dd->w68;
    if (state <= 7) {
        switch (state) {
        case 0: {
            unsigned long mode = dd->w00 & 0xff;
            if (mode == 0) {
                dd->w68 = 4;
                break;
            }
            dd->w68 = 1;
            unsigned long type = (dd->w00 >> 16) & 0xff;
            if (type == 2) {
                if (!b_CanRegisterPlayEvent(this)) dd->w68 = 7;
            } else if (type == 1 || type == 3) {
                if (dd->s74 >= dd->s18) dd->w68 = 7;
            }
            break;
        }
        case 1:
            if (b_GetGoPlay()) {
                dd->f6c += lbl_8054E004->dt;
                if (dd->f6c >= dd->f10) {
                    Play();
                    dd->s74++;
                    dd->w68 = ((dd->w20 & 0xff) == 0) ? 2 : 3;
                    dd->f70 = 0.0f;
                }
            } else {
                dd->f6c = 0.0f;
            }
            break;
        case 2:
            if (!fn_80091E78(this)) {
                dd->w68 = 5;
                break;
            }
            if ((dd->w00 & 0xff) == 1) {
                if (b_GetGoPlay()) {
                    dd->f6c += lbl_8054E004->dt;
                    if (dd->f6c >= dd->f10) Play();
                } else {
                    dd->f6c = 0.0f;
                }
            }
            break;
        case 3:
            if ((dd->w00 & 0xff) == 1) {
                if (b_GetGoPlay()) {
                    dd->f6c += lbl_8054E004->dt;
                    if (dd->f6c >= dd->f10) Play();
                } else {
                    dd->f6c = 0.0f;
                }
            }
            if (!fn_80091E78(this)) {
                dd->w68 = 5;
            } else if (fn_80091CC0(this)) {
                dd->f70 += lbl_8054E004->dt;
                if (dd->f70 >= dd->f30) {
                    Stop();
                    dd->s76++;
                    dd->w68 = 5;
                }
            } else {
                dd->f70 = 0.0f;
            }
            break;
        case 4: {
            unsigned long mode = dd->w00 & 0xff;
            if ((mode - 4) <= 3 || (mode - 1) <= 1) {
                dd->w68 = 6;
                unsigned long type = (dd->w00 >> 16) & 0xff;
                if (type == 1 || type == 3) {
                    if (dd->s74 >= dd->s18) dd->w68 = 7;
                } else if (type == 2) {
                    if (!b_CanRegisterPlayEvent(this)) dd->w68 = 7;
                }
            } else {
                dd->w68 = 4;
            }
            break;
        }
        case 5:
            if ((dd->w00 & 0xff) == 4) {
                dd->w68 = 1;
            } else if (!b_GetGoPlay()) {
                dd->w68 = 1;
            }
            break;
        default:  // 6 and 7: drop every instance
            while (dd->list60) {
                SNK_tt_InstanceRef* n = dd->list60;
                if (n->inst && fn_801C828C(lbl_8054E004, n->inst)) lbl_8054E004->vs4(n->inst);
                dd->list60 = n->next;
                fn_800403C4(lbl_804A807C, n);
            }
            dd->w64 = 0;
            break;
        }
    }
    if (state != 0) d->w54 = 0;

    SNK_tt_InstanceRef* prev = 0;
    SNK_tt_InstanceRef* n = d->list60;
    while (n) {
        if (!fn_80091ED0(n->inst)) {
            lbl_8054E004->vs4(n->inst);
            SNK_tt_InstanceRef* dead = n;
            n = n->next;
            if (prev) prev->next = n;
            if (d->list60 == dead) d->list60 = n;
            fn_800403C4(lbl_804A807C, dead);
            d->w64--;
            continue;
        }
        unsigned long mode = d->s38;
        if (mode == 2) {
            MTH_tt_Vector3* v = fn_800919DC(this, d->i3c, d->i40, 0);
            if (v) n->pos = *v;
            else fn_8001594C(&n->pos);
            n->inst->vf8(&n->pos);
        } else if (mode == 1) {
            MTH_tt_Vector3 t;
            MTH_tt_Vector3* tr = owner->pt_GetTranslation(1);
            MTH_Vec3Add(&t, &n->pos, tr);
            n->inst->vf8(&t);
        } else if (mode == 3) {
            SetBarycenterPosition(n, 0);
        } else if (mode == 4) {
            SetBarycenterPosition(n, 1);
        } else if (mode == 5) {
            SetOneObjectByChannelPosition(n);
        } else if (mode == 6) {
            SetMultiObjectByChannelPosition(n);
        }
        prev = n;
        n = n->next;
    }
}

// 0x80092754  SLib_instance::SetPosition-like copy of the vector to x148, clears x144.
extern "C" void fn_80092754(SLib_instance* p, const MTH_tt_Vector3* v) {
    register const MTH_tt_Vector3* s = v;
    register MTH_tt_Vector3* dst = &p->x148;
    register float a, b;
    asm {
        psq_l a, 0(s), 0, 0
        psq_l b, 8(s), 1, 0
        psq_st a, 0(dst), 0, 0
        psq_st b, 8(dst), 1, 0
    }
    p->x144 = 0;
}

// 0x80092770  create one instance of the file on the sound library (vs3, callback DestroyInstanceCallback),
// link it into the list, then place it according to the mode s38.
// NONMATCHING: 93.8% block order of the kind dispatch
extern "C" void fn_80092770(SNK* s, void* file) {
    SLib_instance* inst = lbl_8054E004->vs3(file, 0x22, &SNK::DestroyInstanceCallback,
                                            (unsigned long)s, (unsigned long)s);
    if (!inst) return;
    SNK_tt_PlayerData* dd = s->d;
    dd->w64++;
    SNK_tt_InstanceRef* ref = (SNK_tt_InstanceRef*)fn_80076B78(0x14);
    ref->inst = inst;
    ref->next = dd->list60;
    dd->list60 = ref;
    inst->vf10(s->owner, s->owner, s->owner);
    dd = s->d;
    if (dd->s38 == 2) {
        MTH_tt_Vector3* v = fn_800919DC(s, dd->i3c, dd->i40, 0);
        if (v) ref->pos = *v;
        else fn_8001594C(&ref->pos);
        inst->vf8(&ref->pos);
    } else if (dd->s38 == 1) {
        float rx = f32_RandInter(0.0f, 1.0f);
        float ry = f32_RandInter(0.0f, 1.0f);
        float rz = f32_RandInter(0.0f, 1.0f);
        void* zde = s->po_GetZde(dd->i3c);
        fn_8001594C(&ref->pos);
        if (zde) fn_8010C0B8(zde, &ref->pos, rx, ry, rz);
        inst->vf8(&ref->pos);
        MTH_tt_Vector3* tr = s->owner->pt_GetTranslation(1);
        fn_80010CE0(&ref->pos, &ref->pos, tr);
    } else if (dd->s38 == 3) {
        s->SetBarycenterPosition(ref, 0);
    } else if (dd->s38 == 4) {
        s->SetBarycenterPosition(ref, 1);
    } else if (dd->s38 == 5) {
        s->SetOneObjectByChannelPosition(ref);
    } else if (dd->s38 == 6) {
        s->SetMultiObjectByChannelPosition(ref);
    }
}

// 0x800929D8  three stores into the instance (x13C, x144, x140)
extern "C" void fn_800929D8(SLib_instance* p, void* a, void* b, void* c) {
    p->x13c = a;
    p->x144 = b;
    p->x140 = c;
}

// 0x800929E8  f32_RandInter(lo, hi): lo + (u32 / 32767) * (hi - lo)
// NONMATCHING: 89.5% u32 to float conversion and saved registers differ
float f32_RandInter(float lo, float hi) {
    float span = hi - lo;
    float r = (float)fn_802AE468() / 32767.0f;
    return r * span + lo;
}

// 0x80092A64  place every channel of the instance on the object's translation (one object)
// NONMATCHING: 82.3% loop register allocation and call order
void SNK::SetOneObjectByChannelPosition(SNK_tt_InstanceRef* r) const {
    MTH_tt_Vector3* t = owner->pt_GetTranslation(1);
    r->pos = *t;
    r->inst->vf8(&r->pos);
    for (unsigned long i = 0; i < d->n44; i++) {
        MTH_tt_Vector3* p = fn_800919DC(this, d->arr48[i], 0xFFFFFFFF, d->s3a & 1);
        if (p) r->inst->SetChannelPosition(d->arr4c[i], p);
    }
}

// 0x80092B2C  per channel: the micro list of the routing mask gives the weighted position (b_ProcessSndPos)
// NONMATCHING: 77.8% micro loop and float accumulation order differ
void SNK::SetMultiObjectByChannelPosition(SNK_tt_InstanceRef* r) const {
    for (unsigned long ch = 0; ch < d->n44; ch++) {
        long cursor = 0;
        unsigned long routing = lbl_8054E004->GetOutputFromRouting(r->inst->x19c);
        SLib_tt_Micro* micro = lbl_8054E004->GetNextActiveMicro(cursor);
        MTH_tt_Vector3 acc;
        fn_8001594C(&acc);
        float sumW = 0.0f;
        long ret = 0;
        while (micro) {
            if (routing & (1UL << micro->x4)) {
                SNK_tt_Entry* e = &d->arr50[ch];
                MTH_tt_Vector3 v;
                float w;
                ret = b_ProcessSndPos(e->a4, (const long*)e->a8, e->n, &v, &w, micro, 1);
                if (!ret) break;
                SLib_ApplyMicroBalance(micro, w);
                MTH_Vec3AddScaleEqual(&acc, &v, w);
                sumW += w;
            }
            micro = lbl_8054E004->GetNextActiveMicro(cursor);
        }
        MTH_tt_Vector3* tr = owner->pt_GetTranslation(1);
        MTH_tt_Vector3 tmp = *tr;
        unsigned long chan = d->arr4c[ch];
        if (ret) {
            if (sumW != 0.0f) {
                fn_80015FD4(&acc, &acc, 1.0f / sumW);
                tmp = acc;
            }
        } else {
            r->inst->SetChannelVolume(chan, -10000);
        }
        r->inst->SetChannelPosition(chan, &tmp);
    }
    MTH_tt_Vector3* tr = owner->pt_GetTranslation(1);
    r->pos = *tr;
    r->inst->vf8(&r->pos);
}

// 0x80092D68  a += b * s (x, y paired, z single)
void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s) {
    register MTH_tt_Vector3* pa = a;
    register const MTH_tt_Vector3* pb = b;
    register float sc = s;
    register float xy, bxy, az, bz;
    asm {
        psq_l xy, 0(pa), 0, 0
        psq_l bxy, 0(pb), 0, 0
        lfs az, 8(pa)
        lfs bz, 8(pb)
        ps_madds0 xy, bxy, sc, xy
        fmadds az, bz, sc, az
        psq_st xy, 0(pa), 0, 0
        stfs az, 8(pa)
    }
}

// 0x80092D8C  barycenter of the micro list: one weighted position for the whole instance
// NONMATCHING: 94.6% register allocation in the micro loop
void SNK::SetBarycenterPosition(SNK_tt_InstanceRef* r, unsigned long flag) const {
    long cursor = 0;
    unsigned long routing = lbl_8054E004->GetOutputFromRouting(r->inst->x19c);
    SLib_tt_Micro* micro = lbl_8054E004->GetNextActiveMicro(cursor);
    MTH_tt_Vector3 acc;
    fn_8001594C(&acc);
    unsigned long cnt = 0;
    float sumW = 0.0f;
    while (micro) {
        if (routing & (1UL << micro->x4)) {
            MTH_tt_Vector3 v;
            float w;
            cnt = b_ProcessSndPos(d->arr48, (const long*)d->arr4c, d->n44, &v, &w, micro, flag);
            SLib_ApplyMicroBalance(micro, w);
            MTH_Vec3AddScaleEqual(&acc, &v, w);
            sumW += w;
        }
        micro = lbl_8054E004->GetNextActiveMicro(cursor);
    }
    if (cnt != 0 && sumW != 0.0f) {
        fn_80015FD4(&acc, &acc, 1.0f / sumW);
        MTH_tt_Vector3* tr = owner->pt_GetTranslation(1);
        fn_80010CE0(&r->pos, &acc, tr);
        r->inst->vf8(&acc);
    } else {
        MTH_tt_Vector3* tr = owner->pt_GetTranslation(1);
        r->pos = *tr;
        r->inst->vf8(&r->pos);
        if (cnt == 0) r->inst->x78 -= 0x2710;
    }
}

// 0x80092F44  weighted sum of the channel positions for one micro: out = orient + (sum of directions); w = 1/|out-orient|
// NONMATCHING: 59.8% min/max fsel chain and normalisation tail (double constants) not reproduced
long SNK::b_ProcessSndPos(const unsigned long* a, const long* b, unsigned long n, MTH_tt_Vector3* out, float* w,
                          const SLib_tt_Micro* micro, unsigned long ul) const {
    const float eps = 0.00001f;
    *w = 0.0f;
    fn_8001594C(out);
    MTH_tt_Vector3* orient = lbl_8054E004->pt_GetMicroOrientation(micro->x4);
    MTH_tt_Vector3 acc;
    fn_8001594C(&acc);
    float sumW = 0.0f;
    float minD = 1000000.0f;
    float maxW = 0.0f;
    unsigned long cnt = 0;
    for (unsigned long i = 0; i < n; i++) {
        MTH_tt_Vector3* p = fn_800919DC(this, a[i], 0xFFFFFFFF, d->s3a & 1);
        if (!p) continue;
        MTH_tt_Vector3 diff;
        fn_80010CE0(&diff, p, orient);
        float dist = PSVECMag(&diff);
        minD = (dist - minD >= 0.0f) ? minD : dist;
        float inv = (dist >= eps) ? 1.0f / dist : 100000.0f;
        float ww = inv * inv;
        maxW = (maxW - ww >= 0.0f) ? maxW : ww;
        float vol = SLib::fGetfVolFromiVol(b[i]);
        ww = ww * vol;
        MTH_Vec3AddScaleEqual(&acc, p, ww);
        sumW += ww;
        cnt++;
    }
    if (cnt == 0) return 0;
    fn_80015FD4(&acc, &acc, 1.0f / sumW);
    *out = acc;
    MTH_tt_Vector3 dv;
    fn_80010CE0(&dv, out, orient);
    float mag = PSVECMag(&dv);
    *w = (mag >= eps) ? 1.0f / mag : 100000.0f;
    if (!ul) return 1;
    if (n <= 1) return 1;
    float c2 = (maxW - eps >= 0.0f) ? eps : maxW;
    float c3 = (eps - minD >= 0.0f) ? eps : minD;
    float t = 1.0f / c2;
    if (t > 0.0f) fn_80032FAC(t);
    MTH_tt_Vector3 dv2;
    fn_80010CE0(&dv2, out, orient);
    float l2 = dv2.x * dv2.x + dv2.y * dv2.y + dv2.z * dv2.z;
    if (l2 != 0.0f) fn_80015FD4(&dv2, &dv2, fn_80032FAC(l2));
    else fn_8001594C(&dv2);
    fn_80015FD4(&dv2, &dv2, c3);
    MTH_Vec3Add(out, orient, &dv2);
    return 1;
}

// 0x80093228  SNK::b_CanRegisterPlayEvent(const SNK*) (static): the play count of this key is below the limit s18
// NONMATCHING: 84.5% table creation branch and register layout differ
long SNK::b_CanRegisterPlayEvent(const SNK* s) {
    SNK_tt_PlayerData* dd = s->d;
    if (!dd) return 0;
    unsigned long cnt = dd->s74;
    if (lbl_8054DDD0) {
        long* e = fn_80025A9C(lbl_8054DDD0, dd->w5c, 0);
        if (e) cnt += *e;
    } else {
        void* tbl = fn_80076B78(0x1c);
        if (tbl) fn_80025884(tbl);
        lbl_8054DDD0 = tbl;
        fn_800258C0(lbl_8054DDD0, 4, 10, 1);
    }
    fn_80025B18(lbl_8054DDD0, dd->w5c, &cnt);
    return (dd->s18 >= cnt);
}

// 0x800932F4  SNK::DestroyInstanceCallback(const SLib_instance*, unsigned long) (static): unlink and free the node
// of this instance from the list of the SNK given as ud.
// NONMATCHING: 94.0% unlink loop register allocation
void SNK::DestroyInstanceCallback(const SLib_instance* inst, unsigned long ud) {
    SNK* s = (SNK*)ud;
    SNK_tt_PlayerData* dd = s->d;
    if (!dd) return;
    SNK_tt_InstanceRef* prev = 0;
    SNK_tt_InstanceRef* n = dd->list60;
    while (n) {
        SNK_tt_InstanceRef* freed = 0;
        if (n->inst == inst) {
            if (prev) prev->next = n->next;
            if (s->d->list60 == n) s->d->list60 = n->next;
            freed = n;
        } else {
            prev = n;
        }
        SNK_tt_InstanceRef* next = n->next;
        if (freed) {
            fn_800403C4(lbl_804A807C, freed);
            s->d->w64--;
        }
        n = next;
    }
}

// 0x800933AC  IFVSetv: sets the vector variable id on every instance of the type (id >> 16) of the sound bank
// NONMATCHING: 91.7% list walk layout
void SNK::IFVSetv(long id, MTH_tt_Vector3* v) {
    if (!d) return;
    unsigned long type = (unsigned long)id >> 16;
    if (p24 && type < p24->count) {
        for (SNK_tt_InstanceRef* n = d->list60; n; n = n->next) {
            if (n->inst->x0c == p24->files[type]) {
                SND_Setv((unsigned short)id, n->inst, v);
                return;
            }
        }
    } else {
        for (SNK_tt_InstanceRef* n = d->list60; n; n = n->next) {
            if (n->inst) SND_Setv((unsigned short)id, n->inst, v);
        }
    }
}

// 0x80093478  IFVGetv: the vector variable id of the first instance of the list (0 if there is none)
// NONMATCHING: 90.9% static buffer address load order
MTH_tt_Vector3* SNK::IFVGetv(long id) {
    if (!d) return 0;
    if (!d->list60) return 0;
    fn_80096B10((unsigned short)id, d->list60->inst, (MTH_tt_Vector3*)lbl_804AC588);
    return (MTH_tt_Vector3*)lbl_804AC588;
}

// 0x800934D4  IFVSetf: the float variable id, same walk as IFVSetv
// NONMATCHING: 97.3% list walk layout
void SNK::IFVSetf(long id, float v) {
    if (!d) return;
    unsigned long type = (unsigned long)id >> 16;
    if (p24 && type < p24->count) {
        for (SNK_tt_InstanceRef* n = d->list60; n; n = n->next) {
            if (n->inst->x0c == p24->files[type]) {
                fn_80096554((unsigned short)id, n->inst, v);
                return;
            }
        }
    } else {
        for (SNK_tt_InstanceRef* n = d->list60; n; n = n->next) {
            if (n->inst) fn_80096554((unsigned short)id, n->inst, v);
        }
    }
}
