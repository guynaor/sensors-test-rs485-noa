#pragma once

#include <Arduino.h>
#include "ModbusBus.h"
#include "SensorValue.h"

class ModbusSensor {
 public:
  virtual ~ModbusSensor() = default;
  virtual const char* name() const = 0;
  virtual bool poll(uint32_t nowMs) = 0;
  virtual bool hasError() const = 0;
  ModbusBus::Result lastResult() const { return lastResult_; }

 protected:
  explicit ModbusSensor(ModbusBus& bus) : bus_(bus) {}

  bool due(uint32_t nowMs, const uint32_t& lastPollMs, uint32_t intervalMs) const {
    return lastPollMs == 0 || static_cast<uint32_t>(nowMs - lastPollMs) >= intervalMs;
  }

  void markSuccess(SensorValue& target, float value, uint32_t nowMs) {
    target.value = value;
    target.hasValue = true;
    target.lastReadOk = true;
    target.lastUpdateMs = nowMs;
    target.failureCount = 0;
  }

  void markFailure(SensorValue& target) {
    target.lastReadOk = false;
    if (target.failureCount < UINT16_MAX) {
      ++target.failureCount;
    }
  }

  ModbusBus& bus_;
  ModbusBus::Result lastResult_ = ModbusBus::Result::Timeout;
};
