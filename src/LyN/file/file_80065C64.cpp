// LOA NAND preloading engine functions, 0x80065C64-0x8006663C: read the file references of a
// preload bundle (BIG file header), walk the reference table, and drive the NAND create / open /
// write / close command chain (the callbacks set the state word at +0x00 of the preloader).
#include "LyN/lyn.h"

struct BIG_tt_FileHeader_;
struct NANDCommandBlock;
struct i64_ {
    unsigned long hi;
    unsigned long lo;
    i64_& operator=(const i64_& o) { hi = o.hi; lo = o.lo; return *this; }   // __as__4i64_FRC4i64_ (0x8002B8E4)
};

class BIG {
public:
    long RefsReadFileHeaderAsync(BIG_tt_FileHeader_* hdr, void* buf, unsigned long n, i64_ pos, void* cb);
};

extern char lbl_804A807C[0x10];          // engine heap (fn_80007368 / fn_800400DC / fn_800403C4)
extern char lbl_8054F4C0;                // NAND directory string (small data)
extern char lbl_8054F4C8;                // NAND file name format (small data)

extern "C" char* fn_80007368(char* heap);
extern "C" void* fn_800400DC(char* heap, unsigned long size, unsigned long align);
extern "C" void fn_800403C4(char* heap, void* p);
extern "C" void* fn_80065A20(void* rec);
extern "C" void fn_80066EBC(void* self, void* rec);   // queues rec (AskFor)
extern "C" i64_ fn_8002B628(void* src, unsigned long key);
extern "C" bool fn_800655B4(void* vec, unsigned long n);
extern "C" void fn_800661E4(void* vec, unsigned long n);
extern "C" int fn_8003C590(char* buf, const char* fmt, ...);
extern "C" long fn_802BE190(char* path, unsigned long a, unsigned long b, void (*cb)(long, NANDCommandBlock*), void* blk);
extern "C" long fn_802BE800(void* file, unsigned long off, unsigned long len, void (*cb)(long, NANDCommandBlock*), void* blk);
extern "C" long fn_802C0220(char* dir, void (*cb)(long, NANDCommandBlock*), void* blk);
extern "C" long NANDOpenAsync(char* path, void* file, unsigned long access, void (*cb)(long, NANDCommandBlock*), void* blk);
extern "C" long NANDCloseAsync(void* file, void (*cb)(long, NANDCommandBlock*), void* blk);
extern "C" void fn_80065720(long r, NANDCommandBlock* blk);

void Preloading_Callback_ReadReferences_End();
void Preloading_Callback_ReadHeader_End();
void Preloading_Callback_NANDChangeDir_End(long r, NANDCommandBlock* blk);
void Preloading_Callback_NANDCreate_End(long r, NANDCommandBlock* blk);
void Preloading_Callback_NANDOpen_End(long r, NANDCommandBlock* blk);
void Preloading_Callback_WriteNAND_End(long r, NANDCommandBlock* blk);
void Preloading_Callback_ReadDVD_End(long r, void* p);

// virtual data source at +0x04 of the preloader. Slot offset = 8 + 4 * index (no RTTI word).
struct LOA_DataSource {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual long v15(i64_ pos, void* buf, void (*cb)());                                  // +0x44
    virtual void v16(); virtual void v17();
    virtual long v18(void* p, unsigned long key, unsigned long zero, void* buf);            // +0x50
    virtual void v19(void* p);                                                              // +0x54
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual long v23(void* p, unsigned long off, unsigned long pos, unsigned long len,
                     void (*cb)(long, void*), unsigned long z1, unsigned long z2);          // +0x64
    virtual void v24();
    virtual long v25(void* p);                                                              // +0x6C
};

// TOOvector<T,Ul,0>: data, count, max (same layout as the other TOOvector users)
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U max;
    void push_back(const T& v);
};

class LOA_NANDPreloading {
public:
    struct LOA_PreloadFileInfo {          // 0x18 bytes: a queued file / the current work item
        unsigned char state;              // +0x00
        char pad_01[3];
        unsigned long key;                // +0x04
        unsigned long f08;                // +0x08
        unsigned char f0C;                // +0x0C (index of the TOOvector set)
        unsigned char f0D;                // +0x0D
        char pad_0E[2];
        unsigned long f10;                // +0x10
        unsigned long f14;                // +0x14
    };

