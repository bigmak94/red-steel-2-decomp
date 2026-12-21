#include "mgm_mode_core.h"
// Magma core, packet D0570 (0x80394438-0x80395344). Flags mode: core (-O4,s + peephole + scheduling).
// MGM_Manager: page stacks (ids 0-4 at +0x1c8/+0x1dc), the per-slot records at +0xb4..+0x134, the
// lookups and the error paths. Strings: lbl_80447A40 is the MGM_Manager message table.

struct MgmArr { void* data; long esize; long a8; long n; long cap; };   // 0x14 bytes (fn_80025028 / fn_80025094)
struct MgmRec { long a; short b; short c; unsigned char d; long e; };   // 0x10 bytes (fn_80394B34 clears it)
struct U8w { unsigned char v; char p[3]; };

struct Mgr {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual long v11();                                   // 0x34: r3 = this, returns int
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(void* k);                            // 0x50
    virtual void v19(void* k, long c);                    // 0x54
    virtual void v20(void* k);                            // 0x58
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    char p04[4];
    long f8;                       // read as an object field by 80394E50 / 80395078 / 8039512C
    char p0c[0x28 - 0xc];
    long f28;                      // count of the object (80394F3C, 8039512C)
    char p2c[0x78 - 0x2c];
    char* items;                   // 0x78
    long stride;                   // 0x7c
    long pad80;
    long count;                    // 0x84
    char p88[0xb4 - 0x88];
    short xy[16];                  // 0xb4: (x, y) pairs, one per slot
    long a0d4[8];                  // 0xd4: flags per slot
    long a0f4[8];                  // 0xf4: active flag per slot
    long a114[8];                  // 0x114: set by fn_803947E4
    long f134, f138, f13c;         // 0x134 / 0x138 / 0x13c (fn_80394B54)
    char p140[0x148 - 0x140];
    long locked;                   // 0x148
    char p14c[0x16c - 0x14c];
    MgmArr a16c;                   // 0x16c
    MgmArr a180;                   // 0x180
    char p194[0x1c8 - 0x194];
    void* a1c8[5];                 // 0x1c8: objects of the 5 page stacks
    unsigned long a1dc[5];                  // 0x1dc: their ids (-1 = empty)
    long idx1f0;                   // 0x1f0: current stack index
};

extern char lbl_80447A40[];
extern char lbl_80447AB0[];
extern char lbl_80447CE4[];
extern char lbl_80447D1C[];
extern char lbl_80447D58[];
extern char lbl_80447DA4[];
extern char lbl_80447DD4[];
extern char lbl_80447DEC[];
extern char lbl_80447E40[];
extern char lbl_80447FE8[];
extern char lbl_80448018[];
extern char lbl_804A807C[];
extern void* lbl_8054EB28;                 // the current viewport record (shorts at +0x9c / +0x9e)

extern "C" {
void fn_800D196C(const char*, ...);
void fn_80175DB4(const char*, ...);
void fn_8003C590(char*, const char*, ...);
long fn_8039436C(void* m, long name);
void fn_803D2B80(long, long, long);
void fn_803D2C30(void* page);
void fn_803944D8(Mgr* m, void* o);
void* fn_80394678(Mgr* m, long id);
void* fn_803AE11C(void* a, long* key);
void fn_80404504(long* out, long id);
void fn_803CA100(void* a, long b, long c);
long fn_803C9EE4(void* a, void* b);
long fn_803C9F28(void* a, long* key);
long fn_80028B98(long a, long b, long c);
long fn_80028B1C(long a, long b, long c);
void fn_803E7B88(void* o, void* rec, long v);
void fn_803E7DC4(void* o, void* rec, long v);
long fn_803E7D68(void* o, void* rec);
void fn_803E6A1C(void* o, void* rec);
void fn_803E65EC(void* o, void* rec);
void fn_803E6804(void* o, void* rec);
void* fn_803E6260(void* o, long a, long b);
void fn_803E5EB0(void* o, long a, long b, long c);
long fn_8003C0FC(const char* s);
void fn_80025170(void* arr);
void fn_800403C4(void* heap, void* p);
void fn_80394B34(MgmRec* r);
}

// 0x80394438: flush the slots (all five when a == 0 is false, else the current one)
extern "C" void fn_80394438(Mgr* m, long a) {
    if (m->locked != 0) { fn_800D196C(lbl_80447AB0); return; }
    if (a != 0) {
        for (long i = 0; i < 5; i++) {
            if (m->a1dc[i] != -1) fn_803944D8(m, m->a1c8[i]);
        }
    } else {
        fn_803944D8(m, m->a1c8[m->idx1f0]);
    }
}

