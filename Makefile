CXXFLAGS = -g -Wall -Wextra -Werror -std=c++20
LDLIBS   = -lgtest -lgtest_main -pthread

TARGET := string_test
SRCS   := String.cpp String.test.cpp
HDRS   := String.hpp
OBJS   := $(SRCS:.cpp=.o)

.PHONY: all test clean format check-format

all: $(TARGET)

$(TARGET): $(OBJS)
	g++ $(CXXFLAGS) $^ -o $@ $(LDLIBS)

%.o: %.cpp $(HDRS)
	g++ $(CXXFLAGS) -c $< -o $@

test: $(TARGET)
	./$(TARGET)

format:
	clang-format -i $(SRCS) $(HDRS)

check-format:
	clang-format --dry-run --Werror $(SRCS) $(HDRS)

clean:
	rm -f $(OBJS) $(TARGET)