// SLib instance lists, instance create/destroy and the SLib_prefetch request queue, engine 0x801C8288-0x801C9374, packet D0263.
// SLib object (char* self): three SLib_instance* lists, each a list object with a vptr at +0 (unused slot), elements
// 1-based at +4*n (stored at list+4*(count+1) then count++), count at list+0x104:
//   list A at self+0x8   (count +0x80C, cap 0x200, v01 = count)
//   list B at self+0x810 (count +0x914, cap 0x40)
//   list C at self+0x918 (count +0x99C, cap 0x20)
// SLib_instance: +0x04 owner SLib*, +0x08 flags, +0x0C SLib_file*, +0x10 flag, +0x1C state, +0x228 / +0x22C words.
// SLib_file: +0x00 id, +0x04 u16 type (2 leaf, 3 group: child array +0x18 count +0x14, 5/6 SLib instance list, 7 group:
// child array +0x14 count +0x10), +0x08 SLib_io_file*, +0x10 / +0x14 child counts (see PostRequest).
// SLib_prefetch: vptr +0x00, budget +0x08, pending bytes +0x0C, current entry +0x10, container +0x14 (data +0x14,
// stride +0x18, count +0x20). Entry (SLib_prefetch_tt_Desc, 0x14 bytes): +0x00 id, +0x04 u16 priority, +0x06 u16 flags
// (bit 0 = queued), +0x08 size, +0x0C storage block, +0x10 SLib_file*.

#include "LyN/lyn.h"

#define RD(T, p, o) (*(T*)((char*)(p) + (o)))

struct SLib;
struct SLib_file;
class SLib_instance;
class SLib_prefetch;

extern char lbl_804A807C[0x480];                 // engine heap (K3D heap manager)
extern long lbl_8054E00C;                        // busy flag set around the instance-list teardown
extern long lbl_8054E010;                        // flag set by the instance-list insert
extern char* lbl_8054E004;                       // global SLib object pointer
extern char __vt__13SLib_prefetch[];             // vtable of SLib_prefetch

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);          // alloc
extern "C" void fn_800403C4(void* heap, void* p);                      // free
extern "C" void fn_802AB9F8(void* dst, const void* src, unsigned long n);   // memmove
extern "C" void fn_801B7610(void* self, long flag);
extern "C" void fn_801C6FE8(void* self, long state);
extern "C" void fn_801D2788(void* io, void* storage, unsigned long a, unsigned long size);
extern "C" SLib_instance* fn_801EBAD8(unsigned short type);
extern "C" void fn_80025884(void* c);
extern "C" void fn_80025170(void* c);
extern "C" void fn_80025C5C(void* c, unsigned long key);
extern "C" void* fn_80025A9C(void* c, unsigned long key, long flag);
extern "C" void fn_80025B18(void* c, unsigned long key, void* valp);

struct SLib;
struct SLib_file;
class SLib_instance;
class SLib_prefetch;

class SLib_list {
public:
    virtual void v00();
    virtual unsigned long v01();                 // 0x0C: list count
};

class SLib_io_file {
public:
    void PrefetchDestroy();
};

class SLib_ssi_file {
public:
    void Copy(const SLib_file* f);
};

class SLib_instance {
public:
    enum te_InstanceState { IS_0, IS_1, IS_2, IS_3, IS_4 };

    virtual void v00(long);                      // 0x08
    virtual long v01();                          // 0x0C
    virtual void v02();                          // 0x10
    virtual void v03(long);                      // 0x14
    virtual void v04();                          // 0x18
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(const SLib* snd);           // 0x38
    virtual void v13();
    virtual void v14();                          // 0x40
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(void* c);                   // 0x54

    void I_Destroy();
    void Pause(unsigned long);
    void RqState(te_InstanceState);
    void ResolveRqState();
    long b_Create(SLib* slib, const SLib_file* file);
};

class SLib_prefetch_tt_Desc {
public:
    void Destroy();
    void FreeStorage();
};

class SLib_prefetch {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02(void* e);                   // 0x10

    void DestroyAll();
    void Update();
    long b_LoadStaticPrefetch(const SLib_file* f);
    void CancelRequest(const SLib_prefetch_tt_Desc* e);
    void PostRequest(const SLib_file* f, unsigned long a, unsigned long b, unsigned long c);
    void PostRequest(unsigned long id, unsigned long a, unsigned long b, unsigned long c);
    void SetRequest(SLib_prefetch_tt_Desc* e, unsigned long prio, unsigned long clr, unsigned long set) const;
    SLib_prefetch_tt_Desc* pt_GetEntry(unsigned long id) const;
    void SignalRequestDone(SLib_prefetch_tt_Desc* e, unsigned long flag);
    unsigned long u_GetStorageSize(const SLib_file* f) const;
};

