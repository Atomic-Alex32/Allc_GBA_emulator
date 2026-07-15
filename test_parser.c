// command: gcc -std=c23 -o test-parser test-parser.c

#include <iso646.h>
#include <stdint.h>
#include <stdio.h>

#include <stdint.h>

uint8_t memory[] = {
  0b00000000, // bits 7-0
  0b00000000, // bits 15-8
  0b00000000, // bits 23-16
  0b11000010, // bits 31-24
};


uint32_t fetch32_next_instruction(uint8_t *memory) {
  return (uint32_t)memory[0] |
	 ((uint32_t)memory[1] << 8) |
	 ((uint32_t)memory[2] << 16) |
	 ((uint32_t)memory[3] << 24);
}


int main(int argc, char *argv[])
{
   


  printf("instruction: %b\n", instruction);
  printf("conditional: %b\n", conditional);
  printf("opcode: %b\n", opcode);


  return 0;
}
