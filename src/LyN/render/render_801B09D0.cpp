// Render AFX (animation FX) event tracks at 0x801B09D0-0x801B14A8: track list objects, the AFX manager
// (vtable lbl_8044EDA8), the per-track event records and the load/save of a track list file.
#include "LyN/lyn.h"

// 12-byte event record, array at Track+0 (index = ushort * 12)
struct EVE_tt_Rec { unsigned long f00; void* hlsl; unsigned short mode; unsigned char vp; unsigned char pad; };
// 0x60-byte track (element of the ListTracks array at +0x448)
struct EVE_tt_Track { float f00; unsigned long f04; char p08[0x48]; long f50; void* f54; void* f58; void* f5c; };
// track list: +0 path buffer (0x400), +0x400 name (0x40), +0x440/+0x444 header words, +0x448 Track array
struct EVE_tt_ListTracks {
    char path[0x400];
    char name[0x40];
    unsigned long f440;
    unsigned long f444;
    char* arr;        // +0x448
    unsigned long stride;   // +0x44c
    unsigned long f450;
    unsigned long count;    // +0x454
};
// AFX manager: state, track list, float, vtable (lbl_8044EDA8) at +0x10
struct AFX_Mgr { long f00; EVE_tt_ListTracks* f04; float f08; char p0c[4]; void* vptr; };
// node with a state pointer at +0x24 (property accessors below)
struct AFX_State { char p00; unsigned char b01; char p02[2]; void* f04; void* f08; void* f0c; char p10[0x28];
                   long f38; float f3c; float f40; void* f44; float f48; char p4c[0x30]; float f7c; float f80; };

typedef void (*AFX_VFn)(void*);

class K3D_HLSL_Instance { public: static K3D_HLSL_Instance* p_CreateFromBuffer(char** cur); };
class K3D {
  public:
    void AFX_SetMode(unsigned long mode, unsigned short v);
    void AFX_SetViewports(unsigned long mode, unsigned char v);
    void AFX_SetHLSL(unsigned long mode, K3D_HLSL_Instance* h);
};
class EVE { public: static char* AFXEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                                                    unsigned long* a, unsigned short* b); };

extern K3D* lbl_8054E178;           // the K3D renderer; AFX mode counter at +0x19E40, event counter at +0x19E44
extern char lbl_804A807C[0x480];    // heap of the render buffers
extern void* lbl_8044EDA8[8];       // AFX manager vtable (header words, then virtual slots)
extern AFX_Mgr* lbl_8054DFC8;       // singleton
extern long lbl_8054DD60;
extern long lbl_8054DD64;
extern float lbl_8054DBAC;
extern char* lbl_8054D1B0;
extern char lbl_804AB5D8[0x400];
extern char lbl_804BEB88[0x400];

extern "C" void* fn_80196688(void* tr, unsigned short idx);
extern "C" long fn_80282558(void* k);
extern "C" short fn_8002CC1C(char** cur, long n, long f);
extern "C" unsigned char fn_8002C964(char** cur, long n, long f);
extern "C" float fn_8002CE54(char** cur, long n, long f);
extern "C" char* fn_8018A2FC(EVE_tt_Track* tr, unsigned short idx, unsigned long* a, unsigned short* b);
extern "C" unsigned long fn_80026B40(unsigned long v);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80025028(void* h);
extern "C" void fn_80025044(void* h, long n);
extern "C" void fn_80025094(void* h, long elemSize, long cap, long dyn);
extern "C" void fn_80025120(void* h);
extern "C" char* fn_8003C164(char* d, const char* s, long n);
extern "C" long fn_8003C0FC(const char* s);
extern "C" char* fn_8003C0BC(char* s, long c);
extern "C" int fn_8003C590(char* d, const char* fmt, ...);
extern "C" void* fn_8003D1B4(const char* path);
extern "C" void* fn_8003D368(const char* path);
extern "C" void fn_8003D550(void* h, void* dst, unsigned long n);
extern "C" void fn_8003DCE0(void* h, const void* src, unsigned long n);
extern "C" void fn_8003D370(void* h);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void fn_801B14A8(AFX_Mgr* m);
extern "C" void fn_801B1564(AFX_Mgr* m);
extern "C" void fn_801B1584(AFX_Mgr* m);
extern "C" void fn_801B1704(AFX_Mgr* m);
extern "C" void fn_801B10D4(AFX_Mgr* m, const char* name);
extern "C" EVE_tt_ListTracks* fn_801B0E74(EVE_tt_ListTracks* lt, long flag);

