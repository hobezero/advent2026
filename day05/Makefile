PROBLEM = day05

OPT_LEVEL = 0
ENABLE_DEBUG_LOGS = 0
SANITIZE_FLAGS = -fsanitize=address,undefined,leak
SANITIZE_LINK_FLAGS = -fsanitize=address,undefined,leak

CFLAGS = \
	-MMD \
	-std=c17 -O$(OPT_LEVEL) \
	-I ../include \
	-D AOC_ENABLE_DEBUG_LOGS=$(ENABLE_DEBUG_LOGS) \
	$(SANITIZE_FLAGS) \
	-g -fno-omit-frame-pointer \
	-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wnull-dereference -Wundef -Wshadow \
	-Werror=format -Werror=return-type -Werror=switch -Werror=strict-prototypes \
	-Werror=discarded-qualifiers

LDFLAGS += -g

TARGET_EXEC = $(PROBLEM)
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
	[[ -d "${BUILD_DIR}" ]] && rm -r "$(BUILD_DIR)" || true

.PHONY: bear
bear:
	bear --config bear.yml -- make -B

