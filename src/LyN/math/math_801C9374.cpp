// SLib prefetch / routing / group helpers (sound library), engine 0x801C9374-0x801CAC80, packet D0212.
// SLib_prefetch object: vptr +0x00, pending word +0x0C, pointer +0x10 (virtual call arg), record container +0x14
// (data pointer +0x14, element size +0x18, count +0x20). Container records: entry pointer at +0x04.
// Prefetch entry: u16 flags at +0x06 (bit 0 = queued), +0x08 / +0x0C words, +0x10 io pointer.
// SLib_routing object: group array (SLib_group, stride 0x2C) at +0x1100, active channel ids +0x2608 (words holding a u8,
// count +0x2604), descriptor pointers +0x2648 / +0x264C, handles +0x2650 / +0x2654; full layout in SLib_routing_x_ below.
#include "LyN/lyn.h"

#define RD(T, p, o) (*(T*)((char*)(p) + (o)))

extern char lbl_804A807C[0x480];                    // engine heap (K3D heap manager)
extern char lbl_804BF160[];                         // SLib_aux_send table (0xC bytes each, 0x100 entries)
extern void* lbl_8054DD80;                          // BIG object pointer used by LOA_Resolve
extern float lbl_8054F060;                          // 0.0f
extern float lbl_8054F078;                          // 1.0f
extern float lbl_8054FC88;                          // 0.04362
extern float lbl_8054FC8C;                          // 0.9962

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);          // alloc
extern "C" void fn_800403C4(void* heap, void* p);                      // free
extern "C" void* fn_80040290(void* heap, unsigned long size);          // alloc array
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size); // realloc
extern "C" void fn_80040488(void* heap, void* p);                      // free array
extern "C" void fn_800258C0(void* c, long elemSize, long cap, long flag);
extern "C" void fn_80025120(void* c);
extern "C" void fn_80025170(void* c);
extern "C" void fn_80025B18(void* c, void* value);
extern "C" void fn_80036CC0(void* dst, void* src);
extern "C" void fn_801E9C3C(void* self, void* p);
extern "C" void fn_801E98B0();
extern "C" void fn_800312A4(void* obj, void* slot, void* cb, long n, long flag);
extern "C" void* LOA_Resolve__FP3BIGUl(void* big, unsigned long flags);
template <class T> void SLib_Clamp(T& v, T lo, T hi);  // SLib_Clamp<long>(long&, long, long)
extern "C" void* __ct__13SLib_aux_sendFv(void* self);
extern "C" void __dt__13SLib_aux_sendFv(void* self, short flag);
extern "C" void Copy__13SLib_aux_sendFPC13SLib_aux_send(void* self, const void* src);
extern "C" void* po_Duplicate__13SLib_aux_sendCFv(const void* self);
extern "C" void Copy__10SLib_groupFPC10SLib_group(void* self, const void* src);
extern "C" void* __ct__10SLib_groupFv(void* self);
extern "C" void __dt__10SLib_groupFv(void* self, short flag);
extern "C" void __dla__15MEM_Allocator_SFPv(void* p);
extern "C" void __destroy_new_array3(void* arr, void* dtor, void* dla, long n);
extern "C" void* __construct_new_array(void* block, void* ctor, void* dtor, unsigned long size, unsigned long count);
extern "C" void __destroy_arr(void* p, void* dtor, unsigned long size, unsigned long count);
extern "C" void BeforeApply__13SLib_aux_slotFv(void* self);
extern "C" void FreeStorage__21SLib_prefetch_tt_DescFv(void* self);
extern "C" void PrefetchDestroy__12SLib_io_fileFv(void* self);
extern "C" void DestroyAll__13SLib_prefetchFv(void* self);
extern "C" void* pt_GetEntry__13SLib_prefetchCFUl(const void* self, unsigned long id);
extern "C" void BuildGroupConfigLookupTable__12SLib_routingFv(void* self);
extern "C" void Destroy__12SLib_routingFP4SLib(void* self, void* slib);
extern "C" float fGetfVolFromiVol__4SLibFl(long v);
extern "C" long iGetiVolFromfVol__4SLibFf(float v);
extern "C" long fn_801D3BB8(void* group, void* arg);

// ---- 0x801C9374: prefetch descriptor validity check (recursive over child descriptors)
extern "C" long fn_801C9374(void* self, char* d) {
    if (pt_GetEntry__13SLib_prefetchCFUl(self, RD(unsigned long, d, 0))) {
        unsigned short t = RD(unsigned short, d, 4);
        if (t == 2) {
            char* n = RD(char*, d, 8);
            if (n && RD(long, n, 0x14)) return 1;
            return 0;
        } else if (t == 3) {
            // downcast to the type-3 descriptor (children list +0x18, records +0x1C stride 0x18, count +0x14)
            char* d3 = (unsigned long)t == 3 ? d : 0;
            unsigned long i;
            for (i = 0; i < RD(unsigned long, d3, 0x14); i++) {
                bool used;
                if (RD(char**, d3, 0x18) && RD(char**, d3, 0x18)[i])
                    used = (RD(unsigned long, RD(char*, d3, 0x1C) + i * 0x18, 0x14) & 0xC) != 0;
                else
                    used = false;
                if (used) {
                    if (!fn_801C9374(self, RD(char**, d3, 0x18)[i])) return 0;
                }
            }
            return 1;
        } else if (t == 7) {
            // downcast to the type-7 descriptor (entries +0x14, count +0x10); only types 2 and 3 are checked
            char* d7 = (unsigned long)t == 7 ? d : 0;
            unsigned long i;
            for (i = 0; i < RD(unsigned long, d7, 0x10); i++) {
                char* e = RD(char**, d7, 0x14)[i];
                if ((unsigned long)(RD(unsigned short, e, 4) - 2) <= 1) {
                    if (!fn_801C9374(self, e)) return 0;
                }
            }
            return 1;
        }
    }
    return 0;
}

