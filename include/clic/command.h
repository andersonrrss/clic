#ifndef CLIC_COMMAND_H
#define CLIC_COMMAND_H

#include "clic/error.h"
#include "clic/opt.h"

typedef struct clic_command root_command;
typedef struct clic_command clic_command;

typedef int (*command_action_fn)(struct clic_command *command, void *user_data);

void clic_command_free(struct clic_command *c);

void clic_command_free_all(struct clic_command *root_command);

clic_opt *clic_command_get_opt(const struct clic_command *command, const char *name);

clic_error clic_root_command_init(clic_command **out, const char *description, command_action_fn action);

clic_error clic_command_add_option(struct clic_command *command, clic_opt *new_opt);

#endif
