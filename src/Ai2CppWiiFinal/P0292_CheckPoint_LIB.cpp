#include "ai2cpp/scr2cpp.h"

// Engine / script helpers used by CheckPoint_LIB.
void* SCR_go_GetUniverseInit();
long OBJ_KeyGet_C(OBJ* obj);
long OBJ_IsDuplicated_C(OBJ* obj);
long OBJ_ListGet_C(OBJ* obj);
void OBJ_ListSet_C(OBJ* obj, long v);
long MTH_IntModulo_C(long a, long b);
void DBG_TraceString_C(SCR* scr, long a, char* s);
void DBG_TraceInt_C(SCR* scr, long a, long v);
void DBG_TraceEOL_C(SCR* scr, long a);
void DBG_TraceColorSet_C(long c);
void Debug_Error(SCR* scr, object o, char* s);
void Global_ResetCheckstock(SCR* scr, object o, long* data);

// Build an object handle from a raw pointer (object's own default ctor is bypassed).
struct ObjFromPtr : object {
    ObjFromPtr(void* p) { m_handle = p; }
};

// Universe (global) memory access: one call per access, like the original.
#define UV(off) (*(long*)((char*)SCR_go_GetUniverseInit() + (off)))
#define UVU(off) (*(unsigned long*)((char*)SCR_go_GetUniverseInit() + (off)))

