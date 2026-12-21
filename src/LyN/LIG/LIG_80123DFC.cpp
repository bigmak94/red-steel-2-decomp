// LIG (light) natives and the SNF (sound neighbourhood) class. Packet D0435: 80123DFC..80124B78.
#pragma pool_data on
#include "LyN/lyn.h"

// LIG object (raw offsets): 0xD8 type byte, 0xE0 colour long, 0xE4 flag byte, 0xF0 pointer to a LIG_Sub_.
struct LIG {
    char p0[0xd8];
    unsigned char type;           // 0xD8
    char pd9[0xe0 - 0xd9];
    long color;                   // 0xE0
    unsigned char flags;          // 0xE4
    char pe5[0xf0 - 0xe5];
    char* f0;                     // 0xF0
};
struct LIG_Sub_ { char p0[0x44]; long f44; char p48[4]; long f4c; };

struct Universe_ { char pad[0x0c]; void* x0c; };
extern Universe_* lbl_8054DD84;                                   // universe (pool owner)
extern void* lbl_8054DDF0;                                        // engine state pointer; the LIG slots are at +0x20000
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);   // ViD::po_ModifierGetByType in R4
extern "C" long fn_8007E2C0();                                    // pop long
extern "C" void fn_8007E434(long v);                              // push long
extern "C" char* fn_8010EA98(long id);

// Takes the current LIG of the slot pair at lbl_8054DDF0 + 0x2380C: a handle (bit 0) is resolved through one of two
// pools (bit 16 selects the universe pool), then the pending slot (+0x3810) becomes current. Result in dst.
#define LIG_SLOT_TAKE(dst) {     char* s_ = (char*)lbl_8054DDF0 + 0x20000;     unsigned long v_ = *(unsigned long*)(s_ + 0x380c);     if (v_ & 1) {         if (v_ & 0x10000) {             *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));         } else {             *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));         }     }     dst = *(void**)((char*)lbl_8054DDF0 + 0x2380c);     *(void**)((char*)lbl_8054DDF0 + 0x2380c) = *(void**)((char*)lbl_8054DDF0 + 0x23810); }

void LIG_ColorSet_C(LIG* l, long c) {
    l->color = c;
}

