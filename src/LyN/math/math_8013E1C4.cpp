// COB navigation link / node tables and silhouette tests, engine functions 0x8013E1C4-0x80140594 (packet D0284).
// COB_tt_Layer (navigation layer): u0C static node count, u0E static node capacity, p7C static nodes (stride 0x40),
// u10 dyn node count, u12 dyn node capacity, u14 dyn node free head, p80 dyn nodes; u1C static link count / dyn base,
// u1E static link capacity, p84 link-ref table (stride 0x18), p88 static links, u20 dyn link count, u22 dyn link
// capacity, u24 dyn link free head, p8C dyn links (stride 0x28); u26/u28/u2A external link count/capacity/free head,
// p90 external links (stride 0x14); p94 walls (COB_tt_NavWall_, stride 0x24).
#include "LyN/lyn.h"

struct SCR;
struct COB_tt_Vector3 { short x; short y; float z; };         // 8 bytes (also the wall point records)

struct COB_tt_NavWall_ {
    unsigned short u0;                 // +0x00 point count of the wall polygon
    unsigned short u2;                 // +0x02 cutter count
    unsigned short u4;
    unsigned short u6;
    unsigned long u8;
    void* pC;
    unsigned short* p10;
    unsigned long* p14;
    void* p18;
    COB_tt_Vector3* p1C;               // +0x1C wall points (8-byte records)
    void* p20;
};

struct COB_tt_NavNode_ {               // 0x40 bytes
    COB_tt_Vector3* p0;                // +0x00 node position (x, y as shorts)
    char p4[6];
    unsigned short u0A;                // +0x0A wall index (0xFFFF = none)
    unsigned short u0C;                // +0x0C point index on that wall
    unsigned short u0E;                // +0x0E link list count
    unsigned short u10;                // +0x10 node capacity of p2C
    char p12[2];
    unsigned long u14;                 // +0x14 flags (0x2 = active)
    void* p18;                         // +0x18 (passed to the silhouette / visibility test)
    char p1C[0x2C - 0x1C];
    unsigned short* p2C;               // +0x2C link list (u16)
    char p30[4];
    unsigned short u34[2];             // +0x34 silhouette point count per list (list = 0 / 1)
    void* p38;
    void* p3C;
};

struct COB_tt_NavLinkE_ {              // 0x28 bytes
    unsigned short u0;                 // +0x00 node index A (0xFFFF = none)
    unsigned short u2;                 // +0x02 node index B
    unsigned short u4;                 // +0x04 cutter count
    unsigned short u6;
    unsigned short u8;                 // +0x08 triangle count (free-list next while free)
    char pA[2];
    unsigned long u0C;                 // +0x0C flags (0x8 = free, 0x4 / 0x80 tested by fn_8013F950)
    unsigned long u10;                 // +0x10 (SCR* / flags word tested against the lbl_804B2AF0 masks)
    SCR* u14;                          // +0x14 script handler (used when flag 0x4 is set)
    float u18;                         // +0x18 link length (sum of the segment lengths)
    unsigned short* p1C;               // +0x1C cutter list
    unsigned long* p20;                // +0x20 triangle list (packed: low byte, then index << 8)
    void* p24;                         // +0x24 second table (12-byte records, count - 1 entries)
};

struct COB_tt_ExtRef_ { unsigned short u0; char p2[0x16]; };   // 0x18 bytes, +0x00 u16 link index

struct COB_tt_Ext_ {                   // 0x14 bytes
    unsigned short u0;                 // +0x00 (0xFFFF = none)
    unsigned short u2;                 // +0x02 next free index
    unsigned short u4;                 // +0x04 ref index a
    unsigned short u6;                 // +0x06 ref index b
    unsigned long u8;                  // +0x08
    float fC;                          // +0x0C
    unsigned long u10;                 // +0x10 (SCR* / nonzero = in use)
};

struct COB_tt_Layer {
    char p0[0x0C];
    unsigned short u0C;
    unsigned short u0E;
    unsigned short u10;
    unsigned short u12;
    unsigned short u14;
    char p16[0x1C - 0x16];
    unsigned short u1C;
    unsigned short u1E;
    unsigned short u20;
    unsigned short u22;
    unsigned short u24;
    unsigned short u26;
    unsigned short u28;
    unsigned short u2A;
    char p2C[0x7C - 0x2C];
    COB_tt_NavNode_* p7C;              // static node array
    COB_tt_NavNode_* p80;              // dyn node array
    COB_tt_ExtRef_* p84;
    COB_tt_NavLinkE_* p88;             // static link array
    COB_tt_NavLinkE_* p8C;             // dyn link array
    COB_tt_Ext_* p90;                  // external links
    COB_tt_NavWall_* p94;
};

