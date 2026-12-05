// Packet D0251: STR / ZON (zone) slot code, 80126084..80127D68 (upper part of the zone TU).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];
extern char lbl_8044D578[];
extern char lbl_8044D5B8[];
extern float lbl_8054F078;

extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" unsigned long fn_8002CCDC(unsigned char** cur, long kind, long a, long b);
extern "C" void fn_8002DD9C(void* dst, unsigned char** cur, long n, long k);
extern "C" void fn_8002D720(void* dst, unsigned char** cur, long n, long k, long f);
extern "C" unsigned long fn_8002C964(unsigned char** cur, long kind, long a);
extern "C" void fn_8002DB78(void* dst, unsigned char** cur, long a, long b, long c);
extern "C" float fn_8002CE54(unsigned char** cur, long kind, long a);
extern "C" void fn_800312A4(unsigned long v, void* dst, void* cb, unsigned long ctx, long z);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" unsigned char* MTH_pu8_LoadBoxFromBuffer__FP10MTH_tt_BoxPUc(void* box, unsigned char* cur);
extern "C" unsigned char* pu8_LoadFromBuffer__Q219ZON_ASlot_SNDFxBind3OK3FPUc(void* obj, unsigned char* cur);
extern "C" void* __ct__Q219ZON_ASlot_SNDFxBind3OK3Fv(void* p);
extern "C" void MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref(void* r);
extern "C" unsigned char* fn_801273B8(void* self, unsigned long hdr, unsigned char* cur);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void LOA_AddRefToAddress__FPvl(void* p, long n);
extern "C" void MTH_SetDefaultBox__FP10MTH_tt_Box(void* box);
extern "C" void __ct__9ZON_ASlotFv(void* self);
extern "C" void* fn_80126EBC(void* self);
extern "C" void MTH_CurveDestroyFile__FP12MTH_tt_Curve(void* c);
extern "C" void __dt__Q219ZON_ASlot_SNDFxBind3OK3Fv(void* p, long flags);
extern "C" void* po_Duplicate__Q219ZON_ASlot_SNDFxBind3OK3Fv(void* p);

extern char* lbl_8054DDF0;               // script STR state (0x2380C current handle, 0x23810 next, 0x23804 base)
extern char* lbl_8054DD84;
extern unsigned long lbl_8054DD80;               // universe
extern unsigned long lbl_8054DE20;       // pointer stack byte top
extern unsigned long lbl_8054DE24;       // pointer stack count
extern void** lbl_8054DE1C;              // pointer stack
extern "C" long fn_8007E2C0();
extern "C" void fn_8007E434(long v);
extern "C" void fn_8007F298(void* elem, void* base, unsigned long cur, float f);
extern "C" unsigned long fn_80076DE4(char* univ, unsigned long p, unsigned long hi, unsigned short lo);
extern "C" long fn_80125680(unsigned long cur, long which, long s);
extern "C" long fn_801256D4(unsigned long cur, long which, long x, long y);
extern "C" void fn_801D0F34(void* p);
extern "C" void fn_801D0D84(unsigned long a, unsigned long b, long c);

#define STR_U32(p, off) (*(unsigned long*)((char*)(p) + (off)))
// The "resolve" step of a layer handle: flag bit 0 set means a fresh handle is made from the description word.
#define STR_RESOLVE_W(v_)     (((v_) & 0x10000) ? fn_80076DE4(lbl_8054DD84, STR_U32(lbl_8054DD84, 0xC) + 0x18, ((v_) & 0xFFFF0000) >> 17, (unsigned short)(((v_) & 0xFFFF) >> 1))                       : fn_80076DE4(lbl_8054DD84, STR_U32(lbl_8054DDF0, 0x23804) + 0x2c, ((v_) & 0xFFFF0000) >> 17, (unsigned short)(((v_) & 0xFFFF) >> 1)))
#define STR_LAYER_ENSURE()     do {         unsigned long v_ = STR_U32(lbl_8054DDF0, 0x2380C);         if (v_ & 1) {             STR_U32(lbl_8054DDF0, 0x2380C) = STR_RESOLVE_W(v_);         }     } while (0)
#define STR_LAYER_SWAP(cur_)     do {         cur_ = STR_U32(lbl_8054DDF0, 0x2380C);         STR_U32(lbl_8054DDF0, 0x2380C) = STR_U32(lbl_8054DDF0, 0x23810);     } while (0)

