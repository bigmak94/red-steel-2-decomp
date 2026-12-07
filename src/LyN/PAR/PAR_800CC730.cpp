// SCR communication link natives and accessors, engine 0x800CC730-0x800CD10C (packet D0473).
// Each script native first resolves the pending request in the mix state word (lbl_8054DDF0 +0x2380C, see ACT_8008AFC4.cpp),
// dequeues the next request (+0x23810 -> +0x2380C), pops its arguments and pushes the result. The accessors
// (fn_800CC8E4 / CA30 / CB78 / CCCC4 / CCE0C) read a link through a ComLinkID and return one of its fields.
// The static initializer of the original unit (__sinit_\SCR_com_cpp) is written by hand as fn_800CD10C at the end.
#include "LyN/lyn.h"

#define U32(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define PTR(p, o) (*(char**)((char*)(p) + (o)))

// Same layouts as PAR_800CB680.cpp (SCR communication links).
struct SCR_tt_ComLinkID_ {
    unsigned short head;           // +0x00
    unsigned short index;          // +0x02
    unsigned long stamp;           // +0x04
};

struct SCR_tt_ComPair_ {
    SCR_tt_ComLinkID_ idB;         // +0x00
    SCR_tt_ComLinkID_ idA;         // +0x08
    SCR_tt_ComPair_* next;         // +0x10
    float f14;                     // +0x14
    float f18;                     // +0x18
};

struct SCR_tt_ComLink_ {
    SCR_tt_ComLinkID_ id;          // +0x00
    void* p8;                      // +0x08
    unsigned long tag;             // +0x0C
    unsigned long p10;             // +0x10
    SCR_tt_ComPair_* pair;         // +0x14
    SCR_tt_ComPair_* sub;          // +0x18
    SCR_tt_ComLink_* next;         // +0x1C
    unsigned short limit;          // +0x20
    unsigned short flags;          // +0x22
    float timer;                   // +0x24
    unsigned long value;           // +0x28
};

class TOOsarray {
public:
    void SetFastMode(unsigned long mode);
    void* data;                    // +0x00
    unsigned long stride;          // +0x04
    char pad08[4];
    unsigned long count;           // +0x0C
    char pad10[4];
    unsigned long fastMode;        // +0x14
    unsigned long isFloat;         // +0x18
    unsigned long limit;           // +0x1C
};

struct SCR_tt_ComChannel_ {
    unsigned short count;          // +0x00
    unsigned short cap;            // +0x02
    unsigned short grow;           // +0x04
    unsigned short flags;          // +0x06
    SCR_tt_ComLink_* links;        // +0x08
    SCR_tt_ComLink_* active;       // +0x0C
    SCR_tt_ComLink_* freeList;     // +0x10
    unsigned long stamp;           // +0x14
    TOOsarray sarr;                // +0x18 (0x38 bytes per channel)
};

extern SCR_tt_ComChannel_ lbl_804AEF48[0x80];      // table A
extern char* lbl_8054DDF0;                          // mix state (pointer)
extern char* lbl_8054DD84;                          // ViD singleton
extern unsigned long lbl_8054DE20;
extern unsigned long lbl_8054DE24;
extern unsigned long* lbl_8054DE1C;

extern "C" long fn_8007E2C0();                      // pop long
extern "C" float fn_8007F238();                     // pop float
extern "C" void fn_8007E434(long);                  // push long
extern "C" unsigned long fn_80076DE4(void* vid, void* table, unsigned short type, unsigned long index);  // ViD::po_ModifierGetByType in R4
extern "C" void* fn_800CC538(long n);              // pop a pointer from the VM pointer stack
extern "C" void fn_800CC67C(void* owner, unsigned long tag, SCR_tt_ComLinkID_* id, unsigned long chan,
                            unsigned long limit, unsigned long value, float timer);
