// LOA NAND preloading engine functions, 0x800672C4-0x800683C4: the preloader's list cleanup (DeleteInList,
// DeleteQueuedKey), the lookups in the queued / preloaded lists (GetPreloadedKey, GetQueuedKey, the key
// search and the next-work-item pick), the preloader state machine (fn_80067790), the heap wrappers, the
// constructor and the two deleting destructors of the preloader, the global cleanup, the factory of the
// preloader and the small flag / counter helpers of the file layer.
#include "LyN/lyn.h"

struct NANDCommandBlock;

extern char lbl_804A807C[0x10];          // engine heap (fn_80007368 / fn_800400DC / fn_800403C4)
extern char lbl_80449BE0[0x10];        // vtable of LOA_NANDPreloading (dtor fn_80067AE8)
extern char lbl_80449BF0[0x10];        // vtable of the preloader variant (dtor fn_80067CBC)
extern unsigned long lbl_8054DC30;       // search key table of fn_8002BE1C (small data)
extern void* lbl_8054DD18;               // object with a virtual dtor (small data)
extern void* lbl_8054DD1C;               // second pointer, cleared by fn_80067E34
extern void* lbl_8054DD20;               // manager pointer (small data)
extern unsigned long lbl_804AAEB4[6];    // two-slot record of the file layer (fn_80067E34)
extern unsigned long lbl_804AAECC[3];    // second record of the file layer
extern float lbl_8054F4D8;               // 1.8f
extern float lbl_8054F078;               // 1.0f

// virtual data source at +0x04 of the preloader; the dispatch slots are 8 + 4 * index
struct LOA_DataSource {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19(void* p);           // slot 0x54: called with the preloader's +0x08 block
};

// a virtual object with a deleting destructor at slot 8 (v0)
struct LOA_VirtObj {
    virtual void v0(long deleting);
};

class LOA_NANDPreloading;

// TOOvector<T,Ul,0>: data, count, max (12 bytes), same layout as the other TOOvector users
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U max;
    void push_back(const T& v);
    void RemoveAt(U i);
};

class LOA_NANDPreloading {
public:
    struct LOA_PreloadFileInfo {          // 0x18 bytes: a queued file / the current work item
        unsigned char state;              // +0x00
        char pad_01[3];
        unsigned long key;                // +0x04
        unsigned long f08;                // +0x08
        unsigned char f0C;                // +0x0C
        unsigned char f0D;                // +0x0D
        char pad_0E[2];
        unsigned long f10;                // +0x10
        unsigned long f14;                // +0x14
    };

    typedef void (*Callback2)(unsigned long, unsigned long);

    unsigned long state;                  // +0x00
    LOA_DataSource* src;                  // +0x04
    char pad_08[0x20 - 0x08];
    unsigned long f20;                    // +0x20 size argument of the heap block of f2C
    char pad_24[0x2C - 0x24];
    char* f2C;                            // +0x2C heap block (fn_800401B0)
    unsigned long f30;                    // +0x30
    char pad_34[0x90 - 0x34];             // +0x34 NAND file of the close (passed by address)
    char sub90[0xC0 - 0x90];              // +0x90 sub-object (fn_800682D0)
    LOA_PreloadFileInfo* cur;             // +0xC0
    char pad_C4[0x1A0 - 0xC4];            // +0xC4 NAND command block of the preloader (passed by address)
    unsigned long f1A0;                   // +0x1A0 a loading job is in progress
    unsigned long f1A4;                   // +0x1A4 NAND close failed: LaunchDVDRead next frame
    unsigned long f1A8;                   // +0x1A8 failed step: Loading_Failed_Do next frame
    unsigned long f1AC;                   // +0x1AC end step: Loading_End_Do next frame
    unsigned long f1B0;                   // +0x1B0 seek end step: Loading_NANDSeek_End_Do next frame
    unsigned long f1B4;                   // +0x1B4 1 = read through the DVD slot 0x60, 0 = slot 0x64
    unsigned long f1B8;                   // +0x1B8 first argument of the read
    unsigned long f1BC;                   // +0x1BC size of the header / prefix
    unsigned long f1C0;                   // +0x1C0 length of the read
    unsigned long f1C4;                   // +0x1C4 padding up to a multiple of 32
    unsigned long f1C8;                   // +0x1C8 offset
    char* f1CC;                           // +0x1CC heap copy of the header
    char* f1D0;                           // +0x1D0 destination buffer
    LOA_PreloadFileInfo* f1D4;            // +0x1D4 work item of the load
    char file1D8[0x264 - 0x1D8];          // +0x1D8 NAND file info (passed by address)
    char block264[0x320 - 0x264];         // +0x264 NAND command block (passed by address)
    TOOvector<LOA_PreloadFileInfo*, unsigned long, 0> list320;   // +0x320 queue (count at +0x324)
    TOOvector<LOA_PreloadFileInfo*, unsigned long, 0> vec[3];    // +0x32C, 12 bytes each
    unsigned long f350;                   // +0x350 callback argument of the DVD read
    Callback2 f354;                       // +0x354 completion callback (non-DVD read)
    unsigned long f358;                   // +0x358 second argument of that callback
    char pad_35C[0x364 - 0x35C];
    unsigned long f364;                   // +0x364 counter of the write steps

