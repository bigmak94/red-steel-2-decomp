// SLib set instance (sound library), engine functions 0x801CDF2C-0x801CF26C, packet D0208.
// SLib_set_instance: vptr +0x00, SLib* +0x04, aux flag word +0x08, data (SLib_set_data*) +0x0C,
// vector +0xD8, routing mask +0x19C, child +0x230, child array +0x234, aux insert users +0x238..+0x2B4,
// selected child index +0x2B8 (-1 = none), float chance arrays +0x2C0 / +0x2C4, time-stamp list +0x2CC,
// section fields +0x2D4..+0x2DC, callback +0x2E0 / user +0x2E4.
// SLib_set_data: type (unsigned short) +0x04 (3 = valid), kind +0x10, count +0x14, children +0x18,
// records (stride 0x18, float at +0) +0x1C, inserts +0x4C, aux sends +0xCC.
#include "LyN/lyn.h"

class SLib_set_instance;
class SLib_instance;
struct SLib_aux_send { unsigned long w0; long w4; };
struct SLib_tt_Micro { char p0[4]; long id; };      // id at +4

// Sound-file data object (the children of a set's data): 0xC bytes of header, then the vptr (vptr at +0xC).
class SLib_wave;
struct SLib_file_obj_hdr {
    char p0[4];
    unsigned short type;                 // +0x04
    char p6[6];
};
class SLib_file_obj : public SLib_file_obj_hdr {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5();
    virtual SLib_wave* po_GetWave();     // vtable +0x20
};

struct SLib_set_data {
    char p0[4];
    unsigned short type;                 // +0x04
    char p6[0xA];
    long kind;                           // +0x10
    unsigned long count;                 // +0x14
    SLib_file_obj** children;            // +0x18
    char* records;                       // +0x1C, stride 0x18
    long n20;                            // +0x20
    long n24;                            // +0x24
    unsigned long mode28;                // +0x28 (loop count, 0xFFFFFFFF = infinite)
    char p2C[8];
    long index34;                        // +0x34
    char p38[0x14];
    void* inserts[0x20];                 // +0x4C
    void* aux[9];                        // +0xCC
    unsigned long f0;                    // +0xF0
};

// Virtual slot n sits at vtable offset 8 + 4*n in this engine.
class SLib_instance {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(float t);                       // +0x1C: time seek
    virtual unsigned long vf6(unsigned long p);      // +0x20: position / seek
    virtual float vf7();                             // +0x24: total time
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void* vf17();                            // +0x4C: wave object
    unsigned short type;                             // +0x04
    char p6[0xA];
    long kind10;                                     // +0x10
};

class SLib_wave {
public:
    float f32_GetTimeLength() const;
    char p0[0x44];
    unsigned long f44;                               // +0x44
    char p48[0x1C];
    unsigned long f64;                               // +0x64
};

class SLib_set_instance {
public:
    struct tt_TimeStamp { unsigned long start; unsigned long w4; unsigned long w8; tt_TimeStamp* next; };

    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13(SLib_instance* c);             // +0x3C: child-removed callback (gets the child)

    void SetCalcOffsetFunction(void (*fn)(MTH_tt_Vector3*, SLib_instance*, unsigned long, long, void*), void* user);
    void CalcOffset(MTH_tt_Vector3* out, long id, unsigned long n);
    long i_GetAuxSend(long idx, const SLib_aux_send* ov);
    long i_CalcDynAuxSend(const SLib_aux_send* aux);
    unsigned long u_GetSampleSeek(unsigned long p);
    void SetTimeSeek(float t);
    void ActivateInsert(unsigned long id, unsigned long p);
    void DeleteTimeStamp(tt_TimeStamp* ts);
    static void DestroyChildCallback(const SLib_instance* child, unsigned long user);
    void SetInstChance(unsigned long idx, float v) const;