extern "C" char* fn_80123E04(char* pc) {
    void* t;
    LIG_SLOT_TAKE(t);
    LIG* l = (LIG*)t;
    LIG_ColorSet_C(l, fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_80123ED4(char* pc) {
    void* t;
    LIG_SLOT_TAKE(t);
    fn_8007E434(((LIG*)t)->type);
    return pc + 4;
}

extern "C" char* fn_80123FA4(char* pc) {
    void* t;
    LIG_SLOT_TAKE(t);
    fn_8007E434(((LIG*)t)->flags);
    return pc + 4;
}

extern "C" void fn_80124074(LIG* l, long a, long b);

extern "C" char* fn_80124098(char* pc) {
    void* t;
    LIG_SLOT_TAKE(t);
    LIG* l = (LIG*)t;
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_80124074(l, a, b);
    return pc + 4;
}

extern "C" char* fn_8012417C(char* pc) {
    char* o = fn_8010EA98(3);
    *(unsigned char*)(o + 0xf0) = (unsigned char)fn_8007E2C0();
    return pc + 4;
}

extern "C" char* fn_801241C0(char* pc) {
    fn_8007E434(*(unsigned char*)(fn_8010EA98(3) + 0xf0));
    return pc + 4;
}

extern "C" void fn_801241FC(LIG* l);

extern "C" char* fn_80124230(char* pc) {
    void* t;
    LIG_SLOT_TAKE(t);
    fn_801241FC((LIG*)t);
    return pc + 4;
}

// fn_80124074 and fn_801241FC are defined after their callers: the target calls them out of line.
extern "C" void fn_80124074(LIG* l, long a, long b) {
    unsigned char v = (unsigned char)(l->flags | (unsigned char)a);
    l->flags = (unsigned char)(v & ~(unsigned char)b);
}

extern "C" void fn_801241FC(LIG* l) {
    if (l->type == 6) {
        ((LIG_Sub_*)l->f0)->f44 = 0;
        return;
    }
    if (l->type != 7) return;
    ((LIG_Sub_*)l->f0)->f4c = 0;
}

// 0x801242FC: constant flag word (LIG::u32_GetAbleFlags in R4): li r3,0x20; blr
extern "C" unsigned long fn_801242FC() {
    return 0x20;
}

// ---------------------------------------------------------------- SNF (sound neighbourhood)

struct ZON_tt_Area;
class ZON_Zon {
public:
    void Destroy();
    ZON_tt_Area* pt_GetBind(unsigned long key, unsigned long layer);
};
class SLib_tt_SoundBank {
public:
    void Reinit();
};

// Object layout (raw offsets): 0x00 vtable (lbl_8044D480, slot N at +8+4N), 0x0A type 0x17, 0x18 owner OBJ*,
// 0x20 flags, 0x24 ZON_Zon*, 0x28 key, 0x2C float 1.0, 0x150 direction vector, 0x15C normalised vector,
// 0x168 zero vector, 0x184 vector, 0x1B8 current index, 0x1BC[2], 0x1C4[2] counts, 0x1CC[2], 0x1D4[2].
// Records of 0x90 bytes at +0x90*i (i = 0, 1): 0x30, 0x34 SoundBank*, 0x3C/0x40 instances, 0x4C/0x4E u16, 0x58 table.
// Not declared virtual: the vtable is written by hand (vptr = lbl_8044D480) and virtual calls go through the slots.
// Per-frame element of Global_OneFrame: 12 bytes, pointer to the SNF, type at +8, key at +0xA.
class SNF;
struct SNF_tt_GlobalRaycast { SNF* snf; unsigned long pad4; unsigned short type8; unsigned short key10; };
struct ZON_ASlot_SNDFxBind;
class SNF {
public:
    SNF();
    static SNF* spo_GetNewSNFInstance(OBJ* o, MDF* m);
    SNF* po_GetNewInstance(OBJ* o, MDF* m);
    void Destroy(unsigned long a, unsigned long b);
    void Reinit();
    void Prepare();
    void Local_OneFrame();
    static void Global_OneFrame();
    SNF* po_Duplicate(OBJ* o, unsigned long key, MDF* m);
    void ChangeReference(OBJ* oldo, OBJ* newo);
    void Global_RegisterMe() const;
    void Global_UnregisterMe() const;
    void Occluder_UnregisterMe() const;
    void Global_RegisterActiveBind(unsigned long i);
    void Global_UnregisterActiveBind(unsigned long i);
    void ClearCurrentResult(unsigned long i);
    void ApplyCurrZoneSettings(unsigned long i);
    void ComputeBuffer_Free();
    long UpdateZoneId(unsigned long* out);
    static unsigned long Global_u_GetActiveList(SNF** list);
    static void Global_UpdateZoneId(SNF** list, unsigned long n, SNF_tt_GlobalRaycast* elem);
    static void Global_GetProximity(unsigned long i, ZON_ASlot_SNDFxBind* bind, SNF** list, unsigned long n);
    static void Global_ApplyCurrZoneSettings(unsigned long i, const SNF_tt_GlobalRaycast* elem, SNF** list, unsigned long n);
};

extern char lbl_804A807C[0x480];              // engine heap
extern char lbl_8044D480[];                   // SNF vtable (the vptr is its address)
extern char lbl_8044D260[];                   // MDF vtable (set by the MDF base constructor)
extern char lbl_8054DE88[8];                  // two counters, cleared each frame
// TOOarray (0x14 bytes: data, stride, ?, count +0x0C, ?). Its constructor / destructor are the out-of-line
// fn_80025028 / fn_80025044 in the target (not renamed yet). TOOsarray (0x1C) = TOOarray + fastMode +0x14,
// isFloat +0x18; constructor fn_80025884, destructor __dt__9TOOsarrayFv.
class TOOarray {
public:
    TOOarray();
    ~TOOarray();
    void* data;                 // +0x00
    unsigned long stride;       // +0x04
    unsigned long x08;
    unsigned long count;        // +0x0C
    unsigned long x10;
};
class TOOsarray {
public:
    TOOsarray();
    ~TOOsarray();
    void* data;                 // +0x00
    unsigned long stride;       // +0x04
    unsigned long x08;
    unsigned long count;        // +0x0C
    unsigned long x10;
    unsigned long fastMode;     // +0x14
    long isFloat;               // +0x18
};

// The unit's globals (pooled .bss at 0x804B2A28; the compiler puts a 12-byte destructor-chain record before each
// object with a destructor). They are constructed and registered by __sinit_\SNF_init_cpp at the end of the file.
char lbl_804B2A28[0x30];                      // per-frame proximity results (2 slots x 2 entries of 0x0C)
TOOarray lbl_804B2A64;                        // global SNF list (SNF* per element), count at +0x0C
TOOsarray lbl_804B2A84;                       // occluder registration pool
TOOsarray lbl_804B2AAC;                       // occluder entries
extern void* lbl_8054E004;                    // sound manager
extern float lbl_8054F060;                    // 0.0f
extern float lbl_8054F078;                    // 1.0f
extern float lbl_8054FA50;                    // -500.0f

extern "C" void fn_80120F20(void* self);                                 // MDF base constructor
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);            // heap alloc
extern "C" void fn_800403C4(void* heap, void* p);                        // heap free
extern "C" void* __ct__7ZON_ZonFUlUlP3OBJPv(void* mem, unsigned long, unsigned long, OBJ* o, void* snf);
extern "C" void* po_Duplicate__7ZON_ZonFUlP3OBJPv(void* zon, unsigned long key, OBJ* o, void* dst);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);                          // zero a vector
extern "C" void fn_801210A4(void* self);                                 // SNF base reset
extern "C" void fn_80127F68(void* zon);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(void* self, OBJ* o, void* dst, unsigned long flag);
extern "C" void fn_8017B314(void* self, unsigned long i);
extern "C" long fn_801C828C(void* mgr, void* inst);                      // sound manager query
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" float fn_80032FAC(float x);                                   // 1/sqrt(x): frsqrte + one Newton step