    unsigned long state;                  // +0x00
    LOA_DataSource* src;                  // +0x04
    unsigned long f08;                    // +0x08 (passed by address to the source)
    unsigned long f0C;                    // +0x0C
    char pad_10[4];
    unsigned long f14;                    // +0x14
    unsigned long f18;                    // +0x18
    char pad_1C[4];
    unsigned long f20;                    // +0x20
    unsigned long f24;                    // +0x24
    unsigned long f28;                    // +0x28
    unsigned long f2C;                    // +0x2C
    unsigned long f30;                    // +0x30 (ref table pointer)
    char pad_34[0xC0 - 0x34];             // +0x34 NAND file info (passed by address)
    LOA_PreloadFileInfo* cur;             // +0xC0
    char pad_C4[0x180 - 0xC4];            // +0xC4 NAND command block (passed by address)
    char buf180[8];                       // +0x180 header buffer (passed by address)
    unsigned long total188;               // +0x188 header size in bytes
    char pad_18C[0x32C - 0x18C];
    TOOvector<LOA_PreloadFileInfo*, unsigned long, 0> vec[3];   // +0x32C, 12 bytes each

    void Preloading_ReadFileRefs();
    void Preloading_PreloadRef();
    void Preloading_PreloadFile();
    void Preloading_NANDChangeDir_End(long r);
    void Preloading_CreateNANDFile();
    void Preloading_NANDCreate_End(long r);
    void Preloading_OpenNANDFile();
    void Preloading_NANDOpen_End(long r);
    void Preloading_ReadDVD();
    void Preloading_WriteNAND();
    void Preloading_WriteNAND_End(long r);
    void DeleteAskFor(LOA_PreloadFileInfo* p);
    long b_CheckSpace(unsigned long n);
    long b_MakeSpace(unsigned long n, unsigned char idx);
    long po_GetPreloadedKey(unsigned long key);
    long po_GetQueuedKey(unsigned long key, unsigned char idx);
    void b_DeleteQueuedKey(unsigned long key);
    long b_DeletePreloadedFile();
};

typedef LOA_NANDPreloading::LOA_PreloadFileInfo LOA_PreloadFileInfo;

// 80065C64: reads the references of the preload bundle
void LOA_NANDPreloading::Preloading_ReadFileRefs() {
    i64_ pos;
    pos = fn_8002B628(src, cur->key);
    f30 = f2C;
    if (((BIG*)src)->RefsReadFileHeaderAsync((BIG_tt_FileHeader_*)buf180, (void*)f2C, f20, pos, (void*)Preloading_Callback_ReadReferences_End) == 0) {
        fn_800403C4(lbl_804A807C, cur);
        cur = 0;
    }
}

// 80065CF8: walks the reference table, one record per entry
void LOA_NANDPreloading::Preloading_PreloadRef() {
    bool none;
    unsigned long n;
    unsigned long i;
    char* tbl;
    n = total188 / 12;
    tbl = (char*)f30;
    none = tbl == 0;
    for (i = 0; !none && i < n; i++) {
        unsigned long key = *(unsigned long*)(tbl + i * 12);
        if (key == 0) {
            continue;
        }
        char* heap = fn_80007368(lbl_804A807C);
        LOA_PreloadFileInfo* rec = (LOA_PreloadFileInfo*)fn_800400DC(lbl_804A807C, 0x18, *(unsigned long*)(heap + 0x24));
        if (rec != 0) {
            rec = (LOA_PreloadFileInfo*)fn_80065A20(rec);
        }
        rec->key = key;
        switch (cur->state) {
        case 2:
            rec->state = 2;
            rec->f08 = cur->f08;
            rec->f0C = cur->f0C;
            rec->f0D = cur->f0D;
            break;
        case 4:
            rec->state = 4;
            break;
        case 3:
            rec->state = 3;
            break;
        }
        fn_80066EBC(this, rec);
    }
    fn_800403C4(lbl_804A807C, cur);
    cur = 0;
}

