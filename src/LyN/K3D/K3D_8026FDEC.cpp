// K3D Bink video player engine functions, 0x8026FDEC-0x802702D8. The player is found by key through
// LOA_pt_KeySearchAddress; its object at +0x30 must report the name "Bink Player" (virtual slot 0x14).
// Globals: lbl_8054E128 = current player object; lbl_8054E120/E14C/E148/E140/D23C = Bink state words.

// Engine and SDK callees (declared, defined elsewhere)
void* LOA_pt_KeySearchAddress(unsigned long key, unsigned long flags);
int STD_strcmp(const char* a, const char* b);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_802722E0(void* o, long b);
extern "C" void fn_802723FC(void* o);
extern "C" long fn_802724AC(void* o);
extern "C" void fn_802725E4(void* o, long b);
extern "C" long fn_80272018(void* o, long flag);
extern "C" long fn_80272450(void* o);
extern "C" void fn_802720B0(void* o);
extern "C" void fn_80272184(void* o);
extern "C" void fn_80272398(void* o);
extern "C" float fn_8027287C(void* o);
extern "C" long fn_80272478(void* o);
extern "C" long fn_80272D6C(void* o, long b);
extern "C" long fn_8026F590(long a, long b);
extern "C" void fn_802702D8(void* self);

extern void* lbl_8054E128;
extern void* lbl_8054E120;
extern void* lbl_8054E14C;
extern void* lbl_8054E148;
extern void* lbl_8054E140;
extern long lbl_8054D23C;
extern char lbl_80470A10[0x30];
extern char lbl_804A807C[0x480];

// Bink player object: slot 0x14 is the 4th virtual function (slots start at 8 + 4*index).
struct K3D_BinkObj_ {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual const char* Name();
};

// Bink player record (flags at +0, object pointer slot at +0x30).
struct K3D_BinkPlayer_ {
    unsigned long flags;
    char pad4[0x2c];
    void** obj;
};

// Finds the player for a key: returns its object if the flags say active and the name is "Bink Player".
extern "C" void* fn_8026FDEC(long key) {
    void** slot = (void**)LOA_pt_KeySearchAddress(key, 0);
    if (slot == 0) return 0;
    K3D_BinkPlayer_* p = (K3D_BinkPlayer_*)*slot;
    if (p->flags & 8) {
        if (STD_strcmp(((K3D_BinkObj_*)*p->obj)->Name(), "Bink Player") == 0) return *p->obj;
        return 0;
    }
    return 0;
}

extern "C" long fn_8026FE80() {
    if (lbl_8054E128 == 0) return 0;
    return fn_80272018(lbl_8054E128, 0);
}

extern "C" long fn_8026FEA0(long key) {
    void* o = fn_8026FDEC(key);
    if (lbl_8054E128 == o) {
        if (fn_80272450(o) != 0) {
            fn_80272018(o, 0);
            return 1;
        }
    }
    return 0;
}

extern "C" long fn_8026FEFC(long key) {
    void* o = fn_8026FDEC(key);
    if (o != 0) {
        fn_802720B0(o);
        return 1;
    }
    return 0;
}

extern "C" long fn_8026FF34(long key) {
    void* o = fn_8026FDEC(key);
    if (o != 0) return fn_802724AC(o);
    return 0;
}

extern "C" long fn_8026FF68() {
    char* p = (char*)lbl_8054E128;
    if (p == 0 || (*(unsigned char*)(p + 0x1d) & 1) == 0) return 0;
    fn_802720B0(p);
    return 1;
}

extern "C" long fn_8026FFB0() {
    char* p = (char*)lbl_8054E128;
    if (p == 0 || (*(unsigned char*)(p + 0x1d) & 2) == 0) return 0;
    fn_80272184(p);
    return 1;
}

extern "C" long fn_8026FFF8(long key) {
    void* o = fn_8026FDEC(key);
    if (o != 0) {
        fn_80272398(o);
        return 1;
    }
    return 0;
}

extern "C" long fn_80270030(long key) {
    void* o = fn_8026FDEC(key);
    if (o != 0) {
        fn_802723FC(o);
        return 1;
    }
    return 0;
}

extern "C" long fn_80270068(long key, long b) {
    void* o = fn_8026FDEC(key);
    if (o != 0) {
        fn_802722E0(o, b);
        return 1;
    }
    return 0;
}

extern "C" long fn_802700B0(long a) {
    void* g = lbl_8054E128;
    if (g == 0) return 0;
    fn_802722E0(g, a);
    return 1;
}

extern "C" long fn_802700F0(long key, float* out) {
    void* o = fn_8026FDEC(key);
    if (o != 0) {
        *out = fn_8027287C(o);
        return 1;
    }
    return 0;
}

extern "C" long fn_80270138(float* out) {
    void* g = lbl_8054E128;
    if (g == 0) return 0;
    *out = fn_8027287C(g);
    return 1;
}

extern "C" long fn_80270184() {
    void* g = lbl_8054E128;
    if (g == 0) return 0;
    return fn_80272478(g);
}

extern "C" long fn_802701A0() {
    return fn_80272D6C(lbl_8054E14C, 1);
}

extern "C" long fn_802701AC(long a) {
    return fn_8026F590(a, 1);
}

extern "C" long fn_802701B4() {
    return lbl_8054D23C;
}

extern "C" long fn_802701BC() {
    return (long)lbl_8054E148;
}

extern "C" long fn_802701C4() {
    return (long)lbl_8054E140;
}

extern "C" long fn_802701CC(long key, long b) {
    void* o = fn_8026FDEC(key);
    if (o != 0) {
        fn_802725E4(o, b);
        return 1;
    }
    return 0;
}

extern "C" long fn_80270214(long key, long idx) {
    void* o = fn_8026FDEC(key);
    if (o != 0) {
        void** tbl = *(void***)((char*)o + 0x24c);
        fn_802725E4(o, (long)tbl[idx]);
        return 1;
    }
    return 0;
}

extern "C" void fn_80270264(void* self) {
    *(void**)self = (void*)lbl_80470A10;
}

extern "C" void* fn_80270274(void* self, short flags) {
    if (self != 0 && flags > 0) fn_800403C4(&lbl_804A807C, self);
    return self;
}

extern "C" void fn_802702C4(void* self, void* g, long v) {
    lbl_8054E120 = g;
    *(long*)((char*)self + 4) = v;
}

extern "C" void fn_802702D0(void* self) {
    fn_802702D8(self);
}
