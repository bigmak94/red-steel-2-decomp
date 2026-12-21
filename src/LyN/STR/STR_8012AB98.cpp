// Script API: STR (on-screen text) record helpers and natives. Packet D0240: 8012AB98..8012BED4.
#include "LyN/lyn.h"

struct UNI_ { char pad0[0xc]; char* p0c; };
struct CTX_ { char pad0[0x23804]; char* p23804; unsigned long pad23808; unsigned long cur; unsigned long next; };
enum GOM_Type { GOM_Type_9 = 9 };
struct K3D_geometric {
    char pad0[0x28];
    long u28;
    void* po_GetGOM(GOM_Type t, unsigned long a);
};
struct MDF { K3D_geometric* po_GetGeometric(long i); };
struct K3D_material_WiiBrush { static const char* spstr_GetClassName(); };
struct K3D_material_WiiPaint { static const char* spstr_GetClassName(); };
struct STR_Tmp { unsigned long w0; unsigned char b4; unsigned char b5; char pad6[0x22]; unsigned char b28; };
struct STR_Args { MTH_tt_Vector3 v; long a; long b; float c; float d; };
struct STR_Hdr { char pad0[0xa]; unsigned short u0A; };
struct STR_Reg { void* fn; unsigned long key; unsigned long z; };
struct STR_Rec {                                 // STR record (K3D object at +0x20)
    char pad0[0x28];
    long mode;                                   // +0x28 (2 or 3 = keyed list in use)
    char pad2C[0x104 - 0x2C];
    float f104;
    unsigned long flags108;                      // bit 0x20000 set/cleared by BA44
    char pad10C[0x134 - 0x10C];
    float f134;
    char pad138[0x144 - 0x138];
    unsigned long count144;
    unsigned long* k148;
    unsigned long* k14C;
};
struct BD_S { MTH_tt_Vector3 v; long a5; long a6; float f1; float f2; };
struct MTH_tt_TrMatrix;
struct K3D_VisualInstance;
class GOM_vgizmo {
public:
    void GetCurrentBuffer(K3D_VisualInstance* vi, MTH_tt_TrMatrix* mtx, MTH_tt_Vector3** a, MTH_tt_Vector3** b, MTH_tt_Vector3** c);
};

extern void* lbl_8054DD84;                                     // universe
extern void* lbl_8054DDF0;                                     // STR context (cur/next at +0x2380C/+0x23810)
extern void* lbl_8054E178;                                     // K3D root
extern char lbl_804A807C[0x480];                               // heap manager
extern char lbl_804B2904[];                                    // STR handler table
extern char** lbl_8054DE1C;                                    // VM stack: pointer per slot
extern long lbl_8054DE20;                                      // VM stack: byte offset of the top
extern long lbl_8054DE24;                                      // VM stack: slot count

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" unsigned long fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" long fn_8007E2C0();                                 // VM pop (long)
extern "C" float fn_8007F238();                                // VM pop (float)
extern "C" MTH_tt_Vector3* fn_8007E678();                      // VM pop (vector pointer)
extern "C" void* fn_80090490();                                // VM pop (OBJ pointer)
extern "C" void* fn_800F4C74();                                // VM pop (float pointer)
extern "C" void fn_8007E434(long v);                           // VM push (long)
extern "C" void fn_8007F298(float v);                          // VM push (float)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                // VM push (vector)
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80025B18(void* table, unsigned long key, void* reg);
extern "C" long LOA_pt_KeySearchRealAddress__FUlUl(unsigned long key, unsigned long idx);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" void* fn_8012CD10(void* obj, const char* cls);
extern "C" void fn_8012A788(void* rec, MTH_tt_Vector3* a, void* s);
extern "C" void fn_80103C44(void* rec, MTH_tt_Vector3* out, MTH_tt_Vector3* in, char* p, long sp);
extern "C" void fn_80103978(void* rec, MTH_tt_Vector3* out, char* p, long sp);
extern "C" void fn_802294A8(void* t, void* sub, unsigned long* count, long* arr);
extern "C" void fn_8012CEA0(void* rec, MTH_tt_Vector3* out, long key, long sp10, void* mtx);
extern "C" long fn_80228FDC(void* t, void* sub, float e, void* a, STR_Args* s, void* vp);
extern "C" long fn_80229148(void* t, void* sub, float e, long a, void* b, STR_Args* s, void* vp);
extern "C" long fn_80229214(void* t, void* sub, long a, long b, long c);
extern "C" long fn_802292A4(void* t, void* sub, long a, long b);
extern "C" void fn_8022931C(void* t, void* sub);
extern "C" long fn_802293A4(void* t, void* sub, long a);

