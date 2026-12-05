// Render texture-stream / VM-native layer at 0x801AA9F4-0x801AB39C (packet D0028).
// Script natives pop their arguments (last first), call the _C-level helpers below, push the result, return pc + 4.
// TexState_ (lbl_8054DFC4) holds two texture-cache slots A and B: each has a pointer (+0x14 / +0x18), a
// K3D texture index (+0x1C / +0x20, -1 = not in the K3D table, then the pointer comes from the heap lbl_804A807C),
// and the w/h of the last request (+0x8 / +0xC).
#include "LyN/lyn.h"

struct RND_Stream { char* base; char* cur; unsigned long size; };
struct RND_Ref_ { void* p0; char pad4[4]; unsigned long f8; };
struct RND_Obj_ {
    void** vt;                    // 0x00
    char pad04[4];
    unsigned short count;         // 0x08
    short type;                   // 0x0A (0x3D on construction)
    char pad0c[0xc];
    unsigned long size;           // 0x18 (data word passed to fn_801AB2FC)
    char pad1c[4];
    char sub20[0x80];             // 0x20 (sub-object, float setters fn_802A2B44 / fn_802A2B78)
    unsigned long a0;             // 0xA0
    char pad_a4[8];
    unsigned long ac;             // 0xAC
    unsigned long b0;             // 0xB0
    unsigned long b4;             // 0xB4
};
struct TexState_ {
    char pad0[8];
    unsigned long w;              // 0x08
    unsigned long h;              // 0x0C
    char pad10[4];
    void* pA;                     // 0x14
    void* pB;                     // 0x18
    long idxA;                    // 0x1C
    long idxB;                    // 0x20
};
typedef void (*RND_VFn)(void*, long);

extern void* lbl_8054DD80;            // resource loader global
extern void* lbl_8054DD84;            // universe
extern void* lbl_8054DDE8;            // table used by fn_80271490 (key lookup)
extern void* lbl_8054E178;            // K3D root (texture manager at +0x1AFA8)
extern TexState_* lbl_8054DFC4;       // texture-cache state
extern char lbl_804A807C[0x480];      // heap manager
extern void* lbl_8044EA60[4];         // vtable of the 0x... byte object

extern "C" long fn_8007E2C0();                                         // pop long
extern "C" void fn_8007E434(long v);                                   // push long
extern "C" void* fn_800F00CC();                                        // pop object
extern "C" void* fn_801A8848();
extern "C" long fn_801AA92C(void* o, long v);
extern "C" long fn_801AA2C8(void* p, long a, long b, long c, long d);
extern "C" void* fn_80271490(void* table, long key);
extern "C" long fn_80287638(void* mgr, long z, unsigned long w, unsigned long h, long fmt);
extern "C" void fn_8028797C(void* mgr, long idx);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long flags);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8033C880();
extern "C" unsigned long* fn_802CC540(long);
extern "C" void DCInvalidateRange(void* p, unsigned long n);
extern "C" long fn_8003101C(void* loader, RND_Stream* a, long* out, long x, long y, long z);
extern "C" long fn_801216E8(void* o, long h, void* cur);
extern "C" void fn_801217E8(void* o, void* cur);
extern "C" unsigned long fn_8002CCDC(long* h, long n, long f, long g);
extern "C" float fn_8002CE54(long* h, long n, long f);
extern "C" void fn_802A2B44(void* p, float v);
extern "C" void fn_802A2B78(void* p, float v);
extern "C" void fn_802A2720(void* p, long v);
extern "C" void fn_80120F20(void* o);
extern "C" void fn_802A26F0(void* o);
extern "C" void fn_80137B4C(void* universe, void* loader, void* p, long a, long b);
extern "C" void fn_800312A4(void* a, void* b, void* fn, long c, long d);

extern "C" char* fn_801AA9F4(char* pc) {
    long v = fn_8007E2C0();
    fn_8007E434(fn_801AA92C(fn_801A8848(), v));
    return pc + 4;
}

extern "C" long fn_801AAA38(RND_Ref_* r, long v) {
    if (r == 0 || r->f8 == 0 || r->p0 == 0) return 4;
    return fn_801AA2C8(r->p0, 0, v, 0, 1);
}

extern "C" char* fn_801AAA78(char* pc) {
    long v = fn_8007E2C0();
    long r = fn_801AAA38((RND_Ref_*)fn_800F00CC(), v);
    fn_8007E434(r);
    return pc + 4;
}

// NONMATCHING: 96.4% symbol split only: code identical; the dead trailing blr of this tail-calling function
// (present in every tail-calling function, e.g. fn_801AAA38 size 0x40) was split off as "fn_801AAB2C".
extern "C" long fn_801AAABC(RND_Ref_* a, RND_Ref_* b, long c) {
    if (a == 0 || a->f8 == 0 || a->p0 == 0) return 4;
    if (b != 0 && (b->f8 == 0 || b->p0 == 0)) return 4;
    return fn_801AA2C8(a->p0, b != 0 ? (long)b->p0 : 0, c, 0, 1);
}

