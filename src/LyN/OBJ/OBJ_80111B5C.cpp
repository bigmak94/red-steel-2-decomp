// Engine OBJ modifier-list / reinit / duplicate functions of packet D0449, main.dol 0x80111B5C-0x8011341C:
// AfterMatrixReAlloc, AllocMatrix, the Reset/Restore apply-render modifier walks, AddAllObjList, the Reinit passes,
// the inherit-flag updates, po_Duplicate, ChangeReference, MergeModifiers and the OBJ pool (fn_801130B0 / fn_8011326C).
// This file does not include lyn.h: the layouts used here are declared locally.
#pragma pool_data on

struct MTH_tt_TrMatrix { float f[36]; };        // 0x90 bytes: two 4x4 blocks + 4 floats
struct OBJ;
struct OBJ_tt_Hierarchy;
struct MDF;
struct ViD;
struct BV_BoundingVolume;

struct LOA_tt_KeyAdr { OBJ* obj; };

// TOOarray {data, stride, x8, count}: 16 bytes
struct TOOarray { void* data; unsigned long stride; unsigned long x8; unsigned long count; };

// OBJ hierarchy link: first word = owner OBJ*
struct OBJHie { OBJ* owner; OBJ* f4; unsigned long f8; MTH_tt_TrMatrix* local; };

// Engine object, 0x9C bytes (pool element size).
struct OBJ {
    MTH_tt_TrMatrix* cur;                       // 0x00 matrix array (count from flags 0x80 / 0x100)
    unsigned char b04;
    char p05[3];
    OBJHie* hie;                                // 0x08
    char p0c[4];
    unsigned long f10;                          // 0x10 (zeroed by AllocMatrix)
    unsigned long f14;                          // 0x14 flags
    unsigned long f18;                          // 0x18 flags
    unsigned long f1c;                          // 0x1C flags
    unsigned long f20;                          // 0x20
    unsigned long f24;                          // 0x24
    unsigned char b28;                          // 0x28
    unsigned char b29;                          // 0x29
    unsigned char b2a;                          // 0x2A
    unsigned char p2b;
    TOOarray mods;                              // 0x2C modifier list of MDF*, count at 0x38
    char p3c[0x18];
    unsigned long f54;                          // 0x54
    char p58[8];
    unsigned long f60;                          // 0x60
    char p64[0x10];
    char p74;
    unsigned char b75;                          // 0x75
    char p76[2];
    unsigned char b78;                          // 0x78
    char p79;
    unsigned short s7a;                         // 0x7A
    unsigned short s7c;                         // 0x7C
    char p7e[2];
    OBJ* f80;                                   // 0x80
    OBJHie* f84;                                // 0x84 link, first word = owner OBJ*
    char p88[4];
    MDF* f8c;                                   // 0x8C parent modifier (owner at +0x18)
    char p90[0xc];

    void AfterMatrixReAlloc();
    void AllocMatrix(MTH_tt_TrMatrix* init);
    void ResetRenderModifiers(unsigned long a);
    void ResetApplyRenderModifiers(unsigned long a);
    void ResetApplyRenderSameTypeModifiers(OBJ* src, unsigned long a);
    void RestoreApplyRenderModifiers(unsigned long a);
    void AddAllObjList(TOOarray* list, unsigned long flag);
    void AskForReinit();
    static void ReinitPass();
    static void ChangeRefPass();
    void Reinit();
    void UpdateSectoApply(unsigned long a);
    void UpdateInheritApplyFlag();
    void UpdateInheritRenderFlag();
    void ChangeControlRender(unsigned long a);
    OBJ* po_Duplicate(unsigned long a, MTH_tt_TrMatrix* mtx, unsigned long b, unsigned long key);
    void ChangeReference(OBJ* a, OBJ* b);
    void MergeModifiers(OBJ* src, unsigned long flag);
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long start);
    void HieReinit();
    void HieChangeReference(OBJ* a, OBJ* b);
    void HieDuplicate(OBJ_tt_Hierarchy* h);
    void RestoreMatrixFromInit();
    void UpdateDisplayMatrix();
    void UpdateBVChange(BV_BoundingVolume* bv);
    void UpdateRenderState(unsigned char a);
    void RecomputeAbleFlags();
    void AfterReinitPass();
    MTH_tt_TrMatrix* pt_GetMatrixInit();
    MTH_tt_TrMatrix* pt_GetMatrixOld();
};

