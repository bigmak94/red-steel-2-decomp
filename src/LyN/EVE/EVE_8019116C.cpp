// Script API / event (EVE) track item loaders and destroy helpers, packet D0533, 0x8019116C-0x801933F0 (part of a larger TU).
#include "LyN/lyn.h"

struct EVE_tt_Track {                  // stride 0x20
    char* items;                       // +0x00 item array (stride 0x10 per item)
    char* specific;                    // +0x04
    unsigned short count8;             // +0x08
    unsigned short flagsA;             // +0x0A
    unsigned char kindC;               // +0x0C
    char pad0d[7];
    unsigned long u14;                 // +0x14
    unsigned long u18;                 // +0x18
    unsigned short u1c;                // +0x1C
    unsigned short u1e;               // +0x1E
};
struct MTH_tt_TrMatrix;
struct OBJ {
    void SetLocalMatrixTranslation(const MTH_tt_Vector3* v);
    void SetMatrixTranslation(const MTH_tt_Vector3* v, unsigned long computeLocal, unsigned long unvalidate);
    void* SetMatrix(const MTH_tt_TrMatrix* m, unsigned long a, unsigned long b);
};
struct EVE_tt_ListTracks {
    EVE_tt_Track* tracks;              // +0x00
    unsigned long count;               // +0x04
    unsigned long flags8;              // +0x08
    unsigned char kindC;               // +0x0C
};
struct EVE_tt_Param;
struct EVE_tt_ListParams;
struct EVE_tt_AnimPlayer {             // 0x10 bytes, held by EVE_tt_Param.p14 (*p14 = player)
    void* anim0;
    unsigned short idx;                // +0x04
    unsigned short pad6;
    unsigned long flags8;              // +0x08 bit 1 cleared by SetPlayerEvent
    void* c;                           // +0x0C
};
struct LOA_tt_Ref;
struct EVE_tt_LoadItem {               // item of an animation track (fn_80196688), read by fn_80191F68
    char pad0[4];
    unsigned short u4;                 // +0x04 flags (0x10 = extra block present)
    signed char u6;                    // +0x06
    char pad7[1];
    void* p8;                          // +0x08 handle filled by fn_800312A4
    unsigned short u0c;                // +0x0C
    unsigned short u0e;                // +0x0E
    float f10;                         // +0x10
    void* p14;                         // +0x14 0x90-byte extra block
};
struct EVE_tt_TrkItem {                // track item read by AnimationEvent_pt_GetAnimation
    char pad0[2];
    unsigned short u2;                 // +0x02 bit 0x2 = not playable
    char pad4[4];
    void* p8;                          // +0x08 animation pointer
};
struct EVE_tt_ParamsRec {              // 0x24-byte record behind EVE_tt_ListParams* (AnimationEvent_UpdateParameters)
    void* owner0;                      // +0x00
    char pad4[4];
    unsigned long n8;                  // +0x08
    char pad0c[0x18];
};
struct EVE_tt_ValItem {                // stride 0x14 (value event item)
    char pad0[2];
    unsigned short u2;                 // +0x02 bit 0x100 = curve data present
    unsigned long v4;                  // +0x04
    char pad8[8];
    MTH_tt_Curve* c10;                 // +0x10
};
struct EVE_tt_Ex {                     // item from fn_80196688 (fn_80192EC4 / fn_80192D84)
    char pad0[0xa];
    unsigned short ua;                 // +0x0A
    void* pc;                          // +0x0C
    char pad10[6];
    unsigned short u16;                // +0x16
    void* p18;                         // +0x18
    char pad1c[4];
};
struct EVE_tt_ObjArray {               // EVE_tt_ObjArray::po_GetObjById
    unsigned long count;               // +0x00
    void** items;                      // +0x04
    void* po_GetObjById(unsigned long id);
};
struct EVE_tt_AnimItem {               // item returned by fn_80196688 for animation tracks
    char pad0[4];
    unsigned short u4;                 // +0x04
    char pad6[2];
    void* p8;                          // +0x08
    char pad0c[8];
    void* p14;                         // +0x14
};
struct EVE_tt_INTevent;
struct EVE_tt_CtrlPts;
struct EVE_tt_BaseEvent;
struct EVE {
    static void SoundEvent_Destroy(EVE_tt_Track* tr, unsigned short idx);
    static void AnimationEvent_Destroy(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx);
    static void p_Callback_LoadTrl(LOA_tt_Ref* r);
    static void ValueEvent_Destroy(EVE_tt_Track* tr, unsigned short idx);
    static unsigned long* ValueEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                                               unsigned long* cur, unsigned short* ps);
    static void AnimationEvent_UpdateParameters(OBJ* o, EVE_tt_ListTracks* oldLt, EVE_tt_ListTracks* newLt, EVE_tt_ListParams*& ps);
    static void AnimationEvent_InitializePlayer(EVE_tt_Param* p);
    static void AnimationEvent_SetPlayerEvent(EVE_tt_Param* p, unsigned short idx);
    static void* AnimationEvent_pt_GetAnimation(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx);
    static void AnimationEvent_DestroyPlayer(EVE_tt_ListTracks* lt, EVE_tt_Param* p, EVE_tt_Track* tr);
    static void CreateExtendedParam(EVE_tt_Param* p);
    static float InterpEvent_f32_EvaluateTime(EVE_tt_INTevent* ev, EVE_tt_Param* p);
    static void GetControlPointPosAt(const EVE_tt_CtrlPts* c, unsigned long flags, const MTH_tt_Vector3* pa,
                                     const MTH_tt_Vector3* pb, float t, MTH_tt_Vector3* out);
    static void AnimationEvent_Play(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p, OBJ* o, float t);
    static void AnimationEvent_PlayAnimation(OBJ* o, EVE_tt_Track* tr, EVE_tt_Param* p, unsigned long a, unsigned long b, unsigned long c, EVE_tt_ListTracks* lt);
    static void SetCurTimeTrl(const EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, float t, unsigned long a, unsigned long b,
                              unsigned long c, unsigned long d, unsigned long e);
    static void GetTrackByChannel(EVE_tt_ListTracks* lt, EVE_tt_ListParams* lp, unsigned short a,
                                  unsigned short b, EVE_tt_Track*& tr, EVE_tt_Param*& p);
};
struct EVE_tt_Param {                  // stride 0x1C
    float f00;
    unsigned short u4;
    unsigned short u6;
    OBJ* obj8;                         // +0x08
    void* c0c;                         // +0x0C
    char pad10[4];
    void* p14;                         // +0x14 EVE_tt_Player
    float f18;                         // +0x18
};
struct EVE_tt_Item {                   // stride 0x10 (sound event item)
    char pad0[4];
    void* p4;                          // +0x04 data pointer read from the cursor
    unsigned long n8;                  // +0x08 count read from the cursor (2 when zero)
    void* hc;                          // +0x0C handle filled by fn_800312A4
};

