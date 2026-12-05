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

struct DYN {
    static void ComputeSumOfForces(float f, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, MTH_tt_Vector3* out);
    static void ComputeSpeedAfterDt(float dt, const MTH_tt_Vector3* speed, float gain, const MTH_tt_Vector3* mass,
                                    const MTH_tt_Vector3* a, const MTH_tt_Vector3* b, MTH_tt_Vector3* out,
                                    MTH_tt_TrMatrix* m, unsigned long flags);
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
struct OBJ {
    char* pt_GetMatrixOld();
};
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
