// ACT morph expression tree (packet D0405): engine 0x8018416C-0x80184834.
// Layouts (raw offsets, from the asm):
//   ACT_MorphChannel (8 bytes): +0x0 unsigned long* values, +0x4 count (read from the cursor, then one u32 per entry).
//   ACT_MorphExpression (0x10): +0x0 vtable, +0x4 ACT_MorphKit*, +0x8 parent node, +0xC MTH_tt_Curve*.
//     vtable: 0x08 dtor(flag), 0x0C Load(ref, kit), 0x10 po_Duplicate(), 0x14 u32_GetExpressionType() const.
//   ACT_MorphExpressionNode (0x18): +0x10 child count, +0x14 children (8 bytes each: curve, expr).
//     vtable slot 0x18 = pt_GetChildCurve(i).
//   ACT_MorphExpressionFolder (0x18): node with its own vtable, no fields.
//   ACT_MorphExpressionTarget (0x18): +0x10 long (-1 default), +0x14 u32.
//   ACT_MorphKit: +0x0 u16 count, +0x124 ACT_MorphExpression** table (indexed by a cursor u32).
// Heap: lbl_804A807C (fn_80076B78 alloc, fn_800404E8 realloc, fn_800403C4 free).
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];                 // engine heap
extern char __vt__25ACT_MorphExpressionFolder[]; // vtable of the folder (its vptr is stored by hand in po_Duplicate)

extern "C" void* fn_80076B78(unsigned long);                       // alloc
extern "C" void fn_800403C4(void*, void*);                         // heap free
extern "C" void* fn_800404E8(void*, void*, unsigned long);         // heap realloc
extern "C" unsigned long fn_8002CCDC(void*, long, long, long);     // read a 32-bit value from the cursor
extern "C" unsigned long fn_8002C964(void*, long, long);           // read a flag from the cursor
extern "C" void fn_8002D720(void*, void*, unsigned long, long, long);
extern "C" void fn_8002DD9C(void*, void*, unsigned char, const char*);

struct MTH_tt_Curve;
struct ACT_MorphExpression;
struct ACT_MorphKit { unsigned short m_count; char pad2[0x122]; ACT_MorphExpression** m_exprs; };  // m_exprs at 0x124
struct ACT_MorphChild { MTH_tt_Curve* curve; ACT_MorphExpression* expr; };

MTH_tt_Curve* MTH_CurveLoadBuffer(unsigned long**);
MTH_tt_Curve* MTH_pt_CurveDuplicate(const MTH_tt_Curve*);
void MTH_CurveDestroy(MTH_tt_Curve*);

extern "C" void* __ct__23ACT_MorphExpressionNodeFv(void*);      // constructors called by symbol (return this)
extern "C" void* __ct__25ACT_MorphExpressionTargetFv(void*);

// ---- 0x8018416C: ACT_MorphChannel::ACT_MorphChannel()
struct ACT_MorphChannel {
    unsigned long* m_values;   // 0x0
    unsigned long m_count;     // 0x4
    ACT_MorphChannel();
    void Load(unsigned long*& ref);
};

ACT_MorphChannel::ACT_MorphChannel() {
    m_values = 0;
    m_count = 0;
}

// ---- 0x8018417C: ACT_MorphChannel::Load(unsigned long*&)
void ACT_MorphChannel::Load(unsigned long*& ref) {
    m_count = fn_8002CCDC(&ref, 2, 0, 0);
    for (unsigned long i = 0; i < m_count; i++) {
        m_values[i] = fn_8002CCDC(&ref, 2, 0, 0);
    }
    fn_8002D720(0, &ref, 0x18, 3, 0);
}

// ---- 0x80184214 .. 0x801842FC: ACT_MorphExpression
struct ACT_MorphExpression {
    virtual ~ACT_MorphExpression() {}
    virtual void Load(unsigned long*& ref, ACT_MorphKit* kit);
    virtual ACT_MorphExpression* po_Duplicate();
    virtual unsigned long u32_GetExpressionType() const;
    ACT_MorphExpression();
    void DuplicateContent(ACT_MorphExpression& dst, const ACT_MorphExpression& src);
    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }

    ACT_MorphKit* m_kit;          // 0x4
    ACT_MorphExpression* m_parent; // 0x8
    MTH_tt_Curve* m_curve;        // 0xC
};

