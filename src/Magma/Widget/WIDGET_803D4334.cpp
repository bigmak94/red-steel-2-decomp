// Magma widget group, packet D0682 (0x803D4334-0x803D5FE8), speed mode (default "magma" profile).
// Part of a larger TU: the file starts at the first packet function; earlier functions are in other packets.

#pragma dont_inline on
extern long lbl_80551190;
extern void* lbl_8054EB10;
extern long lbl_80551058;
extern "C" long fn_803A11A0(void*, long);
extern "C" void fn_803A1278(void*, long, signed char*);
extern "C" void fn_803A0E7C(void*, long*, long, long, unsigned long);
extern "C" void fn_803D1CD4(void*, void*, void*);
extern "C" void fn_803D40B4(void*, unsigned char*);
extern "C" void fn_803D54D8(void*, long, void*, void*);
extern "C" void fn_803D5740(void*, long, void*, void*);
extern "C" void fn_803D59A8(void**, long);
extern "C" void fn_803D69A8(void*, long, signed char*);
extern "C" long fn_803D3C6C(void*, void*, unsigned char*, unsigned char*, long, unsigned char*);
extern "C" void fn_803D3F7C(void*, long);
extern "C" void fn_803D4084(void*, long);
extern "C" long fn_803D614C(void);
extern "C" void fn_803D4588(unsigned long*);
extern "C" long fn_803D7CE8(void*);
extern "C" unsigned long fn_803DC734(void);
extern "C" long fn_803D7BE0(unsigned char*, long, long);
extern "C" long fn_803E812C(long, unsigned char*);
extern "C" void fn_803D6A10(void*, long);
extern "C" void fn_803A0C0C(void*, void*, void*);
extern "C" long fn_803D4334(void*, unsigned char*, long, unsigned long*);
extern "C" void fn_803D14E4(void*);
extern "C" void fn_803D14F0(void*);
extern "C" void fn_803D6C38(void*);
extern "C" void fn_803D6BD4(void*);
extern "C" long fn_803B7814(void);
extern "C" long fn_803D6BF4(void*);
extern "C" long fn_803D6C0C(void*);
extern "C" void fn_803D6C4C(void*, void*);
extern "C" void fn_803D6BE4(void*);
extern "C" long fn_803E7D68(long, unsigned char*);
extern "C" long fn_803E7AD8(long, unsigned char*);
extern "C" void fn_803D23CC(long, long*, void*, long);
extern "C" void fn_803D14E4(void*);
extern "C" void fn_803D14F0(void*);
extern "C" long fn_803E812C(long, unsigned char*);
#define VFN(o, off) (((void**)(*(void**)(o)))[(off) / 4])

struct VC { virtual void v0(); virtual long v1(long); };

struct VB {                                          // vtable view: slot k at byte offset 8 + 4k
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void* v8();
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43(void*);
};

extern "C" {
extern "C" void fn_803A0DE0(void*, long);
extern "C" void fn_803D4690(void*, unsigned char*);
extern "C" void fn_803D4654(void*, unsigned char*, long);
extern "C" void fn_803B7EB8(void*, void*);
extern "C" long fn_803B7E8C(void*);
extern "C" void fn_803B7E7C(long*, void*);
extern "C" unsigned long* fn_803B7E68(void*);
extern "C" void fn_803B7E74(void*);
extern "C" void fn_803B7A80(void*, long*, long);
extern "C" void fn_803B7F04(void*);
extern "C" void** fn_803C9F28(void*, long*);
extern "C" long fn_803D7C98(void*, unsigned char*);
extern "C" long fn_803D4C30(char*, unsigned char*);
extern "C" long fn_803D4148(void*, unsigned char*, long);
extern "C" void fn_803D1558(void*, void*, void*);
extern "C" void* fn_803D5B5C(void*);
extern "C" long fn_803CA070(void);
extern "C" void* fn_803CA0D4(void*);
extern "C" void fn_803B7B5C(void*, long*);
extern "C" long fn_803B7A84(void*, long*);
extern "C" void fn_803B7F80(void*, long*, long*);
extern "C" long fn_803D5C30(void*, unsigned long);
extern "C" long fn_803D5CDC(void*, unsigned long);
}