// Modifier record (MDF). The vtable slots used here are at 8 + 4*index; the fillers keep the indices exact.
struct MDF {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(unsigned long a, unsigned long b);     // 0x14
    virtual void vf4();                                     // 0x18
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();                                    // 0x38
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual MDF* vf27(OBJ* o, unsigned long a, unsigned long b);   // 0x74
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42(unsigned long a, unsigned long b);   // 0xB0
    virtual void vf43(unsigned long a);                    // 0xB4
    virtual void vf44(unsigned long a);                    // 0xB8
    virtual void vf45(OBJ* a, OBJ* b);                     // 0xBC
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();                                   // 0xF4

    unsigned long f4;                                      // 0x04 flags
    unsigned short u8;                                     // 0x08
    unsigned short type;                                   // 0x0A
    char p0c[0x0c];
    OBJ* owner;                                            // 0x18
    char p1c[8];
    TOOarray children;                                     // 0x24 (data, stride, x8, count)
    void FullUpdateGraphicInstances();
};

// Element of a TOOarray of OBJ* (stride from the array).
inline MDF* OBJ_ModAt(OBJ* o, unsigned long i) { return *(MDF**)((char*)o->mods.data + i * o->mods.stride); }
inline OBJ* ViD_ListObj(TOOarray* a, unsigned long i) { return *(OBJ**)((char*)a->data + i * a->stride); }

// Universe (ViD): flags at 4, the parent-object pointer at 0xC, three TOOarrays.
struct ViD {
    char p0[4];
    unsigned long f4;                                      // 0x04 flags
    char p8[4];
    void* f0c;                                             // 0x0C
    char p10[0x4138 - 0x10];
    TOOarray listA;                                        // 0x4138
    char p2[0x414c - 0x4148];
    TOOarray listB;                                        // 0x414C
    char p3[0x4188 - 0x415C];
    TOOarray listC;                                        // 0x4188

    void RegVariableTest(unsigned long a, unsigned long b);
    long b_TestFilterObject(void* o);
    long b_OBJCanApply(OBJ* o, unsigned char* p);
    void RemoveFromListDirty(OBJ* o);
    void OBJScriptListSet(OBJ* o, unsigned long v);
    void ModifierListRemoveAt(TOOarray* list, unsigned long idx);
    void SectoUpdateOneObj(OBJ* o);
    void OBJListInsert(OBJ* o);
};

// Object pool: chunk header 0x10 bytes (head index, count, used, base), elements 0x9C bytes.
struct OBJChunk { unsigned long head; unsigned long count; unsigned long used; char* base; };
struct OBJPool { OBJChunk** chunks; unsigned long n; unsigned long cap; unsigned long perChunk; unsigned long align; };
// Heap state record (heap + 0x00..0x1F stack, top at 0x20, cur at 0x24).
struct HeapStk { unsigned long a[8]; unsigned long top; unsigned long cur; };

