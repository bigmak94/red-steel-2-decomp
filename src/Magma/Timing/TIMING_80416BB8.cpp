// Magma timing TU (packet D0780, speed mode = default "magma" profile, no extra header).
// Timing-strategy members 0x80416BB8-0x80417604: object init, the list walks of the timing strategy, and the
// one-line virtual forwards. Virtual calls are written as loads through the vtable (slot = (offset - 8) / 4).

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

struct S8 { void* a; void* b; };                   // 8-byte struct returned through a hidden pointer

// Virtual slots of the timing object: slot n sits at vtable offset 8 + 4n (two header words).
// VN: slots 0..56, no arguments. VA: the same slots with the argument of the calls in this TU.
struct VN {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
};
struct VA {
    virtual void s0(int);
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(void*);
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25(void*);
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36(void*);
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41(void*);
    virtual S8 s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
};

extern char lbl_8049FF40[];                        // vtable of the timing object (vptr value)
extern char lbl_804A0070[];                        // vtable of the timing object (vptr value)
extern void* lbl_8054ECB0;                         // global object pointer (small data)

extern "C" {
void fn_8041A5DC(void*);
int fn_803ADA3C(void*);
void* fn_803ADA44(void*, int);
void fn_8041A7D4(void*);
void* fn_8041C720(void*, int);
void fn_803C5BD0(void*, int, int);
int fn_803E20F8(void*, void*);
int fn_803E1E80(void*, void*);
int fn_803E1F44(void*, void*);
void fn_803D6310(void**, void*, int);
void fn_803B1364(S8*, void*, int*);
void fn_803B10CC(void*, S8*);
int fn_803EA060(void*, S8*);
int fn_803A9450(void*, void**, void**, void*);
void fn_803A8F74(void*, void*, void*);
void fn_804173D8(void*, void*);
void fn_80417444(void*, void*);
void* fn_8041B0D8(void*);
void fn_8041B0E0(void*, int);
}

// 0x80416BB8: clear the 256-byte object body (byte 0, then words, a halfword and a byte at the end)
// NONMATCHING: 53.2% the original is a CTR loop (li r0,0x1f; mtctr; bdnz); every loop form tried was fully unrolled or used subi/cmpwi/bne
extern "C" void fn_80416BB8(char* self) {
    self[0] = 0;
    char* p = self - 3;
    int i = 0;
    while (i++ != 31) {
        *(int*)(p + 4) = 0;
        p += 8;
        *(int*)p = 0;
    }
    *(int*)(p + 4) = 0;
    *(short*)(p + 8) = 0;
    *(char*)(p + 10) = 0;
}

// 0x80416BE8: constructor (vptr, counter 0, pointer)
extern "C" void fn_80416BE8(void* self, void* a) {
    *(void**)self = lbl_8049FF40;
    FLD(int, self, 4) = 0;
    FLD(void*, self, 8) = a;
}

// 0x80416C04: notify every element of list `obj` (count from fn_803ADA3C)
extern "C" void fn_80416C04(void* self, void* obj) {
    fn_8041A5DC(self);
    int n = fn_803ADA3C(obj);
    for (int i = 0; i < n; i++) {
        void* e = fn_803ADA44(obj, i);
        ((VA*)e)->s4(self);
    }
}

// 0x80416C8C: release slot at obj+0x1C (counter bump on success)
extern "C" void fn_80416C8C(void* self, void* obj) {
    if (FLD(void*, obj, 0x1c)) {
        if (fn_803E1E80(FLD(void*, self, 8), FLD(void*, obj, 0x1c)) == 0) {
            FLD(void*, obj, 0x1c) = 0;
            FLD(int, self, 4)++;
        }
    }
}

// 0x80416CF0: release the slot at obj+0x40, then the list handover through the vtable
// NONMATCHING: 99.6% the vtable pointer of obj is loaded into r5 instead of r12 (register allocation only)
extern "C" void fn_80416CF0(void* self, void* obj) {
    if (FLD(void*, obj, 0x40) && fn_803E20F8(FLD(void*, self, 8), FLD(void*, obj, 0x40)) == 0) {
        FLD(void*, obj, 0x40) = 0;
        FLD(short, obj, 0x3a) = -1;
        FLD(short, obj, 0x3c) = -1;
        FLD(short, obj, 0x3e) = -1;
        fn_803C5BD0(obj, 0, 1);
        FLD(int, self, 4)++;
    }
    S8 t2;
    S8 t; ((void (*)(S8*, void*))(*(void**)(*(char**)obj + 0xb0)))(&t, obj);
    int skip = 0;
    if (!t.a || !t.b) skip = 1;
    if (!skip) {
        ((void (*)(S8*, void*))(*(void**)(*(char**)obj + 0xb0)))(&t2, obj);
        if (fn_803EA060(lbl_8054ECB0, &t2) != 0) {
            ((VA*)obj)->s41(&t2);
        } else {
            FLD(int, self, 4)++;
        }
    }
}

