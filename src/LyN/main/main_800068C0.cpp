// Startup, engine init and the main loop of the game (main.dol `main` at 0x80006D40) plus its helpers.
// Literals are pooled from _f_rodata (0x804223C0) like the original.
#pragma pool_data on

extern "C" {
void OSFatal(const void* fg, const void* bg, const char* msg);
long long OSGetTime();
void VIInit();
void SCInit();
long SCCheckStatus();
void LCEnable();
void DVDSetAutoFatalMessaging(long);
unsigned long OSGetResetCode();
long OSEnableInterrupts();
char* strcpy(char*, const char*);
char* strcat(char*, const char*);
int strcmp(const char*, const char*);
void SCR2CPP_InitializeModels();
int fn_8003C590(char*, const char*, ...);
void fn_800068C0(const char*, ...);
void fn_800073FC(const char*, ...);
void fn_802C6430(const char*, ...);
void* fn_800401B0(void*, unsigned long, unsigned long, long);
void fn_800403C4(void*, void*);
void* fn_800400DC(void*, unsigned long, long);
void* __ct__5ViD_SFv(void*);
void* fn_80123568(void*, unsigned long);
long* fn_802CC540(long);
long fn_802D2640();
void fn_802D7700(long);
void fn_802D7570();
void fn_8003DDE0(void (*)());
void fn_80027020(long);
void fn_8003D8B8();
void fn_8006F3F8(void*, long);
void fn_80388444(void* (*)(unsigned long));
void fn_8038844C(void (*)(void*));
void fn_803883EC();
void fn_8038A890(void (*)(long*));
void fn_80386D4C(void*, void*, const char*);
void fn_80024D20(void*);
void fn_80024D24(void*);
void fn_80029984(void (*)(long, long));
void fn_8002998C(void (*)());
void fn_80029BE4(long);
void fn_80029C54();
long fn_80029CAC(long);
void fn_80029CD4(long);
long fn_80029CC0(long);
bool fn_80029B5C(long*);
unsigned long fn_80029BA0(long*);
void fn_8038CC84();
void fn_8038CDA0();
long fn_8003F760(const char*);
void fn_801654B8();
long fn_8002EDF0();
void fn_8006B9EC();
void fn_8006B958(long*);
void fn_8006F45C(void*);
long fn_80165678();
void fn_8006CD08(void*);
void fn_8006A95C(const char*);
long fn_800FE9BC();
void fn_800FE984(unsigned long lang);
void fn_800073C0(const char*);
void fn_80385F80();
long fn_800068B8();
void fn_800066B8();
void fn_80006AB0();
void fn_80006C28(long, long);
void fn_80006C78();
}

char* STD_strcat(char*, const char*);
int STD_strncmp(const char*, const char*, int);
void SpeakerHomeButtonStart();
void SpeakerHomeButtonFinish();

struct RVL_GameName { static void Init(); static const char* pszGetGameName(); };
struct RVL_DvdError { static void InitDvdError(); };
struct RVL_Reset { static void Init(); };
struct RVL_Messages { static void RegisterGameName(const char*); };
struct RVL_Home { static void ProcessHomeMenu(); };
struct TXT { static void SetCurrentLang(char*); };

struct MDF { void CallCallback(unsigned long, void*); };
struct ViD {
    void CallCallback(unsigned long, void*);
    void b_LoadList(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long*, unsigned long);
    void b_LoadGroup(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long*, unsigned long);
};
struct BIG { int b_Open(char*, unsigned long, unsigned long); };
struct BIG_S;
void CFG_Load(BIG_S*, unsigned long);
void CFG_ReadTarget();

// Sound object (lbl_8054E004): slot 12 (offset 0x38) is the init call used by main.
struct D71Snd_ {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual long s12(long);
};

// K3D render state root (lbl_8054E178): slot 1 (offset 0xC) is called with (0, 0) by main.
struct K3D_S {
    virtual void v0();
    virtual long v1(long, long);
};

