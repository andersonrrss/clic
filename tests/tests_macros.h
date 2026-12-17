#ifndef TEST_MACROS_H
#define TEST_MACROS_H

#include <stdio.h>
#include "clic/error.h"

#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define RESET "\033[0m"

static int t_fails = 0, t_passed = 0;

#define T_CASE(x) case x: return #x

static inline const char *t_err_name(clic_error e)
{
	switch (e) 
	{
		T_CASE(CLIC_ERR_LONG_TOO_SHORT);
		T_CASE(CLIC_ERR_LONG_INVALID_CHAR);
		T_CASE(CLIC_ERR_SHORT_TOO_LONG);
		T_CASE(CLIC_ERR_SHORT_INVALID_CHAR);
		T_CASE(CLIC_ERR_DUPLICATE);
		T_CASE(CLIC_ERR_NOMEM);
		T_CASE(CLIC_ERR_NOT_FOUND);
		T_CASE(CLIC_ERR_NULL_ARG);
		T_CASE(CLIC_ERR_INTERNAL);
		T_CASE(CLIC_ERR_NO_NAME);
		T_CASE(CLIC_ERR_INVALID_TYPE);
		T_CASE(CLIC_ERR_MISSING_ARGS);
		T_CASE(CLIC_ERR_TOO_MANY_ARGS);
		T_CASE(CLIC_ERR_MISSING_REQUIRED);
		T_CASE(CLIC_ERR_NO_ACTION);
		T_CASE(CLIC_OK);
	}
	return "[UNKNOW]";
}

static inline void t_pass(void) 
{
	//printf(GREEN "PASSED\n" RESET);
	t_passed++;
}

static inline void t_fail(const char *file, int line, const char *expr)
{
	printf(RED "FAIL " RESET "%s:%d %s\n", file, line, expr);
	t_fails++;
}

#define T_EXPECT_TRUE(expr) do {			\
	int _got = (expr);				\
	if(_got) t_pass();				\
	else t_fail(__FILE__, __LINE__, #expr);		\
} while (0)

#define T_EXPECT_FALSE(expr) T_EXPECT_TRUE(!(expr))

#define FORMAT_VALUE(v) _Generic((v), \
	int: "%d", \
	long: "%ld", \
	unsigned int: "%u", \
	unsigned long: "%lu", \
	long long: "%lld", \
	float: "%f", \
	double: "%f", \
	char *: "%s", \
	char: "%c", \
	default: "%d" \
)

#define T_EQ(got, exp) 					\
	if(got == exp) t_pass(); 			\
	else {						\
		t_fail(__FILE__, __LINE__, #got);	\
	    printf(" expected: ");			\
		printf(FORMAT_VALUE(exp), exp);		\
	 	printf( " got: " );			\
		printf(FORMAT_VALUE(got), got);		\
		printf("\n");				\
	}

#define T_EXPECT_CLICERROR(expr, expected) do {		\
	clic_error _got = (expr), _exp = (expected);	\
	if(_got == _exp) t_pass();			\
	else {						\
		t_fail(__FILE__, __LINE__, #expr);	\
		printf(" expected: %s, got: %s\n",	\
			t_err_name(_exp), t_err_name(_got));\
	}						\
} while(0)

#define T_EXPECT_TYPE_SUCCESS(fn, got, expected) do {	\
	T_EXPECT_TRUE(fn);				\
	T_EQ(got, expected);				\
} while(0)

#define T_EXPECT_TYPE_FAIL(fn, got, expected) do {	\
	T_EXPECT_FALSE(fn);				\
	T_EQ(got, expected);				\
} while (0)

#define T_SUMMARY() \
    (printf(GREEN "Passed: %i\t" RED "Failed: %i\n" RESET, t_passed, t_fails), t_fails != 0)
#endif
