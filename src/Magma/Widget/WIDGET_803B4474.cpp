// Magma widget class kit and state machine (packet D0636, speed mode = default "magma" profile).
// Object layout (MgmWidget): vptr 0x00, 0x28/0x2C interface pointers, 0x68 u32, 0x70 byte flag, 0x74 u32.
// Vtable lbl_804996E0 (class kit of the widget class): virtual slot i is called at offset 8 + 4*i.

extern unsigned long lbl_80551018;                  // class id of the widget class (returned by fn_803B4474)
extern void* lbl_80551100;                          // argument of the virtual lookup in fn_803B4950
extern char lbl_804996E0[];                         // vtable of the widget class
extern unsigned long lbl_80448A60[];                // table of 4 state values (0,1,2,3)

// Interface of the objects reached through virtual calls (only the used slots have real signatures).
struct Iface {
    virtual void v0(); virtual void* v1(void* key); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(void* a);
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(void* p, long n);
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(void* p, long n);
    virtual long v26(void* p);
    virtual void v27();
    virtual void* v28();
    virtual void v29(); virtual void v30();
    virtual void v31();
    virtual void v32();
};

struct MgmWidget {
    void* vptr;                                     // 0x00
    char pad04[0x28 - 0x04];
    Iface* p28;                                     // 0x28
    Iface* p2C;                                     // 0x2C
    char pad30[0x68 - 0x30];
    unsigned long u68;                              // 0x68
    char pad6c[0x70 - 0x6c];
    unsigned char b70;                              // 0x70
    char pad71[0x74 - 0x71];
    unsigned long u74;                              // 0x74
};

struct MgmFlags {                                   // byte at 0x12, bits named by their value
    unsigned char f80:1; unsigned char f40:1; unsigned char f20:1; unsigned char f10:1;
    unsigned char f08:1; unsigned char f04:1; unsigned char f02:1; unsigned char f01:1;
};

struct MgmRec {                                     // record written by the state functions
    char pad00[0x0c];
    unsigned long w0c;                              // 0x0c
    char pad10[2];
    MgmFlags flags12;                               // 0x12: f80 read, f40/f20/f10/f04 written
};

struct MgmCtx {                                     // request context
    unsigned long w0;                               // 0x00: bit 0x01 = present
    char pad04[2];
    unsigned char b6;                               // 0x06
    unsigned char pad7;
    unsigned char b8;                               // 0x08
};

struct MgmRes {                                     // result of the p2C lookup
    char pad00[0x44];
    unsigned long w44;                              // 0x44
    char pad48[4];
    unsigned char b4c;                              // 0x4c
};

extern "C" {
void fn_803B3C84(void* self);                       // base constructor
void fn_803B3CE4(void* self);                       // base method (tail-called by fn_803B44C0)
void fn_803B3FCC(void* self);
void fn_803C7FE8(void* self);
void fn_803C7FF0(void* self);
void fn_803C7FF8(void* self);
void fn_803C8000(void* self);
void fn_803C8018(void* self);
void fn_803C8020(void* self);
long fn_803B4A70(void* self, long index, void* ctx);
long fn_803D5B9C(void* r3, void* a, void* ctx);
void fn_803CBCB8(void* res, void* a, long flag, void* p);
unsigned long fn_803CBD54(void* res, unsigned long key);
void fn_803B4950(MgmWidget* self, Iface* a, long flag);
}

// 0x803B4474: class id of the widget class
extern "C" unsigned long fn_803B4474() { return lbl_80551018; }

// 0x803B447C: constructor (base constructor, vptr, state word = 0)
extern "C" MgmWidget* fn_803B447C(MgmWidget* self) {
    fn_803B3C84(self);
    self->vptr = lbl_804996E0;
    self->u74 = 0;
    return self;
}

// 0x803B44C0: tail call of the base method
extern "C" void fn_803B44C0(void* self) { fn_803B3CE4(self); }

// 0x803B44C4: (a, b) -> b->v15(a)
extern "C" void fn_803B44C4(void* a, Iface* b) { b->v15(a); }

// 0x803B44E0: empty virtual
extern "C" void fn_803B44E0() {}

// 0x803B44E4: (a, b) -> b->v15(a) (same as fn_803B44C4)
extern "C" void fn_803B44E4(void* a, Iface* b) { b->v15(a); }

