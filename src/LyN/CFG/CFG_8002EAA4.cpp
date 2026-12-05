// CFG (config / define table) functions, main.dol 0x8002EAA4-0x8002FD70: the CFG_LinkedName record (name + link),
// the CFG_Define table (CFG_apst_Define, 32 slots, count in lbl_8054DC8C), the user target string (lbl_8054DC94),
// and the variable-table readers (CFG_Load, CFG_GetKey, CFG_GetVariable ...).
#include "LyN/lyn.h"

struct CFG_Target;
struct BIG_S;

struct i64_ {
    unsigned long hi;
    unsigned long lo;
};

struct CFG_LinkedName {                // 8 bytes, allocated from lbl_804A807C
    char* name;                        // +0 owned copy of the define name
    CFG_Target* link;                  // +4 copied from lbl_8054DC98 at construction
};

struct CFG_Target {                    // 12 bytes: a CFG_LinkedName plus the full target name
    char* name;                        // +0 (CFG_LinkedName part)
    CFG_Target* parent;                // +4 enclosing target (lbl_8054DC98 when it was begun)
    char* full;                        // +8 "<parent>+<name>" copy
};

extern "C" char lbl_804A807C[0x480];   // heap manager
extern "C" CFG_LinkedName* CFG_apst_Define[32];
extern "C" unsigned long lbl_8054DC8C; // number of defines in CFG_apst_Define
extern "C" CFG_Target* lbl_8054DC98;   // current target
extern "C" CFG_Target* CFG_apst_Target[32];
extern "C" char CFG_sz_String[0x400];  // define name buffer
extern "C" const char* lbl_80449AF0[6]; // platform names: PC, WII, X360, PS3, EDITOR
extern "C" char* lbl_8054DC88;         // the loaded CFG text
extern "C" char* lbl_8054DC90;         // start of the last keyword match
extern "C" char CFG_sz_String2[0x100]; // FindNextVariable result buffer
extern "C" char* lbl_8054DCA0;         // FindNextVariable cursor
extern "C" void* lbl_8054DCA4;         // variable table slot (cleared by DestroyVariableTable)
extern "C" void* lbl_8054DCA8;         // variable table block
extern "C" void* lbl_8054DCAC;         // variable table block
extern "C" unsigned long lbl_8054DC9C; // number of targets in CFG_apst_Target
extern "C" char* lbl_8054DC94;         // user target name (owned copy)

int STD_strcmp(const char* a, const char* b);
extern "C" int fn_8003C0FC(const char* s);
extern "C" void fn_8003C134(char* dst, const char* src);
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" void* fn_80040290(void* heap, unsigned long size);
extern "C" void fn_800403C4(void* heap, void* p);
extern "C" int sprintf(char* dst, const char* fmt, ...);
extern "C" void fn_80040488(void* heap, void* p);
extern "C" void* memcpy(void* d, const void* s, unsigned long n);
extern "C" void fn_800068C0(const char* fmt, ...);
extern "C" void* fn_8002ACD8(void* self, i64_* pos, unsigned long* outCount, unsigned long useAlloc, unsigned long heapIdx);
extern "C" i64_ fn_8002B628(void* self, unsigned long key);
int STD_strncmp(const char* a, const char* b, int n);
void CFG_Destroy(unsigned long keepUser);
char* CFG_GetDefineName(char* p);
char* CFG_pz_FindKeywordParam(const char* s, unsigned long* flag, char** a, char** b);
char* CFG_GetStringTmp(const char* s, unsigned long* out);
char STD_toupper(char c);
void CFG_DestroyVariableTable();
void CFG_DestroyShadowTable();
void CFG_GenerateVariableTable(BIG_S* file);
void CFG_GenerateShadowTable();
extern "C" char* fn_8003C4D4(char* a, const char* b);
long CFG_IsTargetValid();
extern "C" void* __ct__14CFG_LinkedNameFPCc(void* self, const char* name);

extern "C" long fn_8002EAA4() {
    return 1;
}

// deleting destructor: frees the name, and the record itself when del > 0
extern "C" void* __dt__14CFG_LinkedNameFv(CFG_LinkedName* self, short del) {
    if (self != 0) {
        fn_800403C4(lbl_804A807C, self->name);
        if (del > 0) {
            fn_800403C4(lbl_804A807C, self);
        }
    }
    return self;
}

