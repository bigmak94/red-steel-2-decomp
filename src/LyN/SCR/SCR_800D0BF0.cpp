// Script API: SCR reference patching (fn_800D0BF0 walker, SCR::ChangeReference), 0x800D0BF0-0x800D0E00.
#include "LyN/lyn.h"

struct SCR;
struct SCR_Desc_;
struct SCR_DescElem_;
struct SCR_tt_Signal_;
struct ViD_tt_Stock_;

extern char lbl_804A807C[0x480];                    // engine heap
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_8002092C();
extern "C" void fn_80020BD4();
extern "C" long fn_80020788(void* h, unsigned long off, void* src, unsigned long size);
extern "C" long fn_800207D8(void* h, unsigned long off, unsigned long size);
extern "C" long fn_80020A2C(void* h, unsigned long off, void* src, unsigned long size);
extern "C" long fn_80020A7C(void* h, unsigned long off, unsigned long size);
extern "C" void* fn_800404E8(void* heap, void* p, unsigned long size);
extern "C" void* memset(void* p, int c, unsigned long n);

struct OBJ_Ref_ { char pad[0x60]; unsigned long id; };      // +0x60: object identity word

// descriptor element: 0x2C bytes
struct SCR_DescElem_ {
    unsigned long tag;              // +0x00: 0x190000 pointer list, 0x2F0000 sub-descriptor, 0x310000 ViD stock
                                    //        (0x640000 / 0x6A0000 are the size-only kinds of fn_800D0FF8)
    char pad4[4];
    unsigned long off;              // +0x08
    unsigned long size;             // +0x0C (bytes)
    unsigned long e10;              // +0x10
    char pad14[0x0C];
    unsigned short h20;             // +0x20 (bit 0x400 selects the id-matched elements of fn_800D0F20)
    unsigned char flags;            // +0x22
    unsigned char id;               // +0x23
    unsigned char b24;              // +0x24 (second id byte, matched by fn_800D1464)
    char pad25[3];
    SCR_Desc_* sub;                 // +0x28
};

// descriptor: count + elements at +0x24
struct SCR_Desc_ {
    unsigned long count;            // +0x00
    unsigned long f4;               // +0x04
    unsigned long f8;               // +0x08
    unsigned long fC;               // +0x0C
    unsigned long f10;              // +0x10 (stride of a sub-descriptor / count of a pointer list)
    char pad14[4];
    unsigned long f18;              // +0x18 (passed through as an unused argument)
    char pad1C[4];
    unsigned long f20;              // +0x20
    SCR_DescElem_* elems;           // +0x24
};

// SCR::ChangeReference list node: 0x34 bytes
struct SCR_RefElem_ { SCR_Desc_* p; };
struct SCR_RefNode_ {
    SCR_RefNode_* next;             // +0x00
    char pad4[0x1C];
    SCR_RefElem_** arr;             // +0x20
    unsigned long count;            // +0x24
    char pad28[8];
    SCR_Desc_* desc;                // +0x30
};

class ViD {
public:
    static void ChangeReferenceStock(ViD_tt_Stock_* s, OBJ* oldObj, OBJ* newObj);
};

struct SCR {
    char pad0[4];
    unsigned long ableWord;         // +0x04 (bit 0x10000 selects the 0x80 variant of u32_GetAbleFlags)
    char pad8[2];
    unsigned short h0A;             // +0x0A
    char pad0C[0x18];
    SCR_RefNode_* refs;             // +0x24
    char pad28[0xD0 - 0x28];
    char* base1;                    // +0xD0
    char* base2;                    // +0xD4
    char** arrD8;                   // +0xD8
    char** arrDC;                   // +0xDC
    char padE0[0x160 - 0xE0];
    void* handle160;                // +0x160 (engine handle passed to fn_8002xxxx)
    char pad164[0x190 - 0x164];
    SCR();
    ~SCR();
    void ChangeReference(OBJ* oldo, OBJ* newo);
    unsigned long u32_GetAbleFlags();
    static void ResolveSignal(SCR_tt_Signal_* s, unsigned long a, char* name);
};



