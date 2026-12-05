// K3D splash/texture-list helpers (0x8027D688-0x8027E3DC, part of the renderer TU).
// lbl_804A807C = dynamic pool heap (fn_800400DC = alloc, fn_800404E8 = realloc, fn_800403C4 = free),
// lbl_8054E170 = current BIG/loader handle, lbl_8054E178 = K3D video root (virtual dispatch),
// lbl_8054E180 = loader-busy flag, lbl_8054F060 = 0.0f.

struct K3D_texture;
struct K3D_texturelist;
struct BIG_S;
struct _GXTexObj;
struct _GXTlutObj;
struct TPLPalette;

struct _GXColor { unsigned char r, g, b, a; };

extern char lbl_804A807C[0x480];
extern BIG_S* lbl_8054E170;
extern unsigned long lbl_8054E180;
extern float lbl_8054F060;

// K3D video root: only the two virtual slots used here (vtable slot at 8 + 4*index).
struct K3D_VidRoot_ {
    virtual void vf0();   virtual void vf1();   virtual void vf2();   virtual void vf3();
    virtual void vf4();   virtual void vf5();   virtual void vf6();   virtual void vf7();
    virtual void vf8();   virtual void vf9();   virtual void vf10();  virtual void vf11();
    virtual void vf12();  virtual void vf13();  virtual void vf14();  virtual void vf15();
    virtual void vf16();  virtual void vf17();  virtual void vf18();  virtual void vf19();
    virtual void vf20();  virtual void vf21();  virtual void vf22();  virtual void vf23();
    virtual void vf24();  virtual void vf25();  virtual void vf26();  virtual void vf27();
    virtual void vf28();  virtual void vf29(K3D_texture* t);
    virtual void vf30(K3D_texture* t);
};
extern K3D_VidRoot_* lbl_8054E178;

// K3D texture (only the fields these functions touch).
struct K3D_texture {
    unsigned long flags;        // 0x00 (0x80000 = skip, 0x8 = procedural, 0x1 = loaded)
    unsigned long u4;           // 0x04 state (0 = resident)
    char pad08[4];
    short index;                // 0x0C slot in its texture list
    char pad0E[5];
    unsigned char u13;          // 0x13 bucket
    char pad14[0x10];
    unsigned short u24;         // 0x24 current mip level
    char pad26[0xA];
    void* proc;                 // 0x30 procedural data
    unsigned long u34;          // 0x34
    unsigned long u38;          // 0x38 htex handle
    void* u3C;                  // 0x3C load request
    void Destroy();
    void Reinit();
    void DestroyTexData();
    long u32_GetMemNeeded(unsigned long level, unsigned long n);
    unsigned char u8_GetNumMipMapLevel();
};

// Texture list (K3D_texturelist, 0x38 bytes).
struct TexEntry { K3D_texture* tex; unsigned long extra; };
struct K3D_texturelist {
    unsigned short cap;         // 0x00 (200 at construction, grows by 50)
    unsigned short count;       // 0x02 used slots
    unsigned short active;      // 0x04 live entries
    char pad06[2];
    TexEntry* items;            // 0x08
    unsigned long dirty;        // 0x0C
    unsigned long budget;       // 0x10 (0x04000000)
    unsigned long memTotal;     // 0x14
    unsigned long memUsed;      // 0x18
    long memLeft;               // 0x1C
    float t20, t24, t28, t2C, t30;   // 0x20..0x30 timers
    unsigned long u34;          // 0x34

    K3D_texturelist();
    ~K3D_texturelist();
    void Init();
    void Close();
    void DelTexFromIndex(short idx);
    K3D_texture* FindTexFromHTexData(unsigned long h, unsigned short& cursor);
    void UpdateProcedural();
    void ReinitProcedural();
};

// Owner of the texture list (list at +0x498; its budget field is at +0x4A8 and u34 at +0x4CC).
struct K3D_2DRendererState {
    char pad0[0x498];
    K3D_texturelist texlist;
};

// RVL/TPL wrapper embedded in the splash object at +0x12C.
struct RVL_Tpl {
    void* palette;              // 0x00 (TPLPalette* set by Init)
    void Init(TPLPalette* p);
    void InitTexture(unsigned int idx, _GXTexObj* obj, _GXTlutObj* tlut);
    void Release();
};
struct RVL_Screen {
    static void ScreenDisplay(_GXTexObj* obj, _GXColor col, unsigned long a, unsigned long b, unsigned long c);
    static void ScreenDisplay(_GXTexObj* obj, unsigned char alpha, unsigned long a, unsigned long b, unsigned long c);
};

