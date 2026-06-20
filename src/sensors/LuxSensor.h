#pragma once

#include "AppConfig.h"
#include "ModbusSensor.h"

class LuxSensor : public ModbusSensor {
 public:
  explicit LuxSensor(ModbusBus& bus) : ModbusSensor(bus) {
    lux.unit = "lux";
  }

  const char* name() const override { return "Lux"; }
  bool isDue(uint32_t nowMs) const { return due(nowMs, lastPollMs_, AppConfig::LUX_POLL_MS); }
  bool poll(uint32_t nowMs) override;
  bool hasError() const override { return !lux.lastReadOk; }

  SensorValue lux;

 private:
  uint32_t lastPollMs_ = 0;
};
