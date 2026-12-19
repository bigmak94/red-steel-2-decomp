// pscheck selftest: copy of the MTH_M_VecCopy macro (include/LyN/lyn.h).
// Shape: a #define whose replacement text holds the asm (it has to be a macro: CodeWarrior never inlines a
// function that contains an asm block). The alternative is two #defines; the harness wraps each in a
// function of its own, with the parameter types taken from the register variables of the macro.
struct MTH_tt_Vector3 { float x, y, z; };

#ifdef __MWERKS__
#define MTH_M_VecCopy(d, s) { register MTH_tt_Vector3* _d = (d); register const MTH_tt_Vector3* _s = (s);     asm { psq_l f0, 0(_s), 0, 0; psq_st f0, 0(_d), 0, 0; psq_l f0, 8(_s), 1, 0; psq_st f0, 8(_d), 1, 0 } }
#else
// PORT NOTE: plain C form of the paired-single macro above (tools/pscheck).
#define MTH_M_VecCopy(d, s) { *(d) = *(s); }
#endif
