// K3D batch key (bit set over a material's sub-list), K3D_material pool loading and K3D_material_SimpleSprite.
#include "LyN/lyn.h"

struct BIG_S;
struct LOA_tt_Ref;
struct TOOarray;

extern char lbl_804A807C[0x480];       // K3D heap manager
extern void* lbl_8054E0B0;             // SimpleSprite template kind singleton
extern void* lbl_8054E178;             // K3D video/render root
extern char __vt__21K3D_SimpleSprite_kind[];
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_802A5A10(void* p);

struct K3D_Tab_ {                      // lbl_804C15B4: table of 0x40-byte-ish entries, enabled by +0xc
    char* base;                        // 0x00
    unsigned long stride;              // 0x04
    unsigned long w08;                 // 0x08
    unsigned long enable;              // 0x0c
    char pad[0x10];
};
extern K3D_Tab_ lbl_804C15B4;

struct K3D_Ent_ {                      // entry of K3D_Tab_, value read at +0x40
    char pad[0x40];
    unsigned long v40;
};

struct K3D_BatchKey {                  // one bit per sub-item of a material
    unsigned long* bits;               // 0x00 (lbl_804A807C heap)
    unsigned long count;               // 0x04 words
    void Init(unsigned long n);
    void SetAt(unsigned long i);
};

struct K3D_material {                  // pool of sub-materials (0x18 bytes)
    unsigned short a0;                 // 0x00 bit 0 = already finalized
    unsigned short count;              // 0x02
    void** items;                      // 0x04
    unsigned long gen;                 // 0x08
    unsigned long flag;                // 0x0c
    unsigned long w10;                 // 0x10 (K3D_BatchKey lives here)
    unsigned long w14;                 // 0x14
    char* pc_LoadFromBuffer(char* pc, BIG_S* big);
    static K3D_material* p_Callback_LoadMaterial(LOA_tt_Ref* ref);
};

struct K3D_Item_ {                     // element of K3D_material::items
    unsigned short h0;                 // 0x00 0x1000 / 0x2000 flags
    unsigned short count;              // 0x02
    char pad4[8];
    void** subs;                       // 0x0c
    char pad10[0x10];
    unsigned long idx;                 // 0x20 index into lbl_804C15B4
    unsigned long v24;                 // 0x24
};

struct K3D_material_atomic {
    unsigned long u32_LoadFromBufferBeforeInst(char* pc);
    static void p_Callback_LoadMaterialAtomic(LOA_tt_Ref* ref);
};

// Vtable dummies: slot n lives at vtbl + 8 + 4n (no RTTI in this engine).
struct K3D_visual {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(void* a);
    virtual void s9(); virtual void s10();
    virtual long s11(void* a);
};

struct K3D_VideoRoot {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8();
    virtual void s9(void* kind);
};

struct K3D_template_kind {
    K3D_template_kind();
};

inline void* operator new(unsigned long, void* p) { return p; }
extern "C" void __ct__17K3D_template_kindFv(void* self);   // constructor by symbol: no null test of placement new

extern char __vt__25K3D_material_SimpleSprite[];

// No C++ virtuals here: the vptr (0x00) is stored by hand after the base call, the vcall is manual.
struct K3D_material_SimpleSprite {
    K3D_material_SimpleSprite();
    ~K3D_material_SimpleSprite();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    unsigned long u32_GetWantedRenderMask();
    unsigned long u32_GetUnwantedRenderMask();
    unsigned long u32_Load(char* pc);
    void AfterLoading(BIG_S* arg);
    void GetTextureList(TOOarray* arr);
    void EmptyCache();
    void Reinit();
    void b_Init();
    void Destroy(unsigned long arg);
    const char* pstr_GetClassName() const;
    const char* spstr_GetClassName();

