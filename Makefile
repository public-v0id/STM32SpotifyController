CC=arm-none-eabi-gcc

TARGET=firmware
BUILD_DIR=build

SRC_DIR=src
INC_DIR=include

LINKER_SCRIPT=layout.ld

CPU=-mcpu=cortex-m3 -mthumb

CFLAGS=$(CPU) -Wall -Wextra -O0 -g3 -std=c11 -I$(INC_DIR)

LDFLAGS=$(CPU) -nostartfiles -T$(LINKER_SCRIPT)

SOURCES=$(wildcard $(SRC_DIR)/*.c)
OBJECTS=$(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))

all: $(BUILD_DIR)/$(TARGET).elf

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS)
	$(CC) $(LDFLAGS) $^ -o $@

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