struct SND_Inst;
struct SND_Mgr {                       // sound manager (lbl_8054E004), vtable slot = 8 + 4 * index
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual SND_Inst* f3(void* h, long kind, long a, long b, long c);
    virtual void f4(void* inst);
    virtual void f5(void* inst, long flag);
    virtual void f6(void* p);
};
struct SND_Inst {                      // sound instance (returned by SND_Mgr::f3); vptr at 0, fields from 4
    virtual void g0();
    virtual void g1();
    virtual void g2();
    virtual void g3();
    virtual void f4();
    virtual void g5();
    virtual void g6();
    virtual void g7();
    virtual void g8();
    virtual void g9();
    virtual void f10(void* a, void* b, void* c);
    char pad4[4];
    unsigned long f8;                  // +0x08 flags (0x20 = started, 0x10000000 = stop request)
    void* pc;                          // +0x0C
    char p10[0x1d2];
    unsigned short s1e2;               // +0x1E2 state (6)
};
struct SLib_instance { float f_GetTimeSeek(); };
struct EVE_tt_Player { SND_Inst* inst; EVE_tt_Item* item; };   // EVE_tt_Param.p14
extern void* lbl_8054E004;             // sound manager
extern float lbl_8054DBB8;             // frame step (dt)
extern float lbl_8054F060;             // 0.0f

extern "C" unsigned long fn_8002CCDC(void* cur, long a, long b, long c);
extern "C" void fn_800312A4(void* data, void** out, void (*cb)(), unsigned long n, long z);
extern "C" void fn_801E98B0();
extern "C" unsigned long* fn_8018A2FC(void* tr, unsigned short idx, unsigned long* cur, unsigned short* ps);
extern "C" long fn_801C828C(void* snd, void* obj);
extern "C" long fn_80091ED0(void* o);
extern "C" unsigned short fn_80197378(EVE_tt_Track* tr, unsigned short key, unsigned short* out);   // key index of a time (0xFFFF = past the end)
extern "C" unsigned short* fn_80196688(void* tr, unsigned short idx);
extern "C" void* memset(void* d, int c, unsigned long n);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80193BA8(void* p);
extern "C" void fn_80193D5C(void* a, void* b, long c);
extern "C" void fn_8002CE84(void* d, void* cur, long a, long b);
extern "C" unsigned short fn_80088C34(void* tr, void* it);
extern "C" void* fn_80192D84(EVE_tt_Track* tr, unsigned short idx);
extern "C" void* fn_80192EC4(EVE_tt_Track* tr, unsigned short idx);
extern "C" void fn_80017540(MTH_tt_Vector3* v, float x, float y, float z);
extern "C" void fn_8001594C(void* v);
extern "C" unsigned long fn_8018DCE8(void* lt, void* tr, unsigned short idx, unsigned long* cur, unsigned short* ps);
short Priv_Readi16(void** cur, unsigned char k, const char* s);
extern MTH_tt_Vector3 lbl_804BEB78;      // constant triple (default value)
extern "C" unsigned long fn_80026B40(unsigned long v);
struct MTH_tt_Curve;
void MTH_CurveDestroy(MTH_tt_Curve* c);
MTH_tt_Curve* MTH_CurveLoadBuffer(unsigned long** cur);
extern "C" void fn_80193CDC(void* a, void* b, long c, long d);
extern "C" void fn_801944E0(OBJ* o, void* ps, void* lt, long flag);
extern "C" unsigned short fn_8002CC1C(void* cur, long a, long b);
extern "C" signed char fn_8002C964(void* cur, long a, long b);
extern "C" float fn_8002CE54(void* cur, long a, long b);
extern "C" void fn_8002D1D0(void* a, unsigned long* cur, long b, long c);
extern "C" unsigned short* fn_80196688(void* tr, unsigned short idx);
extern char lbl_804A807C[0x480];       // engine heap
struct MTH_tt_TrMatrix { char pad[0x90]; };
struct MTH_tt_Quaternion { float q[4]; };
void MTH_TrMatrixSetRotation(MTH_tt_TrMatrix* d, const MTH_tt_Matrix44* m);
void MTH_QuaternionToMatrix44(MTH_tt_Matrix44* m, const MTH_tt_Quaternion* q);
void MTH_QuaternionBlend(MTH_tt_Matrix44* m, const MTH_tt_Quaternion* a, const MTH_tt_Quaternion* b, float t);
struct EVE_tt_Key { unsigned short time; char pad2[6]; float q[4]; };   // keyframe: time u16, vec/quat floats from +8
extern float lbl_8054F078;             // 1.0f
extern float lbl_8054F238;             // 1e-4f

// 0x8019116C: stop a sound item's handle and clear it.
void EVE::SoundEvent_Destroy(EVE_tt_Track* tr, unsigned short idx) {
    EVE_tt_Item* it = (EVE_tt_Item*)(tr->items + (idx & 0xffff) * 0x10);
    if (it->hc != 0) {
        ((SND_Mgr*)lbl_8054E004)->f6(it->hc);
        it->hc = 0;
    }
}

// 0x801911C8: read one sound item (data pointer, count, handle slot) from the cursor.
extern "C" unsigned long* fn_801911C8(void* lt, EVE_tt_Track* tr, unsigned short idx, unsigned long* cur, unsigned short* ps) {
    unsigned long* sp8;
    EVE_tt_Item* it;
    sp8 = cur;
    sp8 = fn_8018A2FC(tr, idx, cur, ps);
    it = (EVE_tt_Item*)(tr->items + (idx & 0xffff) * 0x10);
    it->p4 = (void*)fn_8002CCDC(&sp8, 2, 0, 0);
    it->n8 = fn_8002CCDC(&sp8, 2, 0, 0);
    if (it->n8 == 0) {
        it->n8 = 2;
    }
    it->hc = 0;
    if (it->p4 != 0) {
        fn_800312A4(it->p4, &it->hc, fn_801E98B0, it->n8, 0);
    }
    return sp8;
}

// 0x80191294: sound event per-frame update: (re)acquire the instance for this item, stop it when the item changes,
// and copy the seek time into the param (f00) while the instance plays.
extern "C" void fn_80191294(void* a, EVE_tt_Item* it, void* b, EVE_tt_Param* p) {
    SND_Inst* r31;
    if ((p->u6 & 0x8) == 0) {
        EVE::CreateExtendedParam(p);
    }
    r31 = ((EVE_tt_Player*)p->p14)->inst;
    if (r31 != 0 && fn_801C828C(lbl_8054E004, r31) == 0) {
        ((EVE_tt_Player*)p->p14)->inst = 0;
        r31 = 0;
    }
    if (r31 != 0) {
        if (*(unsigned long*)r31->pc != *(unsigned long*)it->hc) {
            ((EVE_tt_Player*)p->p14)->inst = 0;
            r31 = 0;
        }
    }
    if (it->hc == 0) {
        if (r31 != 0) {
            ((SND_Mgr*)lbl_8054E004)->f5(r31, 0);
        }
        ((EVE_tt_Player*)p->p14)->inst = 0;
        ((EVE_tt_Player*)p->p14)->item = it;
        return;
    }
    if (r31 != 0) {
        r31->f8 |= 0x20;
        r31->s1e2 = 6;
    }
    if (r31 != 0 && ((EVE_tt_Player*)p->p14)->item != it) {
        r31->f8 |= 0x10000000;
        r31->f4();
        ((EVE_tt_Player*)p->p14)->inst = 0;
        r31 = 0;
    }
    if (r31 == 0 && ((EVE_tt_Player*)p->p14)->item != it) {
        r31 = ((SND_Mgr*)lbl_8054E004)->f3(it->hc, 4, 0, 0, 0);
        if (r31 != 0) {
            void* o;
            r31->f8 |= 0x20;
            r31->s1e2 = 6;
            o = p->obj8;
            r31->f10(o, o ? o : 0, o ? o : 0);
        }
        ((EVE_tt_Player*)p->p14)->inst = r31;
        ((EVE_tt_Player*)p->p14)->item = it;
    }
    if (r31 != 0 && ((EVE_tt_Player*)p->p14)->item == it) {
        if (lbl_8054DBB8 != lbl_8054F060 && fn_80091ED0(r31) == 0) {
            ((SND_Mgr*)lbl_8054E004)->f4(r31);
            ((EVE_tt_Player*)p->p14)->inst = 0;
            r31 = 0;
        }
    }
    if (lbl_8054DBB8 != lbl_8054F060 && r31 != 0 && fn_80091ED0(r31) != 0) {
        p->f00 = ((SLib_instance*)r31)->f_GetTimeSeek();
    }
}

