#ifndef ITER_HPP
#define ITER_HPP

#include <cstddef>
#include <iostream>

template <typename T, typename F>

void iter (T *array, const size_t length, F function)
{
	for (size_t i = 0; i < length; i++)
	{
		function(array[i]);
	}
}

template <typename T>

void print(const T &val)
{
	std::cout << val << std::endl;
}

template <typename T>

void increment(T &val)
{
	val++;
}


#endif