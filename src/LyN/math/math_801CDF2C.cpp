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

struct SLib_set_data {
    char p0[4];
    unsigned short type;                 // +0x04
    char p6[0xA];
    long kind;                           // +0x10
    unsigned long count;                 // +0x14
    SLib_instance** children;            // +0x18
    char* records;                       // +0x1C, stride 0x18
    long n20;                            // +0x20
    long n24;                            // +0x24
    long mode28;                         // +0x28
    char p2C[8];
    long index34;                        // +0x34
    char p38[0x14];
    void* inserts[0x10];                 // +0x4C
    void* aux[9];                        // +0xCC
    char pF0[4];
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
    virtual void vf13();                             // +0x3C: child-removed callback

    void UpdateChainSection();
    void SetCalcOffsetFunction(void (*fn)(MTH_tt_Vector3*, SLib_instance*, unsigned long, long, void*), void* user);
    void CalcOffset(MTH_tt_Vector3* out, long id, unsigned long n);
    long i_GetAuxSend(long idx, const SLib_aux_send* ov);
    long i_CalcDynAuxSend(const SLib_aux_send* aux);
    unsigned long u_GetSampleSeek(unsigned long p);
    void SetTimeSeek(float t);
    void ActivateInsert(unsigned long id, unsigned long p);
    void DeleteTimeStamp(tt_TimeStamp* ts);
    void DestroyChildCallback(const SLib_instance* parent, unsigned long unused);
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
    long childIndex;                                 // +0x2B8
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

// 0x801CDF2C: argument-less symbol, but the asm uses r4 as the object for its vcall (slot 6, arg 1) and never
// sets r4. The object is read from the SLib global lbl_8054E004 here. Logic follows the asm.
// NONMATCHING: 93% r4 input replaced by the global, block order and the sign of the time compare
void SLib_set_instance::UpdateChainSection() {
    SLib_set_data* d = (data->type == 3) ? data : 0;
    SLib_instance* obj = (SLib_instance*)lbl_8054E004;
    unsigned long now = obj->vf6(1);
    tt_TimeStamp* prev = 0;
    tt_TimeStamp* cur = stamps;
    while (cur && now < cur->start) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur || now < cur->start) return;

    unsigned long u = cur->w8;
    long k;
    if (d->mode28) {
        if (u < (unsigned long)d->n20) k = 1;
        else if (u > (unsigned long)d->n24) k = 3;
        else k = 2;
    } else {
        k = 3;
    }
    secKind = (short)k;
    secW6 = (unsigned short)cur->w8;
    secW8 = cur->start;
    secWC = cur->w4;
    if (prev) prev->next = 0;

