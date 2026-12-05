// SND (SLib sound instance) script API, 0x80096010-0x80096B84: matrix-from-owner rotations (Y and Z), the
// owner position/orientation pushes and pops, the float and int instance parameter get/set switches,
// SLib_instance::SetLocal, SND_Setv / fn_80096B10 (vector set/get by type), and the instance matrix copy.
// Packet D0335.
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix { char pad[0x40]; };

struct SLib {
    void* pt_GetMicroOwner(long i);
    void* pt_GetMicroOrientation(long i);
};

// Sound instance. Virtual slot i sits at 8 + 4*i (vtable word 0 is offset-to-top, word 1 typeinfo).
class SLib_instance {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual float vf7();
    virtual void vf8(MTH_tt_Vector3* v);
    virtual void vf9(void* m);
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16(long idx, float v);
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

    char pad0[0x44 - 4];
    long i44;
    char pad1[0x6c - 0x48];
    float f6c;
    float f70;
    float f74;
    char pad2[0xd8 - 0x78];
    MTH_tt_Vector3 vd8;
    MTH_tt_Matrix44 me4;
    char pad3[0x140 - 0x124];
    long i140;
    char pad4[0x154 - 0x144];
    MTH_tt_Matrix44 m154;
    char pad5[0x1a0 - 0x194];
    float local[16];

    void SetLocal(unsigned long i, float v);
};

struct SLib_InstanceId {
    static SLib_instance* po_GetInstanceFromId(unsigned long id);
};

// Engine free functions (C++ linkage for the named ones, the rest are fn_ extern "C").
void MTH_Matrix44SetIdentity(MTH_tt_Matrix44* m);
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* t, const MTH_tt_Matrix44* m);
void MTH_TrMatrixMakeRotUsingY(MTH_tt_TrMatrix* t, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixMakeRotUsingZ(MTH_tt_TrMatrix* t, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);

extern "C" long fn_8007E2C0();                                  // VM pop (long)
extern "C" float fn_8007F238();                                 // VM pop (float)
extern "C" MTH_tt_Vector3* fn_8007E678();                       // VM pop (vector pointer)
extern "C" void fn_8007E434(long v);                            // VM push (long)
extern "C" void fn_8007F298(float f);                           // VM push (float)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                 // VM push (vector)
extern "C" void fn_80036CC0(MTH_tt_Matrix44* dst, const MTH_tt_Matrix44* src);
extern "C" void fn_80085184(void* m);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);
extern "C" void fn_801BC55C(void* mgr, long id, void* m);
extern "C" void fn_801BC518(void* mgr, long id, void* v);
extern "C" long fn_801C828C(void* mgr, void* inst);
extern "C" void fn_800068C0(const char* fmt, ...);

extern void* lbl_8054E004;
extern void* lbl_8054DE1C;
extern long lbl_8054DE20;
extern long lbl_8054DE24;
extern float lbl_804BF0D0[32];

// NONMATCHING: 99.8% stack frame of the three local matrices is 0x10 smaller than the target
extern "C" void fn_80096010(long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    MTH_tt_TrMatrix c;
    MTH_tt_TrMatrix t;
    MTH_tt_Matrix44 m;
    MTH_Matrix44SetIdentity(&m);
    void* o = ((SLib*)lbl_8054E004)->pt_GetMicroOwner(id);
    if (o) {
        fn_80036CC0(&m, (const MTH_tt_Matrix44*)o);
    }
    fn_80085184(&t);
    MTH_TrMatrixSetRotation(&t, &m);
    MTH_TrMatrixMakeRotUsingY(&t, a, b);
    fn_801BC55C(lbl_8054E004, id, &c);
}

extern "C" char* fn_8009609C(char* pc) {
    MTH_tt_Vector3* b;
    MTH_tt_Vector3* a;
    a = fn_8007E678();
    b = fn_8007E678();
    fn_80096010(fn_8007E2C0(), b, a);
    return pc + 4;
}

// NONMATCHING: 99.8% same stack frame difference as fn_80096010
extern "C" void fn_800960E8(long id, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    MTH_tt_TrMatrix c;
    MTH_tt_TrMatrix t;
    MTH_tt_Matrix44 m;
    MTH_Matrix44SetIdentity(&m);
    void* o = ((SLib*)lbl_8054E004)->pt_GetMicroOwner(id);
    if (o) {
        fn_80036CC0(&m, (const MTH_tt_Matrix44*)o);
    }
    fn_80085184(&t);
    MTH_TrMatrixSetRotation(&t, &m);
    MTH_TrMatrixMakeRotUsingZ(&t, a, b);
    fn_801BC55C(lbl_8054E004, id, &c);
}

