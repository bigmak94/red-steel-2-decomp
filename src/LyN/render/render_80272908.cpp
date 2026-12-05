// Bink texture player (K3D_texpro_bink), part 2: 0x80272908-0x80273748. Frame ratio, the sound/stream
// ring buffer (0x240 read offset, 0x244 wrap counter, 0x248 last write size), the Bink wait/start state
// machine (fn_80272B90, fn_80272E18), the per-frame UV/tile update (fn_802730BC), the table of stream
// records (lbl_8054E12C: base, stride, count at +0xC) and the record lookup/release helpers.
#include "LyN/lyn.h"

// Bink handle words used by the player: frame count +0x08, current frame +0x0C, +0x10 = frame counter.
struct BinkH_ {
    char pad00[0x08];
    unsigned long f08;
    unsigned long f0c;
    unsigned long f10;
};

// Texture player object. Offsets verified from the asm (see render_80271C84.cpp for the create side).
struct TexproBink_ {
    char pad00[0x08];
    unsigned long f08;                          // +0x08
    unsigned long f0c;                          // +0x0c  id / first stream word (compared with lbl_8054E140)
    unsigned long f10;                          // +0x10  frame counter (set to the seek value)
    unsigned long f14;                          // +0x14  returned by fn_802733DC
    float f18;                                  // +0x18  frame rate
    unsigned char f1c;                          // +0x1c  flags: 0x1 abort, 0x4 looping, 0x8 pause request
    unsigned char f1d;                          // +0x1d  state: 0x1 open, 0x2 playing, 0x4 pending, 0x8 paused
    char pad1e[0x01];
    unsigned char f1f;                          // +0x1f
    char pad20[0x18];
    BinkH_* f38;                                // +0x38  Bink handle
    unsigned long f3c;                          // +0x3c
    unsigned long f40;                          // +0x40  "not looping" flag while playing
    unsigned long f44;                          // +0x44  header rate (num)
    unsigned long f48;                          // +0x48  header rate (den)
    unsigned char f4c;                          // +0x4c
    char pad4d[0x240 - 0x4d];
    unsigned long f240;                         // +0x240 read offset in the 0x80000-byte ring
    unsigned long f244;                         // +0x244 ring wrap (0 or 1, in 0x40000 steps)
    unsigned long f248;                         // +0x248 last size handed out
};

// Record table (lbl_8054E12C, the 0x14-byte IO buffer): base, stride, count at +0xC.
struct TexproRec_ {
    unsigned long key;                          // +0x00
    char data[0x18];                            // +0x04 (cleared / reset with the object's virtual slot 0x54)
    unsigned long refs;                         // +0x1C
};
struct TexproTab_ {
    char* base;
    unsigned long stride;
    unsigned long f08;
    unsigned long count;
    unsigned long f10;
};

struct K3D_S {
    void UnlockDisplay();
    void LockDisplay();
};

extern void* lbl_8054E120;                      // object with virtual slots 0x54 / 0x64 / 0x68
extern void* lbl_8054E130;                      // pool block (0x80000)
extern void* lbl_8054E138;                      // player that owns the stream (compared with lbl_8054E128)
extern void* lbl_8054E144;                      // pool block (0x40000)
extern void* lbl_8054E154;
extern void* lbl_8054E15C;                      // pending callback (called with lbl_8054E160)
extern void* lbl_8054E160;
extern TexproBink_* lbl_8054E128;               // Bink object that owns the player state
extern TexproTab_* lbl_8054E12C;                // record table
extern unsigned long lbl_8054E140;              // id compared with +0x0c of the player
extern unsigned long lbl_8054E148;
extern unsigned long lbl_8054E14C;
extern unsigned long lbl_8054E150;
extern unsigned long lbl_8054D23C;
extern long lbl_8054D238;                       // -1 when no request is pending
extern void* lbl_8054E178;                      // K3D state object (K3D_S)
extern float lbl_8054D0D4;
extern float lbl_8054DBB8;                      // frame delta time
extern char lbl_804C1968[0x18];                 // bss object passed to the virtual calls
extern char lbl_80470B50[];