// Size of the reference table entries for one id (fn_800D0F20 sums fn_800D0FF8 over the matching elements plus
// fn_8002121C(id)). Returns the byte count; the two fn_8002092C calls bracket the walk.
extern "C" long fn_8002121C(unsigned long id);

extern "C" long fn_800D0FF8(SCR* self, SCR_DescElem_* e, unsigned long id, unsigned long base);



// SCR append helpers (the buffer is {data, used}; fn_800D1A74 appends n bytes from src, fn_800D1ADC appends n zeros).
struct SCR_Buf_ { char* data; unsigned long used; };
extern "C" void fn_800D1A74(SCR_Buf_* b, const void* src, unsigned long n, unsigned long unused);
extern "C" void fn_800D1ADC(SCR_Buf_* b, unsigned long n, unsigned long unused);
extern "C" void fn_800068C0(const char* fmt, ...);
extern char lbl_80426FD4[];
extern char lbl_80427008[];











// Store side of one element: copies n bytes from src to base + off. For a 0x6A record table the record at off gets
// its buffer allocated on first use (size must match n) and its end pointer updated.
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, unsigned long user);

extern "C" char* fn_800D1EB0(SCR* self, void* unused, SCR_DescElem_* e, char** cursor, unsigned long off);
extern "C" void fn_800D1BF0(SCR* self, SCR_Buf_* out, SCR_DescElem_* e, unsigned long base);
extern "C" void fn_800D1894(SCR* self, SCR_DescElem_* e, unsigned long unused, char* base, unsigned long n,
                            char* src, unsigned long off);
extern "C" void fn_800D1A74(SCR_Buf_* b, const void* src, unsigned long n, unsigned long unused);
extern "C" void fn_800D1ADC(SCR_Buf_* b, unsigned long n, unsigned long unused);

// Walks one descriptor, patching every reference equal to oldo into newo. Pointer arrays (tag 0x190000) are
// patched at both bases; sub-descriptors recurse; ViD stock tables (tag 0x310000) are patched through
// ViD::ChangeReferenceStock and their signal re-resolved. aux is passed through untouched.
// NONMATCHING: 94% register allocation and frame size (0x50 vs 0x40); logic verified
extern "C" void fn_800D0BF0(SCR* self, OBJ* oldo, OBJ* newo, SCR_Desc_* desc, char* b1, char* b2,
                            unsigned long aux, unsigned long flags) {
    unsigned long unused;
    unsigned long off = 0;
    for (unsigned long idx = 0; idx < desc->count; idx++, off += 0x2C) {
        SCR_DescElem_* e = (SCR_DescElem_*)((char*)desc->elems + off);
        unsigned long fl = (flags | e->flags) & 0xFF;
        if (fl & 0x50) {
            continue;
        }
        char* r27;
        char* r28;
        if (fl & 0x20) {
            r28 = b1 + e->off;
            r27 = r28;
        } else {
            r28 = b2 + e->off;
            r27 = (char*)((unsigned long)b1 + e->off + (desc->f4 - desc->f8));
        }
        if (e->tag == 0x190000) {
            for (unsigned long i = 0; i < (((SCR_DescElem_*)((char*)desc->elems + off))->size >> 2); i++) {
                unsigned long* a = (unsigned long*)(r27 + i * 4);
                if (*a == (unsigned long)oldo) {
                    *a = (unsigned long)newo;
                    *(unsigned long*)(r28 + i * 4) = (unsigned long)newo;
                }
            }
        } else if (e->tag == 0x2F0000) {
            SCR_Desc_* sub = e->sub;
            if (sub && sub->f10) {
                for (unsigned long i = 0; i < ((SCR_DescElem_*)((char*)desc->elems + off))->size / e->sub->f10; i++) {
                    SCR_DescElem_* ee = (SCR_DescElem_*)((char*)desc->elems + off);
                    fn_800D0BF0(self, oldo, newo, ee->sub, r27 + i * ee->sub->f10, r28 + i * ee->sub->f10, unused, fl);
                }
            }
        } else if (e->tag == 0x310000) {
            for (unsigned long i = 0; i < ((SCR_DescElem_*)((char*)desc->elems + off))->size / 0xE0; i++) {
                char* rec = r27 + i * 0xE0;
                ViD::ChangeReferenceStock((ViD_tt_Stock_*)(rec + 0x54), oldo, newo);
                if (oldo && newo && *(unsigned long*)(rec + 0x44) == ((OBJ_Ref_*)oldo)->id) {
                    *(unsigned long*)(rec + 0x44) = ((OBJ_Ref_*)newo)->id;
                    SCR::ResolveSignal((SCR_tt_Signal_*)rec, 0, 0);
                }
            }
        }
    }
}