// 0x803D4334: first pass over the 8 records (fn_803E812C test, key byte at +0, fn_803D7CE8 on +4), a range of
// objects built from the last entry of arg3 (fn_803D4084/3F7C), virtual slot 0x28 on each, then fn_803D3C6C per match.
// Returns 1 when every match was handled, 0 when fn_803D3C6C refused.
// NONMATCHING: 90.9% frame layout of the temporaries (logic verified block by block against the asm; the range is {begin, count})
extern "C" long fn_803D4334(void* arg0v, unsigned char* arg1, long arg2, unsigned long* arg3) {
    char* self = (char*)arg0v;
    signed char sp8 = 0;
    fn_803D69A8(arg3, (long)arg3[1], &sp8);
    unsigned char sp18 = 0;
    long var_r24 = 1;
    unsigned char sp14 = *arg1;
    if (fn_803D3C6C(arg0v, arg3, &sp14, arg1, arg2, &sp18) != 0 && sp18 == 0) var_r24 = 0;
    if (var_r24 != 0) return 0;
    char* temp = (char*)arg3[0] + (arg3[1] - 1) * 0x10;
    unsigned char sp20 = 0;
    struct Rng { long* b; unsigned long n; } rng;
    fn_803D4084(&sp20, (long)temp);
    fn_803D3F7C(&rng, (long)(temp + 4));
    void* obj = lbl_8054EB10;
    long r30 = ((long (*)(void*))((*(void***)obj)[11]))(obj);
    unsigned char r29 = 0;
    char* rec = self + 0x5C;
    for (;;) {
        unsigned char sp10 = r29;
        if (fn_803E812C(r30, &sp10) != 0 && *(unsigned char*)rec != *arg1 && fn_803D7CE8(*(void**)(rec + 4)) != 0) {
            long var_r22 = 0;
            long* it = rng.b;
            while (it != rng.b + rng.n) {
                void* tmp = (void*)*it;
                ((void (*)(void*))VFN(tmp, 0x28))(tmp);
                if (fn_803D614C() != 0) {
                    if (fn_803D7CE8(tmp) != 0) var_r22 = 1;
                    break;
                }
                if (*(void**)(rec + 4) == tmp) { it++; continue; }
                break;
            }
            if (var_r22 != 0) {
                sp18 = 0;
                unsigned char spC = *(unsigned char*)rec;
                if (fn_803D3C6C(arg0v, arg3, &spC, &sp20, arg2, &sp18) == 0) {
                    if (&rng != 0) if (&rng != 0) if (&rng != 0) if (&rng != 0) if (&rng != 0) fn_803A0DE0(&rng, 0);
                    return 0;
                }
                if (sp18 != 0) fn_803D4588(arg3);
            }
        }
        rec += 0x3C;
        r29 += 1;
        if (r29 >= 8) {
            if (&rng != 0) if (&rng != 0) if (&rng != 0) if (&rng != 0) if (&rng != 0) fn_803A0DE0(&rng, 0);
            return 1;
        }
    }
}

// 0x803D4588: pop the last 16-byte entry of a {base, count} array and tail-call fn_803A0DE0(entry+4, 0)
extern "C" void fn_803D4588(unsigned long* self) {
    char* base = (char*)self[0];
    unsigned long count = self[1] - 1;
    self[1] = count;
    char* p = base + count * 16;
    if (!p) return;
    p += 4;
    if (!p) return;
    if (!p) return;
    if (!p) return;
    if (!p) return;
    if (!p) return;
    fn_803A0DE0(p, 0);
}

// 0x803D45D0: for each 16-byte entry of the array at arg2 (base, count): fn_803D4690(self, &byte); fn_803D4654(self, entry, 0)
extern "C" void fn_803D45D0(void* self, unsigned long* arr) {
    unsigned char* it = (unsigned char*)arr[0];
    while (it != (unsigned char*)(arr[0] + arr[1] * 16)) {
        unsigned char b = *it;
        fn_803D4690(self, &b);
        fn_803D4654(self, it, 0);
        it += 16;
    }
}

// 0x803D4654: store table[idx] into record+0x60 (record = self + rec[0]*60) and tail-call its virtual slot 42 (+0xB0)
extern "C" void fn_803D4654(void* self0, unsigned char* rec, long idx) {
    char* r = (char*)self0 + (unsigned long)rec[0] * 0x3c;
    unsigned long* tbl = *(unsigned long**)(rec + 4);
    *(unsigned long*)(r + 0x60) = ((unsigned long*)tbl)[idx];
    VB* v = *(VB**)(r + 0x60);
    if (v) v->v42();
}