ACT_MorphExpression::ACT_MorphExpression() {
    m_kit = 0;
    m_parent = 0;
    m_curve = 0;
}

// ---- 0x80184234: ACT_MorphExpression::~ACT_MorphExpression() (deleting)
// (the destructor body is empty, the operator delete above is the heap free)

// ---- 0x80184284: ACT_MorphExpression::DuplicateContent(dst, src)
void ACT_MorphExpression::DuplicateContent(ACT_MorphExpression& dst, const ACT_MorphExpression& src) {
    dst.m_kit = src.m_kit;
    dst.m_parent = src.m_parent;
}

// ---- 0x80184298: ACT_MorphExpression::Load(unsigned long*&, ACT_MorphKit*)
void ACT_MorphExpression::Load(unsigned long*& ref, ACT_MorphKit* kit) {
    m_kit = kit;
    fn_8002D720(0, &ref, 0x40, 3, 0);
    if (kit->m_count >= 1) {
        fn_8002DD9C(0, &ref, 1, 0);
    }
}

// ---- 0x801842FC .. 0x8018452C: ACT_MorphExpressionNode
struct ACT_MorphExpressionNode : ACT_MorphExpression {
    virtual ~ACT_MorphExpressionNode();
    virtual void Load(unsigned long*& ref, ACT_MorphKit* kit);
    virtual ACT_MorphExpression* po_Duplicate();
    virtual MTH_tt_Curve* pt_GetChildCurve(unsigned long i) const;
    ACT_MorphExpressionNode();
    void AddChild(ACT_MorphExpression* expr, MTH_tt_Curve* curve);

    unsigned long m_childCount;   // 0x10
    ACT_MorphChild* m_children;   // 0x14
};

ACT_MorphExpressionNode::ACT_MorphExpressionNode() {
    m_childCount = 0;
    m_children = 0;
}

// ---- 0x80184344: ACT_MorphExpressionNode::~ACT_MorphExpressionNode() (deleting)
ACT_MorphExpressionNode::~ACT_MorphExpressionNode() {
    unsigned long i;
    unsigned long count = m_childCount;
    for (i = 0; i < count; i++) {
        MTH_CurveDestroy(pt_GetChildCurve(i));
    }
    fn_800403C4(lbl_804A807C, m_children);
}

// ---- 0x801843E4: pt_GetChildCurve(i)
MTH_tt_Curve* ACT_MorphExpressionNode::pt_GetChildCurve(unsigned long i) const {
    return m_children[i].curve;
}

// ---- 0x801843F4: ACT_MorphExpressionNode::po_Duplicate()
ACT_MorphExpression* ACT_MorphExpressionNode::po_Duplicate() {
    MTH_tt_Curve* c;
    ACT_MorphExpression* e;
    ACT_MorphExpressionNode* p = (ACT_MorphExpressionNode*)fn_80076B78(0x18);
    unsigned long i;
    if (p) {
        p = (ACT_MorphExpressionNode*)__ct__23ACT_MorphExpressionNodeFv(p);
    }
    DuplicateContent(*p, *this);
    for (i = 0; i < m_childCount; i++) {
        e = m_children[i].expr;
        c = MTH_pt_CurveDuplicate(pt_GetChildCurve(i));
        p->AddChild(e->po_Duplicate(), c);
    }
    return p;
}

// ---- 0x801844BC: ACT_MorphExpressionNode::AddChild(expr, curve)
void ACT_MorphExpressionNode::AddChild(ACT_MorphExpression* expr, MTH_tt_Curve* curve) {
    expr->m_parent = this;
    m_children = (ACT_MorphChild*)fn_800404E8(lbl_804A807C, m_children, (m_childCount + 1) * 8);
    unsigned long n = m_childCount;
    m_childCount = n + 1;
    ACT_MorphChild* slot = &m_children[n];
    slot->expr = expr;
    slot->curve = curve;
}

