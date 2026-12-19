// Render thread cleanup, 5-slot QItem_ queue, K3D font cell writer, AFX buffer wrappers and the
// K3D_RenderTargetManager_S (render target pool) functions of the K3D_init_WII.cpp unit.

struct K3D;
enum _GXTexMapID { _GX_TEXMAP0 = 0, _GX_TEXMAP_NULL = 0xFF };
enum _GXAttr { _GX_VA_DUMMY = 0 };
enum _GXBlendMode { _GX_BM_DUMMY = 0 };
enum _GXBlendFactor { _GX_BF_DUMMY = 0 };
enum _GXLogicOp { _GX_LO_DUMMY = 0 };
enum _GXAttrType { _GX_ATTR_DUMMY = 0 };
struct _GXColor { unsigned char r, g, b, a; };
extern float lbl_8054F92C;
extern "C" void C_MTXOrtho(void* m, float top, float bottom, float left, float right, float nearZ, float farZ);
extern "C" void GXSetViewport(float x, float y, float w, float h, float nearZ, float farZ);
extern "C" void GXSetScissor(unsigned long x, unsigned long y, unsigned long w, unsigned long h);
extern "C" void GXSetProjection(void* m, unsigned long type);
extern "C" void PSMTXIdentity(void* m);
extern "C" void GXLoadPosMtxImm(const void* m, unsigned long id);
extern "C" void GXClearVtxDesc();
extern "C" void GXSetZMode(unsigned long enable, unsigned long fn, unsigned long update);
extern "C" void GXSetBlendMode(unsigned long type, unsigned long src, unsigned long dst, unsigned long op);
extern "C" void GXSetTevOp(unsigned long id, unsigned long mode);
extern "C" void fn_80340370(long);
extern "C" void fn_803403A0(long);
extern "C" void fn_8033D240(long);
extern "C" void fn_8033FBF0(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
extern "C" void fn_8033E030(long);
extern "C" void fn_8033E060(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long,
                            unsigned long);
extern "C" void fn_8033DF50(unsigned long, void*);
extern "C" void fn_8033FE20(long);
extern "C" void fn_8033FCC0(unsigned long, unsigned long, unsigned long, unsigned long);
extern "C" void fn_8033FBF0(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
void WGL_SetCurrentMtx(unsigned long id);
void WGL_SetVtxDesc(_GXAttr a, _GXAttrType t);
struct K3D_texture {
    unsigned long u00;                      // +0x00 flag word (format / usage bits)
    void* u04;                              // +0x04 GX texture object
    unsigned short u08;                     // +0x08 width
    unsigned short u0A;                     // +0x0A height
    char pad0C[4];
    unsigned char fmt;                      // +0x10
    void CreateSamplerState();
};
struct OSFont_ {
    char p0[0x10];
    unsigned short cellW;                   // +0x10
    unsigned short cellH;                   // +0x12
    char p1[0x18 - 0x14];
    unsigned short u18;                     // +0x18 GX texture format
    char p2[0x1E - 0x1A];
    unsigned short u1E;                     // +0x1E width
    unsigned short u20;                     // +0x20 height
};
class AFX_S_Buffers {
public:
    void* FB_pAlloc(unsigned long n);
    bool FB_bFree(void* p);
};

class K3D_S {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7(unsigned long a, unsigned long b);
    void EnableFrameBufferAlpha();
    void Render_BeginNonEngineScene();
    void BeforeNonEngineFrame();
    float OSFontPrintMsgWrap(float& x, float& y, const char* msg, bool centerX, bool centerY, short maxLen);
    void OSFontPrintErrorMsg(const char* msg);
    void OSFontPrintPrepare(float x, float y, struct _GXColor color);
    unsigned long u32_PickColor(unsigned long a, unsigned long b);
    void SwitchBufferMode(unsigned long a, unsigned long b);
    static void* AFXAlloc(unsigned long n);
    static bool AFXFree(void* p);
    void OSFontDrawCell(int x, int y, int u, int v);
    bool b_CreateDriver(unsigned long);
    void SetOSFontTexture(void* tex, _GXTexMapID map);
    void OSFontInit();
    char pad0[0x870 - 4];                   // vptr at +0
    unsigned long m870, m874, m878, m87C, m880, m884;
    char pad0b[0x1AD94 - 0x888];
    OSFont_* font;                          // +0x1AD94
    char fontTexObj[0x20];                  // +0x1AD98 GX texture object of the font atlas
    unsigned long fontColor;                // +0x1ADB8
    float fontScaleX, fontScaleY;           // +0x1ADBC, +0x1ADC0 (1.0)
    unsigned long fontC4;                   // +0x1ADC4
    unsigned long fontC8;                   // +0x1ADC8
    unsigned long fontCC, fontD0;           // +0x1ADCC, +0x1ADD0
    char pad1[0x1ADEC - 0x1ADD4];           // +0x1ADD4 (passed to fn_80024D24 at the end of Flip)
    unsigned long pendingClears;            // +0x1ADEC
    char pad1b[0x1AE38 - 0x1ADF0];
    unsigned long frameCount;               // +0x1AE38
    char pad1c[0x1AE40 - 0x1AE3C];
    // +0x1AE40 GXRenderModeObj
    unsigned long viTVmode;                 // +0x1AE40
    unsigned short fbWidth;                 // +0x1AE44
    unsigned short efbHeight;               // +0x1AE46
    unsigned short xfbHeight;               // +0x1AE48
    char pad1d[0x1AE58 - 0x1AE4A];
    unsigned char fieldRendering;           // +0x1AE58
    unsigned char aa;                       // +0x1AE59
    unsigned char samplePattern[12][2];     // +0x1AE5A
    unsigned char vfilter[7];               // +0x1AE72
    char pad1e[0x1AE7C - 0x1AE79];
    unsigned long vfilterOn;                // +0x1AE7C
    char pad1f[0x1AFA8 - 0x1AE80];
    AFX_S_Buffers* afx;                     // +0x1AFA8
};

extern K3D_S* lbl_8054E178;                 // K3D render root (sda21 pointer)
extern char* lbl_8054E1C8;                  // current render-state block (sda21 pointer)
extern char lbl_804A807C[0x480];            // engine heap
extern char lbl_8054E1F8[8];                // render thread sleep queue (sda21)
extern "C" void fn_800403C4(char* heap, void* p);
extern "C" void fn_80218334(long on);
extern "C" void OSSleepThread(void* queue);
extern "C" void fn_802955F4();
extern "C" void OSPanic(const char* file, int line, const char* msg, ...);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* pool);
extern "C" void* memset(void* dst, int v, unsigned long n);
extern "C" void fn_8033C280(long);

// ---- render thread: GQR setup, then sleep forever (CleanupThread(void*)) ----
class MEM_Manager_Concrete_WII { public: void RegisterThread(); };

// NONMATCHING: 96% register allocation (GQR constants and the heap pointer use r0/r3 instead of r3/r4)
void* CleanupThread(void* arg) {
    ((MEM_Manager_Concrete_WII*)lbl_804A807C)->RegisterThread();
    {
        register unsigned long q2 = 4;
        q2 |= 0x00040000;
        asm { mtspr GQR2, q2 }
        register unsigned long q3 = 5;
        q3 |= 0x00050000;
        asm { mtspr GQR3, q3 }
        register unsigned long q4 = 6;
        q4 |= 0x00060000;
        asm { mtspr GQR4, q4 }
        register unsigned long q5 = 7;
        q5 |= 0x00070000;
        asm { mtspr GQR5, q5 }
        register unsigned long q6 = 0x0F070F07;
        asm { mtspr GQR6, q6 }
    }
    for (;;) {
        OSSleepThread(lbl_8054E1F8);
        fn_802955F4();
    }
}

// ---- Queue_: 5 entries of 12 bytes, tail at 0x3C, head at 0x3E; tail == 5 means empty ----
struct QItem_ {
    unsigned long w[3];
    QItem_& operator=(const QItem_& o);
};

struct Queue_ {
    QItem_ items[5];
    unsigned short tail;
    unsigned short head;
};

void enqueue(Queue_* q, QItem_* item) {
    if (q->tail == 5) {
        q->head = 0;
        q->tail = 0;
    } else {
        int n = (int)q->tail + 1;
        q->tail = (unsigned short)(n % 5);
        if (q->tail == q->head) {
            OSPanic("K3D_init_WII.cpp", 0xada, "queue overflow");
        }
    }
    q->items[q->tail] = *item;
}

QItem_ dequeue(Queue_* q) {
    unsigned short h = q->head;
    if (q->tail == 5) {
        OSPanic("K3D_init_WII.cpp", 0xae7, "queue underflow");
    }
    if (q->head == q->tail) {
        q->tail = 5;
    } else {
        q->head = (unsigned short)((int)(q->head + 1) % 5);
    }
    return q->items[h];
}

QItem_ queue_front(Queue_* q) {
    if (q->tail == 5) {
        OSPanic("K3D_init_WII.cpp", 0xafa, "queue_top: queue empty");
    }
    return q->items[q->head];
}

int queue_length(Queue_* q) {
    if (q->tail == 5) {
        return 0;
    }
    unsigned long t = q->tail;
    unsigned long h = q->head;
    if (t >= h) {
        return (int)(t - h + 1);
    }
    int w = (int)(t + 5 - h);
    return w + 1;
}

// ---- K3D_S::b_CreateDriver: builds the two cache paths ("Shaders", "Cache") and calls the driver setup ----
struct K3D_DriverFlags_ { unsigned long top : 1; unsigned long second : 1; unsigned long rest : 30; };
struct K3D_DriverParams_ {
    unsigned long w, h, n10, n8, one, zero;
    K3D_DriverFlags_ flags;
    unsigned long z;
};
struct K3D_DriverPaths_ { char* a; char* b; unsigned long c[5]; };
extern "C" void fn_80067F50(void* params, K3D_DriverPaths_ paths);
void STD_GetConsolePath(const char* name, char* out);
extern void* lbl_8054DD18;

// NONMATCHING: 99.5% register allocation (0x280 / 0x1C0 constants swap r0 and r5); logic identical
bool K3D_S::b_CreateDriver(unsigned long) {
    char path1[256];
    char path2[256];
    K3D_DriverParams_ p;
    K3D_DriverPaths_ paths;
    p.one = 1;
    p.zero = 0;
    p.flags.top = 0;
    p.flags.second = 1;
    p.n10 = 0x10;
    p.n8 = 8;
    p.h = 0x1C0;
    p.w = 0x280;
    p.z = 0;
    m880 = p.w;
    m884 = p.h;
    m870 = p.w;
    m874 = p.h;
    m878 = 0;
    m87C = 0;
    STD_GetConsolePath("Shaders", path1);
    STD_GetConsolePath("Cache", path2);
    paths.a = path1;
    paths.b = path2;
    paths.c[0] = 0;
    paths.c[1] = 0;
    paths.c[2] = 0;
    paths.c[3] = 0;
    paths.c[4] = 0;
    fn_80067F50(&p, paths);
    return lbl_8054DD18 != 0;
}

extern "C" void fn_8020A71C(void* dst, unsigned long* src);
extern "C" unsigned long fn_80299E8C(char* self, unsigned long v);
extern "C" void fn_802969A8(void* self);
extern "C" void fn_80296C2C(void* self);
extern unsigned long lbl_805500E4;
extern float lbl_8054F4D0;
extern float lbl_8054F320;
extern "C" unsigned short OSGetFontEncode();
extern "C" void OSInitFont(void* font);
extern "C" void OSSetFontWidth(unsigned long w);
extern "C" void GXLoadTexObj(void* obj, unsigned long map);
extern "C" void GXLoadTexMtxImm(const void* mtx, unsigned long id, unsigned long type);
extern "C" void GXSetTexCoordGen2(unsigned long coord, unsigned long fn, unsigned long src, unsigned long mtx,
                                  unsigned long normalize, unsigned long postMtx);
extern "C" void PSMTXScale(void* m, float x, float y, float z);
extern "C" char* OSGetFontTexture(const char* s, void** tex, long* x, long* y, long* width);
extern "C" void GXInitTexObj(void* obj, void* img, unsigned short w, unsigned short h, unsigned long fmt,
                             unsigned long wrapS, unsigned long wrapT, unsigned long mips);
extern "C" void GXInitTexObjLOD(void* obj, unsigned long minF, unsigned long magF, float minLod, float maxLod,
                                float bias, unsigned long biasClamp, unsigned long edgeLod, unsigned long aniso);
extern "C" void fn_800403C4(char* heap, void* p);
extern unsigned long lbl_805500D8;
extern unsigned short lbl_805500DC;

// NONMATCHING: 99.9% register allocation of the locals (logic and every call match)
void K3D_S::OSFontInit() {
    if (font) {
        fn_800403C4(lbl_804A807C, (char*)font);
    }
    if (OSGetFontEncode() == 1) {
        font = (OSFont_*)fn_800401B0(lbl_804A807C, 0x120F00, 0x20, (void*)2);
    } else {
        font = (OSFont_*)fn_800401B0(lbl_804A807C, 0x20120, 0x20, (void*)2);
    }
    OSInitFont(font);
    unsigned long c = lbl_805500D8;
    fn_8020A71C(&fontColor, &c);
    fontScaleX = 1.0f;
    fontScaleY = 1.0f;
    OSSetFontWidth(0);
    fontC4 = 0;
    fontCC = 0;
    unsigned short sz = lbl_805500DC;
    unsigned long c0C;
    unsigned long c10;
    void* img;
    OSGetFontTexture((const char*)&sz, &img, (long*)&c10, (long*)&c0C, (long*)&fontC8);
    GXInitTexObj(fontTexObj, img, font->u1E, font->u20, font->u18, 0, 0, 0);
    GXInitTexObjLOD(fontTexObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    fontD0 = 0;
}

void K3D_S::SetOSFontTexture(void* tex, _GXTexMapID map) {
    if (fontD0 != (unsigned long)tex) {
        fontD0 = (unsigned long)tex;
        GXInitTexObj(fontTexObj, tex, font->u1E, font->u20, font->u18, 0, 0, 0);
        GXInitTexObjLOD(fontTexObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        GXLoadTexObj(fontTexObj, map);
        float mtx[3][4];
        float sx = 1.0f / (float)font->u1E;
        float sy = 1.0f / (float)font->u20;
        PSMTXScale(mtx, sx, sy, 1.0f);
        GXLoadTexMtxImm(mtx, 0x1E, 1);
        fn_8033C280(1);
        GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    }
}

// NONMATCHING: 99.8% register allocation of the saved floats (logic and every call match)
void K3D_S::OSFontPrintErrorMsg(const char* msg) {
    if (font == 0) {
        return;
    }
    float x = fontScaleX;
    float y = fontScaleY;
    unsigned long saved;
    unsigned long t = fontColor;
    fn_8020A71C(&saved, &t);
    unsigned long c4;
    unsigned long prev;
    prev = fn_80299E8C((char*)this, 0);
    c4 = fontCC;
    fontCC = 0;
    unsigned long col = lbl_805500E4;
    fn_8020A71C(&fontColor, &col);
    fontScaleX = 1.0f;
    fontScaleY = 1.0f;
    Render_BeginNonEngineScene();
    vslot7(0x10, 0);
    BeforeNonEngineFrame();
    float fy = lbl_8054F320;
    float fx = lbl_8054F4D0;
    OSFontPrintMsgWrap(fx, fy, msg, true, true, -1);
    fontScaleX = x;
    fontScaleY = y;
    unsigned long t2 = saved;
    fn_8020A71C(&fontColor, &t2);
    fn_80299E8C((char*)this, prev);
    fontCC = c4;
    fn_802969A8(this);
    vslot6();
    fn_80296C2C(this);
}

// NONMATCHING: 99.8% register allocation
void K3D_S::OSFontPrintPrepare(float farg0, float farg1, _GXColor color) {
    float m34s[12];
    float m34[12];
    float m44[16];
    float fw = 1.0f / (float)font->u1E;
    GXSetViewport(0.0f, 0.0f, (float)m870, (float)m874, 0.0f, 1.0f);
    GXSetScissor(0, 0, m870, m874);
    C_MTXOrtho(m44, 0.0f, farg1, 0.0f, farg0, 0.0f, lbl_8054F92C);
    GXSetProjection(m44, 1);
    PSMTXIdentity(m34);
    GXLoadPosMtxImm(m34, 0);
    WGL_SetCurrentMtx(0);

    char* s = lbl_8054E1C8;
    if (*(unsigned char*)(s + 0x130) != 1 || *(long*)(s + 0) != 0) {
        fn_80340370(1);
        *(unsigned char*)(s + 0x130) = 1;
    }
    s = lbl_8054E1C8;
    if (*(unsigned char*)(s + 0x131) != 0 || *(long*)(s + 0) != 0) {
        fn_803403A0(0);
        *(unsigned char*)(s + 0x131) = 0;
    }
    s = lbl_8054E1C8;
    if (*(long*)(s + 0xAC) != 0 || *(long*)(s + 0) != 0) {
        *(long*)(s + 0xAC) = 0;
        fn_8033D240(0);
    }
    s = lbl_8054E1C8;
    if (*(unsigned char*)(s + 0x4) != 0 || *(unsigned char*)(s + 0xC) != 0 || *(long*)(s + 0x8) != 7 ||
        *(long*)(s + 0) != 0) {
        GXSetZMode(0, 7, 0);
        *(unsigned char*)(s + 0x4) = 0;
        *(unsigned char*)(s + 0xC) = 0;
        *(long*)(s + 0x8) = 7;
    }
    s = lbl_8054E1C8;
    if (*(long*)(s + 0) != 0 || *(long*)(s + 0x98) != 1 || *(long*)(s + 0x9C) != 4 || *(long*)(s + 0xA0) != 5) {
        GXSetBlendMode(1, 4, 5, 0);
        *(long*)(s + 0x98) = 1;
        *(long*)(s + 0x9C) = 4;
        *(long*)(s + 0xA0) = 5;
        *(long*)(s + 0xA4) = 0;
    }
    s = lbl_8054E1C8;
    if (*(long*)(s + 0x84) != 4 || *(unsigned char*)(s + 0x88) != 0 || *(long*)(s + 0x8C) != 0 ||
        *(long*)(s + 0x90) != 7 || *(unsigned char*)(s + 0x94) != 0 || *(long*)(s + 0) != 0) {
        fn_8033FBF0(4, 0, 0, 7, 0);
        *(long*)(s + 0x84) = 4;
        *(unsigned char*)(s + 0x88) = 0;
        *(long*)(s + 0x8C) = 0;
        *(long*)(s + 0x90) = 7;
        *(unsigned char*)(s + 0x94) = 0;
    }
    GXLoadTexObj(fontTexObj, 0);
    PSMTXScale(m34s, fw, fw, 1.0f);
    GXLoadTexMtxImm(m34s, 0x1E, 1);
    s = lbl_8054E1C8;
    *(unsigned char*)(s + 0xA9) = 1;
    fn_8033C280(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    s = lbl_8054E1C8;
    if (*(unsigned char*)(s + 0xA8) != 1 || *(long*)(s + 0) != 0) {
        *(unsigned char*)(s + 0xA8) = 1;
        fn_8033E030(1);
    }
    fn_8033E060(4, 0, 0, 0, 0, 0, 2);
    _GXColor c = color;
    fn_8033DF50(4, &c);
    s = lbl_8054E1C8;
    if (*(unsigned char*)(s + 0xAA) != 1 || *(long*)(s + 0) != 0) {
        *(unsigned char*)(s + 0xAA) = 1;
        fn_8033FE20(1);
    }
    GXSetTevOp(0, 0);
    fn_8033FCC0(0, 0, 0, 4);
    memset(lbl_8054E1C8 + 0x34, 0, 0x50);
    GXClearVtxDesc();
    WGL_SetVtxDesc((_GXAttr)9, (_GXAttrType)1);
    WGL_SetVtxDesc((_GXAttr)0xD, (_GXAttrType)1);
}

// Word-wrapped OS-font text (debug / error screen). x, y are in/out positions in units of the 1/scale screen;
// the message is split into at most 64 lines at spaces, tabs and after punctuation, each line is trimmed,
// optionally centred, tabs are stretched to justify centred lines. Returns the height of the text block as a
// fraction of the frame-buffer height.
struct WGL_HW_States { unsigned long w[0x7F]; void Apply(unsigned long mode); };
struct OSFontLine_ {
    const char* start;                      // +0x00
    const char* end;                        // +0x04
    short width;                            // +0x08 pixels
    short tabs;                             // +0x0A tab count
};
extern "C" void GXBegin(unsigned long prim, unsigned long vtxfmt, unsigned short nverts);

// NONMATCHING: 99.1% register allocation only (line cursor / break pointer / y get r29-r31 in another order); logic checked block by block
float K3D_S::OSFontPrintMsgWrap(float& x, float& y, const char* msg, bool centerX, bool centerY, short maxLen) {
    OSFontLine_* cur;
    int px;
    const char* brk;
    int brkW;
    const char* p;
    char ch[2] = " ";
    _GXColor color;
    void* img;
    long tx;
    long ty;
    long w;
    long spaceW;
    long tabW;
    WGL_HW_States saved;
    OSFontLine_ lines[64];
    cur = lines;
    memset(lines, 0, sizeof(lines));
    float sx = fontScaleX;
    float sy = fontScaleY;
    cur->start = msg;
    brk = 0;
    brkW = 0;
    cur->width = x;
    OSGetFontTexture(ch, &img, &tx, &ty, &spaceW);
    ch[0] = '\t';
    OSGetFontTexture(ch, &img, &tx, &ty, &tabW);
    saved = *(WGL_HW_States*)lbl_8054E1C8;
    float scrW = (float)m870 / sx;
    float scrH = (float)m874 / sy;
    OSFontPrintPrepare(scrW, scrH, *(_GXColor*)&fontColor);
    p = msg;
    while (*p != 0 && p - msg < (unsigned short)maxLen) {
        switch (*p) {
        case '\n':
        case '\r':
            cur->end = p;
            cur++;
            cur->start = p + 1;
            brk = 0;
            brkW = 0;
            cur->width = x;
            break;
        case '\t':
            cur->tabs++;
        case ' ':
        case '(':
        case ',':
        case '.':
        case ':':
        case '[':
            brk = p;
            brkW = cur->width;
        default:
            OSGetFontTexture(p, &img, &tx, &ty, &w);
            cur->width = cur->width + w;
            if (brk != 0 && cur->width > scrW) {
                const char* next;
                switch (*brk) {
                case ' ':
                    cur->end = brk;
                    next = brk;
                    break;
                case '\t':
                    cur->tabs--;
                case '(':
                case '[':
                    cur->end = brk;
                    next = brk - 1;
                    break;
                default:
                    next = OSGetFontTexture(brk, &img, &tx, &ty, &w);
                    brk = next;
                    cur->end = next;
                    brkW += w;
                    break;
                }
                cur->width = brkW;
                cur++;
                p = brk;
                cur->start = next;
                brk = 0;
                brkW = 0;
                cur->width = x;
            }
            break;
        }
        p = OSGetFontTexture(p, &img, &tx, &ty, &w);
    }
    cur->end = p;
    int py = y * scrH;
    if (centerY) {
        py = (scrH - (float)(font->cellH * (cur - lines + 1))) / 2.0f;
    }
    cur = lines;
    unsigned short lineH = font->cellH;
    while (cur->width != 0) {
        while (cur->end > cur->start && cur->end[-1] == ' ') {
            cur->width = cur->width - spaceW;
            cur->end--;
        }
        while (cur->start < cur->end && *cur->start == ' ') {
            cur->width = cur->width - spaceW;
            cur->start++;
        }
        if (centerX) {
            px = (scrW - cur->width) / 2.0f;
        } else {
            px = x;
        }
        long tw;
        if (cur->tabs != 0) {
            tw = tabW + (px * 2) / cur->tabs;
            px = x;
        } else {
            tw = tabW;
        }
        p = cur->start;
        while (p != cur->end) {
            if (*p == '\t') {
                w = tw;
                p = OSGetFontTexture(p, &img, &tx, &ty, &w);
            } else {
                p = OSGetFontTexture(p, &img, &tx, &ty, &w);
                SetOSFontTexture(img, (_GXTexMapID)0);
                GXBegin(0x80, 5, 4);
                OSFontDrawCell(px, py, tx, ty);
            }
            px += w;
        }
        py += lineH;
        cur++;
    }
    x = (float)px / scrW;
    y = (float)py / scrH;
    saved.Apply(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    return (float)(cur - lines) * ((float)font->cellH * sy) / (float)m874;
}

// ---- K3D_S::Flip (fn_802988C8): end-of-frame: runs the pending callbacks, copies the EFB to the XFB
// (GXCopyDisp into the next XFB slot), queues the frame for the render thread (RenderQ) and swaps the buffers.
// Defined after queue_length because it uses Queue_ / QItem_ by value.
extern "C" void* fn_802970D4(void* self, unsigned long a, void* b, void* c, void* d, void* e, void* f);
extern "C" void fn_80387A7C();
extern "C" void fn_80027CF8();
extern "C" void fn_8038B740();
extern "C" void fn_80073E84(long);
extern "C" void fn_8033C330();
extern "C" long fn_80024D34();
extern "C" void fn_802D65B0();
extern "C" void fn_802C38E0(unsigned long a, unsigned long b);
extern "C" void fn_8020B248(long);
extern "C" void fn_8020A740(long, long, long);
extern "C" void fn_8020B190(long, long, long, long, long);
extern "C" void fn_80024D24(void* p);
extern "C" void* memset_generic(void* dst, const void* src, unsigned long n);
extern "C" void GXGetCPUFifo(void* fifo);
extern "C" void GXGetFifoPtrs(void* fifo, unsigned long* rd, unsigned long* wr);
extern "C" void GXEnableBreakPt(unsigned long p);
extern "C" void GXSetDispCopySrc(unsigned long l, unsigned long t, unsigned short w, unsigned short h);
extern "C" void GXSetDispCopyDst(unsigned short w, unsigned short h);
extern "C" float GXGetYScaleFactor(unsigned short a, unsigned short b);
extern "C" void GXSetDispCopyYScale(float f);
extern "C" void GXSetCopyFilter(unsigned char aa, const void* pattern, unsigned char vf, const void* vfilter);
extern "C" void GXCopyDisp(void* dst, unsigned long clear);
extern "C" void GXSetDrawSync(unsigned long token);
void WGL_SetColorUpdate(unsigned char on);
void WGL_SetAlphaUpdate(unsigned char on);
void WGL_SetBlendMode(_GXBlendMode a, _GXBlendFactor b, _GXBlendFactor c, _GXLogicOp d);
void WGL_WaitDrawSync();
extern "C" void OSRestoreInterrupts(unsigned long);
extern "C" unsigned long OSDisableInterrupts();
extern Queue_ RenderQ;
extern unsigned long lbl_8054EA98;
extern unsigned long lbl_8054E1E0;
extern unsigned long lbl_8054E1D8;
extern unsigned long lbl_8054E1DC;
extern unsigned long lbl_8054E1E4;
extern unsigned char lbl_8054E1E8;
extern unsigned long lbl_8054E208;
extern unsigned short lbl_8054D278;
extern unsigned long lbl_8054D284;
extern unsigned short lbl_8054D280;
extern unsigned long lbl_8054D270;
extern unsigned long lbl_8054D274;
extern unsigned short lbl_8054D27A;
extern unsigned char lbl_8054D27C[2];
extern unsigned long lbl_8054E1D4;
#define U32AT(p, o) (*(unsigned long*)((char*)(p) + (o)))
#define U16AT(p, o) (*(unsigned short*)((char*)(p) + (o)))
#define U8AT(p, o) (*(unsigned char*)((char*)(p) + (o)))

// NONMATCHING: 99.0% branch layout of the two XFB-swap ternaries (target keeps an empty then-branch + b) and one saved register; logic checked block by block
extern "C" void fn_802988C8(K3D_S* self) {
    if (self->pendingClears != 0) {
        self->vslot7(0x10, 0);
        self->pendingClears = self->pendingClears - 1;
        if (self->pendingClears == 0) {
            if (lbl_8054EA98 == 0) {
                fn_80073E84(0);
            }
        }
    }
    if (U32AT(self, 0x8CC) != 0) {
        void* r = fn_802970D4(self, U32AT(self, 0x8C8), (char*)self + 0x8B4, (char*)self + 0x8B8,
                              (char*)self + 0x8BC, (char*)self + 0x8C0, (char*)self + 0x8C4);
        ((void (*)(void*))U32AT(self, 0x8CC))(r);
        U32AT(self, 0x8CC) = 0;
        fn_800403C4(lbl_804A807C, (char*)r);
    }
    if (U32AT(self, 0x8D8) != 0) {
        unsigned long c = self->u32_PickColor(U32AT(self, 0x8D0), U32AT(self, 0x8D4));
        ((void (*)(unsigned long))U32AT(self, 0x8D8))(c);
        U32AT(self, 0x8D8) = 0;
    }
    fn_80387A7C();
    fn_80027CF8();
    fn_8038B740();
    WGL_SetColorUpdate(1);
    GXSetDispCopySrc(0, 0, self->fbWidth, (unsigned short)self->m874);
    GXSetDispCopyDst(self->fbWidth, self->xfbHeight);
    GXSetDispCopyYScale(GXGetYScaleFactor(self->efbHeight, self->xfbHeight));
    GXSetCopyFilter(self->aa, self->samplePattern, self->vfilterOn != 0, self->vfilter);
    fn_8020B248(0);
    fn_8020A740(1, 3, 1);
    WGL_SetAlphaUpdate(1);
    WGL_SetBlendMode((_GXBlendMode)0, (_GXBlendFactor)1, (_GXBlendFactor)0, (_GXLogicOp)5);
    fn_8020B190(7, 0, 1, 0, 0);
    fn_8033C330();
    if (lbl_8054D27C[(lbl_8054E1D8 - lbl_8054E1E0) != 0]) {
        if (fn_80024D34() != 0) {
            fn_802D65B0();
        }
        if (lbl_8054E1DC != 0) {
            if (lbl_8054E1E0 == lbl_8054E1E4) {
                lbl_8054E1E0 = (lbl_8054E1E0 == lbl_8054E1D8) ? lbl_8054E1DC : lbl_8054E1D8;
            }
        }
        memset_generic((void*)lbl_8054E1E0, (const void*)0x10801080, 0xB3620);
        fn_802C38E0(lbl_8054E1E0, 0xB3620);
        lbl_8054D27C[(lbl_8054E1D8 - lbl_8054E1E0) != 0] = 0;
    }
    char fifo[0x80];                        // GXFifoObj (128 bytes)
    unsigned long rd;
    unsigned long wr;
    GXGetCPUFifo(fifo);
    GXGetFifoPtrs(fifo, &rd, &wr);
    QItem_ item;
    item.w[0] = wr;
    item.w[1] = 0;
    item.w[2] = lbl_8054E1E0;
    unsigned long intr = OSDisableInterrupts();
    enqueue(&RenderQ, &item);
    OSRestoreInterrupts(intr);
    unsigned char brk = lbl_8054E1E8;
    lbl_8054E208 = 0;
    if (brk == 0) {
        lbl_8054E1E8 = 1;
        GXEnableBreakPt(wr);
    }
    if (lbl_8054E1DC == 0) {
        if (lbl_8054D278 != 0) {
            WGL_WaitDrawSync();
        }
        if (lbl_8054D278 != 0) {
            fn_802D65B0();
        }
    }
    if (lbl_8054D284 != 0) {
        lbl_8054D284 = 0;
        GXSetDrawSync(lbl_8054D280);
        if (++lbl_8054D280 > 0xBFFF) {
            lbl_8054D280 = 0;
        }
    }
    GXCopyDisp((char*)lbl_8054E1E0 + 0x500 * U32AT(self, 0x87C), 1);
    fn_8033C330();
    if (lbl_8054E1DC != 0) {
        lbl_8054E1E0 = (lbl_8054E1E0 == lbl_8054E1D8) ? lbl_8054E1DC : lbl_8054E1D8;
    }
    self->frameCount = self->frameCount + 1;
    unsigned short m = lbl_8054D27A;
    lbl_8054D274 = lbl_8054D270;
    if (m != 0xFFFF) {
        self->SwitchBufferMode(m, lbl_8054E1D4);
        lbl_8054D27A = 0xFFFF;
    }
    fn_80024D24((char*)self + 0x1ADD4);
}
// NONMATCHING: 99% register allocation (dead 0x1C0 load lands in r3 instead of r4)
void K3D_S::EnableFrameBufferAlpha() {
    char* st = lbl_8054E1C8;
    (void)*(volatile unsigned long*)(st + 0x1C0);
    if (*(long*)(st + 0x1BC) == 0) {
        fn_80218334(1);
    }
}

void* K3D_S::AFXAlloc(unsigned long n) {
    K3D_S* root = lbl_8054E178;
    return root->afx->FB_pAlloc(n);
}

bool K3D_S::AFXFree(void* p) {
    K3D_S* root = lbl_8054E178;
    return root->afx->FB_bFree(p);
}

// Draws one font cell as a quad: four vertices of (x, y, 0, u, v) written to the GX FIFO (0xCC008000)
// (SDK GXPosition3s16 / GXTexCoord2s16 inlines; the corner sums are computed up front).
typedef union { unsigned char u8; short s16; unsigned short u16; unsigned long u32; float f32; } OSF_WGPipe_;
#define OSF_WGFifo_ (*(volatile OSF_WGPipe_*)0xCC008000)
static inline void OSF_Position3s16(short x, short y, short z) {
    OSF_WGFifo_.s16 = x;
    OSF_WGFifo_.s16 = y;
    OSF_WGFifo_.s16 = z;
}
static inline void OSF_TexCoord2s16(short s, short t) {
    OSF_WGFifo_.s16 = s;
    OSF_WGFifo_.s16 = t;
}
void K3D_S::OSFontDrawCell(int x, int y, int u, int v) {
    OSFont_* f = font;
    unsigned short w = f->cellW;
    unsigned short h = f->cellH;
    short x0 = (short)x;
    short y0 = (short)y;
    short u0 = (short)u;
    short v0 = (short)v;
    short x1 = (short)(x + w);
    short u1 = (short)(u + w);
    short y1 = (short)(y + h);
    short v1 = (short)(v + h);
    OSF_Position3s16(x0, y0, 0);
    OSF_TexCoord2s16(u0, v0);
    OSF_Position3s16(x1, y0, 0);
    OSF_TexCoord2s16(u1, v0);
    OSF_Position3s16(x1, y1, 0);
    OSF_TexCoord2s16(u1, v1);
    OSF_Position3s16(x0, y1, 0);
    OSF_TexCoord2s16(u0, v1);
}

extern "C" unsigned long fn_80299E8C(char* self, unsigned long v) {
    unsigned long* p = (unsigned long*)(self + 0x1ADC4);
    unsigned long old = *p;
    if (v != old) {
        *p = v;
    }
    return old;
}

// ---- K3D_RenderTargetManager_S: pool of render targets per pixel format ----
class K3D_RenderTargetManager_S {
public:
    struct PixFmt_Item_ { K3D_texture* tex; unsigned char used; char pad[3]; };

    class PixFmt_TargetList {
    public:
        ~PixFmt_TargetList();
        PixFmt_Item_* po_FindUnusedRenderTarget(unsigned short w, unsigned short h, unsigned long flags);
        PixFmt_Item_* po_AddRenderTarget(K3D_texture* tex);
        PixFmt_Item_* po_FindUsedRenderTarget(K3D_texture* tex);
        unsigned short count;               // +0x00
        char pad[6];
        PixFmt_Item_* items;                // +0x08 (stride 8)
        PixFmt_TargetList* next;            // +0x0C
    };

    K3D_RenderTargetManager_S();
    virtual void vslot0();
    virtual void vslot1();
    virtual void Release();                 // call offset 0x10 (index 4)
    virtual void vslot3();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();                 // call offset 0x28 (index 10), used by Release
    virtual ~K3D_RenderTargetManager_S();

    void Init(K3D* k);
    void ReleaseUnused();
    PixFmt_TargetList* po_FindTargetList(unsigned char fmt);
    PixFmt_TargetList* po_CreateTargetList(unsigned char fmt);
    K3D_texture* po_GetRenderTarget(char* name, unsigned long a, unsigned short w, unsigned short h,
                                    unsigned char fmt, unsigned long flags, K3D_texture** out);
    void GiveBackRenderTarget(K3D_texture** tex);

    static void operator delete(void* p) { fn_800403C4(lbl_804A807C, (char*)p); }

    unsigned char mA[0x1C];                 // +0x04 (zeroed by Init)
    unsigned char mB[0x1C];                 // +0x20 (set to 1 by Init)
    unsigned char mC[0x1C];                 // +0x3C
    unsigned char mD[0x1C];                 // +0x58
    PixFmt_TargetList* m_list;              // +0x74
    int m_count;                            // +0x78
    K3D* m_k;                               // +0x7C
};

K3D_RenderTargetManager_S::K3D_RenderTargetManager_S() {
    m_list = 0;
    m_count = 0;
}

K3D_RenderTargetManager_S::~K3D_RenderTargetManager_S() {
    Release();
}

void K3D_RenderTargetManager_S::Init(K3D* k) {
    m_k = k;
    for (unsigned long i = 0; i < 0x1C; i++) {
        unsigned char j = (unsigned char)i;
        mA[j] = 0;
        mB[j] = 1;
        mC[j] = 0;
        mD[j] = 0;
    }
}

void K3D_RenderTargetManager_S::Release() {
    vslot9();
    if (m_list) {
        delete m_list;
        m_list = 0;
    }
    m_count = 0;
}

void K3D_RenderTargetManager_S::ReleaseUnused() {
    PixFmt_TargetList* prev = 0;
    PixFmt_TargetList* node = m_list;
    while (node) {
        unsigned long n = 0;
        for (unsigned long k = 0; k < node->count; k++) {
            if (node->items[k].used != 0) {
                break;
            }
            n++;
        }
        if (n == node->count) {
            PixFmt_TargetList* after = node->next;
            if (prev) {
                prev->next = after;
            } else {
                m_list = after;
            }
            node->next = 0;
            delete node;
            node = after;
            m_count--;
        } else {
            prev = node;
            node = node->next;
        }
    }
    if (m_count == 0) {
        m_list = 0;
    }
}

extern "C" void* __ct__11K3D_textureFv(void* self);
extern "C" void* fn_80007368(void* heap);
extern "C" void* fn_800400DC(void* heap, unsigned long size, void* pool);
extern "C" void* fn_800401B0(void* heap, unsigned long size, unsigned long align, void* pool);
extern "C" void fn_8006D598(const char* fmt, ...);
extern "C" void* memset(void* dst, int v, unsigned long n);
extern "C" unsigned long GXGetTexBufferSize(unsigned short w, unsigned short h, unsigned long fmt, unsigned long mip,
                                            unsigned long lod);
extern "C" void GXInitTexObj(void* obj, void* img, unsigned short w, unsigned short h, unsigned long fmt,
                             unsigned long wrapS, unsigned long wrapT, unsigned long mips);
extern "C" void GXInitTexObjLOD(void* obj, unsigned long minF, unsigned long magF, float minLod, float maxLod,
                                float bias, unsigned long biasClamp, unsigned long edgeLod, unsigned long aniso);
inline void* K3D_HeapAlloc_(unsigned long size) {
    return fn_800400DC(lbl_804A807C, size, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
}
inline void* K3D_HeapAllocAlign_(unsigned long size, unsigned long align) {
    return fn_800401B0(lbl_804A807C, size, align, *(void**)((char*)fn_80007368(lbl_804A807C) + 0x24));
}

// NONMATCHING: 99.2% register allocation only (GX format / texture object / buffer get r24-r26 in another order)
// Creates a render target texture: 0x54-byte texture object, GX format from fmt, a 32-byte aligned pixel buffer
// (cleared), and the GX texture object with linear filtering. Counts it in m_count.
inline void K3D_TexSetFlags_(K3D_texture* t, unsigned long set, unsigned long clr) {
    t->u00 |= set;
    t->u00 &= ~clr;
}
inline unsigned long K3D_FlagsMod_(unsigned long v, unsigned long set, unsigned long clr) {
    return (v | set) & ~clr;
}
extern "C" K3D_texture* fn_8029A1CC(K3D_RenderTargetManager_S* self, unsigned short w, unsigned short h,
                         unsigned char fmt, unsigned long flags) {
    void* obj;
    unsigned long size;
    void* data;
    unsigned long gx;
    K3D_texture* tex = (K3D_texture*)K3D_HeapAlloc_(0x54);
    if (tex) {
        tex = (K3D_texture*)__ct__11K3D_textureFv(tex);
    }
    tex->u08 = w;
    tex->u0A = h;
    tex->fmt = fmt;
    tex->u00 = 0;
    K3D_TexSetFlags_(tex, (flags & ~0x0E000000UL) | 0x00060000UL, 0);
    unsigned long old = tex->u00;
    unsigned long nw = K3D_FlagsMod_(old, flags & 0x0E000000UL, 0);
    if (nw != old) {
        tex->u00 = nw;
        tex->CreateSamplerState();
    }
    switch (fmt) {
    case 1:
    case 17:
    case 18:
        gx = 1;
        break;
    case 9:
    case 27:
        gx = 14;
        break;
    case 19:
        gx = 3;
        break;
    case 21:
        gx = 2;
        break;
    case 0:
        gx = 6;
        break;
    default:
        fn_8006D598("Unimplimented texture format type %d for Wii.", fmt);
        gx = 6;
        break;
    }
    obj = K3D_HeapAlloc_(0x20);
    size = GXGetTexBufferSize(w, h, gx, 0, 0);
    data = K3D_HeapAllocAlign_(size, 0x20);
    memset(data, 0, size);
    GXInitTexObj(obj, data, w, h, gx, 0, 0, 0);
    GXInitTexObjLOD(obj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    tex->u04 = obj;
    self->m_count++;
    return tex;
}

K3D_texture* K3D_RenderTargetManager_S::po_GetRenderTarget(char* name, unsigned long a, unsigned short w,
                                                           unsigned short h, unsigned char fmt,
                                                           unsigned long flags, K3D_texture** out) {
    PixFmt_TargetList* list = po_FindTargetList(fmt);
    if (!list) {
        list = po_CreateTargetList(fmt);
    }
    PixFmt_Item_* it = list->po_FindUnusedRenderTarget(w, h, flags);
    if (!it) {
        K3D_texture* tex = fn_8029A1CC(this, w, h, fmt, flags);
        it = list->po_AddRenderTarget(tex);
    }
    it->used = 1;
    return it->tex;
}

void K3D_RenderTargetManager_S::GiveBackRenderTarget(K3D_texture** tex) {
    PixFmt_TargetList* list = po_FindTargetList((*tex)->fmt);
    if (list) {
        PixFmt_Item_* it = list->po_FindUsedRenderTarget(*tex);
        if (it) {
            it->used = 0;
        }
    }
    *tex = 0;
}


