CC ?= cc
CFLAGS ?= -Wall -Wextra -Wpedantic -std=c17
CPPFLAGS += -I src
LDFLAGS ?=
LDLIBS ?=

SRC_DIR := src
BUILD_DIR := build
TARGET := $(BUILD_DIR)/yosh

SRCS := $(shell find $(SRC_DIR) -type f -name '*.c' | sort)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all debug clean

all: $(TARGET)

debug: CFLAGS += -DDEBUG
debug: clean $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c -o $@ $<

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPS)
