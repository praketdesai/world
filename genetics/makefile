# Makefile for genetics library
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic-errors -Weffc++ -Wno-unused-parameter
TARGET = gene_test
SOURCES = gene_test.cpp Encoding.cpp

# Default target
all: build

# Build target - compile the test executable
build: $(TARGET)

# Link the target (headers are header-only, so no separate compilation needed)
$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

# Run target - execute the compiled test
run: $(TARGET)
	./$(TARGET)

# Clean target
clean:
	rm -f $(TARGET)

# Declare phony targets
.PHONY: all build run clean