class COB {
public:
    void NavLinkDel(COB_tt_Layer* layer, unsigned short idx);
    void NavLinkLoad(unsigned char** stream, COB_tt_Layer* layer);
    void NavCutterAdd(COB_tt_Layer* layer, unsigned short a, unsigned short b);
    void TriangleNavLinkAdd(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c);
    COB_tt_NavLinkE_* NavLinkGet(COB_tt_Layer* layer, unsigned short idx);
    void NavNodeDel(COB_tt_Layer* layer, unsigned short node);
    char* NavNodeGet(COB_tt_Layer* layer, unsigned short idx);
    COB_tt_NavWall_* NavWallGet(COB_tt_Layer* layer, unsigned short idx);
    void NavCutterDel(COB_tt_Layer* layer, unsigned short a, unsigned short b);
    void TriangleNavLinkDel(COB_tt_Layer* layer, unsigned long a, unsigned long b, unsigned short c);
    unsigned short NavLinkAdd(COB_tt_Layer* layer, unsigned short a, unsigned short b, unsigned long c, unsigned long d, float f, SCR* s);
    void NavLinkDynDel(COB_tt_Layer* layer);
    void NavLinkStaticDel(COB_tt_Layer* layer);
    void NavLinkExternalDel(COB_tt_Layer* layer);
    void NavNodeDynDel(COB_tt_Layer* layer);
    void NavNodeStaticDel(COB_tt_Layer* layer);
    int NavNodeInSilhouetteZone(COB_tt_Layer* layer, COB_tt_NavNode_* node, COB_tt_Vector3* v);
    int NavNodeInSilhouetteZone(COB_tt_Layer* layer, COB_tt_NavNode_* node, COB_tt_Vector3* v, unsigned short list);
    void NavNodeSilhouettePosGet(COB_tt_Layer* layer, COB_tt_NavNode_* node, unsigned short a, unsigned short b, MTH_tt_Vector3* out);
    void NavNodeSilhouettePosGet(COB_tt_Layer* layer, COB_tt_NavNode_* node, unsigned short a, unsigned short b, COB_tt_Vector3* out);
};

struct COB_tt_SilRec_ { unsigned short wall; unsigned short pt; float t; };   // 8-byte silhouette record

extern char lbl_804A807C[0x480];       // engine heap
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_800404E8(void* heap, void* old, unsigned long size);
extern "C" void fn_80150350(COB* self, void* wall, unsigned short idx, MTH_tt_Vector3* out);
extern "C" void fn_801503F4(COB* self, void* wall, unsigned short idx, MTH_tt_Vector3* out);
extern "C" void fn_8013EECC(COB* self, COB_tt_Layer* layer, unsigned short i);
extern "C" void fn_8013EE88(COB* self, COB_tt_Layer* layer);
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" unsigned short fn_8002CC1C(unsigned char** s, int size, int flags);
extern "C" unsigned long fn_8002CCDC(unsigned char** s, int size, int flags, int extra);
extern "C" float fn_8002CE54(unsigned char** s, int size, int flags);
extern "C" void fn_8002CE84(void* out, unsigned char** s, int size, int flags);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" float PSVECMag(MTH_tt_Vector3* v);
extern "C" void fn_80010CE0(MTH_tt_Vector3* out, const MTH_tt_Vector3* a, const MTH_tt_Vector3* b);
extern MTH_tt_Vector3* lbl_8054DED8;
void COB_Vec3Sub(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const COB_tt_Vector3* b);
extern unsigned short lbl_8054DED0;
extern unsigned long* lbl_8054DED4;
void COB_Vec3Copy(COB_tt_Vector3* d, const COB_tt_Vector3* s);
extern "C" long fn_8015272C(COB* self, void* p);
extern "C" int fn_80147A28(COB* self, COB_tt_Layer* layer, COB_tt_NavLinkE_* link, unsigned short cutter, unsigned long flags, unsigned long a, unsigned long b);
extern unsigned short lbl_8054DEC4;
extern unsigned short* lbl_8054DEC8;
struct COB_tt_Pond_ { char p0[4]; unsigned long u4; unsigned long u8; };
extern COB_tt_Pond_ lbl_804B2AF0;

void COB::NavLinkDynDel(COB_tt_Layer* layer) {
    for (unsigned short i = 0; layer->u20 != 0 && i < layer->u22; i++) {
        COB_tt_NavLinkE_* e = (COB_tt_NavLinkE_*)((char*)layer->p8C + i * 0x28);
        if ((e->u0C & 0x8) == 0) {
            NavLinkDel(layer, (unsigned short)(layer->u1C + i));
        }
    }
    fn_800403C4(lbl_804A807C, layer->p8C);
    layer->p8C = 0;
    layer->u20 = 0;
    layer->u22 = 0;
    layer->u24 = 0xFFFF;
}

