// LOO module (script message objects, MSSG): main.dol 0x800BBD94-0x800BD2B0 (packet D0539).
// RegisterScript (fn_800BBD94) registers 49 natives in lbl_804B2904 with key = kind + (N << 16) and a 12-byte
// {fn, key, flags} record. The natives: a message TYPE push (BC79C), list clear/pop/push, SCR record copies
// (MSSG_Push_C, SCR_GetCurrentObj2, SCR_Push) and vector getters (record base + idx*stride + field offset).
#include "LyN/lyn.h"

struct MSSG { char p0[0x20]; char* base; unsigned long stride; char p28[4]; unsigned long count; };   // record array
struct LOO_Msg { char p0[0x0A]; unsigned short kind; char p0c[0x20 - 0x0C]; char* base; unsigned long stride; char p28[4]; unsigned long count; };
struct MSSG_tt_Struct_ { char p0[8]; void* owner; char p10[0x9c - 0x0c]; };       // 0x9C record
struct SCR_Rec { void (*fn)(); unsigned long key; unsigned long flags; };
struct LOO_Universe { char pad[0x0c]; void* x0c; };

extern LOO_Universe* lbl_8054DD84;                 // universe
extern void* lbl_8054DDF0;                         // engine state pointer; slot pairs at +0x20000
extern void* lbl_8054DE18;                         // pointer stack data base
extern void* lbl_8054DE1C;                         // pointer stack array
extern unsigned long lbl_8054DE20;                 // pointer stack byte counter
extern unsigned long lbl_8054DE24;                 // pointer stack count
extern char lbl_804B2904[0x28];                    // script native table

extern "C" void* fn_80076DE4(void* u, void* pool, unsigned short type, unsigned long index);   // resolves a handle
extern "C" long fn_8007E2C0();                     // pop long
extern "C" void fn_8007E434(long v);               // push long
extern "C" void fn_8007F080(MTH_tt_Vector3* v);    // push vector
extern "C" void fn_80025170(void* p);              // list release
extern "C" void fn_80025230(void* list, void* item);
extern "C" void fn_800254C0(void* list);           // remove last element
extern "C" void fn_80025548(void* list, unsigned long idx);
extern "C" void fn_80025B18(void* table, unsigned long key, void* rec);   // register native
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void* memset(void* p, int c, unsigned long n);
void SCR_eval_KEYWORD_field(unsigned long* p);
extern "C" char* fn_800BC79C(char* pc);
extern "C" char* fn_800BC7CC(char* pc);
extern "C" char* fn_800BC89C(char* pc);
extern "C" char* fn_800BC9F8(char* pc);
extern "C" char* fn_800BCB64(char* pc);
extern "C" char* fn_800BCCB0(char* pc);
extern "C" char* fn_800BCDAC(char* pc);
extern "C" char* fn_800BCEB4(char* pc);
extern "C" char* fn_800BCFBC(char* pc);
extern "C" char* fn_800BD0C4(char* pc);
extern "C" char* fn_800BD1CC(char* pc);
extern "C" char* fn_800BD2C8(char* pc);
extern "C" char* fn_800BD3BC(char* pc);
extern "C" char* fn_800BD4B0(char* pc);
extern "C" char* fn_800BD5A4(char* pc);
extern "C" char* fn_800BD698(char* pc);
extern "C" char* fn_800BD78C(char* pc);
extern "C" char* fn_800BD880(char* pc);
extern "C" char* fn_800BD974(char* pc);
extern "C" char* fn_800BDA68(char* pc);
extern "C" char* fn_800BDB5C(char* pc);
extern "C" char* fn_800BDC38(char* pc);
extern "C" char* fn_800BDD30(char* pc);
extern "C" char* fn_800BDE24(char* pc);
extern "C" char* fn_800BDF18(char* pc);
extern "C" char* fn_800BE00C(char* pc);
extern "C" char* fn_800BE100(char* pc);
extern "C" char* fn_800BE1F4(char* pc);
extern "C" char* fn_800BE2E8(char* pc);
extern "C" char* fn_800BE3DC(char* pc);
extern "C" char* fn_800BE4D0(char* pc);
extern "C" char* fn_800BE5C4(char* pc);
extern "C" char* fn_800BE6B8(char* pc);
extern "C" char* fn_800BE7AC(char* pc);
extern "C" char* fn_800BE8C4(char* pc);
extern "C" char* fn_800BE9E8(char* pc);
extern "C" char* fn_800BEACC(char* pc);
extern "C" char* fn_800BEC00(char* pc);
extern "C" char* fn_800BECDC(char* pc);
extern "C" char* fn_800BED9C(char* pc);
extern "C" char* fn_800BEE00(char* pc);
extern "C" char* fn_800BEECC(char* pc);
extern "C" char* fn_800BEFA0(char* pc);
extern "C" char* fn_800BF07C(char* pc);

