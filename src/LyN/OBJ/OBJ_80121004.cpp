// Engine MDF (model/graphic base) callback list, load and script natives of packet D0451: main.dol 0x80121004-0x80121E80.
// MDF: vptr, flags @4, u8/ua/uc/ue @8..0E, u10/u12 @10/12, f14 @14, owner OBJ* @18, callback list head @1C.
// Callback node (0x24 bytes allocated): fn @0, id @4, data @8/C/10/14, flags @18 (0x10 = delete pending,
// 1/2/4/8 = data pointers @8/C/10/14 are freed with the node), next @1C.
// Virtual slots are modelled as dummy declarations: slot offset = 8 + 4*index.
// This file does not include lyn.h: OBJ, MDF and ViD are declared locally with the layouts used here.

struct BV_BoundingVolume;
struct OBJ;
struct MDF;
struct MDFNode;
struct MDFGeo;
struct ViD_tt_EngCallback_;

struct TOOarray { void* data; unsigned long stride; unsigned long x8; unsigned long count; };

// Engine object (only the fields used by this packet).
struct OBJ {
    char p0[0x14];
    unsigned long f14;                             // 0x14 flags
    void UpdateBVChange(BV_BoundingVolume* b);
};

// Callback list node.
struct ViD_tt_EngCallback_ {
    void (*fn)(ViD_tt_EngCallback_*, void*);       // 0x00
    unsigned long id;                              // 0x04
    unsigned long a8, ac, a10, a14;                // 0x08 .. 0x14 (data; 0x08..0x14 freed when flagged)
    unsigned long flags;                           // 0x18
    ViD_tt_EngCallback_* next;                     // 0x1C
};

// Object reached through MDF virtual slot 0x68 (its 0xB8 field points at a geometry object).
struct MDFNode {
    char p0[0xb8];
    MDFGeo* geo;                                   // 0xB8
};

// Geometry object (virtual slots 0x10, 0x14, 0x38 are used here).
struct MDFGeo {
    virtual void g0();
    virtual void g1();
    virtual void* g2(long a);                      // slot 0x10
    virtual void* g3();                            // slot 0x14
    virtual void g4();
    virtual void g5();
    virtual void g6();
    virtual void g7();
    virtual void g8();
    virtual void g9();
    virtual void g10();
    virtual void g11();
    virtual void g12();                            // slot 0x38
};

struct MDF {
    // Virtual slots first (CodeWarrior puts the vptr where the first virtual is declared), index = (slot - 8) / 4.
    virtual void v0();
    virtual void v1();
    virtual long v2();                             // slot 0x10
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17(long a);                      // slot 0x4C
    virtual void v18(long a);                      // slot 0x50
    virtual void v19();
    virtual void v20();
    virtual void v21();                            // slot 0x5C
    virtual void v22();
    virtual void v23();
    virtual MDFNode* v24();                        // slot 0x68
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42(long a, long b);              // slot 0xB0
    virtual void v43(long a);                      // slot 0xB4

    unsigned long f4;                              // 0x04
    unsigned short u8, ua, uc, ue;                 // 0x08 0x0A 0x0C 0x0E
    unsigned short u10, u12;                       // 0x10 0x12
    unsigned long f14;                             // 0x14
    OBJ* owner;                                    // 0x18
    ViD_tt_EngCallback_* cbs;                      // 0x1C callback list head

    void u32_AddCallback(void (*fn)(ViD_tt_EngCallback_*, void*), unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f);
    void DestroyOneCallBack(ViD_tt_EngCallback_* cb);
    void DelCallbackDelayed(unsigned long h);
    void DelAllCallback();
    void CallCallback(unsigned long id, void* data);
    void ChangeControlRender(unsigned long a);
    void CleanGeometricData();
    void FullUpdateGraphicInstances();
    void* po_GetGeometric(long id);
};

struct ViD {
    MDF* po_ModifierFindByID(TOOarray* arr, unsigned short id, unsigned long flag);
    MDF* po_ModifierGetByType(TOOarray* arr, unsigned short type, unsigned long flag);
};

struct SCR_Native { char* (*fn)(char*); unsigned long id; unsigned long pad; };

extern ViD* lbl_8054DD84;                          // ViD singleton (universe)
extern char lbl_804A807C[0x480];                   // engine heap
extern char lbl_804B2904[0x28];                    // script native table

