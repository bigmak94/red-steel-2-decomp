// SLib (sound library) mic objects: SLib_mic constructor/destructor, curve cleanup, copy, and SLib_mic_instance
// helpers, engine functions 0x801C70F0-0x801C8288.
// SLib_mic (0x24 bytes from the engine heap): vptr at +0x0C, u32 count at +0x10, array pointer at +0x14
// (stride 0x20 records, each with a 4-field curve block pointer at +0x1C), MTH_tt_Curve* at +0x1C and +0x20.

extern char lbl_804A807C[0x480];                 // engine heap (K3D heap manager)
extern char lbl_8044F688[0x38];                  // vtable of SLib_mic (constructor / destructor)

extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" unsigned long fn_8003101C(void* file, void* src, unsigned long* out, long a, long b, long c);
extern "C" void MTH_CurveDestroyFile__FP12MTH_tt_Curve(void* curve);
extern "C" void fn_801BCF10(char* self, unsigned short type);
extern "C" char* fn_801BCF34(char* self, short flag);
extern "C" void fn_801C7260(char* self);
extern "C" unsigned long fn_801C7418(char* self, unsigned long cursor);
extern "C" char* __ct__8SLib_micFv(char* self);

extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" unsigned long fn_8002CD98(void* cursor, long kind, long flags);
extern "C" float fn_8002CE54(void* cursor, long kind, long flags);
extern "C" unsigned long fn_8002CC1C(void* cursor, long kind, long flags);
extern "C" void fn_8002D720(void* a, void* cursor, unsigned long kind, long b, long c);
extern "C" void fn_8002DD9C(void* a, void* cursor, long b, long c);
extern "C" void fn_800312A4(unsigned long flag, void* slot, void* callback, unsigned long ctx, long zero);
extern "C" void MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref();
extern unsigned long lbl_8054DD80;
extern "C" void* __construct_new_array(void* p, void* ctor, void* dtor, unsigned long size, long count);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);

// SLib_mic virtual view: vptr at +0x0C (three data words in a non-virtual base), slot 0x14 = Destroy.
struct SLib_mic_vbase { long w0, w1, w2; };
struct SLib_mic_v : SLib_mic_vbase {
    virtual void f0(); virtual void f1(); virtual void f2();
    virtual void Destroy();                      // vtable +0x14
    virtual void Copy(void* src);                // vtable +0x18
    virtual void f5(); virtual void f6(); virtual void f7();
    virtual unsigned long Version();             // vtable +0x28
};

extern "C" char* __ct__8SLib_micFv(char* self) {
    fn_801BCF10(self, 6);
    *(void* volatile*)(self + 0x0C) = (void*)lbl_8044F688;
    *(unsigned long*)(self + 0x10) = 0;
    *(unsigned long*)(self + 0x14) = 0;
    *(unsigned long*)(self + 0x1C) = 0;
    *(unsigned long*)(self + 0x20) = 0;
    *(unsigned long*)(self + 0x18) = 0x80;
    return self;
}

