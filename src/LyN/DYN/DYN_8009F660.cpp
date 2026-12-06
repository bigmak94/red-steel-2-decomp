// Dynamics (DYN) statics, engine 0x8009F660-0x800A42C4 (packet D0523). The DYN_ functions are static members of
// DYN: they take no DYN* (the mangled names carry no `this`).
#include "LyN/lyn.h"                        // MTH_tt_Vector3, MTH_tt_Matrix44, MTH_M_VecCopy

struct MTH_tt_TrMatrix;
struct COB_tt_GameMaterial;
struct COB_tt_GameMaterialList;
struct K3D_geometric_Octree;
struct COB {
    static COB_tt_GameMaterial* pt_SearchGameMaterial(COB_tt_GameMaterialList* list, unsigned long id);
};
struct K3D_geometric {
    unsigned long GMatID(unsigned long a, unsigned long b, unsigned long c);
};
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* in);
void MTH_Matrix44Vec3Transform(MTH_tt_Vector3* out, const MTH_tt_Matrix44* m, const MTH_tt_Vector3* v);
void MTH_Vec3Add(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3MulEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
long MTH_b_Vec3Null(const MTH_tt_Vector3* v);

struct MTH_tt_TrMatrix;
struct OBJ {
    char* pt_GetMatrixOld();
    void SetMatrixTranslation(const MTH_tt_Vector3* t, unsigned long a, unsigned long b);
    void SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
};
extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);

struct DYN {
    static void ComputeSumOfForces(float f, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, MTH_tt_Vector3* out);
    static void ComputeSpeedAfterDt(float dt, const MTH_tt_Vector3* speed, float gain, const MTH_tt_Vector3* mass,
                                    const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, MTH_tt_Vector3* out,
                                    MTH_tt_TrMatrix* m, unsigned long flags);
    static void ComputePosAfterDt(float dt, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float gain,
                                  const MTH_tt_Vector3* c, const MTH_tt_Vector3* d, const MTH_tt_Vector3* e,
                                  MTH_tt_Vector3* out, MTH_tt_TrMatrix* m, unsigned long flags);
    static void ComputeInitialSpeedToReachAPointInTime(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float T,
                                                       const MTH_tt_Vector3* c, const MTH_tt_Vector3* d, float g,
                                                       MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, unsigned long flags);
    static long MinimumImpulseWithZ(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float T, const MTH_tt_Vector3* c,
                                    const MTH_tt_Vector3* d, float g, float* outScalar, MTH_tt_Vector3* outVec,
                                    const MTH_tt_TrMatrix* m, unsigned long flags);
    static long MinimumImpulse(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float T, const MTH_tt_Vector3* c,
                               const MTH_tt_Vector3* d, float* outScalar, MTH_tt_Vector3* outVec,
                               const MTH_tt_TrMatrix* m, unsigned long flags);
    static void CleanDyingCOBFromReportList();
    void ComputeRejection(MTH_tt_Vector3* lo, MTH_tt_Vector3* hi);
    void ZDMCollideOctreeNode(long a, COB* cob, K3D_geometric_Octree* oct, unsigned short idx, unsigned long* out);
    void ScaleVertexInTheEllipseWorld(MTH_tt_Vector3* out, MTH_tt_Vector3* scale);
    void ScaleVectorInTheEllipseWorld(MTH_tt_Vector3* out, MTH_tt_Vector3* scale);
};

extern "C" void fn_80015FD4(MTH_tt_Vector3* out, const MTH_tt_Vector3* in, float s);   // out = in * s
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);             // v = (x, y, z)
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);   // out = a - b
extern "C" double fn_802B844C(float x);                                                // exp

// ---- 0x8009F660: out = a * f + b (a NULL -> zero, b NULL -> skipped)
void DYN::ComputeSumOfForces(float f, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, MTH_tt_Vector3* out) {
    if (a != 0) {
        MTH_M_VecCopy(out, a);
        fn_80015FD4(out, out, f);
    } else {
        fn_80017540(out, 0.0f, 0.0f, 0.0f);
    }
    if (b != 0) {
        MTH_Vec3Add(out, out, b);
    }
}

// NONMATCHING: 92% stack-frame layout (target frame 0x130) and fp register allocation, logic verified
// ---- 0x8009F6E8: speed after dt under a force (gain-scaled), exponential damping per axis when mass != 0.
// flags bit 0 = do nothing, bit 1 = transform by the inverse of m (when m), bit 8 = write only the z component.
void DYN::ComputeSpeedAfterDt(float dt, const MTH_tt_Vector3* speed, float gain, const MTH_tt_Vector3* mass,
                              const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, MTH_tt_Vector3* out,
                              MTH_tt_TrMatrix* m, unsigned long flags) {
    MTH_tt_Vector3 tmp, rel, acc, fp, vnew, v, force;
    char inv[0x80];
    if ((flags & 1) == 0) {
        DYN::ComputeSumOfForces(gain, a, b, &force);
        bool useM = ((flags & 2) != 0) && (m != 0);
        if (useM) {
            MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, m);
            MTH_Matrix44Vec3Transform(&fp, (const MTH_tt_Matrix44*)(inv + 0x40), &force);
            MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)(inv + 0x40), speed);
        } else {
            MTH_M_VecCopy(&fp, &force);
            MTH_M_VecCopy(&v, speed);
        }
        acc.x = (0.0f != mass->x) ? fp.x / mass->x : 0.0f;
        acc.y = (0.0f != mass->y) ? fp.y / mass->y : 0.0f;
        acc.z = (0.0f != mass->z) ? fp.z / mass->z : 0.0f;
        fn_80010CE0(&rel, &acc, &v);
        if (0.0f != mass->x) {
            float e = (float)fn_802B844C(-mass->x * dt / gain);
            vnew.x = acc.x - rel.x * e;
        } else {
            vnew.x = dt * (fp.x / gain) + v.x;
        }
        if (0.0f != mass->y) {
            float e = (float)fn_802B844C(-mass->y * dt / gain);
            vnew.y = acc.y - rel.y * e;
        } else {
            vnew.y = dt * (fp.y / gain) + v.y;
        }
        if (0.0f != mass->z) {
            float e = (float)fn_802B844C(-mass->z * dt / gain);
            vnew.z = acc.z - rel.z * e;
        } else {
            vnew.z = dt * (fp.z / gain) + v.z;
        }
        if (useM) {
            if ((flags & 0x100) != 0) {
                MTH_Matrix44Vec3Transform(&tmp, (const MTH_tt_Matrix44*)((const char*)m + 0x40), &vnew);
                out->z = tmp.z;
            } else {
                MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)((const char*)m + 0x40), &vnew);
            }
        } else {
            if ((flags & 0x100) != 0) {
                out->z = vnew.z;
            } else {
                MTH_M_VecCopy(out, &vnew);
            }
        }
    }
}

