// COB navigation silhouettes, node/link buffers, external refs, path-pool walks and ponderation table,
// engine functions 0x801406E8-0x80142B18 (packet D0293, part of a larger TU).
// COB_tt_Layer: u0 layer index, u0C/u0E static node count/capacity, u10/u12/u14 dyn node count/capacity/free head,
// u16/u18/u1A external ref count/capacity/free head, mask[8] at +0x2C, f6C/f70 floats, p7C static nodes (stride 0x40),
// p80 dyn nodes, p84 external refs (stride 0x18), p88/p8C links, p94 walls.
// Node buffer (lbl_8054DEA0..DEB0): cap, count, head, tail, entries (stride 8: COB*, u16 layer index, u16 node).
// Path pool lbl_804B2AC8 (stride 0x58) is shared with the COB path functions of 0x80142B18.
#include "LyN/lyn.h"

struct SCR;
struct SnP_Reference;
struct SnP;
struct COB;
struct COB_tt_Layer;
struct COB_tt_Q3_;
struct K3D_geometric;

struct COB_tt_Vector3 { short x; short y; float z; };   // 8 bytes, layer point (x, y in 0.01 units)

struct SnP {
    void DestroyRef(SnP_Reference* ref, unsigned long flag);
};
struct SnP_Manager {
    static SnP_Manager* po_GetManager();
};
struct SnP_ManagerBody_ { unsigned long count; SnP** list; };   // count at +0, list at +4

struct MTH_tt_TrMatrix { char m[0x80]; MTH_tt_Vector3 t; char pad[4]; };   // m: column-major 3x4 (4 floats per column)
void MTH_TrMatrixInvert(MTH_tt_TrMatrix* out, const MTH_tt_TrMatrix* m);
extern "C" void fn_801109FC(void* o, long a, long b);
extern "C" void fn_80146E74(COB* self, COB_tt_Layer* layer, COB_tt_Vector3* pos, unsigned long* a, unsigned long* b);

struct K3D_geometric_GRec_ { char p0[0xC]; void* pC; char p10[0x8]; };   // 0x18 bytes
struct K3D_geometric {
    char p0[0x60];
    K3D_geometric_GRec_* p60;
    unsigned short GMatID(unsigned long, unsigned long, unsigned long);
};

struct COB_tt_NavNode_ {               // 0x40 bytes
    COB_tt_Vector3* p0;                // +0x00 node position
    char p4[6];
    unsigned short u0A;                // +0x0A wall index (0xFFFF = none)
    unsigned short u0C;                // +0x0C point index on that wall
    unsigned short u0E;                // +0x0E link count
    unsigned short u10;                // +0x10 link capacity
    char p12[2];
    unsigned long u14;                 // +0x14 flags (bit 0 owns p0, bit 4 = in node buffer)
    unsigned long u18;                 // +0x18 free-list next
    SCR* u1C;                          // +0x1C script handle of the creator
    char p20[0x0C];
    unsigned short* p2C;               // +0x2C link list (u16)
    char p30[4];
    unsigned short u34[2];            // +0x34 wall-chain point counts per side
    void* p38[2];                     // +0x38 wall-chain list per side (8-byte records)
};

struct COB_tt_NavLinkE_ {              // 0x28 bytes
    unsigned short u0;                 // +0x00 node index A
    unsigned short u2;                 // +0x02 node index B
    unsigned short u4;
    char p6[2];
    unsigned short u8;
    char pA[2];
    unsigned long u0C;
    char p10[0x0C];
    unsigned short* p1C;
    unsigned long* p20;
    char p24[4];
};

struct COB_tt_ExtRef_ {                // 0x18 bytes
    unsigned short u0;                 // +0x00 node index (0xFFFF = none)
    unsigned short u2;                 // +0x02 next free
    float f4;                          // +0x04 radius
    unsigned long u8;                  // +0x08 (nonzero = in use)
    MTH_tt_Vector3 v;                  // +0x0C position
};

struct COB_tt_NavWall_ {               // 0x24 bytes
    unsigned short u0;
    unsigned short u2;
    unsigned short u4;
    unsigned short u6;
    unsigned long u8;
    void* pC;
    unsigned short* p10;
    unsigned long* p14;
    void* p18;
    COB_tt_Vector3* p1C;               // wall points (8-byte records)
    void* p20;
};

struct COB_tt_Layer {
    unsigned short u0;                 // +0x00 layer index
    char p2[0x0A];
    unsigned short u0C;                // static node count
    unsigned short u0E;                // static node capacity
    unsigned short u10;                // dyn node count
    unsigned short u12;                // dyn node capacity
    unsigned short u14;                // dyn node free head
    unsigned short u16;                // external ref count
    unsigned short u18;                // external ref capacity
    unsigned short u1A;                // external ref free head
    char p1C[0x2C - 0x1C];
    unsigned long mask[8];             // +0x2C
    char p4C[0x6C - 0x4C];
    float f6C;
    float f70;
    char p74[0x7C - 0x74];
    COB_tt_NavNode_* p7C;              // static nodes
    COB_tt_NavNode_* p80;              // dyn nodes
    COB_tt_ExtRef_* p84;               // external refs
    COB_tt_NavLinkE_* p88;
    COB_tt_NavLinkE_* p8C;
    void* p90;
    COB_tt_NavWall_* p94;
};

struct COB_tt_BufEnt_ { COB* cob; unsigned short layer; unsigned short node; };


struct COB_tt_NavRec8_ { unsigned short u0; unsigned short u2; float f4; };   // 8-byte link record

struct COB_tt_Pond_ {                  // lbl_804B2AF0
    char p0[0x18];
    float f18;                         // +0x18 ponderation value (from layer +0x70)
    float fNode[256];                  // +0x1C per node index (bit j of mask word i = node i*32+j)
    unsigned long mask[8];             // +0x41C (copy of layer mask)
    float fA[32];                      // +0x43C
    unsigned long bits4BC;             // +0x4BC
    float f4C0;                        // +0x4C0 threshold (from layer +0x6C)
};
extern COB_tt_Pond_ lbl_804B2AF0;