// 0x80416E08: forward to fn_80417444 for slots 0..8 of obj (unrolled)
extern "C" void fn_80416E08(void* self, void* obj) {
    fn_80417444(self, fn_8041C720(obj, 0));
    fn_80417444(self, fn_8041C720(obj, 1));
    fn_80417444(self, fn_8041C720(obj, 2));
    fn_80417444(self, fn_8041C720(obj, 3));
    fn_80417444(self, fn_8041C720(obj, 4));
    fn_80417444(self, fn_8041C720(obj, 5));
    fn_80417444(self, fn_8041C720(obj, 6));
    fn_80417444(self, fn_8041C720(obj, 7));
    fn_80417444(self, fn_8041C720(obj, 8));
}

// 0x80416F14: call slot 4 of every element of the pointer array at arg+0x18 (count at arg+0x1C)
// NONMATCHING: 99.3% the index and the pointer step are allocated in the opposite order (register allocation)
extern "C" void fn_80416F14(void* self, void* arg) {
    fn_8041A7D4(self);
    for (int i = 0; i < FLD(int, arg, 0x1c); i++) {
        void* e = ((void**)FLD(void*, arg, 0x18))[i];
        ((VA*)e)->s4(self);
    }
}

// 0x80416F98: walk the object list of obj (count = obj+0x30->f4); decrement or release each entry
extern "C" void fn_80416F98(void* self, void* obj) {
    for (int i = 0; i < (FLD(void*, obj, 0x30) ? FLD(int, FLD(void*, obj, 0x30), 4) : 0); i++) {
        void* p;
        fn_803D6310(&p, obj, i);
        ((VA*)p)->s4(self);
        if (p) {
            if (FLD(int, p, 8) <= 1) {
                void* sub = (char*)p + 4;
                if (sub) ((VA*)sub)->s0(1);
            } else {
                FLD(int, p, 8) = FLD(int, p, 8) - 1;
            }
        }
    }
    ((VA*)self)->s25(obj);
    void* e = FLD(void*, obj, 0x14);
    ((VA*)e)->s36(obj);
}

// 0x8041709C: tail call of slot 36
extern "C" void fn_8041709C(void* self) { ((VN*)self)->s36(); }

// 0x804170AC: slot 3 of self, then slot 4 of obj+0x14 with self
extern "C" void fn_804170AC(void* self, void* obj) {
    ((VN*)self)->s3();
    void* e = FLD(void*, obj, 0x14);
    ((VA*)e)->s4(self);
}

// 0x80417108: release the sub-objects of obj (+0x24 list, +0x38, +0x40 slot)
// NONMATCHING: 98.5% the zero constant of the flag is allocated to r0 instead of r31 (register allocation)
extern "C" void fn_80417108(void* self, void* obj) {
    fn_804173D8(self, (char*)obj + 0x24);
    void* p = FLD(void*, obj, 0x38);
    if (p) ((VA*)p)->s0(1);
    FLD(void*, obj, 0x38) = 0;
    if (FLD(void*, obj, 0x40)) {
        if (fn_803E1E80(FLD(void*, self, 8), FLD(void*, obj, 0x40)) == 0) {
            FLD(void*, obj, 0x40) = 0;
            FLD(int, self, 4)++;
        }
    }
    int skip = 0;
    int z = 0;
    int z2;
    S8 t2;
    S8 t;
    fn_803B1364(&t, obj, &z);
    if (!t.a || !t.b) skip = 1;
    if (!skip) {
        z2 = 0;
        fn_803B1364(&t2, obj, &z2);
        if (fn_803EA060(lbl_8054ECB0, &t2) != 0) {
            fn_803B10CC(obj, &t2);
        } else {
            FLD(int, self, 4)++;
        }
    }
}