// Rodata blob of the debug strings (label lbl_1_rodata_88E8 and its neighbours).
static char lbl_1_rodata_88E8[0x240] = {
    0x54, 0x68, 0x65, 0x72, 0x65, 0x20, 0x69, 0x73, 0x20, 0x00, 0x00, 0x00, 0x20, 0x64, 0x75, 0x70,
    0x6C, 0x69, 0x63, 0x61, 0x74, 0x65, 0x73, 0x20, 0x69, 0x6E, 0x20, 0x4D, 0x69, 0x6E, 0x69, 0x20,
    0x50, 0x65, 0x72, 0x73, 0x69, 0x73, 0x74, 0x61, 0x6E, 0x74, 0x20, 0x63, 0x68, 0x65, 0x63, 0x6B,
    0x70, 0x6F, 0x69, 0x6E, 0x74, 0x73, 0x00, 0x00, 0x20, 0x64, 0x75, 0x70, 0x6C, 0x69, 0x63, 0x61,
    0x74, 0x65, 0x73, 0x20, 0x69, 0x6E, 0x20, 0x4D, 0x69, 0x6E, 0x69, 0x20, 0x63, 0x68, 0x65, 0x63,
    0x6B, 0x70, 0x6F, 0x69, 0x6E, 0x74, 0x73, 0x00, 0x54, 0x6F, 0x6F, 0x20, 0x6D, 0x61, 0x6E, 0x79,
    0x20, 0x4E, 0x6F, 0x6E, 0x50, 0x65, 0x72, 0x73, 0x69, 0x73, 0x74, 0x61, 0x6E, 0x74, 0x20, 0x6F,
    0x62, 0x6A, 0x65, 0x63, 0x74, 0x73, 0x20, 0x77, 0x65, 0x72, 0x65, 0x20, 0x73, 0x61, 0x76, 0x65,
    0x64, 0x20, 0x64, 0x75, 0x72, 0x69, 0x6E, 0x67, 0x20, 0x63, 0x68, 0x65, 0x63, 0x6B, 0x70, 0x6F,
    0x69, 0x6E, 0x74, 0x2E, 0x0A, 0x00, 0x00, 0x00, 0x54, 0x6F, 0x6F, 0x20, 0x6D, 0x61, 0x6E, 0x79,
    0x20, 0x50, 0x65, 0x72, 0x73, 0x69, 0x73, 0x74, 0x61, 0x6E, 0x74, 0x20, 0x6F, 0x62, 0x6A, 0x65,
    0x63, 0x74, 0x73, 0x20, 0x77, 0x65, 0x72, 0x65, 0x20, 0x73, 0x61, 0x76, 0x65, 0x64, 0x20, 0x64,
    0x75, 0x72, 0x69, 0x6E, 0x67, 0x20, 0x63, 0x68, 0x65, 0x63, 0x6B, 0x70, 0x6F, 0x69, 0x6E, 0x74,
    0x2E, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x54, 0x6F, 0x6F, 0x20, 0x6D, 0x61, 0x6E, 0x79,
    0x20, 0x50, 0x72, 0x6F, 0x66, 0x69, 0x6C, 0x65, 0x20, 0x6F, 0x62, 0x6A, 0x65, 0x63, 0x74, 0x73,
    0x20, 0x77, 0x65, 0x72, 0x65, 0x20, 0x73, 0x61, 0x76, 0x65, 0x64, 0x20, 0x64, 0x75, 0x72, 0x69,
    0x6E, 0x67, 0x20, 0x63, 0x68, 0x65, 0x63, 0x6B, 0x70, 0x6F, 0x69, 0x6E, 0x74, 0x2E, 0x0A, 0x00,
    0x54, 0x6F, 0x6F, 0x20, 0x6D, 0x61, 0x6E, 0x79, 0x20, 0x50, 0x72, 0x6F, 0x66, 0x69, 0x6C, 0x65,
    0x20, 0x42, 0x69, 0x67, 0x20, 0x6F, 0x62, 0x6A, 0x65, 0x63, 0x74, 0x73, 0x20, 0x77, 0x65, 0x72,
    0x65, 0x20, 0x73, 0x61, 0x76, 0x65, 0x64, 0x20, 0x64, 0x75, 0x72, 0x69, 0x6E, 0x67, 0x20, 0x63,
    0x68, 0x65, 0x63, 0x6B, 0x70, 0x6F, 0x69, 0x6E, 0x74, 0x2E, 0x0A, 0x00, 0x54, 0x6F, 0x6F, 0x20,
    0x6D, 0x61, 0x6E, 0x79, 0x20, 0x4D, 0x69, 0x6E, 0x69, 0x2D, 0x4E, 0x6F, 0x6E, 0x50, 0x65, 0x72,
    0x73, 0x69, 0x73, 0x74, 0x61, 0x6E, 0x74, 0x20, 0x6F, 0x62, 0x6A, 0x65, 0x63, 0x74, 0x73, 0x20,
    0x77, 0x65, 0x72, 0x65, 0x20, 0x73, 0x61, 0x76, 0x65, 0x64, 0x20, 0x64, 0x75, 0x72, 0x69, 0x6E,
    0x67, 0x20, 0x63, 0x68, 0x65, 0x63, 0x6B, 0x70, 0x6F, 0x69, 0x6E, 0x74, 0x2E, 0x0A, 0x00, 0x00,
    0x54, 0x6F, 0x6F, 0x20, 0x6D, 0x61, 0x6E, 0x79, 0x20, 0x4D, 0x69, 0x6E, 0x69, 0x2D, 0x50, 0x65,
    0x72, 0x73, 0x69, 0x73, 0x74, 0x61, 0x6E, 0x74, 0x20, 0x6F, 0x62, 0x6A, 0x65, 0x63, 0x74, 0x73,
    0x20, 0x77, 0x65, 0x72, 0x65, 0x20, 0x73, 0x61, 0x76, 0x65, 0x64, 0x20, 0x64, 0x75, 0x72, 0x69,
    0x6E, 0x67, 0x20, 0x63, 0x68, 0x65, 0x63, 0x6B, 0x70, 0x6F, 0x69, 0x6E, 0x74, 0x2E, 0x0A, 0x00,
    0x5B, 0x43, 0x68, 0x65, 0x63, 0x6B, 0x70, 0x6F, 0x69, 0x6E, 0x74, 0x5D, 0x20, 0x53, 0x6F, 0x6D,
    0x65, 0x20, 0x6F, 0x62, 0x6A, 0x65, 0x63, 0x74, 0x73, 0x20, 0x61, 0x72, 0x65, 0x20, 0x6C, 0x6F,
    0x61, 0x64, 0x69, 0x6E, 0x67, 0x20, 0x64, 0x61, 0x74, 0x61, 0x73, 0x20, 0x66, 0x72, 0x6F, 0x6D,
    0x20, 0x43, 0x68, 0x65, 0x63, 0x6B, 0x70, 0x6F, 0x69, 0x6E, 0x74, 0x73, 0x20, 0x7C, 0x00, 0x00,
    0x55, 0x6E, 0x6C, 0x6F, 0x61, 0x64, 0x69, 0x6E, 0x67, 0x20, 0x53, 0x65, 0x63, 0x75, 0x72, 0x65,
    0x20, 0x42, 0x75, 0x66, 0x66, 0x65, 0x72, 0x00, 0x4E, 0x6F, 0x72, 0x6D, 0x61, 0x6C, 0x20, 0x43,
    0x68, 0x65, 0x63, 0x6B, 0x70, 0x6F, 0x69, 0x6E, 0x74, 0x20, 0x74, 0x61, 0x62, 0x6C, 0x65, 0x00,
};