// NONMATCHING: 78% frame layout and fp register allocation, logic verified
// ---- 0x8009F9AC: position after dt under a force. Axis terms are integrated closed-form (exp when mass != 0).
// flags bit 0 = out = a + b * dt, bit 1 = transform by the inverse of m (when m).
#define DYN_POS_AXIS(cc, fpc, vc, tvc, tfc)                                                     \
    if (cc != 0.0f) {                                                                           \
        float ex = (float)fn_802B844C(-cc * dt / gain);                                         \
        float acc = fpc * (1.0f / cc);                                                          \
        float rel = acc - vc;                                                                   \
        tvc = rel * ((gain * (ex - 1.0f)) / cc);                                                \
        tfc = fpc * (dt / cc);                                                                  \
    } else {                                                                                    \
        tvc = vc * dt;                                                                          \
        tfc = fpc * ((dt * dt) / (2.0f * gain));                                                \
    }
void DYN::ComputePosAfterDt(float dt, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float gain,
                            const MTH_tt_Vector3* c, const MTH_tt_Vector3* d, const MTH_tt_Vector3* e,
                            MTH_tt_Vector3* out, MTH_tt_TrMatrix* m, unsigned long flags) {
    MTH_M_VecCopy(out, a);
    if ((flags & 1) != 0) {
        MTH_tt_Vector3 tmp;
        tmp.x = b->x * dt;
        tmp.y = b->y * dt;
        tmp.z = b->z * dt;
        MTH_Vec3Add(out, out, &tmp);
        return;
    }
    MTH_tt_Vector3 force, fp, v, w, tv, tf, res;
    char inv[0x80];
    DYN::ComputeSumOfForces(gain, d, e, &force);
    bool useM = ((flags & 2) != 0) && (m != 0);
    if (useM) {
        MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, m);
        MTH_Matrix44Vec3Transform(&fp, (const MTH_tt_Matrix44*)(inv + 0x40), &force);
        MTH_Matrix44Vec3Transform(&v, (const MTH_tt_Matrix44*)(inv + 0x40), b);
        MTH_Matrix44Vec3Transform(&w, (const MTH_tt_Matrix44*)(inv + 0x40), a);
        MTH_Vec3Add(&w, &w, (const MTH_tt_Vector3*)(inv + 0x80));
    } else {
        MTH_M_VecCopy(&fp, &force);
        MTH_M_VecCopy(&v, b);
        MTH_M_VecCopy(&w, a);
    }
    DYN_POS_AXIS(c->x, fp.x, v.x, tv.x, tf.x)
    DYN_POS_AXIS(c->y, fp.y, v.y, tv.y, tf.y)
    DYN_POS_AXIS(c->z, fp.z, v.z, tv.z, tf.z)
    MTH_Vec3Add(&w, &w, &tf);
    MTH_Vec3Add(&w, &w, &tv);
    if (useM) {
        MTH_Matrix44Vec3Transform(&res, (const MTH_tt_Matrix44*)((const char*)m + 0x40), &w);
        MTH_Vec3Add(&res, &res, (const MTH_tt_Vector3*)((const char*)m + 0x80));
        MTH_M_VecCopy(out, &res);
    } else {
        MTH_M_VecCopy(out, &w);
    }
}
#undef DYN_POS_AXIS

// NONMATCHING: 70% frame layout and fp register allocation, logic verified
// ---- 0x8009FD74: initial speed that reaches the point b - a at time T under force d (gain g), axis-wise
// (exp-damped when mass c != 0). out == 0 -> nothing.
#define DYN_INITSPEED_AXIS(cc, ddc, dvc, resc)                                                  \
    if (cc != 0.0f) {                                                                           \
        float ex = (float)fn_802B844C(-cc * g / T);                                             \
        float em1 = ex - 1.0f;                                                                  \
        float tt = T * em1;                                                                     \
        float ta = ddc / cc;                                                                    \
        float tb = dvc * (-cc / tt);                                                            \
        float tc = ddc * (g / tt);                                                              \
        resc = tc + (ta + tb);                                                                  \
    } else {                                                                                    \
        float t2 = 2.0f * T;                                                                    \
        resc = dvc * (1.0f / g) - ddc * (g / t2);                                                        \
    }
void DYN::ComputeInitialSpeedToReachAPointInTime(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float T,
                                                 const MTH_tt_Vector3* c, const MTH_tt_Vector3* d, float g,
                                                 MTH_tt_Vector3* out, const MTH_tt_TrMatrix* m, unsigned long flags) {
    if (out == 0) {
        return;
    }
    MTH_tt_Vector3 dv, dd, res;
    char inv[0x80];
    fn_80010CE0(&dv, b, a);
    bool useM = ((flags & 2) != 0) && (m != 0);
    if (useM) {
        MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, m);
        MTH_Matrix44Vec3Transform(&dd, (const MTH_tt_Matrix44*)(inv + 0x40), d);
        MTH_tt_Vector3 t;
        MTH_Matrix44Vec3Transform(&t, (const MTH_tt_Matrix44*)(inv + 0x40), &dv);
        MTH_M_VecCopy(&dv, &t);
    } else {
        MTH_M_VecCopy(&dd, d);
    }
    DYN_INITSPEED_AXIS(c->x, dd.x, dv.x, res.x)
    DYN_INITSPEED_AXIS(c->y, dd.y, dv.y, res.y)
    DYN_INITSPEED_AXIS(c->z, dd.z, dv.z, res.z)
    if (useM) {
        MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)((const char*)m + 0x40), &res);
    } else {
        MTH_M_VecCopy(out, &res);
    }
}
#undef DYN_INITSPEED_AXIS