// 0x803D4690: if rec+0x60 is set: when rec+0x64 is set, build a 0x80 flag byte, query the chain end and call fn_803D1558;
// then v43 on rec+0x60 with the byte at rec+0x5C, and clear rec+0x60
// NONMATCHING: 99.3% self/idx/rec registers swapped (r29/r30/r31 in the original)
extern "C" void fn_803D4690(void* self0, unsigned char* idx0) {
    unsigned char* idx = idx0;
    char* self = (char*)self0;
    char* rec = self + (unsigned long)*idx * 60;
    if (*(void**)(rec + 0x60) != 0) {
        if (*(long*)(rec + 0x64) != 0) {
            struct Tmp { long spC; long pad[2]; long sp18; unsigned char sp1C, sp1D, sp1E; };
            struct Fl { unsigned char a : 1, b : 1, c : 1, d : 1, e : 1, f : 1, g : 1, h : 1; };
            Tmp t;
            fn_803D14F0(&t.spC);
            t.sp18 = 4;
            fn_803D14E4(&t.sp1C);
            fn_803D14E4(&t.sp1D);
            Fl* fl = (Fl*)&t.sp1E;
            unsigned char z = 0;
            fl->a = z;
            fl->c = z;
            fl->d = z;
            fl->e = z;
            fl->f = z;
            fl->g = z;
            fl->h = z;
            fl->a = 1;
            char* end = (char*)fn_803D5B5C(self);
            fn_803D1558(end, end + (unsigned long)*idx * 60 + 0x68, &t.spC);
            if (&t.spC != 0) if (&t.spC != 0) if (&t.spC != 0) if (&t.spC != 0) if (&t.spC != 0) fn_803A0DE0(&t.spC, 0);
        }
        unsigned char sp8 = rec[0x5c];
        VB* v = *(VB**)(rec + 0x60);
        v->v43(&sp8);
        *(void**)(rec + 0x60) = 0;
    }
}

// 0x803D47C8: find the record (stride 0x3C at self+0x5C) matching the key (0xFF = any active one via fn_803DC734),
// push the result of fn_803D7BE0 on a small vector, then run fn_803D4334 and fn_803D45D0 over the temporary list
// NONMATCHING: 91.2% frame layout and one callee-saved register (original saves r24-r31)
struct PVec { long* data; unsigned long size; unsigned long cap; };
extern "C" long fn_803D47C8(void* self0, unsigned char* arg1, long arg2) {
    char* self = (char*)self0;
    unsigned char key = *arg1;
    void* obj = lbl_8054EB10;
    long r27 = ((long (*)(void*))((*(void***)obj)[11]))(obj);
    unsigned char r28 = 0;
    char* rec = self + 0x5C;
    unsigned long found = 0;
    for (;;) {
        unsigned char sp_c = r28;
        if (fn_803E812C(r27, &sp_c) != 0) {
            if (key == 0xFF) {
                long ok = 0;
                if (*(unsigned long*)(rec + 4) != 0 && (fn_803DC734() >> 24) == 0xFF) ok = 1;
                if (ok != 0) {
                    found = *(unsigned long*)(rec + 4);
                    break;
                }
            } else if (*(unsigned char*)rec == key) {
                found = *(unsigned long*)(rec + 4);
                break;
            }
        }
        rec += 0x3C;
        r28 += 1;
        if (r28 >= 8) { found = 0; break; }
    }
    unsigned char sp10 = *arg1;
    long sp14 = fn_803D7BE0(&sp10, (long)found, arg2);
    unsigned char sp28;
    PVec vec;
    fn_803D14E4(&sp28);
    fn_803D14F0(&vec);
    sp28 = *arg1;
    if (vec.size < vec.cap) {
        long n = vec.size + 1;
        vec.size = n;
        vec.data[n - 1] = sp14;
    } else {
        unsigned char z = 0;
        fn_803A0C0C(&vec, &sp14, &z);
    }
    unsigned long sp18[3];
    sp18[0] = 0; sp18[1] = 0; sp18[2] = 0;
    if (fn_803D4334(self, &sp28, arg2, sp18) == 0) {
        if (sp18 != 0) if (sp18 != 0) if (sp18 != 0) fn_803D6A10(sp18, 0);
        if (&vec != 0) if (&vec != 0) if (&vec != 0) if (&vec != 0) if (&vec != 0) fn_803A0DE0(&vec, 0);
        return 0;
    }
    fn_803D45D0(self, sp18);
    if (sp18 != 0) if (sp18 != 0) if (sp18 != 0) fn_803D6A10(sp18, 0);
    if (&vec != 0) if (&vec != 0) if (&vec != 0) if (&vec != 0) if (&vec != 0) fn_803A0DE0(&vec, 0);
    return 1;
}

// 0x803D49D8: r = fn_803D4C30(self, &b); if (fn_803D7C98(&b) == 0) iterate fn_803D6C4C/6BF4/6C0C/6BE4 over self, testing fn_803D7C98 on each; then fn_803D4148(self, arg, r)
// NONMATCHING: 96.9% stack slots and register numbering of self/arg (layout only)
extern "C" void fn_803D49D8(void* self0, unsigned char* arg) {
    char* self = (char*)self0;
    unsigned char b14 = *arg;
    long r30 = fn_803D4C30(self, &b14);
    unsigned char b10 = *arg;
    if (fn_803D7C98((void*)r30, &b10) == 0) {
        unsigned char v31 = *arg;
        char it[8];
        fn_803D6C4C(it, self);
        goto cond;
    body:
        r30 = fn_803D6BF4(it);
        unsigned char v8 = v31;
        if (fn_803D7C98((void*)r30, &v8) != 0) goto done;
        fn_803D6BE4(it);
    cond:
        if (fn_803D6C0C(it) == 0) goto body;
        r30 = 0;
    done:;
    }
    unsigned char c = *arg;
    fn_803D4148(self, &c, r30);
}