// 0x80417224: tail call of slot 13
extern "C" void fn_80417224(void* self) { ((VN*)self)->s13(); }
// 0x80417234: tail call of slot 14
extern "C" void fn_80417234(void* self) { ((VN*)self)->s14(); }
// 0x80417244: tail call of slot 15
extern "C" void fn_80417244(void* self) { ((VN*)self)->s15(); }
// 0x80417254: tail call of slot 16
extern "C" void fn_80417254(void* self) { ((VN*)self)->s16(); }
// 0x80417264: tail call of slot 13
extern "C" void fn_80417264(void* self) { ((VN*)self)->s13(); }

// 0x80417274: four sub-object lists, then the optional sub-objects (vtable slot 0) at +0x68, +0x84, +0xA0, +0xBC
extern "C" void fn_80417274(void* self, void* obj) {
    fn_804173D8(self, (char*)obj + 0x54);
    fn_804173D8(self, (char*)obj + 0x70);
    fn_804173D8(self, (char*)obj + 0x8c);
    fn_804173D8(self, (char*)obj + 0xa8);
    void* p = FLD(void*, obj, 0x68);
    if (p) ((VA*)p)->s0(1);
    FLD(void*, obj, 0x68) = 0;
    p = FLD(void*, obj, 0x84);
    if (p) ((VA*)p)->s0(1);
    FLD(void*, obj, 0x84) = 0;
    p = FLD(void*, obj, 0xa0);
    if (p) ((VA*)p)->s0(1);
    FLD(void*, obj, 0xa0) = 0;
    p = FLD(void*, obj, 0xbc);
    if (p) ((VA*)p)->s0(1);
    FLD(void*, obj, 0xbc) = 0;
}

// 0x80417374: release slot at obj+0x10 (counter bump on success)
extern "C" void fn_80417374(void* self, void* obj) {
    if (FLD(void*, obj, 0x10)) {
        if (fn_803E1F44(FLD(void*, self, 8), FLD(void*, obj, 0x10)) == 0) {
            FLD(void*, obj, 0x10) = 0;
            FLD(int, self, 4)++;
        }
    }
}

// 0x804173D8: look up obj+0x14 (fn_803A9450), bump the counter on failure, then fn_803A8F74
extern "C" void fn_804173D8(void* self, void* obj) {
    void* a;
    void* b;
    if (fn_803A9450(FLD(void*, obj, 0x14), &a, &b, FLD(void*, self, 8)) == 0) {
        FLD(int, self, 4)++;
    }
    fn_803A8F74(obj, a, b);
}

// 0x80417444: release slot of obj (fn_8041B0D8 returns the key)
extern "C" void fn_80417444(void* self, void* obj) {
    if (fn_8041B0D8(obj)) {
        void* k = fn_8041B0D8(obj);
        if (fn_803E1E80(FLD(void*, self, 8), k) == 0) {
            fn_8041B0E0(obj, 0);
            FLD(int, self, 4)++;
        }
    }
}

// 0x804174BC: constructor (vptr, counter 0, pointer)
extern "C" void fn_804174BC(void* self, void* a) {
    *(void**)self = lbl_804A0070;
    FLD(int, self, 4) = 0;
    FLD(void*, self, 8) = a;
}

// 0x804174D8: slot 56 of self, slot 4 of arg+0x14, then slot 4 of each element of arg+0x18 (count arg+0x1C)
// NONMATCHING: 99.5% the index and the pointer step are allocated in the opposite order (register allocation)
extern "C" void fn_804174D8(void* self, void* arg) {
    ((VN*)self)->s56();
    void* e = FLD(void*, arg, 0x14);
    ((VA*)e)->s4(self);
    for (int i = 0; i < FLD(int, arg, 0x1c); i++) {
        void* x = ((void**)FLD(void*, arg, 0x18))[i];
        ((VA*)x)->s4(self);
    }
}

// 0x80417580: tail call of slot 56
extern "C" void fn_80417580(void* self) { ((VN*)self)->s56(); }

// 0x80417590: slot 3 of self, then slot 4 of arg+0x10
extern "C" void fn_80417590(void* self, void* arg) {
    ((VN*)self)->s3();
    void* e = FLD(void*, arg, 0x10);
    if (e) ((VA*)e)->s4(self);
}

// 0x804175F4: tail call of slot 3
extern "C" void fn_804175F4(void* self) { ((VN*)self)->s3(); }