// ---- 0x801C94F4: SLib_prefetch::Reinit
struct SLib_prefetch_ {
    virtual void f0(); virtual void f1();
    virtual void Flush(void* p);  // vtable +0x10, called with the +0x10 pointer
    char pad04[8];
    unsigned long pending;        // +0x0C bytes queued
    void* current;                // +0x10
    struct {                      // +0x14 record container
        char* data;               // +0x14
        unsigned long stride;     // +0x18
        char pad[4];
        unsigned long count;      // +0x20
    } recs;
};
// NONMATCHING: 97.3% the record walk uses a pointer induction instead of base + offset (the target adds arr + off each
// iteration into r5 and reloads *slot through it); about 20 spellings tried; logic verified
extern "C" void Reinit__13SLib_prefetchFv(SLib_prefetch_* self) {
    self->Flush(self->current);
    unsigned long n = self->recs.count;
    char** arr = (char**)fn_80040290(lbl_804A807C, n << 2);
    unsigned long i;
    for (i = 0; i < n; i++) arr[i] = RD(char*, self->recs.data + i * self->recs.stride, 4);
    fn_80025170(&self->recs);
    unsigned long off;
    for (i = 0, off = 0; i < n; i++, off += 4) {
        char** slot = (char**)((char*)arr + off);
        char* e = *slot;
        if (!e) continue;
        if (RD(unsigned short, e, 6) & 1) {
            if (RD(void*, e, 0x10)) {
                fn_80025B18(&self->recs, *RD(void**, e, 0x10));
            } else {
                FreeStorage__21SLib_prefetch_tt_DescFv(e);
                fn_800403C4(lbl_804A807C, e);
            }
        } else if (RD(unsigned long, e, 0xC)) {
            self->pending -= RD(unsigned long, e, 8);
            if (RD(void*, *slot, 0x10) && RD(void*, RD(void*, *slot, 0x10), 8))
                PrefetchDestroy__12SLib_io_fileFv(RD(void*, RD(void*, *slot, 0x10), 8));
        } else {
            FreeStorage__21SLib_prefetch_tt_DescFv(e);
            fn_800403C4(lbl_804A807C, e);
        }
    }
    fn_80040488(lbl_804A807C, arr);
}

// ---- 0x801C9660: SLib_prefetch::b_Create
extern "C" long b_Create__13SLib_prefetchFv(void* self) {
    fn_800258C0((char*)self + 0x14, 4, 0x1F4, 1);
    return 1;
}

// ---- 0x801C9694: SLib_prefetch::Destroy
extern "C" void Destroy__13SLib_prefetchFv(void* self) {
    DestroyAll__13SLib_prefetchFv(self);
    fn_80025120((char*)self + 0x14);
}

// ---- 0x801C96C8: SLib_prefetch::u_GetStorageSize (const): min(d->u16_42 * 0x6000, d->+0x58)
extern "C" unsigned long u_GetStorageSize__13SLib_prefetchCFPC9SLib_file(const void* self, char* file) {
    char* d = RD(char*, file, 8);
    unsigned long r = 0;
    if (d) {
        unsigned long v = (unsigned long)RD(unsigned short, d, 0x42) * 0x6000;
        r = RD(unsigned long, d, 0x58);
        if (v < r) r = v;
    }
    return r;
}

// ---- 0x801C96F4: SLib_prefetch::u_GetPendingRequestCount (const)
extern "C" unsigned long u_GetPendingRequestCount__13SLib_prefetchCFv(const void* self) {
    unsigned long cnt = 0;
    unsigned long i;
    for (i = 0; i < RD(unsigned long, self, 0x20); i++) {
        char* e = RD(char*, RD(char*, self, 0x14) + i * RD(unsigned long, self, 0x18), 4);
        if (e && RD(unsigned long, e, 0xC) == 0 && !(RD(unsigned short, e, 6) & 1)) cnt++;
    }
    if (RD(void*, self, 0x10)) cnt++;
    return cnt;
}

