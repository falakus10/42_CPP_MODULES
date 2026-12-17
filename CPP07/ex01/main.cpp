#include "iter.hpp"

int main()
{
	int ar[5] = {1, 2, 3, 4, 5};
	std::string arr[3] = {"hello", "Merhaba", "Hallo"};
	float arry[4] = {3.2f, 4.5f, 7.6f, 8.3f};

	::iter(ar, 5, print<int>);
	::iter(arr, 3, print<std::string>);
	::iter(arry, 4, print<float>);

	const int c[3] = {7, 8, 9};
	::iter(c, 3, print<int>);

	::iter(ar, 5, increment<int>);
	::iter(ar, 5, print<int>);
	
	return (0);
}