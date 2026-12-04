// K3D WiiRefraction material record list and object helpers, 0x80228FDC-0x80229868 plus the
// 0x802298D8 reader. The object keeps a set (IO set at +0x2c) of records; each record is a count
// followed by up to 4 entries of 0x50 bytes. Strings: "WiiRefraction Material".
// VR port: refraction parameters (u104..u138) are the per-material render state.
#include "LyN/lyn.h"

extern char lbl_804A807C[];           // K3D heap manager
extern void* lbl_8054E178;            // K3D resource root (manager at +0x498)
extern void* lbl_8054DD80;            // render flags global (bit 0 at +0x404)
extern char lbl_8045F630[];           // WiiRefraction vtable
extern char lbl_8042BC50[];           // "[K3D]FAT0014: Can't load %s info ..."
extern char lbl_8042BCC0[];           // "WiiRefraction Material"

struct RFR_Ent_ {                     // 0x50-byte record entry
    unsigned long handle;             // +0x00
    unsigned char b4;                 // +0x04
    unsigned char b5;                 // +0x05
    char pad06[0x22];
    unsigned char b28;                // +0x28
    char pad29[0x27];
};

struct RFR_Rec_ {                     // record stored inline in the set: count, then entries
    unsigned long count;              // +0x00
    RFR_Ent_ e[4];                    // +0x04
};

struct RFR_Src_ {                     // 0x0c-byte header + u32 list (source of fn_80229588)
    unsigned long w00;
    char pad04[2];
    unsigned char b06, b07, b08, b09;
    char pad0a[0x1e];
    unsigned char n28;
    char pad29[3];
    unsigned long a2c[1];
};

struct RFR_Flags_ {                   // IBM bits 0..2 = MSB first
    unsigned long a0 : 1;
    unsigned long a1 : 1;
    unsigned long a2 : 1;
    unsigned long rest : 29;
};

struct RFR_Dst_ {                     // 0x4c-byte object built by fn_80229640
    unsigned char b00, b01, b02, b03;
    RFR_Flags_ flags;                 // +0x04
    char pad08[4];
    unsigned char b0c;
    char pad0d[2];
    unsigned char b0f;
    unsigned long a10[13];            // +0x10
    unsigned char b44;
    char pad45[3];
    unsigned long w48;
};

struct RFR_Obj_ {                     // refraction material object
    void** vtbl;                      // +0x00
    char pad04[0x10];
    unsigned long u14;
    char pad18[4];
    unsigned long u1c;
    unsigned long u20;
    char pad24[8];
    char set[0x98];                   // +0x2c: IO set of records
    char sub[0x3c];                   // +0xc4: sub-object
    void* p100;
    unsigned long u104;
    unsigned long u108;
    unsigned long u10c;
    float f110, f114, f118, f11c;
    unsigned long u120;
    unsigned long u124;
    unsigned long u128;
    float f12c;
    unsigned long u130;
    float f134, f138;
};

// Set lookup / update (IO set, 4-byte key + payload).
extern "C" void* fn_80025A9C(void* set, unsigned long key, long* idxOut);
extern "C" void* fn_80025B18(void* set, unsigned long key, void* payload);
extern "C" void fn_80025C5C(void* set, unsigned long key);
extern "C" void* fn_802AB9F8(void* dst, const void* src, unsigned long n);       // memmove
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);

// Record entry helpers.
extern "C" void fn_80228BA8(void* e, long flag);
extern "C" void fn_80228C40(void* e, float f, long a, long b, long c, long d, long e2);
extern "C" void fn_80228B58(void* self);
extern "C" void* fn_80228618(void* o);

// Sub-object and object helpers.
extern "C" void fn_80226EE0(void* sub);
extern "C" void fn_8022BA00(void* self);
extern "C" void fn_8022BA2C(void* self, long flag);
extern "C" void fn_8022BA7C(void* self);
extern "C" void fn_8022BB34(void* self, long arg);
extern "C" void fn_8022C5A0(void* sub);
extern "C" void fn_8022C5DC(void* sub, long arg);
extern "C" void fn_8027DA78(void* mgr, unsigned long handle);
extern "C" void fn_80026924(void* dst, unsigned long v);
extern "C" void fn_8026EA58(void);
extern "C" void fn_800312A4(unsigned long id, void* slot, void* cb, long a, long b);
extern "C" void fn_80083024(const char* fmt, const char* name, ...);

