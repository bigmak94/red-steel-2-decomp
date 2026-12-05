// PAR (particle systems) owner class: Update, Reinit, IFV value natives, value stack helpers, constructor and
// po_GetNewInstance at 0x800C4B18-0x800C5694 (packet D0422).
// PAR layout (size 0x244): +0x00 vptr (lbl_8044B828, no compiler vtable), +0x0A u16 (10), +0x18 owner (OBJ),
//   +0x20 element count, +0x24 element table (void**), +0x28 word, +0x2C MTH_tt_Box, +0x50 current subsystem,
//   +0x54 float scale, +0x58 int (-1), +0x5C MTH_tt_Vector3, +0x68 embedded object (ctor fn_8025E0AC),
//   +0x228..+0x240 words (flags at +0x230/+0x234/+0x238).
// IFV natives: the script VM pushes arguments; the native pops them last argument first (fn_8007E2C0), calls
// the subsystem function and returns pc + 4 (the `this`/pc register + 4).
// Value stack: buffer lbl_8054DE18 (byte top lbl_8054DE20), pointer stack lbl_8054DE1C (count lbl_8054DE24).
#include "LyN/lyn.h"

struct MTH_tt_Box;
class PAR;
struct PAR_Axes { MTH_tt_Vector3 a; float pa; MTH_tt_Vector3 b; float pb; MTH_tt_Vector3 c; };  // stride 0x10

class PAR_subsystem {
public:
    void IFVSetmat(long id, K3D_material* m);
    char pad000[0x1B4];
    unsigned char b1B4;                 // +0x1B4 (read by IFVGeti case 0x36)
};

class PAR {
public:
    PAR();
    void Update();
    void Reinit();
    void IFVSeti(long packed, long value);
    char* IFVSetv(long id, MTH_tt_Vector3* v);
    char* IFVGetv(long id);
    PAR_subsystem* po_SubSystem_GetByID(unsigned char id);
    PAR* po_GetNewInstance(OBJ* obj, MDF* mdf);
    void K3D_LinkElementSubsystem();
    void InitVisualInstance();

    void* vt;                           // +0x00
    char pad04[0x06];
    unsigned short u0A;                 // +0x0A
    char pad0C[0x0C];
    void* owner;                        // +0x18
    char pad1C[0x04];
    unsigned long count;                // +0x20
    void** table;                       // +0x24
    unsigned long z28;                  // +0x28
    char box2C[0x24];                   // +0x2C MTH_tt_Box
    PAR_subsystem* sub50;               // +0x50
    float f54;                          // +0x54
    long i58;                           // +0x58
    MTH_tt_Vector3 v5C;                 // +0x5C
    char pad68[0x1C0];                  // +0x68 embedded object
    unsigned long f228;                 // +0x228
    long f22C;                          // +0x22C
    long f230;                          // +0x230
    long f234;                          // +0x234
    long f238;                          // +0x238
    long f23C;                          // +0x23C
    long f240;                          // +0x240
};

extern char lbl_8044B828[];             // PAR vtable (vptr = the symbol itself)
extern char* lbl_8054DE18;              // value buffer base
extern long lbl_8054DE20;               // value buffer byte top
extern long lbl_8054DE24;               // pointer stack count
extern void** lbl_8054DE1C;             // pointer stack entries

extern "C" long fn_8007E2C0();                                            // pop long
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80120F20(void* self);                                  // base constructor
extern "C" void fn_8025E0AC(void* self);                                  // embedded object constructor
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void* fn_80076B78(unsigned long size);                         // heap alloc
extern "C" void* fn_8006D108(void* obj, long a, long b);                  // OBJ -> matrix pointer
extern "C" void fn_8003A818(PAR_Axes* out, void* m);                      // three axis vectors of a matrix
extern "C" void fn_801210A4(void* self);
extern "C" void fn_801A28C0(void* element);
extern "C" void fn_801A2A64(void* s, long key, long hi, long val);
extern "C" void fn_801A2F34(void* s, long key, long hi, float f);
extern "C" float fn_801A31A8(void* s, long key, long hi);
extern "C" void fn_801A341C(void* s, long key, long hi, void* v);
extern "C" MTH_tt_Vector3* fn_801A35C8(void* s, long key, long hi);
extern "C" long fn_801A2CDC(void* s, long key, long hi);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
void MTH_SetDefaultBox(MTH_tt_Box* b);
extern "C" void* __ct__3PARFv(void* self);                              // PAR::PAR()

