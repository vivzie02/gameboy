# === CONFIG ===
PROJECT = game
SRC_DIR = src
BUILD_DIR = build

# Compiler
CC = lcc

# Source files
SRCS = $(wildcard $(SRC_DIR)/*.c) $(wildcard $(SRC_DIR)/**/*.c)

# Output
OUT = $(BUILD_DIR)/$(PROJECT).gbc

# Flags
CFLAGS = -W -O2 -Wall -Wc-C -Wm-yC

# === RULES ===

all: $(OUT)

$(OUT): $(SRCS)
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	$(CC) -o $(OUT) $(SRCS) $(CFLAGS)

clean:
	if exist $(BUILD_DIR) rmdir /S /Q $(BUILD_DIR)
