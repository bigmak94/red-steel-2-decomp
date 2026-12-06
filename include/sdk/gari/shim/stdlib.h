#ifndef SHIM_STDLIB_H
#define SHIM_STDLIB_H
#include <size_t.h>
#ifndef NULL
#define NULL 0
#endif
#ifdef __cplusplus
extern "C" {
#endif
void free(void*);
void* malloc(size_t);
int abs(int);
int atoi(const char*);
unsigned long strtoul(const char*, char**, int);
#ifdef __cplusplus
}
#endif
#endif
