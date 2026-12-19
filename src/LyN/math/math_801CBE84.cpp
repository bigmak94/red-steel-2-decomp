// SLib (sound library, LyN engine), functions 0x801CBE84-0x801CDF08 (packet D0298).
// SLib_set_instance: vptr +0x00, SLib* +0x04, flags +0x08, data (SLib_set_data*) +0x0C, mode word +0x14,
// volume +0x78, pan +0x44, aux send words +0x94..+0xA0, routing copy +0x19C, child +0x230, child array +0x234
// (count from fn_801CF12C), users +0x238 (32), childIndex +0x2B8, chance arrays +0x2C0 / +0x2C4, time-stamp list
// +0x2CC, pending duration sum +0x2D0, calc offset +0x2E0 / user +0x2E4.
// SLib_set_data: type (u16) +0x04 (3 = valid), kind +0x10, count +0x14, children +0x18, records (stride 0x18:
// +0 base, +4, +8 base delay, +0xC spread, +0x10 length, +0x14 flags) +0x1C, inserts +0x4C (32), aux sends +0xCC (4),
// flags +0x2C, index +0x34, float array +0x3C, play counter short +0xE2 / +0xE4, state +0xE8, handle +0xEC.
// Virtual calls go through small classes with filler virtuals (slot N at vtable +8+4N): SLib_inst_v_, SLib_list_, ...
// The time-stamp free list (lbl_8054E020) is a singly linked list through +0x0C of 0x10-byte nodes.
#include "LyN/lyn.h"

#define RD(T, p, o) (*(T*)((char*)(p) + (o)))

// The set data block of an instance: null unless the type is the valid marker 3 (a macro: an inline function
// with an early exit would not be inlined by the target compiler).
#define SLibDataOf(self) ((char*)((RD(unsigned short, RD(void*, (self), 0x0C), 0x04) == 3) ? RD(void*, (self), 0x0C) : 0))

extern char lbl_804A807C[0x480];                 // engine heap (K3D heap manager)
extern void* lbl_8054E000;                       // shared fallback file played for an empty set slot (+0x10 length)
extern void* lbl_8054E004;                       // global SLib object pointer
extern void* lbl_8054E020;                       // free list of time stamps
extern float lbl_8054F060;                       // 0.0f
extern float lbl_8054F078;                       // 1.0f
extern float lbl_8054F0DC;                       // 0.5f
extern float lbl_8054F258;                       // scale of the chance / delay terms
extern float lbl_8054F320;                       // threshold of the chance search (fn_801CD610)
extern char lbl_804BFD6C[0x10];                 // SLib set-level chain tables (big: lis/addi addressing)
extern char lbl_804BFD94[0x10];

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_800258C0(void*, unsigned long, unsigned long, unsigned long);
extern "C" void fn_80025120(void*);
extern "C" unsigned long* fn_80025A9C(void* table, unsigned long key, unsigned long zero);
extern "C" void fn_80025B18(void* table, unsigned long key, unsigned long* v);
extern "C" void fn_80025C5C(void* table, unsigned long key);
extern "C" unsigned long fn_801EBC18(unsigned long h);
extern "C" unsigned long fn_801EBC70(unsigned long h, long* a, unsigned long* b);
extern "C" void* fn_80097208(void* h, long zero);
extern "C" unsigned long fn_80035C10(void* p, unsigned long n);
extern "C" float fGetfVolFromiVol__4SLibFl(long v);
extern "C" float fn_80016250(float x);
extern "C" float fn_800279B0(void);
extern "C" float f32_RandInter__Fff(float lo, float hi);
extern "C" void CalcVolume__13SLib_instanceFPlll(long* out, long a, long b);
extern "C" void Stop__13SLib_instanceFv(void* self);
extern "C" void Pause__13SLib_instanceFUl(void* self, unsigned long p);
extern "C" void Unpause__13SLib_instanceFUl(void* self, unsigned long p);
extern "C" void Play__13SLib_instanceFUl(void* self, unsigned long p);
extern "C" void Update__13SLib_instanceFPC4SLib(void* self, const void* sl);
extern "C" void RqState__13SLib_instanceFQ213SLib_instance16te_InstanceState(void* self, long s);
extern "C" void ResolveRqState__13SLib_instanceFv(void* self);
extern "C" void DetachOneChild__13SLib_instanceFP13SLib_instance(void* self, void* child);
extern "C" void AttachOneChild__13SLib_instanceCFP13SLib_instance(const void* self, void* child);
extern "C" void CopyChannelTable__13SLib_instanceFPCQ213SLib_instance14tt_ChannelItemUl(void* self, const void* t, unsigned long n);
extern "C" void SetPriority__13SLib_instanceFUs(void* self, unsigned short p);
extern "C" long i_GetAuxSend__17SLib_set_instanceFlPC13SLib_aux_send(void* self, long idx, const void* ov);
extern "C" void* po_GetGroup__12SLib_routingCFl(const void* routing, long g);
extern "C" void RegisterGroupUsage__12SLib_routingFl(void* routing, long g);
extern "C" unsigned long u32_GetDataBufferSize__9SLib_waveFv(const void* wave);
extern "C" void fn_801D2068(const void* wave, unsigned long* out);
extern "C" void DestroyChildCallback__17SLib_set_instanceFPC13SLib_instanceUl(void* self, const void* child, unsigned long n);
extern "C" void SeqSorted_Initialize__17SLib_set_instanceFv(void* self);
extern "C" void SeqSorted_StopDeferred__17SLib_set_instanceFv(void* self);
extern "C" void SeqSorted_StopImmediate__17SLib_set_instanceFv(void* self);
extern "C" void SeqSorted_Update__17SLib_set_instanceFv(void* self);
extern "C" void SeqRandom_StopDeferred__17SLib_set_instanceFv(void* self);
extern "C" void SeqRandom_StopImmediate__17SLib_set_instanceFv(void* self);
extern "C" void SeqRandom_Update__17SLib_set_instanceFv(void* self);
extern "C" void __ct__8SLib_smpFv(void* self);
extern "C" unsigned long fn_801CF12C(const void* self);
extern "C" void fn_801C6FE8(void* self, long s);
extern "C" void fn_801C6F48(void* child, float delay);
extern "C" void fn_801C5938(void* self);
extern "C" void fn_801C50C4(void* self, const void* sl);
extern "C" void* fn_801C88E8(void* sl, const void* file, unsigned long flags, const void* cb, void* user, long zero);
extern "C" void* fn_801BCC30(void* sl);
extern "C" void fn_801CB754(void* self);
extern "C" void fn_801CCDFC(void* self, void* dst);
extern "C" void fn_801CD714(void* self);
extern "C" void fn_801CD794(void* self);
extern "C" void fn_801CD898(void* self);
extern "C" long fn_801CBF84(void* self);
extern "C" long fn_801CD610(void* self, float* arr, unsigned long start, unsigned long n);
extern "C" void fn_801CBED0(void* self, long n, const void* s);
extern "C" void fn_801D920C(void* self);
extern "C" void fn_801D8DF0(void* self);
extern "C" void fn_801D8178(void* self);
extern "C" void fn_801D7B1C(void* self);
extern "C" void fn_801D9728(void* self);
extern "C" void fn_801D70CC(void* self);
extern "C" void fn_801EB940(void* self);
extern "C" void fn_801D9B08(void* self);
extern "C" void fn_801D9534(void* self);
extern "C" void fn_801D7810(void* self);
extern "C" void fn_801EB670(void* self);
extern "C" void fn_801EB8B0(void* self, void* dst);
extern "C" long fn_80091ED0(const void* child);
extern "C" long fn_801B7A9C(const void* child);

