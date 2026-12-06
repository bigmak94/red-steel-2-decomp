// Flags of the first part of Magma (0x8038DCE4-~0x8039F000: Buffer/MGM_Manager/MGM_Render/utilities, plus a few
// later size-optimised TUs): -O4,s with the peephole optimizer ON and scheduling ON. The "magma" profile is
// -O4,p without scheduling and peephole, so put this include FIRST in every file marked "core".
#ifndef MGM_MODE_CORE_H
#define MGM_MODE_CORE_H
#pragma optimize_for_size on
#pragma scheduling on
#pragma peephole on
#endif
