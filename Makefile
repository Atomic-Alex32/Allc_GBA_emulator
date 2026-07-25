CFLAGS=-std=c99 -g -Werror 
LIBS=-lraylib -lm -lX11

INCLUDE= -Iinclude/
SRC_FILES := $(wildcard src/*.c)

BIN=arm_parser

all: $(SRC_FILES)
	gcc -o $(BIN) main.c $^ $(CFLAGS) $(INCLUDE) $(LIBS) 

clean: rm -f $(BIN)
