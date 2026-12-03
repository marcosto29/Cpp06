#include "ScalarConverter.hpp"

int main(int argc, char *argv[])
{
    (void)argv;
    if (argc <= 1)
    {
        std::cout << "No hay suficientes parametros" << std::endl;
        return 1;
    }
    ScalarConverter::convert(argv[1]);
}