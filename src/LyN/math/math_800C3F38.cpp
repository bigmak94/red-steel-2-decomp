// VM stack push of a native record: writes -1 at the top slot and records its address in the slot table.
extern char* lbl_8054DE18;       // VM stack data
extern char** lbl_8054DE1C;      // VM stack: pointer per slot
extern long lbl_8054DE20;        // VM stack: byte offset of the top
extern long lbl_8054DE24;        // VM stack: slot count

extern "C" char* fn_800C3F38(char* pc) {
    *(long*)(lbl_8054DE18 + lbl_8054DE20) = -1;
    lbl_8054DE1C[lbl_8054DE24++] = lbl_8054DE18 + lbl_8054DE20;
    lbl_8054DE20 += 4;
    return pc + 4;
}