// 0x803D4AB4: bit loop over the byte at arg: for each set bit i, r = fn_803D4C30(self, i), iterate the list (fn_803D6C4C/6BF4/6C0C/6BE4)
// with fn_803D7C98 and fn_803D4148(self, i, r); set or clear bit i of the result by the return value. Returns acc << 24.
// NONMATCHING: 74.8% bit mask computed in a register (original recomputes it per path)
extern "C" unsigned long fn_803D4AB4(void* self0, unsigned char* arg) {
    char* self = (char*)self0;
    unsigned char acc = 0;
    unsigned long one = 1;
    for (unsigned long i = 0; i < 8; i++) {
        unsigned char bit = (unsigned char)i;
        if ((*arg & (one << bit)) != 0) {
            unsigned char b12 = bit;
            long r24 = fn_803D4C30(self, &b12);
            unsigned char b10 = bit;
            if (fn_803D7C98((void*)r24, &b10) == 0) {
                unsigned char r26 = bit;
                char it[8];
                fn_803D6C4C(it, self);
                while (fn_803D6C0C(it) == 0) {
                    r24 = fn_803D6BF4(it);
                    unsigned char v8 = r26;
                    if (fn_803D7C98((void*)r24, &v8) != 0) goto done;
                    fn_803D6BE4(it);
                }
                r24 = 0;
            done:;
            }
            unsigned char b14 = bit;
            if (fn_803D4148(self, &b14, r24) != 0) acc = (unsigned char)(acc | (one << (unsigned char)i));
            else acc = (unsigned char)(acc & ~(one << (unsigned char)i));
        }
    }
    return (unsigned long)acc << 24;
}

// 0x803D4BE4 / 0x803D4C30: clamp a byte (0xFF -> 8), key = v*5+4, forward to a sub-object call
extern "C" void fn_803D4BE4(char* self, unsigned char* arg) {
    unsigned char v = *arg;
    unsigned char w = v;
    if (w == 0xFF) w = 8;
    long key = (unsigned char)w * 5 + 4;
    fn_803B7B5C(self + 0x23C, &key);
}
extern "C" long fn_803D4C30(char* self, unsigned char* arg) {
    unsigned char v = *arg;
    unsigned char w = v;
    if (w == 0xFF) w = 8;
    long key = (unsigned char)w * 5 + 4;
    return fn_803B7A84(self + 0x23C, &key);
}

// 0x803D4C7C: walk the list at self+0x240 (fn_803B7E8C/7E7C/7E68/7E74); each entry calls fn_803C9F28 + slot 1 of the
// result and stores a byte-derived key with fn_803B7A80; ok = 0 when a lookup fails. Returns ok.
// NONMATCHING: 92.1% reconstruction, layout differs
extern "C" long fn_803D4C7C(void* self0, long unused) {
    char* self = (char*)self0;
    long ok = 1;
    char it[8];
    fn_803B7EB8(it, self + 0x240);
    long lbl = lbl_80551190;
    while (fn_803B7E8C(it) == 0) {
        long v10;
        fn_803B7E7C(&v10, it);
        long r28 = 0;
        if (v10 != 0) {
            long spC = v10;
            void** t = fn_803C9F28(self, &spC);
            if (t != 0) r28 = ((VC*)*t)->v1(lbl);
            else r28 = 0;
            if (r28 == 0) ok = 0;
        }
        unsigned long* q = fn_803B7E68(it);
        unsigned char b;
        if (*q >= 0x28) b = 0xFF;
        else b = (unsigned char)(*q / 5);
        if (b == 0xFF) b = 8;
        long key = b * 5 + 4;
        fn_803B7A80(self + 0x23C, &key, r28);
        fn_803B7E74(it);
    }
    fn_803B7F04(self + 0x23C);
    return ok;
}

// 0x803D4DA8: as fn_803D4C30 with a second long argument passed by pointer
// NONMATCHING: 99.8% register order of the key temporary (the original keeps the key in r0 before the store)
extern "C" void fn_803D4DA8(char* self, unsigned char* arg, long* arg2) {
    long k2 = *arg2;
    unsigned char v = *arg;
    unsigned char w = v;
    if (w == 0xFF) w = 8;
    long key = (unsigned char)w * 5 + 4;
    fn_803B7F80(self + 0x23C, &key, &k2);
}