// Splash texture object (fields used by fn_8027D688 / D718 / D788).
struct K3D_SplashTex_ {
    char pad00[8];              // 0x00
    unsigned long flags8;       // 0x08 (bit set = handle owned)
    char pad0C[4];              // 0x0C
    void* u10;                  // 0x10 palette source
    void* owned14;              // 0x14 pool block
    char pad18[0x12C - 0x18];
    RVL_Tpl tpl;                // 0x12C
    char pad130[4];
    char texobj[0x20];          // 0x134 GXTexObj storage (its address is used)
    unsigned long u154;         // 0x154
    unsigned long u158;         // 0x158 tick stamp
};

extern "C" void fn_8003D370(void* h);
extern "C" void fn_8027CF6C(void* self);
extern "C" void fn_8038D710(long a, long b);
extern "C" void fn_8038DB5C(long a, long b, long c);
extern "C" void fn_8038D920(long a);
extern "C" unsigned long OSGetTick();
extern "C" void TPLGetGXTexObjFromPalette(void* palette, _GXTexObj* obj, unsigned long idx);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long owner);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* fn_802CC540(unsigned long);
extern "C" void fn_802A5A10(void* p);
extern "C" long fn_80031E0C(void* p);
extern "C" void fn_800312A4(unsigned long a, void* b, void (*cb)(), void* c, unsigned long d);
extern "C" void fn_8026EEA4();
extern "C" float fn_800279B0();
extern "C" unsigned long fn_8002CC1C(unsigned short** cur, unsigned long a, unsigned long b);
extern "C" unsigned long fn_8002CCDC(long** cur, unsigned long a, unsigned long b, unsigned long c);
extern "C" void fn_8002C82C();
extern "C" void fn_802702D8(void* p);
extern "C" void fn_8027E180(K3D_texturelist* self);
void LOA_Resolve(BIG_S* b, unsigned long flags);

// ---- fn_8027D688: splash texture init (palette -> GX texture object) ----
// NONMATCHING: 96.9%, 4-byte gap: owned14 is tested twice in the target and the second load is scheduled differently
extern "C" void fn_8027D688(K3D_SplashTex_* self) {
    if (self->flags8 != 0) {
        if (self->owned14 != 0) {
            fn_8003D370(self->owned14);
            self->owned14 = 0;
        }
    }
    self->flags8 = 0;
    self->tpl.Init((TPLPalette*)self->u10);
    self->tpl.InitTexture(0, (_GXTexObj*)self->texobj, 0);
    TPLGetGXTexObjFromPalette(self->tpl.palette, (_GXTexObj*)self->texobj, 0);
    self->u154 = 0;
    self->u158 = 0;
}

// ---- fn_8027D718: release the splash texture ----
// NONMATCHING: 97.9%, pointer reload for fn_8003D370 uses a temp register in ours
extern "C" void fn_8027D718(K3D_SplashTex_* self) {
    if (self->owned14 != 0) {
        fn_8003D370(self->owned14);
        self->owned14 = 0;
    }
    self->tpl.Release();
    fn_8027CF6C(self);
    fn_8038D710(3, 0);
    fn_8038DB5C(3, 1, 0);
}

// ---- fn_8027D788: draw the splash texture with alpha, then time out after 2000 ticks ----
// NONMATCHING: 84.7%, the target calls ScreenDisplay(tex, color, ...) with only two ul args set (r7 untouched); ours zeroes r7 and orders the color byte stores differently
extern "C" void fn_8027D788(K3D_SplashTex_* self, unsigned char alpha) {
    _GXColor col = {alpha, alpha, alpha, 0xFF};
    RVL_Screen::ScreenDisplay((_GXTexObj*)self->texobj, col, 0, 1, 0);
    fn_8038DB5C(3, 0, 0);
    fn_8038D710(3, self->u154);
    unsigned long now = OSGetTick();
    if ((now - self->u158) > 0x7D0) {
        self->u154 = 1 - self->u154;
        self->u158 = OSGetTick();
    }
    fn_8038D920(3);
}

// ---- RVL_Tpl / K3D_texturelist members (mangled names fixed by the packet) ----