// Not a real function: the dead blr ending fn_801AAABC (symbols.txt split; no references). Delete once
// fn_801AAABC is given size 0x74 in config/RD2E41/symbols.txt.
extern "C" void fn_801AAB2C() {}

extern "C" char* fn_801AAB30(char* pc) {
    long c = fn_8007E2C0();
    RND_Ref_* b = (RND_Ref_*)fn_800F00CC();
    RND_Ref_* a = (RND_Ref_*)fn_800F00CC();
    fn_8007E434(fn_801AAABC(a, b, c));
    return pc + 4;
}

// NONMATCHING: 93.8% symbol split only: code identical; the dead trailing blr was split off as "fn_801AABC0".
extern "C" long fn_801AAB80(RND_Ref_* a, RND_Ref_* b, long c) {
    if (a == 0 || a->p0 == 0) return 5;
    return fn_801AA2C8((char*)a + 4, b != 0 ? (long)((char*)b + 4) : 0, c, 0, 1);
}

// Not a real function: the dead blr ending fn_801AAB80 (symbols.txt split; no references). Delete once
// fn_801AAB80 is given size 0x44 in config/RD2E41/symbols.txt.
extern "C" void fn_801AABC0() {}

extern "C" char* fn_801AABC4(char* pc) {
    long c = fn_8007E2C0();
    long b = fn_8007E2C0();
    long a = fn_8007E2C0();
    fn_8007E434(fn_801AAB80((RND_Ref_*)a, (RND_Ref_*)b, c));
    return pc + 4;
}

extern "C" long fn_801AAC14(long key, long val) {
    void* e = fn_80271490(lbl_8054DDE8, key);
    long r;
    if (e != 0) r = fn_801AA2C8((char*)e + 0x10, 0, val, 0, 1);
    else r = 6;
    return r;
}

extern "C" char* fn_801AAC74(char* pc) {
    long val = fn_8007E2C0();
    long key = fn_8007E2C0();
    fn_8007E434(fn_801AAC14(key, val));
    return pc + 4;
}

// NONMATCHING: 98% two extra instructions in the K3D index compare (logic verified)
extern "C" long fn_801AACB8(long w, long h) {
    unsigned long bytes = (unsigned long)(w * h) << 2;
    if (bytes > 0x168000) return 3;
    lbl_8054DFC4->w = w;
    lbl_8054DFC4->h = h;
    if (lbl_8054DFC4->pA == 0) {
        lbl_8054DFC4->idxA = fn_80287638(*(void**)((char*)lbl_8054E178 + 0x1AFA8), 0, (unsigned short)w, (unsigned short)h, 6);
        if (lbl_8054DFC4->idxA + 0x10000 != 0xffff) {
            lbl_8054DFC4->pA = *(void**)((char*)*(void**)((char*)lbl_8054E178 + 0x1AFA8) + lbl_8054DFC4->idxA * 0x28 + 0x34);
            DCInvalidateRange(lbl_8054DFC4->pA, bytes);
        } else {
            void* hp = fn_80007368(lbl_804A807C);
            lbl_8054DFC4->pA = fn_800401B0(lbl_804A807C, bytes, 0x20, *(unsigned long*)((char*)hp + 0x24));
        }
    }
    if (lbl_8054DFC4->pB == 0) {
        lbl_8054DFC4->idxB = fn_80287638(*(void**)((char*)lbl_8054E178 + 0x1AFA8), 0, (unsigned short)w, (unsigned short)h, 6);
        if (lbl_8054DFC4->idxB + 0x10000 != 0xffff) {
            lbl_8054DFC4->pB = *(void**)((char*)*(void**)((char*)lbl_8054E178 + 0x1AFA8) + lbl_8054DFC4->idxB * 0x28 + 0x34);
            DCInvalidateRange(lbl_8054DFC4->pB, bytes);
        } else {
            void* hp = fn_80007368(lbl_804A807C);
            lbl_8054DFC4->pB = fn_800401B0(lbl_804A807C, bytes, 0x20, *(unsigned long*)((char*)hp + 0x24));
        }
    }
    fn_8033C880();
    return 0;
}

extern "C" char* fn_801AAE64(char* pc) {
    long h = fn_8007E2C0();
    long w = fn_8007E2C0();
    fn_8007E434(fn_801AACB8(w, h));
    return pc + 4;
}

