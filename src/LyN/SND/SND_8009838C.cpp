// SND (sound) script API, 0x8009838C-0x80098C90 (continues SND_80097994.cpp): instance position reads, the
// stop/flag call, file request and duration, the sound-slot free list (fn_800986EC / fn_80098868), prefetch
// requests and the aux user. Packet D0315.
#include "LyN/lyn.h"

struct SLib_instance;
struct SLib_file;

// Sound instance. The virtual call at vtable offset 0x74 is slot 27 (vtable word 0 is offset-to-top,
// word 1 is typeinfo, so virtual slot i sits at 8 + 4*i).
struct SND_Inst {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27(long a, long b);
};

// Manager object (lbl_8054E004): vtable slot 3 (offset 0x14) creates an instance from a file record.
struct SND_Mgr {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(void* item, long a, long b, long c, long d);
};

// Pool/slot block (lbl_8054DDF0 + 0x20000 addressing): field at 0x2380C is the current handle, 0x23810 the next.
struct SND_Pool {
    char pad[0x23804];
    void* f23804;
    char pad2[4];
    unsigned long cur;
    unsigned long next;
};

struct SLib_prefetch {
    void PostRequest(const SLib_file* f, unsigned long a, unsigned long b, unsigned long c);
};

struct SLib_InstanceId {
    static SND_Inst* po_GetInstanceFromId(unsigned long id);
    static long New(SLib_instance* p);
};

extern "C" long fn_8007E2C0();                                  // VM pop (long)
extern "C" void* fn_8007E2EC();                                 // VM pop (pointer stack)
extern "C" float fn_8007F238();                                 // VM pop (float)
extern "C" void fn_8007E434(long v);                            // VM push (long)
extern "C" void fn_8007F298(float f);                           // VM push (float)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                 // VM push (vector)
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void fn_80098324(long id, MTH_tt_Vector3* out);
extern "C" void fn_80098474(long id, long a, long b);
extern "C" void* fn_800985BC(void* mgr, long id);
extern "C" void** fn_80025A9C(void* table, long id, long z);
extern "C" unsigned long fn_80076DE4(void* u, char* dst, unsigned long hi, unsigned short lo);
extern "C" long fn_801C67A8(void* p, long a, long b);
extern "C" void fn_801C8C1C(void* p, void* item);
extern "C" long fn_801C9374(void* p, void* item);
extern "C" void fn_801D0D84(long a, long b, long c);
extern "C" void fn_801D0F34();
extern "C" void __ct__13SLib_aux_userFv(void* self, long a, long b, float f);
extern "C" long __ct__11SLib_insertFv(void* self, long a);

extern void* lbl_8054DD84;
extern void* lbl_8054DDF0;
extern void* lbl_8054DE1C;
extern long lbl_8054DE20;
extern long lbl_8054DE24;
extern void* lbl_8054E004;