// ---- 0x801C9768: SLib_routing init (groups, send slots, identity matrices, tables). Returns self.
struct SLib_aux_send_ { unsigned long flags; long amount; long x8; };     // SLib_aux_send, 0xC bytes (flags bit 0 / bit 1)
struct SLib_child_ {                                                      // polymorphic group child (vptr at +0)
    virtual void f0(); virtual void f1();
    virtual SLib_child_* Duplicate();                                     // vtable +0x10
    virtual void Copy(SLib_child_* src);                                  // vtable +0x14
    long kind;                                                            // +0x04: per-group key slot (0..2)
};
struct SLib_group_ {                                                      // SLib_group, 0x2C bytes
    unsigned long id;            // +0x00
    long parent;                 // +0x04 (== id for a root group)
    long amount;                 // +0x08 (volume, -10000..600)
    long count;                  // +0x0C children
    unsigned long flags;         // +0x10 (bit 0: keyed by fn_801C9DFC)
    void* send[4];               // +0x14 SLib_aux_send*
    SLib_child_** children;      // +0x24
    char pad28[4];
};
// NONMATCHING: 98.4% register allocation only (self in r26 instead of r31, the other five rotated; declaration order of
// g/k, a local copy of the parameter and the autoperm search did not move it)
extern "C" void* fn_801C9768(char* s) {
    RD(long, s, 0x2650) = 0;
    RD(long, s, 0x2654) = 0;
    memset(s + 0x100, 0, 0x700);
    RD(long, s, 0x2648) = 0;
    RD(void*, s, 0x1100) = __construct_new_array(fn_8001CBD8(lbl_804A807C, 0xB10), (void*)__ct__10SLib_groupFv,
                                                 (void*)__dt__10SLib_groupFv, 0x2C, 0x40);
    long k, g;
    for (g = 0;
 g < 0x40; g++) {
        for (k = 0; k < 4; k++) {
            void* p = fn_8001CBD8(lbl_804A807C, 0xC);
            if (p) p = __ct__13SLib_aux_sendFv(p);
            RD(SLib_group_*, s, 0x1100)[g].send[k] = p;
        }
    }
    memset(s, 0, 0x80);
    memset(s + 0x80, 0, 0x80);
    memset(s + 0x1104, 0, 0x300);
    memset(s + 0xB00, 0, 0x400);
    memset(s + 0xF00, 0, 0x100);
    memset(s + 0xA00, 0, 0x100);
    memset(s + 0x1000, 0, 0x100);
    memset(s + 0x800, 0, 0x100);
    RD(long, s, 0x264C) = 0;
    memset(s + 0x1704, 0, 0xEC0);
    unsigned long i;
    for (i = 0; i < 16; i++) {
        // 4x4 identity matrix of channel record i (+0x30 in the 0xEC record at +0x1704), paired-single stores
        register float _t; register float _z = 0.0f; register float _o = 1.0f;
        register float* _m = (float*)(s + i * 0xEC + 0x1734);
        asm {
            ps_merge00 _t, _z, _o
            ps_merge00 _o, _o, _z
            psq_st _o, 0x0(_m), 0, 0
            psq_st _z, 0x8(_m), 0, 0
            psq_st _t, 0x10(_m), 0, 0
            psq_st _z, 0x18(_m), 0, 0
            psq_st _z, 0x20(_m), 0, 0
            psq_st _o, 0x28(_m), 0, 0
            psq_st _z, 0x30(_m), 0, 0
            psq_st _t, 0x38(_m), 0, 0
        }
    }
    memset(s + 0x2608, 0, 0x10);
    RD(long, s, 0x2604) = 0;
    memset(s + 0x1404, 0, 0x300);
    return s;
}