// AFX event: record idx of the track tr gets its shader and mode; the global event counter advances
char* EVE::AFXEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx, unsigned long* a,
                              unsigned short* b) {
    EVE_tt_Rec* rec;
    a = (unsigned long*)fn_8018A2FC(tr, idx, a, b);      // `a` doubles as the read cursor (its address is taken)
    rec = (EVE_tt_Rec*)(*(char**)&tr->f00 + (unsigned long)(unsigned short)idx * 12);
    *(short*)&rec->mode = fn_8002CC1C((char**)&a, 2, 0);
    rec->vp = fn_8002C964((char**)&a, 2, 0);
    rec->hlsl = K3D_HLSL_Instance::p_CreateFromBuffer((char**)&a);
    *(long*)((char*)lbl_8054E178 + 0x19E44) += 1;
    return (char*)a;
}

extern "C" void fn_801B0A74() {}

// AFX event play: applies the record to the renderer
extern "C" void fn_801B0A78(void* unused, EVE_tt_Track* tr, unsigned short idx) {
    EVE_tt_Rec* rec = (EVE_tt_Rec*)fn_80196688(tr, idx);
    if (*(unsigned long*)((char*)lbl_8054E178 + 0x19E40) == 8) return;
    if (fn_80282558(lbl_8054E178) != 0) return;
    lbl_8054E178->AFX_SetMode(*(unsigned long*)((char*)lbl_8054E178 + 0x19E40), rec->mode);
    lbl_8054E178->AFX_SetViewports(*(unsigned long*)((char*)lbl_8054E178 + 0x19E40), rec->vp);
    lbl_8054E178->AFX_SetHLSL(*(unsigned long*)((char*)lbl_8054E178 + 0x19E40), (K3D_HLSL_Instance*)rec->hlsl);
    *(unsigned long*)((char*)lbl_8054E178 + 0x19E40) += 1;
}

extern "C" void fn_801B0B20() {}

// property setter of an AFX node (state at +0x24)
#define AFX_ST(o) (*(AFX_State**)((char*)(o) + 0x24))
extern "C" void fn_801B0B24(void* o, long id, unsigned long v) {
    switch (id) {
    case 1: AFX_ST(o)->b01 = (unsigned char)v; break;
    case 0x64: AFX_ST(o)->f04 = (void*)fn_80026B40(v); break;
    case 0x65: AFX_ST(o)->f08 = (void*)fn_80026B40(v); break;
    case 0x66: AFX_ST(o)->f0c = (void*)fn_80026B40(v); break;
    case 0x190: AFX_ST(o)->f38 = v; break;
    case 0x191: AFX_ST(o)->f44 = (void*)fn_80026B40(v); break;
    }
}

extern "C" long fn_801B0BE8(void* o, long id) {
    switch (id) {
    case 1: return AFX_ST(o)->b01;
    case 0x64: return fn_80026B40((unsigned long)AFX_ST(o)->f04);
    case 0x65: return fn_80026B40((unsigned long)AFX_ST(o)->f08);
    case 0x66: return fn_80026B40((unsigned long)AFX_ST(o)->f0c);
    case 0x190: return AFX_ST(o)->f38;
    case 0x191: return fn_80026B40((unsigned long)AFX_ST(o)->f44);
    }
    return 0;
}

// float setter of an AFX node
extern "C" void fn_801B0C6C(void* o, long id, float v) {
    switch (id) {
    case 0x1a4: AFX_ST(o)->f3c = v; break;
    case 0x1a5: AFX_ST(o)->f40 = v; break;
    case 0x1a6: AFX_ST(o)->f48 = v; break;
    case 0x2d0: AFX_ST(o)->f7c = v; break;
    case 0x2d1: AFX_ST(o)->f80 = v; break;
    }
}

extern "C" float fn_801B0CD4(void* o, long id) {
    switch (id) {
    case 0x1a4: return AFX_ST(o)->f3c;
    case 0x1a5: return AFX_ST(o)->f40;
    case 0x1a6: return AFX_ST(o)->f48;
    case 0x2d0: return AFX_ST(o)->f7c;
    case 0x2d1: return AFX_ST(o)->f80;
    }
    return 0.0f;
}