class CheckPoint_LIB : public virtual SCR2CPP_Root {
public:
    CheckPoint_LIB();
    virtual ~CheckPoint_LIB();
    virtual long Actor_GetValidKey(object o);
    virtual void Actor_CheckpointExchange(long* data, long mode);
    virtual long Actor_CheckpointPersistancy();
    virtual void Actor_UpdateDataFromLastCheckpoint(object o);
    void Chkp_TestDoublonPersistant();
    void Chkp_TestDoublon();
    void ChkpPosArray_SmoothSort_up(long& a, long& b);
    void ChkpPosArray_SmoothSort_down(long& a, long& b);
    void ChkpPosArray_SmoothSort_swap(unsigned long* keys, long* a, long* b, long i, long j);
    long ChkpPosArray_SmoothSort_compare(unsigned long* keys, long* a, long* b, long i, long j);
    void ChkpPosArray_SmoothSort_sift(long a, long b, long c, unsigned long* keys, long* x, long* y);
    void ChkpPosArray_SmoothSort_trinkle(long a, long b, long c, long d, unsigned long* keys, long* x, long* y);
    void ChkpPosArray_SmoothSort_semitrinkle(long a, long b, long c, long d, unsigned long* keys, long* x, long* y);
    void ChkpPosArray_SmoothSort_smoothSort(unsigned long* keys, long* x, long* y, long n);
    long ChkpPosArray_Find(unsigned long* keys, unsigned long key, long n);
    long ChkPt_LoadCheckPointInfosForObject(unsigned long key, long* data);
    void ChkPt_SaveCheckPointInfosForObject(unsigned long key, long* data);
    void ChkPt_LoadingVerbose(object o, long v);
    static void StaticInit();
    void Init(SCR* scr);
    long m_chkUnk8;
};

// Chkp_TestDoublonPersistant__14CheckPoint_LIBFv
void CheckPoint_LIB::Chkp_TestDoublonPersistant() {
    SCR2CPP_Context ctx(m_scr);
    long a;
    long n = 0;
    for (a = 0; a < UV(0xB908); a++) {
        long j = a + 1;
        for (; j < UV(0xB908); j++) {
            if (((unsigned long*)SCR_go_GetUniverseInit())[a + 0x2E44] == ((unsigned long*)SCR_go_GetUniverseInit())[j + 0x2E44]) {
                n++;
            }
        }
    }
    if (n != 0) {
        DBG_TraceString_C(m_scr, 5, "There is ");
        DBG_TraceInt_C(m_scr, 5, n);
        DBG_TraceString_C(m_scr, 5, " duplicates in Mini Persistant checkpoints");
        DBG_TraceEOL_C(m_scr, 5);
    }
}

// Chkp_TestDoublon__14CheckPoint_LIBFv
void CheckPoint_LIB::Chkp_TestDoublon() {
    SCR2CPP_Context ctx(m_scr);
    long a;
    long n = 0;
    for (a = 0; a < UV(0xA100); a++) {
        long j = a + 1;
        for (; j < UV(0xA100); j++) {
            if (((unsigned long*)SCR_go_GetUniverseInit())[a + 0x2842] == ((unsigned long*)SCR_go_GetUniverseInit())[j + 0x2842]) {
                n++;
            }
        }
    }
    if (n != 0) {
        DBG_TraceString_C(m_scr, 5, "There is ");
        DBG_TraceInt_C(m_scr, 5, n);
        DBG_TraceString_C(m_scr, 5, " duplicates in Mini checkpoints");
        DBG_TraceEOL_C(m_scr, 5);
    }
}

// ChkpPosArray_SmoothSort_up__14CheckPoint_LIBFRlRl
void CheckPoint_LIB::ChkpPosArray_SmoothSort_up(long& a, long& b) {
    SCR2CPP_Context ctx(m_scr);
    long bv = b;
    long av = a;
    b = av;
    a = av + bv + 1;
}

// ChkpPosArray_SmoothSort_down__14CheckPoint_LIBFRlRl
void CheckPoint_LIB::ChkpPosArray_SmoothSort_down(long& a, long& b) {
    SCR2CPP_Context ctx(m_scr);
    long av = a;
    long bv = b;
    a = bv;
    b = av - bv - 1;
}