extern ViD* lbl_8054DD84;                                  // universe
extern OBJPool* lbl_8054DD94;                              // OBJ pool
extern char lbl_804A807C[0x480];                           // engine heap
extern float lbl_8054F078;                                 // 1.0f

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, long c, unsigned long n);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long align);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long flags);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" HeapStk* fn_80007368(void* heap);
extern "C" void fn_80025094(void* arr, unsigned long stride, unsigned long count, unsigned long flag);
extern "C" void fn_80025170(void* arr);
extern "C" void fn_80025230(void* arr, const void* elem);
extern "C" void fn_80025548(void* arr, unsigned long idx);
extern "C" void fn_80076C38(void* universe, void* list, MDF* m);
extern "C" void* fn_80076DE4(void* universe, void* list, unsigned long type, unsigned long flag);
extern "C" long fn_8006F374(void* list, unsigned long n);
extern "C" void fn_80111A7C(void* list, unsigned long n);
extern "C" MTH_tt_TrMatrix* fn_8006D108(OBJ* o, long a, long b);
extern "C" void fn_8010FB3C(OBJ* self, const MTH_tt_TrMatrix* m);
extern "C" void fn_800B43B4(OBJ* o, TOOarray* list, unsigned long flag);
extern "C" void fn_8011D2E8(void* p, OBJ* child);
extern "C" void fn_80083024(const char* fmt, ...);
extern "C" void* __ct__3OBJFv(void* mem);
// NONMATCHING: 97.7% register/scheduling (carried from earlier pass)
extern "C" void fn_80112968(OBJ* self, unsigned long a, unsigned long b);
// NONMATCHING: 90.6% pool-alloc register numbering (p/i/align/dataOff) and ctr-loop/ok branch layout
extern "C" OBJ* fn_801130B0(unsigned long size);
// NONMATCHING: 98.8% register numbering (carried from earlier pass)
extern "C" OBJ* fn_8011326C(OBJChunk* c);
extern "C" LOA_tt_KeyAdr* LOA_pt_KeySearchAddress(unsigned long key, unsigned long x);
extern "C" void LOA_AddAddress(unsigned long key, void* addr);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);

// ---- Matrix re-allocation -------------------------------------------------------------------------------------
// NONMATCHING: 98.7% register/scheduling (carried from earlier pass)
void OBJ::AfterMatrixReAlloc() {
    unsigned long n = mods.count;
    for (unsigned long i = 0; i < n; i++) {
        MDF* m = OBJ_ModAt(this, i);
        if (m) m->vf12();
    }
}

// NONMATCHING: 93.3% register/scheduling (carried from earlier pass)
void OBJ::AllocMatrix(MTH_tt_TrMatrix* init) {
    f10 = 0;
    unsigned long count = 1;
    if (f14 & 0x80) count = 2;
    if (f14 & 0x100) count++;
    if (cur) fn_800403C4(lbl_804A807C, cur);
    cur = (MTH_tt_TrMatrix*)fn_800400DC(lbl_804A807C, count * 0x90, 1);
    if (init == 0) {
        float one = lbl_8054F078;
        for (unsigned long i = 0; i < count; i++) {
            MTH_tt_TrMatrix* m = (MTH_tt_TrMatrix*)((char*)cur + i * 0x90);
            memset(m, 0, 0x90);
            m->f[31] = one;
            m->f[26] = one;
            m->f[21] = one;
            m->f[16] = one;
            m->f[15] = one;
            m->f[10] = one;
            m->f[5] = one;
            m->f[0] = one;
        }
    } else {
        for (unsigned long i = 0; i < count; i++) {
            MTH_tt_TrMatrix* d = (MTH_tt_TrMatrix*)((char*)cur + i * 0x90);
            if (d != init) memcpy(d, init, 0x90);
        }
    }
}

// ---- Render modifier walks ------------------------------------------------------------------------------------
void OBJ::ResetRenderModifiers(unsigned long a) {
    unsigned long n = mods.count;
    for (unsigned long i = 0; i < n; i++) {
        MDF* m = OBJ_ModAt(this, i);
        if (!m) continue;
        if (a && (m->f4 & 0x200)) continue;
        if (!(m->f4 & 0x8)) continue;
        m->f4 &= ~0x8ul;
        if (m->owner->f14 & 0x40) m->vf43(0);
    }
}

