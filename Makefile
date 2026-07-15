CFLAGS=-std=c99 -g -Werror
LIBS=-lraylib -lm -lX11

BIN=arm_parser

all: main.c arm7.c 
	gcc -o $(BIN) $^ $(CFLAGS) $(LIBS)

clean: rm -f $(BIN)
