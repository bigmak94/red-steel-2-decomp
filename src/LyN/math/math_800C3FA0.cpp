// VM stack helpers: two discarded pops, a manual pop of one 4-byte slot, then a pop; TIME_GetDT native.
extern long lbl_8054DE20;        // VM stack: byte offset of the top
extern long lbl_8054DE24;        // VM stack: slot count

extern "C" long fn_8007E2C0();   // VM pop (long)
void TIME_GetDT(unsigned long* out);

extern "C" char* fn_800C3FA0(char* pc) {
    fn_8007E2C0();
    fn_8007E2C0();
    lbl_8054DE20 -= 4;
    lbl_8054DE24 -= 1;
    fn_8007E2C0();
    return pc + 4;
}

extern "C" void fn_800C3FF0(unsigned long* out) {
    fn_8007E2C0();
    TIME_GetDT(out);
}