    void** vptr;                       // 0x00 (set by hand, see ctor)
    char p04[0x10];                    // 0x04-0x13
    unsigned long w14;                 // 0x14 render mask (wanted)
    char p18[0x20];                    // 0x18-0x37
    unsigned long w38;                 // 0x38
    unsigned long w3c;                 // 0x3c
    unsigned long w40;                 // 0x40
    char p44[0x80];                    // 0x44-0xc3
    unsigned char b_c4;                // 0xc4
    unsigned char b_c5;                // 0xc5
    char pc6[6];
    unsigned long wcc;                 // 0xcc
    char pd0[0x60];                    // 0xd0-0x12f
    unsigned long w130;                // 0x130 sub block (fn_8022C5A0 / fn_8022C824 / fn_8022C5DC)
    char p134[3];
    unsigned char b137;                // 0x137 count
    void* items138[1];                 // 0x138 array of sub pointers
    char p13c[0x30];                   // 0x13c-0x16b
    void* h16c;                        // 0x16c
    void* h170;                        // 0x170
    unsigned long w174;                // 0x174
    unsigned long w178;                // 0x178
    float f17c;                        // 0x17c
    float f180;                        // 0x180
    float f184;                        // 0x184
    float f188;                        // 0x188
    float f18c;                        // 0x18c
    unsigned long w190;                // 0x190
    unsigned char b194;                // 0x194
    unsigned char b195;                // 0x195
    char p196[2];
    unsigned long w198;                // 0x198
    unsigned long w19c;                // 0x19c
    unsigned long w1a0;                // 0x1a0
};

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_80076B78(unsigned long size);
extern "C" long fn_8022AC94(void* o);
extern "C" unsigned long fn_8022AC14(void* self);
extern "C" void fn_8022AA10(void* self, unsigned long n);
extern "C" void fn_8022A908(void* self, unsigned long n);
extern "C" void* fn_8022A7F8(void* p);
extern "C" void fn_8022BA00(void* self);
extern "C" void fn_8022BA2C(void* self, long flag);
extern "C" void fn_8022BA7C(void* self);
extern "C" void fn_8022BB34(void* self, long arg);
extern "C" void fn_8022C5A0(void* sub);
extern "C" void fn_8022C5DC(void* sub, long arg);
extern "C" long fn_8022C824(void* data, void* dst);
extern "C" void fn_80025230(void* ctx, void* slot);
extern "C" void fn_800312A4(unsigned long id, void* slot, void* cb, long a, long b);
extern "C" void fn_8026EA58(void);
extern "C" long fn_8003101C(void* loader, void* src, long* out, long x, long y, long z);
extern "C" unsigned long fn_8002CC1C(long* cur, long n, long f);
extern "C" unsigned long fn_8002CCDC(long* cur, long n, long f, long g);
extern "C" float fn_8002CE54(long* cur, long n, long f);
extern "C" unsigned long fn_8002CD98(long* cur, long n, long f);
extern "C" void fn_8027D944(void* obj, void* arg, void* handle);
extern "C" void fn_8027DA78(void* mgr, void* handle);   // release handle
extern "C" void fn_80083024(const char* fmt, const char* who, ...);

// ---- batch key ----

extern "C" void* fn_8022ACD8(K3D_BatchKey* self, long flags) {
    if (self) {
        if (self->bits) fn_800403C4(lbl_804A807C, self->bits);
        self->bits = 0;
        if ((short)flags > 0) fn_802A5A10(self);
    }
    return self;
}

extern "C" void fn_8022AD44(K3D_BatchKey* key, K3D_material* m) {
    unsigned long n = m->count;
    key->Init(n / 32 + 1);
    for (unsigned long i = 0; i < n; i++) {
        if (m->items[i] && fn_8022AC94(m->items[i])) key->SetAt(i);
    }
}

void K3D_BatchKey::Init(unsigned long n) {
    if (!bits || count < n) {
        fn_800403C4(lbl_804A807C, bits);
        bits = (unsigned long*)fn_8001CBD8(lbl_804A807C, n * 4);
    }
    count = n;
    for (unsigned long i = 0; i < count; i++) bits[i] = 0;
}

void K3D_BatchKey::SetAt(unsigned long i) {
    bits[i >> 5] |= 1UL << (i & 31);
}

// ---- material pool loading ----

