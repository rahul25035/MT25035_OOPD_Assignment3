# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -O2 -g

# Target executable
TARGET = student_management

# Source files
SOURCES = main.cpp student.cpp utils.cpp exceptions.cpp trie.cpp

# Object files (derived from source files)
OBJECTS = $(SOURCES:.cpp=.o)

# Header files (for dependency checking)
HEADERS = student.h utils.h exceptions.h trie.h

# Default target
all: $(TARGET)

# Link object files to create executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files to object files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET)

# Clean and rebuild
rebuild: clean all

# Install target (optional - copies to /usr/local/bin)
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

# Uninstall target
uninstall:
	rm -f /usr/local/bin/$(TARGET)

# Run the program
run: $(TARGET)
	./$(TARGET)

# Debug build with address sanitizer
debug: CXXFLAGS += -fsanitize=address -fno-omit-frame-pointer
debug: $(TARGET)

# Memory check with valgrind (if available)
memcheck: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET)

# Create tags file for development
tags:
	ctags -R .

# Help target
help:
	@echo "Available targets:"
	@echo "  all       - Build the program (default)"
	@echo "  clean     - Remove object files and executable"
	@echo "  rebuild   - Clean and build"
	@echo "  run       - Build and run the program"
	@echo "  debug     - Build with address sanitizer"
	@echo "  memcheck  - Run with valgrind memory checker"
	@echo "  install   - Install to /usr/local/bin"
	@echo "  uninstall - Remove from /usr/local/bin"
	@echo "  tags      - Generate ctags file"
	@echo "  help      - Show this help message"

# Declare phony targets (targets that don't create files)
.PHONY: all clean rebuild run debug memcheck install uninstall tags help

# Dependencies (automatically generated)
main.o: main.cpp student.h utils.h exceptions.h trie.h
student.o: student.cpp student.h utils.h exceptions.h trie.h
utils.o: utils.cpp utils.h
exceptions.o: exceptions.cpp exceptions.h utils.h
trie.o: trie.cpp trie.h utils.h