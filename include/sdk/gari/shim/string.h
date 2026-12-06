/* minimal C library prototypes for the Garigari BTE sources (Garigari's MSL has only C++ style headers) */
#ifndef SHIM_STRING_H
#define SHIM_STRING_H
#include <size_t.h>
#ifndef NULL
#define NULL 0
#endif
#ifdef __cplusplus
extern "C" {
#endif
void* memcpy(void*, const void*, unsigned long);
void* memmove(void*, const void*, size_t);
void* memset(void*, int, size_t);
int memcmp(const void*, const void*, size_t);
size_t strlen(const char*);
int strcmp(const char*, const char*);
int strncmp(const char*, const char*, size_t);
char* strcpy(char*, const char*);
char* strncpy(char*, const char*, size_t);
char* strcat(char*, const char*);
char* strchr(const char*, int);
#ifdef __cplusplus
}
#endif
#endif
