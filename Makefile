
CC ?= cc
CFLAGS ?= -Wall -Wextra -pedantic -std=c11 -ggdb -O0
CPPFLAGS ?= -Iinclude

SRC := src/main.c src/terminal.c src/char_buffer.c src/input.c src/output.c src/rope.c src/debug.c
OBJDIR := obj
OBJ := $(patsubst src/%.c,$(OBJDIR)/%.o,$(SRC))
TARGET := editor

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

$(OBJDIR)/%.o: src/%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR) $(TARGET) core* 

.PHONY: all clean