// 0x803D4E00: walk the list at self (fn_803D6C4C/6C0C/6BF4/6BD4); a matching entry with a virtual test (slot 0x50)
// and fn_803D7C98 gives a result (slot 0xC) and a recursive search with the offset (fn_803B7814); returns the entry or 0
// NONMATCHING: 84.9% register/frame layout (logic verified against the asm)
extern "C" void* fn_803D4E00(void* self0, short* arg1, unsigned char* arg2) {
    char* self = (char*)self0;
    char it[8];
    fn_803D6C4C(it, self);
    void* r30 = 0;
    fn_803D6C38(it);
    long r31 = lbl_80551058;
    while (fn_803D6C0C(it) == 0) {
        char* t = (char*)fn_803D6BF4(it);
        void* x = *(void**)(t + 0x14);
        if (x != 0 && ((long (*)(void*, void*))VFN(x, 0x50))(x, arg1) != 0) {
            unsigned char spC = *arg2;
            if (fn_803D7C98(t, &spC) != 0) {
                void* x2 = *(void**)(t + 0x14);
                long v = (x2 != 0) ? ((long (*)(void*, long))VFN(x2, 0xc))(x2, r31) : 0;
                if (v == 0) return t;
                long r28 = fn_803B7814();
                short sp10 = 0, sp12 = 0;
                void* M = *(void**)((char*)*(void**)(t + 0x14) + 8);
                ((void (*)(void*, void*))VFN(M, 0x50))(M, &sp10);
                sp10 = (short)(arg1[0] - sp10);
                sp12 = (short)(arg1[1] - sp12);
                long r24 = 0;
                if (r28 != 0) {
                    unsigned char sp8 = *arg2;
                    if (fn_803D4E00((void*)r28, &sp10, &sp8) != 0) r24 = 1;
                }
                if (r24) return t;
                if (r30 == 0) r30 = t;
            }
        }
        fn_803D6BD4(it);
    }
    return r30;
}

// 0x803D4FA4: if (fn_803CA070() == 0 && self->byte+0x58 == 0) add a 2-short offset from fn_803CA0D4(self) into out
extern "C" void fn_803D4FA4(char* self, short* out) {
    if (fn_803CA070() == 0 && *(unsigned char*)(self + 0x58) == 0) {
        short* t = (short*)fn_803CA0D4(self);
        short ty = t[2];
        out[0] = (short)(out[0] + t[0]);
        out[1] = (short)(out[1] + ty);
    }
}

// 0x803D5020: apply one change record (arg2: flags at +0x12, index at +0x10/+0x11, value at +0xC) to the list in arg3
// (bit 5: fn_803D47C8; bit 3: push + range insert; bit 4: store the value at arg0+key*0x3C+0x64; bit 1: fn_803D1558 on the
// record's +0x68 slot; bit 0: fn_803D1CD4 on +0x80; bit 2: fn_803D59A8). Returns 1.
// NONMATCHING: 57.6% logic NOT fully verified (m2c-based; 1208-byte original with a 0x100 frame, several branches and temporaries still differ)
extern "C" long fn_803D5020(void* arg0, long arg1, void* arg2, void* arg3, unsigned char* arg4, void* arg5, long arg6) {
    unsigned char* r2 = (unsigned char*)arg2;
    unsigned char* o3 = (unsigned char*)arg3;
    unsigned char fl = r2[0x12];
    if (((fl >> 5) & 1) != 0) {
        unsigned char sp18 = *arg4;
        if (fn_803D47C8(arg0, &sp18, *(long*)(r2 + 0xC)) == 0) {
            *(long*)(o3 + 0xC) = *(long*)(r2 + 0xC);
            o3[0x12] = (unsigned char)(o3[0x12] | 0x20);
        }
    } else if (((fl >> 3) & 1) != 0) {
        unsigned char sp14 = *arg4;
        if (fn_803D7C98((void*)arg1, &sp14) != 0) {
            PVec* vec = (PVec*)arg3;
            long sp1C = arg1;
            if (vec->size < vec->cap) {
                vec->size = vec->size + 1;
                vec->data[vec->size - 1] = sp1C;
            } else {
                unsigned char z = 0;
                fn_803A0C0C(arg3, &sp1C, &z);
            }
            long* first = *(long**)(r2 + 0);
            long* last = first + *(unsigned long*)(r2 + 4);
            long sp58 = (long)first;
            long sp64 = (long)last;
            fn_803D54D8(arg3, (long)(vec->data + vec->size), &sp58, &sp64);
            if (*(long*)((char*)arg0 + 0x54) == 0) {
                long spA4[3];
                unsigned char spA0;
                fn_803D14E4(&spA0);
                fn_803D14F0(spA4);
                spA0 = *arg4;
                long spA8 = 0;
                long sp40 = (long)vec->data;
                long sp4C = (long)(vec->data + vec->size);
                unsigned char spC = 0;
                fn_803D5740(spA4, (long)(spA4[0] + spA8 * 4), &sp40, &sp4C);
                fn_803D40B4(arg0, &spA0);
                if (spA4 != 0) fn_803A0DE0(spA4, 0);
            } else {
                o3[0x12] = (unsigned char)(o3[0x12] | 8);
            }
        }
    }
    unsigned char fl2 = r2[0x12];
    if (((fl2 >> 4) & 1) != 0) {
        char* rec = (char*)arg0 + (*arg4) * 0x3C;
        if (((fl2 >> 6) & 1) != 0) {
            *(long*)(rec + 0x64) = arg1;
            *(long*)(rec + 0x68) = *(long*)arg5;
            *(unsigned short*)(rec + 0x6C) = *(unsigned short*)((char*)arg5 + 4);
            rec[0x6E] = ((unsigned char*)arg5)[6];
            *(long*)(rec + 0x70) = *(long*)((char*)arg5 + 8);
            *(long*)(rec + 0x74) = *(long*)((char*)arg5 + 0xC);
            o3[0x12] = (unsigned char)(o3[0x12] | 0x40 | 0x10);
        } else {
            *(long*)(rec + 0x64) = 0;
            o3[0x12] = (unsigned char)((o3[0x12] & ~0x40) | 0x10);
        }
    }
    if (((r2[0x12] >> 1) & 1) != 0) {
        void* list = fn_803D5B5C(arg0);
        unsigned char idx = r2[0x10];
        long spC4 = 0;
        fn_803D14F0(&spC4);
        fn_803D1558(list, (char*)list + idx * 0x3C + 0x68, &spC4);
        if (&spC4 != 0) fn_803A0DE0(&spC4, 0);
    }
    if ((r2[0x12] & 1) != 0) {
        void* list = fn_803D5B5C(arg0);
        unsigned char idx = r2[0x11];
        long spB0 = 0;
        fn_803D14F0(&spB0);
        fn_803D1CD4(list, (char*)list + idx * 0x3C + 0x80, &spB0);
        if (&spB0 != 0) fn_803A0DE0(&spB0, 0);
    }
    if (((r2[0x12] >> 2) & 1) != 0) {
        fn_803D59A8((void**)arg0, arg6);
    }
    return 1;
}

