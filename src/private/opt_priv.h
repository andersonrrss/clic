#ifndef CLIC_OPT_PRIV_H
#define CLIC_OPT_PRIV_H

#include "clic/opt.h"
#include "clic/error.h"

clic_error clic_opt_add_to_list(struct clic_opt *new_opt, struct clic_opt **head);

clic_opt *clic_opt_find_by_name(clic_opt *head, const char *name);

clic_error clic_opt_find(struct clic_opt *head, const char *token, struct clic_opt **out);

void clic_opt_mark_provided(struct clic_opt* opt);

clic_error clic_opt_add_argument(const char *arg, struct clic_opt *opt);

void clic_opt_free_all(struct clic_opt *head);

unsigned int clic_opt_get_arity(struct clic_opt *opt);

clic_type clic_opt_get_type(struct clic_opt *opt);

clic_opt *clic_opt_find_missing_required(clic_opt *head);

#endif