// SCR::ChangeReference(OBJ* oldo, OBJ* newo): re-point every reference from oldo to newo in the script's
// reference lists (first pass: per node with a descriptor; second pass: the per-slot arrays).
// NONMATCHING: 97% register allocation of the two list loops
void SCR::ChangeReference(OBJ* oldo, OBJ* newo) {
    if (refs) {
        SCR_RefNode_* n = refs;
        do {
            if (n->desc) {
                fn_800D0BF0(this, oldo, newo, n->desc, base1, base2, 0, 0);
            }
            n = n->next;
        } while (n);
    }
    if (arrDC) {
        unsigned long k = 0;
        for (SCR_RefNode_* n = refs; n; n = n->next) {
            for (unsigned long i = 0; i < n->count; i++) {
                SCR_RefElem_* el = n->arr[i];
                if (el && el->p && el->p->f10 && arrDC[k]) {
                    fn_800D0BF0(this, oldo, newo, el->p, arrD8[k], arrDC[k], el->p->f18, 0);
                    k++;
                }
            }
        }
    }
}

// NONMATCHING: 93% loop variable register allocation; logic verified
extern "C" long fn_800D0F20(SCR* self, unsigned long id) {
    long total = 0;
    if (self->refs == 0) {
        return 0;
    }
    fn_8002092C();
    for (SCR_RefNode_* n = self->refs; n; n = n->next) {
        if (n->desc) {
            unsigned long i = 0;
            unsigned long k = 0;
            for (; i < n->desc->count; i++) {
                SCR_DescElem_* e = (SCR_DescElem_*)((char*)n->desc->elems + k);
                if ((e->h20 & 0x400) && id == e->id) {
                    total += fn_800D0FF8(self, e, id, 0);
                }
                k += 0x2C;
            }
        }
    }
    total += fn_8002121C(id);
    fn_8002092C();
    return total;
}

// Byte size of one descriptor element (and its sub-elements) for the id walk of fn_800D0F20.
// NONMATCHING: 91% register allocation and branch order of the size walk
extern "C" long fn_800D0FF8(SCR* self, SCR_DescElem_* e, unsigned long id, unsigned long base) {
    long total = 0;
    if (e->tag == 0x640000) {
        return 0;
    }
    if (e->tag == 0x6A0000) {
        unsigned long p = e->off + base;
        if (e->e10 == 0) {
            unsigned long w = *(unsigned long*)(self->base2 + p + 8);
            if (w == 0) {
                return -1;
            }
            total = w + 0xC;
        } else {
            unsigned long cnt = e->size / 12;
            for (unsigned long k = 0; k < cnt; k++) {
                total += *(unsigned long*)(self->base2 + p + k * 12 + 8) + 0xC;
            }
        }
    } else if (e->tag == 0x2F0000) {
        if (e->e10 == 0) {
            for (unsigned long j = 0; j < e->sub->count; j++) {
                total += fn_800D0FF8(self, (SCR_DescElem_*)((char*)e->sub->elems + j * 0x2C), id, e->off);
            }
        } else {
            unsigned long cnt = e->size / e->sub->f10;
            for (unsigned long i = 0; i < cnt; i++) {
                for (unsigned long j = 0; j < e->sub->count; j++) {
                    total += fn_800D0FF8(self, (SCR_DescElem_*)((char*)e->sub->elems + j * 0x2C), id,
                                         e->off + i * e->sub->f10);
                }
            }
        }
    } else {
        total = e->size + 0xC;
    }
    return total;
}