// 0x803D54D8: MSL-style vector range insert (pos = arg1, range = [*arg2, *arg3)) over the 3-word vector arg0;
// reallocates through fn_803A11A0/fn_803A1278 and frees the old block with fn_803A0E7C when it grows
// NONMATCHING: 0.0% logic NOT verified: the original vector is {begin, end, cap} pointers, this model uses {data, size, cap}
extern "C" void fn_803D54D8(void* arg0, long arg1, void* arg2, void* arg3) {
    struct PV { long* data; unsigned long size; unsigned long cap; };
    PV* v = (PV*)arg0;
    long* first = *(long**)arg2;
    long* last = *(long**)arg3;
    long n = (long)(last - first);
    if (n != 0) {
        if ((unsigned long)n > v->cap || v->size > v->cap - (unsigned long)n) {
            fn_803A11A0(arg0, (long)(v->size + n) - (long)v->cap);
            long* oldp = v->data;
            unsigned long oldcap = v->cap;
            long idx = (long)((char*)arg1 - (char*)oldp) / 4;
            long newcap = fn_803A11A0(arg0, (long)(v->size + n) - (long)oldcap);
            signed char sp8 = 0;
            fn_803A1278(arg0, newcap, &sp8);
            long* dst = v->data + idx;
            long* src = first;
            while (src != last) {
                *dst = *src;
                src++;
                dst++;
            }
            fn_803A0E7C(arg0, oldp, idx, n, oldcap);
        } else {
            long* pos = (long*)arg1;
            long* end = v->data + v->size;
            long tail = (long)(end - pos);
            for (long k = tail - 1; k >= 0; k--) pos[n + k] = pos[k];
            v->size = v->size + (unsigned long)n;
            long* src = first;
            long* d2 = pos;
            while (src != last) {
                *d2 = *src;
                src++;
                d2++;
            }
        }
    }
}

// 0x803D5740: MSL-style vector range insert (pos = arg1, range = [*arg2, *arg3)) over the 3-word vector arg0;
// reallocates through fn_803A11A0/fn_803A1278 and frees the old block with fn_803A0E7C when it grows
// NONMATCHING: 0.0% logic NOT verified: the original vector is {begin, end, cap} pointers, this model uses {data, size, cap}
extern "C" void fn_803D5740(void* arg0, long arg1, void* arg2, void* arg3) {
    struct PV { long* data; unsigned long size; unsigned long cap; };
    PV* v = (PV*)arg0;
    long* first = *(long**)arg2;
    long* last = *(long**)arg3;
    long n = (long)(last - first);
    if (n != 0) {
        if ((unsigned long)n > v->cap || v->size > v->cap - (unsigned long)n) {
            fn_803A11A0(arg0, (long)(v->size + n) - (long)v->cap);
            long* oldp = v->data;
            unsigned long oldcap = v->cap;
            long idx = (long)((char*)arg1 - (char*)oldp) / 4;
            long newcap = fn_803A11A0(arg0, (long)(v->size + n) - (long)oldcap);
            signed char sp8 = 0;
            fn_803A1278(arg0, newcap, &sp8);
            long* dst = v->data + idx;
            long* src = first;
            while (src != last) {
                *dst = *src;
                src++;
                dst++;
            }
            fn_803A0E7C(arg0, oldp, idx, n, oldcap);
        } else {
            long* pos = (long*)arg1;
            long* end = v->data + v->size;
            long tail = (long)(end - pos);
            for (long k = tail - 1; k >= 0; k--) pos[n + k] = pos[k];
            v->size = v->size + (unsigned long)n;
            long* src = first;
            long* d2 = pos;
            while (src != last) {
                *d2 = *src;
                src++;
                d2++;
            }
        }
    }
}