// __ct__15K3D_texturelistFv
K3D_texturelist::K3D_texturelist() {
    float z = lbl_8054F060;
    active = 0;
    count = 0;
    cap = 200;
    memTotal = 0;
    memLeft = 0;
    memUsed = 0;
    dirty = 0;
    u34 = 0;
    t20 = z;
    t28 = z;
    t30 = z;
    t24 = z;
    t2C = z;
    budget = 0x04000000;
}

// __dt__15K3D_texturelistFv
// NONMATCHING: 99.7%, the target calls fn_802A5A10 (unnamed operator delete), ours calls __dl__FPv
K3D_texturelist::~K3D_texturelist() {
}

// Init__15K3D_texturelistFv
// NONMATCHING: 86.2%, owner-selection branch layout (target keeps one shared mulli/lwz tail)
void K3D_texturelist::Init() {
    unsigned long size = (unsigned long)cap * 8;
    void* p = fn_802CC540(0);
    unsigned long owner;
    if (p != 0) {
        unsigned long n = *(unsigned long*)(lbl_804A807C + 0x388);
        unsigned long m = *(unsigned long*)((char*)p + n * 4);
        owner = *(unsigned long*)(lbl_804A807C + m * 0x2C + 0x3C);
    } else {
        owner = *(unsigned long*)(lbl_804A807C + 0x3C);
    }
    items = (TexEntry*)fn_800400DC(lbl_804A807C, size, owner);
}

// Close__15K3D_texturelistFv
void K3D_texturelist::Close() {
    fn_800403C4(lbl_804A807C, items);
}

// fn_8027D944: AddTex(BIG_S*, K3D_texture*) - inserts into a free slot or appends
// NONMATCHING: 96.6%, register scheduling around the grow path and the item stores
extern "C" void fn_8027D944(K3D_texturelist* self, void* big, K3D_texture* tex) {
    if (tex == 0) return;
    unsigned short i;
    unsigned short freeIdx = 0xFFFF;
    for (i = 0; i < self->count; i++) {
        if (self->items[i].tex == tex) return;
        if (self->items[i].tex == 0) freeIdx = i;
    }
    if (freeIdx == 0xFFFF) {
        if (self->count == self->cap) {
            TexEntry* old = self->items;
            self->cap += 0x32;
            self->items = (TexEntry*)fn_800404E8(lbl_804A807C, old, (unsigned long)self->cap * 8);
        }
        freeIdx = self->count;
        self->count++;
    }
    *(unsigned short*)&tex->index = freeIdx;
    tex->u4 = 0;
    self->items[freeIdx].tex = tex;
    self->items[freeIdx].extra = 0;
    self->dirty = 1;
    self->active++;
}

// fn_8027DA78: DelTex(K3D_texture*)
extern "C" void fn_8027DA78(K3D_texturelist* self, K3D_texture* tex) {
    if (tex == 0) return;
    if (!fn_80031E0C(tex)) return;
    short idx = tex->index;
    if ((tex->flags & 0x80000) == 0 && lbl_8054E178 != 0) {
        lbl_8054E178->vf30(tex);
    }
    tex->Destroy();
    self->DelTexFromIndex(idx);
}

// DelTexFromIndex__15K3D_texturelistFs
void K3D_texturelist::DelTexFromIndex(short idx) {
    if (idx == -1) return;
    active--;
    items[idx].tex = 0;
    dirty = 1;
}

// fn_8027DB04: texture load/pump with timing
// NONMATCHING: 74.3%, loader pump reconstructed from the m2c draft: timer and request-object sequence is inferred, 24 bytes too large
extern "C" unsigned short fn_8027DB04(K3D_texturelist* self, unsigned long big, unsigned long start,
                                      unsigned long budgetCount, long budgetLimit) {
    (void)budgetLimit;
    unsigned long req[4] = {0, 0, 0, 0};
    self->t20 = fn_800279B0();
    self->t28 = lbl_8054F060;
    self->t30 = lbl_8054F060;
    self->t24 = lbl_8054F060;
    self->t2C = lbl_8054F060;
    BIG_S* b = (BIG_S*)big;
    if (b != 0) {
        lbl_8054E170 = b;
    }
    if (b == 0) {
        b = lbl_8054E170;
    }
    self->t24 = fn_800279B0();
    if (start == 0) {
        fn_8027E180(self);
    }
    unsigned short idx = (unsigned short)start;
    self->t24 = fn_800279B0() - self->t24;
    for (;;) {
        if (idx >= self->count) {
            self->dirty = 0;
            self->t20 = fn_800279B0() - self->t20;
            return 0;
        }
        K3D_texture* t = self->items[idx].tex;
        if (t != 0 && (t->flags & 0x80000) == 0 && t->u4 == 0) {
            if (t->u3C == 0 && t->u38 != 0) {
                if (lbl_8054E180 == 0) {
                    self->t28 = fn_800279B0() - self->t28;
                    t->u3C = req;
                    fn_800312A4(t->u38, (char*)t + 0x3C, fn_8026EEA4, t, 0);
                    LOA_Resolve(b, 0);
                    self->t28 = fn_800279B0() - self->t28;
                }
                void* r = t->u3C;
                if (r != 0 && ((unsigned long*)r)[2] != 0) {
                    goto load_ready;
                }
                goto next;
            }
        load_ready:
            self->t30 = fn_800279B0() - self->t30;
            lbl_8054E178->vf29(t);
            self->t30 = fn_800279B0() - self->t30;
            self->t2C = fn_800279B0() - self->t2C;
            if (t->u3C == (void*)req) {
                t->u3C = 0;
                fn_80031E0C(req);
            } else {
                t->DestroyTexData();
            }
            self->t2C = fn_800279B0() - self->t2C;
            if (budgetCount != 0) {
                budgetCount -= 1;
                if (budgetCount == 0) {
                    return idx;
                }
            }
        }
    next:
        idx += 1;
    }
}