// Size/handle walk of one element for the load side (flag selects the 0x2... / 0x8... variant of the fn_8002xxxx
// engine calls). Returns the result of the last matched call, or the sum for the 0x6A record tables.
// NONMATCHING: 94% register allocation in the load walk
extern "C" long fn_800D11A0(SCR* self, SCR_DescElem_* e, long flag, unsigned long base) {
    long v = 0;
    unsigned long p = e->off + base;
    if (e->tag == 0x640000) {
        return 0;
    }
    if (e->tag == 0x6A0000) {
        if (e->e10 == 0) {
            unsigned long* rec = (unsigned long*)(self->base2 + p);
            if (rec[0] == 0) {
                v = flag ? fn_800207D8(self->handle160, p, rec[2]) : fn_80020A7C(self->handle160, p, rec[2]);
            } else {
                v = flag ? fn_80020788(self->handle160, p, (void*)rec[0], rec[2])
                         : fn_80020A2C(self->handle160, p, (void*)rec[0], rec[2]);
            }
        } else {
            unsigned long cnt = e->size / 12;
            unsigned long k = 0;
            unsigned long off = 0;
            for (; k < cnt; k++, off += 12) {
                unsigned long* rec = (unsigned long*)(self->base2 + p + off);
                if (rec[0] == 0) {
                    v += flag ? fn_800207D8(self->handle160, p + off, rec[2])
                              : fn_80020A7C(self->handle160, p + off, rec[2]);
                } else {
                    v += flag ? fn_80020788(self->handle160, p + off, (void*)rec[0], rec[2])
                              : fn_80020A2C(self->handle160, p + off, (void*)rec[0], rec[2]);
                }
            }
        }
    } else if (e->tag == 0x2F0000) {
        if (e->e10 == 0) {
            for (unsigned long j = 0; j < e->sub->count; j++) {
                v = fn_800D11A0(self, (SCR_DescElem_*)((char*)e->sub->elems + j * 0x2C), flag, e->off);
            }
        } else {
            unsigned long cnt = e->size / e->sub->f10;
            for (unsigned long i = 0; i < cnt; i++) {
                for (unsigned long j = 0; j < e->sub->count; j++) {
                    v = fn_800D11A0(self, (SCR_DescElem_*)((char*)e->sub->elems + j * 0x2C), flag,
                                    e->off + i * e->sub->f10);
                }
            }
        }
    } else {
        char* src = 0;
        if (!(e->flags & 0x10)) {
            src = (e->flags & 0x60) ? self->base1 + p : self->base2 + p;
        }
        v = flag ? fn_80020788(self->handle160, p, src, e->size) : fn_80020A2C(self->handle160, p, src, e->size);
    }
    return v;
}

// Id-matched element walk with a per-element b24 test (save/load pass selected by flag).
// NONMATCHING: 94% register allocation in the element loop
extern "C" long fn_800D1464(SCR* self, unsigned long a, unsigned long b, long flag) {
    long v = 0;
    if (self->refs == 0) {
        return 0;
    }
    if (flag != 0) {
        fn_8002092C();
    } else {
        fn_80020BD4();
    }
    for (SCR_RefNode_* n = self->refs; n; n = n->next) {
        if (n->desc) {
            unsigned long i = 0;
            unsigned long k = 0;
            for (; i < n->desc->count; i++) {
                SCR_DescElem_* e = (SCR_DescElem_*)((char*)n->desc->elems + k);
                if ((e->h20 & 0x400) && a == e->id && b == e->b24) {
                    v = fn_800D11A0(self, e, flag, 0);
                }
                k += 0x2C;
            }
        }
    }
    return v;
}

