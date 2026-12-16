#include "tests_macros.h"
#include "clic/type.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void test_clic_to_int(void)
{
	int n = -999;
	T_EXPECT_TYPE_SUCCESS(clic_to_int("1", &n), n, 1);
	T_EXPECT_TYPE_SUCCESS(clic_to_int("-1", &n), n, -1);
	T_EXPECT_TYPE_SUCCESS(clic_to_int("2147483647", &n), n, INT_MAX);
	T_EXPECT_TYPE_SUCCESS(clic_to_int("-2147483648", &n), n, INT_MIN);

	n = -999;
	T_EXPECT_TYPE_FAIL(clic_to_int("2147483648", &n), n, -999);
	T_EXPECT_TYPE_FAIL(clic_to_int("-2147483649", &n), n, -999);
	T_EXPECT_TYPE_FAIL(clic_to_int("99999999999999999999", &n), n, -999);
	T_EXPECT_TYPE_FAIL(clic_to_int("-99999999999999999999", &n), n, -999);
	T_EXPECT_TYPE_FAIL(clic_to_int("abc", &n), n, -999);   // erro do long chega aqui
	T_EXPECT_TYPE_FAIL(clic_to_int(NULL, &n), n, -999);
	T_EXPECT_FALSE(clic_to_int("1", NULL));
}

static void test_clic_to_long(void)
{
	long n = -999;
	T_EXPECT_TYPE_SUCCESS(clic_to_long("-1", &n), n, -1);
	T_EXPECT_TYPE_SUCCESS(clic_to_long("1",&n), n , 1);
	T_EXPECT_TYPE_SUCCESS(clic_to_long("   12123   ",&n), n, 12123);
	T_EXPECT_TYPE_SUCCESS(clic_to_long("9223372036854775807", &n), n, LONG_MAX);
	T_EXPECT_TYPE_SUCCESS(clic_to_long("-9223372036854775808", &n), n, LONG_MIN);
	T_EXPECT_TYPE_SUCCESS(clic_to_long("007", &n) , n, 7);
	T_EXPECT_TYPE_SUCCESS(clic_to_long("-0", &n) , n, 0);
	T_EXPECT_TYPE_SUCCESS(clic_to_long("+3", &n) , n, 3);

	n = -999;
	T_EXPECT_TYPE_FAIL(clic_to_long("",&n) , n, -999);		// vazio
	T_EXPECT_TYPE_FAIL(clic_to_long("Bom dia!",&n) , n, -999);	// letra
	T_EXPECT_TYPE_FAIL(clic_to_long("12abc", &n) , n, -999);      	// sobrou texto
	T_EXPECT_TYPE_FAIL(clic_to_long("abc12", &n) , n, -999);      	// começa com letra
	T_EXPECT_TYPE_FAIL(clic_to_long("12 34", &n) , n, -999);      	// espaço no meio
	T_EXPECT_TYPE_FAIL(clic_to_long("1.5", &n) , n, -999);        	// decimal
	T_EXPECT_TYPE_FAIL(clic_to_long("0x1F", &n) , n, -999);       	// hex (base 10 rejeita)
	T_EXPECT_TYPE_FAIL(clic_to_long("-", &n) , n, -999);          	// só o sinal
	T_EXPECT_TYPE_FAIL(clic_to_long("   ", &n) , n, -999);        	// só espaços
	T_EXPECT_TYPE_FAIL(clic_to_long("99999999999999999999", &n) , n, -999); // overflow do long
	T_EXPECT_TYPE_FAIL(clic_to_long("-99999999999999999999", &n) , n, -999);
}

