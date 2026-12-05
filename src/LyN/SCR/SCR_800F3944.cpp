// Script API: SCR data-set variable reads (float / int / curve) and their VM natives, the TOOhash<char*, Ul, 4>
// name table (bAddValue / bAddElement / dtor), 0x800F3944-0x800F4674.
#include "LyN/lyn.h"

struct SCR;
struct SCR_tt_DataSet_;

extern char lbl_804A807C[0x480];                                        // K3D heap manager
extern void* lbl_8054DD84;                                              // universe
extern void* lbl_8054DDF0;                                              // engine state pointer (SCR slots at +0x2380C)
extern float lbl_8054F060;                                              // 0.0f

extern "C" long fn_8007E2C0();                                          // VM pop (long)
extern "C" void fn_8007E434(long v);                                    // VM push (long)
extern "C" void fn_8007F298(float v);                                   // VM push (float)
extern "C" void fn_800403C4(void* heap, void* p);                       // heap free
extern "C" void fn_80031C30(unsigned long* a, unsigned long* b);        // swap two words
extern "C" void* fn_800F375C(void* self);                               // TOOhash ctor (zeroes +4..+0x18)
extern "C" long fn_80076DE4(void* universe, unsigned long base, unsigned long hi, unsigned short lo);
extern "C" void* fn_8007E2EC();                                         // VM pop (pointer)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                         // VM push (vector)
extern "C" void fn_800D19BC(long cur, long var, void* state);
extern "C" long fn_800F439C(signed char* p);
extern "C" OBJ* fn_80071138(void* self, unsigned long id);              // ViD reference resolve (universe, id)
extern char** lbl_8054DE1C;                                             // VM pointer stack table
extern long lbl_8054DE20;                                               // VM stack byte offset
extern long lbl_8054DE24;                                               // VM stack count
void* LOA_pt_KeySearchRealAddress(unsigned long key, unsigned long);    // loader key -> address

struct ViD { OBJ* RegRefGetObj(unsigned long id); };                    // universe member (this = universe)

// ---- TOOvector / TOOhash templates (same layout as the other units) -----------------------------------------------
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U maxSize;
    ~TOOvector();
    int SetMaxSize(U n);
};

// TOOhash<K, V, N>: 0x1C bytes. Element = {V value, K key}
template <class K, class V, int N>
struct TOOhash {
    struct Element {
        V value;                                    // +0x00
        K key;                                      // +0x04
    };
    K emptyKey;                                     // +0x00
    TOOvector<Element, unsigned long, 0> vec;       // +0x04
    unsigned long count;                            // +0x10
    unsigned long bits;                             // +0x14
    unsigned long mask;                             // +0x18
    ~TOOhash();
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    void Create(unsigned long bitCount, K key);
    template <class KK> unsigned long KeyToIndex(KK key) const;
    template <class KK, class VV> unsigned long bAddElement(KK key, VV value, unsigned long& idx);
    unsigned long bAddValue(K key, V value);
};

// ---- TOOhash<char*, Ul, 4>::bAddValue(key, value): insert or overwrite; 1 = new key ------------------------------
// NONMATCHING: 99% grow-loop register allocation (logic verified)
unsigned long TOOhash<char*, unsigned long, 4>::bAddValue(char* key, unsigned long value) {
    unsigned long idx;
    if (vec.count * 3 < count * 4) {
        TOOhash tmp;
        fn_800F375C(&tmp);
        tmp.Create(bits + 1, emptyKey);
        unsigned long cap = vec.count;
        for (unsigned long i = 0; i < cap; i++) {
            Element* e = &vec.data[i];
            if (e->key != emptyKey) {
                tmp.bAddElement(e->key, e->value, idx);
                tmp.count++;
            }
        }
        Element* td = tmp.vec.data;
        tmp.vec.data = vec.data;
        vec.data = td;
        fn_80031C30(&vec.count, &tmp.vec.count);
        fn_80031C30(&vec.maxSize, &tmp.vec.maxSize);
        fn_80031C30(&count, &tmp.count);
        fn_80031C30(&bits, &tmp.bits);
        fn_80031C30(&mask, &tmp.mask);
    }
    if (bAddElement(key, value, idx)) {
        count++;
        return 1;
    }
    return 0;
}

