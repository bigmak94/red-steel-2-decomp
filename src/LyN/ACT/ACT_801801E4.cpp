// ACT engine functions 0x801801E4-0x80181674 (packet D0544): the ACT_Holder (a list of visual instances with
// per-slot arrays), its pool-allocated OBJ nodes, and the load / refresh routines around it.
// Layouts (raw offsets, from the asm):
//   ACT_Holder: +0x00 vtable (lbl_8044E280), +0x08 u16 kind, +0x0A u16 tag (0x31), +0x18 owner OBJ*,
//     +0x20 u32 count A, +0x24 / +0x28 / +0x2C u32 arrays of count A (+0x24 = K3D_GraphicInstance*,
//     +0x28 = resolved source instance, +0x2C zeroed), +0x30 u32, +0x34 u32 (-1 initially),
//     +0x38 u32 count B, +0x3C / +0x40 / +0x44 u32 arrays of count B (+0x3C instance, +0x40 key, +0x44 value).
//   K3D_GraphicInstance: +0x8 flags, +0x14 / +0xC4 u32 (render key), +0x12C, +0x134 (ptr), +0x138 (ptr).
//   ACT_Pool (*lbl_8054DD94, a pointer): +0x0 block table, +0x4 count, +0x8 cap, +0xC entries per block, +0x10 align.
//     Pool block: +0x0 0, +0x4 entries, +0x8 0, +0xC data (entries of 0x9C bytes, first word = next free).
// Virtual slots: a vtable slot at offset 8 + 4*N is virtual function N (see ACT_VCall below).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];          // engine heap
extern char lbl_8044E280[];               // vtable of ACT_Holder
extern char* lbl_8054DD84;                // ViD singleton
extern char* lbl_8054DD80;                // BIG (resource) singleton
extern char* lbl_8054E178;                // K3D render root

extern "C" void* fn_80007368(void* heap);                                  // heap header (+0x24 = pool id)
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long pool);   // alloc
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, unsigned long pool);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);     // realloc
extern "C" void fn_800403C4(void* heap, void* p);                          // free
extern "C" void fn_80120F20(void* self);                                   // base ctor
extern "C" void fn_80120F5C(void* self, long flag);                        // base dtor
extern "C" void* fn_80168748(unsigned long size);                          // node alloc
extern "C" long fn_8006F374(void* pool, unsigned long newcap);             // pool grow
extern "C" void* fn_8011326C(void* block);                                 // take a free entry of a block
extern "C" void fn_801109FC(void* src, long a, long b);
extern "C" void fn_8010FB3C(void* obj, void* m);
extern "C" void fn_8012107C(void* self, unsigned long a4, void* ret, unsigned long a5);
extern "C" unsigned long fn_801216E8(void* holder, void* key, unsigned long arg);
extern "C" void fn_801217E8(void* holder, unsigned long arg);
extern "C" unsigned long fn_8002CCDC(void* cursor, long a, long b, long c); // read u32 from a cursor
extern "C" void fn_8002D1D0(void* out, void* cursor, long a, long b);      // read a matrix from a cursor
extern "C" void fn_80025094(void* p, long a, long b, long c);
extern "C" void fn_80076C38(void* vid, void* p, void* q);
extern "C" unsigned long fn_8003101C(void* big, void* self, void* out, long a, long b, long c);
extern "C" long fn_800312A4(void* a, void* b, void* cb, unsigned long c, unsigned long d);
extern "C" void LOA_ResolveKey__FP3BIGPUlUlPc(void* big, unsigned long* key, unsigned long a, char* b);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" void fn_800073FC(const char* fmt, ...);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void memset_generic(void* d, long c, unsigned long n);
extern "C" void* __ct__18K3D_VisualInstanceFv(void* self);
extern "C" void Duplicate__18K3D_VisualInstanceFRC18K3D_VisualInstance(void* self, const void* src);
extern "C" void SetVertexFormat__23K3D_VertexFormatManagerFPP16K3D_VertexFormatP16K3D_VertexFormat(void* mgr, void* a, void* b);
extern "C" void OBJListInsert__3ViDFP3OBJ(void* vid, void* obj);
extern "C" unsigned long p_Callback_LoadVisual__10K3D_visualFP10LOA_tt_Ref(void* ref);   // K3D_visual::p_Callback_LoadVisual
extern "C" void fn_80180630(void* self, unsigned long key);
extern "C" long fn_80180A98(void);
extern "C" long fn_80180EF0(void* p1, unsigned long p2, void* p3, void* p4);
extern "C" unsigned long fn_80180AA0(void* self);
extern "C" void fn_801804B4(void* self, unsigned long key1, unsigned long key2, void* value);
extern "C" void* fn_80180378(void* value, void* obj);