class SLib_set {
public:
    float f_GetFileDelay(unsigned long i) const;
    char p0[0x1C];
    char* records;                                   // +0x1C, stride 0x18
};

// The sample format object of a wave (+0x3C): virtual slot 1 (vtable +0xC) returns the block size in samples.
class SLib_sample_fmt {
public:
    virtual void v0();
    virtual unsigned long u32_GetBlockSize();
};

// Insert user (+0x238 array of the instance): flags word +0x04, virtual slot 1 (vtable +0xC) is the notification.
class SLib_user_ {
public:
    virtual void v0();
    virtual void Notify(long n, const void* inst, const void* s);
    unsigned long flags;
};
struct SLib_set_data_ { char p0[0x4C]; void* inserts[32]; unsigned long* sends[4]; };
struct SLib_set_inst_ { char p0[0x5C]; unsigned long sendLevels[4]; char p6C[0x238 - 0x6C]; SLib_user_* users[32]; };

// An SLib instance seen through its vtable (slot N at vtable +8+4N): +0x18 slot 4, +0x38 slot 12 (update with the
// SLib), +0x50 slot 18 (virtualize), +0x70 slot 26 (destroy).
class SLib_inst_v_ {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Slot4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11();
    virtual void Update(const void* sl);
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void Virtualize(unsigned long on);
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void Destroy();
};

// Routing group (aux send objects at +0x14) and the aux send levels of an instance (+0x94).
struct SLib_group_ { char p0[0x14]; void* aux[4]; };
struct SLib_aux_inst_ { char p0[0x94]; long aux[4]; };

// Instance list of the SLib (fn_80097208): virtual slot 1 (vtable +0xC) count, slot 2 (+0x10) element i.
class SLib_list_ {
public:
    virtual void v0();
    virtual unsigned long Count();
    virtual void* Get(unsigned long i);
};

class SLib_set_instance {
public:
    struct tt_TimeStamp { unsigned long start; unsigned long w4; unsigned long w8; tt_TimeStamp* next; };

    void PrivPause(unsigned long p);
    void PrivUnpause(unsigned long p);
    tt_TimeStamp* NewTimeStamp();
    void DeleteTimeStamp(tt_TimeStamp* ts);
    void* po_PlayFileRq(unsigned long idx);
};

// 0x801CBE84: clamps a short in place to [lo, hi] with mask arithmetic (no branches in the target).
template <class T> void SLib_Clamp(T& v, T lo, T hi);
template <> void SLib_Clamp<short>(short& v, short lo, short hi) {
    int m1 = (int)(short)(v - lo) >> 16;
    unsigned short k1 = (unsigned short)m1;
    short a = (short)((k1 & lo) | (v & ~k1));
    int m2 = (int)(short)(hi - a) >> 16;
    unsigned short k2 = (unsigned short)m2;
    v = (short)((k2 & hi) | (a & ~k2));
}

// 0x801CBED0: calls the vcall slot 1 of every insert user whose flag word has the bit (1 << n) set.
extern "C" void fn_801CBED0(void* self, long n, const void* s) {
    unsigned long mask;
    SLib_set_data_* d;
    d = (SLib_set_data_*)SLibDataOf(self);
    mask = 1UL << n;
    for (unsigned long i = 0; i < 0x20; i++) {
        if (!d->inserts[i]) break;
        SLib_user_* user = ((SLib_set_inst_*)self)->users[i];
        if (user && (mask & user->flags)) {
            user->Notify(n, self, s);
        }
    }
}