// ---------------------------------------------------------------- STR layer natives (script API)
// NONMATCHING: 79% the pop/ensure/return register allocation differs (logic follows the asm)
extern "C" char* fn_80126084(char* pc) {
    long idx = fn_8007E2C0();
    STR_LAYER_ENSURE();
    unsigned long cur;
    STR_LAYER_SWAP(cur);
    char* elem = (char*)cur + idx * 0x90;
    fn_8007F298(elem, (char*)lbl_8054DDF0 + 0x20000, cur, *(float*)(elem + 0x38));
    return pc + 4;
}

// NONMATCHING: 81% the pop/ensure/return register allocation differs (logic follows the asm)
extern "C" char* fn_8012616C(char* pc) {
    long s = fn_8007E2C0();
    STR_LAYER_ENSURE();
    unsigned long cur;
    STR_LAYER_SWAP(cur);
    fn_8007E434(fn_80125680(cur, 0, s));
    return pc + 4;
}

// NONMATCHING: 81% the pop/ensure/return register allocation differs (logic follows the asm)
extern "C" char* fn_8012624C(char* pc) {
    long s = fn_8007E2C0();
    STR_LAYER_ENSURE();
    unsigned long cur;
    STR_LAYER_SWAP(cur);
    fn_8007E434(fn_80125680(cur, 0, s));
    return pc + 4;
}

// NONMATCHING: 81% the pop/ensure/return register allocation differs (logic follows the asm)
extern "C" char* fn_8012632C(char* pc) {
    long s = fn_8007E2C0();
    STR_LAYER_ENSURE();
    unsigned long cur;
    STR_LAYER_SWAP(cur);
    fn_8007E434(fn_80125680(cur, 1, s));
    return pc + 4;
}

// NONMATCHING: 82% the pop/ensure/return register allocation differs (logic follows the asm)
extern "C" char* fn_8012640C(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    STR_LAYER_ENSURE();
    unsigned long cur;
    STR_LAYER_SWAP(cur);
    fn_8007E434(fn_80125680(cur, a, b));
    return pc + 4;
}

// NONMATCHING: 82% the pop/ensure/return register allocation differs (logic follows the asm)
extern "C" char* fn_801264F4(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    STR_LAYER_ENSURE();
    unsigned long cur;
    STR_LAYER_SWAP(cur);
    fn_8007E434(fn_801256D4(cur, 0, b, a));
    return pc + 4;
}

// NONMATCHING: 82% the pop/ensure/return register allocation differs (logic follows the asm)
extern "C" char* fn_801265E0(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    STR_LAYER_ENSURE();
    unsigned long cur;
    STR_LAYER_SWAP(cur);
    fn_8007E434(fn_801256D4(cur, 0, b, a));
    return pc + 4;
}

// NONMATCHING: 82% the pop/ensure/return register allocation differs (logic follows the asm)
extern "C" char* fn_801266CC(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    STR_LAYER_ENSURE();
    unsigned long cur;
    STR_LAYER_SWAP(cur);
    fn_8007E434(fn_801256D4(cur, 1, b, a));
    return pc + 4;
}

// NONMATCHING: 83% the pop/ensure/return register allocation differs (logic follows the asm)
extern "C" char* fn_801267B8(char* pc) {
    long a = fn_8007E2C0();
    long b = fn_8007E2C0();
    long c = fn_8007E2C0();
    STR_LAYER_ENSURE();
    unsigned long cur;
    STR_LAYER_SWAP(cur);
    fn_8007E434(fn_801256D4(cur, a, c, b));
    return pc + 4;
}