// NONMATCHING: 99.0% register/scheduling (carried from earlier pass)
void OBJ::ResetApplyRenderModifiers(unsigned long a) {
    unsigned long n = mods.count;
    for (unsigned long i = 0; i < n; i++) {
        MDF* m = OBJ_ModAt(this, i);
        if (!m) continue;
        if (a && (m->f4 & 0x200)) continue;
        if (m->f4 & 0x8) {
            m->f4 &= ~0x8ul;
            if (m->owner->f14 & 0x40) m->vf43(0);
        }
        if (m->f4 & 0x2) {
            m->f4 &= ~0x2ul;
            if (m->owner->f14 & 0x400) m->vf42(0, 0);
        }
    }
}

// NONMATCHING: 99.0% register/scheduling (carried from earlier pass)
void OBJ::ResetApplyRenderSameTypeModifiers(OBJ* src, unsigned long a) {
    unsigned long n = mods.count;
    for (unsigned long i = 0; i < n; i++) {
        MDF* m = OBJ_ModAt(this, i);
        if (!m) continue;
        if (a && (m->f4 & 0x200)) continue;
        if (!fn_80076DE4(lbl_8054DD84, (char*)src + 0x2c, m->type, 0)) continue;
        if (m->f4 & 0x8) {
            m->f4 &= ~0x8ul;
            if (m->owner->f14 & 0x40) m->vf43(0);
        }
        if (m->f4 & 0x2) {
            m->f4 &= ~0x2ul;
            if (m->owner->f14 & 0x400) m->vf42(0, 0);
        }
    }
}

// NONMATCHING: 93.4% 24-byte shortfall, block layout (carried from earlier pass)
void OBJ::RestoreApplyRenderModifiers(unsigned long a) {
    unsigned long n = mods.count;
    for (unsigned long i = 0; i < n; i++) {
        MDF* m = OBJ_ModAt(this, i);
        if (!m) continue;
        if (a && (m->f4 & 0x200)) continue;
        unsigned long t4 = m->f4 & 0x4;
        if (t4) {
            if (!(m->f4 & 0x8)) {
                m->f4 |= 0x8;
                if (m->owner->f14 & 0x40) m->vf43(1);
            }
        } else if (m->f4 & 0x8) {
            m->f4 &= ~0x8ul;
            if (m->owner->f14 & 0x40) m->vf43(0);
        }
        unsigned long t1 = m->f4 & 0x1;
        if (t1) {
            if (!(m->f4 & 0x2)) {
                m->f4 |= 0x2;
                if (m->owner->f14 & 0x400) m->vf42(1, 0);
            }
        } else if (m->f4 & 0x2) {
            m->f4 &= ~0x2ul;
            if (m->owner->f14 & 0x400) m->vf42(0, 0);
        }
    }
}

// Removes the entries of list[] whose filter test fails (swap-with-last); returns the new count.
extern "C" unsigned long fn_80112198(OBJ** arr, unsigned long n) {
    for (unsigned long i = 0; n > i; i++) {
        OBJ* o = arr[i];
        if (o == 0 || lbl_8054DD84->b_TestFilterObject(o) == 0) {
            OBJ* last = arr[n - 1];
            n--;
            arr[i] = last;
            i--;
        }
    }
    return n;
}

void OBJ::AddAllObjList(TOOarray* list, unsigned long flag) {
    if (list) {
        OBJ* self = this;
        fn_80025230(list, &self);
        if (flag & 1) f18 |= 0x10;
        if (u32_ModifierFindByType(4, 0xFFFFFFFF) != 0xFFFFFFFF) fn_800B43B4(this, list, flag);
    }
}

void OBJ::AskForReinit() {
    if (f18 & 0x10) return;
    AddAllObjList(&lbl_8054DD84->listA, 1);
}

// ---- Reinit passes --------------------------------------------------------------------------------------------
void OBJ::ReinitPass() {
    if (lbl_8054DD84->listB.count) ChangeRefPass();
    for (unsigned long i = 0; i < lbl_8054DD84->listA.count; i++) {
        OBJ* o = ViD_ListObj(&lbl_8054DD84->listA, i);
        if (o && (o->f18 & 0x10)) o->Reinit();
    }
    for (unsigned long i = 0; i < lbl_8054DD84->listA.count; i++) {
        OBJ* o = ViD_ListObj(&lbl_8054DD84->listA, i);
        if (o) o->AfterReinitPass();
    }
    fn_80025170(&lbl_8054DD84->listA);
}