// 0x801CBF84: advances the play counter and picks the next child to play (state 2..4 or 5).
extern "C" long fn_801CBF84(void* self) {
    char* d = SLibDataOf(self);
    RD(short, self, 0x2C8) = ++RD(short, d, 0xE6);
    RD(short, d, 0xE4)++;
    unsigned long mode = RD(unsigned long, d, 0xE8);
    if (mode != 5 && RD(short, d, 0xE2) >= RD(short, d, 0xE4)) return 1;
    SLib_inst_v_* best = (SLib_inst_v_*)self;
    switch (mode) {
    case 2:
    case 3:
    case 4: {
        SLib_list_* list = (SLib_list_*)fn_80097208(lbl_8054E004, 0);
        for (unsigned long i = 0; i < list->Count(); i++) {
            void* c = list->Get(i);
            if (!(RD(unsigned long, c, 0x08) & 0x04000000UL) && RD(void*, c, 0x0C) == RD(void*, self, 0x0C) && fn_80091ED0(c) != 0) {
                short s2 = RD(short, c, 0x2C8);
                if (s2 != 0) {
                    switch (RD(unsigned long, d, 0xE8)) {
                    case 2:
                        if (s2 < RD(short, best, 0x2C8)) best = (SLib_inst_v_*)c;
                        break;
                    case 3:
                        if (RD(long, c, 0x1E4) < RD(long, best, 0x1E4)) best = (SLib_inst_v_*)c;
                        break;
                    case 4:
                        if (RD(short, c, 0x198) < RD(short, best, 0x198)) best = (SLib_inst_v_*)c;
                        break;
                    }
                }
            }
        }
        if (best == 0 || best == self) {
            RD(short, d, 0xE4)--;
            return 0;
        }
        RqState__13SLib_instanceFQ213SLib_instance16te_InstanceState(best, 2);
        best->Slot4();
        fn_801CD898(best);
        return 1;
    }
    case 5: {
        unsigned long keyUses;
        unsigned long setUses;
        unsigned long key;
        long cnt;
        unsigned long total;
        keyUses = 0;
        setUses = 0;
        total = fn_801EBC70(RD(unsigned long, d, 0xEC), &cnt, &key);
        if (total == 0 || cnt == 0) return 1;
        unsigned long* pk = fn_80025A9C(&lbl_804BFD94, key, 0);
        unsigned long* ps = fn_80025A9C(&lbl_804BFD6C, RD(unsigned long, d, 0xEC), 0);
        if (pk) keyUses = *pk;
        keyUses += 1;
        if (ps) setUses = *ps;
        setUses += 1;
        if (total >= setUses && (unsigned long)cnt >= keyUses) {
            if (keyUses != 0) fn_80025B18(&lbl_804BFD94, key, &keyUses);
            if (setUses != 0) fn_80025B18(&lbl_804BFD6C, RD(unsigned long, d, 0xEC), &setUses);
            return 1;
        }
        unsigned long k;
        SLib_list_* list = (SLib_list_*)fn_80097208(lbl_8054E004, 0);
        k = key;
        for (unsigned long i = 0; i < list->Count(); i++) {
            void* c = list->Get(i);
            if (RD(unsigned long, c, 0x08) & 0x04000000UL) continue;
            // the data test is written out (a const view) so that the later SLibDataOf(c) is recomputed as in the target
            if (!((RD(unsigned short, RD(const char*, c, 0x0C), 0x04) == 3) ? RD(const char*, c, 0x0C) : 0)) continue;
            unsigned long h = fn_801EBC18(RD(unsigned long, SLibDataOf(c), 0xEC));
            if (h != k) {
                if (RD(unsigned long, SLibDataOf(c), 0xEC) != RD(unsigned long, SLibDataOf(best), 0xEC)) continue;
            }
            if (fn_80091ED0(c) == 0) continue;
            short s2 = RD(short, c, 0x2C8);
            if (s2 == 0) continue;
            if (RD(short, c, 0x198) < RD(short, best, 0x198)) best = (SLib_inst_v_*)c;
            else if (s2 < RD(short, best, 0x2C8)) best = (SLib_inst_v_*)c;
        }
        if (best == 0 || best == self) {
            RD(short, d, 0xE4)--;
            return 0;
        }
        if (keyUses != 0) fn_80025B18(&lbl_804BFD94, key, &keyUses);
        if (setUses != 0) fn_80025B18(&lbl_804BFD6C, RD(unsigned long, d, 0xEC), &setUses);
        RqState__13SLib_instanceFQ213SLib_instance16te_InstanceState(best, 2);
        best->Slot4();
        fn_801CD898(best);
        return 1;
    }
    }
    return 0;
}

// 0x801CC424: two set-level chains initialised with the same arguments.
extern "C" void fn_801CC424() {
    fn_800258C0(&lbl_804BFD6C, 4, 10, 0);
    fn_800258C0(&lbl_804BFD94, 4, 10, 0);
}

// 0x801CC470: the matching teardown of the two chains.
extern "C" void fn_801CC470() {
    fn_80025120(&lbl_804BFD6C);
    fn_80025120(&lbl_804BFD94);
}

