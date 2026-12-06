// Ubisoft Wii system layer: NAND save buffer (unnamed, 0x8038ADFC-0x8038B13C). Packet D0555.
// Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

// Layout of the save buffer object (real offsets, class name unknown).
struct WiiSaveRec { unsigned long f0; unsigned long f4; char rest[0xd8]; };      // 0xe0-byte record, f4 at 0x4
struct WiiSavePair { void* data; unsigned long size; };
struct WiiSaveBuf {
    char pad0[0x44];
    char* buf;                 // 0x44  buffer from the engine heap
    unsigned long used;        // 0x48  bytes appended so far
    char* recs;                // 0x4c  array of 0xe0-byte records
    char pad50[0x8];
    unsigned long bufSize;     // 0x58  size of buf
    long width;                // 0x5c  records per row (index = x + y * width)
    char pad60[4];
    void* p64;                 // 0x64
    char pad68[4];
    WiiSavePair pairs[2];      // 0x6c  stride 8
    long count;                // 0x7c  pairs in use
    char pad80[4];
    unsigned long off84;       // 0x84  offset into recs
    char pad88;
    unsigned char flag89;      // 0x89
    unsigned char flag8a;      // 0x8a
};

extern char lbl_804A807C[];    // engine heap

extern "C" {
void* fn_800401B0(void* heap, unsigned long n, long align, long type);
void fn_800403C4(void* heap, void* p);
char* fn_80388454(char* dst);            // strcpy of the base path
long fn_80388584(char* path, long* out); // NAND file check
void* memset(void* p, int c, unsigned long n);
void* memset_generic(void* p, int c, unsigned long n);
void* memcpy(void* d, const void* s, unsigned long n);
int sprintf(char* d, const char* fmt, ...);
}

extern "C" unsigned long fn_8038ADFC(WiiSaveBuf* s) { return s->off84; }

extern "C" void fn_8038AE04(WiiSaveBuf* s, unsigned long v) { s->off84 = v; }

extern "C" unsigned long fn_8038AE0C(WiiSaveBuf* s) { return s->used; }

extern "C" void fn_8038AE14(WiiSaveBuf* s) { s->used = 0; s->count = 0; }

extern "C" void fn_8038AE24(WiiSaveBuf* s) {
    if (s->buf == 0) {
        s->buf = (char*)fn_800401B0(lbl_804A807C, s->bufSize, 32, 2);
        memset_generic(s->buf, 0, s->bufSize);
        s->used = 0;
        s->count = 0;
    }
}

extern "C" void fn_8038AE8C(WiiSaveBuf* s) {
    if (s->buf) {
        fn_800403C4(lbl_804A807C, s->buf);
        s->buf = 0;
    }
}

extern "C" void fn_8038AED4(WiiSaveBuf* s, const void* src, unsigned long n) {
    memcpy(s->buf + s->used, src, n);
    s->used += n;
}

extern "C" void fn_8038AF1C(WiiSaveBuf* s, void* data, unsigned long size) {
    if (s->count >= 2) return;
    s->pairs[s->count].data = data;
    s->pairs[s->count].size = size;
    s->count++;
}

extern "C" void fn_8038AF54(WiiSaveBuf* s) {
    for (long i = 0; i < s->count; i++) {
        memcpy(s->pairs[i].data, s->buf + s->used, s->pairs[i].size);
        s->used += s->pairs[i].size;
    }
}

extern "C" void* fn_8038AFC8(WiiSaveBuf* s) { return s->p64; }

extern "C" char* fn_8038AFD0(WiiSaveBuf* s) { return s->recs; }

extern "C" unsigned long fn_8038AFD8(WiiSaveBuf* s, long x, long y) {
    return ((WiiSaveRec*)(s->recs + (x + y * s->width) * 0xe0))->f4;
}

extern "C" void fn_8038AFF8(WiiSaveBuf* s, long x, long y, unsigned char v) {
    ((WiiSaveRec*)(s->recs + (x + y * s->width) * 0xe0))->f4 = v;
}

extern "C" void fn_8038B01C(WiiSaveBuf* s, unsigned char v) { s->flag89 = v; }

extern "C" unsigned char fn_8038B024(WiiSaveBuf* s) { return s->flag89; }

extern "C" char* fn_8038B02C(WiiSaveBuf* s) { return s->recs + s->off84; }

extern "C" WiiSaveRec* fn_8038B03C(WiiSaveBuf* s, long x, long y) {
    return (WiiSaveRec*)(s->recs + (x + y * s->width) * 0xe0);
}

extern "C" void fn_8038B058(WiiSaveBuf* s, unsigned char v) { s->flag8a = v; }

extern "C" unsigned char fn_8038B060(WiiSaveBuf* s) { return s->flag8a; }

extern "C" void fn_8038B068(WiiSaveBuf* s, long x, long y, const void* src) {
    memcpy(s->recs + (x + y * s->width) * 0xe0, src, 0xe0);
}

extern "C" long fn_8038B08C() {
    char path[0x40];
    char base[0x40];
    long res;
    fn_80388454(base);
    memset(path, 0, 0x40);
    sprintf(path, "%s/banner.bin", base);
    if (fn_80388584(path, &res) != 0) return 1;
    memset(path, 0, 0x40);
    sprintf(path, "%s/%s/banner.bin", base, "share");
    return fn_80388584(path, &res) != 0;
}

extern "C" long fn_8038B134() { return 0x4000; }
