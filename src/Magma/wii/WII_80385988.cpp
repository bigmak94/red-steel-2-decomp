// Ubisoft Wii system layer: RVL_Tpl (texture palette wrapper). Pilot packet D0550 (part 1), 0x80385988-0x80385D5C.
// Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

struct TPLHeader {
    unsigned short height, width;      // 0x0, 0x2
    unsigned long format;              // 0x4
    char* data;                        // 0x8
    unsigned long wrapS, wrapT;        // 0xC, 0x10
    unsigned long minFilter, magFilter;// 0x14, 0x18
    float LODBias;                     // 0x1C
    unsigned char edgeLODEnable;       // 0x20
    unsigned char minLOD, maxLOD;      // 0x21, 0x22
    unsigned char unpacked;            // 0x23
};
struct TPLClutHeader {
    unsigned short numEntries;         // 0x0
    unsigned char unpacked;            // 0x2
    unsigned char pad8;
    unsigned long format;              // 0x4
    char* data;                        // 0x8
};
struct TPLDescriptor { TPLHeader* textureHeader; TPLClutHeader* CLUTHeader; };
struct TPLPalette { unsigned long versionNumber, numDescriptors; TPLDescriptor* descriptorArray; };
struct _GXTexObj; struct _GXTlutObj;

extern "C" {
TPLDescriptor* TPLGet(TPLPalette*, unsigned long);
void GXInitTexObj(_GXTexObj*, void*, unsigned short, unsigned short, unsigned long, unsigned long, unsigned long, unsigned char);
void GXInitTexObjCI(_GXTexObj*, void*, unsigned short, unsigned short, unsigned long, unsigned long, unsigned long, unsigned char, unsigned long);
void GXInitTexObjLOD(_GXTexObj*, unsigned long, unsigned long, float, float, float, unsigned char, unsigned char, unsigned long);
void GXInitTlutObj(_GXTlutObj*, void*, unsigned long, unsigned short);
void GXLoadTlut(_GXTlutObj*, unsigned long);
unsigned long CXGetUncompressedSize(void*);
void CXUncompressLZ(void*, void*);
void DCFlushRange(void*, unsigned long);
void* fn_8003D048(const char*, long);                 // DVD/file open (path, flags)
unsigned long long fn_8003DDA4(void* file);           // file length
void fn_8003D550(void* file, void* buf, unsigned long n);   // read
void fn_8003D370(void* file);                         // close
void* fn_800401B0(void* heap, unsigned long n, long align, long type);   // heap alloc
void fn_800403C4(void* heap, void* p);                // heap free
}
extern char lbl_804A807C[];                           // engine heap

class RVL_Tpl {
public:
    TPLPalette* pal;                                  // 0x0
    unsigned char owned;                              // 0x4
    RVL_Tpl();
    void Init(TPLPalette*);
    long Init(char*, bool);
    void InitTexture(unsigned int, _GXTexObj*, _GXTlutObj*);
    void UnpackTexPalette(TPLPalette*);
    void Release();
};

RVL_Tpl::RVL_Tpl() { pal = 0; owned = 0; }

void RVL_Tpl::Init(TPLPalette* p) { UnpackTexPalette(p); pal = p; }

// NONMATCHING: 98.9% register allocation only (compressed/pad/file take r28/r29/r30 in another order)
long RVL_Tpl::Init(char* name, bool compressed) {
    void* f = fn_8003D048(name, 0);
    if (f == 0) { pal = 0; return -1; }
    unsigned long long len = fn_8003DDA4(f);
    unsigned long sz = ((unsigned long*)&len)[1];
    unsigned long pad = (sz + 31) & ~31UL;
    if (compressed) {
        void* tmp = fn_800401B0(lbl_804A807C, pad, 32, 2);
        fn_8003D550(f, tmp, pad);
        unsigned long un = CXGetUncompressedSize(tmp);
        pal = (TPLPalette*)fn_800401B0(lbl_804A807C, un, 32, 2);
        CXUncompressLZ(tmp, pal);
        DCFlushRange(pal, un);
        fn_800403C4(lbl_804A807C, tmp);
    } else {
        pal = (TPLPalette*)fn_800401B0(lbl_804A807C, pad, 32, 2);
        fn_8003D550(f, pal, pad);
    }
    fn_8003D370(f);
    UnpackTexPalette(pal);
    owned = 1;
    return 0;
}

void RVL_Tpl::InitTexture(unsigned int id, _GXTexObj* tex, _GXTlutObj* tlut) {
    TPLDescriptor* d = TPLGet(pal, id);
    TPLHeader* h = d->textureHeader;
    unsigned char mip = (h->minLOD != h->maxLOD);
    if (h->format - 8 <= 1) {
        GXInitTexObjCI(tex, h->data, h->width, h->height, h->format, h->wrapS, h->wrapT, mip, 0);
        TPLClutHeader* c = d->CLUTHeader;
        GXInitTlutObj(tlut, c->data, c->format, c->numEntries);
        GXLoadTlut(tlut, 0);
    } else {
        GXInitTexObj(tex, h->data, h->width, h->height, h->format, h->wrapS, h->wrapT, mip);
    }
    h = d->textureHeader;
    GXInitTexObjLOD(tex, h->minFilter, h->magFilter, (float)h->minLOD, (float)h->maxLOD, h->LODBias, 0, h->edgeLODEnable, 0);
}

void RVL_Tpl::UnpackTexPalette(TPLPalette* p) {
    unsigned short i;
    if (p->versionNumber != 0x20AF30) return;
    p->descriptorArray = (TPLDescriptor*)((unsigned long)p->descriptorArray + (unsigned long)p);
    for (i = 0; i < p->numDescriptors; i++) {
        if (p->descriptorArray[i].textureHeader) {
            p->descriptorArray[i].textureHeader = (TPLHeader*)((unsigned long)p + (unsigned long)p->descriptorArray[i].textureHeader);
            if (!p->descriptorArray[i].textureHeader->unpacked) {
                p->descriptorArray[i].textureHeader->data = (char*)((unsigned long)p + (unsigned long)p->descriptorArray[i].textureHeader->data);
                p->descriptorArray[i].textureHeader->unpacked = 1;
            }
        }
        if (p->descriptorArray[i].CLUTHeader) {
            p->descriptorArray[i].CLUTHeader = (TPLClutHeader*)((unsigned long)p + (unsigned long)p->descriptorArray[i].CLUTHeader);
            if (!p->descriptorArray[i].CLUTHeader->unpacked) {
                p->descriptorArray[i].CLUTHeader->data = (char*)((unsigned long)p + (unsigned long)p->descriptorArray[i].CLUTHeader->data);
                p->descriptorArray[i].CLUTHeader->unpacked = 1;
            }
        }
    }
}

void RVL_Tpl::Release() {
    if (owned && pal) {
        fn_800403C4(lbl_804A807C, pal);
        pal = 0;
    }
}
