// Shared declarations for the LyN engine sources (main.dol). Keep this header SMALL and only add things
// that are verified (see docs/MAIN_DOL_GUIDE.md). Engine files are compiled with tools/fmatch_flags.json "main".
#ifndef LYN_LYN_H
#define LYN_LYN_H

struct MTH_tt_Vector3 { float x, y, z; };
struct MTH_tt_Matrix44 { float m[4][4]; };

// Opaque engine object types used by the script API (_C functions). Layouts are not known yet.
struct OBJ; struct SCR; struct ACT; struct DYN; struct EVE; struct VIS; struct MDF; struct SKL; struct ZDE;
struct GRP; struct GRI; struct TRG; struct SNL; struct SNK; struct COB; struct VIF; struct BVO; struct LIG;
struct GBV; struct TBO; struct K3D_material; struct MTH_tt_Curve; struct ViD_tt_Stock_;

// 12-byte vector copy written as paired-single asm DIRECTLY in the function body (verified on 15 CAM functions).
// It must be a macro, not an inline function: CodeWarrior never auto-inlines a function that contains an asm
// block, and the original callers of e.g. CAM_ViewPosGet_C call it (bl) instead of inlining it.
// Asm operands must be register variables, hence the block with _d/_s.
#define MTH_M_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s);     asm { psq_l f0, 0(_s), 0, 0; psq_st f0, 0(_d), 0, 0; psq_l f0, 8(_s), 1, 0; psq_st f0, 8(_d), 1, 0 } }

#endif
