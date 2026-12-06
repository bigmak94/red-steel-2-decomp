// Examples, mode core: MGM_Manager lookups (0x80394704 loop over the area table = 100%; 0x803953B0 = 100%; 0x8039512C = 94%:
// the target loads this->n before the beq (scheduling of the `a->n - 1` read), try a local copy).
#include "mgm_mode_core.h"
extern "C" void fn_800D196C(const char*, ...);
extern "C" void fn_80175DB4(const char*, ...);
extern "C" void* fn_803AE11C(void* a, long* key);
extern "C" void fn_803CA100(void* a, long b, long c);
extern "C" long fn_803C9EE4(void* a, long b);
extern "C" void* fn_803F8480(void* list, long* key);
extern "C" void fn_8003C590(char*, const char*, ...);
extern char lbl_80447AB0[], lbl_80447D1C[], lbl_80447FE8[], lbl_80448018[], lbl_80448058[], lbl_804480EC[];
extern void* lbl_8054EB40;

struct Item { char pad[0x54]; void* p54; };
struct Mgr {
    char pad0[0x78];
    char* items; long stride; long pad80; long count;
    char pad88[0x148 - 0x88];
    long locked;
};
extern "C" void fn_80394704(Mgr* m, long id, long flag) {
    void* found = 0;
    if (m->locked != 0) { fn_800D196C(lbl_80447AB0); return; }
    long n = m->count;
    long i = 0;
    for (; i < n; i++) {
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

struct Obj { char pad[0x28]; long n; };
extern "C" long fn_8039512C(Mgr* m, Obj* a, long b) {
    if (a == 0 || b == 0) { fn_800D196C(lbl_80447FE8); return 0; }
    long r = fn_803C9EE4(a, b);
    if (r != -1) {
        if (r == a->n - 1) return 1;
    } else {
        fn_800D196C(lbl_80448018);
    }
    return 0;
}

extern "C" void* fn_803953B0(Mgr* m, long id) {
    long key; char buf[0x80];
    if (m->locked != 0) { fn_800D196C(lbl_80448058); return 0; }
    key = id;
    void* r = fn_803F8480(lbl_8054EB40, &key);
    if (r == 0) {
        fn_8003C590(buf, lbl_804480EC, id);
        fn_800D196C(buf);
    }
    return r;
}