    void Loading_NANDChangeDir_End(long r);
    void Loading_NANDOpen_End(long r);
    void Loading_NANDSeek_End(long r);
    void Loading_NANDSeek_End_Do();
    void Loading_End(long r);
    void Loading_End_Do();
    void Loading_Failed_Do();
    void Loading_OneFrame();
    void Loading_LaunchDVDRead();
    long b_CheckSpace(unsigned long n);
    long b_MakeSpace(unsigned long n, unsigned char idx);
    void Preloading_NANDMakeSpace_End(long r);
    void DeleteAskFor(LOA_PreloadFileInfo* p);
    long b_DeletePreloadedFile();
    void Preloading_NANDDelete_End(long r);
    LOA_PreloadFileInfo* po_GetPreloadedKey(unsigned long key);
    LOA_PreloadFileInfo* po_GetQueuedKey(unsigned long key, unsigned char state);
    long b_DeleteQueuedKey(unsigned long key);
    void Preloading_DeleteInList();
    void Preloading_ReadDVD();
    void Preloading_WriteNAND();
    void Preloading_ReadFileRefs();
    void Preloading_PreloadRef();
    void Preloading_CreateNANDFile();
    void Preloading_OpenNANDFile();
    void Preloading_PreloadFile();
};

typedef LOA_NANDPreloading::LOA_PreloadFileInfo LOA_PreloadFileInfo;

class MEM_Manager_Concrete_WII {
public:
    void FreeNoDebug(void* p);
};

extern "C" char* fn_80007368(char* heap);
extern "C" void* fn_800400DC(char* heap, unsigned long size, unsigned long align);
extern "C" void fn_800403C4(char* heap, void* p);
extern "C" void* fn_800401B0(char* heap, unsigned long n, unsigned long size, unsigned long align);
extern "C" void* fn_800404E8(char* heap, void* p, unsigned long size);
extern "C" void fn_80040748(char* heap, void* p);
extern "C" void fn_8003C134(char* dst, const char* src);
extern "C" unsigned long fn_8003C0FC(const char* s);
extern "C" long NANDCloseAsync(void* file, void (*cb)(long, NANDCommandBlock*), void* blk);
extern "C" void fn_80065720(long r, NANDCommandBlock* blk);
extern "C" void fn_80065A40(LOA_NANDPreloading* self);
extern "C" void fn_80065ED8(LOA_NANDPreloading* self);
extern "C" void fn_80066380(LOA_NANDPreloading* self, long r);
extern "C" void fn_800663F0(LOA_NANDPreloading* self);
extern "C" void fn_800664DC(LOA_NANDPreloading* self);
extern "C" void fn_800665B0(LOA_NANDPreloading* self);
extern "C" void fn_800661E4(void* vec, unsigned long n);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" long fn_8002BE1C(unsigned long key, unsigned long table, unsigned long idx);
extern "C" unsigned long long fn_8002B628(void* src, unsigned long key);
extern "C" long fn_80067604(LOA_NANDPreloading* self, unsigned long key);
extern "C" void fn_8006A04C(char* p);
extern "C" void fn_8006A098(char* p, unsigned long a, unsigned long b);
extern "C" void fn_8006A0D4(char* p);
struct LOA_PreloaderInit;
extern "C" void fn_8006A188(void* p, LOA_PreloaderInit* init);
extern "C" void fn_8006A1C4(void* self, long r);
extern "C" void fn_8006A230(void* p);
extern "C" long fn_8006A228(void* p);
extern "C" void* fn_8006A40C(void* p);
extern "C" void fn_8006A5A8(void* mgr, long r);
extern "C" void fn_8006A65C(void* mgr, void* p);
extern "C" void fn_8006A234(char* self, char* p);
extern "C" void fn_800683C4(char* p);
extern "C" void fn_80068814(char* p);
extern "C" void fn_80068EE0(char* p, long r);
extern "C" void fn_800687E0(void* p);
extern "C" void* fn_802CC540(unsigned long idx);
extern "C" void* fn_800682D0(char* p);
extern "C" void* memset_generic(void* p, long c, unsigned long n);

