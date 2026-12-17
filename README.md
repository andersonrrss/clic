# clic (Command-Line Interface + C)

Uma biblioteca em C que auxilia na criação de ferramentas de linha de comando

## Como compilar
```bash
make # gera o arquivo da lib(build/libclic.a)
make test # compila e roda os testes
make example # compila o exemplo (build/pomodoro)
make clean # limpa a pasta build
```

Para usar em outros projetos <br>

basta usar um include no código:
```c
#include "clic.h"
```
e compilar apontando para os headers
```bash
gcc exemplo.c build/libclic.a -Iinclude -o exemplo
```

## Como usar

A api segue um fluxo simples
```
definir opção -> registrar no comando raiz -> interpretar a linha de comando -> rodar com clic_run -> e liberar a memória usada
```
- O `clic_parse` só lê `argv`, verifica se tá tudo certo e anota o que foi informado na linha de comando
- O `clic_run` é o responsável por rodar o programa em si, quando todas as opções já estão devidamente organizadas

## API
### Opções
```c
typedef struct clic_opt clic_opt;

// Indica se a opção foi informada na linha de comando
bool clic_opt_was_provided(struct clic_opt *opt);

// Retorna a quantidade de argumentos recebidos pela opção
size_t clic_opt_get_argc(struct clic_opt *opt);

// Retorna os argumentos da opção já convertidos para o tipo declarado.
// O array é alocado dinamicamente e deve ser liberado com free() pelo consumidor
void *clic_opt_get_args(struct clic_opt *opt, size_t *count, clic_error *err);

// Cria uma nova opção.
clic_error clic_opt_new(struct clic_opt **out, const char *raw_short, const char *raw_long,
                        const char *description, unsigned int arity,
                        clic_type type, bool required);
```
### Comando
```c
typedef struct clic_command root_command;
typedef struct clic_command clic_command; // Reservado para subcomandos (ainda não implementado)

// Assinatura das funções de ação associadas a um comando
typedef int (*command_action_fn)(struct clic_command *command, void *user_data);

// Libera da memória o comando e as opções associadas a ele
void clic_command_free(struct clic_command *c);

// Libera da memória o comando e os comandos encadeados a ele
void clic_command_free_all(struct clic_command *root_command);

// Busca uma opção do comando pelo nome
// Retorna NULL se não houver opção com esse nome
clic_opt *clic_command_get_opt(const struct clic_command *command, const char *name);

// Inicializa o comando raiz
clic_error clic_root_command_init(clic_command **out, const char *description,
                                  command_action_fn action);

// Adiciona uma opção ao comando, o comando passa a ser dono da opção
clic_error clic_command_add_option(struct clic_command *command, clic_opt *new_opt);
```
### Parser
```c
// Lê o argv, valida os valores e registra quais opções foram informadas
// Não executa nenhuma ação. Retorna CLIC_OK em caso de sucesso
clic_error clic_parse(struct clic_command *root, int argc, const char **argv);

// Executa a ação do comando e grava em *exit_code o valor retornado por ela
// O retorno indica apenas se a biblioteca conseguiu executar a ação
clic_error clic_run(struct clic_command *root, void *user_data, int *exit_code);
```

### ERROS
```c
typedef enum {
    [...]
} clic_error;

// Imprime no stderr a descrição do erro, com o arquivo e a linha informados
void print_clic_error(clic_error e, int line, const char *file);
```
### TIPOS
```c
// Tipos de valor que uma opção pode receber
typedef enum {
    CLIC_STRING,   // const char *
    CLIC_CHAR,     // char
    CLIC_INT,      // int
    CLIC_LONG,     // long
    CLIC_UINT,     // unsigned int
    CLIC_ULONG,    // unsigned long
    CLIC_FLOAT,    // float
    CLIC_DOUBLE,   // double
    CLIC_NULL      // sem valor (usado em flags)
} clic_type;

// Conversores: interpretam a string inteira e gravam o resultado em *out.
// Retornam false (sem alterar *out) se:
//      a string for inválida, vazia, tiver texto sobrando ou estourar a faixa do tipo.
bool clic_to_long(const char *s, long *out);
bool clic_to_int(const char *s, int *out);
bool clic_to_double(const char *s, double *out);
bool clic_to_float(const char *s, float *out);
bool clic_to_ulong(const char *s, unsigned long *out);
bool clic_to_uint(const char *s, unsigned int *out);
bool clic_to_string(const char *s, const char **out);
bool clic_to_char(const char *s, char *out);

// Converte s para o tipo indicado. out deve apontar para uma variável do
// tipo correspondente, o compilador não confere isso.
bool clic_convert(const char *s, clic_type type, void *out);
```
## LIMITAÇÕES

- argumentos posicionais
- flags agrupadas (`-abc`)
- valor colado com = (--opt=val`)
- `--help` automático
- subcomandos `root subcom`

