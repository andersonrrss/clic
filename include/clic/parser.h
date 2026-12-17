#ifndef PARSER_H
#define PARSER_H

#include "clic/command.h"
#include "clic/error.h"

clic_error clic_parse(struct clic_command *root, int argc, const char **argv);

clic_error clic_run(struct clic_command *root, void *user_data, int *exit_code);

#endif
