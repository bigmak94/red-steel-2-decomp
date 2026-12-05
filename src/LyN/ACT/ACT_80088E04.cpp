// ACT engine functions 0x80088E04-0x8008AED8 (packet D0547).
// MDF accessor stubs, the ACT load callbacks (LOA resource loads), ApplyAlways / FlashMorph, the morph-target
// matrix refresh 0x8008929C, the big morph update 0x80089510 and the ACT mix script natives 0x8008AA5C-0x8008AED8.
// Layouts (raw offsets, from the asm):
//   ACT: +0x20 owner table (512 pointers) with a 0x800-byte tail at +0x800, +0x24 ACT_MorphKit*, +0x2C u32,
//        +0x10C u32 flags (bit 0 = applied, bit 1 = flash pending), +0xE4 MorphContext*.
//   ACT owner entry (EVE list): +0x0 tracks pointer, stride 0x14, count u8 at +0x140, flags u8 at +0x142 (bit 2).
//   slot (matrix list): +0x0 count-owner, +0x28 u16, +0x2C owner, +0x30 flags (bit 2 = 0x4), +0x104 matrix block,
//        +0x108 matrix count (stride 0x90).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_tt_Matrix44, opaque ACT / OBJ / EVE

struct LOA_tt_Ref;
struct ACT_tt_Kit;
struct EVE_tt_ListTracks;

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define U16(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U8(p, o)  (*(unsigned char*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))

extern char lbl_804A807C[0x480];            // engine heap
extern void* lbl_8054DD80;                  // loader / universe (LOA)
extern char* lbl_8054DD84;                  // ViD singleton
extern char* lbl_8054DDF0;                  // VM universe: queue at +0x2380C, next head at +0x23810
extern long lbl_8054DE78;                   // loader re-entry flag
extern float lbl_8054F060;                  // 0.0f

// VM stack helpers
extern "C" long fn_8007E2C0();              // pop long
extern "C" float fn_8007F238();             // pop float
extern "C" void fn_8007E434(long v);        // push long

extern "C" void* fn_80076DE4(char*, char*, unsigned long, unsigned long);
extern "C" void fn_80083274(ACT*, unsigned char, unsigned short, long);
extern "C" void fn_80083370(char* self, unsigned long id, void* p5);
extern "C" long fn_80083464(char* self, unsigned long id, float f, unsigned long a5, unsigned long a6,
                            unsigned long a7, unsigned long idx, unsigned long a9);
extern "C" long fn_80083744(char* self, unsigned long id, unsigned long a3, unsigned long a4, unsigned long a5, float f);

// heap / loader
extern "C" char* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" long fn_8003101C(void* loader, void* ref, long* out, long b, long c, long d);
extern "C" void fn_800312A4(unsigned long, void**, void (*)(LOA_tt_Ref*), OBJ*, long);
extern "C" unsigned long fn_8002CCDC(void* p, long kind, long a, long b);
extern "C" long fn_80025844(char* table, unsigned long idx);
extern "C" unsigned long* fn_802CC540(long);
extern "C" char* fn_80087A28(char* owner, char* p);
extern "C" long fn_801216E8(char* obj, long cur, void* ref4);
extern "C" void fn_801217E8(char* obj, void* p);
extern "C" unsigned long fn_800858D8(void* a);
extern "C" void* fn_8006D108(void* key, long a, long b);
extern "C" long fn_8008929C(char* self);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

void MEM_M_PushExt(unsigned long n);
void MEM_M_PopExt();

struct MTH_tt_TrMatrix {
    char pad[0x90];
};
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);

struct OBJ {
    void HieComputeLocalWithGlobal();
};

struct MorphContext {
    void SaveTargets();
};
extern "C" void __ct__12MorphContextFv(void* self);
extern "C" void* __ct__12ACT_MorphKitFv(void* self);

struct ACT_MorphKit {
    void Load(unsigned long* ref);
};

struct EVE {
    static void DestroySpecificContentTrl(EVE_tt_ListTracks* lt);
    static void AfterLoadingTrl(EVE_tt_ListTracks* lt);
};

struct ACT {
    long Load(OBJ* o, unsigned long ul, void** pp);
    void AfterLoading();
    static void* p_Callback_LoadMpk(LOA_tt_Ref* ref);
    void ApplyAlways();
    void FlashMorph();
    static ACT_tt_Kit* p_Callback_LoadAck(LOA_tt_Ref* ref);
};

// Resolve the pending request packed in the state word (the common prologue of every mix native).
// The store is written in each branch, as the target does.
#define ACT_MIX_RESOLVE_PENDING()                                                                     {                                                                                                     char* s_ = lbl_8054DDF0 + 0x20000;                                                                unsigned long v_ = U32(s_, 0x380C);                                                               if (v_ & 1) {                                                                                         if (v_ & 0x10000) {                                                                                   U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(lbl_8054DD84, PTR(lbl_8054DD84, 0xc) + 0x18,                                  (v_ & 0xFFFF0000) >> 17,                                                                          (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));                 } else {                                                                                              U32(lbl_8054DDF0, 0x2380C) = (unsigned long)fn_80076DE4(lbl_8054DD84, PTR(s_, 0x3804) + 0x2c,                                  (v_ & 0xFFFF0000) >> 17,                                                                          (unsigned short)(((unsigned long)(unsigned short)v_) >> 1));                 }                                                                                             }                                                                                             }

// Dequeue the current mix target (the next one moves into its place).
#define ACT_MIX_DEQUEUE(dst)                                                                      \
    {                                                                                             \
        (dst) = (ACT*)U32(lbl_8054DDF0, 0x2380C);                                                 \
        U32(lbl_8054DDF0, 0x2380C) = U32(lbl_8054DDF0, 0x23810);                                  \
    }

