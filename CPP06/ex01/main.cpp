#include "Serializer.hpp"


int main()
{
	Data data;
	data.data = 42;

	uintptr_t raw = Serializer::serialize(&data);
	Data* ptr = Serializer::deserialize(raw);

	std::cout << &data << " " << raw << " " << ptr << std::endl;
	std::cout << (ptr == &data) << std::endl;   // 1
	std::cout << ptr->data << std::endl;        // 42

	return (0);
}