struct COB_tt_PathPool_;
struct COB_tt_Path_ {                  // 0x58 bytes
    void* layer;                       // +0x00 (a COB*)
    unsigned long u4;                  // +0x04 (a6 of the creator)
    char p08[0x04];
    unsigned short u0C;                // +0x0C layer index
    unsigned short u0E;                // +0x0E first node (0xFFFF = none)
    unsigned short u10;                // +0x10 link index (0xFFFF = none)
    unsigned short u12;                // +0x12 second node (0xFFFF = none)
    unsigned short u14;                // +0x14 next in the active list
    unsigned short u16;                // +0x16 prev in the active list
    unsigned short u18;                // +0x18 node count while active / next in the free list
    unsigned short u1A;                // +0x1A
    unsigned short u1C;                // +0x1C count of the creator
    char p1E[0x02];
    unsigned long u20;                 // +0x20 (-1 at creation)
    unsigned long flags24;             // +0x24 (0x1 = valid, 0x2 = has a wall list, 0x8 = free)
    unsigned long u28;                 // +0x28 snapshot of the ponderation table
    unsigned long u2C;                 // +0x2C
    unsigned long u30;                 // +0x30
    unsigned long p34;                 // +0x34 status bits (0x2 wall hit, 0x4 link hit, 0x8, 0x10)
    void* p38;
    void* p3C;
    unsigned short* p40;               // +0x40 node index list (u16)
    unsigned short* p44;               // +0x44 link list (u16)
    COB_tt_Vector3 v48;                // +0x48 first end point
    COB_tt_Vector3 v50;                // +0x50 second end point
};
struct COB_tt_PathPool_ {
    unsigned short u0;                 // +0x00 active count
    unsigned short u2;                 // +0x02 high-water mark
    unsigned short u4;                 // +0x04 active list head
    unsigned short u6;                 // +0x06 active list tail
    unsigned short u8;                 // +0x08 free list head
    char pA[0x02];
    unsigned long u0C;
    unsigned long u10;
    unsigned long u14;
    char p18[0x08];
    unsigned long u20;
    COB_tt_Path_* p24;                 // +0x24 records
};
extern COB_tt_PathPool_ lbl_804B2AC8;

struct COB_tt_Q3_;

struct OBJ_tt_ {
    MTH_tt_TrMatrix* m0;               // +0x00 world matrix
    char p4[0x10];
    unsigned long flags14;             // +0x14
    unsigned long flags18;             // +0x18
};

struct COB {
    char p0[0x08];
    unsigned short u08;                // +0x08
    char p0A[0x18 - 0x0A];
    OBJ_tt_* p18;                      // +0x18 owning object
    char p1C[0x20 - 0x1C];
    SnP_Reference* p20;                // +0x20 SnP reference
    K3D_geometric* p24;                // +0x24 K3D geometric
    char p28[0x3C - 0x28];
    unsigned short u3C;                // +0x3C type
    char p3E[0x6C - 0x3E];
    unsigned short u6C;                // +0x6C layer count
    unsigned short u6E;                // +0x6E
    COB_tt_Layer** p70;                // +0x70 layer table
    COB_tt_Q3_* p74;                   // +0x74

    void NavNodeDel(COB_tt_Layer* layer, unsigned short node);
    void NavNodeBufferAdd(COB_tt_Layer* layer, unsigned short node);
    void NavNodeBufferDel(COB_tt_Layer* layer, unsigned short node);
    void NavNodeBufferApply();
    void NavLinkDel(COB_tt_Layer* layer, unsigned short idx);
    void Q3NavNodeDel(COB_tt_Q3_* q, unsigned short a, unsigned short b);
    COB_tt_NavNode_* NavNodeGet(COB_tt_Layer* layer, unsigned short idx);
    COB_tt_NavLinkE_* NavLinkGet(COB_tt_Layer* layer, unsigned short idx);
    void NavPonderationSet(unsigned short idx, unsigned long flag);
    void NavNodeBuildSilhouette(COB_tt_Layer* layer, unsigned short node);
    int NavWallRayCast2(COB_tt_Layer* layer, COB_tt_NavNode_* a, COB_tt_NavNode_* b, unsigned long flags);
    COB_tt_NavWall_* NavWallGet(COB_tt_Layer* layer, unsigned short idx);
    void Q3NavNodeAdd(COB_tt_Q3_* q, unsigned short a, unsigned short b);
    unsigned short NavNodeAdd(COB_tt_Layer* layer, COB_tt_Vector3* pos, unsigned long a, unsigned long b,
                              unsigned short c, unsigned short d, unsigned long e, SCR* s, unsigned short f);
    void NavNodeExternalInvalidate(COB_tt_Layer* layer);
    void NavNodeExternalDel(COB_tt_Layer* layer);
    unsigned long NavTriangleIsValid(unsigned long a, unsigned long b);
    void SetCobType(unsigned short type, unsigned long unused);
    void NavNodeLoad(unsigned char** stream, COB_tt_Layer* layer);
    int NavTriGet(COB_tt_Vector3* p, float f, unsigned long& a, unsigned long& b);
    int NavWallRayCast(COB_tt_Layer* layer, COB_tt_Vector3* p1, unsigned long a, unsigned short b, unsigned short c,
                       COB_tt_Vector3* p2, unsigned long d, unsigned short e, unsigned short f, unsigned short g,
                       unsigned short h, unsigned long i);
    unsigned long NavNodeInSilhouetteZone(COB_tt_Layer* layer, COB_tt_NavNode_* node, COB_tt_Vector3* v);
    unsigned short NavLinkAdd(COB_tt_Layer* layer, unsigned short a, unsigned short b, unsigned long c,
                              unsigned long d, float f, SCR* s);
    void NavDataDestroy(unsigned long a, unsigned long b);
    void NavDataInit();
    void NavPathWallDel(unsigned short layerIdx, unsigned short wall);
    void NavPathLinkDel(unsigned short layerIdx, unsigned short link);
    void NavDynDataDel(unsigned long a);
    void NavLayerDestroy(unsigned short idx, unsigned long a);
    void NavZoneListDestroy();
    void NavRoutingDataDestroy();
    void Q3Free();
};

extern char lbl_804A807C[0x480];       // engine heap
extern unsigned long lbl_8054DEB8;     // path pool initialised flag
extern unsigned long lbl_8054DEA0;     // node buffer capacity
extern unsigned long lbl_8054DEA4;     // node buffer count
extern unsigned long lbl_8054DEA8;     // node buffer head
extern unsigned long lbl_8054DEAC;     // node buffer tail
extern COB_tt_BufEnt_* lbl_8054DEB0;   // node buffer entries
extern unsigned short lbl_8054DEBE;
extern void* lbl_8054DEC0;
extern unsigned short lbl_8054DEC4;
extern unsigned short lbl_8054DEC6;
extern unsigned short* lbl_8054DEC8;   // cutter wall list (also the ray-cast hit list)
extern unsigned short lbl_8054DED0;
extern unsigned short lbl_8054DED2;
extern void* lbl_8054DED4;
extern void* lbl_8054DED8;
extern unsigned short lbl_8054DEEC;
extern unsigned short lbl_8054DEEE;
extern unsigned short* lbl_8054DEF0;  // pending wall-node list
extern unsigned short lbl_8054DF08;
extern void* lbl_8054DF0C;
extern float lbl_8054F060;             // 0.0f
extern double lbl_8054F090;            // 1.0
extern float lbl_8054F158;             // FLT_MAX
extern float lbl_8054F1F4;             // 1e-7f
extern unsigned short lbl_8054D190;    // ray-cast hit: point index
extern float lbl_8054DECC;             // ray-cast hit: distance
extern COB_tt_Vector3 lbl_8054DEE0;    // ray-cast hit: position

extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" float __fabsf(float);
extern "C" void* fn_800404E8(void* heap, void* old, unsigned long size);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* d, int c, unsigned long n);

extern "C" void fn_80141AB4(COB* self, COB_tt_Layer* layer, unsigned short idx);
extern "C" unsigned short fn_8002CC1C(void* cursor, long kind, long flags);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" void fn_8002CE84(void* dst, void* stream, long a, long b);
extern "C" float fn_8002CE54(void* cursor, long mode, long a);
extern "C" void fn_801452B8(COB* self, COB_tt_Layer* layer, COB_tt_NavNode_* node, COB_tt_Vector3* pos);
void COB_Vec3Copy(COB_tt_Vector3* dst, const COB_tt_Vector3* src);

void COB_Vec3Sub(COB_tt_Vector3* out, const COB_tt_Vector3* a, const COB_tt_Vector3* b);
float COB_f32_Vec3SqrNorm(const COB_tt_Vector3* v);

// Rebuilds the silhouette of one node. Scratch block from fn_80040290: u16 flag[cnt] (rounded up to even),
// then rec[cnt+1] (wall hit per link, plus one slot for the node's own wall) and vec[cnt] (hit positions).
// Per side (0, 1) it walks the wall chain L from the node's own wall point and stores L in n->p38[side] with its
// count in n->u34[side]. A failed ray cast on any link aborts the build (flags freed, links that cross a 0x4000
// wall dropped, Q3 node added).
void COB::NavNodeBuildSilhouette(COB_tt_Layer* layer, unsigned short node) {
    unsigned short w;
    unsigned short k;
    unsigned short side;
    unsigned short cap;
    unsigned short count;
    unsigned short i;
    unsigned short* flag;
    unsigned long best;
    COB_tt_NavNode_* n;
    COB_tt_NavNode_* an;
    COB_tt_NavRec8_* rec;
    COB_tt_NavRec8_* L;
    COB_tt_Vector3* vec;
    COB_tt_Vector3 tmp;

    n = NavNodeGet(layer, node);
    an = 0;
    n->u14 &= ~0x10UL;
    unsigned long size = ((n->u0E + 2) & ~1) * 2;
    size += (n->u0E + 1) * 8;
    size += n->u0E * 8;
    flag = (unsigned short*)fn_80040290(lbl_804A807C, size);
    rec = (COB_tt_NavRec8_*)((char*)flag + ((n->u0E + 2) & ~1) * 2);
    vec = (COB_tt_Vector3*)((char*)rec + (n->u0E + 1) * 8);

    for (i = 0; i < n->u0E; i++) {
        flag[i] = 0;
        COB_tt_NavLinkE_* link = NavLinkGet(layer, n->p2C[i]);
        if (link->u0C & 0x14) {
            flag[i] = 1;
            continue;
        }
        an = NavNodeGet(layer, link->u0 == node ? link->u2 : link->u0);
        if (an->u14 & 5) {
            flag[i] = 1;
            continue;
        }
        if (an->u0A == 0xFFFF) {
            flag[i] = 1;
            continue;
        }
        COB_tt_NavWall_* wall = NavWallGet(layer, an->u0A);
        if (wall->u8 & 0x81) {
            flag[i] = 1;
            continue;
        }
        if (an->u0A == n->u0A) {
            if (an->u0C == (n->u0C + 1) % wall->u0) {
                flag[i] = 1;
                continue;
            }
            if (an->u0C == (n->u0C + wall->u0 - 1) % wall->u0) {
                flag[i] = 1;
                continue;
            }
        }
        if (!NavWallRayCast2(layer, n, an, 0)) {
            goto end;
        }
        rec[i].u0 = lbl_8054DEC8[0];
        rec[i].u2 = lbl_8054D190;
        rec[i].f4 = lbl_8054DECC;
        COB_Vec3Copy(&vec[i], &lbl_8054DEE0);
    }

    {
        for (side = 0; side < 2; side++) {
            unsigned long rc1, rc2;
            if (side != 0) {
                rc1 = 1;
                rc2 = 2;
            } else {
                rc1 = 3;
                rc2 = 0;
            }
            cap = 5;
            L = (COB_tt_NavRec8_*)fn_8001CBD8(lbl_804A807C, 0x28);

            if (n->u14 & 1) {
                if (NavWallRayCast2(layer, n, 0, 0)) {
                    count = 1;
                    L[0].u0 = lbl_8054DEC8[0];
                    L[0].u2 = lbl_8054D190;
                    L[0].f4 = lbl_8054DECC;
                } else if (NavWallRayCast2(layer, n, 0, 2)) {
                    count = 1;
                    L[0].u0 = lbl_8054DEC8[0];
                    L[0].u2 = lbl_8054D190;
                    L[0].f4 = lbl_8054DECC;
                } else {
                    fn_800403C4(lbl_804A807C, L);
                    break;
                }
                rec[n->u0E].u0 = L[0].u0;
                rec[n->u0E].u2 = L[0].u2;
                rec[n->u0E].f4 = L[0].f4;
                flag[n->u0E] = 0;
            } else {
                if (NavWallRayCast2(layer, n, 0, rc1)) {
                    count = 1;
                    L[0].u0 = lbl_8054DEC8[0];
                    L[0].u2 = lbl_8054D190;
                    L[0].f4 = lbl_8054DECC;
                } else {
                    fn_800403C4(lbl_804A807C, L);
                    continue;
                }
                if (NavWallRayCast2(layer, n, 0, rc2)) {
                    rec[n->u0E].u0 = lbl_8054DEC8[0];
                    rec[n->u0E].u2 = lbl_8054D190;
                    rec[n->u0E].f4 = lbl_8054DECC;
                    flag[n->u0E] = 0;
                } else {
                    fn_800403C4(lbl_804A807C, L);
                    continue;
                }
            }

            while (flag[n->u0E] == 0 && count < 500) {
                best = 0xFFFFFFFF;
                float bestD = 3.402822e38f;
                unsigned short limit;
                if ((n->u14 & 1) && count == 1) {
                    limit = n->u0E;
                } else {
                    limit = n->u0E + 1;
                }
                for (k = 0; k < limit; k++) {
                    if (flag[k] == 0 && rec[k].u0 == L[count - 1].u0 && rec[k].u2 == L[count - 1].u2 &&
                        !(1e-7f + rec[k].f4 < L[count - 1].f4)) {
                        if (k < n->u0E) {
                            COB_tt_NavLinkE_* link = NavLinkGet(layer, n->p2C[k]);
                            an = NavNodeGet(layer, link->u0 == node ? link->u2 : link->u0);
                            if (NavNodeInSilhouetteZone(layer, an, &vec[k]) == 2) {
                                continue;
                            }
                        }
                        if (best == 0xFFFFFFFF || rec[k].f4 < rec[best].f4) {
                            best = k;
                            if (best < n->u0E) {
                                COB_Vec3Sub(&tmp, an->p0, n->p0);
                                tmp.z = 0.0f;
                                bestD = COB_f32_Vec3SqrNorm(&tmp);
                            }
                        } else if (__fabsf(rec[k].f4 - rec[best].f4) < 1e-7f) {
                            if (k == n->u0E) {
                                best = k;
                                break;
                            }
                            COB_Vec3Sub(&tmp, an->p0, n->p0);
                            tmp.z = 0.0f;
                            float sq = COB_f32_Vec3SqrNorm(&tmp);
                            if (sq < bestD) {
                                best = k;
                                bestD = sq;
                            }
                        }
                    }
                }

                if (best != 0xFFFFFFFF) {
                    flag[best] = 1;
                    if (count + 1 > cap) {
                        cap = cap + 5;
                        L = (COB_tt_NavRec8_*)fn_800404E8(lbl_804A807C, L, cap * 8);
                    }
                    L[count].u0 = rec[best].u0;
                    L[count].u2 = rec[best].u2;
                    L[count].f4 = rec[best].f4;
                    count++;
                    if (best >= n->u0E) {
                        break;
                    }
                    COB_tt_NavLinkE_* link = NavLinkGet(layer, n->p2C[best]);
                    an = NavNodeGet(layer, link->u0 == node ? link->u2 : link->u0);
                    if (count + 1 > cap) {
                        cap = cap + 5;
                        L = (COB_tt_NavRec8_*)fn_800404E8(lbl_804A807C, L, cap * 8);
                    }
                    L[count].u0 = an->u0A;
                    L[count].u2 = an->u0C;
                    L[count].f4 = 0.0f;
                    count++;
                } else {
                    COB_tt_NavWall_* wall = NavWallGet(layer, L[count - 1].u0);
                    if (count + 1 > cap) {
                        cap = cap + 5;
                        L = (COB_tt_NavRec8_*)fn_800404E8(lbl_804A807C, L, cap * 8);
                    }
                    L[count].u0 = L[count - 1].u0;
                    L[count].u2 = (L[count - 1].u2 + 1) % wall->u0;
                    L[count].f4 = 0.0f;
                    count++;
                    for (unsigned short k2 = 0; k2 < n->u0E; k2++) {
                        if (flag[k2] == 0) {
                            COB_tt_NavLinkE_* link = NavLinkGet(layer, n->p2C[k2]);
                            an = NavNodeGet(layer, link->u0 == node ? link->u2 : link->u0);
                            if (an->u0A == L[count - 1].u0 && an->u0C == L[count - 1].u2) {
                                flag[k2] = 1;
                                if (count + 1 > cap) {
                                    cap = cap + 5;
                                    L = (COB_tt_NavRec8_*)fn_800404E8(lbl_804A807C, L, cap * 8);
                                }
                                L[count].u0 = rec[k2].u0;
                                L[count].u2 = rec[k2].u2;
                                L[count].f4 = rec[k2].f4;
                                count++;
                                break;
                            }
                        }
                    }
                }
            }

            if (count == 500) {
                fn_800403C4(lbl_804A807C, L);
                if (!(n->u14 & 1)) {
                    continue;
                }
                break;
            }
            n->u34[side] = count;
            n->p38[side] = fn_800404E8(lbl_804A807C, L, count * 8);
            if (n->u14 & 1) {
                break;
            }
        }
    }

end:
    fn_80040488(lbl_804A807C, flag);
    for (int j = (int)n->u0E - 1; j >= 0; j--) {
        COB_tt_NavLinkE_* link = NavLinkGet(layer, n->p2C[j]);
        for (w = 0; w < link->u4; w++) {
            if (NavWallGet(layer, link->p1C[w])->u8 & 0x4000) {
                NavLinkDel(layer, n->p2C[j]);
                NavPathLinkDel(layer->u0, n->p2C[j]);
                break;
            }
        }
    }
    Q3NavNodeAdd(p74, layer->u0, node);
}