// ACT script-native handlers (registered by fn_80089510 and defined below).
extern "C" void fn_80090870();
extern "C" void fn_800909EC();
extern "C" void fn_8008FBE8();
extern "C" void fn_80090790();
extern "C" void fn_800905F8();
extern "C" void fn_800906C4();
extern "C" void fn_8008C4A8();
extern "C" void fn_8008C680();
extern "C" void fn_8008C788();
extern "C" void fn_8008C87C();
extern "C" void fn_8008C580();
extern "C" void fn_8008C96C();
extern "C" void fn_8008CAA0();
extern "C" void fn_8008CB9C();
extern "C" void fn_8008CCB0();
extern "C" void fn_8008FEA4();
extern "C" void fn_8008FD78();
extern "C" void fn_80090394();
extern "C" void fn_8009051C();
extern "C" void fn_8008CDB0();
extern "C" void fn_8008C1B8();
extern "C" void fn_8008C2B8();
extern "C" void fn_8008C3C0();
extern "C" void fn_8008DA7C();
extern "C" void fn_8008D5DC();
extern "C" void fn_8008D7B4();
extern "C" void fn_8008DC2C();
extern "C" void fn_8008DDD0();
extern "C" void fn_8008E080();
extern "C" void fn_8008E30C();
extern "C" void fn_8008E490();
extern "C" void fn_8008ECFC();
extern "C" void fn_8008EDDC();
extern "C" void fn_8008EEE4();
extern "C" void fn_8008EFD0();
extern "C" void fn_8008F0B4();
extern "C" void fn_8008F190();
extern "C" void fn_8008F26C();
extern "C" void fn_8008F518();
extern "C" void fn_8008D6D0();
extern "C" void fn_8008E584();
extern "C" void fn_8008E684();
extern "C" void fn_8008E798();
extern "C" void fn_8008E8F8();
extern "C" void fn_8008EA10();
extern "C" void fn_8008EB34();
extern "C" void fn_8008EC2C();
extern "C" void fn_8008F3B8();
extern "C" void fn_8008F86C();
extern "C" void fn_8008D890();
extern "C" void fn_8008D964();
extern "C" void fn_8008F6CC();
extern "C" void fn_8008DB5C();
extern "C" void fn_8009156C();
extern "C" void fn_800915A0();
extern "C" void fn_80091610();
extern "C" void fn_80091644();
extern "C" void fn_80091678();
extern "C" void fn_800916AC();
extern "C" void fn_800916E8();
extern "C" void fn_800915DC();
extern "C" char* fn_8008AA78(char* pc);
extern "C" char* fn_8008ADEC(char* pc);
extern "C" char* fn_8008AED8(char* pc);
extern "C" void fn_8008AFD4();
extern "C" char* fn_8008ACBC(char* pc);
extern "C" void fn_8008B9D4();
extern "C" char* fn_8008ABA4(char* pc);
extern "C" void fn_8008BCAC();
extern "C" void fn_8008BD98();
extern "C" void fn_8008B0C4();
extern "C" void fn_8008B1B0();
extern "C" void fn_8008B2A8();
extern "C" void fn_8008B3C4();
extern "C" void fn_8008B798();
extern "C" void fn_8008B8B4();
extern "C" void fn_8008B4F8();
extern "C" void fn_8008B668();
extern "C" void fn_8008BAC8();
extern "C" void fn_8008BBC0();
extern "C" void fn_8008BECC();
extern "C" void fn_8008C00C();
extern "C" void fn_80091758();
extern "C" void fn_80091848();
extern "C" void fn_8008F9BC();
extern "C" void fn_8008FAC8();
extern "C" void fn_8008CEA8();
extern "C" void fn_8008CF94();
extern "C" void fn_8008D100();
extern "C" void fn_8008D218();
extern "C" void fn_8008D318();
extern "C" void fn_8008D408();
extern "C" void fn_8008D4F8();
extern "C" void fn_80090B14();
extern "C" void fn_80090BE0();
extern "C" void fn_80090F10();
extern "C" void fn_80090FEC();
extern "C" void fn_800910F4();
extern "C" void fn_800911D0();
extern "C" void fn_800912A8();
extern "C" void fn_8009137C();
extern "C" void fn_80091474();
extern "C" void fn_80090D14();
extern "C" void fn_80090E34();
extern char lbl_804B2904[];
extern "C" void fn_80025B18(void* tbl, unsigned long key, void** ent);

// ---- 0x80088E04-0x80088E34: MDF accessor stubs (vtable slots, no arguments used)
extern "C" void fn_80088E04() {}
extern "C" long fn_80088E08() { return 0; }
extern "C" long fn_80088E10() { return 0; }
extern "C" long fn_80088E18() { return 0; }
extern "C" void fn_80088E20() {}
extern "C" long fn_80088E24() { return 0; }
extern "C" long fn_80088E2C() { return 1; }
extern "C" long fn_80088E34() { return 0x90; }

// ---- 0x80088E3C: LOA callback for an ACT record (ACT::p_Callback_LoadACI), returns the new ACT or 0
// NONMATCHING: 97% register/stack schedule around the LOA callback chain; logic verified
extern "C" char* fn_80088E3C(LOA_tt_Ref* ref) {
    MEM_M_PushExt(1);
    long cnt;
    long res = fn_8003101C(lbl_8054DD80, ref, &cnt, 0, 0, -1);
    if (res == 0) {
        MEM_M_PopExt();
        return 0;
    }
    char* obj = fn_80087A28(PTR(ref, 0x8), 0);
    if (cnt == 0) {
        MEM_M_PopExt();
        return obj;
    }
    res = fn_801216E8(obj, res, PTR(ref, 0x4));
    if (res == 0) {
        if (obj) {
            // vtable slot 2 (+0x8) with argument 1
            typedef void (*VFn)(char*, long);
            VFn f = (VFn)(*(void***)obj)[2];
            f(obj, 1);
        }
        MEM_M_PopExt();
        return 0;
    }
    unsigned long h = fn_8002CCDC(&res, 2, 0, 0);
    U32(obj, 0x20) = 0;
    if (h != 0) {
        fn_800312A4(h, (void**)(obj + 0x20), (void (*)(LOA_tt_Ref*))&ACT::p_Callback_LoadAck, 0, 0);
    }
    U32(obj, 0x24) = 0;
    if (U16(obj, 0x8) >= 1) {
        unsigned long h2 = fn_8002CCDC(&res, 2, 0, 0);
        if (h2 != 0) {
            fn_800312A4(h2, (void**)(obj + 0x24), (void (*)(LOA_tt_Ref*))&ACT::p_Callback_LoadAck, 0, 0);
            if (PTR(obj, 0xE4) == 0) {
                char* hdr = fn_80007368(lbl_804A807C);
                char* mc = (char*)fn_800400DC(lbl_804A807C, 0x1028, PTR(hdr, 0x24));
                if (mc) __ct__12MorphContextFv(mc);
                PTR(obj, 0xE4) = mc;
                *(char**)PTR(obj, 0xE4) = obj;
            }
        }
    }
    unsigned long h3 = fn_8002CCDC(&res, 2, 0, 0);
    U32(obj, 0x2C) = h3;
    fn_801217E8(obj, PTR(ref, 0x4));
    MEM_M_PopExt();
    return obj;
}

// ---- 0x80089000: ACT::Load(OBJ*, unsigned long, void**) - queue the LOA request with fn_80088E3C
long ACT::Load(OBJ* o, unsigned long ul, void** pp) {
    MEM_M_PushExt(1);
    fn_800312A4(ul, pp, (void (*)(LOA_tt_Ref*))fn_80088E3C, o, 0);
    MEM_M_PopExt();
    return 1;
}