// NONMATCHING: 87% frame layout and register allocation of the two Newton loops, logic verified
// ---- 0x800A009C: solves the gain that reaches b with the z component constrained (Newton on exp), then the
// initial speed for it. d.z == 0 -> out = 0 and returns 1/2. Returns 0 on the solved path.
extern "C" float fn_80016250(float x);            // fabs
float f32_Sqrt(float x);                          // f32_Sqrt__Ff
long DYN::MinimumImpulseWithZ(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float T, const MTH_tt_Vector3* c,
                              const MTH_tt_Vector3* d, float g, float* outScalar, MTH_tt_Vector3* outVec,
                              const MTH_tt_TrMatrix* m, unsigned long flags) {
    if (d->z == 0.0f) {
        if (outScalar != 0) {
            *outScalar = 0.0f;
        }
        if (outVec != 0) {
            fn_80017540(outVec, 0.0f, 0.0f, 0.0f);
        }
        return (T != 0.0f) ? 2 : 1;
    }
    MTH_tt_Vector3 tmp, dd, dv, pa, pb, res;
    char inv[0x80];
    fn_80010CE0(&tmp, b, a);
    if (a->z <= b->z) {
        g += b->z - a->z;
    }
    bool useM = ((flags & 2) != 0) && (m != 0);
    if (useM) {
        MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, m);
        MTH_Matrix44Vec3Transform(&dd, (const MTH_tt_Matrix44*)(inv + 0x40), d);
        MTH_Matrix44Vec3Transform(&dv, (const MTH_tt_Matrix44*)(inv + 0x40), &tmp);
        MTH_Matrix44Vec3Transform(&pa, (const MTH_tt_Matrix44*)(inv + 0x40), a);
        MTH_Vec3Add(&pa, &pa, (const MTH_tt_Vector3*)(inv + 0x80));
        MTH_Matrix44Vec3Transform(&pb, (const MTH_tt_Matrix44*)(inv + 0x40), b);
        MTH_Vec3Add(&pb, &pb, (const MTH_tt_Vector3*)(inv + 0x80));
    } else {
        MTH_M_VecCopy(&dd, d);
        MTH_M_VecCopy(&dv, &tmp);
        MTH_M_VecCopy(&pa, a);
        MTH_M_VecCopy(&pb, b);
    }
    float ddz = dd.z;
    float cz = c->z;
    float v;
    if (cz != 0.0f) {
        float f28 = ddz / cz;
        float f23 = (-T * ddz) / (cz * cz);
        float f24 = (-ddz) / cz;
        float f22 = ((T * ddz) / (cz * cz)) - g;
        float r = 1000.0f;
        v = 0.5f;
        while (fn_80016250(r) > 0.1f) {
            float e = (float)fn_802B844C((cz * v) / T);
            r = f23 * e + (f28 * v + f22);
            if (fn_80016250(r) < 0.1f) {
                break;
            }
            float e2 = (float)fn_802B844C((cz * v) / T);
            v -= r / (f24 * e2 + f28);
        }
        float e1 = (float)fn_802B844C((cz * v) / T);
        float q25 = ddz / cz;
        float P = q25 - f28 * (1.0f - e1);
        float Q = pa.z - pb.z;
        float tz = T / cz;
        float f23b = tz * P;
        float f24b = Q - tz * P;
        float f22b = -P;
        float f28b = -cz;
        r = 1000.0f;
        v = 10.0f;
        while (fn_80016250(r) > 0.1f) {
            float e = (float)fn_802B844C((f28b * v) / T);
            r = f23b * e + (q25 * v + f24b);
            if (fn_80016250(r) < 0.1f) {
                break;
            }
            float e2 = (float)fn_802B844C((f28b * v) / T);
            v -= r / (f22b * e2 + q25);
        }
    } else {
        float s0 = f32_Sqrt((-2.0f * T * g) / ddz);
        float f22z = (-ddz * s0) / T;
        float t0 = ((2.0f * ddz) * (b->z - a->z)) / T;
        float s1 = f32_Sqrt(fn_80016250(f22z * f22z + t0));
        v = (T * (-f22z - s1)) / ddz;
    }
    MTH_tt_Vector3 solved;
    DYN::ComputeInitialSpeedToReachAPointInTime(a, b, T, c, d, v, &solved, m, flags);
    if (outScalar != 0) {
        *outScalar = v;
    }
    if (outVec != 0) {
        MTH_M_VecCopy(outVec, &solved);
    }
    return 0;
}

