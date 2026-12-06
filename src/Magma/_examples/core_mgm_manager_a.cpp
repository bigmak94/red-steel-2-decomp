// VERIFIED example (100%), mode core: MGM_Manager 'Unable to find page' error path (0x80394608): crclr = variadic call.
#include "mgm_mode_core.h"
extern "C" void fn_800D196C(const char*, ...);
extern "C" void fn_80175DB4(const char*, ...);
extern "C" long fn_8039436C();
extern "C" void fn_803D2C30();
extern char lbl_80447AB0[], lbl_80447CE4[];
struct Mgr { char pad[0x148]; long x; };
extern "C" void fn_80394608(Mgr* m, long a) {
    if (m->x != 0) { fn_800D196C(lbl_80447AB0); return; }
    if (fn_8039436C()) { fn_803D2C30(); return; }
    fn_80175DB4(lbl_80447CE4, a);
}
