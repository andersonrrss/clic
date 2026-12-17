#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "clic/arity.h"
#include "clic/command.h"
#include "clic/error.h"
#include "clic/opt.h"
#include "clic/parser.h"
#include "clic/type.h"

#include "tests_macros.h"

#define ARGC(a) ((int)(sizeof(a) / sizeof((a)[0])))

static int test_action(struct clic_command *cmd, void *user_data)
{
	(void)cmd;
	(void)user_data;
	return 0;
}

static clic_command *new_root(clic_opt **verbose, clic_opt **port, clic_opt **tags)
{
	clic_command *root = NULL;
	clic_root_command_init(&root, "teste", test_action);

	clic_opt_new(verbose, "v", "verbose", NULL, CLIC_ARITY_FLAG, CLIC_NULL, false);
	clic_opt_new(port, "p", "port", NULL, CLIC_ARITY_SINGLE, CLIC_INT, false);
	clic_opt_new(tags, "t", "tags", NULL, 2, CLIC_STRING, false);

	clic_command_add_option(root, *verbose);
	clic_command_add_option(root, *port);
	clic_command_add_option(root, *tags);
	return root;
}

static void test_parse_null_args(void)
{
	clic_opt *v, *p, *t;
	clic_command *root = new_root(&v, &p, &t);
	const char *argv[] = { "prog", "-v" };

	T_EXPECT_CLICERROR(clic_parse(NULL, ARGC(argv), argv), CLIC_ERR_NULL_ARG);
	T_EXPECT_CLICERROR(clic_parse(root, ARGC(argv), NULL), CLIC_ERR_NULL_ARG);

	clic_command_free(root);
}

static void test_parse_flag(void)
{
	clic_opt *v, *p, *t;
	clic_command *root = new_root(&v, &p, &t);
	const char *argv[] = { "prog", "-v" };

	T_EXPECT_CLICERROR(clic_parse(root, ARGC(argv), argv), CLIC_OK);
	T_EXPECT_TRUE(clic_opt_was_provided(v));
	T_EXPECT_FALSE(clic_opt_was_provided(p));

	clic_command_free(root);
}

static void test_parse_value(void)
{
	clic_opt *v, *p, *t;
	clic_command *root = new_root(&v, &p, &t);
	const char *argv[] = { "prog", "--port", "-5" };   // "-5" é valor, não option
	size_t n = 0;
	clic_error err = CLIC_OK;

	T_EXPECT_CLICERROR(clic_parse(root, ARGC(argv), argv), CLIC_OK);

	int *vals = clic_opt_get_args(p, &n, &err);
	T_EXPECT_CLICERROR(err, CLIC_OK);
	T_EXPECT_TRUE(n == 1);
	T_EXPECT_TRUE(vals != NULL && vals[0] == -5);

	free(vals);
	clic_command_free(root);
}

static void test_parse_mixed(void)
{
	clic_opt *v, *p, *t;
	clic_command *root = new_root(&v, &p, &t);
	const char *argv[] = { "prog", "-t", "dev", "prod", "-v", "--port", "80" };

	T_EXPECT_CLICERROR(clic_parse(root, ARGC(argv), argv), CLIC_OK);
	T_EXPECT_TRUE(clic_opt_was_provided(v));
	T_EXPECT_TRUE(clic_opt_was_provided(p));
	T_EXPECT_TRUE(clic_opt_get_argc(t) == 2);

	clic_command_free(root);
}

static void test_parse_errors(void)
{
	clic_opt *v, *p, *t;
	clic_command *root;

	root = new_root(&v, &p, &t);
	const char *unknown[] = { "prog", "--inexistente" };
	T_EXPECT_CLICERROR(clic_parse(root, ARGC(unknown), unknown), CLIC_ERR_NOT_FOUND);
	clic_command_free(root);

	root = new_root(&v, &p, &t);
	const char *bad_value[] = { "prog", "--port", "abc" };
	T_EXPECT_CLICERROR(clic_parse(root, ARGC(bad_value), bad_value), CLIC_ERR_INVALID_TYPE);
	clic_command_free(root);

	root = new_root(&v, &p, &t);
	const char *missing[] = { "prog", "--port" };
	T_EXPECT_CLICERROR(clic_parse(root, ARGC(missing), missing), CLIC_ERR_MISSING_ARGS);
	clic_command_free(root);

	root = new_root(&v, &p, &t);
	const char *missing2[] = { "prog", "-t", "dev" };   // aridade 2, veio só 1
	T_EXPECT_CLICERROR(clic_parse(root, ARGC(missing2), missing2), CLIC_ERR_MISSING_ARGS);
	clic_command_free(root);
}

static void test_parse_required(void)
{
	clic_command *root = NULL;
	clic_opt *out = NULL;

	clic_root_command_init(&root, NULL, test_action);
	clic_opt_new(&out, "o", "output", NULL, CLIC_ARITY_SINGLE, CLIC_STRING, true);
	clic_command_add_option(root, out);

	const char *ok[] = { "prog", "-o", "a.txt" };
	T_EXPECT_CLICERROR(clic_parse(root, ARGC(ok), ok), CLIC_OK);
	clic_command_free(root);

	root = NULL; out = NULL;
	clic_root_command_init(&root, NULL, test_action);
	clic_opt_new(&out, "o", "output", NULL, CLIC_ARITY_SINGLE, CLIC_STRING, true);
	clic_command_add_option(root, out);

	const char *missing[] = { "prog" };
	T_EXPECT_CLICERROR(clic_parse(root, ARGC(missing), missing), CLIC_ERR_MISSING_REQUIRED);
	clic_command_free(root);
}

int main(void)
{
	printf("Parser tests;\n");
	test_parse_null_args();
	test_parse_flag();
	test_parse_value();
	test_parse_mixed();
	test_parse_errors();
	test_parse_required();
	return T_SUMMARY();
}
