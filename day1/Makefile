OPT_LEVEL = 1

CFLAGS = -std=c17 -O$(OPT_LEVEL) -Wall -Wextra -Wpedantic
LDFLAGS = -g

TARGET_EXEC = day1
BUILD_DIR = ./build
SRCS = main.c
OBJS = build/main.c.o

all: $(BUILD_DIR)/$(TARGET_EXEC)

$(BUILD_DIR)/$(TARGET_EXEC): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.c.o: %.c
	mkdir -p $(dir $@)
	$(CC) -c $< -o $@ $(CFLAGS)

.PHONY: clean
clean:
	rm -r $(BUILD_DIR)