// ---- 0x8008905C: ACT::AfterLoading() - for every owner entry, destroy and re-link the EVE track lists
// NONMATCHING: 98% loop reload order; logic verified
void ACT::AfterLoading() {
    char* self = (char*)this;
    if (PTR(self, 0x20) == 0) return;
    MEM_M_PushExt(1);
    for (unsigned long i = 0; i < 0x200; i++) {
        char* owner = ((char**)PTR(self, 0x20))[i];
        if (owner == 0) continue;
        if (fn_80025844(PTR(self, 0x20) + 0x800, i) != 0) continue;
        unsigned long off = 0;
        for (unsigned long j = 0; j < U8(owner, 0x140); j++, off += 0x14) {
            if (PTR(owner, off) == 0) continue;
            if ((U8(owner, 0x142) & 4) == 0) {
                if ((U32(PTR(owner, off), 8) & 8) == 0) {
                    EVE::DestroySpecificContentTrl((EVE_tt_ListTracks*)PTR(owner, off));
                    U32(PTR(owner, off), 8) |= 8;
                    U32(PTR(owner, off), 8) &= ~1ul;
                }
            } else {
                if ((U32(PTR(owner, off), 8) & 0x10) == 0) {
                    EVE::DestroySpecificContentTrl((EVE_tt_ListTracks*)PTR(owner, off));
                    U32(PTR(owner, off), 8) |= 0x10;
                    U32(PTR(owner, off), 8) &= ~1ul;
                }
            }
            EVE::AfterLoadingTrl((EVE_tt_ListTracks*)PTR(owner, off));
        }
    }
    MEM_M_PopExt();
}

// ---- 0x80089188: static LOA callback that creates an ACT_MorphKit and loads it from the resource
void* ACT::p_Callback_LoadMpk(LOA_tt_Ref* ref) {
    MEM_M_PushExt(1);
    long cnt;
    unsigned long res = (unsigned long)fn_8003101C(lbl_8054DD80, ref, &cnt, 0, 0, -1);
    if (res == 0) {
        MEM_M_PopExt();
        return 0;
    }
    char* hdr = fn_80007368(lbl_804A807C);
    void* kit = fn_800400DC(lbl_804A807C, 0x934, PTR(hdr, 0x24));
    if (kit) kit = __ct__12ACT_MorphKitFv(kit);
    ((ACT_MorphKit*)kit)->Load((unsigned long*)res);
    MEM_M_PopExt();
    return kit;
}

// ---- 0x80089234: ACT::ApplyAlways() - refresh the morph state once, then clear the request word
void ACT::ApplyAlways() {
    char* self = (char*)this;
    if ((U32(self, 0x10C) & 1) == 0) fn_8008929C(self);
    if (PTR(self, 0xE4) != 0 && (U32(self, 0x10C) & 2) == 0) {
        this->FlashMorph();
    }
    U32(self, 0x10C) = 0;
}

// ---- 0x8008929C: rebuild the per-matrix table of the morph slot (stride 0x90) from its owner's object list
// NONMATCHING: 91% alloc/matrix-copy block layout (556 vs 564 bytes); logic verified
extern "C" long fn_8008929C(char* self) {
    char* r4 = PTR(self, 0x30);
    if (U32(r4, 0) != 0) {
        char* r30;
        if (U32(r4, 0x30) & 4) {
            if (U16(r4, 0x28) != 0) return 0;
            r4 = PTR(r4, 0x2c);
            r30 = PTR(r4, 0x28);
        } else {
            r30 = PTR(self, 0x28);
        }
        unsigned long r31 = r30 ? U32(r30, 0x30) : 0;
        if (U32(self, 0x108) < r31) {
            char* old = PTR(self, 0x104);
            U32(self, 0x108) = r31;
            if (old) fn_800403C4(lbl_804A807C, old);
            unsigned long r26 = U32(self, 0x108) * 0x90;
            unsigned long* tbl = fn_802CC540(0);
            unsigned long idx = U32(lbl_804A807C, 0x388);
            unsigned long ent = tbl ? tbl[idx] : 0;
            void* user = PTR(lbl_804A807C + ent * 0x2c, 0x3c);
            PTR(self, 0x104) = (char*)fn_800400DC(lbl_804A807C, r26, user);
        }
        if (PTR(self, 0x104) != 0 && r30 != 0) {
            long saved = lbl_8054DE78;
            lbl_8054DE78 = 1;
            unsigned long off = 0;
            for (unsigned long i = 0; i < r31; i++, off += 0x90) {
                char* e = *(char**)(PTR(r30, 0x24) + i * U32(r30, 0x28));
                char* node = PTR(e, 0x8);
                unsigned long r25 = node ? U32(node, 4) : 0;
                if (r25 != fn_800858D8(e)) {
                    if (fn_800858D8(e) != 0) {
                        MTH_tt_TrMatrix inv;
                        MTH_TrMatrixInvert(&inv, (const MTH_tt_TrMatrix*)fn_8006D108((void*)fn_800858D8(e), 1, 1));
                        MTH_TrMatrixMul((MTH_tt_TrMatrix*)(PTR(self, 0x104) + off),
                                        (const MTH_tt_TrMatrix*)fn_8006D108(e, 1, 1), &inv);
                    }
                } else {
                    node = PTR(e, 0x8);
                    if (node != 0) {
                        if (U32(node, 8) & 0x8000) ((OBJ*)e)->HieComputeLocalWithGlobal();
                    }
                    node = PTR(e, 0x8);
                    char* src = node ? PTR(node, 0xc) : 0;
                    char* dst = PTR(self, 0x104) + off;
                    if (dst != src) memcpy(dst, src, 0x90);
                }
            }
            lbl_8054DE78 = saved;
        }
    }
    U32(self, 0x10C) |= 1;
    return 1;
}

// ---- 0x800894C8: ACT::FlashMorph() - save the morph targets and request a flash
void ACT::FlashMorph() {
    char* self = (char*)this;
    MorphContext* mc = (MorphContext*)PTR(self, 0xE4);
    mc->SaveTargets();
    U32(mc, 0x820) = 0;
    U32(self, 0x10C) |= 2;
}