// 0x801CC4A4: play state machine of the set (switch on the kind, jumptable_8044F7A0).
extern "C" void fn_801CC4A4(void* self) {
    char* d = SLibDataOf(self);
    unsigned long n;
    if (RD(unsigned long, d, 0x14) == 0) return;
    if (RD(void*, self, 0x230)) {
        fn_801CD714(self);
        DetachOneChild__13SLib_instanceFP13SLib_instance(self, RD(void*, self, 0x230));
        RD(void*, self, 0x230) = 0;
    } else if (RD(void*, self, 0x234)) {
        for (unsigned long i = 0; i < fn_801CF12C(self); i++) {
            if (RD(void**, self, 0x234)[i]) {
                fn_801CD714(self);
                DetachOneChild__13SLib_instanceFP13SLib_instance(self, RD(void**, self, 0x234)[i]);
                RD(void**, self, 0x234)[i] = 0;
            }
        }
    }
    if (RD(short, d, 0xE2) != 0) {
        if (fn_801CBF84(self) == 0) return;
    }
    RD(unsigned long, self, 0x44) = RD(unsigned long, d, 0x40) + fn_80035C10(RD(void*, d, 0x48), RD(unsigned long, d, 0x44) + 1);
    for (long i = 0; i < 4; i++) {
        if (((SLib_set_data_*)d)->sends[i]) {
            ((SLib_set_inst_*)self)->sendLevels[i] = 0;
            if (*((SLib_set_data_*)d)->sends[i] & 2) {
                RD(unsigned long, self, 0x8) |= (0x40000 >> i);
            } else {
                RD(unsigned long, self, 0x8) &= ~(unsigned long)(0x40000 >> i);
            }
        }
    }
    SLib_set_instance* inst = (SLib_set_instance*)self;
    switch (RD(unsigned long, d, 0x10)) {
    case 2:
        fn_801D9728(self);
        if (RD(unsigned long, d, 0x28) == 0xFFFFFFFFUL) RD(unsigned long, self, 0x10) = 1;
        break;
    case 3:
        fn_801D70CC(self);
        if (RD(unsigned long, d, 0x28) == 0xFFFFFFFFUL) RD(unsigned long, self, 0x10) = 1;
        break;
    case 8:
        fn_801EB940(self);
        Play__13SLib_instanceFUl(self, RD(unsigned long, self, 0x10));
        fn_801CBED0(self, 4, 0);
        return;
    case 5:
        SeqSorted_Initialize__17SLib_set_instanceFv(self);
        if (RD(unsigned long, d, 0x28) == 0xFFFFFFFFUL) RD(unsigned long, self, 0x10) = 1;
        break;
    case 6:
        fn_801D9B08(self);
        if (RD(unsigned long, d, 0x28) == 0xFFFFFFFFUL) RD(unsigned long, self, 0x10) = 1;
        break;
    case 4:
        if (RD(void*, self, 0x234) == 0) {
            RD(void*, self, 0x234) = fn_8001CBD8(lbl_804A807C, RD(unsigned long, d, 0x14) * 4);
            memset(RD(void*, self, 0x234), 0, RD(unsigned long, d, 0x14) * 4);
        }
        for (n = 0; n < RD(unsigned long, d, 0x14); n++) {
            if (!(RD(float*, d, 0x3C)[n] < f32_RandInter__Fff(lbl_8054F060, lbl_8054F258))) {
                RD(unsigned long, self, 0x2B8) = n;
                RD(void**, self, 0x234)[n] = inst->po_PlayFileRq(n);
            }
        }
        Play__13SLib_instanceFUl(self, RD(unsigned long, self, 0x10));
        fn_801CBED0(self, 4, 0);
        fn_801CB754(self);
        return;
    case 0:
        RD(unsigned long, self, 0x2B8) = RD(unsigned long, d, 0x34);
        if ((RD(void**, self, 0x230) = (void**)inst->po_PlayFileRq(RD(unsigned long, d, 0x34))) == 0) return;
        RD(unsigned long, self, 0x10) = RD(unsigned long, RD(void*, self, 0x230), 0x10);
        if (++RD(unsigned long, d, 0x34) >= RD(unsigned long, d, 0x14)) RD(unsigned long, d, 0x34) = 0;
        break;
    case 7:
        RD(unsigned long, self, 0x2B8) = (unsigned long)fn_801BCC30(lbl_8054E004);
        if ((RD(void**, self, 0x230) = (void**)inst->po_PlayFileRq(RD(unsigned long, self, 0x2B8))) == 0) return;
        RD(unsigned long, self, 0x10) = RD(unsigned long, RD(void*, self, 0x230), 0x10);
        break;
    case 1: {
        RD(unsigned long, self, 0x2B8) = RD(unsigned long, d, 0x34);
        if ((RD(void**, self, 0x230) = (void**)inst->po_PlayFileRq(RD(unsigned long, d, 0x34))) == 0) return;
        RD(unsigned long, self, 0x10) = RD(unsigned long, RD(void*, self, 0x230), 0x10);
        if (RD(unsigned long, d, 0x2C) & 6) {
            RD(float*, d, 0x3C)[RD(unsigned long, d, 0x34)] = lbl_8054F060;
        }
        unsigned long r = fn_801CD610(self, RD(float*, d, 0x3C), 0, RD(unsigned long, d, 0x14));
        if (r == 0xFFFFFFFFUL) {
            for (unsigned long k = 0; k < RD(unsigned long, d, 0x14); k++) {
                RD(float*, d, 0x3C)[k] = RD(float, RD(char*, d, 0x1C) + k * 0x18, 4);
            }
            if (RD(unsigned long, d, 0x2C) & 6) {
                RD(float*, d, 0x3C)[RD(unsigned long, d, 0x34)] = lbl_8054F060;
            }
            r = fn_801CD610(self, RD(float*, d, 0x3C), 0, RD(unsigned long, d, 0x14));
        }
        if (RD(unsigned long, d, 0x2C) & 2) {
            RD(float*, d, 0x3C)[RD(unsigned long, d, 0x34)] = RD(float, RD(char*, d, 0x1C) + RD(unsigned long, d, 0x34) * 0x18, 4);
        }
        RD(unsigned long, d, 0x34) = r;
        break;
    }
    default:
        return;
    }
    Play__13SLib_instanceFUl(self, RD(unsigned long, self, 0x10));
    fn_801CBED0(self, 4, 0);
    fn_801CB754(self);
}

// 0x801CC97C: stop. Clears the 0x194 float, then the kind-specific stop (jumptable_8044F7C4).
extern "C" void fn_801CC97C(void* self) {
    RD(float, self, 0x194) = lbl_8054F060;
    if (RD(long, self, 0x14) == 3) return;
    if (RD(volatile long, self, 0x14) == 2) return;   // the target re-reads the state word
    fn_801C6FE8(self, 3);
    char* d = SLibDataOf(self);
    unsigned long kind = RD(unsigned long, d, 0x10);
    switch (kind) {

    case 2:
        if (RD(unsigned long, d, 0x2C) & 0x100) fn_801D920C(self);
        else fn_801D8DF0(self);
        break;
    case 8:
        __ct__8SLib_smpFv(self);
        break;
    case 3:
        if (RD(unsigned long, d, 0x2C) & 0x100) fn_801D8178(self);
        else fn_801D7B1C(self);
        break;
    case 5:
        if (RD(unsigned long, d, 0x2C) & 0x100) SeqSorted_StopDeferred__17SLib_set_instanceFv(self);
        else SeqSorted_StopImmediate__17SLib_set_instanceFv(self);
        break;
    case 6:
        if (RD(unsigned long, d, 0x2C) & 0x100) SeqRandom_StopDeferred__17SLib_set_instanceFv(self);
        else SeqRandom_StopImmediate__17SLib_set_instanceFv(self);
        break;
    case 0:
    case 1:
    case 7:
        if (RD(void*, self, 0x230)) RqState__13SLib_instanceFQ213SLib_instance16te_InstanceState(RD(void*, self, 0x230), 2);
        break;
    case 4:
        if (RD(void*, self, 0x234)) {
            for (unsigned long i = 0; i < fn_801CF12C(self); i++) {
                void* c = RD(void*, RD(void*, self, 0x234), i * 4);
                if (c) RqState__13SLib_instanceFQ213SLib_instance16te_InstanceState(c, 2);
            }
        }
        break;
    }
    fn_801CBED0(self, 2, 0);
}

