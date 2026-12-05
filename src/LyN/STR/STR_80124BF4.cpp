// SNF (sound neighbourhood) loader, the registration table of fn_80124F7C and the ZON queue natives. Packet D0254: 80124BF4..80126084.
#include "LyN/lyn.h"

struct LOA_tt_Ref { char pad0[4]; long f4; OBJ* f8; };
struct ZON_tt_Area {                     // 0x18 bytes, one entry of an area list (same layout as STR_80127D68.cpp)
    unsigned long key;                   // 0x00
    char pad04[2];                       // 0x04..0x05
    unsigned short cnt6;                 // 0x06
    void** objs8;                        // 0x08
    unsigned long n;                     // 0x0C (count of entries in arr)
    unsigned long* arr;                  // 0x10
    char pad14[4];                       // 0x14..0x17
};
class ZON_Zon {
public:
    ZON_tt_Area* pt_GetBind(unsigned long key, unsigned long layer);
    void AfterLoading();
    unsigned char* p_LoadFromBuffer(unsigned char* cur);
};

// SNF layout (raw offsets): 0x00 vptr, 0x08 record count (u16), 0x20 flags, 0x24 ZON_Zon*, 0x28 sound key,
// 0x2C float, records of stride 0x90 at self + i*0x90: 0x30 handle, 0x34 loader out, 0x4C type (u16), 0x4E value (u16), 0x58 ptr table.
class SNF {
public:
    virtual void fv0(long flag);         // vtable slot 0 (deleting destructor; called with 1 on load failure)
    static SNF* p_Callback_LoadSNF(LOA_tt_Ref* ref);
    static SNF* spo_GetNewSNFInstance(OBJ* o, MDF* m);
    void AfterLoading();
    long Load(OBJ* obj, unsigned long id, void** out);
    void SortBind();
    void Occluder_RegisterMe() const;
};

extern char lbl_804A807C[0x480];         // heap
extern unsigned long lbl_8054DD80;       // loader manager
extern char* lbl_8054DD84;               // universe
extern char* lbl_8054DDF0;               // queue owner: head at +0x2380C, next at +0x23810, list pointer at +0x23804
extern char lbl_804B2904[0x28];          // IO set for callback registration
extern char lbl_80427528[];
extern long lbl_8054DE20;
extern long lbl_8054DE24;
extern char** lbl_8054DE1C;

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80025B18(void* o, unsigned long key, void* payload);
extern "C" unsigned char* fn_8003101C(unsigned long mgr, LOA_tt_Ref* ref, unsigned long* sz, long a, long b, long c);
extern "C" unsigned char* fn_801216E8(SNF* snf, unsigned char* cur, long a);
extern "C" void fn_801217E8(SNF* snf, long a);
extern "C" unsigned long fn_8002CCDC(void* cur, long kind, long a, long b);
extern "C" float fn_8002CE54(void* cur, long kind, long a);
extern "C" void fn_800312A4(void* id, void* out, void* cb, void* obj, long flag);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* user);
extern "C" unsigned long* fn_802CC540(long key);
extern "C" void fn_8006D598(void* a, const char* b, ...);
extern "C" void fn_801D0A18();
void SLib_sndobj_Resolve(unsigned long& key);
extern "C" long fn_8007E2C0();           // VM pop (long)
extern "C" void fn_8007E434(long v);     // VM push (long)
extern "C" void fn_8007F298(float v);    // VM push (float)
extern "C" void fn_8017AF54(long v);
extern "C" long fn_8017AF5C(char* pc);
extern "C" unsigned long fn_8017AF4C(char* pc);
extern "C" void fn_8017AF38(unsigned long v);
extern "C" unsigned long fn_802A61DC(float v);     // float -> unsigned runtime helper
extern "C" unsigned long fn_80076DE4(void* u, char* list, unsigned long hi, unsigned short lo);

// Packet natives (defined below).
extern "C" char* fn_80125764(char* pc);
extern "C" char* fn_80125ABC(char* pc);
extern "C" char* fn_80125E14(char* pc);
extern "C" char* fn_80125838(char* pc);
extern "C" char* fn_80125B90(char* pc);
extern "C" char* fn_80125EE4(char* pc);
extern "C" char* fn_8012590C(char* pc);
extern "C" char* fn_80125C64(char* pc);
extern "C" char* fn_80125FB4(char* pc);
extern "C" char* fn_801259E0(char* pc);
extern "C" char* fn_80125D38(char* pc);
extern "C" char* fn_80125558(char* pc);
extern "C" char* fn_801255B4(char* pc);
extern "C" char* fn_801254F0(char* pc);
extern "C" char* fn_80125524(char* pc);