// Takes the next record from the STR context (resolving a lazy handle first) into rec.
#define STR_TAKE_REC(rec, ctx)     { unsigned long v_ = ((CTX_*)lbl_8054DDF0)->cur;       if (v_ & 1) {           if (v_ & 0x10000) {               UNI_* u_ = (UNI_*)lbl_8054DD84;               ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(u_, u_->p0c + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));           } else {               ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84, ((CTX_*)lbl_8054DDF0)->p23804 + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));           } }     CTX_* ctx = (CTX_*)lbl_8054DDF0;     (rec) = (void*)ctx->cur;     ctx->cur = ctx->next; }

extern "C" char* fn_8012B44C(char* pc);
extern "C" char* fn_8012B51C(char* pc);
extern "C" char* fn_8012B840(char* pc);
extern "C" char* fn_8012B96C(char* pc);
extern "C" char* fn_8012B364(char* pc);
extern "C" char* fn_8012BA64(char* pc);
extern "C" char* fn_8012B5F8(char* pc);
extern "C" char* fn_8012B6D4(char* pc);
extern "C" char* fn_8012BB48(char* pc);
extern "C" char* fn_8012BC58(char* pc);
extern "C" void fn_8007F080(MTH_tt_Vector3* v);

extern "C" long fn_8012AB98(void* rec, long key, STR_Args* s, void* vp, float e) {
    void* t = fn_8012CD10(rec, K3D_material_WiiPaint::spstr_GetClassName());
    if (t == 0) {
        return -1;
    }
    long a = LOA_pt_KeySearchRealAddress__FUlUl(key, 0);
    if (a != 0) {
        return fn_80228FDC(t, (char*)rec + 0x20, e, (void*)a, s, vp);
    }
    return -2;
}

extern "C" long fn_8012AC34(void* rec, long p2, long key, STR_Args* s, void* vp, float e) {
    void* t = fn_8012CD10(rec, K3D_material_WiiPaint::spstr_GetClassName());
    if (t == 0) {
        return -1;
    }
    long a = LOA_pt_KeySearchRealAddress__FUlUl(key, 0);
    if (a == 0) {
        return -2;
    }
    return fn_80229148(t, (char*)rec + 0x20, e, p2, (void*)a, s, vp) ? 0 : -3;
}

extern "C" long fn_8012ACE8(void* rec, long a, long b, long c) {
    void* t = fn_8012CD10(rec, K3D_material_WiiPaint::spstr_GetClassName());
    if (t == 0) {
        return -1;
    }
    return fn_80229214(t, (char*)rec + 0x20, a, b, c) ? 0 : -3;
}

extern "C" long fn_8012AD60(void* rec, long a, long b) {
    void* t = fn_8012CD10(rec, K3D_material_WiiPaint::spstr_GetClassName());
    if (t == 0) {
        return -1;
    }
    return fn_802292A4(t, (char*)rec + 0x20, a, b) ? 0 : -3;
}

extern "C" void fn_8012ADD0(void* rec) {
    void* t = fn_8012CD10(rec, K3D_material_WiiPaint::spstr_GetClassName());
    if (t != 0) {
        fn_8022931C(t, (char*)rec + 0x20);
    }
}

extern "C" long fn_8012AE18(void* rec, long a) {
    void* t = fn_8012CD10(rec, K3D_material_WiiPaint::spstr_GetClassName());
    if (t != 0) {
        return fn_802293A4(t, (char*)rec + 0x20, a);
    }
    return 1;
}