// NONMATCHING: 97% register choice of the index compare (logic verified)
extern "C" void fn_801AAEA8() {
    if (lbl_8054DFC4->pA != 0) {
        if (lbl_8054DFC4->idxA + 0x10000 != 0xffff) {
            DCInvalidateRange(lbl_8054DFC4->pA, (lbl_8054DFC4->w * lbl_8054DFC4->h) << 2);
            fn_8028797C(*(void**)((char*)lbl_8054E178 + 0x1AFA8), lbl_8054DFC4->idxA);
            lbl_8054DFC4->idxA = -1;
        } else {
            fn_800403C4(lbl_804A807C, lbl_8054DFC4->pA);
        }
        lbl_8054DFC4->pA = 0;
    }
    if (lbl_8054DFC4->pB != 0) {
        if (lbl_8054DFC4->idxB + 0x10000 != 0xffff) {
            DCInvalidateRange(lbl_8054DFC4->pB, (lbl_8054DFC4->w * lbl_8054DFC4->h) << 2);
            fn_8028797C(*(void**)((char*)lbl_8054E178 + 0x1AFA8), lbl_8054DFC4->idxB);
            lbl_8054DFC4->idxB = -1;
        } else {
            fn_800403C4(lbl_804A807C, lbl_8054DFC4->pB);
        }
        lbl_8054DFC4->pB = 0;
    }
    lbl_8054DFC4->w = 0;
    lbl_8054DFC4->h = 0;
}

extern "C" char* fn_801AAFC8(char* pc) {
    fn_801AAEA8();
    return pc + 4;
}

extern "C" long fn_801AAFF8() {
    TexState_* st = lbl_8054DFC4;
    long r = 0;
    if (st->pA != 0 && st->pB != 0) r = 1;
    return r;
}

extern "C" char* fn_801AB020(char* pc) {
    fn_8007E434(fn_801AAFF8());
    return pc + 4;
}

extern "C" void* fn_801AB2FC(unsigned long size, void* existing);
extern "C" void* fn_801AB2A0(RND_Obj_* o);

// NONMATCHING: 98% stack-slot order of the handle/tmp locals and vtable register (logic verified)
extern "C" void* fn_801AB054(RND_Stream* self) {
    long h;
    long tmp;
    h = fn_8003101C(lbl_8054DD80, self, &tmp, 0, 0, -1);
    if (h == 0) return 0;
    RND_Obj_* o = (RND_Obj_*)fn_801AB2FC(self->size, 0);
    h = fn_801216E8(o, h, self->cur);
    if (h == 0) {
        if (o != 0) {
            RND_VFn* vt = (RND_VFn*)*(void**)o;
            vt[2](o, 1);
        }
        return 0;
    }
    o->a0 = fn_8002CCDC(&h, 2, 0, 0);
    fn_802A2B44(o->sub20, fn_8002CE54(&h, 2, 0));
    fn_802A2B78(o->sub20, fn_8002CE54(&h, 2, 0));
    o->ac = fn_8002CCDC(&h, 2, 0, 0);
    if (o->count >= 1) {
        o->b0 = fn_8002CCDC(&h, 2, 0, 0);
        o->b4 = fn_8002CCDC(&h, 2, 0, 0);
    }
    fn_801217E8(o, self->cur);
    return o;
}

extern "C" void* fn_801AB1A8(RND_Obj_* o, long flag) {
    if (o != 0) {
        fn_802A2720(o->sub20, -1);
        if ((short)flag > 0) fn_800403C4(lbl_804A807C, o);
    }
    return o;
}

extern "C" void fn_801AB208(RND_Obj_* o) {
    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, &o->b0, 0, 0);
    fn_80137B4C(lbl_8054DD84, lbl_8054DD80, &o->b4, 0, 0);
}

extern "C" long fn_801AB260(long unused, long y, void* p, void* q) {
    fn_800312A4(p, q, (void*)fn_801AB054, y, 0);
    return 1;
}

extern "C" void* fn_801AB2A0(RND_Obj_* o) {
    fn_80120F20(o);
    *(void**)o = (void*)lbl_8044EA60;
    fn_802A26F0(o->sub20);
    o->type = 0x3d;
    o->ac = 0;
    o->b0 = 0;
    o->b4 = 0;
    return o;
}

// NONMATCHING: 97% register and branch layout of the table lookup (logic verified); alloc failure stores to a null pointer, as the asm does
extern "C" void* fn_801AB2FC(unsigned long size, void* existing) {
    RND_Obj_* obj = (RND_Obj_*)existing;
    if (existing == 0) {
        unsigned long* tab = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long k = tab != 0 ? *(unsigned long*)((char*)tab + (*(unsigned long*)(heap + 0x388) << 2)) : 0;
        void* user = *(void**)(heap + k * 0x2c + 0x3c);
        obj = (RND_Obj_*)fn_800400DC(heap, 0xb8, user);
        if (obj != 0) obj = (RND_Obj_*)fn_801AB2A0(obj);
    }
    obj->size = size;
    return obj;
}

extern "C" void* fn_801AB390(long unused, unsigned long size, void* existing) {
    return fn_801AB2FC(size, existing);
}
