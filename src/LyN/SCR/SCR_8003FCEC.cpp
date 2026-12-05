// Memory manager: MEM_Manager (derived) over MEM_Manager_Concrete_WII (the engine heap lbl_804A807C).
// Two MEM_Heap objects at +0x38C and +0x1880 (stride 0x14F4). Per-thread records at this + idx*0x2C,
// the thread index comes from THR_LocalStorage at +0x388. A lock object (OSMutex-like) sits at +0x00.
#include "LyN/lyn.h"

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

extern char lbl_804A807C[0x480];       // engine heap singleton (MEM_Manager_Concrete_WII)
extern char* lbl_8054DD10;             // thread-slot table (lock at +0x00, 20 slots at +0x18)
extern long lbl_8054DD00;              // Create done flag
extern long lbl_8054D108;              // default heap index

extern "C" void* OSGetMEM1ArenaHi(void);
extern "C" void* OSGetMEM1ArenaLo(void);
extern "C" void* OSAllocFromMEM1ArenaLo(unsigned long size, unsigned long align);
extern "C" void* OSGetMEM2ArenaHi(void);
extern "C" void* OSGetMEM2ArenaLo(void);
extern "C" void* fn_802C3360(unsigned long size, unsigned long align);   // MEM2 arena alloc
extern "C" void fn_80024D18(void* lock);                                // lock init
extern "C" void fn_80024D1C(void* lock);                                // lock destroy
extern "C" void fn_80024D20(void* lock);                                // lock
extern "C" void fn_80024D24(void* lock);                                // unlock
extern "C" void fn_80041588(void* heap);                                // MEM_Heap ctor
extern "C" void fn_80041674(void* heap);                                // MEM_Heap teardown
extern "C" void __dt__8MEM_HeapFv(void* heap);                          // MEM_Heap dtor
extern "C" void __construct_array(void* p, void (*ctor)(void*), void (*dtor)(void*), unsigned long size,
                                  unsigned long n);
extern "C" void __destroy_arr(void* p, void (*dtor)(void*), unsigned long size, unsigned long n);
extern "C" void fn_802A5A10(void* p);                                   // operator delete
extern "C" unsigned long* fn_802CC540(long slot);                       // per-thread slot table
extern "C" void* fn_800400DC(char* self, unsigned long size, unsigned long flags);
extern "C" void* fn_800401B0(char* self, unsigned long size, unsigned long align, unsigned long flags);
extern "C" long fn_8004037C();
extern "C" void fn_800403C4(char* self, void* p);
extern "C" long fn_80040424(char* self, void* p);

struct MEM_Heap {
    void Create(unsigned long size, unsigned char* base);
    void* p_Alloc(unsigned long size);
    void* p_AllocAlign(unsigned long size, unsigned long align);
    void* p_AllocTmp(unsigned long size);
    void Free(void* p);
    void FreeTmp(void* p);
    void* p_Realloc(void* p, unsigned long size);
    void* p_ReallocAlign(void* p, unsigned long size, unsigned long align);
    unsigned long uGetUserSizeFromUserAddress(void* p);
};

struct THR_LocalStorage {
    int iGetValue() const;
};

// Per-thread record: stride 0x2C in the manager, fields at +0x18 (stack), +0x38 count, +0x3C cur, +0x40 used.
struct MEM_ThrRec_ {
    char pad0[0x18];
    long stk[8];
    long count;
    long cur;
    long used;
};

class MEM_Manager_Concrete_WII {
public:
    MEM_Manager_Concrete_WII();
    ~MEM_Manager_Concrete_WII();
    static void operator delete(void* p) { fn_802A5A10(p); }
    bool bCreate(unsigned long);
    void Destroy();
    void RegisterThread();
    void UnregisterThread();
};

class MEM_Manager : public MEM_Manager_Concrete_WII {
public:
    MEM_Manager();
    ~MEM_Manager();
};

MEM_Manager::MEM_Manager() {
}

MEM_Manager::~MEM_Manager() {
}

MEM_Manager_Concrete_WII::MEM_Manager_Concrete_WII() {
    __construct_array((char*)this + 0x38C, fn_80041588, __dt__8MEM_HeapFv, 0x14F4, 2);
}

MEM_Manager_Concrete_WII::~MEM_Manager_Concrete_WII() {
    __destroy_arr((char*)this + 0x38C, __dt__8MEM_HeapFv, 0x14F4, 2);
}

