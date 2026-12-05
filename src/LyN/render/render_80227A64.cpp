// K3D_material_WiiMultiTex thunks and sub-texture accessors at 0x80227A64-0x80228218 (packet D0053).
// Object 0x2c: base K3D_material_template (0x1c), sub-texture count +0x1c, sub-texture records +0x20
// (0x50 bytes each: modifier count byte +0x0f, modifier pointers +0x10, a UVParams set at +0x08),
// default float -1.0 at +0x24, word +0x28. Virtual slots: offset 8+4*i; the template declares 0..17
// (0x08-0x4c), this class continues at 18 (0x50). Slots 0x70-0x90 are declared for the thunks' dispatch
// (defined in other packets or other units).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // K3D heap manager
extern void* lbl_8054E178;                       // K3D video/render root (+0x104 / +0x114 compared in StartLevel)
extern float lbl_8054F080;                       // -1.0f

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);                       // alloc
extern "C" void* fn_80226F68(void* self, unsigned long arg);                        // K3D_material_WiiMultiTex ctor, returns self
extern "C" void fn_80026924(void* desc, unsigned long value);                       // level desc setter
extern "C" void fn_8022BC2C(void* self, unsigned long key, float value);            // SetFloat default (no-op)
extern "C" float fn_8022BC40(const void* self, unsigned long key);                  // GetFloat default (-1.0f)

class K3D_material_tt_UVParams;
class K3D_UVModifier;
class K3D_UVModifier_TileAnimation {
public:
    void SetCurrent(unsigned long id);
    void SetSpeed(float speed);
};
K3D_UVModifier* K3D_UVParams_Find(const K3D_material_tt_UVParams* self, unsigned long key, unsigned long reset);

// Virtual dispatch through the object's vptr at +0x0C (modifier objects): slot offset off.
inline void K3D_VCall(void* self, unsigned long off) {
    (*(void (**)(void*))(*(char**)((char*)self + 0xC) + off))(self);
}

// Base material template (same layout as render_8022B7DC.cpp).
class K3D_material_template {
public:
    virtual void vf08(long flags);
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
    virtual void vf34();                    // slot 11 (0x34): reinit
    virtual void vf38();
    virtual long b_Copy(K3D_material_template* src, unsigned long flags);   // slot 13 (0x3c)
    virtual void vf40();
    virtual void vf44(void* list);
    virtual unsigned long vf48();
    virtual unsigned long vf4c();
    void ApplyModifiers();
    void InvalidateColorAdjust();

    unsigned long w04;
    unsigned char b08;
    unsigned long w0c, w10, w14, w18;
};

// One sub-texture record (0x50 bytes). Its UVParams set starts at +0x08: count at UVParams+0x07 (= +0x0f),
// items[] at UVParams+0x08 (= +0x10).
struct K3D_SubTex_ {
    char pad0[0x0f];
    unsigned char count;                    // 0x0f
    K3D_UVModifier* items[8];               // 0x10
    char tail[0x20];                        // 0x30
};

struct K3D_material_template_WiiBasicLevelDesc_ {
    char pad0[3];
    unsigned char b03;                      // 0x03
    unsigned long w04;                      // 0x04 (bit 31 = flag from key 0x1A)
    char uv08[0x3e];                        // 0x08 UVParams set
    unsigned char b46;                      // 0x46
    char tail[0x9];
};

inline const K3D_material_tt_UVParams* K3D_UVAt(const void* base) {
    return (const K3D_material_tt_UVParams*)((const char*)base + 8);
}
inline K3D_UVModifier* K3D_SubFind(const void* base, unsigned long mode) {
    return K3D_UVParams_Find(K3D_UVAt(base), mode, 1);
}

class K3D_material_WiiMultiTex : public K3D_material_template {
public:
    // Slots 18-25 are not used by this file.
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual float GetSubTexFloat(unsigned long sub, unsigned long key) const;                     // slot 26 (0x70)
    virtual void SetSubTexFloat(unsigned long sub, unsigned long key, float value, unsigned long flag); // slot 27 (0x74)
    virtual void SetSubTexFloat2(unsigned long sub, unsigned long key, float a, float b, unsigned long flag); // slot 28 (0x78)
    virtual unsigned long GetSubTexU32(unsigned long sub, unsigned long key) const;               // slot 29 (0x7c)
    virtual void SetSubTexU32(unsigned long sub, unsigned long key, unsigned long value);         // slot 30 (0x80)
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();                    // slot 33 (0x8c)
    virtual void vf90();                    // slot 34 (0x90)