void COB::NavLinkStaticDel(COB_tt_Layer* layer) {
    for (unsigned short i = 0; i < layer->u1C; i++) {
        COB_tt_NavLinkE_* e = (COB_tt_NavLinkE_*)((char*)layer->p88 + i * 0x28);
        fn_800403C4(lbl_804A807C, e->p1C);
        fn_800403C4(lbl_804A807C, e->p20);
    }
    layer->u1C = 0;
    layer->u1E = 0;
    fn_800403C4(lbl_804A807C, layer->p88);
    layer->p88 = 0;
}

// NONMATCHING: 92% 4 bytes over; the wall/cutter/triangle loops are in the right order but the scheduling differs
void COB::NavLinkDel(COB_tt_Layer* layer, unsigned short idx) {
    COB_tt_NavLinkE_* e = (COB_tt_NavLinkE_*)((char*)layer->p8C + (idx - layer->u1C) * 0x28);
    unsigned short a = e->u0;
    unsigned short b = e->u2;
    e->u0 = 0xFFFF;
    e->u2 = 0xFFFF;
    COB_tt_NavNode_* na = (COB_tt_NavNode_*)NavNodeGet(layer, a);
    for (long k = (long)na->u0E - 1; k >= 0; k--) {
        if (na->p2C[k] == idx) {
            na->u0E = na->u0E - 1;
            na->p2C[k] = na->p2C[na->u0E];
            break;
        }
    }
    COB_tt_NavNode_* nb = (COB_tt_NavNode_*)NavNodeGet(layer, b);
    for (long k = (long)nb->u0E - 1; k >= 0; k--) {
        if (nb->p2C[k] == idx) {
            nb->u0E = nb->u0E - 1;
            nb->p2C[k] = nb->p2C[nb->u0E];
            break;
        }
    }
    while (e->u4 != 0) {
        NavCutterDel(layer, e->p1C[e->u4 - 1], idx);
    }
    if (e->p20 != 0) {
        for (unsigned long k = 0; k < e->u8; k++) {
            unsigned long w = e->p20[k];
            TriangleNavLinkDel(layer, w & 0xFF, w >> 8, idx);
        }
        fn_800403C4(lbl_804A807C, e->p20);
        e->p20 = 0;
    }
    if (e->p1C != 0) {
        fn_800403C4(lbl_804A807C, e->p1C);
        e->p1C = 0;
    }
    e->u8 = layer->u24;
    e->u0C = 8;
    layer->u24 = idx - layer->u1C;
    layer->u20 = layer->u20 - 1;
}

// NONMATCHING: 95% register allocation of the link pointers and the free-list loop
unsigned short COB::NavLinkAdd(COB_tt_Layer* layer, unsigned short a, unsigned short b, unsigned long c, unsigned long d, float f, SCR* s) {
    if (layer->u20 + 1 > layer->u22) {
        unsigned short cap = layer->u22 + 0xFA;
        layer->u22 = cap;
        if (layer->p8C != 0) {
            layer->p8C = (COB_tt_NavLinkE_*)fn_800404E8(lbl_804A807C, layer->p8C, cap * 0x28);
        } else {
            layer->p8C = (COB_tt_NavLinkE_*)fn_8001CBD8(lbl_804A807C, cap * 0x28);
        }
        for (unsigned short i = layer->u20; i < layer->u22; i++) {
            COB_tt_NavLinkE_* e = &layer->p8C[i];
            e->u8 = i + 1;
            e->u0C = 8;
        }
        layer->u24 = layer->u20;
    }
    COB_tt_NavNode_* na = (COB_tt_NavNode_*)NavNodeGet(layer, a);
    COB_tt_NavNode_* nb = (COB_tt_NavNode_*)NavNodeGet(layer, b);
    MTH_tt_Vector3 sp8;
    unsigned short idx = (unsigned short)(layer->u24 + layer->u1C);
    COB_tt_NavLinkE_* e = &layer->p8C[layer->u24];
    layer->u24 = e->u8;
    layer->u20 = layer->u20 + 1;
    memset(e, 0, 0x28);
    e->u0 = a;
    e->u2 = b;
    e->u0C = c;
    if ((c & 4) != 0) {
        e->u10 = d;
        e->u14 = s;
        e->u18 = f;
    } else {
        for (unsigned short i = 0; i < lbl_8054DEC4; i++) {
            NavCutterAdd(layer, lbl_8054DEC8[i], idx);
        }
        e->u8 = lbl_8054DED0;
        e->p20 = (unsigned long*)fn_8001CBD8(lbl_804A807C, lbl_8054DED0 * 4 + (lbl_8054DED0 - 1) * 0xC);
        e->p24 = (char*)e->p20 + lbl_8054DED0 * 4;
        for (unsigned short i = 0; i < lbl_8054DED0; i++) {
            e->p20[i] = lbl_8054DED4[i];
            unsigned long w = lbl_8054DED4[i];
            TriangleNavLinkAdd(layer, w & 0xFF, w >> 8, idx);
        }
        if (lbl_8054DED0 > 1) {
            memcpy(e->p24, (char*)lbl_8054DED8 + 0xC, (lbl_8054DED0 - 1) * 0xC);
        }
        e->u18 = 0.0f;
        for (unsigned short i = 0; i < lbl_8054DED0 - 1; i++) {
            fn_80010CE0(&sp8, &lbl_8054DED8[i], &lbl_8054DED8[i + 1]);
            e->u18 = e->u18 + PSVECMag(&sp8);
        }
        COB_Vec3Sub(&sp8, &lbl_8054DED8[lbl_8054DED0 - 1], nb->p0);
        e->u18 = e->u18 + PSVECMag(&sp8);
    }
    unsigned short n;
    if (na->u0E + 1 > na->u10) {
        na->u10 = na->u10 + 0xA;
        if (na->u0E != 0) {
            na->p2C = (unsigned short*)fn_800404E8(lbl_804A807C, na->p2C, na->u10 * 2);
        } else {
            na->p2C = (unsigned short*)fn_8001CBD8(lbl_804A807C, na->u10 * 2);
        }
    }
    n = na->u0E;
    na->p2C[n] = idx;
    na->u0E = n + 1;
    if (nb->u0E + 1 > nb->u10) {
        nb->u10 = nb->u10 + 0xA;
        if (nb->u0E != 0) {
            nb->p2C = (unsigned short*)fn_800404E8(lbl_804A807C, nb->p2C, nb->u10 * 2);
        } else {
            nb->p2C = (unsigned short*)fn_8001CBD8(lbl_804A807C, nb->u10 * 2);
        }
    }
    n = nb->u0E;
    nb->p2C[n] = idx;
    nb->u0E = n + 1;
    return idx;
}

