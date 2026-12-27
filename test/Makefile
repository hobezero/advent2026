OPT_LEVEL = 0
ENABLE_DEBUG_LOGS = 0
SANITIZE_FLAGS = -fsanitize=address,undefined,leak
SANITIZE_LINK_FLAGS = -fsanitize=address,undefined,leak

CFLAGS = \
	-MMD -MP \
	-std=c17 -O$(OPT_LEVEL) \
	-I ../include \
	-D AOC_ENABLE_DEBUG_LOGS=$(ENABLE_DEBUG_LOGS) \
	$(SANITIZE_FLAGS) \
	-g -fno-omit-frame-pointer \
	-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wnull-dereference -Wundef -Wshadow \
	-Werror=format -Werror=return-type -Werror=switch -Werror=strict-prototypes \
	-Werror=discarded-qualifiers

LDFLAGS += -g

TARGET_EXEC = aoc_tests
BUILD_DIR = ./build
SRCS = $(shell find . -name '*.c')
OBJS = $(SRCS:%=$(BUILD_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

all: $(BUILD_DIR)/$(TARGET_EXEC)

$(BUILD_DIR)/$(TARGET_EXEC): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS) $(SANITIZE_LINK_FLAGS)

$(BUILD_DIR)/%.c.o: %.c
	mkdir -p $(dir $@)
	$(CC) -c $< -o $@ $(CFLAGS)

.PHONY: run
run:
	$(BUILD_DIR)/aoc_tests

.PHONY: clean
clean:
	[[ -d "${BUILD_DIR}" ]] && rm -r "$(BUILD_DIR)" || true

-include $(DEPS)

.PHONY: bear
bear:
	bear --config bear.yml -- make -B