// ChkpPosArray_SmoothSort_swap__14CheckPoint_LIBFPUlPlPlll
void CheckPoint_LIB::ChkpPosArray_SmoothSort_swap(unsigned long* keys, long* a, long* b, long i, long j) {
    SCR2CPP_Context ctx(m_scr);
    unsigned long k1 = keys[i];
    unsigned long k2 = keys[j];
    keys[i] = k2;
    keys[j] = k1;
    long t1 = a[i];
    long t2 = a[j];
    a[i] = t2;
    a[j] = t1;
    long u1 = b[i];
    long u2 = b[j];
    b[i] = u2;
    b[j] = u1;
}

// ChkpPosArray_SmoothSort_compare__14CheckPoint_LIBFPUlPlPlll
long CheckPoint_LIB::ChkpPosArray_SmoothSort_compare(unsigned long* keys, long* a, long* b, long i, long j) {
    SCR2CPP_Context ctx(m_scr);
    long ki = (long)keys[i];
    long kj = (long)keys[j];
    if (ki >= 0) {
        if (kj >= 0) return ki - kj;
        return -1;
    }
    if (kj >= 0) return 1;
    return ki - kj;
}

// ChkpPosArray_SmoothSort_sift__14CheckPoint_LIBFlllPUlPlPl
void CheckPoint_LIB::ChkpPosArray_SmoothSort_sift(long a, long b, long c, unsigned long* keys, long* x, long* y) {
    SCR2CPP_Context ctx(m_scr);
    long t;
    while (b >= 3) {
        t = c + (a - b);
        if (ChkpPosArray_SmoothSort_compare(keys, x, y, t, a - 1) < 0) {
            t = a - 1;
            ChkpPosArray_SmoothSort_down(b, c);
        }
        if (ChkpPosArray_SmoothSort_compare(keys, x, y, a, t) >= 0) {
            b = 1;
        } else {
            ChkpPosArray_SmoothSort_swap(keys, x, y, a, t);
            a = t;
            ChkpPosArray_SmoothSort_down(b, c);
        }
    }
}

// ChkpPosArray_SmoothSort_trinkle__14CheckPoint_LIBFllllPUlPlPl
void CheckPoint_LIB::ChkpPosArray_SmoothSort_trinkle(long a, long b, long c, long d, unsigned long* keys, long* x, long* y) {
    SCR2CPP_Context ctx(m_scr);
    long p = b;
    while (p > 0) {
        while (MTH_IntModulo_C(p, 2) == 0) {
            p = p / 2;
            ChkpPosArray_SmoothSort_up(c, d);
        }
        long e;
        e = a - c;
        if (p == 1 || ChkpPosArray_SmoothSort_compare(keys, x, y, e, a) <= 0) {
            p = 0;
        } else {
        p = p - 1;
        if (c == 1) {
            ChkpPosArray_SmoothSort_swap(keys, x, y, a, e);
            a = e;
        } else if (c >= 3) {
            long f = d + (a - c);
            if (ChkpPosArray_SmoothSort_compare(keys, x, y, f, a - 1) < 0) {
                f = a - 1;
                ChkpPosArray_SmoothSort_down(c, d);
                p = p * 2;
            }
            if (ChkpPosArray_SmoothSort_compare(keys, x, y, e, f) >= 0) {
                ChkpPosArray_SmoothSort_swap(keys, x, y, a, e);
                a = e;
            } else {
                ChkpPosArray_SmoothSort_swap(keys, x, y, a, f);
                a = f;
                ChkpPosArray_SmoothSort_down(c, d);
                p = 0;
            }
        }
        }
    }
    ChkpPosArray_SmoothSort_sift(a, c, d, keys, x, y);
}

// ChkpPosArray_SmoothSort_semitrinkle__14CheckPoint_LIBFllllPUlPlPl
void CheckPoint_LIB::ChkpPosArray_SmoothSort_semitrinkle(long a, long b, long c, long d, unsigned long* keys, long* x, long* y) {
    SCR2CPP_Context ctx(m_scr);
    long e = a - d;
    if (ChkpPosArray_SmoothSort_compare(keys, x, y, e, a) > 0) {
        ChkpPosArray_SmoothSort_swap(keys, x, y, a, e);
        ChkpPosArray_SmoothSort_trinkle(e, b, c, d, keys, x, y);
    }
}

