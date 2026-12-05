// Flexi element-array helpers, engine functions 0x8017494C-0x80174C54 (packet D0222).
// FlexHolder: +0x08 u16 type, +0x18 OBJ* root, +0x24 u32 count, +0x28 FlexRec* recs (stride 0x94), +0x2C FlexArr* arr.
// FlexArr (0x14): +0x00 u32 count, +0x04 FlexElem* data, +0x08 vec3.
// FlexElem (0x30): +0x00 u32 flags, +0x04 s32 parent index, +0x08 six floats (limits), +0x20 four floats (scales).
// FlexRec (0x94): +0x00 matrix (0x90 bytes), +0x90 OBJ*.
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix { float m[32]; MTH_tt_Vector3 T; float w; };
struct OBJ;
struct OBJLink { char p0[4]; OBJ* p4; };
struct OBJ {
    char p0[8];
    OBJLink* link8;                                      // +0x08
    void RestoreMatrixFromInit();                        // OBJ::RestoreMatrixFromInit
    MTH_tt_TrMatrix* pt_GetGlobalMatrixInit(MTH_tt_TrMatrix* out);
    MTH_tt_TrMatrix* pt_GetMatrixInit();
    void SetLocalMatrix(const MTH_tt_TrMatrix* m);
};

struct FlexElem { unsigned long flags; long parent; float lim[6]; float scl[4]; };
struct FlexArr { unsigned long count; FlexElem* data; float vec[3]; };
struct FlexRec { char mat[0x90]; OBJ* obj; };
struct FlexHolder {
    char p0[8];
    unsigned short type;                                 // +0x08
    char p1[0x18 - 0x0A];
    OBJ* root;                                           // +0x18
    char p2[0x24 - 0x1C];
    unsigned long n24;                                   // +0x24
    FlexRec* recs;                                       // +0x28
    FlexArr* arr;                                        // +0x2C
};

void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* d, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3Add(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
void MTH_TrMatrixVec3GlobalToLocal(MTH_tt_Vector3* d, const MTH_tt_TrMatrix* m, const MTH_tt_Vector3* v);

#define MAT_T(m) (&((MTH_tt_TrMatrix*)(m))->T)

extern char lbl_804A807C[0x480];                         // heap
extern float lbl_8054DBB8;                               // global scale factor (sbss)
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_8001594C(void* v);
extern "C" void* fn_8006D108(void* ob, long a, long b);
extern "C" void fn_80010CE0(void* d, const void* a, const void* b);
extern "C" void fn_80015FD4(void* d, const void* s, float f);
extern "C" void fn_80085184(void* m);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);

extern "C" void fn_8017494C(FlexHolder* self) {
    if (self->arr->data) fn_800403C4(lbl_804A807C, self->arr->data);
    fn_800403C4(lbl_804A807C, self->arr);
}

extern "C" void fn_801749A0(FlexHolder* src, FlexHolder* dst) {
    dst->arr = (FlexArr*)fn_8001CBD8(lbl_804A807C, 0x14);
    dst->arr->count = src->arr->count;
    if (src->arr->count != 0) {
        dst->arr->data = (FlexElem*)fn_8001CBD8(lbl_804A807C, src->arr->count * 0x30);
        memcpy(dst->arr->data, src->arr->data, src->arr->count * 0x30);
    } else {
        dst->arr->data = 0;
    }
}

extern "C" void fn_80174A3C(FlexHolder* self, unsigned long n) {
    if (n == 0) {
        fn_800403C4(lbl_804A807C, self->arr->data);
        self->arr->data = 0;
        return;
    }
    if (self->arr->count == n) return;
    self->arr->count = n;
    self->arr->data = (FlexElem*)fn_800404E8(lbl_804A807C, self->arr->data, self->arr->count * 0x30);
    for (unsigned long i = self->n24; i < self->arr->count; i++) {
        self->arr->data[i].parent = -1;
        self->arr->data[i].lim[0] = 0.0f;
        self->arr->data[i].lim[1] = 0.0f;
        self->arr->data[i].lim[2] = 0.0f;
        self->arr->data[i].lim[3] = 0.0f;
        self->arr->data[i].lim[4] = 0.0f;
        self->arr->data[i].lim[5] = 0.0f;
        self->arr->data[i].scl[0] = 1.0f;
        self->arr->data[i].scl[1] = 1.0f;
        self->arr->data[i].scl[2] = 1.0f;
        self->arr->data[i].scl[3] = 1.0f;
    }
}

