// Magma "MGM:Font" packet D0717 (0x803F50E0-0x803F672C). Speed mode = default "magma" profile.
// Virtual slot n of an object sits at vtable offset 8+4n (CodeWarrior vtable: 2 header words before the slots).

extern "C" {
void* fn_80400B98(void* pool);                          // pool allocator (pool object as argument)
void fn_804008CC(void* self, long del);                 // base destructor (font class kit)
void fn_804012AC(void* self);                           // registrar base constructor
void fn_804012E8(void* self, long del);                 // registrar base destructor
void fn_80402030(void* self);                           // per-level registration step
unsigned char fn_80402010();                            // reads a byte global (lbl_8054DA20)
void fn_8040085C(void* self, long a, long b, long c, char* name);   // constructor of a font table object
void fn_802A5A10(void* p);                              // operator delete
long __ptmf_cmpr(void* a, void* b);                     // member-function-pointer comparison (MW runtime)
void __register_global_object(void* obj, void* dtor, void* chain);
void fn_803F5520(char* self, void* node, unsigned long* src);
void fn_803F54B4(char* self, void* node, unsigned long* src);
}

extern void* (*lbl_8054DA18)(unsigned long size, long flags);   // Magma new hook (called through a pointer)
extern void (*lbl_8054DA1C)(void*);                             // Magma delete hook (called through a pointer)
extern char lbl_80497488[], lbl_8049C9E0[], lbl_8049CB70[];     // vtables
extern char lbl_80549110[];                                      // static object (address returned)
extern unsigned long lbl_80551228, lbl_80551238;                 // 4-byte globals (ids)

struct E12 { unsigned long a, b, c; };                          // 12-byte value copied as a struct
struct VNode { virtual void v0(); virtual void* v1(); virtual void v2(); virtual void* v3(void*); };   // slots 0..3 of a node

struct Pool28 { char pad[8]; unsigned char flag; char rest[0x1C - 9]; };   // pool object (flag at +8)
extern Pool28 lbl_80548E9C;

// 0x803F50E0: node from the pool (or the new hook), vtable chain, +8 copied from src, stored into *self, refcount +1
extern "C" void fn_803F50E0(void** self, char* src) {
    void* obj;
    if (lbl_80548E9C.flag) obj = fn_80400B98(&lbl_80548E9C);
    else obj = lbl_8054DA18(12, 0);
    if (obj) {
        *(void**)obj = (void*)lbl_80497488;
        *(unsigned long*)((char*)obj + 4) = 0;
        *(void**)obj = (void*)lbl_8049C9E0;
        *(void**)obj = (void*)lbl_8049CB70;
        *(unsigned long*)((char*)obj + 8) = *(unsigned long*)(src + 8);
    }
    *self = obj;
    if (obj) *(unsigned long*)((char*)obj + 4) += 1;
}

// 0x803F5198: node a = vcall slot 3 of node (arg lbl_80551238); true when a->+8 == self->+8
extern "C" long fn_803F5198(char* self, char* node) {
    char* p = node ? (char*)((VNode*)node)->v3((void*)lbl_80551238) : 0;
    if (!p) return 0;
    return *(unsigned long*)(p + 8) == *(unsigned long*)(self + 8);
}

// 0x803F520C: QueryInterface-like: returns self when id is lbl_80551238 or lbl_80551228
extern "C" void* fn_803F520C(void* self, unsigned long id) {
    if (id == lbl_80551238) return self;
    if (id == lbl_80551228) return self;
    return 0;
}

// 0x803F522C: same as fn_803F520C
extern "C" void* fn_803F522C(void* self, unsigned long id) {
    if (id == lbl_80551238) return self;
    if (id == lbl_80551228) return self;
    return 0;
}

// 0x803F524C: 4-byte global
extern "C" unsigned long fn_803F524C() { return lbl_80551238; }

// 0x803F5254: for each 16-byte entry {key, v0, v1, v2}: fn_803F5520(self, key, {v0,v1,v2})
struct Ent16 { void* key; E12 v; };
extern "C" void fn_803F5254(char* self, Ent16* src, long count) {
    while (count-- > 0) {
        E12 tmp = src->v;
        fn_803F5520(self, src->key, (unsigned long*)&tmp);
        src++;
    }
}