extern "C" void fn_80272138(TexproBink_* self);
extern "C" long fn_80272184(TexproBink_* self);
extern "C" void fn_802720B0(TexproBink_* self);
extern "C" void fn_80272018(TexproBink_* self, long mode);
extern "C" void fn_8027226C(TexproBink_* self);
extern "C" void fn_802724B8(TexproBink_* self, unsigned long num, unsigned long den);
extern "C" long fn_80272450(void* o);
extern "C" long fn_80272478(TexproBink_* self);
// NONMATCHING: 98% u0 lands in f4 instead of f7 and case-0 temporaries rotated (logic verified block by block)
extern "C" void fn_802730BC(void* self, unsigned char mode, float* a, float* b);
extern "C" void fn_80272B90(unsigned long ms, long doWork);
extern "C" void fn_80272CA0(TexproBink_* self, unsigned long n, unsigned long flag, const char* fmt, unsigned long x);
extern "C" void fn_80272D0C(void* o, unsigned long id);
extern "C" void fn_8027295C(TexproBink_* self);
extern "C" void* fn_8027368C(long a, unsigned long b, unsigned long c, unsigned long d);
// NONMATCHING: 99% register allocation (record pointer in r6 instead of r5)
extern "C" void fn_80273530(unsigned long key);
extern "C" long fn_80273430(void** out, unsigned long key);
// NONMATCHING: 99% register allocation
extern "C" void fn_80273490();
extern "C" void fn_80273528(void* a, unsigned long key);
extern "C" void fn_80273738();
extern "C" long fn_8026FCB8();
extern "C" long fn_8026FCC8(unsigned long key, unsigned long zero);
extern "C" void fn_8026FAF8(TexproBink_* self);
extern "C" void fn_8026F414(void* a, unsigned long b, unsigned long c);
extern "C" void fn_8026F420(TexproBink_* self, unsigned long a, unsigned long b);
extern "C" long fn_80376BF0(BinkH_* h);
extern "C" void fn_803764A0(BinkH_* h);
extern "C" void fn_803764B0(BinkH_* h);
extern "C" long fn_800224C8();
extern "C" void fn_80021618();
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, long c, unsigned long n);
extern "C" void fn_80025170(void* o);
extern "C" void fn_80025548(void* o, unsigned long idx);
extern "C" void OSSleepTicks(unsigned long long ticks);
void STD_InvertU32BufferEndns(unsigned long* p, unsigned long n);

// Virtual calls through the object at lbl_8054E120 (vtable slot = byte offset of the function pointer).
typedef void (*TexproVCall1_)(void* self, void* a);

// The stream IO object at lbl_8054E120 (only the slots used here; slot = 8 + 4 * index).
struct TexproIO_ {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual long Preload(void* req, void* buf, unsigned long z, void* user, void* cb, unsigned long id,
                         unsigned long z2);   // +0x64
};

// ---- frame ratio ------------------------------------------------------------------------------------
extern "C" float fn_80272908(TexproBink_* self) {
    if (self->f38) return (float)self->f38->f0c / (float)self->f38->f08;
    return 0.0f;
}

// ---- stream ring pump -------------------------------------------------------------------------------
extern "C" void fn_8027295C(TexproBink_* self) {
    if (lbl_8054D238 != -1 || lbl_8054E148 != 0) return;
    if (lbl_8054E140 != 0 && lbl_8054E150 != 0) {
        if (((TexproIO_*)lbl_8054E120)->Preload(lbl_804C1968, lbl_8054E144, 0, lbl_8054E154,
                                                (void*)fn_80272D0C, lbl_8054E140, 0) == 0) {
            fn_8006D598("[Bink]WAR0010: Couldn' preload from file %0x\n", lbl_8054E140);
            lbl_8054E148 = 0;
            lbl_8054E154 = 0;
        } else {
            lbl_8054E148 = 1;
            lbl_8054E150 = 0;
            return;
        }
    }
    if (lbl_8054E138 != self) return;
    unsigned long half = self->f244;
    if (self->f240 > ((half + 1) << 18) || (self->f240 < 0x40000 && half == 1)) {
        // the target re-reads +0x244 here
        self->f244 = (*(volatile unsigned long*)&self->f244 + 1) & 1;
        fn_8026F420(self, (self->f244 + 1) & 1, 1);
    }
}

// Copies n bytes out of the ring into dst (wrapping), advances the read offset, returns n.
extern "C" unsigned long fn_80272A88(unsigned char* dst, unsigned long n) {
    TexproBink_* s = lbl_8054E128;
    unsigned long room = 0x80000 - s->f240;
    if (lbl_8054D238 != -1) {
        if ((s->f240 < 0x40000 && s->f240 + n > 0x40000) || n > room) fn_80272B90(1, 1);
    }
    unsigned char* p = (unsigned char*)fn_8027368C(1, 0, 0, 0);
    if (n > room) {
        memcpy(dst, p + s->f240, room);
        memcpy(dst + room, p, n - room);
        s->f240 = n - room;
    } else {
        memcpy(dst, p + s->f240, n);
        s->f240 += n;
    }
    s->f248 += n;
    if (n != 0) STD_InvertU32BufferEndns((unsigned long*)dst, n >> 2);
    return n;
}

