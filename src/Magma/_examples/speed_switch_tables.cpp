// VERIFIED examples (100%), mode speed: jump-table switches of Magma (0x803A3628 virtual dispatch on an event code,
// 0x8041C6B0 member-pointer table). Speed mode builds the table address as `lis; addi; slwi; lwzx`.
struct W {
    virtual void g0();
    virtual void g1();
    virtual void g2();
    virtual void g3();
    virtual void g4();
    virtual void g5();
    virtual void g6();
    virtual void g7();
    virtual void g8();
    virtual void g9();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void g17();
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void f6c(long a);
    virtual void f70(long a);
    virtual void f74(long* a);
    virtual void f78(long* a);
    virtual void f7c(long* a);
    virtual void f80(long* a);
    virtual void f84(long* a);
    virtual void f88(long* a);
    virtual void g33();
    virtual void g34();
};

extern "C" void fn_803A216C(void* a, W* b, long c, long* d);
extern "C" void fn_803A3628(void* a, W* w, long c, long* d) {
    switch (c) {
    case 3: w->f6c(d[0]); break;
    case 4: w->f70(d[0]); break;
    case 5: w->f74(d + 1); break;
    case 6: w->f78(d + 1); break;
    case 7: w->f7c(d + 1); break;
    case 8: w->f80(d + 1); break;
    case 9: w->f84(d + 1); break;
    case 10: w->f88(d + 1); break;
    default: fn_803A216C(a, w, c, d); break;
    }
}
extern "C" char* fn_8041C6B0(char* self, unsigned long i) {
    switch (i) {
    case 0: return self + 0x14;
    case 1: return self + 0x30;
    case 2: return self + 0x48;
    case 3: return self + 0x60;
    case 4: return self + 0x78;
    case 5: return self + 0x90;
    case 6: return self + 0xac;
    case 7: return self + 0xc8;
    case 8: return self + 0xe4;
    }
    return 0;
}
