// ACT morph expression tree, kit loader and morph slots (packet D0459): engine 0x8018483C-0x801852A0.
// Layouts (raw offsets, from the asm):
//   ACT_MorphKit (0x928+0x938): +0x0 u16 m_count, +0x4 ACT_MorphChannel*[64], +0x104 target count (u32, copy at +0x108),
//     +0x10C ACT_MorphTarget** (count +0x104), +0x110 slot count (copy +0x114), +0x118 ACT_MorphSlot**,
//     +0x11C expression count (copy +0x120), +0x124 ACT_MorphExpression**, +0x128 ACT_MorphExpression*[0x200]
//     (indexed by the value read in Load), +0x928 record count (copy +0x92C), +0x930 records of 3 words.
//   ACT_MorphExpression (0x10): +0x4 kit, +0x8 parent node, +0xC curve. Virtual slots: 0x8 dtor(flag),
//     0xC u32_GetExpressionType() const (0 node, 1 folder, 2 target), 0x10 po_Duplicate(), 0x14 Load(ref, kit),
//     0x18 pt_GetChildCurve(i) const, 0x1C SetChildCurve(i, curve).
//   ACT_MorphExpressionNode (0x18): +0x10 child count, +0x14 children (8 bytes each: curve, expr).
//   ACT_MorphSlot (0x10): +0x0 u16, +0x4 count (copy +0x8), +0xC ACT_MorphVis* array.
//   ACT_MorphVis (4): +0x0 u16.   ACT_MorphTarget (8): +0x0 type, +0x4 value.
//   ACT_MorphChannel (8): +0x0 values, +0x4 count (defined in ACT_8018416C.cpp).
// Heap: lbl_804A807C (fn_8001CBD8 alloc, fn_800403C4 free).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                   // engine heap
extern char __vt__25ACT_MorphExpressionFolder[];   // folder vtable (its vptr is stored by hand in Load)

extern "C" void* fn_8001CBD8(void*, unsigned long);                // heap alloc (heap, size)
extern "C" void fn_800403C4(void*, void*);                         // heap free (heap, ptr)
extern "C" unsigned short fn_8002CC1C(void*, long, long);          // read a 16-bit value from the cursor
extern "C" unsigned long fn_8002C964(void*, long, long);           // read a flag from the cursor
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);     // read a 32-bit value from the cursor
extern "C" void fn_8002D720(void*, void*, unsigned long, long, long);
extern "C" void fn_800068C0(const char*, ...);                     // debug print
extern "C" void* memset(void* p, int c, unsigned long n);

struct MTH_tt_Curve;
struct ACT_MorphKit;
struct ACT_MorphChannel;
struct ACT_MorphTarget;
struct ACT_MorphSlot;
struct ACT_MorphVis;
struct ACT_MorphExpression;
struct ACT_MorphExpressionNode;
struct ACT_MorphChild { MTH_tt_Curve* curve; ACT_MorphExpression* expr; };
struct ACT_MorphRec { unsigned long w[3]; };

extern "C" void* __ct__16ACT_MorphChannelFv(void*);
extern "C" void Load__16ACT_MorphChannelFRPUl(ACT_MorphChannel*, unsigned long*&);
extern "C" void* __ct__23ACT_MorphExpressionNodeFv(void*);
extern "C" void* __ct__25ACT_MorphExpressionTargetFv(void*);
extern "C" void* __ct__15ACT_MorphTargetFQ215ACT_MorphTarget7en_Type(void*, long);
extern "C" void* __dt__13ACT_MorphSlotFv(void*, short);

// ---- ACT_MorphKit (0x8018483C .. 0x80184BAC)
struct ACT_MorphKit {
    unsigned short m_count;                  // 0x0
    ACT_MorphChannel* m_channels[64];        // 0x4
    unsigned long m_targetCount;             // 0x104
    unsigned long m_targetCount2;            // 0x108
    ACT_MorphTarget** m_targets;             // 0x10C
    unsigned long m_slotCount;               // 0x110
    unsigned long m_slotCount2;              // 0x114
    ACT_MorphSlot** m_slots;                 // 0x118
    unsigned long m_exprCount;               // 0x11C
    unsigned long m_exprCount2;              // 0x120
    ACT_MorphExpression** m_exprs;           // 0x124
    ACT_MorphExpression* m_exprByIndex[0x200]; // 0x128
    unsigned long m_recCount;                // 0x928
    unsigned long m_recCount2;               // 0x92C
    ACT_MorphRec* m_recs;                    // 0x930