// ---- 0x800C4B18: PAR::Update()
// NONMATCHING: 99.8% stack frame 0x50 vs 0x60 (16 bytes of locals the target has and this does not); logic and fsel select verified
void PAR::Update() {
    PAR_Axes ax;
    fn_8003A818(&ax, fn_8006D108(this->owner, 1, 1));
    this->f54 = PSVECMag(&ax.a);
    float b = PSVECMag(&ax.b);
    float m = PSVECMag(&ax.b);
    this->f54 = (float)__fsel(this->f54 - m, this->f54, b);
    float c = PSVECMag(&ax.c);
    float n = PSVECMag(&ax.c);
    this->f54 = (float)__fsel(this->f54 - n, this->f54, c);
}

// ---- 0x800C4BCC: PAR::Reinit()
void PAR::Reinit() {
    fn_801210A4(this);
    char* m = (char*)fn_8006D108(this->owner, 1, 1);
    MTH_M_VecCopy(&this->v5C, (MTH_tt_Vector3*)(m + 0x80));
    this->f234 = 1;
    this->f238 = 1;
    this->f240 = 0;
    this->f228 = 0;
    for (unsigned long i = 0; i < this->count; i++) {
        if (this->table[i] != 0) {
            fn_801A28C0(this->table[i]);
        }
    }
    this->K3D_LinkElementSubsystem();
    this->f230 = 1;
}

// ---- 0x800C4C78: PAR::IFVSeti(long, long)
// NONMATCHING: 98% switch compare chain has one extra branch at the end
void PAR::IFVSeti(long packed, long value) {
    if (this->table == 0) {
        return;
    }
    long key = (unsigned short)packed;
    long hi = packed >> 16;
    if ((unsigned long)(key - 0x32) <= 2) {
        return;
    }
    switch (key) {
    case 0x37:
        this->sub50 = (PAR_subsystem*)this->table[(unsigned char)value];
        return;
    case 0x36:
        this->sub50 = this->po_SubSystem_GetByID((unsigned char)value);
        return;
    case 0x35:
        this->sub50 = (PAR_subsystem*)value;
        return;
    case 0x3A:
        this->f238 = value;
        return;
    default:
        if (this->sub50 != 0) {
            fn_801A2A64(this->sub50, key, hi, value);
        } else {
            for (unsigned long i = 0; i < this->count; i++) {
                if (this->table[i] != 0) {
                    fn_801A2A64(this->table[i], key, hi, value);
                }
            }
        }
    }
}

// ---- 0x800C4D78: PAR::IFVGeti(long) (unnamed)
extern "C" long fn_800C4D78(PAR* self, long packed) {
    if (self->table == 0) {
        return 0;
    }
    long key = (unsigned short)packed;
    long hi = packed >> 16;
    switch (key) {
    case 0x32:
        return self->count;
    case 0x33:
        return (long)self->table[(unsigned char)hi];
    case 0x34:
        return (long)self->po_SubSystem_GetByID((unsigned char)hi);
    case 0x35:
        return (long)self->sub50;
    case 0x36:
        if (self->sub50 != 0) {
            return self->sub50->b1B4;
        }
        return -1;
    case 0x37:
        for (unsigned long i = 0; i < self->count; i++) {
            if (self->table[i] == self->sub50) {
                return i;
            }
        }
        return -1;
    case 0x3B:
        if (self->sub50 != 0) {
            return fn_801A2CDC(self->sub50, 0x3B, hi);
        } else {
            long r = 1;
            for (unsigned long i = 0; i < self->count; i++) {
                if (self->table[i] != 0) {
                    r &= fn_801A2CDC(self->table[i], 0x3B, hi);
                }
            }
            return r;
        }
    default:
        if (self->sub50 != 0) {
            return fn_801A2CDC(self->sub50, key, hi);
        }
        if (self->table[0] != 0) {
            return fn_801A2CDC(self->table[0], key, hi);
        }
        return 0;
    }
}

// ---- 0x800C4F28: PAR::IFVSetf(long, float) (unnamed)
// NONMATCHING: 95% clrlwi of the key placed before the mr of the high half in the subsystem path
extern "C" void fn_800C4F28(PAR* self, long packed, float f) {
    if (self->table == 0) {
        return;
    }
    unsigned long key;
    long hi = packed >> 16;
    if (self->sub50 != 0) {
        fn_801A2F34(self->sub50, (unsigned short)packed, hi, f);
        return;
    }
    key = (unsigned short)packed;
    for (unsigned long i = 0; i < self->count; i++) {
        if (self->table[i] != 0) {
            fn_801A2F34(self->table[i], key, hi, f);
        }
    }
}