// 0x803944D8: pumps the object's pending items while fn_803E6260 finds one
extern "C" void fn_803944D8(Mgr* m, void* o) {
    if (m->locked != 0) { fn_800D196C(lbl_80447AB0); return; }
    while (fn_803E6260(o, 0, 0x7f) != 0) fn_803E5EB0(o, 1, 0x7f, 0);
}

// 0x80394550: lookup helper with two error messages
extern "C" void fn_80394550(Mgr* m, long a, long b) {
    char* base = lbl_80447A40;
    if (m->locked != 0) { fn_800D196C(base + 0x70); return; }
    long r30 = fn_8039436C(m, a);
    void* r = fn_80394678(m, b);
    if (r30 != 0 && r != 0) { fn_803D2B80(r30, (long)r, 1); return; }
    if (r30 != 0) fn_80175DB4(base + 0x268, b);
    else fn_80175DB4(base + 0x2a4, a);
}

// 0x80394608: 'Unable to find page' error path (verified 100% in _examples/core_mgm_manager_a.cpp)
extern "C" void fn_80394608(Mgr* m, long a) {
    if (m->locked != 0) { fn_800D196C(lbl_80447AB0); return; }
    if (long r = fn_8039436C(m, a)) { fn_803D2C30((void*)r); return; }
    fn_80175DB4(lbl_80447CE4, a);
}

// 0x80394678: first slot whose key is found in the table (key = id)
extern "C" void* fn_80394678(Mgr* m, long id) {
    struct Item { char pad[0x54]; void* p54; };
    Item* it;
    long n = m->count;
    long i = 0;
    void* r = 0;
    for (; i < n; i++) {
        it = *(Item**)(m->items + i * m->stride);
        if (it && it->p54) {
            long key;
            fn_80404504(&key, id);
            r = fn_803AE11C(it->p54, &key);
            if (r) break;
        }
    }
    return r;
}

// 0x80394704: verified 100% in _examples/core_mgm_manager_b.cpp
extern "C" void fn_80394704(Mgr* m, long id, long flag) {
    void* found = 0;
    if (m->locked != 0) { fn_800D196C(lbl_80447AB0); return; }
    long n = m->count;
    long i = 0;
    for (; i < n; i++) {
        struct Item { char pad[0x54]; void* p54; };
        Item* it = *(Item**)(m->items + i * m->stride);
        if (it && it->p54) {
            long key = id;
            found = fn_803AE11C(it->p54, &key);
            if (found) break;
        }
    }
    if (found == 0) { fn_80175DB4(lbl_80447D1C, id); return; }
    fn_803CA100(found, flag != 0, 1);
}

// 0x803947E4: store v in slot idx and push it to the five page stacks
extern "C" void fn_803947E4(Mgr* m, unsigned long idx, long v) {
    if (m->locked != 0) { fn_800D196C(lbl_80447AB0); return; }
    if (idx <= 7) {
        for (long i = 0; i < 5; i++) {
            if (m->a1dc[i] != -1) {
                void* o = m->a1c8[i];
                if (v != 0) {
                    U8w s0, s1;
                    s0.v = idx; fn_803E7DC4(o, &s0, v);
                    s1.v = idx; fn_803E7B88(o, &s1, v);
                } else {
                    U8w s2, s3, s4;
                    s2.v = idx;
                    if (fn_803E7D68(o, &s2)) { s3.v = idx; fn_803E7B88(o, &s3, v); }
                    s4.v = idx; fn_803E7DC4(o, &s4, v);
                }
            }
        }
        m->a114[idx] = v;
    } else {
        fn_800D196C(lbl_80447D58);
    }
}

// Single-precision fsel (t >= 0 ? a : b): the __fsel intrinsic is double-typed, and the original multiplies with fmuls
#ifndef RS2_NATIVE
inline float FSelF(register float t, register float a, register float b) {
    register float r;
    asm { fsel r, t, a, b }
    return r;
}
#else
inline float FSelF(float t, float a, float b) { return t >= 0.0f ? a : b; }
#endif

// NONMATCHING: 98.5% float register choice; logic verified
// 0x80394900: viewport clamp of slot idx from the current viewport record (x, y in shorts at +0x9c / +0x9e)
extern float lbl_8054F078;
extern float lbl_8054F060;
extern "C" void fn_80394900(Mgr* m, unsigned long idx, float a, float b) {
    if (idx > 7) { fn_80175DB4(lbl_80447DA4, lbl_80447DD4, idx); return; }
    float fa = FSelF(lbl_8054F078 - a, a, lbl_8054F078);
    float fb = FSelF(lbl_8054F078 - b, b, lbl_8054F078);
    fa = FSelF(fa, fa, lbl_8054F060);
    fb = FSelF(fb, fb, lbl_8054F060);
    short x = *(short*)((char*)lbl_8054EB28 + 0x9c);
    m->xy[idx * 2] = (short)(fa * (float)x);
    short y = *(short*)((char*)lbl_8054EB28 + 0x9e);
    m->xy[idx * 2 + 1] = (short)(fb * (float)y);
    m->a0f4[idx] = 1;
}

