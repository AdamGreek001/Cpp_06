#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <exception>
#include <iostream>
#include <ctime>
#include <cstdlib>

Base* generate(void)
{
    int choice = std::rand() % 3;

    if (choice == 0)
        return new A;
    else if (choice == 1)
        return new B;
    else
        return new C;
}

void identify(Base* ptr)
{
    if (dynamic_cast<A*>(ptr))
        std::cout << "A" << std::endl;
    else if (dynamic_cast<B*>(ptr))
        std::cout << "B" << std::endl;
    else if (dynamic_cast<C*>(ptr))
        std::cout << "C" << std::endl;
    else
        std::cout << "Unknown type" << std::endl;
}

void identify(Base& ref)
{
    try {
        (void)dynamic_cast<A&>(ref);
        std::cout << "A" << std::endl;
        return;
    }
    catch (std::exception&) {}

    try {
        (void)dynamic_cast<B&>(ref);
        std::cout << "B" << std::endl;
        return;
    }
    catch (std::exception&) {}

    try {
        (void)dynamic_cast<C&>(ref);
        std::cout << "C" << std::endl;
        return;
    }
    catch (std::exception&) {}

    std::cout << "Unknown type" << std::endl;
}

int main()
{
    std::srand(std::time(0));

    Base* obj1 = generate();
    Base* obj2 = generate();
    Base* obj3 = generate();

    std::cout << "by pointer:" << std::endl;
    identify(obj1);
    identify(obj2);
    identify(obj3);

    std::cout << "\nby reference:" << std::endl;
    identify(*obj1);
    identify(*obj2);
    identify(*obj3);

    delete obj1;
    delete obj2;
    delete obj3;

    return 0;
}
