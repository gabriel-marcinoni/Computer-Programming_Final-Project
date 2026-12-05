# Define the C compiler
CC = gcc

# Define compilation flags
# -std=c11: Compile using the ISO C11 standard
# -Wall: Enable all common warnings messages
# -Wextra: Enable extra warning messages beyond -Wall
# -g: Include debugging information
# -Iinclude: Add "include/" to the header search path (for #include "..." lookups)
# -MMD: Generate .d dependency files listing user headers (not system ones)
# -MP: Add phony targets to .d files so missing headers don't break the build
CFLAGS = -std=c11 -Wall -Wextra -g -Iinclude -MMD -MP

LDFLAGS =
LDLIBS =

# Depends of the operation system
ifeq ($(OS),Windows_NT)
    EXE = .exe
    RM = del /Q /F
    NULL = 2>nul
	FIX_PATH = $(subst /,\,$(1))
else
    EXE =
    RM = rm -f
    NULL = 2>/dev/null
    FIX_PATH = $(1)
endif

# Define the executable name
TARGET = projetofinal_gerenciamento-livros$(EXE)

# Define the source files
SRCS = src/main.c src/arquivo.c src/livro.c src/utils.c src/vetor.c

# Automatically generate object file names from source files
OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

# Default target: builds the executable
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS) $(LDLIBS)

# Rule to compile C source files into object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

debug: CFLAGS  += -fsanitize=address,undefined -fno-omit-frame-pointer
debug: LDFLAGS += -fsanitize=address,undefined
debug: clean all

run: all
	$(call FIX_PATH,./$(TARGET))

clean:
	-$(RM) $(call FIX_PATH,$(TARGET) $(OBJS) $(DEPS)) $(NULL)

-include $(DEPS)

.PHONY: all debug run clean