// Natives of the other registration entries (defined in other packets).
extern "C" char* fn_8012616C(char* pc);
extern "C" char* fn_801264F4(char* pc);
extern "C" char* fn_8012624C(char* pc);
extern "C" char* fn_801265E0(char* pc);
extern "C" char* fn_8012632C(char* pc);
extern "C" char* fn_801266CC(char* pc);
extern "C" char* fn_8012640C(char* pc);
extern "C" char* fn_801267B8(char* pc);
extern "C" char* fn_801268AC(char* pc);
extern "C" char* fn_80126A38(char* pc);
extern "C" char* fn_80126084(char* pc);

// ---------------------------------------------------------------- SNF loader
// NONMATCHING: 90% 8 bytes short: register allocation in the loader and the branch layout of the n == 0 test (logic verified)
SNF* SNF::p_Callback_LoadSNF(LOA_tt_Ref* ref) {
    unsigned char* cur;
    unsigned long sz8;
    cur = fn_8003101C(lbl_8054DD80, ref, &sz8, 0, 0, -1);
    if (cur == 0) {
        return 0;
    }
    SNF* self = spo_GetNewSNFInstance(ref->f8, 0);
    cur = fn_801216E8(self, cur, ref->f4);
    if (cur == 0) {
        if (self != 0) {
            self->fv0(1);
        }
        return 0;
    }
    unsigned long n = *(unsigned short*)((char*)self + 0x8);
    if (n == 0) {
        n = fn_8002CCDC(&cur, 2, 0, 0);
    }
    cur = ((ZON_Zon*)*(char**)((char*)self + 0x24))->p_LoadFromBuffer(cur);
    if (cur == 0) {
        fn_800403C4(lbl_804A807C, *(void**)((char*)self + 0x24));
        if (self != 0) {
            self->fv0(1);
        }
        return 0;
    }
    *(unsigned long*)((char*)self + 0x28) = fn_8002CCDC(&cur, 2, 0, 0);
    if (*(unsigned long*)((char*)self + 0x28) == 0) {
        fn_8006D598(lbl_80427528, 0);
    }
    unsigned long i = 0;
    long off = 0;
    do {
        char* rec = (char*)self + off;
        *(unsigned long*)(rec + 0x30) = fn_8002CCDC(&cur, 2, 0, 0);
        if (*(unsigned long*)(rec + 0x30) != 0) {
            fn_800312A4((void*)*(unsigned long*)(rec + 0x30), rec + 0x34, (void*)fn_801D0A18, 0, 0);
        }
        if (n < 2) {
            break;
        }
        i++;
        off += 0x90;
    } while (i < 2);
    if (n >= 1) {
        *(float*)((char*)self + 0x2c) = fn_8002CE54(&cur, 2, 0);
    }
    if (n >= 3) {
        unsigned long j = 0;
        long o90 = 0;
        long o14 = 0;
        do {
            char* zr = *(char**)((char*)self + 0x24) + o14;
            if (*(unsigned long*)(zr + 0x8) != 0) {
                unsigned long size = *(unsigned long*)(zr + 0x8) * 4;
                unsigned long* tbl = fn_802CC540(0);
                unsigned long idx = tbl != 0 ? tbl[*(unsigned long*)(lbl_804A807C + 0x388)] : 0;
                void* user = *(void**)(lbl_804A807C + idx * 0x2c + 0x3c);
                char* rec = (char*)self + o90;
                *(void**)(rec + 0x58) = fn_800400DC(lbl_804A807C, size, user);
                for (unsigned long k = 0; k < *(unsigned long*)(*(char**)((char*)self + 0x24) + o14 + 0x8); k++) {
                    ((unsigned long*)*(void**)(rec + 0x58))[k] = fn_8002CCDC(&cur, 2, 0, 0);
                }
            }
            j++;
            o90 += 0x90;
            o14 += 0x14;
        } while (j < 2);
    } else {
        self->SortBind();
    }
    if (n >= 4) {
        *(unsigned long*)((char*)self + 0x20) = fn_8002CCDC(&cur, 2, 0, 0);
    }
    fn_801217E8(self, ref->f4);
    return self;
}

