// SUB (subtitles) engine functions, 0x801B5298-0x801B6388 (BAS_TraceWarningOnce is variadic and forwards its
// varargs to fn_80175DB4 by a tail call: not written here).
// SUB object: +0x00 mode (0 / 2 / 3 display mode), +0x04 state (1 = playing), +0x08 time (ms),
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
extern "C" void STD_wcsncpy(unsigned short* d, const unsigned short* s, unsigned long n);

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

// NONMATCHING: 88% store order of x28 / total around the Stop() call
extern "C" void fn_801B5298(SUB* s) {
    s->Clear();
    s->Stop();
    float v = lbl_8054F8F8;
    s->x28 = 0;
    s->total = v;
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

// NONMATCHING: 89% extra frame save and register choice for this / old index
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
    long old = curIdx;
    unsigned long nw = u32_GetMessageBlockIndexFromTime(time, (unsigned long)old);
    if ((unsigned long)old != nw && nw + 0x10000 == 0xFFFF && state == 1) {
        HideDisplay(0);
    }
    curIdx = (long)nw;
    long r3 = 1;
    if ((unsigned long)old == (unsigned long)curIdx) {
        long r4 = 1;
        if ((unsigned long)mode <= 3 && ((1 << mode) & 0xd) != 0) r4 = 0;
        if (r4 == 0) r3 = 0;
    }
    if (r3 != 0) Render();
}

