// SNF (sound/zone binding, "SNF" = sound navigation field) and its helpers, main.dol 0x80176688-0x80177A84.
// Object layout (this = SNF*): two 0x90-byte slots at +0x00 and +0x90 (slot+0x34 range table for po_Play,
// slot+0x38 progression float, slot+0x3C/+0x40 SLib instances, slot+0x4C u16 state, slot+0x4E u16 id,
// slot+0x58 u32 index buffer); +0x24 SNF_Data* (two 0x14-byte records at +0x00/+0x14, K3D_geometric* at +0x30);
// +0x168 position, +0x184 reference vector; +0x1B8 current set, +0x1BC/+0x1C4/+0x1CC/+0x1D4 per-set arrays.
#include "LyN/lyn.h"

// CodeWarrior va_list (MSL stdarg.h layout) filled by the __builtin_va_info intrinsic.
struct STD_va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char* input_arg_area;
    char* reg_save_area;
};
typedef STD_va_list_struct STD_va_list[1];

struct MTH_tt_TrMatrix { char m[0x80]; MTH_tt_Vector3 t; char pad[4]; };   // translation at +0x80
struct ZON_tt_Area;
struct ViD_tt_RayCast { MTH_tt_Vector3 hit; char pad0c[0x30 - 0x0c]; unsigned long a30; unsigned long a34; char pad38[0x5c - 0x38]; };
struct K3D_geometric { unsigned short GMatID(unsigned long, unsigned long, unsigned long); };
class SLib_instance { public: char p0[8]; unsigned long flags8; char p0c[0x44 - 0x0c]; long f44; char p48[0x78 - 0x48]; long f78; };
class SLib_Mgr {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual SLib_instance* v3(SLib_instance* inst, unsigned long flags, void (*cb)(const SLib_instance*, unsigned long), void* a, void* b);
    virtual void v4();
    virtual void v5(SLib_instance* inst, long one);
};
struct SLib { static int iGetiVolFromfVol(float f); };

struct MTH_tt_Curve;
template <class T> void SLib_Clamp(T& v, T lo, T hi);

// Zone bind: type at +8 (0 = plain, 4 = forced minimum of 2), n10 = number of segments, pts14 = 2*n points,
// f50 and pos54 are the reference point used by the sort and by UpdateZoneId.
struct ZON_ASlot_SNDFxBind {
    char p0[8];
    unsigned long type8;          // 0x08
    char pc[4];
    unsigned long n10;            // 0x10
    MTH_tt_Vector3* pts14;        // 0x14
    char p18[0x50 - 0x18];
    float f50;
    MTH_tt_Vector3 pos54;
};

struct SNF_Rec_ { char p0[8]; unsigned long count; unsigned char* data; char p1[4]; };      // 0x14
struct SNF_Data_ { SNF_Rec_ rec[2]; char p28[8]; K3D_geometric* geo; };                      // geo at 0x30
struct SNF_Range_ { unsigned long n; SLib_instance** tab; };
struct SNF_Slot_ {
    char p0[0x34];
    SNF_Range_* range;            // 0x34
    float f38;                    // 0x38
    SLib_instance* inst[2];       // 0x3C, 0x40
    char p44[0x4c - 0x44];
    unsigned short st4c;          // 0x4C
    unsigned short id4e;          // 0x4E
    char p50[8];
    unsigned long* idx;           // 0x58
    char p5c[0x90 - 0x5c];
};

#define SNF_SLOT(self, k) ((SNF_Slot_*)((char*)(self) + 0x90 * (k)))