// Takes the current slot of the pair (resolving a handle first) into dst and advances the pair.
#define LOO_TAKE_POP(dst) {     char* ep_ = (char*)lbl_8054DDF0 + 0x20000;     unsigned long v_ = *(unsigned long*)(ep_ + 0x380c);     if (v_ & 1) {         if (v_ & 0x10000) {             *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, (char*)lbl_8054DD84->x0c + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));         } else {             *(void**)((char*)lbl_8054DDF0 + 0x2380c) = fn_80076DE4(lbl_8054DD84, *(char**)(ep_ + 0x3804) + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));         }     }     dst = *(void**)((char*)lbl_8054DDF0 + 0x2380c);     *(unsigned long*)((char*)lbl_8054DDF0 + 0x2380c) = *(unsigned long*)((char*)lbl_8054DDF0 + 0x23810); }

// SCR_GetCurrentObj2 pops the current object of the script context (+0x3804 head, +0x3808 next).
void* SCR_GetCurrentObj2() {
    char* s = (char*)lbl_8054DDF0 + 0x20000;
    void* r = *(void**)(s + 0x3804);
    *(void**)(s + 0x3804) = *(void**)(s + 0x3808);
    return r;
}

extern "C" void fn_800BBD94(void* self);

void MSSG_Push_C(MSSG* self, MSSG_tt_Struct_* rec, long flag);

