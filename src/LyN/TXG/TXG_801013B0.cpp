// Script API: TXG (text groups). Pilot: only some functions done.
#include "LyN/lyn.h"

struct TXG_Group { char pad[8]; long lineCount; };
extern "C" TXG_Group* fn_800FE94C(long id);

long TXG_LinesGetCount_C(long id) {
    TXG_Group* g = fn_800FE94C(id);
    if (g) return g->lineCount;
    return 0;
}
