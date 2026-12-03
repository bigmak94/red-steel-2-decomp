#include "ai2cpp/interfaces.h"

struct SNK;
struct sSound {
    long id;      // 0x0 (-1 = free slot)
    long obj;     // 0x4
    float prio;   // 0x8
    long n;       // 0xC
    sSound& operator=(const sSound& o);
};
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };

void DBG_TraceString_C(SCR* scr, long cat, char* s);
void DBG_TraceObj_C(SCR* scr, long cat, OBJ* o);
void DBG_TraceInt_C(SCR* scr, long cat, long v);
void DBG_TraceEOL_C(SCR* scr, long cat);
long TIME_SecondGet_C();
OBJ* OBJ_MDFGet_C(OBJ* o, long a, long b);
void SND_Play_C(SNK* snk, long id, OBJ* o, long x);
void SND_Stop_C(SNK* snk, long id, OBJ* o, long x);

class Geea_Manager_libs : public SCR2CPP_BaseModel {
public:
    void* m_vars;          // 0x8
    void* m_initVars;      // 0xC
    void* m_staticVars;    // 0x10
    long m_publicInit;     // 0x14
    long m_functionsInit;  // 0x18
    long m_ticketInit;     // 0x1C
    long m_tnfsInit;       // 0x20
    long m_soundInit;      // 0x24
    long m_cheatInit;      // 0x28
    // own part ends at 0x2C (virtual Root starts there in a standalone object)
    Geea_Manager_libs(SCR* scr);
    virtual ~Geea_Manager_libs();
    static void StaticInit();
    void Init(SCR* scr);
    static void Geea_Manager_Public_StaticInit();
    long Geea_Manager_Public_Init(SCR* scr);
    static void Geea_Manager_Functions_StaticInit();
    long Geea_Manager_Functions_Init(SCR* scr);
    static void Geea_Manager_Functions_Ticket_StaticInit();
    long Geea_Manager_Functions_Ticket_Init(SCR* scr);
    static void Geea_Manager_Functions_TicketNoFrameSync_StaticInit();
    long Geea_Manager_Functions_TicketNoFrameSync_Init(SCR* scr);
    void Geea_Manager_Functions_Sound_SafePlaySound(long id, object o, long n);
    void Geea_Manager_Functions_Sound_SafeStopSound(long id, object o, long n);
    void Geea_Manager_Functions_Sound_SafeStopSoundPriority(object o, sSound* arr, long count);
    long Geea_Manager_Functions_Sound_SafeUpdateSoundPriority(long id, object o, float prio, long n, sSound* arr, long count);
    void Geea_Manager_Functions_Sound_SafePlaySoundPriority(long id, object o, float prio, long n, sSound* arr, long count);
    void Geea_Manager_Functions_Sound_SafePlaySoundPriority1(long id, object o, float prio, long n);
    void Geea_Manager_Functions_Sound_SafePlaySoundPriority2(long id, object o, float prio, long n);
    long Geea_Manager_Functions_Sound_SafeUpdateSoundPriority1(long id, object o, float prio, long n);
    long Geea_Manager_Functions_Sound_SafeUpdateSoundPriority2(long id, object o, float prio, long n);
    void Geea_Manager_Functions_Sound_SafeStopSoundPriority1(object o);
    void Geea_Manager_Functions_Sound_SafeStopSoundPriority2(object o);
    static void Geea_Manager_Functions_Sound_StaticInit();
    long Geea_Manager_Functions_Sound_Init(SCR* scr);
    void GeeaManager_RemoveInstance(object o);
    void GeeaManager_KillAll();
    void GeeaManager_KillEnemy(object o);
    void GeeaManager_Init();
    static void Geea_Manager_Functions_Cheat_StaticInit();
    long Geea_Manager_Functions_Cheat_Init(SCR* scr);
};

// debug strings of lbl_1_rodata_6848 at their original offsets
static const char lbl_1_rodata_6848[] = "\133\144\162\157\156\145\040\055\040\000\000\000\000\000\000\000\135\040\160\154\141\171\040\163\157\165\156\144\040\072\040\000\040\050\100\000\051\000\000\000\135\040\163\164\157\160\040\163\157\165\156\144\040\072\040\000";

Geea_Manager_libs::Geea_Manager_libs(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
    m_vars = SCR_go_GetVars(scr);
    m_initVars = SCR_go_GetInitVars(scr);
    m_staticVars = SCR_go_GetStaticVars(scr, 0);
    Init(scr);
}
Geea_Manager_libs::~Geea_Manager_libs() {}
void Geea_Manager_libs::Init(SCR* scr) {
    m_publicInit = Geea_Manager_Public_Init(scr);
    m_functionsInit = Geea_Manager_Functions_Init(scr);
    m_ticketInit = Geea_Manager_Functions_Ticket_Init(scr);
    m_tnfsInit = Geea_Manager_Functions_TicketNoFrameSync_Init(scr);
    m_soundInit = Geea_Manager_Functions_Sound_Init(scr);
    m_cheatInit = Geea_Manager_Functions_Cheat_Init(scr);
}
void Geea_Manager_libs::StaticInit() {
    Geea_Manager_Public_StaticInit();
    Geea_Manager_Functions_StaticInit();
    Geea_Manager_Functions_Ticket_StaticInit();
    Geea_Manager_Functions_TicketNoFrameSync_StaticInit();
    Geea_Manager_Functions_Sound_StaticInit();
    Geea_Manager_Functions_Cheat_StaticInit();
}

