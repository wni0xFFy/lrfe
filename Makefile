TARGET = lrfe

CC = clang

CFLAGS =  -g  -Wall -Wextra -O2 -I./include/
BUILD_DIR = build
BIN_DIR = bin

SRCS := $(shell find . \( -path "./local" -o -path "./src/semantic" -o -path "./src/syntax" -o -path "./src/codegen" -o -path "./src/assembly" \) -prune -o -name "*.c" -print)
OBJS := $(SRCS:%.c=$(BUILD_DIR)/%.o)
EXEC =  $(TARGET)

#
all: $(EXEC)
$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(EXEC)
	@rm -rf $(BUILD_DIR)
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

test: 
	@python3 tests/tests.py

.PHONY: all