// ---- 0x801C9950: SLib_routing destructor (frees the object when flag > 0)
extern "C" void* __dt__12SLib_routingFv(void* self, short flag) {
    if (self) {
        void* arr = RD(void*, self, 0x1100);
        if (arr) __destroy_new_array3(arr, (void*)__dt__10SLib_groupFv, (void*)__dla__15MEM_Allocator_SFPv, 0);
        RD(void*, self, 0x1100) = 0;
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// ---- 0x801C99D0: MEM_Allocator_S::__dla (free from the engine heap)
extern "C" void __dla__15MEM_Allocator_SFPv(void* p) {
    fn_800403C4(lbl_804A807C, p);
}

// ---- 0x801C99E0: SLib_routing::b_Create(SLib*)
// Routing descriptors (+0x2648 / +0x264C): resource objects whose vtable pointer sits at +0x0C.
struct SLib_routing_desc_ {
    char pad[0xC];
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5();
    virtual void f6(); virtual void v24();   // vtable slot +0x24 (called after LOA_Resolve)
};
struct SLib_routing_ {
    char pad[0x2648];
    SLib_routing_desc_* desc0;   // +0x2648
    SLib_routing_desc_* desc1;   // +0x264C
    void* handle0;               // +0x2650
    void* handle1;               // +0x2654
};
extern "C" long b_Create__12SLib_routingFP4SLib(SLib_routing_* self, void* slib) {
    if (self->desc0 || self->desc1) {
        void* a = self->handle0;
        void* b = self->handle1;
        Destroy__12SLib_routingFP4SLib(self, slib);
        self->handle0 = a;
        self->handle1 = b;
    }
    fn_800312A4(self->handle0, &self->desc0, (void*)fn_801E98B0, 5, 0);
    fn_800312A4(self->handle1, &self->desc1, (void*)fn_801E98B0, 6, 0);
    LOA_Resolve__FP3BIGUl(lbl_8054DD80, 0);
    if (self->desc0) self->desc0->v24();
    if (self->desc1) self->desc1->v24();
    BuildGroupConfigLookupTable__12SLib_routingFv(self);
    return 1;
}


// ---- 0x801C9ABC: SLib_routing::Destroy(SLib*)
extern "C" void Destroy__12SLib_routingFP4SLib(void* self, void* slib) {
    void* a = RD(void*, self, 0x2648);
    if (a) fn_801E9C3C(slib, a);
    void* b = RD(void*, self, 0x264C);
    RD(void*, self, 0x2648) = 0;
    RD(void*, self, 0x2650) = 0;
    if (b) fn_801E9C3C(slib, b);
    RD(void*, self, 0x264C) = 0;
    RD(void*, self, 0x2654) = 0;
    BuildGroupConfigLookupTable__12SLib_routingFv(self);
}

// ---- 0x801C9B34: apply pending group / channel configuration
// NONMATCHING: 96.4% register allocation only (logic and block layout verified)
extern "C" void fn_801C9B34(char* self, char* slib) {
    long i;
    for (i = 0; i < 4; i++) BeforeApply__13SLib_aux_slotFv(RD(void*, slib + i * 4, 0xA54));
    memset(self + 0x2608, 0, 0x10);
    RD(long, self, 0x2604) = 0;
    if (RD(void*, self, 0x264C)) {
        long k;
        unsigned long off = 0;
        for (k = 0; k < RD(long, RD(void*, self, 0x264C), 0x10); k++) {
            char* rec = RD(char*, RD(void*, self, 0x264C), 0x14) + off;
            unsigned long id = RD(unsigned long, rec, 0);
            char* p = self + id * 0xEC;
            RD(long, p, 0x1704) = 0;
            RD(unsigned long, p, 0x1708) = id;
            RD(long, p, 0x170C) = -10000;
            RD(float, p, 0x1710) = 0.04362f;
            RD(float, p, 0x1718) = 0.9962f;
            RD(float, p, 0x1714) = 0.04362f;
            RD(float, p, 0x171C) = 0.9962f;
            RD(float, self + id * 4, 0x25C4) = 0.0f;
            unsigned long n = RD(unsigned long, self, 0x2604);
            RD(unsigned long, self + n * 4, 0x2608) = (unsigned char)id;
            RD(unsigned long, self, 0x2604) = n + 1;
            RD(long, p, 0x170C) = RD(long, rec, 4);
            RD(float, p, 0x1710) = RD(float, rec, 8);
            RD(float, p, 0x1718) = RD(float, rec, 0x10);
            RD(float, p, 0x1714) = RD(float, rec, 0xC);
            RD(float, p, 0x171C) = RD(float, rec, 0x14);
            RD(long, p, 0x1720) = RD(long, rec, 0x18);
            RD(long, p, 0x1724) = RD(long, rec, 0x1C);
            off += 0x20;
        }
    }
    if (RD(void*, self, 0x2648)) {
        void* p24 = RD(void*, RD(void*, self, 0x2648), 0x24);
        long k;
        unsigned long off = 0;
        for (k = 0; k < RD(long, RD(void*, self, 0x2648), 0x10); k++) {
            char* elem = RD(char*, RD(char*, RD(void*, self, 0x2648), 0x14), off);
            unsigned long id = RD(unsigned long, elem, 0);
            Copy__10SLib_groupFPC10SLib_group(RD(char*, self, 0x1100) + id * 0x2C, elem);
            long j;
            for (j = 0; j < 4; j++) RD(void*, self + id * 16 + j * 4, 0xB00) = p24;
            for (j = 0; j < 3; j++) {
                RD(long, self + id * 12 + j * 4, 0x1404) = 0;
                RD(void*, self + id * 12 + j * 4, 0x1104) = p24;
                char* grp = RD(char*, self, 0x1100) + id * 0x2C;
                if (j < RD(long, grp, 0xC)) RD(float, RD(char**, grp, 0x24)[j], 8) = 1.0f;
            }
            off += 4;
        }
        memset(self + 0x100, 0, 0x700);
    }
}

// ---- 0x801C9D64: group chain membership test (recursive)
// NONMATCHING: 94.7% symbol split only: the code is the target's; the dead trailing blr after the self tail call is
// listed as the separate function fn_801C9DB0 in the symbol table (target size 76, ours 80); logic verified
extern "C" long fn_801C9D64(void* self, long id, long target) {
    if (target & 0x80000000) return 0;
    if (target == RD(SLib_group_*, self, 0x1100)[id].parent) return 1;
    if (RD(SLib_group_*, self, 0x1100)[id].parent & 0x80000000) return 0;
    return fn_801C9D64(self, RD(SLib_group_*, self, 0x1100)[id].parent, target);
}

// ---- 0x801C9DB0: empty function (1 instruction)
extern "C" void fn_801C9DB0() {}

// ---- 0x801C9DB4: SLib_aux_user setter: store at slot id (0..0x3F), clamp to [-10000, 600]
extern "C" void __ct__13SLib_aux_userFv(void* self, unsigned long id, long val) {
    if (id > 0x3F) return;
    long* p = (long*)((char*)self + 0x1000 + id * 4);
    *p = val;
    SLib_Clamp<long>(*p, -10000, 600);
}

// ---- 0x801C9DDC: SLib_insert accessor (id 0..0x40, else 0)
extern "C" long __ct__11SLib_insertFv(void* self, unsigned long id) {
    if (id <= 0x3F) return RD(long, (char*)self + 0x1000, id * 4);
    return 0;
}

// ---- 0x801C9DFC: insert a (key, value, float, info) record into a 0x1C-byte slot (keeps two entries)
extern "C" void fn_801C9DFC(void* self, long* info, unsigned long key, long val, float f) {
    char* g = (char*)self + info[0] * 0x1C;
    if (RD(unsigned long, g, 0x100) < key) {
        RD(float, g, 0x118) = RD(float, g, 0x10C);
        RD(long, g, 0x114) = RD(long, g, 0x108);
        RD(unsigned long, g, 0x100) = key;
        RD(long, g, 0x104) = val;
        RD(float, g, 0x10C) = f;
        RD(long*, g, 0x108) = info;
        return;
    }
    if (RD(unsigned long, g, 0x110) >= key) return;
    RD(float, g, 0x118) = f;
    RD(long*, g, 0x114) = info;
}

// ---- 0x801C9E50: apply one control change (group amount, keyed child list and send slots of group info->id)
extern "C" void* po_Duplicate__13SLib_aux_sendCFv(const void* self);
extern "C" void fn_801C9E50(char* self, SLib_group_* info, float f, unsigned long key, long val) {
    if (info->id > 0x3F) return;
    SLib_aux_send_ tmp;
    __ct__13SLib_aux_sendFv(&tmp);
    SLib_group_* group = &RD(SLib_group_*, self, 0x1100)[info->id];
    if (info->flags & 1) {
        fn_801C9DFC(self, (long*)info, key, val, f);
    } else {
        long amt = f * (float)info->amount + 0.5f;
        SLib_Clamp<long>(amt, -10000, 600);
        group->amount += amt;
    }
    long k;
    for (k = 0; k < info->count; k++) {
        long j;
        for (j = 0; j < group->count; j++) {
            if (info->children[k]->kind == group->children[j]->kind) {
                unsigned long* last = &RD(unsigned long, self + group->id * 12, 0x1104 + group->children[j]->kind * 4);
                if (*last < key) {
                    *last = key;
                    group->children[j]->Copy(info->children[k]);
                }
                break;
            }
        }
        if (j < group->count) continue;
        if (group->count != 0)
            group->children = (SLib_child_**)fn_800404E8(lbl_804A807C, group->children, (group->count + 1) << 2);
        else
            group->children = (SLib_child_**)fn_8001CBD8(lbl_804A807C, 4);
        RD(unsigned long, self + group->id * 12 + info->children[k]->kind * 4, 0x1104) = key;
        group->children[group->count] = info->children[k]->Duplicate();
        group->count++;
    }
    for (k = 0; k < 4; k++) {
        if (!info->send[k]) continue;
        if (group->send[k]) {
            Copy__13SLib_aux_sendFPC13SLib_aux_send(&tmp, info->send[k]);
            if (!(tmp.flags & 2)) tmp.amount += info->amount;
            tmp.amount = f * (float)tmp.amount + 0.5f;
            if (((SLib_aux_send_*)group->send[k])->flags & 1) {
                if (((SLib_aux_send_*)info->send[k])->flags & 1) {
                    unsigned long* last = &((unsigned long(*)[4])(self + 0xB00))[info->id][k];

                    if (*last < key) {
                        *last = key;
                        Copy__13SLib_aux_sendFPC13SLib_aux_send(group->send[k], &tmp);
                    }
                }
            } else if (((SLib_aux_send_*)info->send[k])->flags & 1) {
                RD(unsigned long, self + info->id * 16 + k * 4, 0xB00) = key;
                Copy__13SLib_aux_sendFPC13SLib_aux_send(group->send[k], &tmp);
            } else {
                ((SLib_aux_send_*)group->send[k])->amount += tmp.amount;
                ((SLib_aux_send_*)group->send[k])->flags = 0;
            }
        } else {
            group->send[k] = po_Duplicate__13SLib_aux_sendCFv(info->send[k]);
            RD(unsigned long, self + info->id * 16 + k * 4, 0xB00) = key;
        }
    }
    __dt__13SLib_aux_sendFv(&tmp, -1);
}

// ---- 0x801CA230: refresh the per-channel vectors / matrix of the active group list
extern "C" void fn_801CA230(void* self) {
    if (RD(void*, self, 0x264C)) {
        unsigned long off;
        long k;
        for (k = 0, off = 0; k < RD(long, RD(void*, self, 0x264C), 0x10); k++, off += 0x20) {
            char* list = RD(char*, RD(void*, self, 0x264C), 0x14);
            unsigned long id = RD(unsigned long, list, off);
            char* p = (char*)self + id * 0xEC;
            MTH_M_VecCopy((MTH_tt_Vector3*)(p + 0x1728), (MTH_tt_Vector3*)(p + 0x1780));
            MTH_M_VecCopy((MTH_tt_Vector3*)(p + 0x1774), (MTH_tt_Vector3*)(p + 0x17CC));
            fn_80036CC0(p + 0x1734, p + 0x178C);
        }
    }
}

// ---- 0x801CA2DC: per-frame update of the channel records and the group tables (static guard on first call)
extern "C" void fn_801CA8BC();
extern char lbl_804BF150[];
extern signed char lbl_8054E018;                    // one-time init flag for lbl_804BF160
extern "C" void __construct_array(void* block, void* ctor, void* dtor, unsigned long size, unsigned long count);
extern "C" void __register_global_object(void* obj, void* dtor, void* reg);
extern "C" void Clear__13SLib_aux_sendFv(void* self);
extern "C" unsigned long u_GetGroupUsage__12SLib_routingCFl(const void* self, long gid);
template <class T> long SLib_Blend(T a, T b, float t);   // SLib_Blend<long>(long, long, float) -> long
extern "C" long fn_801CA984(char* self, long id);
extern "C" long fn_801CA8D8(void* self, long id, void* arg);
extern "C" long i_GetGroupSend__12SLib_routingCFllP13SLib_aux_sendRUl(const void* self, long id, long slot, void* out, unsigned long* flags);
// SLib_routing layout as used by the per-frame update (offsets from the routing object)
struct SLib_chan_ {                       // 0xEC bytes, 16 of them at +0x1704
    long x0;                              // +0x00
    unsigned long id;                     // +0x04
    long vol;                             // +0x08
    float gain[4];                        // +0x0C .. +0x18 (defaults 0.04362, 0.04362, 0.9962, 0.9962; scaled once by 1 / gainScale)
    long x1C, x20;                        // +0x1C, +0x20
    MTH_tt_Vector3 lastPos;               // +0x24
    float mtx[16];                        // +0x30 (identity at init)
    MTH_tt_Vector3 lastVel;               // +0x70
    MTH_tt_Vector3 pos;                   // +0x7C
    float srcMtxCopy[16];                 // +0x88
    MTH_tt_Vector3 vel;                   // +0xC8
    long xD4;                             // +0xD4
    void* srcMtx;                         // +0xD8 (copied into +0x88 by fn_80036CC0)
    MTH_tt_Vector3* srcPos;               // +0xDC
    MTH_tt_Vector3 oldPos;                // +0xE0
};
struct SLib_keyed_ {                      // 0x1C bytes, 0x40 of them at +0x100 (written by fn_801C9DFC)
    unsigned long key;                    // +0x00
    char* cur;                            // +0x04 (fade object, type at +0x14)
    SLib_group_* info;                    // +0x08
    float t;                              // +0x0C
    unsigned long key2;                   // +0x10
    SLib_group_* info2;                   // +0x14
    float t2;                             // +0x18
};
struct SLib_routing_x_ {
    unsigned short usage[0x40];           // +0x0000
    char x80[0x80];                       // +0x0080
    SLib_keyed_ keyed[0x40];              // +0x0100
    char* cur[0x40];                      // +0x0800
    long from[0x40];                      // +0x0900
    long prevAmount[0x40];                // +0x0A00
    unsigned long sendKey[0x40][4];       // +0x0B00
    char xF00[0x100];                     // +0x0F00
    long user[0x40];                      // +0x1000
    SLib_group_* groups;                  // +0x1100
    unsigned long childKey[0x40][3];      // +0x1104
    long childOut[0x40][3];               // +0x1404
    SLib_chan_ chan[16];                  // +0x1704
    float gainScale[16];                  // +0x25C4
    unsigned long nActive;                // +0x2604
    unsigned long active[16];             // +0x2608
    void* desc0;                          // +0x2648 (group list: count +0x10, SLib_group** +0x14)
    void* desc1;                          // +0x264C (channel list: count +0x10, 0x20-byte records +0x14)
};
// d = a - b (paired singles)
#define SLIB_M_VecSub(d, a, b) { register float* _d = (float*)(d); register float* _a = (float*)(a); register float* _b = (float*)(b); \
    register float b0, a0, d0, b1, a1, d1; \
    asm { psq_l b0, 0(_b), 0, 0; psq_l a0, 0(_a), 0, 0; ps_sub d0, a0, b0; psq_st d0, 0(_d), 0, 0; \
          psq_l a1, 8(_a), 1, 0; psq_l b1, 8(_b), 1, 0; ps_sub d1, a1, b1; psq_st d1, 8(_d), 1, 0 } }
// d = s (paired singles, two register temporaries)
#define SLIB_M_VecCopy2(d, s) { register float* _d = (float*)(d); register float* _s = (float*)(s); register float c0, c1; \
    asm { psq_l c0, 0(_s), 0, 0; psq_l c1, 8(_s), 1, 0; psq_st c0, 0(_d), 0, 0; psq_st c1, 8(_d), 1, 0 } }
