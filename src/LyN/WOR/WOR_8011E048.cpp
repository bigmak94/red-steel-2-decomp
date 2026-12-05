// WOR script natives: world list / group loads through the universe loader (ViD::b_LoadList, b_LoadGroup),
// the preload-mask helpers, the NAND preloader controls and the load-cancel natives, engine 0x8011E048-0x8011E708 (packet D0401).
// Universe lbl_8054DD84 (ViD): loader calls, +0x2038 long set to 1 by the flush natives.
// Preloader: fn_8003E6DC() returns the LOA_NANDPreloading object (see file/file_8006558C.cpp).
// lbl_8054DCE0: global swapped by fn_8003DDE0 around the group loads with b == 0.
#include "LyN/lyn.h"

extern void* lbl_8054DD84;                       // universe (ViD)
extern void* lbl_8054DD80;                       // resource loader / data source for the NAND preloader

extern "C" long fn_8007E2C0();                   // VM pop long
extern "C" long fn_8007E2EC();                   // VM pop (pointer-sized argument)
extern "C" void fn_8007E434(long v);             // VM push long
extern "C" void* fn_8003DDE0(void* f);           // swaps lbl_8054DCE0, returns the old value
extern char _f_text[];
extern "C" void* fn_8003E6DC();                  // the NAND preloader object
extern "C" void fn_8006593C(void* self, void* src, long key, unsigned char a, unsigned char b);
extern "C" void fn_80066454(void* self, long k);
extern "C" void fn_80066538(void* self);
extern "C" void fn_8006663C(void* self, long k);
extern "C" void fn_800666C4(void* self);
extern "C" long fn_8006756C(void* self, unsigned long key);

struct ViD {
    unsigned long b_LoadList(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long*, unsigned long);
    unsigned long b_LoadGroup(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long*, unsigned long);
    long b_LoadList_HasAsync();
    void LoadList_Cancel(unsigned long);
};

static inline ViD* WOR_Universe() { return (ViD*)lbl_8054DD84; }

unsigned long WOR_LoadList_C(long a, long b, long c) {
    return WOR_Universe()->b_LoadList(a, b, 0, c, 0, 0);
}

extern "C" char* fn_8011E070(char* pc) {
    long p2;
    long p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    long p3 = fn_8007E2C0();
    fn_8007E434(WOR_Universe()->b_LoadList(p3, p2, 0, p1, 0, 0));
    return pc + 4;
}

extern "C" char* fn_8011E0D4(char* pc) {
    long p2;
    long p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    long p3 = fn_8007E2C0();
    fn_8007E434(WOR_Universe()->b_LoadGroup(p3, p2, 0, p1, 0, 0));
    return pc + 4;
}

extern "C" char* fn_8011E138(char* pc) {
    long p1 = fn_8007E2C0();
    long p2 = fn_8007E2EC();
    long p3 = fn_8007E2C0();
    long p4 = fn_8007E2C0();
    long p5 = fn_8007E2C0();
    fn_8007E434(WOR_Universe()->b_LoadList(p5, p4, 0, p3, (unsigned long*)p2, p1));
    return pc + 4;
}

// b == 0: the global lbl_8054DCE0 is swapped to the 0x800065A0 base for the load and restored afterwards
long WOR_LoadGroupMask_C(long a, long b, long c, long* d, long e) {
    void* old;
    if (b == 0) old = fn_8003DDE0((void*)_f_text);
    unsigned long r = WOR_Universe()->b_LoadGroup(a, b, 0, c, (unsigned long*)d, e);
    if (b == 0) fn_8003DDE0(old);
    return r;
}

extern "C" char* fn_8011E234(char* pc) {
    long p1 = fn_8007E2C0();
    long p2 = fn_8007E2EC();
    long p3 = fn_8007E2C0();
    long p4 = fn_8007E2C0();
    long p5 = fn_8007E2C0();
    fn_8007E434(WOR_LoadGroupMask_C(p5, p4, p3, (long*)p2, p1));
    return pc + 4;
}

