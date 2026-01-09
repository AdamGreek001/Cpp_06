#ifndef SERIALIZER_HPP
#define SERIALIZER_HPP

#include <iostream>
#include <stdint.h>

struct Data
{
Data(std::string n, int a, float h, char g);
std::string name;
int age;
float height;
char grade;
};

class Serializer
{
public:
static uintptr_t serialize(Data* ptr);
static Data* deserialize(uintptr_t raw);

private:
Serializer();
Serializer(const Serializer& src);
Serializer& operator=(const Serializer& src);
~Serializer();
};

#endif