extern "C" char* fn_80096174(char* pc) {
    MTH_tt_Vector3* b;
    MTH_tt_Vector3* a;
    a = fn_8007E678();
    b = fn_8007E678();
    fn_800960E8(fn_8007E2C0(), b, a);
    return pc + 4;
}

extern "C" void fn_800961C0(long id, MTH_tt_Vector3* out) {
    void* o = ((SLib*)lbl_8054E004)->pt_GetMicroOwner(id);
    if (o) {
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)o);
    } else {
        fn_80017540(out, 1.0f, 0.0f, 0.0f);
    }
}

extern "C" char* fn_80096228(char* pc) {
    MTH_tt_Vector3 v;
    fn_800961C0(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_80096268(long id, MTH_tt_Vector3* out) {
    void* o = ((SLib*)lbl_8054E004)->pt_GetMicroOwner(id);
    if (o) {
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)((char*)o + 0x10));
    } else {
        fn_80017540(out, 0.0f, 1.0f, 0.0f);
    }
}

extern "C" char* fn_800962D0(char* pc) {
    MTH_tt_Vector3 v;
    fn_80096268(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_80096310(long id, MTH_tt_Vector3* out) {
    void* o = ((SLib*)lbl_8054E004)->pt_GetMicroOwner(id);
    if (o) {
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)((char*)o + 0x20));
    } else {
        fn_80017540(out, 0.0f, 0.0f, 1.0f);
    }
}

extern "C" char* fn_80096378(char* pc) {
    MTH_tt_Vector3 v;
    fn_80096310(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

// Pops a pointer from the pointer stack (lbl_8054DE1C, count lbl_8054DE24) and moves the byte counter
// lbl_8054DE20 down by 12, then passes the copied vector to the instance manager with a popped id.
extern "C" char* fn_800963B8(char* pc) {
    MTH_tt_Vector3 v;
    lbl_8054DE20 -= 12;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    MTH_M_VecCopy(&v, (MTH_tt_Vector3*)((void**)lbl_8054DE1C)[n]);
    fn_801BC518(lbl_8054E004, fn_8007E2C0(), &v);
    return pc + 4;
}

extern "C" void fn_80096438(long id, MTH_tt_Vector3* out) {
    void* o = ((SLib*)lbl_8054E004)->pt_GetMicroOrientation(id);
    if (o) {
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)o);
    } else {
        fn_8001594C(out);
    }
}

