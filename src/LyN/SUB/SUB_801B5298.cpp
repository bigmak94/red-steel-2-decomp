// SUB (subtitles) engine functions, 0x801B5298-0x801B6388.
// SUB object: +0x00 display mode (0 RENDER2D: ASCII-filtered text to the ViD callback, debug only; 1 not
// implemented; 2 wide text to the ViD callback; 3 STDOUT via OSReport, debug only), +0x04 state (1 = playing), +0x08 time (ms),
// +0x0C message array (TOOarray: data +0x0C, stride +0x10, cap +0x14, count +0x18, allocCap +0x1C),
// +0x20 current index (-1 = none), +0x24 total duration (ms), +0x28 owner flag, +0x2C wrap flag (SplitText on),
// +0x30 duration of one split piece (ms).
// MessageBlock (16 bytes, heap lbl_804A807C): +0x00 start (ms), +0x04 end (ms, -1 = use the total), +0x0C wide text.
// Time markup "[start,ms-end,ms]" is parsed in ms (seconds * 1000 + the fraction scaled to ms).
// ViD callback id 0x1EFFFF carries a 0x8C-byte record: +0x00 code (0 text, 1 hide, 2 hide-all), +0x04 text,
// +0x14 start, +0x18 end.
#include "LyN/lyn.h"

extern char lbl_804A807C[0x480];          // heap manager
extern void* lbl_8054DD84;                // universe
extern void* lbl_8054E128;                // display sink (fn_80272450 / fn_802724AC / fn_802728C0)
extern float lbl_8054F060;                // 0.0f
extern float lbl_8054F080;                // -1.0f: "no end time" sentinel
extern float lbl_8054F8F8;                // 1000.0f: seconds -> ms

class TOOarray {
public:
    void* data;                // +0x00
    long stride;               // +0x04
    long cap;                  // +0x08
    unsigned long count;       // +0x0C
    unsigned long allocCap;    // +0x10
};

struct TXT_tt_TextEval_;

class TXT {
public:
    static unsigned short* pwz_EvalToWString(TXT_tt_TextEval_* eval);
};

class ViD {
public:
    void CallCallback(unsigned long id, void* data);
};

extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" void fn_80025028(TOOarray* a);
extern "C" void fn_80025094(TOOarray* a, long stride, long cap, long dyn);
extern "C" void fn_80025120(TOOarray* a);
extern "C" void fn_80025044(TOOarray* a, long idx);
extern "C" void fn_80025170(TOOarray* a);
extern "C" long fn_80025230(TOOarray* a, void* elem);
extern "C" unsigned long fn_8003C100(const unsigned short* s);                    // wcslen
extern "C" void fn_8003C134(char* dst, const char* src);                          // strcpy
extern "C" int fn_8003C908(char* buf, unsigned long size, const char* fmt, ...);  // snprintf-like
extern "C" void fn_800D196C(const char* fmt, ...);                                // error report
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void* memset_generic(void* p, int c, unsigned long n);
extern "C" void OSReport(const char* fmt, ...);
extern "C" long fn_80272450(void* p);
extern "C" long fn_802724AC(void* p);
extern "C" float fn_802728C0(void* p);
extern "C" double fn_802B845C(double x, float y);                                 // pow(x, y)
void STD_wcsncpy(unsigned short* d, const unsigned short* s, unsigned long n);

class SUB {
public:
    struct SUB_tt_TimeMarkup { float start; float end; };
    class MessageBlock {
    public:
        float start;           // +0x00
        float end;             // +0x04
        long f08;              // +0x08
        unsigned short* text;  // +0x0C
        MessageBlock();
        ~MessageBlock();
        void SetText(unsigned short* s, unsigned long len);
        void* operator new(unsigned long n) { return fn_8001CBD8(lbl_804A807C, n); }
        void operator delete(void* p) { fn_800403C4(lbl_804A807C, p); }
    };

    long mode;                 // +0x00
    long state;                // +0x04
    float time;                // +0x08
    TOOarray msgs;             // +0x0C
    long curIdx;               // +0x20
    float total;               // +0x24
    long x28;                  // +0x28
    long wrap;                 // +0x2C
    float scale;               // +0x30

    void Clear();
    void Tick(float dt);
    void Render();
    void HideDisplay(unsigned long flag);
    void Stop();
    long Play();
    long SetText(unsigned short* s);
    long SplitText(MessageBlock* mb, TOOarray& out);
    unsigned long u32_GetMessageBlockIndexFromTime(float t, unsigned long cur);
    MessageBlock* p_GetCurrentMessageBlock();
    unsigned short* SkipEmptySpaces(unsigned short* p);
    unsigned short* ParseTimeMarkup(unsigned short* p, SUB_tt_TimeMarkup& out);
};