// NONMATCHING: 78% Newton solve on the same pattern as MinimumImpulseWithZ, logic verified (dead stack stores omitted)
// ---- 0x800A0524: 3D variant of MinimumImpulseWithZ (no z-offset of g, threshold 0.01, zero-cz path = sqrt of the
// magnitude ratio). Returns 0 on the solved path, 1/2 when d.z == 0.
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
long DYN::MinimumImpulse(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float T, const MTH_tt_Vector3* c,
                         const MTH_tt_Vector3* d, float* outScalar, MTH_tt_Vector3* outVec,
                         const MTH_tt_TrMatrix* m, unsigned long flags) {
    if (d->z == 0.0f) {
        if (outScalar != 0) {
            *outScalar = 0.0f;
        }
        if (outVec != 0) {
            fn_80017540(outVec, 0.0f, 0.0f, 0.0f);
        }
        return (T != 0.0f) ? 2 : 1;
    }
    MTH_tt_Vector3 tmp, dd, dv, pa, pb, res;
    char inv[0x80];
    fn_80010CE0(&tmp, b, a);
    bool useM = ((flags & 2) != 0) && (m != 0);
    if (useM) {
        MTH_TrMatrixInvert((MTH_tt_TrMatrix*)inv, m);
        MTH_Matrix44Vec3Transform(&dd, (const MTH_tt_Matrix44*)(inv + 0x40), d);
        MTH_Matrix44Vec3Transform(&dv, (const MTH_tt_Matrix44*)(inv + 0x40), &tmp);
        MTH_Matrix44Vec3Transform(&pa, (const MTH_tt_Matrix44*)(inv + 0x40), a);
        MTH_Vec3Add(&pa, &pa, (const MTH_tt_Vector3*)(inv + 0x80));
        MTH_Matrix44Vec3Transform(&pb, (const MTH_tt_Matrix44*)(inv + 0x40), b);
        MTH_Vec3Add(&pb, &pb, (const MTH_tt_Vector3*)(inv + 0x80));
    } else {
        MTH_M_VecCopy(&dd, d);
        MTH_M_VecCopy(&dv, &tmp);
        MTH_M_VecCopy(&pa, a);
        MTH_M_VecCopy(&pb, b);
    }
    float ddz = dd.z;
    float cz = c->z;
    float v;
    if (cz != 0.0f) {
        float f20 = cz / T;
        float f6 = ddz / T;
        float f9 = f6 * f6;
        float f3 = ddz / cz;
        float f1 = 2.0f * f3;
        float f3k = 2.0f * f20;
        float f2 = ((-cz) * dv.z) / T;
        float f8 = f1 * f6;
        float f7 = f1 * f2;
        float f0 = 2.0f * f2;
        float f6n = f0 * f6;
        float f30 = -f20;
        f1 = -2.0f * f8 - f20 * f7;
        f1 = f6n + f1;
        f0 = 2.0f * f9 + f30 * f8;
        float f25 = f3k * f9;
        float f26 = f3k * f6n + f0;
        float f27 = f3k * (f2 * f2) + f1;
        float s114 = f8 - f6n;
        float s110 = f26 - f20 * f27;
        float f24 = f20 * f7 + f8;
        float f23 = f20 * f8;
        float s10c = 2.0f * f25 - f20 * f26;
        float f28 = -2.0f * f9;
        float s108 = f30 * f25;
        float f22 = f23 - f3k * f24;
        float f21 = (-2.0f * f20) * f23;
        float r = 1000.0f;
        v = 0.5f;
        while (fn_80016250(r) > 0.01f) {
            float e = (float)fn_802B844C(f30 * v);
            float e2 = e * e;
            float p1 = f25 * v;
            r = e2 * (f23 * v + f24) + e * (v * p1 + (f26 * v + f27)) + (f28 * v + s114);
            if (fn_80016250(r) < 0.01f) {
                break;
            }
            float ee = (float)fn_802B844C(f30 * v);
            float ee2 = ee * ee;
            float dn = ee2 * (f21 * v + f22) + ee * ((s108 * v + s10c) * v + s110) + f28;
            v -= r / dn;
        }
    } else {
        float ldv = PSVECMag(&dv);
        float ldd = PSVECMag(&dd);
        v = f32_Sqrt(fn_80016250((-2.0f * T * ldv) / ldd));
    }
    DYN::ComputeInitialSpeedToReachAPointInTime(a, b, T, c, d, v, &res, m, flags);
    if (outScalar != 0) {
        *outScalar = v;
    }
    if (outVec != 0) {
        MTH_M_VecCopy(outVec, &res);
    }
    return 0;
}

