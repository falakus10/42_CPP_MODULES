#ifndef ScalarConverter_HPP
#define ScalarConverter_HPP

#include <iostream>
#include <string>
#include <cstdlib>
#include <iomanip>

typedef enum
{
	INT,
	FLOAT,
	CHAR,
	DOUBLE,
	PSEUDO
}	types_t;

class ScalarConverter
{
	private:
		ScalarConverter();
		ScalarConverter(const ScalarConverter &other);
		~ScalarConverter();
		ScalarConverter &operator=(const ScalarConverter &other);
	public:
		static void convert(const std::string str);

};

#endif