// NONMATCHING: 86% the pop/ensure/return register allocation differs (logic follows the asm)
extern "C" char* fn_801268AC(char* pc) {
    STR_LAYER_ENSURE();
    unsigned long cur;
    STR_LAYER_SWAP(cur);
    long a = fn_8007E2C0();
    long idx = fn_8007E2C0();
    unsigned long top = lbl_8054DE20;
    lbl_8054DE20 = top - 4;
    unsigned long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    unsigned long w = *(unsigned long*)lbl_8054DE1C[n];
    unsigned long obj = w;
    if (w & 1) {
        obj = STR_RESOLVE_W(w);
    }
    char* elem = (char*)cur + idx * 0x90;
    fn_801D0D84(*(unsigned long*)(elem + 0x34), *(unsigned long*)((char*)obj + 0x24), a);
    return pc + 4;
}

// NONMATCHING: 81% the pop/ensure/return register allocation differs (logic follows the asm)
extern "C" char* fn_80126A38(char* pc) {
    STR_LAYER_ENSURE();
    unsigned long cur;
    STR_LAYER_SWAP(cur);
    long idx = fn_8007E2C0();
    char* elem = (char*)cur + idx * 0x90;
    fn_801D0F34(*(void**)(elem + 0x34));
    return pc + 4;
}

// ---------------------------------------------------------------- ZON (zone) area lists
struct ZON_Item {                        // object pointed to by ZON_tt_Area::objs8
    virtual void fv0();
    virtual void fv1();
    virtual void fv2();
    virtual void* fv3(unsigned long a);
};

struct ZON_tt_Area {                     // 0x18 bytes, one entry of an area list
    unsigned long key;                   // 0x00
    char pad04[2];                       // 0x04..0x05
    unsigned short cnt6;                 // 0x06 (count of objs8)
    void** objs8;                        // 0x08 (ZON_ASlot pointers)
    unsigned long n;                     // 0x0C
    unsigned long* arr;                  // 0x10
    char pad14[4];                       // 0x14..0x17
};

struct ZON_Rec {                         // 0x14 bytes, one record per layer (2 layers)
    unsigned long nA;                    // 0x00
    ZON_tt_Area* A;                      // 0x04
    unsigned long nB;                    // 0x08
    ZON_tt_Area* B;                      // 0x0C
    unsigned long bound;                 // 0x10
};

struct ZON_Sub;

// Zone slot base: vtable slots are dtor (+8), fv1 (+0xC), fv2 (+0x10).
class ZON_ASlot {
public:
    ZON_ASlot();
    virtual ~ZON_ASlot();
    virtual void fv1();
    virtual unsigned char* fv2(unsigned char* cur);
    static ZON_ASlot* po_Create(unsigned long type);
    void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    unsigned long type4;                 // 0x04 (2 = SNDFxBind)
};

class ZON_Zon {
public:
    ZON_Zon(unsigned long a, unsigned long b, OBJ* o, void* p);
    static void Delete(ZON_tt_Area* a);
    static unsigned char* p_LoadFromBuffer(ZON_tt_Area* a, unsigned char* buf);

    ZON_Rec recs[2];                     // 0x00..0x27
    unsigned long f28;                   // 0x28
    unsigned long f2c;                   // 0x2C
    ZON_Sub* sub30;                      // 0x30
};

void ZON_Zon::Delete(ZON_tt_Area* a) {
    for (unsigned long j = 0; j < a->cnt6; j++) {
        ((ZON_Item*)a->objs8[j])->fv1();
    }
    if (a->objs8 != 0) {
        fn_800403C4(lbl_804A807C, a->objs8);
    }
    if (a->arr != 0) {
        fn_800403C4(lbl_804A807C, a->arr);
    }
}

