#pragma once

#include "AppConfig.h"
#include "ModbusSensor.h"

class NtuSensor : public ModbusSensor {
 public:
  explicit NtuSensor(ModbusBus& bus) : ModbusSensor(bus) {
    turbidity.unit = "NTU";
    temperatureC.unit = "C";
  }

  const char* name() const override { return "NTU"; }
  bool isDue(uint32_t nowMs) const { return due(nowMs, lastPollMs_, AppConfig::NTU_POLL_MS); }
  bool poll(uint32_t nowMs) override;
  bool hasError() const override { return !turbidity.lastReadOk || !temperatureC.lastReadOk; }

  SensorValue turbidity;
  SensorValue temperatureC;

 private:
  uint32_t lastPollMs_ = 0;
};