void OBJ::ChangeRefPass() {
    for (unsigned long i = 0; i < lbl_8054DD84->listB.count; i += 2) {
        OBJ* o = ViD_ListObj(&lbl_8054DD84->listB, i);
        if (o) {
            for (unsigned long j = 0; j < lbl_8054DD84->listB.count; j += 2) {
                o->ChangeReference(ViD_ListObj(&lbl_8054DD84->listB, j + 1), ViD_ListObj(&lbl_8054DD84->listB, j));
            }
        }
    }
    fn_80025170(&lbl_8054DD84->listB);
}

// NONMATCHING: 91.8% 16-byte shortfall, register/scheduling (carried from earlier pass)
void OBJ::Reinit() {
    unsigned long v = f14;
    f18 &= ~0x10ul;
    if (v & 0x4) f14 = v | 0x8;
    else f14 = v & ~0x8ul;
    v = f14;
    if (v & 0x10) f14 = v | 0x20;
    else f14 = v & ~0x20ul;
    v = f14;
    if (v & 0x20000) f14 = v | 0x40000;
    else f14 = v & ~0x40000ul;
    v = f14;
    unsigned long r0 = f18;
    r0 &= ~0x800000ul;
    r0 &= ~0x100000ul;
    f14 = v & ~0x1000ul;
    r0 &= ~0x200000ul;
    r0 &= ~0x4000ul;
    r0 &= ~0x8000ul;
    r0 &= ~0x20000ul;
    r0 &= ~0x100ul;
    f18 = r0;
    if (f18 & 0x80) lbl_8054DD84->RemoveFromListDirty(this);
    if (hie && hie->owner && (hie->owner->f18 & 0x10)) hie->owner->Reinit();
    if (f84) f84->f4 = 0;
    HieReinit();
    RestoreMatrixFromInit();
    f24 = f20;
    lbl_8054DD84->OBJScriptListSet(this, s7a);
    unsigned long n = mods.count;
    for (unsigned long i = 0; n > i; i++) {
        MDF* m = OBJ_ModAt(this, i);
        if (m) {
            if (m->f4 & 0x100) {
                lbl_8054DD84->ModifierListRemoveAt(&mods, i);
                i--;
                n--;
                m->vf3(1, 0);
            } else {
                m->vf4();
            }
        }
    }
    UpdateDisplayMatrix();
    UpdateBVChange(0);
    lbl_8054DD84->SectoUpdateOneObj(this);
    n = mods.count;
    for (unsigned long i = 0; i < n; i++) {
        MDF* m = OBJ_ModAt(this, i);
        if (m) m->vf59();
    }
    RecomputeAbleFlags();
    UpdateInheritApplyFlag();
    UpdateInheritRenderFlag();
}

void OBJ::UpdateSectoApply(unsigned long a) {
    unsigned long old = f18;
    if (a) f18 &= ~0x10000ul;
    else f18 |= 0x10000;
    if ((old & 0x10000) != (f18 & 0x10000)) fn_80112968(this, (f18 & 0x10000) == 0, 1);
}

// ---- Inherit flags ----------------------------------------------------------------------------------------------
// NONMATCHING: 94.8% register/scheduling (carried from earlier pass)
void OBJ::UpdateInheritApplyFlag() {
    unsigned long ok = (f14 & 0x8) != 0;
    MDF* m5 = f8c;
    while (m5 && ok) {
        OBJ* o = m5->owner;
        if (!(m5->f4 & 0x2) || !(o->f14 & 0x400)) ok = 0;
        m5 = o->f8c;
    }
    OBJ* p = 0;
    if (f84) p = f84->owner;
    while (p && ok) {
        MDF* m = (MDF*)fn_80076DE4(lbl_8054DD84, (char*)p + 0x2c, 6, 0);
        if (!m) break;
        if (!(m->f4 & 0x2) || !(p->f14 & 0x400)) ok = 0;
        p = p->f84 ? p->f84->owner : 0;
    }
    unsigned long old = f14;
    if (ok) f14 |= 0x400;
    else f14 &= ~0x400ul;
    if ((old & 0x400) != (f14 & 0x400)) {
        unsigned long v = 0;
        if (f14 & 0x400) {
            unsigned char* q;
            if (lbl_8054DD84->b_OBJCanApply(this, q)) v = 1;
        }
        fn_80112968(this, v, 0);
    }
}

