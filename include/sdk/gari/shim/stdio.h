#ifndef SHIM_STDIO_H
#define SHIM_STDIO_H
#include <size_t.h>
#ifndef NULL
#define NULL 0
#endif
#ifdef __cplusplus
extern "C" {
#endif
int sprintf(char*, const char*, ...);
int snprintf(char*, size_t, const char*, ...);
#ifdef __cplusplus
}
#endif
#endif
