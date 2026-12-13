#ifndef STRING_H
#define STRING_H

#include <stdint.h>

int my_strncmp(const char *, const char *, unsigned int);
int my_strcmp(const char *, const char *);
uint32_t hex_to_u32(const char *, unsigned int);

#endif
