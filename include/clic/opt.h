#ifndef CLIC_OPT_H
#define CLIC_OPT_H

#include <stdbool.h>
#include <stddef.h>

#include "clic/error.h"
#include "clic/type.h"

typedef struct clic_opt clic_opt;
/* modelo de função/action */
typedef void (*opt_action_fn)(clic_opt *option, void *user_data);

bool clic_opt_was_provided(struct clic_opt *opt);

size_t clic_opt_get_argc(struct clic_opt *opt);

void *clic_opt_get_args(struct clic_opt *opt, size_t *count, clic_error *err);

clic_error clic_opt_new(struct clic_opt **out, const char *raw_short, const char *raw_long, const char *description, unsigned int arity, clic_type type, bool required);

#endif
