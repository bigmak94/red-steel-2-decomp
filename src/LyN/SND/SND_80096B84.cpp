// SND (sound library) script API, 0x80096B84-0x80097994: instance vector push by id, the SNK play/stop natives
// and their queue-handle wrappers (the handle queue lives in the script context at lbl_8054DDF0 + 0x20000), the
// object-tree walk that finds an SNK through modifier tables, and the instance query natives.
// Packet D0336. Callees that the target calls out of line are defined after their callers (see the comments).
#include "LyN/lyn.h"

struct SLib_file;
struct SLib_instance;
struct SLib_list;
struct SLib_tt_SoundBank;

// Sound bank: count at +0, file lookup by index (const member).
struct SLib_tt_SoundBank {
    unsigned long count;
    SLib_file* po_GetFile(unsigned long i) const;
};

// SNK fields used here.
struct SNK_ {
    char pad0[4];
    unsigned long flags;                   // +0x04, bit 1 = playable
    char pad1[0x1c];
    SLib_tt_SoundBank* bank;               // +0x24
    SLib_file* f28;                        // +0x28 fallback file
};

// Sound instance. Virtual slot i sits at 8 + 4*i (vptr + 0x0C is vf1, vptr + 0x5C is vf21).
class SLib_instance {
public:
    enum te_InstanceState { te_IS_0, te_IS_1, te_IS_2 };
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10(void* a, void* b, void* c);
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual long vf21();
    void RqState(te_InstanceState s);

    char pad0[0x0c - 4];
    SLib_file* f0c;                        // +0x0C: file, its first word is the key
    char pad1[0x18 - 0x10];
    long i18;
    long i1c;
    char pad2[0x13c - 0x20];
    unsigned long i13c;                    // +0x13C: owner
    char pad3[0x194 - 0x140];
    float f194;
};

// List of instances (one per state bucket), returned by fn_80097208.
class SLib_list {
public:
    virtual void vf0();
    virtual unsigned long vf1();           // count
    virtual SLib_instance* vf2(unsigned long k);
};

// Sound library manager (lbl_8054E004).
class SLib_mgr {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual SLib_instance* vf3(const SLib_file* f, unsigned long flags, long a, long b, SNK* s);
};

struct SLib_ssi_file {
    void Copy(const SLib_file* f);
};

struct SLib_InstanceId {
    static SLib_instance* po_GetInstanceFromId(unsigned long id);
    static long New(SLib_instance* p);
};

// Script context: the pointer at lbl_8054DDF0 plus 0x20000 gives the block with the handle queue.
struct SND_Ctx {
    char pad0[0x3804];
    char* p3804;
    char pad1[4];
    unsigned long cur;                     // +0x380C handle being read
    unsigned long next;                    // +0x3810 next handle
};

struct SND_Uni {
    char pad0[0xc];
    char* base0c;                          // +0x0C: table base
};

struct SND_Table {
    char pad0[0x4c];
    unsigned short count;                  // +0x4C
    char pad1[2];
    void** items;                          // +0x50
};

// Object node: +4/+8 link the object tree, +0x2C is a modifier table, +0x84 points to a node pointer.
struct SND_Node {
    char pad0[4];
    SND_Node* f4;
    SND_Node* f8;
    char pad1[0x84 - 0xc];
    unsigned long* p84;
};

extern "C" long fn_8007E2C0();                                  // VM pop (long)
extern "C" void fn_8007E434(long v);                            // VM push (long)
extern "C" void fn_8007F080(MTH_tt_Vector3* v);                 // VM push (vector)
extern "C" OBJ* fn_80090490();                                  // OBJ from the VM (script object)
extern "C" void* fn_800817F0();                                 // current object (script context)
extern "C" char* fn_8006D108(void* desc, long a, long b);
extern "C" char* fn_80076DE4(void* universe, char* table, unsigned short type, unsigned long index);
extern "C" void fn_801BC4D4(void* mgr, long id, OBJ* obj, void* m1, void* m2);
extern "C" long fn_801C828C(void* mgr, void* inst);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" void fn_80096B10(long type, SLib_instance* p, MTH_tt_Vector3* out);
extern "C" SLib_list* fn_80097208(void* mgr, unsigned long i);
extern "C" long fn_800976C8(SNK* s, long idx);