// 0x801CCB2C: pauses the active child, or every non-empty child of the set.
void SLib_set_instance::PrivPause(unsigned long p) {
    void* child = RD(void*, this, 0x230);
    if (child) {
        Pause__13SLib_instanceFUl(child, p);
        return;
    }
    if (RD(void*, this, 0x234)) {
        for (unsigned long i = 0; i < fn_801CF12C(this); i++) {
            if (RD(void**, this, 0x234)[i]) Pause__13SLib_instanceFUl(RD(void**, this, 0x234)[i], p);
        }
    }
}

// 0x801CCBB8: resumes the active child, or every non-empty child of the set.
void SLib_set_instance::PrivUnpause(unsigned long p) {
    void* child = RD(void*, this, 0x230);
    if (child) {
        Unpause__13SLib_instanceFUl(child, p);
        return;
    }
    if (RD(void*, this, 0x234)) {
        for (unsigned long i = 0; i < fn_801CF12C(this); i++) {
            if (RD(void**, this, 0x234)[i]) Unpause__13SLib_instanceFUl(RD(void**, this, 0x234)[i], p);
        }
    }
}

// 0x801CCC44: first playing state of the child (or of the children); bit 0 for kinds 5 / 6.
extern "C" long fn_801CCC44(void* self) {
    void* child = RD(void*, self, 0x230);
    if (child) {
        char* data = SLibDataOf(self);
        long r = fn_80091ED0(child);
        if (RD(long, self, 0x14) == 1) {
            unsigned long k = RD(unsigned long, data, 0x10);
            if (k == 5) return r | 1;
            if (k == 6) return r | 1;
        }
        return r;
    }
    if (RD(void*, self, 0x234)) {
        unsigned long off;
        unsigned long i = 0;
        for (off = 0; i < fn_801CF12C(self); i++, off += 4) {
            void* c = RD(void*, RD(void*, self, 0x234), off);
            if (c) {
                long r = fn_80091ED0(c);
                if (r) return r;
            }
        }
    }
    return 0;
}

// 0x801CCD20: the same as fn_801CCC44 with the running test (fn_801B7A9C) instead of the playing one.
extern "C" long fn_801CCD20(const void* self) {
    void* child = RD(void*, self, 0x230);
    if (child) {
        char* data = SLibDataOf(self);
        long r = fn_801B7A9C(child);
        if (RD(long, self, 0x14) == 1) {
            unsigned long k = RD(unsigned long, data, 0x10);
            if (k == 5) return r | 1;
            if (k == 6) return r | 1;
        }
        return r;
    }
    if (RD(void*, self, 0x234)) {
        unsigned long off;
        unsigned long i = 0;
        for (off = 0; i < fn_801CF12C(self); i++, off += 4) {
            void* c = RD(void*, RD(void*, self, 0x234), off);
            if (c) {
                long r = fn_801B7A9C(c);
                if (r) return r;
            }
        }
    }
    return 0;
}

// 0x801CCDFC: copies the instance state of self into dst (the child instance of the set).
extern "C" void fn_801CCDFC(void* self, void* dst) {
    if (!dst) return;
    RD(unsigned long, dst, 0x1E4) = RD(unsigned long, self, 0x1E4);
    RD(unsigned long, dst, 0x78) = RD(unsigned long, self, 0x78);
    char* d = SLibDataOf(self);
    unsigned long kind = RD(unsigned long, d, 0x10);
    if (!(kind - 4 <= 3) && kind > 1) {
        if (kind == 8) {
            fn_801EB8B0(self, dst);
            unsigned short idx = RD(unsigned short, self, 0x2D6);
            if (idx != 0xFFFF) {
                char* rec = RD(char*, d, 0x1C) + idx * 0x18;
                RD(long, dst, 0x78) += (long)(lbl_8054F258 * RD(float, rec, 0x10) + lbl_8054F0DC);
            }
        }
    } else {
        unsigned long idx = RD(unsigned long, self, 0x2B8);
        if (idx != 0xFFFFFFFFUL) {
            char* rec = RD(char*, d, 0x1C) + idx * 0x18;
            RD(long, dst, 0x78) += (long)(lbl_8054F258 * RD(float, rec, 0x10) + lbl_8054F0DC);
        }
    }
    RD(unsigned long, dst, 0x7C) = RD(unsigned long, self, 0x7C);
    RD(float, dst, 0xA4) = RD(float, self, 0xA4);
    RD(float, dst, 0xA8) = RD(float, self, 0xA8);
    RD(float, dst, 0xAC) = RD(float, self, 0xAC);
    RD(float, dst, 0xB0) = RD(float, self, 0xB0);
    RD(float, dst, 0xB4) = RD(float, self, 0xB4);
    memcpy((char*)dst + 0x80, (char*)self + 0x80, 0x14);
    memcpy((char*)dst + 0x94, (char*)self + 0x94, 0x10);
    if (RD(void*, self, 0x224)) {
        CopyChannelTable__13SLib_instanceFPCQ213SLib_instance14tt_ChannelItemUl(dst, RD(void*, self, 0x224), RD(unsigned long, self, 0x220));
    }
    short sp8 = (short)(RD(short, self, 0x198) & ~0x1000);
    SLib_Clamp<short>(sp8, 0, 0x100);
    if (RD(short, dst, 0x198) != sp8) {
        SetPriority__13SLib_instanceFUs(dst, (unsigned short)sp8);
    }
    RD(unsigned long, dst, 0x44) = RD(unsigned long, self, 0x44);
    RD(float, dst, 0x6C) = RD(float, self, 0x6C);
    RD(float, dst, 0x70) = RD(float, self, 0x70);
    RD(float, dst, 0x74) = RD(float, self, 0x74);
    memcpy((char*)dst + 0x48, (char*)self + 0x48, 0x14);
    memcpy((char*)dst + 0x5C, (char*)self + 0x5C, 0x10);
    RD(unsigned long, dst, 0x19C) = RD(unsigned long, self, 0x19C);
    unsigned long sf = RD(unsigned long, self, 0x8) & 0x20000000UL;
    if ((RD(unsigned long, dst, 0x8) & 0x20000000UL) != sf) {
        ((SLib_inst_v_*)dst)->Virtualize(sf != 0);
    }
    RD(unsigned long, dst, 0x8) &= 0xF76040FEUL;
    RD(unsigned long, dst, 0x8) |= RD(unsigned long, self, 0x8) & 0x089FBF01UL;
    RD(unsigned long, dst, 0x8) |= 0x200000UL;
}