// ---- TOOhash<char*, Ul, 4>::bAddElement: probe for the key; 1 = inserted, 0 = overwritten ------------------------
template <class K, class V, int N>
template <class KK, class VV>
unsigned long TOOhash<K, V, N>::bAddElement(KK key, VV value, unsigned long& idx) {
    unsigned long i = KeyToIndex(key);
    Element* e = &vec.data[i];
    for (;;) {
        if (e->key == emptyKey) {
            e->key = key;
            e->value = value;
            idx = i;
            return 1;
        }
        if (e->key == key) {
            e->value = value;
            idx = i;
            return 0;
        }
        i = (i + 1) & mask;
        e = &vec.data[i];
    }
}

// ---- TOOhash<char*, Ul, 4> destructor (the vector member is destroyed after this body) -------------------------
template <class K, class V, int N>
TOOhash<K, V, N>::~TOOhash() {
}

// ---- data-set records (layout from SCR_800F2FC8.cpp) ----------------------------------------------------------------
struct SCR_DS_Var_ {                                                    // 0x2C bytes
    unsigned long type;                                                 // +0x00 tag: 0x150000 float, 0x140000 int, 0x210000 curve
    char pad4[4];
    unsigned long off;                                                  // +0x08 byte offset into the data block
    unsigned long count;                                                // +0x0C size in bytes
    char pad10[0x0C];
    char* name;                                                         // +0x1C
    char pad2[0x0C];
};

struct SCR_DS_VarList_ {                                                // +0 count, +0x20 data block, +0x24 records
    unsigned long count;
    char pad[0x1C];
    char* data;
    SCR_DS_Var_* vars;
};

struct SCR_tt_DataSet_ {
    SCR_tt_DataSet_* next;                                              // +0x00
    char pad4[4];
    SCR_DS_VarList_* vars;                                              // +0x08
};

long SCR_DataSetIdGet_C(SCR* ctx, char* name);
long SCR_DataSetFindVar(SCR_tt_DataSet_* ds, char* name);

// ---- SCR_DataSetFloatGet_C(ctx, ds, name, index, &ok): float variable value, 0.0 and ok = 1 when missing ----------
// NONMATCHING: 91% prologue register allocation (logic verified)
float SCR_DataSetFloatGet_C(SCR* ctx, long ds, char* name, long index, long& ok) {
    SCR_tt_DataSet_* cur = (SCR_tt_DataSet_*)ds;
    ok = 1;
    while (cur != 0) {
        if (cur->vars != 0) {
            long v = SCR_DataSetFindVar((SCR_tt_DataSet_*)cur, name);
            if ((unsigned long)(v + 0x10000) != 0xFFFF) {
                SCR_DS_VarList_* vl = cur->vars;
                unsigned long recOff = (unsigned long)v * 0x2C;
                SCR_DS_Var_* var = (SCR_DS_Var_*)((char*)vl->vars + recOff);
                unsigned long byteOff = (unsigned long)index * 4;
                if (byteOff > var->count - 4) return lbl_8054F060;
                if (*(unsigned long*)((char*)vl->vars + recOff) != 0x150000) return lbl_8054F060;
                ok = 0;
                return *(float*)(vl->data + var->off + byteOff);
            }
        }
        cur = (SCR_tt_DataSet_*)SCR_DataSetIdGet_C(ctx, (char*)cur->next);
    }
    return lbl_8054F060;
}