static void test_clic_to_double(void)
{
	double n = -999.0;
	T_EXPECT_TYPE_SUCCESS(clic_to_double("-1", &n), n, -1.0);
	T_EXPECT_TYPE_SUCCESS(clic_to_double("-1.0", &n), n, -1.0);
	T_EXPECT_TYPE_SUCCESS(clic_to_double("0.25", &n), n, 0.25);
	T_EXPECT_TYPE_SUCCESS(clic_to_double(".5", &n), n, 0.5);
	T_EXPECT_TYPE_SUCCESS(clic_to_double("3.", &n), n, 3.0);
	T_EXPECT_TYPE_SUCCESS(clic_to_double("1e3", &n), n, 1000.0);
	T_EXPECT_TYPE_SUCCESS(clic_to_double("  2.5  ", &n), n, 2.5);

	n = -999.0;
	T_EXPECT_TYPE_FAIL(clic_to_double("", &n), n, -999.0);
	T_EXPECT_TYPE_FAIL(clic_to_double("abc", &n), n, -999.0);
	T_EXPECT_TYPE_FAIL(clic_to_double("1.5abc", &n), n, -999.0);
	T_EXPECT_TYPE_FAIL(clic_to_double("1,5", &n), n, -999.0);     // vírgula
	T_EXPECT_TYPE_FAIL(clic_to_double("1 2", &n), n, -999.0);
	T_EXPECT_TYPE_FAIL(clic_to_double("nan", &n), n, -999.0);
	T_EXPECT_TYPE_FAIL(clic_to_double("inf", &n), n, -999.0);
	T_EXPECT_TYPE_FAIL(clic_to_double("-infinity", &n), n, -999.0);
	T_EXPECT_TYPE_FAIL(clic_to_double("1e999", &n), n, -999.0);   // overflow
	T_EXPECT_TYPE_FAIL(clic_to_double("1e-999", &n), n, -999.0);  // underflow (ERANGE)
	T_EXPECT_TYPE_FAIL(clic_to_double(NULL, &n), n, -999.0);
}

static void test_clic_to_float(void)
{
	float n = -999.0f;
	T_EXPECT_TYPE_SUCCESS(clic_to_float("1.5", &n), n, 1.5f);
	T_EXPECT_TYPE_SUCCESS(clic_to_float("-0.25", &n), n, -0.25f);
	T_EXPECT_TYPE_SUCCESS(clic_to_float("0.1", &n), n, 0.1f);       // arredonda igual
	T_EXPECT_TYPE_SUCCESS(clic_to_float("3.4e38", &n), n, 3.4e38f); // perto do limite

	n = -999.0f;
	T_EXPECT_TYPE_FAIL(clic_to_float("3.5e38", &n), n, -999.0f);    // passou de FLT_MAX
	T_EXPECT_TYPE_FAIL(clic_to_float("-3.5e38", &n), n, -999.0f);
	T_EXPECT_TYPE_FAIL(clic_to_float("nan", &n), n, -999.0f);
	T_EXPECT_TYPE_FAIL(clic_to_float("abc", &n), n, -999.0f);
	T_EXPECT_TYPE_FAIL(clic_to_float(NULL, &n), n, -999.0f);
}

static void test_clic_to_uint(void)
{
	unsigned int n = 333;
	T_EXPECT_TYPE_SUCCESS(clic_to_uint("0", &n), n, 0);
	T_EXPECT_TYPE_SUCCESS(clic_to_uint("42", &n), n, 42);
	T_EXPECT_TYPE_SUCCESS(clic_to_uint("+5", &n), n, 5);
	T_EXPECT_TYPE_SUCCESS(clic_to_uint("4294967295", &n), n, UINT_MAX);

	n = 333;
	T_EXPECT_TYPE_FAIL(clic_to_uint("4294967296", &n), n, 333);   // UINT_MAX + 1
	T_EXPECT_TYPE_FAIL(clic_to_uint("-1", &n), n, 333);
	T_EXPECT_TYPE_FAIL(clic_to_uint("  -1", &n), n, 333);         // espaço antes do '-'
	T_EXPECT_TYPE_FAIL(clic_to_uint("abc", &n), n, 333);
	T_EXPECT_TYPE_FAIL(clic_to_uint("99999999999999999999999", &n), n, 333);
	T_EXPECT_TYPE_FAIL(clic_to_uint(NULL, &n), n, 333);
}

static void test_clic_to_ulong(void)
{
	unsigned long int n = 333;
	T_EXPECT_TYPE_SUCCESS(clic_to_ulong("1",&n) , n, 1);
	T_EXPECT_TYPE_SUCCESS(clic_to_ulong("18446744073709551615", &n) , n, ULONG_MAX);
	T_EXPECT_TYPE_SUCCESS(clic_to_ulong("     123     ", &n), n, 123);
	T_EXPECT_TYPE_SUCCESS(clic_to_ulong("123   ", &n), n, 123);
	T_EXPECT_TYPE_SUCCESS(clic_to_ulong("0123", &n), n, 123);

	n = 333;
	T_EXPECT_TYPE_FAIL(clic_to_ulong("-1", &n), n, 333);
	T_EXPECT_TYPE_FAIL(clic_to_ulong("", &n), n, 333);
	T_EXPECT_TYPE_FAIL(clic_to_ulong("abc", &n), n, 333);
	T_EXPECT_TYPE_FAIL(clic_to_ulong(" ", &n), n, 333);
	T_EXPECT_TYPE_FAIL(clic_to_ulong("abc123", &n), n, 333);
	T_EXPECT_TYPE_FAIL(clic_to_ulong("123asd", &n), n, 333);
	T_EXPECT_TYPE_FAIL(clic_to_ulong("0x0123", &n), n, 333);
	T_EXPECT_TYPE_FAIL(clic_to_ulong("999999999999999999999999", &n), n, 333);
}