// The ps_* squared distance is hand-written asm in the original (register floats, no fixed f-registers). pv is declared
// first so that it takes the highest of the loop registers.
extern "C" long fn_8012AE70(void* rec, MTH_tt_Vector3* vp, float f) {
    register MTH_tt_Vector3* pv;
    char sp30[0x90];
    long arr[4];
    MTH_tt_Vector3 sp14;
    long sp10;
    long spC;
    unsigned long count;
    void* t = fn_8012CD10(rec, K3D_material_WiiPaint::spstr_GetClassName());
    long best_idx = -1;
    if (t != 0) {
        K3D_geometric* geo = ((MDF*)rec)->po_GetGeometric(-1);
        if (geo == 0) {
            return -1;
        }
        float best = f * f;
        sp10 = geo->u28;
        char* src = fn_8006D108(*(void**)((char*)rec + 0x18), 1, 1);
        if ((char*)sp30 != src) {
            memcpy(sp30, src, 0x90);
        }
        GOM_vgizmo* gom = (GOM_vgizmo*)geo->po_GetGOM(GOM_Type_9, 0);
        if (gom != 0) {
            gom->GetCurrentBuffer((K3D_VisualInstance*)((char*)rec + 0x20), (MTH_tt_TrMatrix*)sp30, (MTH_tt_Vector3**)&sp10, (MTH_tt_Vector3**)&spC, 0);
            if (sp10 == 0) {
                sp10 = geo->u28;
            }
        }
        fn_802294A8(t, (char*)rec + 0x20, &count, arr);
        unsigned long i;
        for (i = 0; i < count; i++) {
            fn_8012CEA0(rec, &sp14, arr[i], sp10, sp30);
            fn_80010CE0(&sp14, &sp14, vp);
            // dist^2 as the target computes it: ps_mul/ps_madd/ps_sum0 on (x,y) and z
            pv = &sp14;
            register float b, a, d;
            asm {
                psq_l a, 0(pv), 0, 0
                lfs b, 8(pv)
                ps_mul a, a, a
                ps_madd b, b, b, a
                ps_sum0 d, b, a, a
            }
            if (d <= best) {
                best = d;
                best_idx = i;
            }
        }
    }
    return best_idx;
}

extern "C" void fn_8012B014(STR_Hdr* h) {
    STR_Reg r1, r2, r3, r4, r5, r6, r7, r8, r9, r10;
    unsigned long key;
    memset(&r1, 0, 0xC);
    r1.fn = (void*)fn_8012B44C;
    key = h->u0A + 0x640000;
    r1.key = key;
    fn_80025B18(lbl_804B2904, key, &r1);
    memset(&r2, 0, 0xC);
    r2.fn = (void*)fn_8012B51C;
    key = h->u0A + 0x650000;
    r2.key = key;
    fn_80025B18(lbl_804B2904, key, &r2);
    memset(&r3, 0, 0xC);
    r3.fn = (void*)fn_8012B840;
    key = h->u0A + 0x660000;
    r3.key = key;
    fn_80025B18(lbl_804B2904, key, &r3);
    memset(&r4, 0, 0xC);
    r4.fn = (void*)fn_8012B96C;
    key = h->u0A + 0x670000;
    r4.key = key;
    fn_80025B18(lbl_804B2904, key, &r4);
    memset(&r5, 0, 0xC);
    r5.fn = (void*)fn_8012B364;
    key = h->u0A + 0x680000;
    r5.key = key;
    fn_80025B18(lbl_804B2904, key, &r5);
    memset(&r6, 0, 0xC);
    r6.fn = (void*)fn_8012BA64;
    key = h->u0A + 0x690000;
    r6.key = key;
    fn_80025B18(lbl_804B2904, key, &r6);
    memset(&r7, 0, 0xC);
    r7.fn = (void*)fn_8012B5F8;
    key = h->u0A + 0x6A0000;
    r7.key = key;
    fn_80025B18(lbl_804B2904, key, &r7);
    memset(&r8, 0, 0xC);
    r8.fn = (void*)fn_8012B6D4;
    key = h->u0A + 0x6B0000;
    r8.key = key;
    fn_80025B18(lbl_804B2904, key, &r8);
    memset(&r9, 0, 0xC);
    r9.fn = (void*)fn_8012BB48;
    key = h->u0A + 0x6C0000;
    r9.key = key;
    fn_80025B18(lbl_804B2904, key, &r9);
    memset(&r10, 0, 0xC);
    r10.fn = (void*)fn_8012BC58;
    key = h->u0A + 0x6D0000;
    r10.key = key;
    fn_80025B18(lbl_804B2904, key, &r10);
}