// RegisterScript: 49 native records.
extern "C" void fn_800BBD94(void* self) {
    SCR_Rec r00;
    SCR_Rec r01;
    SCR_Rec r02;
    SCR_Rec r03;
    SCR_Rec r04;
    SCR_Rec r05;
    SCR_Rec r06;
    SCR_Rec r07;
    SCR_Rec r08;
    SCR_Rec r09;
    SCR_Rec r10;
    SCR_Rec r11;
    SCR_Rec r12;
    SCR_Rec r13;
    SCR_Rec r14;
    SCR_Rec r15;
    SCR_Rec r16;
    SCR_Rec r17;
    SCR_Rec r18;
    SCR_Rec r19;
    SCR_Rec r20;
    SCR_Rec r21;
    SCR_Rec r22;
    SCR_Rec r23;
    SCR_Rec r24;
    SCR_Rec r25;
    SCR_Rec r26;
    SCR_Rec r27;
    SCR_Rec r28;
    SCR_Rec r29;
    SCR_Rec r30;
    SCR_Rec r31;
    SCR_Rec r32;
    SCR_Rec r33;
    SCR_Rec r34;
    SCR_Rec r35;
    SCR_Rec r36;
    SCR_Rec r37;
    SCR_Rec r38;
    SCR_Rec r39;
    SCR_Rec r40;
    SCR_Rec r41;
    SCR_Rec r42;
    SCR_Rec r43;
    SCR_Rec r44;
    SCR_Rec r45;
    SCR_Rec r46;
    SCR_Rec r47;
    SCR_Rec r48;
    memset(&r00, 0, 0xC);
    r00.fn = (void (*)())&fn_800BC79C;
    r00.key = ((LOO_Msg*)self)->kind + 0x10000;
    r00.flags = 0x10;
    fn_80025B18(lbl_804B2904, r00.key, &r00);
    memset(&r01, 0, 0xC);
    r01.fn = (void (*)())&fn_800BC7CC;
    r01.key = ((LOO_Msg*)self)->kind + 0x640000;
    fn_80025B18(lbl_804B2904, r01.key, &r01);
    memset(&r02, 0, 0xC);
    r02.fn = (void (*)())&fn_800BC89C;
    r02.key = ((LOO_Msg*)self)->kind + 0x650000;
    fn_80025B18(lbl_804B2904, r02.key, &r02);
    memset(&r03, 0, 0xC);
    r03.fn = (void (*)())&fn_800BC9F8;
    r03.key = ((LOO_Msg*)self)->kind + 0x660000;
    fn_80025B18(lbl_804B2904, r03.key, &r03);
    memset(&r04, 0, 0xC);
    r04.fn = (void (*)())&fn_800BCB64;
    r04.key = ((LOO_Msg*)self)->kind + 0x670000;
    fn_80025B18(lbl_804B2904, r04.key, &r04);
    memset(&r05, 0, 0xC);
    r05.fn = (void (*)())&fn_800BE8C4;
    r05.key = ((LOO_Msg*)self)->kind + 0x680000;
    fn_80025B18(lbl_804B2904, r05.key, &r05);
    memset(&r06, 0, 0xC);
    r06.fn = (void (*)())&fn_800BEC00;
    r06.key = ((LOO_Msg*)self)->kind + 0x690000;
    fn_80025B18(lbl_804B2904, r06.key, &r06);
    memset(&r07, 0, 0xC);
    r07.fn = (void (*)())&fn_800BECDC;
    r07.key = ((LOO_Msg*)self)->kind + 0x6A0000;
    fn_80025B18(lbl_804B2904, r07.key, &r07);
    memset(&r08, 0, 0xC);
    r08.fn = (void (*)())&fn_800BCCB0;
    r08.key = ((LOO_Msg*)self)->kind + 0x6B0000;
    fn_80025B18(lbl_804B2904, r08.key, &r08);
    memset(&r09, 0, 0xC);
    r09.fn = (void (*)())&fn_800BEACC;
    r09.key = ((LOO_Msg*)self)->kind + 0x6C0000;
    fn_80025B18(lbl_804B2904, r09.key, &r09);
    memset(&r10, 0, 0xC);
    r10.fn = (void (*)())&fn_800BE9E8;
    r10.key = ((LOO_Msg*)self)->kind + 0x6D0000;
    fn_80025B18(lbl_804B2904, r10.key, &r10);
    memset(&r11, 0, 0xC);
    r11.fn = (void (*)())&fn_800BED9C;
    r11.key = ((LOO_Msg*)self)->kind + 0x6E0000;
    fn_80025B18(lbl_804B2904, r11.key, &r11);
    memset(&r12, 0, 0xC);
    r12.fn = (void (*)())&fn_800BEE00;
    r12.key = ((LOO_Msg*)self)->kind + 0x6F0000;
    fn_80025B18(lbl_804B2904, r12.key, &r12);
    memset(&r13, 0, 0xC);
    r13.fn = (void (*)())&fn_800BEECC;
    r13.key = ((LOO_Msg*)self)->kind + 0x700000;
    fn_80025B18(lbl_804B2904, r13.key, &r13);
    memset(&r14, 0, 0xC);
    r14.fn = (void (*)())&fn_800BF07C;
    r14.key = ((LOO_Msg*)self)->kind + 0x710000;
    fn_80025B18(lbl_804B2904, r14.key, &r14);
    memset(&r15, 0, 0xC);
    r15.fn = (void (*)())&fn_800BEFA0;
    r15.key = ((LOO_Msg*)self)->kind + 0x720000;
    fn_80025B18(lbl_804B2904, r15.key, &r15);
    memset(&r16, 0, 0xC);
    r16.fn = (void (*)())&fn_800BCDAC;
    r16.key = ((LOO_Msg*)self)->kind + 0x780000;
    fn_80025B18(lbl_804B2904, r16.key, &r16);
    memset(&r17, 0, 0xC);
    r17.fn = (void (*)())&fn_800BCEB4;
    r17.key = ((LOO_Msg*)self)->kind + 0x790000;
    fn_80025B18(lbl_804B2904, r17.key, &r17);
    memset(&r18, 0, 0xC);
    r18.fn = (void (*)())&fn_800BCFBC;
    r18.key = ((LOO_Msg*)self)->kind + 0x7A0000;
    fn_80025B18(lbl_804B2904, r18.key, &r18);
    memset(&r19, 0, 0xC);
    r19.fn = (void (*)())&fn_800BD0C4;
    r19.key = ((LOO_Msg*)self)->kind + 0x7B0000;
    fn_80025B18(lbl_804B2904, r19.key, &r19);
    memset(&r20, 0, 0xC);
    r20.fn = (void (*)())&fn_800BD1CC;
    r20.key = ((LOO_Msg*)self)->kind + 0x7C0000;
    fn_80025B18(lbl_804B2904, r20.key, &r20);
    memset(&r21, 0, 0xC);
    r21.fn = (void (*)())&fn_800BD2C8;
    r21.key = ((LOO_Msg*)self)->kind + 0x7D0000;
    fn_80025B18(lbl_804B2904, r21.key, &r21);
    memset(&r22, 0, 0xC);
    r22.fn = (void (*)())&fn_800BD3BC;
    r22.key = ((LOO_Msg*)self)->kind + 0x7E0000;
    fn_80025B18(lbl_804B2904, r22.key, &r22);
    memset(&r23, 0, 0xC);
    r23.fn = (void (*)())&fn_800BD4B0;
    r23.key = ((LOO_Msg*)self)->kind + 0x7F0000;
    fn_80025B18(lbl_804B2904, r23.key, &r23);
    memset(&r24, 0, 0xC);
    r24.fn = (void (*)())&fn_800BD5A4;
    r24.key = ((LOO_Msg*)self)->kind + 0x800000;
    fn_80025B18(lbl_804B2904, r24.key, &r24);
    memset(&r25, 0, 0xC);
    r25.fn = (void (*)())&fn_800BD698;
    r25.key = ((LOO_Msg*)self)->kind + 0x810000;
    fn_80025B18(lbl_804B2904, r25.key, &r25);
    memset(&r26, 0, 0xC);
    r26.fn = (void (*)())&fn_800BD78C;
    r26.key = ((LOO_Msg*)self)->kind + 0x820000;
    fn_80025B18(lbl_804B2904, r26.key, &r26);
    memset(&r27, 0, 0xC);
    r27.fn = (void (*)())&fn_800BD880;
    r27.key = ((LOO_Msg*)self)->kind + 0x830000;
    fn_80025B18(lbl_804B2904, r27.key, &r27);
    memset(&r28, 0, 0xC);
    r28.fn = (void (*)())&fn_800BD974;
    r28.key = ((LOO_Msg*)self)->kind + 0x840000;
    fn_80025B18(lbl_804B2904, r28.key, &r28);
    memset(&r29, 0, 0xC);
    r29.fn = (void (*)())&fn_800BDA68;
    r29.key = ((LOO_Msg*)self)->kind + 0x850000;
    fn_80025B18(lbl_804B2904, r29.key, &r29);
    memset(&r30, 0, 0xC);
    r30.fn = (void (*)())&fn_800BDB5C;
    r30.key = ((LOO_Msg*)self)->kind + 0x860000;
    fn_80025B18(lbl_804B2904, r30.key, &r30);
    memset(&r31, 0, 0xC);
    r31.fn = (void (*)())&fn_800BDE24;
    r31.key = ((LOO_Msg*)self)->kind + 0x870000;
    fn_80025B18(lbl_804B2904, r31.key, &r31);
    memset(&r32, 0, 0xC);
    r32.fn = (void (*)())&fn_800BDF18;
    r32.key = ((LOO_Msg*)self)->kind + 0x880000;
    fn_80025B18(lbl_804B2904, r32.key, &r32);
    memset(&r33, 0, 0xC);
    r33.fn = (void (*)())&fn_800BE00C;
    r33.key = ((LOO_Msg*)self)->kind + 0x890000;
    fn_80025B18(lbl_804B2904, r33.key, &r33);
    memset(&r34, 0, 0xC);
    r34.fn = (void (*)())&fn_800BE100;
    r34.key = ((LOO_Msg*)self)->kind + 0x8A0000;
    fn_80025B18(lbl_804B2904, r34.key, &r34);
    memset(&r35, 0, 0xC);
    r35.fn = (void (*)())&fn_800BE1F4;
    r35.key = ((LOO_Msg*)self)->kind + 0x8B0000;
    fn_80025B18(lbl_804B2904, r35.key, &r35);
    memset(&r36, 0, 0xC);
    r36.fn = (void (*)())&fn_800BE3DC;
    r36.key = ((LOO_Msg*)self)->kind + 0x8C0000;
    fn_80025B18(lbl_804B2904, r36.key, &r36);
    memset(&r37, 0, 0xC);
    r37.fn = (void (*)())&fn_800BE4D0;
    r37.key = ((LOO_Msg*)self)->kind + 0x8D0000;
    fn_80025B18(lbl_804B2904, r37.key, &r37);
    memset(&r38, 0, 0xC);
    r38.fn = (void (*)())&fn_800BE5C4;
    r38.key = ((LOO_Msg*)self)->kind + 0x8E0000;
    fn_80025B18(lbl_804B2904, r38.key, &r38);
    memset(&r39, 0, 0xC);
    r39.fn = (void (*)())&fn_800BE6B8;
    r39.key = ((LOO_Msg*)self)->kind + 0x8F0000;
    fn_80025B18(lbl_804B2904, r39.key, &r39);
    memset(&r40, 0, 0xC);
    r40.fn = (void (*)())&fn_800BE7AC;
    r40.key = ((LOO_Msg*)self)->kind + 0x900000;
    fn_80025B18(lbl_804B2904, r40.key, &r40);
    memset(&r41, 0, 0xC);
    r41.fn = (void (*)())&fn_800BE2E8;
    r41.key = ((LOO_Msg*)self)->kind + 0x910000;
    fn_80025B18(lbl_804B2904, r41.key, &r41);
    memset(&r42, 0, 0xC);
    r42.fn = (void (*)())&fn_800BDC38;
    r42.key = ((LOO_Msg*)self)->kind + 0x920000;
    fn_80025B18(lbl_804B2904, r42.key, &r42);
    memset(&r43, 0, 0xC);
    r43.fn = (void (*)())&fn_800BDD30;
    r43.key = ((LOO_Msg*)self)->kind + 0x930000;
    fn_80025B18(lbl_804B2904, r43.key, &r43);
    memset(&r44, 0, 0xC);
    r44.fn = (void (*)())&SCR_eval_KEYWORD_field;
    r44.key = ((LOO_Msg*)self)->kind + 0xC80000;
    fn_80025B18(lbl_804B2904, r44.key, &r44);
    memset(&r45, 0, 0xC);
    r45.fn = (void (*)())&SCR_eval_KEYWORD_field;
    r45.key = ((LOO_Msg*)self)->kind + 0xC90000;
    fn_80025B18(lbl_804B2904, r45.key, &r45);
    memset(&r46, 0, 0xC);
    r46.fn = (void (*)())&SCR_eval_KEYWORD_field;
    r46.key = ((LOO_Msg*)self)->kind + 0xCA0000;
    fn_80025B18(lbl_804B2904, r46.key, &r46);
    memset(&r47, 0, 0xC);
    r47.fn = (void (*)())&SCR_eval_KEYWORD_field;
    r47.key = ((LOO_Msg*)self)->kind + 0xCB0000;
    fn_80025B18(lbl_804B2904, r47.key, &r47);
    memset(&r48, 0, 0xC);
    r48.fn = (void (*)())&SCR_eval_KEYWORD_field;
    r48.key = ((LOO_Msg*)self)->kind + 0xCC0000;
    fn_80025B18(lbl_804B2904, r48.key, &r48);
}