// NONMATCHING: 80% stack-frame layout and register allocation, logic verified
// ---- 0x800A0A3C: per-frame update of the object's ellipse/contact vector at self+0x310 (friction-like damping
// of the contact velocity, plus a slide term when the contact is above the 0x318 threshold).
extern float lbl_8054DBB8;                  // frame step (runtime value)
extern MTH_tt_Vector3 lbl_80424200;         // up axis (0, 0, 1)
float MTH_f32_Vec3DotProduct(const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
void MTH_Vec3CrossProduct(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern "C" void fn_80033584(MTH_tt_Vector3* out, const MTH_tt_Vector3* in);
extern "C" void fn_800A0A3C(char* self, char* cob) {
    char* p = *(char**)(cob + 0xd8);
    float f30 = (p != 0) ? *(float*)(p + 0x40) : 1.0f;
    float f31 = (p != 0) ? *(float*)(p + 0x44) : 0.0f;
    unsigned long cf = *(unsigned long*)(cob + 0xd0);
    MTH_tt_Vector3 n38, t68, t5c, t50, t44, t2c, t20, t8, t14;
    if ((cf & 0x20000000) != 0) {
        MTH_M_VecCopy(&n38, (const MTH_tt_Vector3*)(cob + 0xb8));
    } else {
        MTH_M_VecCopy(&n38, (const MTH_tt_Vector3*)(cob + 0xac));
    }
    float f29 = PSVECMag((const MTH_tt_Vector3*)(self + 0x310));
    if ((cf & 1) == 0) {
        float d1 = PSVECMag((const MTH_tt_Vector3*)(self + 0x304));
        if (f29 > *(float*)(self + 0x2dc) || !(d1 <= *(float*)(self + 0x2e0))) {
            *(float*)(self + 0x2e8) = 0.0f;
        } else {
            float acc = *(float*)(self + 0x2e8) + lbl_8054DBB8;
            *(float*)(self + 0x2e8) = acc;
            if (acc > *(float*)(self + 0x2e4)) {
                *(float*)(self + 0x2e8) = *(float*)(self + 0x2e4);
            }
            f30 = f30 * ((*(float*)(self + 0x2e4) - *(float*)(self + 0x2e8)) / *(float*)(self + 0x2e4));
        }
    }
    float dot = MTH_f32_Vec3DotProduct(&n38, (const MTH_tt_Vector3*)(self + 0x310));
    if (-dot < 0.0f) {
        f31 = 1.0f;
    }
    fn_80015FD4(&t68, &n38, -dot);
    MTH_Vec3Add(&t5c, (const MTH_tt_Vector3*)(self + 0x310), &t68);
    fn_80015FD4(&t50, &t68, f31);
    fn_80015FD4(&t44, &t5c, f30);
    if (*(long*)(self + 0x2cc) == 0 && (cf & 1) != 0) {
        if (t44.z > 0.001 && t44.z > *(float*)(self + 0x318)) {
            MTH_Vec3CrossProduct(&t2c, &lbl_80424200, (const MTH_tt_Vector3*)(cob + 0xac));
            fn_80033584(&t2c, &t2c);
            MTH_Vec3CrossProduct(&t20, (const MTH_tt_Vector3*)(cob + 0xac), &t2c);
            if (t20.z < 0.0f) {
                t20.z = -t20.z;
                t20.x = -t20.x;
                t20.y = -t20.y;
            }
            float d2 = MTH_f32_Vec3DotProduct(&t44, &t20);
            fn_80015FD4(&t8, &t20, d2);
            fn_80010CE0(&t14, &t44, &t8);
            float k;
            if (t20.z > 0.001) {
                k = (*(float*)(self + 0x318) - t14.z) / t20.z;
            } else {
                k = *(float*)(self + 0x318);
            }
            fn_80015FD4(&t8, &t20, k);
            MTH_Vec3Add(&t44, &t14, &t8);
        }
    }
    MTH_Vec3Add((MTH_tt_Vector3*)(self + 0x310), &t50, &t44);
}

// NONMATCHING: 80% stack-frame layout and register allocation, branch structure follows the asm block by block
// ---- 0x800A0D10: per-frame update of one DYN object (speed/position step, contact window, record collision, matrix
// restore). Written from the asm with the original branch structure; stack slots are named by their use.
extern "C" char* fn_800A56C0(char* self, long a, long b, long* out1, float* out2);
extern "C" void fn_8010FF28(char* obj, void* m, long a, long b);
extern "C" void fn_801109FC(char* obj, long a, long b);
extern "C" void fn_8001B77C(void* v);
extern "C" void fn_8001594C(void* v);
void MTH_Vec3AddScaleEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b, float s);
extern long lbl_8054D148;
extern "C" void fn_800A0D10(char* self) {
    char* o = *(char**)(self + 0x18);
    char curM[0x90];
    char oldM[0x90];
    MTH_tt_Vector3 v88, v94, v7c, v40, v34, v28, v70, v58, v64, v4c, v10, v1c;
    long u8 = 0;
    float fc = 0.0f;
    char* sv28 = *(char**)(self + 0x28);
    char* sv34 = *(char**)(self + 0x34);
    char* sv2c = *(char**)(self + 0x2c);
    char* sv38 = *(char**)(self + 0x38);
    char* sv3c = *(char**)(self + 0x3c);
    char* sv40 = *(char**)(self + 0x40);
    unsigned long hasX = 0;
    char* x8 = *(char**)(o + 0x8);
    if (x8 != 0 && *(unsigned long*)(x8 + 0x4) != 0) {
        hasX = 1;
    }
    long r20 = 0, r21 = 0;
    unsigned long i = 0, k = 0, off = 0;
    char* r29 = 0;
    char* r30 = 0;
    char* cur = 0;
    char* old = 0;
    char* rec = 0;
    float f22 = 0, f23 = 0, f24 = 0, f25 = 0, f26 = 0, f27 = 0, f28 = 0, f29 = 0, f30 = 0, f31 = 0, dd = 0, dt = 0;
    *(unsigned long*)(self + 0x324) = 0;
    cur = fn_8006D108(o, 1, 1);
    if (curM != cur) {
        memcpy(curM, cur, 0x90);
    }
    old = ((OBJ*)o)->pt_GetMatrixOld();
    if (oldM != old) {
        memcpy(oldM, old, 0x90);
    }
    MTH_M_VecCopy(&v88, (const MTH_tt_Vector3*)(self + 0x310));
    r30 = fn_800A56C0(self, 1, 0, &u8, &fc);
    dt = lbl_8054DBB8;
    f31 = dt;
    cur = fn_8006D108(o, 1, 1);
    DYN::ComputeSpeedAfterDt(dt, &v88, *(float*)(self + 0x2d8), (const MTH_tt_Vector3*)(self + 0x2ec),
                             (const MTH_tt_Vector3*)(self + 0x2f8), (const MTH_tt_Vector3*)(self + 0x304),
                             (MTH_tt_Vector3*)(self + 0x310), (MTH_tt_TrMatrix*)cur, *(unsigned long*)(self + 0x31c));
    *(unsigned long*)(self + 0x31c) &= ~0x100ul;
    fn_8001B77C(self + 0x304);
    f31 = dt;
    f30 = 0.0f;
    f23 = 0.0f;
    f28 = 0.0f;
    f29 = 0.0f;
    f27 = 1.0f;
    f26 = 0.0f;
    f25 = 0.03f;
    f24 = 0.001f;
    f22 = 0.0f;
    i = 0;
    goto L_0EBC_check;

L_0EBC:
    if (i != 0) {
        goto L_1118;
    }
    {
        char* cur3 = fn_8006D108(o, 1, 1);
        char* r15 = cur3 + 0x80;
        char* cur4 = fn_8006D108(o, 1, 1);
        DYN::ComputePosAfterDt(f31, (const MTH_tt_Vector3*)r15, &v88, *(float*)(self + 0x2d8),
                               (const MTH_tt_Vector3*)(self + 0x2ec), (const MTH_tt_Vector3*)(self + 0x2f8),
                               (const MTH_tt_Vector3*)(self + 0x304), &v94, (MTH_tt_TrMatrix*)cur4,
                               *(unsigned long*)(self + 0x31c));
        ((OBJ*)o)->SetMatrixTranslation(&v94, 1, 1);
        old = ((OBJ*)o)->pt_GetMatrixOld();
        r15 = old + 0x80;
        cur = fn_8006D108(o, 1, 1);
        fn_80010CE0(&v7c, (const MTH_tt_Vector3*)(cur + 0x80), (const MTH_tt_Vector3*)r15);
        unsigned long fl = *(unsigned long*)(self + 0x31c);
        bool skip = ((fl & 0x20) == 0) || ((fl & 0x40) != 0) ||
                    (fn_80016250(*(float*)(self + 0x2f8)) <= f24 && fn_80016250(*(float*)(self + 0x2fc)) <= f24 &&
                     fn_80016250(*(float*)(self + 0x300)) <= f24);
        if (skip || u8 != 0 || r30 != 0) {
            goto L_10CC;
        }
        fn_80033584(&v40, (const MTH_tt_Vector3*)(self + 0x2f8));
        float d = MTH_f32_Vec3DotProduct(&v40, &v7c);
        if (d <= f23) {
            goto L_10B8;
        }
        fn_80015FD4(&v34, &v40, d);
        fn_80010CE0(&v28, &v7c, &v34);
        if (fn_80016250(v28.x) >= f24 || fn_80016250(v28.y) >= f24 || fn_80016250(v28.z) >= f24) {
            goto L_10B8;
        }
        *(unsigned long*)(self + 0x31c) |= 0x10;
        fn_801109FC(o, 1, 1);
        ((OBJ*)o)->SetMatrixTranslation((const MTH_tt_Vector3*)(curM + 0x80), 1, 1);
        fn_80017540((MTH_tt_Vector3*)(self + 0x310), 0.0f, 0.0f, 0.0f);
        *(char**)(self + 0x28) = sv28;
        *(char**)(self + 0x34) = sv34;
        *(char**)(self + 0x2c) = sv2c;
        *(char**)(self + 0x38) = sv38;
        *(char**)(self + 0x3c) = sv3c;
        *(char**)(self + 0x40) = sv40;
        DYN::CleanDyingCOBFromReportList();
        return;
    }
L_10B8:
L_10CC:
    *(unsigned long*)(self + 0x31c) &= ~0x30ul;
    if (hasX == 0) {
        goto L_115C;
    }
    MTH_M_VecCopy(&v88, (const MTH_tt_Vector3*)(self + 0x310));
    old = ((OBJ*)o)->pt_GetMatrixOld();
    MTH_M_VecCopy((MTH_tt_Vector3*)(old + 0x80), (const MTH_tt_Vector3*)(curM + 0x80));
    r21 = 1;
    goto L_147C;

L_1118:
    fn_80015FD4(&v7c, &v88, f31);
    cur = fn_8006D108(o, 1, 1);
    MTH_Vec3Add(&v94, &v7c, (const MTH_tt_Vector3*)(cur + 0x80));
    ((OBJ*)o)->SetMatrixTranslation(&v94, 1, 1);

L_115C:
    r20 = 0;
    k = 0;
    off = 0;
    goto L_1240;
L_116C:
    rec = *(char**)(self + 0x2b4) + off;
    if ((rec[1] & 2) != 0) {
        goto L_1238;
    }
    r20 = 1;
    old = ((OBJ*)o)->pt_GetMatrixOld();
    MTH_Matrix44Vec3Transform(&v64, (const MTH_tt_Matrix44*)old, (const MTH_tt_Vector3*)(rec + 4));
    MTH_Vec3Add(&v64, &v64, (const MTH_tt_Vector3*)(old + 0x80));
    cur = fn_8006D108(o, 1, 1);
    MTH_Matrix44Vec3Transform(&v58, (const MTH_tt_Matrix44*)cur, (const MTH_tt_Vector3*)(rec + 4));
    MTH_Vec3Add(&v58, &v58, (const MTH_tt_Vector3*)(cur + 0x80));
    fn_80010CE0(&v4c, &v58, &v64);
    f30 = PSVECMag(&v4c);
    if (f30 > 0.03f * dt) {
        goto L_1230;
    }
    if ((*(unsigned long*)(self + 0x31c) & 0x40) == 0) {
        goto L_1238;
    }
L_1230:
    r20 = 0;
    goto L_124C;
L_1238:
    k++;
    off += 0x28;
L_1240:
    if (k < *(unsigned long*)(self + 0x2b0)) {
        goto L_116C;
    }
L_124C:
    if (r20 == 0) {
        goto L_1294;
    }
    old = ((OBJ*)o)->pt_GetMatrixOld();
    ((OBJ*)o)->SetMatrix((const MTH_tt_TrMatrix*)old, 1, 1);
    if (*(unsigned long*)(self + 0x324) == 0) {
        fn_8010FF28(o, curM + 0x40, 1, 1);
    }
    goto L_148C;
L_1294:
    r30 = fn_800A56C0(self, 0, (long)i, &u8, &fc);
    if (u8 != 0) {
        goto L_148C;
    }
    if (r30 != 0) {
        goto L_1350;
    }
    if (hasX == 0) {
        goto L_148C;
    }
    if (r21 != 0 && i != 1) {
        goto L_148C;
    }
    if (i == 0) {
        goto L_148C;
    }
    old = ((OBJ*)o)->pt_GetMatrixOld();
    cur = fn_8006D108(o, 1, 1);
    fn_80010CE0(&v7c, (const MTH_tt_Vector3*)(cur + 0x80), (const MTH_tt_Vector3*)(old + 0x80));
    fn_80015FD4(&v7c, &v7c, 0.5f);
    old = ((OBJ*)o)->pt_GetMatrixOld();
    MTH_Vec3Add(&v94, &v7c, (const MTH_tt_Vector3*)(old + 0x80));
    ((OBJ*)o)->SetMatrixTranslation(&v94, 1, 1);
    goto L_148C;

L_1350:
    f22 = *(float*)(self + 0x318);
    if ((*(unsigned long*)(r30 + 0xd0) & 0x80000000ul) != 0) {
        goto L_141C;
    }
    if (f26 == f31) {
        goto L_141C;
    }
    r29 = r30;
    fn_80015FD4((MTH_tt_Vector3*)(self + 0x310), &v7c, 1.0f / f31);
    old = ((OBJ*)o)->pt_GetMatrixOld();
    {
        char* t_old = old + 0x80;
        cur = fn_8006D108(o, 1, 1);
        fn_80010CE0(&v70, (const MTH_tt_Vector3*)(cur + 0x80), (const MTH_tt_Vector3*)t_old);
    }
    dd = PSVECMag(&v70);
    if (dd != 0.0f && f30 != 0.0f) {
        f31 = f31 - f31 * (dd / f30);
    }
    MTH_M_VecCopy(&v88, (const MTH_tt_Vector3*)(self + 0x310));
L_13CC:
    fn_800A0A3C(self, r30);
    if (*(long*)(self + 0x2d0) != 0 && *(float*)(self + 0x318) > f29 && *(float*)(self + 0x318) > f22 &&
        (*(unsigned long*)(r30 + 0xd0) & 1) != 0) {
        *(float*)(self + 0x318) = f22;
    }
L_141C:
    MTH_M_VecCopy(&v88, (const MTH_tt_Vector3*)(self + 0x310));
    cur = fn_8006D108(o, 1, 1);
    old = ((OBJ*)o)->pt_GetMatrixOld();
    if (old != cur) {
        memcpy(old, cur, 0x90);
    }
    if (*(unsigned long*)(self + 0x324) == 0) {
        fn_8010FF28(o, curM + 0x40, 1, 1);
    }
L_147C:
    i++;
L_1480:
L_0EBC_check:
    if (i < *(unsigned char*)(self + 0x320)) {
        goto L_0EBC;
    }
L_148C:
    if (i != *(unsigned char*)(self + 0x320)) {
        goto L_1548;
    }
    if (r29 == 0) {
        *(unsigned long*)(self + 0x31c) |= 0x10000000ul;
        if (lbl_8054D148 != 0) {
            cur = fn_8006D108(o, 1, 1);
            if (cur != oldM) {
                memcpy(cur, oldM, 0x90);
            }
        } else {
            ((OBJ*)o)->SetMatrixTranslation((const MTH_tt_Vector3*)(oldM + 0x80), 1, 1);
        }
    } else if (r30 != r29) {
        if (lbl_8054D148 != 0) {
            cur = fn_8006D108(o, 1, 1);
            if (cur != r29 + 0x1c) {
                memcpy(cur, r29 + 0x1c, 0x90);
            }
        } else {
            ((OBJ*)o)->SetMatrixTranslation((const MTH_tt_Vector3*)(r29 + 0x9c), 1, 1);
        }
    }
L_1548:
    if ((*(unsigned long*)(self + 0x31c) & 0x80) == 0 && *(long*)(self + 0x2d4) == 0) {
        goto L_1620;
    }
    if (*(char**)(self + 0x24) == 0) {
        goto L_1620;
    }
    if (*(long*)(self + 0x3c) == -1) {
        goto L_1620;
    }
    fn_8001594C(&v1c);
    {
        long idx = *(long*)(self + 0x3c);
        while (idx != -1) {
            char* rec2 = *(char**)(self + 0x24) + idx * 0xe8;
            if ((*(unsigned long*)(rec2 + 0xd0) & 1) != 0) {
                if (*(long*)(self + 0x2d4) != 0) {
                    MTH_Vec3AddScaleEqual(&v1c, (const MTH_tt_Vector3*)(rec2 + 0xb8), 0.003f);
                } else {
                    MTH_Vec3AddScaleEqual(&v1c, (const MTH_tt_Vector3*)(rec2 + 0xb8), -0.003f);
                }
            }
            idx = *(long*)(rec2 + 0xe4);
        }
    }
    cur = fn_8006D108(o, 1, 1);
    MTH_Vec3Add(&v10, &v1c, (const MTH_tt_Vector3*)(cur + 0x80));
    ((OBJ*)o)->SetMatrixTranslation(&v10, 1, 1);
L_1620:
    old = ((OBJ*)o)->pt_GetMatrixOld();
    if (old != oldM) {
        memcpy(old, oldM, 0x90);
    }
}

// ---- 0x800A2000: 1 when all three components are zero (or -0)
long MTH_b_Vec3Null(const MTH_tt_Vector3* v) {
    long r = 0;
    const unsigned long* p = (const unsigned long*)v;
    if ((p[0] & 0x7fffffff) == 0) {
        if ((p[1] & 0x7fffffff) == 0) {
            if ((p[2] & 0x7fffffff) == 0) {
                r = 1;
            }
        }
    }
    return r;
}

// ---- 0x800A2040: self = DYN, cob = COB. Caches the object's matrices and inverts the two TrMatrix copies
struct MTH_tt_TrMatrix;
extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" void fn_80036CC0(void* a, const void* b);
extern "C" long fn_80036ED0(void* a);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
extern "C" void fn_800A2040(char* self, char* cob) {
    *(char**)(self + 0x44) = fn_8006D108(*(void**)(self + 0x18), 1, 1);
    *(char**)(self + 0x48) = ((OBJ*)*(char**)(self + 0x18))->pt_GetMatrixOld();
    char* src = fn_8006D108(*(void**)(cob + 0x18), 1, 1);
    if (self + 0x1d4 != src) {
        memcpy(self + 0x1d4, src, 0x90);
    }
    if (fn_80036ED0(self + 0x1d4) == 0) {
        *(unsigned long*)(self + 0x260) = *(unsigned long*)(self + 0x260) & ~1ul;
        fn_80036CC0(self + 0x1d4, self + 0x214);
    }
    MTH_TrMatrixInvert((MTH_tt_TrMatrix*)(self + 0xb4), (const MTH_tt_TrMatrix*)*(char**)(self + 0x44));
    MTH_TrMatrixInvert((MTH_tt_TrMatrix*)(self + 0x144), (const MTH_tt_TrMatrix*)(self + 0x1d4));
    *(char**)(self + 0xb0) = cob;
}

// ---- 0x800A27C0: lo = centre - r, hi = centre + r (centre at +0x64, r at +0x94)
void DYN::ComputeRejection(MTH_tt_Vector3* lo, MTH_tt_Vector3* hi) {
    const float* c = (const float*)((const char*)this + 0x64);
    float r = *(const float*)((const char*)this + 0x94);
    hi->x = c[0] + r;
    hi->y = c[1] + r;
    hi->z = c[2] + r;
    lo->x = c[0] - r;
    lo->y = c[1] - r;
    lo->z = c[2] - r;
}

// ---- 0x800A2810: out = (M1d4 * out + vec254) -> M0b4 -> * scale -> M(*+0x44) + vec80 -> M144 + vec1c4
void DYN::ScaleVertexInTheEllipseWorld(MTH_tt_Vector3* out, MTH_tt_Vector3* scale) {
    MTH_tt_Vector3 t1, t2;
    const char* self = (const char*)this;
    MTH_Matrix44Vec3Transform(&t1, (const MTH_tt_Matrix44*)(self + 0x1d4), out);
    MTH_Vec3Add(&t1, &t1, (const MTH_tt_Vector3*)(self + 0x254));
    MTH_Matrix44Vec3Transform(&t2, (const MTH_tt_Matrix44*)(self + 0xb4), &t1);
    MTH_Vec3Add(&t2, &t2, (const MTH_tt_Vector3*)(self + 0x134));
    MTH_Vec3MulEqual(&t2, scale);
    const char* m = *(const char* const*)(self + 0x44);
    MTH_Matrix44Vec3Transform(&t1, (const MTH_tt_Matrix44*)m, &t2);
    MTH_Vec3Add(&t1, &t1, (const MTH_tt_Vector3*)(m + 0x80));
    MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)(self + 0x144), &t1);
    MTH_Vec3Add(out, out, (const MTH_tt_Vector3*)(self + 0x1c4));
}