// fn_801C828C view of the SLib object: the three instance lists (vptr, element array, count).
template<int N> struct SLib_ilist_ { void* vt; void* data[N]; unsigned long count; };
struct SLib_lists_ { char p0[8]; SLib_ilist_<0x200> a; SLib_ilist_<0x40> b; SLib_ilist_<0x20> c; };

// SLib_prefetch fields: +0x10 current entry (volatile: the request-done signal comes from the async loader; every
// access reloads it), +0x14 id -> entry container.
struct SLib_prefetch_ { char p0[0x10]; SLib_prefetch_tt_Desc* volatile cur; char map[0x10]; };

// Group views of SLib_file: type 3 (count +0x14, children +0x18) and type 7 (count +0x10, children +0x14).
// The checked casts are member inlines; their re-test of the type stays as a dead branch in the target.
struct SLib_file_g3_ { char p0[0x14]; unsigned long count; void** child; };
struct SLib_file_g7_ { char p0[0x10]; unsigned long count; void** child; };
struct SLib_file_ {
    unsigned long id;
    unsigned short type;
    SLib_file_g3_* AsG3() { return type == 3 ? (SLib_file_g3_*)this : 0; }
    SLib_file_g7_* AsG7() { return type == 7 ? (SLib_file_g7_*)this : 0; }
};

extern "C" void fn_801C8288() {}

// Is p in one of the three lists?
extern "C" long fn_801C828C(SLib_lists_* self, void* p) {
    long found;
    unsigned long i;
    if (p == 0) return 0;
    // three inlined "contains" loops (found = 1 on a hit, 0 when the loop ends)
    for (i = 0; i < self->a.count; i++) if (self->a.data[i] == p) { found = 1; goto d1; }
    found = 0;
d1: if (found) return 1;
    for (i = 0; i < self->b.count; i++) if (self->b.data[i] == p) { found = 1; goto d2; }
    found = 0;
d2: if (found) return 1;
    for (i = 0; i < self->c.count; i++) if (self->c.data[i] == p) { found = 1; goto d3; }
    found = 0;
d3: if (found) return 1;
    return 0;
}

// Remove an instance from its list (by file type) and release it. Each list search is an inlined member with its
// own locals (block-scope declarations in the order e, i, n, slot give the target registers).
extern "C" void fn_801C837C(char* self, SLib_instance* p) {
    if (p == 0) return;
    if (RD(unsigned short, RD(void*, p, 0xC), 4) == 5) {
        SLib_instance* e;
        unsigned long i;
        unsigned long n;
        void** slot;
        n = RD(unsigned long, self, 0x914);
        for (i = 0; i < n; i++) {
            slot = (void**)(self + 4 * i + 0x814);
            e = (SLib_instance*)*slot;
            if (e == p) {
                fn_802AB9F8(slot, self + 0x814 + 4 * (i + 1), 4 * (n - i - 1));
                RD(unsigned long, self, 0x914) = RD(unsigned long, self, 0x914) - 1;
                *(void**)(self + 4 * RD(unsigned long, self, 0x914) + 0x814) = 0;
                fn_801C6FE8(e, 4);
                if (e) e->v00(1);
                return;
            }
        }
    } else if (RD(unsigned short, RD(void*, p, 0xC), 4) == 6) {
        SLib_instance* e;
        unsigned long i;
        unsigned long n;
        void** slot;
        n = RD(unsigned long, self, 0x99C);
        for (i = 0; i < n; i++) {
            slot = (void**)(self + 4 * i + 0x91C);
            e = (SLib_instance*)*slot;
            if (e == p) {
                fn_802AB9F8(slot, self + 0x91C + 4 * (i + 1), 4 * (n - i - 1));
                RD(unsigned long, self, 0x99C) = RD(unsigned long, self, 0x99C) - 1;
                *(void**)(self + 4 * RD(unsigned long, self, 0x99C) + 0x91C) = 0;
                fn_801C6FE8(e, 4);
                if (e) e->v00(1);
                return;
            }
        }
    } else {
        SLib_instance* e;
        unsigned long i;
        unsigned long n;
        void** slot;
        n = RD(unsigned long, self, 0x80C);
        for (i = 0; i < n; i++) {
            slot = (void**)(self + 4 * i + 0xC);
            e = (SLib_instance*)*slot;
            if (e == p) {
                fn_802AB9F8(slot, self + 0xC + 4 * (i + 1), 4 * (n - i - 1));
                RD(unsigned long, self, 0x80C) = RD(unsigned long, self, 0x80C) - 1;
                *(void**)(self + 4 * RD(unsigned long, self, 0x80C) + 0xC) = 0;
                fn_801C6FE8(e, 4);
                if (e) e->v00(1);
                return;
            }
        }
    }
}

