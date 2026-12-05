// Flexi element-array reader, engine function 0x801753C0 (packet D0222).
// Reads a count and per-element records from a cursor (fn_8002CCDC / fn_8002CD98 / fn_8002CE54) and returns the advanced cursor.
// FlexHolder: +0x08 u16 type, +0x2C FlexArr* arr. FlexArr (0x14): +0x00 u32 count, +0x04 FlexElem* data.
// FlexElem (0x30): +0x00 u32 flags, +0x04 s32 parent, +0x08 six floats (limits), +0x20 four floats (scales).
#include "LyN/lyn.h"

struct FlexElem { unsigned long flags; long parent; float lim[6]; float scl[4]; };
struct FlexArr { unsigned long count; FlexElem* data; float vec[3]; };
struct FlexHolder {
    char p0[8];
    unsigned short type;                                 // +0x08
    char p1[0x2C - 0x0A];
    FlexArr* arr;                                        // +0x2C
};

extern char lbl_804A807C[0x480];                         // heap
extern "C" void* fn_8001CBD8(void* heap, unsigned long size);
extern "C" unsigned long fn_8002CCDC(void* cursor, long kind, long flags, long pad);
extern "C" long fn_8002CD98(void* cursor, long kind, long flags);
extern "C" float fn_8002CE54(void* cursor, long kind, long flags);

extern "C" char* fn_801753C0(FlexHolder* self, char* cur) {
    char* cursor = cur;
    self->arr = (FlexArr*)fn_8001CBD8(lbl_804A807C, 0x14);
    self->arr->count = fn_8002CCDC(&cursor, 2, 0, 0);
    if (self->arr->count != 0) {
        self->arr->data = (FlexElem*)fn_8001CBD8(lbl_804A807C, self->arr->count * 0x30);
        for (unsigned long i = 0; i < self->arr->count; i++) {
            FlexElem* e = &self->arr->data[i];
            if (self->type > 6) {
                e->flags = fn_8002CCDC(&cursor, 2, 0, 0);
                e->parent = fn_8002CD98(&cursor, 2, 0);
                e->lim[0] = fn_8002CE54(&cursor, 2, 0);
                e->lim[1] = fn_8002CE54(&cursor, 2, 0);
                e->lim[2] = fn_8002CE54(&cursor, 2, 0);
                e->lim[3] = fn_8002CE54(&cursor, 2, 0);
                e->lim[4] = fn_8002CE54(&cursor, 2, 0);
                e->lim[5] = fn_8002CE54(&cursor, 2, 0);
            } else {
                e->flags = 0;
                e->parent = -1;
                e->lim[0] = 0.0f;
                e->lim[1] = 0.0f;
                e->lim[2] = 0.0f;
                e->lim[3] = 0.0f;
                e->lim[4] = 0.0f;
                e->lim[5] = 0.0f;
            }
            e->scl[0] = fn_8002CE54(&cursor, 2, 0);
            e->scl[1] = fn_8002CE54(&cursor, 2, 0);
            e->scl[2] = fn_8002CE54(&cursor, 2, 0);
            e->scl[3] = fn_8002CE54(&cursor, 2, 0);
        }
    } else {
        self->arr->data = 0;
    }
    return cursor;
}