extern "C" long fn_8012B248(STR_Rec* r, long mode, long count) {
    unsigned long bytes;
    long n = count;
    if (mode != 0 && mode != 2 && mode != 3) {
        return 0;
    }
    r->mode = mode;
    if (count > 0x64) {
        n = 0x64;
    }
    if (mode == 0 || n == 0) {
        fn_800403C4(lbl_804A807C, r->k148);
        r->k148 = 0;
        fn_800403C4(lbl_804A807C, r->k14C);
        r->k14C = 0;
        r->count144 = 0;
    } else {
        bytes = n * 4;
        r->k148 = (unsigned long*)fn_800404E8(lbl_804A807C, r->k148, bytes);
        r->k14C = (unsigned long*)fn_800404E8(lbl_804A807C, r->k14C, bytes);
        long old = r->count144;
        if (n > old) {
            memset((char*)r->k148 + old * 4, 0, (n - old) * 4);
            old = r->count144;
            memset((char*)r->k14C + old * 4, 0, (n - old) * 4);
        }
        r->count144 = n;
    }
    return 1;
}

extern "C" char* fn_8012B364(char* pc) {
    void* rec;
    STR_TAKE_REC(rec, ctx);
    long count = fn_8007E2C0();
    fn_8007E434(fn_8012B248((STR_Rec*)rec, fn_8007E2C0(), count));
    return pc + 4;
}

extern "C" char* fn_8012B44C(char* pc) {
    void* rec;
    STR_TAKE_REC(rec, ctx);
    fn_8007F298(((STR_Rec*)rec)->f104);
    return pc + 4;
}

extern "C" char* fn_8012B51C(char* pc) {
    float f = fn_8007F238();
    void* rec;
    STR_TAKE_REC(rec, ctx);
    ((STR_Rec*)rec)->f104 = f;
    return pc + 4;
}

extern "C" char* fn_8012B5F8(char* pc) {
    float f = fn_8007F238();
    void* rec;
    STR_TAKE_REC(rec, ctx);
    ((STR_Rec*)rec)->f134 = f;
    return pc + 4;
}

extern "C" char* fn_8012B6D4(char* pc) {
    void* rec;
    STR_TAKE_REC(rec, ctx);
    fn_8007F298(((STR_Rec*)rec)->f134);
    return pc + 4;
}

extern "C" long fn_8012B7A4(STR_Rec* r, unsigned long key) {
    unsigned long m = r->mode;
    if (m != 2 && m != 3) {
        return -1;
    }
    unsigned long n = r->count144;
    for (unsigned long i = 0; i < n; i++) {
        unsigned long e = r->k148[i];
        if (e == key) {
            return i;
        }
    }
    for (unsigned long i = 0; i < n; i++) {
        if (r->k148[i] == 0) {
            r->k148[i] = key;
            return i;
        }
    }
    return -1;
}

extern "C" char* fn_8012B840(char* pc) {
    void* rec;
    STR_TAKE_REC(rec, ctx);
    fn_8007E434(fn_8012B7A4((STR_Rec*)rec, (unsigned long)fn_80090490()));
    return pc + 4;
}

extern "C" void fn_8012B91C(STR_Rec* r, unsigned long key) {
    unsigned long m = r->mode;
    if (m != 2 && m != 3) {
        return;
    }
    for (unsigned long i = 0; i < r->count144; i++) {
        unsigned long e = r->k148[i];
        if (e == key) {
            r->k148[i] = 0;
        }
    }
}

