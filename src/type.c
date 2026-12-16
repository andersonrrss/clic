#include "clic/type.h"
#include <ctype.h>
#include <errno.h>
#include <float.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>
#include <sys/types.h>

static const char *skip_spaces(const char *p)
{
	while(isspace((unsigned char) *p)) p++;
	return p;
}

bool clic_to_long(const char *s, long *out)
{
	if(s == NULL || out == NULL) return false;

	char *end;
	errno = 0;
	long v = strtol(s, &end, 10);

	if(end == s) return false;
	if(*skip_spaces(end) != '\0') return false;
	if(errno == ERANGE) return false;
	
	*out = v;
	return true;
}

bool clic_to_int(const char *s, int *out)
{
	if(s == NULL || out == NULL) return false;

	long v;

	if(!clic_to_long(s, &v)) return false;
	if(v < INT_MIN || v > INT_MAX) return false;

	*out = (int)v;
	return true;
}

bool clic_to_double(const char *s, double *out)
{
	if(s == NULL || out == NULL) return false;

	char *end;
	errno = 0;
	double v = strtod(s, &end);

	if(end == s) return false;
	if(*skip_spaces(end) != '\0') return false;
	if(errno == ERANGE) return false;
	if(!isfinite(v)) return false;

	*out = v;
	return true;
}

bool clic_to_float(const char *s, float *out)
{
	if(s == NULL || out == NULL) return false;

	double v;

	if(!clic_to_double(s, &v)) return false;
	if(v > FLT_MAX || v < -FLT_MAX) return false;
	
	*out = (float)v;
	return true;
}

bool clic_to_ulong(const char *s, unsigned long *out)
{
	if(s == NULL || out == NULL) return false;

	const char *p = skip_spaces(s);
	if(*p == '-') return false;

	char *end;
	errno = 0;
	unsigned long int v = strtoul(p, &end, 10);

	if(end == p) return false;
	if(*skip_spaces(end) != '\0') return false;
	if(errno == ERANGE) return false;
	
	*out = v;
	return true;
}

bool clic_to_uint(const char *s, unsigned int *out)
{
	if(s == NULL || out == NULL) return false;
	
	unsigned long v;
	if(!clic_to_ulong(s, &v)) return false;
	if(v > UINT_MAX) return false;

	*out = (unsigned int)v;
	return true;
}

bool clic_to_char(const char *s, char *out)
{
	if(s == NULL || out == NULL) return false;

	if(s[0] != '\0' && s[1] == '\0')
	{
		*out = s[0];
		return true;
	}

	return false;
}

bool clic_to_string(const char *s, const char **out)
{
	if(s == NULL || out == NULL) return false;
	if(s[0] == '\0') return false;
	
	*out = s;
	return true;
}


bool clic_convert(const char *s, clic_type type, void *out)
{
	bool result = false;
    	switch (type) {
        	case CLIC_STRING: return clic_to_string(s, out);
		case CLIC_CHAR: return clic_to_char(s, out);
        	case CLIC_DOUBLE: return clic_to_double(s, out);
        	case CLIC_FLOAT: return clic_to_float(s, out);
        	case CLIC_INT: return clic_to_int(s, out);
	        case CLIC_LONG: return clic_to_long(s, out);
	        case CLIC_UINT: return clic_to_uint(s, out);
	        case CLIC_ULONG: return clic_to_ulong(s, out);
	        case CLIC_NULL: return false;
	}
	return result;
}
