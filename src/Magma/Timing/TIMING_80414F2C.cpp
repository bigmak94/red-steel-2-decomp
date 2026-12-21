// Magma timing TU (packet D0775, speed mode = default "magma" profile, no extra include).
// Timing object: vptr at +0; node vector at +4 (data/size/cap); f10 at +0x10; flag bytes at +0x14/+0x15.
// Node16 = 16-byte entry whose +4 word is a pointer vector (PtrVec). Virtual slot = (offset - 8) / 4.

struct PtrVec { void** data; unsigned long size; unsigned long cap; };   // 12 bytes
struct Node16 { unsigned long w0; PtrVec list; };                        // 16 bytes, list at +4
struct NodeVec { Node16* data; unsigned long size; unsigned long cap; };
struct TimingItem { char pad0[8]; void* p8; void* pC; char pad10[8]; unsigned char b80 : 1, b40 : 1, b20 : 1; };

struct Timing {
    virtual void v0(); virtual void* v1(void*, void*, void*); virtual void v2(); virtual void v3(); virtual void v4(void* o);
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(void*, void*, void*);
    virtual void v74(long); virtual void* v75();
    NodeVec nodes;                                             // +4 .. +0x10
    void* f10;                                                 // +0x10
    unsigned char b14, b15;
};

extern char lbl_8049FA60[];                // vtable of the Timing class
extern void (*lbl_8054DA1C)(void*);        // Magma delete hook (called through a pointer)

extern "C" void fn_803A1D40(void*);
extern "C" void fn_803A0C0C(void*, void*, void*);
extern "C" void fn_803A0DE0(void*, long);
extern "C" void fn_803A6A90(void*, long);
extern "C" void fn_802A5A10(void*);
extern "C" void fn_803D689C(void*, void*);
extern "C" void* fn_803D69A0(unsigned long, void*);
extern "C" void fn_80415AD4(void*, long);
extern "C" void fn_80415A20(void*, void*, void*);
extern "C" void fn_80415A6C(void*, unsigned long, void*);
extern "C" void* fn_8041574C(void*, void*);
extern "C" void fn_80415740(void*, void*);
extern "C" Node16* fn_8041572C(NodeVec*);
extern "C" unsigned long fn_80415710(void**, void**);
extern "C" void* fn_80415708(void**);
extern "C" void* fn_804156B4(void*, void*, void*);
extern "C" void fn_804156F4(PtrVec*);
extern "C" void* fn_80415674(void*, void*);
extern "C" Node16* fn_80415530(NodeVec*);
extern "C" void fn_804155C0(NodeVec*, Node16*);
extern "C" void fn_804155EC(NodeVec*, Node16*, unsigned char*);
extern "C" Node16* fn_80415548(Node16*, short);

extern "C" void fn_80414F2C(Timing* self) { self->v36(); }

extern "C" void fn_80414F3C(Timing* self) { self->v38(); }

extern "C" void fn_80414F4C(Timing* self, void* arg) {
    Timing* o = (Timing*)((char*)arg + 0x24);
    if (o) o->v4(self);
}

extern "C" void fn_80414F74(Timing* self) { self->v13(); }

extern "C" void fn_80414F84(Timing* self) { self->v14(); }

extern "C" void fn_80414F94(Timing* self) { self->v15(); }

extern "C" void fn_80414FA4(Timing* self) { self->v16(); }

extern "C" void fn_80414FB4(Timing* self) { self->v13(); }

extern "C" void fn_80414FC4(Timing* self, TimingItem* item) {
    long sel = 0;
    if (item->b80) {
        if (!item->b40) sel = 1;
    }
    if (sel) {
        void* a = item->pC;
        void* b = item->p8;
        if (a && b) {
            PtrVec tmp;
            fn_803A1D40(&tmp);
            if (tmp.size < tmp.cap) {
                unsigned long n = tmp.size + 1;
                tmp.size = n;
                unsigned long j = n - 1;
                tmp.data[j] = item;
            } else {
                unsigned char f = 0;
                fn_803A0C0C(&tmp, &item, &f);
            }
            void* r28 = ((Timing*)self->nodes.data)->v75();
            ((Timing*)self->nodes.data)->v74(item->b20);
            ((Timing*)self->nodes.data)->v73(a, b, &tmp);
            ((Timing*)self->nodes.data)->v74((long)r28);
            PtrVec* pt = &tmp;
            if (pt) { if (pt) { if (pt) { if (pt) { if (pt) fn_803A0DE0(pt, 0); } } } }
        }
    }
}

extern "C" void fn_8041512C(Timing* self, unsigned char v) { self->b15 = v; }

extern "C" unsigned char fn_80415134(Timing* self) { return self->b15; }

#pragma dont_inline on
extern "C" void fn_8041513C(Timing* self, void* p) {
    *(char**)self = lbl_8049FA60;
    self->nodes.data = 0;
    self->nodes.size = 0;
    self->nodes.cap = 0;
    self->f10 = p;
    self->b14 = 0;
    self->b15 = 0;
}
#pragma dont_inline off

extern "C" Timing* fn_80415168(Timing* self, short del) {
    if (self) {
        if (&self->nodes) {
            if (&self->nodes) {
                if (&self->nodes) {
                    if (&self->nodes) fn_80415AD4(&self->nodes, 0);
                }
            }
        }
        if (del > 0 && self) lbl_8054DA1C(self);
    }
    return self;
}