#define SLIB_M_VecCopyR(d, s) { register float* _d = (float*)(d); register float* _s = (float*)(s); register float t; \
    asm { psq_l t, 0(_s), 0, 0; psq_st t, 0(_d), 0, 0; psq_l t, 8(_s), 1, 0; psq_st t, 8(_d), 1, 0 } }
#define SLIB_M_VecCopyR(d, s) { register float* _d = (float*)(d); register float* _s = (float*)(s); register float t; \
    asm { psq_l t, 0(_s), 0, 0; psq_st t, 0(_d), 0, 0; psq_l t, 8(_s), 1, 0; psq_st t, 8(_d), 1, 0 } }
// v *= k (paired singles)
#define SLIB_M_VecScale(v, k) { register float* _v = (float*)(v); register float _k = (k); register float s0, s1, t0, t1; \
    asm { psq_l s0, 0(_v), 0, 0; ps_muls0 t0, s0, _k; psq_st t0, 0(_v), 0, 0; \
          psq_l s1, 8(_v), 1, 0; ps_muls0 t1, s1, _k; psq_st t1, 8(_v), 1, 0 } }
struct SLib_aux_slot_ { virtual void f0(); virtual void f1(); virtual void f2(); virtual void Update(char* slib); };  // vtable +0x14
// NONMATCHING: 98.3% saved GPR numbering of the first loop only (the target keeps the &prev pointer and the pos pointer
// in r21/r22 below the id/self+id*0xEC temporaries; ours colors the named pp pointer higher). Every block, call and
// offset verified. Fixes found here: the asm psq blocks use register-float temporaries (the f0-hardcoded MTH_M_VecCopy
// keeps the compiler's own floats out of f0), and &prev is bound to a register pointer declared BEFORE the loop (an
// in-loop `register float* _d = &prev` makes the optimizer emit a zero-trip guard: +12 bytes).
extern "C" void fn_801CA2DC(SLib_routing_x_* self, char* slib) {
    if (lbl_8054E018 == 0) {
        __construct_array(lbl_804BF160, (void*)__ct__13SLib_aux_sendFv, (void*)__dt__13SLib_aux_sendFv, 0xC, 0x100);
        __register_global_object(0, (void*)fn_801CA8BC, lbl_804BF150);
        lbl_8054E018 = 1;
    }
    // (1) channel records of the first descriptor: vel = (pos - oldPos) / slib->9D0, clamped per axis against the
    //     previous vel by slib->9D0 * slib->9EC; oldPos = pos; a pending gain scale is inverted and applied once
    if (self->desc1) {
        long k;
        MTH_tt_Vector3 prev;
        register float* pp = (float*)&prev;
        for (k = 0; k < RD(long, self->desc1, 0x10); k++) {
            unsigned long id = RD(unsigned long*, self->desc1, 0x14)[k * 8];
            if (self->chan[id].srcMtx) fn_80036CC0(self->chan[id].srcMtxCopy, self->chan[id].srcMtx);
            if (self->chan[id].srcPos) SLIB_M_VecCopyR(&self->chan[id].pos, self->chan[id].srcPos);
            MTH_tt_Vector3* pos = &self->chan[id].pos;
            { register float* _s = (float*)&self->chan[id].vel; register float c0, c1;
              asm { psq_l c0, 0(_s), 0, 0; psq_l c1, 8(_s), 1, 0; psq_st c0, 0(pp), 0, 0; psq_st c1, 8(pp), 1, 0 } }
            SLIB_M_VecSub(&self->chan[id].vel, pos, &self->chan[id].oldPos);
            SLIB_M_VecScale(&self->chan[id].vel, 1.0f / RD(float, slib, 0x9D0));
            float span = RD(float, slib, 0x9D0) * RD(float, slib, 0x9EC);
            SLib_Clamp<float>(self->chan[id].vel.x, prev.x - span, prev.x + span);
            SLib_Clamp<float>(self->chan[id].vel.y, prev.y - span, prev.y + span);
            SLib_Clamp<float>(self->chan[id].vel.z, prev.z - span, prev.z + span);
            SLIB_M_VecCopyR((MTH_tt_Vector3*)((char*)self + id * 0xEC + 0x17E4), pos);   // &chan[id].oldPos, recomputed
            if (self->gainScale[id] != 0.0f) {
                self->gainScale[id] = 1.0f / self->gainScale[id];
                self->chan[id].gain[0] = self->chan[id].gain[0] * self->gainScale[id];
                self->chan[id].gain[2] = self->chan[id].gain[2] * self->gainScale[id];
                self->chan[id].gain[1] = self->chan[id].gain[1] * self->gainScale[id];
                self->chan[id].gain[3] = self->chan[id].gain[3] * self->gainScale[id];
            }
        }
    }
    if (self->desc0) {
        // (2) keyed records: blend each group amount from the previous one towards the keyed info amount
        unsigned long best;
        long k;
        for (k = 0; k < 0x40; k++) {
            if (!self->keyed[k].info) continue;
            char* cur = self->keyed[k].cur;
            float t = self->keyed[k].t;
            if (self->cur[k] != cur) {
                self->cur[k] = cur;
                self->from[k] = self->prevAmount[k];
            }
            SLib_group_* info = self->keyed[k].info;
            long v;
            if (RD(volatile long, cur, 0x14) == 3 || RD(volatile long, cur, 0x14) == 2) {   // fade type re-read for each test
                long from;
                if (self->keyed[k].info2)
                    from = SLib_Blend<long>(self->from[k], self->keyed[k].info2->amount, self->keyed[k].t2);
                else
                    from = self->groups[k].amount;
                v = SLib_Blend<long>(from, info->amount, t);
            } else {
                v = SLib_Blend<long>(self->from[k], info->amount, t);
            }
            SLib_Clamp<long>(v, -10000, 600);
            self->groups[k].amount = v;
        }
        // (3) per group of the second descriptor: chained volume, usage, the four aux sends, the three child outputs
        long vol[0x40];
        memset(vol, 0, 0x100);
        for (k = 0; k < RD(long, self->desc0, 0x10); k++) {
            unsigned long gid = RD(SLib_group_**, self->desc0, 0x14)[k]->id;
            vol[gid] = fn_801CA984((char*)self, gid);
            SLib_Clamp<long>(vol[gid], -10000, 600);
            self->usage[gid] = (unsigned short)u_GetGroupUsage__12SLib_routingCFl(self, gid);
            long j;
            for (j = 0; j < 4; j++) {
                SLib_aux_send_* send = (SLib_aux_send_*)(lbl_804BF160 + gid * 0x30) + j;
                Clear__13SLib_aux_sendFv(send);
                send->flags = 0x10;
                best = 0;
                i_GetGroupSend__12SLib_routingCFllP13SLib_aux_sendRUl(self, gid, j, send, &best);
                SLib_Clamp<long>(send->amount, -10000, 600);
            }
            for (j = 0; j < 3; j++) self->childOut[gid][j] = fn_801CA8D8(self, gid, (void*)j);
        }
        // (4) publish: previous amount, new amount and the group send slots
        for (k = 0; k < RD(long, self->desc0, 0x10); k++) {
            unsigned long gid = RD(SLib_group_**, self->desc0, 0x14)[k]->id;
            self->prevAmount[gid] = self->groups[gid].amount;
            self->groups[gid].amount = vol[gid];
            long j;
            for (j = 0; j < 4; j++) {
                SLib_aux_send_* send = (SLib_aux_send_*)(lbl_804BF160 + gid * 0x30) + j;
                if (send->flags & 0x10) {
                    if (self->groups[gid].send[j]) __dt__13SLib_aux_sendFv(self->groups[gid].send[j], 1);
                    self->groups[gid].send[j] = 0;
                } else if (self->groups[gid].send[j]) {
                    Copy__13SLib_aux_sendFPC13SLib_aux_send(self->groups[gid].send[j], send);
                } else {
                    self->groups[gid].send[j] = po_Duplicate__13SLib_aux_sendCFv(send);
                }
            }
        }
        memset(self->x80, 0, 0x80);
    }
    // (5) update the four aux slots of the SLib (vtable +0x14)
    long i;
    for (i = 0; i < 4; i++) RD(SLib_aux_slot_*, slib + i * 4, 0xA54)->Update(slib);
}