// Append to a list object (count at +0x104, 1-based slots from +4, cap 0x40).
extern "C" void fn_801C85C4(char* list, void* p) {
    unsigned long n = RD(unsigned long, list, 0x104) + 1;
    RD(unsigned long, list, 0x104) = n;
    if (n <= 0x40) {
        RD(void*, list, 4 * n) = p;
    } else {
        RD(unsigned long, list, 0x104) = n - 1;
    }
}

// Append to a list object (count at +0x84, cap 0x20).
extern "C" void fn_801C85F0(char* list, void* p) {
    unsigned long n = RD(unsigned long, list, 0x84) + 1;
    RD(unsigned long, list, 0x84) = n;
    if (n <= 0x20) {
        RD(void*, list, 4 * n) = p;
    } else {
        RD(unsigned long, list, 0x84) = n - 1;
    }
}

// Append to a list object (count at +0x804, cap 0x200).
extern "C" void fn_801C861C(char* list, void* p) {
    unsigned long n = RD(unsigned long, list, 0x804) + 1;
    RD(unsigned long, list, 0x804) = n;
    if (n <= 0x200) {
        RD(void*, list, 4 * n) = p;
    } else {
        RD(unsigned long, list, 0x804) = n - 1;
    }
}

// Register an instance in the list chosen by its file type.
extern "C" long fn_801C8648(char* self, SLib_instance* p) {
    char* file = (char*)RD(void*, p, 0xC);
    unsigned short t = RD(unsigned short, file, 4);
    char* r0 = (t == 6) ? file : 0;
    if (r0) {
        fn_801C85F0(self + 0x918, p);
    } else {
        char* r5 = (t == 5) ? file : 0;
        if (r5) fn_801C85C4(self + 0x810, p);
        else fn_801C861C(self + 8, p);
    }
    lbl_8054E010 = 1;
    return 0;
}

// Tear down all instances: notify, release and empty the three lists.
// NONMATCHING: 98% only the numbering of the loop index (r27 vs r28) and the element address (r28 vs r27) differ
extern "C" void fn_801C86CC(char* self) {
    fn_801B7610(self, 1);
    lbl_8054E00C = 1;
    for (unsigned long i = 0; i < RD(unsigned long, self, 0x80C); i++) ((SLib_instance*)RD(void*, self + 4 * i, 0xC))->v14();
    for (unsigned long i = 0; i < RD(unsigned long, self, 0x80C); i++) {
        RD(SLib_instance*, self + 4 * i, 0xC)->I_Destroy();
        fn_801C6FE8(RD(void*, self + 4 * i, 0xC), 4);
        if (RD(void*, self + 4 * i, 0xC)) RD(SLib_instance*, self + 4 * i, 0xC)->v00(1);
        RD(void*, self + 4 * i, 0xC) = 0;
    }
    RD(unsigned long, self, 0x80C) = 0;
    for (unsigned long i = 0; i < RD(unsigned long, self, 0x99C); i++) ((SLib_instance*)RD(void*, self + 4 * i, 0x91C))->v14();
    for (unsigned long i = 0; i < RD(unsigned long, self, 0x99C); i++) {
        RD(SLib_instance*, self + 4 * i, 0x91C)->I_Destroy();
        fn_801C6FE8(RD(void*, self + 4 * i, 0x91C), 4);
        if (RD(void*, self + 4 * i, 0x91C)) RD(SLib_instance*, self + 4 * i, 0x91C)->v00(1);
        RD(void*, self + 4 * i, 0x91C) = 0;
    }
    RD(unsigned long, self, 0x99C) = 0;
    for (unsigned long i = 0; i < RD(unsigned long, self, 0x914); i++) ((SLib_instance*)RD(void*, self + 4 * i, 0x814))->v14();
    for (unsigned long i = 0; i < RD(unsigned long, self, 0x914); i++) {
        RD(SLib_instance*, self + 4 * i, 0x814)->I_Destroy();
        fn_801C6FE8(RD(void*, self + 4 * i, 0x814), 4);
        if (RD(void*, self + 4 * i, 0x814)) RD(SLib_instance*, self + 4 * i, 0x814)->v00(1);
        RD(void*, self + 4 * i, 0x814) = 0;
    }
    RD(unsigned long, self, 0x914) = 0;
    lbl_8054E00C = 0;
}