#pragma use_lmw_stmw off
// NONMATCHING: 97.4% the 0x16-byte tbuf sits at r1+0xc (target r1+0x10, so tbuf+4 is r1+0x14 in the target)
extern "C" void fn_804151EC(Timing* self, void* a, void* b, void* c) {
    unsigned long sz = self->nodes.size;
    unsigned char flag = 0;
    fn_80415A6C(&self->nodes, sz, &flag);
    void* res = ((Timing*)self->f10)->v1(a, b, c);
    self->b14 = 0;
    ((Timing*)b)->v4(self);
    self->b14 = 1;
    ((Timing*)res)->v4(self);
    self->b14 = 0;
    unsigned char tbuf[0x16];
    Node16* it = self->nodes.data;
    unsigned char* t4 = &tbuf[4];
    for (; it != self->nodes.data + self->nodes.size; it++) {
        fn_8041513C((Timing*)tbuf, self->f10);
        void* e = it->list.data[0];
        void* x = *(void**)((char*)e + 0xc);
        fn_804151EC((Timing*)tbuf, x, (void*)it->w0, &it->list);
        if (t4) {
            if (t4) {
                if (t4) {
                    if (t4) fn_80415AD4(t4, 0);
                }
            }
        }
    }
    ((Timing*)self->f10)->v2();
}
#pragma use_lmw_stmw on

// NONMATCHING: 98.8% stack slots of the address-taken locals and one reload of p->size in the last push; logic verified
extern "C" void fn_80415328(Timing* self, TimingItem* item) {
    void* key;
    void* end1c;
    void* iter18;
    void* it14;
    key = item->p8;
    if (!key) return;
    long sel = 0;
    unsigned char t50[0x16];
    PtrVec t40;
    Node16 t30;
    PtrVec t24;
    if (item->b80) {
        if (!item->b40) sel = 1;
    }
    if (sel) {
        fn_803A1D40(&t40);
        if (t40.size < t40.cap) {
            unsigned long n = t40.size + 1;
            t40.size = n;
            unsigned long j = n - 1;
            t40.data[j] = item;
        } else {
            unsigned char f = 0;
            fn_803A0C0C(&t40, &item, &f);
        }
        fn_8041513C((Timing*)t50, self->f10);
        ((Timing*)t50)->b15 = item->b20;
        fn_804151EC((Timing*)t50, item->pC, item->p8, &t40);
        unsigned char* p4 = &t50[4];
        if (p4) { if (p4) { if (p4) { if (p4) fn_80415AD4(p4, 0); } } }
        PtrVec* p40 = &t40;
        if (p40) { if (p40) { if (p40) { if (p40) { if (p40) fn_803A0DE0(p40, 0); } } } }
    } else {
        iter18 = fn_8041574C(&self->nodes, &key);
        fn_80415740(&it14, &iter18);
        end1c = fn_8041572C(&self->nodes);
        PtrVec* p;
        if (fn_80415710(&it14, &end1c)) {
            p = (PtrVec*)((char*)fn_80415708(&it14) + 4);
        } else {
            fn_804156F4(&t24);
            fn_804156B4(&t30, &key, &t24);
            fn_804155C0(&self->nodes, &t30);
            fn_80415548(&t30, -1);
            fn_803A6A90(&t24, -1);
            p = (PtrVec*)((char*)fn_80415530(&self->nodes) + 4);
        }
        if (p->size < p->cap) {
            unsigned long n = p->size + 1;
            p->size = n;
            unsigned long j = n - 1;
            p->data[j] = item;
        } else {
            unsigned char f = 0;
            fn_803A0C0C(p, &item, &f);
        }
    }
}

extern "C" Node16* fn_80415530(NodeVec* v) { return (Node16*)((char*)v->data + ((v->size - 1) << 4)); }

extern "C" Node16* fn_80415548(Node16* self, short del) {
    if (self) {
        if (&self->list) {
            if (&self->list) {
                if (&self->list) {
                    if (&self->list) {
                        if (&self->list) fn_803A0DE0(&self->list, 0);
                    }
                }
            }
        }
        if (del > 0) fn_802A5A10(self);
    }
    return self;
}

extern "C" void fn_804155C0(NodeVec* v, Node16* item) {
    unsigned char f = 0;
    fn_804155EC(v, item, &f);
}

extern "C" void fn_804155EC(NodeVec* v, Node16* item, unsigned char* unused) {
    if (v->size < v->cap) {
        Node16* dst = v->data + v->size;
        void* r = fn_803D69A0(16, dst);
        if (r) fn_80415674(r, item);
        v->size++;
    } else {
        unsigned char f = 0;
        fn_80415A20(v, item, &f);
    }
}

extern "C" void* fn_80415674(void* dst, void* src) {
    *(unsigned long*)dst = *(unsigned long*)src;
    fn_803D689C((char*)dst + 4, (char*)src + 4);
    return dst;
}

extern "C" void* fn_804156B4(void* dst, void* src, void* t) {
    *(unsigned long*)dst = *(unsigned long*)src;
    fn_803D689C((char*)dst + 4, t);
    return dst;
}

extern "C" void fn_804156F4(PtrVec* v) { v->data = 0; v->size = 0; v->cap = 0; }

extern "C" void* fn_80415708(void** p) { return *p; }

extern "C" unsigned long fn_80415710(void** a, void** b) {
    unsigned long x = (unsigned long)*a;
    return (((unsigned long)*b - x) | (x - (unsigned long)*b)) >> 31;
}

extern "C" Node16* fn_8041572C(NodeVec* v) { return (Node16*)((char*)v->data + (v->size << 4)); }

