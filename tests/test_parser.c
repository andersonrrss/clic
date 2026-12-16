#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

#include "clic/arity.h"
#include "clic/error.h"
#include "clic/opt.h"

#include "clic/parser.h"
#include "tests_macros.h"

void test_action(clic_opt *opt, void *user_data) {(void)opt; (void)user_data;}

static void test_clic_parser_add_option(void)
{
	struct clic_parser *p = clic_parser_init();
	struct clic_opt *opt = NULL;

	clic_opt_new(&opt, "v", "verbose", "Verbose mode", 0, CLIC_NULL, test_action, false);

	T_EXPECT_CLICERROR(clic_parser_add_option(NULL, opt), CLIC_ERR_NULL_ARG);
	T_EXPECT_CLICERROR(clic_parser_add_option(p, NULL), CLIC_ERR_NULL_ARG);
	T_EXPECT_CLICERROR(clic_parser_add_option(p, opt), CLIC_OK);

	clic_parser_free(p);
}

static void test_clic_parse(void)
{
	struct clic_parser *p = clic_parser_init();
	struct clic_opt *opt_flag = NULL;
	struct clic_opt *opt_port = NULL;
	struct clic_opt *opt_tags = NULL;

	clic_opt_new(&opt_flag, "v", "verbose", "Verbose", 0, CLIC_NULL, test_action, false);
	clic_opt_new(&opt_port, "p", "port", "Port", 1, CLIC_INT, test_action, false);
	clic_opt_new(&opt_tags, "t", "tags", "Tags", 2, CLIC_STRING, test_action, false);

	clic_parser_add_option(p, opt_flag);
	clic_parser_add_option(p, opt_port);
	clic_parser_add_option(p, opt_tags);

	/* Sem argumentos além do nome do programa */
	{
		char *argv[] = { "prog" };
		T_EXPECT_CLICERROR(clic_parse(p, 1, argv), CLIC_OK);
	}

	/* Flag (aridade 0) + opção com 1 int + opção com 2 strings */
	{
		char *argv[] = { "prog", "-v", "--port", "8080", "-t", "dev", "prod" };
		T_EXPECT_CLICERROR(clic_parse(p, 7, argv), CLIC_OK);
		T_EXPECT_TRUE(clic_opt_was_provided(opt_flag));
		T_EXPECT_TRUE(clic_opt_was_provided(opt_port));
		T_EQ(clic_opt_get_argc(opt_port), 1);
		T_EQ(clic_opt_get_argc(opt_tags), 2);
	}

	/* Tipo inválido para o argumento */
	{
		char *argv[] = { "prog", "--port", "nao_e_int" };
		T_EXPECT_CLICERROR(clic_parse(p, 3, argv), CLIC_ERR_INVALID_TYPE);
	}

	/* Opção inexistente */
	{
		char *argv[] = { "prog", "--inexistente" };
		T_EXPECT_CLICERROR(clic_parse(p, 2, argv), CLIC_ERR_NOT_FOUND);
	}

	/* Terminador "--" */
	{
		char *argv[] = { "prog", "--", "--inexistente", "123" };
		T_EXPECT_CLICERROR(clic_parse(p, 4, argv), CLIC_OK);
	}

	clic_parser_free(p);
}

int main(void)
{
	printf("Parser tests;\n");
	test_clic_parser_add_option();
	test_clic_parse();
	T_SUMMARY();
	return 0;
}
