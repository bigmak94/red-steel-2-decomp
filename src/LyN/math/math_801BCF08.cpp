// SLib (sound library) micro / hole-instance helpers, engine functions 0x801BCF08-0x801BD654.
// Records: SLib_mic-like objects (vptr at +0x0C, u16 type at +0x04, u16 flags at +0x06, owned object at +0x08),
// SLib_hole_instance (vptr at +0x00, float remaining time at +0x230, state at +0x234: 1 = playing).

extern char lbl_804A807C[0x480];                 // engine heap (K3D heap manager)
extern char __vt__8SLib_mic[0x38];               // vtable of SLib_mic
extern char lbl_8044F218[0x90];                  // vtable of SLib_hole_instance
extern char* lbl_8054E004;                       // global SLib object pointer (+0xA68 = SLib_prefetch*)

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long flags);
extern "C" char* fn_802CC540(long idx);
extern "C" void* fn_801D0FE0(void* p);
extern "C" long fn_801D11C0(void* p, unsigned long a, unsigned long b, unsigned short c);
extern "C" void fn_801D1050(void* p, long n);
extern "C" void* fn_801D1130(void* p, long n);
extern "C" unsigned long fn_801D2300(void* p, void* buf, unsigned long a5, unsigned long a6, long a7, unsigned long a8);
extern "C" char* fn_801D2068(void* p, long n);
extern "C" void fn_801C4968(void* self);
extern "C" void fn_801C4B94(void* self, long flag);
extern "C" void fn_801C50C4(void* self, const void* snd);
extern "C" unsigned long fn_8002CCDC(void* pp, long a, long b, long c);
extern "C" unsigned long fn_8002BE14();
extern "C" void fn_8002C82C(unsigned long v);
extern "C" long BIG_b_IsBinaryData__Fv();
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" long b_LoadStaticPrefetch__13SLib_prefetchFPC9SLib_file(void* self, void* file);
extern "C" void Play__13SLib_instanceFUl(void* self, unsigned long n);
extern "C" void Stop__13SLib_instanceFv(void* self);

// SLib_mic-like record: u32 at +0x00, u16 type +0x04, u16 flags +0x06, owned object +0x08, vptr +0x0C.
struct SLib_mic_ {
    unsigned long v00; unsigned short type; unsigned short flags; void* obj;
    virtual void v0(); virtual void v1();
    virtual void Release();                       // slot 0x10
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* Load();                         // slot 0x30
};
// SLib_hole_instance: vptr at +0x00.
struct SLib_hole_instance_ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual long IsPlaying();                     // slot 0x60
};

extern "C" void* fn_801BCF08(void* a, void* b) { return b; }

extern "C" void fn_801BCF10(char* self, unsigned short type) {
    *(void**)(self + 0x0C) = (void*)__vt__8SLib_mic;
    *(unsigned long*)(self + 0x00) = 0;
    *(unsigned short*)(self + 0x04) = type;
    *(unsigned short*)(self + 0x06) = 0;
    *(unsigned long*)(self + 0x08) = 0;
}

extern "C" char* fn_801BCF34(char* self, short flag) {
    if (self) {
        *(void* volatile*)(self + 0x0C) = (void*)__vt__8SLib_mic;
        ((SLib_mic_*)self)->Release();
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" void fn_801BCFA4(char* self) {
    switch (*(unsigned short*)(self + 0x04)) {
    case 2:
        if (*(char**)(self + 0x08)) {
            fn_801D1050(*(char**)(self + 0x08), 1);
            *(void**)(self + 0x08) = 0;
        }
        break;
    case 1:
        if (*(char**)(self + 0x08)) {
            fn_801D1050(*(char**)(self + 0x08), 1);
            *(void**)(self + 0x08) = 0;
        }
        break;
    }
    *(unsigned short*)(self + 0x06) = *(unsigned short*)(self + 0x06) & ~2;
}

// Sound-data stream object at SLib data +0x3C.
struct SLib_snd_ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7();
    virtual void SetMode(long mode, long arg);    // slot 0x28
};

extern "C" long fn_801BD030(char* self, char* arg1) {
    unsigned short t = *(unsigned short*)(self + 0x04);
    *(unsigned long*)(self + 0x00) = *(unsigned long*)(arg1 + 0x04);
    switch (t) {
    case 1:
    case 2: {
        char* hdl = fn_802CC540(0);
        char* heap = lbl_804A807C;
        unsigned long idx;
        if (hdl) idx = *(unsigned long*)(hdl + (*(unsigned long*)(heap + 0x388) << 2));
        else idx = 0;
        unsigned long flags = *(unsigned long*)(heap + idx * 0x2C + 0x3C);
        char* obj = (char*)fn_800400DC(lbl_804A807C, 0x70, flags);
        if (obj) obj = (char*)fn_801D0FE0(obj);
        *(void**)(self + 0x08) = obj;
        if (fn_801D11C0(obj, *(unsigned long*)arg1, *(unsigned long*)(arg1 + 0x04),
                        *(unsigned short*)(self + 0x04))) {
            if (*(unsigned short*)(self + 0x04) == 2) {
                SLib_snd_* q = *(SLib_snd_**)(*(char**)(self + 0x08) + 0x3C);
                if (q) q->SetMode(1, 0);
            } else {
                SLib_snd_* q = *(SLib_snd_**)(*(char**)(self + 0x08) + 0x3C);
                if (q) q->SetMode(8, 0);
            }
            return 1;
        }
        fn_801D1050(*(char**)(self + 0x08), 1);
        *(void**)(self + 0x08) = 0;
        return 0;
    }
    case 4:
        return 1;
    default:
        return 0;
    }
}

extern "C" void* fn_801BD17C(void* self) {
    LOA_AddRefToAddress__FPvl(self, 1);
    return self;
}