    void* sl;                                        // +0x04
    unsigned long flags;                             // +0x08
    SLib_set_data* data;                             // +0x0C
    char p10[0xD8 - 0x10];
    MTH_tt_Vector3 vec;                              // +0xD8
    char pE4[0x19C - 0xE4];
    unsigned long routing;                           // +0x19C
    char p1A0[0x230 - 0x1A0];
    SLib_instance* child;                            // +0x230
    SLib_instance** children;                        // +0x234
    void* users[0x20];                               // +0x238
    unsigned long childIndex;                        // +0x2B8 (0xFFFFFFFF = none)
    char p2BC[4];
    float* chance;                                   // +0x2C0
    float* chance2;                                  // +0x2C4
    char p2C8[4];
    tt_TimeStamp* stamps;                            // +0x2CC
    char p2D0[4];
    short secKind;                                   // +0x2D4
    unsigned short secW6;                            // +0x2D6
    unsigned long secW8;                             // +0x2D8
    unsigned long secWC;                             // +0x2DC
    void (*calc)(MTH_tt_Vector3*, SLib_instance*, unsigned long, long, void*);   // +0x2E0
    void* calcUser;                                  // +0x2E4
};

// Engine / SDK helpers used by this packet (their real C++ names are kept).
extern "C" void b_Create__13SLib_instanceFP4SLibPC9SLib_file(void* self, void* sl, void* file);
extern "C" void Copy__13SLib_instanceFP13SLib_instance(void* self, void* src);
extern "C" void fn_801CB97C(void* self);
extern "C" void Activate__25SLib_insert_instance_userFUl(void* self, unsigned long p);
extern "C" unsigned long GetOutputFromRouting__4SLibFUl(void* sl, unsigned long mask);
extern "C" void* GetNextActiveMicro__4SLibFRl(void* sl, long* cursor);
extern "C" MTH_tt_Vector3* pt_GetMicroOrientation__4SLibFl(void* sl, long id);
extern "C" void SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(void* micro, float* w);
extern "C" long i_GetLevel__13SLib_aux_sendCFf(const SLib_aux_send* self, float d);
extern "C" float PSVECMag(const MTH_tt_Vector3* v);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" unsigned long u_GetPauseSensitivity__13SLib_instanceCFUl(const void* self, unsigned long v);
extern "C" long fn_801C9D64(void* a, unsigned long b, long c);
extern "C" void fn_80025884(void* p);
extern "C" void __register_global_object(void* obj, void* dtor, void* handle);
extern "C" void __dt__9TOOsarrayFv();
extern char lbl_804A807C[0x480];                     // engine heap
extern char lbl_804BFD60[0x58];                      // TOOsarray globals
extern void* lbl_8054E004;                           // global pointer to the SLib instance (routing at +0xA3C)

// 0x801CDF2C: the symbol is named `UpdateChainSection__17SLib_set_instanceFv` (no parameters), but the asm takes the
// set's child instance (SLib_instance*, = set->child at +0x230) in r4 and calls its vtable slot 6 (position, arg 1).
// All seven callers (audio_801D64B0.cpp) leave the child in r4 without setting it, so the real signature is
// UpdateChainSection(SLib_instance* child). It is defined here with its symbol name as an extern "C" function so
// the extra parameter does not change the symbol.
extern "C" void UpdateChainSection__17SLib_set_instanceFv(SLib_set_instance* self, SLib_instance* h) {
    SLib_set_data* d = (self->data->type == 3) ? self->data : 0;
    unsigned long now = h->vf6(1);
    SLib_set_instance::tt_TimeStamp* prev = 0;
    SLib_set_instance::tt_TimeStamp* cur = self->stamps;
    while (cur && now < cur->start) {
        prev = cur;
        cur = cur->next;
    }
    if (cur && now >= cur->start) {
        long k;
        if (d->mode28) {
            if (cur->w8 < (unsigned long)d->n20) k = 1;
            else if (cur->w8 <= (unsigned long)d->n24) k = 2;
            else k = 3;
        } else {
            k = 3;
        }
        self->secKind = (short)k;
        self->secW6 = (unsigned short)cur->w8;
        self->secW8 = cur->start;
        self->secWC = cur->w4;
        if (prev) prev->next = 0;

        float zero = 0.0f;
        while (cur) {
            if (self->chance2) self->chance2[cur->w8] = zero;
            SLib_set_instance::tt_TimeStamp* old = cur;
            cur = cur->next;
            self->DeleteTimeStamp(old);
        }
    }
}

