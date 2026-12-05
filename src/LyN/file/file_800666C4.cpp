// LOA NAND preloading engine functions, 0x800666C4-0x800672A4: drains the pending-free list, opens and
// reads a NAND file into a caller buffer (with a saved header), queues the DVD / NAND read steps of the
// loader, the loading state machine (OneFrame and its End / Failed / LaunchDVDRead steps), the space and
// delete helpers of the preload lists, and the NAND completion states of the preloader.
#include "LyN/lyn.h"

struct NANDCommandBlock;

extern char lbl_804A807C[0x10];          // engine heap (fn_80007368 / fn_800400DC / fn_800403C4)
extern char lbl_8054F4C0;                // NAND directory string (small data)
extern char lbl_8054F4C8;                // NAND file name format (small data)

// virtual data source at +0x04 of the preloader; its slots are reached with raw offsets (8 + 4 * index)
struct LOA_DataSource {
    virtual void v0();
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
    char pad_08[0xC0 - 0x08];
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
    TOOvector<LOA_PreloadFileInfo*, unsigned long, 0> list320;   // +0x320 items to free (fn_800666C4)
    TOOvector<LOA_PreloadFileInfo*, unsigned long, 0> vec[3];    // +0x32C, 12 bytes each
    unsigned long f350;                   // +0x350 callback argument of the DVD read
    Callback2 f354;                       // +0x354 completion callback (non-DVD read)
    unsigned long f358;                   // +0x358 second argument of that callback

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
    long po_GetPreloadedKey(unsigned long key);
    long po_GetQueuedKey(unsigned long key, unsigned char idx);
    void b_DeleteQueuedKey(unsigned long key);
};

typedef LOA_NANDPreloading::LOA_PreloadFileInfo LOA_PreloadFileInfo;

void Loading_Callback_NANDChangeDir_End(long r, NANDCommandBlock* blk);
void Loading_Callback_NANDOpen_End(long r, NANDCommandBlock* blk);
void Loading_Callback_NANDSeek_End(long r, NANDCommandBlock* blk);
void Loading_End_Callback(long r, NANDCommandBlock* blk);
void Loading_Callback_NANDClose_End(long r, NANDCommandBlock* blk);
void Loading_Callback_FailedNANDClose_End(long r, NANDCommandBlock* blk);
void Preloading_Callback_NANDMakeSpace_End(long r, NANDCommandBlock* blk);
void Preloading_Callback_NANDDelete_End(long r, NANDCommandBlock* blk);

extern "C" char* fn_80007368(char* heap);
extern "C" void* fn_800400DC(char* heap, unsigned long size, unsigned long align);
extern "C" void fn_800403C4(char* heap, void* p);
extern "C" void* fn_80040290(char* heap, unsigned long size);
extern "C" void fn_80040488(char* heap, void* p);
extern "C" void* fn_80065A20(void* rec);
extern "C" void fn_800661E4(void* vec, unsigned long n);
extern "C" void* fn_802AB9F8(void* dst, const void* src, unsigned long n);      // memmove
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" int fn_8003C590(char* buf, const char* fmt, ...);
extern "C" long NANDChangeDir(char* dir);
extern "C" long NANDOpen(char* path, void* file, unsigned long access);
extern "C" long NANDSeek(void* file, long offset, long whence);
extern "C" long NANDClose(void* file);
extern "C" long NANDOpenAsync(char* path, void* file, unsigned long access, void (*cb)(long, NANDCommandBlock*), void* blk);
extern "C" long NANDSeekAsync(void* file, long offset, long whence, void (*cb)(long, NANDCommandBlock*), void* blk);
extern "C" long NANDCloseAsync(void* file, void (*cb)(long, NANDCommandBlock*), void* blk);
extern "C" void NANDGetTmpDirUsage(unsigned long* blocks, unsigned long* files);
extern "C" long fn_802BE500(char* path, void (*cb)(long, NANDCommandBlock*), void* blk);
extern "C" long fn_802BE6A0(void* file, void* buf, unsigned long len);
extern "C" long fn_802BE710(void* file, void* buf, unsigned long len, void (*cb)(long, NANDCommandBlock*), void* blk);
extern "C" long fn_802C0220(char* dir, void (*cb)(long, NANDCommandBlock*), void* blk);
extern "C" void fn_802CAE60(void* p);
extern "C" void fn_802CAED0(void* p);
extern "C" LOA_PreloadFileInfo* fn_80067428(void* self, unsigned long a, unsigned long b);

// the virtual slot at byte offset off of a source object (slot = 8 + 4 * index, vptr at +0)
inline void* LOA_SourceSlot(void* obj, unsigned long off) {
    return *(void**)((char*)*(void**)obj + off);
}

