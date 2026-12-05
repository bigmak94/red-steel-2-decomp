// SUB (subtitles) engine functions, 0x801B6388-0x801B6C8C: display mode / time setters, message block lookup,
// line timing, the script-VM registration table (fn_801B66D0) and the SUB script natives 0x801B6A78-0x801B6C48.
// SUB object layout as in SUB_801B5298.cpp: +0x00 mode, +0x04 state, +0x08 time, +0x0C msgs (TOOarray),
// +0x20 curIdx, +0x24 total, +0x28 x28, +0x2C wrap, +0x30 scale.
// fn_801B66D0 registers 16 script natives in lbl_804B2904 under keys 0x0960FFFF + i * 0x10000.
#include "LyN/lyn.h"

extern char lbl_804B2904[0x28];           // script native registry
extern void* lbl_8054DD84;                // universe
extern float lbl_8054F060;                // 0.0f
extern float lbl_8054F080;                // -1.0f: "no end time" sentinel
extern char** lbl_8054DE1C;               // script pointer stack base
extern long lbl_8054DE20;                 // script pointer stack byte offset
extern long lbl_8054DE24;                 // script pointer stack count

class TOOarray {
public:
    void* data;                // +0x00
    long stride;               // +0x04
    long cap;                  // +0x08
    unsigned long count;       // +0x0C
    unsigned long allocCap;    // +0x10
};

struct TXT_tt_TextEval_;
struct MUI_FIREValueButton { long x0; long x4; long x8; };

class SUB {
public:
    class MessageBlock {
    public:
        float start;           // +0x00
        float end;             // +0x04
        long f08;              // +0x08
        unsigned short* text;  // +0x0C
    };

    long mode;                 // +0x00
    long state;                // +0x04
    float time;                // +0x08
    TOOarray msgs;             // +0x0C
    unsigned long curIdx;      // +0x20 (-1 = none)
    float total;               // +0x24
    long x28;                  // +0x28
    long wrap;                 // +0x2C
    float scale;               // +0x30

    long Play();
    long SetText(unsigned short* s);
    MessageBlock* p_GetCurrentMessageBlock();
    MessageBlock* p_GetMessageBlockFromIndex(unsigned long idx);
    unsigned long u32_GetMessageBlockIndexFromTime(float t, unsigned long cur);
    float GetLineStartingTime(unsigned long line);
    float GetLineDuration(unsigned long line);
};

struct SUB_tt_ScriptReg { void* fn; unsigned long key; unsigned long x8; };

inline SUB* SUB_Instance() { return *(SUB**)((char*)lbl_8054DD84 + 0x9cc0); }

extern "C" long fn_8007E2C0();                          // VM pop (long)
extern "C" float fn_8007F238();                         // VM pop (float)
extern "C" void fn_8007E434(long v);                    // VM push (long)
extern "C" void fn_800068C0(const char* fmt, ...);      // error trace
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* fn_80025B18(void* o, unsigned long key, void* payload);
extern "C" void fn_800FED64(TXT_tt_TextEval_* eval, long* wstr, long* ok);
extern "C" long fn_801B5988(SUB* s, float f);
extern "C" long fn_801B5990(SUB* s, TXT_tt_TextEval_* eval);
extern "C" void fn_801B6388(SUB* s, unsigned long flag);
extern "C" void fn_801B63B4(SUB* s, double f);
extern "C" void* fn_801B653C(SUB* s, long line);
extern "C" long fn_801B6698(SUB* s);
extern "C" void fn_801B66C8(SUB* s, float f);
extern "C" void fn_801B66D0(void);
extern "C" char* fn_801B6A78(char* pc);
extern "C" char* fn_801B6AB8(char* pc);
extern "C" long fn_801B6AFC(unsigned short* s);
extern "C" char* fn_801B6B4C(char* pc);
extern "C" char* fn_801B6BF0(char* pc);
extern "C" char* fn_801B6C48(char* pc);
extern "C" char* fn_801B6CC8(char* pc);
extern "C" char* fn_801B6D08(char* pc);
extern "C" char* fn_801B6D44(char* pc);
extern "C" char* fn_801B6DE4(char* pc);
extern "C" char* fn_801B6E18(char* pc);
extern "C" char* fn_801B6E6C(char* pc);
extern "C" char* fn_801B6EB4(char* pc);
extern "C" char* fn_801B6F10(char* pc);
extern "C" char* fn_801B6F68(char* pc);
extern "C" char* fn_801B6FC0(char* pc);
void* COM_Callback_Validate(MUI_FIREValueButton b);

