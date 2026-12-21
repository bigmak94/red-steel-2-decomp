// IO (input) pad-slot state layer, 0x80029728-0x80029ED0 (part of a larger TU).
// Pad slot (stride 0x1580, base = lbl_8054DBF0): +0x08 device handle, +0x188 state set by fn_80029728,
// +0x18C/+0x190 flag and its saved copy, +0x194 / +0x195 byte flags, +0x198 mode (0..5), +0x19C state
// (4 or 5 = active), +0x10AC timer state (2 = armed, see fn_80029838), +0x10A8 float timer deadline,
// +0x1518 / +0x1519 byte flags, +0x1580 per-slot stride.
// Every wrapper first maps the pad id through fn_80028A94 (valid when the slot is usable).
#include "LyN/lyn.h"

extern char* lbl_8054DBF0;                          // base of the pad-slot array (4-byte pointer, sda21)
extern void (*lbl_8054DBF8)(long, long);            // callback run by fn_80029728 (set by fn_80029984)
extern void (*lbl_8054DBFC)(long, long);            // callback run by fn_80029884 (set by fn_8002998C)
extern long lbl_8054EAA8;                           // nesting count of fn_80029AEC
extern char lbl_8052F9E8[];                         // lock object for fn_80029AEC

extern "C" long fn_80028A94(long* pad);             // pad id -> slot index, returns valid
extern "C" float fn_800279B0();                     // real-time clock, returns float
extern "C" void fn_802DDB30(long handle, void* cb);
extern "C" void fn_8036ABE0(long handle);
extern "C" void fn_80027EA0(char* s);
extern "C" void fn_8002772C(long pad, long idx);
extern "C" void fn_80027DAC(char* s);
extern "C" void fn_80027E18(char* s, long mode);
extern "C" long fn_80027C64(char* s);
extern "C" long fn_80027EF4(char* s);
extern "C" void fn_80027E60(char* s, unsigned char v);
extern "C" void fn_80027F60(char* s, MTH_tt_Vector3* out);
extern "C" void fn_80027FC0(char* s, MTH_tt_Vector3* out);
extern "C" void fn_8001594C(MTH_tt_Vector3* v);     // zero / default vector (unnamed)
extern "C" void fn_80024D20(void* lock);
extern "C" void fn_80024D24(void* lock);
extern "C" void fn_80029838(char* s);
extern "C" void fn_80029884(long pad, long event);

inline char* IO_Slot(long pad) { return lbl_8054DBF0 + pad * 0x1580; }
inline long& IO_SlotL(char* p, long off) { return *(long*)(p + off); }
inline float& IO_SlotF(char* p, long off) { return *(float*)(p + off); }
inline unsigned char& IO_SlotB(char* p, long off) { return *(unsigned char*)(p + off); }

// Pad-slot reset: pad index -1 tears the slot down, index 0 re-arms it; then the state is set to 3 and
// the registered callback (lbl_8054DBF8) is run.
extern "C" void fn_80029728(long pad, long idx) {
    if (idx == -1) {
        char* s = IO_Slot(pad);
        fn_802DDB30(IO_SlotL(s, 0x08), 0);
        if (IO_SlotB(s, 0x1519) != 0 || IO_SlotB(s, 0x1518) != 0) fn_8036ABE0(IO_SlotL(s, 0x08));
        s = IO_Slot(pad);
        if (IO_SlotL(s, 0x10ac) != 0) IO_SlotL(s, 0x10ac) = 0;
        fn_80027EA0(IO_Slot(pad));
    }
    if (idx == 0) {
        if (IO_SlotL(IO_Slot(pad), 0x10ac) != 1) fn_80029838(IO_Slot(pad));
        fn_80027EA0(IO_Slot(pad));
        fn_802DDB30(pad, (void*)fn_80029884);
    }
    fn_8002772C(pad, idx);
    IO_SlotL(IO_Slot(pad), 0x188) = 3;
    if (lbl_8054DBF8 != 0) lbl_8054DBF8(pad, idx);
}

// Re-arms the timer of a slot: the deadline is the real time plus 0.6 s, kept as the later of the two.
extern "C" void fn_80029838(char* s) {
    float t = 0.6f + fn_800279B0();
    if (IO_SlotF(s, 0x10a8) < t) IO_SlotF(s, 0x10a8) = t;
    IO_SlotL(s, 0x10ac) = 2;
}

// Handles a device state change event (0xFD / 0 are special, 1, 5, 6 map to states 2, 4, 5).
extern "C" void fn_80029884(long pad, long event) {
    long off;
    char* s;
    long mode;
    switch (event) {
    case 1: mode = 2; break;
    case 5: mode = 4; break;
    case 6: mode = 5; break;
    case 0: mode = 0; break;
    default: mode = 1; break;
    }
    off = pad * 0x1580;
    s = lbl_8054DBF0 + off;
    long st = IO_SlotL(s, 0x19c);
    if (st == 4 || st == 5) {
        if (mode != 4 && mode != 5) {
            fn_8036ABE0(IO_SlotL(s, 0x08));
            IO_SlotL(s, 0x198) = 0;
            fn_80027EA0(s);
        }
    }
    IO_SlotL(s, 0x19c) = mode;
    if (event != 0xfd && event != 0 && IO_SlotL(lbl_8054DBF0 + off, 0x10ac) == 2) fn_80029838(lbl_8054DBF0 + off);
    if (lbl_8054DBFC != 0) lbl_8054DBFC(pad, event);
}

extern "C" void fn_80029984(void (*cb)(long, long)) { lbl_8054DBF8 = cb; }