// ---- 0x80089510: registers the 104 ACT script natives with the native table lbl_804B2904 (packet D0547).
// Each block builds a {fn, key, 0} record and calls fn_80025B18(table, key, record), key = u16(arg+0xA) + (hi << 16).
struct ACT_NReg_ { void (*fn)(); unsigned long key; unsigned long zero; };
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80089510(char* arg0) {
    ACT_NReg_ n0, n1, n2, n3, n4, n5, n6, n7;
    ACT_NReg_ n8, n9, n10, n11, n12, n13, n14, n15;
    ACT_NReg_ n16, n17, n18, n19, n20, n21, n22, n23;
    ACT_NReg_ n24, n25, n26, n27, n28, n29, n30, n31;
    ACT_NReg_ n32, n33, n34, n35, n36, n37, n38, n39;
    ACT_NReg_ n40, n41, n42, n43, n44, n45, n46, n47;
    ACT_NReg_ n48, n49, n50, n51, n52, n53, n54, n55;
    ACT_NReg_ n56, n57, n58, n59, n60, n61, n62, n63;
    ACT_NReg_ n64, n65, n66, n67, n68, n69, n70, n71;
    ACT_NReg_ n72, n73, n74, n75, n76, n77, n78, n79;
    ACT_NReg_ n80, n81, n82, n83, n84, n85, n86, n87;
    ACT_NReg_ n88, n89, n90, n91, n92, n93, n94, n95;
    ACT_NReg_ n96, n97, n98, n99, n100, n101, n102, n103;
    memset(&n0, 0, 0xc);
    n0.fn = (void (*)())(fn_80090870);
    n0.key = *(unsigned short*)(arg0 + 0xa) + 0x460000;
    fn_80025B18(lbl_804B2904, n0.key, (void**)&n0);
    memset(&n1, 0, 0xc);
    n1.fn = (void (*)())(fn_800909EC);
    n1.key = *(unsigned short*)(arg0 + 0xa) + 0x470000;
    fn_80025B18(lbl_804B2904, n1.key, (void**)&n1);
    memset(&n2, 0, 0xc);
    n2.fn = (void (*)())(fn_8008FBE8);
    n2.key = *(unsigned short*)(arg0 + 0xa) + 0x480000;
    fn_80025B18(lbl_804B2904, n2.key, (void**)&n2);
    memset(&n3, 0, 0xc);
    n3.fn = (void (*)())(fn_80090790);
    n3.key = *(unsigned short*)(arg0 + 0xa) + 0x490000;
    fn_80025B18(lbl_804B2904, n3.key, (void**)&n3);
    memset(&n4, 0, 0xc);
    n4.fn = (void (*)())(fn_800905F8);
    n4.key = *(unsigned short*)(arg0 + 0xa) + 0x4a0000;
    fn_80025B18(lbl_804B2904, n4.key, (void**)&n4);
    memset(&n5, 0, 0xc);
    n5.fn = (void (*)())(fn_800906C4);
    n5.key = *(unsigned short*)(arg0 + 0xa) + 0x4b0000;
    fn_80025B18(lbl_804B2904, n5.key, (void**)&n5);
    memset(&n6, 0, 0xc);
    n6.fn = (void (*)())(fn_8008C4A8);
    n6.key = *(unsigned short*)(arg0 + 0xa) + 0x680000;
    fn_80025B18(lbl_804B2904, n6.key, (void**)&n6);
    memset(&n7, 0, 0xc);
    n7.fn = (void (*)())(fn_8008C680);
    n7.key = *(unsigned short*)(arg0 + 0xa) + 0x690000;
    fn_80025B18(lbl_804B2904, n7.key, (void**)&n7);
    memset(&n8, 0, 0xc);
    n8.fn = (void (*)())(fn_8008C788);
    n8.key = *(unsigned short*)(arg0 + 0xa) + 0x6a0000;
    fn_80025B18(lbl_804B2904, n8.key, (void**)&n8);
    memset(&n9, 0, 0xc);
    n9.fn = (void (*)())(fn_8008C87C);
    n9.key = *(unsigned short*)(arg0 + 0xa) + 0x6d0000;
    fn_80025B18(lbl_804B2904, n9.key, (void**)&n9);
    memset(&n10, 0, 0xc);
    n10.fn = (void (*)())(fn_8008C580);
    n10.key = *(unsigned short*)(arg0 + 0xa) + 0x6e0000;
    fn_80025B18(lbl_804B2904, n10.key, (void**)&n10);
    memset(&n11, 0, 0xc);
    n11.fn = (void (*)())(fn_8008C96C);
    n11.key = *(unsigned short*)(arg0 + 0xa) + 0x720000;
    fn_80025B18(lbl_804B2904, n11.key, (void**)&n11);
    memset(&n12, 0, 0xc);
    n12.fn = (void (*)())(fn_8008CAA0);
    n12.key = *(unsigned short*)(arg0 + 0xa) + 0x780000;
    fn_80025B18(lbl_804B2904, n12.key, (void**)&n12);
    memset(&n13, 0, 0xc);
    n13.fn = (void (*)())(fn_8008CB9C);
    n13.key = *(unsigned short*)(arg0 + 0xa) + 0x790000;
    fn_80025B18(lbl_804B2904, n13.key, (void**)&n13);
    memset(&n14, 0, 0xc);
    n14.fn = (void (*)())(fn_8008CCB0);
    n14.key = *(unsigned short*)(arg0 + 0xa) + 0x7a0000;
    fn_80025B18(lbl_804B2904, n14.key, (void**)&n14);
    memset(&n15, 0, 0xc);
    n15.fn = (void (*)())(fn_8008FEA4);
    n15.key = *(unsigned short*)(arg0 + 0xa) + 0x7b0000;
    fn_80025B18(lbl_804B2904, n15.key, (void**)&n15);
    memset(&n16, 0, 0xc);
    n16.fn = (void (*)())(fn_8008FD78);
    n16.key = *(unsigned short*)(arg0 + 0xa) + 0x7c0000;
    fn_80025B18(lbl_804B2904, n16.key, (void**)&n16);
    memset(&n17, 0, 0xc);
    n17.fn = (void (*)())(fn_80090394);
    n17.key = *(unsigned short*)(arg0 + 0xa) + 0x7d0000;
    fn_80025B18(lbl_804B2904, n17.key, (void**)&n17);
    memset(&n18, 0, 0xc);
    n18.fn = (void (*)())(fn_8009051C);
    n18.key = *(unsigned short*)(arg0 + 0xa) + 0x7e0000;
    fn_80025B18(lbl_804B2904, n18.key, (void**)&n18);
    memset(&n19, 0, 0xc);
    n19.fn = (void (*)())(fn_8008CDB0);
    n19.key = *(unsigned short*)(arg0 + 0xa) + 0x800000;
    fn_80025B18(lbl_804B2904, n19.key, (void**)&n19);
    memset(&n20, 0, 0xc);
    n20.fn = (void (*)())(fn_8008C1B8);
    n20.key = *(unsigned short*)(arg0 + 0xa) + 0x810000;
    fn_80025B18(lbl_804B2904, n20.key, (void**)&n20);
    memset(&n21, 0, 0xc);
    n21.fn = (void (*)())(fn_8008C2B8);
    n21.key = *(unsigned short*)(arg0 + 0xa) + 0x820000;
    fn_80025B18(lbl_804B2904, n21.key, (void**)&n21);
    memset(&n22, 0, 0xc);
    n22.fn = (void (*)())(fn_8008C3C0);
    n22.key = *(unsigned short*)(arg0 + 0xa) + 0x830000;
    fn_80025B18(lbl_804B2904, n22.key, (void**)&n22);
    memset(&n23, 0, 0xc);
    n23.fn = (void (*)())(fn_8008DA7C);
    n23.key = *(unsigned short*)(arg0 + 0xa) + 0x840000;
    fn_80025B18(lbl_804B2904, n23.key, (void**)&n23);
    memset(&n24, 0, 0xc);
    n24.fn = (void (*)())(fn_8008D5DC);
    n24.key = *(unsigned short*)(arg0 + 0xa) + 0xc80000;
    fn_80025B18(lbl_804B2904, n24.key, (void**)&n24);
    memset(&n25, 0, 0xc);
    n25.fn = (void (*)())(fn_8008D7B4);
    n25.key = *(unsigned short*)(arg0 + 0xa) + 0xc90000;
    fn_80025B18(lbl_804B2904, n25.key, (void**)&n25);
    memset(&n26, 0, 0xc);
    n26.fn = (void (*)())(fn_8008DC2C);
    n26.key = *(unsigned short*)(arg0 + 0xa) + 0xca0000;
    fn_80025B18(lbl_804B2904, n26.key, (void**)&n26);
    memset(&n27, 0, 0xc);
    n27.fn = (void (*)())(fn_8008DDD0);
    n27.key = *(unsigned short*)(arg0 + 0xa) + 0xcb0000;
    fn_80025B18(lbl_804B2904, n27.key, (void**)&n27);
    memset(&n28, 0, 0xc);
    n28.fn = (void (*)())(fn_8008E080);
    n28.key = *(unsigned short*)(arg0 + 0xa) + 0xd30000;
    fn_80025B18(lbl_804B2904, n28.key, (void**)&n28);
    memset(&n29, 0, 0xc);
    n29.fn = (void (*)())(fn_8008E30C);
    n29.key = *(unsigned short*)(arg0 + 0xa) + 0xd40000;
    fn_80025B18(lbl_804B2904, n29.key, (void**)&n29);
    memset(&n30, 0, 0xc);
    n30.fn = (void (*)())(fn_8008E490);
    n30.key = *(unsigned short*)(arg0 + 0xa) + 0xd50000;
    fn_80025B18(lbl_804B2904, n30.key, (void**)&n30);
    memset(&n31, 0, 0xc);
    n31.fn = (void (*)())(fn_8008ECFC);
    n31.key = *(unsigned short*)(arg0 + 0xa) + 0xd60000;
    fn_80025B18(lbl_804B2904, n31.key, (void**)&n31);
    memset(&n32, 0, 0xc);
    n32.fn = (void (*)())(fn_8008EDDC);
    n32.key = *(unsigned short*)(arg0 + 0xa) + 0xd70000;
    fn_80025B18(lbl_804B2904, n32.key, (void**)&n32);
    memset(&n33, 0, 0xc);
    n33.fn = (void (*)())(fn_8008EEE4);
    n33.key = *(unsigned short*)(arg0 + 0xa) + 0xd80000;
    fn_80025B18(lbl_804B2904, n33.key, (void**)&n33);
    memset(&n34, 0, 0xc);
    n34.fn = (void (*)())(fn_8008EFD0);
    n34.key = *(unsigned short*)(arg0 + 0xa) + 0xd90000;
    fn_80025B18(lbl_804B2904, n34.key, (void**)&n34);
    memset(&n35, 0, 0xc);
    n35.fn = (void (*)())(fn_8008F0B4);
    n35.key = *(unsigned short*)(arg0 + 0xa) + 0xda0000;
    fn_80025B18(lbl_804B2904, n35.key, (void**)&n35);
    memset(&n36, 0, 0xc);
    n36.fn = (void (*)())(fn_8008F190);
    n36.key = *(unsigned short*)(arg0 + 0xa) + 0xdb0000;
    fn_80025B18(lbl_804B2904, n36.key, (void**)&n36);
    memset(&n37, 0, 0xc);
    n37.fn = (void (*)())(fn_8008F26C);
    n37.key = *(unsigned short*)(arg0 + 0xa) + 0xdc0000;
    fn_80025B18(lbl_804B2904, n37.key, (void**)&n37);
    memset(&n38, 0, 0xc);
    n38.fn = (void (*)())(fn_8008F518);
    n38.key = *(unsigned short*)(arg0 + 0xa) + 0xde0000;
    fn_80025B18(lbl_804B2904, n38.key, (void**)&n38);
    memset(&n39, 0, 0xc);
    n39.fn = (void (*)())(fn_8008D6D0);
    n39.key = *(unsigned short*)(arg0 + 0xa) + 0xdf0000;
    fn_80025B18(lbl_804B2904, n39.key, (void**)&n39);
    memset(&n40, 0, 0xc);
    n40.fn = (void (*)())(fn_8008E584);
    n40.key = *(unsigned short*)(arg0 + 0xa) + 0xe00000;
    fn_80025B18(lbl_804B2904, n40.key, (void**)&n40);
    memset(&n41, 0, 0xc);
    n41.fn = (void (*)())(fn_8008E684);
    n41.key = *(unsigned short*)(arg0 + 0xa) + 0xe10000;
    fn_80025B18(lbl_804B2904, n41.key, (void**)&n41);
    memset(&n42, 0, 0xc);
    n42.fn = (void (*)())(fn_8008E798);
    n42.key = *(unsigned short*)(arg0 + 0xa) + 0xe20000;
    fn_80025B18(lbl_804B2904, n42.key, (void**)&n42);
    memset(&n43, 0, 0xc);
    n43.fn = (void (*)())(fn_8008E8F8);
    n43.key = *(unsigned short*)(arg0 + 0xa) + 0xe30000;
    fn_80025B18(lbl_804B2904, n43.key, (void**)&n43);
    memset(&n44, 0, 0xc);
    n44.fn = (void (*)())(fn_8008EA10);
    n44.key = *(unsigned short*)(arg0 + 0xa) + 0xe40000;
    fn_80025B18(lbl_804B2904, n44.key, (void**)&n44);
    memset(&n45, 0, 0xc);
    n45.fn = (void (*)())(fn_8008EB34);
    n45.key = *(unsigned short*)(arg0 + 0xa) + 0xe50000;
    fn_80025B18(lbl_804B2904, n45.key, (void**)&n45);
    memset(&n46, 0, 0xc);
    n46.fn = (void (*)())(fn_8008EC2C);
    n46.key = *(unsigned short*)(arg0 + 0xa) + 0xe60000;
    fn_80025B18(lbl_804B2904, n46.key, (void**)&n46);
    memset(&n47, 0, 0xc);
    n47.fn = (void (*)())(fn_8008F3B8);
    n47.key = *(unsigned short*)(arg0 + 0xa) + 0xe70000;
    fn_80025B18(lbl_804B2904, n47.key, (void**)&n47);
    memset(&n48, 0, 0xc);
    n48.fn = (void (*)())(fn_8008F86C);
    n48.key = *(unsigned short*)(arg0 + 0xa) + 0xe80000;
    fn_80025B18(lbl_804B2904, n48.key, (void**)&n48);
    memset(&n49, 0, 0xc);
    n49.fn = (void (*)())(fn_8008D890);
    n49.key = *(unsigned short*)(arg0 + 0xa) + 0xe90000;
    fn_80025B18(lbl_804B2904, n49.key, (void**)&n49);
    memset(&n50, 0, 0xc);
    n50.fn = (void (*)())(fn_8008D964);
    n50.key = *(unsigned short*)(arg0 + 0xa) + 0xea0000;
    fn_80025B18(lbl_804B2904, n50.key, (void**)&n50);
    memset(&n51, 0, 0xc);
    n51.fn = (void (*)())(fn_8008F6CC);
    n51.key = *(unsigned short*)(arg0 + 0xa) + 0xed0000;
    fn_80025B18(lbl_804B2904, n51.key, (void**)&n51);
    memset(&n52, 0, 0xc);
    n52.fn = (void (*)())(fn_8008DB5C);
    n52.key = *(unsigned short*)(arg0 + 0xa) + 0xee0000;
    fn_80025B18(lbl_804B2904, n52.key, (void**)&n52);
    memset(&n53, 0, 0xc);
    n53.fn = (void (*)())(fn_8009156C);
    n53.key = *(unsigned short*)(arg0 + 0xa) + 0xfa0000;
    fn_80025B18(lbl_804B2904, n53.key, (void**)&n53);
    memset(&n54, 0, 0xc);
    n54.fn = (void (*)())(fn_800915A0);
    n54.key = *(unsigned short*)(arg0 + 0xa) + 0xfb0000;
    fn_80025B18(lbl_804B2904, n54.key, (void**)&n54);
    memset(&n55, 0, 0xc);
    n55.fn = (void (*)())(fn_80091610);
    n55.key = *(unsigned short*)(arg0 + 0xa) + 0xfc0000;
    fn_80025B18(lbl_804B2904, n55.key, (void**)&n55);
    memset(&n56, 0, 0xc);
    n56.fn = (void (*)())(fn_80091644);
    n56.key = *(unsigned short*)(arg0 + 0xa) + 0xfd0000;
    fn_80025B18(lbl_804B2904, n56.key, (void**)&n56);
    memset(&n57, 0, 0xc);
    n57.fn = (void (*)())(fn_80091678);
    n57.key = *(unsigned short*)(arg0 + 0xa) + 0xfe0000;
    fn_80025B18(lbl_804B2904, n57.key, (void**)&n57);
    memset(&n58, 0, 0xc);
    n58.fn = (void (*)())(fn_800916AC);
    n58.key = *(unsigned short*)(arg0 + 0xa) + 0xff0000;
    fn_80025B18(lbl_804B2904, n58.key, (void**)&n58);
    memset(&n59, 0, 0xc);
    n59.fn = (void (*)())(fn_800916E8);
    n59.key = *(unsigned short*)(arg0 + 0xa) + 0x1000000;
    fn_80025B18(lbl_804B2904, n59.key, (void**)&n59);
    memset(&n60, 0, 0xc);
    n60.fn = (void (*)())(fn_800915DC);
    n60.key = *(unsigned short*)(arg0 + 0xa) + 0x1010000;
    fn_80025B18(lbl_804B2904, n60.key, (void**)&n60);
    memset(&n61, 0, 0xc);
    n61.fn = (void (*)())(fn_8008AA78);
    n61.key = *(unsigned short*)(arg0 + 0xa) + 0x12c0000;
    fn_80025B18(lbl_804B2904, n61.key, (void**)&n61);
    memset(&n62, 0, 0xc);
    n62.fn = (void (*)())(fn_8008ADEC);
    n62.key = *(unsigned short*)(arg0 + 0xa) + 0x12d0000;
    fn_80025B18(lbl_804B2904, n62.key, (void**)&n62);
    memset(&n63, 0, 0xc);
    n63.fn = (void (*)())(fn_8008AED8);
    n63.key = *(unsigned short*)(arg0 + 0xa) + 0x12e0000;
    fn_80025B18(lbl_804B2904, n63.key, (void**)&n63);
    memset(&n64, 0, 0xc);
    n64.fn = (void (*)())(fn_8008AFD4);
    n64.key = *(unsigned short*)(arg0 + 0xa) + 0x12f0000;
    fn_80025B18(lbl_804B2904, n64.key, (void**)&n64);
    memset(&n65, 0, 0xc);
    n65.fn = (void (*)())(fn_8008ACBC);
    n65.key = *(unsigned short*)(arg0 + 0xa) + 0x1300000;
    fn_80025B18(lbl_804B2904, n65.key, (void**)&n65);
    memset(&n66, 0, 0xc);
    n66.fn = (void (*)())(fn_8008B9D4);
    n66.key = *(unsigned short*)(arg0 + 0xa) + 0x1310000;
    fn_80025B18(lbl_804B2904, n66.key, (void**)&n66);
    memset(&n67, 0, 0xc);
    n67.fn = (void (*)())(fn_8008ABA4);
    n67.key = *(unsigned short*)(arg0 + 0xa) + 0x1320000;
    fn_80025B18(lbl_804B2904, n67.key, (void**)&n67);
    memset(&n68, 0, 0xc);
    n68.fn = (void (*)())(fn_8008BCAC);
    n68.key = *(unsigned short*)(arg0 + 0xa) + 0x1340000;
    fn_80025B18(lbl_804B2904, n68.key, (void**)&n68);
    memset(&n69, 0, 0xc);
    n69.fn = (void (*)())(fn_8008BD98);
    n69.key = *(unsigned short*)(arg0 + 0xa) + 0x1350000;
    fn_80025B18(lbl_804B2904, n69.key, (void**)&n69);
    memset(&n70, 0, 0xc);
    n70.fn = (void (*)())(fn_8008B0C4);
    n70.key = *(unsigned short*)(arg0 + 0xa) + 0x13e0000;
    fn_80025B18(lbl_804B2904, n70.key, (void**)&n70);
    memset(&n71, 0, 0xc);
    n71.fn = (void (*)())(fn_8008B1B0);
    n71.key = *(unsigned short*)(arg0 + 0xa) + 0x13f0000;
    fn_80025B18(lbl_804B2904, n71.key, (void**)&n71);
    memset(&n72, 0, 0xc);
    n72.fn = (void (*)())(fn_8008B2A8);
    n72.key = *(unsigned short*)(arg0 + 0xa) + 0x1400000;
    fn_80025B18(lbl_804B2904, n72.key, (void**)&n72);
    memset(&n73, 0, 0xc);
    n73.fn = (void (*)())(fn_8008B3C4);
    n73.key = *(unsigned short*)(arg0 + 0xa) + 0x1410000;
    fn_80025B18(lbl_804B2904, n73.key, (void**)&n73);
    memset(&n74, 0, 0xc);
    n74.fn = (void (*)())(fn_8008B798);
    n74.key = *(unsigned short*)(arg0 + 0xa) + 0x1420000;
    fn_80025B18(lbl_804B2904, n74.key, (void**)&n74);
    memset(&n75, 0, 0xc);
    n75.fn = (void (*)())(fn_8008B8B4);
    n75.key = *(unsigned short*)(arg0 + 0xa) + 0x1430000;
    fn_80025B18(lbl_804B2904, n75.key, (void**)&n75);
    memset(&n76, 0, 0xc);
    n76.fn = (void (*)())(fn_8008B4F8);
    n76.key = *(unsigned short*)(arg0 + 0xa) + 0x1440000;
    fn_80025B18(lbl_804B2904, n76.key, (void**)&n76);
    memset(&n77, 0, 0xc);
    n77.fn = (void (*)())(fn_8008B668);
    n77.key = *(unsigned short*)(arg0 + 0xa) + 0x1450000;
    fn_80025B18(lbl_804B2904, n77.key, (void**)&n77);
    memset(&n78, 0, 0xc);
    n78.fn = (void (*)())(fn_8008BAC8);
    n78.key = *(unsigned short*)(arg0 + 0xa) + 0x1460000;
    fn_80025B18(lbl_804B2904, n78.key, (void**)&n78);
    memset(&n79, 0, 0xc);
    n79.fn = (void (*)())(fn_8008BBC0);
    n79.key = *(unsigned short*)(arg0 + 0xa) + 0x1470000;
    fn_80025B18(lbl_804B2904, n79.key, (void**)&n79);
    memset(&n80, 0, 0xc);
    n80.fn = (void (*)())(fn_8008BECC);
    n80.key = *(unsigned short*)(arg0 + 0xa) + 0x1480000;
    fn_80025B18(lbl_804B2904, n80.key, (void**)&n80);
    memset(&n81, 0, 0xc);
    n81.fn = (void (*)())(fn_8008C00C);
    n81.key = *(unsigned short*)(arg0 + 0xa) + 0x1490000;
    fn_80025B18(lbl_804B2904, n81.key, (void**)&n81);
    memset(&n82, 0, 0xc);
    n82.fn = (void (*)())(fn_80091758);
    n82.key = *(unsigned short*)(arg0 + 0xa) + 0x14a0000;
    fn_80025B18(lbl_804B2904, n82.key, (void**)&n82);
    memset(&n83, 0, 0xc);
    n83.fn = (void (*)())(fn_80091848);
    n83.key = *(unsigned short*)(arg0 + 0xa) + 0x14b0000;
    fn_80025B18(lbl_804B2904, n83.key, (void**)&n83);
    memset(&n84, 0, 0xc);
    n84.fn = (void (*)())(fn_8008F9BC);
    n84.key = *(unsigned short*)(arg0 + 0xa) + 0x1900000;
    fn_80025B18(lbl_804B2904, n84.key, (void**)&n84);
    memset(&n85, 0, 0xc);
    n85.fn = (void (*)())(fn_8008FAC8);
    n85.key = *(unsigned short*)(arg0 + 0xa) + 0x1910000;
    fn_80025B18(lbl_804B2904, n85.key, (void**)&n85);
    memset(&n86, 0, 0xc);
    n86.fn = (void (*)())(fn_8008CEA8);
    n86.key = *(unsigned short*)(arg0 + 0xa) + 0x1f40000;
    fn_80025B18(lbl_804B2904, n86.key, (void**)&n86);
    memset(&n87, 0, 0xc);
    n87.fn = (void (*)())(fn_8008CF94);
    n87.key = *(unsigned short*)(arg0 + 0xa) + 0x1f50000;
    fn_80025B18(lbl_804B2904, n87.key, (void**)&n87);
    memset(&n88, 0, 0xc);
    n88.fn = (void (*)())(fn_8008D100);
    n88.key = *(unsigned short*)(arg0 + 0xa) + 0x1f60000;
    fn_80025B18(lbl_804B2904, n88.key, (void**)&n88);
    memset(&n89, 0, 0xc);
    n89.fn = (void (*)())(fn_8008D218);
    n89.key = *(unsigned short*)(arg0 + 0xa) + 0x1f70000;
    fn_80025B18(lbl_804B2904, n89.key, (void**)&n89);
    memset(&n90, 0, 0xc);
    n90.fn = (void (*)())(fn_8008D318);
    n90.key = *(unsigned short*)(arg0 + 0xa) + 0x1f80000;
    fn_80025B18(lbl_804B2904, n90.key, (void**)&n90);
    memset(&n91, 0, 0xc);
    n91.fn = (void (*)())(fn_8008D408);
    n91.key = *(unsigned short*)(arg0 + 0xa) + 0x1f90000;
    fn_80025B18(lbl_804B2904, n91.key, (void**)&n91);
    memset(&n92, 0, 0xc);
    n92.fn = (void (*)())(fn_8008D4F8);
    n92.key = *(unsigned short*)(arg0 + 0xa) + 0x1fa0000;
    fn_80025B18(lbl_804B2904, n92.key, (void**)&n92);
    memset(&n93, 0, 0xc);
    n93.fn = (void (*)())(fn_80090B14);
    n93.key = *(unsigned short*)(arg0 + 0xa) + 0x2580000;
    fn_80025B18(lbl_804B2904, n93.key, (void**)&n93);
    memset(&n94, 0, 0xc);
    n94.fn = (void (*)())(fn_80090BE0);
    n94.key = *(unsigned short*)(arg0 + 0xa) + 0x2590000;
    fn_80025B18(lbl_804B2904, n94.key, (void**)&n94);
    memset(&n95, 0, 0xc);
    n95.fn = (void (*)())(fn_80090F10);
    n95.key = *(unsigned short*)(arg0 + 0xa) + 0x25a0000;
    fn_80025B18(lbl_804B2904, n95.key, (void**)&n95);
    memset(&n96, 0, 0xc);
    n96.fn = (void (*)())(fn_80090FEC);
    n96.key = *(unsigned short*)(arg0 + 0xa) + 0x25b0000;
    fn_80025B18(lbl_804B2904, n96.key, (void**)&n96);
    memset(&n97, 0, 0xc);
    n97.fn = (void (*)())(fn_800910F4);
    n97.key = *(unsigned short*)(arg0 + 0xa) + 0x25c0000;
    fn_80025B18(lbl_804B2904, n97.key, (void**)&n97);
    memset(&n98, 0, 0xc);
    n98.fn = (void (*)())(fn_800911D0);
    n98.key = *(unsigned short*)(arg0 + 0xa) + 0x25d0000;
    fn_80025B18(lbl_804B2904, n98.key, (void**)&n98);
    memset(&n99, 0, 0xc);
    n99.fn = (void (*)())(fn_800912A8);
    n99.key = *(unsigned short*)(arg0 + 0xa) + 0x25e0000;
    fn_80025B18(lbl_804B2904, n99.key, (void**)&n99);
    memset(&n100, 0, 0xc);
    n100.fn = (void (*)())(fn_8009137C);
    n100.key = *(unsigned short*)(arg0 + 0xa) + 0x25f0000;
    fn_80025B18(lbl_804B2904, n100.key, (void**)&n100);
    memset(&n101, 0, 0xc);
    n101.fn = (void (*)())(fn_80091474);
    n101.key = *(unsigned short*)(arg0 + 0xa) + 0x2600000;
    fn_80025B18(lbl_804B2904, n101.key, (void**)&n101);
    memset(&n102, 0, 0xc);
    n102.fn = (void (*)())(fn_80090D14);
    n102.key = *(unsigned short*)(arg0 + 0xa) + 0x2610000;
    fn_80025B18(lbl_804B2904, n102.key, (void**)&n102);
    memset(&n103, 0, 0xc);
    n103.fn = (void (*)())(fn_80090E34);
    n103.key = *(unsigned short*)(arg0 + 0xa) + 0x2620000;
    fn_80025B18(lbl_804B2904, n103.key, (void**)&n103);
}