long SND_IsValidIndex_C(SNK* s, long idx);
// NONMATCHING: 90% flags-selector block and fallback layout differ
long SND_Play_C(SNK* s, long index, OBJ* obj, long flags);
// NONMATCHING: 91% key-match loop layout
long SND_Stop_C(SNK* s, long index, OBJ* obj, long flags);
void SND_InstanceStop_C(long id);
// NONMATCHING: 94% state-test branch layout
long SND_InstanceIsPlaying_C(long id);

extern void* lbl_8054DD84;
extern void* lbl_8054DDF0;
extern void* lbl_8054E004;

// Pops the next handle of the queue into dst. A handle with bit 0 set is first resolved through the table it names;
// the context pointer is reloaded after each call, as the target does.
#define SND_CTX_() ((SND_Ctx*)((char*)lbl_8054DDF0 + 0x20000))
#define SND_TAKE(dst) {     unsigned long v_ = SND_CTX_()->cur;     if (v_ & 1) {         unsigned long r_;         if (v_ & 0x10000) {             SND_Uni* u_ = (SND_Uni*)lbl_8054DD84;             r_ = (unsigned long)fn_80076DE4(u_, u_->base0c + 0x18, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));         } else {             r_ = (unsigned long)fn_80076DE4(lbl_8054DD84, SND_CTX_()->p3804 + 0x2c, (v_ & 0xFFFF0000) >> 17, (unsigned short)((v_ & 0xFFFF) >> 1));         }         SND_CTX_()->cur = r_;     }     (dst) = SND_CTX_()->cur;     SND_CTX_()->cur = SND_CTX_()->next; }

extern "C" void fn_80096B84(long type, unsigned long id, MTH_tt_Vector3* out) {
    SLib_instance* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (p) {
        if (fn_801C828C(lbl_8054E004, p) == 0) {
            fn_800068C0("[SNK]ERR5002: Invalid sound instance.\n");
        } else {
            fn_80096B10(type, p, out);
        }
    }
}

extern "C" char* fn_80096BFC(char* pc) {
    long id = fn_8007E2C0();
    long type = fn_8007E2C0();
    MTH_tt_Vector3 v;
    fn_80096B84(type, id, &v);
    fn_8007F080(&v);
    return pc + 4;
}

void SND_MicroMatrixSet_C(long id, OBJ* obj) {
    char* m1 = fn_8006D108(obj, 1, 1);
    char* m2 = fn_8006D108(obj, 1, 1);
    fn_801BC4D4(lbl_8054E004, id, obj, m2 + 0x80, m1 + 0x40);
}

// NONMATCHING: 97% return path merged differently (152 vs 156 bytes)
extern "C" char* fn_80096CB4(char* pc) {
    OBJ* obj = fn_80090490();
    long id = fn_8007E2C0();
    if (obj == 0) {
        fn_800068C0("[Script]ERR5003: Object is null");
    } else {
        char* m1 = fn_8006D108(obj, 1, 1);
        char* m2 = fn_8006D108(obj, 1, 1);
        fn_801BC4D4(lbl_8054E004, id, obj, m2 + 0x80, m1 + 0x40);
    }
    return pc + 4;
}

// NONMATCHING: 94% queue-take branch layout (208 vs 220 bytes)
extern "C" char* fn_80096D90(char* pc) {
    unsigned long h;
    SND_TAKE(h);
    long idx = fn_8007E2C0();
    fn_8007E434(SND_IsValidIndex_C((SNK*)h, idx));
    return pc + 4;
}

// Defined after its caller fn_80096D90: the target calls it out of line.
long SND_IsValidIndex_C(SNK* s, long idx) {
    SLib_tt_SoundBank* bank = ((SNK_*)s)->bank;
    if (bank != 0) {
        if (bank->po_GetFile(idx) != 0) {
            return 1;
        }
    }
    return 0;
}