// 0x80191534: evaluate the track channels at time t and build the object's transform: translation (vec, out+0x80)
// from channel 2, rotation (quaternion, out+0x0..) from channel 3.
extern "C" void fn_80191534(MTH_tt_TrMatrix* out, unsigned short ch, EVE_tt_ListTracks* lt, float t) {
    MTH_tt_Matrix44 m;
    MTH_tt_Vector3 vec;
    EVE_tt_Track* trk;
    EVE_tt_Param* prm;
    EVE_tt_Key* k0;
    unsigned short r28;
    unsigned short frame;
    unsigned short r27;
    EVE_tt_Key* k1;
    unsigned short sp8;
    float f31;
    float f30;
    frame = t * (float)lt->kindC;
    f31 = t - (((float)frame) / (float)lt->kindC);
    EVE::GetTrackByChannel(lt, 0, ch, 2, trk, prm);
    if (trk != 0) {
        r27 = fn_80197378(trk, frame, &sp8);
        if (r27 == 0xffff) {
            f30 = lbl_8054F060;
            r27 = (unsigned short)(trk->count8 - 2);
        } else {
            f30 = f31 + ((float)sp8 / (float)lt->kindC);
        }
        k0 = (EVE_tt_Key*)fn_80196688(trk, r27);
        if (f30 > lbl_8054F238) {
            k1 = (EVE_tt_Key*)fn_80196688(trk, (unsigned short)(r27 + 1));
            {
                register MTH_tt_Vector3* pv = &vec;
                register EVE_tt_Key* a = k0;
                register EVE_tt_Key* b = k1;
                register float az, axy, bxy, bz;
                register float rk;
                register float dz;
                register float rt;
                rt = f30 / (((float)(k1->time - k0->time)) / (float)lt->kindC);
                rk = lbl_8054F078 - rt;
                asm {
                    psq_l az, 0x10(a), 1, 0
                    psq_l axy, 0x8(a), 0, 0
                    ps_muls0 dz, az, rk
                    ps_muls0 rk, axy, rk
                    psq_st dz, 8(pv), 1, 0
                    psq_l bxy, 0x8(b), 0, 0
                    lfs dz, 8(pv)
                    lfs bz, 0x10(b)
                    ps_madds0 rk, bxy, rt, rk
                    fmadds dz, bz, rt, dz
                    psq_st rk, 0(pv), 0, 0
                    stfs dz, 8(pv)
                }
            }
        } else {
            register MTH_tt_Vector3* pv = &vec;
            register EVE_tt_Key* a = k0;
            register float z;
            register float xy;
            asm {
                psq_l xy, 0x8(a), 0, 0
                psq_l z, 0x10(a), 1, 0
                psq_st xy, 0(pv), 0, 0
                psq_st z, 8(pv), 1, 0
            }
        }
    }
    EVE::GetTrackByChannel(lt, 0, 0, 3, trk, prm);
    if (trk != 0) {
        r28 = fn_80197378(trk, frame, &sp8);
        if (r28 == 0xffff) {
            f31 = lbl_8054F060;
            r28 = (unsigned short)(trk->count8 - 2);
        } else {
            f31 = f31 + (float)(sp8 * lt->kindC);   // (sic: multiplied here, divided in the translation channel)
        }
        k0 = (EVE_tt_Key*)fn_80196688(trk, r28);
        if (f31 > lbl_8054F238) {
            k1 = (EVE_tt_Key*)fn_80196688(trk, (unsigned short)(r28 + 1));
            float kc = (float)lt->kindC;
            float dt = (float)(k1->time - k0->time);
            MTH_QuaternionBlend(&m, (const MTH_tt_Quaternion*)k0->q, (const MTH_tt_Quaternion*)k1->q, f31 / (kc * dt));
        } else {
            MTH_QuaternionToMatrix44(&m, (const MTH_tt_Quaternion*)k0->q);
        }
    }
    memset(out, 0, 0x90);
    *(float*)((char*)out + 0x7C) = 1.0f;
    *(float*)((char*)out + 0x68) = 1.0f;
    *(float*)((char*)out + 0x54) = 1.0f;
    *(float*)((char*)out + 0x40) = 1.0f;
    *(float*)((char*)out + 0x3C) = 1.0f;
    *(float*)((char*)out + 0x28) = 1.0f;
    *(float*)((char*)out + 0x14) = 1.0f;
    *(float*)((char*)out + 0x00) = 1.0f;
    MTH_TrMatrixSetRotation(out, &m);
    {
        register MTH_tt_Vector3* pv = &vec;
        register MTH_tt_TrMatrix* d = out;
        register float xy;
        register float z;
        asm {
            psq_l xy, 0(pv), 0, 0
            psq_l z, 8(pv), 1, 0
            psq_st xy, 0x80(d), 0, 0
            psq_st z, 0x88(d), 1, 0
        }
    }
}

// 0x8019188C: AnimationEvent_PlayAnimation: sample the item's animation at the player time (start / end clamped to the
// item's length), set the object's matrix and the morph context of the ACT modifier (type 6), then its time.
extern void* lbl_8054DD84;             // ViD singleton
extern "C" float fn_80196B88(void* a, unsigned long b);
extern "C" float fn_80196C68(void* a, void* b, unsigned long c);
extern "C" unsigned short fn_80188144(void* tr, unsigned short idx);
extern "C" float fn_80188C50(void* a, void* b, float g, unsigned char f, void* c, void* d, void* e);
extern "C" double fabs(double x);
extern "C" void* fn_8006D108(void* o, long a, long b);
extern "C" void* fn_80076DE4(void* vid, void* table, unsigned short type, unsigned long index);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* s);
void MTH_TrMatrixMul(MTH_tt_TrMatrix* d, const MTH_tt_TrMatrix* a, const MTH_tt_TrMatrix* b);
struct EVE_tt_Act {                    // ACT modifier (type 6 here) held by EVE_tt_Param.c0c
    char pad0[0xa];
    unsigned short type;               // +0x0A
    char pad0c[0x4c - 0xc];
    unsigned short u4c;                // +0x4C
    char pad4e[2];
    void* p50;                         // +0x50 pointer to a record whose first word is the morph block q
};