void MSSG_Push_C(MSSG* self, MSSG_tt_Struct_* rec, long flag) {
    if (rec->owner == 0) {
        rec->owner = SCR_GetCurrentObj2();
    }
    if (flag & 1) {
        fn_80025230((char*)self + 0x34, rec);
    } else {
        fn_80025230((char*)self + 0x20, rec);
    }
}

// NONMATCHING: 80% counter-update scheduling (logic verified)
// Message TYPE push: pointer to the record at pc+4, reserves 0x9C bytes of the pointer stack, next op at pc+0xA0.
extern "C" char* fn_800BC79C(char* pc) {
    unsigned long n = lbl_8054DE24;
    unsigned long d = lbl_8054DE20;
    char* p = pc + 4;
    char* r = pc + 0xa0;
    lbl_8054DE20 = d + 0x9c;
    ((char**)lbl_8054DE1C)[n] = p;
    lbl_8054DE24 = n + 1;
    return r;
}

// Pushes the count of the current object's list.
extern "C" char* fn_800BC7CC(char* pc) {
    void* h;
    LOO_TAKE_POP(h);
    fn_8007E434(((MSSG*)h)->count);
    return pc + 4;
}

// Clears both lists of the current object.
extern "C" char* fn_800BC89C(char* pc) {
    void* h;
    LOO_TAKE_POP(h);
    fn_80025170((char*)h + 0x20);
    fn_80025170((char*)h + 0x34);
    return pc + 4;
}