extern "C" char* __dt__8SLib_micFv(char* self, short flag) {
    if (self) {
        *(void* volatile*)(self + 0x0C) = (void*)lbl_8044F688;
        ((SLib_mic_v*)self)->Destroy();
        fn_801BCF34(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void Destroy__8SLib_micFv(char* self) {
    ((SLib_mic_v*)self)->Destroy();
}

// (the nested `if (list)` is the original's inlined array delete)
extern "C" void FreeContents__8SLib_micFv(char* self) {
    fn_801C7260(self);
    char* list = *(char**)(self + 0x14);
    if (list) { if (list) fn_800403C4(lbl_804A807C, list - 0x10); }
    *(unsigned long*)(self + 0x14) = 0;
    *(unsigned long*)(self + 0x10) = 0;
    char* curve = *(char**)(self + 0x1C);
    if (curve) MTH_CurveDestroyFile__FP12MTH_tt_Curve(curve);
    *(unsigned long*)(self + 0x1C) = 0;
    curve = *(char**)(self + 0x20);
    if (curve) MTH_CurveDestroyFile__FP12MTH_tt_Curve(curve);
    *(unsigned long*)(self + 0x20) = 0;
}

struct MTH_tt_Curve;
struct SLib_micRec {
    unsigned long a;               // 0x00
    unsigned long b;               // 0x04
    float c;                       // 0x08
    float d;                       // 0x0C
    float e;                       // 0x10
    float f;                       // 0x14
    unsigned long flags;           // 0x18 bit 0: owns blk
    MTH_tt_Curve** blk;            // 0x1C four curve pointers (0x10 bytes)
};
struct SLib_mic_ {
    char pad0[6];
    unsigned short flags6;         // 0x06
    char pad8[8];
    long count;                    // 0x10
    SLib_micRec* list;             // 0x14 (array new: 0x10-byte header before it)
    unsigned long x18;             // 0x18
    MTH_tt_Curve* c1c;             // 0x1C
    MTH_tt_Curve* c20;             // 0x20
};
// Releases the curve blocks of every record of the list at +0x14 (stride 0x20), then the records' own storage.
extern "C" void fn_801C7260(char* self_) {
    SLib_mic_* self = (SLib_mic_*)self_;
    for (long i = 0; i < self->count; i++) {
        if (!self->list[i].blk) continue;
        if (self->list[i].blk[0]) MTH_CurveDestroyFile__FP12MTH_tt_Curve(self->list[i].blk[0]);
        self->list[i].blk[0] = 0;
        if (self->list[i].blk[1]) MTH_CurveDestroyFile__FP12MTH_tt_Curve(self->list[i].blk[1]);
        self->list[i].blk[1] = 0;
        if (self->list[i].blk[2]) MTH_CurveDestroyFile__FP12MTH_tt_Curve(self->list[i].blk[2]);
        self->list[i].blk[2] = 0;
        if (self->list[i].blk[3]) MTH_CurveDestroyFile__FP12MTH_tt_Curve(self->list[i].blk[3]);
        self->list[i].blk[3] = 0;
        fn_800403C4(lbl_804A807C, self->list[i].blk);
        self->list[i].blk = 0;
    }
}

extern "C" long fn_801C7398(char* self, char* src) {
    *(unsigned long*)(self + 0x00) = *(unsigned long*)(src + 0x04);
    unsigned long out;
    unsigned long cursor = fn_8003101C(*(void**)src, src, &out, 0, 0, -1);
    if (cursor == 0) return 0;
    if (out == 0) return 1;
    return fn_801C7418(self, cursor) != 0;
}

// Loader for SLib_mic from a cursor stream: a u32 header (version in the high half, record count in the low half)
// then tagged chunks (0x10000 + k) until the end tag 0x10005. Returns the cursor, or 0 for a too-new version.
extern "C" unsigned long fn_801C7418(char* self, unsigned long cursor) {
    unsigned long sp8 = cursor;
    unsigned long off;
    unsigned long j;
    unsigned long hdr = fn_8002CCDC(&sp8, 2, 0, 0);
    unsigned long ver = hdr & 0xFFFF0000;
    if (ver > 0x10050000) return 0;
    *(unsigned long*)(self + 0x10) = hdr & 0xFFFF;
    if (hdr & 0xFFFF) {
        void* alloc = fn_8001CBD8(lbl_804A807C, ((hdr & 0xFFFF) << 5) + 0x10);
        *(void**)(self + 0x14) = __construct_new_array(alloc, 0, 0, 0x20, hdr & 0xFFFF);
        memset(*(void**)(self + 0x14), 0, (*(unsigned long*)(self + 0x10)) << 5);
    }
    unsigned long tag;
    do {
        tag = fn_8002CCDC(&sp8, 2, 0, 0);
        switch (tag) {
        case 0x10000: {
            off = fn_8002CCDC(&sp8, 2, 0, 0) << 5;
            *(unsigned long*)(*(char**)(self + 0x14) + off) = fn_8002CD98(&sp8, 2, 0);
            if (ver == 0x10010000) {
                fn_8002CD98(&sp8, 2, 0);
                *(unsigned long*)(*(char**)(self + 0x14) + off + 0x04) = fn_8002CD98(&sp8, 2, 0);
                fn_8002CCDC(&sp8, 2, 0, 0);
            } else if (ver < 0x10030000) {
                fn_8002CD98(&sp8, 2, 0);
                *(unsigned long*)(*(char**)(self + 0x14) + off + 0x04) = fn_8002CD98(&sp8, 2, 0);
            } else {
                *(unsigned long*)(*(char**)(self + 0x14) + off + 0x04) = fn_8002CD98(&sp8, 2, 0);
                *(float*)(*(char**)(self + 0x14) + off + 0x08) = fn_8002CE54(&sp8, 2, 0);
                *(float*)(*(char**)(self + 0x14) + off + 0x10) = fn_8002CE54(&sp8, 2, 0);
                *(float*)(*(char**)(self + 0x14) + off + 0x0C) = fn_8002CE54(&sp8, 2, 0);
                *(float*)(*(char**)(self + 0x14) + off + 0x14) = fn_8002CE54(&sp8, 2, 0);
                if (ver >= 0x10040000) {
                    *(unsigned long*)(*(char**)(self + 0x14) + off + 0x18) = fn_8002CCDC(&sp8, 2, 0, 0);
                    if (*(unsigned long*)(*(char**)(self + 0x14) + off + 0x18) & 1) {
                        *(void**)(*(char**)(self + 0x14) + off + 0x1C) = fn_8001CBD8(lbl_804A807C, 0x10);
                        memset(*(void**)(*(char**)(self + 0x14) + off + 0x1C), 0, 0x10);
                        unsigned long f;
                        if ((f = fn_8002CCDC(&sp8, 2, 0, 0)) != 0)
                            fn_800312A4(f, *(char**)(*(char**)(self + 0x14) + off + 0x1C), (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
                        if ((f = fn_8002CCDC(&sp8, 2, 0, 0)) != 0)
                            fn_800312A4(f, *(char**)(*(char**)(self + 0x14) + off + 0x1C) + 4, (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
                        if ((f = fn_8002CCDC(&sp8, 2, 0, 0)) != 0)
                            fn_800312A4(f, *(char**)(*(char**)(self + 0x14) + off + 0x1C) + 8, (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
                        if ((f = fn_8002CCDC(&sp8, 2, 0, 0)) != 0)
                            fn_800312A4(f, *(char**)(*(char**)(self + 0x14) + off + 0x1C) + 0xC, (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
                    }
                }
            }
        } break;
        case 0x10002: {
            unsigned long f = fn_8002CCDC(&sp8, 2, 0, 0);
            if (f != 0) fn_800312A4(f, self + 0x1C, (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        } break;
        case 0x10003: {
            unsigned long f = fn_8002CCDC(&sp8, 2, 0, 0);
            if (f != 0) fn_800312A4(f, self + 0x20, (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
        } break;
        case 0x10004: {
            *(unsigned long*)(self + 0x18) = fn_8002CCDC(&sp8, 2, 0, 0);
        } break;
        case 0x10006: {
            unsigned long n = fn_8002CCDC(&sp8, 2, 0, 0);
            unsigned long kind = fn_8002CCDC(&sp8, 2, 0, 0);
            for (j = 0; j < n; j++) fn_8002D720(0, &sp8, kind, 1, 0);
        } break;
        case 0x10007: {
            unsigned long n = fn_8002CCDC(&sp8, 2, 0, 0);
            for (j = 0; j < n; j++) fn_8002DD9C(0, &sp8, 1, 0);
        } break;
        case 0x10008: {
            unsigned long m = fn_8002CC1C(&sp8, 2, 0);
            *(unsigned short*)(self + 0x06) = (unsigned short)((unsigned short)(*(unsigned short*)(self + 0x06) & ~0x19C) | (m & 0x19C));
        } break;
        }
    } while (tag != 0x10005);
    if (ver < 0x10050000) {
        *(unsigned short*)(self + 0x06) = (unsigned short)(*(unsigned short*)(self + 0x06) | 8);
        *(unsigned short*)(self + 0x06) = (unsigned short)(*(unsigned short*)(self + 0x06) | 0x10);
    }
    if (ver < ((SLib_mic_v*)self)->Version())
        *(unsigned short*)(self + 0x06) = (unsigned short)(*(unsigned short*)(self + 0x06) | 0x40);
    return sp8;
}

extern "C" unsigned long fn_801C7974() {
    return 0x10050000;
}


// Copy of src into self: the records (stride 0x20, flag bit 0 at +0x18 owns a 0x10-byte block at +0x1C whose four
// curve pointers are shared with AddRef) and the two curves; the old contents are released first.
// src is a pointer to CONST: CodeWarrior then lets loads through it move above stores through self and keeps
// src->list in a register across the record stores (with a non-const src every field is reloaded, 79%).
extern "C" void fn_801C797C(SLib_mic_* self, const SLib_mic_* src) {
    fn_801C7260((char*)self);
    if (self->list) fn_800403C4(lbl_804A807C, (char*)self->list - 0x10);
    long count = src->count;
    self->list = 0;
    self->count = count;
    if (count) {
        self->list = (SLib_micRec*)__construct_new_array(fn_8001CBD8(lbl_804A807C, count * 0x20 + 0x10), 0, 0, 0x20, count);
        memset(self->list, 0, self->count * 0x20);
        for (long i = 0; i < self->count; i++) {
            self->list[i].a = src->list[i].a;
            self->list[i].b = src->list[i].b;
            self->list[i].c = src->list[i].c;
            self->list[i].e = src->list[i].e;
            self->list[i].d = src->list[i].d;
            self->list[i].f = src->list[i].f;
            self->list[i].flags = src->list[i].flags;
            if (src->list[i].flags & 1) {
                self->list[i].blk = (MTH_tt_Curve**)fn_8001CBD8(lbl_804A807C, 0x10);
                memset(self->list[i].blk, 0, 0x10);
                if (src->list[i].blk[0]) {
                    LOA_AddRefToAddress__FPvl(src->list[i].blk[0], 1);
                    self->list[i].blk[0] = src->list[i].blk[0];
                }
                if (src->list[i].blk[1]) {
                    LOA_AddRefToAddress__FPvl(src->list[i].blk[1], 1);
                    self->list[i].blk[1] = src->list[i].blk[1];
                }
                if (src->list[i].blk[2]) {
                    LOA_AddRefToAddress__FPvl(src->list[i].blk[2], 1);
                    self->list[i].blk[2] = src->list[i].blk[2];
                }
                if (src->list[i].blk[3]) {
                    LOA_AddRefToAddress__FPvl(src->list[i].blk[3], 1);
                    self->list[i].blk[3] = src->list[i].blk[3];
                }
            }
        }
    }
    if (self->c1c) MTH_CurveDestroyFile__FP12MTH_tt_Curve(self->c1c);
    self->c1c = 0;
    if (self->c20) MTH_CurveDestroyFile__FP12MTH_tt_Curve(self->c20);
    self->c20 = 0;
    if (src->c1c) {
        LOA_AddRefToAddress__FPvl(src->c1c, 1);
        self->c1c = src->c1c;
    }
    if (src->c20) {
        LOA_AddRefToAddress__FPvl(src->c20, 1);
        self->c20 = src->c20;
    }
    self->x18 = src->x18;
    self->flags6 = src->flags6;
}

// Copies into a freshly allocated SLib_mic (0x24 bytes); the copy is passed to the object's virtual slot 0x18.
extern "C" char* fn_801C7C6C(char* src) {
    char* obj = (char*)fn_8001CBD8(lbl_804A807C, 0x24);
    if (obj) obj = __ct__8SLib_micFv(obj);
    ((SLib_mic_v*)obj)->Copy(src);
    return obj;
}

extern "C" void Play__13SLib_instanceFUl(void* self, unsigned long n);
extern "C" void Stop__13SLib_instanceFv(void* self);
extern "C" void fn_801C4968(char* self);
extern "C" void fn_801C4B94(char* self, long flag);
extern "C" void fn_801C6FE8(char* self, long state);
extern "C" unsigned long fn_801D3548(void* p, long n);
extern char lbl_8044F6C0[0x90];                  // vtable of SLib_mic_instance

// Total RAM of the mic: 0x24 + 0x20 per record (+0x10 when the record has a curve) + the two curve blocks.
extern "C" unsigned long u_GetRAMSize__8SLib_micCFUl(char* self, unsigned long withCurves) {
    long count = *(long*)(self + 0x10);
    unsigned long size = 0x24 + count * 0x20;
    for (long i = 0; i < count; i++) {
        if (*(void**)(*(char**)(self + 0x14) + i * 0x20 + 0x1C) != 0) size += 0x10;
    }
    if (withCurves) {
        if (*(char**)(self + 0x1C)) size += fn_801D3548(*(char**)(self + 0x1C), 1);
        if (*(char**)(self + 0x20)) size += fn_801D3548(*(char**)(self + 0x20), 1);
    }
    return size;
}

extern "C" char* __ct__17SLib_mic_instanceFv(char* self) {
    fn_801C4968(self);
    *(void* volatile*)self = (void*)lbl_8044F6C0;
    *(float*)(self + 0x234) = 0.0f;
    *(float*)(self + 0x238) = 0.0f;
    *(long*)(self + 0x230) = 0;
    return self;
}

extern "C" char* __dt__17SLib_mic_instanceFv(char* self, short flag) {
    if (self) {
        fn_801C4B94(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Clamps the sample value of the mic's type-6 object (+0x18, read as a short) to 0..256 into +0x198 with two
// branchless sign-mask steps; -1 into +0x19A, state +0x230 = 0. Returns 1.
extern "C" long fn_801C7E20(char* self) {
    char* m = *(char**)(self + 0x0C);
    char* p = (*(unsigned short*)(m + 0x04) == 6) ? m : 0;
    short v = *(long*)(p + 0x18);
    *(short*)(self + 0x19A) = -1;
    unsigned short m1 = (unsigned short)(v >> 16);
    short c = v & ~m1;
    short d = 0x100 - c;
    unsigned short m2 = (unsigned short)(d >> 16);
    *(short*)(self + 0x198) = (short)((m2 & 0x100) | (c & ~m2));
    *(long*)(self + 0x230) = 0;
    return 1;
}

extern "C" void Play__17SLib_mic_instanceFUl(char* self, unsigned long n) {
    Play__13SLib_instanceFUl(self, n);
    *(long*)(self + 0x230) = 1;
}

// The state word is read twice (volatile keeps both loads, like the original).
extern "C" void Stop__17SLib_mic_instanceFv(char* self) {
    if (*(volatile long*)(self + 0x14) == 3) return;
    if (*(volatile long*)(self + 0x14) == 2) return;
    char* m = *(char**)(self + 0x0C);
    char* p = (*(unsigned short*)(m + 0x04) == 6) ? m : 0;
    if (*(void**)(p + 0x20)) {
        *(long*)(self + 0x230) = 3;
        fn_801C6FE8(self, 3);
    } else {
        Stop__13SLib_instanceFv(self);
        *(long*)(self + 0x230) = 0;
    }
    *(float*)(self + 0x234) = 0.0f;
}

// SLib_mic_instance virtual view: vptr at +0, slot 0x5C = IsRunning-like query, slot 0x60 = IsPlaying.
struct SLib_mic_inst_v {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14();
    virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20();
    virtual long VSlot5C();                      // vtable +0x5C
    virtual long VSlot60();                      // vtable +0x60
};
extern "C" long u_PrivIsPlaying__17SLib_mic_instanceFv(char* self) {
    return ((SLib_mic_inst_v*)self)->VSlot60();
}

extern "C" long u_PrivIsRunning__17SLib_mic_instanceCFv(char* self) {
    long st = *(long*)(self + 0x230);
    if (st == 1) return 1;
    if (st == 2) return 1;
    return st == 3;
}

extern "C" float MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(void* curve, float t);
extern "C" float fGetfVolFromiVol__4SLibFl(long iv);
extern "C" long iGetiVolFromfVol__4SLibFf(float v);
extern "C" void RqState__13SLib_instanceFQ213SLib_instance16te_InstanceState(char* self, long state);
extern "C" void fn_801C50C4(char* self, char* slib);
#ifdef RS2_NATIVE
extern "C" void fn_801CAD44(void* routing, char* rec, unsigned long flags, float vol);
#else   // same registers on PowerPC; this order gives the original load order
extern "C" void fn_801CAD44(void* routing, char* rec, float vol, unsigned long flags);
#endif

// Per-frame update of a mic instance: fade state machine (0 fade-in, 1 hold, 2 fade-out, 3 release) driven by
// the mic's curves, then the volume is pushed to every record of the mic through the routing object.
extern "C" void UpdateCurrData__17SLib_mic_instanceFPC4SLib(char* self, char* slib) {
    long off;
    char* sm = *(char**)(self + 0x0C);
    long i;
    sm = (*(unsigned short*)(sm + 0x04) == 6) ? sm : 0;
    fn_801C50C4(self, slib);
    long st = *(long*)(self + 0x230);
    switch (st) {
    case 0: {
        *(float*)(self + 0x234) = 0.0f;
        if (*(void**)(sm + 0x1C)) {
            { float f_ = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(*(char**)(sm + 0x1C), 0.0f); long iv_ = (long)(100.0f * f_ + 0.5f); *(float*)(self + 0x238) = fGetfVolFromiVol__4SLibFl(iv_); }
        } else {
            *(float*)(self + 0x238) = 1.0f;
        }
    } break;
    case 1: {
        if (*(void**)(sm + 0x1C)) {
            *(float*)(self + 0x234) = *(float*)(self + 0x234) + *(float*)(slib + 0x9D0);
            if (*(float*)(self + 0x234) >= *(float*)(*(char**)(sm + 0x1C) + 0x04)) {
                *(float*)(self + 0x234) = *(float*)(*(char**)(sm + 0x1C) + 0x04);
                *(long*)(self + 0x230) = 2;
            }
            { float f_ = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(*(char**)(sm + 0x1C), *(float*)(self + 0x234)); long iv_ = (long)(100.0f * f_ + 0.5f); *(float*)(self + 0x238) = fGetfVolFromiVol__4SLibFl(iv_); }
        } else {
            *(long*)(self + 0x230) = 2;
            *(float*)(self + 0x238) = 1.0f;
        }
    } break;
    case 2: {
        *(float*)(self + 0x234) = 0.0f;
        if (*(void**)(sm + 0x20)) {
            { float f_ = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(*(char**)(sm + 0x20), 0.0f); long iv_ = (long)(100.0f * f_ + 0.5f); *(float*)(self + 0x238) = fGetfVolFromiVol__4SLibFl(iv_); }
        } else {
            *(float*)(self + 0x238) = 1.0f;
        }
    } break;
    case 3: {
        if (*(void**)(sm + 0x20)) {
            RqState__13SLib_instanceFQ213SLib_instance16te_InstanceState(self, 3);
            *(float*)(self + 0x234) = *(float*)(self + 0x234) + *(float*)(slib + 0x9D0);
            if (*(float*)(self + 0x234) >= *(float*)(*(char**)(sm + 0x20) + 0x04)) {
                *(float*)(self + 0x234) = *(float*)(*(char**)(sm + 0x20) + 0x04);
                Stop__13SLib_instanceFv(self);
                *(float*)(self + 0x234) = 0.0f;
                *(long*)(self + 0x230) = 0;
            }
            { float f_ = MTH_f32_CurveInterpolate__FPC12MTH_tt_Curvef(*(char**)(sm + 0x20), *(float*)(self + 0x234)); long iv_ = (long)(100.0f * f_ + 0.5f); *(float*)(self + 0x238) = fGetfVolFromiVol__4SLibFl(iv_); }
        } else {
            RqState__13SLib_instanceFQ213SLib_instance16te_InstanceState(self, 2);
            *(float*)(self + 0x238) = 0.0f;
        }
    } break;
    }
    *(long*)(self + 0x78) = iGetiVolFromfVol__4SLibFf(*(float*)(self + 0x238));
    long ret;
    if (*(void**)(self + 0x1C)) {
        ret = 4;
    } else if (*(float*)(self + 0x194)) {
        ret = 1;
    } else if (*(unsigned long*)(self + 0x18) == 1) {
        ret = 1;
    } else {
        ret = ((SLib_mic_inst_v*)self)->VSlot5C();
    }
    if (ret) {
        for (i = 0, off = 0; i < *(long*)(sm + 0x10); i++, off += 0x20) {
#ifdef RS2_NATIVE
            fn_801CAD44(*(void**)(slib + 0xA3C), *(char**)(sm + 0x14) + off, *(unsigned long*)(sm + 0x18), *(float*)(self + 0x238));
#else
            fn_801CAD44(*(void**)(slib + 0xA3C), *(char**)(sm + 0x14) + off, *(float*)(self + 0x238), *(unsigned long*)(sm + 0x18));
#endif
        }
    }
}

extern "C" void* fn_801C8264() { return 0; }
extern "C" unsigned long fn_801C826C(unsigned long n) { return 0; }
extern "C" void fn_801C8274(float t) { }
extern "C" float fn_801C8278() { return -1.0f; }
extern "C" void fn_801C8280(void* ref) { }
extern "C" void fn_801C8284(void* ref) { }