extern "C" char* fn_80096494(char* pc) {
    MTH_tt_Vector3 v;
    fn_80096438(fn_8007E2C0(), &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" char* fn_800964D4(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E434(0);
    return pc + 4;
}

extern "C" char* fn_80096514(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    fn_8007E434(0x80000002);
    return pc + 4;
}

// Parameter setter by index. For a non-null instance only indices 0x6E..0x7D reach vtable slot 16 in the
// target. The int/float field stores for 0x0A..0x64 sit in the else branch of the same range test (p == 0),
// so they are never executed; kept here to match the code layout.
// NONMATCHING: 88.8% the compiler folds the 0x96..0xb5 and 0x46..0x64 range tests into subi/cmplwi (target keeps cmpwi/blt/bgt pairs)
extern "C" long fn_80096554(long idx, SLib_instance* p, float v) {
    if (idx < 0x96) {
        goto not_store;
    }
    if (idx > 0xb5) {
        goto not_store;
    }
    lbl_804BF0D0[idx - 0x96] = v;
    goto done;
not_store:
    if (p == 0) {
        return 0x80000001;
    }
    if (idx < 0x6e) {
        goto done;
    }
    if (idx > 0x7d) {
        goto done;
    }
    if (p != 0) {
        p->vf16(idx - 0x6e, v);
        goto done;
    }
    if (idx < 0x46) {
        goto chain_0a;
    }
    if (idx > 0x64) {
        goto chain_0a;
    }
    *(long*)((char*)p + idx * 4 - 0xbc) = (long)(100.0f * v + 0.5f);
    goto done;
chain_0a:
    if (idx == 0x0a) {
        p->i44 = (long)(100.0f * v + 0.5f);
        goto done;
    }
    if (idx == 0x14) {
        p->f6c = v;
        goto done;
    }
    if (idx == 0x1e) {
        p->f70 = v;
        goto done;
    }
    if (idx == 0x28) {
        p->f74 = v;
        goto done;
    }
    return 0x80000002;
done:
    return 0;
}

extern "C" char* fn_80096690(char* pc) {
    float v = fn_8007F238();
    long idx;
    long id;
    id = fn_8007E2C0();
    idx = fn_8007E2C0();
    fn_8007E434(fn_80096554(idx, SLib_InstanceId::po_GetInstanceFromId(id), v));
    return pc + 4;
}

// Parameter getter by index (mirror of fn_80096554). Default and missing-instance value is 2^31.
// NONMATCHING: 93.9% the 0x96..0xb5 range test is folded to subi/cmplwi, and the dead duplicate 0x2D case reuses cr1 instead of a fresh cmpwi
extern "C" float fn_800966F8(long idx, SLib_instance* p) {
    if (idx == 0x2d) {
        return p->vf7();
    }
    if (idx >= 0x96 && idx <= 0xb5) {
        return lbl_804BF0D0[idx - 0x96];
    }
    if (p == 0) {
        return 2147483648.0f;
    }
    switch (idx) {
    case 0x6e:
    case 0x6f:
    case 0x70:
    case 0x71:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7a:
    case 0x7b:
    case 0x7c:
    case 0x7d:
    {
        long k = idx - 0x6e;
        return p->local[k];
    }
    case 0x0a:
        return 0.01f * (float)p->i44;
    case 0x14:
        return p->f6c;
    case 0x1e:
        return p->f70;
    case 0x28:
        return p->f74;
    case 0x2d:
        return p->vf7();
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4a:
    case 0x4b:
    case 0x4c:
    case 0x4d:
    case 0x4e:
    case 0x4f:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
    case 0x5a:
    case 0x5b:
    case 0x5c:
    case 0x5d:
    case 0x5e:
    case 0x5f:
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x64:
    {
        return 0.01f * (float)*(long*)((char*)p + idx * 4 - 0xbc);
    }
    default:
        return 2147483648.0f;
    }
}

extern "C" char* fn_80096878(char* pc) {
    long idx;
    long id;
    id = fn_8007E2C0();
    idx = fn_8007E2C0();
    fn_8007F298(fn_800966F8(idx, SLib_InstanceId::po_GetInstanceFromId(id)));
    return pc + 4;
}

void SLib_instance::SetLocal(unsigned long i, float v) {
    local[i] = v;
}

// Vector setter by type: 0x3C/0x3D/0x3E write row 0/1/2 of the instance matrix copy and call vtable slot 9,
// 0x32 calls vtable slot 8 with the vector. Unknown types return 0x80000002.
long SND_Setv(long type, SLib_instance* p, MTH_tt_Vector3* v) {
    MTH_tt_Matrix44 m;
    switch (type) {
    case 0x3c:
        fn_80036CC0(&m, &p->me4);
        MTH_M_VecCopy((MTH_tt_Vector3*)&m, v);
        p->vf9(&m);
        break;
    case 0x3d:
        fn_80036CC0(&m, &p->me4);
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)&m + 0x10), v);
        p->vf9(&m);
        break;
    case 0x3e:
        fn_80036CC0(&m, &p->me4);
        MTH_M_VecCopy((MTH_tt_Vector3*)((char*)&m + 0x20), v);
        p->vf9(&m);
        break;
    case 0x32:
        p->vf8(v);
        break;
    default:
        return 0x80000002;
    }
    return 0;
}

// Instance matrix reset: copies the matrix into the instance slot at 0x154 and clears the int at 0x140.
extern "C" void fn_80096A00(SLib_instance* self, const MTH_tt_Matrix44* m) {
    fn_80036CC0(&self->m154, m);
    self->i140 = 0;
}

extern "C" long fn_80096A38(long type, long id, MTH_tt_Vector3* v) {
    SLib_instance* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (p == 0) {
        return 0x80000001;
    }
    if (fn_801C828C(lbl_8054E004, p) == 0) {
        fn_800068C0("[SNK]ERR5002: Invalid sound instance.\n");
        return -1;
    }
    return SND_Setv(type, p, v);
}

extern "C" char* fn_80096AC0(char* pc) {
    long type;
    long id;
    MTH_tt_Vector3* v;
    v = fn_8007E678();
    id = fn_8007E2C0();
    type = fn_8007E2C0();
    fn_8007E434(fn_80096A38(type, id, v));
    return pc + 4;
}

// Vector getter by type (mirror of SND_Setv): 0x32 reads the vector at 0xD8, 0x3C/0x3D/0x3E read rows of the
// matrix at 0xE4.
extern "C" void fn_80096B10(long type, SLib_instance* p, MTH_tt_Vector3* out) {
    switch (type) {
    case 0x32:
        MTH_M_VecCopy(out, &p->vd8);
        return;
    case 0x3c:
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)&p->me4);
        return;
    case 0x3d:
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)((char*)&p->me4 + 0x10));
        return;
    case 0x3e:
        MTH_M_VecCopy(out, (MTH_tt_Vector3*)((char*)&p->me4 + 0x20));
        return;
    }
}
