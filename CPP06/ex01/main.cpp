#include "ScalarConverter.hpp"

static void test(const std::string str)
{
	std::cout << "input: \"" << str << "\"" << std::endl;
	ScalarConverter::convert(str);
	std::cout << "--------------------" << std::endl;
}

int main()
{
	// char
	test("a");
	test("*");
	test("f");
	test("+");
	test(".");

	// int
	test("0");
	test("7");
	test("-42");
	test("+42");

	// char siniri
	test("31");
	test("32");
	test("126");
	test("127");
	test("128");
	test("-128");
	test("-129");

	// int siniri
	test("2147483647");
	test("2147483648");
	test("-2147483648");
	test("-2147483649");

	// float
	test("0.0f");
	test("-4.2f");
	test("4.25f");
	test("42.f");
	test("1000000000000000000000000000000000000000.0f");

	// double
	test("0.0");
	test("-4.2");
	test("4.25");
	test(".5");
	test("127.9");
	test("2147483647.9");
	test("1000000000000000000000000000000000000000.0");

	// pseudo
	test("nan");
	test("nanf");
	test("+inf");
	test("-inf");
	test("+inff");
	test("-inff");

	// hatali girdiler
	test("");
	test("abc");
	test("12a");
	test("42f");
	test("1.2.3");
	test("--1");
	test(".f");
	test("+.");
	test("inf");
	test("1e5");

	return (0);
}