// fn_8027DD38: unload pass over resident textures
// NONMATCHING: 94.3%, the target tests the u4 field with a subic/subfe sequence (r0 = u4 != 0); ours uses cmpwi
extern "C" long fn_8027DD38(K3D_texturelist* self, unsigned long big) {
    if (big != 0) {
        lbl_8054E170 = (BIG_S*)big;
    }
    K3D_texture* t;
    for (unsigned short i = 0; i < self->count; i++) {
        t = self->items[i].tex;
        if (t == 0) continue;
        if (t->flags & 0x80000) continue;
        if (t->u4 != 0) continue;
        if (t->u38 != 0) continue;
        lbl_8054E178->vf29(t);
        t->DestroyTexData();
    }
    return 0;
}

// fn_8027DDF4: load pump over the texture list (BIG-driven)
// NONMATCHING: 85.5%, reconstructed from the m2c draft: the fn_8002CC1C/fn_8002CCDC argument shapes and stack objects are guesses
extern "C" long fn_8027DDF4(K3D_texturelist* self, unsigned long big) {
    // Stack objects of the target: sp8 = search cursor (u16), sp18 = load request, spA = count, sp14 = handle.
    unsigned long req[4] = {0, 0, 0, 0};
    unsigned short sp8 = 0;
    BIG_S* b = (BIG_S*)big;
    if (big != 0) {
        lbl_8054E170 = b;
    }
    if (big == 0) {
        b = lbl_8054E170;
    }
    unsigned short spA = (unsigned short)fn_8002CC1C(0, 2, 0);
    unsigned short k = 0;
    while (k < spA) {
        if (lbl_8054E180 == 0) {
            K3D_texture* t = self->FindTexFromHTexData(fn_8002CCDC(0, 2, 0, 0), sp8);
            if (t != 0 && t->u4 == 0 && t->u3C == 0) {
                t->u3C = req;
                fn_800312A4(t->u38, (char*)t + 0x3C, fn_8026EEA4, t, 0);
                LOA_Resolve(b, 0);
                void* r = t->u3C;
                if (r != 0 && ((unsigned long*)r)[2] != 0) {
                    lbl_8054E178->vf29(t);
                }
            } else {
                fn_8002CCDC(0, 2, 0, 0);
                fn_8002CCDC(0, 2, 0, 0);
                fn_8002C82C();
            }
            if (t != 0) {
                void* r = t->u3C;
                if (r == (void*)req) {
                    t->u3C = 0;
                    fn_80031E0C(req);
                } else if (r != 0) {
                    t->DestroyTexData();
                }
            }
            k += 1;
        } else {
            break;
        }
    }
    return 0;
}

// FindTexFromHTexData__15K3D_texturelistFUlRUs
// NONMATCHING: 98.8%, branch layout of the wrap-around search
K3D_texture* K3D_texturelist::FindTexFromHTexData(unsigned long h, unsigned short& cursor) {
    unsigned short start = cursor;
    K3D_texture* t = 0;
    while (cursor < count) {
        t = items[cursor].tex;
        if (t != 0 && (t->flags & 1) && t->u38 == h) {
            break;
        }
        cursor += 1;
    }
    if (cursor == count) {
        cursor = 0;
        while (cursor < start) {
            t = items[cursor].tex;
            if (t != 0 && (t->flags & 1) && t->u38 == h) {
                break;
            }
            cursor += 1;
        }
    }
    if (t != 0) {
        cursor += 1;
    } else {
        cursor = 0;
    }
    return t;
}

