// Flags of edgeAnim (0x8041E4A8-0x8042216C, Sony EDGE animation library built by Ubisoft): speed optimisation
// (-O4,p) with scheduling ON and peephole ON, like the SDK. The "magma" profile of tools/fmatch_flags.json has
// scheduling and peephole OFF, so put this include FIRST in every file marked "edge".
#ifndef MGM_MODE_EDGE_H
#define MGM_MODE_EDGE_H
#pragma optimize_for_size off
#pragma scheduling on
#pragma peephole on
#endif