// Create an instance for a file: allocate, bind, register, set flags, then queue it.
extern "C" SLib_instance* fn_801C88E8(char* self, const SLib_file* f, unsigned long flags, unsigned long a,
                                      unsigned long b, void* c) {
    SLib_instance* obj = 0;
    if (f != 0) {
        if (RD(unsigned short, f, 4) == 5) {
            if (((SLib_list*)(self + 0x810))->v01() >= 0x40) return 0;
        } else if (RD(unsigned short, f, 4) == 6) {
            if (((SLib_list*)(self + 0x918))->v01() >= 0x20) return 0;
        } else {
            if (((SLib_list*)(self + 8))->v01() >= 0x200) return 0;
        }
        obj = fn_801EBAD8(RD(unsigned short, f, 4));
        if (obj == 0) return 0;
        RD(void*, obj, 4) = self;
        if (obj->b_Create((SLib*)self, f)) {
            if (fn_801C8648(self, obj) < 0) {
                if (obj) obj->v00(1);
                return 0;
            }
            if (flags & 1) RD(long, obj, 0x10) = 1;
            if (flags & 2) RD(unsigned long, obj, 8) &= ~0x10000000u;
            if (flags & 8) RD(unsigned long, obj, 8) |= 0x01000000u;
            RD(unsigned long, obj, 0x228) = a;
            RD(unsigned long, obj, 0x22C) = b;
            obj->v19(c);
            if (!(flags & 0x40)) {
                unsigned long st = RD(unsigned long, self, 0x9A0);
                if (c && !(RD(unsigned long, c, 4) & 0x40) && RD(void*, c, 0x18) &&
                    RD(void*, c, 0x18) == RD(void*, self, 0x9A4)) {
                    st &= ~2u;
                }
                if (st) obj->Pause(st);
            }
            obj->RqState(SLib_instance::IS_1);
            if (RD(long, obj, 0x1C) == 0 && !(flags & 0x20)) obj->ResolveRqState();
        } else {
            obj = 0;
        }
    }
    return obj;
}

// SLib_ssi_file::Copy: forward to the instance state change.
void SLib_ssi_file::Copy(const SLib_file* f) {
    ((SLib_instance*)f)->RqState(SLib_instance::IS_2);
}

extern "C" void fn_801C8B1C() {}

// SLib_prefetch constructor body: vptr, container init, then the two header words.
extern "C" char* fn_801C8B20(char* self, unsigned long a, unsigned long b) {
    RD(void*, self, 0) = __vt__13SLib_prefetch;
    fn_80025884(self + 0x14);
    RD(unsigned long, self, 4) = b;
    RD(unsigned long, self, 8) = a;
    RD(unsigned long, self, 0xC) = 0;
    RD(unsigned long, self, 0x10) = 0;
    return self;
}

// Find the queue entry for an id, or create it.
extern "C" char* fn_801C8B7C(SLib_prefetch* self, unsigned long id) {
    void** slot = (void**)fn_80025A9C(((SLib_prefetch_*)self)->map, id, 0);
    void* tmp;
    if (slot) return (char*)*slot;
    tmp = fn_8001CBD8(lbl_804A807C, 0x14);
    RD(unsigned long, tmp, 0) = id;
    RD(unsigned long, tmp, 8) = 0;
    RD(unsigned long, tmp, 0xC) = 0;
    RD(unsigned long, tmp, 0x10) = 0;
    RD(unsigned short, tmp, 4) = 0;
    RD(unsigned short, tmp, 6) = 0;
    fn_80025B18((char*)self + 0x14, id, &tmp);
    return (char*)tmp;
}

