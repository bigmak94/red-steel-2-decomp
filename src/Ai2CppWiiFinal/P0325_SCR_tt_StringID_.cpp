#include "ai2cpp/scr2cpp.h"

struct SCR_tt_StringID_ {
    unsigned long id;
    unsigned long id2;
    SCR_tt_StringID_& operator=(const SCR_tt_StringID_& o);
};

SCR_tt_StringID_& SCR_tt_StringID_::operator=(const SCR_tt_StringID_& o) {
    id = o.id;
    id2 = o.id2;
    return *this;
}