// Waits for the Bink handle to come ready: polls up to 3 states, sleeping `ms` between polls.
extern "C" void fn_80272B90(unsigned long ms, long doWork) {
    long state = 0;
    TexproBink_* self = lbl_8054E128;
    while (state != 3) {
        if (state == 0) {
            if (doWork) fn_80272138(self);
            state = 1;
        } else if (state == 1) {
            if (lbl_8054D238 == -1) {
                if (doWork) {
                    if (fn_80272184(self)) self->f1d = (unsigned char)(self->f1d & ~0x8);
                    state = 2;
                } else {
                    state = 3;
                    continue;
                }
            }
        } else if (state == 2) {
            if (!fn_80376BF0(self->f38)) {
                state = 3;
                continue;
            }
        }
        if (fn_800224C8()) fn_80021618();
        OSSleepTicks((long long)ms * ((*(unsigned long*)0x800000F8 >> 2) / 1000));   // OSMillisecondsToTicks((OSTime)ms)
    }
}

// Starts the stream: records the wanted size, clears the ring and resets the read offset.
extern "C" void fn_80272CA0(TexproBink_* self, unsigned long n, unsigned long flag, const char* fmt, unsigned long x) {
    fn_8006D598(fmt, x, self->f0c);
    self->f248 = n;
    self->f10 = n;
    self->f240 = 0;
    self->f244 = (unsigned long)-1;
    fn_8026F420(self, 0, flag);
}

// Stream-done callback: clears the pending request when it is for the current id.
extern "C" void fn_80272D0C(void* o, unsigned long id) {
    if (lbl_8054E140 != id) return;
    lbl_8054D23C = 1;
    lbl_8054E148 = 0;
}

extern "C" void fn_80272D2C(void* o, long id) {
    if (lbl_8054D238 != id) fn_8006D598("[Bink]WAR0011: ReadCallBack received with a bad or unintended ID %i\n");
    lbl_8054D238 = -1;
}

// Releases the current player (or the stream owned by `self`) and the pending request.
// NONMATCHING: 99% register allocation
extern "C" void fn_80272D6C(void* self, long flag) {
    TexproBink_* cur = lbl_8054E128;
    if (self && lbl_8054E14C) {
        if (!cur || cur->f0c != lbl_8054E140) {
            void** vt = *(void***)lbl_8054E120;
            ((TexproVCall1_)vt[0x68 / 4])(lbl_8054E120, lbl_804C1968);
            fn_80273530(lbl_8054E140);
        }
    }
    lbl_8054E14C = 0;
    lbl_8054D23C = 1;
    lbl_8054E148 = 0;
    if (flag != 0 || self != 0) lbl_8054E140 = 0;
}

// Per-frame update of the player: start/stop the Bink handle and recompute the frame rate.
// NONMATCHING: 96% float scheduling around the Bink start path; the u32->float ratio uses a different register order
extern "C" long fn_80272E18(TexproBink_* self) {
    float f31 = 1.0f;
    if (fn_8026FCB8()) return 1;
    if (*(unsigned long*)((char*)lbl_8054E178 + 0x490)) return 0;
    if (lbl_8054DBB8 == 0.0f && self->f08 == 0) return 0;
    if (lbl_8054E128 != 0 && lbl_8054E128 != self) return 1;
    lbl_8054E128 = self;
    if (self->f1d & 0x4) {
        if (self->f1c & 0x1) {
            fn_80272018(self, 0);
            return 1;
        }
        if (self->f1c & 0x8) {
            fn_802720B0(self);
            self->f1d &= ~0x4;
        } else {
            ((K3D_S*)lbl_8054E178)->UnlockDisplay();
            fn_8027226C(self);
            ((K3D_S*)lbl_8054E178)->LockDisplay();
        }
    }
    if (!(self->f1d & 0x1)) return 1;
    if (lbl_8054D0D4 != 0.0f) f31 = f31 * lbl_8054D0D4;
    if (self->f1c & 0x4) {
        float v = 100.0f * ((float)self->f48 * f31) + 0.5f;
        fn_802724B8(self, (unsigned long)v, self->f44 * 100);
    }
    if (self->f1d & 0x2) {
        if (self->f40) return 1;
        fn_803764A0(self->f38);
        fn_8026FAF8(self);
        self->f40 = (self->f1c & 0x4) ? 0 : 1;
        return 1;
    }
    if (fn_80376BF0(self->f38)) {
        if (self->f1c & 0x4) {
            fn_803764A0(self->f38);
            fn_8026FAF8(self);
        }
        if (self->f38->f10 == self->f38->f08) self->f1d |= 0x4;
        return 1;
    }
    ((K3D_S*)lbl_8054E178)->UnlockDisplay();
    BinkH_* h = self->f38;
    if (h->f10 == h->f0c && h->f10 < h->f08) fn_803764B0(h);
    fn_803764A0(self->f38);
    fn_8027295C(self);
    ((K3D_S*)lbl_8054E178)->LockDisplay();
    fn_8026FAF8(self);
    if (self->f38->f10 == self->f38->f08) self->f1d |= 0x4;
    return 1;
}