// FAT reader primitives: cursor is a pointer variable, 2 = read mode.
extern "C" unsigned long fn_8002CCDC(void* cursor, long mode, long a, long b);
extern "C" float fn_8002CE54(void* cursor, long mode, long a);
extern "C" long fn_8022C824(void* data, void* dst);

// Appends a record entry (dropping the oldest when the record already holds 4), returns the new index.
extern "C" long fn_80228FDC(void* self, unsigned long key, float f, long a, long b, long c) {
    RFR_Rec_ rec;
    RFR_Obj_* o = (RFR_Obj_*)self;
    unsigned long i;
    char* q = (char*)rec.e;
    do {
        ((RFR_Ent_*)q)->handle = 0;
        ((RFR_Ent_*)q)->b4 = 0;
        ((RFR_Ent_*)q)->b5 = 0;
        ((RFR_Ent_*)q)->b28 = 0;
        q += 0x50;
    } while (q < (char*)&rec + sizeof(rec));
    RFR_Rec_* p = (RFR_Rec_*)fn_80025A9C(o->set, key, 0);
    if (p != 0) {
        rec = *p;
        if (rec.count == 4) {
            fn_80228BA8(&rec.e[0], 1);
            for (i = 1; i < 4; i++) fn_802AB9F8(&rec.e[i - 1], &rec.e[i], 0x50);
            rec.e[3].b28 = 0;
            rec.count = rec.count - 1;
        }
    } else {
        rec.count = 0;
    }
    fn_80228C40(&rec.e[rec.count], f, a, b, c, -1, -1);
    rec.count = rec.count + 1;
    fn_80025B18(o->set, key, &rec);
    return (long)rec.count - 1;
}

// Updates entry a of the record at key (release its handle, re-init it); returns 0 when a is out of range.
// NONMATCHING: 99.2% register allocation of the a/b/c/d arguments differs
extern "C" long fn_80229148(void* self, unsigned long key, float f, long a, long b, long c, long d) {
    RFR_Obj_* o = (RFR_Obj_*)self;
    RFR_Rec_* p = (RFR_Rec_*)fn_80025A9C(o->set, key, 0);
    if (p != 0) {
        if ((unsigned long)a >= p->count) return 0;
        RFR_Ent_* e = &p->e[a];
        fn_8027DA78((char*)lbl_8054E178 + 0x498, e->handle);
        fn_80228C40(e, f, b, c, d, -1, -1);
        fn_80025B18(o->set, key, p);
        fn_80228B58(self);
    }
    return 1;
}

// Sets the two flags of entry a from b and c.
// NONMATCHING: 99.0% register allocation of the flag computation differs
extern "C" long fn_80229214(void* self, unsigned long key, long a, long b, long c) {
    RFR_Obj_* o = (RFR_Obj_*)self;
    RFR_Rec_* p = (RFR_Rec_*)fn_80025A9C(o->set, key, 0);
    if (p != 0) {
        if ((unsigned long)a >= p->count) return 0;
        RFR_Ent_* e = &p->e[a];
        e->b4 = (b == 0);
        e->b5 = (c == 0);
        fn_80228B58(self);
    }
    return 1;
}

// Stores b into entry a (+6 field, through fn_80026924).
extern "C" long fn_802292A4(void* self, unsigned long key, long a, unsigned long b) {
    RFR_Obj_* o = (RFR_Obj_*)self;
    RFR_Rec_* p = (RFR_Rec_*)fn_80025A9C(o->set, key, 0);
    if (p != 0) {
        if ((unsigned long)a >= p->count) return 0;
        fn_80026924((char*)&p->e[a] + 6, b);
        fn_80228B58(self);
    }
    return 1;
}

// Releases every entry of the record at key and removes the record from the set.
extern "C" void fn_8022931C(void* self, unsigned long key) {
    RFR_Obj_* o = (RFR_Obj_*)self;
    RFR_Rec_* p = (RFR_Rec_*)fn_80025A9C(o->set, key, 0);
    if (p != 0) {
        for (unsigned long i = 0; i < p->count; i++) fn_80228BA8(&p->e[i], 1);
        fn_80025C5C(o->set, key);
        fn_80228B58(self);
    }
}