// ChkpPosArray_SmoothSort_smoothSort__14CheckPoint_LIBFPUlPlPll
void CheckPoint_LIB::ChkpPosArray_SmoothSort_smoothSort(unsigned long* keys, long* x, long* y, long n) {
    SCR2CPP_Context ctx(m_scr);
    if (n <= 1) return;
    {
        long i = 1;
        long head = 0;
        long pshift = 1;
        long p1 = 1;
        long p0 = 1;
        while (i != n) {
            if (MTH_IntModulo_C(pshift, 8) == 3) {
                ChkpPosArray_SmoothSort_sift(head, p1, p0, keys, x, y);
                pshift = (pshift + 1) / 4;
                ChkpPosArray_SmoothSort_up(p1, p0);
                ChkpPosArray_SmoothSort_up(p1, p0);
            } else if (MTH_IntModulo_C(pshift, 4) == 1) {
                if (i + p0 < n) {
                    ChkpPosArray_SmoothSort_sift(head, p1, p0, keys, x, y);
                } else {
                    ChkpPosArray_SmoothSort_trinkle(head, pshift, p1, p0, keys, x, y);
                }
                ChkpPosArray_SmoothSort_down(p1, p0);
                pshift = pshift << 1;
                while (p1 != 1) {
                    ChkpPosArray_SmoothSort_down(p1, p0);
                    pshift = pshift << 1;
                }
                pshift = pshift + 1;
            }
            i++;
            head++;
        }
        ChkpPosArray_SmoothSort_trinkle(head, pshift, p1, p0, keys, x, y);
        while (i != 1) {
            i--;
            if (p1 == 1) {
                head--;
                pshift--;
                while (MTH_IntModulo_C(pshift, 2) == 0) {
                    pshift = pshift / 2;
                    ChkpPosArray_SmoothSort_up(p1, p0);
                }
            } else if (p1 >= 3) {
                long t = pshift - 1;
                head = head + (p0 - p1);
                if (t != 0) {
                    ChkpPosArray_SmoothSort_semitrinkle(head, t, p1, p0, keys, x, y);
                }
                ChkpPosArray_SmoothSort_down(p1, p0);
                pshift = 2 * (pshift - 1) + 1;
                head = head + p0;
                ChkpPosArray_SmoothSort_semitrinkle(head, pshift, p1, p0, keys, x, y);
                ChkpPosArray_SmoothSort_down(p1, p0);
                pshift = 2 * pshift + 1;
            }
        }
    }
}

// ChkpPosArray_Find__14CheckPoint_LIBFPUlUll
long CheckPoint_LIB::ChkpPosArray_Find(unsigned long* keys, unsigned long key, long n) {
    SCR2CPP_Context ctx(m_scr);
    long lo = 0;
    long hi = n;
    long sk = (long)key;
    while (lo < hi) {
        long mid = lo + ((hi - lo) / 2);
        long c;
        long v = (long)keys[mid];
        if (v >= 0) {
            if (sk >= 0) c = v - sk;
            else c = -1;
        } else {
            if (sk >= 0) c = 1;
            else c = v - sk;
        }
        if (c < 0) lo = mid + 1;
        else hi = mid;
    }
    if (lo < n && keys[lo] == key) return lo;
    return -1;
}

// Actor_GetValidKey__14CheckPoint_LIBF6object
long CheckPoint_LIB::Actor_GetValidKey(object o) {
    SCR2CPP_Context ctx(m_scr);
    long key = OBJ_KeyGet_C((OBJ*)o.m_handle);
    return key;
}

// Actor_CheckpointExchange__14CheckPoint_LIBFPll
void CheckPoint_LIB::Actor_CheckpointExchange(long* data, long mode) {
    SCR2CPP_Context ctx(m_scr);
}

// Actor_CheckpointPersistancy__14CheckPoint_LIBFv
long CheckPoint_LIB::Actor_CheckpointPersistancy() {
    SCR2CPP_Context ctx(m_scr);
    return 1;
}

