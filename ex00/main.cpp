#include "ScalarConverter.hpp"
#include <iostream>

int main(int ac, char* av[])
{
    if (ac > 1)
    {
        for (int idx = 1; idx < ac; ++idx)
        {
            ScalarConverter::convert(av[idx]);
            std::cout << std::endl;
        }
        return 0;
    }

    return 0;
}