// NONMATCHING: 98.9% register allocation (table/index and size variables swapped)
bool MEM_Manager_Concrete_WII::bCreate(unsigned long) {
    if (lbl_8054DD00 != 0) {
        return true;
    }
    lbl_8054DD00 = 1;
    unsigned long hi = (unsigned long)OSGetMEM1ArenaHi();
    unsigned long lo = (unsigned long)OSGetMEM1ArenaLo();
    unsigned long size = hi - lo;
    void* base = OSAllocFromMEM1ArenaLo(size - 0x20, 0x20);
    ((MEM_Heap*)((char*)this + 0x38C))->Create(size - 0x20, (unsigned char*)base);
    hi = (unsigned long)OSGetMEM2ArenaHi();
    lo = (unsigned long)OSGetMEM2ArenaLo();
    size = hi - lo;
    base = fn_802C3360(size - 0x20, 0x20);
    ((MEM_Heap*)((char*)this + 0x1880))->Create(size - 0x20, (unsigned char*)base);
    fn_80024D18(this);
    char* tbl = lbl_8054DD10;
    long idx;
    idx = -1;
    fn_80024D20(tbl);
    for (long i = 0; i < 20; i++) {
        if (((long*)(tbl + 0x18))[i] == 0) {
            ((long*)(tbl + 0x18))[i] = 1;
            idx = i;
            break;
        }
    }
    fn_80024D24(tbl);
    *(long*)((char*)this + 0x388) = idx;
    memset((char*)this + 0x18, 0, 0x370);
    RegisterThread();

    char* g = lbl_804A807C;
    char* rec1 = g + ((THR_LocalStorage*)(g + 0x388))->iGetValue() * 0x2C;
    long* s1 = (long*)(rec1 + 0x18);
    s1[9] = 0x20;
    long c = s1[8];
    long n = c + 1;
    s1[8] = n;
    s1[n] = 0x20;
    char* rec2 = g + ((THR_LocalStorage*)(g + 0x388))->iGetValue() * 0x2C;
    long* s2 = (long*)(rec2 + 0x18);
    long c2 = s2[8];
    if (c2 == 0) {
        s2[9] = 0;
        s2[8] = -1;
    } else {
        long m = c2 - 1;
        s2[8] = m;
        s2[9] = s2[m];
    }
    return true;
}

// NONMATCHING: 98.8% register allocation (table and index registers swapped)
void MEM_Manager_Concrete_WII::Destroy() {
    char* tbl = lbl_8054DD10;
    long idx = *(long*)((char*)this + 0x388);
    fn_80024D20(tbl);
    *(long*)(tbl + 0x18 + idx * 4) = 0;
    fn_80024D24(tbl);
    fn_80041674((char*)this + 0x38C);
    fn_80041674((char*)this + 0x1880);
    fn_80024D1C(this);
}

void MEM_Manager_Concrete_WII::RegisterThread() {
    for (long i = 1; i < 20; i++) {
        MEM_ThrRec_* rec = (MEM_ThrRec_*)((char*)this + i * 0x2C);
        if (rec->used == 0) {
            rec->used = 1;
            unsigned long* ret = fn_802CC540(0);
            if (ret != 0) {
                ret[*(long*)((char*)this + 0x388)] = i;
            }
            return;
        }
    }
}

// NONMATCHING: 98.8% register allocation (iGetValue result kept in r3)
void MEM_Manager_Concrete_WII::UnregisterThread() {
    THR_LocalStorage* ts = (THR_LocalStorage*)((char*)this + 0x388);
    MEM_ThrRec_* rec = (MEM_ThrRec_*)((char*)this + ts->iGetValue() * 0x2C);
    rec->used = 0;
}

// NONMATCHING: 99.2% register allocation of the heap pointers
extern "C" void* fn_800400DC(char* self, unsigned long size, unsigned long flags) {
    if (size == 0) {
        return 0;
    }
    fn_80024D20(self);
    if (flags & 0x10000000) {
        flags = (flags | 1) & ~4UL;
    }
    long h;
    if (flags & 1) {
        h = 0;
    } else {
        h = lbl_8054D108;
        if (flags & 2) {
            h = 1;
        }
    }
    void* p = ((MEM_Heap*)(self + h * 0x14F4 + 0x38C))->p_Alloc(size);
    if (p == 0 && !(flags & 4)) {
        p = ((MEM_Heap*)(self + (1 - h) * 0x14F4 + 0x38C))->p_Alloc(size);
    }
    fn_80024D24(self);
    return p;
}

// NONMATCHING: 99.3% register allocation of the heap pointers
extern "C" void* fn_800401B0(char* self, unsigned long size, unsigned long align, unsigned long flags) {
    if (size == 0) {
        return 0;
    }
    fn_80024D20(self);
    if (flags & 0x10000000) {
        flags = (flags | 1) & ~4UL;
    }
    long h;
    if (flags & 1) {
        h = 0;
    } else {
        h = lbl_8054D108;
        if (flags & 2) {
            h = 1;
        }
    }
    void* p = ((MEM_Heap*)(self + h * 0x14F4 + 0x38C))->p_AllocAlign(size, align);
    if (p == 0 && !(flags & 4)) {
        p = ((MEM_Heap*)(self + (1 - h) * 0x14F4 + 0x38C))->p_AllocAlign(size, align);
    }
    fn_80024D24(self);
    return p;
}