extern "C" void* fn_801BD1B0(char* self) {
    if ((unsigned long)(*(unsigned short*)(self + 0x04) - 1) <= 1) return *(void**)(self + 0x08);
    return 0;
}

extern "C" unsigned long fn_801BD1D0(char* self) {
    unsigned long r = 0x10;
    if ((unsigned long)(*(unsigned short*)(self + 0x04) - 1) <= 1) {
        if (*(void**)(self + 0x08)) {
            r = (unsigned long)fn_801D1130(*(void**)(self + 0x08), 1) + 0x10;
        }
    }
    return r;
}

extern "C" void fn_801BD21C() {}

extern "C" void fn_801BD220() {}

extern "C" long fn_801BD224() { return 0; }

struct SLib_stream_ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void Read(void* dst, void* src, unsigned long n, unsigned short i);     // slot 0x20
    virtual void Copy(void* dst, unsigned long size, void* src);                    // slot 0x24
};
struct SLib_data_ { char pad[0x3C]; SLib_stream_* stream; char pad40[2]; unsigned short stride; char pad44[0x1C]; unsigned long flags; };

#define SLIB_DATA(self) (*(SLib_data_**)((self) + 0x08))
extern "C" long fn_801BD22C(char* self, char* a, unsigned long b, unsigned long c, long flag, unsigned long r8) {
    if (*(unsigned short*)(self + 0x04) == 2) return fn_801D2300(SLIB_DATA(self), a, b, c, flag, r8);
    if (flag != 0) {
        if (SLIB_DATA(self)->flags & 2) {
            unsigned short stride = SLIB_DATA(self)->stride;
            char* src = fn_801D2068(SLIB_DATA(self), 0) + b * stride;
            memcpy(a, src, c * stride);
        } else {
            char* src = fn_801D2068(SLIB_DATA(self), 0) + b;
            SLIB_DATA(self)->stream->Copy(a, c * SLIB_DATA(self)->stride, src);
        }
    } else {
        if (SLIB_DATA(self)->flags & 2) {
            char* src = fn_801D2068(SLIB_DATA(self), 0) + b * SLIB_DATA(self)->stride;
            for (unsigned short i = 0; i < SLIB_DATA(self)->stride; i++) {
                SLIB_DATA(self)->stream->Read(a + c * i, src, c, i);
            }
        } else {
            char* src = fn_801D2068(SLIB_DATA(self), 0) + b;
            memcpy(a, src, c * SLIB_DATA(self)->stride);
        }
    }
    return c;
}

extern "C" void* fn_801BD388(char* self) {
    void* r;
    if (BIG_b_IsBinaryData__Fv()) {
        unsigned long timer;
        unsigned long* tp;
        tp = &timer;
        timer = fn_8002CCDC(&tp, 2, 0, 0);
        unsigned long t1 = fn_8002BE14();
        r = ((SLib_mic_*)self)->Load();
        unsigned long t2 = fn_8002BE14();
        timer = timer - (t2 - t1);
        fn_8002C82C(timer);
    } else {
        r = ((SLib_mic_*)self)->Load();
    }
    return r;
}

extern "C" long fn_801BD434(char* self) {
    unsigned short f6 = *(unsigned short*)(self + 0x06);
    if (f6 & 2) return 0;
    if (*(void**)(self + 0x08) && *(unsigned short*)(self + 0x04) == 2) {
        *(unsigned short*)(self + 0x06) = f6 | 2;
        return b_LoadStaticPrefetch__13SLib_prefetchFPC9SLib_file(*(char**)((char*)lbl_8054E004 + 0xA68), self);
    }
    return 0;
}

extern "C" long fn_801BD484() { return 0; }

extern "C" void fn_801BD48C(char* self) {
    *(unsigned short*)(self + 0x06) |= 1;
}

extern "C" char* fn_801BD49C(char* self, float f) {
    fn_801C4968(self);
    *(void**)(self + 0x00) = (void*)lbl_8044F218;
    *(float*)(self + 0x230) = f;
    *(long*)(self + 0x234) = 0;
    return self;
}

extern "C" char* __dt__18SLib_hole_instanceFv(char* self, short flag) {
    if (self) {
        fn_801C4B94(self, 0);
        if (flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

extern "C" long b_PrivCreate__18SLib_hole_instanceFP4SLibPC9SLib_file(char* self, char* slib, char* file) {
    *(float*)(self + 0x230) = *(float*)(file + 0x10);
    return 1;
}

extern "C" void Play__18SLib_hole_instanceFUl(char* self, unsigned long n) {
    Play__13SLib_instanceFUl(self, n);
    *(long*)(self + 0x234) = 1;
}

extern "C" void Stop__18SLib_hole_instanceFv(char* self) {
    Stop__13SLib_instanceFv(self);
    *(long*)(self + 0x234) = 0;
}

extern "C" long u_PrivIsPlaying__18SLib_hole_instanceFv(char* self) {
    return ((SLib_hole_instance_*)self)->IsPlaying();
}

extern "C" long u_PrivIsRunning__18SLib_hole_instanceCFv(char* self) {
    return *(long*)(self + 0x234) != 0;
}

extern "C" void UpdateCurrData__18SLib_hole_instanceFPC4SLib(char* self, char* slib) {
    fn_801C50C4(self, slib);
    if (*(long*)(self + 0x234) != 0) {
        float rem = *(float*)(self + 0x230) - *(float*)(slib + 0x9D0);
        *(float*)(self + 0x230) = rem;
        if (rem <= 0.0f) {
            *(float*)(self + 0x230) = 0.0f;
            *(long*)(self + 0x234) = 0;
        }
    }
}

extern "C" void* fn_801BD654() { return 0; }
