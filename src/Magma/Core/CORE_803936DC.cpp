#include "mgm_mode_core.h"
// Magma core, packet D0569 (0x803936DC-0x80394438): stubs returning 0, class-id query helpers (QueryInterface
// style: each id is a separate statement, returns self on a hit), the string insert/replace worker (fn_80393778)
// and the next string/vector helpers. Flags mode: core (-O4,s, peephole, scheduling).
// lbl_8054DA18 = Magma new hook (size, flags), lbl_8054DA1C = Magma delete hook (ptr).

extern "C" {
void* fn_80393444(void* self, unsigned long id);
void fn_803933D8(void* self);
}

extern void (*lbl_8054DA1C)(void*);
extern unsigned long lbl_80550F20, lbl_80551370, lbl_80551150, lbl_80550FC0, lbl_80550FA8;

extern "C" {
void* fn_803936DC(void) { return 0; }
void* fn_803936E4(void) { return 0; }
void* fn_803936EC(void) { return 0; }
void* fn_803936F4(void) { return 0; }
void* fn_803936FC(void) { return 0; }

void fn_80393704(void) {}

void* fn_80393708(void* self, unsigned long id) {
    if (id == lbl_80550F20) return self;
    if (id == lbl_80551370) return self;
    return fn_80393444(self, id);
}

void* fn_8039372C(void* self, unsigned long id) {
    if (id == lbl_80550F20) return self;
    if (id == lbl_80551370) return self;
    if (id == lbl_80551150) return self;
    if (id == lbl_80550FC0) return self;
    if (id == lbl_80550FA8) return self;
    return 0;
}

void* fn_80393770(void) { return (void*)lbl_80550F20; }
}

extern char lbl_80447AB0[];
extern char lbl_80447828[];
extern char lbl_80447A40[];
extern "C" void fn_80175DB4(char* p, unsigned long a, ...);
extern "C" void fn_803E5B94(void* entry, void* obj, unsigned long a5, signed char a6);
extern char lbl_80496778[];
extern char lbl_80496830[];

extern "C" {
void* fn_8039F97C(void* self);
void* fn_8039F9C0(void* self, short del);
void fn_800D196C(const char*, ...);
void fn_803E5EB0(void* obj, long a4, signed char a5, long a6);
void fn_80404504(unsigned long* out, char* s);
unsigned long fn_80394094(void* self, unsigned long key);
void* fn_8039436C(void* self, char* name);
void* fn_803943A8(void* self, unsigned long v);
}

struct StrLong { unsigned long heap : 1; unsigned long cap : 31; unsigned long len; char* data; };
struct StrShort { unsigned char heap : 1; unsigned char len : 7; char buf[11]; };
union Str { StrLong l; StrShort s; };

