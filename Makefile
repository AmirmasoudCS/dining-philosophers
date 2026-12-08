CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra -O2 -pthread -Iinclude
BUILD    = build
TARGET   = $(BUILD)/dining

SRCS     = $(wildcard src/*.c src/strategies/*.c)
OBJS     = $(patsubst src/%.c,$(BUILD)/%.o,$(SRCS))
DEPS     = $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

$(BUILD)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

test: $(TARGET)
	bash tests/run_tests.sh $(TARGET)

clean:
	rm -rf $(BUILD)

-include $(DEPS)

.PHONY: all test clean