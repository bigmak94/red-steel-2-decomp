// Magma core, packet D0564 (0x80390C40-0x803918D0). Flags mode: core (-O4,s + peephole + scheduling).
#include "mgm_mode_core.h"

#define AT(T, p, off) (*(T*)((char*)(p) + (off)))

// Record vectors inside the object: self+0x78 (list A), self+0x8C (list B), self+0xA0 (list C).
// Layout {data, stride, aux, count}; a record starts with a pointer to its element.
struct Vec { char* data; long stride; void* aux; long count; };
// The 8-byte-stride vector of self+0x1c8 + 4k (pointer at +0, count at +4).
struct Vec8 { char* data; long count; };

// Virtual-call shapes (slot = (offset - 8) / 4).
struct Obj0 { virtual void v0(long b); };                                             // slot 0x08 (this = record)
struct Ifc { virtual void v0(); virtual void v1(); virtual void* v2(void* a, void* b, unsigned long* c);
             virtual void v3(); virtual void v4(); virtual void v5(void* slot); };      // slots 0x10, 0x1c
struct Elt { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
             virtual void v5(); virtual void v6(); virtual void v7(); virtual unsigned long v8(); };   // slot 0x28
struct Disp { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
              virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
              virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
              virtual void v15(); virtual void v16(); virtual void v17();
              virtual char* v18(unsigned long id, long all); };                        // slot 0x50

struct Item { void* vptr; char name[12]; };             // local item: vptr + MgmString at +4

extern "C" {
void fn_8003C164(void* dst, const void* src, unsigned long n);
void fn_8003C590(char* buf, const char* fmt, ...);
void fn_800068C0(char* msg);
void fn_8006D598(char* msg);
void fn_8038F8CC(void* name, long del);                 // MgmString::~MgmString
void fn_80025548(Vec* v, long index);                   // vector erase(index)
void fn_80025230(Vec* v, void* aux, void* item);        // vector insert
void fn_802A5A10(void* p);                              // free
void fn_80390F70(char* self, unsigned long obj);
void fn_803944D8(char* self, Vec8* v);
void* fn_80076B78(long size);                           // heap alloc
void* fn_80392B98(void* p, long del);
void* fn_80390C04(void* p);
char* fn_80391178(char* self, unsigned long id);
char* fn_803913E0(char* self, unsigned long id);
char* fn_80391780(char* self, unsigned long id);
char* fn_80390F08(char* self, long del);
void fn_800403C4(char* heap, void* p);
unsigned long LOA_h_SwapRef__FUl(unsigned long id);
}
extern "C" int STD_strcmpi__FPCcPCc(const char* a, const char* b);
extern "C" int STD_strncmpi__FPCcPCci(const char* a, const char* b, unsigned long n);
extern "C" unsigned long strlen(const char* s);
extern void (*lbl_8054DA1C)(void*);                    // operator delete hook of Magma
extern Ifc* lbl_8054EB10;
extern char lbl_8049E410[];                             // vtable of the local item class
extern char lbl_804471B0[];                             // format strings (+0x50, +0xd0, +0x160, +0x1c8, +0x238, +0x2b8)
extern char lbl_804474C8[];
extern char lbl_80447518[];
extern char lbl_8044756C[];
extern char lbl_804A807C[];

// 0x80390C40: for each record of list A whose id is `id` and whose flag is 0, copy 0x40 bytes of `src` into it
extern "C" void fn_80390C40(char* self, unsigned long id, void* src) {
    long n = AT(long, self, 0x84);
    for (long i = 0; i < n; i++) {
        char* e = *(char**)(AT(char*, self, 0x78) + i * AT(long, self, 0x7c));
        if (AT(unsigned long, e, 0x48) == id && AT(signed char, e, 4) == 0)
            fn_8003C164(e + 4, src, 0x40);
    }
}