// 0x801CD064: applies the set's volume / priority, groups the aux sends, copies the state to the child (or to
// every child), then refreshes the volume and the calc offset.
extern "C" void fn_801CD064(void* self, const void* sl) {
    char* d = SLibDataOf(self);
    fn_801CBED0(self, 1, sl);
    if (RD(float, d, 0xDC) != lbl_8054F060) {
        float fv = fGetfVolFromiVol__4SLibFl(RD(long, self, 0x1E4));
        short e0 = RD(short, d, 0xE0);
        float b = RD(float, d, 0xDC) * (fv - lbl_8054F078) + lbl_8054F078;
        float prod = b * (float)e0;
        long v = (long)(lbl_8054F0DC + prod);
        short sp8 = (short)v;
        SLib_Clamp<short>(sp8, 0, 0x100);
        sp8 = (short)(sp8 | 0x1000);
        if (RD(short, self, 0x198) != sp8) {
            SetPriority__13SLib_instanceFUs(self, (unsigned short)sp8);
        }
    }
    long g = RD(long, d, 0xF0);
    RD(long, self, 0x19C) = g;
    char* group = (char*)po_GetGroup__12SLib_routingCFl(RD(void*, sl, 0xA3C), g);
    RegisterGroupUsage__12SLib_routingFl(RD(void*, sl, 0xA3C), RD(long, self, 0x19C));
    RD(unsigned long, self, 0x78) += RD(unsigned long, group, 0x8);
    for (long i = 0; i < 4; i++) {
        ((SLib_aux_inst_*)self)->aux[i] += i_GetAuxSend__17SLib_set_instanceFlPC13SLib_aux_send(self, i, ((SLib_group_*)group)->aux[i]);
    }
    fn_801C50C4(self, sl);
    if (RD(SLib_inst_v_*, self, 0x230)) {
        fn_801CCDFC(self, RD(SLib_inst_v_*, self, 0x230));
        RD(SLib_inst_v_*, self, 0x230)->Update(sl);
    } else if (RD(void*, self, 0x234)) {
        for (unsigned long i = 0; i < fn_801CF12C(self); i++) {
            if (RD(SLib_inst_v_**, self, 0x234)[i]) {
                RD(unsigned long, self, 0x2B8) = i;
                fn_801CCDFC(self, RD(SLib_inst_v_**, self, 0x234)[i]);
                RD(SLib_inst_v_**, self, 0x234)[i]->Update(sl);
            }
        }
    }
    long vol;
    CalcVolume__13SLib_instanceFPlll(&vol, RD(long, self, 0x78), RD(long, self, 0x44));
    long v = vol;
    if (RD(unsigned long, self, 0x8) & 0x20000000UL) {
        if (v >= RD(long, self, 0x2EC)) {
            RD(float, self, 0x2E8) = lbl_8054F060;
            ((SLib_inst_v_*)self)->Virtualize(0);
        }
    } else {
        if (v < RD(long, self, 0x2EC)) {
            if (RD(float, self, 0x2E8) != lbl_8054F060) {
                if (RD(float, self, 0x2E8) < fn_800279B0()) {
                    ((SLib_inst_v_*)self)->Virtualize(1);
                }
            } else {
                RD(float, self, 0x2E8) = lbl_8054F078 + fn_800279B0();
            }
        } else {
            RD(float, self, 0x2E8) = lbl_8054F060;
        }
    }
}

// 0x801CD328: sets / clears the virtualization flag (0x20000000) and forwards it to the child or the children.
extern "C" void fn_801CD328(void* self, unsigned long v) {
    void* sl = RD(void*, self, 0x4);
    if (!(RD(unsigned long, sl, 0x9E8) & 1)) return;
    unsigned long f = RD(unsigned long, self, 0x8) & 0x20000000UL;
    if (f && v) return;
    if (!f && !v) return;
    char* d = SLibDataOf(self);
    if (RD(unsigned long, d, 0x14) == 0) return;
    if (RD(SLib_inst_v_*, self, 0x230)) {
        RD(SLib_inst_v_*, self, 0x230)->Virtualize(v);
    } else if (RD(void*, self, 0x234)) {
        for (unsigned long i = 0; i < fn_801CF12C(self); i++) {
            if (RD(SLib_inst_v_**, self, 0x234)[i]) RD(SLib_inst_v_**, self, 0x234)[i]->Virtualize(v);
        }
    }
    if (v) {
        RD(unsigned long, self, 0x8) |= 0x20000000UL;
    } else {
        RD(unsigned long, self, 0x8) &= 0xDFFFFFFFUL;
    }
}

// 0x801CD454: per-frame update of the set: runs the kind-specific sequencer, detaches finished children and
// moves to the stop state (fn_801CD714) when the mode changes to 2.
extern "C" void fn_801CD454(void* self, const void* sl) {
    char* d;
    long mode;
    unsigned long i;
    long any;
    d = SLibDataOf(self);
    Update__13SLib_instanceFPC4SLib(self, sl);
    mode = RD(long, self, 0x14);
    if (RD(void*, self, 0x230) || RD(void*, self, 0x234)) {
        if (RD(void*, self, 0x230)) {
            switch (RD(unsigned long, d, 0x10)) {
            case 2: fn_801D9534(self); break;
            case 3: fn_801D7810(self); break;
            case 5: SeqSorted_Update__17SLib_set_instanceFv(self); break;
            case 6: SeqRandom_Update__17SLib_set_instanceFv(self); break;
            case 8: fn_801EB670(self); break;
            }
            if (RD(void*, self, 0x230) && fn_80091ED0(RD(void*, self, 0x230)) != 0) goto end;
        } else if (RD(void*, self, 0x234)) {
            any = 0;
            for (i = 0; i < fn_801CF12C(self); i++) {
                if (RD(void**, self, 0x234)[i]) {
                    if (fn_80091ED0(RD(void**, self, 0x234)[i]) != 0) {
                        any = 1;
                    } else {
                        DetachOneChild__13SLib_instanceFP13SLib_instance(self, RD(void**, self, 0x234)[i]);
                        RD(void**, self, 0x234)[i] = 0;
                    }
                }
            }
            if (any) goto end;
            fn_801C6FE8(self, 2);
            goto end;
        }
        fn_801C6FE8(self, 2);
        DetachOneChild__13SLib_instanceFP13SLib_instance(self, RD(void*, self, 0x230));
        RD(void*, self, 0x230) = 0;
    }
end:
    // the state word is re-read (it can change under the sound thread): a volatile read reproduces the reload
    if (mode != RD(long, self, 0x14) && RD(volatile long, self, 0x14) == 2) {
        fn_801CD714(self);
    }
}

