// Ubisoft Wii system layer: RVL_Messages (language index, game-name registration). Packet D0552 (part 1), 0x80387B74-0x80387C1C.
// Compiled with the engine flags (-O4,s -opt nopeephole): see src/Magma/include/mgm_mode_wii.h.
#include "mgm_mode_wii.h"

extern "C" {
unsigned char SCGetLanguage();
char* strcpy(char* dst, const char* src);
}
extern char ms_szGameName__12RVL_Messages[0x40];       // RVL_Messages::ms_szGameName (game name, filled by RegisterGameName)

class RVL_Messages {
public:
    static unsigned long eGetLanguage();
    static void RegisterGameName(const char* name);
};

// SCGetLanguage() -> message-table index: 0..5 map to themselves, 6..9 and out of range to 1.
unsigned long RVL_Messages::eGetLanguage() {
    unsigned char lang = SCGetLanguage();
    switch (lang) {
    case 0: return 0;
    case 4: return 4;
    case 1: return 1;
    case 3: return 3;
    case 5: return 5;
    case 2: return 2;
    case 6: return 1;
    case 7: return 1;
    case 8: return 1;
    case 9: return 1;
    default: return 1;
    }
}

void RVL_Messages::RegisterGameName(const char* name) {
    strcpy(ms_szGameName__12RVL_Messages, name);
}
