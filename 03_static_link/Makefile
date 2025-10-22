# This is a Makefile for creating static libraries and linking them.

# Compiler
CC = gcc

# Archiver
AR = ar

# Archiver flags
ARFLAGS = rcs

# Source files
MAIN_SRC = main.c
QUEUE_SRC = queue.c
STACK_SRC = stack.c

# Object files
MAIN_OBJ = main.o
QUEUE_OBJ = queue.o
STACK_OBJ = stack.o

# Libraries
QUEUE_LIB = libqueue.a
STACK_LIB = libstack.a

# Target executable
TARGET = main

# Default target
all: $(TARGET)

# Link the object files and libraries to create the executable
$(TARGET): $(MAIN_OBJ) $(QUEUE_LIB) $(STACK_LIB)
	$(CC) -o $(TARGET) $(MAIN_OBJ) -L. -lqueue -lstack

# Create the queue library
$(QUEUE_LIB): $(QUEUE_OBJ)
	$(AR) $(ARFLAGS) $(QUEUE_LIB) $(QUEUE_OBJ)

# Create the stack library
$(STACK_LIB): $(STACK_OBJ)
	$(AR) $(ARFLAGS) $(STACK_LIB) $(STACK_OBJ)

# Compile the source files into object files
$(MAIN_OBJ): $(MAIN_SRC)
	$(CC) -c -o $(MAIN_OBJ) $(MAIN_SRC)

$(QUEUE_OBJ): $(QUEUE_SRC)
	$(CC) -c -o $(QUEUE_OBJ) $(QUEUE_SRC)

$(STACK_OBJ): $(STACK_SRC)
	$(CC) -c -o $(STACK_OBJ) $(STACK_SRC)

# Clean up the build artifacts
clean:
	rm -f $(TARGET) $(MAIN_OBJ) $(QUEUE_OBJ) $(STACK_OBJ) $(QUEUE_LIB) $(STACK_LIB)

.PHONY: all clean