// 0x801CD610: weighted pick over arr[start..n): the first index whose running sum passes a random threshold in
// [0, total], or -1 when the total is not above the threshold (fn_80016250 is the magnitude test).
extern "C" long fn_801CD610(void* self, float* arr, unsigned long start, unsigned long n) {
    (void)self;
    if (arr) {
        float total = lbl_8054F060;
        for (unsigned long k = start; k < n; k++) total += arr[k];
        float t = fn_80016250(total);
        if (t > lbl_8054F320) {
            float r = f32_RandInter__Fff(lbl_8054F060, total);
            float acc = arr[start];
            for (unsigned long i = start + 1; i <= n; i++) {
                if (acc > r) return (long)(i - 1);
                acc += arr[i];
            }
            if (acc > r) return n != 0 ? (long)(n - 1) : 0;
        }
    }
    return -1;
}

// 0x801CD714: stops the instance and, when the play counter is non-zero, decrements it (and fn_801CD794).
extern "C" void fn_801CD714(void* self) {
    Stop__13SLib_instanceFv(self);
    char* d = SLibDataOf(self);
    if (RD(short, d, 0xE2) != 0 && RD(short, self, 0x2C8) != 0) {
        RD(short, self, 0x2C8) = 0;
        if (RD(short, d, 0xE4) > 0) RD(short, d, 0xE4)--;
        fn_801CD794(self);
    }
}

// 0x801CD794: releases the table references of the current handle (state 5).
extern "C" void fn_801CD794(void* self) {
    char* d = SLibDataOf(self);
    if (RD(unsigned long, d, 0xE8) != 5) return;
    unsigned long h = fn_801EBC18(RD(unsigned long, d, 0xEC));
    unsigned long* p1 = fn_80025A9C(&lbl_804BFD94, h, 0);
    unsigned long* p2 = fn_80025A9C(&lbl_804BFD6C, RD(unsigned long, d, 0xEC), 0);
    if (p1) {
        unsigned long c = *p1 - 1;
        if (c != 0) {
            fn_80025B18(&lbl_804BFD94, h, &c);
        } else {
            fn_80025C5C(&lbl_804BFD94, h);
        }
    }
    if (p2) {
        unsigned long c = *p2 - 1;
        if (c != 0) {
            fn_80025B18(&lbl_804BFD6C, RD(unsigned long, d, 0xEC), &c);
        } else {
            fn_80025C5C(&lbl_804BFD6C, RD(unsigned long, d, 0xEC));
        }
    }
}

// 0x801CD898: stops the children and resolves their request state, then clears the selected child index.
extern "C" void fn_801CD898(void* self) {
    fn_801CD714(self);
    void* child = RD(void*, self, 0x230);
    if (child) {
        RqState__13SLib_instanceFQ213SLib_instance16te_InstanceState(child, 2);
        ResolveRqState__13SLib_instanceFv(RD(void*, self, 0x230));
    } else if (RD(void*, self, 0x234)) {
        unsigned long off;
        unsigned long i = 0;
        for (off = 0; i < fn_801CF12C(self); i++, off += 4) {
            if (RD(void*, RD(void*, self, 0x234), off)) {
                RqState__13SLib_instanceFQ213SLib_instance16te_InstanceState(RD(void*, RD(void*, self, 0x234), off), 2);
                ResolveRqState__13SLib_instanceFv(RD(void*, RD(void*, self, 0x234), off));
            }
        }
    }
    RD(long, self, 0x2B8) = -1;
}

// 0x801CD940: destroys the child (or every child) and frees the child array.
extern "C" void fn_801CD940(void* self) {
    fn_801CD714(self);
    fn_801C5938(self);
    if (RD(SLib_inst_v_*, self, 0x230)) {
        DetachOneChild__13SLib_instanceFP13SLib_instance(self, RD(SLib_inst_v_*, self, 0x230));
        RD(SLib_inst_v_*, self, 0x230)->Destroy();
        RD(void*, self, 0x230) = 0;
    } else if (RD(void*, self, 0x234)) {
        for (unsigned long i = 0; i < fn_801CF12C(self); i++) {
            if (RD(SLib_inst_v_**, self, 0x234)[i]) {
                DetachOneChild__13SLib_instanceFP13SLib_instance(self, RD(SLib_inst_v_**, self, 0x234)[i]);
                RD(SLib_inst_v_**, self, 0x234)[i]->Destroy();
                RD(SLib_inst_v_**, self, 0x234)[i] = 0;
            }
        }
        fn_800403C4(lbl_804A807C, RD(void*, self, 0x234));
        RD(void*, self, 0x234) = 0;
    }
}

