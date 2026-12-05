// K3D_material_WiiMultiTex sub-texture accessors (0x80228218-0x802285E0) and K3D_material_WiiPaint
// (0x80228618-0x80228C40 and the record helpers up to 0x80228FDC) (packet D0117).
// Layouts: WiiMultiTex is 0x2c bytes (count +0x1c, sub-texture records +0x20 at 0x50 each, default float +0x24).
// WiiPaint adds a TOO-style item array at +0x2c (data +0x2c, stride +0x30, count +0x38); each block is a word
// count followed by 0x50-byte item records. An item record: object ref +0x00, bytes +0x04/+0x05 (from the
// object's +0x11/+0x12), level desc +0x06, 0x1c UV bytes +0x0c, modifier count byte +0x28, modifier list
// +0x2c, state pointer +0x48, word +0x4c.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern void* lbl_8054E178;                       // K3D video/render root
extern char __vt__21K3D_material_WiiPaint[0x98];  // WiiPaint vtable

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);                       // alloc
extern "C" void fn_800403C4(void* heap, void* p);                                   // K3D heap free
extern "C" void fn_80026924(void* desc, unsigned long value);                       // level desc setter
extern "C" void fn_800268F4(unsigned long* out, void* desc);                        // level desc getter
extern "C" void fn_8022BC30(void* self, unsigned long key);                         // SetSubTexFloat2 default (no-op)
extern "C" void fn_80227AC8(void* self, void* desc, long key, unsigned long value); // level desc setter by key
extern "C" void* fn_80226F68(void* self, unsigned long arg);                        // WiiMultiTex ctor
extern "C" void fn_80226FE4(void* self, long flags);                                // WiiMultiTex dtor
extern "C" void fn_80227108(void* self, unsigned long flags);                       // base destroy
extern "C" void fn_80226EE0(void* rec);                                             // item reset
extern "C" void fn_80229588(void* self, void* dst, void* src);                      // item copy
extern "C" void StartLevelBasic__24K3D_material_WiiMultiTexFv(void* self);
extern "C" void fn_80025884(void* arr);                                             // item array ctor
extern "C" void fn_800258C0(void* arr, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_80025044(void* arr, long flags);                                 // item array dtor
extern "C" void fn_80025120(void* arr);                                             // item array clear
extern "C" void* fn_80025A9C(void* arr, unsigned long key, unsigned long flags);    // item array lookup
extern "C" void fn_80025230(void* out, void* rec);                                  // texture list add
extern "C" void fn_8027DA78(void* mgr, void* handle);                               // release handle
extern "C" unsigned long fn_8002CCDC(char** cur, long kind, long a, long b);       // stream read
extern "C" void fn_80083024(const char* fmt, const char* who, ...);                 // error print
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* __ct__23K3D_UVModifier_RotationFv(void* self);
extern "C" void* __ct__20K3D_UVModifier_ScaleFv(void* self);
extern "C" void* __ct__26K3D_UVModifier_TranslationFv(void* self);
void LOA_AddRefToAddress(void* p, long n);
long BIG_b_IsBinaryData();

class K3D_material_tt_UVParams;
class TOOarray;
void* K3D_UVParams_Find(const K3D_material_tt_UVParams* self, unsigned long key, unsigned long reset);
class K3D_S {
public:
    void SetSamplerBindAddressing(unsigned long handle, unsigned char a, unsigned char b);
};


// UV modifier object as seen through its vtable: 0xC bytes of data precede the vptr (slot i at 8 + 4*i).
struct K3D_UVMod_ {
    char hdr[0xC];
    virtual void Delete(long del);          // 0x08
    virtual unsigned long vf0c();
    virtual unsigned long vf10();
    virtual void vf14();
    virtual const char* vf18();
    virtual void Reinit();                  // 0x1C
    float f10, f14, f18, f1c;               // 0x10..0x1C
};

inline float& FieldF(void* p, unsigned long off) { return *(float*)((char*)p + off); }
inline char* K3D_SubFind(const void* base, unsigned long mode) {
    return (char*)K3D_UVParams_Find((const K3D_material_tt_UVParams*)((const char*)base + 8), mode, 1);
}

// Base material template. Vtable slots sit at 4*index (0x00-0x4c declared here).
class K3D_material_template {
public:
    virtual void vf08(long flags);          // first slot at 0x08 (two vtable header words are implicit)
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();                    // 0x34: reinit
    virtual void vf38();
    virtual long b_Copy(K3D_material_template* src, unsigned long flags);   // 0x3c
    virtual void vf40();
    virtual void vf44(void* list);
    virtual unsigned long vf48();           // 0x48: class name pointer (spstr)
    virtual unsigned long vf4c();
    void InvalidateColorAdjust();

    unsigned long w04;
    unsigned char b08;
    unsigned long w0c, w10, w14, w18;
};

class K3D_material_WiiMultiTex : public K3D_material_template {
public:
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual float GetSubTexFloat(unsigned long sub, unsigned long key) const;                     // 0x70
    virtual void SetSubTexFloat(unsigned long sub, unsigned long key, float value, unsigned long flag); // 0x74
    virtual void SetSubTexFloat2(unsigned long sub, unsigned long key, float a, float b, unsigned long flag); // 0x78
    virtual unsigned long GetSubTexU32(unsigned long sub, unsigned long key) const;               // 0x7c
    virtual void SetSubTexU32(unsigned long sub, unsigned long key, unsigned long value);         // 0x80
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();

    void* GetSubTexPointer(unsigned long sub, unsigned long key) const;

    unsigned long count;                    // 0x1c
    char* records;                          // 0x20 (0x50-byte sub-texture records)
    float defaultF;                         // 0x24
    unsigned long w28;                      // 0x28
};

// Item array of the paint: TOO-style array at +0x2c (data pointer, element stride, block count at +0x38).
struct K3D_PaintArr_ {
    char* data;                             // 0x00 (+0x2c)
    unsigned long stride;                   // 0x04 (+0x30)
    char pad08[4];
    unsigned long count;                    // 0x0c (+0x38)
    char tail[0x10];
};

// One paint item record (0x50 bytes).
struct K3D_PaintItem_ {
    void* obj;                              // 0x00
    unsigned char b04;                      // 0x04 (source +0x11)
    unsigned char b05;                      // 0x05 (source +0x12)
    char desc[6];                           // 0x06 level description (fn_80026924 target)
    char uv[0x1c];                          // 0x0c UV block
    unsigned char count;                    // 0x28 modifier count
    void* mods[6];                          // 0x2c modifier pointers
    unsigned char b44;                      // 0x44
    char pad45[3];
    void* state;                            // 0x48 (K3D_PaintState_*)
    unsigned long w4c;                      // 0x4c
};

// Level block returned by the item array lookup: a word count followed by the item records.
struct K3D_PaintBlock_ {
    unsigned long n;
    K3D_PaintItem_ items[1];
};

// State object reached from item +0x48: word +0x04 is a handle, bytes +0x11/+0x12 are flags.
struct K3D_PaintState_ {
    long HasTex() const { return w4 != 0; }  // inline test: keeps the handle reload of the target
    char p0[4];
    unsigned long w4;                       // 0x04 sampler handle
    char p8[9];
    unsigned char b11;
    unsigned char b12;
};

// Source object of fn_80228C40: flags at +0x11/+0x12.
struct K3D_PaintSrc_ {
    char p0[0x11];
    unsigned char b11;
    unsigned char b12;
};

class K3D_material_WiiPaint : public K3D_material_WiiMultiTex {
public:
    K3D_PaintArr_ items;                    // 0x2c
};

extern "C" void fn_80228BA8(K3D_PaintItem_* rec, unsigned long owner);             // item modifier reset
extern "C" void fn_80228B58(K3D_material_WiiPaint* self);                           // ResetLevelDesc

// 0x80228218 (SetSubTexFloat2): sub -1 = every sub-texture; key 6 / 9 / 0x12 pick a modifier and set its two floats.
void K3D_material_WiiMultiTex::SetSubTexFloat2(unsigned long sub, unsigned long key, float a, float b, unsigned long flag) {
    if (sub == 0xffffffff) {
        for (unsigned long i = 0; i < this->count; i++) {
            this->SetSubTexFloat2(i, key, a, b, flag);
        }
        return;
    }
    if (sub >= this->count) return;
    switch (key) {
    case 6: {
        char* m = K3D_SubFind(this->records + sub * 0x50, 2);
        if (m != 0) {
            FieldF(m, 0x10) = a;
            FieldF(m, 0x14) = b;
            if (flag != 0) ((K3D_UVMod_*)m)->Reinit();
        }
        break;
    }
    case 9:
    case 0x12: {
        char* m = K3D_SubFind(this->records + sub * 0x50, 1);
        if (m != 0) {
            FieldF(m, 0x10) = a;
            FieldF(m, 0x14) = b;
            if (flag != 0) ((K3D_UVMod_*)m)->Reinit();
        }
        break;
    }
    default:
        fn_8022BC30(this, key);
        break;
    }
}

// 0x80228370 (GetSubTexU32) const
unsigned long K3D_material_WiiMultiTex::GetSubTexU32(unsigned long sub, unsigned long key) const {
    if (sub >= this->count) return 0xffffffff;
    char* m;
    unsigned long tmp;
    switch ((long)key) {
    case 1:
    case 0x10001:
        fn_800268F4(&tmp, this->records + sub * 0x50);
        return tmp;
    case 2:
        return *(unsigned char*)(this->records + sub * 0x50 + 0x03);
    case 3:
        return *(unsigned char*)(this->records + sub * 0x50 + 0x46);
    case 0x15:
        m = K3D_SubFind(this->records + sub * 0x50, 4);
        if (m != 0) return *(unsigned long*)m;
        return 0xffffffff;
    case 0x16:
        m = K3D_SubFind(this->records + sub * 0x50, 2);
        if (m != 0) return *(unsigned long*)m;
        return 0xffffffff;
    case 0x17:
    case 0x18:
        m = K3D_SubFind(this->records + sub * 0x50, 1);
        if (m != 0) return *(unsigned long*)m;
        return 0xffffffff;
    default:
        return 0xffffffff;
    }
}

// 0x802284DC (SetSubTexU32): sub -1 = every sub-texture; key 1 also invalidates the colour adjustment.
void K3D_material_WiiMultiTex::SetSubTexU32(unsigned long sub, unsigned long key, unsigned long value) {
    if (sub == 0xffffffff) {
        for (unsigned long i = 0; i < this->count; i++) {
            this->SetSubTexU32(i, key, value);
        }
        return;
    }
    if (sub >= this->count) return;
    switch (key) {
    case 1:
        fn_80026924(this->records + sub * 0x50, value);
        this->InvalidateColorAdjust();
        break;
    case 0x10001:
        fn_80026924(this->records + sub * 0x50, value);
        break;
    case 2:
        *(unsigned char*)(this->records + sub * 0x50 + 0x03) = (unsigned char)value;
        break;
    default:
        fn_80227AC8(this, this->records + sub * 0x50, key, value);
        break;
    }
}

// 0x802285E0 (GetSubTexPointer) const: the record only for key 0xA0001.
void* K3D_material_WiiMultiTex::GetSubTexPointer(unsigned long sub, unsigned long key) const {
    if (sub >= this->count) return 0;
    if (key == 0xA0001) return this->records + sub * 0x50;
    return 0;
}

// 0x80228618 (ctor): base ctor, vtable, item array, 4 records, array init.
extern "C" void* fn_80228618(K3D_material_WiiPaint* self) {
    fn_80226F68(self, 0);
    *(void**)self = __vt__21K3D_material_WiiPaint;
    fn_80025884(&self->items);
    self->records = (char*)fn_8001CBD8(lbl_804A807C, 0x140);
    fn_800258C0(&self->items, 0x144, 0xa, 0);
    return self;
}

// 0x80228688 (deleting dtor): item array dtor, base dtor, free when flags > 0.
extern "C" void* __dt__21K3D_material_WiiPaintFv(K3D_material_WiiPaint* self, short flags) {
    if (self != 0) {
        if ((char*)self + 0x2c != 0) fn_80025044((char*)self + 0x2c, 0);
        fn_80226FE4(self, 0);
        if (flags > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// 0x802286FC (Destroy): release every item record, reset the level desc, then the base destroy.
extern "C" void Destroy__21K3D_material_WiiPaintFUl(K3D_material_WiiPaint* self, unsigned long flags) {
    if (lbl_8054E178 != 0) {
        K3D_PaintBlock_* blk;
        for (unsigned long i = 0; i < self->items.count; i++) {
            blk = (K3D_PaintBlock_*)(self->items.data + i * self->items.stride + 4);
            for (unsigned long j = 0; j < blk->n; j++) {
                fn_80228BA8(&blk->items[j], flags);
            }
        }
        fn_80228B58(self);
    }
    fn_80025120(&self->items);
    fn_80227108(self, flags);
}

// 0x802287AC (u32_Load): read the version word and the two stream words, returns bytes consumed.
extern "C" unsigned long u32_Load__21K3D_material_WiiPaintFPc(K3D_material_WiiPaint* self, char* p) {
    char* cur = p;
    unsigned long v = fn_8002CCDC(&cur, 2, 0, 0);
    if (v < 1) return 0;
    if (v > 1) {
        fn_80083024("[K3D]FAT0014: Can't load %s info, too recent for this LyN version (data version : %d, max supported : %d). \n",
                    "WiiPaint Material", v, 1);
        return 0;
    }
    self->w14 = fn_8002CCDC(&cur, 2, 0, 0);
    if (BIG_b_IsBinaryData() != 0) return 1;
    return (unsigned long)(cur - p);
}

#define WP_STATE(i) ((K3D_PaintState_*)((K3D_PaintItem_*)self->records)[i].state)

// 0x80228860 (StartLevelBasic): copy the items of the level block, set sampler addressing, then restore.
extern "C" void StartLevelBasic__21K3D_material_WiiPaintFv(K3D_material_WiiPaint* self) {
    unsigned char saveA[4];
    unsigned char saveB[4];
    K3D_PaintBlock_* blk = (K3D_PaintBlock_*)fn_80025A9C(&self->items, *(unsigned long*)((char*)lbl_8054E178 + 0x430), 0);
    if (blk != 0) {
        self->count = blk->n;
        for (unsigned long i = 0; i < self->count; i++) {
            fn_80229588(self, &((K3D_PaintItem_*)self->records)[i], &blk->items[i]);
            saveA[i] = WP_STATE(i)->b11;
            saveB[i] = WP_STATE(i)->b12;
            WP_STATE(i)->b11 = blk->items[i].b04;
            WP_STATE(i)->b12 = blk->items[i].b05;
            if (WP_STATE(i)->HasTex())
                ((K3D_S*)lbl_8054E178)->SetSamplerBindAddressing(WP_STATE(i)->w4, blk->items[i].b04, blk->items[i].b05);
        }
    } else {
        self->count = 1;
        fn_80226EE0(self->records);
        ((K3D_PaintItem_*)self->records)->b44 = 1;
        self->records[0] = 0;
        self->records[1] = 0;
        self->records[2] = 0;
        self->records[3] = 0;
    }
    StartLevelBasic__24K3D_material_WiiMultiTexFv(self);
    if (blk != 0) {
        for (unsigned long i = 0; i < self->count; i++) {
            WP_STATE(i)->b11 = saveA[i];
            WP_STATE(i)->b12 = saveB[i];
            if (WP_STATE(i)->HasTex())
                ((K3D_S*)lbl_8054E178)->SetSamplerBindAddressing(WP_STATE(i)->w4, saveA[i], saveB[i]);
        }
    }
}

// 0x80228A2C (spstr_GetClassName)
extern "C" const char* spstr_GetClassName__21K3D_material_WiiPaintFv(K3D_material_WiiPaint* self) {
    return "K3D_material_WiiPaint";
}

// 0x80228A38 (GetTextureList): add every item record to the list.
extern "C" void GetTextureList__21K3D_material_WiiPaintFP8TOOarray(K3D_material_WiiPaint* self, TOOarray* out) {
    K3D_PaintBlock_* blk;
    for (unsigned long i = 0; i < self->items.count; i++) {
        blk = (K3D_PaintBlock_*)(self->items.data + i * self->items.stride + 4);
        for (unsigned long j = 0; j < blk->n; j++) {
            fn_80025230(out, &blk->items[j]);
        }
    }
}

// 0x80228AC0 (b_Copy): accept only WiiPaint sources, copy the word at +0x14.
extern "C" long b_Copy__21K3D_material_WiiPaintFP21K3D_material_templateUl(K3D_material_WiiPaint* self,
                                                                          K3D_material_template* src,
                                                                          unsigned long flags) {
    if ("K3D_material_WiiPaint" == (const char*)(unsigned long)src->vf48()) {
        self->w14 = src->w14;
        if (flags != 0) self->vf40();
        return 1;
    }
    return 0;
}

// 0x80228B44 (pstr_GetClassName) const
extern "C" const char* pstr_GetClassName__21K3D_material_WiiPaintCFv(const K3D_material_WiiPaint* self) {
    return "K3D_material_WiiPaint";
}

// 0x80228B50 (u32_GetTemplateSize)
extern "C" unsigned long fn_80228B50(K3D_material_WiiPaint* self) {
    return 0x4c;
}

// 0x80228B58 (ResetLevelDesc): clear the count and reset the four records.
extern "C" void fn_80228B58(K3D_material_WiiPaint* self) {
    self->count = 0;
    for (unsigned long j = 0; j < 4; j++) {
        fn_80226EE0(self->records + j * 0x50);
    }
}

// 0x80228BA8 (item modifier reset): release the object if asked, free every modifier, clear the count.
extern "C" void fn_80228BA8(K3D_PaintItem_* rec, unsigned long owner) {
    if (owner != 0) fn_8027DA78((char*)lbl_8054E178 + 0x498, rec->obj);
    for (unsigned char i = 0; i < rec->count; i++) {
        void* m = rec->mods[i];
        if (m != 0) ((K3D_UVMod_*)m)->Delete(1);
        rec->mods[i] = 0;
    }
    rec->count = 0;
}

inline float WP_SafeInv(float v) { return v ? 1.0f / v : 1.0f; }

// Constants of OptCosSin_0_2pi (paired-single sin/cos on [0, 2*pi)).
static const float sCS_Lim[2] = {3.1415927f, 1.5707964f};       // pi, pi/2
static const float sCS_Hi[2] = {0.00761f, 0.03705f};              // x^4 terms (sin, cos)
static const float sCS_Lo[2] = {0.16605f, 0.4967f};               // x^2 terms (sin, cos), subtracted
static const float sCS_One = 1.0f;
static const float sCS_MOne = -1.0f;
static const float sCS_Pi = 3.1415927f;
static const float sCS_HalfPi = 1.5707964f;
static const float sCS_3HalfPi[2] = {4.712389f, 0.0f};
static const float sCS_SgnQ2[2] = {1.0f, -1.0f};
static const float sCS_SgnQ4[2] = {-1.0f, 1.0f};

// 0x80228C40 (item build): rotation, scale and translation modifiers for one item.
extern "C" void fn_80228C40(K3D_PaintItem_* rec, K3D_PaintSrc_* src, const float* uv, const float* scale,
                            unsigned long arg4, unsigned long arg5, register float angle) {
    LOA_AddRefToAddress(src, 1);
    rec->obj = src;
    rec->b04 = src->b11;
    rec->b05 = src->b12;
    fn_80026924(rec->desc, arg4);
    memcpy(rec->uv, uv, 0x1c);
    fn_80228BA8(rec, 0);

    // rotation modifier, angle stored negated
    K3D_UVMod_* r = (K3D_UVMod_*)fn_8001CBD8(lbl_804A807C, 0x2c);
    if (r != 0) r = (K3D_UVMod_*)__ct__23K3D_UVModifier_RotationFv(r);
    r->f10 = -angle;
    r->f14 = 0.0f;
    r->f18 = 0.0f;
    r->Reinit();
    rec->mods[rec->count++] = r;

    // scale modifier: reciprocal of the scale pair (1.0 when zero)
    K3D_UVMod_* s = (K3D_UVMod_*)fn_8001CBD8(lbl_804A807C, 0x20);
    if (s != 0) s = (K3D_UVMod_*)__ct__20K3D_UVModifier_ScaleFv(s);
    s->f10 = WP_SafeInv(scale[0]);
    s->f14 = WP_SafeInv(scale[1]);
    s->f18 = 0.0f;
    s->f1c = 0.0f;
    s->Reinit();
    rec->mods[rec->count++] = s;

    // translation modifier: 0.5 - scale * (uv rotated by the angle)
    K3D_UVMod_* t = (K3D_UVMod_*)fn_8001CBD8(lbl_804A807C, 0x24);
    if (t != 0) t = (K3D_UVMod_*)__ct__26K3D_UVModifier_TranslationFv(t);

    // angle in radians wrapped into (0, 2*pi) (fn_800ECD38 inlined)
    float a = 0.017453292f * r->f10;
    long n = (long)(a / 6.2831855f);
    n = (a >= 0.0f) ? n : n - 1;
    register float x = a - 6.2831855f * (float)n;
    if (x <= 0.0f || x >= 6.2831855f) x = 0.0f;

    // OptCosSin_0_2pi (0x801335C0) inlined as paired-single asm: sc = (sin x, cos x), then xx = (cos x, sin x).
    // Quadrant fold onto [0, pi/2] and the minimax polynomials sin ~ x(1 - 0.16605x^2 + 0.00761x^4),
    // cos ~ 1 - 0.4967x^2 + 0.03705x^4, sign pairs per quadrant. The constant 1.0 is loaded into the register of
    // the (dead) angle parameter: that reproduces the target's f31 (angle is declared `register` for this).
    // Native port: replace the block with sinf/cosf (or this polynomial) of x.
    register double k, c, sc, xx;
    register const float *pa, *pb, *pc;
    asm {
        la pa, sCS_Lim
        ps_merge00 xx, x, x
        psq_l k, 0(pa), 0, 0
        la pb, sCS_Hi
        la pc, sCS_Lo
        psq_l sc, 0(pb), 0, 0
        ps_cmpu0 cr0, xx, k
        psq_l c, 0(pc), 0, 0
        lfs angle, sCS_One
        bgt gt_pi
        ps_cmpu1 cr1, xx, k
        bgt cr1, gt_halfpi
        ps_mul k, xx, xx
        ps_msub sc, sc, k, c
        ps_madd k, sc, k, angle
        ps_mul sc, k, xx
        ps_merge01 sc, sc, k
        b done
    gt_halfpi:
        lfs k, sCS_HalfPi
        la r7, sCS_SgnQ2
        ps_sub xx, xx, k
        ps_sub xx, k, xx
        ps_mul k, xx, xx
        ps_msub sc, sc, k, c
        psq_l c, 0(r7), 0, 0
        ps_madd k, sc, k, angle
        ps_mul sc, k, xx
        ps_merge01 sc, sc, k
        ps_mul sc, sc, c
        b done
    gt_pi:
        lfs k, sCS_3HalfPi
        ps_cmpu0 cr0, xx, k
        bgt gt_3halfpi
        lfs k, sCS_Pi
        ps_sub xx, xx, k
        ps_mul k, xx, xx
        ps_msub sc, sc, k, c
        lfs c, sCS_MOne
        ps_madd k, sc, k, angle
        ps_mul sc, k, xx
        ps_merge01 sc, sc, k
        ps_mul sc, sc, c
        b done
    gt_3halfpi:
        ps_sub xx, xx, k
        lfs k, sCS_HalfPi
        la r7, sCS_SgnQ4
        ps_sub xx, k, xx
        ps_mul k, xx, xx
        ps_msub sc, sc, k, c
        psq_l c, 0(r7), 0, 0
        ps_madd k, sc, k, angle
        ps_mul sc, k, xx
        ps_merge01 sc, sc, k
        ps_mul sc, sc, c
    done:
        ps_merge10 xx, sc, sc
    }
    float sn = sc;
    float co = xx;

    float A = uv[0];
    float B = uv[1];
    t->f10 = 0.5f - s->f10 * (A * co) + s->f10 * (B * sn);
    t->f14 = 0.5f - s->f14 * (A * sn) - s->f14 * (B * co);
    t->Reinit();
    rec->mods[rec->count++] = t;

    rec->w4c = arg5;
}
