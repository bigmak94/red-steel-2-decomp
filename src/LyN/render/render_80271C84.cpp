// Bink texture player (K3D_texpro_bink) at 0x80271C84-0x80272908: object create, pool/IO globals, the
// stream loader (fn_80271E54), the Bink open/close/pause state machine (flags at +0x1d) and the frame/time
// queries. The Bink API calls are the 0x80373xxx-0x80377xxx library functions (see MAIN_DOL_LIBS_MAP.md).
#include "LyN/lyn.h"

// Bink handle (RAD Bink 1, fields the player reads): frame count +0x08, current frame +0x0c, frame rate
// num/den +0x14/+0x18 (set by BinkSetFrameRate), header rate +0x2f0/+0x2f4.
struct BinkHandle_ {
    char pad00[0x08];
    unsigned long f08;
    unsigned long f0c;
    char pad10[0x04];
    unsigned long f14;
    unsigned long f18;
    char pad1c[0x2d4];
    unsigned long f2f0;
    unsigned long f2f4;
};

// Pool-backed vector {data, count, maxSize} at +0/+4/+8 (same layout as render_802166B8.cpp).
template <class T, class U, int N>
struct TOOvector {
    T* data;
    unsigned long count;
    unsigned long maxSize;
    int SetMaxSize(U n);
};

// Texture player object (0x258 bytes). Offsets verified from the asm.
struct TexproBink_ {
    char pad00[0x0c];
    unsigned long f0c;                          // +0x0c  id / first stream word (compared with lbl_8054E140)
    unsigned long f10;                          // +0x10
    char pad14[0x04];
    float f18;                                  // +0x18  frame rate (frames per second)
    unsigned char f1c;                          // +0x1c  flags (bit 0x2: stop path)
    unsigned char f1d;                          // +0x1d  state: 0x1 open, 0x2 playing, 0x4 pending, 0x8 paused
    char pad1e[0x01];
    unsigned char f1f;                          // +0x1f  pause/resume nesting counter
    char pad20[0x18];
    BinkHandle_* f38;                           // +0x38  Bink handle
    unsigned long f3c;                          // +0x3c
    unsigned long f40;                          // +0x40
    unsigned long f44;                          // +0x44  header rate (num)
    unsigned long f48;                          // +0x48  header rate (den)
    unsigned char f4c;                          // +0x4c
    char pad4d[0x24c - 0x4d];
    TOOvector<unsigned long, unsigned long, 0> vec;   // +0x24c frame-index list
};

extern char lbl_804A807C[0x480];                // K3D heap manager
extern char lbl_804C1968[0x18];                 // bss object passed to the virtual call in fn_80271D90
extern TexproBink_* lbl_8054E128;               // Bink object that owns the player state
extern void* lbl_8054E118;                      // pool block (0x16E360)
extern void* lbl_8054E120;                      // object with virtual shutdown (slot 0x54)
extern void* lbl_8054E12C;                      // IO buffer (0x14 bytes)
extern void* lbl_8054E130;                      // pool block (0x80000)
extern void* lbl_8054E144;                      // pool block (0x40000)
extern void* lbl_8054E14C;                      // pointer checked before the virtual call
extern unsigned long lbl_8054E134;              // counter (decremented in fn_80271FD4)
extern unsigned long lbl_8054E140;              // id compared with +0x0c of the player
extern unsigned long lbl_8054E164;              // Bink init counter