extern char lbl_804A807C[0x480];          // engine heap
extern char* lbl_8054DF78;                // sort key base: records' data pointer during SortBind
extern float* lbl_8054DF7C;               // float key base for SNF_BorderCompareDistanceCallback
extern SLib_Mgr* lbl_8054E004;            // sound manager
extern MTH_tt_Vector3 lbl_80424200;       // reference axis (0, 0, 1)

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8003DF10(void* base, unsigned long count, unsigned long size, long (*cmp)(const void*, const void*));
extern "C" float fn_80016250(float f);                                       // fabs
extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" void fn_80033584(MTH_tt_Vector3* dst, const MTH_tt_Vector3* src);   // normalise
extern "C" float fn_8001B77C(MTH_tt_Vector3* v);                             // dot(v, v)
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" MTH_tt_TrMatrix* fn_80128430(void* obj);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" void fn_800073FC(const char* fmt, ...);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" void fn_802725E4(void* o, long b);
extern "C" void fn_8026F590(void* o, long b);
extern "C" int vsprintf(char* s, const char* fmt, STD_va_list_struct* ap);
extern "C" void* memset(void* dst, int c, unsigned long n);
void MTH_TrMatrixVec3Transform(MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* in);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* m);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
float MTH_f32_Vec3Angle(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, const MTH_tt_Vector3* axis);
float MTH_f32_CurveInterpolate(const MTH_tt_Curve* c, float f);

class SNF {
public:
    void Trace(const char* fmt, ...) const;
    void Assert(unsigned long cond, const char* fmt, ...) const;
    void LocalToGlobal(MTH_tt_Vector3* out, MTH_tt_Vector3* in);
    void GlobalToLocal(MTH_tt_Vector3* out, MTH_tt_Vector3* in);
    SLib_instance* po_Play(ZON_tt_Area* area, unsigned long idx);
    static void DestroyInstanceCallback(const SLib_instance* inst, unsigned long ud);
    void SortBind();
    long UpdateZoneId(unsigned long* out);
    void ComputeBuffer_Alloc();
    void ComputeBuffer_Free();
    void GetBestVector(MTH_tt_Vector3* p, MTH_tt_Vector3* outA, MTH_tt_Vector3* outB, ZON_ASlot_SNDFxBind* bind);
    float GetAxisProgression(MTH_tt_Vector3* p, MTH_tt_Vector3* a, MTH_tt_Vector3* b);
    float GetDoorAngle(MTH_tt_Vector3* a, MTH_tt_Vector3* b, MTH_tt_Vector3* c, MTH_tt_Vector3* d, float s);
    unsigned long u_CalcFilter(MTH_tt_Curve* curve, float f);
    long i_CalcVolume(MTH_tt_Curve* curve, float f);
    long b_GeometryHitTest(MTH_tt_Vector3* p, ViD_tt_RayCast* ray);
    long b_PointInBind(ZON_ASlot_SNDFxBind* bind);

    char p0[0x24];
    SNF_Data_* data;              // 0x24
    char p28[0x168 - 0x28];
    MTH_tt_Vector3 pos168;        // 0x168
    char p174[0x184 - 0x174];
    MTH_tt_Vector3 pos184;        // 0x184
    char p190[0x1b8 - 0x190];
    unsigned long cur1b8;         // 0x1B8
    unsigned long b1bc[2];        // 0x1BC
    unsigned long cnt1c4[2];      // 0x1C4
    float* f1cc[2];               // 0x1CC
    unsigned long* u1d4[2];       // 0x1D4
};

static ZON_ASlot_SNDFxBind* BindOfEntry(unsigned char* data, unsigned long idx) {
    unsigned char* e = data + 8;
    return **(ZON_ASlot_SNDFxBind***)(e + idx * 0x18);
}

// ---- 0x80176688 ----
extern "C" void fn_80176688(char* self) {
    if (*(unsigned char*)(self + 0x60) != 0 && *(long*)(self + 0x58) != 0) {
        void** p = *(void***)(self + 0x4c);
        fn_8026F590(*p, 0);
    }
    fn_802725E4(*(void**)(self + 0x20), 0);
}

// ---- 0x801766E4 ----
extern "C" void fn_801766E4(char* self, long b) {
    fn_802725E4(*(void**)(self + 0x20), b);
}

