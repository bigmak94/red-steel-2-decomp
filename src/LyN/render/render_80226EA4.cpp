// K3D_material_WiiMultiTex: flag transform, sub-texture record init, ctor/dtor, load, mask and copy
// at 0x80226EA4-0x80227A64 (packet D0115). Object layout (0x2c bytes): vtable, flags w04, count +0x1c,
// sub-texture records +0x20 (0x50 bytes each, see K3D_SubRec_), float +0x24, word +0x28.
// VR port: GetMaskInfo / GetWantedRenderMask decide which sub-textures (UV set + texture handle) the PC
// renderer must bind per material.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];          // K3D heap manager
extern void* lbl_8054E178;                // K3D video/render root (+0x498 = texture manager)
extern char lbl_8042BB08[];               // FAT0014 "can't load %s info" format
extern char lbl_8042BB78[];               // "WiiMultiTex Material"
extern char lbl_8042BB90[];               // "K3D_material_WiiMultiTex"

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* mgr, void* p);
extern "C" void fn_80083024(const char* fmt, const char* name, ...);
extern "C" void* memset(void* dst, int c, unsigned long n);

extern "C" void fn_8022BA00(void* self);                 // base template ctor
extern "C" void fn_8022BA2C(void* self, long flag);      // base template dtor
extern "C" long fn_8022BA7C(void* self);                 // base template b_Init
extern "C" void fn_8022BB34(void* self, long arg);       // base template Destroy
extern "C" void fn_8022C5A0(void* uv);                   // UVParams init
extern "C" void fn_8022C5DC(void* uv, long arg);         // UVParams reset
extern "C" unsigned long fn_8022CB04(void* uv);          // UVParams render mask
extern "C" void fn_8022CA10(void* dst, void* src);       // UVParams copy
extern "C" void fn_8027DA78(void* mgr, unsigned long handle);
extern "C" void fn_8027D944(void* mgr, void* big, unsigned long v);
extern "C" void fn_80025230(void* out, void* field);     // texture list append
extern "C" long fn_80226C60(char* cur, void* rec);       // sub-texture record read, bytes consumed
extern "C" unsigned long fn_80226EA4(unsigned long word);
extern "C" unsigned long fn_8002CCDC(void* cursor, long mode, long a, long b);
extern "C" float fn_8002CE54(void* cursor, long mode, long a);
extern "C" void DuplicateModifiers__21K3D_material_templateFP21K3D_material_template(void* self, void* src);
extern "C" void* fn_80226F68(void* self, unsigned long count);
extern "C" void* fn_80226FE4(void* self, long flags);

struct K3D_MaskInfo_ {                   // out record of GetMaskInfo
    unsigned long flag;                  // 0x00
    float f;                             // 0x04
    void* ptr08;                         // 0x08
    void* ptr0c;                         // 0x0c
};

// Flags word of a sub-texture record (first field = MSB).
struct K3D_SubFlags_ {
    unsigned long enabled : 1;           // 0x80000000
    unsigned long useTexA : 1;           // 0x40000000 (texture handle +0x48 usable for the mask)
    unsigned long b2 : 1;                // 0x20000000
    unsigned long b3 : 1;                // 0x10000000
    unsigned long b4 : 3;                // 0x0E000000
    unsigned long stop : 1;              // 0x01000000 (GetMaskInfo stops here)
    unsigned long b8 : 1;                // 0x00800000
    unsigned long b9 : 1;                // 0x00400000
    unsigned long useTexB : 1;           // 0x00200000 (texture handle +0x4c usable for the mask)
    unsigned long b11 : 1;               // 0x00100000
    unsigned long b12 : 1;               // 0x00080000
    unsigned long b13 : 1;               // 0x00040000
    unsigned long b14 : 2;               // 0x00030000
    unsigned long b16 : 1;               // 0x00008000
    unsigned long first : 1;             // 0x00004000 (set on record 0)
    unsigned long rest : 14;
};