long WOR_IsLoading_C() {
    return WOR_Universe()->b_LoadList_HasAsync();
}

extern "C" char* fn_8011E2A4(char* pc) {
    fn_8007E434(WOR_Universe()->b_LoadList_HasAsync());
    return pc + 4;
}

extern "C" char* fn_8011E2DC(char* pc) {
    long p2;
    long p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    long p3 = fn_8007E2C0();
    fn_8007E434(WOR_Universe()->b_LoadList(p3, 1, p2, p1, 0, 0));
    return pc + 4;
}

extern "C" char* fn_8011E340(char* pc) {
    long p2;
    long p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    long p3 = fn_8007E2C0();
    fn_8007E434(WOR_Universe()->b_LoadGroup(p3, 1, p2, p1, 0, 0));
    return pc + 4;
}

extern "C" char* fn_8011E3A4(char* pc) {
    long p1 = fn_8007E2C0();
    long p2 = fn_8007E2EC();
    long p4;
    long p3 = fn_8007E2C0();
    p4 = fn_8007E2C0();
    long p5 = fn_8007E2C0();
    fn_8007E434(WOR_Universe()->b_LoadList(p5, 1, p4, p3, (unsigned long*)p2, p1));
    return pc + 4;
}

unsigned long WOR_PreloadGroupMask_C(long a, long b, long c, long* d, long e) {
    return WOR_Universe()->b_LoadGroup(a, 1, b, c, (unsigned long*)d, e);
}

extern "C" char* fn_8011E440(char* pc) {
    long p1 = fn_8007E2C0();
    long p2 = fn_8007E2EC();
    long p4;
    long p3 = fn_8007E2C0();
    p4 = fn_8007E2C0();
    long p5 = fn_8007E2C0();
    fn_8007E434(WOR_Universe()->b_LoadGroup(p5, 1, p4, p3, (unsigned long*)p2, p1));
    return pc + 4;
}

extern "C" char* fn_8011E4B4(char* pc) {
    long key;
    unsigned char b;
    unsigned char a = (unsigned char)fn_8007E2C0();
    b = (unsigned char)fn_8007E2C0();
    key = fn_8007E2C0();
    void* p = fn_8003E6DC();
    fn_8006593C(p, lbl_8054DD80, key, b, a);
    return pc + 4;
}

extern "C" char* fn_8011E510(char* pc) {
    long k = fn_8007E2C0();
    fn_80066454(fn_8003E6DC(), k);
    return pc + 4;
}

extern "C" char* fn_8011E550(char* pc) {
    fn_80066538(fn_8003E6DC());
    return pc + 4;
}

extern "C" char* fn_8011E584(char* pc) {
    long k = fn_8007E2C0();
    fn_8006663C(fn_8003E6DC(), k);
    return pc + 4;
}

extern "C" char* fn_8011E5C4(char* pc) {
    fn_800666C4(fn_8003E6DC());
    return pc + 4;
}

extern "C" long fn_8011E5F8(unsigned long key);   // defined after its caller (out of address order, keeps the bl)

extern "C" char* fn_8011E634(char* pc) {
    fn_8007E434(fn_8011E5F8(fn_8007E2C0()));
    return pc + 4;
}

extern "C" long fn_8011E5F8(unsigned long key) {
    return fn_8006756C(fn_8003E6DC(), key) != 0;
}

long WOR_FlushList_C() {
    *(long*)((char*)lbl_8054DD84 + 0x2038) = 1;
    return 1;
}

extern "C" char* fn_8011E680(char* pc) {
    *(long*)((char*)lbl_8054DD84 + 0x2038) = 1;
    fn_8007E434(1);
    return pc + 4;
}

void WOR_LoadCancel_C(long a) {
    WOR_Universe()->LoadList_Cancel(a);
}

extern "C" char* fn_8011E6CC(char* pc) {
    long a = fn_8007E2C0();
    WOR_Universe()->LoadList_Cancel(a);
    return pc + 4;
}