// VM native: float data-set read (pops ok-pointer, index, name, data set; pushes the float)
// NONMATCHING: 88% register allocation of the pops and prologue (logic verified)
extern "C" char* fn_800F3C70(char* pc) {
    SCR* cur;
    long* ok;
    long index;
    char* name;
    long ds;
    {
        unsigned long v = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C);
        if (v & 1) {
            if (v & 0x10000) {
                *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, (unsigned long)(*(char**)((char*)lbl_8054DD84 + 0xC) + 0x18), (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
            } else {
                *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, (unsigned long)(*(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2C), (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
            }
        }
        cur = *(SCR**)((char*)lbl_8054DDF0 + 0x2380C);
        *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    }
    ok = (long*)fn_8007E2EC();
    index = fn_8007E2C0();
    name = (char*)fn_8007E2C0();
    ds = fn_8007E2C0();
    fn_8007F298(SCR_DataSetFloatGet_C(cur, ds, name, index, *ok));
    return pc + 4;
}

// ---- SCR_DataSetIntGet_C(ctx, ds, name, index, &ok): integer variable value, 0 and ok = 1 when missing ----------
// NONMATCHING: 91% prologue register allocation (logic verified)
long SCR_DataSetIntGet_C(SCR* ctx, long ds, char* name, long index, long& ok) {
    SCR_tt_DataSet_* cur = (SCR_tt_DataSet_*)ds;
    ok = 1;
    while (cur != 0) {
        if (cur->vars != 0) {
            long v = SCR_DataSetFindVar((SCR_tt_DataSet_*)cur, name);
            if ((unsigned long)(v + 0x10000) != 0xFFFF) {
                SCR_DS_VarList_* vl = cur->vars;
                unsigned long recOff = (unsigned long)v * 0x2C;
                SCR_DS_Var_* var = (SCR_DS_Var_*)((char*)vl->vars + recOff);
                unsigned long byteOff = (unsigned long)index * 4;
                if (byteOff > var->count - 4) return 0;
                if (*(unsigned long*)((char*)vl->vars + recOff) != 0x140000) return 0;
                ok = 0;
                return *(long*)(vl->data + var->off + byteOff);
            }
        }
        cur = (SCR_tt_DataSet_*)SCR_DataSetIdGet_C(ctx, (char*)cur->next);
    }
    return 0;
}

// VM native: integer data-set read
// NONMATCHING: 88% register allocation of the pops and prologue (logic verified)
extern "C" char* fn_800F3E54(char* pc) {
    SCR* cur;
    long* ok;
    long index;
    char* name;
    long ds;
    {
        unsigned long v = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C);
        if (v & 1) {
            if (v & 0x10000) {
                *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, (unsigned long)(*(char**)((char*)lbl_8054DD84 + 0xC) + 0x18), (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
            } else {
                *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, (unsigned long)(*(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2C), (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
            }
        }
        cur = *(SCR**)((char*)lbl_8054DDF0 + 0x2380C);
        *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    }
    ok = (long*)fn_8007E2EC();
    index = fn_8007E2C0();
    name = (char*)fn_8007E2C0();
    ds = fn_8007E2C0();
    fn_8007E434(SCR_DataSetIntGet_C(cur, ds, name, index, *ok));
    return pc + 4;
}

// ---- SCR_DataSetCurveGet_C(ctx, ds, name, index, &ok): curve variable value (same walk, tag 0x210000) ---------------
// NONMATCHING: 91% prologue register allocation (logic verified)
long SCR_DataSetCurveGet_C(SCR* ctx, long ds, char* name, long index, long& ok) {
    SCR_tt_DataSet_* cur = (SCR_tt_DataSet_*)ds;
    ok = 1;
    while (cur != 0) {
        if (cur->vars != 0) {
            long v = SCR_DataSetFindVar((SCR_tt_DataSet_*)cur, name);
            if ((unsigned long)(v + 0x10000) != 0xFFFF) {
                SCR_DS_VarList_* vl = cur->vars;
                unsigned long recOff = (unsigned long)v * 0x2C;
                SCR_DS_Var_* var = (SCR_DS_Var_*)((char*)vl->vars + recOff);
                unsigned long byteOff = (unsigned long)index * 4;
                if (byteOff > var->count - 4) return 0;
                if (*(unsigned long*)((char*)vl->vars + recOff) != 0x210000) return 0;
                ok = 0;
                return *(long*)(vl->data + var->off + byteOff);
            }
        }
        cur = (SCR_tt_DataSet_*)SCR_DataSetIdGet_C(ctx, (char*)cur->next);
    }
    return 0;
}

// VM native: curve data-set read
// NONMATCHING: 88% register allocation of the pops and prologue (logic verified)
extern "C" char* fn_800F4038(char* pc) {
    SCR* cur;
    long* ok;
    long index;
    char* name;
    long ds;
    {
        unsigned long v = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C);
        if (v & 1) {
            if (v & 0x10000) {
                *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, (unsigned long)(*(char**)((char*)lbl_8054DD84 + 0xC) + 0x18), (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
            } else {
                *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, (unsigned long)(*(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2C), (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
            }
        }
        cur = *(SCR**)((char*)lbl_8054DDF0 + 0x2380C);
        *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    }
    ok = (long*)fn_8007E2EC();
    index = fn_8007E2C0();
    name = (char*)fn_8007E2C0();
    ds = fn_8007E2C0();
    fn_8007E434(SCR_DataSetCurveGet_C(cur, ds, name, index, *ok));
    return pc + 4;
}

// ---- fn_800F4138(ctx, ds, name, index, &ok, out): vector data-set read (3 floats, tag 0x160000) --------------------
// NONMATCHING: 95% register allocation of the zero-fill (logic verified)
extern "C" void fn_800F4138(SCR* ctx, long ds, char* name, long index, long* ok, MTH_tt_Vector3* out) {
    SCR_tt_DataSet_* cur = (SCR_tt_DataSet_*)ds;
    *ok = 1;
    while (cur != 0) {
        if (cur->vars != 0) {
            long v = SCR_DataSetFindVar((SCR_tt_DataSet_*)cur, name);
            if ((unsigned long)(v + 0x10000) != 0xFFFF) {
                SCR_DS_VarList_* vl = cur->vars;
                unsigned long recOff = (unsigned long)v * 0x2C;
                SCR_DS_Var_* var = (SCR_DS_Var_*)((char*)vl->vars + recOff);
                unsigned long byteOff = (unsigned long)index * 12;
                if (byteOff <= var->count - 12 && *(unsigned long*)((char*)vl->vars + recOff) == 0x160000) {
                    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(vl->data + var->off + byteOff));
                    *ok = 0;
                    return;
                }
                break;
            }
        }
        cur = (SCR_tt_DataSet_*)SCR_DataSetIdGet_C(ctx, (char*)cur->next);
    }
    float zero = lbl_8054F060;
    out->z = zero;
    out->y = zero;
    out->x = zero;
}

// VM native: vector data-set read (pushes the vector)
// NONMATCHING: 89% register allocation of the pops and prologue (logic verified)
extern "C" char* fn_800F4238(char* pc) {
    SCR* cur;
    {
        unsigned long v = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C);
        if (v & 1) {
            if (v & 0x10000) {
                *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, (unsigned long)(*(char**)((char*)lbl_8054DD84 + 0xC) + 0x18), (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
            } else {
                *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, (unsigned long)(*(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2C), (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
            }
        }
        cur = *(SCR**)((char*)lbl_8054DDF0 + 0x2380C);
        *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    }
    long* ok = (long*)fn_8007E2EC();
    long index = fn_8007E2C0();
    char* name = (char*)fn_8007E2C0();
    long ds = fn_8007E2C0();
    MTH_tt_Vector3 out;
    fn_800F4138(cur, ds, name, index, ok, &out);
    fn_8007F080(&out);
    return pc + 4;
}

// ---- VM stack of 0x40-byte entries: pop one, return its record ----------------------------------------------------
extern "C" void* fn_800F4374() {
    lbl_8054DE20 -= 0x40;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    return lbl_8054DE1C[n];
}

// VM native: pop a record pointer and push it back as a long
extern "C" char* fn_800F4340(char* pc) {
    fn_8007E434((long)fn_800F4374());
    return pc + 4;
}

// VM native: pop a record pointer, push whether its first byte is non-zero
extern "C" char* fn_800F43B0(char* pc) {
    fn_8007E434(fn_800F439C((signed char*)fn_800F4374()));
    return pc + 4;
}

// ---- bool test on a byte record (non-zero signed byte); defined after its caller on purpose: the target calls it out
// of line (bl), so it must not be inlined into fn_800F43B0 ----------------------------------------------------------
extern "C" long fn_800F439C(signed char* p) {
    return *p != 0;
}

// ---- object lookup by key (tail call into the loader) -------------------------------------------------------------

void* SCR_ObjByKeyTryGet_C(unsigned long key) {
    return LOA_pt_KeySearchRealAddress(key, 0);
}

// VM native: pop a key, push the object address
extern "C" char* fn_800F43F0(char* pc) {
    fn_8007E434((long)LOA_pt_KeySearchRealAddress(fn_8007E2C0(), 0));
    return pc + 4;
}

void* SCR_ObjByKeyGet_C(unsigned long key) {
    return LOA_pt_KeySearchRealAddress(key, 0);
}

// VM native: pop a key, push the object address
extern "C" char* fn_800F4434(char* pc) {
    fn_8007E434((long)LOA_pt_KeySearchRealAddress(fn_8007E2C0(), 0));
    return pc + 4;
}

// ---- reference resolve through the universe (tail calls) -----------------------------------------------------------
extern "C" OBJ* fn_80071138(void* self, unsigned long id);

OBJ* SCR_ObjRefResolve_C(unsigned long ref) {
    return fn_80071138(lbl_8054DD84, ref);
}

// VM native: pop a reference, push the resolved object
extern "C" char* fn_800F447C(char* pc) {
    fn_8007E434((long)fn_80071138(lbl_8054DD84, fn_8007E2C0()));
    return pc + 4;
}

// VM native: resolve the record popped from the 4-byte pointer stack, then apply it to the current context
// NONMATCHING: 88% prologue register allocation and reloads (logic verified)
extern "C" char* fn_800F44BC(char* pc) {
    lbl_8054DE20 -= 4;
    long n = lbl_8054DE24 - 1;
    lbl_8054DE24 = n;
    unsigned long var = *(unsigned long*)lbl_8054DE1C[n];
    if (var & 1) {
        if (var & 0x10000) {
            var = fn_80076DE4(lbl_8054DD84, (unsigned long)(*(char**)((char*)lbl_8054DD84 + 0xC) + 0x18), (var & 0xFFFF0000) >> 17, (unsigned short)((var & 0xFFFF) >> 1));
        } else {
            var = fn_80076DE4(lbl_8054DD84, (unsigned long)(*(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2C), (var & 0xFFFF0000) >> 17, (unsigned short)((var & 0xFFFF) >> 1));
        }
    }
    unsigned long ctx = *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C);
    if (ctx & 1) {
        if (ctx & 0x10000) {
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, (unsigned long)(*(char**)((char*)lbl_8054DD84 + 0xC) + 0x18), (ctx & 0xFFFF0000) >> 17, (unsigned short)((ctx & 0xFFFF) >> 1));
        } else {
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, (unsigned long)(*(char**)((char*)lbl_8054DDF0 + 0x23804) + 0x2C), (ctx & 0xFFFF0000) >> 17, (unsigned short)((ctx & 0xFFFF) >> 1));
        }
    }
    SCR* cur = *(SCR**)((char*)lbl_8054DDF0 + 0x2380C);
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    fn_800D19BC((long)cur, (long)var, (char*)lbl_8054DDF0 + 0x20000);
    return pc + 4;
}

// ---- Mdf reference resolve (tail call into ViD) -------------------------------------------------------------------
OBJ* SCR_MdfRefResolve_C(unsigned long ref) {
    return ((ViD*)lbl_8054DD84)->RegRefGetObj(ref);
}

// VM native: pop a reference, push the resolved object (ViD)
extern "C" char* fn_800F4634(char* pc) {
    fn_8007E434((long)((ViD*)lbl_8054DD84)->RegRefGetObj(fn_8007E2C0()));
    return pc + 4;
}
