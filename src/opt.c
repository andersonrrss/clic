#include <stdbool.h>
#include <stddef.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "clic/opt.h"
#include "opt_priv.h"
#include "clic/error.h"

struct clic_opt
{
    char short_name;
    const char *long_name;
    const char *description;
    unsigned int arity;
    const char **arguments;
    size_t argc;
    size_t arg_capacity;
    clic_type arg_type;
    bool was_provided;
    bool required;
    clic_opt *next;
};

/*
 * HELPERS PRIVADOS
 * funções inacessíveis em arquivos externos
*/

static clic_error normalize_short(const char *s, char *out)
{
    const char *p = s;
    if(*p == '-') p++;

    if(strlen(p) != 1) return CLIC_ERR_SHORT_TOO_LONG;
    
    if(!isalpha((unsigned char)*p)) return CLIC_ERR_SHORT_INVALID_CHAR; 
    
    *out = *p;
    return CLIC_OK;
}

static clic_error normalize_long(const char *s, const char **out)
{
    const char *p = s;
    if(strncmp(p, "--", 2) == 0)
        p += 2;

    size_t len = strlen(p);
    if(len < 2) return CLIC_ERR_LONG_TOO_SHORT;
    
    if(!isalnum((unsigned char)p[0])) 
        return CLIC_ERR_LONG_INVALID_CHAR;
    
    for(size_t i = 1; i < len - 1; i++)
    {
        unsigned char c = (unsigned char) p[i];
        if(isspace(c)) return CLIC_ERR_LONG_INVALID_CHAR;
        if(!isalnum(c) && !strchr("-_.", c)) return CLIC_ERR_LONG_INVALID_CHAR;
    }

    if(len > 1 && !isalnum((unsigned char)p[len - 1])) 
        return CLIC_ERR_LONG_INVALID_CHAR;
    
    *out = p;

    return CLIC_OK;
}

static clic_error validate_names(const char *raw_short, const char *raw_long, char *short_out, const char **long_out)
{
    *short_out = 0;
    *long_out  = NULL;

    if (raw_short == NULL && raw_long == NULL) return CLIC_ERR_NO_NAME;

    clic_error e;
    if (raw_short != NULL && (e = normalize_short(raw_short, short_out)) != CLIC_OK)
        return e;
    if (raw_long != NULL && (e = normalize_long(raw_long, long_out)) != CLIC_OK)
        return e;

    return CLIC_OK;
}

static struct clic_opt *find_short(struct clic_opt *head, char c)
{
    for(struct clic_opt *curr = head; curr != NULL; curr = curr->next)
    {
        if(curr->short_name == c)
            return curr;
    }
    
    return NULL;
}

static struct clic_opt *find_long(struct clic_opt *head, const char *name)
{
    for(struct clic_opt *curr = head; curr != NULL; curr = curr->next)
    {
        if(strcmp(curr->long_name, name) == 0) 
            return curr;
    }

    return NULL;
}

static bool clic_opt_is_included(const struct clic_opt *opt, struct clic_opt *head)
{
    if (opt == NULL || head == NULL) return false;

    if (opt->short_name != 0 && find_short(head, opt->short_name) != NULL)
        return true;
    if (opt->long_name != NULL && find_long(head, opt->long_name) != NULL)
        return true;

    return false;
}

static size_t clic_type_size(clic_type t)
{
    switch (t) {
        case CLIC_CHAR:   return sizeof(char);
        case CLIC_INT:    return sizeof(int);
        case CLIC_UINT:   return sizeof(unsigned int);
        case CLIC_LONG:   return sizeof(long);
        case CLIC_ULONG:  return sizeof(unsigned long);
        case CLIC_FLOAT:  return sizeof(float);
        case CLIC_DOUBLE: return sizeof(double);
        case CLIC_STRING: return sizeof(const char *);
        case CLIC_NULL:   return 0;
    }
    return 0;
} 

/*
 * API PRIVADA 
*/

clic_error clic_opt_find(struct clic_opt *head, const char *token, struct clic_opt **out)
{
    if(token == NULL || out == NULL) return CLIC_ERR_NULL_ARG;
    *out = NULL;
    
    if(strncmp(token, "--", 2) == 0)
    {
        const char *name;
        clic_error err = normalize_long(token, &name);
        if(err != CLIC_OK) return err;

        *out = find_long(head, name);
    }
    else 
    {
        char c;
        clic_error err = normalize_short(token, &c);
        if(err != CLIC_OK) return err;
        
        *out = find_short(head, c);
    }

    return *out ? CLIC_OK : CLIC_ERR_NOT_FOUND;
}

clic_opt *clic_opt_find_by_name(clic_opt *head, const char *name)
{
    if (name == NULL || name[0] == '\0') return NULL;

    if (name[0] == '-') {
        clic_opt *o = NULL;
        if (clic_opt_find(head, name, &o) != CLIC_OK) return NULL;
        return o;
    }

    if (name[1] == '\0')
        return find_short(head, name[0]);
    return find_long(head, name);
}

