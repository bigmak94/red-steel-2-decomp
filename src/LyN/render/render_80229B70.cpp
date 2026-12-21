// K3D_material_WiiRefraction and K3D_material_WiiSimpleTex (render TU at 0x80229B70-0x80229E98).
// Objects come from the K3D heap lbl_804A807C (fn_800400DC alloc, fn_800403C4 free).
#include "LyN/lyn.h"

struct K3D_material_template;
struct BIG_S;
struct TOOarray;

extern void* lbl_8054E178;              // K3D video/render root (+0x498 = scene manager)
extern char lbl_804A807C[0x480];        // K3D heap manager (table index at +0x388, 0x2c-byte entries)
extern char __vt__25K3D_material_WiiSimpleTex[];

extern "C" void fn_8027D944(void* mgr, BIG_S* big, unsigned long v);
extern "C" void fn_80025230(TOOarray* out, void* list);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);   // alloc
extern "C" void fn_800403C4(void* heap, void* p);                           // free
extern "C" unsigned long* fn_802CC540(long which);                          // heap table lookup
extern "C" void* fn_802296B0(void* self);                                   // material ctor wrapper, returns self
extern "C" long fn_8022BA84(void* self, void* src, unsigned long flags);
extern "C" void fn_8022CA10(void* dst, void* src);
extern "C" void fn_8022BC2C(void* self, unsigned long id, float v);         // base SetFloat (tail target)
extern "C" float fn_8022BC40(const void* self, unsigned long id);           // base GetFloat (tail target)
extern "C" void fn_80226F68(void* self, long kind);                         // base ctor (kind 1 = glow)
extern "C" void fn_80226FE4(void* self, long flags);                        // base dtor
extern "C" long fn_802272C4(void* self, void* data);                        // read block, returns bytes consumed
extern "C" unsigned long fn_8002CCDC(void* cursor, long mode, long a, long b);
extern "C" void fn_80083024(const char* fmt, const char* name, ...);        // K3D message printer

struct K3D_material_WiiRefraction {
    virtual void vfill0();   virtual void vfill1();   virtual void vfill2();   virtual void vfill3();   // slots 0x08..0x14
    virtual void vfill4();   virtual void vfill5();   virtual void vfill6();   virtual void vfill7();   // slots 0x18..0x24
    virtual void vfill8();   virtual void vfill9();   virtual void vfill10();  virtual void vfill11();  // slots 0x28..0x34
    virtual void vfill12();                                                                              // slot 0x38
    virtual long b_Copy(K3D_material_template* src, unsigned long flags);                                // slot 0x3c
    char pad_04[0x18];                  // 0x04..0x1b
    void* p1c;                          // 0x1c
    char pad_20[0xa4];                  // 0x20..0xc3
    unsigned long flags_c4;             // 0xc4 (bit 0 = dirty)
    char pad_c8[0x38];                  // 0xc8..0xff
    unsigned long a100;                 // 0x100 embedded list, first word
    char pad_104[0xc];                  // 0x104..0x10f
    float f110;                         // 0x110
    float f114;                         // 0x114
    char pad_118[0x24];                 // 0x118..0x13b (object size 0x13c)

    void AfterLoading(BIG_S* b);
    void GetTextureList(TOOarray* out);
    void EmptyCache();
    void Reinit();
    const char* spstr_GetClassName();
    const char* pstr_GetClassName() const;
    K3D_material_WiiRefraction* po_Duplicate(unsigned long flags);
    void SetFloat(unsigned long id, float v);
    float GetFloat(unsigned long id) const;
};

extern "C" unsigned long fn_80229BE0() { return 0x13c; }

struct K3D_material_WiiSimpleTex {
    ~K3D_material_WiiSimpleTex();
    inline void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    unsigned long u32_Load(char* data);
};

void K3D_material_WiiRefraction::AfterLoading(BIG_S* b) {
    fn_8027D944((char*)lbl_8054E178 + 0x498, b, a100);
}

void K3D_material_WiiRefraction::GetTextureList(TOOarray* out) {
    if (a100 == 0) return;
    fn_80025230(out, &a100);
}

void K3D_material_WiiRefraction::EmptyCache() {
    p1c = 0;
    flags_c4 |= 1;
}

void K3D_material_WiiRefraction::Reinit() {
    flags_c4 |= 1;
}

const char* K3D_material_WiiRefraction::spstr_GetClassName() {
    return "K3D_material_WiiRefraction";
}

const char* K3D_material_WiiRefraction::pstr_GetClassName() const {
    return "K3D_material_WiiRefraction";
}

K3D_material_WiiRefraction* K3D_material_WiiRefraction::po_Duplicate(unsigned long flags) {
    unsigned long* tab = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long idx = tab ? tab[*(unsigned long*)(heap + 0x388)] : 0;
    void* user = *(void**)(heap + idx * 0x2c + 0x3c);
    K3D_material_WiiRefraction* p = (K3D_material_WiiRefraction*)fn_800400DC(heap, 0x13c, user);
    if (p) p = (K3D_material_WiiRefraction*)fn_802296B0(p);
    p->b_Copy((K3D_material_template*)this, flags);
    return p;
}

long K3D_material_WiiRefraction::b_Copy(K3D_material_template* src, unsigned long flags) {
    if (fn_8022BA84(this, src, flags) == 0) return 0;
    fn_8022CA10((char*)this + 0xc4, (char*)src + 0xc4);
    return 1;
}

void K3D_material_WiiRefraction::SetFloat(unsigned long id, float v) {
    if (id - 0x100000 == 1) {
        if (v <= -1.0f || v >= 1.0f) {
            if (v <= -1.0f) v = -1.0f;
            else if (v >= 1.0f) v = 1.0f;
        }
        f114 = v;
        f110 = v;
        return;
    }
    fn_8022BC2C(this, id, v);
}

float K3D_material_WiiRefraction::GetFloat(unsigned long id) const {
    if (id - 0x100000 == 1) return f110;
    return fn_8022BC40(this, id);
}

extern "C" K3D_material_WiiSimpleTex* fn_80229D64(K3D_material_WiiSimpleTex* self) {
    fn_80226F68(self, 1);
    *(void**)self = __vt__25K3D_material_WiiSimpleTex;
    return self;
}

K3D_material_WiiSimpleTex::~K3D_material_WiiSimpleTex() {
    fn_80226FE4(this, 0);
}

unsigned long K3D_material_WiiSimpleTex::u32_Load(char* data) {
    char* cur = data;
    unsigned long ver = fn_8002CCDC(&cur, 2, 0, 0);
    if (ver < 3) return 0;
    if (ver > 3) {
        fn_80083024("[K3D]FAT0014: Can't load %s info, too recent for this LyN version (data version : %d, max supported : %d). \n",
                    "WiiSimpleTex Material", ver, 3);
        return 0;
    }
    return (unsigned long)cur + fn_802272C4(this, cur) - (unsigned long)data;
}