// ---- 0x801766EC ----
void SNF::Trace(const char* fmt, ...) const {
    char buf[0x400];
    STD_va_list ap;
    __builtin_va_info(&ap);
    vsprintf(buf, fmt, &ap[0]);
    switch (fmt[5]) {
    case 'E': fn_800068C0(buf); break;
    case 'M': fn_800073FC(buf); break;
    case 'W': fn_8006D598(buf); break;
    default: fn_800068C0(buf); break;
    }
}

// ---- 0x801767E4 ----
void SNF::Assert(unsigned long cond, const char* fmt, ...) const {
    if (cond == 0) {
        char buf[0x400];
        STD_va_list ap;
        __builtin_va_info(&ap);
        vsprintf(buf, fmt, &ap[0]);
        Trace(buf);
    }
}

// ---- 0x80176894 ----
void SNF::LocalToGlobal(MTH_tt_Vector3* out, MTH_tt_Vector3* in) {
    MTH_tt_TrMatrix* m = fn_80128430(data);
    MTH_TrMatrixVec3Transform(out, m, in);
    MTH_Vec3Add(out, out, &m->t);
}

// ---- 0x801768EC ----
void SNF::GlobalToLocal(MTH_tt_Vector3* out, MTH_tt_Vector3* in) {
    MTH_tt_TrMatrix inv;
    MTH_TrMatrixInvert(&inv, fn_80128430(data));
    MTH_TrMatrixVec3Transform(out, &inv, in);
    MTH_Vec3Add(out, out, &inv.t);
}

// ---- 0x8017694C ----
// NONMATCHING: 90% range-table check and bind-flag store scheduled differently
SLib_instance* SNF::po_Play(ZON_tt_Area* area, unsigned long idx) {
    if (area == 0) return 0;
    SNF_Range_* rg = SNF_SLOT(this, idx)->range;
    if (rg == 0) return 0;
    unsigned long id = *(unsigned long*)area;
    SLib_instance* inst;
    if (rg->n > id) {
        if (id >= rg->n) inst = 0;
        else inst = rg->tab[id];
    } else {
        return 0;
    }
    if (inst == 0) return 0;
    SLib_instance* r = lbl_8054E004->v3(inst, 0x20, DestroyInstanceCallback, this, this);
    if (r != 0) {
        r->flags8 &= 0xEFFFFFFF;
        r->f78 -= 10000;
    }
    return r;
}

// ---- 0x80176A24 ----
extern "C" void fn_80176A24(void* unused, SLib_instance* inst) {
    if (inst == 0) return;
    inst->f78 -= 10000;
    inst->f44 -= 10000;
    lbl_8054E004->v5(inst, 1);
}

// ---- 0x80176A60 ----
void SNF::DestroyInstanceCallback(const SLib_instance* inst, unsigned long ud) {
    SNF* self = (SNF*)ud;
    for (unsigned long k = 0; k < 2; k++) {
        for (unsigned long j = 0; j < 2; j++) {
            if (SNF_SLOT(self, k)->inst[j] == inst) SNF_SLOT(self, k)->inst[j] = 0;
        }
    }
}

// ---- 0x80176AAC ----
long SNF_BindSortCallback(const void* a, const void* b) {
    ZON_ASlot_SNDFxBind* ba = BindOfEntry((unsigned char*)lbl_8054DF78, *(const unsigned long*)a);
    ZON_ASlot_SNDFxBind* bb = BindOfEntry((unsigned char*)lbl_8054DF78, *(const unsigned long*)b);
    float d = ba->pos54.z - bb->pos54.z;
    float ad = fn_80016250(d);
    if (ad < 1e-7f) {
        d = ba->f50 - bb->f50;
        if (fn_80016250(d) < 1e-7f) return 0;
        if (d < 0.0f) return 1;
        return -1;
    }
    if (d < 0.0f) return 1;
    return -1;
}