// NONMATCHING: 94% fn_8022AA10 / fn_8022A908 are K3D_material member functions in the original (this is evaluated
// before the count: the count lives in r0 and is converted at the call); as extern "C" calls the count stays in r3.
// Registers (ver/i/j) are verified against the target; rename the two callees to members in symbols.txt to finish.
char* K3D_material::pc_LoadFromBuffer(char* cur, BIG_S* big) {
    unsigned short j;
    unsigned short i;
    unsigned long ver;
    unsigned long r0;
    a0 = (unsigned short)((unsigned short)fn_8002CC1C((long*)&cur, 2, 0) & ~1);
    r0 = fn_8002CC1C((long*)&cur, 2, 0);
    ver = 0;
    if ((unsigned short)r0 == 0xFFFF) {
        ver = fn_8002CC1C((long*)&cur, 2, 0);
        r0 = fn_8002CC1C((long*)&cur, 2, 0);
    }
    unsigned short v = (unsigned short)ver;
    if (v > 4) {
        fn_80083024("[K3D]FAT0014: Can't load %s info, too recent for this LyN version (data version : %d, max supported : %d). \n",
                    "Material", v, 4);
        return 0;
    }
    if (v < 3) return 0;
    if (v >= 4) {
        fn_8022AA10(this, (unsigned short)r0);
        for (i = 0; i < count; i++) {
            unsigned long id = fn_8002CCDC((long*)&cur, 2, 0, 0);
            if (id) fn_800312A4(id, &items[i], (void*)K3D_material_atomic::p_Callback_LoadMaterialAtomic, 0, 0);
        }
        return cur;
    }
    fn_8022A908(this, (unsigned short)r0);
    for (j = 0; j < count; j++) {
        unsigned long used = ((K3D_material_atomic*)items[j])->u32_LoadFromBufferBeforeInst(cur);
        if (used == 0) {
            count = j + 1;
            break;
        }
        cur += used;
    }
    return cur;
}

K3D_material* K3D_material::p_Callback_LoadMaterial(LOA_tt_Ref* ref) {
    char* buf;
    K3D_material* pool;
    long size;
    buf = (char*)fn_8003101C(*(void**)ref, ref, &size, 0, 0, -1);
    if (!buf) return 0;
    unsigned long* st = (unsigned long*)fn_80007368(lbl_804A807C);
    st[9] = 1;
    unsigned long n = st[8] + 1;
    st[8] = n;
    st[n] = 1;
    unsigned long* st2 = (unsigned long*)fn_80007368(lbl_804A807C);
    pool = (K3D_material*)fn_800400DC(lbl_804A807C, 0x18, st2[9]);
    if (pool) pool = (K3D_material*)fn_8022A7F8(pool);
    unsigned long* st3 = (unsigned long*)fn_80007368(lbl_804A807C);
    unsigned long m = st3[8];
    if (m == 0) {
        st3[9] = 0;
        st3[8] = 0xFFFFFFFFUL;
    } else {
        unsigned long nm = m - 1;
        st3[8] = nm;
        st3[9] = st3[nm];
    }
    if ((unsigned long)size >= 4) pool->pc_LoadFromBuffer(buf, (BIG_S*)*(void**)ref);
    return pool;
}

// ---- K3D_visual / sub-material finalisation ----

extern "C" void fn_8022B144(K3D_material* self, void* arg, K3D_visual* vis) {
    K3D_Item_* item;
    unsigned long done = 0;
    unsigned long i = 0;
    if (vis) done = vis->s11(self);
    for (i = 0; i < self->count; i++) {
        item = (K3D_Item_*)self->items[i];
        if (!item) continue;
        if (lbl_804C15B4.enable) {
            K3D_Ent_* p = (K3D_Ent_*)(lbl_804C15B4.base + item->idx * lbl_804C15B4.stride);
            if (p && (item->h0 & 0x2000)) item->v24 = p->v40;
        }
        if (done && !(item->h0 & 0x1000)) continue;
        item->h0 = (unsigned short)(item->h0 & ~0x1000);
        unsigned long off, j;
        for (j = 0, off = 0; j < item->count; j++, off += 4) {
            ((K3D_visual*)*(void**)((char*)item->subs + off))->s8(arg);
        }
    }
    if (!(self->a0 & 1)) {
        self->a0 |= 1;
        fn_8022AC14(self);
    }
}

extern "C" long fn_8022B294(K3D_visual* self, K3D_material* m) {
    return 0;
}

// ---- K3D_material_SimpleSprite ----

// Dummy vtable view for the constructor's virtual call (slot 1, offset 0x0c).
struct K3D_VBase_ {
    virtual void s0();
    virtual void s1();
};

K3D_material_SimpleSprite::K3D_material_SimpleSprite() {
    fn_8022BA00(this);
    *(void**)this = __vt__25K3D_material_SimpleSprite;
    b_c4 = 0;
    b_c5 = 0;
    ((K3D_VBase_*)this)->s1();
}

K3D_material_SimpleSprite::~K3D_material_SimpleSprite() {
    fn_8022BA2C(this, 0);
}