// Id-matched element walk (no b24 test); flag selects the 0x2... engine variant.
// NONMATCHING: 94% register allocation in the element loop
extern "C" long fn_800D1550(SCR* self, unsigned long a, long flag) {
    long v = 0;
    if (self->refs == 0) {
        return 0;
    }
    if (flag != 0) {
        fn_8002092C();
    } else {
        fn_80020BD4();
    }
    for (SCR_RefNode_* n = self->refs; n; n = n->next) {
        if (n->desc) {
            unsigned long i = 0;
            unsigned long k = 0;
            for (; i < n->desc->count; i++) {
                SCR_DescElem_* e = (SCR_DescElem_*)((char*)n->desc->elems + k);
                if ((e->h20 & 0x400) && a == e->id) {
                    v = fn_800D11A0(self, e, flag, 0);
                }
                k += 0x2C;
            }
        }
    }
    return v;
}

// Writes src (n bytes) at the element whose offset is off, searching the descriptor list of self for the handle h.
// The descriptor's element count is re-read every iteration (the !found test in the loop condition keeps CW from
// hoisting it, as in the target); each branch still breaks out explicitly once an element is found.
// NONMATCHING: 94.6% logic verified block by block; the element address (elems + k) stays CSE'd across the base
// if-chain (target recomputes it and reloads e->off for foff) and the !found loop test adds one cmpwi/bne
extern "C" void fn_800D162C(SCR* self, unsigned long h, unsigned long off, unsigned long n, char* src) {
    SCR_RefNode_* node;
    unsigned long foff = 0;
    if (h != (unsigned long)self->handle160) {
        return;
    }
    node = self->refs;
    if (node == 0) {
        return;
    }
    if (h || off || n) {
        char* base = 0;
        for (; node; node = node->next) {
            SCR_DescElem_* found = 0;
            SCR_Desc_* d = node->desc;
            if (d == 0) {
                continue;
            }
            if (d == 0) {
                continue;
            }
            SCR_DescElem_* elems = d->elems;
            for (unsigned long i = 0; !found && i < d->count; i++) {
                if (elems[i].flags & 0x10) {
                    base = (char*)(d->f20 + off - d->fC);
                } else if (elems[i].flags & 0x60) {
                    base = self->base1 + off;
                } else {
                    base = self->base2 + off;
                }
                if (elems[i].tag == 0x2F0000) {
                    SCR_Desc_* sub = elems[i].sub;
                    unsigned long cnt = sub->count;
                    for (unsigned long j = 0; j < cnt; j++) {
                        SCR_DescElem_* e2 = &sub->elems[j];
                        if (elems[i].e10 == 0) {
                            if (off == e2->off + elems[i].off) {
                                found = e2;
                                foff = elems[i].off;
                                break;
                            }
                        } else {
                            unsigned long stride = sub->f10;
                            unsigned long c2 = elems[i].size / stride;
                            for (unsigned long i2 = 0; i2 < c2; i2++) {
                                unsigned long o = elems[i].off + i2 * stride;
                                if (off == e2->off + o) {
                                    found = e2;
                                    foff = o;
                                    break;
                                }
                            }
                            if (found) {
                                break;
                            }
                        }
                    }
                    if (found) {
                        break;
                    }
                } else if (elems[i].e10 == 0) {
                    if (off == elems[i].off) {
                        found = &elems[i];
                        break;
                    }
                } else if (elems[i].tag == 0x6A0000) {
                    unsigned long c3 = elems[i].size / 12;
                    for (unsigned long k2 = 0; k2 < c3; k2++) {
                        if (off == elems[i].off + k2 * 12) {
                            found = &elems[i];
                            foff = k2;
                            break;
                        }
                    }
                    if (found) {
                        break;
                    }
                }
            }
            fn_800D1894(self, found, h, base, n, src, foff);
        }
    }
}

