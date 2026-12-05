// Flexi element-array helpers, engine functions 0x8017494C-0x80174C54 (packet D0222).
// FlexHolder: +0x08 u16 type, +0x18 OBJ* root, +0x24 u32 count, +0x28 FlexRec* recs (stride 0x94), +0x2C FlexArr* arr.
// FlexArr (0x14): +0x00 u32 count, +0x04 FlexElem* data, +0x08 vec3.
// FlexElem (0x30): +0x00 u32 flags, +0x04 s32 parent index, +0x08 six floats (limits), +0x20 four floats (scales).
// FlexRec (0x94): +0x00 matrix (0x90 bytes), +0x90 OBJ*.
#include "LyN/lyn.h"

struct MTH_tt_TrMatrix { char m[0x90]; };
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

#define MAT_T(m) ((MTH_tt_Vector3*)((char*)(m) + 0x80))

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

// NONMATCHING: 74% frame size 0x690 vs 0x680 and register/schedule differences in the ps normalize and fsel select; logic follows the asm but the paired-single clamp/normalize semantics are not fully verified
extern "C" void fn_80174C54(FlexHolder* self) {
    MTH_tt_TrMatrix sp530, sp1D0, sp140, sp2F0, sp260, sp4A0, sp410, sp380, spB0, sp20;
    MTH_tt_Vector3 sp5B0, sp14, sp8;
    OBJ* root = self->root;
    fn_80085184(&sp530);
    if (lbl_8054DBB8 < 1e-7f) return;
    MTH_TrMatrixInvert(&sp1D0, root->pt_GetGlobalMatrixInit(&sp2F0));
    MTH_TrMatrixInvert(&sp140, (const MTH_tt_TrMatrix*)fn_8006D108(root, 1, 1));
    for (unsigned long i = 0; i < self->arr->count; i++) {
        FlexRec* rec = &self->recs[i];
        FlexElem* e = &self->arr->data[i];
        OBJ* O = rec->obj;
        OBJ* P = (O && O->link8) ? O->link8->p4 : 0;
        if (!O || !P) continue;
        if (e->flags & 1) {
            void* m = fn_8006D108(O, 1, 1);
            if ((void*)rec != m) memcpy(rec, m, 0x90);
            continue;
        }
        OBJ* PB = 0;
        long pidx = e->parent;
        if ((e->flags & 0x3F0) && pidx < (long)self->arr->count && pidx < (long)i) {
            PB = (pidx < 0) ? root : self->recs[pidx].obj;
        }
        if (PB) {
            MTH_tt_TrMatrix* G = O->pt_GetGlobalMatrixInit(&sp260);
            MTH_tt_TrMatrix* inv;
            if (PB == root) {
                inv = &sp1D0;
            } else {
                MTH_TrMatrixInvert(&sp410, PB->pt_GetGlobalMatrixInit(&sp4A0));
                inv = &sp410;
            }
            MTH_TrMatrixMul(&spB0, G, inv);
        } else {
            fn_80085184(&spB0);
        }
        if ((void*)&sp530 != (void*)rec) memcpy(&sp530, rec, 0x90);

        MTH_tt_Vector3* T = MAT_T(O->pt_GetMatrixInit());
        MTH_Matrix44Vec3Transform(&sp5B0, (const MTH_tt_Matrix44*)fn_8006D108(P, 1, 1), T);
        MTH_Vec3Add(&sp5B0, &sp5B0, MAT_T(fn_8006D108(P, 1, 1)));
        fn_80010CE0(&sp14, &sp5B0, (char*)rec + 0x80);
        MTH_TrMatrixVec3GlobalToLocal(&sp8, (const MTH_tt_TrMatrix*)fn_8006D108(P, 1, 1), &sp14);
        sp8.x *= 60.0f * (lbl_8054DBB8 * e->scl[1]);
        sp8.y *= 60.0f * (lbl_8054DBB8 * e->scl[2]);
        sp8.z *= 60.0f * (lbl_8054DBB8 * e->scl[3]);
        MTH_Matrix44Vec3Transform(&sp14, (const MTH_tt_Matrix44*)fn_8006D108(P, 1, 1), &sp8);
        sp14.x += self->arr->vec[0] * lbl_8054DBB8;
        sp14.y += self->arr->vec[1] * lbl_8054DBB8;
        sp14.z += self->arr->vec[2] * lbl_8054DBB8;
        MTH_Vec3Add(&sp5B0, &sp14, (MTH_tt_Vector3*)((char*)rec + 0x80));
        fn_80010CE0(&sp5B0, &sp5B0, MAT_T(fn_8006D108(P, 1, 1)));

        float f23 = 60.0f * (lbl_8054DBB8 * e->scl[0]);
        float f24 = PSVECMag(MAT_T(O->pt_GetMatrixInit()));
        float f1n = PSVECMag(&sp5B0);
        float zz = sp5B0.z * sp5B0.z;
        float l0 = zz + sp5B0.x * sp5B0.x;
        float l1 = zz + sp5B0.y * sp5B0.y;
        float lsq = l0 + l1;
        float alt = (1.0f - f23) * f1n + f24 * f23;
        float V0 = ((f23 - 1.0f) >= 0.0f) ? f24 : alt;
        float V = (f23 >= 0.0f) ? V0 : f1n;
        if (lsq != 0.0f) {
            float r0 = (float)__frsqrte(lsq);
            float s = (3.0f - (r0 * r0) * lsq) * (r0 * 0.5f);
            fn_80015FD4(&sp14, &sp5B0, s);
        } else {
            fn_8001594C(&sp14);
        }
        fn_80015FD4(&sp14, &sp14, V);

        void* init = O->pt_GetMatrixInit();
        if ((void*)&sp530 != init) memcpy(&sp530, init, 0x90);
        MTH_TrMatrixVec3GlobalToLocal(&sp5B0, (const MTH_tt_TrMatrix*)fn_8006D108(P, 1, 1), &sp14);
        O->SetLocalMatrix(&sp530);

        if (PB) {
            MTH_tt_TrMatrix* inv20;
            if (PB != root) {
                MTH_TrMatrixInvert(&sp380, (const MTH_tt_TrMatrix*)fn_8006D108(PB, 1, 1));
                inv20 = &sp380;
            } else {
                inv20 = &sp140;
            }
            MTH_TrMatrixMul(&sp20, (const MTH_tt_TrMatrix*)fn_8006D108(O, 1, 1), inv20);
            unsigned long fl = e->flags;
            MTH_tt_Vector3* t20 = MAT_T(&sp20);
            MTH_tt_Vector3* tB = MAT_T(&spB0);
            float* lim = e->lim;
            if (fl & 0x20) {
                float up = tB->x + lim[1];
                if (t20->x > 1e-7f + up) t20->x = up;
            }
            if (fl & 0x10) {
                float lo = tB->x - lim[0];
                if (t20->x < lo - 1e-7f) t20->x = lo;
            }
            if (fl & 0x80) {
                float up = tB->y + lim[3];
                if (t20->y > 1e-7f + up) t20->y = up;
            }
            if (fl & 0x40) {
                float lo = tB->y - lim[2];
                if (t20->y < lo - 1e-7f) t20->y = lo;
            }
            if (fl & 0x200) {
                float up = tB->z + lim[5];
                if (t20->z > 1e-7f + up) t20->z = up;
            }
            if (fl & 0x100) {
                float lo = tB->z - lim[4];
                if (t20->z < lo - 1e-7f) t20->z = lo;
            }
            MTH_Matrix44Vec3Transform(&sp14, (const MTH_tt_Matrix44*)fn_8006D108(PB, 1, 1), t20);
            MTH_Vec3Add(&sp14, &sp14, MAT_T(fn_8006D108(PB, 1, 1)));
            fn_80010CE0(&sp14, &sp14, MAT_T(fn_8006D108(P, 1, 1)));
            MTH_TrMatrixVec3GlobalToLocal(&sp5B0, (const MTH_tt_TrMatrix*)fn_8006D108(P, 1, 1), &sp14);
            O->SetLocalMatrix(&sp530);
        }
        O->SetLocalMatrix(&sp530);
        void* m2 = fn_8006D108(O, 1, 1);
        if ((void*)rec != m2) memcpy(rec, m2, 0x90);
    }
}
