// Script API: SCR wide-string natives (wcs append / format / copy / conversion) and the data-set variable lookup,
// 0x800F2FC8-0x800F3944.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                                        // K3D heap manager
extern void* lbl_8054DD84;                                              // universe
extern void* lbl_8054DDF0;                                              // engine state pointer (SCR slots at +0x2380C)

extern "C" long fn_8007E2C0();                                          // VM pop (long)
extern "C" long fn_8007E2EC();                                          // VM pop (pointer)
extern "C" float fn_8007F238();                                         // VM pop (float)
extern "C" void fn_8007E434(long v);                                    // VM push (long)
extern "C" long fn_8003C100(const unsigned short* s);                   // wcslen
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" unsigned long fn_80076DE4(void* universe, void* table, unsigned short type, unsigned long index);  // ViD::po_ModifierGetByType in R4
int STD_strcmp(const char* a, const char* b);
unsigned short* STD_strtowcs(const char* s);
char* STD_wcstostr(const unsigned short* s);
int STD_snwprintf(unsigned short* dst, unsigned long count, const unsigned short* fmt, ...);
void MEM_M_PushExt(unsigned long n);
void MEM_M_PopExt();
extern "C" void* fn_800F375C(void* self);

// ---- data-set layouts -------------------------------------------------------------------------------------------
// TOOvector {data, count (slots), maxSize}: 12 bytes
template <class T, class U, int N>
struct TOOvector {
    T* data;
    U count;
    U maxSize;
    ~TOOvector();
    int SetMaxSize(U n);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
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
    void Create(unsigned long bitCount, K key);
    template <class KK> unsigned long KeyToIndex(KK key) const;
    unsigned long bAddValue(K key, V value);
};

typedef TOOhash<char*, unsigned long, 4> SCR_tt_NameHash;     // variable name -> index

// one entry of a data-set table: 0x10 bytes, name at +4
struct SCR_DS_Entry_ {
    unsigned long a;
    char* name;
    unsigned long b;
    unsigned long c;
};

// table slot: +0 entry count, +4 entries
struct SCR_DS_Block_ {
    unsigned long count;
    SCR_DS_Entry_* entries;
};

// variable record: 0x2C bytes, name at +0x1C
struct SCR_DS_Var_ {
    char pad[0x1C];
    char* name;
    char pad2[0x0C];
};

// variable list: +0 count, +0x24 records
struct SCR_DS_VarList_ {
    unsigned long count;
    char pad[0x20];
    SCR_DS_Var_* vars;
};

struct SCR_tt_DataSet_ {
    SCR_tt_DataSet_* next;                              // +0x00
    char pad4[4];
    SCR_DS_VarList_* vars;                              // +0x08
    SCR_tt_NameHash* hash;                              // +0x0C
    char pad10[0x34];
    unsigned long tableCount;                           // +0x44
    SCR_DS_Block_** table;                              // +0x48
};

struct SCR {
    char pad[0x24];
    SCR_tt_DataSet_* ds;                                // +0x24
};

// ---- wide-string helpers -----------------------------------------------------------------------------------------
// append "%d" to a wide buffer of cap longs (capacity = cap * 2 wide chars), keeping it terminated
extern "C" void fn_800F2FC8(unsigned short* buf, long cap, long value) {
    long len = fn_8003C100(buf);
    cap *= 2;
    long room = cap - len;
    if (room >= 0) {
        STD_snwprintf(buf + len, (unsigned long)room, (const unsigned short*)L"%d", value);
        buf[cap - 1] = 0;
    }
}

// VM native: "%d" append (value, cap, buffer popped)
extern "C" char* fn_800F3034(char* pc) {
    long value = fn_8007E2C0();
    long cap = fn_8007E2C0();
    unsigned short* buf = (unsigned short*)fn_8007E2EC();
    fn_800F2FC8(buf, cap, value);
    return pc + 4;
}

// append "%f" to a wide buffer
extern "C" void fn_800F3080(unsigned short* buf, long cap, float v) {
    long len = fn_8003C100(buf);
    cap *= 2;
    long room = cap - len;
    if (room >= 0) {
        STD_snwprintf(buf + len, (unsigned long)room, (const unsigned short*)L"%f", v);
        buf[cap - 1] = 0;
    }
}

// VM native: "%f" append
extern "C" char* fn_800F30F4(char* pc) {
    float v = fn_8007F238();
    long cap = fn_8007E2C0();
    unsigned short* buf = (unsigned short*)fn_8007E2EC();
    fn_800F3080(buf, cap, v);
    return pc + 4;
}