// ---- 0x80176B90 ----
// NONMATCHING: 99% loop reloads of the record fields
void SNF::SortBind() {
    for (unsigned long k = 0; k < 2; k++) {
        SNF_Slot_* s = SNF_SLOT(this, k);
        if (s->idx != 0) fn_800403C4(lbl_804A807C, s->idx);
        s->idx = (unsigned long*)fn_8001CBD8(lbl_804A807C, data->rec[k].count * 4);
        for (unsigned long j = 0; j < data->rec[k].count; j++) s->idx[j] = j;
        lbl_8054DF78 = (char*)data->rec[k].data;
        fn_8003DF10(s->idx, data->rec[k].count, 4, SNF_BindSortCallback);
        lbl_8054DF78 = 0;
    }
}

// ---- 0x80176C68 ----
long SNF::UpdateZoneId(unsigned long* out) {
    ViD_tt_RayCast ray;
    unsigned long tmp1[2];
    unsigned long tmp2[2];
    SNF_Slot_* s;
    long result = 0;
    long hit = b_GeometryHitTest(&pos168, &ray);
    for (unsigned long k = 0; k < 2; k++) {
        s = SNF_SLOT(this, k);
        cur1b8 = k;
        b1bc[k] = 0;
        out[k] = 0;
        tmp1[k] = 0;
        for (unsigned long i = 0; i < data->rec[k].count; i++) {
            unsigned long off = s->idx[i];
            ZON_ASlot_SNDFxBind* bind = **(ZON_ASlot_SNDFxBind***)(data->rec[k].data + off * 0x18 + 8);
            if (!b_PointInBind(bind)) continue;
            if (hit != 0) {
                MTH_tt_TrMatrix* m = fn_80128430(data);
                MTH_tt_Vector3 v;
                MTH_TrMatrixVec3Transform(&v, m, &bind->pos54);
                MTH_Vec3Add(&v, &v, &m->t);
                if (ray.hit.z >= v.z) break;
            }
            tmp1[k] = 1;
            tmp2[k] = *(unsigned long*)(data->rec[k].data + off * 0x18);
            if (s->id4e != tmp2[k]) {
                s->id4e = (unsigned short)tmp2[k];
                result = 1;
                s->st4c = 2;
                out[k] = 1;
            }
            break;
        }
        if (hit == 0 && tmp1[k] == 0) {
            if (s->st4c != 0) {
                s->id4e = 0xFFFF;
                result = 1;
                s->st4c = 0;
                out[k] = 1;
            }
        } else if (hit != 0 && tmp1[k] == 0) {
            if (s->id4e != data->geo->GMatID(k, ray.a30, ray.a34)) {
                s->id4e = data->geo->GMatID(k, ray.a30, ray.a34);
                result = 1;
                s->st4c = 1;
                out[k] = 1;
            }
        }
    }
    return result;
}

// ---- 0x80176E88 ----
// NONMATCHING: 93% max-count stores scheduled differently
void SNF::ComputeBuffer_Alloc() {
    for (unsigned long k = 0; k < 2; k++) {
        if (cnt1c4[k] == 0) {
            SNF_Rec_* r = &data->rec[k];
            for (unsigned long j = 0; j < r->count; j++) {
                ZON_ASlot_SNDFxBind* b = BindOfEntry(r->data, j);
                if (b->type8 == 0) {
                    unsigned long t = cnt1c4[k];
                    if (t < b->n10) t = b->n10;
                    cnt1c4[k] = t;
                } else if (b->type8 == 4) {
                    unsigned long t = 2;
                    if (cnt1c4[k] >= 2) t = cnt1c4[k];
                    cnt1c4[k] = t;
                }
            }
            if (cnt1c4[k] != 0) {
                f1cc[k] = (float*)fn_8001CBD8(lbl_804A807C, cnt1c4[k] * 4);
                u1d4[k] = (unsigned long*)fn_8001CBD8(lbl_804A807C, cnt1c4[k] * 4);
            }
        }
    }
}