// NONMATCHING: 96.8% register allocation (one callee-saved register fewer); logic verified
// 0x80393778: basic_string replace worker (pos, n1, [first,last)); the copy of a range that overlaps the string
// goes through a temporary string and a recursive call. Layout: word 0 bit 31 = heap flag, capacity in bits 0-30,
// word 1 = length, word 2 = heap pointer; inline form: byte 0 bits 0-6 = length, data at +1, capacity 0xB.
extern char __files[];
extern char lbl_804477D0[];
extern char lbl_804477EC[];
extern unsigned char lbl_8054D7D0, lbl_8054D7D1;
extern void (*lbl_8054DA1C)(void*);
extern void* (*lbl_8054DA18)(unsigned long, long);
extern "C" {
int fprintf(void* stream, const char* fmt, ...);
void abort(void);
void* memcpy(void* d, const void* s, unsigned long n);
void* memmove(void* d, const void* s, unsigned long n);
void fn_8038F8CC(void* s, long del);
}
extern "C" void* fn_80393778(void* self, long pos, unsigned long cnt, const char* first, const char* last, unsigned char* c) {
    Str* str = (Str*)self;
    unsigned long tail;
    unsigned long newlen;
    char* data;
    unsigned long cur;
    unsigned long cap;
    unsigned long n2;
    unsigned long heap = str->l.heap;
    unsigned long n1;
    unsigned long rem;
    unsigned long tw;
    unsigned long lw;
    if (heap == 0) {
        data = str->s.buf;
        cap = 0xB;
        cur = str->s.len;
    } else {
        data = str->l.data;
        cap = str->l.cap;
        cur = str->l.len;
    }
    if ((unsigned long)pos > cur) {
        fprintf((char*)__files + 0xA0, lbl_804477D0);
        abort();
    }
    rem = cur - pos;
    const unsigned long& mn = (rem < cnt) ? rem : cnt;
    n2 = (unsigned long)(last - first);
    n1 = mn;
    if (n2 > 0x7FFFFFFE || (newlen = cur - n1) > 0x7FFFFFFE - n2) {
        fprintf((char*)__files + 0xA0, lbl_804477EC);
        abort();
    }
    newlen = n2 + newlen;
    tail = cur - (pos + n1);
    if (newlen >= cap) {
        unsigned long newcap = (cap + 15) & ~15UL;
        char* p;
        while (newcap < newlen + 1) newcap = ((newcap << 1) + 15) & ~15UL;
        p = (char*)lbl_8054DA18(newcap, 0);
        if (pos != 0) memcpy(p, data, pos);
        memmove(p + pos, first, n2);
        if (tail != 0) memcpy(p + pos + n2, data + pos + n1, tail);
        p[newlen] = (char)lbl_8054D7D0;
        if (heap != 0) lbl_8054DA1C(data);
        else str->l.heap = 1;
        str->l.data = p;
        str->l.len = newlen;
        str->l.cap = newcap;
        return self;
    }
    {
        char tmp[12];
        fn_803933D8(tmp);
        if (tail != 0 && (unsigned long)(data + pos + n2) < (unsigned long)last && (unsigned long)last <= (unsigned long)(data + cur)) {
            unsigned long tl;
            if (((unsigned long*)tmp)[0] >> 31 == 0) tl = tmp[0] & 0x7F;
            else tl = ((unsigned long*)tmp)[1];
            *(unsigned char*)&tw = *(unsigned char*)&lw;
            fn_80393778(tmp, 0, tl, first, last, (unsigned char*)&tw);
            if (((unsigned long*)tmp)[0] >> 31) first = (const char*)((unsigned long*)tmp)[2];
            else first = tmp + 1;
        }
        if (tail != 0) memmove(data + pos + n2, data + pos + n1, tail);
        memmove(data + pos, first, n2);
        data[newlen] = (char)lbl_8054D7D1;
        if (heap == 0) {
            str->s.len = newlen;
        } else {
            str->l.len = newlen;
        }
        fn_8038F8CC(tmp, -1);
    }
    return self;
}

// 0x80393A24: constructor (base ctor, then vtable store)
extern "C" void* fn_80393A24(void* self) {
    fn_8039F97C(self);
    ((void**)self)[0] = lbl_80496778;
    return self;
}

