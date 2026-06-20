#pragma once

#include <stdint.h>
#include <string.h>

namespace RegisterDecode {

inline float decodeFloat32(uint16_t firstRegister, uint16_t secondRegister, bool wordSwap) {
  const uint16_t highWord = wordSwap ? secondRegister : firstRegister;
  const uint16_t lowWord = wordSwap ? firstRegister : secondRegister;

  // Modbus registers are transmitted big-endian. mbpoll's normal 4:float -0
  // decode treats register N as the high IEEE-754 word and N+1 as the low word.
  const uint32_t bits = (static_cast<uint32_t>(highWord) << 16) | lowWord;
  float value = 0.0f;
  static_assert(sizeof(value) == sizeof(bits), "float must be IEEE-754 32-bit");
  memcpy(&value, &bits, sizeof(value));
  return value;
}

inline int16_t signed16(uint16_t raw) {
  return static_cast<int16_t>(raw);
}

inline float scaleUnsigned(uint16_t raw, float divisor) {
  return static_cast<float>(raw) / divisor;
}

inline float scaleSigned(uint16_t raw, float divisor) {
  return static_cast<float>(signed16(raw)) / divisor;
}

}  // namespace RegisterDecode