// NONMATCHING: 90.9% the first word of the 12-byte copy goes through r0 (original uses r3); logic verified
// 0x803F52D0: replace entries of a 12-byte list equal to self (ptmf compare), then copy src into self
extern "C" void fn_803F52D0(E12* self, E12* src) {
    E12* e = self + 1;
    unsigned char n = fn_80402010();
    while (n-- != 0) {
        bool same = __ptmf_cmpr(e, self) == 0;
        if (same) *e = *src;
        e++;
    }
    *self = *src;
}

// 0x803F5384: as fn_803F5254 with fn_803F54B4
extern "C" void fn_803F5384(char* self, Ent16* src, long count) {
    while (count-- > 0) {
        E12 tmp = src->v;
        fn_803F54B4(self, src->key, (unsigned long*)&tmp);
        src++;
    }
}

// NONMATCHING: 90.9% same as fn_803F52D0 (register choice of the 12-byte copy)
// 0x803F5400: same as fn_803F5400
extern "C" void fn_803F5400(E12* self, E12* src) {
    E12* e = self + 1;
    unsigned char n = fn_80402010();
    while (n-- != 0) {
        bool same = __ptmf_cmpr(e, self) == 0;
        if (same) *e = *src;
        e++;
    }
    *self = *src;
}

// NONMATCHING: 91.9% the entry address is computed in r4 in the original (register allocation only)
// 0x803F54B4: node = vcall slot 1 of node; entry = self + 12 * p[0x14]; entry+0xc..0x14 = src[0..2]
extern "C" void fn_803F54B4(char* self, void* node, unsigned long* src) {
    char* p = (char*)((VNode*)node)->v1();
    unsigned long idx = ((unsigned char*)p)[0x14];
    E12* e = (E12*)(self + 12 * idx);
    *(E12*)((char*)e + 0xc) = *(E12*)src;
}

// NONMATCHING: 91.9% same as fn_803F54B4 (register allocation only)
// 0x803F5520: same as fn_803F54B4
extern "C" void fn_803F5520(char* self, void* node, unsigned long* src) {
    char* p = (char*)((VNode*)node)->v1();
    char* e = self + (unsigned long)((unsigned char*)p)[0x14] * 12;
    *(E12*)(e + 0xc) = *(E12*)src;
}