// ---- 0x80176F94 ----
void SNF::ComputeBuffer_Free() {
    for (unsigned long k = 0; k < 2; k++) {
        cnt1c4[k] = 0;
        if (f1cc[k] != 0) fn_800403C4(lbl_804A807C, f1cc[k]);
        f1cc[k] = 0;
        if (u1d4[k] != 0) fn_800403C4(lbl_804A807C, u1d4[k]);
        u1d4[k] = 0;
    }
}

// ---- 0x8017701C ----
long SNF_BorderCompareDistanceCallback(const void* a, const void* b) {
    unsigned long ia = *(const unsigned long*)a;
    unsigned long ib = *(const unsigned long*)b;
    float d = lbl_8054DF7C[ia] - lbl_8054DF7C[ib];
    if (fn_80016250(d) < 1e-7f) return 0;
    if (d < 0.0f) return -1;
    return 1;
}

// ---- 0x801770A0 ----
// NONMATCHING: 98% register numbering and frame size (0xB0 vs 0xA0) differ; logic verified against every branch
void SNF::GetBestVector(MTH_tt_Vector3* p, MTH_tt_Vector3* outA, MTH_tt_Vector3* outB, ZON_ASlot_SNDFxBind* bind) {
    float prog = 0.0f;
    bool found = false;
    if (bind->n10 > 1) {
        memset(f1cc[cur1b8], 0, cnt1c4[cur1b8] * 4);
        memset(u1d4[cur1b8], 0, cnt1c4[cur1b8] * 4);
        for (unsigned long i = 0; i < bind->n10; i++) {
            MTH_tt_Vector3 mid;
            MTH_tt_Vector3 d;
            MTH_Vec3Add(&mid, &bind->pts14[2 * i], &bind->pts14[2 * i + 1]);
            fn_80015FD4(&mid, &mid, 0.5f);
            fn_80010CE0(&d, p, &mid);
            f1cc[cur1b8][i] = fn_8001B77C(&d);
            u1d4[cur1b8][i] = i;
        }
        lbl_8054DF7C = f1cc[cur1b8];
        fn_8003DF10(u1d4[cur1b8], cnt1c4[cur1b8], 4, SNF_BorderCompareDistanceCallback);
        lbl_8054DF7C = 0;

        unsigned long s0 = u1d4[cur1b8][0];
        MTH_tt_Vector3 dirA;
        MTH_tt_Vector3 m0;
        fn_80010CE0(&dirA, &bind->pts14[2 * s0 + 1], &bind->pts14[2 * s0]);
        MTH_Vec3Add(&m0, &bind->pts14[2 * s0], &bind->pts14[2 * s0 + 1]);
        fn_80015FD4(&m0, &m0, 0.5f);

        long sf = -1;
        for (unsigned long i = 1; i < bind->n10; i++) {
            sf = u1d4[cur1b8][i];
            MTH_tt_Vector3 dirI;
            MTH_tt_Vector3 midI;
            fn_80010CE0(&dirI, &bind->pts14[2 * sf + 1], &bind->pts14[2 * sf]);
            if (!(MTH_f32_Vec3DotProduct(&dirA, &dirI) >= 0.0f)) continue;
            MTH_Vec3Add(&midI, &bind->pts14[2 * sf], &bind->pts14[2 * sf + 1]);
            fn_80015FD4(&midI, &midI, 0.5f);
            prog = GetAxisProgression(p, &m0, &midI);
            if (prog >= 0.0f) {
                found = true;
                break;
            }
        }
        if (found) {
            fn_80015FD4(outA, &bind->pts14[2 * s0], 1.0f - prog);
            MTH_Vec3AddScaleEqual(outA, &bind->pts14[2 * sf], prog);
            fn_80015FD4(outB, &bind->pts14[2 * s0 + 1], 1.0f - prog);
            MTH_Vec3AddScaleEqual(outB, &bind->pts14[2 * sf + 1], prog);
        } else {
            MTH_M_VecCopy(outA, &bind->pts14[2 * s0]);
            MTH_M_VecCopy(outB, &bind->pts14[2 * s0 + 1]);
        }
    } else if (bind->n10 != 0) {
        MTH_M_VecCopy(outA, &bind->pts14[0]);
        MTH_M_VecCopy(outB, &bind->pts14[1]);
    }
}

