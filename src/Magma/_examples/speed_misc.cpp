// VERIFIED examples (100% except 803D97D8 = 97.6%), mode speed: id compare chain, list iteration with a virtual call,
// bitfield store (rlwimi), ref-counted pointer array clear.
extern long lbl_80551190;
extern unsigned char lbl_8055128C;
extern unsigned long lbl_80550F28, lbl_80550FA8, lbl_80550FC0, lbl_805510E8, lbl_80551150, lbl_80551370;

extern "C" long fn_803CAD60(long a, unsigned long b) {
    if (b != lbl_805510E8 && b != lbl_80550F28 && b != lbl_80551370 && b != lbl_80551150 && b != lbl_80550FC0 && b != lbl_80550FA8)
        return 0;
    return a;
}

struct Elem { virtual void v0(); virtual long v1(long); };
struct List { char pad[0x24]; Elem** arr; long count; };
struct Iter { List* list; long idx; };
extern "C" void fn_803D7228(Iter* it) {
    it->idx = 0;
    long n = it->list->count;
    long arg = lbl_80551190;
    while (it->idx < n) {
        Elem* e = it->list->arr[it->idx];
        long r = e ? e->v1(arg) : 0;
        if (r != 0) return;
        it->idx = it->idx + 1;
    }
    it->idx = -1;
}

struct IVal { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual unsigned char* get(); };
struct Widget { char pad[0x51]; unsigned char flag : 1; };
extern "C" void fn_803C4A08(Widget* w, IVal* v) {
    unsigned char* p = v->get();
    unsigned char b;
    if (p == 0) b = lbl_8055128C; else b = *p;
    w->flag = b;
}

struct RcBase { virtual ~RcBase(); long cnt; };
struct Vec { void** data; long n; };
extern "C" void fn_803D97D8(Vec* v, long k) {
    void** p = v->data + v->n;
    v->n -= k;
    for (; k != 0; k--) {
        p--;
        if (p) {
            void* e = *p;
            if (e) {
                RcBase* rc = (RcBase*)((char*)e + 4);
                if (rc->cnt <= 1) { if (rc) delete rc; }
                else rc->cnt = rc->cnt - 1;
            }
        }
    }
}
