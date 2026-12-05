// VM stack pop of one 12-byte record and one slot.
extern long lbl_8054DE20;        // VM stack: byte offset of the top
extern long lbl_8054DE24;        // VM stack: slot count

extern "C" char* fn_800C3F80(char* pc) {
    lbl_8054DE20 -= 0xC;
    lbl_8054DE24 -= 1;
    return pc + 4;
}
