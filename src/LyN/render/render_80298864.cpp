// Render thread cleanup, 5-slot QItem_ queue, K3D font cell writer, AFX buffer wrappers and the
// K3D_RenderTargetManager_S (render target pool) functions of the K3D_init_WII.cpp unit.

struct K3D;
struct K3D_texture { char pad[0x10]; unsigned char fmt; };
struct OSFont_ { char pad[0x10]; unsigned short cellW; unsigned short cellH; };
class AFX_S_Buffers {
public:
    void* FB_pAlloc(unsigned long n);
    bool FB_bFree(void* p);
};

class K3D_S {
public:
    void EnableFrameBufferAlpha();
    static void* AFXAlloc(unsigned long n);
    static bool AFXFree(void* p);
    void OSFontDrawCell(int x, int y, int u, int v);
    char pad0[0x1AD94];
    OSFont_* font;                          // +0x1AD94
    char pad1[0x1AFA8 - 0x1AD98];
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

// ---- K3D_S small accessors ----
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

// Draws one font cell as a quad: four vertices of (x, y, 0, u, v) written to the GX FIFO (0xCC008000).
// NONMATCHING: 78% register allocation (same 20 FIFO stores in the same order, but the operands use other registers and a 0x20 frame)
void K3D_S::OSFontDrawCell(int x, int y, int u, int v) {
    unsigned short pw = font->cellW;
    unsigned short ph = font->cellH;
    volatile short* fifo = (volatile short*)0xCC008000;
    *fifo = (short)x;
    *fifo = (short)y;
    *fifo = 0;
    *fifo = (short)u;
    *fifo = (short)v;
    *fifo = (short)(x + pw);
    *fifo = (short)y;
    *fifo = 0;
    *fifo = (short)(u + pw);
    *fifo = (short)v;
    *fifo = (short)(x + pw);
    *fifo = (short)(y + ph);
    *fifo = 0;
    *fifo = (short)(u + pw);
    *fifo = (short)(v + ph);
    *fifo = (short)x;
    *fifo = (short)(y + ph);
    *fifo = 0;
    *fifo = (short)u;
    *fifo = (short)(v + ph);
}

// NONMATCHING: 96% register allocation (target addresses the field through a temp in r5 and loads into r3)
extern "C" void fn_80299E8C(char* self, unsigned long v) {
    unsigned long* p = (unsigned long*)(self + 0x1ADC4);
    if (v != *p) {
        *p = v;
    }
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

extern "C" K3D_texture* fn_8029A1CC(K3D_RenderTargetManager_S* self, unsigned short w, unsigned short h,
                                    unsigned char fmt, unsigned long flags);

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

// Not written yet (packet D0137): fn_802988C8 (K3D_S::Flip), b_CreateDriver, OSFontInit,
// OSFontPrintPrepare, OSFontPrintMsgWrap, OSFontPrintErrorMsg, SetOSFontTexture, fn_8029A1CC.