// ---- 0x80177420 ----
float SNF::GetAxisProgression(MTH_tt_Vector3* p, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    MTH_tt_Vector3 x;
    MTH_tt_Vector3 y;
    MTH_M_VecCopy(&x, a);
    MTH_M_VecCopy(&y, b);
    MTH_tt_Vector3 d;
    fn_80010CE0(&d, &y, &x);
    float len = PSVECMag(&d);
    MTH_tt_Vector3 nrm;
    fn_80033584(&nrm, &d);
    fn_80010CE0(&d, p, &x);
    return MTH_f32_Vec3DotProduct(&d, &nrm) / len;
}

// ---- 0x801774D4 ----
extern "C" void fn_801774D4(SNF* self, ZON_ASlot_SNDFxBind* bind) {
    MTH_tt_Vector3 v1;
    MTH_tt_Vector3 v2;
    self->GetBestVector(&self->pos168, &v1, &v2, bind);
    float t = self->GetAxisProgression(&self->pos168, &v1, &v2);
    if (t > 1.0f) t = 1.0f;
    else if (t < 0.0f) t = 0.0f;
    SNF_SLOT(self, self->cur1b8)->f38 = t;
}

// ---- 0x80177558 ----
// Vector copies through compiler-allocated float registers (scheduled with the surrounding code):
// R = one temp, load/store/load/store; 2 = two temps, both loads then both stores; 2b = two temps,
// load/store/load/store (each half gets its own register).
#define SNF_M_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
#define SNF_M_VecCopy2(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _b; register float _a;     asm { psq_l _a, 0(_s), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _a, 0(_d), 0, 0; psq_st _b, 8(_d), 1, 0 } }
#define SNF_M_VecCopy2b(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _a, _b;     asm { psq_l _a, 0(_s), 0, 0; psq_st _a, 0(_d), 0, 0; psq_l _b, 8(_s), 1, 0; psq_st _b, 8(_d), 1, 0 } }
float SNF::GetDoorAngle(MTH_tt_Vector3* a0, MTH_tt_Vector3* b0, MTH_tt_Vector3* c0, MTH_tt_Vector3* d0, float s) {
    MTH_tt_TrMatrix inv;
    MTH_tt_Vector3 dyx;
    MTH_tt_Vector3 pos;
    MTH_tt_Vector3 A;
    MTH_tt_Vector3 B;
    MTH_tt_Vector3 C;
    MTH_tt_Vector3 D;
    MTH_tt_Vector3 X;
    MTH_tt_Vector3 Y;
    MTH_tt_Vector3 V;
    MTH_tt_Vector3 P;
    MTH_tt_Vector3 ref;
    MTH_tt_Vector3 vr;
    float t;

    SNF_M_VecCopy2b(&pos, &pos168);
    pos.z = 0.0f;
    SNF_M_VecCopyR(&A, a0);
    A.z = 0.0f;
    SNF_M_VecCopyR(&B, b0);
    B.z = 0.0f;
    SNF_M_VecCopyR(&C, c0);
    C.z = 0.0f;
    SNF_M_VecCopyR(&D, d0);
    D.z = 0.0f;
    SNF_M_VecCopyR(&vr, &pos184);
    MTH_TrMatrixInvert(&inv, fn_80128430(data));
    MTH_TrMatrixVec3Transform(&ref, &inv, &vr);
    ref.z = 0.0f;

    if (s < 0.5f) {
        SNF_M_VecCopy2(&X, &A);
        SNF_M_VecCopy2(&Y, &B);
    } else if (s > 0.5f) {
        SNF_M_VecCopy2(&X, &C);
        SNF_M_VecCopy2(&Y, &D);
    } else {
        MTH_Vec3Add(&X, &A, &B);
        fn_80015FD4(&X, &X, 0.5f);
        MTH_Vec3Add(&Y, &C, &D);
        fn_80015FD4(&Y, &Y, 0.5f);
        t = GetAxisProgression(&pos, &X, &Y);
        SLib_Clamp<float>(t, 0.0f, 1.0f);
        fn_80015FD4(&X, &A, 1.0f - t);
        MTH_Vec3AddScaleEqual(&X, &C, t);
        fn_80015FD4(&Y, &B, 1.0f - t);
        MTH_Vec3AddScaleEqual(&Y, &D, t);
    }
    t = GetAxisProgression(&pos, &X, &Y);

    if (t < 0.0) {
        SNF_M_VecCopy2(&P, &X);
        fn_80010CE0(&V, &P, &pos);
        if (s > 0.5f) fn_80010CE0(&V, &pos, &P);
    } else if (t > 1.0) {
        SNF_M_VecCopy2(&P, &Y);
        fn_80010CE0(&V, &P, &pos);
        if (s > 0.5f) fn_80010CE0(&V, &pos, &P);
    } else {
        fn_80010CE0(&dyx, &Y, &X);
        MTH_Vec3CrossProduct(&V, &dyx, &lbl_80424200);
        fn_80033584(&V, &V);
        MTH_Vec3Add(&P, &pos, &V);      // computed but unused
    }
    float ang = MTH_f32_Vec3Angle(&ref, &V, &lbl_80424200);
    return ang * 57.29578f;
}