void COB_Vec3Sub(MTH_tt_Vector3* d, const MTH_tt_Vector3* a, const COB_tt_Vector3* b) {
    d->x = a->x - 0.01f * b->x;
    d->y = a->y - 0.01f * b->y;
    d->z = a->z - 0.01f * b->z;
}

// Static link append (static array p88, count u1C, capacity u1E); returns the new link index.
// NONMATCHING: 97% register allocation in the static link append
extern "C" unsigned short fn_8013E99C(COB* self, COB_tt_Layer* layer, unsigned short a, unsigned short b, unsigned long c) {
    if (layer->u1C + 1 > layer->u1E) {
        unsigned short cap = layer->u1E + 0x1F4;
        layer->u1E = cap;
        if (layer->p88 != 0) {
            layer->p88 = (COB_tt_NavLinkE_*)fn_800404E8(lbl_804A807C, layer->p88, cap * 0x28);
        } else {
            layer->p88 = (COB_tt_NavLinkE_*)fn_8001CBD8(lbl_804A807C, cap * 0x28);
        }
        memset(&layer->p88[layer->u1C], 0, (layer->u1E - layer->u1C) * 0x28);
    }
    COB_tt_NavNode_* na = (COB_tt_NavNode_*)self->NavNodeGet(layer, a);
    COB_tt_NavNode_* nb = (COB_tt_NavNode_*)self->NavNodeGet(layer, b);
    MTH_tt_Vector3 sp8;
    unsigned short idx = layer->u1C;
    layer->u1C = idx + 1;
    COB_tt_NavLinkE_* e = &layer->p88[idx];
    e->u0 = a;
    e->u2 = b;
    e->u0C = c;
    e->u4 = 0;
    e->u6 = 0;
    e->p1C = 0;
    e->u14 = 0;
    e->p20 = 0;
    e->p24 = 0;
    for (unsigned short i = 0; i < lbl_8054DEC4; i++) {
        self->NavCutterAdd(layer, lbl_8054DEC8[i], idx);
    }
    e->u8 = lbl_8054DED0;
    e->p20 = (unsigned long*)fn_8001CBD8(lbl_804A807C, lbl_8054DED0 * 4 + (lbl_8054DED0 - 1) * 0xC);
    e->p24 = (char*)e->p20 + lbl_8054DED0 * 4;
    for (unsigned short i = 0; i < lbl_8054DED0; i++) {
        e->p20[i] = lbl_8054DED4[i];
        unsigned long w = lbl_8054DED4[i];
        self->TriangleNavLinkAdd(layer, w & 0xFF, w >> 8, idx);
    }
    if (lbl_8054DED0 > 1) {
        memcpy(e->p24, (char*)lbl_8054DED8 + 0xC, (lbl_8054DED0 - 1) * 0xC);
    }
    e->u18 = 0.0f;
    for (unsigned short i = 0; i < lbl_8054DED0 - 1; i++) {
        fn_80010CE0(&sp8, &lbl_8054DED8[i], &lbl_8054DED8[i + 1]);
        e->u18 = e->u18 + PSVECMag(&sp8);
    }
    COB_Vec3Sub(&sp8, &lbl_8054DED8[lbl_8054DED0 - 1], nb->p0);
    e->u18 = e->u18 + PSVECMag(&sp8);
    unsigned short n;
    if (na->u0E + 1 > na->u10) {
        na->u10 = na->u10 + 0xA;
        if (na->u0E != 0) {
            na->p2C = (unsigned short*)fn_800404E8(lbl_804A807C, na->p2C, na->u10 * 2);
        } else {
            na->p2C = (unsigned short*)fn_8001CBD8(lbl_804A807C, na->u10 * 2);
        }
    }
    n = na->u0E;
    na->p2C[n] = idx;
    na->u0E = n + 1;
    if (nb->u0E + 1 > nb->u10) {
        nb->u10 = nb->u10 + 0xA;
        if (nb->u0E != 0) {
            nb->p2C = (unsigned short*)fn_800404E8(lbl_804A807C, nb->p2C, nb->u10 * 2);
        } else {
            nb->p2C = (unsigned short*)fn_8001CBD8(lbl_804A807C, nb->u10 * 2);
        }
    }
    n = nb->u0E;
    nb->p2C[n] = idx;
    nb->u0E = n + 1;
    return idx;
}