// NONMATCHING: 95.3% 4-byte shortfall, register/scheduling (carried from earlier pass)
void OBJ::UpdateInheritRenderFlag() {
    unsigned long ok = (f14 & 0x20) != 0;
    MDF* m5 = f8c;
    while (m5 && ok) {
        OBJ* o = m5->owner;
        if (!(m5->f4 & 0x8) || !(o->f14 & 0x40)) ok = 0;
        m5 = o->f8c;
    }
    OBJ* p = 0;
    if (f84) p = f84->owner;
    while (p && ok) {
        MDF* m = (MDF*)fn_80076DE4(lbl_8054DD84, (char*)p + 0x2c, 6, 0);
        if (!m) break;
        if (!(m->f4 & 0x8) || !(p->f14 & 0x40)) ok = 0;
        p = p->f84 ? p->f84->owner : 0;
    }
    unsigned long old = f14;
    if (ok) f14 |= 0x40;
    else f14 &= ~0x40ul;
    if ((old & 0x40) != (f14 & 0x40)) ChangeControlRender(f14 & 0x40);
}

// Propagates a flag down the child tree (MDF children, type 6). Args: a = clear/set flag, b = recurse flag.
extern "C" void fn_80112968(OBJ* self, unsigned long a, unsigned long b) {
    if (a == 0) lbl_8054DD84->RegVariableTest(2, (unsigned long)self);
    unsigned long n = self->mods.count;
    for (unsigned long i = 0; i < n; i++) {
        MDF* m = OBJ_ModAt(self, i);
        if (!m) {
            fn_80083024("[OBJ]FAT4033: Fatal error while loading object $k%x : the modifier at index %d is null.\n", self->f60, i);
            continue;
        }
        if (m->f4 & 0x2) m->vf42(a, b);
        m->vf44(a);
        if (b && m->type == 6) {
            unsigned long c = m->children.count;
            for (unsigned long j = 0; j < c; j++) {
                OBJ* ch = *(OBJ**)((char*)m->children.data + j * m->children.stride);
                if (ch->mods.count != 0) {
                    fn_80112968(ch, a, b);
                    if (a) ch->f1c |= 0x20000000ul;
                    else ch->f1c &= ~0x20000000ul;
                }
            }
        }
    }
}

extern "C" unsigned long fn_80112ABC() { return 0; }

// NONMATCHING: 99.1% register/scheduling (carried from earlier pass)
void OBJ::ChangeControlRender(unsigned long a) {
    if (a) UpdateDisplayMatrix();
    UpdateRenderState(0);
    if (a == 0) lbl_8054DD84->RegVariableTest(3, (unsigned long)this);
    unsigned long n = mods.count;
    for (unsigned long i = 0; i < n; i++) {
        MDF* m = OBJ_ModAt(this, i);
        if (a) {
            if (m->f4 & 0x8) m->vf43(a);
        }
        if (a == 0) {
            if (m->f4 & 0x8) m->vf43(a);
        }
    }
}

