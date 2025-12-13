# Makefile for QR Code Generator CLI Tool

# Compiler settings
CXX = g++
CXXFLAGS = -std=c++11 -O2 -Wall
LDFLAGS = -lm

# Directories
QRLIB_DIR = ../QR-Code-generator/cpp
QRLIB_SRC = $(QRLIB_DIR)/qrcodegen.cpp
QRLIB_HDR = $(QRLIB_DIR)/qrcodegen.hpp

# Source files
SRC = qrgen.cpp
OBJ = qrgen.o qrcodegen.o
TARGET = qrgen

# Build target
all: $(TARGET)

# Link the executable
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $^

# Compile qrgen.cpp
qrgen.o: qrgen.cpp $(QRLIB_HDR)
	$(CXX) $(CXXFLAGS) -I$(QRLIB_DIR) -c -o $@ qrgen.cpp

# Compile QR Code library
qrcodegen.o: $(QRLIB_SRC) $(QRLIB_HDR)
	$(CXX) $(CXXFLAGS) -c -o $@ $(QRLIB_SRC)

# Clean build files
clean:
	rm -f $(OBJ) $(TARGET) $(TARGET).exe

# Run with example
test: $(TARGET)
	./$(TARGET) "Hello, World!"

# Show help
help:
	@echo "Available targets:"
	@echo "  all    - Build the QR code generator (default)"
	@echo "  clean  - Remove build files"
	@echo "  test   - Build and run with example text"
	@echo "  help   - Show this help message"

.PHONY: all clean test help
