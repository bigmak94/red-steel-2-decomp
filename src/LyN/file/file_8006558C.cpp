// LOA NAND preloading engine functions, 0x8006558C-0x80065A60: the NAND / DVD completion callbacks
// (each one stores a state word or forwards the result to the preloader member of the same name),
// the TOOvector grow helper, the preload work item allocator and the preload queue pump.
#include "LyN/lyn.h"

struct NANDCommandBlock;
struct i64_ {
    unsigned long hi;
    unsigned long lo;
    i64_& operator=(const i64_& o) { hi = o.hi; lo = o.lo; return *this; }   // __as__4i64_FRC4i64_ (0x8002B8E4)
};

extern char lbl_804A807C[0x10];          // engine heap (fn_80007368 / fn_800400DC / fn_800403C4)
extern unsigned long lbl_8054DC30;       // reader mode argument for fn_8002BE1C
extern unsigned long lbl_8054DBA0;       // start time (high word)
extern unsigned long lbl_8054DBA4;       // start time (low word)
extern double lbl_8054DBD0;              // ticks to seconds factor

extern "C" char* fn_80007368(void* heap);
extern "C" void* fn_800400DC(char* heap, unsigned long size, unsigned long align);
extern "C" void fn_800403C4(char* heap, void* p);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* fn_80065A20(void* rec);
extern "C" void fn_80066380(void* self, long r);
extern "C" void fn_80066EBC(void* self, void* rec);   // queues rec (AskFor)
extern "C" i64_ fn_8002B628(void* src, unsigned long key);
extern "C" unsigned long fn_8002BE1C(unsigned long v, unsigned long sub, unsigned long mode);
extern "C" double fn_802A67C8(unsigned long hi, unsigned long lo);
extern "C" long long OSGetTime();
extern "C" void fn_8006558C();
extern "C" void fn_80065720(long r, NANDCommandBlock* blk);

// virtual data source at +0x04 of the preloader. Slot offset = 8 + 4 * index (no RTTI word).
struct LOA_DataSource {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual long v15(i64_ pos, void* buf, void (*cb)());                                   // +0x44
    virtual void v16(); virtual void v17();
    virtual long v18(void* p, unsigned long key, unsigned long zero, void* buf);            // +0x50
    virtual void v19(void* p);                                                              // +0x54
    virtual void v20(); virtual void v21();
    virtual long v22(void* p, unsigned long off, unsigned long pos, unsigned long len,
                     void (*cb)(long, void*), unsigned long z1, unsigned long z2);          // +0x64
    virtual void v23(); virtual void v24();
    virtual long v25(void* p);                                                              // +0x6C
};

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

class LOA_NANDPreloading {
public:
    unsigned long state;              // +0x00
    LOA_DataSource* src;              // +0x04
    unsigned long f08;                // +0x08
    unsigned long f0C;                // +0x0C
    char pad_10[0xC0 - 0x10];
    LOA_PreloadFileInfo* cur;         // +0xC0
    char pad_C4[0x180 - 0xC4];
    char buf180[8];                   // +0x180 header buffer (passed by address)
    char pad_188[0x1A0 - 0x188];
    unsigned long f1A0;               // +0x1A0
    unsigned long f1A4;               // +0x1A4
    char pad_1A8[0x1D4 - 0x1A8];
    unsigned long f1D4;               // +0x1D4
    char pad_1D8[0x360 - 0x1D8];
    float timeSec;                    // +0x360 (seconds since the start time, set by fn_8006593C)
    unsigned long f364;               // +0x364

    void Preloading_NANDChangeDir_End(long r);
    void Preloading_NANDCreate_End(long r);
    void Preloading_NANDOpen_End(long r);
    void Preloading_NANDDelete_End(long r);
    void Preloading_NANDMakeSpace_End(long r);
    void Preloading_WriteNAND_End(long r);
    void Loading_NANDChangeDir_End(long r);
    void Loading_NANDOpen_End(long r);
    void Loading_NANDSeek_End(long r);
    void Loading_End(long r);
    void b_DeleteQueuedKey(unsigned long key);
};

extern "C" LOA_NANDPreloading* fn_8003E6DC();   // the preloader object (DynAccess singleton slot)