unsigned long u32_WstrToU32(unsigned short*& p, unsigned long maxDigits, unsigned long& out);

struct SUBRec {
    long code;                 // +0x00
    unsigned short* text;      // +0x04
    char pad08[0x0c];
    float start;               // +0x14
    float end;                 // +0x18
    char rest[0x8c - 0x1c];
};

extern "C" void fn_801B5298(SUB* s) {
    s->Clear();
    s->Stop();
    s->x28 = 0;
    s->total = 1000.0f;
}

void SUB::Clear() {
    for (unsigned long i = 0; i < msgs.count; ++i) {
        MessageBlock* m = *(MessageBlock**)((char*)msgs.data + i * msgs.stride);
        delete m;
    }
    fn_80025170(&msgs);
}

SUB::MessageBlock::~MessageBlock() {
    if (text != 0) fn_800403C4(lbl_804A807C, text);
}

void SUB::Tick(float dt) {
    if (state != 1) return;
    if (x28 == 0 || lbl_8054E128 == 0 || (fn_80272450(lbl_8054E128) == 0 && fn_802724AC(lbl_8054E128) == 0)) {
        time = lbl_8054F8F8 * dt + time;
    } else {
        time = lbl_8054F8F8 * fn_802728C0(lbl_8054E128);
    }
    if (time >= total) {
        Stop();
        return;
    }
    unsigned long old = curIdx;
    curIdx = u32_GetMessageBlockIndexFromTime(time, old);
    if (old != (unsigned long)curIdx && (unsigned long)curIdx == 0xFFFFFFFF && state == 1) {
        HideDisplay(0);
    }
    long refresh, redraw;
    refresh = 1;
    if (old == (unsigned long)curIdx) {
        unsigned long m = mode;
        redraw = 1;
        if (m <= 3 && ((1 << m) & 0xd) != 0) redraw = 0;
        if (redraw == 0) refresh = 0;
    }
    if (refresh != 0) Render();
}

void SUB::Render() {
    unsigned short* wbuf;
    MessageBlock* mb;
    unsigned short* text;
    unsigned long cnt;
    if (state == 0 || (unsigned long)curIdx == 0xFFFFFFFF) return;
    if (mode == 3) {
        char buf[0x400];
        char out[0x400];
        mb = p_GetCurrentMessageBlock();
        memset(buf, 0, 0x400);
        text = mb->text;
        if (text == 0) {
            fn_8003C134(buf, "[SUB] Invalid Text");
        } else {
            unsigned long len = fn_8003C100(text);
            unsigned long i = 0;
            while (i < 0x3ff && i < len) {
                buf[i] = (char)text[i];
                i++;
            }
        }
        float end;
        if (-1.0f != mb->end) end = mb->end;
        else end = total;
        fn_8003C908(out, 0x400, "[SUB][%2.3f-%2.3f] %s\n", mb->start, end, buf);
        out[0x3ff] = 0;
        OSReport(out);
    } else if (mode == 2) {
        SUBRec rec;
        memset_generic(&rec, 0, 0x8c);
        mb = p_GetCurrentMessageBlock();
        rec.code = 0;
        rec.text = mb->text;
        rec.start = mb->start;
        rec.end = (-1.0f != mb->end) ? mb->end : total;
        ((ViD*)lbl_8054DD84)->CallCallback(0x1EFFFF, &rec);
    } else if (mode == 0) {
        SUBRec rec;
        memset_generic(&rec, 0, 0x8c);
        mb = p_GetCurrentMessageBlock();
        text = mb->text;
        cnt = fn_8003C100(text) + 1;
        wbuf = (unsigned short*)fn_8001CBD8(lbl_804A807C, cnt * 2);
        STD_wcsncpy(wbuf, text, cnt);
        for (unsigned long k = 0; k < cnt - 1; ++k) {
            signed char c = (signed char)wbuf[k];
            if ((unsigned char)(c - 0x61) <= 0x19) continue;
            if ((unsigned char)(c - 0x41) <= 0x19) continue;
            if ((unsigned char)(c - 0x30) <= 0x09) continue;
            if (c == '_') continue;
            if (c == 0x0a || c == 0x0d || c == 0x20 || c == 0x09) {
                wbuf[k] = 0x5f;
                continue;
            }
            if ((unsigned long)(c - 0x27) <= 2) continue;
            if (c == ',' || c == '!' || c == '?' || c == ':') continue;
            wbuf[k] = 0x5f;
        }
        rec.code = 0;
        rec.text = wbuf;
        rec.start = mb->start;
        rec.end = (-1.0f != mb->end) ? mb->end : total;
        ((ViD*)lbl_8054DD84)->CallCallback(0x1EFFFF, &rec);
        fn_800403C4(lbl_804A807C, wbuf);
    }
}

