// Script API: SCR main object accessor (0x800F0BEC).
#include "LyN/lyn.h"

extern void* lbl_8054DDF0;                                       // script context; the per-main slots are at +0x23808 / +0x23810

OBJ* SCR_ObjMe_C() { return *(OBJ**)((char*)lbl_8054DDF0 + 0x23808); }