// 800666C4: frees every item of the pending list, last first
// NONMATCHING: 96% an extra count reload before the free call
extern "C" void fn_800666C4(LOA_NANDPreloading* self) {
    while (self->list320.count != 0) {
        unsigned long n = self->list320.count;
        LOA_PreloadFileInfo* p = self->list320.data[n - 1];
        if (n != 0) {
            fn_800661E4(&self->list320, n - 1);
        }
        fn_800403C4(lbl_804A807C, p);
    }
}

// 80066734: opens the NAND file of a load item, seeks to e and reads f bytes (rounded up to 32) into c.
// When g != 0 the first g bytes of c are kept in a heap copy and put back in front of the data.
// NONMATCHING: 91% argument-to-stack and register copy order around the header buffer
extern "C" long fn_80066734(void* a, unsigned long b, char* c, unsigned long d, unsigned long e,
                            unsigned long f, unsigned long g) {
    char buf[0x10];
    char file[0x80];
    char* tmp = 0;
    LOA_PreloadFileInfo* h = fn_80067428(a, b, d);
    if (h == 0) {
        return 0;
    }
    if (NANDChangeDir(&lbl_8054F4C0) != 0) {
        return 0;
    }
    fn_8003C590(buf, &lbl_8054F4C8, h->key);
    if (NANDOpen(buf, file, 1) != 0) {
        return 0;
    }
    if (NANDSeek(file, e, 0) != (long)e) {
        NANDClose(file);
        return 0;
    }
    if (g != 0) {
        tmp = (char*)fn_80040290(lbl_804A807C, g);
        memcpy(tmp, c, g);
    }
    unsigned long m = f & 31;
    unsigned long pad = (m != 0) ? 32 - m : 0;
    if (fn_802BE6A0(file, c, f + pad) < (long)f) {
        NANDClose(file);
        if (g != 0 && tmp != 0) {
            fn_80040488(lbl_804A807C, tmp);
        }
        return 0;
    }
    if (g != 0) {
        fn_802AB9F8(c + g, c, f);
        memcpy(c, tmp, g);
        fn_80040488(lbl_804A807C, tmp);
    }
    NANDClose(file);
    return 1;
}

// 800668C0: starts a DVD-backed load (flag 1 selects slot 0x60 when the read is run)
// NONMATCHING: 91% failure exits are one shared li r3,0 in the target, not separate blocks
extern "C" long fn_800668C0(LOA_NANDPreloading* self, unsigned long p4, unsigned long p5, char* p6,
                            unsigned long p7, unsigned long p8, unsigned long p9, void* p10, unsigned long s1) {
    if (self->f1A0 == 0) {
        LOA_PreloadFileInfo* h = fn_80067428(self, p5, p7);
        if (h != 0) {
            self->f1D4 = h;
            self->f1A0 = 1;
            self->f1B8 = p4;
            self->f1D0 = p6;
            self->f1BC = s1;
            self->f1C0 = p9;
            self->f1C8 = p8;
            self->f1B4 = 1;
            if (fn_802C0220(&lbl_8054F4C0, Loading_Callback_NANDChangeDir_End, self->block264) == 0) {
                self->f350 = (unsigned long)p10;
                fn_802CAE60(p10);
                return 1;
            }
            self->f1A0 = 0;
        }
    }
    return 0;
}

// 80066990: the same start for a non-DVD source (flag 0 selects slot 0x64 when the read is run)
// NONMATCHING: 90% failure exits are one shared li r3,0 in the target, not separate blocks
extern "C" long fn_80066990(LOA_NANDPreloading* self, unsigned long p4, unsigned long p5, char* p6,
                            unsigned long p7, unsigned long p8, unsigned long p9, LOA_NANDPreloading::Callback2 p10,
                            unsigned long s1, unsigned long s2) {
    if (self->f1A0 == 0) {
        LOA_PreloadFileInfo* h = fn_80067428(self, p5, p7);
        if (h != 0) {
            self->f1D4 = h;
            self->f1A0 = 1;
            self->f1B4 = 0;
            self->f1B8 = p4;
            self->f1D0 = p6;
            self->f354 = p10;
            self->f358 = s1;
            self->f1BC = s2;
            self->f1C0 = p9;
            self->f1C8 = p8;
            if (fn_802C0220(&lbl_8054F4C0, Loading_Callback_NANDChangeDir_End, self->block264) == 0) {
                return 1;
            }
            self->f1A0 = 0;
        }
    }
    return 0;
}

