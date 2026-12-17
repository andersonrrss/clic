#include <stdbool.h>
#include <stdio.h>

#include "clic/arity.h"
#include "clic/error.h"
#include "clic/opt.h"
#include "clic/type.h"

#include "opt_priv.h"
#include "tests_macros.h"

static void test_opt_valid(void)
{
	clic_opt *opt = NULL;

	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, "-t", "--test", "Test flag", CLIC_ARITY_FLAG, CLIC_NULL, true),
		CLIC_OK);
	T_EXPECT_TRUE(opt != NULL);
	clic_opt_free_all(opt);

	opt = NULL;
	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, "-t", NULL, "Test flag", 0, CLIC_INT, false),
		CLIC_OK);
	clic_opt_free_all(opt);

	opt = NULL;
	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, NULL, "--test", NULL, 0, CLIC_INT, false),
		CLIC_OK);
	clic_opt_free_all(opt);

	opt = NULL;
	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, "t", "test", NULL, 0, CLIC_INT, false),
		CLIC_OK);
	clic_opt_free_all(opt);

	// aridade ilimitada
	opt = NULL;
	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, NULL, "test-line", NULL, CLIC_ARITY_UNLIMITED, CLIC_FLOAT, false),
		CLIC_OK);
	clic_opt_free_all(opt);
	
	opt = NULL;
	T_EXPECT_CLICERROR(clic_opt_new(&opt, NULL, "--te_st-t.v2", NULL, 0, CLIC_NULL, false),
		CLIC_OK);
	clic_opt_free_all(opt);
}

static void test_opt_null_args(void)
{
	clic_opt *opt = NULL;

	T_EXPECT_CLICERROR(
		clic_opt_new(NULL, "-t", "--test", NULL, 0, CLIC_INT, false),
		CLIC_ERR_NULL_ARG);

	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, NULL, NULL, NULL, 0, CLIC_INT, false),
		CLIC_ERR_NO_NAME);

	// option com valor não pode ter tipo CLIC_NULL
	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, NULL, "--test", NULL, CLIC_ARITY_SINGLE, CLIC_NULL, false),
		CLIC_ERR_INVALID_TYPE);
	T_EXPECT_TRUE(opt == NULL);

	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, NULL, "--test", NULL, CLIC_ARITY_FLAG, CLIC_NULL, false),
		CLIC_OK);
	T_EXPECT_FALSE(opt == NULL);
	clic_opt_free_all(opt);
}

static void test_opt_check_provided(void)
{
	clic_opt *opt = NULL;
	clic_opt_new(&opt, "-t", "--test", NULL, 0, CLIC_NULL, false);

	T_EXPECT_FALSE(clic_opt_was_provided(opt));   // recém-criada
	clic_opt_mark_provided(opt);
	T_EXPECT_TRUE(clic_opt_was_provided(opt));

	T_EXPECT_FALSE(clic_opt_was_provided(NULL));
	clic_opt_mark_provided(NULL);

	clic_opt_free_all(opt);
}

static void test_opt_invalid_short(void)
{
	clic_opt *opt = NULL;

	T_EXPECT_CLICERROR(clic_opt_new(&opt, "-ab", NULL, NULL, 0, CLIC_INT, false),
		CLIC_ERR_SHORT_TOO_LONG);
	T_EXPECT_CLICERROR(clic_opt_new(&opt, "", "--ok", NULL, 0, CLIC_INT, false),
		CLIC_ERR_SHORT_TOO_LONG);
	T_EXPECT_CLICERROR(clic_opt_new(&opt, "-", "--ok", NULL, 0, CLIC_INT, false),
		CLIC_ERR_SHORT_TOO_LONG);
	T_EXPECT_CLICERROR(clic_opt_new(&opt, "-1", NULL, NULL, 0, CLIC_INT, false),
		CLIC_ERR_SHORT_INVALID_CHAR);
	T_EXPECT_CLICERROR(clic_opt_new(&opt, "-=", NULL, NULL, 0, CLIC_INT, false),
		CLIC_ERR_SHORT_INVALID_CHAR);
	T_EXPECT_CLICERROR(clic_opt_new(&opt, " ", NULL, NULL, 0, CLIC_INT, false),
		CLIC_ERR_SHORT_INVALID_CHAR);   // espaço

	T_EXPECT_TRUE(opt == NULL);
}

