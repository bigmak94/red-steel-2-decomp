// BackgroundVideO (Bink background videos). Pilot: only some functions done.
#include "LyN/lyn.h"

struct BVO_Mgr { char pad[0x20]; void* player; char pad2[0x4c - 0x24]; char* items; unsigned long stride; long x54; unsigned long count; };
struct Universe { char pad[0x9cc0]; void* x9cc0; };
extern Universe* lbl_8054DD84;
extern "C" void* fn_802726B4(void*);
extern "C" void fn_801766E4(BVO_Mgr*, void*, long);
extern "C" void fn_802723FC(void*);
extern "C" long fn_802724AC(void*);
extern "C" void fn_801B6388(void*, long);
extern "C" void fn_8017616C(BVO_Mgr*, unsigned long);
extern "C" int fn_8003C590(char* buf, const char* fmt, ...);    // sprintf
extern "C" void fn_800D196C(const char* fmt, ...);             // error report

extern "C" long fn_80175E4C(BVO_Mgr* m, unsigned long idx) {
    if (m->player) {
        if (idx < m->count) {
            void* it = *(void**)(m->items + idx * m->stride);
            if (it) {
                if (it != fn_802726B4(m->player)) fn_801766E4(m, it, 0);
                fn_802723FC(m->player);
                if (fn_802724AC(m->player)) fn_801B6388(lbl_8054DD84->x9cc0, 0);
                else fn_8017616C(m, idx);
                return 1;
            }
        } else {
            char buf[0x100];
            fn_8003C590(buf, "[BackgroundVideO]ERR0005: Invalid Bink Index: %i\n", idx);
            fn_800D196C(buf);
        }
    }
    return 0;
}
