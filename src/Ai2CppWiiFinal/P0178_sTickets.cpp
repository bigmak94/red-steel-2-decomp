#include "ai2cpp/scr2cpp.h"

// Implicit (compiler-generated) copy assignment: __as__8sTicketsFRC8sTickets.
class sTickets {
public:
    long f00;
    long f04;
    long f08;
    long f0C;
    float f10;
    long f14;
    long f18;
    long objs[32];      // 0x1C..0x9B
    long f9C;
    float fA0;
    long fA4;
    long fA8;
    long fAC;
    float fB0;
    float fB4;
    float fB8;
};

// Odr-use so that the implicit __as__ is emitted in this translation unit.
void sTickets_CopyForEmit(sTickets& a, const sTickets& b) { a = b; }