void SNF::AfterLoading() {
    if (*(char**)((char*)this + 0x24) != 0) {
        ((ZON_Zon*)*(char**)((char*)this + 0x24))->AfterLoading();
    }
    SLib_sndobj_Resolve(*(unsigned long*)((char*)this + 0x28));
    if ((*(unsigned long*)((char*)this + 0x20) & 0xC) != 0) {
        Occluder_RegisterMe();
    }
}

long SNF::Load(OBJ* obj, unsigned long id, void** out) {
    fn_800312A4((void*)id, out, (void*)p_Callback_LoadSNF, (void*)obj, 0);
    return 1;
}

extern "C" unsigned long fn_80124F74() {
    return 0x10;
}

// Registers the 26 callbacks of this instance with the IO set: key = (u16 at +0xA) + n << 16.
extern "C" void fn_80124F7C(char* self) {
    void* b0[3]; void* b1[3]; void* b2[3]; void* b3[3]; void* b4[3]; void* b5[3]; void* b6[3]; void* b7[3];
    void* b8[3]; void* b9[3]; void* b10[3]; void* b11[3]; void* b12[3]; void* b13[3]; void* b14[3]; void* b15[3];
    void* b16[3]; void* b17[3]; void* b18[3]; void* b19[3]; void* b20[3]; void* b21[3]; void* b22[3]; void* b23[3];
    void* b24[3]; void* b25[3];
    memset(b0, 0, 12);  b0[0] = (void*)fn_80125764;  b0[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00010000);  fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00010000, b0);
    memset(b1, 0, 12);  b1[0] = (void*)fn_80125ABC;  b1[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00020000);  fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00020000, b1);
    memset(b2, 0, 12);  b2[0] = (void*)fn_80125E14;  b2[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00030000);  fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00030000, b2);
    memset(b3, 0, 12);  b3[0] = (void*)fn_8012616C;  b3[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00040000);  fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00040000, b3);
    memset(b4, 0, 12);  b4[0] = (void*)fn_801264F4;  b4[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00050000);  fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00050000, b4);
    memset(b5, 0, 12);  b5[0] = (void*)fn_80125838;  b5[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00060000);  fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00060000, b5);
    memset(b6, 0, 12);  b6[0] = (void*)fn_80125B90;  b6[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00070000);  fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00070000, b6);
    memset(b7, 0, 12);  b7[0] = (void*)fn_80125EE4;  b7[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00080000);  fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00080000, b7);
    memset(b8, 0, 12);  b8[0] = (void*)fn_8012624C;  b8[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00090000);  fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00090000, b8);
    memset(b9, 0, 12);  b9[0] = (void*)fn_801265E0;  b9[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x000A0000);  fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x000A0000, b9);
    memset(b10, 0, 12); b10[0] = (void*)fn_8012590C; b10[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x000B0000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x000B0000, b10);
    memset(b11, 0, 12); b11[0] = (void*)fn_80125C64; b11[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x000C0000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x000C0000, b11);
    memset(b12, 0, 12); b12[0] = (void*)fn_80125FB4; b12[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x000D0000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x000D0000, b12);
    memset(b13, 0, 12); b13[0] = (void*)fn_8012632C; b13[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x000E0000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x000E0000, b13);
    memset(b14, 0, 12); b14[0] = (void*)fn_801266CC; b14[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x000F0000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x000F0000, b14);
    memset(b15, 0, 12); b15[0] = (void*)fn_801259E0; b15[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00120000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00120000, b15);
    memset(b16, 0, 12); b16[0] = (void*)fn_80125D38; b16[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00130000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00130000, b16);
    memset(b17, 0, 12); b17[0] = (void*)fn_80126084; b17[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00140000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00140000, b17);
    memset(b18, 0, 12); b18[0] = (void*)fn_8012640C; b18[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00150000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00150000, b18);
    memset(b19, 0, 12); b19[0] = (void*)fn_801267B8; b19[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00160000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00160000, b19);
    memset(b20, 0, 12); b20[0] = (void*)fn_80125558; b20[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x001E0000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x001E0000, b20);
    memset(b21, 0, 12); b21[0] = (void*)fn_801255B4; b21[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x001F0000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x001F0000, b21);
    memset(b22, 0, 12); b22[0] = (void*)fn_801254F0; b22[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00200000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00200000, b22);
    memset(b23, 0, 12); b23[0] = (void*)fn_80125524; b23[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00210000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00210000, b23);
    memset(b24, 0, 12); b24[0] = (void*)fn_801268AC; b24[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00220000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00220000, b24);
    memset(b25, 0, 12); b25[0] = (void*)fn_80126A38; b25[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00230000); fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00230000, b25);
}

