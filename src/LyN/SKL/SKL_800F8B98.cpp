// SKL (skeleton) engine functions, 0x800F8B98-0x800F9C2C (packet D0464).
#include "LyN/lyn.h"

struct MTH_tt_Vector3;
struct BV_BoundingVolume;
struct MTH_tt_TrMatrix { char m[0x90]; };
struct MTH_tt_Box { MTH_tt_Vector3 c; MTH_tt_Vector3 mn; MTH_tt_Vector3 mx; };   // 0x24: min at +0xC, max at +0x18

struct K3D_GraphicInstance {
    virtual void vdel(long del);         // slot 0x08: deleting destructor
    void* bv4;                           // 0x04: BV_BoundingVolume*
    void SetBV(BV_BoundingVolume* bv);
    void SetMatrix(const MTH_tt_TrMatrix& m);
};
struct K3D_ShadowInstance {
    virtual void vdel(long del);
    char p04[0xD0 - 4];
    unsigned long d0;                    // 0xD0: bit 0x10000000 = matrix dirty
    void SetMatrix(const MTH_tt_TrMatrix* m);
};
struct K3D_GizmosArray {                 // 0x238 bytes
    char p000[0x128];
    unsigned char map128[0x100];         // 0x128: bone id -> gizmo index (0xFF = none)
    unsigned char* p228;                 // 0x228: byte array, one per slot
    void SetGizmosNumber(unsigned long n);
    void ResetIndex();
};
struct K3D_Scene {
    void RegisterInstanceVisibility(K3D_GraphicInstance* inst, const unsigned short* ids, unsigned short n);
};
struct K3D_Holder { char p00[0x10]; K3D_Scene* scene; };   // lbl_8054E090 points to this
struct MDF {
    void ChangeControlRender(unsigned long v);
};

struct OBJ {
    char p00[0x14];
    unsigned long flags14;               // 0x14: bit 0x1 = Apply
    unsigned long flags18;               // 0x18: bit 0x800 gates the render-state path
    char p1c[0x2A - 0x1C];
    unsigned char b2A;                   // 0x2A
    char p2B[0x74 - 0x2B];
    unsigned char b74;                   // 0x74
    char p75;
    unsigned short u76;                  // 0x76
    void Apply();
    void Reinit();
    void AfterReinitPass();
    void RestoreMatrixFromInit();
    void UpdateInheritApplyFlag();
    void UpdateInheritRenderFlag();
    void UpdateRenderState(unsigned char v);
    void UpdateBVChange(BV_BoundingVolume* bv);
    void PropagateSecto(unsigned short* p, unsigned char v);
    void GetOOBox(MTH_tt_Box* b);
    void GetAABox(MTH_tt_Box* b, unsigned long a);
    static void ChangeReference(OBJ* a, OBJ* b);
};

struct SKL_List { char* base; unsigned long stride; char p8[4]; unsigned long count; };   // list at SKL+0x20

struct SKL {
    virtual void vdel(long del);         // slot 0x08: deleting destructor
    virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();  virtual void vf5();
    virtual void vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();  virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21();                 // slot 0x5C
    virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual SKL* vclone(long a, long b); // slot 0x6C
    unsigned long u4;                    // 0x04: flags (0x40, 0x08 used by fn_800F960C)
    char p08[0x10];
    OBJ* p18;                            // 0x18: object handle passed to fn_8006D108
    char p1c[0x04];
    SKL_List* p20;                       // 0x20
    char* p24;                           // 0x24: OBJ* slots, byte stride u28
    unsigned long u28;                   // 0x28
    char p2c[0x04];
    unsigned long u30;                   // 0x30: slot count
    char p34[0x04];
    unsigned long u38;                   // 0x38
    void* p3c;                           // 0x3C
    void* p40;                           // 0x40
    void* p44;                           // 0x44
    unsigned long u48;                   // 0x48
    unsigned short u4C;                  // 0x4C: bone count
    char p4E[0x02];
    OBJ** p50;                           // 0x50: OBJ* array
    void* p54;                           // 0x54
    void* p58;                           // 0x58
    void* p5C;                           // 0x5C
    void* p60;                           // 0x60
    unsigned long u64;                   // 0x64
    unsigned long u68;                   // 0x68
    unsigned long u6C;                   // 0x6C
    unsigned long u70;                   // 0x70
    unsigned char b74[5];                // 0x74
    char p79[0x03];
    void* p7c[5];                        // 0x7C
    unsigned char b90;                   // 0x90
    char p91[0x03];
    K3D_GraphicInstance* p94;            // 0x94
    K3D_ShadowInstance* p98;             // 0x98
    K3D_GizmosArray* p9c;                // 0x9C