// ---- 0x800C4FCC: PAR::IFVGetf(long) (unnamed)
extern "C" float fn_800C4FCC(PAR* self, long packed) {
    if (self->table == 0) {
        return 0.0f;
    }
    long hi = packed >> 16;
    if (self->sub50 != 0) {
        return fn_801A31A8(self->sub50, (unsigned short)packed, hi);
    }
    if (self->table[0] != 0) {
        return fn_801A31A8(self->table[0], (unsigned short)packed, hi);
    }
    return 0.0f;
}

// ---- 0x800C5014: PAR::IFV...(long, void*) (unnamed)
// NONMATCHING: 95% clrlwi of the key placed before the mr of the high half in the subsystem path
extern "C" void fn_800C5014(PAR* self, long packed, void* v) {
    if (self->table == 0) {
        return;
    }
    unsigned long key;
    long hi = packed >> 16;
    if (self->sub50 != 0) {
        fn_801A341C(self->sub50, (unsigned short)packed, hi, v);
        return;
    }
    key = (unsigned short)packed;
    for (unsigned long i = 0; i < self->count; i++) {
        if (self->table[i] != 0) {
            fn_801A341C(self->table[i], key, hi, v);
        }
    }
}

// ---- 0x800C50B4: PAR::IFVGetv-like (long) -> MTH_tt_Vector3* (unnamed)
extern "C" MTH_tt_Vector3* fn_800C50B4(PAR* self, long packed) {
    if (self->table == 0) {
        return 0;
    }
    long hi = packed >> 16;
    if (self->sub50 != 0) {
        return fn_801A35C8(self->sub50, (unsigned short)packed, hi);
    }
    if (self->table[0] != 0) {
        return fn_801A35C8(self->table[0], (unsigned short)packed, hi);
    }
    return 0;
}

// ---- 0x800C50FC: PAR::IFVSetmat(long, K3D_material*) (unnamed)
extern "C" void fn_800C50FC(PAR* self, long id, K3D_material* m) {
    if (self->table == 0) {
        return;
    }
    if (self->sub50 != 0) {
        self->sub50->IFVSetmat(id, m);
        return;
    }
    for (unsigned long i = 0; i < self->count; i++) {
        if (self->table[i] != 0) {
            ((PAR_subsystem*)self->table[i])->IFVSetmat(id, m);
        }
    }
}

// ---- 0x800C5188: native (4 pops -> fn_801A2A64) (unnamed)
extern "C" char* fn_800C5188(char* pc) {
    long p3;
    long p2;
    long p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    long p4 = fn_8007E2C0();
    if (p4 != 0) {
        fn_801A2A64((void*)p4, p3, p2, p1);
    }
    return pc + 4;
}

// ---- 0x800C51E8: PAR::IFVSetv(long, MTH_tt_Vector3*) native
// NONMATCHING: 93% pointer-stack register allocation (count/top/buffer temporaries)
char* PAR::IFVSetv(long id, MTH_tt_Vector3* v) {
    long p3;
    long p2;
    long p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    long val;
    if (p3 != 0) {
        val = fn_801A2CDC((void*)p3, p2, p1);
    } else {
        val = 0;
    }
    *(long*)(lbl_8054DE18 + lbl_8054DE20) = val;
    long n = lbl_8054DE24;
    char* buf = lbl_8054DE18;
    long top = lbl_8054DE20;
    long nn = n + 1;
    lbl_8054DE1C[n] = buf + top;
    lbl_8054DE24 = nn;
    lbl_8054DE20 = lbl_8054DE20 + 4;
    return (char*)this + 4;
}

// ---- 0x800C5284: PAR::IFVGetv(long) native (pops a float, sets it on the subsystem)
char* PAR::IFVGetv(long id) {
    lbl_8054DE20 = lbl_8054DE20 - 4;
    long c = lbl_8054DE24 - 1;
    lbl_8054DE24 = c;
    float f = *(float*)lbl_8054DE1C[c];
    long p2;
    long p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    long p3 = fn_8007E2C0();
    if (p3 != 0) {
        fn_801A2F34((void*)p3, p2, p1, f);
    }
    return (char*)this + 4;
}

// ---- 0x800C5334: native push float (unnamed); the helper fn_800C5320 is defined after this function
extern "C" float fn_800C5320(void* s, long key, long hi);