// 0x803D59A8: for each of 8 records (fn_803E7D68 test), build a key from fn_803E7AD8 minus the object's (+0x4C, +0x50)
// offsets and call fn_803D23CC(list, key, &tmp, 1); then fn_803A0DE0 on the temporary
// NONMATCHING: 91.8% frame/register layout of the key struct and the temporary (logic verified)
extern "C" void fn_803D59A8(void** arg0, long arg1) {
    void* obj = lbl_8054EB10;
    long r28 = ((long (*)(void*))((*(void***)obj)[11]))(obj);
    long r27 = (long)fn_803D5B5C(arg0);
    unsigned char i = 0;
    do {
        unsigned char b = i;
        if (fn_803E7D68(r28, &b) != 0) {
            struct Tmp59 { long spC; long pad[2]; long sp18; unsigned char sp1C, sp1D, sp1E; };
            struct Fl59 { unsigned char a : 1, b : 1, c : 1, d : 1, e : 1, f : 1, g : 1, h : 1; };
            struct KeyS59 { long a; short x; short y; unsigned char c; unsigned char p[3]; long d; };
            Tmp59 t;
            KeyS59 key;
            fn_803D14F0(&t.spC);
            t.sp18 = 4;
            fn_803D14E4(&t.sp1C);
            fn_803D14E4(&t.sp1D);
            Fl59* fl = (Fl59*)&t.sp1E;
            unsigned char z = 0;
            fl->a = z;
            fl->c = z;
            fl->d = z;
            fl->e = z;
            fl->f = z;
            fl->g = z;
            fl->h = z;
            unsigned char sp8 = i;
            long sp10 = fn_803E7AD8(r28, &sp8);
            key.a = 0;
            key.x = ((short*)&sp10)[0];
            key.y = ((short*)&sp10)[1];
            key.c = i;
            key.d = arg1;
            void* temp = ((void* (*)(void*))((*(void***)arg0)[10]))(arg0);
            short xv = key.x;
            short yv = key.y;
            short nx = (short)(xv - ((short (*)(void*))((*(void***)temp)[19]))(temp));
            short ny = (short)(yv - ((short (*)(void*))((*(void***)temp)[20]))(temp));
            key.x = nx;
            key.y = ny;
            fn_803D23CC(r27, (long*)&key, &t, 1);
            if (&t != 0) if (&t != 0) if (&t != 0) if (&t != 0) if (&t != 0) fn_803A0DE0(&t, 0);
        }
        i += 1;
    } while (i < 8);
}

// 0x803D5B5C: follow the chain at +0x54, calling virtual slot 8 on each link until it is null; returns the last link

extern "C" void* fn_803D5B5C(void* self0) {
    char* p = (char*)self0;
    for (;;) {
        VB* t = *(VB**)(p + 0x54);
        if (t) {
            p = (char*)t->v8();
        } else {
            return p;
        }
    }
}

// 0x803D5B9C: 1 if both status bytes of (arg1,arg2) are 8 (arg2 record, its +0xC must be <= 1)
extern "C" long fn_803D5B9C(long a, long b, unsigned long* rec) {
    if (rec != 0 && rec[3] > 1) return 0;
    long r = 0;
    if (((unsigned long)fn_803D5C30((void*)a, b) >> 0x18) == 8 && ((unsigned long)fn_803D5CDC((void*)a, b) >> 0x18) == 8) r = 1;
    return r;
}

// 0x803D5C30: among the 8 records (stride 0x3C) at self+0x5C, the first with fn_803E812C(index) != 0 and +8 == key
// returns record[0] << 24, else 0x08000000. Index test uses the object at lbl_8054EB10 (slot +0x2C).
// NONMATCHING: 99.8% vtable load register (r4 instead of r12)
extern "C" long fn_803D5C30(void* self0, unsigned long key) {
    char* rec = (char*)self0;
    void* obj = lbl_8054EB10;
    long r30 = ((long (*)(void*))((*(void***)obj)[11]))(obj);
    unsigned long idx = 0;
    rec += 0x5C;
    for (;;) {
        unsigned char sp8 = (unsigned char)idx;
        if (fn_803E812C(r30, &sp8) != 0 && *(unsigned long*)(rec + 8) == key) {
            return (long)(*(unsigned char*)rec) << 24;
        }
        rec += 0x3C;
        idx += 1;
        if (idx >= 8) return 0x08000000;
    }
}

