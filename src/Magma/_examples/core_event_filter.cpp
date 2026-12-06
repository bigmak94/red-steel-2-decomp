// NOT exact (62%), mode core: event-code filter (0x8038FCA0). Cases 6/7 are `||` chains that the original compiles into
// one bool temporary per `||` (`li rN,1 ... beq L; li rN,0; L: cmpwi rN,0; bne`): the source probably tests each code in a
// separate inline helper and ORs the results.
#include "mgm_mode_core.h"
extern "C" bool fn_8038FCA0(void* self, unsigned long k, long* d) {
    switch (k) {
    case 0: return d[0] == 0x26;
    case 1: return d[0] == 0x28;
    case 2: return d[0] == 0x25;
    case 3: return d[0] == 0x27;
    case 4: return d[0] == 0x24;
    case 5: return d[0] == 0x23;
    case 6: { long v = d[0]; return v == 0x100 || v == 0x200 || v == 0x300 || v == 0x600 || v == 0x500 || v == 0xd; }
    case 7: { long v = d[0]; return v == 0x10a || v == 0x101 || v == 0x20a || v == 0x201 || v == 0x302 || v == 0x601 || v == 0x501; }
    }
    return false;
}