// ---- Duplicate ------------------------------------------------------------------------------------------------
// NONMATCHING: 94.1% obj/c stack-slot and register numbering; ListC search loop keeps CTR counter and hoisted count (target re-reads count each pass); 28-byte shortfall
OBJ* OBJ::po_Duplicate(unsigned long a, MTH_tt_TrMatrix* mtx, unsigned long b, unsigned long key) {
    HeapStk* hs = fn_80007368(lbl_804A807C);
    hs->cur = 1;
    unsigned long top = hs->top;
    hs->top = top + 1;
    hs->a[top + 1] = 1;

    OBJ* obj = 0;
    if (key) {
        LOA_tt_KeyAdr* ka = LOA_pt_KeySearchAddress(key, 0);
        if (ka) {
            obj = ka->obj;
            if (obj->cur) return obj;
            for (unsigned long i = 0; i < lbl_8054DD84->listC.count; i++) {
                if (ViD_ListObj(&lbl_8054DD84->listC, i) == obj) {
                    fn_80025548(&lbl_8054DD84->listC, i);
                    break;
                }
            }
        } else {
            obj = fn_801130B0(0x9c);
            if (obj) obj = (OBJ*)__ct__3OBJFv(obj);
            LOA_AddAddress(key, obj);
        }
    } else {
        obj = fn_801130B0(0x9c);
        if (obj) obj = (OBJ*)__ct__3OBJFv(obj);
    }

    hs = fn_80007368(lbl_804A807C);
    if (hs->top == 0) {
        hs->cur = 0;
        hs->top = 0xFFFFFFFF;
    } else {
        hs->top = hs->top - 1;
        hs->cur = hs->a[hs->top];
    }

    OBJ* src = this;
    fn_80025230(&lbl_8054DD84->listB, &obj);
    fn_80025230(&lbl_8054DD84->listB, &src);

    obj->f14 = f14;
    obj->f10 = f10;
    obj->f14 |= 0x800;
    obj->f18 = f18;
    obj->f18 &= ~0x20000000ul;
    obj->f18 &= ~0x400000ul;
    obj->f18 &= ~0x400ul;
    obj->f18 &= ~0x200ul;
    obj->f18 &= ~0x40ul;
    obj->f18 |= 0x40000;
    obj->f18 |= 0x80000;
    obj->f20 = f20;
    obj->f24 = f24;
    obj->s7a = s7a;
    lbl_8054DD84->OBJScriptListSet(obj, s7c);
    obj->b78 = b78;
    obj->b28 = b28;
    obj->b29 = b29;
    obj->b04 = b04;
    obj->b2a = b2a;
    obj->b75 = b75;
    obj->AllocMatrix(cur);
    obj->HieDuplicate((OBJ_tt_Hierarchy*)hie);

    if (mtx) {
        if (obj->hie && obj->hie->f4 && (obj->f14 & 0x80)) {
            MTH_tt_TrMatrix tA;
            MTH_tt_TrMatrix tB;
            MTH_tt_TrMatrix* g = fn_8006D108(obj->hie->f4, 1, 1);
            MTH_TrMatrixInvert(&tA, g);
            MTH_TrMatrixMul(&tB, mtx, &tA);
            fn_8010FB3C(obj, &tB);
        } else {
            fn_8010FB3C(obj, mtx);
        }
        MTH_tt_TrMatrix* old = obj->pt_GetMatrixOld();
        if (old != mtx) memcpy(old, mtx, 0x90);
    } else {
        fn_8010FB3C(obj, pt_GetMatrixInit());
        MTH_tt_TrMatrix* g = fn_8006D108(this, 1, 1);
        MTH_tt_TrMatrix* old = obj->pt_GetMatrixOld();
        if (old != g) memcpy(old, g, 0x90);
    }

    obj->f80 = (OBJ*)lbl_8054DD84->f0c;
    obj->f54 = f60 ? f60 : f54;
    obj->f60 = key ? key : 0;
    if (a) {
        obj->f18 |= 0x10000000;
        obj->f54 = f60 ? f60 : f54;
        obj->f80 = f80;
    }

    fn_80025094(&obj->mods, 4, mods.count, 1);
    for (unsigned long i = 0; i < mods.count; i++) {
        MDF* m = OBJ_ModAt(this, i);
        if (m) {
            MDF* c = m->vf27(obj, a, 0);
            if (c) {
                fn_80076C38(lbl_8054DD84, &obj->mods, c);
                c->owner = obj;
            }
        }
    }

    obj->AskForReinit();
    if (b) {
        if (!(lbl_8054DD84->f4 & 0x10000)) {
            if (a == 0 && lbl_8054DD84->f0c) fn_8011D2E8(lbl_8054DD84->f0c, obj);
            lbl_8054DD84->OBJListInsert(obj);
        }
    }
    obj->f18 &= ~0x4000000ul;
    return obj;
}