extern "C" void* fn_8039BDBC(void*, short);
extern "C" void* fn_8039C33C(void*, short);
extern "C" void* fn_8039C80C(void*, short);
extern "C" void* fn_8039C8F4(void*, short);
extern "C" void* fn_8039C98C(void*, short);
extern "C" void* fn_8039CA24(void*, short);
extern "C" void* fn_8039CABC(void*, short);
extern "C" void* fn_8039CB54(void*, short);
extern "C" void* fn_8039CBEC(void*, short);
extern "C" void* fn_8039CC84(void*, short);
extern "C" void* fn_8039CD1C(void*, short);
extern "C" void* fn_8039CDB4(void*, short);
extern "C" void* fn_8039CE4C(void*, short);
extern "C" void* fn_8039CEE4(void*, short);
extern "C" void* fn_8039CF7C(void*, short);
extern "C" void* fn_8039D014(void*, short);
extern "C" void* fn_8039D0AC(void*, short);
extern "C" void* fn_8039D144(void*, short);
extern "C" void* fn_8039D1DC(void*, short);
extern "C" void* fn_8039D274(void*, short);
extern "C" void* fn_8039D30C(void*, short);
extern "C" void* fn_803AFB3C(void*, short);
extern "C" void* fn_803AFB9C(void*, short);
extern "C" void* fn_803AFC68(void*, short);
extern "C" void* fn_803C8DB4(void*, short);
extern "C" void* fn_803CFCCC(void*, short);
extern "C" void* fn_803CFD2C(void*, short);
extern "C" void* fn_803CFD8C(void*, short);
extern "C" void* fn_803D0D20(void*, short);
extern "C" void* fn_803D0D80(void*, short);
extern "C" void* fn_803F63F0(void* self, short del);
extern "C" void* fn_803F6450(void* self, short del);
extern "C" void* fn_803F64B0(void* self, short del);
extern "C" void* fn_803F6510(void* self, short del);
extern "C" void* fn_803F6570(void* self, short del);
extern "C" void* fn_803F65D0(void* self, short del);
extern "C" void* fn_803F663C(void* self, short del);
extern "C" void* fn_803F66A8(void* self, short del);
// static-init objects: shape A = Pool28-sized object constructed by fn_8040085C, shape B = 4-byte registrar global
extern signed char lbl_8054EB8E, lbl_8054EB96, lbl_8054EB9D, lbl_8054EB9E, lbl_8054EB9F, lbl_8054EBA0, lbl_8054EBA1, lbl_8054EBA2, lbl_8054EBA3, lbl_8054EBA4, lbl_8054EBA5, lbl_8054EBA6, lbl_8054EBA7, lbl_8054EBA8, lbl_8054EBA9, lbl_8054EBAA, lbl_8054EBAB, lbl_8054EBAC, lbl_8054EBAD, lbl_8054EBAE, lbl_8054EBAF, lbl_8054EC9C, lbl_8054EC9E, lbl_8054EC9F, lbl_8054ED35, lbl_8054ED82, lbl_8054ED83, lbl_8054ED84, lbl_8054ED94, lbl_8054ED95, lbl_8054EE5C, lbl_8054EE5D, lbl_8054EE5E, lbl_8054EE5F, lbl_8054EE60, lbl_8054EE61, lbl_8054EE62, lbl_8054EE63;                 // one-shot guard flags (set to 1 after the registration)
extern Pool28 lbl_8053F2A0, lbl_8053F380, lbl_8053F444, lbl_80540388, lbl_805439A8, lbl_80548E9C, lbl_80548EC4, lbl_80548EEC;
extern void* lbl_8054EB44;
extern void* lbl_8054EB48;
extern void* lbl_8054EB4C;
extern void* lbl_8054EB50;
extern void* lbl_8054EB54;
extern void* lbl_8054EB58;
extern void* lbl_8054EB5C;
extern void* lbl_8054EB60;
extern void* lbl_8054EB64;
extern void* lbl_8054EB68;
extern void* lbl_8054EB6C;
extern void* lbl_8054EB70;
extern void* lbl_8054EB74;
extern void* lbl_8054EB78;
extern void* lbl_8054EB7C;
extern void* lbl_8054EB80;
extern void* lbl_8054EB84;
extern void* lbl_8054EB88;
extern void* lbl_8054EC94;
extern void* lbl_8054EC98;
extern void* lbl_8054ED30;
extern void* lbl_8054ED74;
extern void* lbl_8054ED78;
extern void* lbl_8054ED7C;
extern void* lbl_8054ED90;
extern void* lbl_8054EE48;
extern void* lbl_8054EE4C;
extern void* lbl_8054EE50;
extern void* lbl_8054EE54;
extern void* lbl_8054EE58;                  // registrar globals (first word = vtable)
extern char lbl_80497468[], lbl_804974A0[], lbl_804974D0[], lbl_804974F0[], lbl_80497500[], lbl_80497538[], lbl_80497550[], lbl_80497580[], lbl_804975B0[], lbl_804975E0[], lbl_80497610[], lbl_80497640[], lbl_80497670[], lbl_80497690[], lbl_804976A0[], lbl_804976D0[], lbl_80497700[], lbl_80497730[], lbl_80497760[], lbl_80497780[], lbl_804977A0[], lbl_804977C0[], lbl_80499158[], lbl_80499168[], lbl_80499198[], lbl_8049A880[], lbl_8049AFF8[], lbl_8049B028[], lbl_8049B058[], lbl_8049B1CC[], lbl_8049B1D8[], lbl_8049CC18[], lbl_8049CC38[], lbl_8049CC44[], lbl_8049CC50[], lbl_8049CC60[], lbl_8049CC80[], lbl_8049CCA0[], lbl_8049CCC0[], lbl_80548E90[], lbl_80548EB8[], lbl_80548EE0[], lbl_80548F08[], lbl_80548F14[], lbl_80548F20[], lbl_80548F2C[], lbl_80548F38[], lbl_80548F44[], lbl_80548F50[], lbl_80548F5C[], lbl_80548F68[], lbl_80548F74[], lbl_80548F80[], lbl_80548F8C[], lbl_80548F98[], lbl_80548FA4[], lbl_80548FB0[], lbl_80548FBC[], lbl_80548FC8[], lbl_80548FD4[], lbl_80548FE0[], lbl_80548FEC[], lbl_80548FF8[], lbl_80549004[], lbl_80549010[], lbl_8054901C[], lbl_80549028[], lbl_80549034[], lbl_80549040[], lbl_8054904C[], lbl_80549058[], lbl_80549064[], lbl_80549070[], lbl_8054907C[], lbl_80549088[], lbl_80549094[], lbl_805490A0[], lbl_8049CD48[];   // vtables, chain nodes, name strings
extern "C" void* fn_803D0D80(void*, short);
extern "C" void* fn_803F66A8(void*, short);