// 800672C4: removes the queue entry of the three lists that matches the current item's key, frees it and
// drops the current item
void LOA_NANDPreloading::Preloading_DeleteInList() {
    unsigned long done = 0;
    for (unsigned long k = 0; !done && k < 3; k++) {
        unsigned long i = 0;
        unsigned long count = vec[k].count;
        for (; !done && i < count; i++) {
            LOA_PreloadFileInfo* e = vec[k].data[i];
            if (e->key == cur->key) {
                done = 1;
                vec[k].RemoveAt(i);
                fn_800403C4(lbl_804A807C, e);
            }
        }
    }
    fn_800403C4(lbl_804A807C, cur);
    cur = 0;
}

// 80067398: removes the state-6 entry of the queue with this key and frees it; 1 when found
long LOA_NANDPreloading::b_DeleteQueuedKey(unsigned long key) {
    unsigned long count = list320.count;
    for (unsigned long i = 0; i < count; i++) {
        LOA_PreloadFileInfo* e = list320.data[i];
        if (e->key == key && e->state == 6) {
            list320.RemoveAt(i);
            fn_800403C4(lbl_804A807C, e);
            return 1;
        }
    }
    return 0;
}

// 80067428: the entry of the three lists with this key and index, in state 7, unless it is the current item
// NONMATCHING: 97% register allocation of the search loop
extern "C" LOA_PreloadFileInfo* fn_80067428(LOA_NANDPreloading* self, unsigned long a, unsigned long b) {
    for (unsigned long k = 0; k < 3; k++) {
        unsigned long count = self->vec[k].count;
        for (unsigned long i = 0; i < count; i++) {
            LOA_PreloadFileInfo* e = self->vec[k].data[i];
            if (e->f08 == a && e->f10 == b) {
                LOA_PreloadFileInfo* cur = self->cur;
                if (cur != 0 && cur->f08 == a && cur->f10 == b) {
                    continue;
                }
                if (e->state == 7) {
                    return e;
                }
            }
        }
    }
    return 0;
}

// 800674C0: the entry of the three lists with this key
LOA_NANDPreloading::LOA_PreloadFileInfo* LOA_NANDPreloading::po_GetPreloadedKey(unsigned long key) {
    for (unsigned long k = 0; k < 3; k++) {
        unsigned long count = vec[k].count;
        for (unsigned long i = 0; i < count; i++) {
            LOA_PreloadFileInfo* e = vec[k].data[i];
            if (e->key == key) {
                return e;
            }
        }
    }
    return 0;
}

// 8006751C: the entry of the queue with this key and state
LOA_NANDPreloading::LOA_PreloadFileInfo* LOA_NANDPreloading::po_GetQueuedKey(unsigned long key, unsigned char state) {
    unsigned long count = list320.count;
    for (unsigned long i = 0; i < count; i++) {
        LOA_PreloadFileInfo* e = list320.data[i];
        if (e->key == key && e->state == state) {
            return e;
        }
    }
    return 0;
}