// 0x801CE088: store the calc-offset callback and its user pointer.
void SLib_set_instance::SetCalcOffsetFunction(void (*fn)(MTH_tt_Vector3*, SLib_instance*, unsigned long, long, void*), void* user) {
    calc = fn;
    calcUser = user;
}

// 0x801CE094: calls the callback (tail call) or returns a zero offset.
void SLib_set_instance::CalcOffset(MTH_tt_Vector3* out, long id, unsigned long n) {
    if (calc) {
        calc(out, (SLib_instance*)this, n, id, calcUser);
        return;
    }
    out->z = 0.0f;
    out->y = 0.0f;
    out->x = 0.0f;
}

// 0x801CE0D8: aux send level for slot idx, optionally overridden by ov (flag bit 1 sets/clears bit idx in flags).
long SLib_set_instance::i_GetAuxSend(long idx, const SLib_aux_send* ov) {
    SLib_set_data* d = (data->type == 3) ? data : 0;
    void* base = d->aux[idx];
    if (!base) return -10000;
    const SLib_aux_send* b = (const SLib_aux_send*)base;
    if (ov && (ov->w0 & 1)) {
        long v;
        if (ov->w0 & 4) v = i_CalcDynAuxSend(ov);
        else v = ov->w4;
        if (ov->w0 & 2) flags = flags | (0x40000 >> idx);
        else flags = flags & ~(unsigned long)(0x40000 >> idx);
        return v;
    }
    long v;
    if (b->w0 & 4) {
        v = i_CalcDynAuxSend(b);
        if (ov) v += ov->w4;
    } else {
        v = b->w4;
        if (ov) v += ov->w4;
    }
    return v;
}

// 0x801CE1F4: level of the active micro sources, weighted by distance (routing mask at +0x19C).
// NONMATCHING: 98.8% logic verified block by block; callee-saved register allocation differs
// (micro / hoisted vector addresses and sumLW / the int-to-float magic constant are rotated)
long SLib_set_instance::i_CalcDynAuxSend(const SLib_aux_send* aux) {
    SLib_tt_Micro* micro;
    MTH_tt_Vector3 pos;
    MTH_tt_Vector3 p1;
    MTH_tt_Vector3 dv;
    float w;
    long cursor;
    float sumW;
    float sumLW;
    unsigned long mask;
    sumW = 0.0f;
    cursor = 0;
    sumLW = sumW;
    mask = GetOutputFromRouting__4SLibFUl(sl, routing);
    for (micro = (SLib_tt_Micro*)GetNextActiveMicro__4SLibFRl(sl, &cursor); micro; micro = (SLib_tt_Micro*)GetNextActiveMicro__4SLibFRl(sl, &cursor)) {
        if (mask & (1 << micro->id)) {
            float one, eps, zero;
            zero = 0.0f;
            eps = 0.00001f;
            one = 1.0f;
            w = zero;
            CalcOffset(&pos, micro->id, 0xFFFFFFFF);
            {
                register MTH_tt_Vector3* _a = &pos;
                register MTH_tt_Vector3* _d = &p1;
                register MTH_tt_Vector3* _b = &vec;
                register double b1, b0, a1, a0;
                asm {
                    psq_l a0, 0(_a), 0, 0
                    psq_l b0, 0(_b), 0, 0
                    psq_l a1, 8(_a), 1, 0
                    psq_l b1, 8(_b), 1, 0
                    ps_add b0, a0, b0
                    ps_add b1, a1, b1
                    psq_st b0, 0(_d), 0, 0
                    psq_st b1, 8(_d), 1, 0
                }
            }
            {
                register MTH_tt_Vector3* _d = &dv;
                register MTH_tt_Vector3* _a = &p1;
                register MTH_tt_Vector3* _b = pt_GetMicroOrientation__4SLibFl(sl, micro->id);
                register double a0, a1, b0, b1;
                asm {
                    psq_l a0, 0(_a), 0, 0
                    psq_l b0, 0(_b), 0, 0
                    psq_l a1, 8(_a), 1, 0
                    ps_sub a0, a0, b0
                    psq_st a0, 0(_d), 0, 0
                    psq_l b1, 8(_b), 1, 0
                    ps_sub b1, a1, b1
                    psq_st b1, 8(_d), 1, 0
                }
            }
            float mag = PSVECMag(&dv);
            if (mag < eps) w = 100000.0f;
            else w = one / mag;
            float lv = (float)i_GetLevel__13SLib_aux_sendCFf(aux, mag);
            SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(micro, &w);
            sumLW = lv * w + sumLW;
            sumW = sumW + w;
        }
    }
    if (sumW != 0.0f) {
        float r = sumLW / sumW;
        return (long)(0.5f + r);
    }
    return i_GetLevel__13SLib_aux_sendCFf(aux, 0.0f);
}