// Pause: state 0 ignores it, otherwise state 2 (flag set) or 1.
extern "C" void fn_801B6388(SUB* s, unsigned long flag) {
    if (s->state == 0) return;
    if (flag != 0) s->state = 2;
    else s->state = 1;
}

// NONMATCHING: 82% frsp of the double argument is emitted before the time store (target stores first)
// SetTime: negative time is an error; otherwise store it and look up the current message block.
extern "C" void fn_801B63B4(SUB* s, double f) {
    if (f < lbl_8054F060) {
        fn_800068C0("[SUB]ERR0002: SetTime : you can't set a negative value for the elapsed time...\n");
        return;
    }
    s->time = f;
    s->curIdx = s->u32_GetMessageBlockIndexFromTime(f, (unsigned long)-1);
}

SUB::MessageBlock* SUB::p_GetCurrentMessageBlock() {
    if (curIdx != (unsigned long)-1) return p_GetMessageBlockFromIndex(curIdx);
    return 0;
}

// NONMATCHING: 92% register scheduling of the best-index and sentinel loads in the loop
// Index of the message block that is playing at time t, searching from cur (or from 0 when cur is -1).
unsigned long SUB::u32_GetMessageBlockIndexFromTime(float t, unsigned long cur) {
    unsigned long count = msgs.count;
    if (count == 0) return (unsigned long)-1;
    unsigned long best = (unsigned long)-1;
    unsigned long i = (cur + 1) ? cur : 0;
    float none = lbl_8054F080;
    for (; i < count; i++) {
        if (t >= GetLineStartingTime(i)) {
            if (none == GetLineDuration(i)) {
                best = i;
            } else {
                float d = GetLineDuration(i);
                if (t > d + GetLineStartingTime(i)) best = (unsigned long)-1;
                else best = i;
            }
        } else {
            break;
        }
    }
    return best;
}

extern "C" void* fn_801B653C(SUB* s, long line) {
    SUB::MessageBlock* mb = s->p_GetMessageBlockFromIndex((unsigned long)line);
    return mb != 0 ? mb->text : 0;
}

// Duration of a line: up to the next line's start when the next start is inside it, otherwise its own end.
float SUB::GetLineDuration(unsigned long line) {
    MessageBlock* mb = p_GetMessageBlockFromIndex(line);
    if (mb != 0) {
        MessageBlock* nx = p_GetMessageBlockFromIndex(line + 1);
        if (nx != 0 && lbl_8054F080 != nx->start && (lbl_8054F080 == mb->end || nx->start < mb->start + mb->end))
            return nx->start - mb->start;
        return mb->end;
    }
    return lbl_8054F080;
}

// Start of a line; a line with no start of its own takes the end of the previous line.
float SUB::GetLineStartingTime(unsigned long line) {
    MessageBlock* mb = p_GetMessageBlockFromIndex(line);
    if (mb != 0) {
        if (lbl_8054F060 == mb->start) {
            MessageBlock* pv = p_GetMessageBlockFromIndex(line - 1);
            if (pv != 0 && lbl_8054F080 != pv->end) return pv->start + pv->end;
        } else {
            return mb->start;
        }
    }
    return lbl_8054F060;
}

extern "C" long fn_801B6698(SUB* s) {
    return s->msgs.count;
}

SUB::MessageBlock* SUB::p_GetMessageBlockFromIndex(unsigned long idx) {
    if (idx < msgs.count) return *(MessageBlock**)((char*)msgs.data + idx * msgs.stride);
    return 0;
}

extern "C" void fn_801B66C8(SUB* s, float f) {
    s->scale = f;
}

