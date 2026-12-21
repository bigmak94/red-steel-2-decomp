// Ubisoft Wii system layer: RVL_GameName (game name / NAND banner strings per language). Packet D0552 (part 2), 0x80387C1C-0x80387D94.
// Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

// Same layout as the Wii ENCContext in encutility.h.
struct ENCContext {
    unsigned int encoding, breakType, state;
    unsigned short unmapped, invalid;
};

extern "C" {
unsigned char SCGetLanguage();
int ENCInitContext(ENCContext* ctx);
int ENCSetExternalEncoding(ENCContext* ctx, const char* name);
int ENCConvertToInternalEncoding(ENCContext* ctx, char* dst, long* dstLen, const char* src, long* srcLen);
}
// Each row has ten languages, in order of game name, banner title and banner comment.
extern const char* lbl_80495B48[3][10];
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
    return lbl_80495B48[0][lang];
}

char* RVL_GameName::pszGetGameNandBannerTitle() {
    return lbl_8052FB40;
}

char* RVL_GameName::pszGetGameNandBannerComment() {
    return lbl_8052FB80;
}

static inline void convertName(ENCContext* ctx, char* dst, const char* src) {
    long dstLength = 0x40;
    long srcLength = -1;
    ENCConvertToInternalEncoding(ctx, dst, &dstLength, src, &srcLength);
}

#pragma push
#pragma opt_propagation off
// NONMATCHING: 92.8% the first table and buffer addresses lack the original zero-offset adds.
void RVL_GameName::Init() {
    ENCContext ctx;
    const char* (*table)[10] = lbl_80495B48;
    char* buffers = lbl_8052FB00;
    ENCInitContext(&ctx);
    unsigned long lang = SCGetLanguage();
    switch (lang) {
    case 0:
        ENCSetExternalEncoding(&ctx, "shiftjis");
        break;
    case 1: case 2: case 3: case 4: case 5: case 6:
        ENCSetExternalEncoding(&ctx, "iso88591");
        break;
    case 7: case 8:
        ENCSetExternalEncoding(&ctx, "chinese");
        break;
    case 9:
        ENCSetExternalEncoding(&ctx, "korean");
        break;
    }
    convertName(&ctx, buffers, table[0][lang]);
    const char** title = table[1];
    convertName(&ctx, buffers + 0x40, title[lang]);
    const char** comment = table[2];
    convertName(&ctx, buffers + 0x80, comment[lang]);
}
#pragma pop
