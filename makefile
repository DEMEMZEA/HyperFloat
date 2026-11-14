CXX = g++
CXXFLAGS = -O3 -std=c++23 -Wall -Wextra -Wpedantic
TARGET = libHyperFloat.a
SRC = HyperFloat.cpp
OBJ = $(SRC:.cpp=.o)
TEST_TARGET = tests/formatting

all: $(TARGET)

$(TARGET): $(OBJ)
	ar rcs $@ $^

%.o: %.cpp HyperFloat.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TEST_TARGET): tests/formatting.cpp $(TARGET) HyperFloat.hpp
	$(CXX) $(CXXFLAGS) -I. $< $(TARGET) -o $@

test: $(TEST_TARGET)
	./$(TEST_TARGET)

install: $(TARGET)
	cp $(TARGET) /usr/local/lib/
	cp HyperFloat.hpp /usr/local/include/

clean:
	rm -f $(OBJ) $(TARGET) $(TEST_TARGET)

clear:
	rm -f $(OBJ) $(TARGET) $(TEST_TARGET)

.PHONY: all test install clean clear