// 80066A60: the directory change finished: open the NAND file of the work item
void LOA_NANDPreloading::Loading_NANDChangeDir_End(long r) {
    if (r == 0) {
        char buf[0x10];
        fn_8003C590(buf, &lbl_8054F4C8, f1D4->key);
        if (NANDOpenAsync(buf, file1D8, 1, Loading_Callback_NANDOpen_End, block264) != 0) {
            f1A8 = 1;
        }
    } else {
        f1A8 = 1;
    }
}

// 80066AE0: the file is open: seek to the stored offset
void LOA_NANDPreloading::Loading_NANDOpen_End(long r) {
    if (r == 0) {
        if (NANDSeekAsync(file1D8, (long)f1C8, 0, Loading_Callback_NANDSeek_End, block264) != 0) {
            f1A8 = 1;
        }
    } else {
        f1A8 = 1;
    }
}

// NONMATCHING: 99% the seek compare branch layout
// 80066B48: the seek finished at the stored offset (1B0) or elsewhere (failed, 1A8)
void LOA_NANDPreloading::Loading_NANDSeek_End(long r) {
    if ((unsigned long)r != f1C8) {
        f1A8 = 1;
    } else {
        f1B0 = 1;
    }
}

// NONMATCHING: 94% register choice for the heap pointer and the read length
// 80066B6C: allocates the header copy, reads the chunk into the destination buffer
void LOA_NANDPreloading::Loading_NANDSeek_End_Do() {
    if (f1BC != 0) {
        char* hp = fn_80007368(lbl_804A807C);
        f1CC = (char*)fn_800400DC(lbl_804A807C, f1BC, *(unsigned long*)(hp + 0x24));
        memcpy(f1CC, f1D0, f1BC);
    }
    unsigned long m = f1C0 & 31;
    if (m != 0) {
        f1C4 = 32 - m;
    } else {
        f1C4 = 0;
    }
    if (fn_802BE710(file1D8, f1D0, f1C0 + f1C4, Loading_End_Callback, block264) != 0) {
        f1A8 = 1;
    }
}

// NONMATCHING: 99% comparison operand order
// 80066C24: the read finished: r below the requested length is a failure
void LOA_NANDPreloading::Loading_End(long r) {
    if ((unsigned long)r < f1C0) {
        f1A8 = 1;
    } else {
        f1AC = 1;
    }
}

// 80066C48: the read is complete: move the data behind the header, restore the header, close the file
void LOA_NANDPreloading::Loading_End_Do() {
    if (f1BC != 0) {
        fn_802AB9F8(f1D0 + f1BC, f1D0, f1C0);
        memcpy(f1D0, f1CC, f1BC);
    }
    if (f1CC != 0) {
        fn_800403C4(lbl_804A807C, f1CC);
        f1CC = 0;
    }
    if (f1B4 != 0) {
        fn_802CAED0((void*)f350);
    } else {
        f354((unsigned long)f1C0, f358);
    }
    if (NANDCloseAsync(file1D8, Loading_Callback_NANDClose_End, block264) != 0) {
        f1D4 = 0;
        f1A0 = 0;
    }
}

// 80066D10: failed load: free the header copy, drop the work item, close the file, flag a close failure
void LOA_NANDPreloading::Loading_Failed_Do() {
    if (f1CC != 0) {
        fn_800403C4(lbl_804A807C, f1CC);
        f1CC = 0;
    }
    DeleteAskFor(f1D4);
    if (NANDCloseAsync(file1D8, Loading_Callback_FailedNANDClose_End, block264) != 0) {
        f1A4 = 1;
    }
}

// 80066D88: runs the pending steps of the loader, one per frame
void LOA_NANDPreloading::Loading_OneFrame() {
    if (f1B0 != 0) {
        Loading_NANDSeek_End_Do();
        f1B0 = 0;
    }
    if (f1AC != 0) {
        Loading_End_Do();
        f1AC = 0;
    }
    if (f1A8 != 0) {
        Loading_Failed_Do();
        f1A8 = 0;
    }
    if (f1A4 != 0) {
        Loading_LaunchDVDRead();
        f1A4 = 0;
    }
}

// NONMATCHING: 99% the two vtable call sites are scheduled in a different order
// 80066E1C: starts the read through the source (slot 0x60 with the DVD flag, slot 0x64 otherwise)
void LOA_NANDPreloading::Loading_LaunchDVDRead() {
    if (f1B4 != 0) {
        ((long (*)(void*, unsigned long, char*, unsigned long, unsigned long, unsigned long, unsigned long))
            LOA_SourceSlot(src, 0x60))(src, f1B8, f1D0, f1C8, f1C0, f350, f1BC);
    } else {
        ((long (*)(void*, unsigned long, char*, unsigned long, unsigned long, void*, unsigned long, unsigned long))
            LOA_SourceSlot(src, 0x64))(src, f1B8, f1D0, f1C8, f1C0, (void*)f354, f358, f1BC);
    }
    f1D4 = 0;
    f1A0 = 0;
}