long SCR_ComLinkIDIsValid(SCR_tt_ComLinkID_* id, unsigned long checkChannel);
SCR_tt_ComLink_* SCR_GetComLinkP(SCR_tt_ComLinkID_* id);
void SCR_ComKillLink(SCR_tt_ComLink_* l);

// Resolve the request word src into dst when it is pending (the prologue of every native). (the mix state at lbl_8054DDF0 + 0x20000). The state is written only on the pending path, as in the original.
#define PAR_RESOLVE_WORD(src, dst)                                                                                  \
    {                                                                                                               \
        unsigned long rv_ = (src);                                                                                  \
        if (rv_ & 1) {                                                                                              \
            if (rv_ & 0x10000) {                                                                                    \
                dst = fn_80076DE4(lbl_8054DD84, PTR(lbl_8054DD84, 0xC) + 0x18,                                     \
                                  (rv_ & 0xFFFF0000) >> 17, (unsigned short)((rv_ & 0xFFFF) >> 1));                \
            } else {                                                                                                \
                dst = fn_80076DE4(lbl_8054DD84, PTR(lbl_8054DDF0 + 0x20000, 0x3804) + 0x2c,                                            \
                                  (rv_ & 0xFFFF0000) >> 17, (unsigned short)((rv_ & 0xFFFF) >> 1));                \
            }                                                                                                       \
        }                                                                                                           \
    }

// Take the pending request of the mix state (lbl_8054DDF0 + 0x2380C) and advance the head to +0x23810.
// Bit 0 set: the head is a packed modifier handle, resolved by fn_80076DE4 (ViD::po_ModifierGetByType)
// in the ViD table (bit 16) or in the state's own table (+0x23804).
#define PAR_TAKE_POP(CUR)                                                                                               {                                                                                                                       char* s_ = lbl_8054DDF0 + 0x20000;                                                                                  unsigned long v_ = U32(s_, 0x380C);                                                                                 if (v_ & 1) {                                                                                                           if (v_ & 0x10000) {                                                                                                     U32(lbl_8054DDF0, 0x2380C) = fn_80076DE4(lbl_8054DD84, PTR(lbl_8054DD84, 0xC) + 0x18,                                                                       (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));             } else {                                                                                                                U32(lbl_8054DDF0, 0x2380C) = fn_80076DE4(lbl_8054DD84, PTR(s_, 0x3804) + 0x2c,                                                                               (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));             }                                                                                                               }                                                                                                                   CUR = U32(lbl_8054DDF0, 0x2380C);                                                                                   U32(lbl_8054DDF0, 0x2380C) = U32(lbl_8054DDF0, 0x23810);                                                        }

// ---- 0x800CC730: script native (pops value, timer, limit, chan, id, tag; sets the tag of a link in table B)
extern "C" char* fn_800CC730(char* pc) {
    PAR_RESOLVE_WORD(U32(lbl_8054DDF0 + 0x20000, 0x380C), U32(lbl_8054DDF0 + 0x20000, 0x380C));
    char* rec = (char*)U32(lbl_8054DDF0 + 0x20000, 0x380C);
    U32(lbl_8054DDF0 + 0x20000, 0x380C) = U32(lbl_8054DDF0 + 0x20000, 0x3810);
    long chan;
    SCR_tt_ComLinkID_* id;
    long limit;
    long value;
    float timer;
    value = fn_8007E2C0();
    timer = fn_8007F238();
    limit = fn_8007E2C0();
    chan = fn_8007E2C0();
    id = (SCR_tt_ComLinkID_*)fn_800CC538(8);
    lbl_8054DE20 = lbl_8054DE20 - 4;
    unsigned long c = lbl_8054DE24 - 1;
    lbl_8054DE24 = c;
    unsigned long tag = *(unsigned long*)lbl_8054DE1C[c];
    PAR_RESOLVE_WORD(tag, tag);
    fn_800CC67C(rec, tag, id, chan, limit, value, timer);
    return pc + 4;
}