// 0x803B4500: loop over the state table, then the two pending checks
// NONMATCHING: 95.9% prologue/epilogue: original uses _savegpr_27/_restgpr_27, magma profile (use_lmw_stmw on) emits stmw/lmw; body matches
extern "C" long fn_803B4500(MgmWidget* self, Iface* a, MgmCtx* ctx, MgmRec* rec) {
    fn_803C7FE8(self);
    long i = 0;
    while (1) {
        if (fn_803B4A70(self, i, ctx) != 0) {
            rec->w0c = lbl_80448A60[i];
            rec->flags12.f20 = 1;
            return 1;
        }
        i++;
        if (i >= 4) break;
    }
    long r31 = fn_803B4A70(self, 4, ctx);
    long r3 = fn_803B4A70(self, 5, ctx);
    if (r31 != 0 || r3 != 0) {
        void* t = a->v8();
        if (fn_803D5B9C(t, a, ctx) != 0) {
            rec->flags12.f40 = 1;
            rec->flags12.f10 = 1;
            unsigned char sp = ctx->b6;
            a->v19(&sp, 1);
        }
        return 1;
    }
    return 0;
}

// 0x803B4638: like fn_803B4500 for the other pair of states
// NONMATCHING: 95.1% same prologue/epilogue difference as fn_803B4500 (body matches)
extern "C" long fn_803B4638(MgmWidget* self, Iface* a, MgmCtx* ctx, MgmRec* rec) {
    fn_803C7FF0(self);
    long r31 = fn_803B4A70(self, 4, ctx);
    long r3 = fn_803B4A70(self, 5, ctx);
    if (r31 != 0 || r3 != 0) {
        rec->flags12.f40 = 0;
        rec->flags12.f10 = 1;
        unsigned char sp = ctx->b6;
        a->v19(&sp, 0);
        if (!rec->flags12.f80) {
            if (r31 != 0) a->v31();
            else a->v32();
        }
        return 1;
    }
    return 0;
}

// 0x803B473C: if ctx has its present bit, a->v19(&ctx->b8, 1)
extern "C" long fn_803B473C(void* self, Iface* a, MgmCtx* ctx) {
    fn_803C7FF8(self);
    if (ctx->w0 & 1) {
        unsigned char sp = ctx->b8;
        a->v19(&sp, 1);
        return 1;
    }
    return 0;
}

// 0x803B47B4: a->v19(&b8, 0) and, if the record is not flagged, a->v26(&b8) == 0 sets flag 0x04
// NONMATCHING: 100.0% the two byte locals sit at 0x9/0x8 instead of 0xc/0x8 (stack slot allocation)
extern "C" long fn_803B47B4(void* self, Iface* a, MgmCtx* ctx, MgmRec* rec) {
    fn_803C8000(self);
    if (ctx->w0 & 1) {
        unsigned char sp1 = ctx->b8;
        a->v19(&sp1, 0);
        if (!rec->flags12.f80) {
            unsigned char sp2 = ctx->b8;
            if (a->v26(&sp2) == 0) rec->flags12.f04 = 1;
        }
        return 1;
    }
    return 0;
}

// 0x803B4880: a->v25(&ctx->b8, 1)
extern "C" long fn_803B4880(void* self, Iface* a, MgmCtx* ctx) {
    fn_803C8018(self);
    unsigned char sp = ctx->b8;
    a->v25(&sp, 1);
    return 1;
}

// 0x803B48E0: a->v25(&ctx->b8, 0)
extern "C" long fn_803B48E0(void* self, Iface* a, MgmCtx* ctx) {
    fn_803C8020(self);
    unsigned char sp = ctx->b8;
    a->v25(&sp, 0);
    return 1;
}

// 0x803B4940: fn_803B4950(self, a, 0)
extern "C" void fn_803B4940(MgmWidget* self, Iface* a) { fn_803B4950(self, a, 0); }

// 0x803B4948: fn_803B4950(self, a, 1)
extern "C" void fn_803B4948(MgmWidget* self, Iface* a) { fn_803B4950(self, a, 1); }

// 0x803B4950: looks up a sub-object through p2C, then copies its state into self
// NONMATCHING: 92.7% saved pointers r30/r31 swapped (register allocation) plus the prologue difference of fn_803B4500
extern "C" void fn_803B4950(MgmWidget* self, Iface* a, long flag) {
    MgmRes* r30;
    if (self->p2C != 0) r30 = (MgmRes*)self->p2C->v1(lbl_80551100);
    else r30 = 0;
    if (r30 != 0) {
        void* r31 = self->p28->v8();
        void* r4 = a->v28();
        fn_803CBCB8(r30, r4, flag, r31);
        self->u68 = r30->w44;
        self->u74 = fn_803CBD54(r30, r30->w44);
        self->b70 = r30->b4c;
    }
}

// 0x803B4A1C: clears the pending flag when the range [u68, u68+n) reaches u74, then fn_803B3FCC
// NONMATCHING: 99.3% the end value is kept in r4 instead of r7 (register choice)
extern "C" long fn_803B4A1C(MgmWidget* self, void* unused, unsigned long n) {
    if (self->b70 != 0) {
        unsigned long end = self->u74;
        if (self->u68 < end) {
            if (n + self->u68 >= end) self->b70 = 0;
        }
    }
    fn_803B3FCC(self);
    return 1;
}