// NONMATCHING: 92% pointer-stack register allocation (count/top/buffer temporaries)
extern "C" char* fn_800C5334(char* pc) {
    long p3;
    long p2;
    long p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    float f = fn_800C5320((void*)p3, p2, p1);
    *(float*)(lbl_8054DE18 + lbl_8054DE20) = f;
    long n = lbl_8054DE24;
    char* buf = lbl_8054DE18;
    long top = lbl_8054DE20;
    long nn = n + 1;
    lbl_8054DE1C[n] = buf + top;
    lbl_8054DE24 = nn;
    lbl_8054DE20 = lbl_8054DE20 + 4;
    return pc + 4;
}

// ---- 0x800C5320: float helper (sub, key, hi) (unnamed); defined after its caller so it is not inlined
extern "C" float fn_800C5320(void* s, long key, long hi) {
    if (s != 0) {
        return fn_801A31A8(s, key, hi);
    }
    return 0.0f;
}

// ---- 0x800C53BC: native pop vector pointer and set (unnamed)
extern "C" char* fn_800C53BC(char* pc) {
    lbl_8054DE20 = lbl_8054DE20 - 12;
    long c = lbl_8054DE24 - 1;
    lbl_8054DE24 = c;
    void* vp = lbl_8054DE1C[c];
    long p2;
    long p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    long p3 = fn_8007E2C0();
    if (p3 != 0) {
        fn_801A341C((void*)p3, p2, p1, vp);
    }
    return pc + 4;
}

// ---- 0x800C5438: vector helper (sub, key, hi, dest) (unnamed); defined after its caller
extern "C" void fn_800C5438(void* s, long key, long hi, MTH_tt_Vector3* dest);

// ---- 0x800C547C: native push vector (unnamed)
// NONMATCHING: 99% pointer-stack register allocation (count/top temporaries)
extern "C" char* fn_800C547C(char* pc) {
    MTH_tt_Vector3 tmp;
    long p3;
    long p2;
    long p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    fn_800C5438((void*)p3, p2, p1, &tmp);
    char* dst = lbl_8054DE18 + lbl_8054DE20;
    MTH_M_VecCopy((MTH_tt_Vector3*)dst, &tmp);
    long n = lbl_8054DE24;
    lbl_8054DE1C[n] = dst;
    lbl_8054DE24 = n + 1;
    lbl_8054DE20 = lbl_8054DE20 + 12;
    return pc + 4;
}

// ---- 0x800C5438: vector helper (defined here, after fn_800C547C which calls it)
extern "C" void fn_800C5438(void* s, long key, long hi, MTH_tt_Vector3* dest) {
    if (s != 0) {
        MTH_tt_Vector3* v = fn_801A35C8(s, key, hi);
        MTH_M_VecCopy(dest, v);
    }
}

// ---- 0x800C5518: native IFVSetmat (unnamed)
extern "C" char* fn_800C5518(char* pc) {
    long p3;
    long p2;
    long p1;
    p1 = fn_8007E2C0();
    p2 = fn_8007E2C0();
    p3 = fn_8007E2C0();
    if (p3 != 0) {
        ((PAR_subsystem*)p3)->IFVSetmat(p2, (K3D_material*)p1);
    }
    return pc + 4;
}

// ---- 0x800C556C: PAR::PAR()
PAR::PAR() {
    fn_80120F20(this);
    this->vt = lbl_8044B828;
    this->z28 = 0;
    fn_8025E0AC(this->pad68);
    this->u0A = 10;
    this->count = 0;
    this->table = 0;
    this->sub50 = 0;
    this->f54 = 0.0f;
    this->i58 = -1;
    this->f22C = 1;
    this->f230 = 1;
    this->f234 = 1;
    this->f238 = 1;
    this->f23C = 0;
    this->f240 = 0;
    this->f228 = 0;
    memset(this->box2C, 0, 0x24);
    MTH_SetDefaultBox((MTH_tt_Box*)this->box2C);
    fn_80017540(&this->v5C, 0.0f, 0.0f, 0.0f);
}

// ---- 0x800C5630: PAR::po_GetNewInstance(OBJ*, MDF*)
PAR* PAR::po_GetNewInstance(OBJ* obj, MDF* mdf) {
    PAR* p;
    if (mdf != 0) {
        p = (PAR*)mdf;
    } else {
        p = (PAR*)fn_80076B78(0x244);
        if (p != 0) {
            p = (PAR*)__ct__3PARFv(p);
        }
    }
    p->owner = obj;
    p->InitVisualInstance();
    return p;
}