// 0x803D5CDC: as fn_803D5C30 with the key compared at record +0x20
// NONMATCHING: 99.8% vtable load register (r4 instead of r12)
extern "C" long fn_803D5CDC(void* self0, unsigned long key) {
    char* rec = (char*)self0;
    void* obj = lbl_8054EB10;
    long r30 = ((long (*)(void*))((*(void***)obj)[11]))(obj);
    unsigned long idx = 0;
    rec += 0x5C;
    for (;;) {
        unsigned char sp8 = (unsigned char)idx;
        if (fn_803E812C(r30, &sp8) != 0 && *(unsigned long*)(rec + 0x20) == key) {
            return (long)(*(unsigned char*)rec) << 24;
        }
        rec += 0x3C;
        idx += 1;
        if (idx >= 8) return 0x08000000;
    }
}

// 0x803D5D88: find the entry for key (arg1 + the offset of the record at arg0+0x58 test) with fn_803D4E00, compare with the
// record's cached pointers (+0x78 / +0x7C), and replace the cache: virtual slot 0xA8 on the old object, slot 0xA4 on the new one
// NONMATCHING: 89.4% key/temporary placement in the frame (logic verified against the asm)
struct KeyS { long a; short x; short y; unsigned char c; unsigned char p[3]; long d; };
extern "C" void fn_803D5D88(void* arg0, short* arg1, unsigned char* arg2, long arg3) {
    char* rec = (char*)arg0 + (*arg2) * 0x3C;
    short spC = arg1[0];
    short spE = arg1[1];
    if (fn_803CA070() == 0 && *(long*)((char*)arg0 + 0x58) == 0) {
        short* t = (short*)fn_803CA0D4(arg0);
        spC = (short)(spC + t[0]);
        spE = (short)(spE + t[2]);
    }
    unsigned char sp8 = *arg2;
    void* r = fn_803D4E00(arg0, &spC, &sp8);
    void* var30 = r;
    if (*(void**)(rec + 0x7C) != 0 && r != *(void**)(rec + 0x7C)) var30 = 0;
    void* temp4 = *(void**)(rec + 0x78);
    if (var30 != temp4) {
        KeyS key;
        key.a = 0;
        key.x = spC;
        key.y = spE;
        key.c = *arg2;
        key.d = arg3;
        if (temp4 != 0) {
            struct Tmp5D { long spC; long pad[2]; long sp18; unsigned char sp1C, sp1D, sp1E; };
            struct Fl5D { unsigned char a : 1, b : 1, c : 1, d : 1, e : 1, f : 1, g : 1, h : 1; };
            Tmp5D t;
            fn_803D14F0(&t.spC);
            t.sp18 = 4;
            fn_803D14E4(&t.sp1C);
            fn_803D14E4(&t.sp1D);
            Fl5D* fl = (Fl5D*)&t.sp1E;
            unsigned char z = 0;
            fl->a = z;
            fl->c = z;
            fl->d = z;
            fl->e = z;
            fl->f = z;
            fl->g = z;
            fl->h = z;
            ((void (*)(void*, void*, void*))VFN(temp4, 0xA8))(temp4, &key, &t);
            if (&t != 0) if (&t != 0) if (&t != 0) if (&t != 0) if (&t != 0) fn_803A0DE0(&t, 0);
        }
        *(void**)(rec + 0x78) = var30;
        if (var30 != 0) {
            struct Tmp5D2 { long spC; long pad[2]; long sp18; unsigned char sp1C, sp1D, sp1E; };
            struct Fl5D2 { unsigned char a : 1, b : 1, c : 1, d : 1, e : 1, f : 1, g : 1, h : 1; };
            Tmp5D2 t;
            fn_803D14F0(&t.spC);
            t.sp18 = 4;
            fn_803D14E4(&t.sp1C);
            fn_803D14E4(&t.sp1D);
            Fl5D2* fl = (Fl5D2*)&t.sp1E;
            unsigned char z = 0;
            fl->a = z;
            fl->c = z;
            fl->d = z;
            fl->e = z;
            fl->f = z;
            fl->g = z;
            fl->h = z;
            ((void (*)(void*, void*, void*))VFN(var30, 0xA4))(var30, &key, &t);
            if (&t != 0) if (&t != 0) if (&t != 0) if (&t != 0) if (&t != 0) fn_803A0DE0(&t, 0);
        }
    }
}
#pragma dont_inline off