#define EVE_M_IsNear(a, b) (__fabs((a) - (b)) < lbl_8054F238)
void EVE::AnimationEvent_PlayAnimation(OBJ* o, EVE_tt_Track* tr, EVE_tt_Param* p, unsigned long a, unsigned long b,
                                       unsigned long c, EVE_tt_ListTracks* lt) {
    EVE_tt_AnimPlayer* pl;
    EVE_tt_LoadItem* item;
    EVE_tt_Act* md;
    unsigned long mode;
    void* q;
    void* mat;
    void* p1;
    MTH_tt_TrMatrix m2d8;
    MTH_tt_TrMatrix m248;
    MTH_tt_TrMatrix m1b8;
    MTH_tt_TrMatrix m128;
    MTH_tt_TrMatrix m98;
    MTH_tt_TrMatrix m8;
    unsigned short first;
    unsigned short second;
    unsigned short span;
    long near;
    float len;
    float startT;
    float endT;
    float off;
    float f29;
    float m;
    float f31;
    if (p->obj8 == 0) {
        return;
    }
    md = (EVE_tt_Act*)p->c0c;
    if (md == 0 || md->type != 6) {
        p->c0c = fn_80076DE4(lbl_8054DD84, (char*)p->obj8 + 0x2c, 6, 0);
    }
    md = (EVE_tt_Act*)p->c0c;
    pl = *(EVE_tt_AnimPlayer**)p->p14;
    if ((pl->flags8 & 0x2) != 0) {
        return;
    }
    item = (EVE_tt_LoadItem*)fn_80196688(tr, pl->idx);
    if (item == 0 || item->p8 == 0) {
        return;
    }
    len = fn_80196B88(item->p8, 0);
    if (len < lbl_8054F238) {
        return;
    }
    first = fn_80188144(tr, p->u4);
    startT = p->f00 + (float)first / (float)lt->kindC;
    second = fn_80188144(tr, pl->idx);
    endT = (float)(unsigned short)(second + item->u0c) / (float)lt->kindC;
    if (startT > endT) {
        startT = endT;
        pl->flags8 |= 0x2;
    }
    f29 = (float)item->u0e / (float)((EVE_tt_ListTracks*)item->p8)->kindC;
    m = fn_80196C68(item->p8, pl->c, 0);
    off = (float)item->u0e / (float)((EVE_tt_ListTracks*)item->p8)->kindC;
    startT = (startT - (float)first / (float)lt->kindC) + off / item->f10;
    startT *= item->f10;
    if (a != 0) {
        while (startT > lbl_8054F238 + len) {
            startT -= len;
            f29 = lbl_8054F060;
        }
        if (startT > len) {
            startT = len;
        }
    } else {
        while (startT > len - lbl_8054F238) {
            startT -= len;
            f29 = lbl_8054F060;
        }
        if (startT < lbl_8054F238) {
            startT = lbl_8054F060;
        }
    }
    if (startT < lbl_8054F060) {
        startT = lbl_8054F060;
    }
    f31 = startT - m;
    mode = 0;
    if ((item->u4 & 0x2) == 0) {
        mode |= 0x10;
    }
    q = 0;
    if (md != 0) {
        q = md->u4c == 0 ? 0 : *(void**)md->p50;
    }
    if ((item->u4 & 0x2) != 0 && q == 0) {
        // (read through another view of the item: the original re-loads the flags here instead of reusing them)
        item->u4 = (unsigned short)(((EVE_tt_AnimItem*)item)->u4 & ~0x2UL);
    }
    if ((item->u4 & 0x4) != 0 && q == 0) {
        item->u4 = (unsigned short)(item->u4 & ~0x4UL);
    }
    mat = (long)(unsigned char)item->u6 == 1 ? fn_8006D108(p->obj8, 1, 1) : 0;
    if (b != 0 || f31 < lbl_8054F060 || f31 > startT) {
        if (q != 0 && b == 0 && c != 0) {
            p1 = fn_8006D108(q, 1, 1);
            if ((void*)&m248 != p1) {
                memcpy(&m248, p1, 0x90);
            }
            ((OBJ*)p->obj8)->SetMatrix(&m248, 1, 1);
        }
        fn_80191534(&m1b8, 0, (EVE_tt_ListTracks*)item->p8, f29);
        MTH_TrMatrixInvert(&m2d8, &m1b8);
        EVE::SetCurTimeTrl((const EVE_tt_ListTracks*)item->p8, (EVE_tt_ListParams*)pl->c, lbl_8054F060, 1, 0, 0, 1, 1);
    } else {
        if (f29 != lbl_8054F060 && p->f00 < lbl_8054F238) {
            fn_80191534(&m128, 0, (EVE_tt_ListTracks*)item->p8, f29);
            MTH_TrMatrixInvert(&m2d8, &m128);
        } else if (q != 0) {
            void* qm = *(void**)((char*)q + 8);
            MTH_TrMatrixInvert(&m2d8, qm != 0 ? (const MTH_tt_TrMatrix*)*(void**)((char*)qm + 0xc) : 0);
        }
        startT = f31;
    }
    fn_80188C50(item->p8, pl->c, startT, (unsigned char)mode, md, 0, mat);
    if ((item->u4 & 0x2) != 0 && (item->u4 & 0x4) != 0) {
        void* qm = *(void**)((char*)q + 8);
        MTH_TrMatrixMul(&m98, qm != 0 ? (const MTH_tt_TrMatrix*)*(void**)((char*)qm + 0xc) : 0, &m2d8);
        MTH_TrMatrixMul(&m8, &m98, (const MTH_tt_TrMatrix*)fn_8006D108(p->obj8, 1, 1));
        ((OBJ*)p->obj8)->SetMatrix(&m8, 1, 1);
        return;
    }
    if ((item->u4 & 0x2) != 0) {
        return;
    }
    c = p->u4;   // (the dead parameter c holds the key index here: it gets c's register, as in the original)
    if (tr->items == 0) {
        span = 0;
    } else if ((int)c == (int)tr->count8 - 1) {
        span = 0;
    } else {
        first = fn_80188144(tr, c);
        span = (unsigned short)(fn_80188144(tr, (unsigned short)(c + 1)) - first);
    }
    near = EVE_M_IsNear(p->f00, (float)span / (float)lt->kindC);
    if (near) {
        if ((item->u4 & 0x4) != 0 && q != 0 && b == 0) {
            p1 = fn_8006D108(q, 1, 1);
            ((OBJ*)p->obj8)->SetMatrix((const MTH_tt_TrMatrix*)p1, 1, 1);
        }
    }
}
// 0x80191EA8: set the player's event index (and clear flag bit 1); the player is created on demand.
void EVE::AnimationEvent_SetPlayerEvent(EVE_tt_Param* p, unsigned short idx) {
    EVE::AnimationEvent_InitializePlayer(p);
    EVE_tt_AnimPlayer* pl = *(EVE_tt_AnimPlayer**)p->p14;
    pl->idx = idx;
    pl->flags8 &= 0xfffffffd;
}

// 0x80191EF0: clear an animation item: release its owned data and zero the handle.
void EVE::AnimationEvent_Destroy(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx) {
    EVE_tt_AnimItem* it = (EVE_tt_AnimItem*)fn_80196688(tr, idx);
    if (it->p8 != 0) {
        fn_80193BA8(it->p8);
        it->p8 = 0;
    }
    if (it->p14 != 0) {
        fn_800403C4(lbl_804A807C, it->p14);
        it->p14 = 0;
    }
    it->u4 = 0;
}