// The ViD table container at lbl_8054DD84: pointer table at 0x40BC, stride 0x40C0, count 0x40C8.
struct D71ViD_ { char pad0[0x40bc]; char* arr; long stride; char pad1[4]; long n; };
// One entry of that table (0x2C base list, 0x30 stride, 0x38 count).
struct D71Lst_ { char pad0[0x2c]; char* base; long stride; char pad1[4]; long count; };
// Callback block lbl_804A09CC (0x8C bytes): mode, argument, handle.
struct D71Ev_ { long mode; long arg; long handle; char pad[0x8C - 12]; };
// Callback data block _f_bss.
struct D71Bss_ { long w0; long w1; long w2; long w3; long w4; float f5; float f6; float f7; float f8; float f9; };
// Heap record (stride 0x2C) of lbl_804A807C: eight slots, count, current value.
struct D71Rec_ { long slot[8]; long count; long cur; char pad[4]; };

extern void* lbl_8054DD84;
extern char lbl_804A807C[];
extern char lbl_804A0A58[];
extern D71Ev_ lbl_804A09CC;
extern D71Bss_ _f_bss;
extern bool lbl_8054DAE0;
extern long lbl_8054DAE4;
extern unsigned char lbl_8054DAE8;
extern long lbl_8054EA98;
extern long (*lbl_8054D0C8)();
extern void (*lbl_8054EA88)();
extern long (*lbl_8054EA9C)();
extern void (*lbl_8054EAA0)();
extern long lbl_8054EAA8;
extern long lbl_8054D12C;
extern long lbl_8054DC30;
extern long lbl_8054D170;
extern long lbl_8054D174;
extern long lbl_8054D128;
extern long lbl_8054D110;
extern unsigned long lbl_8054DD38;
extern long lbl_8054DD3C;
extern BIG* lbl_8054DD80;
extern D71Snd_* lbl_8054E004;
extern K3D_S* lbl_8054E178;
extern signed char lbl_8054DD7C;
extern char lbl_804AAED8[];
extern char lbl_8052F9E8[];
extern unsigned long lbl_8054F070;

// Variadic debug print helpers: empty in the release build.
extern "C" void fn_800068C0(const char*, ...) {}

// Heap wrappers around the K3D memory object lbl_804A807C (operator new / operator delete).
extern "C" void* fn_80006910(unsigned long size) {
    return fn_800401B0(lbl_804A807C, size, 0x20, 2);
}

extern "C" void fn_80006928(void* p) {
    fn_800403C4(lbl_804A807C, p);
}

// Copies the four-word header and five integer fields of the argument into _f_bss, as floats.
extern "C" void fn_80006938(long* src) {
    _f_bss.w0 = src[0];
    _f_bss.w1 = src[1];
    _f_bss.f5 = (float)src[2];
    _f_bss.f6 = (float)src[3];
    _f_bss.f7 = (float)src[4];
    _f_bss.f8 = (float)src[5];
    _f_bss.f9 = (float)src[6];
    lbl_8054DAE8 = 1;
}

extern "C" void* fn_80006A9C(void*, long);

// Forwards the callback 0x3ED0000 to every MDF object of the ViD table, then to the ViD itself.
extern "C" void fn_800069F0() {
    unsigned long n = ((D71ViD_*)lbl_8054DD84)->n;
    for (unsigned long i = 0; i < n; i++) {
        D71Lst_* lst = (D71Lst_*)fn_80006A9C(lbl_8054DD84, i);
        if (lst != 0) {
            unsigned long j;
            unsigned long count = lst->count;
            for (j = 0; j < count; j++) {
                void* item = *(void**)(lst->base + j * lst->stride);
                if (item != 0) {
                    ((MDF*)item)->CallCallback(0x3ed0000, &_f_bss);
                }
            }
        }
    }
    ((ViD*)lbl_8054DD84)->CallCallback(0x3ed0000, &_f_bss);
}

extern "C" void fn_80006AB0() {}

extern "C" long fn_80006AB4() {
    fn_80029984(0);
    fn_8002998C(0);
    SpeakerHomeButtonStart();
    fn_80029BE4(1);
    return 1;
}

extern "C" void fn_80006AF0() {
    SpeakerHomeButtonFinish();
    fn_80029C54();
    fn_80029984(fn_80006C28);
    fn_8002998C(fn_80006C78);
    for (long i = 0; i < 4; i++) {
        if (fn_80029CAC(i) == 0) {
            fn_80029CD4(i);
        }
    }
}