extern "C" void* fn_80076B78(unsigned long size);                       // operator new
extern "C" void fn_800403C4(void* heap, void* p);                       // free
extern "C" void* fn_800401B0(void* pool, unsigned long a, unsigned long b, long c);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);   // realloc
extern "C" void* fn_80025028(void* o);                                  // zero IO header, returns o
extern "C" long fn_80025094(void* o, long stride, long cap, long dyn);
extern "C" void fn_80025044(void* o, long n);
extern "C" void fn_80025120(void* o);
extern "C" void fn_80273490();
extern "C" void fn_802702C4(void* self, void* g, long v);
extern "C" void fn_802702D4(void* self);
extern "C" void* fn_80271BA0(void* self);
extern "C" unsigned long fn_8002CCDC(char** s, long kind, long a, long b);
extern "C" unsigned char fn_8002C964(char** s, long kind, long a);
extern "C" void fn_8002C0E4(void* vec, unsigned long n);                // TOOvector: set count
extern "C" int fn_8003C590(char* buf, const char* fmt, ...);            // sprintf
extern "C" void fn_800068C0(const char* fmt, ...);                      // report
extern "C" void fn_802D65B0();
extern "C" void fn_8026F8F0();
extern "C" void* fn_8026F940(TexproBink_* self);
extern "C" void fn_8026FA6C(TexproBink_* self, long mode);
extern "C" long fn_80272018(TexproBink_* self, long mode);
extern "C" void* fn_802726BC(TexproBink_* self);
extern "C" void fn_802722E0(TexproBink_* self, unsigned long n);
extern "C" void fn_80272730(TexproBink_* self);
extern "C" long fn_80272184(TexproBink_* self);
extern "C" long fn_80272398(TexproBink_* self);
extern "C" long fn_802720B0(TexproBink_* self);
extern "C" const char* fn_80373E20();                                   // BinkGetError
extern "C" void fn_80376810(void* bink, unsigned long frame, long flag); // BinkGoto
extern "C" void fn_80376DB0(void* bink, long on);                       // BinkPause
struct BinkRealtime_ {     // BINKREALTIME (0x38 bytes), filled by BinkGetRealtime; FrameNum is the first word
    unsigned long FrameNum, FrameRate, FrameRateDiv, Frames, FramesTime, FramesVideoDecompTime, FramesAudioDecompTime,
        FramesReadTime, FramesIdleReadTime, FramesThreadReadTime, FramesBlitTime, ReadBufferSize, ReadBufferUsed, FramesDataRate;
};
extern "C" void fn_80376F00(void* bink, BinkRealtime_* out, long flag);   // BinkGetRealtime
extern "C" void BinkSetFrameRate(unsigned long num, unsigned long den);
extern "C" float __fabsf(float);

// ---- TOOvector<unsigned long, unsigned long, 0>::SetMaxSize (same body as render_802166B8.cpp) ----
template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != maxSize) {
        if (count > n) count = n;
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * 4);
        if (n != 0 && p == 0) return 0;
        data = p;
        maxSize = n;
    }
    return 1;
}

// ---- object create ---------------------------------------------------------------------------------
extern "C" void* fn_80271C84(long unused, void* g, long v) {
    TexproBink_* p = (TexproBink_*)fn_80076B78(0x258);
    if (p) p = (TexproBink_*)fn_80271BA0(p);
    fn_802702C4(p, g, v);
    if (lbl_8054E130 == 0) lbl_8054E130 = fn_800401B0(lbl_804A807C, 0x80000, 0x20, 2);
    if (lbl_8054E144 == 0) lbl_8054E144 = fn_800401B0(lbl_804A807C, 0x40000, 0x20, 2);
    if (lbl_8054E118 == 0) lbl_8054E118 = fn_800401B0(lbl_804A807C, 0x16E360, 0x20, 2);
    if (lbl_8054E12C == 0) {
        void* b = fn_80076B78(0x14);
        if (b) b = fn_80025028(b);
        lbl_8054E12C = b;
        fn_80025094(b, 0x20, 1, 1);
    }
    return p;
}

// vtable of the global shutdown object: slot 0x54 = vf19 (vptr at +0, first virtual at +8)
struct BinkVirtDummy_ {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19(void* a);
};

// ---- global shutdown -------------------------------------------------------------------------------
extern "C" void fn_80271D90() {
    if (lbl_8054E130) {
        fn_800403C4(lbl_804A807C, lbl_8054E130);
        lbl_8054E130 = 0;
    }
    if (lbl_8054E144) {
        fn_800403C4(lbl_804A807C, lbl_8054E144);
        lbl_8054E144 = 0;
    }
    if (lbl_8054E140) {
        if (lbl_8054E14C) {
            ((BinkVirtDummy_*)lbl_8054E120)->vf19(lbl_804C1968);
            lbl_8054E140 = 0;
        }
    }
    if (lbl_8054E12C) {
        fn_80273490();
        fn_80025120(lbl_8054E12C);
        fn_80025044(lbl_8054E12C, 1);
        lbl_8054E12C = 0;
    }
}

// ---- stream loader: reads the player's frame list, returns the advanced stream cursor --------------
extern "C" char* fn_80271E54(TexproBink_* self, char* s) {
    char* cur = s;
    unsigned long count = fn_8002CCDC(&cur, 2, 0, 0);
    self->f1c = fn_8002C964(&cur, 2, 0);
    self->f4c = fn_8002C964(&cur, 2, 0);
    fn_8002C964(&cur, 2, 0);
    fn_8002C964(&cur, 2, 0);
    if (count == 0) count = 1;
    else count = fn_8002C964(&cur, 2, 0);
    for (unsigned long i = 0; i < count; i++) {
        unsigned long v = fn_8002CCDC(&cur, 2, 0, 0);
        int ok;
        if (self->vec.data == 0 || self->vec.count == self->vec.maxSize) {
            unsigned long c = self->vec.maxSize;
            unsigned long nc = ((c * 3) >> 1) + 4;
            if (nc > c * 2) nc = c * 2;
            if (nc < 4) nc = 4;
            ok = self->vec.SetMaxSize(nc);
        } else {
            ok = 1;
        }
        if (ok) {
            self->vec.data[self->vec.count] = v;
            fn_8002C0E4(&self->vec, self->vec.count + 1);
        }
    }
    if (count != 0) self->f0c = self->vec.data[0];
    else self->f0c = 0;
    return cur;
}