// 0x80191F68: load one animation item from the cursor (version 0x17+ also reads a u16 and a flag byte).
extern "C" unsigned long* fn_80191F68(void* lt, EVE_tt_Track* tr, unsigned short idx, unsigned long* cur, unsigned short* ps) {
    unsigned long* sp8;
    EVE_tt_LoadItem* it;
    unsigned long d;
    sp8 = cur;
    sp8 = fn_8018A2FC(tr, idx, cur, ps);
    it = (EVE_tt_LoadItem*)fn_80196688(tr, idx);
    if (*(unsigned long*)((char*)lt + 0x14) < 0x17) {
        it->u4 = (unsigned short)fn_8002CCDC(&sp8, 2, 0, 0);
        it->u6 = 0;
    } else {
        it->u4 = fn_8002CC1C(&sp8, 2, 0);
        it->u6 = fn_8002C964(&sp8, 2, 0);
    }
    d = fn_8002CCDC(&sp8, 2, 0, 0);
    it->p8 = 0;
    fn_800312A4((void*)d, &it->p8, (void (*)())EVE::p_Callback_LoadTrl, 0, 0);
    it->u0c = fn_8002CC1C(&sp8, 2, 0);
    it->u0e = fn_8002CC1C(&sp8, 2, 0);
    it->f10 = fn_8002CE54(&sp8, 2, 0);
    if ((it->u4 & 0x10) != 0) {
        it->p14 = fn_8001CBD8(lbl_804A807C, 0x90);
        fn_8002D1D0(it->p14, (unsigned long*)&sp8, 2, 0);
    } else {
        it->p14 = 0;
    }
    return sp8;
}

// 0x801920D4: AnimationTrack_Resolve, an empty function in the engine.
extern "C" void fn_801920D4(void* lt, EVE_tt_Track* tr) {
}

// 0x801920D8: the animation pointer of a track item (kinds 0x11 / 0x13 only, skipped when bit 1 is set).
void* EVE::AnimationEvent_pt_GetAnimation(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx) {
    EVE_tt_TrkItem* it;
    if (tr->kindC != 0x11 && tr->kindC != 0x13) {
        return 0;
    }
    it = (EVE_tt_TrkItem*)fn_80196688(tr, idx);
    if (it == 0 || (it->u2 & 0x2) != 0) {
        return 0;
    }
    return it->p8;
}

// 0x80192140: (re)bind the animation parameters to the track list of an object; the record is freed when no list.
void EVE::AnimationEvent_UpdateParameters(OBJ* o, EVE_tt_ListTracks* oldLt, EVE_tt_ListTracks* newLt, EVE_tt_ListParams*& ps) {
    if (ps == 0) {
        oldLt = 0;
        ps = (EVE_tt_ListParams*)fn_8001CBD8(lbl_804A807C, 0x24);
        memset(ps, 0, 0x24);
    }
    if (newLt == 0) {
        if (oldLt != 0) {
            fn_80193D5C(ps, oldLt, 0);
            fn_800403C4(lbl_804A807C, ps);
            ps = 0;
        }
        return;
    }
    {
        EVE_tt_ParamsRec* rec = *(EVE_tt_ParamsRec**)&ps;   // read through another pointer type: the call below re-loads ps
        if (rec->owner0 == o && oldLt == newLt && rec->n8 == newLt->count) {
            return;
        }
    }
    fn_80193D5C(ps, oldLt, 0);
    fn_80193CDC(ps, newLt, 0, 0);
    if (o != 0) {
        fn_801944E0(o, ps, newLt, 1);
    }
}

extern void* lbl_8054DD84;             // ViD singleton (declared again for the callers above)
extern long lbl_8054DDD8;              // animation debug / replay flag
extern "C" void* fn_80076DE4(void* vid, void* table, unsigned short type, unsigned long index);
extern "C" float fn_80196B88(void* a, unsigned long b);

struct TOOarray;
struct ViD {                           // lbl_8054DD84
    void* po_ModifierGetByType(TOOarray* arr, unsigned short type, unsigned long n);   // n-th modifier of a type, 0 when none
};
#define EVE_M_Objs(lp) (*(EVE_tt_ObjArray**)((char*)(lp) + 0x1c))

// NONMATCHING: 98.9% the original re-extends the key index (clrlwi r27) at the join before the second item lookup and at the
// two (int)idx < count8 - 1 tests (3 extra clrlwi); every other instruction matches; logic verified
// 0x80192248: AnimationEvent_Play: mark the object's modifiers, bring the player to the track's current item (time test on
// the item's curve), re-bind the parameters and play the item's animation when it changed.
void EVE::AnimationEvent_Play(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_BaseEvent* ev, EVE_tt_ListParams* lp, EVE_tt_Param* p,
                              OBJ* o, float t) {
    EVE_tt_AnimPlayer* pl;
    EVE_tt_ListTracks* oldLt;
    EVE_tt_ListTracks* newLt;
    EVE_tt_LoadItem* item;
    EVE_tt_LoadItem* ci;
    unsigned long n;
    unsigned long i;
    void* m;
    void* mx;
    unsigned short idx;
    long playFlag;
    long moved;
    float f31;
    float f3;
    float len;
    float sum;
    EVE_tt_ListTracks* nl;
    if (EVE_M_Objs(lp)->po_GetObjById(tr->u1e) == 0) {
        return;
    }
    i = 0;
    while (n = i++, (m = ((ViD*)lbl_8054DD84)->po_ModifierGetByType(
                (TOOarray*)((char*)EVE_M_Objs(lp)->po_GetObjById(tr->u1e) + 0x2c), 0xf, n)) != 0) {
        *(unsigned long*)((char*)m + 4) |= 0x10000;
    }
    EVE::AnimationEvent_InitializePlayer(p);
    pl = *(EVE_tt_AnimPlayer**)p->p14;
    oldLt = (EVE_tt_ListTracks*)EVE::AnimationEvent_pt_GetAnimation(lt, tr, pl->idx);
    f31 = lbl_8054F060;
    idx = p->u4;
    newLt = 0;
    item = (EVE_tt_LoadItem*)fn_80196688(tr, pl->idx);
    playFlag = 0;
    if (item != 0 && (item->u4 & 0x2) == 0 && (item->u4 & 0x4) != 0) {
        playFlag = 1;
    }
    moved = 0;
    if (oldLt != 0 && (t > lbl_8054F060 || lbl_8054DDD8 != 0)) {
        len = fn_80196B88(oldLt, 0) / item->f10;
        sum = p->f00;
        sum += ((float)item->u0e / (float)oldLt->kindC) / item->f10;
        f3 = sum / len;
        if (f3 > lbl_8054F060 && f3 <= lbl_8054F238 + (float)(int)(lbl_8054F238 + f3)) {
            f31 = p->f00;
            moved = 1;
            idx = p->u4;
        }
    }
    ci = (EVE_tt_LoadItem*)fn_80196688(tr, idx);
    item = (EVE_tt_LoadItem*)fn_80196688(tr, idx);
    if (moved != 0 && ci != 0 && (((EVE_tt_TrkItem*)ci)->u2 & 0x2) == 0) {
        EVE::AnimationEvent_SetPlayerEvent(p, p->u4);
        newLt = (EVE_tt_ListTracks*)EVE::AnimationEvent_pt_GetAnimation(lt, tr, p->u4);
        EVE::AnimationEvent_UpdateParameters((OBJ*)EVE_M_Objs(lp)->po_GetObjById(tr->u1e), oldLt, newLt,
                                             *(EVE_tt_ListParams**)&pl->c);
        EVE::AnimationEvent_PlayAnimation(o, tr, p, 1, 0, playFlag, lt);
        if (lbl_8054DDD8 != 0) {
            return;
        }
        if ((int)idx < (int)tr->count8 - 1) {
            p->u4 = idx;
            p->f00 = f31;
        }
    }
    if (EVE_M_Objs(lp)->po_GetObjById(tr->u1e) != 0 && (pl->idx != p->u4 || p->f00 < lbl_8054F238) &&
        (item->u4 & 0x10) != 0 && (mx = item->p14) != 0) {
        ((OBJ*)EVE_M_Objs(lp)->po_GetObjById(tr->u1e))->SetMatrix((const MTH_tt_TrMatrix*)mx, 1, 1);
    }
    if (item != 0 && (((EVE_tt_TrkItem*)item)->u2 & 0x2) != 0) {
        return;
    }
    EVE::AnimationEvent_SetPlayerEvent(p, p->u4);
    if (newLt == 0) {
        nl = (EVE_tt_ListTracks*)EVE::AnimationEvent_pt_GetAnimation(lt, tr, p->u4);
        EVE::AnimationEvent_UpdateParameters((OBJ*)EVE_M_Objs(lp)->po_GetObjById(tr->u1e), oldLt, nl,
                                             *(EVE_tt_ListParams**)&pl->c);
    }
    if ((int)idx >= (int)tr->count8 - 1 || item == 0 || (((EVE_tt_TrkItem*)item)->u2 & 0x2) != 0) {
        return;
    }
    EVE::AnimationEvent_PlayAnimation(o, tr, p, 0, 0, playFlag, lt);
}

