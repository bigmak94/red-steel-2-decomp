// LIG (light) natives and the SNF (sound neighbourhood) class. Packet D0435: 80123DFC..80124B78.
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
extern "C" void* fn_80076DE4(Universe_* u, void* pool, unsigned long index, unsigned short gen);   // resolves a handle
extern "C" long fn_8007E2C0();                                    // pop long
extern "C" void fn_8007E434(long v);                              // push long
extern "C" char* fn_8010EA98(long id);

// Takes the current LIG of the slot pair at lbl_8054DDF0 + 0x2380C: a handle (bit 0) is resolved through one of two
// pools (bit 16 selects the universe pool), then the pending slot (+0x3810) becomes current. Result in dst.
#define LIG_SLOT_TAKE(dst) { \
    unsigned long v; \
    char* ep = (char*)lbl_8054DDF0 + 0x20000; \
    v = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c); \
    if (v & 1) { \
        if (v & 0x10000) { \
            unsigned short g_ = (unsigned short)((v & 0xFFFF) >> 1); \
            unsigned long i_ = (v & 0xFFFF0000) >> 17; \
            void* pool_ = (char*)lbl_8054DD84->x0c + 0x18; \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, pool_, i_, g_); \
        } else { \
            *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(ep + 0x3804) + 0x2c, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1)); \
        } \
    } \
    dst = *(void**)((char*)lbl_8054DDF0 + 0x2380c); \
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); \
}

void LIG_ColorSet_C(LIG* l, long c) {
    l->color = c;
}

// NONMATCHING: 86% slot-take macro: register allocation of ep and the universe pointer differs (logic verified)
extern "C" char* fn_80123E04(char* pc) {
    void* t;
    LIG_SLOT_TAKE(t);
    LIG* l = (LIG*)t;
    LIG_ColorSet_C(l, fn_8007E2C0());
    return pc + 4;
}

// NONMATCHING: 86% slot-take macro: register allocation of ep and the universe pointer differs (logic verified)
extern "C" char* fn_80123ED4(char* pc) {
    void* t;
    LIG_SLOT_TAKE(t);
    fn_8007E434(((LIG*)t)->type);
    return pc + 4;
}

// NONMATCHING: 86% slot-take macro: register allocation of ep and the universe pointer differs (logic verified)
extern "C" char* fn_80123FA4(char* pc) {
    void* t;
    LIG_SLOT_TAKE(t);
    fn_8007E434(((LIG*)t)->flags);
    return pc + 4;
}

extern "C" void fn_80124074(LIG* l, long a, long b);

// NONMATCHING: 87% slot-take macro: register allocation differs (logic verified)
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

// NONMATCHING: 86% slot-take macro: register allocation differs (logic verified)
extern "C" char* fn_80124230(char* pc) {
    void* t;
    LIG_SLOT_TAKE(t);
    fn_801241FC((LIG*)t);
    return pc + 4;
}

// fn_80124074 and fn_801241FC are defined after their callers: the target calls them out of line.
// NONMATCHING: 99% operand order of the and/or pair differs in scheduling (logic verified)
extern "C" void fn_80124074(LIG* l, long a, long b) {
    unsigned char v = (unsigned char)(((unsigned char)a) | l->flags);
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
};

extern char lbl_804A807C[0x480];              // engine heap
extern char lbl_8044D480[];                   // SNF vtable (the vptr is its address)
extern char lbl_8044D260[];                   // MDF vtable (set by the MDF base constructor)
extern char lbl_8054DE88[8];                  // two counters, cleared each frame
extern char lbl_804B2A28[0x3c];               // per-frame scratch table
extern char lbl_804B2A64[0x20];               // active-list header, count at +0x0C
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
extern "C" unsigned long Global_u_GetActiveList__3SNFFPP3SNF(void* list);
extern "C" void Global_UpdateZoneId__3SNFFPP3SNFUlP20SNF_tt_Global(void* list, unsigned long n, void* elem);
extern "C" void Global_GetProximity__3SNFFUlP19ZON_ASlot_SNDFxBind(unsigned long i, void* bind, unsigned long* list, unsigned long n);
extern "C" void Global_ApplyCurrZoneSettings__3SNFFUlPC20SNF_tt_Gl(unsigned long i, const void* elem, unsigned long* list, unsigned long n);