// NONMATCHING: 99% register allocation of the store helper
extern "C" void fn_800D1894(SCR* self, SCR_DescElem_* e, unsigned long unused, char* base, unsigned long n,
                            char* src, unsigned long off) {
    if (e != 0 && e->tag == 0x640000) {
        return;
    }
    if (e != 0 && e->tag == 0x6A0000) {
        unsigned long* rec = (unsigned long*)(base + off);
        unsigned long sz = rec[2];
        if (sz != 0 && sz == n) {
            if (rec[0] == 0) {
                rec[0] = (unsigned long)fn_800400DC(lbl_804A807C, sz, ((unsigned long*)fn_80007368(lbl_804A807C))[9]);
                rec[1] = rec[0];
            }
            memcpy((void*)rec[0], src, n);
            rec[1] = rec[0] + n;
        }
    } else {
        memcpy(base + off, src, n);
    }
}

// Trace/diagnostic variadic function (empty in this build): the prologue saves the argument registers only.
extern "C" void fn_800D196C(const char* fmt, ...) {
}

// Copies the 0x4D0000-free elements' bytes from other->base2 into self->base2 (same list, same offsets).
// NONMATCHING: 95% register allocation in the copy loops
extern "C" void fn_800D19BC(SCR* self, SCR* other) {
    if (other->h0A == 0) {
        if (self->refs == other->refs) {
            for (SCR_RefNode_* n = self->refs; n; n = n->next) {
                if (n->desc) {
                    unsigned long i = 0;
                    unsigned long k = 0;
                    for (; i < n->desc->count; i++) {
                        SCR_DescElem_* e = (SCR_DescElem_*)((char*)n->desc->elems + k);
                        if (e->tag != 0x4D0000) {
                            memcpy(self->base2 + e->off, other->base2 + e->off, e->size);
                        }
                        k += 0x2C;
                    }
                }
            }
        }
    }
}

// Walks the descriptor list for elements of the id (save pass): calls fn_800D1BF0 for each matching element.
// NONMATCHING: 90% register allocation and guard layout
extern "C" void fn_800D1B40(SCR* self, SCR_Buf_* out, long id) {
    if (self->refs) {
        SCR_RefNode_* n = self->refs;
        do {
            if (n->desc) {
                unsigned long i = 0;
                unsigned long k = 0;
                for (; i < n->desc->count; i++) {
                    SCR_DescElem_* e = (SCR_DescElem_*)((char*)n->desc->elems + k);
                    if ((e->h20 & 0x400) && id == e->id) {
                        fn_800D1BF0(self, out, e, 0);
                    }
                    k += 0x2C;
                }
            }
            n = n->next;
        } while (n);
    }
}

// Serialises one descriptor element into an SCR_Buf_ (the save-side counterpart of fn_800D0BF0). Tag 0x6A0000
// writes 12-byte records (size word + payload pointer), 0x2F0000 recurses into the sub-descriptor, anything else
// writes its raw bytes.
// NONMATCHING: 99% register allocation of the 0x2F sub-loop (j/jo registers swapped)
extern "C" void fn_800D1BF0(SCR* self, SCR_Buf_* out, SCR_DescElem_* e, unsigned long base) {
    unsigned long p = e->off + base;
    unsigned long ptr;
    unsigned long off2 = 0;
    unsigned long sz;
    if (e->tag == 0x640000) {
        return;
    }
    if (e->tag == 0x6A0000) {
        goto cond6A;
    }
    if (e->tag == 0x2F0000) {
        goto sub2F;
    }
    goto raw;
body6A:
    {
        unsigned long* rec = (unsigned long*)(self->base2 + p + off2);
        sz = rec[2];
        ptr = rec[0];
        if (sz == 0) {
            fn_800068C0(lbl_80426FD4);
            return;
        }
        if (ptr == 0) {
            fn_800D1A74(out, &sz, 4, 1);
            fn_800D1ADC(out, sz, 0);
        } else {
            fn_800D1A74(out, &sz, 4, 1);
            fn_800D1A74(out, (const void*)ptr, sz, 0);
        }
    }
    off2 += 12;
cond6A:
    if (off2 < e->size) {
        goto body6A;
    }
    return;
sub2F:
    if (e->e10 == 0) {
        unsigned long jo = 0;
        for (unsigned long j = 0; j < e->sub->count; j++, jo += 0x2C) {
            fn_800D1BF0(self, out, (SCR_DescElem_*)((char*)e->sub->elems + jo), e->off);
        }
    } else {
        unsigned long cnt = e->size / e->sub->f10;
        for (unsigned long i = 0; i < cnt; i++) {
            unsigned long jo = 0;
            for (unsigned long j = 0; j < e->sub->count; j++, jo += 0x2C) {
                fn_800D1BF0(self, out, (SCR_DescElem_*)((char*)e->sub->elems + jo), e->off + i * e->sub->f10);
            }
        }
    }
    return;
raw:
    sz = e->size;
    fn_800D1A74(out, self->base2 + p, sz, 1);
}

