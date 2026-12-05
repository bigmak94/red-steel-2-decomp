// Script API: SCR tracks (per-script track slots: current function, transition mask, 0x800F0668-0x800F0B84). Whole TU.
#include "LyN/lyn.h"

struct SCR_tt_Function_ {                       // script function record (fields used here)
    long f00;                                   // 0x00
    unsigned long f04;                          // 0x04 copied to SCR_TrackObj::ta[] when a track changes
    char name[0x42];                            // 0x08 name, compared with STD_strcmp
    unsigned short flags4a;                     // 0x4A bit 0x2: resolved by name in the track lists
};

struct SCR_TrackNode {                          // list node at SCR+0x24
    SCR_TrackNode* next;                        // 0x00
    char pad04[0x14];
    SCR_tt_Function_** fns;                     // 0x18
    unsigned long count;                        // 0x1C
    char pad20[0x20];
    unsigned long key;                          // 0x40
};

struct SCR_TrackObj {                           // the SCR the track record points at (only the track part)
    char pad00[0x24];
    SCR_TrackNode* nodes;                       // 0x24
    SCR_tt_Function_* track[5];                 // 0x28 current function per track id
    unsigned long ta[5];                        // 0x3C copy of track[id]->f04
    float tf[5];                                // 0x50 set to 0.0f on change
    unsigned long tb[5];                        // 0x64 cleared on change
    unsigned long tc[5];                        // 0x78 cleared by transition reset
    unsigned long td[5];                        // 0x8C cleared by transition reset
};

struct SCR_TrackRec {                           // 0x238-byte record per script level
    unsigned long idx;                          // 0x00 (lbl_8054DDF0 is the table; this word selects the level)
    SCR_TrackObj* obj;                          // 0x04
    char pad08[0x1C];
    unsigned long cur;                          // 0x24 current track id
    unsigned long mask;                         // 0x28 transition mask
    char pad2C[0x238 - 0x2C];
};

extern "C" long fn_8007E2C0();                  // VM pop (long)
extern "C" void fn_8007E434(long v);            // VM push (long)
int STD_strcmp(const char* a, const char* b);
extern "C" long fn_800F0920();                  // defined after its caller below (out of line in the target)

extern unsigned long* lbl_8054DDF0;             // current-context table (first word = index of the current level)
long SCR_TrackTestTransition_C(long id);       // defined after its caller below, as the target calls it out of line

inline SCR_TrackRec* SCR_CurRec() { return (SCR_TrackRec*)((char*)lbl_8054DDF0 + *lbl_8054DDF0 * 0x238); }

SCR_tt_Function_* SCR_GetTrack(SCR* scr, SCR_tt_Function_* fn, unsigned long key) {
    if (fn == 0) return fn;
    if (!(fn->flags4a & 2)) return fn;
    SCR_TrackNode* n = ((SCR_TrackObj*)scr)->nodes;
    if (key != 0) {
        while (n && n->key != key) n = n->next;
    }
    for (; n; n = n->next) {
        for (unsigned long i = 0; i < n->count; i++) {
            if (STD_strcmp(n->fns[i]->name, fn->name) == 0) return n->fns[i];
        }
    }
    return fn;
}

extern "C" char* fn_800F0758(char* pc) {
    fn_8007E434(SCR_TrackTestTransition_C(fn_8007E2C0()));
    return pc + 4;
}

void SCR_TrackChange_C(long id, SCR_tt_Function_* fn) {
    SCR_TrackRec* r = SCR_CurRec();
    SCR_tt_Function_* f = SCR_GetTrack((SCR*)r->obj, fn, 0);
    r->obj->track[id] = f;
    r->obj->ta[id] = f->f04;
    r->obj->tf[id] = 0.0f;
    r->obj->tb[id] = 0;
}

extern "C" char* fn_800F081C(char* pc) {
    SCR_tt_Function_* fn = (SCR_tt_Function_*)fn_8007E2C0();
    SCR_TrackChange_C(fn_8007E2C0(), fn);
    return pc + 4;
}

void SCR_TrackCurChange_C(SCR_tt_Function_* fn) {
    SCR_TrackRec* r = SCR_CurRec();
    unsigned long idx = r->cur;
    SCR_tt_Function_* f = SCR_GetTrack((SCR*)r->obj, fn, 0);
    r->obj->track[idx] = f;
    r->obj->ta[idx] = f->f04;
    r->obj->tf[idx] = 0.0f;
    r->obj->tb[idx] = 0;
}

extern "C" char* fn_800F08EC(char* pc) {
    SCR_TrackCurChange_C((SCR_tt_Function_*)fn_8007E2C0());
    return pc + 4;
}

extern "C" char* fn_800F0938(char* pc) {
    fn_8007E434(fn_800F0920());
    return pc + 4;
}

SCR_tt_Function_* SCR_TrackCurGet_C() {
    SCR_TrackRec* r = SCR_CurRec();
    return r->obj->track[r->cur];
}

extern "C" char* fn_800F0994(char* pc) {
    fn_8007E434((long)SCR_TrackCurGet_C());
    return pc + 4;
}

SCR_tt_Function_* SCR_TrackGet_C(long id) { return SCR_CurRec()->obj->track[id]; }

extern "C" char* fn_800F09EC(char* pc) {
    fn_8007E434((long)SCR_TrackGet_C(fn_8007E2C0()));
    return pc + 4;
}

void SCR_TrackCurChangeNow_C(SCR_tt_Function_* fn) {
    SCR_TrackRec* r = SCR_CurRec();
    unsigned long idx = r->cur;
    SCR_tt_Function_* f = SCR_GetTrack((SCR*)r->obj, fn, 0);
    r->obj->track[idx] = f;
    r->obj->ta[idx] = f->f04;
}

extern "C" long fn_800F0A8C() {
    SCR_TrackCurChangeNow_C((SCR_tt_Function_*)fn_8007E2C0());
    return 5;
}

void SCR_TrackTransitionReset_C(long id) {
    SCR_TrackRec* r = SCR_CurRec();
    r->obj->tc[id] = 0;
    r->obj->td[id] = 0;
}

extern "C" char* fn_800F0AE8(char* pc) {
    SCR_TrackTransitionReset_C(fn_8007E2C0());
    return pc + 4;
}

void SCR_TrackStop_C(long id) {
    SCR_TrackRec* r = SCR_CurRec();
    r->obj->track[id] = 0;
    r->obj->ta[id] = 0;
}

extern "C" char* fn_800F0B50(char* pc) {
    SCR_TrackStop_C(fn_8007E2C0());
    return pc + 4;
}

long SCR_TrackTestTransition_C(long id) { return id & SCR_CurRec()->mask; }

extern "C" long fn_800F0920() { return SCR_CurRec()->cur; }
