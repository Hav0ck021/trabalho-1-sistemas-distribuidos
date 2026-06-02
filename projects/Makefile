CC := gcc
AR := ar
ARFLAGS := rcs

CFLAGS := -Wall -Wextra -O2 -g -std=c2x
CPPFLAGS := -Iinclude

SRC_DIR := src
BIN_DIR := bin
OBJ_DIR := .build

SOCKET_MAIN_SRCS := $(shell grep -R -l "int main" $(SRC_DIR)/sockets 2>/dev/null || true)
SOCKET_BINS := $(patsubst $(SRC_DIR)/sockets/%.c,$(BIN_DIR)/sockets/%,$(SOCKET_MAIN_SRCS))

SOCKET_SRCS := $(wildcard $(SRC_DIR)/sockets/*.c)
SOCKET_LIB_SRCS := $(filter-out $(SOCKET_MAIN_SRCS),$(SOCKET_SRCS))
SOCKET_LIB_OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOCKET_LIB_SRCS))

PIPES_MAIN_SRCS := $(shell grep -R -l "int main" $(SRC_DIR)/pipes 2>/dev/null || true)
PIPES_BINS := $(patsubst $(SRC_DIR)/pipes/%.c,$(BIN_DIR)/pipes/%,$(PIPES_MAIN_SRCS))

PIPES_SRCS := $(wildcard $(SRC_DIR)/pipes/*.c)
PIPES_LIB_SRCS := $(filter-out $(PIPES_MAIN_SRCS),$(PIPES_SRCS))
PIPES_LIB_OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(PIPES_LIB_SRCS))

SIGNALS_MAIN_SRCS := $(shell grep -R -l "int main" $(SRC_DIR)/signals 2>/dev/null || true)
SIGNALS_BINS := $(patsubst $(SRC_DIR)/signals/%.c,$(BIN_DIR)/signals/%,$(SIGNALS_MAIN_SRCS))

SIGNALS_SRCS := $(wildcard $(SRC_DIR)/signals/*.c)
SIGNALS_LIB_SRCS := $(filter-out $(SIGNALS_MAIN_SRCS),$(SIGNALS_SRCS))
SIGNALS_LIB_OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SIGNALS_LIB_SRCS))

COMMON_SRCS := $(wildcard $(SRC_DIR)/common/*.c)
COMMON_OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(COMMON_SRCS))
LIBCOMMON := $(OBJ_DIR)/libcommon.a


.PHONY: all sockets pipes signals clean

all: sockets pipes signals

sockets: $(SOCKET_BINS)

pipes: $(PIPES_BINS)

signals: $(SIGNALS_BINS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(LIBCOMMON): $(COMMON_OBJS)
	@mkdir -p $(dir $@)
	$(AR) $(ARFLAGS) $@ $(COMMON_OBJS)

$(BIN_DIR)/sockets/%: $(SRC_DIR)/sockets/%.c $(SOCKET_LIB_OBJS) $(LIBCOMMON)
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $< $(SOCKET_LIB_OBJS) $(LIBCOMMON)

$(BIN_DIR)/pipes/%: $(SRC_DIR)/pipes/%.c $(PIPES_LIB_OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $< $(PIPES_LIB_OBJS)

$(BIN_DIR)/signals/%: $(SRC_DIR)/signals/%.c $(SIGNALS_LIB_OBJS)
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $< $(SIGNALS_LIB_OBJS)

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)/sockets/* $(BIN_DIR)/pipes/* $(BIN_DIR)/signals/*