// 0x80393A60: scalar deleting destructor (long del)
extern "C" void* fn_80393A60(void* self, long del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

extern char lbl_80447808[];
extern char lbl_80447814[];
extern "C" {
void* memset(void* d, int c, unsigned long n);
void* fn_80393470(void* self, const char* s);
void fn_80405A9C(void* self, void* s, long* out);
void fn_80406088(void* self, void* s, unsigned char* out);
void fn_8038F8CC(void* s, long del);
}
class ViD { public: void CallCallback(unsigned long id, void* data); };
extern ViD* lbl_8054DD84;

// 0x80393AC0: builds two 12-byte strings, queries the owner through fn_80405A9C / fn_80406088, then sends a
// 0x8C-byte record through the ViD callback (kind 0x19FFFF)
extern "C" long fn_80393AC0(void* self) {
    unsigned char ev[0x8c];
    long c = -1;
    unsigned char b = 0;
    char s1[12];
    char s2[12];
    memset(ev, 0, 0x8c);
    fn_80393470(s1, lbl_80447808);
    fn_80405A9C(self, s1, &c);
    fn_8038F8CC(s1, 0);
    fn_80393470(s2, lbl_80447814);
    fn_80406088(self, s2, &b);
    fn_8038F8CC(s2, 0);
    ((unsigned long*)ev)[1] = 1;
    ((unsigned long*)ev)[2] = c;
    ((unsigned long*)ev)[3] = b;
    lbl_8054DD84->CallCallback(0x19FFFF, ev);
    return 1;
}

// 0x80393B90: constructor (base ctor, then vtable store)
extern "C" void* fn_80393B90(void* self) {
    fn_8039F97C(self);
    ((void**)self)[0] = lbl_80496830;
    return self;
}

// 0x80393BCC: scalar deleting destructor (long del)
extern "C" void* fn_80393BCC(void* self, long del) {
    if (self) {
        fn_8039F9C0(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// NONMATCHING: 97.9% stack slots of the temporary strings
// 0x80393C2C: fills a payload of 0x8C bytes from five registrations (fn_80405A9C with names at 0x0/0xC/0x18/0x24/0x30 of
// lbl_80447828) and twenty more (fn_80405B9C), then sends it through the ViD callback (kind 0x19FFFF).
#define STR_CALL(fn_, off_, out_) do { char s_[12]; fn_80393470(s_, base + (off_)); fn_((void*)self, (void*)s_, (out_)); fn_8038F8CC(s_, 0); } while (0)
extern "C" void fn_80405B9C(void* self, void* s, long* out);
extern "C" long fn_80393C2C(void* self) {
    unsigned char payload[0x8c];
    char* base = lbl_80447828;
    long o8, oC, o10, o14, o18;
    long ob[20];
    memset(payload, 0, 0x8c);
    STR_CALL(fn_80405A9C, 0x0, &o18);
    STR_CALL(fn_80405A9C, 0xc, &o14);
    STR_CALL(fn_80405A9C, 0x18, &o10);
    STR_CALL(fn_80405A9C, 0x24, &oC);
    STR_CALL(fn_80405A9C, 0x30, &o8);
    ((long*)payload)[0] = o18;
    ((long*)payload)[1] = o14;
    ((long*)payload)[2] = o10;
    ((long*)payload)[3] = oC;
    ((long*)payload)[4] = o8;
    STR_CALL(fn_80405B9C, 0x3c, &ob[0]);
    STR_CALL(fn_80405B9C, 0x4c, &ob[1]);
    STR_CALL(fn_80405B9C, 0x5c, &ob[2]);
    STR_CALL(fn_80405B9C, 0x6c, &ob[3]);
    STR_CALL(fn_80405B9C, 0x7c, &ob[4]);
    STR_CALL(fn_80405B9C, 0x8c, &ob[5]);
    STR_CALL(fn_80405B9C, 0xa0, &ob[6]);
    STR_CALL(fn_80405B9C, 0xb4, &ob[7]);
    STR_CALL(fn_80405B9C, 0xc8, &ob[8]);
    STR_CALL(fn_80405B9C, 0xdc, &ob[9]);
    STR_CALL(fn_80405B9C, 0xf0, &ob[10]);
    STR_CALL(fn_80405B9C, 0x104, &ob[11]);
    STR_CALL(fn_80405B9C, 0x118, &ob[12]);
    STR_CALL(fn_80405B9C, 0x12c, &ob[13]);
    STR_CALL(fn_80405B9C, 0x140, &ob[14]);
    STR_CALL(fn_80405B9C, 0x154, &ob[15]);
    STR_CALL(fn_80405B9C, 0x168, &ob[16]);
    STR_CALL(fn_80405B9C, 0x17c, &ob[17]);
    STR_CALL(fn_80405B9C, 0x190, &ob[18]);
    STR_CALL(fn_80405B9C, 0x1a4, &ob[19]);
    lbl_8054DD84->CallCallback(0x19FFFF, payload);
    return 1;
}

// 0x80394094: finds the key in the 5-entry table at 0x1dc (returns its index); otherwise stores it in the first
// free (-1) slot; if the table is full, reports through fn_800D196C and returns -1
extern "C" {
int fn_8003C908(char* buf, unsigned long n, const char* fmt, ...);
}
extern "C" unsigned long fn_80394094(void* self, unsigned long key) {
    unsigned long first = 0xFFFFFFFF;
    long i;
    for (i = 0; i < 5; i++) {
        unsigned long v = *(unsigned long*)((char*)self + 0x1dc + i * 4);
        if (key == v) return i;
        if (v == 0xFFFFFFFF && first == 0xFFFFFFFF) first = i;
    }
    if (first != 0xFFFFFFFF) {
        *(unsigned long*)((char*)self + 0x1dc + first * 4) = key;
        return first;
    }
    {
        char buf[0x100];
        fn_8003C908(buf, 0x100, lbl_80447A40, key, 5);
        fn_800D196C(buf);
    }
    return 0xFFFFFFFF;
}

// 0x80394154: stores the result of fn_80394094 into word 0x1f0 unless it is -1
extern "C" void fn_80394154(void* self, unsigned long key) {
    unsigned long v = fn_80394094(self, key);
    if (v != 0xFFFFFFFF) *(unsigned long*)((char*)self + 0x1f0) = v;
}

// 0x80394190: item at index [0x1f0] of the 0x1dc table
extern "C" void* fn_80394190(void* self) {
    unsigned long idx = *(unsigned long*)((char*)self + 0x1f0);
    return *(void**)((char*)self + (idx << 2) + 0x1dc);
}

// 0x803941A4: item at index [0x1f0] of the 0x1c8 table
extern "C" void* fn_803941A4(void* self) {
    unsigned long idx = *(unsigned long*)((char*)self + 0x1f0);
    return *(void**)((char*)self + (idx << 2) + 0x1c8);
}

// 0x803941B8: if the flag at 0x148 is set, reports; else looks up the entry (fn_8039436C), then either reports
// (flag at +0x58) or forwards to the table entry through fn_803E5B94
extern "C" void fn_803941B8(void* self, unsigned long a4, unsigned long a5, signed char a6) {
    char* base = lbl_80447A40;
    if (*(unsigned long*)((char*)self + 0x148) != 0) {
        fn_800D196C(base + 0x70);
    } else {
        void* obj = fn_8039436C(self, (char*)a4);
        if (obj != 0) {
            if (*(unsigned char*)((char*)obj + 0x58) != 0) {
                fn_80175DB4(base + 0x104, a4);
            } else {
                unsigned long idx = *(unsigned long*)((char*)self + 0x1f0);
                void* entry = *(void**)((char*)self + (idx << 2) + 0x1c8);
                fn_803E5B94(entry, obj, a5, a6);
            }
        } else {
            fn_80175DB4(base + 0x178, a4);
        }
    }
}

// 0x80394270: same as fn_803941B8 with the string-table entries at 0x1b8/0x228 and fn_803943A8 as lookup
extern "C" void fn_80394270(void* self, unsigned long a4, unsigned long a5, signed char a6) {
    char* base = lbl_80447A40;
    if (*(unsigned long*)((char*)self + 0x148) != 0) {
        fn_800D196C(base + 0x70);
    } else {
        void* obj = fn_803943A8(self, a4);
        if (obj != 0) {
            if (*(unsigned char*)((char*)obj + 0x58) != 0) {
                fn_80175DB4(base + 0x1b8, a4);
            } else {
                unsigned long idx = *(unsigned long*)((char*)self + 0x1f0);
                void* entry = *(void**)((char*)self + (idx << 2) + 0x1c8);
                fn_803E5B94(entry, obj, a5, a6);
            }
        } else {
            fn_80175DB4(base + 0x228, a4);
        }
    }
}

// 0x80394328: if the flag at 0x148 is set, report via fn_800D196C; else forward to the item's method
extern "C" void fn_80394328(void* self, long a4, signed char a5, long a6) {
    if (*(unsigned long*)((char*)self + 0x148) != 0) {
        fn_800D196C(lbl_80447AB0);
        return;
    }
    {
        unsigned long idx = *(unsigned long*)((char*)self + 0x1f0);
        void* obj = *(void**)((char*)self + (idx << 2) + 0x1c8);
        if (*(unsigned long*)((char*)obj + 4) == 0) return;
        fn_803E5EB0(obj, a4, a5, a6);
    }
}

// 0x8039436C: fetches a value through fn_80404504 and passes it to fn_803943A8
extern "C" void* fn_803943A8(void* self, unsigned long v);
extern "C" void* fn_8039436C(void* self, char* name) {
    unsigned long v;
    fn_80404504(&v, name);
    return fn_803943A8(self, v);
}

// 0x803943A8: walks the pointer table at 0x78 (stride at 0x7C, count at 0x84); the first entry whose
// object at +0x54 answers fn_803AE11C(obj, &v) with a non-null result is returned
extern "C" void* fn_803AE11C(void* obj, unsigned long* v);
extern "C" void* fn_803943A8(void* self, unsigned long v) {
    void* result = 0;
    long count;
    long i = 0;
    count = *(long*)((char*)self + 0x84);
    for (; i < count; i++) {
        void* e = *(void**)(*(char**)((char*)self + 0x78) + i * *(unsigned long*)((char*)self + 0x7c));
        if (e != 0 && *(void**)((char*)e + 0x54) != 0) {
            unsigned long tmp = v;
            void* r = fn_803AE11C(*(void**)((char*)e + 0x54), &tmp);
            if (r != 0) {
                result = r;
                if (result) break;
            }
        }
    }
    return result;
}