// 8006756C: 1 when every index 1..6 of this key is either absent or found by fn_80067604
// NONMATCHING: 94% register allocation of the index loop; the 64-bit result is kept in a register
extern "C" long fn_8006756C(LOA_NANDPreloading* self, unsigned long key) {
    unsigned long idx;
    unsigned long r;
    for (idx = 1; idx <= 6; idx++) {
        r = fn_8002BE1C(key, lbl_8054DC30, idx);
        if (r != key) {
            unsigned long hi = (unsigned long)(fn_8002B628(self->src, r) >> 32);
            if (hi != 0xFFFFFFFF) {
                if (fn_80067604(self, r) == 0) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

// 80067604: 1 when the key is the current item, or in the queue or one of the three lists
// NONMATCHING: 99% register allocation of the list scans
extern "C" long fn_80067604(LOA_NANDPreloading* self, unsigned long key) {
    if (self->cur != 0 && self->cur->key == key) {
        return 1;
    }
    unsigned long count = self->list320.count;
    for (unsigned long i = 0; i < count; i++) {
        if (self->list320.data[i]->key == key) {
            return 1;
        }
    }
    for (unsigned long k = 0; k < 3; k++) {
        unsigned long n = self->vec[k].count;
        for (unsigned long i = 0; i < n; i++) {
            if (self->vec[k].data[i]->key == key) {
                return 1;
            }
        }
    }
    return 0;
}

// 800676B8: the next work item of the queue (lowest state; among state 6 the highest f0C unless 2); removed
// NONMATCHING: 97% register allocation of the queue scan; 4 bytes short
extern "C" LOA_PreloadFileInfo* fn_800676B8(LOA_NANDPreloading* self) {
    unsigned long bestIdx = 0;
    unsigned long count = self->list320.count;
    unsigned long i;
    LOA_PreloadFileInfo* best = self->list320.data[0];
    for (i = 1; best->state > 1 && i < count; i++) {
        LOA_PreloadFileInfo* cand = self->list320.data[i];
        if (cand->state < best->state) {
            bestIdx = i;
            best = cand;
        }
    }
    if (best->state == 6 && best->f0C != 2) {
        for (unsigned long j = 1; j < count; j++) {
            LOA_PreloadFileInfo* cand = self->list320.data[j];
            if (cand->f0C > best->f0C) {
                bestIdx = j;
                best = cand;
            }
        }
    }
    self->list320.RemoveAt(bestIdx);
    return best;
}

// 80067790: the preloader state machine. With a current item, its state's step runs (the state is cleared
// first); without one, the next queue item is taken and its state picks the step.
extern "C" void fn_80067790(LOA_NANDPreloading* self) {
    if (self->cur != 0) {
        unsigned long s = self->state;
        self->state = 0;
        switch (s) {
        case 0:
            break;
        case 1:
            self->src->v19(&self->pad_08);
            self->DeleteAskFor(self->cur);
            {
                long r = NANDCloseAsync(&self->pad_34, fn_80065720, &self->pad_C4);
                if (r != 0) {
                    fn_80066380(self, r);
                    self->cur = 0;
                }
            }
            break;
        case 2:
            fn_80065ED8(self);
            break;
        case 3:
            self->Preloading_ReadDVD();
            break;
        case 4:
            self->f364++;
            self->Preloading_WriteNAND();
            break;
        case 5:
            fn_80065ED8(self);
            break;
        case 6:
            self->Preloading_ReadFileRefs();
            break;
        case 7:
            self->Preloading_PreloadRef();
            break;
        case 8:
            self->Preloading_CreateNANDFile();
            break;
        case 9:
            self->Preloading_OpenNANDFile();
            break;
        case 10:
            fn_800663F0(self);
            break;
        case 11:
            self->Preloading_DeleteInList();
            break;
        case 12:
            fn_800403C4(lbl_804A807C, self->cur);
            self->cur = 0;
            break;
        }
    } else if (self->list320.count == 0) {
        if (self->f2C != 0) {
            fn_800403C4(lbl_804A807C, self->f2C);
            self->f2C = 0;
            self->f30 = 0;
        }
    } else {
        if (self->f2C == 0) {
            unsigned long n = self->f20;
            char* heap = fn_80007368(lbl_804A807C);
            self->f2C = (char*)fn_800401B0(lbl_804A807C, n, 0x20, *(unsigned long*)(heap + 0x24));
        }
        if (self->f2C != 0) {
            self->cur = fn_800676B8(self);
            switch (self->cur->state) {
            case 6:
                self->Preloading_PreloadFile();
                break;
            case 5:
                fn_800664DC(self);
                break;
            case 1:
                fn_800665B0(self);
                break;
            case 2:
            case 3:
            case 4:
                fn_80065A40(self);
                break;
            }
        }
    }
}

// 8006798C: heap free of a block (tail call)
extern "C" void fn_8006798C(void* p) {
    fn_80040748(lbl_804A807C, p);
}

// 8006799C: free through the MEM_Manager_Concrete_WII heap object (tail call)
extern "C" void fn_8006799C(void* p) {
    ((MEM_Manager_Concrete_WII*)lbl_804A807C)->FreeNoDebug(p);
}

// 800679AC: the sub-object init with its default block at +0x24D0 when none is given (tail call)
// NONMATCHING: 99% tail-call layout
extern "C" void fn_800679AC(char* self, char* p) {
    if (p != 0) {
        fn_8006A234(self, p);
    } else {
        fn_8006A234(self, self + 0x24D0);
    }
}

// 800679C0: constructor of the preloader: vtable, the 0x20-byte init block copied to +4, the sub-objects and
// the defaults of the preloader state
// NONMATCHING: 93% register allocation of the init copy and the constant stores
extern "C" void fn_800679C0(LOA_NANDPreloading* self, unsigned long* init) {
    unsigned long* d = (unsigned long*)self;
    unsigned long i0 = init[0];
    unsigned long i1 = init[1];
    unsigned long i2 = init[2];
    unsigned long i3 = init[3];
    unsigned long i4 = init[4];
    unsigned long i5 = init[5];
    unsigned long i6 = init[6];
    unsigned long i7 = init[7];
    d[0] = (unsigned long)&lbl_80449BE0;
    d[1] = i0;
    d[2] = i1;
    d[3] = i2;
    d[4] = i3;
    d[5] = i4;
    d[6] = i5;
    d[7] = i6;
    d[8] = i7;
    fn_80068814((char*)self + 0x24);
    fn_800682D0((char*)self + 0x90);
    memset_generic((char*)self + 0x24B0, 0, 0x20);
    memset_generic((char*)self + 0x24D0, 0, 0x20);
    memset_generic((char*)self + 0x24F0, 0, 0x20);
    float c1 = lbl_8054F4D8;
    *(unsigned long*)((char*)self + 0x251C) = 1;
    *(unsigned long*)((char*)self + 0x2510) = 0;
    *(unsigned long*)((char*)self + 0x2514) = 0;
    *(unsigned long*)((char*)self + 0x2518) = 0;
    *(unsigned long*)((char*)self + 0x2520) = 0;
    *(unsigned long*)((char*)self + 0x2524) = 0;
    *(unsigned long*)((char*)self + 0x2528) = 0;
    *(unsigned long*)((char*)self + 0x252C) = 0;
    *(unsigned long*)((char*)self + 0x2534) = 0;
    *(unsigned long*)((char*)self + 0x253C) = 0;
    *(unsigned long*)((char*)self + 0x2540) = 0;
    *(unsigned long*)((char*)self + 0x2558) = 0;
    *(unsigned long*)((char*)self + 0x255C) = 0;
    *(unsigned long*)((char*)self + 0x2574) = 0;
    float c0 = lbl_8054F078;
    *(float*)((char*)self + 0x2578) = c1;
    *(float*)((char*)self + 0x257C) = c0;
    *(unsigned long*)((char*)self + 0x2580) = 3;
    *(unsigned long*)((char*)self + 0x2560) = 0;
    *(unsigned long*)((char*)self + 0x2564) = 0;
    *(unsigned long*)((char*)self + 0x2568) = 0;
    *(unsigned long*)((char*)self + 0x256C) = 0;
    *(unsigned long*)((char*)self + 0x2570) = 0;
    *(unsigned long*)((char*)self + 0x2538) = 0;
}

// Members released by the two destructors below. The +0x255C block is a ref-counted node whose inline
// destructor frees its +8 buffer and, unless flag bit 1 is set, hands its +4 handle back to the manager;
// the +0x2574 block is a ref-counted node with an empty destructor. Both use the engine heap.
struct LOA_RefNode255C {
    unsigned short ref;                   // +0x00
    unsigned short flags;                 // +0x02 bit 1: the +4 handle is not owned
    void* handle;                         // +0x04 released through fn_8006A65C
    void* buf;                            // +0x08 heap block
    ~LOA_RefNode255C() {
        if (this != 0) {
            if (buf != 0) {
                fn_800403C4(lbl_804A807C, buf);
            }
            if (((flags >> 1) & 1) == 0) {
                fn_8006A65C(lbl_8054DD20, handle);
            }
        }
    }
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct LOA_RefNode2574 {
    unsigned short ref;                   // +0x00
    ~LOA_RefNode2574() {}
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// an object with a virtual destructor (deleting destructor at vtable slot +8)
struct LOA_VirtDel {
    virtual ~LOA_VirtDel();
};

// the 0x2590-byte object of fn_800679C0 / fn_80067F50 (only the fields the destructors and the factory use)
struct LOA_Preloader {
    void* vtbl;                           // +0x0000
    char pad_0004[0x2518 - 0x0004];
    unsigned long f2518;                  // +0x2518 bit 2 of the init flags word
    unsigned long f251C;                  // +0x251C init word 6
    unsigned long f2520;                  // +0x2520 init word 5
    char* name2524;                       // +0x2524 heap copy of init word 0
    char* name2528;                       // +0x2528 heap copy of init word 1
    char* buf252C;                        // +0x252C freed, not cleared
    char pad_2530[0x2534 - 0x2530];
    char* name2534;                       // +0x2534 heap copy of init word 2 (default "fxlist_PC.fxl")
    char pad_2538[0x253C - 0x2538];
    void* obj253C;                        // +0x253C released through fn_800687E0
    char pad_2540[0x2558 - 0x2540];
    LOA_VirtDel* obj2558;                 // +0x2558
    LOA_RefNode255C* node255C;            // +0x255C
    char pad_2560[0x2574 - 0x2560];
    LOA_RefNode2574* node2574;            // +0x2574
    char pad_2578[0x2588 - 0x2578];
    bool f2588;                           // +0x2588
    char pad_2589[0x2590 - 0x2589];
};

// The destructors and the factory were built without size optimisation (separate stw saves of r29-r31).
#pragma push
#pragma optimize_for_size off

// 80067AE8: deleting destructor of the preloader: frees its blocks and sub-objects, then self when flagged
extern "C" LOA_Preloader* fn_80067AE8(LOA_Preloader* self, short flags) {
    if (self != 0) {
        self->vtbl = &lbl_80449BE0;
        if (self->buf252C != 0) {
            fn_800403C4(lbl_804A807C, self->buf252C);
        }
        if (self->name2528 != 0) {
            fn_800403C4(lbl_804A807C, self->name2528);
            self->name2528 = 0;
        }
        if (self->name2524 != 0) {
            fn_800403C4(lbl_804A807C, self->name2524);
            self->name2524 = 0;
        }
        if (self->name2534 != 0) {
            fn_800403C4(lbl_804A807C, self->name2534);
            self->name2534 = 0;
        }
        if (self->obj2558 != 0) {
            delete self->obj2558;
            self->obj2558 = 0;
        }
        LOA_RefNode255C* a = self->node255C;
        if (a != 0) {
            if (--a->ref == 0) {
                delete a;
            }
            self->node255C = 0;
        }
        LOA_RefNode2574* b = self->node2574;
        if (b != 0) {
            if (--b->ref == 0) {
                delete b;
            }
            self->node2574 = 0;
        }
        fn_80068EE0((char*)self + 0x24, -1);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

// 80067CBC: deleting destructor of the preloader variant (vtable lbl_80449BF0); fn_8006A1C4 = base destructor
extern "C" LOA_Preloader* fn_80067CBC(LOA_Preloader* self, short flags) {
    if (self != 0) {
        self->vtbl = &lbl_80449BF0;
        if (self->obj2558 != 0) {
            delete self->obj2558;
            self->obj2558 = 0;
        }
        LOA_RefNode255C* a = self->node255C;
        if (a != 0) {
            if (--a->ref == 0) {
                delete a;
            }
            self->node255C = 0;
        }
        LOA_RefNode2574* b = self->node2574;
        if (b != 0) {
            if (--b->ref == 0) {
                delete b;
            }
            self->node2574 = 0;
        }
        if (self->obj253C != 0) {
            fn_800687E0(self->obj253C);
            self->obj253C = 0;
        }
        fn_8006A1C4(self, 0);
        if (flags > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

#pragma pop

// 80067E34: releases the two record arrays of the file layer and the manager / object globals
// NONMATCHING: 98% register allocation of the record globals
extern "C" void fn_80067E34(void) {
    if (lbl_804AAEB4[2] != 0) {
        if (lbl_804AAEB4[1] != 0) {
            lbl_804AAEB4[1] = 0;
        }
        lbl_804AAEB4[0] = (unsigned long)fn_800404E8(lbl_804A807C, (void*)lbl_804AAEB4[0], 0);
        lbl_804AAEB4[2] = 0;
    }
    lbl_804AAEB4[0] = 0;
    if (lbl_804AAECC[2] != 0) {
        if (lbl_804AAECC[1] != 0) {
            lbl_804AAECC[1] = 0;
        }
        lbl_804AAECC[0] = (unsigned long)fn_800404E8(lbl_804A807C, (void*)lbl_804AAECC[0], 0);
        lbl_804AAECC[2] = 0;
    }
    lbl_804AAECC[0] = 0;
    if (lbl_8054DD20 != 0) {
        fn_8006A5A8(lbl_8054DD20, 1);
        lbl_8054DD20 = 0;
    }
    if (lbl_8054DD18 != 0) {
        ((LOA_VirtObj*)lbl_8054DD18)->v0(1);
        lbl_8054DD18 = 0;
    }
}

// the 7-word descriptor of the variant (copied to a local by its constructor: the array member makes that a
// word-by-word copy kept in memory)
struct LOA_PreloaderDesc {
    const char* names[3];                 // +0x00 -> +0x2524, +0x04 -> +0x2528, +0x08 -> +0x2534 (default "fxlist_PC.fxl")
    unsigned long w3;                     // +0x0C
    unsigned long w4;                     // +0x10
    unsigned long w5;                     // +0x14 -> +0x2520
    unsigned long w6;                     // +0x18 -> +0x251C
};

// the 0x20-byte init block of the preloader (copied to +4 by fn_800679C0)
struct LOA_PreloaderInit {
    char pad_00[0x18];
    unsigned long f18;                    // +0x18 bit 29 -> +0x2518
};

// engine-heap allocation with the alignment of the current heap slot (inline operator new of the file layer)
inline void* LOA_HeapAlloc(unsigned long n) {
    unsigned long* t = (unsigned long*)fn_802CC540(0);
    char* h = lbl_804A807C;
    return fn_800400DC(h, n, *(unsigned long*)(h + (t ? t[*(unsigned long*)(h + 0x388)] : 0) * 0x2C + 0x3C));
}

// replaces a heap string member with a heap copy of src (nothing when src is null)
inline void LOA_SetString(char*& dst, const char* src) {
    const char* s = src;
    if (dst != 0) {
        fn_800403C4(lbl_804A807C, dst);
        dst = 0;
    }
    if (s != 0) {
        dst = (char*)fn_800404E8(lbl_804A807C, dst, fn_8003C0FC(s));
        fn_8003C134(dst, s);
    }
}

// the variant built by the factory: base constructor fn_8006A188, then its own vtable and the descriptor
struct LOA_PreloaderVariant : LOA_Preloader {
    static void* operator new(unsigned long n) { return LOA_HeapAlloc(n); }
    LOA_PreloaderVariant(LOA_PreloaderInit* init, const LOA_PreloaderDesc& src) {
        LOA_PreloaderDesc d;
        d = src;
        const char** nm = d.names;        // the names are read through a pointer (keeps them in registers)
        fn_8006A188(this, init);
        vtbl = &lbl_80449BF0;
        f2588 = 0;
        LOA_SetString(name2524, nm[0]);
        LOA_SetString(name2528, nm[1]);
        f251C = d.w6;
        if (nm[2] == 0) {
            LOA_SetString(name2534, "fxlist_PC.fxl");
        } else {
            LOA_SetString(name2534, nm[2]);
        }
        unsigned long fl = init->f18;
        unsigned long w5 = d.w5;
        f2520 = w5;
        f2518 = (fl >> 29) & 1;
    }
};

#pragma push
#pragma always_inline on
// 80067F50: creates the preloader variant (0x2590 bytes) from the init block and the descriptor, publishes it in
// lbl_8054DD18 / lbl_8054DD1C, creates the manager lbl_8054DD20, then (fn_8006A228 = always 1 here) resets the
// +0x90 sub-object keeping five of its words, and starts the preloader (fn_8006A230). The 0x1C-byte manager is
// allocated like a class operator new and built by fn_8006A40C.
// NONMATCHING: 99.5% register allocation only (names[1] / names[2] / default name get r28/r27 instead of r29/r28;
// the w5 / init loads are swapped); logic verified block by block
extern "C" void fn_80067F50(LOA_PreloaderInit* init, LOA_PreloaderDesc* desc) {
    LOA_Preloader* p = new LOA_PreloaderVariant(init, *desc);
    lbl_8054DD18 = p;
    lbl_8054DD1C = p;
    void* m = LOA_HeapAlloc(0x1C);
    if (m != 0) {
        m = fn_8006A40C(m);
    }
    lbl_8054DD20 = m;
    LOA_Preloader* o;
    o = (LOA_Preloader*)lbl_8054DD18;
    unsigned long bit = fn_8006A228(o) & 1;
    o->f2588 = (bit == 1);
    if (bit != 0) {
        char* b = (char*)o;
        unsigned long sv[5];
        sv[0] = *(unsigned long*)(b + 0x494);
        sv[1] = *(unsigned long*)(b + 0x49C);
        sv[2] = *(unsigned long*)(b + 0x4A4);
        sv[3] = *(unsigned long*)(b + 0x4AC);
        sv[4] = *(unsigned long*)(b + 0x4B4);
        fn_800683C4(b + 0x90);
        *(unsigned long*)(b + 0x494) = sv[0];
        *(unsigned long*)(b + 0x49C) = sv[1];
        *(unsigned long*)(b + 0x4A4) = sv[2];
        *(unsigned long*)(b + 0x4AC) = sv[3];
        *(unsigned long*)(b + 0x4B4) = sv[4];
        fn_8006A230(o);
    }
}
#pragma pop

// 80068264: raises the byte at +1 of p to v + 1 when that is larger
extern "C" void fn_80068264(unsigned char* p, unsigned long v) {
    v = v + 1;
    if (v > p[1]) {
        p[1] = (unsigned char)v;
    }
}

// 80068280: sets flag bit 0 and copies four words of the source block to +8..+0x14
// NONMATCHING: 97% register allocation of the copy
extern "C" void fn_80068280(unsigned char* p, unsigned long* src) {
    unsigned char f = p[0];
    unsigned long a = src[0];
    unsigned long b = src[1];
    f |= 1;
    unsigned long c = src[2];
    unsigned long d = src[3];
    *(unsigned long*)(p + 0x0C) = b;
    *(unsigned long*)(p + 0x08) = a;
    *(unsigned long*)(p + 0x14) = d;
    *(unsigned long*)(p + 0x10) = c;
    p[0] = f;
}

// 800682B0: sets flag bit 1 and copies two words of the source block to +0x18 / +0x1C
// NONMATCHING: 98% register allocation of the copy
extern "C" void fn_800682B0(unsigned char* p, unsigned long* src) {
    unsigned char f = p[0];
    unsigned long a = src[0];
    unsigned long b = src[1];
    f |= 2;
    *(unsigned long*)(p + 0x18) = a;
    *(unsigned long*)(p + 0x1C) = b;
    p[0] = f;
}

// 800682D0: resets the sub-object at p (its tables, its 0x100 and 0xDE0 buffers) and runs fn_800683C4
// (built without size optimisation, like the destructors: separate stw saves of r29-r31)
#pragma push
#pragma optimize_for_size off
extern "C" void* fn_800682D0(char* p) {
    fn_8006A04C(p + 0x74);
    fn_8006A098(p + 0x7C, 0, 0);
    char* q = p + 0x88;
    char* end1 = p + 0x188;
    do {
        fn_8006A0D4(q);
        q += 0x10;
    } while (q < end1);
    char* end2 = p + 0x288;
    do {
        fn_8006A0D4(end1);
        end1 += 0x10;
    } while (end1 < end2);
    *(unsigned long*)(p + 0x430) = 0x100;
    *(unsigned long*)(p + 0x434) = 0;
    *(unsigned long*)(p + 0x438) = 0;
    memset_generic(p + 0x540, 0, 0x1000);
    memset_generic(p + 0x43C, 0, 0x100);
    *(unsigned long*)(p + 0x1540) = 0xDE;
    *(unsigned long*)(p + 0x1544) = 0;
    *(unsigned long*)(p + 0x1548) = 0;
    memset_generic(p + 0x1630, 0, 0xDE0);
    memset_generic(p + 0x154C, 0, 0xDE);
    fn_800683C4(p);
    return p;
}
#pragma pop

// TOOvector::RemoveAt, instantiated for the preloader's lists (defined after its callers, as in the target)
template <class T, class U, int N>
void TOOvector<T, U, N>::RemoveAt(U i) {
    if (i != count - 1) {
        memcpy(&data[i], &data[count - 1], 4);
    }
    fn_800661E4(this, count - 1);
}