// 0x801CE420: copies the set (base instance, then the chance arrays of the destination count).
// NONMATCHING: 99.6% only the order of the two parameter copies (mr r30,r4 before mr r29,r3) differs
extern "C" void fn_801CE420(SLib_set_instance* self, SLib_set_instance* src) {
    SLib_set_data* d = (self->data->type == 3) ? self->data : 0;
    fn_801CB97C(self);
    b_Create__13SLib_instanceFP4SLibPC9SLib_file(self, src->sl, src->data);
    Copy__13SLib_instanceFP13SLib_instance(self, src);
    if (src->chance) {
        self->chance = (float*)fn_800404E8(lbl_804A807C, self->chance, d->count << 2);
        memcpy(self->chance, src->chance, d->count << 2);
    }
    if (self->chance2) {
        self->chance2 = (float*)fn_800404E8(lbl_804A807C, self->chance2, d->count << 2);
        memcpy(self->chance2, src->chance2, d->count << 2);
    }
}

extern "C" unsigned long fn_801CF12C(SLib_set_instance* self);
extern "C" float fn_80016250(float x);

// 0x801CE4F4: wave object of the active child (vcall slot 17), or 0 (R4: SLib_set_instance::po_GetWAV).
extern "C" void* fn_801CE4F4(SLib_set_instance* self) {
    SLib_set_data* d = (self->data->type == 3) ? self->data : 0;
    switch (d->kind) {
    case 0: case 1: case 7:
        if (self->child) return self->child->vf17();
        return 0;
    case 2: case 3: case 8:
        if (self->child) return self->child->vf17();
        return 0;
    case 4:
        if (self->children) {
            unsigned long off, i;
            i = 0;
            off = 0;
            while (i < fn_801CF12C(self)) {
                SLib_instance* c = *(SLib_instance**)((char*)self->children + off);
                if (c) return c->vf17();
                i++;
                off += 4;
            }
        }
        return 0;
    case 5: case 6:
        if (self->child) return self->child->vf17();
        return 0;
    default:
        return 0;
    }
}

// 0x801CE648: sample position seek query.
unsigned long SLib_set_instance::u_GetSampleSeek(unsigned long p) {
    SLib_set_data* d = (data->type == 3) ? data : 0;
    switch (d->kind) {
    case 0: case 1: case 7:
        if (child) {
            unsigned long r = child->vf6(p);
            if (child->kind10 != 0 && p == 0) {
                SLib_wave* w = (SLib_wave*)child->vf17();
                r = r % w->f64;
            }
            return r;
        }
        return 0;
    case 2: case 3: case 8:
        if (child) return child->vf6(p);
        return 0;
    case 4:
        if (children) {
            unsigned long off, i;
            i = 0;
            off = 0;
            while (i < fn_801CF12C(this)) {
                SLib_instance* c = *(SLib_instance**)((char*)children + off);
                if (c) return c->vf6(1);
                i++;
                off += 4;
            }
        }
        return 0;
    case 5: case 6:
        if (child) return child->vf6(1);
        return 0;
    default:
        return 0;
    }
}

// 0x801CE7F4: time seek on the active child (or on every child for kind 4).
void SLib_set_instance::SetTimeSeek(float t) {
    SLib_set_data* d = (data->type == 3) ? data : 0;
    switch (d->kind) {
    case 0: case 1:
        if (child) child->vf5(t);
        break;
    case 7:
        if (child) child->vf5(t);
        break;
    case 2: case 3: case 8:
        if (child) child->vf5(t);
        break;
    case 4:
        if (children) {
            unsigned long off, i;
            i = 0;
            off = 0;
            while (i < fn_801CF12C(this)) {
                SLib_instance* c = *(SLib_instance**)((char*)children + off);
                if (c) c->vf5(t);
                i++;
                off += 4;
            }
        }
        break;
    case 5: case 6:
        if (child) child->vf5(t);
        break;
    }
}

