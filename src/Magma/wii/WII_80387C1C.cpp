// Ubisoft Wii system layer: RVL_GameName (game name / NAND banner strings per language). Packet D0552 (part 2), 0x80387C1C-0x80387D94.
// Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

extern "C" {
unsigned char SCGetLanguage();
void ENCInitContext(void* ctx);
void ENCSetExternalEncoding(void* ctx, const char* name);
void ENCConvertToInternalEncoding(void* ctx, char* dst, long* dstLen, const char* src, long* srcLen);
}
// Language tables: [lang] = game name, [10 + lang] = banner title source, [20 + lang] = banner comment source.
extern const char* lbl_80495B48[];
extern char lbl_8052FB00[0xc0];         // converted NAND strings: +0x00 game name, +0x40 banner title, +0x80 banner comment
extern char lbl_8052FB40[0x40];
extern char lbl_8052FB80[0x40];

class RVL_GameName {
public:
    static const char* pszGetGameName();
    static char* pszGetGameNandBannerTitle();
    static char* pszGetGameNandBannerComment();
    static void Init();
};

const char* RVL_GameName::pszGetGameName() {
    unsigned long lang = SCGetLanguage();
    return lbl_80495B48[lang];
}

char* RVL_GameName::pszGetGameNandBannerTitle() {
    return lbl_8052FB40;
}

char* RVL_GameName::pszGetGameNandBannerComment() {
    return lbl_8052FB80;
}

// NONMATCHING: 70.5% stack frame 0x60 (target 0x50) and table pointers computed above the call sequence in the original
// Converts the three game strings of the current language into the NAND buffers (Shift-JIS, ISO-8859-1, Chinese, Korean).
void RVL_GameName::Init() {
    char ctx[0x1c];
    ENCInitContext(ctx);
    unsigned long lang = SCGetLanguage();
    switch (lang) {
    case 1: case 2: case 3: case 4: case 5: case 6:
        ENCSetExternalEncoding(ctx, "iso88591");
        break;
    case 7: case 8:
        ENCSetExternalEncoding(ctx, "chinese");
        break;
    case 0:
        ENCSetExternalEncoding(ctx, "shiftjis");
        break;
    case 9:
        ENCSetExternalEncoding(ctx, "korean");
        break;
    }
    long ln[6];                                   // ln[4..5] = call 0 (0x18/0x1c), ln[2..3] = call 1, ln[0..1] = call 2
    ln[4] = 0x40; ln[5] = -1;
    ENCConvertToInternalEncoding(ctx, lbl_8052FB00, &ln[4], lbl_80495B48[lang], &ln[5]);
    ln[2] = 0x40; ln[3] = -1;
    ENCConvertToInternalEncoding(ctx, lbl_8052FB00 + 0x40, &ln[2], lbl_80495B48[10 + lang], &ln[3]);
    ln[0] = 0x40; ln[1] = -1;
    ENCConvertToInternalEncoding(ctx, lbl_8052FB00 + 0x80, &ln[0], lbl_80495B48[20 + lang], &ln[1]);
}
