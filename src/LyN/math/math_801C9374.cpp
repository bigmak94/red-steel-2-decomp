// SLib prefetch / routing / group helpers (sound library), engine 0x801C9374-0x801CAC80, packet D0212.
// SLib_prefetch object: vptr +0x00, pending word +0x0C, pointer +0x10 (virtual call arg), record container +0x14
// (data pointer +0x14, element size +0x18, count +0x20). Container records: entry pointer at +0x04.
// Prefetch entry: u16 flags at +0x06 (bit 0 = queued), +0x08 / +0x0C words, +0x10 io pointer.
// SLib_routing object: group array (SLib_group, stride 0x2C) at +0x1100, identifier table +0x2608 (u8, count +0x2604),
// descriptor pointers +0x2648 / +0x264C, handles +0x2650 / +0x2654, per-group chains +0x1000 / +0x1104 / +0x1404 / +0xB00.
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
// NONMATCHING: 83.8% dead r31 branch and operand order in the type-3 loop
extern "C" long fn_801C9374(void* self, char* d) {
    if (!pt_GetEntry__13SLib_prefetchCFUl(self, RD(unsigned long, d, 0))) return 0;
    unsigned short t = RD(unsigned short, d, 4);
    if (t == 2) {
        char* n = RD(char*, d, 8);
        if (n && RD(long, n, 0x14)) return 1;
        return 0;
    }
    if (t == 3) {
        unsigned long i;
        for (i = 0; i < RD(unsigned long, d, 0x14); i++) {
            char** list = RD(char**, d, 0x18);
            char* recs = RD(char*, d, 0x1C);
            if (list && list[i] && (RD(unsigned long, recs, i * 0x18 + 0x14) & 0xC)) {
                if (!fn_801C9374(self, list[i])) return 0;
            }
        }
        return 1;
    }
    if (t == 7) {
        unsigned long i;
        for (i = 0; i < RD(unsigned long, d, 0x10); i++) {
            char* e = RD(char**, d, 0x14)[i];
            unsigned short et = RD(unsigned short, e, 4);
            if ((unsigned long)(et - 2) <= 1) {
                if (!fn_801C9374(self, e)) return 0;
            }
        }
        return 1;
    }
    return 0;
}

