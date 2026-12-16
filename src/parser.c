#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "clic/parser.h"
#include "clic/arity.h"
#include "clic/error.h"
#include "clic/opt.h"
#include "clic/type.h"

typedef enum {
    PARSE_SEEK,     // lendo comandos ou opções
    PARSE_ARGS,     // Lendo argumentos de um comando ou opção
    PARSE_ENDED     // Quando o usuário digita "--". Tudo vira argumento posicional
} parse_mode;

struct clic_parser
{
    struct clic_opt *options;
    size_t  option_count;
};

struct clic_parser *clic_parser_init(void)
{
    struct clic_parser *p = malloc(sizeof(struct clic_parser));
    
    p->options = NULL;
    p->option_count = 0;

    return p;
}

static bool is_valid_type(const char *s, clic_type type)
{
    double d;
    float f;
    int i;
    long l;
    unsigned int u;
    unsigned long ul;
    const char *str;
    char c;
    switch (type) {
        case CLIC_STRING: return clic_to_string(s, &str);
        case CLIC_CHAR: return clic_to_char(s, &c);
        case CLIC_DOUBLE: return clic_to_double(s, &d);
        case CLIC_FLOAT: return clic_to_float(s, &f);
        case CLIC_INT: return clic_to_int(s, &i);
        case CLIC_LONG: return clic_to_long(s, &l);
        case CLIC_UINT: return clic_to_uint(s, &u);
        case CLIC_ULONG: return clic_to_ulong(s, &ul);
        case CLIC_NULL: return false;
    }

    return false;
}

void clic_parser_free(clic_parser *parser)
{
    clic_opt_free_all(parser->options);
    free(parser);
}

clic_error clic_parser_add_option(struct clic_parser *parser, clic_opt *new_opt)
{
    if(new_opt == NULL || parser == NULL)
        return CLIC_ERR_NULL_ARG;
    
    clic_error e = clic_opt_add_to_list(new_opt, &parser->options);
    if(e != CLIC_OK)
        return e;
    parser->option_count++;

    return CLIC_OK;
}

clic_error clic_parse(struct clic_parser *parser,int argc, char *argv[]){
    parse_mode mode = PARSE_SEEK;
    clic_error curr_err;
    struct clic_opt *curr_opt;

    unsigned int curr_arity = 0;

    // Ignora o comando inicial
    argv++; 
    argc--;

    for(int i = 0; i < argc; i++){
        char *token = argv[i];

        if(mode == PARSE_SEEK)
        {
            curr_err = clic_opt_find(parser->options, token, &curr_opt);
            if(!strcmp(token, "--"))
            {
                mode = PARSE_ENDED;
                continue;
            }
            if(curr_err != CLIC_OK) return curr_err;

            clic_opt_mark_provided(curr_opt);

            curr_arity = clic_opt_get_arity(curr_opt);
            if(curr_arity != 0) mode = PARSE_ARGS;
        }

        else if(mode == PARSE_ARGS)
        {
            if(curr_opt == NULL)
                return CLIC_ERR_INTERNAL;

            if(!is_valid_type(token, clic_opt_get_type(curr_opt)))
               return CLIC_ERR_INVALID_TYPE;

            clic_opt_add_argument(token, curr_opt);
            
            if(curr_arity <= clic_opt_get_argc(curr_opt))
            {    
                curr_opt = NULL;
                curr_arity = CLIC_ARITY_FLAG;
                mode = PARSE_SEEK;
            }
        }
        else if(mode == PARSE_ENDED)
        {
            if(curr_opt != NULL)
            {
                clic_opt_add_argument(token, curr_opt);
            
                if(curr_arity <= clic_opt_get_argc(curr_opt))
                {
                    return CLIC_ERR_INTERNAL;
                }
            }
        }
    }
    if(curr_opt != NULL && curr_arity != 0)
        return CLIC_ERR_MISSING_ARGS;
    return CLIC_OK;
}