// ---------------------------------------------------------------- VM natives (queue of SNF cells)
// Queue step shared by the natives below: a pending cell (bit 0) is resolved through fn_80076DE4 first.
#define SNFQ_REFRESH()                                                                \
    do {                                                                              \
        char* gq_ = lbl_8054DDF0 + 0x20000;                                           \
        unsigned long v_ = *(unsigned long*)(gq_ + 0x380c);                           \
        if (v_ & 1) {                                                                 \
            if (v_ & 0x10000) {                                                       \
                unsigned long r_ = fn_80076DE4(lbl_8054DD84,                          \
                                 *(char**)(lbl_8054DD84 + 0xc) + 0x18,                \
                                 (v_ & 0xFFFF0000) >> 17,                             \
                                 (unsigned short)((v_ & 0xFFFF) >> 1));               \
                *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = r_;                       \
            } else {                                                                  \
                unsigned long r_ = fn_80076DE4(lbl_8054DD84,                          \
                                 *(char**)(gq_ + 0x3804) + 0x2c,                      \
                                 (v_ & 0xFFFF0000) >> 17,                             \
                                 (unsigned short)((v_ & 0xFFFF) >> 1));               \
                *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = r_;                       \
            }                                                                         \
        }                                                                             \
    } while (0)

#define SNFQ_POP(dst)                                                                                     \
    do {                                                                                                  \
        dst = *(unsigned long*)(lbl_8054DDF0 + 0x2380C);                                                  \
        *(unsigned long*)(lbl_8054DDF0 + 0x2380C) = *(unsigned long*)(lbl_8054DDF0 + 0x23810);            \
    } while (0)

