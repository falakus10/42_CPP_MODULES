#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <stdlib.h>
#include <ctime>

Base* generate(void)
{
	int random = rand() % 10;

	if (!(random % 3))
		return (new A);
	else if (!(random % 2))
		return (new B);
	else
		return (new C);

}

void identify(Base *p)
{
	if (dynamic_cast<A *>(p))
		std::cout << "A" << std::endl;
	else if (dynamic_cast<B *>(p))
		std::cout << "B" << std::endl;
	else if (dynamic_cast<C *>(p))
		std::cout << "C" << std::endl;
}

void identify(Base &p)
{
	try
	{
		(void)dynamic_cast<A &>(p);
		std::cout << "A" << std::endl;
		return ;
	}
	catch (...) {}
	try
	{
		(void)dynamic_cast<B &>(p);
		std::cout << "B" << std::endl;
		return ;
	}
	catch (...) {}
	try
	{
		(void)dynamic_cast<C &>(p);
		std::cout << "C" << std::endl;
	}
	catch (...) {}
}


int main()
{
	srand(time(NULL));

	Base *p1 = generate();
	Base *p2 = generate();
	Base *p3 = generate();
	Base *p4 = generate();

	identify(p1);
	identify(p2);
	identify(*p3);
	identify(*p4);

	delete p1;
	delete p2;
	delete p3;
	delete p4;


}