// 0x803949DC: flag bits 0x1000 for modes 1, 2, 4
extern "C" void fn_803949DC(Mgr* m, unsigned long idx, long k) {
    char* base = lbl_80447A40;
    if (idx > 7) { fn_80175DB4(base + 0x364, base + 0x3a0, idx); return; }
    if ((unsigned long)(k - 1) <= 1 || k == 4) {
        unsigned long value = m->a0d4[idx];
        m->a0d4[idx] = ((value | k) & 0xfff) | 0x1000;
        m->a0f4[idx] = 1;
    } else {
        char buf[0x80];
        fn_8003C590(buf, base + 0x3ac, 1, 4, 2);
        fn_80175DB4(buf);
    }
}

// 0x80394A84: flag bits 0x2000 for modes 1, 2, 4; clears a local record
extern char lbl_80550E80[8];
extern "C" void fn_80394A84(Mgr* m, unsigned long idx, long k) {
    if (idx > 7) { fn_80175DB4(lbl_80447DA4, lbl_80550E80, idx); return; }
    if ((unsigned long)(k - 1) <= 1 || k == 4) {
        unsigned long value = m->a0d4[idx];
        m->a0d4[idx] = ((value | k) & 0xfff) | 0x2000;
        m->a0f4[idx] = 1;
    } else {
        char buf[0x80];
        fn_8003C590(buf, lbl_80447DEC, 1, 4, 2);
        fn_80175DB4(buf);
    }
    MgmRec t;
    fn_80394B34(&t);
}

// 0x80394B34: sets a record to a=0, b=0, c=0, d=0xff, e=0
extern "C" void fn_80394B34(MgmRec* r) {
    r->a = 0;
    r->b = 0;
    r->c = 0;
    r->d = 0xff;
    r->e = 0;
}

// 0x80394B54: stores v into the slot word of idx (1, 2, 4)
extern "C" void fn_80394B54(Mgr* m, long idx, long v) {
    switch (idx) {
    case 1: m->f134 = v; break;
    case 2: m->f138 = v; break;
    case 4: m->f13c = v; break;
    default: {
        char buf[0x80];
        fn_8003C590(buf, lbl_80447E40, 1, 4, 2);
        fn_80175DB4(buf);
    }
    }
}

// NONMATCHING: 90.9% register roles of the flag word and the slot pointer are swapped (bits in r4, address in r3; original: bits in r3, address in r4)
// 0x80394BD0: activates slot idx with flag v (0x2000 or 0x1000 depending on fn_80028B98 / fn_80028B1C)
extern "C" long fn_80394BD0(Mgr* m, long idx, long v, long flags) {
    if (v != 0) {
        if (m->a0f4[idx] == 0 || (m->a0d4[idx] & 0xfff) == 0) {
            if (fn_80028B98(idx, v, 1)) {
                long bits = 0;
                bits |= 0x2000;
                bits |= flags;
                m->a0d4[idx] = bits;
                m->a0f4[idx] = 1;
                return 1;
            } else if (fn_80028B1C(idx, v, 1)) {
                long bits = 0;
                bits |= 0x1000;
                bits |= flags;
                m->a0d4[idx] = bits;
                m->a0f4[idx] = 1;
                return 1;
            }
        }
    }
    return 0;
}

// 0x80394CA8: activates the three slot words of idx
extern "C" void fn_80394CA8(Mgr* m, long idx) {
    fn_80394BD0(m, idx, m->f134, 1);
    fn_80394BD0(m, idx, m->f138, 4);
    fn_80394BD0(m, idx, m->f13c, 2);
}

// 0x80394D08: resolves every active slot against the current page stack object
extern "C" void fn_80394D08(Mgr* m) {
    MgmRec t;
    fn_80394B34(&t);
    for (long i = 0; i < 8; i++) {
        if (m->a114[i] != 0) {
            fn_80394CA8(m, i);
            if (m->a0f4[i] != 0) {
                t.a = 0;
                U8w s;
                t.d = i;
                t.b = m->xy[i * 2];
                t.c = m->xy[i * 2 + 1];
                s.v = i;
                fn_803E7B88(m->a1c8[m->idx1f0], &s, 1);
                fn_803E6A1C(m->a1c8[m->idx1f0], &t);
                if (m->v11()) {
                    long d4 = m->a0d4[i];
                    if (d4 & 0xfffff000) {
                        long b13 = (d4 >> 13) & 1;
                        t.a = d4 & 0xfff;
                        if (d4 & 0x1000) fn_803E65EC(m->a1c8[m->idx1f0], &t);
                        else if (b13 != 0) fn_803E6804(m->a1c8[m->idx1f0], &t);
                    }
                }
                m->a0d4[i] = 0;
                m->a0f4[i] = 0;
            }
        }
    }
}

