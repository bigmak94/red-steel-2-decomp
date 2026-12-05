// Script API: OBJ sector mask, two byte fields (0x78/0x79), a short array (0x98) and the OBJ list natives (0x8011A864-0x8011AE1C).
#include "LyN/lyn.h"

struct OBJ {
    char pad0[0x14];
    unsigned long f14;               // 0x14: state flags (0x400 apply, 0x20/0x40 render, 0x1000, 0x10000 raycast)
    char pad1[0x60];
    unsigned char b78;               // 0x78: sector mask (set by OBJ_SectoSetMask_C)
    unsigned char b79;               // 0x79: byte field (fn_8011A928 reallocates the 0x98 array on change)
    char pad2[2];
    unsigned short s7C;              // 0x7C: list value (OBJ_ListGet_C)
    char pad3[0x1A];
    short* s98;                      // 0x98: short array, resized through the engine heap
    void UpdateSecto();
    void UpdateInheritApplyFlag();
    void UpdateInheritRenderFlag();
    void UpdateRenderState(unsigned char c);
};

struct ViD {
    void OBJScriptListSet(OBJ* obj, unsigned long list);
    void AddObjectToRayCastOptim(OBJ* obj);
    void RemoveObjectFromRayCastOptim(OBJ* obj);
};

extern ViD* lbl_8054DD84;                         // ViD universe; also the base of the 12-byte list records
extern char lbl_804A807C[0x480];                  // engine heap
extern "C" void* fn_800404E8(void*, void*, unsigned long);   // heap realloc
extern "C" OBJ* fn_80090490();                    // pop OBJ*
extern "C" long fn_8007E2C0();                    // pop long
extern "C" void fn_8007E434(long v);              // push long
extern "C" OBJ* fn_800817F0();                    // pop OBJ* (script object argument)

extern "C" char* fn_8011A870(char* pc);
extern "C" char* fn_8011A8B8(char* pc);
extern "C" char* fn_8011A8F0(char* pc);
extern "C" char* fn_8011A97C(char* pc);
extern "C" void fn_8011A928(OBJ* obj, long v);
extern "C" char* fn_8011A9C0(char* pc);
extern "C" char* fn_8011AA10(char* pc);
extern "C" char* fn_8011AA6C(char* pc);
long OBJ_ControlTest_C(OBJ* obj, long mask);
void OBJ_ControlSet_C(OBJ* obj, long set, long clear);
extern "C" char* fn_8011AB78(char* pc);
extern "C" char* fn_8011ABD0(char* pc);
extern "C" char* fn_8011AC1C(char* pc);
extern "C" char* fn_8011AC78(char* pc);
extern "C" char* fn_8011ACD8(char* pc);
long LST_ObjectGet_C(long list, long idx);
extern "C" char* fn_8011AD80(char* pc);
extern "C" long fn_8011AD1C(long list, unsigned long value);
extern "C" char* fn_8011ADD8(char* pc);

void OBJ_SectoSetMask_C(OBJ* obj, long mask) {
    obj->b78 = mask;
    obj->UpdateSecto();
}

extern "C" char* fn_8011A870(char* pc) {
    OBJ* obj = fn_800817F0();
    long mask = fn_8007E2C0();
    obj->b78 = mask;
    obj->UpdateSecto();
    return pc + 4;
}

extern "C" char* fn_8011A8B8(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434(obj->b78);
    return pc + 4;
}

extern "C" char* fn_8011A8F0(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434(obj->b79);
    return pc + 4;
}

extern "C" char* fn_8011A97C(char* pc) {
    OBJ* obj = fn_800817F0();
    long v = fn_8007E2C0();
    fn_8011A928(obj, v);
    return pc + 4;
}

// Out of address order: fn_8011A97C calls it (bl), so it must not be visible before its callers.
// NONMATCHING: 98.6% register allocation of the byte compare (lbz/clrlwi order); logic verified
extern "C" void fn_8011A928(OBJ* obj, long v) {
    unsigned char cur = obj->b79;
    unsigned char nv = v;
    if (cur != nv) {
        obj->b79 = nv;
        obj->s98 = (short*)fn_800404E8(lbl_804A807C, obj->s98, nv * 2);
    }
}

extern "C" char* fn_8011A9C0(char* pc) {
    OBJ* obj = fn_800817F0();
    long value = fn_8007E2C0();
    long index = fn_8007E2C0();
    obj->s98[index] = (short)value;
    return pc + 4;
}