    long u32_GetBoneRank(OBJ* o) const;
};

extern char lbl_804A807C[0x480];         // engine heap
extern K3D_Holder* lbl_8054E090;         // scene holder (+0x10 = K3D_Scene*)
extern float lbl_8054F158;               // FLT_MAX
extern float lbl_8054F200;               // -FLT_MAX

extern "C" void fn_80025044(void* p, long a);
extern "C" void fn_80025094(void* p, unsigned long a, unsigned long b, long c);
extern "C" void fn_80025120(void* p);
extern "C" void fn_80025170(void* p);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* align);
extern "C" void* fn_80007368(void* heap);
extern "C" void fn_801117E4(OBJ* o, long a, long b);
extern "C" void fn_8016129C(SKL* s);
extern "C" void fn_80161398(SKL* s);
extern "C" void fn_801612E4(SKL* s);
extern "C" unsigned long fn_80113520(OBJ* o);
extern "C" void fn_8011FED4(void* list, long a, SKL* s);
extern "C" void fn_80120F5C(void* self, unsigned long a, unsigned long b);
extern "C" void fn_8012107C(SKL* self, long a, SKL* node, long b);
extern "C" void fn_801210A4(SKL* self);
extern "C" unsigned long* fn_80120114(void* list, long idx);
extern "C" void fn_80120BF0(SKL* s, long a);
extern "C" void fn_80120EA8(SKL* s, void* p18);
extern "C" unsigned short fn_80120160(void* list, unsigned short idx);
extern "C" void fn_800FA050(SKL* s, long a);
extern "C" void fn_800FA678(SKL* s);
extern "C" void fn_800FAFFC(SKL* s);
extern "C" void fn_800FAA08(SKL* s, void* m, unsigned long v, OBJ* w);
extern "C" void fn_800F9C2C(SKL* s);
extern "C" void fn_800F9F58(SKL* s);
extern "C" OBJ* fn_800852EC(SKL* s, unsigned long idx);
extern "C" void* fn_8006D108(void* desc, long a, long b);
extern "C" void fn_800B4364(MTH_tt_Vector3* v, const MTH_tt_TrMatrix* m);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void memset_generic(void* p, int c, unsigned long n);
extern "C" void* __ct__15K3D_GizmosArrayFv(void* self);
extern "C" void* __dt__15K3D_GizmosArrayFv(void* self, short del);
extern "C" void fn_800F8FA0(SKL* s);
extern "C" void fn_800F9330(SKL* s);
extern "C" void fn_800F9F58(SKL* s);
extern "C" void fn_800F901C(SKL* s);
void LOA_AddRefToAddress(void* p, long n);
long i32_Limit(long v, long lo, long hi);
void MTH_ComputeMinMaxBox(MTH_tt_Box* d, MTH_tt_Box* s);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);

extern "C" void fn_800F8B98(SKL* s) {
    fn_80025094((char*)s + 0x24, 8, 0x1E, 0);
    s->u38 = 0;
    s->p3c = 0;
    s->p40 = 0;
    s->p44 = 0;
    s->u48 = 0;
}

extern "C" void fn_800F8BEC(SKL* s, long arg1) {
    for (unsigned long i = 0; i < s->u30; i++) {
        OBJ* o = *(OBJ**)(s->p24 + i * s->u28);
        if (o) {
            unsigned short v = s->p18->u76;
            if (v != 0) o->u76 = v;
            fn_801117E4(o, arg1, 0);
        }
    }
    fn_80025120((char*)s + 0x24);
    if (arg1 == 0) {
        if (s->p3c) {
            fn_800403C4(lbl_804A807C, s->p3c);
            s->p3c = 0;
        }
        if (s->p40) {
            fn_800403C4(lbl_804A807C, s->p40);
            s->p3c = 0;
        }
        if (s->p44) {
            fn_800403C4(lbl_804A807C, s->p44);
            s->p44 = 0;
        }
        fn_8016129C(s);
    }
}