extern "C" char* fn_801254F0(char* pc) {
    fn_8017AF54(fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_80125524(char* pc) {
    fn_8007E434(fn_8017AF5C(pc));
    return pc + 4;
}

extern "C" char* fn_80125558(char* pc) {
    lbl_8054DE20 = lbl_8054DE20 - 4;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    float f = *(float*)(lbl_8054DE1C[n]);
    fn_8017AF38(fn_802A61DC(f));
    return pc + 4;
}

extern "C" char* fn_801255B4(char* pc) {
    unsigned long u = fn_8017AF4C(pc);
    fn_8007F298((float)u);
    return pc + 4;
}

// Record lookup: type (u16 at +0x4C) == 1 -> value (u16 at +0x4E), else -1.
extern "C" long fn_80125600(char* self, long idx) {
    if (*(char**)(self + 0x24) == 0) {
        return -1;
    }
    char* item = self + idx * 0x90;
    if (*(unsigned short*)(item + 0x4c) == 1) {
        return *(unsigned short*)(item + 0x4e);
    }
    return -1;
}

// Record lookup: type 2 or 3 -> value, else -1.
extern "C" long fn_80125638(char* self, long idx) {
    if (*(char**)(self + 0x24) == 0) {
        return -1;
    }
    char* item = self + idx * 0x90;
    if (*(unsigned short*)(item + 0x4c) == 2) {
        return *(unsigned short*)(item + 0x4e);
    }
    if (*(unsigned short*)(item + 0x4c) == 3) {
        return *(unsigned short*)(item + 0x4e);
    }
    return -1;
}

// Bind lookup for (key, layer): the bind's count, or 0.
extern "C" unsigned long fn_80125680(char* self, unsigned long a, unsigned long b) {
    ZON_Zon* zon = *(ZON_Zon**)(self + 0x24);
    if (zon == 0) {
        return 0;
    }
    ZON_tt_Area* bind = zon->pt_GetBind(b, a);
    if (bind != 0) {
        return bind->n;
    }
    return 0;
}

// Bind lookup for (key, layer): element idx of the bind's array, dereferenced, or -1.
extern "C" long fn_801256D4(char* self, unsigned long a, unsigned long b, long idx) {
    ZON_Zon* zon = *(ZON_Zon**)(self + 0x24);
    if (zon == 0) {
        return -1;
    }
    ZON_tt_Area* bind = zon->pt_GetBind(b, a);
    if (bind == 0) {
        return -1;
    }
    if (bind->arr == 0) {
        return -1;
    }
    if (idx >= (long)bind->n) {
        return -1;
    }
    return *(long*)(bind->arr[idx]);
}

// Queue natives: no argument (or a popped index), refresh the head cell, pop it, push the lookup result.
// NONMATCHING: 86% register allocation in the queue refresh block (logic and size verified)
extern "C" char* fn_80125764(char* pc) {
    SNFQ_REFRESH();
    unsigned long h;
    SNFQ_POP(h);
    fn_8007E434(fn_80125600((char*)h, 0));
    return pc + 4;
}

// NONMATCHING: 86% register allocation in the queue refresh block (logic and size verified)
extern "C" char* fn_80125838(char* pc) {
    SNFQ_REFRESH();
    unsigned long h;
    SNFQ_POP(h);
    fn_8007E434(fn_80125600((char*)h, 0));
    return pc + 4;
}

// NONMATCHING: 86% register allocation in the queue refresh block (logic and size verified)
extern "C" char* fn_8012590C(char* pc) {
    SNFQ_REFRESH();
    unsigned long h;
    SNFQ_POP(h);
    fn_8007E434(fn_80125600((char*)h, 1));
    return pc + 4;
}

// NONMATCHING: 87% register allocation in the queue refresh block (logic and size verified)
extern "C" char* fn_801259E0(char* pc) {
    long idx = fn_8007E2C0();
    SNFQ_REFRESH();
    unsigned long h;
    SNFQ_POP(h);
    fn_8007E434(fn_80125600((char*)h, idx));
    return pc + 4;
}

// NONMATCHING: 86% register allocation in the queue refresh block (logic and size verified)
extern "C" char* fn_80125ABC(char* pc) {
    SNFQ_REFRESH();
    unsigned long h;
    SNFQ_POP(h);
    fn_8007E434(fn_80125638((char*)h, 0));
    return pc + 4;
}

// NONMATCHING: 86% register allocation in the queue refresh block (logic and size verified)
extern "C" char* fn_80125B90(char* pc) {
    SNFQ_REFRESH();
    unsigned long h;
    SNFQ_POP(h);
    fn_8007E434(fn_80125638((char*)h, 0));
    return pc + 4;
}

// NONMATCHING: 86% register allocation in the queue refresh block (logic and size verified)
extern "C" char* fn_80125C64(char* pc) {
    SNFQ_REFRESH();
    unsigned long h;
    SNFQ_POP(h);
    fn_8007E434(fn_80125638((char*)h, 1));
    return pc + 4;
}

// NONMATCHING: 87% register allocation in the queue refresh block (logic and size verified)
extern "C" char* fn_80125D38(char* pc) {
    long idx = fn_8007E2C0();
    SNFQ_REFRESH();
    unsigned long h;
    SNFQ_POP(h);
    fn_8007E434(fn_80125638((char*)h, idx));
    return pc + 4;
}

// Float queue natives: refresh and pop the head cell, push one of its float fields.
// NONMATCHING: 86% register allocation in the queue refresh block (logic and size verified)
extern "C" char* fn_80125E14(char* pc) {
    SNFQ_REFRESH();
    unsigned long h;
    SNFQ_POP(h);
    fn_8007F298(*(float*)(h + 0x38));
    return pc + 4;
}

// NONMATCHING: 86% register allocation in the queue refresh block (logic and size verified)
extern "C" char* fn_80125EE4(char* pc) {
    SNFQ_REFRESH();
    unsigned long h;
    SNFQ_POP(h);
    fn_8007F298(*(float*)(h + 0x38));
    return pc + 4;
}

// NONMATCHING: 86% register allocation in the queue refresh block (logic and size verified)
extern "C" char* fn_80125FB4(char* pc) {
    SNFQ_REFRESH();
    unsigned long h;
    SNFQ_POP(h);
    fn_8007F298(*(float*)(h + 0xc8));
    return pc + 4;
}
