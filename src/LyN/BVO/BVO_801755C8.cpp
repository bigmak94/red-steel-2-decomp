// BackgroundVideO (Bink background videos), main.dol 0x801755C8-0x80176688.
// BVO object (this = BVO*): vptr at 0, u16 0x0A (=0x2E), owner OBJ* at 0x18, Bink player at 0x20 (BVOPl*),
// float 0x24/0x28/0x2C/0x30, u8 0x34/0x35, long 0x38/0x3C, float 0x40, void* 0x44, u8 0x48,
// BVO_Arr a4c (element pointers, stride 4), u8 0x60 (flag), BVO_Arr a64 (8-byte entries), long 0x78, u8 0x7C.
#include "LyN/lyn.h"

extern char lbl_8044E000[];                        // BVO vtable
extern char lbl_804A807C[0x480];                   // engine heap (fn_800400DC / fn_800403C4)
extern long lbl_8054DD80;
extern float lbl_8054F060;                         // 0.0f
extern float lbl_8054F078;                         // 1.0f
extern char lbl_80427EF8[];                        // "[BackgroundVideO]WAR0001: Preload not finished !!"
extern char lbl_80427F2C[];                        // "[BackgroundVideO]WAR0003: SyncWithEVE ..."
extern char lbl_80427FBC[];                        // "[BackgroundVideO]ERR0005: Invalid Bink Index: %i\n"

struct OBJ;
struct MDF;
struct BVO;
extern "C" void fn_800403C4(void*, void*);
struct LOA_tt_Ref { char p0[4]; unsigned long u4; OBJ* o8; };
struct TXT_tt_TextEval_;
struct TXT { static unsigned short* pwz_EvalToWString(TXT_tt_TextEval_*); };
struct K3D_texpro_video;
struct K3D { void BVO_SetBgVideO(K3D_texpro_video*); void BVO_SetPlayOnBackground(unsigned long); void BVO_SetViewports(unsigned char); };
extern K3D* lbl_8054E178;                          // K3D render root
extern unsigned long lbl_8054D198;                 // last ViD modifier id seen by ApplyAlways
extern unsigned long lbl_8054E128;                 // BVO that owns the K3D background video
struct SUB { char p0[0x28]; long l28; void Play(); void Stop(); void Clear(); void SetText(unsigned short*); };
struct Universe { char pad[0x9cc0]; SUB* x9cc0; };
extern Universe* lbl_8054DD84;

struct BVO_Arr { char* data; unsigned long stride; long cap; unsigned long count; };   // 0x10 bytes

// Virtual slots: the compiler's implicit dtor pair takes +0x00/+0x04, so f0 is at +0x08, f1 at +0x0C ... (8 + 4N).
struct VT_Base {
    virtual void f0(long);
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual long f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
};

struct BVOPl : VT_Base {                            // Bink player object at BVO+0x20
    char p0c[0x0c - 4];
    unsigned long u0c;
    char p10[0x1c - 0x10];
    unsigned char b1c;
    unsigned char b1d;
    char p1e[0x38 - 0x1e];
    void* p38;
    char p3c[0x4c - 0x3c];
    unsigned char b4c;
};

struct VMgr_ { virtual void f0(); virtual void f1(); virtual void* f2(long, long); };
struct BVO_Holder { char p0[4]; VMgr_* obj; char rest[0x14]; };
extern BVO_Holder lbl_804C1950;

// Polymorphic view of a BVO (same layout, vptr at 0): virtual slots f0..f9 from VT_Base, 10..25 unnamed.
struct BVO_View : VT_Base {
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual struct BVO* v25(OBJ*, MDF*);
};

struct BVO {
    void* vt;                                        // 0x00 vptr (stored by hand in the ctor)
    char p4[0x0a - 4];
    unsigned short s0a;                             // 0x0A
    char p0c[0x18 - 0x0c];
    OBJ* owner;                                     // 0x18
    char p1c[0x20 - 0x1c];
    BVOPl* player;                                  // 0x20
    float f24;
    float f28;
    float f2c;
    float f30;
    unsigned char b34;
    unsigned char b35;
    char p36[2];
    long l38;
    long l3c;
    float f40;
    void* p44;
    unsigned char b48;
    char p49[0x4c - 0x49];
    BVO_Arr a4c;                                    // 0x4C
    char p5c[0x60 - 0x5c];
    unsigned char b60;                              // 0x60
    char p61[0x64 - 0x61];
    BVO_Arr a64;                                    // 0x64
    char p74[0x78 - 0x74];
    long l78;
    unsigned char b7c;