// NONMATCHING: 96% the name argument (lbl_8049CD48+0xdf7) is computed before the object address in the original; the other 37 guards match
// 0x803F558C: one-time static initialiser of the font class kits (38 guarded registrations, see the blocks below)
extern "C" void fn_803F558C() {
    if (!lbl_8054EE5C) {
        fn_8040085C(&lbl_80548E9C, 12, 0, 0x20, lbl_8049CD48 + 0xdf7);
        *(void**)&lbl_80548E9C= (void*)lbl_8049CC38;
        __register_global_object(&lbl_80548E9C, (void*)fn_803F66A8, lbl_80548E90);
        lbl_8054EE5C = 1;
    }
    if (!lbl_8054EE5D) {
        fn_8040085C(&lbl_80548EC4, 12, 0, 0x20, lbl_8049CD48 + 0xdf7);
        *(void**)&lbl_80548EC4= (void*)lbl_8049CC44;
        __register_global_object(&lbl_80548EC4, (void*)fn_803F663C, lbl_80548EB8);
        lbl_8054EE5D = 1;
    }
    if (!lbl_8054EE5E) {
        fn_8040085C(&lbl_80548EEC, 12, 0, 0x20, lbl_8049CD48 + 0xdf7);
        *(void**)&lbl_80548EEC= (void*)lbl_8049CC50;
        __register_global_object(&lbl_80548EEC, (void*)fn_803F65D0, lbl_80548EE0);
        lbl_8054EE5E = 1;
    }
    if (!lbl_8054EB96) {
        fn_8040085C(&lbl_8053F380, 12, 0, 0x20, lbl_8049CD48 + 0xdf7);
        *(void**)&lbl_8053F380= (void*)lbl_80497690;
        __register_global_object(&lbl_8053F380, (void*)fn_8039C33C, lbl_80548F08);
        lbl_8054EB96 = 1;
    }
    if (!lbl_8054EB8E) {
        fn_8040085C(&lbl_8053F2A0, 12, 0, 0x20, lbl_8049CD48 + 0xdf7);
        *(void**)&lbl_8053F2A0= (void*)lbl_804974F0;
        __register_global_object(&lbl_8053F2A0, (void*)fn_8039BDBC, lbl_80548F14);
        lbl_8054EB8E = 1;
    }
    if (!lbl_8054EB9D) {
        fn_8040085C(&lbl_8053F444, 12, 0, 0x20, lbl_8049CD48 + 0xdf7);
        *(void**)&lbl_8053F444= (void*)lbl_80497538;
        __register_global_object(&lbl_8053F444, (void*)fn_8039C80C, lbl_80548F20);
        lbl_8054EB9D = 1;
    }
    if (!lbl_8054EC9C) {
        fn_8040085C(&lbl_80540388, 12, 0, 0x20, lbl_8049CD48 + 0xdf7);
        *(void**)&lbl_80540388= (void*)lbl_80499158;
        __register_global_object(&lbl_80540388, (void*)fn_803AFC68, lbl_80548F2C);
        lbl_8054EC9C = 1;
    }
    if (!lbl_8054ED94) {
        fn_8040085C(&lbl_805439A8, 12, 0, 0x20, lbl_8049CD48 + 0xdf7);
        *(void**)&lbl_805439A8= (void*)lbl_8049B1CC;
        __register_global_object(&lbl_805439A8, (void*)fn_803D0D80, lbl_80548F38);
        lbl_8054ED94 = 1;
    }
    if (!lbl_8054EE5F) {
        fn_804012AC(&lbl_8054EE48);
        lbl_8054EE48 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EE48);
        lbl_8054EE48 = (void*)lbl_8049CC18;
        fn_80402030(&lbl_8054EE48);
        __register_global_object(&lbl_8054EE48, (void*)fn_803F6570, lbl_80548F44);
        lbl_8054EE5F = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBAC) {
        fn_804012AC(&lbl_8054EB7C);
        lbl_8054EB7C = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB7C);
        lbl_8054EB7C = (void*)lbl_80497760;
        fn_80402030(&lbl_8054EB7C);
        __register_global_object(&lbl_8054EB7C, (void*)fn_8039D144, lbl_80548F50);
        lbl_8054EBAC = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBAB) {
        fn_804012AC(&lbl_8054EB78);
        lbl_8054EB78 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB78);
        lbl_8054EB78 = (void*)lbl_80497730;
        fn_80402030(&lbl_8054EB78);
        __register_global_object(&lbl_8054EB78, (void*)fn_8039D0AC, lbl_80548F5C);
        lbl_8054EBAB = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBAA) {
        fn_804012AC(&lbl_8054EB74);
        lbl_8054EB74 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB74);
        lbl_8054EB74 = (void*)lbl_80497700;
        fn_80402030(&lbl_8054EB74);
        __register_global_object(&lbl_8054EB74, (void*)fn_8039D014, lbl_80548F68);
        lbl_8054EBAA = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054ED82) {
        fn_804012AC(&lbl_8054ED74);
        lbl_8054ED74 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054ED74);
        lbl_8054ED74 = (void*)lbl_8049B028;
        fn_80402030(&lbl_8054ED74);
        __register_global_object(&lbl_8054ED74, (void*)fn_803CFD8C, lbl_80548F74);
        lbl_8054ED82 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054ED35) {
        fn_804012AC(&lbl_8054ED30);
        lbl_8054ED30 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054ED30);
        lbl_8054ED30 = (void*)lbl_8049A880;
        fn_80402030(&lbl_8054ED30);
        __register_global_object(&lbl_8054ED30, (void*)fn_803C8DB4, lbl_80548F80);
        lbl_8054ED35 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBA9) {
        fn_804012AC(&lbl_8054EB70);
        lbl_8054EB70 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB70);
        lbl_8054EB70 = (void*)lbl_804976D0;
        fn_80402030(&lbl_8054EB70);
        __register_global_object(&lbl_8054EB70, (void*)fn_8039CF7C, lbl_80548F8C);
        lbl_8054EBA9 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBA8) {
        fn_804012AC(&lbl_8054EB6C);
        lbl_8054EB6C = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB6C);
        lbl_8054EB6C = (void*)lbl_804976A0;
        fn_80402030(&lbl_8054EB6C);
        __register_global_object(&lbl_8054EB6C, (void*)fn_8039CEE4, lbl_80548F98);
        lbl_8054EBA8 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBA6) {
        fn_804012AC(&lbl_8054EB64);
        lbl_8054EB64 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB64);
        lbl_8054EB64 = (void*)lbl_80497640;
        fn_80402030(&lbl_8054EB64);
        __register_global_object(&lbl_8054EB64, (void*)fn_8039CDB4, lbl_80548FA4);
        lbl_8054EBA6 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBA7) {
        fn_804012AC(&lbl_8054EB68);
        lbl_8054EB68 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB68);
        lbl_8054EB68 = (void*)lbl_80497670;
        fn_80402030(&lbl_8054EB68);
        __register_global_object(&lbl_8054EB68, (void*)fn_8039CE4C, lbl_80548FB0);
        lbl_8054EBA7 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBA5) {
        fn_804012AC(&lbl_8054EB60);
        lbl_8054EB60 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB60);
        lbl_8054EB60 = (void*)lbl_80497610;
        fn_80402030(&lbl_8054EB60);
        __register_global_object(&lbl_8054EB60, (void*)fn_8039CD1C, lbl_80548FBC);
        lbl_8054EBA5 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054ED84) {
        fn_804012AC(&lbl_8054ED7C);
        lbl_8054ED7C = (void*)lbl_80497468;
        fn_80402030(&lbl_8054ED7C);
        lbl_8054ED7C = (void*)lbl_8049AFF8;
        fn_80402030(&lbl_8054ED7C);
        __register_global_object(&lbl_8054ED7C, (void*)fn_803CFCCC, lbl_80548FC8);
        lbl_8054ED84 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBA0) {
        fn_804012AC(&lbl_8054EB4C);
        lbl_8054EB4C = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB4C);
        lbl_8054EB4C = (void*)lbl_80497500;
        fn_80402030(&lbl_8054EB4C);
        __register_global_object(&lbl_8054EB4C, (void*)fn_8039CA24, lbl_80548FD4);
        lbl_8054EBA0 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBA4) {
        fn_804012AC(&lbl_8054EB5C);
        lbl_8054EB5C = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB5C);
        lbl_8054EB5C = (void*)lbl_804975E0;
        fn_80402030(&lbl_8054EB5C);
        __register_global_object(&lbl_8054EB5C, (void*)fn_8039CC84, lbl_80548FE0);
        lbl_8054EBA4 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBA3) {
        fn_804012AC(&lbl_8054EB58);
        lbl_8054EB58 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB58);
        lbl_8054EB58 = (void*)lbl_804975B0;
        fn_80402030(&lbl_8054EB58);
        __register_global_object(&lbl_8054EB58, (void*)fn_8039CBEC, lbl_80548FEC);
        lbl_8054EBA3 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EE60) {
        fn_804012AC(&lbl_8054EE4C);
        lbl_8054EE4C = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EE4C);
        lbl_8054EE4C = (void*)lbl_8049CCC0;
        fn_80402030(&lbl_8054EE4C);
        __register_global_object(&lbl_8054EE4C, (void*)fn_803F6510, lbl_80548FF8);
        lbl_8054EE60 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBAF) {
        fn_804012AC(&lbl_8054EB88);
        lbl_8054EB88 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB88);
        lbl_8054EB88 = (void*)lbl_804977C0;
        fn_80402030(&lbl_8054EB88);
        __register_global_object(&lbl_8054EB88, (void*)fn_8039D30C, lbl_80549004);
        lbl_8054EBAF = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EC9E) {
        fn_804012AC(&lbl_8054EC94);
        lbl_8054EC94 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EC94);
        lbl_8054EC94 = (void*)lbl_80499168;
        fn_80402030(&lbl_8054EC94);
        __register_global_object(&lbl_8054EC94, (void*)fn_803AFB9C, lbl_80549010);
        lbl_8054EC9E = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EB9F) {
        fn_804012AC(&lbl_8054EB48);
        lbl_8054EB48 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB48);
        lbl_8054EB48 = (void*)lbl_804974D0;
        fn_80402030(&lbl_8054EB48);
        __register_global_object(&lbl_8054EB48, (void*)fn_8039C98C, lbl_8054901C);
        lbl_8054EB9F = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EC9F) {
        fn_804012AC(&lbl_8054EC98);
        lbl_8054EC98 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EC98);
        lbl_8054EC98 = (void*)lbl_80499198;
        fn_80402030(&lbl_8054EC98);
        __register_global_object(&lbl_8054EC98, (void*)fn_803AFB3C, lbl_80549028);
        lbl_8054EC9F = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBAD) {
        fn_804012AC(&lbl_8054EB80);
        lbl_8054EB80 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB80);
        lbl_8054EB80 = (void*)lbl_80497780;
        fn_80402030(&lbl_8054EB80);
        __register_global_object(&lbl_8054EB80, (void*)fn_8039D1DC, lbl_80549034);
        lbl_8054EBAD = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054ED83) {
        fn_804012AC(&lbl_8054ED78);
        lbl_8054ED78 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054ED78);
        lbl_8054ED78 = (void*)lbl_8049B058;
        fn_80402030(&lbl_8054ED78);
        __register_global_object(&lbl_8054ED78, (void*)fn_803CFD2C, lbl_80549040);
        lbl_8054ED83 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBA2) {
        fn_804012AC(&lbl_8054EB54);
        lbl_8054EB54 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB54);
        lbl_8054EB54 = (void*)lbl_80497580;
        fn_80402030(&lbl_8054EB54);
        __register_global_object(&lbl_8054EB54, (void*)fn_8039CB54, lbl_8054904C);
        lbl_8054EBA2 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBAE) {
        fn_804012AC(&lbl_8054EB84);
        lbl_8054EB84 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB84);
        lbl_8054EB84 = (void*)lbl_804977A0;
        fn_80402030(&lbl_8054EB84);
        __register_global_object(&lbl_8054EB84, (void*)fn_8039D274, lbl_80549058);
        lbl_8054EBAE = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EBA1) {
        fn_804012AC(&lbl_8054EB50);
        lbl_8054EB50 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB50);
        lbl_8054EB50 = (void*)lbl_80497550;
        fn_80402030(&lbl_8054EB50);
        __register_global_object(&lbl_8054EB50, (void*)fn_8039CABC, lbl_80549064);
        lbl_8054EBA1 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054ED95) {
        fn_804012AC(&lbl_8054ED90);
        lbl_8054ED90 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054ED90);
        lbl_8054ED90 = (void*)lbl_8049B1D8;
        fn_80402030(&lbl_8054ED90);
        __register_global_object(&lbl_8054ED90, (void*)fn_803D0D20, lbl_80549070);
        lbl_8054ED95 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EB9E) {
        fn_804012AC(&lbl_8054EB44);
        lbl_8054EB44 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EB44);
        lbl_8054EB44 = (void*)lbl_804974A0;
        fn_80402030(&lbl_8054EB44);
        __register_global_object(&lbl_8054EB44, (void*)fn_8039C8F4, lbl_8054907C);
        lbl_8054EB9E = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EE61) {
        fn_804012AC(&lbl_8054EE50);
        lbl_8054EE50 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EE50);
        lbl_8054EE50 = (void*)lbl_8049CC60;
        fn_80402030(&lbl_8054EE50);
        __register_global_object(&lbl_8054EE50, (void*)fn_803F64B0, lbl_80549088);
        lbl_8054EE61 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EE62) {
        fn_804012AC(&lbl_8054EE54);
        lbl_8054EE54 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EE54);
        lbl_8054EE54 = (void*)lbl_8049CC80;
        fn_80402030(&lbl_8054EE54);
        __register_global_object(&lbl_8054EE54, (void*)fn_803F6450, lbl_80549094);
        lbl_8054EE62 = 1;
    }  // vts=2 fn80402030=2
    if (!lbl_8054EE63) {
        fn_804012AC(&lbl_8054EE58);
        lbl_8054EE58 = (void*)lbl_80497468;
        fn_80402030(&lbl_8054EE58);
        lbl_8054EE58 = (void*)lbl_8049CCA0;
        fn_80402030(&lbl_8054EE58);
        __register_global_object(&lbl_8054EE58, (void*)fn_803F63F0, lbl_805490A0);
        lbl_8054EE63 = 1;
    }  // vts=2 fn80402030=2

}

// 0x803F63F0: scalar deleting destructor (registrar base dtor, operator delete when del > 0)
extern "C" void* fn_803F63F0(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803F6450: same as fn_803F63F0
extern "C" void* fn_803F6450(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803F64B0: same as fn_803F63F0
extern "C" void* fn_803F64B0(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803F6510: same as fn_803F63F0
extern "C" void* fn_803F6510(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803F6570: same as fn_803F63F0
extern "C" void* fn_803F6570(void* self, short del) {
    if (self) {
        if (self) fn_804012E8(self, 0);
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

// 0x803F65D0: scalar deleting destructor (base dtor fn_804008CC, delete hook when del > 0)
extern "C" void* fn_803F65D0(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F663C: same as fn_803F65D0
extern "C" void* fn_803F663C(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F66A8: same as fn_803F65D0
extern "C" void* fn_803F66A8(void* self, short del) {
    if (self) {
        fn_804008CC(self, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x803F6714: address of a static object
extern "C" void* fn_803F6714() { return lbl_80549110; }

// 0x803F6720: same as fn_803F6714
extern "C" void* fn_803F6720() { return lbl_80549110; }