    ACT_MorphKit();
    ~ACT_MorphKit();
    void ClearChannels();
    void ClearTargets();
    void ClearExpressions();
    void Load(unsigned long* ref);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

// ---- ACT_MorphExpression (vtable order as the Load loops call it; bodies live in ACT_8018416C.cpp)
struct ACT_MorphExpression {
    virtual ~ACT_MorphExpression();
    virtual unsigned long u32_GetExpressionType() const;
    virtual ACT_MorphExpression* po_Duplicate();
    virtual void Load(unsigned long*& ref, ACT_MorphKit* kit);
    virtual MTH_tt_Curve* pt_GetChildCurve(unsigned long i) const;
    virtual void SetChildCurve(unsigned long i, MTH_tt_Curve* curve);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    ACT_MorphKit* m_kit;           // 0x4
    ACT_MorphExpression* m_parent; // 0x8
    MTH_tt_Curve* m_curve;         // 0xC
};

struct ACT_MorphExpressionNode : ACT_MorphExpression {
    virtual ~ACT_MorphExpressionNode();
    virtual void SetChildCurve(unsigned long i, MTH_tt_Curve* curve);

    unsigned long m_childCount;    // 0x10
    ACT_MorphChild* m_children;    // 0x14
};

struct ACT_MorphExpressionFolder : ACT_MorphExpressionNode {
    virtual ~ACT_MorphExpressionFolder();
};

// ---- ACT_MorphTarget, ACT_MorphSlot, ACT_MorphVis
struct ACT_MorphTarget {
    enum en_Type { en_Type_0 = 0 };  // type values not recovered
    en_Type m_type;                  // 0x0
    unsigned long m_value;           // 0x4
    ACT_MorphTarget(en_Type type);
    static unsigned long e_LoadType(unsigned long*& ref);
    void Load(unsigned long*& ref);
};

struct ACT_MorphSlot {
    unsigned short m_u16;            // 0x0
    unsigned long m_count;           // 0x4
    unsigned long m_count2;          // 0x8
    ACT_MorphVis** m_vis;            // 0xC
    ~ACT_MorphSlot();
    void Load(unsigned long*& ref);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
};

struct ACT_MorphVis {
    unsigned short m_flag;           // 0x0
    void Load(unsigned long*& ref);
};

// ---- 0x8018483C: ACT_MorphExpressionFolder::SetChildCurve (empty leaf)
extern "C" void fn_8018483C() {}

// ---- 0x80184840: ACT_MorphExpressionFolder::pt_GetChildCurve(unsigned long) const
extern "C" void* fn_80184840() { return 0; }

// ---- 0x80184848: ACT_MorphExpressionFolder::u32_GetExpressionType() const
extern "C" unsigned long fn_80184848() { return 1; }

// ---- 0x80184850: ACT_MorphExpressionNode::SetChildCurve(unsigned long, MTH_tt_Curve*)
void ACT_MorphExpressionNode::SetChildCurve(unsigned long i, MTH_tt_Curve* curve) {
    m_children[i].curve = curve;
}

// ---- 0x80184860: ACT_MorphExpressionNode::u32_GetExpressionType() const
extern "C" unsigned long fn_80184860() { return 0; }

// ---- 0x80184868: ACT_MorphExpressionFolder::~ACT_MorphExpressionFolder() (deleting)
ACT_MorphExpressionFolder::~ACT_MorphExpressionFolder() {}

// ---- 0x801848C4: ACT_MorphKit::ACT_MorphKit()
ACT_MorphKit::ACT_MorphKit() {
    m_targetCount = 0;
    m_targetCount2 = 0;
    m_targets = 0;
    m_slotCount = 0;
    m_slotCount2 = 0;
    m_slots = 0;
    m_exprCount = 0;
    m_exprCount2 = 0;
    m_exprs = 0;
    m_recCount = 0;
    m_recCount2 = 0;
    m_recs = 0;
    memset(&m_channels[0], 0, 0x100);
    memset(&m_exprByIndex[0], 0, 0x800);
}

// ---- 0x80184944: ACT_MorphKit::~ACT_MorphKit() (deleting)
ACT_MorphKit::~ACT_MorphKit() {
    ClearChannels();
    ClearTargets();
    ClearExpressions();
    if (m_targets) fn_800403C4(lbl_804A807C, m_targets);
    if (m_slots) fn_800403C4(lbl_804A807C, m_slots);
    if (m_recs) fn_800403C4(lbl_804A807C, m_recs);
    if (m_exprs) fn_800403C4(lbl_804A807C, m_exprs);
}

// ---- 0x80184A0C: ACT_MorphKit::ClearChannels()
void ACT_MorphKit::ClearChannels() {
    for (unsigned long i = 0; i < 0x40; i++) {
        if (m_channels[i]) fn_800403C4(lbl_804A807C, m_channels[i]);
    }
    memset(&m_channels[0], 0, 0x100);
}

// ---- 0x80184A78: ACT_MorphKit::ClearTargets()
void ACT_MorphKit::ClearTargets() {
    unsigned long i;
    for (i = 0; i < m_targetCount; i++) {
        fn_800403C4(lbl_804A807C, m_targets[i]);
        m_targets[i] = 0;
    }
    m_targetCount = 0;
    for (i = 0; i < m_slotCount; i++) {
        __dt__13ACT_MorphSlotFv(m_slots[i], 1);
        m_slots[i] = 0;
    }
    m_slotCount = 0;
    m_recCount = 0;
}

// ---- 0x80184B2C: ACT_MorphKit::ClearExpressions()
void ACT_MorphKit::ClearExpressions() {
    unsigned long i;
    for (i = 0; i < m_exprCount; i++) {
        delete m_exprs[i];
        m_exprs[i] = 0;
    }
    m_exprCount = 0;
}

// ---- 0x80184BAC: ACT_MorphKit::Load(unsigned long*)
void ACT_MorphKit::Load(unsigned long* ref) {
    unsigned long i;
    unsigned long count;
    m_count = fn_8002CC1C(&ref, 2, 0);
    unsigned char channelCount = (unsigned char)fn_8002C964(&ref, 2, 0);
    for (i = 0; i < channelCount; i++) {
        unsigned long k = (unsigned char)fn_8002C964(&ref, 2, 0);
        ACT_MorphChannel* ch = (ACT_MorphChannel*)fn_8001CBD8(lbl_804A807C, 8);
        if (ch) ch = (ACT_MorphChannel*)__ct__16ACT_MorphChannelFv(ch);
        m_channels[k] = ch;
        Load__16ACT_MorphChannelFRPUl(m_channels[k], ref);
    }

    count = fn_8002CCDC(&ref, 2, 0, 0);
    m_targetCount2 = count;
    m_targetCount = count;
    m_targets = (ACT_MorphTarget**)fn_8001CBD8(lbl_804A807C, count * 4);
    for (i = 0; i < m_targetCount; i++) {
        ACT_MorphTarget* t = (ACT_MorphTarget*)fn_8001CBD8(lbl_804A807C, 8);
        if (t) t = (ACT_MorphTarget*)__ct__15ACT_MorphTargetFQ215ACT_MorphTarget7en_Type(t, ACT_MorphTarget::e_LoadType(ref));
        m_targets[i] = t;
        m_targets[i]->Load(ref);
    }

    count = fn_8002CCDC(&ref, 2, 0, 0);
    m_slotCount2 = count;
    m_slotCount = count;
    m_slots = (ACT_MorphSlot**)fn_8001CBD8(lbl_804A807C, count * 4);
    for (i = 0; i < m_slotCount; i++) {
        ACT_MorphSlot* s = (ACT_MorphSlot*)fn_8001CBD8(lbl_804A807C, 0x10);
        if (s) {
            s->m_count = 0;
            s->m_count2 = 0;
            s->m_vis = 0;
        }
        m_slots[i] = s;
        m_slots[i]->Load(ref);
    }

    count = fn_8002CCDC(&ref, 2, 0, 0);
    m_recCount2 = count;
    m_recCount = count;
    m_recs = (ACT_MorphRec*)fn_8001CBD8(lbl_804A807C, count * 12);
    for (i = 0; i < m_recCount; i++) {
        m_recs[i].w[0] = fn_8002CCDC(&ref, 2, 0, 0);
        m_recs[i].w[1] = fn_8002CCDC(&ref, 2, 0, 0);
        m_recs[i].w[2] = fn_8002CCDC(&ref, 2, 0, 0);
    }

    count = fn_8002CCDC(&ref, 2, 0, 0);
    m_exprCount2 = count;
    m_exprCount = count;
    m_exprs = (ACT_MorphExpression**)fn_8001CBD8(lbl_804A807C, count * 4);
    for (i = 0; i < m_exprCount; i++) {
        unsigned long type = fn_8002CCDC(&ref, 2, 0, 0);
        if (type == 0) {
            ACT_MorphExpression* e = (ACT_MorphExpression*)fn_8001CBD8(lbl_804A807C, 0x18);
            if (e) e = (ACT_MorphExpression*)__ct__23ACT_MorphExpressionNodeFv(e);
            m_exprs[i] = e;
        } else if (type == 1) {
            ACT_MorphExpression* e = (ACT_MorphExpression*)fn_8001CBD8(lbl_804A807C, 0x18);
            if (e) {
                __ct__23ACT_MorphExpressionNodeFv(e);
                *(void**)e = __vt__25ACT_MorphExpressionFolder;
            }
            m_exprs[i] = e;
        } else if (type == 2) {
            ACT_MorphExpression* e = (ACT_MorphExpression*)fn_8001CBD8(lbl_804A807C, 0x18);
            if (e) e = (ACT_MorphExpression*)__ct__25ACT_MorphExpressionTargetFv(e);
            m_exprs[i] = e;
        } else {
            fn_800068C0("[ACT]ERR5051: Unknown Expression Type!\n");
            return;
        }
    }

    for (i = 0; i < m_exprCount; i++) {
        m_exprs[i]->Load(ref, this);
        if (m_exprs[i]->u32_GetExpressionType() == 0) {
            unsigned long v = fn_8002CCDC(&ref, 2, 0, 0);
            if (v <= 0x1FF) m_exprByIndex[v] = m_exprs[i];
        }
    }

    if (m_count <= 1) {
        for (i = 0; i < m_exprCount; i++) {
            ACT_MorphExpression* e = m_exprs[i];
            if (e->m_curve) {
                unsigned long type = e->u32_GetExpressionType();
                if (type == 0 || type == 2) {
                    ACT_MorphExpressionNode* parent = (ACT_MorphExpressionNode*)e->m_parent;
                    unsigned long j = 0;
                    while (j < parent->m_childCount && parent->m_children[j].expr != e) {
                        j++;
                    }
                    parent->SetChildCurve(j, e->m_curve);
                    e->m_curve = 0;
                }
            }
        }
    }
}

// ---- 0x8018508C: ACT_MorphSlot::~ACT_MorphSlot() (deleting)
ACT_MorphSlot::~ACT_MorphSlot() {
    unsigned long i;
    for (i = 0; i < m_count; i++) {
        fn_800403C4(lbl_804A807C, m_vis[i]);
    }
    fn_800403C4(lbl_804A807C, m_vis);
}

// ---- 0x80185120: ACT_MorphSlot::Load(unsigned long*&)
void ACT_MorphSlot::Load(unsigned long*& ref) {
    unsigned long i;
    m_u16 = fn_8002CC1C(&ref, 2, 0);
    m_count2 = fn_8002CCDC(&ref, 2, 0, 0);
    m_count = m_count2;
    m_vis = (ACT_MorphVis**)fn_8001CBD8(lbl_804A807C, m_count * 4);
    for (i = 0; i < m_count; i++) {
        ACT_MorphVis* v = (ACT_MorphVis*)fn_8001CBD8(lbl_804A807C, 4);
        if (v) v->m_flag = 0;
        m_vis[i] = v;
        m_vis[i]->Load(ref);
    }
}

// ---- 0x801851E8: ACT_MorphTarget::ACT_MorphTarget(en_Type)
ACT_MorphTarget::ACT_MorphTarget(en_Type type) {
    m_type = type;
    m_value = 0;
}

// ---- 0x801851F8: ACT_MorphTarget::e_LoadType(unsigned long*&) (static)
unsigned long ACT_MorphTarget::e_LoadType(unsigned long*& ref) {
    return fn_8002CCDC(&ref, 2, 0, 0);
}

// ---- 0x80185208: ACT_MorphTarget::Load(unsigned long*&)
void ACT_MorphTarget::Load(unsigned long*& ref) {
    m_value = fn_8002CCDC(&ref, 2, 0, 0);
    fn_8002D720(0, &ref, 0x40, 3, 0);
}

// ---- 0x80185264: ACT_MorphVis::Load(unsigned long*&)
void ACT_MorphVis::Load(unsigned long*& ref) {
    m_flag = fn_8002CC1C(&ref, 2, 0);
}