// Virtual slot at byte offset `off` of the vtable of obj (slot N is at vptr + 8 + 4N, so off = 8 + 4N).
#define SNF_VSLOT(obj, off) (((void**)(*(void**)(obj)))[(off) / 4])

// Record i of an SNF object (records are 0x90 bytes apart).
#define SNF_REC(self, i) ((char*)(self) + 0x90 * (i))


// Placement new, so that the constructor runs on the heap block exactly like the original does.
inline void* operator new(unsigned long, void* p) { return p; }

// ---- 0x80124304: per-frame dispatch of one SNF (global or local update).
extern "C" void fn_80124304(SNF* s) {
    if (*(void**)((char*)s + 0x24) == 0) return;
    if (*(unsigned long*)(*(char**)((char*)s + 0x24) + 0x30) == 0) return;
    if (*(unsigned long*)((char*)s + 0x20) & 1) {
        s->Global_RegisterMe();
    } else {
        s->Local_OneFrame();
    }
}

// ---- 0x80124338: local update, two zones.
void SNF::Local_OneFrame() {
    Prepare();
    unsigned long zone[2];
    UpdateZoneId(zone);
    for (unsigned long i = 0; i < 2; i++) {
        *(unsigned long*)((char*)this + 0x1b8) = i;
        if (zone[i] != 0) fn_8017B314(this, i);
        ApplyCurrZoneSettings(i);
    }
}

// NONMATCHING: 99.5% register allocation (s and the &lists base swap r26/r27); logic verified. The two counters are
// cleared in the order +0, +4 (the compiler schedules the +4 store first and then keeps the address in r5).
// ---- 0x801243B4: static per-frame update over the global active list. The two SNF* lists are stack
// allocations of count*4 bytes (alloca); list 1 is a copy of list 0 taken before the zone update.
void SNF::Global_OneFrame() {
    SNF** lists[2];
    SNF_tt_GlobalRaycast elem[2];
    SNF* s;
    unsigned long active;
    unsigned long i;
    *(unsigned long*)lbl_8054DE88 = 0;
    *(unsigned long*)(lbl_8054DE88 + 4) = 0;
    memset(lbl_804B2A28, 0, 0x30);
    unsigned long n = lbl_804B2A64.count;
    if (n == 0) return;
    lists[0] = (SNF**)__alloca(n * sizeof(SNF*));
    lists[1] = (SNF**)__alloca(n * sizeof(SNF*));
    memset(lists[0], 0, n * sizeof(SNF*));
    active = Global_u_GetActiveList(lists[0]);
    memcpy(lists[1], lists[0], n * sizeof(SNF*));
    if (active == 0) return;
    Global_UpdateZoneId(lists[0], active, elem);
    for (i = 0; i < 2; i++) {
        s = elem[i].snf;
        if (s != 0 && elem[i].type8 == 2) {
            s->Global_RegisterActiveBind(i);
            for (unsigned long k = 0; k < active; k++) {
                if (lists[i][k] == s) {
                    lists[i][k] = lists[i][0];
                    lists[i][0] = s;
                    break;
                }
            }
            ZON_tt_Area* area = ((ZON_Zon*)*(void**)((char*)s + 0x24))->pt_GetBind(elem[i].key10, i);
            Global_GetProximity(i, *(ZON_ASlot_SNDFxBind**)(*(char**)((char*)area + 0x08)), lists[i], active);
        }
        Global_ApplyCurrZoneSettings(i, &elem[i], lists[i], active);
    }
}