// Removes entry a from the record at key; the record is deleted when it held one entry.
extern "C" long fn_802293A4(void* self, unsigned long key, long a) {
    RFR_Obj_* o = (RFR_Obj_*)self;
    RFR_Rec_* p = (RFR_Rec_*)fn_80025A9C(o->set, key, 0);
    if (p != 0) {
        if ((unsigned long)a >= p->count) return 0;
        fn_80228BA8(&p->e[a], 1);
        if (p->count == 1) {
            fn_80025C5C(o->set, key);
        } else {
            for (unsigned long i = a + 1; i < p->count; i++) fn_802AB9F8(&p->e[i - 1], &p->e[i], 0x50);
            p->count = p->count - 1;
            p->e[p->count].b28 = 0;
            fn_80025B18(o->set, key, p);
        }
        fn_80228B58(self);
    }
    return 1;
}

// Writes the record count to *outCount and a pointer to the entry field +0x0c of each entry to outPtrs.
extern "C" void fn_802294A8(void* self, unsigned long key, long* outCount, char** outPtrs) {
    RFR_Obj_* o = (RFR_Obj_*)self;
    RFR_Rec_* p = (RFR_Rec_*)fn_80025A9C(o->set, key, 0);
    long cnt;
    if (p != 0) cnt = p->count;
    else cnt = 0;
    *outCount = cnt;
    for (unsigned long i = 0; i < (unsigned long)*outCount; i++) outPtrs[i] = (char*)p + 0x10 + i * 0x50;
}

// Returns entry idx of the record at key, or 0 when absent or out of range.
extern "C" void* fn_8022952C(void* self, unsigned long key, unsigned long idx) {
    RFR_Obj_* o = (RFR_Obj_*)self;
    RFR_Rec_* p = (RFR_Rec_*)fn_80025A9C(o->set, key, 0);
    if (p != 0 && idx < p->count) return &p->e[idx];
    return 0;
}

// Fills the 0x4c-byte object d from the source record s (flags, a list of u32 values).
// NONMATCHING: 88.5% original sets the flag bits from a register holding 1 (rlwimi) and orders the loads differently
extern "C" void fn_80229588(void* unused, void* dst, void* src) {
    RFR_Dst_* d = (RFR_Dst_*)dst;
    RFR_Src_* s = (RFR_Src_*)src;
    fn_80226EE0(dst);
    unsigned long w = s->w00;
    unsigned char b6 = s->b06;
    unsigned char b7 = s->b07;
    unsigned char b8 = s->b08;
    unsigned char b9 = s->b09;
    unsigned char n = s->n28;
    d->w48 = w;
    d->b44 = 1;
    d->flags.a1 = 1;
    d->flags.a2 = 1;
    d->b00 = b6;
    d->b01 = b7;
    d->b02 = b8;
    d->b03 = b9;
    d->b0c = 0;
    d->b0f = n;
    for (unsigned char i = 0; i < s->n28; i++) d->a10[i] = s->a2c[i];
}

// Allocates a 0x4c-byte refraction object, constructs it and calls its virtual slot 15 with (x, y).
// NONMATCHING: 92.7% original loads the vtable after the argument registers are set
extern "C" void* fn_80229640(void* x, unsigned long y) {
    void* o = fn_8001CBD8(lbl_804A807C, 0x4c);
    if (o != 0) o = fn_80228618(o);
    void* volatile* vt = (void* volatile*)(*(void* volatile*)o);
    ((void (*)(void*, void*, unsigned long))vt[15])(o, x, y);
    return o;
}

// Base construction: sets the vtable and calls the virtual slot 3.
// NONMATCHING: 91.5% original reloads the vtable from the object (C++ virtual call); 4 bytes short
extern "C" void* fn_802296B0(void* self) {
    fn_8022BA00(self);
    *(void* volatile*)self = (void*)lbl_8045F630;
    void* vt = *(void* volatile*)self;
    ((void (*)(void*))((void**)vt)[3])(self);
    return self;
}

// Deleting destructor: frees the object when flag > 0.
extern "C" void* fn_80229700(void* self, long flag) {
    if (self != 0) {
        fn_8022BA2C(self, 0);
        if ((short)flag > 0) fn_800403C4(lbl_804A807C, self);
    }
    return self;
}

