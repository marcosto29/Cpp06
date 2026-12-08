#include "ScalarConverter.hpp"
#include <cfloat>

//CONVERTERS
void    NumberToChar(int number)
{
    std::cout << "char: ";
	if (number < 32 || number > 126)
		std::cout << "Non displayable" << std::endl;
    else
	    std::cout << static_cast<char>(number) << std::endl;
}

bool hasDecimalMarker(const char *literal)
{
    for (int i = 0; literal[i] != '\0'; ++i)
    {
        if (literal[i] == '.' || literal[i] == 'e' || literal[i] == 'E')
            return true;
    }
    return false;
}

//WHOLE NUMBER
void CastWholeNumber(long number)
{
    if (number < INT_MIN || number > INT_MAX)
    {
        std::cout << "char: non displayable" << std::endl;
        std::cout << "int: too long" << std::endl;
    }
    else
    {
        int intNumber = static_cast<int>(number);
        NumberToChar(intNumber);
        std::cout << "int: " << intNumber << std::endl;
    }

    std::cout << "float: " << static_cast<float>(number) << ".0f" << std::endl;
    std::cout << "double: " << static_cast<double>(number) << ".0" << std::endl;
}

//DECIMAL NUMBER
void    CastDecimalNumber(double number)
{
    bool finite = number <= DBL_MAX && number >= -DBL_MAX;
    bool intPossible = finite
        && number > static_cast<double>(INT_MIN) - 1.0
        && number < static_cast<double>(INT_MAX) + 1.0;
    bool isWhole = false;

    if (intPossible)
    {
        int intNumber = static_cast<int>(number);
        isWhole = (number == intNumber);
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
        std::cout << "float: " << static_cast<float>(number);
        if (isWhole)
            std::cout << ".0";
        std::cout << "f" << std::endl;
    }

    if (!finite)
        std::cout << "double: impossible" << std::endl;
    else
    {
        std::cout << "double: " << number;
        if (isWhole)
            std::cout << ".0";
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

void    CastString(std::string str)
{
    std::cout << "char: impossible" << std::endl;
    std::cout << "int: impossible" << std::endl;
    StringToFloat(str);
    StringToDouble(str);
}

// Constructors
ScalarConverter::ScalarConverter()
{
	std::cout << "\e[0;33mDefault Constructor called of ScalarConverter\e[0m" << std::endl;
}

ScalarConverter::ScalarConverter(const ScalarConverter &copy)
{
	(void) copy;
	std::cout << "\e[0;33mCopy Constructor called of ScalarConverter\e[0m" << std::endl;
}

// Destructor
ScalarConverter::~ScalarConverter()
{
	std::cout << "\e[0;31mDestructor called of ScalarConverter\e[0m" << std::endl;
}

// Operators
ScalarConverter & ScalarConverter::operator=(const ScalarConverter &assign)
{
	(void) assign;
	return *this;
}

bool IsPseudoLiteral(const std::string &literal)
{
    return literal == "nan" || literal == "nanf"
        || literal == "+inf" || literal == "+inff"
        || literal == "-inf" || literal == "-inff";
}

bool isWholeNumber(char* literal)
{
    for (int i = 0; literal[i] != '\0'; ++i)
    {
        if (literal[i] == '.' 
            || literal[i] == 'e' || literal[i] == 'E'
        )
            return false;
    }
    return true;
}

//functions
void ScalarConverter::convert(char* literal)
{
    if (IsPseudoLiteral(literal))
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

    if (end == literal 
        || !validEnd
    )
    {
        if (literal[0] != '\0' && literal[1] == '\0')
            CastWholeNumber(static_cast<unsigned char>(literal[0]));
        else
            CastString(literal);
        return;
    }
    if (isWholeNumber(literal) == true)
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