// NONMATCHING: 94% stack layout of the record buffers, constant hoisting in the filter loop
void SUB::Render() {
    if (state == 0) return;
    if (curIdx == -1) return;
    if (mode == 3) {
        char out[0x400];
        char buf[0x400];
        memset(buf, 0, 0x400);
        MessageBlock* mb = p_GetCurrentMessageBlock();
        unsigned short* t = mb->text;
        if (t == 0) {
            fn_8003C134(buf, "[SUB] Invalid Text");
        } else {
            unsigned long len = fn_8003C100(t);
            unsigned long i = 0;
            while (i < 0x3ff && i < len) {
                buf[i] = (char)t[i];
                i++;
            }
        }
        float end;
        if (lbl_8054F080 == mb->end) end = total;
        else end = mb->end;
        fn_8003C908(out, 0x400, "[SUB][%2.3f-%2.3f] %s\n", buf, mb->start, end);
        buf[0x3ff] = 0;
        OSReport(out);
    } else if (mode == 2) {
        SUBRec rec;
        memset_generic(&rec, 0, 0x8c);
        MessageBlock* mb = p_GetCurrentMessageBlock();
        rec.code = 0;
        rec.text = mb->text;
        rec.start = mb->start;
        rec.end = (lbl_8054F080 == mb->end) ? total : mb->end;
        ((ViD*)lbl_8054DD84)->CallCallback(0x1EFFFF, &rec);
    } else if (mode == 0) {
        SUBRec rec;
        memset_generic(&rec, 0, 0x8c);
        MessageBlock* mb = p_GetCurrentMessageBlock();
        unsigned short* text = mb->text;
        unsigned long cnt = fn_8003C100(text) + 1;
        unsigned short* buf = (unsigned short*)fn_8001CBD8(lbl_804A807C, cnt * 2);
        STD_wcsncpy(buf, text, cnt);
        for (unsigned long k = 0; k < cnt - 1; ++k) {
            signed char c = (signed char)buf[k];
            if ((unsigned char)(c - 0x61) <= 0x19) continue;
            if ((unsigned char)(c - 0x41) <= 0x19) continue;
            if ((unsigned char)(c - 0x30) <= 0x09) continue;
            if (c == '_') continue;
            if (c == 0x0a || c == 0x0d || c == 0x20 || c == 0x09) {
                buf[k] = 0x5f;
                continue;
            }
            if ((unsigned long)(c - 0x27) <= 2) continue;
            if (c == ',' || c == '!' || c == '?' || c == ':') continue;
            buf[k] = 0x5f;
        }
        rec.code = 0;
        rec.text = buf;
        rec.start = mb->start;
        rec.end = (lbl_8054F080 == mb->end) ? total : mb->end;
        ((ViD*)lbl_8054DD84)->CallCallback(0x1EFFFF, &rec);
        fn_800403C4(lbl_804A807C, buf);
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

// NONMATCHING: 90% order of the state / curIdx stores (compiler keeps the li r3,0 earlier)
void SUB::Stop() {
    if (state == 1) HideDisplay(1);
    float z = lbl_8054F060;
    state = 0;
    time = z;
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

// NONMATCHING: 79% markup start/end kept in stack slots by the target, register allocation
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
    float f30 = lbl_8054F080;
    float f31 = lbl_8054F060;
    while (s != 0 && *s != 0) {
        while (*s == 0x20 || *s == 0x0a) s++;
        MessageBlock* piece = new MessageBlock;
        cur = piece;
        float pst = markup.start;
        float pen = markup.end;
        bool scanned = false;
        if (mkp == 0) {
            piece->SetText(s, fn_8003C100(s) + 1);
            piece->end = f30;
            piece->start = f31;
            goto build;
        }
        scanned = (s == mkp);
        if (scanned) {
            while (*s != 0 && *s != 0x5d) s++;
            s = SkipEmptySpaces(s + 1);
        }
        if (*s == 0) {
            delete piece;
            if (msgs.count != 0) {
                cur = *(MessageBlock**)((char*)msgs.data + (msgs.count - 1) * msgs.stride);
            } else {
                cur = 0;
            }
            goto done;
        }
        if (!scanned) {
            pst = f31;
            pen = f30;
        }
        mkp = ParseTimeMarkup(s, markup);
        {
            unsigned long len = (mkp != 0) ? (unsigned long)(mkp - s) : fn_8003C100(s);
            piece->SetText(s, len + 1);
        }
        piece->start = pst;
        piece->end = pen;
    build:
        {
            TOOarray local;
            fn_80025028(&local);
            fn_80025094(&local, 4, 3, 1);
            bool pushed = false;
            if (wrap != 0) {
                if (SplitText(piece, local) != 0) {
                    MessageBlock* last = 0;
                    for (unsigned long i = 0; i < local.count; ++i) {
                        void* elem = *(void**)((char*)local.data + i * local.stride);
                        fn_80025230(&msgs, &elem);
                        last = (MessageBlock*)elem;
                    }
                    delete piece;
                    cur = last;
                    pushed = true;
                }
            }
            if (!pushed) {
                fn_80025230(&msgs, &cur);
            }
            fn_80025170(&local);
            fn_80025120(&local);
            s = mkp;
            fn_80025044(&local, -1);
        }
    }
done:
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

// NONMATCHING: 99.9% one instruction differs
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

// NONMATCHING: 70% register allocation and stack slots of the piece pointer (logic follows the asm)
long SUB::SplitText(MessageBlock* mb, TOOarray& out) {
    unsigned short* r26 = mb->text;
    float f30 = mb->start;
    unsigned short* r24 = r26;
    unsigned short* r25 = r26;
    unsigned long r23 = 0;
    long r3v = 0;
    long r4v = 0;
    unsigned long pieces = 0;
    MessageBlock* r30p = 0;
    while (r26 != 0 && *r26 != 0) {
        if (r23 == 0x78 || r3v == 3) {
            if (r30p != 0) {
                r30p->start = f30;
                r30p->end = scale;
                f30 = f30 + scale;
            }
            MessageBlock* piece = new MessageBlock;
            if (r24 == r25) {
                piece->SetText(r24, 0x78);
                r24 = r26;
                r25 = r26;
            } else {
                piece->SetText(r24, (unsigned long)(r25 - r24) + 1);
                r26 = r25 + 1;
                r24 = r26;
            }
            fn_80025230(&out, &piece);
            r30p = piece;
            pieces++;
            r23 = 0;
            r3v = 0;
            r4v = 0;
            continue;
        }
        unsigned short c = *r26;
        r4v++;
        if (c == 0x20) {
            r25 = r26;
        } else if (c == 0x0a) {
            r25 = r26;
            r3v++;
            r4v = 0;
        }
        if (r4v == 0x28) {
            r4v = 0;
            r3v++;
        }
        r23++;
        r26 = r26 + 1;
    }
    if (r30p != 0) {
        r30p->start = f30;
        r30p->end = scale;
        f30 = f30 + scale;
        unsigned long n = fn_8003C100(r24);
        if (n != 0) {
            MessageBlock* last = new MessageBlock;
            last->SetText(r24, n + 1);
            float e = scale * ((float)r23 / 120.0f);
            if (e < 2000.0f) e = 2000.0f;
            last->end = e;
            last->start = f30;
            fn_80025230(&out, &last);
            total = total + r30p->end;
        }
    }
    return pieces != 0;
}

// NONMATCHING: 78% loop shape (target tests the whole word before the 0x0d case)
unsigned short* SUB::SkipEmptySpaces(unsigned short* p) {
    while (p != 0 && (*p == 0x20 || *p == 0x0a || *p == 0x0d)) p++;
    return p;
}

// NONMATCHING: 55% loop shape, the target reloads the digit without re-testing the pointer
unsigned long u32_WstrToU32(unsigned short*& p, unsigned long maxDigits, unsigned long& out) {
    out = 0;
    unsigned long n = 0;
    while (p != 0 && n < maxDigits) {
        long c = (signed char)*p;
        if (c < 0x30 || c > 0x39) break;
        out = out * 10 + c - 0x30;
        p = p + 1;
        n++;
    }
    return n;
}

// NONMATCHING: 73% register allocation and float op order in the parse chain (logic follows the asm)
unsigned short* SUB::ParseTimeMarkup(unsigned short* p, SUB_tt_TimeMarkup& out) {
    unsigned short* pos = p;
    unsigned short* cur = p;
    while (cur != 0 && *cur != 0) {
        if (*cur == 0x5b) {
            unsigned long a = 0, b = 0, c = 0, d = 0;
            float f29 = 0.0f;
            float f27 = lbl_8054F060;
            bool ok = false;
            pos = cur + 1;
            do {
                if (u32_WstrToU32(pos, 4, a) == 0) break;
                if (pos == 0 || *pos != 0x2c) break;
                pos = pos + 1;
                unsigned long n2 = u32_WstrToU32(pos, 8, b);
                if (n2 == 0) break;
                f29 = (float)b * (float)fn_802B845C(10.0, (float)(3 - (long)n2));
                if (pos != 0 && *pos == 0x2d) {
                    pos = pos + 1;
                    if (u32_WstrToU32(pos, 4, c) == 0) break;
                    if (pos == 0 || *pos != 0x2c) break;
                    pos = pos + 1;
                    unsigned long n4 = u32_WstrToU32(pos, 8, d);
                    if (n4 == 0) break;
                    f27 = (float)d * (float)fn_802B845C(10.0, (float)(3 - (long)n4));
                }
                if (pos == 0 || *pos != 0x5d) break;
                ok = true;
            } while (0);
            if (ok) {
                out.start = lbl_8054F8F8 * (float)a + f29;
                out.end = lbl_8054F8F8 * (float)c + f27;
                return cur;
            }
            pos = pos + 1;
            cur = pos;
            continue;
        }
        pos = pos + 1;
        cur = pos;
    }
    return 0;
}
