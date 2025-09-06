# Compiler and flags
CC = gcc
CFLAGS = -Wall -g -Wextra -Iinclude -std=c11 -MMD -MP
LIBS = -pthread

# Project structure
SRCDIR = src
INCDIR = include
BUILDDIR = build
TARGET = $(BUILDDIR)/http-server

# Find all .c source files in the src directory
SRCS = $(wildcard $(SRCDIR)/*.c)
# Create a list of .o files in the build dir
OBJS = $(patsubst $(SRCDIR)/%.c, $(BUILDDIR)/%.o, $(SRCS))
# Create a list of .d dependency files
DEPS = $(OBJS:.o=.d)

# --- PHONY RULES ---
.PHONY: all clean

all: $(TARGET)

# --- BUILD RULES --- 

# Rule to link final executable
$(TARGET): $(OBJS)
	@echo "Linking..."
	$(CC) $^ -o $@ $(LIBS)
	@echo "Build successful! Executable is at $(TARGET)"

# Rule to compile source files into object files
$(BUILDDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(@D)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

clean:
		@echo "Cleaning build directory..."
		@rm -rf $(BUILDDIR)
		@echo "Done."

# Include the dependency files
-include $(DEPS)