void SUB::HideDisplay(unsigned long flag) {
    if (mode == 2) {
        SUBRec rec;
        memset_generic(&rec, 0, 0x8c);
        rec.code = 1;
        rec.start = time;
        rec.end = lbl_8054F060;
        ((ViD*)lbl_8054DD84)->CallCallback(0x1EFFFF, &rec);
    }
    if (flag != 0) {
        SUBRec rec;
        memset_generic(&rec, 0, 0x8c);
        rec.code = 2;
        rec.start = time;
        rec.end = lbl_8054F060;
        ((ViD*)lbl_8054DD84)->CallCallback(0x1EFFFF, &rec);
    }
}

// 0x801B58BC: the symbol transferred from R4 is BAS_TraceWarningOnce(...), but the code is SUB::SetDisplayMode(long):
// it stores the mode and prints the debug-only warning of modes 0 / 3 / 1 through fn_80175DB4 (the real
// BAS_TraceWarningOnce, empty in release). Written extern "C" with the mangled name as plain symbol.
extern "C" void fn_80175DB4(const char* fmt, ...);
#pragma push
#pragma pool_data on
extern "C" void BAS_TraceWarningOnce__Fe(SUB* s, long mode) {
    s->mode = mode;
    if (mode == 0) {
        fn_80175DB4("[SUB]WAR1050: the display mode RENDER2D is for DEBUG only. It does not support the UNICODE\n");
    } else if (mode == 3) {
        fn_80175DB4("[SUB]WAR1051: this display mode STDOUT is for DEBUG only. It only sends the strings into the console's output\n");
    } else if (mode == 1) {
        fn_80175DB4("[SUB] WAR2020: Display mode not implemented yet !\n");
    }
}
#pragma pop

void SUB::Stop() {
    if (state == 1) HideDisplay(1);
    state = 0;
    time = 0.0f;
    curIdx = -1;
}

long SUB::Play() {
    if (msgs.count != 0) {
        curIdx = 0;
        state = 1;
        return 1;
    }
    return 0;
}

extern "C" long fn_801B5988(SUB* s, float f) {
    s->total = f;
    return s->Play();
}

extern "C" void fn_801B5990(SUB* s, TXT_tt_TextEval_* eval) {
    s->SetText(TXT::pwz_EvalToWString(eval));
}

long SUB::SetText(unsigned short* s) {
    Clear();
    if (s == 0) {
        fn_800D196C("[SUB]ERR0001: null string given in parameter\n");
        return 0;
    }
    MessageBlock* cur = 0;
    s = SkipEmptySpaces(s);
    SUB_tt_TimeMarkup markup;
    unsigned short* mkp = ParseTimeMarkup(s, markup);
    while (s != 0 && *s != 0) {
        while (*s == ' ' || *s == '\n') s++;
        MessageBlock* blk = new MessageBlock;
        cur = blk;
        SUB_tt_TimeMarkup tm;
        tm.start = markup.start;
        tm.end = markup.end;
        if (mkp == 0) {
            blk->SetText(s, fn_8003C100(s) + 1);
            cur->end = -1.0f;
            cur->start = 0.0f;
        } else {
            bool scanned = (mkp == s);
            if (scanned) {
                while (*s != 0 && *s != 0x5d) s++;
                s = SkipEmptySpaces(s + 1);
            }
            if (*s == 0) {
                delete cur;
                if (msgs.count != 0) {
                    cur = *(MessageBlock**)((char*)msgs.data + (msgs.count - 1) * msgs.stride);
                } else {
                    cur = 0;
                }
                break;
            }
            if (!scanned) {
                tm.end = -1.0f;
                tm.start = 0.0f;
            }
            mkp = ParseTimeMarkup(s, markup);
            cur->SetText(s, ((mkp != 0) ? (unsigned long)(mkp - s) : fn_8003C100(s)) + 1);
            MessageBlock* c = cur;
            c->start = tm.start;
            c->end = tm.end;
        }
        {
            TOOarray local;
            unsigned long i;
            fn_80025028(&local);
            MessageBlock* last = 0;
            fn_80025094(&local, 4, 3, 1);
            if (wrap != 0 && SplitText(cur, local) != 0) {
                for (i = 0; i < local.count; ++i) {
                    MessageBlock* elem = *(MessageBlock**)((char*)local.data + i * local.stride);
                    fn_80025230(&msgs, &elem);
                    last = elem;
                }
                delete cur;
                cur = last;
            } else {
                fn_80025230(&msgs, &cur);
            }
            fn_80025170(&local);
            fn_80025120(&local);
            s = mkp;
            fn_80025044(&local, -1);
        }
    }
    if (cur != 0) {
        total = cur->start + cur->end;
    }
    return 1;
}

SUB::MessageBlock::MessageBlock() {
    float z = lbl_8054F060;
    start = z;
    end = z;
    f08 = 0;
    text = 0;
}