long SKL::u32_GetBoneRank(OBJ* o) const {
    unsigned long n = u30;
    for (unsigned long i = 0; i < n; i++) {
        if (*(OBJ**)(p24 + i * u28) == o) return i;
    }
    return -1;
}

extern "C" unsigned long fn_800F8D24(SKL* s) {
    unsigned long i;
    unsigned long bits = 0;
    for (i = 0; i < s->u30; i++) {
        if (*(OBJ**)(s->p24 + i * s->u28)) bits |= fn_80113520(*(OBJ**)(s->p24 + i * s->u28));
    }
    return (bits | 0x90) & 0xFFFFBFFF;
}

extern "C" void fn_800F8D90(SKL* s, unsigned long a1, unsigned long a2) {
    fn_800F8BEC(s, a2);
    if (s->p20) fn_8011FED4(&s->p20, a2, s);
    if (a2 == 0) {
        if (s->p58) {
            fn_800403C4(lbl_804A807C, s->p58);
            s->p58 = 0;
        }
        if (s->p9c) {
            __dt__15K3D_GizmosArrayFv(s->p9c, 1);
            s->p9c = 0;
        }
        if (s->u68) {
            fn_800403C4(lbl_804A807C, s->p60);
            s->p60 = 0;
            s->u68 = 0;
            s->u64 = 0;
        }
        for (unsigned long i = 0; i < 5; i++) {
            if (s->p7c[i]) {
                fn_800403C4(lbl_804A807C, s->p7c[i]);
                s->p7c[i] = 0;
            }
        }
        if (s->p50) {
            fn_800403C4(lbl_804A807C, s->p50);
            s->p50 = 0;
        }
        if (s->p54) {
            fn_800403C4(lbl_804A807C, s->p54);
            s->p54 = 0;
        }
        fn_800F8FA0(s);
        if (s->p94) s->p94->vdel(1);
        s->p94 = 0;
        fn_80120F5C(s, a1, a2);
        if (a1 != 0 && s) s->vdel(1);
    }
}

extern "C" SKL* fn_800F8F38(SKL* s, short flag) {
    if (s) {
        if ((char*)s + 0x24) fn_80025044((char*)s + 0x24, -1);
        if (flag > 0) fn_800403C4(lbl_804A807C, s);
    }
    return s;
}

extern "C" void fn_800F8FA0(SKL* s) {
    if (s->p98) {
        fn_80025170((char*)s->p98 + 0xBC);
        lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)s->p98, 0, 0);
        if (s->p98) s->p98->vdel(1);
        s->p98 = 0;
    }
}

extern "C" void fn_800F901C(SKL* s) {
    unsigned long* t = fn_80120114(s->p20, 0);
    unsigned long v;
    if (t) {
        v = *t;
    } else {
        v = 0;
    }
    OBJ* w = fn_800852EC(s, 0);
    fn_800FAA08(s, fn_8006D108(s->p18, 1, 1), v, w);
}

// NONMATCHING: 99.2% register allocation of the inner-loop list reads (logic verified)
extern "C" void fn_800F9098(SKL* s) {
    unsigned long n;
    unsigned long i;
    unsigned long j;
    OBJ* a;
    n = s->p20->count;
    for (i = 0; i < n; i++) {
        a = *(OBJ**)(s->p24 + i * s->u28);
        for (j = 0; j < n; j++) {
            SKL_List* l;
            unsigned long stride;
            char* base;
            l = s->p20;
            stride = l->stride;
            base = l->base;
            OBJ* b = *(OBJ**)(s->p24 + j * s->u28);
            unsigned long off = j * stride;
            if (b) {
                OBJ::ChangeReference(a, *(OBJ**)(base + off));
            }
        }
    }
}

extern "C" void fn_800F9134(SKL* s) {
    if (s->p20) {
        fn_80120BF0(s, 1);
        fn_80120EA8(s, s->p18);
        fn_800FA678(s);
        fn_800FAFFC(s);
        fn_800F901C(s);
        fn_800FA050(s, 0);
        fn_800F9098(s);
    }
}

