// Script API: SCR main actor setter (0x800F0C84).
#include "LyN/lyn.h"

extern OBJ* lbl_804B28E8[7];                                     // main actor table, 7 pointers (0x1C bytes)

void SCR_MainActorSet_C(long i, OBJ* o) { lbl_804B28E8[i] = o; }