extern "C" void fn_800D1A74(SCR_Buf_* b, const void* src, unsigned long n, unsigned long unused) {
    if (n != 0) {
        unsigned long old = b->used;
        b->used = old + n;
        b->data = (char*)fn_800404E8(lbl_804A807C, b->data, b->used);
        memcpy(b->data + old, src, n);
    }
}

extern "C" void fn_800D1ADC(SCR_Buf_* b, unsigned long n, unsigned long unused) {
    if (n != 0) {
        unsigned long old = b->used;
        b->used = old + n;
        b->data = (char*)fn_800404E8(lbl_804A807C, b->data, b->used);
        memset(b->data + old, 0, n);
    }
}

// Reads a stream block of the id (load pass): returns the number of bytes consumed from *cursor.
// NONMATCHING: 94% register allocation in the load pass
extern "C" long fn_800D1DD4(SCR* self, char** cursor, long id, unsigned long add) {
    if (self->refs == 0) {
        return 0;
    }
    char* sp = *cursor + add;
    for (SCR_RefNode_* n = self->refs; n; n = n->next) {
        if (n->desc) {
            unsigned long i = 0;
            unsigned long k = 0;
            for (; i < n->desc->count; i++) {
                SCR_DescElem_* e = (SCR_DescElem_*)((char*)n->desc->elems + k);
                if ((e->h20 & 0x400) && id == e->id) {
                    fn_800D1EB0(self, cursor, e, (char**)&sp, 0);
                }
                k += 0x2C;
            }
        }
    }
    return (long)(sp - (*cursor + add));
}

