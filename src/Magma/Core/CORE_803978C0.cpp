#include "mgm_mode_core.h"
// Magma core, packet D0573 (0x803978C0-0x80398C80), flags mode core (-O4,s + peephole + scheduling).

#define VSLOT(o, off) (*(void**)(*(char**)(o) + (off)))

extern char lbl_804970F4[];
extern char lbl_804970C0[];
extern char lbl_8053F284[];
extern char lbl_8053F268[];
extern void (*lbl_8054DA1C)(void*);
extern unsigned char lbl_8055128C;
extern float lbl_8054EEAC;
extern long lbl_8054EB40;
extern char lbl_80547618[];
extern char lbl_804A807C[];
extern char lbl_80448058[];
extern char lbl_80448530[];
extern unsigned long lbl_8054EE20[2];
extern float lbl_8054F060;
extern long lbl_8055126C;
extern long lbl_80551254;
extern long lbl_80551258;
extern long lbl_80551260;
extern long lbl_8055125C;
extern long lbl_80551264;
extern long lbl_80551268;
extern long lbl_80551270;
extern long lbl_80551284;
extern long lbl_8055127C;
extern long lbl_80551288;
extern void* lbl_80551280;
extern unsigned char lbl_8054EE90;
extern "C" long fn_80398B08(long a, unsigned long b);
extern "C" long fn_80398B1C(long a, unsigned long b);
extern "C" void fn_80398B50(void* p);
extern unsigned long lbl_80550E88;
extern unsigned long lbl_80551228;

extern "C" void fn_803965B0(void* self, long a);
extern "C" void fn_8039A714(void* p, long a);
extern "C" void fn_8039A4D0(void* p, long a);
extern "C" void fn_8039A7C4(void* p, long a);
extern "C" void fn_803EFF80(void* p, long a);
extern "C" long fn_80400FC8(void* table, void* obj);
extern "C" void fn_80400E64(void* table, void* obj);
extern "C" void fn_8038F8CC(void* p, long a);
extern "C" void fn_803961F8(void* p, long a);
extern "C" void fn_803933D8(void* p);
extern "C" void fn_8039A55C(void* p, long a);
extern "C" void fn_80393778(void* p, long a, long b, char* c, char* d, unsigned char* e);
extern "C" void fn_803E1308(void* p, const char* a);
extern "C" void fn_80397854(void* a, void* b, void* c);
extern "C" unsigned long strlen(const char* s);
extern "C" void* fn_80397B24(void* self, long a);
extern "C" void* fn_80397B70(void* self, long del);
extern "C" void* fn_803953B0(void* self, long key);
extern "C" void fn_80396190(void* out, long kind, long idx, void* str, long flag);
extern "C" void fn_800D196C(const char* fmt, ...);
extern "C" void fn_8003C590(char* d, const char* fmt, ...);
extern "C" float fn_803989C8(void* self, void* arg);
extern "C" void* fn_803F8444(long a, char* name);
extern "C" void fn_80025170(void* p);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_804012E8(void* p, long a);
extern "C" void fn_802A5A10(void* p);
struct PropertyRef {
    void* obj;
    PropertyRef(const PropertyRef& rhs) : obj(rhs.obj) {}
};