// ---- 0x801C94F4: SLib_prefetch::Reinit
// NONMATCHING: 95.5% register allocation of the record loop
extern "C" void Reinit__13SLib_prefetchFv(void* self) {
    void** vt = *(void***)self;
    ((void (*)(void*, void*))vt[0x10 / 4])(self, RD(void*, self, 0x10));
    unsigned long n = RD(unsigned long, self, 0x20);
    void** arr = (void**)fn_80040290(lbl_804A807C, n << 2);
    unsigned long i, off;
    for (i = 0; i < n; i++) arr[i] = (void*)RD(unsigned long, RD(char*, self, 0x14) + i * RD(unsigned long, self, 0x18), 4);
    fn_80025170((char*)self + 0x14);
    for (i = 0, off = 0; i < n; i++, off += 4) {
        char* e = (char*)RD(void*, arr, off);
        if (!e) continue;
        if (RD(unsigned short, e, 6) & 1) {
            void* io = RD(void*, e, 0x10);
            if (io) {
                fn_80025B18((char*)self + 0x14, *(void**)io);
            } else {
                FreeStorage__21SLib_prefetch_tt_DescFv(e);
                fn_800403C4(lbl_804A807C, e);
            }
        } else {
            if (RD(unsigned long, e, 0xC)) {
                RD(unsigned long, self, 0xC) -= RD(unsigned long, e, 8);
                void* io = RD(void*, RD(void*, arr, off), 0x10);
                if (io && RD(void*, io, 8)) PrefetchDestroy__12SLib_io_fileFv(RD(void*, io, 8));
            } else {
                FreeStorage__21SLib_prefetch_tt_DescFv(e);
                fn_800403C4(lbl_804A807C, e);
            }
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
// NONMATCHING: 67.7% limit kept in the result register, layout differs
extern "C" unsigned long u_GetStorageSize__13SLib_prefetchCFPC9SLib_file(const void* self, char* file) {
    (void)self;
    file = RD(char*, file, 8);
    if (file == 0) return 0;
    unsigned long v = (unsigned long)RD(unsigned short, file, 0x42) * 0x6000;
    unsigned long lim = RD(unsigned long, file, 0x58);
    if (v >= lim) return lim;
    return v;
}

// ---- 0x801C96F4: SLib_prefetch::u_GetPendingRequestCount (const)
// NONMATCHING: 85.5% loop scheduling
extern "C" unsigned long u_GetPendingRequestCount__13SLib_prefetchCFv(const void* self) {
    unsigned long cnt = 0;
    unsigned long i;
    char* data = RD(char*, self, 0x14);
    unsigned long stride = RD(unsigned long, self, 0x18);
    for (i = 0; i < RD(unsigned long, self, 0x20); i++) {
        char* e = RD(char*, data + i * stride, 4);
        if (e && RD(unsigned long, e, 0xC) == 0 && !(RD(unsigned short, e, 6) & 1)) cnt++;
    }
    if (RD(void*, self, 0x10)) cnt++;
    return cnt;
}

// ---- 0x801C9768: SLib_routing init (groups, identity matrices, tables). Returns self.
// NONMATCHING: 85.9% identity matrix init (target uses paired-single stores)
extern "C" void* fn_801C9768(void* self) {
    char* s = (char*)self;
    RD(long, s, 0x2650) = 0;
    RD(long, s, 0x2654) = 0;
    memset(s + 0x100, 0, 0x700);
    RD(long, s, 0x2648) = 0;
    RD(void*, s, 0x1100) = __construct_new_array(fn_8001CBD8(lbl_804A807C, 0xB10), (void*)__ct__10SLib_groupFv,
                                                 (void*)__dt__10SLib_groupFv, 0x2C, 0x40);
    unsigned long g, k;
    for (g = 0; g < 0x40; g++) {
        for (k = 0; k < 4; k++) {
            void* p = fn_8001CBD8(lbl_804A807C, 0xC);
            if (p) p = __ct__13SLib_aux_sendFv(p);
            RD(void*, RD(char*, s, 0x1100) + g * 0x2C, 0x14 + k * 4) = p;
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
    for (k = 0; k < 16; k++) {
        float* m = (float*)(s + 0x1734 + k * 0xEC);
        m[0] = 1.0f;  m[1] = 0.0f;  m[2] = 0.0f;  m[3] = 0.0f;
        m[4] = 0.0f;  m[5] = 1.0f;  m[6] = 0.0f;  m[7] = 0.0f;
        m[8] = 0.0f;  m[9] = 0.0f;  m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
    memset(s + 0x2608, 0, 0x10);
    RD(long, s, 0x2604) = 0;
    memset(s + 0x1404, 0, 0x300);
    return self;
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
// NONMATCHING: 88.9% register choice around the vtable calls
extern "C" long b_Create__12SLib_routingFP4SLib(void* self, void* slib) {
    if (RD(void*, self, 0x2648) || RD(void*, self, 0x264C)) {
        void* b = RD(void*, self, 0x2654);
        void* a = RD(void*, self, 0x2650);
        Destroy__12SLib_routingFP4SLib(self, slib);
        RD(void*, self, 0x2650) = a;
        RD(void*, self, 0x2654) = b;
    }
    fn_800312A4(RD(void*, self, 0x2650), (char*)self + 0x2648, (void*)fn_801E98B0, 5, 0);
    fn_800312A4(RD(void*, self, 0x2654), (char*)self + 0x264C, (void*)fn_801E98B0, 6, 0);
    LOA_Resolve__FP3BIGUl(lbl_8054DD80, 0);
    if (RD(void*, self, 0x2648)) {
        void* o = RD(void*, self, 0x2648);
        ((void (*)(void*))(*(void***)((char*)o + 0xC))[0x24 / 4])(o);
    }
    if (RD(void*, self, 0x264C)) {
        void* o = RD(void*, self, 0x264C);
        ((void (*)(void*))(*(void***)((char*)o + 0xC))[0x24 / 4])(o);
    }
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
// NONMATCHING: 82.3% float constant scheduling and loop layout
extern "C" void fn_801C9B34(void* self, void* slib) {
    unsigned long i;
    for (i = 0; i < 4; i++) BeforeApply__13SLib_aux_slotFv(RD(void*, slib, 0xA54 + i * 4));
    memset((char*)self + 0x2608, 0, 0x10);
    RD(long, self, 0x2604) = 0;
    if (RD(void*, self, 0x264C)) {
        long k = 0;
        unsigned long off = 0;
        for (; k < RD(long, RD(void*, self, 0x264C), 0x10); k++) {
            char* list = RD(char*, RD(void*, self, 0x264C), 0x14);
            unsigned long id = RD(unsigned long, list, off);
            char* p = (char*)self + id * 0xEC;
            RD(long, p, 0x1704) = 0;
            RD(unsigned long, p, 0x1708) = id;
            RD(long, p, 0x170C) = -10000;
            RD(float, p, 0x1710) = lbl_8054FC88;
            RD(float, p, 0x1718) = lbl_8054FC8C;
            RD(float, p, 0x1714) = lbl_8054FC88;
            RD(float, p, 0x171C) = lbl_8054FC8C;
            RD(float, self, 0x25C4 + id * 4) = lbl_8054F060;
            unsigned long n = RD(unsigned long, self, 0x2604);
            RD(unsigned long, self, 0x2608 + n * 4) = (unsigned char)id;
            RD(unsigned long, self, 0x2604) = n + 1;
            char* r9 = list + off;
            RD(long, p, 0x170C) = RD(long, r9, 4);
            RD(float, p, 0x1710) = RD(float, r9, 8);
            RD(float, p, 0x1718) = RD(float, r9, 0x10);
            RD(float, p, 0x1714) = RD(float, r9, 0xC);
            RD(float, p, 0x171C) = RD(float, r9, 0x14);
            RD(long, p, 0x1720) = RD(long, r9, 0x18);
            RD(long, p, 0x1724) = RD(long, r9, 0x1C);
            off += 0x20;
        }
    }
    if (RD(void*, self, 0x2648)) {
        void* p24 = RD(void*, RD(void*, self, 0x2648), 0x24);
        unsigned long i2;
        unsigned long off = 0;
        for (i2 = 0; i2 < RD(unsigned long, RD(void*, self, 0x2648), 0x10); i2++) {
            char* list = RD(char*, RD(void*, self, 0x2648), 0x14);
            char* elem = RD(char*, list, off);
            unsigned long id = RD(unsigned long, elem, 0);
            Copy__10SLib_groupFPC10SLib_group(RD(char*, self, 0x1100) + id * 0x2C, elem);
            char* base = (char*)self + id * 16;
            unsigned long j;
            for (j = 0; j < 4; j++) RD(void*, base, 0xB00 + j * 4) = p24;
            char* c5 = (char*)self + id * 12;
            for (j = 0; j < 3; j++) {
                RD(long, c5, 0x1404 + j * 4) = 0;
                RD(void*, c5, 0x1104 + j * 4) = p24;
                char* grp = RD(char*, self, 0x1100) + id * 0x2C;
                if ((long)j < RD(long, grp, 0xC)) RD(float, RD(char**, grp, 0x24)[j], 8) = lbl_8054F078;
            }
            off += 4;
        }
        memset((char*)self + 0x100, 0, 0x700);
    }
}

// ---- 0x801C9D64: group chain membership test (recursive)
// NONMATCHING: 94.2% tail call layout
extern "C" long fn_801C9D64(void* self, long id, long target) {
    if (target & 0x80000000) return 0;
    char* g = RD(char*, self, 0x1100) + id * 0x2C;
    if (RD(long, g, 4) == target) return 1;
    if (RD(long, g, 4) & 0x80000000) return 0;
    return fn_801C9D64(self, RD(long, g, 4), target);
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

// ---- 0x801C9E50: apply one control change (group amount, per-group key table, child lists and send slots)
extern "C" void* po_Duplicate__13SLib_aux_sendCFv(const void* self);
// NONMATCHING: 68.1% branch layout and register allocation (logic follows the asm)
extern "C" void fn_801C9E50(void* self, char* info, float f, unsigned long key, long val) {
    if (RD(unsigned long, info, 0) > 0x3F) return;
    char tmp[0xC];
    __ct__13SLib_aux_sendFv(tmp);
    char* group = RD(char*, self, 0x1100) + RD(unsigned long, info, 0) * 0x2C;
    if (RD(unsigned long, info, 0x10) & 1) {
        fn_801C9DFC(self, (long*)info, key, val, f);
    } else {
        long amt = (long)(f * (float)RD(unsigned long, info, 8) + 0.5f);
        SLib_Clamp<long>(amt, -10000, 600);
        RD(long, group, 8) += amt;
    }
    unsigned long k = 0;
    unsigned long off = 0;
    for (; (long)k < RD(long, info, 0xC); k++, off += 4) {
        long gcount = RD(long, group, 0xC);
        long j = 0;
        for (; j < gcount; j++) {
            char* a = RD(char*, RD(void*, group, 0x24), j * 4);
            char* b = RD(char*, RD(void*, info, 0x24), off);
            if (RD(long, b, 4) == RD(long, a, 4)) {
                unsigned long gid = RD(unsigned long, group, 0);
                unsigned long idA = RD(unsigned long, a, 4);
                if (RD(unsigned long, (char*)self + gid * 12 + idA * 4, 0x1104) < key) {
                    RD(unsigned long, (char*)self + gid * 12 + idA * 4, 0x1104) = key;
                    void** vt = *(void***)a;
                    ((void (*)(void*, void*))vt[0x14 / 4])(a, b);
                }
                break;
            }
        }
        if (j >= gcount) {
            if (gcount == 0) RD(void*, group, 0x24) = fn_8001CBD8(lbl_804A807C, 4);
            else RD(void*, group, 0x24) = fn_800404E8(lbl_804A807C, RD(void*, group, 0x24), (gcount + 1) << 2);
            char* b = RD(char*, RD(void*, info, 0x24), off);
            unsigned long gid = RD(unsigned long, group, 0);
            RD(unsigned long, (char*)self + gid * 12 + RD(unsigned long, b, 4) * 4, 0x1104) = key;
            void** vt = *(void***)b;
            void* r = ((void* (*)(void*, unsigned long))vt[0x10 / 4])(b, gid * 12);
            RD(void*, RD(void*, group, 0x24), gcount << 2) = r;
            RD(unsigned long, group, 0xC) = gcount + 1;
        }
    }
    for (k = 0, off = 0; k < 4; k++, off += 4) {
        char* isl = RD(char*, info, 0x14 + off);
        if (!isl) continue;
        char* gsl = RD(char*, group, 0x14 + off);
        if (gsl) {
            if (RD(unsigned long, gsl, 0) & 1) {
                if (RD(unsigned long, isl, 0) & 1) {
                    unsigned long gid = RD(unsigned long, info, 0);
                    if (RD(unsigned long, (char*)self + gid * 16 + off, 0xB00) < key) {
                        RD(unsigned long, (char*)self + gid * 16 + off, 0xB00) = key;
                        Copy__13SLib_aux_sendFPC13SLib_aux_send(gsl, tmp);
                    }
                }
            } else {
                Copy__13SLib_aux_sendFPC13SLib_aux_send(tmp, isl);
                if (!(RD(unsigned long, tmp, 0) & 2)) RD(long, tmp, 4) += RD(long, info, 8);
                long amt = (long)(f * (float)(unsigned long)RD(long, tmp, 4) + 0.5f);
                RD(long, tmp, 4) = amt;
                if (RD(unsigned long, isl, 0) & 1) {
                    unsigned long gid = RD(unsigned long, info, 0);
                    RD(unsigned long, (char*)self + gid * 16 + off, 0xB00) = key;
                    Copy__13SLib_aux_sendFPC13SLib_aux_send(gsl, tmp);
                } else {
                    RD(long, gsl, 4) += amt;
                    RD(unsigned long, gsl, 0) = 0;
                }
            }
        } else {
            unsigned long gid = RD(unsigned long, info, 0);
            RD(void*, group, 0x14 + off) = po_Duplicate__13SLib_aux_sendCFv(isl);
            RD(unsigned long, (char*)self + gid * 16 + off, 0xB00) = key;
        }
    }
    __dt__13SLib_aux_sendFv(tmp, -1);
}

// ---- 0x801CA230: refresh the per-channel vectors / matrix of the active group list
// NONMATCHING: 90.4% copy scheduling
extern "C" void fn_801CA230(void* self) {
    unsigned long k = 0;
    unsigned long off = 0;
    if (RD(void*, self, 0x264C)) {
        for (; (long)k < RD(long, RD(void*, self, 0x264C), 0x10); k++) {
            char* list = RD(char*, RD(void*, self, 0x264C), 0x14);
            unsigned long id = RD(unsigned long, list, off);
            char* p = (char*)self + id * 0xEC;
            MTH_M_VecCopy((MTH_tt_Vector3*)(p + 0x1728), (MTH_tt_Vector3*)(p + 0x1780));
            MTH_M_VecCopy((MTH_tt_Vector3*)(p + 0x1774), (MTH_tt_Vector3*)(p + 0x17CC));
            fn_80036CC0(p + 0x1734, p + 0x178C);
            off += 0x20;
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
extern "C" unsigned short u_GetGroupUsage__12SLib_routingCFl(const void* self, long gid);
template <class T> long SLib_Blend(T a, T b, float t);   // SLib_Blend<long>(long, long, float) -> long
extern "C" long fn_801CA984(void* self, long id);
extern "C" long fn_801CA8D8(void* self, long id, void* arg);
extern "C" long i_GetGroupSend__12SLib_routingCFllP13SLib_aux_sendRUl(const void* self, long id, long slot, void* out, unsigned long* flags);
// NONMATCHING: 73.9% float scheduling of the vector blend and clamp sequence
extern "C" void fn_801CA2DC(void* self, void* slib) {
    if (lbl_8054E018 == 0) {
        __construct_array(lbl_804BF160, (void*)__ct__13SLib_aux_sendFv, (void*)__dt__13SLib_aux_sendFv, 0xC, 0x100);
        __register_global_object(0, (void*)fn_801CA8BC, lbl_804BF150);
        lbl_8054E018 = 1;
    }
    // (1) channel records of the first descriptor: target = B - A, scaled by 1 / slib->9D0, clamped; A = B
    if (RD(void*, self, 0x264C)) {
        long k = 0;
        unsigned long off = 0;
        for (; k < RD(long, RD(void*, self, 0x264C), 0x10); k++, off += 0x20) {
            char* list = RD(char*, RD(void*, self, 0x264C), 0x14);
            unsigned long id = RD(unsigned long, list, off);
            char* p = (char*)self + id * 0xEC;
            if (RD(void*, p, 0x17DC)) fn_80036CC0(p + 0x178C, RD(void*, p, 0x17DC));
            if (RD(void*, p, 0x17E0)) MTH_M_VecCopy((MTH_tt_Vector3*)(p + 0x1780), (MTH_tt_Vector3*)RD(void*, p, 0x17E0));
            float* A = (float*)(p + 0x17E4);
            float* B = (float*)(p + 0x1780);
            float* C = (float*)(p + 0x17CC);
            float old0 = C[0], old1 = C[1], old2 = C[2];
            C[0] = B[0] - A[0];
            C[1] = B[1] - A[1];
            C[2] = B[2] - A[2];
            float inv = 1.0f / RD(float, slib, 0x9D0);
            C[0] = C[0] * inv;
            C[1] = C[1] * inv;
            C[2] = C[2] * inv;
            float span = RD(float, slib, 0x9D0) * RD(float, slib, 0x9EC);
            SLib_Clamp<float>(C[0], old0 - span, old0 + span);
            SLib_Clamp<float>(C[1], old1 - span, old1 + span);
            SLib_Clamp<float>(C[2], old2 - span, old2 + span);
            MTH_M_VecCopy((MTH_tt_Vector3*)A, (MTH_tt_Vector3*)B);
            float w = RD(float, self, 0x25C4 + id * 4);
            if (w != lbl_8054F060) {
                w = 1.0f / w;
                RD(float, self, 0x25C4 + id * 4) = w;
                RD(float, p, 0x1710) = RD(float, p, 0x1710) * w;
                RD(float, p, 0x1718) = RD(float, p, 0x1718) * w;
                RD(float, p, 0x1714) = RD(float, p, 0x1714) * w;
                RD(float, p, 0x171C) = RD(float, p, 0x171C) * w;
            }
        }
    }
    // (2) per-group records of the second descriptor
    if (RD(void*, self, 0x2648)) {
        long k;
        for (k = 0; k < 0x40; k++) {
            char* r5 = (char*)self + 0x1C * k;
            if (!RD(void*, r5, 0x108)) continue;
            void* p104 = RD(void*, r5, 0x104);
            if (RD(unsigned long, self, 0x800 + k * 4) != (unsigned long)p104) {
                RD(void*, self, 0x800 + k * 4) = p104;
                RD(long, self, 0x900 + k * 4) = RD(long, self, 0xA00 + k * 4);
            }
            float f29 = RD(float, r5, 0x10C);
            void* r26 = RD(void*, r5, 0x108);
            long tmp;
            long typ = RD(long, p104, 0x14);
            if (typ == 3 || typ == 2) {
                void* r4 = RD(void*, r5, 0x114);
                long b;
                if (r4) {
                    b = SLib_Blend<long>(RD(long, self, 0x900 + k * 4), RD(long, r4, 8), RD(float, r5, 0x118));
                } else {
                    b = RD(long, RD(char*, self, 0x1100) + k * 0x2C, 8);
                }
                tmp = SLib_Blend<long>(b, RD(long, r26, 8), f29);
            } else {
                tmp = SLib_Blend<long>(RD(long, self, 0x900 + k * 4), RD(long, r26, 8), f29);
            }
            SLib_Clamp<long>(tmp, -10000, 600);
            RD(long, RD(char*, self, 0x1100) + k * 0x2C, 8) = tmp;
        }
    }
    // (3) group usage and send tables; (4) the group sends of the second descriptor; (5) virtual update
    if (RD(void*, self, 0x2648)) {
        long tmpv[0x40];
        memset(tmpv, 0, 0x100);
        long k;
        unsigned long off = 0;
        for (k = 0; k < RD(long, RD(void*, self, 0x2648), 0x10); k++, off += 4) {
            char* elem = RD(char*, RD(void*, self, 0x2648), 0x14) + 0;
            unsigned long gid = RD(unsigned long, RD(void**, RD(void*, self, 0x2648), 0x14)[k], 0);
            (void)elem;
            tmpv[gid] = fn_801CA984(self, gid);
            SLib_Clamp<long>(tmpv[gid], -10000, 600);
            RD(unsigned short, self, gid * 2) = u_GetGroupUsage__12SLib_routingCFl(self, gid);
            char* base = (char*)lbl_804BF160 + 0x30 * gid;
            long j;
            for (j = 0; j < 4; j++) {
                char* send = base + 0xC * j;
                Clear__13SLib_aux_sendFv(send);
                RD(long, send, 0) = 16;
                unsigned long flags = 0;
                i_GetGroupSend__12SLib_routingCFllP13SLib_aux_sendRUl(self, gid, j, send, &flags);
                SLib_Clamp<long>(RD(long, send, 4), -10000, 600);
            }
            for (j = 0; j < 3; j++) {
                RD(long, self, 0x1404 + gid * 12 + j * 4) = fn_801CA8D8(self, gid, (void*)j);
            }
        }
        // (4) rebuild the group send slots from the table
        for (k = 0, off = 0; k < RD(long, RD(void*, self, 0x2648), 0x10); k++, off += 4) {
            unsigned long gid = RD(unsigned long, RD(void**, RD(void*, self, 0x2648), 0x14)[k], 0);
            RD(long, RD(char*, self, 0x1100) + gid * 0x2C, 8) = tmpv[gid];
            char* base = (char*)lbl_804BF160 + 0x30 * gid;
            long j;
            for (j = 0; j < 4; j++) {
                char* send = base + 0xC * j;
                char* grp = RD(char*, self, 0x1100) + gid * 0x2C;
                if (RD(unsigned long, send, 0) & 0x10) {
                    char* slot = RD(char*, grp, 0x14 + j * 4);
                    if (slot) __dt__13SLib_aux_sendFv(slot, 1);
                    RD(void*, grp, 0x14 + j * 4) = 0;
                } else {
                    char* slot = RD(char*, grp, 0x14 + j * 4);
                    if (slot) Copy__13SLib_aux_sendFPC13SLib_aux_send(slot, send);
                    else RD(void*, grp, 0x14 + j * 4) = po_Duplicate__13SLib_aux_sendCFv(send);
                }
            }
        }
        memset((char*)self + 0x80, 0, 0x80);
    }
    // (5) virtual update of the four aux slots of the SLib
    for (long i = 0; i < 4; i++) {
        void* o = RD(void*, slib, 0xA54 + i * 4);
        void** vt = *(void***)o;
        ((void (*)(void*, void*))vt[0x14 / 4])(o, slib);
    }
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
// NONMATCHING: 78.3% float accumulator registers (sum / count)
extern "C" long fn_801CA984(void* self, long id) {
    if (id & 0x80000000) {
        void* d = RD(void*, self, 0x264C);
        if (!d) return 0;
        float sum = lbl_8054F060;
        float cnt = lbl_8054F060;
        long k;
        char* list = RD(char*, d, 0x14);
        for (k = 0; k < RD(long, d, 0x10); k++) {
            char* e = list + k * 0x20;
            if (id & (1 << RD(unsigned long, e, 0))) {
                sum += fGetfVolFromiVol__4SLibFl(RD(long, e, 4));
                cnt += lbl_8054F078;
            }
        }
        if (cnt != lbl_8054F060) return iGetiVolFromfVol__4SLibFf(sum / cnt);
        return -10000;
    }
    if (id >= 0x40) return 0;
    char* g = RD(char*, self, 0x1100) + id * 0x2C;
    if (id == RD(long, g, 4)) return RD(long, g, 8) + RD(long, (char*)self + 0x1000, id * 4);
    long r = fn_801CA984(self, RD(long, g, 4));
    return RD(long, (char*)self + 0x1000, id * 4) + r + RD(long, g, 8);
}

// ---- 0x801CAB0C: SLib_routing::i_GetGroupOutput (const, recursive)
// NONMATCHING: 91.6% branch layout
extern "C" long i_GetGroupOutput__12SLib_routingCFl(const void* self, long id) {
    if (id & 0x80000000) return id;
    if (id >= 0x40) return id;
    char* g = RD(char*, self, 0x1100) + id * 0x2C;
    if (id == RD(long, g, 4)) return id;
    return i_GetGroupOutput__12SLib_routingCFl(self, RD(long, g, 4));
}

// ---- 0x801CAB70: SLib_routing::i_GetGroupSend (const, recursive, accumulates send values)
// NONMATCHING: 94.7% branch layout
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
                Copy__13SLib_aux_sendFPC13SLib_aux_send(out, snd);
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
