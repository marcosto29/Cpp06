#include "ScalarConverter.hpp"

//CONVERTERS
void NumberToChar(int number)
{
    std::cout << "char: ";
	if (number < 32 || number > 126)
		std::cout << "Non displayable" << std::endl;
    else
	    std::cout << static_cast<char>(number) << std::endl;
}


//INTEGER
void CastWholeNumber(long number)
{

    NumberToChar(number);
    std::cout << "int: " << number << std::endl;
    std::cout << "float: " << number << ".0f" << std::endl;
    std::cout << "double: " << number << ".0" << std::endl;
}

//FLOAT
void CastDecimalNumber(double number)
{
    int intNumber;
	bool isWhole = false;
	
	if (number == static_cast<int>(number))
		isWhole = true;
	intNumber = static_cast<int>(number);
    NumberToChar(intNumber);
    std::cout << "int: " << intNumber << std::endl;
    std::cout << "float: " << number;
	if (isWhole)
		std::cout << ".0";
	std::cout << "f" << std::endl;
    std::cout << "double: " << number;
	if (isWhole)
		std::cout << ".0";
	std::cout << std::endl;
}

//STRING
void StringToDouble(std::string str)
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

void StringToFloat(std::string str)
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

void CastString(std::string str)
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

//functions
void ScalarConverter::convert(char* literal)
{
    errno = 0;
    char *end;
    double val = std::strtod(literal, &end);

    if (end == literal
        || (*end != '\0' && !(*end == 'f' && *(end + 1) == '\0'))
        || errno == ERANGE
		|| val > LONG_MAX 
		|| val < LONG_MIN
	)
    {
        CastString(literal);
        return;
    }

    bool wholeNumber = (val == static_cast<long>(val));
    if (wholeNumber)
        CastWholeNumber(val);
    else
        CastDecimalNumber(val);
}