// 0x801CE960: activates the aux-insert user object whose id matches (id + 8).
// NONMATCHING: 99.0% d and want are in swapped saved registers (r29/r30)
void SLib_set_instance::ActivateInsert(unsigned long id, unsigned long p) {
    SLib_set_data* d = (data->type == 3) ? data : 0;
    if (!d) return;
    unsigned long want = id + 8;
    if (want > 0x17) return;
    unsigned long i = 0;
    while (i < 0x20) {
        void* ins = d->inserts[i];
        if (!ins) return;
        if (want == ((unsigned short*)ins)[3]) {
            if (users[i]) Activate__25SLib_insert_instance_userFUl(users[i], p);
        }
        i++;
    }
}

// 0x801CEA04: total time of the set (R4: SLib_set_instance::f_GetTotalTime). Kinds 0/1/7: the active child's
// time, else the wave length of the selected (or default) data child; kinds 3/6 and 2/5/8: sum of the children's
// wave lengths (or their record length when the slot is empty), the loop section [n20, n24) repeated mode28
// (kinds 3/6) or mode28 + 1 (kinds 2/5/8) times, -1 = infinite; kind 4: longest child time, -1 if any is infinite.
extern "C" float fn_801CEA04(SLib_set_instance* self) {
    SLib_set_data* d = (self->data->type == 3) ? self->data : 0;
    float acc;
    unsigned long i, j;
    if (!d) return 0.0f;
    switch (d->kind) {
    case 0: case 7: {
        if (self->child) return self->child->vf7();
        SLib_wave* w;
        if (self->childIndex != 0xFFFFFFFF) w = d->children[self->childIndex]->po_GetWave();
        else w = d->children[d->index34]->po_GetWave();
        if (w) return w->f32_GetTimeLength();
        return 0.0f;
    }
    case 1: {
        if (self->child) return self->child->vf7();
        SLib_wave* w;
        if (self->childIndex != 0xFFFFFFFF) w = d->children[self->childIndex]->po_GetWave();
        else w = d->children[d->index34]->po_GetWave();
        if (w) return w->f32_GetTimeLength();
        return 0.0f;
    }
    case 3: case 6: {
        acc = 0.0f;
        if (d->mode28 == 0) {
            for (i = 0; i < d->count; i++) {
                SLib_file_obj* c = d->children[i];
                if (c) acc += c->po_GetWave()->f32_GetTimeLength();
                else acc += *(float*)(d->records + i * 0x18);
            }
            return acc;
        }
        if (d->mode28 == 0xFFFFFFFF) return -1.0f;
        for (j = 0; j < d->n20; j++) {
            SLib_file_obj* c = d->children[j];
            if (c) acc += c->po_GetWave()->f32_GetTimeLength();
            else acc += *(float*)(d->records + j * 0x18);
        }
        for (i = d->n20; i < d->n24; i++) {
            SLib_file_obj* c = d->children[i];
            if (c) acc += (float)d->mode28 * c->po_GetWave()->f32_GetTimeLength();
            else acc += (float)d->mode28 * *(float*)(d->records + i * 0x18);
        }
        for (; i < d->count; i++) {
            SLib_file_obj* c = d->children[i];
            if (c) acc += c->po_GetWave()->f32_GetTimeLength();
            else acc += *(float*)(d->records + i * 0x18);
        }
        return acc;
    }
    case 2: case 5: case 8: {
        acc = 0.0f;
        if (d->mode28 == 0) {
            for (i = 0; i < d->count; i++) {
                SLib_file_obj* c = d->children[i];
                if (c) acc += c->po_GetWave()->f32_GetTimeLength();
                else acc += *(float*)(d->records + i * 0x18);
            }
            return acc;
        }
        if (d->mode28 == 0xFFFFFFFF) return -1.0f;
        for (i = 0; i < d->n20; i++) {
            SLib_file_obj* c = d->children[i];
            if (c) acc += c->po_GetWave()->f32_GetTimeLength();
            else acc += *(float*)(d->records + i * 0x18);
        }
        for (j = d->n20; j < d->n24; j++) {
            SLib_file_obj* c = d->children[j];
            if (c) acc += (float)(d->mode28 + 1) * c->po_GetWave()->f32_GetTimeLength();
            else acc += (float)(d->mode28 + 1) * *(float*)(d->records + j * 0x18);
        }
        for (; j < d->count; j++) {
            SLib_file_obj* c = d->children[j];
            if (c) acc += c->po_GetWave()->f32_GetTimeLength();
            else acc += *(float*)(d->records + j * 0x18);
        }
        return acc;
    }
    case 4: {
        acc = 0.0f;
        if (self->children) {
            for (i = 0; i < fn_801CF12C(self); i++) {
                SLib_instance* c = self->children[i];
                if (c) {
                    float t = c->vf7();
                    if (fn_80016250(t - -1.0f) < 0.0000001f) return -1.0f;
                    acc = (float)__fsel(acc - t, acc, t);
                }
            }
        }
        return acc;
    }
    default:
        return 0.0f;
    }
}