extern "C" void* memset(void* d, long c, unsigned long n);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long* fn_802CC540(long);
extern "C" void fn_80025B18(void* table, unsigned long id, SCR_Native* e);
extern "C" long fn_80031E0C(void* p);
extern "C" unsigned long fn_8002CCDC(void* cur, long a, long b, long c);
extern "C" unsigned short fn_8002CC1C(void* cur, long a, long b);
extern "C" void fn_8002DD9C(void* a, void* cur, unsigned char b, const char* c);
long Priv_ReadDOEu16(unsigned short* a, void** cur, unsigned char b, const char* c);
extern "C" OBJ* fn_800817F0();
extern "C" long fn_8007E2C0();
extern "C" void fn_8007E434(long v);
unsigned long LOA_u32_GetRefCount(void* p);

// ---- 0x80121004: owner test (virtual slot 0x10), then ref count of p or fn_80031E0C(p).
extern "C" long fn_80121004(MDF* m, void* p) {
    long r31 = 0;
    if (m->owner != 0) {
        if (m->v2() != 0) r31 = 1;
    }
    if (r31 != 0) return LOA_u32_GetRefCount(p) == 0;
    return fn_80031E0C(p);
}

// ---- 0x8012107C: copy the flags and the three shorts of src into dst, owner from the argument.
extern "C" void fn_8012107C(MDF* src, OBJ* owner, MDF* dst) {
    dst->f4 = src->f4;
    dst->owner = owner;
    dst->uc = src->uc;
    dst->u10 = src->u10;
    dst->u12 = src->u12;
}

// ---- 0x801210A4: reset the flags, clear the callback list, then re-notify the state changes (slots 0xB0/0xB4).
// NONMATCHING: 96% register allocation of the flag temporaries (logic verified)
extern "C" void fn_801210A4(MDF* m) {
    unsigned long orig = m->f4;
    if (orig & 1) m->f4 = orig | 2; else m->f4 = orig & ~2UL;
    unsigned long f = m->f4;
    if (f & 4) m->f4 = f | 8; else m->f4 = f & ~8UL;
    f = m->f4;
    m->u12 = 0;
    m->f4 = f & ~0x400UL;
    m->u10 = 0;
    m->DelAllCallback();
    if (!(orig & 2)) {
        if (m->f4 & 2) {
            if ((m->f4 & 0x40) || (m->owner && (m->owner->f14 & 0x400))) m->v42(1, 0);
        }
    } else {
        if (!(m->f4 & 2)) {
            if ((m->f4 & 0x40) || (m->owner && (m->owner->f14 & 0x400))) m->v42(0, 0);
        }
    }
    if (!(orig & 8)) {
        if (m->f4 & 8) {
            if ((m->f4 & 0x40) || (m->owner && (m->owner->f14 & 0x40))) m->v43(1);
        }
    } else {
        if (!(m->f4 & 8)) {
            if ((m->f4 & 0x40) || (m->owner && (m->owner->f14 & 0x40))) m->v43(0);
        }
    }
}

// ---- 0x801212AC: push a callback node (0x24 bytes, pool chosen by the heap context) onto the list head.
void MDF::u32_AddCallback(void (*fn)(ViD_tt_EngCallback_*, void*), unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long e, unsigned long f) {
    unsigned long* ctx = fn_802CC540(0);
    char* heap = lbl_804A807C;
    unsigned long idx = ctx ? ctx[*(unsigned long*)(heap + 0x388)] : 0;
    void* pool = *(void**)(heap + idx * 0x2c + 0x3c);
    ViD_tt_EngCallback_* n = (ViD_tt_EngCallback_*)fn_800400DC(heap, 0x24, pool);
    n->id = a;
    n->a8 = b;
    n->ac = c;
    n->a10 = d;
    n->a14 = e;
    n->next = this->cbs;
    n->fn = fn;
    n->flags = f;
    this->cbs = n;
}

// ---- 0x8012135C: free the data blocks flagged in the node, then the node.
void MDF::DestroyOneCallBack(ViD_tt_EngCallback_* cb) {
    if (cb->flags & 1) fn_800403C4(lbl_804A807C, (void*)cb->a8);
    if (cb->flags & 2) fn_800403C4(lbl_804A807C, (void*)cb->ac);
    if (cb->flags & 4) fn_800403C4(lbl_804A807C, (void*)cb->a10);
    if (cb->flags & 8) fn_800403C4(lbl_804A807C, (void*)cb->a14);
    fn_800403C4(lbl_804A807C, cb);
}

// ---- 0x80121414: flag the node whose address equals h as delete-pending.
void MDF::DelCallbackDelayed(unsigned long h) {
    for (ViD_tt_EngCallback_* n = this->cbs; n != 0; n = n->next) {
        if ((unsigned long)n == h) {
            n->flags |= 0x10;
            return;
        }
    }
}

