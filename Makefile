CFLAGS=-std=c++11 -g 
LIBS=-lraylib -lm -lX11

all: main.cpp gba_logo_render.c
	g++ -o rom_reader $^ $(CFLAGS) $(LIBS)

clean: rm -f rom_reader