// One sub-texture record (0x50 bytes).
struct K3D_SubRec_ {
    long w00;                            // 0x00 (-1 after init)
    union {
        unsigned long w04;               // 0x04 flags word
        K3D_SubFlags_ f;                 //      same word as bitfields
    };
    char uv08[0x28];                     // 0x08 UVParams set
    unsigned long w30;                   // 0x30
    char uv34[0x0c];                     // 0x34
    unsigned long w40;                   // 0x40
    unsigned char b44, b45, b46, b47;    // 0x44..0x47
    unsigned long p48;                   // 0x48 texture handle A
    unsigned long p4c;                   // 0x4c texture handle B
};

// 0x3C-byte UVParams block of a sub-texture record (+0x08..+0x44), copied as one struct.
struct K3D_Blk3C_ {
    char b[0x3c];
};

// Texture object whose word at +4 is tested in GetMaskInfo.
struct K3D_TexObj_ {
    long w00;
    unsigned long w04;
};

// 0x80226EA4: reverse the bits of a word (bit i -> bit 31-i).
extern "C" unsigned long fn_80226EA4(unsigned long word) {
    unsigned long result = 0;
    unsigned long mask = 1;
    unsigned long bit = 0x80000000;
    for (int i = 0; i < 32; i++) {
        result |= (word & mask) ? bit : 0;
        mask <<= 1;
        bit >>= 1;
    }
    return result;
}

// 0x80226EE0: reset one sub-texture record.
extern "C" void fn_80226EE0(void* sub) {
    K3D_SubRec_* rec = (K3D_SubRec_*)sub;
    memset(rec, 0, 0x50);
    fn_8022C5A0(rec->uv08);
    rec->b44 = 0;
    rec->b45 = 0;
    rec->b46 = 0;
    rec->w00 = -1;
    rec->f.enabled = 1;
    rec->f.b13 = 0;
    rec->f.b2 = 0;
    rec->f.b3 = 1;
    rec->f.b11 = 0;
    rec->f.b12 = 0;
    rec->f.b14 = 0;
    rec->f.b8 = 0;
    rec->f.b9 = 0;
    rec->f.b16 = 0;
}

extern char __vt__24K3D_material_WiiMultiTex[];

// Base material template: only the virtual slots used here (slot offset = 8 + 4*index).
class K3D_material_template {
public:
    virtual void vf08();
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
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();                                  // re-apply after a copy
    virtual void vf44();
    virtual void* spstr_GetClassName();                   // 0x48
};


// 0x80226F68: constructor, count = number of sub-textures. Returns self.
extern "C" void* fn_80226F68(void* self, unsigned long count) {
    fn_8022BA00(self);
    char* o = (char*)self;
    *(void**)o = __vt__24K3D_material_WiiMultiTex;
    *(unsigned long*)(o + 0x1c) = count;
    *(void**)(o + 0x20) = 0;
    *(float*)(o + 0x24) = 0.0f;
    *(unsigned long*)(o + 0x28) = 0;
    *(unsigned long*)(o + 0x14) = 0x2000;
    ((K3D_material_template*)self)->vf0c();             // virtual vf0c on the new object
    return self;
}