extern "C" char* fn_8009838C(char* pc) {
    MTH_tt_Vector3 v;
    fn_80098324(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_800983CC(long id, MTH_tt_Vector3* out) {
    SND_Inst* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (p) {
        char* q = (char*)p + 0xe4;
        if (q) {
            MTH_M_VecCopy(out, (MTH_tt_Vector3*)q);
        } else {
            fn_80017540(out, 0.0f, 1.0f, 0.0f);
        }
    }
}

extern "C" char* fn_80098434(char* pc) {
    MTH_tt_Vector3 v;
    fn_800983CC(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_80098474(long id, long a, long b) {
    SND_Inst* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (p) {
        if (a & 0x40000001) {
            if (b & 0x40000001) {
                p->vf27(0, 1);
            } else {
                p->vf27(0, 0);
            }
        }
    }
}

extern "C" char* fn_80098500(char* pc) {
    long y;
    long x;
    x = fn_8007E2C0();
    y = fn_8007E2C0();
    fn_80098474(fn_8007E2C0(), y, x);
    return pc + 4;
}

// Plays a file from the file table: returns the new instance id (0 when the file has no record).
long SND_FileRqPlay_C(long l) {
    SLib_instance* inst = 0;
    void* item = fn_800985BC(lbl_8054E004, l);
    if (item) {
        inst = (SLib_instance*)((SND_Mgr*)lbl_8054E004)->vf3(item, 0x20, 0, 0, 0);
    }
    return SLib_InstanceId::New(inst);
}

extern "C" void* fn_800985BC(void* mgr, long id) {
    void** slot = fn_80025A9C((char*)mgr + 0x9ac, id, 0);
    if (slot) return *slot;
    return 0;
}

extern "C" char* fn_800985F8(char* pc) {
    fn_8007E434(SND_FileRqPlay_C(fn_8007E2C0()));
    return pc + 4;
}

// Duration of a file in seconds (0.0 when the record or its header is missing).
// NONMATCHING: 98.6% the 2^52 conversion constant is loaded into f2 instead of f1
float SND_FileDurationGet_C(long l) {
    void* obj = fn_800985BC(lbl_8054E004, l);
    if (obj) {
        void** vt = *(void***)((char*)obj + 0xc);
        void* r = ((void* (*)(void*))vt[8])(obj);
        if (r) {
            unsigned long a = *(unsigned long*)((char*)r + 0x64);
            unsigned long b = *(unsigned long*)((char*)r + 0x44);
            return (float)a / (float)b;
        }
    }
    return 0.0f;
}

extern "C" char* fn_800986B4(char* pc) {
    fn_8007F298(SND_FileDurationGet_C(fn_8007E2C0()));
    return pc + 4;
}

// Slot free list: resolves the current handle, pops the next one from the pointer stack, applies it.
// The pool pointer is reloaded from lbl_8054DDF0 at each use (the target keeps no register across calls).
#define SND_POOL ((SND_Pool*)lbl_8054DDF0)
typedef unsigned long (*SND_Fn5)(void* u, char* dst, unsigned long hi, unsigned short lo, long x);

// NONMATCHING: 90.7% the resolve call with the extra argument (r7) goes through a 5-argument pointer type; else-branch register order differs
extern "C" char* fn_800986EC(char* pc) {
    unsigned long h = SND_POOL->cur;
    if (h & 1) {
        if (h & 0x10000) {
            long t7 = *(long*)((char*)lbl_8054DD84 + 0xc);
            SND_POOL->cur = ((SND_Fn5)fn_80076DE4)(lbl_8054DD84, (char*)t7 + 0x18, (h & 0xFFFF0000) >> 17,
                                    (unsigned short)((h & 0xFFFF) >> 1), t7);
        } else {
            SND_POOL->cur = fn_80076DE4(lbl_8054DD84, (char*)SND_POOL->f23804 + 0x2C, (h & 0xFFFF0000) >> 17,
                                    (unsigned short)((h & 0xFFFF) >> 1));
        }
    }
    unsigned long saved = SND_POOL->cur;
    SND_POOL->cur = SND_POOL->next;
    long handle = fn_8007E2C0();
    lbl_8054DE20 -= 4;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    unsigned long* item = (unsigned long*)((void**)lbl_8054DE1C)[n];
    unsigned long w = *item;
    char* p4 = (char*)w;
    if (w & 1) {
        if (w & 0x10000) {
            long t7 = *(long*)((char*)lbl_8054DD84 + 0xc);
            p4 = (char*)((SND_Fn5)fn_80076DE4)(lbl_8054DD84, (char*)t7 + 0x18, (w & 0xFFFF0000) >> 17,
                                    (unsigned short)((w & 0xFFFF) >> 1), t7);
        } else {
            p4 = (char*)fn_80076DE4(lbl_8054DD84, (char*)SND_POOL->f23804 + 0x2C, (w & 0xFFFF0000) >> 17,
                                    (unsigned short)((w & 0xFFFF) >> 1));
        }
    }
    fn_801D0D84(*(long*)((char*)saved + 0x24), *(long*)(p4 + 0x24), handle);
    return pc + 4;
}

// NONMATCHING: 87.2% same slot path as fn_800986EC without the apply step; register order of the resolve arguments differs
extern "C" char* fn_80098868(char* pc) {
    unsigned long h = SND_POOL->cur;
    if (h & 1) {
        if (h & 0x10000) {
            long t7 = *(long*)((char*)lbl_8054DD84 + 0xc);
            SND_POOL->cur = ((SND_Fn5)fn_80076DE4)(lbl_8054DD84, (char*)t7 + 0x18, (h & 0xFFFF0000) >> 17,
                                    (unsigned short)((h & 0xFFFF) >> 1), t7);
        } else {
            SND_POOL->cur = fn_80076DE4(lbl_8054DD84, (char*)SND_POOL->f23804 + 0x2C, (h & 0xFFFF0000) >> 17,
                                    (unsigned short)((h & 0xFFFF) >> 1));
        }
    }
    unsigned long saved = SND_POOL->cur;
    SND_POOL->cur = SND_POOL->next;
    if (*(long*)((char*)saved + 0x24) != 0) {
        fn_801D0F34();
    }
    return pc + 4;
}

extern "C" long fn_80098940(long id, long a, long b) {
    SND_Inst* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (p) {
        return fn_801C67A8(p, a, b);
    }
    return -1;
}

extern "C" char* fn_8009898C(char* pc) {
    void* x;
    void* y;
    x = fn_8007E2EC();
    y = fn_8007E2EC();
    fn_8007E434(fn_80098940(fn_8007E2C0(), (long)y, (long)x));
    return pc + 4;
}

extern "C" long fn_800989DC(long l) {
    void* item = fn_800985BC(lbl_8054E004, l);
    if (item) {
        ((SLib_prefetch*)*(void**)((char*)lbl_8054E004 + 0xa68))
            ->PostRequest((const SLib_file*)item, 0x80, 0, 0);
        return 0;
    }
    return -1;
}

extern "C" char* fn_80098A34(char* pc) {
    fn_8007E434(fn_800989DC(fn_8007E2C0()));
    return pc + 4;
}

extern "C" long fn_80098A6C(long l) {
    void* item = fn_800985BC(lbl_8054E004, l);
    if (item) {
        fn_801C8C1C(*(void**)((char*)lbl_8054E004 + 0xa68), item);
        return 0;
    }
    return -1;
}

extern "C" char* fn_80098AB8(char* pc) {
    fn_8007E434(fn_80098A6C(fn_8007E2C0()));
    return pc + 4;
}

extern "C" long fn_80098AF0(long l) {
    void* item = fn_800985BC(lbl_8054E004, l);
    if (item) {
        if (fn_801C9374(*(void**)((char*)lbl_8054E004 + 0xa68), item)) {
            return 1;
        }
    }
    return 0;
}

extern "C" char* fn_80098B44(char* pc) {
    fn_8007E434(fn_80098AF0(fn_8007E2C0()));
    return pc + 4;
}

extern "C" void fn_80098B7C(long a, float f) {
    long b = (long)(100.0f * f + 0.5f);
    __ct__13SLib_aux_userFv(*(void**)((char*)lbl_8054E004 + 0xa3c), a, b, f);
}

extern "C" char* fn_80098BC0(char* pc) {
    float f = fn_8007F238();
    long l = fn_8007E2C0();
    fn_80098B7C(l, f);
    return pc + 4;
}

extern "C" float fn_80098C08(long a) {
    long r = __ct__11SLib_insertFv(*(void**)((char*)lbl_8054E004 + 0xa3c), a);
    return 0.01f * (float)r;
}

extern "C" char* fn_80098C58(char* pc) {
    fn_8007F298(fn_80098C08(fn_8007E2C0()));
    return pc + 4;
}