// 80066EBC: queues a work item, or frees it when its key is already queued / preloaded
extern "C" void fn_80066EBC(LOA_NANDPreloading* self, LOA_PreloadFileInfo* rec) {
    if (self->po_GetQueuedKey(rec->key, rec->state) == 0) {
        if (rec->state != 6 || self->po_GetPreloadedKey(rec->key) == 0) {
            self->list320.push_back(rec);
            return;
        }
    }
    fn_800403C4(lbl_804A807C, rec);
}

// 80066F44: true when the temporary NAND directory has room for n bytes and fewer than 64 files
long LOA_NANDPreloading::b_CheckSpace(unsigned long n) {
    unsigned long blocks;
    unsigned long files;
    unsigned long want = (n >> 14) + 1;
    NANDGetTmpDirUsage(&blocks, &files);
    if (files < 0x40 && want <= 0xA00 - blocks) {
        return 1;
    }
    return 0;
}

// NONMATCHING: 87% candidate scan keeps the best index in a different register; block layout differs
// 80066FA4: frees one item of the lists 0..idx (the one closest to n) by deleting its NAND file
long LOA_NANDPreloading::b_MakeSpace(unsigned long n, unsigned char idx) {
    if (idx >= 3) {
        return 0;
    }
    for (unsigned long k = 0; k < 3; k++) {
        if (idx < k) {
            continue;
        }
        while (vec[k].count != 0) {
            unsigned long cnt = vec[k].count;
            LOA_PreloadFileInfo* best = vec[k].data[0];
            unsigned long bi = 0;
            for (unsigned long i = 1; i < cnt; i++) {
                LOA_PreloadFileInfo* cand = vec[k].data[i];
                unsigned long A = best->f14;
                unsigned long B = cand->f14;
                if (A > n) {
                    if (B > n && B < A) {
                        best = cand;
                        bi = i;
                    }
                } else if (A < n && B > A) {
                    best = cand;
                    bi = i;
                }
            }
            char buf[0x10];
            fn_8003C590(buf, &lbl_8054F4C8, best->key);
            if (fn_802BE500(buf, Preloading_Callback_NANDMakeSpace_End, pad_C4) == 0) {
                vec[k].RemoveAt(bi);
                fn_800403C4(lbl_804A807C, best);
                return 1;
            }
        }
    }
    return 0;
}

// 800670DC: removes entry i of a TOOvector by moving the last entry into its place
template <class T, class U, int N>
void TOOvector<T, U, N>::RemoveAt(U i) {
    if (i != count - 1) {
        memcpy(&data[i], &data[count - 1], 4);
    }
    fn_800661E4(this, count - 1);
}

// NONMATCHING: 99% branch layout of the state choice
// 80067140: state 5 when the make-space delete failed, 1 otherwise
void LOA_NANDPreloading::Preloading_NANDMakeSpace_End(long r) {
    if (r != 0) {
        state = 1;
    } else {
        state = 5;
    }
}

// 80067160: queues a state-5 work item for the key of p and frees the list entry p
void LOA_NANDPreloading::DeleteAskFor(LOA_PreloadFileInfo* p) {
    p->state = 5;
    char* heap = fn_80007368(lbl_804A807C);
    LOA_PreloadFileInfo* rec = (LOA_PreloadFileInfo*)fn_800400DC(lbl_804A807C, 0x18, *(unsigned long*)(heap + 0x24));
    if (rec != 0) {
        rec = (LOA_PreloadFileInfo*)fn_80065A20(rec);
    }
    rec->state = 5;
    rec->key = p->key;
    fn_80066EBC(this, rec);
}

// NONMATCHING: 92% loop structure and register allocation of the list scan
// 800671E0: deletes the preloaded file of the current item when it is in one of the lists; 1 when started
long LOA_NANDPreloading::b_DeletePreloadedFile() {
    for (unsigned long k = 0; k < 3; k++) {
        for (unsigned long i = 0; i < vec[k].count; i++) {
            LOA_PreloadFileInfo* e = vec[k].data[i];
            if (e->key == cur->key) {
                char buf[0x10];
                fn_8003C590(buf, &lbl_8054F4C8, cur->key);
                if (fn_802BE500(buf, Preloading_Callback_NANDDelete_End, pad_C4) == 0) {
                    return 1;
                }
                cur = 0;
                return 0;
            }
        }
    }
    return 0;
}

// 800672A4: state 0xB when the delete failed, 0xC otherwise
void LOA_NANDPreloading::Preloading_NANDDelete_End(long r) {
    if (r == 0) {
        state = 0xB;
    } else {
        state = 0xC;
    }
}