extern "C" SKL* fn_800F91A8(SKL* s, long a1, long a2, long a3) {
    SKL* n = s->vclone(a1, a3);
    n->p20 = s->p20;
    LOA_AddRefToAddress(s->p20, 1);
    fn_8012107C(s, a1, n, a2);
    n->p94->SetBV((BV_BoundingVolume*)s->p94->bv4);
    fn_800F9134(n);
    for (unsigned long i = 0; i < 5; i++) {
        n->b74[i] = s->b74[i];
        if (s->p7c[i]) {
            n->p7c[i] = fn_800400DC(lbl_804A807C, 0x200, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        } else {
            n->p7c[i] = 0;
        }
    }
    return n;
}

extern "C" void fn_800F92A4(SKL* s) {
    fn_801210A4(s);
    if (s->p20) {
        fn_801612E4(s);
        unsigned short n = s->u4C;
        for (unsigned long i = 0; i < n; i++) {
            OBJ* o = fn_800852EC(s, i);
            if (o) {
                o->Reinit();
                o->b2A = 0;
            }
        }
        fn_800F901C(s);
        fn_800F9330(s);
    }
}

extern "C" void fn_800F9330(SKL* s) {
    if (s->p9c == 0) {
        void* mem = fn_800400DC(lbl_804A807C, 0x238, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
        if (mem) mem = __ct__15K3D_GizmosArrayFv(mem);
        s->p9c = (K3D_GizmosArray*)mem;
    }
    s->p9c->ResetIndex();
    unsigned long limit = i32_Limit((long)s->u4C - 1, 0, 0x100);
    unsigned long n30 = s->u30;
    unsigned long r29 = 0;
    if (s->p9c->p228 == 0) {
        s->p9c->p228 = (unsigned char*)fn_800400DC(lbl_804A807C, n30, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
    }
    memset_generic(s->p9c->p228, -1, n30);
    for (unsigned long i = 0; i < limit; i++) {
        unsigned long v = ((unsigned long*)s->p50)[i + 1];
        if (v) {
            s->p9c->map128[i] = (unsigned char)r29;
            for (unsigned long j = 0; j < n30 - 1; j++) {
                unsigned long w = *(unsigned long*)(s->p24 + (j + 1) * s->u28);
                if (w == v) {
                    s->p9c->p228[j] = (unsigned char)r29;
                    break;
                }
            }
            r29++;
        }
    }
    s->p9c->SetGizmosNumber(r29);
    fn_800F9F58(s);
    fn_800F9C2C(s);
}

extern "C" void fn_800F94B0(SKL* s) {
    unsigned short n = s->u4C;
    for (unsigned short i = 0; i < n; i++) {
        OBJ* o = fn_800852EC(s, (unsigned short)i);
        if (o && (fn_80120160(s->p20, i) & 2)) o->RestoreMatrixFromInit();
    }
}

extern "C" void fn_800F9530(SKL* s) {
    if (s->p20) {
        unsigned short n = s->u4C;
        for (unsigned short i = 0; i < n; i++) {
            if (s->p50[i]) s->p50[i]->UpdateInheritApplyFlag();
        }
    }
}

extern "C" void fn_800F959C(SKL* s, unsigned long a) {
    ((MDF*)s)->ChangeControlRender(a);
    if (s->p20) {
        unsigned short n = s->u4C;
        for (unsigned short i = 0; i < n; i++) {
            if (s->p50[i]) s->p50[i]->UpdateInheritRenderFlag();
        }
    }
}

// NONMATCHING: 99.9% one register swap in the render-flag setup (logic verified)
extern "C" void fn_800F960C(SKL* s, unsigned char arg1) {
    unsigned short n;
    unsigned long f4 = s->u4;
    long var4 = 1;
    if (!(f4 & 0x40)) {
        if (!(s->p18->flags18 & 0x800)) var4 = 0;
    }
    unsigned long r29 = 0;
    if (var4 && (f4 & 0x8)) r29 = 1;
    s->vf21();
    if (s->p20) {
        if (arg1 == 2) {
            n = s->u4C;
            for (unsigned short i = 0; i < n; i++) {
                if (s->p50[i]) s->p50[i]->UpdateRenderState(1);
            }
            fn_800FA050(s, 0);
        }
        if (r29) {
            lbl_8054E090->scene->RegisterInstanceVisibility(s->p94, (const unsigned short*)((char*)s->p18 + 0x64), (unsigned short)s->p18->b74);
        } else {
            lbl_8054E090->scene->RegisterInstanceVisibility(s->p94, 0, 0);
        }
        if (s->p98) {
            if (r29) {
                lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)s->p98, (const unsigned short*)((char*)s->p18 + 0x64), (unsigned short)s->p18->b74);
            } else {
                lbl_8054E090->scene->RegisterInstanceVisibility((K3D_GraphicInstance*)s->p98, 0, 0);
            }
        }
    }
}

extern "C" void* fn_800F9780(SKL* s, BV_BoundingVolume* bv) {
    if (s->p20) {
        unsigned short n = s->u4C;
        for (unsigned short i = 0; i < n; i++) {
            if (s->p50[i]) s->p50[i]->UpdateBVChange(bv);
        }
    }
    return s->p94->bv4;
}

extern "C" void fn_800F97FC(SKL* s) {
    if (s->p94) s->p94->SetMatrix(*(const MTH_tt_TrMatrix*)fn_8006D108(s->p18, 1, 1));
    if (s->p98) ((K3D_ShadowInstance*)s->p98)->SetMatrix((const MTH_tt_TrMatrix*)fn_8006D108(s->p18, 1, 1));
}

extern "C" void fn_800F9874(SKL* s, unsigned short* p, unsigned char v) {
    if (s->p20) {
        unsigned short n = s->u4C;
        for (unsigned short i = 0; i < n; i++) {
            if (s->p50[i]) s->p50[i]->PropagateSecto(p, v);
        }
    }
}

extern "C" void fn_800F98F0(SKL* s) {
    fn_801210A4(s);
    if (s->p20) {
        unsigned short n = s->u4C;
        for (unsigned short i = 0; i < n; i++) {
            if (s->p50[i]) s->p50[i]->AfterReinitPass();
        }
    }
}

// NONMATCHING: 97.7% loop counter kept as u16 (the target returns the counter register directly; call-argument scheduling differs)
extern "C" unsigned long fn_800F9960(SKL* s, OBJ* o) {
    unsigned short i;
    for (i = 0; i < s->u4C; i++) {
        if (fn_800852EC(s, i) == o) return (unsigned long)i;
    }
    return 0xFF;
}

extern "C" long fn_800F99C8(SKL* s, MTH_tt_Box* b) {
    MTH_tt_Box sp8;
    MTH_tt_TrMatrix sp30;
    unsigned long off;
    unsigned long i;
    OBJ* o;
    long ret;
    if (s->u4C == 0) return 0;
    fn_80017540(&b->mn, lbl_8054F158, lbl_8054F158, lbl_8054F158);
    fn_80017540(&b->mx, lbl_8054F200, lbl_8054F200, lbl_8054F200);
    ret = 0;
    i = 0;
    off = 0;
    while (i < s->u4C) {
        o = *(OBJ**)((char*)s->p50 + off);
        if (o) {
            ret = 1;
            o->GetOOBox(&sp8);
            fn_800B4364(&sp8.mn, (const MTH_tt_TrMatrix*)fn_8006D108(o, 1, 1));
            fn_800B4364(&sp8.mx, (const MTH_tt_TrMatrix*)fn_8006D108(o, 1, 1));
            MTH_TrMatrixInvert(&sp30, (const MTH_tt_TrMatrix*)fn_8006D108(s->p18, 1, 1));
            fn_800B4364(&sp8.mn, &sp30);
            fn_800B4364(&sp8.mx, &sp30);
            MTH_ComputeMinMaxBox(b, &sp8);
        }
        i++;
        off += 4;
    }
    return ret;
}

extern "C" long fn_800F9AF8(SKL* s, MTH_tt_Box* b, unsigned long a) {
    MTH_tt_Box sp8;
    unsigned long off;
    unsigned long i;
    long flag;
    if (s->u4C == 0) return 0;
    fn_80017540(&b->mn, lbl_8054F158, lbl_8054F158, lbl_8054F158);
    fn_80017540(&b->mx, lbl_8054F200, lbl_8054F200, lbl_8054F200);
    flag = 0;
    i = 0;
    off = 0;
    while (i < s->u4C) {
        if (*(OBJ**)((char*)s->p50 + off)) {
            flag = 1;
            (*(OBJ**)((char*)s->p50 + off))->GetAABox(&sp8, a);
            MTH_ComputeMinMaxBox(b, &sp8);
        }
        i++;
        off += 4;
    }
    return flag;
}

extern "C" void fn_800F9BC0(SKL* s) {
    unsigned long n = s->u30;
    for (unsigned long i = 0; i < n; i++) {
        OBJ* o = *(OBJ**)(s->p24 + i * s->u28);
        if (o && (o->flags14 & 1)) o->Apply();
    }
}