extern "C" void fn_801B0D44() {}

extern "C" long fn_801B0D48() { return 0; }

// track init
extern "C" void fn_801B0D50(EVE_tt_Track* t) {
    t->f00 = 0.0f;
    t->f04 = 0;
    t->f50 = 0;
    t->f54 = 0;
    t->f58 = 0;
    t->f5c = 0;
}

// track release: frees its three buffers
extern "C" void fn_801B0D74(EVE_tt_Track* t) {
    if (t->f54 != 0) { fn_800403C4(lbl_804A807C, t->f54); t->f54 = 0; }
    if (t->f58 != 0) { fn_800403C4(lbl_804A807C, t->f58); t->f58 = 0; }
    if (t->f5c != 0) { fn_800403C4(lbl_804A807C, t->f5c); t->f5c = 0; }
}

// track list init
extern "C" EVE_tt_ListTracks* fn_801B0DFC(EVE_tt_ListTracks* lt) {
    fn_80025028(&lt->arr);
    memset(lt, 0, 0x400);
    memset(lt->name, 0, 0x40);
    fn_8003C164(lt->name, "unnamed", 0x40);
    fn_80025094(&lt->arr, 0x60, 0xa, 0);
    return lt;
}

// track list release (flag > 0 also frees the object)
extern "C" EVE_tt_ListTracks* fn_801B0E74(EVE_tt_ListTracks* lt, long flag) {
    if (lt != 0) {
        unsigned long n = lt->count;
        for (unsigned long i = 0; i < n; i++) {
            fn_801B0D74((EVE_tt_Track*)(lt->arr + i * lt->stride));
        }
        fn_80025120(&lt->arr);
        fn_80025044(&lt->arr, -1);
        if ((short)flag > 0) fn_800403C4(lbl_804A807C, lt);
    }
    return lt;
}

// AFX manager release (virtual dtor). Real class view for the vcall: the vptr sits at +0x10 behind the
// non-virtual data words, so the slot (offset 0x14 = 8 + 4*3) is read straight from the object.
struct AFX_Lead_ { long f00; EVE_tt_ListTracks* f04; float f08; char p0c[4]; };   // data before the vptr (+0x10)
struct AFX_VMgr : AFX_Lead_ {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
};

extern "C" AFX_Mgr* fn_801B0F2C(AFX_Mgr* o, long flag) {
    if (o != 0) {
        o->vptr = lbl_8044EDA8;
        ((AFX_VMgr*)o)->s3();
        if ((short)flag > 0) fn_800403C4(lbl_804A807C, o);
    }
    return o;
}

// AFX manager singleton: returns the manager, creating it on first use (callers use the result as the object).
extern "C" AFX_Mgr* fn_801B0F08(AFX_Mgr* o);

extern "C" AFX_Mgr* fn_801B0F9C() {
    AFX_Mgr* o = lbl_8054DFC8;
    if (o != 0) return o;
    o = (AFX_Mgr*)fn_8001CBD8(lbl_804A807C, 0x14);
    if (o != 0) o = fn_801B0F08(o);
    lbl_8054DFC8 = o;
    return o;
}

// AFX manager init, defined after its caller: the target calls it out of line, so it must not be
// inlined here. Returns the object (the caller keeps it in r3).
// NONMATCHING: 97% register choice for the zero constant (logic verified)
extern "C" AFX_Mgr* fn_801B0F08(AFX_Mgr* o) {
    o->f00 = 0;
    o->vptr = lbl_8044EDA8;
    o->f04 = 0;
    o->f08 = 0.0f;
    return o;
}

extern "C" void fn_801B0FE8(AFX_Mgr* m) {
    if (lbl_8054DD60 != 0) return;
    if (lbl_8054DD64 == 0) return;
    fn_801B10D4(m, lbl_804AB5D8);
}

// virtual dispatch on the manager mode
extern "C" void fn_801B1010(AFX_Mgr* m) {
    switch (m->f00) {
    case 1: fn_801B14A8(m); break;
    case 2: fn_801B1564(m); break;
    }
}

// release the track list
extern "C" void fn_801B1034(AFX_Mgr* m) {
    if (m->f04 != 0) {
        fn_801B0E74(m->f04, 1);
        m->f04 = 0;
    }
}

extern "C" void fn_801B107C() {}

