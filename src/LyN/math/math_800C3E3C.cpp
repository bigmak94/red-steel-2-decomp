// NOX script natives setup: registers four key/callback pairs with the IO set lbl_804B2904.
// Each key is the 16-bit value at +0x0A of the object plus 0x0032/0x0064/0x00C8/0x00D1 << 16.
extern "C" void* memset(void* p, int c, unsigned long n);
extern "C" void fn_80025B18(void* o, unsigned long key, void* payload);
extern char lbl_804B2904[0x28];
extern "C" char* fn_800C3F38(char* pc);
extern "C" char* fn_800C3F80(char* pc);
extern "C" char* fn_800C3FA0(char* pc);
extern "C" char* fn_800C3FF0(char* pc);

extern "C" void fn_800C3E3C(char* self) {
    void* buf1[3];
    void* buf2[3];
    void* buf3[3];
    void* buf4[3];

    memset(buf1, 0, 12);
    buf1[0] = (void*)fn_800C3F38;
    buf1[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00320000);
    fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00320000, buf1);

    memset(buf2, 0, 12);
    buf2[0] = (void*)fn_800C3F80;
    buf2[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00640000);
    fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00640000, buf2);

    memset(buf3, 0, 12);
    buf3[0] = (void*)fn_800C3FA0;
    buf3[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00C80000);
    fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00C80000, buf3);

    memset(buf4, 0, 12);
    buf4[0] = (void*)fn_800C3FF0;
    buf4[1] = (void*)(*(unsigned short*)(self + 0xa) + 0x00D10000);
    fn_80025B18(lbl_804B2904, *(unsigned short*)(self + 0xa) + 0x00D10000, buf4);
}
