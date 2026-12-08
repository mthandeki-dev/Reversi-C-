CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
SRC      := $(wildcard src/*.cpp)
TARGET   := bin/reversi

all: $(TARGET)

$(TARGET): $(SRC) $(wildcard include/*.h)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) -Iinclude $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf bin

.PHONY: all run clean