// ---- 0x80121444: destroy every node of the list.
void MDF::DelAllCallback() {
    while (this->cbs != 0) {
        ViD_tt_EngCallback_* n = this->cbs;
        ViD_tt_EngCallback_* nx = n->next;
        DestroyOneCallBack(n);
        this->cbs = nx;
    }
}

// ---- 0x8012148C: walk the list; remove delete-pending nodes, call the matching ones, flag the two special ids.
// NONMATCHING: 99.9% branch layout of the else path (logic verified)
void MDF::CallCallback(unsigned long id, void* data) {
    ViD_tt_EngCallback_* nx;
    ViD_tt_EngCallback_* n = this->cbs;
    ViD_tt_EngCallback_* prev = 0;
    while (n != 0) {
        unsigned long fl = n->flags;
        nx = n->next;
        if (fl & 0x10) {
            if (prev == 0) this->cbs = nx;
            else prev->next = nx;
            DestroyOneCallBack(n);
            n = nx;
            continue;
        }
        if (n->id == id) n->fn(n, data);
        if (n->id == 0x001BFFFF || n->id == 0x001CFFFF) n->flags |= 0x10;
        prev = n;
        n = nx;
    }
}

// ---- 0x8012155C: tail call of virtual slot 0x4C with argument 0.
void MDF::ChangeControlRender(unsigned long) {
    v17(0);
}

// ---- 0x80121570: geometry object of the virtual node (slot 0x68), its slot 0x38.
void MDF::CleanGeometricData() {
    MDFNode* n = v24();
    if (n != 0) {
        MDFGeo* g = n->geo;
        if (g != 0) g->g12();
    }
}

// ---- 0x801215C0: empty function (blr).
extern "C" void fn_801215C0(void) {
}

// ---- 0x801215C4: refresh (slots 0x4C(2), 0x5C), then slot 0x50(0) or the owner bounding volume update.
void MDF::FullUpdateGraphicInstances() {
    v17(2);
    v21();
    if (!(f4 & 0x40)) {
        owner->UpdateBVChange(0);
    } else {
        v18(0);
    }
}

// ---- 0x8012164C: geometry object for id (id == -1 selects slot 0x14, else slot 0x10 with the id).
// NONMATCHING: 91% block layout around the null checks (logic verified)
void* MDF::po_GetGeometric(long id) {
    MDFNode* n = v24();
    if (n != 0) {
        MDFGeo* g = n->geo;
        if (g != 0) {
            if (id == -1) return g->g3();
            return g->g2(id);
        }
    }
    return 0;
}

// ---- 0x801216DC: store the owner, return 0.
extern "C" long fn_801216DC(MDF* self, OBJ* owner) {
    self->owner = owner;
    return 0;
}

// ---- 0x801216E8: read the flags and the shorts of a load record from the cursor; returns the advanced cursor.
// NONMATCHING: 95% scheduling of the flag ops and the call arguments (logic verified)
extern "C" unsigned long* fn_801216E8(MDF* self, unsigned long* cur, unsigned long) {
    unsigned long v = fn_8002CCDC(&cur, 2, 0, 0);
    unsigned long fl = v | 2;
    fl |= 8;
    fl &= ~0x20UL;
    self->f4 = fl;
    self->u8 = fn_8002CC1C(&cur, 2, 0);
    unsigned short b = fn_8002CC1C(&cur, 2, 0);
    self->ua = b;
    self->uc = 0;
    if (b == 0xffff) {
        self->ua = fn_8002CC1C(&cur, 2, 0);
        self->uc = fn_8002CC1C(&cur, 2, 0);
        unsigned short e = fn_8002CC1C(&cur, 2, 0);
        self->ue = e;
        if (e >= 1) {
            Priv_ReadDOEu16(0, (void**)&cur, 1, 0);
            fn_8002DD9C(0, &cur, 1, 0);
        }
    }
    return cur;
}

// ---- 0x801217E8: empty function (blr).
extern "C" void fn_801217E8(MDF* self, unsigned long) {
}