// append a wide string ("%ls") to a wide buffer
void SCR_wcsappend_ws_C(long* buf, long cap, unsigned short* src) {
    unsigned short* w = (unsigned short*)buf;
    long len = fn_8003C100(w);
    cap *= 2;
    long room = cap - len;
    if (room >= 0) {
        STD_snwprintf(w + len, (unsigned long)room, (const unsigned short*)L"%ls", src);
        w[cap - 1] = 0;
    }
}

// VM native: wide string append
extern "C" char* fn_800F31B4(char* pc) {
    long src = fn_8007E2C0();
    long cap = fn_8007E2C0();
    long* buf = (long*)fn_8007E2EC();
    SCR_wcsappend_ws_C(buf, cap, (unsigned short*)src);
    return pc + 4;
}

// copy a wide string through a format of the source into a wide buffer of cap longs
extern "C" void fn_800F3200(unsigned short* buf, const unsigned short* src, long cap, long unused) {
    if (cap != 0) {
        long n = cap * 2;
        STD_snwprintf(buf, n - 1, src);
        buf[n - 1] = 0;
    }
}

// VM native: wide string copy
extern "C" char* fn_800F3254(char* pc) {
    long src;
    long b;
    long a;
    a = fn_8007E2C0();
    b = fn_8007E2C0();
    src = fn_8007E2EC();
    long buf = fn_8007E2EC();
    fn_800F3200((unsigned short*)buf, (const unsigned short*)src, b, a);
    return pc + 4;
}

// format a float-or-string source with a wide format into a wide buffer
extern "C" void fn_800F32AC(unsigned short* buf, const unsigned short* fmt, long cap, float v) {
    if (cap != 0) {
        long n = cap * 2;
        STD_snwprintf(buf, n - 1, fmt, v);
        buf[n - 1] = 0;
    }
}

// VM native: formatted wide copy with a float argument
extern "C" char* fn_800F3300(char* pc) {
    float value = fn_8007F238();
    long fmt;
    long cap;
    cap = fn_8007E2C0();
    fmt = fn_8007E2EC();
    long buf = fn_8007E2EC();
    fn_800F32AC((unsigned short*)buf, (const unsigned short*)fmt, cap, value);
    return pc + 4;
}

// VM conversions: wide-string pointer natives
void SCR_widechar2wstring_C(long* p) {
}

extern "C" char* fn_800F3364(char* pc) {
    long p = fn_8007E2EC();
    SCR_widechar2wstring_C((long*)p);
    fn_8007E434(p);
    return pc + 4;
}

unsigned short* SCR_string2wstring_C(char* s) {
    return STD_strtowcs(s);
}

extern "C" char* fn_800F339C(char* pc) {
    unsigned short* w = STD_strtowcs((const char*)fn_8007E2C0());
    fn_8007E434((long)w);
    return pc + 4;
}

char* SCR_wstring2string_C(unsigned short* s) {
    return STD_wcstostr(s);
}

extern "C" char* fn_800F33D8(char* pc) {
    char* s = STD_wcstostr((const unsigned short*)fn_8007E2C0());
    fn_8007E434((long)s);
    return pc + 4;
}

// ---- data-set lookups -------------------------------------------------------------------------------------------
// index of the named variable's data-set entry, searched through every data set of the context
long SCR_DataSetIdGet_C(SCR* ctx, char* name) {
    if (name == 0) return 0;
    SCR_tt_DataSet_* ds = ctx->ds;
    while (ds != 0) {
        for (unsigned long i = 0; i < ds->tableCount; i++) {
            if (ds->table[i] != 0) {
                for (unsigned long j = 0; j < ds->table[i]->count; j++) {
                    if (STD_strcmp(ds->table[i]->entries[j].name, name) == 0) return (long)&ds->table[i]->entries[j];
                }
            }
        }
        ds = ds->next;
    }
    return 0;
}

// VM native: pops the current data-set context slot, then looks the name up in it
extern "C" char* fn_800F34E8(char* pc) {
    char* s_ = (char*)lbl_8054DDF0 + 0x20000;
    unsigned long v = *(unsigned long*)(s_ + 0x380C);
    if (v & 1) {
        if (v & 0x10000) {
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, *(char**)((char*)lbl_8054DD84 + 0xC) + 0x18, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        } else {
            *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = fn_80076DE4(lbl_8054DD84, *(char**)(s_ + 0x3804) + 0x2C, (v & 0xFFFF0000) >> 17, (unsigned short)((v & 0xFFFF) >> 1));
        }
    }
    SCR* cur = *(SCR**)((char*)lbl_8054DDF0 + 0x2380C);
    *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380C) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810);
    long name = fn_8007E2C0();
    fn_8007E434(SCR_DataSetIdGet_C(cur, (char*)name));
    return pc + 4;
}