// 8006558C: state 6 (the file header read is done)
extern "C" void fn_8006558C() {
    LOA_NANDPreloading* p = fn_8003E6DC();
    p->state = 6;
}

// TOOvector grow: data, count, max. Shrinks count to n, reallocates data to n entries.
struct TOOvec_ { void* data; unsigned long count; unsigned long max; };

extern "C" long fn_800655B4(void* vec, unsigned long n) {
    TOOvec_* v = (TOOvec_*)vec;
    if (n != v->max) {
        if (v->count > n) {
            v->count = n;
        }
        void* p = fn_800404E8(lbl_804A807C, v->data, n * 4);
        if (n != 0 && p == 0) {
            return 0;
        }
        v->data = p;
        v->max = n;
    }
    return 1;
}

// 80065634: state 7 (references read)
void Preloading_Callback_ReadReferences_End() {
    LOA_NANDPreloading* p = fn_8003E6DC();
    p->state = 7;
}

// 8006565C: state 2 (header read)
void Preloading_Callback_ReadHeader_End() {
    LOA_NANDPreloading* p = fn_8003E6DC();
    p->state = 2;
}

void Preloading_Callback_NANDChangeDir_End(long r, NANDCommandBlock* blk) {
    fn_8003E6DC()->Preloading_NANDChangeDir_End(r);
}

void Preloading_Callback_NANDCreate_End(long r, NANDCommandBlock* blk) {
    fn_8003E6DC()->Preloading_NANDCreate_End(r);
}

void Preloading_Callback_NANDOpen_End(long r, NANDCommandBlock* blk) {
    fn_8003E6DC()->Preloading_NANDOpen_End(r);
}

// 80065720: forwards to fn_80066380 (the NAND close step of the preloader)
extern "C" void fn_80065720(long r, NANDCommandBlock* blk) {
    fn_80066380(fn_8003E6DC(), r);
}

void Preloading_Callback_NANDDelete_End(long r, NANDCommandBlock* blk) {
    fn_8003E6DC()->Preloading_NANDDelete_End(r);
}

void Preloading_Callback_NANDMakeSpace_End(long r, NANDCommandBlock* blk) {
    fn_8003E6DC()->Preloading_NANDMakeSpace_End(r);
}

// 800657BC: state 4 (DVD read done, the argument is not used)
void Preloading_Callback_ReadDVD_End(long r, void* arg) {
    LOA_NANDPreloading* pre = fn_8003E6DC();
    pre->state = 4;
}

void Preloading_Callback_WriteNAND_End(long r, NANDCommandBlock* blk) {
    fn_8003E6DC()->Preloading_WriteNAND_End(r);
}

void Loading_Callback_NANDChangeDir_End(long r, NANDCommandBlock* blk) {
    fn_8003E6DC()->Loading_NANDChangeDir_End(r);
}

void Loading_Callback_NANDOpen_End(long r, NANDCommandBlock* blk) {
    fn_8003E6DC()->Loading_NANDOpen_End(r);
}

void Loading_Callback_NANDSeek_End(long r, NANDCommandBlock* blk) {
    fn_8003E6DC()->Loading_NANDSeek_End(r);
}

void Loading_End_Callback(long r, NANDCommandBlock* blk) {
    fn_8003E6DC()->Loading_End(r);
}

// 800658E8: clears the two loading words after a NAND close
void Loading_Callback_NANDClose_End(long r, NANDCommandBlock* blk) {
    LOA_NANDPreloading* p = fn_8003E6DC();
    p->f1D4 = 0;
    p->f1A0 = 0;
}

// 80065914: flags a failed NAND close (word +0x1A4 = 1)
void Loading_Callback_FailedNANDClose_End(long r, NANDCommandBlock* blk) {
    LOA_NANDPreloading* p = fn_8003E6DC();
    p->f1A4 = 1;
}