// ---- per-frame counter, then the state reset ----------------------------------------------------------
extern "C" void fn_80271FD4(TexproBink_* self) {
    fn_80272018(self, 0);
    lbl_8054E134 = lbl_8054E134 - 1;
    fn_802702D4(self);
}

// ---- make this player the current one and reset its state (returns 0 if another one is current) -----
extern "C" long fn_80272018(TexproBink_* self, long mode) {
    if (lbl_8054E128 != 0 && lbl_8054E128 != self) return 0;
    fn_802D65B0();
    fn_802D65B0();
    fn_802D65B0();
    fn_802D65B0();
    if (self->f3c != 0 || (self->f1d & 1)) fn_8026FA6C(self, mode);
    self->f10 = 0;
    self->f1d = 0;
    self->f1f = 0;
    lbl_8054E128 = 0;
    return 1;
}

// ---- pause one nesting level ---------------------------------------------------------------------------
extern "C" long fn_802720B0(TexproBink_* self) {
    if (lbl_8054E128 != 0 && lbl_8054E128 != self) return 0;
    unsigned char fl = self->f1d;
    if (fl & 1) {
        long bit = fl & 2;
        self->f1f++;
        if (bit) return 1;
        self->f1d = (unsigned char)(fl | 2);
        fn_80376DB0(self->f38, 1);
        return 1;
    }
    return 0;
}

extern "C" long fn_80272138(TexproBink_* self) {
    if (fn_802720B0(self)) {
        self->f1d = (unsigned char)(self->f1d | 8);
        return 1;
    }
    return 0;
}