long SND_Play_C(SNK* s, long index, OBJ* obj, long flags) {
    SLib_instance* inst;
    if ((((SNK_*)s)->flags & 2) == 0) {
        return 0;
    }
    SLib_tt_SoundBank* bank = ((SNK_*)s)->bank;
    if (bank != 0) {
        if ((unsigned long)index >= bank->count) {
            return 0;
        }
    } else {
        if (((SNK_*)s)->f28 == 0) {
            return 0;
        }
    }
    if (bank != 0) {
        SLib_file* f = bank->po_GetFile(index);
        inst = ((SLib_mgr*)lbl_8054E004)->vf3(f, flags | 0x20, 0, 0, s);
    } else {
        inst = 0;
        if (((SNK_*)s)->f28 != 0) {
            inst = ((SLib_mgr*)lbl_8054E004)->vf3(((SNK_*)s)->f28, flags | 0x20, 0, 0, s);
        }
    }
    if (inst != 0) {
        unsigned long sel = (unsigned long)flags & 0xFF000000;
        if (sel != 0) {
            SND_Table* t = (SND_Table*)fn_80076DE4(lbl_8054DD84, (char*)obj + 0x2c, 6, 0);
            unsigned short n = (unsigned short)((sel >> 24) - 1);
            void* v = (n < t->count) ? t->items[n] : 0;
            if (v != 0) {
                obj = (OBJ*)v;
            }
        }
        inst->vf10(obj, obj ? obj : 0, obj ? obj : 0);
    }
    return SLib_InstanceId::New(inst);
}

// NONMATCHING: 95% queue-take branch layout
extern "C" char* fn_8009700C(char* pc) {
    unsigned long h;
    SND_TAKE(h);
    long flags = fn_8007E2C0();
    OBJ* obj = fn_80090490();
    long index = fn_8007E2C0();
    fn_8007E434(SND_Play_C((SNK*)h, index, obj, flags));
    return pc + 4;
}

long SND_Stop_C(SNK* s, long index, OBJ* obj, long flags) {
    SNK_* k = (SNK_*)s;
    unsigned long key;
    if (k->f28 != 0) {
        key = *(unsigned long*)k->f28;
    } else {
        if (k->bank == 0) {
            return -1;
        }
        if (k->bank->po_GetFile(index) == 0) {
            return 1;
        }
        key = *(unsigned long*)k->bank->po_GetFile(index);
    }
    for (unsigned long i = 0; i < 3; i++) {
        SLib_list* l = fn_80097208(lbl_8054E004, i);
        for (unsigned long j = 0; j < l->vf1(); j++) {
            SLib_instance* it = l->vf2(j);
            if (*(unsigned long*)it->f0c == key) {
                if (it->i13c == (unsigned long)obj) {
                    it->RqState(SLib_instance::te_IS_2);
                }
            }
        }
    }
    return 0;
}

extern "C" SLib_list* fn_80097208(void* mgr, unsigned long i) {
    switch (i) {
    case 1:
        return (SLib_list*)((char*)mgr + 0x918);
    case 2:
        return (SLib_list*)((char*)mgr + 0x810);
    case 0:
        return (SLib_list*)((char*)mgr + 0x8);
    }
    return 0;
}

// NONMATCHING: 93% object-walk loop layout
// NONMATCHING: 95% queue-take branch layout
extern "C" char* fn_80097244(char* pc) {
    unsigned long h;
    SND_TAKE(h);
    long flags = fn_8007E2C0();
    OBJ* obj = fn_80090490();
    long index = fn_8007E2C0();
    fn_8007E434(SND_Stop_C((SNK*)h, index, obj, flags));
    return pc + 4;
}

extern "C" long fn_80097338(OBJ* start, long index, unsigned long flags) {
    SND_Node* n = (SND_Node*)start;
    while (n != 0) {
        SND_Node* p = n->f8;
        if (p == 0) {
            break;
        }
        n = p->f4;
    }
    SNK* s = 0;
    if (n != 0) {
        s = (SNK*)fn_80076DE4(lbl_8054DD84, (char*)n + 0x2c, 0x16, 0);
    }
    if (s == 0) {
        return 0;
    }
    return SND_Play_C(s, index, start, flags & 0xFFFFFF);
}

// NONMATCHING: 99% register allocation
extern "C" char* fn_800973C8(char* pc) {
    OBJ* o = (OBJ*)fn_800817F0();
    unsigned long flags = fn_8007E2C0();
    long index = fn_8007E2C0();
    fn_8007E434(fn_80097338(o, index, flags));
    return pc + 4;
}

extern "C" long fn_8009741C(OBJ* o, long nth, long index, unsigned long flags) {
    SNK* s = 0;
    unsigned long* p = ((SND_Node*)o)->p84;
    SND_Node* t = p ? (SND_Node*)*p : (SND_Node*)o;
    if (t != 0) {
        s = (SNK*)fn_80076DE4(lbl_8054DD84, (char*)t + 0x2c, 0x16, nth);
    }
    if (s == 0) {
        return 0;
    }
    return SND_Play_C(s, index, o, flags & 0xFFFFFF);
}