// Per-slot record (0x90 bytes) at SNF + 0x30 + 0x90*i, i = 0, 1. Accessed in three different shapes on purpose
// (struct view, char offset, record pointer): one shared form is CSE'd into a saved register, the original re-adds
// this + i*0x90 after every call.
struct SNF_Rec_ {
    unsigned long f00;            // 0x30
    unsigned long f04;            // 0x34 SoundBank*
    char p08[4];
    unsigned long f0c;            // 0x3C
    unsigned long f10;            // 0x40
    unsigned long f14;
    unsigned long f18;
    unsigned short f1c;
    unsigned short f1e;
    unsigned long f20;
    unsigned long f24;
    unsigned long f28;            // 0x58
    char p2c[0x60 - 0x2c];
    MTH_tt_Vector3 v60;           // 0x90
    MTH_tt_Vector3 v6c;           // 0x9C
    char p78[0x90 - 0x78];
};
struct SNF_Data_ { char p0[0x30]; SNF_Rec_ rec[2]; };

// ---- 0x8012455C: constructor.
// The normalise is hand-written paired-single asm (inline asm in the original). Register variables are coloured per
// VARIABLE (all uses of one variable get one register): a = 0.0 then frsqrte result, b = -500.0 then the Newton factor,
// c = squared length then 0.5, d = z*z+.. then 3.0. Sharing them like this is what puts l2 in f6.
SNF::SNF() {
    fn_80120F20(this);
    *(void**)this = lbl_8044D480;
    *(unsigned short*)((char*)this + 0x0a) = 0x17;
    *(void**)((char*)this + 0x24) = 0;
    *(unsigned long*)((char*)this + 0x28) = 0;
    *(float*)((char*)this + 0x2c) = 1.0f;
    {
        register SNF* self = this;
        register float a = 0.0f;
        register float b = -500.0f;
        register float xy;
        register float c;
        register float d;
        register float l2;
        register float t;
        asm {
            ps_merge00 xy, a, a
            psq_st xy, 0x150(self), 0, 0
            stfs b, 0x158(self)
            ps_mul c, xy, xy
            ps_madd d, b, b, c
            ps_sum0 l2, d, c, c
        }
        register MTH_tt_Vector3* n = (MTH_tt_Vector3*)((char*)self + 0x15c);
        if (0.0f != l2) {
            c = 0.5f;
            d = 3.0f;
            asm {
                frsqrte a, l2
                fmuls b, a, a
                fmuls a, a, c
                fnmsubs b, b, l2, d
                fmuls b, b, a
                psq_l t, 0x158(self), 1, 0
                ps_muls0 a, xy, b
                ps_muls0 t, t, b
                psq_st a, 0(n), 0, 0
                psq_st t, 8(n), 1, 0
            }
        } else {
            fn_8001594C(n);
        }
    }
    fn_8001594C((MTH_tt_Vector3*)((char*)this + 0x168));
    *(unsigned long*)((char*)this + 0x20) = 0;
    for (unsigned long i = 0; i < 2; i++) {
        *(unsigned long*)((char*)this + 0x1c4 + 4 * i) = 0;
        *(unsigned long*)((char*)this + 0x1cc + 4 * i) = 0;
        *(unsigned long*)((char*)this + 0x1d4 + 4 * i) = 0;
        ((SNF_Data_*)this)->rec[i].f00 = 0;
        ((SNF_Data_*)this)->rec[i].f04 = 0;
        ClearCurrentResult(i);
        fn_8001594C(&((SNF_Data_*)this)->rec[i].v60);
        fn_8001594C((MTH_tt_Vector3*)((char*)this + 0x9c + 0x90 * i));
        SNF_Rec_* r = (SNF_Rec_*)((char*)this + 0x90 * i + 0x30);
        r->f0c = 0;
        r->f10 = 0;
        r->f14 = 0;
        r->f18 = 0;
        r->f1c = 0;
        r->f1e = 0xffff;
        r->f20 = 0;
        r->f24 = 0;
        r->f28 = 0;
    }
}