// Reads one zone area from a stream (cursor at buf). Returns the cursor after the area, or 0 on a bad item.
// NONMATCHING: 97% register allocation and instruction scheduling differ
unsigned char* ZON_Zon::p_LoadFromBuffer(ZON_tt_Area* a, unsigned char* buf) {
    unsigned char* cur = buf;
    memset(a, 0, 0x18);
    *(unsigned short*)((char*)a + 4) = 2;
    a->key = fn_8002CCDC(&cur, 2, 0, 0);
    fn_8002DD9C(0, &cur, 3, 0);
    fn_8002D720(0, &cur, 0x40, 3, 0);
    unsigned long hdr = fn_8002CCDC(&cur, 2, 0, 0);
    a->cnt6 = (unsigned short)hdr;
    unsigned long version = hdr >> 16;
    a->objs8 = (void**)fn_8001CBD8(lbl_804A807C, (unsigned long)(unsigned short)hdr << 2);
    unsigned long j = 0;
    while (j < a->cnt6) {
        unsigned long type = fn_8002CCDC(&cur, 2, 0, 0);
        a->objs8[j] = ZON_ASlot::po_Create(type);
        cur = ((ZON_ASlot*)a->objs8[j])->fv2(cur);
        if (cur == 0) {
            break;
        }
        j++;
    }
    if (cur == 0) {
        for (unsigned long k = 0; k < a->cnt6; k++) {
            if (a->objs8[k] != 0) {
                fn_800403C4(lbl_804A807C, a->objs8[k]);
            }
            a->objs8[k] = 0;
        }
        fn_800403C4(lbl_804A807C, a->objs8);
        a->objs8 = 0;
        return 0;
    }
    a->n = fn_8002CCDC(&cur, 2, 0, 0);
    a->arr = (unsigned long*)fn_8001CBD8(lbl_804A807C, a->n << 2);
    for (unsigned long k = 0; k < a->n; k++) {
        a->arr[k] = fn_8002CCDC(&cur, 2, 0, 0);
    }
    *(unsigned long*)((char*)a + 0x14) = 0;
    if (version >= 1) {
        *(unsigned long*)((char*)a + 0x14) = fn_8002CCDC(&cur, 2, 0, 0);
    }
    return cur;
}

// ---------------------------------------------------------------- ZON_ASlot (zone slot base)
ZON_ASlot::ZON_ASlot() {
    type4 = 0;
}

ZON_ASlot::~ZON_ASlot() {
}

// NONMATCHING: 55% the base-pointer and size loads are scheduled differently
ZON_ASlot* ZON_ASlot::po_Create(unsigned long type) {
    void* r = 0;
    if (type == 2) {
        unsigned long* t = fn_802CC540(0);
        unsigned long idx = 0;
        if (t != 0) {
            idx = t[*(unsigned long*)(lbl_804A807C + 0x388)];
        }
        void* user = *(void**)(lbl_804A807C + idx * 0x2c + 0x3c);
        r = fn_800400DC(lbl_804A807C, 0x64, user);
        if (r != 0) {
            r = fn_80126EBC(r);
        }
    }
    return (ZON_ASlot*)r;
}

extern "C" void* fn_80126EBC(void* self) {
    __ct__9ZON_ASlotFv(self);
    *(void**)self = lbl_8044D5B8;
    *(unsigned long*)((char*)self + 0x04) = 2;
    *(unsigned long*)((char*)self + 0x08) = 0;
    *(unsigned long*)((char*)self + 0x0C) = 0;
    *(unsigned long*)((char*)self + 0x10) = 0;
    *(unsigned long*)((char*)self + 0x14) = 0;
    *(unsigned long*)((char*)self + 0x34) = 0;
    *(unsigned long*)((char*)self + 0x38) = 0;
    for (unsigned long i = 0; i < 7; i++) {
        *(unsigned long*)((char*)self + 0x18 + i * 4) = 0;
    }
    MTH_SetDefaultBox__FP10MTH_tt_Box((char*)self + 0x3C);
    *(unsigned long*)((char*)self + 0x60) = 0;
    return self;
}

extern "C" void* fn_8012703C(void* p, long flags) {
    if (p != 0 && (short)flags > 0) {
        fn_800403C4(lbl_804A807C, p);
    }
    return p;
}

struct ZON_ASlot_SNDFxBind : public ZON_ASlot {   // 0x64 bytes
    unsigned long m08;                   // 0x08
    unsigned long m0c;                   // 0x0C
    unsigned long n10;                   // 0x10 (count of records at p14)
    char* p14;                           // 0x14 (records of 0x18 bytes)
    void* m18[7];                        // 0x18..0x33 (MTH_tt_Curve*)
    void* p34;                           // 0x34 (0x10 bytes)
    void* p38;                           // 0x38 (0x10 bytes)
    char box3c[0x24];                    // 0x3C..0x5F (MTH_tt_Box)
    void* p60;                           // 0x60 (OK3 object)