// Pool allocation of one OBJ (the size argument is ignored: elements are 0x9C bytes).
extern "C" void* fn_801130A8() { return 0; }

extern "C" OBJ* fn_801130B0(unsigned long size) {
    (void)size;
    OBJPool* p = lbl_8054DD94;
    unsigned long i;
    for (i = 0; i < p->n; i++) {
        OBJ* e = fn_8011326C((OBJChunk*)p->chunks[i]);
        if (e) return e;
    }
    unsigned long align = p->align;
    unsigned long rem = 0x10 - (0x10 / align) * align;
    unsigned long pad = rem ? align - rem : 0;
    unsigned long dataOff = pad + 0x10;
    unsigned long bytes = dataOff + p->perChunk * 0x9c;
    OBJChunk* c = (OBJChunk*)fn_800401B0(lbl_804A807C, bytes, align, fn_80007368(lbl_804A807C)->cur);
    if (c) {
        c->head = 0;
        c->count = p->perChunk;
        c->used = 0;
        char* base = (char*)c + dataOff;
        if (base == 0) base = (char*)c + 0x10;
        c->base = base;
        unsigned long cnt = c->count;
        for (unsigned long k = 0; k < cnt - 1; k++) *(unsigned long*)(base + k * 0x9c) = k + 1;
        *(unsigned long*)(base + (cnt - 1) * 0x9c) = 0xFFFFFFFF;
    }
    long ok;
    if (p->chunks == 0 || p->n == p->cap) {
        unsigned long nc = (p->cap * 3) / 2 + 4;
        if (nc > p->cap * 2) nc = p->cap * 2;
        if (nc < 4) nc = 4;
        ok = fn_8006F374(p, nc);
    } else {
        ok = 1;
    }
    if (ok) {
        p->chunks[p->n] = c;
        fn_80111A7C(p, p->n + 1);
    }
    unsigned long last = p->n - 1;
    return fn_8011326C(p->chunks[last]);
}

// Pops the head of a pool chunk (free list of 0x9C elements); returns 0 when the chunk is full.
extern "C" OBJ* fn_8011326C(OBJChunk* c) {
    unsigned long h = c->head;
    if (h == 0xFFFFFFFF) return 0;
    char* base = c->base;
    unsigned long used = c->used;
    char* e = base + h * 0x9c;
    unsigned long nu = used + 1;
    c->head = *(unsigned long*)e;
    c->used = nu;
    return (OBJ*)e;
}

// NONMATCHING: 98.9% register/scheduling (carried from earlier pass)
void OBJ::ChangeReference(OBJ* a, OBJ* b) {
    HieChangeReference(a, b);
    unsigned long n = mods.count;
    for (unsigned long i = 0; i < n; i++) {
        MDF* m = OBJ_ModAt(this, i);
        if (m) m->vf45(a, b);
    }
}

// NONMATCHING: 98.8% register/scheduling (carried from earlier pass)
void OBJ::MergeModifiers(OBJ* src, unsigned long flag) {
    unsigned long n = src->mods.count;
    unsigned long any = 0;
    for (unsigned long i = 0; i < n; i++) {
        MDF* m = OBJ_ModAt(src, i);
        if (!m) continue;
        if (flag && (m->f4 & 0x80)) continue;
        MDF* c = m->vf27(this, 1, 0);
        if (c) {
            c->f4 |= 0x10;
            fn_80076C38(lbl_8054DD84, &mods, c);
            c->owner = this;
            c->FullUpdateGraphicInstances();
            c->vf4();
            any = 1;
        }
    }
    if (any) RecomputeAbleFlags();
}