// Same walk as fn_800069F0 for the callback 0x3EC0000 and the block lbl_804A09CC (mode 1 also stores the handle of the pad).
extern "C" void fn_80006B5C(long pad, long mode, long arg) {
    D71Ev_* e = &lbl_804A09CC;
    e->mode = mode;
    e->arg = arg;
    if (mode == 1) {
        e->handle = fn_80029CC0(pad);
    }
    unsigned long n = ((D71ViD_*)lbl_8054DD84)->n;
    for (unsigned long i = 0; i < n; i++) {
        D71Lst_* lst = (D71Lst_*)fn_80006A9C(lbl_8054DD84, i);
        if (lst != 0) {
            unsigned long j;
            unsigned long count = lst->count;
            for (j = 0; j < count; j++) {
                void* item = *(void**)(lst->base + j * lst->stride);
                if (item != 0) {
                    ((MDF*)item)->CallCallback(0x3ec0000, &lbl_804A09CC);
                }
            }
        }
    }
    ((ViD*)lbl_8054DD84)->CallCallback(0x3ec0000, &lbl_804A09CC);
}

// Defined after its callers (fn_800069F0, fn_80006B5C) so that they call it out of line, as in the original.
extern "C" void* fn_80006A9C(void* viD, long i) {
    D71ViD_* v = (D71ViD_*)viD;
    return *(void**)(v->arr + i * v->stride);
}

extern "C" void fn_80006C28(long a, long b) {
    if (b == 0 && lbl_8054EA98 == 0) {
        if (fn_80029CAC(a) == 0) {
            fn_80029CD4(a);
        }
    }
}

extern "C" void fn_80006C78() {}

// Polls two input-state words (v = the pad index they report) and forwards changes through fn_80006B5C. The first one is a bool flag
// (fn_80029B5C returns 0/1): typing it bool keeps the raw r3 in the store and the compare (no clrlwi).
extern "C" void fn_80006C7C() {
    long v = 0;
    bool cur = fn_80029B5C(&v);
    if (cur != lbl_8054DAE0) {
        fn_80006B5C(v, 0, cur);
        lbl_8054DAE0 = cur;
    }
    if (lbl_8054DAE0 == 0) {
        long cur2 = fn_80029BA0(&v);
        if (cur2 != lbl_8054DAE4) {
            fn_80006B5C(v, 1, cur2);
            lbl_8054DAE4 = cur2;
        }
    }
}

extern "C" void fn_80006D0C() {
    if (lbl_8054DAE8 != 0) {
        fn_800069F0();
        lbl_8054DAE8 = 0;
    }
}

// Returns the heap record of the current slot: self + 0x18 + index * 0x2C.
extern "C" D71Rec_* fn_80007368(char* self) {
    long v;
    long* p = fn_802CC540(0);
    if (p != 0) {
        v = p[*(long*)(self + 0x388)];
    } else {
        v = 0;
    }
    return (D71Rec_*)(self + 0x18 + v * 0x2c);
}

extern "C" void fn_800073FC(const char*, ...) {}

