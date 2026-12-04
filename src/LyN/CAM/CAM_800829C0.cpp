// Script API: CAM view lookup. A view is an array of 0xA4-byte records at universe+0x77B4.
#include "LyN/lyn.h"

struct CAM_View { char pad[0x9c]; unsigned long flags; };

extern "C" CAM_View* fn_800829C0(void* universe, long id) {
    return (CAM_View*)((char*)universe + 0x77B4 + id * 0xA4);
}
