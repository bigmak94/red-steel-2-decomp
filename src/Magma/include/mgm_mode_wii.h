// Flags of the Ubisoft Wii system layer (RVL_*, 0x80385988-0x8038DCE4): the engine flags
// (-O4,s -opt nopeephole). The "magma" profile of tools/fmatch_flags.json is -O4,p without scheduling and
// peephole, so put this include FIRST in every file of that layer.
#ifndef MGM_MODE_WII_H
#define MGM_MODE_WII_H
#pragma optimize_for_size on
#pragma scheduling on
#pragma peephole off
#endif
