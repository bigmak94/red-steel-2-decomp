// Script API: RAY (ray casts). Pilot: only some functions done.
#include "LyN/lyn.h"

struct RAY_Hdr { char pad[0xa]; unsigned short type; };
struct RAY_MatA { long f0, f4, f8, fc, f10, pad[(0x34 - 0x14) / 4], f34; };
struct RAY_MatB { long f0, f4, f8, fc; };
struct RAY_Result { char pad[0x38]; RAY_MatA* a; RAY_MatB* b; long mat; RAY_Hdr* hdr; };
extern RAY_Result lbl_804AC478;     // last ray-cast result
#define G lbl_804AC478

long RAY_GMat_Geti_C(long id) {
    if (!G.hdr) return 0;
    switch (id) {
    case 6: return G.mat;
    case 0: if (G.hdr->type != 0x14 || !G.a) return 0; return G.a->f0;
    case 1: if (G.hdr->type != 0x14 || !G.a) return 0; return G.a->f34;
    case 3: if (G.hdr->type != 0x14 || !G.a) return 0; return G.a->f8;
    case 4: if (G.hdr->type != 0x14 || !G.a) return 0; return G.a->fc;
    case 5: if (G.hdr->type != 0x14 || !G.a) return 0; return G.a->f10;
    case 7: if (G.hdr->type != 0x14 || !G.b) return 0; return G.b->f0;
    case 2: if (G.hdr->type != 0x14 || !G.b) return 0; return G.b->f4;
    case 8: if (G.hdr->type != 0x14 || !G.b) return 0; return G.b->f8;
    case 9: if (G.hdr->type != 0x14 || !G.b) return 0; return G.b->fc;
    }
    return 0;
}
#undef G
