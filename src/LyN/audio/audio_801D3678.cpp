// SLib group / ginsert (sound insert list) functions of packet D0333: engine 0x801D3678-0x801D42D8.
// Layouts (raw offsets):
//   SLib_group (0x2C bytes):  +0x0/+0x4/+0x8/+0x10 u32 params, +0xC item count, +0x14..+0x23 four SLib_aux_send* slots,
//                             +0x24 SLib_ginsert** items (count entries), +0x28 zeroed by the ctor.
//   SLib_ginsert (base, 0xC): +0x0 vtable, +0x4 id (-1 default), +0x8 float (0.0).
//     vtable: slot +0x8 virtual dtor(flag), +0xC Load(cur), +0x10 po_Duplicate(), +0x14 Copy(src), +0x18 u_GetRAMSize(size).
//   SLib_ginsert_pan (0x24): +0x4 id (0), +0xC..+0x20 six floats.   vtable lbl_8044F9B8.
//   SLib_ginsert_filter (0x10): +0x4 id (1), +0xC long (5000 default).   vtable lbl_8044F9D8.
// Heap: lbl_804A807C (fn_8001CBD8 alloc, fn_800403C4 free, fn_800404E8 realloc). Cursor reads: fn_8002CCDC/CD98/CE54.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // engine heap
extern char lbl_8044F998[];                      // vtable of SLib_ginsert (base)
extern char lbl_8044F9B8[];                      // vtable of SLib_ginsert_pan
extern char lbl_8044F9D8[];                      // vtable of SLib_ginsert_filter

extern "C" void* fn_8001CBD8(void*, unsigned long);             // heap alloc
extern "C" void fn_800403C4(void*, void*);                      // heap free
extern "C" void* fn_800404E8(void*, void*, unsigned long);      // heap realloc
extern "C" void* fn_800400DC(void*, unsigned long, void*);      // pool alloc with a per-type pool
extern "C" void* fn_80076B78(unsigned long);                    // alloc for the insert factory
extern "C" unsigned long* fn_802CC540(long);                    // current sound context
extern "C" void* memset(void*, int, unsigned long);
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);  // read a 32-bit tag/value from the cursor
extern "C" unsigned long fn_8002CD98(void*, long, long);
extern "C" float fn_8002CE54(void*, long, long);
extern "C" void fn_8002DD9C(void*, void*, unsigned char, const char*);
void Priv_ReadDOEf32(float*, void**, unsigned char, const char*);
void Priv_ReadDOEi32(unsigned long*, void**, unsigned char, const char*);
extern "C" void* fn_801BB058(void*, void*);                     // reads one SLib_aux_send from the cursor
extern "C" long LPF_ConvertGainToFc__4SLibFl(long);

// SLib_aux_send (defined in another packet)
extern "C" void* __ct__13SLib_aux_sendFv(void*);
extern "C" void __dt__13SLib_aux_sendFv(void*, short);
extern "C" void Copy__13SLib_aux_sendFPC13SLib_aux_send(void*, const void*);
extern "C" void* po_Duplicate__13SLib_aux_sendCFv(const void*);
extern "C" unsigned long u_GetRAMSize__13SLib_aux_sendCFUl(const void*, unsigned long);

extern "C" void* __ct__21SLib_ginsert_3dvolumeFv(void*);
extern "C" void* __ct__10SLib_groupFv(void*);
extern "C" void* __ct__19SLib_ginsert_filterFv(void*);
extern "C" void* fn_801D3CA8(void*);
extern "C" void* fn_801D3CC8(void*, short);
extern "C" void* fn_801D3D9C(void*);
extern "C" void* fn_801D3D18(long);
extern "C" void fn_801D4120(void*, void*);
extern "C" void* fn_801D41D8(void*, void*);

// Vtable slots: the vptr is the address of the vtable symbol; slot N is at vptr + 0x8 + 4*index.
#define VSLOT(vt, off) (*(void**)((char*)(vt) + (off)))