// Pops a 0x9C record pointer and a flag; pushes it to MSSG_Push_C on the current object.
extern "C" char* fn_800BC9F8(char* pc) {
    void* h;
    LOO_TAKE_POP(h);
    long flag = fn_8007E2C0();
    lbl_8054DE20 = lbl_8054DE20 - 0x9c;
    lbl_8054DE24 = lbl_8054DE24 - 1;
    void* rec = ((void**)lbl_8054DE1C)[lbl_8054DE24];
    MSSG_Push_C((MSSG*)h, (MSSG_tt_Struct_*)rec, flag);
    return pc + 4;
}

// Copies the last 0x9C record of the list into dst and removes it; zero-fills dst when the list is empty.
extern "C" void fn_800BCAF4(MSSG* obj, void* dst) {
    if (obj->count != 0) {
        unsigned long idx = obj->count - 1;
        memcpy(dst, obj->base + idx * obj->stride, 0x9c);
        fn_800254C0((char*)obj + 0x20);
    } else {
        memset(dst, 0, 0x9c);
    }
}

void SCR_Push(const void* src, unsigned long n);

// Pops the last record of the current object's list and pushes its 0x9C bytes onto the script stack.
extern "C" char* fn_800BCB64(char* pc) {
    char tmp[0x9c];
    void* h;
    LOO_TAKE_POP(h);
    fn_800BCAF4((MSSG*)h, tmp);
    SCR_Push(tmp, 0x9c);
    return pc + 4;
}

