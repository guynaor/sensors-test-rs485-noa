#pragma once

#include <stdint.h>

struct SensorValue {
  float value = 0.0f;
  const char* unit = "";
  bool hasValue = false;
  bool lastReadOk = false;
  uint32_t lastUpdateMs = 0;
  uint16_t failureCount = 0;

  bool isStale(uint32_t nowMs, uint32_t staleAfterMs) const {
    return !hasValue || static_cast<uint32_t>(nowMs - lastUpdateMs) > staleAfterMs;
  }
};
