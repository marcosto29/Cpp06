CXX = g++

CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -g

TARGET = Identify

SRCS = main.cpp A.cpp B.cpp C.cpp Base.cpp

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