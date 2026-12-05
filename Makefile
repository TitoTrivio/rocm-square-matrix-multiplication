CC := hipcc

TARGET := rocm-square-matrix-multiplication

BUILD_DIR := build
BIN_DIR   := bin
SRC_DIR   := src

BINARY := $(BIN_DIR)/$(TARGET)

SRC_FILES := $(wildcard $(SRC_DIR)/*.cpp)
OBJ_FILES := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRC_FILES))
DEP_FILES := $(patsubst %.cpp,$(BUILD_DIR)/%.d,$(SRC_FILES))

CFLAGS := -O0

all: $(BINARY)

$(BINARY): $(OBJ_FILES)
	@mkdir -p $(dir $@)
	$(CC) -o $@ $^

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

.PHONY: all clean

-include $(DEP_FILES)