// 0x80192628: object lookup by id, 0 when out of range.
void* EVE_tt_ObjArray::po_GetObjById(unsigned long id) {
    if (id >= count) {
        return 0;
    }
    return items[id];
}

// 0x8019264C: release the player's extra block and the player itself (only when the param is set up).
void EVE::AnimationEvent_DestroyPlayer(EVE_tt_ListTracks* lt, EVE_tt_Param* p, EVE_tt_Track* tr) {
    EVE_tt_AnimPlayer* pl;
    if ((p->u6 & 0x8) != 0) {
        pl = *(EVE_tt_AnimPlayer**)p->p14;
        if (pl->c != 0) {
            unsigned short* item = fn_80196688(tr, pl->idx);
            fn_80193D5C(pl->c, item == 0 ? 0 : *(void**)((char*)item + 8), 0);
            fn_800403C4(lbl_804A807C, pl->c);
        }
        fn_800403C4(lbl_804A807C, pl);
        *(void**)p->p14 = 0;
    }
}

// 0x801926F4: create the player on first use (index 0xFFFF = none).
void EVE::AnimationEvent_InitializePlayer(EVE_tt_Param* p) {
    EVE_tt_AnimPlayer* pl;
    if ((p->u6 & 0x8) == 0) {
        EVE::CreateExtendedParam(p);
    }
    if (*(void**)p->p14 == 0) {
        *(void**)p->p14 = fn_8001CBD8(lbl_804A807C, 0x10);
        pl = *(EVE_tt_AnimPlayer**)p->p14;
        memset(pl, 0, 0x10);
        pl->idx = 0xffff;
    }
}

struct MorphContext {
    void SetBlend(unsigned long a, unsigned long b);
    void ApplyExpressions(float t);
};
struct EVE_tt_Modifier {               // ViD modifier of type 0xF (ACT) held by EVE_tt_Param.c0c
    char pad0[0xa];
    unsigned short type;               // +0x0A
    char pad0c[0xe4 - 0xc];
    MorphContext* ctx;                 // +0xE4
};
struct EVE_tt_Slot {                   // 3rd argument of fn_8019277C
    char pad0[8];
    EVE_tt_ListTracks* lt8;            // +0x08
    char pad0c[2];
    unsigned short u0e;                // +0x0E
    float f10;                         // +0x10 rate
};
struct EVE_tt_Owner {                  // 4th argument of fn_8019277C: object array at +0x1C
    char pad0[0x1c];
    EVE_tt_ObjArray* objs;
};
extern void* lbl_8054DD84;             // ViD singleton
extern "C" void* fn_80076DE4(void* vid, void* table, unsigned short type, unsigned long index);
extern "C" void fn_800851DC(void* a, long idx);
extern "C" void fn_80086DD0(void* a, float t);
extern "C" unsigned short fn_80188144(void* tr, unsigned short idx);
extern "C" float fn_80188C50(void* a, void* b, float g, unsigned char f, void* c, void* d, void* e);
extern "C" float fn_80196C68(void* a, void* b, unsigned long c);
extern "C" float fn_80196B88(void* a, unsigned long b);

// 0x8019277C: morph / expression update of an animation param: re-bind the player's parameters when the track changes,
// then drive the morph context of the modifier (time wrap, blend, expressions).
extern "C" void fn_8019277C(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, EVE_tt_Slot* sl, EVE_tt_Owner* ow, EVE_tt_Param* p) {
    EVE_tt_Modifier* md;
    EVE_tt_ListTracks* newLt;
    EVE_tt_AnimPlayer* pl;
    MorphContext* mc;
    unsigned short u;
    EVE_tt_ListTracks* oldLt;
    OBJ* o;
    float base;
    float uu;
    float ret;
    float m31;
    float var;
    float d;
    if (p->obj8 == 0) {
        return;
    }
    md = (EVE_tt_Modifier*)p->c0c;
    if (md == 0 || md->type != 0xf) {
        p->c0c = fn_80076DE4(lbl_8054DD84, (char*)p->obj8 + 0x2c, 0xf, 0);
    }
    md = (EVE_tt_Modifier*)p->c0c;
    if (md == 0) {
        return;
    }
    newLt = (EVE_tt_ListTracks*)EVE::AnimationEvent_pt_GetAnimation(lt, tr, p->u4);
    if (newLt == 0) {
        return;
    }
    EVE::AnimationEvent_InitializePlayer(p);
    pl = *(EVE_tt_AnimPlayer**)p->p14;
    oldLt = (EVE_tt_ListTracks*)EVE::AnimationEvent_pt_GetAnimation(lt, tr, pl->idx);
    {
        EVE_tt_ObjArray* oa = ow->objs;
        unsigned long id = tr->u1e;
        o = id >= oa->count ? 0 : (OBJ*)oa->items[id];   // EVE_tt_ObjArray::po_GetObjById, inlined
    }
    EVE::AnimationEvent_UpdateParameters(o, oldLt, newLt, *(EVE_tt_ListParams**)&pl->c);
    pl->idx = p->u4;
    u = fn_80188144(tr, p->u4);
    base = p->f00 + (float)u / (float)lt->kindC;
    fn_80188144(tr, p->u4);
    m31 = fn_80196C68(sl->lt8, pl->c, 0);
    uu = (float)sl->u0e / (float)sl->lt8->kindC;
    var = (base - (float)u / (float)lt->kindC) + uu / sl->f10;
    var *= sl->f10;
    ret = fn_80196B88(sl->lt8, 0);
    while (var > lbl_8054F238 + ret) {
        var -= ret;
    }
    if (var > ret) {
        var = ret;
    }
    mc = md->ctx;
    d = var - m31;
    fn_800851DC(mc, 0);
    mc->SetBlend(0, 0);
    fn_800851DC(mc, 1);
    mc->SetBlend(1, 0);
    if (d < lbl_8054F060 || d >= var) {
        EVE::SetCurTimeTrl(sl->lt8, (EVE_tt_ListParams*)pl->c, lbl_8054F060, 1, 0, 0, 1, 1);
        fn_80188C50(sl->lt8, pl->c, var, 0, 0, 0, 0);
    } else {
        fn_80188C50(sl->lt8, pl->c, d, 0, 0, 0, 0);
    }
    mc->ApplyExpressions(lbl_8054F060);
    fn_80086DD0(md, lbl_8054F060);
}