// Entry point: GQR setup, command line, SDK and engine init, data loading and the main loop.
// NONMATCHING: 99.6% instruction-for-instruction identical. Only symbol names differ: the pooled literal base (target
// `_f_rodata`, the start of .rodata, vs our section symbol `...rodata.0`) and the string offsets, because the first 0x50
// bytes of the target's pool hold five version-string literals ("%s%d%s%s%s", ", pretest %d", "binarized", "not binarized",
// "%s %d.%d.%d%s, %s, %s") whose code is gone from the release build. Defining them as a 0x50-byte const array makes the
// offsets equal but the base symbol name still differs, so it was not added. Logic verified (all pool strings compared).
int main(int argc, char** argv) {
    // OSInitFastCast (SDK inline asm: GQR2..GQR5 = 4..7 quantisation types) and GQR6
    asm {
        li r3, 4
        oris r3, r3, 4
        mtspr GQR2, r3
        li r3, 5
        oris r3, r3, 5
        mtspr GQR3, r3
        li r3, 6
        oris r3, r3, 6
        mtspr GQR4, r3
        li r3, 7
        oris r3, r3, 7
        mtspr GQR5, r3
    }
    {
        register unsigned long q6 = 0x0F070F07;
        asm { mtspr GQR6, q6 }
    }
    OSGetTime();
    if (fn_802D2640() == 0) {
        char cmd[0x100];
        strcpy(cmd, argv[1]);
        for (long i = 2; i < argc; i++) {
            strcat(cmd, " ");
            strcat(cmd, argv[i]);
        }
        fn_802C6430("/sys/mpls_movie/player.dol", cmd, "", "ASPECT_RATIO_AUTO", 0);
    } else {
        if (argc > 1) {
            char* arg1 = argv[1];
            if (strcmp("MPLS_FIRST", arg1) == 0 || strcmp("MPLS_NORMAL", arg1) == 0) {
                argv[1] = argv[0];
                argv[0] = "";
            }
        }
    }

    RVL_GameName::Init();
    RVL_DvdError::InitDvdError();
    VIInit();
    fn_802D7700(1);
    fn_802D7570();
    SCInit();
    LCEnable();
    lbl_8054D0C8 = fn_800068B8;
    fn_8003DDE0(fn_800066B8);
    RVL_Reset::Init();
    lbl_8054EA88 = fn_80006AB0;
    RVL_Messages::RegisterGameName(RVL_GameName::pszGetGameName());
    DVDSetAutoFatalMessaging(0);
    unsigned long st;
    do {
        st = SCCheckStatus();
    } while (st == 1);
    if (st != 0) {
        fn_800068C0("SC init failed\n");
    }

    D71Rec_* rec = fn_80007368(lbl_804A807C);
    rec->cur = 1;
    rec->slot[++rec->count] = 1;

    D71Rec_* rec2 = fn_80007368(lbl_804A807C);
    void* mem = fn_800400DC(lbl_804A807C, 0x9CD0, rec2->cur);
    if (mem != 0) {
        mem = __ct__5ViD_SFv(mem);
    }
    lbl_8054DD84 = mem;

    D71Rec_* rec3 = fn_80007368(lbl_804A807C);
    if (rec3->count == 0) {
        rec3->cur = 0;
        rec3->count = -1;
    } else {
        rec3->cur = rec3->slot[--rec3->count];
    }

    if (argc < 2 || STD_strncmp(argv[1], "/forcecmdline", 13) != 0) {
        fn_8006A95C("/cfg-targetWII rs2.bbf");
    } else {
        char cmd2[0x100];
        cmd2[0] = 0;
        for (long i = 1; i < argc; i++) {
            STD_strcat(cmd2, argv[i]);
            STD_strcat(cmd2, " ");
        }
        fn_8003C590(lbl_804A0A58, "/cfg-targetWII rs2.bbf %s", cmd2);
        fn_8006A95C(lbl_804A0A58);
    }

    lbl_8054DC30 = lbl_8054D12C;
    if (lbl_8054DD7C == 0) {
        fn_800FE984(fn_800FE9BC());
    } else {
        TXT::SetCurrentLang((char*)&lbl_8054DD7C);
    }
    lbl_8054D170 = lbl_8054D174;
    if (lbl_804AAED8[0] == 0) {
        fn_800073C0("No BigFile selected");
        return -1;
    }
    lbl_8054D110 = 0x4000000;
    if (fn_80123568(lbl_8054DD84, 0x4000000) == 0) {
        return -1;
    }
    if (lbl_8054E004->s12(0) == 0) {
        fn_800073C0("Sound init failure.");
        return -1;
    }
    fn_80027020(0);
    if (lbl_8054E178->v1(0, 0) == 0) {
        fn_800073C0("Display init failure.");
        return -1;
    }
    fn_8003D8B8();
    fn_8006F3F8(lbl_8054DD84, 0);
    fn_80388444(fn_80006910);
    fn_8038844C(fn_80006928);
    fn_803883EC();
    fn_8038A890(fn_80006938);
    void* h1 = fn_800401B0(lbl_804A807C, 0x80000, 0x20, 2);
    void* h2 = fn_800401B0(lbl_804A807C, 0x18700, 0x20, 2);
    fn_80386D4C(h1, h2, "HomeButton2");

    fn_80024D20(lbl_8052F9E8);
    lbl_8054EAA8++;
    fn_80024D24(lbl_8052F9E8);

    lbl_8054EA9C = fn_80006AB4;
    lbl_8054EAA0 = fn_80006AF0;
    fn_80029984(fn_80006C28);
    fn_8002998C(fn_80006C78);

    unsigned long rc1 = OSGetResetCode() & 0xE0000000;
    unsigned long rc2 = OSGetResetCode() & 0x1FFFFFFF;
    long resetFlag = 0;
    if (rc1 == 0x80000000 && rc2 != 0) {
        resetFlag = 1;
    }
    if (resetFlag == 0) {
        fn_8038CC84();
        fn_8038CDA0();
    }

    fn_800073FC("Loading static rso...\n");
    if (fn_8003F760("/LynWiiRetail.sel") == 0) {
        fn_800068C0("[INIT] Can't load %s\n", "/LynWiiRetail.sel");
    }
    if (lbl_8054D128 != 0) {
        fn_801654B8();
    }
    fn_800073FC("Opening '%s' ... ", lbl_804AAED8);
    if (lbl_8054DD80->b_Open(lbl_804AAED8, 0, 0) == 0) {
        fn_800073C0("Can't open BigFile");
        return -1;
    }
    fn_800073FC("succeed (opening BigFile)\n");
    CFG_Load((BIG_S*)lbl_8054DD80, *(unsigned long*)((char*)lbl_8054DD80 + 0x450));
    if (fn_8002EDF0() == 0) {
        CFG_ReadTarget();
    }
    fn_8006B9EC();
    long tmp;
    fn_8006B958(&tmp);
    if (tmp == 0 && lbl_8054DD38 == 0) {
        fn_800073C0("Universe init failure");
        return -1;
    }

    fn_8006F45C(lbl_8054DD84);
    if (lbl_8054DD38 != 0) {
        *(unsigned long*)((char*)lbl_8054DD84 + 4) &= 0xFFFFFFFE;
        if (lbl_8054DD3C == 0) {
            ((ViD*)lbl_8054DD84)->b_LoadList(lbl_8054DD38, 0, 0, 0, 0, 0);
        } else {
            ((ViD*)lbl_8054DD84)->b_LoadGroup(lbl_8054DD38, 0, 0, 0, 0, 0);
        }
    } else {
        if (fn_80165678() != 0) {
            SCR2CPP_InitializeModels();
        }
    }

    for (;;) {
        fn_8006CD08(lbl_8054DD84);
        RVL_Home::ProcessHomeMenu();
        fn_80385F80();
        fn_80006C7C();
        fn_80006D0C();
        OSEnableInterrupts();
    }
}