// 80065E28: starts the header read of the current file
void LOA_NANDPreloading::Preloading_PreloadFile() {
    i64_ pos;
    pos = fn_8002B628(src, cur->key);
    long release = 1;
    if (pos.hi != 0xFFFFFFFF) {
        if (src->v15(pos, buf180, (void (*)())Preloading_Callback_ReadHeader_End) != 0) {
            release = 0;
        }
    }
    if (release) {
        fn_800403C4(lbl_804A807C, cur);
        cur = 0;
    }
}

// 80065ED8: decides between a direct change of directory and making room in the NAND
extern "C" void fn_80065ED8(LOA_NANDPreloading* self) {
    self->src->v18(&self->f08, self->cur->key, 0, self->buf180);
    self->f24 = self->f18;
    if (self->f18 < 0x80) {
        self->state = 1;
        return;
    }
    if (self->b_CheckSpace(self->f18)) {
        self->cur->f08 = self->src->v25(&self->f08);
        self->cur->f10 = self->f0C;
        self->cur->f14 = 0;
        if (fn_802C0220(&lbl_8054F4C0, Preloading_Callback_NANDChangeDir_End, self->pad_C4) != 0) {
            self->state = 1;
        }
    } else {
        if (self->b_MakeSpace(self->f24, self->cur->f0D) != 0) {
            self->src->v19(&self->f08);
        } else {
            self->state = 1;
        }
    }
}

// 80065FF4
void LOA_NANDPreloading::Preloading_NANDChangeDir_End(long r) {
    if (r != 0) {
        state = 1;
    } else {
        state = 8;
    }
}

// 80066014: creates the NAND file for the current entry
void LOA_NANDPreloading::Preloading_CreateNANDFile() {
    char buf[0x10];
    fn_8003C590(buf, &lbl_8054F4C8, cur->key);
    if (fn_802BE190(buf, 0x30, 0, Preloading_Callback_NANDCreate_End, pad_C4) != 0) {
        state = 1;
    }
}

// 80066080
void LOA_NANDPreloading::Preloading_NANDCreate_End(long r) {
    if (r != 0) {
        state = 1;
    } else {
        state = 9;
    }
}

// 800660A0: queues the current entry and opens its NAND file
void LOA_NANDPreloading::Preloading_OpenNANDFile() {
    cur->state = 7;
    vec[cur->f0C].push_back(cur);
    char buf[0x10];
    fn_8003C590(buf, &lbl_8054F4C8, cur->key);
    if (NANDOpenAsync(buf, pad_34, 2, Preloading_Callback_NANDOpen_End, pad_C4) != 0) {
        state = 1;
    }
}

// 80066134: TOOvector<LOA_PreloadFileInfo*,Ul,0>::push_back(const LOA_PreloadFileInfo*&)
template <class T, class U, int N>
void TOOvector<T, U, N>::push_back(const T& v) {
    bool ok;
    if (data == 0 || count == max) {
        unsigned long nm = ((max * 3) >> 1) + 4;
        unsigned long lim = max * 2;
        if (nm > lim) {
            nm = lim;
        }
        if (nm < 4) {
            nm = 4;
        }
        ok = fn_800655B4((void*)this, nm);
    } else {
        ok = true;
    }
    if (ok) {
        data[count] = v;
        fn_800661E4((void*)this, count + 1);
    }
}

// 800661E4: TOOvector SetSize
extern "C" void fn_800661E4(void* self, unsigned long n) {
    TOOvector<void*, unsigned long, 0>* v = (TOOvector<void*, unsigned long, 0>*)self;
    if (n > v->max) {
        fn_800655B4(self, n);
    }
    v->count = n;
}

// 80066224
void LOA_NANDPreloading::Preloading_NANDOpen_End(long r) {
    if (r != 0) {
        state = 1;
    } else {
        state = 3;
    }
}

// 80066244: reads the next chunk of the preloaded data from the DVD
void LOA_NANDPreloading::Preloading_ReadDVD() {
    if (cur->f14 < f24) {
        f30 = f2C;
        unsigned long len = f24 - cur->f14;
        if (f20 <= len) {
            len = f20;
        }
        f28 = len;
        if (src->v23(&f08, f30, cur->f14, len, Preloading_Callback_ReadDVD_End, 0, 0) == 0) {
            state = 1;
        }
    } else {
        state = 10;
    }
}

