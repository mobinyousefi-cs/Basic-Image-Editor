# ============================================================
#  Project:   Basic Image Editor
#  File:      Makefile
#  Author:    Mobin Yousefi (GitHub: github.com/mobinyousefi)
#  Created:   2025-12-06
#  Updated:   2025-12-06
#  License:   MIT License (see LICENSE file for details)
# ============================================================
#
#  Description:
#      Build configuration for the Basic Image Editor in C.
#
#  Usage:
#      make        # build the binary into bin/basic_image_editor
#      make clean  # remove object files and binary
#
# ============================================================

CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -O2
INCLUDE := -Iinclude

SRC_DIR := src
BIN_DIR := bin

SOURCES := $(SRC_DIR)/main.c \
           $(SRC_DIR)/image.c \
           $(SRC_DIR)/operations.c \
           $(SRC_DIR)/cli.c \
           $(SRC_DIR)/utils.c

OBJECTS := $(SOURCES:.c=.o)
TARGET  := $(BIN_DIR)/basic_image_editor

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $(OBJECTS)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
	$(RM) $(OBJECTS) $(TARGET)
