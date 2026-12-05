// CAM setup: registers three callbacks (fn_800B58DC, fn_800B5ADC, fn_800B5698) with the IO set
// lbl_804B2904, each keyed by the 16-bit id at +0x0A of the object plus 0x00C8/0x00C9/0x00CA << 16.
#include "LyN/lyn.h"

extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80025B18(void* o, unsigned long key, void* payload);
extern char lbl_804B2904[0x28];
extern "C" char* fn_800B58DC(char* pc);
extern "C" char* fn_800B5ADC(char* pc);
extern "C" char* fn_800B5698(char* pc);

extern "C" void fn_800B55BC(char* self) {
    void* buf1[3];
    void* buf2[3];
    void* buf3[3];

    memset(buf1, 0, 12);
    buf1[0] = (void*)fn_800B58DC;
    buf1[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00C80000);
    fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00C80000, buf1);

    memset(buf2, 0, 12);
    buf2[0] = (void*)fn_800B5ADC;
    buf2[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00C90000);
    fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00C90000, buf2);

    memset(buf3, 0, 12);
    buf3[0] = (void*)fn_800B5698;
    buf3[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00CA0000);
    fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00CA0000, buf3);
}