void Geea_Manager_libs::Geea_Manager_Functions_Sound_SafePlaySoundPriority1(long id, object o, float prio, long n) {
    SCR2CPP_Context ctx(m_scr);
    Geea_Manager_Functions_Sound_SafePlaySoundPriority(id, o, prio, n, (sSound*)((char*)m_initVars + 0xd04), 4);
}
void Geea_Manager_libs::Geea_Manager_Functions_Sound_SafePlaySoundPriority2(long id, object o, float prio, long n) {
    SCR2CPP_Context ctx(m_scr);
    Geea_Manager_Functions_Sound_SafePlaySoundPriority(id, o, prio, n, (sSound*)((char*)m_initVars + 0xd44), 2);
}
long Geea_Manager_libs::Geea_Manager_Functions_Sound_SafeUpdateSoundPriority1(long id, object o, float prio, long n) {
    SCR2CPP_Context ctx(m_scr);
    return Geea_Manager_Functions_Sound_SafeUpdateSoundPriority(id, o, prio, n, (sSound*)((char*)m_initVars + 0xd04), 4);
}
long Geea_Manager_libs::Geea_Manager_Functions_Sound_SafeUpdateSoundPriority2(long id, object o, float prio, long n) {
    SCR2CPP_Context ctx(m_scr);
    return Geea_Manager_Functions_Sound_SafeUpdateSoundPriority(id, o, prio, n, (sSound*)((char*)m_initVars + 0xd44), 2);
}
void Geea_Manager_libs::Geea_Manager_Functions_Sound_SafeStopSoundPriority1(object o) {
    SCR2CPP_Context ctx(m_scr);
    Geea_Manager_Functions_Sound_SafeStopSoundPriority(o, (sSound*)((char*)m_initVars + 0xd04), 4);
}
void Geea_Manager_libs::Geea_Manager_Functions_Sound_SafeStopSoundPriority2(object o) {
    SCR2CPP_Context ctx(m_scr);
    Geea_Manager_Functions_Sound_SafeStopSoundPriority(o, (sSound*)((char*)m_initVars + 0xd44), 2);
}
void Geea_Manager_libs::Geea_Manager_Functions_Sound_SafePlaySoundPriority(long id, object o, float prio, long n, sSound* arr, long count) {
    SCR2CPP_Context ctx(m_scr);
    if (Geea_Manager_Functions_Sound_SafeUpdateSoundPriority(id, o, prio, n, arr, count) >= 2) {
        Geea_Manager_Functions_Sound_SafePlaySound(id, o, n);
    }
}
// NONMATCHING: 98.8% register allocation of loop variables (j/o swapped) and the lbl blob-first-string addi/mr
long Geea_Manager_libs::Geea_Manager_Functions_Sound_SafeUpdateSoundPriority(long id, const object o, float prio, long n, sSound* arr, long count) {
    SCR2CPP_Context ctx(m_scr);
    for (long j = 0; j < count; j++) {
        sSound* p = arr + j;
        if (p->id != -1 && (unsigned long)p->obj == (unsigned long)o.m_handle) {
            sSound saved;
            saved.id = *(volatile long*)&p->id;
            saved.obj = p->obj;
            saved.prio = p->prio;
            saved.n = p->n;
            if (*(volatile float*)&p->prio < prio) {
                long k = j + 1;
                while (k < count) {
                    sSound* q = arr + k;
                    if (!(q->prio < prio)) break;
                    arr[k - 1] = *q;
                    k++;
                }
                if (k > j + 1) arr[k - 1] = saved;
            } else {
                long k = j - 1;
                while (k >= 0) {
                    sSound* q = arr + k;
                    if (q->id < 0) break;
                    if (!(q->prio > prio)) break;
                    arr[k + 1] = *q;
                    k--;
                }
                if (k < j - 1) arr[k + 1] = saved;
            }
            p->prio = prio;
            return 1;
        }
    }
    if (arr[0].id != -1 && !(arr[0].prio < prio)) goto RET0;
    sSound t;
    t.id = id;
    t.obj = (long)o.m_handle;
    t.prio = prio;
    if (arr[0].id != -1) {
        Geea_Manager_Functions_Sound_SafeStopSound(arr[0].id, ObjFromHandle(arr[0].obj), arr[0].n);
    }
    long found = -1;
    for (long idx = count - 1; idx >= 0; idx--) {
        sSound* q = arr + idx;
        if (q->id != -1 && !(q->prio < prio)) continue;
        found = idx;
        break;
    }
    for (long m = 0; m < found; m++) {
        arr[m] = arr[m + 1];
    }
    arr[found] = t;
    return 2;
RET0:
    return 0;
}
void Geea_Manager_libs::Geea_Manager_Functions_Sound_SafeStopSoundPriority(object o, sSound* arr, long count) {
    SCR2CPP_Context ctx(m_scr);
    long flag = 0;
    long idx = count - 1;
    while (idx >= 0) {
        if (flag) {
            sSound* p = arr + idx;
            if (p->id == -1) {
                arr[idx + 1].id = -1;
                break;
            }
            arr[idx + 1] = *p;
        } else {
            sSound* p = arr + idx;
            if ((unsigned long)p->obj == (unsigned long)o.m_handle) {
                Geea_Manager_Functions_Sound_SafeStopSound(arr[idx].id, ObjFromHandle(arr[idx].obj), arr[idx].n);
                flag = 1;
            }
        }
        idx--;
    }
    if (flag) {
        arr[0].id = -1;
    } else {
        sSound* p = arr + idx;
        Geea_Manager_Functions_Sound_SafeStopSound(arr[idx].id, ObjFromHandle(arr[idx].obj), arr[idx].n);
    }
}
// NONMATCHING: 99.2% first debug string uses addi r5,r31,0 in the original, we emit mr
void Geea_Manager_libs::Geea_Manager_Functions_Sound_SafePlaySound(long id, object o, long n) {
    char* s = (char*)lbl_1_rodata_6848;
    SCR2CPP_Context ctx(m_scr);
    if (id >= 0) {
        DBG_TraceString_C(m_scr, 7, s + 0x00);
        DBG_TraceObj_C(m_scr, 7, (OBJ*)o.m_handle);
        DBG_TraceString_C(m_scr, 7, s + 0x10);
        DBG_TraceInt_C(m_scr, 7, id);
        DBG_TraceString_C(m_scr, 7, s + 0x20);
        DBG_TraceInt_C(m_scr, 7, TIME_SecondGet_C());
        DBG_TraceString_C(m_scr, 7, s + 0x24);
        DBG_TraceEOL_C(m_scr, 7);
    }
    if (id >= 0) {
        OBJ* snd = OBJ_MDFGet_C(m_obj, 0x16, n);
        if (snd) {
            SND_Play_C((SNK*)snd, id, (OBJ*)o.m_handle, 0);
        }
    }
}
// NONMATCHING: 99.2% first debug string uses addi r5,r31,0 in the original, we emit mr
void Geea_Manager_libs::Geea_Manager_Functions_Sound_SafeStopSound(long id, object o, long n) {
    char* s = (char*)lbl_1_rodata_6848;
    SCR2CPP_Context ctx(m_scr);
    if (id >= 0) {
        DBG_TraceString_C(m_scr, 7, s + 0x00);
        DBG_TraceObj_C(m_scr, 7, (OBJ*)o.m_handle);
        DBG_TraceString_C(m_scr, 7, s + 0x28);
        DBG_TraceInt_C(m_scr, 7, id);
        DBG_TraceString_C(m_scr, 7, s + 0x20);
        DBG_TraceInt_C(m_scr, 7, TIME_SecondGet_C());
        DBG_TraceString_C(m_scr, 7, s + 0x24);
        DBG_TraceEOL_C(m_scr, 7);
    }
    if (id >= 0) {
        OBJ* snd = OBJ_MDFGet_C(m_obj, 0x16, n);
        if (snd) {
            SND_Stop_C((SNK*)snd, id, (OBJ*)o.m_handle, 0);
        }
    }
}
// NONMATCHING: 98.6% register numbering of the loaded array base and count
void Geea_Manager_libs::GeeaManager_RemoveInstance(object o) {
    SCR2CPP_Context ctx(m_scr);
    char* iv = (char*)m_initVars;
    long count = *(long*)(iv + 0xbc);
    for (long i = 0; i < count; i++) {
        char* e = iv + i * 4;
        if (*(unsigned long*)(e + 0xc8) == (unsigned long)o.m_handle) {
            if (count > 1) {
                *(unsigned long*)(e + 0xc8) = *(unsigned long*)(iv + (count - 1) * 4 + 0xc8);
            } else {
                *(unsigned long*)(e + 0xc8) = 0;
            }
            *(long*)((char*)m_initVars + 0xbc) = *(long*)((char*)m_initVars + 0xbc) - 1;
            return;
        }
    }
}
void Geea_Manager_libs::GeeaManager_KillAll() {
    SCR2CPP_Context ctx(m_scr);
    for (long k = 0; k < *(long*)((char*)m_initVars + 0xbc); k++) {
        long h = *(long*)((char*)m_initVars + 0xc8 + k * 4);
        GeeaManager_KillEnemy(ObjFromHandle(h));
    }
}
long Geea_Manager_libs::Geea_Manager_Functions_TicketNoFrameSync_Init(SCR* scr) { return 0; }
void Geea_Manager_libs::Geea_Manager_Functions_Sound_StaticInit() {}
long Geea_Manager_libs::Geea_Manager_Functions_Sound_Init(SCR* scr) { return 0; }
void Geea_Manager_libs::Geea_Manager_Functions_Cheat_StaticInit() {}
long Geea_Manager_libs::Geea_Manager_Functions_Cheat_Init(SCR* scr) { return 0; }
