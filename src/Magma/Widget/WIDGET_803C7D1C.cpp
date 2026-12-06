// Magma widget packet D0661 (speed mode = default "magma" profile, no include).
// A widget node calls its child node (pointer at +8) through virtual slots:
// 0x48 GetRect (4 shorts), 0x4C, 0x58/0x5C point transforms, 0x1C/0x24 child-to-child calls.

class WidgetNode {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(WidgetNode* other);      // 0x1C
    virtual void v6();
    virtual void v7(WidgetNode* other);      // 0x24
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16(short* rect);           // 0x48: rect of 4 shorts
    virtual void v17(void* out);             // 0x4C
    virtual void v18();
    virtual void v19();
    virtual void v20(short* pt);             // 0x58: transform point (2 shorts)
    virtual void v21(short* pt);             // 0x5C: transform point (2 shorts)
};

static inline WidgetNode* WidgetChild(const WidgetNode* n) { return *(WidgetNode**)((char*)n + 8); }

extern unsigned long lbl_80551420;

extern "C" void fn_80403580(short* in, short* out);

extern "C" unsigned long fn_803C7D1C() { return lbl_80551420; }

// 0x803C7D24: transform the four corners of the rect of this node by the child; out = 4 points
extern "C" void fn_803C7D24(WidgetNode* self, short* out) {
    short p14[2], p10[2], pc[2], p8[2], r[4];
    r[0] = 0; r[1] = 0; r[2] = 0; r[3] = 0;
    p14[0] = 0; p14[1] = 0;
    p10[0] = 0; p10[1] = 0;
    pc[0] = 0; pc[1] = 0;
    p8[0] = 0; p8[1] = 0;
    self->v16(r);
    p14[0] = r[0]; p14[1] = r[2];
    p10[0] = r[1]; p10[1] = r[2];
    pc[0] = r[0]; pc[1] = r[3];
    p8[0] = r[1]; p8[1] = r[3];
    WidgetChild(self)->v20(p14);
    WidgetChild(self)->v20(p10);
    WidgetChild(self)->v20(pc);
    WidgetChild(self)->v20(p8);
    out[0] = p14[0]; out[1] = p14[1];
    out[2] = p10[0]; out[3] = p10[1];
    out[4] = pc[0]; out[5] = pc[1];
    out[6] = p8[0]; out[7] = p8[1];
}

// NONMATCHING: 98.7% register allocation of the rect/point compares
// 0x803C7E70: is the point (pt[0], pt[1]), transformed by the child, inside this node's rect (either order)?
extern "C" long fn_803C7E70(WidgetNode* self, short* pt) {
    short r[4];
    r[0] = 0; r[1] = 0; r[2] = 0; r[3] = 0;
    self->v16(r);
    short p[2];
    p[0] = pt[0];
    p[1] = pt[1];
    WidgetChild(self)->v21(p);
    long res = 0;
    long var_r4, var_r5 = 1, var_r4_2, var_r4_3, var_r4_4, var_r5_2;
    var_r4 = 0;
    if (p[0] >= r[0] && p[0] <= r[1]) var_r4 = 1;
    if (var_r4 == 0) {
        var_r4_2 = 0;
        if (p[0] <= r[0] && p[0] >= r[1]) var_r4_2 = 1;
        if (var_r4_2 == 0) var_r5 = 0;
    }
    if (var_r5 != 0) {
        var_r5_2 = 1;
        var_r4_3 = 0;
        if (p[1] >= r[2] && p[1] <= r[3]) var_r4_3 = 1;
        if (var_r4_3 == 0) {
            var_r4_4 = 0;
            if (p[1] <= r[2] && p[1] >= r[3]) var_r4_4 = 1;
            if (var_r4_4 == 0) var_r5_2 = 0;
        }
        if (var_r5_2 != 0) res = 1;
    }
    return res;
}

// 0x803C7FBC: copy the four shorts at +0x24 of the child into out
extern "C" short* fn_803C7FBC(WidgetNode* self, short* out) {
    short* rc = (short*)((char*)WidgetChild(self) + 0x24);
    out[0] = rc[0]; out[1] = rc[1]; out[2] = rc[2]; out[3] = rc[3];
    return out;
}

extern "C" long fn_803C7FE8() { return 0; }
extern "C" long fn_803C7FF0() { return 0; }
extern "C" long fn_803C7FF8() { return 0; }
extern "C" long fn_803C8000() { return 0; }
extern "C" long fn_803C8008() { return 0; }
extern "C" long fn_803C8010() { return 0; }
extern "C" long fn_803C8018() { return 0; }
extern "C" long fn_803C8020() { return 0; }
extern "C" void fn_803C8028() {}
extern "C" void fn_803C802C() {}

// 0x803C8030: centre x and a fixed fraction of y of the rect the child reports, packed as (x << 16) | y
// NONMATCHING: 98.3% the original reloads b[0] and b[2] from memory in a different order (register allocation only)
extern "C" long fn_803C8030(WidgetNode* self) {
    short a[8];
    a[0] = 0; a[1] = 0; a[2] = 0; a[3] = 0; a[4] = 0; a[5] = 0; a[6] = 0; a[7] = 0;
    self->v17(a);
    short b[4];
    b[0] = 0; b[1] = 0; b[2] = 0; b[3] = 0;
    fn_80403580(a, b);
    short pt[2];
    pt[0] = (short)(b[0] + (short)(*(volatile short*)&b[1] - *(volatile short*)&b[0]) / 2);
    short q = (short)(b[3] - *(volatile short*)&b[2]) / 4;
    pt[1] = (short)(b[3] - q);
    return *(long*)pt;
}

// 0x803C8100: out->+0x10 = this->+0xC, then child->v17(out) (tail call)
extern "C" void fn_803C8100(WidgetNode* self, void* out) {
    *(long*)((char*)out + 0x10) = *(long*)((char*)self + 0xc);
    WidgetChild(self)->v17(out);
}

// 0x803C811C: child(self)->v7(child(other)) (tail call)
extern "C" void fn_803C811C(WidgetNode* self, WidgetNode* other) {
    WidgetChild(self)->v7(WidgetChild(other));
}

// 0x803C8134 / 0x803C8150: other->v5(self) (tail call with swapped arguments)
extern "C" void fn_803C8134(WidgetNode* self, WidgetNode* other) { other->v5(self); }
extern "C" void fn_803C8150(WidgetNode* self, WidgetNode* other) { other->v5(self); }

extern "C" void fn_803C816C() {}

extern "C" long fn_803C8170() { return 1; }