    void Copy(ZON_ASlot_SNDFxBind* src);
    ZON_ASlot_SNDFxBind* po_Duplicate(unsigned long a);
};

// Clears the curve/record/buffer members and deletes the object through its vtable (flag 1).
// NONMATCHING: 98% register allocation and scheduling differ
extern "C" void fn_80126F48(ZON_ASlot_SNDFxBind* self) {
    if (self->p14 != 0) {
        fn_800403C4(lbl_804A807C, self->p14);
    }
    self->p14 = 0;
    if (self->p34 != 0) {
        fn_800403C4(lbl_804A807C, self->p34);
    }
    self->p34 = 0;
    if (self->p38 != 0) {
        fn_800403C4(lbl_804A807C, self->p38);
    }
    self->p38 = 0;
    for (unsigned long i = 0; i < 7; i++) {
        if (self->m18[i] != 0) {
            MTH_CurveDestroyFile__FP12MTH_tt_Curve(self->m18[i]);
        }
        self->m18[i] = 0;
    }
    if (self->p60 != 0) {
        __dt__Q219ZON_ASlot_SNDFxBind3OK3Fv(self->p60, 1);
    }
    self->p60 = 0;
    if (self != 0) {
        delete self;
    }
}

// NONMATCHING: 75% the tag dispatch, the frame layout and the register allocation differ
extern "C" unsigned char* fn_8012708C(ZON_ASlot_SNDFxBind* self, unsigned char* buf) {
    unsigned char* cur = buf;
    unsigned long hdr = fn_8002CCDC(&cur, 2, 0, 0);
    if (hdr > 7) {
        fn_800068C0("[ZON]ERR0007: Impossible to load a bind : version unknown.
");
        return 0;
    }
    if (hdr < 6) {
        return fn_801273B8(self, hdr, cur);
    }
    unsigned long tag;
    do {
        tag = fn_8002C964(&cur, 2, 0);
        switch (tag & 0xff) {
        case 1: {
            void* obj = fn_8001CBD8(lbl_804A807C, 0x30);
            if (obj != 0) {
                obj = __ct__Q219ZON_ASlot_SNDFxBind3OK3Fv(obj);
            }
            self->p60 = obj;
            cur = pu8_LoadFromBuffer__Q219ZON_ASlot_SNDFxBind3OK3FPUc(obj, cur);
            break;
        }
        case 2: {
            unsigned long cnt = fn_8002CCDC(&cur, 2, 0, 0);
            self->n10 = cnt;
            self->p14 = (char*)fn_8001CBD8(lbl_804A807C, (cnt * 2) * 0xc);
            unsigned long off = 0;
            for (unsigned long i = 0; i < cnt * 2; i++) {
                fn_8002DB78(self->p14 + off, &cur, 1, 2, 0);
                off += 0xc;
            }
            break;
        }
        case 3:
            self->m08 = fn_8002CCDC(&cur, 2, 0, 0);
            break;
        case 4: {
            unsigned long cnt = fn_8002C964(&cur, 2, 0) & 0xff;
            float* f = (float*)fn_8001CBD8(lbl_804A807C, cnt * 4);
            self->p34 = f;
            for (unsigned long i = 0; i < cnt; i++) {
                f[i] = fn_8002CE54(&cur, 2, 0);
            }
            break;
        }
        case 5: {
            unsigned long cnt = fn_8002C964(&cur, 2, 0) & 0xff;
            float* f = (float*)fn_8001CBD8(lbl_804A807C, cnt * 4);
            self->p38 = f;
            for (unsigned long i = 0; i < cnt; i++) {
                f[i] = fn_8002CE54(&cur, 2, 0);
            }
            break;
        }
        case 6: {
            unsigned long cnt = fn_8002C964(&cur, 2, 0) & 0xff;
            for (unsigned long i = 0; i < cnt; i++) {
                unsigned long v = fn_8002CCDC(&cur, 2, 0, 0);
                if (v != 0) {
                    fn_800312A4(v, (char*)self + 0x18 + i * 4, (void*)MTH_p_Callback_CurveLoad__FP10LOA_tt_Ref, lbl_8054DD80, 0);
                }
            }
            break;
        }
        case 7:
            cur = MTH_pu8_LoadBoxFromBuffer__FP10MTH_tt_BoxPUc((char*)self + 0x3c, cur);
            break;
        case 8:
            self->m0c = fn_8002CCDC(&cur, 2, 0, 0);
            break;
        default:
            break;
        }
    } while ((tag & 0xff) != 0xff);
    if (hdr < 7 && self->m08 == 4) {
        self->p34 = fn_800404E8(lbl_804A807C, self->p34, 0x10);
        float* f = (float*)self->p34;
        f[2] = f[0];
        f[3] = f[1];
    }
    return cur;
}


// NONMATCHING: 95% scheduling differs (4 bytes longer)
void ZON_ASlot_SNDFxBind::Copy(ZON_ASlot_SNDFxBind* src) {
    m08 = src->m08;
    m0c = src->m0c;
    n10 = src->n10;
    if (p14 != 0) {
        fn_800403C4(lbl_804A807C, p14);
        p14 = 0;
    }
    if (src->n10 != 0) {
        p14 = (char*)fn_8001CBD8(lbl_804A807C, n10 * 0x18);
        memcpy(p14, src->p14, n10 * 0x18);
    } else if (p14 != 0) {
        fn_800403C4(lbl_804A807C, p14);
        p14 = 0;
    }
    for (unsigned long i = 0; i < 7; i++) {
        if (m18[i] != 0) {
            MTH_CurveDestroyFile__FP12MTH_tt_Curve(m18[i]);
        }
        m18[i] = src->m18[i];
        if (m18[i] != 0) {
            LOA_AddRefToAddress__FPvl(m18[i], 1);
        }
    }
    if (src->p34 != 0) {
        p34 = fn_800404E8(lbl_804A807C, p34, 0x10);
        memcpy(p34, src->p34, 0x10);
    } else if (p34 != 0) {
        fn_800403C4(lbl_804A807C, p34);
        p34 = 0;
    }
    if (src->p38 != 0) {
        p38 = fn_800404E8(lbl_804A807C, p38, 0x10);
        memcpy(p38, src->p38, 0x10);
    } else if (p38 != 0) {
        fn_800403C4(lbl_804A807C, p38);
        p38 = 0;
    }
    memcpy(box3c, src->box3c, 0x24);
    if (p60 != 0) {
        __dt__Q219ZON_ASlot_SNDFxBind3OK3Fv(p60, 1);
    }
    if (src->p60 != 0) {
        p60 = po_Duplicate__Q219ZON_ASlot_SNDFxBind3OK3Fv(src->p60);
    } else {
        p60 = 0;
    }
}

ZON_ASlot_SNDFxBind* ZON_ASlot_SNDFxBind::po_Duplicate(unsigned long a) {
    ZON_ASlot_SNDFxBind* dst = (ZON_ASlot_SNDFxBind*)ZON_ASlot::po_Create(type4);
    dst->Copy(this);
    return dst;
}

// NONMATCHING: 91% store order and register allocation differ
ZON_Zon::ZON_Zon(unsigned long a, unsigned long b, OBJ* o, void* p) {
    f2c = a;
    f28 = b;
    sub30 = 0;
    for (unsigned long i = 0; i < 2; i++) {
        recs[i].nA = 0;
        recs[i].A = 0;
        recs[i].nB = 0;
        recs[i].B = 0;
        recs[i].bound = 0;
    }
    memset((char*)this + 0x34, 0, 0x90);
    float one = lbl_8054F078;
    *(float*)((char*)this + 0xB0) = one;
    *(float*)((char*)this + 0x9C) = one;
    *(float*)((char*)this + 0x88) = one;
    *(float*)((char*)this + 0x74) = one;
    *(float*)((char*)this + 0x70) = one;
    *(float*)((char*)this + 0x5C) = one;
    *(float*)((char*)this + 0x48) = one;
    *(float*)((char*)this + 0x34) = one;
}