// 800662F4: writes the current chunk to the NAND
void LOA_NANDPreloading::Preloading_WriteNAND() {
    f30 = f2C;
    if (fn_802BE800(pad_34, f2C, f28, Preloading_Callback_WriteNAND_End, pad_C4) != 0) {
        state = 1;
    }
}

// 8006634C
void LOA_NANDPreloading::Preloading_WriteNAND_End(long r) {
    if ((unsigned long)r != f28) {
        state = 1;
        return;
    }
    cur->f14 += f28;
    state = 3;
}

// 80066380: releases the current entry unless its key is still known to the lists
extern "C" void fn_80066380(LOA_NANDPreloading* self) {
    if (!self->po_GetPreloadedKey(self->cur->key)) {
        if (!self->po_GetQueuedKey(self->cur->key, 6)) {
            fn_800403C4(lbl_804A807C, self->cur);
        }
    }
    self->cur = 0;
}

// 800663F0: closes the NAND file of the current entry
extern "C" void fn_800663F0(LOA_NANDPreloading* self) {
    self->src->v19(&self->f08);
    if (NANDCloseAsync(self->pad_34, fn_80065720, self->pad_C4) != 0) {
        self->cur = 0;
    }
}

// 80066454: queues a state-4 record when a source and a key are present
extern "C" void fn_80066454(LOA_NANDPreloading* self, long k) {
    if (self->src != 0 && k != 0) {
        char* heap = fn_80007368(lbl_804A807C);
        LOA_NANDPreloading::LOA_PreloadFileInfo* rec =
            (LOA_NANDPreloading::LOA_PreloadFileInfo*)fn_800400DC(lbl_804A807C, 0x18, *(unsigned long*)(heap + 0x24));
        if (rec != 0) {
            rec = (LOA_NANDPreloading::LOA_PreloadFileInfo*)fn_80065A20(rec);
        }
        rec->state = 4;
        rec->key = k;
        fn_80066EBC(self, rec);
    }
}

// 800664DC: deletes the current entry from the preloaded or the queued lists
extern "C" void fn_800664DC(LOA_NANDPreloading* self) {
    if (self->b_DeletePreloadedFile() == 0) {
        self->b_DeleteQueuedKey(self->cur->key);
        fn_800403C4(lbl_804A807C, self->cur);
        self->cur = 0;
    }
}

// 80066538: queues a state-1 record when a source is present
extern "C" void fn_80066538(LOA_NANDPreloading* self) {
    if (self->src != 0) {
        char* heap = fn_80007368(lbl_804A807C);
        LOA_NANDPreloading::LOA_PreloadFileInfo* rec =
            (LOA_NANDPreloading::LOA_PreloadFileInfo*)fn_800400DC(lbl_804A807C, 0x18, *(unsigned long*)(heap + 0x24));
        if (rec != 0) {
            rec = (LOA_NANDPreloading::LOA_PreloadFileInfo*)fn_80065A20(rec);
        }
        rec->state = 1;
        fn_80066EBC(self, rec);
    }
}

// 800665B0: deletes every queued ask-for entry of the three lists, then the current work item
extern "C" void fn_800665B0(LOA_NANDPreloading* self) {
    unsigned long cnt;
    unsigned long idx;
    for (idx = 0; idx < 3; idx++) {
        cnt = self->vec[idx].count;
        for (unsigned long i = 0; i < cnt; i++) {
            self->DeleteAskFor(self->vec[idx].data[i]);
        }
    }
    fn_800403C4(lbl_804A807C, self->cur);
    self->cur = 0;
}

// 8006663C: queues a state-3 record when a source and a key are present
extern "C" void fn_8006663C(LOA_NANDPreloading* self, long k) {
    if (self->src != 0 && k != 0) {
        char* heap = fn_80007368(lbl_804A807C);
        LOA_NANDPreloading::LOA_PreloadFileInfo* rec =
            (LOA_NANDPreloading::LOA_PreloadFileInfo*)fn_800400DC(lbl_804A807C, 0x18, *(unsigned long*)(heap + 0x24));
        if (rec != 0) {
            rec = (LOA_NANDPreloading::LOA_PreloadFileInfo*)fn_80065A20(rec);
        }
        rec->state = 3;
        rec->key = k;
        fn_80066EBC(self, rec);
    }
}