// Per-frame texture coordinate update: fits the Bink frame (width h[0], height h[1]) into the screen
// (K3D +0x880 = screen width, +0x85C = aspect-ratio mode) and writes the UV rectangle at +0x50..+0x5C.
// mode 1 = width scaled by rh/rw, 0 = height scaled by rw/rh, 2 = pick (rw < rh -> 0), other = full [0,1].
// a = scale (x, y), b = offset (x, y; y subtracted). Aspect modes: 0 -> 0.0, 1 4:3, 2 2.4, 3 16:9, 4 16:10,
// 5 5:4, 6 1:1, 7 3:2, default 0.0.
// NONMATCHING: 98% u0 lands in f4 instead of f7 and case-0 temporaries rotated (logic verified block by block)
extern "C" void fn_802730BC(void* self, unsigned char mode, float* a, float* b) {
    float aspect, du, rw, u0, rh, my, dv, v0, mx;
    unsigned long* h = *(unsigned long**)((char*)self + 0x38);
    if (!h) return;
    char* k3d = (char*)lbl_8054E178;
    unsigned long W880 = *(unsigned long*)(k3d + 0x880);
    long m = mode;
    rw = (float)W880 / (float)h[0];
    k3d = *(char**)(k3d + 0x85c);              // aspect-ratio mode (reusing the pointer local gives the target registers)
    switch ((unsigned long)k3d) {
    case 6: aspect = 1.0f; break;
    case 1: aspect = 1.3333334f; break;
    case 2: aspect = 2.4f; break;
    case 3: aspect = 1.7777778f; break;
    case 4: aspect = 1.6f; break;
    case 5: aspect = 1.25f; break;
    case 7: aspect = 1.5f; break;
    case 0: aspect = 0.0f; break;
    default: aspect = 0.0f; break;
    }
    rh = (float)W880 / ((float)h[1] * aspect);
    mx = 0.5f - 0.5f * a[0];
    my = 0.5f - 0.5f * a[1];
    if (m == 2) {
        if (rw < rh) {
            m = 0;
            rw = rw;                            // dead self-assignment: keeps the plain branch layout
        } else {
            m = 1;
        }
    }
    switch (m) {
    case 1:
        du = a[0] * (rh / rw);
        u0 = 0.5f * (1.0f - du) + b[0];
        v0 = my - b[1];
        dv = 1.0f - 2.0f * my;
        break;
    case 0:
        dv = a[1] * (rw / rh);
        du = 1.0f - 2.0f * mx;
        v0 = 0.5f * (1.0f - dv) - b[1];
        u0 = mx + b[0];
        break;
    default:
        u0 = v0 = 0.0f;
        du = dv = 1.0f;
        break;
    }
    *(float*)((char*)self + 0x50) = u0;
    *(float*)((char*)self + 0x54) = v0;
    *(float*)((char*)self + 0x58) = u0 + du;
    *(float*)((char*)self + 0x5c) = v0 + dv;
}

// Starts a sub-stream: ring setup, then the stream request id.
extern "C" void fn_80273278(void* a, long b, unsigned long c, unsigned long d) {
    TexproBink_* s = lbl_8054E128;
    if (lbl_8054E138 != s) fn_80272CA0(s, 0, 0, "[Bink]WAR0002: Synchronously precaching the video for headers %i...[$k%0x]\n", 0);
    fn_8026F414(a, c, d);
}