// Fatal error with a white-on-black message.
extern "C" void fn_800073C0(const char* msg) {
    unsigned long fg, bg;
    bg = 0;
    fg = lbl_8054F070;
    OSFatal(&fg, &bg, msg);
}

// Global memory bootstrap object of this unit (R4: class INIT_MEM, in LyNmainWii.cpp). Its constructor
// (0x80007488, fn_80007488 = R4 __ct__8INIT_MEMFv) sets up the MEM_Manager_Concrete_WII heap lbl_804A807C
// and its destructor (0x80007510, fn_80007510 = R4 __dt__8INIT_MEMFv) destroys it; both are weak inline
// instances in packet D0357 and are only declared here. Defining the object makes the compiler emit the
// unit's static initializer __sinit_\LyNmainWii_cpp (0x8000744C): ctor call + __register_global_object(dtor).
// NOTE: `check` scores the compiler's initializer (named __sinit_\main_800068C0_cpp here) against the target
// __sinit_\LyNmainWii_cpp through tools/sinit_map.json.
// NONMATCHING: 98.3% (sinit) instruction-for-instruction identical; only three symbol NAMES differ: the ctor/dtor
// callees (fn_80007488 / fn_80007510 in config/RD2E41/symbols.txt, not yet renamed to __ct__8INIT_MEMFv /
// __dt__8INIT_MEMFv) and the compiler-made destructor-chain record (@319 here, lbl_804A0E58 in the target).
// With those three names applied to the target object the sinit is 100% exact (checked on a patched copy).
struct INIT_MEM {
    INIT_MEM();
    ~INIT_MEM();
};
INIT_MEM lbl_8054DAFC;