// ChkPt_LoadCheckPointInfosForObject__14CheckPoint_LIBFUlPl
long CheckPoint_LIB::ChkPt_LoadCheckPointInfosForObject(unsigned long key, long* data) {
    SCR2CPP_Context ctx(m_scr);
    switch (Actor_CheckpointPersistancy()) {
    case 1: {
        long i = 0;
        while (i < UV(0x9C78)) {
            if (key == ((unsigned long*)SCR_go_GetUniverseInit())[i + 0x271F]) {
                i = i << 1;
                data[0] = ((long*)SCR_go_GetUniverseInit())[i + 0x275F];
                data[1] = ((long*)SCR_go_GetUniverseInit())[i + 0x2760];
                return 1;
            }
            i++;
        }
        break;
    }
    case 2: {
        long i = 0;
        while (i < UV(0x9F7C)) {
            if (key == ((unsigned long*)SCR_go_GetUniverseInit())[i + 0x27E0]) {
                i = i << 1;
                data[0] = ((long*)SCR_go_GetUniverseInit())[i + 0x2800];
                data[1] = ((long*)SCR_go_GetUniverseInit())[i + 0x2801];
                return 1;
            }
            i++;
        }
        break;
    }
    case 5: {
        long i = 0;
        while (i < UV(0xE8C0)) {
            if (key == ((unsigned long*)SCR_go_GetUniverseInit())[i + 0x3A31]) {
                i = i << 1;
                data[0] = ((long*)SCR_go_GetUniverseInit())[i + 0x3A41];
                data[1] = ((long*)SCR_go_GetUniverseInit())[i + 0x3A42];
                return 1;
            }
            i++;
        }
        break;
    }
    case 6: {
        long i = 0;
        while (i < UV(0xE984)) {
            if (key == ((unsigned long*)SCR_go_GetUniverseInit())[i + 0x3A62]) {
                i = i * 6;
                data[0] = ((long*)SCR_go_GetUniverseInit())[i + 0x3A6A];
                data[1] = ((long*)SCR_go_GetUniverseInit())[i + 0x3A6B];
                data[2] = ((long*)SCR_go_GetUniverseInit())[i + 0x3A6C];
                data[3] = ((long*)SCR_go_GetUniverseInit())[i + 0x3A6D];
                data[4] = ((long*)SCR_go_GetUniverseInit())[i + 0x3A6E];
                data[5] = ((long*)SCR_go_GetUniverseInit())[i + 0x3A6F];
                return 1;
            }
            i++;
        }
        break;
    }
    case 3: {
        if (UV(0xA104) != UV(0xA100)) {
            ChkpPosArray_SmoothSort_smoothSort((unsigned long*)((char*)SCR_go_GetUniverseInit() + 0xA108),
                (long*)((char*)SCR_go_GetUniverseInit() + 0xA908),
                (long*)((char*)SCR_go_GetUniverseInit() + 0xB108), UV(0xA100));
            UV(0xA104) = UV(0xA100);
        }
        long idx = ChkpPosArray_Find((unsigned long*)((char*)SCR_go_GetUniverseInit() + 0xA108), key, UV(0xA104));
        if (idx < 0) break;
        data[0] = ((long*)SCR_go_GetUniverseInit())[idx + 0x2A42];
        data[1] = ((long*)SCR_go_GetUniverseInit())[idx + 0x2C42];
        return 1;
    }
    case 4: {
        if (UV(0xB90C) != UV(0xB908)) {
            ChkpPosArray_SmoothSort_smoothSort((unsigned long*)((char*)SCR_go_GetUniverseInit() + 0xB910),
                (long*)((char*)SCR_go_GetUniverseInit() + 0xC4F0),
                (long*)((char*)SCR_go_GetUniverseInit() + 0xD0D0), UV(0xB908));
            UV(0xB90C) = UV(0xB908);
        }
        long idx = ChkpPosArray_Find((unsigned long*)((char*)SCR_go_GetUniverseInit() + 0xB910), key, UV(0xB90C));
        if (idx < 0) break;
        data[0] = ((long*)SCR_go_GetUniverseInit())[idx + 0x313C];
        data[1] = ((long*)SCR_go_GetUniverseInit())[idx + 0x3434];
        return 1;
    }
    }
    return 0;
}