void clic_opt_free_all(struct clic_opt *head)
{
    struct clic_opt *curr = head;
    struct clic_opt *next = NULL;
    while(curr != NULL)
    {
        next = curr->next;
        free(curr->arguments);
        free(curr);
        curr = next;
    }
}

clic_error clic_opt_add_to_list(struct clic_opt *new_opt, struct clic_opt **head)
{
    if(new_opt == NULL || head == NULL) return CLIC_ERR_NULL_ARG;

    if(clic_opt_is_included(new_opt, *head)) return CLIC_ERR_DUPLICATE;
    new_opt->next = *(head);
    *(head) = new_opt;
    return CLIC_OK;
}

void clic_opt_mark_provided(struct clic_opt* opt)
{
    if(opt != NULL)
        opt->was_provided = true;
}

unsigned int clic_opt_get_arity(struct clic_opt *opt)
{
    return opt->arity;
}

clic_error clic_opt_add_argument(const char *arg, struct clic_opt *opt)
{
    if(opt->argc >= opt->arity) return CLIC_ERR_TOO_MANY_ARGS;

    /* INICIALIZA A LISTA */
    if(opt->arguments == NULL)
    {
        const char **p = malloc(2 * sizeof(const char *));
        if(p == NULL) 
            return CLIC_ERR_NOMEM;
        opt->arguments = p;
        opt->arg_capacity = 2;
    }
    /* DOBRA A CAPACIDADE SE A LISTA FICAR CHEIA */
    if(opt->argc == opt->arg_capacity)
    {
        size_t new_cap = opt->arg_capacity * 2;
        const char **tmp = realloc(opt->arguments, new_cap * sizeof(const char*));
        if(tmp == NULL) 
            return CLIC_ERR_NOMEM;
        opt->arg_capacity = new_cap;
        opt->arguments = tmp;
    }
    /* REALMENTE ADICIONA O ARGUMENTO À LISTA */
    opt->arguments[opt->argc++] = arg; // Só pra lembrar, o valor de arg_count só vai ser adicionado depois de ser usado

    return CLIC_OK;
}

clic_type clic_opt_get_type(struct clic_opt *opt)
{
    return opt->arg_type;
}

clic_opt *clic_opt_find_missing_required(clic_opt *head)
{
    for (const clic_opt *p = head; p != NULL; p = p->next) {
        if (p->required && !p->was_provided)
            return (clic_opt *)p;
    }
    return NULL;
}

/*
 * API PÚBLICA
*/

bool clic_opt_was_provided(struct clic_opt *opt)
{
    return opt != NULL && opt->was_provided;
}

size_t clic_opt_get_argc(struct clic_opt *opt)
{
    return opt->argc;
}

void *clic_opt_get_args(struct clic_opt *opt, size_t *count, clic_error *err)
{

    if(opt == NULL || err == NULL || count == NULL) 
    {
        return NULL;
    }
    *err = CLIC_OK;

    *count = 0;
    size_t size = clic_type_size(opt->arg_type);
    
    if(size == 0)
    {
        *err = CLIC_ERR_INVALID_TYPE;
        return NULL;
    }

    if(opt->argc == 0)
    {
        *err = CLIC_ERR_MISSING_ARGS;
        return NULL;
    }

    char *buffer = malloc(opt->argc * size);
    if(buffer == NULL)
    {
        *err = CLIC_ERR_NOMEM;
        return NULL;
    }
    for(size_t i = 0; i < opt->argc; i++)
    {
        if(!clic_convert(opt->arguments[i], opt->arg_type, buffer + i * size))
        {
            free(buffer);
            *err = CLIC_ERR_INVALID_TYPE;
            return NULL;
        }
    }

    *count = opt->argc;
    return buffer;
}

clic_error clic_opt_new(struct clic_opt **out, const char *raw_short, const char *raw_long, const char *description, unsigned int arity, clic_type type, bool required){
    char short_norm;
    const char *long_norm;
    clic_error e;

    struct clic_opt *opt = calloc(1,sizeof(struct clic_opt));
   
    if(out == NULL) 
        return CLIC_ERR_NULL_ARG;
    if((e = validate_names(raw_short, raw_long, &short_norm, &long_norm)) != CLIC_OK)
        return e;
    if(type == CLIC_NULL && arity != 0) 
        return CLIC_ERR_INVALID_TYPE;

    opt->short_name = short_norm;
    opt->long_name = long_norm;
    opt->description = description;
    opt->arguments = NULL;
    opt->argc = 0;
    opt->arg_capacity = 0;
    opt->arity = arity;
    opt->arg_type = type;
    opt->required = required;
    opt->next = NULL;
    opt->was_provided = false;
    
    (*out) = opt;

    return CLIC_OK;
}