// ---- 0x800CC8E4: link B's pair -> link A's value (p8), 0 when the link has no pair
// (defined after its caller fn_800CC950 in this file: the target calls it out of line)
extern "C" unsigned long fn_800CC8E4(void* rec, SCR_tt_ComLinkID_* id);

// Script native: pops the link ID and pushes fn_800CC8E4 (p8 of the paired link A).
extern "C" char* fn_800CC950(char* pc) {
    unsigned long rec;
    PAR_TAKE_POP(rec);
    fn_8007E434(fn_800CC8E4((void*)rec, (SCR_tt_ComLinkID_*)fn_800CC538(8)));
    return pc + 4;
}

extern "C" unsigned long fn_800CC8E4(void* rec, SCR_tt_ComLinkID_* id) {
    if (SCR_ComLinkIDIsValid(id, 1) == 0) return 0;
    SCR_tt_ComPair_* p = SCR_GetComLinkP(id)->pair;
    if (p != 0) return (unsigned long)SCR_GetComLinkP(&p->idA)->p8;
    return 0;
}

// ---- 0x800CCA30: pair -> link B's p8
extern "C" unsigned long fn_800CCA30(void* rec, SCR_tt_ComLinkID_* id) {
    if (SCR_ComLinkIDIsValid(id, 1) == 0) return 0;
    SCR_tt_ComPair_* p = SCR_GetComLinkP(id)->pair;
    if (p != 0) return (unsigned long)SCR_GetComLinkP(&p->idB)->p8;
    return 0;
}

// ---- 0x800CCA98: script native (pushes fn_800CCA30)
extern "C" char* fn_800CCA98(char* pc) {
    unsigned long rec;
    PAR_TAKE_POP(rec);
    fn_8007E434(fn_800CCA30((void*)rec, (SCR_tt_ComLinkID_*)fn_800CC538(8)));
    return pc + 4;
}

// ---- 0x800CCB78: pair -> link A's value (+0x28)
extern "C" unsigned long fn_800CCB78(void* rec, SCR_tt_ComLinkID_* id) {
    if (SCR_ComLinkIDIsValid(id, 1) == 0) return 0;
    SCR_tt_ComPair_* p = SCR_GetComLinkP(id)->pair;
    if (p != 0) return SCR_GetComLinkP(&p->idA)->value;
    return 0;
}

// ---- 0x800CCBE4: script native (pushes fn_800CCB78)
extern "C" char* fn_800CCBE4(char* pc) {
    unsigned long rec;
    PAR_TAKE_POP(rec);
    fn_8007E434(fn_800CCB78((void*)rec, (SCR_tt_ComLinkID_*)fn_800CC538(8)));
    return pc + 4;
}

// ---- 0x800CCCC4: pair -> link B's value (+0x28)
extern "C" unsigned long fn_800CCCC4(void* rec, SCR_tt_ComLinkID_* id) {
    if (SCR_ComLinkIDIsValid(id, 1) == 0) return 0;
    SCR_tt_ComPair_* p = SCR_GetComLinkP(id)->pair;
    if (p != 0) return SCR_GetComLinkP(&p->idB)->value;
    return 0;
}

// ---- 0x800CCD2C: script native (pushes fn_800CCCC4)
extern "C" char* fn_800CCD2C(char* pc) {
    unsigned long rec;
    PAR_TAKE_POP(rec);
    fn_8007E434(fn_800CCCC4((void*)rec, (SCR_tt_ComLinkID_*)fn_800CC538(8)));
    return pc + 4;
}

// ---- 0x800CCE0C: the link's p10 field, 0 when the ID is not valid
extern "C" unsigned long fn_800CCE0C(void* rec, SCR_tt_ComLinkID_* id) {
    if (SCR_ComLinkIDIsValid(id, 1) == 0) return 0;
    return SCR_GetComLinkP(id)->p10;
}