// 0x801CDA2C: starts play request idx of the set: creates an instance of the slot's file (fn_801C88E8; an
// empty slot plays the shared fallback file lbl_8054E000 for the record's base time), attaches it and sets its delay.
void* SLib_set_instance::po_PlayFileRq(unsigned long idx) {
    char* d = SLibDataOf(this);
    unsigned long off;
    if (idx >= RD(unsigned long, d, 0x14)) return 0;
    off = idx * 0x18;
    float base = RD(float, RD(char*, d, 0x1C) + off, 0);
    float delay = ((SLib_set*)d)->f_GetFileDelay(idx);
    void* file = RD(void**, d, 0x18)[idx];
    if (!file) {
        // no file in this slot: play the shared fallback file, whose length (+0x10) is the record's base time
        file = lbl_8054E000;
        RD(float, file, 0x10) = base;
    }
    unsigned long flags = 0x62;
    unsigned long rf = RD(unsigned long, RD(char*, d, 0x1C) + off, 0x14);
    if (rf & 1) flags |= 8;
    if (rf & 2) flags |= 1;
    void* child = fn_801C88E8(RD(void*, this, 0x4), file, flags, (const void*)DestroyChildCallback__17SLib_set_instanceFPC13SLib_instanceUl, this, 0);
    if (!child) return 0;
    AttachOneChild__13SLib_instanceCFP13SLib_instance(this, child);
    fn_801C6F48(child, delay);
    return child;
}

// 0x801CDB64: a random delay for record i of the set (base +0x8 plus a random spread of +0xC either way, clamped at 0).
float SLib_set::f_GetFileDelay(unsigned long i) const {
    unsigned long off = i * 0x18;
    float spread = RD(float, records + off, 0xC);
    float v = f32_RandInter__Fff(-spread, spread) + RD(float, records + off, 0x8);
    if (v < lbl_8054F060) v = lbl_8054F060;
    return v;
}

// 0x801CDBCC: queues the timeline entries of wave idx (the child's wave, or the record's own wave) and starts a
// time stamp with their total duration. Durations are in samples: seconds * rate (+0x44) rounded, doubled, then
// truncated to a whole number of blocks (vslot 1 of the format object at +0x3C), times the channel count (+0x42).
extern "C" void fn_801CDBCC(void* self, unsigned long* queue, unsigned long idx, unsigned long* cnt, const void* wave) {
    char* d;
    unsigned long off;
    unsigned long len;
    unsigned long delay = 0;
    d = SLibDataOf(self);
    if (idx == 0xFFFFFFFFUL) return;
    if (idx >= RD(unsigned long, d, 0x14)) idx = RD(unsigned long, d, 0x14) - 1;
    if (!wave) {
        queue[*cnt * 2] = 0;
        queue[*cnt * 2 + 1] = 0;
    } else {
        off = idx * 4;
        if (RD(void*, RD(void*, d, 0x18), off)) {
            if (RD(float, RD(char*, d, 0x1C) + idx * 0x18, 0x8)) {
                float fd = ((SLib_set*)d)->f_GetFileDelay(idx);
                delay = (long)(RD(unsigned long, wave, 0x44) * fd + 0.5f);
                delay *= 2;
                delay /= RD(SLib_sample_fmt*, wave, 0x3C)->u32_GetBlockSize();
                delay *= RD(SLib_sample_fmt*, wave, 0x3C)->u32_GetBlockSize();
                if (delay != 0) {
                    queue[*cnt * 2] = 0;
                    queue[*cnt * 2 + 1] = delay * RD(unsigned short, wave, 0x42);
                    *cnt += 1;
                }
            }
            if (RD(unsigned short, RD(void*, RD(void*, d, 0x18), off), 0x4) == 2) {
                queue[*cnt * 2] = (unsigned long)RD(void*, RD(void*, d, 0x18), off);
                queue[*cnt * 2 + 1] = u32_GetDataBufferSize__9SLib_waveFv(RD(void*, RD(void*, RD(void*, d, 0x18), off), 0x8));
                len = RD(unsigned long, RD(void*, RD(void*, RD(void*, d, 0x18), off), 0x8), 0x64);
            } else {
                fn_801D2068(RD(void*, RD(void*, RD(void*, d, 0x18), off), 0x8), &queue[*cnt * 2] + 1);
                queue[*cnt * 2] = (unsigned long)RD(void*, RD(void*, d, 0x18), off);
                len = RD(unsigned long, RD(void*, RD(void*, RD(void*, d, 0x18), off), 0x8), 0x64);
            }
        } else {
            queue[*cnt * 2] = 0;
            float sec = RD(float, RD(char*, d, 0x1C) + idx * 0x18, 0);
            len = (long)(RD(unsigned long, wave, 0x44) * sec + 0.5f);
            len *= 2;
            len /= RD(SLib_sample_fmt*, wave, 0x3C)->u32_GetBlockSize();
            len *= RD(SLib_sample_fmt*, wave, 0x3C)->u32_GetBlockSize();
            queue[*cnt * 2 + 1] = len * RD(unsigned short, wave, 0x42);
        }
        SLib_set_instance* inst = (SLib_set_instance*)self;
        SLib_set_instance::tt_TimeStamp* ts = inst->NewTimeStamp();
        ts->next = RD(SLib_set_instance::tt_TimeStamp*, self, 0x2CC);
        RD(SLib_set_instance::tt_TimeStamp*, self, 0x2CC) = ts;
        ts->w8 = idx;
        ts->start = RD(unsigned long, self, 0x2D0);
        ts->w4 = len + delay;
        RD(unsigned long, self, 0x2D0) += ts->w4;
    }
    *cnt += 1;
}

// 0x801CDEBC: pops a time stamp off the free list (or allocates one from the heap) and clears its next link.
SLib_set_instance::tt_TimeStamp* SLib_set_instance::NewTimeStamp() {
    tt_TimeStamp* t;
    if (lbl_8054E020) {
        t = (tt_TimeStamp*)lbl_8054E020;
        lbl_8054E020 = t->next;
    } else {
        t = (tt_TimeStamp*)fn_8001CBD8(lbl_804A807C, 0x10);
    }
    t->next = 0;
    return t;
}

// 0x801CDF08: unlinks a time stamp from the set's list (head at +0x2CC) and pushes it on the free list.
void SLib_set_instance::DeleteTimeStamp(tt_TimeStamp* ts) {
    if (RD(tt_TimeStamp*, this, 0x2CC) == ts) {
        RD(tt_TimeStamp*, this, 0x2CC) = ts->next;
    }
    ts->next = (tt_TimeStamp*)lbl_8054E020;
    lbl_8054E020 = ts;
}