// NONMATCHING: 99% register allocation
extern "C" char* fn_800974A4(char* pc) {
    OBJ* o = (OBJ*)fn_800817F0();
    unsigned long flags = fn_8007E2C0();
    long index = fn_8007E2C0();
    long nth = fn_8007E2C0();
    fn_8007E434(fn_8009741C(o, nth, index, flags));
    return pc + 4;
}

// NONMATCHING: 92% object-walk do-while layout
extern "C" long fn_80097504(OBJ* start, long index, unsigned long flags) {
    SND_Node* n = (SND_Node*)start;
    while (n->f8 != 0) {
        n = n->f8->f4;
    }
    SNK* s = 0;
    if (n != 0) {
        s = (SNK*)fn_80076DE4(lbl_8054DD84, (char*)n + 0x2c, 0x16, 0);
    }
    if (s == 0) {
        return 0;
    }
    return SND_Stop_C(s, index, start, flags & 0xFFFFFF);
}

// NONMATCHING: 99% register allocation
extern "C" char* fn_8009758C(char* pc) {
    OBJ* o = (OBJ*)fn_800817F0();
    unsigned long flags = fn_8007E2C0();
    long index = fn_8007E2C0();
    fn_8007E434(fn_80097504(o, index, flags));
    return pc + 4;
}

extern "C" long fn_800975E0(OBJ* o, long nth, long index, unsigned long flags) {
    SNK* s = 0;
    unsigned long* p = ((SND_Node*)o)->p84;
    SND_Node* t = p ? (SND_Node*)*p : (SND_Node*)o;
    if (t != 0) {
        s = (SNK*)fn_80076DE4(lbl_8054DD84, (char*)t + 0x2c, 0x16, nth);
    }
    if (s == 0) {
        return 0;
    }
    return SND_Stop_C(s, index, o, flags & 0xFFFFFF);
}

// NONMATCHING: 99% register allocation
extern "C" char* fn_80097668(char* pc) {
    OBJ* o = (OBJ*)fn_800817F0();
    unsigned long flags = fn_8007E2C0();
    long index = fn_8007E2C0();
    long nth = fn_8007E2C0();
    fn_8007E434(fn_800975E0(o, nth, index, flags));
    return pc + 4;
}

extern "C" long fn_800976C8(SNK* s, long idx) {
    SNK_* k = (SNK_*)s;
    SLib_instance* inst = 0;
    if (k->f28 != 0) {
        inst = ((SLib_mgr*)lbl_8054E004)->vf3(k->f28, 0x20, 0, 0, s);
    } else if (k->bank != 0) {
        if (k->bank->po_GetFile(idx) != 0) {
            inst = ((SLib_mgr*)lbl_8054E004)->vf3(k->bank->po_GetFile(idx), 0x20, 0, 0, s);
        }
    }
    return SLib_InstanceId::New(inst);
}

// NONMATCHING: 94% queue-take branch layout (208 vs 220 bytes)
extern "C" char* fn_8009778C(char* pc) {
    unsigned long h;
    SND_TAKE(h);
    long idx = fn_8007E2C0();
    fn_8007E434(fn_800976C8((SNK*)h, idx));
    return pc + 4;
}

// Defined after its caller fn_8009789C: the target calls it out of line.
void SND_InstanceStop_C(long id) {
    SLib_instance* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (p != 0) {
        ((SLib_ssi_file*)lbl_8054E004)->Copy((const SLib_file*)p);
    }
}

extern "C" char* fn_8009789C(char* pc) {
    SND_InstanceStop_C(fn_8007E2C0());
    return pc + 4;
}

long SND_InstanceIsPlaying_C(long id) {
    long r = 0;
    SLib_instance* p = SLib_InstanceId::po_GetInstanceFromId(id);
    if (p != 0) {
        if (p->i1c != 0) {
            r = 4;
        } else if (p->f194 != 0.0f) {
            r = 1;
        } else if (p->i18 == 1) {
            r = 1;
        } else {
            r = p->vf21();
        }
    }
    return r;
}

extern "C" char* fn_8009795C(char* pc) {
    fn_8007E434(SND_InstanceIsPlaying_C(fn_8007E2C0()));
    return pc + 4;
}