// NONMATCHING: 98.8% GPR numbering only: the target colours the point pointer a (r29) before the parameters (r24-r28), ours after them (a = r24);
// every other instruction matches (float registers of the lerp block fixed by the declaration order); logic verified
// 0x80192A80: interpolated event update: the event's time (or a flagged test on it) picks a point or lerps two points
// (track points a / b), optionally through the control points of the event; then the object's translation is set.
struct EVE_tt_INTevent { unsigned short kind0; unsigned short flags2; void* p4; };   // interpolated event, p4 = EVE_tt_INText2 when extended
struct EVE_tt_INText2 { unsigned long u0; char pad4[0x14]; void* p18; };                              // +0x18 control points
extern "C" unsigned long fn_8018A448(void* a, void* b);
extern "C" void fn_8018E5B8(void* ctx, EVE_tt_Track* tr, void* lp, EVE_tt_INTevent* ev);
extern "C" OBJ* fn_8018E620(void* ctx, EVE_tt_Track* tr, EVE_tt_Param* p, EVE_tt_INTevent* ev, MTH_tt_TrMatrix* out);
extern "C" void fn_800B4364(MTH_tt_Vector3* v, const MTH_tt_TrMatrix* m);
extern "C" void fn_80192E28(EVE_tt_Track* tr, unsigned short idx, MTH_tt_Vector3* dst);
extern "C" void fn_80193028(EVE_tt_Track* tr, unsigned short idx, MTH_tt_Vector3* dst);
extern "C" void* fn_80192D84(EVE_tt_Track* tr, unsigned short idx);
extern "C" void* fn_80192EC4(EVE_tt_Track* tr, unsigned short idx);
extern float lbl_8054F1F4;             // event threshold
extern float lbl_8054F338;             // upper time limit
#define EVE_M_VecCopyR(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s); register float _t;     asm { psq_l _t, 0(_s), 0, 0; psq_st _t, 0(_d), 0, 0; psq_l _t, 8(_s), 1, 0; psq_st _t, 8(_d), 1, 0 } }
extern "C" void fn_80192A80(EVE_tt_Track* tr, EVE_tt_INTevent* ev, void* ctx, EVE_tt_Param* p, const MTH_tt_TrMatrix* m) {
    MTH_tt_TrMatrix mx;
    MTH_tt_Vector3 v20;
    MTH_tt_Vector3 v14;
    MTH_tt_Vector3 v8;
    float t;
    register MTH_tt_Vector3* a;
    unsigned short flags;
    MTH_tt_Vector3* b;
    EVE_tt_INText2* txt;
    OBJ* o;
    o = p->obj8;
    if (o != 0) {
        flags = fn_80088C34(tr, ev);
        if ((flags & 0x2) == 0) {
            fn_8018A448(tr, ev);
            if ((tr->flagsA & 0x800) != 0) {
                fn_8018E5B8(ctx, tr, p, ev);
            }
            if (((flags & 0x200) != 0 && p->f00 > lbl_8054F1F4) || ((flags & 0x4000) != 0 && p->f00 < lbl_8054F1F4)) {
                *(unsigned long*)((char*)o + 0x18) |= 8;
                *(unsigned long*)((char*)ctx + 0x10) = 1;
            }
            if ((tr->u18 & 0x04000000) != 0) {
                fn_80192E28(tr, p->u4, &v20);
                a = &v20;
            } else {
                a = (MTH_tt_Vector3*)fn_80192D84(tr, p->u4);
            }
            if ((tr->u18 & 0x04000000) != 0) {
                fn_80193028(tr, p->u4, &v14);
                b = &v14;
            } else {
                b = (MTH_tt_Vector3*)fn_80192EC4(tr, p->u4);
            }
            if (b == 0) {
                EVE_M_VecCopyR(&v8, a);
            } else {
                if (p->f18 != lbl_8054F060) {
                    if ((flags & 0x100) != 0) {
                        t = EVE::InterpEvent_f32_EvaluateTime((EVE_tt_INTevent*)ev, p);
                    } else {
                        t = p->f00 / p->f18;
                    }
                } else {
                    t = lbl_8054F060;
                }
                if (t < lbl_8054F238) {
                    EVE_M_VecCopyR(&v8, a);
                } else if (t > lbl_8054F338) {
                    EVE_M_VecCopyR(&v8, b);
                } else if ((flags & 0x20) != 0) {
                    txt = (EVE_tt_INText2*)ev->p4;
                    EVE::GetControlPointPosAt((const EVE_tt_CtrlPts*)txt->p18, txt->u0, a, b, t, &v8);
                } else {
                    register MTH_tt_Vector3* pd = &v8;
                    register MTH_tt_Vector3* pb = b;
                    register float rt = t;
                    register float rk = lbl_8054F078 - t;
                    register float bz, dz, az, axy, bxy;
                    asm {
                        psq_l az, 8(a), 1, 0
                        psq_l axy, 0(a), 0, 0
                        ps_muls0 az, az, rk
                        ps_muls0 rk, axy, rk
                        psq_st az, 8(pd), 1, 0
                        psq_l bxy, 0(pb), 0, 0
                        lfs dz, 8(pd)
                        lfs bz, 8(pb)
                        ps_madds0 rk, bxy, rt, rk
                        fmadds dz, bz, rt, dz
                        psq_st rk, 0(pd), 0, 0
                        stfs dz, 8(pd)
                    }
                }
            }
            if ((tr->flagsA & 0x800) != 0 && m == 0) {
                o->SetLocalMatrixTranslation(&v8);
            } else {
                if (m == 0) {
                    fn_8018E620(ctx, tr, p, ev, &mx);
                    fn_800B4364(&v8, &mx);
                } else {
                    fn_800B4364(&v8, m);
                }
                {
                    void* f = *(void**)((char*)o + 8);
                    if (f != 0 && *(unsigned long*)((char*)f + 4) != 0) {
                        o->SetLocalMatrixTranslation(&v8);
                    } else {
                        o->SetMatrixTranslation(&v8, 1, 1);
                    }
                }
            }
        }
    }
}

// 0x80192E28: copy a track point to dst (quantized 16-bit layout when the track has flag 0x04000000);
// zero dst when there is no point. (Callee fn_80192D84 is defined after this function on purpose.)
extern "C" void fn_80192E28(EVE_tt_Track* tr, unsigned short idx, MTH_tt_Vector3* dst) {
    char* src;
    if (dst != 0) {
        if ((tr->u18 & 0x04000000) != 0) {
            src = (char*)fn_80192D84(tr, idx);
            if (src != 0) {
                register char* _s = src;
                register char* _d = (char*)dst;
                asm { psq_l f0, 0(_s), 0, 6; psq_st f0, 0(_d), 0, 0; psq_l f0, 4(_s), 1, 6; psq_st f0, 8(_d), 1, 0 }
                return;
            }
        } else {
            src = (char*)fn_80192D84(tr, idx);
            if (src != 0) {
                MTH_M_VecCopy(dst, (MTH_tt_Vector3*)src);
                return;
            }
        }
        fn_80017540(dst, lbl_8054F060, lbl_8054F060, lbl_8054F060);
    }
}