// Release a queued request (recursive over group entries).
extern "C" void fn_801C8C1C(SLib_prefetch* self, char* arg) {
    unsigned short t = RD(unsigned short, arg, 4);
    if (t == 2) {
        // the lookup goes through the member, the remove through the raw address (keeps the target's addi per call)
        void** slot = (void**)fn_80025A9C(((SLib_prefetch_*)self)->map, RD(unsigned long, arg, 0), 0);
        char* entry;
        char* io;
        if (slot == 0) return;
        self->v02(*slot);
        RD(unsigned long, self, 0xC) -= RD(unsigned long, *slot, 8);
        io = RD(char*, arg, 8);
        if (io && RD(void*, io, 0x14)) {
            ((SLib_io_file*)io)->PrefetchDestroy();
        } else {
            entry = (char*)*slot;
            ((SLib_prefetch_tt_Desc*)entry)->FreeStorage();
            fn_800403C4(lbl_804A807C, entry);
        }
        fn_80025C5C((char*)self + 0x14, RD(unsigned long, arg, 0));
    } else if (t == 3) {
        unsigned long i;
        SLib_file_g3_* g = ((SLib_file_*)arg)->AsG3();
        for (i = 0; i < g->count; i++) {
            void* c = g->child[i];
            if (c) fn_801C8C1C(self, (char*)c);
        }
    } else if (t == 7) {
        unsigned long i;
        SLib_file_g7_* g = ((SLib_file_*)arg)->AsG7();
        for (i = 0; i < g->count; i++) {
            void* c = g->child[i];
            if (c) fn_801C8C1C(self, (char*)c);
        }
    }
}

void SLib_prefetch_tt_Desc::Destroy() {
    FreeStorage();
    fn_800403C4(lbl_804A807C, this);
}

void SLib_prefetch_tt_Desc::FreeStorage() {
    void* s = RD(void*, this, 0xC);
    if (s) fn_800403C4(lbl_804A807C, s);
    RD(void*, this, 0xC) = 0;
}

// Destroy every container entry and empty the container.
void SLib_prefetch::DestroyAll() {
    unsigned long i;
    v02(RD(void*, this, 0x10));
    for (i = 0; i < RD(unsigned long, this, 0x20); i++) {
        char* entry = RD(char*, this, 0x14) + i * RD(unsigned long, this, 0x18);
        RD(unsigned long, this, 0xC) -= RD(unsigned long, RD(char*, entry, 4), 8);
        {
            char* file = RD(char*, RD(char*, entry, 4), 0x10);
            if (file && RD(void*, file, 8)) ((SLib_io_file*)RD(void*, file, 8))->PrefetchDestroy();
        }
    }
    fn_80025170((char*)this + 0x14);
}

// Pick the highest-priority idle entry and give it storage if the budget allows.
void SLib_prefetch::Update() {
    char* self = (char*)this;
    char* best;
    unsigned long i, n;
    if (RD(void*, self, 8) == 0) return;
    if (RD(void*, self, 0x10) != 0) return;
    best = 0;
    n = RD(unsigned long, self, 0x20);
    for (i = 0; i < n; i++) {
        char* e = RD(char*, self, 0x14) + i * RD(unsigned long, self, 0x18);
        char* d = RD(char*, e, 4);
        if (d && RD(void*, d, 0xC) == 0 && !(RD(unsigned short, d, 6) & 1)) {
            if (best != 0) {
                if (RD(unsigned short, best, 4) < RD(unsigned short, d, 4)) best = d;
            } else best = d;
        }
    }
    if (best == 0) return;
    {
        void** slot = (void**)fn_80025A9C(lbl_8054E004 + 0x9AC, RD(unsigned long, best, 0), 0);
        char* file = slot ? (char*)*slot : 0;
        if (file && RD(void*, file, 8)) {
            RD(unsigned long, best, 8) = u_GetStorageSize((const SLib_file*)file);
            RD(void*, best, 0x10) = file;
            if (RD(unsigned long, self, 0xC) + RD(unsigned long, best, 8) <= RD(unsigned long, self, 8)) {
                RD(unsigned long, self, 0xC) += RD(unsigned long, best, 8);
                RD(void*, best, 0xC) = fn_8001CBD8(lbl_804A807C, RD(unsigned long, best, 8));
                RD(void*, self, 0x10) = best;
            } else {
                RD(unsigned long, best, 8) = 0;
                RD(void*, self, 0x10) = 0;
            }
        }
    }
}