// Copies n bytes to the pointer-stack data area, pushes their address, advances the counters.
void SCR_Push(const void* src, unsigned long n) {
    memcpy((char*)lbl_8054DE18 + lbl_8054DE20, src, n);
    unsigned long c = lbl_8054DE24;
    ((char**)lbl_8054DE1C)[c] = (char*)lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE24 = c + 1;
    lbl_8054DE20 = lbl_8054DE20 + n;
}

// Pushes a 0x9C record pointer and a fixed amount: fn_800BCCB0 removes an element by index.
extern "C" char* fn_800BCCB0(char* pc) {
    void* h;
    LOO_TAKE_POP(h);
    long v = fn_8007E2C0();
    fn_80025548((char*)h + 0x20, v);
    return pc + 4;
}

// Vector getters: record base + idx*stride + field offset copied to out.
extern "C" void fn_800BCD88(MSSG* self, long idx, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(self->base + idx * self->stride + 0x60));
}

extern "C" char* fn_800BCDAC(char* pc) {
    void* h;
    LOO_TAKE_POP(h);
    long idx = fn_8007E2C0();
    MTH_tt_Vector3 v;
    fn_800BCD88((MSSG*)h, idx, &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_800BCE90(MSSG* self, long idx, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(self->base + idx * self->stride + 0x6c));
}

extern "C" char* fn_800BCEB4(char* pc) {
    void* h;
    LOO_TAKE_POP(h);
    long idx = fn_8007E2C0();
    MTH_tt_Vector3 v;
    fn_800BCE90((MSSG*)h, idx, &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_800BCF98(MSSG* self, long idx, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(self->base + idx * self->stride + 0x78));
}

extern "C" char* fn_800BCFBC(char* pc) {
    void* h;
    LOO_TAKE_POP(h);
    long idx = fn_8007E2C0();
    MTH_tt_Vector3 v;
    fn_800BCF98((MSSG*)h, idx, &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_800BD0A0(MSSG* self, long idx, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(self->base + idx * self->stride + 0x84));
}

extern "C" char* fn_800BD0C4(char* pc) {
    void* h;
    LOO_TAKE_POP(h);
    long idx = fn_8007E2C0();
    MTH_tt_Vector3 v;
    fn_800BD0A0((MSSG*)h, idx, &v);
    fn_8007F080(&v);
    return pc + 4;
}

extern "C" void fn_800BD1A8(MSSG* self, long idx, MTH_tt_Vector3* out) {
    MTH_M_VecCopy(out, (MTH_tt_Vector3*)(self->base + idx * self->stride + 0x90));
}

extern "C" char* fn_800BD1CC(char* pc) {
    void* h;
    LOO_TAKE_POP(h);
    long idx = fn_8007E2C0();
    MTH_tt_Vector3 v;
    fn_800BD1A8((MSSG*)h, idx, &v);
    fn_8007F080(&v);
    return pc + 4;
}
