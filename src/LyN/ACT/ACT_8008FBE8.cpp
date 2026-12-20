// ACT script natives 0x8008FBE8-0x80090FEC (packet D0447): the "next ACT" handle queue at
// lbl_8054DDF0+0x2380C (+0x23810 = next head), the ACT loop / kit / morph / slot-list natives and the
// VM pop helpers of the ACT script API.
//   queue word: bit 0 = unresolved handle (index << 17 | generation << 1), bit 16 = pool selector,
//               otherwise a plain ACT pointer. Resolved through fn_80076DE4 (ViD singleton).
//   ACT: +0x20 owner table (512 pointers), +0x30 first slot, +0xE4 MorphContext*.
//   MorphContext: +0x4 flag, +0x10 / +0x41C counts, +0x14/+0x420 ids, +0x214/+0x620 values.
#include "LyN/lyn.h"                        // MTH_tt_Vector3

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define U16(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U8(p, o)  (*(unsigned char*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))
#define FLT(p, o) (*(float*)((char*)(p) + (o)))

extern char* lbl_8054DD84;                  // ViD singleton
extern char* lbl_8054DDF0;                  // VM universe: queue at +0x2380C, next head at +0x23810
extern char** lbl_8054DE1C;                 // VM pointer stack
extern unsigned long lbl_8054DE20;          // VM stack byte offset
extern unsigned long lbl_8054DE24;          // VM stack count
extern float lbl_8054F060;                  // 0.0f

extern "C" long fn_8007E2C0();              // pop long
extern "C" float fn_8007F238();             // pop float
extern "C" void fn_8007E434(long v);        // push long
extern "C" void fn_8007F298(float f);       // push float
extern "C" void fn_8007F080(MTH_tt_Vector3* v);   // push vector
// ViD::po_ModifierGetByType(TOOarray*, unsigned short type, unsigned long index) in R4.
extern "C" unsigned long fn_80076DE4(void* vid, void* table, unsigned short type, unsigned long index);
extern "C" void fn_80083A08(char* self, unsigned long id, unsigned char v);
extern "C" void fn_80083A1C(char* self, unsigned long id, float f);
extern "C" void fn_80088B44(char* out, char* obj, unsigned long idx);
extern "C" void fn_8008929C(char* self);
extern "C" void fn_8008738C(char* a, char* b, long c);
extern "C" void fn_8008FCE0(char* self, unsigned long owner, unsigned long entry, char* out);
extern "C" void fn_80090AF4(char* self);
extern "C" void fn_80090174(char* self, unsigned long owner, unsigned long entry, OBJ* obj, long flag);
extern "C" OBJ* fn_80090490();
extern "C" long fn_800904BC(char* self, long id);
extern "C" float fn_80090CD0(char* self, unsigned long id);
extern "C" float fn_80090DF0(char* self, unsigned long id);
extern "C" void SetBlend__12MorphContextFUlUl(char* ctx, unsigned long a, unsigned long b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
long ACT_LoopItemGet_C(ACT* self, long idx);

struct ACT {
    void FlashMorph();
};

struct MorphContext {
    void b_AddExpression(unsigned long a, unsigned long b, float f);
};

struct MTH_tt_TrMatrix {
    char pad[0x90];
};

struct OBJ {
    char* pt_GetMatrixInit();
    void SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
};

void MTH_TrMatrixMul(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* m, const MTH_tt_Matrix44* r);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
void MTH_Matrix44MakeRotUsingZ(MTH_tt_Matrix44* m, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Matrix33MulTr(MTH_tt_Matrix44* d, const MTH_tt_Matrix44* a, const MTH_tt_Vector3* b, const MTH_tt_Matrix44* c);
extern "C" unsigned short fn_800F9960(void* a, void* b);
extern "C" void fn_80085184(void* m);
extern "C" void fn_80085FBC(void* m, const MTH_tt_Vector3* v);
extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" void fn_80088C54(char* out, char* obj, unsigned long idx);
extern "C" void fn_8008FF80(char* list, char* a, char* b, char* out);

// Slot record list (ACT +0x30 slot -> header; also the owner-list entries): {data, count}, records of 0x20 bytes.
struct ACT_Rec { char pad0[8]; unsigned short w08; char pad1[2]; unsigned char type; char pad2; unsigned char id; char pad3[0x11]; };
struct ACT_RecList { ACT_Rec* data; unsigned long count; };
// MorphContext (ACT +0xE4) value tables: two (count, 128 ids, 128 float values) groups at +0x10 and +0x41C.
// The count is read through a volatile member: the target re-reads it every pass (no ctr loop).
struct MorphTab1 { char pad0[0x10]; volatile unsigned long n; unsigned long ids[128]; float vals[128]; };
struct MorphTab2 { char pad0[0x41C]; volatile unsigned long n; unsigned long ids[128]; float vals[128]; };
// Take the head of the queue (lbl_8054DDF0+0x2380C): a head with bit 0 set is a packed handle
// (type = bits 17..31, index = bits 1..15) resolved by fn_80076DE4 in the ViD pool (bit 16 set, ViD+0xC +0x18)
// or in the ACT pool (lbl_8054DDF0+0x23804, +0x2C) and written back; then cur = head, head = next (+0x23810).
// The context+0x20000 local and the (unsigned short) index cast reproduce the prologue byte for byte.
#define ACT_TAKE_NEXT(CUR)     {         char* s_ = (char*)lbl_8054DDF0 + 0x20000;         unsigned long v_ = *(unsigned long*)(s_ + 0x380c);         if (v_ & 1) {             if (v_ & 0x10000) {                 *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xc) + 0x18, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));             } else {                 *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2c, (v_ & 0xffff0000) >> 17, (unsigned short)((v_ & 0xffff) >> 1));             }         }         CUR = *(char**)((char*)lbl_8054DDF0 + 0x2380c);         *(char**)((char*)lbl_8054DDF0 + 0x2380c) = *(char**)((char*)lbl_8054DDF0 + 0x23810);     }

// ---- 0x8008FBE8: script native: pop a byte, set it on the ACT's id-0 entry, with 0.0f
extern "C" char* fn_8008FBE8(char* pc) {
    char* cur;
    ACT_TAKE_NEXT(cur);
    long v = fn_8007E2C0();
    fn_80083A08(cur, 0, (unsigned char)v);
    fn_80083A1C(cur, 0, lbl_8054F060);
    return pc + 4;
}

// ---- 0x8008FD78: script native: two pops (entry, owner), push the vector from fn_8008FCE0
extern "C" char* fn_8008FD78(char* pc) {
    MTH_tt_Vector3 v;
    char* cur;
    ACT_TAKE_NEXT(cur);
    unsigned long entry = fn_8007E2C0();
    unsigned long owner = fn_8007E2C0();
    fn_8008FCE0(cur, owner, entry, (char*)&v);
    fn_8007F080(&v);
    return pc + 4;
}

// ---- 0x8008FCE0: zero the vector, look up owner ACT -> list entry -> record with (+0xE == 1, +0xC == 2)
// and hand that record to fn_80088B44 (tail call). Defined after its caller fn_8008FD78 (out of address order).
// (locals declared in the target's register order: off, rec, n, hdr, i, found)
extern "C" void fn_8008FCE0(char* self, unsigned long owner, unsigned long entry, char* out) {
    unsigned long off;
    char* rec;
    unsigned long n;
    char* hdr;
    unsigned long i;
    unsigned long found;
    register float z = lbl_8054F060;
    register char* o = out;
    ((float*)o)[2] = z;
    asm { ps_merge00 z, z, z
          psq_st z, 0(o), 0, 0 }
    hdr = (char*)U32(((char**)PTR(self, 0x20))[owner], 0x14 * entry);
    if (hdr == 0) return;
    n = U32(hdr, 4);
    found = 0;
    rec = 0;
    i = 0;
    off = 0;
    while (i < n && found == 0) {
        rec = PTR(hdr, 0) + off;
        if (U8(rec, 0xE) == 1 && U8(rec, 0xC) == 2) found = 1;
        i++;
        off += 0x20;
    }
    if (found == 0) return;
    fn_80088B44(out, rec, 0);
}

// ---- 0x8008FEA4: script native: push the loop item of the ACT (or -1)
extern "C" char* fn_8008FEA4(char* pc) {
    char* cur;
    ACT_TAKE_NEXT(cur);
    long idx = fn_8007E2C0();
    fn_8007E434(ACT_LoopItemGet_C((ACT*)cur, idx));
    return pc + 4;
}

// ---- 0x8008FE68: loop item of an ACT: owner table entry idx, its +0x141 byte, 0xFF = none.
// Defined after its caller fn_8008FEA4 (out of address order) so that it is not inlined into it.
long ACT_LoopItemGet_C(ACT* self, long idx) {
    char** tab = (char**)PTR(self, 0x20);
    unsigned char t = U8(tab[(unsigned short)idx], 0x141);
    unsigned char r = (t != 0xFF) ? t : 0xFF;
    return (r == 0xFF) ? -1 : r;
}

// ---- 0x8008FF80: transform of a node from its owner list: records with +0xE == fn_800F9960(a, b) and
// +0xC == 2 (rotation source via fn_80088B44 / fn_80088C54 or the object matrix at +0x40 / +0x80), then the
// parent (b->+8) is handled recursively; out receives parent * local. Recursive, so not inlined.
// The 64-byte matrix copy from the object is a psq pair sequence (ACT_M_Mat44Copy40).
// (record list walked as an array of 0x20-byte ACT_Rec)
#define ACT_M_Mat44Copy40(d, s) { register char* _d = (char*)(d); register const char* _s = (const char*)(s); asm { psq_l f1, 0x40(_s), 0, 0; psq_l f0, 0x48(_s), 0, 0; psq_st f0, 0x8(_d), 0, 0; psq_st f1, 0x0(_d), 0, 0; psq_l f1, 0x50(_s), 0, 0; psq_l f0, 0x58(_s), 0, 0; psq_st f0, 0x18(_d), 0, 0; psq_st f1, 0x10(_d), 0, 0; psq_l f1, 0x60(_s), 0, 0; psq_l f0, 0x68(_s), 0, 0; psq_st f0, 0x28(_d), 0, 0; psq_st f1, 0x20(_d), 0, 0; psq_l f1, 0x70(_s), 0, 0; psq_l f0, 0x78(_s), 0, 0; psq_st f0, 0x38(_d), 0, 0; psq_st f1, 0x30(_d), 0, 0 } }

extern "C" void fn_8008FF80(char* list, char* a, char* b, char* out) {
    MTH_tt_Vector3 sp8;
    MTH_tt_Matrix44 sp18;
    MTH_tt_TrMatrix spE8;
    MTH_tt_TrMatrix sp58;
    char* m;
    unsigned short idx;
    if (PTR(a, 0x18) != b) {
        idx = fn_800F9960(a, b);
        ACT_RecList* L = (ACT_RecList*)list;
        ACT_Rec* rec2 = 0;
        ACT_Rec* rec3 = 0;
        {
            ACT_Rec* rec;
            unsigned long found = 0;
            unsigned long i;
            for (i = 0; i < L->count && found == 0; i++) {
                rec = &L->data[i];
                if (rec->id == idx) {
                    if (rec->type == 2) rec2 = rec;
                    if (rec->type == 3) rec3 = rec;
                    if (rec2 != 0 && rec3 != 0) found = 1;
                }
            }
        }
        if (rec2 != 0 && rec2->w08 != 0) {
            fn_80088B44((char*)&sp8, (char*)rec2, 0);
        } else {
            m = (char*)((OBJ*)b)->pt_GetMatrixInit();
            MTH_M_VecCopy(&sp8, (MTH_tt_Vector3*)(m + 0x80));
        }
        if (rec3 != 0 && rec3->w08 != 0) {
            fn_80088C54((char*)&sp18, (char*)rec3, 0);
        } else {
            m = (char*)((OBJ*)b)->pt_GetMatrixInit();
            ACT_M_Mat44Copy40(&sp18, m);
        }
        fn_80085184(&spE8);
        MTH_TrMatrixSetRotation(&spE8, &sp18);
        fn_80085FBC(&spE8, &sp8);
        MTH_TrMatrixMul(&sp58, (MTH_tt_TrMatrix*)out, &spE8);
        if (out != (char*)&sp58) memcpy(out, &sp58, 0x90);
        {
            char* nb = PTR(b, 8);
            fn_8008FF80(list, a, nb ? PTR(nb, 4) : 0, out);
        }
    }
}


// ---- 0x80090394: script native: four pops (OBJ, two longs, one long), calls fn_80090174
// (defined after this function, out of address order).
extern "C" char* fn_80090394(char* pc) {
    char* cur;
    ACT_TAKE_NEXT(cur);
    long b;
    OBJ* o;
    long a;
    long c;
    a = fn_8007E2C0();
    o = fn_80090490();
    b = fn_8007E2C0();
    c = fn_8007E2C0();
    fn_80090174(cur, c, b, o, a);
    return pc + 4;
}

// ---- 0x80090174: rebuild the owner-relative transform (fn_8008FF80) and set it on the ACT's object (+0x18)
// and on the part (r28 from the part's +0x50 when +0x4C > 1). flag != 0 also builds the pivot translation
// with a 3x3 * vector block (asm, verbatim). Defined after its caller fn_80090394 (out of address order).
// The Matrix44 / vector arguments of Matrix33MulTr and MakeRotUsingZ are members of the three TrMatrix locals (+0x40, +0x50, +0x70).
// The ps block is the original's inline asm (translation = W - V * M); its register variables are declared in the target's
// register order and assigned in its instruction order.
inline MTH_tt_Vector3* ACT_ObjPos(char* o) { return (MTH_tt_Vector3*)(fn_8006D108(o, 1, 1) + 0x80); }
extern "C" void fn_80090174(char* self, unsigned long owner, unsigned long entry, OBJ* obj, long flag) {
    MTH_tt_TrMatrix sp298;
    MTH_tt_TrMatrix sp208;
    MTH_tt_TrMatrix sp178;
    MTH_tt_TrMatrix spE8;
    MTH_tt_TrMatrix sp58;
    MTH_tt_Matrix44 sp18;
    MTH_tt_Vector3 sp8;
    char* r28;
    char* X;
    unsigned long off;
    char* p;
    if (PTR(self, 0x28) == 0) return;
    X = ((char**)PTR(self, 0x20))[owner];
    off = 0x14 * entry;
    if (U32(X, off) == 0) return;
    p = fn_8006D108(obj, 1, 1);
    if ((char*)&sp298 != p) memcpy(&sp298, p, 0x90);
    if (U16(PTR(self, 0x28), 0x4C) <= 1) r28 = 0;
    else r28 = (char*)U32(PTR(PTR(self, 0x28), 0x50), 4);
    p = fn_8006D108(r28, 1, 1);
    if ((char*)&sp178 != p) memcpy(&sp178, p, 0x90);
    fn_80085184(&spE8);
    fn_8008FF80((char*)U32(X, off), PTR(self, 0x28), (char*)obj, (char*)&spE8);
    MTH_TrMatrixInvert(&sp58, &spE8);
    fn_80085184(&sp208);
    if (flag != 0) {
        MTH_Matrix33MulTr((MTH_tt_Matrix44*)((char*)&sp208 + 0x40), (MTH_tt_Matrix44*)((char*)&sp58 + 0x40), (MTH_tt_Vector3*)((char*)&sp58 + 0x70), (MTH_tt_Matrix44*)((char*)&sp298 + 0x40));
        p = fn_8006D108(PTR(self, 0x18), 1, 0);
        MTH_Matrix44MakeRotUsingZ(&sp18, (MTH_tt_Vector3*)(p + 0x60), (MTH_tt_Vector3*)((char*)&sp208 + 0x50));
        MTH_TrMatrixSetRotation(&sp208, &sp18);
        fn_80085FBC(&sp208, ACT_ObjPos(PTR(self, 0x18)));
        {
            register char* pO8;
            register char* pM;
            register char* pV;
            register char* pW;
            register char* pO288;
            pV = (char*)&spE8 + 0x80;
            pM = (char*)&sp208;
            pW = (char*)&sp298 + 0x80;
            pO8 = (char*)&sp8;
            pO288 = (char*)&sp208 + 0x80;
            asm {
                psq_l f0, 0(pV), 0, 0
                psq_l f2, 0(pM), 0, 0
                psq_l f1, 8(pV), 1, 0
                ps_muls0 f3, f2, f0
                psq_l f2, 0x10(pM), 0, 0
                psq_l f5, 0x18(pM), 1, 0
                psq_l f7, 0(pW), 0, 0
                ps_madds1 f4, f2, f0, f3
                psq_l f2, 0x20(pM), 0, 0
                psq_l f6, 8(pW), 1, 0
                ps_madds0 f3, f2, f1, f4
                psq_l f4, 8(pM), 1, 0
                ps_merge00 f2, f4, f5
                psq_l f5, 0x28(pM), 1, 0
                ps_sub f7, f7, f3
                psq_st f3, 0(pO8), 0, 0
                ps_mul f4, f0, f2
                psq_st f7, 0(pO288), 0, 0
                ps_mul f2, f1, f5
                ps_sum0 f0, f4, f5, f4
                ps_add f0, f2, f0
                psq_st f0, 8(pO8), 1, 0
                ps_sub f0, f6, f0
                psq_st f0, 8(pO288), 1, 0
            }
        }
    } else {
        MTH_TrMatrixMul(&sp208, &sp58, &sp298);
    }
    ((OBJ*)PTR(self, 0x18))->SetMatrix(&sp208, 1, 1);
    ((OBJ*)r28)->SetMatrix(&sp178, 1, 1);
}

// ---- 0x80090490: pop an OBJ* from the VM pointer stack (decrements the byte offset and the count)
extern "C" OBJ* fn_80090490() {
    unsigned long t;
    lbl_8054DE20 -= 4;
    t = lbl_8054DE24 - 1;
    lbl_8054DE24 = t;
    return *(OBJ**)lbl_8054DE1C[t];
}

// ---- 0x8009051C: script native: pop, test the owner list (fn_800904BC), push the flag
extern "C" char* fn_8009051C(char* pc) {
    char* cur;
    ACT_TAKE_NEXT(cur);
    long r = fn_800904BC(cur, fn_8007E2C0());
    fn_8007E434(r);
    return pc + 4;
}

// ---- 0x800904BC: does the ACT's first slot list hold a record with id (+0xE) == arg?
// Slot object at +0x30, its header at +0 (data pointer +0, count +4), records of 0x20 bytes.
// Defined after its caller fn_8009051C (out of address order).
// (record list indexed as an array of 0x20-byte records)
extern "C" long fn_800904BC(char* self, long id) {
    ACT_RecList* H;
    unsigned long i;
    H = *(ACT_RecList**)PTR(self, 0x30);
    if (H == 0) return 0;
    for (i = 0; i < H->count && (unsigned char)id != H->data[i].id; i++) {
    }
    return i < H->count;
}

// ---- 0x800905F8: script native: fn_8008929C on the ACT
extern "C" char* fn_800905F8(char* pc) {
    char* cur;
    ACT_TAKE_NEXT(cur);
    fn_8008929C(cur);
    return pc + 4;
}

// ---- 0x800906C4: script native: FlashMorph on the ACT
extern "C" char* fn_800906C4(char* pc) {
    char* cur;
    ACT_TAKE_NEXT(cur);
    ((ACT*)cur)->FlashMorph();
    return pc + 4;
}

// ---- 0x80090790: script native: fn_8008929C, then FlashMorph
extern "C" char* fn_80090790(char* pc) {
    char* cur;
    ACT_TAKE_NEXT(cur);
    fn_8008929C(cur);
    ((ACT*)cur)->FlashMorph();
    return pc + 4;
}

// ---- 0x80090868: ACT kit merge: tail call with the second ACT's +0x20 table
void ACT_KitMerge_C(ACT* a, ACT* b, long c) {
    fn_8008738C((char*)a, PTR(b, 0x20), c);
}

// ---- 0x80090870: script native: pop a long and a handle (resolved like the queue), merge into the ACT
extern "C" char* fn_80090870(char* pc) {
    char* cur;
    ACT_TAKE_NEXT(cur);
    char* obj;
    unsigned long raw;
    long k = fn_8007E2C0();
    lbl_8054DE20 -= 4;
    raw = lbl_8054DE24 - 1;
    lbl_8054DE24 = raw;
    raw = *(unsigned long*)lbl_8054DE1C[raw];
    obj = (char*)raw;
    if (raw & 1) {
        if (raw & 0x10000) {
            obj = (char*)fn_80076DE4(lbl_8054DD84, PTR(lbl_8054DD84, 0xC) + 0x18, (raw & 0xFFFF0000) >> 17, (unsigned short)((raw & 0xFFFF) >> 1));
        } else {
            obj = (char*)fn_80076DE4(lbl_8054DD84, PTR(lbl_8054DDF0, 0x23804) + 0x2C, (raw & 0xFFFF0000) >> 17, (unsigned short)((raw & 0xFFFF) >> 1));
        }
    }
    fn_8008738C(cur, PTR(obj, 0x20), k);
    return pc + 4;
}

// ---- 0x800909EC: script native: two u16 pops, pool lookup on the popped OBJ, merge
extern "C" char* fn_800909EC(char* pc) {
    char* cur;
    ACT_TAKE_NEXT(cur);
    long b;
    long a;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    char* p = (char*)fn_80076DE4(lbl_8054DD84, (char*)fn_80090490() + 0x2C, 0xF, b);
    fn_8008738C(cur, PTR(p, 0x20), a);
    return pc + 4;
}

// ---- 0x80090B14: script native: AF4 on the ACT
extern "C" char* fn_80090B14(char* pc) {
    char* cur;
    ACT_TAKE_NEXT(cur);
    fn_80090AF4(cur);
    return pc + 4;
}

// ---- 0x80090AF4: clear the morph context's +0x41C, set its flag, SetBlend(1, 0)
// Defined after its caller fn_80090B14 (out of address order).
extern "C" void fn_80090AF4(char* self) {
    char* ctx = PTR(self, 0xE4);
    U32(ctx, 0x41C) = 0;
    U32(ctx, 4) = 1;
    SetBlend__12MorphContextFUlUl(ctx, 1, 0);
}

// ---- 0x80090BE0: script native: pop a float, pop a long, MorphContext::b_AddExpression(1, long, float)
extern "C" char* fn_80090BE0(char* pc) {
    char* cur;
    ACT_TAKE_NEXT(cur);
    float f = fn_8007F238();
    unsigned long id = fn_8007E2C0();
    ((MorphContext*)PTR(cur, 0xE4))->b_AddExpression(1, id, f);
    return pc + 4;
}

// ---- 0x80090CD0: morph context value lookup: value for id, or 0.0f
// Defined after its caller fn_80090D14 (out of address order).
// (count read through a volatile member: the target re-reads it each pass)
extern "C" float fn_80090CD0(char* self, unsigned long id) {
    MorphTab2* c = (MorphTab2*)PTR(self, 0xE4);
    unsigned long i;
    for (i = 0; i < c->n; i++) {
        if (id == c->ids[i]) return c->vals[i];
    }
    return lbl_8054F060;
}

// ---- 0x80090D14: script native: push the morph value (fn_80090CD0)
extern "C" char* fn_80090D14(char* pc) {
    char* cur;
    ACT_TAKE_NEXT(cur);
    fn_8007F298(fn_80090CD0(cur, fn_8007E2C0()));
    return pc + 4;
}

// ---- 0x80090DF0: second morph table lookup (count +0x10, ids +0x14, values +0x214): value or 0.0f
// Defined after its caller fn_80090E34 (out of address order).
// (count read through a volatile member: the target re-reads it each pass)
extern "C" float fn_80090DF0(char* self, unsigned long id) {
    MorphTab1* c = (MorphTab1*)PTR(self, 0xE4);
    unsigned long i;
    for (i = 0; i < c->n; i++) {
        if (id == c->ids[i]) return c->vals[i];
    }
    return lbl_8054F060;
}

// ---- 0x80090E34: script native: push the second morph value (fn_80090DF0)
extern "C" char* fn_80090E34(char* pc) {
    char* cur;
    ACT_TAKE_NEXT(cur);
    fn_8007F298(fn_80090DF0(cur, fn_8007E2C0()));
    return pc + 4;
}

// ---- 0x80090F10: script native: SetBlend(ctx, 1, pop)
extern "C" char* fn_80090F10(char* pc) {
    char* cur;
    ACT_TAKE_NEXT(cur);
    SetBlend__12MorphContextFUlUl(PTR(cur, 0xE4), 1, fn_8007E2C0());
    return pc + 4;
}