// 0x8013ED3C: appends an external link (pushes a free entry, grows the array by 5)
// NONMATCHING: 91% external link push; the init loop and the store order differ in scheduling
extern "C" unsigned short fn_8013ED3C(COB* self, COB_tt_Layer* layer, unsigned short a, unsigned short b, unsigned long c, SCR* s, float f) {
    if (layer->u26 + 1 > layer->u28) {
        unsigned short newcap = layer->u28 + 5;
        layer->u28 = newcap;
        if (layer->p90 != 0) {
            layer->p90 = (COB_tt_Ext_*)fn_800404E8(lbl_804A807C, layer->p90, newcap * 0x14);
        } else {
            layer->p90 = (COB_tt_Ext_*)fn_8001CBD8(lbl_804A807C, newcap * 0x14);
        }
        for (unsigned short i = layer->u26; i < layer->u28; i++) {
            layer->p90[i].u0 = 0xFFFF;
            layer->p90[i].u2 = i + 1;
            layer->p90[i].u10 = 0;
        }
        layer->u2A = layer->u26;
    }
    unsigned short idx = layer->u2A;
    COB_tt_Ext_* e = &layer->p90[idx];
    layer->u2A = e->u2;
    layer->u26 = layer->u26 + 1;
    e->u4 = a;
    e->u6 = b;
    e->u10 = (unsigned long)s;
    e->u8 = c;
    e->fC = f;
    fn_8013EECC(self, layer, idx);
    return idx;
}

void COB::NavLinkExternalDel(COB_tt_Layer* layer) {
    fn_8013EE88(this, layer);
    fn_800403C4(lbl_804A807C, layer->p90);
    layer->p90 = 0;
    layer->u26 = 0;
    layer->u28 = 0;
    layer->u2A = 0xFFFF;
}

// NONMATCHING: 96% register allocation of the loop counter
extern "C" void fn_8013EE88(COB* self, COB_tt_Layer* layer) {
    for (unsigned long i = 0, off = 0; i < layer->u28; i++, off += 0x14) {
        COB_tt_Ext_* e = (COB_tt_Ext_*)((char*)layer->p90 + off);
        if (e->u10 != 0) {
            e->u0 = 0xFFFF;
        }
    }
}

// NONMATCHING: 98% register allocation of the loop counter
extern "C" void fn_8013EF44(COB* self, COB_tt_Layer* layer) {
    for (unsigned long i = 0, off = 0; i < layer->u28; i++, off += 0x14) {
        COB_tt_Ext_* e = (COB_tt_Ext_*)((char*)layer->p90 + off);
        if (e->u10 != 0) {
            fn_8013EECC(self, layer, (unsigned short)i);
        }
    }
}

extern "C" void fn_8013EECC(COB* self, COB_tt_Layer* layer, unsigned short i) {
    COB_tt_Ext_* e = &layer->p90[i];
    unsigned short a = layer->p84[e->u4].u0;
    unsigned short b = layer->p84[e->u6].u0;
    if (a != 0xFFFF && b != 0xFFFF) {
        e->u0 = self->NavLinkAdd(layer, a, b, 4, e->u8, e->fC, (SCR*)e->u10);
    }
}