// 0x801CF030: wave time length = (f64 / f44) as floats.
float SLib_wave::f32_GetTimeLength() const {
    float n = (float)f64;
    float d = (float)f44;
    return n / d;
}

// 0x801CF070: static destroy callback of a child (user = the set that holds it): calls the set's
// child-removed virtual (slot 13) with the child and clears the slot.
void SLib_set_instance::DestroyChildCallback(const SLib_instance* child, unsigned long user) {
    SLib_set_instance* p = (SLib_set_instance*)user;
    for (unsigned long i = 0; i < fn_801CF12C(p); i++) {
        if (p->children[i] && p->children[i] == child) {
            p->vf13(p->children[i]);
            p->children[i] = 0;
        }
    }
}

// 0x801CF0F8: chance value of child idx (ignored past the set count).
void SLib_set_instance::SetInstChance(unsigned long idx, float v) const {
    SLib_set_data* d = (data->type == 3) ? data : 0;
    if (idx >= d->count) return;
    chance[idx] = v;
}

// 0x801CF12C: child count of a set (0 when the data is not a set).
extern "C" unsigned long fn_801CF12C(SLib_set_instance* self) {
    SLib_set_data* d = (self->data->type == 3) ? self->data : 0;
    return d->count;
}

// 0x801CF14C: 0x10 when the routing lookup succeeds and some child has type 2, else 0.
// The sensitivity argument is an added parameter (the caller leaves r4 untouched; the symbol is extern "C").
extern "C" unsigned long fn_801CF14C(SLib_set_instance* self, unsigned long sens) {
    SLib_set_data* d;
    long found;
    unsigned long ret = u_GetPauseSensitivity__13SLib_instanceCFUl(self, sens);
    if (ret == 0x10) {
        found = 1;
        d = (self->data->type == 3) ? self->data : 0;
        void* routingObj = *(void**)((char*)lbl_8054E004 + 0xA3C);
        if (fn_801C9D64(routingObj, d->f0, 10)) {
            unsigned long n = d->count;
            unsigned long i = 0;
            while (i < n) {
                SLib_file_obj* c = d->children[i];
                if (c && c->type == 2) {
                    found = 0;
                    break;
                }
                i++;
            }
        }
        if (found) ret = 0;
    }
    return ret;
}

// 0x801CF20C: static initialisers of two TOOsarray globals.
// NONMATCHING: 92.5% the target addresses the chain node as `addi r5,r30,0` (pooled unit base); needs the real globals
extern "C" void fn_801CF20C() {
    fn_80025884(lbl_804BFD60 + 0xC);
    __register_global_object(lbl_804BFD60 + 0xC, (void*)__dt__9TOOsarrayFv, lbl_804BFD60);
    fn_80025884(lbl_804BFD60 + 0x34);
    __register_global_object(lbl_804BFD60 + 0x34, (void*)__dt__9TOOsarrayFv, lbl_804BFD60 + 0x28);
}
