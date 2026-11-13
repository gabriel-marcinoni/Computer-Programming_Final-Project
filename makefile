# Define the C compiler
CC = gcc

# Define compilation flags
# -Wall: Enable all common warnings
# -g: Include debugging information
CFLAGS = -Wall -g -Iinclude

# Define the executable name
TARGET = projetofinal_gerenciamento-livros

# Define the source files
SRCS = src/main.c src/arquivo.c src/livro.c src/utils.c src/vetor.c

# Automatically generate object file names from source files
OBJS = $(SRCS:.c=.o)

# Default target: builds the executable
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

# Rule to compile C source files into object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean target: removes generated files
ifeq ($(OS),Windows_NT)
    RM = del /Q /F
	FIX_PATH = $(subst /,\\,$(1))
    # Garante que o executável termine com .exe no Windows
    TARGET_NAME = $(TARGET).exe
else
    RM = rm -f
    FIX_PATH = $(1)
    TARGET_NAME = $(TARGET)
endif

.PHONY: clean
clean:
	$(RM) $(call FIX_PATH,$(TARGET_NAME) $(OBJS))