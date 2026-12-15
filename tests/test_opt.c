#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

#include "clic/arity.h"
#include "clic/error.h"
#include "clic/opt.h"

#include "tests_macros.h"

void test_fn(clic_opt *opt, void *user_data){
	(void)opt;
	(void)user_data;
	return;
}

static void test_opt_valid(void)
{
	clic_opt *opt = NULL;

	// forma completa
	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, "-t", "--test", "Test flag", CLIC_VALUE_FLAG, test_fn, true),
		CLIC_OK);
	T_EXPECT_TRUE(opt != NULL);
	clic_opt_free_all(opt);

	// só nome curto
	opt = NULL;
	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, "-t", NULL, "Test flag", CLIC_VALUE_FLAG, test_fn, false),
		CLIC_OK);
	clic_opt_free_all(opt);

	// só nome longo
	opt = NULL;
	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, NULL, "--test", NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_OK);
	clic_opt_free_all(opt);

	// sem prefixo de hífen (o normalize aceita)
	opt = NULL;
	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, "t", "test", NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_OK);
	clic_opt_free_all(opt);
}

static void test_opt_null_args(void)
{
	clic_opt *opt = NULL;

	T_EXPECT_CLICERROR(
		clic_opt_new(NULL, "-t", "--test", NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_ERR_NULL_ARG);

	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, NULL, NULL, NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_ERR_NO_NAME);

	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, NULL, "--test", NULL, CLIC_VALUE_MULTI, NULL, false),
		CLIC_ERR_NULL_ARG);
	T_EXPECT_TRUE(opt == NULL);
}

static void test_opt_check_provided(void)
{
	clic_opt *opt = NULL;
	clic_opt_new(&opt, "-t", "--test", NULL, CLIC_VALUE_FLAG, test_fn, false);

	T_EXPECT_FALSE(clic_opt_was_provided(opt));   // recém-criada
	clic_opt_mark_provided(opt);
	T_EXPECT_TRUE(clic_opt_was_provided(opt));

	// NULL é tratado sem crash
	T_EXPECT_FALSE(clic_opt_was_provided(NULL));
	clic_opt_mark_provided(NULL);

	clic_opt_free_all(opt);
}

static void test_opt_invalid_short(void)
{
	clic_opt *opt = NULL;

	T_EXPECT_CLICERROR(clic_opt_new(&opt, "-ab", NULL, NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_ERR_SHORT_TOO_LONG);
	T_EXPECT_CLICERROR(clic_opt_new(&opt, "", "--ok", NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_ERR_SHORT_TOO_LONG);       // vazio: strlen != 1
	T_EXPECT_CLICERROR(clic_opt_new(&opt, "-", "--ok", NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_ERR_SHORT_TOO_LONG);       // só o hífen: p fica vazio
	T_EXPECT_CLICERROR(clic_opt_new(&opt, "-1", NULL, NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_ERR_SHORT_INVALID_CHAR);   // dígito
	T_EXPECT_CLICERROR(clic_opt_new(&opt, "-=", NULL, NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_ERR_SHORT_INVALID_CHAR);
	T_EXPECT_CLICERROR(clic_opt_new(&opt, " ", NULL, NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_ERR_SHORT_INVALID_CHAR);   // espaço

	T_EXPECT_TRUE(opt == NULL);         // em erro, *out continua NULL
}

static void test_opt_invalid_long(void)
{
	clic_opt *opt = NULL;

	T_EXPECT_CLICERROR(clic_opt_new(&opt, NULL, "--", NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_ERR_LONG_TOO_SHORT);       // só o prefixo
	T_EXPECT_CLICERROR(clic_opt_new(&opt, NULL, "", NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_ERR_LONG_TOO_SHORT);
	T_EXPECT_CLICERROR(clic_opt_new(&opt, NULL, "---x", NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_ERR_LONG_INVALID_CHAR);    // sobra "-x" depois de tirar "--"
	T_EXPECT_CLICERROR(clic_opt_new(&opt, NULL, "--te=st", NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_ERR_LONG_INVALID_CHAR);    // '='
	T_EXPECT_CLICERROR(clic_opt_new(&opt, NULL, "--te st", NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_ERR_LONG_INVALID_CHAR);    // espaço
	T_EXPECT_CLICERROR(clic_opt_new(&opt, NULL, "--test-", NULL, CLIC_VALUE_FLAG, test_fn, false),
		CLIC_ERR_LONG_INVALID_CHAR);    // termina com símbolo

	T_EXPECT_TRUE(opt == NULL);
}

static void test_opt_invalid_arity(void)
{
	clic_opt *opt = NULL;

	// ajuste ao seu tipo: se for enum, um valor fora da lista
	T_EXPECT_CLICERROR(
		clic_opt_new(&opt, "-t", "--test", NULL, (clic_value_arity)999, NULL, false),
		CLIC_ERR_INVALID_ARITY);
	T_EXPECT_TRUE(opt == NULL);
}
int main(void)
{
	test_opt_valid();
	test_opt_check_provided();
	test_opt_null_args();
	test_opt_invalid_arity();
	test_opt_invalid_short();
	test_opt_invalid_long();
	return T_SUMMARY();
}
