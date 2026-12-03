OPT_LEVEL = 0
ENABLE_DEBUG_LOGS = 0
# SANITIZE_FLAGS = -fsanitize=address,undefined,leak
SANITIZE_FLAGS = 
# SANITIZE_LINK_FLAGS = -fsanitize=address,undefined,leak
SANITIZE_LINK_FLAGS = 

CFLAGS = \
	-std=c17 -O$(OPT_LEVEL) \
	-DENABLE_DEBUG_LOGS=$(ENABLE_DEBUG_LOGS) \
	$(SANITIZE_FLAGS) \
	-g -fno-omit-frame-pointer \
	-Wall -Wextra -Wpedantic

LDFLAGS += -g

TARGET_EXEC = day01
BUILD_DIR = ./build
SRCS = main.c
OBJS = build/main.c.o

all: $(BUILD_DIR)/$(TARGET_EXEC)

$(BUILD_DIR)/$(TARGET_EXEC): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS) $(SANITIZE_LINK_FLAGS)

$(BUILD_DIR)/%.c.o: %.c
	mkdir -p $(dir $@)
	$(CC) -c $< -o $@ $(CFLAGS)

.PHONY: clean
clean:
	rm -r $(BUILD_DIR)