extern "C" char* fn_8012B96C(char* pc) {
    void* rec;
    STR_TAKE_REC(rec, ctx);
    fn_8012B91C((STR_Rec*)rec, (unsigned long)fn_80090490());
    return pc + 4;
}

extern "C" void fn_8012BA44(STR_Rec* r, long val, long mask) {
    r->flags108 &= ~(mask & 0x20000);
    r->flags108 |= val & 0x20000;
}

extern "C" char* fn_8012BA64(char* pc) {
    void* rec;
    STR_TAKE_REC(rec, ctx);
    long mask = fn_8007E2C0();
    fn_8012BA44((STR_Rec*)rec, fn_8007E2C0(), mask);
    return pc + 4;
}

extern "C" char* fn_8012BB48(char* pc) {
    void* rec;
    STR_TAKE_REC(rec, ctx);
    MTH_tt_Vector3 sp14;
    MTH_tt_Vector3 sp8;
    long sp = lbl_8054DE20;
    lbl_8054DE20 = sp - 0xC;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    char* p = lbl_8054DE1C[n];
    MTH_M_VecCopy(&sp14, (MTH_tt_Vector3*)p);
    fn_80103C44(rec, &sp8, &sp14, p, sp);
    fn_8007F080(&sp8);
    return pc + 4;
}

extern "C" char* fn_8012BC58(char* pc) {
    void* rec;
    STR_TAKE_REC(rec, ctx);
    MTH_tt_Vector3 sp8;
    long sp = lbl_8054DE20;
    lbl_8054DE20 = sp - 0xC;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    fn_80103978(rec, &sp8, lbl_8054DE1C[n], sp);
    fn_8007F080(&sp8);
    return pc + 4;
}

// The vector copy is the MTH_M_VecCopy block with its own register float: the macro hard-codes f0 and pushes the
// compiler floats of the function to f1.
extern "C" void fn_8012BD54(void* rec, MTH_tt_Vector3* a4, long a5, long a6, MTH_tt_Vector3* a7, float* a8, float* a9) {
    BD_S s;
    s.a5 = a5;
    s.a6 = a6;
    fn_8012A788(rec, a4, &s);
    {
        register MTH_tt_Vector3* d_ = a7;
        register const MTH_tt_Vector3* s_ = &s.v;
        register float t;
        asm { psq_l t, 0(s_), 0, 0; psq_st t, 0(d_), 0, 0; psq_l t, 8(s_), 1, 0; psq_st t, 8(d_), 1, 0 }
    }
    *a8 = s.f1;
    *a9 = s.f2;
}

// The STR_TAKE_REC macro written out: the context pointer is read from the global at each use (no cached ctx local),
// which keeps it in r9 before the seventh argument is moved.
extern "C" char* fn_8012BDC0(char* pc) {
    float* a9;
    float* a8;
    MTH_tt_Vector3* a7;
    long a6;
    long a5;
    MTH_tt_Vector3* a4;
    a9 = (float*)fn_800F4C74();
    a8 = (float*)fn_800F4C74();
    a7 = fn_8007E678();
    a6 = fn_8007E2C0();
    a5 = fn_8007E2C0();
    a4 = fn_8007E678();
    unsigned long v_ = ((CTX_*)lbl_8054DDF0)->cur;
    if (v_ & 1) {
        if (v_ & 0x10000) {
            UNI_* u_ = (UNI_*)lbl_8054DD84;
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(u_, u_->p0c + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));
        } else {
            ((CTX_*)lbl_8054DDF0)->cur = fn_80076DE4(lbl_8054DD84, ((CTX_*)lbl_8054DDF0)->p23804 + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));
        }
    }
    void* rec = (void*)((CTX_*)lbl_8054DDF0)->cur;
    ((CTX_*)lbl_8054DDF0)->cur = ((CTX_*)lbl_8054DDF0)->next;
    fn_8012BD54(rec, a4, a5, a6, a7, a8, a9);
    return pc + 4;
}
