#include <cassert>
#include <cmath>
#include "RegisterDecode.h"

static bool nearlyEqual(float a, float b, float epsilon = 0.0001f) {
  return std::fabs(a - b) < epsilon;
}

int main() {
  assert(nearlyEqual(RegisterDecode::decodeFloat32(0x40D0, 0x0000, false), 6.5f));
  assert(nearlyEqual(RegisterDecode::decodeFloat32(0x0000, 0x40D0, true), 6.5f));
  assert(nearlyEqual(RegisterDecode::decodeFloat32(0x70A4, 0x40E5, true), 7.1700f, 0.001f));
  assert(nearlyEqual(RegisterDecode::decodeFloat32(0x0000, 0x41D8, true), 27.0f));
  assert(nearlyEqual(RegisterDecode::scaleUnsigned(124, 10.0f), 12.4f));
  assert(nearlyEqual(RegisterDecode::scaleUnsigned(124, 100.0f), 1.24f));
  assert(nearlyEqual(RegisterDecode::scaleSigned(0x00F3, 10.0f), 24.3f));
  assert(nearlyEqual(RegisterDecode::scaleSigned(0xFFF6, 10.0f), -1.0f));
  return 0;
}