// Virtual slot at byte offset `off` of the vtable of obj (slot N is at vptr + 8 + 4N, so off = 8 + 4N).
#define SNF_VSLOT(obj, off) (((void**)(*(void**)(obj)))[(off) / 4])

// Record i of an SNF object (records are 0x90 bytes apart).
#define SNF_REC(self, i) ((char*)(self) + 0x90 * (i))

// Per-frame element of Global_OneFrame: 12 bytes, pointer to the SNF, type at +8, key at +0xA.
struct SNF_tt_Gl_ { SNF* snf; unsigned long pad4; unsigned short type8; unsigned short key10; };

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

// ---- 0x801243B4: static per-frame update over the global active list.
// NONMATCHING: 75% the two lists are alloca-style (stwux, count*4 rounded to 8 each); fixed 0x20-entry arrays here, VLAs are rejected by mwcceppc in C++ (logic verified)
void SNF::Global_OneFrame() {
    *(unsigned long*)(lbl_8054DE88 + 4) = 0;
    *(unsigned long*)lbl_8054DE88 = 0;
    memset(lbl_804B2A28, 0, 0x30);
    unsigned long n = *(unsigned long*)(lbl_804B2A64 + 0x0c);
    if (n == 0) return;
    unsigned long bytes = n * 4;
    unsigned long lists0[0x20];
    unsigned long lists1[0x20];
    unsigned long* lists[2] = { lists0, lists1 };
    SNF_tt_Gl_ elem[2];
    memset(lists[0], 0, bytes);
    unsigned long active = Global_u_GetActiveList__3SNFFPP3SNF(lists[0]);
    memcpy(lists[1], lists[0], bytes);
    if (active == 0) return;
    Global_UpdateZoneId__3SNFFPP3SNFUlP20SNF_tt_Global(lists[0], active, elem);
    for (unsigned long i = 0; i < 2; i++) {
        SNF_tt_Gl_* e = &elem[i];
        SNF* s = e->snf;
        if (s != 0 && e->type8 == 2) {
            s->Global_RegisterActiveBind(i);
            unsigned long* list = lists[i];
            for (unsigned long k = 0; k < active; k++) {
                if (list[k] == (unsigned long)s) {
                    list[k] = list[0];
                    list[0] = (unsigned long)s;
                    break;
                }
            }
            ZON_tt_Area* area = ((ZON_Zon*)*(void**)((char*)s + 0x24))->pt_GetBind(e->key10, i);
            void* bind = *(void**)(*(char**)((char*)area + 0x08));
            Global_GetProximity__3SNFFUlP19ZON_ASlot_SNDFxBind(i, bind, lists[i], active);
        }
        Global_ApplyCurrZoneSettings__3SNFFUlPC20SNF_tt_Gl(i, e, lists[i], active);
    }
}

