// pscheck selftest: copy of MTH_Vec2CrossProductPts (src/LyN/MTH/MTH_8003A620.cpp).
// Shape: an asm block whose result is a register variable that C code returns; ps_muls1 (multiply by the
// second half) and a scalar fsubs on paired registers; four pointers of one type, any of which may be the
// same object. Alternative around the whole body.
struct MTH_tt_Vector2 { float x, y; };

// z component of the cross product of (a - b) and (c - d), paired-single math
float MTH_Vec2CrossProductPts(const MTH_tt_Vector2* a, const MTH_tt_Vector2* b, const MTH_tt_Vector2* c,
                              const MTH_tt_Vector2* d) {
#ifdef __MWERKS__
    register float p, q, ab, cd, r;
    register const MTH_tt_Vector2* pa = a;
    register const MTH_tt_Vector2* pb = b;
    register const MTH_tt_Vector2* pc = c;
    register const MTH_tt_Vector2* pd = d;
    asm {
        psq_l p, 0(pa), 0, 0
        psq_l q, 0(pb), 0, 0
        ps_sub ab, p, q
        psq_l p, 0(pc), 0, 0
        psq_l q, 0(pd), 0, 0
        ps_sub cd, p, q
        ps_muls1 p, ab, cd
        ps_muls1 q, cd, ab
        fsubs r, p, q
    }
    return r;
#else
    // PORT NOTE: plain C form of the paired-single code above (tools/pscheck).
    float abx = a->x - b->x;
    float aby = a->y - b->y;
    float cdx = c->x - d->x;
    float cdy = c->y - d->y;
    return abx * cdy - cdx * aby;
#endif
}