// Default init of the refraction parameters.
extern "C" void fn_8022975C(void* self) {
    RFR_Obj_* o = (RFR_Obj_*)self;
    o->u1c = 0;
    o->u20 = 0;
    fn_8022C5A0(o->sub);
    o->p100 = 0;
    o->u104 = 1;
    o->u108 = 0;
    o->u10c = 0;
    o->f110 = 0.2f;
    o->f114 = 0.2f;
    o->f118 = 1.0f;
    o->f11c = 0.0f;
    o->u120 = 1;
    o->u124 = 0;
    o->u128 = 0;
    o->f12c = 0.0f;
    o->u130 = 0;
    o->f134 = 10.0f;
    o->f138 = 50.0f;
    fn_8022BA7C(self);
}

// Releases the resource at p100 (when set) and forwards arg to the sub-object and base.
extern "C" void fn_802297FC(void* self, long arg) {
    RFR_Obj_* o = (RFR_Obj_*)self;
    if (lbl_8054E178 != 0 && arg != 0 && o->p100 != 0) fn_8027DA78((char*)lbl_8054E178 + 0x498, (unsigned long)o->p100);
    fn_8022C5DC(o->sub, arg);
    fn_8022BB34(self, arg);
}

// Computes the render flag word from the refraction parameters.
// NONMATCHING: 93.6% original keeps the zero constant in a register (oris r0,r4,...) instead of folding it
extern "C" unsigned long fn_80229868(void* self) {
    RFR_Obj_* o = (RFR_Obj_*)self;
    unsigned long zero = 0;
    o->u14 = zero;
    if (o->u104 != 0) {
        if (o->u108 != 0) o->u14 = zero | 0x04000000;
        else o->u14 = (zero | 0x40000) | 0x10;
        if (o->u10c != 0) o->u14 = o->u14 | 0x40;
    }
    if (o->u120 == 0) o->u14 = o->u14 | 0x40000000;
    return o->u14;
}

// Reads the refraction parameters from the stream arg; returns the number of bytes consumed.
// NONMATCHING: 98.6% one instruction differs in the float tail (scheduling)
extern "C" long fn_802298D8(void* self, long arg) {
    RFR_Obj_* o = (RFR_Obj_*)self;
    char* cur = (char*)arg;
    unsigned long kind = fn_8002CCDC(&cur, 2, 0, 0);
    if (kind < 2) return 0;
    if (kind > 7) {
        fn_80083024(lbl_8042BC50, lbl_8042BCC0, (long)kind, 7L);
        return 0;
    }
    unsigned long d = fn_8002CCDC(&cur, 2, 0, 0);
    o->u104 = fn_8002CCDC(&cur, 2, 0, 0);
    if (kind >= 3) o->u108 = fn_8002CCDC(&cur, 2, 0, 0);
    if (kind >= 6) o->u10c = fn_8002CCDC(&cur, 2, 0, 0);
    o->f110 = fn_8002CE54(&cur, 2, 0);
    o->f114 = fn_8002CE54(&cur, 2, 0);
    o->f118 = fn_8002CE54(&cur, 2, 0);
    double v4 = fn_8002CE54(&cur, 2, 0);
    o->f11c = o->f114;
    o->f114 = (float)v4;
    if (d != 0) fn_800312A4(d, (char*)o + 0x100, (void*)fn_8026EA58, 0, 0);
    long n = fn_8022C824(cur, (char*)o + 0xc4);
    if (n == 0) return 0;
    cur = cur + n;
    o->u120 = fn_8002CCDC(&cur, 2, 0, 0);
    if (kind >= 4) {
        o->u128 = fn_8002CCDC(&cur, 2, 0, 0);
        o->f12c = fn_8002CE54(&cur, 2, 0);
        if (kind >= 5) o->u124 = fn_8002CCDC(&cur, 2, 0, 0);
    }
    if (kind < 7) {
        if ((*(unsigned long*)((char*)lbl_8054DD80 + 0x404) & 1) != 0) {
            o->u130 = 1;
            o->f134 = 10.0f;
            o->f138 = 50.0f;
        }
    } else {
        o->u130 = fn_8002CCDC(&cur, 2, 0, 0);
        o->f134 = fn_8002CE54(&cur, 2, 0);
        o->f138 = fn_8002CE54(&cur, 2, 0);
    }
    return (long)(cur - (char*)arg);
}