// ---- 0x8008AA5C: ACT_MixAdd_C(ACT*, long, long, float, long, long) - tail call to fn_80083464
long ACT_MixAdd_C(ACT* a, long x, long y, float f, long z, long w) {
    return fn_80083464((char*)a, (unsigned short)x, f, (unsigned char)y, (unsigned char)z, (unsigned char)w, 0, 0);
}

// ---- 0x8008AA78: script native for ACT_MixAdd (4 longs + float, pushes the result)
// NONMATCHING: 89% resolve-prologue and tail schedule; logic verified
extern "C" char* fn_8008AA78(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long w = fn_8007E2C0();
    long z = fn_8007E2C0();
    float f = fn_8007F238();
    long y = fn_8007E2C0();
    long x = fn_8007E2C0();
    long r = fn_80083464((char*)a, (unsigned short)x, f, (unsigned char)y, (unsigned char)z, (unsigned char)w, 0, 0);
    fn_8007E434(r);
    return pc + 4;
}

// ---- 0x8008AB98: ACT_MixSetAt_C(ACT*, long, long, float, long, long) - tail call to fn_80083744
long ACT_MixSetAt_C(ACT* a, long x, long y, float f, long z, long w) {
    return fn_80083744((char*)a, (unsigned short)x, (unsigned char)y, z, w, f);
}

