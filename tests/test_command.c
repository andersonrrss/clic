#include <stdbool.h>
#include <stdio.h>

#include "clic/arity.h"
#include "clic/command.h"
#include "clic/error.h"
#include "clic/opt.h"
#include "clic/parser.h"

#include "command_priv.h"
#include "opt_priv.h"
#include "tests_macros.h"

static int action_zero(struct clic_command *cmd, void *user_data)
{
	(void)cmd;
	(void)user_data;
	return 0;
}

// devolve 7 e conta quantas vezes rodou (user_data = int*)
static int action_seven(struct clic_command *cmd, void *user_data)
{
	(void)cmd;
	if (user_data != NULL)
		(*(int *)user_data)++;
	return 7;
}

static void test_root_init(void)
{
	clic_command *root = NULL;

	T_EXPECT_CLICERROR(clic_root_command_init(NULL, "d", action_zero), CLIC_ERR_NULL_ARG);
	T_EXPECT_CLICERROR(clic_root_command_init(&root, "d", NULL), CLIC_ERR_NULL_ARG);
	T_EXPECT_TRUE(root == NULL);

	T_EXPECT_CLICERROR(clic_root_command_init(&root, "descrição", action_zero), CLIC_OK);
	T_EXPECT_TRUE(root != NULL);
	T_EXPECT_TRUE(clic_command_get_action(root) == action_zero);
	T_EXPECT_TRUE(clic_command_get_action(NULL) == NULL);

	clic_command_free(root);
}

static void test_add_and_find_option(void)
{
	clic_command *root = NULL;
	clic_opt *v = NULL, *p = NULL, *found = NULL;

	clic_root_command_init(&root, NULL, action_zero);
	clic_opt_new(&v, "v", "verbose", NULL, CLIC_ARITY_FLAG, CLIC_NULL, false);
	clic_opt_new(&p, "p", "port", NULL, CLIC_ARITY_SINGLE, CLIC_INT, false);

	T_EXPECT_CLICERROR(clic_command_find_opt(root, "-v", &found), CLIC_ERR_NOT_FOUND);

	T_EXPECT_CLICERROR(clic_command_add_option(NULL, v), CLIC_ERR_NULL_ARG);
	T_EXPECT_CLICERROR(clic_command_add_option(root, NULL), CLIC_ERR_NULL_ARG);
	T_EXPECT_CLICERROR(clic_command_add_option(root, v), CLIC_OK);
	T_EXPECT_CLICERROR(clic_command_add_option(root, p), CLIC_OK);

	T_EXPECT_CLICERROR(clic_command_find_opt(root, "-v", &found), CLIC_OK);
	T_EXPECT_TRUE(found == v);
	T_EXPECT_CLICERROR(clic_command_find_opt(root, "--port", &found), CLIC_OK);
	T_EXPECT_TRUE(found == p);
	T_EXPECT_CLICERROR(clic_command_find_opt(root, "--zeta", &found), CLIC_ERR_NOT_FOUND);

	T_EXPECT_CLICERROR(clic_command_find_opt(NULL, "-v", &found), CLIC_ERR_NULL_ARG);
	T_EXPECT_CLICERROR(clic_command_find_opt(root, NULL, &found), CLIC_ERR_NULL_ARG);

	clic_command_free(root);   // libera v e p
}

static void test_add_duplicate_option(void)
{
	clic_command *root = NULL;
	clic_opt *v = NULL, *dup = NULL;

	clic_root_command_init(&root, NULL, action_zero);
	clic_opt_new(&v, "v", "verbose", NULL, CLIC_ARITY_FLAG, CLIC_NULL, false);
	clic_opt_new(&dup, "v", "other", NULL, CLIC_ARITY_FLAG, CLIC_NULL, false);

	T_EXPECT_CLICERROR(clic_command_add_option(root, v), CLIC_OK);
	T_EXPECT_CLICERROR(clic_command_add_option(root, dup), CLIC_ERR_DUPLICATE);

	clic_opt_free_all(dup);
	clic_command_free(root);
}

static void test_run(void)
{
	clic_command *root = NULL;
	int code = -1, calls = 0;

	clic_root_command_init(&root, NULL, action_seven);

	T_EXPECT_CLICERROR(clic_run(NULL, &calls, &code), CLIC_ERR_NULL_ARG);

	T_EXPECT_CLICERROR(clic_run(root, &calls, &code), CLIC_OK);
	T_EXPECT_TRUE(code == 7);
	T_EXPECT_TRUE(calls == 1);

	clic_command_free(root);
}

int main(void)
{
	printf("Command tests;\n");
	test_root_init();
	test_add_and_find_option();
	test_add_duplicate_option();
	test_run();
	return T_SUMMARY();
}
