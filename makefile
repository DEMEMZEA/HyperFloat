CXX = g++
CXXFLAGS = -O3 -Wall -std=c++23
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

.PHONY: all install clean