struct MTH_tt_TrMatrix { char pad[0x90]; };

struct OBJ {
    OBJ();
    static inline __attribute__((always_inline)) void* operator new(unsigned long size);
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long idx);
    void* pt_GetMatrixInit();
    void* pt_GetMatrixOld();
    void AllocMatrix(MTH_tt_TrMatrix* m);
    char p00[0x2C];
    char sub2C[0x70];                 // +0x2C registered sub-object (fn_80025094 / fn_80076C38)
};

struct K3D_GraphicInstance {
    void SetMatrix(const MTH_tt_TrMatrix& m);
};

// Virtual dispatch: a real class so the vtable loads match. Slot N sits at vtable offset 8 + 4*N.
struct ACT_VCall {
    virtual void s0(long flag);       // 0x08 (deleting dtor)
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();                // 0x24
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void* s24();              // 0x68
    virtual void* s25(unsigned long a, unsigned long b);   // 0x6C
};

struct ACT_Holder {
    void* vptr;                       // +0x00
    char pad04[0x04];
    unsigned short kind;              // +0x08
    unsigned short tag;               // +0x0A
    char pad0C[0x0C];
    char* owner;                      // +0x18
    char pad1C[0x04];
    unsigned long n20;                // +0x20 count A
    unsigned long* a24;               // +0x24
    unsigned long* a28;               // +0x28
    unsigned long* a2C;               // +0x2C
    unsigned long n30;                // +0x30
    unsigned long n34;                // +0x34
    unsigned long n38;                // +0x38 count B
    unsigned long* a3C;               // +0x3C
    unsigned long* a40;               // +0x40
    unsigned long* a44;               // +0x44
};

struct ACT_Pool {
    unsigned long** blocks;           // +0x00
    unsigned long count;              // +0x04
    unsigned long cap;                // +0x08
    unsigned long perBlock;           // +0x0C
    unsigned long align;              // +0x10
};

extern ACT_Pool* lbl_8054DD94;            // OBJ node pool (records of 0x9C bytes)

struct ACT_PoolBlock {                    // pool block header, records follow (free list through word 0)
    unsigned long head;               // +0x00 first free record
    unsigned long count;              // +0x04
    unsigned long used;               // +0x08
    char* recs;                       // +0x0C
};

#define U32AT(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTRAT(p, o) (*(char**)((char*)(p) + (o)))

// Removes row i from two parallel arrays of COUNT entries (the loop shifts the tail down by one).
#define ACT_ROW_REMOVE(i, ARR1, ARR2, COUNT) \
    { unsigned long _k; for (_k = (i) + 1; _k < (COUNT); _k++) { ARR1[_k - 1] = ARR1[_k]; ARR2[_k - 1] = ARR2[_k]; } COUNT--; }

// Holder constructor: base ctor, vptr, defaults.
extern "C" ACT_Holder* fn_801801E4(ACT_Holder* self) {
    fn_80120F20(self);
    self->vptr = lbl_8044E280;
    self->tag = 0x31;
    self->n34 = (unsigned long)-1;
    self->n30 = 0;
    self->n20 = 0;
    self->n38 = 0;
    self->a24 = 0;
    self->a3C = 0;
    self->a28 = 0;
    self->a2C = 0;
    self->a40 = 0;
    self->a44 = 0;
    return self;
}

