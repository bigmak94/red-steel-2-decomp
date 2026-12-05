// VM stack push of a native record: writes -1 at the top slot and records its address in the slot table.
extern char* lbl_8054DE18;       // VM stack data
extern char** lbl_8054DE1C;      // VM stack: pointer per slot
extern long lbl_8054DE20;        // VM stack: byte offset of the top
extern long lbl_8054DE24;        // VM stack: slot count

// NONMATCHING: 85.6% logic exact; register allocation of the slot index and the table pointer differs
extern "C" char* fn_800C3F38(char* pc) {
    char** table;
    long next;
    long n;
    char* base;
    long off;
    *(long*)(lbl_8054DE18 + lbl_8054DE20) = -1;
    n = lbl_8054DE24;
    base = lbl_8054DE18;
    off = lbl_8054DE20;
    next = n + 1;
    table = lbl_8054DE1C;
    table[n] = base + off;
    lbl_8054DE24 = next;
    lbl_8054DE20 += 4;
    return pc + 4;
}