// ---- 0x800A28D0: a *= b, componentwise
void MTH_Vec3MulEqual(MTH_tt_Vector3* a, const MTH_tt_Vector3* b) {
    register MTH_tt_Vector3* _a = a;
    register const MTH_tt_Vector3* _b = b;
    asm {
        psq_l f2, 0(_a), 0, 0
        psq_l f3, 0(_b), 0, 0
        lfs f1, 8(_a)
        lfs f0, 8(_b)
        ps_mul f2, f2, f3
        fmuls f0, f1, f0
        psq_st f2, 0(_a), 0, 0
        stfs f0, 8(_a)
    }
}

// ---- 0x800A28F4: as ScaleVertexInTheEllipseWorld without the translation steps
void DYN::ScaleVectorInTheEllipseWorld(MTH_tt_Vector3* out, MTH_tt_Vector3* scale) {
    MTH_tt_Vector3 t1, t2;
    const char* self = (const char*)this;
    MTH_Matrix44Vec3Transform(&t1, (const MTH_tt_Matrix44*)(self + 0x1d4), out);
    MTH_Matrix44Vec3Transform(&t2, (const MTH_tt_Matrix44*)(self + 0xb4), &t1);
    MTH_Vec3MulEqual(&t2, scale);
    const char* m = *(const char* const*)(self + 0x44);
    MTH_Matrix44Vec3Transform(&t1, (const MTH_tt_Matrix44*)m, &t2);
    MTH_Matrix44Vec3Transform(out, (const MTH_tt_Matrix44*)(self + 0x144), &t1);
}