// ChkPt_SaveCheckPointInfosForObject__14CheckPoint_LIBFUlPl
void CheckPoint_LIB::ChkPt_SaveCheckPointInfosForObject(unsigned long key, long* data) {
    char* s = lbl_1_rodata_88E8;
    SCR2CPP_Context ctx(m_scr);
    switch (Actor_CheckpointPersistancy()) {
    case 1: {
        long i = 0;
        while (i < UV(0x9C78)) {
            if (key == ((unsigned long*)SCR_go_GetUniverseInit())[i + 0x271F]) {
                ((long*)SCR_go_GetUniverseInit())[i * 2 + 0x275F] = data[0];
                ((long*)SCR_go_GetUniverseInit())[i * 2 + 0x2760] = data[1];
                return;
            }
            i++;
        }
        if (UV(0x9C78) >= 0x40) {
            Debug_Error(m_scr, ObjFromPtr(m_obj), s + 0x58);
        } else {
            ((long*)SCR_go_GetUniverseInit())[UV(0x9C78) + 0x271F] = key;
            ((long*)SCR_go_GetUniverseInit())[UV(0x9C78) * 2 + 0x275F] = data[0];
            ((long*)SCR_go_GetUniverseInit())[UV(0x9C78) * 2 + 0x2760] = data[1];
            UV(0x9C78)++;
        }
        break;
    }
    case 2: {
        long i = 0;
        while (i < UV(0x9F7C)) {
            if (key == ((unsigned long*)SCR_go_GetUniverseInit())[i + 0x27E0]) {
                ((long*)SCR_go_GetUniverseInit())[i * 2 + 0x2800] = data[0];
                ((long*)SCR_go_GetUniverseInit())[i * 2 + 0x2801] = data[1];
                return;
            }
            i++;
        }
        if (UV(0x9F7C) >= 0x20) {
            Debug_Error(m_scr, ObjFromPtr(m_obj), s + 0x98);
        } else {
            ((long*)SCR_go_GetUniverseInit())[UV(0x9F7C) + 0x27E0] = key;
            ((long*)SCR_go_GetUniverseInit())[UV(0x9F7C) * 2 + 0x2800] = data[0];
            ((long*)SCR_go_GetUniverseInit())[UV(0x9F7C) * 2 + 0x2801] = data[1];
            UV(0x9F7C)++;
        }
        break;
    }
    case 5: {
        long i = 0;
        while (i < UV(0xE8C0)) {
            if (key == ((unsigned long*)SCR_go_GetUniverseInit())[i + 0x3A31]) {
                ((long*)SCR_go_GetUniverseInit())[i * 2 + 0x3A41] = data[0];
                ((long*)SCR_go_GetUniverseInit())[i * 2 + 0x3A42] = data[1];
                return;
            }
            i++;
        }
        if (UV(0xE8C0) >= 0x10) {
            Debug_Error(m_scr, ObjFromPtr(m_obj), s + 0xD8);
        } else {
            ((long*)SCR_go_GetUniverseInit())[UV(0xE8C0) + 0x3A31] = key;
            ((long*)SCR_go_GetUniverseInit())[UV(0xE8C0) * 2 + 0x3A41] = data[0];
            ((long*)SCR_go_GetUniverseInit())[UV(0xE8C0) * 2 + 0x3A42] = data[1];
            UV(0xE8C0)++;
        }
        break;
    }
    case 6: {
        long i = 0;
        while (i < UV(0xE984)) {
            if (key == ((unsigned long*)SCR_go_GetUniverseInit())[i + 0x3A62]) {
                ((long*)SCR_go_GetUniverseInit())[i * 6 + 0x3A6A] = data[0];
                ((long*)SCR_go_GetUniverseInit())[i * 6 + 0x3A6B] = data[1];
                ((long*)SCR_go_GetUniverseInit())[i * 6 + 0x3A6C] = data[2];
                ((long*)SCR_go_GetUniverseInit())[i * 6 + 0x3A6D] = data[3];
                ((long*)SCR_go_GetUniverseInit())[i * 6 + 0x3A6E] = data[4];
                ((long*)SCR_go_GetUniverseInit())[i * 6 + 0x3A6F] = data[5];
                return;
            }
            i++;
        }
        if (UV(0xE984) >= 0x8) {
            Debug_Error(m_scr, ObjFromPtr(m_obj), s + 0x110);
        } else {
            ((long*)SCR_go_GetUniverseInit())[UV(0xE984) + 0x3A62] = key;
            ((long*)SCR_go_GetUniverseInit())[UV(0xE984) * 6 + 0x3A6A] = data[0];
            ((long*)SCR_go_GetUniverseInit())[UV(0xE984) * 6 + 0x3A6B] = data[1];
            ((long*)SCR_go_GetUniverseInit())[UV(0xE984) * 6 + 0x3A6C] = data[2];
            ((long*)SCR_go_GetUniverseInit())[UV(0xE984) * 6 + 0x3A6D] = data[3];
            ((long*)SCR_go_GetUniverseInit())[UV(0xE984) * 6 + 0x3A6E] = data[4];
            ((long*)SCR_go_GetUniverseInit())[UV(0xE984) * 6 + 0x3A6F] = data[5];
            UV(0xE984)++;
        }
        break;
    }
    case 3: {
        long idx = ChkpPosArray_Find((unsigned long*)((char*)SCR_go_GetUniverseInit() + 0xA108), key, UV(0xA104));
        if (idx >= 0) {
            ((long*)SCR_go_GetUniverseInit())[idx + 0x2A42] = data[0];
            ((long*)SCR_go_GetUniverseInit())[idx + 0x2C42] = data[1];
            return;
        }
        if (UV(0xA100) >= 0x200) {
            Debug_Error(m_scr, ObjFromPtr(m_obj), s + 0x14C);
        } else {
            ((long*)SCR_go_GetUniverseInit())[UV(0xA100) + 0x2842] = key;
            ((long*)SCR_go_GetUniverseInit())[UV(0xA100) + 0x2A42] = data[0];
            ((long*)SCR_go_GetUniverseInit())[UV(0xA100) + 0x2C42] = data[1];
            UV(0xA100)++;
        }
        break;
    }
    case 4: {
        long idx = ChkpPosArray_Find((unsigned long*)((char*)SCR_go_GetUniverseInit() + 0xB910), key, UV(0xB90C));
        if (idx >= 0) {
            ((long*)SCR_go_GetUniverseInit())[idx + 0x313C] = data[0];
            ((long*)SCR_go_GetUniverseInit())[idx + 0x3434] = data[1];
            return;
        }
        if (UV(0xB908) >= 0x2F8) {
            Debug_Error(m_scr, ObjFromPtr(m_obj), s + 0x190);
        } else {
            ((long*)SCR_go_GetUniverseInit())[UV(0xB908) + 0x2E44] = key;
            ((long*)SCR_go_GetUniverseInit())[UV(0xB908) + 0x313C] = data[0];
            ((long*)SCR_go_GetUniverseInit())[UV(0xB908) + 0x3434] = data[1];
            UV(0xB908)++;
        }
        break;
    }
    }
}