extern "C" void fn_8002998C(void (*cb)(long, long)) { lbl_8054DBFC = cb; }

extern "C" void fn_80029994(long pad, unsigned long value) {
    long p = pad;
    if (fn_80028A94(&p)) IO_SlotB(IO_Slot(p), 0x194) = (unsigned char)value;
}

extern "C" void fn_800299E8(long pad, unsigned long value) {
    long p = pad;
    if (fn_80028A94(&p)) IO_SlotB(IO_Slot(p), 0x195) = (unsigned char)value;
}

extern "C" void fn_80029A3C(long pad, unsigned long value) {
    long p = pad;
    if (fn_80028A94(&p) && value <= 5) IO_SlotL(IO_Slot(p), 0x198) = value;
}

// NONMATCHING: 97.7% register numbering of the slot index / base / flag temporaries (logic verified)
extern "C" void fn_80029A94(long pad, long value) {
    long p = pad;
    if (fn_80028A94(&p)) IO_SlotL(IO_Slot(p), 0x18c) = (value != 0);
}

// Takes the lock, adjusts the nesting count (on == 0 increments, otherwise decrements down to 0), releases.
extern "C" void fn_80029AEC(long on) {
    fn_80024D20(lbl_8052F9E8);
    if (on == 0) lbl_8054EAA8 = lbl_8054EAA8 + 1;
    else if (*(volatile long*)&lbl_8054EAA8 != 0) lbl_8054EAA8 = lbl_8054EAA8 - 1;
    fn_80024D24(lbl_8052F9E8);
}

// Finds the first slot with byte +0x196 set; stores its index and returns 1, else 0.
extern "C" long fn_80029B5C(long* out) {
    for (long i = 0; i < 4; i++) {
        if (IO_SlotB(IO_Slot(i), 0x196) != 0) {
            *out = i;
            return 1;
        }
    }
    return 0;
}

// Finds the first slot with a non-zero long at +0x1A0; stores its index and returns that value, else 0.
extern "C" long fn_80029BA0(long* out) {
    for (long i = 0; i < 4; i++) {
        long v = IO_SlotL(IO_Slot(i), 0x1a0);
        if (v != 0) {
            *out = i;
            return v;
        }
    }
    return 0;
}

// Shifts the flag of every slot: +0x190 = old +0x18C, +0x18C = (flag != 0), then refreshes the slot.
// NONMATCHING: 98.4% register numbering of the slot pointer / flag temporaries in the loop body (logic verified)
extern "C" void fn_80029BE4(long flag) {
    for (long i = 0; i < 4; i++) {
        char* s = IO_Slot(i);
        IO_SlotL(s, 0x190) = IO_SlotL(s, 0x18c);
        IO_SlotL(IO_Slot(i), 0x18c) = (flag != 0);
        fn_80027DAC(IO_Slot(i));
    }
}

// Copies +0x190 back to +0x18C for every slot.
extern "C" void fn_80029C54() {
    for (long i = 0; i < 4; i++) {
        char* s = IO_Slot(i);
        IO_SlotL(s, 0x18c) = IO_SlotL(s, 0x190);
    }
}

extern "C" void fn_80029C7C(long pad, long mode) { fn_80027E18(IO_Slot(pad), mode); }

extern "C" void fn_80029C8C(long pad, long flag) {
    char* s = IO_Slot(pad);
    if (flag == 1) IO_SlotB(s, 0x1518) = 1;
}

extern "C" unsigned char fn_80029CAC(long pad) { return IO_SlotB(IO_Slot(pad), 0x194); }

extern "C" long fn_80029CC0(long pad) { return IO_SlotL(IO_Slot(pad), 0x198); }

extern "C" long fn_80029CD4(long pad) { return fn_80027C64(IO_Slot(pad)); }

extern "C" void fn_80029CE4(long pad, unsigned long value) {
    long p = pad;
    if (fn_80028A94(&p)) fn_80027E60(IO_Slot(p), (unsigned char)value);
}

extern "C" void fn_80029D38(long pad) {
    long p = pad;
    if (fn_80028A94(&p)) {
        char* s = IO_Slot(p);
        fn_8036ABE0(IO_SlotL(s, 0x08));
        IO_SlotL(s, 0x198) = 0;
        fn_80027EA0(s);
    }
}

extern "C" long fn_80029D98(long pad) {
    long p = pad;
    if (fn_80028A94(&p)) return (unsigned char)fn_80027EF4(IO_Slot(p));
    return 0;
}

// Active slots (state 4 or 5) write their vector through fn_80027F60, others get the default vector.
// (goto form: the original places the default-vector block before the active block, tested with two compares.)
extern "C" void fn_80029DE8(long pad, MTH_tt_Vector3* out) {
    long p = pad;
    char* s;
    long st;
    if (!fn_80028A94(&p)) goto FB;
    s = IO_Slot(p);
    st = IO_SlotL(s, 0x19c);
    if (st == 4) goto ACT;
    if (st == 5) goto ACT;
FB:
    fn_8001594C(out);
    return;
ACT:
    fn_80027F60(s, out);
}

// Same as fn_80029DE8 with the other vector accessor (fn_80027FC0).
extern "C" void fn_80029E5C(long pad, MTH_tt_Vector3* out) {
    long p = pad;
    char* s;
    long st;
    if (!fn_80028A94(&p)) goto FB;
    s = IO_Slot(p);
    st = IO_SlotL(s, 0x19c);
    if (st == 4) goto ACT;
    if (st == 5) goto ACT;
FB:
    fn_8001594C(out);
    return;
ACT:
    fn_80027FC0(s, out);
}