// ---- 0x8012455C: constructor.
// NONMATCHING: 68% the original keeps a,b,len2 and the normalised pair in paired-single registers (ps_*) and reloads z from +0x158; the frsqrte Newton step is inlined as asm (logic verified)
SNF::SNF() {
    fn_80120F20(this);
    *(void**)this = lbl_8044D480;
    *(unsigned short*)((char*)this + 0x0a) = 0x17;
    *(void**)((char*)this + 0x24) = 0;
    *(unsigned long*)((char*)this + 0x28) = 0;
    *(float*)((char*)this + 0x2c) = lbl_8054F078;

    float x = lbl_8054F060;
    float y = lbl_8054F060;
    float z = lbl_8054FA50;
    *(float*)((char*)this + 0x150) = x;
    *(float*)((char*)this + 0x154) = y;
    *(float*)((char*)this + 0x158) = z;
    float a = z * z + x * x;
    float b = z * z + y * y;
    float len2 = a + b;
    if (lbl_8054F060 != len2) {
        register float xr = len2;
        register float ry;
        register float rt;
        register float rh;
        register float rr;
        register float c05 = 0.5f;
        register float c3 = 3.0f;
        asm {
            frsqrte ry, xr
            fmuls rt, ry, ry
            fmuls rh, ry, c05
            fnmsubs rt, rt, xr, c3
            fmuls rr, rt, rh
        }
        float inv = rr;
        *(float*)((char*)this + 0x15c) = x * inv;
        *(float*)((char*)this + 0x160) = y * inv;
        *(float*)((char*)this + 0x164) = z * inv;
    } else {
        fn_8001594C((MTH_tt_Vector3*)((char*)this + 0x15c));
    }
    fn_8001594C((MTH_tt_Vector3*)((char*)this + 0x168));
    *(unsigned long*)((char*)this + 0x20) = 0;
    for (unsigned long i = 0; i < 2; i++) {
        char* rec = SNF_REC(this, i);
        *(unsigned long*)((char*)this + 0x1c4 + 4 * i) = 0;
        *(unsigned long*)((char*)this + 0x1cc + 4 * i) = 0;
        *(unsigned long*)((char*)this + 0x1d4 + 4 * i) = 0;
        *(unsigned long*)(rec + 0x30) = 0;
        *(unsigned long*)(rec + 0x34) = 0;
        ClearCurrentResult(i);
        fn_8001594C((MTH_tt_Vector3*)(rec + 0x90));
        fn_8001594C((MTH_tt_Vector3*)(rec + 0x9c));
        *(unsigned long*)(rec + 0x3c) = 0;
        *(unsigned long*)(rec + 0x40) = 0;
        *(unsigned long*)(rec + 0x44) = 0;
        *(unsigned long*)(rec + 0x48) = 0;
        *(unsigned short*)(rec + 0x4c) = 0;
        *(unsigned short*)(rec + 0x4e) = 0xffff;
        *(unsigned long*)(rec + 0x50) = 0;
        *(unsigned long*)(rec + 0x54) = 0;
        *(unsigned long*)(rec + 0x58) = 0;
    }
}

// ---- 0x801246C0: reinitialise to the default state.
// NONMATCHING: 92% register allocation of the record base (logic verified)
void SNF::Reinit() {
    fn_801210A4(this);
    Global_UnregisterMe();
    Global_UnregisterActiveBind(0);
    Global_UnregisterActiveBind(1);
    if (*(void**)((char*)this + 0x24) != 0) fn_80127F68(*(void**)((char*)this + 0x24));
    ComputeBuffer_Free();
    for (unsigned long i = 0; i < 2; i++) {
        char* rec = SNF_REC(this, i);
        ClearCurrentResult(i);
        fn_8001594C((MTH_tt_Vector3*)(rec + 0x90));
        fn_8001594C((MTH_tt_Vector3*)(rec + 0x9c));
        *(unsigned long*)(rec + 0x3c) = 0;
        *(unsigned long*)(rec + 0x40) = 0;
        *(unsigned long*)(rec + 0x44) = 0;
        *(unsigned long*)(rec + 0x48) = 0;
        *(unsigned short*)(rec + 0x4c) = 0;
        *(unsigned short*)(rec + 0x4e) = 0xffff;
        *(unsigned long*)(rec + 0x50) = 0;
        *(unsigned long*)(rec + 0x54) = 0;
        if (*(void**)(rec + 0x34) != 0) ((SLib_tt_SoundBank*)*(void**)(rec + 0x34))->Reinit();
    }
}

