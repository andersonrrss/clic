#ifndef CLIC_OPT_H
#define CLIC_OPT_H

#include <stdbool.h>
#include <stddef.h>

#include "clic/error.h"
#include "clic/type.h"

typedef struct clic_opt clic_opt;
/* modelo de função/action */
typedef void (*opt_action_fn)(clic_opt *option, void *user_data);


/*
 * API PRIVADA
 * Uso interno da lib
 */

clic_error clic_opt_find(struct clic_opt *head, const char *token, struct clic_opt **out);

bool clic_opt_was_provided(struct clic_opt *opt);

void clic_opt_mark_provided(struct clic_opt* opt);

bool clic_error_is_included(struct clic_opt *opt, struct clic_opt **head);

clic_error clic_opt_add_to_list(struct clic_opt *new_opt, struct clic_opt **head);

clic_error clic_opt_add_argument(const char *arg, struct clic_opt *opt);

void clic_opt_free_all(struct clic_opt *head);

bool clic_opt_is_required(struct clic_opt *opt);

/* getters */

int clic_opt_get_arity(struct clic_opt *opt);

clic_type clic_opt_get_type(struct clic_opt *opt);

size_t clic_opt_get_argc(struct clic_opt *opt);

const char **clic_opt_get_args(struct clic_opt *opt);

/* API PÚBLICA */

clic_error clic_opt_new(struct clic_opt **out, const char *raw_short, const char *raw_long, const char *description, unsigned int arity, clic_type type, opt_action_fn action, bool required);

#endif