void CFG_Define(const char* name) {
    if (lbl_8054DC8C != 0x20 && name != 0) {
        unsigned long i = 0;
        for (; i < lbl_8054DC8C; i++) {
            if (STD_strcmp(CFG_apst_Define[i]->name, name) == 0) {
                return;
            }
        }
        lbl_8054DC8C++;
        CFG_LinkedName* p = (CFG_LinkedName*)fn_8001CBD8(lbl_804A807C, 8);
        if (p != 0) {
            p = (CFG_LinkedName*)__ct__14CFG_LinkedNameFPCc(p, name);
        }
        CFG_apst_Define[i] = p;
    }
}

extern "C" void* __ct__14CFG_LinkedNameFPCc(void* self, const char* name) {
    CFG_LinkedName* d = (CFG_LinkedName*)self;
    unsigned long n = fn_8003C0FC(name);
    d->name = (char*)fn_8001CBD8(lbl_804A807C, n + 1);
    fn_8003C134(d->name, name);
    d->link = lbl_8054DC98;
    return d;
}

void CFG_UnDefine(const char* name) {
    if (name == 0) {
        return;
    }
    unsigned long i = 0;
    for (; i < lbl_8054DC8C; i++) {
        if (STD_strcmp(CFG_apst_Define[i]->name, name) == 0) {
            __dt__14CFG_LinkedNameFv(CFG_apst_Define[i], 1);
            unsigned long last = lbl_8054DC8C - 1;
            lbl_8054DC8C = last;
            if (i < last) {
                CFG_apst_Define[i] = CFG_apst_Define[last];
            }
            return;
        }
    }
}

char* CFG_BuildTargetName(CFG_Target* t, const char* s) {
    char* buf;
    if (t != 0) {
        unsigned long n = fn_8003C0FC(t->name);
        n += fn_8003C0FC(s) + 2;
        buf = (char*)fn_80040290(lbl_804A807C, n);
        sprintf(buf, "%s+%s", t->name, s);
    } else {
        unsigned long n = fn_8003C0FC(s) + 1;
        buf = (char*)fn_80040290(lbl_804A807C, n);
        fn_8003C134(buf, s);
    }
    return buf;
}

void CFG_SetUserTarget(const char* s) {
    if (lbl_8054DC94 != 0) {
        fn_800403C4(lbl_804A807C, lbl_8054DC94);
    }
    if (s != 0 && STD_strcmp(s, "Default") != 0) {
        lbl_8054DC94 = (char*)fn_8001CBD8(lbl_804A807C, fn_8003C0FC(s) + 1);
        fn_8003C134(lbl_8054DC94, s);
    } else {
        lbl_8054DC94 = 0;
    }
}

extern "C" void* fn_8002EDF0() {
    return lbl_8054DC94;
}

long CFG_BeginTarget(char* s) {
    if (lbl_8054DC9C == 0x20) {
        return 0;
    }
    char* full = CFG_BuildTargetName(lbl_8054DC98, s);
    unsigned long i = 0;
    for (; i < lbl_8054DC9C; i++) {
        if (STD_strcmp(full, CFG_apst_Target[i]->full) == 0) {
            break;
        }
    }
    if (i == lbl_8054DC9C) {
        CFG_Target* t = (CFG_Target*)fn_8001CBD8(lbl_804A807C, 0xC);
        if (t != 0) {
            __ct__14CFG_LinkedNameFPCc(t, s);
            t->full = (char*)fn_8001CBD8(lbl_804A807C, fn_8003C0FC(full) + 1);
            fn_8003C134(t->full, full);
        }
        lbl_8054DC98 = t;
        CFG_apst_Target[i] = t;
        lbl_8054DC9C++;
    } else {
        lbl_8054DC98 = CFG_apst_Target[i];
    }
    fn_80040488(lbl_804A807C, full);
    return CFG_IsTargetValid();
}

long CFG_IsTargetValid() {
    long ok = 1;
    if (lbl_8054DC98 != 0) {
        long match = 0;
        if (lbl_8054DC94 != 0) {
            if (lbl_8054DC94 == fn_8003C4D4(lbl_8054DC94, lbl_8054DC98->full)) {
                match = 1;
            }
        }
        if (match == 0) {
            ok = 0;
        }
    }
    return ok;
}

long CFG_EndTarget() {
    if (lbl_8054DC98 != 0) {
        lbl_8054DC98 = lbl_8054DC98->parent;
    }
    return CFG_IsTargetValid();
}