// index of a variable in a data set: hash lookup first, then the variable list (adds it to the hash)
// The probe loop re-reads vec.data every iteration and e->key after the loop (volatile reads: the original does not
// keep them in registers); locals are declared in the order hash, idx, e, hit, i to get the target's registers.
long SCR_DataSetFindVar(SCR_tt_DataSet_* ds, char* name) {
    SCR_tt_NameHash* hash;
    unsigned long idx;
    SCR_tt_NameHash::Element* e;
    SCR_tt_NameHash::Element* hit;
    unsigned long i;
    MEM_M_PushExt(1);
    if (ds->hash == 0) {
        SCR_tt_NameHash* h = (SCR_tt_NameHash*)fn_800400DC(lbl_804A807C, 0x1C, *(unsigned long*)((char*)fn_80007368(lbl_804A807C) + 0x24));
        if (h != 0) h = (SCR_tt_NameHash*)fn_800F375C(h);
        ds->hash = h;
        h->Create(5, 0);
    }
    MEM_M_PopExt();
    hash = ds->hash;
    if (hash != 0) {
        idx = hash->KeyToIndex(name);
        char* empty = hash->emptyKey;
        e = &hash->vec.data[idx];
        while (e->key != empty && e->key != name) {
            idx = (idx + 1) & hash->mask;
            e = &(*(SCR_tt_NameHash::Element* volatile*)&hash->vec.data)[idx];
        }
        if (*(char* volatile*)&e->key != empty) hit = e; else hit = 0;
        int found;
        if (hit != 0) {
            i = hit->value;
            found = 1;
        } else {
            found = 0;
        }
        if (found) return (long)i;
    }
    for (i = 0; i < ds->vars->count; i++) {
        if (STD_strcmp(ds->vars->vars[i].name, name) == 0) {
            MEM_M_PushExt(1);
            ds->hash->bAddValue(name, i);
            MEM_M_PopExt();
            return (long)i;
        }
    }
    MEM_M_PushExt(1);
    ds->hash->bAddValue(name, -1);
    MEM_M_PopExt();
    return -1;
}

// TOOhash<char*, Ul, 4> constructor: zeroes everything after the empty key
extern "C" void* fn_800F375C(void* self) {
    unsigned long* w = (unsigned long*)self;
    w[1] = 0;
    w[2] = 0;
    w[3] = 0;
    w[4] = 0;
    w[5] = 0;
    w[6] = 0;
    return self;
}

// ---- TOOvector / TOOhash templates ------------------------------------------------------------------------------
template <class T, class U, int N>
TOOvector<T, U, N>::~TOOvector() {
    SetMaxSize(0);
    data = 0;
}

template TOOvector<TOOhash<char*, unsigned long, 4>::Element, unsigned long, 0>::~TOOvector();

template <class T, class U, int N>
int TOOvector<T, U, N>::SetMaxSize(U n) {
    if (n != maxSize) {
        if (count > n) count = n;
        T* p = (T*)fn_800404E8(lbl_804A807C, data, n * sizeof(T));
        if (n != 0 && p == 0) return 0;
        data = p;
        maxSize = n;
    }
    return 1;
}

template <class K, class V, int N>
void TOOhash<K, V, N>::Create(unsigned long bitCount, K key) {
    unsigned long bits = 3;
    if (bitCount > 3) bits = bitCount;
    unsigned long size = 1UL << bits;
    this->bits = bits;
    mask = size - 1;
    emptyKey = key;
    if (size > vec.maxSize) vec.SetMaxSize(size);
    vec.count = size;
    for (unsigned long i = 0; i < size; i++) vec.data[i].key = emptyKey;
    count = 0;
}

// Thomas Wang's 32-bit integer hash of the key pointer, masked to the table size.
template <class K, class V, int N>
template <class KK>
unsigned long TOOhash<K, V, N>::KeyToIndex(KK key) const {
    unsigned long k = (unsigned long)key;
    k = ~k + (k << 15);
    k = k ^ (k >> 12);
    k = k + (k << 2);
    k = k ^ (k >> 4);
    k = k + (k << 3) + (k << 11);
    k = k ^ (k >> 16);
    return mask & k;
}