// per-frame update of the manager
extern "C" void fn_801B1080(AFX_Mgr* m) {
    if (m->f04 == 0) return;
    if (m->f00 == 0) return;
    if (0.0f == m->f08) m->f08 = lbl_8054DBAC;
    switch (m->f00) {
    case 1: fn_801B1584(m); break;
    case 2: fn_801B1704(m); break;
    }
}

// load a track list file "<dir>\<name>" into the manager
extern "C" void fn_801B10D4(AFX_Mgr* m, const char* name) {
    char path[0x400];
    void* h;
    unsigned long tmp1;
    unsigned long count;
    unsigned long i;
    fn_8003C590(path, "%s\\%s", lbl_804BEB88, name);
    h = fn_8003D1B4(path);
    if (h == 0) return;
    fn_801B14A8(m);
    fn_8003D550(h, &tmp1, 4);
    fn_8003D550(h, m->f04->name, 0x40);
    fn_8003D550(h, &m->f04->f440, 4);
    fn_8003D550(h, &m->f04->f444, 4);
    fn_8003D550(h, &count, 4);
    fn_80025094(&m->f04->arr, 0x60, count, 1);
    m->f04->count = count;
    for (i = 0; i < count; i++) {
        EVE_tt_Track* t = (EVE_tt_Track*)(m->f04->arr + i * m->f04->stride);
        fn_8003D550(h, &t->f00, 4);
        fn_8003D550(h, &t->f04, 4);
        fn_8003D550(h, &t->p08, 0x24);
        fn_8003D550(h, (char*)t + 0x2c, 0x18);
        fn_8003D550(h, (char*)t + 0x44, 0xc);
        fn_8003D550(h, &t->f50, 4);
        if (t->f50 > 0) {
            t->f54 = fn_8001CBD8(lbl_804A807C, 0x240);
            fn_8003D550(h, t->f54, 0x240);
            t->f58 = fn_8001CBD8(lbl_804A807C, 0x180);
            fn_8003D550(h, t->f58, 0x180);
            t->f5c = fn_8001CBD8(lbl_804A807C, 0xc0);
            fn_8003D550(h, t->f5c, 0xc0);
        }
    }
    fn_8003D370(h);
}

// save a track list file: name copied from the argument, spaces in the path replaced by '_'
// the second p == 0 test after the store reproduces the target back-edge (bne on the same flags)
extern "C" void fn_801B12B8(AFX_Mgr* m, const char* name) {
    char path[0x400];
    void* h;
    unsigned long one;
    unsigned long count;
    unsigned long i;
    EVE_tt_ListTracks* lt = m->f04;
    if (lt == 0) return;
    fn_8003C164(lt->name, name, 0x40);
    if (fn_8003C0FC(m->f04->path) == 0) {
        fn_8003C164(m->f04->path, m->f04->name, 0x400);
        char* p;
        for (;;) {
            p = fn_8003C0BC(m->f04->path, 0x20);
            if (p == 0) break;
            *p = '_';
            if (p == 0) break;
        }
    }
    fn_8003C590(path, "%s\\%s%s", lbl_804BEB88, m->f04->path, lbl_8054D1B0);
    h = fn_8003D368(path);
    if (h == 0) return;
    one = 1;
    fn_8003DCE0(h, &one, 4);
    fn_8003DCE0(h, m->f04->name, 0x40);
    fn_8003DCE0(h, &m->f04->f440, 4);
    fn_8003DCE0(h, &m->f04->f444, 4);
    count = m->f04->count;
    fn_8003DCE0(h, &count, 4);
    for (i = 0; i < count; i++) {
        EVE_tt_Track* t = (EVE_tt_Track*)(m->f04->arr + i * m->f04->stride);
        fn_8003DCE0(h, &t->f00, 4);
        fn_8003DCE0(h, &t->f04, 4);
        fn_8003DCE0(h, &t->p08, 0x24);
        fn_8003DCE0(h, (char*)t + 0x2c, 0x18);
        fn_8003DCE0(h, (char*)t + 0x44, 0xc);
        fn_8003DCE0(h, &t->f50, 4);
        if (t->f50 > 0) {
            fn_8003DCE0(h, t->f54, 0x240);
            fn_8003DCE0(h, t->f58, 0x180);
            fn_8003DCE0(h, t->f5c, 0xc0);
        }
    }
    fn_8003D370(h);
}