    BVO* po_GetNewInstance(OBJ* obj, MDF* mdf);
    ~BVO();
    float GetCurrentFrame();
    float fGetLength();
    long Load(OBJ* obj, unsigned long ul, void** pp);
    static void* p_Callback_LoadBVO(LOA_tt_Ref* r);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

extern "C" void fn_80120F20(void*);
extern "C" void fn_80120F5C(void*, long, long);
extern "C" void fn_80025028(void*);
extern "C" void fn_80025044(void*, long);
extern "C" void fn_80025094(void*, unsigned long, unsigned long, long);
extern "C" void fn_800403C4(void*, void*);
extern "C" void fn_80025120(void*);
extern "C" void fn_80025440(void*, void*);
extern "C" void fn_80025230(void*, long*);
extern "C" void* fn_800400DC(void*, unsigned long, void*);
extern "C" void* fn_802CC540(long);
extern "C" void fn_8012107C(void*, void*, void*, long);
extern "C" void fn_801210A4(void*);
extern "C" void fn_801217E8(void*, void*);
extern "C" long fn_80272018(void*, long);
extern "C" void fn_80272730(void*);
extern "C" void fn_802725E4(void*, void*);
extern "C" long fn_80272478();
extern "C" void* fn_802726B4(void*);
extern "C" long fn_802724AC(void*);
extern "C" void fn_802723FC(void*);
extern "C" long fn_802720B0(void*);
extern "C" void fn_801B6388(void*, long);
extern "C" void fn_801766E4(void*, void*, long);
extern "C" void fn_8017616C(BVO*, unsigned long);
extern "C" void fn_80273530(void*);
extern "C" void fn_8026F590(void*, long);
extern "C" long fn_800AE6B0();
extern "C" void fn_80175DB4(const char*, ...);
extern "C" int fn_8003C590(char* buf, const char* fmt, ...);    // sprintf
extern "C" void fn_800D196C(const char* fmt, ...);             // error report
extern "C" long fn_802701B4();
extern "C" long fn_802701C4();
extern "C" void fn_8006D598(const char*, ...);
extern "C" float fn_802728C0(void*);
extern "C" float fn_80272908(void*);
extern "C" float fn_8027287C(void*);
extern "C" long fn_80282558(void*);
extern "C" void fn_80196F4C(void*, void*, unsigned long, long, long, float);
extern "C" void fn_802730BC(void*, unsigned char, void*, void*);
extern "C" void fn_800312A4(unsigned long, void**, void* (*cb)(LOA_tt_Ref*), OBJ*, long);
extern "C" void fn_8026FCC8(void*, long);
extern "C" long BIG_b_IsBinaryData__Fv();
extern "C" void* fn_8003101C(long, void*, long*, long, long, long);
extern "C" long fn_801216E8(void*, long, unsigned long);
extern "C" void fn_80270274(void*, long);
extern "C" void* memset(void*, int, unsigned long);
extern "C" long LOA_pt_KeySearchRealAddress__FUlUl(unsigned long, unsigned long);
extern "C" void* po_ModifierGetByType__3ViDFP8TOOarrayUsUl(void*, void*, unsigned short, unsigned long);
extern "C" float fn_8002CE54(long*, long, long);
extern "C" unsigned char fn_8002C964(long*, long, long);
extern "C" long fn_8002CCDC(long*, long, long, long);

template <class T, class U, int N> struct TOOvector { ~TOOvector(); };

// ---- 0x801755C8: BVO constructor body (returns this)
// NONMATCHING: 99.5% constant registers f0/f1 swapped (register allocation only)
extern "C" BVO* fn_801755C8(BVO* self) {
    fn_80120F20(self);
    *(char**)self = lbl_8044E000;
    fn_80025028(&self->a4c);
    fn_80025028(&self->a64);
    float of = lbl_8054F078;
    float zf = lbl_8054F060;
    long zero = 0;
    self->s0a = 0x2e;
    self->player = (BVOPl*)zero;
    self->f28 = zf;
    self->f24 = zf;
    self->f2c = of;
    self->f30 = of;
    self->b34 = 2;
    self->b35 = 0xff;
    self->l38 = zero;
    self->l3c = zero;
    self->b48 = 0;
    self->b60 = 0;
    self->l78 = zero;
    self->b7c = 0;
    self->f40 = zf;
    self->p44 = (void*)zero;
    return self;
}

// ---- 0x8017566C: allocate (or reuse) a BVO and set up its Bink player
extern "C" BVO* fn_8017566C(OBJ* owner, BVO* inst, unsigned char flag) {
    BVO* m;
    if (inst != 0) {
        m = inst;
    } else {
        void* p = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long sel;
        if (p) sel = *(unsigned long*)((char*)p + (*(unsigned long*)(heap + 0x388) << 2));
        else sel = 0;
        void* pool = *(void**)(heap + sel * 0x2c + 0x3c);
        m = (BVO*)fn_800400DC(heap, 0x80, pool);
        if (m) m = fn_801755C8(m);
    }
    m->owner = owner;
    if (m->player == 0) {
        m->player = (BVOPl*)lbl_804C1950.obj->f2(lbl_8054DD80, 0);
        m->player->b1c = flag ? 2 : 0;
        m->player->b1c |= 4;
    }
    fn_80025120(&m->a4c);
    fn_80025094(&m->a4c, 4, 1, 1);
    fn_80025120(&m->a64);
    fn_80025094(&m->a64, 8, 1, 1);
    return m;
}

// ---- 0x8017579C: BVO::po_GetNewInstance(OBJ*, MDF*)
BVO* BVO::po_GetNewInstance(OBJ* obj, MDF* mdf) {
    return fn_8017566C(obj, (BVO*)mdf, b60);
}

// ---- 0x801757B0: tear-down of a BVO (flag == 0 only)
extern "C" void fn_801757B0(BVO* self, long a, long flag) {
    if (flag == 0) {
        if (self->player) {
            self->player->f1();
            if (self->player) self->player->f0(1);
        }
        if (self->b7c) {
            for (unsigned long i = 0; i < self->a4c.count; i++)
                fn_80273530(*(void**)(self->a4c.data + i * self->a4c.stride));
        }
        self->player = 0;
        fn_80025120(&self->a4c);
        fn_80025120(&self->a64);
        fn_80120F5C(self, a, flag);
        if (a && self) ((BVO_View*)self)->f0(1);
    }
}

// ---- 0x801758AC: deleting destructor of a derived class (TOOvector at +0x24C)
extern "C" void* fn_801758AC(void* p, short flag) {
    if (p) {
        ((TOOvector<unsigned long, unsigned long, 0>*)((char*)p + 0x24c))->~TOOvector();
        fn_80270274(p, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, p);
    }
    return p;
}

// ---- 0x80175918: BVO::~BVO
// BVO is not polymorphic in its declaration (vptr stored by hand in fn_801755C8, virtual calls via BVO_View),
// so the dtor stores no vptr, as in the target.
BVO::~BVO() {
    fn_80025044(&a64, -1);
    fn_80025044(&a4c, -1);
}

// ---- 0x80175984: BVO::po_Duplicate(OBJ*, unsigned long, MDF*)
// NONMATCHING: 98.4% paired-single copy scheduling and player reload order
extern "C" BVO* fn_80175984(BVO* self, OBJ* obj, unsigned long flag, MDF* mdf) {
    BVO* n = ((BVO_View*)self)->v25(obj, mdf);
    if (self->player && n->player) {
        fn_802725E4(n->player, fn_802726B4(self->player));
        BVOPl* src = self->player;
        n->player->b1c = src->b1c;
        n->player->b4c = src->b4c;
        ((long (*)(void*, long, void*))fn_80272018)(n->player, 0, src);
    }
    {
        register BVO* _s = self;
        register BVO* _d = n;
        asm { psq_l f0, 0x24(_s), 0, 0; psq_st f0, 0x24(_d), 0, 0; psq_l f0, 0x2c(_s), 0, 0; psq_st f0, 0x2c(_d), 0, 0 }
    }
    n->b34 = self->b34;
    n->b35 = self->b35;
    n->l38 = self->l38;
    n->l3c = self->l3c;
    fn_80025440(&n->a4c, &self->a4c);
    fn_80025440(&n->a64, &self->a64);
    n->b7c = self->b7c;
    fn_8012107C(self, obj, n, flag);
    return n;
}

// ---- 0x80175A94: reinitialise the player for a new loop
// NONMATCHING: 94.1% register allocation of the flag/zero locals; a store is placed differently
extern "C" void fn_80175A94(BVO* self) {
    float zf = lbl_8054F060;
    long zero = 0;
    unsigned char fl = self->b60;
    self->p44 = (void*)zero;
    self->f40 = zf;
    self->l78 = zero;
    if (fl) {
        self->player->b1c |= 2;
        if (self->a4c.count != 0) {
            void* first = *(void**)self->a4c.data;
            if (self->player->u0c != (unsigned long)first) {
                if (fn_802701B4() == 0) fn_8006D598(lbl_80427EF8);
                fn_801766E4(self, first, 0);
            }
            fn_80272730(self->player);
            fn_8017616C(self, 0);
        }
    } else {
        fn_801766E4(self, 0, 0);
        self->player->b1c = self->player->b1c & 0xfd;
    }
    fn_801210A4(self);
    self->player->f9();
}

// ---- 0x80175B98: per-frame apply (background video placement / subtitles)
// NONMATCHING: 94.1% argument load order before fn_802730BC (register allocation)
extern "C" void fn_80175B98(BVO* self) {
    if (fn_80282558(lbl_8054E178) == 0) {
        if (self->player && self->player->p38 && (self->player->b1d & 1) && fn_802726B4(self->player) != 0) {
            fn_802730BC(self->player, self->b34, &self->f2c, &self->f24);
            void* m = self->p44;
            if (m == 0) {
                long r = 0;
                if (self->l38) r = LOA_pt_KeySearchRealAddress__FUlUl(self->l38, 0);
                if (r) m = po_ModifierGetByType__3ViDFP8TOOarrayUsUl(lbl_8054DD84, (char*)r + 0x2c, 0xd, self->l3c);
            }
            if (m && (*(unsigned short*)(*(char**)((char*)m + 0x34) + 6) & 1)) {
                unsigned long id = *(unsigned long*)((char*)self->player->p38 + 0xc);
                if (lbl_8054D198 != id) {
                    lbl_8054D198 = id;
                    for (unsigned long i = 0; i < *(unsigned long*)(*(char**)((char*)m + 0x24) + 4); i++)
                        fn_80196F4C(*(void**)((char*)m + 0x24), (char*)m + 0x28, i, 1, 0, self->f40 + fn_802728C0(self->player));
                } else {
                    self->p44 = 0;
                    self->f40 = lbl_8054F060;
                }
            }
        }
        if ((unsigned long)self->player == lbl_8054E128) {
            lbl_8054E178->BVO_SetBgVideO((K3D_texpro_video*)self->player);
            lbl_8054E178->BVO_SetViewports(self->b35);
            lbl_8054E178->BVO_SetPlayOnBackground(self->b48 == 0);
        }
    }
}

// ---- 0x80175D30
// NONMATCHING: 93.9% register allocation of the float argument
extern "C" void fn_80175D30(BVO* self, long flag, float f) {
    if (flag != 0) {
        long r = fn_800AE6B0();
        self->p44 = (void*)r;
        if (r == 0) {
            fn_80175DB4(lbl_80427F2C);
            return;
        }
        self->f40 = f;
        return;
    }
    self->f40 = lbl_8054F060;
    self->p44 = 0;
}

// ---- 0x80175DB4: error print (vararg), its body is empty in the release build
extern "C" void fn_80175DB4(const char*, ...) {
}

// ---- 0x80175E04
// NONMATCHING: 99.4% register allocation of the result flag
extern "C" long fn_80175E04(BVO* self) {
    long v = 0;
    BVOPl* pl = self->player;
    if (pl && fn_80272478() != 0) v = 1;
    return v;
}

// ---- 0x80175E4C (pilot, kept as is apart from the struct rename)
extern "C" long fn_80175E4C(BVO* m, unsigned long idx) {
    if (m->player) {
        if (idx < m->a4c.count) {
            void* it = *(void**)(m->a4c.data + idx * m->a4c.stride);
            if (it) {
                if (it != fn_802726B4(m->player)) fn_801766E4(m, it, 0);
                fn_802723FC(m->player);
                if (fn_802724AC(m->player)) fn_801B6388(lbl_8054DD84->x9cc0, 0);
                else fn_8017616C(m, idx);
                return 1;
            }
        } else {
            char buf[0x100];
            fn_8003C590(buf, "[BackgroundVideO]ERR0005: Invalid Bink Index: %i\n", idx);
            fn_800D196C(buf);
        }
    }
    return 0;
}

// ---- 0x80175F34
extern "C" long fn_80175F34(BVO* self) {
    if (self->player) {
        if (self->l78) fn_801B6388(lbl_8054DD84->x9cc0, 1);
        return fn_802720B0(self->player);
    }
    return 0;
}

// ---- 0x80175F98
// NONMATCHING: 89.2% store order: the target stores p44, copies a, then stores f40 (the compiler puts f40 first)
extern "C" long fn_80175F98(BVO* self, long a) {
    long zero = 0;
    BVOPl* pl = self->player;
    float zf = lbl_8054F060;
    self->p44 = (void*)zero;
    self->f40 = zf;
    if (pl) {
        if (self->l78) {
            lbl_8054DD84->x9cc0->Stop();
            lbl_8054DD84->x9cc0->Clear();
            self->l78 = 0;
        }
        return fn_80272018(self->player, a);
    }
    return 0;
}

// ---- 0x8017602C
extern "C" long fn_8017602C(BVO* self, unsigned long idx) {
    if (self->player) {
        if (idx < self->a4c.count) {
            fn_8026F590(*(void**)(self->a4c.data + idx * self->a4c.stride), 1);
        } else {
            char buf[0x100];
            fn_8003C590(buf, "[BackgroundVideO]ERR0005: Invalid Bink Index: %i\n", idx);
            fn_800D196C(buf);
        }
    }
    return 0;
}

// ---- 0x801760A4: index of a sound/handle in the list, or -1
// NONMATCHING: 99.7% register allocation of the loop counter
extern "C" long fn_801760A4(BVO* self) {
    if (self->player) {
        unsigned long t = fn_802701C4();
        if (t) {
            for (unsigned long i = 0; i < self->a4c.count; i++) {
                if (*(unsigned long*)(self->a4c.data + i * self->a4c.stride) == t) return (long)i;
            }
        }
    }
    return -1;
}

// ---- 0x80176124
extern "C" long fn_80176124(BVO* self) {
    if (self->player) return fn_802724AC(self->player);
    return 0;
}

// ---- 0x8017613C
float BVO::GetCurrentFrame() {
    if (player) return fn_80272908(player);
    return 0.0f;
}

// ---- 0x80176154
float BVO::fGetLength() {
    if (player) return fn_8027287C(player);
    return 0.0f;
}

// ---- 0x8017616C: select a subtitle text for the current index
extern "C" void fn_8017616C(BVO* self, unsigned long idx) {
    if (idx < self->a64.count) {
        char* e = self->a64.data + idx * self->a64.stride;
        if (*(long*)(e + 4) != 0) {
            unsigned short* s = TXT::pwz_EvalToWString((TXT_tt_TextEval_*)e);
            if (s != 0) {
                lbl_8054DD84->x9cc0->SetText(s);
                lbl_8054DD84->x9cc0->l28 = 1;
                lbl_8054DD84->x9cc0->Play();
                self->l78 = 1;
                return;
            }
            self->l78 = 0;
            return;
        }
        lbl_8054DD84->x9cc0->Stop();
    }
}

// ---- 0x80176224
extern "C" unsigned long fn_80176224() {
    return 0x80;
}

// ---- 0x8017622C: Bink load callback (parses the BVO data block)
// NONMATCHING: 98.6% one extra register move after fn_801216E8
void* BVO::p_Callback_LoadBVO(LOA_tt_Ref* arg0) {
    long sp10;
    long spC;
    long sp8;
    BVO* temp_r31;
    long lp;

    sp10 = (long)fn_8003101C(lbl_8054DD80, arg0, &spC, 0, 0, -1);
    if (sp10 == 0) return 0;
    temp_r31 = fn_8017566C(arg0->o8, 0, 0);
    long t2 = fn_801216E8(temp_r31, sp10, arg0->u4);
    sp10 = t2;
    if (sp10 == 0) {
        if (temp_r31) ((BVO_View*)temp_r31)->f0(1);
        return 0;
    }
    lp = temp_r31->player->f5();
    sp10 = lp;
    temp_r31->f24 = fn_8002CE54(&sp10, 2, 0);
    temp_r31->f28 = fn_8002CE54(&sp10, 2, 0);
    temp_r31->f2c = fn_8002CE54(&sp10, 2, 0);
    temp_r31->f30 = fn_8002CE54(&sp10, 2, 0);
    temp_r31->b34 = fn_8002C964(&sp10, 2, 0);
    if (temp_r31->s0a < 1) {
        fn_8002C964(&sp10, 2, 0);
    }
    temp_r31->b35 = fn_8002C964(&sp10, 2, 0);
    if (temp_r31->s0a >= 1) {
        temp_r31->l38 = fn_8002CCDC(&sp10, 2, 0, 0);
        temp_r31->l3c = fn_8002CCDC(&sp10, 2, 0, 0);
    }
    if (temp_r31->s0a >= 2) {
        temp_r31->b48 = fn_8002C964(&sp10, 2, 0);
    } else {
        temp_r31->b48 = 0;
    }
    if (temp_r31->s0a >= 3) {
        spC = fn_8002CCDC(&sp10, 2, 0, 0);
        if (spC != 0) {
            fn_80025120(&temp_r31->a4c);
            fn_80025094(&temp_r31->a4c, 4, spC, 1);
            for (unsigned long var_r29 = 0; var_r29 < (unsigned long)spC; var_r29++) {
                long v = fn_8002CCDC(&sp10, 2, 0, 0);
                temp_r31->a4c.count = temp_r31->a4c.count + 1;
                *(long*)(temp_r31->a4c.data + (temp_r31->a4c.count - 1) * temp_r31->a4c.stride) = v;
            }
        }
    } else {
        sp8 = (long)fn_802726B4(temp_r31->player);
        if (sp8 != 0) {
            fn_80025230(&temp_r31->a4c, &sp8);
        }
    }
    temp_r31->player->u0c = 0;
    if (temp_r31->s0a >= 4) {
        temp_r31->b60 = fn_8002C964(&sp10, 2, 0);
    } else {
        temp_r31->b60 = 0;
    }
    if (temp_r31->s0a >= 5) {
        spC = fn_8002CCDC(&sp10, 2, 0, 0);
        if (spC != 0) {
            fn_80025120(&temp_r31->a64);
            fn_80025094(&temp_r31->a64, 8, spC, 1);
            for (unsigned long var_r28 = 0; var_r28 < (unsigned long)spC; var_r28++) {
                long v1 = fn_8002CCDC(&sp10, 2, 0, 0);
                long v2 = fn_8002CCDC(&sp10, 2, 0, 0);
                temp_r31->a64.count = temp_r31->a64.count + 1;
                unsigned long* e = (unsigned long*)(temp_r31->a64.data + (temp_r31->a64.count - 1) * temp_r31->a64.stride);
                e[1] = v1;
                e[0] = v2;
            }
        }
    } else {
        long n = temp_r31->a4c.count;
        fn_80025094(&temp_r31->a64, 8, n, 1);
        temp_r31->a64.count = n;
        memset(temp_r31->a64.data, 0, n * 8);
    }
    if (temp_r31->s0a >= 6) {
        temp_r31->b7c = fn_8002C964(&sp10, 2, 0);
    } else {
        temp_r31->b7c = 0;
    }
    if (temp_r31->s0a >= 7) {
        unsigned long var_r29_2 = 0;
        long temp_r28 = BIG_b_IsBinaryData__Fv();
        for (; var_r29_2 < temp_r31->a4c.count; var_r29_2++) {
            fn_8026FCC8(*(void**)(temp_r31->a4c.data + var_r29_2 * temp_r31->a4c.stride), temp_r28);
        }
    }
    fn_801217E8(temp_r31, arg0->o8);
    return temp_r31;
}

// ---- 0x80176648: BVO::Load(OBJ*, unsigned long, void**)
long BVO::Load(OBJ* obj, unsigned long ul, void** pp) {
    fn_800312A4(ul, pp, &BVO::p_Callback_LoadBVO, obj, 0);
    return 1;
}
