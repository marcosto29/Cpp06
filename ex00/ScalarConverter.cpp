#include "ScalarConverter.hpp"
#include <cfloat>

bool hasDecimalMarker(const char *literal)
{
    for (int i = 0; literal[i] != '\0'; ++i)
    {
        if (literal[i] == '.' || literal[i] == 'e' || literal[i] == 'E')
            return true;
    }
    return false;
}

bool isPseudoLiteral(const std::string &literal)
{
    return literal == "nan" || literal == "nanf"
        || literal == "+inf" || literal == "+inff"
        || literal == "-inf" || literal == "-inff";
}

void NumberToChar(int number)
{
    std::cout << "char: ";
    if (number < 32 || number > 126)
        std::cout << "Non displayable" << std::endl;
    else
        std::cout << "'" << static_cast<char>(number) << "'" << std::endl;
}

void printFloat(float value, bool whole)
{
    if (whole)
    {
        std::cout.setf(std::ios::fixed);
        std::cout.precision(1);
    }
    std::cout << value << 'f' << std::endl;
    std::cout.unsetf(std::ios::fixed);
    std::cout.precision(6);
}

void printDouble(double value, bool whole)
{
    if (whole)
    {
        std::cout.setf(std::ios::fixed);
        std::cout.precision(1);
    }
    std::cout << value;
    std::cout.unsetf(std::ios::fixed);
    std::cout.precision(6);
}

void CastWholeNumber(long number)
{
    if (number < INT_MIN || number > INT_MAX)
    {
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;
    }
    else
    {
        int intNumber = static_cast<int>(number);
        NumberToChar(intNumber);
        std::cout << "int: " << intNumber << std::endl;
    }

    std::cout << "float: ";
    printFloat(static_cast<float>(number), true);

    std::cout << "double: ";
    printDouble(static_cast<double>(number), true);
    std::cout << std::endl;
}

void CastDecimalNumber(double number)
{
    bool finite = number <= DBL_MAX && number >= -DBL_MAX;   // false con nan
    bool intPossible = finite
        && number > static_cast<double>(INT_MIN) - 1.0
        && number < static_cast<double>(INT_MAX) + 1.0;
    bool isWhole = finite && number == static_cast<double>(static_cast<long>(number));

    if (intPossible)
    {
        int intNumber = static_cast<int>(number);
        NumberToChar(intNumber);
        std::cout << "int: " << intNumber << std::endl;
    }
    else
    {
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;
    }

    if (!finite || number > FLT_MAX || number < -FLT_MAX)
        std::cout << "float: impossible" << std::endl;
    else
    {
        std::cout << "float: ";
        printFloat(static_cast<float>(number), isWhole);
    }

    if (!finite)
        std::cout << "double: impossible" << std::endl;
    else
    {
        std::cout << "double: ";
        printDouble(number, isWhole);
        std::cout << std::endl;
    }
}

//STRING
void    StringToDouble(std::string str)
{
    std::cout << "double: ";
    if (str == "nan" || str == "nanf")
        std::cout << "nan" << std::endl;
    else if (str == "+inf" || str == "+inff")
        std::cout << "+inf" << std::endl;
    else if (str == "-inf" || str == "-inff")
        std::cout << "-inf" << std::endl;
    else
        std::cout << "impossible" << std::endl;
}

void    StringToFloat(std::string str)
{
    std::cout << "float: ";
    if (str == "nan" || str == "nanf")
        std::cout << "nanf" << std::endl;
    else if (str == "+inf" || str == "+inff")
        std::cout << "+inff" << std::endl;
    else if (str == "-inf" || str == "-inff")
        std::cout << "-inff" << std::endl;
    else
        std::cout << "impossible" << std::endl;
}

void CastString(const std::string &str)
{
    std::cout << "char: impossible" << std::endl;
    std::cout << "int: impossible" << std::endl;
    StringToFloat(str);
    StringToDouble(str);
}

//functions
void ScalarConverter::convert(char *literal)
{
    if (isPseudoLiteral(literal))
    {
        CastString(literal);
        return;
    }

    errno = 0;
    char *end;
    double val = std::strtod(literal, &end);
    bool hasF = (*end == 'f' || *end == 'F') && end[1] == '\0';
    bool decimalMarker = hasDecimalMarker(literal);
    bool validEnd = (*end == '\0') || (hasF && decimalMarker);

    if (end == literal || !validEnd)
    {
        if (literal[0] != '\0' && literal[1] == '\0')
            CastWholeNumber(static_cast<unsigned char>(literal[0]));
        else
            CastString(literal);
        return;
    }

    if (!decimalMarker)
    {
        errno = 0;
        char *intEnd;
        long number = std::strtol(literal, &intEnd, 10);

        if (intEnd == literal || *intEnd != '\0')
        {
            CastString(literal);
            return;
        }
        if (errno == ERANGE)
        {
            CastDecimalNumber(val);
            return;
        }
        CastWholeNumber(number);
    }
    else
        CastDecimalNumber(val);
}
