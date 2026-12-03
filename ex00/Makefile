CXX = g++

CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -g

TARGET = Cast

SRCS = main.cpp ScalarConverter.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	@$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@rm $(OBJS)

fclean: clean
	@rm $(TARGET)

re: fclean all