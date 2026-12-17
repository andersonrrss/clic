#ifndef ERROR_H
#define ERROR_H

typedef enum{
    CLIC_OK = 0,
    // Erros referentes às options
    CLIC_ERR_SHORT_INVALID_CHAR,
    CLIC_ERR_SHORT_TOO_LONG,

    CLIC_ERR_LONG_TOO_SHORT,
    CLIC_ERR_LONG_INVALID_CHAR,

    CLIC_ERR_MISSING_REQUIRED,
    
    // Erros do parser
    CLIC_ERR_DUPLICATE,
    CLIC_ERR_NOT_FOUND,
    CLIC_ERR_INVALID_TYPE,

    // Erros dos commands    
    CLIC_ERR_NO_ACTION,
    
    // Erros gerais
    CLIC_ERR_NO_NAME,
    CLIC_ERR_NULL_ARG,

    CLIC_ERR_MISSING_ARGS,
    CLIC_ERR_TOO_MANY_ARGS,

    CLIC_ERR_INTERNAL,

    CLIC_ERR_NOMEM
} clic_error;

void print_clic_error(clic_error e, int line, char *file);

#endif