// ---- 0x801217EC: register the 27 script natives of the base table (12-byte entries: fn, id, 0).
extern "C" char* fn_801221E4(char* pc);
extern "C" char* fn_8012233C(char* pc);
extern "C" char* fn_8012241C(char* pc);
extern "C" char* fn_80122520(char* pc);
extern "C" char* fn_8012261C(char* pc);
extern "C" char* fn_80122744(char* pc);
extern "C" char* fn_8012287C(char* pc);
extern "C" char* fn_801229DC(char* pc);
extern "C" char* fn_80122AF8(char* pc);
extern "C" char* fn_80122BEC(char* pc);
extern "C" char* fn_80122CB0(char* pc);
extern "C" char* fn_80122D6C(char* pc);
extern "C" char* fn_80122E20(char* pc);
extern "C" char* fn_801220F0(char* pc);
extern "C" char* fn_80122EE4(char* pc);
extern "C" char* fn_80122FC0(char* pc);
extern "C" char* fn_80121DAC(char* pc);
extern "C" char* fn_80121E24(char* pc);
extern "C" char* fn_80121E94(char* pc);
extern "C" char* fn_80121F44(char* pc);
extern "C" char* fn_80121EE4(char* pc);
extern "C" char* fn_8012200C(char* pc);
extern "C" char* fn_80123098(char* pc);
extern "C" char* fn_80123250(char* pc);
extern "C" char* fn_80123320(char* pc);
extern "C" char* fn_80123430(char* pc);
extern "C" char* fn_80123160(char* pc);

// NONMATCHING: 98.8% scheduling of the table address loads (logic verified)
extern "C" void fn_801217EC(void) {
    SCR_Native e0;
    SCR_Native e1;
    SCR_Native e2;
    SCR_Native e3;
    SCR_Native e4;
    SCR_Native e5;
    SCR_Native e6;
    SCR_Native e7;
    SCR_Native e8;
    SCR_Native e9;
    SCR_Native e10;
    SCR_Native e11;
    SCR_Native e12;
    SCR_Native e13;
    SCR_Native e14;
    SCR_Native e15;
    SCR_Native e16;
    SCR_Native e17;
    SCR_Native e18;
    SCR_Native e19;
    SCR_Native e20;
    SCR_Native e21;
    SCR_Native e22;
    SCR_Native e23;
    SCR_Native e24;
    SCR_Native e25;
    SCR_Native e26;
    memset(&e0, 0, 0xc);
    e0.fn = fn_801221E4; e0.id = 0x3A9AFFFF; fn_80025B18(lbl_804B2904, 0x3A9AFFFF, &e0);
    memset(&e1, 0, 0xc);
    e1.fn = fn_8012233C; e1.id = 0x3A9BFFFF; fn_80025B18(lbl_804B2904, 0x3A9BFFFF, &e1);
    memset(&e2, 0, 0xc);
    e2.fn = fn_8012241C; e2.id = 0x3A9CFFFF; fn_80025B18(lbl_804B2904, 0x3A9CFFFF, &e2);
    memset(&e3, 0, 0xc);
    e3.fn = fn_80122520; e3.id = 0x3A9DFFFF; fn_80025B18(lbl_804B2904, 0x3A9DFFFF, &e3);
    memset(&e4, 0, 0xc);
    e4.fn = fn_8012261C; e4.id = 0x3A9EFFFF; fn_80025B18(lbl_804B2904, 0x3A9EFFFF, &e4);
    memset(&e5, 0, 0xc);
    e5.fn = fn_80122744; e5.id = 0x3A9FFFFF; fn_80025B18(lbl_804B2904, 0x3A9FFFFF, &e5);
    memset(&e6, 0, 0xc);
    e6.fn = fn_8012287C; e6.id = 0x3AA0FFFF; fn_80025B18(lbl_804B2904, 0x3AA0FFFF, &e6);
    memset(&e7, 0, 0xc);
    e7.fn = fn_801229DC; e7.id = 0x3AA1FFFF; fn_80025B18(lbl_804B2904, 0x3AA1FFFF, &e7);
    memset(&e8, 0, 0xc);
    e8.fn = fn_80122AF8; e8.id = 0x3AA2FFFF; fn_80025B18(lbl_804B2904, 0x3AA2FFFF, &e8);
    memset(&e9, 0, 0xc);
    e9.fn = fn_80122BEC; e9.id = 0x3AA3FFFF; fn_80025B18(lbl_804B2904, 0x3AA3FFFF, &e9);
    memset(&e10, 0, 0xc);
    e10.fn = fn_80122CB0; e10.id = 0x3AA4FFFF; fn_80025B18(lbl_804B2904, 0x3AA4FFFF, &e10);
    memset(&e11, 0, 0xc);
    e11.fn = fn_80122D6C; e11.id = 0x3AA5FFFF; fn_80025B18(lbl_804B2904, 0x3AA5FFFF, &e11);
    memset(&e12, 0, 0xc);
    e12.fn = fn_80122E20; e12.id = 0x3AA6FFFF; fn_80025B18(lbl_804B2904, 0x3AA6FFFF, &e12);
    memset(&e13, 0, 0xc);
    e13.fn = fn_801220F0; e13.id = 0x3AA7FFFF; fn_80025B18(lbl_804B2904, 0x3AA7FFFF, &e13);
    memset(&e14, 0, 0xc);
    e14.fn = fn_80122EE4; e14.id = 0x3AA8FFFF; fn_80025B18(lbl_804B2904, 0x3AA8FFFF, &e14);
    memset(&e15, 0, 0xc);
    e15.fn = fn_80122FC0; e15.id = 0x3AA9FFFF; fn_80025B18(lbl_804B2904, 0x3AA9FFFF, &e15);
    memset(&e16, 0, 0xc);
    e16.fn = fn_80121DAC; e16.id = 0x3AAAFFFF; fn_80025B18(lbl_804B2904, 0x3AAAFFFF, &e16);
    memset(&e17, 0, 0xc);
    e17.fn = fn_80121E94; e17.id = 0x3AABFFFF; fn_80025B18(lbl_804B2904, 0x3AABFFFF, &e17);
    memset(&e18, 0, 0xc);
    e18.fn = fn_80121F44; e18.id = 0x3AACFFFF; fn_80025B18(lbl_804B2904, 0x3AACFFFF, &e18);
    memset(&e19, 0, 0xc);
    e19.fn = fn_80121E24; e19.id = 0x3AADFFFF; fn_80025B18(lbl_804B2904, 0x3AADFFFF, &e19);
    memset(&e20, 0, 0xc);
    e20.fn = fn_80121EE4; e20.id = 0x3AAEFFFF; fn_80025B18(lbl_804B2904, 0x3AAEFFFF, &e20);
    memset(&e21, 0, 0xc);
    e21.fn = fn_8012200C; e21.id = 0x3AAFFFFF; fn_80025B18(lbl_804B2904, 0x3AAFFFFF, &e21);
    memset(&e22, 0, 0xc);
    e22.fn = fn_80123098; e22.id = 0x3AB0FFFF; fn_80025B18(lbl_804B2904, 0x3AB0FFFF, &e22);
    memset(&e23, 0, 0xc);
    e23.fn = fn_80123250; e23.id = 0x3AB1FFFF; fn_80025B18(lbl_804B2904, 0x3AB1FFFF, &e23);
    memset(&e24, 0, 0xc);
    e24.fn = fn_80123320; e24.id = 0x3AB2FFFF; fn_80025B18(lbl_804B2904, 0x3AB2FFFF, &e24);
    memset(&e25, 0, 0xc);
    e25.fn = fn_80123430; e25.id = 0x3AB3FFFF; fn_80025B18(lbl_804B2904, 0x3AB3FFFF, &e25);
    memset(&e26, 0, 0xc);
    e26.fn = fn_80123160; e26.id = 0x3AB4FFFF; fn_80025B18(lbl_804B2904, 0x3AB4FFFF, &e26);
}