// NONMATCHING: 74% stack spill layout of the float reloads, logic verified
// ---- 0x800A30AC: float validity test on the bit pattern: not inf/NaN, not -0.0, not -2.0 (sentinels)
extern "C" long fn_800A30AC(float f) {
    long r4 = 1, r5 = 1, r6 = 1;
    float s0 = f, s1 = f, s2 = f;
    unsigned long w = *(unsigned long*)&s0;
    if ((w & 0x7f800000) != 0x7f800000) {
        w = *(unsigned long*)&s1;
        if (w + 0x40000000 != 0) {
            r6 = 0;
        }
    }
    if (r6 == 0) {
        w = *(unsigned long*)&s2;
        if ((w & 0x7f800000) != 0x7f800000) {
            r5 = 0;
        }
    }
    if (r5 == 0) {
        w = *(unsigned long*)&f;
        if (w + 0x80000000 != 0) {
            r4 = 0;
        }
    }
    return r4 == 0;
}

extern void* lbl_8054E178;                  // K3D render root: bitset of collided triangles at +0x898
extern "C" void fn_800A3834(void* self, long a, unsigned short mat, unsigned short shape, unsigned short t0,
                            unsigned short t1, unsigned short t2, const MTH_tt_Vector3* verts, MTH_tt_Vector3* lo,
                            MTH_tt_Vector3* hi, unsigned long* out, long obj);