// ---- resume one nesting level --------------------------------------------------------------------------
extern "C" long fn_80272184(TexproBink_* self) {
    if (lbl_8054E128 != 0 && self != lbl_8054E128) return 0;
    unsigned char fl = self->f1d;
    if ((fl & 1) && (fl & 2)) {
        if (--self->f1f == 0) {
            self->f1d = (unsigned char)(fl & ~2);
            fn_80376DB0(self->f38, 0);
            self->f40 = 0;
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_80272228(TexproBink_* self) {
    if (fn_80272184(self)) {
        self->f1d = (unsigned char)(self->f1d & ~8);
    }
}

// ---- destructor-like teardown --------------------------------------------------------------------------
extern "C" void fn_8027226C(TexproBink_* self) {
    self->f1d = (unsigned char)(self->f1d & ~4);
    if (self->f4c == 0 && self->f0c == lbl_8054E140) {
        fn_80272018(self, 0);
        fn_80272398(self);
    } else {
        fn_802722E0(self, 1);
    }
}

// ---- seek to frame n (the Bink frame index is 1-based and wraps at the frame count) ----------------------
extern "C" void fn_802722E0(TexproBink_* self, unsigned long n) {
    unsigned char fl = self->f1d;
    if (fl & 1) {
        BinkHandle_* bink = self->f38;
        unsigned long frame = ((n - 1) % bink->f08) + 1;
        if (bink->f0c != frame) {
            fn_80376810(bink, frame, 0);
            if (self->f1d & 2) self->f40 = 0;
        }
    } else {
        BinkHandle_* b2 = self->f38;
        self->f40 = 0;
        if (b2 && (fl & 1)) fn_80376810(b2, n % b2->f08, 0);
    }
}

// ---- resume/stop the current player (returns 1 if it had a Bink handle to act on) ----------------------
extern "C" long fn_80272398(TexproBink_* self) {
    if (lbl_8054E128 != 0 && lbl_8054E128 != self) return 0;
    unsigned char fl = self->f1d;
    if (fl & 1) {
        if (fl & 2) fn_80272184(self);
    } else {
        fn_80272730(self);
    }
    return 1;
}

// ---- make self the current player (stopping the previous one) and run fn_80272398 -----------------------
extern "C" void fn_802723FC(TexproBink_* self) {
    if (lbl_8054E128 != 0 && lbl_8054E128 != self) {
        fn_80272018(lbl_8054E128, 0);
        lbl_8054E128 = self;
    }
    fn_80272398(self);
}

// ---- playing (open, not paused) ----------------------------------------------------------------------------
extern "C" long fn_80272450(TexproBink_* self) {
    long r = 0;
    unsigned char fl = self->f1d;
    if (fl & 1) {
        if (!(fl & 2)) r = 1;
    }
    return r;
}

extern "C" long fn_80272478(TexproBink_* self) {
    long r = 0;
    unsigned char fl = self->f1d;
    if (fl & 1) {
        if (!(fl & 2) || (fl & 8)) r = 1;
    }
    return r;
}

extern "C" long fn_802724AC(TexproBink_* self) {
    return self->f1d & 2;
}

// ---- set the frame rate of the current handle (num/den), reopening it when the rate changed ---------------

extern "C" void fn_802724B8(TexproBink_* self, unsigned long num, unsigned long den) {
    unsigned char saved = self->f1d;
    BinkHandle_* bink = self->f38;
    if (bink == 0) return;
    float q1 = (float)bink->f14 / (float)bink->f18;
    float q2 = (float)num / (float)den;
    float d = q1 - q2;
    if (__fabsf(d) < 0.0001f) return;
    BinkRealtime_ rt;
    fn_80376F00(bink, &rt, 0);
    fn_80272018(self, 1);
    BinkSetFrameRate(num, den);
    void* h = fn_802726BC(self);
    self->f38 = (BinkHandle_*)h;
    if (h == 0) {
        char buf[0x400];
        fn_8003C590(buf, "[Bink]ERR0001: Error : %s [0x%0x]\n", fn_80373E20(), self->f0c);
        fn_800068C0(buf);
        return;
    }
    self->f1d = saved;
    fn_802722E0(self, rt.FrameNum);
}

// ---- set the stream id of the player (switching the current player), and open it when it changed ------------
extern "C" long fn_802725E4(TexproBink_* self, unsigned long n) {
    bool diff = ((n - self->f0c) != 0);
    if (lbl_8054E128 != 0) {
        if ((diff && self->f0c != 0) || lbl_8054E128 != self) fn_80272018(lbl_8054E128, 0);
    }
    lbl_8054E128 = self;
    self->f0c = n;
    if (n != 0 && diff) {
        void* h = fn_802726BC(lbl_8054E128);
        self->f38 = (BinkHandle_*)h;
        if (h == 0) {
            char buf[0x400];
            fn_8003C590(buf, "[Bink]ERR0001: Error : %s [0x%0x]\n", fn_80373E20(), self->f0c);
            fn_800068C0(buf);
            return 0;
        }
    }
    return 1;
}

// ---- stream id of the player ----------------------------------------------------------------------------
extern "C" unsigned long fn_802726B4(TexproBink_* self) {
    return self->f0c;
}

// ---- Bink init on first use, then open the handle for the current id ------------------------------------
extern "C" void* fn_802726BC(TexproBink_* self) {
    lbl_8054E128 = self;
    if (lbl_8054E164 == 0) {
        fn_8026F8F0();
        lbl_8054E164 = lbl_8054E164 + 1;
    }
    if (self->f0c == 0) {
        fn_800068C0("[Bink]ERR0002: No bink video has been referenced for this procedural texture. This happens when the BVO has an invalid key at the first index of his table.\n");
        return 0;
    }
    return fn_8026F940(self);
}

// ---- open the Bink handle and read its frame rate ----------------------------------------------------------
extern "C" void fn_80272730(TexproBink_* self) {
    lbl_8054E128 = self;
    if (self->f0c == 0) return;
    if (self->f3c == 0 && !(self->f1d & 1)) {
        void* h = fn_802726BC(self);
        self->f38 = (BinkHandle_*)h;
        if (h == 0) {
            char buf[0x400];
            fn_8003C590(buf, "[Bink]ERR0001: Error : %s [0x%0x]\n", fn_80373E20(), self->f0c);
            fn_800068C0(buf);
            return;
        }
    }
    BinkHandle_* bink = self->f38;
    if (bink) {
        self->f18 = (float)bink->f2f0 / (float)bink->f2f4;
        self->f44 = bink->f2f4;
        self->f48 = bink->f2f0;
    }
    self->f1d = (unsigned char)(self->f1d & ~2) | 1;
}

// ---- stop: flags reset then the open/close path ----------------------------------------------------------
extern "C" void fn_8027282C(TexproBink_* self) {
    fn_8027226C(self);
    if (self->f1c & 2) fn_802723FC(self);
    else fn_802720B0(self);
}

// ---- frame-rate queries: time of the current frame, frame count / rate, and the last frame ---------------
extern "C" float fn_8027287C(TexproBink_* self) {
    if (self->f38) {
        return (float)self->f38->f08 / self->f18;
    }
    return 0.0f;
}

extern "C" float fn_802728C0(TexproBink_* self) {
    if (self->f38) {
        return (float)(self->f38->f0c - 1) / self->f18;
    }
    return 0.0f;
}

extern "C" float fn_80272908(TexproBink_* self) {
    if (self->f38) {
        return (float)self->f38->f0c / (float)self->f38->f08;
    }
    return 0.0f;
}