    const char* pstr_GetClassName() const;
    void SetU32(unsigned long key, unsigned long value);
    unsigned long GetU32(unsigned long key) const;
    K3D_material_template* po_Duplicate(unsigned long flags);
    void ReinitSubTex(unsigned long sub, unsigned long key);

    unsigned long count;                    // 0x1c
    K3D_SubTex_* records;                   // 0x20
    float defaultF;                         // 0x24
    unsigned long w28;                      // 0x28
};

// 0x80227A64
const char* K3D_material_WiiMultiTex::pstr_GetClassName() const {
    return "K3D_material_WiiMultiTex";
}

// 0x80227A70 (u32_GetTemplateSize)
extern "C" unsigned long fn_80227A70(K3D_material_WiiMultiTex* self) {
    return 0x2c;
}

// 0x80227A78 (SetFloat): SetSubTexFloat(all sub 0, key, value, flag 1)
extern "C" void fn_80227A78(K3D_material_WiiMultiTex* self, unsigned long key, float value) {
    self->SetSubTexFloat(0, key, value, 1);
}

// 0x80227A94 (GetFloat) const
extern "C" float fn_80227A94(const K3D_material_WiiMultiTex* self, unsigned long key) {
    return self->GetSubTexFloat(0, key);
}

// 0x80227AAC (SetFloat2)
extern "C" void fn_80227AAC(K3D_material_WiiMultiTex* self, unsigned long key, float a, float b) {
    self->SetSubTexFloat2(0, key, a, b, 1);
}

// NONMATCHING: 80% switch compiled as a compare tree in the target; rlwimi bit insert written as and/or
// 0x80227AC8 (WiiBasicLevelDescSetU32): a level-description field setter keyed by 'key'.
extern "C" void fn_80227AC8(K3D_material_template* self, K3D_material_template_WiiBasicLevelDesc_& desc,
                            unsigned long key, unsigned long value) {
    K3D_UVModifier* m;
    switch (key) {
    case 1:
        self->InvalidateColorAdjust();
        fn_80026924(&desc, value);
        break;
    case 2:
        desc.b03 = (unsigned char)value;
        break;
    case 3:
        desc.b46 = (unsigned char)value;
        break;
    case 5:
        m = K3D_SubFind(&desc, 4);
        if (m != 0) ((K3D_UVModifier_TileAnimation*)m)->SetCurrent(value);
        break;
    case 0x15:
        m = K3D_SubFind(&desc, 4);
        if (m != 0) *(unsigned long*)m = (value != 0);
        break;
    case 0x16:
        m = K3D_SubFind(&desc, 2);
        if (m != 0) *(unsigned long*)m = (value != 0);
        break;
    case 0x17:
    case 0x18:
        m = K3D_SubFind(&desc, 1);
        if (m != 0) *(unsigned long*)m = (value != 0);
        break;
    case 0x1a:
        desc.w04 = (desc.w04 & 0x7fffffff) | ((unsigned long)(value != 0) << 31);
        break;
    case 0x10001:
        fn_80026924(&desc, value);
        break;
    default:
        break;
    }
}

// 0x80227C38 (SetU32): SetSubTexU32(all sub 0, key, value)
void K3D_material_WiiMultiTex::SetU32(unsigned long key, unsigned long value) {
    this->SetSubTexU32(0, key, value);
}

// 0x80227C58 (GetU32) const
unsigned long K3D_material_WiiMultiTex::GetU32(unsigned long key) const {
    return this->GetSubTexU32(0, key);
}

// 0x80227C70 (po_Duplicate): allocate, construct as WiiMultiTex, copy this into it.
K3D_material_template* K3D_material_WiiMultiTex::po_Duplicate(unsigned long flags) {
    K3D_material_template* p = (K3D_material_template*)fn_8001CBD8(lbl_804A807C, 0x2c);
    if (p != 0) p = (K3D_material_template*)fn_80226F68(p, 4);
    p->b_Copy(this, flags);
    return p;
}

// 0x80227CE4 (StartLevel)
extern "C" void fn_80227CE4(K3D_material_WiiMultiTex* self) {
    self->ApplyModifiers();
    char* root = (char*)lbl_8054E178;
    if (*(unsigned long*)(root + 0x104) == *(unsigned long*)(root + 0x114)) {
        self->vf90();
    } else {
        self->vf8c();
    }
}

