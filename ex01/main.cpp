#include "Serializer.hpp"

int main()
{
    Data d;
    d.name = "Marcos";
    d.age = 25;

    Data* ptr_d = &d;
    uintptr_t raw = Serializer::serialize(ptr_d);
    Data* ptr_d2 = Serializer::deserialize(raw);

    std::cout << raw << std::endl;
    std::cout << ptr_d << std::endl;
    std::cout << ptr_d2 << std::endl;

    std::cout << ptr_d2->name << std::endl;
    std::cout << ptr_d2->age << std::endl;

    return 0;
}