// UpdateProcedural__15K3D_texturelistFv
void K3D_texturelist::UpdateProcedural() {
    for (unsigned short i = 0; i < count; i++) {
        K3D_texture* t = items[i].tex;
        if (t != 0 && (t->flags & 8) != 0) {
            void* p = t->proc;
            if (p != 0 && *(void**)p != 0) {
                fn_802702D8(*(void**)p);
            }
        }
    }
}

// ReinitProcedural__15K3D_texturelistFv
void K3D_texturelist::ReinitProcedural() {
    for (unsigned short i = 0; i < count; i++) {
        K3D_texture* t = items[i].tex;
        if (t != 0 && (t->flags & 8) != 0) {
            t->Reinit();
        }
    }
}

// fn_8027E180: budget pass (computes memory use and steps mip levels down)
// NONMATCHING: 83.1%, budget pass reconstructed from the m2c draft: branch layout of the mip-step loop differs
extern "C" void fn_8027E180(K3D_texturelist* self) {
    self->memTotal = 0;
    self->memUsed = 0;
    unsigned short var28 = 0;
    long var27 = -1;
    long var26 = 0;
    for (unsigned short i = 0; i < self->count; i++) {
        K3D_texture* t = self->items[i].tex;
        if (t != 0) {
            self->memTotal += t->u32_GetMemNeeded(0, 1);
            self->memUsed += t->u32_GetMemNeeded(1, 1);
        }
    }
    self->memLeft = (long)(self->budget - self->memUsed);
    for (;;) {
        long v4 = self->memLeft;
        if (v4 >= 0) {
            return;
        }
        unsigned long v29 = 0;
        while (v29 <= var28) {
            for (unsigned short v31 = 0; v31 < self->count; v31++) {
                K3D_texture* t = self->items[v31].tex;
                if (t != 0 && t->proc == 0 && t->u34 == 0 && t->u13 == v29) {
                    if (t->u4 != 0) {
                        if (var26 != 0) {
                            lbl_8054E178->vf30(t);
                        } else {
                            continue;
                        }
                    }
                    self->memUsed -= t->u32_GetMemNeeded(1, 1);
                    unsigned short next = t->u24 + 1;
                    unsigned short cap = (unsigned short)(t->u8_GetNumMipMapLevel() - 1);
                    if (next < cap) {
                        cap = next;
                    }
                    t->u24 = cap;
                    self->memUsed += t->u32_GetMemNeeded(1, 1);
                    self->memLeft = (long)(self->budget - self->memUsed);
                }
            }
            v4 = self->memLeft;
            if (v4 <= 0) {
                v29 += 1;
                continue;
            }
            break;
        }
        var28 += 1;
        if (var28 == 5) {
            if (var27 == v4) {
                if (var26 == 0) {
                    var26 = 1;
                    var28 = 0;
                    var27 = v4;
                    continue;
                }
                return;
            }
            var28 = 0;
            var27 = v4;
            continue;
        }
    }
}

// ---- wrappers on the texture list at +0x498 of the owner ----

extern "C" void fn_8027E3A4(K3D_2DRendererState* self, unsigned long v) {
    self->texlist.budget = v;
}

extern "C" void fn_8027E3AC(K3D_2DRendererState* self, unsigned long v) {
    self->texlist.u34 = v;
}

extern "C" void fn_8027E3B4(K3D_2DRendererState* self, K3D_texture* tex) {
    fn_8027DA78(&self->texlist, tex);
}

extern "C" void fn_8027E3BC(K3D_2DRendererState* self, void* big, K3D_texture* tex) {
    fn_8027D944(&self->texlist, big, tex);
}

extern "C" unsigned short fn_8027E3C4(K3D_2DRendererState* self, unsigned long a, unsigned long b,
                                      unsigned long c, long d) {
    return fn_8027DB04(&self->texlist, a, b, c, d);
}

extern "C" long fn_8027E3CC(K3D_2DRendererState* self, unsigned long big) {
    return fn_8027DDF4(&self->texlist, big);
}

extern "C" long fn_8027E3D4(K3D_2DRendererState* self, unsigned long big) {
    return fn_8027DD38(&self->texlist, big);
}