// ---- 0x800CCE5C: script native (pushes fn_800CCE0C)
extern "C" char* fn_800CCE5C(char* pc) {
    unsigned long rec;
    PAR_TAKE_POP(rec);
    fn_8007E434(fn_800CCE0C((void*)rec, (SCR_tt_ComLinkID_*)fn_800CC538(8)));
    return pc + 4;
}

// ---- 0x800CCF3C: script native (pops a link ID and kills that link when it is valid)
extern "C" char* fn_800CCF3C(char* pc) {
    PAR_RESOLVE_WORD(U32(lbl_8054DDF0 + 0x20000, 0x380C), U32(lbl_8054DDF0 + 0x20000, 0x380C));
    U32(lbl_8054DDF0 + 0x20000, 0x380C) = U32(lbl_8054DDF0 + 0x20000, 0x3810);
    SCR_tt_ComLinkID_* id = (SCR_tt_ComLinkID_*)fn_800CC538(8);
    if (SCR_ComLinkIDIsValid(id, 1) != 0) {
        SCR_ComKillLink(SCR_GetComLinkP(id));
    }
    return pc + 4;
}

// ---- 0x800CD028: script native (pops chan and limit; stores the limit of table A's channel chan at +0x34)
extern "C" char* fn_800CD028(char* pc) {
    PAR_RESOLVE_WORD(U32(lbl_8054DDF0 + 0x20000, 0x380C), U32(lbl_8054DDF0 + 0x20000, 0x380C));
    U32(lbl_8054DDF0 + 0x20000, 0x380C) = U32(lbl_8054DDF0 + 0x20000, 0x3810);
    long value = fn_8007E2C0();
    long chan = fn_8007E2C0();
    lbl_804AEF48[chan].sarr.limit = value;
    return pc + 4;
}

// ---- 0x800CD10C: static initializer of the unit (__sinit_\SCR_com_cpp in the map), written by hand under the
// packet's symbol: constructs the two 0x80-entry SCR_tt_ComLinkChannel_ tables (A at +0x98 = lbl_804AEF48, B at
// +0x1CA8 = lbl_804B0B58, 0x38 bytes each) and registers their array destructors (__arraydtor$53541 / $53551,
// 0x800CD22C / 0x800CD248, which call __destroy_arr) with the destructor-chain nodes at +0x8C / +0x1C98.
extern char lbl_804AEEB0[];
extern "C" void __ct__22SCR_tt_ComLinkChannel_Fv(void*);
extern "C" void __dt__22SCR_tt_ComLinkChannel_Fv(void*, short);
extern "C" void __construct_array(void* block, void* ctor, void* dtor, unsigned long size, unsigned long count);
extern "C" void __register_global_object(void* obj, void* dtor, void* chain);
extern "C" void fn_800CD22C(void*);                 // __arraydtor$53541 (table A)
extern "C" void fn_800CD248(void*);                 // __arraydtor$53551 (table B)

// EQUIVALENT: byte-identical; only relocation names differ (the target object still calls the ctor/dtor/array
// helper fn_800CD198 / fn_800CD1CC / fn_802A5EF4, now named __ct__/__dt__22SCR_tt_ComLinkChannel_ and __construct_array).
extern "C" void fn_800CD10C() {
    char* b = lbl_804AEEB0;
    __construct_array(b + 0x98, (void*)__ct__22SCR_tt_ComLinkChannel_Fv, (void*)__dt__22SCR_tt_ComLinkChannel_Fv,
                      0x38, 0x80);
    __register_global_object(0, (void*)fn_800CD22C, b + 0x8C);
    __construct_array(b + 0x1CA8, (void*)__ct__22SCR_tt_ComLinkChannel_Fv, (void*)__dt__22SCR_tt_ComLinkChannel_Fv,
                      0x38, 0x80);
    __register_global_object(0, (void*)fn_800CD248, b + 0x1C98);
}