// ---- 0x80121D90: MDF lookup by id on the object's modifier array (tail call into the ViD universe).
MDF* OBJ_MDFGetByID_C(OBJ* o, long id, long flag) {
    return lbl_8054DD84->po_ModifierFindByID((TOOarray*)((char*)o + 0x2c), (unsigned short)id, (unsigned long)flag);
}

// ---- 0x80121DAC: script native, pops flag then id, pushes the MDF found by id (returns pc + 4).
extern "C" char* fn_80121DAC(char* pc) {
    OBJ* obj = fn_800817F0();
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    MDF* m = lbl_8054DD84->po_ModifierFindByID((TOOarray*)((char*)obj + 0x2c), (unsigned short)b, (unsigned long)a);
    fn_8007E434((long)m);
    return pc + 4;
}

// ---- 0x80121E08: MDF lookup by type on the object's modifier array (tail call into the ViD universe).
MDF* OBJ_MDFGet_C(OBJ* o, long type, long flag) {
    return lbl_8054DD84->po_ModifierGetByType((TOOarray*)((char*)o + 0x2c), (unsigned short)type, (unsigned long)flag);
}

// ---- 0x80121E24: script native, pops flag then type, pushes the MDF found by type (returns pc + 4).
extern "C" char* fn_80121E24(char* pc) {
    OBJ* obj = fn_800817F0();
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    MDF* m = lbl_8054DD84->po_ModifierGetByType((TOOarray*)((char*)obj + 0x2c), (unsigned short)b, (unsigned long)a);
    fn_8007E434((long)m);
    return pc + 4;
}
