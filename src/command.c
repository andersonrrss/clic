#include "clic/command.h"
#include "clic/error.h"
#include "clic/opt.h"
#include "command_priv.h"
#include "opt_priv.h"

#include <stdlib.h>

struct clic_command {
    const char *name;
    const char *description;
    clic_opt *options;
    struct clic_command *subcommands; // Uma promessa futura
    struct clic_command *next; // NULL para o comando raiz
    command_action_fn action;
    const char **argv;      // Argumentos posicionais
    int argc;
    struct clic_command *selected; // VAI SER NULL POR UM BOM TEMPO
};

clic_opt *clic_command_get_opt(const struct clic_command *command, const char *name)
{
    if (command == NULL || name == NULL)
        return NULL;

    return clic_opt_find_by_name(command->options, name);
}

void clic_command_free(struct clic_command *c)
{
    clic_opt_free_all(c->options);
    // libera sub-comandos
    // libera os próximos comandos
    free(c);
}

void clic_command_free_all(struct clic_command *root_command)
{
    struct clic_command *next;
    struct clic_command *act = root_command;
    while(act != NULL){
        next = act->next;
        clic_command_free(act);
        act = next;
    }
}

clic_error clic_root_command_init(clic_command **out, const char *description, command_action_fn action)
{
    if(out == NULL || action == NULL)
        return CLIC_ERR_NULL_ARG;
    
    *out = NULL;

    struct clic_command *root = calloc(1, sizeof(*root));
    if(root == NULL) return CLIC_ERR_NOMEM;

    root->name = "root";
    root->description = description;
    root->options = NULL;
    root->subcommands = NULL;
    root->next = NULL;
    root->argv = NULL;
    root->argc = 0;
    root->action = action;

    *out = root;
    return CLIC_OK;
}

clic_error clic_command_add_option(struct clic_command *command, clic_opt *new_opt)
{
    if(new_opt == NULL || command == NULL)
        return CLIC_ERR_NULL_ARG;

    clic_error e = clic_opt_add_to_list(new_opt, &command->options);
    if(e != CLIC_OK)
        return e;

    return CLIC_OK;
}

/*
 * API PRIVADA
 */

clic_error clic_command_find_opt(struct clic_command *command, const char *token,clic_opt **out)
{
    if(command == NULL || token == NULL || out == NULL) return CLIC_ERR_NULL_ARG;
    
    clic_error err = clic_opt_find(command->options, token, out);
    
    if(err != CLIC_OK) 
        return err;

    return CLIC_OK;
}

void clic_command_root_set_name(clic_command *root, const char *name)
{
    if(root != NULL && name != NULL)
        root->name = name;
}

command_action_fn clic_command_get_action(struct clic_command *cmd)
{
    if(cmd != NULL)
        return cmd->action;
    return NULL;
}

clic_error clic_command_check_required(struct clic_command *command)
{
    if (command == NULL) return CLIC_ERR_NULL_ARG;

    if (clic_opt_find_missing_required(command->options) != NULL)
        return CLIC_ERR_MISSING_REQUIRED;   // novo no enum
    return CLIC_OK;
}
