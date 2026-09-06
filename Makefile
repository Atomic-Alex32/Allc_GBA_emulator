CFLAGS=-std=c23 -MMD -g -Wall -pedantic
CC=gcc

EXTERNAL_LIBS_DIR=external
EXTERNAL=$(wildcard external/*.a)
LIBS=$(addprefix -l, raylib m X11)

INC=$(addprefix -I, src/)
SRC_DIR=src
BUILD_DIR=build

SRC=$(shell find $(SRC_DIR) -name "*.c")
OBJ=$(SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEP=$(OBJ:%.o=%.d)


BIN=$(BUILD_DIR)/arm_parser

.PHONY: test clean all

all: $(BIN)


TESTS=$(wildcard tests/*.c)
test: $(TESTS) $(OBJ) $(EXTERNAL)
	$(CC) -o tests/$@ $^ $(CFLAGS) $(INC) $(LIBS)


clean:
	rm -rf $(BUILD_DIR)

$(BIN): $(OBJ) $(EXTERNAL)
	$(CC) -o $@ $^ $(LIBS)

-include $(DEP)

# 5. Update the pattern rule to link build/*.o to src/*.c
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $< $(INC)

