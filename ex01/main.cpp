#include "Serializer.hpp"

static void printData(const Data& info, const std::string& label)
{
    std::cout << label << std::endl;
    std::cout << "  Name: " << info.name << std::endl;
    std::cout << "  Age: " << info.age << std::endl;
    std::cout << "  Height: " << info.height << std::endl;
    std::cout << "  Grade: " << info.grade << std::endl;
}

int main()
{
    Data first("Alice", 25, 1.65f, 'A');

    printData(first, "Original");
    std::cout << std::endl;

    uintptr_t raw1 = Serializer::serialize(&first);

    std::cout << "Serialized: " << raw1 << std::endl;

    Data* ptr1 = Serializer::deserialize(raw1);

    printData(*ptr1, "Deserialized:");
    std::cout << std::endl;

    std::cout << "Pointer validation: " << (ptr1 == &first ? "OK" : "FAIL") << std::endl;

    return 0;
}