// ---- 0x801246C0: reinitialise to the default state.
void SNF::Reinit() {
    fn_801210A4(this);
    Global_UnregisterMe();
    Global_UnregisterActiveBind(0);
    Global_UnregisterActiveBind(1);
    if (*(void**)((char*)this + 0x24) != 0) fn_80127F68(*(void**)((char*)this + 0x24));
    ComputeBuffer_Free();
    for (unsigned long i = 0; i < 2; i++) {
        ClearCurrentResult(i);
        fn_8001594C(&((SNF_Data_*)this)->rec[i].v60);
        fn_8001594C((MTH_tt_Vector3*)((char*)this + 0x9c + 0x90 * i));
        SNF_Rec_* r = (SNF_Rec_*)((char*)this + 0x90 * i + 0x30);
        r->f0c = 0;
        r->f10 = 0;
        r->f14 = 0;
        r->f18 = 0;
        r->f1c = 0;
        r->f1e = 0xffff;
        r->f20 = 0;
        r->f24 = 0;
        if (r->f04 != 0) ((SLib_tt_SoundBank*)r->f04)->Reinit();
    }
}

// ---- 0x801247B8: allocate (or reuse m) an SNF, attach its owner and its ZON.
SNF* SNF::spo_GetNewSNFInstance(OBJ* o, MDF* m) {
    SNF* self;
    if (m != 0) {
        self = (SNF*)m;
    } else {
        self = new (fn_8001CBD8(lbl_804A807C, 0x1dc)) SNF();
    }
    *(OBJ**)((char*)self + 0x18) = o;
    void* z = fn_8001CBD8(lbl_804A807C, 0xc4);
    if (z != 0) {
        z = __ct__7ZON_ZonFUlUlP3OBJPv(z, 2, 0, o, self);
    }
    *(void**)((char*)self + 0x24) = z;
    return self;
}

// ---- 0x8012484C: virtual slot 25 forwards to the static constructor helper.
SNF* SNF::po_GetNewInstance(OBJ* o, MDF* m) {
    return spo_GetNewSNFInstance(o, m);
}

// Virtual-call view of an SNF (the class above is not declared virtual): slot 25 (+0x6C) = po_GetNewInstance.
class SNF_VT_ {
public:
    virtual void* Delete(short flag); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual SNF* po_GetNewInstance(OBJ* o, MDF* m);
};

// Sound manager (lbl_8054E004) virtual view: slot 4 (+0x18) releases an instance, slot 7 (+0x24) a sound bank.
class SNF_SndMgr_ {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void ReleaseInstance(void* inst);
    virtual void v5(); virtual void v6();
    virtual void ReleaseBank(void* bank);
};

// ---- 0x80124858: tear the object down; the last step deletes it through vtable slot 0 when a is set.
void SNF::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) return;
    Global_UnregisterMe();
    if (*(void**)((char*)this + 0x24) != 0) {
        ((ZON_Zon*)*(void**)((char*)this + 0x24))->Destroy();
    }
    *(void**)((char*)this + 0x24) = 0;
    char* rec;
    for (unsigned long i = 0; i < 2; i++) {
        rec = SNF_REC(this, i);
        if (fn_801C828C(lbl_8054E004, *(void**)(rec + 0x3c)) != 0) {
            ((SNF_SndMgr_*)lbl_8054E004)->ReleaseInstance(*(void**)(rec + 0x3c));
        }
        *(void**)(rec + 0x3c) = 0;
        if (fn_801C828C(lbl_8054E004, *(void**)(rec + 0x40)) != 0) {
            ((SNF_SndMgr_*)lbl_8054E004)->ReleaseInstance(*(void**)(rec + 0x40));
        }
        *(void**)(rec + 0x40) = 0;
        if (*(void**)(rec + 0x34) != 0) {
            ((SNF_SndMgr_*)lbl_8054E004)->ReleaseBank(*(void**)(rec + 0x34));
        }
        *(void**)(rec + 0x34) = 0;
        if (*(void**)(rec + 0x58) != 0) {
            fn_800403C4(lbl_804A807C, *(void**)(rec + 0x58));
        }
        *(void**)(rec + 0x58) = 0;
        Global_UnregisterActiveBind(i);
    }
    ComputeBuffer_Free();
    fn_80120F5C(this, a, b);
    if (a != 0) {
        Occluder_UnregisterMe();
        if (this != 0) ((SNF_VT_*)this)->Delete(1);
    }
}

