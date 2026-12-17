#ifndef CLIC_COMMAND_PRIV_H
#define CLIC_COMMAND_PRIV_H

#include "clic/command.h"
#include "clic/opt.h"

void clic_command_root_set_name(clic_command *root, const char *name);

clic_error clic_command_find_opt(struct clic_command *command, const char *token, clic_opt **out);

command_action_fn clic_command_get_action(struct clic_command *cmd);

clic_error clic_command_check_required(struct clic_command *command);

#endif