// Load side of one element: reads the element's bytes from the stream at *cursor (advancing it) into base + off.
// Returns the destination (the sub-descriptor for the 0x2F lists, the last record for the 0x6A tables).
// NONMATCHING: 92% register allocation and the 0x2F loop layout; on a size mismatch the original returns the r3 left by
// the diagnostic call (we return the last matched record); logic otherwise verified
extern "C" char* fn_800D1EB0(SCR* self, void* unused, SCR_DescElem_* e, char** cursor, unsigned long off) {
    char* ret = (char*)self;
    unsigned long p = e->off + off;
    unsigned long off2 = 0;
    unsigned long sz;
    if (e->tag == 0x640000) {
        goto done;
    }
    if (e->tag == 0x6A0000) {
        goto cond6A;
    }
    if (e->tag == 0x2F0000) {
        goto sub2F;
    }
    goto raw;
body6A:
    {
        unsigned long* rec = (unsigned long*)(self->base2 + p + off2);
        memcpy(&sz, *cursor, 4);
        *cursor += 4;
        unsigned long n = sz;
        unsigned long rsz = rec[2];
        if (rsz == n) {
            if (rec[0] == 0) {
                rec[0] = (unsigned long)fn_800400DC(lbl_804A807C, rsz, ((unsigned long*)fn_80007368(lbl_804A807C))[9]);
                rec[1] = rec[0];
            }
            if (rec[2] != 0) {
                memcpy((void*)rec[0], *cursor, rec[2]);
                *cursor += rec[2];
            }
            ret = (char*)rec[0];
            rec[1] = rec[0] + rec[2];
        } else {
            fn_800068C0(lbl_80427008);
            *cursor += n;
        }
    }
    off2 += 12;
cond6A:
    if (off2 < e->size) {
        goto body6A;
    }
    goto done;
sub2F:
    if (e->e10 == 0) {
        unsigned long jo = 0;
        for (unsigned long j = 0; j < e->sub->count; j++, jo += 0x2C) {
            fn_800D1EB0(self, unused, (SCR_DescElem_*)((char*)e->sub->elems + jo), cursor, e->off);
        }
        ret = (char*)e->sub;
    } else {
        ret = (char*)e->sub;
        unsigned long cnt = e->size / e->sub->f10;
        for (unsigned long i = 0; i < cnt; i++) {
            unsigned long jo = 0;
            for (unsigned long j = 0; j < e->sub->count; j++, jo += 0x2C) {
                ret = fn_800D1EB0(self, unused, (SCR_DescElem_*)((char*)e->sub->elems + jo), cursor,
                                  e->off + i * e->sub->f10);
            }
        }
    }
    goto done;
raw:
    sz = e->size;
    {
        char* dst = self->base2 + p;
        ret = dst;
        if (sz != 0) {
            memcpy(dst, *cursor, sz);
            *cursor += sz;
        }
    }
done:
    return ret;
}

// SCR::u32_GetAbleFlags(): 0x80 when the ableWord bit 0x10000 is set, else 0x10.
unsigned long SCR::u32_GetAbleFlags() {
    if (ableWord & 0x10000) {
        return 0x80;
    }
    return 0x10;
}

// ---- The unit's globals (original unit SCR_init.cpp). Their construction is the static initializer
// __sinit_\SCR_init_cpp (0x800D2108): SCR::SCR() on the script manager, TOOsarray::TOOsarray() (still unnamed
// fn_80025884 in the target) on the sarray and the TOOvector<SCR_tt_Model_*> ctor, each registered with its
// destructor. The original pools the unit's .bss (one base: 3 destructor chains + the 3 objects, lbl_804B2758).
// NOTE: the compiler names the initializer after the source file (__sinit_\SCR_800D0BF0_cpp here); `check` scores it
// against __sinit_\SCR_init_cpp through tools/sinit_map.json.
struct SCR_tt_Model_;

// TOOsarray (0x1C bytes): data +0, stride +4, count +0xC, fastMode +0x14, isFloat +0x18
class TOOsarray {
public:
    TOOsarray();
    ~TOOsarray();
    void* data;                 // +0x00
    unsigned long stride;       // +0x04
    char pad08[4];
    unsigned long count;        // +0x0C
    char pad10[4];
    unsigned long fastMode;     // +0x14
    long isFloat;               // +0x18
};

// TOOvector (0xC bytes): data, count, max
template <class T, class U, int N> class TOOvector {
public:
    TOOvector();
    ~TOOvector();
    T* data;                    // +0x00
    U count;                    // +0x04
    U max;                      // +0x08
};

// NONMATCHING: 98.1% (__sinit_\SCR_init_cpp) code identical; only symbol NAMES differ: the TOOsarray ctor
// (__ct__9TOOsarrayFv here, the not-yet-renamed fn_80025884 in the target) and the pooled .bss base (the compiler's
// section symbol ...bss.0 here, lbl_804B2758 in the target).
#pragma pool_data on
SCR lbl_804B2768;                                        // the script manager
TOOsarray lbl_804B2904;                                  // native table (keys registered by the *_init functions)
TOOvector<SCR_tt_Model_*, unsigned long, 0> lbl_804B292C; // script models