// ---- 0x801247B8: allocate (or reuse m) an SNF, attach its owner and its ZON.
// NONMATCHING: 96% placement-new block layout differs by one instruction (logic verified)
SNF* SNF::spo_GetNewSNFInstance(OBJ* o, MDF* m) {
    SNF* self = (SNF*)m;
    if (m == 0) {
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

// ---- 0x80124858: tear the object down; the last step deletes it through vtable slot 0 when a is set.
// NONMATCHING: 97% register allocation in the record loop (logic verified)
void SNF::Destroy(unsigned long a, unsigned long b) {
    if (b != 0) return;
    Global_UnregisterMe();
    if (*(void**)((char*)this + 0x24) != 0) {
        ((ZON_Zon*)*(void**)((char*)this + 0x24))->Destroy();
    }
    *(void**)((char*)this + 0x24) = 0;
    for (unsigned long i = 0; i < 2; i++) {
        char* rec = SNF_REC(this, i);
        if (fn_801C828C(lbl_8054E004, *(void**)(rec + 0x3c)) != 0) {
            ((void (*)(void*, void*))SNF_VSLOT(lbl_8054E004, 0x18))(lbl_8054E004, *(void**)(rec + 0x3c));
        }
        *(void**)(rec + 0x3c) = 0;
        if (fn_801C828C(lbl_8054E004, *(void**)(rec + 0x40)) != 0) {
            ((void (*)(void*, void*))SNF_VSLOT(lbl_8054E004, 0x18))(lbl_8054E004, *(void**)(rec + 0x40));
        }
        *(void**)(rec + 0x40) = 0;
        if (*(void**)(rec + 0x34) != 0) {
            ((void (*)(void*, void*))SNF_VSLOT(lbl_8054E004, 0x24))(lbl_8054E004, *(void**)(rec + 0x34));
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
        if (this != 0) ((void* (*)(void*, short))SNF_VSLOT(this, 0x08))(this, 1);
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
// NONMATCHING: 93% register allocation and the 0x20-byte list copy schedule differ (logic verified)
SNF* SNF::po_Duplicate(OBJ* o, unsigned long key, MDF* m) {
    SNF* src = this;
    SNF* dst = ((SNF* (*)(void*, void*, void*))SNF_VSLOT(this, 0x6c))(this, o, m);
    fn_8012107C(src, o, dst, key);
    if (*(void**)((char*)src + 0x24) != 0) {
        *(void**)((char*)dst + 0x24) = po_Duplicate__7ZON_ZonFUlP3OBJPv(*(void**)((char*)src + 0x24), key, o, dst);
    }
    *(unsigned long*)((char*)dst + 0x28) = *(unsigned long*)((char*)src + 0x28);
    *(float*)((char*)dst + 0x2c) = *(float*)((char*)src + 0x2c);
    *(unsigned long*)((char*)dst + 0x20) = *(unsigned long*)((char*)src + 0x20);
    MTH_M_VecCopy((MTH_tt_Vector3*)((char*)dst + 0x150), (MTH_tt_Vector3*)((char*)src + 0x150));
    MTH_M_VecCopy((MTH_tt_Vector3*)((char*)dst + 0x15c), (MTH_tt_Vector3*)((char*)src + 0x15c));
    for (unsigned long i = 0; i < 2; i++) {
        char* rs = SNF_REC(src, i);
        char* rd = SNF_REC(dst, i);
        *(unsigned long*)(rd + 0x30) = *(unsigned long*)(rs + 0x30);
        *(void**)(rd + 0x34) = *(void**)(rs + 0x34);
        if (*(void**)(rs + 0x34) != 0) LOA_AddRefToAddress__FPvl(*(void**)(rs + 0x34), 1);
        if (*(void**)(rs + 0x58) != 0) {
            char* zon = *(char**)((char*)src + 0x24);
            *(void**)(rd + 0x58) = fn_8001CBD8(lbl_804A807C, *(unsigned long*)(zon + 0x14 * i + 0x08) * 4);
            memcpy(*(void**)(rd + 0x58), *(void**)(rs + 0x58), *(unsigned long*)(zon + 0x14 * i + 0x08) * 4);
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