// ---- 0x801249BC: deleting destructor (vtable slot 0). flag > 0 frees the block through the engine heap.
extern "C" void* __dt__3SNFFv(void* self, short flag) {
    if (self != 0 && flag > 0) {
        fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 0x80124A0C: duplicate one SNF (through its virtual factory, slot 25) into a new instance.
// Vector copy through a register variable (the lyn.h macro names f0 explicitly, which keeps the compiler off f0
// for the rest of the function).
#define SNF_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }


SNF* SNF::po_Duplicate(OBJ* o, unsigned long key, MDF* m) {
    SNF* dst = ((SNF_VT_*)this)->po_GetNewInstance(o, m);
    fn_8012107C(this, o, dst, key);
    if (*(void**)((char*)this + 0x24) != 0) {
        *(void**)((char*)dst + 0x24) = po_Duplicate__7ZON_ZonFUlP3OBJPv(*(void**)((char*)this + 0x24), key, o, dst);
    }
    *(unsigned long*)((char*)dst + 0x28) = *(unsigned long*)((char*)this + 0x28);
    *(float*)((char*)dst + 0x2c) = *(float*)((char*)this + 0x2c);
    *(unsigned long*)((char*)dst + 0x20) = *(unsigned long*)((char*)this + 0x20);
    SNF_VecCopy((MTH_tt_Vector3*)((char*)dst + 0x150), (MTH_tt_Vector3*)((char*)this + 0x150));
    SNF_VecCopy((MTH_tt_Vector3*)((char*)dst + 0x15c), (MTH_tt_Vector3*)((char*)this + 0x15c));
    for (unsigned long i = 0; i < 2; i++) {
        SNF_Rec_* rs = &((SNF_Data_*)this)->rec[i];
        SNF_Rec_* rd = &((SNF_Data_*)dst)->rec[i];
        rd->f00 = rs->f00;
        rd->f04 = rs->f04;
        if (rs->f04 != 0) LOA_AddRefToAddress__FPvl((void*)rs->f04, 1);
        if (rs->f28 != 0) {
            *(void**)((char*)dst + 0x90 * i + 0x58) =
                fn_8001CBD8(lbl_804A807C, *(unsigned long*)(*(char**)((char*)this + 0x24) + 0x14 * i + 0x08) * 4);
            memcpy(*(void**)((char*)dst + 0x90 * i + 0x58), (void*)rs->f28,
                   *(unsigned long*)(*(char**)((char*)this + 0x24) + 0x14 * i + 0x08) * 4);
        }
    }
    return dst;
}

// ---- 0x80124B64: swap the key when it equals oldo.
void SNF::ChangeReference(OBJ* oldo, OBJ* newo) {
    if (*(unsigned long*)((char*)this + 0x28) == (unsigned long)oldo) {
        *(unsigned long*)((char*)this + 0x28) = (unsigned long)newo;
    }
}

// ---- 0x80124B78 __sinit_\SNF_init_cpp: generated by the compiler from the four globals defined above (original
// unit SNF_init.cpp). It is named after this file here (__sinit_\LIG_80123DFC_cpp); `check` scores it against
// __sinit_\SNF_init_cpp through tools/sinit_map.json: 97.4%, identical code; only symbol NAMES differ: the out-of-line
// TOOarray ctor/dtor and TOOsarray ctor (fn_80025028 / fn_80025044 / fn_80025884 in the target, not renamed yet) and the
// pooled .bss base (the compiler's section symbol ...bss.0 here, lbl_804B2A28 in the target).
// NONMATCHING: 97.4% call targets and pooled-base name only (TOOarray/TOOsarray ctor/dtor are fn_ names in the target); logic verified block by block