// 0x80394E50: looks up the record of b in a (virtual calls on a), or prints both objects
extern "C" void fn_80394E50(void* unused, Mgr* a, Mgr* b) {
    char* base = lbl_80447A40;
    if (a != 0 && b != 0) {
        long key = b->f8;
        long r30 = fn_803C9F28(a, &key);
        if (r30 != 0) {
            a->v20((void*)r30);
            a->v18((void*)r30);
        } else {
            long c = a->f8;
            long d = b->f8;
            fn_80175DB4(base + 0x458, base + 0x4a8, &c, &d);
        }
    } else {
        char buf[0x80];
        fn_8003C590(buf, base + 0x4bc, base + 0x4a8, a, b);
        fn_800D196C(buf);
    }
}

// 0x80394F3C: range-checked call of the virtual slots of p for b / c
extern "C" void fn_80394F3C(void* unused, Mgr* p, Mgr* b, long c) {
    char* base = lbl_80447A40;
    if (c < 0) {
        char buf[0x80];
        fn_8003C590(buf, base + 0x514, c);
        fn_800D196C(buf);
        return;
    }
    if (p != 0 && b != 0) {
        long r = fn_803C9EE4(p, b);
        if (r != -1) {
            p->v20(b);
            if (c < p->f28) p->v19(b, c);
            else p->v18(b);
        } else {
            long c1 = p->f8;
            long c2 = b->f8;
            fn_80175DB4(base + 0x458, base + 0x578, &c1, &c2);
        }
    } else {
        char buf[0x80];
        fn_8003C590(buf, base + 0x4bc, base + 0x578, p, b);
        fn_800D196C(buf);
    }
}

// 0x80395078: lookup of b in p; -1 on failure
extern "C" long fn_80395078(void* unused, Mgr* p, Mgr* b) {
    char* base = lbl_80447A40;
    if (p != 0 && b != 0) {
        long r = fn_803C9EE4(p, b);
        if (r != -1) return r;
        long c1 = p->f8;
        long c2 = b->f8;
        fn_80175DB4(base + 0x458, base + 0x590, &c1, &c2);
    } else {
        char buf[0x80];
        fn_8003C590(buf, base + 0x4bc, base + 0x590, p, b);
        fn_800D196C(buf);
    }
    return -1;
}

// 0x8039512C: true when the lookup of b in a is the last entry of a
extern "C" long fn_8039512C(void* unused, Mgr* a, long b) {
    if (a == 0 || b == 0) { fn_800D196C(lbl_80447FE8); return 0; }
    long r = fn_803C9EE4(a, (void*)b);
    long n = a->f28;
    if (r != -1) {
        if (r == n - 1) return 1;
    } else {
        fn_800D196C(lbl_80448018);
    }
    return 0;
}

// 0x803951BC: the id of the object p (-1 when p is 0)
extern "C" long fn_803951BC(void* unused, long id) {
    if (id != 0) {
        long k;
        fn_80404504(&k, id);
        return k;
    }
    return -1;
}

// 0x803951F4: the viewport x (short at +0x9c)
extern "C" short fn_803951F4() {
    return *(short*)((char*)lbl_8054EB28 + 0x9c);
}

// 0x80395200: the viewport y (short at +0x9e)
extern "C" short fn_80395200() {
    return *(short*)((char*)lbl_8054EB28 + 0x9e);
}

// 0x8039520C: the id word of the current stack object (-1 when the lookup fails)
extern "C" long fn_8039520C(Mgr* m) {
    void* r = fn_803E6260(m->a1c8[m->idx1f0], 0, 0x7f);
    if (r != 0) return ((long*)r)[2];
    return -1;
}

// 0x80395258: the part of the path after the last backslash
extern "C" char* fn_80395258(void* unused, char* s) {
    char* p;
    long i;
    signed char c;
    long n;
    n = fn_8003C0FC(s);
    if (n == 0) return s;
    i = n - 1;
    p = s + i;
    c = *p;
    while (c != 0 && i >= 0) {
        if (c == '\\') break;
        c = *--p;
        i--;
    }
    return s + (i + 1);
}

// 0x803952D8: frees the element arrays of the object and clears the two MgmArr
extern "C" void fn_803952D8(Mgr* m) {
    for (unsigned long i = 0; i < (unsigned long)m->a16c.n; i++) {
        fn_800403C4(lbl_804A807C, *(void**)((char*)m->a16c.data + i * m->a16c.esize));
    }
    fn_80025170(&m->a180);
    fn_80025170(&m->a16c);
}