// ---- 0x8018452C: ACT_MorphExpressionNode::Load(unsigned long*&, ACT_MorphKit*)
void ACT_MorphExpressionNode::Load(unsigned long*& ref, ACT_MorphKit* kit) {
    ACT_MorphExpression::Load(ref, kit);
    if (m_kit->m_count <= 1) {
        if ((unsigned char)fn_8002C964(&ref, 2, 0)) {
            m_curve = MTH_CurveLoadBuffer(&ref);
        }
    }
    unsigned long count = fn_8002CCDC(&ref, 2, 0, 0);
    for (unsigned long i = 0; i < count; i++) {
        unsigned long t = fn_8002CCDC(&ref, 2, 0, 0);
        MTH_tt_Curve* curve;
        if (m_kit->m_count >= 2) {
            if ((unsigned char)fn_8002C964(&ref, 2, 0)) {
                curve = MTH_CurveLoadBuffer(&ref);
            } else {
                curve = 0;
            }
        } else {
            curve = 0;
        }
        AddChild(kit->m_exprs[t], curve);
    }
}

// ---- 0x80184638: ACT_MorphExpressionFolder::po_Duplicate()
struct ACT_MorphExpressionFolder : ACT_MorphExpressionNode {
    virtual ACT_MorphExpression* po_Duplicate();
};

ACT_MorphExpression* ACT_MorphExpressionFolder::po_Duplicate() {
    ACT_MorphExpressionFolder* p = (ACT_MorphExpressionFolder*)fn_80076B78(0x18);
    if (p) {
        __ct__23ACT_MorphExpressionNodeFv(p);
        *(void**)p = __vt__25ACT_MorphExpressionFolder;
    }
    DuplicateContent(*p, *this);
    return p;
}

// ---- 0x80184698 .. 0x80184734: ACT_MorphExpressionTarget
struct ACT_MorphExpressionTarget : ACT_MorphExpression {
    virtual ~ACT_MorphExpressionTarget();
    virtual void Load(unsigned long*& ref, ACT_MorphKit* kit);
    virtual ACT_MorphExpression* po_Duplicate();
    virtual unsigned long u32_GetExpressionType() const;
    ACT_MorphExpressionTarget();

    long m_id;                    // 0x10 (-1 by default)
    unsigned long m_value;        // 0x14
};

ACT_MorphExpressionTarget::ACT_MorphExpressionTarget() {
    m_id = -1;
    m_value = 0;
}

// ---- 0x801846E4: ACT_MorphExpressionTarget::~ACT_MorphExpressionTarget() (deleting)
ACT_MorphExpressionTarget::~ACT_MorphExpressionTarget() {
}

// ---- 0x80184734: ACT_MorphExpressionTarget::po_Duplicate()
ACT_MorphExpression* ACT_MorphExpressionTarget::po_Duplicate() {
    ACT_MorphExpressionTarget* p = (ACT_MorphExpressionTarget*)fn_80076B78(0x18);
    if (p) {
        p = (ACT_MorphExpressionTarget*)__ct__25ACT_MorphExpressionTargetFv(p);
    }
    DuplicateContent(*p, *this);
    p->m_id = m_id;
    p->m_value = m_value;
    return p;
}

// ---- 0x8018479C: ACT_MorphExpressionTarget::Load(unsigned long*&, ACT_MorphKit*)
void ACT_MorphExpressionTarget::Load(unsigned long*& ref, ACT_MorphKit* kit) {
    ACT_MorphExpression::Load(ref, kit);
    m_id = fn_8002CCDC(&ref, 2, 0, 0);
    m_value = fn_8002CCDC(&ref, 2, 0, 0);
    if (m_kit->m_count <= 1) {
        if (fn_8002CCDC(&ref, 2, 0, 0)) {
            m_curve = MTH_CurveLoadBuffer(&ref);
        }
    }
}

// ---- 0x80184834: ACT_MorphExpressionTarget::u32_GetExpressionType() const (R4 name; packet keeps the fn_ symbol)
extern "C" unsigned long fn_80184834() {
    return 2;
}