// ---- 0x8008ABA4: script native for ACT_MixSetAt (4 longs + float, pushes the result)
// NONMATCHING: 86% resolve-prologue and tail schedule; logic verified
extern "C" char* fn_8008ABA4(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long w = fn_8007E2C0();
    long z = fn_8007E2C0();
    float f = fn_8007F238();
    long y = fn_8007E2C0();
    long x = fn_8007E2C0();
    long r = fn_80083744((char*)a, (unsigned short)x, (unsigned char)y, z, w, f);
    fn_8007E434(r);
    return pc + 4;
}

// ---- 0x8008ACBC: script native for the indexed mix add (5 longs + float, pushes the result)
// NONMATCHING: 87% resolve-prologue and tail schedule; logic verified
extern "C" char* fn_8008ACBC(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long idx = fn_8007E2C0();
    long a7 = fn_8007E2C0();
    long a6 = fn_8007E2C0();
    float f = fn_8007F238();
    long a5 = fn_8007E2C0();
    long id = fn_8007E2C0();
    long r = fn_80083464((char*)a, (unsigned short)id, f, (unsigned char)a5, (unsigned char)a6, (unsigned char)a7, idx, 0);
    fn_8007E434(r);
    return pc + 4;
}

// ---- 0x8008ADE4: ACT_MixOff_C(ACT*, long) - tail call to fn_80083370
// NONMATCHING: 50% the target tail-calls fn_80083370 passing the caller's r5 through; here a null third argument is set
void ACT_MixOff_C(ACT* a, long id) {
    fn_80083370((char*)a, (unsigned char)id, 0);
}

// ---- 0x8008ADEC: script native for ACT_MixOff (one long, no push)
// NONMATCHING: 90% third argument of fn_80083370 is the leftover r5 in the target; logic verified
extern "C" char* fn_8008ADEC(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long id = fn_8007E2C0();
    fn_80083370((char*)a, (unsigned char)id, 0);
    return pc + 4;
}

// ---- 0x8008AEC8: ACT_MixChannelAdd_C(ACT*, long, long) - tail call to fn_80083274 with add flag 1
void ACT_MixChannelAdd_C(ACT* a, long x, long y) {
    fn_80083274(a, (unsigned char)x, (unsigned short)y, 1);
}

// ---- 0x8008AED8: script native for ACT_MixChannelAdd (two longs, no push)
// NONMATCHING: 92% resolve-prologue and tail schedule; logic verified
extern "C" char* fn_8008AED8(char* pc) {
    ACT_MIX_RESOLVE_PENDING();
    ACT* a;
    ACT_MIX_DEQUEUE(a);
    long y = fn_8007E2C0();
    long x = fn_8007E2C0();
    fn_80083274(a, (unsigned char)x, (unsigned short)y, 1);
    return pc + 4;
}