// NONMATCHING: 87% each key is built as lis/addis/subi in the target, folded to two instructions here
// Script-VM registry: 16 natives, each stored as {fn, key, 0} and registered under key 0x0960FFFF + i * 0x10000.
extern "C" void fn_801B66D0(void) {
    SUB_tt_ScriptReg r0;
    SUB_tt_ScriptReg r1;
    SUB_tt_ScriptReg r2;
    SUB_tt_ScriptReg r3;
    SUB_tt_ScriptReg r4;
    SUB_tt_ScriptReg r5;
    SUB_tt_ScriptReg r6;
    SUB_tt_ScriptReg r7;
    SUB_tt_ScriptReg r8;
    SUB_tt_ScriptReg r9;
    SUB_tt_ScriptReg r10;
    SUB_tt_ScriptReg r11;
    SUB_tt_ScriptReg r12;
    SUB_tt_ScriptReg r13;
    SUB_tt_ScriptReg r14;
    SUB_tt_ScriptReg r15;
    memset(&r0, 0, 12);
    r0.fn = (void*)fn_801B6A78;
    r0.key = (0x0960 << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r0.key, &r0);
    memset(&r1, 0, 12);
    r1.fn = (void*)fn_801B6AB8;
    r1.key = (0x0961 << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r1.key, &r1);
    memset(&r2, 0, 12);
    r2.fn = (void*)fn_801B6B4C;
    r2.key = (0x0962 << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r2.key, &r2);
    memset(&r3, 0, 12);
    r3.fn = (void*)fn_801B6BF0;
    r3.key = (0x0963 << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r3.key, &r3);
    memset(&r4, 0, 12);
    r4.fn = (void*)fn_801B6C48;
    r4.key = (0x0964 << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r4.key, &r4);
    memset(&r5, 0, 12);
    r5.fn = (void*)COM_Callback_Validate;
    r5.key = (0x0965 << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r5.key, &r5);
    memset(&r6, 0, 12);
    r6.fn = (void*)fn_801B6D08;
    r6.key = (0x0966 << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r6.key, &r6);
    memset(&r7, 0, 12);
    r7.fn = (void*)fn_801B6CC8;
    r7.key = (0x0967 << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r7.key, &r7);
    memset(&r8, 0, 12);
    r8.fn = (void*)fn_801B6D44;
    r8.key = (0x0968 << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r8.key, &r8);
    memset(&r9, 0, 12);
    r9.fn = (void*)fn_801B6DE4;
    r9.key = (0x0969 << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r9.key, &r9);
    memset(&r10, 0, 12);
    r10.fn = (void*)fn_801B6E18;
    r10.key = (0x096A << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r10.key, &r10);
    memset(&r11, 0, 12);
    r11.fn = (void*)fn_801B6E6C;
    r11.key = (0x096B << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r11.key, &r11);
    memset(&r12, 0, 12);
    r12.fn = (void*)fn_801B6F10;
    r12.key = (0x096C << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r12.key, &r12);
    memset(&r13, 0, 12);
    r13.fn = (void*)fn_801B6EB4;
    r13.key = (0x096D << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r13.key, &r13);
    memset(&r14, 0, 12);
    r14.fn = (void*)fn_801B6F68;
    r14.key = (0x096E << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r14.key, &r14);
    memset(&r15, 0, 12);
    r15.fn = (void*)fn_801B6FC0;
    r15.key = (0x096F << 16) + 0x10000 - 1;
    fn_80025B18(lbl_804B2904, r15.key, &r15);
}


extern "C" char* fn_801B6A78(char* pc) {
    fn_8007E434(SUB_Instance()->Play());
    return pc + 4;
}

extern "C" char* fn_801B6AB8(char* pc) {
    float f = fn_8007F238();
    fn_8007E434(fn_801B5988(SUB_Instance(), f));
    return pc + 4;
}

extern "C" char* fn_801B6B4C(char* pc) {
    fn_8007E434(fn_801B6AFC((unsigned short*)fn_8007E2C0()));
    return pc + 4;
}

extern "C" long fn_801B6AFC(unsigned short* s) {
    if (s != 0) return SUB_Instance()->SetText(s);
    fn_800068C0("[SUB]ERR1002: Bad wstring given in parameter to the script function SUB_SetTextWstring\n");
    return 0;
}

long SUB_SetTextTXT_C(TXT_tt_TextEval_* eval) {
    long wstr;
    long ok;
    fn_800FED64(eval, &wstr, &ok);
    if (ok != 0) return fn_801B5990(SUB_Instance(), eval);
    fn_800068C0("[SUB]ERR1001: Bad TXT given in parameter to the script function SUB_SetTextTXT\n");
    return 0;
}

extern "C" char* fn_801B6BF0(char* pc) {
    lbl_8054DE20 -= 8;
    TXT_tt_TextEval_* eval = (TXT_tt_TextEval_*)lbl_8054DE1C[--lbl_8054DE24];
    fn_8007E434(SUB_SetTextTXT_C(eval));
    return pc + 4;
}

extern "C" char* fn_801B6C48(char* pc) {
    long v = fn_8007E2C0();
    fn_801B6388(SUB_Instance(), (unsigned long)v);
    return pc + 4;
}