// 8006593C: starts a timed preload item. Stores the source and the elapsed time since the start
// stamp, then allocates a work item (state 2) and queues it. Does nothing when key is 0.
// Logic fix: fn_80066EBC takes the work item as its second argument (the call passed only the preloader).
extern "C" void fn_8006593C(LOA_NANDPreloading* self, LOA_DataSource* src, long key, unsigned char a, unsigned char b) {
    if (key != 0) {
        unsigned long hi = lbl_8054DBA0;
        unsigned long lo = lbl_8054DBA4;
        long long now = OSGetTime();
        long long dt = now - (((long long)hi << 32) | lo);
        double secs = fn_802A67C8((unsigned long)(dt >> 32), (unsigned long)dt);
        double k = lbl_8054DBD0;
        self->f364 = 0;
        self->src = src;
        self->timeSec = (float)(k * secs);

        char* hp = fn_80007368(lbl_804A807C);
        LOA_PreloadFileInfo* rec = (LOA_PreloadFileInfo*)fn_800400DC(lbl_804A807C, 0x18, *(unsigned long*)(hp + 0x24));
        if (rec != 0) {
            rec = (LOA_PreloadFileInfo*)fn_80065A20(rec);
        }
        rec->state = 2;
        rec->key = key;
        rec->f08 = (unsigned long)src;
        rec->f0C = a;
        rec->f0D = b;
        if (rec->f0C >= 3) {
            rec->f0C = 0;
        }
        fn_80066EBC(self, rec);
    }
}

// 80065A20: zeroes a preload work item and returns it
extern "C" void* fn_80065A20(void* p) {
    LOA_PreloadFileInfo* rec = (LOA_PreloadFileInfo*)p;
    rec->key = 0;
    rec->f08 = 0;
    rec->f0C = 0;
    rec->f10 = 0;
    rec->f14 = 0;
    rec->state = 0;
    return p;
}

// 80065A40: pump of the preload queue. Walks the six queues against the current work item (cur):
// a matching item is moved to the next state, a state-3 item is removed from the queue; when nothing
// matched, the item is handed to the data source (v15) with the completion callback, and freed when
// that fails.
// Logic fix: both fn_80066EBC calls pass the new work item as the second argument.
// NONMATCHING: 98.4% the first fn_8002B628 result keeps no return-value temp (target stores it at 0x20(r1) too);
// `release` gets r25 instead of r26
extern "C" void fn_80065A40(LOA_NANDPreloading* self) {
    long found = 0;
    for (unsigned long i = 1; i <= 6; i++) {
        unsigned long x = fn_8002BE1C(self->cur->key, lbl_8054DC30, i);
        if (x == self->cur->key) {
            continue;
        }
        i64_ e;
        e = fn_8002B628(self->src, x);
        if (e.hi == 0xFFFFFFFF) {
            continue;
        }
        found = 1;
        switch (self->cur->state) {
        case 2: {
            char* hp = fn_80007368(lbl_804A807C);
            LOA_PreloadFileInfo* rec = (LOA_PreloadFileInfo*)fn_800400DC(lbl_804A807C, 0x18, *(unsigned long*)(hp + 0x24));
            if (rec != 0) {
                rec = (LOA_PreloadFileInfo*)fn_80065A20(rec);
            }
            rec->key = x;
            rec->state = 6;
            rec->f08 = self->cur->f08;
            rec->f0C = self->cur->f0C;
            rec->f0D = self->cur->f0D;
            fn_80066EBC(self, rec);
            break;
        }
        case 4: {
            char* hp = fn_80007368(lbl_804A807C);
            LOA_PreloadFileInfo* rec = (LOA_PreloadFileInfo*)fn_800400DC(lbl_804A807C, 0x18, *(unsigned long*)(hp + 0x24));
            if (rec != 0) {
                rec = (LOA_PreloadFileInfo*)fn_80065A20(rec);
            }
            rec->key = x;
            rec->state = 5;
            fn_80066EBC(self, rec);
            break;
        }
        case 3:
            self->b_DeleteQueuedKey(x);
            break;
        }
    }

    if (found != 0) {
        fn_800403C4(lbl_804A807C, self->cur);
        self->cur = 0;
        return;
    }

    i64_ pos;
    pos = fn_8002B628(self->src, self->cur->key);
    long release = 1;
    if (pos.hi != 0xFFFFFFFF) {
        if (self->src->v15(pos, self->buf180, fn_8006558C) != 0) {
            release = 0;
        }
    }
    if (release != 0) {
        fn_800403C4(lbl_804A807C, self->cur);
        self->cur = 0;
    }
}
