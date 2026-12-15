#ifndef CLIC_TYPE_H
#define CLIC_TYPE_H

#include <stdbool.h>

bool clic_to_long(const char *s, long *out);
bool clic_to_int(const char *s, int *out);

bool clic_to_double(const char *s, double *out);
bool clic_to_float(const char *s, float *out);

bool clic_to_ulong(const char *s, unsigned long *out);
bool clic_to_uint(const char *s, unsigned int *out);

#endif
