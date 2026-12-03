#include "ai2cpp/interfaces.h"

struct S_Message { SCR_tt_StringID_ id; long arg; };

void* SCR_go_GetNativeObject(SCR* scr);
long SCR_ObjMe_C();
char* SCR_go_GetUniverseInit();
void DBG_TraceString_C(SCR* scr, long lvl, char* s);
void DBG_TraceStringID_C(SCR* scr, long lvl, SCR_tt_StringID_& id);
void DBG_TraceObj_C(SCR* scr, long lvl, OBJ* o);
void DBG_TraceInt_C(SCR* scr, long lvl, long v);
void DBG_TraceEOL_C(SCR* scr, long lvl);
void DBG_TraceColorSet_C(long c);

class RS2_MsgManager_libs { public: void MsgManager_AddMsg(object o, SCR_tt_StringID_ id, long n); void MsgManager_CheckMessages(object o, SCR_tt_StringID_* ids, long n); };
struct ObjFromHandle : object { ObjFromHandle(long h) { m_handle = (void*)h; } };
inline object ObjMe() { return ObjFromHandle(SCR_ObjMe_C()); }

// NONMATCHING: 99.6% stw order of the 8-byte StringID copy is reversed
void Message_LIB::MSGLIB_SendMessage(S_Message msg) {
    SCR2CPP_Context ctx(m_scr);
    SCR_tt_StringID_ copy = msg.id;
    ((RS2_MsgManager_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e9c)))->MsgManager_AddMsg(ObjMe(), copy, msg.arg);
}

void Message_LIB::MSGLIB_ParseMessage(SCR_tt_StringID_ id, long arg) {
    SCR2CPP_Context ctx(m_scr);
}

// Debug strings: one blob with the literals at their original offsets (0x0, 0x18, 0x28, 0x40).
static const char lbl_1_rodata_8B28[] =
    "[Reception] Message \0\0\0\0"
    " received by \0\0\0"
    "Accepted : Do Action \0\0\0"
    "Ignored (already read) : Won't do Action ";

// NONMATCHING: 99.2% one `addi r5, r30, 0` (zero offset) emitted as `mr`
void Message_LIB::MSGLIB_DebugReception(object from, SCR_tt_StringID_ id, long a, long b) {
    char* sb = (char*)lbl_1_rodata_8B28;
    SCR2CPP_Context ctx(m_scr);
    DBG_TraceString_C(m_scr, 6, sb + 0);
    DBG_TraceStringID_C(m_scr, 6, id);
    DBG_TraceString_C(m_scr, 6, sb + 0x18);
    DBG_TraceObj_C(m_scr, 6, (OBJ*)from.m_handle);
    if (b != 0) {
        DBG_TraceColorSet_C(0xAB0000 - 0x1156);
        DBG_TraceString_C(m_scr, 6, sb + 0x28);
        DBG_TraceInt_C(m_scr, 6, a);
    } else {
        DBG_TraceColorSet_C(0xAB0000 - 0x5512);
        DBG_TraceString_C(m_scr, 6, sb + 0x40);
        DBG_TraceInt_C(m_scr, 6, a);
    }
    DBG_TraceEOL_C(m_scr, 6);
    DBG_TraceColorSet_C(0);
}

void Message_LIB::MSGLIB_RegisterMe() {
    SCR2CPP_Context ctx(m_scr);
}

void Message_LIB::MSGLIB_DoAction(long action) {
    SCR2CPP_Context ctx(m_scr);
}

void Message_LIB::MSGLIB_FlagMessageNotFound(SCR_tt_StringID_ id) {
    SCR2CPP_Context ctx(m_scr);
}

long Message_LIB::MSGLIB_IsValidID(SCR_tt_StringID_ id) {
    SCR2CPP_Context ctx(m_scr);
    long r = 0;
    if (id.id != 0 || id.id2 != 0) {
        r = 1;
    }
    return r;
}

void Message_LIB::MSGLIB_CheckMessages(object o, SCR_tt_StringID_* ids, long n) {
    SCR2CPP_Context ctx(m_scr);
    ((RS2_MsgManager_libs*)SCR_go_GetNativeObject(*(SCR**)(SCR_go_GetUniverseInit() + 0x13e9c)))->MsgManager_CheckMessages(o, ids, n);
}

Message_LIB::Message_LIB() {}

Message_LIB::~Message_LIB() {}

void Message_LIB::StaticInit() {}

void Message_LIB::Init(SCR* scr) {
    m_scr = scr;
    m_obj = SCR_go_GetObject(scr);
}