void SUB::MessageBlock::SetText(unsigned short* s, unsigned long len) {
    if (text != 0) {
        fn_800403C4(lbl_804A807C, text);
        text = 0;
    }
    if (s != 0) {
        text = (unsigned short*)fn_8001CBD8(lbl_804A807C, len * 2);
        STD_wcsncpy(text, s, len);
    } else {
        text = 0;
    }
}

long SUB::SplitText(MessageBlock* mb, TOOarray& out) {
    unsigned short* cur = mb->text;
    float acc;
    float t = mb->start;
    unsigned short* brk;
    unsigned short* seg;
    acc = 0.0f;
    brk = cur;
    seg = cur;
    unsigned long chars = 0;
    unsigned long lines = 0;
    unsigned long col = 0;
    unsigned long pieces = 0;
    MessageBlock* prev = 0;
    unsigned long maxChars = 0x78;
    while (cur != 0 && *cur != 0) {
        if (chars == maxChars || lines == 3) {
            if (prev != 0) {
                prev->start = t;
                prev->end = scale;
                t += scale;
                acc += scale;
            }
            MessageBlock* piece = new MessageBlock;
            if (seg != brk) {
                piece->SetText(seg, (brk - seg) + 1);
                cur = brk + 1;
                seg = cur;
            } else {
                piece->SetText(seg, 0x78);
                seg = cur;
                brk = cur;
            }
            fn_80025230(&out, &piece);
            prev = piece;
            pieces++;
            chars = 0;
            lines = 0;
            col = 0;
            continue;
        }
        col++;
        if (*cur == 0x20) {
            brk = cur;
        } else if (*cur == 0x0a) {
            brk = cur;
            lines++;
            col = 0;
        }
        if (col == 0x28) {
            col = 0;
            lines++;
        }
        chars++;
        cur++;
    }
    if (prev != 0) {
        prev->start = t;
        prev->end = scale;
        t += scale;
        if (fn_8003C100(seg) != 0) {
            MessageBlock* blk = new MessageBlock;
            MessageBlock* last = blk;
            blk->SetText(seg, fn_8003C100(seg) + 1);
            pieces++;
            last->start = t;
            last->end = scale * ((float)chars / (float)maxChars);
            if (last->end < 2000.0f) last->end = 2000.0f;
            fn_80025230(&out, &last);
            total = total + prev->end;
        }
    }
    return pieces != 0;
}

unsigned short* SUB::SkipEmptySpaces(unsigned short* p) {
    while (p != 0 && ((long)*p == 0x20 || (long)*p == 0x0a || *p == 0x0d) && (long)*p != 0) p++;
    return p;
}

unsigned long u32_WstrToU32(unsigned short*& p, unsigned long maxDigits, unsigned long& out) {
    out = 0;
    unsigned long n = 0;
    while (p != 0 && n < maxDigits && (char)*p >= '0' && (char)*p <= '9') {
        out = (char)*p - '0' + out * 10;
        n++;
        p++;
    }
    return n;
}

unsigned short* SUB::ParseTimeMarkup(unsigned short* str, SUB_tt_TimeMarkup& out) {
    unsigned short* p = str;
    unsigned long sec;
    unsigned long frac;
    unsigned long sec2;
    unsigned long frac2;
    float fstart;
    float fend;
    while (p != 0 && *p != 0) {
        if (*p == 0x5b) {
            unsigned short* start = p;
            unsigned long n;
            fstart = 0.0f;
            fend = 0.0f;
            sec = 0;
            frac = 0;
            sec2 = 0;
            frac2 = 0;
            if (p == 0 || *p != 0x5b) goto next;
            p++;
            if (u32_WstrToU32(p, 4, sec) == 0) goto next;
            if (p == 0 || *p != 0x2c) goto next;
            p++;
            n = u32_WstrToU32(p, 8, frac);
            if (n == 0) goto next;
            fstart = (float)frac * (float)fn_802B845C(10.0, (float)(long)(3 - n));
            if (p != 0 && *p == '-') {
                p++;
            } else if (p != 0 && *p == ']') {
                goto parsed;
            } else {
                goto next;
            }
            if (u32_WstrToU32(p, 4, sec2) == 0) goto next;
            if (p == 0 || *p != 0x2c) goto next;
            p++;
            n = u32_WstrToU32(p, 8, frac2);
            if (n == 0) goto next;
            fend = (float)frac2 * (float)fn_802B845C(10.0, (float)(long)(3 - n));
            if (p == 0 || *p != 0x5d) goto next;
        parsed:
            out.start = 1000.0f * (float)sec + fstart;
            out.end = 1000.0f * (float)sec2 + fend;
            return start;
        }
    next:
        p++;
    }
    return 0;
}