static void test_opt_invalid_long(void)
{
	clic_opt *opt = NULL;

	T_EXPECT_CLICERROR(clic_opt_new(&opt, NULL, "--", NULL, 0, CLIC_INT, false),
		CLIC_ERR_LONG_TOO_SHORT);
	T_EXPECT_CLICERROR(clic_opt_new(&opt, NULL, "a", NULL, 0, CLIC_INT, false),
		CLIC_ERR_LONG_TOO_SHORT);
	T_EXPECT_CLICERROR(clic_opt_new(&opt, NULL, "---x", NULL, 0, CLIC_INT, false),
		CLIC_ERR_LONG_INVALID_CHAR);
	T_EXPECT_CLICERROR(clic_opt_new(&opt, NULL, "--te=st", NULL, 0, CLIC_INT, false),
		CLIC_ERR_LONG_INVALID_CHAR);
	T_EXPECT_CLICERROR(clic_opt_new(&opt, NULL, "--te st", NULL, 0, CLIC_INT, false),
		CLIC_ERR_LONG_INVALID_CHAR); 
	T_EXPECT_CLICERROR(clic_opt_new(&opt, NULL, "--test-", NULL, 0, CLIC_INT, false),
		CLIC_ERR_LONG_INVALID_CHAR);

	T_EXPECT_TRUE(opt == NULL);
}

static void test_opt_add_argument(void)
{
	clic_opt *opt = NULL;
	clic_opt_new(&opt, "t", "tags", NULL, 2, CLIC_STRING, false);

	T_EXPECT_CLICERROR(clic_opt_add_argument("a", opt), CLIC_OK);
	T_EXPECT_CLICERROR(clic_opt_add_argument("b", opt), CLIC_OK);
	T_EXPECT_CLICERROR(clic_opt_add_argument("c", opt), CLIC_ERR_TOO_MANY_ARGS);
	T_EXPECT_TRUE(clic_opt_get_argc(opt) == 2);

	clic_opt_free_all(opt);
}

static void test_opt_list(void)
{
	clic_opt *head = NULL, *a = NULL, *b = NULL, *found = NULL;
	clic_opt_new(&a, "-a", "--alpha", NULL, 0, CLIC_NULL, false);
	clic_opt_new(&b, "-b", "--beta", NULL, 0, CLIC_NULL, false);

	T_EXPECT_CLICERROR(clic_opt_add_to_list(a, &head), CLIC_OK);
	T_EXPECT_CLICERROR(clic_opt_add_to_list(b, &head), CLIC_OK);

	T_EXPECT_CLICERROR(clic_opt_find(head, "-a", &found), CLIC_OK);
	T_EXPECT_TRUE(found == a);
	T_EXPECT_CLICERROR(clic_opt_find(head, "--beta", &found), CLIC_OK);
	T_EXPECT_TRUE(found == b);
	T_EXPECT_CLICERROR(clic_opt_find(head, "-z", &found), CLIC_ERR_NOT_FOUND);

	// duplicata: a rejeitada continua sendo de quem criou
	clic_opt *dup = NULL;
	clic_opt_new(&dup, "-a", "--gamma", NULL, 0, CLIC_NULL, false);
	T_EXPECT_CLICERROR(clic_opt_add_to_list(dup, &head), CLIC_ERR_DUPLICATE);
	clic_opt_free_all(dup);

	clic_opt_free_all(head);   // libera a e b
}

int main(void)
{
	printf("Option tests;\n");
	test_opt_valid();
	test_opt_null_args();
	test_opt_check_provided();
	test_opt_invalid_short();
	test_opt_invalid_long();
	test_opt_add_argument();
	test_opt_list();
	return T_SUMMARY();
}