#pragma once

#include <stdint.h>



uint32_t _lsl_shift(uint32_t value, uint8_t shift_imm);

uint32_t _lsr_shift(uint32_t value, uint8_t shift);

uint32_t _asr_shift(int32_t value, uint8_t shift);

uint32_t _ror_shift(uint32_t value, uint8_t shift);