void COB_Vec3Copy(MTH_tt_Vector3* d, const COB_tt_Vector3* s) {
    d->x = s->x * 0.01f;
    d->y = s->y * 0.01f;
    d->z = s->z * 0.01f;
}

// Returns 1 when every active wall of the table (lbl_8054DEC8) is one of the link's cutters, else 0.
extern "C" int fn_8013F87C(COB* self, COB_tt_Layer* layer, unsigned short idx) {
    COB_tt_NavLinkE_* link = self->NavLinkGet(layer, idx);
    for (unsigned short i = 0; i < lbl_8054DEC4; i++) {
        COB_tt_NavWall_* wall = self->NavWallGet(layer, lbl_8054DEC8[i]);
        if ((wall->u8 & 0x2) != 0) {
            continue;
        }
        unsigned short j = 0;
        for (; j < link->u4; j++) {
            if (lbl_8054DEC8[i] == link->p1C[j]) {
                break;
            }
        }
        if (j == link->u4) {
            return 0;
        }
    }
    return 1;
}

// NONMATCHING: 96% register allocation of the loop counters
extern "C" int fn_8013F950(COB* self, COB_tt_Layer* layer, unsigned short idx, unsigned long flags) {
    COB_tt_NavLinkE_* link = self->NavLinkGet(layer, idx);
    long i;
    COB_tt_Pond_* pond;
    unsigned long off;
    if ((link->u0C & 0x80) != 0) {
        return 0;
    }
    if ((link->u0C & 0x4) != 0) {
        if (lbl_804B2AF0.u4 != 0xFFFFFFFF && (link->u10 & lbl_804B2AF0.u4) == 0) {
            return 0;
        }
        if ((link->u10 & lbl_804B2AF0.u8) != 0) {
            return 0;
        }
        char* na = self->NavNodeGet(layer, link->u0);
        if (fn_8015272C(self, ((COB_tt_NavNode_*)na)->p18) != 0) {
            return 0;
        }
        char* nb = self->NavNodeGet(layer, link->u2);
        if (fn_8015272C(self, ((COB_tt_NavNode_*)nb)->p18) != 0) {
            return 0;
        }
        goto ret1;
    }
    if ((flags & 1) != 0) {
        return 0;
    }
    i = 0;
    off = 0;
    for (; i < link->u8; i++, off += 4) {
        if (fn_8015272C(self, (void*)*(unsigned long*)((char*)link->p20 + off)) != 0) {
            return 0;
        }
    }
    pond = &lbl_804B2AF0;
    i = 0;
    off = 0;
    for (; i < link->u4; i++, off += 2) {
        if (fn_80147A28(self, layer, link, *(unsigned short*)((char*)link->p1C + off), flags, pond->u4, pond->u8) == 0) {
            return 0;
        }
    }
ret1:
    return 1;
}

// NONMATCHING: 98% the write of the static link flags and register allocation
void COB::NavLinkLoad(unsigned char** stream, COB_tt_Layer* layer) {
    unsigned short count = fn_8002CC1C(stream, 2, 0);
    layer->u1C = count;
    layer->u1E = count;
    if (count != 0) {
        layer->p88 = (COB_tt_NavLinkE_*)fn_8001CBD8(lbl_804A807C, count * 0x28);
        memset(layer->p88, 0, layer->u1C * 0x28);
        for (unsigned short i = 0; i < layer->u1C; i++) {
            COB_tt_NavLinkE_* e = &layer->p88[i];
            e->u0 = fn_8002CC1C(stream, 2, 0);
            e->u2 = fn_8002CC1C(stream, 2, 0);
            e->u18 = fn_8002CE54(stream, 2, 0);
            e->u0C = fn_8002CCDC(stream, 2, 0, 0);
            if (*(unsigned short*)((char*)this + 8) < 7) {
                for (int k = 0; k < 8; k++) {
                    fn_8002CCDC(stream, 2, 0, 0);
                }
            }
            e->u8 = fn_8002CC1C(stream, 2, 0);
            e->p20 = (unsigned long*)fn_8001CBD8(lbl_804A807C, e->u8 * 4 + (e->u8 - 1) * 0xC);
            e->p24 = (char*)e->p20 + e->u8 * 4;
            for (int k = 0; k < e->u8; k++) {
                e->p20[k] = fn_8002CCDC(stream, 2, 0, 0);
            }
            for (int k = 0; k < e->u8 - 1; k++) {
                fn_8002CE84((char*)e->p24 + k * 12, stream, 2, 0);
            }
            if (*(unsigned short*)((char*)this + 8) > 4) {
                e->u4 = fn_8002CC1C(stream, 2, 0);
                e->u6 = e->u4;
                if (e->u6 != 0) {
                    e->p1C = (unsigned short*)fn_8001CBD8(lbl_804A807C, e->u6 * 2);
                    for (int k = 0; k < e->u4; k++) {
                        e->p1C[k] = fn_8002CC1C(stream, 2, 0);
                    }
                }
            }
            COB_tt_NavNode_* na = (COB_tt_NavNode_*)NavNodeGet(layer, e->u0);
            unsigned short n;
            if (na->u0E + 1 > na->u10) {
                na->u10 = na->u10 + 0xA;
                if (na->u0E != 0) {
                    na->p2C = (unsigned short*)fn_800404E8(lbl_804A807C, na->p2C, na->u10 * 2);
                } else {
                    na->p2C = (unsigned short*)fn_8001CBD8(lbl_804A807C, na->u10 * 2);
                }
            }
            n = na->u0E;
            na->p2C[n] = i;
            na->u0E = n + 1;
            COB_tt_NavNode_* nb = (COB_tt_NavNode_*)NavNodeGet(layer, e->u2);
            if (nb->u0E + 1 > nb->u10) {
                nb->u10 = nb->u10 + 0xA;
                if (nb->u0E != 0) {
                    nb->p2C = (unsigned short*)fn_800404E8(lbl_804A807C, nb->p2C, nb->u10 * 2);
                } else {
                    nb->p2C = (unsigned short*)fn_8001CBD8(lbl_804A807C, nb->u10 * 2);
                }
            }
            n = nb->u0E;
            nb->p2C[n] = i;
            nb->u0E = n + 1;
        }
    }
}