// ---- 0x801CA8BC: destroy the SLib_aux_send table
extern "C" void fn_801CA8BC() {
    __destroy_arr(lbl_804BF160, (void*)__dt__13SLib_aux_sendFv, 0xC, 0x100);
}

// ---- 0x801CA8D8: apply a callback to a group chain (recursive)
extern "C" long fn_801CA8D8(void* self, long id, void* arg) {
    if (id & 0x80000000) return 0;
    if (id < 0) return 0;
    if (id >= 0x40) return 0;
    char* g = RD(char*, self, 0x1100) + id * 0x2C;
    if (id == RD(long, g, 4)) return fn_801D3BB8(g, arg);
    long r = fn_801CA8D8(self, RD(long, g, 4), arg);
    if (r) return r;
    return fn_801D3BB8(RD(char*, self, 0x1100) + id * 0x2C, arg);
}

// ---- 0x801CA984: volume accumulation (negative id: average over the table) / group chain sum (recursive)
// NONMATCHING: 99.8% operand order of one add (fn result + amount); logic verified
extern "C" long fn_801CA984(char* self, long id) {
    if (id & 0x80000000) {
        if (!RD(void*, self, 0x264C)) return 0;
        float sum;
        float count = 0.0f;
        sum = count;
        long k;
        for (k = 0; k < RD(long, RD(void*, self, 0x264C), 0x10); k++) {
            char* e = RD(char*, RD(void*, self, 0x264C), 0x14) + k * 0x20;
            if (id & (1 << RD(unsigned long, e, 0))) {
                sum += fGetfVolFromiVol__4SLibFl(RD(long, e, 4));
                count += 1.0f;
            }
        }
        if (count == lbl_8054F060) return -10000;
        return iGetiVolFromfVol__4SLibFf(sum / count);
    }
    if (id < 0) return 0;
    if (id >= 0x40) return 0;
    if (id == RD(SLib_group_*, self, 0x1100)[id].parent) return RD(SLib_group_*, self, 0x1100)[id].amount + RD(long, self + id * 4, 0x1000);
    return RD(long, self + id * 4, 0x1000) + (fn_801CA984(self, RD(SLib_group_*, self, 0x1100)[id].parent) + RD(SLib_group_*, self, 0x1100)[id].amount);
}