// NONMATCHING: 95.2% heap pointers held in r31/r30 in the target, the index in r30
extern "C" void* fn_80040290(char* self, unsigned long size) {
    if (size == 0) {
        return 0;
    }
    fn_80024D20(self);
    long flags = fn_8004037C();
    long h;
    if (flags & 1) {
        h = 0;
    } else {
        h = lbl_8054D108;
        if (flags & 2) {
            h = 1;
        }
    }
    char* hp = self + h * 0x14F4 + 0x38C;
    void* p = ((MEM_Heap*)hp)->p_AllocTmp(size);
    if (p == 0) {
        char* hp2 = self + (1 - h) * 0x14F4 + 0x38C;
        p = ((MEM_Heap*)hp2)->p_AllocTmp(size);
        if (p == 0) {
            p = ((MEM_Heap*)hp)->p_Alloc(size);
        }
        if (p == 0) {
            p = ((MEM_Heap*)hp2)->p_Alloc(size);
        }
    }
    fn_80024D24(self);
    return p;
}

extern "C" long fn_8004037C() {
    ((THR_LocalStorage*)(lbl_804A807C + 0x388))->iGetValue();
    long idx = ((THR_LocalStorage*)(lbl_804A807C + 0x388))->iGetValue();
    return ((MEM_ThrRec_*)(lbl_804A807C + idx * 0x2C))->cur;
}

extern "C" void fn_800403C4(char* self, void* p) {
    fn_80024D20(self);
    if (p != 0) {
        long h = fn_80040424(self, p);
        ((MEM_Heap*)(self + h * 0x14F4 + 0x38C))->Free(p);
    }
    fn_80024D24(self);
}

extern "C" long fn_80040424(char* self, void* p) {
    unsigned long a = (unsigned long)p;
    long in = 0;
    if (a >= *(unsigned long*)(self + 0x38C)) {
        if (a < *(unsigned long*)(self + 0x398)) {
            in = 1;
        }
    }
    if (in != 0) {
        return 0;
    }
    in = 0;
    if (a >= *(unsigned long*)(self + 0x1880)) {
        if (a < *(unsigned long*)(self + 0x188C)) {
            in = 1;
        }
    }
    long r = -1;
    if (in == 0) {
        return r;
    }
    return 1;
}

extern "C" void fn_80040488(char* self, void* p) {
    fn_80024D20(self);
    if (p != 0) {
        long h = fn_80040424(self, p);
        ((MEM_Heap*)(self + h * 0x14F4 + 0x38C))->FreeTmp(p);
    }
    fn_80024D24(self);
}

// NONMATCHING: 93.2% register allocation of the realloc result and sizes (logic and length match)
extern "C" void* fn_800404E8(char* self, void* p, unsigned long size) {
    if (p == 0) {
        long idx = ((THR_LocalStorage*)(self + 0x388))->iGetValue();
        return fn_800400DC(self, size, ((MEM_ThrRec_*)(self + idx * 0x2C))->cur);
    }
    if (size == 0) {
        fn_800403C4(self, p);
        return 0;
    }
    fn_80024D20(self);
    long h = fn_80040424(self, p);
    MEM_Heap* hp = (MEM_Heap*)(self + h * 0x14F4 + 0x38C);
    void* np = hp->p_Realloc(p, size);
    if (np == 0) {
        MEM_Heap* hp2 = (MEM_Heap*)(self + (1 - h) * 0x14F4 + 0x38C);
        np = hp2->p_Alloc(size);
        if (np != 0) {
            unsigned long oldsz = hp->uGetUserSizeFromUserAddress(p);
            unsigned long n = hp2->uGetUserSizeFromUserAddress(np);
            if (oldsz < n) {
                n = oldsz;
            }
            memcpy(np, p, n);
        }
        hp->Free(p);
    }
    fn_80024D24(self);
    return np;
}

// NONMATCHING: 93.3% register allocation of the realloc result and sizes (logic and length match)
extern "C" void* fn_80040610(char* self, void* p, unsigned long size, unsigned long align) {
    if (p == 0) {
        long idx = ((THR_LocalStorage*)(self + 0x388))->iGetValue();
        return fn_800401B0(self, size, align, ((MEM_ThrRec_*)(self + idx * 0x2C))->cur);
    }
    if (size == 0) {
        fn_800403C4(self, p);
        return 0;
    }
    fn_80024D20(self);
    long h = fn_80040424(self, p);
    MEM_Heap* hp = (MEM_Heap*)(self + h * 0x14F4 + 0x38C);
    void* np = hp->p_ReallocAlign(p, size, align);
    if (np == 0) {
        MEM_Heap* hp2 = (MEM_Heap*)(self + (1 - h) * 0x14F4 + 0x38C);
        np = hp2->p_AllocAlign(size, align);
        if (np != 0) {
            unsigned long oldsz = hp->uGetUserSizeFromUserAddress(p);
            unsigned long n = hp2->uGetUserSizeFromUserAddress(np);
            if (oldsz < n) {
                n = oldsz;
            }
            memcpy(np, p, n);
        }
        hp->Free(p);
    }
    fn_80024D24(self);
    return np;
}