    float zero = 0.0f;
    while (cur) {
        if (chance2) chance2[cur->w8] = zero;
        tt_TimeStamp* old = cur;
        cur = cur->next;
        DeleteTimeStamp(old);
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
// NONMATCHING: 97% register and block layout differ from the asm (logic checked)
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
        else flags = flags & ~(0x40000 >> idx);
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
// NONMATCHING: 67% paired-single vector math of the asm is written as scalar float code; weights and order follow the asm
long SLib_set_instance::i_CalcDynAuxSend(const SLib_aux_send* aux) {
    float sumW = 0.0f;
    float sumLW = 0.0f;
    unsigned long mask = GetOutputFromRouting__4SLibFUl(sl, routing);
    long cursor = 0;
    SLib_tt_Micro* micro = (SLib_tt_Micro*)GetNextActiveMicro__4SLibFRl(sl, &cursor);
    while (micro) {
        if (mask & (1 << micro->id)) {
            float w = 0.0f;
            MTH_tt_Vector3 pos;
            CalcOffset(&pos, micro->id, 0xFFFFFFFF);
            MTH_tt_Vector3 p1;
            p1.x = pos.x + vec.x;
            p1.y = pos.y + vec.y;
            p1.z = pos.z + vec.z;
            MTH_tt_Vector3* o = pt_GetMicroOrientation__4SLibFl(sl, micro->id);
            MTH_tt_Vector3 dv;
            dv.x = p1.x - o->x;
            dv.y = p1.y - o->y;
            dv.z = p1.z - o->z;
            float mag = PSVECMag(&dv);
            w = (mag >= 0.00001f) ? 1.0f / mag : 100000.0f;
            long level = i_GetLevel__13SLib_aux_sendCFf(aux, mag);
            float lv = (float)level;
            SLib_ApplyMicroBalance__FP13SLib_tt_MicroRf(micro, &w);
            sumLW = lv * w + sumLW;
            sumW = sumW + w;
        }
        micro = (SLib_tt_Micro*)GetNextActiveMicro__4SLibFRl(sl, &cursor);
    }
    if (sumW != 0.0f) {
        float r = sumLW / sumW;
        return (long)(0.5f + r);
    }
    return i_GetLevel__13SLib_aux_sendCFf(aux, 0.0f);
}

// 0x801CE420: copies the set (base instance, then the chance arrays of the destination count).
// NONMATCHING: 99% register allocation differs from the asm (logic checked)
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

// 0x801CE4F4: wave object of the active child (vcall slot 17), or 0.
// NONMATCHING: 65% the kind switch is written as one block; the asm has one block per kind group
extern "C" void* fn_801CE4F4(SLib_set_instance* self) {
    SLib_set_data* d = (self->data->type == 3) ? self->data : 0;
    switch (d->kind) {
    case 4:
        if (self->children) {
            unsigned long i = 0, off = 0;
            while (i < fn_801CF12C(self)) {
                SLib_instance* c = *(SLib_instance**)((char*)self->children + off);
                if (c) return c->vf17();
                i++;
                off += 4;
            }
        }
        return 0;
    case 0: case 1: case 2: case 3: case 5: case 6: case 7: case 8:
        if (self->child) return self->child->vf17();
        return 0;
    default:
        return 0;
    }
}

// 0x801CE648: sample position seek query.
// NONMATCHING: 6% logic checked against the asm; the case blocks and register layout differ
unsigned long SLib_set_instance::u_GetSampleSeek(unsigned long p) {
    SLib_set_data* d = (data->type == 3) ? data : 0;
    switch (d->kind) {
    case 4:
        if (children) {
            unsigned long i = 0, off = 0;
            while (i < fn_801CF12C(this)) {
                SLib_instance* c = *(SLib_instance**)((char*)children + off);
                if (c) return c->vf6(1);
                i++;
                off += 4;
            }
        }
        return 0;
    case 2: case 3: case 8:
        if (child) return child->vf6(p);
        return 0;
    case 5: case 6:
        if (child) return child->vf6(1);
        return 0;
    case 0: case 1: case 7: {
        SLib_instance* c = child;
        if (!c) return 0;
        unsigned long r = c->vf6(p);
        if (c->kind10 == 0 || p != 0) return r;
        SLib_wave* w = (SLib_wave*)c->vf17();
        return r % w->f64;
    }
    default:
        return 0;
    }
}

// 0x801CE7F4: time seek on the active child (or on every child for kind 4).
// NONMATCHING: 60% logic follows the asm; the case blocks are merged where the asm has one call per block
void SLib_set_instance::SetTimeSeek(float t) {
    SLib_set_data* d = (data->type == 3) ? data : 0;
    switch (d->kind) {
    case 4:
        if (children) {
            unsigned long i = 0, off = 0;
            while (i < (unsigned long)fn_801CF12C(this)) {
                SLib_instance* c = *(SLib_instance**)((char*)children + off);
                if (c) c->vf5(t);
                i++;
                off += 4;
            }
        }
        break;
    case 0: case 1: case 2: case 3: case 5: case 6: case 7: case 8:
        if (child) child->vf5(t);
        break;
    default:
        break;
    }
}

// 0x801CE960: activates the aux-insert user object whose id matches (id + 8).
// NONMATCHING: 94% block layout differs from the asm (logic checked)
void SLib_set_instance::ActivateInsert(unsigned long id, unsigned long p) {
    SLib_set_data* d = (data->type == 3) ? data : 0;
    unsigned long want = id + 8;
    if (!d) return;
    if (want > 0x17) return;
    unsigned long i = 0;
    while (i < 0x20) {
        void* ins = d->inserts[i];
        if (!ins) return;
        if (((unsigned short*)ins)[3] == want) {
            if (users[i]) Activate__25SLib_insert_instance_userFUl(users[i], p);
        }
        i++;
    }
}

// Calls the object at child+0xC through its slot 6 with the child as this (the asm reads the vtable of
// the object at +0xC and calls it with r3 = child). Returns the wave object.
static void* SLib_child_wave(SLib_instance* c) {
    typedef void* (*GetWaveFn)(SLib_instance*);
    void* obj = *(void**)((char*)c + 0xC);
    GetWaveFn f = *(GetWaveFn*)(*(char**)obj + 0x20);
    return f(c);
}

// Length of one child (wave) or the stored record float when the child slot is empty.
static float SLib_child_len(SLib_instance* c) {
    return ((SLib_wave*)SLib_child_wave(c))->f32_GetTimeLength();
}

// 0x801CEA04: total time of the set. Logic follows every switch case of the asm; the block layout does not.
// Total time of the set: by kind, the active child's time, or a sum over the children and their records.
// NONMATCHING: 41% the wave access is a raw vtable call emulated through SLib_child_wave; blocks and registers differ
extern "C" float fn_801CEA04(SLib_set_instance* self) {
    SLib_set_data* d = (self->data->type == 3) ? self->data : 0;
    if (!d) return 0.0f;
    switch (d->kind) {
    case 0: case 1: case 7: {
        SLib_instance* c = self->child;
        if (c) return c->vf7();
        long idx = self->childIndex;
        if (idx == -1) idx = d->index34;
        c = d->children[idx];
        void* w = SLib_child_wave(c);
        if (w) return ((SLib_wave*)w)->f32_GetTimeLength();
        return 0.0f;
    }
    case 4: {
        if (!self->children) return 0.0f;
        float acc = 0.0f;
        unsigned long i = 0, off = 0;
        while (i < fn_801CF12C(self)) {
            SLib_instance* c = *(SLib_instance**)((char*)self->children + off);
            if (c) {
                float t = c->vf7();
                if (fn_80016250(t - (-1.0f)) < 0.0000001f) return -1.0f;
                acc = (acc - t >= 0.0f) ? acc : t;
            }
            i++;
            off += 4;
        }
        return acc;
    }
    case 2: case 3: case 5: case 6: case 8: {
        long m = d->mode28;
        float acc = 0.0f;
        unsigned long i = 0, off = 0;
        if (m == 0) {
            while (i < d->count) {
                SLib_instance* c = d->children[i];
                if (c) acc = acc + SLib_child_len(c);
                else acc = acc + *(float*)(d->records + i * 0x18);
                i++;
            }
            return acc;
        }
        if (m == -1) return -1.0f;
        long plus = (d->kind == 2 || d->kind == 5 || d->kind == 8) ? 1 : 0;
        float mult = (float)(unsigned long)(m + plus);
        for (i = 0; i < d->n20; i++) {
            SLib_instance* c = d->children[i];
            if (c) acc = acc + SLib_child_len(c);
            else acc = acc + *(float*)(d->records + i * 0x18);
        }
        for (i = d->n20; i < (unsigned long)d->n24; i++) {
            SLib_instance* c = d->children[i];
            if (c) acc = acc + mult * SLib_child_len(c);
            else acc = acc + mult * *(float*)(d->records + i * 0x18);
        }
        for (i = d->n24; i < d->count; i++) {
            SLib_instance* c = d->children[i];
            if (c) acc = acc + SLib_child_len(c);
            else acc = acc + *(float*)(d->records + i * 0x18);
        }
        return acc;
    }
    default:
        return 0.0f;
    }
}

// 0x801CF030: wave time length = (f64 / f44) as floats.
// NONMATCHING: 98% instruction scheduling differs from the asm (logic checked)
float SLib_wave::f32_GetTimeLength() const {
    return (float)f64 / (float)f44;
}

// 0x801CF070: a child is being destroyed. Clears the parent slot (parent is the set that holds 'this') and
// calls the parent's removed-callback (vslot 13).
// NONMATCHING: 96% block layout differs from the asm (logic checked)
void SLib_set_instance::DestroyChildCallback(const SLib_instance* parent, unsigned long unused) {
    SLib_set_instance* p = (SLib_set_instance*)parent;
    unsigned long i = 0, off = 0;
    while (i < fn_801CF12C(p)) {
        SLib_instance* c = *(SLib_instance**)((char*)p->children + off);
        if (c && c == (SLib_instance*)this) {
            p->vf13();
            *(SLib_instance**)((char*)p->children + off) = 0;
        }
        i++;
        off += 4;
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
// NONMATCHING: 99% register allocation differs from the asm; the sensitivity argument is an added parameter (r4 is not set by the symbol's void signature)
extern "C" unsigned long fn_801CF14C(SLib_set_instance* self, unsigned long sens) {
    unsigned long r = u_GetPauseSensitivity__13SLib_instanceCFUl(self, sens);
    unsigned long ret = r;
    if (r == 0x10) {
        long found = 1;
        SLib_set_data* d = (self->data->type == 3) ? self->data : 0;
        void* routingObj = *(void**)((char*)lbl_8054E004 + 0xA3C);
        if (fn_801C9D64(routingObj, d->f0, 10)) {
            unsigned long n = d->count;
            unsigned long i = 0;
            while (i < n) {
                SLib_instance* c = d->children[i];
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
// NONMATCHING: 92% global address materialisation differs from the asm (logic checked)
extern "C" void fn_801CF20C() {
    fn_80025884(lbl_804BFD60 + 0xC);
    __register_global_object(lbl_804BFD60 + 0xC, (void*)__dt__9TOOsarrayFv, lbl_804BFD60);
    fn_80025884(lbl_804BFD60 + 0x34);
    __register_global_object(lbl_804BFD60 + 0x34, (void*)__dt__9TOOsarrayFv, lbl_804BFD60 + 0x28);
}