void COB::NavNodeDynDel(COB_tt_Layer* layer) {
    for (unsigned short i = 0; layer->u10 != 0 && i < layer->u12; i++) {
        COB_tt_NavNode_* n = (COB_tt_NavNode_*)((char*)layer->p80 + i * 0x40);
        if ((n->u14 & 0x2) == 0) {
            NavNodeDel(layer, (unsigned short)(layer->u0C + i));
        }
    }
    fn_800403C4(lbl_804A807C, layer->p80);
    layer->p80 = 0;
    layer->u10 = 0;
    layer->u12 = 0;
    layer->u14 = 0xFFFF;
}

void COB::NavNodeStaticDel(COB_tt_Layer* layer) {
    for (unsigned short i = 0; i < layer->u0C; i++) {
        COB_tt_NavNode_* n = (COB_tt_NavNode_*)((char*)layer->p7C + i * 0x40);
        fn_800403C4(lbl_804A807C, n->p38);
        fn_800403C4(lbl_804A807C, n->p3C);
        fn_800403C4(lbl_804A807C, n->p2C);
    }
    layer->u0C = 0;
    layer->u0E = 0;
    fn_800403C4(lbl_804A807C, layer->p7C);
    layer->p7C = 0;
}

extern "C" void fn_80140014(COB* self, COB_tt_Layer* layer, unsigned short idx, MTH_tt_Vector3* a, MTH_tt_Vector3* b) {
    COB_tt_NavNode_* node = (COB_tt_NavNode_*)self->NavNodeGet(layer, idx);
    if (node->u0A == 0xFFFF) return;
    COB_tt_NavWall_* wall = self->NavWallGet(layer, node->u0A);
    unsigned short k = node->u0C;
    fn_80150350(self, wall, k, a);
    fn_801503F4(self, wall, k, b);
}

// Moved after its caller fn_80140014 so that the callee is not inlined into it (the target calls it).
char* COB::NavNodeGet(COB_tt_Layer* layer, unsigned short idx) {
    if (idx < layer->u0C) {
        return (char*)layer->p7C + (idx << 6);
    }
    return (char*)layer->p80 + ((idx - layer->u0C) << 6);
}

// Silhouette side test of v against the node's wall edges. Returns 2 / 1 / 0.
// NONMATCHING: 73% side test logic is right (checked against the asm); the expression order costs 8 bytes
int COB::NavNodeInSilhouetteZone(COB_tt_Layer* layer, COB_tt_NavNode_* node, COB_tt_Vector3* v) {
    COB_tt_NavWall_* wall = NavWallGet(layer, node->u0A);
    unsigned short N = wall->u0;
    unsigned short k = node->u0C;
    COB_tt_Vector3* pts = wall->p1C;
    unsigned short next = (unsigned short)((k + 1) % N);
    unsigned short prev = (unsigned short)((k + N - 1) % N);
    short dx = v->x - node->p0->x;
    short dy = v->y - node->p0->y;
    long s1 = dx * (pts[k].y - pts[next].y) + dy * (pts[next].x - pts[k].x);
    long s2 = dx * (pts[prev].y - pts[k].y) + dy * (pts[k].x - pts[prev].x);
    if (s1 >= 0 && s2 <= 0) return 2;
    if (s1 <= 0 && s2 >= 0) return 1;
    return 0;
}

