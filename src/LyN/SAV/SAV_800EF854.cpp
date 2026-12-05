// SAV: save-stream block walkers and script natives (0x800EF854-0x800EFE34).
// Stream blocks are 0x0C-byte headers (w0 = id, -1 = free; w4; size) followed by `size` data bytes.

extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" long fn_8007E2C0();                          // VM pop (long)
extern "C" void fn_8007E434(long v);                    // VM push (long)
extern "C" char* fn_80020914(long* count);              // save stream: base, count out
extern "C" char* fn_80020BBC(unsigned long* used);      // save stream: base, used out
extern "C" void fn_800205C4();
extern "C" void fn_800212E4(long v);
extern "C" void fn_8002138C(long a, long b);
extern "C" void fn_800DC220(char* data, unsigned long size);
extern "C" void fn_800D162C(void* self, unsigned long id, unsigned long a, unsigned long size, char* data);
unsigned short* STD_strtowcs(const char* s);
extern "C" unsigned long fn_80020BE8(long rec, long row, long code);
extern "C" void fn_80020D54(long rec, long row, long code, unsigned long value);
extern "C" unsigned short* fn_80020D88(long rec, long row, const unsigned short* src);

struct SAV_Blk { unsigned long w0, w4, size; };          // data at +0x0C
struct SAV_Dst { char* base; unsigned long cap; };
extern SAV_Dst lbl_8054DE08;
extern char lbl_804B2768[0x28];
extern void* lbl_8054DD84;                               // universe: count at +0x40C8

struct OBJ {
    char p0[0x18];
    unsigned long f18;                // flags, bits 2-3 (0x30000000) = skip
    char p1C[0x2C - 0x1C];
    char* f2C;                        // modifier table base
    unsigned long f30;                // modifier table stride
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long start);
};
extern "C" OBJ* fn_80006A9C(void* universe, unsigned long index);

extern "C" void fn_800EF854() {
    long count;
    SAV_Blk* b = (SAV_Blk*)fn_80020914(&count);
    if (count > 0 && b->w0 != 0xFFFFFFFF) fn_800DC220((char*)b + 0xC, b->size);
}

extern "C" void fn_800EF8A0() {
    long count;
    SAV_Blk* b = (SAV_Blk*)fn_80020914(&count);
    if (count > 0 && b->w0 != 0xFFFFFFFF) {
        char* src = (char*)b + 0xC;
        unsigned long n = b->size;
        char* dst = lbl_8054DE08.base;
        if (lbl_8054DE08.cap <= n) n = lbl_8054DE08.cap;
        memcpy(dst, src, n);
    }
}

// NONMATCHING: 98% block-advance step is scheduled differently (target keeps size+0xC in r0 for both updates)
extern "C" void fn_800EF904(long mode) {
    if (mode == 4) {
        fn_800EF854();
        return;
    }
    if (mode == 5) {
        fn_800EF8A0();
        return;
    }
    long count, rem;
    SAV_Blk* p;
    p = (SAV_Blk*)fn_80020914(&count);
    rem = count;
    while ((unsigned long)rem > 12) {
        if (p->w0 != 0xFFFFFFFF && *(unsigned long*)(lbl_804B2768 + 0x24) != 0)
            fn_800D162C(lbl_804B2768, p->w0, p->w4, p->size, (char*)p + 0xC);
        rem -= p->size + 0xC;
        p = (SAV_Blk*)((char*)p + p->size + 0xC);
    }
    p = (SAV_Blk*)fn_80020BBC((unsigned long*)&count);
    rem = count;
    while (rem > 0) {
        if (p->w0 != 0xFFFFFFFF) {
            for (unsigned long i = 0; i < *(unsigned long*)((char*)lbl_8054DD84 + 0x40C8); i++) {
                OBJ* obj = fn_80006A9C(lbl_8054DD84, i);
                if (obj && (obj->f18 & 0x30000000) == 0) {
                    unsigned long m = obj->u32_ModifierFindByType(0, 0xFFFFFFFF);
                    while (m != 0xFFFFFFFF) {
                        fn_800D162C((void*)*(unsigned long*)(obj->f2C + m * obj->f30), p->w0, p->w4, p->size, (char*)p + 0xC);
                        m = obj->u32_ModifierFindByType(0, m);
                    }
                }
            }
        }
        long step = p->size + 0xC;
        rem -= step;
        p = (SAV_Blk*)((char*)p + step);
    }
}

void SAV_Unvalidate_C() {
    fn_800EF904(0);
}

extern "C" char* fn_800EFA88(char* pc) {
    SAV_Unvalidate_C();
    return pc + 4;
}

extern "C" char* fn_800EFABC(char* pc) {
    fn_800EF904(fn_8007E2C0());
    return pc + 4;
}

void SAV_UpdateValid_C() {
    fn_800205C4();
}

extern "C" char* fn_800EFAF4(char* pc) {
    SAV_UpdateValid_C();
    return pc + 4;
}

extern "C" char* fn_800EFB24(char* pc) {
    fn_800212E4(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_800EFB58(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    fn_8002138C(b, a);
    return pc + 4;
}

extern "C" char* fn_800EFB98(char* pc) {
    long rec, row, code;
    code = fn_8007E2C0();
    row = fn_8007E2C0();
    rec = fn_8007E2C0();
    fn_8007E434(fn_80020BE8(rec, row, code));
    return pc + 4;
}

unsigned long SAV_GetSlotData_C(long rec, long code) {
    return fn_80020BE8(rec, 0, code);
}

extern "C" char* fn_800EFBF4(char* pc) {
    long code = fn_8007E2C0();
    long rec = fn_8007E2C0();
    fn_8007E434(SAV_GetSlotData_C(rec, code));
    return pc + 4;
}

void SAV_SetSlotUserData_C(long rec, long code, long value) {
    fn_80020D54(rec, 0, code, value);
}

extern "C" char* fn_800EFC4C(char* pc) {
    long rec, code, value;
    value = fn_8007E2C0();
    code = fn_8007E2C0();
    rec = fn_8007E2C0();
    SAV_SetSlotUserData_C(rec, code, value);
    return pc + 4;
}

extern "C" char* fn_800EFC9C(char* pc) {
    long rec, row, code, value;
    value = fn_8007E2C0();
    code = fn_8007E2C0();
    row = fn_8007E2C0();
    rec = fn_8007E2C0();
    fn_80020D54(rec, row, code, value);
    return pc + 4;
}

extern "C" char* fn_800EFCF4(char* pc) {
    long rec, s, row;
    s = fn_8007E2C0();
    row = fn_8007E2C0();
    rec = fn_8007E2C0();
    fn_80020D88(rec, row, STD_strtowcs((const char*)s));
    return pc + 4;
}

extern "C" char* fn_800EFD50(char* pc) {
    long rec, s;
    s = fn_8007E2C0();
    rec = fn_8007E2C0();
    fn_80020D88(rec, 0, STD_strtowcs((const char*)s));
    return pc + 4;
}

extern "C" char* fn_800EFDA4(char* pc) {
    long src = fn_8007E2C0();
    long row = fn_8007E2C0();
    long rec = fn_8007E2C0();
    fn_80020D88(rec, row, (const unsigned short*)src);
    return pc + 4;
}

extern "C" char* fn_800EFDF0(char* pc) {
    long src = fn_8007E2C0();
    long rec = fn_8007E2C0();
    fn_80020D88(rec, 0, (const unsigned short*)src);
    return pc + 4;
}