// NONMATCHING: 96% register order around the record loop
// 0x80227D50 (ReinitSubTex)
void K3D_material_WiiMultiTex::ReinitSubTex(unsigned long sub, unsigned long key) {
    K3D_UVModifier* m = 0;
    if (sub == 0xffffffff && key == 0xffffffff) {
        this->vf34();
        return;
    }
    if (sub >= this->count) return;
    if (key == 0xffffffff) {
        unsigned long off = sub * 0x50;
        for (unsigned long j = 0; j < ((K3D_SubTex_*)((char*)this->records + off))->count; j++) {
            K3D_SubTex_* rec = (K3D_SubTex_*)((char*)this->records + off);
            K3D_VCall(rec->items[j], 0x1c);
        }
        return;
    }
    if (key - 1 <= 7) m = K3D_UVParams_Find((const K3D_material_tt_UVParams*)((char*)this->records + sub * 0x50 + 8), key, 1);
    if (m != 0) K3D_VCall(m, 0x1c);
}

// 0x80227E50 (GetSubTexFloat) const
extern "C" float fn_80227E50(const K3D_material_WiiMultiTex* self, unsigned long sub, unsigned long key) {
    if (sub >= self->count) return fn_8022BC40(self, key);
    K3D_UVModifier* m;
    switch (key) {
    case 4:
        m = K3D_SubFind((const char*)self->records + sub * 0x50, 4);
        if (m != 0) return *(float*)((char*)m + 0x14);
        return lbl_8054F080;
    case 7:
        m = K3D_SubFind((const char*)self->records + sub * 0x50, 2);
        if (m != 0) return *(float*)((char*)m + 0x10);
        return lbl_8054F080;
    case 8:
        m = K3D_SubFind((const char*)self->records + sub * 0x50, 2);
        if (m != 0) return *(float*)((char*)m + 0x14);
        return lbl_8054F080;
    case 0x10:
    case 0x13:
        m = K3D_SubFind((const char*)self->records + sub * 0x50, 1);
        if (m != 0) return *(float*)((char*)m + 0x10);
        return lbl_8054F080;
    case 0x11:
    case 0x14:
        m = K3D_SubFind((const char*)self->records + sub * 0x50, 1);
        if (m != 0) return *(float*)((char*)m + 0x14);
        return lbl_8054F080;
    default:
        return fn_8022BC40(self, key);
    }
}

// NONMATCHING: 99% block order of the cases
// 0x80227FCC (SetSubTexFloat): sub -1 = every sub-texture; key selects a modifier field or speed.
extern "C" void fn_80227FCC(K3D_material_WiiMultiTex* self, unsigned long sub, unsigned long key, float value,
                            unsigned long flag) {
    if (sub == 0xffffffff) {
        for (unsigned long i = 0; i < self->count; i++) {
            self->SetSubTexFloat(i, key, value, flag);
        }
        return;
    }
    if (sub >= self->count) return;
    K3D_UVModifier* m;
    switch (key) {
    case 25:
        m = K3D_SubFind((char*)self->records + sub * 0x50, 3);
        if (m != 0) {
            *(float*)((char*)m + 0x10) = value;
            if (flag != 0) K3D_VCall(m, 0x1c);
        }
        break;
    case 4:
        m = K3D_SubFind((char*)self->records + sub * 0x50, 4);
        if (m != 0) ((K3D_UVModifier_TileAnimation*)m)->SetSpeed(value);
        break;
    case 7:
        m = K3D_SubFind((char*)self->records + sub * 0x50, 2);
        if (m != 0) {
            *(float*)((char*)m + 0x10) = value;
            if (flag != 0) K3D_VCall(m, 0x1c);
        }
        break;
    case 8:
        m = K3D_SubFind((char*)self->records + sub * 0x50, 2);
        if (m != 0) {
            *(float*)((char*)m + 0x14) = value;
            if (flag != 0) K3D_VCall(m, 0x1c);
        }
        break;
    case 16:
    case 19:
        m = K3D_SubFind((char*)self->records + sub * 0x50, 1);
        if (m != 0) {
            *(float*)((char*)m + 0x10) = value;
            if (flag != 0) K3D_VCall(m, 0x1c);
        }
        break;
    case 17:
    case 20:
        m = K3D_SubFind((char*)self->records + sub * 0x50, 1);
        if (m != 0) {
            *(float*)((char*)m + 0x14) = value;
            if (flag != 0) K3D_VCall(m, 0x1c);
        }
        break;
    case 5: case 6: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 18: case 21: case 22: case 23: case 24:
        break;
    default:
        fn_8022BC2C(self, key, value);
        break;
    }
}