// Does the segment node -> v cross the silhouette edge (point i-1, point i) of list b? 1 = no crossing.
// NONMATCHING: 80% segment crossing test logic is right; the compare chain and register order differ
int COB::NavNodeInSilhouetteZone(COB_tt_Layer* layer, COB_tt_NavNode_* node, COB_tt_Vector3* v, unsigned short list) {
    if (node->u34[list] == 0) {
        return 0;
    }
    COB_tt_Vector3 prev;
    COB_tt_Vector3 cur;
    NavNodeSilhouettePosGet(layer, node, 0, list, &prev);
    for (unsigned short i = 1; i < node->u34[list] - 1; i++) {
        NavNodeSilhouettePosGet(layer, node, i, list, &cur);
        short nx = node->p0->x;
        short ny = node->p0->y;
        short vx = v->x;
        short vy = v->y;
        int ex = cur.x - prev.x;
        int ey = cur.y - prev.y;
        int dxA = nx - vx;
        int dyA = ny - vy;
        short hi;
        short lo;
        if (ex < 0) {
            hi = prev.x;
            lo = cur.x;
        } else {
            hi = cur.x;
            lo = prev.x;
        }
        if (dxA > 0) {
            if (hi < vx || nx < lo) {
                return 0;
            }
        } else if (hi < nx || vx < lo) {
            return 0;
        }
        if (ey < 0) {
            hi = prev.y;
            lo = cur.y;
        } else {
            hi = cur.y;
            lo = prev.y;
        }
        if (dyA > 0) {
            if (hi < vy || ny < lo) {
                return 0;
            }
        } else if (hi < ny || vy < lo) {
            return 0;
        }
        int denom = ey * dxA - ex * dyA;
        if (denom == 0) {
            return 0;
        }
        int t = dyA * (prev.x - nx) - dxA * (prev.y - ny);
        if (t > 0) {
            if (t > denom) {
                return 0;
            }
        } else if (t < denom) {
            return 0;
        }
        int s = ex * (prev.y - ny) - ey * (prev.x - nx);
        if (s == denom) {
            return 0;
        }
        int hit;
        if (denom > 0) {
            hit = (s >= 0 && s < denom);
        } else {
            hit = (s <= 0 && s > denom);
        }
        if (hit) {
            return 0;
        }
        COB_Vec3Copy(&prev, &cur);
    }
    return 1;
}

void COB_Vec3Copy(COB_tt_Vector3* d, const COB_tt_Vector3* s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

// Interpolated silhouette point: records of list b (node +0x38 / +0x3C) at index a, lerp along the wall edge.
// NONMATCHING: 95% p/q load order (the target loads the point at k first)
void COB::NavNodeSilhouettePosGet(COB_tt_Layer* layer, COB_tt_NavNode_* node, unsigned short a, unsigned short b, COB_tt_Vector3* out) {
    COB_tt_SilRec_* rec = (COB_tt_SilRec_*)((void**)&node->p38)[b] + a;
    COB_tt_NavWall_* wall = NavWallGet(layer, rec->wall);
    unsigned short k = rec->pt;
    long next = (k + 1) % wall->u0;
    COB_tt_Vector3* p = &wall->p1C[k];
    COB_tt_Vector3* q = &wall->p1C[next];
    float t = rec->t;
    if (t < 0.0f) {
        t = 0.0f;
    }
    if (t > 1.0f) {
        t = 1.0f;
    }
    out->x = (short)(p->x * (1.0f - t) + q->x * t);
    out->y = (short)(p->y * (1.0f - t) + q->y * t);
    out->z = p->z * (1.0f - t) + q->z * t;
}

// NONMATCHING: 95% register order of the lerp (the target stores x and y unscaled first, then scaled)
void COB::NavNodeSilhouettePosGet(COB_tt_Layer* layer, COB_tt_NavNode_* node, unsigned short a, unsigned short b, MTH_tt_Vector3* out) {
    COB_tt_SilRec_* rec = (COB_tt_SilRec_*)((void**)&node->p38)[b] + a;
    COB_tt_NavWall_* wall = NavWallGet(layer, rec->wall);
    unsigned short k = rec->pt;
    long next = (k + 1) % wall->u0;
    COB_tt_Vector3* p = &wall->p1C[k];
    COB_tt_Vector3* q = &wall->p1C[next];
    float t = rec->t;
    if (t < 0.0f) {
        t = 0.0f;
    }
    if (t > 1.0f) {
        t = 1.0f;
    }
    float x = p->x * (1.0f - t) + q->x * t;
    out->x = x;
    float y = p->y * (1.0f - t) + q->y * t;
    out->y = y;
    float z = p->z * (1.0f - t) + q->z * t;
    out->x = x * 0.01f;
    out->y = y * 0.01f;
    out->z = z * 0.01f;
}