// NONMATCHING: 81% stack-frame layout and register allocation of the loop, logic verified
// ---- 0x800A400C: walks the octree node's material lists, skips crossable materials (4-entry MRU cache of
// material ids), and collides each untested triangle once (bit set in the K3D bitset).
void DYN::ZDMCollideOctreeNode(long a, COB* cob, K3D_geometric_Octree* oct, unsigned short idx, unsigned long* out) {
    char* self = (char*)this;
    char* c = (char*)cob;
    if ((*(unsigned long*)(c + 0x40) & *(unsigned long*)(self + 0x2c8)) != 0) {
        return;
    }
    long ma[4];
    char* mb[4];
    MTH_tt_Vector3 hi, lo;
    char* r20 = 0;
    ma[0] = -1;
    ma[1] = -1;
    ma[2] = -1;
    ma[3] = -1;
    this->ComputeRejection(&lo, &hi);
    char* ent = *(char**)((char*)oct + 0x1c) + (unsigned long)idx * 12;
    unsigned short flags6 = *(unsigned short*)(ent + 6);
    char* list = *(char**)(ent + 8);
    unsigned long cnt = ((flags6 & 3) == 0) ? (unsigned short)(flags6 >> 2) : 0;
    char* end = list + cnt * 8;
    char* geo = *(char**)(c + 0x24);
    for (char* it = list; it < end; it += 8) {
        unsigned short mat = *(unsigned short*)it;
        char* rec = *(char**)(geo + 0x60) + (unsigned long)mat * 0x18;
        if (*(char**)(rec + 8) == 0) {
            continue;
        }
        unsigned long base = 0;
        for (unsigned long k = 0; k < mat; k++) {
            base += *(unsigned long*)(*(char**)(geo + 0x60) + k * 0x18);
        }
        if (*(char**)(rec + 0xc) == 0) {
            continue;
        }
        unsigned short n = *(unsigned short*)(it + 2);
        unsigned short* shp = *(unsigned short**)(it + 4);
        for (unsigned long j = 0; j < n; j++) {
            unsigned short shape = shp[j];
            bool doBlock = true;
            if (*(unsigned long*)(self + 0x2c8) != 0 && *(unsigned long*)(geo + 0x80) != 0) {
                unsigned long matid = ((K3D_geometric*)geo)->GMatID(0, mat, shape) & 0xffff;
                unsigned long k = 0;
                for (k = 0; k < 4; k++) {
                    if ((long)matid == ma[k]) {
                        r20 = mb[k];
                        break;
                    } else if (ma[k] == -1) {
                        break;
                    }
                }
                if (k == 4 || (long)matid != ma[k]) {
                    r20 = (char*)COB::pt_SearchGameMaterial(*(COB_tt_GameMaterialList**)(c + 0x34), matid);
                }
                if ((long)matid != ma[0]) {
                    ma[3] = ma[2];
                    mb[3] = mb[2];
                    ma[2] = ma[1];
                    mb[2] = mb[1];
                    ma[1] = ma[0];
                    mb[1] = mb[0];
                    ma[0] = (long)matid;
                    mb[0] = r20;
                }
                if (r20 != 0 && (*(unsigned long*)(r20 + 0x10) & *(unsigned long*)(self + 0x2c8)) != 0) {
                    doBlock = false;
                }
            }
            if (doBlock) {
                unsigned long bit = base + shape;
                unsigned long* bits = *(unsigned long**)((char*)lbl_8054E178 + 0x898);
                unsigned long mask = 1ul << (bit & 31);
                if ((bits[bit >> 5] & mask) == 0) {
                    bits[bit >> 5] |= mask;
                    unsigned short* tri = (unsigned short*)(*(char**)(rec + 8) + (unsigned long)shape * 12);
                    const MTH_tt_Vector3* verts = (const MTH_tt_Vector3*)(*(char**)(rec + 0xc) + (unsigned long)shape * 12);
                    long obj = *(long*)(*(char**)(c + 0x18) + 0x14);
                    fn_800A3834(self, a, mat, shape, tri[0], tri[1], tri[2], verts, &lo, &hi, out, obj);
                }
            }
        }
    }
}