struct PropertySlots {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void* value(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual PropertyRef lookup(void*);
};

struct MgmQueryNode {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* query(unsigned long);
};

extern "C" long fn_8039ADDC(void* a, void* b);
extern "C" void fn_803962F8(void* p, long a, long b, void* c);
extern "C" void* fn_803964D0(void* a, void* b);
extern "C" long fn_80396360(void* obj, void* s);
extern "C" void* fn_803AA960(void* p);
extern "C" void* fn_803AA90C(void* p);
extern "C" long fn_8039512C(void* a, void* b, void* c);
extern "C" long fn_80395078(void* a, void* b, void* c);
extern "C" unsigned char fn_80398754(void* self, void* arg);

// ctor: base ctor, vptr, member ctor at +8
extern "C" void* fn_803978C0(void* self, long a) {
    fn_803965B0(self, a);
    *(char**)self = lbl_804970F4;
    fn_8039A714((char*)self + 8, a);
    return self;
}

// deleting destructor
extern "C" void* fn_8039790C(void* self, long del) {
    if (self) {
        if ((char*)self + 8) {
            fn_8039A7C4((char*)self + 8, 0);
        }
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F284, self) != 0) {
                fn_80400E64(lbl_8053F284, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// message/string dispatch on the request kind (a2 = 1 or 0x15, else error log)
// NONMATCHING: 90.6% stack layout of the locals and the unused tag byte copy (0x8/0xC) differ; logic verified
extern "C" void fn_803979A8(void* a0, long a1, long a2, long a3, const char* a4) {
    char sC8[0x10];
    char s60[0x80];
    char s4C[0x14];
    char s40[0x10];
    char s30[0x10];
    char s20[0x10];
    char s10[0x10];
    void* temp = fn_803953B0((void*)a0, a1);
    if (temp != 0) {
        if (a2 == 1) {
            fn_80396190(s30, a2, -1, lbl_8054EE20, 0);
            fn_803933D8(s20);
            long len = (long)strlen(a4);
            fn_8039A55C(s20, len);
            unsigned char c = (unsigned char)sC8[0];
            fn_80393778(s20, 0, 0, (char*)a4, (char*)a4 + len, &c);
            fn_80397B24(s4C, (long)s20);
            ((void (*)(void*, void*, void*, long))(*(void***)temp)[13])(temp, s30, s4C, 0);
            fn_80397B70(s4C, -1);
            fn_8038F8CC(s20, 0);
            fn_803961F8(s30, -1);
            return;
        }
        if (a2 == 0x15) {
            fn_803E1308(s40, a4);
            fn_80396190(s10, a2, -1, lbl_8054EE20, 0);
            fn_80397854(temp, s10, s40);
            fn_803961F8(s10, -1);
            fn_8039A7C4(s40, 0);
            return;
        }
        fn_8003C590(s60, lbl_80448530, a1, a2);
        fn_800D196C(s60);
    }
}

// ctor (second class of the packet)
extern "C" void* fn_80397B24(void* self, long a) {
    fn_803965B0(self, a);
    *(char**)self = lbl_804970C0;
    fn_8039A4D0((char*)self + 8, a);
    return self;
}

// deleting destructor (second class)
extern "C" void* fn_80397B70(void* self, long del) {
    if (self) {
        if ((char*)self + 8) {
            fn_8038F8CC((char*)self + 8, 0);
        }
        fn_803EFF80(self, 0);
        if (del > 0 && self) {
            if (fn_80400FC8(lbl_8053F268, self) != 0) {
                fn_80400E64(lbl_8053F268, self);
            } else {
                lbl_8054DA1C(self);
            }
        }
    }
    return self;
}

// Helpers for fn_80397C0C (the jump-table getter): the block shapes shared by its cases


// 0x55-keyed string object looked up on temp
static inline void* MGM_Key55(void* temp) {
    void* tmp[4];
    fn_803962F8(tmp, 0x55, 1, lbl_8054EE20);
    void* v = fn_803964D0(temp, tmp);
    fn_803961F8(tmp, -1);
    return v;
}

// tmp = MGM string (key, a3 or -1, "", 0); r = fn_80396360(obj, &tmp); free; r
static inline long MGM_Convert(void* obj, long key, long a3, long useA3) {
    void* tmp[4];
    fn_80396190(tmp, key, useA3 ? a3 : -1, lbl_8054EE20, 0);
    long r = fn_80396360(obj, tmp);
    fn_803961F8(tmp, -1);
    return r;
}

// tmp = MGM string (key, -1, "", 0); r = fn_80398754(obj, &tmp); free; r
static inline long MGM_Convert2(void* obj, long key, long unused) {
    void* tmp[4];
    fn_80396190(tmp, key, -1, lbl_8054EE20, 0);
    long r = fn_80398754(obj, tmp);
    fn_803961F8(tmp, -1);
    return r;
}


// The query blocks of fn_80397C0C: the default global is read inside the branch that needs it
#define MGM_QUERY_WORD(G) {     void* tmp[4];     void* out;     fn_80396190(tmp, a2, -1, lbl_8054EE20, 0);     ((void (*)(void*, void*, void*))(*(void***)temp)[14])(&out, temp, tmp);     long v;     if (out != 0) {         void* p = ((void* (*)(void*))(*(void***)out)[10])(out);         v = (p != 0) ? *(long*)p : G;         fn_803961F8(&out, -1);     } else {         fn_803961F8(&out, -1);         v = G;     }     fn_803961F8(tmp, -1);     return v; }
#define MGM_QUERY_BYTE(G) {     void* tmp[4];     void* out;     fn_80396190(tmp, a2, -1, lbl_8054EE20, 0);     ((void (*)(void*, void*, void*))(*(void***)temp)[14])(&out, temp, tmp);     unsigned long v;     if (out != 0) {         unsigned char* p = (unsigned char*)((void* (*)(void*))(*(void***)out)[10])(out);         v = (p != 0) ? *p : G;         fn_803961F8(&out, -1);     } else {         fn_803961F8(&out, -1);         v = G;     }     fn_803961F8(tmp, -1);     return v & 0xFF; }
// NONMATCHING: 92.2% case blocks in the original order and the jump-table grouping; register numbers of the query blocks and the reload of the out-pointer compare differ; logic verified
extern "C" long fn_80397C0C(void* a0, long a1, long a2, long a3) {
    char s388[0x80];
    char s308[0x80];
    char s288[0x80];
    char s208[0x80];
    char s188[0x80];
    char* base = lbl_80448058;
    void* temp = fn_803953B0(a0, a1);
    if (temp == 0) {
        return 0;
    }
    switch ((unsigned long)a2) {
    case 0x3:
    case 0x4:
        MGM_QUERY_WORD(lbl_8055126C)
    case 0x6:
        MGM_QUERY_WORD(lbl_80551254)
    case 0x19:
        MGM_QUERY_WORD(lbl_80551258)
    case 0x1A:
        MGM_QUERY_WORD(lbl_80551260)
    case 0x27:
        MGM_QUERY_WORD(lbl_8055125C)
    case 0x31:
        MGM_QUERY_WORD(lbl_80551264)
    case 0x30:
        MGM_QUERY_WORD(lbl_80551268)
    case 0x37:
        MGM_QUERY_BYTE(lbl_8054EE90)
    case 0x42:
        MGM_QUERY_WORD(lbl_80551270)
    case 0x56:
    case 0x58:
    case 0x5A:
    case 0x5C:
    case 0x5E:
    case 0x60:
    case 0x62:
    case 0x64:
        MGM_QUERY_WORD(lbl_80551284)
    case 0x6E:
        MGM_QUERY_WORD(lbl_8055127C)
    case 0x72:
        MGM_QUERY_WORD(lbl_80551288)
    case 0x4D:
        {
            void* v = MGM_Key55(temp);
            if (v != lbl_80551280) {
                return MGM_Convert(v, 0x4D, -1, 0);
            }
        }
    case 0x2:
    case 0x17:
    case 0x1B:
    case 0x1D:
    case 0x1E:
    case 0x25:
    case 0x28:
    case 0x33:
    case 0x34:
    case 0x36:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x46:
    case 0x48:
    case 0x4C:
    case 0x67:
    case 0x6B:
    case 0x6C:
        return MGM_Convert(temp, a2, -1, 0);
    case 0x16:
    case 0x38:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x57:
    case 0x59:
    case 0x5D:
    case 0x5F:
    case 0x61:
    case 0x63:
    case 0x68:
    case 0x6A:
    case 0x6D:
        fn_8003C590(s388, base + 0xDC, a1, a2);
        fn_800D196C(s388);
        return 0;
    case 0xFA:
    case 0xFB:
        {
            void* o1 = fn_803AA960((char*)temp + 0xC);
            void* v = fn_803AA90C((char*)temp + 0xC);
            if (v == 0 || o1 == 0) {
                fn_800D196C(base + 0x548);
                return 0;
            }
            if (a2 == 0xFA) return fn_8039512C(a0, v, o1);
            if (a2 == 0xFB) return fn_80395078(a0, v, o1);
            return 0;
        }
    case 0x4E:
        {
            void* v = MGM_Key55(temp);
            if (v != lbl_80551280) {
                return MGM_Convert2(v, 0x4E, 0);
            }
        }
    case 0x5:
    case 0x7:
    case 0x8:
    case 0x9:
    case 0xA:
    case 0xB:
    case 0x1C:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x4B:
    case 0x4F:
    case 0x65:
    case 0x69:
    case 0x70:
    case 0x71:
    case 0x73:
        return MGM_Convert2(temp, a2, 0);
    case 0xD:
    case 0x14:
    case 0x20:
    case 0x21:
    case 0x24:
    case 0x66:
        if ((unsigned long)(a3 - 0xB) <= 1) {
            return MGM_Convert(temp, a2, a3, 1);
        }
        fn_8003C590(s308, base + 0x590, a1, a2, a3);
        fn_800D196C(s308);
        return 0;
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x26:
        if ((unsigned long)(a3 - 0x6) <= 4) {
            return MGM_Convert(temp, a2, a3, 1);
        }
        fn_8003C590(s288, base + 0x608, a1, a2, a3);
        fn_800D196C(s288);
        return 0;
    case 0x49:
    case 0x4A:
        if ((unsigned long)a3 <= 5 || (unsigned long)(a3 - 0xB) <= 1) {
            return MGM_Convert(temp, a2, a3, 1);
        }
        fn_8003C590(s208, base + 0x688, a1, a2, a3);
        fn_800D196C(s208);
        return 0;
    default:
        fn_8003C590(s188, base + 0x700, a1, a2);
        fn_800D196C(s188);
        return 0;
    }
}

// virtual call slot 0x38 (out-pointer result), then slot 0x28 on the result
extern "C" unsigned char fn_80398754(void* self, void* arg) {
    PropertyRef ref = ((PropertySlots*)self)->lookup(arg);
    if (((const volatile PropertyRef&)ref).obj != 0) {
        unsigned char* t = (unsigned char*)((PropertySlots*)ref.obj)->value();
        unsigned char v;
        if (t == 0) {
            v = lbl_8055128C;
        } else {
            v = *t;
        }
        fn_803961F8(&ref.obj, -1);
        return v;
    }
    fn_803961F8(&ref.obj, -1);
    return lbl_8055128C;
}

// float property getter (switch on the property kind); 0.0f on failure
extern "C" float fn_803987EC(long a0, long a1, long a2, long a3) {
    char s138[0x80];
    char sB8[0x80];
    char s38[0x80];
    char s28[0x10];
    char s18[0x10];
    char s8[0x10];
    char* base = lbl_80448058;
    void* temp = fn_803953B0((void*)a0, a1);
    if (temp != 0) {
        switch (a2) {
        case 0x1f:
        case 0x23:
        case 0x32:
        case 0x35: {
            fn_80396190(s28, a2, -1, lbl_8054EE20, 0);
            float f = fn_803989C8(temp, s28);
            fn_803961F8(s28, -1);
            return f;
        }
        case 0xC:
            if ((unsigned long)(a3 - 0xB) <= 5) {
                fn_80396190(s18, a2, a3, lbl_8054EE20, 0);
                float f = fn_803989C8(temp, s18);
                fn_803961F8(s18, -1);
                return f;
            }
            fn_8003C590(s138, base + 0x2FC, a1, a2, a3);
            fn_800D196C(s138);
            /* falls through */
        case 0x22:
            if ((unsigned long)(a3 - 0xB) <= 1) {
                fn_80396190(s8, a2, a3, lbl_8054EE20, 0);
                float f = fn_803989C8(temp, s8);
                fn_803961F8(s8, -1);
                return f;
            }
            fn_8003C590(sB8, base + 0x378, a1, a2, a3);
            fn_800D196C(sB8);
            goto block_16;
        default:
            fn_8003C590(s38, base + 0x400, a1, a2);
            fn_800D196C(s38);
            goto block_16;
        }
    }
block_16:
    return lbl_8054F060;
}

// same as fn_80398754 for a float
extern "C" float fn_803989C8(void* self, void* arg) {
    PropertyRef ref = ((PropertySlots*)self)->lookup(arg);
    if (((const volatile PropertyRef&)ref).obj != 0) {
        float* t = (float*)((PropertySlots*)ref.obj)->value();
        float v;
        if (t == 0) {
            v = lbl_8054EEAC;
        } else {
            v = *t;
        }
        fn_803961F8(&ref.obj, -1);
        return v;
    }
    float r = lbl_8054EEAC;
    fn_803961F8(&ref.obj, -1);
    return r;
}

extern "C" long fn_80398A6C(void* unused, char* name) {
    char* p = (char*)fn_803F8444(lbl_8054EB40, name);
    if (p != 0) {
        return *(long*)(p + 8);
    }
    return -1;
}

extern "C" void fn_80398AA4(char* self) {
    unsigned long i = 0;
    while (i < *(unsigned long*)(self + 0x164)) {
        fn_800403C4(lbl_804A807C, *(void**)(*(char**)(self + 0x158) + i * *(unsigned long*)(self + 0x15C)));
        i++;
    }
    fn_80025170(self + 0x158);
}

// tail calls: fn_80398BE4 / fn_80398BFC branch to these, so they are defined after their callers
extern "C" long fn_80398BE4(long a, unsigned long b) {
    if (b == lbl_80550E88) {
        return a;
    }
    return fn_80398B08(a, b);
}

extern "C" long fn_80398BFC(long a, unsigned long b) {
    if (b == lbl_80550E88) {
        return a;
    }
    return fn_80398B1C(a, b);
}

extern "C" long fn_80398B08(long a, unsigned long b) {
    long r = a;
    if (b != lbl_80551228) {
        r = 0;
    }
    return r;
}

extern "C" long fn_80398B1C(long a, unsigned long b) {
    long r = a;
    if (b != lbl_80551228) {
        r = 0;
    }
    return r;
}

extern "C" void** fn_80398B30(void** p, void* v) {
    *p = v;
    if (v != 0) {
        *(unsigned long*)((char*)v + 4) += 1;
    }
    return p;
}

// tail call: fn_80398B4C branches to fn_80398B50, so it is defined before it
extern "C" void fn_80398B4C(void* p) {
    fn_80398B50(p);
}

extern "C" void fn_80398B50(void* p) {
    *(unsigned long*)((char*)p + 0) = 0;
    *(unsigned long*)((char*)p + 4) = 0;
    *(unsigned long*)((char*)p + 8) = 0;
}

extern "C" long fn_80398B64(void) {
    return 0;
}

extern "C" void* fn_80398B6C(void* self, long n) {
    if (self != 0) {
        fn_804012E8(self, 0);
        if (n > 0) {
            fn_802A5A10(self);
        }
    }
    return self;
}

extern "C" void* fn_80398BBC(void) {
    return lbl_80547618;
}

extern "C" void* fn_80398BC8(void) {
    return lbl_80547618;
}

extern "C" long fn_80398BD4(void) {
    return 0;
}

extern "C" unsigned long fn_80398BDC(void) {
    return lbl_80550E88;
}

extern "C" long fn_80398C14(void* self, void* src) {
    void* obj = src ? ((MgmQueryNode*)src)->query(lbl_80550E88) : 0;
    if (!obj) return 0;
    return fn_8039ADDC((char*)obj + 8, (char*)self + 8);
}
