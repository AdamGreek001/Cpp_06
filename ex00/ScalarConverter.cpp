#include "ScalarConverter.hpp"
#include <limits>
#include <cstdio>

ScalarConverter::ScalarConverter() {}
ScalarConverter::ScalarConverter(const ScalarConverter&) {}
ScalarConverter& ScalarConverter::operator=(const ScalarConverter&) { return *this; }
ScalarConverter::~ScalarConverter() {}

enum LiteralType { TYPE_CHAR, TYPE_INT, TYPE_FLOAT, TYPE_DOUBLE, TYPE_SPECIAL, TYPE_INVALID };

static bool checkNan(double val)
{
    return val != val;
}

static bool checkInf(double val)
{
    return val == std::numeric_limits<double>::infinity() || 
           val == -std::numeric_limits<double>::infinity();
}

static LiteralType identifyType(const std::string& str)
{
    if (str == "nan" || str == "nanf" || 
        str == "+inf" || str == "+inff" || 
        str == "inf" || str == "inff" ||
        str == "-inf" || str == "-inff")
        return TYPE_SPECIAL;
    
    if (str.length() == 3 && str[0] == '\'' && str[2] == '\'')
        return TYPE_CHAR;
    
    if (str.length() == 1 && !std::isdigit(str[0]))
        return TYPE_CHAR;
    
    if (!str.empty() && str[str.length() - 1] == 'f' && str.find('.') != std::string::npos)
    {
        std::string substr = str.substr(0, str.length() - 1);
        std::istringstream stream(substr);
        double num;
        if (stream >> num && (stream.eof() || (stream.peek() == EOF)))
            return TYPE_FLOAT;
    }
    
    if (str.find('.') == std::string::npos && str.find('f') == std::string::npos)
    {
        bool allDigits = true;
        for (size_t pos = 0; pos < str.length(); ++pos)
        {
            if (pos == 0 && str[pos] == '-')
                continue;
            if (!std::isdigit(str[pos]))
            {
                allDigits = false;
                break;
            }
        }
        if (allDigits && !str.empty() && !(str.length() == 1 && str[0] == '-'))
        {
            std::istringstream stream(str);
            long long num;
            if (stream >> num && stream.eof())
                return TYPE_INT;
        }
    }
    
    if (str.find('.') != std::string::npos && str.find('f') == std::string::npos)
    {
        std::istringstream stream(str);
        double num;
        if (stream >> num && (stream.eof() || (stream.peek() == EOF)))
            return TYPE_DOUBLE;
    }
    
    return TYPE_INVALID;
}

static void printSpecial(const std::string& str)
{
    if (str == "nan" || str == "nanf")
    {
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;
        std::cout << "float: nanf" << std::endl;
        std::cout << "double: nan" << std::endl;
    }
    else if (str == "+inf" || str == "+inff" || str == "inf" || str == "inff")
    {
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;
        std::cout << "float: +inff" << std::endl;
        std::cout << "double: +inf" << std::endl;
    }
    else if (str == "-inf" || str == "-inff")
    {
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;
        std::cout << "float: -inff" << std::endl;
        std::cout << "double: -inf" << std::endl;
    }
}

static void printCharLiteral(const std::string& str)
{
    char ch;
    if (str.length() == 3 && str[0] == '\'' && str[2] == '\'')
        ch = str[1];
    else
        ch = str[0];
    
    std::cout << "char: '" << ch << "'" << std::endl;
    std::cout << "int: " << static_cast<int>(ch) << std::endl;
    std::cout << "float: " << static_cast<float>(ch) << ".0f" << std::endl;
    std::cout << "double: " << static_cast<double>(ch) << ".0" << std::endl;
}

static void printAllTypes(double val)
{
    std::cout << "char: ";
    if (val < CHAR_MIN || val > CHAR_MAX || checkNan(val) || checkInf(val))
        std::cout << "impossible";
    else
    {
        char ch = static_cast<char>(val);
        if (std::isprint(ch))
            std::cout << "'" << ch << "'";
        else
            std::cout << "Non displayable";
    }
    std::cout << std::endl;

    std::cout << "int: ";
    if (val < INT_MIN || val > INT_MAX || checkNan(val) || checkInf(val))
        std::cout << "impossible";
    else
        std::cout << static_cast<int>(val);
    std::cout << std::endl;

    std::cout << "float: ";
    float flt = static_cast<float>(val);
    if (checkNan(flt))
        std::cout << "nanf";
    else if (checkInf(flt))
        std::cout << (flt > 0 ? "+inff" : "-inff");
    else if (flt == std::floor(flt))
        std::cout << flt << ".0f";
    else
    {
        std::cout.unsetf(std::ios::floatfield);
        std::cout << flt << "f";
    }
    std::cout << std::endl;

    std::cout << "double: ";
    if (checkNan(val))
        std::cout << "nan";
    else if (checkInf(val))
        std::cout << (val > 0 ? "+inf" : "-inf");
    else if (val == std::floor(val))
        std::cout << val << ".0";
    else
    {
        std::cout.unsetf(std::ios::floatfield);
        std::cout << val;
    }
    std::cout << std::endl;
}

static void parseAndConvert(const std::string& str, LiteralType kind)
{
    std::istringstream stream(str);
    double val;
    bool needTrim = (kind == TYPE_FLOAT);
    
    std::string parseStr = str;
    if (needTrim)
        parseStr = str.substr(0, str.length() - 1);
    
    stream.str(parseStr);
    stream.clear();
    
    if (!(stream >> val))
    {
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;
        std::cout << "float: impossible" << std::endl;
        std::cout << "double: impossible" << std::endl;
        return;
    }
    
    printAllTypes(val);
}

void ScalarConverter::convert(const std::string& input)
{
    LiteralType kind = identifyType(input);
    
    switch (kind)
    {
        case TYPE_SPECIAL:
            printSpecial(input);
            break;
        case TYPE_CHAR:
            printCharLiteral(input);
            break;
        case TYPE_INT:
        case TYPE_FLOAT:
        case TYPE_DOUBLE:
            parseAndConvert(input, kind);
            break;
        case TYPE_INVALID:
        default:
            std::cout << "char: impossible" << std::endl;
            std::cout << "int: impossible" << std::endl;
            std::cout << "float: impossible" << std::endl;
            std::cout << "double: impossible" << std::endl;
            break;
    }
}
