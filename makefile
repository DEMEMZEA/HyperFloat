CXX = g++
CXXFLAGS = -O3 -std=c++23 -Wall -Wextra -Wpedantic
TARGET = libHyperFloat.a
SRC = HyperFloat.cpp
OBJ = $(SRC:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	ar rcs $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

install: $(TARGET)
	cp $(TARGET) /usr/local/lib/
	cp HyperFloat.hpp /usr/local/include/

clean:
	rm -f $(OBJ) $(TARGET)

clear:
	rm -f $(OBJ) $(TARGET)	

.PHONY: all install clean clear