// 0x80192D84: address of a track point (0 when the point is hidden); (defined after its caller on purpose).
extern "C" void* fn_80192D84(EVE_tt_Track* tr, unsigned short idx) {
    EVE_tt_Ex* it = (EVE_tt_Ex*)fn_80196688(tr, idx);
    if ((fn_80088C34(tr, it) & 0x2) != 0) {
        return 0;
    }
    if ((tr->u18 & 0x04000000) != 0) {
        return tr->specific + idx * 6;
    }
    if ((tr->u18 & 0x20000) != 0) {
        return tr->specific + idx * 0xc;
    }
    return (char*)it + 8;
}

// 0x80193028: copy a track point (same as fn_80192E28 for the other point lookup fn_80192EC4).
extern "C" void fn_80193028(EVE_tt_Track* tr, unsigned short idx, MTH_tt_Vector3* dst) {
    char* src;
    if (dst != 0) {
        if ((tr->u18 & 0x04000000) != 0) {
            src = (char*)fn_80192EC4(tr, idx);
            if (src != 0) {
                register char* _s = src;
                register char* _d = (char*)dst;
                asm { psq_l f0, 0(_s), 0, 6; psq_st f0, 0(_d), 0, 0; psq_l f0, 4(_s), 1, 6; psq_st f0, 8(_d), 1, 0 }
                return;
            }
        } else {
            src = (char*)fn_80192EC4(tr, idx);
            if (src != 0) {
                MTH_M_VecCopy(dst, (MTH_tt_Vector3*)src);
                return;
            }
        }
        fn_80017540(dst, lbl_8054F060, lbl_8054F060, lbl_8054F060);
    }
}

// 0x80192EC4: address of a track point for the second track channel (0 when hidden).
// (Defined after its caller fn_80193028 on purpose.)
extern "C" void* fn_80192EC4(EVE_tt_Track* tr, unsigned short idx) {
    EVE_tt_Ex* it = (EVE_tt_Ex*)fn_80196688(tr, idx);
    unsigned short f = fn_80088C34(tr, it);
    if ((f & 0x10) != 0) {
        return 0;
    }
    if ((f & 0x2) != 0) {
        return 0;
    }
    if ((int)idx == (int)tr->count8 - 2) {
        if ((tr->u18 & 0x04000000) != 0) {
            return tr->specific;
        }
        if ((tr->u18 & 0x20000) != 0) {
            return tr->specific;
        }
        return (char*)tr->items + 8;
    }
    if ((tr->u18 & 0x20000) != 0) {
        if ((tr->u18 & 0x80000000) == 0 && (it->ua & 0x80) != 0) {
            return (char*)it->pc + 8;
        }
        if ((tr->u18 & 0x04000000) != 0) {
            return tr->specific + idx * 6 + 6;
        }
        return tr->specific + idx * 0xc + 0xc;
    }
    if ((it->u16 & 0x2) != 0) {
        return 0;
    }
    if ((it->u16 & 0x80) != 0) {
        return (char*)it->p18 + 8;
    }
    return (char*)it + 0x1c;
}

// 0x801930C4: load one point of a track (value triple, optionally its curve/quantized form) from the cursor.
extern "C" unsigned long* fn_801930C4(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx, unsigned long* cur, unsigned short* ps) {
    unsigned long* sp8;
    long v28 = 0;
    EVE_tt_Ex* it;
    sp8 = cur;
    if ((lt->flags8 & 0x8) != 0 && (int)idx == (int)tr->count8 - 1) {
        v28 = 1;
    }
    sp8 = (unsigned long*)fn_8018DCE8(lt, tr, idx, cur, ps);
    if (v28 != 0 && (*(unsigned long*)((char*)lt + 0x14)) >= 0xd) {
        return sp8;
    }
    if ((tr->u18 & 0x20000) != 0) {
        MTH_tt_Vector3* r28 = 0;
        short* r29 = 0;
        it = (EVE_tt_Ex*)fn_80196688(tr, idx);
        unsigned long q = tr->u18 & 0x04000000;
        if (q != 0) {
            r29 = (short*)(tr->specific + idx * 6);
        }
        if (q == 0) {
            r28 = (MTH_tt_Vector3*)(tr->specific + idx * 0xc);
        }
        if ((fn_80088C34(tr, it) & 0x800) != 0) {
            if ((tr->u18 & 0x04000000) != 0) {
                r29[0] = 0;
                r29[1] = 0;
                r29[2] = 0;
            } else {
                fn_8001594C(r28);
            }
        } else if ((tr->u18 & 0x04000000) != 0) {
            r29[0] = Priv_Readi16((void**)&sp8, 2, 0);
            r29[1] = Priv_Readi16((void**)&sp8, 2, 0);
            r29[2] = Priv_Readi16((void**)&sp8, 2, 0);
        } else {
            fn_8002CE84(r28, &sp8, 2, 0);
        }
    } else {
        it = (EVE_tt_Ex*)fn_80196688(tr, idx);
        if ((*(unsigned long*)((char*)lt + 0x14)) <= 6) {
            MTH_M_VecCopy((MTH_tt_Vector3*)((char*)it + 8), &lbl_804BEB78);
        } else if ((*(unsigned short*)((char*)it + 2) & 0x800) != 0) {
            fn_8001594C((char*)it + 8);
        } else {
            fn_8002CE84((char*)it + 8, &sp8, 2, 0);
        }
        if ((*(unsigned long*)((char*)lt + 0x14)) <= 9) {
            unsigned short v = *(unsigned short*)((char*)it + 2);
            if ((v & 0x200) != 0) {
                *(unsigned short*)((char*)it + 2) = (unsigned short)(v | 0x4200);
            }
        }
    }
    return sp8;
}

// 0x801932F8: release the curve of a value item.
void EVE::ValueEvent_Destroy(EVE_tt_Track* tr, unsigned short idx) {
    EVE_tt_ValItem* it = (EVE_tt_ValItem*)(tr->items + (idx & 0xffff) * 0x14);
    if (it->c10 != 0) {
        MTH_CurveDestroy(it->c10);
        it->c10 = 0;
    }
}

// 0x80193344: load one value item (value, optional curve) from the cursor.
unsigned long* EVE::ValueEvent_pu32_Load(EVE_tt_ListTracks* lt, EVE_tt_Track* tr, unsigned short idx,
                                         unsigned long* cur, unsigned short* ps) {
    unsigned long* sp8;
    EVE_tt_ValItem* it;
    sp8 = cur;
    sp8 = fn_8018A2FC(tr, idx, cur, ps);
    it = (EVE_tt_ValItem*)(tr->items + (idx & 0xffff) * 0x14);
    fn_8002CE84(&it->v4, &sp8, 2, 0);
    if (tr->kindC == 8) {
        it->v4 = fn_80026B40(it->v4);
    }
    it->c10 = 0;
    if ((it->u2 & 0x100) != 0) {
        it->c10 = MTH_CurveLoadBuffer(&sp8);
    }
    return sp8;
}
