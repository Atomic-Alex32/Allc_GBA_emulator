CFLAGS=-std=c23 -g -Werror 
LIBS=-lraylib -lm -lX11

INCLUDE= -Iinclude/
SRC_FILES := $(wildcard src/*.c)
TESTS= $(wildcard tests/*.c)

BIN=arm_parser

test: $(TESTS) $(SRC_FILES)
	gcc -o tests/test $^ $(CFLAGS) $(INCLUDE) -g

preprocessed_isa: $(SRC_FILES)
	gcc -E ./src/isa.c > ./src/isapreprocessed.c $(CFLAGS) $(INCLUDE)

all: $(SRC_FILES)
	gcc -o $(BIN) main.c $^ $(CFLAGS) $(INCLUDE) $(LIBS) 


clean:
	rm -f $(BIN)
	rm -f tests/test
