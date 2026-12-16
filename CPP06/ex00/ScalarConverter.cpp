#include "ScalarConverter.hpp"
#include <cctype>
#include <cmath>
#include <limits>
#include <cstdlib>

ScalarConverter::ScalarConverter(){}


ScalarConverter::ScalarConverter(const ScalarConverter &other)
{
	(void)other;
}

ScalarConverter::~ScalarConverter() {}

ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other)
{
	(void)other;
	return (*this);
}

static int count_dots(const std::string str, int len)
{
	int count = 0;

	for (int i = 0; i < len; i++)
	{
		if (str[i] == '.')
			count++;
	}
	return (count);
}

static bool is_all_digit(const std::string str, int len)
{
	int i = 0;
	bool has_digit = false;

	if (str[i] == '+' || str[i] == '-')
		i++;
	for (; i < len; i++)
	{
		if (std::isdigit(static_cast<unsigned char>(str[i])))
			has_digit = true;
		else if (str[i] != '.')
			return (false);
	}
	return (has_digit);
}


static int get_type(const std::string str, int len)
{
	if (str == "nan" || str == "nanf" || str == "+inf" || str == "-inf"
		|| str == "+inff" || str == "-inff")
		return (PSEUDO);
	if (len == 1 && !std::isdigit(static_cast<unsigned char>(str[0])))
		return (CHAR);

	int dots = count_dots(str, len);

	if (dots > 1)
		return (-1);
	if (str[len - 1] == 'f')
	{
		if (dots == 1 && is_all_digit(str, len - 1))
			return (FLOAT);
		return (-1);
	}
	if (!is_all_digit(str, len))
		return (-1);
	if (dots == 1)
		return (DOUBLE);
	return (INT);
}

// char'a sigmayan ilk degerler (bu sinirlar dahil degil)
#define CHAR_LOWER_LIMIT -129.0
#define CHAR_UPPER_LIMIT 128.0

static void print_char(double d)
{
	std::cout << "char: ";
	if (d <= CHAR_LOWER_LIMIT || d >= CHAR_UPPER_LIMIT)
		std::cout << "impossible" << std::endl;
	else if (!std::isprint(static_cast<unsigned char>(static_cast<char>(d))))
		std::cout << "Non displayable" << std::endl;
	else
		std::cout << "'" << static_cast<char>(d) << "'" << std::endl;
}

static void print_int(double d)
{
	std::cout << "int: ";
	if (d >= static_cast<double>(std::numeric_limits<int>::max()) + 1.0
		|| d <= static_cast<double>(std::numeric_limits<int>::min()) - 1.0)
		std::cout << "impossible" << std::endl;
	else
		std::cout << static_cast<int>(d) << std::endl;
}

static void print_number(double d)
{
	if (d == std::floor(d))
	{
		std::cout << std::fixed << std::setprecision(1) << d;
		std::cout.unsetf(std::ios::fixed);
		std::cout << std::setprecision(6);
	}
	else
		std::cout << d;
}

static void print_float(double d)
{
	std::cout << "float: ";
	if (std::fabs(d) > std::numeric_limits<float>::max())
	{
		std::cout << "impossible" << std::endl;
		return ;
	}
	print_number(static_cast<float>(d));
	std::cout << "f" << std::endl;
}

static void print_double(double d)
{
	std::cout << "double: ";
	if (std::fabs(d) > std::numeric_limits<double>::max())
	{
		std::cout << "impossible" << std::endl;
		return ;
	}
	print_number(d);
	std::cout << std::endl;
}

static void print_all(double d)
{
	print_char(d);
	print_int(d);
	print_float(d);
	print_double(d);
}

void ScalarConverter :: convert(const std::string str)
{
	if (str.empty())
		return ;

	int len = str.length();
	int type = get_type(str, len);

	switch (type)
	{
		case (PSEUDO):
			std::cout << "char: impossible" << std::endl;
			std::cout << "int: impossible" << std::endl;
			if (str == "nanf" || str == "+inff" || str == "-inff")
			{
				std::cout << "float: " << str << std::endl;
				std::cout << "double: " << str.substr(0, len - 1) << std::endl;
			}
			else
			{
				std::cout << "float: " << str << "f" << std::endl;
				std::cout << "double: " << str << std::endl;
			}
			break ;
		case (CHAR):
		{
			char c = str[0];
			print_all(static_cast<double>(c));
			break ;
		}
		case (INT):
		{
			double d = std::strtod(str.c_str(), NULL);
			print_all(d);
			break ;
		}
		case (FLOAT):
		{
			float f = static_cast<float>(std::strtod(str.c_str(), NULL));
			print_all(static_cast<double>(f));
			break ;
		}
		case (DOUBLE):
		{
			double d = std::strtod(str.c_str(), NULL);
			print_all(d);
			break ;
		}
		default:
			std::cout << "Error: invalid literal" << std::endl;
			break ;
	}
}