// 0x80390CC0: find the list-A record `id`; if it is set up and not yet linked, build it through the global
// factory lbl_8054EB10; returns 1 on success, 0 on failure (error text formatted and reported)
// NONMATCHING: 94% the flag block and the register order of the message pointer differ (8 bytes short)
extern "C" long fn_80390CC0(char* self, unsigned long id) {
    Item tmp;
    unsigned long out;
    char msg[0x100];
    char* fb = lbl_804471B0;
    tmp.vptr = lbl_8049E410;
    for (int i = 0; i < 3; i++) ((unsigned long*)tmp.name)[i] = 0;
    char* e = (char*)fn_80391178(self, id);
    AT(char*, self, 0x30) = e;
    long flag = 1;
    if (!e) {
        flag = 0;
    } else {
        char* p = AT(char*, e, 0x58);
        if (!p) flag = 0;
        else if (!AT(long, p, 4)) flag = 0;
    }
    if (!flag) {
        fn_8003C590(msg, fb + 0x50, id);
        fn_800068C0(msg);
        AT(long, self, 0x30) = 0;
        fn_80390F08((char*)&tmp, -1);
        return 0;
    }
    if (AT(long, e, 0) != 0) {
        fn_8003C590(msg, fb + 0xd0, id);
        fn_8006D598(msg);
        AT(long, self, 0x30) = 0;
        fn_80390F08((char*)&tmp, -1);
        return 1;
    }
    char* src = e + 4;
    long savedA = AT(long, self, 0x70);
    AT(long, self, 0x148) = 1;
    AT(long, self, 0x70) = 1;
    void* obj = lbl_8054EB10->v2(&tmp, src, &out);
    AT(long, self, 0x70) = savedA;
    if (out == 0) {
        AT(void*, AT(char*, self, 0x30), 0x54) = obj;
        AT(long, AT(char*, self, 0x30), 0) = 1;
        AT(long, self, 0x30) = 0;
        AT(long, self, 0x148) = 0;
        fn_80390F08((char*)&tmp, -1);
        return 1;
    }
    AT(long, self, 0x30) = 0;
    AT(long, self, 0x148) = 0;
    switch (out) {
    case 5: fn_8003C590(msg, fb + 0x160, src); break;
    case 6: fn_8003C590(msg, fb + 0x1c8, src); break;
    case 4: fn_8003C590(msg, fb + 0x238, src); break;
    default: fn_8003C590(msg, fb + 0x2b8, src); break;
    }
    fn_800068C0(msg);
    fn_80390F08((char*)&tmp, -1);
    return 0;
}

