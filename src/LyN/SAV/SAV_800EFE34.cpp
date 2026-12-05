// SAV: script natives and slot helpers, 0x800EFE34-0x800F0388 (save-data VM API).
// Native pattern: pop the arguments (last one first), call, push the result, return pc + 4.

struct SAV_Buf {              // record used by the SAV stream helpers: data, end, byte count
    char* data;               // +0x0
    char* end;                // +0x4
    unsigned long pos;        // +0x8
};

extern "C" long fn_8007E2C0();                                  // VM pop (long)
extern "C" void fn_8007E434(long v);                            // VM push (long)
char* STD_wcstostr(const unsigned short* s);                    // wide -> narrow string
extern "C" unsigned short* fn_80020DB4(long rec, long row);     // slot text (wide)
extern "C" void fn_80020DEC(long rec, long row, const void* src, unsigned long size);
extern "C" void fn_80020F04(long rec, long row, char** buf, unsigned long* pos, char** end);
extern "C" void fn_80020FF4(long a, long b);
extern "C" void fn_8002104C(long a, long b);
extern "C" long fn_800210A0(long a, long b);
extern "C" long fn_800210C8(unsigned long slot, unsigned long p, unsigned long q);
extern "C" long fn_8002112C(unsigned long slot, unsigned long v);
extern "C" void fn_80021244(unsigned long slot, unsigned long v);
extern "C" long fn_8002129C(long slot);
extern "C" void fn_800214F8(long a);
extern "C" char* fn_800D0F20(char* self, long code);
extern "C" SAV_Buf* fn_800F00CC();

extern char* lbl_8054DDE8;        // 4-byte global: pointer to a record whose +0x1C is a size
extern char lbl_8054DE08[8];      // +0x4 holds a pointer
extern char lbl_804B2768[0x180];  // engine table
extern long lbl_8054DE20;         // stack byte offset (12 bytes per entry)
extern long lbl_8054DE24;         // stack entry count
extern char* lbl_8054DE1C;        // stack base (4-byte entries)

extern "C" char* fn_800EFE34(char* pc) {
    long row = fn_8007E2C0();
    long rec = fn_8007E2C0();
    fn_8007E434((long)STD_wcstostr(fn_80020DB4(rec, row)));
    return pc + 4;
}

extern "C" char* fn_800EFE7C(char* pc) {
    fn_8007E434((long)STD_wcstostr(fn_80020DB4(fn_8007E2C0(), 0)));
    return pc + 4;
}

extern "C" char* fn_800EFEBC(char* pc) {
    long row = fn_8007E2C0();
    long rec = fn_8007E2C0();
    fn_8007E434((long)fn_80020DB4(rec, row));
    return pc + 4;
}

extern "C" char* fn_800EFF00(char* pc) {
    fn_8007E434((long)fn_80020DB4(fn_8007E2C0(), 0));
    return pc + 4;
}

extern "C" char* fn_800EFF3C(long code) {
    char* r;
    switch (code) {
    case 4: r = *(char**)lbl_8054DDE8 + 0xC; break;
    case 5: r = *(char**)(lbl_8054DE08 + 4) + 0xC; break;
    default: r = fn_800D0F20(lbl_804B2768, code); break;
    }
    return r + 4;
}

void SAV_SetStructureMaxSize_C(long code, long size) {
    fn_800210C8(code, size, (unsigned long)fn_800EFF3C(code));
}

extern "C" char* fn_800EFFE0(char* pc) {
    long code, size;
    size = fn_8007E2C0();
    code = fn_8007E2C0();
    SAV_SetStructureMaxSize_C(code, size);
    return pc + 4;
}

extern "C" long fn_800F0030(long slot) {
    long stride = *(long*)(lbl_8054DDE8 + 0x1C) + 0x10;
    return fn_800210A0(slot, slot * stride + 0x28);
}

extern "C" char* fn_800F0048(char* pc) {
    fn_800F0030(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_800F007C(char* pc) {
    SAV_Buf* p = fn_800F00CC();
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    fn_80020DEC(b, a, p->data, p->pos);
    return pc + 4;
}

extern "C" SAV_Buf* fn_800F00CC() {
    lbl_8054DE20 -= 12;
    lbl_8054DE24 -= 1;
    return *(SAV_Buf**)(lbl_8054DE1C + lbl_8054DE24 * 4);
}

extern "C" char* fn_800F00F4(char* pc) {
    SAV_Buf* p = fn_800F00CC();
    fn_80020DEC(fn_8007E2C0(), 0, p->data, p->pos);
    return pc + 4;
}

extern "C" char* fn_800F013C(char* pc) {
    long a, b;
    SAV_Buf* p = fn_800F00CC();
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    fn_80020F04(b, a, (char**)p, &p->pos, &p->end);
    return pc + 4;
}

extern "C" char* fn_800F0190(char* pc) {
    SAV_Buf* p = fn_800F00CC();
    long rec = fn_8007E2C0();
    fn_80020F04(rec, 0, (char**)p, &p->pos, &p->end);
    return pc + 4;
}

extern "C" char* fn_800F01DC(char* pc) {
    long x = fn_8007E2C0();
    long y = fn_8007E2C0();
    fn_80021244(y, x);
    fn_8002112C(y, (unsigned long)fn_800EFF3C(y));
    return pc + 4;
}

void SAV_InitSystem_C(long a) {
    fn_800214F8(a);
}

extern "C" char* fn_800F0238(char* pc) {
    fn_800214F8(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_800F026C(char* pc) {
    long b, a;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    if (fn_8002129C(a)) fn_8002104C(b, a);
    else fn_80020FF4(b, a);
    return pc + 4;
}

void SAV_DeleteSlot_C(long slot) {
    if (fn_8002129C(0)) fn_8002104C(slot, 0);
    else fn_80020FF4(slot, 0);
}

extern "C" char* fn_800F0328(char* pc) {
    long slot = fn_8007E2C0();
    if (fn_8002129C(0)) fn_8002104C(slot, 0);
    else fn_80020FF4(slot, 0);
    return pc + 4;
}
