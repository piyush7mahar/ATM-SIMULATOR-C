# Makefile for ATM Simulator
# C Programming Mini Hackathon - Problem Statement 6

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -pedantic
TARGET = atm_simulator

# Windows executable extension
ifeq ($(OS),Windows_NT)
    TARGET := $(TARGET).exe
    RM = del /Q
else
    RM = rm -f
endif

# Source files
SRC = atm_simulator.c
OBJ = $(SRC:.c=.o)

# Default target
all: $(TARGET)

# Link executable
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Compile source to object
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	$(RM) $(OBJ) $(TARGET)

# Clean and rebuild
rebuild: clean all

# Run the program
run: $(TARGET)
	./$(TARGET)

# Compile with debug symbols
debug: CFLAGS += -g -O0
debug: $(TARGET)

# Static analysis (if cppcheck available)
analyze:
	cppcheck --enable=all --std=c11 $(SRC)

# Format code (if clang-format available)
format:
	clang-format -i $(SRC)

# Show help
help:
	@echo "Available targets:"
	@echo "  all      - Build the project (default)"
	@echo "  clean    - Remove build artifacts"
	@echo "  rebuild  - Clean and build"
	@echo "  run      - Build and run"
	@echo "  debug    - Build with debug symbols"
	@echo "  analyze  - Run static analysis (requires cppcheck)"
	@echo "  format   - Format code (requires clang-format)"
	@echo "  help     - Show this help"

.PHONY: all clean rebuild run debug analyze format help