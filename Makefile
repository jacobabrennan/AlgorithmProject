

#== Makefile ===================================================================

#-- Compiler -------------------------------------
CC = gcc

#-- Directories ----------------------------------
BUILD_DIR = build

#-- Compiler Flags -------------------------------
CFLAGS = -Wall -Wextra -std=c11 -I/usr/local/include

#-- Source Files ---------------------------------
SOURCES = \
    main.c \
    linkedList.c \
    seedManager.c \
    questGraph.c \
    traversalGraph.c
#     generation.c \

OBJECTS = $(SOURCES:%.c=$(BUILD_DIR)/%.o)

#-- Libraries ------------------------------------
# LIBRARIES = /usr/local/lib/libSDL3.a

#-- Target ---------------------------------------
TARGET = $(BUILD_DIR)/index

#-- Build ----------------------------------------
all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@
# 	$(CC) $(OBJECTS) $(LIBRARIES) -o $@

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

#-- Cleanup --------------------------------------
clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