struct CFG_KeywordTable_ {
    const char* kw[6];
};
extern "C" CFG_KeywordTable_ lbl_80424010;   // platform names "PC" "WII" "X360" "PS3" "EDITOR" NULL

long CFG_b_KeywordIsReserved(char* s) {
    unsigned long i = 0;
    CFG_KeywordTable_ kw = lbl_80424010;
    for (; kw.kw[i] != 0; i++) {
        if (STD_strcmp(s, kw.kw[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// NONMATCHING: 83% three i64 temporaries on the stack (target frame 0x40) and string literals pooled at their own addresses
void CFG_Load(BIG_S* file, unsigned long flag) {
    CFG_Destroy(1);
    i64_ pos = fn_8002B628(file, flag);
    unsigned long size;
    char* buf = (char*)fn_8002ACD8(file, &pos, &size, 0, 0);
    lbl_8054DC88 = (char*)fn_8001CBD8(lbl_804A807C, size + 1);
    memcpy(lbl_8054DC88, buf, size + 1);
    lbl_8054DC98 = 0;
    char* p = lbl_8054DC88;
    if (p != 0) {
        long state = 0;
        while (*p != 0) {
            if (state != 0) {
                while (*p != 0) {
                    if (*p == '\n') {
                        p++;
                        break;
                    }
                    p++;
                }
                state = 0;
            } else {
                while (*p == ' ' || *p == '\t') {
                    p++;
                }
                if (*p == '#') {
                    if (STD_strncmp(p + 1, "define", 6) == 0) {
                        char* name = CFG_GetDefineName(p + 7);
                        if (CFG_b_KeywordIsReserved(name) != 0) {
                            fn_800068C0("[ConFiG]ERR0000: Users can not use #define/#undef with reserved keyword \"%s\".\n", name);
                        }
                    } else if (STD_strncmp(p + 1, "undef", 5) == 0) {
                        char* name = CFG_GetDefineName(p + 6);
                        if (CFG_b_KeywordIsReserved(name) != 0) {
                            fn_800068C0("[ConFiG]ERR0000: Users can not use #define/#undef with reserved keyword \"%s\".\n", name);
                        }
                    }
                }
                state = 1;
            }
        }
    }
    CFG_Define(lbl_80449AF0[1]);
    CFG_GenerateVariableTable(file);
    CFG_GenerateShadowTable();
}

// NONMATCHING: 99% register allocation of the two loop counters
void CFG_Destroy(unsigned long keepUser) {
    if (lbl_8054DC88 != 0) {
        fn_800403C4(lbl_804A807C, lbl_8054DC88);
    }
    lbl_8054DC88 = 0;
    unsigned long i = 0;
    for (; i < lbl_8054DC8C; i++) {
        __dt__14CFG_LinkedNameFv(CFG_apst_Define[i], 1);
        CFG_apst_Define[i] = 0;
    }
    lbl_8054DC8C = 0;
    for (i = 0; i < lbl_8054DC9C; i++) {
        CFG_Target* t = CFG_apst_Target[i];
        if (t != 0) {
            fn_800403C4(lbl_804A807C, t->full);
            __dt__14CFG_LinkedNameFv((CFG_LinkedName*)t, 0);
            fn_800403C4(lbl_804A807C, t);
        }
        CFG_apst_Target[i] = 0;
    }
    lbl_8054DC9C = 0;
    lbl_8054DC98 = 0;
    CFG_DestroyVariableTable();
    CFG_DestroyShadowTable();
    if (keepUser == 0) {
        if (lbl_8054DC94 != 0) {
            fn_800403C4(lbl_804A807C, lbl_8054DC94);
        }
        lbl_8054DC94 = 0;
    }
}

// the identifier after "#define " / "#undef ": copied (alnum or '_') into CFG_sz_String
char* CFG_GetDefineName(char* p) {
    char c;
    char* out = CFG_sz_String;
    while (*p == ' ' || *p == '\t') {
        p++;
    }
    for (;;) {
        c = *p++;
        if (c != '_' && (unsigned char)(c - 'a') > 25 && (unsigned char)(c - 'A') > 25 && (unsigned char)(c - '0') > 9) {
            break;
        }
        *out++ = c;
    }
    *out = 0;
    return CFG_sz_String;
}

// scans the loaded CFG text: applies #define/#undef/#ifdef/#else/#endif/#begintarget/#endtarget on the way and
// returns the value after the first "key=value" line of the text (NULL when absent)
// NONMATCHING: 90% branch layout of the directive chain (same logic; literal strings pooled at their own addresses)
char* CFG_pz_FindKeywordParam(const char* key, unsigned long* flag, char** a, char** b) {
    if (flag != 0) {
        *flag = 0;
    }
    char* text = lbl_8054DC88;
    lbl_8054DC90 = 0;
    lbl_8054DC98 = 0;
    if (text == 0) {
        return 0;
    }
    if (key == 0) {
        return 0;
    }
    unsigned long len = fn_8003C0FC(key);
    if (len == 0) {
        return 0;
    }
    long skip = 0;
    long depth = 0;
    long ok = 1;
    long state = 0;
    while (*text != 0) {
        if (state != 0) {
            while (*text != 0 && *text != '\n') {
                text++;
            }
            if (*text == '\n') {
                text++;
            }
            state = 0;
            continue;
        }
        while (*text == ' ' || *text == '\t') {
            text++;
        }
        state = 1;
        if (*text == '#') {
            if (STD_strncmp(text + 1, "define", 6) == 0) {
                CFG_Define(CFG_GetDefineName(text + 7));
            } else if (STD_strncmp(text + 1, "undef", 5) == 0) {
                CFG_UnDefine(CFG_GetDefineName(text + 6));
            } else if (STD_strncmp(text + 1, "endif", 5) == 0) {
                if (skip != 0) {
                    skip--;
                }
                if (depth != 0) {
                    depth--;
                }
            } else if (STD_strncmp(text + 1, "ifdef", 5) == 0) {
                depth++;
                if (skip != 0) {
                    skip++;
                } else {
                    long found = 0;
                    char* name = CFG_GetDefineName(text + 6);
                    if (name != 0) {
                        for (unsigned long i = 0; i < lbl_8054DC8C; i++) {
                            if (STD_strcmp(CFG_apst_Define[i]->name, name) == 0) {
                                found = 1;
                                break;
                            }
                        }
                    }
                    if (found == 0) {
                        skip = 1;
                    }
                }
            } else if (STD_strncmp(text + 1, "else", 4) == 0) {
                if (skip == 0) {
                    skip = 1;
                } else if (skip == 1) {
                    skip = 0;
                }
            } else if (STD_strncmp(text + 1, "begintarget", 11) == 0) {
                ok = CFG_BeginTarget(CFG_GetDefineName(text + 12));
                text += 12;
            } else if (STD_strncmp(text + 1, "endtarget", 9) == 0) {
                ok = CFG_EndTarget();
                text += 10;
            }
        } else {
            char c = *text;
            if (skip == 0 && ok != 0 && !(c == '/' && text[1] == '/')) {
                if ((unsigned char)(c - 'a') <= 25 || (unsigned char)(c - 'A') <= 25 || c == '<') {
                    if (STD_strncmp(text, key, (int)len) == 0) {
                        if (a != 0) {
                            *a = text;
                        }
                        lbl_8054DC90 = text;
                        text += len;
                        long eq = 0;
                        for (;;) {
                            if (*text == '=') {
                                eq = 1;
                                break;
                            }
                            if (*text == '\n' || *text == 0) {
                                break;
                            }
                            text++;
                        }
                        if (eq != 0) {
                            text++;
                            while (*text == ' ' || *text == '\t') {
                                text++;
                            }
                            if (b != 0) {
                                *b = text;
                            }
                            if (*text == '\n' || *text == 0) {
                                return 0;
                            }
                            if (flag != 0) {
                                *flag = (depth != 0);
                            }
                            return text;
                        }
                    }
                }
            }
        }
    }
    if (a != 0) {
        *a = 0;
    }
    return 0;
}

// NONMATCHING: 97% register allocation of v and the hex pointer
// CFG_GetKey: "0x..." hex value (up to 8 digits) of the keyword parameter, *out = 1 when the key exists
long CFG_GetKey(const char* key, unsigned long* out) {
    char* p;
    unsigned long v = 0;
    p = CFG_pz_FindKeywordParam(key, 0, 0, 0);
    if (out != 0) {
        *out = 0;
    }
    if (p != 0) {
        if (out != 0) {
            *out = 1;
        }
        if (*p != '0') {
            return 0;
        }
        char* q = p + 2;
        if (p[1] != 'x') {
            return 0;
        }
        long k = 7;
        do {
            char c = STD_toupper(*q++);
            if ((unsigned long)(c - '0') <= 9) {
                v = (v << 4) + c - 0x30;
            } else if ((unsigned long)(c - 'A') <= 5) {
                v = (v << 4) + c - 0x37;
            } else {
                break;
            }
        } while (k-- != 0);
    }
    return v;
}

// NONMATCHING: 99% register allocation of the digit loop
extern "C" long fn_8002F8E4(const char* key, unsigned long* out) {
    unsigned long v = 0;
    if (out != 0) {
        *out = 0;
    }
    char* p = CFG_pz_FindKeywordParam(key, 0, 0, 0);
    if (p == 0) {
        return 0;
    }
    if (out != 0) {
        *out = 1;
    }
    while ((unsigned char)(*p - '0') <= 9) {
        char c = *p++;
        v = (unsigned long)(c + v * 10 - 0x30);
    }
    return v;
}

char* CFG_GetVariable(const char* name) {
    char* s = CFG_GetStringTmp(name, 0);
    if (s == 0) {
        return 0;
    }
    while (fn_8003C0FC(s) != 0 && s[fn_8003C0FC(s) - 1] == ' ') {
        s[fn_8003C0FC(s) - 1] = 0;
    }
    return s;
}

// float value of a keyword: optional '-', integer digits, optional '.' fraction digits
// NONMATCHING: 88% float loop layout and constant scheduling (the fraction scale is kept in a register differently)
extern "C" float fn_8002FA0C(const char* key, unsigned long* out) {
    float scale = 0.1f;
    unsigned long v = 0;
    long neg = 0;
    char* p = CFG_pz_FindKeywordParam(key, 0, 0, 0);
    if (out != 0) {
        *out = 0;
    }
    if (p == 0) {
        return 0.0f;
    }
    if (out != 0) {
        *out = 1;
    }
    if (*p == '-') {
        p++;
        neg = 1;
    }
    char c = *p;
    while ((unsigned char)(c - 0x30) <= 9) {
        p++;
        v = (unsigned long)(c + v * 10 - 0x30);
        c = *p;
    }
    float f = (float)v;
    char* q = p + 1;
    if (c == 0x2E) {
        while (*q >= 0x30 && *q <= 0x39) {
            f += (float)(*q - 0x30) * scale;
            scale *= 0.1f;
            q++;
        }
    }
    if (neg != 0) {
        f = -f;
    }
    return f;
}

// NONMATCHING: 91% copy-loop layout (the target tests the terminators at the loop bottom) and literal pooling
char* CFG_GetStringTmp(const char* key, unsigned long* len) {
    CFG_sz_String[0] = 0;
    char* p = CFG_pz_FindKeywordParam(key, 0, 0, 0);
    if (p == 0) {
        return 0;
    }
    unsigned long n = 0;
    char c = *p;
    while (c != 0 && c != '\n' && c != '\r') {
        if (c == '/' && p[1] == '/') {
            break;
        }
        CFG_sz_String[n] = c;
        n++;
        p++;
        c = *p;
    }
    CFG_sz_String[n++] = 0;
    if (len != 0) {
        *len = n;
    }
    return CFG_sz_String;
}

// next "<...>" token of the cursor lbl_8054DCA0, copied with its brackets into CFG_sz_String2
// NONMATCHING: 96% loop layout and register allocation of the copy loop
char* CFG_FindNextVariable() {
    char* p = lbl_8054DCA0;
    char* out = CFG_sz_String2;
    if (p == 0 || *p == 0) {
        return 0;
    }
    char c = *p;
    while (c != '<') {
        if (c == 0) {
            return 0;
        }
        p++;
        lbl_8054DCA0 = p;
        c = *p;
    }
    unsigned long n = 0x100;
    p = lbl_8054DCA0;
    do {
        *out = *p;
        p++;
        out++;
        lbl_8054DCA0 = p;
        c = *p;
        if (c == 0) {
            return 0;
        }
        n--;
        if (n == 0) {
            return 0;
        }
    } while (c != '>');
    *out = c;
    lbl_8054DCA0 = p + 1;
    out[1] = 0;
    return CFG_sz_String2;
}

void CFG_DestroyVariableTable() {
    void* a = lbl_8054DCA8;
    lbl_8054DCA4 = 0;
    if (a != 0) {
        fn_800403C4(lbl_804A807C, a);
    }
    void* b = lbl_8054DCAC;
    lbl_8054DCA8 = 0;
    if (b != 0) {
        fn_800403C4(lbl_804A807C, b);
    }
    lbl_8054DCAC = 0;
}
