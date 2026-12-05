// Script API: OBJ control flags (apply / render / callback) and duplicate natives (0x8011AE1C-0x8011B5DC).
#include "LyN/lyn.h"

// World matrix of an object (0x90 bytes): init/current horizon, sight, banking vectors, translation.
struct MTH_tt_TrMatrix {
    char pad0[0x40];  MTH_tt_Vector3 horizon;
    char pad1[4];     MTH_tt_Vector3 sight;
    char pad2[4];     MTH_tt_Vector3 banking;
    char pad3[0x14];  MTH_tt_Vector3 pos;
    char pad4[4];
};

struct BV_BoundingVolume;

struct OBJ {
    unsigned long f00;               // 0x00: first word (non-zero test in fn_8011B55C)
    char pad0[0x10];
    unsigned long f14;               // 0x14: state flags (0x1, 0x8 apply, 0x20 render, 0x100, 0x400, 0x400000)
    char pad1[0x60];
    unsigned char b78;               // 0x78: byte stored on a duplicate by fn_8011B388
    void UpdateInheritApplyFlag();
    void UpdateInheritRenderFlag();
    void UpdateBVChange(BV_BoundingVolume* bv);
    void ReinitPass();
    OBJ* po_Duplicate(unsigned long flags, MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
    void CallCallback(unsigned long id, void* data);
};

extern "C" OBJ* fn_800817F0();                                          // pop OBJ*
extern "C" long fn_8007E2C0();                                          // pop long
extern "C" void fn_8008059C(MTH_tt_Vector3* out);                       // pop vector into out
extern "C" void fn_8007E434(long v);                                    // push long
extern "C" MTH_tt_TrMatrix* fn_8006D108(OBJ* obj, long, long);          // world matrix of an object
extern "C" void fn_80085FBC(MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);
extern "C" void fn_80111550(OBJ* obj);
extern "C" void fn_8010FA1C(OBJ* obj, long on);
extern "C" void* memcpy(void*, const void*, unsigned long);
void* LOA_pt_KeySearchAddress(unsigned long, unsigned long);

long OBJ_IsApply_C(OBJ* obj) { return (obj->f14 & 0x400) != 0; }

extern "C" char* fn_8011AE30(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434(OBJ_IsApply_C(obj));
    return pc + 4;
}

extern "C" void fn_8011AE74(OBJ* obj) {
    if (!(obj->f14 & 0x8)) {
        obj->f14 |= 0x8;
        obj->UpdateInheritApplyFlag();
    }
    if (!(obj->f14 & 0x20)) {
        obj->f14 |= 0x20;
        obj->UpdateInheritRenderFlag();
        obj->UpdateBVChange(0);
    }
}

extern "C" char* fn_8011AEE4(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8011AE74(obj);
    return pc + 4;
}

extern "C" void fn_8011AF18(OBJ* obj, long on) {
    if (on) {
        if (!(obj->f14 & 1)) obj->f14 |= 1;
    } else {
        if (obj->f14 & 1) obj->f14 &= ~1ul;
    }
}

extern "C" char* fn_8011AF58(char* pc) {
    OBJ* obj = fn_800817F0();
    long x = fn_8007E2C0();
    fn_8011AF18(obj, x);
    return pc + 4;
}

extern "C" void fn_8011AF9C(OBJ* obj, long on) {
    if (on) {
        if (!(obj->f14 & 0x400000)) obj->f14 |= 0x400000;
    } else {
        if (obj->f14 & 0x400000) obj->f14 &= ~0x400000ul;
    }
}

extern "C" char* fn_8011AFDC(char* pc) {
    OBJ* obj = fn_800817F0();
    long x = fn_8007E2C0();
    fn_8011AF9C(obj, x);
    return pc + 4;
}

void OBJ_ControlApplySet_C(OBJ* obj, long on) {
    if (on) {
        if (!(obj->f14 & 0x8)) {
            obj->f14 |= 0x8;
            obj->UpdateInheritApplyFlag();
        }
    } else {
        if (obj->f14 & 0x8) {
            obj->f14 &= ~0x8ul;
            obj->UpdateInheritApplyFlag();
        }
    }
}

unsigned long* OBJ_ControlApplySet(unsigned long* pc) {
    OBJ* obj = fn_800817F0();
    long on = fn_8007E2C0();
    OBJ_ControlApplySet_C(obj, on);
    return pc + 1;
}

void OBJ_ControlRenderSet_C(OBJ* obj, long on) {
    if (on) {
        if (!(obj->f14 & 0x20)) {
            obj->f14 |= 0x20;
            obj->UpdateInheritRenderFlag();
            obj->UpdateBVChange(0);
        }
    } else {
        if (obj->f14 & 0x20) {
            obj->f14 &= ~0x20ul;
            obj->UpdateInheritRenderFlag();
        }
    }
}

unsigned long* OBJ_ControlRenderSet(unsigned long* pc) {
    OBJ* obj = fn_800817F0();
    long on = fn_8007E2C0();
    OBJ_ControlRenderSet_C(obj, on);
    return pc + 1;
}

extern "C" void fn_8011B164(OBJ* obj, long on) {
    if (on) {
        if (!(obj->f14 & 0x100)) fn_8010FA1C(obj, 1);
    } else {
        if (obj->f14 & 0x100) fn_8010FA1C(obj, 0);
    }
}

extern "C" char* fn_8011B1A0(char* pc) {
    OBJ* obj = fn_800817F0();
    long on = fn_8007E2C0();
    fn_8011B164(obj, on);
    return pc + 4;
}

OBJ* OBJ_Duplicate_C(OBJ* obj) {
    OBJ* d = obj->po_Duplicate(1, 0, 1, 0);
    d->ReinitPass();
    fn_80111550(d);
    d->CallCallback(0x1BFFFF, 0);
    d->CallCallback(0x1CFFFF, 0);
    return d;
}

extern "C" char* fn_8011B258(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434((long)OBJ_Duplicate_C(obj));
    return pc + 4;
}

extern "C" OBJ* fn_8011B290(OBJ* obj, MTH_tt_Vector3* v) {
    MTH_tt_TrMatrix m;
    MTH_tt_TrMatrix* src = fn_8006D108(obj, 1, 1);
    if (&m != src) memcpy(&m, src, 0x90);
    fn_80085FBC(&m, v);
    OBJ* d = obj->po_Duplicate(1, &m, 1, 0);
    d->ReinitPass();
    fn_80111550(d);
    d->CallCallback(0x1BFFFF, 0);
    d->CallCallback(0x1CFFFF, 0);
    return d;
}

extern "C" char* fn_8011B344(char* pc) {
    MTH_tt_Vector3 v;
    fn_8008059C(&v);
    OBJ* obj = fn_800817F0();
    fn_8007E434((long)fn_8011B290(obj, &v));
    return pc + 4;
}

extern "C" OBJ* fn_8011B388(OBJ* obj, MTH_tt_Vector3* v, unsigned long flags) {
    MTH_tt_TrMatrix m;
    MTH_tt_TrMatrix* src = fn_8006D108(obj, 1, 1);
    if (&m != src) memcpy(&m, src, 0x90);
    fn_80085FBC(&m, v);
    OBJ* d = obj->po_Duplicate(1, &m, 1, 0);
    d->b78 = (unsigned char)flags;
    d->ReinitPass();
    fn_80111550(d);
    d->CallCallback(0x1BFFFF, 0);
    d->CallCallback(0x1CFFFF, 0);
    return d;
}

extern "C" char* fn_8011B448(char* pc) {
    unsigned long flags = fn_8007E2C0();
    MTH_tt_Vector3 v;
    fn_8008059C(&v);
    OBJ* obj = fn_800817F0();
    fn_8007E434((long)fn_8011B388(obj, &v, flags));
    return pc + 4;
}

extern "C" OBJ* fn_8011B498(OBJ* obj, long x) {
    OBJ* d = obj->po_Duplicate(1, 0, 1, (x & 0xFFFFFF) | 0x2000000);
    d->ReinitPass();
    fn_80111550(d);
    d->CallCallback(0x1BFFFF, 0);
    d->CallCallback(0x1CFFFF, 0);
    return d;
}

extern "C" char* fn_8011B514(char* pc) {
    OBJ* obj = fn_800817F0();
    long x = fn_8007E2C0();
    fn_8007E434((long)fn_8011B498(obj, x));
    return pc + 4;
}

extern "C" char* fn_8011B55C(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434(obj->f00 != 0);
    return pc + 4;
}

extern "C" long fn_8011B59C(unsigned long x) {
    void* p = LOA_pt_KeySearchAddress(0x02000000 | (x & 0xFFFFFF), 0);
    return p ? *(long*)p : 0;
}