// Length-3 vector difference of two layer points (x, y as shorts, z as float).
void COB_Vec3Sub(COB_tt_Vector3* out, const COB_tt_Vector3* a, const COB_tt_Vector3* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

// Squared norm of a layer point: z*z + x*x + y*y (x and y as integers).
float COB_f32_Vec3SqrNorm(const COB_tt_Vector3* v) {
    return v->z * v->z + (float)(v->x * v->x) + (float)(v->y * v->y);
}

// Releases one static/dyn node: its links, its link list, its buffer entry, then pushes it on the dyn free list.
void COB::NavNodeDel(COB_tt_Layer* layer, unsigned short node) {
    COB_tt_NavNode_* n = layer->p80 + (node - layer->u0C);
    while (n->u0E != 0) {
        NavLinkDel(layer, n->p2C[n->u0E - 1]);
    }
    if (n->u10 != 0) {
        fn_800403C4(lbl_804A807C, n->p2C);
        n->p2C = 0;
        n->u0E = 0;
        n->u10 = 0;
    }
    Q3NavNodeDel(p74, layer->u0, node);
    if (n->u14 & 1) {
        fn_800403C4(lbl_804A807C, n->p0);
    }
    if (n->u14 & 0x10) {
        NavNodeBufferDel(layer, node);
    }
    layer->u10--;
    n->u18 = layer->u14;
    layer->u14 = node - layer->u0C;
    n->u14 = 2;
}

// Engine heap helpers: written inline, they keep the two stores of a grow branch apart (no tail merge).
inline void* COB_Alloc(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }
inline void* COB_Realloc(void* p, unsigned long n) { return fn_800404E8(lbl_804A807C, p, n); }

// Adds a node at pos with flags e to the layer's dyn nodes (reusing the free head). With bit 3 of e it also
// records the pending wall nodes of lbl_8054DEF0, links them to the new node, and builds its silhouette when bit 0.
// NONMATCHING: 99.6% register allocation only (callee-saved registers of n / e / s rotated)
unsigned short COB::NavNodeAdd(COB_tt_Layer* layer, COB_tt_Vector3* pos, unsigned long a, unsigned long b,
                               unsigned short c, unsigned short d, unsigned long e, SCR* s, unsigned short g) {
    COB_tt_NavNode_* n2;
    unsigned long i;
    unsigned short idx;
    unsigned short other;
    COB_tt_NavNode_* n;
    if ((int)layer->u10 + 1 > (int)layer->u12) {
        unsigned short& cap = layer->u12;
        cap = cap + 0x64;
        if (layer->p80 != 0) {
            layer->p80 = (COB_tt_NavNode_*)fn_800404E8(lbl_804A807C, layer->p80, cap * 0x40);
        } else {
            layer->p80 = (COB_tt_NavNode_*)fn_8001CBD8(lbl_804A807C, cap * 0x40);
        }
        for (unsigned short i = layer->u10; i < layer->u12; i++) {
            layer->p80[i].u18 = i + 1;
            layer->p80[i].u14 = 2;
        }
        layer->u14 = layer->u10;
    }
    n = &layer->p80[layer->u14];
    idx = (unsigned short)(layer->u14 + layer->u0C);
    layer->u14 = (unsigned short)n->u18;
    layer->u10++;
    memset(n, 0, 0x40);
    n->p0 = pos;
    n->u14 = e;
    n->u18 = (a & 0xFF) | (b << 8);
    n->u0A = c;
    n->u0C = d;
    n->u1C = s;
    if (e & 1) {
        n->p0 = (COB_tt_Vector3*)fn_8001CBD8(lbl_804A807C, 8);
        COB_Vec3Copy(n->p0, pos);
    }
    if (e & 8) {
        fn_801452B8(this, layer, n, n->p0);
        if (g != 0xFFFF) {
            if ((int)lbl_8054DEEC + 1 > (int)lbl_8054DEEE) {
                unsigned short& cap = lbl_8054DEEE;
                cap = cap + 10;
                if (lbl_8054DEF0 != 0) {
                    lbl_8054DEF0 = (unsigned short*)COB_Realloc(lbl_8054DEF0, cap * 2);
                } else {
                    lbl_8054DEF0 = (unsigned short*)COB_Alloc(cap * 2);
                }
            }
            lbl_8054DEF0[lbl_8054DEEC++] = g;
        }
        unsigned long fl;
        if (e & 0x20) {
            fl = 0x21;
        } else if (e & 0x40) {
            fl = 0x20;
        } else {
            fl = 0x80;
        }
        if (e & 4) {
            fl |= 4;
        }
        for (i = 0; i < lbl_8054DEEC; i++) {
            other = lbl_8054DEF0[i];
            n2 = NavNodeGet(layer, other);
            if (n2->u14 & 0x14) {
                fl = fl & ~2UL;
            } else {
                fl = fl | 2;
            }
            if (NavWallRayCast(layer, n->p0, n->u18, n->u0A, n->u0C, n2->p0, n2->u18, n2->u0A, n2->u0C,
                               0xFFFF, 0xFFFF, fl) == 0) {
                unsigned long r21 = 0;
                if (e & 4) {
                    r21 |= 0x10;
                }
                if (n2->u0A != 0xFFFF) {
                    if (NavNodeInSilhouetteZone(layer, n2, n->p0) == 2) {
                        r21 |= 2;
                    }
                }
                NavLinkAdd(layer, idx, other, r21, 0, 0.0f, 0);
            }
        }
        if (e & 1) {
            NavNodeBuildSilhouette(layer, idx);
        }
    }
    return idx;
}

// Processes up to 4 buffered nodes: ponderation, then the silhouette of each.
void COB::NavNodeBufferApply() {
    for (unsigned short i = 0; i < 4 && lbl_8054DEA4 != 0; i++) {
        COB_tt_Layer* layer;
        COB_tt_BufEnt_* e = lbl_8054DEB0 + lbl_8054DEA8;
        layer = e->cob->p70[e->layer];
        e->cob->NavPonderationSet(layer->u0, 1);
        e->cob->NavNodeBuildSilhouette(layer, e->node);
        lbl_8054DEA8 = (lbl_8054DEA8 + 1) % lbl_8054DEA0;
        lbl_8054DEA4 = lbl_8054DEA4 - 1;
    }
}

// Marks a node as buffered (flag 0x10) and appends (this, layer, node) to the ring buffer.
void COB::NavNodeBufferAdd(COB_tt_Layer* layer, unsigned short node) {
    COB_tt_NavNode_* n = NavNodeGet(layer, node);
    n->u14 |= 0x10;
    if (lbl_8054DEA4 + 1 > lbl_8054DEA0) {
        lbl_8054DEA0 = lbl_8054DEA0 + 0x32;
        if (lbl_8054DEB0 != 0) {
            lbl_8054DEB0 = (COB_tt_BufEnt_*)fn_800404E8(lbl_804A807C, lbl_8054DEB0, lbl_8054DEA0 * 8);
            lbl_8054DEA8 = 0;
            lbl_8054DEAC = lbl_8054DEA4;
        } else {
            lbl_8054DEB0 = (COB_tt_BufEnt_*)fn_8001CBD8(lbl_804A807C, lbl_8054DEA0 * 8);
        }
    }
    lbl_8054DEA4 = lbl_8054DEA4 + 1;
    lbl_8054DEB0[lbl_8054DEAC].cob = this;
    lbl_8054DEB0[lbl_8054DEAC].layer = layer->u0;
    lbl_8054DEB0[lbl_8054DEAC].node = node;
    lbl_8054DEAC = (lbl_8054DEAC + 1) % lbl_8054DEA0;
}

// Removes (this, layer, node) from the ring buffer by moving the last entry into its slot.
void COB::NavNodeBufferDel(COB_tt_Layer* layer, unsigned short node) {
    for (unsigned long i = lbl_8054DEA8; i != lbl_8054DEAC; i = (i + 1) % lbl_8054DEA0) {
        if (lbl_8054DEB0[i].cob == this && layer->u0 == lbl_8054DEB0[i].layer && node == lbl_8054DEB0[i].node) {
            lbl_8054DEA4--;
            lbl_8054DEAC = (lbl_8054DEAC + lbl_8054DEA0 - 1) % lbl_8054DEA0;
            memcpy(&lbl_8054DEB0[i], &lbl_8054DEB0[lbl_8054DEAC], sizeof(COB_tt_BufEnt_));
            return;
        }
    }
}

// Adds an external reference (position, radius, ctx) on the layer and creates its node.
// The capacity is updated through a reference (as an engine grow macro would): the plain
// `layer->u18 = layer->u18 + 5` form swaps the count / capacity registers.
extern "C" unsigned short fn_801418D4(COB* self, COB_tt_Layer* layer, MTH_tt_Vector3* pos, unsigned long ctx,
                                      float radius) {
    if ((int)layer->u16 + 1 > (int)layer->u18) {
        unsigned short& cap = layer->u18;
        cap = cap + 5;
        if (layer->p84 != 0) {
            layer->p84 = (COB_tt_ExtRef_*)fn_800404E8(lbl_804A807C, layer->p84, cap * 0x18);
        } else {
            layer->p84 = (COB_tt_ExtRef_*)fn_8001CBD8(lbl_804A807C, cap * 0x18);
        }
        for (unsigned long i = layer->u16; i < layer->u18; i++) {
            layer->p84[i].u0 = 0xFFFF;
            layer->p84[i].u2 = (unsigned short)(i + 1);
            layer->p84[i].u8 = 0;
        }
        layer->u1A = layer->u16;
    }
    unsigned short idx = layer->u1A;
    COB_tt_ExtRef_* ref = &layer->p84[idx];
    layer->u1A = ref->u2;
    layer->u16++;
    MTH_M_VecCopy(&ref->v, pos);
    ref->u8 = ctx;
    ref->f4 = radius;
    fn_80141AB4(self, layer, idx);
    return idx;
}

// Deletes the nodes of every external reference of the layer.
void COB::NavNodeExternalInvalidate(COB_tt_Layer* layer) {
    for (unsigned long i = 0; i < layer->u18; i++) {
        COB_tt_ExtRef_* r = &layer->p84[i];
        if (r->u8 != 0 && r->u0 != 0xFFFF) {
            NavNodeDel(layer, r->u0);
            r->u0 = 0xFFFF;
        }
    }
}

// Transforms the external reference's point into the owner's local space (x, y as shorts, z as float, all x100),
// adds the node through NavNodeAdd when a triangle is found under it, else marks the reference empty.
// The paired-single block is the engine's inline TrMatrix * point macro (tmp = inv.m * ref->v + inv.t); the
// compiler schedules it with the surrounding code, so the register-variable declaration order matters.
extern "C" void fn_80141AB4(COB* self, COB_tt_Layer* layer, unsigned short idx) {
    OBJ_tt_* o = self->p18;
    COB_tt_ExtRef_* ref = &layer->p84[idx];
    if (o->flags18 & 0x08000000) {
        fn_801109FC(o, 1, 1);
    }
    MTH_tt_TrMatrix inv;
    MTH_TrMatrixInvert(&inv, o->m0);
    MTH_tt_Vector3 tmp;
    {
        register MTH_tt_Vector3* t = &inv.t;
        register float* m = (float*)inv.m;
        register MTH_tt_Vector3* sv = &ref->v;
        register MTH_tt_Vector3* o = &tmp;
        register float a6, a3, a5, a7, a2, a4, a1, a0;
        asm {
            psq_l a0, 0(sv), 0, 0
            psq_l a2, 0(m), 0, 0
            psq_l a1, 8(sv), 1, 0
            ps_muls0 a3, a2, a0
            psq_l a2, 0x10(m), 0, 0
            psq_l a5, 0x18(m), 1, 0
            psq_l a6, 0(t), 0, 0
            ps_madds1 a4, a2, a0, a3
            psq_l a2, 0x20(m), 0, 0
            psq_l a7, 8(t), 1, 0
            ps_madds0 a3, a2, a1, a4
            psq_l a4, 0x8(m), 1, 0
            ps_merge00 a2, a4, a5
            psq_l a5, 0x28(m), 1, 0
            ps_add a6, a3, a6
            ps_mul a4, a0, a2
            psq_st a6, 0(o), 0, 0
            ps_mul a2, a1, a5
            ps_sum0 a5, a4, a5, a4
            ps_add a2, a2, a5
            ps_add a6, a2, a7
            psq_st a6, 8(o), 1, 0
        }
    }
    COB_tt_Vector3 q;
    q.x = 100.0f * tmp.x;
    q.y = 100.0f * tmp.y;
    q.z = 100.0f * tmp.z;
    self->NavPonderationSet(layer->u0, 1);
    unsigned long a;
    unsigned long b;
    if (self->NavTriGet(&q, ref->f4, a, b) != 0) {
        fn_80146E74(self, layer, &q, &a, &b);
        ref->u0 = self->NavNodeAdd(layer, &q, a, b, 0xFFFF, 0xFFFF, 9, (SCR*)ref->u8, 0xFFFF);
    } else {
        ref->u0 = 0xFFFF;
    }
}

// Calls fn_80141AB4 for every in-use external reference.
extern "C" void fn_80141C68(COB* self, COB_tt_Layer* layer) {
    for (unsigned long i = 0; i < layer->u18; i++) {
        if (layer->p84[i].u8 != 0) {
            fn_80141AB4(self, layer, (unsigned short)i);
        }
    }
}

// Invalidates the external references, frees their table and resets the counters.
void COB::NavNodeExternalDel(COB_tt_Layer* layer) {
    NavNodeExternalInvalidate(layer);
    fn_800403C4(lbl_804A807C, layer->p84);
    layer->p84 = 0;
    layer->u16 = 0;
    layer->u18 = 0;
    layer->u1A = 0xFFFF;
}

// Loads the navigation nodes of a layer from the stream: count, then per node its wall, point, flags and
// (for layers with u08 in 8..0x14) two link record lists.
void COB::NavNodeLoad(unsigned char** stream, COB_tt_Layer* layer) {
    unsigned short j;
    unsigned short k;
    unsigned long i;
    COB_tt_NavNode_* node;
    unsigned long n = layer->u0C = fn_8002CC1C(stream, 2, 0);
    layer->u0E = n;
    if (n == 0) {
        return;
    }
    layer->p7C = (COB_tt_NavNode_*)fn_8001CBD8(lbl_804A807C, n << 6);
    memset(layer->p7C, 0, (unsigned long)layer->u0C << 6);
    for (i = 0; i < layer->u0C; i++) {
        node = &layer->p7C[i];
        node->u0A = fn_8002CC1C(stream, 2, 0);
        node->u0C = fn_8002CC1C(stream, 2, 0);
        node->u18 = fn_8002CCDC(stream, 2, 0, 0);
        node->p0 = layer->p94[node->u0A].p1C + node->u0C;
        if (u08 < 8) {
            // old format: two lists of vectors that are read and dropped
            MTH_tt_Vector3 skip;
            unsigned short c1 = fn_8002CC1C(stream, 2, 0);
            for (unsigned short m = 0; m < c1; m++) {
                fn_8002CE84(&skip, stream, 2, 0);
            }
            unsigned short c2 = fn_8002CC1C(stream, 2, 0);
            for (unsigned short m = 0; m < c2; m++) {
                fn_8002CE84(&skip, stream, 2, 0);
            }
        } else if (u08 != 0x15) {
            for (k = 0; k < 2; k++) {
                node->u34[k] = fn_8002CC1C(stream, 2, 0);
                if (node->u34[k] != 0) {
                    node->p38[k] = fn_8001CBD8(lbl_804A807C, (unsigned long)node->u34[k] << 3);
                    for (j = 0; j < node->u34[k]; j++) {
                        ((COB_tt_NavRec8_*)node->p38[k])[j].u0 = fn_8002CC1C(stream, 2, 0);
                        ((COB_tt_NavRec8_*)node->p38[k])[j].u2 = fn_8002CC1C(stream, 2, 0);
                        ((COB_tt_NavRec8_*)node->p38[k])[j].f4 = fn_8002CE54(stream, 2, 0);
                    }
                }
            }
        }
    }
}

// Stores the type; for types 1..3 releases the SnP reference of this object.
void COB::SetCobType(unsigned short type, unsigned long unused) {
    u3C = type;
    if ((unsigned long)(type - 1) <= 2 && p20 != 0) {
        SnP_ManagerBody_* m = (SnP_ManagerBody_*)SnP_Manager::po_GetManager();
        SnP* s = m->count != 0 ? m->list[0] : 0;
        s->DestroyRef(p20, 1);
        p20 = 0;
    }
}

// Rebuilds the layer's ponderation table: per node index, 0 when the mask bit is set, 1 when flag is set,
// otherwise at least 1. Then recomputes the active-bit mask of the table and copies the layer threshold.
void COB::NavPonderationSet(unsigned short idx, unsigned long flag) {
    COB_tt_Layer* layer = p70[idx];
    lbl_804B2AF0.mask[0] = layer->mask[0];
    lbl_804B2AF0.mask[1] = layer->mask[1];
    lbl_804B2AF0.mask[2] = layer->mask[2];
    lbl_804B2AF0.mask[3] = layer->mask[3];
    lbl_804B2AF0.mask[4] = layer->mask[4];
    lbl_804B2AF0.mask[5] = layer->mask[5];
    lbl_804B2AF0.mask[6] = layer->mask[6];
    lbl_804B2AF0.mask[7] = layer->mask[7];
    for (unsigned short i = 0; i < 8; i++) {
        for (unsigned short j = 0; j < 32; j++) {
            if (lbl_804B2AF0.mask[i] & (1UL << j)) {
                lbl_804B2AF0.fNode[i * 32 + j] = 0.0f;
            } else if (flag != 0) {
                lbl_804B2AF0.fNode[i * 32 + j] = 1.0f;
            } else {
                lbl_804B2AF0.fNode[i * 32 + j] = (float)__fsel(lbl_804B2AF0.fNode[i * 32 + j] - 1.0f, lbl_804B2AF0.fNode[i * 32 + j], 1.0);
            }
        }
    }
    lbl_804B2AF0.f4C0 = layer->f6C;
    lbl_804B2AF0.bits4BC = 0;
    for (unsigned short k = 0; k < 32; k++) {
        if (lbl_804B2AF0.fA[k]) {
            lbl_804B2AF0.bits4BC |= 1UL << k;
        }
    }
    lbl_804B2AF0.f18 = layer->f70;
}

// True when the triangle's material (from K3D geometric) is not in the layer's blocked set.
unsigned long COB::NavTriangleIsValid(unsigned long a, unsigned long b) {
    if (b == 0xFFFFFFFF) {
        return 0;
    }
    K3D_geometric* g = p24;
    K3D_geometric_GRec_* r = &g->p60[a];
    if (r->pC == 0) {
        return 0;
    }
    float* f = (float*)((char*)r->pC + b * 0xC + 0x8);
    if (*f < lbl_804B2AF0.f4C0) {
        return 0;
    }
    unsigned short mid16 = g->GMatID(0, a, b);
    if (mid16 > 0xFF) {
        return 0;
    }
    unsigned long mid = mid16;
    unsigned long w = mid >> 5;
    unsigned long bit = mid - (w << 5);
    return (lbl_804B2AF0.mask[w] & (1UL << bit)) == 0;
}

// Same test as NavTriangleIsValid against the layer's own mask and threshold (f6C).
extern "C" unsigned long fn_80142268(COB* self, unsigned long a, unsigned long b) {
    if (b == 0xFFFFFFFF) {
        return 0;
    }
    K3D_geometric* g = self->p24;
    K3D_geometric_GRec_* r = &g->p60[a];
    float* f = (float*)((char*)r->pC + b * 0xC + 0x8);
    if (*f < lbl_804B2AF0.f4C0) {
        return 0;
    }
    unsigned short mid16 = g->GMatID(0, a, b);
    if (mid16 > 0xFF) {
        return 0;
    }
    unsigned long mid = mid16;
    unsigned long w = mid >> 5;
    unsigned long bit = mid - (w << 5);
    return (lbl_804B2AF0.mask[w] & (1UL << bit)) == 0;
}

// Same as fn_80142268 with the layer's threshold (+0x6C) and the layer's own mask (+0x2C).
extern "C" unsigned long fn_8014232C(COB* self, COB_tt_Layer* layer, unsigned long a, unsigned long b) {
    if (b == 0xFFFFFFFF) {
        return 0;
    }
    K3D_geometric* g = self->p24;
    K3D_geometric_GRec_* r = &g->p60[a];
    float* f = (float*)((char*)r->pC + b * 0xC + 0x8);
    if (*f < layer->f6C) {
        return 0;
    }
    unsigned short mid16 = g->GMatID(0, a, b);
    if (mid16 > 0xFF) {
        return 0;
    }
    unsigned long mid = mid16;
    unsigned long w = mid >> 5;
    unsigned long bit = mid - (w << 5);
    return (layer->mask[w] & (1UL << bit)) == 0;
}

// Releases the zone/routing data (when asked), the Q3 data and every layer, then the layer table.
void COB::NavDataDestroy(unsigned long a, unsigned long b) {
    u6E = 0;
    if (a != 0) {
        NavZoneListDestroy();
    }
    if (b != 0) {
        NavRoutingDataDestroy();
    }
    Q3Free();
    if (u6C != 0) {
        if (lbl_8054DEBE != 0) {
            lbl_8054DEBE = 0;
            fn_800403C4(lbl_804A807C, lbl_8054DEC0);
            lbl_8054DEC0 = 0;
        }
        if (lbl_8054DEC6 != 0) {
            lbl_8054DEC4 = 0;
            lbl_8054DEC6 = 0;
            fn_800403C4(lbl_804A807C, lbl_8054DEC8);
            lbl_8054DEC8 = 0;
        }
        if (lbl_8054DED2 != 0) {
            lbl_8054DED0 = 0;
            lbl_8054DED2 = 0;
            fn_800403C4(lbl_804A807C, lbl_8054DED4);
            lbl_8054DED4 = 0;
            fn_800403C4(lbl_804A807C, lbl_8054DED8);
            lbl_8054DED8 = 0;
        }
        if (lbl_8054DEEE != 0) {
            lbl_8054DEEC = 0;
            lbl_8054DEEE = 0;
            fn_800403C4(lbl_804A807C, lbl_8054DEF0);
            lbl_8054DEF0 = 0;
        }
        if (lbl_8054DF0C != 0) {
            lbl_8054DF08 = 0;
            fn_800403C4(lbl_804A807C, lbl_8054DF0C);
            lbl_8054DF0C = 0;
        }
        NavDynDataDel(1);
        for (unsigned short i = 0; i < u6C; i++) {
            NavLayerDestroy(i, 1);
        }
        fn_800403C4(lbl_804A807C, p70);
        p70 = 0;
        u6C = 0;
        if (lbl_8054DEB0 != 0 && lbl_8054DEA4 == 0) {
            fn_800403C4(lbl_804A807C, lbl_8054DEB0);
            lbl_8054DEB0 = 0;
            lbl_8054DEA0 = 0;
            lbl_8054DEA8 = 0;
            lbl_8054DEAC = 0;
        }
    }
}

// Zeroes the 0x10 bytes of per-object navigation state (layer count, layer table, Q3 pointer).
void COB::NavDataInit() {
    memset((char*)this + 0x6C, 0, 0x10);
}

// Deletes the node of wall index wall from every active path of this layer that uses that wall.
void COB::NavPathWallDel(unsigned short li, unsigned short wall) {
    int k;
    COB_tt_Path_* r;
    COB_tt_Layer* layer = p70[li];
    unsigned short i = lbl_804B2AC8.u4;
    while (i != 0xFFFF) {
        r = &lbl_804B2AC8.p24[i];
        if (r->layer == (void*)this && r->u0C == li) {
            if (r->u10 != 0xFFFF) {
                unsigned short end = NavLinkGet(layer, r->u10)->u2;
                COB_tt_NavNode_* nd = NavNodeGet(layer, end);
                if (nd->u0A == wall) {
                    r->u10 = 0xFFFF;
                }
            }
            if (r->p34 == 0 && (r->flags24 & 1)) {
                if (r->flags24 & 2) {
                    for (k = (int)r->u18 - 2; k >= 0; k--) {
                        COB_tt_NavNode_* nd = NavNodeGet(layer, r->p40[k]);
                        if (nd->u0A == wall) {
                            r->p34 |= 2;
                            break;
                        }
                    }
                } else {
                    r->p34 |= 8;
                }
            }
        }
        i = lbl_804B2AC8.p24[i].u14;
    }
}

// Deletes the link of the path (layer li, link index) from every active path of the layer.
void COB::NavPathLinkDel(unsigned short li, unsigned short link) {
    int k;
    COB_tt_Path_* r;
    unsigned short i = lbl_804B2AC8.u4;
    while (i != 0xFFFF) {
        r = &lbl_804B2AC8.p24[i];
        if (r->layer == (void*)this && r->u0C == li && r->p34 == 0 && (r->flags24 & 2) != 0) {
            if (r->u10 == link) {
                r->u10 = 0xFFFF;
                r->p34 |= 4;
            } else {
                for (k = (int)r->u18 - 3; k >= 0; k--) {
                    if (link == r->p44[k]) {
                        r->p34 |= 4;
                        break;
                    }
                }
            }
        }
        i = lbl_804B2AC8.p24[i].u14;
    }
}

// Marks the active path records of this layer's node index as having a wall (flag 0x10).
extern "C" void fn_80142804(COB* self, unsigned long idx) {
    unsigned short i = lbl_804B2AC8.u4;
    while (i != 0xFFFF) {
        COB_tt_Path_* r = &lbl_804B2AC8.p24[i];
        if (r->layer == (void*)self && r->u0C == (unsigned short)idx && r->p34 == 0 && (r->flags24 & 1) && !(r->flags24 & 2)) {
            r->p34 |= 0x10;
        }
        i = lbl_804B2AC8.p24[i].u14;
    }
}

// Creates a path record: grows the pool (re-pointing the active paths' end points) when full, takes the free head,
// appends it to the active list and allocates its node list (count u16) and link list (count - 1 u16).
// Returns the new record index.
extern "C" unsigned short fn_80142884(COB* self, unsigned short li, unsigned short count, unsigned long a6) {
    COB_tt_Path_* rec;
    unsigned short idx;
    if ((int)lbl_804B2AC8.u0 + 1 > (int)lbl_804B2AC8.u2) {
        unsigned short& cap = lbl_804B2AC8.u2;
        cap = cap + 0x14;
        if (lbl_804B2AC8.p24 != 0) {
            lbl_804B2AC8.p24 = (COB_tt_Path_*)fn_800404E8(lbl_804A807C, lbl_804B2AC8.p24, cap * 0x58);
            for (unsigned short i = 0; i < lbl_804B2AC8.u0; i++) {
                COB_tt_Path_* r = &lbl_804B2AC8.p24[i];
                COB_tt_Layer* lay = ((COB*)r->layer)->p70[r->u0C];
                if (r->u0E != 0xFFFF) {
                    self->NavNodeGet(lay, r->u0E)->p0 = &r->v48;
                }
                if (r->u12 != 0xFFFF) {
                    self->NavNodeGet(lay, r->u12)->p0 = &r->v50;
                }
            }
        } else {
            lbl_804B2AC8.p24 = (COB_tt_Path_*)fn_8001CBD8(lbl_804A807C, cap * 0x58);
        }
        for (unsigned short i = lbl_804B2AC8.u0; i < lbl_804B2AC8.u2; i++) {
            lbl_804B2AC8.p24[i].u18 = i + 1;
            lbl_804B2AC8.p24[i].flags24 = 8;
        }
        lbl_804B2AC8.u8 = lbl_804B2AC8.u0;
    }
    idx = lbl_804B2AC8.u8;
    rec = &lbl_804B2AC8.p24[idx];
    lbl_804B2AC8.u8 = rec->u18;
    if (lbl_804B2AC8.u4 == 0xFFFF) {
        lbl_804B2AC8.u4 = idx;
    }
    if (lbl_804B2AC8.u6 != 0xFFFF) {
        lbl_804B2AC8.p24[lbl_804B2AC8.u6].u14 = idx;
    }
    rec->u16 = lbl_804B2AC8.u6;
    rec->u14 = 0xFFFF;
    lbl_804B2AC8.u6 = idx;
    rec->u18 = 0;
    rec->u1A = 0;
    rec->u20 = 0xFFFFFFFF;
    rec->layer = self;
    rec->u4 = a6;
    rec->u0E = 0xFFFF;
    rec->u10 = 0xFFFF;
    rec->u12 = 0xFFFF;
    rec->u0C = li;
    rec->u1C = count;
    rec->p40 = (unsigned short*)fn_8001CBD8(lbl_804A807C, (count * 2 - 1) * 2);
    rec->p44 = (unsigned short*)((char*)rec->p40 + count * sizeof(unsigned short));
    memset(rec->p40, 0, count * sizeof(unsigned short));
    rec->p34 = 1;
    rec->flags24 = 0;
    rec->p38 = 0;
    rec->p3C = 0;
    rec->u28 = *(unsigned long*)((char*)&lbl_804B2AF0 + 4);
    rec->u2C = *(unsigned long*)((char*)&lbl_804B2AF0 + 8);
    rec->u30 = lbl_804B2AF0.bits4BC;
    lbl_804B2AC8.u0++;
    return idx;
}