// ChkPt_LoadingVerbose__14CheckPoint_LIBF6objectl
void CheckPoint_LIB::ChkPt_LoadingVerbose(object o, long v) {
    char* s = lbl_1_rodata_88E8;
    SCR2CPP_Context ctx(m_scr);
    if (UV(0x13918) == 0) {
        DBG_TraceColorSet_C(0xAA8888);
        DBG_TraceString_C(m_scr, 5, s + 0x1D0);
        switch (v) {
        case 1:
            DBG_TraceColorSet_C(0xDDDD88);
            DBG_TraceString_C(m_scr, 5, s + 0x210);
            break;
        case 0:
            DBG_TraceColorSet_C(0x88DD88);
            DBG_TraceString_C(m_scr, 5, s + 0x228);
            break;
        }
        DBG_TraceColorSet_C(0);
        DBG_TraceEOL_C(m_scr, 5);
        UV(0x13918) = 1;
    }
}

// Actor_UpdateDataFromLastCheckpoint__14CheckPoint_LIBF6object
void CheckPoint_LIB::Actor_UpdateDataFromLastCheckpoint(object o) {
    OBJ*ob;
    SCR2CPP_Context ctx(m_scr);
    long data[6];
    Global_ResetCheckstock(m_scr, ObjFromPtr(m_obj), data);
    long key = Actor_GetValidKey(o);
    long p = Actor_CheckpointPersistancy();
    if ((unsigned long)(p - 1) <= 5) {
        if (!OBJ_IsDuplicated_C(m_obj)) {
            ob = m_obj;
            OBJ_ListSet_C(ob, OBJ_ListGet_C(ob) | 0x2000);
        }
        if (ChkPt_LoadCheckPointInfosForObject(key, data)) {
            Actor_CheckpointExchange(data, 1);
            return;
        }
    }
}

// __ct__14CheckPoint_LIBFv
CheckPoint_LIB::CheckPoint_LIB() {}

// __dt__14CheckPoint_LIBFv
CheckPoint_LIB::~CheckPoint_LIB() {}

// StaticInit__14CheckPoint_LIBFv
void CheckPoint_LIB::StaticInit() {}

// Init__14CheckPoint_LIBFP3SCR
void CheckPoint_LIB::Init(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
}