static void test_clic_to_string(void)
{
	const char *s;
	T_EXPECT_FALSE(clic_to_string(NULL, &s));
	T_EXPECT_FALSE(clic_to_string("Valido", NULL));

	T_EXPECT_FALSE(clic_to_string("", &s));
	T_EXPECT_TRUE(clic_to_string("Valido", &s));
}

static void test_clic_to_char(void)
{
	char c = 'X';
	T_EXPECT_TYPE_SUCCESS(clic_to_char("a", &c), c, 'a');
	T_EXPECT_TYPE_SUCCESS(clic_to_char("Z", &c), c, 'Z');
	T_EXPECT_TYPE_SUCCESS(clic_to_char("0", &c), c, '0');
	T_EXPECT_TYPE_SUCCESS(clic_to_char("-", &c), c, '-');
	T_EXPECT_TYPE_SUCCESS(clic_to_char(" ", &c), c, ' ');

	c = 'X';
	T_EXPECT_TYPE_FAIL(clic_to_char(NULL, &c), c, 'X');
	T_EXPECT_TYPE_FAIL(clic_to_char("", &c), c, 'X');
	T_EXPECT_TYPE_FAIL(clic_to_char("ab", &c), c, 'X');
	T_EXPECT_TYPE_FAIL(clic_to_char("abc", &c), c, 'X');
	T_EXPECT_TYPE_FAIL(clic_to_char(" a", &c), c, 'X');
	T_EXPECT_TYPE_FAIL(clic_to_char("a ", &c), c, 'X');
	T_EXPECT_FALSE(clic_to_char("a", NULL));
	T_EXPECT_FALSE(clic_to_char(NULL, NULL));
}

static void test_clic_convert(void)
{
	/* Sucessos por tipo */
	const char *str = NULL;
	const char *input_str = "hello";
	T_EXPECT_TRUE(clic_convert(input_str, CLIC_STRING, &str));
	T_EXPECT_TRUE(str != NULL && strcmp(str, input_str) == 0);

	char c = 'X';
	T_EXPECT_TYPE_SUCCESS(clic_convert("a", CLIC_CHAR, &c), c, 'a');

	int i = -999;
	T_EXPECT_TYPE_SUCCESS(clic_convert("-42", CLIC_INT, &i), i, -42);

	long l = -999;
	T_EXPECT_TYPE_SUCCESS(clic_convert("1000000", CLIC_LONG, &l), l, 1000000L);

	unsigned int u = 333;
	T_EXPECT_TYPE_SUCCESS(clic_convert("42", CLIC_UINT, &u), u, 42);

	unsigned long ul = 333;
	T_EXPECT_TYPE_SUCCESS(clic_convert("999999", CLIC_ULONG, &ul), ul, 999999UL);

	double d = -999.0;
	T_EXPECT_TYPE_SUCCESS(clic_convert("2.5", CLIC_DOUBLE, &d), d, 2.5);

	float f = -999.0f;
	T_EXPECT_TYPE_SUCCESS(clic_convert("1.5", CLIC_FLOAT, &f), f, 1.5f);

	/* Falhas: tipo inválido ou erro na conversão */
	i = -999;
	T_EXPECT_TYPE_FAIL(clic_convert("abc", CLIC_INT, &i), i, -999);
	T_EXPECT_TYPE_FAIL(clic_convert("123", CLIC_NULL, &i), i, -999);
	T_EXPECT_TYPE_FAIL(clic_convert("123", (clic_type)999, &i), i, -999);

	/* Falhas: ponteiros NULL */
	T_EXPECT_TYPE_FAIL(clic_convert(NULL, CLIC_INT, &i), i, -999);
	T_EXPECT_FALSE(clic_convert("123", CLIC_INT, NULL));
	T_EXPECT_FALSE(clic_convert(NULL, CLIC_STRING, NULL));
}

int main(void)
{
	printf("Type conversion tests;\n");
	test_clic_to_long();
	test_clic_to_int();
	test_clic_to_double();
	test_clic_to_float();
	test_clic_to_ulong();
	test_clic_to_uint();
	test_clic_to_double();
	test_clic_convert();
	test_clic_to_string();
	test_clic_to_char();
	T_SUMMARY();
	return 0;
}
