#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstdlib>

Base* generate(void)
{
    srand(time(NULL));
    int number = std::rand() % 3;

    switch (number){
        case 0: return new A();
        case 1: return new B();
        case 2: return new C();
    }
    return NULL;
}

void    identify(Base* p)
{
    if (dynamic_cast<A*>(p) != NULL)
        std::cout << "A" << std::endl;
    if (dynamic_cast<B*>(p) != NULL)
        std::cout << "B" << std::endl;
    if (dynamic_cast<C*>(p) != NULL)
        std::cout << "C" << std::endl;
}

void    identify(Base& p)
{
    try
    {
        dynamic_cast<A&>(p);
        std::cout << "A" << std::endl;
    }
    catch(const std::exception &e){ }
    try
    {
        dynamic_cast<B&>(p);
        std::cout << "B" << std::endl;
    }
    catch(const std::exception &e){ }
    try
    {
        dynamic_cast<C&>(p);
        std::cout << "C" << std::endl;

    }
    catch(const std::exception &e){ }
    return;
}

int main()
{
    Base *ptr = generate();
    identify(ptr);
    identify(*ptr);
    delete ptr;

    return 0;
}