void K3D_material_SimpleSprite::b_Init() {
    if (!lbl_8054E0B0) {
        void* k = fn_80076B78(0x28);
        if (k) {
            __ct__17K3D_template_kindFv(k);
            *(void**)k = __vt__21K3D_SimpleSprite_kind;
            ((unsigned char*)k)[0x1c] = 0;
            ((unsigned char*)k)[0x1d] = 0;
        }
        lbl_8054E0B0 = k;
        ((K3D_VideoRoot*)lbl_8054E178)->s9(k);
    }
    w190 = 1;
    w3c = 0;
    w40 = 0;
    fn_8022C5A0(&w130);
    wcc = 0;
    h16c = 0;
    h170 = 0;
    w174 = 1;
    w178 = 0;
    f188 = 1.0f;
    f184 = 1.0f;
    f180 = 1.0f;
    f17c = 1.0f;
    f18c = 1.0f;
    b194 = 1;
    b195 = 1;
    w198 = 0x02000000UL;
    w19c = 0;
    w1a0 = 0;
    w38 = 0;
    fn_8022BA7C(this);
}

void K3D_material_SimpleSprite::Destroy(unsigned long arg) {
    char* video = (char*)lbl_8054E178;
    if (video && arg) {
        if (h16c) fn_8027DA78(video + 0x498, h16c);
        if (h170) fn_8027DA78((char*)lbl_8054E178 + 0x498, h170);
    }
    fn_8022C5DC(&w130, arg);
    fn_8022BB34(this, arg);
}

unsigned long K3D_material_SimpleSprite::u32_GetWantedRenderMask() {
    w14 = 0x60000008UL;
    return 0x60000008UL;
}

unsigned long K3D_material_SimpleSprite::u32_GetUnwantedRenderMask() {
    return 0x00080003UL;
}

unsigned long K3D_material_SimpleSprite::u32_Load(char* cur) {
    unsigned long n;
    char* start = cur;
    unsigned long v;
    n = fn_8002CCDC((long*)&cur, 2, 0, 0);
    if (n < 6) return 0;
    v = fn_8002CCDC((long*)&cur, 2, 0, 0);
    w174 = fn_8002CCDC((long*)&cur, 2, 0, 0);
    f188 = fn_8002CE54((long*)&cur, 2, 0);
    f184 = fn_8002CE54((long*)&cur, 2, 0);
    f180 = fn_8002CE54((long*)&cur, 2, 0);
    f17c = fn_8002CE54((long*)&cur, 2, 0);
    f18c = fn_8002CE54((long*)&cur, 2, 0);
    if (v) fn_800312A4(v, &h16c, (void*)fn_8026EA58, 0, 0);
    long used = fn_8022C824((void*)cur, &w130);
    if (used == 0) return 0;
    cur += used;
    w190 = fn_8002CD98((long*)&cur, 2, 0);
    if (n > 6) {
        n = fn_8002CCDC((long*)&cur, 2, 0, 0);
        w178 = fn_8002CCDC((long*)&cur, 2, 0, 0);
        if (n) fn_800312A4(n, &h170, (void*)fn_8026EA58, 0, 0);
    }
    return cur - start;
}

void K3D_material_SimpleSprite::AfterLoading(BIG_S* arg) {
    fn_8027D944((char*)lbl_8054E178 + 0x498, arg, h16c);
    fn_8027D944((char*)lbl_8054E178 + 0x498, arg, h170);
}

void K3D_material_SimpleSprite::GetTextureList(TOOarray* arr) {
    if (h16c) fn_80025230(arr, &h16c);
    if (h170) fn_80025230(arr, &h170);
}

void K3D_material_SimpleSprite::EmptyCache() {
    w3c = 0;
    w130 |= 1;
}

struct K3D_Sub_Lead_ { char pad[0xc]; };      // leading data: the vptr sits at +0x0c
struct K3D_Sub_ : K3D_Sub_Lead_ {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5();
};

void K3D_material_SimpleSprite::Reinit() {
    for (unsigned char i = 0; i < b137; i++) {
        ((K3D_Sub_*)items138[i])->s5();
    }
}

const char* K3D_material_SimpleSprite::spstr_GetClassName() {
    return "K3D_material_SimpleSprite";
}

const char* K3D_material_SimpleSprite::pstr_GetClassName() const {
    return "K3D_material_SimpleSprite";
}