extern "C" void fn_80174BA4(FlexHolder* self) {
    fn_8001594C(&self->arr->vec);
    if (self->n24 != 0) {
        for (unsigned long i = 0; i < self->n24; i++) {
            if (!self->recs[i].obj) break;
            self->recs[i].obj->RestoreMatrixFromInit();
            void* src = fn_8006D108(self->recs[i].obj, 1, 1);
            if ((void*)&self->recs[i] != src) memcpy(&self->recs[i], src, 0x90);
        }
    }
}

inline void Vec3AddEq(MTH_tt_Vector3* d, const MTH_tt_Vector3* v) { MTH_Vec3Add(d, d, v); }
inline void Vec3SubEq(MTH_tt_Vector3* d, const MTH_tt_Vector3* v) { fn_80010CE0(d, d, v); }

// Flexi (lazy spring) update: for each element whose object has a father P, the object's init position (in P's
// space) is pulled toward the previous frame position by per-axis stiffness scl[1..3] * 60 * dt, offset by the
// global gravity-like vector arr->vec * dt, its length lerped (clamped factor scl[0] * 60 * dt) between the init
// length and the new length, then optionally clamped per axis (flags 0x10..0x200, limits lim[0..5]) relative to a
// constraint parent (parent index < i, or the root when < 0). Flag 1 = element frozen (just copies the matrix).
// dt = lbl_8054DBB8; nothing happens below 1e-7. Frame-rate dependent (60 = reference fps).
extern "C" void fn_80174C54(FlexHolder* self) {
    MTH_tt_TrMatrix sp530, sp4A0, sp410, sp380, sp2F0, sp260, sp1D0, sp140, spB0, sp20;
    MTH_tt_Vector3 sp14, sp8;
    register MTH_tt_Vector3* p14;
    register MTH_tt_Vector3* pT;
    FlexElem* e;
    register float c3, c05;
    fn_80085184(&sp530);
    register float s = lbl_8054DBB8;
    if (s < 1e-7f) return;
    MTH_TrMatrixInvert(&sp1D0, self->root->pt_GetGlobalMatrixInit(&sp2F0));
    MTH_TrMatrixInvert(&sp140, (const MTH_tt_TrMatrix*)fn_8006D108(self->root, 1, 1));
    for (unsigned long i = 0; i < self->arr->count; i++) {
        OBJ* O = self->recs[i].obj;
        if (!O) continue;
        OBJ* P = O->link8 ? O->link8->p4 : 0;
        if (!P) continue;
        e = &self->arr->data[i];
        if (e->flags & 1) {
            void* m = fn_8006D108(O, 1, 1);
            if ((void*)&self->recs[i] != m) memcpy(&self->recs[i], m, 0x90);
            continue;
        }
        OBJ* PB;
        if ((e->flags & 0x3F0) && e->parent < (long)self->arr->count && e->parent < (long)i) {
            if (e->parent < 0) PB = self->root;
            else PB = self->recs[e->parent].obj;
        } else {
            PB = 0;
        }
        if (PB) {
            MTH_tt_TrMatrix* G = O->pt_GetGlobalMatrixInit(&sp260);
            MTH_tt_TrMatrix* inv;
            if (PB == self->root) {
                inv = &sp1D0;
            } else {
                MTH_TrMatrixInvert(&sp410, PB->pt_GetGlobalMatrixInit(&sp4A0));
                inv = &sp410;
            }
            MTH_TrMatrixMul(&spB0, G, inv);
        } else {
            fn_80085184(&spB0);
        }
        if ((void*)&sp530 != (void*)&self->recs[i]) memcpy(&sp530, &self->recs[i], 0x90);

        MTH_tt_Vector3* T = MAT_T(O->pt_GetMatrixInit());
        MTH_Matrix44Vec3Transform(&sp530.T, (const MTH_tt_Matrix44*)fn_8006D108(P, 1, 1), T);
        Vec3AddEq(&sp530.T, MAT_T(fn_8006D108(P, 1, 1)));
        fn_80010CE0(&sp14, &sp530.T, MAT_T(&self->recs[i]));
        MTH_TrMatrixVec3GlobalToLocal(&sp8, (const MTH_tt_TrMatrix*)fn_8006D108(P, 1, 1), &sp14);
        FlexArr* a = self->arr;
        sp8.x *= 60.0f * (s * a->data[i].scl[1]);
        sp8.y *= 60.0f * (s * a->data[i].scl[2]);
        sp8.z *= 60.0f * (s * a->data[i].scl[3]);
        MTH_Matrix44Vec3Transform(&sp14, (const MTH_tt_Matrix44*)fn_8006D108(P, 1, 1), &sp8);
        {
            p14 = &sp14;
            register float* av = self->arr->vec;
            register float zb, za, vb, va;
            asm {
                psq_l va, 0(p14), 0, 0
                psq_l vb, 0(av), 0, 0
                lfs za, 8(p14)
                lfs zb, 8(av)
                ps_madds0 va, vb, s, va
                fmadds za, zb, s, za
                psq_st va, 0(p14), 0, 0
                stfs za, 8(p14)
            }
        }
        MTH_Vec3Add(&sp530.T, &sp14, MAT_T(&self->recs[i]));
        Vec3SubEq(&sp530.T, MAT_T(fn_8006D108(P, 1, 1)));

        float k = 60.0f * (s * self->arr->data[i].scl[0]);
        float m0 = PSVECMag(MAT_T(O->pt_GetMatrixInit()));
        float m1 = PSVECMag(&sp530.T);
        register float sq;
        p14 = &sp14;
        pT = &sp530.T;
        {
            register float z, xy;
            asm {
                psq_l xy, 0(pT), 0, 0
                ps_mul xy, xy, xy
                lfs z, 8(pT)
                ps_madd sq, z, z, xy
                ps_sum0 sq, sq, xy, xy
            }
        }
        float r = (float)__fsel(k - 1.0f, m0, (1.0f - k) * m1 + m0 * k);
        float V = (float)__fsel(k, r, m1);
        if (0.0f != sq) {
            register float y, t;
            c05 = 0.5f; c3 = 3.0f;
            asm {
                frsqrte y, sq
                fmuls t, y, y
                fmuls y, y, c05
                fnmsubs t, t, sq, c3
                fmuls t, t, y
            }
            fn_80015FD4(p14, pT, t);
        } else {
            fn_8001594C(p14);
        }
        fn_80015FD4(p14, p14, V);

        void* init = O->pt_GetMatrixInit();
        if ((void*)&sp530 != init) memcpy(&sp530, init, 0x90);
        MTH_TrMatrixVec3GlobalToLocal(&sp530.T, (const MTH_tt_TrMatrix*)fn_8006D108(P, 1, 1), &sp14);
        self->recs[i].obj->SetLocalMatrix(&sp530);

        if (PB) {
            MTH_tt_TrMatrix* inv;
            if (PB != self->root) {
                MTH_TrMatrixInvert(&sp380, (const MTH_tt_TrMatrix*)fn_8006D108(PB, 1, 1));
                inv = &sp380;
            } else {
                inv = &sp140;
            }
            MTH_TrMatrixMul(&sp20, (const MTH_tt_TrMatrix*)fn_8006D108(O, 1, 1), inv);
            if (e->flags & 0x20) {
                float up = spB0.T.x + e->lim[1];
                float cur = sp20.T.x;
                if (cur > 1e-7f + up) sp20.T.x = up;
            }
            if (e->flags & 0x10) {
                float lo = spB0.T.x - e->lim[0];
                float cur = sp20.T.x;
                if (cur < lo - 1e-7f) sp20.T.x = lo;
            }
            if (e->flags & 0x80) {
                float up = spB0.T.y + e->lim[3];
                float cur = sp20.T.y;
                if (cur > 1e-7f + up) sp20.T.y = up;
            }
            if (e->flags & 0x40) {
                float lo = spB0.T.y - e->lim[2];
                float cur = sp20.T.y;
                if (cur < lo - 1e-7f) sp20.T.y = lo;
            }
            if (e->flags & 0x200) {
                float up = spB0.T.z + e->lim[5];
                float cur = sp20.T.z;
                if (cur > 1e-7f + up) sp20.T.z = up;
            }
            if (e->flags & 0x100) {
                float lo = spB0.T.z - e->lim[4];
                float cur = sp20.T.z;
                if (cur < lo - 1e-7f) sp20.T.z = lo;
            }
            MTH_tt_TrMatrix* M = (MTH_tt_TrMatrix*)fn_8006D108(PB, 1, 1);
            MTH_Matrix44Vec3Transform(&sp14, (const MTH_tt_Matrix44*)M, &sp20.T);
            Vec3AddEq(&sp14, MAT_T(M));
            Vec3SubEq(&sp14, MAT_T(fn_8006D108(P, 1, 1)));
            MTH_TrMatrixVec3GlobalToLocal(&sp530.T, (const MTH_tt_TrMatrix*)fn_8006D108(P, 1, 1), &sp14);
            O->SetLocalMatrix(&sp530);
        }
        self->recs[i].obj->SetLocalMatrix(&sp530);
        void* m2 = fn_8006D108(self->recs[i].obj, 1, 1);
        if ((void*)&self->recs[i] != m2) memcpy(&self->recs[i], m2, 0x90);
    }
}
