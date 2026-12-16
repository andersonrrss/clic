#ifndef CLIC_TYPE_H
#define CLIC_TYPE_H

#include <stdbool.h>

typedef enum{
	CLIC_STRING,
	CLIC_CHAR,
	CLIC_INT,
	CLIC_LONG,
	CLIC_UINT,
	CLIC_ULONG,
	CLIC_FLOAT,
	CLIC_DOUBLE,
	CLIC_NULL
} clic_type;

bool clic_to_long(const char *s, long *out);
bool clic_to_int(const char *s, int *out);

bool clic_to_double(const char *s, double *out);
bool clic_to_float(const char *s, float *out);

bool clic_to_ulong(const char *s, unsigned long *out);
bool clic_to_uint(const char *s, unsigned int *out);

bool clic_to_string(const char *s, const char **out);
bool clic_to_char(const char *s, char *out);

bool clic_convert(const char *s, clic_type type, void *out);

#endif