// The four u32 params are `mutable`: Copy() reads them through a pointer to const, and CodeWarrior hoists loads
// from a const parameter above the stores to `this`; the target copies them one by one (lwz r0 / stw r0), which
// is what it does for members that a const object may still change. (Only Copy() depends on this.)
struct SLib_group {
    mutable long x0;
    mutable long x4;
    mutable long x8;
    long count;                   // 0x0C
    mutable long x10;
    void* aux[4];                 // 0x14: SLib_aux_send*
    void** items;                 // 0x24: SLib_ginsert*
    long x28;
    SLib_group();
    ~SLib_group();
    void FreeContents();
    void Copy(const SLib_group* src);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct SLib_ginsert;

// Virtual interface of SLib_ginsert (vtable slots: +0x8 dtor, +0xC Load, +0x10 po_Duplicate, +0x14 Copy, +0x18 u_GetRAMSize).
struct SLib_ginsert_iface {
    virtual ~SLib_ginsert_iface();
    virtual void* Load(void* cur);
    virtual void* po_Duplicate();
    virtual void Copy(void* src);
    virtual unsigned long u_GetRAMSize(unsigned long arg);
};

struct SLib_ginsert_pan {
    void* vt;                     // 0x00
    long id;                      // 0x04
    float f8;                     // 0x08
    float fC, f10, f14, f18, f1C, f20;
    void Copy(SLib_ginsert* src);
    SLib_ginsert_pan* po_Duplicate();
};

struct SLib_ginsert_filter {
    void* vt;                     // 0x00
    long id;                      // 0x04
    float f8;                     // 0x08
    long x0C;                     // 0x0C
    SLib_ginsert_filter();
    ~SLib_ginsert_filter();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct SLib_cur_init_ { unsigned long w[6]; float f; };      // 0x1C struct cleared by fn_801D42B0

// ---- 0x801D3678: SLib_group::SLib_group()
SLib_group::SLib_group() {
    x0 = 0;
    x4 = 0;
    x8 = 0;
    count = 0;
    x10 = 0;
    memset(aux, 0, 0x10);
    items = 0;
    x28 = 0;
}

// ---- 0x801D36D4: SLib_group::~SLib_group() (deleting form: flag > 0 frees the object)
SLib_group::~SLib_group() {
    FreeContents();
}

// ---- 0x801D372C: SLib_group::FreeContents()
void SLib_group::FreeContents() {
    long i;
    for (i = 0; i < count; i++) {
        SLib_ginsert_iface* p = (SLib_ginsert_iface*)items[i];
        if (p) {
            delete p;
        }
        items[i] = 0;
    }
    count = 0;
    if (items) {
        fn_800403C4(lbl_804A807C, items);
    }
    items = 0;
    for (i = 0; i < 4; i++) {
        if (aux[i]) {
            __dt__13SLib_aux_sendFv(aux[i], 1);
        }
        aux[i] = 0;
    }
}

// ---- 0x801D3804: SLib_group::Copy(const SLib_group*)
void SLib_group::Copy(const SLib_group* src) {
    long i;
    x0 = src->x0;
    x4 = src->x4;
    x8 = src->x8;
    x10 = src->x10;
    for (i = 0; i < count; i++) {
        SLib_ginsert_iface* p = (SLib_ginsert_iface*)items[i];
        if (p) {
            delete p;
        }
        items[i] = 0;
    }
    if (src->count != 0) {
        count = src->count;
        items = (void**)fn_800404E8(lbl_804A807C, items, count * 4);
        for (i = 0; i < count; i++) {
            SLib_ginsert_iface* p = (SLib_ginsert_iface*)src->items[i];
            if (p) {
                items[i] = p->po_Duplicate();
            }
        }
    } else {
        if (items) {
            fn_800403C4(lbl_804A807C, items);
            items = 0;
            count = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        void* s = src->aux[i];
        if (s) {
            if (aux[i]) {
                Copy__13SLib_aux_sendFPC13SLib_aux_send(aux[i], s);
            } else {
                aux[i] = po_Duplicate__13SLib_aux_sendCFv(s);
            }
        } else {
            if (aux[i]) {
                __dt__13SLib_aux_sendFv(aux[i], 1);
                aux[i] = 0;
            }
        }
    }
}

// ---- 0x801D39B0: duplicate a group into a new heap object (returns the new group or 0)
extern "C" void* fn_801D39B0(const SLib_group* src) {
    void* p = fn_8001CBD8(lbl_804A807C, 0x2C);
    if (p) {
        p = __ct__10SLib_groupFv(p);
    }
    ((SLib_group*)p)->Copy(src);
    return p;
}

// ---- 0x801D3A0C: SLib_group::Load(cursor): reads the group header, items and aux slots; returns the cursor
extern "C" void* fn_801D3A0C(SLib_group* self, void* cur) {
    long i;
    unsigned long tag = fn_8002CCDC(&cur, 2, 0, 0);
    self->x0 = fn_8002CD98(&cur, 2, 0);
    self->x4 = fn_8002CD98(&cur, 2, 0);
    self->x8 = fn_8002CD98(&cur, 2, 0);
    self->count = fn_8002CD98(&cur, 2, 0);
    if (self->count != 0) {
        self->items = (void**)fn_8001CBD8(lbl_804A807C, self->count * 4);
        for (i = 0; i < self->count; i++) {
            self->items[i] = fn_801D3D18((long)fn_8002CCDC(&cur, 2, 0, 0));
            if (self->items[i]) {
                cur = ((SLib_ginsert_iface*)self->items[i])->Load(cur);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (fn_8002CCDC(&cur, 2, 0, 0)) {
            void* o = fn_8001CBD8(lbl_804A807C, 0xC);
            if (o) {
                o = __ct__13SLib_aux_sendFv(o);
            }
            self->aux[i] = o;
            cur = fn_801BB058(self->aux[i], cur);
        }
    }
    if (tag < 1) {
        return cur;
    }
    self->x10 = fn_8002CCDC(&cur, 2, 0, 0);
    return cur;
}

// ---- 0x801D3BB8: SLib_group::Find(id): first item whose id (+0x4) equals id, else 0
extern "C" void* fn_801D3BB8(SLib_group* self, long id) {
    for (long i = 0; i < self->count; i++) {
        void* p = self->items[i];
        if (id == *(long*)((char*)p + 0x4)) {
            return p;
        }
    }
    return 0;
}

// ---- 0x801D3BF8: RAM size of a group and all its items and aux slots
extern "C" unsigned long fn_801D3BF8(SLib_group* self, unsigned long arg) {
    unsigned long total = self->count * 4 + 0x2C;
    for (long i = 0; i < self->count; i++) {
        SLib_ginsert_iface* p = (SLib_ginsert_iface*)self->items[i];
        total += p->u_GetRAMSize(arg);
    }
    for (unsigned long k = 0; k < 4; k++) {
        if (self->aux[k]) {
            total += u_GetRAMSize__13SLib_aux_sendCFUl(self->aux[k], arg);
        }
    }
    return total;
}

// ---- 0x801D3CA8: SLib_ginsert base ctor
extern "C" void* fn_801D3CA8(void* self) {
    *(void**)self = lbl_8044F998;
    *(long*)((char*)self + 0x4) = -1;
    *(float*)((char*)self + 0x8) = 0.0f;
    return self;
}

// ---- 0x801D3D18: insert factory: type 0 = pan, 1 = filter, 2 = 3dvolume, else 0
extern "C" void* fn_801D3D18(long type) {
    void* p = 0;
    switch (type) {
    case 0:
        p = fn_80076B78(0x24);
        if (p) {
            p = fn_801D3D9C(p);
        }
        return p;
    case 1:
        p = fn_80076B78(0x10);
        if (p) {
            p = __ct__19SLib_ginsert_filterFv(p);
        }
        return p;
    case 2:
        p = fn_80076B78(0x1C);
        if (p) {
            p = __ct__21SLib_ginsert_3dvolumeFv(p);
        }
        return p;
    default:
        return 0;
    }
}

// ---- 0x801D3D9C: SLib_ginsert_pan ctor
extern "C" void* fn_801D3D9C(void* self) {
    fn_801D3CA8(self);
    *(void**)self = lbl_8044F9B8;
    *(long*)((char*)self + 0x4) = 0;
    *(float*)((char*)self + 0xC) = 1.0f;
    *(float*)((char*)self + 0x10) = 1.0f;
    *(float*)((char*)self + 0x14) = -1.0f;
    *(float*)((char*)self + 0x18) = -1.0f;
    *(float*)((char*)self + 0x1C) = 1.0f;
    *(float*)((char*)self + 0x20) = 1.0f;
    return self;
}

// ---- 0x801D3E00: deleting dtor of a 0x24-byte SLib_ginsert subclass (base dtor, then free if flag > 0)
extern "C" void* fn_801D3E00(void* self, short flags) {
    if (self) {
        fn_801D3CC8(self, 0);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// ---- 0x801D3E5C: SLib_ginsert_pan::Load(cursor): six floats when the tag is >= 1
extern "C" void* fn_801D3E5C(void* self, void* cur) {
    if (fn_8002CCDC(&cur, 2, 0, 0) < 1) {
        return cur;
    }
    float* f = (float*)((char*)self + 0xC);
    f[0] = fn_8002CE54(&cur, 2, 0);
    f[1] = fn_8002CE54(&cur, 2, 0);
    f[2] = fn_8002CE54(&cur, 2, 0);
    f[3] = fn_8002CE54(&cur, 2, 0);
    f[4] = fn_8002CE54(&cur, 2, 0);
    f[5] = fn_8002CE54(&cur, 2, 0);
    return cur;
}

// ---- 0x801D3F28: SLib_ginsert_pan::Copy(SLib_ginsert*): copies the six floats and f8
void SLib_ginsert_pan::Copy(SLib_ginsert* src) {
    SLib_ginsert_pan* s = (SLib_ginsert_pan*)src;
    fC = s->fC;
    f10 = s->f10;
    f14 = s->f14;
    f18 = s->f18;
    f1C = s->f1C;
    f20 = s->f20;
    f8 = s->f8;
}

// ---- 0x801D3F64: SLib_ginsert_pan::po_Duplicate(): pool-allocates a pan, constructs it and copies this into it
SLib_ginsert_pan* SLib_ginsert_pan::po_Duplicate() {
    unsigned long* cur = fn_802CC540(0);
    unsigned long idx;
    char* h = lbl_804A807C;
    if (cur) {
        idx = cur[*(unsigned long*)(h + 0x388)];
    } else {
        idx = 0;
    }
    void* pool = *(void**)(h + idx * 0x2C + 0x3C);
    void* p = fn_800400DC(lbl_804A807C, 0x24, pool);
    if (p) {
        p = fn_801D3D9C(p);
    }
    ((SLib_ginsert_iface*)p)->Copy(this);
    return (SLib_ginsert_pan*)p;
}

// ---- 0x801D4000: SLib_ginsert_pan::u_GetRAMSize(unsigned long) const
extern "C" unsigned long fn_801D4000(const void*, unsigned long) {
    return 0x24;
}

// ---- 0x801D4008: SLib_ginsert_filter ctor
SLib_ginsert_filter::SLib_ginsert_filter() {
    fn_801D3CA8(this);
    vt = lbl_8044F9D8;
    id = 1;
    x0C = 5000;
}

// ---- 0x801D4054: SLib_ginsert_filter dtor (deleting form)
SLib_ginsert_filter::~SLib_ginsert_filter() {
    fn_801D3CC8(this, 0);
}

// ---- 0x801D40B0: SLib_ginsert_filter::Load(cursor): reads the gain value, converting it when the tag is 0
extern "C" void* fn_801D40B0(void* self, void* cur) {
    unsigned long tag = fn_8002CCDC(&cur, 2, 0, 0);
    long v = fn_8002CCDC(&cur, 2, 0, 0);
    ((SLib_ginsert_filter*)self)->x0C = v;
    if (tag == 0) {
        ((SLib_ginsert_filter*)self)->x0C = LPF_ConvertGainToFc__4SLibFl(v);
    }
    return cur;
}

// ---- 0x801D4120: SLib_ginsert_filter::Copy(SLib_ginsert*): copies x0C and f8
extern "C" void fn_801D4120(void* self, void* src) {
    ((SLib_ginsert_filter*)self)->x0C = ((SLib_ginsert_filter*)src)->x0C;
    ((SLib_ginsert_filter*)self)->f8 = ((SLib_ginsert_filter*)src)->f8;
}

// ---- 0x801D4134: SLib_ginsert_filter::po_Duplicate(): pool-allocates a filter, constructs it, copies this into it
extern "C" void* fn_801D4134(void* self) {
    unsigned long* cur = fn_802CC540(0);
    unsigned long idx;
    char* h = lbl_804A807C;
    if (cur) {
        idx = cur[*(unsigned long*)(h + 0x388)];
    } else {
        idx = 0;
    }
    void* pool = *(void**)(h + idx * 0x2C + 0x3C);
    void* p = fn_800400DC(lbl_804A807C, 0x10, pool);
    if (p) {
        p = __ct__19SLib_ginsert_filterFv(p);
    }
    ((SLib_ginsert_iface*)p)->Copy(self);
    return p;
}

// ---- 0x801D41D0: SLib_ginsert_filter::u_GetRAMSize(unsigned long) const
extern "C" unsigned long fn_801D41D0(const void*, unsigned long) {
    return 0x10;
}

// ---- 0x801D41D8: cursor reader for a 0x1C-byte object (tag, a few values, optional extra value)
extern "C" void* fn_801D41D8(void* self, void* cur) {
    unsigned long tag = fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002DD9C(0, &cur, 1, 0);
    Priv_ReadDOEi32(0, (void**)&cur, 1, 0);
    fn_8002DD9C(0, &cur, 1, 0);
    Priv_ReadDOEi32(0, (void**)&cur, 1, 0);
    fn_8002DD9C(0, &cur, 1, 0);
    Priv_ReadDOEf32(0, (void**)&cur, 1, 0);
    if (tag != 0) {
        Priv_ReadDOEi32(0, (void**)&cur, 1, 0);
    }
    return cur;
}

// ---- 0x801D42B0: clears a 0x1C-byte sub-object (six words and a 0.0f float)
extern "C" void fn_801D42B0(void* p) {
    SLib_cur_init_* s = (SLib_cur_init_*)p;
    s->w[1] = 0;
    s->w[2] = 0;
    s->w[3] = 0;
    s->w[4] = 0;
    s->w[5] = 0;
    s->f = 0.0f;
    s->w[0] = 0;
}

// Defined after its callers (fn_801D3E00, SLib_ginsert_filter dtor): the target calls it out of line, so it must not be inlined.
// ---- 0x801D3CC8: SLib_ginsert base dtor (deleting form)
extern "C" void* fn_801D3CC8(void* self, short flags) {
    if (self) {
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}