// ---- 0x8017789C ----
template <class T> void SLib_Clamp(T& v, T lo, T hi) {
    if (v < lo) v = lo;
    else if (v > hi) v = hi;
}
template <> void SLib_Clamp<unsigned long>(unsigned long& v, unsigned long lo, unsigned long hi) {
    long m = (long)(v - lo) >> 31;                 // branchless min/max with the sign of the difference
    unsigned long um = (unsigned long)m;
    v = (um & lo) | (v & ~um);
    m = (long)(hi - v) >> 31;
    um = (unsigned long)m;
    v = (um & hi) | (v & ~um);
}

// ---- 0x801778C0 ----
// NONMATCHING: 96% constant register allocation in the float expression
unsigned long SNF::u_CalcFilter(MTH_tt_Curve* curve, float f) {
    unsigned long v;
    if (curve != 0) {
        v = (long)(0.5f + MTH_f32_CurveInterpolate(curve, f));
    } else if (f <= 0.0f) {
        v = 50;
    } else if (f < 0.5f) {
        v = (long)(0.5f + ((2.0f * f) * 19950.0f + 50.0f));
    } else {
        v = 20000;
    }
    SLib_Clamp<unsigned long>(v, 50, 20000);
    return v;
}

// ---- 0x80177978 ----
template <class T> T SLib_Blend(T a, T b, float t) {
    return (T)(long)(0.5f + (t * ((float)b - (float)a) + (float)a));
}
template unsigned long SLib_Blend<unsigned long>(unsigned long a, unsigned long b, float t);

// ---- 0x80177A0C ----
long SNF::i_CalcVolume(MTH_tt_Curve* curve, float f) {
    long v;
    if (curve != 0) {
        v = (long)(100.0f * MTH_f32_CurveInterpolate(curve, f) + 0.5f);
    } else {
        v = SLib::iGetiVolFromfVol(f);
    }
    long m = (long)(v + 10000) >> 31;
    unsigned long um = (unsigned long)m;
    long w = (um & -10000) | ((unsigned long)v & ~um);
    m = (long)(600 - w) >> 31;
    um = (unsigned long)m;
    return (long)((um & 600) | ((unsigned long)w & ~um));
}
