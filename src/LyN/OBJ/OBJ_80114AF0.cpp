// Script API: OBJ. Pilot: only some functions done.
#include "LyN/lyn.h"

struct OBJ_List { OBJ** items; long count; };
struct OBJ_ { char pad[0xc]; OBJ_List* children; };

long OBJ_ChildrenGet_C(OBJ* obj, OBJ** out, long max) {
    OBJ_* o = (OBJ_*)obj;
    if (o->children) {
        long n;
        for (n = 0; n < o->children->count && n < max; n++) out[n] = o->children->items[n];
        return n;
    }
    return 0;
}
