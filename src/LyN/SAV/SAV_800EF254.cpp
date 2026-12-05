// SAV: script natives and slot helpers, 0x800EF254-0x800EF854 (save-data VM API, first part).
// Native pattern: pop the arguments (last one first), call, return pc + 4.

extern "C" long fn_8007E2C0();                                   // VM pop (long)

extern "C" long fn_8002129C(long slot);                          // slot flag test
extern "C" long fn_8002206C(long a, long b);
extern "C" void fn_80021D24(long a, long b);
extern "C" long fn_80022280(long a, long b);
extern "C" void fn_80021F2C(long a, long b);
extern "C" void fn_800219C4(long a, long b);
extern "C" void fn_800216B0(long a, long b);
extern "C" void fn_80021B14(long a, long b);
extern "C" void fn_800217E4(long a, long b);
extern "C" void fn_8002092C();
extern "C" long fn_80020788(long a, long b, char* c, unsigned long d);
extern "C" long fn_800D1464(void* a, long b, long c, long d);    // table or value, mode, arg, flag
extern "C" long fn_800D1550(void* a, long b, long c);

struct OBJ {
    char p0[0x18];
    unsigned long f18;                // flags, bits 2-3 (0x30000000) = skip
    char p1C[0x2C - 0x1C];
    char* f2C;                        // modifier table base
    unsigned long f30;                // modifier table stride
    unsigned long u32_ModifierFindByType(unsigned short type, unsigned long start);
};
extern "C" OBJ* fn_80006A9C(void* universe, unsigned long index);

struct SAV_Dst { char* base; unsigned long cap; };
extern SAV_Dst lbl_8054DE08;
extern char* lbl_8054DDE8;                                       // pointer to a record
extern char lbl_804B2768[0x180];                                 // engine table
extern void* lbl_8054DD84;                                       // universe: object count at +0x40C8

extern "C" char* fn_800EF254(char* pc) {
    long b, a;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    if (fn_8002129C(a)) fn_8002206C(b, a);
    else fn_80021D24(b, a);
    return pc + 4;
}

void SAV_SaveSlot_C(long slot) {
    if (fn_8002129C(0)) fn_8002206C(slot, 0);
    else fn_80021D24(slot, 0);
}

extern "C" char* fn_800EF310(char* pc) {
    long slot = fn_8007E2C0();
    if (fn_8002129C(0)) fn_8002206C(slot, 0);
    else fn_80021D24(slot, 0);
    return pc + 4;
}

extern "C" char* fn_800EF370(char* pc) {
    long b, a;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    if (fn_8002129C(a)) fn_80022280(b, a);
    else fn_80021F2C(b, a);
    return pc + 4;
}

extern "C" char* fn_800EF3D8(char* pc) {
    long slot = fn_8007E2C0();
    if (fn_8002129C(0)) fn_80022280(slot, 0);
    else fn_80021F2C(slot, 0);
    return pc + 4;
}

extern "C" char* fn_800EF438(char* pc) {
    long b, a;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    if (fn_8002129C(a)) fn_800219C4(b, a);
    else fn_800216B0(b, a);
    return pc + 4;
}

void SAV_ReadSlot_C(long slot) {
    if (fn_8002129C(0)) fn_800219C4(slot, 0);
    else fn_800216B0(slot, 0);
}

extern "C" char* fn_800EF4F4(char* pc) {
    long slot = fn_8007E2C0();
    if (fn_8002129C(0)) fn_800219C4(slot, 0);
    else fn_800216B0(slot, 0);
    return pc + 4;
}

extern "C" char* fn_800EF554(char* pc) {
    long b, a;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    if (fn_8002129C(a)) fn_80021B14(b, a);
    else fn_800217E4(b, a);
    return pc + 4;
}

extern "C" char* fn_800EF5BC(char* pc) {
    long slot = fn_8007E2C0();
    if (fn_8002129C(0)) fn_80021B14(slot, 0);
    else fn_800217E4(slot, 0);
    return pc + 4;
}

extern "C" long fn_800EF61C(long mode, unsigned long arg) {
    long total = 0;
    if (mode == 4) {
        fn_8002092C();
        char* p = lbl_8054DDE8;
        return fn_80020788(1, -1, p, *(unsigned long*)p);
    }
    if (mode == 5) {
        fn_8002092C();
        SAV_Dst* d = &lbl_8054DE08;
        return fn_80020788(0, -1, d->base, d->cap);
    }
    if (*(long*)(lbl_804B2768 + 0x24) != 0) {
        if (arg != -1) total = fn_800D1464(lbl_804B2768, mode, arg, 1);
        else total = fn_800D1550(lbl_804B2768, mode, 1);
    }
    for (unsigned long i = 0; i < *(unsigned long*)((char*)lbl_8054DD84 + 0x40C8); i++) {
        OBJ* o = fn_80006A9C(lbl_8054DD84, i);
        if (o == 0) continue;
        if (o->f18 & 0x30000000) continue;
        unsigned long idx = o->u32_ModifierFindByType(0, -1);
        while (idx != 0xFFFFFFFF) {
            unsigned long v = *(unsigned long*)(o->f2C + idx * o->f30);
            if (arg != -1) total += fn_800D1464((void*)v, mode, arg, 0);
            else total += fn_800D1550((void*)v, mode, 0);
            idx = o->u32_ModifierFindByType(0, idx);
        }
    }
    return total;
}

extern "C" char* fn_800EF798(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    fn_800EF61C(b, a);
    return pc + 4;
}

extern "C" char* fn_800EF7D8(char* pc) {
    long mode = fn_8007E2C0();
    fn_800EF61C(mode, -1);
    return pc + 4;
}

void SAV_Validate_C() {
    fn_800EF61C(0, -1);
}

extern "C" char* fn_800EF81C(char* pc) {
    fn_800EF61C(0, -1);
    return pc + 4;
}