// Queue a static prefetch for a file that already has a queued entry.
long SLib_prefetch::b_LoadStaticPrefetch(const SLib_file* f) {
    long ok = 0;
    if (f != 0 && RD(void*, f, 8) != 0) {
        SLib_prefetch_tt_Desc* e = pt_GetEntry(RD(unsigned long, f, 0));
        char* ent = (char*)e;
        if (ent != 0 && RD(void*, ent, 0x10) == 0 && (RD(unsigned short, ent, 6) & 1)) {
            RD(void*, ent, 0x10) = (void*)f;
            RD(unsigned long, ent, 8) = u_GetStorageSize(f);
            if (RD(unsigned long, this, 0xC) + RD(unsigned long, ent, 8) <= RD(unsigned long, this, 8)) {
                RD(unsigned long, this, 0xC) += RD(unsigned long, ent, 8);
                RD(void*, ent, 0xC) = fn_8001CBD8(lbl_804A807C, RD(unsigned long, ent, 8));
                {
                    void* io = RD(void*, f, 8);
                    fn_801D2788(io, RD(void*, ent, 0xC), RD(unsigned long, io, 0x5C), RD(unsigned long, ent, 8));
                    RD(void*, RD(void*, f, 8), 0x14) = ent;
                }
                ok = 1;
            } else {
                RD(unsigned long, ent, 8) = 0;
            }
        }
    }
    return ok;
}

void SLib_prefetch::CancelRequest(const SLib_prefetch_tt_Desc* e) {
    if (RD(void*, this, 0x10) == (void*)e) RD(void*, this, 0x10) = 0;
}

// Post a request for a file, recursing through group entries.
void SLib_prefetch::PostRequest(const SLib_file* f, unsigned long a, unsigned long b, unsigned long c) {
    unsigned short t;
    if (RD(void*, this, 8) == 0) return;
    t = RD(unsigned short, f, 4);
    if (t == 2) {
        SLib_prefetch_tt_Desc* e = pt_GetEntry(RD(unsigned long, f, 0));
        if (e == 0) e = (SLib_prefetch_tt_Desc*)fn_801C8B7C(this, RD(unsigned long, f, 0));
        SetRequest(e, a, b, c);
    } else if (t == 3) {
        unsigned long i;
        SLib_file_g3_* g = ((SLib_file_*)f)->AsG3();
        for (i = 0; i < g->count; i++) {
            void* child = g->child[i];
            if (child) PostRequest((const SLib_file*)child, a, b, c);
        }
    } else if (t == 7) {
        unsigned long i;
        SLib_file_g7_* g = ((SLib_file_*)f)->AsG7();
        for (i = 0; i < g->count; i++) {
            void* child = g->child[i];
            if (child) PostRequest((const SLib_file*)child, a, b, c);
        }
    }
}

// Post a request by id.
void SLib_prefetch::PostRequest(unsigned long id, unsigned long a, unsigned long b, unsigned long c) {
    SLib_prefetch_tt_Desc* e = pt_GetEntry(id);
    if (RD(void*, this, 8) != 0) {
        if (e == 0) e = (SLib_prefetch_tt_Desc*)fn_801C8B7C(this, id);
        SetRequest(e, a, b, c);
    }
}

// Raise an entry's priority and update its flag word.
void SLib_prefetch::SetRequest(SLib_prefetch_tt_Desc* e, unsigned long prio, unsigned long clr, unsigned long set) const {
    char* ent = (char*)e;
    if (ent == 0) return;
    if (RD(unsigned short, ent, 4) >= prio) return;
    RD(unsigned short, ent, 4) = prio;
    RD(unsigned short, ent, 6) = (RD(unsigned short, ent, 6) | set) & ~clr & 0xFFFF;
}

// Container lookup by id.
SLib_prefetch_tt_Desc* SLib_prefetch::pt_GetEntry(unsigned long id) const {
    void** slot = (void**)fn_80025A9C((char*)this + 0x14, id, 0);
    return slot ? (SLib_prefetch_tt_Desc*)*slot : 0;
}

// Mark the current entry done and hand it back to its file.
void SLib_prefetch::SignalRequestDone(SLib_prefetch_tt_Desc* e, unsigned long flag) {
    SLib_prefetch_* self = (SLib_prefetch_*)this;
    if (e == 0) return;
    if (e != self->cur) return;
    {
        char* file = RD(char*, self->cur, 0x10);
        if (flag && RD(char*, file, 8)) RD(void*, RD(char*, file, 8), 0x14) = self->cur;
    }
    self->cur = 0;
}