extern "C" char* fn_8011AA10(char* pc) {
    OBJ* obj = fn_800817F0();
    long index = fn_8007E2C0();
    fn_8007E434(obj->s98[index]);
    return pc + 4;
}

extern "C" char* fn_8011AA6C(char* pc) {
    OBJ* obj = fn_800817F0();
    long mask = fn_8007E2C0();
    fn_8007E434(OBJ_ControlTest_C(obj, mask));
    return pc + 4;
}

// Out of address order: fn_8011AA6C calls it (bl).
long OBJ_ControlTest_C(OBJ* obj, long mask) {
    return (obj->f14 & mask) != 0;
}

// Out of address order: fn_8011AB78 calls it (bl). Bit 0x10000 toggles the raycast registration.
// NONMATCHING: 99.8% operand order of the final or (set | ...) in the flag store; logic verified
void OBJ_ControlSet_C(OBJ* obj, long set, long clear) {
    unsigned long mask = set | clear;
    if (mask & 0x10000) {
        if (set & 0x10000) {
            if (!(obj->f14 & 0x10000)) ((ViD*)lbl_8054DD84)->RemoveObjectFromRayCastOptim(obj);
        } else {
            if (obj->f14 & 0x10000) ((ViD*)lbl_8054DD84)->AddObjectToRayCastOptim(obj);
        }
    }
    obj->f14 = set | (obj->f14 & ~clear);
    obj->UpdateInheritApplyFlag();
    obj->UpdateInheritRenderFlag();
    if (mask & 0x1000) obj->UpdateRenderState(1);
}

extern "C" char* fn_8011AB78(char* pc) {
    OBJ* obj = fn_800817F0();
    long clear = fn_8007E2C0();
    long set = fn_8007E2C0();
    OBJ_ControlSet_C(obj, set, clear);
    return pc + 4;
}

long OBJ_ListGet_C(OBJ* obj) {
    return obj->s7C;
}

extern "C" char* fn_8011ABD0(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434(OBJ_ListGet_C(obj));
    return pc + 4;
}

void OBJ_ListSet_C(OBJ* obj, long v) {
    ((ViD*)lbl_8054DD84)->OBJScriptListSet(obj, v);
}

extern "C" char* fn_8011AC1C(char* pc) {
    OBJ* obj = fn_800817F0();
    long v = fn_8007E2C0();
    ((ViD*)lbl_8054DD84)->OBJScriptListSet(obj, v);
    return pc + 4;
}

long LST_ObjectNbGet_C(long list) {
    return *(long*)((char*)lbl_8054DD84 + list * 0xc + 0x4c58);
}

extern "C" char* fn_8011AC78(char* pc) {
    long list = fn_8007E2C0();
    fn_8007E434(LST_ObjectNbGet_C(list));
    return pc + 4;
}

extern "C" char* fn_8011ACD8(char* pc) {
    long idx = fn_8007E2C0();
    long list = fn_8007E2C0();
    fn_8007E434(LST_ObjectGet_C(list, idx));
    return pc + 4;
}

// Out of address order: fn_8011ACD8 calls it (bl).
long LST_ObjectGet_C(long list, long idx) {
    long* items = *(long**)((char*)lbl_8054DD84 + list * 0xc + 0x4c54);
    return items[idx];
}

extern "C" char* fn_8011AD80(char* pc) {
    OBJ* obj = fn_80090490();
    long list = fn_8007E2C0();
    fn_8007E434(fn_8011AD1C(list, (unsigned long)obj));
    return pc + 4;
}

// Out of address order: fn_8011AD80 calls it (bl). Index of value in the list, or -1.
// NONMATCHING: 97.2% register allocation of the list cursor and end pointer; logic verified
extern "C" long fn_8011AD1C(long list, unsigned long value) {
    char* rec = (char*)lbl_8054DD84 + list * 0xc;
    long count = *(long*)(rec + 0x4c58);
    unsigned long* items = *(unsigned long**)(rec + 0x4c54);
    unsigned long* end = items + count;
    for (unsigned long* p = items; p < end; p++) {
        if (*p == value) return p - items;
    }
    return -1;
}

long OBJ_IsRender_C(OBJ* obj) {
    return (obj->f14 & 0x40) != 0;
}

extern "C" char* fn_8011ADD8(char* pc) {
    OBJ* obj = fn_800817F0();
    fn_8007E434(OBJ_IsRender_C(obj));
    return pc + 4;
}