// 0x80226FE4: destructor; flags > 0 (as short) frees the object.
extern "C" void* fn_80226FE4(void* self, long flags) {
    if (self != 0) {
        fn_8022BA2C(self, 0);
        if ((short)flags > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Flags word +0x28 of the material (first field = MSB).
struct K3D_MatFlags28_ {
    unsigned long b0 : 4;                // 0xF0000000
    unsigned long anyB8 : 1;             // 0x08000000 (some sub-texture has flag 0x00800000)
    unsigned long rest : 27;
};

class K3D_material_WiiMultiTex {
public:
    void* vt;                            // 0x00
    unsigned long w04;                   // 0x04
    unsigned char b08;                   // 0x08
    unsigned long w0c, w10;              // 0x0c, 0x10
    unsigned long w14;                   // 0x14
    unsigned long w18;                   // 0x18
    unsigned long count;                 // 0x1c
    K3D_SubRec_* records;                // 0x20
    float defaultF;                      // 0x24
    union {
        unsigned long w28;               // 0x28 bit-reversed flags word from the file
        K3D_MatFlags28_ f28;
    };

    long b_Init();
    unsigned long u32_GetWantedRenderMask();
    void GetTextureList(struct TOOarray* out);
    const char* spstr_GetClassName();
    long b_Copy(class K3D_material_template* src, unsigned long flags);
};

// 0x80227040: allocate and init the records, then the base init.
long K3D_material_WiiMultiTex::b_Init() {
    if (count != 0) {
        records = (K3D_SubRec_*)fn_8001CBD8(lbl_804A807C, count * 0x50);
    }
    for (unsigned long i = 0; i < count; i++) {
        fn_80226EE0(&records[i]);
        if (i != 0) {
            records[i].b44 = 1;
            records[i].f.enabled = 0;
        }
    }
    if (records != 0) {
        records[0].f.first = 1;
    }
    return fn_8022BA7C(this);
}

// 0x80227108: free the sub-textures (flags != 0 releases the texture handles), then base destroy.
extern "C" void fn_80227108(K3D_material_WiiMultiTex* self, long flags) {
    if (lbl_8054E178 != 0) {
        for (unsigned long i = 0; i < self->count; i++) {
            if (flags != 0) {
                if (self->records[i].p48 != 0) {
                    fn_8027DA78((char*)lbl_8054E178 + 0x498, self->records[i].p48);
                    self->records[i].p48 = 0;
                }
                if (self->records[i].p4c != 0) {
                    fn_8027DA78((char*)lbl_8054E178 + 0x498, self->records[i].p4c);
                    self->records[i].p4c = 0;
                }
            }
            fn_8022C5DC(self->records[i].uv08, flags);
        }
        fn_800403C4(lbl_804A807C, self->records);
        self->records = 0;
    }
    fn_8022BB34(self, flags);
}

// 0x80227200: OR of the render-mask bits of the enabled sub-textures.
unsigned long K3D_material_WiiMultiTex::u32_GetWantedRenderMask() {
    w14 |= 0x2000;
    if (w14 & 0x8) {
        w14 &= ~0x2000;
    }
    w14 &= 0x9FFFFEFF;
    for (unsigned long i = 0; i < count; i++) {
        K3D_SubRec_* rec = &records[i];
        if (!rec->f.b3 || !rec->f.b2) {
            w14 |= 0x60000000;
        }
        w14 |= fn_8022CB04(rec->uv08);
    }
    return w14;
}

// 0x802272C4: read the material block from a stream; returns bytes consumed.
extern "C" long fn_802272C4(K3D_material_WiiMultiTex* self, char* data) {
    char* start = data;
    unsigned long version = fn_8002CCDC(&data, 2, 0, 0);
    if (version < 6) {
        return 0;
    }
    if (version > 0xA) {
        fn_80083024(lbl_8042BB08, lbl_8042BB78, version, 0xA);
        return 0;
    }
    self->count = fn_8002CCDC(&data, 2, 0, 0);
    self->w14 = fn_8002CCDC(&data, 2, 0, 0) & 0xFFEFFFFF;
    self->w28 = fn_80226EA4(fn_8002CCDC(&data, 2, 0, 0));
    self->defaultF = fn_8002CE54(&data, 2, 0);
    for (unsigned long i = 0; i < self->count; i++) {
        data += fn_80226C60(data, &self->records[i]);
    }
    if ((self->w14 & 0x20) == 0) {
        self->records[0].f.enabled = 1;
    }
    if (version < 8) {
        self->f28.anyB8 = 0;
        for (unsigned long i = 0; i < self->count; i++) {
            if (self->records[i].f.b8) {
                self->f28.anyB8 = 1;
                break;
            }
        }
    }
    if (version < 9) {
        for (unsigned long i = 0; i < self->count; i++) {
            self->records[i].f.b13 = 0;
        }
    }
    if (version < 0xA) {
        self->records[0].f.first = 1;
    }
    return data - start;
}

// 0x802274D4: resolve the texture handles of each sub-texture after loading.
extern "C" void fn_802274D4(K3D_material_WiiMultiTex* self, void* big) {
    for (unsigned long i = 0; i < self->count; i++) {
        fn_8027D944((char*)lbl_8054E178 + 0x498, big, self->records[i].p48);
        fn_8027D944((char*)lbl_8054E178 + 0x498, big, self->records[i].p4c);
        fn_8027D944((char*)lbl_8054E178 + 0x498, big, self->records[i].w30);
    }
}

// 0x80227574: append the texture handles of each sub-texture to the list.
void K3D_material_WiiMultiTex::GetTextureList(struct TOOarray* out) {
    for (unsigned long i = 0; i < count; i++) {
        if (records[i].p48 != 0) fn_80025230(out, &records[i].p48);
        if (records[i].p4c != 0) fn_80025230(out, &records[i].p4c);
        if (records[i].w30 != 0) fn_80025230(out, &records[i].w30);
    }
}

// 0x80227620
const char* K3D_material_WiiMultiTex::spstr_GetClassName() {
    return lbl_8042BB90;
}

// 0x8022762C: first enabled sub-texture that has a texture; fills the mask info record.
extern "C" void fn_8022762C(K3D_material_WiiMultiTex* self, K3D_MaskInfo_* out) {
    out->flag = 0;
    for (unsigned long i = 0; i < self->count; i++) {
        if (self->records[i].f.enabled) {
            if (self->records[i].f.stop) return;
            if (self->records[i].b44 == 0 && self->records[i].b45 == 0) return;
            if (self->records[i].f.useTexB && self->records[i].p4c != 0 &&
                ((K3D_TexObj_*)self->records[i].p4c)->w04 != 0) {
                out->flag = 1;
                out->f = (self->records[i].b45 == 0) ? 0.0f : (float)self->records[i].b46 / 255.0f;
                out->ptr08 = self->records[i].uv08;
                out->ptr0c = (void*)self->records[i].p4c;
            } else if (self->records[i].f.useTexA && self->records[i].p48 != 0 &&
                       ((K3D_TexObj_*)self->records[i].p48)->w04 != 0) {
                out->flag = 1;
                out->f = (self->records[i].b45 == 0) ? 0.0f : (float)self->records[i].b46 / 255.0f;
                out->ptr08 = self->records[i].uv08;
                out->ptr0c = (void*)self->records[i].p48;
            }
            return;
        }
    }
}

extern "C" void* fn_802263C8();
extern "C" void* fn_80229E98();
extern "C" void* spstr_GetClassName__21K3D_material_WiiBrushFv();
extern "C" void* fn_80226A2C();
extern "C" void* spstr_GetClassName__23K3D_material_WiiCartoonFv();
extern "C" void* fn_8022610C();
extern "C" void* fn_80226748();

// 0x802277CC: copy the sub-texture state from src (same material family), then duplicate modifiers.
long K3D_material_WiiMultiTex::b_Copy(K3D_material_template* src, unsigned long flags) {
    K3D_material_template* dst = (K3D_material_template*)this;
    K3D_material_WiiMultiTex* s = (K3D_material_WiiMultiTex*)src;
    if (spstr_GetClassName() == src->spstr_GetClassName() ||
          fn_802263C8() == src->spstr_GetClassName() ||
          fn_80229E98() == src->spstr_GetClassName() ||
          spstr_GetClassName__21K3D_material_WiiBrushFv() == src->spstr_GetClassName() ||
          fn_80226A2C() == src->spstr_GetClassName() ||
          spstr_GetClassName__23K3D_material_WiiCartoonFv() == src->spstr_GetClassName() ||
          fn_8022610C() == src->spstr_GetClassName() ||
          fn_80226748() == src->spstr_GetClassName()) {
    unsigned long n = s->count;
    if (count < n) {
        n = count;
    }
    if (dst->spstr_GetClassName() == src->spstr_GetClassName()) {
        w14 = s->w14;
    }
    for (unsigned long i = 0; i < n; i++) {
        K3D_SubRec_* dr;
        K3D_SubRec_* sr;
        sr = &s->records[i];
        dr = &records[i];
        dr->w00 = sr->w00;
        dr->w04 = sr->w04;
        *(K3D_Blk3C_*)dr->uv08 = *(K3D_Blk3C_*)sr->uv08;
        dr->b44 = sr->b44;
        dr->b45 = sr->b45;
        dr->b46 = sr->b46;
        dr->p48 = sr->p48;
        dr->p4c = sr->p4c;
        fn_8022CA10(records[i].uv08, s->records[i].uv08);
    }
    defaultF = s->defaultF;
    w28 = s->w28;
    DuplicateModifiers__21K3D_material_templateFP21K3D_material_template(dst, src);
    if (flags != 0) {
        dst->vf40();
    }
    return 1;
    }
    return 0;
}