// 0x80390F08: deleting destructor of the item (member name at +4)
extern "C" char* fn_80390F08(char* self, long del) {
    if (self) {
        if (self + 4) fn_8038F8CC(self + 4, 0);
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

// 0x80390F70: for the five id slots of self (+0x1dc), find the object in its vector (+0x1c8) whose
// virtual id matches and let fn_803944D8 handle it (scan from the last element)
// NONMATCHING: 98% the loop counter and offset are swapped between r28/r31 (same instructions)
extern "C" void fn_80390F70(char* self, unsigned long obj) {
    long off = 0;
    for (long k = 0; k < 5; k++, off += 4) {
        char* q = self + off;
        unsigned long v = AT(unsigned long, q, 0x1dc);
        if (v != 0xFFFFFFFF) {
            for (long j = AT(Vec8*, q, 0x1c8)->count - 1; j >= 0; j--) {
                Elt* el = *(Elt**)(AT(Vec8*, q, 0x1c8)->data + j * 8);
                if (obj == el->v8()) {
                    fn_803944D8(self, AT(Vec8*, q, 0x1c8));
                    break;
                }
            }
        }
    }
}

// 0x80391020: field +4
extern "C" unsigned long fn_80391020(char* self) { return AT(unsigned long, self, 4); }

// 0x80391028: release one reference of the list-A record `id`; the last reference unlinks it
// NONMATCHING: 97% the list pointer and the vtable pointer reuse other registers (r5/r6)
extern "C" void fn_80391028(char* self, unsigned long id) {
    char buf[0x400];
    long n = AT(long, self, 0x84);
    char* e;
    for (long i = 0; i < n; i++) {
        e = *(char**)(AT(char*, self, 0x78) + i * AT(long, self, 0x7c));
        if (AT(unsigned long, e, 0x48) == id) {
            long rc = AT(long, e, 0x50) - 1;
            AT(long, e, 0x50) = rc;
            if (rc <= 0) {
                fn_80390F70(self, AT(unsigned long, e, 0x54));
                unsigned long saved = AT(unsigned long, self, 0x148);
                AT(unsigned long, self, 0x148) = 1;
                if (AT(unsigned long, e, 0x54) != 0) lbl_8054EB10->v5(e + 0x54);
                if (e) ((void (*)(char*, long))AT(void*, AT(void*, e, 0x5c), 8))(e, 1);
                fn_80025548((Vec*)(self + 0x78), i);
                AT(unsigned long, self, 0x148) = saved;
            }
            return;
        }
    }
    fn_8003C590(buf, lbl_804474C8);
    fn_800068C0(buf);
}

// 0x8039112C: deleting helper of a heap block (free when del > 0)
extern "C" char* fn_8039112C(char* self, long del) {
    if (self && del > 0) fn_800403C4(lbl_804A807C, self);
    return self;
}

// 0x80391178: list-A record with id `id` (0 when not found or id == 0)
extern "C" char* fn_80391178(char* self, unsigned long id) {
    if (id == 0) return 0;
    Vec* v = (Vec*)(self + 0x78);
    for (long i = 0; i < v->count; i++) {
        char* e = *(char**)(v->data + i * v->stride);
        if (AT(unsigned long, e, 0x48) == id) return e;
    }
    return 0;
}

// 0x803911D0: take a reference on the list-B record of `id` (creating it when missing); returns its
// sub-object at +0x4c (flag) or +0x48
// NONMATCHING: 98% the item creation keeps the constructor result in another register
extern "C" char* fn_803911D0(char* self, unsigned long id, long flag) {
    char* out;
    AT(long, self, 0x148) = 1;
    out = (char*)fn_803913E0(self, id);
    if (out) {
        AT(long, out, 0x58) = AT(long, out, 0x58) + 1;
    } else {
        char* p = (char*)fn_80076B78(0x5c);
        char* w = p;
        if (p) w = (char*)fn_80392B98(p, -1);
        out = w;
        AT(unsigned long, out, 0x54) = id;
        AT(long, out, 0x48) = 0;
        AT(long, out, 0x4c) = 0;
        fn_80025230((Vec*)(self + 0x8c), &out, out);
    }
    AT(long, self, 0x148) = 0;
    if (flag) return out + 0x4c;
    return out + 0x48;
}

// 0x80391294: copy `src` into every list-B record with id `id` and flag 0
extern "C" void fn_80391294(char* self, unsigned long id, void* src) {
    long n = AT(long, self, 0x98);
    for (long i = 0; i < n; i++) {
        char* e = *(char**)(AT(char*, self, 0x8c) + i * AT(long, self, 0x90));
        if (AT(unsigned long, e, 0x54) == id && AT(signed char, e, 4) == 0)
            fn_8003C164(e + 4, src, 0x40);
    }
}

// 0x80391314: list-B record with id -> its +0x4c; otherwise tail call of the object's virtual slot 0x50
// NONMATCHING: 95% the tail call is emitted as call plus return (one blr too many)
extern "C" char* fn_80391314(char* self, unsigned long id) {
    Vec* v = (Vec*)(self + 0x8c);
    for (long i = 0; i < v->count; i++) {
        char* e = *(char**)(v->data + i * v->stride);
        if (AT(unsigned long, e, 0x54) == id) return e + 0x4c;
    }
    return ((Disp*)self)->v18(id, 1);
}

// 0x80391368: empty virtual base (blr)
extern "C" void fn_80391368() {}

// 0x8039136C: list-B record whose name (+4) equals `name` (case-insensitive)
extern "C" char* fn_8039136C(char* self, const char* name) {
    long n = AT(long, self, 0x98);
    for (long i = 0; i < n; i++) {
        char* e = *(char**)(AT(char*, self, 0x8c) + i * AT(long, self, 0x90));
        if (STD_strcmpi__FPCcPCc(e + 4, name) == 0) return e;
    }
    return 0;
}

// 0x803913E0: list-B record with id (0 when not found or id == 0)
extern "C" char* fn_803913E0(char* self, unsigned long id) {
    if (id == 0) return 0;
    Vec* v = (Vec*)(self + 0x8c);
    for (long i = 0; i < v->count; i++) {
        char* e = *(char**)(v->data + i * v->stride);
        if (AT(unsigned long, e, 0x54) == id) return e;
    }
    return 0;
}

// 0x80391438: drop one reference of the list-B record `id`; returns 1 when it was unlinked
// NONMATCHING: 96% the list pointer and the vtable load are scheduled in another order
extern "C" long fn_80391438(char* self, unsigned long id) {
    char buf[0x400];
    long n = AT(long, self, 0x98);
    for (long i = 0; i < n; i++) {
        char* e = *(char**)(AT(char*, self, 0x8c) + i * AT(long, self, 0x90));
        if (AT(unsigned long, e, 0x54) == id) {
            AT(long, self, 0x148) = 1;
            long rc = AT(long, e, 0x58) - 1;
            AT(long, e, 0x58) = rc;
            if (rc == 0) {
                if (e) ((Obj0*)e)->v0(1);
                fn_80025548((Vec*)(self + 0x8c), i);
                AT(long, self, 0x148) = 0;
                return 1;
            }
            AT(long, self, 0x148) = 0;
            return 0;
        }
    }
    fn_8003C590(buf, lbl_80447518);
    fn_800068C0(buf);
    return 0;
}

// 0x80391524: append a new list-C record for `id` (flag stored at +0x58); 0 if the id already exists
// NONMATCHING: 97% the register for the new record is reused differently; 2-arg fn_80025230 called through a pointer
extern "C" long fn_80391524(char* self, unsigned long id, long flag) {
    char* out;
    if (fn_80391780(self, id)) return 0;
    AT(long, self, 0x148) = 1;
    void* p = fn_80076B78(0x60);
    if (p) p = fn_80390C04(p);
    out = (char*)p;
    ((void (*)(Vec*, void*))fn_80025230)((Vec*)(self + 0xa0), &out);
    AT(unsigned long, out, 0x48) = id;
    AT(long, out, 0x58) = flag;
    AT(long, self, 0x148) = 0;
    return 1;
}

// 0x803915B4: copy `src` into every list-C record with id (swapped through LOA_h_SwapRef) and flag 0
extern "C" void fn_803915B4(char* self, unsigned long id, void* src) {
    long n = AT(long, self, 0xac);
    for (long i = 0; i < n; i++) {
        char* e = *(char**)(AT(char*, self, 0xa0) + i * AT(long, self, 0xa4));
        if (AT(unsigned long, e, 0x48) == LOA_h_SwapRef__FUl(id) && AT(signed char, e, 4) == 0)
            fn_8003C164(e + 4, src, 0x40);
    }
}

// 0x8039163C: drop list-C record `id`
// NONMATCHING: 96% the list pointer temporary takes another register
extern "C" void fn_8039163C(char* self, unsigned long id) {
    char buf[0x400];
    long n = AT(long, self, 0xac);
    for (long i = 0; i < n; i++) {
        char* e = *(char**)(AT(char*, self, 0xa0) + i * AT(long, self, 0xa4));
        if (AT(unsigned long, e, 0x48) == id) {
            AT(long, self, 0x148) = 1;
            if (e) ((void (*)(char*, long))AT(void*, AT(void*, e, 0x5c), 8))(e, 1);
            fn_80025548((Vec*)(self + 0xa0), i);
            AT(long, self, 0x148) = 0;
            return;
        }
    }
    fn_8003C590(buf, lbl_8044756C);
    fn_800068C0(buf);
}

// 0x80391700: list-C record whose name (+4) starts with `name`
extern "C" char* fn_80391700(char* self, const char* name) {
    long n = AT(long, self, 0xac);
    for (long i = 0; i < n; i++) {
        char* e = *(char**)(AT(char*, self, 0xa0) + i * AT(long, self, 0xa4));
        if (STD_strncmpi__FPCcPCci(e + 4, name, strlen(name)) == 0) return e;
    }
    return 0;
}

// 0x80391780: list-C record with id (0 when not found or id == 0)
extern "C" char* fn_80391780(char* self, unsigned long id) {
    if (id == 0) return 0;
    long n = AT(long, self, 0xac);
    for (long i = 0; i < n; i++) {
        char* e = *(char**)(AT(char*, self, 0xa0) + i * AT(long, self, 0xa4));
        if (AT(unsigned long, e, 0x48) == id) return e;
    }
    return 0;
}

// 0x803917D8 / 0x803917E0 / 0x803917E8: field addresses and the busy flag
extern "C" char* fn_803917D8(char* self) { return self + 0x1c; }
extern "C" char* fn_803917E0(char* self) { return self + 8; }
extern "C" unsigned long fn_803917E8(char* self) { return AT(unsigned long, self, 0x148); }

// 0x803917F0 / 0x80391860: free the buffer (p, n) through the delete hook, optional free of self
// NONMATCHING: 98% the single load of the field before zeroing is folded (subf r0,r0,r0 vs li)
extern "C" char* fn_803917F0(char* self, long del) {
    if (self) {
        if (AT(void*, self, 0)) {
            long t = *(volatile long*)(self + 4);
            AT(long, self, 4) = t - t;
            lbl_8054DA1C(AT(void*, self, 0));
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}
// NONMATCHING: 98% same as fn_803917F0 (folded zeroing store)
extern "C" char* fn_80391860(char* self, long del) {
    if (self) {
        if (AT(void*, self, 0)) {
            long t = *(volatile long*)(self + 4);
            AT(long, self, 4) = t - t;
            lbl_8054DA1C(AT(void*, self, 0));
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}