// ---- 0x801CAB0C: SLib_routing::i_GetGroupOutput (const, recursive)
extern "C" long i_GetGroupOutput__12SLib_routingCFl(const void* self, long id) {
    long r;
    if (id & 0x80000000) r = id;
    else if (id >= 0x40) r = id;
    else if (id == RD(SLib_group_*, self, 0x1100)[id].parent) r = id;
    else r = i_GetGroupOutput__12SLib_routingCFl(self, RD(SLib_group_*, self, 0x1100)[id].parent);
    return r;
}

// ---- 0x801CAB70: SLib_routing::i_GetGroupSend (const, recursive, accumulates send values)
extern "C" long i_GetGroupSend__12SLib_routingCFllP13SLib_aux_sendRUl(const void* self, long id, long slot,
                                                                      void* out, unsigned long* flags) {
    if (id & 0x80000000) return 0;
    char* g = RD(char*, self, 0x1100) + id * 0x2C;
    char* snd = RD(char*, g, 0x14 + slot * 4);
    if (snd) {
        if (RD(unsigned long, snd, 0) & 1) {
            unsigned long v = RD(unsigned long, (char*)self + id * 16, 0xB00 + slot * 4);
            if (v > *flags) {
                *flags = v;
                Copy__13SLib_aux_sendFPC13SLib_aux_send(out, RD(SLib_group_*, self, 0x1100)[id].send[slot]);

            }
        } else {
            if (!(RD(unsigned long, out, 0) & 1)) {
                RD(long, out, 4) += RD(long, snd, 4);
                RD(unsigned long, out, 0) = 0;
            }
        }
    }
    g = RD(char*, self, 0x1100) + id * 0x2C;
    if (id == RD(long, g, 4)) return 0;
    return i_GetGroupSend__12SLib_routingCFllP13SLib_aux_sendRUl(self, RD(long, g, 4), slot, out, flags);
}