// Frame precache request: reserves size from the ring, or waits when the ring is full.
extern "C" void fn_802732E4(void* a, unsigned long b, long c, unsigned long d, unsigned long e) {
    TexproBink_* s = lbl_8054E128;
    if (lbl_8054E138 != s) {
        fn_80272CA0(s, (unsigned long)c, 0, "[Bink]WAR0003: Synchronously precaching the video for frame %i...(new user)[$k%0x]\n", b);
    } else if (c > 0) {
        if (c != (long)s->f248) {
            long r7 = (long)s->f240 - (long)(s->f244 << 18);
            long lim = (r7 > 0) ? (long)s->f248 - r7 : 0;
            if (c > lim && c < (long)s->f248) {
                s->f240 = s->f240 - ((long)s->f248 - c);
            } else {
                fn_80272CA0(s, (unsigned long)c, 0, "[Bink]WAR0004: Synchronously precaching the video for frame %i...(frame not in cache)[$k%0x]\n", b);
            }
        }
        s->f248 = (unsigned long)c;
    }
    fn_8026F414(a, d, e);
}

extern "C" void fn_802733D0() {
}

extern "C" long fn_802733D4() {
    return 0;
}

extern "C" unsigned long fn_802733DC() {
    return lbl_8054E128->f14;
}

extern "C" long fn_802733E8() {
    void* o = *(void**)((char*)lbl_8054E178 + 0x19E50);
    if (o != 0 && fn_80272450(o) != 0) return 1;
    return 0;
}

// Finds the record with this key in the record table; returns its address through out.
extern "C" long fn_80273430(void** out, unsigned long key) {
    TexproTab_* t = lbl_8054E12C;
    if (!t) return 0;
    unsigned long n = t->count;
    for (unsigned long i = 0; i < n; i++) {
        TexproRec_* r = (TexproRec_*)(t->base + i * t->stride);
        if (r->key == key) {
            *out = r;
            return 1;
        }
    }
    return 0;
}

// Resets every record (virtual reset with the record payload, or zeroes it).
extern "C" void fn_80273490() {
    if (!lbl_8054E12C) return;
    for (unsigned long i = 0; i < lbl_8054E12C->count; i++) {
        TexproRec_* r = (TexproRec_*)(lbl_8054E12C->base + i * lbl_8054E12C->stride);
        if (lbl_8054E120) {
            void** vt = *(void***)lbl_8054E120;
            ((TexproVCall1_)vt[0x54 / 4])(lbl_8054E120, r->data);
        } else {
            memset(r->data, 0, 0x18);
        }
    }
    fn_80025170(lbl_8054E12C);
}

extern "C" void fn_80273528(void* a, unsigned long key) {
    fn_80273530(key);
}

// Releases one reference on the record with this key; the last release resets it and frees the slot.
extern "C" void fn_80273530(unsigned long key) {
    if (!lbl_8054E12C) return;
    for (unsigned long i = 0; i < lbl_8054E12C->count; i++) {
        TexproRec_* r = (TexproRec_*)(lbl_8054E12C->base + i * lbl_8054E12C->stride);
        if (r->key == key) {
            if (--r->refs == 0) {
                if (lbl_8054E120) {
                    void** vt = *(void***)lbl_8054E120;
                    ((TexproVCall1_)vt[0x54 / 4])(lbl_8054E120, r->data);
                } else {
                    memset(r->data, 0, 0x18);
                }
                fn_80025548(lbl_8054E12C, i);
                return;
            }
        }
    }
}

// Looks up the record for a key and copies its six payload words into out.
// NONMATCHING: 93% copy schedule of the six payload words
extern "C" long fn_802735F4(void* out, unsigned long key) {
    void* tmp = 0;
    long r31 = fn_8026FCC8(key, 0);
    if (r31 != 0) {
        if (fn_80273430(&tmp, key)) {
            unsigned long* rec = (unsigned long*)tmp;
            unsigned long* o = (unsigned long*)out;
            o[1] = rec[2];
            o[0] = rec[1];
            o[2] = rec[3];
            o[3] = rec[4];
            o[4] = rec[5];
            o[5] = rec[6];
        }
    }
    return r31;
}

// Requests a stream slot: stores the callback pair when the ring is free, returns the ring buffer.
extern "C" void* fn_8027368C(long a, unsigned long b, unsigned long c, unsigned long d) {
    if (a != 0) {
        if (lbl_8054E15C) ((void (*)(void*))lbl_8054E15C)(lbl_8054E160);
        lbl_8054E15C = 0;
        lbl_8054E160 = 0;
    } else {
        if (lbl_8054E128 != 0 && !(fn_80272478(lbl_8054E128) == 0 && !(lbl_8054E128->f1d & 0x2) && b <= 0x80000)) return 0;
        lbl_8054E15C = (void*)c;
        lbl_8054E160 = (void*)d;
    }
    return lbl_8054E130;
}

extern "C" void fn_80273738() {
    lbl_8054E15C = 0;
    lbl_8054E160 = 0;
}

extern "C" char* fn_80273748() {
    return lbl_80470B50;
}