// Holder destructor (flag > 0 also frees the object itself).
extern "C" ACT_Holder* fn_80180258(ACT_Holder* self, long flags) {
    if (self) {
        self->vptr = lbl_8044E280;
        if (self->a24) { fn_800403C4(lbl_804A807C, self->a24); self->a24 = 0; }
        if (self->a3C) { fn_800403C4(lbl_804A807C, self->a3C); self->a3C = 0; }
        if (self->a28) { fn_800403C4(lbl_804A807C, self->a28); self->a28 = 0; }
        if (self->a2C) { fn_800403C4(lbl_804A807C, self->a2C); self->a2C = 0; }
        if (self->a40) { fn_800403C4(lbl_804A807C, self->a40); self->a40 = 0; }
        if (self->a44) { fn_800403C4(lbl_804A807C, self->a44); self->a44 = 0; }
        if ((short)flags > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Holder allocation: 0x48 bytes from the engine heap (current pool id), then the constructor.
inline __attribute__((always_inline)) void* ACT_HolderNew() {
    void* p = fn_800400DC(lbl_804A807C, 0x48, U32AT(fn_80007368(lbl_804A807C), 0x24));
    if (p) p = fn_801801E4((ACT_Holder*)p);
    return p;
}

// Holder allocation (when obj == 0) and owner store.
extern "C" void* fn_80180378(void* value, void* obj) {
    obj = obj ? obj : ACT_HolderNew();
    ((ACT_Holder*)obj)->owner = (char*)value;
    return obj;
}

// fn_80180378 is small enough to be auto-inlined here, but the target calls it: no inlining in its callers.
#pragma push
#pragma dont_inline on
extern "C" void* fn_801803E8(void* a, void* value, void* obj) {
    return fn_80180378(value, obj);
}
#pragma pop

// Virtual deleting-dtor helper: unless flagged, runs the base dtor, then (with an owner) the vtable dtor of self.
extern "C" void fn_801803F4(void* self, void* owner, long flag) {
    if (flag == 0) {
        fn_80120F5C(self, (long)owner);
        if (owner && self) ((ACT_VCall*)self)->s0(1);
    }
}

// Calls the virtual slot 0x6C of self, then the post-process helper.
extern "C" void* fn_80180454(void* self, unsigned long a4, unsigned long a5, unsigned long a6) {
    void* ret = ((ACT_VCall*)self)->s25(a4, a6);
    fn_8012107C(self, a4, ret, a5);
    return ret;
}

// Adds (key1, key2) -> value to the holder's three parallel arrays, or updates an existing entry.
extern "C" void fn_801804B4(void* selfp, unsigned long key1, unsigned long key2, void* value) {
    ACT_Holder* self = (ACT_Holder*)selfp;
    unsigned long n = self->n38;
    unsigned long i;
    for (i = 0; i < n; i++) {
        if ((void*)self->a3C[i] == (void*)key1 && (void*)self->a40[i] == (void*)key2) {
            self->a44[i] = (unsigned long)value;
            return;
        }
    }
    if (n == 0) {
        self->a3C = (unsigned long*)fn_800400DC(lbl_804A807C, 4, U32AT(fn_80007368(lbl_804A807C), 0x24));
        self->a40 = (unsigned long*)fn_800400DC(lbl_804A807C, 4, U32AT(fn_80007368(lbl_804A807C), 0x24));
        self->a44 = (unsigned long*)fn_800400DC(lbl_804A807C, 4, U32AT(fn_80007368(lbl_804A807C), 0x24));
    } else {
        self->a3C = (unsigned long*)fn_800404E8(lbl_804A807C, self->a3C, (n + 1) << 2);
        self->a40 = (unsigned long*)fn_800404E8(lbl_804A807C, self->a40, (self->n38 + 1) << 2);
        self->a44 = (unsigned long*)fn_800404E8(lbl_804A807C, self->a44, (self->n38 + 1) << 2);
    }
    self->a3C[self->n38] = key1;
    self->a40[self->n38] = key2;
    self->a44[self->n38] = (unsigned long)value;
    self->n38++;
}

// OBJ nodes come from a block pool: OBJ::operator new (out of line elsewhere) is inlined here.
inline __attribute__((always_inline)) void* OBJ::operator new(unsigned long) {
    ACT_Pool* pool = lbl_8054DD94;
    for (unsigned long k = 0; k < pool->count; k++) {
        void* r = fn_8011326C(pool->blocks[k]);
        if (r != 0) {
            return r;
        }
    }
    unsigned long al = pool->align;
    unsigned long rem = 0x10 % al;
    unsigned long pad = (rem != 0) ? (al - rem) : 0;
    unsigned long hdr = pad + 0x10;                     // block header, padded to the alignment
    unsigned long size = hdr + pool->perBlock * 0x9C;
    ACT_PoolBlock* blk = (ACT_PoolBlock*)fn_800401B0(lbl_804A807C, size, al, U32AT(fn_80007368(lbl_804A807C), 0x24));
    if (blk != 0) {
        unsigned long n = pool->perBlock;
        char* recs = (char*)blk + hdr;
        blk->head = 0;
        blk->count = n;
        blk->used = 0;
        if (recs != 0) {
            blk->recs = recs;
        } else {
            blk->recs = (char*)blk + 0x10;
        }
        unsigned long m;
        char* w = blk->recs;
        for (m = 0; m < n - 1; m++) {
            *(long*)w = m + 1;
            w += 0x9C;
        }
        *(long*)w = -1;
    }
    long grow;
    if (pool->blocks == 0 || pool->count == pool->cap) {
        unsigned long nc = ((pool->cap * 3) >> 1) + 4;
        if (nc > pool->cap * 2) nc = pool->cap * 2;
        if (nc < 4) nc = 4;
        grow = fn_8006F374(pool, nc);
    } else {
        grow = 1;
    }
    if (grow != 0) {
        pool->blocks[pool->count] = (unsigned long*)blk;
        unsigned long c3 = pool->count + 1;
        if (c3 > pool->cap) {
            fn_8006F374(pool, c3);
        }
        pool->count = c3;
    }
    return fn_8011326C(pool->blocks[pool->count - 1]);
}

// The holder's owner list, or the ViD's default list.
inline __attribute__((always_inline)) char* ACT_HolderOwner(ACT_Holder* h) {
    char* o = h->owner;
    if (o) return o;
    return PTRAT(lbl_8054DD84, 0xC);
}

// NONMATCHING: 98.5% saved-register numbering only (owner/pool/object pointers); logic verified block by block
// Visits the owner's OBJ list and, for each type-3 modifier whose visual has shadow geometry (+0x138) and that the
// holder does not track yet, clones the object from the pool and registers the copy (shadow node).
extern "C" void fn_80180630(void* selfp, unsigned long key) {
    ACT_Holder* self = (ACT_Holder*)selfp;
    char* owner;
    unsigned long geo;
    unsigned long i;
    long idx;
    ACT_VCall* child;
    char* vis;
    OBJ* o;
    unsigned long found;
    unsigned long j;
    OBJ* obj;
    char* src;
    void* dst;
    char* vi;

    owner = ACT_HolderOwner(self);
    for (i = 0; i < U32AT(owner, 0x10); i++) {
        o = *(OBJ**)(PTRAT(owner, 4) + i * U32AT(owner, 8));
        if (o) {
            idx = o->u32_ModifierFindByType(3, 0xFFFFFFFF);
            while (idx != -1) {
                child = *(ACT_VCall**)(PTRAT(o, 0x2C) + idx * U32AT(o, 0x30));
                vis = (char*)child->s24();
                if (vis && (geo = U32AT(vis, 0x138)) != 0 && (key == 0 || ((void*)key != 0 && (void*)key == vis))) {
                    // Skip if the holder already has this (geometry, key) pair.
                    found = 0;
                    for (j = 0; j < self->n38; j++) {
                        if ((void*)self->a3C[j] == (void*)geo &&
                            ((key != 0 && (void*)self->a40[j] == (void*)key) || (key == 0 && self->a44[j] != 0))) {
                            found = 1;
                            break;
                        }
                    }
                    if (!found) {
                        obj = new OBJ;
                        // Copy the source node's state into the new one.
                        U32AT(obj, 0x14) = U32AT(o, 0x14) & ~0x70000000u;
                        U32AT(obj, 0x10) = U32AT(o, 0x10);
                        *(unsigned char*)((char*)obj + 0x75) = *(unsigned char*)((char*)o + 0x75);
                        obj->AllocMatrix((MTH_tt_TrMatrix*)o->pt_GetMatrixInit());
                        U32AT(obj, 0x8) = 0;
                        fn_8010FB3C(obj, o->pt_GetMatrixInit());
                        if (self->kind < 2) {
                            if (U32AT(o, 0x18) & 0x08000000) fn_801109FC(o, 1, 1);
                            src = PTRAT(o, 0);
                            dst = obj->pt_GetMatrixOld();
                            if (dst != src) memcpy(dst, src, 0x90);
                        } else {
                            src = PTRAT(vis, 0x138) + 0x28;
                            dst = obj->pt_GetMatrixOld();
                            if (dst != src) memcpy(dst, src, 0x90);
                        }
                        U32AT(obj, 0x80) = (unsigned long)owner;
                        vi = (char*)child->s25((unsigned long)obj, 0);
                        Duplicate__18K3D_VisualInstanceFRC18K3D_VisualInstance(vi + 0x20, (void*)geo);
                        fn_80025094(obj->sub2C, 4, 1, 1);
                        fn_80076C38(lbl_8054DD84, obj->sub2C, vi);
                        PTRAT(vi, 0x18) = (char*)obj;
                        U32AT(obj, 0x14) |= 0x10000;
                        OBJListInsert__3ViDFP3OBJ(lbl_8054DD84, obj);
                        fn_801804B4(self, geo, (unsigned long)vis, obj);
                    }
                }
                idx = o->u32_ModifierFindByType(3, idx);
            }
        }
    }
}

extern "C" long fn_80180A98(void) {
    return 0;
}

// Load-callback registration: hands fn_80180AA0 to the resource loader.
extern "C" long fn_80180EF0(void* p1, unsigned long p2, void* p3, void* p4) {
    fn_800312A4(p3, p4, (void*)fn_80180AA0, p2, 0);
    return 1;
}

// Loads a holder from a cursor: reads the per-slot counts and arrays, creates the instances, and wires them.
// NONMATCHING: 98.9% kind range test lacks the target's addis +0x10000 (the forms that produce it shift the saved registers); logic verified
// (no inlining: the target calls fn_80180378)
#pragma push
#pragma dont_inline on
extern "C" unsigned long fn_80180AA0(void* selfp) {
    char* self = (char*)selfp;
    unsigned long local_c;
    unsigned long local_8;
    ACT_Holder* h;
    unsigned long i;
    MTH_tt_TrMatrix m;

    local_c = fn_8003101C(lbl_8054DD80, self, &local_8, 0, 0, (long)-1);
    if (local_c == 0) return 0;

    h = (ACT_Holder*)fn_80180378((void*)U32AT(self, 0x8), 0);
    local_c = fn_801216E8(h, (void*)local_c, U32AT(self, 0x4));
    if (local_c == 0) {
        if (h) ((ACT_VCall*)h)->s0(1);
        return 0;
    }
    if (h->kind > 4) h->n30 = fn_8002CCDC(&local_c, 2, 0, 0);
    h->n34 = h->n30;
    h->n20 = fn_8002CCDC(&local_c, 2, 0, 0);

    unsigned long sz;
    sz = h->n20 << 2;
    h->a24 = (unsigned long*)fn_800400DC(lbl_804A807C, sz, U32AT(fn_80007368(lbl_804A807C), 0x24));
    sz = h->n20 << 2;
    h->a28 = (unsigned long*)fn_800400DC(lbl_804A807C, sz, U32AT(fn_80007368(lbl_804A807C), 0x24));
    sz = h->n20 << 2;
    h->a2C = (unsigned long*)fn_800400DC(lbl_804A807C, sz, U32AT(fn_80007368(lbl_804A807C), 0x24));
    memset_generic(h->a24, 0, h->n20 << 2);
    memset_generic(h->a28, 0, h->n20 << 2);
    memset_generic(h->a2C, 0, h->n20 << 2);

    for (i = 0; i < h->n20; i++) {
        void* vi = fn_80168748(0x180);
        if (vi) vi = __ct__18K3D_VisualInstanceFv(vi);
        h->a24[i] = (unsigned long)vi;
        U32AT(h->a24[i], 0xB8) = 0;
        unsigned long rd = fn_8002CCDC(&local_c, 2, 0, 0);
        if (rd) fn_800312A4((void*)rd, (char*)h->a24[i] + 0xB8, (void*)p_Callback_LoadVisual__10K3D_visualFP10LOA_tt_Ref, 0, 0);
        if (h->kind > 1) {
            fn_8002D1D0(&m, &local_c, 2, 0);
            ((K3D_GraphicInstance*)h->a24[i])->SetMatrix(m);
        }
        unsigned long v = fn_8002CCDC(&local_c, 2, 0, 0);
        if (v) h->a28[i] = v;
        if ((unsigned short)(h->kind - 1) <= 1) fn_8002CCDC(&local_c, 2, 0, 0);
    }

    if (h->kind > 3) {
        h->n38 = fn_8002CCDC(&local_c, 2, 0, 0);
        sz = h->n38 << 2;
        h->a3C = (unsigned long*)fn_800400DC(lbl_804A807C, sz, U32AT(fn_80007368(lbl_804A807C), 0x24));
        sz = h->n38 << 2;
        h->a40 = (unsigned long*)fn_800400DC(lbl_804A807C, sz, U32AT(fn_80007368(lbl_804A807C), 0x24));
        sz = h->n38 << 2;
        h->a44 = (unsigned long*)fn_800400DC(lbl_804A807C, sz, U32AT(fn_80007368(lbl_804A807C), 0x24));
        memset_generic(h->a3C, 0, h->n38 << 2);
        memset_generic(h->a40, 0, h->n38 << 2);
        memset_generic(h->a44, 0, h->n38 << 2);
        for (i = 0; i < h->n38; i++) {
            void* vi = fn_80168748(0x180);
            if (vi) vi = __ct__18K3D_VisualInstanceFv(vi);
            h->a3C[i] = (unsigned long)vi;
            unsigned long rd = fn_8002CCDC(&local_c, 2, 0, 0);
            if (rd) fn_800312A4((void*)rd, (char*)h->a3C[i] + 0xB8, (void*)p_Callback_LoadVisual__10K3D_visualFP10LOA_tt_Ref, 0, 0);
            fn_8002D1D0(&m, &local_c, 2, 0);
            ((K3D_GraphicInstance*)h->a3C[i])->SetMatrix(m);
            unsigned long v = fn_8002CCDC(&local_c, 2, 0, 0);
            if (v) h->a40[i] = v;
        }
    }
    fn_801217E8(h, U32AT(self, 0x4));
    return (unsigned long)h;
}
#pragma pop

// NONMATCHING: 98.9% saved-register numbering only (row offset vs geometry pointer in pass 1); logic verified
// Refreshes the holder's render instances: resolves keys, drops stale rows, duplicates shared instances, and
// sets their vertex format and render keys. kind > 3 also runs the second array set and a de-dup pass.
#pragma push
#pragma pool_data on
extern "C" void fn_80180F30(void* selfp) {
    ACT_Holder* self = (ACT_Holder*)selfp;
    char* vol;
    char* inst;
    unsigned long i;
    unsigned long j;
    unsigned long k;

    // Pass 1 (sharp shadows): rows of (a28 = source key, a24 = instance).
    for (i = 0; i < self->n20; i++) {
        unsigned long tmp = self->a28[i];
        if (tmp) LOA_ResolveKey__FP3BIGPUlUlPc(lbl_8054DD80, &tmp, 0, 0);
        if (tmp == 0) {
            fn_8006D598("Warning: Invalid Sharp Shadow Data\n");
            if (PTRAT(self->a24[i], 0xB8)) ((ACT_VCall*)PTRAT(self->a24[i], 0xB8))->s7();
            if (self->a24[i]) ((ACT_VCall*)self->a24[i])->s0(1);
            ACT_ROW_REMOVE(i, self->a28, self->a24, self->n20);
            i--;
        } else {
            self->a28[i] = (unsigned long)((ACT_VCall*)tmp)->s24();
            inst = PTRAT(self->a24[i], 0xB8);
            if (inst) {
                if (U32AT(inst, 0x24) == 0) {
                    ((ACT_VCall*)inst)->s7();
                    if (self->a24[i]) ((ACT_VCall*)self->a24[i])->s0(1);
                    ACT_ROW_REMOVE(i, self->a28, self->a24, self->n20);
                    i--;
                } else {
                    if (self->kind > 1) {
                        MTH_tt_TrMatrix m;
                        memcpy(&m, (char*)self->a24[i] + 0x28, 0x90);
                        Duplicate__18K3D_VisualInstanceFRC18K3D_VisualInstance((void*)self->a24[i], (void*)self->a28[i]);
                        ((K3D_GraphicInstance*)self->a24[i])->SetMatrix(m);
                    } else {
                        Duplicate__18K3D_VisualInstanceFRC18K3D_VisualInstance((void*)self->a24[i], (void*)self->a28[i]);
                    }
                    U32AT(self->a24[i], 0x8) &= ~7u;
                    U32AT(self->a24[i], 0xB8) = (unsigned long)inst;
                    U32AT(self->a24[i], 0xBC) = (unsigned long)inst;
                    SetVertexFormat__23K3D_VertexFormatManagerFPP16K3D_VertexFormatP16K3D_VertexFormat(
                        PTRAT(lbl_8054E178, 0x19E58), (char*)self->a24[i] + 0x148, (void*)U32AT(inst, 0x9C));
                    U32AT(self->a24[i], 0xC4) = 0x74805003;
                    U32AT(self->a24[i], 0x14) = 0x74805003;
                    U32AT(self->a24[i], 0x8) |= 0x20000;
                    if (U32AT(self->a28[i], 0x134) == 0) {
                        U32AT(self->a28[i], 0x134) = self->a24[i];
                    } else {
                        if (self->a24[i]) ((ACT_VCall*)self->a24[i])->s0(1);
                        ACT_ROW_REMOVE(i, self->a28, self->a24, self->n20);
                        i--;
                    }
                }
            } else {
                fn_800073FC("Warning: Sharp Shadow has no geometric data\n");
                if (self->a24[i]) ((ACT_VCall*)self->a24[i])->s0(1);
                ACT_ROW_REMOVE(i, self->a28, self->a24, self->n20);
                i--;
            }
        }
    }

    // Pass 2 (kind > 3, shadow volumes): rows of (a40 = source key, a3C = instance).
    if (self->kind > 3) {
        for (i = 0; i < self->n38; i++) {
            unsigned long tmp = self->a40[i];
            if (tmp == 0) {
                fn_800073FC("Warning: Invalid Shadow Volume Caster Data\n");
                ACT_ROW_REMOVE(i, self->a40, self->a3C, self->n38);
                i--;
            } else {
                LOA_ResolveKey__FP3BIGPUlUlPc(lbl_8054DD80, &tmp, 0, 0);
                if (tmp == 0) {
                    fn_800073FC("Warning: Invalid Shadow Volume Caster Data\n");
                    ACT_ROW_REMOVE(i, self->a40, self->a3C, self->n38);
                    i--;
                } else {
                    self->a40[i] = (unsigned long)((ACT_VCall*)tmp)->s24();
                    vol = PTRAT(self->a3C[i], 0xB8);
                    if (vol) {
                        MTH_tt_TrMatrix m;
                        memcpy(&m, (char*)self->a3C[i] + 0x28, 0x90);
                        Duplicate__18K3D_VisualInstanceFRC18K3D_VisualInstance((void*)self->a3C[i], (void*)self->a40[i]);
                        ((K3D_GraphicInstance*)self->a3C[i])->SetMatrix(m);
                        U32AT(self->a40[i], 0x138) = self->a3C[i];
                        U32AT(self->a3C[i], 0xB8) = (unsigned long)vol;
                        U32AT(self->a3C[i], 0xBC) = (unsigned long)vol;
                        SetVertexFormat__23K3D_VertexFormatManagerFPP16K3D_VertexFormatP16K3D_VertexFormat(
                            PTRAT(lbl_8054E178, 0x19E58), (char*)self->a3C[i] + 0x148, (void*)U32AT(vol, 0x9C));
                        U32AT(self->a3C[i], 0xC4) = 0x64805007;
                        U32AT(self->a3C[i], 0x14) = 0x64805007;
                        U32AT(self->a3C[i], 0x8) |= 0x20000;
                        U32AT(self->a3C[i], 0x12C) = 1;
                    } else {
                        fn_800073FC("Warning: Shadow Volume has no geometric data\n");
                        if (self->a3C[i]) ((ACT_VCall*)self->a3C[i])->s0(1);
                        ACT_ROW_REMOVE(i, self->a40, self->a3C, self->n38);
                        i--;
                    }
                }
            }
        }
    }

    // Pass 3: drop later rows that share an instance with an earlier row.
    for (j = 0; j < self->n20; j++) {
        for (k = j + 1; k < self->n20; k++) {
            if (self->a24[j] && self->a24[k] && U32AT(self->a24[j], 0xB8) == U32AT(self->a24[k], 0xB8)) {
                U32AT(self->a28[k], 0x134) = 0;
                if (self->a24[k]) ((ACT_VCall*)self->a24[k])->s0(1);
                ACT_ROW_REMOVE(k, self->a28, self->a24, self->n20);
                k--;
            }
        }
    }
    fn_80180630(self, 0);
}
#pragma pop
